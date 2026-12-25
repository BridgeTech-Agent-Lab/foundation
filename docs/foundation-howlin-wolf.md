# Howlin' Wolf visual Easter egg

Foundation now includes an optional visual Easter egg: a pixel-art wolf
howling at the moon. It is deliberately separate from the musical and page
contracts, so products may inherit it without making it part of their primary
interface.

## Interaction

- Hold `LFO` to enter the animation.
- `HOME` glows while it is active and exits the animation.
- The wolf animation advances through 16 raster cells in about one second.
- It holds on the final frame for two seconds, returns to the first frame in
  about half a second, then waits five seconds before repeating.
- Each visual loop starts one howl. `howl1.wav` is the normal choice; the
  alternate `howl2.wav` is selected with a 1-in-21 chance, so it can occur on
  the first loop but should average about twenty primary howls between
  alternates.

## Asset implementation

The source artwork is kept under `docs/ui/foundation/` and is converted into
generated, packed data by `tools/generate_howlin_wolf_assets.py`. The runtime
uses the continuously animated 16-cell background sheet at full display
resolution plus the 16-cell wolf frame strip. The background advances
independently at a moderate, continuous pace; it does not pause with the
wolf's peak or start holds. The black source-cell borders are not part of the
rendered cells. The wolf source sheet is
cleaned as part of generation: low-alpha extraction fringe is made fully
transparent before the cells are resized and quantized. This keeps the cleanup
deterministic when the generated header is rebuilt.

The combined compressed background and wolf raster budget is 450,000 bytes.
This is an Easter-egg asset guard only; the native linker/resource check still
decides whether the complete firmware fits the FM-1 application slot.

The feature is intentionally a Foundation demonstration and a small reward
for exploration. It is not required by the product starter contract, and no
other sound effect is attached to it. The source clips are mono PCM16 WAVs at
22.05 kHz. CI converts them into compact signed 8-bit generated assets and
plays them at the Foundation audio rate, so the FM-1 package does not parse a
WAV file at runtime.
