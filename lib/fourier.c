/* fourier.c - transformatio Fourier exemplorum realium (vide
 * include/fourier.h; worklog lib/fourier.worklog.md)
 *
 * MODUS: transformatio realis longitudinis N per complexam longitudinis
 * M = N/2. Exempla paria et imparia in numerum complexum unum
 * iunguntur (z[m] = x[2m] + i x[2m+1] - in memoria haec est ipsa
 * series x), FFT complexa radix II in loco (permutatio bitorum
 * inversorum, deinde papiliones), deinde transitus divisionis:
 *   Ze[k] = (Z[k] + conj Z[M-k]) / 2       (spectrum parium)
 *   Zo[k] = (Z[k] - conj Z[M-k]) / 2i      (spectrum imparium)
 *   X[k]  = Ze[k] + W^k Zo[k],  W = e^(-2 pi i / N)
 *   X[M-k] = conj(Ze[k] - W^k Zo[k])
 * Inversa idem retro: Z[k] = Ze + i Zo ex X, FFT inversa in ipso x
 * (intercalatum = x[2m], x[2m+1]), scala 1/M.
 *
 * TABULA ROTATIONUM: W^k pro k = 0..M (cos, -sin) in duplex computata,
 * in f32 servata; FFT complexa longitudinis M W_M^j = W^(2j) legit. */
#include "fourier.h"
#include <math.h>

#define FOURIER_PI 3.14159265358979323846

structura FourierConsilium {
     i32  longitudo;   /* N */
     i32  dimidium;    /* M = N/2 */
     f32* cosinus;     /* [M+1] cos(2 pi k / N) */
     f32* sinus;       /* [M+1] -sin(2 pi k / N) */
     i32* inversi;     /* [M] index bitorum inversorum */
     f32* opus;        /* [N] spatium operis (M complexa) */
};

interior b32
_potentia_duorum (
    i32 n)
{
    redde n >= FOURIER_LONGITUDO_MINIMA && n <= FOURIER_LONGITUDO_MAXIMA
          && (n & (n - I)) == ZEPHYRUM;
}

FourierConsilium*
fourier_consilium_creare (
         i32  longitudo,
     Piscina* piscina)
{
    FourierConsilium* c;
                 i32  m;
                 i32  k;
                 i32  bita = ZEPHYRUM;

    si (!_potentia_duorum(longitudo))
    {
        redde NIHIL;
    }
    m = longitudo / II;
    c = (FourierConsilium*)piscina_conari_allocare(piscina,
            magnitudo(FourierConsilium));
    si (c == NIHIL)
    {
        redde NIHIL;
    }
    c->longitudo  = longitudo;
    c->dimidium   = m;
    c->cosinus   = (f32*)piscina_conari_allocare(piscina,
                       (memoriae_index)(m + I) * magnitudo(f32));
    c->sinus     = (f32*)piscina_conari_allocare(piscina,
                       (memoriae_index)(m + I) * magnitudo(f32));
    c->inversi   = (i32*)piscina_conari_allocare(piscina,
                       (memoriae_index)m * magnitudo(i32));
    c->opus      = (f32*)piscina_conari_allocare(piscina,
                       (memoriae_index)longitudo * magnitudo(f32));
    si (c->cosinus == NIHIL || c->sinus == NIHIL || c->inversi == NIHIL
        || c->opus == NIHIL)
    {
        redde NIHIL;
    }
    per (k = ZEPHYRUM; k <= m; k++)
    {
        duplex angulus = II * FOURIER_PI * (duplex)k
            / (duplex)longitudo;

        c->cosinus[k]  = (f32)cos(angulus);
        c->sinus[k]    = (f32)(-sin(angulus));
    }
    dum (((i32)I << bita) < m)
    {
        bita++;
    }
    per (k = ZEPHYRUM; k < m; k++)
    {
        i32 r = ZEPHYRUM;
        i32 b;

        per (b = ZEPHYRUM; b < bita; b++)
        {
            si ((k >> b) & I)
            {
                r |= I << (bita - I - b);
            }
        }
        c->inversi[k] = r;
    }
    redde c;
}

i32
fourier_longitudo (
    constans FourierConsilium* consilium)
{
    redde consilium->longitudo;
}

/* FFT complexa in loco super a (intercalatum, M complexa); inversa:
 * rotationes coniugatae, sine scala */
interior vacuum
_complexa (
    constans FourierConsilium* c,
                          f32* a,
                          b32  inversa)
{
    i32 m = c->dimidium;
    i32 k;
    i32 longitudo_gradus;

    per (k = ZEPHYRUM; k < m; k++)
    {
        i32 r = c->inversi[k];

        si (r > k)
        {
            f32 tr = a[II * k];
            f32 ti = a[II * k + I];

            a[II * k]      = a[II * r];
            a[II * k + I]  = a[II * r + I];
            a[II * r]      = tr;
            a[II * r + I]  = ti;
        }
    }
    per (longitudo_gradus = II; longitudo_gradus <= m;
         longitudo_gradus *= II)
    {
        i32 medium = longitudo_gradus / II;
        i32 saltus = (m / longitudo_gradus) * II;   /* in tabula W^k */
        i32 initium;

        per (initium = ZEPHYRUM; initium < m;
             initium += longitudo_gradus)
        {
            i32 j;

            per (j = ZEPHYRUM; j < medium; j++)
            {
                f32 wr = c->cosinus[j * saltus];
                f32 wi = inversa ? -c->sinus[j * saltus]
                                 : c->sinus[j * saltus];
                i32 p   = II * (initium + j);
                i32 q   = II * (initium + j + medium);
                f32 vr  = a[q] * wr - a[q + I] * wi;
                f32 vi  = a[q] * wi + a[q + I] * wr;

                a[q]      = a[p] - vr;
                a[q + I]  = a[p + I] - vi;
                a[p]      = a[p] + vr;
                a[p + I]  = a[p + I] + vi;
            }
        }
    }
}

vacuum
fourier_directa (
    constans FourierConsilium* consilium,
                 constans f32* x,
                          f32* re,
                          f32* im)
{
    constans FourierConsilium* c = consilium;
                          i32  m = c->dimidium;
                          f32* z = c->opus;
                          i32  k;

    per (k = ZEPHYRUM; k < c->longitudo; k++)
    {
        z[k] = x[k];
    }
    _complexa(c, z, FALSUM);
    re[ZEPHYRUM]  = z[ZEPHYRUM] + z[I];
    im[ZEPHYRUM]  = 0.0f;
    re[m]         = z[ZEPHYRUM] - z[I];
    im[m]         = 0.0f;
    per (k = I; k <= m / II; k++)
    {
        i32 j         = m - k;
        f32 prius_re  = z[II * k];
        f32 prius_im  = z[II * k + I];
        f32 post_re   = z[II * j];
        f32 post_im   = z[II * j + I];
        f32 er        = 0.5f * (prius_re + post_re);
        f32 ei        = 0.5f * (prius_im - post_im);
        f32 or_       = 0.5f * (prius_im + post_im);
        f32 oi        = -0.5f * (prius_re - post_re);
        f32 wr        = c->cosinus[k];
        f32 wi        = c->sinus[k];
        f32 tr        = wr * or_ - wi * oi;   /* W^k Zo */
        f32 ti        = wr * oi + wi * or_;

        re[k] = er + tr;
        im[k] = ei + ti;
        re[j] = er - tr;
        im[j] = -(ei - ti);
    }
}

vacuum
fourier_inversa (
    constans FourierConsilium* consilium,
                 constans f32* re,
                 constans f32* im,
                          f32* x)
{
    constans FourierConsilium* c = consilium;
                          i32  m = c->dimidium;
                          f32  scala;
                          i32  k;

    per (k = ZEPHYRUM; k < m; k++)
    {
        /* Ze = (X[k] + conj X[j]) / 2; D = (X[k] - conj X[j]) / 2;
         * Zo = D conj W^k, conj W^k = (cos, +sin); Z = Ze + i Zo */
        i32 j         = m - k;
        f32 prius_re  = re[k];
        f32 prius_im  = (k == ZEPHYRUM) ? 0.0f : im[k];
        f32 post_re   = re[j];
        f32 post_im   = (j == m) ? 0.0f : im[j];
        f32 er        = 0.5f * (prius_re + post_re);
        f32 ei        = 0.5f * (prius_im - post_im);
        f32 dr        = 0.5f * (prius_re - post_re);
        f32 di        = 0.5f * (prius_im + post_im);
        f32 wr        = c->cosinus[k];
        f32 wi        = -c->sinus[k];
        f32 or_       = dr * wr - di * wi;
        f32 oi        = dr * wi + di * wr;

        x[II * k]      = er - oi;
        x[II * k + I]  = ei + or_;
    }
    _complexa(c, x, VERUM);
    scala = 1.0f / (f32)m;
    per (k = ZEPHYRUM; k < c->longitudo; k++)
    {
        x[k] *= scala;
    }
}

b32
fourier_fenestram_parare (
         FourierFenestra* fenestra,
    FourierFenestraGenus  genus,
                     i32  longitudo,
                 Piscina* piscina)
{
       f32* w;
       i32  n;
    duplex  summa     = 0.0;
    duplex  quadrata  = 0.0;

    si (longitudo == ZEPHYRUM)
    {
        redde FALSUM;
    }
    w = (f32*)piscina_conari_allocare(piscina,
            (memoriae_index)longitudo * magnitudo(f32));
    si (w == NIHIL)
    {
        redde FALSUM;
    }
    per (n = ZEPHYRUM; n < longitudo; n++)
    {
        si (genus == FOURIER_FENESTRA_HANN)
        {
            w[n] = (f32)(0.5 - 0.5 * cos(II * FOURIER_PI * (duplex)n
                                         / (duplex)longitudo));
        }
        alioquin
        {
            w[n] = 1.0f;
        }
        summa     += (duplex)w[n];
        quadrata  += (duplex)w[n] * (duplex)w[n];
    }
    fenestra->genus            = genus;
    fenestra->pondera          = w;
    fenestra->longitudo        = longitudo;
    fenestra->lucrum_coherens  = (f32)(summa / (duplex)longitudo);
    fenestra->latitudo_strepitus = (f32)((duplex)longitudo * quadrata
                                         / (summa * summa));
    redde VERUM;
}

b32
fourier_cursum_parare (
           FourierCursus* cursus,
            constans f32* exempla,
                     i32  quadra,
                     i32  canales,
                     i32  longitudo,
                     i32  passus,
    FourierFenestraGenus  genus,
                 Piscina* piscina)
{
    i32 receptacula;

    si (   !_potentia_duorum(longitudo) || passus == ZEPHYRUM
        || canales == ZEPHYRUM)
    {
        redde FALSUM;
    }
    receptacula        = longitudo / II + I;
    cursus->consilium  = fourier_consilium_creare(longitudo, piscina);
    si (   cursus->consilium == NIHIL
        || !fourier_fenestram_parare(&cursus->fenestra, genus,
        longitudo,
                                     piscina))
    {
        redde FALSUM;
    }
    cursus->exempla  = exempla;
    cursus->quadra   = quadra;
    cursus->canales  = canales;
    cursus->passus   = passus;
    cursus->numerus      = (quadra == ZEPHYRUM) ? ZEPHYRUM
                           : (quadra + passus - I) / passus;
    cursus->proxima      = ZEPHYRUM;
    cursus->tabula       = (f32*)piscina_conari_allocare(piscina,
                               (memoriae_index)longitudo
                               * magnitudo(f32));
    cursus->re           = (f32*)piscina_conari_allocare(piscina,
                               (memoriae_index)receptacula
                               * magnitudo(f32));
    cursus->im           = (f32*)piscina_conari_allocare(piscina,
                               (memoriae_index)receptacula
                               * magnitudo(f32));
    cursus->amplitudines = (f32*)piscina_conari_allocare(piscina,
                               (memoriae_index)receptacula
                               * magnitudo(f32));
    redde cursus->tabula != NIHIL && cursus->re != NIHIL
          && cursus->im != NIHIL && cursus->amplitudines != NIHIL;
}

b32
fourier_cursus_proximus (
     FourierCursus*  cursus,
      constans f32** amplitudines,
               s32*  initium)
{
    i32 n = cursus->fenestra.longitudo;
    i32 m = n / II;
    i32 primum;
    i32 t;
    f32 scala;
    f32 pars = 1.0f / (f32)cursus->canales;

    si (cursus->proxima >= cursus->numerus)
    {
        redde FALSUM;
    }
    primum = cursus->proxima * cursus->passus;
    per (t = ZEPHYRUM; t < n; t++)
    {
        f32 v = 0.0f;

        si (primum + t < cursus->quadra)
        {
            constans f32* q = cursus->exempla
                              + (primum + t) * cursus->canales;
                     i32 k;

            per (k = ZEPHYRUM; k < cursus->canales; k++)
            {
                v += q[k];
            }
            v *= pars;
        }
        cursus->tabula[t] = v * cursus->fenestra.pondera[t];
    }
    fourier_directa(cursus->consilium, cursus->tabula, cursus->re,
                    cursus->im);
    scala = 1.0f / ((f32)n * cursus->fenestra.lucrum_coherens);
    per (t = ZEPHYRUM; t <= m; t++)
    {
        f32 a = (f32)sqrt((duplex)cursus->re[t] * (duplex)cursus->re[t]
                          + (duplex)cursus->im[t]
                          * (duplex)cursus->im[t]);

        cursus->amplitudines[t] = (t == ZEPHYRUM || t == m)
                                  ? a * scala : 2.0f * a * scala;
    }
    cursus->proxima++;
    *amplitudines  = cursus->amplitudines;
    *initium       = (s32)primum;
    redde VERUM;
}

i32
fourier_cursus_numerus (
    constans FourierCursus* cursus)
{
    redde cursus->numerus;
}
