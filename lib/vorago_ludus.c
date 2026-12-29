/* vorago_ludus.c - vide vorago_ludus.h */

#include "vorago_ludus.h"
#include <math.h>
#include <string.h>

/* res ante ludum considunt */
#define GRADUS_QUIETIS    MM
/* capacitas mundi in sigillo est: noli mutare */
#define CAPACITAS_MINIMA  CXXVIII
#define FACTOR_SIGILLI    16777619u

interior f32
_minor (
    f32 a,
    f32 b)
{
    redde a < b ? a : b;
}

interior i32
_maior (
    i32 a,
    i32 b)
{
    redde a > b ? a : b;
}

interior b32
_rem_addere (
    VoragoLudus* l,
            i32  k)
{
      constans VoragoRes* r = &l->campus->res[k];
    constans VoragoForma* f = &l->campus->formae[r->forma];
         CorporaConvexum  convexum;
            CorporaForma  forma;
            CorporaSitus  situs;
          CorporaMateria  materia = corpora_materia_ordinaria();
                     i32  j;

    situs.positio      = stereometria_vector(r->x, r->y, r->z);
    situs.versio       = r->versio;
    materia.frictio    = f->frictio;
    materia.volutatio  = l->mores.volutatio;
    l->corpora[k]      = corpora_addere(l->mundus, CORPORA_MOBILE,
        &situs);
    per (j = ZEPHYRUM; j < f->partium; j++)
    {
        materia.densitas = f->densitas * f->partes[j].densitas;
        si (   vorago_rei_pars(l->campus, k, j, &convexum, &forma)
               != CORPORA_CONVEXUM_BONUM
            || !corpora_formam_addere(l->mundus, l->corpora[k], &forma,
                NIHIL, &materia))
        {
            redde FALSUM;
        }
    }
    l->cibi[k].corpus    = l->corpora[k];
    l->cibi[k].volumen   = corpora_moles(l->mundus, l->corpora[k]).moles
        / f->densitas;
    l->cibi[k].extensio  = f->extensio * r->mensura;
    redde VERUM;
}

b32
vorago_ludus_creare (
              VoragoLudus* l,
    constans VoragoCampus* campus,
     constans VoragoMores* mores,
                  Piscina* piscina)
{
    CorporaSoliMores solum      = fauces_solum(0.0f);
    CorporaCapacitas capacitas  = corpora_capacitas_ordinaria();
        CorporaMores leges      = corpora_mores_ordinarii();
       CorporaNumeri numeri;
                 i32 partes = ZEPHYRUM;
                 i32 k;

    memset(l, ZEPHYRUM, magnitudo(*l));
    l->mores             = mores ? *mores : campus->mores;
    l->campus            = campus;
    per (k = ZEPHYRUM; k < campus->numerus; k++)
    {
        partes += campus->formae[campus->res[k].forma].partium;
    }
    capacitas.corpora  = _maior(campus->numerus, CAPACITAS_MINIMA);
    k                  = _maior(partes, CAPACITAS_MINIMA);
    capacitas.formae   = k;
    capacitas.convexa  = k;
    capacitas.tactus     = k > CAPACITAS_MINIMA ? k * VIII : M;
    leges.limes_cadendi  = -l->mores.fauces.profunditas;
    leges.gravitas       = stereometria_vector(0.0f, -l->mores.gravitas,
        0.0f);
    l->mundus = corpora_creare(piscina, &capacitas, &leges);
    si (!l->mundus || !corpora_solum_ponere(l->mundus, &solum))
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < campus->numerus; k++)
    {
        si (!_rem_addere(l, k))
        {
            redde FALSUM;
        }
    }
    fac
    {
        corpora_gradi(l->mundus, NIHIL);
        corpora_numeri(l->mundus, &numeri);
    } dum (numeri.vigilantia > ZEPHYRUM
        && numeri.gradus < GRADUS_QUIETIS);
    l->initii_octeti  = corpora_status_magnitudo(l->mundus);
    l->initium        = piscina_allocare_ordinatum(piscina,
        l->initii_octeti, VIII);
    si (   !l->initium
        || !corpora_servare(l->mundus, l->initium, l->initii_octeti))
    {
        redde FALSUM;
    }
    vorago_ludus_incipere(l);
    redde VERUM;
}

vacuum
vorago_ludus_incipere (
    VoragoLudus* l)
{
    i32 k;

    (vacuum)corpora_restituere(l->mundus, l->initium,
        l->initii_octeti);
    per (k = ZEPHYRUM; k < l->campus->numerus; k++)
    {
        l->cibi[k].devoratus = FALSUM;
    }
    l->reliquae  = l->campus->numerus;
    vorago_grex_incipere(&l->grex, l->campus);
    fauces_incipere(&l->fauces, &l->mores.fauces, 0.0f,
        l->campus->foramen_x, l->campus->foramen_z);
    fauces_aperire(&l->fauces);
    l->fauces.radius  = l->mores.fauces.radius_initialis;
    l->oculus_x       = l->fauces.x;
    l->oculus_z       = l->fauces.z;
    l->oculus_distantia  = l->mores.oculi_distantia
        + l->mores.oculi_distantia_radii * l->fauces.radius;
    l->gradus       = ZEPHYRUM;
    l->gradus_ludi  = ZEPHYRUM;
    l->vicit        = FALSUM;
}

/* quam longe foramen ire possit: ad rem remotissimam */
interior f32
_limes (
    constans VoragoLudus* l)
{
    f32 limes = l->campus->radius;
    i32 k;

    per (k = ZEPHYRUM; k < l->campus->numerus; k++)
    {
        si (!l->cibi[k].devoratus)
        {
            StereometriaVector p = corpora_situs(l->mundus,
                l->corpora[k]).positio;
            f32 d = (f32)sqrt((f64)(p.x * p.x + p.z * p.z)) + 1.0f;

            limes = d > limes ? d : limes;
        }
    }
    redde limes;
}

/* @distantia: foraminis ante hunc gradum. Re devorata limes redit, sed
 * foramen foris non rapitur: tantum longius ire non potest */
interior vacuum
_in_campo_retinere (
    VoragoLudus* l,
            f32  distantia)
{
    f32 limes      = _limes(l);
    f32 longitudo  = (f32)sqrt((f64)(l->fauces.x * l->fauces.x
        + l->fauces.z * l->fauces.z));

    limes = distantia > limes ? distantia : limes;
    si (longitudo > limes)
    {
        l->fauces.x *= limes / longitudo;
        l->fauces.z *= limes / longitudo;
    }
}

i32
vorago_ludus_gradi (
                VoragoLudus* l,
    constans VoragoVoluntas* voluntas,
                   Opifices* opifices)
{
    constans VoragoMores* m = &l->mores;
                     i32  numerus;
                     f32  pars;
                     f32  distantia;

    distantia = (f32)sqrt((f64)(l->fauces.x * l->fauces.x
        + l->fauces.z * l->fauces.z));
    fauces_ducere(&l->fauces, voluntas->x, voluntas->z, VORAGO_DT);
    _in_campo_retinere(l, distantia);
    (vacuum)fauces_petere(&l->fauces, l->mundus, VORAGO_DT);
    vorago_grex_gradi(&l->grex, l->campus, l->mundus, l->corpora,
        l->cibi, &l->fauces, VORAGO_DT);
    corpora_gradi(l->mundus, opifices);
    numerus = fauces_devorare(&l->fauces, l->mundus, l->cibi,
        l->campus->numerus, NIHIL);
    l->reliquae -= numerus;

    pars         = _minor(m->oculi_celeritas * VORAGO_DT, 1.0f);
    l->oculus_x  += (l->fauces.x - l->oculus_x) * pars;
    l->oculus_z  += (l->fauces.z - l->oculus_z) * pars;
    l->oculus_distantia += (m->oculi_distantia
        + m->oculi_distantia_radii * l->fauces.radius
        - l->oculus_distantia)
        * _minor(m->oculi_recessus * VORAGO_DT, 1.0f);
    l->gradus++;
    si (   !l->vicit && (l->gradus_ludi > ZEPHYRUM
        || voluntas->x != 0.0f || voluntas->z != 0.0f))
    {
        l->gradus_ludi++;
    }
    l->vicit = l->reliquae == ZEPHYRUM;
    redde numerus;
}

StereometriaVector
vorago_ludus_rei_locus (
    constans VoragoLudus* l,
                     i32  k)
{
    constans VoragoRes* r = &l->campus->res[k];
          CorporaSitus  s = corpora_situs(l->mundus, l->corpora[k]);

    redde stereometria_addere(s.positio, stereometria_quaternio_vertere(
        s.versio, stereometria_scalare(
        l->campus->formae[r->forma].medium, r->mensura)));
}

interior i32
_miscere (
                i32  summa,
    constans vacuum* datum,
                i32  octeti)
{
    constans i8* p = (constans i8*)datum;
            i32  k;

    per (k = ZEPHYRUM; k < octeti; k++)
    {
        summa = (summa ^ p[k]) * FACTOR_SIGILLI;
    }
    redde summa;
}

i32
vorago_ludus_sigillum (
    constans VoragoLudus* l)
{
    f32 numeri[IX];
    i32 summa = corpora_digestum(l->mundus);

    numeri[ZEPHYRUM]  = l->fauces.x;
    numeri[I]         = l->fauces.z;
    numeri[II]        = l->fauces.vx;
    numeri[III]       = l->fauces.vz;
    numeri[IV]        = l->fauces.radius;
    numeri[V]         = l->fauces.volumen;
    numeri[VI]        = l->oculus_x;
    numeri[VII]       = l->oculus_z;
    numeri[VIII]      = l->oculus_distantia;
    summa             = _miscere(summa, numeri, (i32)magnitudo(numeri));
    si (l->grex.numerus > ZEPHYRUM)
    {
        summa = _miscere(summa, l->grex.oves, l->grex.numerus
            * (i32)magnitudo(VoragoOvis));
        summa = _miscere(summa, &l->grex.sors, (i32)magnitudo(Sors));
    }
    summa             = _miscere(summa, &l->gradus, IV);
    summa             = _miscere(summa, &l->gradus_ludi, IV);
    redde _miscere(summa, &l->reliquae, IV);
}
