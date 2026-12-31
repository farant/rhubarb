/* probatio_strues.c - strues: strata alterna, cavum sub duro, frons
 * foras crescens, recusationes. */

#include "latina.h"
#include "credo.h"
#include "strues.h"

interior vacuum
_sectio_strata (
    CredoContextus* c)
{
    Strues s;
       i32 n;
       i32 k;

    (vacuum)c;
    per (n = I; n <= STRUES_STRATA_MAXIMA; n++)
    {
        CREDO_NECESSE (strues_alternare(&s, 20.0f, n, 0.5f, 0.55f, 0.2f,
            -0.2f, 3.0f));
        CREDO_AEQUALIS_I32 (s.numerus, n);
        CREDO_VERUM (s.strata[ZEPHYRUM].imum == 0.0f);
        CREDO_VERUM (s.strata[n - I].summum == 20.0f);
        per (k = ZEPHYRUM; k < n; k++)
        {
            CREDO_VERUM (s.strata[k].summum > s.strata[k].imum);
            CREDO_VERUM (k == ZEPHYRUM
                || s.strata[k].imum == s.strata[k - I].summum);
            /* summum durum est, deinde alterna */
            CREDO_VERUM ((s.strata[k].durities >= STRUES_DURITIES_DURI)
                == (((n - I - k) & I) == ZEPHYRUM));
        }
    }
    CREDO_NECESSE (strues_alternare(&s, 20.0f, II, 0.5f, 0.55f, 0.2f,
        0.0f, 3.0f));
    CREDO_AEQUALIS_S32 (strues_stratum(&s, -5.0f), ZEPHYRUM);
    CREDO_AEQUALIS_S32 (strues_stratum(&s, 1.0f), ZEPHYRUM);
    CREDO_AEQUALIS_S32 (strues_stratum(&s, 19.0f), I);
    CREDO_AEQUALIS_S32 (strues_stratum(&s, 99.0f), I);
}

interior vacuum
_sectio_frons (
    CredoContextus* c)
{
    Strues s;
       f32 y;
       f32 prior;
       f32 limes;

    (vacuum)c;
    /* murus: a crista (0) deorsum semper foras */
    CREDO_NECESSE (strues_alternare(&s, 20.0f, I, 0.5f, 0.55f, 0.2f,
        -0.2f, 3.0f));
    CREDO_VERUM (strues_frons(&s, ZEPHYRUM, 20.0f) == 0.0f);
    prior = 0.0f;
    per (y = 19.0f; y >= 0.0f; y -= 1.0f)
    {
        CREDO_VERUM (strues_frons(&s, ZEPHYRUM, y) > prior);
        prior = strues_frons(&s, ZEPHYRUM, y);
    }
    /* infra pedem frons eadem manet */
    CREDO_VERUM (strues_frons(&s, ZEPHYRUM, -4.0f)
        == strues_frons(&s, ZEPHYRUM, 0.0f));

    /* pileus: molle sub duro recedit, ad pedem ultra id prodit */
    CREDO_NECESSE (strues_alternare(&s, 20.0f, II, 0.5f, 0.55f, 0.1f,
        0.0f, 3.0f));
    limes = s.strata[I].imum;
    CREDO_VERUM (s.strata[ZEPHYRUM].cavum == 3.0f);
    CREDO_VERUM (strues_frons(&s, I, limes) - strues_frons(&s, ZEPHYRUM,
        limes) > 2.99f);
    CREDO_VERUM (strues_frons(&s, ZEPHYRUM, 0.0f) > strues_frons(&s, I,
        limes));

    /* sine differentia duritiei cavum nullum est */
    CREDO_NECESSE (strues_alternare(&s, 20.0f, II, 0.5f, 0.5f, 0.5f,
        0.0f, 3.0f));
    CREDO_VERUM (s.strata[ZEPHYRUM].cavum == 0.0f);

    /* gradus: crepido super durum medium */
    CREDO_NECESSE (strues_alternare(&s, 20.0f, III, 0.5f, 0.55f, 0.2f,
        0.0f, 3.0f));
    limes = s.strata[I].imum;
    CREDO_VERUM (strues_frons(&s, ZEPHYRUM, limes) > strues_frons(&s,
        I, limes) + 0.5f);
}

interior vacuum
_sectio_prava (
    CredoContextus* c)
{
    Strues s;

    (vacuum)c;
    CREDO_FALSUM (strues_alternare(NIHIL, 20.0f, I, 0.5f, 0.5f, 0.2f,
        0.0f, 1.0f));
    CREDO_FALSUM (strues_alternare(&s, 0.0f, I, 0.5f, 0.5f, 0.2f, 0.0f,
        1.0f));
    CREDO_FALSUM (strues_alternare(&s, 20.0f, ZEPHYRUM, 0.5f, 0.5f,
        0.2f, 0.0f, 1.0f));
    CREDO_FALSUM (strues_alternare(&s, 20.0f, STRUES_STRATA_MAXIMA + I,
        0.5f, 0.5f, 0.2f, 0.0f, 1.0f));
    CREDO_AEQUALIS_S32 (strues_stratum(NIHIL, 1.0f), -I);
    CREDO_NECESSE (strues_alternare(&s, 20.0f, I, 0.5f, 0.55f, 0.2f,
        -0.2f, 1.0f));
    CREDO_VERUM (strues_frons(&s, -I, 1.0f) == 0.0f);
    CREDO_VERUM (strues_frons(&s, I, 1.0f) == 0.0f);
    CREDO_VERUM (strues_durities(&s, I, 1.0f) == 0.0f);
    CREDO_VERUM (strues_durities(&s, ZEPHYRUM, 0.0f)
        > strues_durities(&s, ZEPHYRUM, 20.0f));
    CREDO_VERUM (strues_declivitas(0.1f) > strues_declivitas(0.3f));
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "strata", _sectio_strata, NIHIL, NIHIL, NIHIL, NIHIL },
    { "frons", _sectio_frons, NIHIL, NIHIL, NIHIL, NIHIL },
    { "prava", _sectio_prava, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("strues", SECTIONES);
}
