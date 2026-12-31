/* lapis_statua.c - vide lapis_statua.h */

#include "lapis_statua.h"
#include "statua_structor.h"
#include <math.h>
#include <string.h>

#define ORA            XX        /* puncta orae saxi */
#define PI_BINUM       6.28318530717959
#define GRADUS_IN_RAD  (3.14159265358979 / 180.0)
#define ORDINES        IV        /* anuli a fronte ad tergum */
#define MATERIAE       III
#define GRANI_LATUS    256u      /* pixela tegulae saxi */
#define GRANI_TEGULA   0.36f     /* unitates: densitas ut in facie */

/* fors in [0, 1) */
interior f32
_fors (
    i32* status)
{
    *status = *status * 1664525u + 1013904223u;
    redde (f32)((*status >> VIII) & 0xFFFFu) / 65536.0f;
}

/* ora frontis: quadratum rotundatum, supra angustius, infra latius;
 * summum in latus unum surgit, ut saxum e monte sit, non opus fabri */
interior vacuum
_oram_facere (
                   i32* status,
    StereometriaVector* ora)
{
    f32 latus   = _fors(status) < 0.5f ? -1.0f : 1.0f;
    f32 clivus  = 0.16f + 0.34f * _fors(status);
    f32 vertex  = 0.1f + 0.5f * _fors(status);
    i32 k;

    per (k = ZEPHYRUM; k < ORA; k++)
    {
        f64 a = PI_BINUM * ((f64)k + 0.5) / (f64)ORA;
        f64 c = cos(a);
        f64 s = sin(a);
        f64 n = sqrt(sqrt(c * c * c * c + s * s * s * s));
        f32 x = (f32)(c / n);
        f32 y = (f32)(s / n);
        f32 r = 0.97f + 0.09f * _fors(status);

        x *= 0.79f * r * (1.0f - 0.10f * y);
        y  = y > 0.0f ? y * 0.90f * (0.96f + 0.12f * _fors(status))
            : y * 1.2f;
        si (y > 0.5f)
        {
            f32 d = x * latus + 0.45f;

            y += d > 0.0f ? clivus * (d < 0.45f + vertex ? d
                : 0.45f + vertex - (d - 0.45f - vertex) * 1.6f) : 0.0f;
        }
        ora[k] = stereometria_vector(x, LAPIS_FACIEI_Y + y, 0.0f);
    }
}

/* fors cellae in reticulo quod utrimque repetit */
interior s32
_cella (
    i32 x,
    i32 y,
    i32 latus,
    i32 semen)
{
    i32 h = (x % latus) * 0x9E3779B1u ^ (y % latus) * 0x85EBCA77u
        ^ semen * 0xC2B2AE3Du;

    h = (h ^ h >> XV) * 0x2C1B3C6Du;
    redde (s32)((h ^ h >> XII) & 0xFFu);
}

/* strepitus lenis, 0 .. 255; @latus cellae per tegulam, potentia II */
interior s32
_strepitus (
    i32 x,
    i32 y,
    i32 latus,
    i32 semen)
{
    i32 gradus  = GRANI_LATUS / latus;
    i32 cx      = x / gradus;
    i32 cy      = y / gradus;
    s32 u       = (s32)((x % gradus) * CCLVI / gradus);
    s32 v       = (s32)((y % gradus) * CCLVI / gradus);
    s32 a      = _cella(cx, cy, latus, semen) * (256 - u)
        + _cella(cx + I, cy, latus, semen) * u;
    s32 b      = _cella(cx, cy + I, latus, semen) * (256 - u)
        + _cella(cx + I, cy + I, latus, semen) * u;

    redde (a * (256 - v) + b * v) >> XVI;
}

/* granum saxi, ut facies levigata: circa album, colorem materiae
 * minuit */
interior b32
_granum_facere (
    Piscina* piscina,
      Imago* imago)
{
    i32 x;
    i32 y;

    imago->latitudo = GRANI_LATUS;
    imago->altitudo = GRANI_LATUS;
    imago->pixela    = (i8*)piscina_allocare(piscina, GRANI_LATUS
        * GRANI_LATUS * IV);
    per (y = ZEPHYRUM; imago->pixela && y < GRANI_LATUS; y++)
    {
        per (x = ZEPHYRUM; x < GRANI_LATUS; x++)
        {
             i8* p = imago->pixela + (y * GRANI_LATUS + x) * IV;
            s32  l = _strepitus(x, y, VIII, III);
            s32  v = 188 + (l * 24 >> VIII)
                + (_strepitus(x, y, 64u, V) * 26 >> VIII)
                + (_cella(x, y, GRANI_LATUS, IX) * 16 >> VIII);

            p[ZEPHYRUM]  = (i8)v;
            p[I]         = (i8)(v - 2);
            p[II]        = (i8)(v - 10 + (l >> V));
            p[III]       = 255u;
        }
    }
    redde imago->pixela != NIHIL;
}

b32
lapis_saxum_struere (
         Piscina* piscina,
             i32  semen,
    FormaLocanda* saxum)
{
    /* frons paulum intra faciem: tegulae ei superstant */
    hic_manens constans f32 AUGMENTA[ORDINES]  = { 0.93f, 1.05f, 1.03f,
        0.84f };
    hic_manens constans f32 PROFUNDA[ORDINES]  = {
        LAPIS_FACIEI_Z - 0.012f, 0.13f, -0.14f, -0.26f };
    hic_manens constans f32 COLORES[MATERIAE][III] = {
        { 172.0f, 166.0f, 154.0f }, { 156.0f, 151.0f, 141.0f },
        { 182.0f, 176.0f, 162.0f } };
        StatuaStructor* s      = statua_structor_creare(piscina);
    StereometriaVector  ora[ORA];
    StereometriaVector  puncta[ORDINES][ORA];
    StereometriaVector  intus  = stereometria_vector(0.0f,
        LAPIS_FACIEI_Y, 0.0f);
    StereometriaVector frons  = stereometria_vector(0.0f,
        LAPIS_FACIEI_Y, PROFUNDA[ZEPHYRUM]);
    StereometriaVector tergum = stereometria_vector(0.0f,
        LAPIS_FACIEI_Y, PROFUNDA[ORDINES - I] - 0.03f);
                   s32 materiae[MATERIAE];
                   s32 musci[II];
                   i32 status = semen * 7919u + XVII;
                 Imago granum;
                   s32 nuda;
                   i32 k;
                   i32 j;

    si (!_granum_facere(piscina, &granum))
    {
        redde FALSUM;
    }
    nuda = statua_structor_materia_texturae(s, &granum);
    (vacuum)statua_structor_materiam_proicere(s, nuda, GRANI_TEGULA);
    per (k = ZEPHYRUM; k < MATERIAE; k++)
    {
        materiae[k] = statua_structor_materia_similis(s, nuda,
            COLORES[k][ZEPHYRUM], COLORES[k][I], COLORES[k][II]);
    }
    musci[ZEPHYRUM]  = statua_structor_materia(s, 74.0f, 104.0f, 44.0f,
        FALSUM);
    musci[I]         = statua_structor_materia(s, 92.0f, 122.0f, 52.0f,
        FALSUM);
    _oram_facere(&status, ora);
    per (j = ZEPHYRUM; j < ORDINES; j++)
    {
        per (k = ZEPHYRUM; k < ORA; k++)
        {
            StereometriaVector p = ora[k];
                           f32 r = AUGMENTA[j];

            si (j > ZEPHYRUM)
            {
                r += 0.05f * (_fors(&status) - 0.5f);
            }
            p.x           *= r;
            p.y            = LAPIS_FACIEI_Y + (p.y - LAPIS_FACIEI_Y)
                * r;
            p.z            = PROFUNDA[j] + (j > ZEPHYRUM ? 0.05f
                * (_fors(&status) - 0.5f) : 0.0f);
            puncta[j][k]   = p;
        }
    }
    per (k = ZEPHYRUM; k < ORA; k++)
    {
        i32 n = (k + I) % ORA;

        statua_structor_triangulum(s, materiae[ZEPHYRUM], frons,
            puncta[ZEPHYRUM][k], puncta[ZEPHYRUM][n], intus, NIHIL);
        statua_structor_triangulum(s, materiae[I], tergum,
            puncta[ORDINES - I][k], puncta[ORDINES - I][n], intus,
            NIHIL);
        per (j = ZEPHYRUM; j + I < ORDINES; j++)
        {
            s32 m = materiae[(i32)(_fors(&status) * 2.99f)];

            statua_structor_triangulum(s, m, puncta[j][k],
                puncta[j][n], puncta[j + I][k], intus, NIHIL);
            statua_structor_triangulum(s, m, puncta[j][n],
                puncta[j + I][n], puncta[j + I][k], intus, NIHIL);
        }
        /* muscus summum tegit, latera raro; facies libera manet */
        si (   ora[k].y > LAPIS_FACIEI_Y + 0.72f
            || (ora[k].y < 0.62f && _fors(&status) < 0.8f))
        {
            per (j = ZEPHYRUM; j < II; j++)
            {
                f32 r = 0.10f + 0.07f * _fors(&status);

                statua_structor_gleba(s, musci[j],
                    stereometria_vector(ora[k].x * 1.02f + 0.1f
                    * (_fors(&status) - 0.5f), LAPIS_FACIEI_Y
                    + (ora[k].y - LAPIS_FACIEI_Y) * 1.0f,
                    0.02f - 0.15f * (f32)j),
                    stereometria_vector(r * 1.5f, r * 0.55f, r * 1.2f),
                    0.35f, status);
            }
        }
    }
    /* saxa minora ad pedem, extra faciem */
    per (k = ZEPHYRUM; k < III; k++)
    {
        f32 l = k == I ? -1.0f : 1.0f;
        f32 r = 0.17f + 0.16f * _fors(&status);

        statua_structor_gleba(s, materiae[k], stereometria_vector(l
            * (0.80f + 0.22f * _fors(&status)), r * 0.3f, -0.12f
            + 0.36f * _fors(&status)), stereometria_vector(r * 1.25f, r,
            r * 1.1f), 0.4f, status);
    }
    redde forma_locanda_finire(piscina, s, saxum);
}

/* quadratum faciei; imago tota in eo */
interior b32
_quadratum_struere (
           Piscina* piscina,
    constans Imago* imago,
               f32  x,
               f32  y,
               f32  latus,
      FormaLocanda* forma)
{
    hic_manens constans f32 PRIMUM[VI]  = { 0.0f, 0.0f, 1.0f, 0.0f,
        1.0f, 1.0f };
    hic_manens constans f32 ALTERUM[VI] = { 0.0f, 0.0f, 1.0f, 1.0f,
        0.0f, 1.0f };
        StatuaStructor* s = statua_structor_creare(piscina);
    StereometriaVector  a[IV];
    StereometriaVector  intus = stereometria_vector(0.0f,
        LAPIS_FACIEI_Y, 0.0f);
                   s32 m;
                   i32 k;

    statua_structor_texturas_alienas(s, VERUM);
    m            = statua_structor_materia_texturae(s, imago);
    a[ZEPHYRUM]  = stereometria_vector(x, y, LAPIS_FACIEI_Z);
    a[I]         = stereometria_vector(x + latus, y, LAPIS_FACIEI_Z);
    a[II]         = stereometria_vector(x + latus, y - latus,
        LAPIS_FACIEI_Z);
    a[III]        = stereometria_vector(x, y - latus, LAPIS_FACIEI_Z);
    statua_structor_triangulum(s, m, a[ZEPHYRUM], a[I], a[II], intus,
        PRIMUM);
    statua_structor_triangulum(s, m, a[ZEPHYRUM], a[II], a[III], intus,
        ALTERUM);
    si (m < ZEPHYRUM || !forma_locanda_finire(piscina, s, forma))
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < forma->statua->materiarum; k++)
    {
        StatuaMateria* materia = &forma->statua->materiae[k];

        materia->limen_alpha  = 0.5f;
        materia->repetit_s    = FALSUM;
        materia->repetit_t    = FALSUM;
        materia->sine_umbra   = VERUM;
        materia->nivalis      = FALSUM;
    }
    redde VERUM;
}

interior b32
_tegulam_struere (
    LapisStatua* l,
        Piscina* piscina,
            i32  index)
{
    f32 latus = LAPIS_FACIEI_LATUS / (f32)LAPIS_TEGULAE;

    redde _quadratum_struere(piscina, lapis_faciei_tegula(l->facies,
        index), -0.5f * LAPIS_FACIEI_LATUS + latus * (f32)(index
        % LAPIS_TEGULAE), LAPIS_FACIEI_Y + 0.5f * LAPIS_FACIEI_LATUS
        - latus * (f32)(index / LAPIS_TEGULAE), latus,
        &l->tegulae[index]);
}

b32
lapis_faciem_parvam_struere (
           Piscina* piscina,
    constans Imago* imago,
      FormaLocanda* forma)
{
    redde _quadratum_struere(piscina, imago, -0.5f * LAPIS_FACIEI_LATUS,
        LAPIS_FACIEI_Y + 0.5f * LAPIS_FACIEI_LATUS, LAPIS_FACIEI_LATUS,
        forma);
}

b32
lapis_signum_lucens_struere (
           Piscina* piscina,
    constans Imago* imago,
      FormaLocanda* forma)
{
    i32 k;

    si (!lapis_faciem_parvam_struere(piscina, imago, forma))
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < forma->statua->materiarum; k++)
    {
        forma->statua->materiae[k].emissiva = VERUM;
    }
    redde VERUM;
}

b32
lapis_statuam_creare (
    LapisStatua* l,
        Piscina* piscina,
    LapisFacies* facies,
            i32  semen)
{
    i32 k;

    memset(l, ZEPHYRUM, magnitudo(*l));
    l->facies = facies;
    si (!facies || !lapis_saxum_struere(piscina, semen, &l->saxum))
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < LAPIS_TEGULARUM; k++)
    {
        si (!_tegulam_struere(l, piscina, k))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

i32
lapis_statuae_tegulas_ferre (
      LapisStatua* l,
    StatuaPictrix* sp,
              i32  maxima)
{
    i32 mutatae[II];
    i32 numerus = lapis_faciem_renovare(l->facies, maxima, mutatae);
    i32 k;

    per (k = ZEPHYRUM; numerus > ZEPHYRUM && k < LAPIS_TEGULARUM; k++)
    {
        si (mutatae[k / XXXII] >> (k % XXXII) & I)
        {
            /* dimittere pixela non legit; parare nova legit */
            statua_pictrix_dimittere(sp, l->tegulae[k].statua);
            (vacuum)statua_pictrix_parare(sp, l->tegulae[k].statua);
        }
    }
    redde numerus;
}

vacuum
lapis_statuam_locare (
    constans LapisStatua* l,
           StatuaLocatae* index,
                     f32  x,
                     f32  y,
                     f32  z,
                     f32  angulus)
{
    forma_locanda_addere(index, &l->saxum, x, y, z, angulus);
    lapis_statuae_tegulas_locare(l, index, x, y, z, angulus);
}

vacuum
lapis_statuae_tegulas_locare (
    constans LapisStatua* l,
           StatuaLocatae* index,
                     f32  x,
                     f32  y,
                     f32  z,
                     f32  angulus)
{
    i32 k;

    per (k = ZEPHYRUM; k < LAPIS_TEGULARUM; k++)
    {
        forma_locanda_addere(index, &l->tegulae[k], x, y, z, angulus);
    }
}

StereometriaVector
lapis_statuae_punctum (
    f32 x,
    f32 y,
    f32 extra)
{
    f32 u;
    f32 v;

    lapis_unitates_in_faciem(x, y, &u, &v);
    redde stereometria_vector((u - 0.5f) * LAPIS_FACIEI_LATUS,
        LAPIS_FACIEI_Y + (0.5f - v) * LAPIS_FACIEI_LATUS,
        LAPIS_FACIEI_Z + extra);
}

b32
lapis_statuae_unitates (
    constans StatuaOculus* oculus,
                      i32  latitudo,
                      i32  altitudo,
                      f32  px,
                      f32  py,
                      f32* x,
                      f32* y)
{
    StereometriaMatrix m;
    StereometriaVector d;
                   f32 t = (f32)tan((f64)oculus->campus * 0.5
                       * GRADUS_IN_RAD);
                   f32 ex;
                   f32 ey;
                   f32 via;

    si (latitudo == ZEPHYRUM || altitudo == ZEPHYRUM)
    {
        redde FALSUM;
    }
    m   = statua_oculi_matrix(oculus);
    ex  = (px * 2.0f - (f32)latitudo) / (f32)altitudo * t;
    ey  = (1.0f - py * 2.0f / (f32)altitudo) * t;
    /* rotatio inversa = transposita; directio oculi (ex, ey, -1) */
    d   = stereometria_vector(
        m.e[ZEPHYRUM] * ex + m.e[I] * ey - m.e[II],
        m.e[IV] * ex + m.e[V] * ey - m.e[VI],
        m.e[VIII] * ex + m.e[IX] * ey - m.e[X]);
    si (d.z > -0.0001f)
    {
        redde FALSUM;
    }
    via = (LAPIS_FACIEI_Z - oculus->locus.z) / d.z;
    si (via <= 0.0f)
    {
        redde FALSUM;
    }
    lapis_faciem_in_unitates((oculus->locus.x + d.x * via)
        / LAPIS_FACIEI_LATUS + 0.5f, 0.5f - (oculus->locus.y
        + d.y * via - LAPIS_FACIEI_Y) / LAPIS_FACIEI_LATUS, x, y);
    redde VERUM;
}
