# Foundation calibration-page closeout audit

Status: complete for the calibration-page workstream.

Audit date: 2026-12-27

This document records the final state after the Foundation calibration-page
abstraction was implemented and adopted by every applicable product.

## Current evidence baseline

The calibration contract is present in Foundation and in each product that
uses Foundation Library effects with internal calibration. The products do
not need identical Foundation snapshot revisions to satisfy this contract;
each snapshot was checked for the shared calibration state, descriptor, and
renderer used by that product:

| Repository | Foundation snapshot | Calibration closeout evidence |
|---|---|---|
| The Elk | `b40e11b90cb13dc600ab1cd3eeccecc869b52ea2` | migration and footer-layout fixes completed; native and hardware checks passed |
| Laboratory | `f26c70972c23e23af5012a48b2524f11910edb70` | migration and footer-layout fixes completed; native and hardware checks passed |
| BoarO | `f26c70972c23e23af5012a48b2524f11910edb70` | migration and footer-layout fixes completed; native and hardware checks passed |
| NRDLR | `f26c70972c23e23af5012a48b2524f11910edb70` | migration and footer-layout fixes completed; native and hardware checks passed |
| Phasewalk | not applicable | no Foundation Library FX or calibration pages; its custom DEV decision is recorded separately |

The Foundation, The Elk, Laboratory, BoarO, and NRDLR calibration tests were
also compiled and passed during this closeout audit. Each applicable product
contains a call site for `fm_standard_render_calibration()`.

## Contract

Foundation owns the shared calibration state and renderer:

- `framework/calibration.h` provides `FmCalibrationDescriptor`, bounded
  parameter metadata, page state, navigation, clamping, adjustment, and the
  standard `TRIMPOT` label suffix.
- `framework/render.h` provides `FmCalibrationRenderModel` and
  `fm_standard_render_calibration()`.
- `framework/calibration_test.c` covers no-calibration descriptors, one and
  multiple calibration pages, bounds, editing, and page wrapping.
- `framework/render_test.c` covers the active and inactive shared calibration
  renderer paths.

Products may retain product-owned DSP values, Library adapters, and event
dispatch. They must not draw an independent calibration canvas. A new Library
effect with calibration is integrated by supplying descriptor metadata and a
value mapping, then passing the resulting model to the Foundation renderer.

The four-control display width remains a per-page layout default. It is not a
maximum effect capacity; that separate capacity issue remains tracked in the
Foundation TODO.

## Product status

| Product | Library calibration pages | Shared renderer | Status |
|---|---|---|---|
| The Elk | Rad Bone, Stereo Tremolo | `fm_standard_render_calibration` | migrated |
| Laboratory | Rad Bone | `fm_standard_render_calibration` | migrated |
| BoarO | Discontinued OD, Baseket Balls | `fm_standard_render_calibration` | migrated |
| NRDLR | Bit Crusher, Killer Bee Filter, Stereo Tremolo | `fm_standard_render_calibration` | migrated |
| Phasewalk | none | not applicable | excluded |

Phasewalk has no Foundation Library FX, trimpots, or calibration pages. It is
therefore not part of this migration. Its product-owned MAIN renderer and
two-page oscillator-calibration DEV renderer were separately audited and are
approved custom pages; they are not candidates for replacement by the
standard current-input DEV renderer.

## Duplicate-renderer result

The four applicable products no longer perform product-local `cv_*` drawing
for calibration pages. Their product-local code is limited to the expected
adapter responsibilities:

- selecting the active Library effect;
- translating Library metadata into `FmCalibrationDescriptor` data;
- storing and applying calibration values; and
- constructing `FmCalibrationRenderModel` values.

NRDLR retains a function named `draw_fx_calibration_page()`, but it only builds
the shared model and calls `fm_standard_render_calibration()`; it is not a
second renderer.

## Validation evidence

- Foundation, The Elk, Laboratory, BoarO, and NRDLR contain the shared
  calibration contract and calibration test.
- The Foundation and four applicable product calibration tests compile and
  pass. Phasewalk is excluded because it has no calibration pages.
- Product native builds passed after each migration.
- Hardware validation passed for The Elk, Laboratory, BoarO, and NRDLR after
  migration.
- The working trees are clean except for the pre-existing, unrelated
  `nrdlr/tools/deploy-web-assets.sh` modification.

## Remaining follow-up

The implementation and acceptance criterion are complete. One CI-hardening
item remains: The Elk's native workflow should add the same explicit
`fm_standard_render_calibration` source assertion already present in the
other migrated product workflows. This is enforcement hardening, not a
remaining product migration.

The standard DEV-page contract is now complete. The Elk uses it directly;
Laboratory, NRDLR, and Phasewalk retain approved custom diagnostic pages, and
BoarO remains a deferred exception. Remaining calibration follow-up is the
The Elk workflow source assertion listed above.
