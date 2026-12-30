"""Show the original left and right thirds beside each sampled composition."""
import argparse
from pathlib import Path
import json
import subprocess as sp


def make_sheet(movie, output, frames=None):
    info = json.loads(sp.check_output([
        'ffprobe', '-v', 'error', '-select_streams', 'v:0',
        '-show_entries', 'stream=width,height,nb_frames', '-of', 'json', movie
    ]))['streams'][0]
    total = info.get('nb_frames', '')
    if not str(total).isdigit():
        total = sp.check_output([
            'ffprobe', '-v', 'error', '-select_streams', 'v:0', '-count_frames',
            '-show_entries', 'stream=nb_read_frames', '-of', 'csv=p=0', movie
        ], text=True).strip()
    n = int(total)
    if frames is None:
        frames = [round((n-1)*t) for t in (0, .15, .50, .83, 1)]
    frames = sorted(set(frames))
    if not frames or len(frames)>12 or min(frames)<0 or max(frames)>=n:
        raise ValueError(f'Use up to 12 frame numbers from 0 through {n-1}.')
    if Path(output).suffix.lower() not in ('.jpg', '.png'):
        raise ValueError('Choose a JPG or PNG for the review sheet.')
    choose = '+'.join(f'eq(n\\,{i})' for i in frames)
    # Crop the middle 60% vertically on wide shots. Keep the entire frame
    # in the center so extreme sky, ground and vertical layouts remain visible.
    high = '.60' if info['width']>=info['height'] else '.44'
    def fit(w):
        return (f'scale={w}:360:force_original_aspect_ratio=decrease:flags=lanczos,'
                f'pad={w}:360:(ow-iw)/2:(oh-ih)/2:color=0x0c1e2e,setsar=1')
    graph = (
        f'[0:v]select={choose},split=3[L][C][R];'
        f'[L]crop=iw/3:ih*{high}:0:(ih-oh)/2,{fit(360)}[a];'
        f'[C]{fit(640)}[b];'
        f'[R]crop=iw/3:ih*{high}:iw-ow:(ih-oh)/2,{fit(360)}[c];'
        f'[a][b][c]hstack=inputs=3,tile=1x{len(frames)}:padding=6:color=0x0c1e2e[sheet]'
    )
    sp.run(['ffmpeg','-v','error','-nostdin','-y','-i',movie,
            '-filter_complex',graph,'-map','[sheet]','-frames:v','1','-q:v','2',output],check=True)
    if not Path(output).is_file() or not Path(output).stat().st_size:
        raise RuntimeError('No review frame was produced.')
    print('Review left edge | full shot | right edge at frames',frames,'in',output)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('movie',type=Path)
    parser.add_argument('output',type=Path)
    parser.add_argument('--frames',type=int,nargs='+',help='Zero-based frame numbers')
    args = parser.parse_args()
    make_sheet(args.movie,args.output,args.frames)

