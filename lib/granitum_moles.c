/* granitum_moles.c - vide granitum_moles.h */
#include "granitum_moles.h"
#include "fixus.h"
#include "granitum_superficies.h"
#include "mathematica.h"
#include "polyhedrum.h"
#include <math.h>
#include <string.h>

/* ratio lectionis maioris tegulae (non integra, ne congruant) */
#define MIXTIO_MENSURARUM  5.3f
#define TEMPESTAS_VIS      1.0f
/* PONDERA verticum (materia-proiecta-spec P7). Expositio: quota pars
 * IX radiorum sursum missorum petram non tangit. Stria: in facie
 * ardua, quam prope supra verticem facies desinit, unde aqua defluit */
#define EXPOSITIO_GRADUS   X
#define STRIA_ALTE         3.0f
#define STRIA_ARDUA        0.4f

#define PUNCTA_MAXIMA      3600000.0f
#define INFRA_CELLAE       2.0f
#define LENITATIS_GYRI     VIII
#define REDITUS_GYRI       VI
#define REDITUS_VICINI     IV
#define REDITUS_GRADUS     0.25f   /* pars motus inter vicinos */
#define LENITATIS_MAXIMUM  1.0f    /* cellae: vertex non longius it */
#define CUBUS              VIII
#define CIRCULUS           6.283185307179586
#define PISCINA_LABORIS    ((memoriae_index)XVI * MXXIV * MXXIV)

/* granitum sine veste: canum, ut forma sola iudicetur */
#define CANUS              158.0f

#define RIVUS_LAPIDIS      1013u
#define RIVUS_RUINAE       1019u
#define RIVUS_MACULAE      1061u

interior f32
_minor (
    f32 a,
    f32 b)
{
    redde a < b ? a : b;
}

interior f32
_maior (
    f32 a,
    f32 b)
{
    redde a > b ? a : b;
}

interior s32
_pavimentum (
    f32 v)
{
    s32 n = (s32)v;

    redde (f32)n > v ? n - I : n;
}

f32
granitum_moles_fortuna (
    i32 semen,
    s32 a,
    s32 b,
    i32 rivus)
{
    redde (f32)fixus_fortuitum((i32)a, (i32)b, fixus_dispersio(rivus,
        semen, ZEPHYRUM)) / (f32)FIXUS_UNUM;
}

f32
granitum_moles_strepitus (
    StereometriaVector p,
                   i32 semen)
{
    s32 n[III];
    f32 t[III];
    f32 summae[II];
    s32 k;

    n[ZEPHYRUM]  = _pavimentum(p.x);
    n[I]         = _pavimentum(p.y);
    n[II]        = _pavimentum(p.z);
    t[ZEPHYRUM]  = p.x - (f32)n[ZEPHYRUM];
    t[I]         = p.y - (f32)n[I];
    t[II]        = p.z - (f32)n[II];
    per (k = ZEPHYRUM; k < III; k++)
    {
        t[k] = t[k] * t[k] * (3.0f - 2.0f * t[k]);
    }
    per (k = ZEPHYRUM; k < II; k++)
    {
        i32 s = fixus_dispersio((i32)(n[I] + k), semen, ZEPHYRUM);
        f32 a = (f32)fixus_fortuitum((i32)n[ZEPHYRUM], (i32)n[II], s);
        f32 b = (f32)fixus_fortuitum((i32)(n[ZEPHYRUM] + I),
            (i32)n[II], s);
        f32 d = (f32)fixus_fortuitum((i32)n[ZEPHYRUM], (i32)(n[II]
            + I), s);
        f32 e = (f32)fixus_fortuitum((i32)(n[ZEPHYRUM] + I),
            (i32)(n[II] + I), s);

        a          += (b - a) * t[ZEPHYRUM];
        d          += (e - d) * t[ZEPHYRUM];
        summae[k]  = a + (d - a) * t[II];
    }
    redde 2.0f * (summae[ZEPHYRUM] + (summae[I] - summae[ZEPHYRUM])
        * t[I]) / (f32)FIXUS_UNUM - 1.0f;
}

vacuum
granitum_moles_lapidem (
               Solidum* solidum,
    StereometriaVector  centrum,
    StereometriaVector  semiaxes,
                   i32  semen)
{
      PolyhedrumPlanum plana[IX];
    StereometriaVector axes[III];
    StereometriaVector imum;
    StereometriaVector summum;
                   f32 latera[III];
                   f32 radius;
                   f64 s;
                   f64 c;
                   f32 nutus;
                   s32 k;

    si (!solidum)
    {
        redde;
    }
    latera[ZEPHYRUM]  = semiaxes.x;
    latera[I]         = semiaxes.y;
    latera[II]        = semiaxes.z;
    mathematica_sinus_cosinus(CIRCULUS * (f64)granitum_moles_fortuna(
        semen, ZEPHYRUM, ZEPHYRUM, RIVUS_LAPIDIS), &s, &c);
    nutus = 0.7f * (granitum_moles_fortuna(semen, I, ZEPHYRUM,
        RIVUS_LAPIDIS) - 0.5f);
    axes[I] = stereometria_normalizare(stereometria_vector(nutus, 1.0f,
        0.7f * (granitum_moles_fortuna(semen, II, ZEPHYRUM,
            RIVUS_LAPIDIS) - 0.5f)));
    axes[ZEPHYRUM] = stereometria_normalizare(stereometria_crux(
        axes[I], stereometria_vector((f32)s, 0.0f, (f32)c)));
    axes[II] = stereometria_crux(axes[ZEPHYRUM], axes[I]);
    radius   = 1.25f * (f32)sqrt((f64)(semiaxes.x * semiaxes.x
        + semiaxes.y * semiaxes.y + semiaxes.z * semiaxes.z))
        + II * solidum->gradus;
    imum    = stereometria_subtrahere(centrum, stereometria_vector(
        radius, radius, radius));
    summum  = stereometria_addere(centrum, stereometria_vector(radius,
        radius, radius));
    si (   imum.x < solidum->origo.x || imum.z < solidum->origo.z
        || summum.x > solidum->origo.x + (f32)(solidum->lata - I)
            * solidum->gradus
        || summum.y > solidum->origo.y + (f32)(solidum->alta - I)
            * solidum->gradus
        || summum.z > solidum->origo.z + (f32)(solidum->longa - I)
            * solidum->gradus)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < IX; k++)
    {
        StereometriaVector n;
                       f32 d;

        si (k < VI)
        {
            /* facies: axis suus, paulum obliquus */
            f32 signum = (k & I) ? 1.0f : -1.0f;

            n = stereometria_scalare(axes[k >> I], signum);
            n = stereometria_addere(n, stereometria_scalare(
                axes[((k >> I) + I) % III], 0.36f
                * (granitum_moles_fortuna(semen, k, I, RIVUS_LAPIDIS)
                    - 0.5f)));
            n = stereometria_addere(n, stereometria_scalare(
                axes[((k >> I) + II) % III], 0.36f
                * (granitum_moles_fortuna(semen, k, II, RIVUS_LAPIDIS)
                    - 0.5f)));
            d = latera[k >> I];
        }
        alioquin
        {
            /* angulus abscissus */
            f32 a = granitum_moles_fortuna(semen, k, III,
                RIVUS_LAPIDIS) < 0.5f ? -1.0f : 1.0f;
            f32 b = granitum_moles_fortuna(semen, k, IV,
                RIVUS_LAPIDIS) < 0.5f ? -1.0f : 1.0f;

            n = stereometria_addere(stereometria_scalare(
                axes[ZEPHYRUM], a / latera[ZEPHYRUM]),
                stereometria_addere(stereometria_scalare(axes[I],
                    (k == VI ? 1.0f : 0.3f) / latera[I]),
                    stereometria_scalare(axes[II], b / latera[II])));
            d = (1.55f + 0.5f * granitum_moles_fortuna(semen, k, V,
                RIVUS_LAPIDIS)) / stereometria_longitudo(n);
        }
        plana[k].normalis   = stereometria_normalizare(n);
        plana[k].distantia  = d + stereometria_productum(
            plana[k].normalis, centrum);
    }
    solidum_addere_in_capsa(solidum, plana, IX, imum, summum);
}

f32
granitum_moles_solum (
    constans Solidum* solidum,
                 f32  x,
                 f32  z)
{
    s32 j;

    si (!solidum)
    {
        redde 0.0f;
    }
    per (j = solidum->alta - II; j > ZEPHYRUM; j--)
    {
        f32 y = solidum->origo.y + (f32)j * solidum->gradus;
        f32 v = solidum_legere(solidum, stereometria_vector(x, y, z));

        si (v < 0.0f)
        {
            redde _maior(0.0f, y - v);
        }
    }
    redde 0.0f;
}

vacuum
granitum_moles_ruinam (
    Solidum* solidum,
        s32  numerus,
        f32  maximum,
        f32  spatium,
        f32  angulus,
        f32  latitudo,
        i32  semen)
{
    f32 medium_x;
    f32 medium_z;
    f32 longe;
    s32 n;

    si (!solidum || !(maximum > 0.0f))
    {
        redde;
    }
    medium_x  = solidum->origo.x + (f32)(solidum->lata - I)
        * solidum->gradus * 0.5f;
    medium_z  = solidum->origo.z + (f32)(solidum->longa - I)
        * solidum->gradus * 0.5f;
    longe     = (f32)(solidum->lata + solidum->longa)
        * solidum->gradus * 0.5f;
    per (n = ZEPHYRUM; n < numerus; n++)
    {
        /* pauca magna, multa parva */
        f32 f = granitum_moles_fortuna(semen, n, ZEPHYRUM,
            RIVUS_RUINAE);
        f32 mensura = maximum * (0.3f + 0.7f * f * f * f);
        f32 procul = granitum_moles_fortuna(semen, n, I, RIVUS_RUINAE);
        f32 t;
        f64 s;
        f64 c;

        si (mensura < 1.4f * solidum->gradus)
        {
            mensura = 1.4f * solidum->gradus;
        }
        mathematica_sinus_cosinus((f64)(angulus + latitudo
            * (granitum_moles_fortuna(semen, n, II, RIVUS_RUINAE)
                - 0.5f)), &s, &c);
        procul = spatium * procul * procul + mensura * 0.4f;
        per (t = longe; t > 0.0f; t -= solidum->gradus)
        {
            StereometriaVector p = stereometria_vector(medium_x
                + (f32)c * t, mensura * 0.35f, medium_z + (f32)s * t);

            si (   p.x > solidum->origo.x && p.z > solidum->origo.z
                && p.x < 2.0f * medium_x - solidum->origo.x
                && p.z < 2.0f * medium_z - solidum->origo.z
                && solidum_legere(solidum, p) < procul)
            {
                granitum_moles_lapidem(solidum, p,
                    stereometria_vector(mensura * (0.8f + 0.6f
                        * granitum_moles_fortuna(semen, n, III,
                            RIVUS_RUINAE)), mensura * (0.55f + 0.35f
                        * granitum_moles_fortuna(semen, n, IV,
                            RIVUS_RUINAE)), mensura),
                    fixus_dispersio(semen, (i32)n, RIVUS_RUINAE));
                frange;
            }
        }
    }
}

f32
granitum_moles_solum_datum (
    constans GranitumSolum* s,
                       f32  x,
                       f32  z)
{
    f32 gradus  = 2.0f * s->dimidium / (f32)(s->latus - I);
    f32 u       = _maior(0.0f, _minor((f32)(s->latus - I) - 0.001f,
        (x + s->dimidium) / gradus));
    f32 w       = _maior(0.0f, _minor((f32)(s->latus - I) - 0.001f,
        (z + s->dimidium) / gradus));
    s32 i            = (s32)u;
    s32 j            = (s32)w;
    constans f32* p  = s->altitudines + j * s->latus + i;
    f32 imum    = _minor(_minor(p[ZEPHYRUM], p[I]), _minor(p[s->latus],
        p[s->latus + I]));
    f32 summum  = _maior(_maior(p[ZEPHYRUM], p[I]), _maior(p[s->latus],
        p[s->latus + I]));

    u -= (f32)i;
    w -= (f32)j;
    redde (p[ZEPHYRUM] * (1.0f - u) + p[I] * u) * (1.0f - w)
        + (p[s->latus] * (1.0f - u) + p[s->latus + I] * u) * w
        - 0.35f * (summum - imum);
}

vacuum
granitum_moles_lapidem_in_solo (
                   Solidum* solidum,
    constans GranitumSolum* solum,
                       f32  x,
                       f32  z,
        StereometriaVector  semiaxes,
                       i32  semen)
{
    f32 y = granitum_moles_solum_datum(solum, x, z);
    f32 r = 0.84f * semiaxes.x;
    i32 n;

    per (n = ZEPHYRUM; n < VIII; n++)
    {
        f64 a = (f64)n * 0.7853981633974483;

        y = _minor(y, granitum_moles_solum_datum(solum, x + r
            * (f32)mathematica_cosinus(a), z + r
            * (f32)mathematica_sinus(a)));
    }
    si (y < semiaxes.x * 0.67f + 1.0f)
    {
        redde;
    }
    granitum_moles_lapidem(solidum, stereometria_vector(x, y
        + semiaxes.y * 0.24f, z), semiaxes, semen);
}

/* normalis superficiei in loco: declivitas campi (extra spectat) */
interior StereometriaVector
_normalis_campi (
      constans Solidum* s,
    StereometriaVector  p)
{
                   f32 h = s->gradus * 0.5f;
    StereometriaVector n = stereometria_vector(
        solidum_legere(s, stereometria_vector(p.x + h, p.y, p.z))
            - solidum_legere(s, stereometria_vector(p.x - h, p.y,
                p.z)),
        solidum_legere(s, stereometria_vector(p.x, p.y + h, p.z))
            - solidum_legere(s, stereometria_vector(p.x, p.y - h,
                p.z)),
        solidum_legere(s, stereometria_vector(p.x, p.y, p.z + h))
            - solidum_legere(s, stereometria_vector(p.x, p.y,
                p.z - h)));

    si (stereometria_longitudo(n) < 0.000001f)
    {
        redde stereometria_vector(0.0f, 1.0f, 0.0f);
    }
    redde stereometria_normalizare(n);
}

/* pondera verticis: pondera[0] expositio, pondera[1] stria */
interior vacuum
_pondera (
      constans Solidum* s,
    StereometriaVector  p,
                   f32  longe,
                   f32  pondera[II])
{
    hic_manens constans f32 RADII[IX][III] = {
        { 0.0f, 1.0f, 0.0f },
        { 0.707f, 0.707f, 0.0f }, { -0.707f, 0.707f, 0.0f },
        { 0.0f, 0.707f, 0.707f }, { 0.0f, 0.707f, -0.707f },
        { 0.66f, 0.34f, 0.66f }, { -0.66f, 0.34f, 0.66f },
        { 0.66f, 0.34f, -0.66f }, { -0.66f, 0.34f, -0.66f }
    };
    StereometriaVector n = _normalis_campi(s, p);
    StereometriaVector initium = stereometria_addere(p,
        stereometria_scalare(n, s->gradus * 0.8f));
                   s32 aperti = ZEPHYRUM;
                   s32 r;
                   s32 k;

    per (r = ZEPHYRUM; r < IX; r++)
    {
        b32 apertus = VERUM;

        per (k = I; k <= EXPOSITIO_GRADUS && apertus; k++)
        {
            f32 t = longe * (f32)k / (f32)EXPOSITIO_GRADUS;

            si (solidum_legere(s, stereometria_vector(
                initium.x + RADII[r][ZEPHYRUM] * t,
                initium.y + RADII[r][I] * t,
                initium.z + RADII[r][II] * t)) < 0.0f)
            {
                apertus = FALSUM;
            }
        }
        aperti += apertus ? I : ZEPHYRUM;
    }
    pondera[ZEPHYRUM]  = (f32)aperti / 9.0f;
    pondera[I]         = 0.0f;
    si (n.y < STRIA_ARDUA && n.y > -STRIA_ARDUA)
    {
        f32 h;

        /* sursum secundum faciem: ubi punctum paulo INTRA faciem
         * iam aer est, facies ibi desinit */
        per (h = s->gradus; h <= STRIA_ALTE; h += s->gradus)
        {
            si (solidum_legere(s, stereometria_vector(
                    p.x - n.x * s->gradus * 1.5f, p.y + h,
                    p.z - n.z * s->gradus * 1.5f)) > 0.0f)
            {
                pondera[I] = 1.0f - h / STRIA_ALTE;
                frange;
            }
        }
    }
}

/* tempestas magna mensura: facies lata numquam aequaliter pallet.
 * Maculae lichenum latae, et fasciae aquae nigrae deorsum per facies
 * arduas (6.3); y in strepitu contracta est, ergo fascia longa */
interior vacuum
_maculare (
    StereometriaVector p,
                   f32 n_y,
                   i32 semen,
                   f32 pondera[II])
{
    f32 macula = 0.65f * granitum_moles_strepitus(stereometria_vector(
        p.x / 17.0f, p.y / 23.0f, p.z / 17.0f), semen + RIVUS_MACULAE)
        + 0.35f * granitum_moles_strepitus(stereometria_vector(
            p.x / 5.0f, p.y / 7.0f, p.z / 5.0f), semen + RIVUS_MACULAE
                + I);
    f32 fascia = granitum_moles_strepitus(stereometria_vector(
        p.x / 6.5f, p.y / 75.0f, p.z / 6.5f), semen + RIVUS_MACULAE
            + II) + 0.4f * granitum_moles_strepitus(
                stereometria_vector(p.x / 2.6f, p.y / 40.0f,
                    p.z / 2.6f), semen + RIVUS_MACULAE + III);
    f32 arduum = 1.0f - (n_y < 0.0f ? -n_y : n_y);

    pondera[ZEPHYRUM] *= _maior(0.0f, _minor(1.0f, 0.46f + 0.8f
        * macula));
    fascia      = _maior(0.0f, _minor(1.0f, (fascia - 0.02f) * 1.9f))
        * _minor(1.0f, arduum * 2.2f);
    pondera[I]  = _maior(pondera[I], 0.85f * fascia);
}

/* @petitio: tegula eius sola legitur */
interior s32
_materiam_addere (
    constans GranitumSuperficiesPetitio* superficies,
                         constans Imago* color,
                         constans Imago* normales,
                         constans Imago* physica,
                         StatuaStructor* structor)
{
    s32 materia = statua_structor_materia_texturae(structor, color);

    /* tegula in unitatibus: pollices per XXIV */
    si (   materia < ZEPHYRUM
        || !statua_structor_tabulam_normalium(structor, materia,
            normales, 1.0f)
        || !statua_structor_tabulam_physicam(structor, materia,
            physica, 1.0f)
        || !statua_structor_materiam_proicere(structor, materia,
            superficies->tegula / 24.0f)
        || !statua_structor_materiam_miscere(structor, materia,
            MIXTIO_MENSURARUM)
        || !statua_structor_materiae_tempestatem(structor, materia,
            TEMPESTAS_VIS))
    {
        redde -I;
    }
    redde materia;
}

s32
granitum_moles_materia (
      constans f32* valores,
               i32  semen,
    StatuaStructor* structor,
           Piscina* labor)
{
    GranitumSuperficiesPetitio superficies;
                 TexturaGenita tabulae;

    granitum_superficies_ordinaria(valores, &superficies);
    superficies.semen = semen;
    si (!granitum_superficies_generare(&superficies, labor, &tabulae))
    {
        redde -I;
    }
    redde _materiam_addere(&superficies, &tabulae.color,
        &tabulae.normales, &tabulae.physica, structor);
}

/* tabulae paratae: nihil generatur */
interior s32
_materiam_paratam (
    constans GranitumMoles* m,
            StatuaStructor* structor)
{
    GranitumSuperficiesPetitio superficies;

    granitum_superficies_ordinaria(m->valores, &superficies);
    redde _materiam_addere(&superficies, &m->texturae[ZEPHYRUM],
        &m->texturae[I], &m->texturae[II], structor);
}

vacuum
granitum_moles_pingere (
               constans Solidum* solidum,
    constans StereometriaVector* anguli,
                            i32  triangula,
                            s32  materia,
                            f32  expositio,
                            f32  imum,
                            i32  semen,
                            b32  lenis,
                 StatuaStructor* structor)
{
    i32 k;
    i32 a;

    per (k = ZEPHYRUM; k < triangula; k++)
    {
        constans StereometriaVector* q = &anguli[k * III];
                 StereometriaVector  n;
                                f32  pondera[VI];

        si (   q[ZEPHYRUM].y < imum && q[I].y < imum
            && q[II].y < imum)
        {
            perge;
        }
        n = stereometria_normalizare(stereometria_crux(
            stereometria_subtrahere(q[I], q[ZEPHYRUM]),
            stereometria_subtrahere(q[II], q[ZEPHYRUM])));
        per (a = ZEPHYRUM; expositio > 0.0f && a < III; a++)
        {
            _pondera(solidum, q[a], expositio, &pondera[a * II]);
            /* lenis: macula a campo, ne triangula vicina discrepent */
            _maculare(q[a], lenis ? _normalis_campi(solidum, q[a]).y
                : n.y, semen, &pondera[a * II]);
        }
        statua_structor_triangulum(structor, materia, q[ZEPHYRUM],
            q[I], q[II], stereometria_subtrahere(q[ZEPHYRUM], n),
            expositio > 0.0f ? pondera : NIHIL);
    }
}

interior Solidum*
_craticulam_creare (
    constans GranitumMoles* m,
                   Piscina* labor)
{
    f32 g = _maior(0.1f, m->cella);
    s32 conatus;

    per (conatus = ZEPHYRUM; conatus < XL; conatus++)
    {
        f32 lata   = (m->summum.x - m->imum.x) / g + 5.0f;
        f32 alta   = m->summum.y / g + INFRA_CELLAE + 5.0f;
        f32 longa  = (m->summum.z - m->imum.z) / g + 5.0f;

        si (lata * alta * longa < PUNCTA_MAXIMA)
        {
            redde solidum_creare(labor, (s32)lata, (s32)alta,
                (s32)longa, g, stereometria_vector(m->imum.x
                    - 2.0f * g, -(INFRA_CELLAE + 1.0f) * g,
                    m->imum.z - 2.0f * g));
        }
        g *= 1.06f;
    }
    redde NIHIL;
}

interior vacuum
_implere (
    constans GranitumMoles* m,
                   Solidum* s)
{
    /* medium cubi ab angulo remotissimo: dimidia diagonalis; pars
     * addita erroribus distantiae cedit */
    f32 tuta = 1.35f * 0.8661f * (f32)CUBUS * s->gradus;
    s32 a;
    s32 b;
    s32 c;
    s32 i;
    s32 j;
    s32 k;

    per (c = ZEPHYRUM; c < s->longa; c += CUBUS)
    {
        per (b = ZEPHYRUM; b < s->alta; b += CUBUS)
        {
            per (a = ZEPHYRUM; a < s->lata; a += CUBUS)
            {
                f32 medius = m->extra(m->contextus,
                    stereometria_vector(
                        s->origo.x + ((f32)a + 3.5f) * s->gradus,
                        s->origo.y + ((f32)b + 3.5f) * s->gradus,
                        s->origo.z + ((f32)c + 3.5f) * s->gradus));
                b32 longe = medius > tuta || medius < -tuta;

                per (k = c; k < c + CUBUS && k < s->longa; k++)
                {
                    per (j = b; j < b + CUBUS && j < s->alta; j++)
                    {
                        f32* linea = &s->valores[(k * s->alta + j)
                            * s->lata];

                        per (i = a; i < a + CUBUS && i < s->lata; i++)
                        {
                            linea[i] = longe ? medius
                                : m->extra(m->contextus,
                                    solidum_locus(s, i, j, k));
                        }
                    }
                }
            }
        }
    }
}

/* quadratum craticulae: triangula duo se sequentia latere communi
 * iuncta. Diagonalis ea eligitur cuius triangula normales verticum
 * melius sequuntur: secus iuxta fracturam obliquam triangula alternatim
 * lucent et nigrescunt (pictrix umbram planam facit) */
interior vacuum
_diagonales_eligere (
             StereometriaVector* anguli,
                            i32* vertex,
    constans StereometriaVector* normales,
                            i32  angulorum)
{
    i32 k;

    per (k = ZEPHYRUM; k + V < angulorum; k += VI)
    {
        i32 a;
        i32 b;

        per (a = ZEPHYRUM; a < IX; a++)
        {
            /* latus a (i, i + I) prioris = latus b alterius inversum */
            i32 i = a / III;
            i32 j = a % III;

            si (   vertex[k + (i + I) % III] == vertex[k + III + j]
                && vertex[k + i] == vertex[k + III + (j + I) % III])
            {
                                    i32 q[IV];
                                    i32 v[IV];
                     StereometriaVector p[IV];
                                    f32 bonitas[II];
                hic_manens constans i32 FORMAE[II][VI] = {
                    { 0u, 1u, 2u, 3u, 2u, 1u },
                    { 0u, 1u, 3u, 3u, 2u, 0u }
                };

                /* q: apex prior, latus commune, apex alter */
                q[ZEPHYRUM]  = k + (i + II) % III;
                q[I]         = k + i;
                q[II]        = k + (i + I) % III;
                q[III]       = k + III + (j + II) % III;
                per (b = ZEPHYRUM; b < IV; b++)
                {
                    v[b] = vertex[q[b]];
                    p[b] = anguli[q[b]];
                }
                per (b = ZEPHYRUM; b < II; b++)
                {
                    i32 t;

                    bonitas[b] = 2.0f;
                    per (t = ZEPHYRUM; t < VI; t += III)
                    {
                              constans i32* f = &FORMAE[b][t];
                        StereometriaVector  n = stereometria_crux(
                            stereometria_subtrahere(p[f[I]],
                                p[f[ZEPHYRUM]]),
                            stereometria_subtrahere(p[f[II]],
                                p[f[ZEPHYRUM]]));
                        f32 l = stereometria_longitudo(n);
                        f32 s = stereometria_productum(n,
                            stereometria_addere(stereometria_addere(
                                normales[v[f[ZEPHYRUM]]],
                                normales[v[f[I]]]),
                                normales[v[f[II]]]));

                        bonitas[b] = _minor(bonitas[b], l > 0.000001f
                            ? s / (3.0f * l) : -2.0f);
                    }
                }
                si (bonitas[I] > bonitas[ZEPHYRUM] + 0.01f)
                {
                    per (b = ZEPHYRUM; b < VI; b++)
                    {
                        anguli[k + b] = p[FORMAE[I][b]];
                        vertex[k + b] = v[FORMAE[I][b]];
                    }
                }
                frange;
            }
        }
    }
}

interior i32
_dispersio (
    constans StereometriaVector* p)
{
    i32 o[III];

    memcpy(&o[ZEPHYRUM], &p->x, magnitudo(i32));
    memcpy(&o[I], &p->y, magnitudo(i32));
    memcpy(&o[II], &p->z, magnitudo(i32));
    redde (o[ZEPHYRUM] * 73856093u) ^ (o[I] * 19349663u)
        ^ (o[II] * 83492791u) ^ (o[ZEPHYRUM] >> XV) ^ (o[II] >> XIII);
}

/* lineae fracturarum craticulam oblique secant et serratae fiunt:
 * vertices corporis (saxa non) ad medium vicinorum paulatim eunt */
interior b32
_lineas_lenire (
    constans GranitumMoles* m,
          constans Solidum* solidum,
        StereometriaVector* anguli,
                       i32  triangula,
                   Piscina* labor)
{
                   i32  angulorum  = triangula * III;
                   i32  alvei      = I;
                   i32  verticum   = ZEPHYRUM;
                   i32* capita;
                   i32* proximi;
                   i32* vertex;      /* per angulum */
                   i32* numeri;
                   b32* mobiles;
    StereometriaVector* loci;
    StereometriaVector* primi;
    StereometriaVector* summae;
                   f32* partes;      /* pars motus quae manet */
                   f32  maximum = LENITATIS_MAXIMUM * solidum->gradus;
                   i32  k;
                   i32  a;
                   i32  gyrus;

    dum (alvei < angulorum)
    {
        alvei *= II;
    }
    capita   = (i32*)piscina_allocare(labor, (memoriae_index)alvei
        * magnitudo(i32));
    proximi  = (i32*)piscina_allocare(labor, (memoriae_index)angulorum
        * magnitudo(i32));
    vertex   = (i32*)piscina_allocare(labor, (memoriae_index)angulorum
        * magnitudo(i32));
    si (!capita || !proximi || !vertex)
    {
        redde FALSUM;
    }
    memset(capita, 0xFF, (memoriae_index)alvei * magnitudo(i32));
    per (k = ZEPHYRUM; k < angulorum; k++)
    {
        i32 locus = _dispersio(&anguli[k]) & (alvei - I);
        i32 t;

        per (t = capita[locus]; t != 0xFFFFFFFFu; t = proximi[t])
        {
            si (memcmp(&anguli[t], &anguli[k],
                    magnitudo(StereometriaVector)) == ZEPHYRUM)
            {
                frange;
            }
        }
        si (t != 0xFFFFFFFFu)
        {
            vertex[k] = vertex[t];
            perge;
        }
        vertex[k]      = verticum++;
        proximi[k]     = capita[locus];
        capita[locus]  = k;
    }
    numeri   = (i32*)piscina_allocare(labor, (memoriae_index)verticum
        * magnitudo(i32));
    mobiles  = (b32*)piscina_allocare(labor, (memoriae_index)verticum
        * magnitudo(b32));
    loci     = (StereometriaVector*)piscina_allocare(labor,
        (memoriae_index)verticum * magnitudo(StereometriaVector));
    primi    = (StereometriaVector*)piscina_allocare(labor,
        (memoriae_index)verticum * magnitudo(StereometriaVector));
    summae   = (StereometriaVector*)piscina_allocare(labor,
        (memoriae_index)verticum * magnitudo(StereometriaVector));
    partes   = (f32*)piscina_allocare(labor, (memoriae_index)verticum
        * magnitudo(f32));
    si (!numeri || !mobiles || !loci || !primi || !summae || !partes)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < angulorum; k++)
    {
        loci[vertex[k]] = anguli[k];
    }
    memcpy(primi, loci, (memoriae_index)verticum
        * magnitudo(StereometriaVector));
    per (k = ZEPHYRUM; k < verticum; k++)
    {
        f32 d = m->extra(m->contextus, loci[k]);

        /* fundus manet: elatus supra solum penderet */
        mobiles[k] = loci[k].y > 4.0f * solidum->gradus
            && d < 1.2f * solidum->gradus
            && d > -1.2f * solidum->gradus;
    }
    per (gyrus = ZEPHYRUM; gyrus < LENITATIS_GYRI; gyrus++)
    {
        memset(numeri, ZEPHYRUM, (memoriae_index)verticum
            * magnitudo(i32));
        memset(summae, ZEPHYRUM, (memoriae_index)verticum
            * magnitudo(StereometriaVector));
        per (k = ZEPHYRUM; k < angulorum; k++)
        {
            i32 v = vertex[k];
            i32 w = vertex[k % III == II ? k - II : k + I];

            summae[v] = stereometria_addere(summae[v], loci[w]);
            summae[w] = stereometria_addere(summae[w], loci[v]);
            numeri[v]++;
            numeri[w]++;
        }
        per (k = ZEPHYRUM; k < verticum; k++)
        {
            StereometriaVector d;

            si (!mobiles[k] || !numeri[k])
            {
                perge;
            }
            d    = stereometria_subtrahere(stereometria_scalare(
                stereometria_addere(stereometria_scalare(summae[k], 1.0f
                    / (f32)numeri[k]), loci[k]), 0.5f), primi[k]);
            d.x      = _maior(-maximum, d.x < maximum ? d.x : maximum);
            d.y      = _maior(-maximum, d.y < maximum ? d.y : maximum);
            d.z      = _maior(-maximum, d.z < maximum ? d.z : maximum);
            loci[k]  = stereometria_addere(primi[k], d);
        }
    }
    /* triangulum quod collabitur aut invertitur rimam faceret: vertices
     * eius ad loca prima redeunt, vicini gradatim cum eis (vertex solus
     * resiliens spina esset). summae: loca lenita */
    memcpy(summae, loci, (memoriae_index)verticum
        * magnitudo(StereometriaVector));
    per (k = ZEPHYRUM; k < verticum; k++)
    {
        partes[k] = 1.0f;
    }
    per (gyrus = ZEPHYRUM; gyrus < REDITUS_GYRI; gyrus++)
    {
        b32 redit = FALSUM;

        per (k = ZEPHYRUM; k < angulorum; k += III)
        {
            StereometriaVector prior = stereometria_crux(
                stereometria_subtrahere(anguli[k + I], anguli[k]),
                stereometria_subtrahere(anguli[k + II], anguli[k]));
            StereometriaVector novus = stereometria_crux(
                stereometria_subtrahere(loci[vertex[k + I]],
                    loci[vertex[k]]),
                stereometria_subtrahere(loci[vertex[k + II]],
                    loci[vertex[k]]));

            si (stereometria_productum(prior, novus)
                > 0.04f * stereometria_productum(prior, prior))
            {
                perge;
            }
            per (a = k; a < k + III; a++)
            {
                partes[vertex[a]] *= 0.5f;
            }
            redit = VERUM;
        }
        si (!redit)
        {
            frange;
        }
        per (a = ZEPHYRUM; a < REDITUS_VICINI; a++)
        {
            per (k = ZEPHYRUM; k < angulorum; k++)
            {
                i32 v = vertex[k];
                i32 w = vertex[k % III == II ? k - II : k + I];

                si (partes[v] > partes[w] + REDITUS_GRADUS)
                {
                    partes[v] = partes[w] + REDITUS_GRADUS;
                }
                alioquin si (partes[w] > partes[v] + REDITUS_GRADUS)
                {
                    partes[w] = partes[v] + REDITUS_GRADUS;
                }
            }
        }
        per (k = ZEPHYRUM; k < verticum; k++)
        {
            loci[k] = stereometria_addere(primi[k],
                stereometria_scalare(
                stereometria_subtrahere(summae[k], primi[k]),
                partes[k]));
        }
    }
    per (a = ZEPHYRUM; a < angulorum; a++)
    {
        anguli[a] = loci[vertex[a]];
    }
    /* normales verticum (summae iterum adhibentur) */
    memset(summae, ZEPHYRUM, (memoriae_index)verticum
        * magnitudo(StereometriaVector));
    per (k = ZEPHYRUM; k < angulorum; k += III)
    {
        StereometriaVector n = stereometria_crux(
            stereometria_subtrahere(anguli[k + I], anguli[k]),
            stereometria_subtrahere(anguli[k + II], anguli[k]));

        per (a = k; a < k + III; a++)
        {
            summae[vertex[a]] = stereometria_addere(summae[vertex[a]],
                n);
        }
    }
    per (k = ZEPHYRUM; k < verticum; k++)
    {
        si (stereometria_longitudo(summae[k]) > 0.000001f)
        {
            summae[k] = stereometria_normalizare(summae[k]);
        }
    }
    _diagonales_eligere(anguli, vertex, summae, angulorum);
    redde VERUM;
}

b32
granitum_molem_struere (
    constans GranitumMoles* m,
            StatuaStructor* structor)
{
               Piscina* labor;
               Solidum* solidum;
    StereometriaVector* anguli;
                   i32  triangula;
                   s32  materia = -I;
                   b32  bene;

    si (!m || !structor || !m->valores || !m->extra)
    {
        redde FALSUM;
    }
    labor = piscina_generare_dynamicum("granitum_moles",
        PISCINA_LABORIS);
    si (!labor)
    {
        redde FALSUM;
    }
    solidum  = _craticulam_creare(m, labor);
    bene     = solidum != NIHIL;
    si (bene)
    {
        _implere(m, solidum);
        si (m->saxa)
        {
            m->saxa(m->contextus, solidum);
        }
        (vacuum)solidum_purgare(solidum, 0.0f);
        bene = solidum_reticulum_acutum(solidum, labor, 1.0f
            - m->lenitas,
                &anguli,
                &triangula)
            && triangula > ZEPHYRUM;
    }
    si (bene && m->lenitas > 0.0f)
    {
        bene = _lineas_lenire(m, solidum, anguli, triangula, labor);
    }
    si (bene)
    {
        materia = m->vestis && m->texturae
            ? _materiam_paratam(m, structor)
            : m->vestis ? granitum_moles_materia(m->valores,
                m->semen, structor, labor)
            : statua_structor_materia(structor, CANUS, CANUS, CANUS,
                FALSUM);
        bene = materia >= ZEPHYRUM;
    }
    si (bene)
    {
        granitum_moles_pingere(solidum, anguli, triangula, materia,
            m->vestis ? _maior(1.0f, m->expositio) : 0.0f,
            -INFRA_CELLAE * solidum->gradus, m->semen,
            m->lenitas > 0.0f, structor);
    }
    piscina_destruere(labor);
    redde bene;
}
