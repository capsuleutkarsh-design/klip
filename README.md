<img src="klip-logo.png" width="128" alt="KLIP Video Editor logo">

# KLIP Video Editor

KLIP Video Editor is a free, open source non-linear video editor for VFX work.

**Based on [Olive Video Editor](https://github.com/olive-editor/olive)** by the Olive Team, licensed under the
[GNU GPL v3](LICENSE). Modified by Utkarsh, 2026. KLIP Video Editor is an independent fork and is not affiliated with or
endorsed by the Olive Team. Its source code is available under the same GPL v3 license.

## Download

Get the latest version from **[Releases](https://github.com/capsuleutkarsh-design/klip/releases/latest)**:

- **Windows 10 or 11 (64-bit):** `KLIP-Video-Editor-Setup-<version>.exe`

Run the setup and follow the steps (install for everyone or just you, optional desktop shortcut, `.ove` files open
with KLIP). `SHA256SUMS.txt` in the release has the checksum. Website: https://capsuleutkarsh-design.github.io/klip/

KLIP is in beta. Save your work often.

## Screenshots

**Editing**

![KLIP: editing](screenshots/editing.webp)

**Effects panel**

![KLIP: effects](screenshots/effects.webp)

**Color, with scopes**

![KLIP: color](screenshots/color.webp)

**Compositing with nodes**

![KLIP: compositing](screenshots/compositing.webp)

## Changes from Olive
- Renamed to KLIP Video Editor (app name, window title, `klip.exe`, About box). Earlier name: Prismatte.
- **Transitions pack** (11 new, each with settings and an audio crossfade): Wipe, Slide (push / slide in /
  slide out), Iris (circle / diamond / square), Clock Wipe, Zoom, Blur Dissolve, Whip Pan, Glitch, Spin,
  Light Leak, Luma Fade. Code in `app/node/block/transition/klip/`, shaders in `app/shaders/klip_*.frag`.
- **Effects pack** (11 new): Glow, Sharpen, Vignette, Film Grain, VHS, Letterbox, Color Adjust (exposure,
  contrast, saturation, temperature, tint, gamma), Chromatic Aberration, Lens Distortion, Camera Shake, and
  ST Map (apply lens undistort/redistort maps from a camera tracker). Code in `app/node/filter/klip/`,
  shaders in `app/shaders/klip_*.frag`.
- **Fancy text** in the Text tool (all off by default, older projects look the same): outline, soft
  drop shadow, gradient fill, background box for lower thirds; In/Out animations: Fade, Slide Up, Zoom,
  Wipe, Typewriter, Letters Fade, Letters Slide Up, Letters Pop.
- **KLIP Dark theme** (new default; Olive Dark/Light still in Preferences): deeper charcoal panels, coral
  accent from the logo, rounded controls, slim scrollbars and splitters, accent tab underline.
- **Effects panel** (Premiere-style, tab next to Project): every transition and effect in folders
  (Video Transitions, Video Effects by category, Audio Effects), live search, descriptions on hover.
  Double-click applies to the selected clips; drag an effect onto a clip, or a transition onto either
  end of a clip.
- **Workspaces** (Resolve-style page bar along the bottom, Window > Workspaces, Alt+Shift+1-5): Editing,
  Effects (Effect Controls + curves, Effects column), Color (scopes + Effect Controls column), Audio (wide
  meters), Compositing (large Node Editor). Window > Reset to Default Layout = Editing.
- **Built-in export presets**: YouTube 1080p, YouTube 4K, Vertical 9:16 (Reels / TikTok / Shorts, cropped to
  fill), Square 1:1, ProRes Master, EXR Image Sequence (VFX).
- New KLIP logo and icons (redraw with `python app/packaging/make_logo.py`).
- Automatic crash reporting to Olive's servers is disabled.
- Crash fixes for these Olive issues:
  [#2261](https://github.com/olive-editor/olive/issues/2261) / [#2400](https://github.com/olive-editor/olive/issues/2400) trimming empty space at the start of a track,
  [#2233](https://github.com/olive-editor/olive/issues/2233) ripple-deleting clips with crossfades,
  [#2349](https://github.com/olive-editor/olive/issues/2349) negative clip speed,
  [#2247](https://github.com/olive-editor/olive/issues/2247) dropping a clip with an In point but no Out point.
  [#2354](https://github.com/olive-editor/olive/issues/2354) saving a multi-sequence project as OTIO (with a regression test),
  [#2342](https://github.com/olive-editor/olive/issues/2342) pausing while frame renders are being cancelled,
  [#2353](https://github.com/olive-editor/olive/issues/2353) node editor drag after its context is removed.
- OTIO export now keeps transition in/out offsets instead of writing a blank transition.
- OTIO export holds a Retainer on what it writes instead of calling possibly_delete() afterwards:
  OTIO frees an object when its last Retainer goes, and writing JSON briefly retains it, so the old
  code freed everything twice. This was the real cause of the OTIO save crashes.
- Speed/Duration: 0% (freeze frame) with speed and duration linked keeps the clip length instead of
  collapsing it to one frame.

## Building on Windows
Run `build.bat` from the parent folder (needs Visual Studio 2022, CMake, Ninja and Olive's prebuilt
dependencies extracted to `deps\install`), then `run.bat`.

---

*Original Olive README follows.*

# Olive Video Editor [![Build status](https://github.com/olive-editor/olive/workflows/CI/badge.svg?branch=master)](https://github.com/olive-editor/olive/actions?query=branch%3Amaster)

Olive is a free non-linear video editor for Windows, macOS, and Linux.

![screen](https://olivevideoeditor.org/img/020-2.png)

**Discover more:** [Website](https://www.olivevideoeditor.org/) | [Binaries](https://olivevideoeditor.org/download) | [Patreon](https://www.patreon.com/olivevideoeditor) | [Wiki](https://github.com/olive-editor/olive/wiki/Overview-Guide) | [Community Discord (Unofficial)](https://discord.gg/4Ae9KZn)

**NOTE: Olive is alpha software and is considered highly unstable. While we highly appreciate users testing and providing usage information, please use at your own risk.**

## Binaries

- [0.1.0 alpha](https://github.com/olive-editor/olive/releases/tag/0.1.0)
- [0.2.0 unstable development build](https://github.com/olive-editor/olive/releases/tag/0.2.0-nightly)

## Support Olive

Please consider supporting Olive:

<a href="https://www.patreon.com/olivevideoeditor" title="Become a Patron">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="https://github.com/user-attachments/assets/f6fda794-a64f-46a7-86bd-9631207bf071" width="200" height="63">
    <source media="(prefers-color-scheme: light)" srcset="https://github.com/user-attachments/assets/646de54d-1451-4873-b6b2-c63790a4671a" width="200" height="63">
    <img alt="The Patreon logo" src="https://github.com/user-attachments/assets/2bcca96f-8462-4904-b879-f64b42e07567" width="200" height="63">
  </picture>
</a>

## Compiling from Source:

Compiling instructions for Windows, macOS, and Linux can be found [on the main site](https://olivevideoeditor.org/compile).
