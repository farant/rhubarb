# silva_lexicon_hospitis worklog

## 2026-12-15 - born (officina M6 stage 1, task I.3)

The system lexicon (systema_posix.h) is Darwin arm64 shaped. This
module composes it with a per-host supplement (systema_linux.h),
section by section. Design points that are not obvious from the
code:

- **Section titles are not unique** in systema_posix.h (`unistd.h`
  six times; `signal.h`, `errno.h` and the base `semper` twice). A
  section is therefore matched by title AND occurrence number.
- **The lists live in the supplement, not in C.** Every common
  section needs an answer there: text (replaces), `eadem`, `abest`,
  or `nondum`. No answer = error naming the section; an answer with
  no common section = error. A bare mark followed by text is refused
  too ("responsum nudum cum textu"), or the text would be dropped
  silently.
- **Block boundaries.** A block runs from the START of the comment
  that carries the mark to the start of the next such comment. The
  older derivation (silva_lexicon_posix_derivare) takes content from
  the END of that comment; here the mark must travel with its
  section so that the composed text still carries `caput=`/`poscit=`
  and the derivation works on it unchanged (tested).
- **Never write the literal mark opener in prose** inside either
  lexicon file's comments: the scan is over raw text and would take
  it for a section. systema_linux.h's header comment avoids it.
- **Return type is `constans character*`**: with no supplement the
  function returns `commune` itself (same pointer), so the Mac's text
  cannot change by a byte.
- **Amalgam traps.** (1) Static helper names must be unique across
  the whole silva amalgam: `_attributum_invenire` collided with
  silva_annotationes.c ("definitio duplicata"); helpers now carry
  the `_hospitis_` prefix. (2) Consumers of the amalgam see
  `SilvaPiscina`, not `Piscina`: the officina tools pass
  `piscina_silvae_ctx`, praeparator passes `p->piscina`. (3)
  silva/amalgama/silva.h is hand-kept: the three declarations were
  added there in vanilla C. (4) Regenerating silva.c makes
  bin/fabrica stale (it is built from it): run
  `./tools/fabrica_struere.sh` before the silva runner.
- Limit: 128 sections per text (systema_posix.h has 53; the older
  derivation's own limit is 64).

Not routed through this module: silva's own tools (examen,
percursus, haruspex, ambigua, renominare, silva_iudicium.c) still
read systema_posix.h by path and judge against the common text on
every host (Fran agreed 12-15).

Not built: a mark for a section that exists only on the other host.
