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
#define HARENA_SEMITAE_ORDINES      24u
#define HARENA_SEMITAE_IMPEDIMENTA  72u
#define HARENA_SEMITAE_GLANDES      18u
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

/* impedimenta eodem x; via probata per @semita ducit */
nomen structura {
                f32 x;
                s32 semita;
    HarenaOrdoActio actio;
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
} HarenaSemitae;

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

/* viam scriptam sequitur, undecumque */
HarenaSemitaeMotus
harena_semitarum_automaton (
          constans HarenaSemitae* semitae,
    constans HarenaSemitaeCorpus* corpus,
                             f32  x,
                             f32  velocitas,
                             b32  in_ferro);

#endif /* HARENA_SEMITAE_H */
