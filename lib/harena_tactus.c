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
#define IACTUS_INDEX   III
/* sedes "Characters" in tabula pausae */
#define ABITUS_INDEX   V
/* in antro "Picture" ibi stat ubi "Figure" in harena */
#define PICTURAE_INDEX VIII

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
    { "Figure", MODERAMEN_BULLA_SUPERA, FALSUM,
      PILULA(88.0f, 66.0f), ATER }
};

/* antrum ambulatoris: "Picture" pro "Figure" */
hic_manens constans ModeramenTactileBulla ANTRI[] = {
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
    { "Picture", HARENA_TACTUS_PICTURA, FALSUM,
      PILULA(90.0f, 70.0f), ATER }
};

/* eadem bulla quae salit foras ducit: ambulator_hypogeum.c */
hic_manens constans ModeramenTactileBulla EXITUS[] = {
    { "Attack", MODERAMEN_BULLA_SINISTRA, FALSUM, MAGNA, RUBER },
    { "Leave", MODERAMEN_BULLA_INFERA, FALSUM, IMA, FULVUS },
    { "Dash", MODERAMEN_BULLA_DEXTRA, FALSUM, MEDIA, CAERULUS },
    { "Throw\ndrag aims", MODERAMEN_BULLA_TRAHENS_DEXTER, VERUM, SUMMA,
      FULVUS },
    { "Hole", MODERAMEN_BULLA_BACULUS_SINISTER, FALSUM, PARVA, ATER },
    { "II", MODERAMEN_BULLA_INITIUM, FALSUM, ANGULUS, ATER },
    { "Skills", MODERAMEN_BULLA_BACULUS_DEXTER, FALSUM,
      PILULA(-58.0f, 62.0f), ATER },
    { "Weapon", MODERAMEN_BULLA_UMERUS_DEXTER, FALSUM,
      PILULA(14.0f, 66.0f), ATER },
    { "Picture", HARENA_TACTUS_PICTURA, FALSUM,
      PILULA(90.0f, 70.0f), ATER }
};

hic_manens constans ModeramenTactileBulla CIRCI[] = {
    { "Drive", MODERAMEN_BULLA_INFERA, FALSUM, MAGNA, VIRIDIS },
    { "Brake", MODERAMEN_BULLA_SINISTRA, FALSUM, IMA, RUBER },
    { "Drift", MODERAMEN_BULLA_DEXTRA, FALSUM, MEDIA, CAERULUS },
    { "II", MODERAMEN_BULLA_INITIUM, FALSUM, ANGULUS, ATER }
};

/* bullae quae manent sedem suam servant: pollex eas meminit */
hic_manens constans ModeramenTactileBulla SALTUS[] = {
    { "Jump", MODERAMEN_BULLA_INFERA, FALSUM, IMA, VIRIDIS },
    { "Dash", MODERAMEN_BULLA_DEXTRA, FALSUM, MEDIA, CAERULUS },
    { "II", MODERAMEN_BULLA_INITIUM, FALSUM, ANGULUS, ATER }
};

hic_manens constans ModeramenTactileBulla VIAE[] = {
    { "Jump", MODERAMEN_BULLA_INFERA, FALSUM, IMA, VIRIDIS },
    { "II", MODERAMEN_BULLA_INITIUM, FALSUM, ANGULUS, ATER }
};

hic_manens constans ModeramenTactileBulla FORAMINIS[] = {
    { "II", MODERAMEN_BULLA_INITIUM, FALSUM, ANGULUS, ATER }
};

/* "Sing" tenetur: baculus interea vocem ducit */
hic_manens constans ModeramenTactileBulla FURTI[] = {
    { "Grab", MODERAMEN_BULLA_SINISTRA, FALSUM, MAGNA, RUBER },
    { "Squeak", MODERAMEN_BULLA_INFERA, FALSUM, IMA, VIRIDIS },
    { "Sing", MODERAMEN_BULLA_DEXTRA, FALSUM, MEDIA, CAERULUS },
    { "II", MODERAMEN_BULLA_INITIUM, FALSUM, ANGULUS, ATER }
};

hic_manens constans ModeramenTactileBulla MACHINAE[] = {
    { "Turn on", MODERAMEN_BULLA_SINISTRA, FALSUM, MAGNA, FULVUS },
    { "Squeak", MODERAMEN_BULLA_INFERA, FALSUM, IMA, VIRIDIS },
    { "Sing", MODERAMEN_BULLA_DEXTRA, FALSUM, MEDIA, CAERULUS },
    { "II", MODERAMEN_BULLA_INITIUM, FALSUM, ANGULUS, ATER }
};

/* onus trahens non cantat */
hic_manens constans ModeramenTactileBulla ONERIS[] = {
    { "Let go", MODERAMEN_BULLA_SINISTRA, FALSUM, MAGNA, RUBER },
    { "Squeak", MODERAMEN_BULLA_INFERA, FALSUM, IMA, VIRIDIS },
    { "II", MODERAMEN_BULLA_INITIUM, FALSUM, ANGULUS, ATER }
};

hic_manens constans ModeramenTactileBulla ELECTIONIS[] = {
    { "II", MODERAMEN_BULLA_INITIUM, FALSUM, ANGULUS, ATER }
};

hic_manens constans ModeramenTactileBulla CASUS[] = {
    { "Try again", MODERAMEN_BULLA_SINISTRA, FALSUM, MAGNA, VIRIDIS },
    { "II", MODERAMEN_BULLA_INITIUM, FALSUM, ANGULUS, ATER }
};

/* capsa sermonis medium tenet: bullae in margine */
hic_manens constans ModeramenTactileBulla SERMONIS[] = {
    { "Next", MODERAMEN_BULLA_SINISTRA, FALSUM, TACTILE_ANCORA_DEXTRA,
      -46.0f, -84.0f, 36.0f, 0.0f, VIRIDIS },
    { "Skip", MODERAMEN_BULLA_DEXTRA, FALSUM, TACTILE_ANCORA_DEXTRA,
      -46.0f, -166.0f, 28.0f, 0.0f, ATER },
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
    { "Figure", MODERAMEN_BULLA_SUPERA, FALSUM,
      PILULA(-90.0f, 66.0f), ATER },
    { "Numbers", MODERAMEN_BULLA_SELECTIO, FALSUM,
      PILULA(0.0f, 76.0f), ATER },
    { "New run", HARENA_TACTUS_ITERUM, FALSUM,
      PILULA(96.0f, 76.0f), RUBER },
    { "Characters", HARENA_TACTUS_ABITUS, FALSUM,
      PILULA(-184.0f, 94.0f), ATER }
};

hic_manens constans ModeramenTactileBulla PAUSAE_ANTRI[] = {
    { "Play on", MODERAMEN_BULLA_INITIUM, FALSUM, MAGNA, VIRIDIS },
    { "Skills", MODERAMEN_BULLA_SINISTRA, FALSUM, SUMMA, CAERULUS },
    { "Leave", MODERAMEN_BULLA_SELECTIO, FALSUM,
      PILULA(0.0f, 76.0f), RUBER }
};

/* neutra ibi stat ubi "New run": ictus geminus nihil delet */
hic_manens constans ModeramenTactileBulla CERTI[] = {
    { "Keep run", MODERAMEN_BULLA_DEXTRA, FALSUM, MAGNA, VIRIDIS },
    { "New run", HARENA_TACTUS_ITERUM, FALSUM, SUMMA, RUBER }
};

hic_manens constans ModeramenTactileBulla TABELLAE[] = {
    { "Back", MODERAMEN_BULLA_SELECTIO, FALSUM, TACTILE_ANCORA_DEXTRA,
      -66.0f, -84.0f, 36.0f, 0.0f, VIRIDIS },
    { "Reset", MODERAMEN_BULLA_SUPERA, FALSUM, TACTILE_ANCORA_DEXTRA,
      -66.0f, -234.0f, 26.0f, 0.0f, ATER },
    { "Next part", MODERAMEN_BULLA_DEXTRA, FALSUM,
      TACTILE_ANCORA_DEXTRA, -66.0f, -166.0f, 14.0f, 30.0f, ATER }
};

/* sub figura, a sinistra tabellae personarum. Bulla quae nihil mutat ibi
 * stat ubi "Remove": ictus geminus nihil tollit */
#define PRIMARIA   TACTILE_ANCORA_MEDIA, -105.0f, -38.0f, 22.0f, 40.0f
#define ALTERA     TACTILE_ANCORA_MEDIA, -232.0f, -38.0f, 18.0f, 28.0f

hic_manens constans ModeramenTactileBulla PERSONARUM[] = {
    { "Play", MODERAMEN_BULLA_INFERA, FALSUM, PRIMARIA, VIRIDIS },
    { "Remove", MODERAMEN_BULLA_SINISTRA, FALSUM, ALTERA, ATER }
};

hic_manens constans ModeramenTactileBulla NOVAE[] = {
    { "Create", MODERAMEN_BULLA_INFERA, FALSUM, PRIMARIA, VIRIDIS }
};

hic_manens constans ModeramenTactileBulla CREATIONIS[] = {
    { "Start", MODERAMEN_BULLA_INFERA, FALSUM, PRIMARIA, VIRIDIS },
    { "Back", MODERAMEN_BULLA_DEXTRA, FALSUM, ALTERA, CAERULUS }
};

hic_manens constans ModeramenTactileBulla SEPONENDAE[] = {
    { "Remove", MODERAMEN_BULLA_INFERA, FALSUM, PRIMARIA, RUBER },
    { "Keep", MODERAMEN_BULLA_DEXTRA, FALSUM, ALTERA, VIRIDIS }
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
      "Hold Sing: they come to listen" },
    { "Take or let go: strike   Squeak: jump   Sing: hold dash",
      "Hold Sing: they come to listen" },
    { "Strike to try again", "" },
    { "Dash in the air to reach further: K or gamepad B",
      "Dash in the air to reach further" },
    { "A or Space drives   X or J brakes", "Steer with your left thumb" },
    { "Hold B, K or a trigger in a turn: drift, let go: boost",
      "Hold Drift in turns, then let go" },
    { "J or A next  K or B skip", "" },
    { "Left or right, then A or Space", "Tap the one you want" },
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
      "Left thumb: up and down, left and right change" },
    /* ambulator_hypogeum.c */
    { "P goes on   Q climbs back out of the cave",
      "Leave takes you back outside" },
    { "Gamepad: Start goes on, View climbs out",
      "Your next visit starts on floor 1" },
    { "Acorn or bow: E, or LB and RB", "Weapon at the top: acorn or bow" },
    { "Press A to leave the dungeon", "Tap Leave to go outside" },
    { "Press E to leave the dungeon", "Tap Leave to go outside" },
    { "WASD move  J strike  Space jump  K dash",
      "Drag on the left to move" },
    { "L throws an acorn, T skills, P pauses or leaves",
      "II pauses, or leaves the cave" }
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
        casus HARENA_TACTUS_SALTUS:
            *numerus = NUMERUS(SALTUS);
            redde SALTUS;
        casus HARENA_TACTUS_VIA:
            *numerus = NUMERUS(VIAE);
            redde VIAE;
        casus HARENA_TACTUS_FORAMEN:
            *numerus = NUMERUS(FORAMINIS);
            redde FORAMINIS;
        casus HARENA_TACTUS_FURTUM:
            *numerus = NUMERUS(FURTI);
            redde FURTI;
        casus HARENA_TACTUS_MACHINA:
            *numerus = NUMERUS(MACHINAE);
            redde MACHINAE;
        casus HARENA_TACTUS_ONUS:
            *numerus = NUMERUS(ONERIS);
            redde ONERIS;
        casus HARENA_TACTUS_ELECTIO:
            *numerus = NUMERUS(ELECTIONIS);
            redde ELECTIONIS;
        casus HARENA_TACTUS_CASUS:
            *numerus = NUMERUS(CASUS);
            redde CASUS;
        casus HARENA_TACTUS_SERMO:
            *numerus = NUMERUS(SERMONIS);
            redde SERMONIS;
        casus HARENA_TACTUS_ARBOR:
            *numerus = NUMERUS(ARBORIS);
            redde ARBORIS;
        casus HARENA_TACTUS_PAUSA:
            *numerus = NUMERUS(PAUSAE);
            redde PAUSAE;
        casus HARENA_TACTUS_ANTRUM:
            *numerus = NUMERUS(ANTRI);
            redde ANTRI;
        casus HARENA_TACTUS_EXITUS:
            *numerus = NUMERUS(EXITUS);
            redde EXITUS;
        casus HARENA_TACTUS_PAUSA_ANTRI:
            *numerus = NUMERUS(PAUSAE_ANTRI);
            redde PAUSAE_ANTRI;
        casus HARENA_TACTUS_CERTUS:
            *numerus = NUMERUS(CERTI);
            redde CERTI;
        casus HARENA_TACTUS_TABELLA:
            *numerus = NUMERUS(TABELLAE);
            redde TABELLAE;
        casus HARENA_TACTUS_PERSONAE:
            *numerus = NUMERUS(PERSONARUM);
            redde PERSONARUM;
        casus HARENA_TACTUS_PERSONA_NOVA:
            *numerus = NUMERUS(NOVAE);
            redde NOVAE;
        casus HARENA_TACTUS_CREATIO:
            *numerus = NUMERUS(CREATIONIS);
            redde CREATIONIS;
        casus HARENA_TACTUS_CREATIO_PRIMA:
            *numerus = I;
            redde CREATIONIS;
        casus HARENA_TACTUS_SEPONENDA:
            *numerus = NUMERUS(SEPONENDAE);
            redde SEPONENDAE;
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
                  b32 iacit,
                  b32 fauces,
                  b32 personae,
                  b32 pictura)
{
    si (   modus == HARENA_TACTUS_ARBOR || modus == HARENA_TACTUS_SERMO
        || modus == HARENA_TACTUS_ELECTIO
        || modus >= HARENA_TACTUS_PERSONAE)
    {
        redde MODERAMEN_TACTILE_BACULUS_LATET;     /* artes tegeret */
    }
    si (modus == HARENA_TACTUS_PAUSA)
    {
        redde personae ? ZEPHYRUM : (i32)I << ABITUS_INDEX;
    }
    si (   modus != HARENA_TACTUS_LUDUS && modus != HARENA_TACTUS_ANTRUM
        && modus != HARENA_TACTUS_EXITUS)
    {
        redde ZEPHYRUM;
    }
    redde (iacit ? ZEPHYRUM : (i32)I << IACTUS_INDEX)
        | (iacit && fauces ? ZEPHYRUM : (i32)I << FAUCIUM_INDEX)
        | (modus == HARENA_TACTUS_LUDUS || pictura ? ZEPHYRUM
            : (i32)I << PICTURAE_INDEX);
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
