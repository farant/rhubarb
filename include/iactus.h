/* iactus.h - IACTUS: quid iactus unus faciat, et quomodo MODI eum
 * mutent. Numeri et regulae solae: nec pugna, nec pictura, nec tempus
 *
 * FORMA series numerorum est, unus per CAMPUM (quot simul volent, quam
 * late, quotiens resiliant ...). Modus series MUTATIONUM est: campus,
 * operatio, valor. Ergo modus novus linea in tabula est, non codex.
 *
 * ORDO NIHIL REFERT: primum omnes PONE, deinde ADDE, deinde MULTIPLICA,
 * quocumque ordine modi electi sint. Omnis electio modorum valet.
 *
 * Quae postea veniunt (elementa, arbor facultatum) campos et modos
 * addunt; iactus alius forma alia incipit.
 *
 * LEX MODORUM: modus quisque in ipso iactu VIDETUR; "+12% damni" modus
 * non est.
 *
 * USUS:
 *   IactusForma f = iactus_glandis();
 *   iactus_componere(&f, IACTUS_VEXILLUM(IACTUS_FINDE)
 *       | IACTUS_VEXILLUM(IACTUS_RESILI), &composita);
 *   per (k = ZEPHYRUM; k < iactus_numerus(&composita, IACTUS_QUOT); ..)
 */
#ifndef IACTUS_H
#define IACTUS_H

/* <aedilis corpus="lib/iactus.c"/> */

#include "latina.h"

/* directio petita pars portatae est (longitudo 0 .. 1); 0, 0: nihil
 * petitur, hostis proximus eligitur */
nomen structura {
    f32 x;
    f32 z;
    b32 iacit;                   /* bulla tenta */
} IactusVoluntas;

nomen enumeratio {
    IACTUS_QUOT = ZEPHYRUM,      /* quot simul volent */
    IACTUS_LATITUDO,             /* inter vicina: tangens anguli */
    IACTUS_CELERITAS,            /* plana, per secundam */
    IACTUS_GRAVITAS,
    IACTUS_PORTATA,
    IACTUS_CORPUS,               /* radius rei volantis */
    IACTUS_AREA,                 /* radius ubi rumpitur */
    IACTUS_DAMNUM,
    IACTUS_IMPULSUS,
    IACTUS_SALTUS,               /* quotiens resiliat */
    IACTUS_GERMEN,               /* supra 0: ubi cadit turris crescit;
                                  * turris ipsa uno minus portat */
    IACTUS_ONUS_FRIGORIS,        /* elementa: onus cuique tactae; */
    IACTUS_ONUS_IGNIS,           /* ordo ut in PugnaElementum */
    IACTUS_ONUS_FULMINIS,
    IACTUS_ORBIS,                /* supra 0: in omnes partes volant */
    IACTUS_INCREMENTUM,          /* pars qua quoque saltu crescit */
    IACTUS_REDITUS,              /* supra 0: in fine ad manum redit */
    IACTUS_SUBLATIO,             /* tactos sursum iacit, per secundam */
    IACTUS_VIGOR,                /* turris: quotiens celerius iaciat */
    IACTUS_MACULA_IGNIS,         /* pars areae addita */
    IACTUS_VESTIGIUM_FRIGORIS,   /* radius macularum quas volans */
    IACTUS_VESTIGIUM_IGNIS,      /* sub se relinquit; ordo ut onera */
    IACTUS_FULMEN_CADENS,        /* ubi cadit, proximum intra hoc */
    IACTUS_FULMEN_VOLANS,        /* volans proximum intra hoc ferit */
    IACTUS_CAMPI
} IactusCampus;

nomen structura {
    f32 campi[IACTUS_CAMPI];
} IactusForma;

/* tres ordines septem ramorum: modus eiusdem rami in ordine proximo
 * est modus + IACTUS_RAMI */
#define IACTUS_RAMI  VII

nomen enumeratio {
    IACTUS_FINDE = ZEPHYRUM,     /* Split */
    IACTUS_RESILI,               /* Bounce */
    IACTUS_AUGE,                 /* Big */
    IACTUS_GERMINA,              /* Sprout */
    IACTUS_FRIGIDA,              /* Frost */
    IACTUS_IGNEA,                /* Fire */
    IACTUS_FULGENS,              /* Electric */
    IACTUS_QUINQUE,              /* Five */
    IACTUS_CRESCE,               /* Snowball */
    IACTUS_TOLLE,                /* Launch */
    IACTUS_VIGE,                 /* Busy sprout */
    IACTUS_CONGELA,              /* Deep freeze */
    IACTUS_CONFLAGRA,            /* Wildfire */
    IACTUS_ATTRAHE,              /* Lightning rod */
    IACTUS_CIRCUMDA,             /* Ring */
    IACTUS_REDI,                 /* Boomerang */
    IACTUS_INGENS,               /* Giant */
    IACTUS_PROPAGA,              /* Garden */
    IACTUS_VIA_GLACIEI,          /* Ice trail */
    IACTUS_VIA_IGNIS,            /* Fire trail */
    IACTUS_PROCELLA,             /* Storm */
    IACTUS_MODI
} IactusModus;

#define IACTUS_VEXILLUM(modus)  ((i32)I << (i32)(modus))

/* glans simplex */
IactusForma
iactus_glandis (vacuum);

/* titulus Anglicus ("Split"); extra fines: "" */
constans character*
iactus_modi_titulus (
    IactusModus modus);

/* linea una Anglica: quid videatur */
constans character*
iactus_modi_descriptio (
    IactusModus modus);

/* @modi: vexilla IACTUS_VEXILLUM; ignota praetereuntur. @exitus idem
 * ac @forma licet */
vacuum
iactus_componere (
    constans IactusForma* forma,
                     i32  modi,
             IactusForma* exitus);

/* campus ut numerus integer, ad proximum; infra 0: 0 */
i32
iactus_numerus (
    constans IactusForma* forma,
            IactusCampus  campus);

/* directio (@x, @z) rei @index: vicinae aequaliter utrimque divisae,
 * aut (IACTUS_ORBIS) circum omnia; longitudine servata */
vacuum
iactus_directio (
    constans IactusForma* forma,
                     i32  index,
                     f32* x,
                     f32* z);

#endif /* IACTUS_H */
