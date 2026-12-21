/* genitor_granitum.c - vide genitor_granitum.h */
#include "genitor_granitum.h"
#include "genitor_moles.h"
#include "granitum.h"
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
               f32  color[III];
               s32  materia;

    si (!s)
    {
        redde NIHIL;
    }
    granitum_color_medius(v, color);
    materia = statua_structor_materia(s, color[ZEPHYRUM], color[I],
        color[II], FALSUM);
    si (materia < ZEPHYRUM)
    {
        redde NIHIL;
    }
    genitor_moles_addere(s, materia,
        granitum_unitates(v[PAR_LATITUDO]),
        granitum_unitates(v[PAR_ALTITUDO]),
        granitum_unitates(v[PAR_CRASSITUDO]), 1.0f);
    redde statua_structor_finire(s);
}

constans Genitor*
genitor_granitum (vacuum)
{
    hic_manens constans Genitor GRANITUM = {
        "granitum", "granite (rock body on a block)",
        PARAMETRA_MOLIS, PROPRIA, _gignere, &GRANITUM_FAMILIA,
        "preview block"
    };

    redde &GRANITUM;
}
