/* sonus_ignis.c - vide sonus_ignis.h */

#include "sonus_ignis.h"
#include <string.h>

#define CREPITUS_LUCRUM  0.6f
/* circulus ad vim plenam aequatur (sonus_ambiens_circulum_iungere):
 * murmur sub crepitu maneat */
#define MURMURIS_LUCRUM  0.14f

/* ordo parametrorum: sonitus.h. Murmur grave flammae, spiritus levis
 * acutus supra */
hic_manens constans SonitusParametra MURMUR[] = {
    { 4.0f, 0.0f, 1.0f, 0.0f, 0.0f, 260.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.5f, 0.0f, 260.0f, 50.0f, 0.0f, 0.0f,
        0.70f, 0.0f },
    { 4.0f, 0.0f, 1.0f, 0.0f, 0.0f, 6000.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.5f, 0.0f, 3400.0f, 900.0f, 0.0f, 0.0f,
        0.07f, 0.0f }
};

/* ictus siccus et brevissimus: vulgo tenuis, raro lignum rumpitur */
hic_manens constans SonitusParametra CREPITUS[SONUS_IGNIS_CREPITUS] = {
    { 4.0f, 0.0f, 0.002f, 0.5f, 0.006f, 9000.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.5f, 0.0f, 7000.0f, 1800.0f, 0.0f, 0.0f,
        0.50f, 0.2f },
    { 4.0f, 0.0f, 0.002f, 0.5f, 0.010f, 7000.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.5f, 0.0f, 5000.0f, 1200.0f, 0.0f, 0.0f,
        0.55f, 0.2f },
    { 4.0f, 0.0f, 0.001f, 0.6f, 0.005f, 11000.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.5f, 0.0f, 9000.0f, 2600.0f, 0.0f, 0.0f,
        0.45f, 0.2f },
    { 4.0f, 0.0f, 0.003f, 0.6f, 0.016f, 5000.0f, -8.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.5f, 0.0f, 3600.0f, 700.0f, 0.0f, 0.0f,
        0.65f, 0.2f },
    { 4.0f, 0.0f, 0.004f, 0.8f, 0.030f, 2600.0f, -12.0f, 0.0f,
        0.0f, 0.0f, 1.0f, 0.0f, 0.5f, 0.0f, 2400.0f, 300.0f, 0.0f,
        0.0f, 0.80f, 0.2f },
    { 4.0f, 0.0f, 0.005f, 0.9f, 0.050f, 1700.0f, -14.0f, 0.0f,
        0.0f, 0.0f, 1.0f, 0.0f, 0.5f, 0.0f, 1700.0f, 160.0f, 0.0f,
        0.0f, 0.90f, 0.2f }
};

b32
sonus_ignis_parare (
      SonusIgnis* s,
    SonusAmbiens* ambiens,
             i64  semen)
{
    i32 k;

    memset(s, ZEPHYRUM, magnitudo(*s));
    si (!ambiens)
    {
        redde FALSUM;
    }
    sors_seminare(&s->sors, semen, ZEPHYRUM);
    si (!sonus_perpetuus_parare(&s->murmur, ambiens, "ignis", MURMUR,
            II, semen))
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < SONUS_IGNIS_CREPITUS; k++)
    {
        /* plagula, si adest, crepitum medium solum supplet */
        (vacuum)sonus_brevis_parare(ambiens, k == III ? "ignis_crepitus"
            : NIHIL, &CREPITUS[k], semen + (i64)k, &s->crepitus[k]);
    }
    s->ambiens = ambiens;
    redde VERUM;
}

vacuum
sonus_ignis_ponere (
    SonusIgnis* s,
           f32  lucrum,
           f32  positio)
{
    s->lucrum     = lucrum < 0.0f ? 0.0f : lucrum > 1.0f ? 1.0f
        : lucrum;
    s->positio    = positio;
    s->alimentum  = SONUS_PERPETUUS_ALIMENTUM;
    si (s->ambiens)
    {
        sonus_perpetuus_ponere(&s->murmur,
            s->lucrum * MURMURIS_LUCRUM, positio);
    }
}

b32
sonus_ignis_crepitum_sortiri (
    SonusIgnis* s,
           s64  ms,
           i32* index,
           f32* lucrum)
{
    f32 a;
    f32 b;

    s->mora -= ms;
    si (s->mora > ZEPHYRUM)
    {
        redde FALSUM;
    }
    /* catervae: vulgo cito sequitur alius, interdum silentium */
    a        = sors_f32(&s->sors);
    s->mora  = sors_casu(&s->sors, III, V)
        ? XXV + (s64)(a * 110.0f)
        : CL + (s64)(a * a * 900.0f);
    b        = sors_f32(&s->sors);
    *index   = (i32)(b * b * (f32)SONUS_IGNIS_CREPITUS);
    *lucrum  = 0.25f + 0.75f * sors_f32(&s->sors);
    si (*index >= SONUS_IGNIS_CREPITUS)
    {
        *index = SONUS_IGNIS_CREPITUS - I;
    }
    redde VERUM;
}

vacuum
sonus_ignis_curare (
    SonusIgnis* s,
           s64  ms)
{
    i32 k;
    f32 vis;

    si (!s->ambiens || ms < ZEPHYRUM)
    {
        redde;
    }
    sonus_perpetuus_curare(&s->murmur, ms);
    s->alimentum = s->alimentum > ms ? s->alimentum - ms : ZEPHYRUM;
    si (   s->alimentum == ZEPHYRUM || s->lucrum <= 0.0f
        || !sonus_ignis_crepitum_sortiri(s, ms, &k, &vis))
    {
        redde;
    }
    s->crepuit++;
    (vacuum)sonus_brevis_sonare(s->ambiens, &s->crepitus[k],
        s->lucrum * vis * CREPITUS_LUCRUM, s->positio);
}
