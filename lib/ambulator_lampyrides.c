/* ambulator_lampyrides.c - caput include/ambulator_lampyrides.h */

#include "ambulator_lampyrides.h"

#include <string.h>
#include "gramen.h"

/* passus quo clivus et vicinia quaeruntur */
#define CLIVI_PASSUS    2.0f
#define VICINIAE_PASSUS 9.0f

/* frigus montium: supra mare rarescunt, deinde nullae */
#define FRIGUS_INITIUM  70.0f
#define FRIGUS_FINIS    130.0f

interior f32
_gradus_lenis (
    f32 a,
    f32 b,
    f32 v)
{
    f32 t = (v - a) / (b - a);

    si (!(t > 0.0f))
    {
        redde 0.0f;
    }
    si (t >= 1.0f)
    {
        redde 1.0f;
    }
    redde t * t * (3.0f - 2.0f * t);
}

interior f32
_altitudo (
    constans vacuum* datum,
                f32  x,
                f32  z)
{
    constans TerrenumRegio* regio  = (constans TerrenumRegio*)datum;
                       f32  y      = terrenum_altitudo(regio, x, z);
                       f32  aqua   = terrenum_aqua_loci(regio, x, z);

    redde y > aqua ? y : aqua;
}

vacuum
ambulator_lampyridum_locus (
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z,
           LampyridumLocus* locus)
{
    f32 y      = terrenum_altitudo(regio, x, z);
    f32 supra  = y - terrenum_aqua_loci(regio, x, z);
    f32 d_x    = (terrenum_altitudo(regio, x + CLIVI_PASSUS, z) - y)
        / CLIVI_PASSUS;
    f32 d_z    = (terrenum_altitudo(regio, x, z + CLIVI_PASSUS) - y)
        / CLIVI_PASSUS;
    f32 clivus  = (d_x < 0.0f ? -d_x : d_x) + (d_z < 0.0f ? -d_z : d_z);
    f32 planum  = 1.0f - _gradus_lenis(0.45f, 1.0f, clivus);
    f32 calor   = 1.0f - _gradus_lenis(FRIGUS_INITIUM, FRIGUS_FINIS, y);
    f32 silva;
    f32 infima;
    f32 summa;
    i32 k;

    memset(locus, ZEPHYRUM, magnitudo(*locus));
    planum *= calor;
    /* sub aqua nullae; praeceps nullae */
    si (!(planum > 0.0f) || supra < 0.05f)
    {
        redde;
    }
    silva   = terrenum_silva(regio, x, z);
    infima  = silva;
    summa   = silva;
    per (k = ZEPHYRUM; k < IV; k++)
    {
        f32 s = terrenum_silva(regio,
            x + (k == ZEPHYRUM ? VICINIAE_PASSUS
                : k == I ? -VICINIAE_PASSUS : 0.0f),
            z + (k == II ? VICINIAE_PASSUS
                : k == III ? -VICINIAE_PASSUS : 0.0f));

        infima  = s < infima ? s : infima;
        summa   = s > summa ? s : summa;
    }
    locus->gramen  = planum * gramen_copia(regio, x, z, y, clivus)
        * (1.0f - 0.85f * _gradus_lenis(0.25f, 0.7f, silva));
    /* ripae lacuum et fluminum; litus maris harena est, non palus */
    locus->umidum  = planum * (1.0f - _gradus_lenis(0.8f, 2.6f, supra))
        * _gradus_lenis(0.8f, 2.0f, y - regio->aqua);
    locus->margo   = planum * _gradus_lenis(0.25f, 0.55f, summa)
        * (1.0f - _gradus_lenis(0.35f, 0.75f, infima));
}

interior vacuum
_locus (
    constans vacuum* datum,
                f32  x,
                f32  z,
    LampyridumLocus* locus)
{
    ambulator_lampyridum_locus((constans TerrenumRegio*)datum, x, z,
        locus);
}

b32
ambulator_lampyrides_initiare (
    AmbulatorLampyrides* a,
                Piscina* piscina)
{
    a->mores    = lampyrides_mores_ordinarii();
    a->maximae  = ZEPHYRUM;
    a->tempus   = 0.0;
    redde lampyrides_initiare(&a->lampyrides, piscina);
}

vacuum
ambulator_lampyrides_in_lucem (
             AmbulatorLampyrides* a,
          constans TerrenumRegio* regio,
       constans LampyridumCaelum* caelum,
    constans LampyridumSpectator* spectator,
                             f64  tempus,
                StatuaPictrixLux* lux)
{
    LampyridumTerra terra;

    si (!a->lampyrides.cellae)
    {
        redde;
    }
    terra.altitudo   = _altitudo;
    terra.locus      = _locus;
    terra.datum      = regio;
    a->tempus        = tempus;
    lux->scintillae  = a->scintillae;
    lux->scintillarum  = lampyrides_locare(&a->lampyrides, &a->mores,
        caelum, spectator, tempus, &terra, a->scintillae,
        STATUA_PICTRIX_SCINTILLAE_MAXIMAE);
    si (lux->scintillarum > a->maximae)
    {
        a->maximae = lux->scintillarum;
    }
}
