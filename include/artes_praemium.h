/* artes_praemium.h - PRAEMIA ARTIUM: dominus victus puncta dat
 *
 * Quot puncta initio et pro quoque domino dentur, in tabula communi
 * (modulus "artes") stat: numeri in ludo ipso mutantur.
 *
 * DOMINUM ADDERE: valor in ArtesVictus, titulus eius et linea una
 * morum in artes_praemium.c. Qui eum vinci videt artes_praemium_dare vocat
 * (in hypogeo: merces.victi[...]++, cetera vocans facit).
 *
 * USUS:
 *   mores = artes_mores_ordinarii();
 *   artes_mores_instituere(tabula, &mores, &causa);
 *   gradu quoque:
 *       (vacuum)artes_initium_ponere(&artes, mores.initium);
 *       si (victus_est) artes_praemium_dare(&p, &artes, &mores,
 *           ARTES_VICTUS_GIGAS);
 *       artes_praemium_promovere(&p, dt);
 */
#ifndef ARTES_PRAEMIUM_H
#define ARTES_PRAEMIUM_H

/* <aedilis corpus="lib/artes_praemium.c"/> */

#include "latina.h"
#include "artes.h"
#include "constitutio.h"

#define ARTES_PRAEMII_TEXTUS  LXXX

nomen enumeratio {
    ARTES_VICTUS_GIGAS = ZEPHYRUM,
    ARTES_VICTUS_TRUX,              /* pugna tota: unus aut plures */
    ARTES_VICTI
} ArtesVictus;

nomen structura {
    s32 initium;                    /* puncta ante victoriam ullam */
    s32 victi[ARTES_VICTI];         /* puncta pro quoque domino */
} ArtesMores;

/* praemium ultimum, dum nuntiatur. Vacuum initium est */
nomen structura {
    ArtesVictus victus;
            s32 puncta;
            f32 restat;             /* secundae */
} ArtesPraemium;

ArtesMores
artes_mores_ordinarii (vacuum);

b32
artes_mores_instituere (
         Constitutio* tabula,
          ArtesMores* mores,
    ConstitutioCausa* causa);

/* puncta pro @victo addere et nuntium incipere. FALSUM: nihil additum
 * (mores nihil dant aut arbor tota iam emi potest) */
b32
artes_praemium_dare (
          ArtesPraemium* p,
                  Artes* artes,
    constans ArtesMores* mores,
            ArtesVictus  victus);

vacuum
artes_praemium_promovere (
    ArtesPraemium* p,
              f32  dt);

/* "Golem beaten: 1 new skill point!"; @textus ARTES_PRAEMII_TEXTUS
 * capit */
vacuum
artes_praemii_textus (
    constans ArtesPraemium* p,
                 character* textus);

#endif /* ARTES_PRAEMIUM_H */
