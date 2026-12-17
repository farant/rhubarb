<!-- issue 00515 | source: tabularium 01M5X9H354YQ3RG2FE5CQAM7QN | written 2026-12-15 -->
# filum_seram_capere does not record creating the lock file: deliberate or a gap?

slug: lock-file-creation-not-recorded
tabularium id: 01M5X9H354YQ3RG2FE5CQAM7QN
kind: question
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-26   last event: 2026-10-26
tags: (none)
other fields: natura = consilium (a design decision)
within: (none)
blocked by / blocks / follows / relates to: (none)

## Description
Original title in English: "filum_seram_capere: open(O_CREAT) of the
lock file is NOT recorded - deliberate (coordination, no content) or a
gap? Recording SCRIPSIT would put lock paths into every trace".

Found 2026-10-26 (in quinta) while the <tolera> markers [tolerated
gaps] for the pipeline itself were being written. In lib/filum.c,
filum_seram_capere does open(via, O_RDWR|O_CREAT, 0644) + flock and
calls no lectiones_notare [read/write recording]. A lock carries no
content, but it can create a file (a real write to disk). If SCRIPSIT
(wrote) were recorded, actions that take a lock (thesaurus, ...) would
be flagged "wrote outside its trace" unless the lock path were
declared. Options: (a) deliberately do not record, with the reason in
a <tolera>; (b) a new read kind (SERA, lock) that fabrica knows to
ignore; (c) record SCRIPSIT and declare it in the traces. The filum
worklog decided nothing about this. A <tolera> names the question
today.

## Notes
(none)

## Original (Latin)
titulus: filum_seram_capere: open(O_CREAT) plagulae serae NON notatur - consulto (coordinatio, contentum nullum) an lacuna? notare SCRIPSIT vias serarum in omnia vestigia mitteret

corpus: Inventum 2026-10-26 (quinta) dum <tolera> canalis ipsius scribuntur. lib/filum.c filum_seram_capere: open(via, O_RDWR|O_CREAT, 0644) + flock; nullum lectiones_notare. Sera contentum non fert - sed plagulam creare potest (scriptura vera in disco). Si SCRIPSIT notaretur, actiones quae seram capiunt (thesaurus, ...) 'scripsit extra vestigium' ferrent nisi via serae declaretur. Optiones: (a) consulto non notare, causa in <tolera>; (b) genus lectionis novum (SERA) quod fabrica scit neglegere; (c) SCRIPSIT et vestigia declarare. Worklog filum nihil de hoc decrevit. <tolera> hodie quaestionem nominat.

## Audit (2026-12-15)
verdict: still valid
evidence: lib/filum.c filum_seram_capere (line 1741) still opens the
  lock file with O_CREAT and records nothing; the Windows branch has
  the tolera 'sera non notatur - quaestio ...CAM7QN' (~line 1760). No
  decision in decreta.json mentions locks (sera) for lectiones.
suggest: keep (a question for Fran: options a/b/c)
