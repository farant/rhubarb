/* probatio_moderamen_intentum.c - lectio -> directio et actiones */
#include "latina.h"
#include "moderamen.h"
#include "moderamen_intentum.h"
#include "credo.h"
#include <string.h>

#define BITUS(k)  ((i32)I << (k))

interior ModeramenLectio
_lectionem (
    i32 bullae,
    s16 x,
    s16 y)
{
    ModeramenLectio l;

    memset(&l, ZEPHYRUM, magnitudo(l));
    l.bullae      = bullae;
    l.sinister_x  = x;
    l.sinister_y  = y;
    redde l;
}

interior vacuum
_sectio_directio (
    CredoContextus* c)
{
      ModeramenLectio l;
    ModeramenIntentum i;

    (vacuum)c;
    CREDO_GRADUS("baculus gradatim, sursum positivum");
    l = _lectionem(ZEPHYRUM, 32767, ZEPHYRUM);
    i = moderamen_intentum(&l);
    CREDO_F32_PROXIMUS(i.dextrorsum, 1.0f, 0.0001f);
    CREDO_F32_PROXIMUS(i.sursum, 0.0f, 0.0001f);
    l = _lectionem(ZEPHYRUM, ZEPHYRUM, -16384);
    i = moderamen_intentum(&l);
    CREDO_F32_PROXIMUS(i.sursum, -0.5f, 0.0001f);

    CREDO_GRADUS("crux vincit baculum; diagonalis longitudinis I");
    l  = _lectionem(BITUS(MODERAMEN_BULLA_CRUX_SINISTRA)
        | BITUS(MODERAMEN_BULLA_CRUX_SURSUM), 32767, ZEPHYRUM);
    i  = moderamen_intentum(&l);
    CREDO_VERUM(i.dextrorsum < 0.0f);
    CREDO_VERUM(i.sursum > 0.0f);
    CREDO_F32_PROXIMUS(moderamen_intentum_vis(i), 1.0f, 0.0001f);

    CREDO_GRADUS("partes oppositae se tollunt; NIHIL nihil vult");
    i = moderamen_intentum_ex_partibus(VERUM, VERUM, FALSUM, FALSUM);
    CREDO_F32_PROXIMUS(moderamen_intentum_vis(i), 0.0f, 0.0001f);
    i = moderamen_intentum(NIHIL);
    CREDO_F32_PROXIMUS(moderamen_intentum_vis(i), 0.0f, 0.0001f);
}

interior vacuum
_sectio_actiones (
    CredoContextus* c)
{
    ModeramenLectio nulla = _lectionem(ZEPHYRUM, ZEPHYRUM, ZEPHYRUM);
    ModeramenLectio a = _lectionem(BITUS(MODERAMEN_BULLA_INFERA),
        ZEPHYRUM, ZEPHYRUM);
    ModeramenLectio ab = _lectionem(BITUS(MODERAMEN_BULLA_INFERA)
        | BITUS(MODERAMEN_BULLA_DEXTRA), ZEPHYRUM, ZEPHYRUM);
    ModeramenLectio initium = _lectionem(
        BITUS(MODERAMEN_BULLA_INITIUM), ZEPHYRUM, ZEPHYRUM);

    (vacuum)c;
    CREDO_AEQUALIS_I32(moderamen_actiones(&nulla, &a),
        MODERAMEN_ACTIO_AGERE);
    CREDO_AEQUALIS_I32(moderamen_actiones(NIHIL, &a),
        MODERAMEN_ACTIO_AGERE);
    /* tenta ictus non est, nec liberata */
    CREDO_AEQUALIS_I32(moderamen_actiones(&a, &a), ZEPHYRUM);
    CREDO_AEQUALIS_I32(moderamen_actiones(&a, &nulla), ZEPHYRUM);
    CREDO_AEQUALIS_I32(moderamen_actiones(&a, &ab),
        MODERAMEN_ACTIO_REDIRE);
    CREDO_AEQUALIS_I32(moderamen_actiones(&ab, &initium),
        MODERAMEN_ACTIO_INDEX);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "directio", _sectio_directio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "actiones", _sectio_actiones, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("moderamen_intentum", SECTIONES);
}
