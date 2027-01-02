/* ambulator_nexus_relatio.c - vide ambulator_nexus_relatio.h */

#include "ambulator_nexus_relatio.h"
#include <stddef.h>
#include <string.h>

#define VIA_MAXIMA  (M - XXXII)   /* titulus plagulae sequitur */

hic_manens constans OptioLudi OPTIONES[] = {
    { "-imago", OPTIO_TEXTUS,
      offsetof(OptionesRelationis, via_imaginis),
      NIHIL, NIHIL, NIHIL, "FILE",
      "write the last picture as PNG" },
    { "-acta", OPTIO_TEXTUS,
      offsetof(OptionesRelationis, acta),
      NIHIL, NIHIL, NIHIL, "DIR",
      "write a log here and take picture requests" },
    { "-defectus", OPTIO_TEXTUS,
      offsetof(OptionesRelationis, via_defectuum),
      NIHIL, NIHIL, NIHIL, "FILE",
      "where missing things are noted; -: nowhere" },
    { "-commentarius", OPTIO_TEXTUS,
      offsetof(OptionesRelationis, commentarius),
      NIHIL, NIHIL, NIHIL, "DIR",
      "where slow frames are noted; -: nowhere" },
    { "-memoriale", OPTIO_TEXTUS,
      offsetof(OptionesRelationis, memoriale),
      NIHIL, NIHIL, NIHIL, "DIR",
      "where play sessions are recorded; -: nowhere" },
    { "-graphum", OPTIO_VEXILLUM,
      offsetof(OptionesRelationis, graphum),
      NIHIL, NIHIL, NIHIL, NIHIL,
      "show the newest frame times" },
    { "-quadri-tempus", OPTIO_LONGUS,
      offsetof(OptionesRelationis, quadri_tempus),
      "0", "2", "0", "N",
      "time the whole frame on the graphics card" }
};

OptionesPars
ambulator_nexus_relatio_optiones (
    OptionesRelationis* o)
{
    OptionesPars pars;

    memset(o, ZEPHYRUM, magnitudo(*o));
    pars.titulus  = "Reports";
    pars.tabula   = OPTIONES;
    pars.numerus  = OPTIONES_NUMERUS(OPTIONES);
    pars.sedes    = o;
    redde pars;
}

b32
ambulator_nexus_relatio_perficere (
    OptionesRelationis* o,
    OptionesCausa* causa)
{
    si (o->acta && strlen(o->acta) >= VIA_MAXIMA)
    {
        strcpy(causa->textus, "-acta: the path is too long");
        redde FALSUM;
    }
    redde VERUM;
}
