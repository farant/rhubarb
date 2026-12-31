/* heros_vulpes.c - vulpes circumforanea (heros.h)
 *
 * Mensurae ex tabulis Franisci (frons, obliquus, latus, tergum):
 * unitas una = CC pixela tabulae, pedes in y 0, aures ad 3.62.
 * Exemplar emptum non adhibetur.
 *
 * Pictores colorem ex loco aut ex texello eligunt (incola_fabrica.h);
 * pars quaeque genus picturae suum habet. */

#include "heros_vulpes.h"
#include "heros.h"
#include "incola_fabrica.h"
#include <math.h>
#include <string.h>

#define GRADUS       (STEREOMETRIA_PI / 180.0f)
#define TESSELLA     XIV       /* texella tessellae tunicae */
#define ULTRA        20.0f     /* centrum ultra pannum: facies interior */
#define VIAE_MAXIMAE XII

nomen enumeratio {
    P_CALVA = ZEPHYRUM, P_ROSTRUM, P_IUBA, P_NASUS, P_OCULUS, P_AURIS,
    P_AURIS_INTUS, P_PILUS_NIGER, P_UNGUIS, P_CAUDA,
    P_TUNICA, P_TUNICA_INTUS, P_CAMISIA, P_BRACAE, P_LIMBUS,
    P_FOCALE, P_PILLEUS, P_PILLEI_ALA, P_AES, P_BULLA, P_LORUM,
    P_LIGNUM, P_LIGNUM_OBSCURUM, P_BACULUM, P_FUNIS, P_FERRUM, P_SACCUS,
    P_CUCURBITA, P_CUCURBITA_VIRIDIS, P_POMUM, P_ALLIUM, P_RETE,
    P_ORICHALCUM
} Pictura;

nomen structura {
    f32 y;
    f32 rx;
    f32 radius_z;
    f32 z;
} Linea;

interior StereometriaVector
_v (
    f32 x,
    f32 y,
    f32 z)
{
    redde stereometria_vector(x, y, z);
}

interior f32
_modulus (
    f32 x)
{
    redde x < 0.0f ? -x : x;
}


/* ==================================================
 * Pictores
 * ================================================== */

interior i32
_sors (
    s32 x,
    s32 y,
    i32 semen)
{
    i32 h = (i32)x * 374761393u + (i32)y * 668265263u + semen
        * 2246822519u;

    h = (h ^ (h >> XIII)) * 1274126177u;
    redde (h ^ (h >> XVI)) & CCLV;
}

interior vacuum
_tingere (
     i8* rgb,
    f32  r,
    f32  g,
    f32  b,
    f32  lux)
{
    f32 c[III];
    i32 k;

    c[ZEPHYRUM]  = r;
    c[I]         = g;
    c[II]        = b;
    per (k = ZEPHYRUM; k < III; k++)
    {
        f32 valor = c[k] * lux;

        rgb[k] = (i8)(valor > 255.0f ? 255.0f : valor);
    }
}

/* fila pilorum, secundum y longa */
interior f32
_pili (
    s32 x,
    s32 y,
    i32 semen)
{
    s32 m = (s32)(_sors(x, III, semen) % V);
    i32 k = _sors(x, (y + 1024 + m) / IV, semen + I);

    redde k < LXX ? 0.82f : k < CXC ? 1.0f : 1.16f;
}

interior f32
_granum (
    s32 x,
    s32 y,
    i32 semen)
{
    redde 0.95f + 0.10f * (f32)_sors(x, y, semen) / 255.0f;
}

interior vacuum
_rufum (
     i8* rgb,
    f32  lux)
{
    _tingere(rgb, 206.0f, 92.0f, 38.0f, lux);
}

interior vacuum
_album (
     i8* rgb,
    f32  lux)
{
    _tingere(rgb, 236.0f, 228.0f, 212.0f, 1.0f + (lux - 1.0f) * 0.5f);
}

/* LARVA: frons, tempora, occiput rufa; rostri latera, genae, gula
 * alba; dorsum rostri rufum */
interior b32
_alba_facies (
    StereometriaVector q,
                   f32 tremor)
{
    f32 a = _modulus(q.x);
    f32 limen;

    si (q.z < -0.16f + tremor)
    {
        redde FALSUM;
    }
    si (q.z < -0.04f + tremor)
    {
        redde q.y < 2.60f + tremor;
    }
    si (q.z > 0.47f)
    {
        /* rostrum: dorsum rufum ad nasum angustatur */
        redde a > 0.095f - (q.z - 0.47f) * 0.34f + tremor * 0.3f
            || q.y < 2.80f;
    }
    /* gena: ab angulo oculi infra ad aurem paulum descendit */
    limen = 2.845f - (a > 0.13f ? (a - 0.13f) * 0.22f : 0.0f);
    redde q.y < limen + tremor && (a > 0.09f || q.y < 2.80f);
}

interior vacuum
_faciem_pingere (
                       i32  genus,
    constans IncolaTexellum* t,
                        i8* rgb)
{
    StereometriaVector q       = t->locus;
                   f32 tremor  = ((f32)_sors(t->x, t->y / III, XVII)
                       / 255.0f - 0.5f) * 0.05f;
                   f32 lux = _pili(t->x, t->y, V);

    si (genus == P_ROSTRUM)
    {
        lux = 1.0f + (lux - 1.0f) * 0.5f;
        si (q.z > 0.40f)
        {
            /* risus lenis: linea brevis et recta */
            f32 os = 2.712f;

            si (q.y < os && q.y > os - 0.022f
                && q.z > 0.53f)
            {
                _tingere(rgb, 104.0f, 70.0f, 58.0f, 1.0f);
                redde;
            }
            si (q.y < os - 0.024f)
            {
                lux *= 0.90f;
            }
            /* sulcus a naso ad os */
            si (_modulus(q.x) < 0.012f && q.y < 2.78f && q.y > os)
            {
                _tingere(rgb, 96.0f, 74.0f, 66.0f, 1.0f);
                redde;
            }
        }
    }
    alioquin
    {
        /* orbita oculi obscurior */
        f32 dx = _modulus(q.x) - 0.205f;
        f32 dy = q.y - 2.885f;

        si (q.z > 0.2f && dx * dx * 0.75f + dy * dy < 0.0078f)
        {
            _tingere(rgb, 132.0f, 54.0f, 26.0f, lux);
            redde;
        }
        /* supercilium pallidum */
        si (   q.z > 0.2f && dx * dx * 0.5f + (dy - 0.10f) * (dy
            - 0.10f) * 2.2f < 0.0042f)
        {
            _tingere(rgb, 226.0f, 136.0f, 74.0f, lux);
            redde;
        }
        si (q.y > 3.02f && q.z > 0.1f)
        {
            lux *= 0.94f;
        }
    }
    si (_alba_facies(q, tremor))
    {
        _album(rgb, q.y < 2.58f ? lux * 0.88f : lux);
        redde;
    }
    _rufum(rgb, lux);
}

interior vacuum
_oculum (
    constans IncolaTexellum* t,
                        i8* rgb)
{
    s32 x = t->x;
    s32 y = t->y - t->altitudo / II;
    s32 d = x * x + y * y;

    si ((x == -I || x == ZEPHYRUM) && (y == -II || y == -I))
    {
        _tingere(rgb, 252.0f, 248.0f, 240.0f, 1.0f);
        redde;
    }
    si (d <= V)
    {
        _tingere(rgb, 14.0f, 10.0f, 10.0f, 1.0f);
        redde;
    }
    si (d <= XVI)
    {
        _tingere(rgb, 150.0f, 82.0f, 30.0f, y > ZEPHYRUM ? 1.25f
            : 0.80f);
        redde;
    }
    _tingere(rgb, 26.0f, 16.0f, 14.0f, 1.0f);
}

/* tela tessellata: fasciae obscurae per viride, fila flava */
interior vacuum
_tessellare (
     i8* rgb,
    s32  x,
    s32  y,
    f32  lux)
{
    i32 a      = (i32)(x + 4096) % TESSELLA;
    i32 b      = (i32)(y + 4096) % TESSELLA;
    b32 i      = a < VII;
    b32 j      = b < VII;
    b32 filum  = a == X || b == X;

    lux *= _granum(x, y, V) * ((i32)(x + y + 8192) % II ? 1.04f
        : 0.96f);
    si (i && j)
    {
        _tingere(rgb, 24.0f, 42.0f, 30.0f, lux);
    }
    alioquin si (i || j)
    {
        _tingere(rgb, 58.0f, 86.0f, 42.0f, lux);
    }
    alioquin
    {
        _tingere(rgb, 112.0f, 138.0f, 58.0f, lux);
    }
    si (filum)
    {
        _tingere(rgb, 158.0f, 160.0f, 72.0f, i || j ? lux * 0.78f
            : lux);
    }
}

interior vacuum
_vestem_pingere (
                       i32  genus,
    constans IncolaTexellum* t,
                        i8* rgb)
{
    s32 x    = t->x;
    s32 y    = t->y;
    f32 lux  = 1.0f;

    commutatio (genus)
    {
        casus P_TUNICA:
            si (y >= t->altitudo - II)
            {
                /* limbus sutus */
                lux = y == t->altitudo - II ? 0.72f : 1.12f;
            }
            _tessellare(rgb, x, y, lux);
            redde;
        casus P_PILLEUS:
        casus P_PILLEI_ALA:
            /* viridior, tessellis tenuibus */
            lux = _granum(x, y, XI);
            si (genus == P_PILLEI_ALA && y >= t->altitudo - II)
            {
                lux *= 0.70f;
            }
            si ((i32)(x + 4096) % XII < II || (i32)(y + 4096) % XII
                < II)
            {
                _tingere(rgb, 126.0f, 138.0f, 58.0f, lux);
            }
            alioquin si (   (i32)(x + 4096) % XII < VII
                         && (i32)(y + 4096) % XII < VII)
            {
                _tingere(rgb, 58.0f, 80.0f, 38.0f, lux);
            }
            alioquin
            {
                _tingere(rgb, 78.0f, 102.0f, 46.0f, lux);
            }
            redde;
        casus P_CAMISIA:
            lux = _granum(x, y, VII);
            si (x >= -I && x <= I)
            {
                /* plagula cum globulis */
                lux *= x == ZEPHYRUM && (i32)(y + 4096) % X < II
                    ? 0.45f : 1.08f;
            }
            alioquin si (   (i32)(x + 4096) % V == ZEPHYRUM
                         || (i32)(y + 4096) % V == ZEPHYRUM)
            {
                lux *= 0.72f;
            }
            _tingere(rgb, 212.0f, 134.0f, 34.0f, lux);
            redde;
        casus P_BRACAE:
            /* costae verticales, sutura in latere */
            lux = ((i32)(x + 4096) % III == ZEPHYRUM ? 0.80f : 1.0f)
                * _granum(x, y, XIII);
            si (_sors(x / II, y / VII, XXIII) < XVI)
            {
                lux *= 1.25f;
            }
            _tingere(rgb, 48.0f, 54.0f, 42.0f, lux);
            redde;
        casus P_LIMBUS:
            lux = _granum(x, y, XIX) * ((i32)(x + y + 4096) % IV < II
                ? 0.92f : 1.04f);
            _tingere(rgb, 138.0f, 126.0f, 106.0f, lux);
            redde;
        casus P_FOCALE:
        {
            /* flores sparsi: petala rubra, folia viridia */
            s32 cx   = (s32)((i32)(x + 4096) / VII);
            s32 cy   = (s32)((i32)(y + 4096) / VII);
            s32 dx   = (s32)((i32)(x + 4096) % VII) - (s32)III
                - (s32)(_sors(cx, cy, III) % III) + I;
            s32 dy   = (s32)((i32)(y + 4096) % VII) - (s32)III
                - (s32)(_sors(cx, cy, IV) % III) + I;
            s32 d    = dx * dx + dy * dy;
            i32 k    = _sors(cx, cy, XXIX);

            lux = _granum(x, y, XXIX);
            si (k < CLXX && d <= II)
            {
                _tingere(rgb, d ? 200.0f : 236.0f, d ? 66.0f : 180.0f,
                    d ? 44.0f : 70.0f, lux);
                redde;
            }
            si (k < CCX && d >= IV && d <= VI && dx > ZEPHYRUM)
            {
                _tingere(rgb, 92.0f, 122.0f, 62.0f, lux);
                redde;
            }
            _tingere(rgb, 232.0f, 214.0f, 160.0f, lux);
            redde;
        }
        ordinarius:   /* P_TUNICA_INTUS */
            _tingere(rgb, 40.0f, 50.0f, 34.0f, _granum(x, y, III));
            redde;
    }
}

interior vacuum
_rem_pingere (
                       i32  genus,
    constans IncolaTexellum* t,
                        i8* rgb)
{
    s32 x    = t->x;
    s32 y    = t->y;
    f32 lux  = _granum(x, y, genus);

    commutatio (genus)
    {
        casus P_LIGNUM:
        casus P_LIGNUM_OBSCURUM:
            /* venae secundum latus longius */
            lux *= t->latitudo > t->altitudo ? 0.84f + 0.24f
                * (f32)_sors(x / IX, y, XXXI) / 255.0f : 0.84f + 0.24f
                * (f32)_sors(x, y / IX, XXXI) / 255.0f;
            si (genus == P_LIGNUM_OBSCURUM)
            {
                si ((i32)(x + 4096) % XI == ZEPHYRUM)
                {
                    lux *= 0.55f;
                }
                _tingere(rgb, 104.0f, 68.0f, 40.0f, lux);
                redde;
            }
            _tingere(rgb, 136.0f, 90.0f, 54.0f, lux);
            redde;
        casus P_BACULUM:
            lux *= 0.80f + 0.36f * (f32)_sors(x, y / VI, XXXVII)
                / 255.0f;
            si (_sors(x / III, y / IV, XLI) < XXII)
            {
                lux *= 0.55f;
            }
            _tingere(rgb, 116.0f, 80.0f, 54.0f, lux);
            redde;
        casus P_FUNIS:
            lux *= (i32)(x + y + 4096) % IV < II ? 1.08f : 0.68f;
            _tingere(rgb, 150.0f, 120.0f, 82.0f, lux);
            redde;
        casus P_FERRUM:
            lux *= y < t->altitudo / III ? 1.2f : 0.92f;
            _tingere(rgb, 138.0f, 140.0f, 142.0f, lux);
            redde;
        casus P_ORICHALCUM:
            lux *= y < t->altitudo / III ? 1.18f : 0.88f;
            _tingere(rgb, 184.0f, 140.0f, 64.0f, lux);
            redde;
        casus P_AES:
        {
            /* bulla caelata */
            s32 r = t->altitudo / II;
            s32 v = y - r;
            s32 d = x * x + v * v;

            lux = d > XIV ? 0.66f : _sors(x, y, XLIII) < XC ? 0.90f
                : 1.10f;
            _tingere(rgb, 206.0f, 158.0f, 62.0f, lux);
            redde;
        }
        casus P_BULLA:
        {
            s32 v = y - t->altitudo / II;

            lux = (x == I || x == -I) && v == ZEPHYRUM ? 0.40f : v
                < ZEPHYRUM ? 1.20f : 0.92f;
            _tingere(rgb, 128.0f, 78.0f, 44.0f, lux);
            redde;
        }
        casus P_LORUM:
            _tingere(rgb, 156.0f, 138.0f, 106.0f, lux);
            redde;
        casus P_SACCUS:
        {
            /* linteum plicatum, pannus viridis insutus */
            StereometriaVector q = t->locus;
                           f32 dz = q.z + 0.60f;
                           f32 dy = q.y - 1.38f;
                           f32 a  = dz * 0.92f + dy * 0.38f;
                           f32 b  = dy * 0.92f - dz * 0.38f;

            si (   q.x > 0.55f && _modulus(a) < 0.085f
                && _modulus(b) < 0.095f)
            {
                b32 margo = _modulus(a) > 0.066f || _modulus(b)
                    > 0.076f;

                _tingere(rgb, 96.0f, 122.0f, 74.0f, margo ? 0.70f
                    : lux);
                redde;
            }
            si (q.y > 1.55f)
            {
                lux *= (i32)(x + 4096) % V < II ? 0.78f : 1.02f;
            }
            _tingere(rgb, 176.0f, 160.0f, 132.0f, lux);
            redde;
        }
        casus P_CUCURBITA:
            lux *= (i32)(x + 4096) % VI == ZEPHYRUM ? 0.74f : 1.0f;
            _tingere(rgb, 226.0f, 150.0f, 40.0f, lux);
            redde;
        casus P_CUCURBITA_VIRIDIS:
            lux *= (i32)(x + 4096) % VI == ZEPHYRUM ? 0.84f : 1.0f;
            _tingere(rgb, 148.0f, 158.0f, 92.0f, lux);
            redde;
        casus P_POMUM:
            _tingere(rgb, 178.0f, 52.0f, 38.0f, y < II ? lux * 0.6f
                : lux);
            redde;
        casus P_ALLIUM:
            lux *= (i32)(x + 4096) % IV == ZEPHYRUM ? 0.80f : 1.0f;
            _tingere(rgb, 206.0f, 182.0f, 148.0f, lux);
            redde;
        ordinarius:   /* P_RETE: fila obliqua super holera */
        {
            i32 a = (i32)(x + y + 8192) % VII;
            i32 b = (i32)(x - y + 8192) % VII;
            i32 k = _sors(x / V, y / V, XLVII);

            si (a == ZEPHYRUM || b == ZEPHYRUM)
            {
                _tingere(rgb, 138.0f, 118.0f, 74.0f, lux);
                redde;
            }
            si (k < XXXII)
            {
                _tingere(rgb, 214.0f, 138.0f, 44.0f, lux * 0.9f);
                redde;
            }
            si (k < LII)
            {
                _tingere(rgb, 176.0f, 56.0f, 40.0f, lux * 0.9f);
                redde;
            }
            _tingere(rgb, 62.0f, 86.0f, 42.0f, lux * (0.75f + 0.45f
                * (f32)_sors(x / II, y / II, LIII) / 255.0f));
            redde;
        }
    }
}

interior vacuum
_pingere (
             constans vacuum* ctx,
                         i32  genus,
     constans IncolaTexellum* t,
                          i8* rgb)
{
    f32 lux = _pili(t->x, t->y, genus);

    (vacuum)ctx;
    commutatio (genus)
    {
        casus P_CALVA:
        casus P_ROSTRUM:
        casus P_IUBA:
            _faciem_pingere(genus, t, rgb);
            redde;
        casus P_NASUS:
            _tingere(rgb, 24.0f, 20.0f, 22.0f, t->y < t->altitudo / III
                && t->x < I && t->x > -IV ? 2.6f : 1.0f);
            redde;
        casus P_OCULUS:
            _oculum(t, rgb);
            redde;
        casus P_AURIS:
        casus P_PILUS_NIGER:
            _tingere(rgb, 36.0f, 33.0f, 37.0f, lux);
            redde;
        casus P_AURIS_INTUS:
            _tingere(rgb, 142.0f, 130.0f, 126.0f, lux);
            redde;
        casus P_UNGUIS:
            _tingere(rgb, 178.0f, 162.0f, 138.0f, 1.0f);
            redde;
        casus P_CAUDA:
        {
            f32 limen = 0.86f + ((f32)_sors(t->x / II, ZEPHYRUM, LXI)
                / 255.0f - 0.5f) * 0.12f;

            si (t->locus.y < limen)
            {
                _album(rgb, lux);
                redde;
            }
            _rufum(rgb, lux);
            redde;
        }
        casus P_TUNICA:
        casus P_TUNICA_INTUS:
        casus P_CAMISIA:
        casus P_BRACAE:
        casus P_LIMBUS:
        casus P_FOCALE:
        casus P_PILLEUS:
        casus P_PILLEI_ALA:
            _vestem_pingere(genus, t, rgb);
            redde;
        ordinarius:
            _rem_pingere(genus, t, rgb);
            redde;
    }
}


/* ==================================================
 * Formae
 * ================================================== */

interior IncolaAnulus
_anulus (
    f32 x,
    f32 y,
    f32 z,
    f32 rx,
    f32 radius_z)
{
    IncolaAnulus a;

    a.centrum  = _v(x, y, z);
    a.u        = _v(rx, 0.0f, 0.0f);
    a.v        = _v(0.0f, 0.0f, radius_z);
    a.dentes   = 0.0f;
    redde a;
}

/* anuli horizontales a lineis, totus ambitus */
interior vacuum
_lineas (
     IncolaFabrica* f,
               s32  articulus,
               i32  genus,
               f32  x,
    constans Linea* l,
               i32  numerus,
               i32  latera,
               f32  dentes,
       IncolaRegio* regio)
{
    IncolaAnulus a[INCOLA_ORDINES_MAXIMI];
             i32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        a[k] = _anulus(x, l[k].y, l[k].z, l[k].rx, l[k].radius_z);
        si (k && k + I < numerus)
        {
            a[k].dentes = dentes;
        }
    }
    incola_fabrica_anulos(f, articulus, genus, a, numerus, latera,
        -180.0f, 180.0f, regio);
}

/* tubus per puncta; radii singulorum */
interior vacuum
_tubum (
                   IncolaFabrica* f,
                             s32  articulus,
                             i32  genus,
     constans StereometriaVector* via,
                    constans f32* radii,
                             i32  numerus,
                             i32  latera,
                     IncolaRegio* regio)
{
    IncolaAnulus a[INCOLA_ORDINES_MAXIMI];
             i32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        StereometriaVector t = stereometria_normalizare(
            stereometria_subtrahere(via[k + I < numerus ? k + I : k],
                via[k ? k - I : k]));
        StereometriaVector u = stereometria_normalizare(
            stereometria_crux(t, _modulus(t.z) > 0.9f ? _v(0.0f, 1.0f,
                0.0f) : _v(0.0f, 0.0f, 1.0f)));

        a[k].centrum  = via[k];
        a[k].u        = stereometria_scalare(u, radii[k]);
        a[k].v        = stereometria_scalare(stereometria_crux(t, u),
            radii[k]);
        a[k].dentes   = 0.0f;
    }
    incola_fabrica_anulos(f, articulus, genus, a, numerus, latera,
        -180.0f, 180.0f, regio);
}

interior vacuum
_globum (
      IncolaFabrica* f,
                s32  articulus,
                i32  genus,
                f32  x,
                f32  y,
                f32  z,
                f32  rx,
                f32  ry,
                f32  rz,
                i32  latera,
        IncolaRegio* regio)
{
    incola_fabrica_globum(f, articulus, genus, _v(x, y, z), _v(rx, 0.0f,
        0.0f), _v(0.0f, ry, 0.0f), _v(0.0f, 0.0f, rz), latera, regio);
}

interior vacuum
_capsam (
    IncolaFabrica* f,
              s32  articulus,
              i32  genus,
              f32  x,
              f32  y,
              f32  z,
              f32  dx,
              f32  dy,
              f32  dz)
{
    incola_fabrica_capsam(f, articulus, genus, genus, _v(x, y, z),
        _v(dx, 0.0f, 0.0f), _v(0.0f, dy, 0.0f), _v(0.0f, 0.0f, dz));
}

/* discus parvus in superficie, normali @n */
interior vacuum
_bullam (
         IncolaFabrica* f,
                   s32  articulus,
                   i32  genus,
    StereometriaVector  centrum,
    StereometriaVector  n,
                   f32  radius,
           IncolaRegio* regio)
{
    StereometriaVector w = stereometria_normalizare(n);
    StereometriaVector u = stereometria_normalizare(stereometria_crux(
        _v(0.0f, 1.0f, 0.0f), w));
    StereometriaVector v = stereometria_crux(w, u);
       IncolaCancellus c;
                   i32 o;
                   i32 k;

    /* facies plana cum margine: ordines a summo ad imum, columnae
     * trans; angulus rotundatur */
    c.ordines   = V;
    c.columnae  = VII;
    per (o = ZEPHYRUM; o < V; o++)
    {
        f32 h = 1.0f - (f32)o * 0.5f;
        f32 l = (f32)sqrt((f64)(1.0f - h * h * 0.93f));

        c.centra[o] = stereometria_subtrahere(centrum,
            stereometria_scalare(w, radius));
        per (k = ZEPHYRUM; k < VII; k++)
        {
            f32 m = k == ZEPHYRUM ? -1.0f : k == VI ? 1.0f
                : ((f32)k - 3.0f) * 0.5f;
            b32 margo = k == ZEPHYRUM || k == VI;
            f32 e = margo ? -0.45f : _modulus(m) > 0.9f || o
                == ZEPHYRUM || o == IV ? 0.18f : 0.34f;

            c.puncta[o][k] = stereometria_addere(centrum,
                stereometria_addere(stereometria_addere(
                    stereometria_scalare(u, m * l * radius),
                    stereometria_scalare(v, h * radius)),
                    stereometria_scalare(w, e * radius)));
        }
    }
    incola_fabrica_cancellum(f, articulus, genus, &c, regio);
}

nomen structura {
    f32 y;
    f32 rx;
    f32 radius_z;
    f32 z;
    f32 ab;       /* gradus: 0 frons, 90 latus sinistrum */
    f32 ad;
} Plaga;

/* PANNUS: superficies exterior, interior, et margines omnes. Ordines
 * inter angulos suos currunt, ergo ora libere secantur */
interior vacuum
_pannum (
     IncolaFabrica* f,
               s32  articulus,
               i32  genus,
               i32  genus_intus,
    constans Plaga* p,
               i32  numerus,
               i32  latera,
               f32  crassitudo,
               b32  speculum)
{
       IncolaCancellus extra;
       IncolaCancellus intus;
       IncolaCancellus ora;
    StereometriaVector medium;
                   f32 g;
                   i32 o;
                   i32 k;
                   i32 l;

    extra.ordines   = numerus;
    extra.columnae  = latera + I;
    intus.ordines   = numerus;
    intus.columnae  = latera + I;
    g = (p[numerus / II].ab + p[numerus / II].ad) * 0.5f * GRADUS;
    medium = _v((speculum ? -ULTRA : ULTRA) * (f32)sin((f64)g),
        p[numerus / II].y, ULTRA * (f32)cos((f64)g));
    per (o = ZEPHYRUM; o < numerus; o++)
    {
        extra.centra[o]  = _v(0.0f, p[o].y, p[o].z);
        intus.centra[o]  = medium;
        per (k = ZEPHYRUM; k <= latera; k++)
        {
            f32 a = (p[o].ab + (p[o].ad - p[o].ab) * (f32)k
                / (f32)latera) * GRADUS;
            f32 s = (speculum ? -1.0f : 1.0f) * (f32)sin((f64)a);
            f32 c = (f32)cos((f64)a);

            extra.puncta[o][k] = _v(p[o].rx * s, p[o].y, p[o].z
                + p[o].radius_z * c);
            intus.puncta[o][k] = _v((p[o].rx - crassitudo) * s, p[o].y,
                p[o].z + (p[o].radius_z - crassitudo) * c);
        }
    }
    incola_fabrica_cancellum(f, articulus, genus, &extra, NIHIL);
    si (genus_intus != (i32)P_ORICHALCUM)
    {
        incola_fabrica_cancellum(f, articulus, genus_intus, &intus,
            NIHIL);
    }
    /* ora ima, deinde latera duo */
    ora.ordines   = II;
    ora.columnae  = latera + I;
    per (k = ZEPHYRUM; k <= latera; k++)
    {
        ora.puncta[ZEPHYRUM][k]  = extra.puncta[numerus - I][k];
        ora.puncta[I][k]         = intus.puncta[numerus - I][k];
    }
    ora.centra[ZEPHYRUM] = _v(0.0f, p[numerus - I].y + ULTRA, 0.0f);
    si (p[numerus - I].y > p[ZEPHYRUM].y)
    {
        ora.centra[ZEPHYRUM].y -= 2.0f * ULTRA;
    }
    ora.centra[I] = ora.centra[ZEPHYRUM];
    incola_fabrica_cancellum(f, articulus, genus, &ora, NIHIL);
    si (p[ZEPHYRUM].ad - p[ZEPHYRUM].ab > 359.0f)
    {
        redde;
    }
    per (l = ZEPHYRUM; l < II; l++)
    {
        i32 q = l ? latera : ZEPHYRUM;
        i32 r = l ? latera - I : I;

        ora.ordines   = numerus;
        ora.columnae  = II;
        per (o = ZEPHYRUM; o < numerus; o++)
        {
            ora.puncta[o][ZEPHYRUM]  = extra.puncta[o][q];
            ora.puncta[o][I]         = intus.puncta[o][q];
            ora.centra[o] = stereometria_miscere(extra.puncta[o][r],
                intus.puncta[o][r], 0.5f);
        }
        incola_fabrica_cancellum(f, articulus, genus, &ora, NIHIL);
    }
}


/* ==================================================
 * Caput et pilleus
 * ================================================== */

/* superficies calvae in fronte: z ad (x, y) */
interior f32
_frons_z (
    f32 x)
{
    f32 r = x / 0.475f;

    redde 0.06f + 0.42f * (f32)sqrt((f64)(1.0f - r * r));
}

/* iuba: pili genarum et occipitis in cuspides exeunt */
interior vacuum
_iubam (
    IncolaFabrica* f)
{
    /* y, radius (pars calvae), dentes y */
    hic_manens constans f32 GENAE[V][III] = {
        { 2.95f, 0.99f, 0.0f }, { 2.82f, 1.13f, 0.045f },
        { 2.67f, 1.22f, 0.085f }, { 2.54f, 0.98f, 0.080f },
        { 2.54f, 0.70f, 0.0f }
    };
    IncolaCancellus c;
                i32 o;
                i32 k;

    c.ordines   = V;
    c.columnae  = XXXIII;
    per (o = ZEPHYRUM; o < V; o++)
    {
        c.centra[o] = _v(0.0f, 2.70f, 0.03f);
        per (k = ZEPHYRUM; k < XXXIII; k++)
        {
            f32 g      = (16.0f + 328.0f * (f32)k / 32.0f);
            f32 a      = g * GRADUS;
            f32 tergum = 0.5f - 0.5f * (f32)cos((f64)a);
            f32 r      = GENAE[o][I];
            f32 y      = GENAE[o][ZEPHYRUM];

            /* a tergo tenuior et altior; mentum prope alba barba */
            r += (r > 1.0f ? -0.06f : 0.0f) * tergum;
            y += o ? 0.03f * tergum : 0.0f;
            si (k % II)
            {
                y -= GENAE[o][II];
                r += o == II ? 0.09f : o == I ? 0.05f : 0.0f;
            }
            si (k == ZEPHYRUM || k == XXXII)
            {
                r = o == IV ? r : 0.95f;
            }
            c.puncta[o][k] = _v(0.465f * r * (f32)sin((f64)a), y,
                0.05f + 0.385f * r * (f32)cos((f64)a));
        }
    }
    incola_fabrica_cancellum(f, HEROIS_CAPUT, P_IUBA, &c, NIHIL);
}

interior vacuum
_barbam (
    IncolaFabrica* f)
{
    IncolaCancellus c;
                i32 o;
                i32 k;

    c.ordines   = IV;
    c.columnae  = IX;
    per (o = ZEPHYRUM; o < IV; o++)
    {
        c.centra[o] = _v(0.0f, 2.72f, 0.0f);
        per (k = ZEPHYRUM; k < IX; k++)
        {
            f32 a = (-44.0f + 11.0f * (f32)k) * GRADUS;
            f32 r = o == ZEPHYRUM ? 0.40f : o == I ? 0.445f : o == II
                ? 0.42f : 0.30f;
            f32 y = o == ZEPHYRUM ? 2.72f : o == I ? 2.62f : 2.50f;

            si (o == II && k % II)
            {
                y -= 0.08f;
            }
            /* margines sub iubam eunt: nulla sutura */
            r *= 1.0f - 0.16f * (((f32)k - 4.0f) / 4.0f) * (((f32)k
                - 4.0f) / 4.0f);
            c.puncta[o][k] = _v(1.10f * r * (f32)sin((f64)a), y, 0.05f
                + r * (f32)cos((f64)a));
        }
    }
    incola_fabrica_cancellum(f, HEROIS_CAPUT, P_IUBA, &c, NIHIL);
}

interior vacuum
_rostrum (
    IncolaFabrica* f)
{
    hic_manens constans f32 ROSTRUM[VII][IV] = {
        /* z, rx, ry, y */
        { 0.22f, 0.31f, 0.21f, 2.755f }, { 0.40f, 0.205f, 0.155f,
            2.755f },
        { 0.50f, 0.145f, 0.118f, 2.755f }, { 0.58f, 0.112f, 0.096f,
            2.757f },
        { 0.655f, 0.084f, 0.076f, 2.765f }, { 0.69f, 0.055f, 0.050f,
            2.765f },
        { 0.70f, 0.0f, 0.0f, 2.765f }
    };
    IncolaAnulus a[VII];
             i32 k;

    per (k = ZEPHYRUM; k < VII; k++)
    {
        a[k].centrum  = _v(0.0f, ROSTRUM[k][III], ROSTRUM[k][ZEPHYRUM]);
        a[k].u        = _v(ROSTRUM[k][I], 0.0f, 0.0f);
        a[k].v        = _v(0.0f, ROSTRUM[k][II], 0.0f);
        a[k].dentes   = 0.0f;
    }
    incola_fabrica_anulos(f, HEROIS_CAPUT, P_ROSTRUM, a, VII, XII,
        -180.0f, 180.0f, NIHIL);
    _globum(f, HEROIS_CAPUT, P_NASUS, 0.0f, 2.812f, 0.685f, 0.060f,
        0.046f, 0.046f, VIII, NIHIL);
}

/* auris: concha antica cinerea, tergum nigrum, apex pilosus */
interior vacuum
_aurem (
    IncolaFabrica* f,
              f32  s)
{
    hic_manens constans f32 AURIS[V][IV] = {
        /* y, x, dimidia latitudo, profunditas */
        { 3.10f, 0.290f, 0.100f, 0.060f }, { 3.27f, 0.345f, 0.155f,
            0.085f },
        { 3.41f, 0.400f, 0.118f, 0.060f }, { 3.53f, 0.445f, 0.052f,
            0.032f },
        { 3.62f, 0.480f, 0.0f, 0.0f }
    };
    s32 articulus = (s32)(s > 0.0f ? HEROIS_AURIS_SINISTRA
        : HEROIS_AURIS_DEXTRA);
    IncolaCancellus c;
                i32 o;
                i32 k;
                i32 l;

    per (l = ZEPHYRUM; l < II; l++)
    {
        /* l 0: tergum et margo; l I: concha */
        c.ordines   = V;
        c.columnae  = l ? V : VII;
        per (o = ZEPHYRUM; o < V; o++)
        {
            f32 y = AURIS[o][ZEPHYRUM];
            f32 x = s * AURIS[o][I];
            f32 r = AURIS[o][II];
            f32 z = AURIS[o][III];

            c.centra[o] = _v(x, y, l ? -ULTRA : 0.02f);
            per (k = ZEPHYRUM; k < c.columnae; k++)
            {
                /* paulum extra spectat */
                f32 m = l ? ((f32)k - 2.0f) * 0.5f : 0.0f;
                f32 h = l ? m * 0.74f * r : 0.0f;
                f32 q = l ? 0.030f - 0.75f * z * (1.0f - m * m) : 0.0f;

                si (!l)
                {
                    f32 g = (-125.0f + (f32)k * 250.0f / 6.0f)
                        * GRADUS;

                    h = r * (f32)sin((f64)g) * 1.05f;
                    q = 0.010f - z * (f32)cos((f64)g);
                    si (k == ZEPHYRUM || k == VI)
                    {
                        h = r * 0.70f * (k ? 1.0f : -1.0f);
                        q = 0.040f;
                    }
                }
                c.puncta[o][k] = _v(x + h * 0.94f, y, q - s * h * 0.34f);
            }
        }
        incola_fabrica_cancellum(f, articulus, l ? P_AURIS_INTUS
            : P_AURIS, &c, NIHIL);
    }
}

interior vacuum
_caput (
    IncolaFabrica* f)
{
    hic_manens constans Linea CALVA[X] = {
        { 3.33f, 0.0f, 0.0f, 0.03f }, { 3.29f, 0.21f, 0.20f, 0.03f },
        { 3.19f, 0.355f, 0.33f, 0.05f }, { 3.06f, 0.435f, 0.40f,
            0.06f },
        { 2.92f, 0.475f, 0.42f, 0.06f }, { 2.78f, 0.470f, 0.40f,
            0.05f },
        { 2.66f, 0.415f, 0.35f, 0.04f }, { 2.56f, 0.32f, 0.28f,
            0.02f },
        { 2.46f, 0.24f, 0.23f, 0.0f }, { 2.36f, 0.21f, 0.21f, 0.0f }
    };
    IncolaRegio oculus;
            i32 k;

    memset(&oculus, ZEPHYRUM, magnitudo(oculus));
    _lineas(f, HEROIS_CAPUT, P_CALVA, 0.0f, CALVA, X, XX, 0.02f, NIHIL);
    _iubam(f);
    _barbam(f);
    _rostrum(f);
    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 s = k ? -1.0f : 1.0f;

        incola_fabrica_globum(f, (s32)(HEROIS_OCULUS_SINISTER + k),
            P_OCULUS, _v(s * 0.205f, 2.885f, _frons_z(0.205f) + 0.004f),
            _v(0.072f, 0.0f, -s * 0.032f), _v(0.0f, 0.080f, 0.0f),
            _v(s * 0.020f, 0.0f, 0.046f), X, &oculus);
        _aurem(f, s);
    }
}

interior vacuum
_pilleum (
    IncolaFabrica* f)
{
    hic_manens constans f32 BULLAE[VI][III] = {
        /* gradus, y, radius */
        { -40.0f, 3.21f, 0.075f }, { -14.0f, 3.25f, 0.070f },
        { 13.0f, 3.23f, 0.088f }, { 38.0f, 3.30f, 0.066f },
        { 58.0f, 3.18f, 0.056f }, { 10.0f, 3.39f, 0.060f }
    };
    hic_manens constans Linea FORMA[VIII] = {
        { 3.055f, 0.450f, 0.425f, 0.05f }, { 3.13f, 0.480f, 0.455f,
            0.04f },
        { 3.19f, 0.545f, 0.515f, 0.02f }, { 3.27f, 0.550f, 0.520f,
            0.0f },
        { 3.36f, 0.450f, 0.430f, -0.01f }, { 3.43f, 0.290f, 0.280f,
            -0.02f },
        { 3.465f, 0.120f, 0.120f, -0.02f }, { 3.47f, 0.0f, 0.0f,
            -0.02f }
    };
        IncolaRegio regio;
    IncolaCancellus c;
                i32 o;
                i32 k;

    /* octo laciniae: sulci inter eas */
    _lineas(f, HEROIS_PILLEUS, P_PILLEUS, 0.0f, FORMA, VIII, XVI,
        -0.035f, NIHIL);
    _globum(f, HEROIS_PILLEUS, P_PILLEUS, 0.0f, 3.475f, -0.02f, 0.045f,
        0.028f, 0.045f, VI, NIHIL);
    /* umbraculum: supra, ora, infra */
    c.ordines   = V;
    c.columnae  = XIII;
    per (o = ZEPHYRUM; o < V; o++)
    {
        c.centra[o] = _v(0.0f, 3.085f, 0.45f);
        per (k = ZEPHYRUM; k < XIII; k++)
        {
            f32 m  = ((f32)k - 6.0f) / 6.0f;
            f32 a  = m * 74.0f * GRADUS;
            f32 e  = o == ZEPHYRUM || o == IV ? 0.0f : o == II ? 0.17f
                : 0.15f;
            f32 y  = 3.115f - (o > II ? 0.045f : o == II ? 0.022f
                : 0.0f);

            e *= (f32)sqrt((f64)(1.0f - m * m * 0.96f));
            y -= e * 0.20f + 0.040f * m * m;
            c.puncta[o][k] = _v((0.44f + e * 0.55f) * (f32)sin((f64)a),
                y, 0.04f + (0.42f + e) * (f32)cos((f64)a));
        }
    }
    incola_fabrica_cancellum(f, HEROIS_PILLEUS, P_PILLEI_ALA, &c,
        NIHIL);
    memset(&regio, ZEPHYRUM, magnitudo(regio));
    per (k = ZEPHYRUM; k < VI; k++)
    {
        f32 a  = BULLAE[k][ZEPHYRUM] * GRADUS;
        f32 y  = BULLAE[k][I];
        f32 r  = y > 3.35f ? 0.385f : y > 3.28f ? 0.525f : 0.545f;
        f32 n  = y > 3.35f ? 1.4f : y > 3.28f ? 0.50f : 0.0f;

        _bullam(f, HEROIS_PILLEUS, P_AES, _v(r * (f32)sin((f64)a), y,
            0.005f + r * 0.95f * (f32)cos((f64)a)), _v((f32)sin((f64)a),
                n, (f32)cos((f64)a)), BULLAE[k][II], &regio);
    }
}


/* ==================================================
 * Corpus et vestes
 * ================================================== */

interior vacuum
_truncum (
    IncolaFabrica* f)
{
    hic_manens constans Linea CAMISIA[V] = {
        { 2.50f, 0.22f, 0.21f, 0.0f }, { 2.40f, 0.33f, 0.27f, 0.0f },
        { 2.15f, 0.365f, 0.300f, 0.01f }, { 1.95f, 0.365f, 0.305f,
            0.02f },
        { 1.80f, 0.360f, 0.300f, 0.02f }
    };
    hic_manens constans Linea BRACAE[VI] = {
        { 1.84f, 0.350f, 0.290f, 0.02f }, { 1.85f, 0.385f, 0.325f,
            0.02f },
        { 1.62f, 0.400f, 0.340f, 0.02f }, { 1.36f, 0.415f, 0.345f,
            0.01f },
        { 1.18f, 0.355f, 0.290f, 0.0f }, { 1.08f, 0.0f, 0.0f, 0.0f }
    };

    _lineas(f, HEROIS_CORPUS, P_CAMISIA, 0.0f, CAMISIA, V, XVI, 0.0f,
        NIHIL);
    _lineas(f, HEROIS_CORPUS, P_BRACAE, 0.0f, BRACAE, VI, XVI, 0.0f,
        NIHIL);
    _bullam(f, HEROIS_CORPUS, P_BULLA, _v(-0.02f, 1.78f, 0.352f),
        _v(0.0f, 0.0f, 1.0f), 0.042f, NIHIL);
    /* lingula lori cum bulla */
    _capsam(f, HEROIS_CORPUS, P_LORUM, 0.17f, 1.86f, 0.328f, 0.030f,
        0.070f, 0.014f);
    _bullam(f, HEROIS_CORPUS, P_BULLA, _v(0.17f, 1.82f, 0.345f),
        _v(0.1f, 0.0f, 1.0f), 0.026f, NIHIL);
}

interior vacuum
_tunicam (
    IncolaFabrica* f)
{
    hic_manens constans Plaga TORSUS[V] = {
        { 2.50f, 0.300f, 0.265f, -0.01f, 42.0f, 318.0f },
        { 2.42f, 0.400f, 0.320f, -0.01f, 42.0f, 320.0f },
        { 2.24f, 0.435f, 0.350f, 0.0f, 38.0f, 325.0f },
        { 1.98f, 0.440f, 0.365f, 0.0f, 36.0f, 330.0f },
        { 1.74f, 0.460f, 0.385f, 0.0f, 37.0f, 331.0f }
    };
    /* laciniae: sinistra latior ora antica; a tergo fissura caudae */
    hic_manens constans Plaga LACINIA[II][IV] = {
        {
            { 1.77f, 0.458f, 0.383f, 0.0f, 37.0f, 178.0f },
            { 1.60f, 0.500f, 0.415f, 0.0f, 38.0f, 172.0f },
            { 1.42f, 0.550f, 0.445f, 0.0f, 39.0f, 163.0f },
            { 1.24f, 0.600f, 0.475f, 0.0f, 41.0f, 156.0f }
        },
        {
            { 1.77f, 0.458f, 0.383f, 0.0f, 29.0f, 178.0f },
            { 1.60f, 0.500f, 0.415f, 0.0f, 27.0f, 172.0f },
            { 1.42f, 0.550f, 0.445f, 0.0f, 25.0f, 163.0f },
            { 1.24f, 0.600f, 0.475f, 0.0f, 24.0f, 156.0f }
        }
    };
    hic_manens constans Plaga COLLARE[III] = {
        { 2.585f, 0.285f, 0.262f, -0.02f, 52.0f, 308.0f },
        { 2.600f, 0.360f, 0.325f, -0.03f, 48.0f, 312.0f },
        { 2.430f, 0.475f, 0.385f, -0.02f, 34.0f, 326.0f }
    };
    IncolaRegio bulla;
            i32 k;
            i32 o;

    _pannum(f, HEROIS_CORPUS, P_TUNICA, P_TUNICA_INTUS, TORSUS, V, XVI,
        0.035f, FALSUM);
    _pannum(f, HEROIS_LACINIA_SINISTRA, P_TUNICA, P_TUNICA_INTUS,
        LACINIA[ZEPHYRUM], IV, IX, 0.035f, FALSUM);
    _pannum(f, HEROIS_LACINIA_DEXTRA, P_TUNICA, P_TUNICA_INTUS,
        LACINIA[I], IV, IX, 0.035f, VERUM);
    _pannum(f, HEROIS_CORPUS, P_TUNICA, P_TUNICA_INTUS, COLLARE, III,
        XIV, 0.030f, FALSUM);
    /* lapellae: a collari ad oram anticam deflexae */
    per (k = ZEPHYRUM; k < II; k++)
    {
        IncolaCancellus c;
                    f32 s = k ? -1.0f : 1.0f;

        c.ordines   = IV;
        c.columnae  = III;
        per (o = ZEPHYRUM; o < IV; o++)
        {
            hic_manens constans f32 LAPELLA[IV][III] = {
                /* y, gradus interior, exterior */
                { 2.44f, 40.0f, 62.0f }, { 2.33f, 37.0f, 66.0f },
                { 2.16f, 35.0f, 52.0f }, { 2.00f, 33.0f, 36.0f }
            };
            f32 y = LAPELLA[o][ZEPHYRUM];
            i32 j;

            c.centra[o] = _v(0.0f, y, 0.0f);
            per (j = ZEPHYRUM; j < III; j++)
            {
                f32 g = LAPELLA[o][I] + (LAPELLA[o][II] - LAPELLA[o][I])
                    * (f32)j * 0.5f;
                f32 r = j == I ? 0.045f : 0.012f;
                f32 x = y > 2.4f ? 0.405f : 0.437f;

                c.puncta[o][j] = _v(s * (x + r) * (f32)sin((f64)(g
                    * GRADUS)), y, (x * 0.82f + r) * (f32)cos((f64)(g
                        * GRADUS)));
            }
        }
        incola_fabrica_cancellum(f, HEROIS_CORPUS, P_TUNICA, &c, NIHIL);
    }
    memset(&bulla, ZEPHYRUM, magnitudo(bulla));
    _bullam(f, HEROIS_CORPUS, P_BULLA, _v(0.315f, 2.07f, 0.262f),
        _v(0.7f, 0.0f, 0.8f), 0.036f, &bulla);
    _bullam(f, HEROIS_CORPUS, P_BULLA, _v(-0.275f, 1.90f, 0.302f),
        _v(-0.55f, 0.0f, 0.9f), 0.036f, &bulla);
    _bullam(f, HEROIS_LACINIA_DEXTRA, P_BULLA, _v(-0.310f, 1.38f,
        0.385f), _v(-0.55f, -0.1f, 0.9f), 0.038f, &bulla);
}

interior vacuum
_focale (
    IncolaFabrica* f)
{
    hic_manens constans Linea FASCIA[IV] = {
        { 2.56f, 0.25f, 0.24f, 0.01f }, { 2.53f, 0.310f, 0.310f,
            0.02f },
        { 2.45f, 0.335f, 0.335f, 0.02f }, { 2.40f, 0.27f, 0.27f, 0.01f }
    };
    i32 k;
    i32 o;

    _lineas(f, HEROIS_CORPUS, P_FOCALE, 0.0f, FASCIA, IV, XVI, 0.03f,
        NIHIL);
    _globum(f, HEROIS_CORPUS, P_FOCALE, 0.0f, 2.42f, 0.375f, 0.060f,
        0.060f, 0.048f, VIII, NIHIL);
    /* cuspides duae: angustae, latae, acutae */
    per (k = ZEPHYRUM; k < II; k++)
    {
        hic_manens constans f32 CUSPIS[V][III] = {
            /* y, x, dimidia latitudo */
            { 2.42f, 0.015f, 0.028f }, { 2.30f, 0.060f, 0.075f },
            { 2.14f, 0.095f, 0.098f }, { 2.00f, 0.100f, 0.070f },
            { 1.86f, 0.090f, 0.002f }
        };
        IncolaCancellus c;
                    f32 s = k ? -1.0f : 1.0f;

        c.ordines   = V;
        c.columnae  = V;
        per (o = ZEPHYRUM; o < V; o++)
        {
            f32 y = CUSPIS[o][ZEPHYRUM] + (k ? 0.03f : 0.0f);
            f32 x = s * CUSPIS[o][I];
            f32 r = CUSPIS[o][II];
            f32 z = 0.392f + (k ? 0.012f : 0.0f) - (2.42f - y) * 0.04f;

            c.centra[o] = _v(x, y, z);
            /* circuitus: ora, medium anticum, ora, tergum */
            c.puncta[o][ZEPHYRUM]  = _v(x - r, y, z);
            c.puncta[o][I]         = _v(x, y, z + 0.028f);
            c.puncta[o][II]        = _v(x + r, y, z);
            c.puncta[o][III]       = _v(x, y, z - 0.010f);
            c.puncta[o][IV]        = c.puncta[o][ZEPHYRUM];
        }
        incola_fabrica_cancellum(f, HEROIS_FOCALE, P_FOCALE, &c, NIHIL);
    }
}


/* ==================================================
 * Membra
 * ================================================== */

interior vacuum
_ungues (
     IncolaFabrica* f,
               s32  articulus,
               f32  x,
               f32  y,
               f32  z,
               f32  passus,
               i32  numerus,
               b32  deorsum,
       IncolaRegio* regio)
{
    i32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        StereometriaVector via[II];
                       f32 radii[II];
                       f32 m = ((f32)k - (f32)(numerus - I) * 0.5f)
                           * passus;
                       f32 c = _modulus(m) * 0.35f;

        via[ZEPHYRUM] = deorsum ? _v(x, y, z + m) : _v(x + m, y, z - c);
        via[I]        = stereometria_addere(via[ZEPHYRUM], deorsum
            ? _v(0.0f, -0.055f, 0.012f) : _v(0.0f, -0.025f, 0.060f));
        radii[ZEPHYRUM]  = 0.017f;
        radii[I]         = 0.0f;
        _tubum(f, articulus, P_UNGUIS, via, radii, II, IV, regio);
    }
}

interior vacuum
_bracchium (
    IncolaFabrica* f,
              i32  latus,
      IncolaRegio* regiones)
{
    hic_manens constans Linea MANICA[VI] = {
        { 2.46f, 0.0f, 0.0f, 0.0f }, { 2.44f, 0.095f, 0.125f, 0.0f },
        { 2.34f, 0.155f, 0.185f, 0.0f }, { 2.12f, 0.165f, 0.190f,
            0.0f },
        { 1.88f, 0.165f, 0.185f, 0.0f }, { 1.79f, 0.0f, 0.0f, 0.0f }
    };
    hic_manens constans Linea INFERIOR[VII] = {
        { 2.03f, 0.0f, 0.0f, 0.0f }, { 1.99f, 0.13f, 0.15f, 0.0f },
        { 1.90f, 0.168f, 0.188f, 0.0f }, { 1.74f, 0.172f, 0.190f,
            0.01f },
        { 1.58f, 0.182f, 0.198f, 0.01f }, { 1.575f, 0.120f, 0.135f,
            0.01f },
        { 1.66f, 0.0f, 0.0f, 0.01f }
    };
    hic_manens constans Linea CARPUS[III] = {
        { 1.68f, 0.085f, 0.095f, 0.0f }, { 1.56f, 0.092f, 0.102f,
            0.0f },
        { 1.49f, 0.0f, 0.0f, 0.0f }
    };
    hic_manens constans Linea MANUS[VI] = {
        { 1.60f, 0.0f, 0.0f, 0.0f }, { 1.57f, 0.085f, 0.095f, 0.0f },
        { 1.49f, 0.092f, 0.122f, 0.01f }, { 1.41f, 0.088f, 0.128f,
            0.02f },
        { 1.33f, 0.070f, 0.105f, 0.03f }, { 1.29f, 0.0f, 0.0f, 0.03f }
    };
    s32 superior  = (s32)(HEROIS_BRACCHIUM_SINISTRUM + II * latus);
    s32 manus     = (s32)(HEROIS_MANUS_SINISTRA + latus);
    f32 x         = latus ? -0.42f : 0.42f;
    f32 s         = latus ? -1.0f : 1.0f;
    StereometriaVector pollex[III];
    f32 radii[III];

    _lineas(f, superior, P_TUNICA, x, MANICA, VI, XII, 0.0f,
        &regiones[ZEPHYRUM]);
    _lineas(f, superior + I, P_TUNICA, x, INFERIOR, VII, XII, 0.0f,
        &regiones[I]);
    _lineas(f, superior + I, P_PILUS_NIGER, x, CARPUS, III, X, 0.10f,
        &regiones[II]);
    _lineas(f, manus, P_PILUS_NIGER, x, MANUS, VI, X, 0.10f,
        &regiones[III]);
    pollex[ZEPHYRUM]  = _v(x - s * 0.02f, 1.50f, 0.09f);
    pollex[I]         = _v(x - s * 0.05f, 1.44f, 0.150f);
    pollex[II]        = _v(x - s * 0.06f, 1.38f, 0.160f);
    radii[ZEPHYRUM]   = 0.045f;
    radii[I]          = 0.040f;
    radii[II]         = 0.0f;
    _tubum(f, manus, P_PILUS_NIGER, pollex, radii, III, VI,
        &regiones[IV]);
    _ungues(f, manus, x, 1.325f, 0.03f, 0.055f, IV, VERUM,
        &regiones[V]);
}

interior vacuum
_crus (
    IncolaFabrica* f,
              i32  latus,
      IncolaRegio* regiones)
{
    hic_manens constans Linea FEMUR[VII] = {
        { 1.36f, 0.0f, 0.0f, 0.0f }, { 1.32f, 0.125f, 0.18f, 0.0f },
        { 1.18f, 0.195f, 0.255f, 0.0f }, { 1.00f, 0.205f, 0.245f,
            0.0f },
        { 0.84f, 0.198f, 0.228f, 0.0f }, { 0.68f, 0.186f, 0.208f,
            0.0f },
        { 0.58f, 0.0f, 0.0f, 0.0f }
    };
    hic_manens constans Linea TIBIA[VI] = {
        { 0.86f, 0.0f, 0.0f, 0.0f }, { 0.81f, 0.14f, 0.15f, 0.0f },
        { 0.70f, 0.192f, 0.212f, 0.0f }, { 0.56f, 0.198f, 0.212f,
            0.0f },
        { 0.46f, 0.190f, 0.200f, 0.0f }, { 0.44f, 0.17f, 0.18f, 0.0f }
    };
    hic_manens constans Linea REVOLUTUM[VII] = {
        { 0.525f, 0.180f, 0.190f, 0.0f }, { 0.530f, 0.218f, 0.230f,
            0.0f },
        { 0.490f, 0.234f, 0.248f, 0.0f }, { 0.410f, 0.230f, 0.244f,
            0.0f },
        { 0.380f, 0.205f, 0.218f, 0.0f }, { 0.385f, 0.130f, 0.140f,
            0.0f },
        { 0.460f, 0.0f, 0.0f, 0.0f }
    };
    hic_manens constans Linea PILUS[IV] = {
        { 0.48f, 0.115f, 0.120f, 0.0f }, { 0.32f, 0.100f, 0.108f,
            0.0f },
        { 0.18f, 0.090f, 0.100f, 0.0f }, { 0.10f, 0.0f, 0.0f, 0.0f }
    };
    hic_manens constans Linea PES[VII] = {
        { 0.29f, 0.0f, 0.0f, 0.0f }, { 0.25f, 0.085f, 0.095f, 0.0f },
        { 0.17f, 0.100f, 0.135f, 0.03f }, { 0.10f, 0.118f, 0.205f,
            0.09f },
        { 0.045f, 0.135f, 0.240f, 0.12f }, { 0.0f, 0.130f, 0.235f,
            0.12f },
        { 0.0f, 0.0f, 0.0f, 0.12f }
    };
    s32 femur  = (s32)(HEROIS_CRUS_SINISTRUM + latus);
    s32 tibia  = (s32)(HEROIS_TIBIA_SINISTRA + latus);
    s32 pes    = (s32)(HEROIS_PES_SINISTER + latus);
    f32 x      = latus ? -0.225f : 0.225f;
    f32 s      = latus ? -1.0f : 1.0f;

    _lineas(f, femur, P_BRACAE, x, FEMUR, VII, XII, 0.0f,
        &regiones[ZEPHYRUM]);
    _lineas(f, tibia, P_BRACAE, x, TIBIA, VI, XII, 0.0f, &regiones[I]);
    _lineas(f, tibia, P_LIMBUS, x, REVOLUTUM, VII, XII, 0.03f,
        &regiones[II]);
    _lineas(f, tibia, P_PILUS_NIGER, x, PILUS, IV, X, 0.10f,
        &regiones[III]);
    _lineas(f, pes, P_PILUS_NIGER, x, PES, VII, XII, 0.04f,
        &regiones[IV]);
    _ungues(f, pes, x, 0.045f, 0.345f, 0.060f, IV, FALSUM,
        &regiones[V]);
    _bullam(f, femur, P_BULLA, _v(x + s * 0.196f, 0.80f, 0.03f), _v(s,
        0.0f, 0.1f), 0.034f, &regiones[VI]);
    _bullam(f, tibia, P_BULLA, _v(x + s * 0.198f, 0.62f, 0.03f), _v(s,
        0.0f, 0.1f), 0.034f, &regiones[VI]);
}

interior vacuum
_caudam (
    IncolaFabrica* f)
{
    hic_manens constans f32 CAUDA[X][III] = {
        /* y, z, radius */
        { 1.68f, -0.24f, 0.05f }, { 1.62f, -0.34f, 0.095f },
        { 1.48f, -0.47f, 0.180f }, { 1.29f, -0.56f, 0.240f },
        { 1.10f, -0.60f, 0.265f },
        { 1.18f, -0.59f, 0.240f }, { 1.00f, -0.61f, 0.262f },
        { 0.83f, -0.61f, 0.225f }, { 0.67f, -0.58f, 0.135f },
        { 0.52f, -0.54f, 0.0f }
    };
    IncolaAnulus a[VI];
             i32 k;
             i32 l;

    per (l = ZEPHYRUM; l < II; l++)
    {
        per (k = ZEPHYRUM; k < V; k++)
        {
            constans f32* c = CAUDA[l * V + k];

            a[k]         = _anulus(0.0f, c[ZEPHYRUM], c[I], c[II],
                c[II] * 0.86f);
            /* plana ad viam perpendicularia */
            a[k].v.y     = l ? 0.0f : c[II] * (0.55f - 0.13f * (f32)k);
            a[k].dentes  = l == ZEPHYRUM && k < II ? 0.0f : 0.07f;
        }
        si (!l)
        {
            a[V]  = _anulus(0.0f, 1.00f, -0.60f, 0.0f, 0.0f);
        }
        incola_fabrica_anulos(f, l ? HEROIS_CAUDA_APEX : HEROIS_CAUDA,
            P_CAUDA, a, l ? V : VI, XII, -180.0f, 180.0f, NIHIL);
    }
}


/* ==================================================
 * Sarcina
 * ================================================== */

#define ARCA_X       0.50f     /* dimidia latitudo */
#define ARCA_IMA     1.74f
#define ARCA_SUMMA   2.76f
#define ARCA_ANTE    -0.40f
#define ARCA_POST    -1.02f

interior vacuum
_arcam (
    IncolaFabrica* f)
{
    f32 medium_y  = (ARCA_IMA + ARCA_SUMMA) * 0.5f;
    f32 medium_z  = (ARCA_ANTE + ARCA_POST) * 0.5f;
    f32 semi_y    = (ARCA_SUMMA - ARCA_IMA) * 0.5f;
    f32 semi_z    = (ARCA_ANTE - ARCA_POST) * 0.5f;
    i32 k;
    i32 j;

    /* tabulatum, deinde postes et regulae extantes */
    _capsam(f, HEROIS_SARCINA, P_LIGNUM_OBSCURUM, 0.0f, medium_y,
        medium_z, ARCA_X - 0.03f, semi_y - 0.02f, semi_z - 0.03f);
    per (k = ZEPHYRUM; k < IV; k++)
    {
        f32 s = k % II ? -1.0f : 1.0f;

        _capsam(f, HEROIS_SARCINA, P_LIGNUM, s * (ARCA_X - 0.03f),
            medium_y, k > I ? ARCA_ANTE - 0.03f : ARCA_POST + 0.03f,
            0.045f, semi_y, 0.045f);
    }
    per (k = ZEPHYRUM; k < II; k++)
    {
        hic_manens constans f32 REGULAE[III][II] = {
            { 1.79f, 0.055f }, { 2.30f, 0.032f }, { 2.72f, 0.040f }
        };
        f32 s = k ? -1.0f : 1.0f;

        per (j = ZEPHYRUM; j < III; j++)
        {
            _capsam(f, HEROIS_SARCINA, P_LIGNUM, s * (ARCA_X - 0.01f),
                REGULAE[j][ZEPHYRUM], medium_z, 0.035f, REGULAE[j][I],
                semi_z - 0.02f);
        }
        /* pluteus cum bacis */
        _capsam(f, HEROIS_SARCINA, P_LIGNUM, s * (ARCA_X + 0.02f),
            1.875f, medium_z, 0.050f, 0.018f, semi_z - 0.02f);
    }
    _capsam(f, HEROIS_SARCINA, P_LIGNUM, 0.0f, 1.79f, ARCA_POST
        + 0.01f, ARCA_X, 0.055f, 0.035f);
    _capsam(f, HEROIS_SARCINA, P_LIGNUM, 0.0f, 2.72f, ARCA_POST
        + 0.01f, ARCA_X, 0.035f, 0.035f);
}

/* latus sinistrum: serae, allium, cultri, bacae */
interior vacuum
_suspensa (
    IncolaFabrica* f)
{
    hic_manens constans f32 SERAE[II][II] = { { -0.49f, 2.52f },
        { -0.66f, 2.56f } };
    hic_manens constans f32 ALLIA[III][III] = { { -0.86f, 2.57f,
        0.050f }, { -0.80f, 2.47f, 0.062f }, { -0.90f, 2.46f, 0.048f } };
    hic_manens constans f32 CULTRI[IV] = { -0.50f, -0.63f, -0.76f,
        -0.89f };
    IncolaRegio regio;
            i32 k;
            i32 j;

    per (k = ZEPHYRUM; k < II; k++)
    {
        StereometriaVector ansa[V];
                       f32 radii[V];
                       f32 z = SERAE[k][ZEPHYRUM];
                       f32 y = SERAE[k][I];

        _capsam(f, HEROIS_SARCINA, P_FERRUM, 0.525f, y - 0.04f, z,
            0.024f, 0.055f, 0.050f);
        per (j = ZEPHYRUM; j < V; j++)
        {
            f32 a = (f32)j * 45.0f * GRADUS;

            ansa[j] = _v(0.525f, y + 0.02f + 0.075f * (f32)sin((f64)a),
                z + 0.036f * (f32)cos((f64)a));
            radii[j] = 0.012f;
        }
        _tubum(f, HEROIS_SARCINA, P_FERRUM, ansa, radii, V, IV, NIHIL);
    }
    memset(&regio, ZEPHYRUM, magnitudo(regio));
    per (k = ZEPHYRUM; k < III; k++)
    {
        f32 r = ALLIA[k][II];

        _globum(f, HEROIS_SARCINA, P_ALLIUM, 0.54f, ALLIA[k][I],
            ALLIA[k][ZEPHYRUM], r, r * 1.05f, r, VI, &regio);
    }
    per (k = ZEPHYRUM; k < IV; k++)
    {
        IncolaCancellus c;
                    f32 z = CULTRI[k];
                    f32 l = k % II ? 0.22f : 0.18f;

        /* lamina cuspidata, manubrium in regula */
        _capsam(f, HEROIS_SARCINA, P_LIGNUM_OBSCURUM, 0.530f, 2.265f, z,
            0.015f, 0.045f, 0.018f);
        c.ordines   = III;
        c.columnae  = II;
        per (j = ZEPHYRUM; j < III; j++)
        {
            f32 m = (f32)j * 0.5f;

            c.centra[j]            = _v(0.0f, 2.2f, z);
            c.puncta[j][ZEPHYRUM]  = _v(0.520f, 2.23f - l * m, z
                + 0.026f - (j == II ? 0.045f : 0.0f));
            c.puncta[j][I]         = _v(0.520f, 2.23f - l * m, z
                - 0.022f);
        }
        incola_fabrica_cancellum(f, HEROIS_SARCINA, P_FERRUM, &c,
            NIHIL);
    }
    memset(&regio, ZEPHYRUM, magnitudo(regio));
    per (k = ZEPHYRUM; k < V; k++)
    {
        _globum(f, HEROIS_SARCINA, k % II ? P_ALLIUM : P_POMUM, 0.535f,
            1.93f, -0.50f - 0.095f * (f32)k, 0.040f, 0.038f, 0.045f, VI,
            k % II ? NIHIL : &regio);
    }
}

interior vacuum
_sartaginem (
    IncolaFabrica* f,
              f32  y,
              f32  z,
              f32  r)
{
    IncolaAnulus a[V];
             i32 k;

    /* patina aerea ad latus dextrum, cavum extra */
    per (k = ZEPHYRUM; k < V; k++)
    {
        f32 q = k == ZEPHYRUM || k == IV ? 0.0f : k == I ? r * 0.82f
            : k == II ? r : r * 0.84f;

        a[k].centrum  = _v(k < II ? -0.535f : k == II ? -0.60f
            : -0.555f, y, z);
        a[k].u        = _v(0.0f, 0.0f, q);
        a[k].v        = _v(0.0f, q, 0.0f);
        a[k].dentes   = 0.0f;
    }
    incola_fabrica_anulos(f, HEROIS_SARCINA, P_ORICHALCUM, a, V, XII,
        -180.0f, 180.0f, NIHIL);
    _capsam(f, HEROIS_SARCINA, P_ORICHALCUM, -0.56f, y + r + 0.08f, z,
        0.012f, 0.10f, 0.022f);
}

/* a tergo: patina aerea rotunda ex unco libere pendens */
interior vacuum
_patinam (
    IncolaFabrica* f)
{
    hic_manens constans f32 PROFILUM[VI][II] = {
        /* radius, z a cardine: labrum crassum, medium convexum */
        { 0.0f, 0.045f }, { 0.255f, 0.045f }, { 0.300f, 0.010f },
        { 0.265f, -0.025f }, { 0.200f, -0.015f }, { 0.0f, -0.050f }
    };
    StereometriaVector locus = heros_articuli_locus(HEROIS_PATINA);
    StereometriaVector uncus[IV];
          IncolaAnulus a[VI];
                   f32 radii[IV];
                   i32 k;

    per (k = ZEPHYRUM; k < VI; k++)
    {
        a[k].centrum = _v(locus.x, locus.y - 0.42f, locus.z
            + PROFILUM[k][I]);
        a[k].u       = _v(PROFILUM[k][ZEPHYRUM], 0.0f, 0.0f);
        a[k].v       = _v(0.0f, PROFILUM[k][ZEPHYRUM], 0.0f);
        a[k].dentes  = 0.0f;
    }
    incola_fabrica_anulos(f, HEROIS_PATINA, P_ORICHALCUM, a, VI, XVI,
        -180.0f, 180.0f, NIHIL);
    _capsam(f, HEROIS_PATINA, P_ORICHALCUM, locus.x, locus.y - 0.07f,
        locus.z, 0.028f, 0.085f, 0.014f);
    /* uncus ferreus in regula summa */
    uncus[ZEPHYRUM]  = _v(0.0f, 2.70f, ARCA_POST);
    uncus[I]         = _v(0.0f, 2.68f, locus.z - 0.03f);
    uncus[II]        = _v(0.0f, 2.62f, locus.z - 0.04f);
    uncus[III]       = _v(0.0f, 2.60f, locus.z + 0.01f);
    per (k = ZEPHYRUM; k < IV; k++)
    {
        radii[k] = 0.016f;
    }
    _tubum(f, HEROIS_SARCINA, P_FERRUM, uncus, radii, IV, IV, NIHIL);
}

/* tabulae nudae a tergo inter regulas */
interior vacuum
_tabulas (
    IncolaFabrica* f)
{
    hic_manens constans f32 TABULAE[IV][II] = {
        /* y, z extra tabulatum */
        { 1.945f, 0.012f }, { 2.145f, 0.020f }, { 2.350f, 0.010f },
        { 2.555f, 0.018f }
    };
    i32 k;

    per (k = ZEPHYRUM; k < IV; k++)
    {
        _capsam(f, HEROIS_SARCINA, P_LIGNUM, 0.0f, TABULAE[k][ZEPHYRUM],
            ARCA_POST + 0.03f - TABULAE[k][I] * 0.5f, ARCA_X - 0.075f,
            0.094f, 0.010f + TABULAE[k][I]);
    }
}

interior vacuum
_onera (
    IncolaFabrica* f)
{
    hic_manens constans f32 HOLERA[VIII][V] = {
        /* x, y, z, radius, genus: 0 cucurbita, 1 viridis, 2 pomum */
        { 0.34f, 2.84f, -0.50f, 0.140f, 0.0f },
        { 0.30f, 2.86f, -0.78f, 0.165f, 0.0f },
        { 0.20f, 3.06f, -0.55f, 0.165f, 0.0f },
        { 0.42f, 2.98f, -0.62f, 0.100f, 2.0f },
        { -0.02f, 2.90f, -0.52f, 0.150f, 1.0f },
        { 0.42f, 2.82f, -0.94f, 0.070f, 2.0f },
        { 0.34f, 2.80f, -1.00f, 0.065f, 2.0f },
        { -0.36f, 2.84f, -0.50f, 0.140f, 0.0f }
    };
    hic_manens constans Linea OLLA[VII] = {
        { 3.24f, 0.0f, 0.0f, 0.0f }, { 3.23f, 0.115f, 0.115f, 0.0f },
        { 3.195f, 0.135f, 0.135f, 0.0f }, { 3.18f, 0.112f, 0.112f,
            0.0f },
        { 2.98f, 0.112f, 0.112f, 0.0f }, { 2.80f, 0.118f, 0.118f,
            0.0f },
        { 2.79f, 0.0f, 0.0f, 0.0f }
    };
           IncolaRegio regiones[III];
          IncolaAnulus a[VII];
    StereometriaVector virga[III];
                   f32 radii[III];
                   i32 k;

    memset(regiones, ZEPHYRUM, magnitudo(regiones));
    per (k = ZEPHYRUM; k < VIII; k++)
    {
        constans f32* h     = HOLERA[k];
                 i32  genus = (i32)h[IV];
                 f32  r     = h[III];

        _globum(f, HEROIS_SARCINA, P_CUCURBITA + genus, h[ZEPHYRUM],
            h[I], h[II], r, r * (genus == II ? 0.92f : 0.80f), r, X,
            &regiones[genus]);
        si (genus == ZEPHYRUM)
        {
            _capsam(f, HEROIS_SARCINA, P_LIGNUM_OBSCURUM, h[ZEPHYRUM],
                h[I] + r * 0.84f, h[II], 0.018f, 0.035f, 0.018f);
        }
    }
    /* olla inclinata cum operculo et ansa */
    per (k = ZEPHYRUM; k < VII; k++)
    {
        f32 q = (OLLA[k].y - 2.8f) * 0.18f;

        a[k] = _anulus(0.02f - q, OLLA[k].y, -0.76f, OLLA[k].rx,
            OLLA[k].radius_z);
        a[k].u.y = OLLA[k].rx * 0.18f;
    }
    incola_fabrica_anulos(f, HEROIS_SARCINA, P_FERRUM, a, VII, XII,
        -180.0f, 180.0f, NIHIL);
    _globum(f, HEROIS_SARCINA, P_FERRUM, -0.06f, 3.265f, -0.76f, 0.030f,
        0.028f, 0.030f, VI, NIHIL);
    virga[ZEPHYRUM]  = _v(-0.40f, 2.70f, -0.90f);
    virga[I]         = _v(-0.43f, 3.12f, -0.92f);
    virga[II]        = _v(-0.44f, 3.30f, -0.93f);
    radii[ZEPHYRUM]  = 0.024f;
    radii[I]         = 0.030f;
    radii[II]        = 0.010f;
    _tubum(f, HEROIS_SARCINA, P_LIGNUM, virga, radii, III, V, NIHIL);
    /* rete: acervus supra */
    _globum(f, HEROIS_SARCINA, P_RETE, -0.12f, 2.84f, -0.88f, 0.40f,
        0.24f, 0.22f, XII, NIHIL);
}

interior vacuum
_lora (
    IncolaFabrica* f)
{
    hic_manens constans f32 LORUM[IX][III] = {
        { 0.27f, 2.62f, -0.42f }, { 0.285f, 2.56f, -0.20f },
        { 0.295f, 2.49f, 0.02f }, { 0.315f, 2.36f, 0.20f },
        { 0.335f, 2.20f, 0.285f }, { 0.385f, 2.04f, 0.250f },
        { 0.450f, 1.94f, 0.120f }, { 0.470f, 1.89f, -0.10f },
        { 0.42f, 1.86f, -0.42f }
    };
    f32 radii[IX];
    i32 k;
    i32 j;

    per (k = ZEPHYRUM; k < IX; k++)
    {
        radii[k] = 0.036f;
    }
    per (j = ZEPHYRUM; j < II; j++)
    {
        StereometriaVector via[IX];

        per (k = ZEPHYRUM; k < IX; k++)
        {
            via[k] = _v((j ? -1.0f : 1.0f) * LORUM[k][ZEPHYRUM],
                LORUM[k][I], LORUM[k][II]);
        }
        _tubum(f, HEROIS_SARCINA, P_FUNIS, via, radii, IX, VI, NIHIL);
    }
}

interior vacuum
_saccum (
    IncolaFabrica* f)
{
    hic_manens constans Linea SACCUS[IX] = {
        { 1.83f, 0.110f, 0.120f, -0.65f }, { 1.80f, 0.075f, 0.080f,
            -0.65f },
        { 1.73f, 0.055f, 0.060f, -0.65f }, { 1.66f, 0.120f, 0.140f,
            -0.63f },
        { 1.51f, 0.225f, 0.280f, -0.61f }, { 1.31f, 0.290f, 0.375f,
            -0.60f },
        { 1.10f, 0.280f, 0.360f, -0.60f }, { 0.95f, 0.180f, 0.235f,
            -0.60f },
        { 0.90f, 0.0f, 0.0f, -0.60f }
    };

    _lineas(f, HEROIS_SACCUS, P_SACCUS, 0.50f, SACCUS, IX, XIV, 0.05f,
        NIHIL);
    _capsam(f, HEROIS_SACCUS, P_FUNIS, 0.50f, 1.73f, -0.65f, 0.066f,
        0.018f, 0.070f);
}

/* baculum nodosum: a (0, summum, 0) secundum @axem */
interior vacuum
_baculum (
         IncolaFabrica* f,
                   s32  articulus,
    StereometriaVector  origo,
    StereometriaVector  axis,
           IncolaRegio* regio)
{
    hic_manens constans f32 NODI[IX][IV] = {
        /* longitudo a manu, x, z, radius */
        { -0.13f, 0.0f, 0.0f, 0.0f }, { -0.10f, 0.0f, 0.0f, 0.046f },
        { 0.18f, 0.012f, 0.0f, 0.040f }, { 0.24f, 0.020f, 0.010f,
            0.054f },
        { 0.62f, -0.015f, 0.005f, 0.038f }, { 0.70f, -0.024f, 0.0f,
            0.052f },
        { 1.10f, 0.010f, -0.010f, 0.036f }, { 1.17f, 0.018f, 0.0f,
            0.046f },
        { 1.62f, 0.0f, 0.0f, 0.030f }
    };
    StereometriaVector via[X];
                   f32 radii[X];
                   i32 k;

    per (k = ZEPHYRUM; k < IX; k++)
    {
        via[k] = stereometria_addere(origo, stereometria_addere(
            stereometria_scalare(axis, NODI[k][ZEPHYRUM]),
            _v(NODI[k][I], 0.0f, NODI[k][II])));
        radii[k] = NODI[k][III];
    }
    via[IX]    = via[VIII];
    via[IX].y  -= 0.001f;
    radii[IX]  = 0.0f;
    _tubum(f, articulus, P_BACULUM, via, radii, X, VII, regio);
}


/* ==================================================
 * Exposita
 * ================================================== */

Statua*
heros_vulpes (
    Piscina* piscina)
{
    IncolaFabrica* f = incola_fabrica_creare(piscina, _pingere, NIHIL);
      IncolaRegio  regiones[XIV];
      IncolaRegio  baculum;
           Statua* statua;
    HerosMensurae  m;
              i32  k;

    si (!f)
    {
        redde NIHIL;
    }
    heros_mensurae(&m);
    per (k = ZEPHYRUM; k < (i32)HEROIS_ARTICULI; k++)
    {
        (vacuum)incola_fabrica_articulus(f, heros_articuli_titulus(k),
            heros_articuli_parens(k), heros_articuli_locus(k),
            stereometria_quaternio_identitas());
    }
    memset(regiones, ZEPHYRUM, magnitudo(regiones));
    memset(&baculum, ZEPHYRUM, magnitudo(baculum));
    _caput(f);
    _pilleum(f);
    _truncum(f);
    _tunicam(f);
    _focale(f);
    per (k = ZEPHYRUM; k < II; k++)
    {
        _bracchium(f, k, regiones);
        _crus(f, k, regiones + VI);
    }
    _caudam(f);
    _arcam(f);
    _suspensa(f);
    _sartaginem(f, 2.36f, -0.62f, 0.150f);
    _sartaginem(f, 2.14f, -0.88f, 0.125f);
    _tabulas(f);
    _onera(f);
    _patinam(f);
    _lora(f);
    _saccum(f);
    _baculum(f, HEROIS_BACULUM, heros_articuli_locus(HEROIS_BACULUM),
        _v(0.0f, -1.0f, 0.0f), &baculum);
    _baculum(f, HEROIS_BACULUM_SARCINAE, _v(-0.60f, 3.02f, -0.94f),
        _v(0.0f, -1.0f, 0.0f), &baculum);
    statua = incola_fabrica_finire(f, m.scala);
    si (statua)
    {
        /* quies: baculum in sarcina; cycli id in manum dant */
        statua->nodi[HEROIS_BACULUM].scala = _v(0.0f, 0.0f, 0.0f);
    }
    redde statua;
}
