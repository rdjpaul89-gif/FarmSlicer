# Open Print Studio Mobile

Open Print Studio Mobile is the mobile edition of Open Print Studio, built around the OrcaSlicer mobile project and the same OrcaSlicer slicing technology. It is **not** a generic printer-monitoring app and it is not a separate limited companion product.

## Product direction

The target is one integrated mobile slicer and print-farm experience:

- **OrcaSlicer foundation:** reuse the upstream `libslic3r` engine, preset/profile system, settings and slicing behaviour rather than implementing a second slicer.
- **Mobile slicer workflows:** adapt Prepare, Preview, Project and Device experiences for touch-first phone and tablet layouts.
- **Open Print Studio identity:** apply the product branding while retaining OrcaSlicer and all other required upstream notices, attributions and licence obligations.
- **Integrated Farm Manager:** provide a multi-printer dashboard and only those printer controls that the relevant, tested adapter supports. Farm Manager is a section of this same app, not another app.

## Chosen technical starting point

The primary upstream candidate is [angelo-hub/orcaslicer — Orca Mobile](https://github.com/angelo-hub/orcaslicer). It is a community fork of OrcaSlicer with:
- An Expo / React Native application at `mobile/apps/orca`
- A Nitro native module at `mobile/packages/orca-core`
- A thin C++ façade at `src/mobile/core` over OrcaSlicer's `libslic3r`
- Shared slicing code and mobile-specific build scripts

The upstream project describes iOS as supported and Android as in progress; its Android path uses the NDK to build the native slicing core, while the 3D viewport and remaining Android port work must be checked against the exact upstream revision. We must pin a commit, build it unchanged first, document gaps, and only then layer Open Print Studio changes on top. Do not assume that a successful build of our earlier Kotlin shell proves this upstream app builds.

## Current repository milestone — explicitly limited

The Kotlin / Jetpack Compose project in [android](./android/README.md) is an experimental native Android build-pipeline scaffold only. It is **not** the product architecture and is not the OrcaSlicer-based app. Keep it separate as a temporary CI/build experiment; do not expand it into the main mobile product or use it as evidence that mobile slicing works.

The earlier HTML prototype is only a visual reference. Neither the prototype nor the Kotlin scaffold contains the OrcaSlicer slicing engine.

## Implementation sequence

1. **Upstream technical audit**
   - Pin the exact Orca Mobile commit and record its upstream history.
   - Inspect its app structure, core façade, Nitro module, Android NDK build, viewport status, tests and CI.
   - Build the upstream Android core and React Native app without Open Print Studio changes.
   - Record actual build results, missing native dependencies, ABI/API limitations and physical-device behaviour.
2. **Adopt the mobile slicer foundation**
   - Bring the upstream mobile workspace into this repository with a clear upstream remote/commit and repeatable update strategy.
   - Preserve slicing-engine behaviour and upstream tests.
   - Add Open Print Studio branding and navigation without replacing the slicer engine or stripping notices.
3. **Mobile Prepare / Preview / Project / Device**
   - Implement touch-first layouts, responsive tablet support, model import, plate editing, presets, slicing, G-code preview and project handling based on the upstream capabilities.
   - Keep settings and profiles compatible with the desktop product where technically supported.
4. **Integrated Farm Manager**
   - Add a Farm section inside the same app.
   - Start with tested Moonraker / Klipper capability discovery and monitoring.
   - Validate Creality K1 Max firmware/API independently.
   - Investigate Bambu Lab H2D and X1 Carbon independently; do not change Bambu network modes or disrupt Bambu Handy without explicit approval and testing.
   - Only expose pause/resume/stop/upload/start/camera actions when the adapter explicitly supports them and reports a safe current state.
5. **Security, compliance and release**
   - Use explicit local pairing and authenticated encrypted connections for the Open Print Studio desktop Hub.
   - Protect credentials with platform secure storage; never expose printer ports publicly.
   - Maintain AGPL and all third-party licence notices, source-offer/source-availability obligations and attribution for distributed derivatives.
   - Test slicing output, profile parity, printer-specific G-code, disconnects, stale telemetry, reconnects and command acknowledgements before release.

## Printer integration boundaries

The upstream Orca Mobile documentation describes Moonraker and OctoPrint device support, but does not establish Bambu Lab network control or compatibility with every Klipper-based printer. RatRig, Creality and each Bambu model require separate real-device validation. A printer appearing in a list is not evidence that it is integrated.

## Brand and visual direction

- Brand orange: `#FF7A1A`
- Charcoal backgrounds and neutral grey panels
- White primary text and muted grey secondary text
- No teal or turquoise accents
- Large touch targets and accessible contrast

## Licensing and attribution

OrcaSlicer and the upstream mobile work are AGPL-licensed. Before distributing a derivative, review the exact upstream and bundled-component licences, preserve notices and attribution, and meet the applicable corresponding-source and network-use requirements. Commercial distribution does not remove recipients' AGPL rights; obtain qualified licensing review before release.

The pinned upstream audit and Android readiness findings are recorded in [UPSTREAM_ORCA_MOBILE.md](./UPSTREAM_ORCA_MOBILE.md); the exact audited commit is in [orca-mobile-upstream.txt](./orca-mobile-upstream.txt). This pin is an audit reference only: upstream source has not yet been imported or built in this repository.
