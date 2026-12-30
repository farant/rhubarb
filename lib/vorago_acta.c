/* vorago_acta.c - vide vorago_acta.h */

#include "vorago_acta.h"
#include <string.h>

#define ACTA_MAXIMA  65536u

hic_manens constans character* constans TITULI[] = { "iacit", NIHIL };
hic_manens constans ActaLudiForma FORMA = { II, TITULI };

b32
vorago_acta_creare (
    ActaLudi* acta,
     Piscina* piscina)
{
    redde acta_ludi_creare(acta, &FORMA, ACTA_MAXIMA, piscina);
}

VoragoVoluntas
vorago_acta_rotundare (
    VoragoVoluntas v)
{
    v.x = (f32)acta_ludi_centesimae(v.x) / 100.0f;
    v.z = (f32)acta_ludi_centesimae(v.z) / 100.0f;
    redde v;
}

b32
vorago_acta_addere (
                   ActaLudi* acta,
    constans VoragoVoluntas* voluntas)
{
    ActaLudiVoluntas v;

    memset(&v, ZEPHYRUM, magnitudo(v));
    v.axes[ZEPHYRUM]  = acta_ludi_centesimae(voluntas->x);
    v.axes[I]         = acta_ludi_centesimae(voluntas->z);
    v.actiones        = voluntas->iacit ? I : ZEPHYRUM;
    redde acta_ludi_addere(acta, &v);
}

b32
vorago_acta_proxima (
          ActaLudi* acta,
    VoragoVoluntas* voluntas)
{
    ActaLudiVoluntas v;
                 b32 adest = acta_ludi_proxima(acta, &v);

    voluntas->x      = (f32)v.axes[ZEPHYRUM] / 100.0f;
    voluntas->z      = (f32)v.axes[I] / 100.0f;
    voluntas->iacit  = (v.actiones & I) != ZEPHYRUM;
    redde adest;
}
