/* viatores.c - vide viatores.h */
#include "viatores.h"
#include "sors.h"
#include <math.h>
#include <string.h>

#define INFINITUM      1.0e9f
#define SERIES         0x76696174u
#define DISTANTIAE     600.0f     /* propiores non ultra praeferuntur */
#define MANE_MAXIMUM   1.0f       /* hora: non omnes simul surgunt */
#define FINIUM_MAXIMI  ORBIS_VIARUM_FINES


/* ==================================================
 * Itinera
 * ================================================== */

interior b32
_viam_licet (
    constans OrbisVia* w)
{
    redde w->genus > (i32)ORBIS_VIA_SEMITA;
}

/* distantiae omnium biviorum a @meta; pauca bivia sunt, ergo laxatio */
interior vacuum
_distantias_computare (
    constans OrbisViae* o,
          constans f32* longitudines,
                   s32  meta,
                   f32* d)
{
    b32 mutata = VERUM;
    s32 k;

    per (k = ZEPHYRUM; k < o->biviorum; k++)
    {
        d[k] = k == meta ? 0.0f : INFINITUM;
    }
    dum (mutata)
    {
        mutata = FALSUM;
        per (k = ZEPHYRUM; k < o->viarum; k++)
        {
            constans OrbisVia* w = &o->viae[k];
                          f32  l = longitudines[k];

            si (!_viam_licet(w))
            {
                perge;
            }
            si (d[w->caput] + l < d[w->finis] - 0.01f)
            {
                d[w->finis]  = d[w->caput] + l;
                mutata       = VERUM;
            }
            si (d[w->finis] + l < d[w->caput] - 0.01f)
            {
                d[w->caput]  = d[w->finis] + l;
                mutata       = VERUM;
            }
        }
    }
}

/* a bivio @b descendere usque ad metam, cuius distantiae sunt @d */
interior b32
_iter_quaerere (
    constans OrbisViae* o,
          constans f32* longitudines,
          constans f32* d,
                   s32  b,
                Viator* a)
{
    a->viarum     = ZEPHYRUM;
    a->longitudo  = 0.0f;
    dum (d[b] > 0.0f)
    {
        f32 optima  = INFINITUM;
        s32 electa  = -I;
        b32 retro   = FALSUM;
        s32 k;

        per (k = ZEPHYRUM; k < o->viarum; k++)
        {
            constans OrbisVia* w = &o->viae[k];
                          b32  r;
                          f32  summa;

            si (   !_viam_licet(w) || w->caput == w->finis
                || (w->caput != b && w->finis != b))
            {
                perge;
            }
            r      = w->finis == b;
            summa  = longitudines[k] + d[r ? w->caput : w->finis];
            si (summa < optima && d[r ? w->caput : w->finis] < d[b])
            {
                optima  = summa;
                electa  = k;
                retro   = r;
            }
        }
        si (electa < ZEPHYRUM || a->viarum >= VIATORES_VIARUM)
        {
            redde FALSUM;
        }
        a->viae[a->viarum]   = electa;
        a->retro[a->viarum]  = retro;
        a->viarum++;
        a->longitudo  += longitudines[electa];
        b              = retro ? o->viae[electa].caput
            : o->viae[electa].finis;
    }
    redde a->viarum > ZEPHYRUM;
}

interior s32
_bivium_finis (
    constans OrbisViae* o,
                   s32  locus)
{
    s32 k;

    per (k = ZEPHYRUM; k < o->biviorum; k++)
    {
        si (o->bivia[k].locus == locus)
        {
            redde k;
        }
    }
    redde -I;
}

Viatores*
viatores_creare (
               Piscina* piscina,
    constans OrbisViae* orbis,
          constans f32* longitudines,
          constans s32* pondera,
                   s32  finium,
                   i32  semen,
                   s32  numerus)
{
    Viatores* v;
         f32* d;
         f32* gravitas;
         s32  bivia[FINIUM_MAXIMI];
         f32  summa = 0.0f;
        Sors  sors;
         s32  a;
         s32  b;
         s32  k;

    si (   !piscina || !orbis || !longitudines || !pondera
        || finium < ZEPHYRUM || finium > (s32)FINIUM_MAXIMI
        || numerus < ZEPHYRUM)
    {
        redde NIHIL;
    }
    numerus = numerus > (s32)VIATORES_MAXIMI ? (s32)VIATORES_MAXIMI
        : numerus;
    v         = (Viatores*)piscina_allocare_ordinatum(piscina,
        magnitudo(Viatores), VIII);
    d         = (f32*)piscina_allocare_ordinatum(piscina,
        (memoriae_index)(finium * orbis->biviorum + I)
            * magnitudo(f32), IV);
    gravitas  = (f32*)piscina_allocare_ordinatum(piscina,
        (memoriae_index)(finium * finium + I) * magnitudo(f32), IV);
    si (!v || !d || !gravitas)
    {
        redde NIHIL;
    }
    memset(v, ZEPHYRUM, magnitudo(*v));
    v->orbis         = orbis;
    v->longitudines  = longitudines;
    v->viatores      = (Viator*)piscina_allocare_ordinatum(piscina,
        (memoriae_index)(numerus + I) * magnitudo(Viator), VIII);
    si (!v->viatores)
    {
        redde NIHIL;
    }
    per (a = ZEPHYRUM; a < finium; a++)
    {
        bivia[a] = pondera[a] > ZEPHYRUM ? _bivium_finis(orbis, a) : -I;
        si (bivia[a] >= ZEPHYRUM)
        {
            _distantias_computare(orbis, longitudines, bivia[a],
                d + a * orbis->biviorum);
        }
    }
    /* par quodque semel: qui it, redit */
    per (a = ZEPHYRUM; a < finium; a++)
    {
        per (b = ZEPHYRUM; b < finium; b++)
        {
            f32 l = b > a && bivia[a] >= ZEPHYRUM
                && bivia[b] >= ZEPHYRUM
                ? d[b * orbis->biviorum + bivia[a]] : INFINITUM;

            gravitas[a * finium + b] = l < INFINITUM && l > 0.0f
                ? (f32)sqrt((f64)pondera[a] * (f64)pondera[b])
                    / (l + DISTANTIAE) : 0.0f;
            summa += gravitas[a * finium + b];
        }
    }
    sors_seminare(&sors, (i64)semen, (i64)SERIES);
    per (k = ZEPHYRUM; k < numerus && summa > 0.0f; k++)
    {
        Viator* q     = &v->viatores[v->viatorum];
           f32  fors  = sors_f32(&sors) * summa;
           s32  par   = ZEPHYRUM;
           s32  j;

        per (j = ZEPHYRUM; j < finium * finium; j++)
        {
            si (gravitas[j] <= 0.0f)
            {
                perge;
            }
            par   = j;
            fors  -= gravitas[j];
            si (fors < 0.0f)
            {
                frange;
            }
        }
        memset(q, ZEPHYRUM, magnitudo(*q));
        a                   = par / finium;
        b                   = par % finium;
        q->phasis           = sors_f32(&sors);
        q->morae[ZEPHYRUM]  = VIATORES_MORA;
        q->morae[I]         = VIATORES_MORA;
        q->hospitii_finis   = -I;
        q->hospitii_pars    = 0.0f;
        q->pars             = sors_f32(&sors);
        q->mane             = sors_f32(&sors) * MANE_MAXIMUM;
        q->semen            = (i32)(sors_f32(&sors) * 1048576.0f);
        q->celeritas        = 2.0f;
        q->origo            = a;
        q->meta             = b;
        si (_iter_quaerere(orbis, longitudines, d + b
            * orbis->biviorum, bivia[a], q))
        {
            v->viatorum++;
        }
    }
    redde v;
}


/* ==================================================
 * Tempus
 * ================================================== */

/* horae ambulatae in horas veras, ab eadem origine */
interior f64
_hora_vera (
    f64 acta,
    f64 horae_dies)
{
    f64 dies = floor(acta / horae_dies);

    redde dies * 24.0 + acta - dies * horae_dies;
}

b32
viatores_hospitium_dare (
    Viatores* v,
         s32  index,
         s32  finis,
         f32  horae,
         f32  pars)
{
    Viator* a;

    si (   !v || index < ZEPHYRUM || index >= v->viatorum
        || finis < ZEPHYRUM || finis > I || !(horae > 0.0f)
        || !(pars >= 0.0f) || !(pars <= 1.0f))
    {
        redde FALSUM;
    }
    a                  = &v->viatores[index];
    a->morae[finis]    = horae;
    a->hospitii_finis  = finis;
    a->hospitii_pars   = pars;
    /* via longior quam annus sinit: statio hunc finem contineat */
    a->pars            = finis ? 1.0f : 0.0f;
    redde VERUM;
}

b32
viatores_iter (
    constans Viatores* v,
                  s32  index,
                  f32  tempus,
                  f32  secundae_diei,
                  s32  dies_anni,
           ViatorIter* iter)
{
    constans Viator* a;
                f64  horae_dies  = (f64)(VIATORES_OCCASUS
                    - VIATORES_ORTUS - MANE_MAXIMUM);
                f64 annus;
                f64 dies;
                f64 hora;
                f64 acta;         /* horae ambulatae ab anni initio */
                f64 itineris;     /* horae ut meta attingatur */
                f64 unitates;     /* in hora */
                f64 longitudo;    /* stationis */
                f64 circuitus;    /* horae eundi, morandi, redeundi */
                f64 minimae;      /* morae */
                f64 mora;
                f64 metae;        /* horae usque ad reditum e meta */
                f64 p;

    si (   !v || !iter || index < ZEPHYRUM || index >= v->viatorum
        || !(tempus >= 0.0f) || !(secundae_diei > 0.0f)
        || dies_anni <= ZEPHYRUM)
    {
        redde FALSUM;
    }
    a = &v->viatores[index];
    si (a->celeritas <= 0.0f)
    {
        redde FALSUM;
    }
    dies   = floor((f64)tempus / 24.0);
    hora   = (f64)tempus - dies * 24.0 - (f64)VIATORES_ORTUS
        - (f64)a->mane;
    dies   = fmod(dies, (f64)dies_anni);
    acta   = dies * horae_dies + (hora < 0.0 ? 0.0
        : hora > horae_dies ? horae_dies : hora);
    annus      = (f64)dies_anni * horae_dies;
    unitates   = (f64)a->celeritas * (f64)secundae_diei / 24.0;
    minimae    = (f64)a->morae[ZEPHYRUM] + (f64)a->morae[I];
    longitudo  = (annus - minimae) * 0.5 * unitates;
    si (longitudo <= 0.0)
    {
        /* annus brevior quam morae */
        minimae    = 0.0;
        longitudo  = annus * 0.5 * unitates;
    }
    longitudo  = longitudo > (f64)a->longitudo ? (f64)a->longitudo
        : longitudo;
    itineris   = longitudo / unitates;
    /* quot circuitus toti in annum cadant; quod superest, mora est */
    circuitus  = floor(annus / (2.0 * itineris + minimae));
    circuitus  = annus / (circuitus < 1.0 ? 1.0 : circuitus);
    mora       = (circuitus - 2.0 * itineris - minimae) * 0.5;
    mora       = mora < 0.0 ? 0.0 : mora;
    /* p: horae ab exitu ex origine */
    metae      = itineris + mora + (minimae > 0.0 ? (f64)a->morae[I]
        : 0.0);
    si (a->hospitii_finis < ZEPHYRUM)
    {
        p = (f64)a->phasis * circuitus;
    }
    alioquin
    {
        p = (a->hospitii_finis > ZEPHYRUM ? (itineris + metae) * 0.5
            : (metae + itineris + circuitus) * 0.5)
            - (f64)a->hospitii_pars * annus;
    }
    p = fmod(acta + p, circuitus);
    p += p < 0.0 ? circuitus : 0.0;

    iter->directio = p < metae ? I : -I;
    mora = iter->directio > ZEPHYRUM ? metae : circuitus - metae;
    p -= iter->directio > ZEPHYRUM ? 0.0 : metae;
    iter->unitates = (f32)unitates;
    iter->mora = 0.0f;
    iter->mora_tota = 0.0f;
    si (p >= itineris)
    {
        f64 adventus = _hora_vera(acta - (p - itineris), horae_dies);

        iter->status  = VIATOR_MORATUR;
        iter->mora    = (f32)(dies * 24.0 + hora - adventus);
        iter->mora_tota  = (f32)(_hora_vera(acta + mora - p,
            horae_dies) - adventus);
        p = 1.0;
    }
    alioquin
    {
        iter->status = hora < 0.0 || hora > horae_dies
            ? VIATOR_PERNOCTAT : VIATOR_AMBULAT;
        p /= itineris;
    }
    p = iter->directio > ZEPHYRUM ? p : 1.0 - p;
    iter->progressus = (f32)(((f64)a->longitudo - longitudo)
        * (f64)a->pars + p * longitudo);
    redde VERUM;
}

b32
viatores_locus (
    constans Viatores* v,
                  s32  index,
                  f32  progressus,
          ViatorLocus* locus)
{
    constans Viator* a;
                s32  k;

    si (!v || !locus || index < ZEPHYRUM || index >= v->viatorum)
    {
        redde FALSUM;
    }
    a           = &v->viatores[index];
    progressus  = progressus < 0.0f ? 0.0f : progressus > a->longitudo
        ? a->longitudo : progressus;
    per (k = ZEPHYRUM; k < a->viarum; k++)
    {
        f32 l = v->longitudines[a->viae[k]];

        si (progressus <= l || k == a->viarum - I)
        {
            progressus = progressus > l ? l : progressus;
            locus->via = a->viae[k];
            locus->iter      = a->retro[k] ? l - progressus
                : progressus;
            locus->directio  = a->retro[k] ? -I : I;
            redde VERUM;
        }
        progressus -= l;
    }
    redde FALSUM;
}
