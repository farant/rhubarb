<!-- issue 00149 | source: tabularium 01M1FXH2KDNY9K5KC1JZE5QN0C | written 2026-12-15 -->
# compile_tools.sh is STALE: it demands a tool name and XII of XXIX tools at HEAD do not compile (header paths, flags) - not a gate

slug: compile-tools-script-stale-not-a-gate
tabularium id: 01M1FXH2KDNY9K5KC1JZE5QN0C
kind: question (quaestio)
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-02   last event: 2026-10-16
tags: tools, aedificatio, asperitates, porta
within: none
blocked by / blocks / follows / relates to: none
written by: Fable 5.1

## Description

Found during the format evolution 2026-09-01 (tools/ formatted): ./compile_tools.sh with no argument prints usage and exits 1 (a false gate - the list of tools was seen as a 'suite'). With a name: aedilis/silex/amalgama_ligator 'silva.h not found' (the amalgamated header paths are missing), bitsyfont_ad_fons a declaration after a statement, canon_coquere/genera_biblia/manus_instrumentum/natura_* string literals beyond 509 (the -Wno-overlength-strings flag is missing), fons_merge sign conversion, natura_canones_emissio linker. ALL also broken in the commit before the format (temporary tree 34548f1d) - the format broke nothing.

The tools are really built by other routes (tools/*_struere.sh, aedilis).

Decision: either fix compile_tools.sh to the house flags and header paths (and put it into some smoke run) or retire it in favour of the _struere scripts. A gate that does not run is a mute gate.

## Notes

- 2026-10-16: 2026-10-16 (Thursday, units U5 exploration): measurement by units confirms the class more widely - 106 files of hand-written house code are in NO gate (touch gates -omnes x bin/fabrica quid): all of SUB/instrumenta/*.c (crusta oratio md html gesta briar), XLVI (46) in tools/ (stml.c norma.c praeco.c canon_coquere.c among them), application glue (apps/scriba/scriba.c, apps/terminale/*.c, vicus_terminalis.c, quaestio.c, mensor_ui.c). Remedy designed U5 (b): one cheap gate that compiles every house tool through aedilis, files via the units judge (not a list) - compile_tools.sh can be retired. Spec unitates-codicis par. VII and a half.

## Original (Latin)

### titulus

compile_tools.sh RANCIDUM: nomen instrumenti poscit et XII ex XXIX instrumentis in HEAD non compilant (viae capitum, vexilla) - non porta

### corpus

Inventum in evolutione formae 2026-09-01 (tools/ formata): ./compile_tools.sh sine argumento usum imprimit et exit 1 (falsa porta - lista instrumentorum ut 'suite' visa est). Cum nomine: aedilis/silex/amalgama_ligator 'silva.h not found' (viae capitum amalgamatum absunt), bitsyfont_ad_fons declaratio post sententiam, canon_coquere/genera_biblia/manus_instrumentum/natura_* litterae ultra 509 (vexillum -Wno-overlength-strings deest), fons_merge conversio signi, natura_canones_emissio ligator. OMNIA in commissione ante formam quoque fracta (arbor temporaria 34548f1d) - forma nihil fregit. Instrumenta re vera per alias vias aedificantur (tools/*_struere.sh, aedilis). Decisio: compile_tools.sh aut ad vexilla domus et vias capitum sanare (et in fumum aliquem inserere) aut retirare pro scriptis _struere. Porta quae non currit porta muta est.

## Audit (2026-12-15)

verdict: partly done
evidence: compile_tools.sh still exists and still takes a tool name
  (usage at line 24), so it is still not a suite. The header-path
  half is fixed: line 10 calls vexilla_radices (include roots derived
  from `bin/aedilis --radices`, commit a89565a52, which names
  compile_tools.sh among the derived scripts). It is now used per tool
  by smoke scripts (e.g. tools/silex_struere.sh:57 builds
  capsula_generare with it; also tools/briar_fumus.sh,
  tools/icones_fumus.sh). I found no gate that compiles every tool,
  and did not re-measure which tools still fail.
suggest: rewrite (header paths derived; what remains is the
  all-tools compile gate designed in U5 (b) and the retire-or-keep
  decision; re-measure the failing tools)
