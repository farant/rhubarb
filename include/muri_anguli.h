/*
 * muri_anguli.h - LAPIDES ANGULARES muri: maiores, quadrati, per
 * ordines alternis longi et breves
 *
 * Ad angulum verum (cursus ad cursum, sine turri) lapis unus utramque
 * faciem tenet: in ordine pari longus in cursu adveniente et brevis in
 * exeunte, in impari contra. Idem, si petitur, ad latera aperturarum:
 * tum latera recta sunt et limen superum TRABS una est, quae utroque
 * fine iacet. Ceteri lapides ordinis inter hos aptantur: residuum
 * minimum nullum est.
 *
 * Praecepta: MuriPraecepta.angulares; omnia 0: murus ut sine his.
 */

#ifndef MURI_ANGULI_H
#define MURI_ANGULI_H

/* <aedilis corpus="lib/muri_anguli.c"/> */

#include "latina.h"
#include "muri.h"
#include "muri_arcus.h"
#include "piscina.h"

/* corpus solidum convexum partis unius, in mundo */
#define MURI_SOLIDI_PUNCTA  XVI

nomen structura {
    s32 puncta;
    f64 x[MURI_SOLIDI_PUNCTA];
    f64 y[MURI_SOLIDI_PUNCTA];
    f64 z[MURI_SOLIDI_PUNCTA];
} MuriSolidum;

/*
 * muri_angulos_ponere - a muri_arcus_ponere vocatur, sectionibus iam
 * positis: ordines circa angulos et aperturas denuo dividere
 *
 * Redde: FALSUM si memoria deficit aut mensurae pravae sunt (brevis
 *        longiore longior, aut minima)
 */
b32
muri_angulos_ponere (
                   Piscina* piscina,
                     Murus* m,
    constans MuriConsilium* consilium,
    constans MuriAngulares* angulares);

/*
 * muri_partis_solidum - corpus partis (muri_lapidis_partes) in strato.
 * Ad angulum strata interiora secundum bisectricem finiuntur, ut
 * corpora cursuum duorum eundem locum non teneant. Lapis ad clivum
 * sectus (muri_pes.h) super humum ipsam incipit, non infra eam.
 *
 * @contractio: quantum quodque latus intro cedat
 *
 * Redde: FALSUM si nihil restat
 */
b32
muri_partis_solidum (
       constans Murus* m,
    constans MuriPars* pars,
                  s32  stratum,
                  f64  contractio,
          MuriSolidum* exitus);

#endif /* MURI_ANGULI_H */
