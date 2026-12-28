/* harena_acta.c - vide harena_acta.h */

#include "harena_acta.h"
#include <string.h>

#define ACTA_MAXIMA  65536u
#define ICTUS        I
#define SALTUS       II
#define FUGA         IV

hic_manens constans character* constans TITULI[] = {
    "ictus", "saltus", "fuga", NIHIL
};
hic_manens constans ActaLudiForma FORMA = { II, TITULI };

b32
harena_acta_creare (
    ActaLudi* acta,
     Piscina* piscina)
{
    redde acta_ludi_creare(acta, &FORMA, ACTA_MAXIMA, piscina);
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
    constans PugnaVoluntas* voluntas)
{
    ActaLudiVoluntas v;

    memset(&v, ZEPHYRUM, magnitudo(v));
    v.axes[ZEPHYRUM]  = acta_ludi_centesimae(voluntas->x);
    v.axes[I]         = acta_ludi_centesimae(voluntas->z);
    v.actiones        = (voluntas->ictus ? ICTUS : ZEPHYRUM)
        | (voluntas->saltus ? SALTUS : ZEPHYRUM)
        | (voluntas->fuga ? FUGA : ZEPHYRUM);
    redde acta_ludi_addere(acta, &v);
}

b32
harena_acta_proxima (
         ActaLudi* acta,
    PugnaVoluntas* voluntas)
{
    ActaLudiVoluntas v;
                 b32 adest = acta_ludi_proxima(acta, &v);

    voluntas->x       = (f32)v.axes[ZEPHYRUM] / 100.0f;
    voluntas->z       = (f32)v.axes[I] / 100.0f;
    voluntas->ictus   = (v.actiones & ICTUS) != ZEPHYRUM;
    voluntas->saltus  = (v.actiones & SALTUS) != ZEPHYRUM;
    voluntas->fuga    = (v.actiones & FUGA) != ZEPHYRUM;
    redde adest;
}
