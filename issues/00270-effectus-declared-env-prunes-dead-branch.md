<!-- issue 00270 | source: tabularium 01M49YR9F72YNTYTXK2VPH4B55 | written 2026-12-15 -->
# effectus: a declared environment for the verdict root (FABRICA_LECTIONES always set) - the manual branch '[ -z $FABRICA_LECTIONES ]' is dead and should leave the key

slug: effectus-declared-env-prunes-dead-branch
tabularium id: 01M49YR9F72YNTYTXK2VPH4B55
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-07   last event: 2026-10-07
tags: (none)
within: fabrica - makefile replacement (region)
blocked by / blocks / follows / relates to: (none)

## Description
fabrica-5 T4 (e2fcbaba): the porta_toml key contains bin/fabrica,
toml/corpus_indicem.sh, toml/tomllib_aurum.sh only through the runner's
MANUAL branch (toml/compile_probationes.sh:86 `[ -z
"${FABRICA_LECTIONES:-}" ]`), which under the verdict lectiones="verum"
is always dead - fabrica always sets the variable. effectus treats
conditions as 'forte' [maybe]. Measured: ~9 of 150 commits are
needless invalidations (bin/fabrica 8, tomllib_aurum.sh 1). Way: as
with declared argv (slice 3 A1/A3) - a declared environment for the
root of the chain (or derived from the action's kind: judgment
lectiones=verum => FABRICA_LECTIONES not empty) and evaluation of
constant conditions ('[ -z "$X" ]' with X known) removes dead branches.

## Notes
(none)

## Original (Latin)
titulus: effectus: ambitus declaratus radicis verdicti (FABRICA_LECTIONES semper positum) - ramus manualis '[ -z $FABRICA_LECTIONES ]' mortuus e clave

corpus: fabrica-5 T4 (e2fcbaba): clavis porta_toml bin/fabrica, toml/corpus_indicem.sh, toml/tomllib_aurum.sh per ramum MANUALEM cursoris solum continet (toml/compile_probationes.sh:86 '[ -z "${FABRICA_LECTIONES:-}" ]'), sub verdicto lectiones="verum" semper mortuum - fabrica variabilem semper ponit. Effectus condiciones ut 'forte' tractat. Mensum: ~IX ex CL commissionibus irritae (bin/fabrica VIII, tomllib_aurum.sh I). Via: ut argv declarata (slice 3 A1/A3) - ambitus radicis catenae declaratus (aut ex genere actionis derivatus: iudicium lectiones=verum => FABRICA_LECTIONES non vacuum) et evaluatio condicionum constantium ('[ -z "$X" ]' cum X noto) ramos mortuos tollit.

## Audit (2026-12-15)
verdict: out of date
evidence: toml/compile_probationes.sh is now 51 lines and contains no FABRICA_LECTIONES branch (no FABRICA_LECTIONES in any toml/*.sh); the cited line 86 no longer exists.
suggest: rewrite against the current runner, or close if the key no longer carries the dead branch
