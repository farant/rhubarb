/* probatio_fixus.c - ratio in puncto fixo: producta, gradatio,
 * fortuitum, radix, strepitus et cellulae repetentes. */

#include "latina.h"
#include "credo.h"
#include "fixus.h"

#define UNUM  FIXUS_UNUM

interior vacuum
_sectio_ratio (
    CredoContextus* c)
{
    s32 k;
    s32 prior = -I;

    (vacuum)c;
    CREDO_AEQUALIS_S32 (fixus_duc(UNUM, UNUM), UNUM);
    CREDO_AEQUALIS_S32 (fixus_duc(UNUM / II, UNUM / II), UNUM / IV);
    CREDO_AEQUALIS_S32 (fixus_duc(UNUM * III, UNUM / II),
        (UNUM * III) / II);
    CREDO_AEQUALIS_S32 (fixus_duc(-UNUM, UNUM / IV), -UNUM / IV);
    /* producta magna per s64: non exundant */
    CREDO_AEQUALIS_S32 (fixus_duc(UNUM * M, UNUM * XX), UNUM * 20000);
    CREDO_AEQUALIS_S32 (fixus_coge(V, X, XX), X);
    CREDO_AEQUALIS_S32 (fixus_coge(XXV, X, XX), XX);
    CREDO_AEQUALIS_S32 (fixus_coge(XV, X, XX), XV);
    CREDO_AEQUALIS_S32 (fixus_misce(C, CC, ZEPHYRUM), C);
    CREDO_AEQUALIS_S32 (fixus_misce(C, CC, UNUM), CC);
    CREDO_AEQUALIS_S32 (fixus_misce(C, CC, UNUM / II), CL);
    CREDO_AEQUALIS_S32 (fixus_misce(CC, C, UNUM / IV), CLXXV);
    /* gradatio: fines, medium, numquam decrescit */
    CREDO_AEQUALIS_S32 (fixus_gradatio(C, CC, L), ZEPHYRUM);
    CREDO_AEQUALIS_S32 (fixus_gradatio(C, CC, C), ZEPHYRUM);
    CREDO_AEQUALIS_S32 (fixus_gradatio(C, CC, CC), UNUM);
    CREDO_AEQUALIS_S32 (fixus_gradatio(C, CC, CCC), UNUM);
    CREDO_AEQUALIS_S32 (fixus_gradatio(C, CC, CL), UNUM / II);
    per (k = ZEPHYRUM; k <= M; k += X)
    {
        s32 g = fixus_gradatio(C, DCCC, k);

        CREDO_VERUM (g >= prior);
        prior = g;
    }
    /* lenis: prope fines tardior quam recta */
    CREDO_VERUM (fixus_gradatio(ZEPHYRUM, M, C) < UNUM / X);
    CREDO_VERUM (fixus_gradatio(ZEPHYRUM, M, CM) > (UNUM * IX) / X);
    /* radix: quadrata exacta et pavimentum */
    CREDO_AEQUALIS_I32 (fixus_radix(ZEPHYRUM), ZEPHYRUM);
    CREDO_AEQUALIS_I32 (fixus_radix(I), I);
    CREDO_AEQUALIS_I32 (fixus_radix(144), XII);
    CREDO_AEQUALIS_I32 (fixus_radix(143), XI);
    CREDO_AEQUALIS_I32 (fixus_radix(145), XII);
    CREDO_AEQUALIS_I32 (fixus_radix((i64)UNUM * UNUM), UNUM);
    CREDO_AEQUALIS_I32 (fixus_radix((i64)3000000000u * 3000000000u),
        3000000000u);
    CREDO_AEQUALIS_S32 ((s32)fixus_octetus(ZEPHYRUM), ZEPHYRUM);
    CREDO_AEQUALIS_S32 ((s32)fixus_octetus(UNUM), CCLV);
    CREDO_AEQUALIS_S32 ((s32)fixus_octetus(UNUM / II), CXXVIII);
    CREDO_AEQUALIS_S32 ((s32)fixus_octetus(-V), ZEPHYRUM);
    CREDO_AEQUALIS_S32 ((s32)fixus_octetus(UNUM * II), CCLV);
}

interior vacuum
_sectio_fortuitum (
    CredoContextus* c)
{
    i32 k;
    s32 summa    = ZEPHYRUM;
    i32 diversa  = ZEPHYRUM;
    s32 minimum  = UNUM;
    s32 maximum  = ZEPHYRUM;

    (vacuum)c;
    CREDO_AEQUALIS_I32 (fixus_dispersio(III, V, VII),
        fixus_dispersio(III, V, VII));
    CREDO_VERUM (fixus_dispersio(III, V, VII)
        != fixus_dispersio(V, III, VII));
    CREDO_VERUM (fixus_dispersio(III, V, VII)
        != fixus_dispersio(III, V, VIII));
    per (k = ZEPHYRUM; k < M; k++)
    {
        s32 f = fixus_fortuitum(k, k * III + I, XI);

        CREDO_VERUM (f >= ZEPHYRUM && f < UNUM);
        summa    += f / M;
        minimum  = f < minimum ? f : minimum;
        maximum  = f > maximum ? f : maximum;
        si (f != fixus_fortuitum(k + I, k * III + I, XI))
        {
            diversa++;
        }
    }
    /* medium prope dimidium; fines ambo tanguntur */
    CREDO_VERUM (summa > (UNUM * XLV) / C && summa < (UNUM * LV) / C);
    CREDO_VERUM (minimum < UNUM / XX);
    CREDO_VERUM (maximum > (UNUM * XIX) / XX);
    CREDO_VERUM (diversa > CMXC);
}

interior vacuum
_sectio_strepitus (
    CredoContextus* c)
{
    s32 x;
    s32 maxima_differentia  = ZEPHYRUM;
    s32 minimum             = UNUM;
    s32 maximum             = ZEPHYRUM;

    (vacuum)c;
    per (x = ZEPHYRUM; x < UNUM; x += 97)
    {
        s32 a = fixus_strepitus(x, (x * VII) % UNUM, IV, V);
        s32 b = fixus_strepitus(x + XX < UNUM ? x + XX : x,
            (x * VII) % UNUM, IV, V);
        s32 m = fixus_moles(x, (x * V) % UNUM, III, IV, IX);
        s32 d = a > b ? a - b : b - a;

        CREDO_VERUM (a >= ZEPHYRUM && a < UNUM);
        CREDO_VERUM (m >= ZEPHYRUM && m < UNUM);
        maxima_differentia = d > maxima_differentia ? d
            : maxima_differentia;
        minimum = a < minimum ? a : minimum;
        maximum = a > maximum ? a : maximum;
    }
    /* continuus: gradus XX (pars 3277 tegulae) parum mutat */
    CREDO_VERUM (maxima_differentia < UNUM / C);
    CREDO_VERUM (maximum - minimum > UNUM / II);
    /* repetit: margo dexter sinistro continuatur, imus summo */
    per (x = ZEPHYRUM; x < UNUM; x += 1001)
    {
        s32 d = fixus_strepitus(ZEPHYRUM, x, IV, V)
            - fixus_strepitus(UNUM - I, x, IV, V);
        s32 e = fixus_strepitus(x, ZEPHYRUM, IV, V)
            - fixus_strepitus(x, UNUM - I, IV, V);

        CREDO_VERUM (d > -UNUM / M && d < UNUM / M);
        CREDO_VERUM (e > -UNUM / M && e < UNUM / M);
    }
    /* semen aliud, strepitus alius; periodus maior, mutatio crebrior */
    CREDO_VERUM (fixus_strepitus(UNUM / III, UNUM / VII, IV, V)
        != fixus_strepitus(UNUM / III, UNUM / VII, IV, VI));
}

interior vacuum
_sectio_cellulae (
    CredoContextus* c)
{
    s32 x;
    i32 signa_diversa  = ZEPHYRUM;
    i32 signum_prius   = 0xFFFFFFFFu;

    (vacuum)c;
    per (x = ZEPHYRUM; x < UNUM; x += 211)
    {
        s32 prima;
        s32 secunda;
        i32 signum;
        s32 a_x;
        s32 a_y;
        i32 longitudo;

        fixus_cellulae(x, (x * XIII) % UNUM, VIII, III, &prima,
            &secunda, &signum, &a_x, &a_y);
        CREDO_VERUM (prima >= ZEPHYRUM && prima <= secunda);
        /* punctum in quaque cellula: proximum numquam ultra
         * diagonalem cellulae et dimidium */
        CREDO_VERUM (prima < (UNUM * III) / II);
        CREDO_VERUM (signum < VIII * VIII);
        /* vector a puncto proximo tam longus quam distantia */
        longitudo = fixus_radix((i64)((s64)a_x * a_x + (s64)a_y * a_y));
        CREDO_VERUM ((s32)longitudo - prima >= -II
            && (s32)longitudo - prima <= II);
        si (signum != signum_prius)
        {
            signa_diversa++;
        }
        signum_prius = signum;
    }
    CREDO_VERUM (signa_diversa > XL);
    /* repetit: trans marginem cellula eadem et distantia continua */
    per (x = ZEPHYRUM; x < UNUM; x += 1777)
    {
        s32 prima_a;
        s32 prima_b;
        s32 secunda;
        i32 signum_a;
        i32 signum_b;
        s32 a_x;
        s32 a_y;

        fixus_cellulae(ZEPHYRUM, x, VIII, III, &prima_a, &secunda,
            &signum_a, &a_x, &a_y);
        fixus_cellulae(UNUM - I, x, VIII, III, &prima_b, &secunda,
            &signum_b, &a_x, &a_y);
        CREDO_VERUM (prima_a - prima_b > -XXXII
            && prima_a - prima_b < XXXII);
    }
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "ratio", _sectio_ratio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "fortuitum", _sectio_fortuitum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "strepitus", _sectio_strepitus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "cellulae", _sectio_cellulae, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("fixus", SECTIONES);
}
