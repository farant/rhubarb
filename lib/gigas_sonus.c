/* gigas_sonus.c - vide gigas_sonus.h */

#include "gigas_sonus.h"
#include "sonitus.h"
#include <math.h>
#include <string.h>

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

#define GIGANTIS_SONI  ((i32)(magnitudo(GIGANTIS)                      \
    / magnitudo(GIGANTIS[ZEPHYRUM])))

vacuum
gigas_sonum_parare (
      GigasSonus* s,
    SonusAmbiens* ambiens)
{
    i32 k;

    memset(s, ZEPHYRUM, magnitudo(*s));
    per (k = ZEPHYRUM; k < GIGANTIS_SONI; k++)
    {
        (vacuum)sonus_brevis_parare(ambiens, GIGANTIS[k].titulus,
            &GIGANTIS[k].p, (i64)(k + CC),
            &s->breves[GIGANTIS[k].eventus]);
    }
}

interior f32
_propinquitas (
    constans GigasEventus* e,
                      f32  x,
                      f32  z,
                      f32  auditus)
{
    f32 d;

    si (!(auditus > 0.0f))
    {
        redde 1.0f;
    }
    x = e->x - x;
    z = e->z - z;
    d = 1.0f - (f32)sqrt((f64)(x * x + z * z)) / auditus;
    redde d > 0.0f ? d : 0.0f;
}

vacuum
gigas_sonum_gradui (
    constans GigasSonus* s,
           SonusAmbiens* ambiens,
         constans Gigas* gigas,
                    f32  x,
                    f32  z,
                    f32  auditus)
{
    i32 sonuerunt = ZEPHYRUM;
    i32 k;
    i32 j;

    per (k = ZEPHYRUM; k < gigas->eventuum; k++)
    {
        constans GigasEventus* e      = &gigas->eventus[k];
                          f32  prope  = _propinquitas(e, x, z, auditus);

        si ((sonuerunt & ((i32)I << (i32)e->genus)) || prope <= 0.0f)
        {
            perge;
        }
        sonuerunt |= (i32)I << (i32)e->genus;
        per (j = ZEPHYRUM; j < GIGANTIS_SONI; j++)
        {
            si (GIGANTIS[j].eventus == e->genus)
            {
                (vacuum)sonus_brevis_sonare(ambiens,
                    &s->breves[e->genus], GIGANTIS[j].lucrum * prope,
                    0.0f);
            }
        }
    }
}
