<!-- issue 00141 | source: tabularium 01M16YRSZ5MNMB59JPY59ZJWNX | written 2026-12-15 -->
# stml_attributum_capere returns entities ASYMMETRICALLY - the contract comment lies

slug: stml-attribute-get-entities-asymmetric
tabularium id: 01M16YRSZ5MNMB59JPY59ZJWNX
kind: question (quaestio)
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-08-29   last event: 2026-08-29
tags: stml, attributa, entia, defectus, contractus, documentatio
within: none
blocked by / blocks / follows / relates to: none
written by: Opus 5

## Description

DEFECT (proven 2026-08-29 by the construction-census agent, against the real parser by running it):

stml_attributum_capere [get attribute] reads two paths (inline in 'attributa', then attribute elements in the children prefix, lib/stml.c:4284). The documenting comment at lib/stml.c:4318 asserts "capere returns the MEANING for both". IT IS FALSE.

MEASURED:
  source `<x a="A &amp; B &lt;i&gt;"/>`
    capere("a") -> `A &amp; B &lt;i&gt;`   (RAW, still escaped)
  source `<x><@a=>A &amp; B &lt;i&gt;</></x>`
    capere("a") -> `A & B <i>`             (RESOLVED, plain text)

CAUSE: inline values are stored verbatim (never resolved - see stml.h "attribute values RAW on both paths"); values of attribute elements are ordinary TEXT nodes and have already gone through _unescape_entities (lib/stml.c:3392).

CONSEQUENCE: a consumer that escapes whatever capere returns escapes the inline form TWICE; one that does not escape emits the element form RAW (bare '<' and '&'). No consumer can act correctly with one branch. The emitter has to CHOOSE a branch according to the form it read - so capere CANNOT be used in emission.

ADDED NOTE (same inquiry): the parser REFUSES a name given twice (inline + element = status V, "attribute named twice", lib/stml.c:2874; twice as element lib/stml.c:2895). So a collision between the paths cannot happen - that is GOOD. But two inline attributes of the same name PASS the parser (STML_STRICTUM_ATTRIBUTUM_DUPLICATUM only [only under the strict flag]).

PROPOSED REPAIR (choose one):
 (a) capere resolves the inline form before returning (true symmetry; but existing consumers that expect the raw form may break - to be surveyed);
 (b) the comment is corrected to NAME the asymmetry, and another path is added (e.g. capere_crudum / capere_solutum [get raw / get resolved]).
Either way: the lying comment is a danger today, because a consumer believes it.

LINK: found while the stml->HTML tool was being designed (the emitter has to emit attributes); with 01M16XHBE2 (the ="true" collision) and 01M16YP7W1 (the '<!' circle).

Anchored to: lib/stml.c, symbol stml_attributum_capere.

## Notes

(none)

## Original (Latin)

### titulus

stml_attributum_capere entia ASYMMETRICE reddit - commentarium contractus mentitur

### corpus

DEFECTUS (probatus 2026-08-29 ab agente census-constructionum,
contra parsatorem verum cursu):

stml_attributum_capere duas vias legit (inscriptum in 'attributa',
deinde elementa attributorum in praefixo liberorum, lib/stml.c:4284).
Commentarium documentans ad lib/stml.c:4318 affirmat "capere SENSUM
ambobus reddit". FALSUM EST.

MENSUM:
  fons `<x a="A &amp; B &lt;i&gt;"/>`
    capere("a") -> `A &amp; B &lt;i&gt;`   (CRUDUM, adhuc effugatum)
  fons `<x><@a=>A &amp; B &lt;i&gt;</></x>`
    capere("a") -> `A & B <i>`             (SOLUTUM, textus planus)

CAUSA: valores inscripti verbatim conduntur (numquam soluti - vide
stml.h "valores attributorum CRUDI ambabus viis"); valores
elementorum attributorum nodi TEXTUS ordinarii sunt et per
_unescape_entities (lib/stml.c:3392) iam transierunt.

CONSEQUENTIA: consumens qui quidquid capere reddit effugit formam
inscriptam BIS effugit; qui non effugit formam elementi CRUDAM
emittit ('<' et '&' nudos). Nullus consumens uno ramo recte agere
potest. Emissor ramum ELIGERE debet secundum formam quam legit -
ergo capere in emissione adhiberi NON potest.

NOTA ADDITA (eiusdem inquisitionis): parsator nomen bis datum
RECUSAT (inscriptum + elementum = status V, "attributum bis
nominatum", lib/stml.c:2874; bis ut elementum lib/stml.c:2895).
Ergo collisio inter vias non datur - hoc BENE est. Sed duo
attributa inscripta eiusdem nominis parsatorem TRANSEUNT
(STML_STRICTUM_ATTRIBUTUM_DUPLICATUM solum).

REPARATIO PROPOSITA (una eligenda):
 (a) capere formam inscriptam solvat ante reditum (symmetria vera;
     sed consumentes exsistentes qui crudum exspectant frangi
     possunt - censendi);
 (b) commentarium corrigatur ut asymmetriam NOMINET, et via altera
     (e.g. capere_crudum / capere_solutum) addatur.
Utrumlibet: commentarium mendax hodie periculum est, quia
consumens eum credit.

NEXUS: inventum dum instrumentum stml->HTML designatur (emissor
attributa emittere debet); cum 01M16XHBE2 (collisio ="true") et
01M16YP7W1 (circulus '<!').

## Audit (2026-12-15)

verdict: still valid
evidence: stml_attributum_capere (lib/stml.c:4941) still returns the
  inline attr->valor as stored, and include/stml.h:44-45 still says
  attribute values are RAW on both paths; the element path returns the
  text child, whose entities the reader has resolved. The comment at
  lib/stml.c:4968-4974 still claims "capere SENSUM ambobus reddit"
  (returns the meaning for both). The 2026-12-02 worklog entry (builder
  picks `<@titulus=>` for values containing `"`) makes the element
  path more common, which widens the exposure. No decision found.
suggest: keep
