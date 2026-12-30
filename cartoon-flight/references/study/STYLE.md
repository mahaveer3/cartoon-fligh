# Character measurements for the animation references

**The typical standing figure in this sample measures 3.19 heads tall. The centers of the eyes sit about 26% of a head width apart. The dark face rim changes thickness around the head. A common blink takes three frames, including one fully shut frame.**

## 1. Measured from the pictures

I used selected frames from seven of the 29 videos. These measurements describe the visible drawings in the finished videos. They cannot establish the dimensions of the original model or the settings in the animation software.

All pixel measurements use original-resolution crops. Frame numbers are zero-based at 30 fps. The numbered clips follow the [inventory](Video%20inventory.csv). Still images below are resized for comparison after measuring. Body and eye landmarks were read by hand, so treat their positions as approximate to a few pixels. The ratios are calculated from those landmarks.

### Standing height

Divide crown-to-foot height by crown-to-chin height. Both distances include the outer rim. I used the lower visible foot and the main contour of the crown, including close-fitting hair but excluding stray hair, topknots and hats. The ratios describe the projected height in each pose. Camera angle, stance and perspective still matter.

| Clip and frame | Character | Head height, px | Full height, px | Heads tall |
|---|---|---:|---:|---:|
| 12 · F540 | Researcher in tie | 242 | 769 | 3.18 |
| 12 · F780 | Broad prisoner | 207 | 737 | 3.56 |
| 06 · F840 | Armored figure | 228 | 690 | 3.03 |
| 25 · F1020 | Red-robed cleric | 336 | 1,079 | 3.21 |
| 28 · F480 | Scientist on the left | 270 | 820 | 3.04 |
| 17 · F970 | Red-shirted duelist | 194 | 632 | 3.26 |

**Median 3.19 heads.** Five of the six figures fall between 3.03 and 3.26. The broad prisoner has the smallest head relative to total height in this sample. The yellow lines mark the three landmarks.

![Six standing figures with crown, chin and foot guides](Analysis/people/height.jpg)

[Height landmarks in crop coordinates](Analysis/people/height.csv)

### Face outline around the full perimeter

The cleanest unobstructed head belongs to the prisoner in clip 12. I measured this same character at three scales to separate a change of framing from a change of line weight. Clock positions are screen-relative, with 12 at the crown and 3 on the viewer’s right. Each cell is the median apparent dark band thickness in a 30° sector. Percentages in the last column use the 629 px example.

| Clock | F780 · 215 px wide | F1800 · 298 px wide | F1920 · 629 px wide | F1920 as % of width |
|---|---:|---:|---:|---:|
| 12 · crown | 4.0 | 5.0 | 11.9 | 1.9% |
| 1 | 4.2 | 5.5 | 11.7 | 1.9% |
| 2 | 4.7 | 7.0 | 14.6 | 2.3% |
| 3 · right cheek | 5.0 | 7.6 | 16.0 | 2.5% |
| 4 | 7.1 | 10.9 | 23.7 | 3.8% |
| 5 | 11.6 | 17.8 | 37.7 | 6.0% |
| 6 · chin | 15.0 | 22.1 | 47.1 | 7.5% |
| 7 | 14.7 | 21.4 | 43.9 | 7.0% |
| 8 | 13.6 | 17.5 | 36.5 | 5.8% |
| 9 · left cheek | 11.1 | 13.6 | 29.6 | 4.7% |
| 10 | 8.2 | 9.7 | 20.2 | 3.2% |
| 11 | 5.6 | 6.9 | 14.1 | 2.2% |

The median across the perimeter was **3.4–3.5% of head width** at all three scales. That single number hides a roughly fourfold change between the crown and chin. The tiny green dots below mark inner and outer edges.

![Sampled inner and outer rim edges on the 629 px face](Analysis/people/rim5.jpg)

**Method and limits.** I sampled the visible dark band along 360 rays from an ellipse fitted by hand, using grayscale below 112/255. I searched close to the expected edge and rejected missing or implausibly wide runs. The three frames returned 357, 355 and 358 usable samples respectively. The radial measurement includes any dark shading fused with the line. It is not a direct measurement of a vector stroke. Subpixel figures come from sector statistics and sampling, not subpixel image precision.

**Cross-check on another character.** On the [officer in 21 F597](Analysis/people/31.png), the face spans about 621 px. At eye height the left rim is about 35 px and the right about 12 px. At the chin the dark band is about 36 px. The hat hides the crown. This is another asymmetric outline, but the heavy side and chin do not have the same proportions as the prisoner.

[Raw rim samples](Analysis/people/rim.csv) · [Crop 3 at F780](Analysis/people/rim3.jpg) · [Crop 4 at F1800](Analysis/people/rim4.jpg) · [Crop 5 at F1920](Analysis/people/rim5.jpg)

### Eye spacing

For solid dot or oval eyes, I measured the straight-line distance between the centers of the dark eye shapes, allowing for head tilt. Width is the outside-to-outside head span, excluding protruding hair or hats where possible. The clear gap estimates the separation of the inner edges by subtracting half of each eye’s width. Eyebrows and horizontal lid strokes are excluded.

| Clip and frame | Head width, px | Eye centers, px | Centers / width | Clear gap, px |
|---|---:|---:|---:|---:|
| 12 · F300 | 508 | 127.0 | 25.0% | 81.0 |
| 12 · F540 | 253 | 64.0 | 25.3% | 41.5 |
| 12 · F645 | 400 | 104.0 | 26.0% | 68.0 |
| 12 · F780 | 215 | 55.0 | 25.6% | 36.0 |
| 22 · F600 | 609 | 158.8 | 26.1% | 103.8 |
| 06 · F840 | 241 | 63.3 | 26.3% | 41.3 |
| 21 · F597 | 621 | 162.3 | 26.1% | 106.3 |

**Median center spacing 26.0% of head width.** Each dark oval is about 9% wide, leaving about 16–17% of the head width clear between the eyes. These are seven views, including three views of the same researcher. The [ring-eyed duelist in 17 F970](Analysis/people/30.png) illustrates why pupil spacing is a different measurement. His pupils look inward while the eye sockets stay apart.

![Eye centers in red, face span and center distance in yellow. Numbers are percentages.](Analysis/people/eyes.jpg)

[Eye landmarks and widths](Analysis/people/eyes.csv)

### Blink duration

I counted from the first frame visibly different from the open resting pose through the last affected frame. The first fully reopened frame is listed separately. At 30 fps one frame lasts 33.3 ms. The five pictures in each row below include surrounding context.

| Clip | First affected | Fully closed | Back open | Affected frames |
|---|---:|---:|---:|---:|
| 12 | 287 | 288 | 290 | 3 |
| 12 | 311 | 312 | 314 | 3 |
| 12 | 317 | 318 | 320 | 3 |
| 12 | 638 | 639 | 641 | 3 |
| 12 | 653 | 654 | 656 | 3 |
| 12 | 1916 | 1917 | 1919 | 3 |
| 21 | 600 | 600–601 | 603 | 3 |

In clip 12, the eye compresses for one frame, becomes a line for one frame, then expands for one frame. **Three affected frames equal 100 ms.** Five displayed poses include both open bookends. In clip 21 the officer snaps straight to a closed line for two frames and partially opens for one. The final strip shows a separate one-frame closure at F638 that leads into a smile. I excluded it from the seven-blink count because it changes expression. Sustained happy arcs also do not count as blinks.

![Consecutive source frames for seven blinks and one expression change](Analysis/people/timing.jpg)

The closures at F312 and F318 are six frames apart, or 0.20 s. This is a double blink. These examples establish timing for specific gestures. They do not establish a regular blink frequency across the series.

## 2. Suggested reconstruction settings

**These are design choices inferred from the measurements.** No project file was available to verify how the original artists built the characters.

- **Body.** Start with a 3.2-head figure. If the crown-to-chin height is 300 px, draw the full figure about 960 px tall. Place the base of the torso near 1.9 head heights from the crown and use the remaining 1.3 heads for legs. The torso split is a proposed rig setting.
- **Face.** For a 300 px wide head using the prisoner as a model, start at 6 px on top, 8 px on the right, 22 px under the chin and 14 px on the left. Interpolate the other clock positions smoothly. Try a dark outer silhouette with a slightly smaller pale face shifted up and right. Adjust by eye for the camera angle. The method that produced the original rim is unknown.
- **Eyes.** Place the centers 78 px apart on a 300 px head. For a centered front view that gives x positions of 111 and 189 px from the left edge. Start each oval at 27 px wide, leaving 51 px of clear space. Rotate the pair together when the head tilts.
- **Blink.** At 30 fps key open, compressed, line, compressed, open on frames 0–4. Try 35% eye height for the compressed drawing. Keep the horizontal spacing fixed. The compression percentage is a suggested value. For the officer variation, use open, line, line, partial, open.

## Source key

| No. | Video ID | Title |
|---|---|---|
| 06 | R-mWVMM-LAs | Why Samurai Feared The Flying Thunder |
| 12 | HxqtHI62otM | The Pink Prison Cell Experiment |
| 17 | LC8hYwUZ-kU | Why the Second Draw Always Wins |
| 21 | nzbkkEZFM8g | The Burglar Who Only Moved Furniture |
| 22 | 0m6G8pDtzNs | The Job Nobody Wants in Japan |
| 25 | jpFJ8Z_F-qU | This Knight Found the Ultimate Loophole |
| 28 | hdhggSABEws | The Scientist’s Insane Time Test |

## 3. Camera movement in the long takes — measurements

**Scope.** These are the ten stretches of at least ten seconds in nine references from the conservative shot review. Hard cuts, fades and uncertain edits all break a stretch. The boundaries below are the first and last sampled pictures, so they can differ by one frame from an exclusive end time. The footage can contain hidden edits. This analysis covers the reference films, not the jet animatic.

**What the numbers mean.** I measured how the picture moves. A shot can push straight toward an object with almost no motion at the center. Read the speed and scale columns together. A pan to the right usually sends scenery left. An object doubling in width can result from moving closer, changing focal length, scaling a layer or a combination. The video alone does not give physical speed in meters per second or focal length in millimeters.

### Three fixed landmarks measured by eye

These checks use 360 × 640 copies, at 30 fps, with zero-based source frame numbers. Allow a few pixels of uncertainty at the edges. The frame strips below are cropped vertically and retain the original horizontal pixel scale of the copies.

**16 · Button town, F295–365, 9.83–12.17 s.** Follow the white lamppost cap behind the right guard. Every ten frames its center is approximately at x = 253, 244, 218, 176, 137, 119, 115, 119 px. The scenery travels 134 px left overall, or 37% of a screen width. The move reframes from the button to the guard while the camera closes in.

- Horizontal speeds in successive thirds of a second, rounded to px/s, are **27, 78, 126, 117, 54, 12 left, then 12 right**. The last 4 px of motion are small enough to treat as settling.
- From F295 to F355, cumulative progress toward the leftmost position is about **0%, 7%, 25%, 56%, 84%, 97%, 100%**. The slow start and finish are visible in the actual positions. The moving cup is a poor camera marker.
- The separate whole-image estimate for the same seven intervals gives center speeds of 37, 101, 144, 126, 60, 16 and 12 px/s. These include vertical motion and use features at several depths.

![Lamppost moving left as the framing tightens on the guard](Analysis/camera/a16.jpg)

**22 · Office, F1495–1540, 49.83–51.33 s.** The outer width of the wall-mounted fire alarm is about 25, 30, 49, 78, 105 and 113 px at F1495, 1505, 1515, 1525, 1535 and 1540. That is **about 4.5× larger over 1.50 s**. The first five measurements are ten frames apart. The last step spans only five frames. The corresponding width growth rates are about 15, 57, 87, 81 and 48 px/s. The push builds speed, then tapers before the face enters.

![Alarm housing enlarging across six frames](Analysis/camera/a22.jpg)

**26 · Bridge, F252–294, 8.40–9.80 s.** The sign across the bridge shrinks from about 253 to 46 px wide, **ending at 18% of its original width**. At six-frame intervals the widths are roughly 253, 235, 188, 137, 98, 73, 57, 46 px. The largest absolute change is in the middle. The frame continues to open after this sample, so the last measurement does not establish a complete stop.

![Bridge sign getting smaller as both armies enter view](Analysis/camera/a26.jpg)

### All ten stretches — optical tracking estimates

The estimates below use dominant image motion. The landmark checks above isolate fixed objects. The automated pass may also follow a large character or prop. This matters most during the explosion, flying fragments, deep perspective changes and foreground wipes.

- **Speed** is apparent travel at screen center in pixels per second on a 360 × 640 copy. Multiply by three for 1080 × 1920. Divide by 360 for screen widths per second. Typical is the median. Fast is the 90th percentile, not a single-frame maximum. Both include holds.
- **In and out** are the largest and smallest local scale factors over a fully tracked one-second window. Times after “at” are window starts in seconds from the beginning of the clip. A value of 0.25× means features shrink to one quarter of their previous size in that second. These are separate moments, not a ratio for the entire take.
- **Valid** is the percentage of frame pairs passing the tracking checks, rounded to whole percentages. Missing windows are left out. Follow the title links for visual strips with frame numbers.

| Clip | Seconds | Valid | Typical px/s | Fast px/s | In · 1 s | Out · 1 s |
|---|---:|---:|---:|---:|---:|---:|
| [03 · The Strangest Tree of World War I](Analysis/camera/03_1283.jpg) | 42.77–61.50 | 93% | 23 | 173 | 5.13× at 48.40 | 0.64× at 50.57 |
| [19 · Why Cashiers Keep Winning The Lottery](Analysis/camera/19_986.jpg) | 32.87–51.07 | 100% | 18 | 342 | 2.33× at 49.03 | 0.24× at 44.77 |
| [09 · How One Cart Stopped an Entire Army](Analysis/camera/09_435.jpg) | 14.50–28.73 | 91% | 68 | 230 | 3.22× at 15.43 | 0.34× at 20.10 |
| [06 · Why Samurai Feared The Flying Thunder](Analysis/camera/06_1173.jpg) | 39.10–53.03 | 89% | 58 | 162 | 1.49× at 51.53 | 0.90× at 51.77 |
| [06 · Why Samurai Feared The Flying Thunder](Analysis/camera/06_589.jpg) | 19.63–32.27 | 100% | 13 | 56 | 1.42× at 19.63 | 0.90× at 20.60 |
| [16 · The Town Built Around a Button](Analysis/camera/16_0.jpg) | 0.00–12.20 | 93% | 12 | 112 | 1.91× at 7.13 | 0.47× at 2.70 |
| [26 · An Unstoppable Spear vs an Unbreakable Shield](Analysis/camera/26_0.jpg) | 0.00–11.77 | 90% | 41 | 114 | 1.29× at 0.67 | 0.26× at 8.70 |
| [22 · The Job Nobody Wants in Japan](Analysis/camera/22_1495.jpg) | 49.83–60.47 | 97% | 68 | 159 | 4.29× at 50.10 | 0.21× at 51.67 |
| [24 · Levels of Pirate Cannonballs](Analysis/camera/24_210.jpg) | 7.00–17.47 | 80% | 66 | 210 | 1.58× at 15.37 | 0.53× at 7.47 |
| [20 · He Could Spot Winning Tickets Just by Looking](Analysis/camera/20_961.jpg) | 32.03–42.37 | 100% | 5 | 362 | 2.67× at 39.43 | 0.37× at 41.13 |

### How the moves ease

The green curve measures center speed. The orange curve measures change in scale. Above the middle line means enlargement, below means shrinkage. A rate of +1 means doubling in one second if sustained. Each row begins at its listed frame. The horizontal grid is one second. The display caps speed at 600 px/s and scale rate at ±3 doublings/s. The CSV keeps uncapped values. Gaps indicate weak tracking.

![Motion and scale curves across ten long shots](Analysis/camera/curves.png)

**A hold can be part of a moving shot.** In clip 20, the ticket grid is nearly still while its numbers change. Starting at F1171, nine successive ten-frame intervals give center speeds of **1 → 175 → 382 → 483 → 74 → 0 → 386 → 644 → 102 px/s**. The scale grows during the first burst and shrinks during the second. A single average would hide both the pause and the reversal.

**A slower landing.** In clip 19 from F1441 to F1531, the center speeds in consecutive half-seconds are **11 → 276 → 601 → 580 → 111 → 9 px/s**. Speed builds for about a second, stays high for roughly another second and drops toward rest. These timings describe this section only.

**Method.** I tracked up to 340 corners per adjacent pair with pyramidal Lucas–Kanade flow, excluded the caption band at rows 409–492 when selecting points and rejected inconsistent forward/backward tracks. A robust similarity fit estimated translation about frame center, uniform scale and roll. Valid fits required at least 16 inliers, 45% support, six occupied cells in a 4 × 5 grid, an inlier hull over 12% of the image and scale between 0.8 and 1.2 per frame. **3,743 of 3,994 pairs** passed. Speed is the magnitude of the mean translation vector over six consecutive frame steps, multiplied by 30. Scale factors multiply across frames. The six-step and one-second windows slide one frame at a time. No missing frames are interpolated.

[Motion data by 0.20 s window](Analysis/camera/motion.csv) · [Per-frame estimates and visual strips](Analysis/camera/) · [Tracking code](Analysis/motion.py) · [Summary calculations](Analysis/camera_report.py)

## 4. Camera settings to try — interpretation and guesses

These are suggestions for our C++ camera. The source curves, lens, rig, distances and easing functions are unknown.

1. **For a two-second reframe**, start with the lamppost timing. Place position keys at frames 0, 10, 20, 30, 40, 50 and 60 using 0, 7, 25, 56, 84, 97 and 100% of the planned travel. Interpolate smoothly without overshoot. For a rightward move, watch a fixed background point travel left. If using a single curve, try cubic smoothstep as a rough approximation.
2. **For an insert**, size the clue at its start and finish before choosing the lens. Try 1.5 seconds to grow a small object to about 4.5× its initial size. Animate the logarithm of scale for a smooth change in relative size. Compare the result against the alarm strip. If depth matters, move the camera so nearer scenery crosses the frame faster.
3. **For a geography reveal**, reverse the scale change while keeping a central landmark visible. Try a pullback to one fifth over 1.4 seconds, then allow time to read the surrounding space. A subject near the camera will shrink more than distant scenery.
4. **For the jet**, let the hook stay readable through all three misses. Use the fast pullback to explain clearance at takeoff. Ease to a near-hold on the pilot before the wave. Do not apply the same move speed to the hook, the whole aircraft and the face.
