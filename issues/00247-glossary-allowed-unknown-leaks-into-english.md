<!-- issue 00247 | source: tabularium 01M3Q59TDDSKYNKP1WS08XCMFG | written 2026-12-15 -->
# glossarium: an English word marked 'ignotum-permissum' (even with contextus="latinus") also applies to ENGLISH texts - 'now' became unknown in the en_ewt oracle (76 tokens), breaking the primary pin

slug: glossary-allowed-unknown-leaks-into-english
tabularium id: 01M3Q59TDDSKYNKP1WS08XCMFG
kind: question
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-29   last event: 2026-09-29
tags: (stored malformed, as given) ["oratio" "glossarium" "lint"
  "oraculum" "anglica"]
within: (none)
blocked by / blocks / follows / relates to: (none)

## Description
MEASURED 2026-09-29 (runae U8, merge of main into rhubarb-secunda).
runae U3 added the lemmas 'now' and 'lazy' (English language, class
ignotum-permissum [allowed unknown], WITHOUT a contextus) to the
glossarium [glossary] so that the identifiers RTLD_NOW/RTLD_LAZY (the
examen lexicon of dlfcn.h, silva/fontes/systema_posix.h) would pass the
Latin lint. Effect: probatio_oratio_oraculum red (primary 784 against
pin 786, and 788 against 789) - en_ewt-ud-dev/test: 'now' as an adverb
-> unknown 43 + 33, 'lazy' 1. Nobody saw it until frigida_probare ran
the oratio suite on this branch. Experiments (cold tree at 27ef8bc4):
adding contextus="latinus" does NOT cure it (same 43/33); a true class
(adverb/adjective, English context) cures the oracle BUT the identifier
lint rejects the word as NEW (it accepts only Latin or
ignotum-permissum). Conflict: the glossary tells one consumer (the
identifier lint) and another (analysis of English prose) the same
thing. Temporary remedy (Fran, option a): lemmas removed, 'lazy' and
'now' put in the tolerated set
(oratio/probationes/fixa/vocabula/ignota_symbolorum.txt) - lint only.
True remedy still to find: either contextus="latinus" truly separates
the permission from analysis of English documents, or the lint accepts
English words of a true class (adverb etc.) as known.

## Notes
(none)

## Original (Latin)
titulus: glossarium: verbum Anglicum 'ignotum-permissum' (etiam contextus="latinus") in textibus ANGLICIS quoque valet - 'now' in oraculo en_ewt ignotum factum (LXXVI signa), pinna primaria fracta

corpus: MENSURATUM 2026-09-29 (runae U8, fusio main in rhubarb-secunda). runae U3 lemmata 'now' et 'lazy' (lingua anglica, classis ignotum-permissum, SINE contextus) in glossarium addidit ut identificatores RTLD_NOW/RTLD_LAZY (lexicon examinis dlfcn.h, silva/fontes/systema_posix.h) lint latinum transirent. Effectus: probatio_oratio_oraculum rubra (primarium 784 pro pinna 786, et 788 pro 789) - en_ewt-ud-dev/test: 'now' adverbium -> ignotum XLIII + XXXIII, 'lazy' I. Nemo vidit donec frigida_probare suitam oratio in hoc ramo cucurrit. Experimenta (arbor frigida ad 27ef8bc4): contextus="latinus" additum NON sanat (idem 43/33); classis vera (adverbium/adiectivum, contextus anglicus) oraculum sanat SED lint identificatorum verbum ut NOVUM reicit (solum latina aut ignotum-permissum accipit). Conflictus: glossarium uni consumptori (lint identificatorum) et alteri (analysis prosae Anglicae) idem dicit. Remedium ad tempus (Franus, optio a): lemmata remota, 'lazy' et 'now' in copiam toleratam (oratio/probationes/fixa/vocabula/ignota_symbolorum.txt) - lint solum. Remedium verum quaerendum: aut contextus="latinus" permissum ab analysi documentorum Anglicorum vere separet, aut lint verba Anglica classis verae (adverbium etc.) ut nota accipiat.

## Audit (2026-12-15)
verdict: partly done
evidence: The temporary remedy (option a) is in place: oratio/probationes/fixa/vocabula/ignota_symbolorum.txt lines 1126 (lazy) and 1395 (now). Whether the true remedy (contextus separating the permission) was built was not checked.
suggest: rewrite: say the temporary fix is in, keep only the true-remedy question
