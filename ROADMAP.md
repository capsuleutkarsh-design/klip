# KLIP Roadmap

Ideas for making KLIP more advanced, so we can pick the next job from here. Nothing below is started unless it
says so. Sizes are rough: **S** = a session or two, **M** = a few sessions, **L** = a big project.

Released so far: **0.2.0** (2026-12-03): Resolve-style UI, transitions and effects packs, fancy titles, Effects
panel, workspaces, export presets, Timecode/Frames switch, Windows installer.

---

## Next up (chosen 2026-12-03)

### 1. Colour that competes with Premiere and Resolve
- [ ] **LUT effect (S):** load `.cube` / `.3dl` LUTs as an effect with an intensity slider. OpenColorIO (already
  in KLIP) reads LUT files, so it's mostly UI.
- [ ] **Color panel (M):** lift / gamma / gain / offset wheels with luma sliders, on the Color page, like
  Resolve's primaries or Premiere's Lumetri.
- [ ] **Curves (M):** RGB + per-channel curves, plus hue-vs-hue, hue-vs-sat and luma-vs-sat curves.
- [ ] **HSL qualifier (M):** pick a colour range in the viewer and correct only that (skin, sky); show the matte.
- [ ] **Basic correction (S):** white balance with an eyedropper, exposure, contrast, highlights, shadows,
  whites, blacks, vibrance.
- [ ] **Scopes upgrade (S):** vectorscope with skin-tone line, RGB parade, histogram; side-by-side scopes.
- [ ] **Compare views (S):** split-screen before/after and wipe compare in the viewer; grab stills to compare.
- [ ] **Colour presets (S):** save and reuse a grade; copy a grade from one clip to others.

### 4. Audio that matches the track headers
- [ ] **Solo (S):** real solo on audio tracks (the **S** button the mockup had).
- [ ] **Track volume and pan (S):** per-track gain and pan, keyframable, shown in the track header.
- [ ] **Audio mixer panel (M):** one strip per track with fader, pan, mute/solo and a meter; a master bus.
- [ ] **Audio effects (M):** parametric EQ, compressor / limiter, noise reduction, de-esser, reverb.
- [ ] **Clip gain and fades (S):** drag clip volume up/down on the timeline; fade handles on clip corners.
- [ ] **Ducking (M):** lower music automatically under dialogue.
- [ ] **Sync by waveform (M):** line up external audio with camera audio automatically.
- [ ] **Voice-over recording (S):** record straight onto a track (the record button exists; finish the flow).

### 6. Speed and smoothness
- [ ] **Hardware decoding (M):** decode H.264 / HEVC / AV1 on the GPU (NVDEC, Intel QSV, D3D11VA through
  FFmpeg) so 4K and long-GOP footage play smoothly.
- [ ] **Real proxies (M):** one click makes small proxy files (ProRes Proxy / H.264); edit with them, export
  with the originals; a proxy on/off toggle in the viewer.
- [ ] **Speed ramps (M):** a speed curve on a clip (slow-fast-slow), with frame blending.
- [ ] **Optical-flow slow motion (L):** smooth in-between frames for slow motion (RIFE or similar).
- [ ] **Freeze frame and reverse (S):** quick actions on the clip menu.
- [ ] **Background render (M):** render the timeline in the background while editing; a render-cache bar.
- [ ] **Faster startup and big projects (S):** profile loading, thumbnail and waveform caching.

---

## Later

### Masks, roto and VFX
- [ ] **Bezier masks (M):** draw on the viewer, feather, expansion, keyframes; limit any effect inside/outside.
- [ ] **Tracking import (M):** read tracks from Automated Tracker / 2d-tracker (Nuke and AE formats) and pin text,
  effects and masks to them.
- [ ] **Point and planar tracker (L):** built-in tracking for quick jobs.
- [ ] **Stabilizer (M):** smooth shaky shots (like Warp Stabilizer), with crop-to-fill.
- [ ] **Better keying (M):** improved chroma key with spill suppression, edge softness and a matte view.
- [ ] **Motion blur (S):** for animated transforms and titles.
- [ ] **Lens flares, light rays, particles (M):** generator effects for VFX shots.
- [ ] **Adjustment layers (S):** a clip that applies its effects to everything below it.

### AI features
- [ ] **Auto captions (M):** speech to subtitles with Whisper, offline; edit them on a subtitle track.
- [ ] **Scene-cut detection (S):** split a long clip at every cut.
- [ ] **Background removal (M):** reuse Contour VFX's matting (SAM / ViTMatte) as an effect.
- [ ] **Auto reframe (M):** keep the subject in frame when changing 16:9 to 9:16.
- [ ] **Smart silence removal (S):** cut silent parts out of talking-head footage.
- [ ] **Upscale and denoise (L):** AI upscaling and video noise reduction.

### Editing workflow
- [ ] **Three-point editing (S):** insert / overwrite buttons on the source viewer, track targeting.
- [ ] **Trim mode (M):** dual-viewer trim with live preview of both sides of a cut.
- [ ] **Match frame and replace edit (S).**
- [ ] **Compound / nested clips UI (S):** make a nest from a selection; open it in a tab.
- [ ] **Multicam improvements (M):** sync angles by audio, live switching while playing.
- [ ] **Markers panel (S):** list, colour and jump between markers; export them.
- [ ] **Effect presets and favourites (S):** save effect stacks; star effects in the Effects panel.
- [ ] **Title templates (S):** lower thirds, end cards and subtitles styles you can reuse.
- [ ] **Shapes (S):** rectangles, circles, lines and arrows as graphics.
- [ ] **Keyboard layouts (S):** Premiere and Resolve shortcut presets; a printable cheat sheet.

### Media and project
- [ ] **Relink media (S):** find moved files in one step.
- [ ] **Bins with thumbnails and metadata (S):** better Project panel icon view, columns for codec, size, colour space.
- [ ] **Media cache manager (S):** see and clear cache and proxy space.
- [ ] **Camera RAW (L):** BRAW, R3D, ARRIRAW (needs vendor SDK licences).
- [ ] **Project versions and auto-save history (S).**

### Pipeline and exchange
- [ ] **XML / EDL / AAF (M):** exchange edits with Premiere, Resolve and Avid (via OpenTimelineIO adapters).
- [ ] **Render queue (S):** queue many exports; export in the background.
- [ ] **Send to Nuke / Blender (M):** export a shot with its clips and timing for VFX.
- [ ] **Slate integration (M):** publish renders and versions to Slate's shot tracking.

### Interface
- [ ] **Light theme and UI scaling (S):** a KLIP Light theme; interface size setting for 4K screens.
- [ ] **First-run sample project (S):** a short demo project so new users can try things at once.
- [ ] **Hindi and other languages (M):** translate the interface.
- [ ] **In-app tips (S):** short tooltips and a "what's new" screen after updates.

### Release quality
- [ ] **Code signing (S):** sign the installer so Windows SmartScreen stops warning.
- [ ] **Update check (S):** tell users when a new version is on GitHub.
- [ ] **Crash reports (M):** send crash dumps to us (KLIP's own server or GitHub), opt-in.
- [ ] **Long-project testing (M):** 30+ minute timelines, many tracks, before 1.0.
- [ ] **User guide (M):** a docs page on the website with short how-to videos.

### Platform
- [ ] **Qt 6 port (L):** needed for long-term support and better HiDPI.
- [ ] **macOS and Linux builds (L).**
