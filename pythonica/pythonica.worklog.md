# pythonica — worklog

## 2026-09-01/02 — birth: the Python face for structural edits

Why: my edit scripts (python heredocs, literal anchors, immediate
writes) failed three times in one day when formatting moved text, once
pinned a defect from an unfixed binary, and twice committed on a red
gate because the harness shell ignores `set -e` and I misread
`pipestatus`. Fran's read: MCP edit tools are not reached for, scripts
are the reflex, so the primitives went into a Python module over the
house CLIs. Stdlib only, dev-time only, C stays the truth.

What exists (`silva.py`, gate `probare.sh` = 90 assertions):
- `extenta`, `corpus` by name (functions AND types with bodies; the
  formatter's root walk now descends taken conditional arms, so a guard
  after an include or a platform `#ifdef` no longer hides names).
- `Editio`: in-memory edits, ONE write in `applicare`, which is the gate
  point: stale-read guard (disk ≠ what was read → refused), whole-file
  format, examen, differre against the pre-edit text; `Fructus` result;
  `strictum` reverts on REICE. Anchors are TOKEN SEQUENCES by default
  (whitespace anywhere irrelevant, literals exact); `substituere`,
  `inserere_post/ante`, `membrum_addere`, `replace_selecta` (structural
  sub-function anchors via selecta).
- `Refactio`: multi-file transaction, guard on all before any write,
  judge after all; `prototypum_synchronizare` (definition head →
  prototype) — the signature change end to end.
- Judgments: `examen`, `lint`, `forma_delta`, `verdictum`,
  `differre(a, b)` with `-verdictum`, `differre_git`.
- Legati bridge (private legatus over stdio JSON-RPC, ~1.5 s):
  `vocantes`, `vocata`, `inclusiones`, `caput`, `symbolum`,
  `diagnostica`; `usus` (nexus), `renominare` (plan/apply).
- Gates: `PORTAE` table with "it ran" markers; `porta`, `commissio`
  (all gates green or nothing committed; Fran's staging files refused),
  `planta` (plant → must be red and not a build error → revert in
  finally → must be green).
- Umbra: `porta_umbra` runs a gate detached and writes a receipt bound
  to a tree hash (HEAD + tracked diff + untracked files); `exspectare`,
  `portae_pendentes` (orientation after compaction), and `commissio`
  accepts receipt paths — refused if the tree changed since the run.

Lessons: `set -e` and `pipestatus` are not gates here; a plant that
breaks the BUILD proves nothing; a pin generated from the
implementation proves nothing until seen red; `git add <dir>` sweeps
`__pycache__`. Next (desideratum): snapshot-bound umbra (`git stash
create` + temporary worktree) so editing may continue while a suite
runs; LSP format-on-save for Fran.

## 2026-09-02 — the umbra meets the real suite

First receipt-backed full root run: the suite finished green and the
worker died silently. `subprocess.run(text=True)` decodes strictly and
one test (`probatio_eventus_inspector`) prints raw bytes; the
UnicodeDecodeError killed the detached worker after the 3.5-minute run,
no receipt, `.pendens` forever, `exspectare` timed out at 600 s. Three
fixes, each seen red first: `errors='replace'` on every gate output; a
crashed worker now writes a FRACTA receipt with the traceback in
`.acta`; `.pendens` carries the worker PID so `portae_pendentes`
reports 'mortua' and `exspectare` raises at once instead of waiting.
Later the same day `commissio` refused a `git mv` commit because the
old paths no longer exist — it now accepts paths whose deletion is
staged (pass the new paths). Two doctrine notes: the receipt hashes
tracked diffs, and the ledger file is tracked, so file ledger notes
AFTER the commit, never between launch and commit; and `substituere`
gained `genus=` for types.

## 2026-09-02 (later) — what a day of use asked for

Eleven commits and seven shadow receipts in one day, all through the
module. Three gaps it kept exposing, now closed: (1) plain-text files
(runner scripts, the mensor page, markdown) had no Editio, so I wrote
the same count-and-replace helper six times — `Textus` is that helper
with the stale-read guard and all-or-nothing write; (2) the
wait-for-receipt / commit / print-breakdown script was retyped five
times — `commissio_umbra` runs shadow gates one after another (so
suite timings stay honest) and commits against all receipts; (3) the
sqlite reader for the measurement volume — `mensurae` and
`compendium_mensurae`, checked against the real store. Also: a comment
is one anchor token, so tabs or reflowed lines inside it broke exact
matching once; comments now compare whitespace-collapsed. Fran's
longer answer is a trivia-tolerant plain-text/markdown parser next to
the sententiae outline parser, so prose gets structural anchors the
way C has them; not started.

## 2026-09-02 (night) — what the optimization day asked for

Ten shadow-gated commits through commissio_umbra, no half-writes.
Every refusal was an anchor of mine, three of them the same shape:
a block containing comments anchored without them. `replace_inter`
(two short anchors, everything between replaced) is that fallback
made a primitive, for Editio and Textus. The receipt no longer hashes
Fran's staging files (VETITAE) — the tabularium journal is tracked and
every note voided a running gate. `metiri` is the min-of-7 computus
measurement; commissio_umbra reads a suite's wall time from the mensor
session when the runner prints no total; a name refusal now says
whether the name is present as another genus or only as a call.
Still open: the snapshot-bound shadow (edit while gates run) and a
Refactio hook for "write, regenerate, judge".

## 2026-09-02 (late) — a red gate names what went red

The credo NIHIL PROBATUM landing (0c784412) turned the root gate red
for three tests, and the exception said only "porta umbrae radix non
sana: Tests Passed:" — the marker text and the last 1500 characters of
a 4.8 MB output. Three rounds of grep over the receipt's `.acta` to
learn the three names and that each had passed every assertion. The
information was in a file the module had already written. Now:
`fracturae(acta, porta)` reads the failed tests out of a gate's output
by the runner's own shape (root: `Testing: X` … `✗ TEST FAILED: X`;
every sub-suite: `=== X ===` … `FRACTAE: X Y`; anything else: the
whole gate as one fracture) and keeps for each the diagnostic lines of
ITS OWN output — FRACTA/Speratus/Receptus/Totalis/Conditio — not the
tail of the run. `Porta.fracturae` carries them (default None, so the
fake gates in the tests still construct positionally); the umbra
worker writes them into the receipt; `receptum_relatio(via)` reads
them back days later; `commissio` and `commissio_umbra` put them in
the exception instead of the tail; `planta` prints and returns
"fractae: X (Conditio: NIHIL PROBATUM)" so the red testimony survives
the green rerun that overwrites its log. Tests: synthetic root and
sub-suite outputs, then a REAL red gate — a shell script that emits a
canned root run and exits 1, registered through
`PYTHONICA_PORTAE_FICTAE` (JSON in the environment) so the umbra
worker, a separate process with its own PORTAE, sees the same fake.
Proof on the live runner: plant the early return in probatio_credo,
`planta` printed "fractae: probatio_credo (Conditio: NIHIL PROBATUM)"
from the real colored output. Small API note found the same night:
`Refactio.applicare()` returns a list of Fructus, not one.

## 2026-09-02 (later still) — run one test the way the runner does

Profiling the slow silva tests by hand cost two false starts: the
binaries live in different places per suite (root builds into
/tmp/<name>, the sub-suites into <suite>/build), every runner starts
the test from the repo root, and the sub-suite tests find the root
through RHUBARB_RADIX with a fallback of ".." that only works from
inside silva/ — launched bare from the root they print "corpus non
apertum" and exit 1, which looks like a real failure. Then the
sampler: sample.sh only wraps computus, so the profile was `sample
<pid>` plus awk over the call tree, three times. `probatio_currere`
folds all of it: name → suite by source file → binary path → launch
from the root with the environment → Cursus(rc, seconds, output,
fracturae, profilum). `secunda>0` samples the live process after a
grace period and returns the leaf table; `cursus_textus` prints
assertions/failures/condition, the fractures, and the profile.
`aedificare=True` builds through the suite's own runner with the name
as filter (which also runs it once — accepted). A path instead of a
name runs any executable the same way, which is what the tests use
for the red and the sleeping cases. Live check: canon_corpus through
the launcher, sampled 8 s — 26% blocked read, 24% xar accessors — the
same table I built by hand earlier tonight, in one call. Also
`Refactio.applicare` now returns `FructusOmnes`, a list with `.sana`,
so the multi-file assertion reads like the single-file one.

## 2026-09-02 (last stretch) — the profile and the oracle become calls

Four rough edges from the performance evening, all mine to hit
again otherwise. (1) The launcher returned a leaf table, but every
conclusion came from two scratch scripts: an inclusive table with
recursion collapsed and the call paths into a function. The first
inclusive table I built summed every recursion level and inflated
the recursive walkers seven-fold; that mistake is now impossible,
because `profilum_inclusivum` counts a function only where it is not
already on its own stack, and `profilum_viae` compresses recursive
runs to `fn×k` and counts the target once, at the top. Checked
against the saved canon sample: identical numbers and paths to the
hand version. (2) Byte identity was proven three times by shell
loops: snapshot per file, change, compare. `imago_capere` /
`imago_conferre` / `imago_differentia` are that loop with a manifest
(command, files, HEAD), return codes compared too, and named lists
of same / changed / missing / new. Checked on the real thing: 156
aedilis closures captured and re-compared, 156 identical. (3) Anchor
refusals now list the line of each match, so a doubled anchor is
lengthened without a grep. (4) `replace_inter` had eaten its anchors
despite its name and cost one rebuild; it now keeps them, `inclusae=
True` restores the old shape, and the end anchor is searched only
after the start anchor ends (it used to be able to match inside it).
The tests that pinned the old behavior were rewritten, and the first
two rewrites were wrong about the fixture, not about the code — the
line-numbered refusal and the returned text made that a one-look fix.

## 2026-09-02 (last) — the shadow gate binds to a snapshot

The receipt used to hash the whole live tree at launch, so any edit
while a gate ran made it stale: six gates tonight, twenty idle
minutes. Now `porta_umbra` captures the working state as a git tree
(temporary index copied from the real one, `add -A`, `write-tree`;
staging files included, a snapshot is not a commit), materializes it
as a local clone with no checkout under ~/.rhubarb/umbrae (objects
hardlinked, HEAD = the real HEAD, `read-tree --reset -u` of the
snapshot tree, then the ignored build products cloned copy-on-write —
bin, build, silva/build, book_assets: 2 GB apparent, nothing real),
and runs the gate there. Measured: capture 0.08 s, clone plus apply
2.9 s, build products 0.8 s. Why a clone and not a git worktree: a
worktree's `.git` is a pointer file, and the house git library opens
`.git/HEAD` as a path, so the mensor would have silently stopped
recording; the clone has a real `.git` and `bin/mensor sessio` works
inside it. And why a local clone, not a shared one: the first gate
run in a shared clone went red on one assertion — the differ, which
reads HEAD through the house git library, saw an empty HEAD because
the library does not follow git's alternates file, and reported
lib/piscina.c as entirely added. Hardlinked objects cost nothing
and the library reads them. The receipt's seal is the snapshot tree; `commissio` now
verifies per file — each path it commits must equal its blob in that
tree, and HEAD must equal the base — instead of the whole tree, so
edits to anything not being committed no longer matter. Old mode
kept behind `photographica=False`. `receptum_delere` removes the
clone; a failed receipt keeps its clone for inspection until deleted.
Proof of the property: this commit's own pythonica gate ran in a
clone while an untracked file was created in the live tree, and the
commit went through; the same file offered for commit is refused with
the reason named.

Addendum (same night): two guards after walking the mechanism with
Fran. Every name that becomes a path segment — gate, filter, snapshot,
byte-oracle image — is now refused unless it is a single plain
segment, before anything is written or removed; the recursive delete
already could not leave its two roots, but a name with a slash could
have landed inside them somewhere unintended. And clones can be
orphaned when a failed receipt is forgotten: the pending marker now
carries the clone path on its second line, `umbrae_orphanae` lists
clones no receipt or pending gate names, `umbrae_purgare` removes
them, and `portae_pendentes` shows them so a post-compaction glance
sees the cost. The first gate run of that sweep deleted the clone it
was running in: inside the clone the sweep test saw only the clone's
own receipt directory, not the live repository's pending marker, so
the real clone looked orphaned. Two consequences: every clone now
carries `.umbra.pid` (launcher's pid at materialization, the worker's
after spawn) and the sweep never removes a clone whose process is
alive, which holds from any context; and the sweep test runs against
temporary umbrae and receipt directories, never the real ones. The
pending listing also judged snapshot receipts by the live seal and
called every one of them stale; it now compares the base commit. Named but not done: the root runner still compiles
test binaries to /tmp/<name>, a fixed shared path that a clone gate
and a manual run could collide on — same class as the aedilis temp
file, fix when the runner is next touched.

## 2026-09-03 — umbra: tempora plagularum tractarum speculata

The first root gate run in a shadow clone after B1.1 (md) went red on
two natura tests that never touch STML: `probatio_natura_canones` and
`probatio_natura_glossae`, both at their "binary older than a source"
guard, naming `tools/natura_canones.c` / `tools/natura_glossae.c` as
newer than `bin/natura_*`. Mechanism, measured: `git read-tree -u`
stamps every tracked file with the checkout time, while
`_clonare_ignorata` copies bin/ and build/ with `cp -c` (clonefile),
which PRESERVES mtimes (`touch -t 2020… a; cp -c a b; stat` → equal).
So in the clone every source is newer than every binary — the mtime
order is inverted and any mtime-ordered guard lies red. Fix:
`_tempora_speculari(ad, arbor)` after cloning — walk `git ls-tree -r`
of the snapshot and `os.utime` each clone file from the live file's
timestamps (6,730 tracked files, well under a second). A file absent
live (born after capture, or deleted) keeps the checkout time. Gate:
the photographia test sets the temp file to 2020 before materializing
and asserts the clone shows 2020 and README's ns-mtime equals live.
Doctrine reminder that this confirms: "compare OUTPUT, never
timestamps" is the rule for artifacts; binary-staleness guards are
the allowed exception, and they need the clone to be mtime-faithful.

## 2026-09-03 — post B1: five additions from the session review

Fran asked how pythonica had worked over the B1 arc. It carried every C
edit and every landing; the rough edges were all at the seams, and two
of my six complaints were wrong once I read the code: `commissio_umbra`
returns exactly what its docstring says (I had printed the internal
tuple), and `umbrae_purgare` purges only orphans by design — a failed
gate keeps clone and receipt for inspection, `receptum_delere` clears
both. Built: (1) `Editio._extentum_praesens` — when a name is missing
AND the present text yields fewer extents than the original, the parse
died; the error now carries clang's first `error:` line (the
`structura` = `struct` trap cost an hour under the old "non inventum
in hac plagula" message). (2) `Editio.commentum` to replace a leading
comment by name — `substituere` keeps comments by design, so there was
no way to update one. (3) `inserere_ante_vocationem` + `probatio_addere`
for the "test case before the compendium" pattern, hand-anchored four
times in B1. (4) `syntaxis(via, textus)` and a `planta` pre-flight: a
plant that does not compile is refused before the gate runs (the first
B1 plant removed a parameter, -Werror, a full gate cycle wasted). (5)
`expandere(text|path)` around the stml CLI returning the vitium NAME,
slot, fragment, line — I wrote three C probes in B1 for information the
CLI already printed. Test cases for each in probatio_silva.py; the
pythonica gate is the commit gate.

## 2026-09-03 — the formatter was innocent: flat text through tolerant anchors

After B3 I reported a "formatting oddity" in md_arbor.c (an `if` body
collapsed beside its brace). Looking properly: the file carried FIFTEEN
damaged sites (giant continuation columns, `{ redde FALSUM;`, `} m_ad =`,
three declarations after a brace, four `_praefixum(...); redde ...` on one
line) and probatio_md_inlinea.c five ugly wraps. Three experiments cleared
the formatter: (1) formatting the committed file again changes nothing —
it is idempotent and simply ACCEPTS the shape (it has no
one-statement-per-line rule; long-line wrapping then breaks the joined
line by column heuristics, which is where the 85-column `post);` came
from); (2) re-applying the same identifier change well-formed to the
pre-commit version formats cleanly at every site; (3) a minimal probe
with a 73-column call wraps cleanly. The transcript then showed the cause:
my edit scripts passed tolerant anchors as ONE-LINE token series that
matched across three source lines, with the replacement written as the
same flat line. `replace` spliced the replacement over the whole matched
extent, newlines included. The property that made anchors survive the
formatter (whitespace is nothing) is exactly what made flat replacements
destructive.

Law now in `Editio.replace` (tolerant): a flat novus with the same token
count substitutes tokens IN PLACE and keeps the file's whitespace, even
across lines; a flat novus with a different count over a multi-line
extent is REFUSED with the lines named; an empty novus deletes; a novus
carrying newlines is written verbatim (the author's shape). Two suite
expectations changed on purpose (`x = I;` → `x = II;` now keeps the
file's two spaces — the formatter owns spacing, not the anchor).

Also built: the near-miss report (a refused anchor names the longest
matching prefix, the divergent token and its line text — five grep round
trips in B3 were exactly this), comment margins `*` ignored inside a
comment token plus `tolerans='verba'` for prose across a re-flowed
comment, and `silva.oraculum(n)` wrapping the two ORACULUM_* switches
(1 s, structured). `Refactio` already was the all-or-nothing multi-file
transaction I had asked for; the half-applied scripts were my not using
it — a bench line, not code.

Repair lesson: a damaged site and a properly laid-out site have the SAME
token series (`} m_ad = md_scan_citatio(...)` matched at 1937 and 2085),
so the tolerant anchor is ambiguous for layout repair; the damaged bytes
with `tolerans=False` are unique. `differre` judged every repaired unit
cosmetic — that is the proof nothing else moved. A formatter rule
"sententia in linea sua" (family of parametra-singula) would have
repaired flat text by itself; filed as a desideratum.

## 2026-09-04 — Prosa (C1): markdown edited by structure

`silva.Prosa(via)` is Textus plus structural anchors from
`md/extenta.sh`. Three decisions worth recording. (1) BYTES: extents are
byte offsets and the corpus is full of `→`/`§`/em dashes, so Prosa keeps
the file as bytes and decodes only for display; the first probe on the
plan document (heading "Arc C — the consumer") would have been off by
two under str offsets. (2) Extents carry the edit version and any edit
method refuses a stale one — the Editio lesson ("lineae labuntur,
nomina manent") applied to offsets: re-select after each edit. (3) The
judge in `applicare` is the parse of the written file plus the
`documentum` extent covering every byte; anchors used are re-counted
and REPORTED rather than asserted, because replacing a section usually
rewrites its heading and a refusal there would fight the common edit.
`sectio` excludes trailing blank lines so the separator survives a
substitution. Examen's "vocatio implicita" suspecta were right twice
today (`credo_initium`, `chorda_ad_literas` do not exist) — read the
suspecta line before compiling.

## 2026-09-04 — citata: the rot report reads 33,079 code spans in 0.6 s

Fran asked what the markdown tool could extract from the corpus. The
answer that mattered was not statistics but verification: every path
and every function name written in a code span, checked against the
tree and the symbol table. `md/census.sh -citata` dumps the spans with
positions (C, one parse per file), `silva.citata()` classifies them in
Python: `build/nexus.tsv` read once (1.04M rows, 'sedes' = definitions)
and `git ls-files` for paths. Two refinements came from the first run:
citations resolve RELATIVE to the citing document first (`css/CLAUDE.md`
cites `probationes/fixa/...`), and a bare name with several tracked
homonyms is ambiguous, not absent. After them: of 2,736 path citations
350 name a file that exists nowhere and 370 a file that moved; of 2,631
function citations 132 name nothing defined. project-specs holds 330 of
the absent paths — specs cite files before they exist, and some never
came to exist. The report reports; a gate that pins the count "only
falling" is the next step if Fran wants it.

## 2026-09-04 — Prosa after its first six uses

Two edges from writing the closure documents with Prosa, both small:
`inserere_post` on a section lands right after the last content line
(the section excludes trailing blank lines by design), so every note
began with a hand-typed newline; and heading titles had to be typed
exactly, long ones included. Added `paragraphum_addere(x, text,
ubi='finis'|'initium')` — one blank line of separation, the separator
before the next heading untouched, and at the head of a section the
insertion goes after the heading line (after the underline for
setext, carried as `caput_finis` on the section extent) with a blank
line added only if the body follows immediately — and `incipit=` /
`continet=` on `capitulum`/`sectio`, with ambiguity reported as the
list of matching headings. Test lesson: my own ambiguity fixture had
one match, not two — an empty prefix matches everything and makes the
refusal deterministic.

## 2026-09-07 — Live receipts and the runner lock

Two costs from the T18 session, both about gates, both fixed in the
tool rather than in my habits.

**Live receipts.** `commissio` ran its gates in order and a red gate
late in the list (radix after oratio and pythonica, then silva after
both again) discarded the green runs before it: three attempts, about
fifteen minutes of repeated suites. The shadow path already had
receipts bound to a photograph; the live path now has the same shape.
`porta()` in the live tree writes `build/portae/<nomen>.viva.json`
with `sigillum_arboris()` taken BEFORE the run, one per gate key, and
`commissio` consults it: same sigillum now and the receipt is sana →
the gate is not rerun and a line says so. The design question was the
key. A per-gate scope ("oratio reads oratio/ and lib/") would have
saved the second retry today, but it would be a lie: the identifier
lint reads every tracked .c/.h and the corpus gates read every .md, so
an edit to silva's pins can change oratio's verdict. Whole-tree
sigillum, VETITAE excluded (the ledger changes on every note). The
honest consequence is a habit: write the worklog and README first,
run the gates last, commit. The receipt from `planta`'s green run
counts too, since the restored tree has the original sigillum.

Rancid runs: `porta()` compares the sigillum after the run as the
umbra worker does. A rancid gate's verdict still stands for the
current commissio unless one of the files being committed changed
during the run (hashed before the gates, `git hash-object
--stdin-paths`) — that is refused by name; other files changing is
reported and accepted, the photographic law ("quod committitur est
quod probatum est, cetera libera") transposed to the live tree. A
rancid receipt is never reused.

**The lock.** "Oratio runners never concurrently" lived in MEMORY and
in my head. `tools/sera.sh` is one law for every runner: mkdir the
`<build>/cursor.sera` directory, write `radix` then `pid`, wait up to
`SERA_TECTUM` (600 s) with one stderr line, then exit 2 naming the
holder. Stale = holder dead (`ps -p`), or radix differs (a lock copied
into an umbra clone by `cp -c -R build/`: the holder runs in another
tree), or older than an hour. Reentrancy through `SERA_TENTA` in the
environment so `vocabula.sh` calling `compile_probationes.sh registrum`
does not deadlock on itself, and so `probatio_currere` holding the
Python mirror can call the runner. nexus.sh's lock from this morning
became a call into the shared law (120 s, then renovation skipped, as
before). Measured before trusting: bash 3.2 fires an EXIT trap once,
in the main shell, not in `$(...)`, `( )` or `( ) &` — the runners are
full of all three — and stage XI of the fumus pins that. Twenty-one
scripts edited by one regex-anchored Textus loop; `bash -n` on all.

Found by the gate, same afternoon: after the runner sweep a
`oratio/build/cursor.sera` remained with a dead pid. Eight oratio
wrappers ended with `exec "$BIN"`, and exec replaces the shell, so the
EXIT trap that releases the lock never runs. Self-healing in practice
(the next taker sees a dead holder and takes over) but wrong, and the
fumus's live-integration stage found it by failing to mkdir. The
wrappers now run the binary and `exit $?`; stage XII greps for any
`exec "$BIN"` in oratio/*.sh and runs verba.sh to prove the lock is
gone afterwards. Two greps of mine had missed the three wrappers with
an env prefix before the exec; the gate's grep is anchored on the
string, not on the line start.

Also: `planta` now keeps the red run's full output in
`build/portae/<porta>.planta_rubra.acta`. The one-line summary for the
pythonica gate's planted fault named an inner fixture line ("planta
rubra: ficta ... probatio_x"), not the failing assertion, and the green
run had already overwritten the live receipt's acta.

## 2026-09-07 — sample attach flake, and the receipts paying off

The pythonica gate died once under the T19b commit: `sample <pid> 1
-mayDie` returned 255 with no message on the three-second sleeper
probe, right after the oratio suite and while the post-commit index
sweep was running. Alone, green. `_profilum` now retries the attach
up to three times while the pid is alive; a dead pid is still the
real error. The retry with the receipts made the recovery cheap: the
oratio run from the failed attempt and the standalone pythonica run
were both live receipts on an unchanged tree, and the second
commissio ran no gate at all.

## 2026-09-07 — the placement law, and the comment as an object

Five Editio replacements in one oratio step came back with doubled
indentation or a spurious blank line, and each cost a repair round
against the formatter's `-vitia` list. The formatter was innocent
three times over: the same textual insertion run through `-scribere`
alone changed nothing. The cause was the 2026-09-05 note nobody can
keep in their head: a multi-line `novus` is written verbatim from the
anchor's first token, so a `novus` that carries the context's
indentation (the natural way to write one, since the anchor is written
with it too) lands on top of the file's indentation, and the formatter
then aligns the whole declaration block or `=` group to the overlong
line. Same at the tail: an anchor ending in a newline stops at its last
token, the `novus` ends in a newline, and the file's newline follows —
one blank line too many, reported as `intervalla 13 pro 1`. The law
now: first-line indentation dropped when the first token begins its
line, one trailing newline dropped when the file continues with one.
The tolerant mode stays the only one touched; verbatim modes are
verbatim.

The comment refusal (tier I of the ledger item) was cheaper than
expected because `_exemplar_tolerans` already finds the anchor's text
as bytes: if that occurrence starts, ends or lies inside a comment
token, the refusal says so with the comment's line and the three exits.
Tier II is a small object: `Editio.commentum(fragment)` selects one
comment token, exposes its prose without margins, and can rewrite it
reflowed or append a reflowed paragraph while every prior line stays
byte-identical — the dated note in a file header, which today I typed
by hand with a `Textus` anchor on the previous paragraph. Reflow is
words to 72 columns with the `/*` column as the margin; the formatter
judges width but never reflows prose, so this is the only reflow in
the house. Tier III (sentence and paragraph anchors through oratio)
stays open; the plumbing for it is the comment corpus that the
identifier lint already builds.

## 2026-09-07 (night) — the sentence as an anchor

Tier III of the comment-editing item turned out to be mostly
bookkeeping once the comment object kept its raw lines per paragraph:
`sententia(continet=...)` runs `silva.Oratio` over the comment's
prose, which gives sentence extents in bytes of the joined
paragraphs; the paragraph is found by offset, the sentence replaced
inside that paragraph's prose, and only that paragraph is reflowed —
the other paragraphs are re-emitted from their raw lines with the
`/*` and `*/` markers put back, so they are byte-identical. The
sentence reader earned its keep at once: `e.g.` did not split, which
a regex would have. It also showed its gap: `par. III` split, because
oratio's abbreviation table has no `par.`; that is oratio's to fix
and is on the ledger. Two refusals got their missing half from the
residual list: an ambiguous anchor after earlier edits now names the
file's lines beside the in-memory ones, and the staging-file refusal
says whose files they are and what to do.

## 2026-09-16 — planta: 'error:' anywhere was a false build break

`silva.planta` refused a genuine red as "planta AEDIFICATIONEM fregit"
because its build-break check was `\berror:` anywhere in the gate's
output. crusta's differentia gate (P11b) prints bash's own diagnostics
for every disagreement (`bash: -c: line 3: syntax error: unexpected end
of file`), so a sanity plant that turned the gate red was reported as a
compile failure — twice, with two different (compiling) plants, until
the plant was compiled by hand and came back clean. The check now
anchors on diagnostic LINE shapes: `file:line:col: [fatal ]error:`,
`clang|cc|gcc|ld: error:`, or the runners' `FRACTA (compilatio)`.
Test `porta_errata_aliena`: a red gate whose acta carry a foreign
`syntax error:` line is a true red and the file is reverted; the old
pattern matched that line (shown in the session), the existing
`porta_fracta` (`x.c:1:1: error:`) still names the build break. Lesson:
a heuristic over another program's output must match that program's
line format, not a word.

## 2026-09-17 — query tools for materia clients: arbor by suffix, coctum, exemplaria

Asked by Fran after the crusta census (nota 01M2PRPGBC), which ran the
house scripts through silva-style pattern documents by a scratch shell
harness. The harness became `silva.exemplaria(viae, regula)`: projection
per file (`arbor`, routed by suffix like `metiri`), the regula appended
after a sentinel element, `stml expandere`, then `stml vertere` on the
text AFTER the sentinel only and stdlib `html.parser` over the HTML form
(explicit closing tags; STML's pretty form has implicit closes that no
regex should parse). Findings while building:
- `stml vertere` refuses the arbor envelope (`ATTRIBUTUM_VERUM` on the
  valueless `linea-initium`), so the whole expanded document cannot be
  converted: the sentinel `<exemplaria-limes-relatorum/>` splits the
  relata from the tree. The refusal surfaced as "omnes 237 plagulae
  fractae" — the all-fractured refusal paid for itself on its first run.
- `vertere` writes HTML void elements (`br`, `input`, …) without a close
  tag; the relata reader treats that set as depth-neutral.
- The client `arbor.sh` instruments print only a byte count under
  `-tacitus` (silva's prints the tree without a summary): routing must
  not reuse silva's flags.
- For C, `silva/arbor.sh` writes the `<parsura>` forest (`<ambiguus>`
  alternatives repeat a definition per reading: 8 matches for 2
  definitions) WITHOUT examen's system expansion (`NIHIL` never becomes
  `NULL`), so silva's own lint documents find zero there — their gates
  build the document inside examen's recipe. Documented as a limit; C
  lint stays in silva's harnesses (silva is frozen).
- Testing a section of probatio_silva.py by `exec` from stdin imported
  the repo's `silva/` DIRECTORY as a namespace package (`__file__` absent
  → wrong RADIX): give the exec globals a `__file__`.
Result on the house: 237 `.sh` files, 21 rules, 3.9 s, numbers identical
to the scratch census.

## 2026-09-17 — exemplaria rows carry lines (materia-sedes A4)

`silva.exemplaria` now runs every materia client file through the
positioned view (`arbor(via, sedes=True)` → `<cliens>/arbor.sh -sedes`),
so a matched node arrives with `sedes="L:C-L:C" octeti="B-B"`. The relata
reader takes a row's position from the row element itself or from the
first descendant that carries one — in practice the node spliced in by
`<situs>&@n;</situs>`. Each `Congruentia` gains `linea`, `columna`
(1-based, byte columns) and `textus_fontis` (the source slice by the
octets, read once per file); `Exemplaria` gains `sine_sede` per file.
A row without a spliced node (`<situs/>`) has no position — honest,
and counted.

Two consequences of positions being attributes:
- The default prelude for clients is now `tags="ante post"
  attributa="sedes octeti"`. Without attribute transparency a repeated
  capture compares two nodes with different positions (never equal),
  and a node carried across a bridge becomes a literal pattern whose
  `sedes=` pins it to its own place.
- A client rule that declares its own TRANSPARENTIA without
  `attributa="sedes octeti"` is REFUSED with that cause, instead of
  quietly returning zero rows. The scratch census rule met it on the
  first run (it declares `tags="ante post"` only).

Measured over the house (237 `.sh`, 20 rules, the census rule with the
attributes added): 4.6 s (was ~4 s on the plain view); every count
identical to the morning's plain-view census except `exit-2` 263 → 270,
which is the seven `exit 2` lines commit `e12c1f46` added to runners
and oracles. 1,227 of 2,002 rows carry a position; the 775 without are
exactly the rules whose rows are `<situs/>`; every `-nt` row's source
slice reads `-nt`.

The "same command twice" rule, the case A3 was for, is now a gate:
`x=1⏎echo a⏎echo a` gives one row at line 2 column 1 reading `echo a`,
`echo a⏎echo b` gives none. It needs `cursus="fratrum"`: the default
greedy search binds the first `imperium` (`x=1`) and never retries, so
the plain rule returns zero rows — measured, and worth remembering when
a structural rule "finds nothing".

## 2026-09-17 — `diagnostica_materiae`, and a name that was already taken

B5 of the materia-sedes plan gives pythonica the client-diagnostics
face: `silva.diagnostica_materiae(viae)` shells to
`./tools/diagnostica.sh -machina` and returns
`[Diagnosticum(via, linea, columna, linea_finis, columna_finis,
gravitas, codex, causa, textus)]`, with `textus` sliced out of the
source by byte offsets.

**The plan and the spec both specified `silva.diagnostica`, and that
name was already taken** — by `diagnostica(via)`, the legati verdict on
a C89 file, which `probatio_silva.py` calls and `README.md` documents.
Python does not complain about a duplicate `def`: the later definition
silently wins. So the new function was defined, shadowed, and dead, and
the only symptom was that a hand call returned the wrong TYPE — a
verdict string being iterated character by character instead of a list
of records.

Renamed the NEW one, because the old name is documented and has a
caller; the new one had neither. The two are different in kind, not
just in scope — one returns a single verdict for one C file, the other
a located list over many documents — so merging them under one name
and dispatching on suffix would have handed callers two different
return shapes from one call. A test now asserts they are distinct
objects, so a future re-collision goes red instead of silent.

**Reflex to keep:** before adding a name to `silva.py`, grep for it.
`def` is not a declaration here; it is an assignment, and assignments
overwrite.

### `silva.planta` cannot plant in a `.py`

Its anchors are C token sequences (it is built on `silva.Editio`), so
every attempt reported `ancora 0 vicibus inventa` against perfectly
present Python text. Planted by hand instead — read, substitute, run,
restore in a `finally`. Same family as the standing rule **never
`silva.Editio` on a `.sh`**: the C editor is for C.

### The gate that caught a stale build three commits later

The pythonica suite went red at an `oratio/oraculum.sh` call — not
because of anything in this task, but because B1 and B2 changed
`materia/fontes/materia_coctor.c` and `materia_arbor.c` while their
commits ran only the crusta and materia gates. oratio's, md's and
html's build directories were left holding objects older than those
sources, and `oraculum.sh` refused them (the guard added in
`e12c1f46`, doing exactly its job).

The lesson is about the commit's `portae` list, not about the guard:
**a materia-substrate edit invalidates every client's build, so every
client suite belongs in that commit's gates** — the house rule already
says so, and B1/B2 ran the shim plus two suites instead of all of
them. Rebuilt and re-ran: oratio 19/19, md 14/14, html 14/14.

## 2026-09-21 — `commissio(opus=…)`: the commit closes its ledger task

Park 01KY57P2WD. The commit is the one step an agent never forgets, so
task closure rides on it instead of on discipline (measured the same
day: three days of work with nothing filed in the ledger).

**Pre-check BEFORE the gates, closure AFTER the commit.** A typo in the
task id discovered after the commit means a commit with no closure, so
`opus_praeiudicare` runs first, read-only, through `./gesta/frigida.sh
-res`. All preliminary causes are reported together — every forbidden
path plus the task's causes — per Fran's no-drip rule.

**A failed closure must never look like a failed commit.** It raises
`SilvaOpusError` carrying `.hash`; the message opens with "COMMISSUM …
FACTUM EST et stat - NOLI iterare", names the failed step, and prints
only the REMAINING commands, paste-ready. A caller that retried the
whole commit would find nothing to commit; one that re-ran step one
would write the effect twice.

**The launcher is noisy on stdout** (`  [nexus] nota_frigida` when it
relinks). The reader skips lines starting with `[` and takes genus and
status from the END of the first real line, because a title may itself
contain parentheses — pinned with such a title.

**The gate never writes to the live ledger:** `FRIGIDA_IMPERIUM` is
swapped for a stub that logs its arguments.

**I had been doubling the author trailer all day.** `commissio`
appended its own line (copied from recent history) and I also wrote
one in each message: five commits with two trailers, the first naming
two DIFFERENT models. Found only because I read `commissio` to extend
it. Now a message that already carries the line is left alone.

**Plants by hand** (`planta` is C-only): four, each reddening its own
assertion — preliminary causes not collected · trailer always appended
· closure error lists ALL steps, not the residual · pre-check accepts
any genus. The gate takes ~170 s, so five runs outlast one Bash call;
run them in the background and do not touch the tree meanwhile (the
gate seals the working tree). The final "restored" run hit the
previous run's build lock and did NOT run — verify a restore with
`cmp` against the backup, not with a gate that may not have started.

## 2026-09-24 — PORTAE += villa, silex-semen (from the test-suite inventory)

The inventory 'suitae probationum' (tabularium …EH76CR) named 7 runner-shaped
scripts outside PORTAE; two of them are headless and belong in:

- `villa` = `./apps/villa/fumus.sh -sine-facie` (the default run also opens a
  real window for the FACIES leg; `-sine-facie` omits it). Signal
  `FUMUS (PLENUS|FRACTUS)|FRACTUM:` - matches the pass line, the "villa.sh
  failed" line and every shape assertion's failure line. ~3 s.
- `silex-semen` = `./tools/silex_semen_fumus.sh` (no `-agere`, so no window).
  Signal `FUMUS: FACTUM|FUMUS DEFECIT`. Its exit-2 paths (bin/silex absent)
  print neither, so "nothing ran" reads as cucurrit=False, never green. ~13 s.

Born red WITHOUT touching source: villa via `VILLA_STIPES_MODUS=hospes_ignotus`
(the ssh stub fails, rc 1, FUMUS FRACTUS); silex via a `clang` stub that exits 1
shadowed first on PATH (the generated project's build fails, FUMUS DEFECIT);
and `bin/silex` moved aside gave cucurrit=False rc 2. probatio_silva.py pins
the registration, the runners' executability, and that neither command opens a
window (`-sine-facie` present, `-agere` absent). The GUI legs stay by hand.

## 2026-09-24 (later) — the registration went in TWICE; guard added

4f889895 carried both entries twice. My first attempt was a `perl -0pi -e
's|…|…|'` whose `|` delimiter collided with the `\|` alternations in the
pattern; I judged it "not applied" by printing the lines around 'frigida',
where it hadn't landed - it had landed after 'formator-intra'. A Python
replace then added the second copy. Behaviour was right (identical values, a
dict literal keeps the last key), every gate green, and NOTHING noticed - until
tools/inventarium_suitarum.py proposed porta = "villa, villa": the derivation,
reading the source by regex rather than importing the dict, was the only
reader that saw both copies. Fix: first copy removed; probatio_silva.py now
parses silva.py with `ast` and asserts PORTAE's literal keys are unique
(born red on 4f889895 itself: ['silex-semen', 'villa']). Lessons: a
substitution is verified by `git diff`, never by eyeballing the place you
expected it; and a dict literal swallows duplicate keys silently.

## 2026-09-24 — silva.inventarium + silva.portae_debitae (portae debitae T2)

`inventarium(res)` reads `./gesta/frigida.sh -inventarium` (T1's machine
form): lines without a tab are launcher noise and skipped; a line WITH tabs but
not four fields raises (never silently dropped); `\\ \t \n` unescaped. Rows
with no cell do not appear - the machine form prints present cells only.

`portae_debitae(viae)` -> (debita, intecta). Coverage is derived per call:
(a) for each row whose `porta` names a SUITAE gate, `<dir>/probatio_*.c` and
their `bin/aedilis --partes` closures (O/C/V), 4 Popen at a time - the house
has no threads, and none are needed; (b) `currit binaria`: a `.c` entry counts
through its closure, anything else literally; (c) `tegit viae`: fnmatch, whose
`*` already crosses `/` (so `pythonica/*` means the whole tree below). Also:
editing a runner script owes its own gate; a test file owes its suite.

Decisions made while writing it:
- Closures only hold .c/.h/.m, so when no changed path has those suffixes the
  closure sweep is skipped entirely (non-C commits pay nothing).
- A closure that cannot be computed (aedilis rc != 0) makes the suite OWED,
  with that as the causa - over-running beats going silently blind.
- `manu` means "the row has no gate" (GUI script or deliberately separate); I
  first also read `manu tantum`, found it changed nothing, removed it.
- One causa per gate (+N aliae); PORTAE order, then manual rows.

Cost, measured: a C change sweeps all 14 compiled suites' 392 tests, ~18 s
live. Tests: fake inventory via a frigida stub (as opus_praeiudicare's tests);
the dcd516c7 replay both ways - without the `currit binaria` cell radix is NOT
owed, with it radix is owed and the causa names tabulariumd_principale.c.
Plant: the runtime-edge branch disabled -> 3 red. The section's C calls cost a
sweep each, so the manual-row case uses a .sh path (20 s for the section).

First live run (lenses still empty): lib/json.c owes radix, briar, officina,
gesta; pythonica/silva.py is uncovered until T3 fills `tegit viae`.

## 2026-09-24 — tools/portae_debitae.sh (portae debitae T4)

Thin script, logic in silva (`viae_mutatae`, `portae_debitae_relatio`) so it
tests in-process. Exit 2 also for an EMPTY change set - the house rule "exit 2
= nothing ran" beats "an empty answer is still an answer": a clean tree must
never read as green. "(nulla)" is printed when no gate is owed, never silence.
First real use was on its own commit: the working tree (pythonica/*.py edits +
the new .sh) owed pythonica and vexilla, and Fran's four files came back
INTECTA - so T4 was committed with exactly the gates the tool named.

## 2026-09-24 — commissio adds and runs owed gates (portae debitae T5)

`_portae_debitas_addere(viae, portae)` sits between the pre-check causes and
the gates: requested first, owed-and-missing appended (PORTAE order), one
printed line each; manual ones printed, never run; a requested name (with or
without filter) satisfies its owed gate. `sine_debitis` joins the ALL-CAUSES
pre-check when empty. commissio_umbra adds owed gates BEFORE its shadow runs
(its inner commissio receives receipt paths, not names, so it passes
`_debitae_additae=True` to avoid a second, name-blind computation).

Tests never commit: a path that does not exist makes commissio refuse AFTER
the gates, so "was the added gate RUN?" is observable through a marker file the
fake gate touches. Two traps met while writing them: (1) a green fake gate
leaves a LIVE RECEIPT, so a second commissio on the unchanged tree skips it and
the marker never appears - the helper passes recepta=False; (2) a red run that
raises (os.remove of a missing marker, TypeError of an unknown kwarg) kills the
whole suite instead of reporting - removal made tolerant, guard widened.
Plant: the addition turned into a no-op -> 4 red.

Cost: the pythonica suite went 3:13 -> 4:39. ~40 s are the new sections'
closure sweeps; ~33 s are the OLD commissio tests, each now reading the live
inventory (3.3 s a read: 0.36 s launcher check, 2.65 s nota_frigida itself -
probably loading build/nexus.tsv; desideratum filed).

## 2026-09-24 — portae debitae: lens 'tegit fontes' (subsystem sources were invisible)

Found while fixing the crusta heredoc bug: a change to crusta/fontes/crusta_arbor.c
owed NO crusta gate (only the test file's change had pulled it in). Measured:
for 10 of 12 compiled suites, the aedilis closure of a test holds NONE of the
suite's own sources - 8 to 18 headers per test come back 'S' (unresolved),
because aedilis.stml lists only the include dirs the APPS need (include,
probationes, apps/*, vendor, gesta/fontes, silva/amalgama). gesta resolved by
luck of that list, which is why the dcd516c7 replay worked.

Fix chosen by Fran (option C of three - A: add subsystem dirs to aedilis.stml,
risks app builds; B: aedilis --inclusa per call): a DERIVED lens 'tegit fontes'
= every directory a runner compiles (glob/loop) or -I-includes, from the
runner script itself (`tools/inventarium_suitarum.py fontes`; *_DIR variables
resolved from the script's own assignments; include/ and lib/ left to aedilis).
Kept separate from the hand lens 'tegit viae' so it can be re-derived freely.
portae_debitae reads both, naming which lens matched. Live after: crusta_arbor.c
-> crusta + diagnostica; a materia header -> all six materia clients + materia
+ diagnostica + materia-shim. The proposer's first run failed on every variable
(nested quotes in `cd "$(dirname "${BASH_SOURCE[0]}")"` stopped `[^"]*`); it
reported each unresolved variable instead of guessing, which is how it showed.
Also patched by hand earlier: diagnostica's tegit viae (it globs crusta/css/
html/materia fontes). Tests: the fake inventory gains a crusta row; crusta
fontes and a materia header must owe crusta (born red, 2).

## 2026-09-25 — Latin lint before the gates (fail-fast; Fran's idea)

Two commits the same day (T19a `summare`, T19b-1 `mappatio`) were
refused by the vocabulary lint AFTER ~10 minutes of green gates: the lint
lives inside the oratio suite (an owed gate, run after the requested
ones) and in the pre-commit hook (after everything). The lint itself
takes ~1 s. `lint_latinus_praevium(viae)` now runs it in commissio's
instant pre-check phase (after VETITAE/opus/sine_debitis), and at the
START of commissio_umbra (before any shadow gate) — only when
`verificare` (so `--no-verify` semantics match the hook). It calls the
hook's OWN function (`tools/unci-git/lint_latinus.sh`, lint_latinus)
with `UNCUS_LINT_VIAE` = the commit's .c/.h/.m paths minus the hook's
excluded dirs — one source of truth, same report, same exits.
Test: real function (no C path → "nihil iudicatum"; clean C file → the
lint really ran, "nihil novi"; excluded dirs skipped) + wiring with the
lint faked red: both commissio and commissio_umbra refuse with the
report and NO gate runs. The lint's own red path is the hook smoke's
(steps IX–XI) — a real plant needs a git-TRACKED file (the symbol index
reads tracked files only) and a test must not touch the git index.
Plant: pre-check call removed → a gate runs and git (not the pre-check)
refuses; restored.

## 2026-10-02 - gate and commit-phase timings (build/portae/tempora.tsv)

Receipts carried pass/fail but no duration, so the biggest wait in the
workflow (a commit owing ~29 gates, ~30 min) was the one cost nobody
recorded. `_tempus_notare` appends one TSV line per gate run in
`porta()` (live and umbra, marked ' (umbra)') and per pre-gate phase
of `commissio` (lint, fabrica, portae debitae): UTC time, genus,
titulus, seconds, sana, rc. A failed write warns on stderr and never
fails a gate.

Leak found on the way: the umbra workers are fresh processes that
import silva with the default path, so the suite's fake gates landed
in the REAL tempora.tsv even with silva.TEMPORA_VIA redirected.
`SILVA_TEMPORA_VIA` (env, inherited by children) now overrides; the
suite sets both and ends with a guard - the real file's size must be
unchanged by the run. Plant: drop the env line -> guard red, restored.
Also: the suite aborts at the oraculum.sh test (IndexError, not a
credo) when the oratio objects are stale after a lib change (xar
today, T7 before) - everything after it silently never runs. Rebuild:
./oratio/compile_probationes.sh registrum.

## 2026-10-02 - the hidden abort, fixed in two layers

1. Class: `sys.excepthook = _abortum` in probatio_silva.py. Any uncaught
   exception now ends with `PYTHONICA: FRACTA N + ABORTUM (<exc>,
   probatio_silva.py:<line>) - probationes sequentes NON cursae`, so the
   gate's signum matches and the verdict carries the cause; before, the
   gate said only '(signum absens)'. Plant A (raise at line 81): named.
   Unplanned proof: with oratio/build absent the suite crashed EARLIER
   (silva.Oratio, line 504) and the verdict carried the oracle's remedy
   ('compile_probationes.sh registrum primum').
2. Local: `credo(..., causa=)` prints a tool's stderr on failure; the
   oraculum `-regulae -ab` test passes it and SKIPS its dependent step
   with an explicit FRACTUM instead of crashing on `.group(1)` of None.
   Plant B (input file absent): cause named, suite ran to the end,
   `PYTHONICA: FRACTA 2`.
The flat script still cannot continue past an exception in general -
that would mean sections; not done. Side finds: oratio/oraculum.sh
silently IGNORES an unknown flag (my first plant, '-planta_ignota',
stayed green) - oratio is paused, noted only. And a lesson in plants:
moving a build dir aside and back with `mv` nested it when something
recreated the dir meanwhile - restore by checking the target is absent.

## 2026-10-02 - owed gates: one aedilis per directory (--corpus)

Profiled `portae_debitae(['lib/xar.c'])` (cProfile): 139.7 s wall under
load, 137.2 s of it reading output from 437 `aedilis X --partes`
processes, Python's own work ~1.5 s. The cost is aedilis re-parsing the
same headers in every process, not Python. `_clausurae` now runs
`aedilis --corpus <dir> --partes` for a directory when at least half of
its .c files are wanted (one process, headers parsed once through the
extractor memo), single calls otherwise (lib/: 3 of 186 wanted - per
file 3.2 s vs corpus 5.2 s; tools/: 8 of 40, 4.3 s).
Equivalence, all 437 sources of the xar case: 0 differing closures,
0 unknown on either side; 69.0 s -> 17.2 s; portae_debitae(lib/xar.c)
17.4 s, 33 owed gates as before.
Unknown (= gate owed) when: a file RECUSAT in its corpus section, a
single call fails, or a corpus process exits other than 0/1 - a crash
may leave a section printed but empty, and an empty closure would mean
"no gate owed". `AEDILIS_BIN` is a seam (fake aedilis in the suite);
four tests pin the paths; plant (crash guard removed) -> the crash
test red, others green.

## 2026-10-02 - format BEFORE judging (park …QGT1)

The pre-commit hook formatted staged C files AFTER commissio had run the
fabrica check and the gates. A generated artifact derived from a
reformatted source could therefore be committed stale: e5112e37
committed the silva amalgam from lib/xar.c as written (double-aligned
declarations), the hook reformatted xar.c, and the committed amalgam no
longer matched a regeneration (2 whitespace lines; found by a later
sanare). Neither _fabricam_exigere nor generata could see it - both ran
before the hook.
- tools/formare_viae.sh: the hook's formatting rules in ONE place (.c/.h
  only; scratchpad/build/fixa/amalgama/archivum excluded; GENERATUM never;
  knotapel/vendor changed lines only, else whole file). Two modes:
  working tree (commissio) and -index (hook: partial-commit refusal +
  git add). The hook now calls it instead of carrying its own loop.
- commissio and commissio_umbra run it FIRST (phase 'forma' in
  tempora.tsv), before lint, fabrica and gates: judged bytes = committed
  bytes, and the hook then finds nothing to change. verificare=False
  skips it, like --no-verify skips the hook.
- FORMA_BIN seam; test: fake formatter + fake fabrica log to one file,
  order must be forma -> fabrica (only .c/.h passed); plant (call
  removed) -> red. Real check: this morning's double alignment planted
  back into lib/xar.c, the script restored the committed form; the
  amalgam and a .sh passed alongside were left alone.
- Side lesson: the plant/restore touched xar.c's mtime, the oratio
  objects went stale, and the suite's new causa= output named it at once
  ("STALUM oratio/build/xar.o POST lib/xar.c").

## 2026-10-02 - commissio: custodia installatorum (park …ET4262)

Failure (twice today): build bin/fabrica, launch commissio; its format
step (QGT1) rewrote tools/fabrica.c ("FORMATA (tota)"), so bin/fabrica's
install digest no longer matched its sources. The pre-gate judge didn't
see it - `-tacta` judges GENERATED artifacts only, and stale non-committed
artifacts are named-not-blocking by design (1b T7). fabrica-fumus case VI
(bin/fabrica STALUM) went red ~2 min later, cause buried in gate acta.
Fix (`_formam_custodire`): fast judge (`bin/fabrica iudicare`, ~1.4 s)
before the format step (only if .c/.h in viae), and again after it only
if the format changed a digest; artifacts RECENS before and STALUM after
= made stale by the format -> SilvaError at once, naming the SANATIO
lines. Already-stale-before is not the format's fault and does not block
here (the old policy stands). sine_fabrica / missing bin/fabrica skip it.
Tests: A forma stales -> blocks with sanatio; B inert forma -> no second
judge, no block; C stale before -> no block. The existing ordering test
now logs fabrica argv (the guard's first call is `iudicare`). Fake-script
trap: `printf "%s" '...\n...'` prints a literal \n - use %b. Plant (no
raise) -> A red. Live: deviation in tools/fabrica.c, built, guard ->
"FORMA artificia installata stala fecit (bin/fabrica) ...
./tools/fabrica_struere.sh".
Rejected for now: commissio re-heals installata itself (policy: commit
would write bin/ - Fran's call); fumus builds its own binary (fixes one
gate only).

## 2026-10-07 - S1: snapshot deletion off the critical path (and what it did NOT buy)

Follows the T9 profile (pythonica/profilare.py; fabrica spec 5 §X T9).
`photographia_delere` now renames the clone into
`UMBRAE_DIR/.purgatorium/` (atomic, same filesystem: the clone is gone
at once) and starts a detached `rm -rf`; `umbrae_orphanae` skips dot
names (it would otherwise call the purgatory an orphan clone and
"delete" it into itself); `umbrae_purgare` re-sweeps purgatory leftovers
(an interrupted rm; a second rm on the same path is harmless);
`exspectare` polls every 0.1 s instead of 2 s. Tests in the hermetic
orphan block; plants: synchronous delete -> both purgatory assertions
red; dot-skip removed -> the orphan one; 2 s interval -> the wait one.

MEASURED, before -> after (one profile each, same machine):
suite 421.8 -> 432.8 s (noise band: 369-419 s this week).
photographia_delere 52.9 -> 0.0 s, but _clonare_ignorata 102.5 ->
113.3 s and photographia_materializare 137.6 -> 160.8 s: the background
unlinks compete for the disk with the NEXT snapshot's clone. exspectare
30.1 -> 20.2 s over 9 waits: the waits were the shadow workers running
real gates, not polling waste. Net gate time: no gain.

Lesson: a profile names where time is SPENT, not what removing it buys.
Disk-bound work moved into the background is still disk-bound. The
snapshot cost is I/O volume (~70k files cloned then unlinked, 9 times);
the levers are fewer snapshots or cheaper ones (clonefile, …6RME), not
parallel deletion. Kept anyway (Fran): interactive commissio_umbra no
longer blocks on deleting its snapshots.

## 2026-10-07 - S2: closures once per tree state (in-process memo)

`_clausurae` now memoizes per process: key = the source list + aedilis
identity (path, mtime_ns, size, inode - so a test's fake aedilis
rewritten in place still recomputes) + `sigillum_arboris()` (HEAD,
tracked diff, untracked non-ignored files with contents); the result is
returned as a copy. Not on disk on purpose: ignored inputs (generated
headers under build/) are outside the key, and a stale closure means an
OWED GATE MISSED - in-process, nothing but the tests changes the tree.
Tests: repeat call spawns no aedilis and a caller's mutation does not
leak; rewritten aedilis -> recompute; new untracked file -> recompute.
Plants: key without the tree seal, without aedilis identity, result
without copy -> each red.

MEASURED: aedilis 24 calls 63.4 s -> 9 calls 24.2 s (~40 s). Whole
suite 320.8 s in this run, but across the three profiles the same
programs varied by up to 40 s with machine load (formator 37/45/34 s,
compile_tests 10/16/9 s) - the honest attributable gain is the ~40 s.
The live tools/portae_debitae.sh check (~20 s) is a separate process
and keeps computing.

## 2026-10-07 - S3: snapshots by clonefile(2) (include/clonatio.h, bin/clonare)

New house API `clonatio_facere(fons, destinatio)` (include/clonatio.h,
lib/clonatio_macos.c - Fran approved the header): copy-on-write clone
of a file or a whole directory tree in one syscall. Tool `bin/clonare
FONS DEST [...]` (tools/clonare.c, -provenientia, installer
tools/clonare_struere.sh, fabrica action `clonare` in `installata`).
`silva._clonare_paria` sends pairs through bin/clonare in batches of
500; missing binary or a failed batch -> `cp -c [-R]` for pairs whose
destination does not exist yet (clonefile makes a destination whole or
not at all). examen: `clonefile` is a [suspectum] implicit call (macOS
API outside the POSIX lexicon), the same as mach_absolute_time in
fenestra_tempus_macos.c - verdict ACCIPE.

Measured before deciding: per snapshot, 31 ignored directories (71,934
files) `cp -c -R` 13.4 s vs clonefile 2.6 s; 3,316 loose files 0.57 vs
0.39 s; deletion the same either way. Sharing snapshots between tests
rejected: each test exercises one-snapshot-per-shadow-gate, the
production behaviour.

FOUND by the profile, not by a test: the first S3 run still spent
15.7 s in cp. `_ignorata()` (git status --ignored) names an ignored
directory AND a file inside it (`x/.claude/` and
`x/.claude/settings.local.json`, five times); my restructure created
the file's parent before cloning the directory -> clonefile EEXIST ->
the whole batch fell back, and the fallback SKIPPED the directory whose
destination existed - a silently incomplete snapshot (harmless only
because those directories held just that file). The old code survived by
order (directories first, the file re-copied over itself). Fixed:
`_ignorata_dividere` drops entries under an ignored directory;
directories are cloned before loose files' parents are made.

MEASURED (final profile): suite 421.8 -> 246.3 s; _clonare_ignorata
102.5 -> 23.8 s (8 snapshots, ~3 s each); cp 102 -> 0 s; children
351 -> 231 s. With S2 (closures, ~40 s) this is the gain; S1 none.

## 2026-10-10 - gates without an inventory row (ledger …K0KX)

portae_debitae computes owed gates from the 'suitae probationum' inventory
('tegit viae', 'tegit fontes', 'currit binaria'). Three PORTAE had NO row
and so were never owed by any edit - measured before the fix:
- venenum (ASan/UBSan + PISCINA_VENENUM over the temp-pool suites): not
  owed by lib/piscina.c, the math tier, their tests, or its own script;
- ludus_tessera: its fontes/ and probationes/ were INTECTA (no gate);
- aequivalentia: only the shell-flags lint.
Rows added from what each gate actually runs (venenum: BASIS + the per
suite source lists in tools/venenum_probare.sh). aequivalentia modelled
MANUAL (porta n.a., manu tantum): -conferre needs a basis built by hand
before a parser optimisation (exit 2 without), so an automatic debt would
refuse commits; and NO 'currit binaria' (arbor.c's closure is nearly all
of silva+lib - every edit would print a manual debt). Re-measured after:
each path owes its gate.

Guard: silva.portae_sine_ordine() - PORTAE whose runner has no row; printed
as a 'nota:' line in commissio/commissio_umbra after the lint pre-pass,
NEVER blocking (a gate reading the ledger to decide red/green would break
principle …RBA4W73). Test in the fake-inventory section (css has no row,
radix/gesta/pythonica/crusta/html do); hand plant (always []) red. Live:
[]. The deeper question - coverage in the repo instead of the ledger - is
the open ledger question (…GGMGY94).

## 2026-10-12 - circulus commissionis T1: excusatae (P5)

- `commissio(..., excusatae={'porta': 'causa'})` and the same in
  commissio_umbra: excuses ONE owed gate, and the others are still added
  and run. Before this, `sine_debitis` was all or nothing, so excusing
  briar-fumus in portae-declaratae T4 meant hand-listing 43 gates, twice.
- **Checked before anything runs** (`_excusatas_praeiudicare`): empty
  cause, name not in PORTAE, gate both requested and excused, or combined
  with `sine_debitis`.
- **Checked once owed gates are known:** an excused gate that is not
  actually owed is refused ("nihil excusandum"), so an excuse cannot
  silently outlive its reason.
- **Found on the way:** the `exspectare` test wrote its receipt IN PLACE
  from a timer thread, so the waiter sometimes read an empty file
  (JSONDecodeError, ABORT of the whole pythonica gate; seen once,
  passed on rerun). Production writers use `.tmp` + rename, so the test
  now does too. A flaky gate on every silva.py commit is exactly this
  slice's kind of pain.
- Plants II (hand, .py): excused gate still added → red; not-owed check
  removed → red; restored → green.

## 2026-10-12 - circulus commissionis T2: stale judge healed (P3)

- `_fabricam_exigere` used to refuse with "iudex fabrica non recens - sana
  fabrica prius" whenever a house judge was stale, and the fix was always
  the same tree-local build (portae T4 attempt 1). Now, if EVERY refusing
  row names a judge in `IUDICES_STRUERE`, commissio runs that judge's
  struere.sh, prints `iudex sanatus: X`, and judges ONCE more
  (`_iudex_sanatus`).
- The commands come from the table, never from the SANANDA recipe that
  fabrica prints: commissio runs nothing that output text tells it to.
- Tests set `IUDICES_STRUERE = {}` for the whole fabrica section and use
  fake builders per case, so a test can never run a real struere.sh. The
  pre-existing "stale compilator refuses" case would otherwise have
  rebuilt bin/compilator for real.
- Live check: one comment appended to lib/portae.c made bin/fabrica stale;
  the precheck rebuilt it (~40 s) and passed on the second judgement.
- Plants II (hand): heal disabled → red; a failed rebuild ignored → red.

## 2026-10-13 — syntaxis: headers compiled alone tolerate unused statics

`silva.planta` refused every plant in include/fons_8x16.h: its
pre-check (`syntaxis`) compiles the planted copy ALONE as a .c with the
house -Werror flags, and a header's `static const` table (or static
function) is necessarily unused there - "unused variable 'fons_8x16'".
Real users include the header; the gates compile it in context. Now a
`.h` adds -Wno-unused-const-variable -Wno-unused-function for the
pre-check only; a genuine error in the header is still reported (both
cases in probatio_silva.py).

## 2026-10-14 — snapshot clones link the compile cache; pythonica 322 s -> 158 s

Measured, not guessed (analytica `sectiones` + hand timing): one
`photographia_materializare` = 13.4 s, of which 11.0 s was clonefile of
the ignored dirs - and 92k of build/'s 112k entries are
`build/aedilis/obiecta`, the compile thesaurus. (clone 0.5, read-tree
2.7, utime mirror 0.4.)

The thesaurus is content-addressed with path-normalized keys (a compile
inside a clone hits it: 0.04 s, abs and rel paths) and writes
atomically (temp + rename, lib/thesaurus.c), so the clone now gets a
SYMLINK to the live store instead of a copy (`_IGNORATA_COMMUNIA`;
`_communia_excidere` splits the containing dir into its children step
by step until the shared path stands alone). Snapshot 13.4 -> 4.9 s.
Trade-off, stated: a gate in a snapshot now writes its new objects into
the live store (same keys live work would write; purge-vs-writer race
costs a miss, never a wrong object - thesaurus worklog). Deleting a
clone (rename + rm -rf / rmtree) never follows the link: live store
still 92001 entries after a delete.

Test-side, in the "portae debitae ... FICTA" group: the real fabrica
judge (3.6 s x 14 fake commits) and photographic umbras are replaced
for the group (both have their own groups: "fabrica ante portas" with
fakes, "photographia"); ficta-octeti's crash test runs
`photographica=False`. Groups: umbra 56 -> 17 s, portae debitae
58 -> 4 s, photographia 14 -> 4 s, fracturae 32 -> 8.7 s.

Plants (hand, suite run each): `_IGNORATA_COMMUNIA = ()` -> red on the
VINCULUM assertion only. First version of plant 2 (`extend(pater ...)`)
HUNG instead of failing - re-adding the parent loops forever; a plant
that hangs proves nothing, replaced with "keep only the first child"
(finite).
Plant 2 (finite): red on the communia unit test and the VINCULUM
assertion. End to end: `porta_umbra('css')` in a snapshot -> 10/10, 18 s.

## 2026-10-14 - judges healed to a fixed point (circulus commissionis II T1)

`_fabricam_exigere` healed a stale judge only ONCE (`_iudex_sanatus`
flag, P3 of the first slice). Seen in the canalis-lectionum T1 commit,
attempt 1: rebuilding bin/fabrica made the NEW fabrica report
"iudex aedilis non recens", and the flag forbade a second heal - refused
after 140 s. Now `_sanati` tracks which judges this call healed: newly
stale judges are healed and the judgment repeats; a judge that was
healed and is STILL stale refuses (the struere did not take - this also
bounds the loop by the size of IUDICES_STRUERE). Test "iudices catena"
(fake fabrica: fabrica stale -> after its heal, aedilis stale -> after
its heal, sane): both healed, two struere calls. Plant: the old
one-shot condition (`not _sanati`) -> that test red, rest green.

## 2026-10-14 - pre-flight heals the owed gates' binaries (circulus commissionis II T2)

New phase `instrumenta portarum` between `portae debitae` and the gates:
`_instrumenta_portarum_sanare` judges every `bin/` binary the running
gates execute (BINARIUM lines) in ONE `bin/fabrica iudicare -machina`
call and heals the STALUM/IGNOTUM ones with one `bin/fabrica sanare`
call - tree-local (an action producing bin/x never installs). Heal
failure refuses before any gate. Why: canalis-lectionum T1 attempt 4
lost ~18 min of passing gates to briar-fumus's own precondition (tree
bin/briar not RECENS).
Wiring trap: tests monkeypatch `silva.portae_debitae`. A first version
called the new parser directly from `_portae_debitas_addere`, bypassing
the fakes - 10 commissio tests went red against the fake fabrica. Now
`portae_debitae` stays the single entry point and leaves the binaries of
its LAST call in `_BINARIA_ULTIMA` (keyed by the paths); a patched fake
leaves nothing, so nothing is healed. Plant: healer never sees a stale
binary -> the two healing tests red.

## 2026-10-14 - regeneration in the commit + the hook before the gates (circulus commissionis II T3)

(a) `_fabricam_exigere`: a STALUM/IGNOTUM generated artifact that is
committed AND among the commit's own paths is regenerated through
`bin/fabrica sanare -machina` and judged again (once, `_regenerata`);
one that is committed but NOT among the paths still refuses with the
recipe (auto-adding would change what is committed). Fran 2026-10-14.
(b) phase `unci` after `fabrica`: the real pre-commit hook runs with
`UNCUS_VIAE=<commit paths> UNCUS_CRIBRUM=1` - examen on .c/.m and
diagnostica on .sh/.css refuse BEFORE the gates instead of inside
`git commit` after all of them. UNCUS_CRIBRUM (new in the hook) applies
the git-mode directory filters to the explicit list, so the rules stay
in the hook (fumus unci XXII). After `fabrica` so regenerated files are
judged too. The hook still runs in `git commit` (backstop for a bare
commit). Plants: regeneration disabled -> 2 tests red; hook called
without the filter -> 1 test red.

## 2026-10-14 - gate order + pre-checks reported together (circulus commissionis II T5)

Phase `ordo portarum` after `instrumenta portarum`: `_portas_ordinare`
asks `bin/fabrica portae ordo -machina` (names passed unnormalised -
`_portae_fabricae(..., normare=False)`), reorders stably (shadow
receipts `.json` stay first), prints `ordo portarum: praeiudicia: ... |
probationes: ...`. Any failure (fabrica missing, rc!=0, a line outside
the contract, missing names) = MONITUM and the given order - ordering
never blocks a commit; the older fake-fabrica tests exercise exactly
that path (their fake answers NOTA). The loop: a red pre-check is
recorded (`praeiudicium X NON sanum - cetera praeiudicia currunt`) and
the loop goes on; before the first test (or at the end) all recorded
pre-check failures raise ONE SilvaError naming each with its acta; a red
test still raises at once. commissio_umbra keeps its own order (not in
this task). Plants: no report-all, no reordering - each red.

## 2026-10-15 - gradus portarum T1-T3 (two tiers of gates)

T1 attempt 2 lost 11 min: a new ordo test expected Python to re-sort,
but the order is fabrica's (the fake prints ficta-m first). Lesson: a
change to probatio_silva.py -> run `silva.porta('pythonica')` BEFORE the
commit (~3.5 min); the commit then reuses the live receipt - but write
docs first, any later tree change makes the receipt stale.

T3 shape: the tier split lives in `_portas_ordinare` because ordo is the
one call that knows genus + gradus + median for every gate; it now runs
BEFORE instrumenta so binaries of dilated gates are not healed.
`_portae_debitas_addere(additae_out=)` stops printing 'addita' itself so
a dilated gate is never announced twice ('addita' then 'DILATA'). A
commit that changes the tier logic must run `plena=True`: under its own
rules it would dilate pythonica.


## 2026-10-15 - T4: an insertion anchored on `def f(` steals f's decorator

The T4 patch inserted `_portas_currere` "before `def commissio(`" -
i.e. BETWEEN `@_cursu_notatum(... 'commissio' ...)` and the def. Python
then decorated `_portas_currere`: the commissio cursus covered only the
gate loop and every phase lost its parent. Nothing crashed; only
probatio_silva's "phases et portae filii commissionis" caught it
(deterministic red). Insert new functions ABOVE a function's decorator
block (or after the function), never by anchoring on its `def` line.

## 2026-10-15 - judge healed, regenerated, stale AGAIN

The lazy-lexing commit was refused in the fabrica phase: the formatter
touched silva_expandere.h -> bin/fabrica healed ('iudex sanatus') ->
silva/amalgama/silva.c regenerated in the commit -> bin/fabrica stale
again (the amalgam is in its closure) -> `_sanati` already held fabrica
-> "sana fabrica prius". The `_sanati` limit exists so a struere that
does not heal cannot loop; a regeneration changes the judge's INPUTS,
so it legitimately needs another heal. Fix: the recursion after a
regeneration passes `_sanati=()`; termination still holds because
regeneration happens once (`_regenerata`). Test 'regeneratio: iudex post
regenerationem iterum stalus -> iterum sanatur, pergit' (hand plant red).
Also: in heredoc-written Python patches, escape `\n` inside the patch's
own string literals (`\\n`) - a raw newline lands in the target file.

## 2026-10-15 — praevia deleted; estimate honours live receipts (…BEN87)

**praevia (dead code).** `_porta_per_fabricam` used to `sanare` a verdict
gate's `build/` inputs before `iudicare`, from a Python regex over
aedificatio.stml (one level deep) - a workaround for `iudicare` judging only
direct inputs. Checked before deleting: the only verdict gate left is
`porta_aedilis`, and its praevia list was EMPTY (toml's index/aurum users
left when suites moved to gradus composites). a12bd04b made `iudicare`
judge the chain (FORTASSE), which covers the case properly; deletion
changes no behaviour today. `_portae_verdictorum()` now returns a set of
names. Limit recorded in the docstring: quick mode does not judge
non-memorabilis generators, so the chain does not pass through them - a
future verdict gate reading the output of such a generator would need
`-plenus` or a memorabilis producer.

**Estimate.** `_portas_ordinare` summed tempora.tsv medians over every
ordered gate, but `_portas_currere` then skipped gates with a valid live
receipt - so the agent habit (run `porta('X')`, commit with `portae=['X']`)
always tripped the 300 s MONITUM (478 s printed for ~1 min of work,
a12bd04b). Now with `recepta=True` (commissio, fusio_probare) a gate whose
every request (name, filter) has a sane `receptum_vivum` counts 0 s, is
marked `[receptum]` in the order line, and the estimate says `N cum recepto
vivo (~0 s)`. Same test as the runner uses, so the two cannot disagree.
Test H2 needs `plena=False` - under the default `plena=True` MONITUM never
prints and "no MONITUM" is vacuous (caught before running). Plant (count
all gates) on a copy outside the tree: 409 s + MONITUM.

## 2026-10-15 — umbra clones: owner tag, expiry, automatic sweep (…PKM86A)

**Leak.** A clone is deleted only with its receipt (`receptum_delere`).
Red receipts keep their clone "for inspection" - forever - and the suite's
own real clones (`porta_umbra('formator-intra')`, commissio_umbra cases)
stay if the suite aborts before cleanup: 14 GB in five clones by 10-14,
8.6 GB of it `ficta-petita` from a pythonica run. `umbrae_purgare()`
existed but nothing called it.

**Trap avoided.** `~/.rhubarb/umbrae` is shared by EVERY worktree, but
`_clones_vivi` read only this tree's `build/portae`: an automatic sweep
from quinta would have judged secunda's red inspection clone an orphan.
So ownership first: `photographia_materializare` writes
`<clone>/.umbra.radix` (owning RADIX) right after `git clone`, and
`_clones_vivi` reads the receipts/pendens of every OWNER's
`build/portae`. Owner tree gone = orphan. Untagged clones (trees still on
old code until they merge this) are kept while younger than
UMBRA_EXSPIRATIO (3 days) - their tree is unknown.

**Expiry.** `umbrae_purgare` deletes THIS tree's umbra receipts (with
photographia) finished more than 3 days ago, together with their clone
(`receptum_delere`). Other trees' receipts are never deleted here - each
owner sweeps its own.

**Automatic.** `porta_umbra` (photographic) calls `umbrae_purgare()`
before materializing - clones only pile up when new ones are made, so
that is where disk is reclaimed; one line only when something is removed.
Also: a half-made clone (read-tree / ignored-copy failure) is now deleted
before re-raising.

**Tests.** Hermetic orphan group gained: other tree with receipt (kept),
owner gone (orphan), untagged old/recent (orphan/kept), own red receipt
4 days old (receipt + clone deleted) vs recent (kept), other tree's
receipt never deleted. Existing clones now carry an owner tag so each
protection is tested on its own merits, not via the untagged grace
period. Plants on silva.py copies: ignore owner / drop age rule / drop
expiry - each turns its assertions red.

## 2026-10-23 — translatio receptorum T4: shadow in `_portas_currere`

Spec project-specs/translatio-receptorum-spec.md §III; decretum …DC4A8Z.

**What it does.**
- Once per pass, `_umbram_incipere` calls `bin/fabrica portae translatio -machina`. It passes every unfiltered gate and its record from `build/portae/translatio/<g>.json`.
- It prints one summary line, then before each gate either `umbra translationis: X portaretur (causa)` or `X curreret (genus: causa)`.
- **The gate runs regardless.** Verdicts are never touched.
- After the run, `_umbram_post` appends to `build/portae/translatio_umbra.tsv`: time, attempt, gate, decision b, decision a, cause, sana, cursa, seconds, dissensus.
- A gate that would be carried but went red prints `UMBRA TRANSLATIONIS DISSENSUS`.

**Attempt (scope a).** Merge passes are the ones with `pergere`: `fusio:<merge-base HEAD main>`. Commit passes: `commissio:<HEAD>`, so retries of one commit share it. Scope (b) is the C decision as is. Scope (a) is the same, except a record from another attempt makes it `nullum`. That's a string compare, the only decision logic in Python.

**When a record is written:** only after a green, non-stale run whose live receipt's sigillum equals the sigillum at the START of the pass. That proves the tree the CLI hashed is the one the gate judged. Fabrica-routed gates (composites, aedilis) write no live receipt, so they get no record; they're `numquam` anyway.

**Off switch.** `PORTAE_TRANSLATIO_UMBRA=0` turns the shadow off. probatio_silva.py sets it globally, because its fake gates have no `<porta>` annotation and the C side would refuse the registry. Its own section turns the shadow on with a faked `_translationes_umbrae`, and checks the real contract parser against the real CLI with the fakes removed from PORTAE.

**Plants**, via silva.planta with that section as the gate, each red and reverted green: DISSENSUS detection off; a record written for a red gate; the off switch ignored; scope a ignored.

**Live run** (vexilla, sonda, radix, twice):
- pass 1: nullum, nullum, numquam;
- pass 2: vexilla and sonda "portaretur (nulla via mutata)", radix numquam.

All of them ran both times. Full pythonica suite: green, 3.5 min.

## 2026-10-23 — pythonica split: pura (probatio_silva.py) + arboris (probatio_silva_arboris.py)

Option 1 of the composite discussion (desideratum …VXWK8: the real fabrica migration comes later). Gate `pythonica-arboris` added.

**How the split was chosen.**
- Ran the suite with FABRICA_LECTIONES. Every `_grex` wrote a `G\t<nomen>` marker into the trace via a scratch runner that patched `_grex` in memory, with no repo change.
- Sections were then classified by how many tracked files they read.
- 7 groups sweep the live tree, plus the consilium checks and the umbra real-CLI check:
  - lint latinus, probatio_currere, oraculum md, vocabula;
  - the VIVUM tail of the portae involucrum;
  - portae_debitae.sh VIVA.
- The ~27 groups showing exactly 385 reads are one tool-rebuild staleness scan (silva fontes/instrumenta + include). That is dependence on tool SOURCES, not on the tree.
- An AST pass (top-level names defined/used per block) showed the live groups were nearly self-contained. Only ACTA_RADIX and imports were shared, so the code moved verbatim.

**Layout.**
- `probatio_communia.py`: the shared preamble, with `__all__` listing every non-dunder name so `_grex`/`_GREX` survive the star import, plus ACTA_RADIX.
- `_abortum` now names the RUNNING script (sys.argv[0]) and `SIGNUM`: 'PYTHONICA' or 'PYTHONICA ARBORIS'.
- `probare.sh [-arboris]`, with two `<porta>` lines.

**Proof.**
- Check names before vs after, as a multiset: 597 = 597. The only differences are titles embedding timings, run ids, or an interleaved stderr line.
- Both halves green, directly and through silva.porta.
- The hermetic half was re-traced alone: 586 tracked reads, all tool closures. That gave its `legit` (include/*, lib/*.c, the front-end fontes/instrumenta, *unitas.stml, *aedificatio.stml, 6 exact files). The live half keeps `legit="*"`.

**Cost / benefit, measured:**
- pura 197 s + arboris 72 s, against 214 s before as one file. That's a second process and the duplicated preamble (+ noise), so a first merge pass costs roughly +1 min.
- Under A, pura is carried for golden fixtures, docs and scripts outside its tool sources, saving ~3.3 min on such reruns.

## 2026-10-23 — commissio refuses when the owed gates can't be computed (park …CYF3PX)

**Before.** `_portae_debitas_addere` caught the SilvaError from `portae_debitae` (RECUSATIO of the declarations, bin/fabrica missing or broken), printed "MONITUM … portae petitae solae", and carried on with the requested gates only.
- 2026-10-20 a commit with an unregistered `<porta>` title went through with NO gates, where ~19 were owed.
- A gate that degrades to "nothing" is a dead gate.

**After.** It raises SilvaError BEFORE any gate runs, naming the cause, a remedy (registry key in pythonica/silva.py, ./tools/fabrica_struere.sh) and the deliberate escape `sine_debitis='<causa>'`, which is printed. This covers commissio, commissio_umbra and fusio_probare (one function). Decision …SQ2Q4C ("warn, don't refuse") presupposes a KNOWN owed set, so a failed computation falls outside it.

**Found by the change: the hermetic tests had been riding the hole.** The suite-wide fake bin/fabrica printed one NOTA line for EVERY subcommand, so `portae debitae` broke on "linea extra contractum" and every hermetic commissio quietly ran "petitae solae". The default fake (`_fabrica_ficta_ordinaria` in probatio_communia.py) now answers `portae …` with an empty contract: owed gates computable, and none.

**Test V** rewritten:
- an uncomputable owed set → refusal naming the cause and the escape; the requested gate does NOT run (its own marker file);
- `sine_debitis` → printed, and the commit proceeds.

**Plant**, by hand (silva.planta can't anchor in .py, park …4Z416NN): put the old `return list(portae)` back → red at exactly that assertion; restored with cp + touch → green. Both halves of the suite green.

## 2026-10-24 — fusio_probare heals stale producers before praeiudicia (park …J1AJ5V2)

The 10-23 merge's first fusio_probare stopped at praeiudicium generata: compile_tests_fontes_generata.sh
FORTASSE because the speculum_hospes capsule (build/, not committed) was stale. Since b71fcc72 the
capsule embeds the commit time, so it is stale after EVERY commit. commissio heals stale
producers before its gates (`_fabricam_exigere` -> `_consilium_producentium` -> `consilium
-agere`); fusio_probare only healed gate instruments.

New `_producentes_fusionis_sanare()` (phase 'producentes', after instruments, before gates):
`bin/fabrica iudicare -plenus -omnia -machina` (the SAME scope as the generata gate, not -tacta:
a branch need not touch the capsule's consumers); if committed artifacts are STALUM/IGNOTUM/
FORTASSE, the same `_consilium_producentium` plan (uncommitted producers only, policy-judged)
runs via `_consilium_agere`. Unlike `_fabricam_exigere` it never regenerates COMMITTED
artifacts (fusio judges the committed tree). A failed plan is a MONITUM, not an error: the
heal is a convenience, and the generata gate judges the real state right after. Observed live:
the plan healed speculum (enough for generata) while its corpus_silicis step was refused
"extra propositum" (park …AG7); raising would have blocked a merge that was actually fine.
Tests: five cases on the step itself + case L asserts the call happens once before any gate.

## 2026-10-24 — heal-plan step footprints come from fabrica (park …AG7)

`_gradus_sanationis` no longer trusts bin/* build/* alone: `_vestigia_sanandi` asks
`bin/fabrica sanare -vestigium X...` (declared exitus + vestigia of X's scope and all judges'
scopes, computed in C) once per plan and adds those patterns to each step. Out-of-tree targets
('~', '/') skip the query - the consilium policy rules judge them. A failing query raises
SilvaError (an old bin/fabrica without -vestigium says so). Detail: lib/fabrica.worklog.md.

## 2026-10-30 — gate receipts keyed on content, survive the commit (budget B1 E1)

Fran's ruling: the merge check re-running commit-tier gates on identical
content is NOT meant as a second proof or a flake hunt. In the measured
merge, 18 gates (246 s) passed inside `commissio` and then ran again in
`fusio_probare`, only because `sigillum_arboris()` hashed `HEAD` and
`recepta_viva_delere()` wiped every live receipt after each commit.

Now `_sigillum_contenti()` = the git tree of the tracked files as they
are on disk plus the new non-ignored files with their contents
(VETITAE excluded as before). The tree comes from a COPY of the real
index (so the stat cache keeps it fast, ~0.3 s), `add -u`, then
`write-tree`. A commit doesn't change content, so the seal is the same
before and after, receipts survive, and `fusio_probare` prints "non
iterum cursa" for them. After a commit, `recepta_viva_rancida_delere()`
removes only the receipts that are no longer valid.

Exceptions, from an audit of all 57 annotated gate scripts and of
fabrica's git reads:
- `PORTAE_CAPUT` = unci (git read-tree HEAD), formator-delta (`-delta
  HEAD` on a tracked file), aequivalentia (git diff basis). These seal
  HEAD too, so they always re-run after a commit.
- Gates that read `git ls-files` (vexilla, unitates, generata, sera,
  diagnostica), plus fabrica's tracked-path snapshot: a new file is
  hashed as "new" while untracked and as part of the tree once
  committed. A commit that starts tracking files therefore changes the
  seal, and every gate re-runs. Deliberately conservative.
- fabrica's `repositorium:commissum` key: no action in any
  aedificatio.stml uses it today. If one ever does, its gate joins
  PORTAE_CAPUT.
- A mid-merge index with conflict entries: write-tree fails and we
  fall back to the old seal (HEAD + diff). That can only be stricter.

Test: temp repo. Commit keeps the seal; unci's seal changes; edited
content changes it; a newly tracked file changes it. Plant: HEAD in
every seal → "commissio contentum non mutat" FRACTUM.

## 2026-10-30 — fusio_probare: heal producers BEFORE judging gate binaries (park …XPBJD)

In the 20f603f1 merge check, briar-fumus refused to start ("bin/briar
... non RECENS") although the pre-gate phase had just printed
"instrumenta portarum: 23 recentia". The order was the bug:
`fusio_probare` judged and healed the gate binaries first, then ran
`_producentes_fusionis_sanare`, which regenerated
build/capsula_corpus_silicis.c (in briar's closure) and with it made
bin/briar stale again. A later gate happened to heal briar mid-run (the
binaries were fresh again when the run ended). `commissio` already had
the right order (producers in its fabrica phase, gate binaries after).
Swapped the two phases in fusio_probare. Test L now records phase order.
Plant: original order → "producentes PRIMUM, deinde instrumenta" FRACTUM.

Correction to a first guess: name mapping is NOT a problem. lib/portae.c
already adds the hyphen variant (tools/briar_spectator.c →
bin/briar-spectator) as a second candidate.

Tooling note: `silva.planta(..., tolerans='spatia')` on a multi-line
Python anchor re-flowed the indentation and produced an IndentationError
("signum absens"), which is not a valid plant. For Python files, hand-plant
with an exact replace plus backup/restore.

## 2026-11-02 — budget B2 J4: content seal once per receipt sweep + clean-tree fast path

`recepta_viva()` (run by `recepta_viva_rancida_delere` after EVERY
commit, and by fusio) sealed the whole tree once PER RECEIPT
(~130 ms each: rev-parse --git-path, add -u into a temp index,
write-tree, ls-files -o). Now a `_SigillaLectionis` object computes the
content seal (and HEAD, for PORTAE_CAPUT gates) lazily ONCE per sweep and
`receptum_vivum`/`receptum_validum` take it via `sigilla=`. Exactly
equivalent: no subprocess runs between the iterations. Lifetime = one
sweep, never cached across calls (plant: memo shared across instances ->
"recepta_viva: arbor mutata = rancidum" FRACTUM). portae_pendentes uses
the same object. Quinta, 7 receipts: 1.04 -> 0.20 s per sweep (scales
linearly: ~62 receipts -> ~8 s saved per commit).

Clean-tree fast path in `_sigillum_contenti(celeriter=True)`:
`git --no-optional-locks status --porcelain -z --untracked-files=normal`
empty => index == HEAD, tracked files unchanged, no non-ignored new
files => the temp-index write-tree IS HEAD^{tree} and novae is empty, so
the seal is sha256('arbor ' + HEAD^{tree}) — byte-identical to the full
path. Tests compare celeriter vs full on a clean repo, with an untracked
file, and with an index-only change. Plant `--untracked-files=no` ->
"plagula nova non ignorata - via munda non sumitur" FRACTUM. Gain is small
and noisy (clean main ~80-120 vs 120-180 ms); on a dirty tree it COSTS the
status call (~58 ms) on top. `--no-optional-locks` keeps status from
rewriting the real index.

`git rev-parse --git-path index` is cached per cwd (_VIAE_INDICIS).

Not done (analyst's (b)): handing gate i's post-run seal to gate i+1's
receipt check. It would have to be threaded through _porta_cruda,
_porta_per_fabricam and _porta_per_gradum, and any Python-side write to a
tracked file between gates (planta writes plants in-process!) would make
a reused seal lie. Revisit only with explicit threading, never a global
memo.

## 2026-11-11 — commissio refuses MEMORIA NEGATA (declaration broken)

Two commits in the walker sweep (708a10ae6, 4c8b93793) left the `generata`
gate red and nobody saw it until a third commit owed that gate. First
reading was "gate coverage gap: tool sources don't owe generata". Wrong:
`_fabricam_exigere` already runs `bin/fabrica iudicare -plenus -tacta` over
the touched paths, and fabrica follows the declared `<ingressus>` edges, so
the right artifacts WERE judged at commit time (12 for
tools/capsula_generare.c). The hole was in reporting: a memorable action
whose regeneration reads something undeclared comes back as status `RECENS`
with cause `MEMORIA NEGATA ...` and exit 0. generata_iudicare.sh reads the
cause; commissio only looked at the exit code and printed the last line.

Fix: `_fabricam_exigere` scans IUDICIUM rows for a cause starting
`MEMORIA NEGATA` and raises (DECLARATIO FRACTA), committed artifact or not
(a broken declaration is not staleness; "non commissa non obstant" does not
apply). Reproduced live first: removed the tessera.h `<ingressus>` from
tessera/aedificatio.stml -> `-tacta tessera/amalgamare.sh` printed the
refusal with rc 0; with the fix commissio refuses, restored -> passes.
Three cases in probatio_silva.py (committed, not committed, plain `memoria`
passes); plant (prefix changed) -> 2 FRACTUM.

Not covered: an action whose generator runs a tool that is not a declared
input (nexus_percursus.c behind silva/nexus.sh). Since b07236ea7 the corpus
action no longer runs the indexer under the book, so left alone.

## 2026-11-12 — the new MEMORIA NEGATA refusal caught two on its first day

The officina area of the fopen sweep was refused at commit:
`excludenda_officina` (tools/amalgama_excludenda_generare.sh) reads
officina/amalgama/officina.h undeclared. `generata` had been green because
the action's memo was hit - the refusal only shows when the key changes and
the action really regenerates. So a green `generata` does NOT mean no
undeclared reads; `bin/fabrica iudicare -plenus -omnia -machina -audit`
(88 s here; GENERATA_AUDITUS=1 for the gate) regenerates every memorable
action and does. Ran it: one more, `excludenda_tessera` reading tessera.h.
Both declared; second audit: 0 MEMORIA NEGATA (193 recentia, 9 stala all
~/.bin installs a worktree cannot heal).

## 2026-12-08 — planta has a time limit (`mora`, PENDET)

A plant that makes the program loop for ever kept the gate, and the
mutated source on disk, for as long as nobody looked (officina:
22 h 45 min, then 4 days 9 h). `silva.planta(..., mora=None)` now
bounds each gate run (default `PLANTA_MORA`, 1800 s). `_Vigil` is a
watchdog thread: it snapshots the descendants of this Python process
(`ps -axo pid=,ppid=`) before the gate, and on expiry sends SIGKILL
to every descendant that was not in the snapshot, every 0.2 s until
the gate returns (a killed runner script may let the gate start its
next step). planta then raises `SilvaError('planta PENDET (cum planta
| post reversionem): ...')` after restoring the source. PENDET is a
third outcome: the plant proves nothing, rewrite the mutant.

Why descendants and not a timeout in `_curre`: gates spawn through
several paths (bin/fabrica, raw subprocess.run). Limits: a process
that was re-parented to launchd before the first kill pass is not
found (the first pass kills a whole snapshot at once, so a waiting
parent and its child both go); a legatus helper born DURING the gate
would be killed (one born before is in the snapshot and survives).
A long gate (the full officina runner, the sweep) needs a larger
`mora` passed explicitly.
