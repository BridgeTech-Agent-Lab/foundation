# FM-1 gain-staging reference

This document describes the FM-1 audio path used by the pinned `fm1-base`
platform and gives conservative operating targets for BoarO and other
products. It is a routing and measurement reference, not a substitute for
calibrating the FM-1's analog output voltage or speaker SPL.

The source model was checked against the pinned `fm1-base` revision
`4860f8cd8ae671a8f69cccf279fbc1c2dc475680`, especially:

- `device/main_fm1.c` — render-block ordering;
- `device/uac_mix.h` — USB capture, USB playback, and local MASTER ordering;
- `device/plat_fm1.c` — MASTER, USB-full, and USB-playback controls;
- `device/plat_hp.c` — the debounced headphone-jack detector;
- `include/fm1b_config.h` — the default `APP_GAIN(m)` law.

See the companion [block diagram](fm1-gain-staging.svg).

For the contents of the product-DSP box, see the
[BoarO/product-DSP diagram](fm1-product-dsp.svg). It expands the current
BoarO path from note and control events through its two oscillators, VCAs,
shared filter, effect adapters, and final output scaling.

## The important distinction

The FM-1 has several independent level boundaries:

1. Product DSP creates the signal: oscillators, voices, modulation, mixing,
   and effects.
2. A product may apply Foundation `MAIN` after its effects. `MAIN` is a
   conservative product trim from `-24 dB` through `0 dB`; its default is
   `-24 dB`.
3. The platform renders the stereo application buffer using `MASTER`. The
   default `APP_GAIN(m)` is approximately `m²`, where `m` is the MASTER
   position from `0` to `4096`. This is why the first half of the physical
   MASTER travel is deliberately gentle.
4. The resulting stereo buffer is tapped for USB capture and is also sent to
   the local output path. Computer playback may be mixed into the local path
   after the capture tap.
5. The local digital output reaches the FM-1's physical speaker/headphone
   hardware. The headphone jack switch is detected in software, while the
   speaker's electrical muting on plug insertion is a hardware behavior.

`MAIN` and `MASTER` are therefore not interchangeable. In normal USB mode,
the product render already includes MASTER before the USB capture tap. In
USB-full mode, the product is rendered at full level for capture and MASTER
is applied only afterward for the speaker/headphones.

## Block-level signal path

```text
product voice / oscillator
        |
        v
modulation -> mix -> effects
        |
        v
optional product MAIN trim (-24 .. 0 dB, default -24 dB)
        |
        v
application stereo render buffer
        |
        +--> USB capture tap: FM-1 -> computer
        |       app signal only; computer playback is not recorded
        |
        +--> local-output mix
                + computer playback, when enabled
                + MASTER attenuation
        |
        v
I2S / physical output stage
        +--> built-in speaker
        +--> headphone jack / external pedal / mixer connection
```

The exact placement of MASTER depends on the platform mode:

| Mode | Application render | USB capture | Computer playback | Local speaker/headphones |
| --- | --- | --- | --- | --- |
| Normal | rendered at `APP_GAIN(MASTER)` | includes the product render at that level | added after the capture tap, at USB-play gain multiplied by MASTER | application render and playback mix are already at their local levels |
| USB-full | rendered at unity for capture | excludes local MASTER | added at USB-play gain after the tap | MASTER is applied after the mix |

The USB-full behavior is useful when a product or test needs a stable digital
recording independent of the physical MASTER knob. It does not make the
speaker or headphones louder by itself; it moves the local MASTER stage later
in the path.

## What the four destinations receive

### 1. USB capture: FM-1 to computer

This is called `usb_audio_in` by `fm1-base`, even though it is an output from
the FM-1's point of view. The capture tap receives the application render
before computer playback is mixed in.

In normal mode, the capture includes the product's MAIN trim and the platform
MASTER gain. In USB-full mode, it includes the product's MAIN trim but not
MASTER. The default platform USB format is 16-bit; 24-bit USB is an opt-in
build feature.

For recording and analysis, use these as practical starting targets rather
than hard FM-1 specifications:

- nominal program level: about `-18 dBFS` RMS/average;
- typical peaks: about `-12` to `-6 dBFS`;
- absolute safety ceiling: never intentionally approach `0 dBFS`; leave at
  least about `1 dB` of digital margin until the complete chain is verified.

These numbers are especially useful for Audacity and DAW recordings. A single
oscillator, a dense chord, and a resonant effect will have different RMS
values, so peak and clip observations matter more than one fixed RMS number.

### 2a. Headphones

There is no universal safe digital level for headphones: acoustic loudness
depends on headphone sensitivity, impedance, fit, and the listener. The FM-1
source tree does not provide a calibrated headphone voltage or SPL
specification.

Recommended operating procedure:

1. Boot with product `MAIN` at `-24 dB` where the product provides it.
2. Put the FM-1 MASTER near minimum before connecting headphones.
3. Start playback, then raise MASTER slowly to a comfortable level.
4. Treat audible crackle, harshness, or unexpected loudness as a stop
   condition—not as a reason to turn the listener's volume down later.

The target is comfortable, clean listening, not a particular dBFS value. Do
not use `MAIN = 0 dB` and a fully open MASTER as a default listening test.

### 2b. Headphone output into a guitar pedal or mixer

This is an external-input gain-staging problem, not simply a headphone
listening problem. A guitar pedal's instrument input and a mixer's line input
do not have the same expected voltage or headroom.

For a guitar pedal:

- start with `MAIN = -24 dB`, MASTER low, and the pedal input control low;
- increase the FM-1 or pedal level deliberately while listening for the
  pedal's input clipping;
- do not assume that a headphone output is a guitar-instrument-level output;
  use the pedal's own input response as the authority.

For a mixer or audio interface:

- prefer a suitable line input or DI path rather than a microphone input;
- start the receiving trim at minimum and the FM-1 at `MAIN = -24 dB` with
  low MASTER;
- use the receiver/DAW meter as the authority and work toward roughly
  `-18 dBFS` average with peaks around `-12` to `-6 dBFS`.

There is no defensible universal dBu target here until the FM-1 hardware is
measured with a known load. The safe target is a clean input meter with useful
headroom.

### 3. Built-in speaker

The speaker shares the local physical output path and is not independently
attenuated by `MAIN`. The local path is affected by product MAIN, platform
MASTER, and any computer playback mixed into it. Plugging in headphones causes
the speaker to be muted by the FM-1 hardware; the software also reports the
jack state.

There is no calibrated FM-1 speaker amplifier gain or SPL target in the
available platform contract. Until that is measured, the safe operating target
is:

- product MAIN at `-24 dB` on boot;
- MASTER low at startup;
- increase only until the speaker is comfortably audible and remains clean;
- never use speaker loudness as evidence that the USB recording level is safe.

## Where clipping can happen

`MAIN` is attenuation, not a limiter. It cannot undo distortion that already
occurred inside an oscillator, filter, effect, mix bus, or intermediate fixed-
point buffer. A product can therefore have both of these conditions:

- the final USB recording is below full scale because MAIN attenuated it; and
- an effect or intermediate stage clipped before MAIN was applied.

For BoarO's filter-release transient, the correct investigation order is:

1. inspect the effect and mix stages for internal headroom and clipping;
2. record the final USB capture at controlled MAIN/MASTER settings;
3. compare the capture with the local headphone and speaker paths;
4. only then adjust product trim or effect gain.

Changing MAIN alone is useful for protecting the final output, but it is not a
replacement for correct internal gain staging.

## Recommended BoarO test matrix

For a repeatable first pass, hold the note, oscillator, filter settings, and
external monitoring chain constant. Capture each row separately:

| Product MAIN | FM-1 MASTER | Purpose |
| ---: | ---: | --- |
| `-24 dB` | low, then moderate | safe-start and transient check |
| `-12 dB` | moderate | working-headroom check |
| `0 dB` | moderate, then full only with caution | maximum-path and clipping check |

Record peak, RMS, P-P, and clip status for USB capture. Repeat the suspicious
filter-release note through headphones at low level, then through the speaker.
If the artifact is present in the USB capture, it is upstream of the physical
output split. If it appears only on the speaker/headphone path, inspect the
platform/local mix and analog load instead.

## Limits of this reference

This document establishes the digital ordering and safe operating procedure.
It does not claim:

- a calibrated FM-1 output voltage in volts or dBu;
- a calibrated headphone SPL;
- an independent software mute or gain control for the speaker;
- that `MAIN` is a limiter;
- that a USB recording and the built-in speaker have the same analog level.

Those claims require an instrumented hardware measurement campaign with known
loads and a defined test firmware.
