/* vorago_mensurae.c - vide vorago_mensurae.h */

#include "vorago_mensurae.h"
#include "fauces.h"
#include "mathematica.h"
#include <math.h>
#include <string.h>

/* directiones per spiram aequaliter sparsae, et tres axes */
#define SPIRAE       CCLVI
#define AUREUS       2.39996322972865332
/* gradus quibus centrum circuli ad punctum remotissimum it */
#define CENTRI       CC
/* res altius posita quam haec non in solo stat */
#define SOLUM        0.02f

nomen structura {
    f32 x;
    f32 z;
    f32 radius;
} Umbra;

/* radius circuli minimi circa umbras: a parte maiore */
interior f32
_circulus (
    constans Umbra* u,
               i32  numerus)
{
    f32 x        = u[ZEPHYRUM].x;
    f32 z        = u[ZEPHYRUM].z;
    f32 optimus  = 1.0e30f;
    i32 k;
    i32 j;

    per (k = I; k <= CENTRI; k++)
    {
        f32 maximus     = -1.0f;
        i32 longissima  = ZEPHYRUM;

        per (j = ZEPHYRUM; j < numerus; j++)
        {
            f32 procul_x = u[j].x - x;
            f32 procul_z = u[j].z - z;
            f32 d = (f32)sqrt((f64)(procul_x * procul_x
                + procul_z * procul_z)) + u[j].radius;

            si (d > maximus)
            {
                maximus     = d;
                longissima  = j;
            }
        }
        optimus  = maximus < optimus ? maximus : optimus;
        x        += (u[longissima].x - x) / (f32)(k + I);
        z        += (u[longissima].z - z) / (f32)(k + I);
    }
    redde optimus;
}

interior f32
_umbra (
    constans VoragoForma* f,
      StereometriaVector  deorsum)
{
                 Umbra umbrae[COMPAGES_PARTES_MAXIMAE
                     * CORPORA_ANGULI_MAXIMI];
    StereometriaVector u = stereometria_normalizare(stereometria_crux(
        deorsum, deorsum.y * deorsum.y > 0.5f
        ? stereometria_vector(1.0f, 0.0f, 0.0f)
        : stereometria_vector(0.0f, 1.0f, 0.0f)));
    StereometriaVector w = stereometria_crux(deorsum, u);
                   i32 n = ZEPHYRUM;
                   i32 k;
                   i32 j;

    per (k = ZEPHYRUM; k < f->partium; k++)
    {
        constans CompagesPars* p = &f->partes[k];

        per (j = ZEPHYRUM; j < p->numerus; j++)
        {
            umbrae[n].x       = stereometria_productum(p->puncta[j], u);
            umbrae[n].z       = stereometria_productum(p->puncta[j], w);
            umbrae[n].radius  = p->radius;
            n++;
        }
    }
    redde _circulus(umbrae, n);
}

vacuum
vorago_formam_metiri (
    constans VoragoForma* f,
           VoragoMensura* m)
{
    i32 k;

    m->minimum   = 1.0e30f;
    m->certum    = 0.0f;
    m->directio  = stereometria_vector(0.0f, -1.0f, 0.0f);
    per (k = ZEPHYRUM; k < SPIRAE + III; k++)
    {
        StereometriaVector d = stereometria_vector(k == I ? 1.0f : 0.0f,
            k == ZEPHYRUM ? -1.0f : 0.0f, k == II ? 1.0f : 0.0f);
        f32 umbra;

        si (k >= III)
        {
            /* hemisphaera sufficit: umbra contraria eadem est */
            f64 y = -1.0 + ((f64)(k - III) + 0.5) / (f64)SPIRAE;
            f64 r = sqrt(1.0 - y * y);
            f64 sinus;
            f64 cosinus;

            mathematica_sinus_cosinus(AUREUS * (f64)k, &sinus,
                &cosinus);
            d = stereometria_vector((f32)(r * cosinus), (f32)y,
                (f32)(r * sinus));
        }
        umbra      = _umbra(f, d);
        m->certum  = umbra > m->certum ? umbra : m->certum;
        si (umbra < m->minimum)
        {
            m->minimum   = umbra;
            m->directio  = d;
        }
    }
}

f32
vorago_rei_certum (
    constans VoragoCampus* campus,
                      i32  res)
{
    VoragoMensura m;

    vorago_formam_metiri(&campus->formae[campus->res[res].forma], &m);
    redde m.certum * campus->res[res].mensura;
}

b32
vorago_res_insistit (
    constans VoragoCampus* campus,
                      i32  super,
                      i32  infra)
{
    constans VoragoRes* a = &campus->res[super];
    constans VoragoRes* b = &campus->res[infra];
                   f32  x = a->x - b->x;
                   f32  z = a->z - b->z;
                   f32  s = vorago_rei_latitudo(campus, super)
                       + vorago_rei_latitudo(campus, infra);

    redde a->y > SOLUM && b->y < a->y && x * x + z * z < s * s;
}

interior b32
_libera (
      constans VoragoCampus* campus,
    constans VoragoIudicium* iudicium,
               constans b32* devorata,
                        i32  res)
{
    i32 k;

    per (k = ZEPHYRUM; k < campus->numerus; k++)
    {
        si (!devorata[k] && vorago_res_insistit(campus, res, k))
        {
            redde FALSUM;
        }
    }
    redde iudicium->numerus < campus->numerus;
}

/* foramen quod murum totum solvit et lapidem quemque eius capit */
interior f32
_murus_certum (
    constans VoragoCampus* c,
                      i32  murus,
             constans f32* certa)
{
    constans VoragoMurus* m       = &c->muri[murus];
                     f32  certum  = vorago_muri_minimum(m);
                     i32  k;

    per (k = m->prima; k < m->prima + m->numerus; k++)
    {
        f32 lapidis = certa[c->res[k].forma];

        certum = lapidis > certum ? lapidis : certum;
    }
    redde certum;
}

vacuum
vorago_campum_iudicare (
    constans VoragoLudus* ludus,
          VoragoIudicium* v)
{
    constans VoragoCampus* c       = ludus->campus;
                   Fauces  fauces  = ludus->fauces;
            VoragoMensura  m;
                      f32  certa[VORAGO_FORMAE_MAXIMAE];
                      b32  devorata[VORAGO_RES_MAXIMAE];
                      i32  numerus;
                      i32  k;

    memset(v, ZEPHYRUM, magnitudo(*v));
    memset(devorata, ZEPHYRUM, magnitudo(devorata));
    per (k = ZEPHYRUM; k < c->formarum; k++)
    {
        vorago_formam_metiri(&c->formae[k], &m);
        certa[k] = m.certum;
    }
    v->artissima    = 1.0e30f;
    fauces.volumen  = 0.0f;
    per (;;)
    {
        f32 radius   = fauces_radius_petitus(&fauces);
        f32 minimum  = 1.0e30f;
        i32 minima   = c->numerus;

        per (k = ZEPHYRUM; k < c->numerus; k++)
        {
            f32 certum;

            /* lapides infra, murus quisque simul */
            si (c->res[k].murus > ZEPHYRUM)
            {
                perge;
            }
            certum = certa[c->res[k].forma] * c->res[k].mensura;

            si (   !devorata[k] && certum < minimum
                && _libera(c, v, devorata, k))
            {
                minimum  = certum;
                minima   = k;
            }
        }
        per (k = ZEPHYRUM; k < c->murorum; k++)
        {
            f32 certum = _murus_certum(c, k, certa);

            si (!devorata[c->muri[k].prima] && certum < minimum)
            {
                minimum  = certum;
                minima   = c->muri[k].prima;
            }
        }
        si (minima == c->numerus)
        {
            frange;
        }
        si (radius / minimum < v->artissima)
        {
            v->artissima      = radius / minimum;
            v->artissima_res  = minima;
        }
        si (radius < minimum * VORAGO_LAXITAS)
        {
            frange;
        }
        numerus = c->res[minima].murus > ZEPHYRUM
            ? c->muri[c->res[minima].murus - I].numerus : I;
        per (k = minima; k < minima + numerus; k++)
        {
            devorata[k]            = VERUM;
            fauces.volumen         += ludus->cibi[k].volumen;
            v->ordo[v->numerus++]  = k;
        }
    }
    v->radius_finis  = fauces_radius_petitus(&fauces);
    v->semper        = v->numerus == c->numerus;
}
