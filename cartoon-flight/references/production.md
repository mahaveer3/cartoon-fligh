# Production resources

## Scope and editing

The portable kit includes working source, data, the final camera and sound settings, earlier C++ examples and study evidence. Leave the source videos, proxy MP4s, historical exports, build caches and intermediate frames in the original project. The linked carrier animatic is included as a timing reference.

For C++ edits, copy the kit to a development folder. Keep shot settings outside the kit. Rebuild checksums only on an intentional development copy after reviewing changes. The manifest is a JSON mapping of relative POSIX filenames to SHA-256 hex digests. The renderer checks all listed files including study evidence. Treat check failures as a reason to inspect the named path.

| Location under assets | Responsibility |
|---|---|
| engine | Reusable mesh, ray renderer and drawing utilities |
| flight/model.hpp, skin.hpp, export.hpp | Aircraft loft, surface markings and mesh export code |
| flight/installed.hpp, crew.hpp, acting.hpp | Cockpit opening, pilot, controls, face, mask and reactions |
| flight/film.cpp, path.hpp, dynamics.hpp | Frame loop, generated camera keys and motion |
| flight/polished.hpp, smoothmetal.hpp, sunlight.hpp | Perspective, normal smoothing, cool fill, highlights, shadows, canopy and visor passes |
| flight/weatherEarth.hpp, weather.hpp | Ground track, atmosphere, cloud lighting and layering |
| data | terrain.rgb (6144 × 4096 RGB), cloudbank.bin and ink.rgb (4000 × 1000 RGB). These ship ready to use. |
| audio | Wind, source impacts, temporary voice, aligned stems, stereo mix and REAPER session |

For audio revisions, copy the audio folder to a scratch directory. Open X15.rpp there or edit mix.py and run it there with NumPy installed. It replaces the WAV stems, timeline archive, REAPER session and mix in the working copy. For revised audio, mux a silent picture with the edited WAV using FFmpeg. Keep the exact clip duration.

For changing data only, run the optional generators from a scratch directory. weather.py uses NumPy and OpenCV. decals.py uses Pillow and Arial Bold. ground.py needs Pillow, requests and an internet connection to retrieve the NASA imagery. Check for failed tiles before accepting new data.

## Study evidence

Use the [inventory](study/Video%20inventory.csv), [29 source links](study/links.txt) and [transition gallery](study/Shot%20changes/Gallery.html). The inventory retains original project-relative proxy paths for traceability. The style guide links to the sources online and to packaged contact sheets. The before, transition and after panels and [frame table](study/Shot%20changes/Transitions.csv) distinguish cuts from gradual changes.

The Analysis folder contains study code tied to those exact 29 IDs, frame indices and manual selections. To repeat measurements, work on a copy of study. Supply locally available original videos named by ID in its references subfolder. Use Python with NumPy, OpenCV, Pillow and PyAV, Windows Segoe UI fonts and FFmpeg. Run Analysis/encode.py for missing Small copies and Analysis/sheets.py for sheets. Run motion.py under Analysis for optical tracking and camera_report.py to summarize. Run scan.py for the low-resolution shot cache before detect.py. Verify flashes, occlusions and candidate transitions by hand. Remap the IDs, indices, thresholds and crops before measuring any different set. Never infer a lens or a rig directly from optical flow.

## Model references

Start with the [NASA drawing](aircraft/ref.png) and [report, page 12](aircraft/nasa.pdf#page=12). Inspect the three NASA photo files beside them and the [detail sheet](aircraft/details.png). Block out length, section widths and wing planform first. Match orthographic side, top and front to a common centerline and scale. Overlay contours and inspect the nose, canopy, rear and control surfaces before detailing. The separate Hornet comparison is in aircraft/overlay.png.

The original X-15 sources are [NASA report 19630004036](https://ntrs.nasa.gov/api/citations/19630004036/downloads/19630004036.pdf#page=12), [ET61-0140](https://images.nasa.gov/details/ET61-0140), [EC67-1652](https://images.nasa.gov/details/EC67-1652) and [E62-9170](https://images.nasa.gov/details/E62-9170). Earth uses NASA GIBS Blue Marble Shaded Relief Bathymetry for July 2004, EPSG 4326, zoom 7, columns 81–92 and rows 17–24.

## Earlier projects

Copy assets/engine and assets/legacy side by side into a fresh folder. From the copied legacy folder use Windows, CMake 3.20+, Ninja, MinGW g++, GDI+, Arial and FFmpeg. The carrier film also needs NumPy. These commands overwrite generated files in the working copy.

```powershell
cmake -S . -B build -G Ninja -DCMAKE_CXX_COMPILER=g++ -DCMAKE_BUILD_TYPE=Release
cmake --build build
./render.cmd
./film/jet/export.cmd
```

The first export creates the three-second ball study. The second creates the 27-second portrait carrier animatic using nine included scratch voice files. For the aircraft studies, run build/hornet.exe or build/pilot.exe in separate empty directories to write mesh or pose studies. Run build/cockpit.exe sample for four preview frames. Omitting sample renders all 180 PPM frames. Keep the carrier animatic's 2.5D staging distinct from the 3D X-15 renderer.
