<!-- issue 00110 | source: tabularium 01KZQ0AE7GA01G0SSHRK28S45D | written 2026-12-15 -->
# Post-edit hooks: say identical messages in one response once; censor should NAME the culprit

slug: post-edit-hooks-dedupe-and-blame
tabularium id: 01KZQ0AE7GA01G0SSHRK28S45D
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-08-10   last event: 2026-08-10
tags: unci, examen, censor, ergonomia, lint, instrumenta
within: none
blocked by / blocks / follows / relates to: none
signature: Fable 5

## Description
From the session debrief of 2026-08-10 (the Porphyrian-tree arc +
librarium W1; the hooks fired very often).

(1) DEDUPLICATION: three edits of canon.canon in one response produced
three identical STALE messages; the examen hook judges the intermediate
states of a batch of edits (REJECTS what the next edit fixes).
Deduplicating identical messages per response is enough; the
intermediate judging should NOT be removed (it caught a real error
twice: the arity of natura_maiores, the c/canon identifier; it has
proved its worth).

(2) CENSOR: the message 'macro in NAME position' does not name the
offending word; censor.sh then showed the run of someone else's error
(an unused function). Either the word goes in the message, or it should
not fire.

(3) ATTRIBUTION OF DIAGNOSTICS: 'malformed annotation' at stml.h:81 (an
OLD '<tag' comment) was shown as new after my edit; a distinction
'born of this edit' / 'pre-existing, just now seen' would kill the
whole category.

(4) examen.sh on its first run pulls a full link pass (989 files, 93 s);
point judging should be separated from rebuilding the graph.

## Notes
(none)

## Original (Latin)
titulus:

    Unci post-editionem: nuntii identici in responso uno semel dicantur; censor culpam NOMINET

corpus (exactly as stored):

Ex debrief sessionis 2026-08-10 (arcus arboris porphyrianae + librarium W1, unci saepissime icti). (1) DEDUPLICATIO: editiones tres canon.canon in responso uno nuntios STALUS identicos tres pepererunt; examen-uncus statūs medios acervorum iudicat (REICE quod editio proxima solvit) - deduplicatio nuntiorum identicorum per responsum sufficit, iudicium medium NON tollendum (bis vitium verum cepit: aritas natura_maiores, identificator c/canon - pretium suum probavit). (2) CENSOR: nuntius 'macrum in positione NOMINIS' verbum culpae non nominat; censor.sh deinde cursum errorem alienum (functio inutilis) ostendit - aut verbum in nuntio, aut ne accendatur. (3) ATTRIBUTIO DIAGNOSTICORUM: 'annotatio malformata' in stml.h:81 (commentarium '<tag' VETUS) ut novum ostensum post editionem meam - discrimen 'ab hac editione natum' / 'praeexsistens modo visum' categoriam totam occideret. (4) examen.sh primo cursu percursum nexus plenum (989 plagulae, 93s) trahit - iudicium punctuale a refectione graphi separandum.

## Audit (2026-12-15)
verdict: partly done
evidence: (2) done: .claude/hooks/censor-custos.sh:31-37 now passes up
  to ten [CENSURA] rows from silva/censor.sh, and censor.c:369-380
  prints each row with the file, line, column and the offending word
  ('%.*s' of radix->valor). (1), (3), (4) not seen: neither
  .claude/hooks/examen-custos.sh nor iudex_custodum.sh has any
  per-response deduplication or a 'new vs pre-existing' split; the
  examen hook still calls ./silva/examen.sh per file (whether the first
  run still rebuilds the full link graph was not measured).
suggest: rewrite: drop item (2) as done; keep (1) dedupe, (3)
  attribution of pre-existing diagnostics, (4) first-run cost
