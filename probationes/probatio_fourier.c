/* probatio_fourier.c - transformatio Fourier (fourier.h; auris
 * planum T2)
 *
 * Oraculum: DFT directa O(N^2) in duplex HIC scripta, nulla
 * bibliotheca aliena. Sectiones: directa contra DFT (omnes
 * longitudines II..IV M XCVI), inversa (iter rotundum, etiam LXV DXXXVI
 * - error f32 notatur), Parseval, consilium (longitudines malae),
 * fenestrae (lucrum, latitudo, sinus plenae scalae = 1.0), cursus
 * (numerus, initia, media canalium, memoria plana). */
#include "latina.h"
#include "piscina.h"
#include "sors.h"
#include "fourier.h"
#include "credo.h"
#include <math.h>
#include <stdio.h>

#define PI_DUPLEX 3.14159265358979323846

/* DFT directa: x[N] -> re/im [N/2+1] in duplex */
interior vacuum
_directa_lenta (
    constans f32* x,
             i32  n,
          duplex* re,
          duplex* im)
{
    i32 k;
    i32 t;

    per (k = ZEPHYRUM; k <= n / II; k++)
    {
        duplex sr   = 0.0;
        duplex sim  = 0.0;

        per (t = ZEPHYRUM; t < n; t++)
        {
            duplex angulus = -II * PI_DUPLEX * (duplex)k * (duplex)t
                             / (duplex)n;

            sr   += (duplex)x[t] * cos(angulus);
            sim  += (duplex)x[t] * sin(angulus);
        }
        re[k] = sr;
        im[k] = sim;
    }
}

/* signa probationis: genus 0 fortuitum, I impulsus, II DC, III
 * Nyquist alternans, IV sinus in receptaculo III, V inter III et IV */
interior vacuum
_signum_implere (
      f32* x,
      i32  n,
      i32  genus,
     Sors* sors)
{
    i32 t;

    per (t = ZEPHYRUM; t < n; t++)
    {
        commutatio (genus)
        {
            casus ZEPHYRUM:
                x[t] = (f32)(sors_f64(sors) * 2.0 - 1.0);
                frange;
            casus I:
                x[t] = (t == ZEPHYRUM) ? 1.0f : 0.0f;
                frange;
            casus II:
                x[t] = 0.5f;
                frange;
            casus III:
                x[t] = (t % II == ZEPHYRUM) ? 1.0f : -1.0f;
                frange;
            casus IV:
                x[t] = (f32)sin(II * PI_DUPLEX * III * (duplex)t
                                / (duplex)n);
                frange;
            ordinarius:
                x[t] = (f32)sin(II * PI_DUPLEX * 3.5 * (duplex)t
                                / (duplex)n);
                frange;
        }
    }
}

interior vacuum
_directa_probare (
    CredoContextus* c)
{
    Piscina* p = piscina_generare_dynamicum("fourier_dft", 65536);
       Sors  sors;
        i32  n;

    (vacuum)c;
    sors_seminare(&sors, XLII, ZEPHYRUM);
    per (n = II; n <= 4096; n *= II)
    {
         FourierConsilium* k = fourier_consilium_creare(n, p);
                      f32* x = (f32*)piscina_allocare(p,
                                   (memoriae_index)n * magnitudo(f32));
                      f32* re = (f32*)piscina_allocare(p,
                                   (memoriae_index)(n / II + I)
                                   * magnitudo(f32));
                      f32* im = (f32*)piscina_allocare(p,
                                   (memoriae_index)(n / II + I)
                                   * magnitudo(f32));
                   duplex* dr = (duplex*)piscina_allocare(p,
                                   (memoriae_index)(n / II + I)
                                   * magnitudo(duplex));
                   duplex* di = (duplex*)piscina_allocare(p,
                                   (memoriae_index)(n / II + I)
                                   * magnitudo(duplex));
                      i32 genus;

        CREDO_NON_NIHIL(k);
        si (k == NIHIL)
        {
            frange;
        }
        CREDO_AEQUALIS_I32(fourier_longitudo(k), n);
        per (genus = ZEPHYRUM; genus <= V; genus++)
        {
            duplex maximus  = 0.0;
            duplex error    = 0.0;
               i32 t;

            _signum_implere(x, n, genus, &sors);
            per (t = ZEPHYRUM; t < n; t++)
            {
                si (fabs((duplex)x[t]) > maximus)
                {
                    maximus = fabs((duplex)x[t]);
                }
            }
            fourier_directa(k, x, re, im);
            _directa_lenta(x, n, dr, di);
            per (t = ZEPHYRUM; t <= n / II; t++)
            {
                duplex e = fabs((duplex)re[t] - dr[t])
                           + fabs((duplex)im[t] - di[t]);

                si (e > error)
                {
                    error = e;
                }
            }
            si (error > 1e-5 * (duplex)n * maximus)
            {
                imprimere("  N %u genus %u error %g\n", n, genus,
                    error);
            }
            CREDO_F64_PROXIMUS(error, 0.0, 1e-5 * (duplex)n * maximus);
        }
    }
    piscina_destruere(p);
}

/* inversa(directa(x)) ~ x; tolerantia absoluta */
interior duplex
_iter_rotundum (
        i32  n,
    Piscina* p,
       Sors* sors)
{
     FourierConsilium* k = fourier_consilium_creare(n, p);
                  f32* x;
                  f32* y;
                  f32* re;
                  f32* im;
               duplex  error = 0.0;
                  i32  t;

    si (k == NIHIL)
    {
        redde 1.0;
    }
    x = (f32*)piscina_allocare(p, (memoriae_index)n * magnitudo(f32));
    y = (f32*)piscina_allocare(p, (memoriae_index)n * magnitudo(f32));
    re = (f32*)piscina_allocare(p, (memoriae_index)(n / II + I)
                                   * magnitudo(f32));
    im = (f32*)piscina_allocare(p, (memoriae_index)(n / II + I)
                                   * magnitudo(f32));
    _signum_implere(x, n, ZEPHYRUM, sors);
    fourier_directa(k, x, re, im);
    fourier_inversa(k, re, im, y);
    per (t = ZEPHYRUM; t < n; t++)
    {
        duplex e = fabs((duplex)x[t] - (duplex)y[t]);

        si (e > error)
        {
            error = e;
        }
    }
    redde error;
}

interior vacuum
_inversa_probare (
    CredoContextus* c)
{
    Piscina* p = piscina_generare_dynamicum("fourier_inversa", 65536);
       Sors  sors;
        i32  n;
     duplex  e;

    (vacuum)c;
    sors_seminare(&sors, VII, ZEPHYRUM);
    per (n = II; n <= 4096; n *= II)
    {
        e = _iter_rotundum(n, p, &sors);
        CREDO_F64_PROXIMUS(e, 0.0, 1e-5);
    }
    e = _iter_rotundum(65536, p, &sors);
    imprimere("  inversa N 65536: error maximus %g\n", e);
    CREDO_F64_PROXIMUS(e, 0.0, 1e-4);
    piscina_destruere(p);
}

interior vacuum
_energia_probare (
    CredoContextus* c)
{
    Piscina* p = piscina_generare_dynamicum("fourier_parseval", 65536);
       Sors  sors;
        i32  n;

    (vacuum)c;
    sors_seminare(&sors, XIII, ZEPHYRUM);
    per (n = IV; n <= 4096; n *= II)
    {
         FourierConsilium* k = fourier_consilium_creare(n, p);
                      f32* x = (f32*)piscina_allocare(p,
                                   (memoriae_index)n * magnitudo(f32));
                      f32* re = (f32*)piscina_allocare(p,
                                   (memoriae_index)(n / II + I)
                                   * magnitudo(f32));
                      f32* im = (f32*)piscina_allocare(p,
                                   (memoriae_index)(n / II + I)
                                   * magnitudo(f32));
                   duplex tempus = 0.0;
                   duplex frequentia;
                      i32 t;

        _signum_implere(x, n, ZEPHYRUM, &sors);
        per (t = ZEPHYRUM; t < n; t++)
        {
            tempus += (duplex)x[t] * (duplex)x[t];
        }
        fourier_directa(k, x, re, im);
        frequentia = (duplex)re[ZEPHYRUM] * (duplex)re[ZEPHYRUM]
                     + (duplex)re[n / II] * (duplex)re[n / II];
        per (t = I; t < n / II; t++)
        {
            frequentia += 2.0 * ((duplex)re[t] * (duplex)re[t]
                                 + (duplex)im[t] * (duplex)im[t]);
        }
        frequentia /= (duplex)n;
        CREDO_F64_RELATIVE(frequentia, tempus, 1e-4);
    }
    piscina_destruere(p);
}

interior vacuum
_consilium_probare (
    CredoContextus* c)
{
    Piscina* p = piscina_generare_dynamicum("fourier_consilium", 4096);

    (vacuum)c;
    CREDO_NIHIL(fourier_consilium_creare(ZEPHYRUM, p));
    CREDO_NIHIL(fourier_consilium_creare(I, p));
    CREDO_NIHIL(fourier_consilium_creare(III, p));
    CREDO_NIHIL(fourier_consilium_creare(C, p));
    CREDO_NIHIL(fourier_consilium_creare(131072, p));
    CREDO_NON_NIHIL(fourier_consilium_creare(II, p));
    piscina_destruere(p);
}

/* sinus plenae scalae in receptaculo X, per cursum, sub fenestra */
interior f32
_sinus_per_cursum (
    FourierFenestraGenus  genus,
                 Piscina* p)
{
    FourierCursus  k;
     constans f32* a = NIHIL;
              f32* x;
              s32  initium;
              i32  t;

    x = (f32*)piscina_allocare(p, 4096 * magnitudo(f32));
    per (t = ZEPHYRUM; t < 4096; t++)
    {
        x[t] = (f32)sin(II * PI_DUPLEX * X * (duplex)t / 1024.0);
    }
    si (   !fourier_cursum_parare(&k, x, 4096, I, 1024, 1024, genus, p)
        || !fourier_cursus_proximus(&k, &a, &initium))
    {
        redde 0.0f;
    }
    redde a[X];
}

interior vacuum
_fenestra_probare (
    CredoContextus* c)
{
            Piscina* p = piscina_generare_dynamicum("fourier_fenestra",
                                                     65536);
    FourierFenestra f;

    (vacuum)c;
    CREDO_VERUM(fourier_fenestram_parare(&f, FOURIER_FENESTRA_HANN,
                                         1024, p));
    CREDO_F32_PROXIMUS(f.lucrum_coherens, 0.5f, 1e-4f);
    CREDO_F32_PROXIMUS(f.latitudo_strepitus, 1.5f, 1e-3f);
    CREDO_F32_PROXIMUS(f.pondera[ZEPHYRUM], 0.0f, 1e-6f);
    CREDO_F32_PROXIMUS(f.pondera[DXII], 1.0f, 1e-6f);
    CREDO_VERUM(fourier_fenestram_parare(&f, FOURIER_FENESTRA_RECTA,
                                         1024, p));
    CREDO_F32_PROXIMUS(f.lucrum_coherens, 1.0f, 1e-6f);
    CREDO_F32_PROXIMUS(f.latitudo_strepitus, 1.0f, 1e-6f);
    CREDO_VERUM(!fourier_fenestram_parare(&f, FOURIER_FENESTRA_HANN,
                                          ZEPHYRUM, p));
    /* plena scala = 1.0 (+-0.1 dB) sub utraque fenestra */
    CREDO_F32_PROXIMUS(_sinus_per_cursum(FOURIER_FENESTRA_HANN, p),
        1.0f,
                       0.012f);
    CREDO_F32_PROXIMUS(_sinus_per_cursum(FOURIER_FENESTRA_RECTA, p),
                       1.0f, 0.012f);
    piscina_destruere(p);
}

interior vacuum
_cursus_probare (
    CredoContextus* c)
{
          Piscina* p = piscina_generare_dynamicum("fourier_cursus",
                                                   262144);
    FourierCursus  k;
     constans f32* a = NIHIL;
              f32* x;
              s32  initium;
              i32  t;
              i32  tabulae       = ZEPHYRUM;
              b32  initia_recta  = VERUM;
              f32  maximus       = 0.0f;
   memoriae_index  usus;

    (vacuum)c;
    /* stereo, L = -R: media nulla */
    x = (f32*)piscina_allocare(p, 20000 * magnitudo(f32));
    per (t = ZEPHYRUM; t < 10000; t++)
    {
        f32 v = (f32)sin(II * PI_DUPLEX * 440.0 * (duplex)t / 48000.0);

        x[t * II]      = v;
        x[t * II + I]  = -v;
    }
    CREDO_VERUM(fourier_cursum_parare(&k, x, 10000, II, 1024, CCLVI,
                                      FOURIER_FENESTRA_HANN, p));
    CREDO_AEQUALIS_I32(fourier_cursus_numerus(&k), XL);
    usus = piscina_summa_usus(p);
    dum (fourier_cursus_proximus(&k, &a, &initium))
    {
        si (initium != (s32)(tabulae * CCLVI))
        {
            initia_recta = FALSUM;
        }
        per (t = ZEPHYRUM; t <= DXII; t++)
        {
            si (a[t] > maximus)
            {
                maximus = a[t];
            }
        }
        tabulae++;
    }
    CREDO_AEQUALIS_I32(tabulae, XL);
    CREDO_VERUM(initia_recta);
    CREDO_F32_PROXIMUS(maximus, 0.0f, 1e-6f);
    CREDO_AEQUALIS_I32((i32)piscina_summa_usus(p), (i32)usus);
    /* quadra 0 et I */
    CREDO_VERUM(fourier_cursum_parare(&k, x, ZEPHYRUM, II, 1024, CCLVI,
                                      FOURIER_FENESTRA_HANN, p));
    CREDO_AEQUALIS_I32(fourier_cursus_numerus(&k), ZEPHYRUM);
    CREDO_VERUM(!fourier_cursus_proximus(&k, &a, &initium));
    CREDO_VERUM(fourier_cursum_parare(&k, x, I, II, 1024, CCLVI,
                                      FOURIER_FENESTRA_HANN, p));
    CREDO_AEQUALIS_I32(fourier_cursus_numerus(&k), I);
    /* argumenta mala */
    CREDO_VERUM(!fourier_cursum_parare(&k, x, 10000, II, 1000, CCLVI,
                                       FOURIER_FENESTRA_HANN, p));
    CREDO_VERUM(!fourier_cursum_parare(&k, x, 10000, II, 1024,
                                       ZEPHYRUM, FOURIER_FENESTRA_HANN,
                                       p));
    piscina_destruere(p);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "directa contra DFT", _directa_probare, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "inversa: iter rotundum", _inversa_probare, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "Parseval", _energia_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "consilium: longitudines malae", _consilium_probare, NIHIL, NIHIL,
        NIHIL, NIHIL },
    { "fenestrae", _fenestra_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "cursus", _cursus_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere_cum("fourier", SECTIONES, NIHIL, NIHIL);
}
