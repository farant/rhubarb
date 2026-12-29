/* <aedilis corpus="lib/ambulator_visor.c"/> */
/* ambulator_visor.h - TELUM SUB CAELO: lusor telum promit, oculus super
 * umerum it, signum in medio schirmi quo spectat eo iacit
 *
 * Bullae et claves hic ignotae sunt: vocans dicit quid petatur (promere,
 * tenere, adducere, mutare). Hic nihil pingitur nec sonat.
 *
 * META: radius ab oculo per medium schirmi ad creaturam aut solum
 * proximum. Creatura paulum iuxta radium quoque capitur (adiutorium):
 * signum tum in ea haeret et oculus lentius vertitur. Glans ad metam
 * per arcum iacitur, sagitta recta.
 *
 * CORPUS quo it spectat, ut semper; dum iacit aut adducit metam
 * spectat et a latere aut retro it (MundusCorpus.spectat).
 *
 * SUB CAELO SPATIUM MAIUS est quam in hypogeo: portata et celeritas
 * formae multiplicantur.
 *
 * IN UNDA TERRAE ('vehitur') oculus undae est: ab umero leniter recedit,
 * telum electum manet, et post undam oculus leniter redit.
 *
 * TELUM CONDITUR sua sponte numquam: ubi persona natat, scandit aut
 * iacet solum quiescit ('licet' FALSUM) et postea pergit. Quod iam
 * volat, etiam telo condito volat.
 *
 * USUS, quoque quadro:
 *   ambulator_visor_mores_oculi(&v, &mores, &lusor.mores);
 *   ambulator_visor_curare(&v, &mores, &lusor, &pugna, licet, dt);
 * et in quoque gradu pugnae, post creaturas:
 *   ambulator_visor_gradui(&v, &quadrum, &pugna, PUGNA_DT);
 */

#ifndef AMBULATOR_VISOR_H
#define AMBULATOR_VISOR_H

#include "latina.h"
#include "constitutio.h"
#include "constitutio_mores.h"
#include "harena_elementa.h"
#include "harena_iactus.h"
#include "mundus_lusor.h"
#include "pugna.h"
#include "pugna_mores.h"
#include "telum.h"

nomen structura {
    f32 portata;         /* quotiens longius quam in hypogeo */
    f32 celeritas;       /* quotiens celerius */
    f32 distantia;       /* pars distantiae oculi, telo prompto */
    f32 umerus;          /* unitates dextrorsum */
    f32 adducta;         /* pars distantiae, adducto */
    f32 campus;          /* pars anguli, adducto */
    f32 versio;          /* pars celeritatis vertendi, adducto */
    f32 adiutorium;      /* gradus iuxta creaturam; 0: nullum */
    f32 haesio;          /* pars celeritatis vertendi in creatura */
} AmbulatorVisorMores;

nomen structura {
    b32 valet;
    f32 x;
    f32 y;
    f32 z;
    i32 creatura;        /* PUGNA_NEMO: solum aut caelum */
    b32 attingitur;      /* intra portatam, via libera */
} AmbulatorVisorMeta;

nomen structura {
                b32 promptum;
                b32 tenet;       /* bulla iactus: vocans scribit */
                b32 adducit;     /* vocans scribit */
                b32 vehitur;     /* vocans scribit: oculus undae est */
                b32 agitur;      /* promptum, et persona potest */
                f32 via;         /* 0 .. 1: oculus super umerum */
                f32 adductus;    /* 0 .. 1 */
                f32 vultus;      /* secundae: iactum spectat */
         TelumManus manus;
        IactusForma forma;       /* sub caelo, cum modis */
 AmbulatorVisorMeta meta;
       HarenaIactus iactus;      /* missilia, et quod pictor legit */
     HarenaElementa elementa;
} AmbulatorVisor;

/* quae vocans gradui dat */
nomen structura {
    constans AmbulatorVisorMores* mores;
      constans HarenaIactusMores* iactuum;   /* copia et tempora */
             constans PugnaMores* pugnae;
                             i32  modi[TELA];  /* artes emptae */
} AmbulatorVisorQuadrum;

AmbulatorVisorMores
ambulator_visor_mores_ordinarii (vacuum);

/* possessor "visor" */
b32
ambulator_visor_constitutio_instituere (
            Constitutio* tabula,
    AmbulatorVisorMores* mores,
       ConstitutioCausa* causa);

vacuum
ambulator_visor_incipere (
              AmbulatorVisor* v,
  constans HarenaIactusMores* iactuum);

/* quod volat et crescit tollere (persona alio lata est) */
vacuum
ambulator_visor_purgare (
    AmbulatorVisor* v);

/* promere aut condere */
vacuum
ambulator_visor_commutare (
    AmbulatorVisor* v);

/* mores personae, modo a tabula sumptos, ad visum aptare */
vacuum
ambulator_visor_mores_oculi (
         constans AmbulatorVisor* v,
    constans AmbulatorVisorMores* mores,
                MundusLusorMores* lusoris);

/* quoque quadro, ante gradus pugnae. Redde: quadrum denuo pingendum */
b32
ambulator_visor_curare (
                  AmbulatorVisor* v,
    constans AmbulatorVisorMores* mores,
                     MundusLusor* lusor,
                  constans Pugna* pugna,
                             b32  licet,
                             f32  secundae);

/* in quoque gradu pugnae: manus, missilia, elementa */
vacuum
ambulator_visor_gradui (
                    AmbulatorVisor* v,
    constans AmbulatorVisorQuadrum* q,
                             Pugna* pugna,
                               f32  dt);

/* telo prompto baculus sinister (ut in ModeramenLectio, sine zona
 * mortua) personam currere iubet? Baculus quietus numquam prorsus 0
 * est */
b32
ambulator_visor_currit (
    s32 dextrorsum,
    s32 sursum);

/* volat, crescit aut ardet aliquid? */
b32
ambulator_visor_vivit (
    constans AmbulatorVisor* v);

/* creatura quam radius (@o, @axis unitas) prima intra @longitudinem
 * tangit, aut proxima intra @gradus iuxta. PUGNA_NEMO si nulla;
 * *longitudo ad medium eius scribitur */
i32
ambulator_visor_creatura (
        constans Pugna* pugna,
    StereometriaVector  o,
    StereometriaVector  axis,
                   f32  gradus,
                   f32* longitudo);

#endif /* AMBULATOR_VISOR_H */
