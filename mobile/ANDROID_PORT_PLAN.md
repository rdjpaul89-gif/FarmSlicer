# Android port plan — OrcaSlicer-based Open Print Studio Mobile

## Product decision

Android is to be a mobile build of the OrcaSlicer-based Open Print Studio Mobile product, not a Kotlin-only printer dashboard. The app must reuse OrcaSlicer's real slicing engine, profiles and slicing behaviour. Farm Manager is integrated into the same mobile product.

## Primary upstream candidate

Audit and build [angelo-hub/orcaslicer — Orca Mobile](https://github.com/angelo-hub/orcaslicer) first. Its documented architecture is:

- `mobile/apps/orca`: Expo / React Native app
- `mobile/packages/orca-core`: Nitro module
- `src/mobile/core`: thin C++ façade over `libslic3r`
- Android native core built with the Android NDK

The upstream README describes Android as in progress, with the core build available but viewport and remaining platform work still needing verification. Pin the exact upstream commit before integration. Do not silently substitute a different Android port or copy code without preserving its licence and history.

## Existing Kotlin project

`mobile/android` is a temporary Kotlin / Jetpack Compose CI scaffold. Its successful debug APK proves only that this separate shell compiles. It does not contain OrcaSlicer's engine, React Native app, slicing, profiles or 3D toolpath viewport. Do not treat it as the main app or continue feature development there. Keep it clearly labelled as a scaffold until it can be retired or repurposed without confusing the product direction.

## Required audit and proof gates

1. Record the upstream repository URL, exact commit SHA, licence and submodule/dependency state.
2. Review the React Native app, Nitro bridge, C++ façade, Android Gradle configuration, NDK/CMake scripts, native dependencies and Android CI.
3. Build the upstream Android slicing core independently, then build and install the upstream React Native Android app.
4. Capture build logs and artifact metadata. A core archive build is not the same as a complete app build; an APK build is not the same as a successful on-device slicing test.
5. Install on a physical Android device and verify model import, printer/profile selection, slicing, G-code generation and preview. Test at least one known-good profile and compare output against desktop OrcaSlicer.
6. Document Android viewport gaps and upstream issue status before planning the Open Print Studio adaptation.

## Product implementation sequence

1. Upstream audit and reproducible baseline build.
2. Integrate the upstream mobile workspace and native slicing core.
3. Apply Open Print Studio branding and product navigation while retaining upstream attribution.
4. Adapt Prepare, Preview, Project and Device for phones and tablets.
5. Add the integrated Farm Manager area and authenticated local Hub pairing.
6. Implement and validate printer adapters individually; do not assume shared protocols.
7. Add secure release signing, licence notices/source compliance and device test coverage.

## Farm Manager scope

Farm Manager belongs inside this same mobile app. It should support a multi-printer overview and expose only tested capabilities. Moonraker is the first candidate integration for a confirmed Klipper printer. Creality K1 Max and Bambu Lab H2D / X1 Carbon each need independent protocol and firmware validation. Do not change Bambu network settings or disrupt Bambu Handy without explicit approval. Controls must fail closed on unknown state, unsupported commands or stale telemetry.

## Licensing

Preserve AGPL-3.0-or-later obligations and all bundled third-party notices. Record the upstream commit and modifications. Before distributing binaries or offering network-accessible functionality, obtain a qualified review of the applicable corresponding-source, notice and network-use obligations.

The current audit pin and exact Android build limitations are recorded in [UPSTREAM_ORCA_MOBILE.md](./UPSTREAM_ORCA_MOBILE.md). The audited upstream SHA is stored in [orca-mobile-upstream.txt](./orca-mobile-upstream.txt). This does not yet constitute an imported app or a successful build.
