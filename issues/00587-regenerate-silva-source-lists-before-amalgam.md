<!-- issue 00587 | source: tabularium 01M6SS5RD658YWBMT43HNWETQ3 | written 2026-12-15 -->
# fabrica sanare: regenerate silva *_fontes_generata.sh before amalgama_silva (loop with a new library)

slug: regenerate-silva-source-lists-before-amalgam
tabularium id: 01M6SS5RD658YWBMT43HNWETQ3
kind: wanted
status: apertum (open)
evidence level: reported (the audit of 2026-12-15 could not settle it from the code)
created: 2026-11-07   last event: 2026-11-07
tags: fabrica, sanare, silva, amalgama, ordo
within: -
blocked by / blocks / follows / relates to: -
other fields: anchored to tools/silva_fontes_generare.sh and
  silva/amalgamare.sh; signed Opus 5.5

## Description

A new library included by silva (2026-11-06, lib/tabula_monstratorum
in silva_c89_semantica.h): bin/fabrica sanare [build tool, "heal"]
gets stuck in a loop. amalgama_silva BROKE with 'corpus censoris non
flagrat ut benedictum (0/13)' [the censor's corpus does not fail as
blessed] because the censor (stale silva/censor_fontes_generata.sh)
does not link the new library; the source lists of silva's tools
(silva/*_fontes_generata.sh, 25 of them) are only regenerated after
amalgama_silva/aedilis. Broken out of by hand:
./tools/silva_fontes_generare.sh, then sanare + build green. Wanted:
the silva_fontes fragments ordered before amalgama_silva (or the
amalgamator gate's censor built from fresh sources). See
lib/tabula_monstratorum.worklog.md.

## Notes
(none)

## Original (Latin)
titulus: fabrica sanare: silva *_fontes_generata.sh ante amalgama_silva regenerare (circulus bibliothecae novae)

corpus:
Bibliotheca nova a silva inclusa (2026-11-06, lib/tabula_monstratorum in silva_c89_semantica.h): bin/fabrica sanare in circulo haeret. amalgama_silva FRACTUM 'corpus censoris non flagrat ut benedictum (0/13)' quia censor (silva/censor_fontes_generata.sh rancidum) bibliothecam novam non nectit; listae fontium instrumentorum silvae (silva/*_fontes_generata.sh, XXV) solum post amalgama_silva/aedilis regenerantur. Ruptum manu: ./tools/silva_fontes_generare.sh, deinde sanare + aedificatio virides. Desideratum: fragmenta silva_fontes ordine ante amalgama_silva (aut censor portae amalgamatoris ex fontibus recentibus struatur). Vide lib/tabula_monstratorum.worklog.md.

## Audit (2026-12-15)
verdict: cannot tell
evidence: silva/aedificatio.stml still declares fragmenta_silva (the
  action that runs tools/silva_fontes_generare.sh) as reading the
  aedilis manifest, and amalgama_silva lists no silva/
  *_fontes_generata.sh among its inputs; the only later commit to the
  file is a05d54116 (2026-11-11, fopen). Whether bin/fabrica sanare
  still loops when a new library is included was not run.
suggest: keep, and reproduce once (include a new lib/ header from
  silva and run sanare) before working on it.
