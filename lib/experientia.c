/* experientia.c - vide experientia.h */

#include "experientia.h"
#include "constitutio_mores.h"
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define LINEA_PATET   4.0f           /* secundae post ultimum lucrum */
#define SEQUITUR      5.0f           /* partes residui per secundam */

#define FONS(f) \
    (offsetof(ExperientiaMores, fontes) + (f) * magnitudo(s32))

hic_manens constans ConstitutioMos MORES[] = {
    { "artes.puncta.initium", CONSTITUTIO_NUMERUS,
      offsetof(ExperientiaMores, initium), "0", "84", "1",
      "Skill points you have at level 1" },
    { "artes.experientia.limax", CONSTITUTIO_NUMERUS,
      FONS(EXPERIENTIA_LIMAX), "0", "10000", "1",
      "XP for a slime (a big one counts as the two it splits into)" },
    { "artes.experientia.spora", CONSTITUTIO_NUMERUS,
      FONS(EXPERIENTIA_SPORA), "0", "10000", "1",
      "XP for a spore" },
    { "artes.experientia.gigas", CONSTITUTIO_NUMERUS,
      FONS(EXPERIENTIA_GIGAS), "0", "10000", "5",
      "XP for a golem" },
    { "artes.experientia.trux", CONSTITUTIO_NUMERUS,
      FONS(EXPERIENTIA_TRUX), "0", "10000", "5",
      "XP for a troll" },
    { "artes.experientia.turba", CONSTITUTIO_NUMERUS,
      FONS(EXPERIENTIA_TURBA), "0", "10000", "1",
      "XP for every 5 monsters on a swarm floor" },
    { "artes.gradus.primus", CONSTITUTIO_NUMERUS,
      offsetof(ExperientiaMores, primus), "1", "10000", "5",
      "XP from level 1 to level 2" },
    { "artes.gradus.crescit", CONSTITUTIO_NUMERUS,
      offsetof(ExperientiaMores, crescit), "0", "10000", "5",
      "How much more XP each level needs than the one before" }
};

ExperientiaMores
experientia_mores_ordinarii (vacuum)
{
    ExperientiaMores m;

    m.initium                    = (s32)ARTES_PUNCTA;
    m.fontes[EXPERIENTIA_LIMAX]  = V;
    m.fontes[EXPERIENTIA_SPORA]  = V;
    m.fontes[EXPERIENTIA_GIGAS]  = C;
    m.fontes[EXPERIENTIA_TRUX]   = C;
    m.fontes[EXPERIENTIA_TURBA]  = I;     /* V milia cadunt */
    m.primus                     = LX;
    m.crescit                    = XL;
    redde m;
}

b32
experientia_mores_instituere (
         Constitutio* tabula,
    ExperientiaMores* mores,
    ConstitutioCausa* causa)
{
    redde constitutio_mores_instituere(tabula, "artes", I, MORES,
        (i32)(magnitudo(MORES) / magnitudo(MORES[ZEPHYRUM])), mores,
        causa);
}

s32
experientia_gradus (
    constans Artes* artes)
{
    redde artes->merita + I;
}

s32
experientia_poscit (
    constans ExperientiaMores* mores,
                          s32  gradus)
{
    s32 summa = mores->primus + (gradus - I) * mores->crescit;

    redde summa < I ? I : summa;
}

f32
experientia_pars (
               constans Artes* artes,
    constans ExperientiaMores* mores)
{
    f32 pars = (f32)artes->experientia
        / (f32)experientia_poscit(mores, experientia_gradus(artes));

    redde pars > 1.0f ? 1.0f : pars;
}

interior f32
_plenitudo (
               constans Artes* artes,
    constans ExperientiaMores* mores)
{
    redde (f32)experientia_gradus(artes)
        + experientia_pars(artes, mores);
}

b32
experientia_addere (
             ExperientiaVisus* visus,
                        Artes* artes,
    constans ExperientiaMores* mores,
                          s32  numerus)
{
    s32 orti = ZEPHYRUM;
    s32 poscit;

    si (   numerus             <= ZEPHYRUM
        || artes_puncta(artes) >= (s32)ARTES_PUNCTA_SUMMA)
    {
        redde FALSUM;
    }
    si (visus->restat <= 0.0f)
    {
        visus->additum    = ZEPHYRUM;
        visus->plenitudo  = _plenitudo(artes, mores);
    }
    visus->additum      += numerus;
    visus->restat       = LINEA_PATET;
    artes->experientia  += numerus;
    dum (artes->experientia >= (poscit = experientia_poscit(mores,
             experientia_gradus(artes))))
    {
        si (!artes_punctum_addere(artes))
        {
            artes->experientia = ZEPHYRUM;      /* gradus summus */
            frange;
        }
        artes->experientia -= poscit;
        orti++;
    }
    si (orti == ZEPHYRUM)
    {
        redde FALSUM;
    }
    si (visus->nuntius <= 0.0f)
    {
        visus->puncta = ZEPHYRUM;
    }
    visus->puncta   += orti;
    visus->nuntius  = EXPERIENTIAE_NUNTIUS;
    visus->restat   = EXPERIENTIAE_NUNTIUS;
    redde VERUM;
}

b32
experientia_dare (
             ExperientiaVisus* visus,
                        Artes* artes,
    constans ExperientiaMores* mores,
              ExperientiaFons  fons,
                          i32  quot)
{
    redde experientia_addere(visus, artes, mores, mores->fontes[fons]
        * (s32)quot);
}

vacuum
experientia_victos_numerare (
    constans Pugna* pugna,
               i32  victi[EXPERIENTIAE_FONTES])
{
    i32 k;

    per (k = ZEPHYRUM; k < pugna->eventuum; k++)
    {
        constans PugnaEventus* e = &pugna->eventus[k];

        si (e->genus != PUGNA_EVENTUS_MORITUR)
        {
            perge;
        }
        victi[pugna->creaturae[e->index].genus == PUGNA_SPORA
            ? EXPERIENTIA_SPORA : EXPERIENTIA_LIMAX]++;
    }
}

/* lineam promovere */
interior vacuum
_promovere (
             ExperientiaVisus* visus,
               constans Artes* artes,
    constans ExperientiaMores* mores,
                          f32  dt)
{
    f32 pars = dt * SEQUITUR;

    visus->restat   = visus->restat > dt ? visus->restat - dt : 0.0f;
    visus->nuntius  = visus->nuntius > dt ? visus->nuntius - dt : 0.0f;
    visus->plenitudo += (_plenitudo(artes, mores) - visus->plenitudo)
        * (pars > 1.0f ? 1.0f : pars);
}

b32
experientia_curare (
             ExperientiaVisus* visus,
                        Artes* artes,
    constans ExperientiaMores* mores,
                          i32  victi[EXPERIENTIAE_FONTES],
                          f32  dt)
{
    b32 patebat  = visus->restat > 0.0f;
    b32 crevit   = FALSUM;
    i32 k;

    per (k = ZEPHYRUM; k < (i32)EXPERIENTIAE_FONTES; k++)
    {
        crevit    = experientia_dare(visus, artes, mores,
            (ExperientiaFons)k, victi[k]) || crevit;
        victi[k]  = ZEPHYRUM;
    }
    _promovere(visus, artes, mores, dt);
    redde crevit || (patebat && visus->restat <= 0.0f);
}

vacuum
experientia_textus (
    constans ExperientiaVisus* visus,
               constans Artes* artes,
                    character* textus)
{
    sprintf(textus, "Level %d: %d new skill point%s!",
        experientia_gradus(artes), visus->puncta,
        visus->puncta == I ? "" : "s");
}
