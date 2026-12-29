# git worklog

## 2026-08-17 — natus: lector repositorii git (lectio sola)

Born same-day as the differre arc that motivated it ("query git
changes from C"). ~1,100 lines, first-compile first-run green
against the REAL rhubarb .git (4 packs, 5,117 loose objects,
HEAD~40 delta chains). Notes worth keeping:

**Self-verifying reads.** A pure reader never needs SHA-1 — until
you make verification the point: git_obiectum_legere recomputes
"genus mensura\0corpus" SHA-1 on EVERY read (loose and
pack-assembled) and compares to the requested sha. This (a) makes
corruption loud, (b) turns every probatio transit into a SHA-1
test against real objects, (c) is why the interior _sha1 isn't
dead code. The poisoned-CRC lesson (imago stack) applied at birth.

**flatura carried the day.** Zlib = 2-byte header check +
flatura_inflare (raw RFC 1951) + adler32 trailer (verified for
loose objects; UNVERIFIABLE for pack entries — compressed length
unknown, trailer unlocatable; the sha verification covers it).
flatura's bit reader stops at the final DEFLATE block, so trailing
pack bytes are never read — measured, this is what makes
per-object windows work.

**Pack windows, not pack loads.** Packs run to 78MB; idx files are
tiny (≤171KB) and load whole at aperire. Objects read via
fseek/fread windows starting 64KB, ×4 growth on
FLATURA_STATUS_INCOMPLETUS. OFS_DELTA recursion by offset within
the pack; REF_DELTA recurses through general lookup (may hop
loose/pack). Depth cap 64.

**Gotchas met:**
- OFS_DELTA negative-offset varint has the +1-per-continuation
  encoding (negativum = ((negativum+1)<<7) | bits) — NOT the plain
  size varint; classic first-implementation trap, written from
  memory of the spec and verified by the deep-history tests.
- idx v2 large-offset table (MSB set in the 32-bit offset) —
  implemented though rhubarb's packs don't need it yet; the format
  demands it for >2GB packs.
- commit parse must skip continuation lines (leading space —
  gpgsig); message = everything after the first empty line.
- Annotated tags peel via "object <sha>" lines (_ad_commissum_
  pellere, cap 8) — refs may point at signa, not commissa.

**Deliberate scope cuts (doors, not gaps):** short-sha resolution
(easy once wanted: idx is sorted — prefix binary search), ^ and
ranges in rev-parse, worktree status, log-walk helpers, index/
staging reads, SHA-256 repos (refused loudly at aperire).

**Test strategy:** no fixture repo — the live repository IS the
fixture (suite runs from root), and the external oracle is
byte-comparison against the worktree file (latina.h — chosen
because it never changes). Deep-history reads exercise packs and
deltas naturally.

## 2026-08-17 (later) — sha breve + differre goes native

The short-sha door lasted exactly one invocation: the FIRST real
differre -git call pasted `2147d9d` (humans paste short shas; the
subprocess wrapper had hidden this by letting git resolve them).
Implemented as last-resort fallback in ref_resolvere (refs beat
prefixes): pack idx fanout-bucket scan + loose two-char-dir scan,
cross-source dedup (same object loose AND packed is one candidate,
not ambiguity), unique-or-refuse, minimum 4 hex.

differre gained `-git <via> [ref_vetus] [ref_novum]` (native
library sides, worktree default for the new side, absent-at-ref =
empty side); differre_git.sh is now a two-line alias with the same
face — the subprocess guts lived one day, as planned.

## 2026-08-18 — git_arbores_differre (differentia arborum)

The recursive tree-vs-tree diff, the sigillum-screen pattern one
level up: entry shas are compared BEFORE any content is read, so
an unchanged subtree costs one string compare no matter how many
thousand files live under it. Only changed paths ever open blobs.

Design decisions:
- Hash-join by entry name per level (tabula_dispersa, ordinal
  cells — Xar is segmented, no cross-element arithmetic), NOT a
  sorted merge-join: git's tree ordering treats directories as
  name+"/" ("foo.bar" sorts before directory "foo"), and a
  merge-join replicating that quirk is a bug farm. The join is
  order-blind; determinism comes from one xar_ordinare
  (chorda_comparare) over the finished list.
- Mode-only change (same sha, 100644<->100755) = MUTATA row with
  equal shas — honest, and downstream unit-diff naturally reports
  zero pairs.
- Type flip (blob<->tree, same name) = REMOTA of the whole old
  side + ADDITA of the whole new side. No "modified" lie.
- Gitlinks (mode 160000, submodules) fall out as blob-shaped rows;
  shas compare fine, content reads would refuse (not a MASSA).
  Rhubarb has no submodules; noted, not handled specially.

Oracle: frozen history. 4aafde9 (this library's own birth commit)
vs parent d4a89dd, expectations transcribed from
`git show --name-status`: 1 M + 4 A in chorda_comparare order,
plus tree-vs-itself = empty and the reversed direction flipping
ADDITA<->REMOTA. First run green.

## 2026-08-18 — git_sha_per_viam (cribrum sine contento)

The stage-1 screen historia needed: walk the tree by path, return
the entry's sha + est_arbor, never open the blob. "Did this file
change between commits?" is now two tree walks and a strcmp.
git_massam_per_viam refactored into a thin wrapper over it
(sha_per_viam → obiectum_legere → MASSA check); the existing
byte-oracle test (latina.h == disk) was the refactor gate and
stayed green. Directory answers VERUM with est_arbor set — the
caller decides; massam treats it as not-found, preserving the old
contract exactly.

Test note: no transcribed blob-sha pin needed. sha_per_viam →
obiectum_legere(sha) is self-proving: obiectum_legere recomputes
the sha of what it reads, so a wrong sha from the walk either
fails the lookup or the content mismatches disk. The chain IS the
oracle.

## 2026-09-24 — probatio_git: oracle is `git show HEAD:…`, not the disk

The byte oracle for `git_massam_per_viam(HEAD, "include/latina.h")` was
the working-tree file, justified in the test header by "latina.h never
changes". The first commit that changed latina.h (a one-line description
comment) was refused by its own pre-commit gate: the gate runs BEFORE the
commit, so the disk is by definition ahead of HEAD for every file being
committed. The comment had predicted it would "cry honestly" — it did,
but crying made latina.h uncommittable. The oracle is now the git CLI
(`processus_exsequi` of `git show HEAD:include/latina.h`): still external
to the library under test, and independent of the working tree. Plant: the
library returning the blob one byte short → both byte assertions red.
(Postscript, same day: the latina.h description line itself was then
dropped from the commit — silva embeds a generated copy of latina.h,
`silva/fontes/silva_latina_datum.c`, pinned byte-equal to the disk by
probatio_silva_contextus, so any latina.h edit means regenerating that
copy inside frozen silva. The oracle fix above stands on its own.)

## 2026-09-25 — the latina.h description line landed (silva-migratio T18)

The line dropped on 09-24 is in: `/* latina.h - Verba clavis C89 Latine
reddita (lexicon domus) */`. silva's embedded copy and the silva,
officina and tessera amalgams regenerated together; the oracle's pinned
side now transplants today's latina (materia/instrumenta/
oraculum_silvae.worklog.md). probatio_git's `git show HEAD:` oracle
from 09-24 is what let the commit through its own gate.

## 2026-10-27 - index reader (fabrica-plan-8 G2)

`git_indicem_legere` reads `<via_git>/index` - in a worktree that is the
worktree's OWN gitdir (G1's split, already in place since 059fe759), so
fabrica gets the tracked set of the tree it is judging without running
`git ls-files`. Versions 2 and 3 only: v3 adds two flag bytes when bit
0x4000 is set (`git add -N`); v4 prefix-compresses paths and is REFUSED
(NIHIL) rather than half-understood. The SHA-1 trailer is verified with
the file's own `_sha1`; entry size = (path offset + length + 8) & ~7;
extensions (TREE, REUC, ...) are skipped but their sizes are bounds-
checked. Absent index (fresh repository) = empty list, not NIHIL.

Oracle: `git ls-files -s -z` over the real index (12.5k entries in
quinta), every "<mode> <sha> <stage>\t<path>" equal and in order - plus
hand-built indexes (v2 fields, v3 extended entry followed by a normal
one, stages 1-3, TREE extension, refusals: v4, bad trailer, count past
the body, wrong signature; a synthetic worktree whose gitdir index is
read). Plants: trailer check skipped, v4 accepted, v3 extra bytes not
skipped - each red at its own assertion.

## 2026-10-27 - ancestry (budget B9)

`git_continet(repo, posterius, prius, piscina, &continet)`: is `prius` in
`posterius`'s history (same commit or an ancestor through ANY parent) - the
question `git merge-base --is-ancestor prius posterius` answers. Breadth-
first over parents with a visited set; a commit older than `prius`'s
committer time minus one day is not expanded, so a "no" does not walk the
whole history (limit: clocks skewed by more than a day). An unreadable
commit (unknown sha, broken history) returns FALSUM - an error, never a
quiet "not contained". Used by mensor's intervention cohorts: a run belongs
to "after intervention k" exactly when its commit contains k's commit,
which is fair across worktrees in a way timestamps are not.

Test: 36 ordered pairs from real history (latest merge, both its parents, a
deeper second-parent ancestor, an older first-parent commit, HEAD) against
`git merge-base --is-ancestor` itself; unknown sha -> FALSUM. Plants: only
the first parent followed; unreadable treated as "no" - each red.

## 2026-12-29 - ancestry walk gives its memory back

`probatio_git` was about to cross the 256 MiB section limit of credo, and
grew with every commit of the project. Cause: `git_continet` read every
commit into the CALLER's arena and kept it. A packed object costs at least
its 64 KB read window plus the copies made for the sha check, and the test
asks about 36 pairs in one section.

Now the walk has two arenas of its own: `lectio` is emptied after every
commit (only the time and the parents' ids are copied out), `ambulatio`
holds the ids seen. Both are destroyed on return. The same commits are
visited in the same order. `git_obiectum_legere` also builds the loose
object's path in the caller's arena, not in the repository's, which never
shrinks. The test checks for each of the 36 pairs that neither arena grew.

## 2026-12-29 - borrowed objects (alternates) and missing objects

A clone made with `--shared` or `--reference` has few or no objects of
its own; `objects/info/alternates` names the object folders it borrows
from. The library did not read that file, so every lookup failed, and
because "path not in this commit" and "object unreadable" are the same
FALSUM, `differre -git` reported whole files as ADDITA instead of an
error (issue 00156; seen in the pythonica snapshot in 09-02 and again in
two fresh clones today).

Now `GitRepositorium.loci` lists all object folders, the repository's own
first, then alternates, followed through chains. A folder is added only
once, so a circle ends. Packs, loose objects and short names all go over
`loci`. Relative lines are relative to the object folder they stand in;
`#` lines are comments. Not done: quoted lines ("..." with escapes) are
not unquoted, and the environment variable
GIT_ALTERNATE_OBJECT_DIRECTORIES is ignored; objects from there are then
missing, which is now said aloud:

`repositorium->deficit` becomes VERUM, and `sha_deficiens` holds the
first id, as soon as any object asked for cannot be read (absent or
corrupt). It stays set. A caller to whom "not in this commit" and "I
could not look" are different answers asks it after reading; `differre`
does in all its git modes and ends with 2. A submodule's commit counts
as missing if someone asks for its content.

Test: two synthetic repositories that borrow from the real one, by an
absolute path and by a relative chain that is also a circle, plus a loose
object in one of them; two broken ones that must set `deficit`. Plants,
each red: loose objects only from the own folder, chain not followed,
`deficit` never set.
