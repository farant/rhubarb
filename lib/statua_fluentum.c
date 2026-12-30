/* statua_fluentum.c - vide statua_fluentum.h */
#include "statua_fluentum.h"
#include "stereometria.h"
#include <math.h>
#include <string.h>

/* clivus (descensus per viam) ubi ruina incipit et plena est */
#define RUINAE_INITIUM  0.45f
#define RUINAE_PLENUM   1.50f
/* triangulum cuius ruina hoc superat ad lapsum pertinet */
#define LAPSUS_LIMEN    0.8f
/* triangula huc usque distantia eiusdem lapsus sunt, unitates */
#define VICINIA         0.6f
#define GREGES_MAXIMI   CXXVIII
/* lapsus humilior nebulam non dat: gradus parvi in rivo */
#define ALTITUDO_FONTIS 1.6f
/* plures lapsus prope eundem locum: nebula eos ne tegat */
#define NEBULAE_RARITAS 0.7f
#define NULLUS          (-I)

/* triangula praerupta vicina: capsa mundi */
nomen structura {
    f32 imum[III];
    f32 summum[III];
    f32 fluxus_x;       /* summa normalium iacentium */
    f32 fluxus_z;
    b32 vivit;
} GrexLapsus;

interior b32
_fluit (
         constans Statua* s,
     constans StatuaPars* pars)
{
    redde pars->materia >= ZEPHYRUM
        && s->materiae[pars->materia].fluens;
}

interior i32
_indices_numerare (
    constans StatuaLocata* locatae,
                      i32  numerus)
{
    i32 summa = ZEPHYRUM;
    i32 k;
    i32 n;
    i32 j;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        constans Statua* s = locatae[k].statua;

        per (n = ZEPHYRUM; n < s->nodorum; n++)
        {
            constans StatuaRete* rete = s->nodi[n].rete < ZEPHYRUM
                ? NIHIL : &s->retia[s->nodi[n].rete];

            per (j = ZEPHYRUM; rete && j < rete->partium; j++)
            {
                constans StatuaPars* pars = &s->partes[rete->pars_prima
                    + j];

                summa += _fluit(s, pars) ? pars->indicum : ZEPHYRUM;
            }
        }
    }
    redde summa;
}

interior vacuum
_triangulum_addere (
                 StatuaFluentum* f,
    constans StereometriaMatrix* m,
                constans Statua* s,
                   constans i32* indices)
{
    StereometriaVector p[III];
    StereometriaVector n;
                   f32 plana;
                   f32 ruina;
                   i32 k;

    per (k = ZEPHYRUM; k < III; k++)
    {
        constans f32* v = s->positiones + indices[k] * III;

        p[k] = stereometria_punctum_transformare(*m,
            stereometria_vector(v[ZEPHYRUM], v[I], v[II]), NIHIL);
    }
    n = stereometria_crux(stereometria_subtrahere(p[I], p[ZEPHYRUM]),
        stereometria_subtrahere(p[II], p[ZEPHYRUM]));
    plana  = (f32)sqrt((f64)(n.x * n.x + n.z * n.z));
    ruina  = n.y > 1.0e-6f || n.y < -1.0e-6f
        ? plana / (n.y < 0.0f ? -n.y : n.y) : RUINAE_PLENUM;
    ruina  = (ruina - RUINAE_INITIUM) / (RUINAE_PLENUM
        - RUINAE_INITIUM);
    ruina  = ruina < 0.0f ? 0.0f : ruina > 1.0f ? 1.0f : ruina;
    per (k = ZEPHYRUM; k < III; k++)
    {
        constans f32* t = s->coordinatae + indices[k] * II;
                 f32* v = f->vertices + f->verticum
                     * STATUA_FLUENTI_VERTEX;

        v[ZEPHYRUM]               = p[k].x;
        v[I]                      = p[k].y;
        v[II]                     = p[k].z;
        v[III]                    = t[ZEPHYRUM];
        v[IV]                     = t[I];
        v[V]                      = 1.0f;
        v[VI]                     = ruina;
        f->indices[f->indicum++]  = f->verticum++;
    }
}

interior b32
_vicini (
    constans GrexLapsus* a,
    constans GrexLapsus* b)
{
    i32 k;

    per (k = ZEPHYRUM; k < III; k++)
    {
        si (   a->imum[k] > b->summum[k] + VICINIA
            || b->imum[k] > a->summum[k] + VICINIA)
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

interior vacuum
_iungere (
             GrexLapsus* a,
    constans GrexLapsus* b)
{
    i32 k;

    per (k = ZEPHYRUM; k < III; k++)
    {
        a->imum[k]    = b->imum[k] < a->imum[k] ? b->imum[k]
            : a->imum[k];
        a->summum[k]  = b->summum[k] > a->summum[k] ? b->summum[k]
            : a->summum[k];
    }
    a->fluxus_x += b->fluxus_x;
    a->fluxus_z += b->fluxus_z;
}

interior GrexLapsus
_ex_triangulo (
    constans f32* v)
{
            GrexLapsus g;
    StereometriaVector p[III];
    StereometriaVector n;
                   i32 k;
                   i32 a;

    memset(&g, ZEPHYRUM, magnitudo(g));
    per (k = ZEPHYRUM; k < III; k++)
    {
        constans f32* q = v + k * STATUA_FLUENTI_VERTEX;

        p[k] = stereometria_vector(q[ZEPHYRUM], q[I], q[II]);
        per (a = ZEPHYRUM; a < III; a++)
        {
            g.imum[a]    = k == ZEPHYRUM || q[a] < g.imum[a] ? q[a]
                : g.imum[a];
            g.summum[a]  = k == ZEPHYRUM || q[a] > g.summum[a] ? q[a]
                : g.summum[a];
        }
    }
    n = stereometria_crux(stereometria_subtrahere(p[I], p[ZEPHYRUM]),
        stereometria_subtrahere(p[II], p[ZEPHYRUM]));
    /* normalis sursum versa in plano DEORSUM per clivum spectat */
    g.fluxus_x  = n.y < 0.0f ? -n.x : n.x;
    g.fluxus_z  = n.y < 0.0f ? -n.z : n.z;
    g.vivit     = VERUM;
    redde g;
}

/* gregem novum cum vicinis in unum iungere, dum quid mutatur */
interior vacuum
_gregem_addere (
    GrexLapsus* greges,
    GrexLapsus  novus)
{
    s32 locus  = NULLUS;
    s32 k      = ZEPHYRUM;

    dum (k < GREGES_MAXIMI)
    {
        si (greges[k].vivit && _vicini(&greges[k], &novus))
        {
            _iungere(&novus, &greges[k]);
            greges[k].vivit  = FALSUM;
            k                = ZEPHYRUM;
            perge;
        }
        k++;
    }
    per (k = ZEPHYRUM; k < GREGES_MAXIMI && locus < ZEPHYRUM; k++)
    {
        locus = greges[k].vivit ? NULLUS : k;
    }
    si (locus >= ZEPHYRUM)
    {
        greges[locus] = novus;
    }
}

/* grex in fontem: latitudo trans fluxum ex triangulis ipsis */
interior vacuum
_fontem_scribere (
          StatuaFluentum* f,
     constans GrexLapsus* g)
{
    AspergoFons* fons   = &f->fontes[f->fontium];
            f32  longa  = (f32)sqrt((f64)(g->fluxus_x * g->fluxus_x
                + g->fluxus_z * g->fluxus_z));
            f32 fines[IV];
            i32 k;
            b32 prima  = VERUM;

    si (   longa < 1.0e-5f
        || g->summum[I] - g->imum[I] < ALTITUDO_FONTIS)
    {
        redde;
    }
    fons->fluxus_x = g->fluxus_x / longa;
    fons->fluxus_z = g->fluxus_z / longa;
    memset(fines, ZEPHYRUM, magnitudo(fines));
    per (k = ZEPHYRUM; k < f->verticum; k++)
    {
        constans f32* v = f->vertices + k * STATUA_FLUENTI_VERTEX;
                 f32  cum;
                 f32  trans;

        si (   v[VI] < LAPSUS_LIMEN || v[ZEPHYRUM] < g->imum[ZEPHYRUM]
            || v[ZEPHYRUM] > g->summum[ZEPHYRUM]
            || v[I] < g->imum[I] || v[I] > g->summum[I]
            || v[II] < g->imum[II] || v[II] > g->summum[II])
        {
            perge;
        }
        cum    = v[ZEPHYRUM] * fons->fluxus_x + v[II] * fons->fluxus_z;
        trans  = v[II] * fons->fluxus_x - v[ZEPHYRUM] * fons->fluxus_z;
        fines[ZEPHYRUM]  = prima || cum < fines[ZEPHYRUM] ? cum
            : fines[ZEPHYRUM];
        fines[I]   = prima || cum > fines[I] ? cum : fines[I];
        fines[II]  = prima || trans < fines[II] ? trans : fines[II];
        fines[III]  = prima || trans > fines[III] ? trans
            : fines[III];
        prima       = FALSUM;
    }
    fons->latitudo   = fines[III] - fines[II];
    fons->altitudo   = g->summum[I] - g->imum[I];
    fons->proiectum  = fines[I] - fines[ZEPHYRUM];
    fons->y          = g->imum[I];
    fons->raritas    = NEBULAE_RARITAS;
    /* pes: finis per fluxum, medium trans */
    fons->x = fines[I] * fons->fluxus_x - (fines[II] + fines[III])
        * 0.5f * fons->fluxus_z;
    fons->z = fines[I] * fons->fluxus_z + (fines[II] + fines[III])
        * 0.5f * fons->fluxus_x;
    f->fontium++;
}

interior vacuum
_lapsus_invenire (
    StatuaFluentum* f,
        GrexLapsus* greges)
{
    i32 k;

    per (k = ZEPHYRUM; k + II < f->indicum; k += III)
    {
        constans f32* v = f->vertices + k * STATUA_FLUENTI_VERTEX;

        si (v[VI] >= LAPSUS_LIMEN)
        {
            _gregem_addere(greges, _ex_triangulo(v));
        }
    }
    per (k = ZEPHYRUM; k < GREGES_MAXIMI
        && f->fontium < STATUA_FLUENTI_FONTES; k++)
    {
        si (greges[k].vivit)
        {
            _fontem_scribere(f, &greges[k]);
        }
    }
}

StatuaFluentum*
statua_fluentum_legere (
                  Piscina* piscina,
    constans StatuaLocata* locatae,
                      i32  numerus)
{
    StatuaFluentum* f;
        GrexLapsus* greges;
               i32  summa;
               i32  k;
               i32  n;
               i32  j;
               i32  i;

    si (!piscina || !locatae)
    {
        redde NIHIL;
    }
    f = (StatuaFluentum*)piscina_allocare(piscina, magnitudo(*f));
    si (!f)
    {
        redde NIHIL;
    }
    memset(f, ZEPHYRUM, magnitudo(*f));
    summa = _indices_numerare(locatae, numerus);
    si (summa == ZEPHYRUM)
    {
        redde f;
    }
    f->vertices = (f32*)piscina_allocare(piscina, (memoriae_index)summa
        * STATUA_FLUENTI_VERTEX * magnitudo(f32));
    f->indices = (i32*)piscina_allocare(piscina, (memoriae_index)summa
        * magnitudo(i32));
    greges = (GrexLapsus*)piscina_allocare(piscina,
        (memoriae_index)GREGES_MAXIMI * magnitudo(GrexLapsus));
    si (!f->vertices || !f->indices || !greges)
    {
        redde NIHIL;
    }
    memset(greges, ZEPHYRUM, (memoriae_index)GREGES_MAXIMI
        * magnitudo(GrexLapsus));
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        constans Statua* s = locatae[k].statua;

        per (n = ZEPHYRUM; n < s->nodorum; n++)
        {
            constans StatuaRete* rete = s->nodi[n].rete < ZEPHYRUM
                ? NIHIL : &s->retia[s->nodi[n].rete];
             StereometriaMatrix m;

            si (!rete)
            {
                perge;
            }
            m = stereometria_multiplicare(locatae[k].locatio,
                locatae[k].matrices[n]);
            per (j = ZEPHYRUM; j < rete->partium; j++)
            {
                constans StatuaPars* pars = &s->partes[rete->pars_prima
                    + j];

                per (i = ZEPHYRUM; _fluit(s, pars) && i + II
                    < pars->indicum; i += III)
                {
                    _triangulum_addere(f, &m, s, s->indices
                        + pars->index_primus + i);
                }
            }
        }
    }
    _lapsus_invenire(f, greges);
    redde f;
}
