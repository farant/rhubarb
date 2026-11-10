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
