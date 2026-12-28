/* probatio_sonus_terrae.c - Sonus terrae: factores ex terra */

#include "latina.h"
#include "credo.h"
#include "ambulator_silva.h"
#include "sonus_terrae.h"
#include <string.h>

interior vacuum
_sectio_factores (
    CredoContextus* c)
{
     TerrenumRegio regio = ambulator_regio(VII, TERRENUM_PLAGA_PINETUM);
       SonusTerrae s;
    SonusLociLocus l;
               i32 k;
               i32 m;
               i32 silvestria  = ZEPHYRUM;
               i32 prava       = ZEPHYRUM;
               i32 humida      = ZEPHYRUM;
               i32 sicca       = ZEPHYRUM;

    (vacuum)c;
    per (k = ZEPHYRUM; k < CC; k++)
    {
        f32 x = (f32)(k % XX) * 24.0f - 240.0f;
        f32 z = (f32)(k / XX) * 48.0f - 240.0f;

        sonus_terrae_initiare(&s, &regio);
        memset(&l, ZEPHYRUM, magnitudo(l));
        sonus_terrae_locum_legere(&s, x, z, &l);
        per (m = ZEPHYRUM; m < SONUS_LOCI_FACTORES; m++)
        {
            prava += l.factores[m] < 0.0f || l.factores[m] > 1.001f
                ? I : ZEPHYRUM;
        }
        silvestria += l.factores[SONUS_LOCI_SILVA] > 0.3f
            ? I : ZEPHYRUM;
        si (terrenum_altitudo(&regio, x, z) < regio.aqua)
        {
            humida++;
            CREDO_VERUM (l.factores[SONUS_LOCI_AQUA] == 1.0f);
        }
        alioquin
        {
            sicca += l.factores[SONUS_LOCI_AQUA] == 0.0f
                ? I : ZEPHYRUM;
            CREDO_VERUM (l.factores[SONUS_LOCI_AQUA] < 1.0f);
        }
    }
    CREDO_GRADUS("factores in [0, 1]; silva, aqua, siccum inveniuntur");
    CREDO_AEQUALIS_I32 (prava, ZEPHYRUM);
    CREDO_MAIOR_I32 (silvestria, ZEPHYRUM);
    CREDO_MAIOR_I32 (humida, ZEPHYRUM);
    CREDO_MAIOR_I32 (sicca, ZEPHYRUM);

    CREDO_GRADUS("ventus et pluvia vocantis intacta manent");
    l.factores[SONUS_LOCI_VENTUS] = 0.25f;
    l.factores[SONUS_LOCI_PLUVIA] = 0.75f;
    sonus_terrae_locum_legere(&s, 0.0f, 0.0f, &l);
    CREDO_VERUM (l.factores[SONUS_LOCI_VENTUS] == 0.25f);
    CREDO_VERUM (l.factores[SONUS_LOCI_PLUVIA] == 0.75f);

    CREDO_GRADUS("frondes quarta quaque vice tantum numerantur");
    sonus_terrae_initiare(&s, &regio);
    per (k = ZEPHYRUM; k < V; k++)
    {
        l.factores[SONUS_LOCI_FRONDES] = -1.0f;
        sonus_terrae_locum_legere(&s, 0.0f, 0.0f, &l);
        CREDO_VERUM ((l.factores[SONUS_LOCI_FRONDES] >= 0.0f)
            == (k % IV == ZEPHYRUM));
    }
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "factores", _sectio_factores, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("sonus_terrae", SECTIONES);
}
