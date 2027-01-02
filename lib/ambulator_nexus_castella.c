/* ambulator_nexus_castella.c - vide ambulator_nexus_castella.h */

#include "ambulator_nexus_castella.h"
#include "ambulator_cursus.h"
#include "ambulator_nexus_petrae.h"
#include "ambulator_optiones.h"
#include "fenestra_tempus.h"
#include <stddef.h>
#include <stdio.h>
#include <string.h>

hic_manens constans OptioLudi OPTIONES[] = {
    { "-castella", OPTIO_LONGUS,
      offsetof(OptionesCastellorum, castella),
      "0", "1", "1", "0/1",
      "castles in the endless land" },
    { "-ad-castellum", OPTIO_VEXILLUM,
      offsetof(OptionesCastellorum, ad_castellum),
      NIHIL, NIHIL, NIHIL, NIHIL,
      "start beside the nearest castle" },
    { "-castellum", OPTIO_LONGUS,
      offsetof(OptionesCastellorum, semen),
      "0", "2000000000", NIHIL, "SEED",
      "one castle near the start" },
    { "-castelli-genus", OPTIO_LONGUS,
      offsetof(OptionesCastellorum, genus),
      "0", "4", NIHIL, "N",
      "ring, headland, cliff, shore, lookout" },
    { "-castelli-aetas", OPTIO_LONGUS,
      offsetof(OptionesCastellorum, aetas),
      "0", "16", "10", "N",
      "from new to fallen" },
    { "-castelli-lapis", OPTIO_LONGUS,
      offsetof(OptionesCastellorum, lapis),
      "0", "2", "0", "N",
      "granite, sandstone, limestone" },
    { "-castelli-textura", OPTIO_LONGUS,
      offsetof(OptionesCastellorum, textura),
      "0", "1", "1", "0/1",
      "textured walls" },
    { "-castelli-distantia", OPTIO_LONGUS,
      offsetof(OptionesCastellorum, distantia),
      "0", "2000", NIHIL, "N",
      "how far from the start the castle stands" }
};

OptionesPars
ambulator_nexus_castella_optiones (
    OptionesCastellorum* o)
{
    OptionesPars pars;

    memset(o, ZEPHYRUM, magnitudo(*o));
    o->semen      = -I;
    o->genus      = -I;
    o->distantia  = -I;
    pars.titulus  = "Castles";
    pars.tabula   = OPTIONES;
    pars.numerus  = OPTIONES_NUMERUS(OPTIONES);
    pars.sedes    = o;
    redde pars;
}

b32
ambulator_nexus_castella_perficere (
    OptionesCastellorum* o)
{
    si (o->ad_castellum)
    {
        o->castella = I;
    }
    redde VERUM;
}

vacuum
ambulator_nexus_castella_parare (
               Cursus* cursus,
    constans Optiones* optiones,
        TerrenumRegio* regio)
{
    AmbulatorCastella* c = &cursus->castella;

    /* fila operibus situum: una; passus fixus nulla - opus in
     * mittendo ipso perficitur (opifices.h R7), ergo semper eodem
     * quadro adest */
    ambulator_castella_initiare(c, cursus->piscina,
        &cursus->arboretum,
        cursus->tempus.passus.activus ? ZEPHYRUM : I,
        ambulator_nexus_petrae_statua_dimissa, cursus);
    si (   optiones->castella.semen < ZEPHYRUM
        && !optiones->castella.castella)
    {
        redde;
    }
    si (optiones->castella.textura)
    {
        b32 petra = ambulator_nexus_petrae_tegulam_generare(cursus);

        (vacuum)ambulator_castella_tegulas_generare(c,
            petra ? &cursus->rupis_tabulae.color : NIHIL,
            cursus->rupis_tegula,
            optiones->castella.semen < ZEPHYRUM
            ? (i32)optiones->terrenum.semen
                : (i32)optiones->castella.semen);
    }
    si (optiones->castella.semen < ZEPHYRUM)
    {
        ambulator_castella_situs_parare(c, regio,
            (f32)optiones->terrenum.initium_x,
            (f32)optiones->terrenum.initium_z);
    }
    alioquin
    {
        AmbulatorCastellumPraecepta p;

        p.semen      = (i32)optiones->castella.semen;
        p.genus      = (s32)optiones->castella.genus;
        p.aetas      = (s32)optiones->castella.aetas;
        p.lapis      = (s32)optiones->castella.lapis;
        p.distantia  = (s32)optiones->castella.distantia;
        p.initium_x  = (f32)optiones->terrenum.initium_x;
        p.initium_z  = (f32)optiones->terrenum.initium_z;
        (vacuum)ambulator_castella_unum_ponere(c, &p, regio);
    }
}

vacuum
ambulator_nexus_castella_curare (
    Cursus* cursus,
       f32  x,
       f32  z,
       f32  alter_x,
       f32  alter_z)
{
    TerrenumRegio* regiones[III];
              s64  ante = fenestra_tempus_ms();

    regiones[ZEPHYRUM]  = &cursus->oves.regio;
    regiones[I]         = &cursus->sonus_terrae.regio;
    regiones[II]        = &cursus->regio_limacum;
    si (ambulator_castella_cellas_curare(&cursus->castella,
        cursus->tempus_anni, x, z, alter_x, alter_z, regiones, III))
    {
        /* solum sub castello novo aliud est */
        lampyrides_oblivisci(&cursus->lampyrides.lampyrides);
        imprimere("ambulator: castella: situs mutati (%ld ms)\n",
            (longus)(fenestra_tempus_ms() - ante));
        ambulator_castella_nuntiare(&cursus->castella);
    }
    ante = fenestra_tempus_ms();
    cursus->castella.tenentur = ambulator_stelae_quaerit(
        &cursus->stelae);
    si (ambulator_castella_muros_curare(&cursus->castella,
        cursus->tempus_anni, x, z, alter_x, alter_z))
    {
        imprimere("ambulator: castella: muri accepti (%ld ms)\n",
            (longus)(fenestra_tempus_ms() - ante));
    }
}
