/*
 * castella_terra.h - castellum in terra positum
 *
 * Castellum (castella.h) cum forma humi sua in regionem terreni
 * ponitur (castella-spec C13, C14): regio formam positam accipit
 * (TerrenumForma), muri ad aetatem datam ruunt, et pro quoque muro
 * duae statuae fiunt - PICTURA et superficies AMBULANDA
 * (muri_statua.h, castella-spec C19, C21).
 *
 * Statuae in spatio castelli sunt; 'locatio' eas in mundum fert
 * (translatio ad centrum et basim).
 *
 * Gradus IV operis: situs unus, nullum opus operariorum. Gradus VI:
 * castella_terra_struere sine regione, in filo operarii (situs terrae
 * infinitae: castella_situs.h).
 */

#ifndef CASTELLA_TERRA_H
#define CASTELLA_TERRA_H

/* <aedilis corpus="lib/castella_terra.c"/> */

#include "latina.h"
#include "castella.h"
#include "muri_materia.h"
#include "muri_statua.h"
#include "piscina.h"
#include "statua.h"
#include "stereometria.h"
#include "terrenum.h"

/* quantum forma humi ultra murum extremum teneatur, et margo per
 * quem in terram nudam redit */
#define CASTELLA_TERRA_ULTRA   30.0f
#define CASTELLA_TERRA_MARGO   30.0f
/* res terrae (arbores, saxa) non propius muro (rudera ad pedem
 * iacent); gramen non in muro */
#define CASTELLA_TERRA_SPATIUM_RERUM     10.0f
#define CASTELLA_TERRA_SPATIUM_GRAMINIS  0.2f
/* area deserta: arbores non propius muro; porta pateat; fascia
 * laeta ad pedem muri (castella-spec C24) */
#define CASTELLA_TERRA_SPATIUM_AREAE     4.5f
#define CASTELLA_TERRA_VIA_PORTAE        7.0f
#define CASTELLA_TERRA_LUXURIA           3.0f
/* rupes vestita non propius muro (rudera ad pedem iacent) */
#define CASTELLA_TERRA_SPATIUM_RUPIS     5.0f
/* basis saltem tot unitates supra aquam regionis */
#define CASTELLA_TERRA_SUPRA_AQUAM       1.0f

nomen structura {
    CastellaPraecepta praecepta;   /* genus, semen, amplitudo, muri */
                  s32 aetas;       /* 0 .. MURI_AETATES */
                  s32 rudera;      /* 0 .. C (ordinarium LV) */
          MuriColores colores;     /* lapidis; robur eius in
                                    * praecepta.muri.lapis */
    /* tegulae operis lapidei omnibus muris communes, aut NIHIL
     * (colores plani). Vivere debent dum statuae vivunt */
    constans MuriMateria* texturae;
    /* VERUM: FORMA LONGINQUA sola (longinqua-spec gradus IV) -
     * pictura UNA omnium murorum (picturae[0], numerus I; materia
     * eius .longinqua), nulla superficies ambulanda, nulla rudera */
                          b32 longinqua;
} CastellaTerraPraecepta;

nomen structura {
             Castellum* castellum;
                   f32  x;           /* centrum in mundo */
                   f32  z;
                   f32  basis;       /* y plani formae in mundo */
                   f32  radius;      /* formae positae */
                   f32  margo;
                   f32  extremum;    /* murus longissime a centro */
    StereometriaMatrix  locatio;     /* statua -> mundus */
                   s32  numerus;     /* = castellum->opera_numerus;
                                      * forma longinqua: I */
                Statua* picturae[CASTELLA_OPERA_MAXIMA];
                Statua* gressus[CASTELLA_OPERA_MAXIMA];
} CastellaTerra;

/* praecepta ordinaria: castella_praecepta_ordinaria, aetas X, rudera
 * LV, granitum */
CastellaTerraPraecepta
castella_terra_praecepta_ordinaria (
    vacuum);

/*
 * castella_terra_ponere - castellum struere et in regionem ponere
 *
 * @regio: forma posita PRIMA eius (formae[0]) SCRIBITUR; basis ex
 *         altitudine NUDA centri, non infra aquam regionis
 * @x, @z: centrum situs in mundo
 *
 * Quod redditur et omnia eius in piscina vivunt; regio ad ea
 * monstrat (formae[0].datum): piscina vivat quamdiu regio et
 * transcriptiones eius.
 *
 * Redde: NIHIL si argumentum NIHIL, aetas aut colores extra fines,
 *        castellum strui non potest aut memoria deficit (regio tunc
 *        non mutatur)
 */
CastellaTerra*
castella_terra_ponere (
                            Piscina* piscina,
    constans CastellaTerraPraecepta* praecepta,
                      TerrenumRegio* regio,
                                f32  x,
                                f32  z);

/*
 * castella_terra_struere - castellum struere, ruere, statuas facere,
 * SINE regione: basis datur (situs terrae infinitae eam iam novit).
 * Functio pura praeceptorum; in filo operarii vocari licet
 * (opifices.h: nullus status communis, memoria ex piscina data;
 * texturae solum leguntur).
 *
 * Redde: ut castella_terra_ponere
 */
CastellaTerra*
castella_terra_struere (
                            Piscina* piscina,
    constans CastellaTerraPraecepta* praecepta,
                                f32  x,
                                f32  z,
                                f32  basis);

/* murus longissime a centro (facies exterior); 0 si NIHIL */
f32
castella_terra_extremum (
    constans Castellum* castellum);

/* formam positam castelli parare (radius = extremum +
 * CASTELLA_TERRA_ULTRA, margo, spatia rerum et graminis, area, via
 * portae, fascia laeta). 'aetas_areae' 0 manet (area vacua): vocans
 * aetatem ruinae ipse ponit ut arbores redeant.
 * Forma ad castellum monstrat: vivat quamdiu forma adhibetur */
vacuum
castella_terra_formam_parare (
    constans Castellum* castellum,
                   f32  x,
                   f32  z,
                   f32  basis,
         TerrenumForma* forma);

/* distantia a puncto (in spatio castelli) ad murum proximum;
 * negativa intra murum; numerus magnus si castellum NIHIL */
f32
castella_terra_spatium (
    constans Castellum* castellum,
                   f32  x,
                   f32  z);

#endif /* CASTELLA_TERRA_H */
