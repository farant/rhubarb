/* probatio_statua_lenitas.c - triangula paene complanata normales
 * miscent, acies plana manet */

#include "latina.h"
#include "credo.h"
#include "piscina.h"
#include "statua.h"
#include "statua_lenitas.h"
#include "statua_structor.h"
#include <math.h>

/* tectum: duo triangula super aciem communem, latera @cadunt */
interior Statua*
_tectum (
        f32  cadunt,
    Piscina* piscina)
{
        StatuaStructor* s = statua_structor_creare(piscina);
                   s32  m = statua_structor_materia(s, 0.5f, 0.5f,
                       0.5f, FALSUM);
    StereometriaVector a      = stereometria_vector(0.0f, 0.0f, 0.0f);
    StereometriaVector b      = stereometria_vector(0.0f, 0.0f, 1.0f);
    StereometriaVector infra  = stereometria_vector(0.0f, -9.0f, 0.0f);

    statua_structor_triangulum(s, m, a, b, stereometria_vector(1.0f,
        -cadunt, 0.5f), infra, NIHIL);
    statua_structor_triangulum(s, m, a, b, stereometria_vector(-1.0f,
        -cadunt, 0.5f), infra, NIHIL);
    redde statua_structor_finire(s);
}

interior vacuum
_sectio_tecti (
    CredoContextus* c)
{
    Piscina* piscina = piscina_generare_dynamicum(
        "probatio_statua_lenitas", (memoriae_index)MXXIV * MXXIV);
        i32 casus_acer;

    (vacuum)c;
    CREDO_NECESSE (piscina != NIHIL);
    per (casus_acer = ZEPHYRUM; casus_acer < II; casus_acer++)
    {
        Statua* s      = _tectum(casus_acer ? 2.0f : 0.1f, piscina);
           i32  recti  = ZEPHYRUM;
           i32  k;

        CREDO_NECESSE (s != NIHIL);
        CREDO_VERUM (statua_normales_lenire(s, 0.9f, piscina));
        per (k = ZEPHYRUM; k < s->verticum; k++)
        {
            constans f32* n = s->normales + k * III;
            f64 longa = sqrt((f64)(n[ZEPHYRUM] * n[ZEPHYRUM] + n[I]
                * n[I] + n[II] * n[II]));

            CREDO_VERUM (fabs(longa - 1.0) < 0.001);
            CREDO_VERUM (n[I] > 0.0f);
            recti += n[I] > 0.9999f ? I : ZEPHYRUM;
        }
        /* in acie communi quattuor vertices */
        CREDO_AEQUALIS_I32 (recti, casus_acer ? ZEPHYRUM : IV);
    }
    CREDO_FALSUM (statua_normales_lenire(NIHIL, 0.9f, piscina));
    piscina_destruere(piscina);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "tectum", _sectio_tecti, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("statua_lenitas", SECTIONES);
}
