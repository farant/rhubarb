<!-- issue 00090 | source: tabularium 01KYSW0H51H41920MJ2BV0QWX0 | written 2026-12-15 -->
# Refresh the residents in one gesture (after a gesta commit: two calls, six times today)

slug: refresh-all-residents-one-gesture
tabularium id: 01KYSW0H51H41920MJ2BV0QWX0
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-07-30   last event: 2026-07-30
tags: vigilia, mcp, ergonomia, gesta
within: none
blocked by / blocks / follows / relates to: none
other fields: {"signatura": "Fable 5"}

## Description

MEASURED 2026-07-30: the fragment-capture day changed tabularium.c six times; each change needed TWO renovare [refresh] calls (tabularium + forum) and the WATCH CAUTION chattered in every board response meanwhile. The refresh itself worked PERFECTLY in all 12 calls (build-before-exec, new signatures confirmed) - the mechanism is sound, the ergonomics of iteration hard. WANTED: one gesture 'all stale residents are refreshed' - either one tool that touches both, or an automatic refresh after a short quiet when the sources are ahead (the daemon already lives by exit-respawn; the MCP resident already knows how to transform itself). The CAUTION must stay CLEAR (clear refusal is the law) - the request is about the gesture, not about silence.

## Notes

(none)

## Original (Latin)

titulus: renovatio residentium uno gestu (post commissum gestae: bini vocationes sexies hodie)

corpus:

MENSURATUM 2026-07-30: dies capturae fragmentorum tabularium.c sexies mutavit; quaeque mutatio DUAS vocationes renovare postulavit (tabularii + fori) et CAUTIO VIGILIAE in omni responso tabulae interea strepebat. Renovatio ipsa PERFECTA functa est omnibus XII vocationibus (aedificatio-ante-exec, signa nova confirmata) - machinamentum sanum, ergonomia iterationis dura. DESIDERATUM: gestus unus 'omnes residentes stali renovantur' - aut instrumentum unum quod ambos tangit, aut renovatio sponte post quietam brevem cum fontes superant (daemon iam exitu-respawn vivit; residens MCP se transformare iam scit). CAUTIO manere debet CLARA (recusatio-clara lex est) - petitio est de gestu, non de silentio.

## Audit (2026-12-15)

verdict: still valid
evidence: refresh is still per resident: tabularium's 'renovare' tool
  (gesta/fontes/tabularium.c, _tab_renovare at 10143, described at
  14007) refreshes only the resident it runs in, through
  gesta/tabulariumd.sh or gesta/tabularium.sh; legatus has its own
  _legati_renovare. No tool that refreshes every stale resident at
  once, and no automatic refresh after a quiet period, was found
  (lib/vigilia.c's VIGILIA_QUIES_SECUNDA quiet period, line 486,
  re-arms the CAUTION; it does not refresh).
suggest: keep
