# Reproduce the look

Read [background direction](backgrounds.md) first. Start with the [reference filmstrip](Frames.jpg) and [closing view](Preview.jpg). These are original renders. The full kit also contains finished films. The compact example generates the movie from the included geometry, camera and sound code.

## Environment

Use Python 3.10 or newer with NumPy and OpenCV, g++ with C++20 and POSIX thread support, FFmpeg with libx264 and AAC, and FFprobe. The Mach example in the full package also uses Pillow and Arial Black. Use `python -m pip install -r requirements.txt` in your own virtual environment for the Python packages. Compiler, font, FFmpeg and Python itself are external. No online generation or downloads are required during rendering.

The reference workstation ran Windows, Python 3.14.7, NumPy 2.5.4, OpenCV 5.1.0, Pillow 13.0.0, MinGW g++ 16.2.0 and FFmpeg 9.1. Other builds can change shading, noise or encoding. Keep the original MP4 when exact output is required.

## Shot design

- Pick a single identifying shape and a close-up feature. For the hotel these are the curved sail and the projecting circular helipad. Match proportions against more than one view before adding trim.
- Establish the landmark at water level for the first two seconds. Leave room above the tip. Provide one moving scale cue in the foreground. Aim toward the feature as the camera gains height.
- By the middle of the shot, show the feature in silhouette and pass close enough for one clear detail. Preserve a visible edge of the main subject as the camera changes sides. Ease back to a whole-building composition and allow the last view to settle.
- Use warm directional sunlight and cooler shaded materials. Distinguish glass from fabric. Check shadows, geometry occlusion, horizon and reflected surface motion. The water reflections and distant city are stylized approximations.
- Keep the reusable renderer in engine. In film, hotel.hpp defines geometry, coast.hpp and waterfront.inc create the shore and city, district.hpp shades the buildings, keys.inc controls the camera, light.hpp sets materials and ocean.hpp shades the sea. The Y axis points up. Each camera key contains seconds, eye XYZ, target XYZ, horizontal field of view in degrees and camera bank in degrees. Start at zero and end at ten seconds. Keep key times increasing.
- Preserve a coherent sound perspective. Time changes in the stereo field and volume to the camera. Adjust sound.py for a different environment. The sample uses procedural air, waves, gulls and a motor launch, with no narration or music.

## Check the result

1. Edit a project created with setup. Run `python study/test.py` from that folder. Run `python study/testcoast.py` and inspect study/check.jpg and study/coast.jpg. Resolve clipping or awkward movement before the full render.
2. Run `python render.py`, then `python sound.py`, then `python finish.py`. Each writes inside the current project. These scripts expect a ten-second, 300-frame timeline.
3. Inspect Background.jpg and Frames.jpg and listen to the MP4 at normal speed. Verify 1920 × 1080, 30 fps, 300 decoded frames and 10 seconds of stereo audio. State what was reviewed. Distinguish a new result from the supplied example.
4. For a new duration, update the frame loop, camera keys, audio clock and verification code together. Changing only the key times can break sampling.

## Prompt for an AI with file and execution access

> Read SKILL.md, references/flyaround.md and references/backgrounds.md. Make a fresh project with setup. Use the included C++ renderer and filmstrip to build a 10-second continuous camera move around [subject]. Preserve the bright white forms, cool shadows and warm horizon. Start wide, approach [distinctive detail], then reveal the other side. Adapt the setting and audio to the location. Compile the preview, inspect it, fix framing, then render the final film and verify frame count and audio. Return the movie and editable project. If execution is unavailable, say what you could verify.
