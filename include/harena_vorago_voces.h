/* harena_vorago_voces.h - VOCES CREATURARUM in solo voraginis: quid de
 * foramine dicant (sporae, gigas) aut cogitent (limaces)
 *
 * Spectat tantum: nihil in mundo mutat. Summum HARENA_VOCES simul.
 *
 * USUS:
 *   harena_voces_incipere(&voces, &memoria, semen);
 *   gradu quoque, post omnia: harena_voces_gradi(&voces, &visa);
 *   pictura: voces.singulae ubi adest
 *
 * Qui foramen iuxta creaturam quietum tenet, nec tangit, eam curiosam
 * facit: alia tunc dicit. Sententiae ipsae: harena_vorago_sermones.c;
 * memoria vocantis est et solum superat, ne mox eadem audiantur.
 *
 * COLLOQUIUM: bulla finita alter respondet, dum uterque stat.
 */
#ifndef HARENA_VORAGO_VOCES_H
#define HARENA_VORAGO_VOCES_H

/* <aedilis corpus="lib/harena_vorago_voces.c"/> */

#include "latina.h"
#include "gigantes.h"
#include "harena_vorago_scaena.h"
#include "pugna.h"
#include "sermones.h"
#include "sors.h"

#define HARENA_VOCES            III
#define HARENA_VOX_GIGANTIS     HARENA_VORAGO_RES

/* ordo gravitatis: posterior priorem interrumpit */
nomen enumeratio {
    HARENA_VOX_OTIUM = ZEPHYRUM,      /* foramen longe */
    HARENA_VOX_NOTAT,                 /* primum videt */
    HARENA_VOX_MANET,                 /* foramen iuxta quiescit */
    HARENA_VOX_CRESCIT,
    HARENA_VOX_RES,                   /* res devorata */
    HARENA_VOX_TIMET,                 /* fugit */
    HARENA_VOX_AMICUS,                /* creatura devorata */
    HARENA_VOX_CADIT,                 /* ipsa cadit */
    HARENA_VOX_CAUSAE
} HarenaVoxCausa;

nomen structura {
                    b32 adest;
                    b32 cogitat;      /* nubes, non sermo */
         HarenaVoxCausa causa;
                    i32 loquens;      /* index rei in scaena, aut
                                       * HARENA_VOX_GIGANTIS */
                    i32  gradus;       /* ex quo loquitur */
                    i32  duratio;
                    f32  x;            /* supra caput */
                    f32  y;
                    f32  z;
     constans character* textus;       /* '|' lineas dividit */
} HarenaVox;

/* sermo alternus: pars proxima cum bulla @sedes finitur */
nomen structura {
    constans Sermo* sermo;                /* NIHIL: nullus */
               i32  pars;                 /* proxima */
               i32  sedes;
               i32  loquentes[II];
    HarenaVoxCausa  causa;
} HarenaColloquium;

nomen structura {
    HarenaVox singulae[HARENA_VOCES];
          i32 silet[HARENA_VORAGO_RES];   /* gradus ante vocem novam */
          b32 notavit[HARENA_VORAGO_RES];
          b32 cecidit[HARENA_VORAGO_RES];
          i32 mora;                         /* omnium */
          i32 quies;                        /* foraminis, gradus */
          f32 foramen_x;
          f32 foramen_z;
          f32 radius_dictus;
          b32 pastum;                       /* iam aliquid edit */
          b32 gigas_notavit[GIGANTES_MAXIMI];
          b32 gigas_cecidit[GIGANTES_MAXIMI];
         HarenaColloquium  colloquium;
          SermonesMemoria* memoria;
                     Sors  sors;
} HarenaVoragoVoces;

/* quid hoc gradu acciderit */
nomen structura {
     constans HarenaVoragoScaena* scaena;    /* creaturarum */
              constans HarenaRes* devoratae; /* res quarum indices */
        constans HarenaDevoratio* devoratio;
                  constans Pugna* pugna;
               constans Gigantes* gigantes;  /* NIHIL: nullus */
                    constans b32* cadunt;    /* cuiusque eorum */
                             f32  gigas_altus;
                             f32  x;          /* foramen, mundi */
                             f32  z;
                             f32  radius;     /* ZEPHYRUM: clausum */
                             b32  in_solo;    /* FALSUM: in mensa */
                             i32  adsunt;     /* HARENA_QUANDO_* loci */
} HarenaVocesVisa;

vacuum
harena_voces_incipere (
    HarenaVoragoVoces* v,
      SermonesMemoria* memoria,
                  i64  semen);

vacuum
harena_voces_gradi (
           HarenaVoragoVoces* v,
    constans HarenaVocesVisa* visa);

#endif /* HARENA_VORAGO_VOCES_H */
