# Foundation and product maturity audit

Audit baseline: published Foundation firmware tag `foundation-v1.0.9`
(`ee81eb5ba30ac31037d0b1342029859b3b3e3421`) plus current Foundation
`main` at `dc8b6db09bf45ffd51f419f5ccc1d15ae1ce21db`, with the native
FM-1 packaging path pinned to `fm1-base` commit
`4860f8cd8ae671a8f69cccf279fbc1c2dc475680`.

This audit records whether Foundation, NRDLR, BoarO, Laboratory, Phasewalk,
and The Elk are ready for continued controlled development. It is not a claim that every
experimental feature is finished or that external services such as Firmware
Hub have completed their own indexing.

The audit was refreshed on 2026-12-29 after Foundation's standard HOME,
short-page LED, family-decoration, target-measurement starter, and DEV-page
audit work. The published v1.0.9 package remains the release baseline; the
current `main` hardening changes are not yet assigned to a release tag.

## Status legend

- **Green** — the contract or validation item is complete for the current
  scope.
- **Amber** — usable and controlled, but a known technical or external item
  remains open.
- **Deferred** — intentionally not part of this maturity gate.

## Shared Foundation baseline

| Area | Status | Evidence or boundary |
| --- | --- | --- |
| Product starter | Green | `tools/create_native_product.py` generates the shared framework, workflows, provenance files, and conformance record. |
| Inheritance contract | Green | `tools/check_foundation_inheritance.py` validates snapshot SHA, framework inventory, workflow integration, licenses, and conformance markers. |
| New-product CI enforcement | Green | The generated native workflow runs the inheritance check before target setup and build. Foundation CI validates the generated starter. |
| Existing-product retrofit | Green | Products carry a Foundation snapshot, conformance record, validator, and workflow check appropriate to their repository generation. |
| Target/resource safety | Green | Target arithmetic, resource-budget, and callback-safety checks are part of the Foundation/product workflows. |
| Elapsed-time ARP and note retriggering | Green | `framework/arp.h` provides elapsed-time advancement and note-trigger retriggering with deterministic host coverage. |
| Standard page ownership | Green | Standard family renderers, HOME, calibration, and DEV contracts are Foundation-owned; custom pages and approved diagnostic exceptions are recorded by products. |
| 0x856014 hardware | Green | Existing Foundation target validation is recorded for the known Puya variant. |
| 0xB36014 hardware | Deferred | A separate hardware unit and validation record are still pending. |
| Bluetooth | Deferred | Reserved for a future Foundation generation. |

The inheritance rule does not require every product to consume every Foundation
service. Each product records its copied framework subset and intentional
omissions. Existing products do not silently follow Foundation `main`.

## Product snapshots and validation

| Product | Foundation snapshot | Contract check | Native validation | Hardware baseline | Browser/release baseline | Status |
| --- | --- | --- | --- | --- | --- | --- |
| Foundation | `foundation-v1.0.9` release; current `main` `dc8b6db` | Pass | v1.0.9 native package passed MAIN trim, LFO extension, Credits/page routing, Howlin' Wolf audio/assets, host smoke, package, and evidence checks; current hardening also passes native checks | 0x856014 probe validation recorded; 0xB36014 remains unvalidated | v1.0.9 published and browser install passed; current `main` is unreleased hardening work | Green |
| NRDLR | `5dfba454f7e9bdca78412e7b44bf33c5d8a0c8f6` | Pass | v1.0.8 passed host smoke, audio evidence, persistence, and SAVE-page validation | Current voice, FX, LFO, persistence, and SAVE behavior tested successfully | v1.0.8 published, web installer passed; Hub indexing remains external | Amber |
| BoarO | `f26c70972c23e23af5012a48b2524f11910edb70` | Pass | Native and hardware validation passed after repository migration | Current v1.1.5 behavior tested successfully | v1.1.5 published and install baseline retained; Hub follow-up remains external | Amber |
| Laboratory | `f26c70972c23e23af5012a48b2524f11910edb70` | Pass | Pass, including generator, USB, measurement, scope, XY, DEV, and shared output paths | Generator, USB/scope, XY, effects, and `-24 dB` MAIN output paths tested successfully | v1.0.7 published, styled web assets deployed, and web install passed | Green |
| Phasewalk | `a091f8d324484ffd53564441da5cb29a981aa3b2` | Pass | Pass, including binaural engine, custom DEV calibration, XY, mirror, and release checks | Stereo headphones and USB audio evidence passed | v1.0.0 published and web install passed; intentionally not submitted to Hub | Green |
| The Elk | `5c0703c00f9deb83144caaf5a18081c7418d1d58` | Pass | v1.0.1 passed host smoke, Fingerbot, FX, Easter-egg, resource, and interface validation | String, Bass/Perc, octave, split, stereo Ensemble, Fingerbot, and safe-output checks passed | v1.0.1 published, styled web assets deployed, and web install passed; Hub status remains external | Green |

The local inheritance validators pass against the checked-in snapshots and
workflows. The retrofit changed provenance and pre-build validation only;
it did not change product audio, controls, or page behavior, so it does not
require a new hardware flash by itself.

## Remaining product work

### NRDLR

- Diagnose the contained eighth-part stereo buzz with stereo WAV and
  oscilloscope evidence before removing the seven-part stereo containment.
- Resolve the minor display interaction issue observed when all LFOs are active
  while changing parts.
- Perform the formal target timing/resource measurement using the NRDLR-specific
  measurement contract.
- Firmware Hub indexing remains an external follow-up; repository metadata,
  release assets, identity, and browser installation are not the same as Hub
  catalog acceptance.

### BoarO

- Replace the current FX implementations with Laboratory-refined versions
  after the Library contracts and characterization work are complete.
- The reported clipping-like resonant-filter transient was not reproduced with
  the studio reference headphones or USB recordings; it was isolated to the
  unsuitable or damaged desktop headphones used for the first audition. No
  BoarO DSP change is currently justified. Continue using the studio
  headphones for future hardware audio checks and reopen only with reproducible
  evidence.
- Keep those changes grouped into a meaningful release rather than cosmetic
  micro-releases.
- Firmware Hub indexing remains an external follow-up.

### Laboratory

- Continue the function-generator and two-channel Left/Right measurement work
  as a changing workbench rather than a permanent effects product.
- Promote only characterized Library effects and preserve the current safe
  output and display contracts.
- Keep calibrated DC/CV output explicitly outside the current FM-1 scope.

### Phasewalk

- Refine the four listening presets only if hardware listening identifies a
  useful change.
- Decide whether the XY visualizer needs further polish.
- The public release, corrected splash, mirror path, XY page, and hardware
  checks are complete. Further work is optional preset or visualizer polish,
  not a current release blocker.

### The Elk

- The v1.0.1 release and web installer are complete. Future work is optional:
  complete formal target CPU/RAM/resource measurement, refine the player-facing
  interface, add presets, and expand Fingerbot only when a new product goal is
  approved. The product-local Ensemble does not need to be promoted into
  Library before normal maintenance work.

## Foundation work completed

- Hardened toolchain acquisition against transient upstream mirror failures with
  bounded retries, verified caching, and unchanged provenance checks across
  Foundation, BoarO, NRDLR, Laboratory, and the generated product starter.
- Adopted the shared `framework/output.h` MAIN output service in Laboratory;
  its conservative `-24 dB` boot default is now covered by native and hardware
  verification.
- The Phasewalk and The Elk bootstrap cycles validated the starter fixes for
  generated titles, HTTPS repository metadata, long-press timing, Credits LED
  affordances, explicit host MASTER levels, target-safe fixtures, unity-build
  naming, and reusable native evidence bundles.
- Foundation v1.0.9 contains the cleaned Howlin' Wolf raster frames, the
  deterministic generator checks, and the one-shot audio variation. The
  current branch additionally carries the versioned-package deployment helper,
  optional manual deployment, and the related release-incident records.

## Foundation work remaining

- Add product-owned LFO modulation-route conventions when a product requires
  them; the LFO engine itself is already reusable.

## Maturity decision

Foundation is mature enough to serve as the controlled base for current
product work. NRDLR and BoarO are mature enough for refinement releases,
Laboratory is mature enough for measurement and effect experiments, and The
Elk has completed its first public release. The overall program remains
**Amber** because known audio-modeling work continues, 0xB36014 validation
remains deferred, and NRDLR/BoarO/The Elk Hub records still require external
administrator attention.

New synths may be bootstrapped from the current Foundation starter when the
remaining Amber items are explicitly accepted as product-specific deferrals.
Foundation Library is outside this inheritance contract: it is a reusable
effect catalog/library, not an FM-1 product interface. Its future maturity
gate should cover effect-module contracts, catalog metadata, and Laboratory
validation instead.
