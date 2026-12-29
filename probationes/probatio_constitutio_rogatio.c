/* probatio_constitutio_rogatio.c - tabula communis per lineas
 * textuales lecta */
#include "latina.h"
#include "credo.h"
#include "constitutio.h"
#include "constitutio_rogatio.h"
#include <string.h>

hic_manens constans ConstitutioDeclaratio VALORES[] = {
    { "aura.vis", CONSTITUTIO_FRACTUS, "0.5", "0", "1", NIHIL, NIHIL,
      "Wind strength", NIHIL, I, FALSUM },
    { "aura.gradus", CONSTITUTIO_NUMERUS, "-2", NIHIL, NIHIL, NIHIL,
      NIHIL, "Offset", NIHIL, I, FALSUM }
};

interior Constitutio*
_tabula (
    CredoContextus* c)
{
    Constitutio* t = constitutio_creare(c->piscina);

    CREDO_NECESSE(t && constitutio_modulum_instituere(t, "aura", I,
        NIHIL) && constitutio_valores_declarare(t, "aura", VALORES,
        II, NIHIL));
    redde t;
}

interior vacuum
_sectio_verba (
    CredoContextus* c)
{
    Constitutio* t = _tabula(c);
      character  r[DXII];

    CREDO_GRADUS("verbum alienum aut tabula nulla: non tactum");
    strcpy(r, "intactum");
    CREDO_FALSUM(constitutio_rogationi_respondere(t, "status", r,
        magnitudo(r)));
    CREDO_FALSUM(constitutio_rogationi_respondere(t, "valoresque", r,
        magnitudo(r)));
    CREDO_FALSUM(constitutio_rogationi_respondere(t, "valor", r,
        magnitudo(r)));
    CREDO_FALSUM(constitutio_rogationi_respondere(NIHIL, "valores", r,
        magnitudo(r)));
    CREDO_LITERAE_AEQUALES(r, "intactum");

    CREDO_GRADUS("valores sub praefixo");
    CREDO_VERUM(constitutio_rogationi_respondere(t, "valores aura.v",
        r, magnitudo(r)));
    CREDO_LITERAE_AEQUALES(r, "aura.vis = 0.5\n");

    CREDO_GRADUS("valor unus: fines absentes lineola");
    CREDO_VERUM(constitutio_rogationi_respondere(t,
        "valor aura.gradus", r, magnitudo(r)));
    CREDO_LITERAE_AEQUALES(r, "aura.gradus = -2\ngenus numerus\n"
        "praestitutum -2\nfines - -\nOffset\n");

    CREDO_GRADUS("explica: victor stella notatur");
    CREDO_VERUM(constitutio_rogationi_respondere(t,
        "explica aura.vis", r, magnitudo(r)));
    CREDO_LITERAE_AEQUALES(r, "aura.vis\n* fundamentum aura = 0.5\n");

    CREDO_GRADUS("nomen ignotum: error");
    CREDO_VERUM(constitutio_rogationi_respondere(t,
        "explica aura.nihil", r, magnitudo(r)));
    CREDO_VERUM(strncmp(r, "error: ", VII) == ZEPHYRUM);
    constitutio_destruere(t);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "verba", _sectio_verba, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("constitutio_rogatio", SECTIONES);
}
