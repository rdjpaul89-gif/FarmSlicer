# Open Print Studio — Product Foundation and Delivery Plan

**Status:** Working product plan  
**Last reviewed:** 2026-12-05  
**Product identity:** Open Print Studio  
**Upstream foundation:** OrcaSlicer  
**Repository:** `rdjpaul89-gif/FarmSlicer`

## Product direction

Open Print Studio is one integrated 3D-printing application and product, based on the open-source OrcaSlicer codebase and extended with original Open Print Studio development.

The product is not intended to present OrcaSlicer and Farm Manager as separate applications. Slicing, printer management, printer connectivity and the companion app should share one product identity, visual language, release process and documentation.

### Product areas

1. **Open Print Studio Desktop** — model preparation, slicing, preview, printer setup and the established single-printer workflow.
2. **Integrated Farm Manager** — printer overview, compatibility-aware job dispatch, queues, per-printer progress, retry and fleet operations.
3. **Printer integration layer** — protocol-specific adapters with explicit capability reporting, credentials isolation and safe failure behaviour.
4. **Open Print Studio Mobile** — Android-first companion for monitoring and supported printer controls; not a second slicer in its first release.
5. **Commercial services** — paid setup, deployment, support, training and optional hosted services that do not take away recipients' AGPL rights.

## Current verified baseline

This section deliberately separates code, automated build evidence and product validation.

### Desktop branding and Windows packaging

- Draft PR: [#2 — Open Print Studio branding, interface colours and Windows installer](https://github.com/rdjpaul89-gif/FarmSlicer/pull/2)
- Rebrand commit reviewed for this plan: `603258c7ea79a9bedd9f2a34a6a02d21cb9c2b31`
- GitHub Actions run: [Build all — run 47533362466](https://github.com/rdjpaul89-gif/FarmSlicer/actions/runs/47533362466)
- Windows x64 application build, preset-cache build, installer packaging and automated silent-install validation completed successfully in that run.
- Windows installer and portable package artifacts were uploaded by CI.
- Code signing was skipped in this fork's CI run. This is not a signed commercial release.
- Automated silent-install validation is not a substitute for installing the artifact on a real Windows machine and visually checking the running application, shortcuts, About dialog, upgrade/uninstall behaviour and file associations.
- The PR remains draft and the artifacts are not a public product release.

Known packaging follow-up: the Windows installer and portable artifact names use Open Print Studio, while the MSIX artifact still has an OrcaSlicer-prefixed name. Review all artifact names, package identities and visible metadata before a release. Retain internal executable/resource identifiers where changing them risks compatibility, but do not leave upstream names in user-facing product surfaces without a reason.

### Farm Manager

The repository already contains [PRINT_FARM_MANAGER_DESIGN.md](./PRINT_FARM_MANAGER_DESIGN.md). It records a substantial initial architecture and compatibility-engine foundation.

The existing design correctly identifies important hazards:
- The ordinary send path is single-target and reads mutable active Plater / selected-printer state.
- The process-wide printer agent can be switched; concurrent workers must not rely on whichever agent happens to be selected.
- The sliced artifact and all target-specific execution assumptions must be snapshotted before dispatch.
- A shared G-code artifact must not be sent to different machines merely because their build volumes look similar.
- Unknown compatibility information must fail closed.
- A failure on one target must not cause duplicate sends to targets that already succeeded.

The design document's implementation status must be kept current as code is reviewed. Do not describe printer discovery, multi-printer dispatch or hardware support as complete unless the implementation and tests demonstrate it.

### Mobile

The `mobile/` branch contains a branded responsive HTML concept and Android implementation documentation. It does not yet contain a native Android app, APK, desktop Hub or working phone-to-printer connection. Reuse the concept and plan; do not represent them as a working mobile product.

## Architecture principles

### Keep the existing slicer workflow stable

- Preserve the established single-printer prepare, preview and send path while Farm Manager is developed.
- Add farm functionality as an integrated desktop workflow, not a second application.
- Avoid invasive renames of internal identifiers, profile keys and resource paths when they would break upgrades or existing user data.
- Keep user-facing naming, installer identity and product documentation consistent.

### Farm dispatch must be target-safe

Build on the existing Farm Manager design. Before enabling multi-printer dispatch:

1. Freeze the completed sliced artifact and relevant metadata.
2. Capture an immutable snapshot for each target: device identity, model, firmware/capabilities, nozzle/tooling, build volume, plate, material assumptions and send settings.
3. Evaluate compatibility before any upload.
4. Bind each operation to an explicit target-specific adapter/session and credentials.
5. Use bounded dispatch concurrency only after agent lifecycle and callback ownership are proven safe.
6. Track queued, checking, uploading, sent/printing, failed and cancelled states independently.
7. Retry only failed targets; never resend automatically to successful targets.

Compatibility outcomes should include at least: compatible, separate slice required, unsupported, offline, busy and missing information. Missing or unknown data is not a compatibility pass.

### Printer integrations are capability-based

Do not promise universal printer support. Each adapter must declare the operations it has actually implemented and validated, such as telemetry, temperatures, camera, pause, resume, cancel, upload and start.

Initial hardware validation priorities:
- Bambu Lab X1 Carbon and H2D: validate each independently using the supported LAN workflow; preserve the user's existing Bambu Handy workflow and do not change printer network settings without explicit approval.
- RatRig V-Core 4.1 Hybrid: validate firmware, profile and connection path before advertising support. If running Klipper, Moonraker is a candidate adapter, but this must be verified on the actual machine.
- Creality K1 Max: confirm the exact firmware/API and test a real device before committing to feature claims.

The first mobile release should connect locally to an authenticated Open Print Studio desktop Hub. Do not expose printer ports to the public internet. Use encrypted transport, explicit pairing, secure credential storage and confirmation for destructive actions.

## Commercial open-source and compliance plan

The repository's `LICENSE.txt` identifies the upstream application licence as **GNU AGPL version 3** (not an automatic blanket permission to relicense the combined derivative under a different licence). The repository is a fork of OrcaSlicer.

This plan is an engineering compliance checklist, not legal advice. Obtain a qualified software-licensing review before commercial distribution.

### Required work before a commercial release

- Preserve upstream copyright, attribution, licence and warranty notices.
- Clearly identify Open Print Studio as a modified fork and record the modification/release date.
- Provide the applicable AGPL licence and appropriate legal notices in the application UI (for example, a clearly accessible About / Open-source notices screen).
- Audit all bundled and linked dependencies, plugins, fonts, icons, images, profile assets and native libraries. Record each component's version, source, licence, modifications and required notices.
- Identify optional or separately licensed components and ensure packaging choices comply with their terms.
- Define the Corresponding Source for every shipped platform/package, including the source and scripts needed to build, install, run and modify the covered work.
- Publish Corresponding Source access alongside binary downloads and maintain it for the period required by the licence.
- If a modified AGPL-covered service is offered for remote network interaction, assess and implement the source-offer requirement in AGPL section 13.
- Do not add EULA, DRM, technical or contractual restrictions that take away rights granted by the AGPL.
- Keep a clear record of original Open Print Studio contributions versus inherited upstream code and third-party components.

### Commercial model

The AGPL permits charging for copies and for support. A viable model can include:
- Paid installation, configuration, migration and training.
- Paid support and service-level commitments.
- Managed deployments and optional hosted services.
- Convenience-focused packaged releases and tested integrations.
- Commercial services around the software.

Do not market the AGPL-covered combined application as closed-source or promise that customers cannot copy, modify or redistribute it under the licence. Any genuinely separate proprietary service or module needs a careful architectural and legal separation analysis; merely placing code in a different folder or process does not automatically make it independent.

## Release engineering and quality gates

Before calling a build a release:

- Build from a recorded commit and reproducible dependency/toolchain versions.
- Run relevant unit, integration, profile and regression tests.
- Produce Windows x64 installer and portable artifacts with consistent Open Print Studio naming.
- Resolve the MSIX artifact naming discrepancy and review package identity, publisher metadata and upgrade behaviour.
- Sign release binaries and installer with an appropriate code-signing certificate; verify signatures after packaging.
- Test clean install, upgrade from a prior Open Print Studio version, coexistence with OrcaSlicer, uninstall, shortcuts, file associations and user-data/profile preservation.
- Install and inspect the actual Windows build visually; record screenshots and the exact tested artifact/commit.
- Publish binaries and corresponding source/notice bundle together.
- Keep draft/test artifacts clearly separate from public releases.

## Delivery sequence

### Phase 1 — Finish the desktop foundation
- Complete PR #2's review and Windows x64 validation.
- Download and install the CI artifact on a real Windows machine.
- Perform visual and functional branding checks.
- Fix remaining user-facing identity and packaging inconsistencies.
- Prepare code signing and release/source publication workflow.

### Phase 2 — Commercial and licensing readiness
- Create a dependency inventory and attribution/notice bundle.
- Add accessible legal notices to the application.
- Define source publication and release retention process.
- Review product metadata, support channels, privacy/security documentation and release policy.

### Phase 3 — Integrated Farm Manager
- Audit the existing compatibility engine and its tests.
- Complete the immutable job/target data contracts.
- Extract a target-bound send adapter without changing single-printer behaviour.
- Implement queue, bounded dispatch, per-target state, cancellation and retry.
- Add the integrated Farm Manager UI.
- Validate on actual supported printers before enabling each capability.

### Phase 4 — Printer fleet and mobile connectivity
- Implement the local desktop Hub and secure pairing.
- Add adapters in validated stages.
- Build the Android app from the existing concept/plan.
- Test reconnect, offline, stale telemetry, permission, credential and unsafe-command cases.

### Phase 5 — Commercial release
- Establish signed installers, release notes, source bundles, support process and upgrade policy.
- Publish a clearly labelled first stable release only after all release gates pass.

## Definition of done for the first commercial desktop release

- Open Print Studio identity is consistent across the running app, About screen, installer, shortcuts and release page.
- Existing OrcaSlicer-derived profiles and user data remain intact.
- Windows x64 installer installs, upgrades, coexists and uninstalls correctly.
- The actual installed UI has been visually inspected.
- Code signing and artifact integrity checks pass.
- Licence and third-party notices are accessible and complete.
- Corresponding Source is available for the shipped build.
- No unvalidated Farm Manager or printer support is advertised as working.
- A customer can identify the supported platform, known limitations, licence and support route before purchase.

---

**Guiding principle:** one product, one brand, one integrated experience — built on OrcaSlicer, extended with clearly documented Open Print Studio development, and distributed as a commercially supported open-source product.
