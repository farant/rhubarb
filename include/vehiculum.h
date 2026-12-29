/* vehiculum.h - VEHICULUM ludicrum quattuor rotarum: motus eius
 * (acceleratio, gubernatio, lapsus lateralis cum praemio, saltus,
 * impulsus, muri, concursus), sine pictura et sine loco certo
 *
 * Pertinax ut in ludis cursuum, non ut in rerum natura: rotae
 * quattuor cum elateribus altitudinem et inclinationes dant, in plano
 * autem velocitas ad directionem vertitur potius quam perit. Vocans
 * terram et muros per functiones duas dat (curriculum.h, campus
 * ludi alius, terra ambulatoris).
 *
 * Anguli: directio g est (sin g, cos g) in plano (x, z), ut in ceteris
 * libris ludi; dextra eius est (-cos g, sin g).
 *
 * Fluitantia stricta: + - * / et radix, sinus domus. Bita eadem ubique
 * (vide lib/corpora.worklog.md).
 *
 * USUS:
 *   vehiculi_mores_ordinarii(&mores);
 *   vehiculum_ponere(&v, x, y, z, gyrus);
 *   ... gradu quoque:
 *   eventus = vehiculum_gradi(&v, &mores, &terra, &voluntas, dt);
 *   ... par quodque: vehicula_collidere(&a, &ma, &b, &mb);
 */
#ifndef VEHICULUM_H
#define VEHICULUM_H

/* <aedilis corpus="lib/vehiculum.c"/> */

#include "latina.h"
#include "stereometria.h"

#define VEHICULI_ROTAE   IV
#define VEHICULI_GRADUS  III        /* praemii lapsus */
#define VEHICULI_GLANDES X          /* quae celeritatem augent */

nomen enumeratio {
    VEHICULI_SOLUM_VIA = ZEPHYRUM,
    VEHICULI_SOLUM_MOLLE,           /* extra viam: tardat */
    VEHICULI_SOLUM_IMPULSUS,        /* lamina quae propellit */
    VEHICULI_SOLUM_LUBRICUM         /* glacies: rotae parum tenent */
} VehiculiSolum;

nomen structura {
                   f32 altitudo;
    StereometriaVector normalis;
         VehiculiSolum solum;
} VehiculiTactus;

/* terra sub puncto, proxima infra (aut paulo supra) @y: ita via super
 * viam ire potest. FALSUM: nulla. @vestigium vehiculi proprium est,
 * inter gradus servatur; functio quod vult in eo notat */
nomen b32 (*VehiculiTerraFunctio) (
     constans vacuum* datum,
                 f32  x,
                 f32  y,
                 f32  z,
                 s32* vestigium,
      VehiculiTactus* tactus);

/* murus quem circulus @radius tangit: normalis plana a muro, et
 * profunditas. FALSUM: nullus */
nomen b32 (*VehiculiMurusFunctio) (
         constans vacuum* datum,
                     f32  x,
                     f32  y,
                     f32  z,
                     f32  radius,
                     s32* vestigium,
      StereometriaVector* normalis,
                     f32* profunditas);

nomen structura {
    VehiculiTerraFunctio  terra;
    VehiculiMurusFunctio  murus;      /* NIHIL licet */
         constans vacuum* datum;
} VehiculiCampus;

/* numeri omnes; dum luditur mutari possunt (vehiculum_constitutio.h) */
nomen structura {
    f32 celeritas;                    /* summa in via */
    f32 acceleratio;
    f32 frenum;
    f32 retro;                        /* celeritas summa retrorsum */
    f32 tractus;                      /* sine pedali */
    f32 mollis;                       /* pars celeritatis extra viam */
    f32 glandis;                      /* quantum glans una addat */
    f32 gyrus;                        /* conversio, radiani per sec. */
    f32 gyrus_celer;                  /* eadem celeritate summa */
    f32 gyri_alacritas;               /* quam cito ea sequatur */
    f32 tenacitas;                    /* rotae in latus */
    f32 tenacitas_lapsus;
    f32 lapsus_gyrus;                 /* conversio dum labitur */
    f32 lapsus_regimen;               /* quantum clavus eam mutet */
    f32 lapsus_minimum;               /* celeritas infra quam nullus */
    f32 gradus[VEHICULI_GRADUS];      /* tempora praemii */
    f32 praemia[VEHICULI_GRADUS];     /* quam diu impulsus duret */
    f32 impulsus;                     /* celeritas summa multiplicatur */
    f32 impulsus_vis;                 /* acceleratio tunc */
    f32 laminae;                      /* quam diu lamina propellat */
    f32 saltus;                       /* celeritas sursum, salticulus */
    f32 volatus;                      /* aer minimus pro praemio */
    f32 gravitas;
    f32 elater;                       /* frequentia, radiani per sec. */
    f32 lenimen;                      /* 1: sine oscillatione */
    f32 pondus_motum;                 /* quantum corpus nutet */
    f32 moles;                        /* in concursu */
    f32 resultus;                     /* in muro et concursu */
    f32 muri_damnum;                  /* pars celeritatis per ictum */
    f32 clivus;                       /* quantum clivus trahat */
    f32 dimidium_longitudinis;        /* rotae a medio */
    f32 dimidium_latitudinis;
    f32 radius;                       /* corporis in plano */
    f32 rota;                         /* radius rotae */
} VehiculiMores;

nomen structura {
    f32 directio;                     /* -1 sinistra .. 1 dextra */
    f32 pedale;                       /* 0 .. 1 */
    f32 frenum;                       /* 0 .. 1; stans: retro */
    b32 lapsus;                       /* bulla salticuli et lapsus */
} VehiculiVoluntas;

/* quid hoc gradu acciderit */
#define VEHICULUM_SALUIT       0x001u
#define VEHICULUM_TETIGIT      0x002u  /* ex aere descendit */
#define VEHICULUM_LABITUR      0x004u  /* lapsus incipit */
#define VEHICULUM_GRADUM_CEPIT 0x008u  /* praemium maius paratum */
#define VEHICULUM_PRAEMIUM     0x010u  /* impulsus ex lapsu */
#define VEHICULUM_LAMINA       0x020u
#define VEHICULUM_MURUS        0x040u
#define VEHICULUM_GESTUS       0x080u  /* in aere gestum paravit */
#define VEHICULUM_GESTUS_BONUS 0x100u  /* et descendit: impulsus */

nomen structura {
    StereometriaVector locus;         /* medium inter rotas, in solo
                                       * quiescens */
    StereometriaVector velocitas;
    f32 gyrus;
    f32 gyri_celeritas;
    f32 pronum;                       /* frons sursum positivum */
    f32 proni_celeritas;
    f32 volutatio;                    /* latus dextrum sursum */
    f32 volutationis_celeritas;
    f32 clavus;                       /* directio lenita, picturae */
    f32 rotae_angulus;
    f32 compressiones[VEHICULI_ROTAE]; /* ante sin., dex., post s., d. */
    i32 tactae;                       /* rotae in solo */
    f32 aer;                          /* quam diu in aere */
    s32 lapsus;                       /* -1 sinistrorsum, 0, 1 */
    f32 lapsus_tempus;                /* praemium colligitur */
    i32 lapsus_gradus;                /* 0 .. VEHICULI_GRADUS */
    f32 impulsus;                     /* quantum adhuc duret */
    f32 impulsus_totus;
    f32 contorsio;                    /* sine regimine: tempus */
    f32 contorsio_tota;
    f32 immune;                       /* a contorsione */
    b32 bulla;                        /* lapsus gradu priore */
    b32 paratum;                      /* bulla nova tenetur */
    b32 gestus;
    i32 glandes;
    f32 ictus_muri;                   /* vis ultimi, picturae sonoque */
    VehiculiSolum solum;
    s32 vestigium;                    /* functionum campi */
} Vehiculum;

vacuum
vehiculi_mores_ordinarii (
    VehiculiMores* mores);

/* stans in loco; vestigium -1 est */
vacuum
vehiculum_ponere (
    Vehiculum* v,
          f32  x,
          f32  y,
          f32  z,
          f32  gyrus);

/* redde: eventus VEHICULUM_* */
i32
vehiculum_gradi (
                 Vehiculum* v,
    constans VehiculiMores* mores,
   constans VehiculiCampus* campus,
 constans VehiculiVoluntas* voluntas,
                       f32  dt);

/* impulsus per tempus; longior manet */
vacuum
vehiculum_impellere (
    Vehiculum* v,
          f32  tempus);

/* regimen perditur et vehiculum gyratur; FALSUM: immune */
b32
vehiculum_contorquere (
    Vehiculum* v,
          f32  tempus);

/* celeritas ante; retrorsum negativa */
f32
vehiculi_celeritas (
    constans Vehiculum* v);

/* celeritas summa nunc, cum glandibus et impulsu */
f32
vehiculi_celeritas_summa (
        constans Vehiculum* v,
    constans VehiculiMores* mores);

/* par: circuli in plano; vis ictus, 0 si non tangunt */
f32
vehicula_collidere (
                 Vehiculum* a,
    constans VehiculiMores* mores_a,
                 Vehiculum* b,
    constans VehiculiMores* mores_b);

/* corpus in mundo: origo in solo medio, +z ante. Contorsio inest */
StereometriaMatrix
vehiculi_locatio (
    constans Vehiculum* v);

/* inter gradus duos, @pars 0 .. 1; anguli via breviore */
Vehiculum
vehiculum_inter (
    constans Vehiculum* prius,
    constans Vehiculum* nunc,
                   f32  pars);

#endif /* VEHICULUM_H */
