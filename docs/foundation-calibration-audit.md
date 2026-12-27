# Foundation calibration-page audit

Status: complete for calibration workstream item 1. This is an inventory and
gap record; it does not define the replacement API and it does not migrate any
product.

Audit date: 2026-12-27

## Scope

This audit covers the Foundation renderer/framework contract, the Foundation
Library calibration descriptors, and the current product-owned calibration
implementations in The Elk, Laboratory, BoarO, and NRDLR.

Audit baseline revisions:

The table records the revisions inspected before this implementation pass.
The implementation status below records the subsequent Foundation-only work.

| Repository | Revision | Working tree |
|---|---|---|
| Foundation | `905dfc6` | clean |
| Foundation Library | `030a181` | clean |
| The Elk | `0a97364` | clean |
| Laboratory | `cfa4ae8` | clean |
| BoarO | `1980cc7` | clean |
| NRDLR | `7392ce2` | has pre-existing `tools/deploy-web-assets.sh` modification; preserved |

## Executive finding

Item 1 is now audited, but the standard calibration-page abstraction is not
complete.

The system already has the first half of the feature:

- Foundation Library owns calibration metadata through
  `FoundationLibraryCalibrationDescriptor` and
  `FoundationLibraryCalibrationParameter`.
- Products allocate calibration values, initialize them from the descriptor,
  clamp edits to descriptor bounds, apply them at the DSP boundary, and expose
  an `FX CAL` screen.
- Foundation owns the normal FX renderer, `fm_standard_render_fx`, and the
  shared page/LED/control services.

The missing half is the reusable Foundation page abstraction. Foundation has
no calibration render model, no calibration renderer, and no shared
calibration navigation/state helper. Every product currently repeats those
responsibilities locally.

## Foundation and Library baseline

### Foundation

`fm1-firmware/framework/render.h` provides `fm_standard_render_fx` for the
normal player-facing FX page. It does not provide an `FX CAL` renderer or a
calibration render model. `fm1-firmware/framework/render_test.c` covers the
normal FX renderer only.

`fm1-firmware/docs/foundation-todo.md` already records the required future
work: a standard calibration-page model and renderer, left-to-right visible
control packing, explicit normal/calibration descriptors, and tests for an
effect with more than four normal parameters.

`fm1-firmware/framework/` does not currently contain a shared calibration-page
state machine or renderer. The Foundation product itself has no registered
Library FX roster and therefore has no product calibration page to exercise.

### Foundation Library

`foundation-library/include/foundation_library/effect.h` currently defines:

- `FOUNDATION_LIBRARY_MAX_PARAMETERS = 4`;
- `FOUNDATION_LIBRARY_MAX_CALIBRATION_PARAMETERS = 4`;
- `FoundationLibraryCalibrationParameter` with `id`, `name`, `unit`,
  `minimum`, `maximum`, and `initial`; and
- `FoundationLibraryCalibrationDescriptor` with a parameter count and an
  array of those parameters.

This is descriptor metadata, not a Foundation page abstraction. It has no page
title, page grouping, visible-control mapping, page-level access policy, or
renderer model. Products currently interpret each calibration parameter as one
page themselves.

All six current Library effects expose exactly one calibration parameter:

| Effect | Normal parameters | Calibration parameter | Bounds | Initial |
|---|---:|---|---:|---:|
| Rad Bone | 4 | `phase_mix` / `PHASE MIX` | 0..127 | 64 |
| Bit Crusher | 4 | `mix` / `MIX` | 0..127 | 127 |
| Baseket Balls | 2 | `mix` / `MIX` | 0..127 | 127 |
| Stereo Tremolo | 4 | `mix` / `MIX` | 0..127 | 127 |
| Killer Bee Filter | 4 | `mix` / `MIX` | 0..127 | 127 |
| Discontinued OD | 3 | `mix` / `MIX` | 0..127 | 127 |

The current Library roster therefore does not provide a real multi-page
calibration example. The descriptor permits a count greater than one in
principle, but no product currently tests or renders one.

The four-control limits are also separate from page abstraction work. Four is
the current per-page display width/default, but the existing Library and
product shells encode four as an effect-wide capacity in places. That known
contract defect must be handled deliberately when the shared API is defined;
this audit does not change it.

## Product inventory

### The Elk

Sources:

- `the-elk/framework/library_fx.h`
- `the-elk/app.c`
- `the-elk/tests/basic.txt`

Registered Library slots:

1. Rad Bone
2. Stereo Tremolo

The product owns `FmLibraryFx`, including per-slot normal parameters,
calibration values, selected slot, and enable state. The product also owns
`starter_library_fx_calibration` and
`starter_library_fx_calibration_page` in `the-elk/app.c`.

Navigation is product-local: `SEL` enters calibration from normal FX, `SEL`
cycles calibration parameters, `FX` returns to normal FX or advances the
Library slot, and `HOME` exits. Encoder editing and descriptor clamping are
performed through product-local event handling and the Library adapter.

Rendering is product-local. The Elk uses its own `starter_draw` branches for
normal Library FX and calibration. It does not call a Foundation calibration
renderer. The calibration presentation is partly hard-coded for Rad Bone
versus Tremolo labels rather than being rendered from a shared calibration
model.

Host coverage exists for entering calibration, editing a value, leaving with
`FX`, and changing Library slots. It does not cover a descriptor with multiple
calibration pages or an effect with no calibration descriptor.

### Laboratory

Sources:

- `laboratory/app.c`
- `laboratory/framework/render.h`
- `laboratory/tests/basic.txt`
- `docs/laboratory-fx-routing.md`

The current registered bench contains one Library slot: Rad Bone. The source
deliberately keeps Laboratory as an isolated Rad Bone calibration candidate.

The product owns `laboratory_fx_calibration_page` and a per-slot calibration
value array. It initializes values from the Library descriptor, clamps encoder
edits locally, synchronizes the Rad Bone DSP state locally, and renders the
calibration page in `laboratory_draw_fx_page`.

The local renderer displays `FX CAL`, a page number, the effect name, the
descriptor name with a `TRIMPOT` suffix, the value/unit, `SEL: NEXT CALIBRATE`,
and `FX: NORMAL FX PAGE`. `SEL`, `FX`, and `HOME` behavior is implemented in
Laboratory's page-controller event code, not in Foundation.

Host coverage verifies entry, value editing, `SEL`, `FX`, and `HOME` behavior
for the one Rad Bone calibration parameter. It does not cover multiple
calibration parameters, no-calibration effects, or a shared renderer fixture.

### BoarO

Sources:

- `boaro/products/boaro-fm1/app.c`
- `boaro/products/boaro-fm1/basic.txt`
- `boaro/docs/foundation-conformance.md`

Registered Library slots:

1. Discontinued OD
2. Baseket Balls

The product owns `voice.fx_calibration_page` and
`voice.fx_calibration_values[2][FOUNDATION_LIBRARY_MAX_CALIBRATION_PARAMETERS]`.
It has local descriptor lookup/count/value helpers, local initialization and
clamping, local DSP synchronization, and a local `draw_fx_page` calibration
branch.

Navigation is local: `SEL` enters or advances calibration, `FX` returns to the
normal FX page, and `HOME` exits the family. Normal FX rendering uses
`fm_standard_render_fx`; calibration rendering does not.

Host coverage verifies calibration entry, lower-bound editing, return to the
normal page, and both registered effects. It does not cover a multi-page
descriptor, a no-calibration descriptor, or a Foundation-owned renderer.

### NRDLR

Sources:

- `nrdlr/app.c`
- `nrdlr/basic.txt`
- `nrdlr/docs/foundation-conformance.md`

Registered Library slots:

1. Bit Crusher
2. Killer Bee Filter
3. Stereo Tremolo

The product owns `voice.fx_calibration_page` and
`voice.fx_calibration_values[3][FOUNDATION_LIBRARY_MAX_CALIBRATION_PARAMETERS]`.
It has local descriptor lookup/count/value helpers, local initialization and
clamping, local DSP synchronization, a local `nrdlr_calibration_label`, and a
local `draw_fx_calibration_page` renderer.

Navigation is local: `SEL` enters or advances calibration, `FX` returns to the
normal FX page, and `HOME` exits the family. Normal FX rendering uses
`fm_standard_render_fx`; calibration rendering does not.

Host coverage verifies calibration entry, lower-bound editing, return to the
normal page, and all three registered effects. It does not cover a multi-page
descriptor, a no-calibration descriptor, or a Foundation-owned renderer.

## Cross-product comparison

| Responsibility | Foundation/Library | The Elk | Laboratory | BoarO | NRDLR |
|---|---|---|---|---|---|
| Descriptor metadata | Library-owned | consumes | consumes | consumes | consumes |
| Calibration value storage | clamp helper only | product-local | product-local | product-local | product-local |
| Initialization from `initial` | no product page | local | local | local | local |
| Bounds enforcement | Library clamp helper | adapter/product path | local | local | local |
| Calibration navigation | absent | local | local | local | local |
| Calibration renderer | absent | local | local | local | local |
| Normal FX renderer | shared | product-local FX surface | product-local FX surface | shared | shared |
| Multi-page calibration test | absent | absent | absent | absent | absent |
| No-calibration test | absent | absent | absent | absent | absent |

The products share the intended user-facing convention, but not the
implementation. This is exactly the consistency risk the standard abstraction
is intended to remove.

## Gaps that item 2 must resolve

The shared API design must decide, explicitly:

1. whether a calibration descriptor is a flat parameter list or a list of
   explicit page descriptors;
2. how page count, page index, parameter identity, label, unit, initial value,
   and bounds are exposed to the renderer and editor;
3. how stored parameter indices remain stable while visible controls are
   packed left-to-right;
4. how a zero-parameter/no-calibration effect behaves;
5. how multiple calibration pages behave;
6. which navigation is Foundation-owned (`SEL`, `FX`, `HOME`) and which state
   remains product-owned;
7. whether volatile calibration values remain product-owned or move into a
   reusable Foundation state helper; and
8. how the four-controls-per-page display width is kept separate from total
   effect parameter capacity.

## Audit conclusion

Calibration metadata, clamping primitives, product state, and product smoke
coverage were already present. The shared Foundation calibration-page
abstraction and Foundation framework tests are now present in the current
Foundation implementation. No product has been migrated yet:

- item 2, shared descriptor/renderer API: complete in Foundation;
- item 3, shared Foundation calibration tests: complete for the generic
  state/bounds/renderer contract; product navigation coverage remains part of
  each migration;
- item 4, The Elk migration: not started;
- item 5, Laboratory/BoarO/NRDLR migrations: not started; and
- item 6, removal of duplicate renderers: not started.

The new API is in `framework/calibration.h`; the standard renderer is in
`framework/render.h`; and the Foundation tests are in
`framework/calibration_test.c` and `framework/render_test.c`. Runtime product
code remains unchanged by this Foundation-only pass. The remaining work is
product integration, product navigation coverage, and removal of duplicate
product-local implementations after every product passes.
