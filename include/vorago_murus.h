/* vorago_murus.h - MURUS VORAGINIS: murus aut turris (muri.h) cuius
 * lapis quisque res est
 *
 * Murus stat dum fundamentum tenet. Foramen sub murum venit: ubi sub
 * eo humus deest, muri_sustinere dicit qui lapides cadant, et hi soli
 * corpora fiunt quae moventur (vorago_ludus.h). Ceteri stant, nec
 * quidquam constant.
 *
 * LAPIDES eiusdem muri formas paucas communes habent: turris tria
 * strata, murus rectus integrum et dimidium, quaeque tonis suis. Murus
 * rectus utroque fine planus est: ordo impar a dimidio lapide incipit
 * et in dimidium desinit.
 *
 * PORTA ROTUNDA (arcus, muri_arcus.h): cunei et lapides ad eos secti
 * suam quisque formam solidam habent; clave aut pede amisso cadunt.
 * Fines muri tum recti sunt: lapis primus ordinis imparis longior.
 *
 * CERTITUDO: loci lapidum hic sine <math.h> (praeter radicem) fiunt;
 * ordines et sustentatio ex muri.h veniunt.
 *
 * USUS:
 *   vorago_murum_struere(&praecepta, &murus, piscina);
 *   n = vorago_muri_lapides(&murus, lapides, maximum);
 *   status = vorago_muri_statum_creare(&murus, piscina);
 *   si (vorago_murum_subruere(&murus, status, x, z, radius))
 *     ... lapides quorum status->status[cellula] == MURI_LAPSA cadunt
 */

#ifndef VORAGO_MURUS_H
#define VORAGO_MURUS_H

/* <aedilis corpus="lib/vorago_murus.c"/> */

#include "latina.h"
#include "muri.h"
#include "piscina.h"
#include "stereometria.h"
#include "vorago_formae.h"

nomen enumeratio {
    VORAGO_LAPIS_GRANITUM = ZEPHYRUM,
    VORAGO_LAPIS_ARENARIUS,
    VORAGO_LAPIS_CALCARIUS,
    VORAGO_LAPIS_NUMERUS
} VoragoLapisGenus;

/* metra */
nomen structura {
                 b32 rotunda;       /* turris; aliter murus rectus */
                 f32 x;             /* medium turris; muri initium, in
                                     * media crassitudine */
                 f32 z;
                 f32 x_finis;
                 f32 z_finis;
                 f32 radius;        /* turris, a foris */
                 f32 crassitudo;    /* strata tria simul */
                 f32 altitudo;      /* ordinis unius */
                 f32 passus;        /* longitudo lapidis, circiter */
                 i32 ordines;
                 i32 pinnae;        /* ordines insuper */
                 f32 porta;         /* latitudo tota; 0: nulla */
                 i32 portae_ordines;
                 b32 arcus;         /* porta muri recti rotunda:
                                     * cunei super portae_ordines */
                 b32 fenestrae;     /* turris */
                 b32 fasciae;
    VoragoLapisGenus lapis;
                 f32 incrementum;   /* pars voluminis lapidum quae
                                     * foramen alit, 0 .. 1 */
} VoragoMurusPraecepta;

nomen structura {
    VoragoMurusPraecepta  praecepta;
                   Murus* murus;         /* integer; numquam mutatur */
                     f32  passus;         /* verus */
      StereometriaVector* fundamenta;    /* loci x MURI_STRATA */
                     i32  prima;          /* res campi */
                     i32  numerus;
} VoragoMurus;

nomen structura {
                      i32 cellula;    /* in Murus.status */
                      i32 stratum;
                      b32 dimidius;
                      i32 tonus;
       StereometriaVector positio;    /* medium imi */
    StereometriaQuaternio versio;
} VoragoLapis;

/* turris media, sine porta */
VoragoMurusPraecepta
vorago_muri_praecepta (vacuum);

/* FALSUM si praecepta prava aut memoria deficit */
b32
vorago_murum_struere (
    constans VoragoMurusPraecepta* praecepta,
                      VoragoMurus* murus,
                          Piscina* piscina);

/* ab imo sursum. Redde: quot sint; plures quam @maximum non scribuntur
 */
i32
vorago_muri_lapides (
    constans VoragoMurus* murus,
             VoragoLapis* lapides,
                     i32  maximum);

/* idem nomen: eadem forma, etiam alterius muri */
vacuum
vorago_lapidis_titulus (
    constans VoragoMurus* murus,
    constans VoragoLapis* lapis,
               character  titulus[VORAGO_FORMAE_TITULUS]);

b32
vorago_lapidis_formam_struere (
    constans VoragoMurus* murus,
    constans VoragoLapis* lapis,
             VoragoForma* forma,
                 Piscina* piscina);

/* status mutabilis; cetera cum @murus communia. NIHIL si memoria
 * deficit */
Murus*
vorago_muri_statum_creare (
    constans VoragoMurus* murus,
                 Piscina* piscina);

vacuum
vorago_muri_statum_integrare (
    constans VoragoMurus* murus,
                   Murus* status);

/* foramen nunc hic est: fundamentum cuius medium super eo est deest,
 * ceterum adest. Redde: quot lapides hac vice labi coeperint */
i32
vorago_murum_subruere (
    constans VoragoMurus* murus,
                   Murus* status,
                     f32  x,
                     f32  z,
                     f32  radius);

/* minimum foramen quod, si per mediam crassitudinem ducitur, eum totum
 * solvit */
f32
vorago_muri_minimum (
    constans VoragoMurus* murus);

#endif /* VORAGO_MURUS_H */
