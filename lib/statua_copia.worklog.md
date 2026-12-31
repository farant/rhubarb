# statua_copia worklog

## 2026-12-29 - why it exists

Generators and `statua_structor` grow their buffers in the caller's piscina and never give the old ones back, and dynamic piscinas start with a generous first block. A finished model kept for the whole game therefore dragged its builder's memory along (trees and boulders ~290 MB, distant land ~236 MB in the walker, malloc_history on the Mac mini). Now `arboretum`, `terrenum_longinqua`, `terrenum_tesserae` (ground, cliff mass, grass) and `castella_situs` build in a temporary piscina, copy the finished model in one block and drop the rest.

Shared pixels must be named: the renderer recognises a texture by its pixel pointer, so copying the cliff tiles, castle stones or the ground picture under the grass would upload them once per tile. They are passed as `communia` and stay borrowed.

The game's single castle (`castella_terra_ponere`, the hand-placed one) still builds in the lasting piscina: the terrain form points into it.
