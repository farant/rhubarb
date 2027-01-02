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

/* radices octo bitorum numerorum 64 .. 255 (bita summa VIII) */
hic_manens constans i8 RADICES[192] = {
    128, 129, 130, 131, 132, 133, 134, 135, 136, 137, 138, 139,
    140, 141, 142, 143, 143, 144, 145, 146, 147, 148, 149, 150,
    150, 151, 152, 153, 154, 155, 155, 156, 157, 158, 159, 159,
    160, 161, 162, 163, 163, 164, 165, 166, 167, 167, 168, 169,
    170, 170, 171, 172, 173, 173, 174, 175, 175, 176, 177, 178,
    178, 179, 180, 181, 181, 182, 183, 183, 184, 185, 185, 186,
    187, 187, 188, 189, 189, 190, 191, 191, 192, 193, 193, 194,
    195, 195, 196, 197, 197, 198, 199, 199, 200, 201, 201, 202,
    203, 203, 204, 204, 205, 206, 206, 207, 207, 208, 209, 209,
    210, 211, 211, 212, 212, 213, 214, 214, 215, 215, 216, 217,
    217, 218, 218, 219, 219, 220, 221, 221, 222, 222, 223, 223,
    224, 225, 225, 226, 226, 227, 227, 228, 229, 229, 230, 230,
    231, 231, 232, 232, 233, 234, 234, 235, 235, 236, 236, 237,
    237, 238, 238, 239, 239, 240, 241, 241, 242, 242, 243, 243,
    244, 244, 245, 245, 246, 246, 247, 247, 248, 248, 249, 249,
    250, 250, 251, 251, 252, 252, 253, 253, 254, 254, 255, 255
};

/* radix quadrata integra (pavimentum). Numerus sursum ita movetur ut
 * bita summa adsint; duae divisiones tabulam ad XXXII bita acuunt; in
 * fine quadratis ipsis corrigitur, ergo semper exacta est */
i32
fixus_radix (
    i64 v)
{
    i64 n = v;
    i64 u;
    i32 motus = ZEPHYRUM;      /* bina bita */

    si (v == ZEPHYRUM)
    {
        redde ZEPHYRUM;
    }
    si (!(n >> 32))
    { n <<= 32; motus += XVI;
    }
    si (!(n >> 48))
    { n <<= XVI; motus += VIII;
    }
    si (!(n >> 56))
    { n <<= VIII; motus += IV;
    }
    si (!(n >> 60))
    { n <<= IV; motus += II;
    }
    si (!(n >> 62))
    { n <<= II; motus += I;
    }
    u = (i64)RADICES[(n >> 56) - 64u];
    u = (u << VII) + (i64)((i32)(n >> 41) / (i32)u);
    u = (u << XV) + (n >> XVII) / u;
    u >>= motus;
    si (u > (i64)0xFFFFFFFFu)
    {
        u = (i64)0xFFFFFFFFu;
    }
    dum (u * u > v)
    {
        u--;
    }
    dum (u < (i64)0xFFFFFFFFu && (u + I) * (u + I) <= v)
    {
        u++;
    }
    redde (i32)u;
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
