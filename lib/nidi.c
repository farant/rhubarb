/* nidi.c - Nidi hostium ex semine; caput include/nidi.h */

#include "nidi.h"
#include "sors.h"
#include <math.h>
#include <string.h>

/* quot loci in cella temptentur */
#define NIDI_TEMPTAMINA  IV

interior f32
_cogere (
    f32 v,
    f32 imum,
    f32 summum)
{
    si (!(v >= imum))
    {
        redde imum;
    }
    redde v > summum ? summum : v;
}

NidiMores
nidi_mores_limacum (vacuum)
{
    NidiMores m;

    m.latus   = 48.0f;
    m.pars    = 0.55f;
    m.minima  = I;
    m.maxima  = III;
    m.mora    = 240.0f;
    redde m;
}

vacuum
nidi_incipere (
                  Nidi* n,
                   i64  semen,
    constans NidiMores* mores)
{
    si (!n)
    {
        redde;
    }
    memset(n, ZEPHYRUM, magnitudo(Nidi));
    n->semen        = semen;
    n->mores        = mores ? *mores : nidi_mores_limacum();
    n->mores.latus  = _cogere(n->mores.latus, 8.0f, 1000.0f);
    n->mores.pars   = _cogere(n->mores.pars, 0.0f, 1.0f);
    n->mores.mora   = _cogere(n->mores.mora, 0.0f, 86400.0f);
    si (n->mores.minima < I)
    {
        n->mores.minima = I;
    }
    si (n->mores.maxima < n->mores.minima)
    {
        n->mores.maxima = n->mores.minima;
    }
}

vacuum
nidi_gradi (
    Nidi* n,
     f32  dt)
{
    i32 k;

    si (!n || !(dt > 0.0f))
    {
        redde;
    }
    per (k = ZEPHYRUM; k < NIDI_VASTATI; k++)
    {
        f32 restat = n->vastati[k].restat - dt;

        n->vastati[k].restat = restat > 0.0f ? restat : 0.0f;
    }
}

/* nidus cellae ex sorte. Sors tota semper hauritur eodem ordine:
 * iudicium vocantis locum mutat, non numerum */
interior b32
_cellam_legere (
    constans Nidi* n,
              s32  cella_x,
              s32  cella_z,
   NidiLocusAptus  aptus,
           vacuum* contextus,
            Nidus* nidus)
{
    Sors sors;
     i64 clavis = (i64)(i32)cella_x * 0x9E3779B1u
         + (i64)(i32)cella_z * 0x85EBCA77u + 0x165667B1u;
     i32 k;

    sors_seminare(&sors, n->semen, clavis);
    si (sors_f32(&sors) >= n->mores.pars)
    {
        redde FALSUM;
    }
    nidus->cella_x = cella_x;
    nidus->cella_z = cella_z;
    nidus->numerus  = (i32)sors_inter(&sors, (s32)n->mores.minima,
        (s32)n->mores.maxima);
    per (k = ZEPHYRUM; k < NIDI_TEMPTAMINA; k++)
    {
        f32 u = 0.1f + 0.8f * sors_f32(&sors);
        f32 v = 0.1f + 0.8f * sors_f32(&sors);

        nidus->x = ((f32)cella_x + u) * n->mores.latus;
        nidus->z = ((f32)cella_z + v) * n->mores.latus;
        si (!aptus || aptus(contextus, nidus->x, nidus->z))
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

i32
nidi_quaerere (
    constans Nidi* n,
              f32  x,
              f32  z,
              f32  propior,
              f32  ulterior,
   NidiLocusAptus  aptus,
           vacuum* contextus,
            Nidus* exitus,
              i32  capacitas)
{
    i32 numerus = ZEPHYRUM;
    f32 latus;
    s32 ab_x;
    s32 ad_x;
    s32 ad_z;
    s32 cella_x;
    s32 cella_z;

    si (!n || !exitus || capacitas == ZEPHYRUM || !(ulterior > 0.0f))
    {
        redde ZEPHYRUM;
    }
    latus  = n->mores.latus;
    ab_x   = (s32)floor((f64)((x - ulterior) / latus));
    ad_x   = (s32)floor((f64)((x + ulterior) / latus));
    ad_z   = (s32)floor((f64)((z + ulterior) / latus));
    per (cella_z = (s32)floor((f64)((z - ulterior) / latus));
        cella_z <= ad_z; cella_z++)
    {
        per (cella_x = ab_x; cella_x <= ad_x; cella_x++)
        {
            Nidus nidus;
              f32 d_x;
              f32 d_z;
              i32 locus;

            si (   nidi_vastatus(n, cella_x, cella_z)
                || !_cellam_legere(n, cella_x, cella_z, aptus,
                       contextus, &nidus))
            {
                perge;
            }
            d_x              = nidus.x - x;
            d_z              = nidus.z - z;
            nidus.distantia  = (f32)sqrt((f64)(d_x * d_x + d_z * d_z));
            si (   nidus.distantia > ulterior
                || nidus.distantia < propior)
            {
                perge;
            }
            /* insertio: proximus primus; pleno ultimus cadit */
            si (numerus < capacitas)
            {
                numerus++;
            }
            alioquin si (exitus[numerus - I].distantia
                         <= nidus.distantia)
            {
                perge;
            }
            per (locus = numerus - I; locus > ZEPHYRUM
                && exitus[locus - I].distantia > nidus.distantia;
                locus--)
            {
                exitus[locus] = exitus[locus - I];
            }
            exitus[locus] = nidus;
        }
    }
    redde numerus;
}

vacuum
nidi_vastare (
    Nidi* n,
     s32  cella_x,
     s32  cella_z)
{
    i32 electus = ZEPHYRUM;
    i32 k;

    si (!n)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < NIDI_VASTATI; k++)
    {
        constans NidusVastatus* v = &n->vastati[k];

        si (   v->restat > 0.0f && v->cella_x == cella_x
            && v->cella_z == cella_z)
        {
            electus = k;
            frange;
        }
        si (v->restat < n->vastati[electus].restat)
        {
            electus = k;
        }
    }
    n->vastati[electus].cella_x  = cella_x;
    n->vastati[electus].cella_z  = cella_z;
    n->vastati[electus].restat   = n->mores.mora;
}

b32
nidi_vastatus (
    constans Nidi* n,
              s32  cella_x,
              s32  cella_z)
{
    i32 k;

    per (k = ZEPHYRUM; n && k < NIDI_VASTATI; k++)
    {
        constans NidusVastatus* v = &n->vastati[k];

        si (   v->restat > 0.0f && v->cella_x == cella_x
            && v->cella_z == cella_z)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}
