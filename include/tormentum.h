/* tormentum.h - Tormentum: persona se in metam procul iacit.
 *
 * Potestas motus: persona in tormentum mutatur, lusor metam in solo
 * eligit, numeratio (III, II, I) currit, persona per arcum ad metam
 * volat. Bibliotheca PURA est: mundum, solum et picturam nescit.
 * Vocans locum personae dat, solum sub meta dicit, et ex statu legit
 * quid pingat (arcus, signum metae, numerus, elevatio tubi).
 *
 * IACTUS: celeritas oris FIXA est (TORMENTUM_CELERITAS). Ex duabus
 * elevationibus quae metam attingunt ALTIOR eligitur: meta propinqua
 * arcum altum habet, meta longinqua planiorem, et arcus fere eiusdem
 * longitudinis manet. In solo plano iactus maximus
 * celeritas^2 / gravitas est (CL unitates), elevatione XLV graduum.
 *
 * STATUS:
 *   QUIES     nihil; refectio (si qua) decrescit.
 *   DIRIGIT   lusor metam movet (tormentum_metam_movere); vocans post
 *             quemque motum solum sub meta dat (tormentum_solum_dare).
 *   NUMERAT   numeratio currit; meta fixa. tormentum_desinere adhuc
 *             licet.
 *   VOLAT     persona per arcum fertur (tormentum_locus); in fine
 *             QUIES et refectio TORMENTUM_REFECTIO secundarum.
 *             Descendens abrumpi potest (tormentum_abrumpere).
 *
 * Coordinatae: x et z in solo, y sursum (ut mundus.h).
 */

/* <aedilis corpus="lib/tormentum.c"/> */
#ifndef TORMENTUM_H
#define TORMENTUM_H

#include "latina.h"

#define TORMENTUM_CELERITAS         73.4847f /* oris, unitates per
                                              * s: iactus maximus CL */
#define TORMENTUM_GRAVITAS          36.0f /* unitates per s per s */
#define TORMENTUM_DISTANTIA_MINIMA  15.0f /* metae ab origine, plana */
#define TORMENTUM_DISTANTIA_MAXIMA  142.0f
#define TORMENTUM_META_INITIALIS    40.0f /* ante faciem */
#define TORMENTUM_NUMERATIO         3.0f  /* secundae */
#define TORMENTUM_REFECTIO          5.33f /* secundae post adventum */

#define TORMENTUM_QUIES    ZEPHYRUM
#define TORMENTUM_DIRIGIT  I
#define TORMENTUM_NUMERAT  II
#define TORMENTUM_VOLAT    III

/* quid tormentum_gradi hoc gradu fecit */
#define TORMENTUM_EVENTUS_NULLUS   ZEPHYRUM
#define TORMENTUM_EVENTUS_EMISSUM  I    /* numeratio finita: volat */
#define TORMENTUM_EVENTUS_ADVENIT  II   /* in meta descendit */

/* arcus unus ab origine ad metam */
nomen structura {
    f32 origo_x;
    f32 origo_y;
    f32 origo_z;
    f32 directio_x;       /* in solo, longitudinis I */
    f32 directio_z;
    f32 distantia;        /* plana, ab origine ad metam */
    f32 elevatio;         /* gradus supra planum, [45, 90) */
    f32 celeritas_plana;  /* pars celeritatis secundum directionem */
    f32 celeritas_sursum; /* pars initio sursum */
    f32 gravitas;
    f32 tempus;           /* secundae volatus totius */
    f32 summum;           /* y summi arcus */
} TormentumIactus;

nomen structura {
                s32 status;           /* TORMENTUM_QUIES ... */
                f32 refectio_restat;  /* secundae; 0 = paratum */
                f32 origo_x;
                f32 origo_y;
                f32 origo_z;
                f32 meta_x;
                f32 meta_y;           /* a vocante (solum) */
                f32 meta_z;
                b32 meta_licet;       /* vocans: ibi descendere
                                        * licet */
                b32 iactus_valet;     /* meta licet ET attingitur */
    TormentumIactus iactus;
                f32 numeratio_restat; /* secundae */
                f32 tempus_volatus;   /* secundae ab emissione */
} Tormentum;

/*
 * tormentum_iactum_computare - arcum altiorem ad metam computare
 *
 * Redde: FALSUM (exitus non scribitur) si meta attingi non potest
 * hac celeritate, distantia plana minor quam 0.001 est, aut
 * celeritas aut gravitas non positiva
 */
b32
tormentum_iactum_computare (
                f32  origo_x,
                f32  origo_y,
                f32  origo_z,
                f32  meta_x,
                f32  meta_y,
                f32  meta_z,
                f32  celeritas,
                f32  gravitas,
    TormentumIactus* exitus);

/* locus in arcu post 'tempus' secundas (ad [0, iactus.tempus]
 * coercitum) */
vacuum
tormentum_iactus_locus (
    constans TormentumIactus* iactus,
                         f32  tempus,
                         f32* x,
                         f32* y,
                         f32* z);

/* distantia plana maxima ad metam 'altior' unitates supra originem
 * (infra: negativum); 0 si tam alta ut numquam attingatur */
f32
tormentum_iactus_maximus (
    f32 celeritas,
    f32 gravitas,
    f32 altior);

/* status QUIES, refectio nulla */
vacuum
tormentum_initiare (
    Tormentum* t);

/*
 * tormentum_incipere - metam dirigere incipere
 *
 * Origo (x, y, z) est locus personae; meta initio
 * TORMENTUM_META_INITIALIS ante faciem (gradus; 0 = +z, crescit
 * versus +x). Meta nondum licet: vocans tormentum_solum_dare vocet.
 *
 * Redde: FALSUM si t NIHIL, status non QUIES, aut refectio restat
 */
b32
tormentum_incipere (
    Tormentum* t,
          f32  x,
          f32  y,
          f32  z,
          f32  facies);

/* metam (dx, d_z) movere, distantia plana ab origine ad
 * [DISTANTIA_MINIMA, DISTANTIA_MAXIMA] coercita. Solum DIRIGIT.
 * Meta iterum non licet donec vocans solum dat */
vacuum
tormentum_metam_movere (
    Tormentum* t,
          f32  dx,
          f32  d_z);

/* solum sub meta praesenti: altitudo eius, et licetne ibi descendere
 * (gressibile aut aqua natabilis; non saxum, arbor, vacuum). Arcus
 * computatur; iactus_valet = licet et attingitur. Solum DIRIGIT */
vacuum
tormentum_solum_dare (
    Tormentum* t,
          f32  y,
          b32  licet);

/* metam confirmare: numeratio incipit. Redde: FALSUM si non DIRIGIT
 * aut iactus non valet */
b32
tormentum_confirmare (
    Tormentum* t);

/* dirigere aut numerare desinere, sine refectione. Redde: FALSUM si
 * nec DIRIGIT nec NUMERAT (volatus non abrumpitur) */
b32
tormentum_desinere (
    Tormentum* t);

/* volat et summum arcus iam praeteriit (descendit)? */
b32
tormentum_descendit (
    constans Tormentum* t);

/* volatum DESCENDENTEM abrumpere (persona ictu aeris exit): QUIES et
 * refectio ut post adventum. Redde: FALSUM si non volat aut adhuc
 * ascendit (nihil mutatur) */
b32
tormentum_abrumpere (
    Tormentum* t);

/* tempus promovere. Redde: TORMENTUM_EVENTUS_* */
s32
tormentum_gradi (
    Tormentum* t,
          f32  dt);

/* numerus numerationis pingendus (III, II, I); 0 extra NUMERAT */
s32
tormentum_numerus (
    constans Tormentum* t);

/* locus personae: in volatu in arcu, aliter origo. Extra DIRIGIT,
 * NUMERAT, VOLAT nihil scribit et FALSUM reddit */
b32
tormentum_locus (
    constans Tormentum* t,
                   f32* x,
                   f32* y,
                   f32* z);

#endif /* TORMENTUM_H */
