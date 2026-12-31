/* charta_stilus.c - vide charta_stilus.h */

#include "charta_stilus.h"
#include "imago_opus.h"
#include <math.h>
#include <string.h>

/* pixela inter puncta viae ductae */
#define PASSUS          2.0f
#define SECTIONES       CXXVIII   /* transitus polygoni per versum */

nomen structura {
    f32 r;
    f32 g;
    f32 b;
    f32 vis;
} Atramentum;

hic_manens constans Atramentum ATRAMENTA[CHARTA_ATRAMENTA] = {
    { 46.0f, 33.0f, 24.0f, 0.94f },
    { 52.0f, 82.0f, 104.0f, 0.90f },
    { 146.0f, 46.0f, 30.0f, 0.92f },
    { 122.0f, 92.0f, 58.0f, 0.42f },
    { 104.0f, 138.0f, 150.0f, 0.46f }
};


/* ==================================================
 * Sors et strepitus
 * ================================================== */

interior i32
_miscere (
    i32 semen,
    s32 a,
    s32 b)
{
    i32 h = semen * 0x9E3779B1u;

    h ^= (i32)a * 0x85EBCA77u;
    h = (h ^ (h >> XV)) * 0xC2B2AE3Du;
    h ^= (i32)b * 0x27D4EB2Fu;
    h = (h ^ (h >> XIII)) * 0x165667B1u;
    redde h ^ (h >> XVI);
}

f32
charta_sors (
    i32 semen,
    s32 a,
    s32 b)
{
    redde (f32)(_miscere(semen, a, b) >> VIII) / 16777216.0f;
}

f32
charta_strepitus (
    i32 semen,
    f32 x,
    f32 y)
{
    f32 fx  = (f32)floor((f64)x);
    f32 fy  = (f32)floor((f64)y);
    s32 cx  = (s32)fx;
    s32 cy  = (s32)fy;
    f32 u   = x - fx;
    f32 v   = y - fy;
    f32 p;
    f32 q;

    u = u * u * (3.0f - 2.0f * u);
    v = v * v * (3.0f - 2.0f * v);
    p  = charta_sors(semen, cx, cy) * (1.0f - u)
        + charta_sors(semen, cx + I, cy) * u;
    q  = charta_sors(semen, cx, cy + I) * (1.0f - u)
        + charta_sors(semen, cx + I, cy + I) * u;
    redde p * (1.0f - v) + q * v;
}


/* ==================================================
 * Charta
 * ================================================== */

Charta*
charta_creare (
    Piscina* piscina,
        i32  latitudo,
        i32  altitudo,
        i32  semen)
{
            Charta* c;
    memoriae_index  mensura = (memoriae_index)latitudo * altitudo;
               i32  k;

    si (!piscina || latitudo == ZEPHYRUM || altitudo == ZEPHYRUM)
    {
        redde NIHIL;
    }
    c = (Charta*)piscina_allocare(piscina, magnitudo(Charta));
    si (!c)
    {
        redde NIHIL;
    }
    memset(c, ZEPHYRUM, magnitudo(*c));
    c->latitudo       = latitudo;
    c->altitudo       = altitudo;
    c->tota_latitudo  = latitudo;
    c->tota_altitudo  = altitudo;
    c->semen          = semen;
    c->vis            = 1.0f;
    per (k = ZEPHYRUM; k < CHARTA_ATRAMENTA; k++)
    {
        c->strata[k] = (i8*)piscina_allocare(piscina, mensura);
        si (!c->strata[k])
        {
            redde NIHIL;
        }
        memset(c->strata[k], ZEPHYRUM, mensura);
    }
    redde c;
}

vacuum
charta_fenestram_ponere (
    Charta* c,
       s32  x0,
       s32  y0,
       i32  latitudo,
       i32  altitudo)
{
    c->x0             = x0;
    c->y0             = y0;
    c->tota_latitudo  = latitudo;
    c->tota_altitudo  = altitudo;
}

ChartaStilus
charta_stilus (
    i32 atramentum,
    f32 latitudo)
{
    ChartaStilus s;

    s.atramentum      = atramentum;
    s.latitudo        = latitudo;
    s.pressus         = 0.35f;
    s.tremor          = 1.1f;
    s.tremoris_unda   = 26.0f;
    s.acumen_primum   = 0.55f;
    s.acumen_ultimum  = 0.35f;
    s.vis             = 1.0f;
    redde s;
}

vacuum
charta_punctum (
    Charta* c,
       i32  atramentum,
       s32  x,
       s32  y,
       f32  vis)
{
    i8* p;
    i8  v;

    x    -= c->x0;
    y    -= c->y0;
    vis  = (vis > 1.0f ? 1.0f : vis) * c->vis;
    si (   x < ZEPHYRUM || y < ZEPHYRUM || x >= (s32)c->latitudo
        || y >= (s32)c->altitudo || vis <= 0.0f)
    {
        redde;
    }
    p = c->strata[atramentum] + (memoriae_index)y * c->latitudo + x;
    v = (i8)(vis >= 1.0f ? 255.0f : vis * 255.0f);
    si (v > *p)
    {
        *p = v;
    }
}

/* segmentum crassum: capsula cuius radius ab r0 ad r1 mutatur */
interior vacuum
_capsulam (
    Charta* c,
       i32  atramentum,
       f32  x0,
       f32  y0,
       f32  r0,
       f32  x1,
       f32  y1,
       f32  r1,
       f32  vis)
{
    f32 r    = (r0 > r1 ? r0 : r1) + 1.0f;
    s32 ax   = (s32)floor((f64)((x0 < x1 ? x0 : x1) - r));
    s32 bx   = (s32)ceil((f64)((x0 > x1 ? x0 : x1) + r));
    s32 ay   = (s32)floor((f64)((y0 < y1 ? y0 : y1) - r));
    s32 by   = (s32)ceil((f64)((y0 > y1 ? y0 : y1) + r));
    f32 d_x  = x1 - x0;
    f32 d_y  = y1 - y0;
    f32 q    = d_x * d_x + d_y * d_y;
    s32 x;
    s32 y;

    ax = ax < c->x0 ? c->x0 : ax;
    ay = ay < c->y0 ? c->y0 : ay;
    bx  = bx >= c->x0 + (s32)c->latitudo ? c->x0 + (s32)c->latitudo - I
        : bx;
    by  = by >= c->y0 + (s32)c->altitudo ? c->y0 + (s32)c->altitudo - I
        : by;
    per (y = ay; y <= by; y++)
    {
        per (x = ax; x <= bx; x++)
        {
            f32 px  = (f32)x - x0;
            f32 py  = (f32)y - y0;
            f32 t   = q > 0.0f ? (px * d_x + py * d_y) / q : 0.0f;
            f32 d;

            t   = t < 0.0f ? 0.0f : t > 1.0f ? 1.0f : t;
            px  -= d_x * t;
            py  -= d_y * t;
            d   = r0 + (r1 - r0) * t + 0.5f
                - (f32)sqrt((f64)(px * px + py * py));
            charta_punctum(c, atramentum, x, y,
                (d > 1.0f ? 1.0f : d) * vis);
        }
    }
}

/* semen lineae ex loco suo, non ex ordine ducendi */
interior i32
_semen_lineae (
              i32  semen,
     constans f32* p,
              s32  numerus)
{
    i32 h = _miscere(semen, (s32)(p[ZEPHYRUM] * 8.0f), (s32)(p[I]
        * 8.0f));

    redde _miscere(h, (s32)(p[numerus * II - II] * 8.0f),
        (s32)(p[numerus * II - I] * 8.0f));
}

vacuum
charta_ducere (
                Charta* c,
 constans ChartaStilus* stilus,
          constans f32* puncta,
                   s32  numerus)
{
    i32 semen;
    f32 tota     = 0.0f;
    f32 via      = 0.0f;
    f32 prior_x  = 0.0f;
    f32 prior_y  = 0.0f;
    f32 prior_r  = 0.0f;
    b32 prima    = VERUM;
    s32 k;

    si (numerus < II)
    {
        redde;
    }
    semen = _semen_lineae(c->semen, puncta, numerus);
    per (k = I; k < numerus; k++)
    {
        f32 d_x = puncta[k * II] - puncta[k * II - II];
        f32 d_y = puncta[k * II + I] - puncta[k * II - I];

        tota += (f32)sqrt((f64)(d_x * d_x + d_y * d_y));
    }
    si (tota <= 0.0f)
    {
        redde;
    }
    per (k = I; k < numerus; k++)
    {
        f32 x0      = puncta[k * II - II];
        f32 y0      = puncta[k * II - I];
        f32 d_x     = puncta[k * II] - x0;
        f32 d_y     = puncta[k * II + I] - y0;
        f32 longa   = (f32)sqrt((f64)(d_x * d_x + d_y * d_y));
        s32 partes  = (s32)ceil((f64)(longa / PASSUS));
        s32 j;

        per (j = prima ? ZEPHYRUM : I; j <= partes && partes > ZEPHYRUM;
            j++)
        {
            f32 t = (f32)j / (f32)partes;
            f32 w = via + longa * t;
            f32 u = w / tota;
            f32 e_x = (charta_strepitus(semen, w
                / stilus->tremoris_unda,
                0.5f) - 0.5f) * 2.0f * stilus->tremor;
            f32 e_y = (charta_strepitus(semen, w
                / stilus->tremoris_unda,
                40.5f) - 0.5f) * 2.0f * stilus->tremor;
            f32 p   = I - stilus->pressus + II * stilus->pressus
                * charta_strepitus(semen, w / 34.0f, 80.5f);
            f32 x = x0 + d_x * t + e_x;
            f32 y = y0 + d_y * t + e_y;
            f32 fin = u < 0.25f
                ? stilus->acumen_primum + (I - stilus->acumen_primum)
                    * u * 4.0f
                : u > 0.6f
                ? I - (I - stilus->acumen_ultimum) * (u - 0.6f) * 2.5f
                : 1.0f;
            f32 r   = stilus->latitudo * 0.5f * p * fin;

            si (!prima)
            {
                _capsulam(c, stilus->atramentum, prior_x, prior_y,
                    prior_r, x, y, r, stilus->vis);
            }
            prima    = FALSUM;
            prior_x  = x;
            prior_y  = y;
            prior_r  = r;
        }
        via += longa;
    }
}

vacuum
charta_lineam (
                Charta* c,
 constans ChartaStilus* stilus,
                   f32  x0,
                   f32  y0,
                   f32  x1,
                   f32  y1)
{
    f32 p[IV];

    p[ZEPHYRUM]  = x0;
    p[I]         = y0;
    p[II]        = x1;
    p[III]       = y1;
    charta_ducere(c, stilus, p, II);
}

/* versus polygoni: transitus ordinati in 'xs'; redde numerum */
interior s32
_transitus (
    constans f32* p,
             s32  n,
             f32  y,
             f32* xs)
{
    s32 m = ZEPHYRUM;
    s32 k;

    per (k = ZEPHYRUM; k < n && m < SECTIONES; k++)
    {
        constans f32* a = p + k * II;
        constans f32* b = p + ((k + I) % n) * II;

        si ((a[I] <= y) != (b[I] <= y))
        {
            f32 x = a[ZEPHYRUM] + (y - a[I]) / (b[I] - a[I])
                * (b[ZEPHYRUM] - a[ZEPHYRUM]);
            s32 j = m++;

            dum (j > ZEPHYRUM && xs[j - I] > x)
            {
                xs[j] = xs[j - I];
                j--;
            }
            xs[j] = x;
        }
    }
    redde m;
}

/* atramentum NEGATIVUM: tegere */
interior vacuum
_polygonum (
          Charta* c,
             s32  atramentum,
             f32  vis,
             f32  plena_y,
             f32  nulla_y,
    constans f32* p,
             s32  n)
{
    f32 xs[SECTIONES];
    f32 imum    = (f32)(c->y0 + (s32)c->altitudo);
    f32 summum  = (f32)c->y0;
    s32 dextra  = c->x0 + (s32)c->latitudo;
    s32 y;
    s32 k;

    per (k = ZEPHYRUM; k < n; k++)
    {
        imum    = p[k * II + I] < imum ? p[k * II + I] : imum;
        summum  = p[k * II + I] > summum ? p[k * II + I] : summum;
    }
    per (y = imum < (f32)c->y0 ? c->y0 : (s32)imum;
        y <= (s32)summum && y < c->y0 + (s32)c->altitudo; y++)
    {
        s32 m = _transitus(p, n, (f32)y + 0.5f, xs);
        f32 t = nulla_y > plena_y
            ? (nulla_y - (f32)y) / (nulla_y - plena_y) : 1.0f;

        t = t < 0.0f ? 0.0f : t > 1.0f ? 1.0f : t;

        per (k = ZEPHYRUM; k + I < m; k += II)
        {
            s32 a = xs[k] < (f32)c->x0 ? c->x0 : (s32)xs[k];
            s32 b = xs[k + I] > (f32)dextra ? dextra
                : (s32)xs[k + I];
            s32 x;

            si (atramentum < ZEPHYRUM)
            {
                i32 s;

                per (s = ZEPHYRUM; s < CHARTA_ATRAMENTA && b > a; s++)
                {
                    memset(c->strata[s] + (memoriae_index)(y - c->y0)
                        * c->latitudo + (a - c->x0), ZEPHYRUM,
                        (memoriae_index)(b - a));
                }
                perge;
            }
            per (x = a; x < b; x++)
            {
                charta_punctum(c, (i32)atramentum, x, y, vis * t);
            }
        }
    }
}

vacuum
charta_implere (
          Charta* c,
             i32  atramentum,
             f32  vis,
    constans f32* puncta,
             s32  numerus)
{
    _polygonum(c, (s32)atramentum, vis, 0.0f, 0.0f, puncta,
        numerus);
}

vacuum
charta_lavare (
          Charta* c,
             i32  atramentum,
             f32  vis,
             f32  plena_y,
             f32  nulla_y,
    constans f32* puncta,
             s32  numerus)
{
    _polygonum(c, (s32)atramentum, vis, plena_y, nulla_y, puncta,
        numerus);
}

vacuum
charta_tegere (
          Charta* c,
    constans f32* puncta,
             s32  numerus)
{
    _polygonum(c, -I, 0.0f, 0.0f, 0.0f, puncta, numerus);
}


/* ==================================================
 * Papyrus
 * ================================================== */

Imago
charta_imaginem_facere (
    constans Charta* c,
            Piscina* piscina)
{
    Imago imago = imago_creare(c->latitudo, c->altitudo, 255, 255, 255,
        255, piscina);
      i32 s     = c->semen + 101;
      s32 x;
      s32 y;
      i32 k;

    si (!imago.pixela)
    {
        redde imago;
    }
    per (y = ZEPHYRUM; y < (s32)c->altitudo; y++)
    {
        per (x = ZEPHYRUM; x < (s32)c->latitudo; x++)
        {
            memoriae_index q = (memoriae_index)y * c->latitudo
                + (memoriae_index)x;
                       f32 px = (f32)(x + c->x0);
                       f32 py = (f32)(y + c->y0);
                       f32 nubes
                           = charta_strepitus(s, px / 520.0f, py
                               / 520.0f) * 0.5f
                           + charta_strepitus(s + I, px / 170.0f, py
                               / 170.0f)
                           * 0.3f
                           + charta_strepitus(s + II, px / 46.0f, py
                               / 46.0f)
                           * 0.2f;
                       f32 granum
                           = charta_strepitus(s + III, px / 2.3f, py
                               / 2.3f);
            /* fibrae: strepitus in longum tractus */
                       f32 fibra
                           = charta_strepitus(s + IV, px / 38.0f, py
                               / 2.6f);
                       f32 ora = px < py ? px : py;
                       f32 lux;
                       f32 rgb[III];

            si ((f32)c->tota_latitudo - px < ora)
            {
                ora = (f32)c->tota_latitudo - px;
            }
            si ((f32)c->tota_altitudo - py < ora)
            {
                ora = (f32)c->tota_altitudo - py;
            }
            ora  = ora / ((f32)c->tota_latitudo * 0.09f)
                + (nubes - 0.5f) * 1.1f;
            ora  = ora > 1.0f ? 0.0f : ora < 0.0f ? 1.0f
                : (1.0f - ora) * (1.0f - ora);
            lux  = 1.0f - (nubes - 0.5f) * 0.15f - ora * 0.20f
                + (granum - 0.5f) * 0.045f + (fibra - 0.5f) * 0.03f;
            rgb[ZEPHYRUM]  = 236.0f * lux;
            rgb[I]         = 220.0f * lux - ora * 7.0f;
            rgb[II]        = 184.0f * lux - ora * 16.0f;
            per (k = CHARTA_ATRAMENTA; k-- > ZEPHYRUM; )
            {
                constans Atramentum* a  = &ATRAMENTA[k];
                f32 vis                 = (f32)c->strata[k][q] / 255.0f;

                si (vis <= 0.0f)
                {
                    perge;
                }
                /* papyrus aspera atramentum inaequaliter bibit */
                vis *= a->vis * (k >= CHARTA_LAVATIO_FUSCA
                    ? 0.70f + nubes * 0.45f + granum * 0.10f
                    : 0.80f + granum * 0.20f);
                rgb[ZEPHYRUM]  += (a->r - rgb[ZEPHYRUM]) * vis;
                rgb[I]         += (a->g - rgb[I]) * vis;
                rgb[II]        += (a->b - rgb[II]) * vis;
            }
            per (k = ZEPHYRUM; k < III; k++)
            {
                imago.pixela[q * IV + k] = (i8)(rgb[k] < 0.0f ? 0.0f
                    : rgb[k] > 255.0f ? 255.0f : rgb[k]);
            }
        }
    }
    redde imago;
}
