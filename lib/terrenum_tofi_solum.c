/* terrenum_tofi_solum.c - vide terrenum_tofi_solum.h */
#include "terrenum_tofi_solum.h"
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
        regio->tofus.quota  = terrenum_tofi_quota;
        regio->tofus.datum  = tofus;
    }
}
