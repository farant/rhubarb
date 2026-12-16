<!-- issue 00556 | source: tabularium 01M62BR70ZS0ZZT6TD9HPQGTNN | written 2026-12-15 -->
# Sound: lyrics with accents (á é í ó ú ǽ ë in UTF-8): find the vowel and the word accent from the printed text

slug: accented-utf8-vowels-in-lyrics
tabularium id: 01M62BR70ZS0ZZT6TD9HPQGTNN
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-28   last event: 2026-10-28
tags: ["sonus", "carmen", "verba", "cantus"]  (stored as four
  malformed tag strings: '["sonus"', '"carmen"', '"verba"',
  '"cantus"]')

## Description
Chant texts are printed with word accents (Regína, misericórdiae,
clamámus). carmen's _vocalis_syllabae (the function that finds a
syllable's vowel) is ASCII-only: an accented vowel's UTF-8 bytes read
as consonants, so "cór" would keep the previous vowel. salve.py strips
accents for now (10-28). Wish: accept UTF-8 accented vowels (á é í ó
ú, ǽ -> e, ë diaeresis = a vowel on its own) in <verba!> (the lyrics
element), and keep the accent as data on the note (CarmenNota:
syllaba accentuata, an accented-syllable field). Later the cantor (the
singing voice) could use it: a slight lift/length on accented
syllables, the Solesmes "arsis" of the word. It needs a header change
in carmen.h VERBA, which needs Fran's OK.

## Notes
(none)

## Original (Latin)
titulus: sonus: verba cum accentibus (á é í ó ú ǽ ë UTF-8) - vocalis et accentus verbi ex textu impresso

corpus: Chant texts are printed with word accents (Regína, misericórdiae, clamámus). carmen's _vocalis_syllabae is ASCII-only: an accented vowel's UTF-8 bytes read as consonants, so "cór" would keep the previous vowel. salve.py strips accents for now (10-28). Wish: accept UTF-8 accented vowels (á é í ó ú, ǽ -> e, ë diaeresis = vowel on its own) in <verba!>, and keep the accent as data on the note (CarmenNota: syllaba accentuata). Later the cantor could use it: slight lift/length on accented syllables, the Solesmes "arsis" of the word. Header change in carmen.h VERBA - needs Fran's OK.

## Audit (2026-12-15)
verdict: still valid
evidence: lib/carmen.c:506-533, _vocalis_syllabae, still tests bytes
  against "aeiou" (ASCII only); include/carmen.h has no accent field on
  CarmenNota.
suggest: keep (header change still needs Fran's OK); also fix the
  malformed tags
