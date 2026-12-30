# Burj Al Arab · Dubai

A ten-second, continuous widescreen establishing shot. The camera comes in over the wake of a motor launch, rises along the glazed wing, floats around the projecting helipad and eases back toward a sunlit view of the island. The sound follows the camera from the water to the roof. There is no dialogue or music.

## Waterfront revision

The main building, camera keys and soundtrack are unchanged. The film now includes a tiered city in the distance, resort hotels, streets, shade canopies, a sheltered marina and small moving vessels. It compresses the coast for composition. The locations and tower shapes are illustrative.

- film/waterfront.inc contains the shoreline and district geometry, palm groves, vehicles, sailboats and people. The road and the tree rows follow the same coastal curve as the beach.
- film/district.hpp shades the façades, window grids, highlights, sand and foliage. Haze reduces contrast with distance.
- Run `python study/testcoast.py` to render eight checks of both shorelines into study/coast.jpg. Run background_review.py on any additional movie and inspect the resulting sheet. The final export automatically includes Background.jpg in the project folder. Inspect the edges of the frame first for obstructions and repeated geometry. Run the main build below to export the full shot.

## Camera beats

| Time | Action |
|---|---|
| 0–2.5 s | Establish the sail, bridge, water and boat. |
| 2.5–4.55 s | Rise alongside the curved outer supports. |
| 4.55–6.12 s | Track across the helipad, with the sea visible beyond. |
| 6.12–10 s | Pull back to show the other side and island. |

## Working files

The cartoon-flight C++ engine supplies the mesh, vectors and camera interpolation. The new perspective and shadow passes are in engine. Geometry, scene materials and the camera path are in film. The keys.inc rows contain time in seconds, XYZ position, XYZ target, horizontal angle of view, and roll in degrees. Y points up. The sea is at Y=0. This is an artistic reconstruction with a simplified coastline, approximate dimensions and simulated air and water sounds.

Use Python with NumPy and OpenCV, a C++20 g++ compiler with multithreading, FFmpeg with libx264/AAC and FFprobe. From the extracted folder run the following to regenerate the film. A 2560 × 1440 intermediate is downsampled to 1920 × 1080 at 30 fps.

```
python study/test.py
python render.py
python sound.py
python finish.py
```

Reference photography for the silhouette and setting came from [Visit Dubai](https://www.visitdubai.com/en/places-to-visit/burj-al-arab) and [Jumeirah](https://www.jumeirah.com/en/stay/dubai/burj-al-arab-jumeirah). All movie frames are generated from the C++ scene.
