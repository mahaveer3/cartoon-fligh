# Background direction for every film

Use the [waterfront comparison](Shoreline%20comparison.jpg) as the level of finish. The original left panel has a bare strip behind the beach and similar towers. In the revised right panel, a viewer can follow the bridge to a street, the street to a resort and marina, and the neighborhoods to a varied skyline. Carry that sense of place and continuity into each new setting.

## Design for what the camera reveals

- Check references for the location, era, lighting and scale. Identify what belongs nearby, in the middle distance and on the horizon. Plan the opening, widest reveal, close pass and final frame before deciding where to spend detail.
- Give the middle distance as much attention as the outline of the subject. Connect adjacent spaces with streets, paths, vegetation, railings, structures or changes in terrain. Avoid a bare strip between a detailed foreground and a flat backdrop.
- Vary silhouettes, heights, setbacks, materials and spacing. Group related forms into neighborhoods. Break up repeated modules with unique landmarks, rooftop features and changes of density. Keep enough quiet space and contrast around the main subject for the action to read at phone size.
- Anchor objects to the surface. Align roads, bridge ends, piers, foundations, shadows and reflections. Add scale cues and a few movements that make sense at the actual distance. Use perspective, occlusion, parallax and atmospheric falloff to separate layers. Keep light direction consistent across the set.
- Design both sides of an orbit and the areas briefly visible at the edges. Test the travel between camera keys for obstacles, intersections, popped geometry, floating roof parts, texture shimmer, sliding reflections and abrupt terrain edges.

## Adapt the detail to the story

For a city, build a low-rise fabric, a distinct waterfront or street edge, groups of taller structures, and varied rooflines. Combine vehicle and pedestrian activity with appropriate architecture and vegetation. For an aircraft shot, choose details visible from the actual altitude, such as layered clouds, atmospheric horizon, distant terrain and glass reflections. For an interior, continue wall and ceiling finishes around the set and add functional fittings, wear, shadows and background activity. For a sparse location, give empty space intentional shape through subtle lighting, surface variation and depth. Preserve stylized simplicity where it helps the story.

## Check before delivery

1. Review the opening, widest angles, both sides of the camera move, and exit. For the Dubai project use study/testcoast.py to preview both waterfronts. See [the scene notes](../assets/examples/dubai/Scene.md) for the working files.
2. Inspect the exported Background.jpg. Each row shows the left edge, full composition and right edge at one instant. Default sample times are the start, 15%, 50%, 83% and the final frame. For any other movie or a reveal between samples, use the following command from the kit root with a new output filename. The command uses FFmpeg and FFprobe and replaces the specified review image.

```text
python scripts/background_review.py "path/to/movie.mp4" "path/to/edges.jpg" --frames 0 30 135 252 299
```

3. Inspect full-size crops for construction errors, then view the film in motion at normal speed and at phone size. Fix visible gaps, cloned patterns, occlusions or distractions and recheck the affected frames. A generated sheet requires visual inspection. If playback or rendering is unavailable, state the limits of the review.
4. For a revision, preserve the previous take and compare the same frame and crop. For a new film, return the movie and review sheet, with the editable project when requested. Explain any deliberate geographical compression or other approximation that affects the scene.
