<!-- issue 00529 | source: tabularium 01M5Y4NHQ3S5QHHKKWCDK02PS3 | written 2026-12-15 -->
# censura: warn "repeat without chords" when the source section has <acorda>

slug: warn-repeat-without-declared-chords
tabularium id: 01M5Y4NHQ3S5QHHKKWCDK02PS3
kind: wanted (stored genus is 'desiderium', an unknown kind; the house kind is 'desideratum')
status: (none recorded; null)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-27   last event: 2026-10-27
tags: (none)
within: sound: the sound system (synthesis, mixing, output) - spec in the sexta worktree, PROPOSED (parcum, tractum = being worked)

## Description
<acorda> [chord declarations] are not repeated (deliberately, like the
key - a repetitio [repeat] can transpose). ambulatio (J3, 2026-10-27):
a second chorus written via <repetitio> without declared chords - the
walking bass split the window on every beat, giving 38 false 'sine
explicatione' (no analysis) warnings until the author wrote <acorda
mensura="13">. censura [the rule checker] (or carmen) could warn when
the source section has declared chords and the repeat has none. See
lib/carmen.worklog.md 2026-10-27 J3.

## Notes
- 2026-10-27: violation: unknown kind at creation (the kind's
  definition is missing).

## Original (Latin)
titulus: censura: monere 'repetitio sine acordis' cum sectio fons <acorda> habet

corpus: <acorda> non iteratur (consulto, ut clavis - repetitio transponere potest). ambulatio (J3, 2026-10-27): chorus secundus per <repetitio> sine acordis declaratis - bassus ambulans fenestram per pulsum secuit, 38 monita 'sine explicatione' falsa donec auctor <acorda mensura="13"> scripsit. Censura (aut carmen) monere potest cum sectio fons acorda declarata habet et iteratio nulla. Vide lib/carmen.worklog.md 2026-10-27 J3.

## Audit (2026-12-15)
verdict: still valid
evidence: no 'repetitio sine acordis' warning in lib/censura.c,
  lib/carmen.c or tools/auditio.c (the only near match is
  lib/carmen.c:1039 "comitatus sine acordis", a different check).
  lib/carmen.worklog.md:352 still describes the trap (J3). The ticket
  also carries a data fault: genus 'desiderium' (not a defined kind)
  and no status.
suggest: rewrite: re-file as genus desideratum, status apertum; keep
