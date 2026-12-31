/* probatio_oppidum_substructio.c - murus sustinens et scalae ad ripam
 * in clivo ficto cuius ora in flumen cadit */

#include "latina.h"
#include "credo.h"
#include "mundus.h"
#include "mundus_solum.h"
#include "oppidum.h"
#include "oppidum_ripa.h"
#include "oppidum_statua.h"
#include "oppidum_substructio.h"
#include "piscina.h"
#include "statua.h"
#include "statua_structor.h"
#include <math.h>
#include <string.h>

#define U        OPPIDUM_UNITAS
#define NORMA    1024
#define ORA      (U * 104)      /* hic rupes cadit */
#define FUNDUS   (U * 24)
#define LIBRA    (U * 27)       /* aqua */

nomen structura {
    b32 rupes;
} Terra;

/* clivus lenis; ultra ORAM rupes III per unitatem ad fundum fluminis */
interior s32
_altitudo (
    constans vacuum* datum,
                s32  x,
                s32  z)
{
     constans Terra* t        = (constans Terra*)datum;
                s32  lateris  = (x < ZEPHYRUM ? -x : x) - U * XL;
                s32  y        = U * CIV - z * III / X;

    y -= lateris > ZEPHYRUM ? lateris / V : ZEPHYRUM;
    si (t->rupes && z > ORA)
    {
        /* extra oppidum lenior: ibi scalae descendunt */
        y -= (z - ORA) * (lateris > U * LX ? I : III);
        y = y < FUNDUS ? FUNDUS : y;
    }
    redde y;
}

interior s32
_aqua (
    constans vacuum* datum,
                s32  x,
                s32  z)
{
    (vacuum)x;
    redde ((constans Terra*)datum)->rupes && z > ORA ? LIBRA
        : OPPIDUM_RIPA_SICCA;
}

interior Oppidum*
_oppidum (
           Piscina* p,
    constans Terra* t)
{
    OppidumPraecepta q = oppidum_praecepta_ordinaria();

    q.semen = II;
    redde oppidum_struere(p, &q, _altitudo, t);
}

interior vacuum
_sectio_murus (
    CredoContextus* c)
{
                 Terra  t;
               Oppidum* o;
    OppidumSubstructio* m;
    OppidumSubstructio* n;
                   s32  k;

    t.rupes = VERUM;
    CREDO_NECESSE_NON_NIHIL(o = _oppidum(c->piscina, &t));
    CREDO_NECESSE_NON_NIHIL(m = oppidum_substruere(c->piscina, o));
    CREDO_NECESSE_NON_NIHIL(n = oppidum_substruere(c->piscina, o));
    CREDO_VERUM(memcmp(m, n, magnitudo(*m)) == ZEPHYRUM);
    CREDO_MAIOR_S32(m->camporum, III);
    CREDO_MAIOR_S32(m->pilarum, m->camporum);
    per (k = ZEPHYRUM; k < m->camporum; k++)
    {
        constans OppidumCampus* q = &m->campi[k];

        CREDO_MAIOR_S32(q->summum, q->imum);
        CREDO_MAIOR_S32(q->a, -I);
        CREDO_MINOR_S32(q->b, m->pilarum);
        CREDO_VERUM(!q->arcus || q->ortus + q->radius < q->summum);
        CREDO_VERUM(!q->arcus || q->ortus > q->imum);
        CREDO_VERUM(!q->inferior || (q->arcus && m->zona < q->ortus));
    }
    CREDO_GRADUS("pes cuiusque pilae in terra est");
    per (k = ZEPHYRUM; k < m->pilarum; k++)
    {
        constans OppidumPila* p = &m->pilae[k];
                         s32  e =
                             oppidum_substructionis_foras(p->summum,
                             p->imum, OPPIDUM_SUBSTRUCTIO_PILA);

        CREDO_MAIOR_S32(oppidum_solum(o, p->x + p->n_x * e / NORMA,
                p->z + p->n_z * e / NORMA), p->imum);
    }
}

interior vacuum
_sectio_sine_rupe (
    CredoContextus* c)
{
                 Terra  t;
               Oppidum* o;
    OppidumSubstructio* m;
           OppidumRipa* r;

    t.rupes = FALSUM;
    CREDO_NECESSE_NON_NIHIL(o = _oppidum(c->piscina, &t));
    CREDO_NECESSE_NON_NIHIL(m = oppidum_substruere(c->piscina, o));
    CREDO_AEQUALIS_S32(m->camporum, ZEPHYRUM);
    CREDO_AEQUALIS_S32(m->pilarum, ZEPHYRUM);
    CREDO_NECESSE_NON_NIHIL(r = oppidum_viam_ripae_ducere(c->piscina, o,
            m, _aqua, &t));
    CREDO_FALSUM(r->adest);
    CREDO_NIHIL(oppidum_substruere(NIHIL, o));
    CREDO_NIHIL(oppidum_viam_ripae_ducere(c->piscina, NIHIL, NIHIL,
            _aqua, &t));
}

interior vacuum
_sectio_ripa (
    CredoContextus* c)
{
                     Terra  t;
                   Oppidum* o;
        OppidumSubstructio* m;
               OppidumRipa* r;
               OppidumRipa* s;
    constans OppidumTaenia* v;
                       s32  k;
                       s32  finis;

    t.rupes = VERUM;
    CREDO_NECESSE_NON_NIHIL(o = _oppidum(c->piscina, &t));
    CREDO_NECESSE_NON_NIHIL(m = oppidum_substruere(c->piscina, o));
    CREDO_NECESSE_NON_NIHIL(r = oppidum_viam_ripae_ducere(c->piscina, o,
            m, _aqua, &t));
    CREDO_NECESSE_NON_NIHIL(s = oppidum_viam_ripae_ducere(c->piscina, o,
            m, _aqua, &t));
    CREDO_NECESSE(r->adest);
    CREDO_VERUM(memcmp(r, s, magnitudo(*r)) == ZEPHYRUM);
    v      = &r->via;
    finis  = v->puncta - I;
    CREDO_VERUM(v->genus == (i32)OPPIDUM_SCALAE);
    CREDO_GRADUS("ad aquam, sicca");
    CREDO_MAIOR_S32(v->y[finis], LIBRA - I);
    CREDO_MINOR_S32(v->y[finis], LIBRA + U * II);
    CREDO_GRADUS("a margine viae carrariae");
    {
        s32 optimum    = U * 1000;
        s32 initium_x  = (v->a_x[ZEPHYRUM] + v->b_x[ZEPHYRUM]) / II;
        s32 initium_z  = (v->a_z[ZEPHYRUM] + v->b_z[ZEPHYRUM]) / II;
        s32 altitudo   = ZEPHYRUM;
        s32 i;

        per (k = ZEPHYRUM; k < o->taeniarum; k++)
        {
            constans OppidumTaenia* w = &o->taeniae[k];

            per (i = ZEPHYRUM; w->genus == OPPIDUM_VIA_PORTAE && i
                < w->puncta; i++)
            {
                s32 d_x = initium_x - (w->a_x[i] + w->b_x[i]) / II;
                s32 d_z = initium_z - (w->a_z[i] + w->b_z[i]) / II;
                s32 d   = (d_x < ZEPHYRUM ? -d_x : d_x) + (d_z
                    < ZEPHYRUM ? -d_z : d_z);

                /* in ipsa via, ad altitudinem eius: nulla rima */
                si (d < optimum)
                {
                    altitudo = w->y[i];
                }
                optimum = d < optimum ? d : optimum;
            }
        }
        CREDO_MINOR_S32(optimum, U * VII);
        CREDO_MAIOR_S32(v->y[ZEPHYRUM], altitudo - U);
        CREDO_MINOR_S32(v->y[ZEPHYRUM], altitudo + U);
    }
    CREDO_GRADUS("nusquam sub terra, nusquam nimis ardua");
    per (k = ZEPHYRUM; k <= finis; k++)
    {
        CREDO_MAIOR_S32(v->y[k] + U / IV, oppidum_solum(o, v->a_x[k],
                v->a_z[k]));
        CREDO_MAIOR_S32(v->y[k] + U / IV, oppidum_solum(o, v->b_x[k],
                v->b_z[k]));
        CREDO_MAIOR_S32(v->y[k], r->imum_a[k]);
        CREDO_MAIOR_S32(v->y[k], r->imum_b[k]);
        si (k > ZEPHYRUM)
        {
            s32 casus_unus = v->y[k - I] - v->y[k];

            casus_unus = casus_unus < ZEPHYRUM ? -casus_unus
                : casus_unus;
            CREDO_MINOR_S32(casus_unus, U * XI / IV);
        }
    }
}

interior vacuum
_sectio_pictura (
    CredoContextus* c)
{
                 Terra  t;
               Oppidum* o;
    OppidumSubstructio* m;
           OppidumRipa* r;
        StatuaStructor* s;
                Statua* statua;
                   s32  materia;

    t.rupes = VERUM;
    CREDO_NECESSE_NON_NIHIL(o = _oppidum(c->piscina, &t));
    CREDO_NECESSE_NON_NIHIL(m = oppidum_substruere(c->piscina, o));
    CREDO_NECESSE_NON_NIHIL(r = oppidum_viam_ripae_ducere(c->piscina, o,
            m, _aqua, &t));
    CREDO_NECESSE_NON_NIHIL(s = statua_structor_creare(c->piscina));
    materia = statua_structor_materia(s, 180.0f, 170.0f, 160.0f,
        FALSUM);
    oppidum_substructionem_pingere(s, materia, m);
    oppidum_ripam_pingere(s, materia, materia, r, FALSUM);
    oppidum_ripam_pingere(s, materia, materia, r, VERUM);
    CREDO_NECESSE_NON_NIHIL(statua = statua_structor_finire(s));
}

#define TABULAE_LATUS  900
#define CELLA          0.25f
/* quam longe corpus a proximo puncto itineris esse licet cum id
 * attigit */
#define PROPE          0.5f

nomen structura {
     MundusSolum solum;
    MundusCorpus corpus;
          Mundus mundus;
} Iter;

/* triangula statuae in tabulam: cella altitudinem summam super centrum
 * suum accipit, ut terrenum_tesserae opera posita legit */
interior vacuum
_statuam_calcare (
        MundusSolum* s,
    constans Statua* statua)
{
    i32 k;

    per (k = ZEPHYRUM; k + II < statua->indicum; k += III)
    {
        constans f32* a = &statua->positiones[statua->indices[k] * III];
        constans f32* b = &statua->positiones[statua->indices[k + I]
            * III];
        constans f32* e = &statua->positiones[statua->indices[k + II]
            * III];
        f32 area = (b[ZEPHYRUM] - a[ZEPHYRUM]) * (e[II] - a[II])
            - (e[ZEPHYRUM] - a[ZEPHYRUM]) * (b[II] - a[II]);
        f32 x0 = (f32)fmin(fmin(a[ZEPHYRUM], b[ZEPHYRUM]), e[ZEPHYRUM]);
        f32 x1 = (f32)fmax(fmax(a[ZEPHYRUM], b[ZEPHYRUM]), e[ZEPHYRUM]);
        f32 z0 = (f32)fmin(fmin(a[II], b[II]), e[II]);
        f32 z1 = (f32)fmax(fmax(a[II], b[II]), e[II]);
        s32 i;
        s32 j;

        si (area > -1.0e-6f && area < 1.0e-6f)
        {
            perge;
        }
        per (j = (s32)((z0 - s->origo_z) / CELLA); j <= (s32)((z1
            - s->origo_z) / CELLA); j++)
        {
            per (i = (s32)((x0 - s->origo_x) / CELLA); i <= (s32)((x1
                - s->origo_x) / CELLA); i++)
            {
                f32 x = s->origo_x + ((f32)i + 0.5f) * CELLA;
                f32 z = s->origo_z + ((f32)j + 0.5f) * CELLA;
                f32 u = ((b[ZEPHYRUM] - x) * (e[II] - z) - (e[ZEPHYRUM]
                    - x) * (b[II] - z)) / area;
                f32 v = ((e[ZEPHYRUM] - x) * (a[II] - z) - (a[ZEPHYRUM]
                    - x) * (e[II] - z)) / area;
                f32 y;
                s32 q = j * TABULAE_LATUS + i;

                si (   i < ZEPHYRUM || j < ZEPHYRUM
                    || i >= TABULAE_LATUS
                    || j >= TABULAE_LATUS || u < -0.001f || v < -0.001f
                    || u + v > 1.001f)
                {
                    perge;
                }
                y = u * a[I] + v * b[I] + (1.0f - u - v) * e[I];
                si (y > s->altitudines[q])
                {
                    s->altitudines[q] = y;
                }
            }
        }
    }
}

interior f32
_medium (
    s32 a,
    s32 b)
{
    redde (f32)(a + b) * 0.5f / (f32)U;
}

/* per puncta viae ire. Redde: index puncti non attacti, aut -1 */
interior s32
_viam_ire (
                       Iter* w,
     constans OppidumTaenia* v,
                        s32  a,
                        s32  b,
                        f32* summa_discrepantia)
{
    s32 passus = a < b ? I : -I;
    s32 k;

    per (k = a; k != b + passus; k += passus)
    {
        f32 x = _medium(v->a_x[k], v->b_x[k]);
        f32 z = _medium(v->a_z[k], v->b_z[k]);
        s32 q;

        per (q = ZEPHYRUM; q < 1200; q++)
        {
            f32 d_x    = x - w->corpus.x;
            f32 d_z    = z - w->corpus.z;
            f32 longa  = (f32)sqrt((f64)(d_x * d_x + d_z * d_z));

            si (longa < PROPE)
            {
                frange;
            }
            w->corpus.intendit    = VERUM;
            w->corpus.intentum_x  = d_x / longa;
            w->corpus.intentum_z  = d_z / longa;
            mundus_gradi(&w->mundus, 1.0f / 60.0f);
        }
        si (q == 1200)
        {
            redde k;
        }
        {
            f32 d = w->corpus.y - (f32)v->y[k] / (f32)U;

            d = d < 0.0f ? -d : d;
            *summa_discrepantia = d > *summa_discrepantia ? d
                : *summa_discrepantia;
        }
    }
    redde -I;
}

/* corpus verum a via carraria ad aquam descendit et redit */
interior vacuum
_sectio_gradi (
    CredoContextus* c)
{
                     Terra  t;
                   Oppidum* o;
        OppidumSubstructio* m;
               OppidumRipa* r;
               OppidumPars  pars;
                      Iter* w;
    constans OppidumTaenia* v;
                       f32  discrepantia = 0.0f;
                       s32  finis;
                       s32  k;

    t.rupes = VERUM;
    CREDO_NECESSE_NON_NIHIL(o = _oppidum(c->piscina, &t));
    CREDO_NECESSE_NON_NIHIL(m = oppidum_substruere(c->piscina, o));
    CREDO_NECESSE_NON_NIHIL(r = oppidum_viam_ripae_ducere(c->piscina, o,
            m, _aqua, &t));
    CREDO_NECESSE(r->adest);
    CREDO_NECESSE(oppidum_rupis_statuas_struere(c->piscina, o, m, r,
        NIHIL, NIHIL, &pars));
    CREDO_NECESSE_NON_NIHIL(w = (Iter*)piscina_allocare(c->piscina,
            magnitudo(Iter)));
    memset(w, ZEPHYRUM, magnitudo(*w));
    v                  = &r->via;
    finis              = v->puncta - I;
    w->solum.latitudo  = TABULAE_LATUS;
    w->solum.altitudo  = TABULAE_LATUS;
    w->solum.origo_x      = _medium(v->a_x[ZEPHYRUM], v->a_x[finis])
        - (f32)TABULAE_LATUS * CELLA * 0.5f;
    w->solum.origo_z      = _medium(v->a_z[ZEPHYRUM], v->a_z[finis])
        - (f32)TABULAE_LATUS * CELLA * 0.5f;
    w->solum.genera       = (i8*)piscina_allocare(c->piscina,
        TABULAE_LATUS * TABULAE_LATUS);
    w->solum.altitudines  = (f32*)piscina_allocare(c->piscina,
        TABULAE_LATUS * TABULAE_LATUS * magnitudo(f32));
    CREDO_NECESSE(w->solum.genera && w->solum.altitudines);
    per (k = ZEPHYRUM; k < TABULAE_LATUS * TABULAE_LATUS; k++)
    {
        f32 x = w->solum.origo_x + ((f32)(k % TABULAE_LATUS) + 0.5f)
            * CELLA;
        f32 z = w->solum.origo_z + ((f32)(k / TABULAE_LATUS) + 0.5f)
            * CELLA;

        w->solum.genera[k]       = (i8)MUNDUS_SOLUM_GRESSIBILE;
        w->solum.altitudines[k]  = (f32)oppidum_solum(o, (s32)(x
            * (f32)U), (s32)(z * (f32)U)) / (f32)U;
    }
    _statuam_calcare(&w->solum, pars.gressus);
    w->corpus.radius    = MUNDUS_CORPORIS_RADIUS;
    w->mundus.solum     = &w->solum;
    w->mundus.corpora   = &w->corpus;
    w->mundus.corporum  = I;
    CREDO_NECESSE(mundus_corpus_ponere(&w->mundus, &w->corpus,
        _medium(v->a_x[ZEPHYRUM], v->b_x[ZEPHYRUM]),
        _medium(v->a_z[ZEPHYRUM], v->b_z[ZEPHYRUM])));
    CREDO_GRADUS("deorsum");
    CREDO_AEQUALIS_S32(_viam_ire(w, v, ZEPHYRUM, finis, &discrepantia),
        -I);
    CREDO_GRADUS("sursum");
    CREDO_AEQUALIS_S32(_viam_ire(w, v, finis, ZEPHYRUM, &discrepantia),
        -I);
    CREDO_GRADUS("in gradibus, non iuxta");
    CREDO_VERUM(discrepantia < 1.0f);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "murus", _sectio_murus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "sine_rupe", _sectio_sine_rupe, NIHIL, NIHIL, NIHIL, NIHIL },
    { "ripa", _sectio_ripa, NIHIL, NIHIL, NIHIL, NIHIL },
    { "gradi", _sectio_gradi, NIHIL, NIHIL, NIHIL, NIHIL },
    { "pictura", _sectio_pictura, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("oppidum_substructio", SECTIONES);
}
