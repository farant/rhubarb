/* ambulator_pugna_sonus.c - vide ambulator_pugna_sonus.h */

#include "ambulator_pugna_sonus.h"
#include <math.h>
#include <string.h>

#define SONUS_MAGNUS  (AMBULATOR_PUGNAE_SONI - I)
#define AUDITUS       18.0f     /* ultra hanc nihil auditur */

hic_manens constans structura {
    PugnaEventusGenus  eventus;
   constans character* titulus;
                  f32  lucrum;
     SonitusParametra  p;
} EFFECTUS[] = {
    /*   forma impet mora ictus remis freq cliv accel vib vibc saltus
     *   salt_t offic offcl grav acuta grad ret ampl varietas */
    { PUGNA_EVENTUS_VIBRAT, "pugna_vibrat", 0.35f, { 4.0f,
        0.03f, 0.03f, 0.0f, 0.09f, 2600.0f, -6.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.5f, 0.0f, 5200.0f, 500.0f, 0.0f, 0.0f,
        0.45f, 0.1f } },
    { PUGNA_EVENTUS_PERCUTIT, "pugna_percutit", 0.7f, { 4.0f,
        0.001f, 0.03f, 0.7f, 0.10f, 900.0f, -14.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.5f, 0.0f, 2600.0f, 0.0f, 0.0f, 0.0f,
        0.60f, 0.1f } },
    { PUGNA_EVENTUS_PARTITUR, "pugna_partitur", 0.7f, { 3.0f,
        0.002f, 0.06f, 0.3f, 0.20f, 190.0f, 6.0f, 0.0f, 3.0f,
        18.0f, 1.5f, 0.07f, 0.5f, 0.0f, 2400.0f, 0.0f, 0.0f, 0.0f,
        0.55f, 0.05f } },
    { PUGNA_EVENTUS_MORITUR, "pugna_moritur", 0.65f, { 3.0f,
        0.002f, 0.05f, 0.4f, 0.22f, 330.0f, -7.0f, 0.0f, 2.0f,
        22.0f, 1.0f, 0.0f, 0.5f, 0.0f, 2200.0f, 0.0f, 0.0f, 0.0f,
        0.55f, 0.08f } },
    { PUGNA_EVENTUS_SALIT, "pugna_salit", 0.35f, { 0.0f,
        0.004f, 0.04f, 0.0f, 0.10f, 240.0f, 5.0f, -8.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.35f, 0.4f, 2200.0f, 0.0f, 0.0f, 0.0f,
        0.28f, 0.0f } },
    { PUGNA_EVENTUS_FUGIT, "pugna_fugit", 0.4f, { 4.0f,
        0.02f, 0.06f, 0.0f, 0.16f, 1500.0f, 4.0f, -20.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.5f, 0.0f, 3200.0f, 300.0f, 0.0f, 0.0f,
        0.50f, 0.05f } },
    { PUGNA_EVENTUS_PENDET, "pugna_pendet", 0.35f, { 2.0f,
        0.02f, 0.08f, 0.0f, 0.06f, 420.0f, 4.0f, 0.0f, 0.0f, 0.0f,
        1.0f, 0.0f, 0.5f, 0.0f, 2600.0f, 0.0f, 0.0f, 0.0f, 0.40f,
        0.0f } },
    { PUGNA_EVENTUS_IMPRIMIT, "pugna_imprimit", 0.9f, { 4.0f,
        0.001f, 0.06f, 0.8f, 0.30f, 260.0f, -4.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.5f, 0.0f, 900.0f, 0.0f, 0.0f, 0.0f,
        0.80f, 0.0f } },
    { PUGNA_EVENTUS_LIMAX_SALIT, "pugna_limax", 0.16f, { 3.0f,
        0.005f, 0.03f, 0.0f, 0.09f, 200.0f, 7.0f, -20.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.5f, 0.0f, 1500.0f, 0.0f, 0.0f, 0.0f,
        0.45f, 0.15f } },
    { PUGNA_EVENTUS_ADMONET, "pugna_admonet", 0.5f, { 0.0f,
        0.004f, 0.06f, 0.2f, 0.12f, 620.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 1.26f, 0.06f, 0.5f, 0.0f, 2800.0f, 0.0f, 0.0f, 0.0f,
        0.22f, 0.0f } },
    { PUGNA_EVENTUS_IRRUIT, "pugna_irruit", 0.4f, { 4.0f,
        0.01f, 0.05f, 0.0f, 0.14f, 1100.0f, -5.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.5f, 0.0f, 2000.0f, 200.0f, 0.0f, 0.0f,
        0.50f, 0.1f } },
    { PUGNA_EVENTUS_LAEDITUR, "pugna_laeditur", 0.7f, { 0.0f,
        0.002f, 0.08f, 0.4f, 0.22f, 300.0f, -4.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.5f, -0.5f, 1900.0f, 0.0f, 0.0f, 0.0f,
        0.40f, 0.0f } },
    { PUGNA_EVENTUS_CECIDIT, "pugna_cecidit", 0.7f, { 2.0f,
        0.005f, 0.20f, 0.0f, 0.70f, 330.0f, -1.6f, 0.0f, 0.4f,
        6.0f, 1.0f, 0.0f, 0.5f, 0.0f, 1800.0f, 0.0f, 0.0f, 0.0f,
        0.50f, 0.0f } },
    { PUGNA_EVENTUS_DONUM, "pugna_donum", 0.35f, { 3.0f,
        0.004f, 0.05f, 0.0f, 0.25f, 660.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 1.5f, 0.07f, 0.5f, 0.0f, 5000.0f, 0.0f, 0.0f, 0.0f,
        0.40f, 0.0f } },
    { PUGNA_EVENTUS_SANAT, "pugna_sanat", 0.5f, { 3.0f,
        0.004f, 0.10f, 0.0f, 0.35f, 523.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 1.5f, 0.09f, 0.5f, 0.0f, 5000.0f, 0.0f, 0.0f, 0.0f,
        0.45f, 0.0f } }
};

/* catena finita: gravior */
hic_manens constans SonitusParametra MAGNUS = { 4.0f,
        0.001f, 0.05f, 0.9f, 0.24f, 520.0f, -9.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.5f, 0.0f, 1500.0f, 0.0f, 0.0f, 0.0f,
        0.80f, 0.05f };

/* idem ac in hypogeo (harena_sonus.c) */
hic_manens constans SonitusParametra NUMMUS = { 1.0f,
        0.001f, 0.03f, 0.3f, 0.12f, 1320.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 1.5f, 0.04f, 0.5f, 0.0f, 6000.0f, 200.0f, 0.0f, 0.0f,
        0.40f, 0.08f };

#define NUMMI_LUCRUM  0.45f

#define EFFECTUUM  ((i32)(magnitudo(EFFECTUS)                          \
    / magnitudo(EFFECTUS[ZEPHYRUM])))

vacuum
ambulator_pugna_sonum_parare (
    AmbulatorPugnaSonus* s,
           SonusAmbiens* ambiens)
{
    i32 k;

    memset(s, ZEPHYRUM, magnitudo(*s));
    per (k = ZEPHYRUM; k < EFFECTUUM; k++)
    {
        (vacuum)sonus_brevis_parare(ambiens, EFFECTUS[k].titulus,
            &EFFECTUS[k].p, (i64)(k + I),
            &s->breves[EFFECTUS[k].eventus]);
    }
    (vacuum)sonus_brevis_parare(ambiens, "pugna_magnus", &MAGNUS, XCIX,
        &s->breves[SONUS_MAGNUS]);
    (vacuum)sonus_brevis_parare(ambiens, "pugna_nummus", &NUMMUS, XCVIII,
        &s->nummus);
}

vacuum
ambulator_pugna_nummum_sonare (
    constans AmbulatorPugnaSonus* s,
                    SonusAmbiens* ambiens)
{
    (vacuum)sonus_brevis_sonare(ambiens, &s->nummus, NUMMI_LUCRUM,
        0.0f);
}

/* I prope personam, 0 ultra AUDITUM */
interior f32
_propinquitas (
           constans Pugna* pugna,
    constans PugnaEventus* e)
{
    f32 x = e->x - pugna->athletae[ZEPHYRUM].x;
    f32 z = e->z - pugna->athletae[ZEPHYRUM].z;
    f32 d = 1.0f - (f32)sqrt((f64)(x * x + z * z)) / AUDITUS;

    redde d > 0.0f ? d : 0.0f;
}

vacuum
ambulator_pugna_sonum_gradui (
    constans AmbulatorPugnaSonus* s,
                    SonusAmbiens* ambiens,
                  constans Pugna* pugna)
{
    i32 sonuerunt = ZEPHYRUM;          /* genus semel per gradum */
    i32 k;
    i32 j;

    per (k = ZEPHYRUM; k < pugna->eventuum; k++)
    {
        constans PugnaEventus* e      = &pugna->eventus[k];
                          i32  sonus  = (i32)e->genus;
                          f32  prope  = _propinquitas(pugna, e);

        si (e->genus == PUGNA_EVENTUS_PERCUTIT && e->vis > 1.5f)
        {
            sonus = SONUS_MAGNUS;
        }
        si ((sonuerunt & ((i32)I << sonus)) || prope <= 0.0f)
        {
            perge;
        }
        sonuerunt |= (i32)I << sonus;
        per (j = ZEPHYRUM; j < EFFECTUUM; j++)
        {
            si (EFFECTUS[j].eventus == e->genus)
            {
                (vacuum)sonus_brevis_sonare(ambiens, &s->breves[sonus],
                    EFFECTUS[j].lucrum * prope, 0.0f);
            }
        }
    }
}
