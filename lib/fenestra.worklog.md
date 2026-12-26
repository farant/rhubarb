
## 2026-09-04 — Eventus.tempus (ludus T1)

Added `s64 tempus` (milliseconds) to Eventus and `fenestra_tempus_ms()`
(pulsus * 1000 / frequentia, f64 math — frequentiam returns f64).
Stamped ONCE, in `impellere_eventum`: it is the single enqueue path for
the NSEvent construction sites and both immittere functions alike, and
it stamps only when the caller left tempus at ZEPHYRUM, so an injected
or replayed event keeps its own time. Reason: ludus dispatch must be
replayable — time is data in the event, never a clock call below
fenestra (project-specs/ludus-brainstorm.md §XIV). The old widget
manager's tempus_nunc() in dispatch is what this retires (T4 derivare).
Probatio: probatio_fenestra_tempus (window-free; the enqueue stamp is
exercised by T12's live run). Refinement parked: the :484 site could
carry NSEvent.timestamp for sub-ms fidelity — same clock family.

## 2026-12-26 - FENESTRA_OCCULTA

New creation flag `FENESTRA_OCCULTA = I << VII`: the window is created
but not shown and takes no focus (Windows: `fenestra_creare` skips
`fenestra_monstrare`; macOS: skips `makeKeyAndOrderFront` and the app
activation). `fenestra_monstrare` shows it later if wanted. Made for
picture runs through the GPU renderer with a fixed-size target (see
lib/pictrix.worklog.md, same date). `fenestra_est_visibilis` is FALSUM
for such a window on both systems (asserted in probatio_pictrix,
section meta_fixa). Linux window library not touched (no GPU renderer
there).
