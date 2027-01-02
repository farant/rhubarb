/* probatio_manus_lusoris.c - manus ad rem leniter tenditur; quod
 * a tergo est relinquit; matrices datae intactae manent */

#include "credo.h"
#include "heros.h"
#include "heros_vulpes.h"
#include "statua.h"
#include "statua_pictura.h"
#include "manus_lusoris.h"
#include <stdio.h>
#include <string.h>

hic_manens Piscina* piscina_suitae;

/* figura quiescens, scala 0.5, in (4, 1, 2) frontem ad +x vertens */
interior vacuum
_figuram_ponere (
     StereometriaMatrix** ms,
           StatuaLocata*  l)
{
    Statua* s = heros_vulpes(piscina_suitae);
       i32  k;

    memset(l, ZEPHYRUM, magnitudo(*l));
    l->statua    = s;
    *ms = (StereometriaMatrix*)piscina_allocare_ordinatum(
        piscina_suitae, (memoriae_index)s->nodorum
            * magnitudo(StereometriaMatrix), VIII);
    statua_positura(s, -I, 0.0f, *ms);
    l->matrices = *ms;
    l->locatio = stereometria_multiplicare(stereometria_translatio(
        stereometria_vector(4.0f, 1.0f, 2.0f)),
        stereometria_rotatio_y(STEREOMETRIA_PI * 0.5f));
    per (k = ZEPHYRUM; k < XII; k++)
    {
        l->locatio.e[k] *= 0.5f;
    }
}

interior StereometriaVector
_manus (
    constans StatuaLocata* l,
                      i32  nodus)
{
    constans f32* e = l->matrices[nodus].e;

    redde stereometria_punctum_transformare(l->locatio,
        stereometria_vector(e[XII], e[XIII], e[XIV]), NIHIL);
}

interior vacuum
_sectio_tendit (
    CredoContextus* ctx)
{
          ManusLusoris* m = manus_lusoris_creare(piscina_suitae);
    StereometriaMatrix* ms;
          StatuaLocata  l;
          StatuaLocata  q;
    StereometriaVector  meta;
    StereometriaVector  ante;
                   f32  maximum = 0.0f;
                   i32  k;

    (vacuum)ctx;
    _figuram_ponere(&ms, &l);
    CREDO_NON_NIHIL(m);
    q = l;
    CREDO_FALSUM(manus_lusoris_aptare(m, NIHIL, 0, ZEPHYRUM, NIHIL,
        &q));
    CREDO_VERUM(q.matrices == l.matrices);
    ante  = _manus(&l, HEROIS_MANUS_SINISTRA);
    /* frons ad +x: 0.25 ante manum, paulo superius */
    meta  = stereometria_addere(ante, stereometria_vector(0.25f, 0.20f,
        0.0f));
    CREDO_GRADUS("leniter it et metam tangit, palma a carpo");
    per (k = I; k <= XL; k++)
    {
        StereometriaVector h;
                       f32 d;

        q = l;
        CREDO_VERUM(manus_lusoris_aptare(m, NIHIL, (s64)k * XVI,
            ZEPHYRUM, &meta, &q));
        h        = _manus(&q, HEROIS_MANUS_SINISTRA);
        d        = stereometria_longitudo(stereometria_subtrahere(h,
            ante));
        maximum  = d > maximum ? d : maximum;
        ante     = h;
    }
    CREDO_VERUM(maximum < 0.08f);
    imprimere("latitudines %.3f\n", (duplex)stereometria_longitudo(
        stereometria_subtrahere(ante, meta)));
    CREDO_VERUM(stereometria_longitudo(stereometria_subtrahere(ante,
        meta)) < 0.12f);
    CREDO_GRADUS("manus altera et caput non mutantur");
    CREDO_VERUM(memcmp(&q.matrices[HEROIS_MANUS_DEXTRA],
        &l.matrices[HEROIS_MANUS_DEXTRA],
        magnitudo(StereometriaMatrix)) == ZEPHYRUM);
    CREDO_VERUM(memcmp(&q.matrices[HEROIS_CAPUT],
        &l.matrices[HEROIS_CAPUT], magnitudo(StereometriaMatrix))
        == ZEPHYRUM);
    CREDO_GRADUS("meta a tergo: manus redit");
    meta = stereometria_vector(-4.0f, 2.0f, 2.0f);
    per (k = XLI; k <= LXXX; k++)
    {
        q = l;
        (vacuum)manus_lusoris_aptare(m, NIHIL, (s64)k * XVI, ZEPHYRUM,
            &meta, &q);
    }
    CREDO_VERUM(q.matrices == l.matrices);
    manus_lusoris_destruere(m);
}

interior vacuum
_sectio_nihil (
    CredoContextus* ctx)
{
          ManusLusoris* m     = manus_lusoris_creare(piscina_suitae);
    StereometriaVector  meta  = stereometria_vector(8.0f, 2.0f, 2.0f);
          StatuaLocata  l;

    (vacuum)ctx;
    memset(&l, ZEPHYRUM, magnitudo(l));
    CREDO_FALSUM(manus_lusoris_aptare(m, NIHIL, 0, 0, &meta, &l));
    CREDO_FALSUM(manus_lusoris_aptare(NIHIL, NIHIL, 0, 0, &meta, &l));
    manus_lusoris_exuere(m);
    manus_lusoris_destruere(m);
    manus_lusoris_destruere(NIHIL);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "tendit", _sectio_tendit, NIHIL, NIHIL, NIHIL, NIHIL },
    { "nihil", _sectio_nihil, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

integer
principale (vacuum)
{
    s32 exitus;

    piscina_suitae  = piscina_generare_dynamicum(
        "probatio_manus_lusoris", I << XXII);
    exitus          = credo_suitam_currere("manus_lusoris", SECTIONES);
    piscina_destruere(piscina_suitae);
    redde exitus;
}
