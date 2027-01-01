/* ambulator_viatores.h - VIATORES in ludo: corpora vicanorum
 * (incola.h) in viis insulae, ubi viatores.h eos ponit
 *
 * Tabula temporis locum dat; hic tantum quod oculus videt: in dextra
 * viae eunt, ante personam consistunt (deinde festinant donec tabulam
 * assequuntur), nocte et in fine iuxta viam stant, propinquam personam
 * aspiciunt. Solum a tesseris legitur, ergo pontes et vada recte
 * calcantur; ubi tessera deest nemo pingitur.
 *
 * Nihil servatur.
 *
 * USUS (post ambulator_vias_regioni_dare):
 *   ambulator_viatores_parare(&v, piscina, &viae, semen, XLVIII);
 *   quoque quadro: ambulator_viatores_gradui(&v, solum, tempus,
 *       secundae_diei, dies_anni, x, y, z, secundae);
 *   ambulator_viatoribus_cedere(&v, solum, corpus);
 *   ambulator_viatores_locare(&v, oculus, index);
 */
#ifndef AMBULATOR_VIATORES_H
#define AMBULATOR_VIATORES_H

/* <aedilis corpus="lib/ambulator_viatores.c"/> */

#include "latina.h"
#include "ambulator_deversoria.h"
#include "ambulator_viae.h"
#include "incola.h"
#include "incola_instrumenta.h"
#include "incola_vita.h"
#include "mundus.h"
#include "piscina.h"
#include "statua_locatae.h"
#include "stereometria.h"
#include "viatores.h"

#define AMBULATOR_VIATORUM_FORMAE   X
#define AMBULATOR_VIATORES_VISUS    150.0f
#define AMBULATOR_VIATORES_SPATIUM  0.62f    /* persona non propius */

nomen structura {
                Statua* statua;
                   f32  celeritas;
                   f32  scala;
                   b32  corvus;       /* aliter meles */
} AmbulatorViatoris;

/* quid agat, ut de eo loquatur */
enumeratio {
    VIATORIS_VIA = 0,         /* ambulat in via insulae */
    VIATORIS_AD_OPPIDUM,      /* item, et ad portam it */
    VIATORIS_AB_OPPIDO,
    VIATORIS_NOX,             /* iuxta viam pernoctat */
    VIATORIS_FINIS,           /* in fine itineris moratur */
    VIATORIS_INTUS,           /* ambulat in oppido */
    VIATORIS_AREA,            /* quiescit, ordo DEVERSORIUM_* */
    VIATORIS_TABERNA,
    VIATORIS_PUTEUS,
    VIATORIS_ACTIONES
};

nomen structura {
    /* quod pingitur */
    f32 x;
    f32 y;
    f32 z;
    f32 angulus;
    f32 caput;
    s32 cyclus;
    s32 cyclus_prior;
    f32 tempus;
    f32 tempus_prior;
    f32 mixtio;
    i32 forma;
    s32 opus;             /* INCOLAE_OPUS_PORTAT, _GERIT; -I nullum */
    s32 res;
    /* a tabula recedit */
    f32 mora;             /* unitates post tabulam */
    f32 latus;            /* a media via ad dextram */
    f32 dimidium;         /* viae ultimae */
    s32 directio;         /* gressus; mutata: viam transit */
    b32 videtur;
    b32 parata;
    /* locus proprius in fine: [0] originis, [I] metae. Nemo alius ibi
     * stat, quotquot simul morantur */
    f32 recessus[II];     /* unitates viae ante finem */
    f32 ora[II];          /* ultra marginem viae */
    /* in oppido: ubi satis diu moratur, portam intrat */
    s32 deversorium;      /* index; -I nullum */
    s32 porta;            /* finis eius: 0 originis, I metae */
    s32 actio;            /* VIATORIS_* */
    b32 loquitur;         /* vocans ponit: consistit, lusorem spectat */
} AmbulatorViatorVisus;

nomen structura {
                 Viatores* viatores;     /* NIHIL: nulli */
    constans TerrenumVias* solum;
                      f32* longitudines;
        AmbulatorViatoris  formae[AMBULATOR_VIATORUM_FORMAE];
     AmbulatorViatorVisus  visus[VIATORES_MAXIMI];
        IncolaInstrumenta* instrumenta;
       StereometriaMatrix* matrices;     /* INCOLAE_ARTICULI cuique */
                      i32  quadrum;
                      i32  propinqui;    /* gradu ultimo visi */
                      f32  additum;      /* horae horologio stante */
      AmbulatorDeversoria  deversoria;
            VitaSpectator  corpora[VIATORES_MAXIMI];   /* vicanis */
} AmbulatorViatores;

/* FALSUM: argumentum aut memoria deest; nulli viatores */
b32
ambulator_viatores_parare (
          AmbulatorViatores* v,
                    Piscina* piscina,
     constans AmbulatorViae* viae,
                        i32  semen,
                        s32  numerus);

/* VISITANT: qui in fine ad portam oppidi satis diu morantur, ad aream,
 * tabernam, puteum eunt, ibi quiescunt, redeunt. Post parare vocetur,
 * semel. : vicani qui eis cedant, aut NIHIL.
 *
 * Redde: quot viatores locum in oppido habeant */
s32
ambulator_viatores_oppido_dare (
        AmbulatorViatores* v,
                  Piscina* piscina,
    constans OppidumLocus* locus,
    constans OppidumMunia* munia,
               IncolaVita* vita);

/* horae ab anno ludi incepto; dies hora V numeratur */
f32
ambulator_viatorum_tempus (
    i32 tempus_anni,
    i32 dies_acti,
    i32 dies_temporis,
    f32 hora);

/* @secundae_diei: ZEPHYRUM si horologium stat; viatores tamen eunt.
 * VERUM: aliquis satis prope est ut pictura mutetur */
b32
ambulator_viatores_gradui (
        AmbulatorViatores* v,
     constans MundusSolum* solum,
                      f32  tempus,
                      f32  secundae_diei,
                      s32  dies_anni,
                      f32  x,
                      f32  y,
                      f32  z,
                      f32  secundae);

/* ut ambulator_vicanis_cedere. VERUM: persona mota est */
b32
ambulator_viatoribus_cedere (
    constans AmbulatorViatores* v,
          constans MundusSolum* solum,
                  MundusCorpus* corpus);

vacuum
ambulator_viatores_locare (
     AmbulatorViatores* v,
    StereometriaVector  oculus,
         StatuaLocatae* index);

/* proximus personae: index; -I nullus. @distantia: licet NIHIL */
s32
ambulator_viator_proximus (
    constans AmbulatorViatores* v,
                           f32  tempus,
                           f32  secundae_diei,
                           s32  dies_anni,
                           f32  x,
                           f32  z,
                           f32* loci_x,
                           f32* loci_z,
                           f32* distantia);

#endif /* AMBULATOR_VIATORES_H */
