<!-- issue 00135 | source: tabularium 01M0EEK3YYEYVBWV9BFWD028D5 | written 2026-12-15 -->
# librarium_collector builds STML by hand-concatenation - entities are not escaped (correct by luck)

slug: librarium-collector-stml-not-escaped
tabularium id: 01M0EEK3YYEYVBWV9BFWD028D5
kind: question (quaestio)
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-08-20   last event: 2026-08-20
tags: stml, entia, librarium, rectum-per-fortunam, latens
within: none
blocked by / blocks / follows / relates to: none
written by: Fable 5

## Description

FOUND while the blast radius of the stml fix (01M0EDQ735BV) was being closed, 2026-08-19.

tools/librarium_collector.c builds its STML [the house markup language] by hand: _generare_stml (line 168) concatenates strings in a ChordaAedificator [string builder] ("  <liber numerus=\"" ... liber->titulus ... "</titulus>\n"), and NEVER calls the writer stml_scribere (although it includes stml.h - for reading). So NO entity escaping happens: any title is put verbatim into the text content.

MEASURED in book_assets/librarium.stml (a COMMITTED artefact):
- CLXXV (175) raw ampersands in the file (e.g. 'Fleur & Blanchefleur', 'Comedies, Histories, & Tragedies', "Rich'd Hooker, George Herbert, &c")
- ZERO of them followed by a known entity name (&lt; &gt; &amp; &quot; &apos;)
- ZERO bare '<' in text content

THEREFORE: the file reads CORRECTLY today - but BY LUCK, not by construction. The stml reader is deliberately lenient (an unknown entity passes as literal text, include/stml.h measured 2026-08-06), so '& Blanchefleur' survives the round trip unharmed.

FAILURE MODE: the day a Gutenberg title literally contains '&amp;' or '&lt;' (books about markup exist) - the reader will resolve it to '&' or '<' and the title will be silently corrupted. A title with a bare '<' would break the file entirely. Neither happens today; both are chance, not a guard.

OBVIOUS FIX: use the real writer (stml_elementum_creare + stml_textum_creare + stml_scribere), which already does symmetric escaping - in the same place where the collector already uses ChordaAedificator. Nothing new needs writing.

NOT part of the tree work - noted here because it was found, and the 'correct by luck' class is the one that breaks silently. Link to 01M0EDQ735BV only by origin of discovery (the pretty-printer fix does NOT touch this file: the collector does not use the writer, so its bytes remain unchanged).

## Notes

(none)

## Original (Latin)

### titulus

librarium_collector STML manu concatenat - entia non effugiuntur (recte per fortunam)

### corpus

INVENTUM dum radius explosionis sanationis stml (01M0EDQ735BV) clauderetur, 2026-08-19.

tools/librarium_collector.c STML suum manu aedificat: _generare_stml (linea 168) chordas in ChordaAedificator concatenat ("  <liber numerus=\"" ... liber->titulus ... "</titulus>\n"), scriptorem stml_scribere NUMQUAM vocat (quamquam stml.h includit - pro lectione). Ergo NULLUM effugium entium fit: titulus quilibet verbatim in contentum textus ponitur.

MENSURATUM in book_assets/librarium.stml (artificium COMMISSUM):
- CLXXV ampersandae crudae in plagula (e.g. 'Fleur & Blanchefleur', 'Comedies, Histories, & Tragedies', "Rich'd Hooker, George Herbert, &c")
- ZERO earum nomen entis noti sequitur (&lt; &gt; &amp; &quot; &apos;)
- ZERO '<' nudae in contento textus

ERGO: plagula hodie RECTE legitur - sed PER FORTUNAM, non per constructionem. Lector stml consulto lenis est (ens ignotum ut textus litteralis transit, include/stml.h mensuratum 2026-08-06), ergo '& Blanchefleur' circuitum incolumis facit.

MODUS DEFECTIONIS: dies quo titulus Gutenbergensis '&amp;' aut '&lt;' litteraliter continet (libri de markup exsistunt) - lector id in '&' aut '<' solvet et titulus corrumpetur silenter. Titulus cum '<' nudo plagulam omnino frangeret. Neutrum hodie accidit; utrumque casus est, non custodia.

SANATIO OBVIA: scriptore vero uti (stml_elementum_creare + stml_textum_creare + stml_scribere) qui effugium symmetricum iam facit - eodem loco ubi collector iam ChordaAedificator adhibet. Nihil novum scribendum.

NON pars operis arboris - hic notatum quia inventum est et classis 'rectum per fortunam' est ea quae tacite frangit. Nexus ad 01M0EDQ735BV solum per originem inventionis (sanatio pulchri hanc plagulam NON tangit: collector scriptorem non adhibet, ergo octeti eius immoti manent).

## Audit (2026-12-15)

verdict: still valid
evidence: tools/librarium_collector.c:177 _generare_stml still builds
  the file by concatenation, e.g. lines 209-211
  `chorda_aedificator_appendere_literis(aed, "    <titulus>");`
  `chorda_aedificator_appendere_chorda(aed, liber->titulus);` with no
  escaping and no stml_scribere call (grep finds none in the file).
  book_assets/librarium.stml now has 166 '&' characters and no
  entity of the form '&name;' (grep -o '&[a-z]*;' empty), so it is
  still correct by luck. Not run.
suggest: keep (it is a real latent defect; could be filed as an
  issue rather than a question)
