# FM-1 Native Instrument Foundation

Foundation is a reusable starting point for building native firmware for the
M-VAVE FM-1.

It provides the common infrastructure that every instrument needs—controls,
encoders, buttons, LEDs, display pages, MIDI, input handling, persistence,
assets, testing, and release packaging—so a new synth can spend its time on
its sound and musical character.

Foundation is built on the open-source
[fm1-base project](https://github.com/charlesvestal/fm1-base), created and
maintained by Charles Vestal. FM-1 Foundation adds reusable
instrument-development services on top of that platform.

![Foundation splash screen](foundation-splash.png)

## Current release status

Foundation v1.0.9 is the latest published release. Its native package,
browser-install payload, checksum, and hardware installation were verified;
the current `main` branch contains the same firmware feature set plus
post-release documentation and web-deployment hardening. No new release tag
is implied by changes on `main`.

The standard Credits page is available from the root and every standard
short-press page by holding `EDIT`, and exits with `HOME`. Product manuals
should advertise that Credits affordance. Hidden product features remain
subject to the [Easter-egg documentation policy](docs/easter-egg-documentation-policy.md).

## Why use Foundation?

Starting an FM-1 firmware project from scratch means solving the same
platform problems repeatedly:

- How should the seven encoders accelerate?
- How do pages open and close consistently?
- Which button exits a page?
- How should MIDI, keybed input, panic, and note release interact?
- How do assets, package identity, checksums, and browser installation work?
- How can a product be tested before flashing hardware?

Foundation provides tested answers to those questions. Your product still owns
its oscillator, voice, filter, effects, presets, and musical interface, but
the surrounding infrastructure starts from a known, reusable baseline.

Foundation services are optional at the product level. A synth can use the
MIDI page without using the arpeggiator, or use the FX shell without adopting
Foundation's LFO service.

## What is included?

The shared framework/ directory contains reusable services for:

- seven-encoder controls and acceleration;
- touch/keybed input, MIDI input, note ownership, panic, and gate tracking;
- display state, page families, page indicators, Credits, MIDI, FX, and stub
  page renderers;
- a standard three-second splash, developer entry path, generated build
  identity, and Credits-page contract;
- a conservative MAIN output trim with a safe −24 dB default;
- the reusable `framework/output.h` MAIN-output contract for products that opt
  into shared output attenuation;
- button and key LED composition;
- MIDI source selection, clock handling, CC monitoring, and optional CC
  routing;
- arpeggiation and fixed-point LFO modulation;
- an audio-neutral FX management shell;
- deferred persistence and schema migration helpers;
- target-safety, resource-budget, and callback-timing checks.

The repository also includes:

- a small Foundation probe application;
- a copyable native-product starter;
- deterministic raster-asset generation;
- native host smoke tests and FM-1 package builds;
- release preflight, checksums, browser installer packaging, and deployable
  website candidates.

Foundation is not a finished synthesizer or a complete sound engine. It gives
your product a stable platform on which to build one.

## Create a new FM-1 firmware project

Use the starter generator from this repository:

~~~sh
python3 tools/create_native_product.py \
  --slug my-synth \
  --display-name "My Synth" \
  --id-prefix FM-1_7268 \
  --repository https://github.com/you/my-synth \
  --output ../my-synth
~~~

The generated project includes:

- a minimal native application and host test;
- the shared Foundation framework and tests;
- a recorded Foundation commit in foundation.snapshot;
- a conformance document explaining what the product uses and omits;
- native and browser-release workflows;
- license and third-party notice files;
- asset-generation and release/deployment tools;
- target arithmetic and resource-budget checks.

Every new product must record the exact Foundation commit it inherits and
keep that snapshot with its source. Read the
[Foundation inheritance policy](docs/policies/foundation-inheritance.md)
before adding product-specific code.

## Typical development cycle

1. Generate the product starter.
2. Make the first native host build pass.
3. Add the product's sound engine and controls.
4. Extend the host tests as features are added.
5. Run the native workflow and inspect the candidate package and checksum.
6. Flash hardware only after the candidate has been reviewed.
7. Use the release workflow to create and validate browser-install assets.

The native build uses the open-source
[fm1-base](https://github.com/charlesvestal/fm1-base) packaging path and
produces a complete .fwsc application package. It does not replace the
FM-1 bootloader or factory region.

## Existing Foundation-based products

These projects demonstrate different ways to use the same base:

- [BoarO](https://github.com/BridgeTech-Agent-Lab/boaro), a playable
  low-register bass synthesizer with MIDI, arpeggiation, and effects;
- [NRDLR](https://github.com/BridgeTech-Agent-Lab/nrdlr), a mathematical
  drone instrument with LFOs, MIDI CC, and stereo routing;
- [Laboratory](https://github.com/BridgeTech-Agent-Lab/foundation-laboratory),
  a function generator and two-channel measurement instrument.
- [Phasewalk](https://github.com/BridgeTech-Agent-Lab/phasewalk), a
  headphone-first binaural tone experiment with preset listening scenes.
- [The Elk](https://github.com/BridgeTech-Agent-Lab/the-elk), a development
  string machine with a 49-voice three-bank string engine, C2 Bass/Perc layer,
  and Elkorus-inspired stereo Ensemble.

Their snapshots are intentionally pinned. A product adopts a newer Foundation
revision only through a deliberate, tested migration.

## Safety and compatibility

Before flashing any development candidate:

- verify the package SHA-256;
- keep stable power connected;
- close other MIDI applications;
- retain a known-good recovery path;
- treat the 0x856014 and 0xB36014 flash variants as separate validation
  targets.

Hardware validation for one flash variant does not automatically validate the
other.

## Further reading

- [Extending Foundation](docs/extending-foundation.md)
- [Foundation inheritance policy](docs/policies/foundation-inheritance.md)
- [Maturity audit](docs/foundation-maturity-audit.md)
- [FM-1 Foundation scope and validation](docs/fm1-native-foundation.md)
- [Foundation compatibility contract](docs/foundation-compatibility.md)
- [LFO contract](docs/foundation-lfo-contract.md)
- [MIDI CC policy](docs/midi-cc-policy.md)
- [USB audio contract](docs/foundation-usb-audio-contract.md)
- [FM-1 gain-staging reference](docs/fm1-gain-staging.md)
- [Output level contract](docs/foundation-output-contract.md)
- [Screen mirror workflow](docs/foundation-screen-mirror.md)
- [fm1-base upstream tracking](docs/fm1-base-upstream-tracking.md)
- [Foundation TODO](docs/foundation-todo.md)
- [Foundation starter incidents](docs/foundation-starter-incidents.md)
- [Foundation release incidents](docs/foundation-release-incidents.md)
- [Easter-egg documentation policy](docs/easter-egg-documentation-policy.md)
- [Native product starter](templates/native-product/)
- [FM-1 product release contract](docs/firmware-hub-product-release-contract.md)
- [Third-party notices](THIRD_PARTY_NOTICES.md)

## Licensing

Foundation application files are licensed under MPL-2.0. The project also
packages the upstream fm1-base platform and preserves its applicable
component notices. See [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md) and
the upstream
[LICENSING.md](https://github.com/charlesvestal/fm1-base/blob/main/LICENSING.md)
before redistributing source or firmware.
