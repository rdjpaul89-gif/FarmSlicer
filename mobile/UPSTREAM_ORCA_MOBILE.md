# Orca Mobile upstream adoption record

## Pinned baseline

- Upstream repository: https://github.com/angelo-hub/orcaslicer
- Upstream project: Orca Mobile (community project; unofficial and not endorsed by OrcaSlicer maintainers)
- Audited branch: `main`
- Audited commit: `27e37d759cad2987abee6a76a63b47e1e26c177b`
- Upstream licence reported by GitHub: AGPL-3.0
- Audit date: 2026-12-06
- App workspace: `mobile/`
- Expo / React Native app: `mobile/apps/orca`
- Nitro native package: `mobile/packages/orca-core`
- C++ mobile façade: `src/mobile/core`
- Slicing engine: `libslic3r` and its in-tree dependencies

This is an audit pin, not yet an imported source tree or a claim that Open Print Studio Mobile has been built. Update this pin only after reviewing upstream changes and recording the new baseline.

## Android state at the pinned baseline

The upstream mobile README explicitly marks Android **in progress**. At the pinned commit, an Android core build script and dependency recipe exist, as do early Android Nitro Gradle/CMake scaffolding files. The README says the core builds and the app runs with a placeholder in place of the 3D view. The Vulkan viewport and remaining Android port are tracked upstream in issue #23. The issue's opening summary still describes an earlier pre-Android-module state, so the README and pinned source tree are the better description of what is present.

The documented Android requirements and commands for the native core and app bootstrap are:

- Android SDK, NDK 27.1, JDK 17 or newer
- Android 10 minimum
- arm64-v8a only
- From upstream repository root: `./scripts/build_android_core.sh -x`
- Copy the generated `build/android-core/.` into `mobile/packages/orca-core/android/libs/OrcaCore/`
- From `mobile/apps/orca`: `pnpm expo prebuild --platform android` then `pnpm expo run:android`

The upstream README lists Moonraker and OctoPrint device integrations. It explicitly lists Bambu Lab network control as unsupported; Bambu profiles can be used for slicing, but G-code transfer is via desktop or SD card. Do not advertise broader printer control until independently implemented and tested.

## Integration approach

1. Keep this upstream commit pinned as the reproducible reference.
2. Preserve the upstream mobile workspace and its history/attribution when importing it; do not flatten or rewrite upstream provenance.
3. Verify whether FarmSlicer shares a compatible OrcaSlicer source ancestry before attempting a merge. The community fork is a very large repository, so do not copy its complete tree blindly.
4. Bring in the mobile-owned paths and the exact source/core changes they depend on, keeping the root OrcaSlicer engine ancestry clear.
5. Build the unmodified upstream Android core and app before any Open Print Studio branding or Farm Manager modifications.
6. Record separate evidence for native core build, APK build, installation, on-device slicing, viewport rendering and printer communication.
7. Once baseline gates pass, apply Open Print Studio identity (`#FF7A1A`, charcoal, white/grey) and integrate Farm Manager as a section of the same app.

## Product integration constraints

- One Open Print Studio Mobile application; Farm Manager is not a separate app.
- Reuse OrcaSlicer `libslic3r`, profiles and settings. Do not create a second slicing engine.
- Do not imply Android viewport readiness until Vulkan rendering is implemented and verified on device.
- Keep Moonraker/OctoPrint capability claims limited to tested features.
- Bambu H2D and X1 Carbon require separate protocol research and real-printer validation; do not change user printer modes or interfere with Bambu Handy without explicit approval.
- Preserve AGPL-3.0 and third-party notices, and maintain a corresponding-source/release compliance process.

## References

- Upstream repository: https://github.com/angelo-hub/orcaslicer
- Upstream mobile README: https://github.com/angelo-hub/orcaslicer/blob/27e37d759cad2987abee6a76a63b47e1e26c177b/mobile/README.md
- Mobile core design: https://github.com/angelo-hub/orcaslicer/blob/27e37d759cad2987abee6a76a63b47e1e26c177b/docs/HLSD/mobile.md
- Android port issue: https://github.com/angelo-hub/orcaslicer/issues/23

## Repository compatibility check (2026-12-06)

FarmSlicer is itself a fork of `OrcaSlicer/OrcaSlicer` under AGPL-3.0, so it already carries the desktop OrcaSlicer source tree. However, the audited FarmSlicer branch does **not** currently contain the community mobile-owned paths: `mobile/apps/orca`, `mobile/packages/orca-core`, `src/mobile/core` or `scripts/build_android_core.sh`.

This means the adoption is not just a React Native app copy. We must port the community fork's mobile façade, build scripts, dependency recipes, native bridge and app workspace onto the FarmSlicer OrcaSlicer base. The existing desktop fork relationship is useful, but does not prove the two forks are at an identical upstream base or that their changes merge cleanly.

The upstream repository contains an Android Gradle module under `mobile/packages/orca-core/android` and an Android core build script. Its top-level Android-port issue #23 remains open, with the listed work items #24–#33 also open at the time of this audit. The README's Android status and the open tracking issues therefore need to be treated as evolving/incomplete; the only acceptable proof is a reproducible build and device test against the pinned commit.

The upstream Android issue decomposes the remaining work into native dependency/core build, Nitro Android module/APK, Android file handling, shared viewport refactor, Vulkan viewport, memory handling, Python plugin runtime, widgets/notifications, CI and documentation. The viewport and platform-app gaps are material to the product decision: an APK that opens is not yet a full mobile slicer experience.

## First reproducible build attempt

A repository workflow, `.github/workflows/orca-mobile-android-baseline.yml`, now checks out the exact pinned upstream commit in a separate workspace, builds its Android slicing core, installs the mobile workspace dependencies, generates Nitro bindings, prebuilds the Android app and assembles a debug APK. It uploads the APK and core archive as a short-lived CI artifact.

This is deliberately an **upstream baseline** job. It does not yet build Open Print Studio-branded code or include Farm Manager. The first run is queued; its result will determine the next porting step. A green CI build will still need a physical-device installation and slicing/viewport validation.

## Refined Android gap assessment at the pinned commit

The release notes for the pinned beta commit include two Android milestones: an NDK slicing-core build and an Android module / app build. The pinned source tree contains:

- `scripts/build_android_core.sh` and `deps/deps-android.cmake` for the NDK core build.
- An Android Gradle/CMake directory under `mobile/packages/orca-core/android`, including an early C++ adapter.
- An Android app configuration path in the Expo app.

These are meaningful foundations, but they are not feature parity. The Android native package still lacks the complete Kotlin/Java Nitro implementation and native viewport implementation present on iOS. The viewport spec is iOS-only, and the iOS renderer is Objective-C++/Metal. The app also needs Android-specific file/intent/network behaviour, platform replacements for iOS-only APIs and reliable lifecycle/memory handling.

The upstream issue #23 describes the missing work as a sequence: (A1) core build; (A2) Nitro Android module and first installable APK; (A3) Android app platform fixes; (A4) split the renderer into a shared C++ core and Metal backend; (A5) Kotlin HybridView with Vulkan backend; (A6) Android memory watchdog/thread limit; (A7) Android Python plugin runtime; (A8) widgets/ongoing notification; (A9) CI; (A10) documentation. At the pinned commit, A1 and some of A2/A9 scaffolding are present, while the complete Android view, viewport, and production app parity remain unfinished.

The practical completion order for Open Print Studio is therefore:
1. Prove the pinned core and APK build in our CI, fixing our CI integration where necessary.
2. Complete Android Nitro module registration and first installable app without a viewport.
3. Port Android file handling, content URI support, permissions and network security.
4. Extract renderer data preparation / geometry handling into shared C++ independent of Metal.
5. Implement a Vulkan 1.1 Android renderer and Kotlin HybridView, with camera gestures, bed/model mesh, toolpath preview, layer visibility and safe GPU buffer lifecycle.
6. Add Android memory pressure handling and bound worker/thread use.
7. Add plugin runtime and Android widgets/notifications only after the core slicing and viewport gates pass.
8. Test on real arm64 Android hardware across at least two GPU vendors where possible; emulator success alone is insufficient.

The Android viewport must not be represented by a decorative placeholder. It must render the actual model meshes and toolpath data exposed by the shared Orca Mobile C++ façade, with geometry staying native rather than copied through the JavaScript bridge.
