/* ambulator_nexus_pictura.c - vide ambulator_nexus_pictura.h */

#include "ambulator_nexus_pictura.h"
#include "ambulator_cursus.h"
#include "pictura_qualitas.h"
#include <stddef.h>
#include <stdio.h>
#include <string.h>

hic_manens constans OptioLudi OPTIONES[] = {
    { "-machina", OPTIO_VEXILLUM,
      offsetof(OptionesPicturae, machina),
      NIHIL, NIHIL, NIHIL, NIHIL,
      "draw with the graphics card and light" },
    { "-machina-plana", OPTIO_VEXILLUM,
      offsetof(OptionesPicturae, machina_plana),
      NIHIL, NIHIL, NIHIL, NIHIL,
      "draw with the graphics card, without light" },
    { "-sine-machina", OPTIO_VEXILLUM,
      offsetof(OptionesPicturae, sine_machina),
      NIHIL, NIHIL, NIHIL, NIHIL,
      "draw without the graphics card" },
    { "-charta", OPTIO_LONGUS,
      offsetof(OptionesPicturae, charta),
      "0", "15", "0", "N",
      "which graphics card; 0: the usual one" },
    { "-umbratores", OPTIO_TEXTUS,
      offsetof(OptionesPicturae, umbratores),
      NIHIL, NIHIL, "build/umbratores", "DIR",
      "where compiled shaders are kept; -: nowhere" },
    { "-qualitas", OPTIO_TEXTUS,
      offsetof(OptionesPicturae, qualitas),
      NIHIL, NIHIL, NIHIL, "LIST",
      "a simpler picture, as scala=0.5,umbrae=1024" },
    { "-tuber", OPTIO_TEXTUS,
      offsetof(OptionesPicturae, tuber),
      NIHIL, NIHIL, NIHIL, "FRAMES",
      "the potato picture, turned over at these frames" },
    { "-media-levis", OPTIO_VEXILLUM,
      offsetof(OptionesPicturae, media_levis),
      NIHIL, NIHIL, NIHIL, NIHIL,
      "a lighter medium picture, for phones" },
    { "-antrum-plenum", OPTIO_VEXILLUM,
      offsetof(OptionesPicturae, antrum_plenum),
      NIHIL, NIHIL, NIHIL, NIHIL,
      "full picture in dungeons, whatever it is outside" },
    { "-lumen", OPTIO_LONGUS,
      offsetof(OptionesPicturae, lumen),
      "0", "5", NIHIL, "N",
      "light in houses and dungeons; 0: the old one" },
    { "-umbrae", OPTIO_LONGUS,
      offsetof(OptionesPicturae, umbrae),
      "0", "1000", "0", "N",
      "how far shadows reach; 0: as usual" },
    { "-acies", OPTIO_LONGUS,
      offsetof(OptionesPicturae, acies),
      "0", "3", "3", "N",
      "depth of field: none, far, band, model" },
    { "-acies-vis", OPTIO_LONGUS,
      offsetof(OptionesPicturae, acies_vis),
      "0", "150", NIHIL, "N",
      "how strong the depth of field is" }
};

OptionesPars
ambulator_nexus_pictura_optiones (
    OptionesPicturae* o)
{
    OptionesPars pars;

    memset(o, ZEPHYRUM, magnitudo(*o));
    o->lumen      = -I;
    o->acies_vis  = -I;
    pars.titulus  = "Picture";
    pars.tabula   = OPTIONES;
    pars.numerus  = OPTIONES_NUMERUS(OPTIONES);
    pars.sedes    = o;
    redde pars;
}

b32
ambulator_nexus_pictura_perficere (
    OptionesPicturae* o,
       OptionesCausa* causa)
{
    StatuaPictrixQualitas q;

    si (o->tuber && (*o->tuber < '0' || *o->tuber > '9'))
    {
        sprintf(causa->textus, "-tuber: takes frame numbers like"
            " 100,200, not %.80s", o->tuber);
        redde FALSUM;
    }
    si (o->qualitas && !pictura_qualitatem_legere(o->qualitas, &q))
    {
        sprintf(causa->textus, "-qualitas: cannot be read: %.120s",
            o->qualitas);
        redde FALSUM;
    }
    redde VERUM;
}

StatuaPictrixQualitas
ambulator_nexus_pictura_qualitas (
    constans Cursus* cursus)
{
    PicturaMores m = pictura_mores_ordinarii();

    si (!cursus->tuber && cursus->media && cursus->media_levis)
    {
        redde pictura_media_levis_qualitas();
    }
    m.tuber = cursus->tuber;
    m.media = cursus->media;
    redde pictura_qualitas_morum(&m);
}

s32
ambulator_nexus_pictura_lumen_electum (
    Cursus* cursus,
       f32* claritas)
{
    constans PicturaMores* m      = &cursus->constitutio.pictura;
                      b32  lumen  = m->lumen;

    *claritas = m->claritas;
    si (cursus->luminis_datum >= ZEPHYRUM)
    {
        lumen      = cursus->luminis_datum > ZEPHYRUM;
        *claritas  = lumen ? (f32)(cursus->luminis_datum - I)
            * PICTURA_CLARITATIS_GRADUS : m->claritas;
    }
    redde !lumen ? CONCLAVE_LUMEN_NULLUM : cursus->tuber
        ? CONCLAVE_LUMEN_MEMORIA : CONCLAVE_LUMEN_CASCADAE;
}
