# Foundation starter incidents

This log records bootstrap failures found while creating new product
repositories. It distinguishes defects in the Foundation starter from
product-local edits made after generation.

> **Status: COMPLETE — historical record only (updated 2026-12-28).**
>
> This incident log achieved its purpose. The recorded Foundation starter
> defects were converted into reusable starter behavior or validation, and
> the subsequent The Elk bootstrap completed with a short, bounded correction
> cycle. No open corrective action remains in this log. Future bootstrap
> failures should be recorded as new incidents rather than reopening this
> historical record.

## Phasewalk native workflow YAML — 2026-12-23

Phasewalk was generated from the Foundation native-product starter and its
first GitHub Actions run was rejected before any job started:

```text
Invalid workflow file: .github/workflows/phasewalk-native-build.yml#L351
You have an error in your yaml syntax on line 351
```

The generated starter template was valid. During the product-local rename
from `phasewalk-native-probe` to `phasewalk-native-build`, the artifact
`path:` field was accidentally given one extra indentation level beneath
`with:`. The product workflow was corrected in commit `b178a9a` and parsed
successfully with Ruby's YAML parser before being pushed.

No Foundation template or shared framework change was made for this incident.
The next new product should be generated normally and its workflow should be
parsed locally after any product-specific rename or artifact-name edit. If a
freshly generated workflow fails without local modification, then the starter
template itself should be repaired and the Foundation starter checks updated.

## Phasewalk native host smoke — 2026-12-23

Phasewalk reached the native host smoke stage and reported both generated
starter expectations successfully:

```text
ok app_name == 10
ok note == -1
host: 200 ms simulated, 0 blits, render 0.0% of real time (host CPU)
Error: Process completed with exit code 1
```

The failure is a starter workflow/test contradiction. The generated
`phasewalk/tests/basic.txt` contains only the two expectations above; it never
sends the host simulator's `wav <file>` command. The shared native workflow
then unconditionally runs:

```sh
test -s "${PRODUCT_DIR}/build/host/${PRODUCT_DIR}-native.wav"
```

Because no `wav` command was issued, that file is not created, so the smoke
stage exits after the visible expectations pass. The upstream compiler
warnings are non-fatal and are not the cause. Foundation resolved this by
adding a deterministic WAV capture command to the generated starter smoke
test; no Phasewalk DSP change was indicated by this failure.

## Phasewalk handoff assembly — 2026-12-23

After the host smoke fix, Phasewalk failed while assembling the verified
handoff candidate:

```text
Traceback (most recent call last):
  File "<stdin>", line 10, in <module>
AttributeError: 'str' object has no attribute 'read_text'
```

The generated handoff script in the Foundation native-product workflow parses
the manifest with an unparenthesized path expression. Python therefore binds
`.read_text()` to the final string literal (`"firmware.json"`) instead of to
the complete `Path` expression. Phasewalk fixed its copied workflow by
parenthesizing the path before calling `.read_text()`; the workflow YAML parses
successfully after that correction.

This was a Foundation starter defect, not a Phasewalk application defect. The
native-product template now contains the parenthesized expression and the
starter validation checks that handoff path.

## Phasewalk release preflight metadata — 2026-12-23

Phasewalk then reached release preflight but failed the generated manifest
name check:

```text
manifest name mismatch: 'BridgeTech Dynamics' != 'Phasewalk'
```

The starter workflow changes `usb_manufacturer` to `BridgeTech Dynamics` and
passes the product display name (`Phasewalk`) as the expected manifest name,
but it does not set fm1-base's optional `title` field. fm1-base therefore uses
the manufacturer as `firmware.json`'s display name. Phasewalk fixed its copied
workflow by writing `title = "Phasewalk"` (or replacing an existing title)
before the build. This keeps the USB manufacturer and user-facing firmware
name distinct.

This was another Foundation starter workflow defect. The native-product
template now sets the product title from `PRODUCT_DISPLAY_NAME` and preflight
asserts that the generated manifest name matches it.

## The Elk native overlay — missing title field in pinned template — 2026-12-23

The Elk was generated from the Foundation starter and its first native build
reached the product overlay stage, then failed with:

```text
Build failed at Overlay product application and framework
metadata update failed for title
```

The workflow attempted to replace a `title = ...` line in the copied
`fm1-base/template/fm1.toml`. The pinned `fm1-base` revision did not contain a
title field, so the replacement count was zero even though the product name,
USB product, and other metadata fields were present. The resulting failure
was deterministic and occurred before compilation; no The Elk application or
framework source was implicated.

The Elk corrected its copied workflow by replacing an existing title when
present and inserting `title = PRODUCT_DISPLAY_NAME` immediately after the
`name` field when the pinned template omits it. The Foundation starter now
makes this behavior reusable: metadata overlays treat optional template
fields as insert-or-replace operations, and the starter contract check
exercises both an old template without `title` and a newer template that
already contains it.

## The Elk native package — non-URL site metadata — 2026-12-23

After the title-overlay correction, The Elk reached native package assembly
and failed with:

```text
Build failed at Build native package stage
fm1.toml site 'BridgeTech-Agent-Lab/the-elk': an https:// address
```

The generated workflow supplied the repository slug as `PRODUCT_REPOSITORY`
and copied that value into both the `repo` and `site` fields. The pinned
fm1-base package validator requires `site` to be an HTTPS URL, so the failure
was metadata-only and occurred before product compilation could complete.

The Elk corrected its workflow to use
`https://github.com/BridgeTech-Agent-Lab/the-elk` as the repository value.
This also gives release preflight a valid source URL. The Foundation starter
now makes the distinction explicit: repository identity and repository URL are
different concepts, and generated `fm1.toml` site metadata must always be a
fully qualified HTTPS address.

## The Elk native host smoke — long-press test too short — 2026-12-23

The Elk then reached native host smoke and failed only the generated Credits
expectation:

```text
ok dev_ui == 0
FAIL expect credits_page == 1, got 0
ok credits_page == 0
host: 518 ms simulated, 5 blits, render 0.0% of real time
```

The product implementation uses Foundation's standard 90-frame long-press
threshold. The host advances the foreground UI approximately every 16 ms, so
the generated test's `wait 100` held EDIT for only about six UI frames. It
checked `credits_page` before the long-press event could be emitted. The
compiler warnings in the same log were unrelated and non-fatal.

The Elk corrected its copied smoke test to hold EDIT for 1,600 ms, which
provides enough time for the standard threshold while remaining a deterministic
host assertion. Foundation now uses that margin in the generated starter test
and bootstrap contract checker.

## Clean starter validation — duplicate family dispatch and DEV octave omissions — 2026-12-28

The first disposable clean-starter host probe exposed two omissions that were
not visible in the static bootstrap checks:

- short family entry buttons were dispatched on button-down and then dispatched
  again on the matching short-press release, so the first GLO or FX press
  opened the second page of the family;
- the generated DEV handler accepted HOME and SEL but did not pass OCT-/OCT+
  through to the standard DEV octave state.

The native-product template now dispatches every family entry from the
short-press event exactly once, preserves DEV octave control through the
standard `fm_dev_set_octave` path, and keeps ARP available from the root page.
The disposable probe's host smoke test is the acceptance evidence for these
behaviors. No existing product repository was changed.

## The Elk Credits screen — HOME LED affordance missing — 2026-12-23

The first safe-silence hardware validation passed the visual Credits and HOME
navigation checks, but the `HOME` button remained unlit while Credits was open.
The product had copied the starter's Credits state and exit handling, but the
starter application did not compose any `FmLedFrame` policy for modal pages.

The Elk corrected this by lighting `HOME` and `EDIT` while Credits is active,
lighting `EDIT` in DEV mode, and adding host expectations for the Credits HOME
LED. The Foundation starter now includes this LED affordance in its Credits
contract and tests it alongside `credits_page` and HOME exit behavior; an exit
button that works but is not advertised is an avoidable hardware usability
failure.

## The Elk audio smoke — implicit host MASTER level — 2026-12-23

The first output-scaling correction reached the audio smoke test, but the test
failed its meaningful-level assertion:

```text
FAIL expect string_output_peak >100000, got 91755
```

The simulator's default platform MASTER is `2048` (50% of its Q12 range), but
the test threshold was chosen as though the platform MASTER were full-scale
`4096`. The product's `MAIN = -24 dB` trim and the corrected 24-bit output
scaling were functioning; the test had simply left an implicit simulator
condition undocumented.

The Elk now sets `master 4096` before its audio assertions. Foundation starter
audio fixtures should set platform MASTER explicitly whenever they assert an
absolute output level, so host defaults cannot turn a valid signal into a
spurious bootstrap failure.

## Bootstrap contract omissions discovered during Phasewalk UI work

### Phasewalk product splash hook not enabled — 2026-12-23

Phasewalk implemented `app_splash()` with a visible product splash and a
3.2-second delay, but its `app.h` did not define `APP_SPLASH`. fm1-base only
calls the product splash hook when that contract define is present; otherwise
it renders its fallback splash and returns immediately. On hardware this made
the visible splash appear for less than one second even though the delay was
present in the product source.

Phasewalk corrected its product header by adding `APP_SPLASH`. The incident is
product-local, and the Foundation starter now includes the splash contract
define and stub hook by default, with validation that generated products retain
the contract.

### Phasewalk standard credits and splash/DEV expectations — 2026-12-23

Phasewalk also made explicit two product-facing contracts that should be part
of the Foundation starter rather than rediscovered during product work:

- Every product's Credits screen should use the established Foundation/BoarO
  template: product name, version, package identity, author, development
  assistance, upstream platform and author, license, independent-project
  status, and no-manufacturer-affiliation notice. Product artwork is optional
  decoration and must not be a prerequisite for a complete Credits screen.
- The product splash should remain visible for three seconds, and holding
  `EDIT` during that splash/boot interval should enter the product's DEV mode.
  DEV mode should expose the generated DEV ID and provide the standard `SEL`
  page navigation and `HOME` exit behavior.

Phasewalk now implements these expectations locally. The Foundation hardening
round should add a starter Credits template, a three-second splash contract,
and native assertions for DEV entry, DEV ID visibility, Credits content, and
the corresponding exit behavior so new products inherit the behavior by
construction.

## Post-bootstrap product implementation incidents

These incidents are kept separate from fresh-starter failures. They begin
after the bootstrap candidate has passed and concern product-owned feature
work, while still recording patterns that can improve Foundation guidance.

### The Elk alternate splash — pre-splash persistence and entropy boundary — 2026-12-25

The Elk added an alternate startup splash intended to be selected rarely. The
first implementation selected the variant in `app_init()`, but FM-1 calls
`app_splash()` before `app_init()`. Hardware therefore showed only the normal
splash. Moving selection into `app_splash()` proved that the alternate asset
and renderer were valid.

The temporary 50% hardware test then showed the second boundary: at the time
`app_splash()` runs, `plat_ms()` is effectively the same early-boot value on
each power cycle. The fixed seed consequently produced the same result every
time, so the alternate splash appeared on every boot. The host test initially
missed the first defect because it checked the selection flag after
`app_init()`, rather than asserting which variant `app_splash()` had rendered.

FM-1's existing `plat_store_load()` contract is explicitly main-loop-only, so
The Elk must not read persistent flash directly from its splash callback. A
true persisted boot counter or pre-splash entropy source requires a Foundation
or fm1-base contract that provides a safe read before `app_splash()`, with an
explicit wear policy for any write. The alternate splash experiment was
therefore reverted to The Elk commit `31a2e50` in revert commits `a01e430`,
`07ccf48`, and `56d3c28`.

This is a Foundation platform-boundary finding, not a product renderer bug.
Future host coverage must exercise the variant-selection decision before
`app_init()` and must not treat a post-splash flag check as visual evidence.

### Laboratory effect-roster churn — transient bench configuration treated as a permanent contract — 2026-12-26

Laboratory was reduced to a Rad Bone-only candidate to investigate a repeatable
XY/SCOPE display freeze while Rad Bone was active. The other four effects were
already bypassed for the experiment, but their compiled state, page
registration, synchronization paths, and effect-bank UI still remained in the
candidate. Removing them was therefore a valid isolation step, not a
multi-effect stress test.

The correction initially caused unnecessary churn: the native smoke fixture
retained detailed expectations for every removed effect, and README, manual,
routing, conformance, measurement, and release-note text was rewritten to
describe the temporary one-effect roster. That made a routine calibration
configuration look like a permanent Laboratory product-contract change.

The durable rule is now recorded in Laboratory's measurement contract:

- the effect roster is a bench configuration and may change regularly;
- stable tests remain stable, while roster-specific assertions are limited to
  the minimum needed to prove the currently registered candidate is present,
  reachable, bypassable, and routed correctly;
- historical assertions for removed effects do not remain in the main smoke
  fixture; and
- product documentation describes the stable registered-effect interface and
  changes only for user-visible or contractual behavior, not for every routine
  effect swap.

This was a process and product-workbench lesson rather than a defect in the
Foundation runtime. No Foundation application or framework code change is
required. The Foundation lesson is to distinguish stable starter contracts
from temporary product-owned bench rosters when reviewing future Laboratory or
other Foundation-derived work.

**Disposition: recorded and closed.** Laboratory captured the rule in commit
`b5a5caa`; future Foundation hardening should preserve this distinction in
starter guidance and review checklists.

### The Elk FX-family ownership divergence — product-owned Stagline attached to the Library FX family — 2026-12-26

The Elk's five-page Stagline interface was placed in the standard `FX` page
family even though Stagline is a product-owned synth feature, not a
Foundation Library effect. The current product code routes the `FX` button
directly into a hard-coded five-page Stagline state (`starter_fx_page`), while
the Foundation Library FX contract defines that family for registered Library
effects, their visible parameters, bypass, calibration, `SEL` navigation, and
`HOME` exit.

This was confirmed by three pieces of evidence:

- The Elk's conformance document explicitly says that it omits Foundation's
  generic FX shell and owns Stagline locally.
- `the-elk/app.c` renders the string and Bass/Perc voices, then calls
  `fm_elkorus_process()` directly, with no Library effect registry or generic
  slot layer.
- The product contract calls the five Stagline pages an `FX` family, which
  conflates the product's signature post-synth feature with the Library's
  reusable-effect family.

The mistake was architectural naming and ownership, not audio routing. The
intended audio order remains valid:

```text
string voices + Bass/Perc → Library FX → Stagline → MAIN → output
```

Rad Bone can therefore be integrated before Stagline as planned. However,
adding it is not currently a zero-touch “effect slot #1” operation: The Elk's
workflow does not check out Foundation Library, and its `FX` page controller
has no generic Library-effect registry. The product must first separate the
product-owned Stagline feature family from the Library FX family, then add a
pinned Library dependency, effect registration, routing, controls, and host
coverage for Rad Bone.

This incident repeats the broader Foundation page-ownership lesson: a shared
page family must not be selected merely because its button label is convenient.
Foundation guidance should define page-family ownership explicitly:

- product-owned synth features use product feature families;
- Foundation Library effects use the Library FX family; and
- a product may compose both in its audio chain without making them the same
  UI family.

No runtime code was changed while recording this incident. The next The Elk
integration pass should preserve Stagline's behavior while moving its pages
out of the Library FX ownership model and adding Rad Bone as the first actual
Library FX slot.

### Foundation FX parameter capacity — page width encoded as effect maximum — 2026-12-26

The Foundation Library review initially described four parameters as the
maximum visible parameter count for an effect. That description exposed a
Foundation contract defect: four is the FM-1 page width/default (`K1`–`K4`),
not the intended maximum number of parameters an effect may own.

The current code has nevertheless encoded four as an effect-wide limit in
multiple places:

- `FOUNDATION_LIBRARY_MAX_PARAMETERS` is `4` in the Library effect contract;
- the product FX shell rejects descriptors with more than four parameters and
  stores only four values per effect; and
- calibration metadata has a separate four-parameter ceiling without a
  general normal-parameter page model.

This is why Stagline appeared to require a new multi-page effect descriptor
when promoted from The Elk into Foundation Library. The five-page Stagline
surface is not evidence that an effect should be split into five unrelated
effects; it is evidence that the shared contract confused per-page control
width with total effect parameter capacity.

The existing `FX CAL` behavior provides the correct architectural clue. A
normal FX page and an FX CAL page are both effect-owned subpages reached by
the same product navigation machinery. Their semantic difference is the
parameter kind, not the rendering or page mechanics:

- normal pages expose player-facing effect parameters;
- calibration pages expose maintainer-only trimpots and use the calibration
  labels and access policy; and
- `FX` returns to the selected effect's normal view while `HOME` exits the FX
  family.

The hardening correction is therefore to preserve four controls *per page*
while separating it from total effect capacity. The shared model needs an
explicit normal-page descriptor and an explicit calibration-page descriptor,
both using the same bounded four-control page width. The total parameter
capacity must be chosen and measured independently for FM-1 RAM/flash, rather
than silently inheriting the display width.

This incident affects future Library effects, including Stagline, and the
product FX shell. No runtime code was changed while recording it. Future
Foundation hardening should add multi-page effect metadata, retain the
existing `SEL`/`FX`/`HOME` semantics, and add contract tests proving that an
effect with more than four normal parameters can be paged without changing
the four-control screen layout.

### The Elk standard-page renderer divergence — 2026-12-24

After The Elk's initial HOME/FX work passed hardware validation, its FX page
was visibly different from Foundation's standard pages. The product-local
`starter_draw()` renderer called `cv_text()` and `cv_rect()` directly for its
Credits, DEV, MAIN, FX, and HOME layouts. The shared Foundation renderer was
present in the copied framework, but The Elk did not include `framework/render.h`
or provide the `FmStandardRenderOps` callbacks that connect Foundation styles
to the platform typography and colors.

This was not a DSP or shared-renderer defect. It was a bootstrap integration
gap: Foundation provides reusable rendering primitives, but a product must
explicitly adopt them. The Elk is correcting the standard pages by routing
Credits through `fm_standard_render_credits()` and the remaining standard
layouts through `FmStandardRenderOps`; its MIDI keybed remains a deliberate
product-owned decoration.

The existing Foundation TODO for an explicit renderer kind on
`FmPageDescriptor` remains the longer-term prevention measure. Until that
metadata and CI coverage exist, a new product should explicitly audit every
standard page for a shared-renderer call site and mark only genuinely
product-specific canvases as custom.

### Phasewalk UI/engine development — host smoke link failure — 2026-12-23

The first Phasewalk public/DEV UI implementation failed during native host
compilation:

```text
warning: implicit declaration of function 'fm1_delay_ms'
/usr/bin/ld: undefined reference to `fm1_delay_ms'
build: the host simulator did not compile
```

The new splash-time DEV-entry path used the target-only `fm1_delay_ms()` API
without excluding it from the host build. Phasewalk corrected this by
guarding the splash delay and held-button detection with `#ifndef PLAT_HOST`.
The correction is product-local; the Foundation starter itself was not the
source of this failure. Future product feature work should compile host paths
after adding any target-only platform call.

### Phasewalk UI/engine development — HOME exit hardware discrepancy — 2026-12-23

The Phasewalk DEV page was intentionally entered with EDIT and declared HOME
as its Foundation page-controller exit. The host scenario verified the return
to the public page, but hardware initially remained on the DEV screen after
HOME was pressed.

The product was processing button gestures and encoder input from both
`app_frame()` and `app_input_only()`. Foundation's reference lifecycle handles
product gestures once from `app_frame()`; the duplicate path could consume the
HOME release before the UI frame observed it. Phasewalk made
`app_input_only()` inert, matching Foundation's pattern, in commit `534db7d`.

This was a product-owned input integration defect, not a Foundation page
controller defect. Future products should test page entry and HOME exit on
hardware after adding their first product-owned page family, even when the
native scenario passes.

### Phasewalk UI/engine development — mirror refresh omission — 2026-12-23

Phasewalk's native candidate passed its normal build and hardware checks, but
the manual screen-mirror check failed. The candidate workflow did contain
`mirror = true`, and the product rendered both pages with `cv_blit()`. The
product nevertheless omitted Foundation's redraw contract: `APP_REDRAW` and
`app_redraw()`.

Because the product's display signature correctly suppressed unchanged frames,
the mirror client's refresh request could not invalidate the screen and obtain
a fresh frame. Phasewalk adopted the redraw hook in its product header and
implementation. This was a product-owned Foundation-integration omission;
future products should test mirror refresh after introducing display-state
signature suppression.

### Phasewalk audio-engine development — product framework source not linked — 2026-12-23

Phasewalk's fixed-point binaural engine passed its standalone framework test
and target-arithmetic check, but the native package link failed with an
undefined reference to `fm_binaural_phase_increment`.

The new `framework/binaural.c` file was copied by the workflow but was not
automatically linked by the FM-1 unity build. Phasewalk already included its
other product-owned framework implementation directly from `app.c`, so the
engine needed the same explicit inclusion. Phasewalk corrected this in commit
`afda3e7`.

This was a product-owned unity-build integration omission. Future bootstrap
hardening could either validate that every product-owned framework source is
reachable from the unity translation unit or provide a clearer convention for
linking product framework implementations.

### Phasewalk release preparation — non-compact Firmware Hub identity encoding — 2026-12-23

The initial Phasewalk release workflow and release preflight encoded all three
semantic-version components as two decimal digits. For example, `v1.0.0`
would have produced an unnecessarily long identity suffix instead of following
the compact encoding already used by the established products.

Phasewalk now uses the shared compact form:

```text
FM-1_<prefix><major><minor><patch as two digits>
```

With the current Phasewalk prefix `FM-1_8315`, the `v1.0.0` candidate is
`FM-1_83151000`. The native workflow, web installer generation, and release
preflight now calculate the same value and reject versions that cannot fit the
encoding. Foundation now centralizes this helper so new products cannot drift
between package, web, and release checks.

### Phasewalk bootstrap — native handoff evidence gap — 2026-12-23

The Phasewalk native workflow reached the handoff-candidate stage, but its
candidate artifact did not include the build evidence needed to triage the
failure. The workflow stopped at an identity assertion:

```text
AssertionError: ('FM-1_8315010000', 'FM-1_83151000')
```

The artifact therefore contained no dependable diagnostic record explaining
which package identity was emitted, which identity was expected, or which
builder revision and generated inputs produced the package. This slows triage
and forces the developer to copy evidence from the Actions log manually.

Foundation hardening now makes every native candidate publish a small, numbered
evidence bundle before strict assertions fail. It includes the
workflow run URL, source and pinned `fm1-base` revisions, release/version
inputs, generated identity values, manifest summary, package filename and
checksum, plus the failing assertion context. New products should inherit this
diagnostic output by default; Phasewalk deliberately does not add that feature
in this fix cycle.

## Foundation hardening completed — 2026-12-23

The reusable starter now closes the Phasewalk gaps described above:

- `tests/basic.txt` requests a deterministic starter WAV, so the native smoke
  test and its artifact assertion agree.
- Handoff assembly parenthesizes the manifest `Path` expression and sets
  fm1-base's `title` from the product display name before packaging.
- `tools/fm1_identity.py` is the single identity encoder/decoder used by native
  CI, web installer generation, and release preflight. Its compact encoding is
  tested by `tools/fm1_identity_test.py`.
- `tools/collect_native_evidence.py` creates a numbered, failure-safe bundle
  with revisions, run metadata, generated IDs, manifest data, package hashes,
  host WAV names, and a human-readable summary. Native workflows upload it with
  `if: always()`.
- The generated starter includes `APP_SPLASH`, a three-second target splash,
  boot-time EDIT-to-DEV entry, generated DEV/package IDs, a standard Credits
  screen, HOME exits, and native expectations for those paths.
- Product-owned generated UI headers are copied into the fm1-base overlay when
  present, so rasterized UI work does not require a product-local workflow fix.

The Foundation native workflow validates the generated starter contract before
building the Foundation package. This makes these fixes part of future product
bootstrapping rather than a checklist to remember manually.

## The Elk bootstrap target arithmetic — test helper used 64-bit division — 2026-12-23

The Elk reached the bootstrap contract validator and failed before target
compilation:

```text
target arithmetic: framework/string_voice_test.c:20: 64-bit division or remainder
requires an unavailable target runtime helper; use bounded 32-bit/fixed-point
arithmetic instead
```

The failure was in a product framework test helper, not in the runtime string
engine. The test was compiled as part of the target-arithmetic scan because the
starter workflow checks every product framework source. The Elk rewrote the
fixture using bounded arithmetic. Foundation keeps test helpers inside the
same target-safety contract as runtime sources, and the diagnostic points
directly to the offending expression.

## The Elk bootstrap unity build — helper-name collision — 2026-12-23

After the arithmetic correction, the native package build failed because two
product framework implementation files were included into the FM-1 unity
translation unit and defined the same file-local helper names:

```text
error: redefinition of 'semitone_increment'
error: redefinition of 'note_phase_increment'
```

The monophonic Bass/Perc and polyphonic string implementations had each used
generic static helper names. The Elk renamed the helpers with implementation
specific prefixes. Foundation guidance should recommend collision-safe helper
names for every product-owned `.c` file that is included through unity build,
and a starter check could compile two representative framework sources
together to catch this earlier.

## Reusable lessons from The Elk bootstrap

The Elk reduced its bootstrap failures by applying the earlier Phasewalk
lessons, but it still exposed two product-starter risks:

- generated workflows must distinguish optional metadata fields from required
  fields and use insert-or-replace behavior;
- product framework sources, framework tests, and unity inclusion all need to
  be validated before the expensive target package stage.

The current Foundation starter carries the workflow fixes and evidence bundles
from the Phasewalk cycle. The arithmetic and unity-name lessons remain
documented hardening candidates rather than reasons to alter The Elk again.

## Foundation page-family extension — legacy renderer regression — 2026-12-24

Foundation's fourth GLO page, MAIN Output, was reachable and functionally
correct but visibly used an older product-local layout. The first three GLO
pages used the shared renderer in `framework/render.h`; MAIN Output instead
used a private `cv_*` canvas implementation with a bordered panel and older
typography.

The cause was architectural rather than a router failure. Adding a page
required two separate changes: registering the descriptor and wiring its
rendering branch. MAIN Output received both, but the shared MIDI renderer had
no MAIN Output model, so the product-local renderer became the default choice.
The CI checks only required that `draw_main_output_page()` existed, which
protected the legacy path instead of requiring the shared visual contract.

The correction adds `FmMainOutputRenderModel` and
`fm_standard_render_main_output()` to the reusable renderer, routes
Foundation's MAIN Output adapter through that renderer, and exercises the
new path in `framework/render_test.c`. The native workflow now requires the
shared renderer call and rejects the retired MAIN Output drawing signature.

For future family pages, the rule is: add the page's shared model and
renderer/test path before adding the product descriptor. A product-local
canvas layout is allowed only when the page is explicitly a product-specific
visual exception. This keeps page registration, rendering, and visual
regression coverage coupled during product bootstrapping.

## Foundation LFO family extension — second legacy renderer regression — 2026-12-24

After MAIN Output was corrected, both Foundation LFO pages were found to have
the same visible defect: they remained on the older bordered layout even
though the rest of the current page families used shared renderer typography,
spacing, and exit/help conventions.

The root cause is related to the MAIN Output incident but is a separate
implementation path. LFO pages predated the shared renderer migration and
`draw_lfo_page()` continued to render its complete screen directly with
`cv_*` calls. The page descriptors, LFO controls, and navigation were correct;
only the rendering path had escaped the shared contract. Existing CI checked
that `draw_lfo_page()` existed, but did not require that it call a shared
renderer or reject the old border/title signature.

Foundation now provides `FmLfoRenderModel` and
`fm_standard_render_lfo()`. Both LFO pages pass their product-owned values
through that renderer, and the framework render test covers the new path.
Native CI requires the shared call and rejects the retired local LFO layout.
Future products must treat every page-family extension as a three-part change:
descriptor, shared renderer/model, and renderer test/CI guard. A local canvas
implementation must be explicitly justified as a product-specific visual
exception.

## Foundation Credits modal — underlying page LED leaked through — 2026-12-24

After Foundation added long-press `EDIT` access to Credits from every
standard `FM_PAGE_SHORT` page, the navigation itself worked correctly but the
originating page's entry button remained illuminated on the Credits screen.
After leaving Credits, the same stale-looking indicator could make the root
transition appear incorrect until another page navigation refreshed the LED
composition.

The cause was in Foundation's light composition, not in the page router:
`update_lights()` always applied `fm_page_controller_led_buttons()` before
adding the modal Credits indicators. The active page state is intentionally
preserved while Credits is open, so its entry LED was being rendered through
the modal.

Foundation now suppresses standard page-entry/exit LED composition while
Credits is active, then explicitly lights only `HOME` and `EDIT`. The native
smoke test verifies the modal mask, confirms the originating page resumes
after the first HOME press, and confirms all page-entry LEDs clear after the
second HOME press returns to root.

Bootstrap rule: every modal page must own its complete LED composition while
active. A modal may preserve the underlying page state for navigation, but it
must not inherit that page's entry affordance unless the contract explicitly
requires it.

## Foundation starter hardening pass — Credits, DEV, and metadata — 2026-12-24

The earlier Phasewalk and The Elk incidents identified five starter defects
that were safe to correct together:

- the generated Credits smoke test held `EDIT` for only `wait 100`, below the
  Foundation 90-frame gesture threshold;
- the starter drew a private Credits screen and did not expose an
  `FmLedFrame` HOME affordance;
- DEV mode had no page state or SEL navigation to exercise;
- the native workflow required optional fm1.toml fields such as `title` to
  already exist;
- the product generator accepted repository slugs and could produce invalid
  `site` metadata.

The starter now uses the shared Credits descriptor/renderer, owns a standard
LED frame, exposes two SEL-driven DEV diagnostic pages, holds the generated
Credits gesture for 1,600 ms, and tests the HOME LED. Metadata handling is
centralized in `tools/overlay_fm1_metadata.py`: existing fields are replaced,
missing fields are inserted, duplicate fields fail clearly, and repository
values must be full `https://` URLs. The Foundation workflow runs a focused
overlay test and checks that generated starters contain these contract pieces.

The first validation run after this refactor also exposed a stale Foundation
validator assertion that still searched generated workflows for the removed
inline Python assignment (`"title": f`). The validator now checks the new
metadata-tool CLI contract instead. Starter validation must test the current
implementation boundary, not an implementation detail that the hardening pass
has deliberately replaced.

These changes convert the observed incidents into starter behavior and
validation rather than relying on every new product author to rediscover the
same fixes.

## Foundation starter workflow syntax validation — 2026-12-24

The Phasewalk bootstrap previously reached GitHub Actions with malformed
generated YAML and failed before any job could run. Foundation starter
validation now parses both generated native and web workflows with the
runner's built-in Ruby/Psych YAML parser immediately after generation. A
future indentation or structural YAML error therefore fails the Foundation
starter contract with a local validation error instead of becoming an opaque
workflow-dispatch failure in a new product repository.

## Foundation starter unity-source coverage — 2026-12-24

Phasewalk later exposed a separate bootstrap failure: its new
`framework/binaural.c` implementation was copied into the product overlay but
was not included by the FM-1 unity translation unit. The target package then
failed at link time with an undefined `fm_binaural_phase_increment` symbol.

The generated native workflow now runs `tools/check_unity_sources.py` before
target arithmetic and package compilation. It enumerates product-owned runtime
`framework/*.c` files, excludes `*_test.c` fixtures, and requires each source
to appear explicitly as a `framework/<name>.c` include in the product
application. A missing implementation now reports its filename during the
bootstrap contract stage rather than surfacing later as a linker error.

## The Elk DEV screen — Foundation keybed diagnostic mismatch — 2026-12-26

The Elk's first DEV diagnostic displayed `LAST MIDI NOTE`, so pressing the
FM-1 keybed left the display at `-1`. The DEV event branch also consumed the
screen's button handling without forwarding `OCT-` and `OCT+`, leaving octave
diagnostics unusable.

This was a product bootstrap/conformance failure. The product had recreated a
custom DEV screen instead of following Foundation's established current-note
diagnostic: show the active note's numeric MIDI value and note name for either
the keybed or external MIDI, while retaining the normal octave controls. The
unrestricted DEV MIDI policy was correct, but the display and modal input
behavior were not.

The Elk correction, pushed in commit `8cefd0f`, now displays the current note
and name (for example, `53 F4`), keeps `OCT-`/`OCT+` active in DEV, accepts MIDI
0–127 in DEV, and adds host coverage for both a keybed note and an out-of-range
MIDI note.

Bootstrap rule: product DEV screens must reuse Foundation's current-note and
keybed diagnostic convention rather than inventing a source-specific
"last-MIDI" field. DEV modal screens must continue to forward diagnostic
controls such as octave buttons, and their host tests must cover keybed input,
octave movement, and unrestricted DEV MIDI separately from the product's
player-facing note range.

## The Elk DEV current-note diagnostic — bootstrap chain and cross-source state — 2026-12-26

The Elk exposed several related bootstrap failures while implementing the
DEV screen that should have been inherited from Foundation from the beginning:

- the first screen displayed `LAST MIDI NOTE`, so a physical keybed press
  remained visually at `-1`;
- the DEV branch did not forward `OCT-` and `OCT+` diagnostics;
- the first correction displayed the Foundation-style current note and name,
  but the out-of-range DEV MIDI assertion still failed;
- an attempted fix tied the problem to audio-callback servicing and added an
  unnecessary second MIDI drain, but the same host failure remained;
- the verified cause was cross-source event ordering: the physical keybed
  release for note 53 was still pending when MIDI note 23 arrived. The MIDI
  note was accepted, then the later keybed release unconditionally overwrote
  the displayed current note with `-1`.

The final correction keeps the shared Foundation MIDI decoder and note tracker,
clears the displayed note only when the released note is the displayed note,
and selects another still-held note when necessary. The fix was pushed in The
Elk commit `e1fd024`; the subsequent native build passed, including the
`note == 23` assertion.

This sequence consumed multiple native builds because the product recreated a
Foundation diagnostic instead of starting from a standard current-note state
model. The product's normal note range, DEV's unrestricted MIDI range, the
physical keybed, and external MIDI were treated as separate concerns when
they should have been one Foundation-owned diagnostic contract.

Bootstrap rule: every Foundation product starter must provide the standard DEV
current-note diagnostic from the outset. It must show the active MIDI note and
name for either keybed or external MIDI input, forward `OCT-`/`OCT+`, accept
MIDI 0..127 while DEV is active, and maintain current-note state across
multiple input sources. A release from one source must not erase another
source's still-held note. Native tests must cover keybed input, octave
movement, an out-of-player-range MIDI note, and cross-source release ordering.
Products must not invent a product-specific `LAST MIDI NOTE` field or separate
MIDI parsing/state model when Foundation already owns this contract.

### The Elk DEV hardware follow-up — redraw invalidation and repeated octave coverage — 2026-12-26

The first hardware candidate after the native current-note fix exposed two
more consequences of not starting from Foundation's complete DEV contract:

- the DEV screen showed `NOTE --` even while MIDI was being received;
- `OCT-` could be verified once after `OCT+`, but the product had not directly
  exercised repeated downward movement in the DEV-specific host sequence.

The MIDI state was correct, but `product_note` was missing from The Elk's
display redraw signature. The renderer therefore retained the cached idle
screen after the note changed. The correction adds every displayed diagnostic
state to invalidation and makes the current octave visible on DEV. The native
test now covers repeated movement through `0 -> -1 -> 0 -> 1 -> 0 -> -1 -> 0`.
The product correction was pushed in commit `47f88ca`.

Bootstrap rule: a Foundation DEV template must bind every displayed value to
the renderer's invalidation state, and its host test must exercise the modal's
controls repeatedly in both directions. Passing a state assertion without
proving that the corresponding screen redraws is insufficient; passing one
octave transition is insufficient evidence for a bidirectional range.

### The Elk DEV incorrectly inherited the product octave range — 2026-12-26

The next The Elk hardware candidate still stopped `OCT-` at octave `-1`.
That was a product-facing limit (`-1..+1`) accidentally reused inside DEV
mode. Foundation's DEV convention is a full diagnostic range of `-4..+4`,
with unrestricted MIDI diagnostics in the valid `0..127` range. The product
also retained its normal note clamp when converting physical keybed input,
which meant DEV was not actually a full keybed diagnostic.

The correction keeps The Elk's normal player range unchanged, but selects the
Foundation diagnostic octave range, accepts valid MIDI notes for physical
keybed diagnostics while DEV is active, and uses the same DEV range for octave
LED indication. The host test now walks from `0` down through `-4`, verifies
the physical keybed produces note `5`, and walks back upward. The Elk fix was
pushed in commit `d0e53ae`.

Bootstrap rule: DEV mode must not reuse product performance limits. Foundation
starters must define and test separate diagnostic and player policies from the
beginning: DEV octave movement must cover the complete Foundation range,
physical keybed mapping must remain valid across that range, and DEV tests
must verify the lower and upper boundaries rather than only one transition.

### DEV-screen bootstrap incident family — closed — 2026-12-26

This incident family is closed after twelve failed attempts across native
build and hardware validation. The final The Elk candidate passed with no
hardware defects: the Foundation current-note diagnostic is visible, keybed
and MIDI note reporting work, DEV `OCT-`/`OCT+` cover the complete diagnostic
range, and the product's normal performance limits remain separate.

The lasting process decision is explicit: new Foundation products must use
the Foundation DEV implementation and contract from the beginning. Product
authors may add product-specific diagnostics, but they must not recreate the
standard DEV screen, note state, octave policy, redraw signature, or input
handling independently. Any extension must preserve the Foundation behavior
and add focused native coverage before hardware validation.

Status: resolved and closed for historical reference.

## The Elk player-range and keyboard-split feedback gap — 2026-12-26

The Elk then spent an unacceptable number of build and hardware cycles on a
normal player contract that should have been mechanical to implement and
verify:

- product keybed range: F0–G6;
- Bass/Perc: F0–C3, MIDI 5–36;
- strings: C2–G6, MIDI 24–79;
- intentional layered overlap from C2 through C3;
- normal OCT−/OCT+ range: -4 through 0, booting at -2;
- DEV remains separate: no product voice-range gate, MIDI 0–127 input, and
  diagnostic octave range -4 through +4.

The numerical values above use The Elk/FM-1 note-label convention implemented
by `starter_note_name()`: MIDI note `n` is displayed with octave `n / 12`, so
MIDI 5 is F0, MIDI 36 is C3, MIDI 24 is C2, and MIDI 79 is G6. The earlier
implementation incorrectly applied the C-1=0/C4=60 convention and therefore
treated MIDI 17 as F0 and MIDI 91 as G6. That was the primary root cause of
the repeated split and octave corrections.

The incident was specific to The Elk because it introduced a product-owned
physical-key transposition, a Bass/Perc split, layered voice gates, and a
custom note-name display. BoarO, NRDLR, Phasewalk, and Foundation did not have
this same combination of product-local keyboard math and voice-range policy.
The Foundation input path supplied generic MIDI handling and DEV diagnostics,
but it did not provide a shared product-range descriptor or force products to
derive octave labels from the actual note-name helper. The Elk consequently
used hand-maintained constants and tests, and the implementation diverged
from Foundation's convention.

Additional rework came from mixing the concerns during correction: DEV and
production range gates were changed together, GLO initially did not process
OCT−/OCT+, and host tests encoded stale endpoint and key-alias assumptions.
The missing live note/octave feedback on the player-facing hardware path made
it harder to tell a real routing error from a bad expectation.

The final Elk remediation is commit `862b2e1`. It uses the exact shared note
mapping, keeps DEV unrestricted, enables OCT controls on GLO, and tests the
F0/G6, Bass/Perc, string, overlap, and DEV boundaries. Hardware validation
passed on the resulting build, so this incident is closed for historical
reference.

### Prevention rules

Foundation-derived products must not hand-roll a keyboard range from a
familiar MIDI convention. Before implementation, the product contract must
contain one table defining:

1. the note-label convention and note-name function;
2. the physical key at octave zero and its MIDI value;
3. the lowest and highest player notes;
4. Bass/Perc and string bounds;
5. overlap and priority behavior;
6. production and DEV octave limits; and
7. whether OCT controls remain active on every standard page that displays
   octave state.

The native contract test must then prove, using the real key-to-note function:

- physical lowest key at the lowest product octave;
- physical highest key at the highest product octave;
- one MIDI note below and above the product range are rejected;
- Bass/Perc low and high endpoints;
- string low and high endpoints;
- layered overlap endpoints;
- DEV MIDI 0 and 127 acceptance; and
- DEV's absence of product-range voice gating.

The hardware test must expose current note name, MIDI number, and octave
before any range tuning begins. A failed endpoint test stops implementation
changes until the contract table, host expectation, and displayed diagnostic
agree. This prevents another split/octave correction cycle from being
debugged by guesswork.

## Foundation keyboard-range hardening — 2026-12-26

The range incident was converted into reusable Foundation behavior rather
than remaining product-only advice. `framework/keyboard.h` now provides one
`FmKeyboardContract` containing the note-label convention, physical key-zero
mapping, player range, Bass/Perc range, string range, production and DEV
octave bounds, and boot octave. It also provides the shared key-to-note,
range, voice-role, octave-bound, and note-name helpers.

The Foundation probe now uses that contract, and its unit test exercises the
exact F0–G6/Bass/Perc/String boundary table that exposed The Elk's mistake.
The generated product starter now inherits the same contract, displays the
current note name, MIDI number, and octave in DEV, accepts DEV MIDI 0 and 127,
and has native endpoint expectations for physical keys and octave travel.

The Foundation inheritance policy now also requires a product to stop and ask
the prompter before implementing behavior that is not clearly rooted in
Foundation. This includes ambiguous keyboard conventions, splits, ranges,
diagnostics, and hardware mappings. The product contract and tests must record
the answer before hardware validation.

Status: implemented in the current Foundation hardening pass; native CI is
the remaining verification gate.

## Keyboard framework overlay omission — 2026-12-26

The first CI run after this hardening pass failed while building the complete
native package because `foundation/app.c` included `framework/keyboard.h`, but
the workflow's explicit native overlay list did not copy that header into
`fm1-base/foundation/framework/`. The starter-generation and inheritance
manifests had been updated, but the Foundation package overlay had not.

The correction adds `keyboard.h` to the native overlay and package preflight
checks, and replaces stale preflight assertions for the removed local octave
constants with assertions for `foundation_keyboard` and its shared octave
helpers. The incident exposes a remaining maintenance hazard: Foundation
framework files are represented in several workflow and validation manifests.

Prevention: every new Foundation framework file must update the generator,
inheritance checker, native overlay, package preflight, and compatibility
checks together; the native workflow now checks every framework header included
by `foundation/app.c` immediately after overlay and before the target compiler
is invoked.

Status: corrected and pushed for CI verification.

## Foundation family/page adoption omission in The Elk — 2026-12-26

The Elk was bootstrapped from Foundation, but its standard screens were not
started on Foundation's standard family/page abstractions. The initial
starter-era application used product-local `cv_*` drawing. A later retrofit
added the generic `fm_render_*` callbacks and the standard Credits renderer,
but did not adopt the Foundation page controller or the standard MAIN, FX,
MIDI, LFO, and related family renderers. The Elk then grew a large local
`starter_draw()` branch for those screens.

This was not an intentional product exception and it did not honor the
repeated project requirement that Foundation's standard family/page
abstractions be used by derived products. Foundation exists to provide those
reusable behaviors; inheriting only its low-level drawing callbacks is not
equivalent to inheriting the standard page families. Product-owned content
such as Stagline may remain product-specific, but it must be routed through
the shared page/rendering contracts where applicable.

Prevention: the starter and bootstrap validation must make standard family/page
adoption the default. A product may omit or replace a standard family only
with an explicit prompter-approved exception recorded in its conformance
document. Native validation should check the selected standard renderers and
page controller for every adopted standard family, and should flag direct
product-local rendering of a standard family as a bootstrap review item.

Status: open; The Elk retrofit is pending. No The Elk code was changed while
recording this incident.

## DEV renderer remains template-local — 2026-12-26 — resolved 2026-12-27

Foundation provides a standard DEV behavior contract through the generated
product starter: boot-time DEV entry, diagnostic page state, current-note and
octave feedback, unrestricted DEV MIDI, and SEL navigation. However, the
starter still draws those DEV pages directly with `cv_text()` in
`templates/native-product/app.c`. `framework/render.h` has reusable renderers
for Credits, MIDI, MAIN, LFO, FX, and stub pages, but no reusable DEV render
model or `fm_standard_render_dev()` family renderer.

This gap made it possible for The Elk to replace the starter DEV page with a
product-local implementation and drift from the Foundation diagnostic
contract. The behavior was standardized, but the presentation and page
abstraction were not.

Resolution: Foundation now provides `framework/dev.h` for shared DEV state and
`fm_standard_render_dev()` for the standard two-page identity/current-input
layout. The shared state owns page navigation, full diagnostic octave bounds,
current note/source/gate state, and deterministic cross-source release. The
renderer owns the standard identity, current note/MIDI, source, gate, held,
octave, HOME-exit, and SEL-help presentation.

`framework/dev_test.c` covers page wrapping, octave bounds, and overlapping
keybed/MIDI release behavior. `framework/render_test.c` covers the shared DEV
layout. The generated native-product starter now inherits the implementation,
and starter validation checks the header, model, renderer, and test fixtures.

Status: resolved in the Foundation working tree; existing products remain
unchanged until they are migrated one at a time. Product-specific diagnostics
may extend the shared model, but they must not recreate or narrow the standard
DEV contract without a documented, prompter-approved exception.

## Foundation/The Elk routing plan was misrepresented — 2026-12-26

During discussion of a possible second Foundation Library FX slot in The Elk,
the documented The Elk routing choice was incorrectly described as an
authoritative Foundation rule. The phrase “earlier correction plan” referred
to The Elk's product contract, not to a Foundation contract or universal
Foundation architecture. A new alternative routing was then suggested without
prompter approval.

At the time of this incident, the documented and implemented The Elk route
was:

```text
String voices + Bass/Perc
        ↓
Rad Bone — Foundation Library FX slot 1
        ↓
Stagline — The Elk product feature family
        ↓
MAIN
```

The prompter subsequently approved the corrected route, which is now
implemented and documented in The Elk:

```text
String voices + Bass/Perc
        ↓
Stagline — The Elk product feature family
        ↓
Rad Bone — Foundation Library FX slot 1
        ↓
MAIN
```

Foundation does not by itself determine whether a product-owned feature runs
before or after a Library FX slot. That is a product-level routing decision
and must not be inferred from ownership labels. No product code was changed
while correcting this incident.

Prevention: distinguish Foundation rules from product contracts, cite the
current product contract and implementation when discussing routing, and ask
the prompter before proposing or applying an ambiguous architecture change.

Status: communication corrected; no code change required.

## Previously tested The Elk routing was treated as undecided — 2026-12-26

After the prompter specified the corrected route

```text
String voices + Bass/Perc
        ↓
Stagline — The Elk product feature family
        ↓
Rad Bone — Foundation Library FX slot 1
        ↓
MAIN
```

the route was incorrectly described as an open sonic A/B choice. The
prompter had already tested this desired ordering externally. The remaining
work is implementation and confirmation that The Elk matches the tested
chain; it is not a new decision about which ordering sounds better.

Prevention: distinguish a requested, already-tested target from an unresolved
design question. Do not introduce redundant comparison work or present an
accepted route as undecided.

Status: communication corrected; no product code changed.

## BoarO DEV migration changed product-specific input semantics — 2026-12-27

### Symptom

BoarO was considered for migration to the Foundation standard DEV contract.
Before the migration, its verified DEV behavior was product-specific:

- `SEL` cycled BoarO's diagnostic pages;
- a short `HOME` press only latched the HOME LED and did not leave DEV;
- a short `FX` press latched the FX and HOME LEDs without opening normal FX;
- BoarO's diagnostic octave controls also selected its product diagnostic
  modes.

The migration instead applied the Foundation modal behavior directly. That
made short `HOME` exit DEV and made `SEL` advance Foundation DEV pages,
changing the existing BoarO contract. Repeated attempts to repair the host
smoke test produced five consecutive failed builds because the test was being
rearranged around the changed behavior and persisted BoarO settings.

### Root cause

The migration was treated as a renderer and shared-state adoption, but the
Foundation DEV contract also defines button ownership, page transitions,
octave semantics, and exit behavior. BoarO was not a drop-in match. Its
product-specific DEV behavior had been explicitly reported before migration,
but it was not converted into acceptance constraints.

The smoke test was then patched incrementally without a complete local
reproduction of the full state/persistence sequence. Reboots reloaded saved
BoarO mode and parameter values, making later expectations nondeterministic.

### Recovery

All BoarO DEV migration commits were rolled back to the last known-good tree,
`afe80bc`, in rollback commit `6471f5c`. The rollback was pushed to BoarO's
`main` branch. No BoarO product behavior is currently changed by this
incident.

### Prevention contract

Before migrating an existing product to a Foundation family or page
abstraction:

1. Record the product's actual button, LED, page, and persistence behavior as
   explicit acceptance tests.
2. Compare that behavior against the Foundation contract, including modal
   button ownership and exit semantics—not only renderer APIs.
3. If the behaviors differ, stop and ask the prompter before changing code.
4. Use a product adapter or document a prompter-approved exception; do not
   silently replace product-specific controls with Foundation defaults.
5. Prove unchanged product behavior in a focused host test before adding the
   shared renderer.
6. Do not use repeated CI failures as the debugging loop for a migration;
   reproduce the complete state and persistence sequence locally first.

Status: BoarO migration abandoned and rolled back. A future attempt requires
an explicit compatibility design and approval before implementation.

## Foundation family stubs were implemented as inert pages — 2026-12-27

### Symptom

Foundation includes standard family descriptors for EDIT, ENV, SAVE, REC, and
SEQ, but those families currently render through `fm_standard_render_stub()`.
The pages display a title and generic placeholder text, but they do not
provide the complete family-specific renderer, model, controls, or behavioral
contract that a new product can bootstrap and use immediately.

The prompter's intent was that these families be display stubs only: the
visual content could remain minimal while routing, page state, controls, and
host-testable behavior were already functional. That intent was not preserved.

### Root cause

The word “stub” was interpreted as “inert page” instead of “display-only
scaffold over a functional family contract.” Foundation therefore saved only
the visible placeholder and omitted the reusable behavior that was supposed
to prevent each product from rebuilding the family later.

This was exposed while preparing Fingerbot. The Elk needs a real SEQ family,
but Foundation has no reusable `fm_standard_render_seq()` implementation to
adopt. The missing Foundation work now creates product-level rework and
defeats the purpose of the starter abstractions.

### Impact

- EDIT, ENV, SAVE, REC, and SEQ initially lacked production-ready shared
  family renderers; the renderer contract is now being corrected here.
- The Elk cannot safely bootstrap Fingerbot until it adopts and populates the
  corrected Foundation SEQ model.
- The intended time savings from the standard family abstractions were lost,
  creating avoidable investigation and migration work.

### Prevention contract

For every Foundation standard family, “stub” must mean display-only content,
not inert behavior. A family stub must still include:

1. complete page descriptors and family routing;
2. entry, exit, LED, and performance-button semantics;
3. a reusable model and `fm_standard_render_*()` renderer;
4. functional control bindings with bounded state; and
5. host tests covering entry, page cycling, control changes, and HOME exit.

Before a product adopts a standard family, Foundation must demonstrate that
the family is behaviorally usable, even if its initial displayed content is
minimal. A product may replace a family only after the prompter approves an
explicit product-specific exception.

Status: Foundation renderer correction implemented and awaiting the automatic
native build. Product migrations remain intentionally deferred until The Elk
adopts and validates the corrected SEQ model.

## Foundation starter composed only a subset of the inherited shell — 2026-12-27

### Symptom

The generated starter copied the Foundation framework and renderer code, but
its application used only the shared Credits and DEV renderers. The normal
starter screen was a product-local safe-silence canvas, the GLO LED was lit
without a working GLO page, and the generated application did not route the
standard MIDI, MAIN Output, FX, calibration, LFO, EDIT, ENV, SAVE, REC, or
SEQ families.

### Root cause

Foundation was treated as a library of optional parts rather than as the
default product bootstrap. The presence of a renderer in `framework/` was
mistaken for adoption by the generated application. This directly violated
the Foundation contract: a new product receives the complete Foundation
shell unless the prompter explicitly approves an omission during product
design.

### Impact

Bootstrapping a new product would have required rebuilding the standard page
controller, family routing, renderer dispatch, LED policy, ARP/MIDI/MAIN/LFO
state, FX calibration behavior, and host coverage before product work could
begin. That is visual and behavioral product debt, not merely unused code.

### Correction and prevention

The generated starter now composes every standard Foundation family by
default. It contains the complete page descriptor table, shared controller,
entry/exit/performance semantics, standard renderer dispatch, bounded generic
controls, functional ARP/MIDI/MAIN/LFO/FX/calibration state, Credits/DEV,
LEDs, and host coverage for all families. Its audio path remains deliberate
safe silence until product DSP is added.

The bootstrap rule is now explicit: framework code and starter application
composition are both part of Foundation inheritance. A product may omit or
replace a standard feature only after the prompter approves it and the
product conformance record and tests state the exception. Foundation CI must
validate the generated starter's standard renderer call sites, page IDs, and
host navigation before the starter is accepted.

Status: starter correction implemented locally; automatic native validation
is pending.

## The Elk short-press family navigation omission — 2026-12-27

### Symptom

The Elk could enter the short-press FX, SEQ, and GLO families from HOME, but
the active family did not provide direct access to the other two families:

- FX could not jump directly to SEQ or GLO;
- SEQ could not jump directly to GLO or FX; and
- GLO could not jump directly to FX or SEQ.

The product therefore required HOME before entering another short-press family.
This was discovered after the Foundation-rendered SEQ page and its Fingerbot
mode had already been built and hardware-tested.

### Root cause

Foundation family renderers and entry routes were adopted, but the modal page
controller's cross-family routing contract was not carried into The Elk. The
bootstrap supplied each family independently without making the short-press
family set a connected navigation group. This created avoidable product-level
rework even though the individual pages already existed.

### Correction

The Elk now handles the other short-press family buttons in each active FX,
SEQ, and GLO branch. Leaving FX also exits any active FX calibration page;
leaving SEQ clears Fingerbot chord state; and each destination opens at its
first page with its correct LED/display state. Host coverage exercises every
pairwise family transition.

### Prevention contract

Foundation's standard family/page contract must define and test the complete
short-press navigation graph, not only each family's HOME entry:

1. FX, SEQ, and GLO must each route directly to the other two short-press
   families.
2. A family transition must leave the source family's transient state cleanly
   and initialize the destination at page one.
3. The generated starter must include these routes and host assertions by
   default.
4. A product may suppress a route only with explicit prompter approval and a
   documented product contract exception.

Status: The Elk correction is implemented and awaiting automatic native and
hardware confirmation. Foundation starter/controller coverage remains a
follow-up hardening item for the next bootstrap revision.
