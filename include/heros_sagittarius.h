/* heros_sagittarius.h - figura lusoris arcum tendit
 *
 * Super cyclum quemlibet ponitur: crura ambulant, truncus latus
 * sinistrum obvertit, manus sinistra manubrium tenet, dextra nervum
 * trahit QUANTUM ARCUS TENSUS EST. Post emissionem dextra resilit et
 * bracchia paulum manent; qui celeriter iterat motum brevem videt.
 * Numeri iactus hic non mutantur.
 *
 * Solum figuris domi factis (heros.h): exemplaria empta cubitos non
 * habent et intacta manent.
 *
 * USUS:
 *   heros_sagittarium_locare(&s, &loca, mundi, &locata);
 */
#ifndef HEROS_SAGITTARIUS_H
#define HEROS_SAGITTARIUS_H

/* <aedilis corpus="lib/heros_sagittarius.c"/> */

#include "latina.h"
#include "heros.h"
#include "heros_tractus.h"
#include "statua_pictura.h"
#include "stereometria.h"

/* ubi arcus sit, in spatio mundi (harena_iactus_arcum_invenire) */
nomen structura {
                   b32 intentus;    /* arcus ante corpus tenetur */
                   b32 tendit;      /* nervus nunc trahitur */
                   f32 tensio;      /* 0 .. 1 */
    StereometriaVector manubrium;
    StereometriaVector nervus;
    StereometriaVector ante;        /* quo sagitta spectat */
          HerosTractus tractus;     /* mensurae figurae; valet FALSUM:
                                    * manus arcum non sequuntur */
} HerosArcus;

/* nihil nisi pictura; nullis impletus incipit */
nomen structura {
                   f32 mundi;
                   f32 pondus;      /* 0 cyclus, 1 habitus plenus */
                   f32 tractus;     /* tensio visa, 0 .. 1 */
          HerosTractus corpus;      /* mensurae ultimae */
                   f32 manet;       /* secundae habitus post emissionem */
                   b32 tendebat;
    StereometriaVector manubrium;   /* ultima, in spatio statuae */
    StereometriaVector nervus;
    StereometriaVector ante;
    StereometriaMatrix matrices[HEROIS_ARTICULI];
} HerosSagittarius;

/* VERUM si @statua ossa heros.h habet */
b32
heros_figura_est (
    constans Statua* statua);

/* @mundi: secundae. @locata: persona iam locata; si figura domi facta
 * est et arcum tenet, matrices eius per matrices huius moduli
 * substituuntur (@s vivat dum pingitur) */
vacuum
heros_sagittarium_locare (
    HerosSagittarius* s,
 constans HerosArcus* arcus,
                 f32  mundi,
        StatuaLocata* locata);

#endif /* HEROS_SAGITTARIUS_H */
