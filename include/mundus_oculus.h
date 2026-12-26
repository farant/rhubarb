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
#include "mundus_pictura.h"

/* situs ordinarius */
#define MUNDUS_OCULI_CAMPUS            55.0f
#define MUNDUS_OCULI_DISTANTIA         7.0f
#define MUNDUS_OCULI_INCLINATIO        18.0f
#define MUNDUS_OCULI_PROPE             0.2f
/* fines inclinationis (gradus) */
#define MUNDUS_OCULI_INCLINATIO_MAXIMA 80.0f
/* scopus: haec pars altitudinis corporis supra pedes */
#define MUNDUS_OCULI_SCOPUS            0.75f
/* oculus tantum supra superficiem cellae suae manet */
#define MUNDUS_OCULI_SUPRA_SOLUM       0.5f
/* propius scopo oculus non trahitur: tunc tollitur */
#define MUNDUS_OCULI_DISTANTIA_MINIMA  2.0f
/* gradus quo linea a scopo ad oculum probatur (unitates) */
#define MUNDUS_OCULI_GRADUS            0.25f
/* bisectiones inter punctum liberum ultimum et impeditum primum:
 * distantia libera ad GRADUS / 2 ^ VI (4 mm) exacta */
#define MUNDUS_OCULI_BISECTIONES       VI
/* tempus (secundae) quo oculus post impedimentum sublatum foras
 * redit (constans lenitionis exponentialis) */
#define MUNDUS_OCULI_REDITUS           0.35f

/* tectum picturae: nihil, locus, corpus k */
#define MUNDUS_OCULI_TECTUM_LOCI       I
#define MUNDUS_OCULI_TECTUM_CORPORIS   II   /* + index corporis */
/* corpora ultra hoc non pinguntur (tectum octetus est) */
#define MUNDUS_OCULI_CORPORA_MAXIMA    CCLIII

nomen structura {
    f32 gyrus;        /* quo oculus spectat: 0 = ad -z, XC = ad +x */
    f32 inclinatio;   /* positiva deorsum; ad +- MAXIMAM cogitur */
    f32 distantia;    /* a scopo, > 0 */
    f32 campus;       /* angulus verticalis totus (gradus) */
} MundusOculiSitus;

/* situs ordinarius gyro dato */
MundusOculiSitus
mundus_oculi_situs (
    f32 gyrus);

/* gyrus oculi qui POST corpus stat cuius facies data est (0 = +z,
 * crescit versus +x): oculus quo corpus spectat spectat */
f32
mundus_oculi_gyrus_post (
    f32 facies);

/*
 * mundus_oculum_ponere - oculum post corpus 'sequens' ponere
 *
 * Scopus: (x, y + altitudo * MUNDUS_OCULI_SCOPUS, z) corporis. Oculus
 * in scopus - axis * distantia stat, nisi impeditur: linea a scopo
 * retro gradibus probatur, et punctum impeditum est quod minus quam
 * MUNDUS_OCULI_SUPRA_SOLUM supra superficiem cellae suae iacet
 * (mundus_solum_summum: solum, aqua, solidum; extra locum nihil
 * impedit). Oculus in puncto libero ultimo ante impedimentum primum
 * sistit (mundus_oculi_distantia_libera: locus impedimenti per
 * bisectionem quaeritur, ne oculus gradatim saliat). Si id propius quam MUNDUS_OCULI_DISTANTIA_MINIMA est, oculus
 * ad distantiam minimam manet et SUPRA superficiem tollitur;
 * inclinatio tunc ad scopum denuo dirigitur (ad MAXIMAM coacta).
 *
 * @altitudo: altitudo corporis (MundusForma.altitudo)
 * @oculus:   scribitur: locus, gyrus, inclinatio, campus, prope
 *            MUNDUS_OCULI_PROPE, illuminatus, lux mundi visus fixi
 *
 * Redde: FALSUM (nihil scribitur) si argumenta NIHIL, sequens extra
 * fines, aut distantia non positiva
 */
b32
mundus_oculum_ponere (
              constans Mundus* mundus,
                          i32  sequens,
                          f32  altitudo,
    constans MundusOculiSitus* situs,
                 StatuaOculus* oculus);

/*
 * mundus_oculi_distantia_libera - quam longe a scopo oculus liber est
 *
 * Linea eadem ac mundus_oculum_ponere: a scopo retro gradibus
 * MUNDUS_OCULI_GRADUS probatur ad impedimentum primum, deinde locus
 * eius MUNDUS_OCULI_BISECTIONES bisectionibus quaeritur. Fructus est
 * punctum LIBERUM (numquam impeditum), in [0, situs->distantia].
 *
 * Redde: 0 si argumenta NIHIL, sequens extra fines aut distantia non
 * positiva; situs->distantia si nihil impedit
 */
f32
mundus_oculi_distantia_libera (
              constans Mundus* mundus,
                          i32  sequens,
                          f32  altitudo,
    constans MundusOculiSitus* situs);

/*
 * mundus_oculi_distantiam_lenire - distantia oculi per tempus lenita
 *
 * Impedimentum oculum STATIM intro trahit (numquam in mole stat);
 * sublato impedimento oculus LENITER foras redit, constante
 * MUNDUS_OCULI_REDITUS. Vocans 'praesens' inter quadra servat et
 * fructum ut situs->distantia in mundus_oculum_ponere tradit.
 *
 * @praesens: distantia quadri prioris
 * @libera:   mundus_oculi_distantia_libera ad distantiam PLENAM
 * @secundae: tempus ab ultimo quadro; non positivum: nihil redit
 *
 * Redde: libera si libera <= praesens; aliter inter praesens et
 * libera
 */
f32
mundus_oculi_distantiam_lenire (
    f32 praesens,
    f32 libera,
    f32 secundae);

/*
 * mundus_oculum_in_punctum - oculum ad punctum datum dirigere, sine
 * corpore et sine impedimentis (visus altus: tormentum dirigens)
 *
 * Oculus in scopus - axis * distantia stat; inclinatio ad
 * +- MUNDUS_OCULI_INCLINATIO_MAXIMAM cogitur. Cetera ut
 * mundus_oculum_ponere.
 *
 * Redde: FALSUM (nihil scribitur) si argumenta NIHIL aut distantia
 * non positiva
 */
b32
mundus_oculum_in_punctum (
           StereometriaVector  scopus,
    constans MundusOculiSitus* situs,
                 StatuaOculus* oculus);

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
