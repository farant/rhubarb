<!-- issue 00137 | source: tabularium 01M0NYQGZSF55T8W9R7CHT53XN | written 2026-12-15 -->
# legatus LSP: overlay rows pile up without reclamation - O(k^2) per didChange, 17 GB after 16 days

slug: legatus-lsp-overlay-rows-never-reclaimed
tabularium id: 01M0NYQGZSF55T8W9R7CHT53XN
kind: question (quaestio)
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-08-23   last event: 2026-08-23
tags: legatus, superpositio, xar, perficientia, lsp, silens
within: none
blocked by / blocks / follows / relates to: none
written by: Opus 5 (1M context)

## Description

(The body was written in English in the original; it is given here as written, with Latin identifiers glossed.)

MEASURED, not theorised: `sample` of a 16-day-old legatus [the house LSP/MCP server] LSP (PID 75848, session 75061) caught it spinning at 83.6% CPU / 17 GB RSS, 21.6 hours of CPU burned. 3691 of 3975 samples in ONE call path.

Hot stack:
  _didchange_tractare -> _contextum_reaedificare -> _analysare_et_publicare
    -> _ordines_plagulae_necare        (1964 samples)
         -> xar_obtinere -> xar_locare -> computare_magnitudinem_segmenti  (1835 of those)

The parse is innocent: praeparator_analysare / silva_c89_parsare_cum_contextu is only 246 samples (6%). The pathology is bookkeeping.

MECHANISM (officina/instrumenta/legatus.c:936): _ordines_plagulae_necare [kill the file's rows] walks the WHOLE of l->omnes_ordines [all rows] and only sets (*ordo)->mortuus = VERUM [dead = true]. Nothing is ever removed. Its caller (_contextum_reaedificare, line 1443) then calls nexus_ordines_fundere, which APPENDS a fresh overlay for that file. So per didChange: append N, then scan the entire accumulated array to tombstone the previous N. After k edits the array is ~k*N entries and every keystroke walks all of it -> O(k^2 * N) time, O(k * N) memory.

CONSTANT IS WORSE THAN IT LOOKS: 1835/1964 of the scan's samples are inside xar_obtinere -> xar_locare -> computare_magnitudinem_segmenti. The xar is SEGMENTED, so indexing is not O(1) - it walks segments. The scan is dominated by the cost of *finding* each element, not by the memcmp that is the point of the loop.

WHY IT NEVER HEALS: the only reclamation path is _indicem_renovare (line ~965), which destroys piscina_indicis [the index pool] wholesale and re-loads. It fires only when build/nexus.tsv mtime changes - i.e. after the post-commit hook. A long session that edits heavily WITHOUT committing never reclaims. That is exactly the shape of a multi-day silva session.

WHY IT WAS INVISIBLE: no gate watches resident size or per-request latency. The LSP degrades continuously with no cliff and no clamour - it just gets slower for days. Fran noticed the machine, not the tool. This is a SILENT GATE = DEAD GATE instance: the failure mode had no observer.

FIX DIRECTIONS (not chosen):
- compact omnes_ordines when the tombstone fraction crosses a threshold (cheapest; keeps the array flat)
- index ordines by via [path] so necatio [killing] is a bucket walk, not a full scan (kills the O(k) per edit)
- have _superpositio_recipere replace in place rather than append+tombstone
- independent of the above: a resident-size/latency clamour so the NEXT such drift announces itself instead of being found by `sample` 16 days later

DIAGNOSTIC RECIPE that cracked it (reusable): `sample <pid> 5 -f out` then read the Call graph. Cost ~5s, gave the exact function and the exact ratio. Worth reaching for before any theorising about a hung house tool.

Also observed while triaging: killing the LSP with SIGTERM did NOT trigger the plugin's restartOnCrash (.lsp.json says restartOnCrash true, maxRestarts 5). Unverified whether that is maxRestarts exhaustion, clean-exit-is-not-crash, or lazy spawn. Separate small question.

Anchored to: symbols _ordines_plagulae_necare, _contextum_reaedificare, _indicem_renovare; path officina/instrumenta/legatus.c.

## Notes

- 2026-08-23: CORRECTION + two findings I missed at first.
  
  1. COMPLEXITY of xar_obtinere. I said before "the xar is segmented, so indexing walks segments" - which sounds linear. Read lib/xar.c:244: segments DOUBLE and xar_locare finds them by a shift loop, so xar_obtinere is O(log n) per access. The scan is therefore O(n log n), the total O(k^2 log k). The direction was right (indexing dominates), the number wrong. It matters because the choice of fix depends on it.
  
  2. A SECOND COST, missed before. Dead rows are NEVER unlinked from the index_titulorum [title index] chains - only marked. So _ordines_tituli returns a chain that grows every time ANY file carrying the same title is edited, and every hover/definition/references walks the corpses to skip them. QUERIES slowed too, not only the rebuild. Compacting omnes_ordines alone would NOT fix this. Any real fix must touch the chains.
  
  3. ROOT CAUSE properly speaking. Rows are allocated from piscina_indicis - an ARENA. An arena cannot free single objects, so tombstoning was the only open path: the `mortuus` discipline is HONEST and is tested at ~XX (20) read sites, which is why the symptom was slowness and never wrong answers. The error is one level higher: TWO LIFETIMES SHARE ONE ARENA. The base index (from nexus.tsv) lives until the next commit; the overlay is reborn on every keystroke. Both allocate from piscina_indicis, so the arena can only be freed at the LONGER lifetime, and the short half piles up meanwhile.
  
  PROPOSED FIX (subtractive): sort rows into buckets by path - `TabulaDispersa* ordines_per_viam` (path -> Xar<LegatusOrdo*>) - and UNLINK instead of tombstoning. On re-analysis: look up this file's bucket, unlink each row from its title chain, empty the bucket, pour in the new overlay. It kills both costs at once AND REMOVES code: `omnes_ordines` and the `mortuus` field become superfluous along with all ~XX (20) dead-checks. The per-edit cost falls from O(k^2 log k) to O(rows in this file).
  
  Memory is still not reclaimed (arena garbage) but that is the slow leak that _indicem_renovare clears at commit. If memory must also be fixed: an overlay pool PER DOCUMENT in LegatusDocumentum - editing a file destroys and recreates only its arena, memory bounded by (open documents x rows per document) instead of session length. It does require an unlink step, though, otherwise chain pointers dangle into the freed arena. To be deferred until the first fix has been measured.
  
  SCRUPLE: `nomina_indicis` (distinct titles, workspaceSymbol) at first glance adds and never removes. Unlinking makes it subtly wrong; the "live title" helper (~line 5751) currently masks the issue. To be decided deliberately, not taken over by inheritance.
  
  Still, a clamour matters more than either fix: nothing watches the resident row count or request latency, which is the only reason this ran for XVI (16) days.

## Original (Latin)

### titulus

legatus LSP: superpositio ordinum sine reclamatione - O(k^2) per didChange, 17G post XVI dies

### corpus

MEASURED, not theorised: `sample` of a 16-day-old legatus LSP (PID 75848, session 75061) caught it spinning at 83.6% CPU / 17 GB RSS, 21.6 hours of CPU burned. 3691 of 3975 samples in ONE call path.

Hot stack:
  _didchange_tractare -> _contextum_reaedificare -> _analysare_et_publicare
    -> _ordines_plagulae_necare        (1964 samples)
         -> xar_obtinere -> xar_locare -> computare_magnitudinem_segmenti  (1835 of those)

The parse is innocent: praeparator_analysare / silva_c89_parsare_cum_contextu is only 246 samples (6%). The pathology is bookkeeping.

MECHANISM (officina/instrumenta/legatus.c:936):
_ordines_plagulae_necare walks the WHOLE of l->omnes_ordines and only sets (*ordo)->mortuus = VERUM. Nothing is ever removed. Its caller (_contextum_reaedificare, line 1443) then calls nexus_ordines_fundere, which APPENDS a fresh overlay for that file. So per didChange: append N, then scan the entire accumulated array to tombstone the previous N. After k edits the array is ~k*N entries and every keystroke walks all of it -> O(k^2 * N) time, O(k * N) memory.

CONSTANT IS WORSE THAN IT LOOKS: 1835/1964 of the scan's samples are inside xar_obtinere -> xar_locare -> computare_magnitudinem_segmenti. The xar is SEGMENTED, so indexing is not O(1) - it walks segments. The scan is dominated by the cost of *finding* each element, not by the memcmp that is the point of the loop.

WHY IT NEVER HEALS: the only reclamation path is _indicem_renovare (line ~965), which destroys piscina_indicis wholesale and re-onerates. It fires only when build/nexus.tsv mtime changes - i.e. after the post-commit hook. A long session that edits heavily WITHOUT committing never reclaims. That is exactly the shape of a multi-day silva session.

WHY IT WAS INVISIBLE: no gate watches resident size or per-request latency. The LSP degrades continuously with no cliff and no clamour - it just gets slower for days. Fran noticed the machine, not the tool. This is a SILENT GATE = DEAD GATE instance: the failure mode had no observer.

FIX DIRECTIONS (not chosen):
- compact omnes_ordines when the tombstone fraction crosses a threshold (cheapest; keeps the array flat)
- index ordines by via so necatio is a bucket walk, not a full scan (kills the O(k) per edit)
- have _superpositio_recipere replace in place rather than append+tombstone
- independent of the above: a resident-size/latency clamour so the NEXT such drift announces itself instead of being found by `sample` 16 days later

DIAGNOSTIC RECIPE that cracked it (reusable): `sample <pid> 5 -f out` then read the Call graph. Cost ~5s, gave the exact function and the exact ratio. Worth reaching for before any theorising about a hung house tool.

Also observed while triaging: killing the LSP with SIGTERM did NOT trigger the plugin's restartOnCrash (.lsp.json says restartOnCrash true, maxRestarts 5). Unverified whether that is maxRestarts exhaustion, clean-exit-is-not-crash, or lazy spawn. Separate small question.

## Audit (2026-12-15)

verdict: still valid
evidence: officina/instrumenta/legatus.c:1000-1021 _ordines_plagulae_necare
  still walks all of l->omnes_ordines with xar_obtinere and only sets
  (*ordo)->mortuus = VERUM; called at 1088 and 1547, where
  nexus_ordines_fundere then appends the new overlay. No
  ordines_per_viam bucket exists in the code; `mortuus` still appears
  26 times. officina/instrumenta/legatus.worklog.md:975 says "FIX SHAPE
  (recorded, not applied - see 01M0NYQGZSF55T8W9R7CHT53XN)", and the
  later worklog sections (2026-09-24, 2026-09-25) are about other
  work. No resident-size or latency alarm for the row count found
  (the existing "vigilia" at 163/1522 is about a stale binary). The
  restartOnCrash side question was not checked. Not run.
suggest: keep (a real defect; could be filed as an issue)
