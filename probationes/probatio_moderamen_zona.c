/* probatio_moderamen_zona.c - zona mortua (moderamen_zona.h)
 *
 * quies: baculus quiescens cum deriva intra zonam nihil exacte dat.
 * ascensus: impulsus lentus a quiete continue crescit, sine saltu ad
 * marginem. plenus: deflexio plena manet. circulus: nihil extra
 * circulum exit nec longius quam intravit; directio servatur. nulla:
 * zona 0 intra circulum nihil mutat. nimia: zona nimia cogitur.
 * lectio: bullae et trahentes intacti, baculi separati.
 */
#include "latina.h"
#include "piscina.h"
#include "moderamen.h"
#include "moderamen_zona.h"
#include "credo.h"
#include <string.h>

#define MAXIMUS  ((s32)MODERAMEN_AXIS_MAXIMUS)
#define ZONA     ((i32)MODERAMEN_ZONA_ORDINARIA)

interior s32
_x (
    s32 x,
    s32 y,
    i32 zona)
{
    s16 ex_x = (s16)12345;
    s16 ex_y = (s16)12345;

    moderamen_zona_baculus((s16)x, (s16)y, zona, &ex_x, &ex_y);
    redde (s32)ex_x;
}

interior s32
_y (
    s32 x,
    s32 y,
    i32 zona)
{
    s16 ex_x = (s16)12345;
    s16 ex_y = (s16)12345;

    moderamen_zona_baculus((s16)x, (s16)y, zona, &ex_x, &ex_y);
    redde (s32)ex_y;
}

interior vacuum
_sectio_quies (
    CredoContextus* c)
{
    (vacuum)c;
    CREDO_AEQUALIS_S32 (_x(ZEPHYRUM, ZEPHYRUM, ZONA), ZEPHYRUM);
    CREDO_AEQUALIS_S32 (_y(ZEPHYRUM, ZEPHYRUM, ZONA), ZEPHYRUM);
    CREDO_AEQUALIS_S32 (_x(300, -200, ZONA), ZEPHYRUM);
    CREDO_AEQUALIS_S32 (_y(300, -200, ZONA), ZEPHYRUM);
    CREDO_AEQUALIS_S32 (_x(4096, ZEPHYRUM, ZONA), ZEPHYRUM);
    CREDO_AEQUALIS_S32 (_x(-4096, ZEPHYRUM, ZONA), ZEPHYRUM);
    CREDO_AEQUALIS_S32 (_y(ZEPHYRUM, 4096, ZONA), ZEPHYRUM);
    CREDO_AEQUALIS_S32 (_y(ZEPHYRUM, -4096, ZONA), ZEPHYRUM);
    /* diagonalis longitudinis 4095.6 */
    CREDO_AEQUALIS_S32 (_x(2896, 2896, ZONA), ZEPHYRUM);
    CREDO_AEQUALIS_S32 (_y(2896, 2896, ZONA), ZEPHYRUM);
    /* extra marginem: parvum sed non nihil, signo recto */
    CREDO_AEQUALIS_S32 (_x(4097, ZEPHYRUM, ZONA), I);
    CREDO_AEQUALIS_S32 (_y(4097, ZEPHYRUM, ZONA), ZEPHYRUM);
    CREDO_AEQUALIS_S32 (_x(-4097, ZEPHYRUM, ZONA), -1);
    CREDO_AEQUALIS_S32 (_y(ZEPHYRUM, -4097, ZONA), -1);
    CREDO_AEQUALIS_S32 (_y(ZEPHYRUM, 4097, ZONA), I);
    /* longitudo vera 4096.01: extra zonam, etsi radix deorsum
     * rotundata 4096 daret */
    CREDO_AEQUALIS_S32 (_x(4096, X, ZONA), I);
    CREDO_AEQUALIS_S32 (_y(4096, X, ZONA), ZEPHYRUM);
    /* quies cum zona nulla: nulla divisio per nihil */
    CREDO_AEQUALIS_S32 (_x(ZEPHYRUM, ZEPHYRUM, ZEPHYRUM), ZEPHYRUM);
    CREDO_AEQUALIS_S32 (_y(ZEPHYRUM, ZEPHYRUM, ZEPHYRUM), ZEPHYRUM);
    /* zona alia, margo alius */
    CREDO_AEQUALIS_S32 (_x(4097, ZEPHYRUM, 8000), ZEPHYRUM);
    CREDO_AEQUALIS_S32 (_x(8000, ZEPHYRUM, 8000), ZEPHYRUM);
    CREDO_AEQUALIS_S32 (_x(8001, ZEPHYRUM, 8000), I);
}

interior vacuum
_sectio_ascensus (
    CredoContextus* c)
{
    s32 prior  = ZEPHYRUM;
    s32 mala   = ZEPHYRUM;
    s32 t;

    (vacuum)c;
    /* per axem: numquam descendit, gradus maxime II, et symmetria */
    per (t = ZEPHYRUM; t <= MAXIMUS; t++)
    {
        s32 ex = _x(t, ZEPHYRUM, ZONA);

        si (ex < prior || ex - prior > II)
        {
            mala++;
        }
        si (t <= (s32)ZONA && ex != ZEPHYRUM)
        {
            mala++;
        }
        si (t > (s32)ZONA && ex <= ZEPHYRUM)
        {
            mala++;
        }
        si (   _x(-t, ZEPHYRUM, ZONA) != -ex
            || _y(ZEPHYRUM, t, ZONA)  != ex
            || _y(ZEPHYRUM, -t, ZONA) != -ex)
        {
            mala++;
        }
        si (_y(t, ZEPHYRUM, ZONA) != ZEPHYRUM)
        {
            mala++;
        }
        prior = ex;
    }
    CREDO_AEQUALIS_S32 (mala, ZEPHYRUM);
    CREDO_AEQUALIS_S32 (prior, MAXIMUS);
    /* medium iter: (16384 - 4096) * 32767 / 28671 = 14043.5 */
    CREDO_AEQUALIS_S32 (_x(16384, ZEPHYRUM, ZONA), 14043);
    /* per diagonalem: partes pares, numquam descendunt */
    prior  = ZEPHYRUM;
    mala   = ZEPHYRUM;
    per (t = ZEPHYRUM; t <= 23170; t++)
    {
        s32 ex = _x(t, t, ZONA);

        si (ex != _y(t, t, ZONA) || ex < prior || ex - prior > II)
        {
            mala++;
        }
        prior = ex;
    }
    CREDO_AEQUALIS_S32 (mala, ZEPHYRUM);
    CREDO_MAIOR_S32 (prior, 23160);
}

interior vacuum
_sectio_plenus (
    CredoContextus* c)
{
    hic_manens constans i32 zonae[] = { ZEPHYRUM, 4096, 20000 };
                        i32 k;

    (vacuum)c;
    per (k = ZEPHYRUM; k < III; k++)
    {
        i32 z = zonae[k];

        CREDO_AEQUALIS_S32 (_x(MAXIMUS, ZEPHYRUM, z), MAXIMUS);
        CREDO_AEQUALIS_S32 (_y(MAXIMUS, ZEPHYRUM, z), ZEPHYRUM);
        CREDO_AEQUALIS_S32 (_x(-MAXIMUS, ZEPHYRUM, z), -MAXIMUS);
        CREDO_AEQUALIS_S32 (_y(ZEPHYRUM, MAXIMUS, z), MAXIMUS);
        CREDO_AEQUALIS_S32 (_y(ZEPHYRUM, -MAXIMUS, z), -MAXIMUS);
        CREDO_AEQUALIS_S32 (_x(ZEPHYRUM, -MAXIMUS, z), ZEPHYRUM);
        /* -32768: s16 minimus, ultra circulum uno gradu */
        CREDO_AEQUALIS_S32 (_x(-MAXIMUS - I, ZEPHYRUM, z), -MAXIMUS);
        CREDO_AEQUALIS_S32 (_y(ZEPHYRUM, -MAXIMUS - I, z), -MAXIMUS);
    }
}

interior vacuum
_sectio_circulus (
    CredoContextus* c)
{
    hic_manens constans i32 zonae[]  = { ZEPHYRUM, 4096, 32766 };
                        s32 mala     = ZEPHYRUM;
                        s32 x;
                        s32 y;
                        i32 k;

    (vacuum)c;
    /* diagonalis plena, longitudo 1.41 */
    CREDO_AEQUALIS_S32 (_x(MAXIMUS, MAXIMUS, ZONA),
        _y(MAXIMUS, MAXIMUS, ZONA));
    CREDO_MAIOR_S32 (_x(MAXIMUS, MAXIMUS, ZONA), 23160);
    CREDO_VERUM (_x(MAXIMUS, MAXIMUS, ZONA) <= 23170);
    CREDO_AEQUALIS_S32 (_x(MAXIMUS, -MAXIMUS, ZONA),
        -_y(MAXIMUS, -MAXIMUS, ZONA));
    /* longitudo vera 32767.6: ultra circulum, etsi radix deorsum
     * rotundata 32767 daret */
    CREDO_AEQUALIS_S32 (_x(MAXIMUS, CC, ZEPHYRUM), 32766);
    CREDO_AEQUALIS_S32 (_y(MAXIMUS, CC, ZEPHYRUM), 199);
    /* directio 2 : -1 servatur ultra circulum */
    x = _x(MAXIMUS, -16384, ZONA);
    y = _y(MAXIMUS, -16384, ZONA);
    CREDO_VERUM (x > 29000 && y < -14000);
    CREDO_VERUM (x + II * y >= -III && x + II * y <= III);
    per (k = ZEPHYRUM; k < III; k++)
    {
        per (x = -MAXIMUS - I; x <= MAXIMUS; x += 331)
        {
            per (y = -MAXIMUS - I; y <= MAXIMUS; y += 337)
            {
                s32 ex_x = _x(x, y, zonae[k]);
                s32 ex_y = _y(x, y, zonae[k]);

                /* intra circulum */
                si (ex_x * ex_x + ex_y * ex_y > MAXIMUS * MAXIMUS)
                {
                    mala++;
                }
                /* numquam longior, numquam signo verso */
                si (   (x >= ZEPHYRUM && (ex_x < ZEPHYRUM || ex_x > x))
                    || (x <= ZEPHYRUM && (ex_x > ZEPHYRUM || ex_x < x))
                    || (y >= ZEPHYRUM && (ex_y < ZEPHYRUM || ex_y > y))
                    || (y <= ZEPHYRUM && (ex_y > ZEPHYRUM || ex_y < y)))
                {
                    mala++;
                }
            }
        }
    }
    CREDO_AEQUALIS_S32 (mala, ZEPHYRUM);
}

interior vacuum
_sectio_nulla (
    CredoContextus* c)
{
    s32 mala   = ZEPHYRUM;
    s32 visae  = ZEPHYRUM;
    s32 x;
    s32 y;

    (vacuum)c;
    per (x = -MAXIMUS; x <= MAXIMUS; x += 211)
    {
        per (y = -MAXIMUS; y <= MAXIMUS; y += 223)
        {
            si (x * x + y * y > MAXIMUS * MAXIMUS)
            {
                perge;
            }
            visae++;
            si (   _x(x, y, ZEPHYRUM) != x
                || _y(x, y, ZEPHYRUM) != y)
            {
                mala++;
            }
        }
    }
    CREDO_MAIOR_S32 (visae, M);
    CREDO_AEQUALIS_S32 (mala, ZEPHYRUM);
    CREDO_AEQUALIS_S32 (_x(I, ZEPHYRUM, ZEPHYRUM), I);
    CREDO_AEQUALIS_S32 (_y(I, -1, ZEPHYRUM), -1);
}

interior vacuum
_sectio_nimia (
    CredoContextus* c)
{
    (vacuum)c;
    /* zona maxima vera: AXIS_MAXIMUS - I */
    CREDO_AEQUALIS_S32 (_x(32766, ZEPHYRUM, 32766), ZEPHYRUM);
    CREDO_AEQUALIS_S32 (_x(MAXIMUS, ZEPHYRUM, 32766), MAXIMUS);
    /* nimia eodem cogitur */
    CREDO_AEQUALIS_S32 (_x(32766, ZEPHYRUM, MAXIMUS), ZEPHYRUM);
    CREDO_AEQUALIS_S32 (_x(MAXIMUS, ZEPHYRUM, MAXIMUS), MAXIMUS);
    CREDO_AEQUALIS_S32 (_x(32766, ZEPHYRUM, 100000), ZEPHYRUM);
    CREDO_AEQUALIS_S32 (_x(-MAXIMUS, ZEPHYRUM, 100000), -MAXIMUS);
    CREDO_AEQUALIS_S32 (_y(MAXIMUS, MAXIMUS, 100000), 23169);
    CREDO_AEQUALIS_S32 (_x(ZEPHYRUM, ZEPHYRUM, 100000), ZEPHYRUM);
}

interior vacuum
_sectio_lectio (
    CredoContextus* c)
{
    ModeramenLectio l;
    ModeramenLectio e;
                s16 solus = (s16)777;

    (vacuum)c;
    memset(&l, ZEPHYRUM, magnitudo(l));
    l.bullae            = 0x10005;
    l.trahens_sinister  = (i8)CC;
    l.trahens_dexter    = (i8)III;
    l.sinister_x        = (s16)300;
    l.sinister_y        = (s16)-200;
    l.dexter_x          = (s16)-20000;
    l.dexter_y          = (s16)10000;
    e                   = moderamen_zona_applicare(&l, ZONA);
    CREDO_AEQUALIS_I32 (e.bullae, 0x10005);
    CREDO_AEQUALIS_I32 ((i32)e.trahens_sinister, CC);
    CREDO_AEQUALIS_I32 ((i32)e.trahens_dexter, III);
    CREDO_AEQUALIS_S32 ((s32)e.sinister_x, ZEPHYRUM);
    CREDO_AEQUALIS_S32 ((s32)e.sinister_y, ZEPHYRUM);
    CREDO_AEQUALIS_S32 ((s32)e.dexter_x, _x(-20000, 10000, ZONA));
    CREDO_AEQUALIS_S32 ((s32)e.dexter_y, _y(-20000, 10000, ZONA));
    CREDO_VERUM (e.dexter_x < (s16)-17000 && e.dexter_x > (s16)-20000);
    CREDO_VERUM (e.dexter_y > (s16)8500 && e.dexter_y < (s16)10000);
    /* introitus non mutatur */
    CREDO_AEQUALIS_S32 ((s32)l.sinister_x, 300);
    /* baculi permutati: sinister vivit, dexter quiescit */
    l.sinister_x  = (s16)-20000;
    l.sinister_y  = (s16)10000;
    l.dexter_x    = (s16)300;
    l.dexter_y    = (s16)-200;
    e             = moderamen_zona_applicare(&l, ZONA);
    CREDO_AEQUALIS_S32 ((s32)e.sinister_x, _x(-20000, 10000, ZONA));
    CREDO_AEQUALIS_S32 ((s32)e.sinister_y, _y(-20000, 10000, ZONA));
    CREDO_AEQUALIS_S32 ((s32)e.dexter_x, ZEPHYRUM);
    CREDO_AEQUALIS_S32 ((s32)e.dexter_y, ZEPHYRUM);
    /* zona alia per vocationem */
    e = moderamen_zona_applicare(&l, ZEPHYRUM);
    CREDO_AEQUALIS_S32 ((s32)e.dexter_x, 300);
    CREDO_AEQUALIS_S32 ((s32)e.dexter_y, -200);
    /* NIHIL */
    e = moderamen_zona_applicare(NIHIL, ZONA);
    CREDO_AEQUALIS_I32 (e.bullae, ZEPHYRUM);
    CREDO_AEQUALIS_S32 ((s32)e.dexter_x, ZEPHYRUM);
    moderamen_zona_baculus((s16)9000, (s16)9000, ZONA, NIHIL, NIHIL);
    moderamen_zona_baculus((s16)9000, (s16)100, ZONA, &solus, NIHIL);
    CREDO_AEQUALIS_S32 ((s32)solus, _x(9000, 100, ZONA));
    moderamen_zona_baculus((s16)100, (s16)9000, ZONA, NIHIL, &solus);
    CREDO_AEQUALIS_S32 ((s32)solus, _y(100, 9000, ZONA));
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "quies", _sectio_quies, NIHIL, NIHIL, NIHIL, NIHIL },
    { "ascensus", _sectio_ascensus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "plenus", _sectio_plenus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "circulus", _sectio_circulus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "nulla", _sectio_nulla, NIHIL, NIHIL, NIHIL, NIHIL },
    { "nimia", _sectio_nimia, NIHIL, NIHIL, NIHIL, NIHIL },
    { "lectio", _sectio_lectio, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("moderamen_zona", SECTIONES);
}
