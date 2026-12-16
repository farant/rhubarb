<!-- issue 00012 | source: tabularium 01KXJ2T00W3C6CN2APTAWHHJTW | written 2026-12-15 -->
# A Latin tokenizer for full-text search

slug: latin-full-text-search-tokenizer
tabularium id: 01KXJ2T00W3C6CN2APTAWHHJTW
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-07-15   last event: 2026-07-28
tags: gesta, fts, messis-2026-07
within: none
blocked by / blocks / follows / relates to: none

## Description
The Porter stemmer stems English only; the prefix idiom (parsur*) is
enough for now. A tokenizer for Latin inflections is a named distant
stretch (a finding of phase A).

## Notes
- 2026-07-28: HIT. It bit on 2026-07-28: searching 'intervalla gradus'
  found NOTHING, while 'intervall*' found it. A Latin inflection is
  invisible without the asterisk-prefix form. This was in a live
  session, on a real question (whether the intervals item was in the
  table).

## Original (Latin)
Tokenizator FTS Latinus

Porter Anglicus solum stemmata; idioma praefixorum (parsur*) sufficit.
Tokenizator flexionum Latinarum = tractus distans nominatus (inventum
phase A).

## Audit (2026-12-15)
verdict: still valid (one detail out of date)
evidence: the FTS table is `res_fts USING fts5(... tokenize='unicode61
  remove_diacritics 2')` (gesta/fontes/gesta.c:53-55), the only fts5
  table in gesta; there is no Porter stemmer, as the ticket says,
  and no Latin stemmer either. Latin inflections still need the
  prefix form.
suggest: keep; rewrite "Porter stems English only" as "no stemmer
  (unicode61)"
