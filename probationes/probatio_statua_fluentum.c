/* probatio_statua_fluentum.c - aqua fluens statuarum: reticulum in
 * forma fluminum, lapsus ut fontes, versus et mensura eorum */

#include "latina.h"
#include "credo.h"
#include "piscina.h"
#include "genitor_cataracta_schisti.h"
#include "genitor.h"
#include "statua_fluentum.h"
#include "stereometria.h"
#include <string.h>

interior vacuum
_ponere (
        GenitorPetitio* p,
    constans character* titulus,
                   f32  valor)
{
    s32 k = genitor_parametrum_invenire(genitor_cataracta_schisti(),
        titulus);

    CREDO_NECESSE (k >= ZEPHYRUM);
    CREDO_VERUM (genitor_valorem_ponere(genitor_cataracta_schisti(), p,
        k,
        valor));
}

/* lapsus parvus, cursus versus +z; @aqua 0 sicca */
interior StatuaFluentum*
_legere (
    Piscina* piscina,
        f32  aqua,
        f32  x)
{
         GenitorPetitio  p;
           StatuaLocata  l;
                 Statua* s;
     StereometriaMatrix* m;
                    i32  k;

    genitor_petitio_ordinaria(genitor_cataracta_schisti(), &p);
    _ponere(&p, "gradus", 2.0f);
    _ponere(&p, "altitudo", 16.0f);
    _ponere(&p, "latitudo", 12.0f);
    _ponere(&p, "cella", 1.0f);
    _ponere(&p, "inclinatio", 10.0f);
    _ponere(&p, "directio", 270.0f);
    _ponere(&p, "aqua", aqua);
    s = genitor_gignere(genitor_cataracta_schisti(), &p, piscina);
    CREDO_NECESSE (s != NIHIL);
    m = (StereometriaMatrix*)piscina_allocare(piscina,
        (memoriae_index)s->nodorum * magnitudo(*m));
    CREDO_NECESSE (m != NIHIL);
    per (k = ZEPHYRUM; k < s->nodorum; k++)
    {
        m[k] = stereometria_identitas();
    }
    memset(&l, ZEPHYRUM, magnitudo(l));
    l.statua    = s;
    l.matrices  = m;
    l.locatio   = stereometria_translatio(stereometria_vector(x, 0.0f,
        0.0f));
    redde statua_fluentum_legere(piscina, &l, I);
}

interior vacuum
_sectio_forma (
    CredoContextus* c)
{
    StatuaFluentum* f        = _legere(c->piscina, 1.0f, 0.0f);
    StatuaFluentum* t        = _legere(c->piscina, 1.0f, 100.0f);
               b32  sana     = VERUM;
               b32  mota     = VERUM;
               i32  albae    = ZEPHYRUM;
               i32  quietae  = ZEPHYRUM;
               i32  k;

    CREDO_NECESSE (f != NIHIL && t != NIHIL);
    CREDO_NECESSE (f->indicum > ZEPHYRUM
        && f->indicum == t->indicum);
    CREDO_AEQUALIS_I32 (f->indicum % III, ZEPHYRUM);
    per (k = ZEPHYRUM; k < f->indicum; k++)
    {
        sana = sana && f->indices[k] < f->verticum;
    }
    per (k = ZEPHYRUM; k < f->verticum; k++)
    {
        constans f32* v = f->vertices + k * STATUA_FLUENTI_VERTEX;
        constans f32* w = t->vertices + k * STATUA_FLUENTI_VERTEX;
                 f32  d = w[ZEPHYRUM] - v[ZEPHYRUM] - 100.0f;

        sana = sana && v[V] == 1.0f && v[VI] >= 0.0f && v[VI] <= 1.0f;
        mota = mota && d < 0.001f && d > -0.001f && w[II] == v[II];
        albae += v[VI] == 1.0f ? I : ZEPHYRUM;
        quietae += v[VI] == 0.0f ? I : ZEPHYRUM;
    }
    CREDO_VERUM (sana);
    CREDO_VERUM (mota);
    /* et lapsus et stagna */
    CREDO_MAIOR_I32 (albae, ZEPHYRUM);
    CREDO_MAIOR_I32 (quietae, ZEPHYRUM);
}

interior vacuum
_sectio_lapsus (
    CredoContextus* c)
{
    StatuaFluentum* f = _legere(c->piscina, 1.0f, 0.0f);
               i32  k;

    CREDO_NECESSE (f != NIHIL);
    CREDO_MAIOR_I32 (f->fontium, ZEPHYRUM);
    per (k = ZEPHYRUM; k < f->fontium; k++)
    {
        constans AspergoFons* q = &f->fontes[k];
                         f32  d = q->fluxus_x * q->fluxus_x
                             + q->fluxus_z * q->fluxus_z;

        CREDO_VERUM (d > 0.999f && d < 1.001f);
        CREDO_VERUM (q->latitudo > 0.0f && q->proiectum >= 0.0f);
        CREDO_VERUM (q->altitudo >= ASPERGO_ALTITUDO_MINIMA
            && q->altitudo < 12.0f);
    }
    /* primus secundum cursum fluit */
    CREDO_VERUM (f->fontes[ZEPHYRUM].fluxus_z > 0.5f);
}

interior vacuum
_sectio_sicca (
    CredoContextus* c)
{
    StatuaFluentum* f = _legere(c->piscina, 0.0f, 0.0f);

    CREDO_NECESSE (f != NIHIL);
    CREDO_AEQUALIS_I32 (f->indicum, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (f->fontium, ZEPHYRUM);
    CREDO_VERUM (statua_fluentum_legere(c->piscina, NIHIL, I) == NIHIL);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "forma", _sectio_forma, NIHIL, NIHIL, NIHIL, NIHIL },
    { "lapsus", _sectio_lapsus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "sicca", _sectio_sicca, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("statua_fluentum", SECTIONES);
}
