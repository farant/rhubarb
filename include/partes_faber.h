/* partes_faber.h - instrumenta communia quibus themata partium
 * struuntur: torni, plani asperi, colores variati
 *
 * Structor (statua_structor.h) cum sorte et materiis. Omnia facierum
 * planarum sunt.
 */
#ifndef PARTES_FABER_H
#define PARTES_FABER_H

/* <aedilis corpus="lib/partes_faber.c"/> */

#include "latina.h"
#include "piscina.h"
#include "sors.h"
#include "statua_structor.h"

#define PARTES_COLORES          IV      /* variationes coloris unius */
#define PARTES_LUCENTES_MAXIMAE VI
#define PARTES_LATERA_MAXIMA    XVI

/* color cum variationibus: materiae PARTES_COLORES continuae */
nomen structura {
    s32 prima;
} PartesColor;

nomen structura {
    StatuaStructor* s;
              Sors  sors;
               s32  lucentes[PARTES_LUCENTES_MAXIMAE];
               i32  lucentium;
} PartesFaber;

nomen structura {
    f32 y;
    f32 radius;
} PartesAnulus;

b32
partes_fabrum_parare (
    PartesFaber* f,
        Piscina* piscina,
            i32  semen);

/* sRGB 0 .. 255; @variatio: pars qua claritas variatur */
PartesColor
partes_color (
    PartesFaber* f,
            f32  r,
            f32  g,
            f32  b,
            f32  variatio);

/* materia quae ipsa lucet */
s32
partes_lucem (
    PartesFaber* f,
            f32  r,
            f32  g,
            f32  b);

/* variatio fortuita */
s32
partes_materia (
    PartesFaber* f,
    PartesColor  color);

/* fortuitum inter -@a et @a */
f32
partes_tremor (
    PartesFaber* f,
            f32  a);

/* corpus rotundum asperum circa (x, z): anuli ab imo, summum
 * clauditur. @summus: color facierum sursum spectantium.
 * @asperitas: 0 .. 1, pars radii qua vertices tremunt */
vacuum
partes_tornus (
              PartesFaber* f,
              PartesColor  color,
              PartesColor  summus,
                      f32  x,
                      f32  z,
    constans PartesAnulus* anuli,
                      i32  anulorum,
                      i32  latera,
                      f32  asperitas);

/* triangulum cuius color ex inclinatione legitur */
vacuum
partes_triangulum (
           PartesFaber* f,
           PartesColor  color,
           PartesColor  summus,
    StereometriaVector  a,
    StereometriaVector  b,
    StereometriaVector  c,
    StereometriaVector  intus);

/* planum asperum @longitudo x @latitudo, medio in origine, margine
 * recto in @y stante; intus infra @y ad @cavum usque descendit,
 * numquam supra */
vacuum
partes_planum (
           PartesFaber* f,
           PartesColor  color,
           PartesColor  alter,
                   f32  longitudo,
                   f32  latitudo,
                   f32  y,
                   f32  cavum);

/* capsa cum tremore levi mensurarum */
vacuum
partes_lapis (
    PartesFaber* f,
    PartesColor  color,
            f32  x,
            f32  y,
            f32  z,
            f32  lata,
            f32  alta,
            f32  longa);

/* saxum fortuitum in solo */
vacuum
partes_saxum (
    PartesFaber* f,
    PartesColor  color,
            f32  x,
            f32  y,
            f32  z,
            f32  radius);

/* candela cum flamma */
vacuum
partes_candela (
    PartesFaber* f,
    PartesColor  cera,
            s32  flamma,
            f32  x,
            f32  y,
            f32  z,
            f32  altitudo);

/* dolium ligneum, idem in omni themate */
vacuum
partes_dolium (
    PartesFaber* f);

/* arca lignea clausa, frons +z, eadem in omni themate */
vacuum
partes_arca (
    PartesFaber* f);

/* statua finita, materiis lucentibus accensis */
Statua*
partes_finire (
    PartesFaber* f);

#endif /* PARTES_FABER_H */
