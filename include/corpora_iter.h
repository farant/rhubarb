/*
 * corpora_iter.h - corpora rigida: quid in via occurrat
 *
 * QUAESTIONES solae: mundum non mutant, inter gradus vocandae.
 *
 * ITER est sphaera ab @a ad @b mota: res parva et celeris (granata,
 * sagitta) quae uno gradu per corpus transiret, hic tamen in id
 * offendit. Corpora mota per tempus itineris retro numerantur: ubi
 * tunc fuerint, non ubi nunc sint.
 *
 * METAE: quae ludus ferire vult nec corpora sunt (creaturae quae suo
 * motore ambulant): capsulae, aut puncta. Locus earum est qui NUNC.
 *
 * CERTITUDO: + - * / sqrt solum, ordine certo; ex paribus corpus
 * indicis minoris, deinde solum, deinde meta indicis minoris.
 *
 * USUS (quoque gradu, post corpora_gradi):
 *   iter.a = locus gradus prioris; iter.b = locus nunc;
 *   iter.radius = 0.1f; iter.tempus = mores.tempus;
 *   iter.auctor = granata;
 *   si (corpora_iter_quaerere(mundus, &iter, metae, n, &offensio))
 *       (hic ludus granatam in offensio.centrum explodit)
 */

#ifndef CORPORA_ITER_H
#define CORPORA_ITER_H

/* <aedilis corpus="lib/corpora_iter.c"/> */

#include "latina.h"
#include "corpora.h"
#include "stereometria.h"

/* a == b: sphaera; praeterea radius ZEPHYRUM: punctum */
nomen structura {
    StereometriaVector a;
    StereometriaVector b;
                   f32 radius;
    StereometriaVector velocitas;    /* metra per secundam */
} CorporaMeta;

nomen structura {
    StereometriaVector a;            /* centrum sphaerae, initio */
    StereometriaVector b;            /* et in fine */
                   f32 radius;       /* > ZEPHYRUM */
                   f32 tempus;       /* secundae itineris; ZEPHYRUM:
                                        cetera stant */
      CorporaManubrium auctor;       /* neglegitur; nullum licet */
                   b32 sine_fixis;   /* FIXA et solum neglecta */
} CorporaIter;

nomen enumeratio {
    CORPORA_OFFENDIT_CORPUS = ZEPHYRUM,
    CORPORA_OFFENDIT_SOLUM,
    CORPORA_OFFENDIT_METAM
} CorporaOffensioGenus;

nomen structura {
    CorporaOffensioGenus genus;
        CorporaManubrium corpus;
                     i32 meta;
                     f32 pars;        /* itineris, 0 .. 1 */
      StereometriaVector centrum;     /* sphaerae tunc */
      StereometriaVector normalis;    /* a re ad sphaeram */
} CorporaOffensio;

/*
 * corpora_iter_quaerere - quod primum in via est
 *
 * Quod iam initio tangitur statim invenitur (pars ZEPHYRUM).
 *
 * @metae: NIHIL licet si @metarum ZEPHYRUM
 *
 * Redde: FALSUM si via libera est aut argumenta prava
 */
b32
corpora_iter_quaerere (
    constans CorporaMundus* mundus,
      constans CorporaIter* iter,
      constans CorporaMeta* metae,
                       i32  metarum,
           CorporaOffensio* offensio);

/* nihil FIXUM (nec solum) inter puncta stat? Fixa intra quae @a iacet
 * negleguntur */
b32
corpora_linea_patet (
    constans CorporaMundus* mundus,
        StereometriaVector  a,
        StereometriaVector  b);

/*
 * corpora_proximum - punctum formae proximum puncto dato
 *
 * @distantia_maxima: longius non quaeritur
 * @proximum: in superficie; punctum ipsum si intus est
 *
 * Redde: distantia, ZEPHYRUM si intus; -1 si longius
 */
f32
corpora_proximum (
    constans CorporaForma* forma,
    constans CorporaSitus* situs,
       StereometriaVector  punctum,
                      f32  distantia_maxima,
       StereometriaVector* proximum);

#endif /* CORPORA_ITER_H */
