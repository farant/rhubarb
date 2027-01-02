/* probatio_ambulator_memoriale.c - baculi duo simul pressi: signum;
 * unus solus: ludo traditur, sive breviter sive diu premitur
 */
#include "latina.h"
#include "credo.h"
#include "ambulator_memoriale.h"
#include <string.h>

#define SINISTER ((i32)I << MODERAMEN_BULLA_BACULUS_SINISTER)
#define DEXTER   ((i32)I << MODERAMEN_BULLA_BACULUS_DEXTER)
#define INFERA   ((i32)I << MODERAMEN_BULLA_INFERA)

/* notitiam colare; in @ludus quod ludus videt */
interior b32
_premere (
    AmbulatorBaculi* b,
                i32  bullae,
                s64  ms,
                i32* ludus)
{
    ModeramenNotitia n;
                 b32 signum;

    memset(&n, ZEPHYRUM, magnitudo(n));
    n.sedes            = I;
    n.genus            = MODERAMEN_NOTITIA_MUTATA;
    n.lectio.bullae    = bullae;
    n.lectio.dexter_x  = C;
    signum             = ambulator_baculos_colare(b, &n, ms);
    *ludus             = n.lectio.bullae;
    redde signum;
}

interior vacuum
_sectio_unius (
    CredoContextus* c)
{
     AmbulatorBaculi b;
    ModeramenNotitia n;
                 i32 ludus;

    (vacuum)c;
    memset(&b, ZEPHYRUM, magnitudo(b));
    CREDO_GRADUS("ictus brevis: pressus cum solvitur, solutus postea");
    CREDO_FALSUM (_premere(&b, SINISTER | INFERA, C, &ludus));
    CREDO_AEQUALIS_I32 (ludus, INFERA);
    CREDO_FALSUM (ambulator_baculos_solvere(&b, &n, 150));
    CREDO_FALSUM (_premere(&b, ZEPHYRUM, 160, &ludus));
    CREDO_AEQUALIS_I32 (ludus, SINISTER);
    CREDO_FALSUM (ambulator_baculos_solvere(&b, &n, 160));
    CREDO_VERUM (ambulator_baculos_solvere(&b, &n, 176));
    CREDO_AEQUALIS_I32 (n.lectio.bullae, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (n.sedes, I);
    CREDO_AEQUALIS_S32 ((s32)n.lectio.dexter_x, C);
    CREDO_FALSUM (ambulator_baculos_solvere(&b, &n, 192));

    CREDO_GRADUS("diu tentus: post moram, cum baculis ut nunc sunt");
    (vacuum)_premere(&b, DEXTER, 1000, &ludus);
    CREDO_AEQUALIS_I32 (ludus, ZEPHYRUM);
    CREDO_FALSUM (ambulator_baculos_solvere(&b, &n, 1016));
    CREDO_FALSUM (ambulator_baculos_solvere(&b, &n,
        1000 + AMBULATOR_BACULI_MORA - I));
    CREDO_VERUM (ambulator_baculos_solvere(&b, &n,
        1000 + AMBULATOR_BACULI_MORA));
    CREDO_AEQUALIS_I32 (n.lectio.bullae, DEXTER);
    CREDO_GRADUS("alter post moram pressus signum non est");
    CREDO_FALSUM (_premere(&b, DEXTER | SINISTER, 1200, &ludus));
    CREDO_AEQUALIS_I32 (ludus, DEXTER);
    CREDO_FALSUM (ambulator_baculos_solvere(&b, &n, 1240));
    CREDO_FALSUM (ambulator_baculos_solvere(&b, &n, 1280));
    CREDO_VERUM (ambulator_baculos_solvere(&b, &n, 1300));
    CREDO_AEQUALIS_I32 (n.lectio.bullae, DEXTER | SINISTER);
    (vacuum)_premere(&b, ZEPHYRUM, 1400, &ludus);
    CREDO_AEQUALIS_I32 (ludus, ZEPHYRUM);

    CREDO_GRADUS("bis celeriter: bis traditur");
    (vacuum)_premere(&b, SINISTER, 2000, &ludus);
    (vacuum)_premere(&b, ZEPHYRUM, 2010, &ludus);
    CREDO_AEQUALIS_I32 (ludus, SINISTER);
    (vacuum)_premere(&b, SINISTER, 2010, &ludus);
    CREDO_VERUM (ambulator_baculos_solvere(&b, &n, 2026));
    CREDO_AEQUALIS_I32 (n.lectio.bullae, ZEPHYRUM);
    (vacuum)_premere(&b, ZEPHYRUM, 2040, &ludus);
    CREDO_AEQUALIS_I32 (ludus, SINISTER);
    CREDO_VERUM (ambulator_baculos_solvere(&b, &n, 2056));
    CREDO_AEQUALIS_I32 (n.lectio.bullae, ZEPHYRUM);
}

interior vacuum
_sectio_amborum (
    CredoContextus* c)
{
     AmbulatorBaculi b;
    ModeramenNotitia n;
                 i32 ludus;

    (vacuum)c;
    memset(&b, ZEPHYRUM, magnitudo(b));
    CREDO_GRADUS("ambo intra moram: signum semel, ludus nihil videt");
    CREDO_FALSUM (_premere(&b, SINISTER, C, &ludus));
    CREDO_VERUM (_premere(&b, SINISTER | DEXTER, 140, &ludus));
    CREDO_AEQUALIS_I32 (ludus, ZEPHYRUM);
    CREDO_FALSUM (_premere(&b, SINISTER | DEXTER | INFERA, 200,
        &ludus));
    CREDO_AEQUALIS_I32 (ludus, INFERA);
    CREDO_FALSUM (_premere(&b, DEXTER, 300, &ludus));
    CREDO_AEQUALIS_I32 (ludus, ZEPHYRUM);
    CREDO_FALSUM (ambulator_baculos_solvere(&b, &n, 600));
    CREDO_FALSUM (_premere(&b, DEXTER | SINISTER, 700, &ludus));
    CREDO_FALSUM (_premere(&b, ZEPHYRUM, 800, &ludus));
    CREDO_FALSUM (ambulator_baculos_solvere(&b, &n, 816));

    CREDO_GRADUS("eadem notitia ambo; deinde iterum");
    CREDO_VERUM (_premere(&b, SINISTER | DEXTER, 900, &ludus));
    CREDO_FALSUM (_premere(&b, ZEPHYRUM, 950, &ludus));
    CREDO_VERUM (_premere(&b, SINISTER | DEXTER, 1000, &ludus));

    CREDO_FALSUM (_premere(&b, ZEPHYRUM, 1050, &ludus));
    CREDO_GRADUS("ludus haeret inter primum et alterum: signum tamen");
    CREDO_FALSUM (_premere(&b, SINISTER, 2000, &ludus));
    CREDO_FALSUM (ambulator_baculos_solvere(&b, &n, 2000));
    CREDO_FALSUM (ambulator_baculos_solvere(&b, &n, 2400));
    CREDO_VERUM (_premere(&b, SINISTER | DEXTER, 2400, &ludus));
    CREDO_AEQUALIS_I32 (ludus, ZEPHYRUM);

    CREDO_GRADUS("seiunctio omnia solvit");
    memset(&n, ZEPHYRUM, magnitudo(n));
    n.sedes = I;
    n.genus = MODERAMEN_NOTITIA_SEIUNCTA;
    CREDO_FALSUM (ambulator_baculos_colare(&b, &n, 2500));
    CREDO_FALSUM (ambulator_baculos_solvere(&b, &n, 2700));
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "unus", _sectio_unius, NIHIL, NIHIL, NIHIL, NIHIL },
    { "ambo", _sectio_amborum, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("ambulator_memoriale", SECTIONES);
}
