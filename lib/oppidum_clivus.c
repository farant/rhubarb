/* oppidum_clivus.c - vide oppidum_clivus.h */
#include "oppidum_clivus.h"
#include "fixus.h"
#include "oppidum.h"

#define UNITATES(n)  ((n) * OPPIDUM_UNITAS)

#define RIVUS_LINEAE  1511u
#define RIVUS_SOLI    1523u
#define RIVUS_RUPIS   1531u
#define RIVUS_LATERIS 1543u
#define RIVUS_FOSSAE  1549u

/* mensurae in unitatibus mundi */
#define SUMMUM        60
#define CLIVI_SUMMUM  6
#define RUPES         94
#define RIPA_RIVI     120
#define TRANS_VALLEM  132
#define TUBER         6      /* turris in eo stat */
#define HUMERUS_X     96     /* humerus collis, lateri uni */
#define HUMERUS_Z     8
#define HUMERUS_ALTUS 14
#define FOSSAE_X      90     /* fossa inter oppidum et humerum */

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
    u = fixus_gradatio(ZEPHYRUM, FIXUS_UNUM, u);
    v = fixus_gradatio(ZEPHYRUM, FIXUS_UNUM, v);
    a  = fixus_misce(fixus_fortuitum((i32)i, (i32)k, semen + rivus),
        fixus_fortuitum((i32)(i + I), (i32)k, semen + rivus), u);
    b  = fixus_misce(fixus_fortuitum((i32)i, (i32)(k + I),
        semen + rivus), fixus_fortuitum((i32)(i + I), (i32)(k + I),
            semen + rivus), u);
    redde II * fixus_misce(a, b, v) - FIXUS_UNUM;
}

/* latus humeri: -I aut I */
interior s32
_latus_humeri (
    constans OppidumClivus* c)
{
    redde fixus_dispersio(c->semen, RIVUS_LATERIS, 5u) & XVI ? -I : I;
}

s32
oppidum_clivi_descensus (
    constans OppidumClivus* clivus,
                       s32  x,
                       s32  z)
{
    s32 t = fixus_coge(x, UNITATES(-400), UNITATES(400));

    /* ad humerum collis latior est, ex altero latere citius recedit */
    redde z + t * (t / OPPIDUM_UNITAS)
        / (t * _latus_humeri(clivus) > ZEPHYRUM ? 430 : 260)
        + fixus_duc(UNITATES(8), _strepitus(x, z, UNITATES(85),
            RIVUS_LINEAE, clivus->semen))
        + fixus_duc(UNITATES(2), _strepitus(x, z, UNITATES(31),
            RIVUS_LINEAE + I, clivus->semen));
}

/* clivus supra rupem: tuber turris, dorsum, humerus, fossa */
interior s32
_clivus_supra (
    constans OppidumClivus* c,
                       s32  x,
                       s32  z,
                       s32  d)
{
    s32 ad_humerum  = x * _latus_humeri(c);
    s32 latus       = x < ZEPHYRUM ? -x : x;
    s32 e_x;
    s32 e_z;
    s32 radius;
    s32 h          = UNITATES(SUMMUM);

    /* post turrim sella, deinde mons ad humerum surgit */
    h -= fixus_duc(UNITATES(11), fixus_gradatio(UNITATES(10),
        UNITATES(46), -d));
    h += fixus_duc(UNITATES(26), fixus_duc(fixus_gradatio(UNITATES(55),
        UNITATES(190), -d), fixus_gradatio(UNITATES(-90), UNITATES(90),
            ad_humerum)));
    si (d > UNITATES(CLIVI_SUMMUM))
    {
        h -= (fixus_coge(d, ZEPHYRUM, UNITATES(RUPES - II))
            - UNITATES(CLIVI_SUMMUM)) / II;
    }
    /* sub oppido solum lene, extra id inaequale */
    h += fixus_duc(OPPIDUM_UNITAS, _strepitus(x, z, UNITATES(23),
        RIVUS_SOLI, c->semen));
    h += fixus_duc(fixus_duc(UNITATES(5), _strepitus(x, z, UNITATES(52),
        RIVUS_SOLI + II, c->semen)), fixus_gradatio(UNITATES(62),
            UNITATES(100), latus));

    e_z     = z - OPPIDUM_UNITAS;
    radius  = (s32)fixus_radix((i64)((s64)x * x + (s64)e_z * e_z));
    h      += UNITATES(TUBER) - fixus_duc(UNITATES(TUBER),
        fixus_gradatio(UNITATES(5), UNITATES(17), radius));

    e_x     = ad_humerum - UNITATES(HUMERUS_X);
    e_z     = z - UNITATES(HUMERUS_Z);
    radius  = (s32)fixus_radix((i64)((s64)e_x * e_x + (s64)e_z * e_z));
    h      += UNITATES(HUMERUS_ALTUS) - fixus_duc(UNITATES(
        HUMERUS_ALTUS), fixus_gradatio(UNITATES(8), UNITATES(66),
            radius));

    /* fossa infra semitam incipit, ad rivum aperitur */
    e_x  = ad_humerum - UNITATES(FOSSAE_X) - fixus_duc(UNITATES(6),
        _strepitus(ZEPHYRUM, z, UNITATES(37), RIVUS_FOSSAE, c->semen));
    e_x  = e_x < ZEPHYRUM ? -e_x : e_x;
    h   -= fixus_duc(fixus_duc(UNITATES(13), fixus_gradatio(
        UNITATES(54), UNITATES(88), d)), FIXUS_UNUM - fixus_gradatio(
            UNITATES(2), UNITATES(17), e_x));
    redde h;
}

s32
oppidum_clivi_altitudo (
    constans vacuum* datum,
                s32  x,
                s32  z)
{
    constans OppidumClivus* c     = (constans OppidumClivus*)datum;
                       s32  d      =
                           oppidum_clivi_descensus(c, x, z);
                       s32 latus  = x
                           < ZEPHYRUM ? -x : x;
                       s32 ora;
                       s32 imum;
                       s32 evanescit;
                       s32 h;

    /* imum vallis cum rivo flexuoso; trans vallem collis lenis */
    h     = d - UNITATES(RIPA_RIVI) + fixus_duc(UNITATES(5),
        _strepitus(x, z, UNITATES(47), RIVUS_SOLI + III, c->semen));
    h     = h < ZEPHYRUM ? -h : h;
    imum  = -OPPIDUM_UNITAS + fixus_duc(UNITATES(7) / II,
        fixus_gradatio(OPPIDUM_UNITAS, UNITATES(6), h));
    imum += fixus_duc(OPPIDUM_UNITAS / II, _strepitus(x, z,
        UNITATES(17), RIVUS_SOLI + I, c->semen));
    /* ruinae ad pedem rupis: hic illic clivus pro rupe recta */
    h = _strepitus(x, z, UNITATES(33), RIVUS_RUPIS + II, c->semen);
    si (h > ZEPHYRUM)
    {
        imum += fixus_duc(fixus_duc(UNITATES(26), h), FIXUS_UNUM
            - fixus_gradatio(UNITATES(RUPES - II), UNITATES(RUPES
            + XVIII),
                d));
    }
    imum += fixus_duc(UNITATES(24), fixus_gradatio(UNITATES(
        TRANS_VALLEM), UNITATES(TRANS_VALLEM + 110), d));

    /* rupes: ora flexuosa, ad latera in clivum evanescit */
    evanescit = fixus_gradatio(UNITATES(58), UNITATES(88), latus
        + fixus_duc(UNITATES(7), _strepitus(x, z, UNITATES(31),
            RIVUS_RUPIS, c->semen)));
    ora = d + fixus_duc(UNITATES(5), _strepitus(x, z, UNITATES(36),
        RIVUS_RUPIS + I, c->semen));
    h = fixus_gradatio(UNITATES(RUPES), UNITATES(RUPES)
        + UNITATES(7) / V + fixus_duc(UNITATES(26), evanescit), ora);
    si (h >= FIXUS_UNUM)
    {
        redde imum;
    }
    redde fixus_misce(_clivus_supra(c, x, z, d), imum, h);
}
