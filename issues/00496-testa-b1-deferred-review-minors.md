<!-- issue 00496 | source: tabularium 01M5N7PFP3WBJHVHJVNS9Q91PS | written 2026-12-15 -->
# testa B1: deferred minor review findings (M1-M12), and I2 still to be tested on a tablet

slug: testa-b1-deferred-review-minors
tabularium id: 01M5N7PFP3WBJHVHJVNS9Q91PS
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-23   last event: 2026-10-23
tags: testa, android, recensio, minora
within: Mobile apps: the house's own iOS + Android platform layer
  (house UI), headless store pipelines (wanted, open)
blocked by / blocks / follows / relates to: none

## Description
Final review of testa B1 [testa = the house application shell /
contract] (opus, 2026-10-23; quarta 1eefd547..0a700f9d; fixes
3d3795d9). Deferred minors:

- M1 no MUS_LIBERATUS [mouse released] fallback if Android never sends
  CANCEL on pause/input-queue destroy;
- M2 lib/testa.c skips finis [teardown] when window/tabula fails after
  initium [start] (Android calls it);
- M3 the `_testa_viva` guard is fooled by a same-address instant
  recreate;
- M4 debug.rhubarb.scala is re-read on every content-rect change while
  the tabula scale stays fixed;
- M5 a failed reset of debug.rhubarb.fumus is silent (next launch =
  blank doc + quit after ~10 s);
- M6 a partial last log line is lost at drain;
- M7 an ANativeWindow_lock failure leaves a stale screen until the
  next input;
- M8 the contract suite lacks III.2 rows (SUSPENSIO/RESUMPTIO
  [suspend/resume] order, MUTARE_MAGNITUDINEM [resize] before the
  first frame) and the deferred-initium rule has no host test;
- M9 pictor opens its volumen cwd-relative, not `a->sedes_datorum`
  [the data directory] (against its own authoring rule);
- M10 piscina [arena] leak when onCreate fails;
- M11 auspex_android certifies shapes/values only, not prototypes or
  libc constants, and 64-bit tables only;
- M12 two runs can both take over a stale lock in communia.sh;
- diagnostica warnings (the effects table lacks zip/keytool/du;
  apparatus is defined by communia.sh's callers).

OPEN CHECK: I2 (stdout pipe write end O_NONBLOCK) not yet exercised
on a device - print > 64 KiB in one callback on a tablet and confirm
there is no ANR.

## Notes
(none)

## Original (Latin)
titulus: testa B1: minora recensionis dilata (M1-M12) + I2 in tabula probandum

corpus: Final review of testa B1 (opus, 2026-10-23; quarta 1eefd547..0a700f9d; fixes 3d3795d9). Deferred minors: M1 no MUS_LIBERATUS fallback if Android never sends CANCEL on pause/input-queue destroy; M2 lib/testa.c skips finis when window/tabula fails after initium (Android calls it); M3 _testa_viva guard fooled by same-address instant recreate; M4 debug.rhubarb.scala re-read on every content-rect change while tabula scale stays fixed; M5 failed reset of debug.rhubarb.fumus is silent (next launch = blank doc + quit after ~10 s); M6 partial last log line lost at drain; M7 ANativeWindow_lock failure leaves a stale screen until next input; M8 contract suite lacks III.2 rows (SUSPENSIO/RESUMPTIO order, MUTARE_MAGNITUDINEM before first frame) and the deferred-initium rule has no host test; M9 pictor opens its volumen cwd-relative, not a->sedes_datorum (against its own authoring rule); M10 piscina leak when onCreate fails; M11 auspex_android certifies shapes/values only, not prototypes or libc constants, 64-bit tables only; M12 two runs can both take over a stale lock in communia.sh; diagnostica warnings (effects table lacks zip/keytool/du; apparatus defined by communia.sh callers). OPEN CHECK: I2 (stdout pipe write end O_NONBLOCK) not yet exercised on a device - print >64 KiB in one callback on a tablet and confirm no ANR.

## Audit (2026-12-15)
verdict: still valid (sampled)
evidence: M9 stands: lib/pictor_applicatio.c (pictor_volumen_aperire,
  ~line 83) still opens `"pictor.volumen"` relative to the working
  directory and never reads sedes_datorum (set in lib/testa.c:69 to
  "." and in lib/testa_android.c:690 to internalDataPath). I2's
  O_NONBLOCK is set (lib/testa_android.c:146, 152); whether it was
  exercised on a device was not found. Other M items not checked.
suggest: keep
