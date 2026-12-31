/* ambulator_lumina.h - OPPIDUM NOCTU ET FOCULUS in ludo ambulatoris
 * (-lumina-foris): res quae videntur, et fontes quos lumen_campi.h
 * accendit
 *
 * Nisi iussum est nihil creatur. Loca lucernarum, ignes officinarum et
 * fenestrae lucentes ex oppidum_lumina.h; foculus unus in solo aperto.
 *
 * USUS:
 *   ambulator_lumina_parare(&a, piscina, pictrix, opifices, gradus);
 *   ambulator_lumina_oppidum_ponere(&a, piscina, &locus, munia);
 *   ambulator_lumina_foculum_ponere(&a, x, y, z);
 *   quoque quadro:
 *     ambulator_lumina_locare(&a, elevatio, minuta, tempus, index);
 *     ambulator_lumina_accendere(&a, series, serierum, caput, &lux);
 *     n = ambulator_lumina_scintillas(&a, caput, scintillae, n, MAX);
 */
#ifndef AMBULATOR_LUMINA_H
#define AMBULATOR_LUMINA_H

/* <aedilis corpus="lib/ambulator_lumina.c"/> */

#include "latina.h"
#include "forma_locanda.h"
#include "lumen_campi.h"
#include "oppidum_locus.h"
#include "oppidum_lumina.h"
#include "oppidum_munia.h"
#include "piscina.h"
#include "statua_locatae.h"
#include "statua_pictrix.h"

#define AMBULATOR_LUCERNAE_MAXIMAE  OPPIDUM_LUMINA_MAXIMA
#define AMBULATOR_FLAMMAE           IV
#define AMBULATOR_FOCULI            X    /* castrorum vicinorum et
                                          * lusoris ipsius */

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
    s32 genus;           /* OPPIDUM_LUMEN_* */
    s32 sedes;           /* ignis: index loci munium */
    f32 mora;            /* crepusculo */
    f32 vis;             /* ignis: hac hora */
} AmbulatorLucerna;

nomen structura {
             i32  gradus;
      LumenCampi* campi;
    FormaLocanda  lucerna[II];       /* exstincta, accensa */
    FormaLocanda  vitrum;            /* lucernae tabernae */
    FormaLocanda  vitra[OPPIDUM_VITRORUM_GREGES];
             b32  vitra_adsunt[OPPIDUM_VITRORUM_GREGES];
             s32  vitrorum;
    FormaLocanda  focus;             /* lapides et ligna */
    FormaLocanda  flammae[AMBULATOR_FLAMMAE];
    FormaLocanda  flammulae[AMBULATOR_FLAMMAE];  /* furni, fornacis */
 constans OppidumMunia* munia;
AmbulatorLucerna  lucernae[AMBULATOR_LUCERNAE_MAXIMAE];
             i32  lucernarum;
             f32  foculus[III];
             b32  foculus_adest;
             f32  foculi[AMBULATOR_FOCULI][III];  /* castrorum */
             i32  foculorum;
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

/* gradum ludo currente mutare; NULLA: res et lux abeunt, parata manent */
vacuum
ambulator_lumina_gradum_ponere (
    AmbulatorLumina* a,
                i32  gradus);

/* lucernae, ignes et fenestrae oppidi. @munia: NIHIL licet; vivat
 * quamdiu @a. Redde: quot fontes positi sint */
i32
ambulator_lumina_oppidum_ponere (
          AmbulatorLumina* a,
                  Piscina* piscina,
    constans OppidumLocus* locus,
    constans OppidumMunia* munia);

vacuum
ambulator_lumina_foculum_ponere (
    AmbulatorLumina* a,
                f32  x,
                f32  y,
                f32  z);

/* @elevatio: sinus altitudinis solis; @minuta: diei; @tempus:
 * secundae */
/* foci castrorum qui nunc ardent, omnes; alius eos pingit, hic lucent.
 * Quoque quadro ante ambulator_lumina_locare: idem numerus eisdem locis
 * nihil mutat */
vacuum
ambulator_lumina_foculos_ponere (
    AmbulatorLumina* a,
       constans f32  loci[][III],
                i32  numerus);

vacuum
ambulator_lumina_locare (
    AmbulatorLumina* a,
                f32  elevatio,
                s32  minuta,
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

/* halones lucernarum post alias scintillas addere; post
 * ambulator_lumina_locare. Redde: numerus novus */
i32
ambulator_lumina_scintillas (
    constans AmbulatorLumina* a,
                constans f32* caput,
             StatuaScintilla* series,
                         i32  numerus,
                         i32  maximum);

#endif /* AMBULATOR_LUMINA_H */
