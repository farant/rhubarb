/*
 * mundus_oculus.h - mundus ex oculo libero: visus tertiae personae
 * (experimentum, Franus 2026-12-17: "more like spyro or normal 3rd
 * person game")
 *
 * Visus fixus (mundus_pictura.h) humum semel redigit et labitur.
 * Oculus liber id non potest: quadrum TOTUM pingitur - locus et
 * corpora in picturam unam perspectivam (statua_scaenam_pingere_oculo)
 * - et Atkinson semel per totam currit. Nihil inter quadra servatur.
 *
 * OCULUS post corpus stat: scopum (punctum in corpore) ex distantia
 * data spectat, gyro et inclinatione datis. Solum et res eum
 * impediunt (mundus_oculum_ponere).
 *
 * LUX in mundo fixa, eadem quam visus fixus habet
 * (statua_lux_mundi(MUNDUS_GYRUS, MUNDUS_INCLINATIO)): facies loci
 * claritatem suam tenent dum oculus vertitur.
 *
 * FINIS NOTUS: tabula gressus rem per collisorem suum solum novit;
 * arboris collisor capsa humilis est, ergo arbor inter oculum et
 * corpus stare potest (mundus_oculus.worklog.md).
 *
 * PARTES EXTRA VISUM loci praetereuntur (sphaerae partium semel
 * computatae, mundus_oculi_locus_creare); corpora semper tractantur.
 */

#ifndef MUNDUS_OCULUS_H
#define MUNDUS_OCULUS_H

/* <aedilis corpus="lib/mundus_oculus.c"/> */

#include "latina.h"
#include "piscina.h"
#include "statua.h"
#include "statua_pictura.h"
#include "mundus_solum.h"
#include "mundus.h"
#include "mundus_oculi_situs.h"
#include "mundus_pictura.h"

/* tectum picturae: nihil, locus, corpus k */
#define MUNDUS_OCULI_TECTUM_LOCI       I
#define MUNDUS_OCULI_TECTUM_CORPORIS   II   /* + index corporis */
/* corpora ultra hoc non pinguntur (tectum octetus est) */
#define MUNDUS_OCULI_CORPORA_MAXIMA    CCLIII

nomen structura MundusOculiLocus MundusOculiLocus;

/*
 * mundus_oculi_locus_creare - locum oculo libero parare: matrices
 * quietis et sphaerae partium, semel
 *
 * @locus:   statua finita; vivere debet dum fructus vivit
 * @piscina: fructus in ea
 *
 * Redde: NIHIL si argumenta NIHIL aut memoria deficit
 */
MundusOculiLocus*
mundus_oculi_locus_creare (
    constans Statua* locus,
            Piscina* piscina);

/*
 * mundus_oculi_locatas_parare - scaena extracta: locus et corpora ut
 * tabula locatarum (data plana) quam pictor quivis accipit - pictor
 * programmatus hic infra, machina graphica per statua_pictrix.
 *
 * locatae[0] locus est; deinde corpora ordine suo. Corpus cuius forma
 * extra fines est aut statuam non habet omittitur; corpora ultra
 * MUNDUS_OCULI_CORPORA_MAXIMA aut ultra capacitatem neque.
 *
 * @corpora: NIHIL licet; corpora[n] = index corporis locatae n (locus:
 *           -1). Capacitas eadem.
 * @piscina: matrices positurae corporum; vivant dum locatae pinguntur
 *
 * Redde: numerus locatarum; ZEPHYRUM si argumenta NIHIL, capacitas
 * ZEPHYRUM aut memoria deficit
 */
i32
mundus_oculi_locatas_parare (
    constans MundusOculiLocus* locus,
              constans Mundus* mundus,
         constans MundusForma* formae,
                          i32  formarum,
                 StatuaLocata* locatae,
                          i32  capacitas,
                          s32* corpora,
                      Piscina* piscina);

/*
 * mundus_oculi_scaenam_pingere - gradus primus quadri: locus et
 * corpora in picturam unam
 *
 * exitus->tectum: 0 nihil; MUNDUS_OCULI_TECTUM_LOCI locus;
 * MUNDUS_OCULI_TECTUM_CORPORIS + k corpus k. Corpus cuius forma extra
 * fines est aut statuam non habet non pingitur; corpora ultra
 * MUNDUS_OCULI_CORPORA_MAXIMA neque.
 *
 * Redde: FALSUM si argumenta NIHIL, oculus invalidus aut memoria
 * deficit
 */
b32
mundus_oculi_scaenam_pingere (
    constans MundusOculiLocus* locus,
              constans Mundus* mundus,
         constans MundusForma* formae,
                          i32  formarum,
        constans StatuaOculus* oculus,
                          i32  latitudo,
                          i32  altitudo,
          StatuaScaenaPictura* exitus,
                      Piscina* piscina);

/*
 * mundus_oculi_picturam_redigere - gradus alter: Atkinson semel per
 * picturam totam in palettam
 *
 * @fundus:  index scriptus ubi pictura nihil tegit
 * @indices: latitudo * altitudo picturae, a vocante praebiti
 *
 * Redde: FALSUM si argumenta NIHIL aut redactio deficit; pictura
 * vacua (latitudo aut altitudo 0): VERUM, nihil scribitur
 */
b32
mundus_oculi_picturam_redigere (
    constans StatuaScaenaPictura* pictura,
                    constans b32* activi,
                              i8  fundus,
                              i8* indices,
                         Piscina* piscina);

/* gradus ambo: quadrum totum in indices palettae */
b32
mundus_oculi_quadrum_pingere (
    constans MundusOculiLocus* locus,
              constans Mundus* mundus,
         constans MundusForma* formae,
                          i32  formarum,
        constans StatuaOculus* oculus,
                 constans b32* activi,
                           i8  fundus,
                          i32  latitudo,
                          i32  altitudo,
                           i8* indices,
                      Piscina* piscina);

#endif /* MUNDUS_OCULUS_H */
