# census_nativus worklog

## 2026-12-01 — born (officina M5b II.4)

`./officina/census_nativus.sh` loads the cursor's world (same
lexicon, bibliothecae_mundum_totum, the non-suite .c files under
probationes/), links it, and asks the native backend to compile
every function. One line per root cause of refusal, then
`=== CENSUS NATIVUS: N compilatae | M recusatae / K (P%) ===`.
Options: `-tsv <via>` (modulus, functio, sententia, causa, radix),
`-minimum <P>` (exit 1 below P percent), `-fons <via>` (one-file
world, for tests). Whole world: about 12 s.

Decisions and things that were not obvious:

- **Own dorsum, not machinula_nativum_compilare.** The machinula
  compiles by NAME; static functions share names across modules
  (`_radix`, `_ch`). The census compiles by conexio function index
  through `officina_dorsum_compilare`. A machinula is still created
  first and then left alone: `machinula_creare` is what rewrites
  known decipulae into AEDIFICATUM descriptors - without it every
  libc call would read as an absent callee.
- **Root cause is found by walking, not by parsing names.** The
  backend's text `vocat $x interpretatum` names the callee (cut at
  80 bytes). The census finds that callee among the caller's own
  direct calls, resolved through the CALLER's module
  (`conexio_symbolum_globale`), so same-named statics elsewhere are
  never confused. Then: a world function that is itself refused ->
  its root; a function already on the chain -> `recursio mutua`; not
  a function of the world -> `vocatum absens: x`.
- **`vocatum absens`, not "aedificatum absens".** The census cannot
  tell a host function without a built-in from a house function
  outside the world (vendor sqlite/bearssl, .m files, the two
  oversized data files). The label is true of both.
- **A function is counted under the FIRST refused callee the backend
  meets.** Releasing `close` will free some functions and move others
  to their next cause. The table orders work; it does not promise
  how much each fix releases.
- The backend does not remember refusals, so a refused callee is
  re-attempted for each caller. Cheap enough at this size.
- Cause text is the backend's, unchanged. Task 9 splits the text for
  a host function from the text for a house function; the root rule
  here will then be simpler.
- The launcher's source list equals the cursor's
  (census_nativus_fontes_generata.sh, by aedilis).
- Logs of a fabrica run must not be written inside the tree (met in
  II.3); the tool itself writes only where `-tsv` points.

First whole-world table (2026-12-01, tree at 340dfbf91 + this task):
10,094 compiled | 2,974 refused / 13,068 (77.2%). Not comparable with
the 11-14 hand count (6,754 / 7,926): the world grew.

| root cause | functions |
|---|---|
| operatio aequalis nondum nativa (narrow compare) | 1134 |
| vocatum absens, host functions (55 names) | 816 |
| vocatum absens, vendor sqlite | 542 |
| recursio mutua | 299 |
| vocatum absens, vendor bearssl | 121 |
| vocatum absens, house code outside the world | 35 |
| dorsum: argumenta nimia | 12 |
| operatio addere nondum nativa | 6 |
| other backend refusals | 9 |

Host functions, by functions stopped: close 474, clock_gettime 67,
qsort 49, sscanf 43, poll 20, open 16, pipe 15, killpg 14,
getaddrinfo 13, socket 10, strpbrk 9, write 6, atan2 5, fcntl 5,
accept 4, read 4, system 4, __atomic_load_n 4, ferror 3, inet_pton
3, log10 3, sigemptyset 3, then 33 names at 2 or 1.

Tests: lanceatores "census nativus fixi" (fixture
fixa/nativum/census.c, exact output), "census nativus usus",
"census nativus mundi". Plants: refused counted as compiled;
`-minimum` compares the wrong way; root not propagated - all red,
source IDEM.

Same day: the first commit attempt was refused by gate `vexilla`
(check VI): the launcher, copied from cursor.sh, carried hand-written
`-I` roots, and a NEW script may not (cursor.sh is in the old debt
table, tools/radices_manu.tsv). The launcher now takes its roots
from `vexilla_radices`. Copying an old launcher copies its debts.
