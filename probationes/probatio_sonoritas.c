/* probatio_sonoritas.c - sonoritas BS.1770 / EBU R128 (sonoritas.h;
 * auris planum T5)
 *
 * Signa in probatione SYNTHETA ex tabulis editis (EBU Tech 3341 v4
 * Tabula 1, Tech 3342 Tabula 1; vide lib/sonoritas.worklog.md):
 * sinus stereo M Hz in phase, gradus = apex per canalem dBFS. Nihil
 * deprompta. K-ponderatio ad XLVIII milia contra coefficientes
 * TABULARUM BS.1770 (hic scriptos) - formula derivationis ad
 * frequentiam quamlibet sic figitur. */
#include "latina.h"
#include "piscina.h"
#include "sonoritas.h"
#include "credo.h"
#include <math.h>
#include <stdio.h>

#define PI_DUPLEX 3.14159265358979323846

nomen structura {
    f32 secunda;   /* duratio segmenti */
    f32 dbfs;      /* apex per canalem */
} Segmentum;

/* sinus stereo per segmenta, phase continua; reddit quadra */
interior f32*
_segmenta (
    constans Segmentum* segmenta,
                   i32  numerus,
                   i32  repetitiones,
                   f64  frequentia_soni,
                   i32  frequentia,
                   i32* quadra,
               Piscina* piscina)
{
    i32  summa = ZEPHYRUM;
    i32  r;
    i32  k;
    i32  n = ZEPHYRUM;
    f32* x;

    per (r = ZEPHYRUM; r < repetitiones; r++)
    {
        per (k = ZEPHYRUM; k < numerus; k++)
        {
            summa += (i32)((f64)segmenta[k].secunda * (f64)frequentia
                           + 0.5);
        }
    }
    x = (f32*)piscina_allocare(piscina, (memoriae_index)(summa * II + I)
                                        * magnitudo(f32));
    per (r = ZEPHYRUM; r < repetitiones; r++)
    {
        per (k = ZEPHYRUM; k < numerus; k++)
        {
            i32 longitudo = (i32)((f64)segmenta[k].secunda
                                  * (f64)frequentia + 0.5);
            f64 amplitudo = pow(10.0, (f64)segmenta[k].dbfs / 20.0);
            i32 t;

            per (t = ZEPHYRUM; t < longitudo; t++, n++)
            {
                f32 v = (f32)(amplitudo * sin(II * PI_DUPLEX
                                              * frequentia_soni
                                              * (f64)n
                                                  / (f64)frequentia));

                x[n * II]      = v;
                x[n * II + I]  = v;
            }
        }
    }
    *quadra = n;
    redde x;
}

interior SonoritasSummarium
_metiri (
    constans Segmentum* segmenta,
                   i32  numerus,
                   i32  repetitiones,
                   i32  frequentia,
               Piscina* piscina)
{
    SonoritasSummarium  s;
                   i32  quadra;
                   f32* x = _segmenta(segmenta, numerus, repetitiones,
                                     1000.0, frequentia, &quadra,
                                     piscina);

    s.integrata          = 999.0f;
    s.ambitus            = 999.0f;
    s.momentanea_maxima  = 999.0f;
    s.brevis_maxima      = 999.0f;
    (vacuum)sonoritas_metiri(x, quadra, II, frequentia, ZEPHYRUM, NIHIL,
                             NIHIL, &s, piscina);
    redde s;
}

interior vacuum
_tabula_3341_probare (
    CredoContextus* c)
{
    hic_manens constans Segmentum unum[I]  = { { 20.0f, -23.0f } };
    hic_manens constans Segmentum duo[I]   = { { 20.0f, -33.0f } };
    hic_manens constans Segmentum tria[III] = {
        { 10.0f, -36.0f }, { 60.0f, -23.0f }, { 10.0f, -36.0f }
    };
    hic_manens constans Segmentum quattuor[V] = {
        { 10.0f, -72.0f }, { 10.0f, -36.0f }, { 60.0f, -23.0f },
        { 10.0f, -36.0f }, { 10.0f, -72.0f }
    };
    hic_manens constans Segmentum quinque[III] = {
        { 20.0f, -26.0f }, { 20.1f, -20.0f }, { 20.0f, -26.0f }
    };
               Piscina* p;
    SonoritasSummarium  s;

    (vacuum)c;
    p = piscina_generare_dynamicum("sonoritas_3341", 1048576);
    s = _metiri(unum, I, I, 48000, p);
    CREDO_F32_PROXIMUS(s.integrata, -23.0f, 0.1f);
    CREDO_F32_PROXIMUS(s.momentanea_maxima, -23.0f, 0.1f);
    CREDO_F32_PROXIMUS(s.brevis_maxima, -23.0f, 0.1f);
    s = _metiri(duo, I, I, 48000, p);
    CREDO_F32_PROXIMUS(s.integrata, -33.0f, 0.1f);
    CREDO_F32_PROXIMUS(s.momentanea_maxima, -33.0f, 0.1f);
    CREDO_F32_PROXIMUS(s.brevis_maxima, -33.0f, 0.1f);
    s = _metiri(tria, III, I, 48000, p);
    CREDO_F32_PROXIMUS(s.integrata, -23.0f, 0.1f);
    s = _metiri(quattuor, V, I, 48000, p);
    CREDO_F32_PROXIMUS(s.integrata, -23.0f, 0.1f);
    s = _metiri(quinque, III, I, 48000, p);
    CREDO_F32_PROXIMUS(s.integrata, -23.0f, 0.1f);
    piscina_destruere(p);
}

/* series: valores post 'ab' secundis intra +-0.1 a -23 */
interior b32
_series_constans (
    constans f32* series,
             i32  numerus,
             i32  passus,
             i32  frequentia,
             f32  ab)
{
    i32 t;
    b32 bonum = VERUM;

    per (t = ZEPHYRUM; t < numerus; t++)
    {
        f32 tempus = (f32)((t + I) * passus) / (f32)frequentia;

        si (tempus >= ab && fabs((f64)series[t] + 23.0) > 0.1)
        {
            imprimere("  series[%u] (t %.2f s) = %.3f\n", t,
                      (duplex)tempus, (duplex)series[t]);
            bonum = FALSUM;
        }
    }
    redde bonum;
}

interior vacuum
_series_3341_probare (
    CredoContextus* c)
{
    hic_manens constans Segmentum novem[II] = {
        { 1.34f, -20.0f }, { 1.66f, -30.0f }
    };
    hic_manens constans Segmentum duodecim[II] = {
        { 0.18f, -20.0f }, { 0.22f, -30.0f }
    };
               Piscina* p =
                   piscina_generare_dynamicum("sonoritas_series",
                                                        1048576);
    SonoritasSummarium  s;
                   f32* x;
                   f32* momentanea;
                   f32* tres;
                   i32  quadra;
                   i32  numerus;

    (vacuum)c;
    /* #9: brevis constans post III s (passus C ms) */
    x        = _segmenta(novem, II, V, 1000.0, 48000, &quadra, p);
    numerus  = (quadra + 4799) / 4800;
    momentanea = (f32*)piscina_allocare(p, (memoriae_index)numerus
                                           * magnitudo(f32));
    tres = (f32*)piscina_allocare(p, (memoriae_index)numerus
                                     * magnitudo(f32));
    CREDO_VERUM(sonoritas_metiri(x, quadra, II, 48000, 4800, momentanea,
                                 tres, &s, p));
    CREDO_VERUM(_series_constans(tres, numerus, 4800, 48000, 3.0f));
    /* #12: momentanea constans post I s */
    x        = _segmenta(duodecim, II, XXV, 1000.0, 48000, &quadra, p);
    numerus  = (quadra + 4799) / 4800;
    momentanea = (f32*)piscina_allocare(p, (memoriae_index)numerus
                                           * magnitudo(f32));
    CREDO_VERUM(sonoritas_metiri(x, quadra, II, 48000, 4800, momentanea,
                                 NIHIL, &s, p));
    CREDO_VERUM(_series_constans(momentanea, numerus, 4800, 48000,
        1.0f));
    piscina_destruere(p);
}

interior vacuum
_tabula_3342_probare (
    CredoContextus* c)
{
    hic_manens constans Segmentum unum[II] = {
        { 20.0f, -20.0f }, { 20.0f, -30.0f }
    };
    hic_manens constans Segmentum duo[II] = {
        { 20.0f, -20.0f }, { 20.0f, -15.0f }
    };
    hic_manens constans Segmentum tria[II] = {
        { 20.0f, -40.0f }, { 20.0f, -20.0f }
    };
    hic_manens constans Segmentum quattuor[V] = {
        { 20.0f, -50.0f }, { 20.0f, -35.0f }, { 20.0f, -20.0f },
        { 20.0f, -35.0f }, { 20.0f, -50.0f }
    };
               Piscina* p = piscina_generare_dynamicum("sonoritas_3342",
                                                        1048576);
    SonoritasSummarium s;

    (vacuum)c;
    s = _metiri(unum, II, I, 48000, p);
    CREDO_F32_PROXIMUS(s.ambitus, 10.0f, 1.0f);
    s = _metiri(duo, II, I, 48000, p);
    CREDO_F32_PROXIMUS(s.ambitus, 5.0f, 1.0f);
    s = _metiri(tria, II, I, 48000, p);
    CREDO_F32_PROXIMUS(s.ambitus, 20.0f, 1.0f);
    s = _metiri(quattuor, V, I, 48000, p);
    CREDO_F32_PROXIMUS(s.ambitus, 15.0f, 1.0f);
    piscina_destruere(p);
}

/* K-ponderatio contra tabulas BS.1770 (XLVIII milia) */
interior f64
_tabulis_metiri (
    constans f32* x,
             i32  quadra,
         Piscina* p)
{
    hic_manens constans f64 pb[III] = {
        1.53512485958697, -2.69169618940638, 1.19839281085285
    };
    hic_manens constans f64 pa[II] = {
        -1.69065929318241, 0.73248077421585
    };
    hic_manens constans f64 rb[III] = { 1.0, -2.0, 1.0 };
    hic_manens constans f64 ra[II] = {
        -1.99004745483398, 0.99007225036621
    };
       f64  summa_blocorum  = 0.0;
       i32  blocus          = 19200;
       i32  gradus          = 4800;
       i32  blocorum        = ZEPHYRUM;
       i32  b;
       i32  canalis;
       f64* energia = (f64*)piscina_allocare(p, (memoriae_index)quadra
                                               * magnitudo(f64));

    per (b = ZEPHYRUM; b < quadra; b++)
    {
        energia[b] = 0.0;
    }
    per (canalis = ZEPHYRUM; canalis < II; canalis++)
    {
        f64 x1 = 0.0, x2 = 0.0, y1 = 0.0, y2 = 0.0;
        f64 u1 = 0.0, u2 = 0.0, v1 = 0.0, v2 = 0.0;
        i32 t;

        per (t = ZEPHYRUM; t < quadra; t++)
        {
            f64 in = (f64)x[t * II + canalis];
            f64 y = pb[ZEPHYRUM] * in + pb[I] * x1 + pb[II] * x2
                    - pa[ZEPHYRUM] * y1 - pa[I] * y2;
            f64 v = rb[ZEPHYRUM] * y + rb[I] * u1 + rb[II] * u2
                    - ra[ZEPHYRUM] * v1 - ra[I] * v2;

            x2          = x1;
            x1          = in;
            y2          = y1;
            y1          = y;
            u2          = u1;
            u1          = y;
            v2          = v1;
            v1          = v;
            energia[t]  += v * v;
        }
    }
    per (b = ZEPHYRUM; b + blocus <= quadra; b += gradus)
    {
        f64 z = 0.0;
        i32 t;

        per (t = b; t < b + blocus; t++)
        {
            z += energia[t];
        }
        summa_blocorum += z / (f64)blocus;
        blocorum++;
    }
    redde -0.691 + 10.0 * log10(summa_blocorum / (f64)blocorum);
}

interior vacuum
_k_ponderatio_probare (
    CredoContextus* c)
{
    hic_manens constans f64 frequentiae[V] = {
        30.0, 100.0, 1000.0, 5000.0, 15000.0
    };
    hic_manens constans Segmentum  segmentum[I] = { { 5.0f, -20.0f } };
                          Piscina* p;
                              i32  k;

    (vacuum)c;
    p = piscina_generare_dynamicum("sonoritas_k", 1048576);
    per (k = ZEPHYRUM; k < V; k++)
    {
        SonoritasSummarium  s;
                       i32  quadra;
                       f32* x = _segmenta(segmentum, I, I,
                           frequentiae[k],
                                         48000, &quadra, p);
                       f64 exspectata = _tabulis_metiri(x, quadra, p);

        CREDO_VERUM(sonoritas_metiri(x, quadra, II, 48000, ZEPHYRUM,
                                     NIHIL, NIHIL, &s, p));
        si (fabs((f64)s.integrata - exspectata) > 0.002)
        {
            imprimere("  %g Hz: %.4f contra tabulas %.4f\n",
                      frequentiae[k], (duplex)s.integrata, exspectata);
        }
        CREDO_F64_PROXIMUS((f64)s.integrata, exspectata, 0.002);
    }
    piscina_destruere(p);
}

interior vacuum
_frequentiae_probare (
    CredoContextus* c)
{
    hic_manens constans Segmentum  unum[I] = { { 20.0f, -23.0f } };
                          Piscina* p;
               SonoritasSummarium  s;

    (vacuum)c;
    p = piscina_generare_dynamicum("sonoritas_freq", 1048576);
    s = _metiri(unum, I, I, 44100, p);
    CREDO_F32_PROXIMUS(s.integrata, -23.0f, 0.1f);
    s = _metiri(unum, I, I, 22050, p);
    CREDO_F32_PROXIMUS(s.integrata, -23.0f, 0.1f);
    s = _metiri(unum, I, I, 8000, p);
    CREDO_F32_PROXIMUS(s.integrata, -23.0f, 0.1f);
    piscina_destruere(p);
}

interior vacuum
_silentium_probare (
    CredoContextus* c)
{
    hic_manens constans Segmentum brevis_sonus[I] = { { 0.1f,
        -10.0f } };
               Piscina* p;
    SonoritasSummarium  s;
                   f32* nulla;
                   i32  k;
                   f32  series[XI];

    (vacuum)c;
    p      = piscina_generare_dynamicum("sonoritas_sil", 1048576);
    nulla  = (f32*)piscina_allocare(p, 96000 * magnitudo(f32));
    per (k = ZEPHYRUM; k < 96000; k++)
    {
        nulla[k] = 0.0f;
    }
    CREDO_VERUM(sonoritas_metiri(nulla, 48000, II, 48000, 4800, series,
                                 NIHIL, &s, p));
    CREDO_F32_PROXIMUS(s.integrata, SONORITAS_FUNDUS, 0.0f);
    CREDO_F32_PROXIMUS(s.momentanea_maxima, SONORITAS_FUNDUS, 0.0f);
    CREDO_F32_PROXIMUS(s.brevis_maxima, SONORITAS_FUNDUS, 0.0f);
    CREDO_F32_PROXIMUS(s.ambitus, 0.0f, 0.0f);
    CREDO_F32_PROXIMUS(series[IX], SONORITAS_FUNDUS, 0.0f);
    /* quadra 0 */
    CREDO_VERUM(sonoritas_metiri(nulla, ZEPHYRUM, II, 48000, ZEPHYRUM,
                                 NIHIL, NIHIL, &s, p));
    CREDO_F32_PROXIMUS(s.integrata, SONORITAS_FUNDUS, 0.0f);
    /* sonus brevior quam CD ms: integrata FUNDUS, finita */
    s = _metiri(brevis_sonus, I, I, 48000, p);
    CREDO_F32_PROXIMUS(s.integrata, SONORITAS_FUNDUS, 0.0f);
    CREDO_VERUM(s.momentanea_maxima == s.momentanea_maxima);
    /* argumenta mala */
    CREDO_VERUM(!sonoritas_metiri(nulla, X, III, 48000, ZEPHYRUM, NIHIL,
                                  NIHIL, &s, p));
    CREDO_VERUM(!sonoritas_metiri(nulla, X, II, ZEPHYRUM, ZEPHYRUM,
        NIHIL,
                                  NIHIL, &s, p));
    piscina_destruere(p);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "EBU 3341: I-V", _tabula_3341_probare, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "EBU 3341: series IX, XII", _series_3341_probare, NIHIL, NIHIL,
        NIHIL, NIHIL },
    { "EBU 3342: ambitus I-IV", _tabula_3342_probare, NIHIL, NIHIL,
        NIHIL,
        NIHIL },
    { "K-ponderatio contra tabulas", _k_ponderatio_probare, NIHIL,
        NIHIL,
        NIHIL, NIHIL },
    { "frequentiae aliae", _frequentiae_probare, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "silentium et argumenta", _silentium_probare, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere_cum("sonoritas", SECTIONES, NIHIL,
        NIHIL);
}
