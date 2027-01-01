/* harena_tactus.c - vide harena_tactus.h */

#include "harena_tactus.h"
#include "tabula_pixelorum.h"
#include <string.h>

#define RUBER      RGBA(CLXX, LX, L, CL)
#define VIRIDIS    RGBA(XLV, CX, LXX, CL)
#define CAERULUS   RGBA(XLV, LXXXV, CL, CL)
#define FULVUS     RGBA(CLXV, CXV, XXX, CL)
#define ATER       RGBA(XX, XXVI, XXXVIII, CXXXV)

/* LOCI sub pollice dextro et in summo */
#define MAGNA      TACTILE_ANCORA_DEXTRA, -118.0f, -102.0f, 46.0f, 0.0f
#define IMA        TACTILE_ANCORA_DEXTRA, -208.0f, -62.0f, 33.0f, 0.0f
#define MEDIA      TACTILE_ANCORA_DEXTRA, -204.0f, -146.0f, 30.0f, 0.0f
#define SUMMA      TACTILE_ANCORA_DEXTRA, -114.0f, -202.0f, 33.0f, 0.0f
#define PARVA      TACTILE_ANCORA_DEXTRA, -176.0f, -218.0f, 20.0f, 0.0f
#define ANGULUS    TACTILE_ANCORA_DEXTRA, -48.0f, 36.0f, 19.0f, 0.0f
#define PILULA(x, latitudo) \
    TACTILE_ANCORA_MEDIA, (x), 26.0f, 14.0f, (latitudo) * 0.5f - 14.0f

/* sedes "Hole" in tabula prima */
#define FAUCIUM_INDEX  IV

hic_manens constans ModeramenTactileBulla LUDI[] = {
    { "Attack", MODERAMEN_BULLA_SINISTRA, FALSUM, MAGNA, RUBER },
    { "Jump", MODERAMEN_BULLA_INFERA, FALSUM, IMA, VIRIDIS },
    { "Dash", MODERAMEN_BULLA_DEXTRA, FALSUM, MEDIA, CAERULUS },
    { "Throw\ndrag aims", MODERAMEN_BULLA_TRAHENS_DEXTER, VERUM, SUMMA,
      FULVUS },
    { "Hole", MODERAMEN_BULLA_BACULUS_SINISTER, FALSUM, PARVA, ATER },
    { "II", MODERAMEN_BULLA_INITIUM, FALSUM, ANGULUS, ATER },
    { "Skills", MODERAMEN_BULLA_BACULUS_DEXTER, FALSUM,
      PILULA(-58.0f, 62.0f), ATER },
    { "Weapon", MODERAMEN_BULLA_UMERUS_DEXTER, FALSUM,
      PILULA(14.0f, 66.0f), ATER },
    { "Character", MODERAMEN_BULLA_SUPERA, FALSUM,
      PILULA(98.0f, 86.0f), ATER }
};

hic_manens constans ModeramenTactileBulla CIRCI[] = {
    { "Drive", MODERAMEN_BULLA_INFERA, FALSUM, MAGNA, VIRIDIS },
    { "Brake", MODERAMEN_BULLA_SINISTRA, FALSUM, IMA, RUBER },
    { "Drift", MODERAMEN_BULLA_DEXTRA, FALSUM, MEDIA, CAERULUS },
    { "II", MODERAMEN_BULLA_INITIUM, FALSUM, ANGULUS, ATER }
};

hic_manens constans ModeramenTactileBulla SERMONIS[] = {
    { "Next", MODERAMEN_BULLA_SINISTRA, FALSUM, MAGNA, VIRIDIS },
    { "Skip", MODERAMEN_BULLA_DEXTRA, FALSUM, MEDIA, ATER },
    { "II", MODERAMEN_BULLA_INITIUM, FALSUM, ANGULUS, ATER }
};

/* digitus tabellam tegere non debet: omnia parva, in marginibus */
hic_manens constans ModeramenTactileBulla ARBORIS[] = {
    { "Choose", MODERAMEN_BULLA_INFERA, FALSUM, TACTILE_ANCORA_DEXTRA,
      -66.0f, -84.0f, 36.0f, 0.0f, VIRIDIS },
    { "Back", MODERAMEN_BULLA_DEXTRA, FALSUM, TACTILE_ANCORA_DEXTRA,
      -66.0f, -166.0f, 28.0f, 0.0f, CAERULUS },
    { "Reset", MODERAMEN_BULLA_SUPERA, FALSUM, TACTILE_ANCORA_DEXTRA,
      -66.0f, -234.0f, 26.0f, 0.0f, ATER },
    { "Page >", MODERAMEN_BULLA_UMERUS_DEXTER, FALSUM,
      TACTILE_ANCORA_DEXTRA, -66.0f, 90.0f, 14.0f, 16.0f, ATER },
    { "< Page", MODERAMEN_BULLA_UMERUS_SINISTER, FALSUM,
      TACTILE_ANCORA_SINISTRA, 66.0f, 90.0f, 14.0f, 16.0f, ATER }
};

hic_manens constans ModeramenTactileBulla PAUSAE[] = {
    { "Play on", MODERAMEN_BULLA_INITIUM, FALSUM, MAGNA, VIRIDIS },
    { "Skills", MODERAMEN_BULLA_SINISTRA, FALSUM, SUMMA, CAERULUS },
    { "Character", MODERAMEN_BULLA_SUPERA, FALSUM,
      PILULA(-100.0f, 86.0f), ATER },
    { "Numbers", MODERAMEN_BULLA_SELECTIO, FALSUM,
      PILULA(0.0f, 76.0f), ATER },
    { "New run", HARENA_TACTUS_ITERUM, FALSUM,
      PILULA(96.0f, 76.0f), RUBER }
};

hic_manens constans ModeramenTactileBulla TABELLAE[] = {
    { "Back", MODERAMEN_BULLA_SELECTIO, FALSUM, TACTILE_ANCORA_DEXTRA,
      -66.0f, -84.0f, 36.0f, 0.0f, VIRIDIS },
    { "Reset", MODERAMEN_BULLA_SUPERA, FALSUM, TACTILE_ANCORA_DEXTRA,
      -66.0f, -234.0f, 26.0f, 0.0f, ATER },
    { "Next part", MODERAMEN_BULLA_DEXTRA, FALSUM,
      TACTILE_ANCORA_DEXTRA, -66.0f, -166.0f, 14.0f, 30.0f, ATER }
};

#define NUMERUS(tabula)  ((i32)(magnitudo(tabula) \
    / magnitudo((tabula)[ZEPHYRUM])))

hic_manens constans structura {
    constans character* clavis;
    constans character* digitus;
} TEXTUS[] = {
    /* breves: inter baculum et bullas litterae XXXII stant */
    { "Find the key, open the gate, go down the stairs",
      "Key, then gate, then stairs" },
    { "Run and jump to the stairs on the far right",
      "Jump to the stairs, far right" },
    { "A fall costs a heart. Lanterns bring you back.",
      "A fall costs a heart" },
    { "Jump the rocks, hold down to duck, dodge the wagons",
      "Jump rocks, pull down to duck" },
    { "Broken tracks ahead: stay on the ones that go on",
      "Broken tracks ahead" },
    { "Pick your way: more acorns, more trouble",
      "More acorns, more trouble" },
    { "The longer you hold, the higher you jump",
      "Hold Jump to jump higher" },
    { "Cross the battlefield to the crystal",
      "Cross over to the crystal" },
    { "Walk up to a dark tower to wake it",
      "Walk to a dark tower: it wakes" },
    { "Swallow small things first to grow",
      "Swallow small things first" },
    { "Bring the crow the three things on its rug",
      "Bring the crow the three things" },
    { "Take: J   Squeak: Space   Move: arrows, WASD",
      "Attack takes, Jump squeaks" },
    { "Dash in the air to reach further: K or gamepad B",
      "Dash in the air to reach further" },
    { "A or Space drives   X or J brakes", "Steer with your left thumb" },
    { "Hold B, K or a trigger in a turn: drift, let go: boost",
      "Hold Drift in turns, then let go" },
    { "J or A next  K or B skip", "" },
    { "Left or right, then A or Space", "Left or right, then Jump" },
    { "Hold F or Y: give back all on this page",
      "Hold Reset: give back all on this page" },
    { "Jump: take what your points allow   F, Y: save here",
      "Choose: take what you can   Reset: save here" },
    { "Jump: use this build   F or Y: save yours here",
      "Choose: use this build   Reset: save yours" },
    { "Jump: take it", "Tap a skill, then Choose" },
    { "Jump: give it back", "Choose: give it back" },
    { "LB", "" },
    { "RB", "" },
    { "B: close", "" },
    { "Press the right stick, or T, to use it", "Tap Skills to use it" },
    { "P goes on   R starts again   Tab numbers   Q quits",
      "New run starts again from floor 1" },
    { "Character: 1 to 7, or F for the next one", "" },
    { "Acorn or bow: mouse, or L for the nearest enemy",
      "Tap Throw: nearest enemy" },
    { "Gamepad: right stick, right trigger; LB RB: weapon",
      "Hold Throw and drag: aim it yourself" },
    { "Skill tree: T, or press the right stick", "" },
    { "Become a hole: H, or press the left stick",
      "Tap Hole to become a hole" },
    { "Player 2: press Start on another gamepad", "" },
    { "Move: arrows, WASD   Strike: J   Jump: Space",
      "Drag on the left to move" },
    { "Dash: K   Stomp: strike in the air   Numbers: Tab",
      "Stomp: attack in the air" },
    { "Shoot: mouse or L   Bow: E   Skill tree: T", "" },
    { "Up Down   Left Right change   O default   Tab plays",
      "Left thumb: up and down, left and right change" }
};

constans ModeramenTactileBulla*
harena_tactus_bullae (
    HarenaTactusModus  modus,
                  i32* numerus)
{
    commutatio (modus)
    {
        casus HARENA_TACTUS_CIRCUS:
            *numerus = NUMERUS(CIRCI);
            redde CIRCI;
        casus HARENA_TACTUS_SERMO:
            *numerus = NUMERUS(SERMONIS);
            redde SERMONIS;
        casus HARENA_TACTUS_ARBOR:
            *numerus = NUMERUS(ARBORIS);
            redde ARBORIS;
        casus HARENA_TACTUS_PAUSA:
            *numerus = NUMERUS(PAUSAE);
            redde PAUSAE;
        casus HARENA_TACTUS_TABELLA:
            *numerus = NUMERUS(TABELLAE);
            redde TABELLAE;
        casus HARENA_TACTUS_LUDUS:
        casus HARENA_TACTUS_MODI:
        ordinarius:
            *numerus = NUMERUS(LUDI);
            redde LUDI;
    }
}

i32
harena_tactus_latentes (
    HarenaTactusModus modus,
                  b32 fauces)
{
    si (modus == HARENA_TACTUS_ARBOR)
    {
        redde MODERAMEN_TACTILE_BACULUS_LATET;     /* artes tegeret */
    }
    redde modus == HARENA_TACTUS_LUDUS && !fauces
        ? (i32)I << FAUCIUM_INDEX : ZEPHYRUM;
}

constans character*
harena_tactus_textus (
    constans character* textus)
{
    i32 k;

    per (k = ZEPHYRUM; k < NUMERUS(TEXTUS); k++)
    {
        si (strcmp(textus, TEXTUS[k].clavis) == ZEPHYRUM)
        {
            redde TEXTUS[k].digitus;
        }
    }
    redde textus;
}

constans character*
harena_tactus_monitum (
    i32 k)
{
    redde k < NUMERUS(TEXTUS) ? TEXTUS[k].clavis : NIHIL;
}
