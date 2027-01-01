/* vultus_lusoris.c - vide vultus_lusoris.h */

#include "vultus_lusoris.h"
#include "artus.h"
#include "heros.h"
#include "sceletus.h"
#include <math.h>
#include <string.h>

#define MORA_MAXIMA  250       /* ms */
#define CRESCENDI    3.0f      /* ponderis in secunda */
#define SEQUENDI     9.0f      /* quam cito caput metam novam petat */
#define INCIPIT      -0.17f    /* cosinus: C gradus a fronte */
#define DESINIT      -0.42f    /* CXV gradus */
#define PROXIMUM     0.15f     /* meta in ipso corpore: nihil */

structura VultusLusoris {
               Piscina* piscina;     /* figurae; cum ea vacatur */
       constans Statua* figura;      /* NIHIL: nulla adhuc iudicata */
                   b32  valet;
              Sceletus  sceletus;
    StereometriaMatrix* matrices;
                   s64  prius;
                   b32  aspicit;
                   f32  pondus;      /* 0 .. 1, recte crescens */
    StereometriaVector  directio;    /* a capite, in mundo, lenita */
};

VultusLusoris*
vultus_lusoris_creare (
    Piscina* piscina)
{
    VultusLusoris* v =
        (VultusLusoris*)piscina_conari_allocare_ordinatum(piscina,
        magnitudo(VultusLusoris), VIII);

    si (v)
    {
        memset(v, ZEPHYRUM, magnitudo(*v));
        v->piscina = piscina_generare_dynamicum("vultus_lusoris",
            I << XVI);
    }
    redde v && v->piscina ? v : NIHIL;
}

vacuum
vultus_lusoris_exuere (
    VultusLusoris* v)
{
    si (v && v->piscina)
    {
        piscina_vacare(v->piscina);
        v->figura    = NIHIL;
        v->valet     = FALSUM;
        v->matrices  = NIHIL;
        v->aspicit   = FALSUM;
        v->pondus    = 0.0f;
    }
}

vacuum
vultus_lusoris_destruere (
    VultusLusoris* v)
{
    si (v && v->piscina)
    {
        vultus_lusoris_exuere(v);
        piscina_destruere(v->piscina);
        v->piscina = NIHIL;
    }
}

interior vacuum
_induere (
      VultusLusoris* v,
    constans Statua* figura,
             chorda* tituli)
{
    i32 k;

    vultus_lusoris_exuere(v);
    v->figura = figura;
    si (!heros_figura_est(figura))
    {
        redde;
    }
    si (!tituli)
    {
        tituli = (chorda*)piscina_conari_allocare_ordinatum(v->piscina,
            (memoriae_index)figura->nodorum * magnitudo(chorda), VIII);
        per (k = ZEPHYRUM; tituli && k < figura->nodorum; k++)
        {
            tituli[k] = chorda_ex_literis(heros_articuli_titulus(k),
                v->piscina);
        }
    }
    v->matrices =
        (StereometriaMatrix*)piscina_conari_allocare_ordinatum(
        v->piscina, (memoriae_index)figura->nodorum
            * magnitudo(StereometriaMatrix), VIII);
    v->valet = tituli && v->matrices
        && sceletus_ossa_legere(&v->sceletus, figura, tituli,
            v->piscina)
        && v->sceletus.nodi[SCELETUS_CAPUT] >= ZEPHYRUM;
}

/* directio mundi in spatium matricum: locatio gyrus cum scala est,
 * ergo transposita satis est */
interior StereometriaVector
_in_figuram (
    constans StereometriaMatrix* m,
             StereometriaVector  d)
{
    redde stereometria_normalizare(stereometria_vector(
        m->e[ZEPHYRUM] * d.x + m->e[I] * d.y + m->e[II] * d.z,
        m->e[IV] * d.x + m->e[V] * d.y + m->e[VI] * d.z,
        m->e[VIII] * d.x + m->e[IX] * d.y + m->e[X] * d.z));
}

b32
vultus_lusoris_aptare (
                   VultusLusoris* v,
                          chorda* tituli,
                             s64  ms,
     constans StereometriaVector* meta,
                    StatuaLocata* l)
{
    StereometriaVector  caput;
                   s64  mora;
                   f32  dt;
                   f32  p;
          constans f32* e;

    si (!v || !v->piscina || !l->statua || !l->matrices)
    {
        redde FALSUM;
    }
    si (v->figura != l->statua)
    {
        _induere(v, l->statua, tituli);
        v->prius = ms;
    }
    mora      = ms - v->prius;
    mora      = mora < 0 ? 0 : mora > MORA_MAXIMA ? MORA_MAXIMA : mora;
    v->prius  = ms;
    dt        = (f32)mora / 1000.0f;
    si (!v->valet || (!meta && v->pondus <= 0.0f))
    {
        redde FALSUM;
    }
    e      = l->matrices[v->sceletus.nodi[SCELETUS_CAPUT]].e;
    caput  = stereometria_vector(e[XII], e[XIII], e[XIV]);
    si (meta)
    {
        StereometriaVector d = stereometria_subtrahere(*meta,
            stereometria_punctum_transformare(l->locatio, caput,
            NIHIL));
                       f32 longum = stereometria_longitudo(d);
                       f32 planum;
                       f32 ante;

        d       = longum > PROXIMUM ? stereometria_normalizare(d) : d;
        planum  = (f32)sqrt((f64)(d.x * d.x + d.z * d.z));
        ante    = planum > 0.0f ? _in_figuram(&l->locatio,
            stereometria_vector(d.x, 0.0f, d.z)).z : 0.0f;
        v->aspicit = longum > PROXIMUM
            && ante > (v->aspicit ? DESINIT : INCIPIT);
        si (v->aspicit)
        {
            v->directio = v->pondus <= 0.0f ? d
                : stereometria_normalizare(stereometria_miscere(
                    v->directio, d, 1.0f - (f32)exp(
                        -(f64)(SEQUENDI * dt))));
        }
    }
    alioquin
    {
        v->aspicit = FALSUM;
    }
    v->pondus  += (v->aspicit ? CRESCENDI : -CRESCENDI) * dt;
    v->pondus  = v->pondus < 0.0f ? 0.0f : v->pondus > 1.0f ? 1.0f
        : v->pondus;
    si (v->pondus <= 0.0f)
    {
        redde FALSUM;
    }
    memcpy(v->matrices, l->matrices, (memoriae_index)l->statua->nodorum
        * magnitudo(StereometriaMatrix));
    p = v->pondus * v->pondus * (3.0f - 2.0f * v->pondus);
    (vacuum)artus_spectare(&v->sceletus, v->matrices,
        stereometria_addere(caput, stereometria_scalare(_in_figuram(
            &l->locatio, v->directio), 100.0f)), p);
    l->matrices = v->matrices;
    redde VERUM;
}
