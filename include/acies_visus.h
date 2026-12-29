/* <aedilis corpus="lib/acies_visus.c"/> */
/* acies_visus.h - ACIES VISUS circa personam: quid acutum maneat et
 * quantum cetera hebetentur, in lucem pictricis scriptum
 *
 * Modus formam eligit, VIS quantum: I est exemplar parvum (zona
 * tenuis, hebetudo magna); quo minor, eo latior zona acuta, longior
 * transitus et minor hebetudo, ut foramen lentis clausum; ZEPHYRUM
 * nihil hebetat. Pictor ipse statua_pictrix est (acies.umbrator).
 *
 * SURSUM: oculus caelum spectans personam non iam videt; acies tunc
 * ad longinqua it, ne arbores et caelum hebescant.
 *
 * USUS:
 *   mores = acies_visus_mores_ordinarii();
 *   s.modus = ACIES_EXEMPLAR; s.vis = mores.vis;
 *   s.ad_personam = distantia; s.longe = 0; s.sursum = 0;
 *   acies_visus_in_lucem(&s, &lux);
 */

#ifndef ACIES_VISUS_H
#define ACIES_VISUS_H

#include "latina.h"
#include "statua_pictrix.h"

/* modi */
#define ACIES_NULLA          ZEPHYRUM
#define ACIES_PROFUNDA       I     /* procul hebes */
#define ACIES_FASCIA         II    /* fascia picturae ("tilt-shift") */
#define ACIES_EXEMPLAR       III   /* acies tenuis circa personam: ante
                                    * ET post eam hebes, ex
                                    * profunditate vera */
#define ACIES_MODI           IV

#define ACIES_VIS_PLENA      1.0f  /* exemplar parvum */
#define ACIES_VIS_MAXIMA     1.5f
#define ACIES_VIS_GRADUS     0.25f /* clavium passus */
#define ACIES_LONGE_FINIS    2000000.0f /* ultra caelum umbratoris */

/* sursum: inclinatio (deorsum positiva) ubi acies personam
 * relinquere incipit, et ubi tota ad longinqua it */
#define ACIES_SURSUM_INITIUM (-5.0f)
#define ACIES_SURSUM_FINIS   (-30.0f)

nomen structura {
    f32 vis;            /* 0 nulla .. I plena .. ACIES_VIS_MAXIMA */
} AciesVisusMores;

nomen structura {
    i32 modus;          /* ACIES_* */
    f32 vis;
    f32 ad_personam;    /* distantia ab oculo, > 0 */
    f32 longe;          /* 0 .. I: prospectus iussus (margines quoque
                         * obscurantur); in modo EXEMPLAR solum */
    f32 sursum;         /* 0 .. I: acies_visus_sursum; ibidem */
} AciesVisusStatus;

AciesVisusMores
acies_visus_mores_ordinarii (
    vacuum);

/* quantum oculus caelum spectet: 0 ad ACIES_SURSUM_INITIUM .. I ad
 * ACIES_SURSUM_FINEM, leniter */
f32
acies_visus_sursum (
    f32 inclinatio);

/* campos aciei (et in prospectu marginum_umbram) in @lux scribit.
 * Nihil scribit si modus NULLA est aut vis non positiva */
vacuum
acies_visus_in_lucem (
    constans AciesVisusStatus* status,
             StatuaPictrixLux* lux);

/* vis proxima in scala ACIES_VIS_GRADUS, supra (@plus) aut infra;
 * in [0, ACIES_VIS_MAXIMA] */
f32
acies_visus_vis_proxima (
    f32 vis,
    b32 plus);

#endif /* ACIES_VISUS_H */
