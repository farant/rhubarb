<!-- issue 00176 | source: tabularium 01M2JZKQQQ7PB4BNB6QPRXE6C1 | written 2026-12-15 -->
# Runners do not purge objects of DELETED sources — duplicate symbols in tools that glob 'build/*.o'

slug: stale-objects-of-deleted-sources-linked
tabularium id: 01M2JZKQQQ7PB4BNB6QPRXE6C1
kind: question
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-15   last event: 2026-09-15
tags: cursores, aedificatio, obiecta, rancor, instrumenta
within: (none)
blocked by / blocks / follows / relates to: (none)

## Description

Found 2026-09-15 (cooked register, tranche II): css_registrum.c and
md_registrum.c were deleted (generated tables replaced them), but the
old objects md_registrum.o / css_registrum.o remained in FOUR build
directories (briar, css, oratio, md). Tools that glob non-test
'build/*.o' (oratio/sententiae.sh, oraculum.sh, verba.sh ...) linked
the old object AND the new: 'ld: duplicate symbols _MD_REGISTRUM' — the
pythonica gate red through a tool, not through a suite. The suites
themselves stay green (they compile sources by name).

Remedy today: find ... -delete by hand. Proper remedy: the runner
(each suite's compile_probationes.sh) purges objects whose source is
gone before linking (or the tools link objects BY NAME, not by glob).
Class: deleting a source = a change the staleness check ('-nt') never
sees.

## Notes

(none)

## Original (Latin)

titulus: cursores obiecta fontium DELETORUM non purgant - symbolum duplicatum in instrumentis 'build/*.o' globantibus

corpus: Inventum 2026-09-15 (registrum coctum, tranche II): css_registrum.c et md_registrum.c deleta (tabulae generatae eas reposuerunt), sed obiecta vetera md_registrum.o / css_registrum.o in QUATTUOR directoriis aedificationis manserunt (briar, css, oratio, md). Instrumenta quae 'build/*.o' non-probationum globant (oratio/sententiae.sh, oraculum.sh, verba.sh ...) obiectum vetus ET novum ligaverunt: 'ld: duplicate symbols _MD_REGISTRUM' - porta pythonica rubra per instrumentum, non per suitam. Suites ipsae virides (fontes nominatim compilant). Remedium hodie: find ... -delete manu. Remedium proprium: cursor (compile_probationes.sh cuiusque suitae) obiecta quorum fons abest purget ante ligationem (aut instrumenta obiecta NOMINATIM ligent, non globatim). Classis: deletio fontis = mutatio quam custodia vetustatis ('-nt') numquam videt.

## Audit (2026-12-15)
verdict: partly done
evidence: the named tools no longer glob: oratio/oraculum.sh:20-25,
  oratio/verba.sh:22 and oratio/sententiae.sh:20 say "olim obiecta
  oratio/build/*.o ligabantur" [formerly linked build/*.o] and now build
  through tools/cursor_communis.sh (2026-10-14: aedilis derives the
  sources from the includes). No step that purges orphaned objects was
  found in the */compile_probationes.sh runners (grep), so the class
  (a deleted source never seen by '-nt') may survive elsewhere.
suggest: rewrite — keep only the general runner-purge question, or
  close if every tool now goes through cursor_communis.sh
