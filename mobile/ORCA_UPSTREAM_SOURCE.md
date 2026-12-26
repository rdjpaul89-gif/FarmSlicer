# Imported Orca Mobile source

This directory contains the upstream Orca Mobile workspace imported from [angelo-hub/orcaslicer](https://github.com/angelo-hub/orcaslicer) at the exact revision below.

- Upstream commit: `27e37d759cad2987abee6a76a63b47e1e26c177b`
- Upstream commit URL: https://github.com/angelo-hub/orcaslicer/commit/27e37d759cad2987abee6a76a63b47e1e26c177b
- Mobile app: `mobile/apps/orca`
- Native Nitro package: `mobile/packages/orca-core`
- Mobile C++ façade: `src/mobile/core` (CMake target in `src/mobile/CMakeLists.txt`)
- Mobile workspace manager: pnpm; upstream workspace files and lockfile are retained.
- License: AGPL-3.0-or-later; upstream license text is preserved in `mobile/ORCA_UPSTREAM_LICENSE`.

This is a source import, not a claim of completed product integration. The Android tablet UX specification remains the acceptance target. At this pinned revision, the Android renderer is still a placeholder; a Vulkan viewport, Open Print Studio branding, Farm Manager integration and physical-tablet validation remain outstanding.

To refresh this vendored snapshot, review the upstream diff first, update `src/mobile/upstream-commit.txt`, and sync the mobile workspace and C++ façade together. Do not update only the JavaScript app or only the native core.
