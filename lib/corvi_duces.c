/* corvi_duces.c - vide corvi_duces.h */

#include "corvi_duces.h"
#include "mathematica.h"
#include "sors.h"
#include <math.h>
#include <string.h>

#define DT_MAXIMUM       0.1f
#define A_TERGO          42.0f
#define ORDO_RETRO       5.0f      /* alius post alium */
#define ORDO_LATUS       3.2f
/* oculus deorsum spectans horizontem in summa pictura habet: altius
 * volantes non videntur */
#define SUPRA_PERSONAM   2.7f
#define SUPRA_SOLUM      2.4f
#define GRADUS_ALTUM     0.12f
#define TRANSITUS        10.0f     /* ultra personam: iam transierunt */
#define ULTRA_PERSONAM   3.5f
#define PROPE_METAM      14.0f
#define AETAS_SUMMA      100.0f
#define PROPERANTES      1.9f      /* partes celeritatis gregis */
#define PRAEEUNTES       1.45f
#define ICTUS_ALARUM     2.9f

interior f32
_cogere (
    f32 v,
    f32 imum,
    f32 summum)
{
    redde v < imum ? imum : v > summum ? summum : v;
}

/* directio ab (x, z) ad metam; FALSUM: iam ibi */
interior b32
_directio (
    constans CorviLocus* meta,
                    f32  x,
                    f32  z,
                    f32* d_x,
                    f32* d_z,
                    f32* longe)
{
    *d_x    = meta->x - x;
    *d_z    = meta->z - z;
    *longe  = (f32)sqrt((f64)(*d_x * *d_x + *d_z * *d_z));
    si (*longe < PROPE_METAM)
    {
        redde FALSUM;
    }
    *d_x /= *longe;
    *d_z /= *longe;
    redde VERUM;
}

vacuum
corvi_duces_evocare (
             CorviDuces* d,
                    i64  semen,
                    f32  persona_x,
                    f32  persona_z,
                    f32  solum,
    constans CorviLocus* meta)
{
    Sors sors;
     f32 d_x;
     f32 d_z;
     f32 longe;
     i32 k;

    memset(d, ZEPHYRUM, magnitudo(*d));
    d->meta = *meta;
    si (!_directio(meta, persona_x, persona_z, &d_x, &d_z, &longe))
    {
        redde;
    }
    sors_seminare(&sors, semen, 0xD0C5);
    d->numerus = CORVI_DUCES;
    per (k = ZEPHYRUM; k < CORVI_DUCES; k++)
    {
        Corvus* a      = &d->aves[k];
           f32  retro  = A_TERGO + ORDO_RETRO * (f32)k;

        a->gradus     = ((f32)k - 1.0f) * ORDO_LATUS;
        a->x          = persona_x - d_x * retro - d_z * a->gradus;
        a->z          = persona_z - d_z * retro + d_x * a->gradus;
        a->y          = solum + SUPRA_PERSONAM + 1.0f + 0.5f * (f32)k;
        a->celeritas  = 0.96f + 0.08f * sors_f32(&sors);
        a->aetas      = 20.0f * sors_f32(&sors);
        a->ala        = sors_f32(&sors);
        a->angulus    = (f32)mathematica_arcus_tangens((f64)d_x,
            (f64)d_z);
        a->status  = CORVUS_GYRAT;
        a->quatit  = VERUM;
        a->mora    = 1.0f + 2.0f * sors_f32(&sors);
    }
}

interior vacuum
_avis_gradi (
             CorviDuces* d,
    constans CorviMores* mores,
                 Corvus* a,
                    f32  dt,
                    f32  solum,
                    f32  persona_x,
                    f32  persona_y,
                    f32  persona_z,
    constans CorviLocus* oculus)
{
    f32 celeritas  = mores->celeritas * a->celeritas
        * (d->praeterierunt ? PRAEEUNTES : PROPERANTES);
    f32 latus      = a->gradus
        + 1.5f * (f32)mathematica_sinus((f64)(a->aetas * 0.7f));
    f32 p_x    = persona_x - a->x;
    f32 p_z    = persona_z - a->z;
    f32 prior  = a->angulus;
    f32 d_x;
    f32 d_z;
    f32 longe;
    f32 petita;
    f32 flexus;

    /* ante transitum super personam, deinde ad metam */
    (vacuum)_directio(&d->meta, a->x, a->z, &d_x, &d_z, &longe);
    si (longe < PROPE_METAM)
    {
        redde;
    }
    si (!d->praeterierunt)
    {
        f32 m_x  = d->meta.x - persona_x;
        f32 m_z  = d->meta.z - persona_z;
        f32 l    = (f32)sqrt((f64)(m_x * m_x + m_z * m_z)) + 0.001f;

        m_x /= l;
        m_z /= l;
        p_x += m_x * (TRANSITUS + 8.0f) - m_z * latus;
        p_z += m_z * (TRANSITUS + 8.0f) + m_x * latus;
        si (oculus)
        {
            /* via paulo ultra personam: ab oculo spectatur */
            f32 u_x = persona_x - oculus->x;
            f32 u_z = persona_z - oculus->z;

            l    = (f32)sqrt((f64)(u_x * u_x + u_z * u_z)) + 0.001f;
            p_x  += u_x / l * ULTRA_PERSONAM;
            p_z  += u_z / l * ULTRA_PERSONAM;
        }
        l    = (f32)sqrt((f64)(p_x * p_x + p_z * p_z)) + 0.001f;
        d_x  = p_x / l;
        d_z  = p_z / l;
    }
    a->vx += (d_x * celeritas - a->vx) * _cogere(2.0f * dt, 0.0f, 1.0f);
    a->vz += (d_z * celeritas - a->vz) * _cogere(2.0f * dt, 0.0f, 1.0f);

    /* terra decidente libram personae servant: ad horizontem, non in
     * vallem */
    petita = solum + SUPRA_SOLUM;
    si (petita < persona_y + SUPRA_PERSONAM)
    {
        petita = persona_y + SUPRA_PERSONAM;
    }
    petita += GRADUS_ALTUM * a->gradus;
    a->vy += (_cogere((petita - a->y) * 1.6f, -7.0f, 9.0f) - a->vy)
        * _cogere(4.0f * dt, 0.0f, 1.0f);
    a->x += a->vx * dt;
    a->y += a->vy * dt;
    a->z += a->vz * dt;
    si (oculus)
    {
        corvi_oculum_vitare(a, oculus, dt);
    }
    si (a->y < solum + 1.0f)
    {
        a->y = solum + 1.0f;
    }
    si (a->vx * a->vx + a->vz * a->vz > 0.04f)
    {
        a->angulus = (f32)mathematica_arcus_tangens((f64)a->vx,
            (f64)a->vz);
    }
    flexus = (f32)mathematica_sinus((f64)(a->angulus - prior)) / dt;
    a->inclinatio += (_cogere(-flexus * 0.8f, -0.9f, 0.9f)
        - a->inclinatio) * _cogere(4.0f * dt, 0.0f, 1.0f);

    a->aetas  += dt;
    a->mora   -= dt;
    si (a->mora <= 0.0f)
    {
        a->quatit  = !a->quatit;
        a->mora    = a->quatit ? 1.8f : 1.1f;
    }
    si (a->vy > 1.0f)
    {
        a->quatit = VERUM;
    }
    si (a->quatit)
    {
        a->ala += dt * ICTUS_ALARUM * a->celeritas;
        a->ala -= (f32)floor((f64)a->ala);
    }
}

b32
corvi_duces_gradi (
             CorviDuces* d,
    constans CorviMores* mores,
                    f32  dt,
           constans f32* sola,
                    f32  persona_x,
                    f32  persona_y,
                    f32  persona_z,
    constans CorviLocus* oculus)
{
    f32 d_x;
    f32 d_z;
    f32 longe;
    i32 k;

    si (d->numerus == ZEPHYRUM || !(dt > 0.0f))
    {
        redde d->numerus > ZEPHYRUM;
    }
    dt        = dt > DT_MAXIMUM ? DT_MAXIMUM : dt;
    d->aetas  += dt;
    si (!_directio(&d->meta, persona_x, persona_z, &d_x, &d_z, &longe))
    {
        /* persona ad metam est: nemo iam ducendus */
        d->praeterierunt = VERUM;
    }
    alioquin si ((d->aves[ZEPHYRUM].x - persona_x) * d_x
                 + (d->aves[ZEPHYRUM].z - persona_z) * d_z > TRANSITUS)
    {
        d->praeterierunt = VERUM;
    }
    per (k = ZEPHYRUM; k < d->numerus; k++)
    {
        _avis_gradi(d, mores, &d->aves[k], dt, sola[k], persona_x,
            persona_y, persona_z, oculus);
    }
    /* ultimus ad metam: cum grege miscentur */
    si (   d->aetas > AETAS_SUMMA
        || !_directio(&d->meta, d->aves[d->numerus - I].x,
               d->aves[d->numerus - I].z, &d_x, &d_z, &longe))
    {
        d->numerus = ZEPHYRUM;
    }
    redde d->numerus > ZEPHYRUM;
}
