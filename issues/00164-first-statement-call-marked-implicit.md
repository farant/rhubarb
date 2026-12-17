<!-- issue 00164 | source: tabularium 01M1S4F4G2YZBBWG68RYPY8DFZ | written 2026-12-15 -->
# silva semantics: a call in the FIRST statement of a function body is marked implicit when the header comes via the main source's #include, not when via the prelude — same tokens

slug: first-statement-call-marked-implicit
tabularium id: 01M1S4F4G2YZBBWG68RYPY8DFZ
kind: question
status: apertum (open)
evidence level: reported (the audit of 2026-12-15 could not settle it from the code)
created: 2026-09-05   last event: 2026-09-05
tags: silva, semantica, briar, implicitum
within: (none)
blocked by / blocks / follows / relates to: (none)

## Description

Found in briar (derived includes, 2026-09-05). Source: `#include
"latina.h"` + the three <stdio.h> <stdlib.h> <string.h> + `#include
"piscina.h"` + `s32 principale(vacuum) { Piscina* p =
piscina_generare_dynamicum("x", 1024); piscina_destruere(p); redde
ZEPHYRUM; }`, headers supplied through silva_includendum_praebere
(include/piscina.h etc.), silva_parsare_cum_expansione +
silva_c89_semantica_analysare.

The symbol piscina_destruere has est_implicitum [is implicitly
declared] TRUE, while piscina_generare_dynamicum (in an initializer)
and the type Piscina are resolved. With the same text and `#include
"piscina.h"` ALSO in the prelude (before the content; the second
inclusion skipped by the guard): no implicit, token count the SAME
(285), directives +1, errors 0, decided 0. Same with credo.h:
credo_aperire (first statement) implicit, credo_imprimere_compendium
and credo_omnia_praeterierunt (later statements) resolved. chorda.h in
an app region (chorda_ex_literis in an initializer) does NOT show it.

Suspicion: the declaration/call ambiguity in a body's first statement
(foo(bar); = a declaration of bar of type foo) with a resolution order
that depends on the directive's position? Repro:
briar/probationes/fixa/thistle — scratch with #include "piscina.h" +
two calls, ./bin/briar -partes x.thistle -> 'piscina.h derivatum'
[derived]. Briar works around this (_regio_includit: a header included
by the region is never derived); correct derivation remains.

## Notes

(none)

## Original (Latin)

titulus: silva semantica: vocatio in sententia PRIMA corporis functionis implicita notatur cum caput per #include fontis principis venit, non cum per praeludium - eadem lexemata

corpus: Inventum in briar (inclusiones derivatae, 2026-09-05). Fons: '#include "latina.h"' + trias <stdio.h> <stdlib.h> <string.h> + '#include "piscina.h"' + 's32 principale(vacuum) { Piscina* p = piscina_generare_dynamicum("x", 1024); piscina_destruere(p); redde ZEPHYRUM; }', capita per silva_includendum_praebere (include/piscina.h etc.), silva_parsare_cum_expansione + silva_c89_semantica_analysare. Symbolum piscina_destruere est_implicitum VERUM, piscina_generare_dynamicum (in initiatore) et typus Piscina resoluti. Eodem textu cum '#include "piscina.h"' ETIAM in praeludio (ante contentum, secunda inclusio custode omissa): nullum implicitum, lexemata numerus IDEM (285), directivae +1, errores 0, decisa 0. Idem cum credo.h: credo_aperire (sententia prima) implicitum, credo_imprimere_compendium et credo_omnia_praeterierunt (sententiae posteriores) resoluta. chorda.h in regione app (chorda_ex_literis in initiatore) NON ostendit. Suspicio: ambiguitas declaratio/vocatio in sententia prima corporis (foo(bar); = declaratio bar typi foo) cum resolutione ordinis dependente positione directivae? Repro: briar/probationes/fixa/thistle - scratch cum #include "piscina.h" + vocationes duae, ./bin/briar -partes x.thistle -> 'piscina.h derivatum'. Briar hoc circumit (_regio_includit: caput a regione inclusum numquam derivatur); derivatio recta manet.

## Audit (2026-12-15)
verdict: cannot tell
evidence: the workaround is still in place: briar/fontes/briar_silva.c
  _regio_includit (line 319, used at 368). The repro was not run, so
  whether silva's semantics still marks the first-statement call
  implicit is unknown.
suggest: keep; run the repro from the description once
