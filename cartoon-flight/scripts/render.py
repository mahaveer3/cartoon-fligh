"""Render a JSON camera path with the bundled C++20 flight renderer."""
import argparse
import hashlib
import json
import math
import os
from pathlib import Path
import shutil
import subprocess as sp
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
ASSETS = ROOT / 'assets'
FPS = 30


def require(ok, message):
    if not ok:
        raise ValueError(message)


def preflight():
    errors = []
    for tool in ('g++', 'ffmpeg', 'ffprobe'):
        if not shutil.which(tool):
            errors.append('Missing tool on PATH: ' + tool)
    manifest = json.loads((ROOT / 'checksums.json').read_text())
    for name, digest in manifest.items():
        file = ROOT / name
        if not file.is_file():
            errors.append('Missing file: ' + name)
        elif hashlib.sha256(file.read_bytes()).hexdigest() != digest:
            errors.append('Changed file: ' + name)
    require(not errors, '\n'.join(errors))
    encoders = sp.check_output(['ffmpeg', '-hide_banner', '-encoders'], text=True)
    require('libx264 ' in encoders and ' aac ' in encoders, 'FFmpeg needs libx264 and AAC.')
    print(f'Checked {len(manifest)} package files and found all three tools.', flush=True)


def validate(scene):
    fields = set('frames width camera glances blinks orbit_effects track sound'.split())
    require(isinstance(scene, dict) and set(scene) == fields, 'Expected keys ' + ', '.join(sorted(fields)))
    count, width = scene['frames'], scene['width']
    require(type(count) is int and 1 <= count <= 300, 'frames must be 1 to 300.')
    require(type(width) is int and 320 <= width <= 1920 and width % 32 == 0,
            'Use a width from 320 to 1920 divisible by 32.')
    require(scene['track'] in ('cinematic', 'physical'), 'Invalid track.')
    require(scene['sound'] in ('silent', 'wind', 'callouts'), 'Invalid sound.')
    require(type(scene['orbit_effects']) is bool, 'orbit_effects must be boolean.')
    if scene['sound'] == 'callouts' or scene['orbit_effects']:
        require(count == 300, 'Orbit effects and callouts use the 300-frame timeline.')
    for field in ('camera', 'blinks', 'glances'):
        require(isinstance(scene[field], list), field + ' must be an array.')
    keys = scene['camera']
    require(2 <= len(keys) <= 301, 'Provide at least two camera keys, maximum 301.')
    prev = -1
    for row in keys:
        require(isinstance(row, list) and len(row) == 9 and all(
            type(x) in (float, int) and abs(x) <= 10000 for x in row), 'Invalid camera row.')
        t, x, y, z, u, v, w, fov, bank = row
        require(t >= prev + .0001 and 15 <= fov <= 120 and math.hypot(x-u, z-w) > .01,
                'Check increasing times, horizontal view direction and FOV.')
        prev = t
    require(keys[0][0] == 0 and keys[-1][0] >= (count-1)/FPS, 'Keys must span frame 0 through the last frame.')
    for event in scene['glances']:
        require(isinstance(event, list) and len(event) == 2 and type(event[0]) is int and
                0 <= event[0] < count and type(event[1]) in (int, float) and abs(event[1]) <= 1.25,
                'Expected [frame, strength] with strength between -1.25 and 1.25.')
    require(all(type(i) is int and 0 <= i < count for i in scene['blinks']), 'Invalid blink frame.')


def configure(scene, work):
    def number(x):
        return repr(float(x)) + 'f'
    keys = []
    for row in scene['camera']:
        t, x, y, z, u, v, w, angle, roll = map(number, row)
        keys.append(f'{{{t},{{{x},{y},{z}}},{{{u},{v},{w}}},{angle},{roll}}},')
    acting = [f'glance({i},{number(v)});' for i, v in scene['glances']]
    acting += [f'l.shut=std::max(l.shut,1-.5f*abs(i-{i}));' for i in scene['blinks']]
    (work/'keys.inc').write_text('\n'.join(keys))
    (work/'performance.inc').write_text('\n'.join(acting))
    (work/'settings.hpp').write_text(
        f"constexpr int frameCount={scene['frames']}, sceneWidth={scene['width']};\n"
        f"constexpr bool orbitEffects={int(scene['orbit_effects'])}, physicalTrack={int(scene['track']=='physical')};\n")
    for name in ('cloudbank.bin', 'terrain.rgb', 'ink.rgb'):
        shutil.copyfile(ASSETS/'data'/name, work/name)
    sp.run(['g++', '-std=c++20', '-O3', '-ffast-math', '-pthread', '-I', ASSETS/'engine',
            '-I', work, ASSETS/'flight/film.cpp', '-o', work/'flight.exe'], cwd=work, check=True)


def render(scene, work):
    n, width = scene['frames'], scene['width']
    duration = n / FPS
    sound = scene['sound']
    args = ['ffmpeg', '-v', 'error', '-nostdin', '-f', 'image2pipe', '-framerate', '30',
            '-vcodec', 'ppm', '-i', 'pipe:0']
    if sound != 'silent':
        track = 'Mix.wav' if sound == 'callouts' else 'Wind.wav'
        args += ['-i', ASSETS/'audio'/track, '-map', '0:v', '-map', '1:a', '-c:a', 'aac', '-b:a', '192k']
        if sound == 'wind':
            fade = min(.12, duration/4)
            args += ['-af', f'volume=0.4,afade=t=in:d={fade},afade=t=out:st={duration-fade}:d={fade}']
    args += ['-t', str(duration), '-c:v', 'libx264', '-crf', '15', '-pix_fmt', 'yuv420p',
             '-movflags', '+faststart', 'film.mp4']
    # Bound scratch space even for a 10 second HD master.
    step = min(24, max(4, 80000000 // (width * (width*9//16) * 3)))
    with sp.Popen(args, stdin=sp.PIPE, cwd=work) as encoder:
        for start in range(0, n, step):
            batch = range(start, min(start+step, n))
            sp.run([work/'flight.exe', *map(str, batch)], cwd=work, check=True)
            for i in batch:
                image = work / f'polish{i:03}.ppm'
                require(image.stat().st_size > width*(width*9//16)*3, f'Incomplete frame {i}')
                with image.open('rb') as src:
                    shutil.copyfileobj(src, encoder.stdin)
                image.unlink()
            print(f'{batch.stop}/{n} frames', flush=True)
        encoder.stdin.close()
        require(encoder.wait() == 0, 'FFmpeg encoding failed.')
    stats = json.loads(sp.check_output(['ffprobe', '-v', 'error', '-count_frames', '-show_streams',
                                       '-of', 'json', 'film.mp4'], cwd=work))['streams']
    video = next(s for s in stats if s['codec_type'] == 'video')
    audio = [s for s in stats if s['codec_type'] == 'audio']
    require(int(video['nb_read_frames']) == n and video['avg_frame_rate'] == '30/1' and
            (video['width'], video['height']) == (width, width*9//16) and
            abs(float(video['duration'])-duration) < .001, 'Video validation failed.')
    require(len(audio) == int(sound != 'silent') and all(s['codec_name']=='aac' and
            abs(float(s['duration'])-duration) < .04 for s in audio), 'Audio validation failed.')
    sp.run(['ffmpeg', '-v', 'error', '-ss', str((n//2)/FPS), '-i', 'film.mp4', '-frames:v', '1',
            '-q:v','2', 'preview.jpg'], cwd=work, check=True)
    (work/'scene.json').write_text(json.dumps(scene, indent=2))
    print(f"Verified {n} frames at 30 fps, {width}x{width*9//16}, {duration:.3f}s, {sound}.")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--check', action='store_true', help='Verify the kit and scene without compiling.')
    parser.add_argument('--scene', type=Path, default=ASSETS/'scenes/flyby.json')
    parser.add_argument('--out', type=Path, default=Path.cwd())
    parser.add_argument('--review-project',type=Path)
    args = parser.parse_args()
    if not args.check:
        from boards import gate
        gate(args.review_project)
    preflight()
    scene = json.loads(args.scene.read_text(encoding='utf-8-sig'))
    validate(scene)
    if args.check:
        return
    out = args.out.resolve()
    out.mkdir(parents=True, exist_ok=True)
    files = ['scene.json', 'trajectory.csv', 'preview.jpg', 'Background.jpg', 'film.mp4']
    for name in files:
        require(not (out/name).exists(), f'{out/name} already exists. Choose a fresh --out folder.')
    require(shutil.disk_usage(out).free > 350000000, 'Free at least 350 MB of scratch space.')
    with tempfile.TemporaryDirectory(dir=out) as temp:
        work = Path(temp)
        configure(scene, work)
        render(scene, work)
        sp.run([sys.executable, ROOT/"scripts/background_review.py", work/"film.mp4", work/"Background.jpg"], check=True)
        for name in files:
            (work/name).rename(out/name)
    print(out/'film.mp4')


if __name__ == '__main__':
    try:
        main()
    except (OSError, ValueError, sp.CalledProcessError) as error:
        sys.exit(str(error))
