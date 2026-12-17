<!-- issue 00286 | source: tabularium 01M4ENBNRCV28GKDNH3REFGAM5 | written 2026-12-15 -->
# Code generation: the 'authored or reproducible' invariant, a generator contract, three forms, a GENERATUM edit guard

slug: code-generation-contract-and-edit-guard
tabularium id: 01M4ENBNRCV28GKDNH3REFGAM5
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-08   last event: 2026-10-08
tags: generatio, GENERATUM, conventiones, hamus
within: fabrica - makefile replacement (area)
blocked by / blocks / follows / relates to:
- born of (natum-de): Conventions as declared data: credo, code generation, libraries vs applications, kind prefixes, implicit manifest, medicus (apertum, open)

## Description
From the conversation of 2026-10-08 (vision …R43654). INVARIANT: every
byte of the repository is either written by an author or reproducible
from an author, and silva knows which (= the status classes …71YH
A59-A62: a derived thing is correct only if equal to its
recomputation). The Go model is kept: output COMMITTED (Fran: artifacts
compilable without a build step as stable entry points), GENERATUM
[generated] on line 1 + the regeneration command, a generata gate.
GENERATOR CONTRACT (to be written + the existing generators reviewed):
deterministic (order, no times, no absolute paths - run twice and
compare), a provenance header (generator, inputs, command), the
formatter INSIDE the action (committed = generator + formatter), #line
to the true source (diagnostics in the .stml). THREE FORMS: (a) a
generated file - works; (b) a generated region in a hand-written file -
prefer a separate file + #include; if necessary, a first-class region
'<generatum ab=...>' that silva/the formatter/examen/the gate know
(latina.h numbers first to migrate); (c) a generated file with
hand-written regions - order: generation gap (FabricaSutura as the
model; silva checks the hook contract) > source-to-source
transformation (C# async; A7.3) > last, 'manu id=' [by hand, id] by id,
orphans REFUSED never dropped, regions = an input of the action. Fran:
separation preferred. NAMES: suffix _generata (or prefix generata__ in
slices). GUARD: a PreToolUse hook refuses edits of GENERATUM files
('generated from X by Y; edit Y, run Z') - ~20 lines, first in order. A
generator from annotations: enum<->name tables (suturae_eventus_titulus,
_status_verbum switch by hand) first. Templ as the model: the source a
superset of the language, readable output beside the source, the LSP
treats the source first. Live example: quarta norma-spec-2 (.norma ->
C, extern gignentes [generators] checked by the linker).

## Notes
- 2026-10-08: Comparison with Fran's photograph (2026-10-08) - omitted
  items to add: (a) STRUCTURAL MUTATION of existing code (keep a table
  in agreement with functions, add a case in every switch over an enum)
  = kin of refactoring through silva.Editio - a tool run EXPLICITLY,
  never implicitly. (b) A generator from annotations = a silva query +
  a template; the template language = the existing STML macros
  (fragments, <<#@id ...>>), not a second language. (c) Older generated
  tables (silva_tabulae_*.c) predate the _generata convention - to be
  reviewed. (d) Proposed ORDER: 1 the edit guard (PreToolUse hook), 2
  the generator contract written + generators reviewed, 3 first-class
  generated regions (latina.h first), 4 the first generator from
  annotations (enum<->name), 5 resident fabrica (after credo verdicts).
  (e) A model slice apps/vicus/tabula/: tabula.stml (declaration:
  messages, state with class, servants, view), tabula.c by hand,
  generated (messages, state structures, dispatch, state machine,
  serialization per class, topology registration), a hand test over the
  generated scaffold.

## Original (Latin)
titulus: Generatio codicis: invariantia 'auctor aut reproducibile', contractus generatoris, tres formae, custos editionis GENERATUM

corpus: Ex colloquio 2026-10-08 (visio …R43654). INVARIANTIA: omnis octetus repositorii aut auctore scriptus aut ex auctore reproducibilis, et silva scit utrum (= classes status …71YH A59-A62: derivatum rectum solum si recomputationi aequale). Exemplar Go servatur: exitus COMMISSUS (Frani: artefacta sine gradu aedificandi compilabilia ut ingressus stabiles), GENERATUM in linea I + mandatum regenerationis, porta generata. CONTRACTUS GENERATORIS (scribendus + generatores exstantes recensendi): deterministicus (ordo, nulla tempora, nullae viae absolutae - bis currere et conferre), caput provenientiae (generator, inputa, mandatum), formator INTRA actionem (commissum = generator + formator), #line ad fontem verum (diagnostica in .stml). TRES FORMAE: (a) plagula generata - functionat; (b) regio generata in manu scripta - praefer plagulam separatam + #include; si necesse, regio prima classis '<generatum ab=...>' quam silva/formator/examen/porta noscunt (latina.h numeri primi migrandi); (c) plagula generata cum regionibus manu scriptis - ordo: generation gap (FabricaSutura ut exemplar; silva contractum hamorum probat) > transformatio fontis ad fontem (C# async; A7.3) > ultimo 'manu id=' per id, orphana RECUSATA numquam omissa, regiones = inputum actionis. Frani: separatio praelata. NOMINA: suffixum _generata (aut praefixum generata__ in sectionibus). CUSTOS: hamus PreToolUse editiones plagularum GENERATUM recusat ('ex X a Y generatum; Y edita, Z curre') - ~XX lineae, primum ordine. Generator ex annotationibus: tabulae enum<->nomen (suturae_eventus_titulus, _status_verbum switch manu) primum. Templ ut exemplar: fons superset linguae, exitus legibilis iuxta fontem, LSP fontem primum tractat. Exemplum vivum: quarta norma-spec-2 (.norma -> C, gignentes extern a linker probati).

## Audit (2026-12-15)
verdict: partly done
evidence: Step 1 of the proposed order is done:
  .claude/hooks/generata-custos.sh is a PreToolUse hook that refuses
  hand edits of files whose first line says GENERATUM. Not seen: a
  written generator contract, first-class generated regions, a
  generator from annotations.
suggest: rewrite to the remaining steps 2-5
