<!-- issue 00569 | source: tabularium 01M6F5SJ3MF6VQH5TP962FEMKB | written 2026-12-15 -->
# pictor documents: volumes as documents (.pictor), several on one machine, app-wide data kept separate

slug: pictor-volumes-as-documents
tabularium id: 01M6F5SJ3MF6VQH5TP962FEMKB
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-11-02   last event: 2026-11-02
tags: (none)

## Description
Fran 2026-11-02 (pulsus brainstorm): "long term we want our volumen
based things to be genuinely document based where i could have
multiple pictor volumen on the computer (potentially even as .pictor
files instead of .volumen ...)"; a cross-platform form is wanted.

Findings: a volume ALREADY is a single sqlite file (include/volumen.h:
acts + blobs + files; cp of a volume = cp of a document) - so .pictor =
the file itself under a new extension; a package is not needed. WAL:
-wal/-shm exist only while open; proposal: WAL while open, checkpoint
on close / on going to the background / after a burst of changes;
sharing/export via VACUUM INTO (a clean snapshot with no sidecar); a
rollback-journal mode as an option if the sidecars bite (single
writer). The .tessera (the sync sign-in token) must NOT travel with
the document - it belongs in app-wide data, keyed per replica of the
document. One document = one family space (bound replica, C4); tapping
a notification opens it. Mac: CFBundleDocumentTypes, double-click, File
New/Open. pulsus phase 2 (project-specs/pulsus-spec.md III.5) remembers
only the last volume by absolute path - that does not stand in the way
of this.

## Notes
(none)

## Original (Latin)
titulus: pictor documenta: volumina ut documenta (.pictor), plura in machina, app-wide data separata

corpus: Franus 2026-11-02 (pulsus brainstorm): "long term we want our volumen based things to be genuinely document based where i could have multiple pictor volumen on the computer (potentially even as .pictor files instead of .volumen ...)"; forma transversalis platformarum desiderata. Inventa: volumen IAM plagula sqlite una est (include/volumen.h: acta + massae + plagulae; cp voluminis = cp documenti) - ergo .pictor = plagula ipsa sub extensione nova, fasciculus (package) non necessarius. WAL: -wal/-shm solum dum apertum; propositum: WAL dum apertum, checkpoint ad clausuram / recessum in fundum / post impetum mutationum; communicatio/exportatio per VACUUM INTO (instantanea munda sine sidecar); modus rollback-journal ut optio si sidecars mordent (scriptor unus). .tessera (inscriptio communionis) NON cum documento iter facere debet - in data app-wide, per replicam documenti clavata. Unum documentum = spatium familiae (replica ligata, C4); tactus notificationis id aperit. Mac: CFBundleDocumentTypes, duplex-click, File New/Open. pulsus phase 2 (project-specs/pulsus-spec.md III.5) solum volumen ultimum per viam absolutam meminit - hoc non impedit.

## Audit (2026-12-15)
verdict: still valid
evidence: CFBundleDocumentTypes appears nowhere in the tree; no
  ".pictor" extension in lib/pictor*.c or apps/pictor/; no VACUUM INTO
  in lib/. The decision of 2026-11-07 (01M6SR4FJHNJ) that pulsus phase
  2 (Mac) is NOT to be pursued makes the ticket's last remark moot.
suggest: keep (vision); drop the pulsus phase 2 remark
