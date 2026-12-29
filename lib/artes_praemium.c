/* artes_praemium.c - vide artes_praemium.h */

#include "artes_praemium.h"
#include "constitutio_mores.h"
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define NUNTIUS  6.0f                /* secundae */

#define VICTI(k) \
    (offsetof(ArtesMores, victi) + (k) * magnitudo(s32))

hic_manens constans ConstitutioMos MORES[] = {
    { "artes.puncta.initium", CONSTITUTIO_NUMERUS,
      offsetof(ArtesMores, initium), "0", "28", "1",
      "Skill points you have from the start" },
    { "artes.puncta.gigas", CONSTITUTIO_NUMERUS,
      VICTI(ARTES_VICTUS_GIGAS), "0", "28", "1",
      "Skill points for beating a golem" },
    { "artes.puncta.trux", CONSTITUTIO_NUMERUS,
      VICTI(ARTES_VICTUS_TRUX), "0", "28", "1",
      "Skill points for a won troll fight, however many trolls" }
};

hic_manens constans character* constans TITULI[ARTES_VICTI] = {
    "Golem beaten",
    "Troll fight won"
};

ArtesMores
artes_mores_ordinarii (vacuum)
{
    ArtesMores m;

    memset(&m, ZEPHYRUM, magnitudo(m));
    m.initium                    = (s32)ARTES_PUNCTA;
    m.victi[ARTES_VICTUS_GIGAS]  = I;
    m.victi[ARTES_VICTUS_TRUX]   = I;
    redde m;
}

b32
artes_mores_instituere (
         Constitutio* tabula,
          ArtesMores* mores,
    ConstitutioCausa* causa)
{
    redde constitutio_mores_instituere(tabula, "artes", I, MORES,
        (i32)(magnitudo(MORES) / magnitudo(MORES[ZEPHYRUM])), mores,
        causa);
}

b32
artes_praemium_dare (
          ArtesPraemium* p,
                  Artes* artes,
    constans ArtesMores* mores,
            ArtesVictus  victus)
{
    s32 addita = ZEPHYRUM;

    dum (   addita < mores->victi[victus]
         && artes_punctum_addere(artes))
    {
        addita++;
    }
    si (addita == ZEPHYRUM)
    {
        redde FALSUM;
    }
    /* domini duo simul cadunt: nuntius unus summam dicit */
    si (p->restat <= 0.0f || p->victus != victus)
    {
        p->puncta = ZEPHYRUM;
    }
    p->victus = victus;
    p->puncta += addita;
    p->restat = NUNTIUS;
    redde VERUM;
}

vacuum
artes_praemium_promovere (
    ArtesPraemium* p,
              f32  dt)
{
    p->restat = p->restat > dt ? p->restat - dt : 0.0f;
}

vacuum
artes_praemii_textus (
    constans ArtesPraemium* p,
                 character* textus)
{
    sprintf(textus, "%s: %d new skill point%s!",
        TITULI[p->victus], p->puncta, p->puncta == I ? "" : "s");
}
