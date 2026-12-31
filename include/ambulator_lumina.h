/* ambulator_lumina.h - LUCERNAE VICI ET FOCULUS in ludo ambulatoris
 * (-lumina-foris): res quae videntur, et fontes quos lumen_campi.h
 * accendit
 *
 * EXPERIMENTUM: nisi iussum est nihil creatur. Vicus unus lucernas
 * habet - is ubi plurimae ianuae domuum prope sunt; foculus unus in
 * solo aperto ardet.
 *
 * USUS:
 *   ambulator_lumina_parare(&a, piscina, pictrix, opifices, gradus);
 *   ambulator_lumina_vicum_ponere(&a, &locus, ianuae, numerus);
 *   ambulator_lumina_foculum_ponere(&a, x, y, z);
 *   quoque quadro:
 *     ambulator_lumina_locare(&a, elevatio, tempus, index);
 *     ambulator_lumina_accendere(&a, series, serierum, caput, &lux);
 */
#ifndef AMBULATOR_LUMINA_H
#define AMBULATOR_LUMINA_H

/* <aedilis corpus="lib/ambulator_lumina.c"/> */

#include "latina.h"
#include "forma_locanda.h"
#include "lumen_campi.h"
#include "oppidum_conclave.h"
#include "oppidum_locus.h"
#include "piscina.h"
#include "statua_locatae.h"
#include "statua_pictrix.h"

#define AMBULATOR_LUCERNAE_MAXIMAE  VIII
#define AMBULATOR_FLAMMAE           IV

/* -lumina-foris */
enumeratio {
    AMBULATOR_LUMINA_NULLA = 0,   /* res quoque absunt */
    AMBULATOR_LUMINA_RES,         /* res fulgent, nihil illuminant */
    AMBULATOR_LUMINA_DIRECTA,
    AMBULATOR_LUMINA_RESULTANTIA
};

nomen structura {
    f32 locus[III];      /* flamma */
    f32 angulus;         /* a pariete foras */
} AmbulatorLucerna;

nomen structura {
             i32  gradus;
      LumenCampi* campi;
    FormaLocanda  lucerna[II];       /* exstincta, accensa */
    FormaLocanda  focus;             /* lapides et ligna */
    FormaLocanda  flammae[AMBULATOR_FLAMMAE];
AmbulatorLucerna  lucernae[AMBULATOR_LUCERNAE_MAXIMAE];
             i32  lucernarum;
             f32  foculus[III];
             b32  foculus_adest;
             f32  nox;               /* quadri praesentis */
             f64  tempus;
} AmbulatorLumina;

/* FALSUM: gradus ZEPHYRUM aut aliquid deest; @a tum tacet */
b32
ambulator_lumina_parare (
    AmbulatorLumina* a,
            Piscina* piscina,
            Pictrix* pictrix,
           Opifices* opifices,
                i32  gradus);

/* ante pictricem et opifices; bis licet */
vacuum
ambulator_lumina_claudere (
    AmbulatorLumina* a);

/* Redde: quot lucernae positae sint */
i32
ambulator_lumina_vicum_ponere (
             AmbulatorLumina* a,
       constans OppidumLocus* locus,
    constans OppidumConclave* ianuae,
                         s32  ianuarum);

vacuum
ambulator_lumina_foculum_ponere (
    AmbulatorLumina* a,
                f32  x,
                f32  y,
                f32  z);

/* @elevatio: sinus altitudinis solis; @tempus: secundae */
vacuum
ambulator_lumina_locare (
    AmbulatorLumina* a,
                f32  elevatio,
                f64  tempus,
      StatuaLocatae* index);

/* post ambulator_lumina_locare eiusdem quadri */
vacuum
ambulator_lumina_accendere (
         AmbulatorLumina* a,
    constans LumenSeries* series,
                     i32  serierum,
            constans f32* caput,
        StatuaPictrixLux* lux);

#endif /* AMBULATOR_LUMINA_H */
