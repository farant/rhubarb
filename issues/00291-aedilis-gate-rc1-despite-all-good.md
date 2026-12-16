<!-- issue 00291 | source: tabularium 01M4FAQ24EJ0BSP4NH559CD1ZY | written 2026-12-15 -->
# aedilis gate fails at commit with rc=1 while its log says 'ALL GOOD' - a failure with no visible cause (once, quarta tree)

slug: aedilis-gate-rc1-despite-all-good
tabularium id: 01M4FAQ24EJ0BSP4NH559CD1ZY
kind: question
status: apertum (open)
evidence level: reported (the audit of 2026-12-15 could not settle it from the code)
created: 2026-10-09   last event: 2026-10-14
tags: porta, aedilis, fabrica, commissio, quarta
within: (none)
blocked by / blocks / follows / relates to:
- answered by (respondet-ad, side b): commit: aedilis gate rc=1 with ALL GOOD and an empty error - cause named nowhere; a retry through the saved pass passes (relictum, abandoned - left as a duplicate)

## Description
2026-10-09 03:10Z, rhubarb-quarta, commit herbarium-spec-2 H1:
tempora.tsv 'porta aedilis 209.6 0 1' (ran 0, rc 1), SilvaError
'PORTA AEDILIS: 256, rc=1'; yet the log
build/portae/aedilis.fracta.acta says 'PORTA AEDILIS: 256 probationes,
174s / OMNES BONAE' [256 tests, 174 s / ALL GOOD] and the error output
is empty - the script itself exited through 'exit 0'. Same tree,
unchanged: silva.porta('aedilis') healthy, rc 0 (132 s), then the
retried commit healthy (146.7 s). So the failure is in the wrapper
(fabrica/_porta_per_fabricam), not in the tests; the cause is not seen
in the logs - a gate that does not name its cause. Suspicion: a
post-condition or fabrica's audit (cf. A1 of the same day: 'pass not
saved (input): input missing: bin/manus - audit 1 of 10'). To see:
where rc=1 arises with a healthy log, and why the message does not
carry the cause.

## Notes
- 2026-10-09: The same kind already noted: …MZ92N (tertia 2026-10-08,
  rc=1 with OMNES BONAE, once) and …QCMZV7 (gesta/build/tabularium
  rewritten while the aedilis gate runs -> commit refused, written
  outside the trace). Leading suspicion now: the tabularium resident
  (MCP) rewrites/renews its binary in gesta/build/ while the gate runs -
  here the 'CAUTIO VIGILIAE' [watch warning] and a renew + /mcp
  reconnect happened at almost the same time. Seen three times
  (tertia, quarta) - no longer chance.
- 2026-10-14: HIT AGAIN 2026-10-14 in quarta (commit 312fc0e3, pictor
  radere [scrape]): rc=1, log OMNES BONAE, empty error, verdict
  aedilis.txt not written (old mtime). 'sanare -machina <verdict>'
  after the fact shows nothing (SUMMA 0), iudicare FRESH, the retried
  commit passes with 'transitus servatus' [pass saved]. Cause again
  invisible - silva should name the healing's FRACTUM [broken] line
  (details in …M93F5S, left as a duplicate).

## Original (Latin)
titulus: porta aedilis in commissione rc=1 cum acta 'OMNES BONAE' - fractura sine causa visibili (semel, arbor quarta)

corpus: 2026-10-09 03:10Z, rhubarb-quarta, commissio herbarium-spec-2 H1: tempora.tsv 'porta aedilis 209.6 0 1' (cucurrit 0, rc 1), SilvaError 'PORTA AEDILIS: 256, rc=1'; acta build/portae/aedilis.fracta.acta tamen 'PORTA AEDILIS: 256 probationes, 174s / OMNES BONAE' et erratum vacuum - scriptum ipsum per 'exit 0' exiit. Eadem arbor immutata: silva.porta('aedilis') sana rc 0 (132s), deinde commissio iterata sana (146.7s). Ergo fractura in involucro (fabrica/_porta_per_fabricam), non in probationibus; causa non visa in actis - porta quae causam non nominat. Suspicio: post-condicio aut auditus fabricae (cf. A1 eiusdem diei: 'transitus non servatus (ingressus): ingressus absens: bin/manus - auditus I ex 10'). Videndum: ubi rc=1 nascitur cum acta sana, et cur nuntius causam non fert.

## Audit (2026-12-15)
verdict: cannot tell
evidence: Cannot be settled by reading. pythonica/silva.py
  `_porta_per_fabricam` (line 2372 on) now adds a note from the sanare
  lines for 'transitus non servatus', 'auditus:' and 'AUDITUM
  DISCORS', but does not quote a FRACTUM line of the healing as the
  2026-10-14 note asks. Whether the rc=1 still happens is not visible.
suggest: keep
