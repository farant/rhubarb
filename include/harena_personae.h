/* harena_personae.h - PERSONAE SERVATAE harenae: loculi, quisque artes et
 * cursum suum habet
 *
 * Loculus primus est ipsum directorium harenae: qui ante hos loculos
 * ludebat, ibi artes et cursum iam habet, et nihil eius movetur. Ceteri
 * iuxta: <radix>/persona-2 ... persona-32. In quoque:
 *   persona.txt                          figura et nomen
 *   artes.txt arcus.txt ictus.txt experientia.txt    (artes.h)
 *   cursus.txt                           (harena_reditus.h)
 * Loculus primus sine persona.txt sed cum ceteris VETUS est: figura ex
 * cursu legitur, nomen deest donec homo dat.
 *
 * Nihil deletur: persona seposita in <radix>/seposita-N tota migrat.
 *
 * USUS:
 *   harena_personas_legere(&p, "build/harena", piscina);
 *   harena_personam_creare(&p, V, "Hazel", &locus, piscina);
 *   harena_personae_viae(p.radix, locus, &viae);
 */
#ifndef HARENA_PERSONAE_H
#define HARENA_PERSONAE_H

/* <aedilis corpus="lib/harena_personae.c"/> */

#include "latina.h"
#include "piscina.h"

#define HARENA_PERSONARUM_LOCULI   XXXII
#define HARENA_PERSONAE_VIA        C       /* octeti, fine incluso */
#define HARENA_PERSONAE_RADIX      LXIV
#define HARENA_PERSONAE_NOMEN      XXIV

nomen structura {
    character persona[HARENA_PERSONAE_VIA];
    character artes[HARENA_PERSONAE_VIA];
    character arcus[HARENA_PERSONAE_VIA];
    character ictus[HARENA_PERSONAE_VIA];
    character experientia[HARENA_PERSONAE_VIA];
    character cursus[HARENA_PERSONAE_VIA];
} HarenaPersonaeViae;

nomen structura {
          b32 adest;
          b32 vetus;                       /* persona.txt deest */
          i32 persona;                     /* personae_ludi.h */
    character titulus[HARENA_PERSONAE_NOMEN];   /* vacuus si vetus */
          s32 gradus;                      /* experientiae, ab I */
          s32 solum;                       /* cursus servati; 0: nullus */
          s32 nummi;                       /* in eo */
} HarenaPersonaServata;

nomen structura {
               character radix[HARENA_PERSONAE_RADIX];
    HarenaPersonaServata loculi[HARENA_PERSONARUM_LOCULI];
                     i32 numerus;          /* quot adsint */
                     i32 ultima;           /* loculus proxime lusus;
                                            * HARENA_PERSONARUM_LOCULI:
                                            * nullus */
} HarenaPersonae;

/* @locus 0: radix ipsa */
vacuum
harena_personae_viae (
    constans character* radix,
                   i32  locus,
    HarenaPersonaeViae* viae);

/* quid in disco sit. FALSUM: @radix nimis longa */
b32
harena_personas_legere (
        HarenaPersonae* p,
    constans character* radix,
               Piscina* piscina);

/* loculus vacuus primus; HARENA_PERSONARUM_LOCULI: pleni */
i32
harena_personarum_liber (
    constans HarenaPersonae* p);

/* in loculum vacuum primum. Reliquiae ibi inventae ante seponuntur, ne
 * nova artes alienas accipiat. FALSUM: pleni sunt aut scribi non potest */
b32
harena_personam_creare (
        HarenaPersonae* p,
                   i32  persona,
    constans character* titulus,
                   i32* locus,
               Piscina* piscina);

/* figura aut nomen mutatur; artes et cursus manent */
b32
harena_personam_nominare (
        HarenaPersonae* p,
                   i32  locus,
                   i32  persona,
    constans character* titulus,
               Piscina* piscina);

/* ex indice; plagulae in directorium novum migrant */
b32
harena_personam_seponere (
    HarenaPersonae* p,
               i32  locus,
           Piscina* piscina);

/* quae proxime lusa sit, in discum */
vacuum
harena_personam_ultimam_ponere (
    HarenaPersonae* p,
               i32  locus,
           Piscina* piscina);

/* plagula nova iuxta perficitur, deinde nominatur: interitus in medio
 * veterem integram relinquit */
b32
harena_plagulam_substituere (
    constans character* via,
    constans character* textus,
               Piscina* piscina);

#endif /* HARENA_PERSONAE_H */
