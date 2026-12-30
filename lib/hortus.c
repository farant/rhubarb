/* hortus.c - vide hortus.h */

#include "hortus.h"
#include "kana.h"
#include <math.h>
#include <string.h>

#define ORDINES            X
#define COLUMNAE           V
#define SCRIPTURARUM       II
#define KATAKANA           0x60u       /* ab hiragana */
#define PRIMA_HIRAGANA     0x3041u
#define PRIMA_KATAKANA     0x30A1u

#define CELERITAS          6.2f
#define ACCELERATIO        9.0f        /* per secundam, ad metam */
#define SAXI_X             1.15f       /* semilatera, lusor inclusus */
#define SAXI_Z             0.62f
#define SAXI_SEMILATUS     0.85f
#define SAXI_ALTITUDO      2.2f
#define PROPE_X            1.25f
#define PROPE_Z            2.9f        /* ante faciem */
#define STATIO_Z           1.7f        /* ubi petitor sistit */
#define PALATIO_X          0.28f
#define PALATIO_Z          0.95f
#define HAERERE            0.7f
#define SEMITAE_SEMILATUS  1.0f
#define ORAE_X             17.3f       /* via extra columnas */

/* tabula kana: ordo consonans, columna vocalis; 0: locus non est. N
 * sola in ordine ultimo medium tenet */
hic_manens constans i32 TABULA[ORDINES][COLUMNAE] = {
    { 0x3042u, 0x3044u, 0x3046u, 0x3048u, 0x304Au },
    { 0x304Bu, 0x304Du, 0x304Fu, 0x3051u, 0x3053u },
    { 0x3055u, 0x3057u, 0x3059u, 0x305Bu, 0x305Du },
    { 0x305Fu, 0x3061u, 0x3064u, 0x3066u, 0x3068u },
    { 0x306Au, 0x306Bu, 0x306Cu, 0x306Du, 0x306Eu },
    { 0x306Fu, 0x3072u, 0x3075u, 0x3078u, 0x307Bu },
    { 0x307Eu, 0x307Fu, 0x3080u, 0x3081u, 0x3082u },
    { 0x3084u, 0u, 0x3086u, 0u, 0x3088u },
    { 0x3089u, 0x308Au, 0x308Bu, 0x308Cu, 0x308Du },
    { 0x308Fu, 0u, 0x3093u, 0u, 0x3092u }
};

i32
hortus_signum_runae (
    i32 runa)
{
    redde runa >= PRIMA_KATAKANA
        ? KANA_PER_SCRIPTURAM + runa - PRIMA_KATAKANA
        : runa - PRIMA_HIRAGANA;
}

/* fors constans runae, -1 .. 1 */
interior f32
_palatio (
    i32 runa,
    i32 semen)
{
    i32 h = runa * 2654435761u ^ semen * 1597334677u;

    h  = (h ^ h >> XV) * 0x2C1B3C6Du;
    redde (f32)((h ^ h >> XIII) & 0xFFu) / 127.5f - 1.0f;
}

vacuum
hortus_incipere (
              Hortus* h,
   constans Eruditio* e)
{
    i32 n = ZEPHYRUM;
    i32 s;
    i32 o;
    i32 c;

    memset(h, ZEPHYRUM, magnitudo(*h));
    per (s = ZEPHYRUM; s < SCRIPTURARUM; s++)
    {
        per (o = ZEPHYRUM; o < ORDINES; o++)
        {
            per (c = ZEPHYRUM; c < COLUMNAE; c++)
            {
                HortusLapis* l = &h->lapides[n];

                si (TABULA[o][c] == ZEPHYRUM || n >= HORTUS_LAPIDUM)
                {
                    perge;
                }
                n++;
                l->runa       = TABULA[o][c] + s * KATAKANA;
                l->signum     = hortus_signum_runae(l->runa);
                /* a semita foras: A utrimque semitae proxima, ergo
                 * quae primae discuntur statim videntur */
                l->x          = HORTUS_SEMITA
                    + HORTUS_GRADUS_X * (f32)c;
                l->x          = s == ZEPHYRUM ? -l->x : l->x;
                l->z          = -HORTUS_GRADUS_Z * (f32)o;
                /* non ordo militum: quisque paulum e loco */
                l->x         += PALATIO_X * _palatio(l->runa, I);
                l->z         += PALATIO_Z * _palatio(l->runa, II);
                l->notus      = eruditio_signum_notum(e,
                    LINGUA_IAPONICA, l->signum);
                l->exercitia  = eruditio_signi_exercitia(e,
                    LINGUA_IAPONICA, l->signum);
                h->notorum   += l->notus ? I : ZEPHYRUM;
            }
        }
    }
    h->z          = HORTUS_INITIUM_Z - 2.0f;
    h->angulus    = 3.14159265f;
    h->proximus   = HORTUS_NULLUS;
    h->petitus    = HORTUS_NULLUS;
    h->exercitus  = HORTUS_NULLUS;
}

interior f32
_cogere (
    f32 v,
    f32 minimum,
    f32 maximum)
{
    redde v < minimum ? minimum : v > maximum ? maximum : v;
}

/* e lapide per latus proximum exprimere */
interior vacuum
_exprimere (
    Hortus* h)
{
    i32 k;

    per (k = ZEPHYRUM; k < HORTUS_LAPIDUM; k++)
    {
        constans HortusLapis* l  = &h->lapides[k];
                         f32  dx = h->x - l->x;
                         f32  dz = h->z - l->z;
                         f32  px = SAXI_X - (dx < 0.0f ? -dx : dx);
                         f32  pz = SAXI_Z - (dz < 0.0f ? -dz : dz);

        si (!l->notus || px <= 0.0f || pz <= 0.0f)
        {
            perge;
        }
        si (px < pz)
        {
            h->x += dx < 0.0f ? -px : px;
        }
        alioquin
        {
            h->z += dz < 0.0f ? -pz : pz;
        }
    }
}

interior vacuum
_proximum_invenire (
    Hortus* h)
{
    f32 minimum = 1.0e9f;
    i32 k;

    h->proximus = HORTUS_NULLUS;
    per (k = ZEPHYRUM; k < HORTUS_LAPIDUM; k++)
    {
        constans HortusLapis* l  = &h->lapides[k];
                         f32  dx = h->x - l->x;
                         f32  dz = h->z - l->z;
                         f32  d  = dx * dx + dz * dz;

        si (   l->notus && dx > -PROPE_X && dx < PROPE_X && dz > 0.0f
            && dz < PROPE_Z && d < minimum)
        {
            minimum      = d;
            h->proximus  = k;
        }
    }
}

vacuum
hortus_petere (
    Hortus* h,
       i32  lapis,
       f32  x,
       f32  z)
{
    h->petit    = VERUM;
    h->petitus  = lapis < HORTUS_LAPIDUM && h->lapides[lapis].notus
        ? lapis : HORTUS_NULLUS;
    h->haeret   = 0.0f;
    si (h->petitus != HORTUS_NULLUS)
    {
        x = h->lapides[lapis].x;
        z = h->lapides[lapis].z + STATIO_Z;
    }
    h->petitus_x  = _cogere(x, -HORTUS_LATUS, HORTUS_LATUS);
    h->petitus_z  = _cogere(z, HORTUS_FINIS_Z, HORTUS_INITIUM_Z);
}

/* pars segmenti in intervallo [-m, m] axis unius: *a, *b coguntur.
 * FALSUM: vacua */
interior b32
_partem_secare (
     f32  p,
     f32  d,
     f32  m,
     f32* a,
     f32* b)
{
    f32 u;
    f32 v;

    si (d > -0.0001f && d < 0.0001f)
    {
        redde p > -m && p < m;
    }
    u   = (-m - p) / d;
    v   = (m - p) / d;
    *a  = u < v ? (u > *a ? u : *a) : (v > *a ? v : *a);
    *b  = u < v ? (v < *b ? v : *b) : (u < *b ? u : *b);
    redde *a < *b;
}

/* via recta ad (x, z) sine lapide */
interior b32
_libera (
    constans Hortus* h,
                f32  x,
                f32  z)
{
    i32 k;

    per (k = ZEPHYRUM; k < HORTUS_LAPIDUM; k++)
    {
        constans HortusLapis* l = &h->lapides[k];
                         f32  a = 0.0f;
                         f32  b = 1.0f;

        si (   l->notus
            && _partem_secare(h->x - l->x, x - h->x, SAXI_X - 0.01f, &a,
                &b)
            && _partem_secare(h->z - l->z, z - h->z, SAXI_Z - 0.01f, &a,
                &b))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

/* spatium inter ordines in quo @z est; 0 ante primum */
interior i32
_spatium (
    f32 z)
{
    redde z > 0.0f ? ZEPHYRUM : (i32)(-z / HORTUS_GRADUS_Z) + I;
}

/* voluntas petentis: recta si licet, aliter per spatium inter ordines
 * ad semitam (aut circa oram), per eam ad spatium metae, deinde recta.
 * VERUM: pervenit */
interior b32
_petitum_sequi (
    Hortus* h,
       f32* x,
       f32* z,
       f32  secundae)
{
    f32 mx = h->petitus_x;
    f32 mz = h->petitus_z;
    f32 dx = mx - h->x;
    f32 dz = mz - h->z;
    f32 d  = (f32)sqrt((f64)(dx * dx + dz * dz));

    *x         = 0.0f;
    *z         = 0.0f;
    h->haeret  = h->vx * h->vx + h->vz * h->vz < 0.25f
        ? h->haeret + secundae : 0.0f;
    si (d < 0.14f || h->haeret > HAERERE)
    {
        h->petit = FALSUM;
        redde d < 0.6f;
    }
    si (!_libera(h, mx, mz))
    {
        f32 ora    = h->x + mx > 0.0f ? ORAE_X : -ORAE_X;
        f32 per_se = (f32)fabs((f64)h->x) + (f32)fabs((f64)mx);
        f32 circa  = (f32)fabs((f64)(ora - h->x))
            + (f32)fabs((f64)(ora - mx));
        f32 via    = per_se < circa ? 0.0f : ora;

        f32 medium = HORTUS_GRADUS_Z * (0.5f - (f32)_spatium(mz));
        b32 idem   = _spatium(h->z) == _spatium(mz);

        /* per medium spatium metae ad columnam eius */
        mz = medium;
        si (!_libera(h, mx, mz))
        {
            si (!idem && (f32)fabs((f64)(h->x - via))
                > SEMITAE_SEMILATUS)
            {
                /* in medio spatii sui ad viam */
                mx = via;
                mz = HORTUS_GRADUS_Z * (0.5f - (f32)_spatium(h->z));
            }
            si (idem || mx != via || !_libera(h, mx, mz))
            {
                mx = h->x;
            }
        }
        d = 1.0e3f;
    }
    dx  = mx - h->x;
    dz  = mz - h->z;
    {
        f32 l = (f32)sqrt((f64)(dx * dx + dz * dz)) + 0.0001f;
        f32 v = d < 1.0f ? 0.3f + 0.7f * d : 1.0f;

        *x = dx / l * v;
        *z = dz / l * v;
    }
    redde FALSUM;
}

b32
hortus_gradi (
    Hortus* h,
       f32  x,
       f32  z,
       f32  secundae)
{
    f32 l = (f32)sqrt((f64)(x * x + z * z));
    f32 k = 1.0f - (f32)exp((f64)(secundae * -ACCELERATIO));
    b32 pervenit = FALSUM;

    si (h->modus == HORTUS_EXERCET)
    {
        h->vx  = 0.0f;
        h->vz  = 0.0f;
        redde FALSUM;
    }
    si (l > 0.2f)
    {
        h->petit = FALSUM;
        si (l > 1.0f)
        {
            x /= l;
            z /= l;
        }
    }
    alioquin si (h->petit)
    {
        pervenit = _petitum_sequi(h, &x, &z, secundae);
    }
    alioquin
    {
        x = 0.0f;
        z = 0.0f;
    }
    h->vx += (x * CELERITAS - h->vx) * k;
    h->vz += (z * CELERITAS - h->vz) * k;
    h->x   = _cogere(h->x + h->vx * secundae, -HORTUS_LATUS,
        HORTUS_LATUS);
    h->z   = _cogere(h->z + h->vz * secundae, HORTUS_FINIS_Z,
        HORTUS_INITIUM_Z);
    _exprimere(h);
    _proximum_invenire(h);
    si (h->vx * h->vx + h->vz * h->vz > 0.1f)
    {
        f32 meta = (f32)atan2((f64)h->vx, (f64)h->vz);
        f32 d    = meta - h->angulus;

        d            -= 6.2831853f * (f32)floor((f64)(d / 6.2831853f
            + 0.5f));
        h->angulus   += d * (1.0f - (f32)exp((f64)(secundae
            * -12.0f)));
    }
    si (pervenit && h->petitus != HORTUS_NULLUS
        && h->proximus == h->petitus)
    {
        h->petitus = HORTUS_NULLUS;
        redde VERUM;
    }
    redde FALSUM;
}

i32
hortus_lapidem_tangere (
    constans Hortus* h,
                f32  ox,
                f32  oy,
                f32  oz,
                f32  dx,
                f32  dy,
                f32  dz)
{
    f32 minimum = 1.0e9f;
    i32 tactus  = HORTUS_NULLUS;
    i32 k;

    per (k = ZEPHYRUM; dz < -0.0001f && k < HORTUS_LAPIDUM; k++)
    {
        constans HortusLapis* l   = &h->lapides[k];
                         f32  via = (l->z + 0.2f - oz) / dz;
                         f32  x   = ox + dx * via - l->x;
                         f32  y   = oy + dy * via;

        si (   l->notus && via > 0.0f && via < minimum
            && x > -SAXI_SEMILATUS && x < SAXI_SEMILATUS && y > 0.0f
            && y < SAXI_ALTITUDO)
        {
            minimum  = via;
            tactus   = k;
        }
    }
    redde tactus;
}

b32
hortus_exercere (
    Hortus* h)
{
    si (h->modus == HORTUS_EXERCET || h->proximus == HORTUS_NULLUS)
    {
        redde FALSUM;
    }
    h->modus      = HORTUS_EXERCET;
    h->exercitus  = h->proximus;
    h->petit      = FALSUM;
    redde VERUM;
}

b32
hortus_perficere (
      Hortus* h,
    Eruditio* e)
{
    HortusLapis* l;

    si (h->exercitus == HORTUS_NULLUS)
    {
        redde FALSUM;
    }
    l = &h->lapides[h->exercitus];
    (vacuum)eruditio_signum_exercere(e, LINGUA_IAPONICA, l->signum);
    l->exercitia = eruditio_signi_exercitia(e, LINGUA_IAPONICA,
        l->signum);
    redde l->exercitia <= HORTUS_FLORUM;
}

vacuum
hortus_desinere (
    Hortus* h)
{
    h->modus      = HORTUS_AMBULAT;
    h->exercitus  = HORTUS_NULLUS;
}

vacuum
hortus_florem (
    constans HortusLapis* l,
                     i32  k,
                     f32* x,
                     f32* z,
                     i32* color,
                     f32* scala)
{
    /* alternis lateribus lapidis, deinde ante eum humiles */
    i32 s = (l->runa * 977u + k * 7919u + XI) * 2654435761u;
    f32 a = (f32)(s >> VIII & 0xFFu) / 255.0f;
    f32 b = (f32)(s >> XVI & 0xFFu) / 255.0f;
    f32 c = (f32)(s >> XXIV & 0xFFu) / 255.0f;

    si (k % III == II)
    {
        *x = -0.75f + 1.5f * a;
        *z = 0.42f + 0.3f * b;
    }
    alioquin
    {
        *x = (0.88f + 0.34f * a) * (k % III == ZEPHYRUM ? -1.0f : 1.0f);
        *z = -0.25f + 0.85f * b;
    }
    *scala  = (k % III == II ? 0.72f : 1.0f) * (0.85f + 0.4f * c);
    *color  = (l->runa + k / V) % V;
}
