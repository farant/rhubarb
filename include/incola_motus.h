/*
 * incola_motus.h - motus communes incolarum: stare, loqui, ambulare
 *
 * Cycli tres cuique incolae ex eisdem legibus fiunt et in Statuam
 * eius scribuntur: "idle", "talk", "walk" (tituli quos ceteri lectores
 * petunt). Quia articuli omnium generum iidem sunt, vestis nova aut
 * res in manu motum novum non petit: stola et lacerna crura sequuntur,
 * res gestae rectae pendent.
 *
 *   Statua* s = incola_struere(&p, piscina);
 *   incola_motus_addere(s, &p, piscina);
 *   ... statua_positura(s, INCOLAE_CYCLUS_GRESSUS, tempus, matrices);
 *   x += incola_motus_celeritas(&p) * dt;
 *
 * In gressu pes stans terram tenet si persona hac celeritate it.
 */

#ifndef INCOLA_MOTUS_H
#define INCOLA_MOTUS_H

/* <aedilis corpus="lib/incola_motus.c"/> */

#include "latina.h"
#include "piscina.h"
#include "statua.h"
#include "stereometria.h"
#include "incola.h"

/* indices cyclorum in Statua */
nomen enumeratio {
    INCOLAE_CYCLUS_QUIES = ZEPHYRUM,
    INCOLAE_CYCLUS_SERMO,
    INCOLAE_CYCLUS_GRESSUS,
    INCOLAE_CYCLI,             /* communes omnibus */
    /* "horn": eis solis qui INCOLAE_ORNATUS_BUCINA ferunt. Manus
     * dextra bucinam a tergo ad os fert, bis canit, reponit */
    INCOLAE_CYCLUS_BUCINA = INCOLAE_CYCLI,
    INCOLAE_CYCLUS_OPUS_PRIMUM /* + INCOLAE_OPUS_* */
} IncolaeCyclus;

/* OPERA: cycli eis solis qui laborant (incola_opera_addere). Manus ad
 * altitudines MUNDI ducuntur, ergo parvus et magnus eandem mensam
 * tangunt */
nomen enumeratio {
    INCOLAE_OPUS_HAURIT = ZEPHYRUM,  /* funis manu super manum */
    INCOLAE_OPUS_SUBIGIT,            /* massam in mensa */
    INCOLAE_OPUS_COQUIT,             /* pala in furnum */
    INCOLAE_OPUS_VENDIT,             /* panem ostentat, clamat */
    INCOLAE_OPUS_EMIT,               /* a mensa in corbem */
    INCOLAE_OPUS_PORTAT,             /* gressus, onus in dextra */
    INCOLAE_OPUS_TENET,              /* stans, onus in dextra */
    INCOLAE_OPUS_GERIT,              /* gressus, onus ante pectus */
    INCOLAE_OPUS_SUSTINET,           /* stans, onus ante pectus */
    INCOLAE_OPERUM
} IncolaeOpus;

/* res quae opera petunt; formae in incola_instrumenta.h */
nomen enumeratio {
    INCOLAE_INSTRUMENTUM_NULLUM = ZEPHYRUM,
    INCOLAE_INSTRUMENTUM_SITULA,
    INCOLAE_INSTRUMENTUM_SITULA_PLENA,
    INCOLAE_INSTRUMENTUM_CORBIS,
    INCOLAE_INSTRUMENTUM_CORBIS_PLENA,   /* panibus */
    INCOLAE_INSTRUMENTUM_SACCUS,
    INCOLAE_INSTRUMENTUM_FASCIS,         /* lignorum */
    INCOLAE_INSTRUMENTUM_PALA,
    INCOLAE_INSTRUMENTUM_PANIS,
    INCOLAE_INSTRUMENTUM_MASSA,          /* farinae subactae, in mensa */
    INCOLAE_INSTRUMENTUM_FUNIS,          /* putei, a manibus ad
                                          * trochleam */
    INCOLAE_INSTRUMENTORUM
} IncolaeInstrumentum;

/* unitates mundi, a pedibus figurae; frons +z */
#define INCOLAE_EMPTIO_DURATIO   5.2f     /* secundae */
#define INCOLAE_MENSAE_ALTITUDO  1.02f
#define INCOLAE_ONERIS_ALTITUDO  0.47f    /* manus onus portantis */
#define INCOLAE_FUNIS_DURATIO  1.9f     /* secundae: cyclus HAURIT */
#define INCOLAE_FUNIS_IMUM       0.84f    /* quo manus trahendo it */
#define INCOLAE_FUNIS_SUMMUM     1.27f
/* funis ab his manibus ad trochleam putei: altitudo 2.55, 1.365 ante
 * pedes */
#define INCOLAE_FUNIS_Z(y)       (0.28f + 0.638f * ((y) - 0.85f))

/* @statua: ex incola_struere cum eodem @p, adhuc sine cyclis. FALSUM:
 * statua aliena aut memoria deest */
b32
incola_motus_addere (
                          Statua* statua,
    constans IncolaePraescriptum* p,
                         Piscina* piscina);

/* post incola_motus_addere, cum eodem @p: cycli operum adduntur, index
 * incola_opus_cyclus(INCOLAE_OPUS_*). FALSUM: statua aliena, opera iam
 * addita aut memoria deest */
b32
incola_opera_addere (
                          Statua* statua,
    constans IncolaePraescriptum* p,
                         Piscina* piscina);

/* extra fines: INCOLAE_CYCLUS_QUIES */
s32
incola_opus_cyclus (
    s32 opus);

/* quantum funis (unitates mundi) manus cycli HAURIT inde a tempore 0
 * traxerint; ipsa curva manuum est, ergo situla cum eis it */
f32
incola_funis_tractus (
    f32 tempus);

/* unitates Statuae per secundam */
f32
incola_motus_celeritas (
    constans IncolaePraescriptum* p);

/* caput positurae iam factae (statua_positura) gyrare, cum rebus eius:
 * @angulus radiani, + ad laevam figurae */
vacuum
incola_caput_vertere (
    StereometriaMatrix* matrices,
                   f32  angulus);

#endif /* INCOLA_MOTUS_H */
