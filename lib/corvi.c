/* corvi.c - vide corvi.h */

#include "corvi.h"
#include "mathematica.h"
#include <math.h>
#include <string.h>

#define PI                3.14159265f
#define DT_MAXIMUM        0.1f
#define ICTUS_ALARUM      3.1f      /* per secundam */
#define SURGENTIUM        4.6f      /* sursum, per secundam */
#define ANTE_LOCUM        15.0f     /* hic surgentes gyrant */
#define ANTE_RADIUS       5.0f
#define ANTE_MINIMUM      4.0f      /* hinc descendere licet */
#define PAVOR             9.0f
#define PAVORIS_FINIS     1.7f      /* pars metus */
#define TACTUS            0.4f
#define VICES             6.0f
#define VICES_NOCTIS      0.9f
#define INCLINATIO_SUMMA  0.95f
#define PRAEVISIO         22.0f     /* hinc oculus vitatur */
#define DECLINATIO        24.0f     /* a latere, per secundam bis */

CorviMores
corvi_mores_ordinarii (vacuum)
{
    CorviMores m;

    m.numerus    = XVI;
    m.sedentes   = IV;
    m.altum      = 5.0f;
    m.crassum    = 34.0f;
    m.radius     = 17.0f;
    m.celeritas  = 7.0f;
    m.metus      = 11.0f;
    redde m;
}

interior f32
_inter (
    Corvi* g,
      f32  ab,
      f32  ad)
{
    redde ab + (ad - ab) * sors_f32(&g->sors);
}

interior f32
_cogere (
    f32 v,
    f32 imum,
    f32 summum)
{
    redde v < imum ? imum : v > summum ? summum : v;
}

interior f32
_petita_altitudo (
         constans Corvi* g,
    constans CorviMores* m,
        constans Corvus* a)
{
    redde g->sedes.cacumen + m->altum + a->gradus * m->crassum
        + 1.6f * (f32)mathematica_sinus((f64)(a->aetas * 0.31f));
}

/* perticam vacuam sorte eligere; numerus perticarum: nulla */
interior i32
_pertica_vacua (
    Corvi* g)
{
    i32 n = g->sedes.perticarum;
    i32 prima;
    i32 k;

    si (n == ZEPHYRUM)
    {
        redde n;
    }
    prima = sors_intra(&g->sors, n);
    per (k = ZEPHYRUM; k < n; k++)
    {
        i32 p = (prima + k) % n;

        si (!g->occupatae[p])
        {
            redde p;
        }
    }
    redde n;
}

interior vacuum
_considere (
     Corvi* g,
    Corvus* a)
{
    constans CorviLocus* p = &g->sedes.perticae[a->pertica];

    a->x           = p->x;
    a->y           = p->y;
    a->z           = p->z;
    a->vx          = 0.0f;
    a->vy          = 0.0f;
    a->vz          = 0.0f;
    a->inclinatio  = 0.0f;
    a->quatit      = FALSUM;
    a->pronus      = FALSUM;
    a->status      = CORVUS_SEDET;
    a->mora        = _inter(g, 1.0f, 5.0f);
}

interior vacuum
_surgere (
     Corvi* g,
    Corvus* a)
{
    si (a->status == CORVUS_SEDET)
    {
        a->vx = g->sedes.foras_x * 2.5f;
        a->vz = g->sedes.foras_z * 2.5f;
        a->vy = 2.5f;
    }
    g->occupatae[a->pertica]  = FALSUM;
    a->pronus                 = FALSUM;
    a->status                 = CORVUS_SURGIT;
}

vacuum
corvi_incipere (
                  Corvi* g,
                    i64  semen,
    constans CorviMores* mores,
    constans CorviSedes* sedes,
                    b32  nox)
{
    i32 k;

    memset(g, ZEPHYRUM, magnitudo(*g));
    sors_seminare(&g->sors, semen, 0xC0B7);
    g->sedes = *sedes;
    si (g->sedes.perticarum > CORVI_PERTICAE)
    {
        g->sedes.perticarum = CORVI_PERTICAE;
    }
    g->numerus = mores->numerus > CORVI_MAXIMI ? CORVI_MAXIMI
        : mores->numerus;
    g->gyrus       = sors_f32(&g->sors) < 0.5f ? 1.0f : -1.0f;
    g->consilium   = _inter(g, 2.0f, VICES);
    g->vocis_mora  = _inter(g, 1.0f, 8.0f);
    per (k = ZEPHYRUM; k < g->numerus; k++)
    {
        Corvus* a        = &g->aves[k];
           f32  angulus  = ((f32)k + _inter(g, -0.4f, 0.4f)) * 2.4f;
           f32  radius;
           f64  sinus;
           f64  cosinus;

        /* locus in columna aequaliter divisus, radius sursum crescit */
        a->gradus     = _cogere(((f32)k + _inter(g, 0.0f, 1.0f))
            / (f32)g->numerus, 0.0f, 1.0f);
        /* plures infra quam supra: humiles facilius videntur */
        a->gradus     = 0.4f * a->gradus + 0.6f * a->gradus * a->gradus;
        a->radius     = 0.55f + 0.55f * a->gradus
            + _inter(g, -0.12f, 0.12f);
        a->celeritas  = _inter(g, 0.88f, 1.15f);
        a->aetas      = _inter(g, 0.0f, 60.0f);
        a->ala        = _inter(g, 0.0f, 1.0f);
        a->mora       = _inter(g, 0.0f, 4.0f);
        si (nox || k < mores->sedentes)
        {
            a->pertica = _pertica_vacua(g);
            si (a->pertica < g->sedes.perticarum)
            {
                g->occupatae[a->pertica]  = VERUM;
                a->angulus                = _inter(g, -PI, PI);
                _considere(g, a);
                perge;
            }
        }
        a->pertica = ZEPHYRUM;
        mathematica_sinus_cosinus((f64)angulus, &sinus, &cosinus);
        radius     = a->radius * mores->radius;
        a->status  = CORVUS_GYRAT;
        a->x       = sedes->medium.x + (f32)sinus * radius;
        a->z       = sedes->medium.z + (f32)cosinus * radius;
        a->y       = _petita_altitudo(g, mores, a);
        a->vx      = (f32)cosinus * g->gyrus * mores->celeritas;
        a->vz      = -(f32)sinus * g->gyrus * mores->celeritas;
        a->angulus = (f32)mathematica_arcus_tangens((f64)a->vx,
            (f64)a->vz);
    }
}

vacuum
corvi_oculum_vitare (
                 Corvus* a,
    constans CorviLocus* oculus,
                    f32  dt)
{
    f32 d_x        = a->x - oculus->x;
    f32 d_y        = a->y - oculus->y;
    f32 d_z        = a->z - oculus->z;
    f32 quadratum  = CORVI_AB_OCULO * CORVI_AB_OCULO - d_y * d_y;
    f32 cursus     = (f32)sqrt((f64)(a->vx * a->vx + a->vz * a->vz));
    f32 n_x        = 1.0f;
    f32 n_z        = 0.0f;
    f32 longe;
    f32 radius;

    si (a->status == CORVUS_SEDET || a->status == CORVUS_DESCENDIT)
    {
        redde;
    }
    si (cursus > 0.01f)
    {
        f32 ante   = -(d_x * a->vx + d_z * a->vz) / cursus;
        f32 latus  = (d_x * a->vz - d_z * a->vx) / cursus;

        n_x = a->vz / cursus;
        n_z = -a->vx / cursus;
        si (latus < 0.0f)
        {
            latus  = -latus;
            n_x    = -n_x;
            n_z    = -n_z;
        }
        si (   ante > 0.0f && ante < PRAEVISIO
            && latus < CORVI_AB_OCULO + 1.0f
            && d_y < CORVI_AB_OCULO + 1.0f
            && d_y > -CORVI_AB_OCULO - 1.0f)
        {
            a->vx += n_x * DECLINATIO * dt;
            a->vz += n_z * DECLINATIO * dt;
        }
    }
    si (quadratum <= 0.0f)
    {
        redde;
    }
    radius  = (f32)sqrt((f64)quadratum);
    longe   = (f32)sqrt((f64)(d_x * d_x + d_z * d_z));
    si (longe >= radius)
    {
        redde;
    }
    si (longe > 0.01f)
    {
        n_x = d_x / longe;
        n_z = d_z / longe;
    }
    a->x    = oculus->x + n_x * radius;
    a->z    = oculus->z + n_z * radius;
    cursus  = a->vx * n_x + a->vz * n_z;
    si (cursus < 0.0f)
    {
        a->vx -= n_x * cursus;
        a->vz -= n_z * cursus;
    }
}

/* circa (x, z) gyrando quo velit */
interior vacuum
_gyrum_velle (
     constans Corvi* g,
    constans Corvus* a,
                f32  x,
                f32  z,
                f32  radius,
                f32  celeritas,
                f32* vx,
                f32* vz)
{
    f32 r_x        = a->x - x;
    f32 r_z        = a->z - z;
    f32 r          = (f32)sqrt((f64)(r_x * r_x + r_z * r_z)) + 0.001f;
    f32 introrsum  = _cogere((radius - r) / radius * 1.8f, -1.0f, 1.0f);
    f32 l;

    r_x  /= r;
    r_z  /= r;
    *vx  = r_z * g->gyrus + r_x * introrsum;
    *vz  = -r_x * g->gyrus + r_z * introrsum;
    l    = (f32)sqrt((f64)(*vx * *vx + *vz * *vz)) + 0.001f;
    *vx  *= celeritas / l;
    *vz  *= celeritas / l;
}

interior vacuum
_volare (
                  Corvi* g,
    constans CorviMores* m,
                 Corvus* a,
                    f32  dt)
{
    constans CorviSedes* s          = &g->sedes;
                    f32  celeritas  = m->celeritas * a->celeritas;
                    f32  petita     = _petita_altitudo(g, m, a);
                    f32  obsequium  = 2.2f;
                    f32  distantia  = 0.0f;
                    f32  prior_x    = a->vx;
                    f32  prior_z    = a->vz;
                    f32  volo_x     = 0.0f;
                    f32  volo_y     = 0.0f;
                    f32  volo_z     = 0.0f;
                    f32  flexus;

    commutatio (a->status)
    {
        casus CORVUS_SURGIT:
            _gyrum_velle(g, a, s->medium.x + s->foras_x * ANTE_LOCUM,
                s->medium.z + s->foras_z * ANTE_LOCUM, ANTE_RADIUS,
                celeritas * 0.75f, &volo_x, &volo_z);
            volo_y = SURGENTIUM;
            si (   a->y > s->cacumen + m->altum
                || a->y > petita)
            {
                a->status = CORVUS_GYRAT;
            }
            frange;
        casus CORVUS_DESCENDIT:
        {
            constans CorviLocus* p    = &s->perticae[a->pertica];
                            f32  d_x  = p->x - a->x;
                            f32  d_y  = p->y - a->y;
                            f32  d_z  = p->z - a->z;
                            f32  v;

            distantia  = (f32)sqrt((f64)(d_x * d_x + d_y * d_y
                + d_z * d_z)) + 0.001f;
            v          = _cogere(distantia * 0.9f, 1.4f,
                celeritas * 1.25f);
            volo_x     = d_x / distantia * v;
            volo_y     = d_y / distantia * v;
            volo_z     = d_z / distantia * v;
            obsequium  = distantia < 6.0f ? 7.0f : 3.0f;
            frange;
        }
        casus CORVUS_GYRAT:
        casus CORVUS_SEDET:
        ordinarius:
            _gyrum_velle(g, a, s->medium.x, s->medium.z,
                a->radius * m->radius, celeritas, &volo_x, &volo_z);
            volo_y = _cogere((petita - a->y) * 0.5f, -2.5f, 2.5f);
            frange;
    }
    obsequium  = _cogere(obsequium * dt, 0.0f, 1.0f);
    a->vx      += (volo_x - a->vx) * obsequium;
    a->vy      += (volo_y - a->vy) * obsequium;
    a->vz      += (volo_z - a->vz) * obsequium;
    a->x       += a->vx * dt;
    a->y       += a->vy * dt;
    a->z       += a->vz * dt;
    si (a->vx * a->vx + a->vz * a->vz > 0.04f)
    {
        a->angulus = (f32)mathematica_arcus_tangens((f64)a->vx,
            (f64)a->vz);
    }

    /* in gyrum se inclinat: vis ad medium per pondus */
    flexus = (prior_z * a->vx - prior_x * a->vz)
        / ((f32)sqrt((f64)(prior_x * prior_x + prior_z * prior_z))
            + 0.5f) / dt / 9.8f;
    a->inclinatio += (_cogere(-flexus * 1.5f, -INCLINATIO_SUMMA,
        INCLINATIO_SUMMA) - a->inclinatio) * _cogere(4.0f * dt, 0.0f,
        1.0f);

    /* alae: ascendens et considens semper quatit, aliter vicibus */
    a->mora -= dt;
    si (   a->status == CORVUS_SURGIT || a->vy > 1.2f
        || (a->status == CORVUS_DESCENDIT && distantia < 5.0f))
    {
        a->quatit  = VERUM;
        a->mora    = _cogere(a->mora, 0.4f, 6.0f);
    }
    alioquin si (a->mora <= 0.0f)
    {
        a->quatit  = !a->quatit;
        a->mora    = a->quatit ? _inter(g, 0.9f, 2.0f)
            : _inter(g, 2.0f, 5.5f);
    }
    si (a->quatit)
    {
        a->ala += dt * ICTUS_ALARUM * a->celeritas;
        a->ala -= (f32)floor((f64)a->ala);
    }
    si (a->status == CORVUS_DESCENDIT && distantia < TACTUS)
    {
        _considere(g, a);
    }
}

interior vacuum
_sedere (
     Corvi* g,
    Corvus* a,
       f32  dt)
{
    a->mora -= dt;
    si (a->mora > 0.0f)
    {
        redde;
    }
    si (a->pronus)
    {
        a->pronus  = FALSUM;
        a->mora    = _inter(g, 0.5f, 5.0f);
    }
    alioquin si (sors_f32(&g->sors) < 0.55f)
    {
        a->pronus  = VERUM;
        a->mora    = _inter(g, 0.25f, 0.7f);
    }
    alioquin
    {
        a->angulus  += _inter(g, -1.2f, 1.2f);
        a->mora     = _inter(g, 0.8f, 5.0f);
    }
}

/* unus descendit aut unus surgit, ut numerus sedentium iustus sit */
interior vacuum
_vices_mutare (
                  Corvi* g,
    constans CorviMores* m,
                    b32  nox)
{
    i32 petiti = nox ? g->numerus : m->sedentes;
    i32 sedent = ZEPHYRUM;
    i32 prima;
    i32 k;

    si (g->numerus == ZEPHYRUM)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < g->numerus; k++)
    {
        sedent += g->aves[k].status == CORVUS_SEDET
            || g->aves[k].status == CORVUS_DESCENDIT;
    }
    prima = sors_intra(&g->sors, g->numerus);
    per (k = ZEPHYRUM; k < g->numerus; k++)
    {
        Corvus* a = &g->aves[(prima + k) % g->numerus];
           i32  p;

        si (sedent < petiti)
        {
            si (   a->status != CORVUS_GYRAT
                || (a->x - g->sedes.medium.x) * g->sedes.foras_x
                 + (a->z - g->sedes.medium.z) * g->sedes.foras_z
                    < ANTE_MINIMUM)
            {
                perge;
            }
            p = _pertica_vacua(g);
            si (p < g->sedes.perticarum)
            {
                g->occupatae[p]  = VERUM;
                a->pertica       = p;
                a->status        = CORVUS_DESCENDIT;
            }
            redde;
        }
        si (!nox && a->status == CORVUS_SEDET)
        {
            _surgere(g, a);
            redde;
        }
    }
}

vacuum
corvi_gradi (
                  Corvi* g,
    constans CorviMores* mores,
                    f32  dt,
                    b32  nox,
                    f32  persona_x,
                    f32  persona_z)
{
    f32 d_x        = persona_x - g->sedes.medium.x;
    f32 d_z        = persona_z - g->sedes.medium.z;
    f32 distantia  = (f32)sqrt((f64)(d_x * d_x + d_z * d_z));
    b32 surrexit   = FALSUM;
    i32 k;

    si (!(dt > 0.0f))
    {
        redde;
    }
    dt = dt > DT_MAXIMUM ? DT_MAXIMUM : dt;
    si (distantia < mores->metus)
    {
        g->pavor = PAVOR;
    }
    alioquin si (distantia > mores->metus * PAVORIS_FINIS)
    {
        g->pavor = g->pavor > dt ? g->pavor - dt : 0.0f;
    }
    per (k = ZEPHYRUM; k < g->numerus; k++)
    {
        Corvus* a = &g->aves[k];

        a->aetas += dt;
        /* pavidi non simul: quisque paulo post alium */
        si (   distantia < mores->metus
            && (a->status == CORVUS_DESCENDIT
                || (a->status == CORVUS_SEDET
                    && sors_f32(&g->sors) < dt * 5.0f)))
        {
            surrexit = surrexit || a->status == CORVUS_SEDET;
            _surgere(g, a);
        }
        si (a->status == CORVUS_SEDET)
        {
            _sedere(g, a, dt);
        }
        alioquin
        {
            _volare(g, mores, a, dt);
        }
    }
    si (g->pavor <= 0.0f)
    {
        g->consilium -= dt;
        si (g->consilium <= 0.0f)
        {
            g->consilium = nox ? VICES_NOCTIS
                : _inter(g, 0.5f * VICES, 1.5f * VICES);
            _vices_mutare(g, mores, nox);
        }
    }
    g->vocis_mora -= surrexit ? 4.0f : dt;
    si (g->vocis_mora <= 0.0f && g->numerus > ZEPHYRUM)
    {
        g->vox     = VERUM;
        g->vocans  = sors_intra(&g->sors, g->numerus);
        g->vocis_mora  = nox ? _inter(g, 25.0f, 60.0f)
            : _inter(g, 2.5f, 11.0f);
    }
}

b32
corvi_vocem_haurire (
    Corvi* g,
      f32* x,
      f32* z)
{
    si (!g->vox)
    {
        redde FALSUM;
    }
    g->vox  = FALSUM;
    *x      = g->aves[g->vocans].x;
    *z      = g->aves[g->vocans].z;
    redde VERUM;
}

i32
corvi_sedentes (
    constans Corvi* g)
{
    i32 n = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < g->numerus; k++)
    {
        n += g->aves[k].status == CORVUS_SEDET;
    }
    redde n;
}
