# lampyrides worklog

## 2026-12-31 first version

- Nothing is stored per firefly. Place + time give home, phase and flight; only
  a 32 x 32 table of ground cells is kept (16 new cells per frame at most), so
  the first second after a jump fills in gradually.
- Drawing: `StatuaPictrixLux.scintillae`, one additive draw at the end of the
  fog pass. The light on nearby grass is rebuilt from depth in the same shader
  (`scintilla.umbrator`), no lamp is used.
- Falling into step: phases are pulled towards one value per 48 unit patch.
  When ALL of them joined, the meadow was black for 4.5 of every 5.8 seconds
  and looked broken in the film. 15 % now keep their own time.
- Which patch joins when is a pure hash (seed CXXXIX). The first seed had the
  whole start meadow in step during the first 20 seconds of every game.
- Near ones grow through the depth-of-field blur, so body radius and halo are
  smaller than looks right in a still without blur.
- Mini, 1920x1080, about 1000 present and 400 lit at once: 0.034 ms CPU, about
  0.1 ms per frame.
- Making the films: `-capturae` takes 64 frames at most
  (`PASSUS_FIXUS_CAPTURAE_MAXIMAE`); it was raised locally, not committed.
