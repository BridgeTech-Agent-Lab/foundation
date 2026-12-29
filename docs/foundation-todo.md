# Foundation TODO

This is the reusable-work backlog for future FM-1 instruments. These items
are intentionally separate from product-specific sound design and UI.

## Completed Foundation release scope

The Foundation v1.0.8 feature scope was organized around four focused
workstreams and is part of the published v1.0.9 release line:

- [x] Promote the safe MAIN output trim into a shared Foundation service and
  starter contract. The default must remain conservative at `-24 dB`, the
  adjustable range must remain `-24…0 dB`, and a product must not silently
  restore a louder level at boot. `framework/output.h` provides the bounded
  fixed-point service; Foundation integrates it first.
- [x] Extend the shared LFO contract with phase offset, explicit invert,
  reset/retrigger behavior, and optional lock/sync between selected slots.
  Preserve bounded fixed-point arithmetic and keep product routing and UI
  policy product-owned.
- [x] Complete the formal FM-1 target performance/resource measurement using
  the existing measurement procedure. The clean five-minute record is retained
  in `docs/foundation-target-performance-2026-12-23.md`.
- [x] Complete the reusable FX Library fixtures for bypass, gain, modulation,
  and stereo behavior. Foundation Library commit `347668b` adds the shared
  deterministic stereo fixtures and audio-analysis assertions; the remaining
  capture/spectrogram work is a separate workbench task below.

That release scope was completed only after Foundation native CI passed, the shared
framework tests pass, the available hardware checks pass, and each attempted
workstream has either verified evidence or a documented deferral. No release
tag is created merely for an intermediate milestone.

The published firmware baseline remains `foundation-v1.0.9`. Current `main`
is an unreleased hardening line after that tag: it includes the standard
short-page LED affordance, optional family decoration hook, standard HOME
descriptor/renderer, target-measurement starter contract, and their native
starter/probe checks. These changes are not part of the v1.0.9 package until a
new Foundation release is deliberately prepared. The cleaned Howlin' Wolf
frames and one-shot audio variation are part of v1.0.9 and are documented in
`docs/foundation-howlin-wolf.md`.

## Completed Foundation hardening

Phasewalk exposed several starter improvements that are now implemented in the
reusable Foundation workflow. They are workflow and contract hardening, not
new musical features:

- [x] Make the starter smoke test and WAV assertion agree: request a
  capture in the generated test or make the artifact check conditional.
- [x] Fix the starter handoff manifest path expression and add a workflow-level
  check so the candidate assembly script cannot bind `.read_text()` to a
  string literal.
- [x] Set the generated fm1-base `title` from the product display name and
  assert that the package manifest uses that name rather than the USB
  manufacturer name.
- [x] Centralize compact Firmware Hub identity encoding so native builds, web
  installers, and release preflight cannot drift apart.
- [x] Publish a small numbered native evidence bundle before strict handoff
  assertions fail, including revisions, generated identity values, manifest
  summary, package name, checksum, and assertion context.
- [x] Make the starter scaffold the standard three-second splash, DEV-entry,
  generated DEV-ID, shared-rendered Credits page, HOME LED affordance,
  SEL-driven DEV diagnostic pages, and native assertions for those paths.
- [x] Make the starter long-press smoke timing exceed the 90-frame gesture
  threshold with a documented 1600 ms margin.
- [x] Make the starter metadata overlay replace existing fm1.toml fields or
  insert missing optional fields, reject duplicate fields, and require a full
  HTTPS repository URL.
- [x] Make the starter overlay copy product-generated UI headers whenever a
  raster manifest is present, so products do not need to rediscover that
  workflow step.
- [x] Parse generated native and web workflow YAML during starter validation
  so indentation and syntax failures are caught before product CI is handed
  off to GitHub Actions.
- [x] Check that every product-owned runtime `framework/*.c` implementation
  is explicitly included in the application unity path before target build;
  test fixtures remain excluded from this runtime-source check.

The implementation is in the native-product template, the Foundation native
and web workflows, `tools/fm1_identity.py`, and
`tools/collect_native_evidence.py`. A generated starter is checked during the
Foundation native build before the Foundation package is built.

## Bootstrap contract

- [ ] Run the proposed 31-day Jamuary prototype pilot using the plan in
  [`docs/foundation-jamuary-31-day-plan.md`](foundation-jamuary-31-day-plan.md)
  before committing to the full schedule.
- [x] Define the complete-interface bootstrap rule in
  `docs/extending-foundation.md`. New products inherit the full functional
  standard interface by default; approved capability exceptions are recorded
  in the product conformance document.
- [x] Harden pinned toolchain acquisition for Foundation and every generated
  product workflow. Add bounded retries with backoff around
  `tools/setup_toolchain.sh`, cache verified SDK/toolchain checkouts by their
  lock-file hashes, and make tag-to-commit resolution robust against transient
  Gitee mirror failures. Preserve the pinned commit and checksum checks; a
  retry or cache hit must never weaken provenance. Validate the solution first
  in Foundation, then regenerate or update the starter so NRDLR, BoarO,
  Laboratory, and future synths inherit the same reliability layers.
- [x] Provide a documented product starter template, or a checked helper, that
  enables `APP_TOUCH` in `app.h`, calls `touch_on(1)` during UI initialization,
  calls `touch_poll()` once per foreground frame, and exposes `touch_keys()`.
  A product that includes `touch.h` without the `APP_TOUCH` declaration can
  compile successfully and still fail at the native link stage.
- [x] Add a bootstrap CI check that fails early with a clear message when a
  product uses touch input without enabling the touch service.
- [x] Provide a small product workflow skeleton covering source overlay,
  generated assets, pinned Foundation revision, package identity, host smoke,
  checksums, and candidate handoff artifacts. `tools/create_native_product.py`
  generates it from `templates/native-product/`.
- [x] Add a machine-readable compatibility checklist for the pinned
  `fm1-base` revision, including required app feature defines, lifecycle hooks,
  display assumptions, and known flash variants.
- [x] Generate a shared product version header from the same tag used for
  package identity, exposing `PRODUCT_VERSION_LABEL` as `VERSION: DEV` on
  development builds and the release version on tagged builds.
- [x] Overlay and integrate runtime framework sources, including
  `framework/instrument.c`, instead of copying only framework headers.
- [x] Include project `LICENSE` and `THIRD_PARTY_NOTICES.md` files in the
  generated starter, with the pinned Foundation revision and optional-feature
  licensing guidance.
- [x] Add an early target-arithmetic check for unsupported wide division,
  remainder, and compiler-extension operations that can otherwise fail late
  at the pi32v2 link stage.
- [x] Carry the opt-in target-performance diagnostic contract into every
  generated native-product starter: manual `target_measurement` dispatch,
  conditional `debug_stats = true` configuration, guarded
  `plat_stats_enable(1)` initialization, diagnostic-only package labeling, and
  evidence fields for the flag, build identity, package hash, and measurement
  provenance. Normal development and release builds must remain stats-free.

## Reusable performance input

- [x] Add `framework/keyboard.h` as the shared keyboard/range contract. It
  centralizes the FM-1 note-label convention, physical key mapping, player,
  Bass/Perc, and string ranges, production/DEV octave bounds, voice checks,
  and note-name rendering. The starter and Foundation probe exercise exact
  endpoint coverage; ambiguous non-Foundation behavior must be confirmed with
  the prompter before implementation.
- [x] Add a reusable callback-driven input pump that combines touch edge
  detection, MIDI decoding and source filtering, note ownership, release
  ordering, realtime/CC dispatch, and panic recovery. Products provide only a
  key-to-note mapper and musical note callback; the helper retains pressed
  touch notes so octave changes cannot redirect their later release.
- [x] Extract a product-neutral note-event service for physical keys and MIDI:
  selected-channel filtering, note-on, note-off, velocity-zero note-on,
  duplicate-note counting, full `0–127` policy, and panic clearing.
- [x] Add a reusable gate-source tracker that can combine physical keys and
  MIDI notes without coupling note numbers to pitch generation. Products
  should be able to choose held-key gating, mute gating, or pitch mapping.
- [x] Document the transport/gate contract, including what happens when a
  source is already held while PLAY starts or stops.
- [x] Add shared host fixtures for overlapping sources, repeated notes,
  release ordering, channel changes, and panic recovery.

## Reusable page and control contracts

- [x] Add a higher-level page controller over the descriptor router. It
  centralizes short-page entry selection, declared exit handling, performance
  controls, and entry/exit LED composition while preserving the low-level
  router for compatibility.
- [x] Provide a modal-page input helper with explicit entry and exit controls,
  LED indication, and a product-declared list of performance controls that
  remain active on short-press pages. `framework/page.h` provides the fixed
  descriptor/router contract; long-press modal pages remain product-isolated.
- [x] Define and test the complete short-press family graph in the generated
  starter. GLO, FX, and SEQ can each jump directly to the other two families;
  destinations open on page one and HOME returns to root. Products may suppress
  a route only through an explicit conformance exception.
- [x] Harden the standard short-page LED affordance. HOME and every active
  short-press family must illuminate all enabled short-page entry buttons so
  the complete available navigation graph remains visible. Drive availability
  from the capability manifest, keep Credits/DEV/Easter eggs and explicitly
  product-specific actions as separate exceptions, and add starter host tests
  for HOME plus each available short-page family. This is complete on current
  `main` and remains unreleased until the next Foundation release is selected.
- [x] Add an optional decoration/raster hook to the standard family renderer,
  modeled after the existing Credits decoration callback. The shared family
  layout, navigation, and text contract must remain Foundation-owned; products
  may supply an optional asset-backed decoration without replacing the renderer
  with a product-local page. Keep raster assets capability-gated and excluded
  at build time when unused, and add host coverage for decorated and undecorated
  family pages. The nullable `FmRenderDecoration` callback is part of
  `FmStandardFamilyRenderModel`; the generated starter leaves it unset.
- [x] Add the standard HOME descriptor and renderer. `FmHomeDescriptor` and
  `FmHomeRenderModel` provide the shared title, note/master status, seven
  encoder cells, and footer layout; products supply labels, live values, and
  optional decoration without replacing the Foundation HOME renderer. The
  generated starter and Foundation probe use this contract by default.
- [x] Make the OCT−/OCT+ behavior a declared product policy so short-press
  MIDI/FX pages can preserve it while long-press informational pages can
  remain intentionally limited. The page descriptor carries the policy as a
  performance-button mask.
- [x] Provide a standard Credits-page helper showing product name, version,
  generated package identity, Foundation attribution, and the universal HOME
  exit convention. Long EDIT opens Credits from the root and every active
  `FM_PAGE_SHORT` page; modal pages retain their own input ownership and
  suppress the underlying page-entry LED while active.
  framework/credits.h supplies the product-owned content descriptor.
- [x] Provide a standard MIDI-management page model for channel selection,
  clock/tempo controls, CC monitoring, source selection (ALL/OFF/USB/TRS),
  and future CC-to-parameter routing. Bluetooth remains reserved for a future
  Foundation generation rather than being presented as an unavailable option.
- [x] Provide an optional absolute MIDI CC-to-parameter router. Products
  declare CC-to-control routes; the helper scales inclusive `0–127` values,
  leaves application/dirty-state policy product-owned, and reserves
  channel-mode CCs for panic and transport behavior.
- [x] Provide callback-driven standard renderers for Credits, MIDI, FX, and
  inert stub pages, plus the shared MAIN Output and LFO pages. Products supply
  typography, color, and optional decoration; the shared renderer owns the
  layout contract and field placement. Foundation CI requires new shared-page
  call sites and rejects the retired MAIN Output border layout, preventing a
  family page from silently reverting to an older product-local style.
- [x] Complete the standard FX calibration-page rollout for internal trimpots.
  Foundation provides the bounded descriptor/state helpers, the standard
  `SEL: NEXT CALIBRATE` renderer, and host fixtures in
  `framework/calibration.h`, `framework/render.h`, and the corresponding test
  files. The Elk, Laboratory, BoarO, and NRDLR now supply descriptor-backed
  calibration pages and use the shared renderer. Phasewalk has no Library FX
  calibration pages and is not part of this rollout.
- [x] Define the standard DEV-page contract. `framework/dev.h` owns shared
  DEV page state, current-note/source/gate tracking, unrestricted diagnostic
  octave movement, and deterministic cross-source release behavior;
  `fm_standard_render_dev()` owns the identity and current-input layouts.
  `framework/dev_test.c` and `framework/render_test.c` cover the state and
  renderer contracts, and generated starters inherit both automatically.
- [x] Add DEV capability flags for MIDI, keybed, and octave diagnostics. The
  flags are available to products that adopt the standard DEV renderer;
  unsupported fields are reported as unavailable rather than being faked. A
  product with genuinely valuable diagnostic pages may retain an explicitly
  approved custom DEV exception instead of discarding those diagnostics.
- [x] Add a standard Foundation HOME-family descriptor and renderer. Include
  complete starter wiring and host coverage, then require the bootstrap audit
  to classify every exposed product page as Foundation-rendered or an
  explicitly approved `CUSTOM` exception. A product-local renderer must not
  fill a missing Foundation abstraction. The descriptor, renderer, starter
  wiring, probe application, and native package assertions are complete on
  current `main`.
- [x] Audit existing product-specific DEV pages against the shared DEV
  contract. The Elk uses the standard Foundation DEV renderer. Laboratory,
  NRDLR, and Phasewalk are approved custom DEV exceptions because their pages
  expose measurement, drone/field, or oscillator-calibration diagnostics that
  the standard identity/current-input page cannot replace without loss. BoarO
  remains a separate deferred exception; its DEV behavior must not change
  without the prompter's approval. No product may duplicate the standard
  renderer while claiming to use the standard DEV contract.
- [ ] Add an explicit `fm_standard_render_calibration` source assertion to The
  Elk's native workflow, matching the enforcement already present in the other
  migrated product workflows.
- [ ] Separate FX page width from Library effect capacity. Four controls are
  the default K1–K4 layout per page, not the maximum number of normal
  parameters an effect may own. Add explicit normal-effect page descriptors
  and calibration-page descriptors that share the four-control layout while
  retaining their different ownership/access semantics. Preserve the
  `EDIT → SEL` calibration-entry contract when adopted, and add tests for an
  effect with more than four normal parameters. This is required before a
  multi-page product effect such as The Elk's Stagline can be promoted into
  Foundation Library.
- [ ] Nice to have: add an explicit renderer kind to `FmPageDescriptor` so
  each page declares `MIDI`, `LFO`, `FX`, `MAIN_OUTPUT`, or intentional
  `CUSTOM` rendering. Use that metadata to make page dispatch and CI coverage
  exhaustive, reducing the chance that a standard family page silently falls
  back to a product-local canvas layout.
- [x] Provide a reusable persistence schema/migration helper and generic
  bounded slot backend. Products own explicit payload bytes and migration
  callbacks; `framework/persistence.h` validates the envelope, CRC, slot
  bounds, payload capacity, and version range, and provides save/load/clear
  operations plus deferred-write scheduling. `framework/persistence_test.c`
  covers current records, corruption, newer versions, undersized output,
  migration, empty slots, clearing, and deferred saves.
- [x] Add a target resource and callback budget gate. `sizes.json` is checked
  against product-owned flash/RAM/pool/RAM-text budgets, unsafe callback
  operations and unbounded loop growth are rejected statically. Runtime timing
  evidence is recorded by `docs/fm1-target-performance-measurement.md`.
- [ ] Define a safe pre-splash choice contract. FM-1 calls `app_splash()` before
  `app_init()`, while the existing `plat_store_load()` path is main-loop-only;
  products therefore cannot safely read a persisted boot counter or platform
  entropy from a splash callback today. Provide a read-only pre-splash source
  (and an explicit wear-safe write policy if boot counters are persisted), then
  add host coverage that validates the asset actually selected before app
  initialization. Do not permit product code to read flash directly.

## Reusable modulation

- [x] Promote BoarO's elapsed-time ARP advancement into Foundation. Preserve
  the simple one-frame test helper, add elapsed-time catch-up behavior with
  bounded target-safe arithmetic, and update consuming product snapshots only
  after Foundation and product timing tests pass.

- [x] Add a fixed-point LFO bank with up to 16 product-selected slots, sine,
  triangle, rising/falling saw, and square waveforms, free-running rate,
  depth, offset, polarity, reset, retrigger, and deterministic host tests.
- [x] Add an optional normalized LFO control state that maps product-owned
  7-bit controls to rate, depth, offset, waveform, polarity, enable, and
  retrigger settings without imposing a UI, MIDI, or persistence policy.
- [x] Complete the additive LFO phase/mode extension: normalized phase,
  invert, reset/retrigger, and bank-master lock/sync with Foundation host and
  hardware evidence.
- [ ] Add product-owned modulation routes so LFOs can target synth and FX
  parameters without overwriting stored/manual values. Products must define
  range mapping, smoothing, and MIDI CC policy.
- [ ] Add random/sample-and-hold LFO waveforms after a product demonstrates a
  useful musical requirement.

## Assets, identity, and release readiness

- [x] Standardize the raster asset pipeline: source images live under
  `docs/ui/<product>/`, `docs/ui/raster-assets.json` declares each asset, and
  `tools/generate_raster_assets.py` produces checked-in headers with a
  deterministic `--check` mode and per-asset compressed-byte budget. The
  generated product starter now includes the generator, wrapper, and asset
  workflow trigger.
- [x] Generate a reusable identity display path so development and release
  package identities can be shown on-device without product-specific string
  handling. The Foundation workflow generates identity.h from the package
  version and the Credits descriptor consumes it.
- [x] Add a reusable release preflight that verifies identity prefix,
  version-derived package identity, manifest license, source URL, artifact root
  structure, and SHA-256 handoff files. `tools/release_preflight.py` is used by
  the Foundation workflow and copied into generated product starters.
- [x] Keep a Foundation compatibility matrix for `fm1-base` revisions,
  feature defines, flash IDs, and hardware validation status.
- [x] Provide a reusable web-installer and release workflow in the starter.
  Generated products receive a versioned installer template, pinned Web MIDI
  modules, release-package/hash validation, a tagged-release website archive,
  and a deployable candidate artifact plus the canonical
  `fm1-firmware/tools/deploy-web-assets.sh` deployment helper.
- [x] Make generated firmware download URLs immutable and release-versioned.
  The rendered install page and installer must point to
  `<product>-<version>.fwsc`, while older versioned packages remain available.
  The stable `*-usb.fwsc` path may remain as a convenience alias but must not
  be the installer’s source of truth. The Foundation workflow now requires the
  exact versioned GitHub release asset, and the canonical deploy helper checks
  that the package filename matches the installer’s `RELEASE_VERSION`.
  Validate the page, installer, package, identity, size, and checksum as one
  release unit. The updated Foundation starter applies this to future
  products; existing products will migrate when their next Foundation-based
  release is prepared.
- [x] Document release-cadence guidance: wait at least 24 hours between
  releases of the same product, and release only when a meaningful, validated
  body of work has accumulated. If a long period passes without a release, a
  smaller maintenance release is acceptable so completed work is not stranded
  indefinitely. This is a release coordination rule, not a reason to delay
  unrelated products.

## Lessons from NRDLR

NRDLR demonstrated that these concerns are reusable Foundation boundaries, not
drone-specific features: touch-service activation, source-independent gate
tracking, short-page performance controls, Credits identity display, generated
raster assets, and release-oriented CI checks. The next product should be able
to opt into each through a documented helper or template rather than copying
and rediscovering the integration rules.

## Lessons from The Elk

- [x] Record the product-local animated-raster synchronization incident. The
  Howlin' Elk Easter egg initially drew the next frame into the shared canvas
  without calling `cv_begin()`. The Foundation graphics path uses `cv_begin()`
  as the LCD synchronization barrier before reusing that canvas; omitting it
  allowed a visible frame flash when the larger, near-full-screen animation
  crossed the display workload threshold. The Elk now calls `cv_begin()` before
  each animation frame, and its final generated placement is X=28, Y=10.
- [ ] Consider a reusable animated-raster helper or contract that requires
  canvas synchronization before every blit and provides a bounded host or
  target timing check. Product-owned Easter eggs may remain custom, but they
  must not bypass the shared canvas lifecycle when they reuse `cv_px`.

## Cross-product roadmap

These items coordinate work across Foundation, Foundation Library, and the
Foundation-derived products. They are planning items, not claims that the
underlying behavior is already implemented.

### Foundation Library

- [ ] Define and test the meaning of `100% MIX` for every effect. At full mix,
  the effect must deliver its intended wet signal without unintended dry-signal
  leakage or an undocumented level change.
- [ ] Add a second, maintainer-facing effect-calibration page for hidden
  trimpot-style parameters. Decide which values are calibration constants,
  which are player parameters, and whether calibration survives power cycles;
  any persistence must use an explicit versioned schema and safe write policy.
- [ ] Research and model component-era imperfections with evidence rather than
  assumptions: germanium transistor gain, leakage, temperature behavior, and
  why its gain differs from silicon; germanium diode forward voltage and its
  material cause; carbon-composition resistor excess noise; and the electrical
  and tonal differences among PP, PET, PPS, PEN, and PTFE film capacitors.
  Verify the claim that film-capacitor choice is critical to filter behavior
  before making it part of an effect contract.

### NRDLR

- [ ] Add save/restore slots for inspiring randomized patches. Define slot
  count, overwrite confirmation, persistence schema/versioning, and whether
  transport state, MIDI settings, MAIN trim, FX state, and LFO state are saved.

### The Elk

- [ ] Evaluate The Elk as a candidate Isla Instruments Kordbot companion.
- [ ] Prototype a Kordbot-style matrix/Etch-a-Sketch chord selector using
  PRESETS and K4 to address 32 chord types, including major, mMaj7, and
  three-tone-plus-ninth families.
- [ ] Design a stacking polyphonic chord arpeggiator that holds each chord
  note until the chord is complete, with the number of generated notes bounded
  by SPREAD.
- [ ] Once a chord is selected, make a keybed press trigger the selected chord
  at the chosen SPREAD and optionally fire the chord arpeggiator. This would
  replace The Elk's current arpeggiator after the new behavior is validated.

### Release and documentation chores

- [ ] Deploy styled web assets for every product. This remains a coordination
  chore and should stay visible until each live installer is verified.
- [ ] Make Credits pages consistent across products, allowing each product's
  own icon while keeping the content hierarchy, open/close behavior, and
  identity/licensing fields consistent.
- [ ] Make Credits accessible from every short-press page family in every
  product, with the same open and close experience and correct LED state.
