/* probatio_moderamen_fictum.c - moderamen fictum: segmenta, tempora,
 * bullae, series prava, orbis */

#include "latina.h"
#include "credo.h"
#include "moderamen_fictum.h"
#include <math.h>
#include <string.h>

interior b32
_quietum (
    constans ModeramenNotitia* n)
{
    ModeramenLectio nulla;

    memset(&nulla, ZEPHYRUM, magnitudo(nulla));
    redde n->lectio.bullae == ZEPHYRUM
        && n->lectio.sinister_x == ZEPHYRUM
        && n->lectio.sinister_y == ZEPHYRUM
        && n->lectio.dexter_x == ZEPHYRUM
        && n->lectio.dexter_y == ZEPHYRUM
        && n->lectio.trahens_sinister == ZEPHYRUM
        && n->lectio.trahens_dexter == ZEPHYRUM;
}

interior vacuum
_sectio_series (
    CredoContextus* c)
{
     ModeramenFictum f;
    ModeramenNotitia n;
                 s64 t = 5000;

    (vacuum)c;
    moderamen_fictum_ponere(&f,
        "0 1 0 0 0 1;0.5 -0.5 -1 0.25 80 0.5;0 0 0 0 11 2");

    CREDO_GRADUS("prima: conexa, tempus a lectione prima currit");
    CREDO_VERUM(moderamen_fictum_legere(&f, t, &n));
    CREDO_VERUM(n.genus == MODERAMEN_NOTITIA_CONEXA);
    CREDO_VERUM(n.lectio.sinister_y == 32000);
    CREDO_VERUM(n.lectio.sinister_x == ZEPHYRUM);
    CREDO_VERUM(n.sedes == ZEPHYRUM && n.tempus_ms == ZEPHYRUM);

    CREDO_GRADUS("segmentum ad finem suum exclusum tenet");
    CREDO_VERUM(moderamen_fictum_legere(&f, t + 999, &n));
    CREDO_VERUM(n.genus == MODERAMEN_NOTITIA_MUTATA);
    CREDO_VERUM(n.lectio.sinister_y == 32000);
    CREDO_VERUM(moderamen_fictum_legere(&f, t + 1000, &n));
    CREDO_VERUM(n.lectio.sinister_x == 16000);
    CREDO_VERUM(n.lectio.sinister_y == -16000);
    CREDO_VERUM(n.lectio.dexter_x == -32000);
    CREDO_VERUM(n.lectio.dexter_y == 8000);

    CREDO_GRADUS("bullae hexadecimales sunt");
    CREDO_VERUM(n.lectio.bullae == 0x80);
    CREDO_VERUM(moderamen_lectio_bulla(&n.lectio,
        MODERAMEN_BULLA_TRAHENS_DEXTER));
    CREDO_VERUM(moderamen_fictum_legere(&f, t + 1500, &n));
    CREDO_VERUM(n.lectio.bullae == 0x11);

    CREDO_GRADUS("post finem: quies, adhuc conexum");
    CREDO_VERUM(moderamen_fictum_legere(&f, t + 3500, &n));
    CREDO_VERUM(_quietum(&n));
    CREDO_VERUM(n.genus == MODERAMEN_NOTITIA_MUTATA);

    CREDO_GRADUS("positio nova ab initio incipit");
    moderamen_fictum_ponere(&f, "1 0 0 0 0 1");
    CREDO_VERUM(moderamen_fictum_legere(&f, 90000, &n));
    CREDO_VERUM(n.genus == MODERAMEN_NOTITIA_CONEXA);
    CREDO_VERUM(n.lectio.sinister_x == 32000);
}

interior vacuum
_sectio_prava (
    CredoContextus* c)
{
     ModeramenFictum f;
    ModeramenNotitia n;

    (vacuum)c;
    CREDO_GRADUS("sine serie: FALSUM, notitia intacta");
    memset(&f, ZEPHYRUM, magnitudo(f));
    memset(&n, 0x5A, magnitudo(n));
    CREDO_FALSUM(moderamen_fictum_legere(&f, M, &n));
    CREDO_VERUM(n.lectio.bullae == 0x5A5A5A5A);
    moderamen_fictum_ponere(&f, NIHIL);
    CREDO_FALSUM(moderamen_fictum_legere(&f, M, &n));
    CREDO_FALSUM(moderamen_fictum_legere(NIHIL, M, &n));

    CREDO_GRADUS("series vacua: conexum et quietum");
    moderamen_fictum_ponere(&f, "");
    CREDO_VERUM(moderamen_fictum_legere(&f, M, &n));
    CREDO_VERUM(n.genus == MODERAMEN_NOTITIA_CONEXA && _quietum(&n));

    CREDO_GRADUS("segmentum pravum seriem ibi finit");
    moderamen_fictum_ponere(&f, "0 1 0 0 0 1;error;1 0 0 0 0 9");
    CREDO_VERUM(moderamen_fictum_legere(&f, M, &n));
    CREDO_VERUM(n.lectio.sinister_y == 32000);
    CREDO_VERUM(moderamen_fictum_legere(&f, M + 1500, &n));
    CREDO_VERUM(_quietum(&n));
}

interior vacuum
_sectio_orbis (
    CredoContextus* c)
{
    ModeramenNotitia n;
    ModeramenNotitia iterum;
                 i32 k;

    (vacuum)c;
    CREDO_GRADUS("quadrum 0: conexio, dextrorsum");
    moderamen_fictum_orbis(ZEPHYRUM, &n);
    CREDO_VERUM(n.genus == MODERAMEN_NOTITIA_CONEXA);
    CREDO_VERUM(n.lectio.sinister_x == 32000);
    CREDO_VERUM(n.lectio.sinister_y == ZEPHYRUM);

    CREDO_GRADUS("semper plenus, periodus MODERAMEN_FICTUM_ORBIS");
    per (k = I; k <= MODERAMEN_FICTUM_ORBIS; k++)
    {
        f64 x;
        f64 y;

        moderamen_fictum_orbis(k, &n);
        CREDO_VERUM(n.genus == MODERAMEN_NOTITIA_MUTATA);
        CREDO_VERUM(n.lectio.bullae == ZEPHYRUM);
        x = (f64)n.lectio.sinister_x;
        y = (f64)n.lectio.sinister_y;
        CREDO_VERUM(fabs(sqrt(x * x + y * y) - 32000.0) < 2.0);
        moderamen_fictum_orbis(k + MODERAMEN_FICTUM_ORBIS, &iterum);
        CREDO_VERUM(iterum.lectio.sinister_x == n.lectio.sinister_x
            && iterum.lectio.sinister_y == n.lectio.sinister_y);
    }
    moderamen_fictum_orbis(L, &n);
    CREDO_VERUM(n.lectio.sinister_y == 32000
        || n.lectio.sinister_y == 31999);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "series", _sectio_series, NIHIL, NIHIL, NIHIL, NIHIL },
    { "prava", _sectio_prava, NIHIL, NIHIL, NIHIL, NIHIL },
    { "orbis", _sectio_orbis, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("moderamen_fictum", SECTIONES);
}
