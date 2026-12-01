/* sonoritas.c - loudness BS.1770-4 / EBU R128 (vide
 * include/sonoritas.h; worklog lib/sonoritas.worklog.md)
 *
 * TRANSITUS UNUS super exempla: K-ponderatio in duplex per canalem
 * (duo cola ordinis secundi), energia exempli = summa canalium y^2
 * (pondera 1.0). Energia in GRADUS C ms (sub-blocos) colligitur;
 * series causales per anulum energiarum III s (summae currentes CD ms
 * et III s). Post transitum ex sub-blocis: blocci CD ms (IV gradus,
 * gradu uno: 75% superpositio) pro momentanea et integrata cum gating,
 * fenestrae III s (XXX gradus) pro brevi et ambitu (EBU 3342).
 * Sub-blocus incompletus in fine abicitur (Tech 3341 2.3).
 *
 * COEFFICIENTES: ex parametris analogis per transformationem
 * bilinearem (forma 'RBJ'), ita ut ad XLVIII milia tabulas BS.1770
 * reddant (probatio _k_ponderatio_probare id figit). */
#include "sonoritas.h"
#include <math.h>

#define SONORITAS_PI 3.14159265358979323846

nomen structura {
    f64 b0, b1, b2, a1, a2;
} SonoritasColum;

nomen structura {
    f64 x1, x2, y1, y2;
} SonoritasMemoria;

/* L = -0.691 + 10 log10(z); z <= 0 -> FUNDUS */
interior f32
_sonoritas (
    f64 z)
{
    f64 l;

    si (z <= 0.0)
    {
        redde SONORITAS_FUNDUS;
    }
    l = -0.691 + 10.0 * log10(z);
    si (l < (f64)SONORITAS_FUNDUS)
    {
        redde SONORITAS_FUNDUS;
    }
    redde (f32)l;
}

interior vacuum
_cola_parare (
               i32  frequentia,
    SonoritasColum* caput,
    SonoritasColum* abscissio)
{
    f64 fs             = (f64)frequentia;
    f64 g              = 3.999843853973347;
    f64 q              = 0.7071752369554196;
    f64 k              = tan(SONORITAS_PI * 1681.974450955533 / fs);
    f64 lucrum_summum  = pow(10.0, g / 20.0);
    f64 lucrum_medium  = pow(lucrum_summum, 0.4996667741545416);
    f64 a0             = 1.0 + k / q + k * k;

    caput->b0 = (lucrum_summum + lucrum_medium * k / q + k * k) / a0;
    caput->b1 = 2.0 * (k * k - lucrum_summum) / a0;
    caput->b2 = (lucrum_summum - lucrum_medium * k / q + k * k) / a0;
    caput->a1 = 2.0 * (k * k - 1.0) / a0;
    caput->a2 = (1.0 - k / q + k * k) / a0;

    q              = 0.5003270373238773;
    k              = tan(SONORITAS_PI * 38.13547087602444 / fs);
    a0             = 1.0 + k / q + k * k;
    abscissio->b0  = 1.0;
    abscissio->b1  = -2.0;
    abscissio->b2  = 1.0;
    abscissio->a1  = 2.0 * (k * k - 1.0) / a0;
    abscissio->a2  = (1.0 - k / q + k * k) / a0;
}

interior f64
_colare (
    constans SonoritasColum* c,
           SonoritasMemoria* m,
                        f64  x)
{
    f64 y = c->b0 * x + c->b1 * m->x1 + c->b2 * m->x2 - c->a1 * m->y1
            - c->a2 * m->y2;

    m->x2 = m->x1;
    m->x1 = x;
    m->y2 = m->y1;
    m->y1 = y;
    redde y;
}

/* ordinatio per acervum (heapsort), ascendens */
interior vacuum
_cribrare (
    f32* v,
    i32  radix,
    i32  finis)
{
    dum (radix * II + I < finis)
    {
        i32 filius = radix * II + I;
        f32 t;

        si (filius + I < finis && v[filius + I] > v[filius])
        {
            filius++;
        }
        si (v[radix] >= v[filius])
        {
            redde;
        }
        t          = v[radix];
        v[radix]   = v[filius];
        v[filius]  = t;
        radix      = filius;
    }
}

interior vacuum
_ordinare (
    f32* v,
    i32  n)
{
    i32 k;

    si (n < II)
    {
        redde;
    }
    per (k = n / II; k > ZEPHYRUM; k--)
    {
        _cribrare(v, k - I, n);
    }
    per (k = n - I; k > ZEPHYRUM; k--)
    {
        f32 t = v[ZEPHYRUM];

        v[ZEPHYRUM]  = v[k];
        v[k]         = t;
        _cribrare(v, ZEPHYRUM, k);
    }
}

/* index percentilis MATLAB: round((n-1) p/100 + 1), 1-basis */
interior i32
_index_centesimae (
    i32 n,
    f64 p)
{
    f64 r = (f64)(n - I) * p / 100.0 + 1.0;
    i32 k = (i32)(r + 0.5);

    si (k < I)
    {
        k = I;
    }
    si (k > n)
    {
        k = n;
    }
    redde k - I;
}

/* ambitus EBU 3342 ex valoribus brevibus (LUFS) */
interior f32
_ambitus (
    f32* breves,
    i32  numerus)
{
    f64 potentia  = 0.0;
    i32 n         = ZEPHYRUM;
    i32 k;
    f64 limen;
    i32 m = ZEPHYRUM;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        si (breves[k] >= -70.0f)
        {
            potentia += pow(10.0, (f64)breves[k] / 10.0);
            n++;
        }
    }
    si (n == ZEPHYRUM)
    {
        redde 0.0f;
    }
    limen = 10.0 * log10(potentia / (f64)n) - 20.0;
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        si (breves[k] >= -70.0f && (f64)breves[k] >= limen)
        {
            breves[m++] = breves[k];
        }
    }
    si (m == ZEPHYRUM)
    {
        redde 0.0f;
    }
    _ordinare(breves, m);
    redde breves[_index_centesimae(m, 95.0)]
        - breves[_index_centesimae(m, 10.0)];
}

b32
sonoritas_metiri (
          constans f32* exempla,
                   i32  quadra,
                   i32  canales,
                   i32  frequentia,
                   i32  passus,
                   f32* series_momentanea,
                   f32* series_brevis,
    SonoritasSummarium* summarium,
               Piscina* piscina)
{
      SonoritasColum  caput;
      SonoritasColum  abscissio;
    SonoritasMemoria  memoria[II][II];
                 i32  gradus;
                 i32  graduum;
                 f64* sub;
                 f64* anulus = NIHIL;
                 i32  fenestra_m;
                 i32  fenestra_s;
                 f64  summa_m = 0.0;
                 f64  summa_s = 0.0;
                 f64  acervus = 0.0;
                 i32  n;
                 i32  t = ZEPHYRUM;
                 b32  series;
                 i32  k;

    si ((canales != I && canales != II) || frequentia == ZEPHYRUM)
    {
        redde FALSUM;
    }
    summarium->integrata          = SONORITAS_FUNDUS;
    summarium->ambitus            = 0.0f;
    summarium->momentanea_maxima  = SONORITAS_FUNDUS;
    summarium->brevis_maxima      = SONORITAS_FUNDUS;
    gradus                        = frequentia / X;
    si (gradus == ZEPHYRUM)
    {
        gradus = I;
    }
    graduum     = quadra / gradus;
    fenestra_m  = IV * gradus;
    fenestra_s  = XXX * gradus;
    series = passus != ZEPHYRUM
             && (series_momentanea != NIHIL || series_brevis != NIHIL);
    sub = (f64*)piscina_conari_allocare(piscina,
              (memoriae_index)(graduum + I) * magnitudo(f64));
    si (sub == NIHIL)
    {
        redde FALSUM;
    }
    si (series)
    {
        anulus = (f64*)piscina_conari_allocare(piscina,
                     (memoriae_index)fenestra_s * magnitudo(f64));
        si (anulus == NIHIL)
        {
            redde FALSUM;
        }
        per (k = ZEPHYRUM; k < fenestra_s; k++)
        {
            anulus[k] = 0.0;
        }
    }
    _cola_parare(frequentia, &caput, &abscissio);
    per (k = ZEPHYRUM; k < II; k++)
    {
        memoria[k][ZEPHYRUM].x1  = memoria[k][ZEPHYRUM].x2 = 0.0;
        memoria[k][ZEPHYRUM].y1  = memoria[k][ZEPHYRUM].y2 = 0.0;
        memoria[k][I]            = memoria[k][ZEPHYRUM];
    }

    per (n = ZEPHYRUM; n < quadra; n++)
    {
        f64 e = 0.0;
        i32 c;

        per (c = ZEPHYRUM; c < canales; c++)
        {
            f64 y = _colare(&caput, &memoria[c][ZEPHYRUM],
                            (f64)exempla[n * canales + c]);

            y = _colare(&abscissio, &memoria[c][I], y);
            e += y * y;
        }
        acervus += e;
        si ((n + I) % gradus == ZEPHYRUM && (n + I) / gradus <= graduum)
        {
            sub[(n + I) / gradus - I]  = acervus;
            acervus                    = 0.0;
        }
        si (series)
        {
            i32 locus = n % fenestra_s;

            summa_s += e - anulus[locus];
            si (n >= fenestra_m)
            {
                summa_m -= anulus[(n - fenestra_m) % fenestra_s];
            }
            summa_m        += e;
            anulus[locus]  = e;
            si ((n + I) % passus == ZEPHYRUM || n + I == quadra)
            {
                si (series_momentanea != NIHIL)
                {
                    series_momentanea[t] = _sonoritas(
                        summa_m / (f64)fenestra_m);
                }
                si (series_brevis != NIHIL)
                {
                    series_brevis[t] = _sonoritas(
                        summa_s / (f64)fenestra_s);
                }
                t++;
            }
        }
    }

    /* blocci CD ms: momentanea maxima et integrata cum gating */
    si (graduum >= IV)
    {
        i32 blocorum  = graduum - III;
        f64 potentia  = 0.0;
        i32 numerus   = ZEPHYRUM;
        f64 limen;

        per (k = ZEPHYRUM; k < blocorum; k++)
        {
            f64 z = (sub[k] + sub[k + I] + sub[k + II] + sub[k + III])
                    / (f64)fenestra_m;
            f32 l = _sonoritas(z);

            si (l > summarium->momentanea_maxima)
            {
                summarium->momentanea_maxima = l;
            }
            si (l > -70.0f)
            {
                potentia += z;
                numerus++;
            }
        }
        si (numerus > ZEPHYRUM)
        {
            limen     = (f64)_sonoritas(potentia / (f64)numerus) - 10.0;
            potentia  = 0.0;
            numerus   = ZEPHYRUM;
            per (k = ZEPHYRUM; k < blocorum; k++)
            {
                f64 z = (sub[k] + sub[k + I] + sub[k + II] + sub[k
                    + III])
                        / (f64)fenestra_m;
                f32 l = _sonoritas(z);

                si (l > -70.0f && (f64)l > limen)
                {
                    potentia += z;
                    numerus++;
                }
            }
            si (numerus > ZEPHYRUM)
            {
                summarium->integrata = _sonoritas(potentia
                                                  / (f64)numerus);
            }
        }
    }

    /* fenestrae III s: brevis maxima et ambitus */
    si (graduum >= XXX)
    {
        i32  fenestrarum = graduum - XXIX;
        f32* breves = (f32*)piscina_conari_allocare(piscina,
                          (memoriae_index)fenestrarum * magnitudo(f32));
        f64 currens = 0.0;

        si (breves == NIHIL)
        {
            redde FALSUM;
        }
        per (k = ZEPHYRUM; k < XXX; k++)
        {
            currens += sub[k];
        }
        per (k = ZEPHYRUM; k < fenestrarum; k++)
        {
            si (k > ZEPHYRUM)
            {
                currens += sub[k + XXIX] - sub[k - I];
            }
            breves[k] = _sonoritas(currens / (f64)fenestra_s);
            si (breves[k] > summarium->brevis_maxima)
            {
                summarium->brevis_maxima = breves[k];
            }
        }
        summarium->ambitus = _ambitus(breves, fenestrarum);
    }
    redde VERUM;
}
