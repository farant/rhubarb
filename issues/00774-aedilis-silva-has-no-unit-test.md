<!-- issue 00774 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# aedilis_silva, the real include extractor behind the build, has no test of its own

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: lib/aedilis_silva.c (silva/clang extractor and cache for aedilis)
platforms: all
found by: inventory/out/L01.md, aedilis_silva, state and Missing (core)

## What is wrong

aedilis_silva is the extractor that bin/aedilis and bin/fabrica use to
read includes and `<aedilis .../>` annotations from every source file
(through silva, the house C parser), to run clang -MM for .m files,
and to cache results within and across runs. There is no
probationes/probatio_aedilis_silva.c, and no file under probationes/
includes it. The pure engine (aedilis) is well tested through an
injected fake extractor, which by design never exercises this code.

Its only checks are indirect: tools/aedilis_porta.sh compares closures
against clang -MM (`--differentia`), and the build gates use it.

## Where

- `lib/aedilis_silva.c` (1019 lines), `include/aedilis_silva.h`
- `grep -l aedilis_silva probationes/*.c` finds nothing
- `tools/aedilis_porta.sh:83` `./bin/aedilis "$f" --differentia ...`
  (the indirect gate)

## Why it matters

Cache keying (prefix plus file bytes), the per-run memo, the angle vs
quote distinction and annotation reading decide what every build
rebuilds. A fault in the cache (a stale hit after a header changes)
would not show in the comparison gate if the gate runs on a cold
cache, and would show in builds only as a missed rebuild.

## Suggested fix

Add probationes/probatio_aedilis_silva.c covering: extraction of
includes and annotations from small fixture files; a second extraction
in the same run hitting the memo; a cross-run cache hit and, after
changing one byte of the file, a miss; and the oracle path skipped
when clang is absent (named as not run).

## How to verify

The new test fails if the cache key omits the file's bytes (try it by
editing the key computation).
