<!-- issue 00194 | source: tabularium 01M2VE5HFG6SB9HFD6R74JAVDV | written 2026-12-15 -->
# SPLIT: split a value into structured parts (the prefix door without a prefix; rule 3)

slug: stml-split-value-into-parts
tabularium id: 01M2VE5HFG6SB9HFD6R74JAVDV
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-18   last event: 2026-09-18
tags: stml, exemplaria, lint, crusta, split, parse
within: none
blocked by / blocks / follows / relates to: none

## Description
FRAN'S DESIGN 2026-09-18, from the conversation about rule 3 (/tmp).

PROBLEM: a value that has INTERNAL structure which the outer grammar does
not see. '/tmp/foo' is ONE token whose text is the whole path; so 'carries
the prefix /tmp/' needs PREFIX matching (gap (b) of census 01M2PRPGBC,
code 83, the door of the template vocabulary). The same shape elsewhere:
awk programs inside quotes (the original census: grep 'function' counted
two files, truly ZERO), shell generated inside 'echo'
(tools/linux/probatio.sh:53).

DESIGN: SPLIT the value and give back a structure that the EXISTING
vocabulary can already match.

    <SPLIT de="$prior" output="$partes" character="/">&@b;</SPLIT>

  -> <partes>
       <pars n="0" sedes="..." octeti="...">tmp</pars>
       <pars n="1" sedes="..." octeti="...">foo</pars>
     </partes>

Then 'pars n="0" whose text is "tmp"' is an EXACT TEXT match - which the
vocabulary has today. The prefix door is GONE AROUND, not opened.

WHY THIS SHAPE (against docs/stml-reference.md par. 19-20):
- 'de="$prior"' as everywhere: the incoming relation. 'de="@arg"' is
  RESERVED for EXEMPLAR (defect 13), so pointing the scope directly at a
  capture would touch a reserved form - avoided.
- the body '&@b;' is a projection of a slot, exactly as
  '<situs>&@t;</situs>' already does. An EXISTING shape, not a new one.
- 'output="$x"' singly assigned, to be consumed below (18).
- relation -> relation, rows EXTENDED (captures are inherited), so it
  threads inside <CATENA> like any link.

The 'n' ATTRIBUTE (Fran): the order could be inferred from position, but
an explicit n is more useful - a match 'first part' can be written
without an ordered subsequence.

POSITIONS TO BE CARRIED (Fran: 'no reason not to'). AND THIS IS
NECESSARY, not ornament: a finding of level II cannot be LOCATED without
a position, and materia_diagnostica_plena REFUSES such a thing
(c798d1fe). Position of a part = start of the parent + offset inside the
value. CAUTION: the doctrine of positions says 'a DERIVED token is a
point without width' (md, oratio) - if a part were treated so, all of
rule 3's findings would become unlocatable. Parts should carry TRUE
positions, not points.

PURITY: SPLIT does NOT touch the world. It derives from bytes already in
the document, so no input, no hashing, no approval - which <PARSE
via=...> requires (banked readings, stml-exemplaria-interview.md par.
V.4). So SPLIT is NOT a smaller PARSE but a DIFFERENT and much cheaper
thing.

THE LIMIT TO HOLD (law VIII.2 of the view: 'no expression language in
the data plane, ever'): SPLIT is ONE NAMED operation with one parameter -
a table, not a program (M7). The danger is the next step: <IUNGE>
[join], <MUTA> [change], <CONGRUE regula=> [match by rule]. The line:
NAMED derivations driven by a table, never composable expressions.

<PARSE lingua="..."> REMAINS THE LARGER DOOR (Fran: 'some day the inner
text of any language whose materia parser we have'). Not now. SPLIT is a
special case that does NOT need that machinery.

TRIGGER: rule 3 (/tmp). See 01M2PRPGBC for the census; most sites carry
the BARE shape ('/tmp/o.o'), a few the interpolated one
('/tmp/${lib_name}.o', where the prefix is already its own element).

OPEN QUESTION that rule 3 must settle before being written: what is
unique enough. '$$' and 'mktemp XXXXXX' are safe; '/tmp/p_$titulus' is
unique per TITLE, not per RUN - and PROBATIONES_FILA runs suites in
parallel. Doctrine, not machinery.

## Notes
- 2026-09-18: TRIGGER WEAKENED on the same day the design was written
  (2026-09-18).

  SPLIT was designed for the sake of rule 3 (/tmp): to go around the
  prefix gap. The full census then showed that rule 3 does NOT DESERVE a
  body - 34 sites, ONE defect, and that in a script nothing calls (see
  01M2PRPGBC, the note of the full census).

  So the design STANDS and remains good; the reason for building it HAS
  FALLEN.

  IF IT IS BUILT, LET THE REASON BE ANOTHER:
  - awk programs inside quotes (the original census stumbled on this:
    grep 'function' counted two files, truly ZERO) - that is the
    strongest surviving reason
  - shell generated inside 'echo' (tools/linux/probatio.sh:53 generates
    shell for the container)
  - <PARSE lingua="..."> for languages whose materia parsers we have
    (Fran: 'some day', not now)

  THIS IS NOTED SO THAT THE DESIGN IS NOT CARRIED BY A DEAD REASON. This
  arc itself earned the law that this instance proves: a capability is
  not proved by its tests until a REAL thing uses it - and here the real
  thing (rule 3) took away its own reason BEFORE building, which is the
  best way that can happen.

## Original (Latin)
titulus: SPLIT: valorem in partes structuratas findere (ianua praefixi sine praefixo; regula III)

corpus:
```
CONSILIUM FRANI 2026-09-18, ex colloquio de regula III (/tmp).

PROBLEMA: valor qui structuram INTERNAM habet quam grammatica externa non videt. '/tmp/foo' lexema UNUM est cuius textus via tota est; ergo 'praefixum /tmp/ fert' congruentiam PRAEFIXI poscit (lacuna (b) census 01M2PRPGBC, codex 83, ianua vocabularii exemplarium). Eadem forma alibi: programmata awk intra apices (census originalis: grep 'function' duas plagulas numerabat, verum ZEPHYRUM), crusta generata intra 'echo' (tools/linux/probatio.sh:53).

CONSILIUM: valorem FINDERE et structuram reddere quam vocabularium EXSTANS iam congruere potest.

    <SPLIT de="$prior" output="$partes" character="/">&@b;</SPLIT>

  -> <partes>
       <pars n="0" sedes="..." octeti="...">tmp</pars>
       <pars n="1" sedes="..." octeti="...">foo</pars>
     </partes>

Deinde 'pars n="0" cuius textus "tmp" est' congruentia TEXTUS EXACTI est — quam vocabularium hodie habet. Ianua praefixi CIRCUMITUR, non aperitur.

FORMA CUR HAEC (contra docs/stml-reference.md par. XIX-XX):
- 'de="$prior"' ut ubique: relatio ingrediens. 'de="@arg"' in EXEMPLAR RESERVATUM est (vitium XIII), ergo ad capturam directe scopum ponere formam reservatam tangeret — vitatur.
- corpus '&@b;' proiectio loculi est, exacte ut '<situs>&@t;</situs>' iam facit. Forma EXSTANS, non nova.
- 'output="$x"' singulariter assignatum, infra consumendum (XVIII).
- relatio -> relatio, ordines EXTENSI (capturae hereditantur), ergo intra <CATENA> ut nexus quilibet filatur.

'n' ATTRIBUTUM (Fran): ordo inferri posset ex positione, sed n explicitum utilius est — congruentia 'pars prima' scribi potest sine subsequentia ordinata.

SEDES PORTANDAE (Fran: 'nulla causa cur non'). ET HOC NECESSARIUM EST, non ornamentum: inventum gradus II sine sede LOCARI non potest, et materia_diagnostica_plena tale RECUSAT (c798d1fe). Sedes partis = initium parentis + offset intra valorem. CAUTIO: doctrina sedium dicit 'lexema DERIVATUM punctum sine latitudine est' (md, oratio) — si pars ita tractetur, inventa omnia regulae III inlocabilia fierent. Partes sedes VERAS ferant, non puncta.

PURITAS: SPLIT mundum NON tangit. Ex octetis iam in documento derivat, ergo nulla ingressio, nulla hashatio, nulla approbatio — quae <PARSE via=...> poscit (lectiones bancatae, stml-exemplaria-interview.md par. V.4). SPLIT ergo NON est PARSE minor sed res ALIA et multo vilior.

LIMES TENENDUS (lex VIII.2 visionis: 'nullum idioma expressionum in plano datorum, umquam'): SPLIT est operatio UNA NOMINATA cum parametro uno — tabula, non programma (M7). Periculum est gradus proximus: <IUNGE>, <MUTA>, <CONGRUE regula=>. Linea: derivationes NOMINATAE tabula actae, numquam expressiones componibiles.

<PARSE lingua="..."> MANET IANUA MAIOR (Fran: 'aliquando textum internum linguae cuiuslibet cuius parsatorem materiae habemus'). Non nunc. SPLIT casus specialis est qui machinam illius NON poscit.

TRIGGERUM: regula III (/tmp). Vide 01M2PRPGBC pro censu; sedes plurimae formam NUDAM ferunt ('/tmp/o.o'), paucae interpolatam ('/tmp/${lib_name}.o', ubi praefixum iam elementum proprium est).

QUAESTIO APERTA quam regula III solvere debet ante scribendam: quid satis unicum sit. '$$' et 'mktemp XXXXXX' tuta; '/tmp/p_$titulus' per TITULUM unicum est, non per CURSUM — et PROBATIONES_FILA suitas parallelas currit. Doctrina, non machina.
```

## Audit (2026-12-15)
verdict: still valid (as a design; its reason has fallen, per its own
  note)
evidence: no SPLIT operation in materia/fontes (grep for SPLIT finds
  nothing there or in docs/stml-reference.md). No /tmp rule (rule 3) in
  crusta/lintrum/ (only nt-aequalitas.stml, vexilla-domus.stml,
  effectus/). The ticket's own 2026-09-18 note says the trigger (rule 3)
  fell away; none of the surviving reasons (awk inside quotes, shell in
  echo, PARSE lingua=) was found built either.
suggest: keep as parked design, or re-kind it as parked work with no
  trigger, since nothing currently pulls it
