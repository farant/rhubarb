# bibliotheca_rerum - worklog

## 2026-12-26 - asset library outside git

Fran: models and sounds as an "asset library" that is "quasi part of
the engine".

- **Two modules.** `bibliotheca_rerum` answers "where is this file" and
  needs only `filum`; a game links nothing else. `bibliotheca_rerum_index`
  reads the manifest and hashes files; only the check tool uses it.
- **The root is chosen once** (option, RHUBARB_ASSETS,
  ../rhubarb-assets). A root that was *named* but is absent does not
  slide to the next one: a typing error would otherwise load other files
  silently. Per file the old `build/` path is still the last resort.
- **The finder does not read the environment**; the caller passes the
  value (`lectiones_ambitus`), so the order is testable.
- **.glb files are the originals, a world file is built from them**
  (`tools/ambulator_volumen.sh`), but an *existing* world file is an
  original too: hand-made places and history live only there. So the
  script never writes over a file, and the current world file is itself
  listed (`assets__ambulator/volumina`, exemplar="verum").
- **The walker's default world file did not change** (build/mundus.volumen,
  one per checkout): a shared SQLite file opened by several checkouts
  would tie them together again.
- **Not a gate**: a fresh clone has no assets and must stay green.
- Manifest facts come from project-specs/sonus-manifestum.md and the
  files. Fran 2026-12-26: the character models were
  generated on Retro Diffusion; all nine files carry the PixMesh mark.
  The licence is `confirmanda`: the service terms have not been read.
