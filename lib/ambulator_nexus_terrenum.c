/* ambulator_nexus_terrenum.c - vide ambulator_nexus_terrenum.h */

#include "ambulator_nexus_terrenum.h"
#include "ambulator_mundi.h"
#include "terrenum.h"
#include "terrenum_tofi_loca.h"
#include <stddef.h>
#include <stdio.h>
#include <string.h>

hic_manens constans OptioLudi OPTIONES[] = {
    { "-terrenum", OPTIO_LONGUS,
      offsetof(OptionesTerreni, semen),
      "0", "2000000000", NIHIL, "SEED",
      "the seed of an endless land" },
    { "-orbis", OPTIO_LONGUS,
      offsetof(OptionesTerreni, orbis),
      "0", "4096", "0", "N",
      "an island this many wide cells across; 0: none" },
    { "-insula", OPTIO_LONGUS,
      offsetof(OptionesTerreni, insula),
      "0", "1", NIHIL, "0/1",
      "the old or the new island" },
    { "-radius", OPTIO_LONGUS,
      offsetof(OptionesTerreni, radius),
      "1", "5", "5", "N",
      "tiles drawn in each direction" },
    { "-plaga", OPTIO_TEXTUS,
      offsetof(OptionesTerreni, plaga_dicta),
      NIHIL, NIHIL, NIHIL, "NAME",
      "pinetum or palus (pinetum)" },
    { "-initium-x", OPTIO_LONGUS,
      offsetof(OptionesTerreni, initium_x),
      "-100000", "100000", "128", "X",
      "where the character starts" },
    { "-initium-z", OPTIO_LONGUS,
      offsetof(OptionesTerreni, initium_z),
      "-100000", "100000", "128", "Z",
      "where the character starts" },
    { "-vestita", OPTIO_VEXILLUM,
      offsetof(OptionesTerreni, vestita),
      NIHIL, NIHIL, NIHIL, NIHIL,
      "clad the cliffs with rock" },
    { "-schistus", OPTIO_LONGUS,
      offsetof(OptionesTerreni, schistus),
      "0", "100", "0", "N",
      "how much of the land is schist" },
    { "-tofus", OPTIO_LONGUS,
      offsetof(OptionesTerreni, tofus),
      "0", "100", "0", "N",
      "how much of the land is tuff" },
    { "-calor", OPTIO_LONGUS,
      offsetof(OptionesTerreni, calor),
      "0", "100", "0", "N",
      "from cold to warm" },
    { "-locus-tofi", OPTIO_TEXTUS,
      offsetof(OptionesTerreni, locus_tofi_dictus),
      NIHIL, NIHIL, NIHIL, "NAME",
      "one tuff place: vallis, lingua, mons, cava, coni" },
    { "-locus-graniti", OPTIO_VERITAS,
      offsetof(OptionesTerreni, locus_graniti),
      NIHIL, NIHIL, "0", "0/1",
      "one granite place" },
    { "-fontes-clari", OPTIO_VEXILLUM,
      offsetof(OptionesTerreni, fontes_clari),
      NIHIL, NIHIL, NIHIL, NIHIL,
      "the older, light springs on the new island" },
    { "-rupes-durae", OPTIO_VEXILLUM,
      offsetof(OptionesTerreni, rupes_durae),
      NIHIL, NIHIL, NIHIL, NIHIL,
      "the older, hard edge from ground to rock there" },
    { "-gramen", OPTIO_LONGUS,
      offsetof(OptionesTerreni, gramen),
      "0", "5", "2", "N",
      "how many tiles away grass grows; 0: none" },
    { "-gramen-densitas", OPTIO_LONGUS,
      offsetof(OptionesTerreni, gramen_densitas),
      "0", "16", "0", "N",
      "tufts per square unit; 0: as usual" },
    { "-longinqua", OPTIO_LONGUS,
      offsetof(OptionesTerreni, longinqua),
      "0", "8", "8", "N",
      "how far the distant land reaches; 0: none" },
    { "-transitus", OPTIO_LONGUS,
      offsetof(OptionesTerreni, transitus),
      "0", "128", "32", "N",
      "how wide near land fades into far land" },
    { "-operarii", OPTIO_LONGUS,
      offsetof(OptionesTerreni, operarii),
      "-1", "8", "-1", "N",
      "worker threads for the land; -1: by processor" }
};

OptionesPars
ambulator_nexus_terrenum_optiones (
    OptionesTerreni* o)
{
    OptionesPars pars;

    memset(o, ZEPHYRUM, magnitudo(*o));
    o->semen      = -I;
    o->insula     = AMBULATOR_INSULA_TACITA;
    pars.titulus  = "Land and island";
    pars.tabula   = OPTIONES;
    pars.numerus  = OPTIONES_NUMERUS(OPTIONES);
    pars.sedes    = o;
    redde pars;
}

b32
ambulator_nexus_terrenum_perficere (
    OptionesTerreni* o,
      OptionesCausa* causa)
{
    o->plaga       = TERRENUM_PLAGA_PINETUM;
    o->locus_tofi  = TERRENUM_TOFI_LOCORUM;
    si (o->plaga_dicta && strcmp(o->plaga_dicta, "palus") == ZEPHYRUM)
    {
        o->plaga = TERRENUM_PLAGA_PALUS;
    }
    alioquin si (   o->plaga_dicta
                 && strcmp(o->plaga_dicta, "pinetum") != ZEPHYRUM)
    {
        sprintf(causa->textus, "-plaga: takes pinetum or palus, not"
            " %.80s", o->plaga_dicta);
        redde FALSUM;
    }
    si (o->locus_tofi_dictus)
    {
        o->locus_tofi = terrenum_tofi_locus_ex_titulo(
            o->locus_tofi_dictus);
        si (o->locus_tofi >= TERRENUM_TOFI_LOCORUM)
        {
            sprintf(causa->textus, "-locus-tofi: takes vallis, lingua,"
                " mons, cava or coni, not %.80s", o->locus_tofi_dictus);
            redde FALSUM;
        }
    }
    redde VERUM;
}
