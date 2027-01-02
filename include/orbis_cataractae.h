/*
 * orbis_cataractae.h - ubi flumen insulae per gradus schisti cadat
 *
 * orbis_insulae_loca.h loca cataractarum dicit, orbis_flumen.h puncta et
 * lapsus fluminis. Hic pars fluminis RECTA quaeritur quae petram
 * gradatam ferre possit: satis lata, sine lapsu nimis alto, cum lapsibus
 * saltem duobus. Ubi nulla talis est (fons tenuis, cursus flexus) locus
 * omittitur et flumen manet ut est.
 *
 * FLUMEN IPSUM NIHIL MUTATUR. Solum tantum sub petra paulum deprimitur,
 * ne per eam exstet, et sub labro ante petram descendit.
 *
 * Exemplum:
 *   OrbisCataractae* c = orbis_cataractas_eligere(p, flumina, loca, n);
 *   h -= orbis_cataractae_depressio(c, x, z, ripa.ripa);
 */

#ifndef ORBIS_CATARACTAE_H
#define ORBIS_CATARACTAE_H

/* <aedilis corpus="lib/orbis_cataractae.c"/> */

#include "latina.h"
#include "orbis_flumen.h"
#include "orbis_insulae_loca.h"
#include "piscina.h"

#define ORBIS_CATARACTAE_MAXIMAE  VIII
/* quanto solum sub petra infra alveum suum iaceat */
#define ORBIS_CATARACTAE_IMUM     1.0f
/* lapsus altior quam hic partem finit */
#define ORBIS_CATARACTAE_LAPSUS   8.0f

nomen structura {
    constans OrbisFluminisPunctum* puncta;  /* fluminis ipsius */
                              s32  numerus;
    f32 x;              /* mundi: punctum primum */
    f32 z;
    f32 cursus_x;       /* a primo ad ultimum, unitarius */
    f32 cursus_z;
    f32 longa;
    f32 dimidium;       /* maximum */
    s32 lapsuum;
    i32 semen;
} OrbisCataracta;

nomen structura {
    OrbisCataracta cataractae[ORBIS_CATARACTAE_MAXIMAE];
               s32 numerus;
} OrbisCataractae;

/* NIHIL si argumentum aut memoria deest. 'flumina' vivat */
OrbisCataractae*
orbis_cataractas_eligere (
                      Piscina* piscina,
        constans OrbisFlumina* flumina,
    constans OrbisInsulaLocus* loca,
                          s32  locorum);

/* punctum fluminis in axibus cataractae: secundum cursum et ad latus
 * (-cursus_z, cursus_x) */
vacuum
orbis_cataractae_axes (
    constans OrbisCataracta* c,
                        f32  x,
                        f32  z,
                        f32* secundum,
                        f32* latus);

/* quanto solum in (x, z) deprimatur, 0 extra cataractas. @ripa:
 * distantia a ripa (OrbisRipa.ripa) */
f32
orbis_cataractae_depressio (
    constans OrbisCataractae* c,
                         f32  x,
                         f32  z,
                         f32  ripa);

#endif /* ORBIS_CATARACTAE_H */
