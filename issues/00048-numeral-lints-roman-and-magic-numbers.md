<!-- issue 00048 | source: tabularium 01KXZY762WW981PKY60C8A1WJM | written 2026-12-15 -->
# Numeral lints: NUMERALE_NUDUM (Roman-numeral consistency) and MAGICUS_NUDUS (name the magic numbers)

slug: numeral-lints-roman-and-magic-numbers
tabularium id: 01KXZY762WW981PKY60C8A1WJM
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-07-20   last event: 2026-09-27
tags: lint, examen, silva
within: examen - lint (a region)
gave birth to (natum-de, this is side b): "decimal numbers -> canonical
  Roman form: an examen lint + a silva fix (binding as '* M', the M
  and MXXIV families)" (wanted, apertum / open)

## Description
Fran's idea 2026-07-20 + a design sketch. TWO related checks, notation
vs semantics:

① NUMERALE_NUDUM [bare numeral] (consistency of notation): an integer
decimal literal written in digits where a Roman macro should be used.
A TWO-LAYER RULE (load-bearing): the STRICT layer = the macro ALREADY
EXISTS in latina.h (344 defined today!) but digits were written (e.g.
256 next to CCLVI — a real inconsistency, the fix is free); the SOFT
layer / dormant census = the macro does NOT exist (growth of the
lexicon must stay deliberate — classical notation ends at 3999,
middling numerals like MMDCCXLVIII are write-only; the 344-entry
lexicon is readable BECAUSE it is curated). ONLY decimal literals —
hex / octal / characters are exempt (0xE2 = a byte shape, 0644 = a
permission mask: there the notation is semantic). Mechanics: the
purest lexical check, no oracle; FLOW-0 provenance (the if(MACRO_0)
exemption) INVERTED = fires only on literals written in digits, never
on expansions. TOLERA-able for free (640x480 = a readable resolution,
TOLERA CODEX: resolution). CENSUS BEFORE CONSTANCY: the first measure
to pull — how many literals in range, how many have existing macros,
the distribution of values; the data choose the range (if 90% are <=
256, the range question evaporates).

② MAGICUS_NUDUS [bare magic number] (a deeper, more opinionated check
— semantics): a bare numeral in an expression context -> pressure
toward a NAMED constant (CCLVI in queue code is fine BECAUSE
MAXIMUS_EVENTUUM names it alongside). Necessary exemptions: 0/1 by
convention (precedent clang-tidy readability-magic-numbers), index
increments / decrements, fixture dimensions. A beautiful composition:
a named constant defined AS a Roman numeral satisfies both checks —
Latin notation + named semantics.

③ A TOOL numerale.sh (instrument-first, MCP later if often asked for —
the house pattern of cold-before-resident): propose a macro name for
a value (classical form validated) -> a COLLISION GATE: every new
numeral = a new RESERVED identifier (the name scar x344; MIX=1009,
DIX=509, DI/MI/LI/CI all valid AND plausible variable names) — a
link-inspection of the corpus for the proposed name BEFORE definition
is MANDATORY -> ordered insertion into latina.h -> conversion of the
sites via the tree (census attributes, suite + examen re-judge).
COST: latina.h is the most-included header — every addition
invalidates every object (a watcher storm); additions must be
BATCHED, not dripped.

The first step when pulled: a survey (census-first).

## Notes
- 2026-09-27: 2026-09-26 Fran: latina.h WILL BE COMPLETED 0-3999 (the
  344 curation is abandoned; classical notation to 3999 as said here;
  MMMM / MMMMXCVI recede -> expressions 'IV * M', 'IV * MXXIV'). The
  COLLISION GATE asked for here has been measured: 3753 new numerals
  against the tree (comments and strings removed) = NO collision in
  the code (only flatura.h CCLVIII, already undefined — a dead macro);
  against the macOS SDK (3643 headers) only dns_util.h (union members
  MD, MX), which we do not include. Cost: clang +0.6 ms per unit. The
  SOFT layer of check ① thereby vanishes (everything exists).
  Consequence: wanted item ...QCHQ (canonical form: the M and MXXIV
  families, a silva fix).

## Original (Latin)
titulus: Lint numeralium: NUMERALE_NUDUM (consistentia Romana) + MAGICUS_NUDUS (numeri magici nominandi)

corpus: Idea Fran 2026-07-20 + delineatio designi. DUO gradus cognati, notatio vs semantica:

① NUMERALE_NUDUM (consistentia notationis): littera integra decimalis digitis scripta ubi macro Romanum adhiberi deberet. REGULA BISTRATA (portans): stratum STRICTUM = macro IAM EXSISTIT in latina.h (344 definita hodie!) sed digiti scripti (e.g. 256 iuxta CCLVI - inconsistentia vera, sanatio gratis); stratum MOLLE/dormiens-census = macro NON exsistit (incrementum lexici deliberatum manere debet - notatio classica ad 3999 finit, numeralia media ut MMDCCXLVIII solum-scribenda sunt; lexicon 344 legibile QUIA curatum). SOLUM litterae decimales - hex/octales/characteres exempti (0xE2 = forma bytorum, 0644 = larva permissionum: notatio ibi semantica est). Machinatio: gradus lexicalis purissimus, sine oraculo; provenientia FLUXUS-0 (exemptio if(MACRO_0)) INVERSA = ardet solum in litteris digitis-scriptis, numquam in expansionibus. TOLERA-bilis gratis (640x480 = resolutio legibilis, TOLERA CODEX: resolutio). CENSUS ANTE CONSTANTIA: mensura prima trahenda - quot litterae in ambitu, quot macros exsistentes habent, distributio valorum; data ambitum eligunt (si 90% <= 256, quaestio ambitus evaporat).

② MAGICUS_NUDUS (gradus profundior, opinionatior - semantica): numerale nudum in contextu expressionis -> pressio ad constantem NOMINATAM (CCLVI in codice caudae bonum est QUIA MAXIMUS_EVENTUUM iuxta nominat). Exemptiones necessariae: 0/1 conventionaliter (praecedens clang-tidy readability-magic-numbers), incrementa/decrementa indicis, dimensiones fixturarum. Compositio pulchra: constans nominata definita UT numerale Romanum ambos gradus satisfacit - notatio Latina + semantica nominata.

③ INSTRUMENTUM numerale.sh (instrument-first, MCP postea si saepe petitur - exemplar domus frigida-ante-residentem): propone nomen macro pro valore (forma classica validata) -> PORTA COLLISIONIS: quodque numerale novum = identificator RESERVATUS novus (cicatrix nomen x344; MIX=1009, DIX=509, DI/MI/LI/CI omnia valida ET nomina variabilium plausibilia) - nexus-inspectio corporis pro nomine proposito ANTE definitionem OBLIGATORIA -> insertio ordinata in latina.h -> conversio sedium per arborem (census attribuit, suite+examen re-iudicant). SUMPTUS: latina.h caput maxime inclusum - quaeque additio omnia obiecta invalidat (tempestas excubitoris); additiones FASCICULANDAE non stillandae.

Primus gradus cum trahitur: percensus (census-first).

## Audit (2026-12-15)
verdict: partly done
evidence: latina.h is complete as the 2026-09-27 note says
  (include/latina.h 52-53: "Omnes ZEPHYRUM-MMMCMXCIX ordine"; 4045
  #define lines), so the soft layer and the collision gate are
  settled. I found no NUMERALE_NUDUM or MAGICUS_NUDUS check among the
  examen codes in silva/fontes/silva_c89_semantica.h, and no
  numerale.sh tool. The follow-on wanted item ...QCHQ carries the
  canonical-form lint.
suggest: merge with "decimal numbers -> canonical Roman form: an
  examen lint + a silva fix" (keep MAGICUS_NUDUS there or as its own
  item)
