/* oppidum_clivus.c - vide oppidum_clivus.h */
#include "oppidum_clivus.h"
#include "fixus.h"
#include "oppidum.h"

#define UNITATES(n)  ((n) * OPPIDUM_UNITAS)

#define RIVUS_LINEAE  1511u
#define RIVUS_SOLI    1523u
#define RIVUS_RUPIS   1531u

/* mensurae in unitatibus mundi */
#define SUMMUM        60
#define CLIVI_SUMMUM  6
#define RUPES         94
#define RIPA_RIVI     120
#define TRANS_VALLEM  132

/* strepitus valoris lenis, -FIXUS_UNUM .. FIXUS_UNUM */
interior s32
_strepitus (
    s32 x,
    s32 z,
    s32 latus,
    i32 rivus,
    i32 semen)
{
    s32 i;
    s32 k;
    s32 u;
    s32 v;
    s32 a;
    s32 b;

    fixus_cellam(x, latus, &i, &u);
    fixus_cellam(z, latus, &k, &v);
    u  = fixus_gradatio(ZEPHYRUM, FIXUS_UNUM, u);
    v  = fixus_gradatio(ZEPHYRUM, FIXUS_UNUM, v);
    a  = fixus_misce(fixus_fortuitum((i32)i, (i32)k, semen + rivus),
        fixus_fortuitum((i32)(i + I), (i32)k, semen + rivus), u);
    b  = fixus_misce(fixus_fortuitum((i32)i, (i32)(k + I),
        semen + rivus), fixus_fortuitum((i32)(i + I), (i32)(k + I),
            semen + rivus), u);
    redde II * fixus_misce(a, b, v) - FIXUS_UNUM;
}

s32
oppidum_clivi_descensus (
    constans OppidumClivus* clivus,
                       s32  x,
                       s32  z)
{
    s32 t = fixus_coge(x, UNITATES(-400), UNITATES(400));

    redde z + t * (t / OPPIDUM_UNITAS) / 302
        + fixus_duc(UNITATES(6), _strepitus(x, z, UNITATES(85),
            RIVUS_LINEAE, clivus->semen))
        + fixus_duc(UNITATES(3) / II, _strepitus(x, z, UNITATES(29),
            RIVUS_LINEAE + I, clivus->semen));
}

s32
oppidum_clivi_altitudo (
    constans vacuum* datum,
                s32  x,
                s32  z)
{
    constans OppidumClivus* c = (constans OppidumClivus*)datum;
    s32 d     = oppidum_clivi_descensus(c, x, z);
    s32 latus = x < ZEPHYRUM ? -x : x;
    s32 imum;
    s32 clivi;
    s32 evanescit;
    s32 radius;
    s32 h;

    /* supra turrim dorsum lenius cadit; deinde clivus dimidius */
    clivi = UNITATES(SUMMUM)
        - fixus_duc(UNITATES(9), fixus_gradatio(UNITATES(12),
            UNITATES(80), -d));
    si (d > UNITATES(CLIVI_SUMMUM))
    {
        clivi -= (fixus_coge(d, ZEPHYRUM, UNITATES(RUPES - II))
            - UNITATES(CLIVI_SUMMUM)) / II;
    }
    clivi += fixus_duc(OPPIDUM_UNITAS, _strepitus(x, z, UNITATES(23),
        RIVUS_SOLI, c->semen));
    radius = (s32)fixus_radix((i64)((s64)x * x + (s64)(z
        - OPPIDUM_UNITAS) * (z - OPPIDUM_UNITAS)));
    clivi += UNITATES(4) - fixus_duc(UNITATES(4), fixus_gradatio(
        UNITATES(5), UNITATES(12), radius));

    /* imum vallis cum rivo; trans vallem collis lenis */
    h     = d - UNITATES(RIPA_RIVI);
    h     = h < ZEPHYRUM ? -h : h;
    imum  = -OPPIDUM_UNITAS + fixus_duc(UNITATES(7) / II,
        fixus_gradatio(OPPIDUM_UNITAS, UNITATES(6), h));
    imum += fixus_duc(OPPIDUM_UNITAS / II, _strepitus(x, z,
        UNITATES(17), RIVUS_SOLI + I, c->semen));
    imum += fixus_duc(UNITATES(24), fixus_gradatio(UNITATES(
        TRANS_VALLEM), UNITATES(TRANS_VALLEM + 110), d));

    /* rupes: recta sub oppido, ad latera in clivum evanescit */
    evanescit = fixus_gradatio(UNITATES(60), UNITATES(92), latus
        + fixus_duc(UNITATES(5), _strepitus(x, z, UNITATES(31),
            RIVUS_RUPIS, c->semen)));
    h = fixus_gradatio(UNITATES(RUPES), UNITATES(RUPES)
        + UNITATES(7) / V + fixus_duc(UNITATES(24), evanescit), d);
    redde fixus_misce(clivi, imum, h);
}
