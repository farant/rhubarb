/* apparatus_italicus.c - vide apparatus_italicus.h */
#include "apparatus_italicus.h"
#include "fixus.h"
#include "stereometria.h"
#include <math.h>

#define RIVUS_FORMAE   109u
#define DUO_PI         6.2831853f

#define TEGULA_LAPIDIS 1.4f     /* foveae minutae ut in muris */
#define TEGULA_TESTAE  0.9f
#define TEGULA_LIGNI   1.6f
#define VIRGAE         LXXX     /* cupressi */
#define LIGNORUM       XL
#define STRUIS_SUMMUM  1.12f
#define LATERUM_MAXIMA VIII
#define PANNI_COLUMNAE V
#define PANNI_ORDINES  III

enumeratio {
    FONS_NULLUS = 0,
    FONS_LAPIS,
    FONS_TESTA,
    FONS_LIGNUM,
    FONTIUM
};

enumeratio {
    TINCTA_TESTA = 0,       /* II */
    TINCTA_HUMUS = 2,
    TINCTA_FOLIA,           /* III */
    TINCTA_FLOS = 6,        /* III */
    TINCTA_LAPIS = 9,
    TINCTA_LIGNUM,
    TINCTA_CORTEX,          /* II */
    TINCTA_SECTUM = 13,     /* finis ligni, II */
    TINCTA_CUPRESSUS = 15,  /* clara, obscura */
    TINCTA_FUNIS = 17,
    TINCTA_AQUA,
    TINCTA_LINTEUM,         /* IV, utrimque pinguntur */
    TINCTA_SINUS = 23,      /* IV: eadem in sinu plicae */
    TINCTAE = 27
};

nomen structura {
    s32 fons;
    f32 color[III];
} Tinctura;

/* axes rei: t secundum parietem, d a pariete */
nomen structura {
        StatuaStructor* s;
                   s32  materia;
    StereometriaVector  pes;
                   f32  t_x;
                   f32  t_z;
                   f32  d_x;
                   f32  d_z;
                   i32  semen;
} Forma;

interior f32
_f (
    s32 v)
{
    redde (f32)v / (f32)APPARATUS_UNITAS;
}

/* 0 .. 1 */
interior f32
_fors (
    i32 semen,
    i32 index)
{
    redde (f32)fixus_fortuitum(index, RIVUS_FORMAE, semen)
        / (f32)FIXUS_UNUM;
}

interior StereometriaVector
_ad (
    constans Forma* f,
               f32  t,
               f32  y,
               f32  d)
{
    redde stereometria_vector(f->pes.x + f->t_x * t + f->d_x * d,
        f->pes.y + y, f->pes.z + f->t_z * t + f->d_z * d);
}

interior vacuum
_quadrangulum (
          constans Forma* f,
                     s32  color,
      StereometriaVector  a,
      StereometriaVector  b,
      StereometriaVector  c,
      StereometriaVector  d,
      StereometriaVector  intus)
{
    statua_structor_triangulum(f->s, f->materia + color, a, b, c, intus,
        NIHIL);
    statua_structor_triangulum(f->s, f->materia + color, a, c, d, intus,
        NIHIL);
}

/* capsa secundum axes rei; imum non pingitur */
interior vacuum
_capsa (
    constans Forma* f,
               s32  color,
               f32  t0,
               f32  t1,
               f32  y0,
               f32  y1,
               f32  d0,
               f32  d1)
{
    StereometriaVector p[VIII];
    StereometriaVector intus = _ad(f, (t0 + t1) * 0.5f, (y0 + y1)
        * 0.5f, (d0 + d1) * 0.5f);
    s32 k;

    per (k = ZEPHYRUM; k < VIII; k++)
    {
        s32 q = k & III;

        p[k] = _ad(f, q == I || q == II ? t1 : t0, k < IV ? y0 : y1, q
            < II ? d0 : d1);
    }
    per (k = ZEPHYRUM; k < IV; k++)
    {
        s32 j = (k + I) & III;

        _quadrangulum(f, color, p[k], p[j], p[j + IV], p[k + IV],
            intus);
    }
    _quadrangulum(f, color, p[IV], p[V], p[VI], p[VII], intus);
}

/* punctum in superficie comae: @latus ab aequatore, @r pars radii */
interior StereometriaVector
_in_coma (
    constans Forma* f,
               f32  y,
               f32  coma,
               f32  angulus,
               f32  latus,
               f32  r)
{
    f32 c = coma * r * (f32)cos(latus);

    redde _ad(f, c * (f32)cos(angulus), y + coma * r * 0.85f
        * (f32)sin(latus), c * (f32)sin(angulus));
}

/* gleba obscura intus; folia ei ut squamae incumbunt, mucro sursum et
 * foras; flores pyramides parvae in eadem superficie */
interior vacuum
_plantam (
    constans Forma* f,
               f32  y,
               f32  coma,
               s32  foliorum,
               s32  florum)
{
    s32 folia = TINCTA_FOLIA + (s32)(_fors(f->semen, IV) * 2.99f);
    s32 flos = TINCTA_FLOS + (s32)(_fors(f->semen, VII) * 2.99f);
    StereometriaVector medium = _ad(f, 0.0f, y, 0.0f);
    s32 k;

    statua_structor_gleba(f->s, f->materia + TINCTA_FOLIA + I, medium,
        stereometria_vector(coma * 0.82f, coma * 0.7f, coma * 0.82f),
        0.4f, f->semen);
    per (k = ZEPHYRUM; k < foliorum; k++)
    {
        i32 q      = 200u + (i32)k * V;
        f32 pars   = ((f32)k + _fors(f->semen, q)) / (f32)foliorum;
        f32 latus  = -0.6f + 1.7f * pars;
        f32 a      = 2.39996f * (f32)k + 0.5f * _fors(f->semen, q + I);
        f32 longa  = 0.42f + 0.25f * _fors(f->semen, q + II);
        f32 lata    = (0.24f + 0.12f * _fors(f->semen, q + III))
            / (0.35f + (f32)cos(latus));
        f32 mucro = 1.08f + 0.22f * _fors(f->semen, q + IV);
        s32 color = f->materia + (_fors(f->semen, q + I) < 0.7f ? folia
            : TINCTA_FOLIA + II);
        StereometriaVector imum = _in_coma(f, y, coma, a, latus
            - longa * 0.5f, 0.78f);
        StereometriaVector summum = _in_coma(f, y, coma, a, latus
            + longa, mucro);
        StereometriaVector dextra = _in_coma(f, y, coma, a + lata, latus
            + longa * 0.3f, 0.92f);
        StereometriaVector sinistra = _in_coma(f, y, coma, a - lata,
            latus + longa * 0.3f, 0.92f);

        statua_structor_triangulum(f->s, color, imum, dextra, summum,
            medium, NIHIL);
        statua_structor_triangulum(f->s, color, imum, summum, sinistra,
            medium, NIHIL);
    }
    per (k = ZEPHYRUM; k < florum; k++)
    {
        i32 q      = 400u + (i32)k * III;
        f32 a      = 2.39996f * (f32)k + 1.1f;
        f32 latus  = 0.15f + 1.1f * _fors(f->semen, q);
        f32 r      = 0.05f + 0.025f * _fors(f->semen, q + I);
        StereometriaVector apex = _in_coma(f, y, coma, a, latus, 1.0f
            + r / coma);
        s32 j;

        /* capitulum: pyramis quinque laterum, apice foras */
        per (j = ZEPHYRUM; j < V; j++)
        {
            f32 b    = DUO_PI * (f32)j / 5.0f;
            f32 c    = DUO_PI * (f32)(j + I) / 5.0f;
            f32 d_a  = r / (coma * (0.25f + (f32)cos(latus)));
            f32 d_l  = r / (coma * 0.85f);

            statua_structor_triangulum(f->s, f->materia + flos, apex,
                _in_coma(f, y, coma, a + d_a * (f32)cos(b), latus + d_l
                * (f32)sin(b), 0.84f), _in_coma(f, y, coma, a + d_a
                * (f32)cos(c), latus + d_l * (f32)sin(c), 0.84f),
                medium,
                NIHIL);
        }
    }
}

interior vacuum
_ollam (
    constans Forma* f,
               f32  radius)
{
    /* vas tornatum: pes, venter, collum, labrum, labrum intus;
     * labrum infra collum incipit, ne pars eius ima ut linea fusca
     * appareat */
    hic_manens constans f32 ALTA[VII] = { 0.0f, 0.3f, 0.7f, 0.85f,
        0.84f, 1.0f, 0.99f };
    hic_manens constans f32 LATA[VII] = { 0.6f, 0.8f, 0.92f, 0.9f, 1.0f,
        1.0f, 0.86f };
    s32 testa  = TINCTA_TESTA + (_fors(f->semen, I) < 0.6f ? ZEPHYRUM
        : I);
    f32 y      = radius * (1.5f + 0.5f * _fors(f->semen, II));
    f32 coma   = radius * (1.1f + 0.7f * _fors(f->semen, III));
    b32 recta  = _fors(f->semen, VIII) < 0.4f;
    s32 k;

    per (k = ZEPHYRUM; k < VI; k++)
    {
        /* aut recta latera aut ventrosa */
        f32 a = recta && k < III ? 0.66f + 0.26f * ALTA[k] : LATA[k];
        f32 b = recta && k < II ? 0.66f + 0.26f * ALTA[k + I]
            : LATA[k + I];

        statua_structor_tubus(f->s, f->materia + testa, _ad(f, 0.0f, y
            * ALTA[k], 0.0f), radius * a, _ad(f, 0.0f, y * ALTA[k + I],
            0.0f), radius * b, X, 0.0f, 1.0f, FALSUM);
    }
    statua_structor_tubus(f->s, f->materia + TINCTA_HUMUS, _ad(f, 0.0f,
        y * 0.8f, 0.0f), radius * 0.78f, _ad(f, 0.0f, y * 0.93f, 0.0f),
        radius * 0.9f, VIII, 0.0f, 1.0f, VERUM);
    si (_fors(f->semen, V) < 0.25f)
    {
        /* arbuscula tonsa: citrus aut laurus */
        statua_structor_tubus(f->s, f->materia + TINCTA_CORTEX, _ad(f,
            0.0f, y * 0.8f, 0.0f), 0.05f, _ad(f, 0.0f, y + 0.9f, 0.0f),
            0.04f, V, 0.0f, 1.0f, FALSUM);
        _plantam(f, y + 1.15f, coma * 1.15f, XL, ZEPHYRUM);
        redde;
    }
    _plantam(f, y + coma * 0.45f, coma, XXIV, _fors(f->semen, VI)
        < 0.65f ? XII : ZEPHYRUM);
}

interior vacuum
_scamnum (
    constans Forma* f,
               f32  semi,
               f32  radius,
               f32  altitudo)
{
    f32 pes = semi * 0.66f;
    s32 k;

    si (_fors(f->semen, I) < 0.5f)
    {
        /* lapis: tabula in pedibus, labrum inferius recedit */
        _capsa(f, TINCTA_LAPIS, -semi, semi, altitudo - 0.08f, altitudo,
            -radius, radius);
        _capsa(f, TINCTA_LAPIS, -semi + 0.03f, semi - 0.03f, altitudo
            - 0.13f, altitudo - 0.08f, -radius, radius - 0.03f);
        per (k = -I; k <= I; k += II)
        {
            f32 t = pes * (f32)k;

            _capsa(f, TINCTA_LAPIS, t - 0.1f, t + 0.1f, -0.4f, altitudo
                - 0.1f, -radius * 0.8f, radius * 0.72f);
            _capsa(f, TINCTA_LAPIS, t - 0.13f, t + 0.13f, -0.4f, 0.05f,
                -radius * 0.9f, radius * 0.84f);
        }
        redde;
    }
    /* lignum: asseres tres, longitudine paulum impares */
    per (k = ZEPHYRUM; k < III; k++)
    {
        f32 d = -radius + radius * 0.68f * (f32)k;
        f32 a = semi - 0.05f * _fors(f->semen, XX + (i32)k);
        f32 b = semi - 0.05f * _fors(f->semen, XXX + (i32)k);
        f32 y = altitudo - 0.012f * _fors(f->semen, XL + (i32)k);

        _capsa(f, TINCTA_LIGNUM, -a, b, y - 0.055f, y, d, d + radius
            * 0.64f);
    }
    per (k = -I; k <= I; k += II)
    {
        f32 t = pes * (f32)k;

        _capsa(f, TINCTA_LIGNUM, t - 0.045f, t + 0.045f, -0.4f, altitudo
            - 0.05f, -radius * 0.85f, -radius * 0.5f);
        _capsa(f, TINCTA_LIGNUM, t - 0.045f, t + 0.045f, -0.4f, altitudo
            - 0.05f, radius * 0.5f, radius * 0.85f);
        _capsa(f, TINCTA_LIGNUM, t - 0.03f, t + 0.03f, altitudo - 0.14f,
            altitudo - 0.05f, -radius * 0.5f, radius * 0.5f);
    }
    _capsa(f, TINCTA_LIGNUM, -pes, pes, altitudo * 0.38f, altitudo
        * 0.38f + 0.06f, -0.03f, 0.03f);
}

/* lignum unum iacens, a pariete ad d: rotundum (latera inaequalia) aut
 * fissum (cuneus: plana pallida, dorsum cortex) */
interior vacuum
_truncum (
    constans Forma* f,
               f32  t,
               f32  y,
               f32  r,
               f32  d0,
               f32  d1,
               i32  sors)
{
    f32 p_t[LATERUM_MAXIMA];
    f32 p_y[LATERUM_MAXIMA];
    b32 fissum  = _fors(f->semen, sors) < 0.45f;
    f32 gyrus   = DUO_PI * _fors(f->semen, sors + I);
    s32 n       = fissum ? V : VII;
    s32 cortex   = TINCTA_CORTEX + (_fors(f->semen, sors + II) < 0.5f
        ? ZEPHYRUM : I);
    s32 sectum   = TINCTA_SECTUM + (_fors(f->semen, sors + III) < 0.5f
        ? ZEPHYRUM : I);
    f32 m_t = 0.0f;
    f32 m_y = 0.0f;
    s32 k;

    per (k = ZEPHYRUM; k < n; k++)
    {
        f32 a;
        f32 q;

        si (fissum)
        {
            /* apex cunei, deinde arcus */
            a  = k == ZEPHYRUM ? gyrus + DUO_PI * 0.5f : gyrus + 0.62f
                * ((f32)k - 2.5f);
            q  = k == ZEPHYRUM ? 0.8f : 1.08f;
        }
        alioquin
        {
            a = gyrus + DUO_PI * (f32)k / (f32)n;
            q = 0.9f + 0.16f * _fors(f->semen, sors + IV + (i32)k);
        }
        p_t[k]  = r * q * (f32)cos(a);
        p_y[k]  = r * q * (f32)sin(a);
        m_t     += p_t[k] / (f32)n;
        m_y     += p_y[k] / (f32)n;
    }
    per (k = ZEPHYRUM; k < n; k++)
    {
        s32 j = k + I < n ? k + I : ZEPHYRUM;
        b32 planum = fissum && (k == ZEPHYRUM || j == ZEPHYRUM);
        StereometriaVector a = _ad(f, t + p_t[k], y + p_y[k], d1);
        StereometriaVector b = _ad(f, t + p_t[j], y + p_y[j], d1);
        StereometriaVector a_intus = _ad(f, t + m_t + (p_t[k] - m_t)
            * 0.84f, y + m_y + (p_y[k] - m_y) * 0.84f, d1 + 0.014f);
        StereometriaVector b_intus = _ad(f, t + m_t + (p_t[j] - m_t)
            * 0.84f, y + m_y + (p_y[j] - m_y) * 0.84f, d1 + 0.014f);
        StereometriaVector intus = _ad(f, t + m_t, y + m_y, (d0 + d1)
            * 0.5f);

        _quadrangulum(f, planum ? sectum : cortex, _ad(f, t + p_t[k], y
            + p_y[k], d0), _ad(f, t + p_t[j], y + p_y[j], d0), b, a,
            intus);
        _quadrangulum(f, planum ? sectum : cortex, a, b, b_intus,
            a_intus, intus);
        statua_structor_triangulum(f->s, f->materia + sectum, _ad(f, t
            + m_t, y + m_y, d1 + 0.014f), a_intus, b_intus, intus,
            NIHIL);
    }
}

/* ligna inaequalia: quodque in iis quae sub eo iacent quiescit */
interior vacuum
_struem (
    constans Forma* f,
               f32  semi,
               f32  radius)
{
    f32 t[LIGNORUM];
    f32 y[LIGNORUM];
    f32 r[LIGNORUM];
    s32 n = ZEPHYRUM;
    s32 ordo;
    i32 sors = 1000u;

    per (ordo = ZEPHYRUM; ordo < VIII; ordo++)
    {
        /* strues sursum paulo angustior */
        f32 latus = semi - 0.05f * (f32)ordo;
        f32 finis = -latus + 0.06f * _fors(f->semen, sors++);

        dum (n < LIGNORUM)
        {
            f32 q_r = 0.085f + 0.075f * _fors(f->semen, sors);
            f32 q_t = finis + q_r;
            f32 q_y = ordo ? 0.0f : q_r;
            s32 k;

            sors   += XVI;
            finis  = q_t + q_r;
            si (finis > latus)
            {
                frange;
            }
            per (k = ZEPHYRUM; k < n; k++)
            {
                f32 d = q_t - t[k];
                f32 s = (q_r + r[k]) * 0.96f;

                si (d * d < s * s)
                {
                    f32 alta = y[k] + (f32)sqrt(s * s - d * d);

                    q_y = alta > q_y ? alta : q_y;
                }
            }
            si (q_y < q_r || q_y + q_r > STRUIS_SUMMUM)
            {
                perge;
            }
            t[n] = q_t;
            y[n] = q_y;
            r[n] = q_r;
            n++;
            _truncum(f, q_t, q_y, q_r, -radius, radius * (0.72f + 0.26f
                * _fors(f->semen, sors - I)), sors - XV);
        }
    }
}

/* folium pendens: rhombus fractus, mucro deorsum et foras */
interior vacuum
_folium (
    constans Forma* f,
               s32  color,
               f32  t,
               f32  y,
               f32  d,
               f32  r,
               i32  sors)
{
    f32 volutus = 1.4f * (_fors(f->semen, sors) - 0.5f);
    f32 c = (f32)cos(volutus);
    f32 s = (f32)sin(volutus);
    f32 ante = d + r * (0.25f + 0.5f * _fors(f->semen, sors + I));
    StereometriaVector intus = _ad(f, t, y, d - 1.0f);
    StereometriaVector supra = _ad(f, t - s * r * 0.8f, y + c * r
        * 0.8f, d);
    StereometriaVector infra = _ad(f, t + s * r * 1.2f, y - c * r
        * 1.2f, ante);
    StereometriaVector a = _ad(f, t - c * r, y - s * r, d + r * 0.12f);
    StereometriaVector b = _ad(f, t + c * r, y + s * r, d + r * 0.12f);

    statua_structor_triangulum(f->s, color, supra, a, infra, intus,
        NIHIL);
    statua_structor_triangulum(f->s, color, supra, infra, b, intus,
        NIHIL);
}

interior vacuum
_hederam (
    constans Forma* f,
               f32  semi,
               f32  radius,
               f32  altitudo)
{
    s32 n = (s32)(altitudo * 17.0f) + VIII;
    s32 k;

    statua_structor_tubus(f->s, f->materia + TINCTA_CORTEX, _ad(f, 0.0f,
        -0.3f, 0.0f), 0.07f, _ad(f, semi * 0.2f, altitudo * 0.7f,
        -radius), 0.03f, V, 0.0f, 1.0f, FALSUM);
    per (k = ZEPHYRUM; k < n; k++)
    {
        i32 q = (i32)k * V + X;
        f32 y = altitudo * ((f32)k + 0.4f) / (f32)n;
        /* angusta ad pedem, lata in medio */
        f32 lata = semi * (0.35f + 1.1f * y / altitudo * (1.3f - y
            / altitudo));
        /* folia media densa, extrema rara */
        f32 t = lata * (_fors(f->semen, q + II) + _fors(f->semen, q
            + III) - 1.0f);

        _folium(f, f->materia + TINCTA_FOLIA + (s32)(_fors(f->semen, q
            + I) * 2.99f), t, y, -radius + 0.03f + 0.14f
            * _fors(f->semen, q + IV), 0.15f + 0.12f * _fors(f->semen,
            q), q + 5000u);
    }
}

/* radius flammae, pars latissimi; @t ab imo 0 ad summum 1 */
interior f32
_flamma (
    f32 t)
{
    redde t < 0.2f ? 0.62f + 0.38f * (f32)sin(t / 0.2f * DUO_PI
        * 0.25f) : (f32)pow((f64)((1.0f - t) / 0.8f), 0.66);
}

/* flamma obscura intus; circa eam virgae tenues erectae, quae lineam
 * eius frangunt */
interior vacuum
_cupressum (
    constans Forma* f,
               f32  altitudo)
{
    f32 r           = altitudo * (0.075f + 0.02f * _fors(f->semen, I));
    f32 inclinatio  = 0.35f * (_fors(f->semen, II) - 0.5f);
    f32 pes         = 0.2f;
    f32 longa       = altitudo - pes;
    s32 k;

    statua_structor_tubus(f->s, f->materia + TINCTA_CORTEX, _ad(f, 0.0f,
        -0.6f, 0.0f), 0.17f, _ad(f, 0.0f, 0.9f, 0.0f), 0.14f, VI, 0.0f,
        1.0f, FALSUM);
    per (k = ZEPHYRUM; k < VI; k++)
    {
        f32 a = (f32)k / 6.0f;
        f32 b = (f32)(k + I) / 6.0f;

        /* summum virgis relinquitur */
        statua_structor_tubus(f->s, f->materia + TINCTA_CUPRESSUS + I,
            _ad(f, inclinatio * a, pes + longa * a * 0.95f, 0.0f), r
            * 0.86f * _flamma(a), _ad(f, inclinatio * b, pes + longa * b
            * 0.95f, 0.0f), r * 0.86f * _flamma(b), VII, 0.0f, 1.0f,
            FALSUM);
    }
    per (k = ZEPHYRUM; k < VIRGAE; k++)
    {
        i32 q   = 800u + (i32)k * VI;
        /* infra, ubi latior est, densiores */
        f32 t = 0.9f * (f32)pow((f64)(((f32)k + _fors(f->semen, q))
            / (f32)VIRGAE), 1.25);
        f32 a       = 2.39996f * (f32)k + 0.7f * _fors(f->semen, q + I);
        f32 l       = 0.11f + 0.09f * _fors(f->semen, q + II);
        f32 s       = t + l > 1.0f ? 1.0f : t + l;
        f32 lata    = 0.2f + 0.12f * _fors(f->semen, q + III);
        f32 medium  = t + (s - t) * 0.35f;
        f32 r_m     = r * _flamma(medium);
        f32 r_s    = r * (_flamma(s) * (0.98f + 0.16f * _fors(f->semen,
            q
            + IV)) + 0.05f);
        s32 color = f->materia + TINCTA_CUPRESSUS + (_fors(f->semen, q
            + V) < 0.55f ? ZEPHYRUM : I);
                       f32 y = pes + longa * medium;
        StereometriaVector intus = _ad(f, inclinatio * medium, y, 0.0f);
        StereometriaVector imum = _ad(f, inclinatio * t + r
            * _flamma(t) * 0.8f * (f32)cos(a), pes + longa * t, r
            * _flamma(t) * 0.8f * (f32)sin(a));
        StereometriaVector summum = _ad(f, inclinatio * s + r_s
            * (f32)cos(a), pes + longa * (t + l), r_s * (f32)sin(a));
        StereometriaVector costa = _ad(f, inclinatio * medium + r_m
            * 1.1f * (f32)cos(a), y, r_m * 1.1f * (f32)sin(a));
        StereometriaVector dextra = _ad(f, inclinatio * medium + r_m
            * 0.9f * (f32)cos(a + lata), y + 0.1f * l * longa, r_m
            * 0.9f * (f32)sin(a + lata));
        StereometriaVector sinistra = _ad(f, inclinatio * medium + r_m
            * 0.9f * (f32)cos(a - lata), y + 0.1f * l * longa, r_m
            * 0.9f * (f32)sin(a - lata));

        statua_structor_triangulum(f->s, color, imum, dextra, costa,
            intus, NIHIL);
        statua_structor_triangulum(f->s, color, imum, costa, sinistra,
            intus, NIHIL);
        statua_structor_triangulum(f->s, color, costa, dextra, summum,
            intus, NIHIL);
        statua_structor_triangulum(f->s, color, costa, summum, sinistra,
            intus, NIHIL);
    }
}

interior vacuum
_puteum (
    constans Forma* f,
               f32  radius)
{
    s32 k;

    per (k = ZEPHYRUM; k < X; k++)
    {
                       f32 a    = DUO_PI * (f32)k / 10.0f;
                       f32 b    = DUO_PI * (f32)(k + I) / 10.0f;
                       f32 c_a  = (f32)cos(a);
                       f32 s_a  = (f32)sin(a);
                       f32 c_b  = (f32)cos(b);
                       f32 s_b  = (f32)sin(b);
                       f32 r    = radius * 0.97f;
                       f32 i    = radius * 0.68f;
        StereometriaVector medium = _ad(f, (c_a + c_b) * 0.41f * radius,
            0.3f, (s_a + s_b) * 0.41f * radius);

        _quadrangulum(f, TINCTA_LAPIS, _ad(f, r * c_a, -0.3f, r * s_a),
            _ad(f, r * c_b, -0.3f, r * s_b), _ad(f, r * c_b, 0.95f, r
            * s_b), _ad(f, r * c_a, 0.95f, r * s_a), medium);
        _quadrangulum(f, TINCTA_LAPIS, _ad(f, r * c_a, 0.95f, r * s_a),
            _ad(f, r * c_b, 0.95f, r * s_b), _ad(f, i * c_b, 0.95f, i
            * s_b), _ad(f, i * c_a, 0.95f, i * s_a), medium);
        _quadrangulum(f, TINCTA_LAPIS, _ad(f, i * c_a, 0.1f, i * s_a),
            _ad(f, i * c_b, 0.1f, i * s_b), _ad(f, i * c_b, 0.95f, i
            * s_b), _ad(f, i * c_a, 0.95f, i * s_a), medium);
        statua_structor_triangulum(f->s, f->materia + TINCTA_AQUA,
            _ad(f, 0.0f, 0.3f, 0.0f), _ad(f, i * c_a, 0.3f, i * s_a),
            _ad(f, i * c_b, 0.3f, i * s_b), _ad(f, 0.0f, -1.0f, 0.0f),
            NIHIL);
    }
    /* postes et trabs, situla pendens */
    per (k = -I; k <= I; k += II)
    {
        f32 t = (f32)k * radius * 0.82f;

        _capsa(f, TINCTA_LIGNUM, t - 0.08f, t + 0.08f, 0.9f, 2.7f,
            -0.08f, 0.08f);
    }
    _capsa(f, TINCTA_LIGNUM, -radius * 1.05f, radius * 1.05f, 2.6f,
        2.78f, -0.09f, 0.09f);
    statua_structor_tubus(f->s, f->materia + TINCTA_FUNIS, _ad(f, 0.0f,
        1.5f, 0.0f), 0.02f, _ad(f, 0.0f, 2.62f, 0.0f), 0.02f, IV, 0.0f,
        1.0f, FALSUM);
    statua_structor_tubus(f->s, f->materia + TINCTA_LIGNUM, _ad(f, 0.0f,
        1.2f, 0.0f), 0.15f, _ad(f, 0.0f, 1.55f, 0.0f), 0.19f, VII, 0.0f,
        1.0f, VERUM);
}

/* punctum funis pendentis: catena fere parabola */
interior StereometriaVector
_in_fune (
    StereometriaVector a,
    StereometriaVector b,
                   f32 u)
{
    redde stereometria_vector(a.x + (b.x - a.x) * u, a.y + (b.y - a.y)
        * u - 0.28f * 4.0f * u * (1.0f - u), a.z + (b.z - a.z) * u);
}

/* pannus mollis: in fune inter uncinos pendet, deorsum undas facit.
 * @u0, @u1: fines in fune; @imum: pars longitudinis ubi incipit
 * (manicae, crura); @limbus: color ordinis imi */
interior vacuum
_pannum (
         constans Forma* f,
     StereometriaVector  a,
     StereometriaVector  b,
                    f32  u0,
                    f32  u1,
                    f32  initium,
                    f32  longa,
                    f32  pansio,
                    s32  columnae,
                    s32  color,
                    s32  limbus,
                    i32  sors)
{
    StereometriaVector p[PANNI_ORDINES + I][PANNI_COLUMNAE + I];
    f32 phasis  = DUO_PI * _fors(f->semen, sors);
    f32 undae   = 1.3f + 1.2f * _fors(f->semen, sors + I);
    f32 altae   = 0.09f + 0.07f * _fors(f->semen, sors + II);
    f32 ventus  = 0.16f * (_fors(f->semen, sors + III) - 0.3f);
    f32 medium  = (u0 + u1) * 0.5f;
    s32 i;
    s32 k;

    per (i = ZEPHYRUM; i <= PANNI_ORDINES; i++)
    {
        f32 pars = (f32)i / (f32)PANNI_ORDINES;
        f32 alta = initium + longa * pars;

        per (k = ZEPHYRUM; k <= columnae; k++)
        {
            f32 c     = (f32)k / (f32)columnae;
            f32 u     = u0 + (u1 - u0) * c;
            f32 unda  = (f32)sin(phasis + DUO_PI * undae * c);
            /* inter uncinos labrum summum cedit, imum sequitur */
            f32 cedit = 0.05f * (f32)sin(DUO_PI * 0.5f * c)
                * (initium > 0.0f ? 0.0f : 1.0f - 0.4f * pars);
            f32 foras = (alta * ventus + unda * altae * (0.25f + 0.75f
                * pars)) ;
            StereometriaVector q;

            u = medium + (u - medium) * (1.0f + pansio * pars);
            q = _in_fune(a, b, u);
            p[i][k] = stereometria_vector(q.x + f->t_x * foras, q.y
                - alta - cedit - 0.02f * unda * pars, q.z + f->t_z
                * foras);
        }
    }
    per (i = ZEPHYRUM; i < PANNI_ORDINES; i++)
    {
        per (k = ZEPHYRUM; k < columnae; k++)
        {
            /* plica etiam in umbra videatur: sinus obscurior */
            f32 c    = ((f32)k + 0.5f) / (f32)columnae;
            s32 panni = (i + I == PANNI_ORDINES ? limbus : color)
                + ((f32)sin(phasis + DUO_PI * undae * c) < -0.25f
                ? TINCTA_SINUS - TINCTA_LINTEUM : ZEPHYRUM);

            _quadrangulum(f, panni,
                p[i][k], p[i][k + I], p[i + I][k + I], p[i + I][k],
                stereometria_vector(p[i][k].x - f->t_x, p[i][k].y,
                p[i][k].z - f->t_z));
        }
    }
}

interior vacuum
_lintea (
               constans Forma* f,
    constans ApparatusPositio* e)
{
    StereometriaVector a = f->pes;
    StereometriaVector b = stereometria_vector(_f(e->finis_x),
        _f(e->finis_y), _f(e->finis_z));
    f32 l = stereometria_longitudo(stereometria_vector(b.x - a.x,
        b.y - a.y, b.z - a.z));
    f32 u = 0.4f + 0.3f * _fors(f->semen, I);
    s32 k;

    per (k = ZEPHYRUM; k < VI; k++)
    {
        statua_structor_tubus(f->s, f->materia + TINCTA_FUNIS,
            _in_fune(a, b, (f32)k / 6.0f), 0.018f, _in_fune(a, b,
            (f32)(k
            + I) / 6.0f), 0.018f, III, 0.0f, 1.0f, FALSUM);
    }
    per (k = ZEPHYRUM; k < X; k++)
    {
        i32 q      = (i32)k * V + X;
        i32 sors   = 600u + (i32)k * XX;
        f32 genus  = _fors(f->semen, sors + XIX);
        f32 lata   = 0.45f + 0.6f * _fors(f->semen, q);
        f32 longa  = 0.6f + 0.75f * _fors(f->semen, q + I);
        s32 color = TINCTA_LINTEUM + (_fors(f->semen, q + III) < 0.55f
            ? ZEPHYRUM : I + (s32)(_fors(f->semen, q + IV) * 2.99f));

        lata = genus < 0.6f ? lata : 0.5f;
        si (u + lata > l - 0.35f)
        {
            frange;
        }
        si (genus < 0.6f)
        {
            /* linteum aut mantele, interdum limbo tincto */
            _pannum(f, a, b, u / l, (u + lata) / l, 0.0f, longa, -0.06f,
                PANNI_COLUMNAE, color, genus < 0.2f ? TINCTA_LINTEUM + I
                + (s32)(genus * 14.9f) : color, sors);
        }
        alioquin si (genus < 0.85f)
        {
            /* tunica ab imo pendens, manicae deorsum */
            _pannum(f, a, b, u / l, (u + lata) / l, 0.0f, 0.68f, -0.1f,
                IV, color, color, sors);
            _pannum(f, a, b, (u - 0.04f) / l, (u + 0.12f) / l, 0.56f,
                0.5f, -0.2f, I, color, color, sors + V);
            _pannum(f, a, b, (u + lata - 0.12f) / l, (u + lata + 0.04f)
                / l, 0.56f, 0.5f, -0.2f, I, color, color, sors + X);
        }
        alioquin
        {
            /* bracae: cingulum, crura duo */
            _pannum(f, a, b, u / l, (u + lata) / l, 0.0f, 0.3f, 0.0f,
                III, color, color, sors);
            _pannum(f, a, b, u / l, (u + lata * 0.46f) / l, 0.3f, 0.66f,
                -0.15f, II, color, color, sors + V);
            _pannum(f, a, b, (u + lata * 0.54f) / l, (u + lata) / l,
                0.3f, 0.66f, -0.15f, II, color, color, sors + X);
        }
        u += lata + 0.1f + 0.3f * _fors(f->semen, q + V);
    }
}

/* flores et folia in cista ante fenestram */
interior vacuum
_labrum (
    constans Forma* f,
               f32  semi,
               f32  radius)
{
    s32 testa  = TINCTA_TESTA + (_fors(f->semen, I) < 0.6f ? ZEPHYRUM
        : I);
    s32 k;

    _capsa(f, testa, -semi, semi, -0.24f, 0.0f, -radius, radius);
    _capsa(f, TINCTA_LAPIS, -semi - 0.04f, semi + 0.04f, -0.32f, -0.24f,
        -radius, radius * 1.1f);
    per (k = -I; k <= I; k += II)
    {
        Forma planta = *f;

        /* plantae duae in cista */
        planta.pes    = _ad(f, semi * 0.48f * (f32)k, 0.0f, 0.02f);
        planta.semen  = f->semen + (i32)(k + I);
        _plantam(&planta, 0.05f, semi * 0.52f, XIV, VI);
    }
}

/* capparis: fasciculus e pariete pendens */
interior vacuum
_capparim (
    constans Forma* f,
               f32  semi)
{
    s32 k;

    per (k = ZEPHYRUM; k < XVI; k++)
    {
        i32 q     = X + (i32)k * V;
        f32 pars  = (f32)k / 16.0f;

        /* e iunctura exit, deorsum pendet */
        _folium(f, f->materia + TINCTA_FOLIA + (s32)(_fors(f->semen, q)
            * 2.99f), semi * (1.0f - 0.5f * pars) * 1.5f
            * (_fors(f->semen, q + I) - 0.5f), 0.7f - 0.75f * pars,
            -0.1f + 0.18f * _fors(f->semen, q + II), 0.1f + 0.07f
            * _fors(f->semen, q + III), q + 5000u);
    }
    statua_structor_gleba(f->s, f->materia + TINCTA_FLOS + II, _ad(f,
        0.05f, 0.45f, 0.14f), stereometria_vector(0.07f, 0.07f, 0.06f),
        0.3f, f->semen + 40u);
}


/* ==================================================
 * Responsa
 * ================================================== */

interior Forma
_formam_parare (
              constans vacuum* datum,
    constans ApparatusPositio* e,
               StatuaStructor* s)
{
    Forma f;

    f.s        = s;
    f.materia  = ((constans ApparatusItalicus*)datum)->materia;
    f.pes      = stereometria_vector(_f(e->x), _f(e->y), _f(e->z));
    f.d_x      = (f32)e->d_x / (f32)APPARATUS_DIRECTIO;
    f.d_z      = (f32)e->d_z / (f32)APPARATUS_DIRECTIO;
    f.t_x      = -f.d_z;
    f.t_z      = f.d_x;
    f.semen    = e->semen;
    redde f;
}

/* res in solo stans capsa obstat */
interior vacuum
_obstare (
    constans ApparatusPositio* e,
                        Forma  f,
               StatuaStructor* gressus,
                          f32  altitudo)
{
    si (gressus)
    {
        f.s        = gressus;
        f.materia  = ZEPHYRUM;
        _capsa(&f, ZEPHYRUM, -_f(e->semi), _f(e->semi), -0.3f, altitudo,
            -_f(e->radius), _f(e->radius));
    }
}

interior b32
_respondere (
              constans vacuum* datum,
    constans ApparatusPositio* e,
               StatuaStructor* pictura,
               StatuaStructor* gressus)
{
    Forma f       = _formam_parare(datum, e, pictura);
      f32 semi    = _f(e->semi);
      f32 radius  = _f(e->radius);

    commutatio (e->usus)
    {
        casus APPARATUS_LIGNA:
            _struem(&f, semi, radius);
            _obstare(e, f, gressus, 1.1f);
            frange;
        casus APPARATUS_SEDES:
            _scamnum(&f, semi, radius, _f(e->altitudo));
            _obstare(e, f, gressus, _f(e->altitudo));
            frange;
        casus APPARATUS_OLLA:
            _ollam(&f, radius);
            _obstare(e, f, gressus, 0.8f);
            frange;
        casus APPARATUS_LABRUM:
            _labrum(&f, semi, radius);
            frange;
        casus APPARATUS_LINTEA:
            /* lintea secundum viam a vento moventur */
            _lintea(&f, e);
            frange;
        casus APPARATUS_HEDERA:
            _hederam(&f, semi, radius, _f(e->altitudo));
            frange;
        casus APPARATUS_CAPPARIS:
            _capparim(&f, semi);
            frange;
        casus APPARATUS_ARBOR:
            _cupressum(&f, _f(e->altitudo));
            _obstare(e, f, gressus, 3.0f);
            frange;
        casus APPARATUS_PUTEUS:
            _puteum(&f, radius);
            _obstare(e, f, gressus, 1.0f);
            frange;
        ordinarius:
            redde FALSUM;
    }
    redde VERUM;
}

/* fontes texturarum; FALSUM si structor deficit. Sine textura: -I */
interior b32
_fontes_ponere (
            StatuaStructor* s,
    constans TexturaGenita* lapis,
    constans TexturaGenita* testa,
    constans TexturaGenita* lignum,
                       s32* fontes)
{
    hic_manens constans f32 TEGULAE[FONTIUM] = { 1.0f, TEGULA_LAPIDIS,
        TEGULA_TESTAE, TEGULA_LIGNI };
    s32 k;

    fontes[FONS_NULLUS] = -I;
    statua_structor_texturas_alienas(s, VERUM);
    per (k = FONS_LAPIS; k < FONTIUM; k++)
    {
        constans TexturaGenita* t = k == FONS_LIGNUM ? lignum
            : k == FONS_TESTA ? testa : lapis;

        fontes[k] = -I;
        si (!t)
        {
            perge;
        }
        fontes[k] = statua_structor_materia_texturae(s, &t->color);
        si (   fontes[k] < ZEPHYRUM
            || !statua_structor_tabulam_normalium(s, fontes[k],
                   &t->normales, k == FONS_LAPIS ? 0.6f : 1.0f)
            || !statua_structor_tabulam_physicam(s, fontes[k],
                   &t->physica, 1.0f)
            || !statua_structor_materiam_proicere(s, fontes[k],
                   TEGULAE[k]))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

b32
apparatus_italicum_instituere (
            StatuaStructor* pictura,
    constans TexturaGenita* lapis,
    constans TexturaGenita* testa,
    constans TexturaGenita* lignum,
         ApparatusItalicus* datum,
           ApparatusStilus* stilus)
{
    hic_manens constans Tinctura TINCTURAE[TINCTAE] = {
        { FONS_TESTA, { 255.0f, 166.0f, 116.0f } },
        { FONS_TESTA, { 255.0f, 190.0f, 142.0f } },
        { FONS_NULLUS, { 74.0f, 54.0f, 40.0f } },
        { FONS_NULLUS, { 92.0f, 126.0f, 58.0f } },
        { FONS_NULLUS, { 74.0f, 108.0f, 56.0f } },
        { FONS_NULLUS, { 118.0f, 142.0f, 76.0f } },
        { FONS_NULLUS, { 200.0f, 62.0f, 54.0f } },
        { FONS_NULLUS, { 226.0f, 138.0f, 152.0f } },
        { FONS_NULLUS, { 238.0f, 224.0f, 196.0f } },
        { FONS_LAPIS, { 226.0f, 190.0f, 144.0f } },
        { FONS_LIGNUM, { 170.0f, 128.0f, 90.0f } },
        { FONS_NULLUS, { 104.0f, 80.0f, 60.0f } },
        { FONS_NULLUS, { 124.0f, 102.0f, 82.0f } },
        { FONS_NULLUS, { 208.0f, 172.0f, 122.0f } },
        { FONS_NULLUS, { 184.0f, 142.0f, 96.0f } },
        { FONS_NULLUS, { 64.0f, 100.0f, 60.0f } },
        { FONS_NULLUS, { 44.0f, 76.0f, 50.0f } },
        { FONS_NULLUS, { 176.0f, 160.0f, 128.0f } },
        { FONS_NULLUS, { 46.0f, 66.0f, 74.0f } },
        { FONS_NULLUS, { 240.0f, 234.0f, 220.0f } },
        { FONS_NULLUS, { 196.0f, 100.0f, 84.0f } },
        { FONS_NULLUS, { 126.0f, 154.0f, 178.0f } },
        { FONS_NULLUS, { 224.0f, 190.0f, 112.0f } },
        { FONS_NULLUS, { 204.0f, 200.0f, 194.0f } },
        { FONS_NULLUS, { 164.0f, 80.0f, 70.0f } },
        { FONS_NULLUS, { 102.0f, 128.0f, 152.0f } },
        { FONS_NULLUS, { 190.0f, 158.0f, 90.0f } }
    };
    s32 fontes[FONTIUM];
    s32 k;

    si (   !pictura || !datum || !stilus
        || !_fontes_ponere(pictura, lapis, testa, lignum, fontes))
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < TINCTAE; k++)
    {
        constans f32* c  = TINCTURAE[k].color;
        s32 fons         = fontes[TINCTURAE[k].fons];
        s32 m = fons >= ZEPHYRUM ? statua_structor_materia_similis(
            pictura, fons, c[ZEPHYRUM], c[I], c[II])
            : statua_structor_materia(pictura, c[ZEPHYRUM], c[I], c[II],
                k >= TINCTA_LINTEUM);

        si (m < ZEPHYRUM)
        {
            redde FALSUM;
        }
        si (k == ZEPHYRUM)
        {
            datum->materia = m;
        }
        (vacuum)statua_structor_materia_ubique(pictura, m, VERUM);
    }
    stilus->datum = datum;
    per (k = ZEPHYRUM; k < APPARATUS_USUUM; k++)
    {
        stilus->responsa[k] = _respondere;
    }
    redde VERUM;
}
