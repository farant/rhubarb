<!-- issue 00626 | source: tabularium 01M9VDPNS2QNDWXHPQC3Z1VER6 | written 2026-12-15 -->
# officina M6 I.5: the officina suite on Ubuntu

slug: m6-officina-suite-on-ubuntu
tabularium id: 01M9VDPNS2QNDWXHPQC3Z1VER6
kind: task
status: pendens (pending)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-12-14   last event: 2026-12-14
tags: (none)
within: officina M6 step 1: the interpreter on Linux x86-64 (tractum: in hand)
blocked by / blocks / follows / relates to: none

## Description
Done when: officina/compile_probationes.sh on Ubuntu gives the
interpreter suites green and counts the native back-end suites
separately as 'OMISSA: <suite> (hospes non arm64)' [SKIPPED: <suite>
(host not arm64)].

## Notes
(none)

## Original (Latin)
titulus: officina M6 I.5: suita officinae in Ubuntu

corpus: Perfectum: officina/compile_probationes.sh in Ubuntu suitas interpretis virides dat et suitas tergi nativi 'OMISSA: <suita> (hospes non arm64)' separatim numerat.

## Audit (2026-12-15)
verdict: still valid (not started in this checkout)
evidence: officina/compile_probationes.sh has no "hospes non arm64"
  skip line. Plan Task 5 at project-specs/officina-m6-plan-1.md:325.
suggest: keep
