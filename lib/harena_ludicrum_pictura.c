/* harena_ludicrum_pictura.c - vide harena_ludicrum_pictura.h */

#include "harena_ludicrum_pictura.h"
#include "harena_ludicrum.h"
#include <math.h>

#define VARII          III
#define LATERA         XVI
#define VENA           0.012f    /* quantum vena ligni emineat */
#define PICTURA_ALTA   0.004f    /* super gramen, unitates mundi */
#define NUDUM          0.09f     /* pars tigni ima non picta */
#define MACULAE        CL
#define TESSERA        0.55f     /* mensurae, unitates mensae */

interior StereometriaVector
_v (
    f32 x,
    f32 y,
    f32 z)
{
    redde stereometria_vector(x, y, z);
}

interior PartesColor
_ex_tabula (
             PartesFaber* f,
            constans f32  colores[VARII][III],
                     i32  varietas,
                     f32  variatio)
{
    constans f32* c = colores[varietas % VARII];

    redde partes_color(f, c[ZEPHYRUM], c[I], c[II], variatio);
}

/* tignum: ut lapis pictum, venae ligni vix videntur; imum pictor
 * neglexit */
interior vacuum
_tignum_fingere (
    PartesFaber* f,
            i32  varietas,
            f32  longum,
            f32  altum,
            f32  latum)
{
    hic_manens constans f32 PICTI[VARII][III] = {
        { 170.0f, 166.0f, 160.0f }, { 152.0f, 150.0f, 150.0f },
        { 186.0f, 178.0f, 166.0f }
    };
    PartesColor pictum  = _ex_tabula(f, PICTI, varietas, 0.05f);
    PartesColor vena    = partes_color(f, 142.0f, 136.0f, 128.0f,
        0.05f);
    PartesColor lignum  = partes_color(f, 216.0f, 168.0f, 106.0f,
        0.04f);
            f32 imum    = altum * NUDUM;
            i32 k;

    partes_lapis(f, lignum, 0.0f, 0.0f, 0.0f, longum - 0.02f, imum,
        latum - 0.02f);
    partes_lapis(f, pictum, 0.0f, imum, 0.0f, longum, altum - imum,
        latum);
    per (k = ZEPHYRUM; k < III; k++)
    {
        f32 l  = longum * (0.3f + sors_f32(&f->sors) * 0.4f);
        f32 x  = (longum - 0.1f - l) * (sors_f32(&f->sors) - 0.5f);
        f32 y  = altum * (0.24f + (f32)k * 0.26f);
        f32 z  = latum * ((f32)k - 1.0f) * 0.3f;

        si (k != I)
        {
            partes_lapis(f, vena, x, y, 0.0f, l, altum * 0.035f, latum
                + VENA);
        }
        partes_lapis(f, vena, x, altum - 0.02f, z, l, 0.02f + VENA,
            latum * 0.035f);
    }
}

interior vacuum
_conum_fingere (
    PartesFaber* f,
            i32  varietas)
{
    hic_manens constans f32 COLORES[VARII][III] = {
        { 190.0f, 62.0f, 52.0f }, { 62.0f, 104.0f, 170.0f },
        { 214.0f, 160.0f, 60.0f }
    };
    hic_manens constans PartesAnulus CONUS[] = {
        { 0.0f, 0.86f }, { 0.12f, 1.0f }, { 1.4f, 0.13f },
        { 1.5f, 0.06f }
    };
    PartesColor color   = _ex_tabula(f, COLORES, varietas, 0.05f);
    PartesColor lignum  = partes_color(f, 216.0f, 168.0f, 106.0f,
        0.03f);

    partes_tornus(f, color, color, 0.0f, 0.0f, CONUS, IV, LATERA, 0.0f);
    partes_lapis(f, lignum, 0.0f, 1.42f, 0.0f, 0.12f, 0.12f, 0.12f);
}

/* prisma cuius culmen secundum x currit */
interior vacuum
_tectum_fingere (
    PartesFaber* f)
{
           PartesColor color   = partes_color(f, 176.0f, 66.0f, 52.0f,
               0.05f);
           PartesColor lignum  = partes_color(f, 216.0f, 168.0f, 106.0f,
               0.03f);
    StereometriaVector intus   = _v(0.0f, 0.3f, 0.0f);
                   f32 a       = 0.79f;
                   f32 b       = 1.1f;
                   f32 c       = 0.85f;
                   i32 k;

    per (k = ZEPHYRUM; k < II; k++)
    {
                       f32 u = k ? 1.0f : -1.0f;
                       s32 m = partes_materia(f, color);
        StereometriaVector p = _v(-a, 0.0f, u * c);
        StereometriaVector q = _v(a, 0.0f, u * c);
        StereometriaVector s = _v(-a, b, 0.0f);
        StereometriaVector t = _v(a, b, 0.0f);

        statua_structor_triangulum(f->s, m, p, q, t, intus, NIHIL);
        statua_structor_triangulum(f->s, m, p, t, s, intus, NIHIL);
        statua_structor_triangulum(f->s, lignum.prima, _v(u * a, 0.0f,
            -c), _v(u * a, 0.0f, c), _v(u * a, b, 0.0f), intus, NIHIL);
    }
    statua_structor_triangulum(f->s, lignum.prima, _v(-a, 0.0f, -c),
        _v(a, 0.0f, -c), _v(a, 0.0f, c), intus, NIHIL);
    statua_structor_triangulum(f->s, lignum.prima, _v(-a, 0.0f, -c),
        _v(a, 0.0f, c), _v(-a, 0.0f, c), intus, NIHIL);
}

/* puncta: quinque a fronte, unum supra, bina a lateribus */
interior vacuum
_aleam_fingere (
    PartesFaber* f)
{
    PartesColor ebur     = partes_color(f, 226.0f, 216.0f, 192.0f,
        0.02f);
    PartesColor punctum  = partes_color(f, 60.0f, 44.0f, 40.0f, 0.0f);
            f32 d        = 0.42f;
            i32 k;

    partes_lapis(f, ebur, 0.0f, 0.0f, 0.0f, d * 2.0f, d * 2.0f,
        d * 2.0f);
    partes_lapis(f, punctum, 0.0f, d * 2.0f - 0.01f, 0.0f, 0.2f, 0.02f,
        0.2f);
    per (k = ZEPHYRUM; k < V; k++)
    {
        f32 x  = k == IV ? 0.0f : k & I ? 0.22f : -0.22f;
        f32 y  = k == IV ? 0.0f : k & II ? 0.22f : -0.22f;

        partes_lapis(f, punctum, x, d + y - 0.07f, 0.0f, 0.14f, 0.14f,
            d * 2.0f + 0.02f);
        si (k == I || k == II)
        {
            partes_lapis(f, punctum, 0.0f, d + y - 0.07f, x, d * 2.0f
                + 0.02f, 0.14f, 0.14f);
        }
    }
}

interior vacuum
_arborem_fingere (
    PartesFaber* f,
            i32  varietas)
{
    hic_manens constans f32 COLORES[VARII][III] = {
        { 74.0f, 128.0f, 66.0f }, { 92.0f, 146.0f, 70.0f },
        { 58.0f, 112.0f, 74.0f }
    };
    hic_manens constans PartesAnulus BASIS[] = {
        { 0.0f, 0.3f }, { 0.1f, 0.3f }, { 0.12f, 0.24f }
    };
    hic_manens constans PartesAnulus COMA[] = {
        { 0.36f, 0.42f }, { 0.42f, 0.46f }, { 0.82f, 0.22f },
        { 0.82f, 0.36f }, { 1.4f, 0.05f }
    };
    PartesColor folia   = _ex_tabula(f, COLORES, varietas, 0.06f);
    PartesColor lignum  = partes_color(f, 150.0f, 104.0f, 62.0f, 0.05f);

    partes_tornus(f, folia, folia, 0.0f, 0.0f, BASIS, III, LATERA,
        0.0f);
    partes_lapis(f, lignum, 0.0f, 0.1f, 0.0f, 0.15f, 0.36f, 0.15f);
    partes_tornus(f, folia, folia, 0.0f, 0.0f, COMA, V, VIII, 0.05f);
}

interior vacuum
_basem_fingere (
    PartesFaber* f,
            f32  rubrum,
            f32  viride,
            f32  caeruleum)
{
    hic_manens constans PartesAnulus BASIS[] = {
        { 0.0f, 0.34f }, { 0.07f, 0.34f }, { 0.1f, 0.29f }
    };
    PartesColor ora      = partes_color(f, rubrum, viride, caeruleum,
        0.04f);
    PartesColor gramen   = partes_color(f, 104.0f, 138.0f, 66.0f,
        0.03f);

    partes_tornus(f, ora, gramen, 0.0f, 0.0f, BASIS, III, LATERA, 0.0f);
}

/* limax, spora, gigas lapideus: ligna picta */
interior vacuum
_hostem_fingere (
    PartesFaber* f,
            i32  varietas)
{
    hic_manens constans PartesAnulus CAULIS[] = {
        { 0.1f, 0.15f }, { 0.44f, 0.12f }
    };
    hic_manens constans PartesAnulus PILEUS[] = {
        { 0.4f, 0.12f }, { 0.44f, 0.31f }, { 0.6f, 0.25f },
        { 0.76f, 0.08f }
    };
    PartesColor oculus = partes_color(f, 40.0f, 32.0f, 40.0f, 0.0f);
            f32 facies  = 0.13f;
            f32 altus   = 0.28f;
            i32 k;

    _basem_fingere(f, 168.0f, 56.0f, 48.0f);
    si (varietas % VARII == ZEPHYRUM)
    {
        PartesColor limax = partes_color(f, 108.0f, 190.0f, 92.0f,
            0.05f);

        statua_structor_gleba(f->s, limax.prima, _v(0.0f, 0.32f, 0.0f),
            _v(0.28f, 0.26f, 0.25f), 0.06f, III);
        facies  = 0.22f;
        altus   = 0.36f;
    }
    alioquin si (varietas % VARII == I)
    {
        PartesColor caro   = partes_color(f, 226.0f, 206.0f, 176.0f,
            0.03f);
        PartesColor rubra  = partes_color(f, 196.0f, 74.0f, 66.0f,
            0.05f);

        partes_tornus(f, caro, caro, 0.0f, 0.0f, CAULIS, II, X, 0.0f);
        partes_tornus(f, rubra, rubra, 0.0f, 0.0f, PILEUS, IV, X, 0.0f);
    }
    alioquin
    {
        PartesColor saxum = partes_color(f, 128.0f, 130.0f, 138.0f,
            0.1f);

        partes_lapis(f, saxum, -0.1f, 0.1f, 0.0f, 0.13f, 0.2f, 0.16f);
        partes_lapis(f, saxum, 0.1f, 0.1f, 0.0f, 0.13f, 0.2f, 0.16f);
        partes_lapis(f, saxum, 0.0f, 0.28f, 0.0f, 0.42f, 0.3f, 0.26f);
        partes_lapis(f, saxum, -0.27f, 0.2f, 0.02f, 0.13f, 0.36f,
            0.16f);
        partes_lapis(f, saxum, 0.27f, 0.2f, 0.02f, 0.13f, 0.36f, 0.16f);
        partes_lapis(f, saxum, 0.0f, 0.57f, 0.02f, 0.22f, 0.2f, 0.2f);
        altus = 0.66f;
    }
    per (k = ZEPHYRUM; k < II; k++)
    {
        partes_lapis(f, oculus, k ? 0.06f : -0.06f, altus, facies
            - 0.01f, 0.04f, 0.07f, 0.03f);
    }
}

interior vacuum
_ballistam_fingere (
    PartesFaber* f)
{
    PartesColor lignum  = partes_color(f, 168.0f, 114.0f, 66.0f, 0.07f);
    PartesColor fuscum  = partes_color(f, 104.0f, 70.0f, 46.0f, 0.05f);
    PartesColor rubrum  = partes_color(f, 176.0f, 58.0f, 48.0f, 0.03f);
            i32 k;

    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 u = k ? 0.27f : -0.27f;

        partes_lapis(f, lignum, 0.0f, 0.14f, u, 1.24f, 0.16f, 0.13f);
        partes_lapis(f, fuscum, 0.1f, 0.3f, u, 0.14f, 0.66f, 0.12f);
        statua_structor_tubus(f->s, rubrum.prima, _v(-0.42f, 0.17f, u
            * 1.36f), 0.17f, _v(-0.42f, 0.17f, u * 1.06f), 0.17f, XII,
            0.0f, 1.0f, VERUM);
        statua_structor_tubus(f->s, rubrum.prima, _v(0.42f, 0.17f, u
            * 1.36f), 0.17f, _v(0.42f, 0.17f, u * 1.06f), 0.17f, XII,
            0.0f, 1.0f, VERUM);
    }
    partes_lapis(f, fuscum, 0.1f, 0.88f, 0.0f, 0.12f, 0.1f, 0.62f);
    statua_structor_tubus(f->s, lignum.prima, _v(0.5f, 0.3f, 0.0f),
        0.06f, _v(-0.52f, 0.72f, 0.0f), 0.05f, VIII, 0.0f, 1.0f, VERUM);
    partes_lapis(f, fuscum, -0.52f, 0.66f, 0.0f, 0.26f, 0.12f, 0.26f);
}

b32
harena_ludicrum_fingere (
       PartesFaber* f,
    HarenaResGenus  genus,
               i32  varietas)
{
    constans HarenaResForma* forma = harena_res_forma(genus);

    si (genus == HARENA_RES_CONUS)
    {
        _conum_fingere(f, varietas);
    }
    alioquin si (genus == HARENA_RES_TECTUM)
    {
        _tectum_fingere(f);
    }
    alioquin si (harena_ludicri_tignum(genus) && forma)
    {
        _tignum_fingere(f, varietas, forma->partes[ZEPHYRUM].a,
            forma->partes[ZEPHYRUM].b, forma->partes[ZEPHYRUM].c);
    }
    alioquin si (genus == HARENA_RES_ALEA)
    {
        _aleam_fingere(f);
    }
    alioquin si (genus == HARENA_RES_ARBOR)
    {
        _arborem_fingere(f, varietas);
    }
    alioquin si (genus == HARENA_RES_HEROS)
    {
        _basem_fingere(f, 56.0f, 96.0f, 168.0f);
    }
    alioquin si (genus == HARENA_RES_HOSTIS)
    {
        _hostem_fingere(f, varietas);
    }
    alioquin si (genus == HARENA_RES_BALLISTA)
    {
        _ballistam_fingere(f);
    }
    alioquin
    {
        redde FALSUM;
    }
    redde VERUM;
}

interior vacuum
_quadrum_pingere (
    PartesFaber* f,
            s32  materia,
            f32  x,
            f32  y,
            f32  z,
            f32  lata,
            f32  longa)
{
                   f32 a     = lata * 0.5f;
                   f32 c     = longa * 0.5f;
    StereometriaVector infra = _v(x, y - 5.0f, z);

    statua_structor_triangulum(f->s, materia, _v(x - a, y, z - c), _v(x
        + a, y, z - c), _v(x + a, y, z + c), infra, NIHIL);
    statua_structor_triangulum(f->s, materia, _v(x - a, y, z - c), _v(x
        + a, y, z + c), _v(x - a, y, z + c), infra, NIHIL);
}

vacuum
harena_ludicri_tabulam_pingere (
    PartesFaber* f,
            f32  y)
{
    PartesColor clarum  = partes_color(f, 134.0f, 170.0f, 78.0f, 0.03f);
    PartesColor fuscum  = partes_color(f, 96.0f, 136.0f, 62.0f, 0.03f);
    PartesColor via     = partes_color(f, 196.0f, 168.0f, 118.0f,
        0.04f);
            f32 s       = HARENA_VORAGO_SCALA;
            i32 k;

    y += PICTURA_ALTA;
    /* ictus penicilli */
    per (k = ZEPHYRUM; k < MACULAE; k++)
    {
        f32 x  = (sors_f32(&f->sors) * 2.0f - 1.0f) * 6.6f;
        f32 z  = (sors_f32(&f->sors) * 2.0f - 1.0f) * 4.5f;
        f32 l  = 0.16f + sors_f32(&f->sors) * 0.3f;

        si (x > -0.9f && x < 0.9f && z > -1.0f)
        {
            perge;
        }
        _quadrum_pingere(f, partes_materia(f, k & I ? clarum : fuscum),
            x * s, y, z * s, l * s, 0.07f * s);
    }
    /* via ab arce per portam, tesseris */
    per (k = ZEPHYRUM; k < XX; k++)
    {
        f32 z = -0.55f + (f32)(k / II) * (TESSERA + 0.03f);
        f32 x = (k & I ? 0.5f : -0.5f) * (TESSERA + 0.03f);

        _quadrum_pingere(f, partes_materia(f, via), (x
            + partes_tremor(f, 0.04f)) * s, y, z * s, TESSERA * s,
            TESSERA * s);
    }
}
