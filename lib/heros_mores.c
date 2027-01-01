/* heros_mores.c - vide heros_mores.h */

#include "heros_mores.h"
#include "stereometria.h"
#include <math.h>
#include <string.h>

/* pars cycli qua pes humi stat (heros_motus.c) */
#define STATUS_GRESSUS  0.56f
#define STATUS_CURSUS   0.36f

/* quando corpus cursus imum est */
#define IMUM_CURSUS     0.18f

hic_manens constans character* constans TITULI[PARTES] = {
    "pelvis", "volutio", "truncus", "caput", "manus_sin", "manus_dex",
    "pes_sin", "pes_dex", "baculum", "ventus", "rutabulum",
    "focale", "flamma"
};

interior f32
_sinus (
    f32 cycli)
{
    redde (f32)sin((f64)cycli * 2.0 * (f64)STEREOMETRIA_PI);
}

interior f32
_cosinus (
    f32 cycli)
{
    redde (f32)cos((f64)cycli * 2.0 * (f64)STEREOMETRIA_PI);
}

vacuum
heros_mores_ordinarii (
    HerosMores* m)
{
    memset(m, ZEPHYRUM, magnitudo(*m));
    m->agitatio = 1.0f;
}

/* pes in aere altius (arcus levis); humi manet */
interior vacuum
_pedem_tollere (
    f32* pes,
    f32  phasis,
    f32  status,
    f32  altum)
{
    f32 u;

    phasis -= (f32)floor((f64)phasis);
    si (phasis <= status)
    {
        redde;
    }
    u       = _sinus((phasis - status) / (1.0f - status) * 0.5f);
    pes[I]  += altum * u * u;
}

vacuum
heros_mores_adhibere (
    constans HerosMores* m,
          HerosIncessus  incessus,
                    f32  phasis,
           HerosHabitus* h)
{
    b32 it      = incessus == INCESSUS_GRESSUS
        || incessus == INCESSUS_CURSUS;
    f32 status  = incessus == INCESSUS_CURSUS ? STATUS_CURSUS
        : STATUS_GRESSUS;
    f32 latus = _sinus(phasis);
    f32 pulsus;
    i32 k;

    si (incessus == INCESSUS_NULLUS)
    {
        redde;
    }
    pulsus = _cosinus(II * (phasis - (incessus == INCESSUS_CURSUS
        ? IMUM_CURSUS : 0.0f)));
    /* saltus: genua alte flectuntur, deinde extenduntur */
    h->v[PARS_PELVIS][I]    -= m->saltus * (it ? 0.060f + 0.070f
        * pulsus : 0.028f + 0.028f * pulsus);
    h->v[PARS_TRUNCUS][ZEPHYRUM]  += m->saltus * 3.0f * pulsus;
    h->v[PARS_CAPUT][ZEPHYRUM]    -= m->saltus * 4.0f * pulsus;
    /* pondus: humilis, a latere in latus */
    h->v[PARS_PELVIS][ZEPHYRUM]   += m->pondus * (it ? 0.05f : 0.02f)
        * latus;
    h->v[PARS_PELVIS][I]          -= m->pondus * 0.05f;
    h->v[PARS_VOLUTIO][II]        += m->pondus * (it ? 5.0f : 1.0f)
        * latus;
    h->v[PARS_TRUNCUS][II]        -= m->pondus * (it ? 2.0f : 0.5f)
        * latus;
    h->v[PARS_TRUNCUS][ZEPHYRUM]  += m->pondus * 3.0f;
    /* furtum: pronus, caput tamen prospicit */
    h->v[PARS_PELVIS][I]          -= m->furtum * 0.17f;
    h->v[PARS_TRUNCUS][ZEPHYRUM]  += m->furtum * 20.0f + m->inclinatio;
    h->v[PARS_CAPUT][ZEPHYRUM]    -= m->furtum * 17.0f
        + m->inclinatio * 0.7f;
    per (k = ZEPHYRUM; k < II; k++)
    {
        f32  signum  = k ? -1.0f : 1.0f;
        f32* manus   = h->v[PARS_MANUS_S + k];
        f32* pes     = h->v[PARS_PES_S + k];
        /* dextra baculum tenet: minus mutatur */
        f32 tectum  = m->furtum * (k ? 0.45f : 0.85f);

        pes[ZEPHYRUM] *= 1.0f + 0.35f * m->pondus;
        si (it)
        {
            _pedem_tollere(pes, phasis + 0.5f * (f32)k, status,
                0.13f * m->saltus);
            manus[II]              = 0.12f + (manus[II] - 0.12f)
                * m->agitatio;
            manus[I]               += m->saltus * 0.05f * pulsus;
            h->v[PARS_TRUNCUS][I]  *= k ? 1.0f : 0.5f + 0.5f
                * m->agitatio;
        }
        manus[ZEPHYRUM]  += signum * 0.07f * m->pondus;
        manus[ZEPHYRUM]  += (signum * 0.36f - manus[ZEPHYRUM]) * tectum;
        manus[I]         += (1.98f - manus[I]) * tectum;
        manus[II]        += (0.44f - manus[II]) * tectum;
        manus[III]       += (-40.0f - manus[III]) * tectum;
    }
}

f32
heros_mores_vibratio (
    constans HerosMores* m,
          HerosIncessus  incessus,
                    f32  phasis)
{
    redde m->vibratio * _sinus(incessus == INCESSUS_QUIES
        ? 2.0f * phasis : phasis);
}

i32
heros_mores_partem_invenire (
    constans character* titulus,
                   i32  longitudo)
{
    i32 k;

    per (k = ZEPHYRUM; k < (i32)PARTES; k++)
    {
        si (   (i32)strlen(TITULI[k]) == longitudo
            && memcmp(TITULI[k], titulus, (memoriae_index)longitudo)
            == ZEPHYRUM)
        {
            redde k;
        }
    }
    redde (i32)PARTES;
}

constans character*
heros_mores_partis_titulus (
    i32 pars)
{
    redde pars < (i32)PARTES ? TITULI[pars] : NIHIL;
}
