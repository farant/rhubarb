# corpora_clivus

## 2026-12-29 - uneven ground

- Heights on an endless regular grid, kept in a fixed number of 16 x 16
  tiles that fill where bodies are. Tile count changes speed, never bits.
- No seam rules. A solid's corner is tested against the triangle under
  it; an edge or peak of the ground counts only if it really stands out
  and the contact direction lies in its cone of normals. Flat and hollow
  seams then cannot be hit at all.
- A flat grid gives bit for bit the motion of the plane. That needed the
  same choice of contacts as corpora_solum (corpora_soli_plana_eligere);
  with an own choice a pile ended 0.56 m elsewhere.
- Deep overlap on a ridge or saddle had no corner and no cone to act on:
  `_mergere` finds the part of a ground edge inside the solid and lifts
  the solid off it.
- Cost: about twice the plane when flat, about ten times on rough ground
  with cells as large as the bodies. It grows with cells per body.
- The demo looks for a hillside in terrenum heights, read only, and
  rounds them to 1/256 m whole numbers before use.
- Box3D was not read; the method is general knowledge.
