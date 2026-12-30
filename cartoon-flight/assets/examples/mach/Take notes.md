# X-15 Mach pass

The camera starts behind the rocket, opens on the tail, tracks to the helmet, travels around the nose, then passes the far window and trails behind. The orbit stays continuous for 300 frames at 30 fps.

| Time | Frame | 48 kHz sample | Action |
|---|---|---|---|
| 1.000 s | 30 | 48000 | The camera pulls wide before a 28.5% focal length kick on the rear quarter. The nozzle brightens and the air cracks. |
| 3.000 s | 90 | 144000 | A 17.7% focal length kick into the cockpit. The air drops away and a muffled thump leaves room for the callout. |
| 6.700 s | 201 | 321600 | A 38.2% focal length kick, opposite lateral recoil and the strongest pressure hit. The camera settles by the second window. |

Focal length changes are approximate multipliers on the moving lens at each cue. The flight path across the map is time compressed. The temporary voice and impact effects are storytelling cues. They do not report velocities calculated by the flight model.

## Files

- X15-Speed.mp4 has the animated Mach captions. X15-Speed-Clean.mp4 has the same soundtrack without captions.
-
- scene.json sets the keyframes, gaze, blink and shared cue frames. The film folder holds this take's C++ source, separate from engine. The lens and accelerated ground track are in speed.hpp. The depth-aware motion blur is in shutter.inc.
- sound.wav is the new stereo mix. impacts.wav isolates the new impacts, air draws and resonances. The source stems are copied into assets/audio when you create a project with scripts/start.py.

## Rebuild

Create a project with the portable kit command for mach in setup mode. In that project use g++ C++20, FFmpeg, FFprobe and Python with NumPy, OpenCV and Pillow. The reference caption pass uses Windows Arial Black. For another system, set CARTOON_FONT to the path of a locally available bold TrueType font. The lettering may change. Running these commands replaces generated files in that working folder.

```powershell
python shoot.py
python mix.py
python finish.py
```

For a camera test, use `python shoot.py 30 90 201` to render only those three frames at 640 × 360. Keep the timeline at 10 seconds. When changing the timing, update the cues in scene.json and check the voice and existing hit stems in mix.py.
