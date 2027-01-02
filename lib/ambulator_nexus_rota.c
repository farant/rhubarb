/* ambulator_nexus_rota.c - vide ambulator_nexus_rota.h */

#include "ambulator_nexus_rota.h"
#include "ambulator_cursus.h"
#include "ambulator_nexus_castra.h"
#include "ambulator_nexus_charta.h"
#include "ambulator_nexus_persona.h"
#include <string.h>

/* FALSUM: castra in rota non offeruntur, cetera manent */
#define CASTRA_IN_ROTA  VERUM

hic_manens constans character* constans ICON_CASTRORUM[XVI] = {
    ".......#........",
    "......##........",
    "......###.......",
    ".....####.#.....",
    "....#####.##....",
    "....##o######...",
    "...##ooo##o##...",
    "...##ooo#oo##...",
    "...##oooooo##...",
    "....##oooo##....",
    ".....######.....",
    "..##........##..",
    "...####..####...",
    ".....######.....",
    "...####..####...",
    "..##........##.."
};

hic_manens constans character* constans ICON_CHARTAE[XVI] = {
    "................",
    ".###........###.",
    ".#..###..###..#.",
    ".#...o.##..o..#.",
    ".#...o..#.....#.",
    ".#..o...#..o..#.",
    ".#......#.....#.",
    ".#.oo...#.o...#.",
    ".#...o..#.....#.",
    ".#......#.#.#.#.",
    ".#..o...#..#..#.",
    ".#...o..#.#.#.#.",
    ".#..###..###..#.",
    ".###........###.",
    "................",
    "................"
};

hic_manens constans character* constans ICON_ALIGERI[XVI] = {
    "................",
    "................",
    "...##########...",
    "...##########...",
    ".....o....o.....",
    ".....o....o....#",
    "##...o.oo.o....#",
    "###..o####o....#",
    "###############.",
    "###############.",
    "##..##########.#",
    "......oooo.....#",
    ".....##..##....#",
    ".....##..##.....",
    "................",
    "................"
};

hic_manens constans character* constans ICON_TORMENTI[XVI] = {
    "................",
    "...........##...",
    "..........####..",
    ".........#####..",
    ".......######...",
    "......#####.....",
    "....######......",
    "...######.......",
    "..######........",
    "..#####.........",
    "...##.####......",
    ".....##oo##.....",
    "....##o##o##....",
    "....##o##o##....",
    ".....##oo##.....",
    "......####......"
};

hic_manens constans character* constans ICON_UNDAE[XVI] = {
    "................",
    "......#####.....",
    "....#########...",
    "...####...####..",
    "..####......##..",
    "..###........#..",
    ".####...........",
    ".####...........",
    ".#####..........",
    ".######.........",
    ".########.....##",
    "################",
    "################",
    "oooooooooooooooo",
    "................",
    "................"
};

hic_manens constans character* constans ICON_ARTIUM[XVI] = {
    "......####......",
    "......####......",
    "......####......",
    ".......##.......",
    ".......##.......",
    "...##########...",
    "...##..##..##...",
    ".####..##..####.",
    ".####.####.####.",
    ".####.####.####.",
    "...o..####..o...",
    "...o........o...",
    ".oooo......oooo.",
    ".oooo......oooo.",
    ".oooo......oooo.",
    "................"
};

hic_manens constans character* constans ICON_INDICIS[XVI] = {
    "................",
    ".##############.",
    ".##############.",
    ".#............#.",
    ".#.oo.#######.#.",
    ".#.oo.........#.",
    ".#............#.",
    ".#.oo.#######.#.",
    ".#.oo.........#.",
    ".#............#.",
    ".#.oo.#######.#.",
    ".#.oo.........#.",
    ".#............#.",
    ".##############.",
    "................",
    "................"
};

hic_manens constans character* constans ICON_HORTI[XVI] = {
    "................",
    "......####......",
    "....########....",
    "...##########...",
    "...####oo####...",
    "..###oooooo###..",
    "..#####oo#####..",
    "..####oooo####..",
    "..###oo##oo###..",
    "..###o####o###..",
    "..############..",
    ".o############o.",
    ".oo##########oo.",
    "oooooo####oooooo",
    "..oooooooooooo..",
    "................"
};

hic_manens constans character* constans ICON_SCIDULARUM[XVI] = {
    "................",
    ".....#########..",
    ".....#.......#..",
    "..########...#..",
    "..#......#...#..",
    "..#..oo..#...#..",
    "..#.oooo.#...#..",
    "..#.oooo.#...#..",
    "..#..oo..#...#..",
    "..#......#...#..",
    "..#.####.#...#..",
    "..#......#.###..",
    "..#.####.#.#....",
    "..#......###....",
    "..########......",
    "................"
};

constans character*
ambulator_nexus_rota_horti_negatio (
    constans Cursus* cursus)
{
    constans character* causa = ambulator_occupatio(cursus);

    si (causa)
    {
        redde causa;
    }
    si (ambulator_unda_tenet(&cursus->unda))
    {
        redde "Stop surfing first";
    }
    si (ambulator_aliger_tenet(&cursus->aliger))
    {
        redde "Land first";
    }
    si (!cursus->litterae)
    {
        redde "The garden is closed";
    }
    redde eruditio_signa_numerare(&cursus->possessiones.eruditio,
            LINGUA_IAPONICA) > ZEPHYRUM
        || eruditio_signa_numerare(&cursus->eruditio_addita,
            LINGUA_IAPONICA) > ZEPHYRUM ? NIHIL
        : "Find a mossy stone first";
}

/* iussa quae rota ostendit: linea una per iussum. Titulus brevis
 * (VIII litterae), causa cur nunc non liceat aut NIHIL */
interior vacuum
_iussa_rotae_ponere (
    Cursus* cursus)
{
            RotaIussuum* r = &cursus->rota.rota;
     constans character* occupatio = ambulator_occupatio(cursus);
                    b32  in_unda = ambulator_unda_tenet(&cursus->unda);

    rota_vacare(r);
    si (CASTRA_IN_ROTA)
    {
        (vacuum)rota_addere(r, "Camp", ICON_CASTRORUM,
            ambulator_nexus_castra_negatio(cursus), IUSSUM_CASTRA);
    }
    (vacuum)rota_addere(r, "Map", ICON_CHARTAE,
        ambulator_nexus_charta_licet(cursus) ? NIHIL
            : "No map of this place",
        IUSSUM_CHARTA);
    (vacuum)rota_addere(r, "Garden", ICON_HORTI,
        ambulator_nexus_rota_horti_negatio(cursus), IUSSUM_HORTUS);
    (vacuum)rota_addere(r, "Cards", ICON_SCIDULARUM,
        ambulator_nexus_scidulae_negatio(cursus), IUSSUM_SCIDULAE);
    si (cursus->aliger_valet)
    {
        (vacuum)rota_addere(r, "Flyer", ICON_ALIGERI, occupatio
            ? occupatio : in_unda ? "Stop surfing first"
            : ambulator_aliger_tenet(&cursus->aliger)
                ? "You are flying already" : NIHIL, IUSSUM_ALIGER);
    }
    /* imis iussis verbum breve sit: iuxta stant */
    si (cursus->undae_valet)
    {
        (vacuum)rota_addere(r, "Surf", ICON_UNDAE, occupatio
            ? occupatio : cursus->aliger_valet
                && ambulator_aliger_tenet(&cursus->aliger)
                ? "Land first" : NIHIL, IUSSUM_UNDA);
    }
    (vacuum)rota_addere(r, "Cannon", ICON_TORMENTI, occupatio
        ? occupatio : ambulator_vehitur(cursus)
        ? "Not while riding" : NIHIL,
        IUSSUM_TORMENTUM);
    (vacuum)rota_addere(r, "Skills", ICON_ARTIUM, NIHIL, IUSSUM_ARTES);
    si (cursus->ornatus.forma)
    {
        (vacuum)rota_addere(r, ornatus_iussum(&cursus->ornatus),
            cursus->ornatus.forma->icon, NIHIL, IUSSUM_ORNATUS);
    }
    /* index mundorum et generum, quem Tab olim aperiebat */
    (vacuum)rota_addere(r, "Worlds", ICON_INDICIS, NIHIL, IUSSUM_INDEX);
}

vacuum
ambulator_nexus_rota_aperire (
    Cursus* cursus,
       b32  per_moderamen)
{
    si (   !cursus->pro.pictrix || !ambulator_in_terra(cursus)
        || cursus->chartae_visus.patet || cursus->scidulae.patet
        || cursus->veli_status != VELUM_NULLUM)
    {
        redde;
    }
    _iussa_rotae_ponere(cursus);
    si (ambulator_rotam_aperire(&cursus->rota, per_moderamen))
    {
        ambulator_nexus_persona_sistere(cursus);
    }
}

b32
ambulator_nexus_rota_clavem (
              Cursus* cursus,
    constans Eventus* e)
{
    si (ambulator_pernox_tenet(&cursus->pernox))
    {
        ambulator_pernoctem_clavis(&cursus->pernox, e);
        redde VERUM;
    }
    si (rota_patet(&cursus->rota.rota))
    {
        ambulator_rotam_clavis(&cursus->rota, e);
        redde VERUM;
    }
    si (   e->genus                    != EVENTUS_CLAVIS_DEPRESSUS
        || !ambulator_in_terra(cursus)
        || cursus->artium.arbor.patet || ambulator_index_patet(cursus)
        || cursus->chartae_visus.patet
        || (s32)e->datum.clavis.clavis != CLAVIS_TABULA
        || (e->datum.clavis.modificantes
            & (MOD_SUPER | MOD_IMPERIUM | MOD_ALT)))
    {
        redde FALSUM;
    }
    si (e->datum.clavis.actio != EVENTUS_ACTIO_ITERATA)
    {
        ambulator_nexus_rota_aperire(cursus, FALSUM);
    }
    redde VERUM;
}

b32
ambulator_nexus_rota_notitiam (
              Cursus* cursus,
    ModeramenNotitia* notitia)
{
    si (ambulator_pernox_tenet(&cursus->pernox))
    {
        ambulator_pernoctem_notitia(&cursus->pernox, notitia);
    }
    alioquin si (rota_patet(&cursus->rota.rota))
    {
        ambulator_rotam_notitia(&cursus->rota, notitia);
    }
    alioquin
    {
        redde FALSUM;
    }
    /* A quae hic confirmavit et adhuc tenetur saltum non facit, nec
     * bulla chartae hic pressa eam postea aperit */
    cursus->bulla_intus      = VERUM;
    cursus->bullae_temporis  = notitia->lectio.bullae;
    cursus->chartae_bullae   = notitia->lectio.bullae;
    ambulator_undam_exitum_tacere(&cursus->unda,
        (cursus->bullae_temporis
        & ((i32)I << MODERAMEN_BULLA_DEXTRA)) != ZEPHYRUM);
    memset(&notitia->lectio, ZEPHYRUM, magnitudo(notitia->lectio));
    ambulator_notitiam_accipere(&cursus->ambulator, notitia);
    redde VERUM;
}
