/* heros_corpus.h - CORPUS: mensurae quibus animal a communi differt
 *
 * Partes omnes in corpore COMMUNI scribuntur (heros_articuli_locus:
 * coxa 1.20, umerus 2.36, collum 2.52). Corpus hoc puncta quaeque ad
 * animal suum trahit, articulo quoque suo modo:
 *
 *   caput     circa collum, aequaliter
 *   truncus   inter coxas et collum longitudine, umeris et coxis
 *             latitudine; infra coxas (vestis longa) cum cruribus
 *   bracchia  longitudine ab umero, crassitudine circa axem suum
 *   crura     longitudine inter talum et coxam, item
 *   manus, pes  aequaliter circa carpum, talum; planta in y 0 manet
 *   cauda     longitudine et crassitudine a radice sua
 *   instrumenta, sarcina  rigida: moventur, non mutantur
 *
 * Proportiones ordinariae corpus commune reddunt, octetum pro octeto.
 */
#ifndef HEROS_CORPUS_H
#define HEROS_CORPUS_H

/* <aedilis corpus="lib/heros_corpus.c"/> */

#include "latina.h"
#include "heros.h"
#include "statua.h"
#include "stereometria.h"

/* I = corpus commune */
nomen structura {
    f32 statura;           /* figura tota */
    f32 crura;             /* longitudo a talo ad coxam */
    f32 bracchia;          /* longitudo ab umero ad carpum */
    f32 truncus;           /* longitudo a coxa ad collum */
    f32 umeri;             /* latitudo */
    f32 coxae;             /* latitudo */
    f32 ambitus;           /* trunci crassitudo, utraque */
    f32 membra;            /* bracchiorum et crurum crassitudo */
    f32 caput;
    f32 manus;
    f32 pedes;
    f32 cauda;             /* longitudo */
    f32 caudae_ambitus;
} HerosProportiones;

nomen structura {
     HerosProportiones p;
                   b32 commune;      /* omnes I: nihil mutatur */
                   f32 scala;        /* unitas fabricae in Statua */
                   f32 talus_y;
                   f32 coxa_y;
                   f32 collum_y;
    StereometriaVector loci[HEROIS_ARTICULI];
} HerosCorpus;

#define HEROS_PROPORTIO_MINIMA  0.25f
#define HEROS_PROPORTIO_MAXIMA  4.0f

vacuum
heros_proportiones_ordinariae (
    HerosProportiones* p);

/* Redde: FALSUM si proportio extra fines est; corpus commune tunc */
b32
heros_corpus_computare (
                HerosCorpus* c,
 constans HerosProportiones* p);

/* punctum corporis communis, in spatio figurae stantis, ab @articulo
 * latum: ubi in hoc corpore sit */
StereometriaVector
heros_corpus_punctum (
    constans HerosCorpus* c,
                     s32  articulus,
      StereometriaVector  punctum);

/* idem ut IncolaDeformator (incola_fabrica.h): @ctx HerosCorpus */
StereometriaVector
heros_corpus_deformator (
        constans vacuum* ctx,
                    s32  articulus,
     StereometriaVector  punctum);

/* Corpus ex nodis figurae iam factae aut lectae. Loci articulorum
 * iidem sunt; crassitudines (ambitus, membra) ex ossibus non patent et
 * I manent. Redde: FALSUM si figura heros non est */
b32
heros_corpus_ex_statua (
         HerosCorpus* c,
     constans Statua* statua);

#endif /* HEROS_CORPUS_H */
