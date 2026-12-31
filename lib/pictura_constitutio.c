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
    { PICTURA_LUMINIS_VALOR, CONSTITUTIO_VERITAS,
      offsetof(PicturaMores, lumen),
      NIHIL, NIHIL, NIHIL,
      "Rooms: lamps cast soft shadows, walls give light back" },
    { PICTURA_CLARITATIS_VALOR, CONSTITUTIO_FRACTUS,
      offsetof(PicturaMores, claritas),
      "0", "1", "0.25",
      "Rooms: 0 dark and warm corners, 1 bright everywhere" }
};

PicturaMores
pictura_mores_ordinarii (vacuum)
{
    PicturaMores m;

    m.tuber     = FALSUM;
    m.lumen     = VERUM;
    m.claritas  = 0.25f;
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
