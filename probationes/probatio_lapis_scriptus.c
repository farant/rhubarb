/* probatio_lapis_scriptus.c - facies lapidis scripti et statua eius:
 * muscus, sulci, tegulae mutatae, lux, locus indicatoris */
#include "latina.h"
#include "credo.h"
#include "ductus.h"
#include "lapis_facies.h"
#include "lapis_statua.h"
#include "piscina.h"
#include <math.h>
#include <string.h>

hic_manens Piscina* piscina;

interior vacuum
_parare (
    CredoContextus* ctx)
{
    (vacuum)ctx;
    piscina = piscina_generare_dynamicum("probatio_lapis", 1u << 20);
}

interior vacuum
_purgare (
    CredoContextus* ctx)
{
    (vacuum)ctx;
    piscina_destruere(piscina);
}

/* friatio pixelorum omnium */
interior i32
_friare (
    constans LapisFacies* f)
{
    i32 h = 2166136261u;
    i32 k;
    i32 j;

    per (k = ZEPHYRUM; k < LAPIS_TEGULARUM; k++)
    {
        constans Imago* t = lapis_faciei_tegula(f, k);

        per (j = ZEPHYRUM; j < LAPIS_TEGULAE_LATUS
            * LAPIS_TEGULAE_LATUS * IV; j++)
        {
            h = (h ^ t->pixela[j]) * 16777619u;
        }
    }
    redde h;
}

interior i32
_omnia_renovare (
    LapisFacies* f)
{
    i32 mutatae[II];

    redde lapis_faciem_renovare(f, LAPIS_TEGULARUM, mutatae);
}

interior vacuum
_muscus (
    CredoContextus* ctx)
{
    LapisFacies* f = lapis_faciem_creare(piscina, IX);
            f32  x;
            f32  y;
            f32  ablatum = 0.0f;
            i32  mutatae[II];
            i32  k;

    (vacuum)ctx;
    CREDO_NON_NIHIL(f);
    lapis_faciei_litteram(f, ductus_invenire(0x304Bu));
    CREDO_AEQUALIS_I32(_omnia_renovare(f), LAPIS_TEGULARUM);
    CREDO_AEQUALIS_I32(_omnia_renovare(f), ZEPHYRUM);
    CREDO_VERUM(lapis_faciei_nudum(f) < 0.001f);
    CREDO_VERUM(lapis_faciei_tectum(f, III, &x, &y));

    /* tactus unus tegulas paucas mutat */
    ablatum = lapis_faciem_tergere(f, 50.0f, 50.0f, 55.0f, 52.0f,
        11.0f);
    CREDO_VERUM(ablatum > 1.0f);
    k = lapis_faciem_renovare(f, LAPIS_TEGULARUM, mutatae);
    CREDO_VERUM(k >= I && k <= IX);
    CREDO_VERUM(lapis_faciei_nudum(f) > 0.01f);

    /* limes quadri: ceterae quadro proximo */
    per (k = ZEPHYRUM; k < XIII; k++)
    {
        (vacuum)lapis_faciem_tergere(f, -10.0f, (f32)k * 9.0f, 120.0f,
            (f32)k * 9.0f, 11.0f);
    }
    CREDO_VERUM(lapis_faciei_nudum(f) > 0.97f);
    CREDO_AEQUALIS_I32(lapis_faciem_renovare(f, X, mutatae), X);
    CREDO_VERUM(_omnia_renovare(f) > X);

    /* tectum quaerendo et tergendo semper ad finem venitur */
    per (k = ZEPHYRUM; k < M && lapis_faciei_tectum(f, k, &x, &y); k++)
    {
        (vacuum)lapis_faciem_tergere(f, x, y, x, y, 11.0f);
    }
    CREDO_VERUM(k < M);
    CREDO_VERUM(lapis_faciei_nudum(f) > 0.999f);
}

interior vacuum
_sulci (
    CredoContextus* ctx)
{
     LapisFacies* f = lapis_faciem_creare(piscina, IX);
             i32  nudus;
             i32  incisus;
             b32  mutata;
             i32  summa = ZEPHYRUM;
             i32  k;
    constans i32* lux;

    (vacuum)ctx;
    lapis_faciei_litteram(f, NIHIL);
    per (k = ZEPHYRUM; k < XIV; k++)
    {
        (vacuum)lapis_faciem_tergere(f, -10.0f, (f32)k * 9.0f, 120.0f,
            (f32)k * 9.0f, 14.0f);
    }
    (vacuum)_omnia_renovare(f);
    nudus = _friare(f);
    lapis_faciem_incidere(f, 20.0f, 20.0f, 80.0f, 70.0f);
    (vacuum)_omnia_renovare(f);
    incisus = _friare(f);
    CREDO_FALSUM(incisus == nudus);
    /* sulcus evanescens nihil relinquit */
    lapis_faciei_sulcum_minuere(f, 128u);
    lapis_faciei_sulcum_minuere(f, ZEPHYRUM);
    (vacuum)_omnia_renovare(f);
    CREDO_AEQUALIS_I32(_friare(f), nudus);
    /* firmus manet et lucet */
    (vacuum)lapis_faciei_lux(f, &mutata);
    lapis_faciem_incidere(f, 20.0f, 20.0f, 80.0f, 70.0f);
    lapis_faciei_sulcum_firmare(f);
    lapis_faciei_sulcum_minuere(f, ZEPHYRUM);
    (vacuum)_omnia_renovare(f);
    CREDO_FALSUM(_friare(f) == nudus);
    lux = lapis_faciei_lux(f, &mutata);
    CREDO_VERUM(mutata);
    per (k = ZEPHYRUM; k < LAPIS_LUCIS_LATUS * LAPIS_LUCIS_LATUS; k++)
    {
        summa += lux[k] >> XXIV ? I : ZEPHYRUM;
    }
    CREDO_VERUM(summa > C);
    (vacuum)lapis_faciei_lux(f, &mutata);
    CREDO_FALSUM(mutata);
}

interior vacuum
_eadem (
    CredoContextus* ctx)
{
    LapisFacies* a = lapis_faciem_creare(piscina, IV);
    LapisFacies* b = lapis_faciem_creare(piscina, IV);

    (vacuum)ctx;
    lapis_faciei_litteram(a, ductus_invenire(0x306Eu));
    lapis_faciei_litteram(b, ductus_invenire(0x3042u));
    lapis_faciei_litteram(b, ductus_invenire(0x306Eu));
    (vacuum)_omnia_renovare(a);
    (vacuum)_omnia_renovare(b);
    CREDO_AEQUALIS_I32(_friare(a), _friare(b));
}

/* punctum faciei in schirmum et retro */
interior vacuum
_indicator (
    CredoContextus* ctx)
{
    StatuaOculus o;
             f32 error = 0.0f;
             i32 k;

    (vacuum)ctx;
    memset(&o, ZEPHYRUM, magnitudo(o));
    o.locus       = stereometria_vector(0.7f, 1.6f, 3.4f);
    o.gyrus       = 0.0f;
    o.inclinatio  = 7.0f;
    o.campus      = 40.0f;
    o.prope       = 0.05f;
    per (k = ZEPHYRUM; k < C; k++)
    {
        f32 x = (f32)(k % X) * 11.0f;
        f32 y = (f32)(k / X) * 11.0f;
        f32 px;
        f32 py;
        f32 longe;
        f32 ux;
        f32 uy;

        o.gyrus = (f32)(k % VII) * 4.0f - 12.0f;
        si (   !statua_oculus_proicere(&o, 1280u, 720u,
                lapis_statuae_punctum(x, y, 0.0f), &px, &py, &longe)
            || !lapis_statuae_unitates(&o, 1280u, 720u, px, py, &ux,
                &uy))
        {
            error = 1000.0f;
            frange;
        }
        error = (f32)fabs((f64)(ux - x)) > error
            ? (f32)fabs((f64)(ux - x)) : error;
        error = (f32)fabs((f64)(uy - y)) > error
            ? (f32)fabs((f64)(uy - y)) : error;
    }
    CREDO_VERUM(error < 0.05f);
    /* a tergo spectans faciem non tangit */
    o.gyrus = 180.0f;
    CREDO_FALSUM(lapis_statuae_unitates(&o, 1280u, 720u, 640.0f, 360.0f,
        &error, &error));
}

interior vacuum
_statua (
    CredoContextus* ctx)
{
    LapisStatua  l;
    LapisFacies* f = lapis_faciem_creare(piscina, II);
            i32  k;
            b32  aliena = VERUM;

    (vacuum)ctx;
    CREDO_FALSUM(lapis_statuam_creare(&l, piscina, NIHIL, I));
    CREDO_VERUM(lapis_statuam_creare(&l, piscina, f, I));
    /* textura ipsa pixela faciei sunt, non transcripta */
    per (k = ZEPHYRUM; k < LAPIS_TEGULARUM; k++)
    {
        constans Statua* s = l.tegulae[k].statua;

        aliena = aliena && s->materiarum == I
            && s->texturae[ZEPHYRUM].pixela
            == lapis_faciei_tegula(f, k)->pixela;
    }
    CREDO_VERUM(aliena);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "muscus", _muscus, _parare, _purgare, NIHIL, NIHIL },
    { "sulci", _sulci, _parare, _purgare, NIHIL, NIHIL },
    { "eadem", _eadem, _parare, _purgare, NIHIL, NIHIL },
    { "indicator", _indicator, _parare, _purgare, NIHIL, NIHIL },
    { "statua", _statua, _parare, _purgare, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("lapis_scriptus", SECTIONES);
}
