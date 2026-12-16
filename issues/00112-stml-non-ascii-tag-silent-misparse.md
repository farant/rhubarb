<!-- issue 00112 | source: tabularium 01KZVA5ZHXF4WVX1BCAGF3WT5A | written 2026-12-15 -->
# stml: a non-ASCII tag name is SILENTLY misparsed (success=1, wrong tree), a REFUSAL-LOUD defect

slug: stml-non-ascii-tag-silent-misparse
tabularium id: 01KZVA5ZHXF4WVX1BCAGF3WT5A
kind: question
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-08-12   last event: 2026-08-12
tags: stml, unicode, parsatio, refusal-loud, census, latina
within: none
blocked by / blocks / follows / relates to: none
anchored to: lib/stml.c, include/stml.h
signature: Opus 5

## Description
MEASURED 2026-08-12 (an exploration of non-ASCII code).

DEFECT: an element tag name that BEGINS with ASCII and continues with
non-ASCII is parsed WITHOUT error into a WRONG tree.

Reproduction:

    source : <cēnsūs magnitūdō="3">domūs</cēnsūs>
    success: 1                          <-- NO error
    output : <c>ēnsūs magnitūdō=&quot;3&quot;&gt;domūs</c>ēnsūs&gt;

The tag name was read as 'c' only; the rest was turned into TEXT. A
different document altogether, with no warning. Worse: that output
round-trips STABLY, so it looks healthy.

BY CONTRAST: a tag that BEGINS with non-ASCII (<弦>, <قلب>, <λόγος>,
<ספר>) correctly reports a BROKEN PARSE with line/column. So the error
path exists, but the tag-name scanner stops silently where it meets a
non-name byte, and the parser falls back into text.

DANGER ZONE = exactly LATIN WITH MACRONS: cēnsūs, magnitūdō, domūs,
latīna. Which is the vocabulary the house TENDS to write in.

SAFE (tested, round trip BYTE-IDENTICAL):

    <nota lingua="latīna" auctor="Fran">cēnsūs domūs 漢字</nota>

Attribute values and inner text carry full UTF-8, faithfully. Only
NAMES (of elements, of attributes) are affected. So today's census is
safe: macrons only in notes, not in tag names.

PROPOSED FIX (REFUSAL-LOUD doctrine): when the name scanner finds a
byte >= 0x80 after a valid name, it should return an ERROR with a
position, not fall back into text. Whether Unicode tag names should be
ADMITTED (XML 1.0 5th ed. admits them) is a SEPARATE design question;
the defect stands whatever the answer.

Test: scratchpad probatio_unicode_stml.c + probatio_macron.c (compiled
with lib/stml.c lib/chorda.c lib/piscina.c lib/internamentum.c
lib/tabula_dispersa.c lib/friatio.c lib/chorda_aedificator.c
lib/selectio.c lib/xar.c).

ADDED NOTE: stml.h:8 includes xar.h, so the stml library in the census
LACKS the arc 'dependet-ex ad=&xar;' [depends on xar] (it now names
only piscina and chorda).

## Notes
(none)

## Original (Latin)
titulus:

    stml: titulus non-ASCII SILENTER male parsatur (successus=1, arbor falsa) - defectus REFUSAL-LOUD

corpus (exactly as stored):

MENSURATUM 2026-08-12 (exploratio de codice non-ASCII).

DEFECTUS: titulus elementi qui ASCII INCIPIT et non-ASCII continuat parsatur SINE errore in arborem FALSAM.

Reproductio:
  fons     : &lt;cēnsūs magnitūdō="3"&gt;domūs&lt;/cēnsūs&gt;
  successus: 1                          &lt;-- NULLUS error
  emissum  : &lt;c&gt;ēnsūs magnitūdō=&amp;quot;3&amp;quot;&amp;gt;domūs&lt;/c&gt;ēnsūs&amp;gt;

Titulus lectus est 'c' solum; reliqua in TEXTUM versa. Documentum aliud omnino, sine ullo monito. Peius: emissum illud STABILITER circumit, ergo sanum videtur.

CONTRA: titulus qui non-ASCII INCIPIT (&lt;弦&gt;, &lt;قلب&gt;, &lt;λόγος&gt;, &lt;ספר&gt;) recte PARSATIONEM FRACTAM nuntiat cum linea/columna. Ergo semita erroris adest - sed scanner tituli desinit tacite ubi octetum non-nominis occurrit, et parser in textum relabitur.

ZONA PERICULI = exacte forma LATINA CUM MACRONIBUS: cēnsūs, magnitūdō, domūs, latīna. Quod est vocabularium quo domus scribere TENDIT.

TUTUM (probatum, circuitus BYTE-IDEM):
  &lt;nota lingua="latīna" auctor="Fran"&gt;cēnsūs domūs 漢字&lt;/nota&gt;
Valores attributorum et textus internus UTF-8 plenum ferunt, fideliter. Solum NOMINA (elementorum, attributorum) laborant. Census hodiernus ergo tutus est - macrones in notis solum, non in titulis.

SANATIO PROPOSITA (doctrina REFUSAL-LOUD): scanner nominis, cum octetum >= 0x80 post nomen validum inveniat, ERRORE positum reddat, non in textum relabatur. Utrum tituli Unicode ADMITTENDI sint (XML 1.0 ed. V eos admittit) quaestio consilii SEPARATA est - defectus manet utcumque respondetur.

Probatio: scratchpad probatio_unicode_stml.c + probatio_macron.c (compilata cum lib/stml.c lib/chorda.c lib/piscina.c lib/internamentum.c lib/tabula_dispersa.c lib/friatio.c lib/chorda_aedificator.c lib/selectio.c lib/xar.c).

NOTA ADIUNCTA: stml.h:8 includit xar.h - ergo bibliotheca stml in censu arcum 'dependet-ex ad=&amp;xar;' DESIDERAT (nunc piscina et chorda solas nominat).

## Audit (2026-12-15)
verdict: still valid (by reading; not run)
evidence: lib/stml.c:19-35: _est_nomen_initium and _est_nomen_character
  still accept only ASCII letters, digits and _ - : . ; the name scan
  at lib/stml.c:497-507 still stops silently at the first other byte,
  with no check for a byte >= 0x80 after a valid name start. No
  0x80 test appears anywhere in lib/stml.c. The added note is done:
  rhubarb.census:183, inside the stml library entry (175-200), now
  has dependet-ex ad="&xar;".
suggest: keep, and drop the census note as done; better filed as a
  defect (vitium) than a question
