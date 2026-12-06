# Open Print Studio Mobile — Android completion plan

This plan tracks the work required to turn the pinned community app into a complete Android slicer. It deliberately separates an installable APK from a usable slicer and from a hardware-validated release.

## Baseline and source of truth

- Upstream: `angelo-hub/orcaslicer`
- Pinned audit revision: `27e37d759cad2987abee6a76a63b47e1e26c177b`
- License: AGPL-3.0-or-later (verify all bundled third-party notices at release)
- App: Expo / React Native in `mobile/apps/orca`
- Native bridge: Nitro in `mobile/packages/orca-core`
- Slicing façade: `src/mobile/core`
- Slicing engine: existing OrcaSlicer `libslic3r`
- Android baseline workflow: `.github/workflows/orca-mobile-android-baseline.yml`

## Important distinctions

The upstream Android core build script and dependency recipe exist at the pinned revision. The Android Nitro package also has Gradle/CMake scaffolding and a JNI load adapter. The React Native app deliberately resolves `OrcaViewport.android.ts` to a placeholder. The real 3D renderer is currently iOS-only (Objective-C++ / Metal), and the Android viewport spec is not registered as a native Android HybridView. Therefore a successful APK build alone is not acceptance of the Android port.

The pinned upstream README says Android core builds and the app runs with a placeholder 3D view. The parent issue #23 contains some older introductory wording that predates the Android scaffolding in this pinned snapshot; use the checked-in source and current workflow results as evidence.

## Workstreams and acceptance gates

### A. Reproducible upstream baseline

- [ ] Build Android core with NDK 27.1 for arm64-v8a.
- [ ] Verify merged `libOrcaCore.a` and public façade headers are staged in the Nitro package.
- [ ] Install workspace dependencies from the lockfile and generate Nitro bindings.
- [ ] Expo-prebuild Android and assemble a debug APK.
- [ ] Upload APK and core artifacts with checksums / source SHA.
- [ ] Record exact failed step and fix the pipeline before changing app behaviour.

**Acceptance:** green CI run for the pinned source SHA and a downloadable debug APK. This is not yet Open Print Studio and does not prove on-device slicing.

### B. First Android native app and platform behaviour

- [ ] Confirm Nitro core HybridObject registration and Kotlin package autolinking.
- [ ] Confirm Android app launches and creates the native Orca session without throwing.
- [ ] Implement Android content URI / Storage Access Framework import for STL, OBJ, STEP, AMF and 3MF; do not assume every picker result is a `file://` URI.
- [ ] Implement export/share of G-code and project files through Android content providers.
- [ ] Replace iOS-only APIs and config plugins with platform-specific Android equivalents or guarded implementations.
- [ ] Configure cleartext / TLS local printer networking deliberately, with scoped network security rather than a broad insecure default.
- [ ] Test process recreation, background/foreground transitions, cancellation and storage cleanup.

**Acceptance:** on-device app can import a model/project, load profiles, slice through the existing C++ façade and export G-code without the 3D view.

### C. Shared viewport renderer extraction

The iOS renderer currently owns Metal resources and draw submission in `mobile/packages/orca-core/ios/OrcaViewportRenderer.mm`, while the Swift Nitro view owns camera gestures and props. It reads geometry through `SessionRegistry`, `Session::mesh()` and `Session::preview()`; geometry should never cross the JS bridge.

- [ ] Define a renderer-independent scene snapshot / draw-data contract in C++.
- [ ] Move camera math, bed/model/toolpath geometry preparation, layer/time filtering, preview colour calculation, picking and object-drag math into portable C++.
- [ ] Keep GPU resource creation, upload, draw submission and surface lifecycle in backend implementations.
- [ ] Refactor the current Metal renderer to consume the shared renderer core before writing Vulkan, preserving iOS behaviour.
- [ ] Add deterministic host tests for camera transforms, layer filtering, picking rays and scene extraction.

**Acceptance:** iOS renderer still passes existing visual/interaction regression tests and the shared core compiles without Apple or Android graphics headers.

### D. Android Vulkan viewport

- [ ] Add Android Nitro HybridView registration and Kotlin view lifecycle.
- [ ] Implement Vulkan 1.1 surface/device/swapchain creation and recreation across pause/resume, rotation and surface loss.
- [ ] Implement shader pipeline, descriptor/layout setup, depth/MSAA strategy, frame synchronization and robust device-loss handling.
- [ ] Upload model meshes and toolpath buffers from the shared scene data; do not copy geometry through JavaScript.
- [ ] Render build plate, objects, supports/mesh where provided, travel/extrusion segments and preview colours.
- [ ] Port camera orbit, two-finger pan, pinch-to-zoom, fit, object picking, move/rotate/scale gestures.
- [ ] Bound GPU memory and release buffers when sessions, scenes or surfaces change.
- [ ] Provide an explicit unsupported-device/error state rather than silently showing a fake preview.

**Acceptance:** same model and G-code preview data render correctly on at least two physical arm64 Android devices with Vulkan 1.1; camera and object manipulation work and survive lifecycle changes.

### E. Memory, performance and reliability

- [ ] Implement Android memory-pressure callbacks and a predictable low-memory recovery path.
- [ ] Bound slicing worker threads and avoid UI-thread slicing.
- [ ] Avoid duplicate native session creation and ensure cancellation is thread-safe.
- [ ] Profile large 3MF projects and long toolpaths; set safe limits based on measured devices.
- [ ] Test background/foreground and repeated import/slice/export loops.

**Acceptance:** no native leaks or unbounded memory growth in repeatable stress tests; UI remains responsive during slicing.

### F. Product integration and printer workflows

- [ ] Apply Open Print Studio name, icon, splash, typography and orange `#FF7A1A` / charcoal / white-grey theme.
- [ ] Keep Prepare, Preview, Project and Device flows consistent with the desktop product.
- [ ] Integrate Farm Manager as a section of this same app, not a second app.
- [ ] Start with truthful monitoring and only adapter-supported controls; no sample telemetry or pretend acknowledgements.
- [ ] Moonraker and OctoPrint features require end-to-end tests against real targets.
- [ ] Bambu H2D and X1 Carbon need separate protocol research and real-device validation; do not imply upstream support or alter Bambu Handy / printer settings automatically.

**Acceptance:** one branded app with slicing and Farm Manager, and each displayed printer action backed by a tested adapter capability.

### G. Release gates

- [ ] Run native core, Nitro, TypeScript, app unit and Android instrumentation tests.
- [ ] Install and inspect APK on physical devices; record model, Android version and GPU.
- [ ] Verify accessibility, screen sizes, tablet layouts, rotation and offline/error states.
- [ ] Preserve AGPL notices, upstream attribution, corresponding source and dependency licences.
- [ ] Produce signed release build only after all prior acceptance gates pass.

## Current status

- [x] Upstream commit pinned and audited.
- [x] CI baseline workflow added.
- [ ] Baseline workflow green.
- [ ] Android app imported into FarmSlicer source tree.
- [ ] Android slicing validated on device.
- [ ] Android Vulkan viewport implemented and validated.
- [ ] Open Print Studio branding applied to mobile.
- [ ] Farm Manager integrated into the same mobile app.
- [ ] Release candidate validated on physical devices.

No item is marked complete based solely on a source file existing. CI, installation and visual/device validation are recorded separately.
