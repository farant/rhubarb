<!-- issue 00555 | source: tabularium 01M6066Q62TYPBC3FWMKFD8M7Q | written 2026-12-15 -->
# auditio: play the book's songs as a playlist (all in order, shuffled, filtered by style; Ctrl-C for next)

slug: auditio-song-book-playlist
tabularium id: 01M6066Q62TYPBC3FWMKFD8M7Q
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-28   last event: 2026-10-28
tags: auditio, instrumenta
within: sonus: the sound system (synthesis, mixing, output), spec written in the sexta worktree, PROPOSED (tractum, being worked)

## Description
Fran, 2026-10-27: listen to the house songs as a 'playlist'. Today
there is only a shell loop over auditio -carmina. Wanted: auditio
-carmina -sonare [-fortuito] [-stylus choralis] (play, optionally
shuffled, optionally filtered by style) - each song once, title and
key shown, Ctrl-C to go to the next, twice to stop.

## Notes
(none)

## Original (Latin)
titulus: auditio: carmina libri ut index ludendi (omnia ordine, fortuito, filtrum styli; Ctrl-C proximum)

corpus: Franus 2026-10-27: carmina domus ut 'playlist' audire. Hodie solum laqueus crustae super auditio -carmina. Desideratur: auditio -carmina -sonare [-fortuito] [-stylus choralis] - carmen quodque semel, titulus et clavis monstrantur, Ctrl-C ad proximum, bis ad finem.

## Audit (2026-12-15)
verdict: still valid
evidence: tools/auditio.c has no -fortuito or -stylus flag (grep), and
  its usage header lists no playlist mode for -carmina -sonare.
suggest: keep
