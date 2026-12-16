<!-- issue 00078 | source: tabularium 01KYD189N6SS41PGYXH1YYRS82 | written 2026-12-15 -->
# False WATCH CAUTION: the resident reports ITS OWN binary stale when everything is fresh

slug: false-watch-caution-stale-binary
tabularium id: 01KYD189N6SS41PGYXH1YYRS82
kind: wanted
status: apertum (open)
evidence level: reported (the audit of 2026-12-15 could not settle it from the code)
created: 2026-07-25   last event: 2026-08-03
tags: (none; see the end of the description)
within: none
blocked by / blocks / follows / relates to: none

## Description

Found 2026-07-25 (a burndown session, after the patch for 01KYCMQMED).

THE CLASS OF WATCH FALSE POSITIVES IS NOT DEAD - my memory said the opposite ('CAUTION now means a REAL stale binary'), and that nearly led me into a false diagnosis.

MEASUREMENT (all captured at the same moment, EVERY ordering correct):
  source   gesta/fontes/tabularium.c   12:15:45
  binary   gesta/build/tabulariumd     12:16:11   <- NEWER than the source
  manifest tabulariumd.vigilia         12:16:58
  process  23767 started               12:16:58   <- after the build
  -signum on the command line          a6949ae6...
  shasum of the binary now             a6949ae6...   <- THE SAME
  tabularium.c in the manifest         present (line 4)

So: the binary is newer than the source, the process started after the build, and the -signum [signature] on the command line EXACTLY equals the checksum of the running binary. Nothing is stale. Nevertheless every call adds 'CAUTIO VIGILIAE: fontes me superant (gesta/fontes/tabularium.c recentior binario)' [WATCH CAUTION: sources are ahead of me (gesta/fontes/tabularium.c newer than the binary)].

INDEPENDENT PROOF that the binary is NEW: the _datum_temperatum patch was LIVE at that same moment - 'fori res' on a book returned '<OMISSUM: 45144 octeti>' [OMITTED: 45144 bytes], which the old code could not return. So the message is not merely suspect but DEMONSTRABLY false.

'./silva/nexus.sh -renovare' returned 'no change' (the graph perhaps does not follow gesta/fontes), so the watchman's advice does not cure it.

WHY THIS IS MORE THAN A NUISANCE: the same doctrine that governs 01KYBAG1MJ applies here - a repeated false positive teaches people to IGNORE diagnostics, and that habit then hides TRUE diagnostics. The watch is the very tool that guards against stale binaries; if it lies, the guard itself dies. Worse than a tool that stays silent.

SUSPICION (not a conclusion): it is not an mtime comparison but some epoch recorded in the store (_vigiliam_inspicere_epocha in legatus.c has a relative). To find out where 'fontes me superant' is generated and WHAT it actually compares.

Memory has been corrected (MEMORY.md, the watch line).

[The stored body ends with the stray text `</corpus><parameter name="tags">gesta,vigilia,mcp,ergonomia,lint` - the tags were written into the body by mistake when the ticket was created, which is why its tags field is empty. Intended tags: gesta, vigilia, mcp, ergonomia, lint.]

## Notes

- 2026-07-25: A SECOND CONFIRMATION 2026-07-25, under even clearer conditions: after a git commit, after './gesta/tabulariumd.sh -struere' [build], after 'pkill -f tabulariumd' (so a NEW resident started from a NEW binary), the caution appeared again in FOUR calls in a row.

  So neither the commit (which is said to re-arm the watch) nor the build nor a fresh start clears it. The mtime-comparison suspicion gets weaker; something else is being compared.

  Note also: in the same run the 01KYCMQMED patch was LIVE through this very resident (legere sine_campis/res proven in the smoke), so the running binary is demonstrably new while the caution asserts the opposite.
- 2026-07-28: A specimen of verification 2026-07-28 (the CAUTION was TRUE, but the verifier erred): the CAUTION from the forum's acta = the voice of the tabulariumd DAEMON (TCP 8753, binary gesta/build/tabulariumd), but the 'binarium' line in census = the identity of the tabularium MCP RESIDENT (gesta/build/tabularium, a different process, a different binary). I compared the resident's signature against the daemon's binary - wrong on both counts. LAW: before comparing signatures, NAME WHICH resident the CAUTION is complaining about (two processes, two binaries in gesta). A valid verification = ps lstart of the complaining process vs the mtime of ITS OWN binary. The case itself was real: daemon Jul 25, binary Jul 28 08:22; pkill cured it (the new daemon -signum c2ffda03 = disk).
- 2026-08-01: RECEIPT: Again 2026-08-01 (the Books session), IDENTICAL form. Measured at the same moment: source gesta/fontes/tabularium.c 17:58:40, binary gesta/build/tabulariumd 18:00:57 (NEWER than the source), process started 18:01:07 (after the build). Nevertheless 'CAUTIO VIGILIAE: fontes me superant (tabularium.c recentior binario)'.

  Independent proof that the binary is NEW: the link filter (nexus_verbum/nexus_ad, added this very day) answered LIVE through this daemon - 42 chapters of one book; the old code would have ignored the argument.

  To note: today I saw two CAUTIONS in the same session, one TRUE (binary 62555a9e on disk vs 9ce849ed running - renovare cured it correctly) and one FALSE (this one). So the tool does not always lie, which is worse than if it always lied: the discrepancy forces the reader to measure every time, and measurement is the only thing that discriminates.
- 2026-08-03: RECEIPT: Again 2026-08-03 (warm-up after compaction): CAUTION 'tabularium.c recentior binario' when the binary (Aug 1 20:21) is newer than the source (Aug 1 17:58); the running signature = the disk shasum (78b6e6f314ec0b43). Identical form for the third time. The measurement cost me one round of verification.

## Original (Latin)

titulus: CAUTIO VIGILIAE falsa: residens binarium SUUM stalum nuntiat cum omnia recentia sint

corpus:

Inventum 2026-07-25 (sessio burndown, post sarturam 01KYCMQMED).

CLASSIS FALSORUM POSITIVORUM VIGILIAE NON EST MORTUA - memoria mea contrarium dicebat ('CAUTIO nunc REALE binarium stalum significat'), et id me paene in diagnosim falsam duxit.

MENSURA (omnia eodem momento capta, ordo OMNIS rectus):
  fons     gesta/fontes/tabularium.c   12:15:45
  binarium gesta/build/tabulariumd     12:16:11   <- fonte RECENTIUS
  manifestum tabulariumd.vigilia       12:16:58
  processus 23767 ortus                12:16:58   <- post structionem
  -signum in linea mandati             a6949ae6...
  shasum binarii nunc                  a6949ae6...   <- IDEM
  tabularium.c in manifesto            praesens (linea IV)

Ergo: binarium fonte recentius est, processus post structionem ortus est, et signum lineae mandati summam binarii currentis EXACTE aequat. Nihil stalum est. Nihilominus omnis vocatio 'CAUTIO VIGILIAE: fontes me superant (gesta/fontes/tabularium.c recentior binario)' addit.

PROBATIO INDEPENDENS quod binarium NOVUM est: sartura _datum_temperatum eodem momento VIVA erat - 'fori res' in libro '<OMISSUM: 45144 octeti>' reddidit, quod codex vetus reddere non poterat. Ergo nuntius non solum suspectus sed DEMONSTRATE falsus est.

'./silva/nexus.sh -renovare' 'nulla mutatio' reddidit (graphus gesta/fontes fortasse non sequitur), ergo suasio excubitoris eam non sanat.

CUR HOC PLUS QUAM MOLESTIA EST: eadem doctrina quae 01KYBAG1MJ regit hic valet - falsus positivus repetitus docet DIAGNOSTICA IGNORARE, et ea disciplina deinde diagnostica VERA tegit. Vigilia est ipsum instrumentum quod contra binaria stala custodit; si mentitur, custodia ipsa perit. Peius quam instrumentum quod tacet.

SUSPICIO (non conclusio): comparatio mtime non fit, sed epocha aliqua in conditorio commemorata (_vigiliam_inspicere_epocha in legatus.c cognatum habet). Quaerendum ubi 'fontes me superant' generetur et QUID revera comparet.

Memoria correcta est (MEMORY.md linea vigiliae).</corpus>
<parameter name="tags">gesta,vigilia,mcp,ergonomia,lint

## Audit (2026-12-15)

verdict: cannot tell
evidence: the caution text is built in lib/vigilia.c:231 (_figere,
  VIGILIA_FONTES_SUPERANT). vigilia_inspicere (lib/vigilia.c ~360-378)
  fires it when any manifest source's mtime is greater than
  ortus_mtempus, the binary's mtime recorded at vigilia_creare; the
  flag is then sticky. Manifest paths are used as written (relative),
  so they resolve against the process's working directory. With the
  timings in the ticket (source older than binary) this code should
  not fire, so the cause is not visible by reading; the 2026-07-28
  note shows at least one report came from the other process
  (tabulariumd daemon vs the tabularium MCP resident). lib/vigilia.c
  was last changed 2026-12-11 (f072a1761, sub-second file times on
  Windows); no commit naming this ticket was found. Not run.
suggest: keep (rewrite to record that the comparison is
  source-mtime vs binary-mtime-at-start, sticky, with relative
  manifest paths, and that the next step is to reproduce it and name
  which process emitted it)
