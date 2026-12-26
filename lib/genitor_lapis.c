/* genitor_lapis.c - vide genitor_lapis.h */
#include "genitor_lapis.h"
#include "genitor_moles.h"
#include "statua_structor.h"
#include "textura_genita.h"
#include <string.h>

/* parametra texturae primum, EODEM ORDINE quo textura_genita ea
 * numerat; deinde forma */
#define PAR_ALTITUDO    (TEXTURA_GENITA_PARAMETRA)
#define PAR_LATITUDO    (TEXTURA_GENITA_PARAMETRA + I)
#define PAR_CRASSITUDO  (TEXTURA_GENITA_PARAMETRA + II)
#define PAR_TEGULA      (TEXTURA_GENITA_PARAMETRA + III)
#define PAR_EMINENTIA     (TEXTURA_GENITA_PARAMETRA + IV)
#define PARAMETRA       (TEXTURA_GENITA_PARAMETRA + V)

hic_manens constans GenitorParametrum PARAMETRA_LAPIDIS[PARAMETRA] = {
    { "scala", "size of the pieces (0 large .. 1 small)",
        0.0f, 1.0f, 0.35f, 0.05f },
    { "asperitas", "depth of the relief", 0.0f, 1.0f, 0.6f, 0.05f },
    { "rimae", "cracks between the pieces", 0.0f, 1.0f, 0.6f, 0.05f },
    { "strata", "horizontal layering", 0.0f, 1.0f, 0.2f, 0.05f },
    { "granum", "fine grain", 0.0f, 1.0f, 0.5f, 0.05f },
    { "claritas", "brightness (0 dark .. 1 light)",
        0.0f, 1.0f, 0.5f, 0.05f },
    { "calor", "tint (0 cool grey .. 1 warm sand)",
        0.0f, 1.0f, 0.35f, 0.05f },
    { "maculae", "lichen patches", 0.0f, 1.0f, 0.15f, 0.05f },
    { "nitor", "polish of the raised parts",
        0.0f, 1.0f, 0.2f, 0.05f },
    { "altitudo", "height of the block", 0.5f, 24.0f, 3.0f, 0.5f },
    { "latitudo", "width of the block", 0.5f, 32.0f, 3.5f, 0.5f },
    { "crassitudo", "depth of the block", 0.5f, 16.0f, 2.5f, 0.5f },
    { "tegula", "world units covered by one texture tile",
        1.0f, 12.0f, 4.0f, 0.5f },
    { "eminentia", "strength of the relief map (0 flat)",
        0.0f, 3.0f, 1.0f, 0.25f }
};

interior Statua*
_gignere (
    constans GenitorPetitio* petitio,
                    Piscina* piscina)
{
            constans f32* v = petitio->valores;
          StatuaStructor* s = statua_structor_creare(piscina);
    TexturaGenitaPetitio  textura;
           TexturaGenita  t;
                     s32  materia;
                     i32  k;

    si (!s)
    {
        redde NIHIL;
    }
    textura_genita_ordinaria(TEXTURA_GENITA_LAPIS, &textura);
    textura.semen = petitio->semen;
    per (k = ZEPHYRUM; k < TEXTURA_GENITA_PARAMETRA; k++)
    {
        textura.valores[k] = v[k];
    }
    si (!textura_genita_generare(&textura, piscina, &t))
    {
        redde NIHIL;
    }
    materia = statua_structor_materia_texturae(s, &t.color);
    si (   materia < ZEPHYRUM
        || !statua_structor_tabulam_normalium(s, materia, &t.normales,
            v[PAR_EMINENTIA])
        || !statua_structor_tabulam_physicam(s, materia, &t.physica,
            1.0f))
    {
        redde NIHIL;
    }
    genitor_moles_addere(s, materia, v[PAR_LATITUDO], v[PAR_ALTITUDO],
        v[PAR_CRASSITUDO], v[PAR_TEGULA]);
    redde statua_structor_finire(s);
}

constans Genitor*
genitor_lapis (vacuum)
{
    hic_manens constans Genitor LAPIS = {
        "lapis", "stone (generated material on a block)",
        PARAMETRA_LAPIDIS, PARAMETRA, _gignere, NIHIL, NIHIL,
        FALSUM
    };

    redde &LAPIS;
}
