/* harena_personae.c - vide harena_personae.h */

#include "harena_personae.h"
#include <string.h>

/* portata: telum vulpis et cuniculae 1.6 attingit, ceterorum manus aut
 * tela 1.0 ad 1.4 */
hic_manens constans HarenaPersona PERSONAE[HARENAE_PERSONAE] = {
    { "fox", "Fox tinkerer", "statuae/fox-tinkerer.glb", 0.0f },
    { "rabbit", "Rabbit seamstress", "statuae/rabbit-seamstress.glb",
      0.0f },
    { "golem", "Stone golem", "statuae/stone-golem.glb", -0.4f },
    { "raccoon", "Raccoon wizard", "statuae/raccoon-wizard.glb",
      -0.3f },
    { "giraffe", "Dragon giraffe", "statuae/dragon-giraffe.glb",
      -0.2f },
    { "mushroom", "Mushroom man", "statuae/mushroom.glb", -0.3f },
    { "aviator", "Child aviator", "statuae/child-aviator.glb", -0.6f }
};

constans HarenaPersona*
harena_persona (
    i32 index)
{
    redde index < HARENAE_PERSONAE ? &PERSONAE[index] : NIHIL;
}

i32
harena_personam_invenire (
    constans character* titulus)
{
    i32 k;

    per (k = ZEPHYRUM; k < HARENAE_PERSONAE; k++)
    {
        si (strcmp(PERSONAE[k].titulus, titulus) == ZEPHYRUM)
        {
            redde k;
        }
    }
    redde HARENAE_PERSONAE;
}
