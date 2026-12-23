# fm1-base upstream tracking

Foundation deliberately consumes a pinned revision of the upstream
[`charlesvestal/fm1-base`](https://github.com/charlesvestal/fm1-base) project.
This document records the upstream state observed after the current pin so a
future upgrade can be reviewed deliberately rather than discovered during a
product build.

## Current Foundation pin

| Item | Value |
|---|---|
| Upstream project | `charlesvestal/fm1-base` |
| Foundation pin | `4860f8cd8ae671a8f69cccf279fbc1c2dc475680` |
| Pinned commit date | 2026-12-05 |
| Foundation workflow | `.github/workflows/foundation-native-build.yml` |
| Adoption policy | Deliberate review, followed by Foundation validation |

The pin is part of Foundation's build provenance. Product workflows checkout
this exact `fm1-base` revision and overlay Foundation's application and shared
framework files on top of it. Products must not silently follow upstream
`main`.

## Upstream changes observed after the pin

The latest indexed upstream history available for this review shows
`main` at `72e48cb` on 2026-12-15. The upstream history identifies the
following changes after Foundation's pin:

- Song Position Pointer forwarding through TRS MIDI input and USB-MIDI output;
- Bluetooth audio timing, buffering, and dropout diagnostics;
- Linux and ChromeOS classic-install fixes;
- duplicate file-request fixes;
- USB storage and SD-card changes;
- support for two USB MIDI devices behind a hub;
- USB audio, Bluetooth remote, BLE bridge, and related platform changes.

The upstream history is summarized by the
[FM-1 `fm1-base` version history](https://altstrument.org/firmware/m-vave-fm-1/fm1-base).
The exact Foundation baseline is preserved by the
[pinned commit](https://github.com/charlesvestal/fm1-base/commit/4860f8cd8ae671a8f69cccf279fbc1c2dc475680).

## Review categories

When considering an upgrade, classify each upstream change before importing
it:

1. **Relevant to Foundation** — changes that improve the common FM-1 build,
   installer, target runtime, USB audio, or MIDI behavior used by Foundation
   products.
2. **Product-specific** — changes that should be adopted only by a product
   with a demonstrated need.
3. **Deferred platform scope** — Bluetooth, Wi-Fi, storage, or other features
   that are outside the current Foundation support contract.
4. **Compatibility risk** — changes that affect package structure, target
   timing, memory layout, audio behavior, licensing, or hardware recovery.

## Upgrade procedure

An upstream upgrade is not complete when the checkout succeeds. The proposed
revision must be:

1. recorded in Foundation's workflow, snapshot, and third-party notices;
2. built and tested with Foundation's native host suite;
3. checked against the target resource and timing budgets;
4. validated on FM-1 hardware, including the supported flash variant;
5. reviewed for changes to package generation, browser installation, and
   licensing notices; and
6. followed by deliberate snapshot updates in products that actually need the
   Foundation change.

Until those checks are complete, `4860f8c` remains the supported Foundation
baseline.

## Wishlist for fm1-base

- True USB / SPEAKER / HEADPHONES muting and routing would require a small
  `fm1-base` platform enhancement to independently control the local DAC path
  while preserving USB capture. The preferred next step is an upstream feature
  request; any implementation should first prove the platform API and target
  hardware behavior, then arrive as a small tested patch or pull request.
- Harden `tools/setup_toolchain.sh` against intermittent JieLi/AC79 download
  failures. The `jieli`, `ac79-sdk`, and `node` setup path has repeatedly
  encountered slow or timed-out upstream transfers; this has now been
  observed at least seven times in the project history, including another
  occurrence during the 2026-12-20 Foundation Laboratory build cycle. The
  latest report again affected the
  [`fw-AC79_AIoT_SDK.git`](https://gitee.com/Jieli-Tech/fw-AC79_AIoT_SDK.git)
  fetch. The latest reports also appeared near the same local time as earlier
  incidents, which is a useful correlation to investigate but not yet evidence
  of causation.
  These failures have occurred even when the 24.8 MB download eventually
  completes. A future improvement should provide resumable or cached
  downloads, bounded retries with backoff, checksum-aware reuse of completed
  files, and a clear distinction between a network failure and a bad upstream
  revision/tag.

Foundation now has a workflow-level mitigation while the upstream script
remains unchanged: the native Foundation build, clean upstream build, and
generated product starter cache the complete `.toolchain` state under keys
containing the pinned fm1-base revision and `toolchain.lock` hash. They still
run `setup_toolchain.sh` on every job, with three attempts, a ten-minute limit
per attempt, and increasing short delays. The setup script therefore remains
the authority for `.pin`, sparse-checkout, commit, and checksum validation;
the cache only avoids repeating work that has already been verified. The
Foundation workflow also checks that newly generated product workflows retain
this mitigation.

## Status

This is a tracking record, not an upgrade request. No Foundation or product
workflow should move to `72e48cb` solely because it is newer. The next useful
maintenance task is a repository diff review from the current pin to the
candidate upstream revision, with each change assigned to one of the review
categories above.
