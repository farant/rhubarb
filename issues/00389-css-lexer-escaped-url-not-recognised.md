<!-- issue 00389 | source: tabularium 01M5AJERRRDMKXM7BCBC4RE1WR | written 2026-12-15 -->
# css_lexema: one medium finding (audit 2026-10-18) - escaped url( spelling not recognised

slug: css-lexer-escaped-url-not-recognised
tabularium id: 01M5AJERRRDMKXM7BCBC4RE1WR
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-19
tags: audit, css_lexema, media
within: "Library audit of 2026-10-18: confirmed defects (critical and
  high)" (parked)
blocked by / blocks / follows / relates to: none
signature: Opus 5.5

## Description
css_lexema is the CSS lexer. MEDIUM (1):
- url( is detected by comparing the raw 3 bytes of the consumed name,
  so an escaped spelling such as u\72l(x) lexes as FUNCTIO +
  IDENTIFICATOR + PAREN_CLAUSA [function + identifier + close paren].
  CSS Syntax 3 compares the decoded name and [text cut off in the
  ticket] (lib/css_lexema.c identificator_via: 'si (lx->k - initium ==
  3 && (lx->fons[initium] == 'u' || ...) && _ad(lx, 0) == '(')' else
  'si (_ad(lx, 0) == '(') ... redde CSS_LEX_FUNCTIO;')

Probes: build/sonda/css_lexema_*.c (./tools/sonda.sh VIA). Report:
https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Notes
(none)

## Original (Latin)
titulus: css_lexema: 1 media (audit 2026-10-18)

corpus: MEDIA (1):
- url( is detected by comparing the raw 3 bytes of the consumed name, so an escaped spelling such as u\72l(x) lexes as FUNCTIO + IDENTIFICATOR + PAREN_CLAUSA. CSS Syntax 3 compares the decoded name and  (lib/css_lexema.c identificator_via: 'si (lx->k - initium == 3 && (lx->fons[initium] == 'u' || ...) && _ad(lx, 0) == '(')' else 'si (_ad(lx, 0) == '(') ... redde CSS_LEX_FUNCTIO;')

Sondae: build/sonda/css_lexema_*.c (./tools/sonda.sh VIA). Relatio: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Audit (2026-12-15)
verdict: still valid
evidence: rhubarb dd41b2c2e, lib/css_lexema.c:657-658: identificator_
  via still detects url( by the raw length (lx->k - initium == 3) and
  raw bytes ('u'/'U' ...), not the decoded name, so an escaped
  spelling such as u\72l( is still not recognised. Not re-run.
suggest: keep
