/* harena_ordo.h - ORDO SOLORUM hypogei: quale solum quoque gradu
 * descensus veniat. Tabula et sors tantum: nec pugna nec pictura
 *
 * FIXA. Solum I et tertium quodque (gigantis) solita sunt; carrus
 * fossorius ubi harena_carrus_solum_est dicit (V, XI, XVII ..).
 *
 * VICES. Cetera sola vices sunt: ex generibus quae ibi et huic lusori
 * licent semen unum eligit. Familia eadem numquam in vicibus duabus
 * continuis; quae diu non venit saepius venit; in familia una genera
 * alternant. Rapulum lusori cui bestiolae paucae sunt statim venit.
 *
 * GENUS NOVUM: valor in HarenaDescensusLocus, linea in TABULA
 * (harena_ordo.c), intervalla[] a vocante (0: numquam).
 *
 * Quae iam ventum est HarenaOrdoSolorum tenet, ne lusor medio descensu
 * mutatus (bestiola empta, puncta) praeterita mutet. Semen idem et lusor idem:
 * ordo idem.
 *
 * USUS:
 *   harena_ordo_incipere(&o, semen);
 *   locus = harena_ordo_locus(&o, &mores, profunditas);
 *   harena_ordo_notare(&o, &mores, profunditas, locus);
 */
#ifndef HARENA_ORDO_H
#define HARENA_ORDO_H

/* <aedilis corpus="lib/harena_ordo.c"/> */

#include "latina.h"

/* qualia sola descensus habeat */
nomen enumeratio {
    HARENA_DESCENSUS_HYPOGEUM = ZEPHYRUM,
    HARENA_DESCENSUS_SALTUS,
    HARENA_DESCENSUS_CARRUS,
    HARENA_DESCENSUS_VORAGO,
    HARENA_DESCENSUS_BELLUM,
    HARENA_DESCENSUS_CIRCUS,
    HARENA_DESCENSUS_FURTUM,           /* lusor rapulum est */
    HARENA_DESCENSUS_TURBA,
    HARENA_DESCENSUS_LUDICRUM,         /* vorago in castello ligneo */
    HARENA_DESCENSUS_BELLUM_ALTUM      /* cum commilitone et ducibus */
} HarenaDescensusLocus;

#define HARENA_ORDO_GENERA  X          /* quot valores supra */

nomen structura {
    s32 intervalla[HARENA_ORDO_GENERA];  /* circiter unum ex tot solis;
                                          * 0: numquam. CARRUS et
                                          * HYPOGEUM nihil valent */
    s32 saltus_per;                    /* carris fixis: */
    s32 carrus_per;                    /* harena_carrus_solum_est */
    i32 athletarum;
    s32 asseclae;                      /* bestiolae lusoris primi */
    s32 puncta;                        /* artium, impensa */
    s32 turba_puncta;                  /* minimum turbae */
} HarenaOrdoMores;

nomen structura {
                     i64 semen;
                     s32 usque;        /* solum ultimum notatum */
                     i32 vices;        /* quot iam fuerint */
                     i32 visa[HARENA_ORDO_GENERA];  /* vicis ultima
                                                     * cuiusque; 0:
                                                     * nondum */
    HarenaDescensusLocus prior;        /* vicis ultimae */
} HarenaOrdoSolorum;

vacuum
harena_ordo_incipere (
    HarenaOrdoSolorum* o,
           i64  semen);

/* quale solum @profunditas sit. Sola inter ultimum notatum et hoc
 * (ludus a solo alto incipit) quasi ventum esset finguntur; @o manet */
HarenaDescensusLocus
harena_ordo_locus (
         constans HarenaOrdoSolorum* o,
    constans HarenaOrdoMores* mores,
                         s32  profunditas);

/* solum @profunditas nunc incipit et @locus est */
vacuum
harena_ordo_notare (
                  HarenaOrdoSolorum* o,
    constans HarenaOrdoMores* mores,
                         s32  profunditas,
        HarenaDescensusLocus  locus);

/* solumne in quo semen eligit? */
b32
harena_ordo_vicis_est (
    constans HarenaOrdoMores* mores,
                         s32  profunditas);

#endif /* HARENA_ORDO_H */
