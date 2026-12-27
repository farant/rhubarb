/* probatio_statua_mensura.c - capsa structa, mensa, ad altitudinem
 * aptata; cyclus per titulum */
#include "latina.h"
#include "chorda.h"
#include "credo.h"
#include "statua_mensura.h"
#include "statua_structor.h"
#include <string.h>

interior vacuum
_sectio_capsa (
    CredoContextus* c)
{
         StatuaStructor* s = statua_structor_creare(c->piscina);
        constans Statua* statua;
     StereometriaMatrix* matrices;
          StatuaMensura  m;

    CREDO_NECESSE(s != NIHIL);
    statua_structor_capsa(s, statua_structor_materia(s, 200.0f, 100.0f,
        50.0f, FALSUM), stereometria_vector(1.0f, 2.0f, 3.0f),
        stereometria_vector(4.0f, 5.0f, 6.0f));
    CREDO_AEQUALIS_I32(statua_structor_triangula(s), XII);
    statua = statua_structor_finire(s);
    CREDO_NECESSE(statua != NIHIL);
    matrices = (StereometriaMatrix*)piscina_allocare(c->piscina,
        (memoriae_index)statua->nodorum
        * magnitudo(StereometriaMatrix));
    statua_positura(statua, -I, 0.0f, matrices);

    CREDO_GRADUS("capsa stat ubi iussa est");
    CREDO_VERUM(statua_mensuram_capere(statua, matrices, &m));
    CREDO_F32_PROXIMUS(m.minimum.x, -1.0f, 0.0001f);
    CREDO_F32_PROXIMUS(m.maximum.x, 3.0f, 0.0001f);
    CREDO_F32_PROXIMUS(m.minimum.y, 2.0f, 0.0001f);
    CREDO_F32_PROXIMUS(m.maximum.y, 7.0f, 0.0001f);
    CREDO_F32_PROXIMUS(m.minimum.z, 0.0f, 0.0001f);
    CREDO_F32_PROXIMUS(m.maximum.z, 6.0f, 0.0001f);

    CREDO_GRADUS("scala ad altitudinem; plana manet");
    CREDO_F32_PROXIMUS(statua_scala_ad_altitudinem(&m, 2.0f), 0.4f,
        0.0001f);
    m.maximum.y = m.minimum.y;
    CREDO_F32_PROXIMUS(statua_scala_ad_altitudinem(&m, 2.0f), 1.0f,
        0.0f);
}

interior vacuum
_sectio_cyclus (
    CredoContextus* c)
{
          Statua statua;
    StatuaCyclus cycli[III];

    memset(&statua, ZEPHYRUM, magnitudo(statua));
    memset(cycli, ZEPHYRUM, magnitudo(cycli));
    CREDO_AEQUALIS_S32(statua_cyclum_invenire(&statua, "run", NIHIL),
        -I);
    cycli[ZEPHYRUM].titulus  = chorda_ex_literis("climb_ledge",
        c->piscina);
    cycli[I].titulus   = chorda_ex_literis("climb_up", c->piscina);
    cycli[II].titulus  = chorda_ex_literis("fox_run", c->piscina);
    statua.cycli       = cycli;
    statua.cyclorum    = III;
    CREDO_AEQUALIS_S32(statua_cyclum_invenire(&statua, "climb", NIHIL),
        ZEPHYRUM);
    CREDO_AEQUALIS_S32(statua_cyclum_invenire(&statua, "climb",
        "ledge"), I);
    CREDO_AEQUALIS_S32(statua_cyclum_invenire(&statua, "run", NIHIL),
        II);
    CREDO_AEQUALIS_S32(statua_cyclum_invenire(&statua, "Run", NIHIL),
        -I);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "capsa", _sectio_capsa, NIHIL, NIHIL, NIHIL, NIHIL },
    { "cyclus", _sectio_cyclus, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("statua_mensura", SECTIONES);
}
