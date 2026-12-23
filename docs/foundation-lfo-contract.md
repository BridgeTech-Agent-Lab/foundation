# Foundation LFO Contract

The Foundation LFO service provides reusable modulation sources. It produces
normalized fixed-point signals and does not know which product parameter,
voice, filter, or effect will consume them.

## Capacity and state

- The service supports up to 16 statically allocated LFO slots.
- A product declares how many slots it activates.
- Disabled slots do not advance or consume per-sample processing work.
- No dynamic memory is used.

Each slot owns a 32-bit wrapping phase accumulator, a phase offset, a
precomputed phase increment, rate, waveform, depth, offset, polarity,
inversion, optional master-lock state, enable state, and note retrigger
policy.

## Waveforms and output

Foundation v1 provides sine, triangle, rising saw, falling saw, and square
waveforms. The normalized output is bipolar Q1.15 (`-32768…32767`) unless a
product selects unipolar output (`0…32767`). Depth and offset are applied by
the service after waveform generation.

Sine uses a fixed-point quarter-wave table. The other waveforms use bounded
phase arithmetic. No floating-point operations are used in the sample path.

## Rate and timing

The free-running rate range is approximately `0.01…20 Hz`. Configuration
converts Q16.16 Hertz to a Q0.32 phase increment outside the audio callback.
The per-sample function only evaluates the waveform, applies depth/offset, and
advances the phase.

Products may sample an LFO at control rate for slow UI-only destinations, but
audio-sensitive destinations should use the audio-rate sample function.

The Foundation probe demonstrates two product-owned slots: LFO 1 modulates
oscillator pitch and LFO 2 modulates oscillator amplitude. Their two pages use
K1 for rate, K2 for depth, K3 for waveform, and K4 for note-triggered delay
from 0 to 2000 ms. This is an example integration, not a mandatory Foundation
UI contract. Both slots boot disabled so a product or player must explicitly
enable modulation.

The Foundation probe also uses SELECT as the LFO enable control on these two
pages: clockwise enables the selected LFO and counterclockwise disables it.
Products may choose a different control or expose the same state through MIDI
CC, but enable state must remain separate from rate and depth.

## Phase, inversion, reset, and lock

The optional control layer exposes phase as a normalized `0…127` value mapped
to a Q0.32 phase offset. The offset changes the waveform's starting position
without changing its rate. Inversion flips the bipolar waveform before
unipolar conversion, so it remains meaningful for both output modes.

The three behavior flags are carried as a compact mode mask:

| Bit | Meaning |
|---:|---|
| `1` | invert waveform |
| `2` | reset/retrigger phase on a new note |
| `4` | lock phase to the bank master |

The Foundation probe maps these flags to ALGORITHM states `0…7`, while PRESET
controls phase. One logical encoder step changes one mode state even when the
physical encoder acceleration is active, so no combination is skipped.

For the two-slot Foundation probe, LFO 1 is the bank master and LFO 2 may
lock to it. The shared bank service records the master's sampled phase and
applies it to a locking slot while preserving that slot's own phase offset.
Products with larger banks may define a different master-selection policy;
the shared service does not impose destinations or musical routing.

## Normalized control layer

`framework/lfo_control.h` provides an optional product-owned control state for
each slot. It maps inclusive 7-bit values to rate, depth, bipolar offset, and
delay, and carries waveform, polarity, enable, and note-retrigger choices. Applying
the state updates an `FmLfo` without introducing UI, MIDI, or persistence
policy into Foundation.

The default rate mapping is linear between a product-declared Q16.16 minimum
and maximum. Products that need musical or logarithmic rate behavior may map
their UI/CC value separately and pass the resulting Q16.16 rate to the core
setter. The control layer is configuration-time code; it is not intended to
run in the audio callback.

Rate changes preserve phase. Explicit reset and note retrigger set selected
base phases to zero while preserving the configured phase offset. When note
retrigger is enabled, retrigger also arms the configured delay;
the sample function returns zero modulation until the delay expires. Delay is
bounded by `FM_LFO_DELAY_MAX_MS` (currently 2000 ms) and is converted to
samples during configuration rather than in the audio callback. MIDI-clock-
synchronized rates, random/sample-and-hold waveforms, and one-shot envelopes
are intentionally deferred.

## Product modulation contract

Foundation does not define destinations. A product may route an LFO to an
oscillator, filter, envelope, synth parameter, or FX parameter. The product
owns destination mapping, modulation depth, legal ranges, smoothing, and
persistence.

The recommended value flow is:

```text
manual value + MIDI CC base value + LFO modulation
→ product range clamp
→ optional smoothing
→ runtime parameter
```

LFO modulation must not overwrite the stored/manual value. Effects may opt
into modulation individually; sensitive parameters such as resonance, bias,
or feedback should declare conservative depth and smoothing requirements.

## Testing and budgets

The host test covers waveform endpoints, polarity, rate conversion, depth,
offset, reset, retrigger, disabled slots, independent slots, and all 16
capacity slots. Products must include active LFO count and update cadence in
their resource-budget decisions.
