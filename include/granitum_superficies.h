/*
 * granitum_superficies.h - superficies graniti ex parametris familiae
 * (project-specs/granitum-plan.md gradus II; granitum-spec.md
 * sectio 2)
 *
 * Tres imagines materiae (color, relevum, physica) ex corpore petrae
 * fiunt, ut strues stratorum (superficies.h):
 *
 *   MINERALIA  grana quarzi, orthoclasii, plagioclasii, obscurorum
 *              et micae secundum partes 2.1, colores 2.2, mensuram
 *              grani 2.3.1 et aequalitatem 2.3.2
 *   CRYSTALLI  crystalli magni orthoclasii in massa minore (2.3.3 ad
 *              2.3.5): tabulae cum gemino medio, aut rotundi cum ora
 *              pallida (2.3.6)
 *   TONUS      variatio lata claritatis
 *
 * MENSURA VERA: tegula tot pollices lata est quot petitio dicit, et
 * granum tot pixela quot mensura eius dat. Granum minus duobus
 * pixelis pingi non potest: tum grana duorum pixelorum fiunt et
 * DISCRIMEN colorum minuitur quantum grana vera minora sunt (multa
 * grana in pixelo uno ad colorem medium tendunt). Ita granitum
 * subtile ex propinquo paene aequale apparet, ut in rerum natura.
 *
 * REPETIT sine sutura. EADEM UBIQUE: ratio integra (fixus.h) post
 * introitum.
 */

#ifndef GRANITUM_SUPERFICIES_H
#define GRANITUM_SUPERFICIES_H

/* <aedilis corpus="lib/granitum_superficies.c"/> */

#include "latina.h"
#include "piscina.h"
#include "textura_genita.h"

#define GRANITUM_STRATUM_MINERALIA  I
#define GRANITUM_STRATUM_CRYSTALLI  II
#define GRANITUM_STRATUM_TONUS      IV
#define GRANITUM_STRATA_OMNIA       VII

#define GRANITUM_SUPERFICIES_LATUS   DXII
/* pollices per tegulam: IV pedes, II unitates mundi */
#define GRANITUM_SUPERFICIES_TEGULA  48.0f

nomen structura {
    constans f32* valores;  /* copia familiae: GRANITUM_PARAMETRA
                             * numeri (extra fines coguntur) */
             i32 semen;
             i32 latus;    /* potentia binarii, XVI .. DXII */
             f32 tegula;   /* pollices per latus tegulae; cogitur
                             * in VI .. CDLXXX */
             i32 strata;   /* GRANITUM_STRATUM_* coniuncta; strata
                             * omissa non pinguntur (ad spectandum
                             * et probandum) */
} GranitumSuperficiesPetitio;

/* petitio ordinaria: latus et tegula ordinaria, semen 0, strata
 * omnia. Petitio NIHIL: nihil fit */
vacuum
granitum_superficies_ordinaria (
                  constans f32* valores,
    GranitumSuperficiesPetitio* petitio);

/*
 * granitum_superficies_grana - quot grana per latus tegulae pingantur
 * et quantum discrimen colorum maneat
 *
 * @discrimen: 1 si grana vera pingi possunt; minus si minora sunt
 *     quam duo pixela (grana picta per grana vera). Potest NIHIL
 *
 * Redde: grana per latus (II .. latus / II); ZEPHYRUM si petitio aut
 * valores NIHIL aut latus pravum
 */
i32
granitum_superficies_grana (
    constans GranitumSuperficiesPetitio* petitio,
                                    f32* discrimen);

/*
 * granitum_superficies_generare - tres imagines in piscina facere
 *
 * Redde: FALSUM si argumentum aut valores NIHIL, latus non potentia
 * binarii intra fines, aut memoria deficit
 */
b32
granitum_superficies_generare (
    constans GranitumSuperficiesPetitio* petitio,
                                Piscina* piscina,
                          TexturaGenita* exitus);

#endif /* GRANITUM_SUPERFICIES_H */
