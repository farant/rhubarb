# harena_reditus

## 2026-12-31

iOS may end an app at any time, so the run is written when a floor starts
(`-pergere`, file `build/harena/cursus.txt`). Resuming replays the floor from
its start: same seed, same kind, same hearts. The test compares
`pugna_signatura` after 60 steps and it is bit-identical.

Trap: starting a floor gives one heart back (HARENA_HYPOGEUM_REFECTIO), so
the saved hearts are BEFORE that, otherwise every restart would heal.

The phone build also passes `-mensura`: every 20 s one line of frame times goes
to `build/harena/mensura.txt`, because nobody sees a terminal there.
