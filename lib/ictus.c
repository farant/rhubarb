/* ictus.c - vide ictus.h */

#include "ictus.h"

hic_manens constans structura {
    constans character* titulus;
    constans character* descriptio;
} MODI[ICTUS_MODI] = {
    { "Long swing", "Long swing: a bigger swing that reaches further" },
    { "Wide swing", "Wide swing: hits enemies beside you too" },
    { "One more", "One more: a fourth hit in your combo" },
    { "Uppercut", "Uppercut: the last hit throws them up in the air" },
    { "Frost", "Frost: your hits chill, then freeze" },
    { "Fire", "Fire: your hits set enemies alight" },
    { "Electric", "Electric: your hits build up a lightning strike" },
    { "Flying blade",
        "Flying blade: the last hit sends a blade flying" },
    { "Full circle",
        "Full circle: the last hit goes all the way round" },
    { "Flurry", "Flurry: two more hits, six in a combo" },
    { "Big slam",
        "Big slam: your jump slam shakes a much bigger ring" },
    { "Ice patch", "Ice patch: the last hit covers the floor in ice" },
    { "Fire line",
        "Fire line: the last hit sends fire along the floor" },
    { "Lightning finish",
        "Lightning finish: the last hit calls down lightning" },
    { "Blade storm", "Blade storm: every single hit sends a blade" },
    { "Whirlwind", "Whirlwind: spin on, and pull everyone in" },
    { "Endless combo", "Endless combo: it never has to stop" },
    { "Quake", "Quake: the last hit slams the ground as well" },
    { "Frost ring", "Frost ring: the last hit freezes all around you" },
    { "Blazing dash", "Blazing dash: your dodge leaves fire behind" },
    { "Thunder slam", "Thunder slam: a slam strikes everyone near it" }
};

constans character*
ictus_modi_titulus (
    IctusModus modus)
{
    redde (i32)modus < ICTUS_MODI ? MODI[modus].titulus : "";
}

constans character*
ictus_modi_descriptio (
    IctusModus modus)
{
    redde (i32)modus < ICTUS_MODI ? MODI[modus].descriptio : "";
}
