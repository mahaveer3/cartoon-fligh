# Direct a widescreen flight

Every scene has eight required keys. Copy a preset and keep JSON numbers numeric. Frame numbers start at zero.

| Field | Meaning |
|---|---|
| frames | 1–300 at 30 fps. For longer films, design separate shots and edit them together. The state resets at frame zero. |
| width | Multiple of 32 between 320 and 1920. Height is 9/16 of width. Try 640 for blocking and 1600 for review. |
| camera | Two or more keys. Each row is [seconds, eyeX, eyeY, eyeZ, aimX, aimY, aimZ, horizontal FOV degrees, bank degrees]. Start at 0, then strictly increase through at least the final frame time. Use 15–120° FOV. |
| glances | Array of [start frame, signed turn amount]. Use approximately 1 for a turn, then −1 to return. Maximum absolute amount per cue is 1.25. Changes accumulate. Keep the cumulative amount near ±1. Eyes move over three frames, then the head follows. |
| blinks | Array of fully closed frame indices. Leave one frame on either side for half closure. Use [] for no blink. |
| track | "cinematic" accelerates geography and adds camera vibration. "physical" uses the integrated speed, pitch, altitude and roll for the ground track. |
| orbit_effects | true enables the original 300-frame zoom, roll, brow and downward glance accents. Set false on custom paths. |
| sound | "wind" for engine and air with short fades, "silent" for silent picture or "callouts" for the 300-frame stereo Mach mix. |

## Camera placement

The model is in drawing units. X increases from the nose near 0 toward the engine around 390. Y points up. Z runs across the wings. Aim at (190, 5, 0) for the airframe or (106, 13.8, 0) through the window. For the face, try the eye at (95, 15.6, 14) with a 42° horizontal field of view. Change the sign of Z for the opposite side. Move well ahead of the nose before crossing Z=0. Avoid placing the eye inside metal or looking straight up or down. Check for intersections between keys.

The camera interpolates each component with a cubic curve and limits slopes near reversals. Separate eye and aim controls let the camera slow down near a clue. Avoid spinning the horizon as the nose crosses center. Hold a readable pose long enough to register the reaction.

## Audio and physics

The orbit mixes the temporary voice with impacts at 1.0, 3.0 and 6.7 seconds. Air falls in level and loses high frequencies near the two cockpit passes. The voice leads into each speed number. These are dramatic cues, independent of the speed samples in the CSV. Wind alone does not automatically follow new cockpit keyframes. Edit the mix when changing shot timing.

The model starts near 67 km altitude at 1750 m/s. Eight integration steps per frame drive the point mass, roll, pitch, wing flex, neck and hose. The CSV reports the model state even in cinematic mode. Clouds, motion cues, lighting, glass, biology and flight loads are approximations. No telemetry or validated aerodynamic simulation is implied.
