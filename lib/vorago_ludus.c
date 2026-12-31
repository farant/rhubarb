/* vorago_ludus.c - vide vorago_ludus.h */

#include "vorago_ludus.h"
#include <math.h>
#include <string.h>

/* res ante ludum considunt */
#define GRADUS_QUIETIS    MM
/* capacitas mundi in sigillo est: noli mutare */
#define CAPACITAS_MINIMA  CXXVIII
#define FACTOR_SIGILLI    16777619u
/* iactus: metra, gradus */
#define IACTUS_LONGISSIMUS  11.0f
#define IACTUS_CAECUS       5.0f     /* si nihil altum prope viam */
#define ALTA                0.9f     /* medium rei quae petitur */
#define COSINUS_VIAE        0.75f    /* via circiter XLI gradibus */
#define IACTUS_ALTITUDO     0.05f
#define IACTUS_ROTATIO      0.6f
#define IACTUS_MORAE        XX
/* quod in ore haeret: gradus, metra, metra per secundam */
#define HAERENS_MAXIMA      CCXL
#define HAERENS_ALTITUDO    0.1f
#define HIATUS_MAXIMUS      0.6f
#define HIATUS_CELERITAS    0.25f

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
                      i32  k,
    constans CorporaSitus* situs,
     CorporaCorporisGenus  genus)
{
      constans VoragoRes* r = &l->campus->res[k];
    constans VoragoForma* f = &l->campus->formae[r->forma];
         CorporaConvexum  convexum;
            CorporaForma  forma;
          CorporaMateria  materia = corpora_materia_ordinaria();
                     i32  j;

    materia.frictio    = f->frictio;
    materia.volutatio  = l->mores.volutatio;
    l->corpora[k]      = corpora_addere(l->mundus, genus, situs);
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
    l->mores   = mores ? *mores : campus->mores;
    l->campus  = campus;
    per (k = ZEPHYRUM; k < campus->numerus; k++)
    {
        partes += campus->formae[campus->res[k].forma].partium;
    }
    capacitas.corpora    = _maior(campus->numerus, CAPACITAS_MINIMA);
    k                    = _maior(partes, CAPACITAS_MINIMA);
    capacitas.formae     = k;
    capacitas.convexa    = k;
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
         constans VoragoRes* r = &campus->res[k];
               CorporaSitus  situs;

        situs.positio  = stereometria_vector(r->x, r->y, r->z);
        situs.versio   = r->versio;
        si (!_rem_addere(l, k, &situs, r->murus ? CORPORA_FIXUM
            : CORPORA_MOBILE))
        {
            redde FALSUM;
        }
        l->initiales[k] = l->corpora[k];
    }
    per (k = ZEPHYRUM; k < campus->murorum; k++)
    {
        l->muri[k] = vorago_muri_statum_creare(&campus->muri[k],
            piscina);
        si (!l->muri[k])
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

/* corpus FIXUM molem non habet */
interior f32
_volumen_lapidis (
    constans VoragoLudus* l,
                     i32  k)
{
    CorporaConvexum convexum;
       CorporaForma forma;
       CorporaMoles moles;

    si (   vorago_rei_pars(l->campus, k, ZEPHYRUM, &convexum, &forma)
           != CORPORA_CONVEXUM_BONUM
        || !corpora_moles_formae(&forma, 1.0f, &moles))
    {
        redde 0.0f;
    }
    redde moles.moles * l->campus->muri[l->campus->res[k].murus - I]
        .praecepta.incrementum;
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
        l->corpora[k]         = l->initiales[k];
        l->cibi[k].corpus     = l->corpora[k];
        l->cibi[k].devoratus  = FALSUM;
        l->stantes[k]         = l->campus->res[k].murus > ZEPHYRUM;
        l->cibi[k].volumen = l->stantes[k] ? _volumen_lapidis(l, k)
            : corpora_moles(l->mundus, l->corpora[k]).moles
                / l->campus->formae[l->campus->res[k].forma].densitas;
    }
    per (k = ZEPHYRUM; k < l->campus->murorum; k++)
    {
        vorago_muri_statum_integrare(&l->campus->muri[k], l->muri[k]);
    }
    l->labentes = ZEPHYRUM;
    memset(l->haerentes, ZEPHYRUM, magnitudo(l->haerentes));
    l->hiatus        = 0.0f;
    l->ultima        = ZEPHYRUM;
    l->iactus_morae  = ZEPHYRUM;
    l->iactus_x      = 0.0f;
    l->iactus_z      = -1.0f;
    l->reliquae      = l->campus->numerus;
    l->ordinis       = ZEPHYRUM;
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

/* res eadem diu super foramine pendet? Latior foramine tantum si iam
 * infra solum est (arbor in coma haerens). Quae in alia re alte stat
 * non numeratur: cum ea cadet */
interior b32
_haeretne (
    VoragoLudus* l)
{
    f32 r       = l->fauces.radius;
    b32 haeret  = FALSUM;
    i32 k;

    per (k = ZEPHYRUM; k < l->campus->numerus; k++)
    {
                       f32 ambitus = vorago_rei_ambitus(l->campus, k);
        StereometriaVector p;

        si (l->cibi[k].devoratus || l->stantes[k])
        {
            l->haerentes[k] = ZEPHYRUM;
            perge;
        }
        p    = vorago_ludus_rei_locus(l, k);
        p.x  -= l->fauces.x;
        p.z  -= l->fauces.z;
        l->haerentes[k] = p.x * p.x + p.z * p.z < r * r
            && (p.y < 0.0f || (ambitus <= r
            && p.y < ambitus + HAERENS_ALTITUDO))
            ? l->haerentes[k] + I : ZEPHYRUM;
        haeret = haeret || l->haerentes[k] > HAERENS_MAXIMA;
    }
    redde haeret;
}

interior vacuum
_hiatum_curare (
    VoragoLudus* l)
{
    f32 basis   = l->mores.fauces.radius_initialis;
    f32 passus  = HIATUS_CELERITAS * VORAGO_DT;
    f32 petitus;

    si (_haeretne(l))
    {
        l->hiatus = _minor(l->hiatus + passus, HIATUS_MAXIMUS);
    }
    alioquin si (l->hiatus > 0.0f)
    {
        l->hiatus = l->hiatus > passus ? l->hiatus - passus : 0.0f;
    }
    alioquin
    {
        redde;
    }
    l->fauces.mores.radius_initialis = basis;
    si (l->hiatus > 0.0f)
    {
        petitus = fauces_radius_petitus(&l->fauces);
        l->fauces.mores.radius_initialis = (f32)sqrt((f64)(basis
            * basis + l->hiatus * (2.0f * petitus + l->hiatus)));
    }
}

/* celeritas iactus: res alta proxima circa viam recte et celeriter
 * petitur, ut deiciatur; si nulla est, alte in viam ipsam */
interior StereometriaVector
_celeritas_iactus (
    constans VoragoLudus* l)
{
    f32 minima    = IACTUS_LONGISSIMUS * IACTUS_LONGISSIMUS;
    f32 altitudo  = 0.0f;
    f32 g         = l->mores.gravitas;
    f32 x         = l->iactus_x * IACTUS_CAECUS;
    f32 z         = l->iactus_z * IACTUS_CAECUS;
    b32 petitur   = FALSUM;
    f32 tempus;
    f32 sursum;
    i32 k;

    per (k = ZEPHYRUM; k < l->campus->numerus; k++)
    {
        StereometriaVector p;
                       f32 d;
                       f32 recta;

        si (l->cibi[k].devoratus)
        {
            perge;
        }
        p      = vorago_ludus_rei_locus(l, k);
        p.x    -= l->fauces.x;
        p.z    -= l->fauces.z;
        d      = p.x * p.x + p.z * p.z;
        recta  = p.x * l->iactus_x + p.z * l->iactus_z;
        si (   p.y < ALTA || d >= minima || recta <= 0.0f
            || recta * recta < COSINUS_VIAE * COSINUS_VIAE * d)
        {
            perge;
        }
        minima    = d;
        altitudo  = p.y;
        x         = p.x;
        z         = p.z;
        petitur   = VERUM;
    }
    sursum = l->mores.iactus;
    tempus = 2.0f * sursum / g;
    si (petitur)
    {
        tempus = (f32)sqrt((f64)minima) / l->mores.iactus_maximus;
        tempus = tempus > 0.1f ? tempus : 0.1f;
        sursum = altitudo / tempus + 0.5f * g * tempus;
        sursum = sursum < l->mores.iactus ? sursum : l->mores.iactus;
    }
    redde stereometria_vector(x / tempus, sursum, z / tempus);
}

interior vacuum
_ex_ordine_tollere (
    VoragoLudus* l,
            i32  res)
{
    i32 manent = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < l->ordinis; k++)
    {
        si (l->ordo[k] != res)
        {
            l->ordo[manent] = l->ordo[k];
            manent++;
        }
    }
    l->ordinis = manent;
}

interior vacuum
_iactum_curare (
                VoragoLudus* l,
    constans VoragoVoluntas* voluntas)
{
          CorporaSitus situs;
    StereometriaVector v;
                   f32 longitudo;
                   i32 k;

    si (l->mores.iactus <= 0.0f)
    {
        redde;
    }
    l->iactus_morae -= l->iactus_morae > ZEPHYRUM ? I : ZEPHYRUM;
    longitudo = (f32)sqrt((f64)(voluntas->x * voluntas->x
        + voluntas->z * voluntas->z));
    si (longitudo > 0.2f)
    {
        l->iactus_x = voluntas->x / longitudo;
        l->iactus_z = voluntas->z / longitudo;
    }
    si (   !voluntas->iacit || l->vicit || l->ultima == ZEPHYRUM
        || l->iactus_morae > ZEPHYRUM)
    {
        redde;
    }
    k = l->ultima - I;
    v = _celeritas_iactus(l);
    (vacuum)corpora_tollere(l->mundus, l->corpora[k]);
    situs.positio  = stereometria_vector(l->fauces.x, IACTUS_ALTITUDO,
        l->fauces.z);
    situs.versio  = l->campus->res[k].versio;
    l->ultima     = ZEPHYRUM;
    si (!_rem_addere(l, k, &situs, CORPORA_MOBILE))
    {
        /* locus in mundo idem est quem modo tenuit: non accidit; res
         * devorata manet */
        redde;
    }
    (vacuum)corpora_velocitatem_ponere(l->mundus, l->corpora[k], v,
        stereometria_vector(v.z * IACTUS_ROTATIO, 0.0f,
        -v.x * IACTUS_ROTATIO));
    l->cibi[k].devoratus  = FALSUM;
    l->cibi[k].volumen    = 0.0f;
    l->iactus_morae       = IACTUS_MORAE;
    l->reliquae++;
    _ex_ordine_tollere(l, k);
}

/* foramen ubi nunc est fundamenta tollit; lapides labentes ab imo
 * solvuntur */
interior vacuum
_muros_subruere (
    VoragoLudus* l)
{
    constans VoragoCampus* c      = l->campus;
           CorporaForamen  f;
                      i32  laxati = ZEPHYRUM;
                      i32  j;
                      i32  k;

    si (c->murorum == ZEPHYRUM)
    {
        redde;
    }
    f = corpora_foramen(l->mundus);
    per (j = ZEPHYRUM; j < c->murorum; j++)
    {
        constans VoragoMurus* m = &c->muri[j];

        si (vorago_murum_subruere(m, l->muri[j], f.x, f.z, f.radius)
            > ZEPHYRUM)
        {
            l->labentes = VERUM;
        }
    }
    si (!l->labentes)
    {
        redde;
    }
    per (j = ZEPHYRUM; j < c->murorum; j++)
    {
        constans VoragoMurus* m = &c->muri[j];

        per (k = m->prima; k < m->prima + m->numerus; k++)
        {
            CorporaSitus situs;

            si (   !l->stantes[k] || l->muri[j]->status[
                   c->res[k].cellula] != MURI_LAPSA)
            {
                perge;
            }
            si (laxati == VORAGO_LAXATI)
            {
                redde;
            }
            situs = corpora_situs(l->mundus, l->corpora[k]);
            (vacuum)corpora_tollere(l->mundus, l->corpora[k]);
            /* locus idem modo vacuus est */
            (vacuum)_rem_addere(l, k, &situs, CORPORA_MOBILE);
            l->stantes[k] = FALSUM;
            laxati++;
        }
    }
    l->labentes = FALSUM;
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
                     i32  devorati[VORAGO_RES_MAXIMAE];
                     f32  distantia;

    distantia = (f32)sqrt((f64)(l->fauces.x * l->fauces.x
        + l->fauces.z * l->fauces.z));
    _iactum_curare(l, voluntas);
    fauces_ducere(&l->fauces, voluntas->x, voluntas->z, VORAGO_DT);
    _in_campo_retinere(l, distantia);
    _hiatum_curare(l);
    (vacuum)fauces_petere(&l->fauces, l->mundus, VORAGO_DT);
    vorago_grex_gradi(&l->grex, l->campus, l->mundus, l->corpora,
        l->cibi, &l->fauces, VORAGO_DT);
    _muros_subruere(l);
    corpora_gradi(l->mundus, opifices);
    numerus = fauces_devorare(&l->fauces, l->mundus, l->cibi,
        l->campus->numerus, devorati);
    si (numerus > ZEPHYRUM)
    {
        l->ultima = devorati[numerus - I] + I;
        memcpy(&l->ordo[l->ordinis], devorati, numerus
            * magnitudo(i32));
        l->ordinis += numerus;
    }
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
    i32 k;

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
    per (k = ZEPHYRUM; k < l->campus->murorum; k++)
    {
        summa ^= muri_digestum(l->muri[k]);
        summa *= FACTOR_SIGILLI;
    }
    si (l->grex.numerus > ZEPHYRUM)
    {
        summa = _miscere(summa, l->grex.oves, l->grex.numerus
            * (i32)magnitudo(VoragoOvis));
        summa = _miscere(summa, &l->grex.sors, (i32)magnitudo(Sors));
    }
    si (l->hiatus > 0.0f)
    {
        summa = _miscere(summa, &l->hiatus, IV);
        summa = _miscere(summa, l->haerentes, l->campus->numerus
            * (i32)magnitudo(i32));
    }
    si (l->mores.iactus > 0.0f)
    {
        summa = _miscere(summa, &l->ultima, IV);
        summa = _miscere(summa, &l->iactus_morae, IV);
        summa = _miscere(summa, &l->iactus_x, IV);
        summa = _miscere(summa, &l->iactus_z, IV);
    }
    summa = _miscere(summa, &l->gradus, IV);
    summa = _miscere(summa, &l->gradus_ludi, IV);
    redde _miscere(summa, &l->reliquae, IV);
}
