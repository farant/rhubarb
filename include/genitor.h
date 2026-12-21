/*
 * genitor.h - genitor: res ex parametris, semine et tempore anni
 *
 * GENITOR rem unius generis (betula, saxum) in codice gignit:
 *
 *     parametra + semen + tempus anni  ->  Statua
 *
 * Functio PURA: ingressus idem statuam eandem dat, octetum pro
 * octeto, in omni machina. Parametra ut DATA declarantur (titulus,
 * fines, valor ordinarius, gradus): visus unus communis ea monstrat
 * et mutat sine codice proprio cuiusque rei.
 *
 * TEMPUS ANNI ingressus OMNIS genitoris est, non parametrum rei:
 * configuratio electa (parametra et semen) tempus non tenet, et
 * mundus formas eius quattuor (ver, aestas, autumnus, hiems) petit.
 * Numerus in [0, 4): 0 ver, 1 aestas, 2 autumnus, 3 hiems; pars
 * fracta transitum ad tempus proximum dat (3.5: inter hiemem et
 * ver).
 *
 * Nihil de mundo, plagulis aut pictura scit.
 */

#ifndef GENITOR_H
#define GENITOR_H

/* <aedilis corpus="lib/genitor.c"/> */

#include "latina.h"
#include "piscina.h"
#include "statua.h"

#define GENITOR_PARAMETRA_MAXIMA  XXXII
#define GENITOR_SEMEN_MAXIMUM     1000000

#define GENITOR_VER       0.0f
#define GENITOR_AESTAS    1.0f
#define GENITOR_AUTUMNUS  2.0f
#define GENITOR_HIEMS     3.0f
#define GENITOR_ANNUS     4.0f

nomen structura {
    constans character* titulus;      /* "altitudo": clavis in
                                       * plagulis et iussis */
    constans character* descriptio;   /* Anglice, pro visu */
                   f32  minimum;
                   f32  maximum;
                   f32  initialis;
                   f32  gradus;       /* passus mutationis in visu;
                                       * 1.0 cum finibus integris:
                                       * genitor valorem rotundat */
} GenitorParametrum;

/* quod genitor accipit */
nomen structura {
    f32 valores[GENITOR_PARAMETRA_MAXIMA];  /* ordine parametrorum */
    i32 semen;                              /* 0 ..
                                             * GENITOR_SEMEN_MAXIMUM */
    f32 tempus_anni;                        /* [0, 4) */
} GenitorPetitio;

/* petitio iam coacta (valores intra fines, tempus in [0, 4)) */
nomen Statua* (*GenitorFunctio) (
    constans GenitorPetitio* petitio,
                    Piscina* piscina);

nomen structura {
             constans character* titulus;     /* "betula" */
             constans character* descriptio;  /* Anglice */
     constans GenitorParametrum* parametra;
                            i32  parametrorum;
                 GenitorFunctio  functio;
} Genitor;

/* valores ordinarii, semen 0, aestas. Argumentum NIHIL: nihil fit */
vacuum
genitor_petitio_ordinaria (
    constans Genitor* g,
      GenitorPetitio* petitio);

/* index parametri tituli dati, aut -I */
s32
genitor_parametrum_invenire (
       constans Genitor* g,
     constans character* titulus);

/*
 * genitor_valorem_ponere - valorem parametri ponere, intra fines
 * coactum (non numerus: valor ordinarius)
 *
 * Redde: FALSUM si argumenta NIHIL aut index extra fines
 */
b32
genitor_valorem_ponere (
    constans Genitor* g,
      GenitorPetitio* petitio,
                 s32  index,
                 f32  valor);

/* valorem gradibus datis (positivis aut negativis) mutare, intra
 * fines. Redde: ut genitor_valorem_ponere */
b32
genitor_valorem_gradi (
    constans Genitor* g,
      GenitorPetitio* petitio,
                 s32  index,
                 s32  gradus);

/* tempus anni in [0, 4) cogere (involvitur; non numerus: aestas) */
f32
genitor_tempus_cogere (
    f32 tempus_anni);

/*
 * genitor_gignere - rem gignere
 *
 * Petitio non mutatur: exemplar eius cogitur (valores intra fines,
 * semen intra fines, tempus involutum) et genitori datur.
 *
 * Redde: Statua finita, aut NIHIL si argumenta NIHIL, genitor sine
 * functione aut cum parametris nimis multis, aut genitor ipse
 * NIHIL reddit
 */
Statua*
genitor_gignere (
           constans Genitor* g,
    constans GenitorPetitio* petitio,
                    Piscina* piscina);

/*
 * PONDERA TEMPORUM: pro genitoribus qui inter quattuor formas
 * miscent. pondera[k] pondus temporis k (ver, aestas, autumnus,
 * hiems); summa I; duo proxima sola non nulla sunt.
 */
vacuum
genitor_temporum_pondera (
    f32 tempus_anni,
    f32 pondera[IV]);

#endif /* GENITOR_H */
