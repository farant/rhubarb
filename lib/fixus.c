/* fixus.c - vide fixus.h
 *
 * Ex lib/textura_genita.c extracta (2026-12-21), nihil mutatum:
 * digestum fixum texturae lapidis idem manet. */
#include "fixus.h"

#define UNUM      FIXUS_UNUM
#define DIMIDIUM  FIXUS_DIMIDIUM

s32
fixus_duc (
    s32 a,
    s32 b)
{
    redde (s32)(((s64)a * (s64)b) / UNUM);
}

s32
fixus_coge (
    s32 v,
    s32 imum,
    s32 summum)
{
    redde v < imum ? imum : (v > summum ? summum : v);
}

/* a + (b - a) * t */
s32
fixus_misce (
    s32 a,
    s32 b,
    s32 t)
{
    redde a + fixus_duc(b - a, t);
}

/* 0 infra a, UNUM supra b, lenis inter */
s32
fixus_gradatio (
    s32 a,
    s32 b,
    s32 v)
{
    s32 t;

    si (v <= a)
    {
        redde ZEPHYRUM;
    }
    si (v >= b)
    {
        redde UNUM;
    }
    t = (s32)(((s64)(v - a) * UNUM) / (b - a));
    redde fixus_duc(fixus_duc(t, t), III * UNUM - II * t);
}

/* dispersio trium numerorum in XXXII bita */
i32
fixus_dispersio (
    i32 x,
    i32 y,
    i32 s)
{
    i32 h = x * 0x9E3779B1u ^ y * 0x85EBCA77u ^ s * 0xC2B2AE3Du;

    h ^= h >> XV;
    h *= 0x2C1B3C6Du;
    h ^= h >> XII;
    h *= 0x297A2D39u;
    h ^= h >> XV;
    redde h;
}

/* [0, UNUM) */
s32
fixus_fortuitum (
    i32 x,
    i32 y,
    i32 s)
{
    redde (s32)(fixus_dispersio(x, y, s) >> XVI);
}

/* radix quadrata integra (pavimentum) */
i32
fixus_radix (
    i64 v)
{
    i64 r    = ZEPHYRUM;
    i64 bit  = (i64)I << 62;

    dum (bit > v)
    {
        bit >>= II;
    }
    dum (bit != ZEPHYRUM)
    {
        si (v >= r + bit)
        {
            v -= r + bit;
            r = (r >> I) + bit;
        }
        alioquin
        {
            r >>= I;
        }
        bit >>= II;
    }
    redde (i32)r;
}

/* strepitus valoris repetens: 'periodus' cellulae per tegulam */
s32
fixus_strepitus (
    s32 x,
    s32 y,
    i32 periodus,
    i32 semen)
{
    i32 fx   = (i32)x * periodus;
    i32 f_y  = (i32)y * periodus;
    i32 ix   = (fx >> XVI) % periodus;
    i32 i_y  = (f_y >> XVI) % periodus;
    i32 jx   = (ix + I) % periodus;
    i32 j_y  = (i_y + I) % periodus;
    s32 tx   = (s32)(fx & 0xFFFFu);
    s32 ty   = (s32)(f_y & 0xFFFFu);
    s32 a;
    s32 b;

    tx = fixus_duc(fixus_duc(tx, tx), III * UNUM - II * tx);
    ty = fixus_duc(fixus_duc(ty, ty), III * UNUM - II * ty);
    a   = fixus_misce(fixus_fortuitum(ix, i_y, semen),
        fixus_fortuitum(jx, i_y, semen),
        tx);
    b   = fixus_misce(fixus_fortuitum(ix, j_y, semen),
        fixus_fortuitum(jx, j_y, semen),
        tx);
    redde fixus_misce(a, b, ty);
}

/* summa octavarum (periodus duplicatur, pondus dimidiatur):
 * [0, UNUM) */
s32
fixus_moles (
    s32 x,
    s32 y,
    i32 periodus,
    i32 octavae,
    i32 semen)
{
    s32 summa   = ZEPHYRUM;
    s32 pondus  = DIMIDIUM;
    s32 totum   = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < octavae; k++)
    {
        summa   += fixus_duc(fixus_strepitus(x, y, periodus, semen
            + k * 131u),
            pondus);
        totum     += pondus;
        pondus    /= II;
        periodus  *= II;
    }
    redde (s32)(((s64)summa * UNUM) / totum);
}

/* cellulae repetentes (Worley): distantia ad punctum proximum et
 * secundum (in cellulis, UNUM = latus cellulae), signum cellulae
 * proximae, et vector a puncto proximo ad locum (a_x, a_y) */
vacuum
fixus_cellulae (
    s32  x,
    s32  y,
    i32  periodus,
    i32  semen,
    s32* prima,
    s32* secunda,
    i32* signum,
    s32* a_x,
    s32* a_y)
{
    i32 fx    = (i32)x * periodus;
    i32 f_y   = (i32)y * periodus;
    s32 cx    = (s32)(fx >> XVI);
    s32 cy    = (s32)(f_y >> XVI);
    s32 tx    = (s32)(fx & 0xFFFFu);
    s32 ty    = (s32)(f_y & 0xFFFFu);
    i64 d_i   = (i64)IX * UNUM * UNUM;
    i64 d_ii  = (i64)IX * UNUM * UNUM;
    s32 i;
    s32 j;

    *signum  = ZEPHYRUM;
    *a_x     = ZEPHYRUM;
    *a_y     = ZEPHYRUM;
    per (j = -I; j <= I; j++)
    {
        per (i = -I; i <= I; i++)
        {
            i32 qx = (i32)((cx + i + (s32)periodus) % (s32)periodus);
            i32 qy = (i32)((cy + j + (s32)periodus) % (s32)periodus);
            s32 px = i * UNUM + fixus_fortuitum(qx, qy, semen) - tx;
            s32 py = j * UNUM + fixus_fortuitum(qy, qx, semen + 977u)
                - ty;
            i64 d = (i64)((s64)px * px + (s64)py * py);

            si (d < d_i)
            {
                d_ii     = d_i;
                d_i      = d;
                *signum  = qy * periodus + qx;
                *a_x     = -px;
                *a_y     = -py;
            }
            alioquin si (d < d_ii)
            {
                d_ii = d;
            }
        }
    }
    *prima    = (s32)fixus_radix(d_i);
    *secunda  = (s32)fixus_radix(d_ii);
}

vacuum
fixus_cellam (
    s32  p,
    s32  latus,
    s32* cella,
    s32* pars)
{
    s32 c;
    s32 r;

    si (latus < I)
    {
        latus = I;
    }
    c = p / latus;
    r = p - c * latus;
    si (r < ZEPHYRUM)
    {
        c--;
        r += latus;
    }
    *cella  = c;
    *pars   = (s32)(((s64)r * UNUM) / latus);
}

i32
fixus_dispersio_spatii (
    s32 x,
    s32 y,
    s32 z,
    i32 s)
{
    redde fixus_dispersio((i32)x, (i32)y,
        fixus_dispersio((i32)z, s, 0x51ED270Bu));
}

s32
fixus_strepitus_spatii (
    constans s32* cella,
    constans s32* pars,
             i32  semen)
{
    s32 t[III];
    s32 v[VIII];
    i32 k;

    per (k = ZEPHYRUM; k < III; k++)
    {
        t[k] = fixus_duc(fixus_duc(pars[k], pars[k]),
            III * UNUM - II * pars[k]);
    }
    per (k = ZEPHYRUM; k < VIII; k++)
    {
        v[k] = (s32)(fixus_dispersio_spatii(
            cella[ZEPHYRUM] + (s32)(k & I),
            cella[I] + (s32)((k >> I) & I),
            cella[II] + (s32)((k >> II) & I), semen) >> XVI);
    }
    per (k = ZEPHYRUM; k < IV; k++)
    {
        v[k] = fixus_misce(v[k * II], v[k * II + I], t[ZEPHYRUM]);
    }
    v[ZEPHYRUM]  = fixus_misce(v[ZEPHYRUM], v[I], t[I]);
    v[I]         = fixus_misce(v[II], v[III], t[I]);
    redde fixus_misce(v[ZEPHYRUM], v[I], t[II]);
}

vacuum
fixus_cellulae_spatii (
    constans s32* cella,
    constans s32* pars,
             i32  semen,
             s32* prima,
             s32* secunda,
             i32* signum,
             s32* a)
{
    i64 d_i   = (i64)XXVII * UNUM * UNUM;
    i64 d_ii  = (i64)XXVII * UNUM * UNUM;
    s32 i;
    s32 j;
    s32 k;

    *signum      = ZEPHYRUM;
    a[ZEPHYRUM]  = a[I] = a[II] = ZEPHYRUM;
    per (k = -I; k <= I; k++)
    {
        per (j = -I; j <= I; j++)
        {
            per (i = -I; i <= I; i++)
            {
                /* dispersio una: tres partes denorum bitorum */
                i32 h = fixus_dispersio_spatii(cella[ZEPHYRUM] + i,
                    cella[I] + j, cella[II] + k, semen);
                s32 p_x = i * UNUM + (s32)((h & 0x3FFu) << VI)
                    - pars[ZEPHYRUM];
                s32 p_y = j * UNUM + (s32)(((h >> X) & 0x3FFu) << VI)
                    - pars[I];
                s32 p_z = k * UNUM + (s32)(((h >> XX) & 0x3FFu) << VI)
                    - pars[II];
                i64 d = (i64)((s64)p_x * p_x + (s64)p_y * p_y
                    + (s64)p_z * p_z);

                si (d < d_i)
                {
                    d_ii         = d_i;
                    d_i          = d;
                    *signum      = h;
                    a[ZEPHYRUM]  = -p_x;
                    a[I]         = -p_y;
                    a[II]        = -p_z;
                }
                alioquin si (d < d_ii)
                {
                    d_ii = d;
                }
            }
        }
    }
    *prima    = (s32)fixus_radix(d_i);
    *secunda  = (s32)fixus_radix(d_ii);
}

i8
fixus_octetus (
    s32 v)
{
    v = fixus_coge(v, ZEPHYRUM, UNUM);
    redde (i8)((v * CCLV + DIMIDIUM) / UNUM);
}
