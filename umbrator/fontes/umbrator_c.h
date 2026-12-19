/* umbrator_c.h - emissor C: caput et corpus plagulae generatae
 *
 * Ex opere (umbratores iudicati cum textu HLSL) plagulam C generat:
 *
 *   caput:  pro quoque trunco structura C eiusdem dispositionis
 *           (f4 -> f32 x[IV], m4 -> f32 x[XVI]); pro quoque umbratore
 *           nomina introituum, larvae truncorum, texturarum et
 *           captorum quos introitus (ipsi aut per vocationes)
 *           adhibent, et declaratio textus HLSL;
 *   corpus: textus HLSL et Metal ut constantes.
 *
 * NOMINA: structura trunci 'Umbrator' + nomen plagulae DECLARANTIS +
 * titulus trunci (communis.umbrator, truncus Quadrum ->
 * UmbratorCommunisQuadrum), ergo truncus plagulae communis semel
 * scribitur, quotquot umbratores eam includunt. Umbrator 'lucidus':
 * UMBRATOR_LUCIDUS_VERTEX, _PIXELUM, _TRUNCI, _TEXTURAE, _CAPTORES,
 * _HLSL, _METAL.
 */

#ifndef UMBRATOR_C_H
#define UMBRATOR_C_H

#include "latina.h"
#include "chorda.h"
#include "piscina.h"
#include "umbrator_iudex.h"

nomen structura {
           constans character* titulus;     /* [a-z0-9_]+ */
    constans UmbratorIudicium* iudicium;    /* sanum */
                       chorda  hlsl;
                       chorda  metal;
           constans character* vertex;      /* nomen introitus */
           constans character* pixelum;
} UmbratorOpus;

/* introitus nominatus dati gradus (UmbratorGradus); NIHIL = deest */
constans UmbratorFunctio*
umbrator_c_introitus (
    constans UmbratorIudicium* iudicium,
           constans character* titulus,
                          i32  gradus);

/* caput; 'titulus_plagulae' nomen plagulae capitis est
 * ("umbratores_generati.h"): custos inclusionis ex eo fit. mensura 0
 * = recusatum (opus pravum: titulus, iudicium non sanum, introitus
 * deest; aut memoria) */
chorda
umbrator_c_caput_scribere (
                  Piscina* piscina,
    constans UmbratorOpus* opera,
                      i32  numerus,
       constans character* titulus_plagulae);

/* corpus; 'titulus_capitis' in '#include' ponitur */
chorda
umbrator_c_corpus_scribere (
                  Piscina* piscina,
    constans UmbratorOpus* opera,
                      i32  numerus,
       constans character* titulus_plagulae,
       constans character* titulus_capitis);

#endif /* UMBRATOR_C_H */
