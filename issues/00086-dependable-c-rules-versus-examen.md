<!-- issue 00086 | source: tabularium 01KYQ1E653VBWZJ1JY9ZAKC4DT | written 2026-12-15 -->
# The Dependable C pass: a map of its rules against examen - 5 new codes + 2 divergences

slug: dependable-c-rules-versus-examen
tabularium id: 01KYQ1E653VBWZJ1JY9ZAKC4DT
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-07-29   last event: 2026-07-29
tags: silva, examen, lint, visio, messis-2026-07
within: examen - lint (regio)
blocked by / blocks / follows / relates to: none
other fields: {"signatura": "Fable 5"}

## Description

Read dependablec.org in full 2026-07-29 (Eskil Steenberg - the house's philosophical godfather; the silva vision already names the pass). A MAP OF THREE BUCKETS:

ALREADY ENFORCED (often more strongly than asked): the C89 subset = the whole machine (parser+examen+flags; where the guide leaves 'discipline' we have a machine); uninitialised reads 72-74; signed wraparound 80; sign conversions 55; the intervals/contracts layer = a UB catalogue with more entries; b32 for bool; explicit initialisation; declarations at the start of a block (the C89 parse itself).

CANDIDATE NEW CODES (in order of value/ease):
(1) identifiers that are future keywords: true/false/bool/inline/nullptr/constexpr/static_assert/thread_local/typeof + C++ (class/template/namespace/virtual/operator...) - the latina/censor reservation pattern applied to a second list; an hour, census first.
(2) shifts provably out of range (amount >= width or negative) - a CLIENT OF INTERVALS, the annotations gate OPENED TODAY (memory: 'shift' gated on annotation unlock - unlocked).
(3) equality of computed floats (== on arithmetic results, not on assignments).
(4) {0}/memset on structs with pointer members (the NULL-is-not-zero family).
(5) C++ keywords in PUBLIC headers only (silva.h's C++-compat ambition).

DELIBERATE DIVERGENCES (decisions to be sought):
(a) global -Werror: the guide advises against it (future compilers), the house uses it deliberately (a fixed toolchain) - defensible, a decision to be recorded.
(b) the _lowercase PREFIX for internals: C89 7.1.3 reserves _lowercase identifiers at file scope to the implementation - the whole house convention lives there. Analysis: the TRULY dangerous class = __x and _Uppercase (reserved for ALL uses); a static _lowercase = practically near-zero risk on a fixed platform, guarded by the amalgamation gate (nm-intersection 0 + MACRO_DOMESTICUM_IN_ALIENO). Options: (i) tolerate the divergence + a code for the dangerous class only; (ii) rename to a suffix (functio_) or a Latin prefix (intus_); (iii) Fran's 'internal__' - English, while the house is Latin; IF there is ever a rename, it is the flagship case for silva's rename tool (the CLAUDE.md vision), never by hand.

## Notes

- 2026-07-29: THE FIRST CODE of the map SHIPPED the same day: 83 IDENTIFICATOR_RESERVATUS [reserved identifier] (divergence (b) resolved by decision 01KYQ1QDBQ). 25 _Uppercase typedefs renamed across 10 files; the machine census BEAT the manual measurement (2 sites in silva/instrumenta that the grep survey missed - lesson: a census is a measurement, grep is a guess). Corpus outside fixtures = 0; the class extinguished and guarded by a code. 4 codes of the map remain: future keywords (the next and easiest), provable shift (a client of intervals - gate open), computed floats ==, {0}/memset pointers, C++ keywords in public headers.
- 2026-07-29: THE SECOND CODE of the map SHIPPED: 84 IDENTIFICATOR_ALIENUS [foreign identifier] (12 future-C keywords as identifiers). A CORRECTION measured on the way: the first list conflated C++ keywords - the census found 'operator' at 27 sites (LEGITIMATE LATIN!) and wchar_t typedef'd by the library itself. The threat model split: future-C everywhere (a host compiles the .c under a newer standard), C++ in public headers only = map item #5 stays a pass of its own scoped to headers (now with a measured proof of why). Census 0/684 - the Latin-language thesis holds perfectly for future-C keywords. Remaining in the map: provable shift (the intervals gate), floats ==, {0} pointers, C++ keywords in headers (#5).

## Original (Latin)

titulus: Passus Dependable C: charta regularum contra examen - codices novi V + divergentiae II

corpus:

Lectum dependablec.org integrum 2026-07-29 (Eskil Steenberg - godfather philosophicus domus; visio silvae passum iam nominat). CHARTA TRIUM SITULARUM:

IAM IMPOSITA (saepe fortius quam petitur): subset C89 = machina tota (parser+examen+vexilla, quod dux 'disciplinae' relinquit nos machinam habemus); lectiones ininitiatae 72-74; involutio insignata 80; conversiones signi 55; stratum intervallorum/contractuum = catalogus UB pluribus introitibus; b32 pro bool; initiatio explicita; declarationes ad initium blocci (parsura C89 ipsa).

CODICES NOVI CANDIDATI (ordine pretii/facilitatis):
(1) identificatores verborum futurorum: true/false/bool/inline/nullptr/constexpr/static_assert/thread_local/typeof + C++ (class/template/namespace/virtual/operator...) - exemplar reservationis latina/censor in indicem alterum applicatum; hora una, census primum.
(2) motus provabiliter extra fines (amount >= latitudo aut negativus) - CLIENS INTERVALLORUM, porta annotationum HODIE aperta (memoria: 'shift' gated on annotation unlock - unlocked).
(3) aequalitas fluitantium computatorum (== in effectibus arithmeticis, non assignationibus).
(4) {0}/memset in structuris membris monstratoribus (familia NULL-non-zephyrum).
(5) verba C++ in capitibus PUBLICIS solis (silva.h compat-C++ ambitio).

DIVERGENTIAE CONSULTAE (decreta petenda):
(a) -Werror globale: dux dissuadet (compilatores futuri), domus consulto utitur (toolchain fixum) - defensibile, decretum notandum.
(b) PRAEFIXUM _minusculae interiorum: C89 7.1.3 identificatores _minuscula in scopo plagulae implementationi reservat - conventio domus tota ibi habitat. Analysis: classis VERE periculosa = __x et _Maiuscula (reservata OMNI usui); _minuscula statica = periculum practicum prope nullum in platea fixa, custodita porta amalgamatis (nm-intersectio 0 + MACRO_DOMESTICUM_IN_ALIENO). Optiones: (i) tolerare divergentiam + codex classi periculosae soli; (ii) renominatio ad suffixum (functio_) aut praefixum Latinum (intus_); (iii) 'internal__' Fran - Anglicum, domus Latina; SI renominatio umquam, casus vexillifer instrumenti renominationis silvae (visio CLAUDE.md), numquam manu.

## Audit (2026-12-15)

verdict: partly done
evidence: two of the map's candidate codes shipped, as the notes say:
  code 83 EXAMEN_CODEX_IDENTIFICATOR_RESERVATUS and code 84
  EXAMEN_CODEX_IDENTIFICATOR_ALIENUS (silva/fontes/silva_c89_semantica.h
  around lines 470-486; the comment at 478 cites this ticket and keeps
  C++ words for public headers as item #5); divergence (b) is settled
  by decision 01KYQ1QDBQ ("Identificatores reservati: _minuscula
  scopi plagulae TOLERATA ...; __x et _Maiuscula VETITA"). The
  examen code list (up to 96, EXAMEN_CODEX_SCRIPTURA_PRAETERITA,
  line 605) has no code for provably out-of-range shifts, equality
  of computed floats, {0}/memset on structs with pointer members, or
  C++ keywords in public headers. No recorded decision on global
  -Werror (divergence (a)) was found in decreta.json.
suggest: keep (parked; update the body to list only the four
  remaining codes and the -Werror decision)
