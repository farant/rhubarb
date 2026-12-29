/* harena_acta.c - vide harena_acta.h */

#include "harena_acta.h"
#include <string.h>

#define ACTA_MAXIMA  65536u
#define ICTUS        I
#define SALTUS       II
#define FUGA         IV
/* actiones et axes secundi post primi */
#define ACTIONES     III
/* iactus post utrumque */
#define AXES_IACTUS      IV
#define ACTIONES_IACTUS  VI
#define ACTIONES_FAUCES  VIII
#define ACTIONES_TELUM   X

hic_manens constans character* constans TITULI[] = {
    "ictus", "saltus", "fuga", NIHIL
};
hic_manens constans character* constans TITULI_DUORUM[] = {
    "ictus", "saltus", "fuga", "ictus_ii", "saltus_ii", "fuga_ii", NIHIL
};
hic_manens constans character* constans TITULI_IACTUS[] = {
    "ictus", "saltus", "fuga", "ictus_ii", "saltus_ii", "fuga_ii",
    "iactus", "iactus_ii", NIHIL
};
hic_manens constans character* constans TITULI_FAUCES[] = {
    "ictus", "saltus", "fuga", "ictus_ii", "saltus_ii", "fuga_ii",
    "iactus", "iactus_ii", "fauces", "fauces_ii", NIHIL
};
hic_manens constans character* constans TITULI_TELORUM[] = {
    "ictus", "saltus", "fuga", "ictus_ii", "saltus_ii", "fuga_ii",
    "iactus", "iactus_ii", "fauces", "fauces_ii", "telum", "telum_ii",
    NIHIL
};
hic_manens constans ActaLudiForma FORMA         = { II, TITULI };
hic_manens constans ActaLudiForma FORMA_DUORUM  = { IV, TITULI_DUORUM };
hic_manens constans ActaLudiForma FORMA_IACTUS  = { VIII,
    TITULI_IACTUS };
hic_manens constans ActaLudiForma FORMA_FAUCES  = { VIII,
    TITULI_FAUCES };
hic_manens constans ActaLudiForma FORMA_TELORUM = { VIII,
    TITULI_TELORUM };

b32
harena_acta_creare (
    ActaLudi* acta,
     Piscina* piscina)
{
    redde acta_ludi_creare(acta, &FORMA_TELORUM, ACTA_MAXIMA, piscina);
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
            && acta_ludi_legere(acta, textus, &linea))
        || (acta_ludi_creare(acta, &FORMA_IACTUS, ACTA_MAXIMA, piscina)
            && acta_ludi_legere(acta, textus, &linea))
        || (acta_ludi_creare(acta, &FORMA_FAUCES, ACTA_MAXIMA, piscina)
            && acta_ludi_legere(acta, textus, &linea))
        || (acta_ludi_creare(acta, &FORMA_TELORUM, ACTA_MAXIMA, piscina)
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

        si (acta->acta[k].iussum)
        {
            perge;
        }
        si (v->actiones >> ACTIONES_TELUM)
        {
            hic.forma = FORMA_TELORUM;
            frange;
        }
        si (   hic.forma.actiones == FORMA_FAUCES.actiones
            || v->actiones >> ACTIONES_FAUCES)
        {
            hic.forma = FORMA_FAUCES;
            perge;
        }
        si (   v->axes[IV] || v->axes[V] || v->axes[VI] || v->axes[VII]
            || v->actiones >> ACTIONES_IACTUS)
        {
            hic.forma = FORMA_IACTUS;
            perge;
        }
        si (   hic.forma.axium == FORMA.axium && (v->axes[II]
            || v->axes[III] || v->actiones >> ACTIONES))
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

IactusVoluntas
harena_acta_iactus (
    IactusVoluntas voluntas)
{
    voluntas.x = (f32)acta_ludi_centesimae(voluntas.x) / 100.0f;
    voluntas.z = (f32)acta_ludi_centesimae(voluntas.z) / 100.0f;
    redde voluntas;
}

b32
harena_acta_addere (
                   ActaLudi* acta,
     constans PugnaVoluntas* voluntates,
    constans IactusVoluntas* iactus,
               constans b32* fauces)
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
        si (iactus)
        {
            v.axes[AXES_IACTUS + k * II]
                = acta_ludi_centesimae(iactus[k].x);
            v.axes[AXES_IACTUS + k * II + I]
                = acta_ludi_centesimae(iactus[k].z);
            v.actiones |= iactus[k].iacit
                ? (i32)I << (ACTIONES_IACTUS + k) : ZEPHYRUM;
            v.actiones |= iactus[k].telum
                ? (i32)I << (ACTIONES_TELUM + k) : ZEPHYRUM;
        }
        si (fauces && fauces[k])
        {
            v.actiones |= (i32)I << (ACTIONES_FAUCES + k);
        }
    }
    redde acta_ludi_addere(acta, &v);
}

b32
harena_acta_proxima (
          ActaLudi* acta,
     PugnaVoluntas* voluntates,
    IactusVoluntas* iactus,
               b32* fauces)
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
        si (iactus)
        {
            iactus[k].x      = (f32)v.axes[AXES_IACTUS + k * II]
                / 100.0f;
            iactus[k].z      = (f32)v.axes[AXES_IACTUS + k * II + I]
                / 100.0f;
            iactus[k].iacit  = ((v.actiones >> (ACTIONES_IACTUS + k))
                & I) != ZEPHYRUM;
            iactus[k].telum  = (v.actiones >> (ACTIONES_TELUM + k)) & I;
        }
        si (fauces)
        {
            fauces[k] = ((v.actiones >> (ACTIONES_FAUCES + k)) & I)
                != ZEPHYRUM;
        }
    }
    redde adest;
}
