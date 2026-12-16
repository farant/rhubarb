<!-- issue 00302 | source: tabularium 01M4RNDJ713XWJTPZS5D2H5021 | written 2026-12-15 -->
# Path glob matching needs a home of its own (not iter_directoria)

slug: path-glob-matching-own-home
tabularium id: 01M4RNDJ713XWJTPZS5D2H5021
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-12   last event: 2026-10-12
tags: bibliotheca, globus, portae-declaratae, scriba
within: (none)
born from: "Gate inventory (which paths it covers, which binaries it
  runs) moved from the tabularium into the repository: commit policy
  under version control" (quaestio [question], clausum = closed)

## Description
From portae-declaratae [declared gates] step T2 (2026-10-12): the only
glob matcher in the house is directorium_titulus_congruit
(lib/iter_directoria.c). Its `*` also crosses `/` (like Python's
fnmatch, so the shadow comparison against Python was a fair one),
character classes `[...]` are missing, and it recurses exponentially
in the worst case. exemplar.h is a regex, not a glob.

A path glob (with `**`, and with `*` not crossing `/`) deserves a home
of its own. lapide's briar-feedback FR-008, 'scriba' [the editor]
'glob ordinatus' [ordered glob], asks for the same thing.

Consumers: lib/portae.c (`tegit` [covers], effect globs), fabrica [the
build system] (which has its own fabricae_globus_congruit!), and
crusta_effectus (its own _globus_congruit): three implementations.

## Notes
(none)

## Original (Latin)
titulus: congruentia globorum viarum: domus propria (non iter_directoria)

corpus: portae-declaratae T2 (2026-10-12): unicus congruens globorum domus est directorium_titulus_congruit (lib/iter_directoria.c) - '*' etiam '/' transit (ut fnmatch pythonicum, ergo comparatio umbrae honesta), classes [...] absunt, recursio exponentialis in casu pessimo. exemplar.h regex est, non globus. Globus viarum (cum '**' et '/' non transeunte pro '*') domum propriam meretur - lapide briar-feedback FR-008 'scriba' 'glob ordinatus' idem petit. Consumptores: lib/portae.c (tegit, globi effectus), fabrica (fabricae_globus_congruit habet suum!), crusta_effectus (_globus_congruit suum) - tres implementationes.

## Audit (2026-12-15)
verdict: still valid
evidence: three glob implementations still exist -
  directorium_titulus_congruit (lib/iter_directoria.c:683, used by
  lib/portae.c:788, 1413, 2573 and lib/consilium.c:253),
  fabricae_globus_congruit (lib/fabrica_genera.c:815, also used in
  lib/fabrica_probationes_c.c:173) and _globus_congruit
  (crusta/fontes/crusta_effectus.c:4388). No shared path-glob unit
  found in include/ or lib/. Read at dd41b2c2e, not run.
suggest: keep (add lib/consilium.c and lib/fabrica_probationes_c.c to
  the consumers)
