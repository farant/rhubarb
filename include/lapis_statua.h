/* lapis_statua.h - LAPIS SCRIPTUS IN SCAENA: saxum stans cuius frons
 * faciem scriptam (lapis_facies.h) fert
 *
 * Saxum statua una est; facies ex tegulis LAPIS_TEGULARUM constat,
 * quaeque statua sua cum textura sua (pixela faciei ipsius, non
 * transcripta). Cum tegula repingitur, statua eius sola dimittitur et
 * iterum paratur: quadro uno pauca milia octetorum machina accipit.
 *
 * SPATIUM LAPIDIS: origo in imo medio, facies ad +z spectat. Locatus
 * circa y gyratur ut forma_locanda.h.
 *
 * Nihil de lusore, tempore, sono scit.
 */

#ifndef LAPIS_STATUA_H
#define LAPIS_STATUA_H

/* <aedilis corpus="lib/lapis_statua.c"/> */

#include "latina.h"
#include "forma_locanda.h"
#include "lapis_facies.h"
#include "piscina.h"
#include "statua_locatae.h"
#include "statua_pictrix.h"
#include "statua_pictura.h"
#include "stereometria.h"

#define LAPIS_STATUAE_ALTITUDO   2.14f
#define LAPIS_FACIEI_LATUS       1.24f    /* unitates mundi */
#define LAPIS_FACIEI_Y           1.16f    /* medium faciei */
#define LAPIS_FACIEI_Z           0.232f

nomen structura {
     LapisFacies* facies;
    FormaLocanda  saxum;
    FormaLocanda  tegulae[LAPIS_TEGULARUM];
} LapisStatua;

/* saxum solum, sine facie: lapides multi formas paucas communes
 * habent */
b32
lapis_saxum_struere (
         Piscina* piscina,
             i32  semen,
    FormaLocanda* saxum);

/* facies tota ex imagine UNA (lapis_faciem_minuere): lapis longinquus.
 * Pixela a vocante, per vitam formae maneant */
b32
lapis_faciem_parvam_struere (
           Piscina* piscina,
    constans Imago* imago,
      FormaLocanda* forma);

/* littera lucens super faciem, ex lapis_faciei_signum_lucens: nocte et
 * procul legitur */
b32
lapis_signum_lucens_struere (
           Piscina* piscina,
    constans Imago* imago,
      FormaLocanda* forma);

/* facies iam creata; pixela eius per vitam statuae maneant. FALSUM:
 * memoria deest */
b32
lapis_statuam_creare (
    LapisStatua* l,
        Piscina* piscina,
    LapisFacies* facies,
            i32  semen);

/* Pixela mutata repingere (ad summum @maxima tegulas) et in machinam
 * ferre, ANTE statua_locatae_parare. Redde: quot tegulae */
i32
lapis_statuae_tegulas_ferre (
      LapisStatua* l,
    StatuaPictrix* sp,
              i32  maxima);

vacuum
lapis_statuam_locare (
    constans LapisStatua* l,
           StatuaLocatae* index,
                     f32  x,
                     f32  y,
                     f32  z,
                     f32  angulus);

/* facies sola, sine saxo */
vacuum
lapis_statuae_tegulas_locare (
    constans LapisStatua* l,
           StatuaLocatae* index,
                     f32  x,
                     f32  y,
                     f32  z,
                     f32  angulus);

/* unitates ductus in facie lapidis (in origine, non gyrati) ->
 * mundus. @extra: quantum ante faciem */
StereometriaVector
lapis_statuae_punctum (
    f32 x,
    f32 y,
    f32 extra);

/* Pixelum picturae -> unitates ductus in facie lapidis in origine
 * positi. FALSUM: radius faciem non secat (parallelus aut a tergo) */
b32
lapis_statuae_unitates (
    constans StatuaOculus* oculus,
                      i32  latitudo,
                      i32  altitudo,
                      f32  px,
                      f32  py,
                      f32* x,
                      f32* y);

#endif /* LAPIS_STATUA_H */
