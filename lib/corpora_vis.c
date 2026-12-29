/* corpora_vis.c - vide corpora_vis.h */

#include "corpora_vis.h"
#include "corpora_interna.h"
#include <math.h>
#include <string.h>

/* linea non ad punctum proximum ipsum it, quod saepe solum aut murum
 * tangit, sed tantam partem versus medium rei */
#define PARS_INTUS  0.2f
#define MINIMA      1.0e-4f

CorporaVis
corpora_vis_ordinaria (
    StereometriaVector locus,
                   f32 radius,
                   f32 impulsus)
{
    CorporaVis v;

    memset(&v, ZEPHYRUM, magnitudo(v));
    v.locus             = locus;
    v.radius            = radius;
    v.impulsus          = impulsus;
    v.margo             = 0.25f;
    v.sursum            = 0.35f;
    v.celeritas_maxima  = 14.0f;
    redde v;
}

interior StereometriaVector
_directio (
    StereometriaVector a,
    StereometriaVector ad,
    StereometriaVector medium)
{
    StereometriaVector d = stereometria_subtrahere(ad, a);
                   f32 l = (f32)sqrt((f64)stereometria_productum(d, d));

    si (!(l > MINIMA))
    {
        d = stereometria_subtrahere(medium, a);
        l = (f32)sqrt((f64)stereometria_productum(d, d));
    }
    redde l > MINIMA ? stereometria_scalare(d, 1.0f / l)
        : stereometria_vector(0.0f, 1.0f, 0.0f);
}

/* FALSUM si extra radium aut post murum */
interior b32
_tactum_facere (
    constans CorporaMundus* mundus,
       constans CorporaVis* v,
        StereometriaVector  proximum,
        StereometriaVector  medium,
                       f32  distantia,
          CorporaVisTactus* t)
{
    si (   !(distantia <= v->radius)
        || !corpora_linea_patet(mundus, v->locus,
        stereometria_addere(proximum,
            stereometria_scalare(stereometria_subtrahere(medium,
            proximum), PARS_INTUS))))
    {
        redde FALSUM;
    }
    memset(t, ZEPHYRUM, magnitudo(*t));
    t->pars       = 1.0f - (1.0f - v->margo) * distantia / v->radius;
    t->distantia  = distantia;
    t->locus      = proximum;
    t->directio   = _directio(v->locus, proximum, medium);
    redde t->pars > 0.0f;
}

/* forma corporis proxima */
interior b32
_corpus_temptare (
    constans CorporaMundus* mundus,
       constans CorporaVis* v,
     constans CorporaLocus* l,
          CorporaVisTactus* t)
{
    StereometriaVector proximum  = l->centrum;
                   f32 minima    = -1.0f;
                   s32 f;

    per (f = l->forma_prima; f >= ZEPHYRUM; )
    {
              CorporaForma forma;
              CorporaSitus situs;
        StereometriaVector p;
                       f32 d;

        f = corpora_formam_legere(mundus, f, &forma, &situs);
        d = corpora_proximum(&forma, &situs, v->locus, v->radius, &p);
        si (d >= 0.0f && (minima < 0.0f || d < minima))
        {
            minima    = d;
            proximum  = p;
        }
    }
    redde minima >= 0.0f && _tactum_facere(mundus, v, proximum,
        l->centrum, minima, t);
}

interior vacuum
_pellere (
             CorporaMundus* mundus,
       constans CorporaVis* v,
     constans CorporaLocus* l,
 constans CorporaVisTactus* t)
{
    StereometriaVector d          = t->directio;
                   f32 celeritas  = v->impulsus * t->pars / l->moles;
                   f32 longitudo;

    d.y        += v->sursum;
    longitudo  = (f32)sqrt((f64)stereometria_productum(d, d));
    si (celeritas > v->celeritas_maxima)
    {
        celeritas = v->celeritas_maxima;
    }
    si (longitudo > MINIMA)
    {
        (vacuum)corpora_impellere(mundus, l->manubrium,
            stereometria_scalare(d, celeritas * l->moles / longitudo),
            t->locus);
    }
}

interior b32
_metam_temptare (
    constans CorporaMundus* mundus,
       constans CorporaVis* v,
      constans CorporaMeta* m,
          CorporaVisTactus* t)
{
    StereometriaVector u = stereometria_subtrahere(m->b, m->a);
    StereometriaVector o = stereometria_subtrahere(v->locus, m->a);
                   f32 quadratum = stereometria_productum(u, u);
                   f32 s = quadratum > 0.0f ? stereometria_productum(o,
                       u)
                       / quadratum : 0.0f;
    StereometriaVector medium;
    StereometriaVector d;
                   f32 l;

    s       = s < 0.0f ? 0.0f : s > 1.0f ? 1.0f : s;
    medium  = stereometria_addere(m->a, stereometria_scalare(u, s));
    d       = stereometria_subtrahere(v->locus, medium);
    l       = (f32)sqrt((f64)stereometria_productum(d, d));
    si (!(l < 1.0e12f) || !(m->radius >= 0.0f))
    {
        redde FALSUM;
    }
    si (!(l > m->radius))
    {
        redde _tactum_facere(mundus, v, v->locus, medium, 0.0f, t);
    }
    redde _tactum_facere(mundus, v, stereometria_addere(medium,
        stereometria_scalare(d, m->radius / l)),
        medium, l - m->radius, t);
}

interior b32
_bona (
    constans CorporaVis* v)
{
    redde v->radius > 0.0f && v->radius < 1.0e6f
        && v->impulsus >= 0.0f && v->impulsus < 1.0e12f
        && v->margo >= 0.0f && v->margo <= 1.0f
        && v->sursum >= 0.0f && v->sursum < 1.0e6f
        && v->celeritas_maxima >= 0.0f && v->celeritas_maxima < 1.0e6f
        && stereometria_productum(v->locus, v->locus) < 1.0e24f;
}

interior b32
_locum_temptare (
    constans CorporaMundus* mundus,
       constans CorporaVis* v,
                       i32  index,
              CorporaLocus* l,
          CorporaVisTactus* t)
{
    StereometriaVector d;
                   f32 longe;

    si (   !corpora_locum_legere(mundus, index, l)
        || l->genus != CORPORA_MOBILE
        || (l->manubrium.index == v->auctor.index
            && l->manubrium.generatio == v->auctor.generatio))
    {
        redde FALSUM;
    }
    d      = stereometria_subtrahere(l->centrum, v->locus);
    longe  = v->radius + l->radius;
    si (   stereometria_productum(d, d) > longe * longe
        || !_corpus_temptare(mundus, v, l, t))
    {
        redde FALSUM;
    }
    t->index   = index;
    t->corpus  = l->manubrium;
    redde VERUM;
}

b32
corpora_vis_tangit (
    constans CorporaMundus* mundus,
       constans CorporaVis* v,
          CorporaManubrium  corpus,
          CorporaVisTactus* tactus)
{
    CorporaLocus l;

    redde mundus && v && tactus && _bona(v)
        && corpora_vivit(mundus, corpus)
        && _locum_temptare(mundus, v, corpus.index, &l, tactus);
}

i32
corpora_vim_effundere (
          CorporaMundus* mundus,
    constans CorporaVis* v,
   constans CorporaMeta* metae,
                    i32  metarum,
       CorporaVisTactus* tacti,
                    i32  capacitas)
{
         CorporaLocus l;
     CorporaVisTactus t;
                  i32 loci     = corpora_loci(mundus);
                  i32 numerus  = ZEPHYRUM;
                  i32 k;

    si (   !mundus || !v || !_bona(v) || (metarum && !metae)
        || (capacitas && !tacti))
    {
        redde ZEPHYRUM;
    }
    per (k = ZEPHYRUM; k < loci; k++)
    {
        si (!_locum_temptare(mundus, v, k, &l, &t))
        {
            perge;
        }
        _pellere(mundus, v, &l, &t);
        si (numerus < capacitas)
        {
            tacti[numerus] = t;
        }
        numerus++;
    }
    per (k = ZEPHYRUM; k < metarum; k++)
    {
        si (!_metam_temptare(mundus, v, &metae[k], &t))
        {
            perge;
        }
        t.est_meta  = VERUM;
        t.index     = k;
        si (numerus < capacitas)
        {
            tacti[numerus] = t;
        }
        numerus++;
    }
    redde numerus;
}
