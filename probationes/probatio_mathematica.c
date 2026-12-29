/* probatio_mathematica.c - sinus, cosinus, arcus tangens, potentia,
 * exponentialis, logarithmus: valores, casus speciales, et BITA eadem
 * in omni machina. */

#include "latina.h"
#include "credo.h"
#include "mathematica.h"
#include <string.h>

/* Friatio cursus friationis (_friare): eadem in MSVC, gcc, clang.
 * Mutata = MUNDI GENITI MUTANTUR: non hic corrigatur nisi id volumus */
#define FRIATIO_ALTUM   0xCA8B0BC8UL
#define FRIATIO_IMUM    0xBD78957CUL
#define CURSUS_NUMERUS  20000

nomen structura {
    f64 a;
    f64 b;
    f64 c;
} Terna;

nomen structura {
    f64 a;
    f64 b;
} Bina;

interior i64
_bita (
    f64 x)
{
    i64 b;

    memcpy(&b, &x, magnitudo(b));
    redde b;
}

interior f64
_ex_bitis (
    i64 b)
{
    f64 x;

    memcpy(&x, &b, magnitudo(x));
    redde x;
}

interior f64
_infinitum (
    vacuum)
{
    redde _ex_bitis((i64)0x7FF00000UL << XXXII);
}

interior b32
_non_numerus (
    f64 x)
{
    redde x != x;
}

/* valores per rationem exactam computati (CC bita et ultra), deinde ad
 * f64 proximum rotundati */
interior vacuum
_sectio_valores (
    CredoContextus* c)
{
    /* angulus, sinus, cosinus */
    hic_manens constans Terna ANGULI[] = {
        { 0.5, 0.479425538604203, 0.8775825618903728 },
        { 1.0, 0.8414709848078965, 0.5403023058681398 },
        { -2.0, -0.9092974268256817, -0.4161468365471424 },
        { 3.0, 0.1411200080598672, -0.9899924966004454 },
        { 0.7853981633974483, 0.7071067811865475, 0.7071067811865476 },
        { 1.5707963267948966, 1.0, 6.123233995736766e-17 },
        { 3.141592653589793, 1.2246467991473532e-16, -1.0 },
        { 6.283185307179586, -2.4492935982947064e-16, 1.0 },
        { 100.0, -0.5063656411097588, 0.8623188722876839 },
        { -12345.678, 0.7040813137533816, 0.7101193587160628 },
        { 1048575.9, 0.2346184343169496, 0.9720875424974148 },
        { 1048577.25, 0.9998715270981274, -0.01602901426971236 },
        { 1e10, -0.4875060250875107, 0.873119622676856 },
        { 1e22, -0.8522008497671888, 0.523214785395139 },
        { 1.7976931348623157e308, 0.004961954789184062,
            -0.9999876894265599 }
    };
    /* y, x, arcus */
    hic_manens constans Terna ARCUS[] = {
        { 1.0, 1.0, 0.7853981633974483 },
        { 1.0, 2.0, 0.4636476090008061 },
        { -1.0, 2.0, -0.4636476090008061 },
        { 1.0, -3.0, 2.819842099193151 },
        { -0.25, -0.75, -2.819842099193151 },
        { 3.0, 0.001, 1.570462993473909 },
        { 1e-10, -1.0, 3.141592653489793 },
        { 5.0, 1e300, 5e-300 },
        { 0.03125, 1.0, 0.031239833430268277 },
        { 1e-300, 3e-300, 0.3217505543966422 },
        { 1e300, -2e300, 2.677945044588987 }
    };
    hic_manens constans Bina ELEVATI[] = {
        { 1.0, 2.718281828459045 },
        { -1.0, 0.36787944117144233 },
        { 0.5, 1.6487212707001282 },
        { 10.0, 22026.465794806718 },
        { -20.5, 1.2501528663867426e-09 },
        { 1e-10, 1.0000000001 },
        { 100.25, 3.451610733125924e+43 },
        { 700.0, 1.0142320547350045e+304 },
        { 709.75, 1.7398368732641605e+308 },
        { -708.0, 3.307553003638408e-308 },
        { -740.0, 4.2e-322 }
    };
    hic_manens constans Bina LOGARITHMI[] = {
        { 2.0, 0.6931471805599453 },
        { 10.0, 2.302585092994046 },
        { 0.5, -0.6931471805599453 },
        { 0.1, -2.3025850929940455 },
        { 1.0000001, 9.999999505838704e-08 },
        { 0.9999999, -1.0000000494736474e-07 },
        { 2.718281828459045, 1.0 },
        { 1e-310, -713.8013788281542 },
        { 1e300, 690.7755278982137 },
        { 1.4142135623730951, 0.3465735902799727 }
    };
    /* basis, exponens, potentia */
    hic_manens constans Terna POTENTIAE[] = {
        { 2.0, 0.5, 1.4142135623730951 },
        { 10.0, -3.0, 0.001 },
        { 0.5, 2.2, 0.217637640824031 },
        { 0.21, 0.45454545454545453, 0.4919464843165138 },
        { 1.0000001, 1e7, 2.7182816941320818 },
        { 3.0, 100.0, 5.153775207320113e+47 },
        { 7.5, -150.3, 3.0080989095511995e-132 },
        { 1e-300, 0.5, 1e-150 },
        { 1.5, 1700.0, 2.2653765189682277e+299 },
        { 0.9999999999999999, 1e17, 1.5078657172714957e-05 }
    };
    i32 k;

    (vacuum)c;
    CREDO_GRADUS("sinus et cosinus");
    per (k = ZEPHYRUM; k < magnitudo(ANGULI)
        / magnitudo(ANGULI[0]); k++)
    {
        CREDO_F64_ULP(mathematica_sinus(ANGULI[k].a), ANGULI[k].b, I);
        CREDO_F64_ULP(mathematica_cosinus(ANGULI[k].a), ANGULI[k].c, I);
    }
    CREDO_GRADUS("arcus tangens");
    per (k = ZEPHYRUM; k < magnitudo(ARCUS) / magnitudo(ARCUS[0]); k++)
    {
        CREDO_F64_ULP(
            mathematica_arcus_tangens(ARCUS[k].a, ARCUS[k].b),
            ARCUS[k].c, I);
    }
    CREDO_GRADUS("exponentialis");
    per (k = ZEPHYRUM; k < magnitudo(ELEVATI) / magnitudo(ELEVATI[0]);
         k++)
    {
        CREDO_F64_ULP(mathematica_exponentialis(ELEVATI[k].a),
            ELEVATI[k].b, I);
    }
    CREDO_GRADUS("logarithmus");
    per (k = ZEPHYRUM;
         k < magnitudo(LOGARITHMI) / magnitudo(LOGARITHMI[0]); k++)
    {
        CREDO_F64_ULP(mathematica_logarithmus(LOGARITHMI[k].a),
            LOGARITHMI[k].b, I);
    }
    CREDO_GRADUS("potentia");
    per (k = ZEPHYRUM;
         k < magnitudo(POTENTIAE) / magnitudo(POTENTIAE[0]); k++)
    {
        CREDO_F64_ULP(
            mathematica_potentia(POTENTIAE[k].a, POTENTIAE[k].b),
            POTENTIAE[k].c, I);
    }
}

/* casus ut in norma C (annexum F) */
interior vacuum
_sectio_speciales (
    CredoContextus* c)
{
    f64 inf    = _infinitum();
    f64 nn     = _ex_bitis((i64)0x7FF80000UL << XXXII);
    f64 nulla  = _ex_bitis((i64)0x80000000UL << XXXII);     /* -0 */
    f64 pi     = 3.141592653589793;
    f64 s;
    f64 k;

    (vacuum)c;
    CREDO_GRADUS("sinus, cosinus");
    CREDO_VERUM(_bita(mathematica_sinus(nulla)) == _bita(nulla));
    CREDO_VERUM(mathematica_sinus(1e-310) == 1e-310);
    CREDO_VERUM(mathematica_cosinus(0.0) == 1.0);
    CREDO_VERUM(_non_numerus(mathematica_sinus(inf)));
    CREDO_VERUM(_non_numerus(mathematica_cosinus(-inf)));
    CREDO_VERUM(_non_numerus(mathematica_cosinus(nn)));
    mathematica_sinus_cosinus(12.5, &s, &k);
    CREDO_VERUM(s == mathematica_sinus(12.5));
    CREDO_VERUM(k == mathematica_cosinus(12.5));

    CREDO_GRADUS("arcus tangens: quadrantes, nulla, infinita");
    CREDO_VERUM(mathematica_arcus_tangens(0.0, 1.0) == 0.0);
    CREDO_VERUM(_bita(mathematica_arcus_tangens(nulla, 1.0))
        == _bita(nulla));
    CREDO_VERUM(mathematica_arcus_tangens(0.0, -1.0) == pi);
    CREDO_VERUM(mathematica_arcus_tangens(nulla, -1.0) == -pi);
    CREDO_VERUM(mathematica_arcus_tangens(0.0, 0.0) == 0.0);
    CREDO_VERUM(mathematica_arcus_tangens(0.0, nulla) == pi);
    CREDO_VERUM(mathematica_arcus_tangens(2.0, 0.0) == pi / 2.0);
    CREDO_VERUM(mathematica_arcus_tangens(-2.0, 0.0) == -pi / 2.0);
    CREDO_VERUM(mathematica_arcus_tangens(1e300, inf) == 0.0);
    CREDO_VERUM(mathematica_arcus_tangens(1e300, -inf) == pi);
    CREDO_VERUM(mathematica_arcus_tangens(inf, -1e300) == pi / 2.0);
    CREDO_VERUM(mathematica_arcus_tangens(inf, inf) == pi / 4.0);
    CREDO_F64_ULP(mathematica_arcus_tangens(-inf, -inf),
        -2.356194490192345, I);
    CREDO_VERUM(_non_numerus(mathematica_arcus_tangens(nn, 1.0)));

    CREDO_GRADUS("exponentialis, logarithmus");
    CREDO_VERUM(mathematica_exponentialis(0.0) == 1.0);
    CREDO_VERUM(mathematica_exponentialis(709.8) == inf);
    CREDO_VERUM(mathematica_exponentialis(inf) == inf);
    CREDO_VERUM(mathematica_exponentialis(-746.0) == 0.0);
    CREDO_VERUM(mathematica_exponentialis(-inf) == 0.0);
    CREDO_VERUM(_non_numerus(mathematica_exponentialis(nn)));
    CREDO_VERUM(mathematica_logarithmus(1.0) == 0.0);
    CREDO_VERUM(mathematica_logarithmus(0.0) == -inf);
    CREDO_VERUM(mathematica_logarithmus(inf) == inf);
    CREDO_VERUM(_non_numerus(mathematica_logarithmus(-1.0)));

    CREDO_GRADUS("potentia");
    CREDO_VERUM(mathematica_potentia(nn, 0.0) == 1.0);
    CREDO_VERUM(mathematica_potentia(1.0, nn) == 1.0);
    CREDO_VERUM(mathematica_potentia(-1.0, inf) == 1.0);
    CREDO_VERUM(_non_numerus(mathematica_potentia(nn, 1.0)));
    CREDO_VERUM(_non_numerus(mathematica_potentia(-8.0, 0.5)));
    CREDO_VERUM(mathematica_potentia(-2.0, 3.0) == -8.0);
    CREDO_VERUM(mathematica_potentia(-2.0, 4.0) == 16.0);
    CREDO_VERUM(mathematica_potentia(-2.0, -1.0) == -0.5);
    CREDO_VERUM(mathematica_potentia(7.0, 1.0) == 7.0);
    CREDO_VERUM(mathematica_potentia(0.0, 2.0) == 0.0);
    CREDO_VERUM(mathematica_potentia(0.0, -2.0) == inf);
    CREDO_VERUM(mathematica_potentia(nulla, -3.0) == -inf);
    CREDO_VERUM(mathematica_potentia(-inf, 3.0) == -inf);
    CREDO_VERUM(mathematica_potentia(-inf, 2.0) == inf);
    CREDO_VERUM(mathematica_potentia(inf, -1.0) == 0.0);
    CREDO_VERUM(mathematica_potentia(0.5, inf) == 0.0);
    CREDO_VERUM(mathematica_potentia(0.5, -inf) == inf);
    CREDO_VERUM(mathematica_potentia(2.0, 1024.0) == inf);
    CREDO_VERUM(mathematica_potentia(2.0, -1100.0) == 0.0);
    CREDO_VERUM(mathematica_potentia(1.0000000000000002, 1e40) == inf);
    CREDO_VERUM(mathematica_potentia(5.0, 1e-30) == 1.0);
}

/* xorshift LXIV bitorum */
interior i64
_sors (
    i64* status)
{
    *status ^= *status << XIII;
    *status ^= *status >> VII;
    *status ^= *status << XVII;
    redde *status;
}

/* [-1, 1) */
interior f64
_unitas (
    i64* status)
{
    redde (f64)(_sors(status) >> XII) / 2251799813685248.0 - 1.0;
}

interior i64
_friare (
    i64 friatio,
    f64 x)
{
    i64 b = x != x ? (i64)I : _bita(x);
    i64 p = ((i64)0x100UL << XXXII) | (i64)0x1B3UL;
    i32 k;

    per (k = ZEPHYRUM; k < VIII; k++)
    {
        friatio  = (friatio ^ ((b >> (k * VIII)) & (i64)0xFFUL)) * p;
    }
    redde friatio;
}

interior vacuum
_sectio_bita (
    CredoContextus* c)
{
    i64 status   = ((i64)0x01393840UL << XXXII) | (i64)0x2FDE12B3UL;
    i64 friatio  = ((i64)0xCBF29CE4UL << XXXII) | (i64)0x84222325UL;
    i64 aurea    = ((i64)FRIATIO_ALTUM << XXXII) | (i64)FRIATIO_IMUM;
    i32 k;

    (vacuum)c;
    per (k = ZEPHYRUM; k < CURSUS_NUMERUS; k++)
    {
        f64 u = _unitas(&status);
        f64 v = _unitas(&status);
        f64 s;
        f64 n;

        /* gradus anguli: parvi, turni pauci, multi, ingentes */
        mathematica_sinus_cosinus(u * ((k & III) == 0u ? 1.0
            : (k & III) == I ? 20.0
            : (k & III) == II ? 1e6 : 1e18), &s, &n);
        friatio = _friare(friatio, s);
        friatio = _friare(friatio, n);
        friatio = _friare(friatio, mathematica_arcus_tangens(u, v));
        friatio  = _friare(friatio,
            mathematica_exponentialis(u * ((k & I) ? 750.0 : 3.0)));
        friatio  = _friare(friatio,
            mathematica_logarithmus((u + 1.0) * 1000.0));
        friatio  = _friare(friatio,
            mathematica_potentia((u + 1.0) * 3.0, v * 40.0));
    }
    CREDO_GRADUS("friatio AUREA: eadem bita in omni machina");
    CREDO_AEQUALIS_I64(friatio, aurea);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "valores", _sectio_valores, NIHIL, NIHIL, NIHIL, NIHIL },
    { "speciales", _sectio_speciales, NIHIL, NIHIL, NIHIL, NIHIL },
    { "bita", _sectio_bita, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("mathematica", SECTIONES);
}
