/* sonus_terrae.h - SONUS TERRAE: factores sonus_loci (silva, frondes,
 * aqua, saxetum) ex terra generata circa auditorem
 *
 * Aqua: mare, lacus, flumina (libra loci, terrenum_aqua_loci).
 *
 * Ventum, pluviam, horam, tempus anni non tangit: vocans ea ponit.
 * Regionem ipse tenet: formae in ea positae (castella) altitudinem
 * mutant, ut in ceteris regionis exemplaribus.
 *
 * USUS:
 *   sonus_terrae_initiare(&t, &regio);
 *   quoque quadro:
 *     sonus_terrae_locum_legere(&t, x, z, &locus);
 *     locus.ventus = ventus;    quod terra nescit
 */
/* <aedilis corpus="lib/sonus_terrae.c"/> */
#ifndef SONUS_TERRAE_H
#define SONUS_TERRAE_H

#include "latina.h"
#include "sonus_loci.h"
#include "terrenum.h"

nomen structura {
    TerrenumRegio regio;
              i32 vices;   /* frondes quarta quaque vice numerantur */
} SonusTerrae;

vacuum
sonus_terrae_initiare (
               SonusTerrae* s,
    constans TerrenumRegio* regio);

vacuum
sonus_terrae_locum_legere (
       SonusTerrae* s,
               f32  x,
               f32  z,
    SonusLociLocus* locus);

#endif /* SONUS_TERRAE_H */
