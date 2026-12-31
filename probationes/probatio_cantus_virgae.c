/* probatio_cantus_virgae.c - manus: scala, lapsus, tremor; vox sine
 * exitu tacet; tibia finita manet */

#include "latina.h"
#include "cantus_virgae.h"
#include "credo.h"
#include <math.h>
#include <string.h>

interior vacuum
_sectio_scala (
    CredoContextus* c)
{
    (vacuum)c;
    CREDO_VERUM(cantus_virgae_nota_proxima(72.3f) == 72.0f);
    CREDO_VERUM(cantus_virgae_nota_proxima(73.4f) == 74.0f);
    CREDO_VERUM(cantus_virgae_nota_proxima(77.0f) == 76.0f);
    CREDO_VERUM(cantus_virgae_nota_proxima(83.5f) == 84.0f);
}

interior vacuum
_sectio_manus (
    CredoContextus* c)
{
          VirgaeManus m;
                  f32 prior;
                  f32 maxima = 0.0f;
                  i32 k;

    (vacuum)c;
    memset(&m, ZEPHYRUM, magnitudo(m));
    cantus_virgae_manum_movere(&m, VERUM, 0.0f, 0.0f);
    CREDO_VERUM(m.sonat);
    CREDO_VERUM(m.nota == CANTUS_VIRGAE_MEDIUM);
    per (k = ZEPHYRUM; k < CXX; k++)
    {
        prior = m.nota;
        cantus_virgae_manum_movere(&m, VERUM, 1.0f, 9.0f);
        CREDO_VERUM(m.nota >= prior);
        maxima = m.nota - prior > maxima ? m.nota - prior : maxima;
        CREDO_VERUM(m.vis <= 1.0f);
        CREDO_VERUM(fabs((f64)(cantus_virgae_nota_audita(&m) - m.nota))
            < 1.0);
    }
    CREDO_VERUM(maxima < 2.0f);        /* labitur, non salit */
    CREDO_VERUM(m.nota > 83.9f);
    CREDO_VERUM(m.nota <= 84.0f);
    cantus_virgae_manum_movere(&m, FALSUM, 1.0f, 1.0f);
    CREDO_FALSUM(m.sonat);
    cantus_virgae_manum_movere(&m, VERUM, 0.0f, -1.0f);
    CREDO_VERUM(m.nota == 60.0f);
}

interior vacuum
_sectio_vox (
    CredoContextus* c)
{
     TibiaParametra p = cantus_virgae_tibia();
           TibiaVox v;
       CantusVirgae a;
                f32 apex = 0.0f;
                i32 k;

    (vacuum)c;
    tibia_vocem_parare(&v, &p, 72.0f);
    per (k = ZEPHYRUM; k < SONUS_FREQUENTIA / II; k++)
    {
        f32 e = (f32)fabs((f64)tibia_vocis_proximum(&v));

        apex = e > apex ? e : apex;
    }
    CREDO_VERUM(apex > 0.3f);
    CREDO_VERUM(apex <= 1.0f);
    /* sine exitu nihil fit; sine alimento manus desinit */
    cantus_virgae_parare(&a, NIHIL);
    cantus_virgae_moderari(&a, VERUM, 0.0f, 0.0f);
    cantus_virgae_curare(&a, XVI);
    CREDO_VERUM(a.manus.sonat);
    CREDO_FALSUM(a.aperta);
    cantus_virgae_curare(&a, CC);
    CREDO_FALSUM(a.manus.sonat);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "scala", _sectio_scala, NIHIL, NIHIL, NIHIL, NIHIL },
    { "manus", _sectio_manus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "vox", _sectio_vox, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("cantus_virgae", SECTIONES);
}
