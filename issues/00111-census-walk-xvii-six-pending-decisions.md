<!-- issue 00111 | source: tabularium 01KZS669SV59AFQDEXS0W3RKDM | written 2026-12-15 -->
# census walk XVII: six decisions for Fran pending from the second visitor run

slug: census-walk-xvii-six-pending-decisions
tabularium id: 01KZS669SV59AFQDEXS0W3RKDM
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-08-11   last event: 2026-08-12
tags: census, semen, regeneratio, ambulatio, documentatio
within: .census file (a region of the house)
responds to (respondet-ad): note "Regeneration II (advena-ii): report -
  catechism XIV/XV, structural review" (a note; no status)
signature: Fable 5

## Description
The list of work for walk XVII, PENDING until Fran steers it (note
01KZS65M0B carries the report):

I. Inline latina.h VERBATIM ('the seed leaves out the seed': the
   difference rule asks for it most of all).
II. Carry one complete library: piscina.h + piscina.c +
   probatio_piscina.c (the exemplar already NAMED canonical but not
   carried; five top guesses die at one stroke).
III. Move the HARVEST down into the index (walks = entities = truth,
   commentary = narrative: a truth contract against duplication);
   purge the 'the visitor found' notes (provenance belongs to the
   tabularium).
IV. A coverage marker with a path (ls include/*.h | wc -l against the
   named libraries).
V. A vendoring decision: silva vendors stml; vendoring is excluded from
   'domestic dependency' (true but unsaid; grade 2 was defended that
   way).
VI. The examination for the third regeneration: TASKS, not questions
   (write piscina.h, write a small canon, state the tree and the build
   command; the catechism measures overfitting).

After XVII: orphans 'justified against reaching' through final arcs
(the causal layer is ready, the causat fork is the TRIGGER); fictor v0
is the next big arc (generate a fictitious document from the monolith,
with canon_examen as judge; all its prerequisites were laid today:
direction, the table of seats, the causal layer).

## Notes
- 2026-08-12: DATA FOR DECISION V (vendoring), measured 2026-08-12
  while the census's dependency arcs were being filled (44f7de7).

  WHAT SILVA ACTUALLY DOES (silva/amalgamare.sh:37-40): it COMPILES six
  house libraries from RADIX_DIR/lib/, it does not vendor them:
  piscina, chorda, chorda_aedificator, xar, tabula_dispersa, friatio,
  with -I$RADIX_DIR/include. So these dependencies are ORDINARY, not
  vendored.

  STML IS DIFFERENT: silva/fontes carries NO copy of stml.h;
  silva_annotationes.h and silva_quaestiones.c include the REAL stml.h
  (include/). What is 'vendored' is the amalgamator's OUTPUT:
  silva/amalgama/silva.c photographs stml inlined. So vendoring here is
  a BUILD ARTIFACT, not a shape of the source.

  SO THE QUESTION SHARPENS: the decision is not simply 'is vendoring a
  dependency', but TWO distinct things:
    (a) six libraries linked in the ordinary way -> silva grade III at
        least
    (b) stml included by source (the amalgam only photographs it) ->
        silva grade V
  If (a) and (b) both count, silva's grade = V (stml = IV). If
  vendoring is excluded but (a) stays, grade = III. Only today's
  census (II) answers NEITHER; it was born of INCOMPLETE arcs, not of a
  decision.

  SILVA'S GRADE WAS LEFT UNTOUCHED in 44f7de7 (alone of the 14) so as
  not to pre-empt your decision. All the other 13 were checked against
  the measured interface graph and agree.

  ADJACENT: the definition of grade itself has changed (of necessity,
  not by choice): the graph of BODIES carries two cycles (lib/chorda.c
  -> chorda_aedificator.h; lib/stml.c -> selectio.h), where 'maximum +
  1' is undefined. Grade now sits on the graph of INTERFACES, which was
  proved acyclic. This does not prejudge decision V but changes its
  shape: the question is about the arcs silva has in its HEADERS.

## Original (Latin)
titulus:

    Ambulatio XVII censūs: sex decisiones Franis ex advena II pendentes

corpus (exactly as stored):

Index operum ambulationis XVII, PENDENS donec Fran regat (nota 01KZS65M0B relationem fert): I. latina.h VERBATIM inlineare ('semen semen omittit' - regula differentiae eam poscit maxime); II. bibliothecam unam perfectam portare: piscina.h + piscina.c + probatio_piscina.c (exemplar iam NOMINATUM canonicum nec portatum - quinque coniecturae summae uno ictu moriuntur); III. MESSIS ad indicem demittere (ambulationes entia veritas, commentum narratio - pactum veritatis contra duplicatum), notas 'advena invenit' expurgare (provenientia tabulario pertinet); IV. signum coperturae cum via (ls include/*.h | wc -l contra bibliothecas nominatas); V. decretum venditionis: silva stml vendit - venditio ex 'dependentia domestica' excluditur (verum sed non dictum, gradus 2 ita defensus); VI. examen tertiae regenerationis OPERA non quaestiones (scribe piscina.h, scribe canonem parvum, dic arborem et mandatum aedificationis - catechismus overfitting mensurat). Post XVII: orbi 'iustificatum contra pertingens' per arcus finales (stratum causale paratum, causat furca TRIGGER); fictor v0 arcus magnus proximus (generare documentum fictum ex monolitho, canon_examen iudice - praerequisita omnia hodie posita: directio, tabula sedium, stratum causale).

## Audit (2026-12-15)
verdict: still valid
evidence: rhubarb.census:3 still heads itself 'ambulatio XVI' (walk
  XVI), so walk XVII has not been done; rhubarb.census:431-434 still
  says the vendoring rule is 'still to be said - parked for walk
  XVII' (decision V). No sign that decisions I-VI were taken. Last
  change to rhubarb.census: 1efc58b23 (2026-10-08).
suggest: keep (it waits on Fran's six decisions)
