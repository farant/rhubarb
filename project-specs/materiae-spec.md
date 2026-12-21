# Materiae: physical materials for the card renderer

**Status: APPROVED by Fran 2026-12-21** ("that sounds like a great
plan"). Step 1 in progress. Sits under the ten rules of
`pictura-gpu-spec.md`; answers its open question 1 ("how realistic?").

## Why

Fran, 12-21: rock generators "might benefit from adding depth /
physical material type stuff like in solarium". A low-poly birch reads
with flat colour; stone does not. Stone needs fine relief catching the
light and patches of different roughness.

## What exists (before step 1)

- `StatuaMateria`: texture index, colour factor, alpha threshold,
  flags (emissive, two-sided, wrap modes). include/statua.h.
- Lit shader (`lib/umbratores/lucidus.umbrator`): sun by cosine, sky
  and ground fill by the normal, sun shadows, fog. One flat normal per
  triangle from screen-space derivatives; vertices carry position and
  texture coordinate only.
- Fran's character files carry `roughnessFactor` per material (0.15 to
  1.0) and `metallicFactor`; the reader drops both. None has a normal
  map or tangents.

## The model

The GLB (glTF 2.0) metal-roughness model, as solarium used: base
colour, roughness, metal, occlusion, normal map, emission. Light
through one Cook-Torrance formula (GGX distribution, Smith-Schlick
visibility, Schlick Fresnel).

### Decisions

1. **Shine is stored, not roughness.** `StatuaMateria.nitor` is
   `1 - roughness`. Every site that makes a material zeroes it first,
   so a zeroed material is fully rough and not metal: today's look.
   Storing roughness would have made every forgotten field a mirror.
2. **Absent `metallicFactor` reads as 0**, not the 1 the format
   prescribes. A file whose material has no metal-roughness block at
   all would otherwise turn into dark metal. Our own writer has always
   written both factors (0 and 1); it now writes the real values.
3. **Flat facets stay.** Big shape from geometry, fine grain from the
   relief map (step 2).
4. **Relief maps are oriented in the shader** from screen-space
   derivatives of position and texture coordinate. No tangents in the
   vertex format. If it looks noisy at grazing angles, per-vertex
   tangents are the later fix and undo nothing.
5. **No sky cube yet.** Fill light gets a cheap specular part: the
   sky/ground blend looked up along the reflected view direction,
   weighted by Fresnel. Enough for stone, bark and cloth; metal will
   look flat away from the sun's highlight until real reflections.
6. **Specular switches off cleanly** (rule: features switch
   independently). `StatuaPictrixLux.nitor` = 0 gives the old formula
   exactly, bit for bit; the CPU-comparison tests use that.
7. **The CPU dither renderer ignores the new fields.**
8. **Generated things without texture coordinates** (rocks, cliffs):
   project maps from three sides (triplanar). To confirm with
   pictures at step 3.

## Steps

1. **Numbers.** DONE 2026-12-21, commit 4e3a845e5. Original plan:
   **Numbers.** `nitor` and `metallum` in `StatuaMateria`; GLB reader
   and writer; `statua_structor`; specular for the one directional
   light (sun or moon) and the fill light in the lit shader.
   Done when: the characters show their glossy and matte parts; old
   props look unchanged; switch off = old picture exactly.
2. **Maps.** DONE 2026-12-21 (see lib/statua_pictrix.worklog.md): index-plus-one slots, occlusion only from the metal/roughness texture, repeat only when both axes repeat. Original plan:
   **Maps.** Texture slots for a normal map and an
   occlusion-roughness-metal map; reader reads them; derivative frame
   in the shader.
3. **Texture generator.** BUILT 2026-12-21 (see lib/textura_genita.worklog.md): `textura_genita` (stone), `bin/genitor textura`, generator `lapis` on a plain block, walker `-mundus`. Original plan:
   **Texture generator** (pure library + picture tool): knobs and a
   seed in; colour, normal and ORM maps out; same input, same bytes.
   Stone first. Knobs are generator parameters, so they appear in the
   panel and are saved in favourites.
4. **Rock generator** in `genitores/`, shape and material knobs
   together. Scope widened by Fran 12-21: not only prop-sized rocks
   but large ones that serve as cliffs, ground and climbable
   surfaces (Assassin's Creed Origins to Valhalla), with climbing
   mechanics to follow. So the shape step needs: UVs for arbitrary
   surfaces (triplanar or per-face projection), large-scale variation
   so a 30 m wall does not show the tile repeating, and geometry the
   walking and climbing rules can query.

Later, not in this round: sky reflections (the sky changes with the
hour, so the cube must be refreshed), wetness, parallax or real
displacement, emission colour and bloom, more than one light.

## Reference

solarium (`D:\code\solarium`): `material.h`, `texgen.h`, `shaders.h`.
A map, not code to copy; its light-shaft layers may be wrong (Fran),
so the maths here is checked on its own.
