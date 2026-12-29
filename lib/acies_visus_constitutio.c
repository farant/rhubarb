/* acies_visus_constitutio.c - mores aciei visus in tabula communi;
 * caput include/acies_visus_constitutio.h
 */

#include "acies_visus_constitutio.h"
#include "constitutio_mores.h"

#include <stddef.h>

/* maximum est ACIES_VIS_MAXIMA */
hic_manens constans ConstitutioMos MORES[] = {
    { "acies.vis", CONSTITUTIO_FRACTUS,
      offsetof(AciesVisusMores, vis),
      "0", "1.5", "0.05",
      "Blur away from the character: 0 none, 1 looks like a small "
      "model" }
};

b32
acies_visus_constitutio_instituere (
         Constitutio* tabula,
     AciesVisusMores* mores,
    ConstitutioCausa* causa)
{
    redde constitutio_mores_instituere(tabula, "acies", I, MORES,
        (i32)(magnitudo(MORES) / magnitudo(MORES[ZEPHYRUM])), mores,
        causa);
}
