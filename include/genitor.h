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
 *
 * FAMILIA (granitum.h): copia parametrorum COMMUNIS quam plures
 * genitores legunt (superficies, saxum, rupes eiusdem petrae).
 * Genitor familiae parametra familiae PRIMA habet, deinde sua
 * propria: genitor_parametra_numerus et genitor_parametrum seriem
 * iunctam dant, et valores petitionis eodem ordine iacent. Familia
 * parametra in COETUS dividit (visus coetum unum monstrat), nomina
 * OPTIONUM parametris enumeratis dat, et valores DERIVATOS ex
 * liberis computat (monstrantur, non ponuntur).
 */

#ifndef GENITOR_H
#define GENITOR_H

/* <aedilis corpus="lib/genitor.c"/> */

#include "latina.h"
#include "piscina.h"
#include "statua.h"

#define GENITOR_PARAMETRA_MAXIMA  XLVIII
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

/* coetus: series continua parametrorum sub titulo uno */
nomen structura {
    constans character* titulus;   /* Anglice, pro visu */
                   i32  primum;    /* index parametri primi */
                   i32  numerus;
} GenitorCoetus;

/* parametrum ENUMERATUM: valor integer 0 .. numerus - I, cuique
 * nomen (minimum 0, maximum numerus - I, gradus I) */
nomen structura {
                             i32 parametrum;  /* index in familia */
    constans character* constans* tituli;      /* Anglice */
                             i32 numerus;
} GenitorOptiones;

#define GENITOR_DERIVATA_MAXIMA  XVI

/* valor derivatus: ex parametris liberis computatur. Cum optionibus
 * valor index nominis est; sine eis numerus (plerumque 0 .. 1) */
nomen structura {
              constans character* titulus;
              constans character* descriptio;  /* Anglice */
    constans character* constans* optiones;    /* aut NIHIL */
                             i32 optionum;
} GenitorDerivatum;

/* @valores: parametra familiae, iam coacta, ordine familiae.
 * @derivata: familia->derivatorum valores scribuntur */
nomen vacuum (*GenitorDerivare) (
    constans f32* valores,
             f32* derivata);

nomen structura {
             constans character* titulus;     /* "granitum" */
             constans character* descriptio;  /* Anglice */
     constans GenitorParametrum* parametra;
                            i32  parametrorum;
         constans GenitorCoetus* coetus;      /* parametra omnia
                                               * tegunt, ordine */
                            i32  coetuum;
       constans GenitorOptiones* optiones;    /* aut NIHIL */
                            i32  optionum;
      constans GenitorDerivatum* derivata;    /* aut NIHIL */
                            i32  derivatorum;
                GenitorDerivare  derivare;
} GenitorFamilia;

/* quod genitor accipit */
nomen structura {
    f32 valores[GENITOR_PARAMETRA_MAXIMA];  /* ordine parametrorum */
    i32 semen;                              /* 0 ..
                                             * GENITOR_SEMEN_MAXIMUM */
    f32 tempus_anni;                        /* [0, 4) */
    /* tabulae iam paratae (color, normales, physica): genitores
     * graniti eas sumunt nec novas generant. NIHIL: generant */
    constans Imago* texturae;
} GenitorPetitio;

/* petitio iam coacta (valores intra fines, tempus in [0, 4)) */
nomen Statua* (*GenitorFunctio) (
    constans GenitorPetitio* petitio,
                    Piscina* piscina);

nomen structura {
             constans character* titulus;     /* "betula" */
             constans character* descriptio;  /* Anglice */
     constans GenitorParametrum* parametra;   /* PROPRIA genitoris */
                            i32  parametrorum;
                 GenitorFunctio  functio;
        constans GenitorFamilia* familia;     /* aut NIHIL */
             constans character* coetus;      /* titulus coetus
                                               * propriorum; familia
                                               * sola */
                            b32 gressibilis; /* superficies summa
                                               * rei solum est: in ea
                                               * stari potest (saxum);
                                               * FALSUM: res discus
                                               * solidus (arbor) */
} Genitor;

/* parametra familiae et propria simul (0 si NIHIL) */
i32
genitor_parametra_numerus (
    constans Genitor* g);

/* parametrum seriei iunctae (familiae prima); extra fines NIHIL */
constans GenitorParametrum*
genitor_parametrum (
    constans Genitor* g,
                 i32  index);

/* coetus: familiae, deinde unus propriorum (si qua sunt). Genitor
 * sine familia: 0 */
i32
genitor_coetus_numerus (
    constans Genitor* g);

/* Redde: FALSUM si index extra fines aut argumenta NIHIL */
b32
genitor_coetum (
    constans Genitor* g,
                 i32  index,
       GenitorCoetus* exitus);

/* nomen optionis valoris dati si parametrum enumeratum est (valor
 * ad integrum proximum, intra optiones coactus); aliter NIHIL */
constans character*
genitor_optio (
    constans Genitor* g,
                 i32  parametrum,
                 f32  valor);

/*
 * genitor_derivata - valores derivatos familiae ex petitione
 * computare (parametra familiae prius coguntur)
 *
 * @derivata: non minus quam GENITOR_DERIVATA_MAXIMA
 *
 * Redde: numerus derivatorum; 0 si genitor sine familia aut familia
 * sine derivatis
 */
i32
genitor_derivata (
           constans Genitor* g,
    constans GenitorPetitio* petitio,
                        f32* derivata);

/* descriptio derivati; extra fines NIHIL */
constans GenitorDerivatum*
genitor_derivatum (
    constans Genitor* g,
                 i32  index);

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
