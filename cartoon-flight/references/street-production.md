# Take 11 street production

Start from the kit root in a fresh directory. Use Python 3.10+, NumPy, OpenCV, Pillow, C++20 g++ with threads, FFmpeg and FFprobe. Set CARTOON_FONT to a bold TrueType file if Arial Black is unavailable.

~~~text
python scripts/start.py traffic --mode preview --out "../Street study"
~~~

Inspect proof.jpg at the final crop. The preview also runs the checkpoint clearance test. For a new film use setup instead of preview and change the copied project. Keep reusable code in engine/ and film-specific staging in shot/. The example is a 300-frame, 30 fps camera study. No original movie, grade or soundtrack is required.

## Priority 1 | Readable acting and physical contact

- Keep the face a circle at every angle. Rotate the hair, ear and features within the contour. Use shot/ink.inc for the vector paths. Let eyes lead the head, then follow with shoulders and hands. Check that poses read without captions. Avoid a sudden face disappearance when turning away.
- Draw hat and chin shadows in the cel. Align the main light in shot/draw.inc with shot/shadow.hpp. The example uses proxy shapes for cast shadows and soft patches at the shoes. Check shadow direction, grounding and whether shadows detach when the camera moves. Update proxy limbs and foot locations for new poses. Use the same approach at seats, fingers, handles and belt edges.
- Give each touch a shared target in the appropriate coordinate system. Check anticipation, impact, compression, follow-through and release. For a belt, verify both anchors, a fixed receiver, a tongue that stays latched and a hand that releases. A spring cue or a keyed bounce is an approximation. Use continuous collision tests where fast or thin objects might cross between frames.
- Run python preview.py to rebuild after edits. Run ./traffic.exe --contacts from the project. It samples six checkpoint cars directly from moving() at quarter frames from 121 through 278.75 using 5.04 by 2.52 metre plan envelopes. Update the interval, group and extents for a different fleet. It excludes parked vehicles, street furniture, characters and other sequences. Check those separately. Use distance along the path divided by wheel radius for wheel rotation, and keep tires grounded through braking and suspension travel.
- Check front, side and three-quarter silhouettes. Round the hood, wheel arches and pillars in geometry. Give lenses, trim, wheels, indicators, seals, wipers and door gaps distinct shapes. Keep glass and roof geometry continuous while the camera passes through.

## Priority 2 | Surface response and depth

Use engine/quality.hpp for roughness, specular response, Fresnel and ambient occlusion. Tune paint, glass, leather, metallic trim and rubber separately. Watch a highlight travel through a turn. Take 11 uses a shared four-direction probe with nearby traffic, approximate position correction and sky fallback. It omits actors, very close objects and some glass. For close-ups improve local reflections or use a second probe when highlights slide or jump.

Follow references/backgrounds.md in the kit. Make the near, middle and distant blocks distinguishable by silhouette, height, setback, window rhythm, cladding and roofline. Break repeated windows with deep openings, blinds, interior variation, storefronts and structural bays. Check curb activity, parked vehicles, shadows and street continuity in the moving shot. Avoid hiding the subject behind signs or passing traffic.

## Priority 3 | Effects motivated by the shot

Use subtle bloom for bright optics, velocity blur during fast moves and atmospheric perspective across long views. Preserve linework. Use water reflections, caustics, fog, particles and other effects only when justified by the scene. Some require a new implementation. The street scene does not include water or a general physics solver.

## Render and measure

In the editable project run python render.py, python post.py and python finish.py in sequence. The renderer downsamples 1350 by 2400 to 1080 by 1920. Edit finish.py for caption words and frame starts. Supply authorized voice.m4a or allow the silent default. Output is Traffic.mp4. For a different duration change the camera, actor and transition timing, frame count and validation together. Use python post.py "reference.mp4" only for matching the supplied study. Remove stale grade.npy from a new project before grading unrelated scenes.

For three aligned 300-frame, 30 fps clips with the same starting instant, run these from the project. Use a separate review folder for each version if preserving earlier review files.

~~~text
python audit.py "reference.mp4" "Traffic.mp4" audit.csv
python timing.py "reference.mp4" "previous.mp4" "Traffic.mp4"
python review.py "reference.mp4" "previous.mp4" "Traffic.mp4"
~~~

Inspect Checkpoint motion.png, Checkpoint motion.csv and Frame comparison.mp4. The timing tool measures median apparent motion in the upper image at 144 by 256 pixels. The graph smooths five frames and the table uses raw values. Motion includes scene objects and perspective. For other films change the phase ranges and caption mask. Match the descent, near pause and exit individually. Use stationary landmarks to separate camera motion from traffic. Review Background.jpg, contact frames, full-speed sound and a muted phone-size pass. State which checks were actually performed.

Further review includes easing the descent, speeding the final move to the car, adding more distinct distant blocks, improving reflected geometry and anchoring hands and proxy shadows to moving surfaces. These are review targets, not claims of completed simulation.

### Take 11 renderer

Keep grain.raw alongside the executable. The material shader samples this texture in vehicle coordinates. The seat uses contact shading and stitched piping. The traffic demo includes a damped suspension response, roughness-filtered environment reflections, angle-dependent glass, indirect color from the environment and feedback from scene shadow maps on the vector characters. Its cabin includes a molded dash, demister vents, stitched trim, speaker grilles, climate controls and pedals. The checkpoint retains the Take 8 spacing test.

The suspension uses a simplified spring model for pitch and heave. Glass is composited and indirect light is an approximation. Evaluate these effects on the motion and lighting conditions of the new scene. Use independent measurements or reference photos when matching a real vehicle interior.
