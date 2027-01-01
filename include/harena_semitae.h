/* harena_semitae.h - VIA TRIPLEX: pars viae carri a tergo spectata,
 * ferris tribus parallelis
 *
 * Oculus post carrum se vertit; lusor inter tria ferra mutat, SAXA
 * transilit, sub TRABIBUS se demittit, PLAUSTRA onerata vitat (ea nec
 * transiliri nec subiri possunt). Deinde ferra coeunt et oculus a
 * latere redit.
 *
 *   x_initii   oculus se vertere incipit
 *   x_aperta   ferra tria iam distant; post hoc impedimentum primum
 *   x_clausa   ferra coire incipiunt; impedimenta iam nulla
 *   x_finis    oculus iterum a latere
 *
 * PARTES. Via ex partibus constat, quas semen miscet; inter eas quies:
 *   RECTAE    ordines impedimentorum, via recta
 *   FLEXAE    via tota ad latera flectitur, ordines pergunt
 *   FRACTAE   semita una aut duae desunt (HIATUS): in ea quae pergit
 *             standum est, aliter carrus cadit
 *   DIVISAE   semitae discedunt, sua quaeque via et celerius; electa
 *             mutari non potest. Quo plures glandes, eo plura
 *             impedimenta (HarenaDivisio.gravitas); deinde coeunt
 *
 * Regulae in VIA RECTA numerant: x per viam, z = semita * LATITUDO.
 * Quomodo via in mundo flectatur, harena_semitarum_locus solus novit:
 * eum pictura et locus lusoris legunt, regulae numquam.
 *
 * Post oculum versum lusor tempus habet: ante impedimentum primum
 * HARENA_SEMITAE_QUIES secundae sunt, et post ultimum via libera.
 *
 * Progressus et saltus aliunde veniunt (harena_carrus_campus.h): haec
 * bibliotheca solum latus, demissionem, tactus novit. Via per omnes
 * ORDINES scripta est; automaton eam sequitur, et vocans sic probat.
 */
#ifndef HARENA_SEMITAE_H
#define HARENA_SEMITAE_H

/* <aedilis corpus="lib/harena_semitae.c"/> */

#include "latina.h"
#include "sors.h"

#define HARENA_SEMITARUM            III
#define HARENA_SEMITAE_LATITUDO     2.3f    /* inter ferra vicina */
#define HARENA_SEMITAE_MODULUS      12.0f   /* x_clausa - x_aperta huius
                                             * multiplex est */
#define HARENA_SEMITAE_APERTURA     12.0f   /* dum ferra discedunt */
#define HARENA_SEMITAE_QUIES        1.5f
#define HARENA_SEMITAE_ORDINES      64u
#define HARENA_SEMITAE_IMPEDIMENTA  128u
#define HARENA_SEMITAE_GLANDES      54u
#define HARENA_SEMITAE_PARTES       6u
#define HARENA_SEMITAE_HIATUS       24u
#define HARENA_SEMITAE_FLEXUS       16u
#define HARENA_SEMITAE_NULLUM       0xFFFFFFFFu

/* mensurae impedimentorum, supra ferrum */
#define HARENA_SEMITAE_SAXI_ALTITUDO      0.75f
#define HARENA_SEMITAE_TRABIS_IMUM        1.3f
#define HARENA_SEMITAE_TRABIS_SUMMUM      2.4f
#define HARENA_SEMITAE_PLAUSTRI_ALTITUDO  2.6f
#define HARENA_SEMITAE_PLAUSTRI_DIMIDIUM  1.3f    /* per viam */

nomen enumeratio {
    HARENA_IMPEDIMENTUM_SAXUM = ZEPHYRUM,
    HARENA_IMPEDIMENTUM_TRABS,
    HARENA_IMPEDIMENTUM_PLAUSTRUM,
    HARENA_IMPEDIMENTORUM
} HarenaImpedimentumGenus;

nomen structura {
    HarenaImpedimentumGenus genus;
                        f32 x;          /* medium */
                        s32 semita;     /* -I, 0, I */
} HarenaImpedimentum;

nomen enumeratio {
    HARENA_ORDO_LIBER = ZEPHYRUM,       /* via ibi patet */
    HARENA_ORDO_SALIENDUM,
    HARENA_ORDO_SUBEUNDUM
} HarenaOrdoActio;

nomen enumeratio {
    HARENA_SEMITAE_RECTAE = ZEPHYRUM,
    HARENA_SEMITAE_FLEXAE,
    HARENA_SEMITAE_FRACTAE,
    HARENA_SEMITAE_DIVISAE,
    HARENA_SEMITARUM_GENERA
} HarenaSemitarumGenus;

/* ab x_initii quies incipit: huc redit qui in ea cecidit */
nomen structura {
    HarenaSemitarumGenus genus;
                     f32 x_initii;
                     f32 x_agendi;      /* hic pars ipsa incipit */
                     f32 x_finis;
} HarenaSemitarumPars;

nomen structura {
    s32 semita;
    f32 x_initii;
    f32 x_finis;
} HarenaHiatus;

/* via media ad x illud @z a recta distat; inter puncta leniter */
nomen structura {
    f32 x;
    f32 z;
} HarenaFlexus;

nomen structura {
    f32 x_initii;
    f32 x_finis;                  /* x_initii == x_finis: nulla est */
    f32 ramus;                    /* dum discedunt aut coeunt */
    i32 gravitas[HARENA_SEMITARUM];   /* I facilis .. III */
    f32 latus[HARENA_SEMITARUM];      /* quantum discedit */
    f32 unda[HARENA_SEMITARUM];       /* et serpit */
    f32 ascensus[HARENA_SEMITARUM];
} HarenaDivisio;

/* impedimenta eodem x; via probata per @semita ducit */
nomen structura {
                f32 x;
                s32 semita;
    HarenaOrdoActio actio;
                b32 eligendum;    /* ante divisionem: semita optionis */
} HarenaOrdo;

nomen structura {
    f32 x;
    f32 y;                    /* supra ferrum */
    f32 z;
} HarenaSemitaeGlans;

nomen structura {
                   f32 x_initii;
                   f32 x_aperta;
                   f32 x_clausa;
                   f32 x_finis;
                   f32 y;
                   f32 versio;          /* per quot unitates oculus se
                                         * vertit */
            HarenaOrdo ordines[HARENA_SEMITAE_ORDINES];
                   i32 ordinum;
    HarenaImpedimentum impedimenta[HARENA_SEMITAE_IMPEDIMENTA];
                   i32 impedimentorum;
    HarenaSemitaeGlans glandes[HARENA_SEMITAE_GLANDES];
                   i32 glandium;
   HarenaSemitarumPars partes[HARENA_SEMITAE_PARTES];
                   i32 partium;
          HarenaHiatus hiatus[HARENA_SEMITAE_HIATUS];
                   i32 hiatuum;
          HarenaFlexus flexus[HARENA_SEMITAE_FLEXUS];
                   i32 flexuum;
         HarenaDivisio divisio;
                   s32 optio;           /* automaton hanc eligit */
} HarenaSemitae;

/* locus viae in mundo */
nomen structura {
    f32 x;
    f32 y;                    /* additur altitudini ferri */
    f32 z;
    f32 directio;             /* angulus: positivus ad +z flectitur */
    f32 devexitas;            /* angulus: positivus latus +z deprimit */
} HarenaSemitaeLocus;

/* petitio lusoris hoc gradu */
nomen structura {
    s32 latus;                /* -I sinistrorsum, I dextrorsum */
    b32 saltus;
    b32 demittit;
} HarenaSemitaeMotus;

nomen structura {
    s32 semita;               /* petita */
    f32 latus;                /* -1 .. 1, ad semitam labitur */
    f32 z;
    i32 demissus;             /* gradus restantes; ZEPHYRUM: stat */
    s32 latus_prior;
    b32 demittit_prior;
    i32 suspensus;            /* gradus super hiatum */
} HarenaSemitaeCorpus;

/* @celeritas: per secundam, in ipsis semitis. @docet: ordines primi
 * singula docent (saxum, plaustrum, trabes) */
vacuum
harena_semitas_generare (
             Sors* sors,
              f32  x,
              f32  y,
              f32  celeritas,
              i32  difficultas,    /* 0 .. 12 */
              b32  docet,
    HarenaSemitae* semitae);

/* 0: ferrum unum; 1: tria */
f32
harena_semitarum_apertura (
    constans HarenaSemitae* semitae,
                       f32  x);

/* 0: a latere; 1: a tergo */
f32
harena_semitarum_conversio (
    constans HarenaSemitae* semitae,
                       f32  x);

/* 1: solita; in divisis crescit */
f32
harena_semitarum_impetus (
    constans HarenaSemitae* semitae,
                       f32  x);

/* semitae discesserunt: electa manet */
b32
harena_semitae_divisae (
    constans HarenaSemitae* semitae,
                       f32  x);

/* 0 .. 1: quantum nunc discedant */
f32
harena_semitarum_discessus (
    constans HarenaSemitae* semitae,
                       f32  x);

/* pars ad @x, aut NIHIL */
constans HarenaSemitarumPars*
harena_semitarum_pars (
    constans HarenaSemitae* semitae,
                       f32  x);

/* deestne semita ad @x? @margo: hiatus utrimque tanto longior */
b32
harena_semitam_deesse (
    constans HarenaSemitae* semitae,
                       s32  semita,
                       f32  x,
                       f32  margo);

/* @z: ut in HarenaSemitaeCorpus. @semitae NIHIL: via recta */
HarenaSemitaeLocus
harena_semitarum_locus (
    constans HarenaSemitae* semitae,
                       f32  x,
                       f32  z);

/* gradus unus. @semitae NIHIL: extra viam triplicem, in medium redit */
vacuum
harena_semitae_corpus_gradi (
         constans HarenaSemitae* semitae,
            HarenaSemitaeCorpus* corpus,
                            f32  x,
    constans HarenaSemitaeMotus* motus);

/* @y: rotae in mundo. @severum: impedimenta maiora, probationi. Redde
 * indicem aut HARENA_SEMITAE_NULLUM */
i32
harena_semitas_tangere (
          constans HarenaSemitae* semitae,
    constans HarenaSemitaeCorpus* corpus,
                             f32  x,
                             f32  y,
                             b32  severum);

/* post corpus_gradi: caditne carrus per hiatum? Paulum licet, et dum ad
 * semitam aliam labitur aut volat. @severum: probationi, nihil licet */
b32
harena_semitae_corpus_cadere (
    constans HarenaSemitae* semitae,
       HarenaSemitaeCorpus* corpus,
                       f32  x,
                       b32  in_ferro,
                       b32  severum);

/* viam scriptam sequitur, undecumque; in divisis semitam electam */
HarenaSemitaeMotus
harena_semitarum_automaton (
          constans HarenaSemitae* semitae,
    constans HarenaSemitaeCorpus* corpus,
                             f32  x,
                             f32  velocitas,
                             b32  in_ferro);

#endif /* HARENA_SEMITAE_H */
