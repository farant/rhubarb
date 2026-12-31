/* probatio_oppidum_substructio.c - murus sustinens et scalae ad ripam
 * in clivo ficto cuius ora in flumen cadit */

#include "latina.h"
#include "credo.h"
#include "oppidum.h"
#include "oppidum_ripa.h"
#include "oppidum_substructio.h"
#include "piscina.h"
#include "statua.h"
#include "statua_structor.h"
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
        s32 optimum = U * 1000;
        s32 i;

        per (k = ZEPHYRUM; k < o->taeniarum; k++)
        {
            constans OppidumTaenia* w = &o->taeniae[k];

            per (i = ZEPHYRUM; w->genus == OPPIDUM_VIA_PORTAE && i
                < w->puncta; i++)
            {
                s32 d_x = v->a_x[ZEPHYRUM] - w->a_x[i];
                s32 d_z = v->a_z[ZEPHYRUM] - w->a_z[i];
                s32 d   = (d_x < ZEPHYRUM ? -d_x : d_x) + (d_z
                    < ZEPHYRUM ? -d_z : d_z);

                optimum = d < optimum ? d : optimum;
            }
        }
        CREDO_MINOR_S32(optimum, U * XII);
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

hic_manens constans CredoSectio SECTIONES[] = {
    { "murus", _sectio_murus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "sine_rupe", _sectio_sine_rupe, NIHIL, NIHIL, NIHIL, NIHIL },
    { "ripa", _sectio_ripa, NIHIL, NIHIL, NIHIL, NIHIL },
    { "pictura", _sectio_pictura, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("oppidum_substructio", SECTIONES);
}
