/* oppidum_apparatus.c - vide oppidum_apparatus.h */
#include "oppidum_apparatus.h"
#include "oppidum_facies.h"
#include "fixus.h"
#include <string.h>

#define U                 OPPIDUM_UNITAS
#define LIMES_CORPORIS    XXIX
#define SUBGRUNDA         XXXVIII      /* 0.6, ut in oppidum_statua.c */

interior s32
_maior (
    s32 a,
    s32 b)
{
    redde a > b ? a : b;
}

/* superficies calcata: via strata, area, aut solum */
interior s32
_solum (
    constans vacuum* datum,
                s32  x,
                s32  z)
{
    constans Oppidum* o = (constans Oppidum*)datum;
                 s32  y;
                 s32  k;

    per (k = ZEPHYRUM; k < o->praecepta.viae; k++)
    {
        si (oppidum_viam_legere(o, k, x, z, &y))
        {
            redde y;
        }
    }
    redde oppidum_solum(o, x, z);
}

interior s32
_spatium (
    constans vacuum* datum,
                s32  x,
                s32  z)
{
    constans Oppidum* o = (constans Oppidum*)datum;
                 s32  a_viis;
                 s32  ab_opere;

    /* chors extra muros (oppidum_munia.h) et aditus eius calcati sunt:
     * arbores ibi non stant */
    si (o->calcatum && oppidum_tritum(o, x, z) >= FIXUS_UNUM / VIII)
    {
        redde ZEPHYRUM;
    }
    a_viis  = oppidum_ab_alienis(o, x, z);
    ab_opere = oppidum_in_scalis(o, x, z, XX) ? ZEPHYRUM
        : oppidum_obstaculum(o, x, z);
    redde a_viis < ab_opere ? a_viis : ab_opere;
}

interior vacuum
_parietem_scribere (
               ApparatusParies* w,
                           s32  x0,
                           s32  z0,
                           s32  x1,
                           s32  z1,
                           s32  y,
                           s32  summum,
                           s32  intus_x,
                           s32  intus_z,
                           s32  domus)
{
    s32 l = _maior(I, (s32)fixus_radix((i64)((s64)(x1 - x0) * (x1 - x0)
        + (s64)(z1 - z0) * (z1 - z0))));

    w->x[ZEPHYRUM]  = x0;
    w->z[ZEPHYRUM]  = z0;
    w->x[I]         = x1;
    w->z[I]         = z1;
    w->y[ZEPHYRUM]  = w->y[I] = y;
    w->d_x          = (z1 - z0) * APPARATUS_DIRECTIO / l;
    w->d_z          = -(x1 - x0) * APPARATUS_DIRECTIO / l;
    si (   (s64)w->d_x * (intus_x - x0) + (s64)w->d_z * (intus_z - z0)
        > ZEPHYRUM)
    {
        w->d_x = -w->d_x;
        w->d_z = -w->d_z;
    }
    w->summum     = summum;
    w->subgrunda  = ZEPHYRUM;
    w->domus      = domus;
}

b32
oppidum_locum_describere (
                 Piscina* piscina,
        constans Oppidum* o,
    constans OppidumRete* rete,
          ApparatusLocus* exitus)
{
      ApparatusParies* parietes;
    ApparatusApertura* aperturae;
       ApparatusDomus* domus;
         ApparatusVia* viae;
    ApparatusCirculus* circuli;
   ApparatusOccupatum* occupata;
                  s32  aperturarum;
                  s32  k;
                  s32  i;

    si (!piscina || !o || !rete || !exitus)
    {
        redde FALSUM;
    }
    aperturarum = rete->ianuarum + o->aedificiorum * II
        * OPPIDUM_FENESTRAE_MAXIMAE;
    parietes   = (ApparatusParies*)piscina_conari_allocare(piscina,
        ((memoriae_index)(o->aedificiorum * IV + o->murorum) + I)
            * magnitudo(ApparatusParies));
    aperturae  = (ApparatusApertura*)piscina_conari_allocare(piscina,
        ((memoriae_index)aperturarum + I)
            * magnitudo(ApparatusApertura));
    domus      = (ApparatusDomus*)piscina_conari_allocare(piscina,
        ((memoriae_index)o->aedificiorum + I)
            * magnitudo(ApparatusDomus));
    viae       = (ApparatusVia*)piscina_conari_allocare(piscina,
        ((memoriae_index)(rete->iterum + rete->ianuarum
            + rete->stationum) + I) * magnitudo(ApparatusVia));
    circuli    = (ApparatusCirculus*)piscina_conari_allocare(piscina,
        ((memoriae_index)rete->stationum + I)
            * magnitudo(ApparatusCirculus));
    occupata   = (ApparatusOccupatum*)piscina_conari_allocare(piscina,
        OPPIDUM_OCCUPATORUM_MAXIMUM * magnitudo(ApparatusOccupatum));
    si (   !parietes || !aperturae || !domus || !viae || !circuli
        || !occupata)
    {
        redde FALSUM;
    }
    memset(exitus, ZEPHYRUM, magnitudo(*exitus));
    memcpy(exitus->soles, o->soles, magnitudo(exitus->soles));
    exitus->semen      = o->praecepta.semen;
    exitus->datum      = o;
    exitus->solum      = _solum;
    exitus->spatium    = _spatium;
    exitus->parietes   = parietes;
    exitus->aperturae  = aperturae;
    exitus->domus      = domus;
    exitus->viae       = viae;
    exitus->circuli    = circuli;
    exitus->occupata   = occupata;
    per (k = ZEPHYRUM; k < o->aedificiorum; k++)
    {
        /* facies inferior ab angulo III legitur, ut ianuae eius */
        hic_manens constans s32 INITIA[IV]  = { 0, 1, 3, 3 };
        hic_manens constans s32 FINES[IV]   = { 1, 2, 2, 0 };
        constans OppidumAedificium* a       = &o->aedificia[k];
        b32 habitata                        = a->genus == OPPIDUM_DOMUS;
        s32 m_x = (a->x[ZEPHYRUM] + a->x[I] + a->x[II] + a->x[III])
            / IV;
        s32 m_z = (a->z[ZEPHYRUM] + a->z[I] + a->z[II] + a->z[III])
            / IV;

        domus[k].semen     = a->semen;
        domus[k].caminus   = a->caminus;
        domus[k].habitata  = habitata;
        per (i = ZEPHYRUM; i < IV; i++)
        {
            ApparatusParies* w = &parietes[k * IV + i];
                        s32  p = INITIA[i];
                        s32  q = FINES[i];

            _parietem_scribere(w, a->x[p], a->z[p], a->x[q], a->z[q],
                a->genus == OPPIDUM_SPECULA ? a->cornix : i
                == II ? a->limen_inferum : a->limen_superum, a->cornix,
                m_x, m_z, habitata ? k : -I);
            si (   (i & I) == ZEPHYRUM && a->tectum
                != OPPIDUM_TECTUM_PLANUM && a->tectum
                != OPPIDUM_TECTUM_TRANSVERSUM)
            {
                w->subgrunda = SUBGRUNDA;
            }
        }
    }
    exitus->domuum    = o->aedificiorum;
    exitus->parietum  = o->aedificiorum * IV;
    per (k = ZEPHYRUM; k < o->murorum; k++)
    {
        constans OppidumMurus* m = &o->muri[k];

        _parietem_scribere(&parietes[exitus->parietum++],
            m->x[ZEPHYRUM], m->z[ZEPHYRUM], m->x[I], m->z[I],
            m->imum[ZEPHYRUM], (m->summum[ZEPHYRUM] + m->summum[I])
            / II, m->x[ZEPHYRUM], m->z[ZEPHYRUM], -I);
    }
    aperturarum = ZEPHYRUM;
    per (k = ZEPHYRUM; k < rete->ianuarum; k++)
    {
        constans OppidumRetisIanua* e = &rete->ianuae[k];
                 ApparatusApertura* a =
                     &aperturae[aperturarum];
                      ApparatusVia* v;

        si (e->punctum >= ZEPHYRUM)
        {
            v           = &viae[exitus->viarum++];
            v->a_x      = e->x;
            v->a_z      = e->z;
            v->b_x      = rete->puncta[e->punctum].x;
            v->b_z      = rete->puncta[e->punctum].z;
            v->libera   = v->semi = LIMES_CORPORIS;
            v->rustica  = FALSUM;
        }
        a->paries    = e->aedificium * IV + (e->d_z > ZEPHYRUM ? II
            : ZEPHYRUM);
        a->x         = e->x;
        a->y         = e->y;
        a->z         = e->z;
        a->latitudo  = e->latitudo;
        a->altitudo  = e->altitudo;
        a->genus     = APPARATUS_IANUA;
        aperturarum++;
    }
    per (k = ZEPHYRUM; k < o->aedificiorum * II; k++)
    {
        OppidumFenestra f[OPPIDUM_FENESTRAE_MAXIMAE];
        b32 superior = !(k & I);
        s32 n = oppidum_fenestras_legere(o, &o->aedificia[k / II],
            superior, f);

        per (i = ZEPHYRUM; i < n; i++)
        {
            ApparatusApertura* a = &aperturae[aperturarum++];

            a->paries    = k / II * IV + (superior ? ZEPHYRUM : II);
            a->x         = f[i].x;
            a->y         = f[i].imum;
            a->z         = f[i].z;
            a->latitudo  = OPPIDUM_FENESTRAE_LATITUDO;
            a->altitudo  = f[i].altitudo;
            a->genus     = APPARATUS_FENESTRA;
        }
    }
    exitus->aperturarum = aperturarum;
    per (k = ZEPHYRUM; k < rete->iterum; k++)
    {
        constans OppidumRetisIter* e = &rete->itinera[k];
                     ApparatusVia* v =
                         &viae[exitus->viarum++];

        v->a_x   = rete->puncta[e->a].x;
        v->a_z   = rete->puncta[e->a].z;
        v->b_x   = rete->puncta[e->b].x;
        v->b_z   = rete->puncta[e->b].z;
        v->semi  = e->latitudo / II;
        /* scalae et portae totae liberae manent */
        v->libera   = e->genus == OPPIDUM_ITER_SCALAE || e->genus
            == OPPIDUM_ITER_PORTA ? _maior(OPPIDUM_VIA_LIBERA, v->semi)
            : OPPIDUM_VIA_LIBERA;
        v->rustica  = e->genus == OPPIDUM_ITER_CARRARIA || e->genus
            == OPPIDUM_ITER_SEMITA;
    }
    per (k = ZEPHYRUM; k < rete->stationum; k++)
    {
        constans OppidumRetisStatio* e = &rete->stationes[k];
                       ApparatusVia* v =
                           &viae[exitus->viarum++];

        v->a_x             = e->x;
        v->a_z             = e->z;
        v->b_x             = rete->puncta[e->punctum].x;
        v->b_z             = rete->puncta[e->punctum].z;
        v->libera          = v->semi = LIMES_CORPORIS;
        v->rustica         = FALSUM;
        circuli[k].x       = e->x;
        circuli[k].z       = e->z;
        circuli[k].radius  = e->radius;
    }
    exitus->circulorum = rete->stationum;
    per (k = ZEPHYRUM; k < o->occupatorum; k++)
    {
        constans OppidumOccupatum* e = &o->occupata[k];
               ApparatusOccupatum* q =
                   &occupata[exitus->occupatorum];

        si (e->aedificium < ZEPHYRUM)
        {
            perge;
        }
        q->paries       = e->aedificium * IV + (e->superior ? ZEPHYRUM
            : II);
        q->t0           = e->t0;
        q->t1           = e->t1;
        q->altitudo     = e->altitudo;
        q->profunditas  = e->profunditas;
        exitus->occupatorum++;
    }
    redde VERUM;
}

/* an puteum areae alius pingat (oppidum_munia.h) */
interior b32
_puteus_alienus (
    constans Oppidum* o)
{
    s32 k;

    per (k = ZEPHYRUM; k < o->occupatorum; k++)
    {
        si (o->occupata[k].aedificium < ZEPHYRUM)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

ApparatusPositiones*
oppidum_apparatum_struere (
                 Piscina* piscina,
        constans Oppidum* o,
    constans OppidumRete* rete,
          ApparatusLocus* locus)
{
         ApparatusLocus  proprius;
    ApparatusPositiones* p;

    locus = locus ? locus : &proprius;
    si (!oppidum_locum_describere(piscina, o, rete, locus))
    {
        redde NIHIL;
    }
    p = apparatus_struere(piscina, locus);
    si (p && o->area.adest && !_puteus_alienus(o))
    {
        ApparatusPositio e;

        memset(&e, ZEPHYRUM, magnitudo(e));
        e.usus      = APPARATUS_PUTEUS;
        e.d_z       = APPARATUS_DIRECTIO;
        e.semi      = e.radius = OPPIDUM_PUTEI_RADIUS;
        e.altitudo  = III * U;
        e.y         = o->area.y;
        e.causa     = APPARATUS_CAUSA_AREA;
        e.sol       = APPARATUS_DIRECTIO;
        e.semen     = o->praecepta.semen;
        oppidum_puteum_locare(o, &e.x, &e.z);
        (vacuum)apparatus_addere(p, &e);
    }
    redde p;
}
