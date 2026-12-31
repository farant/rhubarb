/* fauces.c - vide fauces.h */

#include "fauces.h"
#include <math.h>
#include <string.h>

#define PI                  3.14159265f
/* fines mundi laxiores quam mores ludorum: fauces ipsae regunt */
#define SOLI_CELERITAS      20.0f
#define SOLI_ACCRETIO       6.0f
/* angustius statim clauditur */
#define RADIUS_CLAUSUS      0.05f
/* cibus haerens clausuram non diutius differt */
#define MORAE_MAXIMAE       CXX
#define DENSITAS_PERSONAE   1000.0f

interior f32
_minor (
    f32 a,
    f32 b)
{
    redde a < b ? a : b;
}

FaucesMores
fauces_mores_ordinarii (vacuum)
{
    FaucesMores m;

    m.radius_initialis  = 0.5f;
    m.incrementum       = 0.5f;
    m.radii_celeritas   = 3.0f;
    m.celeritas         = 4.0f;
    m.celeritas_radii   = 0.8f;
    m.acceleratio       = 28.0f;
    m.profunditas       = 30.0f;
    redde m;
}

CorporaSoliMores
fauces_solum (
    f32 altitudo)
{
    CorporaSoliMores s = corpora_solum_ordinarium();

    s.solum.altitudo    = altitudo;
    s.celeritas_maxima  = SOLI_CELERITAS;
    s.accretio_maxima   = SOLI_ACCRETIO;
    redde s;
}

vacuum
fauces_incipere (
                  Fauces* f,
    constans FaucesMores* mores,
                     f32  altitudo,
                     f32  x,
                     f32  z)
{
    FaucesMores m = mores ? *mores : fauces_mores_ordinarii();

    memset(f, ZEPHYRUM, magnitudo(*f));
    f->mores     = m;
    f->altitudo  = altitudo;
    f->x         = x;
    f->z         = z;
}

vacuum
fauces_aperire (
    Fauces* f)
{
    f->apertae  = VERUM;
    f->morae    = ZEPHYRUM;
}

vacuum
fauces_claudere (
    Fauces* f)
{
    f->apertae = FALSUM;
}

b32
fauces_clausae (
    constans Fauces* f)
{
    redde !f->apertae && !(f->radius > 0.0f);
}

f32
fauces_radius_petitus (
    constans Fauces* f)
{
    f32 r = f->mores.radius_initialis;

    redde (f32)sqrt((f64)(r * r + f->volumen * f->mores.incrementum
        / PI));
}

vacuum
fauces_ducere (
    Fauces* f,
       f32  x,
       f32  z,
       f32  dt)
{
    f32 summa      = f->mores.celeritas
        + f->mores.celeritas_radii * f->radius;
    f32 longitudo  = (f32)sqrt((f64)(x * x + z * z));
    f32 passus     = f->mores.acceleratio * dt;
    f32 iter_x;
    f32 iter_z;

    si (longitudo > 1.0f)
    {
        x /= longitudo;
        z /= longitudo;
    }
    iter_x     = x * summa - f->vx;
    iter_z     = z * summa - f->vz;
    longitudo  = (f32)sqrt((f64)(iter_x * iter_x + iter_z * iter_z));
    si (longitudo > passus)
    {
        iter_x *= passus / longitudo;
        iter_z *= passus / longitudo;
    }
    f->vx  += iter_x;
    f->vz  += iter_z;
    f->x   += f->vx * dt;
    f->z   += f->vz * dt;
}

b32
fauces_petere (
           Fauces* f,
    CorporaMundus* mundus,
              f32  dt)
{
    f32 pars = _minor(f->mores.radii_celeritas * dt, 1.0f);

    si (f->apertae)
    {
        f->radius += (fauces_radius_petitus(f) - f->radius) * pars;
    }
    alioquin si (f->plenae && f->morae < MORAE_MAXIMAE)
    {
        f->morae++;
    }
    alioquin
    {
        f->radius -= f->radius * pars;
        si (f->radius < RADIUS_CLAUSUS)
        {
            f->radius = 0.0f;
        }
    }
    redde corpora_foramen_petere(mundus, f->x, f->z, f->radius);
}

i32
fauces_devorare (
           Fauces* f,
    CorporaMundus* mundus,
      FaucesCibus* cibi,
              i32  numerus,
              i32* devorati)
{
    f32 fundus  = fauces_clausae(f) ? 0.0f : f->mores.profunditas;
    i32 quot    = ZEPHYRUM;
    i32 k;

    f->plenae = FALSUM;
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        FaucesCibus* c = &cibi[k];
                f32  y;

        si (!corpora_vivit(mundus, c->corpus))
        {
            perge;
        }
        y = corpora_situs(mundus, c->corpus).positio.y;
        si (!c->devoratus && y < f->altitudo - c->extensio)
        {
            c->devoratus  = VERUM;
            f->volumen    += c->volumen;
            si (devorati)
            {
                devorati[quot] = k;
            }
            quot++;
        }
        si (c->devoratus)
        {
            /* ora quae clauditur devoratum sursum pellere potest: quod
             * redire vult, tollitur dum totum infra est */
            si (   y < f->altitudo - fundus
                || y >= f->altitudo - c->extensio)
            {
                (vacuum)corpora_tollere(mundus, c->corpus);
            }
        }
        alioquin si (y < f->altitudo - 0.1f * c->extensio)
        {
            f->plenae = VERUM;
        }
    }
    redde quot;
}

b32
fauces_solum_deest (
       constans Fauces* f,
    StereometriaVector  pedes,
                   f32  radius)
{
    f32 x = pedes.x - f->x;
    f32 z = pedes.z - f->z;

    /* centrum sub pedibus iudicat: ora capsulam aliter fert */
    redde f->radius > radius && pedes.y < f->altitudo + 0.1f
        && x * x + z * z < f->radius * f->radius;
}

CorporaManubrium
fauces_personam_tradere (
         CorporaMundus* mundus,
    StereometriaVector  pedes,
    StereometriaVector  velocitas,
                   f32  radius,
                   f32  altitudo,
           FaucesCibus* cibus)
{
    CorporaManubrium corpus;
        CorporaForma forma;
        CorporaSitus situs;
      CorporaMateria materia = corpora_materia_ordinaria();

    situs.positio     = pedes;
    situs.versio      = stereometria_quaternio_identitas();
    materia.densitas  = DENSITAS_PERSONAE;
    forma             = corpora_forma_capsula(
        stereometria_vector(0.0f, radius, 0.0f),
        stereometria_vector(0.0f, altitudo > 2.0f * radius
        ? altitudo - radius : radius, 0.0f), radius);
    corpus = corpora_addere(mundus, CORPORA_MOBILE, &situs);
    si (!corpora_formam_addere(mundus, corpus, &forma, NIHIL, &materia))
    {
        (vacuum)corpora_tollere(mundus, corpus);
        memset(&corpus, ZEPHYRUM, magnitudo(corpus));
        redde corpus;
    }
    (vacuum)corpora_velocitatem_ponere(mundus, corpus, velocitas,
        stereometria_vector(0.0f, 0.0f, 0.0f));
    si (cibus)
    {
        cibus->corpus    = corpus;
        cibus->extensio  = altitudo;
        cibus->volumen    = corpora_moles(mundus, corpus).moles
            / DENSITAS_PERSONAE;
        cibus->devoratus  = FALSUM;
    }
    redde corpus;
}
