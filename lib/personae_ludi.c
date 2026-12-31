/* personae_ludi.c - vide personae_ludi.h */

#include "personae_ludi.h"
#include <string.h>

/* portata: telum vulpis et cuniculae 1.6 attingit, ceterorum manus aut
 * tela 1.0 ad 1.4 */
hic_manens constans PersonaLudi PERSONAE[PERSONAE_LUDI] = {
    { "fox", "Fox tinkerer", "statuae/fox-tinkerer.glb", 0.0f,
      "fox-tinkerer" },
    { "rabbit", "Rabbit seamstress", "statuae/rabbit-seamstress.glb",
      0.0f, "rabbit-seamstress" },
    { "golem", "Stone golem", "statuae/stone-golem.glb", -0.4f,
      "stone-golem" },
    { "raccoon", "Raccoon wizard", "statuae/raccoon-wizard.glb",
      -0.3f, "raccoon-wizard" },
    { "giraffe", "Dragon giraffe", "statuae/dragon-giraffe.glb",
      -0.2f, "dragon-giraffe" },
    { "mushroom", "Mushroom man", "statuae/mushroom.glb", -0.3f,
      "mushroom" },
    { "aviator", "Child aviator", "statuae/child-aviator.glb", -0.6f,
      "child-aviator" },
    /* domi facta (heros_vulpes.h); prior manet dum haec probatur */
    { "vulpes", "New fox", "statuae/fox-remade.glb", 0.0f,
      "fox-remade" },
    { "procyon", "New raccoon", "statuae/raccoon-remade.glb",
      -0.3f, "raccoon-remade" },
    { "fungus", "New mushroom", "statuae/mushroom-remade.glb", -0.3f,
      "mushroom-remade" }
};

constans PersonaLudi*
persona_ludi (
    i32 index)
{
    redde index < PERSONAE_LUDI ? &PERSONAE[index] : NIHIL;
}

i32
personam_ludi_invenire (
    constans character* titulus)
{
    i32 k;

    per (k = ZEPHYRUM; k < PERSONAE_LUDI; k++)
    {
        si (strcmp(PERSONAE[k].titulus, titulus) == ZEPHYRUM)
        {
            redde k;
        }
    }
    redde PERSONAE_LUDI;
}
