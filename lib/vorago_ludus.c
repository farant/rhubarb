/* vorago_ludus.c - vide vorago_ludus.h */

#include "vorago_ludus.h"
#include <math.h>
#include <string.h>

#define PI                3.14159265f
#define DENSITAS_SAXI     2600.0f
#define DENSITAS_LIGNI    650.0f
/* res ante ludum considunt */
#define GRADUS_QUIETIS    MM
#define FORAMEN_OCTETI    16777619u

interior f32
_minor (
    f32 a,
    f32 b)
{
    redde a < b ? a : b;
}

interior b32
_solum_ponere (
    VoragoLudus* l)
{
    CorporaSoliMores solum = corpora_solum_ordinarium();

    /* foramen ab ipso ludo regitur: fines mundi laxiores */
    solum.celeritas_maxima  = 20.0f;
    solum.accretio_maxima   = 6.0f;
    redde corpora_solum_ponere(l->mundus, &solum);
}

interior b32
_rem_addere (
    VoragoLudus* l,
            i32  k)
{
     constans VoragoRes* r     = &l->campus->res[k];
                    b32  saxum = l->campus->formae[r->forma].genus
                        == VORAGO_SAXUM;
        CorporaConvexum convexum;
           CorporaForma forma;
           CorporaSitus situs;
         CorporaMateria materia = corpora_materia_ordinaria();

    si (vorago_rei_solidum(l->campus, k, &convexum)
        != CORPORA_CONVEXUM_BONUM)
    {
        redde FALSUM;
    }
    situs.positio      = stereometria_vector(r->x, 0.0f, r->z);
    situs.versio       = r->versio;
    materia.densitas   = saxum ? DENSITAS_SAXI : DENSITAS_LIGNI;
    materia.volutatio  = l->mores.volutatio;
    forma              = corpora_forma_convexum(&convexum);
    l->corpora[k]     = corpora_addere(l->mundus, CORPORA_MOBILE,
        &situs);
    si (!corpora_formam_addere(l->mundus, l->corpora[k], &forma, NIHIL,
        &materia))
    {
        redde FALSUM;
    }
    l->volumina[k] = corpora_moles(l->mundus, l->corpora[k]).moles
        / materia.densitas;
    redde VERUM;
}

b32
vorago_ludus_creare (
              VoragoLudus* l,
    constans VoragoCampus* campus,
     constans VoragoMores* mores,
                  Piscina* piscina)
{
    CorporaCapacitas capacitas  = corpora_capacitas_ordinaria();
        CorporaMores leges      = corpora_mores_ordinarii();
       CorporaNumeri numeri;
                 i32 k;

    memset(l, ZEPHYRUM, magnitudo(*l));
    l->mores             = mores ? *mores : vorago_mores_ordinarii();
    l->campus            = campus;
    capacitas.corpora    = VORAGO_RES_MAXIMAE;
    capacitas.formae     = VORAGO_RES_MAXIMAE;
    capacitas.convexa    = VORAGO_RES_MAXIMAE;
    capacitas.tactus     = M;
    leges.limes_cadendi  = VORAGO_IMUM;
    leges.gravitas       = stereometria_vector(0.0f, -l->mores.gravitas,
        0.0f);
    l->mundus = corpora_creare(piscina, &capacitas, &leges);
    si (!l->mundus || !_solum_ponere(l))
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
    (vacuum)corpora_restituere(l->mundus, l->initium,
        l->initii_octeti);
    memset(l->devoratae, ZEPHYRUM, magnitudo(l->devoratae));
    l->reliquae  = l->campus->numerus;
    l->volumen   = 0.0f;
    l->x         = 0.0f;
    l->z         = 0.0f;
    l->vx        = 0.0f;
    l->vz        = 0.0f;
    l->radius    = l->mores.radius_initialis;
    l->oculus_x  = 0.0f;
    l->oculus_z  = 0.0f;
    l->oculus_distantia  = l->mores.oculi_distantia
        + l->mores.oculi_distantia_radii * l->radius;
    l->gradus       = ZEPHYRUM;
    l->gradus_ludi  = ZEPHYRUM;
    l->vicit        = FALSUM;
}

f32
vorago_ludus_radius_petitus (
    constans VoragoLudus* l)
{
    f32 r = l->mores.radius_initialis;

    redde (f32)sqrt((f64)(r * r + l->volumen * l->mores.incrementum
        / PI));
}

interior vacuum
_foramen_movere (
                VoragoLudus* l,
    constans VoragoVoluntas* voluntas,
                        f32  limes)
{
    f32 summa      = l->mores.celeritas
        + l->mores.celeritas_radii * l->radius;
    f32 x          = voluntas->x;
    f32 z          = voluntas->z;
    f32 longitudo  = (f32)sqrt((f64)(x * x + z * z));
    f32 passus     = l->mores.acceleratio * VORAGO_DT;
    f32 iter_x;
    f32 iter_z;

    si (longitudo > 1.0f)
    {
        x /= longitudo;
        z /= longitudo;
    }
    iter_x     = x * summa - l->vx;
    iter_z     = z * summa - l->vz;
    longitudo  = (f32)sqrt((f64)(iter_x * iter_x + iter_z * iter_z));
    si (longitudo > passus)
    {
        iter_x *= passus / longitudo;
        iter_z *= passus / longitudo;
    }
    l->vx      += iter_x;
    l->vz      += iter_z;
    l->x       += l->vx * VORAGO_DT;
    l->z       += l->vz * VORAGO_DT;
    longitudo  = (f32)sqrt((f64)(l->x * l->x + l->z * l->z));
    si (longitudo > limes)
    {
        l->x *= limes / longitudo;
        l->z *= limes / longitudo;
    }
}

/* res tota infra solum: devorata est. Redde quot */
interior i32
_devorare (
    VoragoLudus* l)
{
    constans CorporaManubrium* lapsa;
                          i32  numerus = ZEPHYRUM;
                          i32  k;

    per (k = ZEPHYRUM; k < l->campus->numerus; k++)
    {
        constans VoragoRes* r = &l->campus->res[k];

        si (   !l->devoratae[k]
            && corpora_situs(l->mundus, l->corpora[k]).positio.y
               < -l->campus->formae[r->forma].extensio * r->mensura)
        {
            l->devoratae[k]  = VERUM;
            l->volumen       += l->volumina[k];
            l->reliquae--;
            numerus++;
        }
    }
    lapsa = corpora_lapsa(l->mundus, &k);
    dum (k > ZEPHYRUM)
    {
        k--;
        (vacuum)corpora_tollere(l->mundus, lapsa[k]);
    }
    redde numerus;
}

/* quam longe foramen ire possit: ad rem remotissimam */
interior f32
_limes (
    constans VoragoLudus* l)
{
    f32 limes = VORAGO_CAMPI_RADIUS;
    i32 k;

    per (k = ZEPHYRUM; k < l->campus->numerus; k++)
    {
        si (!l->devoratae[k])
        {
            StereometriaVector p = corpora_situs(l->mundus,
                l->corpora[k]).positio;
            f32 d = (f32)sqrt((f64)(p.x * p.x + p.z * p.z)) + 1.0f;

            limes = d > limes ? d : limes;
        }
    }
    redde limes;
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

    _foramen_movere(l, voluntas, _limes(l));
    l->radius += (vorago_ludus_radius_petitus(l) - l->radius)
        * _minor(m->radii_celeritas * VORAGO_DT, 1.0f);
    (vacuum)corpora_foramen_petere(l->mundus, l->x, l->z, l->radius);
    corpora_gradi(l->mundus, opifices);
    numerus = _devorare(l);

    pars         = _minor(m->oculi_celeritas * VORAGO_DT, 1.0f);
    l->oculus_x  += (l->x - l->oculus_x) * pars;
    l->oculus_z  += (l->z - l->oculus_z) * pars;
    l->oculus_distantia += (m->oculi_distantia
        + m->oculi_distantia_radii * l->radius - l->oculus_distantia)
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
        summa = (summa ^ p[k]) * FORAMEN_OCTETI;
    }
    redde summa;
}

i32
vorago_ludus_sigillum (
    constans VoragoLudus* l)
{
    f32 numeri[IX];
    i32 summa = corpora_digestum(l->mundus);

    numeri[ZEPHYRUM]  = l->x;
    numeri[I]         = l->z;
    numeri[II]        = l->vx;
    numeri[III]       = l->vz;
    numeri[IV]        = l->radius;
    numeri[V]         = l->volumen;
    numeri[VI]        = l->oculus_x;
    numeri[VII]       = l->oculus_z;
    numeri[VIII]      = l->oculus_distantia;
    summa             = _miscere(summa, numeri, (i32)magnitudo(numeri));
    summa             = _miscere(summa, &l->gradus, IV);
    summa             = _miscere(summa, &l->gradus_ludi, IV);
    redde _miscere(summa, &l->reliquae, IV);
}
