/* heros_motus.c - vide heros_motus.h
 *
 * Cyclus = tabula NOTARUM: "hoc tempore pars haec hunc valorem habet".
 * Pars quaeque notas suas habet, ergo manus aliter ac pelvis numerari
 * possunt. Pars sine nota quietem tenet. Inter notas curva levis.
 * Gressus et cursus ex legibus computantur (pes stans aequabiliter
 * retro currit).
 *
 * Deinde quoque clave: radix, truncus, caput; bracchia et crura per
 * membrum_flexum ad metas; ultimo PENDULA, punctum quodque elastro ad
 * locum suum tractum, per cyclum totum simulatum. */

#include "heros_motus.h"
#include "heros.h"
#include "heros_corpus.h"
#include "heros_mores.h"
#include "heros_vestiarium.h"
#include "membrum_flexum.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define GRADUS       (STEREOMETRIA_PI / 180.0f)
#define FREQUENTIA   30.0f
#define CLAVES       CXXVIII    /* maximae per cyclum */
#define OTII_NOTAE   C          /* partis unius */
#define MINUTIAE     VI         /* gradus simulationis per clavem */
#define PROPRIETATES III
#define CAUDAE_SOLUM 0.28f      /* axis caudae longae iacentis */
/* planta communis a talo */
#define PLANTAE_ALTUM   0.18f
#define PLANTAE_CALX    0.11f
#define PLANTAE_DIGITI  0.36f
/* crus communis extentum; pes ante coxam in gressu */
#define CRURIS_LONGITUDO  1.02f
#define MAXIMUM_PASSUS    0.40f
/* manus muro et margini inhaerentes, corpore communi */
#define MURI_Z            0.46f
#define MARGINIS_Y        2.96f
/* gradus: quantum digiti ad tibiam attollantur */
#define TALI_MAXIMUS      56.0f
/* cauda supra humum */
#define CAUDA_HUMUS       0.16f

nomen HerosHabitus Habitus;
nomen HerosNota Nota;

/* modi baculi */
#define BACULUM_SARCINAE  0.0f
#define BACULUM_DIRECTIO  1.0f   /* vector = quo cuspis spectet */
#define BACULUM_FIXUM     2.0f   /* vector = locus cuspidis */

nomen vacuum (*Lex)(
        f32  pars_cycli,
    Habitus* h);

nomen structura {
    constans character* titulus;
                   f32  duratio;
                   b32  circulus;
                   b32  pedes_corporis;  /* pedes cum corpore */
                   b32  speculum;        /* sinistra pro dextra */
                   f32  ictus;           /* -1 = nullus */
         constans Nota* notae;
                   Lex  lex;
} Cursus;

/* locus et rotatio in spatio figurae */
nomen structura {
       StereometriaVector locus;
    StereometriaQuaternio rotatio;
} Sedes;

nomen structura {
                  f32  tempora[CLAVES];
              Habitus  habitus[CLAVES];
                Sedes  sedes[CLAVES][HEROIS_ARTICULI];
                  f32  scalae[CLAVES][HEROIS_ARTICULI];
                  i32  clavium;
          HerosCorpus  corpus;
                  f32  latus_vestis;
                  b32  tunica_clausa;    /* sine fissura */
           HerosMores  mores;
                  b32  morati;           /* mores non ordinarii */
 constans HerosGestus* gestus;          /* cycli huius; NIHIL: nullus */
  constans HerosOtium* otium;           /* cyclus otium est */
                  f32  passus;           /* ad z pedum */
                  f32  ratio_scalae;     /* communis ad hanc */
   StereometriaVector  adductio;         /* pelvis ad murum, aut
                                         * deorsum passui */
                  f32 pedum_y;          /* pedes cum ea */
                  b32 cauda_longa;
                  b32 trica;      /* ossa caudae tricam ferunt */
                  b32 cornuta;          /* stella sine baculo: in
                                         * cornus apice micat */
   StereometriaVector apex;            /* cornus, a cardine capitis */
                  b32 fabrilis;         /* rutabulum et pala */
StereometriaQuaternio caudae[CLAVES];   /* quod solum parti priori
                                         * addidit, inversum */
} Officina;

/* praeter rotationes: radicis et stellae locus, scalae septem */
#define CANALES_ALII  IX

hic_manens constans f32 QUIES[PARTES][IV] = {
    { 0.0f, 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f, 0.0f },
    { 0.56f, 1.62f, 0.12f, -8.0f },
    { -0.56f, 1.62f, 0.12f, -8.0f },
    { 0.25f, 0.18f, 0.0f, 0.0f },
    { -0.25f, 0.18f, 0.0f, 0.0f },
    { 0.0f, -1.0f, 0.0f, BACULUM_SARCINAE },
    { 0.0f, 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f, 0.0f }
};

#define FINIS  { -1.0f, PARTES, { 0.0f, 0.0f, 0.0f, 0.0f } }


/* ==================================================
 * Notae
 * ================================================== */

/* stat baculo nixus; alio alioque spectat */
hic_manens constans Nota NOTAE_QUIES[] = {
    { 0.0f, PARS_PELVIS, { -0.025f, -0.015f, 0.0f, 0.0f } },
    { 1.6f, PARS_PELVIS, { -0.040f, -0.032f, 0.0f, 0.0f } },
    { 0.0f, PARS_VOLUTIO, { 0.0f, 5.0f, -1.5f, 0.0f } },
    { 0.0f, PARS_TRUNCUS, { 1.0f, -2.0f, 1.5f, 0.0f } },
    { 1.6f, PARS_TRUNCUS, { 3.0f, -3.0f, 2.0f, 0.0f } },
    { 0.0f, PARS_CAPUT, { -1.0f, 0.0f, -4.0f, 0.0f } },
    { 0.9f, PARS_CAPUT, { -2.0f, 14.0f, -5.0f, 0.0f } },
    { 1.5f, PARS_CAPUT, { -2.0f, 14.0f, -5.0f, 0.0f } },
    { 2.3f, PARS_CAPUT, { 1.0f, -10.0f, 3.0f, 0.0f } },
    { 2.8f, PARS_CAPUT, { 1.0f, -8.0f, 2.0f, 0.0f } },
    { 0.0f, PARS_MANUS_S, { 0.52f, 1.70f, 0.20f, -10.0f } },
    { 1.6f, PARS_MANUS_S, { 0.53f, 1.69f, 0.19f, -10.0f } },
    { 0.0f, PARS_MANUS_D, { -0.62f, 1.72f, 0.26f, 20.0f } },
    { 0.0f, PARS_PES_S, { 0.27f, 0.18f, -0.03f, 0.0f } },
    { 0.0f, PARS_PES_D, { -0.27f, 0.18f, 0.08f, 0.0f } },
    { 0.0f, PARS_BACULUM, { -0.70f, 0.0f, 0.42f, BACULUM_FIXUM } },
    FINIS
};

hic_manens constans Nota NOTAE_ASCENSUS[] = {
    { 0.0f, PARS_PELVIS, { 0.0f, -0.24f, -0.05f, 0.0f } },
    { 0.12f, PARS_PELVIS, { 0.0f, 0.0f, 0.0f, 0.0f } },
    { 0.0f, PARS_VOLUTIO, { 18.0f, 0.0f, 0.0f, 0.0f } },
    { 0.14f, PARS_VOLUTIO, { -4.0f, 0.0f, 0.0f, 0.0f } },
    { 0.42f, PARS_VOLUTIO, { 4.0f, 0.0f, 0.0f, 0.0f } },
    { 0.0f, PARS_CAPUT, { -12.0f, 0.0f, 0.0f, 0.0f } },
    { 0.2f, PARS_CAPUT, { -16.0f, 0.0f, 0.0f, 0.0f } },
    { 0.0f, PARS_MANUS_S, { 0.60f, 1.66f, -0.34f, 0.0f } },
    { 0.16f, PARS_MANUS_S, { 0.62f, 2.62f, 0.38f, 0.0f } },
    { 0.42f, PARS_MANUS_S, { 0.86f, 2.34f, 0.26f, 0.0f } },
    { 0.0f, PARS_MANUS_D, { -0.60f, 1.66f, -0.34f, 0.0f } },
    { 0.16f, PARS_MANUS_D, { -0.62f, 2.42f, 0.42f, 0.0f } },
    { 0.42f, PARS_MANUS_D, { -0.84f, 2.20f, 0.28f, 0.0f } },
    { 0.0f, PARS_PES_S, { 0.26f, 0.18f, 0.0f, 0.0f } },
    { 0.12f, PARS_PES_S, { 0.24f, 0.20f, -0.10f, 40.0f } },
    { 0.42f, PARS_PES_S, { 0.24f, 0.44f, -0.26f, 48.0f } },
    { 0.0f, PARS_PES_D, { -0.26f, 0.18f, 0.0f, 0.0f } },
    { 0.12f, PARS_PES_D, { -0.24f, 0.26f, -0.02f, 36.0f } },
    { 0.42f, PARS_PES_D, { -0.24f, 0.62f, 0.20f, 18.0f } },
    { 0.0f, PARS_BACULUM, { -0.35f, -0.45f, -0.85f,
        BACULUM_DIRECTIO } },
    { 0.0f, PARS_VENTUS, { 0.0f, -9.0f, 0.0f, 0.0f } },
    FINIS
};

hic_manens constans Nota NOTAE_CASUS[] = {
    { 0.0f, PARS_VOLUTIO, { 6.0f, 0.0f, -2.0f, 0.0f } },
    { 0.4f, PARS_VOLUTIO, { 6.0f, 0.0f, 2.0f, 0.0f } },
    { 0.0f, PARS_CAPUT, { 14.0f, 0.0f, 0.0f, 0.0f } },
    { 0.0f, PARS_MANUS_S, { 0.98f, 2.66f, 0.10f, 0.0f } },
    { 0.4f, PARS_MANUS_S, { 1.04f, 2.48f, 0.18f, 0.0f } },
    { 0.0f, PARS_MANUS_D, { -1.04f, 2.48f, 0.18f, 0.0f } },
    { 0.4f, PARS_MANUS_D, { -0.98f, 2.66f, 0.10f, 0.0f } },
    { 0.0f, PARS_PES_S, { 0.30f, 0.40f, 0.16f, 14.0f } },
    { 0.4f, PARS_PES_S, { 0.30f, 0.34f, -0.02f, 26.0f } },
    { 0.0f, PARS_PES_D, { -0.30f, 0.32f, -0.22f, 34.0f } },
    { 0.4f, PARS_PES_D, { -0.30f, 0.40f, -0.06f, 22.0f } },
    { 0.0f, PARS_BACULUM, { -0.55f, -0.45f, -0.60f,
        BACULUM_DIRECTIO } },
    { 0.0f, PARS_VENTUS, { 0.0f, 22.0f, 0.0f, 0.0f } },
    FINIS
};

hic_manens constans Nota NOTAE_DESCENSUS[] = {
    { 0.0f, PARS_PELVIS, { 0.0f, -0.06f, 0.0f, 0.0f } },
    { 0.10f, PARS_PELVIS, { 0.0f, -0.34f, -0.08f, 0.0f } },
    { 0.36f, PARS_PELVIS, { 0.0f, 0.0f, 0.0f, 0.0f } },
    { 0.5f, PARS_PELVIS, { -0.02f, -0.015f, 0.0f, 0.0f } },
    { 0.0f, PARS_VOLUTIO, { 4.0f, 0.0f, 0.0f, 0.0f } },
    { 0.12f, PARS_VOLUTIO, { 26.0f, 0.0f, 0.0f, 0.0f } },
    { 0.5f, PARS_VOLUTIO, { 0.0f, 0.0f, 0.0f, 0.0f } },
    { 0.12f, PARS_CAPUT, { -16.0f, 0.0f, 0.0f, 0.0f } },
    { 0.5f, PARS_CAPUT, { 0.0f, 0.0f, 0.0f, 0.0f } },
    { 0.0f, PARS_MANUS_S, { 0.90f, 2.30f, 0.20f, 0.0f } },
    { 0.14f, PARS_MANUS_S, { 0.74f, 1.70f, 0.26f, 0.0f } },
    { 0.5f, PARS_MANUS_S, { 0.52f, 1.70f, 0.20f, -10.0f } },
    { 0.0f, PARS_MANUS_D, { -0.90f, 2.30f, 0.20f, 0.0f } },
    { 0.14f, PARS_MANUS_D, { -0.74f, 1.84f, 0.32f, 0.0f } },
    { 0.5f, PARS_MANUS_D, { -0.62f, 1.72f, 0.26f, 20.0f } },
    { 0.0f, PARS_PES_S, { 0.28f, 0.18f, 0.02f, 0.0f } },
    { 0.0f, PARS_PES_D, { -0.28f, 0.18f, 0.02f, 0.0f } },
    { 0.0f, PARS_BACULUM, { -0.60f, -0.70f, -0.20f,
        BACULUM_DIRECTIO } },
    { 0.5f, PARS_BACULUM, { -0.05f, -1.0f, 0.10f, BACULUM_DIRECTIO } },
    FINIS
};

/* pilus in aere: genua ad pectus */
hic_manens constans Nota NOTAE_VOLUTIO[] = {
    { 0.0f, PARS_PELVIS, { 0.0f, 0.0f, 0.0f, 0.0f } },
    { 0.36f, PARS_PELVIS, { 0.0f, 0.16f, 0.0f, 0.0f } },
    { 0.75f, PARS_PELVIS, { 0.0f, 0.0f, 0.0f, 0.0f } },
    { 0.0f, PARS_VOLUTIO, { -8.0f, 0.0f, 0.0f, 0.0f } },
    { 0.12f, PARS_VOLUTIO, { 42.0f, 0.0f, 0.0f, 0.0f } },
    { 0.54f, PARS_VOLUTIO, { 312.0f, 0.0f, 0.0f, 0.0f } },
    { 0.75f, PARS_VOLUTIO, { 366.0f, 0.0f, 0.0f, 0.0f } },
    { 0.0f, PARS_TRUNCUS, { 0.0f, 0.0f, 0.0f, 0.0f } },
    { 0.18f, PARS_TRUNCUS, { 26.0f, 0.0f, 0.0f, 0.0f } },
    { 0.52f, PARS_TRUNCUS, { 24.0f, 0.0f, 0.0f, 0.0f } },
    { 0.75f, PARS_TRUNCUS, { 0.0f, 0.0f, 0.0f, 0.0f } },
    { 0.0f, PARS_CAPUT, { 0.0f, 0.0f, 0.0f, 0.0f } },
    { 0.2f, PARS_CAPUT, { 26.0f, 0.0f, 0.0f, 0.0f } },
    { 0.52f, PARS_CAPUT, { 20.0f, 0.0f, 0.0f, 0.0f } },
    { 0.75f, PARS_CAPUT, { 0.0f, 0.0f, 0.0f, 0.0f } },
    { 0.0f, PARS_MANUS_S, { 0.80f, 2.50f, 0.28f, 0.0f } },
    { 0.18f, PARS_MANUS_S, { 0.46f, 1.84f, 0.62f, 0.0f } },
    { 0.52f, PARS_MANUS_S, { 0.46f, 1.84f, 0.62f, 0.0f } },
    { 0.75f, PARS_MANUS_S, { 0.92f, 2.40f, 0.18f, 0.0f } },
    { 0.0f, PARS_MANUS_D, { -0.80f, 2.50f, 0.28f, 0.0f } },
    { 0.18f, PARS_MANUS_D, { -0.46f, 1.84f, 0.62f, 0.0f } },
    { 0.52f, PARS_MANUS_D, { -0.46f, 1.84f, 0.62f, 0.0f } },
    { 0.75f, PARS_MANUS_D, { -0.92f, 2.40f, 0.18f, 0.0f } },
    { 0.0f, PARS_PES_S, { 0.24f, 0.40f, 0.0f, 20.0f } },
    { 0.18f, PARS_PES_S, { 0.22f, 0.98f, 0.32f, 30.0f } },
    { 0.52f, PARS_PES_S, { 0.22f, 0.98f, 0.32f, 30.0f } },
    { 0.75f, PARS_PES_S, { 0.28f, 0.34f, 0.06f, 18.0f } },
    { 0.0f, PARS_PES_D, { -0.24f, 0.40f, 0.0f, 20.0f } },
    { 0.18f, PARS_PES_D, { -0.22f, 0.98f, 0.32f, 30.0f } },
    { 0.52f, PARS_PES_D, { -0.22f, 0.98f, 0.32f, 30.0f } },
    { 0.75f, PARS_PES_D, { -0.28f, 0.34f, -0.10f, 24.0f } },
    FINIS
};

hic_manens constans Nota NOTAE_FLUITAT[] = {
    { 0.0f, PARS_PELVIS, { 0.0f, -0.03f, 0.0f, 0.0f } },
    { 0.6f, PARS_PELVIS, { 0.0f, 0.04f, 0.0f, 0.0f } },
    { 0.0f, PARS_VOLUTIO, { 8.0f, -4.0f, 0.0f, 0.0f } },
    { 0.6f, PARS_VOLUTIO, { 8.0f, 4.0f, 0.0f, 0.0f } },
    { 0.0f, PARS_CAPUT, { -10.0f, 0.0f, 0.0f, 0.0f } },
    { 0.0f, PARS_MANUS_S, { 1.00f, 2.16f, 0.16f, 0.0f } },
    { 0.3f, PARS_MANUS_S, { 0.80f, 2.04f, 0.46f, 0.0f } },
    { 0.6f, PARS_MANUS_S, { 0.52f, 2.10f, 0.58f, 0.0f } },
    { 0.9f, PARS_MANUS_S, { 0.80f, 2.20f, 0.44f, 0.0f } },
    { 0.0f, PARS_MANUS_D, { -1.00f, 2.16f, 0.16f, 0.0f } },
    { 0.3f, PARS_MANUS_D, { -0.80f, 2.04f, 0.46f, 0.0f } },
    { 0.6f, PARS_MANUS_D, { -0.52f, 2.10f, 0.58f, 0.0f } },
    { 0.9f, PARS_MANUS_D, { -0.80f, 2.20f, 0.44f, 0.0f } },
    { 0.0f, PARS_PES_S, { 0.30f, 0.42f, 0.22f, 20.0f } },
    { 0.3f, PARS_PES_S, { 0.46f, 0.30f, 0.0f, 20.0f } },
    { 0.6f, PARS_PES_S, { 0.28f, 0.28f, -0.24f, 40.0f } },
    { 0.9f, PARS_PES_S, { 0.20f, 0.52f, -0.04f, 30.0f } },
    { 0.0f, PARS_PES_D, { -0.28f, 0.28f, -0.24f, 40.0f } },
    { 0.3f, PARS_PES_D, { -0.20f, 0.52f, -0.04f, 30.0f } },
    { 0.6f, PARS_PES_D, { -0.30f, 0.42f, 0.22f, 20.0f } },
    { 0.9f, PARS_PES_D, { -0.46f, 0.30f, 0.0f, 20.0f } },
    { 0.0f, PARS_VENTUS, { 0.0f, 10.0f, 0.0f, 0.0f } },
    FINIS
};

/* ranarum more; corpus pronum, caput extra aquam */
hic_manens constans Nota NOTAE_NATAT[] = {
    { 0.0f, PARS_PELVIS, { 0.0f, 0.10f, 0.0f, 0.0f } },
    { 0.6f, PARS_PELVIS, { 0.0f, 0.18f, 0.0f, 0.0f } },
    { 0.0f, PARS_VOLUTIO, { 80.0f, 0.0f, 0.0f, 0.0f } },
    { 0.45f, PARS_VOLUTIO, { 66.0f, 0.0f, 0.0f, 0.0f } },
    { 0.8f, PARS_VOLUTIO, { 78.0f, 0.0f, 0.0f, 0.0f } },
    { 0.0f, PARS_CAPUT, { -46.0f, 0.0f, 0.0f, 0.0f } },
    { 0.45f, PARS_CAPUT, { -58.0f, 0.0f, 0.0f, 0.0f } },
    { 0.8f, PARS_CAPUT, { -48.0f, 0.0f, 0.0f, 0.0f } },
    { 0.0f, PARS_MANUS_S, { 0.24f, 3.12f, 0.16f, 0.0f } },
    { 0.25f, PARS_MANUS_S, { 0.86f, 2.92f, 0.20f, 0.0f } },
    { 0.45f, PARS_MANUS_S, { 0.94f, 2.22f, 0.32f, 0.0f } },
    { 0.65f, PARS_MANUS_S, { 0.30f, 2.12f, 0.46f, 0.0f } },
    { 0.9f, PARS_MANUS_S, { 0.20f, 2.86f, 0.40f, 0.0f } },
    { 0.0f, PARS_MANUS_D, { -0.24f, 3.12f, 0.16f, 0.0f } },
    { 0.25f, PARS_MANUS_D, { -0.86f, 2.92f, 0.20f, 0.0f } },
    { 0.45f, PARS_MANUS_D, { -0.94f, 2.22f, 0.32f, 0.0f } },
    { 0.65f, PARS_MANUS_D, { -0.30f, 2.12f, 0.46f, 0.0f } },
    { 0.9f, PARS_MANUS_D, { -0.20f, 2.86f, 0.40f, 0.0f } },
    { 0.0f, PARS_PES_S, { 0.18f, 0.22f, -0.10f, 60.0f } },
    { 0.4f, PARS_PES_S, { 0.22f, 0.24f, -0.10f, 60.0f } },
    { 0.65f, PARS_PES_S, { 0.32f, 0.72f, -0.10f, 30.0f } },
    { 0.85f, PARS_PES_S, { 0.68f, 0.46f, -0.10f, 10.0f } },
    { 1.0f, PARS_PES_S, { 0.40f, 0.24f, -0.10f, 50.0f } },
    { 0.0f, PARS_PES_D, { -0.18f, 0.22f, -0.10f, 60.0f } },
    { 0.4f, PARS_PES_D, { -0.22f, 0.24f, -0.10f, 60.0f } },
    { 0.65f, PARS_PES_D, { -0.32f, 0.72f, -0.10f, 30.0f } },
    { 0.85f, PARS_PES_D, { -0.68f, 0.46f, -0.10f, 10.0f } },
    { 1.0f, PARS_PES_D, { -0.40f, 0.24f, -0.10f, 50.0f } },
    { 0.0f, PARS_VENTUS, { 0.0f, 4.0f, -18.0f, 0.0f } },
    FINIS
};

hic_manens constans Nota NOTAE_FUGA[] = {
    { 0.0f, PARS_PELVIS, { 0.0f, -0.10f, -0.06f, 0.0f } },
    { 0.10f, PARS_PELVIS, { 0.0f, 0.02f, 0.10f, 0.0f } },
    { 0.0f, PARS_VOLUTIO, { 12.0f, 0.0f, 0.0f, 0.0f } },
    { 0.10f, PARS_VOLUTIO, { 48.0f, 0.0f, 0.0f, 0.0f } },
    { 0.36f, PARS_VOLUTIO, { 40.0f, 0.0f, 0.0f, 0.0f } },
    { 0.5f, PARS_VOLUTIO, { 18.0f, 0.0f, 0.0f, 0.0f } },
    { 0.0f, PARS_CAPUT, { -8.0f, 0.0f, 0.0f, 0.0f } },
    { 0.10f, PARS_CAPUT, { -34.0f, 0.0f, 0.0f, 0.0f } },
    { 0.5f, PARS_CAPUT, { -12.0f, 0.0f, 0.0f, 0.0f } },
    { 0.0f, PARS_MANUS_S, { 0.56f, 2.00f, 0.50f, 0.0f } },
    { 0.12f, PARS_MANUS_S, { 0.76f, 1.74f, -0.44f, 0.0f } },
    { 0.5f, PARS_MANUS_S, { 0.74f, 1.72f, -0.20f, 0.0f } },
    { 0.0f, PARS_MANUS_D, { -0.56f, 2.00f, 0.50f, 0.0f } },
    { 0.12f, PARS_MANUS_D, { -0.76f, 1.74f, -0.44f, 0.0f } },
    { 0.5f, PARS_MANUS_D, { -0.74f, 1.72f, -0.20f, 0.0f } },
    { 0.0f, PARS_PES_S, { 0.24f, 0.20f, 0.20f, 0.0f } },
    { 0.12f, PARS_PES_S, { 0.22f, 0.42f, -0.52f, 70.0f } },
    { 0.5f, PARS_PES_S, { 0.24f, 0.36f, -0.20f, 40.0f } },
    { 0.0f, PARS_PES_D, { -0.24f, 0.20f, -0.20f, 20.0f } },
    { 0.12f, PARS_PES_D, { -0.22f, 0.62f, -0.30f, 62.0f } },
    { 0.5f, PARS_PES_D, { -0.24f, 0.46f, 0.14f, 12.0f } },
    { 0.0f, PARS_BACULUM, { -0.15f, -0.20f, -1.0f, BACULUM_DIRECTIO } },
    { 0.0f, PARS_VENTUS, { 0.0f, 0.0f, -34.0f, 0.0f } },
    FINIS
};


/* SCANSIO: murus in z 0.60 circiter; manus supra, plantae in muro */
hic_manens constans Nota NOTAE_PENDET[] = {
    { 0.0f, PARS_PELVIS, { 0.0f, 0.0f, 0.02f, 0.0f } },
    { 1.2f, PARS_PELVIS, { 0.0f, -0.035f, 0.0f, 0.0f } },
    { 0.0f, PARS_VOLUTIO, { -4.0f, 0.0f, 0.0f, 0.0f } },
    { 0.0f, PARS_CAPUT, { -14.0f, 0.0f, 0.0f, 0.0f } },
    { 0.7f, PARS_CAPUT, { -12.0f, 16.0f, 0.0f, 0.0f } },
    { 1.7f, PARS_CAPUT, { -20.0f, -14.0f, 0.0f, 0.0f } },
    { 0.0f, PARS_MANUS_S, { 0.52f, 2.96f, 0.46f, -20.0f } },
    { 1.2f, PARS_MANUS_S, { 0.52f, 2.99f, 0.47f, -20.0f } },
    { 0.0f, PARS_MANUS_D, { -0.52f, 2.96f, 0.46f, -20.0f } },
    { 1.2f, PARS_MANUS_D, { -0.52f, 2.99f, 0.47f, -20.0f } },
    { 0.0f, PARS_PES_S, { 0.34f, 0.62f, 0.38f, -46.0f } },
    { 0.0f, PARS_PES_D, { -0.32f, 0.44f, 0.36f, -46.0f } },
    FINIS
};

/* humi ad focum sedet, genibus flexis, manibus in genibus; ignem
 * spectat, interdum caelum. Cyclum qui nominat ambulator_pernox est */
hic_manens constans Nota NOTAE_SEDET[] = {
    { 0.0f, PARS_PELVIS, { 0.0f, -0.900f, -0.10f, 0.0f } },
    { 2.0f, PARS_PELVIS, { 0.0f, -0.912f, -0.10f, 0.0f } },
    { 0.0f, PARS_VOLUTIO, { -6.0f, 0.0f, 0.0f, 0.0f } },
    { 0.0f, PARS_TRUNCUS, { 13.0f, 0.0f, 0.0f, 0.0f } },
    { 2.0f, PARS_TRUNCUS, { 16.0f, 0.0f, 0.0f, 0.0f } },
    { 0.0f, PARS_CAPUT, { 4.0f, 0.0f, 0.0f, 0.0f } },
    { 1.3f, PARS_CAPUT, { 6.0f, 10.0f, 2.0f, 0.0f } },
    { 2.2f, PARS_CAPUT, { -14.0f, 4.0f, 0.0f, 0.0f } },
    { 3.0f, PARS_CAPUT, { -14.0f, -8.0f, 0.0f, 0.0f } },
    { 0.0f, PARS_MANUS_S, { 0.34f, 1.62f, 0.62f, -10.0f } },
    { 0.0f, PARS_MANUS_D, { -0.34f, 1.62f, 0.62f, -10.0f } },
    { 0.0f, PARS_PES_S, { 0.30f, 0.18f, 0.56f, 0.0f } },
    { 0.0f, PARS_PES_D, { -0.26f, 0.18f, 0.66f, 0.0f } },
    FINIS
};

hic_manens constans Nota NOTAE_PREHENDIT[] = {
    { 0.0f, PARS_PELVIS, { 0.0f, -0.06f, -0.14f, 0.0f } },
    { 0.2f, PARS_PELVIS, { 0.0f, -0.10f, 0.08f, 0.0f } },
    { 0.5f, PARS_PELVIS, { 0.0f, 0.0f, 0.02f, 0.0f } },
    { 0.0f, PARS_VOLUTIO, { 14.0f, 0.0f, 0.0f, 0.0f } },
    { 0.2f, PARS_VOLUTIO, { -12.0f, 0.0f, 0.0f, 0.0f } },
    { 0.5f, PARS_VOLUTIO, { -4.0f, 0.0f, 0.0f, 0.0f } },
    { 0.0f, PARS_CAPUT, { -20.0f, 0.0f, 0.0f, 0.0f } },
    { 0.5f, PARS_CAPUT, { -14.0f, 0.0f, 0.0f, 0.0f } },
    { 0.0f, PARS_MANUS_S, { 0.50f, 2.60f, 0.56f, 0.0f } },
    { 0.14f, PARS_MANUS_S, { 0.52f, 2.98f, 0.46f, -20.0f } },
    { 0.0f, PARS_MANUS_D, { -0.50f, 2.60f, 0.56f, 0.0f } },
    { 0.14f, PARS_MANUS_D, { -0.52f, 2.98f, 0.46f, -20.0f } },
    { 0.0f, PARS_PES_S, { 0.28f, 0.30f, -0.10f, 20.0f } },
    { 0.24f, PARS_PES_S, { 0.34f, 0.62f, 0.38f, -46.0f } },
    { 0.0f, PARS_PES_D, { -0.28f, 0.26f, -0.18f, 26.0f } },
    { 0.3f, PARS_PES_D, { -0.32f, 0.44f, 0.36f, -46.0f } },
    FINIS
};

hic_manens constans Nota NOTAE_SCANDIT[] = {
    { 0.0f, PARS_PELVIS, { 0.05f, 0.0f, 0.04f, 0.0f } },
    { 0.25f, PARS_PELVIS, { 0.0f, 0.05f, 0.02f, 0.0f } },
    { 0.5f, PARS_PELVIS, { -0.05f, 0.0f, 0.04f, 0.0f } },
    { 0.75f, PARS_PELVIS, { 0.0f, 0.05f, 0.02f, 0.0f } },
    { 0.0f, PARS_VOLUTIO, { -2.0f, 8.0f, -6.0f, 0.0f } },
    { 0.5f, PARS_VOLUTIO, { -2.0f, -8.0f, 6.0f, 0.0f } },
    { 0.0f, PARS_CAPUT, { -20.0f, 8.0f, 0.0f, 0.0f } },
    { 0.5f, PARS_CAPUT, { -20.0f, -8.0f, 0.0f, 0.0f } },
    /* manus: ansam tenet et cum muro descendit, deinde rapitur */
    { 0.0f, PARS_MANUS_S, { 0.52f, 3.04f, 0.40f, -20.0f } },
    { 0.6f, PARS_MANUS_S, { 0.42f, 2.38f, 0.50f, -30.0f } },
    { 0.8f, PARS_MANUS_S, { 0.46f, 2.72f, 0.30f, 0.0f } },
    { 0.0f, PARS_MANUS_D, { -0.42f, 2.48f, 0.49f, -30.0f } },
    { 0.1f, PARS_MANUS_D, { -0.42f, 2.38f, 0.50f, -30.0f } },
    { 0.3f, PARS_MANUS_D, { -0.46f, 2.72f, 0.30f, 0.0f } },
    { 0.5f, PARS_MANUS_D, { -0.52f, 3.04f, 0.40f, -20.0f } },
    { 0.0f, PARS_PES_S, { 0.32f, 0.44f, 0.36f, -40.0f } },
    { 0.1f, PARS_PES_S, { 0.32f, 0.34f, 0.35f, -36.0f } },
    { 0.3f, PARS_PES_S, { 0.38f, 0.74f, 0.20f, -10.0f } },
    { 0.5f, PARS_PES_S, { 0.34f, 1.00f, 0.38f, -50.0f } },
    { 0.0f, PARS_PES_D, { -0.34f, 1.00f, 0.38f, -50.0f } },
    { 0.6f, PARS_PES_D, { -0.32f, 0.34f, 0.35f, -36.0f } },
    { 0.8f, PARS_PES_D, { -0.38f, 0.74f, 0.20f, -10.0f } },
    FINIS
};

/* ad sinistram (+x); dextra per speculum */
hic_manens constans Nota NOTAE_REPIT[] = {
    { 0.0f, PARS_PELVIS, { -0.08f, 0.0f, 0.02f, 0.0f } },
    { 0.45f, PARS_PELVIS, { 0.08f, -0.03f, 0.02f, 0.0f } },
    { 0.0f, PARS_VOLUTIO, { -4.0f, 0.0f, 3.0f, 0.0f } },
    { 0.45f, PARS_VOLUTIO, { -4.0f, 0.0f, -5.0f, 0.0f } },
    { 0.0f, PARS_CAPUT, { -10.0f, 32.0f, 0.0f, 0.0f } },
    { 0.0f, PARS_MANUS_S, { 0.34f, 2.96f, 0.44f, -20.0f } },
    { 0.2f, PARS_MANUS_S, { 0.56f, 2.88f, 0.34f, 0.0f } },
    { 0.4f, PARS_MANUS_S, { 0.66f, 2.92f, 0.44f, -20.0f } },
    { 0.0f, PARS_MANUS_D, { -0.52f, 2.96f, 0.44f, -20.0f } },
    { 0.45f, PARS_MANUS_D, { -0.62f, 2.92f, 0.44f, -20.0f } },
    { 0.65f, PARS_MANUS_D, { -0.48f, 2.86f, 0.34f, 0.0f } },
    { 0.0f, PARS_PES_S, { 0.26f, 0.52f, 0.36f, -46.0f } },
    { 0.2f, PARS_PES_S, { 0.44f, 0.66f, 0.26f, -30.0f } },
    { 0.4f, PARS_PES_S, { 0.56f, 0.52f, 0.36f, -46.0f } },
    { 0.0f, PARS_PES_D, { -0.24f, 0.46f, 0.36f, -46.0f } },
    { 0.45f, PARS_PES_D, { -0.50f, 0.46f, 0.36f, -46.0f } },
    { 0.65f, PARS_PES_D, { -0.36f, 0.60f, 0.26f, -30.0f } },
    FINIS
};

hic_manens constans Nota NOTAE_PROSILIT[] = {
    { 0.0f, PARS_PELVIS, { 0.0f, 0.0f, 0.02f, 0.0f } },
    { 0.16f, PARS_PELVIS, { 0.0f, -0.20f, -0.04f, 0.0f } },
    { 0.34f, PARS_PELVIS, { 0.0f, 0.10f, 0.04f, 0.0f } },
    { 0.67f, PARS_PELVIS, { 0.0f, 0.0f, 0.02f, 0.0f } },
    { 0.0f, PARS_VOLUTIO, { -4.0f, 0.0f, 0.0f, 0.0f } },
    { 0.0f, PARS_CAPUT, { -22.0f, 0.0f, 0.0f, 0.0f } },
    { 0.34f, PARS_CAPUT, { -30.0f, 0.0f, 0.0f, 0.0f } },
    { 0.67f, PARS_CAPUT, { -14.0f, 0.0f, 0.0f, 0.0f } },
    { 0.0f, PARS_MANUS_S, { 0.52f, 2.96f, 0.46f, -20.0f } },
    { 0.18f, PARS_MANUS_S, { 0.42f, 2.86f, 0.52f, -20.0f } },
    { 0.38f, PARS_MANUS_S, { 0.32f, 3.14f, 0.18f, 0.0f } },
    { 0.67f, PARS_MANUS_S, { 0.52f, 2.96f, 0.46f, -20.0f } },
    { 0.0f, PARS_MANUS_D, { -0.52f, 2.96f, 0.46f, -20.0f } },
    { 0.18f, PARS_MANUS_D, { -0.42f, 2.86f, 0.52f, -20.0f } },
    { 0.38f, PARS_MANUS_D, { -0.32f, 3.14f, 0.18f, 0.0f } },
    { 0.67f, PARS_MANUS_D, { -0.52f, 2.96f, 0.46f, -20.0f } },
    { 0.0f, PARS_PES_S, { 0.34f, 0.62f, 0.38f, -46.0f } },
    { 0.18f, PARS_PES_S, { 0.34f, 0.62f, 0.38f, -40.0f } },
    { 0.36f, PARS_PES_S, { 0.26f, 0.22f, 0.06f, 40.0f } },
    { 0.67f, PARS_PES_S, { 0.34f, 0.62f, 0.38f, -46.0f } },
    { 0.0f, PARS_PES_D, { -0.32f, 0.44f, 0.36f, -46.0f } },
    { 0.18f, PARS_PES_D, { -0.32f, 0.44f, 0.36f, -40.0f } },
    { 0.36f, PARS_PES_D, { -0.26f, 0.24f, -0.10f, 50.0f } },
    { 0.67f, PARS_PES_D, { -0.32f, 0.44f, 0.36f, -46.0f } },
    { 0.0f, PARS_VENTUS, { 0.0f, -10.0f, 0.0f, 0.0f } },
    FINIS
};

/* mundus corpus sursum et super oram fert; hic membra sola */
hic_manens constans Nota NOTAE_EMERGIT[] = {
    { 0.0f, PARS_PELVIS, { 0.0f, 0.0f, 0.02f, 0.0f } },
    { 0.55f, PARS_PELVIS, { 0.0f, 0.0f, 0.10f, 0.0f } },
    { 0.85f, PARS_PELVIS, { 0.0f, -0.34f, 0.0f, 0.0f } },
    { 1.3f, PARS_PELVIS, { -0.02f, -0.015f, 0.0f, 0.0f } },
    { 0.0f, PARS_VOLUTIO, { -4.0f, 0.0f, 0.0f, 0.0f } },
    { 0.5f, PARS_VOLUTIO, { 34.0f, 0.0f, 0.0f, 0.0f } },
    { 0.85f, PARS_VOLUTIO, { 34.0f, 0.0f, 0.0f, 0.0f } },
    { 1.3f, PARS_VOLUTIO, { 0.0f, 0.0f, 0.0f, 0.0f } },
    { 0.0f, PARS_CAPUT, { -16.0f, 0.0f, 0.0f, 0.0f } },
    { 0.8f, PARS_CAPUT, { -20.0f, 0.0f, 0.0f, 0.0f } },
    { 1.3f, PARS_CAPUT, { 0.0f, 0.0f, 0.0f, 0.0f } },
    { 0.0f, PARS_MANUS_S, { 0.52f, 2.96f, 0.46f, -20.0f } },
    { 0.3f, PARS_MANUS_S, { 0.44f, 2.30f, 0.54f, -60.0f } },
    { 0.6f, PARS_MANUS_S, { 0.50f, 1.66f, 0.24f, -50.0f } },
    { 0.9f, PARS_MANUS_S, { 0.56f, 1.66f, 0.34f, -20.0f } },
    { 1.3f, PARS_MANUS_S, { 0.52f, 1.70f, 0.20f, -10.0f } },
    { 0.0f, PARS_MANUS_D, { -0.52f, 2.96f, 0.46f, -20.0f } },
    { 0.3f, PARS_MANUS_D, { -0.44f, 2.30f, 0.54f, -60.0f } },
    { 0.6f, PARS_MANUS_D, { -0.50f, 1.66f, 0.24f, -50.0f } },
    { 0.9f, PARS_MANUS_D, { -0.56f, 1.66f, 0.34f, -20.0f } },
    { 1.3f, PARS_MANUS_D, { -0.58f, 1.70f, 0.20f, -8.0f } },
    { 0.0f, PARS_PES_S, { 0.34f, 0.62f, 0.38f, -46.0f } },
    { 0.4f, PARS_PES_S, { 0.28f, 0.34f, -0.10f, 30.0f } },
    { 0.7f, PARS_PES_S, { 0.30f, 0.62f, 0.30f, 0.0f } },
    { 0.9f, PARS_PES_S, { 0.27f, 0.18f, 0.20f, 0.0f } },
    { 1.3f, PARS_PES_S, { 0.27f, 0.18f, 0.0f, 0.0f } },
    { 0.0f, PARS_PES_D, { -0.32f, 0.44f, 0.36f, -46.0f } },
    { 0.4f, PARS_PES_D, { -0.28f, 0.28f, -0.20f, 40.0f } },
    { 0.8f, PARS_PES_D, { -0.28f, 0.24f, -0.34f, 46.0f } },
    { 1.1f, PARS_PES_D, { -0.27f, 0.24f, -0.10f, 10.0f } },
    { 1.3f, PARS_PES_D, { -0.27f, 0.18f, 0.04f, 0.0f } },
    FINIS
};


/* PUGNA: baculum telum est */

/* a dextra ad sinistram, per frontem */
hic_manens constans Nota NOTAE_ICTUS_PRIMUS[] = {
    { 0.0f, PARS_PELVIS, { -0.03f, -0.06f, -0.04f, 0.0f } },
    { 0.20f, PARS_PELVIS, { 0.03f, -0.10f, 0.12f, 0.0f } },
    { 0.5f, PARS_PELVIS, { 0.0f, -0.03f, 0.0f, 0.0f } },
    { 0.0f, PARS_VOLUTIO, { 2.0f, -20.0f, 0.0f, 0.0f } },
    { 0.12f, PARS_VOLUTIO, { 4.0f, -26.0f, 0.0f, 0.0f } },
    { 0.24f, PARS_VOLUTIO, { 8.0f, 26.0f, 0.0f, 0.0f } },
    { 0.5f, PARS_VOLUTIO, { 2.0f, 6.0f, 0.0f, 0.0f } },
    { 0.0f, PARS_TRUNCUS, { 0.0f, -14.0f, 0.0f, 0.0f } },
    { 0.12f, PARS_TRUNCUS, { 0.0f, -22.0f, 0.0f, 0.0f } },
    { 0.24f, PARS_TRUNCUS, { 8.0f, 26.0f, 0.0f, 0.0f } },
    { 0.5f, PARS_TRUNCUS, { 2.0f, 4.0f, 0.0f, 0.0f } },
    { 0.0f, PARS_CAPUT, { 0.0f, 28.0f, 0.0f, 0.0f } },
    { 0.24f, PARS_CAPUT, { -8.0f, -40.0f, 0.0f, 0.0f } },
    { 0.5f, PARS_CAPUT, { 0.0f, -6.0f, 0.0f, 0.0f } },
    { 0.0f, PARS_MANUS_D, { -0.88f, 2.24f, 0.14f, 0.0f } },
    { 0.12f, PARS_MANUS_D, { -0.92f, 2.34f, -0.10f, 0.0f } },
    { 0.20f, PARS_MANUS_D, { -0.50f, 2.10f, 0.72f, 0.0f } },
    { 0.27f, PARS_MANUS_D, { 0.12f, 2.02f, 0.58f, 0.0f } },
    { 0.5f, PARS_MANUS_D, { -0.46f, 1.80f, 0.44f, 0.0f } },
    { 0.0f, PARS_MANUS_S, { 0.60f, 1.90f, 0.40f, 0.0f } },
    { 0.24f, PARS_MANUS_S, { 0.76f, 1.80f, -0.30f, 0.0f } },
    { 0.5f, PARS_MANUS_S, { 0.56f, 1.70f, 0.18f, 0.0f } },
    { 0.0f, PARS_PES_S, { 0.30f, 0.18f, 0.16f, 0.0f } },
    { 0.0f, PARS_PES_D, { -0.30f, 0.18f, -0.18f, 12.0f } },
    { 0.12f, PARS_PES_D, { -0.30f, 0.20f, -0.20f, 20.0f } },
    { 0.22f, PARS_PES_D, { -0.30f, 0.18f, 0.20f, 0.0f } },
    { 0.5f, PARS_PES_D, { -0.27f, 0.18f, 0.08f, 0.0f } },
    { 0.0f, PARS_BACULUM, { -0.8f, 0.3f, -0.5f, BACULUM_DIRECTIO } },
    { 0.12f, PARS_BACULUM, { -0.7f, 0.3f, -0.8f, BACULUM_DIRECTIO } },
    { 0.17f, PARS_BACULUM, { -1.0f, 0.05f, 0.3f, BACULUM_DIRECTIO } },
    { 0.22f, PARS_BACULUM, { 0.0f, -0.05f, 1.0f, BACULUM_DIRECTIO } },
    { 0.28f, PARS_BACULUM, { 0.95f, -0.1f, 0.2f, BACULUM_DIRECTIO } },
    { 0.36f, PARS_BACULUM, { 0.8f, 0.1f, -0.3f, BACULUM_DIRECTIO } },
    { 0.5f, PARS_BACULUM, { 0.2f, -0.6f, 0.7f, BACULUM_DIRECTIO } },
    FINIS
};

/* retro: a sinistra ad dextram, paulum sursum */
hic_manens constans Nota NOTAE_ICTUS_ALTER[] = {
    { 0.0f, PARS_PELVIS, { 0.03f, -0.08f, 0.02f, 0.0f } },
    { 0.22f, PARS_PELVIS, { -0.03f, -0.08f, 0.12f, 0.0f } },
    { 0.5f, PARS_PELVIS, { 0.0f, -0.03f, 0.0f, 0.0f } },
    { 0.0f, PARS_VOLUTIO, { 6.0f, 24.0f, 0.0f, 0.0f } },
    { 0.12f, PARS_VOLUTIO, { 8.0f, 30.0f, 0.0f, 0.0f } },
    { 0.24f, PARS_VOLUTIO, { 4.0f, -26.0f, 0.0f, 0.0f } },
    { 0.5f, PARS_VOLUTIO, { 2.0f, -6.0f, 0.0f, 0.0f } },
    { 0.0f, PARS_TRUNCUS, { 6.0f, 20.0f, 0.0f, 0.0f } },
    { 0.12f, PARS_TRUNCUS, { 8.0f, 26.0f, 0.0f, 0.0f } },
    { 0.24f, PARS_TRUNCUS, { 0.0f, -22.0f, 0.0f, 0.0f } },
    { 0.5f, PARS_TRUNCUS, { 2.0f, -4.0f, 0.0f, 0.0f } },
    { 0.0f, PARS_CAPUT, { -6.0f, -38.0f, 0.0f, 0.0f } },
    { 0.24f, PARS_CAPUT, { -4.0f, 34.0f, 0.0f, 0.0f } },
    { 0.5f, PARS_CAPUT, { 0.0f, 6.0f, 0.0f, 0.0f } },
    { 0.0f, PARS_MANUS_D, { 0.14f, 2.04f, 0.56f, 0.0f } },
    { 0.12f, PARS_MANUS_D, { 0.20f, 2.00f, 0.50f, 0.0f } },
    { 0.21f, PARS_MANUS_D, { -0.42f, 2.20f, 0.76f, 0.0f } },
    { 0.28f, PARS_MANUS_D, { -0.98f, 2.50f, 0.28f, 0.0f } },
    { 0.5f, PARS_MANUS_D, { -0.66f, 1.86f, 0.40f, 0.0f } },
    { 0.0f, PARS_MANUS_S, { 0.74f, 1.80f, -0.24f, 0.0f } },
    { 0.24f, PARS_MANUS_S, { 0.60f, 1.90f, 0.44f, 0.0f } },
    { 0.5f, PARS_MANUS_S, { 0.56f, 1.70f, 0.18f, 0.0f } },
    { 0.0f, PARS_PES_S, { 0.30f, 0.18f, -0.14f, 8.0f } },
    { 0.12f, PARS_PES_S, { 0.30f, 0.20f, -0.16f, 18.0f } },
    { 0.22f, PARS_PES_S, { 0.30f, 0.18f, 0.24f, 0.0f } },
    { 0.5f, PARS_PES_S, { 0.27f, 0.18f, 0.04f, 0.0f } },
    { 0.0f, PARS_PES_D, { -0.29f, 0.18f, 0.18f, 0.0f } },
    { 0.5f, PARS_PES_D, { -0.27f, 0.18f, 0.08f, 0.0f } },
    { 0.0f, PARS_BACULUM, { 0.9f, -0.1f, -0.2f, BACULUM_DIRECTIO } },
    { 0.12f, PARS_BACULUM, { 0.8f, -0.1f, -0.6f, BACULUM_DIRECTIO } },
    { 0.17f, PARS_BACULUM, { 0.9f, -0.1f, 0.4f, BACULUM_DIRECTIO } },
    { 0.22f, PARS_BACULUM, { 0.0f, 0.0f, 1.0f, BACULUM_DIRECTIO } },
    { 0.28f, PARS_BACULUM, { -0.95f, 0.3f, 0.2f, BACULUM_DIRECTIO } },
    { 0.38f, PARS_BACULUM, { -0.8f, 0.4f, -0.4f, BACULUM_DIRECTIO } },
    { 0.5f, PARS_BACULUM, { -0.4f, -0.6f, 0.5f, BACULUM_DIRECTIO } },
    FINIS
};

/* ambabus manibus desuper */
hic_manens constans Nota NOTAE_ICTUS_TERTIUS[] = {
    { 0.0f, PARS_PELVIS, { 0.0f, -0.06f, 0.0f, 0.0f } },
    { 0.20f, PARS_PELVIS, { 0.0f, 0.05f, -0.06f, 0.0f } },
    { 0.36f, PARS_PELVIS, { 0.0f, -0.26f, 0.16f, 0.0f } },
    { 0.50f, PARS_PELVIS, { 0.0f, -0.26f, 0.16f, 0.0f } },
    { 0.75f, PARS_PELVIS, { 0.0f, -0.02f, 0.0f, 0.0f } },
    { 0.0f, PARS_VOLUTIO, { 0.0f, 0.0f, 0.0f, 0.0f } },
    { 0.20f, PARS_VOLUTIO, { -14.0f, 0.0f, 0.0f, 0.0f } },
    { 0.36f, PARS_VOLUTIO, { 26.0f, 0.0f, 0.0f, 0.0f } },
    { 0.50f, PARS_VOLUTIO, { 24.0f, 0.0f, 0.0f, 0.0f } },
    { 0.75f, PARS_VOLUTIO, { 0.0f, 0.0f, 0.0f, 0.0f } },
    { 0.20f, PARS_TRUNCUS, { -14.0f, 0.0f, 0.0f, 0.0f } },
    { 0.36f, PARS_TRUNCUS, { 20.0f, 0.0f, 0.0f, 0.0f } },
    { 0.50f, PARS_TRUNCUS, { 18.0f, 0.0f, 0.0f, 0.0f } },
    { 0.75f, PARS_TRUNCUS, { 0.0f, 0.0f, 0.0f, 0.0f } },
    { 0.20f, PARS_CAPUT, { 10.0f, 0.0f, 0.0f, 0.0f } },
    { 0.36f, PARS_CAPUT, { -26.0f, 0.0f, 0.0f, 0.0f } },
    { 0.75f, PARS_CAPUT, { 0.0f, 0.0f, 0.0f, 0.0f } },
    { 0.0f, PARS_MANUS_D, { -0.40f, 2.10f, 0.52f, 0.0f } },
    { 0.20f, PARS_MANUS_D, { -0.22f, 3.12f, 0.10f, 0.0f } },
    { 0.27f, PARS_MANUS_D, { -0.18f, 3.00f, 0.44f, 0.0f } },
    { 0.36f, PARS_MANUS_D, { -0.14f, 1.94f, 0.66f, 0.0f } },
    { 0.50f, PARS_MANUS_D, { -0.14f, 1.92f, 0.66f, 0.0f } },
    { 0.75f, PARS_MANUS_D, { -0.62f, 1.76f, 0.32f, 0.0f } },
    { 0.0f, PARS_MANUS_S, { 0.40f, 2.10f, 0.52f, 0.0f } },
    { 0.20f, PARS_MANUS_S, { 0.14f, 3.06f, 0.02f, 0.0f } },
    { 0.27f, PARS_MANUS_S, { 0.12f, 2.98f, 0.40f, 0.0f } },
    { 0.36f, PARS_MANUS_S, { 0.10f, 1.98f, 0.60f, 0.0f } },
    { 0.50f, PARS_MANUS_S, { 0.10f, 1.96f, 0.60f, 0.0f } },
    { 0.75f, PARS_MANUS_S, { 0.54f, 1.70f, 0.18f, 0.0f } },
    { 0.0f, PARS_PES_S, { 0.28f, 0.18f, 0.0f, 0.0f } },
    { 0.20f, PARS_PES_S, { 0.29f, 0.34f, 0.18f, -12.0f } },
    { 0.32f, PARS_PES_S, { 0.30f, 0.18f, 0.38f, 0.0f } },
    { 0.50f, PARS_PES_S, { 0.30f, 0.18f, 0.38f, 0.0f } },
    { 0.75f, PARS_PES_S, { 0.27f, 0.18f, 0.0f, 0.0f } },
    { 0.0f, PARS_PES_D, { -0.29f, 0.18f, -0.10f, 0.0f } },
    { 0.36f, PARS_PES_D, { -0.29f, 0.22f, -0.22f, 26.0f } },
    { 0.75f, PARS_PES_D, { -0.27f, 0.18f, 0.06f, 0.0f } },
    { 0.0f, PARS_BACULUM, { 0.1f, 0.5f, 0.8f, BACULUM_DIRECTIO } },
    { 0.20f, PARS_BACULUM, { 0.0f, 0.35f, -1.0f, BACULUM_DIRECTIO } },
    { 0.27f, PARS_BACULUM, { 0.0f, 1.0f, 0.2f, BACULUM_DIRECTIO } },
    { 0.36f, PARS_BACULUM, { 0.0f, -0.42f, 1.0f, BACULUM_DIRECTIO } },
    { 0.50f, PARS_BACULUM, { 0.0f, -0.42f, 1.0f, BACULUM_DIRECTIO } },
    { 0.75f, PARS_BACULUM, { -0.1f, -0.9f, 0.3f, BACULUM_DIRECTIO } },
    FINIS
};

/* genua contracta, baculum ambabus manibus deorsum */
hic_manens constans Nota NOTAE_IMPRESSIO_PARAT[] = {
    { 0.0f, PARS_VOLUTIO, { 0.0f, 0.0f, 0.0f, 0.0f } },
    { 0.16f, PARS_VOLUTIO, { -10.0f, 0.0f, 0.0f, 0.0f } },
    { 0.16f, PARS_CAPUT, { 18.0f, 0.0f, 0.0f, 0.0f } },
    { 0.0f, PARS_MANUS_D, { -0.70f, 2.30f, 0.40f, 0.0f } },
    { 0.16f, PARS_MANUS_D, { -0.14f, 3.06f, 0.24f, 0.0f } },
    { 0.0f, PARS_MANUS_S, { 0.70f, 2.30f, 0.40f, 0.0f } },
    { 0.16f, PARS_MANUS_S, { 0.14f, 2.94f, 0.26f, 0.0f } },
    { 0.0f, PARS_PES_S, { 0.28f, 0.40f, 0.0f, 20.0f } },
    { 0.16f, PARS_PES_S, { 0.30f, 0.80f, 0.14f, 20.0f } },
    { 0.0f, PARS_PES_D, { -0.28f, 0.40f, 0.0f, 20.0f } },
    { 0.16f, PARS_PES_D, { -0.30f, 0.80f, 0.06f, 20.0f } },
    { 0.0f, PARS_BACULUM, { 0.0f, 0.0f, 1.0f, BACULUM_DIRECTIO } },
    { 0.16f, PARS_BACULUM, { 0.0f, -1.0f, 0.12f, BACULUM_DIRECTIO } },
    { 0.0f, PARS_VENTUS, { 0.0f, -8.0f, 0.0f, 0.0f } },
    FINIS
};

hic_manens constans Nota NOTAE_IMPRESSIO_CADIT[] = {
    { 0.0f, PARS_VOLUTIO, { -4.0f, 0.0f, 0.0f, 0.0f } },
    { 0.0f, PARS_CAPUT, { 22.0f, 0.0f, 0.0f, 0.0f } },
    { 0.0f, PARS_MANUS_D, { -0.12f, 2.24f, 0.62f, 0.0f } },
    { 0.0f, PARS_MANUS_S, { 0.12f, 2.40f, 0.60f, 0.0f } },
    { 0.0f, PARS_PES_S, { 0.32f, 0.74f, -0.06f, 40.0f } },
    { 0.0f, PARS_PES_D, { -0.32f, 0.68f, -0.12f, 44.0f } },
    { 0.0f, PARS_BACULUM, { 0.0f, -1.0f, 0.08f, BACULUM_DIRECTIO } },
    { 0.0f, PARS_VENTUS, { 0.0f, 40.0f, 0.0f, 0.0f } },
    FINIS
};

hic_manens constans Nota NOTAE_IMPRESSIO_FERIT[] = {
    { 0.0f, PARS_PELVIS, { 0.0f, -0.44f, -0.04f, 0.0f } },
    { 0.20f, PARS_PELVIS, { 0.0f, -0.40f, -0.04f, 0.0f } },
    { 0.45f, PARS_PELVIS, { 0.0f, -0.03f, 0.0f, 0.0f } },
    { 0.0f, PARS_VOLUTIO, { 24.0f, 0.0f, 0.0f, 0.0f } },
    { 0.20f, PARS_VOLUTIO, { 20.0f, 0.0f, 0.0f, 0.0f } },
    { 0.45f, PARS_VOLUTIO, { 0.0f, 0.0f, 0.0f, 0.0f } },
    { 0.0f, PARS_CAPUT, { -4.0f, 0.0f, 0.0f, 0.0f } },
    { 0.0f, PARS_MANUS_D, { -0.12f, 2.02f, 0.62f, 0.0f } },
    { 0.20f, PARS_MANUS_D, { -0.12f, 2.02f, 0.62f, 0.0f } },
    { 0.45f, PARS_MANUS_D, { -0.62f, 1.74f, 0.28f, 0.0f } },
    { 0.0f, PARS_MANUS_S, { 0.12f, 2.16f, 0.62f, 0.0f } },
    { 0.20f, PARS_MANUS_S, { 0.12f, 2.16f, 0.62f, 0.0f } },
    { 0.45f, PARS_MANUS_S, { 0.54f, 1.70f, 0.18f, 0.0f } },
    { 0.0f, PARS_PES_S, { 0.42f, 0.18f, 0.06f, 0.0f } },
    { 0.24f, PARS_PES_S, { 0.42f, 0.18f, 0.06f, 0.0f } },
    { 0.45f, PARS_PES_S, { 0.28f, 0.18f, 0.0f, 0.0f } },
    { 0.0f, PARS_PES_D, { -0.42f, 0.18f, -0.04f, 0.0f } },
    { 0.24f, PARS_PES_D, { -0.42f, 0.18f, -0.04f, 0.0f } },
    { 0.45f, PARS_PES_D, { -0.28f, 0.18f, 0.04f, 0.0f } },
    { 0.0f, PARS_BACULUM, { 0.0f, -0.8f, 0.60f, BACULUM_DIRECTIO } },
    { 0.20f, PARS_BACULUM, { 0.0f, -0.8f, 0.60f, BACULUM_DIRECTIO } },
    { 0.45f, PARS_BACULUM, { -0.1f, -1.0f, 0.2f, BACULUM_DIRECTIO } },
    FINIS
};

hic_manens constans Nota NOTAE_LAESUS[] = {
    { 0.0f, PARS_PELVIS, { 0.0f, 0.0f, 0.0f, 0.0f } },
    { 0.08f, PARS_PELVIS, { 0.0f, -0.10f, -0.16f, 0.0f } },
    { 0.32f, PARS_PELVIS, { 0.0f, -0.02f, 0.0f, 0.0f } },
    { 0.0f, PARS_VOLUTIO, { 0.0f, 0.0f, 0.0f, 0.0f } },
    { 0.08f, PARS_VOLUTIO, { -18.0f, 12.0f, 0.0f, 0.0f } },
    { 0.32f, PARS_VOLUTIO, { 0.0f, 0.0f, 0.0f, 0.0f } },
    { 0.08f, PARS_TRUNCUS, { 22.0f, 0.0f, 0.0f, 0.0f } },
    { 0.32f, PARS_TRUNCUS, { 2.0f, 0.0f, 0.0f, 0.0f } },
    { 0.08f, PARS_CAPUT, { -20.0f, -10.0f, 8.0f, 0.0f } },
    { 0.32f, PARS_CAPUT, { 0.0f, 0.0f, 0.0f, 0.0f } },
    { 0.0f, PARS_MANUS_S, { 0.56f, 1.70f, 0.20f, 0.0f } },
    { 0.08f, PARS_MANUS_S, { 0.86f, 2.16f, 0.40f, 0.0f } },
    { 0.32f, PARS_MANUS_S, { 0.54f, 1.70f, 0.18f, 0.0f } },
    { 0.0f, PARS_MANUS_D, { -0.62f, 1.74f, 0.26f, 0.0f } },
    { 0.08f, PARS_MANUS_D, { -0.88f, 2.14f, 0.38f, 0.0f } },
    { 0.32f, PARS_MANUS_D, { -0.62f, 1.74f, 0.26f, 0.0f } },
    { 0.0f, PARS_PES_S, { 0.27f, 0.18f, 0.12f, 0.0f } },
    { 0.0f, PARS_PES_D, { -0.28f, 0.18f, -0.02f, 0.0f } },
    { 0.10f, PARS_PES_D, { -0.28f, 0.20f, -0.28f, 14.0f } },
    { 0.32f, PARS_PES_D, { -0.27f, 0.18f, 0.0f, 0.0f } },
    { 0.0f, PARS_BACULUM, { -0.2f, -0.9f, 0.3f, BACULUM_DIRECTIO } },
    { 0.08f, PARS_BACULUM, { -0.7f, -0.2f, 0.7f, BACULUM_DIRECTIO } },
    { 0.32f, PARS_BACULUM, { -0.1f, -1.0f, 0.2f, BACULUM_DIRECTIO } },
    FINIS
};

/* in latus dextrum, ne sarcina humum penetret: in genua, deinde prona
 * paene iacet */
hic_manens constans Nota NOTAE_IACET[] = {
    { 0.0f, PARS_PELVIS, { 0.0f, 0.0f, 0.0f, 0.0f } },
    { 0.28f, PARS_PELVIS, { 0.0f, -0.52f, 0.0f, 0.0f } },
    { 0.58f, PARS_PELVIS, { 0.0f, -0.84f, 0.10f, 0.0f } },
    { 0.68f, PARS_PELVIS, { 0.0f, -0.80f, 0.10f, 0.0f } },
    { 0.80f, PARS_PELVIS, { 0.0f, -0.84f, 0.10f, 0.0f } },
    { 0.0f, PARS_VOLUTIO, { -8.0f, 0.0f, 0.0f, 0.0f } },
    { 0.28f, PARS_VOLUTIO, { 16.0f, 0.0f, 0.0f, 0.0f } },
    { 0.58f, PARS_VOLUTIO, { 84.0f, 0.0f, 0.0f, 0.0f } },
    { 0.80f, PARS_VOLUTIO, { 82.0f, 0.0f, 0.0f, 0.0f } },
    { 0.28f, PARS_CAPUT, { 24.0f, 0.0f, 10.0f, 0.0f } },
    { 0.58f, PARS_CAPUT, { -10.0f, 40.0f, 0.0f, 0.0f } },
    { 0.80f, PARS_CAPUT, { -8.0f, 46.0f, 0.0f, 0.0f } },
    { 0.0f, PARS_MANUS_S, { 0.70f, 1.90f, 0.30f, 0.0f } },
    { 0.28f, PARS_MANUS_S, { 0.52f, 1.90f, 0.56f, 0.0f } },
    { 0.58f, PARS_MANUS_S, { 0.84f, 2.86f, 0.22f, 0.0f } },
    { 0.0f, PARS_MANUS_D, { -0.70f, 1.90f, 0.30f, 0.0f } },
    { 0.28f, PARS_MANUS_D, { -0.52f, 1.90f, 0.56f, 0.0f } },
    { 0.58f, PARS_MANUS_D, { -0.90f, 2.60f, 0.24f, 0.0f } },
    { 0.0f, PARS_PES_S, { 0.27f, 0.18f, 0.0f, 0.0f } },
    { 0.28f, PARS_PES_S, { 0.27f, 0.20f, -0.44f, 60.0f } },
    { 0.58f, PARS_PES_S, { 0.30f, 0.18f, -0.90f, 84.0f } },
    { 0.0f, PARS_PES_D, { -0.27f, 0.18f, 0.0f, 0.0f } },
    { 0.28f, PARS_PES_D, { -0.27f, 0.20f, -0.44f, 60.0f } },
    { 0.58f, PARS_PES_D, { -0.34f, 0.18f, -0.84f, 84.0f } },
    FINIS
};

hic_manens constans Nota NOTAE_SURGIT[] = {
    { 0.0f, PARS_PELVIS, { 0.0f, -0.84f, 0.10f, 0.0f } },
    { 0.30f, PARS_PELVIS, { 0.0f, -0.58f, -0.02f, 0.0f } },
    { 0.52f, PARS_PELVIS, { 0.0f, -0.36f, 0.0f, 0.0f } },
    { 0.80f, PARS_PELVIS, { -0.02f, -0.015f, 0.0f, 0.0f } },
    { 0.0f, PARS_VOLUTIO, { 82.0f, 0.0f, 0.0f, 0.0f } },
    { 0.30f, PARS_VOLUTIO, { 40.0f, 0.0f, 0.0f, 0.0f } },
    { 0.52f, PARS_VOLUTIO, { 26.0f, 0.0f, 0.0f, 0.0f } },
    { 0.80f, PARS_VOLUTIO, { 0.0f, 0.0f, 0.0f, 0.0f } },
    { 0.0f, PARS_CAPUT, { -8.0f, 46.0f, 0.0f, 0.0f } },
    { 0.30f, PARS_CAPUT, { -24.0f, 0.0f, 0.0f, 0.0f } },
    { 0.80f, PARS_CAPUT, { 0.0f, 0.0f, 0.0f, 0.0f } },
    { 0.0f, PARS_MANUS_S, { 0.84f, 2.86f, 0.22f, 0.0f } },
    { 0.26f, PARS_MANUS_S, { 0.50f, 2.10f, 0.66f, 0.0f } },
    { 0.80f, PARS_MANUS_S, { 0.52f, 1.70f, 0.20f, -10.0f } },
    { 0.0f, PARS_MANUS_D, { -0.90f, 2.60f, 0.24f, 0.0f } },
    { 0.26f, PARS_MANUS_D, { -0.50f, 2.10f, 0.66f, 0.0f } },
    { 0.80f, PARS_MANUS_D, { -0.58f, 1.70f, 0.20f, -8.0f } },
    { 0.0f, PARS_PES_S, { 0.30f, 0.18f, -0.90f, 84.0f } },
    { 0.30f, PARS_PES_S, { 0.27f, 0.30f, 0.06f, 10.0f } },
    { 0.44f, PARS_PES_S, { 0.27f, 0.18f, 0.22f, 0.0f } },
    { 0.80f, PARS_PES_S, { 0.27f, 0.18f, 0.0f, 0.0f } },
    { 0.0f, PARS_PES_D, { -0.34f, 0.18f, -0.84f, 84.0f } },
    { 0.36f, PARS_PES_D, { -0.28f, 0.20f, -0.46f, 56.0f } },
    { 0.66f, PARS_PES_D, { -0.27f, 0.26f, -0.10f, 10.0f } },
    { 0.80f, PARS_PES_D, { -0.27f, 0.18f, 0.04f, 0.0f } },
    FINIS
};


/* ==================================================
 * Leges gressus
 * ================================================== */

interior vacuum
_dare (
    Habitus* h,
        i32  pars,
        f32  x,
        f32  y,
        f32  z,
        f32  w)
{
    h->v[pars][ZEPHYRUM]  = x;
    h->v[pars][I]         = y;
    h->v[pars][II]        = z;
    h->v[pars][III]       = w;
}

interior f32
_cos (
    f32 pars)
{
    redde (f32)cos((f64)(pars * 2.0f * STEREOMETRIA_PI));
}

interior f32
_sin (
    f32 pars)
{
    redde (f32)sin((f64)(pars * 2.0f * STEREOMETRIA_PI));
}

interior f32
_lenis (
    f32 u)
{
    redde u * u * (3.0f - 2.0f * u);
}

/* @phasis: 0 = pes terram tangit; ante @status stat */
interior vacuum
_pedem_movere (
    Habitus* h,
        i32  pars,
        f32  phasis,
        f32  status,
        f32  passus,
        f32  altum,
        f32  x)
{
    f32 u;

    phasis -= (f32)floor((f64)phasis);
    si (phasis < status)
    {
        /* calx, planta, digiti: talus ultimo surgit */
        u = phasis / status;
        _dare(h, pars, x, 0.18f + (u > 0.65f ? (u - 0.65f) * 0.22f
            : 0.0f), passus * (1.0f - 2.0f * u), u < 0.18f ? -14.0f
                + u * 14.0f / 0.18f : u > 0.65f ? (u - 0.65f) * 80.0f
                    : 0.0f);
        redde;
    }
    u = (phasis - status) / (1.0f - status);
    _dare(h, pars, x * (1.0f - 0.12f * _sin(u * 0.5f)), 0.18f + 0.077f
        * (1.0f - u) + altum * _sin((f32)pow((f64)u, 0.8) * 0.5f),
        passus * (2.0f * _lenis(u) - 1.0f), 28.0f + 26.0f * _sin(u
            * 0.5f) - 42.0f * u);
}

interior vacuum
_gressus (
        f32  phasis,
    Habitus* h)
{
    f32 c        = _cos(phasis);
    f32 baculum  = phasis;
    f32 u;

    _dare(h, PARS_PELVIS, 0.035f * _sin(phasis - 0.02f), -0.075f
        + 0.030f * (1.0f - _cos(2.0f * phasis)), 0.0f, 0.0f);
    _dare(h, PARS_VOLUTIO, 4.0f, -7.0f * c, 2.0f * _sin(phasis), 0.0f);
    _dare(h, PARS_TRUNCUS, 2.0f, 13.0f * c, -2.0f * _sin(phasis), 0.0f);
    _dare(h, PARS_CAPUT, -5.0f + 1.5f * _cos(2.0f * phasis), -6.0f * c,
        1.0f * _sin(phasis), 0.0f);
    _pedem_movere(h, PARS_PES_S, phasis, 0.56f, 0.40f, 0.17f, 0.20f);
    _pedem_movere(h, PARS_PES_D, phasis + 0.5f, 0.56f, 0.40f, 0.17f,
        -0.20f);
    _dare(h, PARS_MANUS_S, 0.60f, 1.68f + 0.05f * c * c, 0.10f - 0.36f
        * c, -8.0f - 8.0f * c);
    _dare(h, PARS_MANUS_D, -0.64f, 1.74f + 0.05f * c, 0.30f + 0.17f * c,
        16.0f);
    /* baculum cum pede sinistro ponitur */
    u = baculum < 0.56f ? 0.62f - 0.80f * baculum / 0.56f : -0.18f
        + 0.80f * _lenis((baculum - 0.56f) / 0.44f);
    _dare(h, PARS_BACULUM, -0.72f, baculum < 0.56f ? 0.0f : 0.20f
        * _sin((baculum - 0.56f) / 0.88f), u, BACULUM_FIXUM);
    _dare(h, PARS_VENTUS, 0.0f, 0.0f, -5.0f, 0.0f);
}

interior vacuum
_cursus (
        f32  phasis,
    Habitus* h)
{
    f32 c = _cos(phasis - 0.02f);

    _dare(h, PARS_PELVIS, 0.02f * _sin(phasis), -0.085f + 0.075f
        * _cos(2.0f * (phasis - 0.43f)), 0.0f, 0.0f);
    _dare(h, PARS_VOLUTIO, 15.0f, -10.0f * c, 2.0f * _sin(phasis),
        0.0f);
    _dare(h, PARS_TRUNCUS, 4.0f + 2.0f * _cos(2.0f * phasis), 19.0f * c,
        -2.0f * _sin(phasis), 0.0f);
    _dare(h, PARS_CAPUT, -16.0f, -9.0f * c, 0.0f, 0.0f);
    _pedem_movere(h, PARS_PES_S, phasis, 0.36f, 0.50f, 0.42f, 0.16f);
    _pedem_movere(h, PARS_PES_D, phasis + 0.5f, 0.36f, 0.50f, 0.42f,
        -0.16f);
    _dare(h, PARS_MANUS_S, 0.56f, 1.88f - 0.12f * c, 0.16f - 0.44f * c,
        0.0f);
    _dare(h, PARS_MANUS_D, -0.58f, 1.86f + 0.08f * c, 0.16f + 0.34f * c,
        0.0f);
    _dare(h, PARS_BACULUM, -0.20f, -0.42f - 0.10f * c, -0.9f,
        BACULUM_DIRECTIO);
    _dare(h, PARS_VENTUS, 0.0f, 2.0f, -20.0f, 0.0f);
}


/* ==================================================
 * Cycli
 * ================================================== */

/* rutabulum sinistra protenditur, pala retro parata */
hic_manens constans Nota NOTAE_PUNCTIO[] = {
    { 0.0f, PARS_PELVIS, { 0.0f, -0.05f, -0.02f, 0.0f } },
    { 0.12f, PARS_PELVIS, { -0.02f, -0.09f, -0.08f, 0.0f } },
    { 0.20f, PARS_PELVIS, { 0.02f, -0.17f, 0.22f, 0.0f } },
    { 0.30f, PARS_PELVIS, { 0.02f, -0.17f, 0.22f, 0.0f } },
    { 0.5f, PARS_PELVIS, { 0.0f, -0.04f, 0.0f, 0.0f } },
    { 0.0f, PARS_VOLUTIO, { 0.0f, 14.0f, 0.0f, 0.0f } },
    { 0.12f, PARS_VOLUTIO, { -2.0f, 26.0f, 0.0f, 0.0f } },
    { 0.20f, PARS_VOLUTIO, { 12.0f, -24.0f, 0.0f, 0.0f } },
    { 0.30f, PARS_VOLUTIO, { 12.0f, -24.0f, 0.0f, 0.0f } },
    { 0.5f, PARS_VOLUTIO, { 2.0f, -12.0f, 0.0f, 0.0f } },
    { 0.0f, PARS_TRUNCUS, { 0.0f, 12.0f, 0.0f, 0.0f } },
    { 0.12f, PARS_TRUNCUS, { 0.0f, 18.0f, 0.0f, 0.0f } },
    { 0.20f, PARS_TRUNCUS, { 8.0f, -20.0f, 0.0f, 0.0f } },
    { 0.30f, PARS_TRUNCUS, { 8.0f, -20.0f, 0.0f, 0.0f } },
    { 0.5f, PARS_TRUNCUS, { 2.0f, -10.0f, 0.0f, 0.0f } },
    { 0.0f, PARS_CAPUT, { 0.0f, -24.0f, 0.0f, 0.0f } },
    { 0.12f, PARS_CAPUT, { 2.0f, -42.0f, 0.0f, 0.0f } },
    { 0.20f, PARS_CAPUT, { -14.0f, 42.0f, 0.0f, 0.0f } },
    { 0.30f, PARS_CAPUT, { -14.0f, 42.0f, 0.0f, 0.0f } },
    { 0.5f, PARS_CAPUT, { -2.0f, 18.0f, 0.0f, 0.0f } },
    { 0.0f, PARS_MANUS_S, { 0.58f, 1.80f, 0.10f, 0.0f } },
    { 0.12f, PARS_MANUS_S, { 0.56f, 1.90f, -0.16f, 0.0f } },
    /* in spatio trunci versi: recta ante corpus */
    { 0.20f, PARS_MANUS_S, { 0.97f, 2.34f, 0.60f, 0.0f } },
    { 0.30f, PARS_MANUS_S, { 0.97f, 2.34f, 0.60f, 0.0f } },
    { 0.5f, PARS_MANUS_S, { 0.58f, 1.78f, 0.26f, 0.0f } },
    { 0.0f, PARS_MANUS_D, { -0.70f, 1.86f, 0.20f, 0.0f } },
    { 0.20f, PARS_MANUS_D, { -0.86f, 2.02f, -0.22f, 0.0f } },
    { 0.5f, PARS_MANUS_D, { -0.86f, 2.16f, -0.08f, 0.0f } },
    { 0.0f, PARS_PES_S, { 0.28f, 0.18f, 0.0f, 0.0f } },
    { 0.10f, PARS_PES_S, { 0.28f, 0.28f, 0.10f, -8.0f } },
    { 0.15f, PARS_PES_S, { 0.27f, 0.34f, 0.34f, -6.0f } },
    { 0.20f, PARS_PES_S, { 0.26f, 0.18f, 0.52f, 0.0f } },
    { 0.32f, PARS_PES_S, { 0.26f, 0.18f, 0.52f, 0.0f } },
    { 0.41f, PARS_PES_S, { 0.27f, 0.30f, 0.34f, 0.0f } },
    { 0.5f, PARS_PES_S, { 0.28f, 0.18f, 0.16f, 0.0f } },
    { 0.0f, PARS_PES_D, { -0.31f, 0.18f, -0.22f, 0.0f } },
    { 0.20f, PARS_PES_D, { -0.31f, 0.24f, -0.22f, 28.0f } },
    { 0.30f, PARS_PES_D, { -0.31f, 0.24f, -0.22f, 28.0f } },
    { 0.5f, PARS_PES_D, { -0.31f, 0.18f, -0.22f, 8.0f } },
    { 0.0f, PARS_BACULUM, { -0.5f, 0.8f, 0.2f, BACULUM_DIRECTIO } },
    { 0.20f, PARS_BACULUM, { -0.6f, 0.7f, -0.5f, BACULUM_DIRECTIO } },
    { 0.5f, PARS_BACULUM, { -0.7f, 0.5f, -0.6f, BACULUM_DIRECTIO } },
    { 0.0f, PARS_RUTABULUM, { 0.0f, 0.10f, 1.0f, BACULUM_DIRECTIO } },
    { 0.12f, PARS_RUTABULUM, { -0.05f, 0.16f, 1.0f,
        BACULUM_DIRECTIO } },
    { 0.20f, PARS_RUTABULUM, { 0.0f, 0.02f, 1.0f, BACULUM_DIRECTIO } },
    { 0.34f, PARS_RUTABULUM, { 0.0f, 0.02f, 1.0f, BACULUM_DIRECTIO } },
    { 0.5f, PARS_RUTABULUM, { -0.35f, 0.0f, 0.9f, BACULUM_DIRECTIO } },
    FINIS
};

/* pala a dextra post tergum late ad sinistram; rutabulum repugnat */
hic_manens constans Nota NOTAE_PALAE_ICTUS[] = {
    { 0.0f, PARS_PELVIS, { -0.04f, -0.06f, -0.04f, 0.0f } },
    { 0.13f, PARS_PELVIS, { -0.06f, -0.10f, -0.07f, 0.0f } },
    { 0.24f, PARS_PELVIS, { 0.05f, -0.18f, 0.16f, 0.0f } },
    { 0.34f, PARS_PELVIS, { 0.05f, -0.16f, 0.14f, 0.0f } },
    { 0.5f, PARS_PELVIS, { 0.0f, -0.03f, 0.0f, 0.0f } },
    { 0.0f, PARS_VOLUTIO, { 2.0f, -26.0f, 0.0f, 0.0f } },
    { 0.13f, PARS_VOLUTIO, { 0.0f, -40.0f, 0.0f, 0.0f } },
    { 0.26f, PARS_VOLUTIO, { 12.0f, 28.0f, 0.0f, 0.0f } },
    { 0.34f, PARS_VOLUTIO, { 10.0f, 34.0f, 0.0f, 0.0f } },
    { 0.5f, PARS_VOLUTIO, { 2.0f, 8.0f, 0.0f, 0.0f } },
    { 0.0f, PARS_TRUNCUS, { 0.0f, -18.0f, 0.0f, 0.0f } },
    { 0.13f, PARS_TRUNCUS, { -2.0f, -32.0f, 0.0f, 0.0f } },
    { 0.26f, PARS_TRUNCUS, { 12.0f, 24.0f, 0.0f, 0.0f } },
    { 0.34f, PARS_TRUNCUS, { 10.0f, 28.0f, 0.0f, 0.0f } },
    { 0.5f, PARS_TRUNCUS, { 2.0f, 6.0f, 0.0f, 0.0f } },
    { 0.0f, PARS_CAPUT, { 0.0f, 40.0f, 0.0f, 0.0f } },
    { 0.13f, PARS_CAPUT, { 0.0f, 60.0f, 0.0f, 0.0f } },
    { 0.26f, PARS_CAPUT, { -14.0f, -44.0f, 0.0f, 0.0f } },
    { 0.34f, PARS_CAPUT, { -12.0f, -50.0f, 0.0f, 0.0f } },
    { 0.5f, PARS_CAPUT, { 0.0f, -10.0f, 0.0f, 0.0f } },
    { 0.0f, PARS_MANUS_D, { -0.90f, 2.20f, 0.0f, 0.0f } },
    { 0.13f, PARS_MANUS_D, { -0.92f, 2.30f, -0.18f, 0.0f } },
    { 0.21f, PARS_MANUS_D, { -0.62f, 2.08f, 0.68f, 0.0f } },
    /* procul a pectore: manubrium retro ante corpus transit */
    { 0.28f, PARS_MANUS_D, { -0.12f, 2.08f, 0.80f, 0.0f } },
    { 0.36f, PARS_MANUS_D, { -0.08f, 2.08f, 0.76f, 0.0f } },
    { 0.5f, PARS_MANUS_D, { -0.50f, 1.80f, 0.40f, 0.0f } },
    { 0.0f, PARS_MANUS_S, { 0.60f, 1.86f, 0.44f, 0.0f } },
    { 0.13f, PARS_MANUS_S, { 0.56f, 2.00f, 0.60f, 0.0f } },
    { 0.26f, PARS_MANUS_S, { 0.88f, 1.96f, -0.34f, 0.0f } },
    { 0.5f, PARS_MANUS_S, { 0.56f, 1.70f, 0.18f, 0.0f } },
    { 0.0f, PARS_PES_S, { 0.30f, 0.18f, 0.18f, 0.0f } },
    { 0.5f, PARS_PES_S, { 0.30f, 0.18f, 0.18f, 0.0f } },
    { 0.0f, PARS_PES_D, { -0.30f, 0.18f, -0.18f, 10.0f } },
    { 0.12f, PARS_PES_D, { -0.32f, 0.24f, -0.16f, 20.0f } },
    { 0.17f, PARS_PES_D, { -0.34f, 0.38f, 0.14f, 6.0f } },
    { 0.23f, PARS_PES_D, { -0.34f, 0.18f, 0.42f, 0.0f } },
    { 0.34f, PARS_PES_D, { -0.34f, 0.18f, 0.42f, 0.0f } },
    { 0.42f, PARS_PES_D, { -0.30f, 0.32f, 0.26f, 0.0f } },
    { 0.5f, PARS_PES_D, { -0.27f, 0.18f, 0.08f, 0.0f } },
    { 0.0f, PARS_BACULUM, { -0.7f, 0.5f, -0.6f, BACULUM_DIRECTIO } },
    { 0.13f, PARS_BACULUM, { -0.4f, 0.4f, -0.9f, BACULUM_DIRECTIO } },
    { 0.18f, PARS_BACULUM, { -1.0f, 0.05f, 0.1f, BACULUM_DIRECTIO } },
    { 0.22f, PARS_BACULUM, { -0.1f, -0.16f, 1.0f, BACULUM_DIRECTIO } },
    { 0.27f, PARS_BACULUM, { 1.0f, -0.10f, 0.05f, BACULUM_DIRECTIO } },
    { 0.36f, PARS_BACULUM, { 0.85f, 0.20f, -0.5f, BACULUM_DIRECTIO } },
    { 0.43f, PARS_BACULUM, { 0.7f, 0.6f, 0.4f, BACULUM_DIRECTIO } },
    { 0.5f, PARS_BACULUM, { -0.1f, 0.8f, 0.6f, BACULUM_DIRECTIO } },
    FINIS
};

/* qui rutabulum gerit his utitur; tempora ictus et durationes eadem ac
 * in CYCLIS, ne ludus mutetur */
hic_manens constans Cursus FABRILES[] = {
    { "attack_1", 0.50f, FALSUM, FALSUM, FALSUM, 0.22f, NOTAE_PUNCTIO,
        NIHIL },
    { "attack_2", 0.50f, FALSUM, FALSUM, FALSUM, 0.22f,
        NOTAE_PALAE_ICTUS, NIHIL }
};

hic_manens constans Cursus CYCLI[] = {
    { "idle", 3.2f, VERUM, FALSUM, FALSUM, -1.0f, NOTAE_QUIES, NIHIL },
    { "walk", 0.64f, VERUM, FALSUM, FALSUM, -1.0f, NIHIL, _gressus },
    { "run", 0.50f, VERUM, FALSUM, FALSUM, -1.0f, NIHIL, _cursus },
    { "jump_takeoff", 0.42f, FALSUM, FALSUM, FALSUM, -1.0f,
        NOTAE_ASCENSUS, NIHIL },
    { "fall", 0.80f, VERUM, FALSUM, FALSUM, -1.0f, NOTAE_CASUS, NIHIL },
    { "jump_land", 0.50f, FALSUM, FALSUM, FALSUM, -1.0f,
        NOTAE_DESCENSUS, NIHIL },
    { "somersault", 0.75f, FALSUM, VERUM, FALSUM, -1.0f, NOTAE_VOLUTIO,
        NIHIL },
    { "tread_water", 1.20f, VERUM, VERUM, FALSUM, -1.0f, NOTAE_FLUITAT,
        NIHIL },
    { "breaststroke", 1.20f, VERUM, VERUM, FALSUM, -1.0f, NOTAE_NATAT,
        NIHIL },
    { "air_dash", 0.50f, FALSUM, FALSUM, FALSUM, -1.0f, NOTAE_FUGA,
        NIHIL },
    { "wall_hang", 2.40f, VERUM, FALSUM, FALSUM, -1.0f, NOTAE_PENDET,
        NIHIL },
    { "wall_grab", 0.50f, FALSUM, FALSUM, FALSUM, -1.0f,
        NOTAE_PREHENDIT, NIHIL },
    { "climb", 1.00f, VERUM, FALSUM, FALSUM, -1.0f, NOTAE_SCANDIT,
        NIHIL },
    { "wall_shuffle_left", 0.90f, VERUM, FALSUM, FALSUM, -1.0f,
        NOTAE_REPIT, NIHIL },
    { "wall_shuffle_right", 0.90f, VERUM, FALSUM, VERUM, -1.0f,
        NOTAE_REPIT, NIHIL },
    { "wall_lunge_up", 0.67f, FALSUM, FALSUM, FALSUM, -1.0f,
        NOTAE_PROSILIT, NIHIL },
    { "ledge_climb", 1.30f, FALSUM, FALSUM, FALSUM, -1.0f,
        NOTAE_EMERGIT, NIHIL },
    { "attack_1", 0.50f, FALSUM, FALSUM, FALSUM, 0.22f,
        NOTAE_ICTUS_PRIMUS, NIHIL },
    { "attack_2", 0.50f, FALSUM, FALSUM, FALSUM, 0.22f,
        NOTAE_ICTUS_ALTER, NIHIL },
    { "attack_3", 0.75f, FALSUM, FALSUM, FALSUM, 0.36f,
        NOTAE_ICTUS_TERTIUS, NIHIL },
    { "stomp_windup", 0.16f, FALSUM, FALSUM, FALSUM, -1.0f,
        NOTAE_IMPRESSIO_PARAT, NIHIL },
    { "stomp_drop", 0.12f, VERUM, FALSUM, FALSUM, -1.0f,
        NOTAE_IMPRESSIO_CADIT, NIHIL },
    { "stomp_hit", 0.45f, FALSUM, FALSUM, FALSUM, 0.0f,
        NOTAE_IMPRESSIO_FERIT, NIHIL },
    { "hurt", 0.32f, FALSUM, FALSUM, FALSUM, -1.0f, NOTAE_LAESUS,
        NIHIL },
    { "down", 0.80f, FALSUM, FALSUM, FALSUM, -1.0f, NOTAE_IACET,
        NIHIL },
    { "get_up", 0.80f, FALSUM, FALSUM, FALSUM, -1.0f, NOTAE_SURGIT,
        NIHIL },
    { "sit", 4.0f, VERUM, FALSUM, FALSUM, -1.0f, NOTAE_SEDET, NIHIL }
};

/* ubi cyclus agatur */
nomen enumeratio {
    SITUS_HUMUS = ZEPHYRUM,
    SITUS_AER,
    SITUS_MURUS,              /* manus et pedes in muro */
    SITUS_MARGO,              /* et manus in margine alto */
    SITUS_MARGO_PRENSUS,      /* ex aere ad marginem */
    SITUS_MARGO_RELICTUS      /* ex margine in humum */
} Situs;

nomen structura {
    constans Nota* notae;
            Situs  situs;
} SitusCycli;

hic_manens constans SitusCycli SITUS[] = {
    { NOTAE_ASCENSUS, SITUS_AER }, { NOTAE_CASUS, SITUS_AER },
    { NOTAE_VOLUTIO, SITUS_AER }, { NOTAE_FLUITAT, SITUS_AER },
    { NOTAE_NATAT, SITUS_AER }, { NOTAE_FUGA, SITUS_AER },
    { NOTAE_IMPRESSIO_PARAT, SITUS_AER },
    { NOTAE_IMPRESSIO_CADIT, SITUS_AER },
    { NOTAE_SCANDIT, SITUS_MURUS }, { NOTAE_PENDET, SITUS_MARGO },
    { NOTAE_REPIT, SITUS_MARGO },
    { NOTAE_PREHENDIT, SITUS_MARGO_PRENSUS },
    { NOTAE_PROSILIT, SITUS_MARGO },
    { NOTAE_EMERGIT, SITUS_MARGO_RELICTUS }
};

interior Situs
_situs (
    constans Cursus* c)
{
    i32 k;

    per (k = ZEPHYRUM; k < (i32)(magnitudo(SITUS)
        / magnitudo(SITUS[ZEPHYRUM])); k++)
    {
        si (c->notae && SITUS[k].notae == c->notae)
        {
            redde SITUS[k].situs;
        }
    }
    redde SITUS_HUMUS;
}

interior HerosIncessus
_incessus (
    constans Cursus* c)
{
    redde c->lex == _gressus ? INCESSUS_GRESSUS
        : c->lex == _cursus ? INCESSUS_CURSUS
        : c->notae == NOTAE_QUIES ? INCESSUS_QUIES : INCESSUS_NULLUS;
}

#define CYCLORUM  ((i32)(magnitudo(CYCLI) / magnitudo(CYCLI[0])))

/* valor partis ad tempus: curva cubica per notas */
interior vacuum
_notas_legere (
    constans Cursus* c,
                i32  pars,
                f32  t,
                f32* v)
{
    constans Nota* n[IV];
              f32  tempora[IV];
              f32  h;
              f32  u;
              i32  primus   = CLAVES;
              i32  ultimus  = CLAVES;
              i32  ante     = CLAVES;
              i32  post     = CLAVES;
              i32  k;
              i32  j;

    per (k = ZEPHYRUM; c->notae[k].tempus >= 0.0f; k++)
    {
        si (c->notae[k].pars != pars)
        {
            perge;
        }
        si (primus == CLAVES)
        {
            primus = k;
        }
        ultimus = k;
        si (c->notae[k].tempus <= t)
        {
            ante = k;
        }
        alioquin si (post == CLAVES)
        {
            post = k;
        }
    }
    si (primus == CLAVES)
    {
        memcpy(v, QUIES[pars], magnitudo(f32) * IV);
        redde;
    }
    si (   primus == ultimus
        || (!c->circulus && (ante == CLAVES || post == CLAVES)))
    {
        memcpy(v, c->notae[ante == CLAVES ? primus : ante].v,
            magnitudo(f32) * IV);
        redde;
    }
    /* circuitus: ultima ante primam, primam post ultimam */
    tempora[I]   = ante == CLAVES ? -c->duratio : 0.0f;
    ante         = ante == CLAVES ? ultimus : ante;
    tempora[I]   += c->notae[ante].tempus;
    tempora[II]  = post == CLAVES ? c->duratio : 0.0f;
    post         = post == CLAVES ? primus : post;
    tempora[II]  += c->notae[post].tempus;
    n[I]         = &c->notae[ante];
    n[II]        = &c->notae[post];
    /* vicini ulteriores: notae partis eiusdem contiguae sunt */
    si (ante > primus)
    {
        n[ZEPHYRUM]        = n[I] - I;
        tempora[ZEPHYRUM]  = tempora[I] - (n[I]->tempus
            - n[ZEPHYRUM]->tempus);
    }
    alioquin
    {
        n[ZEPHYRUM]        = c->circulus ? &c->notae[ultimus] : n[I];
        tempora[ZEPHYRUM]  = c->circulus ? tempora[I] - n[I]->tempus
            - c->duratio + n[ZEPHYRUM]->tempus : tempora[I];
    }
    si (post < ultimus)
    {
        n[III]        = n[II] + I;
        tempora[III]  = tempora[II] + (n[III]->tempus - n[II]->tempus);
    }
    alioquin
    {
        n[III]        = c->circulus ? &c->notae[primus] : n[II];
        tempora[III]  = c->circulus ? tempora[II] - n[II]->tempus
            + c->duratio + n[III]->tempus : tempora[II];
    }
    h = tempora[II] - tempora[I];
    u = h > 0.0f ? (t - tempora[I]) / h : 0.0f;
    per (j = ZEPHYRUM; j < IV; j++)
    {
        f32 a   = n[I]->v[j];
        f32 b   = n[II]->v[j];
        f32 ma  = 0.0f;
        f32 mb  = 0.0f;

        /* extremum aut finis: tangens nulla, ne curva ultra currat */
        si (   (b - a) * (a - n[ZEPHYRUM]->v[j]) > 0.0f && tempora[II]
            > tempora[ZEPHYRUM])
        {
            ma = (b - n[ZEPHYRUM]->v[j]) / (tempora[II]
                - tempora[ZEPHYRUM]) * h;
        }
        si (   (b - a) * (n[III]->v[j] - b) > 0.0f && tempora[III]
            > tempora[I])
        {
            mb = (n[III]->v[j] - a) / (tempora[III] - tempora[I]) * h;
        }
        v[j] = a * (1.0f + 2.0f * u) * (1.0f - u) * (1.0f - u) + b * u
            * u * (3.0f - 2.0f * u) + ma * u * (1.0f - u) * (1.0f - u)
                - mb * u * u * (1.0f - u);
    }
}

interior vacuum
_speculari (
    Habitus* h)
{
    f32 alter[IV];
    i32 k;

    memcpy(alter, h->v[PARS_MANUS_S], magnitudo(alter));
    memcpy(h->v[PARS_MANUS_S], h->v[PARS_MANUS_D], magnitudo(alter));
    memcpy(h->v[PARS_MANUS_D], alter, magnitudo(alter));
    memcpy(alter, h->v[PARS_PES_S], magnitudo(alter));
    memcpy(h->v[PARS_PES_S], h->v[PARS_PES_D], magnitudo(alter));
    memcpy(h->v[PARS_PES_D], alter, magnitudo(alter));
    per (k = ZEPHYRUM; k < PARTES; k++)
    {
        si (   k == (i32)PARS_VOLUTIO || k == (i32)PARS_TRUNCUS
            || k == (i32)PARS_CAPUT)
        {
            h->v[k][I]   = -h->v[k][I];
            h->v[k][II]  = -h->v[k][II];
        }
        alioquin
        {
            h->v[k][ZEPHYRUM] = -h->v[k][ZEPHYRUM];
        }
    }
}


/* ==================================================
 * Ossa
 * ================================================== */

interior StereometriaVector
_v (
    constans f32* v)
{
    redde stereometria_vector(v[ZEPHYRUM], v[I], v[II]);
}

/* gradus: y, deinde x, deinde z in axibus propriis */
interior StereometriaQuaternio
_gyrus (
    constans f32* g)
{
    redde stereometria_quaternio_multiplicare(
        stereometria_quaternio_ex_axe(stereometria_vector(0.0f, 1.0f,
            0.0f), g[I] * GRADUS),
        stereometria_quaternio_multiplicare(
            stereometria_quaternio_ex_axe(stereometria_vector(1.0f,
                0.0f, 0.0f), g[ZEPHYRUM] * GRADUS),
            stereometria_quaternio_ex_axe(stereometria_vector(0.0f,
                0.0f, 1.0f), g[II] * GRADUS)));
}

/* sedes liberi si os eius contra parentem quiescit */
interior Sedes
_ex_parente (
    constans HerosCorpus* corpus,
          constans Sedes* sedes,
                     i32  articulus)
{
    constans Sedes* p = &sedes[heros_articuli_parens(articulus)];
             Sedes  s;

    s.rotatio  = p->rotatio;
    s.locus    = stereometria_addere(p->locus,
        stereometria_quaternio_vertere(p->rotatio,
            stereometria_subtrahere(corpus->loci[articulus],
                corpus->loci[heros_articuli_parens(articulus)])));
    redde s;
}

interior StereometriaQuaternio
_rotatio_ossis (
    StereometriaVector ab,
    StereometriaVector ad,
    StereometriaVector frons)
{
       StereometriaVector t;
       StereometriaVector s;
    StereometriaQuaternio q;

    stereometria_in_trs(membrum_os_locare(ab, ad, frons), &t, &q, &s);
    redde q;
}

/* membrum: @primus os superius, @medius inferius, @finis carpus aut
 * talus */
interior vacuum
_membrum_ponere (
  constans HerosCorpus* corpus,
                 Sedes* sedes,
                   i32  primus,
                   i32  medius,
                   i32  finis,
    StereometriaVector  meta,
    StereometriaVector  polus,
                   f32  signum)
{
    StereometriaVector frons;
         MembrumFlexum m;
                   f32 a = corpus->loci[primus].y
                       - corpus->loci[medius].y;
                   f32 b = corpus->loci[medius].y
                       - corpus->loci[finis].y;

    sedes[primus] = _ex_parente(corpus, sedes, primus);
    m = membrum_flectere(sedes[primus].locus, meta, a, b, polus);
    frons = stereometria_scalare(polus, signum);
    sedes[primus].rotatio = _rotatio_ossis(m.radix, m.medium, frons);
    sedes[medius].locus = m.medium;
    sedes[medius].rotatio = _rotatio_ossis(m.medium, m.finis, frons);
    sedes[finis].locus = m.finis;
    sedes[finis].rotatio = sedes[medius].rotatio;
}

/* manus demissa et cubitus extra vestem amplam */
interior f32
_extra_vestem (
             f32  latus,
             f32  signum,
    constans f32* m)
{
    f32 demissa  = (2.25f - m[I]) / 0.45f;
    f32 z        = (m[II] + 0.05f) / 0.62f;
    f32 x;

    si (latus <= 0.0f || demissa <= 0.0f || z * z >= 1.0f)
    {
        redde m[ZEPHYRUM];
    }
    demissa  = demissa > 1.0f ? 1.0f : demissa;
    x        = latus * (f32)sqrt(1.0 - (f64)(z * z)) - signum
        * m[ZEPHYRUM];
    redde x <= 0.0f ? m[ZEPHYRUM] : m[ZEPHYRUM] + signum * x * demissa;
}

/* METAE in corpore COMMUNI scriptae sunt; hic ad animal vertuntur: pes
 * tantum passum facit quantum crus fert, manus ab umero suo tantum
 * abest quantum bracchium attingit */
interior StereometriaVector
_pelvis (
    constans HerosCorpus* c,
            constans f32* m)
{
    redde c->commune ? _v(m) : stereometria_scalare(_v(m), c->p.crura);
}

/* imum plantae communis infra talum, digitis @gradus deorsum versis */
interior f32
_plantae_imum (
    f32 gradus)
{
    f32 s       = (f32)sin((f64)(gradus * GRADUS));
    f32 c       = (f32)cos((f64)(gradus * GRADUS));
    f32 calx    = -PLANTAE_ALTUM * c + PLANTAE_CALX * s;
    f32 digiti  = -PLANTAE_ALTUM * c - PLANTAE_DIGITI * s;

    redde calx < digiti ? calx : digiti;
}

/* planta ipsa, non talus, altitudinem suam pro crure servat: pes longus
 * in digitos surgens talum altius tollit */
interior StereometriaVector
_tali_meta (
       constans Officina* o,
            constans f32* m)
{
    constans HerosCorpus* c     = &o->corpus;
                     f32  imum  = _plantae_imum(m[III]);

    si (c->commune)
    {
        redde _v(m);
    }
    redde stereometria_vector(m[ZEPHYRUM] * c->p.coxae * c->p.ambitus,
        (m[I] + imum) * c->p.crura - imum * c->p.pedes + o->pedum_y,
        m[II] * o->passus);
}

interior StereometriaVector
_carpi_meta (
    constans HerosCorpus* c,
                     f32  signum,
      StereometriaVector  m,
                     f32  vestita)
{
    i32 umerus = signum < 0.0f ? (i32)HEROIS_BRACCHIUM_DEXTRUM
        : (i32)HEROIS_BRACCHIUM_SINISTRUM;
    StereometriaVector r;
                   f32 demissa  = (2.25f - m.y) / 0.45f;
                   f32 latius   = (c->p.coxae - c->p.umeri)
                       * c->p.ambitus * 0.42f;

    si (c->commune)
    {
        m.x = vestita;
        redde m;
    }
    r = stereometria_addere(c->loci[umerus], stereometria_scalare(
        stereometria_subtrahere(m, heros_articuli_locus(umerus)),
        c->p.bracchia));
    demissa = demissa > 1.0f ? 1.0f : demissa;
    /* caput magnum: manus iuxta id, non in eo */
    si (c->p.caput > 1.0f && demissa < 0.0f)
    {
        f32 w = -demissa * 1.5f;

        w    = (w > 1.0f ? 1.0f : w) * (c->p.caput - 1.0f);
        r.x  += signum * 0.45f * w;
        r.z  += 0.20f * w;
    }
    /* manus demissa extra coxas latas, et extra vestem, quae cum coxis
     * latescit */
    si (demissa > 0.0f)
    {
        f32 extra = signum * r.x + (latius > 0.0f ? latius : 0.0f);

        si (vestita != m.x)
        {
            f32 limes = signum * vestita * c->p.coxae * c->p.ambitus;

            extra = limes > extra ? limes : extra;
        }
        r.x = signum * (signum * r.x + (extra
            - signum * r.x) * demissa);
    }
    redde r;
}

/* cuspis baculi humi */
interior StereometriaVector
_cuspidis_meta (
    constans HerosCorpus* c,
            constans f32* m)
{
    si (c->commune)
    {
        redde _v(m);
    }
    redde stereometria_vector(m[ZEPHYRUM] * c->p.umeri * c->p.ambitus,
        m[I], m[II] * c->p.crura);
}

/* genu ultra CXL gradus non flectitur: talus coxae brevis cruris non
 * propior */
interior StereometriaVector
_talum_arcere (
     constans Officina* o,
    StereometriaVector  coxa,
    StereometriaVector  talus,
 StereometriaQuaternio  q)
{
    StereometriaVector via  = stereometria_subtrahere(talus, coxa);
                   f32 d    = stereometria_longitudo(via);
                   f32 minima = CRURIS_LONGITUDO * o->corpus.p.crura
                       * 0.34f;

    si (o->corpus.commune && !o->morati)
    {
        redde talus;
    }
    si (d >= minima)
    {
        redde talus;
    }
    /* deorsum, non a coxa: aliter pes sub coxa transiens saliret */
    via    = stereometria_quaternio_revertere(q, via);
    via.y  = -(f32)sqrt((f64)(minima * minima - via.x * via.x - via.z
        * via.z));
    redde stereometria_addere(coxa, stereometria_quaternio_vertere(q,
        via));
}

/* planta in aere: digiti ad tibiam non nimis attolluntur */
interior f32
_plantae_gradus (
          constans Cursus* c,
        constans Officina* o,
             constans f32* p,
       StereometriaVector  genu,
       StereometriaVector  talus,
    StereometriaQuaternio  q)
{
    StereometriaVector t       = stereometria_subtrahere(genu, talus);
                   f32 pondus  = (p[I] - 0.20f) / 0.12f;
                   f32 minimus;

    si (o->corpus.commune && !o->morati)
    {
        redde p[III];
    }
    si (c->pedes_corporis)
    {
        t = stereometria_quaternio_revertere(q, t);
    }
    pondus   = pondus < 0.0f ? 0.0f : pondus > 1.0f ? 1.0f : pondus;
    minimus  = (f32)atan2((f64)t.z, (f64)t.y) / GRADUS
        - TALI_MAXIMUS;
    redde p[III] >= minimus ? p[III] : p[III] + (minimus - p[III])
        * pondus;
}

/* passus crurum brevium: paulo longior quam crura ipsa, et celerior */
interior f32
_passus_ratio (
    constans HerosCorpus* c)
{
    redde (f32)pow((f64)c->p.crura, 0.6);
}

/* quo pelvis et pedes moveantur ut metae murum, marginem, humum
 * mundi attingant, quae cum animali non crescunt */
interior vacuum
_adducere (
    constans Cursus* c,
           Officina* o,
                f32  u)
{
    constans HerosCorpus* p      = &o->corpus;
                   Situs  situs  = _situs(c);
                     f32  w      = 1.0f;
      StereometriaVector  umerus = heros_articuli_locus(
          HEROIS_BRACCHIUM_SINISTRUM);

    o->adductio  = stereometria_vector(0.0f, 0.0f, 0.0f);
    o->pedum_y   = 0.0f;
    o->passus    = p->p.crura;
    si (p->commune)
    {
        redde;
    }
    si (c->lex)
    {
        /* crus extentum passum ferat: pelvis descendit */
        f32 z      = MAXIMUM_PASSUS * _passus_ratio(p);
        f32 crus   = CRURIS_LONGITUDO * p->p.crura;
        f32 altum  = crus * crus - z * z;

        o->passus  = _passus_ratio(p);
        altum      = altum > 0.0f ? (f32)sqrt((f64)altum) : 0.0f;
        altum      = altum < crus * 0.75f ? crus * 0.75f : altum;
        o->adductio.y = altum < crus * 0.93f ? altum - crus * 0.93f
            : 0.0f;
        redde;
    }
    si (situs < SITUS_MURUS)
    {
        redde;
    }
    si (situs == SITUS_MARGO_PRENSUS)
    {
        w = u < 0.3f ? u / 0.3f : 1.0f;
    }
    si (situs == SITUS_MARGO_RELICTUS)
    {
        w = 1.0f - u;
    }
    w              = w * w * (3.0f - 2.0f * w);
    o->adductio.z  = w * MURI_Z * (o->ratio_scalae - p->p.bracchia);
    o->passus      += w * (o->ratio_scalae - p->p.crura);
    si (situs != SITUS_MURUS)
    {
        o->adductio.y = w * (MARGINIS_Y * o->ratio_scalae
            - p->loci[HEROIS_BRACCHIUM_SINISTRUM].y
            - (MARGINIS_Y - umerus.y) * p->p.bracchia);
        o->pedum_y = o->adductio.y;
    }
}

/* rotatio brevissima ab @a ad @b (normales), non ultra @limitem */
interior StereometriaQuaternio
_arcus (
    StereometriaVector a,
    StereometriaVector b,
                   f32 limes)
{
    StereometriaVector axis     = stereometria_crux(a, b);
                   f32 angulus  =
                       (f32)atan2((f64)stereometria_longitudo(
                       axis), (f64)stereometria_productum(a, b));

    limes *= GRADUS;
    redde stereometria_quaternio_ex_axe(axis, angulus > limes ? limes
        : angulus);
}

/* ictus et impressiones: palae LAMINA, quae sursum portatur, eo it quo
 * virgae cuspis */
interior b32
_pala_ferit (
      constans Cursus* c,
    constans Officina* o)
{
    redde o->fabrilis && (strncmp(c->titulus, "attack", VI) == ZEPHYRUM
        || strncmp(c->titulus, "stomp", V) == ZEPHYRUM);
}

interior vacuum
_corpus_ponere (
    constans Cursus* c,
           Officina* o,
                i32  clavis)
{
               constans Habitus* h = &o->habitus[clavis];
                          Sedes* s = o->sedes[clavis];
             StereometriaVector  coxae = stereometria_vector(0.0f,
                 o->corpus.coxa_y, 0.0f);
          StereometriaQuaternio  q = _gyrus(h->v[PARS_VOLUTIO]);
                   constans f32* b = h->v[PARS_BACULUM];
                            i32  k;

    s[HEROIS_RADIX].rotatio  = q;
    s[HEROIS_RADIX].locus    = stereometria_addere(_pelvis(&o->corpus,
        h->v[PARS_PELVIS]), stereometria_subtrahere(coxae,
            stereometria_quaternio_vertere(q, coxae)));
    s[HEROIS_RADIX].locus    = stereometria_addere(
        s[HEROIS_RADIX].locus, o->adductio);
    per (k = I; k < (i32)HEROIS_CRUS_SINISTRUM; k++)
    {
        si (   k >= (i32)HEROIS_BRACCHIUM_SINISTRUM
            && k <= (i32)HEROIS_ANTEBRACCHIUM_DEXTRUM)
        {
            perge;
        }
        s[k] = _ex_parente(&o->corpus, s, k);
        si (k == (i32)HEROIS_CORPUS)
        {
            s[k].rotatio = stereometria_quaternio_multiplicare(q,
                _gyrus(h->v[PARS_TRUNCUS]));
        }
        si (k == (i32)HEROIS_CAPUT)
        {
            s[k].rotatio = stereometria_quaternio_multiplicare(
                s[k].rotatio, _gyrus(h->v[PARS_CAPUT]));
        }
    }
    per (k = ZEPHYRUM; k < II; k++)
    {
                constans f32* m       = h->v[PARS_MANUS_S + k];
                constans f32* p       = h->v[PARS_PES_S + k];
                         f32  signum  = k ? -1.0f : 1.0f;
                         i32  manus   = (i32)HEROIS_MANUS_SINISTRA + k;
                         i32  pes     = (i32)HEROIS_PES_SINISTER + k;
          StereometriaVector  meta;
          StereometriaVector  polus;
          StereometriaVector  manu;
              constans Sedes* corpus = &s[HEROIS_CORPUS];
                         f32  gyrus[III];

        /* cubitus retro et deorsum; manu elata extra et deorsum */
        f32 elata = (m[I] - 2.1f) / 0.8f;

        elata  = elata < 0.0f ? 0.0f : elata > 1.0f ? 1.0f : elata;
        manu   = _v(m);
        meta   = stereometria_addere(corpus->locus,
            stereometria_quaternio_vertere(corpus->rotatio,
                stereometria_subtrahere(_carpi_meta(&o->corpus, signum,
                    manu, _extra_vestem(o->latus_vestis, signum, m)),
                    o->corpus.loci[HEROIS_CORPUS])));
        polus = stereometria_quaternio_vertere(corpus->rotatio,
            stereometria_vector(signum * (0.35f + 0.60f * elata
                + 0.30f * o->latus_vestis), -0.30f
                - 0.40f * elata, -1.0f + 0.85f * elata));
        _membrum_ponere(&o->corpus, s, (i32)HEROIS_BRACCHIUM_SINISTRUM
            + II * k,
            (i32)HEROIS_ANTEBRACCHIUM_SINISTRUM + II * k, manus, meta,
            polus, -1.0f);
        gyrus[ZEPHYRUM]  = m[III];
        gyrus[I]         = 0.0f;
        gyrus[II]        = 0.0f;
        s[manus].rotatio = stereometria_quaternio_multiplicare(
            s[manus].rotatio, _gyrus(gyrus));

        meta = _tali_meta(o, p);
        si (c->pedes_corporis)
        {
            meta = stereometria_addere(s[HEROIS_RADIX].locus,
                stereometria_quaternio_vertere(q, meta));
        }
        meta = _talum_arcere(o, _ex_parente(&o->corpus, s,
            (i32)HEROIS_CRUS_SINISTRUM + k).locus, meta,
            c->pedes_corporis ? q
            : stereometria_quaternio_identitas());
        polus = stereometria_quaternio_vertere(q, stereometria_vector(
            signum * 0.12f, 0.15f, 1.0f));
        _membrum_ponere(&o->corpus, s, (i32)HEROIS_CRUS_SINISTRUM + k,
            (i32)HEROIS_TIBIA_SINISTRA + k, pes, meta, polus, 1.0f);
        gyrus[ZEPHYRUM]  = _plantae_gradus(c, o, p, s[(i32)
            HEROIS_TIBIA_SINISTRA + k].locus, s[pes].locus, q);
        gyrus[I]         = signum * 7.0f + (c->pedes_corporis ? 0.0f
            : h->v[PARS_VOLUTIO][I] * 0.35f);
        s[pes].rotatio   = c->pedes_corporis
            ? stereometria_quaternio_multiplicare(q, _gyrus(gyrus))
            : _gyrus(gyrus);
    }
    s[HEROIS_STOLA_ANTERIOR] = _ex_parente(&o->corpus, s,
        HEROIS_STOLA_ANTERIOR);
    s[HEROIS_STOLA_POSTERIOR] = _ex_parente(&o->corpus, s,
        HEROIS_STOLA_POSTERIOR);
    s[HEROIS_MANDIBULA] = _ex_parente(&o->corpus, s,
        HEROIS_MANDIBULA);
    s[HEROIS_BACULUM] = _ex_parente(&o->corpus, s,
        HEROIS_BACULUM);
    si (b[III] > 0.5f)
    {
        StereometriaVector ad = b[III] > 1.5f ? _cuspidis_meta(
            &o->corpus, b)
            : stereometria_addere(s[HEROIS_BACULUM].locus,
                stereometria_scalare(_v(b), _pala_ferit(c, o) ? -1.0f
                    : 1.0f));

        s[HEROIS_BACULUM].rotatio = _rotatio_ossis(
            s[HEROIS_BACULUM].locus, ad, stereometria_vector(0.3f, 0.4f,
                1.0f));
    }
    s[HEROIS_PERSPICILLA] = _ex_parente(&o->corpus, s,
        HEROIS_PERSPICILLA);
    s[HEROIS_SCINTILLA] = _ex_parente(&o->corpus, s,
        HEROIS_SCINTILLA);
    si (o->cornuta)
    {
        constans Sedes* caput = &s[HEROIS_CAPUT];

        s[HEROIS_SCINTILLA].rotatio = caput->rotatio;
        s[HEROIS_SCINTILLA].locus = stereometria_addere(caput->locus,
            stereometria_quaternio_vertere(caput->rotatio, o->apex));
    }
    s[HEROIS_PALLIUM] = _ex_parente(&o->corpus, s, HEROIS_PALLIUM);
    s[HEROIS_FAVILLA]   = _ex_parente(&o->corpus, s, HEROIS_FAVILLA);
    s[HEROIS_CUCULLUS]  = _ex_parente(&o->corpus, s, HEROIS_CUCULLUS);
    s[HEROIS_RUTABULUM]  = _ex_parente(&o->corpus, s,
        HEROIS_RUTABULUM);
    si (h->v[PARS_RUTABULUM][III] > 0.5f)
    {
        s[HEROIS_RUTABULUM].rotatio = _arcus(stereometria_vector(
            HEROIS_RUTABULI_DIRECTIO), _v(h->v[PARS_RUTABULUM]),
            180.0f);
    }
}


/* ==================================================
 * Pendula
 * ================================================== */

nomen structura {
                   i32 articulus;
    StereometriaVector brachium;    /* a cardine ad pondus, quies */
                   f32 rigor;       /* elastrum, per secundam^2 */
                   f32 mora;        /* per secundam */
                   f32 gravitas;    /* 0 corpus sequitur, 1 semper
                                     * deorsum pendet */
                   f32 ventus;
                   f32 limes;       /* gradus */
} Pendulum;

/* parentes ante liberos */
hic_manens constans Pendulum PENDULA[] = {
    { HEROIS_CAUDA, { 0.0f, -0.50f, -0.27f }, 90.0f, 9.0f, 0.35f, 1.0f,
        70.0f },
    { HEROIS_CAUDA_APEX, { 0.0f, -0.53f, 0.05f }, 70.0f, 7.0f, 0.10f,
        1.0f, 50.0f },
    { HEROIS_CAUDA_CUSPIS, { 0.0f, -0.40f, 0.05f }, 60.0f, 6.0f, 0.05f,
        1.0f, 40.0f },
    { HEROIS_SARCINA, { 0.0f, -0.60f, -0.36f }, 420.0f, 16.0f, 0.03f,
        0.10f, 7.0f },
    { HEROIS_SACCUS, { 0.04f, -0.55f, 0.04f }, 60.0f, 4.0f, 0.75f,
        0.35f,
        50.0f },
    { HEROIS_PETASI_APEX, { 0.25f, 0.38f, -0.37f }, 260.0f, 9.0f, 0.0f,
        0.35f, 16.0f },
    /* patina gravis ab unco libera: diu oscillat */
    { HEROIS_PATINA, { 0.0f, -0.42f, -0.02f }, 75.0f, 2.2f, 0.75f,
        0.10f,
        38.0f },
    { HEROIS_LACINIA_SINISTRA, { 0.40f, -0.50f, 0.0f }, 120.0f, 11.0f,
        0.15f, 0.45f, 32.0f },
    { HEROIS_LACINIA_DEXTRA, { -0.40f, -0.50f, 0.0f }, 120.0f, 11.0f,
        0.15f, 0.45f, 32.0f },
    { HEROIS_PERA, { 0.08f, -0.26f, 0.0f }, 130.0f, 7.0f, 0.60f, 0.15f,
        16.0f },
    { HEROIS_FOCALE, { 0.0f, -0.45f, 0.02f }, 110.0f, 8.0f, 0.55f,
        0.55f,
        60.0f },
    { HEROIS_AURIS_SINISTRA, { 0.12f, 0.46f, 0.0f }, 500.0f, 20.0f,
        0.0f, 0.45f, 22.0f },
    { HEROIS_AURIS_DEXTRA, { -0.12f, 0.46f, 0.0f }, 500.0f, 20.0f,
        0.0f, 0.45f, 22.0f },
    { HEROIS_PILLEUS, { 0.0f, 0.35f, 0.0f }, 900.0f, 26.0f, 0.0f, 0.10f,
        5.0f },
    /* flamma sursum stat et a cursu retro flectitur */
    { HEROIS_FLAMMA, { 0.0f, 0.42f, 0.0f }, 120.0f, 9.0f, 0.75f, 2.2f,
        55.0f },
    /* sinus a bracchio elato recte deorsum cadunt */
    { HEROIS_SINUS_SINISTER, { 0.0f, -0.60f, 0.0f }, 120.0f, 8.0f,
        0.92f, 0.45f, 130.0f },
    { HEROIS_SINUS_DEXTER, { 0.0f, -0.60f, 0.0f }, 120.0f, 8.0f,
        0.92f, 0.45f, 130.0f }
};

/* cauda longa in solo iacens: non pendet, sed trans et sursum parum
 * sequitur; pro tribus primis PENDULIS */
hic_manens constans Pendulum CAUDA_LONGA[III] = {
    { HEROIS_CAUDA, { 0.0f, -0.30f, -0.60f }, 130.0f, 12.0f, 0.10f,
        0.10f, 12.0f },
    { HEROIS_CAUDA_APEX, { 0.25f, 0.0f, -0.60f }, 90.0f, 9.0f, 0.0f,
        0.15f, 22.0f },
    { HEROIS_CAUDA_CUSPIS, { 0.20f, 0.60f, 0.0f }, 80.0f, 6.0f, 0.0f,
        0.45f, 30.0f }
};

/* trica per tergum pendens (vide heros_unicornis.c): brachia a cardine
 * ad cardinem */
hic_manens constans Pendulum TRICA[III] = {
    { HEROIS_CAUDA, { -0.05f, -0.62f, -0.13f }, 110.0f, 7.0f, 0.45f,
        0.60f, 75.0f },
    { HEROIS_CAUDA_APEX, { -0.01f, -0.49f, -0.10f }, 80.0f, 5.5f, 0.45f,
        0.70f, 75.0f },
    { HEROIS_CAUDA_CUSPIS, { 0.0f, -0.80f, -0.19f }, 60.0f, 4.5f, 0.45f,
        0.80f, 75.0f }
};

/* trica tergum et pallium non intrat: in spatio trunci non magis
 * prorsum spectat quam in quiete */
interior StereometriaVector
_extra_tergum (
       StereometriaVector b,
       StereometriaVector brachium,
    StereometriaQuaternio truncus)
{
    StereometriaVector retro = stereometria_quaternio_vertere(truncus,
        stereometria_vector(0.0f, 0.0f, -1.0f));
                   f32 a = stereometria_productum(b, retro)
                       + stereometria_normalizare(brachium).z;

    redde a >= 0.0f ? b : stereometria_normalizare(
        stereometria_subtrahere(b, stereometria_scalare(retro, a)));
}

/* patina in tabulas arcae non intrat: a tergo eius semper manet */
interior StereometriaVector
_extra_arcam (
       StereometriaVector b,
    StereometriaQuaternio arca)
{
    StereometriaVector retro = stereometria_quaternio_vertere(arca,
        stereometria_vector(0.0f, 0.0f, -1.0f));
                   f32 a = stereometria_productum(b, retro);

    redde a >= 0.0f ? b : stereometria_normalizare(
        stereometria_subtrahere(b, stereometria_scalare(retro, a)));
}

/* quo cauda ex ingenio animalis spectet */
interior StereometriaVector
_brachium_moratum (
      constans Cursus* c,
    constans Officina* o,
    constans Pendulum* p,
                  i32  clavis)
{
                   f32 sursum;
    StereometriaVector b;

    si (   !o->morati || (p->articulus != (i32)HEROIS_CAUDA
        && p->articulus != (i32)HEROIS_CAUDA_APEX))
    {
        redde p->brachium;
    }
    sursum = p->articulus == (i32)HEROIS_CAUDA ? o->mores.cauda
        : o->mores.cuspis;
    b = stereometria_quaternio_vertere(stereometria_quaternio_ex_axe(
        stereometria_vector(1.0f, 0.0f, 0.0f), sursum * GRADUS),
        p->brachium);
    redde stereometria_quaternio_vertere(stereometria_quaternio_ex_axe(
        stereometria_vector(0.0f, 1.0f, 0.0f), heros_mores_vibratio(
            &o->mores, _incessus(c), (f32)clavis / (f32)(o->clavium
                - I)) * GRADUS), b);
}

/* quo cauda humi iacens tendat: retro, ut pars superior eius */
interior StereometriaVector
_retro (
    constans Sedes* sedes,
               i32  articulus)
{
    StereometriaVector v = stereometria_vector(0.0f, 0.0f, -1.0f);

    si (articulus == (i32)HEROIS_CAUDA_APEX)
    {
        v = stereometria_quaternio_vertere(sedes[HEROIS_CAUDA].rotatio,
            stereometria_vector(0.0f, -0.50f, -0.27f));
        v.y = 0.0f;
        si (v.z > -0.05f)
        {
            v.z = -0.05f;
        }
    }
    redde stereometria_normalizare(v);
}

/* cauda longa humi iacet, non sub humo. Quo altius tollenda est, eo
 * magis @retro tendit: aliter inter pedes et tergum saliret */
interior StereometriaVector
_supra_humum (
    StereometriaVector b,
                   f32 cardo_y,
                   f32 longitudo,
    StereometriaVector retro)
{
                   f32 y = (CAUDA_HUMUS - cardo_y) / longitudo;
                   f32 w;
                   f32 s;
    StereometriaVector planum;

    si (b.y >= y)
    {
        redde b;
    }
    y = y > 0.95f ? 0.95f : y;
    w = (y - b.y) * 4.0f;
    w = w > 1.0f ? 1.0f : w;
    planum  = stereometria_vector(b.x * (1.0f - 0.6f * w), 0.0f,
        b.z * (1.0f - w));
    planum  = stereometria_normalizare(stereometria_addere(planum,
        stereometria_scalare(retro, w + 0.01f)));
    s = (f32)sqrt(1.0 - (f64)(y * y));
    redde stereometria_vector(planum.x * s, y, planum.z * s);
}

interior vacuum
_pendulum_agere (
      constans Cursus* c,
             Officina* o,
    constans Pendulum* p)
{
                   b32 cauda = p->articulus == (i32)HEROIS_CAUDA
                       || p->articulus == (i32)HEROIS_CAUDA_APEX
                       || (o->trica && p->articulus
                           == (i32)HEROIS_CAUDA_CUSPIS);
                   b32 humi = cauda && !o->corpus.commune
                       && !o->cauda_longa
                       && _situs(c) == SITUS_HUMUS;
                   f32 limes = p->limes + (cauda ? (f32)fabs((f64)(
                       p->articulus == (i32)HEROIS_CAUDA
                       ? o->mores.cauda : o->mores.cuspis))
                       + (f32)fabs((f64)o->mores.vibratio)
                       + (humi ? 40.0f : 0.0f) : 0.0f);
    StereometriaVector metae[CLAVES];
    StereometriaVector locus;
    StereometriaVector velocitas = stereometria_vector(0.0f, 0.0f,
        0.0f);
                   f32 longitudo = stereometria_longitudo(p->brachium)
                       * (cauda ? o->corpus.p.cauda : 1.0f);
                   f32 dt = c->duratio / (f32)((o->clavium - I)
                       * MINUTIAE);
                   i32 circuitus  = c->circulus ? (i32)(4.0f
                       / c->duratio)
                       + II : II;
                   i32 r;
                   i32 k;
                   i32 j;
                   b32 lacinia = p->articulus
                       == (i32)HEROIS_LACINIA_SINISTRA
                       || p->articulus == (i32)HEROIS_LACINIA_DEXTRA;

    per (k = ZEPHYRUM; k < o->clavium; k++)
    {
                     Sedes s = _ex_parente(&o->corpus, o->sedes[k],
                         p->articulus);
        StereometriaVector d;

        si (   o->cauda_longa && (   p->articulus
            == (i32)HEROIS_CAUDA_APEX
            || p->articulus == (i32)HEROIS_CAUDA_CUSPIS))
        {
            s.rotatio = stereometria_quaternio_multiplicare(
                o->caudae[k], s.rotatio);
        }

        si (lacinia && !o->tunica_clausa)
        {
            /* femur elatum pannum secum tollit */
            constans Sedes* femur = &o->sedes[k][
                HEROIS_CRUS_SINISTRUM + (p->articulus
                    == (i32)HEROIS_LACINIA_DEXTRA ? I : ZEPHYRUM)];

            s.rotatio = stereometria_quaternio_slerp(s.rotatio,
                femur->rotatio, 0.30f);
        }
        d = stereometria_miscere(stereometria_quaternio_vertere(
            s.rotatio, _brachium_moratum(c, o, p, k)), p->brachium,
            p->gravitas);
        si (humi)
        {
            d = _supra_humum(stereometria_normalizare(d), s.locus.y,
                longitudo, _retro(o->sedes[k], p->articulus));
        }
        o->sedes[k][p->articulus] = s;
        metae[k] = stereometria_addere(s.locus, stereometria_scalare(
            stereometria_normalizare(d), longitudo));
    }
    si (lacinia && o->tunica_clausa)
    {
        /* laciniae rigidae seorsum motae suturam tergi aperirent;
         * pannus (heros_pannus.h) eas nihilominus movet */
        redde;
    }
    locus = metae[ZEPHYRUM];
    per (r = ZEPHYRUM; r < circuitus; r++)
    {
        per (k = ZEPHYRUM; k < o->clavium; k++)
        {
            Sedes* s = &o->sedes[k][p->articulus];

            si (r + I == circuitus)
            {
                StereometriaVector a = stereometria_normalizare(
                    stereometria_quaternio_vertere(s->rotatio,
                        p->brachium));
                StereometriaVector b = stereometria_normalizare(
                    stereometria_subtrahere(locus, s->locus));

                si (humi)
                {
                    b = _supra_humum(b, s->locus.y, longitudo, _retro(
                        o->sedes[k], p->articulus));
                }
                si (cauda && o->trica)
                {
                    b = _extra_tergum(b, p->brachium,
                        o->sedes[k][HEROIS_CORPUS].rotatio);
                }
                si (p->articulus == (i32)HEROIS_PATINA)
                {
                    b = _extra_arcam(b, o->sedes[k][HEROIS_SARCINA
                        ].rotatio);
                }
                s->rotatio = stereometria_quaternio_multiplicare(
                    _arcus(a, b, limes), s->rotatio);
            }
            si (k + I == o->clavium)
            {
                frange;
            }
            per (j = ZEPHYRUM; j < MINUTIAE; j++)
            {
                f32 u = (f32)(j + I) / (f32)MINUTIAE;
                /* actus semel currens: prius in prima clave quiescit */
                StereometriaVector meta = !c->circulus && r == ZEPHYRUM
                    ? metae[ZEPHYRUM] : stereometria_miscere(metae[k],
                        metae[k + I], u);
                StereometriaVector vis = stereometria_scalare(
                    stereometria_subtrahere(meta, locus), p->rigor);

                vis = stereometria_addere(vis, stereometria_scalare(
                    _v(o->habitus[k].v[PARS_VENTUS]), p->ventus));
                vis = stereometria_subtrahere(vis,
                    stereometria_scalare(velocitas, p->mora));
                velocitas = stereometria_addere(velocitas,
                    stereometria_scalare(vis, dt));
                locus = stereometria_addere(locus,
                    stereometria_scalare(velocitas, dt));
            }
        }
    }
}

/* manu aut labris tentum (sibilus) a pendulo ad directionem suam it */
interior vacuum
_focale_tollere (
             Officina* o,
    constans Pendulum* p)
{
    i32 k;

    per (k = ZEPHYRUM; k < o->clavium; k++)
    {
        constans f32* v = o->habitus[k].v[PARS_FOCALE];
               Sedes* s = &o->sedes[k][HEROIS_FOCALE];

        si (v[III] > 0.0f)
        {
            StereometriaVector ad = stereometria_quaternio_vertere(
                o->sedes[k][HEROIS_CORPUS].rotatio, _v(v));

            s->rotatio = stereometria_quaternio_slerp(s->rotatio,
                _arcus(p->brachium, ad, 180.0f), v[III] > 1.0f ? 1.0f
                    : v[III]);
        }
    }
}


/* ==================================================
 * Coctio
 * ================================================== */

interior b32
_canalem_scribere (
            StatuaCyclus* cyclus,
       constans Officina* o,
                     f32* tempora,
                     i32  articulus,
        StatuaProprietas  proprietas,
                     f32  scala,
                 Piscina* piscina)
{
              i32 n         = proprietas
                  == STATUA_ROTATIO ? IV : III;
              s32 parens    =
                  heros_articuli_parens(articulus);
    StatuaCanalis* canalis  = &cyclus->canales[cyclus->canalium];
              i32  k;

    canalis->nodus       = (s32)articulus;
    canalis->proprietas  = proprietas;
    canalis->gradatim    = FALSUM;
    canalis->clavium     = o->clavium;
    canalis->tempora     = tempora;
    canalis->valores = (f32*)piscina_allocare_ordinatum(piscina,
        (memoriae_index)(o->clavium * n) * magnitudo(f32), IV);
    si (!canalis->valores)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < o->clavium; k++)
    {
            constans Sedes* s = &o->sedes[k][articulus];
                       f32* v = canalis->valores + k * n;
        StereometriaVector  t = s->locus;

        si (proprietas == STATUA_ROTATIO)
        {
            StereometriaQuaternio q = s->rotatio;

            si (parens >= ZEPHYRUM)
            {
                q = stereometria_quaternio_multiplicare(
                    stereometria_quaternio_coniugare(o->sedes[k][
                        parens].rotatio), q);
            }
            q            = stereometria_quaternio_normalizare(q);
            v[ZEPHYRUM]  = q.x;
            v[I]         = q.y;
            v[II]        = q.z;
            v[III]       = q.w;
            perge;
        }
        si (proprietas == STATUA_SCALA)
        {
            v[ZEPHYRUM]  = o->scalae[k][articulus];
            v[I]         = v[ZEPHYRUM];
            v[II]        = v[ZEPHYRUM];
            si (   articulus == (i32)HEROIS_OCULUS_SINISTER || articulus
                == (i32)HEROIS_OCULUS_DEXTER)
            {
                v[ZEPHYRUM]  = 1.0f;
                v[II]        = 1.0f;
            }
            perge;
        }
        si (parens >= ZEPHYRUM)
        {
            constans Sedes* p = &o->sedes[k][parens];

            t = stereometria_quaternio_vertere(
                stereometria_quaternio_coniugare(p->rotatio),
                stereometria_subtrahere(t, p->locus));
        }
        v[ZEPHYRUM]  = t.x * scala;
        v[I]         = t.y * scala;
        v[II]        = t.z * scala;
    }
    cyclus->canalium++;
    redde VERUM;
}

/* nictus: bis in quiete, semel in ceteris longis */
interior f32
_palpebra (
    f32 t,
    f32 duratio)
{
    f32 a = (f32)fabs((f64)(t - 0.62f));
    f32 b = (f32)fabs((f64)(t - 2.45f));

    si (duratio < 1.0f)
    {
        redde 1.0f;
    }
    redde a < 0.05f || b < 0.05f ? 0.12f : 1.0f;
}

/* stella virgae: ante ictum crescit, post eum exstinguitur, interim
 * micat */
interior f32
_coruscatio (
    constans Cursus* c,
                f32  t)
{
    f32 a = t - c->ictus;
    f32 v;

    si (c->ictus < 0.0f)
    {
        redde 0.0f;
    }
    v = a < 0.0f ? 1.0f + a / 0.16f : 1.0f - a / 0.24f;
    redde v <= 0.0f ? 0.0f : v * (1.0f + 0.22f * _sin(t * 11.0f));
}

/* flamma favillae: in pugna alta, alias humilis; vices integrae, ut
 * circulus claudatur */
interior f32
_ardor (
    constans Cursus* c,
                f32  t)
{
    f32 u = t / c->duratio;
    f32 a = (f32)floor((f64)(c->duratio * 2.5f + 1.0f));
    f32 b = (f32)floor((f64)(c->duratio * 5.5f + 1.0f));

    redde (c->ictus < 0.0f ? 0.62f : 1.10f) * (1.0f + 0.10f * _sin(a
        * u) + 0.07f * _sin(b * u));
}

/* cauda longa humi iacet: @finis, ubi pars proxima incipit, infra solum
 * non descendit. Partes sequentes inclinationem novam non accipiunt */
interior vacuum
_in_solo (
    constans Cursus* c,
           Officina* o,
                i32  articulus,
                i32  finis)
{
    StereometriaVector os = stereometria_subtrahere(
        o->corpus.loci[finis], o->corpus.loci[articulus]);
                   f32 longitudo = stereometria_longitudo(os);
                   i32 k;

    per (k = ZEPHYRUM; k < o->clavium; k++)
    {
                     Sedes* s = &o->sedes[k][articulus];
        StereometriaVector  a = stereometria_quaternio_vertere(
            s->rotatio, os);
        StereometriaVector b = a;
                       f32 y = CAUDAE_SOLUM - s->locus.y;
                       f32 h = (f32)sqrt((f64)(a.x * a.x + a.z
                           * a.z));
                       f32 w;

        o->caudae[k]  = stereometria_quaternio_identitas();
        y             = y > longitudo * 0.9f ? longitudo * 0.9f : y;
        si (c->pedes_corporis || a.y >= y || h < 0.001f)
        {
            perge;
        }
        w                 = (f32)sqrt((f64)(longitudo * longitudo - y
            * y)) / h;
        b                 = stereometria_vector(a.x * w, y, a.z * w);
        s->rotatio        =
            stereometria_quaternio_multiplicare(_arcus(a,
            b, 180.0f), s->rotatio);
        o->caudae[k]      = _arcus(b, a, 180.0f);
    }
}

interior constans Cursus*
_cyclum_eligere (
    constans Officina* o,
                  i32  index)
{
    i32 k;

    per (k = ZEPHYRUM; o->fabrilis && k < (i32)(magnitudo(FABRILES)
        / magnitudo(FABRILES[ZEPHYRUM])); k++)
    {
        si (strcmp(FABRILES[k].titulus, CYCLI[index].titulus)
            == ZEPHYRUM)
        {
            redde &FABRILES[k];
        }
    }
    redde &CYCLI[index];
}

/* notae otii partium quas nominat, a quiete et ad quietem ductae */
interior vacuum
_otium_legere (
     constans Officina* o,
       constans Cursus* c,
                   f32  t,
      constans Habitus* quies,
               Habitus* h)
{
    constans HerosNota* notae = o->otium->notae;
                  Nota  plenae[OTII_NOTAE + III];
                Cursus  g = *c;
                   i32  k = ZEPHYRUM;

    dum (notae[k].tempus >= 0.0f)
    {
        i32 pars = notae[k].pars;
        /* modus in medio cursu non mutatur */
        b32 modo = pars == (i32)PARS_BACULUM
            || pars == (i32)PARS_RUTABULUM;
        i32 n = ZEPHYRUM;

        si (   notae[k].tempus > 0.0f
            && (!modo || notae[k].v[III] == quies->v[pars][III]))
        {
            plenae[n].tempus  = 0.0f;
            plenae[n].pars    = pars;
            memcpy(plenae[n].v, quies->v[pars],
                magnitudo(plenae[n].v));
            n++;
        }
        per (; notae[k].tempus >= 0.0f && notae[k].pars == pars; k++)
        {
            si (n <= OTII_NOTAE)
            {
                plenae[n++] = notae[k];
            }
        }
        si (   notae[k - I].tempus < c->duratio
            && (!modo || notae[k - I].v[III] == quies->v[pars][III]))
        {
            plenae[n].tempus  = c->duratio;
            plenae[n].pars    = pars;
            memcpy(plenae[n].v, quies->v[pars],
                magnitudo(plenae[n].v));
            n++;
        }
        plenae[n].tempus  = -1.0f;
        plenae[n].pars    = (i32)PARTES;
        g.notae           = plenae;
        g.circulus        = FALSUM;
        _notas_legere(&g, pars, t, h->v[pars]);
    }
}

/* habitus cycli ad tempus, gestibus propriis iam impositis */
interior vacuum
_habitum_legere (
    constans Officina* o,
      constans Cursus* c,
                  f32  t,
              Habitus* h)
{
    i32 j;

    memcpy(h->v, QUIES, magnitudo(QUIES));
    si (c->lex)
    {
        c->lex(t / c->duratio, h);
    }
    alioquin
    {
        per (j = ZEPHYRUM; j < PARTES; j++)
        {
            _notas_legere(c, j, t, h->v[j]);
        }
    }
    per (j = ZEPHYRUM; o->gestus && o->gestus->notae[j].tempus
        >= 0.0f; j++)
    {
        i32 pars = o->gestus->notae[j].pars;

        si (!j || o->gestus->notae[j - I].pars != pars)
        {
            Cursus g = *c;

            /* tempora gestus cycli communis sunt, etsi corpus
             * passus breviores facit */
            g.notae    = o->gestus->notae;
            g.duratio  = heros_motus_duratio(c->titulus);
            _notas_legere(&g, pars, g.duratio == c->duratio ? t
                : t * g.duratio / c->duratio, h->v[pars]);
        }
    }
}

interior b32
_cyclum_coquere (
         StatuaCyclus* cyclus,
      constans Cursus* c,
             Officina* o,
                  f32  scala,
              Piscina* piscina)
{
    constans Cursus* quies = _cyclum_eligere(o, ZEPHYRUM);
            Habitus  initium;
                f32  vices = (f32)floor((f64)(c->duratio
                    / quies->duratio + 0.5f));
                f32* tempora;
                i32  k;
                i32  j;

    vices = vices < 1.0f ? 1.0f : vices;
    si (o->otium)
    {
        _habitum_legere(o, quies, 0.0f, &initium);
    }
    /* crura brevia sub coxis transeunt: tibia inter claves saliret */
    o->clavium = (i32)(c->duratio * FREQUENTIA * ((!o->corpus.commune
        || o->morati) && c->duratio < 2.0f ? 2.0f : 1.0f) + 0.5f) + I;
    o->clavium = o->clavium < VI ? VI : o->clavium > CLAVES ? CLAVES
        : o->clavium;
    tempora = (f32*)piscina_allocare_ordinatum(piscina,
        (memoriae_index)o->clavium * magnitudo(f32), IV);
    cyclus->canales = (StatuaCanalis*)piscina_allocare_ordinatum(
        piscina, (memoriae_index)(HEROIS_ARTICULI + CANALES_ALII)
            * magnitudo(StatuaCanalis), VIII);
    si (!tempora || !cyclus->canales)
    {
        redde FALSUM;
    }
    cyclus->titulus   = chorda_ex_literis(c->titulus, piscina);
    cyclus->duratio   = c->duratio;
    cyclus->canalium  = ZEPHYRUM;
    per (k = ZEPHYRUM; k < o->clavium; k++)
    {
        Habitus* h = &o->habitus[k];
            f32  t = c->duratio * (f32)k / (f32)(o->clavium - I);
            f32  phasis;
            b32  manu;

        tempora[k] = t;
        /* circulus: clavis ultima prima est */
        si (c->circulus && k + I == o->clavium)
        {
            t = 0.0f;
        }
        /* otium: quies integris vicibus currit, ut circulus claudatur */
        phasis = t / c->duratio;
        si (o->otium)
        {
            phasis  = phasis * vices
                - (f32)floor((f64)(phasis * vices));
            _habitum_legere(o, quies, phasis * quies->duratio, h);
            _otium_legere(o, c, t, &initium, h);
        }
        alioquin
        {
            _habitum_legere(o, c, t, h);
        }
        si (o->morati)
        {
            heros_mores_adhibere(&o->mores, _incessus(c), phasis, h);
        }
        si (c->speculum)
        {
            _speculari(h);
        }
        manu = h->v[PARS_BACULUM][III] > 0.5f;
        per (j = ZEPHYRUM; j < (i32)HEROIS_ARTICULI; j++)
        {
            o->scalae[k][j] = 1.0f;
        }
        o->scalae[k][HEROIS_BACULUM]           = manu ? 1.0f : 0.0f;
        o->scalae[k][HEROIS_BACULUM_SARCINAE]  = manu ? 0.0f : 1.0f;
        o->scalae[k][HEROIS_RUTABULUM]         = manu ? 1.0f : 0.0f;
        o->scalae[k][HEROIS_FLAMMA]            = _ardor(c, t)
            * (1.0f + h->v[PARS_FLAMMA][ZEPHYRUM]);
        o->scalae[k][HEROIS_SCINTILLA]          = _coruscatio(c,
            tempora[k]);
        o->scalae[k][HEROIS_OCULUS_SINISTER]    = _palpebra(tempora[k],
            c->duratio);
        o->scalae[k][HEROIS_OCULUS_DEXTER] =
            o->scalae[k][HEROIS_OCULUS_SINISTER];
        _adducere(c, o, t / c->duratio);
        _corpus_ponere(c, o, k);
    }
    per (j = ZEPHYRUM; j < (i32)(magnitudo(PENDULA)
        / magnitudo(PENDULA[ZEPHYRUM])); j++)
    {
        _pendulum_agere(c, o, o->cauda_longa && j < III
            ? &CAUDA_LONGA[j] : o->trica && j < III ? &TRICA[j]
            : &PENDULA[j]);
        si (PENDULA[j].articulus == (i32)HEROIS_FOCALE)
        {
            _focale_tollere(o, &PENDULA[j]);
        }
        si (o->cauda_longa && j < II)
        {
            _in_solo(c, o, CAUDA_LONGA[j].articulus,
                CAUDA_LONGA[j + I].articulus);
        }
    }
    per (k = ZEPHYRUM; k < o->clavium; k++)
    {
        o->sedes[k][HEROIS_BACULUM_SARCINAE] = _ex_parente(&o->corpus,
            o->sedes[k],
            HEROIS_BACULUM_SARCINAE);
    }
    per (j = ZEPHYRUM; j < (i32)HEROIS_ARTICULI; j++)
    {
        si (!_canalem_scribere(cyclus, o, tempora, j, STATUA_ROTATIO,
            scala, piscina))
        {
            redde FALSUM;
        }
    }
    si (   o->cornuta && !_canalem_scribere(cyclus, o, tempora,
        HEROIS_SCINTILLA, STATUA_TRANSLATIO, scala, piscina))
    {
        redde FALSUM;
    }
    redde _canalem_scribere(cyclus, o, tempora, HEROIS_RADIX,
            STATUA_TRANSLATIO, scala, piscina)
        && _canalem_scribere(cyclus, o, tempora, HEROIS_BACULUM,
            STATUA_SCALA, scala, piscina)
        && _canalem_scribere(cyclus, o, tempora,
            HEROIS_BACULUM_SARCINAE, STATUA_SCALA, scala, piscina)
        && _canalem_scribere(cyclus, o, tempora, HEROIS_SCINTILLA,
            STATUA_SCALA, scala, piscina)
        && _canalem_scribere(cyclus, o, tempora, HEROIS_RUTABULUM,
            STATUA_SCALA, scala, piscina)
        && _canalem_scribere(cyclus, o, tempora, HEROIS_FLAMMA,
            STATUA_SCALA, scala, piscina)
        && _canalem_scribere(cyclus, o, tempora, HEROIS_OCULUS_SINISTER,
            STATUA_SCALA, scala, piscina)
        && _canalem_scribere(cyclus, o, tempora, HEROIS_OCULUS_DEXTER,
            STATUA_SCALA, scala, piscina);
}


/* ==================================================
 * Exposita
 * ================================================== */

/* punctum nodi summum, a cardine eius. Magnitudo capitis ex ossibus non
 * legitur: pilleus cardinem suum movere potest */
interior StereometriaVector
_apicem_quaerere (
    constans Statua* statua,
                i32  nodus,
                f32  scala)
{
     StereometriaVector  summum = stereometria_vector(0.0f, 0.0f, 0.0f);
    constans StatuaRete* rete;
                    i32  k;
                    i32  j;

    si (!heros_nodus_pingitur(statua, nodus) || scala <= 0.0f)
    {
        redde summum;
    }
    rete = &statua->retia[statua->nodi[nodus].rete];
    per (k = ZEPHYRUM; k < rete->partium; k++)
    {
        constans StatuaPars* p = &statua->partes[rete->pars_prima + k];

        per (j = ZEPHYRUM; j < p->indicum; j++)
        {
            constans f32* q = statua->positiones + (memoriae_index)III
                * statua->indices[p->index_primus + j];

            si (q[I] > summum.y * scala)
            {
                summum = stereometria_vector(q[ZEPHYRUM] / scala, q[I]
                    / scala, q[II] / scala);
            }
        }
    }
    redde summum;
}

b32
heros_motus_otiosi_addere (
                 Statua* statua,
                    f32  latus_vestis,
     constans HerosMores* mores,
    constans HerosGestus* gestus,
                    i32  gestuum,
     constans HerosOtium* otia,
                    i32  otiorum,
                Piscina* piscina)
{
             Officina* o;
     HerosVestisForma  vestis;
              Piscina* opus;
        HerosMensurae  m;
                  b32  bene;
                  i32  k;
                  i32  j;

    si (!statua || statua->nodorum != (i32)HEROIS_ARTICULI)
    {
        redde FALSUM;
    }
    statua->cycli = (StatuaCyclus*)piscina_allocare_ordinatum(piscina,
        (memoriae_index)(CYCLORUM + otiorum)
            * magnitudo(StatuaCyclus), VIII);
    opus = piscina_generare_dynamicum("heros_motus", I << XX);
    si (!statua->cycli || !opus)
    {
        redde FALSUM;
    }
    o     = (Officina*)piscina_allocare_ordinatum(opus,
        magnitudo(Officina), VIII);
    bene  = o != NIHIL;
    si (bene)
    {
        /* piscina reliquias memoriae dat: articulus cuius sedes nemo
         * ponit figuram aliam alio cursu faceret, aut nullam */
        memset(o, ZEPHYRUM, magnitudo(*o));
        (vacuum)heros_corpus_ex_statua(&o->corpus, statua);
        heros_mensurae(&m);
        o->ratio_scalae = m.scala / o->corpus.scala;
        heros_mores_ordinarii(&o->mores);
        si (mores)
        {
            o->morati  = memcmp(mores, &o->mores, magnitudo(*mores))
                != ZEPHYRUM;
            o->mores   = *mores;
        }
        alioquin
        {
            o->morati = FALSUM;
        }
        o->latus_vestis   = latus_vestis;
        heros_vestem_agnoscere(&vestis, statua, &o->corpus);
        o->tunica_clausa = vestis.clausa;
        o->fabrilis = heros_nodus_pingitur(statua,
            (i32)HEROIS_RUTABULUM);
        o->trica = heros_tricam_gerit(statua, (i32)HEROIS_CAUDA,
            (i32)HEROIS_CAUDA_CUSPIS, (i32)HEROIS_BRACCHIUM_SINISTRUM);
        o->cornuta = heros_nodus_pingitur(statua,
            (i32)HEROIS_SCINTILLA) && !heros_nodus_pingitur(statua,
                (i32)HEROIS_BACULUM);
        o->apex = _apicem_quaerere(statua, (i32)HEROIS_CAPUT,
            o->corpus.scala);
        o->cauda_longa = !o->trica && heros_nodus_pingitur(statua,
            (i32)HEROIS_CAUDA_CUSPIS);
    }
    per (k = ZEPHYRUM; bene && k < CYCLORUM; k++)
    {
        Cursus c = *_cyclum_eligere(o, k);

        si (c.lex && !o->corpus.commune)
        {
            /* passus brevior, ergo crebrior: pes humi non labitur */
            c.duratio *= _passus_ratio(&o->corpus) / o->ratio_scalae;
        }
        o->gestus  = NIHIL;
        o->otium   = NIHIL;
        per (j = ZEPHYRUM; gestus && j < gestuum; j++)
        {
            si (strcmp(gestus[j].titulus, c.titulus) == ZEPHYRUM)
            {
                o->gestus = &gestus[j];
            }
        }
        bene = _cyclum_coquere(&statua->cycli[k], &c, o,
            o->corpus.scala, piscina);
    }
    per (k = ZEPHYRUM; bene && k < otiorum; k++)
    {
           Cursus c;
        character titulus[LXXX];

        memset(&c, ZEPHYRUM, magnitudo(c));
        sprintf(titulus, HEROIS_OTIUM_PRAEFIXUM "%.64s",
            otia[k].titulus);
        c.titulus   = titulus;
        c.duratio   = otia[k].duratio;
        c.circulus  = VERUM;
        c.ictus     = -1.0f;
        c.notae     = NOTAE_QUIES;
        o->otium    = &otia[k];
        o->gestus   = NIHIL;
        per (j = ZEPHYRUM; gestus && j < gestuum; j++)
        {
            o->gestus = strcmp(gestus[j].titulus, "idle") == ZEPHYRUM
                ? &gestus[j] : o->gestus;
        }
        bene = _cyclum_coquere(&statua->cycli[CYCLORUM + k], &c, o,
            o->corpus.scala, piscina);
    }
    statua->cyclorum = bene ? CYCLORUM + otiorum : ZEPHYRUM;
    piscina_destruere(opus);
    redde bene && statua_finire(statua, piscina);
}

b32
heros_motus_morati_addere (
                  Statua* statua,
                     f32  latus_vestis,
     constans HerosMores* mores,
    constans HerosGestus* gestus,
                     i32  gestuum,
                 Piscina* piscina)
{
    redde heros_motus_otiosi_addere(statua, latus_vestis, mores, gestus,
        gestuum, NIHIL, ZEPHYRUM, piscina);
}

b32
heros_motus_vestiti_addere (
     Statua* statua,
        f32  latus_vestis,
    Piscina* piscina)
{
    redde heros_motus_morati_addere(statua, latus_vestis, NIHIL, NIHIL,
        ZEPHYRUM, piscina);
}

b32
heros_motus_addere (
     Statua* statua,
    Piscina* piscina)
{
    redde heros_motus_vestiti_addere(statua, 0.0f, piscina);
}

f32
heros_motus_ictus (
    constans Statua* statua,
                s32  cyclus)
{
    si (   !statua || cyclus < ZEPHYRUM || (i32)cyclus >= CYCLORUM
        || (i32)cyclus >= statua->cyclorum)
    {
        redde -1.0f;
    }
    redde CYCLI[cyclus].ictus;
}

f32
heros_motus_duratio (
    constans character* titulus)
{
    i32 k;

    per (k = ZEPHYRUM; k < CYCLORUM; k++)
    {
        si (strcmp(CYCLI[k].titulus, titulus) == ZEPHYRUM)
        {
            redde CYCLI[k].duratio;
        }
    }
    redde -1.0f;
}

i32
heros_motus_notas_legere (
       constans Statua* statua,
    constans character* titulus,
                   i32  pars,
             HerosNota* exitus,
                   i32  capacitas)
{
    constans Cursus* c = NIHIL;
                b32  fabrilis = statua && heros_nodus_pingitur(statua,
                    (i32)HEROIS_RUTABULUM);
                i32 n = ZEPHYRUM;
                i32 k;

    per (k = ZEPHYRUM; k < CYCLORUM; k++)
    {
        c = strcmp(CYCLI[k].titulus, titulus) == ZEPHYRUM ? &CYCLI[k]
            : c;
    }
    per (k = ZEPHYRUM; fabrilis && k < (i32)(magnitudo(FABRILES)
        / magnitudo(FABRILES[ZEPHYRUM])); k++)
    {
        c = strcmp(FABRILES[k].titulus, titulus) == ZEPHYRUM
            ? &FABRILES[k] : c;
    }
    si (!c || pars >= (i32)PARTES || capacitas < VIII)
    {
        redde ZEPHYRUM;
    }
    si (c->lex)
    {
        per (k = ZEPHYRUM; k < VIII; k++)
        {
            Habitus h;

            memcpy(h.v, QUIES, magnitudo(QUIES));
            c->lex((f32)k / (f32)VIII, &h);
            exitus[k].tempus  = c->duratio * (f32)k / (f32)VIII;
            exitus[k].pars    = pars;
            memcpy(exitus[k].v, h.v[pars], magnitudo(exitus[k].v));
        }
        redde VIII;
    }
    per (k = ZEPHYRUM; c->notae[k].tempus >= 0.0f; k++)
    {
        si (c->notae[k].pars == pars && n < capacitas)
        {
            exitus[n++] = c->notae[k];
        }
    }
    si (!n)
    {
        exitus[ZEPHYRUM].tempus  = 0.0f;
        exitus[ZEPHYRUM].pars    = pars;
        memcpy(exitus[ZEPHYRUM].v, QUIES[pars],
            magnitudo(exitus[ZEPHYRUM].v));
        n = I;
    }
    redde n;
}

b32
heros_motus_speculum (
    constans character* titulus)
{
    i32 k;

    per (k = ZEPHYRUM; k < CYCLORUM; k++)
    {
        si (strcmp(CYCLI[k].titulus, titulus) == ZEPHYRUM)
        {
            redde CYCLI[k].speculum;
        }
    }
    redde FALSUM;
}
