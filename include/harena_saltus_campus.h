/* harena_saltus_campus.h - CAMPUS GENITUS: tabula saltatoris ex semine
 * et profunditate, pro solo hypogei quod a latere videtur
 *
 * Campus series partium est (HarenaSaltusPars) inter TABULATA quieta;
 * in tabulato quoque statio (lucerna) est a qua resurgitur. Tabulata
 * numquam moventur et vectores per circulum redeunt: ergo si a statione
 * via ad proximam est, semper denuo temptari potest.
 *
 * Semen, profunditas, varietas eaedem campum eundem dant. Mensurae
 * intra vires saltus eliguntur, sed hic nihil probatur: vide
 * harena_saltus_campum_probare, quae viam veram quaerit.
 *
 * USUS:
 *   per varietatem ab 0: harena_saltus_campum_generare(semen, 3, v,
 *       &campus);
 *       si (harena_saltus_campum_probare(&campus, piscina, &via)) ...
 */
#ifndef HARENA_SALTUS_CAMPUS_H
#define HARENA_SALTUS_CAMPUS_H

/* <aedilis corpus="lib/harena_saltus_campus.c"/> */

#include "latina.h"
#include "piscina.h"
#include "saltator_campus.h"
#include "saltator_mores.h"

#define HARENA_SALTUS_VIA_MAXIMA  7200u     /* gradus: minuta duo */

/* bita gradus viae */
#define HARENA_VIA_DEXTRORSUM   I
#define HARENA_VIA_SINISTRORSUM II
#define HARENA_VIA_SALTUS       IV
#define HARENA_VIA_DEORSUM      VIII

nomen enumeratio {
    HARENA_PARS_LACUNAE = ZEPHYRUM,  /* columnae super foveam */
    HARENA_PARS_SPINAE,              /* spinae in tabulato longo */
    HARENA_PARS_DESCENSUS,           /* gradus magni deorsum */
    HARENA_PARS_ASCENSUS,            /* asseres pervii sursum */
    HARENA_PARS_VECTOR,              /* tabula mobilis super foveam */
    HARENA_PARS_ELEVATOR,            /* tabula mobilis sursum */
    HARENA_PARTES
} HarenaSaltusPars;

/* via inventa: quid gradu quoque tenendum sit */
nomen structura {
     i8 gradus[HARENA_SALTUS_VIA_MAXIMA];
    i32 numerus;
} HarenaSaltusVia;

/* saltus et cursus ut in saltatore, oculus hypogeo aptus */
SaltatorMores
harena_saltus_mores_corporis (vacuum);

/* @varietas: campus alius ex semine eodem */
vacuum
harena_saltus_campum_generare (
               i64  semen,
               s32  profunditas,
               i32  varietas,
    SaltatorCampus* campus);

/* VERUM si ab initio ad scalam sine casu perveniri potest: ludus ipse
 * gradatim agitur (saltator_via.h). @corporis: qui salit; campus
 * semper sine auctibus probandus est, ut omnes perveniant.
 * @piscina: multum capit, vocans eam vacat. @via: NIHIL licet */
b32
harena_saltus_campum_probare (
    constans SaltatorCampus* campus,
     constans SaltatorMores* corporis,
                    Piscina* piscina,
            HarenaSaltusVia* via);

#endif /* HARENA_SALTUS_CAMPUS_H */
