<!-- issue 00454 | source: tabularium 01M5B3DN2KGR12TKCFYKTD5JQ9 | written 2026-12-15 -->
# credo III (4): table-driven cases with a verdict per case

slug: credo-table-cases-per-case-verdict
tabularium id: 01M5B3DN2KGR12TKCFYKTD5JQ9
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-19
tags: credo, credo-III, casus, API
within: credo III: the API before the subsystem migration, plus missing
  capabilities (comparison with Unity/Check/cmocka/Criterion/gtest/
  Catch2/Go/Rust/pytest/Hypothesis/insta, 2026-10-19) (wanted, open)
relates to: credo III: where the new section fields live (question
  01M5B3BAYRPT, closed) - named in the body

## Description

Case tables with a verdict per case (as in pytest parametrize, gtest
TEST_P, Go t.Run): a named section/case, filterable, where one case's
failure does not hide the others.

Today: a loop inside a section - one bad case breaks the whole
section, and cases can be neither filtered nor isolated. Suitable
cases: the RFC suites (uri: 16 of 47 broken), oratio corpora, years of
the liturgical calendar. Form: a table of cases per section, each one
as 'section/case' in the report. This alone perhaps needs a TRULY new
field in CredoSectio -> the question of the seat of extension,
01M5B3BAYRPT, to be decided first.

## Notes

(none)

## Original (Latin)

titulus: credo III (4): tabulae casuum cum verdicto per casum (pytest parametrize, gtest TEST_P, Go t.Run) - sectio/casus nominatus, filtrabilis, fractura casus unius ceteros non celat

corpus: Hodie: cyclus intra sectionem - casus malus totam sectionem frangit, casus nec filtrari nec isolari possunt. Casus apti: suitae RFC (uri XVI ex XLVII fractae), corpora oratio, anni calendarii liturgici. Forma: tabula casuum per sectionem, quisque 'sectio/casus' in plagula. Hoc solum fortasse campum VERE novum in CredoSectio petit -> quaestio sedis extensionis 01M5B3BAYRPT ante decernenda.

## Audit (2026-12-15)
verdict: still valid
evidence: include/credo.h has no case-table API (no CREDO_CASUS; the
  'casus' hits in lib/credo.c are switch cases). CredoSectio
  (include/credo.h:923) unchanged in kind. The seat-of-extension
  question is settled by decision 01M5B812AVQ3 ('new section fields by
  SIGNA + scope + header constant, not by a struct field'), which this
  wish must now fit.
suggest: rewrite: note that decision 01M5B812AVQ3 governs the design
  (no new CredoSectio field) and drop 'to be decided first'.
