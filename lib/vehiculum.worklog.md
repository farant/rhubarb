# vehiculum.c worklog

## 2026-12-29 first version

- The kart is not a rigid body. Speed along the road, grip and drift are set
  directly; only height, pitch and roll come from four springs. A full rigid
  body with tyres needs a lot of tuning before it is fun and it reacts to
  every seam in the road. This is the usual choice for arcade karts.
- Ground and walls are two callbacks (`VehiculiCampus`), so the module can
  drive on a `curriculum`, on terrain, or on anything else later.
- Strict floats only: `+ - * /`, `sqrt`, and the `mathematica_*` functions.
  The test prints a digest; it must be the same on every system.
- Drift: hop, hold the stick, and the boost level rises with time (0.8, 1.8
  and 3 seconds), faster when steering into the turn.
