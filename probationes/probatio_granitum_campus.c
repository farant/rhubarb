/* probatio_granitum_campus.c - campus mineralium graniti in spatio:
 * paratio, digestum fixum, continuitas, partes mineralium et
 * crystallorum in volumine, strata, texellum. */

#include "latina.h"
#include "credo.h"
#include "granitum.h"
#include "granitum_campus.h"
#include "fixus.h"

#define UNUM    FIXUS_UNUM

/* discrimen plenum campi: 0.8 (maculae sub colores puros) */
#define PLENUM  52429
#define POLLEX  GRANITUM_CAMPUS_POLLEX

/* digestum MM locorum: valores ordinarii cum crystallis, semen VII;
 * idem in Windows, macOS et Linux */
#define DIGESTUM_FIXUM  997320990u

interior vacuum
_ordinarii (
    f32* valores)
{
    i32 k;

    per (k = ZEPHYRUM; k < GRANITUM_PARAMETRA; k++)
    {
        valores[k] = GRANITUM_FAMILIA.parametra[k].initialis;
    }
}

/* locus fortuitus numero k, in cubo 'latus' pollicum */
interior vacuum
_locus (
    i32  k,
    s32  latus,
    s32* locus)
{
    i32 j;

    per (j = ZEPHYRUM; j < III; j++)
    {
        locus[j] = (s32)(((s64)fixus_fortuitum(k, j, 4711u) * latus
            * POLLEX) / UNUM) - (latus * POLLEX) / II;
    }
}

interior s32
_claritas (
    constans GranitumCampusValor* v)
{
    redde (v->color[ZEPHYRUM] + v->color[I] + v->color[II]) / III;
}

/* pars locorum (ex n) ubi claritas infra limen */
interior f32
_pars_obscura (
    constans GranitumCampus* campus,
                        i32  n,
                        s32  limen)
{
    GranitumCampusValor v;
                    s32 locus[III];
                    i32 obscura = ZEPHYRUM;
                    i32 k;

    per (k = ZEPHYRUM; k < n; k++)
    {
        _locus(k, LX, locus);
        granitum_campus_legere(campus, locus, &v);
        si (_claritas(&v) < limen)
        {
            obscura++;
        }
    }
    redde (f32)obscura / (f32)n;
}

/* pars locorum ubi color a medio petrae differt (stratum
 * crystallorum solum: locus in crystallo) */
interior f32
_pars_mutata (
    constans GranitumCampus* campus,
                        i32  n)
{
    GranitumCampusValor v;
                    s32 locus[III];
                    i32 mutata = ZEPHYRUM;
                    i32 k;

    per (k = ZEPHYRUM; k < n; k++)
    {
        _locus(k, CC, locus);
        granitum_campus_legere(campus, locus, &v);
        si (   v.color[ZEPHYRUM] != campus->medius[ZEPHYRUM]
            || v.color[I]        != campus->medius[I]
            || v.color[II]       != campus->medius[II])
        {
            mutata++;
        }
    }
    redde (f32)mutata / (f32)n;
}

interior i32
_digestum (
    constans GranitumCampus* campus,
                        i32  n)
{
    GranitumCampusValor v;
                    s32 locus[III];
                    i32 h = 2166136261u;
                    i32 k;

    per (k = ZEPHYRUM; k < n; k++)
    {
        _locus(k, CC, locus);
        granitum_campus_legere(campus, locus, &v);
        h = (h ^ (i32)v.color[ZEPHYRUM]) * 16777619u;
        h = (h ^ (i32)v.color[I]) * 16777619u;
        h = (h ^ (i32)v.color[II]) * 16777619u;
        h = (h ^ (i32)v.altitudo) * 16777619u;
        h = (h ^ (i32)v.asperitas) * 16777619u;
        h = (h ^ (i32)v.apertura) * 16777619u;
    }
    redde h;
}

interior vacuum
_sectio_interfacies (
    CredoContextus* c)
{
         GranitumCampus campus;
    GranitumCampusValor v;
                    f32 valores[GRANITUM_PARAMETRA];
                    s32 locus[III];
                    i32 k;

    (vacuum)c;
    _ordinarii(valores);
    CREDO_FALSUM (granitum_campus_parare(NIHIL, I, 0.1f,
        GRANITUM_CAMPUS_OMNIA, &campus));
    CREDO_FALSUM (granitum_campus_parare(valores, I, 0.1f,
        GRANITUM_CAMPUS_OMNIA, NIHIL));
    CREDO_VERUM (granitum_campus_parare(valores, I, 0.1f,
        GRANITUM_CAMPUS_OMNIA, &campus));
    /* partes pollicis: rotundatae, signum servatum, coactae */
    CREDO_AEQUALIS_S32 (granitum_campus_partes(1.0f), POLLEX);
    CREDO_AEQUALIS_S32 (granitum_campus_partes(-2.5f), -DCXL);
    CREDO_AEQUALIS_S32 (granitum_campus_partes(0.0f), ZEPHYRUM);
    CREDO_AEQUALIS_S32 (granitum_campus_partes(0.002f), I);
    CREDO_AEQUALIS_S32 (granitum_campus_partes(1.0e12f), 2000000000);
    CREDO_AEQUALIS_S32 (granitum_campus_partes(-1.0e12f), -2000000000);

    /* granum 0.25 pollicis, texellum parvum: granum verum pingitur,
     * discrimen plenum (0.8); grana minora dimidia, maiora tripla */
    valores[GRANITUM_GRANUM] = 0.25f;
    granitum_campus_parare(valores, I, 0.02f, GRANITUM_CAMPUS_OMNIA,
        &campus);
    CREDO_AEQUALIS_S32 (campus.granum, LXIV);
    CREDO_AEQUALIS_S32 (campus.granum_minus, XXXII);
    CREDO_AEQUALIS_S32 (campus.granum_magnum, CXCII);
    CREDO_AEQUALIS_S32 (campus.discrimen, PLENUM);
    CREDO_AEQUALIS_S32 (campus.pixelum, V);
    /* texellum 0.1: granum minus quattuor texella non caperet -
     * mensura grani sumit */
    granitum_campus_parare(valores, I, 0.1f, GRANITUM_CAMPUS_OMNIA,
        &campus);
    CREDO_AEQUALIS_S32 (campus.granum, LXIV);
    CREDO_AEQUALIS_S32 (campus.granum_minus, LXIV);
    CREDO_AEQUALIS_S32 (campus.discrimen, PLENUM);
    /* texellum 0.5: grana duorum texellorum (I pollex); discrimen
     * quarta pars esset, sed minimum (0.4) tenet */
    granitum_campus_parare(valores, I, 0.5f, GRANITUM_CAMPUS_OMNIA,
        &campus);
    CREDO_AEQUALIS_S32 (campus.granum, POLLEX);
    CREDO_AEQUALIS_S32 (campus.discrimen, 20972);
    /* texellum 0.2: grana 0.4 pollicis, discrimen 0.625 plenae */
    granitum_campus_parare(valores, I, 0.2f, GRANITUM_CAMPUS_OMNIA,
        &campus);
    CREDO_AEQUALIS_S32 (campus.discrimen, 32768);
    /* texellum extra fines cogitur */
    granitum_campus_parare(valores, I, -3.0f, GRANITUM_CAMPUS_OMNIA,
        &campus);
    CREDO_AEQUALIS_S32 (campus.pixelum, III);
    granitum_campus_parare(valores, I, 1000.0f, GRANITUM_CAMPUS_OMNIA,
        &campus);
    CREDO_AEQUALIS_S32 (campus.pixelum, XXIV * POLLEX);
    /* directio communis unitaria */
    {
        s64 n =
            (s64)campus.directio[ZEPHYRUM] * campus.directio[ZEPHYRUM]
            + (s64)campus.directio[I] * campus.directio[I]
            + (s64)campus.directio[II] * campus.directio[II];

        CREDO_VERUM (n > (s64)UNUM * (UNUM - C)
            && n < (s64)UNUM * (UNUM + C));
    }
    /* valores extra fines coguntur: idem ac in fine */
    valores[GRANITUM_GRANUM] = 99.0f;
    granitum_campus_parare(valores, I, 0.02f, GRANITUM_CAMPUS_OMNIA,
        &campus);
    CREDO_AEQUALIS_S32 (campus.granum, granitum_campus_partes(
        GRANITUM_FAMILIA.parametra[GRANITUM_GRANUM].maximum));

    /* lectio: argumenta NIHIL nihil faciunt; omnia in finibus */
    _ordinarii(valores);
    granitum_campus_parare(valores, I, 0.05f, GRANITUM_CAMPUS_OMNIA,
        &campus);
    v.altitudo = -V;
    granitum_campus_legere(NIHIL, locus, &v);
    granitum_campus_legere(&campus, NIHIL, &v);
    granitum_campus_legere(&campus, locus, NIHIL);
    CREDO_AEQUALIS_S32 (v.altitudo, -V);
    per (k = ZEPHYRUM; k < D; k++)
    {
        _locus(k, CC, locus);
        granitum_campus_legere(&campus, locus, &v);
        CREDO_VERUM (v.color[ZEPHYRUM] >= ZEPHYRUM
            && v.color[ZEPHYRUM] <= UNUM);
        CREDO_VERUM (v.color[I] >= ZEPHYRUM && v.color[I] <= UNUM);
        CREDO_VERUM (v.color[II] >= ZEPHYRUM && v.color[II] <= UNUM);
        CREDO_VERUM (v.altitudo >= ZEPHYRUM && v.altitudo <= UNUM);
        CREDO_VERUM (v.asperitas >= ZEPHYRUM && v.asperitas <= UNUM);
        CREDO_VERUM (v.apertura >= ZEPHYRUM && v.apertura <= UNUM);
    }
}

interior vacuum
_sectio_digestum (
    CredoContextus* c)
{
         GranitumCampus campus;
         GranitumCampus alius;
    GranitumCampusValor v;
    GranitumCampusValor w;
                    f32 valores[GRANITUM_PARAMETRA];
                    s32 locus[III];
                    s32 vicinus[III];
                    i32 eadem      = ZEPHYRUM;
                    i32 longinqua  = ZEPHYRUM;
                    i32 k;

    (vacuum)c;
    _ordinarii(valores);
    valores[GRANITUM_CRYSTALLI] = 0.15f;
    granitum_campus_parare(valores, VII, 0.02f, GRANITUM_CAMPUS_OMNIA,
        &campus);
    CREDO_AEQUALIS_I32 (_digestum(&campus, MM), DIGESTUM_FIXUM);
    /* semen aliud: petra alia */
    granitum_campus_parare(valores, VIII, 0.02f, GRANITUM_CAMPUS_OMNIA,
        &alius);
    CREDO_VERUM (_digestum(&alius, MM) != DIGESTUM_FIXUM);
    /* CONTINUUS: locus parte una motus plerumque in eodem grano
     * (granum 0.25 pollicis = LXIV partes); SINE REPETITIONE: locus
     * tegula una (XLVIII pollices) motus alius est */
    per (k = ZEPHYRUM; k < M; k++)
    {
        _locus(k, CC, locus);
        vicinus[ZEPHYRUM]  = locus[ZEPHYRUM] + I;
        vicinus[I]         = locus[I];
        vicinus[II]        = locus[II] - I;
        granitum_campus_legere(&campus, locus, &v);
        granitum_campus_legere(&campus, vicinus, &w);
        si (   v.color[ZEPHYRUM] - w.color[ZEPHYRUM] < UNUM / XII
            && w.color[ZEPHYRUM] - v.color[ZEPHYRUM] < UNUM / XII)
        {
            eadem++;
        }
        vicinus[ZEPHYRUM] = locus[ZEPHYRUM] + XLVIII * POLLEX;
        granitum_campus_legere(&campus, vicinus, &w);
        si (   v.color[ZEPHYRUM] - w.color[ZEPHYRUM] >= UNUM / XII
            || w.color[ZEPHYRUM] - v.color[ZEPHYRUM] >= UNUM / XII)
        {
            longinqua++;
        }
    }
    /* (margines granorum et transitus inter grana: circa decima
     * pars locorum vicinorum differt; longinquorum dimidia fere) */
    CREDO_VERUM (eadem > DCCCL);
    CREDO_VERUM (longinqua > CCC);
}

interior vacuum
_sectio_partes (
    CredoContextus* c)
{
    GranitumCampus campus;
               f32 valores[GRANITUM_PARAMETRA];
               f32 pars;
               f32 minor;

    (vacuum)c;
    /* laminae obscurae: pars voluminis = pars petita (0.08 ex
     * ponderibus ordinariis) */
    _ordinarii(valores);
    valores[GRANITUM_GENUS_OBSCURORUM] = 0.0f;
    granitum_campus_parare(valores, VII, 0.02f,
        GRANITUM_CAMPUS_MINERALIA, &campus);
    pars = _pars_obscura(&campus, 40000, (UNUM * XXXV) / C);
    CREDO_VERUM (pars > 0.07f && pars < 0.09f);
    /* prismata viridia: cylindrus cellulam non implet, electio
     * crebrior - pars eadem */
    valores[GRANITUM_GENUS_OBSCURORUM] = 1.0f;
    granitum_campus_parare(valores, VII, 0.02f,
        GRANITUM_CAMPUS_MINERALIA, &campus);
    pars = _pars_obscura(&campus, 40000, (UNUM * XXXV) / C);
    CREDO_VERUM (pars > 0.07f && pars < 0.095f);
    /* obscura plura: pars maior */
    valores[GRANITUM_OBSCURA]           *= 2.0f;
    valores[GRANITUM_GENUS_OBSCURORUM]  = 0.0f;
    granitum_campus_parare(valores, VII, 0.02f,
        GRANITUM_CAMPUS_MINERALIA, &campus);
    CREDO_VERUM (_pars_obscura(&campus, 40000, (UNUM * XXXV) / C)
        > 0.13f);

    /* crystalli: sine eis stratum nihil pingit; pars voluminis
     * petitam sequitur (0.15 pro 0.15; 0.38 pro 0.40, quia ordines
     * se tegunt) */
    _ordinarii(valores);
    valores[GRANITUM_CRYSTALLI] = 0.0f;
    granitum_campus_parare(valores, VII, 0.02f,
        GRANITUM_CAMPUS_CRYSTALLI, &campus);
    CREDO_VERUM (_pars_mutata(&campus, 5000) == 0.0f);
    valores[GRANITUM_CRYSTALLI] = 0.15f;
    granitum_campus_parare(valores, VII, 0.02f,
        GRANITUM_CAMPUS_CRYSTALLI, &campus);
    minor = _pars_mutata(&campus, 40000);
    CREDO_VERUM (minor > 0.13f && minor < 0.17f);
    valores[GRANITUM_CRYSTALLI] = 0.4f;
    granitum_campus_parare(valores, VII, 0.02f,
        GRANITUM_CAMPUS_CRYSTALLI, &campus);
    pars = _pars_mutata(&campus, 40000);
    CREDO_VERUM (pars > 0.33f && pars < 0.44f);
    /* ovum cum ora: plenius quam tabula */
    valores[GRANITUM_ORAE] = 1.0f;
    granitum_campus_parare(valores, VII, 0.02f,
        GRANITUM_CAMPUS_CRYSTALLI, &campus);
    CREDO_VERUM (_pars_mutata(&campus, 40000) > pars);
}

interior vacuum
_sectio_strata (
    CredoContextus* c)
{
         GranitumCampus campus;
         GranitumCampus latus;
    GranitumCampusValor v;
    GranitumCampusValor w;
                    f32 valores[GRANITUM_PARAMETRA];
                    s32 locus[III];
                    s32 minima       = UNUM;
                    s32 maxima       = ZEPHYRUM;
                    s64 varia_parva  = ZEPHYRUM;
                    s64 varia_lata   = ZEPHYRUM;
                    i32 k;

    (vacuum)c;
    _ordinarii(valores);
    /* nullum stratum: color medius ubique, relevum planum */
    granitum_campus_parare(valores, VII, 0.02f, ZEPHYRUM, &campus);
    per (k = ZEPHYRUM; k < C; k++)
    {
        _locus(k, CC, locus);
        granitum_campus_legere(&campus, locus, &v);
        CREDO_AEQUALIS_S32 (v.color[ZEPHYRUM], campus.medius[ZEPHYRUM]);
        CREDO_AEQUALIS_S32 (v.color[II], campus.medius[II]);
        CREDO_AEQUALIS_S32 (v.altitudo, UNUM / II);
        CREDO_AEQUALIS_S32 (v.asperitas, campus.asperitas_media);
        CREDO_AEQUALIS_S32 (v.apertura, UNUM);
    }
    /* tonus solus: color circa medium +- 3.5 centesimas, lente
     * varians (pollice uno paene idem), per pedes varius */
    granitum_campus_parare(valores, VII, 0.02f, GRANITUM_CAMPUS_TONUS,
        &campus);
    per (k = ZEPHYRUM; k < M; k++)
    {
        s32 ratio;

        _locus(k, CC, locus);
        granitum_campus_legere(&campus, locus, &v);
        ratio   = (s32)(((s64)v.color[I] * UNUM) / campus.medius[I]);
        minima  = ratio < minima ? ratio : minima;
        maxima  = ratio > maxima ? ratio : maxima;
        CREDO_VERUM (ratio > (UNUM * XCVI) / C
            && ratio < (UNUM * CIV) / C);
        locus[I] += POLLEX;
        granitum_campus_legere(&campus, locus, &w);
        CREDO_VERUM (v.color[I] - w.color[I] < UNUM / CC
            && w.color[I] - v.color[I] < UNUM / CC);
    }
    CREDO_VERUM (minima < (UNUM * XCVIII) / C);
    CREDO_VERUM (maxima > (UNUM * CII) / C);

    /* TEXELLUM LATUM: grana vera pingi non possunt - discrimen
     * minuitur, color ad medium tendit (variantia minor) */
    granitum_campus_parare(valores, VII, 0.02f,
        GRANITUM_CAMPUS_MINERALIA, &campus);
    granitum_campus_parare(valores, VII, 1.0f,
        GRANITUM_CAMPUS_MINERALIA, &latus);
    CREDO_VERUM (latus.discrimen < campus.discrimen / II);
    per (k = ZEPHYRUM; k < MM; k++)
    {
        s32 d;

        _locus(k, CC, locus);
        granitum_campus_legere(&campus, locus, &v);
        granitum_campus_legere(&latus, locus, &w);
        d            = (v.color[I] - campus.medius[I]) / XVI;
        varia_parva  += (s64)d * d;
        d            = (w.color[I] - latus.medius[I]) / XVI;
        varia_lata   += (s64)d * d;
    }
    CREDO_VERUM (varia_lata * IV < varia_parva);
    CREDO_VERUM (varia_lata > ZEPHYRUM);

    /* color orthoclasii colorem campi mutat */
    granitum_campus_parare(valores, VII, 0.02f, GRANITUM_CAMPUS_OMNIA,
        &campus);
    valores[GRANITUM_COLOR_ORTHOCLASII] = 3.0f;
    granitum_campus_parare(valores, VII, 0.02f, GRANITUM_CAMPUS_OMNIA,
        &latus);
    CREDO_VERUM (_digestum(&campus, CC) != _digestum(&latus, CC));
    /* eminentia: granum grossius asperius (2.3.1) */
    _ordinarii(valores);
    valores[GRANITUM_GRANUM] = 0.05f;
    granitum_campus_parare(valores, VII, 0.02f, GRANITUM_CAMPUS_OMNIA,
        &campus);
    valores[GRANITUM_GRANUM] = 0.6f;
    granitum_campus_parare(valores, VII, 0.02f, GRANITUM_CAMPUS_OMNIA,
        &latus);
    CREDO_VERUM (latus.eminentia > campus.eminentia);
    CREDO_VERUM (campus.eminentia > 0.1f && latus.eminentia < 1.0f);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "interfacies", _sectio_interfacies, NIHIL, NIHIL, NIHIL, NIHIL },
    { "digestum", _sectio_digestum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "partes", _sectio_partes, NIHIL, NIHIL, NIHIL, NIHIL },
    { "strata", _sectio_strata, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("granitum_campus", SECTIONES);
}
