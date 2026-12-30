---
name: cartoon-flight
description: Automatically script, direct, render and review new animated videos on any topic using the Take 11 quality benchmark. Build and review C++ cartoon animation, city shorts, vehicles, characters, camera matches, cartoon flights, detailed environments and architectural flyarounds. Use for the Dubai waterfront, X-15, Hornet, pilot, carrier and ball scenes, camera or character studies, short scripts and shot tables.
---

# Cartoon Flight

Use the directory containing this file as the kit root. Work in a new project folder. Keep the installed kit intact. No project directory, reference videos, downloads or prior render frames are needed for the X-15.

## Mandatory review before video generation
Read [the still approval workflow](references/boards.md) at the start of every new film or revision. This takes precedence over demonstration rendering commands. Build and present all numbered stills side by side with selected library examples before making any new movie. Include the editable feedback viewer. Stop and wait for the user's review. Only explicit approval of that revision permits encoding. Revisions require fresh boards. The agent handles all commands.
Use the 29 silent study clips and all three character atlases to choose subject-specific targets. Document distinct wardrobe, body construction, cast shadows, sharpness, grade and detailed scene depth. Use assets/board-demo for working C++ cels and body shading. Move the camera with story action and change framing within 2–3 seconds. Never hold the same camera position and framing over three seconds.

## Automatic direction for every new video

Read [the script engine workflow](references/directing.md) and view [the Take 11 benchmark](references/Take11.jpg) before generating any new video, including topics outside the examples. Take 11 is the minimum visual target for every scene. The AI authors the script and completes the entire production loop. A topic alone is sufficient. Preserve the user's creative constraints. Do not ask the user to write the plan or request each quality pass.

1. Run scripts/story.py new with the topic, duration and fps. Fill Story.json yourself with a topic-specific story, camera choreography, visual detail, physics, lighting and sound. Compile it and resolve warnings.
2. Use the resulting Timeline.json to implement the scene in an editable project. Use scripts/start.py with --mode setup and --plan for a built-in starting point. Replace the demonstration content with the new subject. Preserve a continuous camera where it supports the story.
3. Compare preview frames to Take 11. Correct visible gaps, weak material response, posing, occlusion, contact and camera problems before exporting. After board approval and encoding, run scripts/story.py review on the finished movie, inspect the result, fix issues and verify again. For an existing edit preserve approved timing and reuse its plan.

## Required frame review for every topic

Complete every visual_quality field in the generated story before compiling. Tailor the values to the specific scene, materials, timing and lighting. Add shot overrides for changing conditions. Review the effective direction for each frame in FrameDirection.jsonl. Inspect every numbered frame sheet from story.py review and resolve flags or document intentional holds and cuts. Check fine details at full resolution. Use the [per-frame protocol](references/directing.md#per-frame-protocol). Keep quantitative checks distinct from the artistic review. For older stories migrate the visual fields from a fresh template before making a new film.

## Baseline for every new video

Apply these standards on every topic, duration and aspect ratio. Carry forward the highest verified quality of the existing examples. Choose the geometry, materials and effects for the subject being filmed.

- Start with subject proportions and a detailed environment plan for the full camera path. Give the near, middle and far distance distinguishable silhouettes, material response and scale cues. Check every reveal and both edges in motion.
- Establish the key light, ambient or bounced light, cast shadows and contact shadows. Make shiny materials respond to the actual scene and viewpoint. Assign distinct roughness to paint, metals, glass, skin, cloth and rubber when present. Verify interfaces such as windows and mirrors throughout camera travel.
- Give characters and objects shared contact targets. Check grounding, weight transfer, momentum, stopping, rebound and settling where visible. For a vehicle, preserve wheel contact as the body pitches. Track hand and seat contact, and use the cabin lighting to shade characters. Distinguish approximate cues from measured or simulated motion.
- Keep the established circular 2D character style for applicable human characters. Animate the expression and posture, and integrate the cel with the scene's lighting, depth and cast shadows. Give functional spaces such as cockpits or cabins plausible ergonomics and hardware.
- Review the export at matching frames during motion, contact and major reveals. Check muted phone-size readability and audio sync when the scene has audio. Record the checks performed and remaining approximations. Apply specialized effects where they visibly serve the scene.

The street kit is one implementation of these standards. Aircraft, landmarks and other topics use the same review criteria with scene-specific assets.

## Vehicle, character and material workflow

For street scenes, moving cars, character shorts and detailed interiors use the Take 11 example and read [street production](references/street-production.md). Use the traffic example for a runnable portrait renderer. Run python scripts/start.py traffic --mode preview --out "../Street preview" from the kit root. Use --mode setup for a new editable project. The demo uses Pillow and includes silent audio by default.

For all new projects check material contrast, glass continuity, cast and contact shadows, grounded motion, eye-leading expressions, camera easing and moving edges. Reuse the quality module where applicable. Existing aircraft and waterfront examples keep their established renderers. Compare consecutive frames around camera crossings, impacts and cuts. When matching a user-supplied film compare the same frame numbers, retain the previous take and report visible differences.

## Character, contact and camera standard

Keep human faces circular and drawn in 2D throughout camera moves. Animate gaze, brows, hand poses and body lean independently. Integrate the drawing into the lit 3D set with shading under hair, hats and chins, contact at feet and seats, and a matching cast shadow. Keep ink, expression and story action readable at phone size.

For every important touch define both contact points, their shared timing, the reaction and the release. Check approach, contact and settling frame by frame. Verify clearances from the animated geometry where possible. Keep approximate contact cues distinct from simulated physics.

For references match visible motion by phase, including pauses. Measure the approach, hold and exit separately. Include a synchronized previous / current comparison when revising. Report what remains different. See [Take 11 workflow](references/street-production.md) for the runnable checks, their limits and the priorities for materials and environments.

## Background standard for every video

Read [background direction](references/backgrounds.md) and inspect the [matched waterfront comparison](references/Shoreline%20comparison.jpg) when designing or revising a scene. Match the revised example's level of detail in a way that fits the location. Plan foreground, middle distance and horizon across the entire camera path. Keep the subject legible. Before delivery inspect Background.jpg, review the camera move and correct distracting gaps or repetition. Check both sides of the frame, including brief reveals. Report what you actually reviewed.

## Portable edition

For a landmark read [the flyaround guide](references/flyaround.md). For the later X-15 take read [the Mach notes](assets/examples/mach/Take%20notes.md). Finished examples are [Dubai](references/Burj%20Al%20Arab%20-%20Waterfront.mp4) and [Mach pass](references/X15-Speed.mp4). Use these for playback or comparison. Label new work accurately.

Run the following from the extracted cartoon-flight folder. Use dubai for the architectural scene or mach for the X-15. The two examples need Python, NumPy, OpenCV, C++20 g++, FFmpeg and FFprobe. Mach also uses Pillow and a locally available bold TrueType font. If Arial Black is missing set CARTOON_FONT to a suitable path. See requirements.txt for Python packages.

~~~text
python scripts/start.py dubai --mode check
python scripts/start.py dubai --mode preview --out "../Dubai preview"
python scripts/start.py dubai --mode render --out "../Dubai full"
python scripts/start.py mach --mode preview --out "../Mach preview"
python scripts/start.py mach --mode render --out "../Mach full"
~~~

The Dubai preview includes study/coast.jpg and study/check.jpg. Inspect both, especially the widest shots. Choose only commands relevant to the task. For an original project use setup instead of render, for example
~~~text
python scripts/start.py dubai --mode setup --out "../New scene"
~~~
Then edit the generated project and run its Scene.md or Take notes.md steps from the new folder. Each invocation of start.py creates a new copy of the original example. Never overwrite prior takes. The standard renderer below is for the earlier X-15 camera presets only. Do not pass the newer Mach scene to that renderer.

For AI tools without native skill support, open this file as instructions. If execution tools are absent, clearly distinguish supplied reference movies, unrendered code and tested outputs.

## Start an aircraft shot

1. Identify the action and what the audience must see. For an original explainer, open on a nameless person in trouble, escalate twice, let “somehow” introduce a contradiction, then use “you see” to reveal the cause near the end. Finish with one visual joke. Use about 70 words for 27 seconds. Read [story notes](references/study/Story%20notes.md), the [shooting script](references/study/Military%20jet%20-%20Shooting%20script.md) and [shot table](references/study/The%20Missed%20Boat%20-%20Shot%20table.md) for timing examples. Write one row per shot with speech, time, physical change, camera, caption, sound and a visible success test.
2. For character and camera work, read [STYLE.md](references/study/STYLE.md). Keep observed measurements, estimates and proposed settings separate. Start with the measured 3.19 heads, eye centers 26% of head width apart, variable dark facial rim and a three-frame blink. Preserve clear visor, oxygen mask, helmet containment and hands on controls. Let eyes lead the head. Use [style guide](references/study/Style%20guide.md) for lighting, movement and staging.
3. For a new X-15 move, copy `assets/scenes/visor.json` or `flyby.json` into the project as `shot.json`. Set the path and acting for the new action using the [scene guide](references/scene.md). Use `orbit.json` for the original ten-second path with Mach calls. Keep the engine separate from the shot. For other assets, reference analysis or source changes, follow [production notes](references/production.md).
4. Run these commands in PowerShell from the new project. If using this portable edition, set `$kit` to that extracted directory.

```powershell
$kit = Join-Path $HOME '.codex/skills/cartoon-flight'
python "$kit/scripts/render.py" --check --scene ./shot.json
python "$kit/scripts/render.py" --scene ./shot.json --out ./take01 --review-project .
```

Use Python 3.10+, a C++20 MinGW g++ with POSIX threads, FFmpeg with libx264 and AAC, and FFprobe on PATH. The original scripts/render.py command needs only Python's standard library. With no scene argument, the renderer uses the two-second exterior flyby. Use a fresh output folder for each take. Resolve any reported missing or changed files from a clean archive before retrying.

## Review and deliver

- Inspect the opening, camera extremes, gaze, blink, reveal and exit. Check at phone size muted, then listen at normal speed. Report any review limited to sampled frames. Confirm one stable landmark survives each reframe. Keep captions clear of the face and mechanism.
- For the aircraft renderer return `film.mp4`, `preview.jpg`, `Background.jpg`, the editable `scene.json` and `trajectory.csv`. The script verifies decoded frame count, resolution, timing and presence of the selected audio. Compare revisions at the same frame. Label approximations and temporary speech.
- To check portability, extract the ZIP outside the source tree, start in a second empty folder, and run the extracted script with an extracted scene or a new JSON file held outside the output. Inspect the resulting movie. Check missing-file reporting on a disposable copy only.
