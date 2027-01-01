/* turba_auctus.h - AUCTUS IN TURBA: quid lusori offeratur cum lumina
 * satis collegit, et quid iam electum sit
 *
 * Regulae solae: nec pugna nec pictura. Auctus duplices sunt:
 *   NODI  modi glandis, arcus, ictuum (artes.h) quos lusor nondum habet.
 *         Nodus cuius inferior iam habetur saepius offertur: arbor
 *         propria crescit
 *   VIRES solius huius soli, quae iterum eligi possunt
 * Omnia cum solo pereunt: vocans modos quoque gradu suis addit, artes
 * servatas non tangit.
 *
 * LEX: auctus quisque in ludo VIDETUR.
 *
 * USUS:
 *   turba_aucta_incipere(&t);
 *   n = turba_auctus_offerre(&t, habiti, telum, laesus, &sors, oblati);
 *   turba_auctum_sumere(&t, &oblati[electus]);
 *   modi = artes.nodi[k] | t.modi[TURBA_AUCTUS_GLANS];
 */
#ifndef TURBA_AUCTUS_H
#define TURBA_AUCTUS_H

/* <aedilis corpus="lib/turba_auctus.c"/> */

#include "latina.h"
#include "sors.h"

#define TURBA_AUCTUS_OBLATI   III

/* tres primi: ordo arborum (artes.h) */
nomen enumeratio {
    TURBA_AUCTUS_GLANS = ZEPHYRUM,
    TURBA_AUCTUS_ARCUS,
    TURBA_AUCTUS_ICTUS,
    TURBA_AUCTUS_NODORUM,        /* finis eorum qui nodum habent */
    TURBA_AUCTUS_MAGNES = TURBA_AUCTUS_NODORUM,
    TURBA_AUCTUS_PEDES,          /* celerius currit */
    TURBA_AUCTUS_COR,            /* vita redit */
    TURBA_AUCTUS_FRAGOR,         /* impletio quaeque circum ferit */
    TURBA_AUCTUS_CATENA,         /* victi displodunt */
    TURBA_AUCTUUM
} TurbaAuctusGenus;

nomen structura {
    TurbaAuctusGenus genus;
                 i32 nodus;      /* generum NODORUM solorum */
} TurbaAuctus;

nomen structura {
    i32 modi[TURBA_AUCTUS_NODORUM];     /* vexilla nodorum */
    i32 gradus[TURBA_AUCTUUM];          /* quotiens quodque electum */
} TurbaAucta;

vacuum
turba_aucta_incipere (
    TurbaAucta* t);

/* quot diversi in @oblati scripti sint, ad TURBA_AUCTUS_OBLATI. Primus
 * semper nodus est, dum nodus ullus deest. @habiti: vexilla nodorum
 * lusoris per genus; @telum: TURBA_AUCTUS_GLANS aut _ARCUS in manu;
 * @laesus: cor desideratur */
i32
turba_auctus_offerre (
    constans TurbaAucta* t,
           constans i32* habiti,
                    i32  telum,
                    b32  laesus,
                   Sors* sors,
            TurbaAuctus* oblati);

vacuum
turba_auctum_sumere (
              TurbaAucta* t,
    constans TurbaAuctus* a);

/* Anglice: "Split", "Magnet" */
constans character*
turba_auctus_titulus (
    constans TurbaAuctus* a);

/* quid videatur, sine titulo: "three acorns at once" */
constans character*
turba_auctus_descriptio (
    constans TurbaAuctus* a);

/* unde veniat: "Acorn", "Bow", "Strike", "This floor" */
constans character*
turba_auctus_origo (
    constans TurbaAuctus* a);

#endif /* TURBA_AUCTUS_H */
