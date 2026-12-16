<!-- issue 00485 | source: tabularium 01M5HZS62KHHBHJ6JHADQPCC20 | written 2026-12-15 -->
# filum_secretum_legere: one raw secret-file reader in filum.h (third copy now in horreum)

slug: shared-secret-file-reader-in-filum
tabularium id: 01M5HZS62KHHBHJ6JHADQPCC20
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-22   last event: 2026-10-22
tags: filum, secretum, horreum, oceanus, custodia, examen-96
within: none
blocked by / blocks / follows / relates to: none

## Description
A raw read of a secret file (O_NOFOLLOW, regular file, mode 0600) is
wanted in filum.h [the house file library]; horreum [the S3-style
object-store client] now holds the third copy.

Three copies of the same raw secret read exist, each with a
CANALIS_PRAETERITUS tolerance [a recorded exception to the rule
against bypassing the house channel]: lib/oceanus.c:54,
lib/custodia.c:684, lib/horreum.c (the ~/.rhubarb/horreum/*.clavis
file, plan P5). Each one: open with O_NOFOLLOW, fstat for a regular
file, `(mode & 077) == 0` or else a refusal naming "chmod 600", read
into a fixed buffer that is zeroed after use (never via lectiones/stml
- a piscina [arena] cannot be zeroed).

Wanted: `filum_secretum_legere(via, capsa, capacitas, &mensura,
&error)` in filum.h; the three callers migrate and the three
tolerances go. Not done in horreum (the filum.h gate pulls in ~29
gates).

## Notes
(none)

## Original (Latin)
titulus: filum_secretum_legere: lectio cruda fili secreti (O_NOFOLLOW, regularis, modus 0600) in filum.h - tertia copia in horreum

corpus: Tres copiae eiusdem lectionis secreti crudi cum tolerantia CANALIS_PRAETERITUS: lib/oceanus.c:54, lib/custodia.c:684, lib/horreum.c (tabella ~/.rhubarb/horreum/*.clavis, plan P5). Quaeque: open O_NOFOLLOW, fstat regularis, (mode & 077) == 0 aliter recusatio nominans 'chmod 600', lectio in capsam fixam quae post usum zephyratur (numquam per lectiones/stml - piscina zephyrari nequit). Desideratum: filum_secretum_legere(via, capsa, capacitas, &mensura, &error) in filum.h, tres vocantes migrant, tolerantiae tres cadunt. Non factum in horreum (porta filum.h ~29 portas trahit).

## Audit (2026-12-15)
verdict: already done
evidence: built as its own module rather than in filum.h:
  include/secretum.h with lib/secretum_posix.c and
  lib/secretum_windows.c (commit c25825bb6, 2026-12-12: secretum_legere
  / secretum_scribere_novum, O_NOFOLLOW, 0600, `modus & 077`). All
  three callers named here now use it: lib/oceanus.c:51 and
  lib/horreum.c:735 call secretum_legere (commit 4d221c68e,
  2026-12-12), and lib/custodia.c is listed among the callers. No
  O_NOFOLLOW remains in oceanus.c, custodia.c or horreum.c (still
  in lib/aerarium.c, lib/aerarium_instrumentum.c,
  tools/nundinae_apple.c).
suggest: close
