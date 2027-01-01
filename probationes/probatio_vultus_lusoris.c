/* probatio_vultus_lusoris.c - caput loquentem aspicit, leniter; quod a
 * tergo est relinquit; matrices datae intactae manent */

#include "credo.h"
#include "heros.h"
#include "heros_vulpes.h"
#include "statua.h"
#include "statua_pictura.h"
#include "vultus_lusoris.h"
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

/* quantum frons capitis ad +x, +y, +z mundi spectet */
interior StereometriaVector
_frons (
    constans StatuaLocata* l)
{
    redde stereometria_normalizare(
        stereometria_directionem_transformare(l->locatio,
            stereometria_directionem_transformare(
                l->matrices[HEROIS_CAPUT], stereometria_vector(0.0f,
                    0.0f, 1.0f))));
}

interior vacuum
_sectio_aspicit (
    CredoContextus* ctx)
{
         VultusLusoris* v = vultus_lusoris_creare(piscina_suitae);
    StereometriaMatrix* ms;
          StatuaLocata  l;
          StatuaLocata  q;
    StereometriaVector  meta = stereometria_vector(8.0f, 2.0f, 5.0f);
    StereometriaVector  ante;
                   f32  maximum = 0.0f;
                   i32  k;

    (vacuum)ctx;
    _figuram_ponere(&ms, &l);
    CREDO_NON_NIHIL(v);
    CREDO_GRADUS("nemo loquitur: figura intacta");
    q = l;
    CREDO_FALSUM(vultus_lusoris_aptare(v, NIHIL, 0, NIHIL, &q));
    CREDO_VERUM(q.matrices == l.matrices);
    ante = _frons(&l);
    CREDO_VERUM(ante.x > 0.95f);
    CREDO_GRADUS("leniter vertitur et metam invenit");
    per (k = I; k <= LX; k++)
    {
        StereometriaVector f;
                       f32 d;

        q = l;
        CREDO_VERUM(vultus_lusoris_aptare(v, NIHIL, (s64)k * XVI, &meta,
            &q));
        f        = _frons(&q);
        d        = stereometria_longitudo(stereometria_subtrahere(f,
            ante));
        maximum  = d > maximum ? d : maximum;
        ante     = f;
    }
    CREDO_VERUM(maximum < 0.08f);
    CREDO_VERUM(ante.z > 0.5f && ante.x > 0.7f);
    CREDO_GRADUS("corpus non mutatur");
    CREDO_VERUM(memcmp(&q.matrices[HEROIS_CORPUS],
        &l.matrices[HEROIS_CORPUS], magnitudo(StereometriaMatrix))
        == ZEPHYRUM);
    CREDO_GRADUS("pilleus et oculi cum capite eunt");
    CREDO_VERUM(memcmp(&q.matrices[HEROIS_OCULUS_SINISTER],
        &l.matrices[HEROIS_OCULUS_SINISTER],
        magnitudo(StereometriaMatrix)) != ZEPHYRUM);
    CREDO_GRADUS("meta a tergo: caput redit");
    meta = stereometria_vector(-4.0f, 2.0f, 2.0f);
    per (k = LXI; k <= CXX; k++)
    {
        q = l;
        (vacuum)vultus_lusoris_aptare(v, NIHIL, (s64)k * XVI, &meta,
            &q);
    }
    CREDO_VERUM(q.matrices == l.matrices);
    vultus_lusoris_destruere(v);
}

interior vacuum
_sectio_nihil (
    CredoContextus* ctx)
{
         VultusLusoris* v     = vultus_lusoris_creare(piscina_suitae);
    StereometriaVector  meta  = stereometria_vector(8.0f, 2.0f, 2.0f);
          StatuaLocata  l;

    (vacuum)ctx;
    memset(&l, ZEPHYRUM, magnitudo(l));
    CREDO_FALSUM(vultus_lusoris_aptare(v, NIHIL, 0, &meta, &l));
    CREDO_FALSUM(vultus_lusoris_aptare(NIHIL, NIHIL, 0, &meta, &l));
    vultus_lusoris_exuere(v);
    vultus_lusoris_destruere(v);
    vultus_lusoris_destruere(NIHIL);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "aspicit", _sectio_aspicit, NIHIL, NIHIL, NIHIL, NIHIL },
    { "nihil", _sectio_nihil, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

integer
principale (vacuum)
{
    s32 exitus;

    piscina_suitae  = piscina_generare_dynamicum(
        "probatio_vultus_lusoris", I << XXII);
    exitus          = credo_suitam_currere("vultus_lusoris", SECTIONES);
    piscina_destruere(piscina_suitae);
    redde exitus;
}
