# Open Print Studio Mobile — Android tablet UX specification

**Status:** design and acceptance specification; not an implementation claim.  
**Product:** OrcaSlicer-based Open Print Studio Mobile, with Farm Manager integrated in the same app.  
**Upstream audit baseline:** `angelo-hub/orcaslicer@27e37d759cad2987abee6a76a63b47e1e26c177b`.

This document prepares the tablet experience before the upstream mobile workspace is integrated. It deliberately does not extend the temporary Kotlin CI scaffold. The product app is the Expo / React Native application and native OrcaSlicer core described in `UPSTREAM_ORCA_MOBILE.md`.

## 1. Tablet-first product principles

- Treat an Android tablet as a first-class target, not a phone layout enlarged to fill the screen.
- Make landscape the primary working orientation for model preparation and toolpath review; support portrait without losing access to essential actions.
- Use available width for simultaneous context: navigation, model/preview workspace and relevant settings.
- Keep touch targets comfortable, with clear spacing and no desktop-only hover interactions.
- Preserve familiar OrcaSlicer concepts and workflows: Prepare, Preview, Project and Device.
- Farm Manager is a destination within the same app and shares printer/job state with slicer workflows.
- Never display fabricated printer telemetry, pretend slicing results or controls that are not backed by implemented capabilities.
- The 3D viewport must show an explicit not-yet-supported state until a real Android renderer is available. A static mock must not be presented as a functioning viewport.

## 2. Adaptive layout classes

Use window size in **dp**, not physical device model names, to select layouts. Re-evaluate when the window changes (rotation, split-screen, freeform resize).

| Window width | Layout class | Expected behaviour |
| --- | --- | --- |
| Below 600 dp | Compact | Single primary pane; navigation may use a bottom bar or compact drawer. |
| 600–839 dp | Medium | Navigation rail plus one main pane; settings can open as a sheet or secondary pane when space permits. |
| 840 dp and above | Expanded | Persistent navigation rail and multi-pane workspace; show editor settings alongside the viewport. |

These are initial design thresholds. Validate them against actual Android window insets and supported devices before treating them as final.

## 3. Navigation and global shell

Primary destinations:

1. **Prepare** — import a model/project, arrange objects and configure slicing.
2. **Preview** — inspect the generated toolpath and layer/time information.
3. **Project** — manage the current project and its objects/files.
4. **Device** — select and inspect a connected printer.
5. **Farm** — multi-printer overview, queues and job status.
6. **Settings** — app, profile, connection and diagnostic settings.

On expanded screens, use a persistent left navigation rail with icon and text labels. Keep the active destination visually obvious. On compact screens, use a compact navigation pattern without hiding critical context. Do not duplicate navigation controls in multiple bars.

The top app bar should contain the current project or destination title, connection/sync state where relevant, and a small number of contextual actions. Destructive actions (delete project, cancel print, remove printer) require confirmation.

## 4. Prepare workspace (landscape)

Recommended expanded arrangement:

- **Left contextual panel:** object/project list and selection.
- **Centre workspace:** 3D viewport occupying the largest share of available width.
- **Right settings panel:** printer, filament and process settings, grouped into collapsible sections.
- **Top action row:** import/add model, arrange, undo/redo and slice action when those capabilities exist.
- **Bottom status strip:** selected printer/profile, validation warnings and slicing state.

The viewport should remain the visual focus. Panels must be resizable or collapsible where practical, and their state should not cause the viewport to collapse to an unusable size. Avoid a permanently fixed three-column layout on medium-width windows.

For portrait, prioritise the viewport and selected-object context. Put detailed settings in a full-height side sheet or dedicated settings destination; preserve a clear way back to the model.

## 5. Preview workspace

- Give the toolpath view the majority of the available area.
- Provide a clearly labelled layer/time scrubber with touch-friendly handles and readable values.
- Group preview controls (colour scheme, feature visibility, layer range) in a side panel on expanded windows and a sheet on compact windows.
- Keep estimated time, filament use and warnings visible without covering the model.
- Distinguish unavailable values from zero values.
- Support pinch zoom, one-finger orbit and two-finger pan only when the real native viewport implements them; provide accessible alternative controls where possible.

## 6. Farm Manager and Device

Expanded Farm view:

- Left or top region: printer list with explicit online/offline/unknown states.
- Main region: selected printer status and current job.
- Secondary region: queue and recent job history.
- Status cards should show last-updated time and stale/disconnected state, not silently preserve old values as current.
- Use capability-driven actions. Pause, resume, cancel, upload and start must only appear when the selected adapter reports support and the action is implemented and tested.
- A camera tile is shown only when a supported stream is available; otherwise explain that no camera feed is configured.
- Do not imply Bambu network-control support from slicing-profile availability.

On compact windows, use a printer list followed by a printer detail screen. Preserve the same data and action semantics across sizes.

## 7. Touch, accessibility and input

- Aim for Android touch targets of at least 48 × 48 dp for primary interactive controls.
- Keep important actions away from system gesture edges and respect display cut-outs, status/navigation bars and IME insets.
- Provide visible focus for keyboard, mouse and trackpad users; tablets may be used with accessories.
- Support hardware keyboard navigation and Escape/back behaviour for dismissing sheets and returning from detail views.
- Use content descriptions for meaningful icons; do not rely on colour alone for printer or job state.
- Respect system font scaling. Long labels and translated strings must wrap or reflow rather than clip.
- Keep contrast legible in bright workshop lighting and support the product's orange `#FF7A1A`, charcoal and neutral palette without using orange as the only status signal.

## 8. Window, lifecycle and reliability behaviour

- Reflow on rotation and live window resizing without losing the current project, selected object, printer or job context.
- Avoid assuming the app always occupies the full screen; test split-screen and freeform windows where supported.
- Preserve unsaved project changes and clearly report save failures.
- Handle app backgrounding during slicing, import/export and printer monitoring without duplicate native sessions or stale UI.
- Show explicit loading, empty, permission-denied, offline, disconnected and error states.
- Do not keep a misleading live-looking printer status when telemetry is stale.
- Keep expensive slicing and native rendering off the UI thread.

## 9. Physical-device test matrix

At minimum, validate on physical Android hardware from two different device classes:

| Test class | Minimum validation |
| --- | --- |
| 8–9 inch tablet | Compact/medium transition, landscape Prepare and Preview, portrait reflow, touch accuracy. |
| 10–11 inch tablet | Expanded multi-pane layout, keyboard/trackpad if available, split-screen resizing. |
| Large tablet (12 inch or larger), if available | Wide layout balance, panel sizing, viewport space and accessibility scaling. |

Record for every test: device model, Android version, screen resolution/density, available window width in dp, GPU/Vulkan support, app build SHA and test outcome.

### Required scenarios

- [ ] First launch and permission-denied recovery.
- [ ] Rotate portrait ↔ landscape on every primary destination.
- [ ] Resize in split-screen/freeform mode where supported.
- [ ] Import STL, OBJ, STEP, AMF and 3MF through Android document/content URIs.
- [ ] Open, edit, save and export a project without losing state.
- [ ] Slice a representative small model and a large project; keep the UI responsive.
- [ ] Inspect a real toolpath preview; verify camera gestures and layer controls.
- [ ] Navigate Farm Manager with no printers configured, one printer and multiple printers.
- [ ] Simulate disconnect, stale telemetry, reconnect and unsupported printer actions.
- [ ] Background and resume during import, slicing and printer monitoring.
- [ ] Test large system font, TalkBack labels, keyboard focus and touch target sizes.
- [ ] Repeat import/slice/preview/export cycles and check memory stability.

## 10. Definition of tablet-ready

The Android app is not tablet-ready merely because it installs or launches.

Tablet acceptance requires:

1. The actual OrcaSlicer-based mobile app and native core are integrated, not the temporary Kotlin shell.
2. Prepare and Preview reflow correctly across compact, medium and expanded window classes.
3. Landscape is a productive working layout; portrait remains usable.
4. The Android viewport is a real renderer, with model and toolpath data, camera gestures and lifecycle handling—not a placeholder.
5. File import/export works with Android content URIs.
6. Farm Manager displays truthful live state and only tested, capability-supported actions.
7. The physical-device test matrix and required scenarios are recorded as passing.
8. No unresolved critical crashes, data-loss issues, accessibility blockers or severe performance regressions remain.

## 11. Work sequencing

To avoid rework, follow this order:

1. Build and validate the pinned upstream baseline.
2. Import the upstream app/core into FarmSlicer while preserving provenance and licence notices.
3. Implement Android file/lifecycle/native-core behaviour.
4. Extract renderer-independent scene and interaction logic, then implement the Android Vulkan viewport.
5. Apply this adaptive tablet layout to the real React Native app.
6. Integrate Farm Manager and tested printer adapters.
7. Run the physical tablet matrix, fix defects and only then prepare a signed release.

This is a design/acceptance document. It does not mark any implementation, APK, renderer, printer integration or device test as complete.
