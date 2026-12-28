/*
 * corpora_tactus.h - corpora rigida: ubi duae formae se tangant
 *
 * Duabus formis locatis normalem communem et ad summum IV puncta dat.
 * Omne par sphaerae, capsulae, convexi accipitur, quolibet ordine.
 *
 * PROFUNDITAS positiva: se penetrant. Negativa: spatium inter eas
 * est, sed minus quam margo; solutor motum sic ante ictum frenare
 * potest.
 *
 * VESTIGIUM puncti dicit QUAE partes se tangant (facies, costa,
 * angulus). Dum eaedem partes se tangunt idem manet, ergo solutor
 * impulsum gradus prioris eidem puncto reddere potest.
 *
 * MEMORIA paris (vocantis, initio nullata) axem ultimum tenet. Facies
 * et costa cum fere pares sunt, axis prior manet: normalis inter eas
 * non saltat. Sine memoria (NIHIL) fructus ex sitibus solis pendet.
 *
 * Convexa per axes separantes conferuntur: facies utriusque et paria
 * costarum. Nulla allocatio; + - * / sqrt fabs solum.
 *
 * USUS:
 *   si (corpora_tactus_quaerere(&fa, &sa, &fb, &sb, 0.02f,
 *       &memoria, &tactus))
 *       per (i = ZEPHYRUM; i < tactus.punctorum; i++) ...
 */

#ifndef CORPORA_TACTUS_H
#define CORPORA_TACTUS_H

/* <aedilis corpus="lib/corpora_tactus.c"/> */

#include "latina.h"
#include "corpora_forma.h"
#include "stereometria.h"

#define CORPORA_TACTUS_PUNCTA_MAXIMA   IV

nomen structura {
    StereometriaVector locus;         /* in mundo, medius inter
                                         superficies */
                   f32 profunditas;
                   i32 vestigium;
} CorporaTactusPunctum;

nomen structura {
      StereometriaVector normalis;    /* unitaria, in mundo, ab A ad B */
                     i32 punctorum;
    CorporaTactusPunctum puncta[CORPORA_TACTUS_PUNCTA_MAXIMA];
} CorporaTactus;

/* axis quo par ultimum iudicatum est */
nomen enumeratio {
    CORPORA_AXIS_NULLUS = ZEPHYRUM,
    CORPORA_AXIS_FACIES_A,
    CORPORA_AXIS_FACIES_B,
    CORPORA_AXIS_COSTAE
} CorporaAxis;

nomen structura {
    CorporaAxis axis;
            i32 a;    /* facies aut costa */
            i32 b;    /* costa altera */
} CorporaTactusMemoria;

/*
 * corpora_tactus_quaerere - tactus formae A cum forma B
 *
 * @margo: >= ZEPHYRUM; puncta quorum spatium maius est abiciuntur
 * @memoria: NIHIL licet
 *
 * Si formae se penetrant, punctum unum certe est. Profunditas
 * maxima eam quae formas minimo motu separat excedere potest summum
 * quingentesima parte mensurae minoris (facies costae praefertur).
 *
 * Redde: VERUM si punctum unum aut plura; aliter FALSUM et *tactus
 * nullatus (etiam si argumenta prava)
 */
b32
corpora_tactus_quaerere (
       constans CorporaForma* forma_a,
       constans CorporaSitus* situs_a,
       constans CorporaForma* forma_b,
       constans CorporaSitus* situs_b,
                         f32  margo,
        CorporaTactusMemoria* memoria,
               CorporaTactus* tactus);

#endif /* CORPORA_TACTUS_H */
