/* probatio_sonus_terrae.c - Sonus terrae: factores ex terra */

#include "latina.h"
#include "credo.h"
#include "ambulator_silva.h"
#include "sonus_terrae.h"
#include <stdio.h>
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

/* terra plana libra XL (mare longe infra), rivus latitudinis IV
 * secundum z libra XLI, fundus XXXIX */
interior f32
_solum_rivi (
    constans vacuum* datum,
                f32  x,
                f32  z)
{
    (vacuum)datum;
    (vacuum)z;
    redde x > -2.0f && x < 2.0f ? 39.0f : 42.0f;
}

interior f32
_aqua_rivi (
    constans vacuum* datum,
                f32  x,
                f32  z)
{
    (vacuum)datum;
    (vacuum)z;
    redde x > -2.0f && x < 2.0f ? 41.0f : -1000.0f;
}

interior vacuum
_sectio_rivus (
    CredoContextus* c)
{
     TerrenumRegio regio = ambulator_regio(VII, TERRENUM_PLAGA_PINETUM);
       SonusTerrae s;
    SonusLociLocus l;
               f32 prior = 1.0f;
               i32 k;

    (vacuum)c;
    memset(&regio.fundamentum, ZEPHYRUM, magnitudo(regio.fundamentum));
    regio.fundamentum.altitudo  = _solum_rivi;
    regio.fundamentum.libra     = regio.aqua;
    regio.fundamentum.aqua      = _aqua_rivi;
    memset(&l, ZEPHYRUM, magnitudo(l));
    sonus_terrae_initiare(&s, &regio);

    CREDO_GRADUS("in rivo supra mare plena; cum distantia cadit");
    CREDO_VERUM (terrenum_altitudo(&regio, 0.0f, 0.0f)
        > regio.aqua);
    sonus_terrae_locum_legere(&s, 0.0f, 0.0f, &l);
    CREDO_VERUM (l.factores[SONUS_LOCI_AQUA] == 1.0f);
    per (k = III; k < XXV; k++)
    {
        f32 aqua;

        sonus_terrae_locum_legere(&s, (f32)k, 7.0f * (f32)k, &l);
        aqua = l.factores[SONUS_LOCI_AQUA];
        imprimere("    distantia %u: aqua %.2f\n", k,
            (duplex)aqua);
        CREDO_VERUM (aqua > 0.0f && aqua <= prior);
        prior = aqua;
    }
    CREDO_VERUM (prior < 0.5f);
    sonus_terrae_locum_legere(&s, 27.0f, 0.0f, &l);
    CREDO_VERUM (l.factores[SONUS_LOCI_AQUA] == 0.0f);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "factores", _sectio_factores, NIHIL, NIHIL, NIHIL, NIHIL },
    { "rivus", _sectio_rivus, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("sonus_terrae", SECTIONES);
}
