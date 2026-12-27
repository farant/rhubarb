/* saltator_acta.c - vide saltator_acta.h */

#include "saltator_acta.h"
#include <string.h>

#define ACTA_MAXIMA  16384u
#define SALTUS       I
#define DEORSUM      II

hic_manens constans character* constans TITULI[] = {
    "saltus", "deorsum", NIHIL
};
hic_manens constans ActaLudiForma FORMA = { I, TITULI };

b32
saltator_acta_creare (
    ActaLudi* acta,
     Piscina* piscina)
{
    redde acta_ludi_creare(acta, &FORMA, ACTA_MAXIMA, piscina);
}

f32
saltator_acta_directio (
    f32 x)
{
    redde (f32)acta_ludi_centesimae(x) / 100.0f;
}

b32
saltator_acta_addere (
                     ActaLudi* acta,
    constans SaltatorVoluntas* voluntas)
{
    ActaLudiVoluntas v;

    memset(&v, ZEPHYRUM, magnitudo(v));
    v.axes[ZEPHYRUM]  = acta_ludi_centesimae(voluntas->x);
    v.actiones        = (voluntas->saltus ? SALTUS : ZEPHYRUM)
        | (voluntas->deorsum ? DEORSUM : ZEPHYRUM);
    redde acta_ludi_addere(acta, &v);
}

b32
saltator_acta_proxima (
            ActaLudi* acta,
    SaltatorVoluntas* voluntas)
{
    ActaLudiVoluntas v;
                 b32 adest = acta_ludi_proxima(acta, &v);

    voluntas->x        = (f32)v.axes[ZEPHYRUM] / 100.0f;
    voluntas->saltus   = (v.actiones & SALTUS) != ZEPHYRUM;
    voluntas->deorsum  = (v.actiones & DEORSUM) != ZEPHYRUM;
    redde adest;
}
