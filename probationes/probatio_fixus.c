/* probatio_fixus.c - ratio in puncto fixo: producta, gradatio,
 * fortuitum, radix, strepitus et cellulae repetentes. */

#include "latina.h"
#include "credo.h"
#include "fixus.h"

#define UNUM  FIXUS_UNUM

/* forma tarda: bitum quodque seorsum */
interior i32
_radix_bitatim (
    i64 v)
{
    i64 r    = ZEPHYRUM;
    i64 bit  = (i64)I << 62;

    dum (bit != ZEPHYRUM)
    {
        si (v >= r + bit)
        {
            v -= r + bit;
            r = (r >> I) + bit;
        }
        alioquin
        {
            r >>= I;
        }
        bit >>= II;
    }
    redde (i32)r;
}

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
    /* pavimentum verum: r * r <= v < (r + I) * (r + I), circa quadrata
     * et per omnes magnitudines; idem quod radix bitatim quaesita */
    CREDO_AEQUALIS_I32 (fixus_radix(~(i64)ZEPHYRUM), 0xFFFFFFFFu);
    {
        i64 n          = (i64)2463534242u * 2654435761u;
        i32 discordes  = ZEPHYRUM;
        i32 j;

        per (j = ZEPHYRUM; j < 200000u; j++)
        {
            i64 r;
            i32 d;

            n ^= n << XIII;
            n ^= n >> VII;
            n ^= n << XVII;
            r = (n >> 32) >> (j % 32u);
            per (d = ZEPHYRUM; d < III; d++)
            {
                i64 v = r * r + d - (r > ZEPHYRUM ? I : ZEPHYRUM);

                si (fixus_radix(v) != _radix_bitatim(v))
                {
                    discordes++;
                }
            }
            si (fixus_radix(n >> (j % 64u))
                != _radix_bitatim(n >> (j % 64u)))
            {
                discordes++;
            }
        }
        CREDO_AEQUALIS_I32 (discordes, ZEPHYRUM);
    }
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

/* in spatio: cellula et pars, strepitus et cellulae sine repetitione */
interior vacuum
_sectio_spatium (
    CredoContextus* c)
{
    s32 cella[III];
    s32 pars[III];
    s32 altera[III];
    s32 finis[III];
    s32 a[III];
    s32 prima;
    s32 secunda;
    s32 prior;
    i32 signum;
    i32 aliud;
    i32 summa    = ZEPHYRUM;
    i32 varia    = ZEPHYRUM;
    s32 minimum  = UNUM;
    s32 maximum  = ZEPHYRUM;
    s32 k;
    s32 j;

    (vacuum)c;
    /* cellula et pars: negativa DEORSUM rotundantur */
    fixus_cellam(XXV, X, &cella[ZEPHYRUM], &pars[ZEPHYRUM]);
    CREDO_AEQUALIS_S32 (cella[ZEPHYRUM], II);
    CREDO_AEQUALIS_S32 (pars[ZEPHYRUM], UNUM / II);
    fixus_cellam(-I, X, &cella[ZEPHYRUM], &pars[ZEPHYRUM]);
    CREDO_AEQUALIS_S32 (cella[ZEPHYRUM], -I);
    CREDO_AEQUALIS_S32 (pars[ZEPHYRUM], (UNUM * IX) / X);
    fixus_cellam(-X, X, &cella[ZEPHYRUM], &pars[ZEPHYRUM]);
    CREDO_AEQUALIS_S32 (cella[ZEPHYRUM], -I);
    CREDO_AEQUALIS_S32 (pars[ZEPHYRUM], ZEPHYRUM);
    fixus_cellam(ZEPHYRUM, X, &cella[ZEPHYRUM], &pars[ZEPHYRUM]);
    CREDO_AEQUALIS_S32 (cella[ZEPHYRUM], ZEPHYRUM);
    CREDO_AEQUALIS_S32 (pars[ZEPHYRUM], ZEPHYRUM);
    /* latus pravum ut I sumitur */
    fixus_cellam(VII, ZEPHYRUM, &cella[ZEPHYRUM], &pars[ZEPHYRUM]);
    CREDO_AEQUALIS_S32 (cella[ZEPHYRUM], VII);
    per (k = -L; k < L; k++)
    {
        fixus_cellam(k, VII, &cella[ZEPHYRUM], &pars[ZEPHYRUM]);
        CREDO_VERUM (pars[ZEPHYRUM] >= ZEPHYRUM
            && pars[ZEPHYRUM] < UNUM);
        CREDO_VERUM (cella[ZEPHYRUM] * VII <= k
            && cella[ZEPHYRUM] * VII + VII > k);
    }

    /* dispersio: quaeque coordinata et semen aliquid mutat */
    signum = fixus_dispersio_spatii(I, II, III, IV);
    CREDO_VERUM (fixus_dispersio_spatii(I, II, III, IV) == signum);
    CREDO_VERUM (fixus_dispersio_spatii(II, II, III, IV) != signum);
    CREDO_VERUM (fixus_dispersio_spatii(I, III, III, IV) != signum);
    CREDO_VERUM (fixus_dispersio_spatii(I, II, IV, IV) != signum);
    CREDO_VERUM (fixus_dispersio_spatii(I, II, III, V) != signum);
    CREDO_VERUM (fixus_dispersio_spatii(II, I, III, IV) != signum);
    CREDO_VERUM (fixus_dispersio_spatii(-I, II, III, IV) != signum);

    /* strepitus: in finibus, varius, per marginem cellulae continuus
     * secundum quemque axem, et in angulo valor cellulae ipsius */
    per (k = ZEPHYRUM; k < CC; k++)
    {
        s32 v;

        cella[ZEPHYRUM]  = k - C;
        cella[I]         = (k * VII) % XIII - VI;
        cella[II]        = (k * III) % XI;
        pars[ZEPHYRUM]   = (k * 4099) % UNUM;
        pars[I]          = (k * 7001) % UNUM;
        pars[II]         = (k * 911) % UNUM;
        v                = fixus_strepitus_spatii(cella, pars, V);
        CREDO_VERUM (v >= ZEPHYRUM && v < UNUM);
        minimum = v < minimum ? v : minimum;
        maximum = v > maximum ? v : maximum;
        per (j = ZEPHYRUM; j < III; j++)
        {
            s32 hic;
            s32 illic;

            altera[ZEPHYRUM]  = cella[ZEPHYRUM];
            altera[I]         = cella[I];
            altera[II]        = cella[II];
            finis[ZEPHYRUM]   = pars[ZEPHYRUM];
            finis[I]          = pars[I];
            finis[II]         = pars[II];
            finis[j]          = UNUM - I;
            hic = fixus_strepitus_spatii(altera, finis,
                V);
            altera[j]++;
            finis[j]  = ZEPHYRUM;
            illic     = fixus_strepitus_spatii(altera, finis, V);
            CREDO_VERUM (hic - illic < XVI && illic - hic < XVI);
        }
        si (fixus_strepitus_spatii(cella, pars, VI) != v)
        {
            varia++;
        }
    }
    CREDO_VERUM (minimum < UNUM / V && maximum > (UNUM * IV) / V);
    CREDO_VERUM (varia > CXC);
    cella[ZEPHYRUM]  = III;
    cella[I]         = -IV;
    cella[II]        = V;
    pars[ZEPHYRUM]   = pars[I] = pars[II] = ZEPHYRUM;
    CREDO_AEQUALIS_S32 (fixus_strepitus_spatii(cella, pars, IX),
        (s32)(fixus_dispersio_spatii(III, -IV, V, IX) >> XVI));

    /* cellulae: prima non maior secunda; vector tam longus quam
     * prima; per marginem cellulae continuae; signum per granum idem
     * et inter grana varium */
    varia = ZEPHYRUM;
    prior = ZEPHYRUM;
    aliud = ZEPHYRUM;
    per (k = ZEPHYRUM; k < CCC; k++)
    {
        s32 p_x = k * 997 - 100000;
        i64 longitudo;

        fixus_cellam(p_x, 4096, &cella[ZEPHYRUM], &pars[ZEPHYRUM]);
        fixus_cellam(k * 13 - 700, 4096, &cella[I], &pars[I]);
        fixus_cellam(5000 - k * 29, 4096, &cella[II], &pars[II]);
        fixus_cellulae_spatii(cella, pars, XI, &prima, &secunda,
            &signum, a);
        CREDO_VERUM (prima >= ZEPHYRUM && prima <= secunda);
        /* punctum proximum numquam ultra diagonalem cellulae */
        CREDO_VERUM (prima < (UNUM * CLXXIV) / C);
        longitudo = (i64)((s64)a[ZEPHYRUM] * a[ZEPHYRUM]
            + (s64)a[I] * a[I] + (s64)a[II] * a[II]);
        CREDO_AEQUALIS_S32 ((s32)fixus_radix(longitudo), prima);
        si (k > ZEPHYRUM)
        {
            /* gressus 997 / 4096 cellulae: distantia non plus
             * mutatur */
            CREDO_VERUM (prima - prior < UNUM / III
                && prior - prima < UNUM / III);
            si (signum != aliud)
            {
                varia++;
            }
        }
        prior = prima;
        aliud = signum;
        summa += (i32)prima + (i32)(secunda >> III) + (signum >> XX);
    }
    /* CCC gressus circa LXXIII cellulas transeunt: grana multa, sed
     * signum per plures gressus manet */
    CREDO_VERUM (varia > XL && varia < CCL);
    /* per marginem cellulae: idem locus ex utraque parte dictus */
    per (k = ZEPHYRUM; k < L; k++)
    {
        s32 altera_prima;
        s32 altera_secunda;

        cella[ZEPHYRUM]  = k - XXV;
        cella[I]         = k;
        cella[II]        = -k;
        pars[ZEPHYRUM]   = UNUM - I;
        pars[I]          = (k * 1303) % UNUM;
        pars[II]         = (k * 2203) % UNUM;
        fixus_cellulae_spatii(cella, pars, XI, &prima, &secunda,
            &signum, a);
        cella[ZEPHYRUM]++;
        pars[ZEPHYRUM] = ZEPHYRUM;
        fixus_cellulae_spatii(cella, pars, XI, &altera_prima,
            &altera_secunda, &aliud, a);
        CREDO_VERUM (prima - altera_prima < IV
            && altera_prima - prima < IV);
        CREDO_VERUM (secunda - altera_secunda < IV
            && altera_secunda - secunda < IV);
        CREDO_VERUM (signum == aliud || secunda - prima < VIII);
    }
    /* VECTOR a puncto grani AD locum ducit: locus dimidio vectoris
     * retro motus dimidia distantia a grano eodem abest */
    per (k = ZEPHYRUM; k < XX; k++)
    {
        s32 locus[III];
        s32 altera_prima;
        s32 altera_secunda;
        s32 j;

        locus[ZEPHYRUM]  = k * 70001 - 500000;
        locus[I]         = 300000 - k * 41231;
        locus[II]        = k * 9973 + 1234;
        per (j = ZEPHYRUM; j < III; j++)
        {
            fixus_cellam(locus[j], UNUM, &cella[j], &pars[j]);
        }
        fixus_cellulae_spatii(cella, pars, XI, &prima, &secunda,
            &signum, a);
        per (j = ZEPHYRUM; j < III; j++)
        {
            fixus_cellam(locus[j] - a[j] / II, UNUM, &cella[j],
                &pars[j]);
        }
        fixus_cellulae_spatii(cella, pars, XI, &altera_prima,
            &altera_secunda, &aliud, a);
        CREDO_VERUM (signum == aliud);
        CREDO_VERUM (altera_prima - prima / II < VIII
            && prima / II - altera_prima < VIII);
    }
    /* semen aliud: grana alia */
    cella[ZEPHYRUM]  = cella[I] = cella[II] = ZEPHYRUM;
    pars[ZEPHYRUM]   = pars[I] = pars[II] = UNUM / II;
    fixus_cellulae_spatii(cella, pars, XI, &prima, &secunda, &signum,
        a);
    fixus_cellulae_spatii(cella, pars, XII, &prior, &secunda, &aliud,
        a);
    CREDO_VERUM (signum != aliud);
    /* DIGESTUM FIXUM: idem in omni machina */
    CREDO_AEQUALIS_I32 (summa, 13177581u);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "ratio", _sectio_ratio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "fortuitum", _sectio_fortuitum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "strepitus", _sectio_strepitus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "cellulae", _sectio_cellulae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "spatium", _sectio_spatium, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("fixus", SECTIONES);
}
