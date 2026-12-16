<!-- issue 00630 | source: tabularium 01M9XFKBH2E1K1RHCWQ7HN7644 | written 2026-12-15 -->
# A commit that owes the 'generata' gate does not fix a stale speculum_hospes, and the REMEDY line names a command that says 'fresh' and does not regenerate

slug: commit-gate-stale-speculum-remedy-wrong
tabularium id: 01M9XFKBH2E1K1RHCWQ7HN7644
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-12-15   last event: 2026-12-15
tags: fabrica, commissio, generata
within: none
blocked by / blocks / follows / relates to: none

## Description
2026-12-15 (officina M6 I.2): a commit touching aedificatio.stml [the
build description] gets a pre-commit check of the 'generata'
[generated files] gate; build/speculum/hospes carries the hash of the
COMMIT, so it is stale after every commit -> generata BROKEN, nothing
committed, twice. The fabrica's [build system's] SANATIO [remedy]
line names './tools/speculum_generare.sh hospes ...', but that says
'fresh' by mtime and does nothing; only FABRICA_AGIT=1 before the
command regenerates. fusio_probare already fixes this (parcum
01M5NW3F, closed); silva.commissio [the commit command] does not.

Options: the commit should fix stale tree producers before the
pre-commit checks, as fusio_probare does, or the SANATIO line should
give the command with FABRICA_AGIT=1.

Signature: Fable 5.2.

## Notes
(none)

## Original (Latin)
titulus: commissio quae portam 'generata' debet speculum_hospes stalum non sanat, et linea SANATIO mandatum nominat quod 'recens' dicit nec regenerat

corpus: 2026-12-15 (officina M6 I.2): commissio aedificatio.stml tangens portam generata praeiudicium accipit; build/speculum/hospes capsula hash COMMISSI fert, ergo post omnem commissionem stala est -> generata FRACTA, nihil commissum, bis. SANATIO fabricae './tools/speculum_generare.sh hospes ...' nominat, sed illud per mtime 'recens' dicit et nihil facit; solum FABRICA_AGIT=1 ante mandatum regenerat. fusio_probare id iam sanat (parcum 01M5NW3F clausum); silva.commissio non. Optiones: commissio productores arboris stalos ante praeiudicia sanet ut fusio_probare, aut linea SANATIO mandatum cum FABRICA_AGIT=1 det.

## Audit (2026-12-15)
verdict: still valid
evidence: tools/speculum_generare.sh:64-74 still skips with
  "speculum (...): recens" by mtime unless FABRICA_SCRIPTURA or
  FABRICA_AGIT is set. tools/fabrica.c _iudicare_sanationem
  (1734-1800) still prints each SANATIO line as the bare declared
  command, with no FABRICA_AGIT=1 prefix. The commit path
  (silva.commissio) was not traced. Not run.
suggest: keep
