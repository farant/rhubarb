/*
 * ignis_area.h - AREA IGNIUM: demonstratio doliorum, sine pictura
 *
 * Area muris clausa: dolia (ignis.h), cistae, statuae stramineae, et
 * persona quae ambulat, dolia accendit, pellit, tollit, iacit. Persona
 * et stramineae corpora DUCTA sunt, et METAE vis (corpora_vis.h): ita
 * creaturae ludi, quae suo motore ambulant, vim sentiunt.
 *
 * Status ex voluntatibus solis pendet: eaedem eundem dant.
 */

#ifndef IGNIS_AREA_H
#define IGNIS_AREA_H

/* <aedilis corpus="lib/ignis_area.c"/> */

#include "latina.h"
#include "corpora.h"
#include "corpora_vis.h"
#include "ignis.h"
#include "piscina.h"
#include "stereometria.h"

#define IGNIS_AREAE_DOLIA        XVI
#define IGNIS_AREAE_CISTAE       XVIII
#define IGNIS_AREAE_MURI         V
#define IGNIS_AREAE_STRAMINEAE   VI
/* stramineae et persona */
#define IGNIS_AREAE_METAE        VII
#define IGNIS_AREAE_VITA         C
#define IGNIS_AREAE_TACTI        LXIV
#define IGNIS_AREAE_LATITUDO     9.0f     /* dimidia */
#define IGNIS_AREAE_PROFUNDITAS  6.0f
#define IGNIS_DOLII_RADIUS       0.3f
#define IGNIS_DOLII_ALTITUDO     0.9f
#define IGNIS_CISTAE_DIMIDIUM    0.3f
#define IGNIS_PERSONAE_RADIUS    0.3f
#define IGNIS_PERSONAE_ALTITUDO  1.8f

nomen structura {
    f32 x;
    f32 z;
    b32 accende;    /* dolium proximum */
    b32 manus;      /* tolle, aut iace quod tenetur */
} IgnisVoluntas;

nomen structura {
    CorporaManubrium corpus;
                 f32 x;
                 f32 z;
                 f32 vx;           /* pulsus residuus */
                 f32 vz;
                 s32 vita;         /* stramineae; <= 0 iacet */
                 i32 ictus;        /* gradus ictus ultimi */
} IgnisPersona;

nomen structura {
    StereometriaVector medium;
    StereometriaVector dimidium;
} IgnisMurus;

nomen structura {
       CorporaMundus* mundus;
          IgnisMores  mores;
               Ignis  dolia[IGNIS_AREAE_DOLIA];
    CorporaManubrium  cistae[IGNIS_AREAE_CISTAE];
          IgnisMurus  muri[IGNIS_AREAE_MURI];
        IgnisPersona  personae[IGNIS_AREAE_METAE];  /* ultima: lusor */
                 f32  visus_x;       /* quo lusor spectat */
                 f32  visus_z;
                 s32  tenetur;       /* dolium, -I: nullum */
                 i32  gradus;
                 i32  explosionum;   /* summa */
       IgnisExplosio  explosiones[IGNIS_AREAE_DOLIA];
                 i32  fulgores;      /* quot gradu ultimo */
    CorporaVisTactus  tacti[IGNIS_AREAE_TACTI];
} IgnisArea;

b32
ignis_aream_creare (
    IgnisArea* area,
      Piscina* piscina);

/* omnia ab initio */
b32
ignis_aream_incipere (
    IgnisArea* area);

vacuum
ignis_aream_gradi (
                 IgnisArea* area,
    constans IgnisVoluntas* voluntas);

/* dolium proximum intra manum; -I: nullum */
s32
ignis_areae_dolium_proximum (
    constans IgnisArea* area);

/* cursus scriptus picturis et probationi: accendit, pellit, iacit */
IgnisVoluntas
ignis_areae_dux (
    constans IgnisArea* area);

i32
ignis_areae_digestum (
    constans IgnisArea* area);

#endif /* IGNIS_AREA_H */
