<!-- issue 00578 | source: tabularium 01M6MXK6MWHCREAK1T533MG60B | written 2026-12-15 -->
# negotia: archive the transcripts of attached conversations (so they can be resumed indefinitely)

slug: archive-attached-conversation-transcripts
tabularium id: 01M6MXK6MWHCREAK1T533MG60B
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-11-05   last event: 2026-11-05
tags: negotia, colloquia, claude-code
within: "negotia: projects as places, first slice (list, feature list,
  details, Cmd+H/L ring, conversations)" (parcum, clausum = closed)
blocked by / blocks / follows / relates to: -
other fields: signed Opus 5.5

## Description

Fran, 2026-11-04: conversations attached to a negotium [project]
should be resumable months later. Claude Code deletes transcripts in
~/.claude/projects/<cwd>/<id>.jsonl after cleanupPeriodDays (30 days
by default; there is no "forever" and no per-conversation flag;
CLAUDE_CONFIG_DIR moves the whole of ~/.claude). Documented:
'claude --resume <absolute path to .jsonl>' resumes a transcript from
a file. Proposal: negotia copies the transcript + the directory <id>/
(subagents, tool-results) into ~/.rhubarb/colloquia/<id>/ on
attachment and refreshes it as it grows; the Resume card uses the
original if it exists, otherwise --resume <archive path>. Caution:
the JSONL format is internal and Claude Code versions may change it;
plain text on disk. Meanwhile Fran can set cleanupPeriodDays large in
~/.claude/settings.json (verify through /status). Sources:
code.claude.com/docs/en/sessions.md, claude-directory.md.

## Notes
(none)

## Original (Latin)
titulus: negotia: archivum transcriptorum colloquiorum adiunctorum (resumere in perpetuum)

corpus:
Franus 2026-11-04: colloquia negotio adiuncta resumi possint menses post. Claude Code transcripta in ~/.claude/projects/<cwd>/<id>.jsonl delet post cleanupPeriodDays (ordinarie XXX dies; nullum 'semper', nullum pittacium per colloquium; CLAUDE_CONFIG_DIR totum ~/.claude movet). Documentatum: 'claude --resume <via absoluta .jsonl>' transcriptum ex filo resumit. Propositum: negotia transcriptum + directorium <id>/ (subagents, tool-results) in ~/.rhubarb/colloquia/<id>/ copiat ad adiunctionem et renovat dum crescit; Resume chartae: originale si exstat, aliter --resume <via archivi>. Cautio: forma JSONL interna, versiones Claude Code mutare possunt; textus planus in disco. Interim Franus cleanupPeriodDays magnum in ~/.claude/settings.json ponere potest (verificare per /status). Fontes: code.claude.com/docs/en/sessions.md, claude-directory.md.

## Audit (2026-12-15)
verdict: still valid
evidence: no transcript copying in lib/negotia.c or
  lib/negotia_visus.c (no .jsonl or archive path);
  ~/.rhubarb/colloquia appears only as the eventa.jsonl log
  (project-specs/colloquia-plan.md:160). lib/negotia.phase-log.md:47-
  49 still lists this wish as open. Its parent is closed.
suggest: keep (re-parent, since the first slice is closed).
