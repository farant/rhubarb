/* vorago_campus.h - PRATUM VORAGINIS: quae res ubi stent
 *
 * Campus unus: saxa (genitor_saxum), trunci secti, pali. Quaeque FORMA
 * semel struitur, magnitudine I; RES formam nominat et mensura sua eam
 * auget. Solidum rei (corpora_forma.h) ex punctis formae fit: non plus
 * quam XXXII angulis.
 *
 * Loci ex semine per 'sors' ducuntur: semen idem, campus idem. Parva
 * prope medium, magna procul: foramen parvum prima statim invenit.
 *
 * Geometria sola: de motu nihil scit.
 */

#ifndef VORAGO_CAMPUS_H
#define VORAGO_CAMPUS_H

/* <aedilis corpus="lib/vorago_campus.c"/> */

#include "latina.h"
#include "corpora_forma.h"
#include "piscina.h"
#include "statua.h"
#include "stereometria.h"

#define VORAGO_SAXORUM_FORMAE  X
#define VORAGO_FORMAE          XIV
#define VORAGO_RES_MAXIMAE     CXXVIII
#define VORAGO_SAXA            LX
#define VORAGO_TRUNCI          XVI
#define VORAGO_PALI            XXIV
/* res omnes intra hunc radium circa originem */
#define VORAGO_CAMPI_RADIUS    21.0f

nomen enumeratio {
    VORAGO_SAXUM = ZEPHYRUM,   /* mensura: latitudo */
    VORAGO_TRUNCUS,            /* mensura: diametrus */
    VORAGO_PALUS               /* mensura: altitudo */
} VoragoGenus;

/* origo formae: medium imi */
nomen structura {
           VoragoGenus  genus;
    StereometriaVector  puncta[CORPORA_ANGULI_MAXIMI];
                   i32  numerus;
                   f32  latitudo;    /* radius circuli circa originem
                                      * qui formam desuper tegit */
                   f32  extensio;    /* punctum ab origine remotissimum */
                Statua* statua;      /* saxi; ceterarum NIHIL */
    StereometriaVector  origo;       /* in statua */
                   f32  scala;       /* statua -> forma */
} VoragoForma;

nomen structura {
                      i32 forma;
                      f32 mensura;
                      f32 x;
                      f32 z;
    StereometriaQuaternio versio;    /* circa axem verticalem */
} VoragoRes;

nomen structura {
    VoragoForma formae[VORAGO_FORMAE];
      VoragoRes res[VORAGO_RES_MAXIMAE];
            i32 numerus;
} VoragoCampus;

/* Redde: FALSUM si memoria deficit aut res locum non invenit */
b32
vorago_campus_struere (
    VoragoCampus* campus,
             i32  semen,
         Piscina* piscina);

/* solidum rei, origine in medio imi */
CorporaConvexumExitus
vorago_rei_solidum (
    constans VoragoCampus* campus,
                      i32  res,
          CorporaConvexum* convexum);

/* radius foraminis per quod res recta cadere possit */
f32
vorago_rei_latitudo (
    constans VoragoCampus* campus,
                      i32  res);

#endif /* VORAGO_CAMPUS_H */
