/* harena_sonus.c - vide harena_sonus.h */

#include "harena_sonus.h"
#include "lectiones.h"
#include "sonitus.h"
#include <stdio.h>
#include <string.h>

#define HORA         XII
#define TEMPUS_ANNI  I
#define SONUS_MAGNUS (HARENA_SONI - I)   /* ictus tertius percutit */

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

/* gigas: omnia gravia et longa; index: GigasEventusGenus */
hic_manens constans structura {
    GigasEventusGenus  eventus;
   constans character* titulus;
                  f32  lucrum;
     SonitusParametra  p;
} GIGANTIS[] = {
    { GIGAS_EVENTUS_SURGIT, "gigas_surgit", 0.6f, { 4.0f, 0.10f,
        0.60f, 0.0f, 0.80f, 160.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f,
        0.0f, 0.5f, 0.0f, 520.0f, 0.0f, 0.0f, 0.0f, 0.80f, 0.1f } },
    { GIGAS_EVENTUS_RUGIT, "gigas_rugit", 0.9f, { 1.0f, 0.06f, 0.55f,
        0.2f, 0.60f, 62.0f, -0.6f, 0.0f, 1.6f, 17.0f, 1.0f, 0.0f,
        0.5f, 0.0f, 900.0f, 0.0f, 0.0f, 0.0f, 0.70f, 0.1f } },
    { GIGAS_EVENTUS_PASSUS, "gigas_passus", 0.45f, { 4.0f, 0.001f,
        0.05f, 0.7f, 0.22f, 150.0f, -3.0f, 0.0f, 0.0f, 0.0f, 1.0f,
        0.0f, 0.5f, 0.0f, 420.0f, 0.0f, 0.0f, 0.0f, 0.80f, 0.15f } },
    { GIGAS_EVENTUS_ADMONET, "gigas_admonet", 0.6f, { 1.0f, 0.05f,
        0.22f, 0.0f, 0.25f, 88.0f, 3.0f, 0.0f, 0.8f, 13.0f, 1.0f,
        0.0f, 0.5f, 0.0f, 1100.0f, 0.0f, 0.0f, 0.0f, 0.50f, 0.1f } },
    { GIGAS_EVENTUS_IACIT, "gigas_iacit", 0.6f, { 4.0f, 0.03f, 0.10f,
        0.0f, 0.30f, 900.0f, -4.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f,
        0.5f, 0.0f, 1500.0f, 120.0f, 0.0f, 0.0f, 0.60f, 0.1f } },
    { GIGAS_EVENTUS_FRANGITUR, "gigas_frangitur", 0.8f, { 4.0f, 0.001f,
        0.07f, 0.8f, 0.35f, 340.0f, -4.0f, 0.0f, 0.0f, 0.0f, 1.0f,
        0.0f, 0.5f, 0.0f, 1300.0f, 0.0f, 0.0f, 0.0f, 0.80f, 0.15f } },
    { GIGAS_EVENTUS_QUATIT, "gigas_quatit", 1.0f, { 4.0f, 0.001f, 0.14f,
        0.9f, 0.70f, 170.0f, -2.5f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f,
        0.5f, 0.0f, 620.0f, 0.0f, 0.0f, 0.0f, 0.95f, 0.05f } },
    { GIGAS_EVENTUS_UNDA, "gigas_unda", 0.5f, { 4.0f, 0.08f, 0.35f,
        0.0f, 0.60f, 260.0f, 1.5f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.5f,
        0.0f, 800.0f, 0.0f, 0.0f, 0.0f, 0.60f, 0.1f } },
    { GIGAS_EVENTUS_VERRIT, "gigas_verrit", 0.7f, { 4.0f, 0.04f, 0.08f,
        0.0f, 0.28f, 620.0f, -5.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f,
        0.5f, 0.0f, 1200.0f, 80.0f, 0.0f, 0.0f, 0.75f, 0.1f } },
    { GIGAS_EVENTUS_RESISTIT, "gigas_resistit", 0.45f, { 0.0f, 0.001f,
        0.015f, 0.6f, 0.07f, 720.0f, -6.0f, 0.0f, 0.0f, 0.0f, 1.0f,
        0.0f, 0.25f, 0.0f, 2600.0f, 300.0f, 0.0f, 0.0f, 0.35f,
        0.2f } },
    { GIGAS_EVENTUS_DOLET, "gigas_dolet", 0.6f, { 4.0f, 0.001f, 0.05f,
        0.7f, 0.18f, 420.0f, -8.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f,
        0.5f, 0.0f, 1800.0f, 0.0f, 0.0f, 0.0f, 0.70f, 0.15f } },
    { GIGAS_EVENTUS_TITUBAT, "gigas_titubat", 0.8f, { 1.0f, 0.02f,
        0.25f, 0.3f, 0.45f, 105.0f, -2.0f, 0.0f, 1.2f, 11.0f, 1.0f,
        0.0f, 0.5f, 0.0f, 1000.0f, 0.0f, 0.0f, 0.0f, 0.60f, 0.1f } },
    { GIGAS_EVENTUS_GENUA, "gigas_genua", 0.8f, { 4.0f, 0.001f, 0.08f,
        0.8f, 0.40f, 170.0f, -3.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f,
        0.5f, 0.0f, 560.0f, 0.0f, 0.0f, 0.0f, 0.90f, 0.05f } },
    { GIGAS_EVENTUS_CADIT, "gigas_cadit", 1.0f, { 4.0f, 0.001f, 0.25f,
        0.9f, 1.10f, 140.0f, -1.5f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f,
        0.5f, 0.0f, 560.0f, 0.0f, 0.0f, 0.0f, 0.95f, 0.0f } }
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
        0.0f }
};

/* contextus: BibliothecaRerum */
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
    (vacuum)contextus;
    memset(locus->factores, ZEPHYRUM, magnitudo(locus->factores));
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
    /* crepitus vitreus ascendens */
    { "harena_riget", 0.5f, { 3.0f,
        0.002f, 0.05f, 0.4f, 0.32f, 1250.0f, 1.2f, 0.0f, 0.3f,
        38.0f, 1.5f, 0.05f, 0.5f, 0.0f, 9000.0f, 700.0f, 0.0f, 0.0f,
        0.42f, 0.08f } },
    /* vitrum frangitur */
    { "harena_frangitur", 0.75f, { 4.0f,
        0.001f, 0.05f, 0.8f, 0.34f, 3600.0f, -3.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.5f, 0.0f, 9500.0f, 1300.0f, 0.0f, 0.0f,
        0.60f, 0.08f } },
    { "harena_solvitur", 0.3f, { 3.0f,
        0.004f, 0.04f, 0.1f, 0.16f, 900.0f, -3.0f, 0.0f, 0.0f,
        0.0f, 0.75f, 0.06f, 0.5f, 0.0f, 6000.0f, 400.0f, 0.0f, 0.0f,
        0.36f, 0.08f } },
    /* aura gelida per solum currit */
    { "harena_glacies", 0.6f, { 4.0f,
        0.02f, 0.16f, 0.3f, 0.7f, 2400.0f, 0.8f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.5f, 0.0f, 7000.0f, 1100.0f, 0.0f, 0.0f,
        0.50f, 0.05f } },
    /* flamma subito capit */
    { "harena_accenditur", 0.55f, { 4.0f,
        0.03f, 0.08f, 0.3f, 0.38f, 700.0f, 2.5f, -6.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.5f, 0.0f, 2600.0f, 120.0f, 0.0f, 0.0f,
        0.55f, 0.08f } },
    /* sibilus brevis */
    { "harena_exstinguitur", 0.35f, { 4.0f,
        0.005f, 0.06f, 0.1f, 0.4f, 5200.0f, -1.2f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.5f, 0.0f, 9000.0f, 2200.0f, 0.0f, 0.0f,
        0.42f, 0.06f } },
    { "harena_vapor", 0.7f, { 4.0f,
        0.004f, 0.14f, 0.6f, 0.6f, 3400.0f, -1.5f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.5f, 0.0f, 8000.0f, 500.0f, 0.0f, 0.0f,
        0.58f, 0.06f } },
    { "harena_flagrat", 0.8f, { 4.0f,
        0.001f, 0.09f, 0.8f, 0.5f, 620.0f, -2.5f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.5f, 0.0f, 2400.0f, 45.0f, 0.0f, 0.0f,
        0.65f, 0.06f } },
    /* crepitus electricus */
    { "harena_fulmen", 0.5f, { 1.0f,
        0.001f, 0.05f, 0.7f, 0.16f, 1500.0f, -9.0f, 0.0f, 9.0f,
        46.0f, 0.5f, 0.03f, 0.2f, 0.0f, 9000.0f, 400.0f, 0.0f, 0.0f,
        0.46f, 0.08f } }
};

vacuum
harena_sonum_rei (
       HarenaSonus* s,
    HarenaSonusRei  res)
{
    (vacuum)sonus_brevis_sonare(&s->ambiens, &s->rerum[res],
        RERUM[res].lucrum, 0.0f);
}

b32
harena_sonum_aperire (
            HarenaSonus* s,
                Piscina* piscina,
     constans character* res,
                    f32  volumen)
{
    SonusAmbiensForma forma;
                  i32 k;

    memset(s, ZEPHYRUM, magnitudo(*s));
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
    si (!sonus_ambiens_initiare(&s->ambiens, &forma, piscina))
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < (i32)(magnitudo(EFFECTUS)
        / magnitudo(EFFECTUS[ZEPHYRUM])); k++)
    {
        (vacuum)sonus_brevis_parare(&s->ambiens, EFFECTUS[k].titulus,
            &EFFECTUS[k].p, (i64)(k + I),
            &s->breves[EFFECTUS[k].eventus]);
    }
    per (k = ZEPHYRUM; k < HARENA_SONI_RERUM; k++)
    {
        (vacuum)sonus_brevis_parare(&s->ambiens, RERUM[k].titulus,
            &RERUM[k].p, (i64)(k + L), &s->rerum[k]);
    }
    per (k = ZEPHYRUM; k < (i32)(magnitudo(GIGANTIS)
        / magnitudo(GIGANTIS[ZEPHYRUM])); k++)
    {
        (vacuum)sonus_brevis_parare(&s->ambiens, GIGANTIS[k].titulus,
            &GIGANTIS[k].p, (i64)(k + CC),
            &s->gigantis[GIGANTIS[k].eventus]);
    }
    (vacuum)sonus_brevis_parare(&s->ambiens, "harena_magnus", &MAGNUS,
        XCIX, &s->breves[SONUS_MAGNUS]);
    redde sonus_ambiens_aperire(&s->ambiens);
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
                (vacuum)sonus_brevis_sonare(&s->ambiens,
                    &s->breves[sonus], EFFECTUS[j].lucrum, 0.0f);
            }
        }
    }
}

vacuum
harena_sonum_gigantis (
       HarenaSonus* s,
    constans Gigas* gigas)
{
    i32 sonuerunt = ZEPHYRUM;
    i32 k;
    i32 j;

    per (k = ZEPHYRUM; k < gigas->eventuum; k++)
    {
        GigasEventusGenus genus = gigas->eventus[k].genus;

        si (sonuerunt & ((i32)I << (i32)genus))
        {
            perge;
        }
        sonuerunt |= (i32)I << (i32)genus;
        per (j = ZEPHYRUM; j < (i32)(magnitudo(GIGANTIS)
            / magnitudo(GIGANTIS[ZEPHYRUM])); j++)
        {
            si (GIGANTIS[j].eventus == genus)
            {
                (vacuum)sonus_brevis_sonare(&s->ambiens,
                    &s->gigantis[genus], GIGANTIS[j].lucrum, 0.0f);
            }
        }
    }
}

vacuum
harena_sonum_curare (
    HarenaSonus* s,
            s64  ms)
{
    (vacuum)sonus_ambiens_curare(&s->ambiens, TEMPUS_ANNI, (f32)HORA,
        ms, _locum_legere, NIHIL);
}

vacuum
harena_sonum_claudere (
    HarenaSonus* s)
{
    sonus_ambiens_claudere(&s->ambiens);
}
