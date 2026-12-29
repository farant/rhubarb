/* probatio_corpora_vis.c - vide corpora_vis.h
 *
 * Decrementum, murus, volutatio, excitatio, metae, ordo, capacitas,
 * argumenta prava; bita: digestum fixum, idem filis quotlibet.
 */
#include "latina.h"
#include "corpora.h"
#include "corpora_forma.h"
#include "corpora_vis.h"
#include "credo.h"
#include "opifices.h"
#include "piscina.h"
#include "sors.h"
#include "stereometria.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define SEMEN             0xB1A5u
#define BITORUM_DIGESTUM  0x83468D38u
#define TACTI             CXXVIII

nomen structura {
          Piscina* piscina;
    CorporaMundus* mundus;
} Theatrum;

interior StereometriaVector
_v (
    f32 x,
    f32 y,
    f32 z)
{
    redde stereometria_vector(x, y, z);
}

/* tres numeri ordine certo: argumenta C ordine incerto computat */
interior StereometriaVector
_fortuitum (
                  Sors* s,
    StereometriaVector  imum,
    StereometriaVector  latitudo)
{
    f32 x = sors_f32(s);
    f32 y = sors_f32(s);
    f32 z = sors_f32(s);

    redde _v(imum.x + x * latitudo.x, imum.y + y * latitudo.y,
        imum.z + z * latitudo.z);
}

interior vacuum
_aperire (
    Theatrum* t,
         f32  gravitas)
{
    CorporaCapacitas c = corpora_capacitas_ordinaria();
        CorporaMores m = corpora_mores_ordinarii();

    c.corpora     = CCLVI;
    c.formae      = CCLVI;
    c.tactus      = 4096u;
    c.convexa     = CXXVIII;
    m.gravitas.y  = gravitas;
    t->piscina    = piscina_generare_dynamicum("probatio_corpora_vis",
        1048576u);
    t->mundus     = corpora_creare(t->piscina, &c, &m);
    CREDO_NON_NIHIL (t->mundus);
}

interior CorporaManubrium
_capsam (
                Theatrum* t,
    CorporaCorporisGenus  genus,
      StereometriaVector  p,
      StereometriaVector  dimidium)
{
    CorporaConvexum c;
       CorporaForma f;
       CorporaSitus s = corpora_situs_identitas();
   CorporaManubrium m;

    s.positio = p;
    corpora_convexum_capsa(dimidium, &c);
    f = corpora_forma_convexum(&c);
    m = corpora_addere(t->mundus, genus, &s);
    CREDO_VERUM (corpora_formam_addere(t->mundus, m, &f, NIHIL, NIHIL));
    redde m;
}

interior CorporaManubrium
_cubum (
              Theatrum* t,
    StereometriaVector  p)
{
    redde _capsam(t, CORPORA_MOBILE, p, _v(0.5f, 0.5f, 0.5f));
}

/* capsae ad distantias 0 .. 4 a loco; massa 1000 kg quaeque */
interior vacuum
_sectio_decrementum (
    CredoContextus* contextus)
{
          Theatrum t;
        CorporaVis v = corpora_vis_ordinaria(_v(0.0f, 0.0f, 0.0f), 4.0f,
            5000.0f);
  CorporaManubrium m[IV];
  CorporaVisTactus tacti[TACTI];
               i32 k;

    (vacuum)contextus;
    v.sursum = 0.0f;
    _aperire(&t, 0.0f);
    m[0] = _cubum(&t, _v(1.5f, 0.0f, 0.0f));     /* latus ad 1 */
    m[1] = _cubum(&t, _v(0.0f, 0.0f, 3.5f));     /* ad 3 */
    m[2] = _cubum(&t, _v(0.0f, 4.49f, 0.0f));    /* ad 3.99 */
    m[3] = _cubum(&t, _v(-4.6f, 0.0f, 0.0f));    /* ad 4.1: extra */
    CREDO_AEQUALIS_I32 (corpora_vim_effundere(t.mundus, &v, NIHIL,
        ZEPHYRUM, tacti, TACTI), III);
    per (k = ZEPHYRUM; k < III; k++)
    {
        CREDO_AEQUALIS_I32 (tacti[k].corpus.index, m[k].index);
        CREDO_FALSUM (tacti[k].est_meta);
    }
    CREDO_F32_PROXIMUS (tacti[0].distantia, 1.0f, 1.0e-3f);
    CREDO_F32_PROXIMUS (tacti[0].pars, 0.8125f, 1.0e-3f);
    CREDO_F32_PROXIMUS (tacti[1].pars, 0.4375f, 1.0e-3f);
    CREDO_F32_PROXIMUS (tacti[2].pars, 0.2519f, 1.0e-3f);
    CREDO_F32_PROXIMUS (tacti[0].directio.x, 1.0f, 1.0e-3f);
    CREDO_F32_PROXIMUS (tacti[2].directio.y, 1.0f, 1.0e-3f);
    /* celeritas = impulsus * pars / massa; recta per medium: non
     * volvitur */
    CREDO_F32_PROXIMUS (corpora_velocitas(t.mundus, m[0]).x, 4.0625f,
        0.01f);
    CREDO_F32_PROXIMUS (corpora_velocitas(t.mundus, m[1]).z, 2.1875f,
        0.01f);
    CREDO_F32_PROXIMUS (corpora_velocitas_angularis(t.mundus, m[0]).z,
        0.0f, 0.05f);
    CREDO_F32_PROXIMUS (corpora_velocitas(t.mundus, m[3]).x, 0.0f,
        0.0f);
    piscina_destruere(t.piscina);
}

/* punctum proximum infra medium: capsa sursum volvitur; limes */
interior vacuum
_sectio_volutatio (
    CredoContextus* contextus)
{
          Theatrum t;
        CorporaVis v = corpora_vis_ordinaria(_v(0.0f, -0.45f, 0.0f),
            4.0f, 5000.0f);
  CorporaManubrium a;
  CorporaManubrium b;

    (vacuum)contextus;
    v.sursum = 0.0f;
    _aperire(&t, 0.0f);
    a = _cubum(&t, _v(1.5f, 0.0f, 0.0f));
    CREDO_AEQUALIS_I32 (corpora_vim_effundere(t.mundus, &v, NIHIL,
        ZEPHYRUM, NIHIL, ZEPHYRUM), I);
    /* vis +x sub medio: circa +z */
    CREDO_VERUM (corpora_velocitas_angularis(t.mundus, a).z > 5.0f);
    /* parva capsa limite tenetur; sursum additum */
    b                   = _capsam(&t, CORPORA_MOBILE, _v(-1.0f, -0.45f,
        0.0f), _v(0.1f, 0.1f, 0.1f));
    v.sursum            = 1.0f;
    v.celeritas_maxima  = 9.0f;
    v.auctor            = a;
    CREDO_AEQUALIS_I32 (corpora_vim_effundere(t.mundus, &v, NIHIL,
        ZEPHYRUM, NIHIL, ZEPHYRUM), I);
    CREDO_F32_PROXIMUS (corpora_velocitas(t.mundus, b).x, -6.364f,
        0.02f);
    CREDO_F32_PROXIMUS (corpora_velocitas(t.mundus, b).y, 6.364f,
        0.02f);
    piscina_destruere(t.piscina);
}

/* idem post murum, supra murum, iuxta murum */
interior vacuum
_sectio_murus (
    CredoContextus* contextus)
{
          Theatrum t;
        CorporaVis v = corpora_vis_ordinaria(_v(0.0f, 0.5f, 0.0f), 6.0f,
            5000.0f);
       CorporaMeta metae[III];
  CorporaVisTactus tacti[TACTI];
  CorporaManubrium tecta;
  CorporaManubrium nuda;
  CorporaManubrium ianua;

    (vacuum)contextus;
    memset(metae, ZEPHYRUM, magnitudo(metae));
    _aperire(&t, 0.0f);
    (vacuum)_capsam(&t, CORPORA_FIXUM, _v(2.0f, 1.0f, 0.0f), _v(0.1f,
        1.0f, 3.0f));
    tecta  = _cubum(&t, _v(3.5f, 0.5f, 0.0f));
    nuda   = _cubum(&t, _v(-3.5f, 0.5f, 0.0f));
    ianua  = _capsam(&t, CORPORA_DUCTUM, _v(0.0f, 0.5f, 3.0f), _v(0.5f,
        0.5f, 0.1f));
    /* post murum; ante; alta super murum eminet */
    metae[0].a       = _v(4.0f, 0.3f, 1.0f);
    metae[0].b       = _v(4.0f, 1.5f, 1.0f);
    metae[1].a       = _v(-1.0f, 0.3f, 2.0f);
    metae[1].b       = _v(-1.0f, 1.5f, 2.0f);
    metae[2].a       = _v(0.0f, 0.5f, 0.1f);
    metae[2].b       = _v(0.0f, 0.5f, 0.1f);
    metae[0].radius  = metae[1].radius = 0.4f;
    CREDO_AEQUALIS_I32 (corpora_vim_effundere(t.mundus, &v, metae, III,
        tacti, TACTI), III);
    CREDO_AEQUALIS_I32 (tacti[0].corpus.index, nuda.index);
    CREDO_VERUM (tacti[1].est_meta && tacti[2].est_meta);
    CREDO_AEQUALIS_I32 (tacti[1].index, I);
    CREDO_AEQUALIS_I32 (tacti[2].index, II);
    CREDO_F32_PROXIMUS (tacti[2].distantia, 0.1f, 1.0e-5f);
    CREDO_F32_PROXIMUS (corpora_velocitas(t.mundus, tecta).x, 0.0f,
        0.0f);
    CREDO_F32_PROXIMUS (corpora_velocitas(t.mundus, ianua).z, 0.0f,
        0.0f);
    CREDO_VERUM (corpora_velocitas(t.mundus, nuda).x < -1.0f);
    piscina_destruere(t.piscina);
}

/* dolium in solo stat: solum ipsum vicina non tegit; dormientia
 * excitantur, longinqua dormiunt */
interior vacuum
_sectio_excitatio (
    CredoContextus* contextus)
{
          Theatrum t;
  CorporaSoliMores solum = corpora_solum_ordinarium();
        CorporaVis v = corpora_vis_ordinaria(_v(0.0f, 0.45f, 0.0f),
            3.0f, 5000.0f);
  CorporaManubrium prope;
  CorporaManubrium strues;
  CorporaManubrium longe;
               i32 k;

    (vacuum)contextus;
    _aperire(&t, -9.81f);
    CREDO_VERUM (corpora_solum_ponere(t.mundus, &solum));
    prope   = _cubum(&t, _v(2.0f, 0.5f, 0.0f));
    strues  = _cubum(&t, _v(2.0f, 1.5f, 0.0f));
    longe   = _cubum(&t, _v(20.0f, 0.5f, 0.0f));
    per (k = ZEPHYRUM; k < CCC; k++)
    {
        corpora_gradi(t.mundus, NIHIL);
    }
    CREDO_VERUM (corpora_quiescit(t.mundus, prope));
    CREDO_AEQUALIS_I32 (corpora_vim_effundere(t.mundus, &v, NIHIL,
        ZEPHYRUM, NIHIL, ZEPHYRUM), II);
    corpora_gradi(t.mundus, NIHIL);
    CREDO_FALSUM (corpora_quiescit(t.mundus, prope));
    CREDO_FALSUM (corpora_quiescit(t.mundus, strues));
    CREDO_VERUM (corpora_quiescit(t.mundus, longe));
    per (k = ZEPHYRUM; k < CCC; k++)
    {
        corpora_gradi(t.mundus, NIHIL);
    }
    CREDO_VERUM (corpora_situs(t.mundus, prope).positio.x > 2.5f);
    CREDO_VERUM (corpora_sani(t.mundus));
    piscina_destruere(t.piscina);
}

interior vacuum
_sectio_prava (
    CredoContextus* contextus)
{
          Theatrum t;
        CorporaVis v = corpora_vis_ordinaria(_v(0.0f, 0.0f, 0.0f), 9.0f,
            5000.0f);
  CorporaVisTactus tacti[TACTI];
  CorporaManubrium m;
               i32 digestum;
               i32 k;

    (vacuum)contextus;
    _aperire(&t, 0.0f);
    per (k = ZEPHYRUM; k < V; k++)
    {
        m = _cubum(&t, _v(2.0f + (f32)k * 1.5f, 0.0f, 0.0f));
    }
    digestum           = corpora_digestum(t.mundus);
    CREDO_VERUM (corpora_vis_tangit(t.mundus, &v, m, &tacti[0]));
    CREDO_AEQUALIS_I32 (corpora_vim_effundere(NIHIL, &v, NIHIL,
        ZEPHYRUM, NIHIL, ZEPHYRUM), ZEPHYRUM);
    CREDO_AEQUALIS_I32 (corpora_vim_effundere(t.mundus, &v, NIHIL, I,
        NIHIL, ZEPHYRUM), ZEPHYRUM);
    CREDO_AEQUALIS_I32 (corpora_vim_effundere(t.mundus, &v, NIHIL,
        ZEPHYRUM, NIHIL, I), ZEPHYRUM);
    v.radius = 0.0f;
    CREDO_AEQUALIS_I32 (corpora_vim_effundere(t.mundus, &v, NIHIL,
        ZEPHYRUM, NIHIL, ZEPHYRUM), ZEPHYRUM);
    v.radius  = 9.0f;
    v.margo   = 1.5f;
    CREDO_AEQUALIS_I32 (corpora_vim_effundere(t.mundus, &v, NIHIL,
        ZEPHYRUM, NIHIL, ZEPHYRUM), ZEPHYRUM);
    CREDO_AEQUALIS_I32 (corpora_digestum(t.mundus), digestum);
    /* series brevis: numerus verus, omnia pelluntur */
    v.margo         = 0.25f;
    tacti[II].pars  = -7.0f;
    CREDO_AEQUALIS_I32 (corpora_vim_effundere(t.mundus, &v, NIHIL,
        ZEPHYRUM, tacti, II), V);
    CREDO_F32_PROXIMUS (tacti[II].pars, -7.0f, 0.0f);
    CREDO_VERUM (corpora_velocitas(t.mundus, m).x > 0.5f);
    piscina_destruere(t.piscina);
}

/* acervus, vires multae, digestum status et seriei */
interior i32
_acervum_currere (
    i32 operarii,
    b32 cum_filis)
{
          Theatrum  t;
  CorporaSoliMores  solum  = corpora_solum_ordinarium();
          Opifices* o      = NIHIL;
              Sors  s;
       CorporaMeta  metae[VIII];
  CorporaVisTactus  tacti[TACTI];
               i32  digestum = 2166136261u;
               i32  k;
               i32  j;

    memset(metae, ZEPHYRUM, magnitudo(metae));
    sors_seminare(&s, SEMEN, ZEPHYRUM);
    _aperire(&t, -9.81f);
    CREDO_VERUM (corpora_solum_ponere(t.mundus, &solum));
    (vacuum)_capsam(&t, CORPORA_FIXUM, _v(0.0f, 1.0f, 0.0f), _v(0.2f,
        1.0f, 3.0f));
    per (k = ZEPHYRUM; k < CXX; k++)
    {
        StereometriaVector p = _fortuitum(&s, _v(-6.0f, 0.5f
            + (f32)(k % VI) * 1.1f, -6.0f), _v(12.0f, 0.0f, 12.0f));

        (vacuum)_capsam(&t, CORPORA_MOBILE, p, _v(0.2f + sors_f32(&s)
            * 0.3f, 0.3f, 0.3f));
    }
    per (k = ZEPHYRUM; k < VIII; k++)
    {
        metae[k].a       = _fortuitum(&s, _v(-6.0f, 0.3f, -6.0f),
            _v(12.0f, 0.0f,
            12.0f));
        metae[k].b       = metae[k].a;
        metae[k].b.y     = 1.5f;
        metae[k].radius  = 0.3f;
    }
    si (cum_filis)
    {
        o = opifices_creare((s32)operarii, t.piscina);
    }
    per (k = ZEPHYRUM; k < CD; k++)
    {
        si (k % L == XX)
        {
            CorporaVis v = corpora_vis_ordinaria(_fortuitum(&s,
                _v(-5.0f, 0.4f,
                -5.0f), _v(10.0f, 0.0f, 10.0f)), 3.0f,
                3000.0f);
                   i32 n = corpora_vim_effundere(t.mundus, &v, metae,
                       VIII, tacti, TACTI);

            per (j = ZEPHYRUM; j < n; j++)
            {
                i32 b[II];

                memcpy(&b[0], &tacti[j].pars, IV);
                memcpy(&b[1], &tacti[j].directio.x, IV);
                digestum = (digestum ^ tacti[j].index) * 16777619u;
                digestum = (digestum ^ b[0]) * 16777619u;
                digestum = (digestum ^ b[1]) * 16777619u;
            }
            digestum = (digestum ^ n) * 16777619u;
        }
        corpora_gradi(t.mundus, o);
    }
    digestum ^= corpora_digestum(t.mundus);
    CREDO_VERUM (corpora_sani(t.mundus));
    si (o)
    {
        opifices_destruere(o);
    }
    piscina_destruere(t.piscina);
    redde digestum;
}

interior vacuum
_sectio_bita (
    CredoContextus* contextus)
{
    i32 digestum = _acervum_currere(ZEPHYRUM, FALSUM);

    (vacuum)contextus;
    CREDO_AEQUALIS_I32 (_acervum_currere(I, VERUM), digestum);
    CREDO_AEQUALIS_I32 (_acervum_currere(IV, VERUM), digestum);
    si (digestum != BITORUM_DIGESTUM)
    {
        imprimere("\n    bita: digestum 0x%08Xu\n", digestum);
    }
    CREDO_AEQUALIS_I32 (digestum, BITORUM_DIGESTUM);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "decrementum", _sectio_decrementum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "volutatio", _sectio_volutatio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "murus", _sectio_murus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "excitatio", _sectio_excitatio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "prava", _sectio_prava, NIHIL, NIHIL, NIHIL, NIHIL },
    { "bita", _sectio_bita, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("corpora_vis", SECTIONES);
}
