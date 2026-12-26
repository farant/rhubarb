/* genitor_granitum.c - vide genitor_granitum.h */
#include "genitor_granitum.h"
#include "genitor_moles.h"
#include "granitum.h"
#include "granitum_superficies.h"
#include "statua_structor.h"

#define PAR_ALTITUDO    (GRANITUM_PARAMETRA)
#define PAR_LATITUDO    (GRANITUM_PARAMETRA + I)
#define PAR_CRASSITUDO  (GRANITUM_PARAMETRA + II)
#define PROPRIA         III

hic_manens constans GenitorParametrum PARAMETRA_MOLIS[PROPRIA] = {
    { "altitudo", "block height (ft)", 1.0f, 48.0f, 8.0f, 1.0f },
    { "latitudo", "block width (ft)", 1.0f, 64.0f, 10.0f, 1.0f },
    { "crassitudo", "block depth (ft)", 1.0f, 32.0f, 6.0f, 1.0f }
};

interior Statua*
_gignere (
    constans GenitorPetitio* petitio,
                    Piscina* piscina)
{
                  constans f32* v = petitio->valores;
                StatuaStructor* s = statua_structor_creare(piscina);
    GranitumSuperficiesPetitio  superficies;
                 TexturaGenita  t;
                           s32  materia;

    si (!s)
    {
        redde NIHIL;
    }
    /* parametra familiae prima in serie sunt: v ipsa copia est */
    granitum_superficies_ordinaria(v, &superficies);
    superficies.semen = petitio->semen;
    si (!granitum_superficies_generare(&superficies, piscina, &t))
    {
        redde NIHIL;
    }
    materia = statua_structor_materia_texturae(s, &t.color);
    si (   materia < ZEPHYRUM
        || !statua_structor_tabulam_normalium(s, materia, &t.normales,
            1.0f)
        || !statua_structor_tabulam_physicam(s, materia, &t.physica,
            1.0f))
    {
        redde NIHIL;
    }
    /* tegula in unitatibus mundi: pollices per XII in pedes */
    genitor_moles_addere(s, materia,
        granitum_unitates(v[PAR_LATITUDO]),
        granitum_unitates(v[PAR_ALTITUDO]),
        granitum_unitates(v[PAR_CRASSITUDO]),
        granitum_unitates(superficies.tegula / 12.0f));
    redde statua_structor_finire(s);
}

constans Genitor*
genitor_granitum (vacuum)
{
    hic_manens constans Genitor GRANITUM = {
        "granitum", "granite (rock surface on a block)",
        PARAMETRA_MOLIS, PROPRIA, _gignere, &GRANITUM_FAMILIA,
        "preview block", FALSUM
    };

    redde &GRANITUM;
}
