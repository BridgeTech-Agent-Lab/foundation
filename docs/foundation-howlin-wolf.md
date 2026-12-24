# Howlin' Wolf visual Easter egg

Foundation now includes an optional visual Easter egg: a pixel-art wolf
howling at the moon. It is deliberately separate from the musical and page
contracts, so products may inherit it without making it part of their primary
interface.

## Interaction

- Hold `LFO` to enter the animation.
- `HOME` glows while it is active and exits the animation.
- The animation advances through 16 raster cells in about one second.
- It holds on the final frame for two seconds, returns to the first frame in
  about half a second, then waits five seconds before repeating.

## Asset implementation

The source artwork is kept under `docs/ui/foundation/` and is converted into
generated, packed data by `tools/generate_howlin_wolf_assets.py`. The runtime
uses the supplied background plus the 16-cell frame strip; the black source
cell borders are not part of the rendered cells. The source sheet is cleaned
as part of generation: low-alpha extraction fringe is made fully transparent
before the cells are resized and quantized. This keeps the cleanup
deterministic when the generated header is rebuilt.

The feature is intentionally a Foundation demonstration and a small reward
for exploration. It is not required by the product starter contract, and no
sound effect is attached to it at present.
