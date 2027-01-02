/* pictura_constitutio.c - pictura simplex in tabula communi; caput
 * include/pictura_constitutio.h
 */

#include "pictura_constitutio.h"
#include "constitutio_mores.h"

#include <stddef.h>

hic_manens constans ConstitutioMos MORES[] = {
    { PICTURA_TUBERIS_VALOR, CONSTITUTIO_VERITAS,
      offsetof(PicturaMores, tuber),
      NIHIL, NIHIL, NIHIL,
      "Potato is simpler, for slow machines; same game" },
    { PICTURA_MEDIAE_VALOR, CONSTITUTIO_VERITAS,
      offsetof(PicturaMores, media),
      NIHIL, NIHIL, NIHIL,
      "Between Potato and full: no far blur, drawn at 75%" },
    { PICTURA_LUMINIS_VALOR, CONSTITUTIO_VERITAS,
      offsetof(PicturaMores, lumen),
      NIHIL, NIHIL, NIHIL,
      "Rooms, dungeons: lamps cast shadows, walls give light back" },
    { PICTURA_CLARITATIS_VALOR, CONSTITUTIO_FRACTUS,
      offsetof(PicturaMores, claritas),
      "0", "1", "0.25",
      "Rooms, dungeons: 0 dark warm corners, 1 bright everywhere" },
    { PICTURA_ACUMINIS_VALOR, CONSTITUTIO_FRACTUS,
      offsetof(PicturaMores, acumen),
      "0.5", "1", "0.05",
      "Dungeon light, very dense screens: 1 sharpest, less is faster" },
    { PICTURA_NOCTIS_VALOR, CONSTITUTIO_NUMERUS,
      offsetof(PicturaMores, nox),
      "0", "3", "1",
      "Night: 0 no lamps, 1 they glow, 2 light and shadow, 3 bounce" },
    { PICTURA_ANTRI_VALOR, CONSTITUTIO_VERITAS,
      offsetof(PicturaMores, antrum),
      NIHIL, NIHIL, NIHIL,
      "Phones only: dungeons in the full picture" }
};

PicturaMores
pictura_mores_ordinarii (vacuum)
{
    PicturaMores m;

    m.tuber     = FALSUM;
    m.media     = FALSUM;
    m.lumen     = VERUM;
    m.claritas  = 0.25f;
    m.acumen    = 0.85f;
    m.nox       = PICTURA_NOCTIS_SUMMA;
    m.antrum    = VERUM;
    redde m;
}

/* numeri unde veniant: lib/statua_pictrix.worklog.md */
StatuaPictrixQualitas
pictura_tuberis_qualitas (vacuum)
{
    StatuaPictrixQualitas q = statua_pictrix_qualitas_ordinaria();

    q.scala             = 0.5f;
    q.umbrarum_latus    = MXXIV;
    q.umbrarum_ratio    = 0.5f;
    q.texturae_latus    = CXXVIII;
    q.res_minima        = 0.02f;
    q.umbra_minima      = 0.04f;
    q.sine_acie         = VERUM;
    q.sine_tabulis      = VERUM;
    q.umbrator_simplex  = VERUM;
    q.focorum_umbrae    = ZEPHYRUM;
    redde q;
}

StatuaPictrixQualitas
pictura_media_qualitas (vacuum)
{
    StatuaPictrixQualitas q = statua_pictrix_qualitas_ordinaria();

    q.scala      = 0.75f;
    q.sine_acie  = VERUM;
    redde q;
}

StatuaPictrixQualitas
pictura_media_levis_qualitas (vacuum)
{
    StatuaPictrixQualitas q = pictura_media_qualitas();

    q.umbrarum_latus  = II * MXXIV;
    q.res_minima      = 0.01f;
    q.umbra_minima    = 0.02f;
    redde q;
}

StatuaPictrixQualitas
pictura_qualitas_morum (
    constans PicturaMores* mores)
{
    redde mores->tuber ? pictura_tuberis_qualitas()
        : mores->media ? pictura_media_qualitas()
        : statua_pictrix_qualitas_ordinaria();
}

vacuum
pictura_gradum_proximum (
    b32* tuber,
    b32* media)
{
    b32 erat_tuber = *tuber;
    b32 erat_media = *media && !*tuber;

    *tuber  = !erat_tuber && !erat_media;
    *media  = erat_tuber;
}

s32
pictura_noctis_gradus (
    constans PicturaMores* mores,
                      b32  tuber)
{
    redde tuber && mores->nox > I ? I : mores->nox;
}

f32
pictura_acuminis_scala (
    constans PicturaMores* mores,
                      i32  latitudo,
                      i32  altitudo)
{
    redde altitudo > ZEPHYRUM
        && latitudo >= PICTURA_DENSA_PIXELA / altitudo
        ? mores->acumen : 1.0f;
}

f32
pictura_acumen_proximum (
    f32 acumen)
{
    redde acumen > 0.86f ? 0.85f : acumen > 0.76f ? 0.75f : 1.0f;
}

b32
pictura_constitutio_instituere (
         Constitutio* tabula,
        PicturaMores* mores,
    ConstitutioCausa* causa)
{
    redde constitutio_mores_instituere(tabula, "pictura", I, MORES,
        (i32)(magnitudo(MORES) / magnitudo(MORES[ZEPHYRUM])), mores,
        causa);
}
