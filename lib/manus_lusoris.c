/* manus_lusoris.c - vide manus_lusoris.h */

#include "manus_lusoris.h"
#include "artus.h"
#include "heros.h"
#include "sceletus.h"
#include <math.h>
#include <string.h>

#define MORA_MAXIMA  250       /* ms */
#define CRESCENDI    4.5f      /* ponderis in secunda */
#define DECRESCENDI  3.0f
#define SEQUENDI     16.0f     /* quam cito metam novam petat */
#define PALMA        0.2f      /* a carpo ad medium manus, figurae */

structura ManusLusoris {
               Piscina* piscina;     /* figurae; cum ea vacatur */
       constans Statua* figura;      /* NIHIL: nulla adhuc iudicata */
                   b32  valet;
              Sceletus  sceletus;
    StereometriaMatrix* matrices;
                   s64  prius;
                   f32  pondus;      /* 0 .. 1, recte crescens */
                   i32  latus;
    StereometriaVector  meta;        /* in mundo */
};

ManusLusoris*
manus_lusoris_creare (
    Piscina* piscina)
{
    ManusLusoris* m =
        (ManusLusoris*)piscina_conari_allocare_ordinatum(piscina,
        magnitudo(ManusLusoris), VIII);

    si (m)
    {
        memset(m, ZEPHYRUM, magnitudo(*m));
        m->piscina = piscina_generare_dynamicum("manus_lusoris",
            I << XVI);
    }
    redde m && m->piscina ? m : NIHIL;
}

vacuum
manus_lusoris_exuere (
    ManusLusoris* m)
{
    si (m && m->piscina)
    {
        piscina_vacare(m->piscina);
        m->figura    = NIHIL;
        m->valet     = FALSUM;
        m->matrices  = NIHIL;
        m->pondus    = 0.0f;
    }
}

vacuum
manus_lusoris_destruere (
    ManusLusoris* m)
{
    si (m && m->piscina)
    {
        manus_lusoris_exuere(m);
        piscina_destruere(m->piscina);
        m->piscina = NIHIL;
    }
}

interior vacuum
_induere (
       ManusLusoris* m,
    constans Statua* figura,
             chorda* tituli)
{
    i32 k;

    manus_lusoris_exuere(m);
    m->figura = figura;
    si (!heros_figura_est(figura))
    {
        redde;
    }
    si (!tituli)
    {
        tituli = (chorda*)piscina_conari_allocare_ordinatum(m->piscina,
            (memoriae_index)figura->nodorum * magnitudo(chorda), VIII);
        per (k = ZEPHYRUM; tituli && k < figura->nodorum; k++)
        {
            tituli[k] = chorda_ex_literis(heros_articuli_titulus(k),
                m->piscina);
        }
    }
    m->matrices =
        (StereometriaMatrix*)piscina_conari_allocare_ordinatum(
        m->piscina, (memoriae_index)figura->nodorum
            * magnitudo(StereometriaMatrix), VIII);
    m->valet = tituli && m->matrices
        && sceletus_ossa_legere(&m->sceletus, figura, tituli,
            m->piscina)
        && m->sceletus.nodi[SCELETUS_BRACCHIUM] >= ZEPHYRUM
        && m->sceletus.nodi[SCELETUS_BRACCHIUM + I] >= ZEPHYRUM;
}

interior StereometriaVector
_umerus (
    constans ManusLusoris* m,
    constans StatuaLocata* l)
{
    constans f32* e = l->matrices[m->sceletus.nodi[
        (i32)SCELETUS_BRACCHIUM + m->latus]].e;

    redde stereometria_vector(e[XII], e[XIII], e[XIV]);
}

/* punctum mundi in spatium matricum: locatio gyrus cum scala est */
interior StereometriaVector
_in_figuram (
    constans StereometriaMatrix* q,
             StereometriaVector  p)
{
    f32 quadrata = q->e[ZEPHYRUM] * q->e[ZEPHYRUM] + q->e[I] * q->e[I]
        + q->e[II] * q->e[II];

    p.x       -= q->e[XII];
    p.y       -= q->e[XIII];
    p.z       -= q->e[XIV];
    quadrata  = quadrata > 0.0f ? 1.0f / quadrata : 0.0f;
    redde stereometria_scalare(stereometria_vector(
        q->e[ZEPHYRUM] * p.x + q->e[I] * p.y + q->e[II] * p.z,
        q->e[IV] * p.x + q->e[V] * p.y + q->e[VI] * p.z,
        q->e[VIII] * p.x + q->e[IX] * p.y + q->e[X] * p.z), quadrata);
}

b32
manus_lusoris_aptare (
                   ManusLusoris* m,
                         chorda* tituli,
                            s64  ms,
                            i32  latus,
    constans StereometriaVector* meta,
                   StatuaLocata* l)
{
    StereometriaVector umerus;
    StereometriaVector q;
                   s64 mora;
                   f32 dt;
                   f32 p;
                   b32 petit = FALSUM;

    si (!m || !m->piscina || !l->statua || !l->matrices)
    {
        redde FALSUM;
    }
    si (m->figura != l->statua)
    {
        _induere(m, l->statua, tituli);
        m->prius = ms;
    }
    mora      = ms - m->prius;
    mora      = mora < 0 ? 0 : mora > MORA_MAXIMA ? MORA_MAXIMA : mora;
    m->prius  = ms;
    dt        = (f32)mora / 1000.0f;
    si (   !m->valet || latus >= SCELETUS_LATERA
        || (!meta && m->pondus <= 0.0f))
    {
        redde FALSUM;
    }
    si (m->pondus <= 0.0f)
    {
        m->latus = latus;
    }
    si (meta && latus == m->latus)
    {
        umerus  = _umerus(m, l);
        q       = stereometria_subtrahere(_in_figuram(&l->locatio,
            *meta), umerus);
        /* quod a tergo est non petitur */
        petit   = q.z > (m->pondus > 0.0f ? -0.5f : -0.2f)
            * stereometria_longitudo(q);
        si (petit)
        {
            m->meta = m->pondus <= 0.0f ? *meta : stereometria_miscere(
                m->meta, *meta, 1.0f - (f32)exp(-(f64)(SEQUENDI
                    * dt)));
        }
    }
    m->pondus  += (petit ? CRESCENDI : -DECRESCENDI) * dt;
    m->pondus   = m->pondus < 0.0f ? 0.0f : m->pondus > 1.0f ? 1.0f
        : m->pondus;
    si (m->pondus <= 0.0f)
    {
        redde FALSUM;
    }
    memcpy(m->matrices, l->matrices, (memoriae_index)l->statua->nodorum
        * magnitudo(StereometriaMatrix));
    umerus  = _umerus(m, l);
    q       = stereometria_subtrahere(_in_figuram(&l->locatio, m->meta),
        umerus);
    /* carpus palma brevius it */
    {
        f32 longum = stereometria_longitudo(q);

        q = longum > PALMA ? stereometria_scalare(q, (longum - PALMA)
            / longum) : q;
    }
    p = m->pondus * m->pondus * (3.0f - 2.0f * m->pondus);
    (vacuum)artus_bracchium_tendere(&m->sceletus, m->matrices, m->latus,
        stereometria_addere(umerus, q), p);
    l->matrices = m->matrices;
    redde VERUM;
}
