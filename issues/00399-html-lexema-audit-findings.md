<!-- issue 00399 | source: tabularium 01M5AJHCBMBV7FKF96N4N9A2M7 | written 2026-12-15 -->
# html_lexema: two low findings (library audit of 2026-10-18)

slug: html-lexema-audit-findings
tabularium id: 01M5AJHCBMBV7FKF96N4N9A2M7
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-19
tags: audit, html_lexema, media
within: Library audit of 2026-10-18: confirmed defects (critical and
  high); probes in build/sonda/, full report in the artifact (parcatum,
  parked)
blocked by / blocks / follows / relates to: (none)

## Description
html_lexema is the HTML tokenizer.

LOW (2):
- The comment on HTML_LEX_TEXTUS_CRUDUS [raw text token] lists only
  script/style/title/textarea. The code also returns this token for
  xmp, iframe, noembed and noframes content, and for everything after
  <plaintext>. (include/html_lexema.h:70-71)
- The worklog says that swapping the value check after '=' and the
  '/>' check would make both '<a href=/>' and '<a href=x/>'
  self-closing. Only '<a href=/>' changes. 'x/' is still consumed by
  the unquote[d value] (cut off in the original).
  (lib/html_lexema.worklog.md:18-23)

Probes [sondae]: build/sonda/html_lexema_*.c (run with
./tools/sonda.sh VIA). Report [relatio]:
https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Notes
(none)

## Original (Latin)
titulus: html_lexema: 2 humilia (audit 2026-10-18)

corpus: HUMILIA (2):
- The comment on HTML_LEX_TEXTUS_CRUDUS lists only script/style/title/textarea. The code also returns this token for xmp, iframe, noembed and noframes content, and for everything after <plaintext>. (include/html_lexema.h:70-71)
- The worklog says that swapping the post-'=' value check and the '/>' check would make both '<a href=/>' and '<a href=x/>' self-closing. Only '<a href=/>' changes. 'x/' is still consumed by the unquote (lib/html_lexema.worklog.md:18-23)

Sondae: build/sonda/html_lexema_*.c (./tools/sonda.sh VIA). Relatio: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Audit (2026-12-15)
verdict: still valid
evidence: no commit to lib/html_lexema.c or its header since
  2026-10-19; include/html_lexema.h:70-71 still lists only
  script/style/title/textarea; lib/html_lexema.worklog.md still exists
  (its lines 18-23 not re-read). Not run.
suggest: keep
