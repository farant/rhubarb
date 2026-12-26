/*
 * grex.h - GREGES: animalia mundi quae sua sponte vivunt (oves
 * primae). Simulatio PURA: fenestram, pictorem et terram nescit;
 * solum per tabulam gressus (mundus_solum.h) tangit, eadem regula
 * qua persona ambulat (clivus, gradus, truncus, saxum, aqua).
 *
 * GREX, non animal singulum: grex SEDEM habet (locum domus ex semine)
 * et CENTRUM quod lente vagatur; quodque animal metas suas circa
 * centrum eligit. Sic grex una videtur sine arithmetica gregum vera
 * (quae postea addi potest).
 *
 * SEDES ex semine: mundus in cellas sedium dividitur (mores.
 * spatium_sedis); cella quaeque gregem habet aut non, loco et numero
 * ex semine et cella sola. Vocans iudicat an locus aptus sit (campus,
 * non aqua, non rupes): GrexLocusAptus. Semen idem, greges eidem
 * eisdem locis. grex_curare greges circa punctum vivos tenet et
 * longinquos dimittit; grex dimissus et iterum visus DOMI renascitur
 * (quo vagatus sit non meminit).
 *
 * STATUS animalis:
 *   LATET     nondum in tabula gressus stat (extra fenestram aut loco
 *             non gressibili): non pingendum; locum quaerit
 *   STAT      quiescit
 *   PASCITUR  caput demissum
 *   AMBULAT   ad metam it
 *   BIBIT     ad aquam stat (grex sitiens litus proximum petit)
 *   FUGIT     currit a periculo (persona propius quam mores.metus);
 *             socii prope pavorem sentiunt et una fugiunt
 * Nocte (hora data) fere stant.
 *
 * Itinera non quaeruntur: animal recta it; impeditum metam novam
 * eligit (fugiens declinat).
 *
 * DETERMINATA: semen, vocatus et tempora eadem statum eundem dant.
 * Fila non adhibet. Omnia in piscina data vivunt.
 *
 * NONDUM: animalia inter greges non se vitant; persona per animal
 * transit (nullum obstaculum); memoria locorum trans dimissionem;
 * pastores; arithmetica gregum vera.
 */

#ifndef GREX_H
#define GREX_H

/* <aedilis corpus="lib/grex.c"/> */

#include "latina.h"
#include "piscina.h"
#include "mundus_solum.h"

#define GREX_GREGES_MAXIMI      XXXII
#define GREX_GREGIS_MAXIMA      XII    /* animalia in grege uno */
#define GREX_ANIMALIA_MAXIMA    (GREX_GREGES_MAXIMI * GREX_GREGIS_MAXIMA)
#define GREX_VOCES_MAXIMAE      VIII   /* voces nondum haustae */

nomen enumeratio {
    GREX_LATET = ZEPHYRUM,
    GREX_STAT,
    GREX_PASCITUR,
    GREX_AMBULAT,
    GREX_BIBIT,
    GREX_FUGIT
} GrexStatus;

nomen structura {
    f32 radius_corporis;    /* vestigium in tabula gressus */
    f32 celeritas_gressus;  /* unitates per secundam */
    f32 celeritas_cursus;
    f32 radius_gregis;      /* quam late circa centrum pascuntur */
    f32 metus;              /* periculum propius: fuga */
    f32 spatium_sedis;      /* latus cellae sedium */
    f32 frequentia;         /* pars cellarum quae gregem habent */
    i32 minima;             /* animalia in grege */
    i32 maxima;             /* non plus GREX_GREGIS_MAXIMA */
} GrexMores;

nomen structura {
           f32 x;
           f32 y;           /* solum sub pedibus; LATET: non valet */
           f32 z;
           f32 gyrus;       /* gradus circa axem erectum; 0: ad +z,
                             * XC: ad +x */
    GrexStatus status;
           f32 tempus;      /* secundae in statu hoc (pro cyclo) */
           i32 grex;        /* index gregis sui (sedes in copia) */
           i32 index;       /* index in grege suo: animal idem per
                             * vitam gregis */
} GrexAnimal;

/* vox animalis (balatus): ubi et cuius. Bibliotheca sonum nescit;
 * vocans vocem sonat */
nomen structura {
    f32 x;
    f32 y;
    f32 z;
    i32 grex;               /* ut GrexAnimal.grex */
    i32 index;              /* ut GrexAnimal.index */
    b32 pavida;             /* grex fugiens vocavit */
} GrexVox;

nomen structura Grex Grex;

/* VERUM si grex in (x, z) domum habere potest */
nomen b32 (*GrexLocusAptus) (
    vacuum* contextus,
       f32  x,
       f32  z);

/* mores ovium */
GrexMores
grex_mores_ovium (vacuum);

/*
 * grex_creare - copia gregum vacua
 *
 * @mores: NIHIL = ovium. Valores extra fines coguntur.
 *
 * Redde: NIHIL si piscina NIHIL aut memoria deficit
 */
Grex*
grex_creare (
               Piscina* piscina,
                   i32  semen,
    constans GrexMores* mores);

/*
 * grex_mores_ponere - mores copiae vivae mutare
 *
 * Mores vitae (corpus, celeritates, radius gregis, metus) animalia iam
 * viva gradu proximo tenent. Mores SEDIUM (spatium_sedis, frequentia,
 * minima, maxima) dicunt ubi et quot greges sint: si quis eorum
 * mutatur, greges omnes dimittuntur et grex_curare proxima eos ex
 * semine domi condit - ut copia semper ex semine et moribus sola
 * pendeat. Mores iidem: nihil fit.
 *
 * @mores: NIHIL = ovium. Valores extra fines coguntur
 */
vacuum
grex_mores_ponere (
                  Grex* g,
    constans GrexMores* mores);

/*
 * grex_curare - greges quorum sedes intra radium a (x, z) iacet
 * vivos facere, eos quorum sedes ultra radium * 1.25 iacet dimittere
 *
 * @aptus: NIHIL = omnis locus aptus
 *
 * Non in omni quadro vocanda (semel per secundam satis est).
 * Redde: numerus gregum vivorum
 */
i32
grex_curare (
              Grex* g,
               f32  x,
               f32  z,
               f32  radius,
    GrexLocusAptus  aptus,
            vacuum* contextus);

/*
 * grex_gradus - tempus promovere
 *
 * @solum:     tabula gressus; NIHIL: omnia latent
 * @secundae:  non plus 0.1 per vocatum adhibetur; non positivae:
 *             nihil fit
 * @periculum: VERUM si (periculum_x, periculum_z) valet (persona)
 * @hora:      0 .. XXIV; negativa: dies
 */
vacuum
grex_gradus (
                    Grex* g,
    constans MundusSolum* solum,
                     f32  secundae,
                     b32  periculum,
                     f32  periculum_x,
                     f32  periculum_z,
                     f32  hora);

/* animalia viva omnia (etiam latentia), ordine gregum; index valet
 * usque ad vocatum proximum grex_curare aut grex_gradus.
 * *numerus: quot; NIHIL si nulla */
constans GrexAnimal*
grex_animalia (
    constans Grex* g,
              i32* numerus);

/*
 * grex_voces_haurire - voces ex vocato ultimo ortas sumere
 *
 * Quisque grex vivus intervallis fortuitis vocat (GREX animal unum
 * non latens eligit): die rarius, nocte multo rarius, fugiens
 * saepius. Agmen GREX_VOCES_MAXIMAE tenet; ultra, voces novae
 * omittuntur. Sine tabula gressus nemo vocat.
 *
 * Redde: quot scriptae (non plus 'maxima'); reliquae in agmine manent
 */
i32
grex_voces_haurire (
       Grex* g,
    GrexVox* voces,
        i32  maxima);

/* greges vivi */
i32
grex_greges (
    constans Grex* g);

/* centrum gregis vivi 'index' (0 .. grex_greges - 1), et domus eius.
 * Quodvis exitus NIHIL esse potest. Redde: FALSUM si index pravus */
b32
grex_centrum (
    constans Grex* g,
              i32  index,
              f32* centrum_x,
              f32* centrum_z,
              f32* domus_x,
              f32* domus_z);

#endif /* GREX_H */
