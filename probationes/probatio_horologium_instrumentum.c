/* probatio_horologium_instrumentum.c - quae bin/ferramenta horologium
 * agit: numeros decimales legere et scribere, nunc, differentia, minor,
 * quotiens (horologium_instrumentum.h). Formae probatae eae sunt quas
 * scripta suitarum vocant, ubi olim 'bc' erat. */
#include "latina.h"
#include "horologium_instrumentum.h"
#include "credo.h"
#include <string.h>

#define NUNC_FIXUM  ((s64)1234567890)

/* verba exsequitur; statum reddit, textum in 'exitus' */
interior s32
_exsequi (
                        integer   numerus,
    constans character* constans* verba,
                      character*  exitus)
{
    constans character* causa;

    redde horologium_instrumentum_exsequi(numerus, verba, NUNC_FIXUM,
        exitus, &causa);
}

interior b32
_idem (
    constans character* textus,
    constans character* exspectatus)
{
    redde strcmp(textus, exspectatus) == ZEPHYRUM;
}

interior vacuum
_sectio_legere (
    CredoContextus* c)
{
    s64 valor;

    (vacuum)c;
    CREDO_VERUM(horologium_numerum_legere("12.5", &valor));
    CREDO_VERUM(valor == (s64)12500000);
    CREDO_VERUM(horologium_numerum_legere("7", &valor));
    CREDO_VERUM(valor == (s64)7000000);
    /* forma 'bc': sine zephyro ante punctum */
    CREDO_VERUM(horologium_numerum_legere(".74423", &valor));
    CREDO_VERUM(valor == (s64)744230);
    CREDO_VERUM(horologium_numerum_legere("-0.25", &valor));
    CREDO_VERUM(valor == (s64)-250000);
    CREDO_VERUM(horologium_numerum_legere("3.", &valor));
    CREDO_VERUM(valor == (s64)3000000);
    /* digiti post sextum absciduntur */
    CREDO_VERUM(horologium_numerum_legere("0.1234569", &valor));
    CREDO_VERUM(valor == (s64)123456);
    /* forma 'perl' temporis epochae: decem digiti integri */
    CREDO_VERUM(horologium_numerum_legere("1765500000.12345", &valor));
    CREDO_VERUM(valor == (s64)1765500000 * (s64)1000000 + (s64)123450);
}

interior vacuum
_sectio_legere_recusat (
    CredoContextus* c)
{
    constans character* constans mala[] = {
        "", ".", "-", "abc", "1.2.3", "1e5", " 1", "1 ", "1,5",
        "123456789012"
    };
    integer index;
        s64 valor;

    (vacuum)c;
    per (index = ZEPHYRUM; index < X; index++)
    {
        CREDO_FALSUM(horologium_numerum_legere(mala[index], &valor));
    }
    CREDO_FALSUM(horologium_numerum_legere(NIHIL, &valor));
}

interior vacuum
_sectio_scribere (
    CredoContextus* c)
{
    character alveus[HOROLOGIUM_EXITUS_MAXIMUS];

    (vacuum)c;
    horologium_numerum_scribere((s64)744230, VI, alveus);
    CREDO_VERUM(_idem(alveus, "0.744230"));
    horologium_numerum_scribere((s64)-250000, VI, alveus);
    CREDO_VERUM(_idem(alveus, "-0.250000"));
    horologium_numerum_scribere((s64)12345678, I, alveus);
    CREDO_VERUM(_idem(alveus, "12.3"));
    horologium_numerum_scribere((s64)12999999, ZEPHYRUM, alveus);
    CREDO_VERUM(_idem(alveus, "12"));
    horologium_numerum_scribere((s64)5, VI, alveus);
    CREDO_VERUM(_idem(alveus, "0.000005"));
    horologium_numerum_scribere((s64)ZEPHYRUM, VI, alveus);
    CREDO_VERUM(_idem(alveus, "0.000000"));
}

interior vacuum
_sectio_nunc (
    CredoContextus* c)
{
    constans character* constans nunc[]     = { "nunc" };
    constans character* constans nunc_ms[]  = { "nunc", "-ms" };
    constans character* constans malum[]    = { "nunc", "-x" };
             character exitus[HOROLOGIUM_EXITUS_MAXIMUS];
                   s64 valor;

    (vacuum)c;
    CREDO_AEQUALIS_S32(_exsequi(I, nunc, exitus),
        HOROLOGIUM_INSTRUMENTUM_BENE);
    CREDO_VERUM(_idem(exitus, "1234.567890\n"));
    CREDO_AEQUALIS_S32(_exsequi(II, nunc_ms, exitus),
        HOROLOGIUM_INSTRUMENTUM_BENE);
    CREDO_VERUM(_idem(exitus, "1234567\n"));
    CREDO_AEQUALIS_S32(_exsequi(II, malum, exitus),
        HOROLOGIUM_INSTRUMENTUM_USUS);
    CREDO_VERUM(_idem(exitus, ""));
    /* quod 'nunc' scribit, 'legere' accipit (sine linea nova) */
    CREDO_VERUM(horologium_numerum_legere("1234.567890", &valor));
    CREDO_VERUM(valor == NUNC_FIXUM);
}

interior vacuum
_sectio_differentia (
    CredoContextus* c)
{
    constans character* constans duo[]   =
        { "differentia", "10.5", "3.25" };
    constans character* constans tria[]  =
        { "differentia", "100", "60.5", "30.25" };
    constans character* constans neg[]   =
        { "differentia", "1", "2.5" };
    constans character* constans unum[]  = { "differentia", "1" };
    constans character* constans mala[]  =
        { "differentia", "1", "x" };
             character exitus[HOROLOGIUM_EXITUS_MAXIMUS];

    (vacuum)c;
    CREDO_AEQUALIS_S32(_exsequi(III, duo, exitus),
        HOROLOGIUM_INSTRUMENTUM_BENE);
    CREDO_VERUM(_idem(exitus, "7.250000\n"));
    /* totum - compilatio - cursus (compile_tests.sh praevolatus) */
    CREDO_AEQUALIS_S32(_exsequi(IV, tria, exitus),
        HOROLOGIUM_INSTRUMENTUM_BENE);
    CREDO_VERUM(_idem(exitus, "9.250000\n"));
    CREDO_AEQUALIS_S32(_exsequi(III, neg, exitus),
        HOROLOGIUM_INSTRUMENTUM_BENE);
    CREDO_VERUM(_idem(exitus, "-1.500000\n"));
    CREDO_AEQUALIS_S32(_exsequi(II, unum, exitus),
        HOROLOGIUM_INSTRUMENTUM_USUS);
    CREDO_AEQUALIS_S32(_exsequi(III, mala, exitus),
        HOROLOGIUM_INSTRUMENTUM_USUS);
    CREDO_VERUM(_idem(exitus, ""));
}

interior vacuum
_sectio_minor (
    CredoContextus* c)
{
    constans character* constans verum[]  = { "minor", "3.9", "4" };
    constans character* constans par[]    = { "minor", "4", "4.0" };
    constans character* constans falsum[]  =
        { "minor", "0.1", "0.09" };
    constans character* constans neg[]    = { "minor", "-1", "0" };
    constans character* constans malum[]  = { "minor", "1" };
             character exitus[HOROLOGIUM_EXITUS_MAXIMUS];

    (vacuum)c;
    CREDO_AEQUALIS_S32(_exsequi(III, verum, exitus),
        HOROLOGIUM_INSTRUMENTUM_BENE);
    CREDO_VERUM(_idem(exitus, ""));
    CREDO_AEQUALIS_S32(_exsequi(III, par, exitus),
        HOROLOGIUM_INSTRUMENTUM_NON);
    CREDO_AEQUALIS_S32(_exsequi(III, falsum, exitus),
        HOROLOGIUM_INSTRUMENTUM_NON);
    CREDO_AEQUALIS_S32(_exsequi(III, neg, exitus),
        HOROLOGIUM_INSTRUMENTUM_BENE);
    CREDO_AEQUALIS_S32(_exsequi(II, malum, exitus),
        HOROLOGIUM_INSTRUMENTUM_USUS);
}

interior vacuum
_sectio_quotiens (
    CredoContextus* c)
{
    constans character* constans mb[]      =
        { "quotiens", "104857600", "1048576" };
    constans character* constans tertia[]  =
        { "quotiens", "1", "3", "6" };
    constans character* constans celer[]   =
        { "quotiens", "100.0", "0.8", "1" };
    constans character* constans neg[]     =
        { "quotiens", "-1", "4", "2" };
    constans character* constans nihil[]   =
        { "quotiens", "-0.001", "4", "1" };
    constans character* constans integ[]   =
        { "quotiens", "7", "2", "0" };
    constans character* constans nullus[]    =
        { "quotiens", "1", "0" };
    constans character* constans digiti[]  =
        { "quotiens", "1", "2", "7" };
             character exitus[HOROLOGIUM_EXITUS_MAXIMUS];

    (vacuum)c;
    /* magnitudo plagulae in MiB (run_benchmark.sh) */
    CREDO_AEQUALIS_S32(_exsequi(III, mb, exitus),
        HOROLOGIUM_INSTRUMENTUM_BENE);
    CREDO_VERUM(_idem(exitus, "100.0\n"));
    CREDO_AEQUALIS_S32(_exsequi(IV, tertia, exitus),
        HOROLOGIUM_INSTRUMENTUM_BENE);
    CREDO_VERUM(_idem(exitus, "0.333333\n"));
    CREDO_AEQUALIS_S32(_exsequi(IV, celer, exitus),
        HOROLOGIUM_INSTRUMENTUM_BENE);
    CREDO_VERUM(_idem(exitus, "125.0\n"));
    CREDO_AEQUALIS_S32(_exsequi(IV, neg, exitus),
        HOROLOGIUM_INSTRUMENTUM_BENE);
    CREDO_VERUM(_idem(exitus, "-0.25\n"));
    /* quod ad zephyrum absciditur signum non fert */
    CREDO_AEQUALIS_S32(_exsequi(IV, nihil, exitus),
        HOROLOGIUM_INSTRUMENTUM_BENE);
    CREDO_VERUM(_idem(exitus, "0.0\n"));
    CREDO_AEQUALIS_S32(_exsequi(IV, integ, exitus),
        HOROLOGIUM_INSTRUMENTUM_BENE);
    CREDO_VERUM(_idem(exitus, "3\n"));
    CREDO_AEQUALIS_S32(_exsequi(III, nullus, exitus),
        HOROLOGIUM_INSTRUMENTUM_USUS);
    CREDO_AEQUALIS_S32(_exsequi(IV, digiti, exitus),
        HOROLOGIUM_INSTRUMENTUM_USUS);
}

interior vacuum
_sectio_verba (
    CredoContextus* c)
{
    constans character* constans ignotum[]    = { "computa", "1" };
    constans character* constans cum_causa[]  = { "minor", "a", "b" };
    constans character* causa;
             character  exitus[HOROLOGIUM_EXITUS_MAXIMUS];

    (vacuum)c;
    CREDO_AEQUALIS_S32(_exsequi(II, ignotum, exitus),
        HOROLOGIUM_INSTRUMENTUM_USUS);
    CREDO_AEQUALIS_S32(_exsequi(ZEPHYRUM, ignotum, exitus),
        HOROLOGIUM_INSTRUMENTUM_USUS);
    causa = NIHIL;
    CREDO_AEQUALIS_S32(horologium_instrumentum_exsequi(III, cum_causa,
        NUNC_FIXUM, exitus, &causa), HOROLOGIUM_INSTRUMENTUM_USUS);
    CREDO_VERUM(causa != NIHIL);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "legere", _sectio_legere, NIHIL, NIHIL, NIHIL, NIHIL },
    { "legere recusat", _sectio_legere_recusat, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "scribere", _sectio_scribere, NIHIL, NIHIL, NIHIL, NIHIL },
    { "nunc", _sectio_nunc, NIHIL, NIHIL, NIHIL, NIHIL },
    { "differentia", _sectio_differentia, NIHIL, NIHIL, NIHIL, NIHIL },
    { "minor", _sectio_minor, NIHIL, NIHIL, NIHIL, NIHIL },
    { "quotiens", _sectio_quotiens, NIHIL, NIHIL, NIHIL, NIHIL },
    { "verba", _sectio_verba, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("horologium_instrumentum", SECTIONES);
}
