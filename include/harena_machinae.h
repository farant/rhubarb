/* harena_machinae.h - MACHINAE SOLI: res in articulis pendentes
 *
 * VALVAE in ostiis communibus: binae, circa cardinem versae. Nemini
 * obstant: qui transit eas pellit, ictus eas iactat, vis dolii avellit.
 * Sponte se claudunt. Valva ictu iactata creaturam post se ferit.
 *
 * LUCERNAE a columnis pendent. Transeuntes eas movent; ictus primus
 * iactat, secundus (aut ictus catenae ultimus, aut glans, aut vis dolii)
 * catenam rumpit: lucerna eo volat quo percussa est, in solo frangitur,
 * circa se laedit, dolia accendit, ignem relinquit.
 *
 * Corpora in mundo doliorum (harena_dolia.h) habitant: muros eosdem
 * habent, et dolia valvaeque se pellunt. Athletae et creaturae ibi
 * capsulae DUCTAE sunt, solae quae prope machinam stant; a machinis non
 * moventur. Viae et collisiones ludi machinas nesciunt.
 *
 * Clausae et quietae nihil constant: mundus dormit.
 *
 * USUS, gradu quoque:
 *   harena_machinae_ante(machinae, partes, &h, &pugna);
 *   harena_hypogeum_gradi(...); glandes ...
 *   harena_machinae_post(machinae, partes, &h, &pugna, &mores,
 *       &incolarum, priores, missilia, leges);
 *   per (k = ZEPHYRUM; k < machinae->eventuum; k++) { ... }
 * Solum novum ipsae animadvertunt.
 */
#ifndef HARENA_MACHINAE_H
#define HARENA_MACHINAE_H

/* <aedilis corpus="lib/harena_machinae.c"/> */

#include "latina.h"
#include "corpora.h"
#include "corpora_articuli.h"
#include "harena_hypogeum.h"
#include "missilia.h"
#include "piscina.h"
#include "pugna.h"
#include "pugna_elementa.h"

#define HARENA_MACHINAE_VALVAE    28
#define HARENA_MACHINAE_LUCERNAE  XVI
#define HARENA_MACHINAE_DUCTA     18     /* athletae et creaturae prope */
#define HARENA_MACHINAE_EVENTUS   XXIV

/* mensurae: pictura easdem legit */
#define HARENA_VALVAE_LATITUDO    1.36f
#define HARENA_VALVAE_ALTITUDO    1.35f
#define HARENA_VALVAE_CRASSITUDO  0.1f
#define HARENA_LUCERNAE_CATENA    0.8f   /* ab unco ad medium */
#define HARENA_LUCERNAE_UNCUS     2.1f   /* altitudo */
#define HARENA_LUCERNAE_BRACHIUM  1.0f   /* a medio columnae */
#define HARENA_LUCERNAE_DIMIDIUM  0.2f

nomen enumeratio {
    HARENA_MACHINA_ABEST = ZEPHYRUM,
    HARENA_MACHINA_PENDET,               /* in articulo suo */
    HARENA_MACHINA_SOLUTA                /* avulsa, cadit aut iacet */
} HarenaMachinaeStatus;

nomen structura {
         HarenaMachinaeStatus status;
             CorporaManubrium corpus;
    CorporaArticulusManubrium articulus;
                          f32 cardo_x;
                          f32 cardo_z;
                          f32 ad_x;      /* a cardine, cum clausa est */
                          f32 ad_z;
                          s32 a;         /* cubicula utrimque */
                          s32 b;
                          b32 clausa;
                          i32 iactata;   /* gradus quibus adhuc ferit */
                 CorporaSitus prior;     /* gradu priore: pictori */
                 CorporaSitus situs;     /* medium */
} HarenaValva;

nomen structura {
         HarenaMachinaeStatus status;
             CorporaManubrium corpus;
    CorporaArticulusManubrium articulus;
                          f32 uncus_x;
                          f32 uncus_z;
                          f32 ad_x;      /* a columna ad uncum: I, -I */
                          s32 cubiculum;
                          b32 quieta;
                          i32 ictuum;
                          i32 mora;      /* gradus ex quo cadit */
                 CorporaSitus prior;
                 CorporaSitus situs;
} HarenaLucerna;

nomen enumeratio {
    HARENA_MACHINAE_VALVA_APERITUR = ZEPHYRUM,
    HARENA_MACHINAE_VALVA_ICITUR,
    HARENA_MACHINAE_VALVA_FERIT,         /* creaturam */
    HARENA_MACHINAE_VALVA_AVELLITUR,
    HARENA_MACHINAE_LUCERNA_ICITUR,
    HARENA_MACHINAE_LUCERNA_SOLVITUR,
    HARENA_MACHINAE_LUCERNA_FRANGITUR
} HarenaMachinaeEventusGenus;

nomen structura {
    HarenaMachinaeEventusGenus genus;
                           f32 x;
                           f32 y;
                           f32 z;
} HarenaMachinaeEventus;

nomen structura {
    CorporaManubrium corpus;
                 i32 persona;            /* I + athleta, aut
                                          * PUGNA_ATHLETAE + id; 0:
                                          * vacuum */
} HarenaMachinaeDuctum;

nomen structura {
              HarenaValva valvae[HARENA_MACHINAE_VALVAE];
                      i32 valvarum;
            HarenaLucerna lucernae[HARENA_MACHINAE_LUCERNAE];
                      i32 lucernarum;
     HarenaMachinaeDuctum ducta[HARENA_MACHINAE_DUCTA];
    HarenaMachinaeEventus eventus[HARENA_MACHINAE_EVENTUS];
                      i32 eventuum;      /* gradus huius */
                      i32 structa;       /* harena_dolia_structa */
                      s32 partes;        /* quibus structae sunt */
} HarenaMachinae;

/* NIHIL si memoria deficit */
HarenaMachinae*
harena_machinae_creare (
    Piscina* piscina);

/* ante harena_hypogeum_gradi. @partes: centesimae ostiorum quae valvas
 * habeant; 0: nec valvae nec lucernae */
vacuum
harena_machinae_ante (
             HarenaMachinae* m,
                        s32  partes,
    constans HarenaHypogeum* h,
             constans Pugna* pugna);

/* post glandes, ante elementa. @priores: athletae ante gradum.
 * @missilia, @elementa: NIHIL licet */
vacuum
harena_machinae_post (
             HarenaMachinae* m,
                        s32  partes,
             HarenaHypogeum* h,
                      Pugna* pugna,
        constans PugnaMores* mores,
     constans HypogeumMores* incolarum,
      constans PugnaAthleta* priores,
          constans Missilia* missilia,
              PugnaElementa* elementa);

/* FALSUM: solum mutatum est, status vetus: nihil pingendum */
b32
harena_machinae_praesentes (
    constans HarenaMachinae* m,
    constans HarenaHypogeum* h);

#endif /* HARENA_MACHINAE_H */
