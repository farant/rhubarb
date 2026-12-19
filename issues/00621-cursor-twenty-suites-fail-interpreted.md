<!-- issue 00621 | source: tabularium 01M9PEMNAHDJHMPEPQNJRGTAC7 | written 2026-12-15 -->
# cursor: 20 suites exit on a genuinely failed assertion under the interpreter (after section II) - which show a different computation?

slug: cursor-twenty-suites-fail-interpreted
tabularium id: 01M9PEMNAHDJHMPEPQNJRGTAC7
kind: question
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-12-13   last event: 2026-12-13
tags: officina, m5b, cursor, oraculum
within: officina M5b section III: native code calls interpreted code (qsort first) - what stays red after section II (parcatum: parked)
blocked by / blocks / follows / relates to:
  follows (named in the body, not linked): question 01M7JVEN (status
  not in this chunk)

## Description
Long run 2026-12-12 (-mora 300 [300 s timeout]): EXIT 1 in
antiphonale_latus argon2id contractio credo_volumina extensio
fiducia_diffisa http2 lectiones musicxml_totalitas natura_canones
natura_glossae natura_quaesitor reticulum secretum_mittere specula
tls13_nuntii tls13_servus tls_alpn tls_bearssl tls_servus.

Seven of section I's 12 remain (antiphonale_latus, argon2id,
contractio, credo_volumina, http2, specula, tls13_nuntii; first
causes read 2026-11-30 in section I's REPORT); 13 are new and used to
stop at a trap or a timeout. None investigated. Spec IV: a silent
difference between interpreter and native is forbidden - each is
either fixed or named. Succeeds question 01M7JVEN (all five suspects
fixed in II.1-II.3).

Signature: Fable 5.2.

## Notes
(none)

## Original (Latin)
titulus: cursor: XX suitae assertione vera fracta exeunt sub interprete (post sectionem II) - quae computationem aliam ostendunt?

corpus: Cursus longus 2026-12-12 (-mora 300): EXITUS 1 in antiphonale_latus argon2id contractio credo_volumina extensio fiducia_diffisa http2 lectiones musicxml_totalitas natura_canones natura_glossae natura_quaesitor reticulum secretum_mittere specula tls13_nuntii tls13_servus tls_alpn tls_bearssl tls_servus. Septem ex XII sectionis I manent (antiphonale_latus, argon2id, contractio, credo_volumina, http2, specula, tls13_nuntii; causae primae lectae 2026-11-30 in RELATIONE sectionis I); XIII novae olim ad decipulam aut tempus sistebant. Nulla investigata. Spec IV: differentia tacita inter interpretem et nativum vetita - quaeque aut sanatur aut nominatur. Succedit quaestioni 01M7JVEN (quinque suspectae omnes sanatae II.1-II.3).

## Audit (2026-12-15)
verdict: still valid
evidence: the section II REPORT (officina/phase-log.md:7221-7341)
  lists the same twenty bad exits as "not investigated"; no commit
  after 2026-12-12 names this ticket, and phase-log.md has no M5b
  entry after that REPORT. Not run.
suggest: keep
