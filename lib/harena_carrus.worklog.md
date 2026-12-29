# harena_carrus worklog

## 2026-12-28

- The cart only knows one input, so the proof is a search over "jump now or
  not, hold how long". It is stricter than the game: rails end 0.5 earlier,
  obstacles are larger, and each jump must work for at least 8 steps in a
  row. It runs from the start and from every lantern, for both cart
  positions. Then the found jumps are replayed with the real rules.
- 1200 tracks (depth 1 to 20, 60 seeds each) could all be finished. The
  tightest jump window was 12 steps (0.2 s). About 31 ms per track.
- Game and proof move the cart with the same function
  (`harena_carrus_corpus_gradi`). Do not add a rule to only one of them.
- Two carts roll 2.5 units apart on one track. They cannot separate, so
  there is no shared zoom and no leash as on the platforming floors.
- The acorns lie on the arcs of proven jumps, so all can be collected.
- `pugna_gradi` never runs here either: the athletes are written from
  outside, as in `harena_saltus`.
