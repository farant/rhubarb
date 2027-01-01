/* oppidum_muri.h - domus oppidi e LAPIDIBUS VERIS (muri.h): ordines
 * librati, anguli longi et breves, pes ad clivum sectus, fenestrae et
 * ianuae consilii */
#ifndef OPPIDUM_MURI_H
#define OPPIDUM_MURI_H

/* <aedilis corpus="lib/oppidum_muri.c"/> */

#include "latina.h"
#include "muri.h"
#include "oppidum.h"
#include "oppidum_facies.h"
#include "piscina.h"

#define OPPIDUM_MURI_ORDO        0.5     /* ut opus pictum */
#define OPPIDUM_MURI_CELLULA     1.0

nomen structura {
    Murus* murus;
      f64  summum;            /* ordinis summi; cornix paulo supra */
      s32  aperturae;         /* in lapidibus apertae */
      s32  omissae;           /* quas muri.h non capit (VI per faciem) */
    /* [superior][0]: ianua; [superior][k + I]: fenestra k faciei (ordine
     * oppidum_fenestras_legere) in lapidibus aperta */
      b32 aperta[II][OPPIDUM_FENESTRAE_MAXIMAE + I];
    /* consilium, ut oppidum_muri_altitudo id legit */
   vacuum* datum;
} OppidumDomusMurata;

/*
 * oppidum_domum_lapidare
 *
 * Ordines ad altitudines absolutas librantur, ut lapides picti eosdem
 * ordines habeant.
 *
 * @ante: quantum facies ante parietem consilii stet (unitates)
 *
 * Redde: FALSUM si argumentum NIHIL, non OPPIDUM_DOMUS, aut muri.h
 *        murum recusat (domus tum plana pingitur)
 */
b32
oppidum_domum_lapidare (
                       Piscina* piscina,
              constans Oppidum* o,
    constans OppidumAedificium* a,
                           f64  ante,
            OppidumDomusMurata* exitus);

/* humus oppidi muris: datum constans Oppidum* */
f64
oppidum_muri_altitudo (
    vacuum* datum,
       f64  x,
       f64  z);

#endif /* OPPIDUM_MURI_H */
