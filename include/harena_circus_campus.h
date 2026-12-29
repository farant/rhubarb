/* harena_circus_campus.h - VIA CIRCI: curriculum soli hypogei ex
 * semine, cum laminis, saltibus, glandibus, limacibus
 *
 * Formae viae manu descriptae sunt (HARENA_CIRCI_FORMAE); semen
 * formam, speculum, mensuram et puncta paulum mutata eligit. Laminae,
 * saltus, glandes ex curvatura ipsa locantur: in rectis et in
 * interiore curvarum.
 */
#ifndef HARENA_CIRCUS_CAMPUS_H
#define HARENA_CIRCUS_CAMPUS_H

/* <aedilis corpus="lib/harena_circus_campus.c"/> */

#include "latina.h"
#include "curriculum.h"
#include "piscina.h"
#include "stereometria.h"

#define HARENA_CIRCI_FORMAE   III
#define HARENA_CIRCI_GLANDES  XL
#define HARENA_CIRCI_LIMACES  III
#define HARENA_CIRCI_SALTUS   II

/* limax trans viam it et redit */
nomen structura {
    f32 s;
    f32 amplitudo;
    f32 phasis;                       /* 0 .. 1 */
    f32 celeritas;                    /* cursus per secundam */
} HarenaCircusLimax;

nomen structura {
            Curriculum via;           /* linea initii ad s = 0 */
                   i32 forma;
    StereometriaVector glandes[HARENA_CIRCI_GLANDES];
                   i32 glandium;
     HarenaCircusLimax limaces[HARENA_CIRCI_LIMACES];
                   i32 limacum;
                   f32 saltus[HARENA_CIRCI_SALTUS];   /* labra */
                   i32 saltuum;
                   f32 imum;          /* y infima viae */
} HarenaCircusCampus;

/* @piscina tenet viam dum campus vivit. FALSUM: memoria deest */
b32
harena_circus_campum_generare (
    HarenaCircusCampus* c,
                   i64  semen,
                   s32  profunditas,
               Piscina* piscina);

/* limax @k tempore @t: locus in via et directio; latus dextrum
 * positivum */
vacuum
harena_circus_limacem_locare (
    constans HarenaCircusCampus* c,
                            i32  k,
                            f32  t,
             StereometriaVector* locus,
             StereometriaVector* ante,
                            f32* latus);

/* locus in charta parva: @u dextrorsum, @v deorsum, 0 .. 1 */
vacuum
harena_circi_chartam_legere (
    constans HarenaCircusCampus* c,
                            f32  x,
                            f32  z,
                            f32* u,
                            f32* v);

#endif /* HARENA_CIRCUS_CAMPUS_H */
