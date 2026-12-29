/* pugna_elementa.h - ELEMENTA in pugna: quid frigus, ignis, fulmen in
 * creaturis et in solo faciant, undecumque veniant
 *
 * Iactus, dolium, bestiola, gigas, cubiculum: quisque elementum eadem
 * via dat, et leges hic UNAE sunt. Fons damnum suum ipse dat; elementum
 * non laedit nisi per leges suas.
 *
 * ONUS. Quod tangitur onus elementi colligit, 0 .. 1, quod cum tempore
 * abit. FRIGUS: onus tardat; onus plenum RIGORE sistit; rigens ictu
 * quolibet FRANGITUR, plus laeditur, et vicinis onus dat (ergo catena).
 * Qui solutus est paulisper iterum rigere non potest.
 * IGNIS: onus plenum ACCENDIT; ardens per vices laeditur et vicinos
 * accendit; ubi ardens occidit, ignis in solo manet.
 * FULMEN: onus plenum statim feritur: e caelo in primum, inde in
 * proximos quosque, dum catena durat; tacti laeduntur et stupent.
 *
 * CONCURSUS elementorum (ludentes eas inveniant):
 *   rigens aut valde
 *   frigida + ignis      VAPOR: erumpit, omnes prope laedit et pellit
 *   ardens + frigus      EXSTINGUITUR
 *   ardens + fulmen      FLAGRAT: exploditur, vicinos accendit
 *   glacies + fulmen     CONDUCIT: omnes in eadem glacie feriuntur
 *   rigens + fulmen      frangitur, ut ictu quolibet
 *   glacies et ignis in solo: posterior priorem delet
 *
 * MACULA. Locus in solo qui onus lente dat, donec abit. Laminae eius
 * iacent solum ubi terra est et quo e medio sine muro pervenitur; onus
 * dat ubi lamina est, non alibi.
 *
 * FORMA elementi series numerorum est (pugna_elementa_forma): elementum
 * novum linea in tabula est, donec legem vere novam poscit.
 *
 * Creatura ALIENA (gigas) onus colligit sed nec tardatur nec riget:
 * vocans eius pugna_elementa_onus legat et faciat quod velit. Athletae
 * numquam tanguntur.
 *
 * NB: 'gelu' in pugna.h mora brevis ictus est, non frigus.
 *
 * Determinatum: + - * / et radix quadrata solae.
 *
 * USUS, gradu quoque:
 *   pugna_elementa_eventus_vacare(&e);
 *   pugna_gradi(...);
 *   qui explodit:  per tactos:
 *       pugna_elementa_tangere(&e, &pugna, PUGNA_ELEMENTUM_FRIGUS,
 *           index, vis);
 *       pugna_elementa_maculam_ponere(&e, &pugna,
 *           PUGNA_ELEMENTUM_FRIGUS, x, y, z, radius);
 *   pugna_elementa_gradi(&e, &pugna, &mores, PUGNA_DT);  post damna
 *       per (k = ZEPHYRUM; k < e.eventuum; k++) { e.eventus[k] ... }
 */
#ifndef PUGNA_ELEMENTA_H
#define PUGNA_ELEMENTA_H

/* <aedilis corpus="lib/pugna_elementa.c"/> */

#include "latina.h"
#include "pugna.h"
#include "pugna_mores.h"

#define PUGNA_ELEMENTA_MACULAE   XXXII
#define PUGNA_ELEMENTA_LAMINAE   XXIV      /* per maculam */
#define PUGNA_ELEMENTA_LAMINAE_LATUS 0.44f /* pars radii maculae */
#define PUGNA_ELEMENTA_EVENTUS   LXIV
#define PUGNA_ELEMENTA_CRESCIT   0.2f   /* secundae: macula, crusta */
#define PUGNA_ELEMENTA_ABIT      1.0f      /* macula in fine */

nomen enumeratio {
    PUGNA_ELEMENTUM_FRIGUS = ZEPHYRUM,
    PUGNA_ELEMENTUM_IGNIS,
    PUGNA_ELEMENTUM_FULMEN,
    PUGNA_ELEMENTA_GENERA
} PugnaElementum;

nomen structura {
    f32 amissio;                 /* oneris, per secundam */
    f32 tarditas;                /* pars celeritatis ablata, onere fere
                                  * pleno */
    f32 rigor;                   /* secundae status pleni: rigoris,
                                  * ardoris, stuporis */
    f32 immunitas;               /* secundae post statum plenum */
    s32 fracturae_damnum;        /* fractura; ignis: flagrat, vapor */
    f32 fracturae_impulsus;
    f32 contagii_radius;         /* fulmen: saltus catenae */
    f32 contagii_vis;            /* onus vicinis datum; ignis: per
                                  * secundam */
    f32 maculae_tempus;          /* secundae; 0: maculam non facit */
    f32 maculae_vis;             /* onus per secundam */
    s32 ictus_damnum;            /* ardens per vices; fulmine tactus */
    f32 ictus_mora;              /* secundae inter vices */
} PugnaElementumForma;

nomen structura {
    i32 id;                      /* creaturae; alia: ab initio */
    f32 onus[PUGNA_ELEMENTA_GENERA];
    f32 rigor;                   /* secundae residuae */
    f32 riguit;                  /* secundae ex quo riget */
    f32 immunis;
    s32 vita;                    /* cum rigere coepit */
    f32 ardor;                   /* secundae residuae */
    f32 ardens_x;                /* ubi novissime arsit: limax quae */
    f32 ardens_y;                /* partitur gradu proximo iam abest */
    f32 ardens_z;
    f32 ardoris_mora;            /* usque ad damnum proximum */
    f32 ustus;                   /* nondum iterum ardere potest */
    f32 stupor;
    f32 tactus;                  /* nondum iterum fulmine */
    b32 vapor;                   /* gradu proximo erumpit */
} PugnaElementaCorpus;

nomen structura {
               b32 adest;
    PugnaElementum genus;
               f32 x;
               f32 y;
               f32 z;
               f32 radius;
               f32 tempus;       /* aetas */
               i32 laminae;      /* bitum quaeque: in terra iacet */
} PugnaElementaMacula;

nomen enumeratio {
    PUGNA_ELEMENTA_EVENTUS_RIGET = ZEPHYRUM,
    PUGNA_ELEMENTA_EVENTUS_FRANGITUR,  /* vis: radius contagii */
    PUGNA_ELEMENTA_EVENTUS_SOLVITUR,   /* rigor sponte finitus */
    PUGNA_ELEMENTA_EVENTUS_MACULA,     /* vis: radius */
    PUGNA_ELEMENTA_EVENTUS_ACCENDITUR,
    PUGNA_ELEMENTA_EVENTUS_EXSTINGUITUR,
    PUGNA_ELEMENTA_EVENTUS_VAPOR,      /* vis: radius */
    PUGNA_ELEMENTA_EVENTUS_FULMEN,     /* ab (ab_x ..) ad (x ..) */
    PUGNA_ELEMENTA_EVENTUS_FLAGRAT,    /* vis: radius */
    PUGNA_ELEMENTA_EVENTUS_CONDUCIT,   /* glacies; semel per fulmen */
    PUGNA_ELEMENTA_EVENTUUM_GENERA
} PugnaElementaEventusGenus;

nomen structura {
    PugnaElementaEventusGenus genus;
               PugnaElementum elementum;
                          f32 x;
                          f32 y;
                          f32 z;
                          f32 vis;
                          f32 ab_x;    /* fulminis solius */
                          f32 ab_y;
                          f32 ab_z;
} PugnaElementaEventus;

nomen structura {
     PugnaElementaCorpus corpora[PUGNA_CREATURAE];    /* ut in pugna */
     PugnaElementaMacula maculae[PUGNA_ELEMENTA_MACULAE];
    PugnaElementaEventus eventus[PUGNA_ELEMENTA_EVENTUS]; /* gradus */
                     i32 eventuum;
} PugnaElementa;

constans PugnaElementumForma*
pugna_elementa_forma (
    PugnaElementum genus);

/* locus novus */
vacuum
pugna_elementa_incipere (
    PugnaElementa* e);

/* ante gradum: eventus priores delentur */
vacuum
pugna_elementa_eventus_vacare (
    PugnaElementa* e);

/* onus @vis creaturae additur (1: sola implet). FALSUM: non vivit aut
 * immunis est */
b32
pugna_elementa_tangere (
          PugnaElementa* e,
         constans Pugna* pugna,
         PugnaElementum  genus,
                    i32  index,
                    f32  vis);

/* macula in solo altitudinis @y. Prope maculam eandem: illa renovatur;
 * series plena: vetustissima cedit; contraria sub ea abit. FULMEN
 * maculam non facit: si in glaciem cadit, omnes in ea tangit */
vacuum
pugna_elementa_maculam_ponere (
          PugnaElementa* e,
         constans Pugna* pugna,
         PugnaElementum  genus,
                    f32  x,
                    f32  y,
                    f32  z,
                    f32  radius);

vacuum
pugna_elementa_gradi (
               PugnaElementa* e,
                       Pugna* pugna,
         constans PugnaMores* mores,
                         f32  dt);

/* 0 .. 1; mortuae et alienae idem collectum */
f32
pugna_elementa_onus (
    constans PugnaElementa* e,
            constans Pugna* pugna,
            PugnaElementum  genus,
                       i32  index);

b32
pugna_elementa_riget (
    constans PugnaElementa* e,
            constans Pugna* pugna,
                       i32  index);

b32
pugna_elementa_ardet (
    constans PugnaElementa* e,
            constans Pugna* pugna,
                       i32  index);

/* locus laminae @index in disco radii I; mensura eius 0 .. 1 */
vacuum
pugna_elementa_laminae_locus (
     i32  index,
     f32* x,
     f32* z,
     f32* mensura);

/* magnitudo maculae 0 .. 1: crescit, iacet, abit */
f32
pugna_elementa_maculae_pars (
    constans PugnaElementaMacula* macula);

/* status in numero uno: cursus iterum actus confertur */
i32
pugna_elementa_signatura (
    constans PugnaElementa* e);

#endif /* PUGNA_ELEMENTA_H */
