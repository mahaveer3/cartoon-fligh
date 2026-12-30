# Direct a new film

The AI reading this skill writes the film. Use the local story engine on every new video. If the user supplies only a topic, choose the setting, mechanism, character and resolution yourself. Preserve explicit requirements and any supplied wording. When a runtime is unavailable, follow the same process in the response and identify unrendered work.

Follow [the board workflow](boards.md) first. All video exports require user review of every draft frame before encoding.

## From a topic to the timeline

Run from the kit root. Choose a fresh planning directory beside the scene. Use the requested duration and frame rate. A short unspecified test defaults to ten seconds at 30 fps.

~~~text
python scripts/story.py new "A runaway suitcase" --seconds 10 --fps 30 --out "../Plan"
python scripts/story.py compile "../Plan/Story.json"
python scripts/story.py review "../Plan/Story.json" "../Scene/Film.mp4"
~~~

Between new and compile, **fill the file yourself**. Never give the user a blank form. Write speakable lines and specific visible actions. Choose a hook that can be pictured instantly. Start with trouble, make it worse twice, let “somehow” signal an apparent contradiction and “you see” reveal the mechanism near the end. Close with a visual joke. Combine beats when short. For a showcase, documentary, silent action or supplied script adapt the beat list to the brief. A continuous camera can span multiple beats. Keep technical claims grounded.

Use words for exact narration and caption for the short excerpt viewers should read. Both can be empty for silent beats. Use weight for relative screen time. Listen to the actual narration when available and refine timing. Use the objects and architecture of this location in each depth layer. Name a source of light, its direction, bounce and a visible shadow. Specify what moves, where it touches, how it reacts and settles, what the audience hears, and one visible success test. Keep a stable world landmark through camera changes.

Example for the instant a suitcase catches on a moving walkway

- **Words** — Somehow, the bag stopped. The floor kept going.
- **Action** — One wheel drops into the metal groove. The shell tips forward and the handle snaps upright.
- **Camera** — Track level with the hub, coast to a halt over eight frames, keep the yellow edge stripe in sight.
- **Foreground** — Brushed comb teeth, black wheel tread, fresh rubber mark.
- **Middle** — Ribbed case, swaying gate tag and scratched chrome rail.
- **Distance** — Passing travelers break up the terminal windows. Apron vehicles move through haze beyond.
- **Materials** — Broad highlights on worn plastic, narrow streaks on the rail and a matte tire.
- **Light** — Side sun from the apron casts the handle across the shell. Pale terrazzo lifts the shadow.
- **Contact** — The axle stops at the groove, the bag pitches around it and the tag overshoots.
- **Sound** — One hard click above the moving belt hum, followed by the tag flutter.
- **Test** — At phone size the tire stays fixed as two floor seams pass.

Compile and inspect Script.md and Timeline.json. Correct any missing fields or implausible speech pace yourself. Transfer the exact frame ranges to the scene camera, acting, props, caption cues and sound. The timeline is a production plan. The host AI implements the subject-specific geometry and animation in the chosen project. Start from setup for a new scene, use stills for demonstrations until the user approves. Preserve the original brief throughout.

## Minimum visual standard

Open Take11.jpg in this folder. Apply the same density, material separation, contact and readability to the subject. Use real reference imagery for scale, surface detail, color and light. Build hero spaces in 3D with occlusion and parallax. Keep circular characters seated or standing in the same lighting, with shadowed contact points, clear expressions and supported hands. A complete photographic backdrop can make the character float. Take 11 uses sampled seat grain on geometry, layered seat piping and lighting shared with the character. The seat texture derives from Marc Urbano's 2021 Audi A4 photography for [Car and Driver](https://www.caranddriver.com/photos/g34957333/2021-audi-a4-45-by-the-numbers-gallery/).

Before a full render inspect the widest view, closest detail, fastest move and each contact. Compare these against the benchmark for subject readability, motivated detail across depth, geometry, material contrast, light and shadow, grounding, camera continuity, and natural reactions. Fix weak areas at their source and rerender affected previews before presenting boards. Wait for explicit approval before encoding. Check the final movie with the review command. Each row shows the beginning, middle and end of a beat. Also inspect intervening movement, edge reveals, captions and audio. Correct visible failures before delivery. Report remaining limitations honestly. Treat 80–90% as the user's quality aspiration. Frame counts and spacing tests cannot measure artistic similarity.

## Project integration

Use [the suitcase example](suitcase.json) as a worked example of the narrative fields. Compose fresh beats for each new subject. After compiling, create the scene project with a command such as

~~~text
python scripts/start.py traffic --mode setup --plan "../Plan/Story.json" --out "../Scene"
~~~

The project contains an independent Story.json, Timeline.json and Script.md. Edit the project copy and compile it again after timing changes. The traffic finisher reads the timed captions and the preview samples the planned beat midpoints. Its default duration is ten seconds at 30 fps. Adapt the renderer, acting, frame ranges and verification together before using another duration. The other renderers use their own shot and sound formats. Translate the approved timeline into their controls. Always implement the new world and action before rendering a fresh story.

## Per-frame protocol

Use specific nouns and observable results for every field. Explain a deliberate omission in place of a placeholder. Put shared choices in visual_quality and override individual values with the same nested keys under shots[i].visual_quality. Split a beat at a change of intent when necessary. The compiler expands the plan, pose and timing instructions into FrameDirection.jsonl for every frame. Preserve continuous animation between anchors.

For each numbered sheet inspect the entire picture and adjacent frames against every applicable field. Track the silhouette and gaze, support or buoyancy, contact, shadows, reflections, light direction, texture stability, edge reveals, camera velocity, legibility and timing. Inspect the exact full-size frames at contacts, changes of direction and any suspected flaw. Compare beginnings and endings of consecutive sheets. Fix defects and repeat review before delivery. Report which checks ran, which frames were viewed at full size, and remaining limitations.

The audit folder contains a row per decoded frame and sheets of 25 images in reading order. Orange numbers mark possible holds, abrupt transitions, clipped exposure or low contrast. Luma, edge density, change and sharpness come from reduced images. Investigate the metrics together with the visual evidence. Human or vision-model judgement is required for artistic details. The earlier narrative-only file format remains readable.
