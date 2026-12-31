# communio_applicatio worklog

## 2026-11-10 - T1: core extracted from pictor_communio (plan project-specs/communio-applicatio-plan.md)

The library is built BESIDE `lib/pictor_communio.c`, which is untouched
until T4 (plan C2). Until then the two files duplicate the core on
purpose; do not "fix" one without the other.

What moved in T1 (ported line for line, `pc` -> `ca`): token file and
`inscripta`, client creation / restart after revocation (`incipere`),
`excitare`, 401 handling (`_recusatam_tractare`), the device-list GET
with its single-flight + `index_iterum` rule and the "own device not in
the list yet" retry (M ms, V times), `auctor` / `persona`, `moram_ponere`,
`status`, `claudere`, and the whole sign-in block. `_nuntiare` is now
just the app's `mutata` hook - the montatio refresh stays in pictor.

Differences from the pictor code, all deliberate:

- **Unknown device (C3).** pictor asked `pictor_documenta_aliena_
  enumerare` which foreign replicas it shows. The library asks the app
  through the `replicae` hook (Xar of chorda) after every arrival and
  refetches the list when one is missing from the cached list. Hook NIHIL
  = no check (list refreshed only on start / wake).
- **Formae are copied** at `aperire` (C4): thema/clavis <= CXXVIII, unus/
  plures <= CCLVI, mora_s <= MMMDC, else NIHIL. A NIHIL string is "" (a
  sync-only app has no topic). They are stored but not used until T2.
- **clausa guards.** `_recusatam_tractare` and `_advenerunt` return when
  closed, and code after a hook call re-checks `clausa`. Groundwork for
  T2's "claudere in unco"; in T1 nothing can reach them closed.

Test fixture: the in-process server world moved to
`probationes/communio_orbis.h`. `orbem_parare(o, piscina, praefixum)`
takes the arena (examen checks a header standalone, so it cannot lean on
the including file's static `piscina`), and Orbis carries `civis_a` /
`civis_b` so a test can add a device later.

Test "apparatus novus in itinere" (Review Focus 5): `VeredariusTenens`
(local to the suite) counts `/communio/apparatus` GETs and can hold a
reply. The reply is held BEFORE device C is registered, so the held list
lacks C; C's act reaches A meanwhile -> exactly one more GET after the
release. Proven by plant: `index_iterum = FALSUM` in `_indicem_petere`
-> the section fails at "Amanda · iPad"; restored -> green.

`(vacuum)veredarius_pulsus_corpus;` in the suite's `_parare` is a
placeholder: the helper is `interior` in veredarius_pulsus.h and unused
until T2 reads push events (-Wunused-function). Remove it in T2.

## 2026-11-16 - T2: push (registration, events, Notify now) and taps

Ported from `lib/pictor_communio.c`: `_eventum_nuntiare`, `_missa`,
`_pulsum_inscribere`, `_pulsus_signum`, `_pulsum_petere`, the tap block,
`pulsum_parare` (without the wake registration - T3), `pulsum_statim`,
`tactus_moram_ponere`. `incipere` now sets the `missa` callback and
registers push for every new client; sign-in (INSCRIPTA) asks the shell
for permission. The header includes `testa_cursus.h` (C9). The copied
formae strings are used here for the first time (event key, topic,
texts, quiet period; the tap key compared against `formae.clavis`).

**C6 mapping** (pictor site -> hook call):

| pictor today | library |
|---|---|
| `_gregem_temptare(res, FALSUM, VERUM)` on a tap | `(res, PRIMUS)`; FALSUM = not all known |
| `_gregem_temptare(NIHIL, ..)` for `plures` / no ids | `(NIHIL, PRIMUS)` |
| `onerans = VERUM` + `_gregem_temptare(NIHIL, ..)` | `(NIHIL, EXSPECTANS)` |
| `_gregem_temptare(res, VERUM, VERUM)` after an arrival | `(res, ITERUM)` |
| timer: `onerans = FALSUM` + `_gregem_temptare(res, VERUM, FALSUM)` | `(res, ULTIMUS)` |
| `onerans = FALSUM` in `_tactum_finire` (success, new tap, close) | `(NIHIL, FINIS)` |

Differences from pictor, on purpose:
- FINIS is called only when a wait was actually alive (`tactus_res`
  set). pictor cleared `onerans` unconditionally, which is idempotent;
  for a hook, a FINIS with nothing to finish would be noise.
- If the scratch for the waiting ids cannot be allocated, the hook gets
  `(NIHIL, PRIMUS)` (summary without a loading line) instead of
  EXSPECTANS - same as pictor's `onerans = tactus_res != NIHIL`.
- No hook (`tactus` NIHIL) -> a tap is ignored (pictor: no montatio).
- `_missa` does nothing without a `res_actorum` hook (sync-only app).

**Closing from inside a hook** (Review Focus 2). `claudere` stays
synchronous: when it returns everything is closed. What makes that safe:
- every hook call in the library is followed by a `clausa` check before
  the library touches its own state again (tap scratch, timers, index);
- `claudere` first ends a live tap wait (FINIS - which may itself close,
  hence the re-check right after), then sets `clausa`, then frees.
- Only `mutata` and `tactus` may close. `res_actorum` and `replicae` are
  queries and must not: they run inside the client's own `missa` /
  `advenerunt` callbacks, and `communio_cliens.c` `_acta_missa` goes on
  to `_ascensum_cyclus` after `missa` returns without checking `currit`
  (it would touch a destroyed arena). The header says so.
- Read of `communio_cliens.c` for the paths `mutata` / `tactus` ride on:
  `_importare` checks `currit` after `advenerunt` on the normal path;
  `_defectus` returns right after the 401 callback. One path is NOT
  clean: `_importare` on an import FAILURE calls `advenerunt` and then
  `_defectus`, which arms a retry timer on the just-destroyed client.
  The timer is harmless while the client's memory lives (`_semita_cyclus`
  checks `currit`), but it is armed after destroy. Not fixed here (the
  plan keeps `communio_cliens` unchanged); noted for the T5 review.
- A close from inside EXSPECTANS delivers FINIS re-entrantly (inside the
  same hook call). Tested; an app that closes there must expect it.

Tests (suite now 12 sections, 218 checks): "pulsus eventus" (also: a new
client after revocation registers again, the shell is not asked twice),
"tactus" (also: new tap during a wait -> FINIS then PRIMUS, old timer
gone; close during a wait -> FINIS, nothing after), "formae copiatae",
"sine uncis", "claudere in unco" (mutata closes inside `advenerunt` with
a tap waiting; tactus closes inside EXSPECTANS).

A test expectation I had wrong first: a sync-only app (no `replicae`
hook) does not learn a device that bound its replica after the first
list fetch until the next start / wake (C3). The test now wakes A once.

Plants (silva.planta, all red, file restored byte-identical): incipere
without `_pulsum_inscribere`; FINIS after ULTIMUS; `_nuntiare` without
the `clausa` guard; `_missa` without the NIHIL-hook guard (crash);
statim sent as not-statim; foreign tap key accepted.

## 2026-11-16 - T3: background wake window

Ported the tergum block from `lib/pictor_communio.c` (`_excitationem_
finire`, `_inspectionem_armare`, `_excitationem_inspicere`,
`_excitationis_terminus`, `_excitatio`) keyed on `formae.clavis`, plus
`communio_applicatio_excitationis_terminum_ponere`. `pulsum_parare` now
also registers the wake handler when the shell offers one. The model
(first arrival notes `recepta` and arms the deadline; every arrival
re-notes `tractiones_vacuae`; IV pending finishes at most; mora 0 during
the window and restored to the set mora or `COMMUNIO_MORA_ORDINARIA`
after) is unchanged - see lib/pictor_communio.worklog.md 2026-11-05.

New behavior compared with pictor (Review Focus 1): a refused token
(401) ends an open window at once (DEFECTUS) and ends a waiting tap
(hook FINIS) inside `_recusatam_tractare`, before the `mutata` hook.
pictor left the window to its C ms inspection and the tap to its XV s
timer. `claudere` ends the window too (as pictor did), after `clausa` is
set, so the shell's finish callback cannot re-enter an open library.

Small difference: `_excitationem_finire` restores the mora only when a
window was actually open. pictor restored it on every call; with no
window open the mora already has that value, so the result is the same,
and a stopped client is not touched.

Tests (14 sections, 308 checks): "excitatio (tergum)" - the nine pictor
steps with the fake app (A on its own reactor = asleep until the push),
plus: closed library -> DEFECTUS at once, and a window open at close ->
DEFECTUS from `claudere`. "revocatus in fenestra": the server revokes,
a tap waits and a window opens before the client hears of it; on the
401 the window gets DEFECTUS, the tap hook gets FINIS, `mutata` fires
once, then nothing for D ms.

Baseline fix in my port: A already holds some of B's records after the
start-up exchange (pictor counted pictures, the fake app counts
records), so "nova" compares before / after instead of expecting zero.

Plants (silva.planta, restored byte-identical): 401 without the tap
FINIS; mora not restored; `>=` in the recepta comparison; `claudere`
not ending the window; foreign key accepted; set deadline ignored - all
red. SURVIVOR: "a second wake does not re-note `tractiones_vacuae`"
stays green. The ported "duae excitationes" step never polls A between
the two pushes, so one catch-up pull brings both records either way.
pictor's own suite has the same gap (its worklog lists no mutation
check for C5). Not strengthened here (the brief says port step for
step); noted for the T5 review.

## 2026-11-16 - T4: pictor is the first client

`lib/pictor_communio.c` now wraps this library (1,467 -> 534 lines); see
lib/pictor_communio.worklog.md of the same date for what stayed there
and the four small behavior differences. pictor's two suites pass with
one assertion relaxed (a shell-context identity check).

## 2026-11-16 - T5: final review, one fix

A fresh reviewer read the four commits against the original pictor file.
No Critical finding; pictor's behavior judged preserved. One Important
finding, fixed:

**A hook that calls `incipere` / `excitare` during an arrival
double-started the pull.** `mutata` and `tactus` (ITERUM) run inside the
client's `advenerunt`, which runs inside `_importare`. `excitare` called
`communio_cliens_renovare`, which stops and restarts the down lane (new
request, lane arena reset). Back in `_importare` the client then carried
on as if nothing had happened: a spurious `tractiones_vacuae++` and,
with production mora, a second pull while the first was in flight (its
handle overwritten). pictor never did this (its hooks do not call
`excitare`), but "on change, make sure sync runs" is the first thing the
next app would write. Fix: `in_cliente` depth counter around the bodies
of `_advenerunt` and the `res_actorum` call in `_missa`; while it is
set, `excitare` skips `communio_cliens_renovare` (the client is alive
and continues its own cycle) and still wakes a pending sign-in and asks
for the device list. Test "incipere in unco": A on production mora
(XXV), `mutata` calls `incipere` when B's record arrives; exactly one
new pull and no extra empty-pull count. RED before the fix (two pulls,
count + 1), GREEN after; outside a hook `excitare` still renews.

The header now states both hook rules: close only from `mutata` /
`tactus`; `incipere` / `excitare` allowed from hooks; the arena must
outlive the reactor's pending timers.

Deferred (ledger note, not fixed):
- timers armed after a close from inside a hook, in `communio_cliens.c`
  (import-failure retry; three sign-in sites after `_gradum_ponere`) -
  no-ops while the arena lives;
- FINIS can follow ULTIMUS if the hook closes inside ULTIMUS;
- a tap on a revoked device shows the loading line for XV s (as before);
- the session token is copied into `ca->scheda` un-wiped, and the client
  does not wipe its copy of the device push token (both as before);
- test gaps: close from inside ITERUM / ULTIMUS / FINIS / PRIMUS and
  from `mutata` on the index, sign-in and 401 paths (read clean, not
  tested); the fixed 40-poll wait for the ULTIMUS timer; fixed /tmp
  names; the surviving "second wake re-notes" plant.

## 2026-11-17 - three deferred minors tied up (Fran: "lets go ahead with 1-3")

1. **ULTIMUS is the last word.** `_tactus_hora` now takes the waiting
   ids into a local and clears `ca->tactus_res` BEFORE calling the hook,
   so a hook that closes the library inside ULTIMUS no longer gets a
   FINIS on top (close calls `_tactum_finire(ca, VERUM)`, which sends
   FINIS only while a wait is alive). RED before (four calls), GREEN
   after (three). Header: no call follows ULTIMUS for the same tap, and
   `res` is valid until the hook returns OR closes the library - after
   a close from the hook it must not be read (close frees the scratch
   arena the ids live in; the same was already true for ITERUM). I did
   not make `res` survive the close: there is no way to turn a read of
   freed memory red in this suite, so the rule is written down instead.
2. **Close from inside every tap mode** - new section "claudere in
   modis tactus": PRIMUS (no ids; unknown id -> no EXSPECTANS after),
   ITERUM (FINIS delivered inside, nothing after), ULTIMUS, FINIS
   (second tap: no PRIMUS after; ITERUM that opened: no `mutata`
   after). Only ULTIMUS was wrong. The fake app's `claudere_exspectans`
   became `claudere_in_tactu` + `claudere_modus`.
3. **Second wake re-notes the empty-pull baseline (C5)** - new step in
   "excitatio (tergum)". Wake 1 with nothing new, drive A just until
   its empty pull lands (before the C ms inspection; retried up to V
   times on a slow machine), B writes and sends, A sleeps CL ms (the
   inspection is now overdue), wake 2, ONE poll of A alone (the server
   has not answered yet): the window must still be open. The first
   version of this step did not sleep and let both reactors run; the
   new pull finished before the inspection fired and the plant stayed
   green - the overdue inspection is what makes the old baseline bite.

Plants, all red, file restored identical: ULTIMUS detach removed;
baseline noted only on the first wake; `clausa` not checked after FINIS
in `_pulsus_tactus`; `clausa` not checked after PRIMUS. Not planted
(no observable difference, guarded again further down): the `clausa`
checks after ITERUM and after ULTIMUS. Suite XVI/XVI (CCCLXX) three
times.

Still deferred: timers armed by `communio_cliens` after a close from a
hook; XV s loading line on a revoked device; un-wiped token copies;
fixed 40-poll wait and fixed /tmp names in tests; close from `mutata`
on the index, sign-in and 401 paths untested.

## 2026-11-17 - status shows "revoked" when the 401 came from the device list

`communio_applicatio_status` returned the client's status untouched.
When the 401 arrives on the library's own device-list request (GET
/communio/apparatus) the library stops the client and deletes the token
file, but the client never saw a 401 itself, so `status.recusata` stayed
FALSUM. Now the library's own flag is OR-ed in while a client exists
(after close the status is all zero, as before). Pre-existing in
`pictor_communio.c`; kept during the extraction (no behaviour change),
fixed now as its own change.

Nobody outside the tests reads `status.recusata` today - pictor shows
the sign-in screen from `inscripta`, which was already right. I had
described this to Fran as visible in the status line; it is not. It is
an API inconsistency the next app could trip over.

Test "revocatus per indicem": a transport that lets ONLY the list
request through (every client request fails locally), device revoked
before start. My first version only failed the client's pulls; the
client's own bind request (POST /communio/apparatus) got the 401 and
the test passed without the fix. RED with the isolating transport,
GREEN after; XVII/XVII (CCCLXXXI) three times.

## 2026-12-31: the step "ITERUM claudit" lost a race against its own touch

Failed once in a complete Mac run (`fa.clausit`, load about 5), then 15 of 15
green. The touch of this step lived 200 ms; the resource from B had to arrive
in that time. If it comes later the hook gets ULTIMUS, not ITERUM, and never
closes. Shown by setting the life to 1 ms: the same check fails every time.
The step now gives the touch 5 s. Only the test changed.
