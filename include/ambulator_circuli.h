/* <aedilis corpus="lib/ambulator_circuli.c"/> */
/* ambulator_circuli.h - circuli undae in ambulatore: ubi terra eos
 * patiatur, soni qui cum catena ascendunt, et TABULA super scaenam:
 * puncta seriei, et iuxta ea puncta optima quae vincenda sunt
 *
 * USUS:
 *   ambulator_circulos_initiare(&a, piscina, &regio);
 *   ambulator_circulos_sonare(&a, ambiens);            cum sono solum
 *   ambulator_circulos_machinae_ligare(&a, pictrix, via_fontis);
 *   gradu quoque post undam (et cum unda purgatur):
 *     fit = ambulator_circulos_curare(&a, &q);
 *     si (a.circuli.nota_mutata) servare
 *   quadro quoque: ambulator_circulos_locare(&a, index);
 *   super scaenam: ambulator_circulos_pingere(&a, &nota, x, y, l, h);
 *   ante pictricem clausam: ambulator_circulos_solvere(&a);
 */

#ifndef AMBULATOR_CIRCULI_H
#define AMBULATOR_CIRCULI_H

#include "latina.h"
#include "circuli_dux.h"
#include "circuli_nota.h"
#include "circuli_pictura.h"
#include "circuli_undae.h"
#include "imagines_schirmi.h"
#include "piscina.h"
#include "pictrix.h"
#include "sonus_brevis.h"
#include "terrenum.h"
#include "tituli_schirmi.h"

#define AMBULATOR_CIRCULORUM_VOCES     X     /* tonus per gradum */
#define AMBULATOR_CIRCULORUM_LITTERAE  LXIV

nomen structura {
    TitulusSchirmi titulus;
         character textus[AMBULATOR_CIRCULORUM_LITTERAE];
} AmbulatorCirculorumLinea;

nomen structura {
                CirculiUndae  circuli;
                  CirculiDux  dux;         /* -circuli II et III */
                         b32  ducit;
                         b32  vetiti;      /* -circuli 0 */
              CirculiPictura* pictura;     /* NIHIL: nihil pingitur */
      constans TerrenumRegio* regio;
                SonusAmbiens* ambiens;     /* NIHIL: silentium */
                 SonusBrevis  voces[AMBULATOR_CIRCULORUM_VOCES];
                 SonusBrevis  aurea;
                 SonusBrevis  victoria;
    /* tabula */
                     Pictrix* pictrix;     /* NIHIL: nulla */
                     Piscina* quadri;
             ImaginesSchirmi  imagines;
               TituliSchirmi  tituli;
    AmbulatorCirculorumLinea  puncta;
    AmbulatorCirculorumLinea  vis;         /* "x3" */
    AmbulatorCirculorumLinea  optima;
    AmbulatorCirculorumLinea  clamor;
                         f32  apparet;     /* 0..1 tabula tota */
                         f32  metae_vis;   /* 0..1 optima */
                         f32  ictus;       /* 1 -> 0 post circulum */
                         f32  triumphus;   /* secundae quae restant */
                         b32  fuit_record; /* series ultima vicit */
                         s32  metae_puncta;
} AmbulatorCirculi;

nomen structura {
       constans CirculiUndaeMores* mores;
               constans UndaLusor* unda;
             constans MundusLusor* lusor;
                      CirculiNota* nota;     /* personae: mutatur */
                              f32  secundae;
} AmbulatorCirculorumQuadrum;

/* FALSUM: pictura nulla (regulae tamen valent) */
b32
ambulator_circulos_initiare (
          AmbulatorCirculi* a,
                   Piscina* piscina,
    constans TerrenumRegio* regio);

vacuum
ambulator_circulos_sonare (
    AmbulatorCirculi* a,
        SonusAmbiens* ambiens);

/* tabula sine hoc non pingitur. FALSUM: fieri non potest */
b32
ambulator_circulos_machinae_ligare (
      AmbulatorCirculi* a,
               Piscina* piscina,
               Pictrix* pictrix,
    constans character* fons);

/* Redde: pingendum */
b32
ambulator_circulos_curare (
                         AmbulatorCirculi* a,
      constans AmbulatorCirculorumQuadrum* q);

/* si a.ducit: circulos per se petit (probationes, pelliculae). Ante
 * undam curatam */
vacuum
ambulator_circulos_ducere (
      AmbulatorCirculi* a,
    constans UndaLusor* unda,
           MundusLusor* lusor);

i32
ambulator_circulos_locare (
    constans AmbulatorCirculi* a,
                StatuaLocatae* index);

vacuum
ambulator_circulos_pingere (
    AmbulatorCirculi* a,
                 i32  x,
                 i32  y,
                 i32  latitudo,
                 i32  altitudo);

/* mundus alius: omnia statim abeunt */
vacuum
ambulator_circulos_purgare (
    AmbulatorCirculi* a);

/* post pictrix_restituere. FALSUM: tabula non iam pingitur */
b32
ambulator_circulos_restituere (
    AmbulatorCirculi* a);

vacuum
ambulator_circulos_solvere (
    AmbulatorCirculi* a);

#endif /* AMBULATOR_CIRCULI_H */
