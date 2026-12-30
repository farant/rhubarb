/* terrenum_tofi_solum.c - vide terrenum_tofi_solum.h */
#include "terrenum_tofi_solum.h"
#include <math.h>
#include <string.h>

f32
terrenum_tofi_quota (
    constans vacuum* datum,
                f32  x,
                f32  y,
                f32  z)
{
    constans TerrenumTofus* tofus = (constans TerrenumTofus*)datum;
    f32 t = 0.5f + 0.5f * terrenum_tofus_confinium(tofus,
        stereometria_vector(x, y, z)) / TERRENUM_TOFI_SOLUM;

    t = t < 0.0f ? 0.0f : (t > 1.0f ? 1.0f : t);
    redde t * t * (3.0f - 2.0f * t);
}

vacuum
terrenum_tofi_regioni_dare (
    constans TerrenumTofus* tofus,
             TerrenumRegio* regio)
{
    memset(&regio->tofus, ZEPHYRUM, magnitudo(regio->tofus));
    si (tofus)
    {
        regio->tofus.quota = terrenum_tofi_quota;
        regio->tofus.datum = tofus;
    }
}

/* radius udi in fonte ipso et iuxta rivum; quot unitates a fonte
 * minor fiat */
#define UDUM_FONTIS   13.0f
#define UDUM_RIVI     4.5f
#define UDUM_VIA      24.0f

f32
terrenum_tofi_udum (
    constans vacuum* datum,
                f32  x,
                f32  y,
                f32  z)
{
    constans TerrenumTofiFontes* f =
        (constans TerrenumTofiFontes*)datum;
                            f32 udum = 0.0f;
                            i32 k;

    (vacuum)y;
    per (k = ZEPHYRUM; k < f->numerus; k++)
    {
        constans TerrenumTofiFons* p = &f->puncta[k];
        constans TerrenumTofiFons* caput = &f->puncta[k
            - k % TERRENUM_TOFI_RIVI_PUNCTA];
                              f32 d_x  = p->x - x;
                              f32 d_z  = p->z - z;
                              f32 vx   = p->x - caput->x;
                              f32 vz   = p->z - caput->z;
                              f32 via = (f32)sqrt((f64)(vx * vx
                                  + vz * vz)) / UDUM_VIA;
                              f32 radius = UDUM_RIVI
                                  + (UDUM_FONTIS - UDUM_RIVI)
                                      * (via < 1.0f ? 1.0f - via
                                          : 0.0f);
                              f32 u;

        si (d_x * d_x + d_z * d_z >= radius * radius)
        {
            perge;
        }
        u     = 1.5f * (1.0f - (f32)sqrt((f64)(d_x * d_x + d_z * d_z))
            / radius);
        udum  = u > udum ? u : udum;
    }
    redde udum > 1.0f ? 1.0f : udum;
}

vacuum
terrenum_tofi_fontes_dare (
    constans TerrenumTofiLocus* locus,
                 TerrenumRegio* regio,
            TerrenumTofiFontes* exitus)
{
    i32 r;

    memset(exitus, ZEPHYRUM, magnitudo(*exitus));
    per (r = ZEPHYRUM; r < TERRENUM_TOFI_RIVI; r++)
    {
        i32 numerus = terrenum_tofi_loci_rivus(locus, r,
            exitus->puncta + exitus->numerus);

        si (numerus == TERRENUM_TOFI_RIVI_PUNCTA)
        {
            exitus->numerus += numerus;
        }
    }
    si (exitus->numerus > ZEPHYRUM)
    {
        regio->tofus.udum       = terrenum_tofi_udum;
        regio->tofus.udi_datum  = exitus;
    }
}
