/* probatio_soni_ludi.c - soni ludi sine exitu: omnia tacent, nihil
 * cadit. (Exitus verus probationem sonare faceret; census sonorum in
 * ludo ipso legitur.) */
#include "latina.h"
#include "credo.h"
#include "piscina.h"
#include "sonitus.h"
#include "soni_ludi.h"
#include <string.h>

interior vacuum
_sectio_tacita (
    CredoContextus* c)
{
     SonusLudi  tabula[II];
      SoniLudi* s = (SoniLudi*)piscina_allocare_ordinatum(c->piscina,
          magnitudo(SoniLudi), VIII);

    memset(tabula, ZEPHYRUM, magnitudo(tabula));
    CREDO_NON_NIHIL(s);
    CREDO_GRADUS("tabula nimia recusatur, ceterae functiones tacent");
    CREDO_FALSUM(soni_ludi_aperire(s, "proba", tabula, SONI_LUDI_MAXIMI
        + I, NIHIL, NIHIL, c->piscina));
    soni_ludi_lucra_ponere(s, 1.0f, 1.0f);
    soni_ludi_carmen(s, "campus");
    soni_ludi_sonare(s, ZEPHYRUM, 1.0f, 0.0f);
    soni_ludi_sonare(s, C, 1.0f, 0.0f);
    soni_ludi_curare(s, 16);
    soni_ludi_claudere(s);
    CREDO_AEQUALIS_I32(s->sonati, ZEPHYRUM);
    CREDO_GRADUS("numquam aperta");
    memset(s, ZEPHYRUM, magnitudo(*s));
    soni_ludi_sonare(s, ZEPHYRUM, 1.0f, 0.0f);
    soni_ludi_curare(s, 16);
    soni_ludi_claudere(s);
    CREDO_FALSUM(s->apertus);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "tacita", _sectio_tacita, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("soni_ludi", SECTIONES);
}
