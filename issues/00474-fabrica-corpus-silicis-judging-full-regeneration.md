<!-- issue 00474 | source: tabularium 01M5E2HJRXG1H84C3XB4WP24HW | written 2026-12-15 -->
# fabrica: judging corpus_silicis regenerates it in full; a heal outside a commit shows no live run

slug: fabrica-corpus-silicis-judging-full-regeneration
tabularium id: 01M5E2HJRXG1H84C3XB4WP24HW
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-21   last event: 2026-10-21
tags: fabrica, mensor, analytica, silex, tempus
relates to (named in a note): 01M4V479Q4AC64MFXRBADJH96E (generators
  regenerate on every full judgment; status not in this chunk)

## Description

fabrica [the build system]: judging corpus_silicis = a whole
regeneration (19 s median, 5 min under load); a heal outside a commit
has no live run.

Measured in quinta 10-20/21 with mensor [the house timing recorder].
Judging build/capsula_corpus_silicis.c regenerates the whole capsula
and compares ('regeneratio differt (lineae differentes: N)'
[regeneration differs (lines differing: N)]). mensor statistica
corpus_silicis: median 18916 ms, max 1007435 ms, n=517. In 20 minutes
quinta judged it 4 times (each sanare -siccum [heal, dry run] and each
commissio [commit] pays it again): two ~25 s, two ~5 min while
quarta's commissio (radix gate) and main's sanare installata ran at the
same time. The heal itself was cheap: 'sanare
build/capsula_corpus_silicis.c' = 4 SANATA [healed] in 92 s, but more
than 10 min of wall time went to the judging stage before it. The dry
run estimated '~121 s' from medians and has no load input. Second gap:
'mensor quaestio currentes' [mensor query: running] showed quarta's
commissio but not a bare 'bin/fabrica sanare' in quinta. A heal outside
commissio opens no live span with a custos [guard], so you can't see
where the wait goes until it finishes (found by hand: ps ->
tools/corpus_infixum.sh). Ideas: judge the capsula by an input
fingerprint (sources + generator) instead of regenerating, or cache the
regeneration so a heal reuses the judge's output; give sanare a live
span; let -siccum report concurrent heavy runs.

## Notes

- 2026-10-21: Same root as 01M4V479Q4AC64MFXRBADJH96E: generators
  regenerate on every full judgment because not all their inputs are
  declared, so memoizing isn't safe yet. Fingerprint-based judging of
  the capsula depends on that being fixed first.

## Original (Latin)

titulus: fabrica: iudicium corpus_silicis = regeneratio tota (19 s mediana, 5 min sub onere); sanare extra commissionem sine cursu vivo

corpus: Measured quinta 10-20/21 with mensor. Judging build/capsula_corpus_silicis.c regenerates the whole capsula and compares ('regeneratio differt (lineae differentes: N)'). mensor statistica corpus_silicis: median 18916 ms, max 1007435 ms, n=517. In 20 minutes quinta judged it 4 times (each sanare -siccum and each commissio pays it again): two ~25 s, two ~5 min while quarta's commissio (radix gate) and main's sanare installata ran at the same time. The heal itself was cheap: 'sanare build/capsula_corpus_silicis.c' = 4 SANATA in 92 s, but more than 10 min of wall time went to the judging stage before it. The dry run estimated '~121 s' from medians and has no load input. Second gap: 'mensor quaestio currentes' showed quarta's commissio but not a bare 'bin/fabrica sanare' in quinta. A heal outside commissio opens no live span with a custos, so you can't see where the wait goes until it finishes (found by hand: ps -> tools/corpus_infixum.sh). Ideas: judge the capsula by an input fingerprint (sources + generator) instead of regenerating, or cache the regeneration so a heal reuses the judge's output; give sanare a live span; let -siccum report concurrent heavy runs.

## Audit (2026-12-15)
verdict: partly done
evidence: aedificatio.stml:459-504 - corpus_silicis is now
  memorabilis="verum" [memoized] with declared vestigia (corpus.symbola.tsv,
  corpus.versio, corpus_silicis.toml, build/nexus.tsv, ...); commit
  dbefcf370 (2026-10-23, 'fabrica: custodia memorabilium') guards
  memoization against undeclared reads, which was the blocker named in
  the note. Commit d2342b125 (2026-10-22): corpus_infixum.sh 37.1 ->
  11.5 s. Not found: whether a bare 'bin/fabrica sanare' now opens a
  live mensor span, or whether -siccum reports concurrent runs.
suggest: rewrite: keep only the live-span and -siccum load gaps, after
  checking them.
