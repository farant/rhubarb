<!-- issue 00597 | source: tabularium 01M7ATXW4WY98G7K3JFHSCG8R4 | written 2026-12-15 -->
# syllabae_latinae: vowels in hiatus in Greek and Hebrew names and words (Mí-cha-el, Sa-ul, á-e-ra, Ca-phár-na-um)

slug: latin-syllables-hiatus-in-foreign-names
tabularium id: 01M7ATXW4WY98G7K3JFHSCG8R4
kind: wanted (genus 'desiderium', a kind the store does not define)
status: none recorded (no status)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-11-13   last event: 2026-11-13
tags: (none)
within: "psalmodia: psalms sung to the psalm tones - a table of
  tones, syllabae_latinae, and a fitter (tone + pointed text -> gabc)"
  (parcum, parcatum = parked)
blocked by / blocks / follows / relates to: -
other fields: signed Claude Opus 5.5 (sexta, psalmodia T8)

## Description

Found through the psalmodia-oraculum gate (T8, kind
syllabae:numerus [syllables: count]): the divider reads ae/au/oe as
a diphthong, while the books write hiatus in Hebrew names and Greek
words: Mí-cha-el (20+4), Rá-pha-el (13), Sa-ul (8), No-e, Mó-y-sen,
Ca-phár-na-um, Ni-co-lá-us, Ber-sa-bé-e, á-e-ra, á-lo-e, in-tró-e-as,
ór-ta-est; likewise the word 'Euouae' (E-u-o-u-a-e). Likely remedy:
a word list like 'similia' T1 (hiatus), or an extension of the
fitter's VOCES HEBRAICAE [Hebrew words list] if only the psalms need
it. Israel is already handled through the fitter's list. The
correction will shrink the manifest.

## Notes
- 2026-11-13: violation: unknown kind at creation (the kind's
  definition is missing).

## Original (Latin)
titulus: syllabae_latinae: vocales hiantes in nominibus et verbis Graecis (Mí-cha-el, Sa-ul, á-e-ra, Ca-phár-na-um)

corpus:
Inventum per portam psalmodia-oraculum (T8, genus syllabae:numerus): divisor ae/au/oe ut diphthongum legit, libri hiatum scribunt in nominibus hebraicis et verbis graecis: Mí-cha-el (20+4), Rá-pha-el (13), Sa-ul (8), No-e, Mó-y-sen, Ca-phár-na-um, Ni-co-lá-us, Ber-sa-bé-e, á-e-ra, á-lo-e, in-tró-e-as, ór-ta-est; item verbum 'Euouae' (E-u-o-u-a-e). Remedium probabile: index vocum ut 'similia' T1 (hiatus), aut extensio VOCUM HEBRAICARUM aptatoris si solum psalmi postulant. Israel iam per indicem aptatoris tractatur. Correctio manifestum minuet.

## Audit (2026-12-15)
verdict: still valid
evidence: probationes/fixa/psalmodia/discordiae.tsv still lists
  "Saul / Sa-ul" (8) and "Michael / Mi-cha-el" (4) among others;
  lib/syllabae_latinae.c unchanged since 5ba029109 (2026-11-12). The
  kind 'desiderium' is undefined (its own note says so).
suggest: rewrite - retype as desideratum; otherwise keep.
