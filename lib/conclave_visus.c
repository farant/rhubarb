/* conclave_visus.c - vide conclave_visus.h */

#include "conclave_visus.h"
#include "stereometria.h"
#include <math.h>
#include <string.h>

#define GYRUS             33.0f
#define INCLINATIO        36.0f
#define CAMPUS            24.0f
#define MARGO             1.06f
#define SEQUELA           0.22f     /* quantum oculus personam sequi */
#define OCULI_ALTITUDO    1.75f
#define CAMPUS_PRIMUS     62.0f

#define LIMEN_ALTUM       0.55f   /* ultra id exitur */
/* ostium trahit eum qui foras tendit (conclave_ad_ostium) */
#define PARIETIS_LATE     3.4f
#define PARIETIS_PROPE    1.8f    /* etiam rebus ad parietem obstantibus */
#define VERSUS_OSTIUM     0.15f   /* ei qui iam versus ostium it */
#define OSTII_FORAS       0.5f    /* pars intenti foras versa */
#define OSTII_MEDIUM      0.2f
#define OSTII_ANTE        0.65f   /* corpus ante parietem stat */
#define SOLI_MARGO        I         /* unitas extra parietes */

interior f32
_f (
    s32 v)
{
    redde (f32)v / (f32)CONCLAVE_UNITAS;
}

MundusSolum*
conclave_solum_struere (
              Piscina* piscina,
    constans Conclave* c)
{
    MundusSolum* s;
            s32  u  = CONCLAVE_UNITAS / MUNDUS_CELLAE_PER_UNITATEM;
            s32  x0;
            s32  z0;
            i32  i;
            i32  j;

    si (!piscina || !c)
    {
        redde NIHIL;
    }
    s = (MundusSolum*)piscina_allocare_ordinatum(piscina, magnitudo(*s),
        VIII);
    si (!s)
    {
        redde NIHIL;
    }
    memset(s, ZEPHYRUM, magnitudo(*s));
    x0 = -SOLI_MARGO * CONCLAVE_UNITAS;
    z0 = -c->petitio.profunditas
        - SOLI_MARGO * CONCLAVE_UNITAS;
    s->origo_x = _f(x0);
    s->origo_z = _f(z0);
    s->latitudo  = (i32)((c->petitio.latitudo + II * SOLI_MARGO
        * CONCLAVE_UNITAS + u - I) / u);
    s->altitudo  = (i32)((II * CONCLAVE_UNITAS - z0) / u);
    s->genera       = (i8*)piscina_allocare(piscina, s->latitudo
        * s->altitudo);
    s->altitudines  = (f32*)piscina_allocare_ordinatum(piscina,
        s->latitudo * s->altitudo * magnitudo(f32), IV);
    si (!s->genera || !s->altitudines)
    {
        redde NIHIL;
    }
    per (j = ZEPHYRUM; j < s->altitudo; j++)
    {
        per (i = ZEPHYRUM; i < s->latitudo; i++)
        {
            s32 x      = x0 + (s32)i * u + u / II;
            s32 z      = z0 + (s32)j * u + u / II;
            i32 cella  = j * s->latitudo + i;
            s32 alta   = ZEPHYRUM;
             i8 genus  = (i8)MUNDUS_SOLUM_SOLIDUM;
            s32 k;

            si (   x > ZEPHYRUM && x < c->petitio.latitudo
                && z < ZEPHYRUM && z > -c->petitio.profunditas)
            {
                genus  = (i8)MUNDUS_SOLUM_GRESSIBILE;
                alta   = conclave_pavimentum(c, x, z);
                per (k = ZEPHYRUM; k < c->rerum; k++)
                {
                    constans ConclaveRes* r = &c->res[k];
                                     s32  a;
                                     s32  b;

                    conclave_vestigium(r, &a, &b);
                    si (   r->solida && x > r->x - a && x < r->x + a
                        && z > r->z - b && z < r->z + b)
                    {
                        genus  = (i8)MUNDUS_SOLUM_SOLIDUM;
                        alta   = r->y + r->altitudo;
                    }
                }
            }
            alioquin si (   z >= ZEPHYRUM
                         && x > c->petitio.ianua.x
                             - c->petitio.ianua.semi
                         && x < c->petitio.ianua.x
                             + c->petitio.ianua.semi)
            {
                genus = (i8)MUNDUS_SOLUM_GRESSIBILE;
            }
            alioquin
            {
                alta = c->petitio.altitudo;
            }
            s->genera[cella]       = genus;
            s->altitudines[cella]  = _f(alta);
        }
    }
    redde s;
}

f32
conclave_gyrus (
    constans Conclave* c)
{
    StereometriaVector axis = statua_oculi_axis(GYRUS, INCLINATIO);

    /* paries visus procul est: oculus ad latus eius spectat */
    redde axis.x * (f32)c->latus > 0.0f ? GYRUS : -GYRUS;
}

vacuum
conclave_oculum_ponere (
    constans Conclave* c,
                  f32  x,
                  f32  y,
                  f32  z,
                  f32  ratio,
         StatuaOculus* oculus)
{
                   f32 lata   = _f(c->petitio.latitudo);
                   f32 longa  = _f(c->petitio.profunditas);
                   f32 alta   = _f(c->petitio.altitudo);
                   f32 tangens;
                   f32 distantia = 0.0f;
    StereometriaVector scopus;
    StereometriaVector axis;
    StereometriaMatrix visus;
                   s32 passus;
                   s32 k;

    si (c->petitio.oculus == CONCLAVE_OCULUS_PRIMUS)
    {
        oculus->locus   = stereometria_vector(x, y + OCULI_ALTITUDO, z);
        oculus->campus  = CAMPUS_PRIMUS;
        oculus->prope   = 0.05f;
        redde;
    }
    oculus->gyrus = conclave_gyrus(c);
    oculus->inclinatio = INCLINATIO;
    oculus->campus = CAMPUS;
    oculus->prope = 0.5f;
    axis = statua_oculi_axis(oculus->gyrus, oculus->inclinatio);
    tangens = (f32)tan((f64)(CAMPUS * STEREOMETRIA_PI / 360.0f));
    scopus   = stereometria_vector(lata * 0.5f, alta * 0.4f, -longa
        * 0.5f);
    /* conclave totum: scopus in medium picturae corrigitur, deinde
     * distantia quam angulus extremus poscit */
    per (passus = ZEPHYRUM; passus < IV; passus++)
    {
        f32 minimum[II];
        f32 maximum[II];

        oculus->locus  = scopus;
        visus          = statua_oculi_matrix(oculus);
        per (k = ZEPHYRUM; k < X; k++)
        {
            StereometriaVector p;
                           s32 q = k & III;
                           f32 h;

            /* anguli pavimenti; summa parietum visorum */
            h = k < IV ? -0.5f : alta;
            si (k >= VIII)
            {
                q = c->latus < ZEPHYRUM ? II : III;
            }
            alioquin si (   k >= IV && (q & II) != ZEPHYRUM
                         && ((q & I) != ZEPHYRUM)
                             != (c->latus > ZEPHYRUM))
            {
                h = 0.5f;
            }
            p = stereometria_punctum_transformare(visus,
                stereometria_vector(q & I ? lata + 0.4f : -0.4f, h, q
                    & II ? 0.5f : -longa - 0.4f), NIHIL);
            si (k == ZEPHYRUM)
            {
                minimum[ZEPHYRUM]  = p.x;
                maximum[ZEPHYRUM]  = p.x;
                minimum[I]         = p.y;
                maximum[I]         = p.y;
            }
            minimum[ZEPHYRUM] = p.x < minimum[ZEPHYRUM] ? p.x
                : minimum[ZEPHYRUM];
            maximum[ZEPHYRUM] = p.x > maximum[ZEPHYRUM] ? p.x
                : maximum[ZEPHYRUM];
            minimum[I] = p.y < minimum[I] ? p.y : minimum[I];
            maximum[I] = p.y > maximum[I] ? p.y : maximum[I];
            {
                f32 a = (f32)fabs((f64)p.x) / (tangens * ratio) * MARGO
                    + p.z;
                f32 b = (f32)fabs((f64)p.y) / tangens * MARGO + p.z;

                a = a > b ? a : b;
                distantia = k == ZEPHYRUM || a > distantia ? a
                    : distantia;
            }
        }
        si (passus < III)
        {
            f32 u = (minimum[ZEPHYRUM] + maximum[ZEPHYRUM]) * 0.5f;
            f32 v = (minimum[I] + maximum[I]) * 0.5f;

            /* axes oculi in mundo: lineae matricis */
            scopus.x += visus.e[ZEPHYRUM] * u + visus.e[I] * v;
            scopus.y += visus.e[IV] * u + visus.e[V] * v;
            scopus.z += visus.e[VIII] * u + visus.e[IX] * v;
        }
    }
    scopus.x += (x - lata * 0.5f) * SEQUELA;
    scopus.z += (z + longa * 0.5f) * SEQUELA;
    oculus->locus = stereometria_vector(scopus.x - axis.x * distantia,
        scopus.y - axis.y * distantia, scopus.z - axis.z * distantia);
}

b32
conclave_lucernae_ardent (
    constans ConclaveStatus* status)
{
    redde status->obscuritas > 0.35f;
}

StatuaPictrixLux
conclave_lux (
          constans Conclave* c,
    constans ConclaveStatus* status)
{
    StatuaPictrixLux l = statua_pictrix_lux_ordinaria();
                 f32 claritas;
                 s32 k;
                 s32 j;

    memcpy(l.sol, status->foris.sol, magnitudo(l.sol));
    per (k = ZEPHYRUM; k < III; k++)
    {
        /* caelum per aperturas parvas pauca lucis dat; nox numquam
         * tota nigra est, ut via legatur */
        l.caelum[k]   = 0.06f + 0.85f * status->foris.caelum[k];
        l.humus[k]    = 0.045f + 0.8f * status->foris.humus[k]
            + 0.03f * status->foris.sol[k]
            * (1.0f - status->obscuritas);
        l.zenith[k]   = 0.0f;
        l.horizon[k]  = 0.0f;
        l.nebula[k]   = 0.0f;
        l.discus[k]   = 0.0f;
    }
    l.humus[ZEPHYRUM]     += 0.02f;
    l.nebulae_densitas    = 0.0f;
    l.stellae             = 0.0f;
    l.astrum[I]           = 1.0f;
    l.expositio           = 0.62f;
    l.emissio             = 2.4f;
    l.umbrarum_distantia  = 48.0f;
    l.marginum_umbra      = 0.22f;
    l.nitor               = 1.0f;
    l.tempus              = status->tempus;
    per (k = ZEPHYRUM; k < c->lucum; k++)
    {
        constans ConclaveLux* q = &c->luces[k];
          StatuaPictrixFocus* f = &l.foci[l.foci_numerus];
                         f32  t = status->tempus * 7.0f + (f32)k * 2.1f;
                         f32  micat = 1.0f + (f32)q->micat / 1000.0f
                             * (0.55f * (f32)sin((f64)t) + 0.45f
                             * (f32)sin((f64)(t * 2.63f)));

        si (   (q->genus == CONCLAVE_LUX_IGNIS && !status->viget)
            || (q->genus == CONCLAVE_LUX_LUCERNA
            && !conclave_lucernae_ardent(status)))
        {
            perge;
        }
        f->locus[ZEPHYRUM]  = _f(q->x);
        f->locus[I]         = _f(q->y);
        f->locus[II]        = _f(q->z);
        f->radius           = _f(q->radius);
        per (j = ZEPHYRUM; j < III; j++)
        {
            si (q->genus == CONCLAVE_LUX_FENESTRAE)
            {
                f->lux[j] = 3.2f * status->foris.caelum[j] + 0.25f
                    * status->foris.sol[j];
            }
            alioquin
            {
                f->lux[j] = (f32)q->color[j] / 1000.0f * micat;
            }
        }
        claritas        = f->lux[ZEPHYRUM] + f->lux[I] + f->lux[II];
        l.foci_numerus  += claritas > 0.02f ? I : ZEPHYRUM;
    }
    redde l;
}

b32
conclave_in_limine (
    constans Conclave* c,
                  f32  x,
                  f32  z)
{
    redde z > LIMEN_ALTUM && x > 0.0f && x < _f(c->petitio.latitudo);
}

b32
conclave_ad_ostium (
    constans Conclave* c,
                  f32  x,
                  f32  z,
                  f32* i_x,
                  f32* i_z)
{
    f32 magna  = (f32)sqrt((f64)(*i_x * *i_x + *i_z * *i_z));
    f32 semi   = _f(c->petitio.ianua.semi);
    f32 d_x    = _f(c->petitio.ianua.x) - x;
    f32 d_z;
    f32 longa;

    /* extra latus ostii, longe a pariete, aut non foras: libera est */
    si (   magna < 0.1f || z < -PARIETIS_PROPE || *i_z < magna * (*i_x
               * d_x > 0.0f ? VERSUS_OSTIUM : OSTII_FORAS)
        || (f32)fabs((f64)d_x) > semi + PARIETIS_LATE)
    {
        redde FALSUM;
    }
    /* primum ante ostium, deinde recta per id */
    d_z = (f32)fabs((f64)d_x) > OSTII_MEDIUM ? -OSTII_ANTE - z
        : LIMEN_ALTUM + 0.5f - z;
    d_z    = z > -0.25f && d_z < 0.0f ? 0.0f : d_z;
    longa  = (f32)sqrt((f64)(d_x * d_x + d_z * d_z));
    si (longa < 0.001f)
    {
        redde FALSUM;
    }
    *i_x = d_x / longa * magna;
    *i_z = d_z / longa * magna;
    redde VERUM;
}

vacuum
conclave_lusorem_ducere (
    constans Conclave* c,
          MundusLusor* l)
{
    f32 angulus  = l->oculi_gyrus * STEREOMETRIA_PI / 180.0f;
    f32 cosinus  = (f32)cos((f64)angulus);
    f32 sinus    = (f32)sin((f64)angulus);
    f32 x;
    f32 z;

    si (   mundus_lusor_intentum(l, &x, &z)
        && conclave_ad_ostium(c, l->corpus.x, l->corpus.z, &x, &z))
    {
        l->manus_dextrorsum  = x * cosinus + z * sinus;
        l->manus_sursum      = x * sinus - z * cosinus;
    }
}
