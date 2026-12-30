/*
 * tofus.h - familia tofi: copia parametrorum communis (genitor.h:
 * GenitorFamilia), strues eius et iuncturae rectae
 *
 * Tofus cinis igneus est qui in stratis crassis et fere iacentibus
 * induruit (documentum Frani "Tuff asset generation"). STRUES
 * (strues.h) formam regit, ut inclinatio schistum et spatia
 * iuncturarum granitum:
 *
 *     murus    stratum unum crassum: paries rectus, rimae paucae
 *     pileus   durum super molle: margo prominens, cavum sub eo
 *     gradus   dura et mollia alterna: paries, clivus, paries
 *
 * IUNCTURAE fere rectae per totum stratum durum currunt et in molli
 * moriuntur (3.3.3). Spatium earum (3.3.2) CONIECTURA est, non
 * mensura: ideo parametrum. Inaequales sunt: duae prope, deinde
 * spatium latum (10.2.3).
 *
 * Mensurae documenti in pedibus; hic in unitates mundi vertuntur.
 */

#ifndef TOFUS_H
#define TOFUS_H

/* <aedilis corpus="lib/tofus.c"/> */

#include "latina.h"
#include "genitor.h"
#include "strues.h"

#define TOFUS_PEDES_PER_UNITATEM  2.0f

/* parametra familiae, ordine tabulae */
#define TOFUS_STRUES           ZEPHYRUM  /* 3.4 */
#define TOFUS_SPATIUM          I         /* 3.3.2, pedes */
#define TOFUS_VARIATIO         II        /* 10.2.3 */
#define TOFUS_HIATUS           III       /* 6.2.5, pedes */
#define TOFUS_STRATA           IV        /* 3.1.1, gradus solum */
#define TOFUS_PARS_MOLLIS      V         /* 3.1.2 */
#define TOFUS_CAVUM            VI        /* 5.2.1, pedes */
#define TOFUS_LAMINAE          VII       /* 3.1.6 */
#define TOFUS_DURITIES         VIII      /* 3.1.3 */
#define TOFUS_DURITIES_MOLLIS  IX        /* 3.1.3 */
#define TOFUS_MUTATIO          X         /* 3.1.4 */
#define TOFUS_INCLINATIO       XI        /* 3.1.5, gradus */
#define TOFUS_TONUS            XII       /* canus */
#define TOFUS_COLOR            XIII      /* 2.3 */
#define TOFUS_PUMEX            XIV       /* 4.1 */
#define TOFUS_STRIAE           XV        /* 8.1.3 */
#define TOFUS_UMOR             XVI       /* 8.1.4 */
#define TOFUS_PARAMETRA        XVII

/* valores TOFUS_STRUES */
#define TOFUS_MURUS            ZEPHYRUM
#define TOFUS_PILEUS           I
#define TOFUS_GRADUS           II

/* valores TOFUS_COLOR */
#define TOFUS_COLOR_CANUS      ZEPHYRUM  /* forma sola, sine textura */
#define TOFUS_COLOR_AUREUS     I         /* Pitigliano */
#define TOFUS_COLOR_FLAVUS     II        /* Orvieto */
#define TOFUS_COLOR_RUBER      III       /* Orvieto */
#define TOFUS_COLOR_LACTEUS    IV        /* Cappadocia */
#define TOFUS_COLOR_CAERULEUS  V         /* Moat Range */
#define TOFUS_COLORES          VI

/* derivata */
#define TOFUS_DERIVATUM_DURI     ZEPHYRUM  /* 2.1: gradus duritiei */
#define TOFUS_DERIVATUM_MOLLIS   I
#define TOFUS_DERIVATA           II

externus constans GenitorFamilia TOFUS_FAMILIA;

nomen structura {
    f32 locus;       /* secundum murum, ad pedem frontis */
    f32 inclinatio;  /* motus per unitatem ascensus (3.3.1) */
    f32 obliquum;    /* motus per unitatem in petram */
    f32 hiatus;      /* latitudo in ore, unitates; 0 clausa */
} TofusIunctura;

/* pedes documenti in unitates mundi */
f32
tofus_unitates (
    f32 pedes);

/* color canus petrae ex TOFUS_TONUS: sRGB 0 .. 255. Argumenta NIHIL:
 * nihil fit */
vacuum
tofus_color (
    constans f32* valores,
             f32  color[III]);

/*
 * tofus_colorem_strati - color strati unius (2.3): sRGB 0 .. 255
 *
 * Strata vicina colore paulum, claritate clare differunt; durum
 * calidius et obscurius, molle pallidius. Ex INDICE strati, numquam
 * ex semine: stratum idem ubique colorem suum tenet (10.1.8).
 * TOFUS_COLOR_CANUS: tofus_color. Argumenta NIHIL: nihil fit
 */
vacuum
tofus_colorem_strati (
    constans f32* valores,
             s32  stratum,
             b32  durum,
             f32  color[III]);

/*
 * tofus_struem_parare - struem ex parametris familiae
 *
 * @altitudo: tota, unitates mundi
 *
 * Redde: FALSUM si argumenta NIHIL aut altitudo non positiva
 */
b32
tofus_struem_parare (
    constans f32* valores,
             f32  altitudo,
          Strues* strues);

/*
 * tofus_iuncturam_quaerere - iunctura recta 'index' strati duri
 *
 * @stratum: index strati. Quodque durum iuncturas SUAS habet, quia
 *     in molli moriuntur (3.3.3): supra et infra non congruunt
 *
 * Loci cum indice crescunt; ex ratione integra (fixus.h), ergo idem
 * campus omni rei quae hanc petram legit.
 *
 * Redde: FALSUM si argumenta NIHIL
 */
b32
tofus_iuncturam_quaerere (
     constans f32* valores,
              s32  stratum,
              s32  index,
    TofusIunctura* iunctura);

#endif /* TOFUS_H */
