/* ambulator_campana.h - CAMPANAE OPPIDI in ambulatore: horas ad
 * horologium ludi pulsant, ex campanili ipso audiuntur
 *
 * Duae: maior horas, minor preces (campana_horae.h). Quisque ictus
 * tabulae duae sunt, GRAVIS et ACUTA: utrique lucrum suum ex
 * distantia ponitur dum sonat. Procul ergo surdior est, et qui
 * appropinquat eam clarescere audit.
 *
 * Oppidum nescit: vocans dicit ubi pendeant.
 *
 * USUS:
 *   ambulator_campanam_incipere(&a, piscina);
 *   ambulator_campanam_sonare(&a, &ambiens);        (si sonus est)
 *   ambulator_campanam_suspendere(&a, 0, x, y, z, d_x, d_z, latitudo);
 *   quoque quadro:
 *     ambulator_campanam_gradui(&a, &mores, &auditor, hora,
 *         secundae_diei, dt);
 *     ambulator_campanam_locare(&a, index);
 */
#ifndef AMBULATOR_CAMPANA_H
#define AMBULATOR_CAMPANA_H

/* <aedilis corpus="lib/ambulator_campana.c"/> */

#include "latina.h"
#include "campana_horae.h"
#include "campana_liber.h"
#include "campana_statua.h"
#include "constitutio.h"
#include "mixtura.h"
#include "piscina.h"
#include "sonus_ambiens.h"
#include "statua_locatae.h"

#define AMBULATOR_CAMPANAE        II
#define AMBULATOR_CAMPANAE_VOCES  XVI

nomen structura {
    CampanaHoraeMores horae;
                  f32 vox;         /* 0 tacent .. I */
                  f32 procul;      /* unitates: ultra has non auditur */
                  f32 aer;         /* quam cito acuta procul pereant */
} AmbulatorCampanaMores;

nomen structura {
    f32 x;
    f32 z;
    f32 ante_x;                    /* quo spectat, longitudo I */
    f32 ante_z;
} AmbulatorCampanaAuditor;

nomen structura {
              b32 pendet;
              f32 x;
              f32 y;
              f32 z;
              f32 d_x;
              f32 d_z;
    CampanaStatua statua;
              f32 oscillatio;      /* radiani */
              f32 celeritas;
} AmbulatorCampanaSedes;

nomen structura {
    f32* exempla;                  /* NIHIL: tacet */
    i32  longitudo;
} AmbulatorCampanaTabula;

/* ictus adhuc sonans, fascia una */
nomen structura {
    MixturaAnsa ansa;
            i32 campana;
            b32 acuta;
            f32 vis;
} AmbulatorCampanaVox;

nomen structura {
                       b32  valet;
                   Piscina* piscina;
              CampanaLiber* liber;
     AmbulatorCampanaSedes  sedes[AMBULATOR_CAMPANAE];
    AmbulatorCampanaTabula  tabulae[AMBULATOR_CAMPANAE][II];
       AmbulatorCampanaVox  voces[AMBULATOR_CAMPANAE_VOCES];
                       i32  vocum_ordo;
                       f32  vocum_mora;
              CampanaHorae  horae;
              SonusAmbiens* ambiens;
                       i32  ictus;          /* census: pulsati */
                       i32  auditi;
} AmbulatorCampana;

AmbulatorCampanaMores
ambulator_campanae_mores_ordinarii (vacuum);

/* modulum "campana" instituere et @mores (ordinarios) ligare */
b32
ambulator_campanae_constitutio_instituere (
              Constitutio* tabula,
    AmbulatorCampanaMores* mores,
         ConstitutioCausa* causa);

/* FALSUM: liber infixus aut memoria deest, campanae nullae */
b32
ambulator_campanam_incipere (
    AmbulatorCampana* a,
             Piscina* piscina);

/* tabulas ictuum reddere (decimae secundae paucae: ante ludum) */
vacuum
ambulator_campanam_sonare (
    AmbulatorCampana* a,
        SonusAmbiens* ambiens);

/* campanam @index in fornice suspendere: medium summi eius, axis
 * iugi, latitudo. FALSUM: index aut memoria */
b32
ambulator_campanam_suspendere (
    AmbulatorCampana* a,
                 i32  index,
                 f32  x,
                 f32  y,
                 f32  z,
                 f32  d_x,
                 f32  d_z,
                 f32  latitudo);

/* lucra fasciarum ex distantia (pura): @gravis, @acuta 0 .. I */
vacuum
ambulator_campanae_lucra (
      constans AmbulatorCampanaMores* mores,
                                 f32  d_x,
                                 f32  d_z,
    constans AmbulatorCampanaAuditor* auditor,
                                 f32* gravis,
                                 f32* acuta,
                                 f32* positio);

/* @hora [0, XXIV); @secundae_diei ZEPHYRUM: horologium stat. Redde:
 * numerus ictuum qui nunc ceciderunt */
i32
ambulator_campanam_gradui (
                     AmbulatorCampana* a,
       constans AmbulatorCampanaMores* mores,
     constans AmbulatorCampanaAuditor* auditor,
                                  f32  hora,
                                  f32  secundae_diei,
                                  f32  secundae);

vacuum
ambulator_campanam_locare (
    constans AmbulatorCampana* a,
                StatuaLocatae* index);

#endif /* AMBULATOR_CAMPANA_H */
