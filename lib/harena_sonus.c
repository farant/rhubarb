/* harena_sonus.c - vide harena_sonus.h */

#include "harena_sonus.h"
#include "auditus.h"
#include "lectiones.h"
#include "sonitus.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define HORA         XII
#define TEMPUS_ANNI  I
#define SONUS_MAGNUS (HARENA_SONI - I)   /* ictus tertius percutit */

#define FERRI_LONGITUDO  6.5f     /* a iunctura ad iuncturam */
#define AXIS_X           0.58f    /* a medio carri */
#define ROTARUM_LUCRUM   0.30f

/* rotae in ferro: murmur grave, stridor tenuis super id */
hic_manens constans SonitusParametra ROTAE[] = {
    { 4.0f, 0.0f, 1.0f, 0.0f, 0.0f, 420.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.5f, 0.0f, 340.0f, 45.0f, 0.0f, 0.0f,
        0.85f, 0.0f },
    { 4.0f, 0.0f, 1.0f, 0.0f, 0.0f, 5200.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.5f, 0.0f, 2600.0f, 1500.0f, 0.0f, 0.0f,
        0.10f, 0.0f }
};

hic_manens constans structura {
    PugnaEventusGenus  eventus;
   constans character* titulus;
                  f32  lucrum;
     SonitusParametra  p;
} EFFECTUS[] = {
    /*   forma impet mora ictus remis freq cliv accel vib vibc saltus
     *   salt_t offic offcl grav acuta grad ret ampl varietas */
    { PUGNA_EVENTUS_VIBRAT, "harena_vibrat", 0.35f, { 4.0f,
        0.03f, 0.03f, 0.0f, 0.09f, 2600.0f, -6.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.5f, 0.0f, 5200.0f, 500.0f, 0.0f, 0.0f,
        0.45f, 0.1f } },
    { PUGNA_EVENTUS_PERCUTIT, "harena_percutit", 0.7f, { 4.0f,
        0.001f, 0.03f, 0.7f, 0.10f, 900.0f, -14.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.5f, 0.0f, 2600.0f, 0.0f, 0.0f, 0.0f,
        0.60f, 0.1f } },
    { PUGNA_EVENTUS_PARTITUR, "harena_partitur", 0.7f, { 3.0f,
        0.002f, 0.06f, 0.3f, 0.20f, 190.0f, 6.0f, 0.0f, 3.0f,
        18.0f, 1.5f, 0.07f, 0.5f, 0.0f, 2400.0f, 0.0f, 0.0f, 0.0f,
        0.55f, 0.05f } },
    { PUGNA_EVENTUS_MORITUR, "harena_moritur", 0.65f, { 3.0f,
        0.002f, 0.05f, 0.4f, 0.22f, 330.0f, -7.0f, 0.0f, 2.0f,
        22.0f, 1.0f, 0.0f, 0.5f, 0.0f, 2200.0f, 0.0f, 0.0f, 0.0f,
        0.55f, 0.08f } },
    { PUGNA_EVENTUS_NASCITUR, "harena_nascitur", 0.5f, { 3.0f,
        0.001f, 0.03f, 0.4f, 0.16f, 120.0f, -4.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.5f, 0.0f, 700.0f, 0.0f, 0.0f, 0.0f,
        0.60f, 0.05f } },
    { PUGNA_EVENTUS_SALIT, "harena_salit", 0.35f, { 0.0f,
        0.004f, 0.04f, 0.0f, 0.10f, 240.0f, 5.0f, -8.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.35f, 0.4f, 2200.0f, 0.0f, 0.0f, 0.0f,
        0.28f, 0.0f } },
    { PUGNA_EVENTUS_DESCENDIT, "harena_descendit", 0.3f, { 3.0f,
        0.001f, 0.02f, 0.3f, 0.08f, 130.0f, -5.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.5f, 0.0f, 500.0f, 0.0f, 0.0f, 0.0f,
        0.50f, 0.0f } },
    { PUGNA_EVENTUS_FUGIT, "harena_fugit", 0.4f, { 4.0f,
        0.02f, 0.06f, 0.0f, 0.16f, 1500.0f, 4.0f, -20.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.5f, 0.0f, 3200.0f, 300.0f, 0.0f, 0.0f,
        0.50f, 0.05f } },
    { PUGNA_EVENTUS_PENDET, "harena_pendet", 0.35f, { 2.0f,
        0.02f, 0.08f, 0.0f, 0.06f, 420.0f, 4.0f, 0.0f, 0.0f, 0.0f,
        1.0f, 0.0f, 0.5f, 0.0f, 2600.0f, 0.0f, 0.0f, 0.0f, 0.40f,
        0.0f } },
    { PUGNA_EVENTUS_IMPRIMIT, "harena_imprimit", 0.9f, { 4.0f,
        0.001f, 0.06f, 0.8f, 0.30f, 260.0f, -4.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.5f, 0.0f, 900.0f, 0.0f, 0.0f, 0.0f,
        0.80f, 0.0f } },
    { PUGNA_EVENTUS_LIMAX_SALIT, "harena_limax", 0.16f, { 3.0f,
        0.005f, 0.03f, 0.0f, 0.09f, 200.0f, 7.0f, -20.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.5f, 0.0f, 1500.0f, 0.0f, 0.0f, 0.0f,
        0.45f, 0.15f } },
    { PUGNA_EVENTUS_ADMONET, "harena_admonet", 0.5f, { 0.0f,
        0.004f, 0.06f, 0.2f, 0.12f, 620.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 1.26f, 0.06f, 0.5f, 0.0f, 2800.0f, 0.0f, 0.0f, 0.0f,
        0.22f, 0.0f } },
    { PUGNA_EVENTUS_IRRUIT, "harena_irruit", 0.4f, { 4.0f,
        0.01f, 0.05f, 0.0f, 0.14f, 1100.0f, -5.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.5f, 0.0f, 2000.0f, 200.0f, 0.0f, 0.0f,
        0.50f, 0.1f } },
    { PUGNA_EVENTUS_LAEDITUR, "harena_laeditur", 0.7f, { 0.0f,
        0.002f, 0.08f, 0.4f, 0.22f, 300.0f, -4.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.5f, -0.5f, 1900.0f, 0.0f, 0.0f, 0.0f,
        0.40f, 0.0f } },
    { PUGNA_EVENTUS_CECIDIT, "harena_cecidit", 0.7f, { 2.0f,
        0.005f, 0.20f, 0.0f, 0.70f, 330.0f, -1.6f, 0.0f, 0.4f,
        6.0f, 1.0f, 0.0f, 0.5f, 0.0f, 1800.0f, 0.0f, 0.0f, 0.0f,
        0.50f, 0.0f } },
    { PUGNA_EVENTUS_UNDA, "harena_unda", 0.45f, { 3.0f,
        0.005f, 0.14f, 0.0f, 0.35f, 294.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 1.5f, 0.12f, 0.5f, 0.0f, 4000.0f, 0.0f, 0.0f, 0.0f,
        0.45f, 0.0f } },
    { PUGNA_EVENTUS_VICTORIA, "harena_victoria", 0.6f, { 0.0f,
        0.005f, 0.55f, 0.0f, 0.60f, 523.0f, 0.0f, 0.0f, 0.25f,
        6.0f, 1.5f, 0.18f, 0.5f, 0.0f, 5000.0f, 0.0f, 0.0f, 0.0f,
        0.30f, 0.0f } },
    { PUGNA_EVENTUS_DONUM, "harena_donum", 0.35f, { 3.0f,
        0.004f, 0.05f, 0.0f, 0.25f, 660.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 1.5f, 0.07f, 0.5f, 0.0f, 5000.0f, 0.0f, 0.0f, 0.0f,
        0.40f, 0.0f } },
    { PUGNA_EVENTUS_SANAT, "harena_sanat", 0.5f, { 3.0f,
        0.004f, 0.10f, 0.0f, 0.35f, 523.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 1.5f, 0.09f, 0.5f, 0.0f, 5000.0f, 0.0f, 0.0f, 0.0f,
        0.45f, 0.0f } },
    { PUGNA_EVENTUS_MUTATUR, "harena_mutatur", 0.6f, { 1.0f,
        0.05f, 0.40f, 0.0f, 0.45f, 70.0f, 0.0f, 90.0f, 0.0f,
        9.0f, 1.0f, 0.0f, 0.5f, 0.0f, 1200.0f, 0.0f, 0.0f, 0.0f,
        0.40f, 0.2f } },
    { PUGNA_EVENTUS_REVERTITUR, "harena_revertitur", 0.4f, { 3.0f,
        0.01f, 0.20f, 0.0f, 0.35f, 520.0f, 0.0f, -300.0f, 0.0f,
        12.0f, 1.0f, 0.0f, 0.5f, 0.0f, 4000.0f, 0.0f, 0.0f, 0.0f,
        0.40f, 0.0f } },
    { PUGNA_EVENTUS_EXPLODIT, "harena_explodit", 1.0f, { 4.0f,
        0.001f, 0.14f, 0.9f, 0.75f, 150.0f, -2.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.5f, 0.0f, 620.0f, 0.0f, 0.0f, 0.0f,
        0.95f, 0.05f } }
};

/* catena finita: gravior */
hic_manens constans SonitusParametra MAGNUS = { 4.0f,
        0.001f, 0.05f, 0.9f, 0.24f, 520.0f, -9.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.5f, 0.0f, 1500.0f, 0.0f, 0.0f, 0.0f,
        0.80f, 0.05f };

#define SEMPER  { 0.0f, 0.0f }

/* fundus: aer conclavis */
hic_manens constans SonusLociStratum STRATA[] = {
    { "ventus", "ventus", SONUS_LOCI_CONTINUUM, 0.07f,
        { 1.0f, 1.0f, 1.0f, 1.0f }, 0.0f, 0.0f, 0.0f,
        { SEMPER, SEMPER, SEMPER, SEMPER, SEMPER, SEMPER }, 0.0f,
        0.0f },
    { "rivus", "rivus", SONUS_LOCI_CONTINUUM, 0.13f,
        { 1.0f, 1.0f, 1.0f, 1.0f }, 0.0f, 0.0f, 0.0f,
        { SEMPER, SEMPER, SEMPER, { 0.0f, 1.0f }, SEMPER, SEMPER },
        0.0f, 0.0f }
};

/* contextus hic: BibliothecaRerum; in _locum_legere: HarenaSonus */
interior b32
_viam_soni (
              vacuum* contextus,
  constans character* fons,
           character* via,
                 i32  mensura)
{
    character plagula[CXXVIII];

    via[ZEPHYRUM] = '\0';
    si (!contextus || strlen(fons) > C)
    {
        redde FALSUM;
    }
    sprintf(plagula, "soni/%s.wav", fons);
    redde bibliotheca_rerum_invenire(
        (constans BibliothecaRerum*)contextus,
        BIBLIOTHECA_RERUM_COMMUNIA, plagula, NIHIL, via, mensura);
}

interior vacuum
_locum_legere (
           vacuum* contextus,
   SonusLociLocus* locus)
{
    memset(locus->factores, ZEPHYRUM, magnitudo(locus->factores));
    locus->factores[SONUS_LOCI_AQUA]
        = ((constans HarenaSonus*)contextus)->aqua;
}

hic_manens constans structura {
    constans character* titulus;
                   f32  lucrum;
      SonitusParametra  p;
} RERUM[HARENA_SONI_RERUM] = {
    { "harena_nummus", 0.45f, { 1.0f,
        0.001f, 0.03f, 0.3f, 0.12f, 1320.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 1.5f, 0.04f, 0.5f, 0.0f, 6000.0f, 200.0f, 0.0f, 0.0f,
        0.40f, 0.08f } },
    { "harena_emptio", 0.6f, { 1.0f,
        0.002f, 0.12f, 0.3f, 0.35f, 660.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 1.5f, 0.09f, 0.5f, 0.0f, 5000.0f, 120.0f, 0.0f, 0.0f,
        0.45f, 0.02f } },
    { "harena_negat", 0.5f, { 1.0f,
        0.002f, 0.08f, 0.1f, 0.12f, 220.0f, -4.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.5f, 0.0f, 1800.0f, 80.0f, 0.0f, 0.0f,
        0.45f, 0.02f } },
    { "harena_sanat", 0.5f, { 1.0f,
        0.02f, 0.15f, 0.1f, 0.4f, 520.0f, 1.5f, 0.0f, 0.0f,
        0.0f, 1.25f, 0.12f, 0.5f, 0.0f, 4000.0f, 100.0f, 0.0f, 0.0f,
        0.42f, 0.02f } },
    { "harena_vorat", 0.45f, { 1.0f,
        0.002f, 0.03f, 0.2f, 0.12f, 420.0f, -14.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.5f, 0.0f, 2200.0f, 80.0f, 0.0f, 0.0f,
        0.45f, 0.10f } },
    { "harena_vorat_magnum", 0.6f, { 1.0f,
        0.004f, 0.08f, 0.2f, 0.3f, 190.0f, -9.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.5f, 0.0f, 1200.0f, 40.0f, 0.0f, 0.0f,
        0.5f, 0.08f } },
    { "harena_aspergo", 0.75f, { 4.0f,
        0.004f, 0.07f, 0.6f, 0.45f, 1400.0f, -3.5f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.5f, 0.0f, 1900.0f, 160.0f, 0.0f, 0.0f,
        0.70f, 0.1f } },
    { "harena_iactus", 0.4f, { 1.0f,
        0.002f, 0.03f, 0.1f, 0.1f, 380.0f, 6.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.5f, 0.0f, 3000.0f, 120.0f, 0.0f, 0.0f,
        0.42f, 0.06f } },
    { "harena_rumpitur", 0.5f, { 1.0f,
        0.001f, 0.03f, 0.3f, 0.12f, 240.0f, -8.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.5f, 0.0f, 3200.0f, 70.0f, 0.0f, 0.0f,
        0.45f, 0.08f } },
    { "harena_resilit", 0.4f, { 1.0f,
        0.001f, 0.02f, 0.2f, 0.09f, 620.0f, 5.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.5f, 0.0f, 4000.0f, 150.0f, 0.0f, 0.0f,
        0.42f, 0.08f } },
    { "harena_germinat", 0.5f, { 1.0f,
        0.01f, 0.12f, 0.2f, 0.3f, 300.0f, 4.0f, 0.0f, 0.0f,
        0.0f, 1.5f, 0.08f, 0.5f, 0.0f, 3600.0f, 90.0f, 0.0f, 0.0f,
        0.42f, 0.03f } },
    /* ELEMENTA: mollia de industria (acuta infra 3.2 kHz, impetus
     * lenis), quia multa simul sonant: harena_sonus.worklog.md */
    /* tinnitus vitreus ascendens */
    { "harena_riget", 0.42f, { 3.0f,
        0.008f, 0.05f, 0.1f, 0.34f, 880.0f, 0.8f, 0.0f, 0.12f,
        11.0f, 1.5f, 0.06f, 0.5f, 0.0f, 3200.0f, 260.0f, 0.0f, 0.0f,
        0.42f, 0.08f } },
    /* vitrum frangitur */
    { "harena_frangitur", 0.62f, { 4.0f,
        0.003f, 0.05f, 0.4f, 0.30f, 1300.0f, -3.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.5f, 0.0f, 2800.0f, 420.0f, 0.0f, 0.0f,
        0.62f, 0.08f } },
    { "harena_solvitur", 0.28f, { 3.0f,
        0.006f, 0.04f, 0.0f, 0.18f, 700.0f, -3.0f, 0.0f, 0.0f,
        0.0f, 0.75f, 0.06f, 0.5f, 0.0f, 2600.0f, 200.0f, 0.0f, 0.0f,
        0.36f, 0.08f } },
    /* aura gelida per solum currit */
    { "harena_glacies", 0.5f, { 4.0f,
        0.05f, 0.12f, 0.0f, 0.5f, 900.0f, 0.8f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.5f, 0.0f, 2000.0f, 420.0f, 0.0f, 0.0f,
        0.55f, 0.06f } },
    /* flamma subito capit */
    { "harena_accenditur", 0.5f, { 4.0f,
        0.04f, 0.07f, 0.1f, 0.34f, 340.0f, 2.2f, -6.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.5f, 0.0f, 1200.0f, 90.0f, 0.0f, 0.0f,
        0.60f, 0.08f } },
    /* sibilus brevis */
    { "harena_exstinguitur", 0.26f, { 4.0f,
        0.03f, 0.05f, 0.0f, 0.30f, 1700.0f, -1.2f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.5f, 0.0f, 2600.0f, 700.0f, 0.0f, 0.0f,
        0.50f, 0.06f } },
    { "harena_vapor", 0.6f, { 4.0f,
        0.015f, 0.14f, 0.2f, 0.55f, 1300.0f, -1.5f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.5f, 0.0f, 2200.0f, 220.0f, 0.0f, 0.0f,
        0.60f, 0.06f } },
    { "harena_flagrat", 0.75f, { 4.0f,
        0.004f, 0.09f, 0.5f, 0.5f, 420.0f, -2.5f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.5f, 0.0f, 1400.0f, 40.0f, 0.0f, 0.0f,
        0.70f, 0.06f } },
    /* crepitus electricus */
    { "harena_fulmen", 0.45f, { 1.0f,
        0.004f, 0.04f, 0.2f, 0.16f, 620.0f, -6.0f, 0.0f, 4.0f,
        34.0f, 0.6f, 0.03f, 0.2f, 0.0f, 2200.0f, 160.0f, 0.0f, 0.0f,
        0.46f, 0.10f } },
    /* cardo stridet */
    { "harena_stridor", 0.22f, { 2.0f,
        0.04f, 0.16f, 0.0f, 0.18f, 210.0f, 1.8f, 0.0f, 0.8f,
        23.0f, 1.0f, 0.0f, 0.3f, 0.0f, 1900.0f, 260.0f, 0.0f, 0.0f,
        0.34f, 0.12f } },
    /* lignum percussum */
    { "harena_valva", 0.6f, { 4.0f,
        0.001f, 0.03f, 0.7f, 0.16f, 210.0f, -5.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.5f, 0.0f, 900.0f, 60.0f, 0.0f, 0.0f,
        0.60f, 0.10f } },
    /* rota iuncturam transit: ictus ferri brevis et obscurus */
    { "harena_iunctura", 0.32f, { 4.0f,
        0.001f, 0.012f, 0.5f, 0.055f, 1500.0f, -6.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.5f, 0.0f, 1900.0f, 160.0f, 0.0f, 0.0f,
        0.70f, 0.12f } },
    /* nervus sonat */
    { "harena_arcus", 0.55f, { 1.0f,
        0.001f, 0.02f, 0.6f, 0.16f, 300.0f, -5.0f, 0.0f, 0.6f,
        34.0f, 1.0f, 0.0f, 0.5f, 0.0f, 4200.0f, 140.0f, 0.0f, 0.0f,
        0.45f, 0.06f } },
    /* clavus in lignum */
    { "harena_figitur", 0.8f, { 4.0f,
        0.001f, 0.04f, 0.9f, 0.16f, 260.0f, -9.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.5f, 0.0f, 1500.0f, 60.0f, 0.0f, 0.0f,
        0.60f, 0.06f } }
};

/* exitus nondum apertus: proprius nullatus, qui tacet */
interior SonusAmbiens*
_exitus (
    HarenaSonus* s)
{
    redde s->ambiens ? s->ambiens : &s->proprius;
}

/* soni telorum in turba cumulantur; ceteri semper plene sonant */
#define CUMULATUR(res) ((res) == HARENA_SONUS_RUMPITUR \
    || (res) == HARENA_SONUS_RESILIT \
    || ((res) >= HARENA_SONUS_RIGET && (res) <= HARENA_SONUS_FULMEN))

vacuum
harena_sonum_rei (
       HarenaSonus* s,
    HarenaSonusRei  res)
{
    constans SonusBrevis* sonus   = &s->rerum[res];
                     f32  lucrum  = RERUM[res].lucrum;

    si (CUMULATUR(res) && _exitus(s)->apertus)
    {
        i32 forma;

        lucrum *= sonus_concursus_lucrum(&s->telorum,
            &s->licet[res], auditus_momentum(), 1.0f);
        si (!(lucrum > 0.0f))
        {
            redde;
        }
        forma          = s->vicis[res];
        s->vicis[res]  = (forma + I) % (HARENA_SONUS_ALIAE + I);
        si (   forma > ZEPHYRUM
            && s->formae[res][forma - I].exempla)
        {
            sonus = &s->formae[res][forma - I];
        }
    }
    (vacuum)sonus_brevis_sonare(_exitus(s), sonus, lucrum, 0.0f);
}

vacuum
harena_sonum_scalae (
    HarenaSonus* s,
            i32  gradus)
{
    dum (gradus >= HARENA_SONUS_SCALAE)
    {
        gradus -= V;
    }
    (vacuum)sonus_brevis_sonare(_exitus(s), &s->scala[gradus], 0.55f,
        0.0f);
}

/* ILLISUS: strata ad moras suas mixta. I ligneus et mollis; II
 * ligneus, rotae duae deinceps crepitant; III idem cum ferro
 * tinniente (partiales inharmonicae) */
#define ILLISUS_LUCRUM   0.62f
#define ILLISUS_APEX     0.9f
#define VOLATUS_PLENUS   XLV      /* gradus: altius non fortius */

#define FUNDUS_ILLISUS { 3.0f, \
    0.002f, 0.03f, 0.4f, 0.17f, 104.0f, -2.6f, 0.0f, 0.0f, \
    0.0f, 1.0f, 0.0f, 0.5f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f }
#define TABULATUM { 4.0f, \
    0.001f, 0.02f, 0.5f, 0.10f, 900.0f, -4.0f, 0.0f, 0.0f, \
    0.0f, 1.0f, 0.0f, 0.5f, 0.0f, 620.0f, 60.0f, 0.0f, 0.0f, 1.0f, \
    0.0f }
#define ROTA_CREPITANS { 4.0f, \
    0.001f, 0.008f, 0.6f, 0.05f, 2200.0f, -6.0f, 0.0f, 0.0f, \
    0.0f, 1.0f, 0.0f, 0.5f, 0.0f, 2100.0f, 260.0f, 0.0f, 0.0f, 1.0f, \
    0.0f }
#define PARTIALIS(cycli, cauda) { 3.0f, \
    0.001f, 0.0f, 0.0f, cauda, cycli, 0.0f, 0.0f, 0.0f, \
    0.0f, 1.0f, 0.0f, 0.5f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f }

hic_manens constans structura {
                 i32 forma;
                 f32 mora;      /* s ante initium */
                 f32 pondus;
    SonitusParametra p;
} ILLISUS[] = {
    { ZEPHYRUM, 0.0f,   0.80f, FUNDUS_ILLISUS },
    { ZEPHYRUM, 0.0f,   0.70f, TABULATUM },
    { I,        0.0f,   0.75f, FUNDUS_ILLISUS },
    { I,        0.0f,   0.55f, TABULATUM },
    { I,        0.004f, 0.40f, ROTA_CREPITANS },
    { I,        0.075f, 0.32f, ROTA_CREPITANS },
    { I,        0.075f, 0.30f, TABULATUM },
    { II,       0.0f,   0.70f, FUNDUS_ILLISUS },
    { II,       0.0f,   0.45f, TABULATUM },
    { II,       0.002f, 0.40f, ROTA_CREPITANS },
    { II,       0.070f, 0.26f, ROTA_CREPITANS },
    { II,       0.002f, 0.16f, PARTIALIS(587.0f, 0.34f) },
    { II,       0.002f, 0.11f, PARTIALIS(1423.0f, 0.24f) },
    { II,       0.002f, 0.07f, PARTIALIS(2310.0f, 0.15f) }
};

#define ILLISUS_TITULUS  "harena_illisus_"

/* plagula tituli eius si adest, aliter strata */
interior vacuum
_illisum_parare (
    HarenaSonus* s,
            i32  forma)
{
    character  titulus[XXXII];
          f32* summa;
          f32* unum;
          f32  apex       = 0.0f;
          i32  longitudo  = SONUS_FREQUENTIA / II;
          i32  j;
          i32  k;

    sprintf(titulus, "%s%d", ILLISUS_TITULUS, (integer)forma + I);
    si (sonus_brevis_parare(s->ambiens, titulus, NIHIL, ZEPHYRUM,
        &s->illisus[forma]))
    {
        redde;
    }
    summa = (f32*)piscina_allocare(s->ambiens->piscina,
        (memoriae_index)longitudo * magnitudo(f32));
    unum = (f32*)piscina_allocare(s->ambiens->piscina,
        (memoriae_index)longitudo * magnitudo(f32));
    si (!summa || !unum)
    {
        redde;
    }
    memset(summa, ZEPHYRUM, (memoriae_index)longitudo * magnitudo(f32));
    per (k = ZEPHYRUM; k < (i32)(magnitudo(ILLISUS)
        / magnitudo(ILLISUS[ZEPHYRUM])); k++)
    {
        i32 mora = (i32)(ILLISUS[k].mora * (f32)SONUS_FREQUENTIA);
        i32 n;

        si (ILLISUS[k].forma != forma)
        {
            perge;
        }
        n = sonitus_reddere(&ILLISUS[k].p, (i64)(k + CC), unum,
            longitudo - mora);
        per (j = ZEPHYRUM; j < n; j++)
        {
            summa[mora + j] += ILLISUS[k].pondus * unum[j];
        }
    }
    per (j = ZEPHYRUM; j < longitudo; j++)
    {
        f32 a = (f32)fabs((f64)summa[j]);

        apex = a > apex ? a : apex;
    }
    per (j = ZEPHYRUM; j < longitudo && apex > 0.0f; j++)
    {
        summa[j] *= ILLISUS_APEX / apex;
    }
    s->illisus[forma].exempla    = summa;
    s->illisus[forma].longitudo  = longitudo;
}

/* lignum tinnulum, breve */
#define SCALAE_INFIMA  261.6f
hic_manens constans SonitusParametra SCALA = { 3.0f,
    0.001f, 0.03f, 0.35f, 0.24f, 261.6f, 0.0f, 0.0f, 0.0f,
    0.0f, 1.0f, 0.0f, 0.5f, 0.0f, 7000.0f, 60.0f, 0.0f, 0.0f, 0.5f,
    0.0f };

/* effectus omnes in s->ambiens; exitus apertus sit aut mox fiat */
interior vacuum
_effectus_parare (
    HarenaSonus* s)
{
    i32 k;
    i32 j;

    per (k = ZEPHYRUM; k < (i32)(magnitudo(EFFECTUS)
        / magnitudo(EFFECTUS[ZEPHYRUM])); k++)
    {
        (vacuum)sonus_brevis_parare(s->ambiens, EFFECTUS[k].titulus,
            &EFFECTUS[k].p, (i64)(k + I),
            &s->breves[EFFECTUS[k].eventus]);
    }
    per (k = ZEPHYRUM; k < HARENA_SONI_RERUM; k++)
    {
        (vacuum)sonus_brevis_parare(s->ambiens, RERUM[k].titulus,
            &RERUM[k].p, (i64)(k + L), &s->rerum[k]);
        per (j = ZEPHYRUM; CUMULATUR(k)
            && j < HARENA_SONUS_ALIAE; j++)
        {
            (vacuum)sonus_brevis_parare(s->ambiens, RERUM[k].titulus,
                &RERUM[k].p, (i64)(k + CD + j * C), &s->formae[k][j]);
        }
    }
    gigas_sonum_parare(&s->gigantis, s->ambiens);
    (vacuum)sonus_brevis_parare(s->ambiens, "harena_magnus", &MAGNUS,
        XCIX, &s->breves[SONUS_MAGNUS]);
    per (k = ZEPHYRUM; k < HARENA_SONUS_ILLISUS_VARIAE; k++)
    {
        _illisum_parare(s, k);
    }
    s->illisus_electus = ZEPHYRUM;
    per (k = ZEPHYRUM; k < HARENA_SONUS_SCALAE; k++)
    {
        /* pentatonica: nullae duae inter se discordant */
        hic_manens constans f32 INTERVALLA[V] = {
            1.0f, 1.125f, 1.25f, 1.5f, 1.6667f
        };
        SonitusParametra p = SCALA;
               character titulus[XXXII];

        p.frequentia = SCALAE_INFIMA * INTERVALLA[k % V]
            * (f32)((i32)I << (k / V));
        sprintf(titulus, "harena_scala_%u", k + I);
        (vacuum)sonus_brevis_parare(s->ambiens, titulus, &p, (i64)(k
            + CCC), &s->scala[k]);
    }
    (vacuum)sonus_perpetuus_parare(&s->rotae, s->ambiens,
        "harena_rotae", ROTAE, II, CI);
    cantus_virgae_parare(&s->cantus, s->ambiens);
    (vacuum)sonus_musicus_parare(&s->musica, s->ambiens,
        s->ambiens->piscina, NIHIL);
}

b32
harena_sonum_in_alieno (
     HarenaSonus* s,
    SonusAmbiens* alienus)
{
    memset(s, ZEPHYRUM, magnitudo(*s));
    s->ambiens = alienus;
    si (!alienus || !alienus->apertus)
    {
        redde FALSUM;
    }
    _effectus_parare(s);
    redde VERUM;
}

b32
harena_sonum_aperire (
            HarenaSonus* s,
                Piscina* piscina,
     constans character* res,
                    f32  volumen)
{
    SonusAmbiensForma forma;

    memset(s, ZEPHYRUM, magnitudo(*s));
    s->ambiens = &s->proprius;
    si (!(volumen > 0.0f))
    {
        redde FALSUM;
    }
    memset(&forma, ZEPHYRUM, magnitudo(forma));
    (vacuum)bibliotheca_rerum_aperire(&s->bibliotheca, res,
        lectiones_ambitus(BIBLIOTHECA_RERUM_AMBITUS), NIHIL);
    forma.contextus  = &s->bibliotheca;
    forma.titulus    = "harena";
    forma.strata     = STRATA;
    forma.numerus      = (i32)(magnitudo(STRATA)
        / magnitudo(STRATA[ZEPHYRUM]));
    forma.semen        = I;
    forma.volumen      = volumen;
    forma.tempus_anni  = TEMPUS_ANNI;
    forma.via          = _viam_soni;
    si (!sonus_ambiens_initiare(s->ambiens, &forma, piscina))
    {
        redde FALSUM;
    }
    _effectus_parare(s);
    redde sonus_ambiens_aperire(s->ambiens);
}

vacuum
harena_sonum_gradui (
       HarenaSonus* s,
    constans Pugna* pugna)
{
    i32 sonuerunt = ZEPHYRUM;          /* genus semel per gradum */
    i32 k;
    i32 j;

    per (k = ZEPHYRUM; k < pugna->eventuum; k++)
    {
        constans PugnaEventus* e      = &pugna->eventus[k];
                          i32  sonus  = (i32)e->genus;

        si (e->genus == PUGNA_EVENTUS_PERCUTIT && e->vis > 1.5f)
        {
            sonus = SONUS_MAGNUS;
        }
        si (sonuerunt & ((i32)I << sonus))
        {
            perge;
        }
        sonuerunt |= (i32)I << sonus;
        per (j = ZEPHYRUM; j < (i32)(magnitudo(EFFECTUS)
            / magnitudo(EFFECTUS[ZEPHYRUM])); j++)
        {
            si (EFFECTUS[j].eventus == e->genus)
            {
                f32 lucrum = EFFECTUS[j].lucrum;

                /* descensus levis vix sonat, gravis clare */
                si (   e->genus == PUGNA_EVENTUS_DESCENDIT
                    && e->vis > 0.0f)
                {
                    lucrum *= e->vis < 3.0f ? 0.0f : e->vis < 20.0f
                        ? 0.4f + e->vis * 0.08f : 2.0f;
                }
                (vacuum)sonus_brevis_sonare(_exitus(s),
                    &s->breves[sonus], lucrum, 0.0f);
            }
        }
    }
}

vacuum
harena_sonum_gigantis (
       HarenaSonus* s,
    constans Gigas* gigas)
{
    gigas_sonum_gradui(&s->gigantis, _exitus(s), gigas, 0.0f, 0.0f,
        0.0f);
}

vacuum
harena_sonum_aquae (
    HarenaSonus* s,
            f32  pars)
{
    s->aqua = pars;
}

vacuum
harena_sonum_illisus_eligere (
    HarenaSonus* s,
            s32  forma)
{
    s->illisus_electus = forma < I ? ZEPHYRUM
        : forma > (s32)HARENA_SONUS_ILLISUS_VARIAE
            ? HARENA_SONUS_ILLISUS_VARIAE - I : (i32)(forma - I);
}

/* quot iuncturae inter loca duo unius axis */
interior s32
_iuncturae (
    f32 ab,
    f32 ad)
{
    redde (s32)floor((f64)(ad / FERRI_LONGITUDO))
        - (s32)floor((f64)(ab / FERRI_LONGITUDO));
}

vacuum
harena_sonum_rotarum (
    HarenaSonus* s,
            i32  lusor,
            f32  x,
            f32  vis)
{
    f32 prior    = s->rotarum_x[lusor];
    f32 maxima;

    si (vis > 0.0f && !(s->rotarum_vis[lusor] > 0.0f))
    {
        /* solum post volatum: qui stetit x eundem habet */
        si (x - prior > 0.5f)
        {
            f32 altitudo = (f32)s->volatus[lusor]
                / (f32)VOLATUS_PLENUS;

            altitudo = altitudo > 1.0f ? 1.0f : altitudo;
            (vacuum)sonus_brevis_sonare(_exitus(s),
                &s->illisus[s->illisus_electus],
                ILLISUS_LUCRUM * (0.45f + 0.55f * altitudo), 0.0f);
        }
    }
    alioquin si (vis > 0.0f && x > prior && x - prior < 1.0f)
    {
        si (   _iuncturae(prior + AXIS_X, x + AXIS_X) > ZEPHYRUM
            || _iuncturae(prior - AXIS_X, x - AXIS_X) > ZEPHYRUM)
        {
            harena_sonum_rei(s, HARENA_SONUS_IUNCTURA);
        }
    }
    si (vis > 0.0f || x < prior)
    {
        s->rotarum_x[lusor] = x;       /* in aere: ubi ferrum reliquit */
    }
    s->volatus[lusor]      = vis > 0.0f ? ZEPHYRUM
        : s->volatus[lusor] + I;
    s->rotarum_vis[lusor]  = vis;
    maxima                 = s->rotarum_vis[ZEPHYRUM]
        > s->rotarum_vis[I]
        ? s->rotarum_vis[ZEPHYRUM] : s->rotarum_vis[I];
    sonus_perpetuus_ponere(&s->rotae, maxima * ROTARUM_LUCRUM, 0.0f);
}

vacuum
harena_sonum_cantus (
    HarenaSonus* s,
            b32  sonat,
            f32  dextrorsum,
            f32  sursum)
{
    cantus_virgae_moderari(&s->cantus, sonat, dextrorsum, sursum);
}

vacuum
harena_sonum_musicae (
           HarenaSonus* s,
    constans character* titulus,
                   s64  transitus)
{
    sonus_musicus_transitum_ponere(&s->musica, transitus);
    sonus_musicus_petere(&s->musica, titulus);
}

vacuum
harena_sonum_musicae_lucrum (
    HarenaSonus* s,
            f32  lucrum)
{
    sonus_musicus_lucrum_ponere(&s->musica, lucrum);
}

vacuum
harena_sonum_fovere (
    HarenaSonus* s,
            s64  ms)
{
    si (!_exitus(s)->apertus)
    {
        redde;
    }
    sonus_perpetuus_curare(&s->rotae, ms);
    cantus_virgae_curare(&s->cantus, ms);
    sonus_musicus_curare(&s->musica, ms);
}

vacuum
harena_sonum_sistere (
    HarenaSonus* s)
{
    sonus_musicus_sistere(&s->musica);
}

vacuum
harena_sonum_curare (
    HarenaSonus* s,
            s64  ms)
{
    (vacuum)sonus_ambiens_curare(_exitus(s), TEMPUS_ANNI, (f32)HORA,
        ms, _locum_legere, s);
    harena_sonum_fovere(s, ms);
}

vacuum
harena_sonum_claudere (
    HarenaSonus* s)
{
    sonus_ambiens_claudere(_exitus(s));
}
