/* ictus.h - ICTUS: modi viginti unus qui ictus comminus mutant. Tituli
 * soli; quid faciant pugna_ictus.h agit
 *
 * RAMI septem, in quoque ordines tres, ut in glande et arcu
 * (IACTUS_RAMI, artes.h): nodus superior est nodus + IACTUS_RAMI. Rami
 * quattuor ictuum proprii sunt, tres elementa.
 *
 * LEX MODORUM: modus quisque in ipso ictu VIDETUR.
 */
#ifndef ICTUS_H
#define ICTUS_H

/* <aedilis corpus="lib/ictus.c"/> */

#include "latina.h"

nomen enumeratio {
    ICTUS_PORRIGE = ZEPHYRUM,    /* Long swing */
    ICTUS_PANDE,                 /* Wide swing */
    ICTUS_ADDE,                  /* One more */
    ICTUS_TOLLE,                 /* Uppercut */
    ICTUS_FRIGIDUS,              /* Frost */
    ICTUS_IGNEUS,                /* Fire */
    ICTUS_FULGENS,               /* Electric */
    ICTUS_FALX,                  /* Flying blade */
    ICTUS_ORBIS,                 /* Full circle */
    ICTUS_CREBER,                /* Flurry */
    ICTUS_QUATE,                 /* Big slam */
    ICTUS_GLACIES,               /* Ice patch */
    ICTUS_VIA_IGNIS,             /* Fire line */
    ICTUS_FULMEN,                /* Lightning finish */
    ICTUS_FALCES,                /* Blade storm */
    ICTUS_TURBO,                 /* Whirlwind */
    ICTUS_PERPETUUS,             /* Endless combo */
    ICTUS_TREMOR,                /* Quake */
    ICTUS_ANULUS,                /* Frost ring */
    ICTUS_FUGA_IGNEA,            /* Blazing dash */
    ICTUS_TONITRUS,              /* Thunder slam */
    ICTUS_MODI
} IctusModus;

/* titulus Anglicus ("Uppercut"); extra fines: "" */
constans character*
ictus_modi_titulus (
    IctusModus modus);

/* "Uppercut: ..." */
constans character*
ictus_modi_descriptio (
    IctusModus modus);

#endif /* ICTUS_H */
