/* fauces_pictura.h - PUTEUS FAUCIUM: quod in foramine videtur
 *
 * Sectio soli pictricis est (StatuaPictrixLux.puteus): materiae
 * perforabiles intra circulum non pinguntur, etiam in umbris. Solum
 * quodlibet (pratum, pavimentum cryptae) sic aperitur. Puteus ipse
 * statua ordinaria est, radii I, cum foramine aucta.
 *
 * Circulus per omnes altitudines secat: tabulatum aliud supra aut infra
 * eodem loco perforabile ne sit, dum fauces patent.
 */

#ifndef FAUCES_PICTURA_H
#define FAUCES_PICTURA_H

/* <aedilis corpus="lib/fauces_pictura.c"/> */

#include "latina.h"
#include "fauces.h"
#include "piscina.h"
#include "statua.h"
#include "statua_pictrix.h"
#include "stereometria.h"

/* paries inde a @profunditas (radii: I) usque ad stratum proximum;
 * colores 0 .. 255 */
nomen structura {
    f32 profunditas;
    f32 rubrum;
    f32 viride;
    f32 caeruleum;
} FaucesStratum;

/* @strata: NIHIL = terra herbosa. Ultimum fundus est, cuius
 * profunditas finem dat. NIHIL si memoria deficit */
Statua*
fauces_puteum_struere (
                   Piscina* piscina,
    constans FaucesStratum* strata,
                       i32  numerus);

/* ubi puteus nunc sit */
StereometriaMatrix
fauces_putei_situs (
    f32 x,
    f32 altitudo,
    f32 z,
    f32 radius);

/* materias omnes statuae foramini aperire; ante primam picturam */
vacuum
fauces_solum_aperire (
    Statua* statua);

/* radius ZEPHYRUM: nihil secatur */
vacuum
fauces_lucem_ponere (
    StatuaPictrixLux* lux,
                 f32  x,
                 f32  z,
                 f32  radius);

#endif /* FAUCES_PICTURA_H */
