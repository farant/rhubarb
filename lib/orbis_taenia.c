/* orbis_taenia.c - reticulum aquae fluminum; vide orbis_taenia.h */
#include "orbis_taenia.h"
#include "orbis_alveus.h"
#include <math.h>

/* clivus (descensus per viam) ubi ruina incipit et plena est */
#define RUINAE_INITIUM     0.10f
#define RUINAE_PLENUM      0.90f

nomen structura {
    f32 x;
    f32 y;
    f32 z;
    f32 semi;
} Locus;

interior Locus
_locum (
    constans OrbisFluminisPunctum* p)
{
    Locus l;

    l.x     = (f32)p->x / (f32)ORBIS_FLUMINIS_UNITAS;
    l.z     = (f32)p->z / (f32)ORBIS_FLUMINIS_UNITAS;
    l.y     = (f32)p->libra / (f32)FIXUS_UNUM;
    l.semi  = (f32)p->latitudo / (f32)FIXUS_UNUM * 0.5f;
    si (l.semi < ORBIS_ALVEI_DIMIDIUM)
    {
        l.semi = ORBIS_ALVEI_DIMIDIUM;
    }
    redde l;
}

interior f32
_viam (
    constans Locus* a,
    constans Locus* b)
{
    f32 d_x = b->x - a->x;
    f32 d_z = b->z - a->z;

    redde (f32)sqrt((f64)(d_x * d_x + d_z * d_z));
}

/* estne punctum intra aquam cursus maioris? */
interior b32
_intra (
    constans OrbisFlumina* f,
     constans OrbisCursus* maior,
           constans Locus* l)
{
    s32 k;

    per (k = ZEPHYRUM; k + I < maior->numerus; k++)
    {
        Locus a    = _locum(&f->puncta[maior->primum + k]);
        Locus b    = _locum(&f->puncta[maior->primum + k + I]);
          f32 v_x  = b.x - a.x;
          f32 v_z  = b.z - a.z;
          f32 q    = v_x * v_x + v_z * v_z;
          f32 t    = q > 1.0e-6f ? ((l->x - a.x) * v_x
              + (l->z - a.z) * v_z) / q : 0.0f;
        f32 d_x;
        f32 d_z;
        f32 semi;

        t     = t < 0.0f ? 0.0f : t > 1.0f ? 1.0f : t;
        d_x   = l->x - a.x - v_x * t;
        d_z   = l->z - a.z - v_z * t;
        semi  = a.semi + (b.semi - a.semi) * t;
        si (d_x * d_x + d_z * d_z < semi * semi)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* punctum ultimum taeniae: finis rivi intra flumen maius omittitur */
interior s32
_finem (
    constans OrbisFlumina* f,
     constans OrbisCursus* c)
{
    s32 k = c->numerus - I;

    si (c->finis != ORBIS_FINIS_FLUMEN || c->in_cursum < ZEPHYRUM)
    {
        redde k;
    }
    dum (k > ZEPHYRUM)
    {
        Locus l = _locum(&f->puncta[c->primum + k - I]);

        si (!_intra(f, &f->cursus[c->in_cursum], &l))
        {
            frange;
        }
        k--;
    }
    redde k;
}

interior vacuum
_verticem (
       OrbisTaeniae* t,
     constans Locus* l,
                f32  n_x,
                f32  n_z,
                f32  latus,
                f32  via,
                f32  ruina)
{
    f32* v     = &t->vertices[t->verticum * ORBIS_TAENIAE_VERTEX];
    f32  semi  = (l->semi + ORBIS_TAENIAE_MARGO) * latus;

    v[ZEPHYRUM]  = l->x + n_x * semi;
    v[I]         = l->y;
    v[II]        = l->z + n_z * semi;
    v[III]       = semi / l->semi;
    v[IV]        = via;
    v[V]         = l->semi;
    v[VI]        = ruina;
    t->verticum++;
}

interior f32
_ruinam (
    constans Locus* a,
    constans Locus* b)
{
    f32 via  = _viam(a, b);
    f32 r    = (a->y - b->y) / (via > 0.01f ? via : 0.01f);

    r = (r - RUINAE_INITIUM) / (RUINAE_PLENUM - RUINAE_INITIUM);
    redde r < 0.0f ? 0.0f : r > 1.0f ? 1.0f : r;
}

OrbisTaeniae*
orbis_taenias_facere (
                  Piscina* piscina,
    constans OrbisFlumina* f)
{
    OrbisTaeniae* t;
             s32  c;
             s32  k;

    si (!piscina || !f)
    {
        redde NIHIL;
    }
    t = (OrbisTaeniae*)piscina_allocare_ordinatum(piscina,
        magnitudo(OrbisTaeniae), VIII);
    si (!t)
    {
        redde NIHIL;
    }
    t->verticum  = ZEPHYRUM;
    t->indicum   = ZEPHYRUM;
    t->vertices  = (f32*)piscina_allocare_ordinatum(piscina,
        (memoriae_index)(f->punctorum + I) * II * ORBIS_TAENIAE_VERTEX
        * magnitudo(f32), VIII);
    t->indices   = (i32*)piscina_allocare_ordinatum(piscina,
        (memoriae_index)(f->punctorum + I) * VI * magnitudo(i32),
        VIII);
    si (!t->vertices || !t->indices)
    {
        redde NIHIL;
    }
    per (c = ZEPHYRUM; c < f->cursuum; c++)
    {
        constans OrbisCursus* cursus  = &f->cursus[c];
                         s32  finis  = _finem(f,
                             cursus);
                         f32 via = 0.0f;
                         f32 n_x = 1.0f;
                         f32 n_z = 0.0f;
                       Locus ante;
                       Locus hic;
                       Locus post;

        si (finis <= ZEPHYRUM)
        {
            perge;
        }
        hic   = _locum(&f->puncta[cursus->primum]);
        ante  = hic;
        per (k = ZEPHYRUM; k <= finis; k++)
        {
            f32 d_x;
            f32 d_z;
            f32 longa;
            f32 ruina;
            f32 altera;

            post = k < finis
                ? _locum(&f->puncta[cursus->primum + k + I]) : hic;
            d_x    = post.x - ante.x;
            d_z    = post.z - ante.z;
            longa  = (f32)sqrt((f64)(d_x * d_x + d_z * d_z));
            si (longa > 0.001f)
            {
                n_x = -d_z / longa;
                n_z = d_x / longa;
            }
            via     += _viam(&ante, &hic);
            ruina   = k > ZEPHYRUM ? _ruinam(&ante, &hic) : 0.0f;
            altera  = k < finis ? _ruinam(&hic, &post) : 0.0f;
            _verticem(t, &hic, n_x, n_z, -1.0f, via,
                ruina > altera ? ruina : altera);
            _verticem(t, &hic, n_x, n_z, 1.0f, via,
                ruina > altera ? ruina : altera);
            si (k > ZEPHYRUM)
            {
                i32  b = t->verticum - IV;
                i32* i = &t->indices[t->indicum];

                i[ZEPHYRUM]  = b;
                i[I]         = b + I;
                i[II]        = b + II;
                i[III]       = b + II;
                i[IV]        = b + I;
                i[V]         = b + III;
                t->indicum   += VI;
            }
            ante  = hic;
            hic   = post;
        }
    }
    redde t;
}

i32
orbis_lapsus_legere (
    constans OrbisFlumina* flumina,
              OrbisLapsus* lapsus,
                      i32  capacitas)
{
    i32 numerus = ZEPHYRUM;
    s32 c;
    s32 k;

    per (c = ZEPHYRUM; flumina && c < flumina->cursuum; c++)
    {
        constans OrbisCursus* cursus = &flumina->cursus[c];

        per (k = ZEPHYRUM; k + I < cursus->numerus; k++)
        {
            constans OrbisFluminisPunctum* p =
                &flumina->puncta[cursus->primum + k];
            Locus labrum;
            Locus pes;
              f32 via;

            si (p->lapsus <= ZEPHYRUM)
            {
                perge;
            }
            labrum  = _locum(p);
            pes     = _locum(p + I);
            via     = _viam(&labrum, &pes);
            si (via < 1.0e-3f)
            {
                perge;
            }
            si (lapsus && numerus < capacitas)
            {
                OrbisLapsus* q = &lapsus[numerus];

                q->x          = pes.x;
                q->y          = pes.y;
                q->z          = pes.z;
                q->fluxus_x   = (pes.x - labrum.x) / via;
                q->fluxus_z   = (pes.z - labrum.z) / via;
                q->latitudo   = 2.0f * pes.semi;
                q->altitudo   = (f32)p->lapsus / (f32)FIXUS_UNUM;
                q->proiectum  = via;
            }
            numerus++;
        }
    }
    redde numerus;
}
