<!-- issue 00124 | source: tabularium 01M08YSVVWVDPTSVQPPR5D51NT | written 2026-12-15 -->
# git reader: named doors (short sha, working-tree status, differre_git internals)

slug: git-reader-named-future-extensions
tabularium id: 01M08YSVVWVDPTSVQPPR5D51NT
kind: wanted (desideratum)
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-08-17   last event: 2026-08-17
tags: git, bibliotheca, lectio, differre
within: none
blocked by / blocks / follows / relates to: none
written by: Fable 5

## Description

From its birthday (rhubarb 4aafde9), in order of value:

(1) REPLACE THE INTERNALS of differre_git.sh - git_massam_per_viam [get blob by path] instead of 'git show' (the face is already stable; differre.c should accept a -git mode, or a new tool);
(2) working-tree status - files computed as git blobs (sha1 over 'blob N\0body') against the HEAD tree - 'git status' without a subprocess, in the form of silex_status;
(3) short sha in ref_resolvere - the idx is sorted, so a binary prefix query is easy; loose objects by directory scan;
(4) commit walk (log) - the parent chain with a path filter;
(5) reading the index (staging);
(6) SHA-256 repositories (now clearly refused).

NEVER: writing objects - silex remains the house VCS; this is a reader.

## Notes

- 2026-08-17: Items (1) and (3) done the same day (rhubarb 0f7ad83): differre got a native -git mode (sides straight from the library; differre_git.sh = a thin alias with the face unchanged - the subprocess internals lived one day); short sha in ref_resolvere (the door lasted ONE invocation - the first real call '2147d9d' got stuck; fanout scan + loose objects, dedup across sources, unique-or-refuse, minimum IV hex, refs win). Remain: (2) working-tree status, (4) commit walk, (5) reading the index, (6) sha256.

## Original (Latin)

### titulus

git lector: ianuae nominatae (sha breve, status arboris laborantis, differre_git viscera)

### corpus

Ex die natali (rhubarb 4aafde9), ordine pretii: (1) VISCERA differre_git.sh substituere - git_massam_per_viam pro 'git show' (facies iam stabilis; differre.c modum -git accipiat aut instrumentum novum); (2) status arboris laborantis - plagulae ut massae git computatae (sha1 super 'blob N\0corpus') contra arborem CAPITIS - 'git status' sine subprocessu, forma silex_status; (3) sha breve in ref_resolvere - idx ordinatum est, quaestio praefixi binaria facilis; laxa via scansionem directorii; (4) ambulatio commissorum (log) - catena parentum cum filtro viae; (5) lectio indicis (staging); (6) repositoria SHA-256 (nunc recusata clare). NUMQUAM: scriptio obiectorum - silex VCS domus manet, hic lector est.

## Audit (2026-12-15)

verdict: partly done
evidence: (1) and (3) done per the ticket's own note (0f7ad83).
  (5) index reading now built: git_indicem_legere in
  include/git.h:224 (versions II/III, IV refused), worklog
  lib/git.worklog.md "2026-10-27 - index reader (fabrica-plan-8 G2)",
  tested in probationes/probatio_git.c:597-863. (4) commit walk:
  no general log-with-path-filter function in include/git.h; only
  git_continet (ancestry, git.h:192, worklog 2026-10-27) and the
  first-parent walk inside differre -historia. (2) working-tree status:
  no function found; git_indicem_legere is called only from tests.
  (6) SHA-256: still refused (lib/git.c:591 "recusatio sha256").
suggest: rewrite (mark 5 done; remaining 2, 4, 6; note git_continet
  and -historia as partial walks)
