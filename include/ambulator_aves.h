/* ambulator_aves.h - TURDI ET GARRULI circa personam in terra infinita
 *
 * aves.h terram, ramos arborum pictarum (aves_rami.h), tempus anni,
 * horam et umorem soli dat; aves pingit et voces earum sonat, unde
 * avis est.
 *
 * USUS:
 *   ambulator_aves_incipere(&a, piscina, semen);
 *   ambulator_aves_sonare(&a, &ambiens);          (si sonus est)
 *   quoque quadro:
 *     ambulator_aves_gradui(&a, &mores, &tempus, &regio, x, y, z, dt);
 *     ambulator_aves_locare(&a, &mores, oculus, index);
 *     ambulator_aves_arbores(&a, arbores, n);
 */
#ifndef AMBULATOR_AVES_H
#define AMBULATOR_AVES_H

/* <aedilis corpus="lib/ambulator_aves.c"/> */

#include "latina.h"
#include "aves.h"
#include "aves_pictura.h"
#include "aves_rami.h"
#include "aves_voces.h"
#include "constitutio.h"
#include "piscina.h"
#include "sonus_ambiens.h"
#include "sonus_brevis.h"
#include "statua_locatae.h"
#include "statua_pictura.h"
#include "stereometria.h"
#include "terrenum.h"

/* quaeque avis una locata, et glandes */
#define AMBULATOR_AVES_LOCATAE  (II * AVIUM_MAXIMAE)

nomen structura {
    AvesMores aves;
          f32 scala;
          f32 vox;             /* 0 tacent .. I */
} AmbulatorAvesMores;

nomen structura {
    i32 tempus_anni;           /* 0 ver .. III hiems */
    f32 hora;                  /* negativa: dies */
    f32 umor;                  /* soli */
    f32 pluvia;
} AmbulatorAvesTempus;

nomen structura {
                       b32  valet;
                       i64  semen;
                      Aves  aves;
               AvesPictura  pictura;
                  AvesRami  rami;
                       s32  ramorum_mora;   /* quadra usque ad novos */
    constans TerrenumRegio* regio;
                 AvisLocus  persona;
                       b32  persona_nota;
                       f32  celeritas;
                       f32  ante_x;
                       f32  ante_z;
              SonusAmbiens* ambiens;
                AviumVoces  liber_vocum;
               SonusBrevis  voces[VOCUM_AVIUM][AVIUM_VARIETATES];
                       i32  vocum_ordo;
} AmbulatorAves;

AmbulatorAvesMores
ambulator_aves_mores_ordinarii (vacuum);

/* modulum "aves" instituere et @mores (ordinarios) ligare */
b32
ambulator_aves_constitutio_instituere (
           Constitutio* tabula,
    AmbulatorAvesMores* mores,
      ConstitutioCausa* causa);

/* FALSUM: memoria deest, aves nullae */
b32
ambulator_aves_incipere (
    AmbulatorAves* a,
          Piscina* piscina,
              i64  semen);

/* voces parare. Plagula "avis_turdi_cantus_0.wav" etc. si adest voci
 * generatae anteponitur */
vacuum
ambulator_aves_sonare (
    AmbulatorAves* a,
     SonusAmbiens* ambiens);

/* arbores huius quadri: unde rami sumuntur. Gratis nisi collectio
 * debetur */
vacuum
ambulator_aves_arbores (
            AmbulatorAves* a,
    constans StatuaLocata* arbores,
                      i32  numerus);

/* VERUM: aves adsunt */
b32
ambulator_aves_gradui (
                   AmbulatorAves* a,
     constans AmbulatorAvesMores* mores,
    constans AmbulatorAvesTempus* tempus,
          constans TerrenumRegio* regio,
                             f32  x,
                             f32  y,
                             f32  z,
                             f32  secundae);

vacuum
ambulator_aves_locare (
                  AmbulatorAves* a,
    constans AmbulatorAvesMores* mores,
             StereometriaVector  oculus,
                  StatuaLocatae* index);

/* relatio: quaeque avis, gyrus oculi ad eam (-gyrus), distantia */
vacuum
ambulator_aves_imprimere (
    constans AmbulatorAves* a);

#endif /* AMBULATOR_AVES_H */
