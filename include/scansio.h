/* scansio.h - SCANSOR: corpus quod quattuor membris ex ansis pendet
 *
 * Nullus cyclus animationis: manus et pedes loca VERA tenent
 * (scansio_ansae.h), corpus inter ea pendet, bracchia et crura
 * flectuntur (membrum_flexum.h). Membrum quod tenet non movetur donec
 * ansam aliam petit.
 *
 * UNA LEX pro saxo et domo:
 *   - Manus ansam quaerit quo lusor tendit. Si nulla est et superficies
 *     LIBERA est (saxum), superficiem ipsam prehendit; in pariete
 *     levi sistit, et saltu solo ultra itur.
 *   - Pes ansam aut parietem quemvis premit; si deest, crura pendent.
 *   - Unum tantum bracchium et unum tantum crus simul movetur.
 *   - Ubi supra manus stari potest et sursum tenditur, corpus emergit.
 *   - VIAM IPSE INVENIT: dum lusor tendit et reptando non itur, corpus
 *     angulum circumit, salit, aut (deorsum) ad ansam inferiorem cadit.
 *   - Per saxum liberum diu deorsum tendens labitur.
 *
 * Claves, picturam, ludum nescit. Gradus idem ex iussis iisdem.
 *
 * USUS:
 *   scansor_initiare(&s, facies);
 *   scansor_ponere(&s, locus, foras);          locus pectoris, in aere
 *   quoque gradu: scansor_gradi(&s, &iussa, dt);
 *   quoque quadro: scansor_positura(&s, &p);
 */
#ifndef SCANSIO_H
#define SCANSIO_H

/* <aedilis corpus="lib/scansio.c"/> */

#include "latina.h"
#include "membrum_flexum.h"
#include "scansio_ansae.h"
#include "stereometria.h"

/* mensurae corporis in unitatibus mundi; figura II fere alta. Ex ossibus
 * figurae cuiusvis: scansor_figura.h */
nomen structura {
    f32 statura;           /* pectus supra humum stantis */
    f32 distantia;         /* pectus a muro */
    f32 bracchium;
    f32 antebracchium;     /* usque ad medium pugni */
    f32 femur;
    f32 tibia;             /* usque ad talum */
    f32 pes;               /* a talo ad digitos */
    f32 talus;             /* supra plantam */
    f32 radices[IV][II];   /* umeri, coxae a pectore: dextrorsum,
                            * secundum spinam */
    f32 quies[IV][II];     /* membra quieta a pectore */
    f32 passus[II];        /* manus, pedis: ultra quietem */
    f32 pedes_infra;       /* propius manus pes non ascendit */
    f32 pendens;           /* pectus infra manus solis manibus */
} ScansorCorpus;

nomen enumeratio {
    SCANSOR_MANUS_SINISTRA = ZEPHYRUM,
    SCANSOR_MANUS_DEXTRA,
    SCANSOR_PES_SINISTER,
    SCANSOR_PES_DEXTER,
    SCANSOR_MEMBRA
} ScansorMembrum;

nomen enumeratio {
    SCANSOR_STAT = ZEPHYRUM,
    SCANSOR_CADIT,
    SCANSOR_SCANDIT,       /* pedes quoque nituntur */
    SCANSOR_PENDET,        /* solis manibus */
    SCANSOR_COLLIGIT,      /* ante saltum */
    SCANSOR_SALIT,
    SCANSOR_EMERGIT,
    SCANSOR_CIRCUMIT,      /* angulum */
    SCANSOR_LABITUR,       /* per saxum deorsum */
    SCANSOR_STATUUM
} ScansorStatus;

nomen structura {
    f32 dextrorsum;        /* -1 .. 1, ut scandens murum videt */
    f32 sursum;
    b32 salit;             /* semel */
    b32 dimittit;          /* murum relinquere, semel */
    b32 resilit;           /* a muro retro, semel */
} ScansorIussa;

nomen structura {
    StereometriaVector locus;       /* nunc */
    StereometriaVector foras;       /* a superficie */
    StereometriaVector ab;
    StereometriaVector ad;
    StereometriaVector ad_foras;
                   f32 pars;        /* < I: in via */
                   f32 duratio;
                   b32 tenet;       /* tenet aut petit */
                   s32 ansa;        /* -1: superficies ipsa */
    StereometriaVector digiti;      /* pedis: a talo quo digiti tendant */
                   f32 planus;      /* pedis: I in solo stat, 0 digitis */
} ScansorManus;

nomen structura {
    constans ScansioFacies* facies;
             ScansorCorpus  corpus;
             ScansorStatus  status;
        StereometriaVector  pectus;
        StereometriaVector  velocitas;
        StereometriaVector  foras;      /* muri normalis lenita */
        StereometriaVector  axis;       /* spinae, sursum */
              ScansorManus  membra[SCANSOR_MEMBRA];
                       f32  tempus;     /* in statu */
                       f32  tempus_totum;
                       s32  manus_ultima;
        StereometriaVector  via_ab;     /* saltus, emersionis */
        StereometriaVector  via_ad;
        StereometriaVector  meta;       /* ansa saltu petita */
        StereometriaVector  meta_foras;
                       s32  meta_ansa;
                       f32  via_duratio;
        StereometriaVector  humus;      /* ubi emersus stabit */
        StereometriaVector  foras_ab;   /* saltus, anguli */
                       f32  tumor;      /* saltus quantum foras exeat */
        StereometriaVector  notatum;    /* pectus cum ultimum profecit */
                       f32  haesio;     /* quamdiu via clausa sit */
                       f32  descensus;  /* quamdiu deorsum tendatur */
                       f32  dimissa;    /* altitudo ansae relictae */
                       f32  latus;      /* angulus: dextra I, laeva -I */
                       b32  altera;     /* manus altera iam secuta */
                       i32  passus;     /* membra mota (legendum) */
                       i32  saltus;
} Scansor;

/* pes: digiti versus murum, calx a muro */
nomen structura {
    StereometriaVector via;          /* a talo ad digitos */
    StereometriaVector sursum;
    StereometriaVector tactus;       /* quo planta ansam premit */
} ScansorPes;

nomen structura {
    StereometriaVector pectus;
    StereometriaVector coxae;        /* medium */
    StereometriaVector dextra;
    StereometriaVector sursum;       /* secundum spinam */
    StereometriaVector frons;
    StereometriaVector spectat;      /* caput quo vertatur */
         MembrumFlexum membra[SCANSOR_MEMBRA];
    StereometriaVector foras[SCANSOR_MEMBRA];
            ScansorPes pedes[II];    /* finis cruris est TALUS */
} ScansorPositura;

/* figura vicaria, II unitates alta */
vacuum
scansor_corpus_ordinarium (
    ScansorCorpus* c);

/* corpus ordinarium accipit; aliud post eam in s->corpus ponitur et
 * manet */
vacuum
scansor_initiare (
                   Scansor* s,
    constans ScansioFacies* facies);

/* in aere ante murum: gradu proximo prehendit si quid est, aliter
 * cadit */
vacuum
scansor_ponere (
               Scansor* s,
    StereometriaVector  pectus,
    StereometriaVector  foras);

/*
 * scansor_prehendere - ex aere murum petere (ludus: saltans). Ansam
 * supra umeros @pectoris, quo @directio tendit, quaerit; in saxo
 * libero superficiem ipsam. Quod infra umeros est numquam prehenditur:
 * id calcatur aut transilitur.
 *
 * Redde: VERUM: scansor iam pendet. FALSUM: scansor non mutatus est
 *        praeter metam
 */
b32
scansor_prehendere (
               Scansor* s,
    StereometriaVector  pectus,
    StereometriaVector  velocitas,
    StereometriaVector  directio);

/* facies nova eiusdem loci (corpus processit); membra tenent quod
 * tenebant. Vetus deinde solvi potest */
vacuum
scansor_faciem_mutare (
                   Scansor* s,
    constans ScansioFacies* facies);

vacuum
scansor_gradi (
                  Scansor* s,
    constans ScansorIussa* iussa,
                      f32  dt);

vacuum
scansor_positura (
     constans Scansor* s,
      ScansorPositura* p);

/* anglice, ad monstrandum */
constans character*
scansor_status_titulus (
    ScansorStatus status);

#endif /* SCANSIO_H */
