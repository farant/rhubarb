<!-- issue 00615 | source: tabularium 01M8T3540TXN738WA8PE6WHBQB | written 2026-12-15 -->
# Guarded memory in the interpreter: object bounds and lifetime per pointer (the Fil-C idea), for an interactive C environment

slug: interpreter-guarded-memory-fil-c
tabularium id: 01M8T3540TXN738WA8PE6WHBQB
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-12-02   last event: 2026-12-02
tags: officina, interpres, memoria, tutela, colloquium
within: none
blocked by / blocks / follows / relates to: none

## Description
Conversation with Fran 2026-12-01 (during M5b II.4).

IDEA: do what Fil-C does in compiled code - every pointer knows its
object, every access is checked - in the officina's INTERPRETER,
where every layer is ours (the lowering knows size and type, the
machinula mediates every access, the regio [the allocator arena]
sees every allocation).

TODAY: a read or write stops on a null pointer, a low pointer, one
outside the arena, and missing external data; the arena guard writes
poison 0xAA/0xDD and checks frees. MISSING: WHICH OBJECT a pointer
belongs to - an overrun into a neighbouring object goes through.

TO CATCH (a halt at the faulting line, naming the object and where it
was allocated): overrun past the end of an array/field; use after
free AND after a pool is purged or destroyed (common tools do not see
this - arena memory looks valid); a pointer to a local after return;
reading memory never written; double or foreign free; a call through
a bad function pointer or with a mismatched signature; an integer
used as a pointer; a string past its length (a libc function looking
for the terminator).

IN A SESSION (colloquium, vindex): a RECOVERABLE halt (the bad write
not done - the session intact, the function fixed and called again);
'where does this point?' has a true answer; a leak = a query.

DOES NOT GIVE: protection in a binary clang emits; logic errors; the
libc boundary (each builtin must say what it reads/writes).

DIFFICULTY (an estimate, not designed): in the interpreter about one
M5 section - the hard part is a pointer written to memory and read
back; in the native back end much harder (not recommended). A CHEAP
FIRST STEP: bounds of heap and pool allocations only ('which
allocation is this pointer in'), without tracking through memory.
After M5b; not in section II.

Signature: Fable 5.2.

## Notes
(none)

## Original (Latin)
titulus: memoria custodita in interprete: fines obiectorum et vita per monstratorem (idea Fil-C), pro ambitu C interactivo

corpus: Colloquium cum Frano 2026-12-01 (inter M5b II.4). IDEA: quod Fil-C in codice compilato facit - omnis monstrator obiectum suum novit, omnis accessus probatur - in INTERPRETE officinae facere, ubi omnia strata nostra sunt (demissio magnitudinem et typum novit, machinula omnem accessum mediat, regio omnem allocationem videt). HODIE: lectio/scriptura monstratorem nullum, humilem, extra regionem et datum externum absens sistit; custodia regionis venenum 0xAA/0xDD ponit et liberationem probat. DEEST: CUI OBIECTO monstrator pertineat - excursus in obiectum vicinum transit. CAPIENDA (halitus ad lineam culpae, obiectum et locus allocationis nominati): excursus ultra finem tabulae/campi; usus post liberationem ET post piscinam purgatam aut destructam (instrumenta communia hoc non vident - memoria arenae valida videtur); monstrator ad localem post reditum; lectio memoriae numquam scriptae; liberatio duplex aut aliena; vocatio per monstratorem functionis malum aut signatura dispar; integer ut monstrator; chorda ultra mensuram (functio libc terminatorem quaerens). IN SESSIONE (colloquium, vindex): halitus RECUPERABILIS (scriptura mala non facta - sessio integra, functio emendatur et iterum vocatur); 'quo monstrat hoc?' responsum verum habet; effluxus = quaestio. NON DAT: tutelam in binario clang misso; errores logicos; limes libc (quodque aedificatum dicere debet quid legat/scribat). DIFFICULTAS (aestimatio, non designata): in interprete circa sectionem unam M5 - pars dura est monstrator in memoriam scriptus et relectus; in dorso nativo multo durior (non suadetur). GRADUS PRIMUS VILIS: fines allocationum cumuli et piscinae solum ('in qua allocatione est hic monstrator'), sine vestigio per memoriam. Post M5b; non in sectionem II.

## Audit (2026-12-15)
verdict: still valid
evidence: the arena guard poison is still the only object-level
  guard (officina/fontes/officina_regio.c:50-51,
  ACERVUS_VENENUM_ALLOCATIONIS 0xAA / ACERVUS_VENENUM_LIBERATIONIS
  0xDD). No per-pointer object or allocation-bounds tracking found
  (grep for Fil-C / allocation bounds in officina/fontes and
  phase-log.md finds nothing). M5b II.7b (phase-log.md:6959) made
  builtins check pointers "like an interpreted read or write" - the
  same null/low/out-of-arena checks, not object bounds.
suggest: keep
