/* harena_acta.c - vide harena_acta.h */

#include "harena_acta.h"
#include <string.h>

#define ACTA_MAXIMA  65536u
#define ICTUS        I
#define SALTUS       II
#define FUGA         IV
/* actiones et axes secundi post primi */
#define ACTIONES     III

hic_manens constans character* constans TITULI[] = {
    "ictus", "saltus", "fuga", NIHIL
};
hic_manens constans character* constans TITULI_DUORUM[] = {
    "ictus", "saltus", "fuga", "ictus_ii", "saltus_ii", "fuga_ii", NIHIL
};
hic_manens constans ActaLudiForma FORMA         = { II, TITULI };
hic_manens constans ActaLudiForma FORMA_DUORUM  = { IV, TITULI_DUORUM };

b32
harena_acta_creare (
    ActaLudi* acta,
     Piscina* piscina)
{
    redde acta_ludi_creare(acta, &FORMA_DUORUM, ACTA_MAXIMA, piscina);
}

b32
harena_acta_legere (
    ActaLudi* acta,
      chorda  textus,
     Piscina* piscina)
{
    i32 linea;

    redde (acta_ludi_creare(acta, &FORMA, ACTA_MAXIMA, piscina)
            && acta_ludi_legere(acta, textus, &linea))
        || (acta_ludi_creare(acta, &FORMA_DUORUM, ACTA_MAXIMA, piscina)
            && acta_ludi_legere(acta, textus, &linea));
}

chorda
harena_acta_scribere (
    constans ActaLudi* acta,
              Piscina* piscina)
{
    ActaLudi hic = *acta;
         i32 k;

    hic.forma = FORMA;
    per (k = ZEPHYRUM; k < acta->numerus; k++)
    {
        constans ActaLudiVoluntas* v = &acta->acta[k].voluntas;

        si (   !acta->acta[k].iussum && (v->axes[II] || v->axes[III]
            || v->actiones >> ACTIONES))
        {
            hic.forma = FORMA_DUORUM;
        }
    }
    redde acta_ludi_scribere(&hic, piscina);
}

PugnaVoluntas
harena_acta_voluntas (
    PugnaVoluntas voluntas)
{
    voluntas.x = (f32)acta_ludi_centesimae(voluntas.x) / 100.0f;
    voluntas.z = (f32)acta_ludi_centesimae(voluntas.z) / 100.0f;
    redde voluntas;
}

b32
harena_acta_addere (
                  ActaLudi* acta,
    constans PugnaVoluntas* voluntates)
{
    ActaLudiVoluntas v;
                 i32 k;

    memset(&v, ZEPHYRUM, magnitudo(v));
    per (k = ZEPHYRUM; k < PUGNA_ATHLETAE; k++)
    {
        constans PugnaVoluntas* w = &voluntates[k];
                           i32  actiones = (w->ictus ? ICTUS : ZEPHYRUM)
                               | (w->saltus ? SALTUS : ZEPHYRUM)
                               | (w->fuga ? FUGA : ZEPHYRUM);

        v.axes[k * II]      = acta_ludi_centesimae(w->x);
        v.axes[k * II + I]  = acta_ludi_centesimae(w->z);
        v.actiones          |= actiones << (k * ACTIONES);
    }
    redde acta_ludi_addere(acta, &v);
}

b32
harena_acta_proxima (
         ActaLudi* acta,
    PugnaVoluntas* voluntates)
{
    ActaLudiVoluntas v;
                 b32 adest;
                 i32 k;

    memset(&v, ZEPHYRUM, magnitudo(v));
    adest = acta_ludi_proxima(acta, &v);
    per (k = ZEPHYRUM; k < PUGNA_ATHLETAE; k++)
    {
        PugnaVoluntas* w         = &voluntates[k];
                  i32  actiones  = v.actiones >> (k * ACTIONES);

        w->x       = (f32)v.axes[k * II] / 100.0f;
        w->z       = (f32)v.axes[k * II + I] / 100.0f;
        w->ictus   = (actiones & ICTUS) != ZEPHYRUM;
        w->saltus  = (actiones & SALTUS) != ZEPHYRUM;
        w->fuga    = (actiones & FUGA) != ZEPHYRUM;
    }
    redde adest;
}
