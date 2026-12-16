<!-- issue 00347 | source: tabularium 01M51JJN3J0RY8JCAHGA6V81KK | written 2026-12-15 -->
# examen reports a stale TOLERA at vendor/bearssl_amalgama.h:4 for every file that includes it (house warning)

slug: examen-stale-tolera-bearssl-amalgama-includers
tabularium id: 01M51JJN3J0RY8JCAHGA6V81KK
kind: parked work
status: parcatum (parked)
evidence level: reported (the audit of 2026-12-15 could not settle it from the code)
created: 2026-10-16   last event: 2026-10-16
tags: examen, tolera, vendor, bearssl, tls13
within: (none)
blocked by / blocks / follows / relates to: (none)

## Description
Every file that includes vendor/bearssl_amalgama.h (lib/tls_bearssl.c,
lib/tls13_clavis.c, probationes/probatio_tls13_clavis.c, ...) gets one
house finding from examen [the checker]:
'./vendor/bearssl_amalgama.h:4:1: [domesticum] TOLERA irritum: nihil
absorbet (suppressio putrida - codex mutatus?)' [house: TOLERA void:
absorbs nothing (stale suppression - code changed?)].

Line 4 is the shim
'#define inline __attribute__((unused)) /* <tolera
codex="EXTENSIO_COMPILATORIS" ...>' [a tolera = a suppression comment;
EXTENSIO_COMPILATORIS = the compiler-extension finding].

examen, judging the header itself, sees the tolerance absorbed (R29);
the includer, however, names it stale - either a tolerance should not
be judged through the including file, or EXTENSIO_COMPILATORIS does
not arise in the includer's context.

ACCIPE [accept] stands (a house finding does not block), but the noise
sits in every TLS verdict and imitates a truly stale suppression. Seen
in tls13 T1, 2026-10-16.

Anchored to: vendor/bearssl_amalgama.h.

## Notes
(none)

## Original (Latin)
titulus: examen: TOLERA irritum in vendor/bearssl_amalgama.h:4 apud
omnem includentem (domesticum putridum)

corpus: Omnis plagula quae vendor/bearssl_amalgama.h includit
(lib/tls_bearssl.c, lib/tls13_clavis.c,
probationes/probatio_tls13_clavis.c, ...) a examen domesticum unum
accipit: './vendor/bearssl_amalgama.h:4:1: [domesticum] TOLERA irritum:
nihil absorbet (suppressio putrida - codex mutatus?)'. Linea 4 = shim
'#define inline __attribute__((unused)) /* <tolera
codex="EXTENSIO_COMPILATORIS" ...>'. Examen caput ipsum iudicans
tolerantiam absorptam videt (R29); includens autem eam putridam
nominat - aut tolerantia per caput includens non debet iudicari, aut
EXTENSIO_COMPILATORIS in contextu includentis non oritur. ACCIPE manet
(domesticum non impedit), sed strepitus in omni verdicto TLS stat et
suppressionem veram putridam simulat. Visum tls13 T1 2026-10-16.

## Audit (2026-12-15)
verdict: cannot tell
evidence: vendor/bearssl_amalgama.h:4 is still the shim with the
  <tolera codex="EXTENSIO_COMPILATORIS"> comment.
  silva/fontes/silva_c89_semantica.c:1611-1645 (_toleras_colligere)
  still collects toleras from every annotation of the parse, headers
  included, and 3087-3140 (_toleras_irritas_examinare) flags each one
  that absorbed nothing; no filter to the main file was seen. examen
  was not run, so whether includers still get the finding was not
  checked.
suggest: keep (run examen on lib/tls_bearssl.c to confirm)
