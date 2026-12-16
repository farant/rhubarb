<!-- issue 00586 | source: tabularium 01M6S855E3PP9XCT253FXRQJV5 | written 2026-12-15 -->
# tools/ios/app.sh does not refresh a stale bin/icones_instrumentum (only a missing one), and compile_tools.sh links old build/*.o files

slug: ios-app-script-keeps-stale-icon-tool
tabularium id: 01M6S855E3PP9XCT253FXRQJV5
kind: question
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-11-06   last event: 2026-11-13
tags: (none)
within: -
blocked by / blocks / follows / relates to: -
other fields: natura = mendum (a fault)

## Description

2026-11-06, TestFlight pictor 12 (new icon, e93a7231): divulgare.sh
[publish] in the main checkout BROKE with 'RECUSATUM LATERA (634x634
-> 1024)' [refused: sides] because bin/icones_instrumentum [icon
tool] (30 Oct) was built before icones_amplificare lenis [smooth
upscaling]. Two stages: (1) app.sh builds the tool only if
'-amplificare' is missing from its usage text - not if the sources
are newer; (2) even ./compile_tools.sh icones_instrumentum gave back
a stale binary: it builds build/*.o only if build/ is empty, and
linked build/icones.o of 26 Oct. Manual remedy: ./compile_tests.sh
--obiecta then compile_tools.sh. Nothing was sent before the break
(number 12 not used up). True remedy: app.sh judges/heals the tool
through bin/fabrica [the house build tool] (a declared artifact), or
compile_tools.sh heals stale objects by mtime/aedilis [the
dependency tracker].

## Notes
- 2026-11-13: HIT: merge 9 (sexta [sixth worktree], 2026-11-13):
  ios-struere BROKE at 'icon apps/pictor/icon.png (square)', RECUSATUM
  LATERA 634x634 -> 1024 - an old binary from before e93a7231e
  (smooth icons); app.sh sees 'amplificare' present and does not
  rebuild; fabrica does not cover it. Remedied by hand with
  ./compile_tools.sh icones_instrumentum.

## Original (Latin)
titulus: tools/ios/app.sh: bin/icones_instrumentum stalum non sanatur (solum si deest) - et compile_tools.sh build/*.o vetera nectit

corpus:
2026-11-06, TestFlight pictor 12 (icon novum, e93a7231): divulgare.sh in arca principali FRACTUM 'RECUSATUM LATERA (634x634 -> 1024)' quia bin/icones_instrumentum (30 oct) ante icones_amplificare lenem aedificatum. Gradus duo: (1) app.sh instrumentum aedificat solum si '-amplificare' in usu deest - non si fontes recentiores; (2) etiam ./compile_tools.sh icones_instrumentum binarium stalum reddidit: build/*.o solum aedificat si build/ vacuum, build/icones.o 26 oct nexum. Remedium manu: ./compile_tests.sh --obiecta deinde compile_tools.sh. Nihil missum ante fracturam (numerus 12 non consumptus). Remedium verum: app.sh per bin/fabrica iudicare/sanare instrumentum (artificium declaratum), aut compile_tools.sh obiecta stala per mtime/aedilis sanat.

## Audit (2026-12-15)
verdict: still valid
evidence: tools/ios/app.sh:195 still rebuilds only when
  `bin/icones_instrumentum` output lacks "amplificare" (last commit
  e93a7231e, 2026-11-06); compile_tools.sh:52 still builds the
  libraries only when build/ holds no .o at all (last commit
  a89565a52, 2026-10-13). The second hit (2026-11-13) shows it
  recurring.
suggest: keep
