<!-- issue 00077 | source: tabularium 01KYCVNJ0HJ77TJ5HQJVK45P9W | written 2026-12-15 -->
# examen: a 'servat' (retains) contract - pointer lifetime (stack/arena) as the second member of the contract family

slug: examen-retains-contract-pointer-lifetime
tabularium id: 01KYCVNJ0HJ77TJ5HQJVK45P9W
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-07-25   last event: 2026-07-25
tags: examen, silva, visio, annotationes, lint
within: none
blocked by / blocks / follows / relates to:
  - extends: Comment annotations: C89 with deep types (a TypeScript-shaped vision) [parked work, parcatum = parked] (01KXTX7FA3261E985ASTS74MFG)
  - is fulfilled by: Fluxus of forms: a provenance lattice as a framework - five analyses from one foundation [wanted, apertum = open] (01KYJQ7THMCM2YEVJ7JZFG5R8K)

## Description

From a real fault 2026-07-25 (forum, the sententias_parsare handler):

  character hex[SIGILLUM_HEX_MENSURA];        /* STACK */
  json_chorda_creare(piscina, _ch_forum(hex)) /* dangling */

json_chorda_creare keeps the string WITHOUT copying the bytes. So a pointer into a reclaimed stack. FORM OF FAILURE: not a crash, not a rejection, but a HANG - the JSON series read the bytes received, the overlay could parse nothing, the promise never resolved. The catch never fired. The smoke test found it, but EXPENSIVELY (full runs, notes, a baseline through git stash).

CENSUS DONE (2026-07-25): _ch helpers (string from literals, WITHOUT copy) in 18 files; json_chorda_creare at 156 sites. Three sites have the dangerous form - villa_agens _campus (a const character* parameter, callers pass literals), gesta.c:1116 (a ternary of literals), villa_agens:891 (piscina_allocare + sprintf). ALL SAFE, but each for a different reason (literals / literals / arena), and NONE guarded by a tool. Lifetime is held by convention only.

WHAT ALREADY EXISTS (found by inspection, not by guessing):
- silva_c89_fluxus.c: a CFG at statement granularity per function, with &&/||/?: splitting and reachability
- silva_c89_fluxus_datorum.c: def/use events in evaluation order, a fixed-point substrate
- FLUXUS_EVENTUM_DEFINITIO_LOCI: '&x' is ALREADY a first-class event
- A LIVE CONTRACT FAMILY: <contractus param="NOMEN" modus="accumulat"/> in a header prototype; headers supplied => each TU [translation unit] sees the contract in its own parse (interprocedural WITHOUT whole-program analysis). Codes 77 (violated) / 78 (STALE - declared but the body never reads the pointee) / 79 (missing, advisory). Live at silva_nodus.h:172. The source itself calls it 'the FIRST semantic vocabulary family' - so a second member is a DESIGNED extension point, not a new machine.

PLAN: modus="servat" [mode = retains] as the second member.

THE DIVISION OF WORK FALLS ON THE TU BOUNDARY (which is why the contract already lives in header prototypes):
- ACROSS TUs => ANNOTATE. 'json_chorda_creare keeps the parameter's pointer beyond the call' CANNOT be seen locally. ~12 constructors, ~12 lines.
- WITHIN a TU => INFER. '_ch returns an alias of its argument' - _ch is always 'interior', its body visible, silva already parses it. Free.
- 'where hex lives' => INFER (storage class; the semantics already has it)
- 'which functions still need annotating' => INFER (analogous to code 79). So the set of annotations is DISCOVERED, not hunted by hand.

TRULY NEW MACHINERY (small): (a) A LIFETIME LATTICE - stack cell < arena mark < arena < static; (b) a new event: an aggregate identifier in an argument where it DECAYS into a pointer (our fault has NO '&' - hex decays). NOTE: that decay is not modelled now is INFERRED from the header (which models '&x' explicitly and calls element reads invisible) - to be CONFIRMED in the .c before planning.

WHAT IS WORTH MORE: THE ARENA FLAVOUR. A string pointing into an arena that piscina_reficere [reset] later reclaims = the same fault, with worse ergonomics (no scope exit to pin an anchor to). The villa_lectores header already warns of it in prose. A vocabulary that can say 'this must outlive that arena' covers BOTH - that is the version worth careful design.

CHEAP INTERIM (if the full arc is deferred): an almost syntactic rule - 'an identifier declared as character X[N] (an automatic array) CANNOT be an argument of the _ch family'. One storage-class check, no flow analysis. PRECISION MEASURED today: 100% on the present corpus (every _ch argument is a literal, a parameter, or an arena pointer) - so ZERO false positives. It would have fired exactly on my line.

BEWARE: the cost is not writing the code but FALSE POSITIVES. A noisy lint is ignored (the doctrine of tool trust). So 'examen -census' before shipping is OBLIGATORY - precision must be measured, not hoped for.

Related: 01KXTX7FA3 (the annotations vision - an erasable layer), 01KYBMCEYW (signed subtraction; the same form - a house fault that no general tool knows), 01KY3JWF (the accumulat contract, the pattern).

## Notes

(none)

## Original (Latin)

titulus: examen: contractus 'servat' - vita monstratorum (acervus/arena) ut secundum membrum familiae contractuum

corpus:

Ex vitio vero 2026-07-25 (forum, tractator sententias_parsare):

  character hex[SIGILLUM_HEX_MENSURA];        /* ACERVI */
  json_chorda_creare(piscina, _ch_forum(hex)) /* pendulum */

json_chorda_creare chordam SINE copia octetorum servat. Ergo monstrator in acervum reciperatum. FORMA DEFECTUS: non ruina, non reiectio, sed PENDENTIA - series JSON octetos receptos legit, velamen nihil parsare potuit, promissum numquam solvit. Catch numquam flagravit. Fumus id invenit, sed CARE (cursus pleni, brevicula, baseline per git stash).

CENSUS FACTUS (2026-07-25): auxilia _ch (chorda ex litteris, SINE copia) in XVIII plagulis; json_chorda_creare CLVI sedes. Tres sedes formam periculosam habent - villa_agens _campus (parametri constans character*, vocatores litteras dant), gesta.c:1116 (ternarius litterarum), villa_agens:891 (piscina_allocare + sprintf). OMNES TUTAE, sed unaquaeque alia ratione (litterae / litterae / arena), et NULLA per instrumentum custodita. Vita per conventionem sola tenetur.

QUOD IAM EXSTAT (inventum inspiciendo, non coniciendo):
- silva_c89_fluxus.c: CFG granularitate sententiarum per functionem, cum fissione &&/||/?: et attingibilitate
- silva_c89_fluxus_datorum.c: eventa def/usus ordine aestimationis, substratum puncti fixi
- FLUXUS_EVENTUM_DEFINITIO_LOCI: '&x' IAM eventum primae classis est
- FAMILIA CONTRACTUUM VIVA: <contractus param="NOMEN" modus="accumulat"/> in prototypo capitis; capita praebita => TU quaeque contractum in parsura sua videt (interproceduralis SINE analysi totius programmatis). Codices 77 (violatus) / 78 (STALUS - declaratus sed corpus pointee numquam legit) / 79 (absens, suasorium). Vivum in silva_nodus.h:172. Fons ipse eam 'familia vocabularii semantica PRIMA' vocat - ergo membrum secundum est punctum extensionis DESIGNATUM, non machina nova.

CONSILIUM: modus="servat" ut membrum secundum.

DIVISIO OPERIS CADIT IN TERMINUM TU (quod est cur contractus in prototypis capitum iam vivit):
- TRANS TU => ANNOTA. 'json_chorda_creare monstratorem parametri ultra vocationem servat' videri localiter NEQUIT. ~XII constructores, ~XII lineae.
- INTRA TU => INFERE. '_ch alias argumenti reddit' - _ch semper 'interior' est, corpus visibile, silva iam parsat. Gratis.
- 'ubi hex vivit' => INFERE (classis repositionis; semantica iam habet)
- 'quae functiones adhuc annotandae sunt' => INFERE (analogum codicis 79). Ergo copia annotationum INVENITUR, non manu venatur.

MACHINA VERE NOVA (parva): (a) RETICULUM VITAE - cella acervi < nota arenae < arena < statica; (b) eventum novum: identificator aggregati in argumento ubi in monstratorem DEGENERAT (vitium nostrum '&' NON habet - hex degenerat). NOTA: quod degeneratio nunc non modelatur INFERTUR ex capite (quod '&x' explicite modelat et lectiones elementorum invisibiles vocat) - in .c CONFIRMANDUM ante consilium.

QUOD PLUS VALET: SAPOR ARENAE. Chorda arenam spectans quam piscina_reficere postea recipit = idem vitium, ergonomia peiore (nullus exitus scopi ad quem ancoram figas). Caput villa_lectores id iam prosa monet. Vocabularium quod dicere potest 'hoc arenam illam superstes esse debet' UTRUMQUE tegit - id est versio digna consilio diligenti.

INTERIM VILE (si arcus plenus differtur): regula fere syntactica - 'identificator ut character X[N] declaratus (acies automatica) argumentum familiae _ch esse NEQUIT'. Una inspectio classis repositionis, nulla analysi fluxus. PRAECISIO MENSURATA hodie: C centesimae in corpore praesenti (omne argumentum _ch est littera, parametrus, aut monstrator arenae) - ergo ZERO falsi positivi. In lineam meam exacte flagrasset.

CAVE: pretium non est codicem scribere sed FALSOS POSITIVOS. Lint clamosus ignoratur (doctrina fidei instrumentorum). Ideo 'examen -census' ante missionem OBLIGATORIUS est - praecisio mensuranda, non speranda.

Cognata: 01KXTX7FA3 (visio annotationum - stratum erasabile), 01KYBMCEYW (subtractio insignata; eadem forma - vitium domesticum quod nullum instrumentum generale novit), 01KY3JWF (contractus accumulat, exemplar).

## Audit (2026-12-15)

verdict: still valid
evidence: the contract family still has only modus="accumulat"
  (silva/fontes/silva_nodus.h lines 87-97); a search of silva/,
  include/ and lib/ for modus="servat" or a "servat" contract mode
  found nothing, and no lifetime lattice or automatic-array-to-_ch
  rule was found in silva/fontes/silva_c89_semantica.c.
suggest: keep
