<!-- issue 00169 | source: tabularium 01M1ZYZB67KY00GD4CKQKYRSZ8 | written 2026-12-15 -->
# oratio: CLAUSE — a structure between sentence and word, a region for counting laws (one finite verb per clause, subject inside, cum + finite verb = conjunction, head binding inside the clause)

slug: oratio-clause-structure-between-sentence-word
tabularium id: 01M1ZYZB67KY00GD4CKQKYRSZ8
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-08   last event: 2026-09-08
tags: oratio, visio, resolutio, clausula, sudoku
within: (none)
blocked by / blocks / follows / relates to: continues (continuat)
  "oratio: classification by SLOTS (umbrae) ..." (wanted, open) and
  "oratio: classifications of LARGER units (sentence, paragraph,
  document) ..." (wanted, open); fulfilled by (implet) the decree
  "oratio: CLAUSE plan (Fran 2026-09-08, spec par. 2 decisions 43–47 +
  par. 7 plan T20) — the sudoku box: a stamp per element with a reason
  (unwritten = open), a clause node carrying umbrae (finite verb,
  subject), layers seed/extent/closure/chain, NO phrase structure,
  oracle = subtrees of finite roots" (decree, no status)

## Description

(Title detail: an INDEX slot 'clausula' on the elements, not a node.)

Fran 2026-09-08 (after T19j/T19l): 'clauses would be kind of emergent
of words, potentially even ambiguous what the clauses are, but once in
place an extra reasoning tool for word disambiguation; if we are
forced to move beyond adjacent words the natural next structure'.

CONSENSUS: clause = the sudoku 'box' (we have rows = adjacency and the
whole sentence, nothing in between). Three pieces of evidence from the
session point the same way: the strict gate (adjacency right but not
sufficient), Seneca's tail (distance = a substitute for 'same clause':
abstrusa/torta @10 in different clauses), cum conjunction (the
evidence is a governing finite verb, not an absent object — demotion
rejected four times).

FORM: an INDEX slot 'clausula' appended on the elements (like 'forma'
on the paragraph), stamped by a pass — elements stay flat; ordinals /
oracle / Python face unmoved; patterns capture the value ($c) like
number/gender; counting laws in the executor over 'the words of clause
k'.

SEEDS: CERTAIN subordinators (95%), relative forms (qui),
punctuation, coordinators between two finite verbs; nothing deciding =
one clause (join ambiguity as with form). Circularity (word class <->
clause boundary) = the normal state of candidate lists; the
segmentation itself is a list, each pass narrows the other.

FREE ORACLE: gold dependency trees in the vendored treebanks — the
subtree of each finite verb = the gold clause; a birth gate measures
on day one.

LAWS: one finite verb per clause (hidden single: a verb/noun
homograph), a nominative subject inside the clause (the verb's
person/number), cum + a finite verb inside the clause with no
ablative object = conjunction, loose head rules only inside the
clause.

TENSION: Seneca's verse — interwoven clauses, a clause = a set, not
an extent; a stamp by extent will fail there, the oracle will say how
often. Next: a design conversation -> spec par. 7 decisions -> T20
clause stamp + a gate against verb subtrees.

## Notes

- 2026-09-08: Design conversation 2026-09-08 HELD (after compaction):
  decree 01M20W7HH3 (decisions 43–47, spec par. 7 plan T20).
  Correction of one point of this wish: the clause IS a NODE in the
  sentence (carrying umbrae, decision 42 at sentence level); the
  elements stay flat and point to it by INDEX 'clausula' +
  'clausula-causa' — 'not a node' here meant 'elements not
  reparented'. Fran's question about the PHRASE: no structure (decision
  46). Next T20a.
- 2026-09-08: T20a committed f05862f6 (2026-09-08): stamp layers I–III
  + oracle in the tree; purity pinned 738/829/864 (CIRCSE/LLCT), pairs
  518/740/771; closure the lowest layer (491/650/657) as predicted;
  residue = a second finite verb with no seed (asyndeton) = law I of
  T20c. See decree 01M20W7HH3.

## Original (Latin)

titulus: oratio: CLAUSULA - structura inter sententiam et vocabulum (locus INDEX 'clausula' in elementis, non nodus), regio legum numerantium: verbum finitum unum per clausulam, subiectum intra, cum + verbum finitum = coniunctio, ligatio capitis intra clausulam

corpus: Fran 2026-09-08 (post T19j/T19l): 'clauses would be kind of emergent of words, potentially even ambiguous what the clauses are, but once in place an extra reasoning tool for word disambiguation; if we are forced to move beyond adjacent words the natural next structure'. CONSENSUS: clausula = 'capsa' sudoku (habemus ordines = vicinitas et sententiam totam, nihil inter). Testimonia sessionis tria eodem spectant: ianua stricta (vicinitas recta sed non sufficiens), cauda Senecae (distantia = substitutum 'eiusdem clausulae': abstrusa/torta @10 clausulis diversis), cum coniunctio (testimonium verbum finitum regens, non obiectum absens - depressio quater reiecta). FORMA: locus INDEX 'clausula' appensus in elementis (ut 'forma' in paragrapho), a cursu stampatus - elementa plana manent, ordinales/oraculum/facies Pythonica immoti; exemplaria valorem capiunt ($c) ut numerum/genus; leges numerantes in exsecutore super 'vocabula clausulae k'. SEMINA: subordinantes CERTAE (95 %), formae relativae (qui), interpunctio, coordinantes inter verba finita duo; nihil decidente = clausula una (vergentia iunctionis ut forma). Circularitas (classis vocabuli <-> limes clausulae) = status normalis listarum candidatorum; segmentatio ipsa lista, cursus alter alterum angustat. ORACULUM GRATIS: arbores dependentiarum aureae in thesauris venditis - subarbor verbi finiti cuiusque = clausula aurea; porta natalis metitur die primo. LEGES: verbum finitum unum per clausulam (hidden single: homographum verbi/substantivi), subiectum nominativum intra clausulam (persona/numerus verbi), cum + verbum finitum intra clausulam sine obiecto ablativo = coniunctio, regulae capitis laxae intra clausulam solum. TENSIO: versus Senecae - clausulae intertextae, clausula = copia non extentum; stampa per extentum ibi fallet, oraculum quoties dicet. Proximum: colloquium consilii -> spec par. VII decisiones -> T20 stampa clausulae + porta contra subarbores verborum.

## Audit (2026-12-15)
verdict: partly done
evidence: oratio/fontes/oratio_clausula.{c,h} exist; the register
  carries 'clausulae' on the sentence (oratio/grammatica/
  oratio.registrum.stml:29) and a clause kind (line 441, T20a, decisions
  43–44). oratio_clausula.c:996 handles asyndeton. Which of the four
  counting laws are enforced in the executor was not checked.
suggest: keep, or rewrite to the counting laws not yet built (check
  against the decree 01M20W7HH3)
