<!-- issue 00769 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# sententia_fissio treats may, no, am, ad, every single letter and more as abbreviations, also before ? and !

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: medium
confidence: likely
area: lib/sententia_fissio.c (English sentence splitter)
platforms: all
found by: inventory/out/L18.md, sententia_fissio Notes

## What is wrong
The splitter will not end a sentence after any word in its
`ABBREVIATIONES` list. The list holds ordinary English words and
every single letter: "may", "no", "am", "ad", "ex", "co", "ma", "ba",
"bs", "pp", "ed", "un", "al", "st", "pl", "a" to "z", and others.
Only "etc" and "al" have the rescue rule (split if a capital follows).
So "It was in May. Then..." , "She said no. Then...", "I am. You..."
and "...was a. The..." stay one sentence. The check runs for every
terminal mark, `.`, `!` and `?` alike, so "Am I? Yes." and "No!
Never." are also not split, although no abbreviation ends in `?` or
`!`.

## Where
- `lib/sententia_fissio.c:22` `interior constans character* ABBREVIATIONES[] = {`
- `lib/sententia_fissio.c:37` `    "a", "b", "c", "d", "e", "f", "g", "h", "i", "j", "k", "l", "m",`
- `lib/sententia_fissio.c:47` `    "jan", "feb", "mar", "apr", "may", "jun", "jul",`
- `lib/sententia_fissio.c:51` `    "no", "vol", "pp", "ed", "misc",`
- `lib/sententia_fissio.c:60` `    "a.m", "am", "p.m", "pm", "b.c", "bc", "a.d", "ad",`
- `lib/sententia_fissio.c:99` `    redde c == '.' || c == '!' || c == '?';` (all three marks go through the abbreviation test)
- `lib/sententia_fissio.c:442` `    si (strcmp(verbum_lower, "etc") != ZEPHYRUM && strcmp(verbum_lower, "al") != ZEPHYRUM)` (the capital-follows rescue is limited to two words)
- `lib/sententia_fissio.c:748` `            si ((est_abbrev && !est_specialis) || est_decimal)`

## Why it matters
Users are codex and sententia_paginarium (the reader's paging):
merged sentences give wrong paging on ordinary prose. oratio's gate
probatio_oratio_fissio measures oratio's sentences against this
splitter (92.3% / 97.7% agreement, oratio/CLAUDE.md:52-57); replacing
sententia_fissio behind its API is recorded there as Fran's call, so
this issue may be closed by that replacement instead.

## Suggested fix
Apply the abbreviation test only before `.`. Split the list into
words that are always abbreviations (mr, dr, etc, e.g.) and words that
are abbreviations only when followed by a lower-case word or a digit
(may, no, am, ad, single letters, months, ed, co); for the second
group, split when the next word starts with a capital, as is done now
for etc and al. Initials followed by a capitalised surname ("J. Smith")
need the existing single-letter rule kept for one-letter words in
title case only.

## How to verify
Add cases to probationes/probatio_sententia_fissio.c: "She said no.
Then she left." -> 2; "It was in May. Then..." -> 2; "Am I? Yes." ->
2; "No! Never." -> 2; and keep "J. R. R. Tolkien wrote." -> 1 and
"Mr. Smith came." -> 1. Run oratio's probatio_oratio_fissio too.
