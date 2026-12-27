/* probatio_moderamen_frons.c - moderamen solum ludo in fronte */
#include "latina.h"
#include "moderamen.h"
#include "moderamen_frons.h"
#include "moderamen_intentum.h"
#include "moderamen_lusor.h"
#include "credo.h"
#include <string.h>

#define INFERA  ((i32)I << MODERAMEN_BULLA_INFERA)

nomen structura {
    ModeramenAnulus anulus;
     ModeramenFrons frons;
     ModeramenLusor lusor;
                i32 actiones;    /* summa ab ultima lectione */
                i32 notitiae;
} Machina;

interior vacuum
_addere (
                  Machina* m,
    ModeramenNotitiaGenus  genus,
                      i32  sedes,
                      i32  bullae,
                      s16  x)
{
    ModeramenNotitia n;

    memset(&n, ZEPHYRUM, magnitudo(n));
    n.genus              = genus;
    n.sedes              = sedes;
    n.lectio.bullae      = bullae;
    n.lectio.sinister_x  = x;
    (vacuum)moderamen_anulus_addere(&m->anulus, &n);
}

interior vacuum
_quadrum (
    Machina* m,
        b32  in_fronte)
{
    ModeramenNotitia n;

    m->actiones = ZEPHYRUM;
    m->notitiae = ZEPHYRUM;
    dum (moderamen_frons_haurire(&m->frons, &m->anulus, in_fronte, &n))
    {
        m->actiones |= moderamen_lusor_accipere(&m->lusor, &n);
        m->notitiae++;
    }
}

interior f32
_x (
    constans Machina* m)
{
    redde moderamen_lusor_intentum(&m->lusor).dextrorsum;
}

interior vacuum
_machinam_parare (
    Machina* m)
{
    memset(m, ZEPHYRUM, magnitudo(*m));
    moderamen_anulus_initiare(&m->anulus);
    _addere(m, MODERAMEN_NOTITIA_CONEXA, ZEPHYRUM, ZEPHYRUM, ZEPHYRUM);
    _quadrum(m, VERUM);
}

interior vacuum
_sectio_amissa (
    CredoContextus* c)
{
    Machina m;

    (vacuum)c;
    _machinam_parare(&m);
    CREDO_GRADUS("in fronte: omnia transeunt");
    CREDO_AEQUALIS_I32(m.lusor.conexa, I);
    _addere(&m, MODERAMEN_NOTITIA_MUTATA, ZEPHYRUM, INFERA, 32000);
    _quadrum(&m, VERUM);
    CREDO_VERUM(_x(&m) > 0.9f);
    CREDO_AEQUALIS_I32(m.actiones, MODERAMEN_ACTIO_AGERE);

    CREDO_GRADUS("frons amissa, baculus IMMOTUS: persona sistit");
    _quadrum(&m, FALSUM);
    CREDO_AEQUALIS_I32(m.notitiae, I);
    CREDO_VERUM(_x(&m) == 0.0f);
    CREDO_FALSUM(moderamen_lusor_tenet(&m.lusor,
        MODERAMEN_BULLA_INFERA));
    _quadrum(&m, FALSUM);
    CREDO_AEQUALIS_I32(m.notitiae, ZEPHYRUM);

    CREDO_GRADUS("post alias: motus et bullae tacent");
    _addere(&m, MODERAMEN_NOTITIA_MUTATA, ZEPHYRUM, ZEPHYRUM, -32000);
    _addere(&m, MODERAMEN_NOTITIA_MUTATA, ZEPHYRUM, INFERA, -32000);
    _quadrum(&m, FALSUM);
    CREDO_AEQUALIS_I32(m.notitiae, ZEPHYRUM);
    CREDO_VERUM(_x(&m) == 0.0f);
}

interior vacuum
_sectio_recepta (
    CredoContextus* c)
{
    Machina m;

    (vacuum)c;
    _machinam_parare(&m);
    _quadrum(&m, FALSUM);
    _addere(&m, MODERAMEN_NOTITIA_MUTATA, ZEPHYRUM, INFERA, 32000);
    _quadrum(&m, FALSUM);

    CREDO_GRADUS("frons recepta: baculus tentus statim valet, bulla"
        " iam tenta ictus non est");
    _quadrum(&m, VERUM);
    CREDO_VERUM(_x(&m) > 0.9f);
    CREDO_AEQUALIS_I32(m.actiones, ZEPHYRUM);
    _addere(&m, MODERAMEN_NOTITIA_MUTATA, ZEPHYRUM, INFERA, 30000);
    _quadrum(&m, VERUM);
    CREDO_AEQUALIS_I32(m.actiones, ZEPHYRUM);

    CREDO_GRADUS("soluta et iterum pressa: ictus");
    _addere(&m, MODERAMEN_NOTITIA_MUTATA, ZEPHYRUM, ZEPHYRUM, 30000);
    _addere(&m, MODERAMEN_NOTITIA_MUTATA, ZEPHYRUM, INFERA, 30000);
    _quadrum(&m, VERUM);
    CREDO_AEQUALIS_I32(m.actiones, MODERAMEN_ACTIO_AGERE);
}

interior vacuum
_sectio_conexio (
    CredoContextus* c)
{
    Machina m;

    (vacuum)c;
    _machinam_parare(&m);
    _quadrum(&m, FALSUM);
    CREDO_GRADUS("conexio et seiunctio post alias quoque transeunt");
    _addere(&m, MODERAMEN_NOTITIA_CONEXA, II, INFERA, 32000);
    _quadrum(&m, FALSUM);
    CREDO_AEQUALIS_I32(m.lusor.conexa, II);
    CREDO_VERUM(_x(&m) == 0.0f);
    _addere(&m, MODERAMEN_NOTITIA_SEIUNCTA, ZEPHYRUM, ZEPHYRUM,
        ZEPHYRUM);
    _quadrum(&m, FALSUM);
    CREDO_AEQUALIS_I32(m.lusor.conexa, I);
    CREDO_GRADUS("sedes II in fronte recepta sola nuntiatur");
    _quadrum(&m, VERUM);
    CREDO_AEQUALIS_I32(m.notitiae, I);
    CREDO_VERUM(_x(&m) > 0.9f);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "amissa", _sectio_amissa, NIHIL, NIHIL, NIHIL, NIHIL },
    { "recepta", _sectio_recepta, NIHIL, NIHIL, NIHIL, NIHIL },
    { "conexio", _sectio_conexio, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("moderamen_frons", SECTIONES);
}
