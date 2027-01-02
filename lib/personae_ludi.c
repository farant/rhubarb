/* personae_ludi.c - vide personae_ludi.h */

#include "personae_ludi.h"
#include <string.h>

/* portata: telum vulpis et cuniculae 1.6 attingit, ceterorum manus aut
 * tela 1.0 ad 1.4. Vulpes, cunicula, procyon, fungus, suricata,
 * salamandra, alopex, draco, unicornis domi facti sunt
 * (heros_plagula.h) */
hic_manens constans PersonaLudi PERSONAE[PERSONAE_LUDI] = {
    { "fox", "Fox tinkerer", "statuae/fox-remade.glb", 0.0f,
      "fox-remade" },
    { "rabbit", "Rabbit seamstress", "statuae/rabbit-remade.glb",
      0.0f, "rabbit-remade" },
    { "golem", "Stone golem", "statuae/stone-golem.glb", -0.4f,
      "stone-golem" },
    { "raccoon", "Raccoon wizard", "statuae/raccoon-remade.glb",
      -0.3f, "raccoon-remade" },
    { "giraffe", "Dragon giraffe", "statuae/dragon-giraffe.glb",
      -0.2f, "dragon-giraffe" },
    { "mushroom", "Mushroom man", "statuae/mushroom-remade.glb", -0.3f,
      "mushroom-remade" },
    { "aviator", "Child aviator", "statuae/child-aviator.glb", -0.6f,
      "child-aviator" },
    { "meerkat", "Meerkat lookout", "statuae/meerkat.glb", 0.0f,
      "meerkat" },
    { "salamander", "Salamander smith", "statuae/salamander.glb", 0.0f,
      "salamander" },
    { "arctic-fox", "Arctic fox", "statuae/arctic_fox.glb", 0.0f,
      "arctic_fox" },
    { "dragon-wizard", "Dragon wizard", "statuae/dragon_wizard.glb",
      0.0f, "dragon_wizard" },
    { "unicorn", "Unicorn", "statuae/unicorn.glb", 0.0f, "unicorn" }
};

nomen structura {
    constans character* prior;
    constans character* titulus;
} TitulusPrior;

/* tituli quibus figurae nostrae ante successionem servatae sunt */
hic_manens constans TitulusPrior PRIORES[III] = {
    { "vulpes", "fox" },
    { "procyon", "raccoon" },
    { "fungus", "mushroom" }
};

hic_manens constans character* constans NOMINA[PERSONARUM_NOMINA] = {
    "Hazel", "Juniper", "Bramble", "Clover", "Pip", "Moss", "Willow",
    "Barnaby", "Poppy", "Fergus", "Nettle", "Otis", "Marigold", "Rowan",
    "Thistle", "Basil", "Maple", "Finn", "Clementine", "Bertram",
    "Fern", "Humphrey", "Sorrel", "Tilly", "Gus", "Primrose", "Wren",
    "Oakley", "Biscuit", "Felix", "Daisy", "Bartholomew", "Flow",
    "Turnip", "Rutabaga", "Crumbles", "Freckles", "Hockey", "Nubs"
};

constans character*
nomen_personae (
    i32 index)
{
    redde index < PERSONARUM_NOMINA ? NOMINA[index] : NIHIL;
}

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

    per (k = ZEPHYRUM; k < III; k++)
    {
        si (strcmp(PRIORES[k].prior, titulus) == ZEPHYRUM)
        {
            titulus = PRIORES[k].titulus;
            frange;
        }
    }
    per (k = ZEPHYRUM; k < PERSONAE_LUDI; k++)
    {
        si (strcmp(PERSONAE[k].titulus, titulus) == ZEPHYRUM)
        {
            redde k;
        }
    }
    redde PERSONAE_LUDI;
}
