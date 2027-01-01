/* heros_unicornis.c - vide heros_unicornis.h
 *
 * Mensurae ex tabula Francisci (frons, latus, tergum). Omnes partes in
 * corpore COMMUNI scribuntur (heros_articuli_locus).
 *
 * Toga plagis IV fit ut stola cuniculae: eisdem nodis, ordinibus
 * columnisque, ergo heros_pannus.c eam movere potest. Pallium et sinus
 * manicarum nodos suos habent. */

#include "heros_unicornis.h"
#include "heros.h"
#include "heros_formae.h"
#include "incola_fabrica.h"
#include <math.h>
#include <string.h>

#define GRADUS           (STEREOMETRIA_PI / 180.0f)
#define ULTRA            20.0f
#define TOGAE_SUMMUM     1.93f
#define TOGAE_IMUM       0.05f
#define TOGAE_ORDINES    HEROIS_TOGAE_ORDINES
#define TOGAE_LATERA     (HEROIS_TOGAE_COLUMNAE - I)
#define COLORES          VI
#define SINUS_SUMMUM     1.95f
#define SINUS_LATERA     XX
#define SINUS_ORDINES    VIII
#define TRICAE_NODI      XI
#define TELAE_DENSITAS   88.0f   /* herbae texella XV altae */

nomen enumeratio {
    P_CUTIS = ZEPHYRUM, P_COLLUM, P_MEMBRUM, P_ROSA, P_OCULUS, P_CILIUM,
    P_CORNU, P_UNGULA, P_CRINIS, P_AURUM, P_LIMBUS, P_GEMMA, P_TOGA,
    P_TOGA_INTUS, P_ORA, P_STELLA, P_VIRGAE, P_PALLIUM, P_PALLIUM_INTUS,
    P_OS, P_NEXUS
} Pictura;

/* notae capillorum: color primus, quot fila per ambitum */
nomen structura {
    i32 color;
    i32 fila;
} Crinis;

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

interior f32
_miscere (
    f32 a,
    f32 b,
    f32 u)
{
    redde a + (b - a) * u;
}

/* -1 .. 1 */
interior f32
_casus (
    i32 x,
    i32 semen)
{
    redde (f32)heros_sors((s32)x, XIII, semen) / 127.5f - 1.0f;
}


/* ==================================================
 * Pictores
 * ================================================== */

/* strepitus lenis, 0..1 */
interior f32
_nubes (
    f32 x,
    f32 y,
    i32 semen)
{
    s32 a = (s32)floor((f64)x);
    s32 b = (s32)floor((f64)y);
    f32 u = x - (f32)a;
    f32 v = y - (f32)b;

    u = u * u * (3.0f - 2.0f * u);
    v = v * v * (3.0f - 2.0f * v);
    redde _miscere(_miscere((f32)heros_sors(a, b, semen),
        (f32)heros_sors(a + I, b, semen), u), _miscere(
            (f32)heros_sors(a, b + I, semen), (f32)heros_sors(a + I, b
                + I, semen), u), v) / 255.0f;
}

interior vacuum
_cutem_pingere (
                         i32  genus,
     constans IncolaTexellum* t,
                          i8* rgb)
{
    f32 x = _modulus(t->locus.x);
    f32 y = t->locus.y;
    f32 z = t->locus.z;
    f32 lux  = 0.97f + 0.05f * (heros_pili(t->x, t->y, XI) - 1.0f)
        + 0.06f * (_nubes((f32)t->x * 0.2f + 40.0f, (f32)t->y * 0.2f
            + 40.0f, V) - 0.5f);
    f32 rosa = 0.0f;

    si (genus == (i32)P_CUTIS)
    {
        f32 dz = z - 0.245f;
        f32 dy = y - 2.965f;

        /* rostrum et genae rosea */
        rosa  = (z - 0.36f) * 6.0f;
        rosa  = rosa < 0.0f ? 0.0f : rosa > 0.85f ? 0.85f : rosa;
        dz    = 0.50f * (1.0f - (dz * dz + dy * dy) * 210.0f);
        rosa  = x > 0.08f && dz > rosa ? dz : rosa;
        dz    = z - 0.468f;
        dy    = y - 2.890f;
        si (x > 0.030f && dz * dz + dy * dy * 2.2f < 0.00045f)
        {
            heros_tingere(rgb, 92.0f, 52.0f, 56.0f, 1.0f);
            redde;
        }
    }
    heros_tingere(rgb, _miscere(240.0f, 238.0f, rosa), _miscere(236.0f,
        176.0f, rosa), _miscere(236.0f, 172.0f, rosa), lux);
}

hic_manens constans character* constans BELLIS[] = {
    ".......PpP.....",
    "......PpcpP....",
    "......pcccp....",
    "......PpcpP....",
    ".PpP...PpP.....",
    "PpcpP...g......",
    "pcccp...g.PpP..",
    "PpcpP..g.PpcpP.",
    ".PpP...g.pcccp.",
    "..g....g.PpcpP.",
    "...g..g...PpP..",
    "...d..g...g....",
    "....g.g..g..GG.",
    ".GGg.gg.g.gGg..",
    "...gGgdgggg....",
    ".....gGggGg....",
    "..GGGgggGggGGG.",
    ".gg..dgGgd...gg",
    "....dG.g.Gd....",
    "....g..g..g....",
    NIHIL
};

hic_manens constans character* constans DIANTHUS[] = {
    "...........qPp...",
    "..........pPPPp..",
    "..........qpPpq..",
    "..qPp......qpq...",
    ".pPPPp......g....",
    ".qpPpq.....g.....",
    "..qpq......g.qPp.",
    "...g..qPp.g.pPPPp",
    "...g.pPPPpg.qpPpq",
    "....gqpPpqg..qpq.",
    "....g.qpq.g..g...",
    ".....g.g.g..g....",
    "..G..d.g.g.d..G..",
    "...G..dgggd..G...",
    "...gGg.ggg.gGg...",
    ".....ggGGGgg.....",
    "...ggd.gGg.dgg...",
    ".gGd...gGg...dGg.",
    "Gg....dg.gd....gG",
    "......g...g......",
    NIHIL
};

hic_manens constans character* constans GRAMEN[] = {
    ".....G.....",
    "..G..g...G.",
    "..g..g..Gg.",
    "...g.G..g..",
    ".G.g.g.Gg..",
    "..gGg.gg..G",
    "...gg.gg.Gg",
    "....gGg.gg.",
    ".....gGgg..",
    ".....ggg...",
    NIHIL
};

hic_manens constans character* constans LILIUM[] = {
    "..........P..P.",
    "..........pcp..",
    ".........Ppcp..",
    "..........p.pP.",
    ".P..P......g...",
    "..pcp.....g....",
    ".Ppcp.....g....",
    "..p.pP...g.....",
    "....g..P..P....",
    "....g...pcp....",
    ".....g.Ppcp....",
    ".G...d..p.pP.G.",
    ".gG..g.g.g..Gg.",
    "..gG..ggg..Gg..",
    "...gGg.g.gGg...",
    ".....gGgGg.....",
    "....dggGggd....",
    "...Gg..g..gG...",
    "..G....g....G..",
    NIHIL
};

hic_manens constans character* constans RACEMUS[] = {
    "......Pp.......",
    "......qp.......",
    "...Pp.g..Pp....",
    "...qp.g..qp....",
    "....g.gPpg.....",
    ".Pp..ggqg......",
    ".qpg..g...Pp...",
    "...gPpg..gqp...",
    "....qpg.g...Pp.",
    ".Pp..ggg...gqp.",
    ".qpgg.g..gg....",
    "....gggGg...G..",
    ".GGg.dgg.gGG...",
    "...gGgggGg.....",
    "....dgGgd......",
    "..GGg.g.gGG....",
    ".Gg..dg...gG...",
    ".....g.g.......",
    NIHIL
};

hic_manens constans character* constans ROSULA[] = {
    "......Pp......",
    "......qp......",
    ".Pp....g......",
    ".qp....g...Pp.",
    "..g.Pp.g...qp.",
    "..d.qp.g..g...",
    "...g.g.g.g.Pp.",
    "....dg.g.g.qp.",
    ".GGg..ggg.gGG.",
    "GgggGg.g.gGggG",
    ".dd.ggGgGgg.dd",
    "..GGggGgGggGG.",
    ".Ggdd.gGg.ddgG",
    ".....Gg.gG....",
    NIHIL
};

hic_manens constans character* constans SPICA[] = {
    "........P....",
    ".......pP....",
    ".......qp....",
    "......pPp....",
    "..P....qpP...",
    ".pP...pPg....",
    ".qp....gp....",
    "pPp..G.g...P.",
    ".qpP.g.g..pP.",
    ".pg..gg...qp.",
    "..gp.gg..pPp.",
    "..d..g....qp.",
    "...g.g...gg..",
    ".GG.g.g.g.GG.",
    "..gGgggGggg..",
    "...dggGggd...",
    "..GGggGgggGG.",
    ".Gg..dgd..gG.",
    ".....g.g.....",
    NIHIL
};

/* quid pictor telae sciat */
nomen structura {
    i32 semen;
    b32 ex_loco;   /* altitudo ex loco: tela oblique secta */
} Tela;

#define HERBARUM         VII
#define CELLAE_LATITUDO  XIV
#define CELLAE_ALTITUDO  XVI

/* Mille flores (tapete Unicornis captivi): herbae totae cum caulibus
 * foliisque, in cancello paulo turbato; inferior superiorem tegit.
 * Notae: q p P petala, d g G folia, c medium. Redde: nota aut '.' */
interior character
_herbam_quaerere (
    s32  x,
    s32  y,
    i32  semen,
    i32* sors)
{
    hic_manens constans character* constans* constans HERBAE[HERBARUM]
        = { DIANTHUS, BELLIS, RACEMUS, LILIUM, ROSULA, SPICA, GRAMEN };
    s32 cx = (x + 8192) / (s32)CELLAE_LATITUDO;
    s32 a;
    s32 b;

    per (b = II; b >= ZEPHYRUM; b--)
    {
        per (a = -I; a <= I; a++)
        {
            constans character* constans* herba;
            /* columna quaeque suo casu descendit, ne ordines fiant */
            s32 alta = y + 8192 + (s32)(heros_sors(cx + a, -I, semen)
                % CELLAE_ALTITUDO);
            s32 cy    = alta / (s32)CELLAE_ALTITUDO;
            i32 h     = heros_sors(cx + a, cy + b, semen);
            i32 m     = heros_sors(cx + a, cy + b, semen + I);
            s32 imum  = (cy + b) * (s32)CELLAE_ALTITUDO + (s32)(m % IX);
            s32 ordo;
            s32 columna;
            s32 latitudo;
            s32 altitudo = ZEPHYRUM;

            herba = HERBAE[h % HERBARUM];
            dum (herba[altitudo])
            {
                altitudo++;
            }
            latitudo  = (s32)strlen(herba[ZEPHYRUM]);
            ordo      = alta - imum + altitudo;
            columna   = x + 8192 - (cx + a) * (s32)CELLAE_LATITUDO
                - (s32)((m / IX) % VIII) + latitudo / (s32)II - (s32)IV;
            si (m & CXXVIII)
            {
                columna = latitudo - I - columna;
            }
            si (   ordo >= ZEPHYRUM && ordo < altitudo
                && columna >= ZEPHYRUM && columna < latitudo
                && herba[ordo][columna] != '.')
            {
                *sors = heros_sors(cx + a, cy + b, semen + II);
                redde herba[ordo][columna];
            }
        }
    }
    redde '.';
}

interior vacuum
_togam_pingere (
    constans IncolaTexellum* t,
                         i8* rgb)
{
    /* petala: umbra, medium, lumen; ruber, roseus, eburneus, flavus,
     * caeruleus */
    hic_manens constans f32 PETALA[V][III][III] = {
        { { 96.0f, 30.0f, 34.0f }, { 148.0f, 50.0f, 48.0f },
          { 184.0f, 88.0f, 76.0f } },
        { { 122.0f, 66.0f, 54.0f }, { 174.0f, 108.0f, 86.0f },
          { 204.0f, 150.0f, 122.0f } },
        { { 122.0f, 108.0f, 72.0f }, { 172.0f, 156.0f, 110.0f },
          { 206.0f, 194.0f, 152.0f } },
        { { 126.0f, 84.0f, 34.0f }, { 172.0f, 128.0f, 56.0f },
          { 202.0f, 166.0f, 92.0f } },
        { { 38.0f, 60.0f, 80.0f }, { 66.0f, 96.0f, 116.0f },
          { 112.0f, 138.0f, 146.0f } }
    };
    hic_manens constans f32 FOLIA[II][III][III] = {
        { { 28.0f, 44.0f, 34.0f }, { 50.0f, 70.0f, 44.0f },
          { 92.0f, 104.0f, 60.0f } },
        { { 24.0f, 43.0f, 43.0f }, { 38.0f, 64.0f, 58.0f },
          { 68.0f, 94.0f, 76.0f } }
    };
    hic_manens constans i8 COLORUM[XVI] = {
        ZEPHYRUM, I, II, ZEPHYRUM, I, II, III, ZEPHYRUM, I, II,
        ZEPHYRUM, IV, I, III, II, ZEPHYRUM
    };
    constans Tela* tela = (constans Tela*)t->notae;
     constans f32* color;
              f32  lux    = heros_granum(t->x, t->y, P_TOGA);
              i32  sors   = ZEPHYRUM;
              i32  semen  = LXXI + (tela ? tela->semen : ZEPHYRUM);
              s32  y     = tela && tela->ex_loco ? (s32)((TOGAE_SUMMUM
                  - t->locus.y) * TELAE_DENSITAS) : t->y;
       character c;

    si (t->locus.y < TOGAE_IMUM + 0.045f)
    {
        heros_tingere(rgb, 52.0f, 82.0f, 66.0f, lux);
        redde;
    }
    c = _herbam_quaerere(t->x, y, semen, &sors);
    si (c == '.')
    {
        /* herbae remotae, obscurae, lacunas implent */
        c = _herbam_quaerere(t->x + XL, y + XXV, semen + L, &sors);
        si (c != '.')
        {
            color = FOLIA[(sors >> IV) & I][ZEPHYRUM];
            heros_tingere(rgb, color[ZEPHYRUM], color[I], color[II], lux
                * (c == 'd' ? 0.72f : 0.94f));
            redde;
        }
    }
    commutatio (c)
    {
        casus 'q':
            color = PETALA[COLORUM[sors & XV]][ZEPHYRUM];
            frange;
        casus 'p':
            color = PETALA[COLORUM[sors & XV]][I];
            frange;
        casus 'P':
            color = PETALA[COLORUM[sors & XV]][II];
            frange;
        casus 'd':
            color = FOLIA[(sors >> IV) & I][ZEPHYRUM];
            frange;
        casus 'g':
            color = FOLIA[(sors >> IV) & I][I];
            frange;
        casus 'G':
            color = FOLIA[(sors >> IV) & I][II];
            frange;
        casus 'c':
            heros_tingere(rgb, 166.0f, 118.0f, 48.0f, lux);
            redde;
        ordinarius:
            heros_tingere(rgb, 15.0f, 24.0f, 25.0f, lux * (0.85f
                + 0.35f * _nubes((f32)t->x * 0.10f + 90.0f, (f32)t->y
                    * 0.06f + 90.0f, LXI)));
            redde;
    }
    heros_tingere(rgb, color[ZEPHYRUM], color[I], color[II], lux
        * 1.12f);
}

interior vacuum
_crinem_pingere (
    constans IncolaTexellum* t,
                         i8* rgb)
{
    hic_manens constans f32 ARCUS[COLORES][III] = {
        { 226.0f, 42.0f, 50.0f }, { 246.0f, 128.0f, 36.0f },
        { 252.0f, 208.0f, 36.0f }, { 52.0f, 172.0f, 82.0f },
        { 52.0f, 108.0f, 220.0f }, { 146.0f, 84.0f, 204.0f }
    };
    constans Crinis* c     = (constans Crinis*)t->notae;
                i32  fila  = c ? c->fila : VI;
                f32  lata  = (f32)(t->latitudo > ZEPHYRUM ? t->latitudo
                    : I);
                f32 u     = ((f32)t->x + 0.5f) / lata + 0.5f;
                i32 k;
                f32 m;

    u = u < 0.0f ? 0.0f : u > 0.999f ? 0.999f : u;
    u *= (f32)fila;
    k = (i32)u;
    m = u - (f32)k;
    k = (k + (c ? c->color : ZEPHYRUM)) % COLORES;
    /* filum quodque medio clarius; sulcus ubi texella sufficiunt */
    m  = 1.0f - _modulus(m - 0.5f) * 0.44f;
    heros_tingere(rgb, ARCUS[k][ZEPHYRUM], ARCUS[k][I], ARCUS[k][II], m
        * (0.94f + 0.14f * (heros_pili(t->x, t->y, XIX) - 0.8f)
            / 0.36f));
}

interior vacuum
_pingere (
             constans vacuum* ctx,
                         i32  genus,
     constans IncolaTexellum* t,
                          i8* rgb)
{
    s32 x    = t->x;
    s32 y    = t->y;
    f32 lux  = heros_granum(x, y, genus);

    (vacuum)ctx;
    commutatio (genus)
    {
        casus P_CUTIS:
        casus P_COLLUM:
        casus P_MEMBRUM:
            _cutem_pingere(genus, t, rgb);
            redde;
        casus P_ROSA:
            heros_tingere(rgb, 236.0f, 136.0f, 146.0f, lux);
            redde;
        casus P_OCULUS:
        {
            s32 h = y - (s32)(t->altitudo / II);

            si (h <= -I && h >= -II && x >= ZEPHYRUM && x <= I)
            {
                heros_tingere(rgb, 255.0f, 255.0f, 255.0f, 1.0f);
                redde;
            }
            si (   x * x + h * h >= V && x * x + h * h <= XIII
                && h > -II)
            {
                heros_tingere(rgb, 150.0f, 92.0f, 40.0f, lux);
                redde;
            }
            heros_tingere(rgb, 30.0f, 17.0f, 15.0f, 1.0f);
            redde;
        }
        casus P_CILIUM:
            heros_tingere(rgb, 34.0f, 24.0f, 26.0f, lux);
            redde;
        casus P_CORNU:
        {
            /* sulci cum anulis torti: columnae texturae */
            f32 u = ((f32)x / (f32)(t->latitudo > ZEPHYRUM ? t->latitudo
                : I) + 0.5f) * 3.0f;

            u    -= (f32)floor((f64)u);
            lux  *= u < 0.26f ? 0.66f : 0.90f + 0.14f * u;
            heros_tingere(rgb, 236.0f, 222.0f, 192.0f, lux);
            redde;
        }
        casus P_UNGULA:
            heros_tingere(rgb, 176.0f, 160.0f, 172.0f, lux * (0.92f
                + 0.10f * (f32)(y % II)));
            redde;
        casus P_CRINIS:
            _crinem_pingere(t, rgb);
            redde;
        casus P_AURUM:
            heros_tingere(rgb, 218.0f, 164.0f, 62.0f, lux * (0.80f
                + 0.36f * _nubes((f32)x * 0.6f + 20.0f, (f32)y * 0.6f
                    + 20.0f, VII)));
            redde;
        casus P_LIMBUS:
            /* reticulum aureum */
            lux *= (i32)(x + 8192) % IV == (i32)(y % II) * II ? 0.58f
                : 0.86f + 0.24f * (f32)((x + 8192) % II);
            heros_tingere(rgb, 214.0f, 160.0f, 62.0f, lux);
            redde;
        casus P_GEMMA:
            heros_tingere(rgb, 222.0f, 42.0f, 24.0f, x + y < (s32)(
                t->altitudo / III) ? 1.25f : 0.85f);
            redde;
        casus P_TOGA:
            _togam_pingere(t, rgb);
            redde;
        casus P_TOGA_INTUS:
            heros_tingere(rgb, 11.0f, 18.0f, 22.0f, lux);
            redde;
        casus P_ORA:
            heros_tingere(rgb, 62.0f, 100.0f, 84.0f, lux);
            redde;
        casus P_STELLA:
            heros_tingere(rgb, 248.0f, 196.0f, 88.0f, lux);
            redde;
        casus P_VIRGAE:
        {
            hic_manens constans f32 VIRGAE[IV][III] = {
                { 104.0f, 156.0f, 100.0f }, { 236.0f, 190.0f, 84.0f },
                { 234.0f, 122.0f, 36.0f }, { 236.0f, 190.0f, 84.0f }
            };
            f32 v = t->locus.y * 12.5f + (t->locus.z + _modulus(
                t->locus.x) - 0.42f) * 7.0f + 1.1f * _nubes((f32)x
                    * 0.14f + 30.0f, (f32)y * 0.14f + 30.0f, XXIII)
                + 400.0f;
            i32 k = (i32)v % IV;

            heros_tingere(rgb, VIRGAE[k][ZEPHYRUM], VIRGAE[k][I],
                VIRGAE[k][II], lux);
            redde;
        }
        casus P_PALLIUM:
        casus P_PALLIUM_INTUS:
        {
            /* rugae longae in pallio, arcus pendentes in cucullo */
            f32 a = t->locus.x;
            f32 v = t->notae ? t->locus.y * 52.0f - a * a * 62.0f
                + 4.0f * _nubes(a * 3.0f + 20.0f, t->locus.y * 4.0f
                    + 20.0f, XXXI)
                : a * 46.0f + 5.0f * _nubes(a * 4.0f + 20.0f,
                    t->locus.y * 1.4f + 20.0f, XXIX);

            lux *= 0.90f + 0.13f * (f32)sin((f64)v);
            si (genus == (i32)P_PALLIUM_INTUS)
            {
                lux *= 0.74f;
            }
            heros_tingere(rgb, 230.0f, 140.0f, 104.0f, lux);
            redde;
        }
        casus P_OS:
            heros_tingere(rgb, 150.0f, 92.0f, 90.0f, 1.0f);
            redde;
        ordinarius:   /* P_NEXUS */
            heros_tingere(rgb, 150.0f, 52.0f, 34.0f, y % II ? 1.15f
                : 0.80f);
            redde;
    }
}


/* ==================================================
 * Formae
 * ================================================== */

/* tubus per puncta (x y z radius); axis transversus sine torsione
 * sequitur, etiam ubi via retro flectitur */
interior vacuum
_fistulam (
         IncolaFabrica* f,
                   s32  articulus,
                   i32  genus,
          constans f32  (*p)[IV],
                   i32  numerus,
                   i32  latera)
{
          IncolaAnulus a[INCOLA_ORDINES_MAXIMI];
    StereometriaVector u = _v(1.0f, 0.0f, 0.0f);
                   i32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
              constans f32* q = p[k ? k - I : k];
              constans f32* r = p[k + I < numerus ? k + I : k];
        StereometriaVector  n = stereometria_normalizare(_v(r[ZEPHYRUM]
            - q[ZEPHYRUM], r[I] - q[I], r[II] - q[II]));

        u = stereometria_subtrahere(u, stereometria_scalare(n,
            stereometria_productum(u, n)));
        si (stereometria_longitudo(u) < 0.05f)
        {
            u = stereometria_crux(n, _v(0.0f, 0.0f, 1.0f));
        }
        u             = stereometria_normalizare(u);
        a[k].centrum  = _v(p[k][ZEPHYRUM], p[k][I], p[k][II]);
        a[k].u        = stereometria_scalare(u, p[k][III]);
        a[k].v        = stereometria_scalare(stereometria_crux(u, n),
            p[k][III]);
        a[k].dentes   = 0.0f;
    }
    incola_fabrica_anulos(f, articulus, genus, a, numerus, latera,
        -180.0f, 180.0f, NIHIL);
}

/* anuli horizontales in cancellum */
interior vacuum
_cancellare (
    constans HerosLinea* l,
                    i32  numerus,
                    f32  x,
                    i32  latera,
        IncolaCancellus* c)
{
    i32 o;
    i32 k;

    c->ordines   = numerus;
    c->columnae  = latera + I;
    per (o = ZEPHYRUM; o < numerus; o++)
    {
        c->centra[o] = _v(x, l[numerus / II].y, l[numerus / II].z);
        per (k = ZEPHYRUM; k <= latera; k++)
        {
            f64 a = (f64)((-180.0f + 360.0f * (f32)k / (f32)latera)
                * GRADUS);

            c->puncta[o][k] = _v(x + l[o].rx * (f32)sin(a), l[o].y,
                l[o].z + l[o].radius_z * (f32)cos(a));
        }
    }
}


/* ==================================================
 * Caput
 * ================================================== */

/* cincinnus: a radice foras arcu, deinde pendens, tortus */
interior vacuum
_cincinnum (
         IncolaFabrica* f,
                   s32  articulus,
    StereometriaVector  radix,
    StereometriaVector  foras,
                   f32  ambitus,
                   f32  casus_y,
                   f32  radius,
                   i32  semen)
{
    StereometriaVector w = stereometria_normalizare(stereometria_crux(
        foras, _v(0.0f, 1.0f, 0.0f)));
                Crinis c;
                   f32 p[XII][IV];
                   i32 k;

    c.color  = semen % COLORES;
    c.fila   = III;
    per (k = ZEPHYRUM; k < XII; k++)
    {
        f32 t = (f32)k / 11.0f;
        f64 a = (f64)(t * (11.0f + 2.0f * _casus(semen, III))
            + (f32)semen);
                       f32 r = 0.040f * (t < 0.25f ? t * 4.0f : 1.0f);
        StereometriaVector q = stereometria_addere(radix,
            stereometria_addere(stereometria_scalare(foras, ambitus
                * (f32)sin((f64)(t * 1.75f)) + r * (f32)cos(a)),
                stereometria_scalare(w, r * (f32)sin(a))));

        p[k][ZEPHYRUM]  = q.x;
        p[k][I]         = q.y + 0.10f * t * (1.0f - t) - casus_y * t
            * (0.35f + 0.65f * t);
        p[k][II]        = q.z;
        p[k][III]       = k == XI ? 0.0f : radius * (1.0f - 0.55f
            * t);
    }
    incola_fabrica_notare(f, &c);
    _fistulam(f, articulus, P_CRINIS, p, XII, V);
    incola_fabrica_notare(f, NIHIL);
}

interior vacuum
_oculum (
    IncolaFabrica* f,
              i32  latus)
{
    /* cilia: a angulo nasi ad tempus: u, v radix; u, v cuspis */
    hic_manens constans f32 CILIA[V][IV] = {
        { -0.030f, 0.056f, -0.052f, 0.098f },
        { -0.004f, 0.066f, -0.010f, 0.118f },
        { 0.022f, 0.060f, 0.040f, 0.114f },
        { 0.042f, 0.042f, 0.080f, 0.088f },
        { 0.054f, 0.018f, 0.098f, 0.046f }
    };
                   f32 s      = latus ? -1.0f : 1.0f;
                   s32 nodus  = (s32)(HEROIS_OCULUS_SINISTER + latus);
    StereometriaVector w      = stereometria_normalizare(_v(s * 0.76f,
        0.10f, 0.64f));
    /* retro, ad tempus */
    StereometriaVector u = stereometria_normalizare(_v(s * 0.64f, 0.0f,
        -0.76f));
    StereometriaVector v = _v(0.0f, 1.0f, 0.0f);
    StereometriaVector o = _v(s * 0.166f, 3.080f, 0.178f);
    StereometriaVector via[VI];
                   f32 radii[VI];
                   i32 k;

    incola_fabrica_cardinem_ponere(f, nodus, o);
    incola_fabrica_globum(f, nodus, P_OCULUS, o, stereometria_scalare(u,
        s * -0.056f), stereometria_scalare(v, 0.064f),
        stereometria_scalare(w, 0.036f), XII, NIHIL);
    /* palpebra superior */
    per (k = ZEPHYRUM; k < VI; k++)
    {
        f64 a = (f64)((-78.0f + 36.0f * (f32)k) * GRADUS);

        via[k] = stereometria_addere(stereometria_addere(o,
            stereometria_scalare(w, 0.014f)), stereometria_addere(
                stereometria_scalare(u, 0.058f * (f32)sin(a)),
                stereometria_scalare(v, 0.066f * (f32)cos(a))));
        radii[k] = k == ZEPHYRUM || k == V ? 0.006f : 0.014f;
    }
    heros_tubum(f, HEROIS_CAPUT, P_CILIUM, via, radii, VI, V, NIHIL);
    per (k = ZEPHYRUM; k < V; k++)
    {
        constans f32* c = CILIA[k];

        via[ZEPHYRUM] = stereometria_addere(stereometria_addere(o,
            stereometria_scalare(w, 0.012f)), stereometria_addere(
                stereometria_scalare(u, c[ZEPHYRUM]),
                stereometria_scalare(v, c[I])));
        via[I] = stereometria_addere(stereometria_addere(o,
            stereometria_scalare(w, 0.046f)), stereometria_addere(
                stereometria_scalare(u, c[II]), stereometria_scalare(v,
                    c[III])));
        radii[ZEPHYRUM]  = 0.011f;
        radii[I]         = 0.0f;
        heros_tubum(f, HEROIS_CAPUT, P_CILIUM, via, radii, II, IV,
            NIHIL);
    }
}

interior vacuum
_aurem (
    IncolaFabrica* f,
              i32  latus)
{
    /* t, latitudo, crassitudo */
    hic_manens constans f32 AURIS[VII][III] = {
        { -0.06f, 0.050f, 0.040f }, { 0.12f, 0.068f, 0.046f },
        { 0.34f, 0.082f, 0.042f }, { 0.58f, 0.070f, 0.032f },
        { 0.80f, 0.044f, 0.022f }, { 0.94f, 0.018f, 0.012f },
        { 1.00f, 0.0f, 0.0f }
    };
                   f32 s      = latus ? -1.0f : 1.0f;
                   s32 nodus  = (s32)(HEROIS_AURIS_SINISTRA + latus);
    StereometriaVector o      = _v(s * 0.150f, 3.225f, -0.010f);
    StereometriaVector axis   = stereometria_normalizare(_v(s * 0.50f,
        0.90f, -0.02f));
    StereometriaVector n = stereometria_normalizare(_v(s * 0.34f, 0.0f,
        1.0f));
    StereometriaVector u;
          IncolaAnulus a[VII];
                   i32 j;
                   i32 k;

    u = stereometria_normalizare(stereometria_crux(axis, n));
    n = stereometria_crux(u, axis);
    incola_fabrica_cardinem_ponere(f, nodus, o);
    per (j = ZEPHYRUM; j < II; j++)
    {
        /* testa, deinde cavum roseum ante eam */
        f32 m = j ? 0.66f : 1.0f;

        per (k = ZEPHYRUM; k < VII; k++)
        {
            f32 t = j ? 0.08f + AURIS[k][ZEPHYRUM] * 0.78f
                : AURIS[k][ZEPHYRUM];

            a[k].centrum = stereometria_addere(stereometria_addere(o,
                stereometria_scalare(axis, 0.300f * t)),
                stereometria_scalare(n, j ? 0.020f : 0.0f));
            a[k].u       = stereometria_scalare(u, AURIS[k][I] * m);
            a[k].v       = stereometria_scalare(n, AURIS[k][II] * 0.9f);
            a[k].dentes  = 0.0f;
        }
        incola_fabrica_anulos(f, nodus, j ? P_ROSA : P_CUTIS, a, VII,
            XII, -180.0f, 180.0f, NIHIL);
    }
}

/* anuli tres lobi habent et gradatim vertuntur: funis tortus */
interior vacuum
_cornu (
    IncolaFabrica* f)
{
    StereometriaVector o     = _v(0.0f, 3.190f, 0.130f);
    StereometriaVector axis  = stereometria_normalizare(_v(0.0f, 0.88f,
        0.47f));
    StereometriaVector x = _v(1.0f, 0.0f, 0.0f);
    StereometriaVector z = stereometria_crux(x, axis);
       IncolaCancellus c;
                   i32 k;
                   i32 j;

    c.ordines   = XVI;
    c.columnae  = XIII;
    per (k = ZEPHYRUM; k < XVI; k++)
    {
        f32 t = (f32)k / 15.0f;
        f32 r = 0.058f * (1.0f - t) + 0.004f * (1.0f - t);
        StereometriaVector m = stereometria_addere(o,
            stereometria_scalare(axis, 0.680f * t));

        c.centra[k] = stereometria_addere(o, stereometria_scalare(axis,
            0.25f));
        per (j = ZEPHYRUM; j < XIII; j++)
        {
            f64 a = (f64)((30.0f * (f32)j + 46.0f * (f32)k) * GRADUS);
            f32 q = r * (j % IV == ZEPHYRUM ? 0.74f : j % IV == II
                ? 1.06f : 0.98f);

            c.puncta[k][j] = stereometria_addere(m, stereometria_addere(
                stereometria_scalare(x, q * (f32)sin(a)),
                stereometria_scalare(z, q * (f32)cos(a))));
        }
    }
    incola_fabrica_cancellum(f, HEROIS_CAPUT, P_CORNU, &c, NIHIL);
}

/* fila crassa quae occiput tegunt et ad nucem sinistram confluunt */
interior vacuum
_comam (
    IncolaFabrica* f)
{
    hic_manens constans f32 RADICES[VIII][III] = {
        { -0.165f, 3.040f, -0.070f }, { -0.160f, 3.150f, -0.060f },
        { -0.125f, 3.245f, -0.050f }, { -0.060f, 3.300f, -0.050f },
        { 0.020f, 3.305f, -0.050f }, { 0.095f, 3.275f, -0.050f },
        { 0.150f, 3.190f, -0.060f }, { 0.165f, 3.080f, -0.070f }
    };
    StereometriaVector ad      = _v(0.150f, 2.830f, -0.215f);
    StereometriaVector medium  = _v(0.0f, 3.060f, -0.060f);
                Crinis c;
                   i32 k;
                   i32 j;

    c.color  = ZEPHYRUM;
    c.fila   = XII;
    incola_fabrica_notare(f, &c);
    heros_globum(f, HEROIS_CAPUT, P_CRINIS, 0.0f, 3.130f, -0.095f,
        0.185f, 0.190f, 0.150f, XVI, NIHIL);
    per (k = ZEPHYRUM; k < VIII; k++)
    {
        StereometriaVector a = _v(RADICES[k][ZEPHYRUM], RADICES[k][I],
            RADICES[k][II]);
                       f32 p[IX][IV];

        per (j = ZEPHYRUM; j < IX; j++)
        {
                           f32 t = (f32)j / 8.0f;
            StereometriaVector q = stereometria_miscere(a, ad, t);
            StereometriaVector d = stereometria_subtrahere(q, medium);
                           f32 l;

            /* super calvam: a medio foras ad radium eius */
            d.z  -= 0.10f * (f32)sin((f64)(t * STEREOMETRIA_PI));
            l    = stereometria_longitudo(d);
            q    = stereometria_addere(medium, stereometria_scalare(d,
                (t < 0.72f && l < 0.215f ? 0.215f : l) / l));
            p[j][ZEPHYRUM]  = q.x;
            p[j][I]         = q.y;
            p[j][II]        = q.z;
            p[j][III]       = j == ZEPHYRUM || j == VIII ? 0.0f
                : 0.034f + 0.034f * (f32)sin((f64)(t
                    * STEREOMETRIA_PI));
        }
        c.color  = k;
        c.fila   = IV;
        _fistulam(f, HEROIS_CAPUT, P_CRINIS, p, IX, VII);
    }
    incola_fabrica_notare(f, NIHIL);
    /* cincinni circa frontem */
    per (k = ZEPHYRUM; k < XVII; k++)
    {
                       f32 g = -104.0f + 13.0f * (f32)k;
                       f64 a = (f64)(g * GRADUS);
                       f32 s = (f32)sin(a);
                       f32 q = (f32)cos(a);
        StereometriaVector foras = stereometria_normalizare(_v(s, 0.0f,
            q * 1.1f + 0.1f));

        /* super oculos breviores */
        _cincinnum(f, HEROIS_CAPUT, _v(0.105f * s, 3.255f, 0.050f
            + 0.075f * q), foras, (_modulus(g) < 30.0f ? 0.255f
                : 0.175f) + 0.030f * _casus(k, XVII), (_modulus(g)
                    > 24.0f
                    && _modulus(g) < 80.0f ? 0.085f : 0.165f) + 0.045f
                * _casus(k, XXIII) + (_modulus(g) < 24.0f ? 0.03f
                    : 0.0f), 0.038f, k * V + II);
    }
    /* ad genas longiores */
    _cincinnum(f, HEROIS_CAPUT, _v(0.165f, 3.130f, -0.030f), _v(0.90f,
        0.0f, 0.42f), 0.060f, 0.360f, 0.026f, VIII);
    _cincinnum(f, HEROIS_CAPUT, _v(-0.165f, 3.130f, -0.030f), _v(-0.90f,
        0.0f, 0.42f), 0.060f, 0.330f, 0.026f, XV);
    _cincinnum(f, HEROIS_CAPUT, _v(0.080f, 2.960f, -0.230f), _v(0.55f,
        0.0f, -0.83f), 0.170f, 0.020f, 0.020f, XXI);
}

interior vacuum
_caput (
    IncolaFabrica* f)
{
    hic_manens constans HerosLinea COLLUM[VIII] = {
        { 3.080f, 0.0f, 0.0f, -0.030f }, { 3.040f, 0.125f, 0.150f,
            -0.030f },
        { 2.900f, 0.132f, 0.158f, -0.030f }, { 2.760f, 0.134f, 0.158f,
            -0.022f },
        { 2.640f, 0.148f, 0.165f, -0.008f }, { 2.540f, 0.185f, 0.180f,
            0.004f },
        { 2.440f, 0.235f, 0.190f, 0.010f }, { 2.430f, 0.0f, 0.0f,
            0.010f }
    };
    /* ab occipite ad nasum: z, y, rx, ry */
    hic_manens constans f32 CRANIUM[XII][IV] = {
        { -0.200f, 3.110f, 0.0f, 0.0f }, { -0.170f, 3.110f, 0.100f,
            0.110f },
        { -0.060f, 3.100f, 0.172f, 0.185f }, { 0.060f, 3.072f, 0.198f,
            0.212f },
        { 0.155f, 3.034f, 0.192f, 0.205f }, { 0.240f, 2.984f, 0.162f,
            0.170f },
        { 0.318f, 2.934f, 0.134f, 0.144f }, { 0.386f, 2.896f, 0.122f,
            0.122f },
        { 0.446f, 2.868f, 0.122f, 0.114f }, { 0.498f, 2.850f, 0.104f,
            0.096f },
        { 0.530f, 2.840f, 0.060f, 0.058f }, { 0.541f, 2.838f, 0.0f,
            0.0f }
    };
    /* ordo cranii, altitudo in radiis */
    hic_manens constans f32 RISUS[V] = {
        -0.46f, -0.52f, -0.46f, -0.34f, -0.12f
    };
    IncolaAnulus a[XII];
             i32 k;
             i32 j;

    heros_lineas(f, HEROIS_CAPUT, P_COLLUM, 0.0f, COLLUM, VIII, XVI,
        0.0f,
        NIHIL);
    per (k = ZEPHYRUM; k < XII; k++)
    {
        a[k].centrum  = _v(0.0f, CRANIUM[k][I], CRANIUM[k][ZEPHYRUM]);
        a[k].u        = _v(CRANIUM[k][II], 0.0f, 0.0f);
        a[k].v        = _v(0.0f, CRANIUM[k][III], 0.0f);
        a[k].dentes   = 0.0f;
    }
    incola_fabrica_anulos(f, HEROIS_CAPUT, P_CUTIS, a, XII, XX, -180.0f,
        180.0f, NIHIL);
    per (k = ZEPHYRUM; k < II; k++)
    {
        StereometriaVector via[V];
                       f32 radii[V];

        per (j = ZEPHYRUM; j < V; j++)
        {
            constans f32* c = CRANIUM[X - j];
                     f32  x = c[II] * (f32)sqrt((f64)(1.0f - RISUS[j]
                         * RISUS[j]));

            via[j] = _v(k ? -x : x, c[I] + RISUS[j] * c[III],
                c[ZEPHYRUM]);
            radii[j] = j == IV ? 0.002f : 0.006f;
        }
        heros_tubum(f, HEROIS_CAPUT, P_OS, via, radii, V, IV,
            NIHIL);
        _oculum(f, k);
        _aurem(f, k);
    }
    _cornu(f);
    _comam(f);
}

interior vacuum
_coronam (
    IncolaFabrica* f)
{
    /* altitudo columnarum ad cuspides, radius ibi */
    StereometriaVector o = _v(0.0f, 3.290f, -0.120f);
       IncolaCancellus c[II];
       IncolaCancellus ora;
           IncolaRegio regio;
                   i32 k;
                   i32 j;
                   i32 q;

    memset(&regio, ZEPHYRUM, magnitudo(regio));
    incola_fabrica_cardinem_ponere(f, HEROIS_PILLEUS, o);
    per (q = ZEPHYRUM; q < II; q++)
    {
        c[q].ordines   = III;
        c[q].columnae  = XVII;
        per (j = ZEPHYRUM; j < III; j++)
        {
            per (k = ZEPHYRUM; k < XVII; k++)
            {
                f64 a = (f64)(22.5f * (f32)k * GRADUS);
                f32 h = j == II ? 0.0f : j == I ? 0.062f : k % II
                    ? 0.082f : k % IV ? 0.150f : 0.185f;
                f32 r = 0.132f + h * 0.14f - (q ? 0.012f : 0.0f);

                c[q].puncta[j][k] = stereometria_addere(o, _v(r
                    * (f32)sin(a), h, r * (f32)cos(a)));
            }
            /* intus: pars antica et postica inter se spectant, ergo
             * centrum longe supra */
            c[q].centra[j] = q ? _v(0.0f, o.y, o.z) : _v(0.0f, o.y,
                o.z);
        }
    }
    incola_fabrica_cancellum(f, HEROIS_PILLEUS, P_LIMBUS, &c[ZEPHYRUM],
        NIHIL);
    /* facies interior quattuor partibus, quaeque centro ultra se */
    per (q = ZEPHYRUM; q < IV; q++)
    {
        IncolaCancellus d;
                    f64 a = (f64)((90.0f * (f32)q + 45.0f) * GRADUS);

        d.ordines   = III;
        d.columnae  = V;
        per (j = ZEPHYRUM; j < III; j++)
        {
            d.centra[j] = _v(ULTRA * (f32)sin(a), o.y, o.z + ULTRA
                * (f32)cos(a));
            per (k = ZEPHYRUM; k < V; k++)
            {
                d.puncta[j][k] = c[I].puncta[j][q * IV + k];
            }
        }
        incola_fabrica_cancellum(f, HEROIS_PILLEUS, P_AURUM, &d, NIHIL);
    }
    /* margo superior */
    ora.ordines   = II;
    ora.columnae  = XVII;
    per (k = ZEPHYRUM; k < XVII; k++)
    {
        ora.puncta[ZEPHYRUM][k]  = c[ZEPHYRUM].puncta[ZEPHYRUM][k];
        ora.puncta[I][k]         = c[I].puncta[ZEPHYRUM][k];
        si (k < XVI && k % II == ZEPHYRUM)
        {
            StereometriaVector p = ora.puncta[ZEPHYRUM][k];

            heros_globum(f, HEROIS_PILLEUS, P_AURUM, p.x, p.y + 0.008f,
                p.z, 0.019f, 0.019f, 0.019f, VI, &regio);
        }
    }
    ora.centra[ZEPHYRUM]  = _v(0.0f, -ULTRA, 0.0f);
    ora.centra[I]         = ora.centra[ZEPHYRUM];
    incola_fabrica_cancellum(f, HEROIS_PILLEUS, P_AURUM, &ora, NIHIL);
    {
        StereometriaVector p = stereometria_addere(o, _v(0.0f, 0.062f,
            0.142f));

        heros_bullam(f, HEROIS_PILLEUS, P_AURUM, p, _v(0.0f, 0.0f,
            1.0f), 0.036f, NIHIL);
        heros_globum(f, HEROIS_PILLEUS, P_GEMMA, p.x, p.y, p.z + 0.012f,
            0.024f, 0.027f, 0.018f, VIII, NIHIL);
    }
}


/* ==================================================
 * Toga
 * ================================================== */

/* tela florida, subtilior ceteris; @semen: aliae herbae */
interior vacuum
_telam (
               IncolaFabrica* f,
                         s32  articulus,
    constans IncolaCancellus* c,
                         i32  semen,
                         b32  ex_loco)
{
    Tela tela;

    tela.semen    = semen;
    tela.ex_loco  = ex_loco;
    incola_fabrica_densare(f, TELAE_DENSITAS);
    incola_fabrica_notare(f, &tela);
    incola_fabrica_cancellum(f, articulus, P_TOGA, c, NIHIL);
    incola_fabrica_notare(f, NIHIL);
    incola_fabrica_densare(f, INCOLA_DENSITAS);
}

interior vacuum
_truncum (
    IncolaFabrica* f)
{
    hic_manens constans HerosLinea TORSUS[IX] = {
        { 2.470f, 0.0f, 0.0f, 0.0f }, { 2.462f, 0.315f, 0.212f, 0.0f },
        { 2.400f, 0.342f, 0.244f, 0.0f }, { 2.270f, 0.348f, 0.272f,
            0.0f },
        { 2.120f, 0.336f, 0.276f, 0.0f }, { 1.990f, 0.318f, 0.262f,
            0.0f },
        { 1.900f, 0.322f, 0.262f, 0.0f }, { 1.800f, 0.325f, 0.262f,
            0.0f },
        { 1.790f, 0.0f, 0.0f, 0.0f }
    };
    hic_manens constans HerosLinea LIMBUS[IV] = {
        { 2.474f, 0.300f, 0.200f, 0.0f }, { 2.474f, 0.328f, 0.226f,
            0.0f },
        { 2.405f, 0.354f, 0.257f, 0.0f }, { 2.400f, 0.330f, 0.235f,
            0.0f }
    };
    IncolaCancellus c;

    _cancellare(TORSUS, IX, 0.0f, XX, &c);
    _telam(f, HEROIS_CORPUS, &c, I, FALSUM);
    heros_lineas(f, HEROIS_CORPUS, P_LIMBUS, 0.0f, LIMBUS, IV, XX, 0.0f,
        NIHIL);
}

interior vacuum
_cingulum (
    IncolaFabrica* f)
{
    hic_manens constans HerosLinea ZONA[V] = {
        { 1.990f, 0.300f, 0.246f, 0.0f }, { 1.992f, 0.340f, 0.282f,
            0.0f },
        { 1.930f, 0.350f, 0.292f, 0.0f }, { 1.872f, 0.352f, 0.294f,
            0.0f },
        { 1.870f, 0.300f, 0.246f, 0.0f }
    };

    heros_lineas(f, HEROIS_CORPUS, P_LIMBUS, 0.0f, ZONA, V, XX, 0.0f,
        NIHIL);
    heros_bullam(f, HEROIS_CORPUS, P_AURUM, _v(0.0f, 1.932f, 0.290f),
        _v(0.0f, 0.0f, 1.0f), 0.062f, NIHIL);
    heros_globum(f, HEROIS_CORPUS, P_GEMMA, 0.0f, 1.932f, 0.312f,
        0.036f, 0.042f, 0.022f, X, NIHIL);
}

StereometriaVector
heros_unicornis_toga (
    i32 plaga,
    i32 ordo,
    i32 columna)
{
    f32 u     = (f32)ordo / (f32)(TOGAE_ORDINES - I);
    f32 y     = TOGAE_SUMMUM - (TOGAE_SUMMUM - TOGAE_IMUM) * u;
    f32 t     = (f32)pow((f64)u, 1.02);
    f32 ruga  = 0.016f + 0.030f * u;
    f64 a    = (f64)(((f32)plaga * 90.0f - 45.0f + (f32)columna
        * 11.25f) * GRADUS);
    f32 q    = columna % II ? 1.0f - ruga : 1.0f + ruga;

    redde _v((0.322f + 0.418f * t) * q * (f32)sin(a), y, -0.085f * u
        + (0.264f + 0.386f * t) * q * (f32)cos(a));
}

interior vacuum
_togam (
    IncolaFabrica* f)
{
    hic_manens constans s32 NODI[IV] = {
        (s32)HEROIS_STOLA_ANTERIOR, (s32)HEROIS_LACINIA_SINISTRA,
        (s32)HEROIS_STOLA_POSTERIOR, (s32)HEROIS_LACINIA_DEXTRA
    };
    IncolaCancellus extra;
    IncolaCancellus intus;
    IncolaCancellus ora;
        IncolaRegio regiones[II];
                i32 p;
                i32 o;
                i32 k;

    memset(regiones, ZEPHYRUM, magnitudo(regiones));
    extra.ordines   = TOGAE_ORDINES;
    extra.columnae  = TOGAE_LATERA + I;
    intus.ordines   = TOGAE_ORDINES;
    intus.columnae  = TOGAE_LATERA + I;
    ora.ordines     = II;
    ora.columnae    = TOGAE_LATERA + I;
    per (p = ZEPHYRUM; p < IV; p++)
    {
        f64 g = (f64)((f32)p * 90.0f * GRADUS);

        per (o = ZEPHYRUM; o < TOGAE_ORDINES; o++)
        {
            f32 u = (f32)o / (f32)(TOGAE_ORDINES - I);
            f32 y = TOGAE_SUMMUM - (TOGAE_SUMMUM - TOGAE_IMUM) * u;
            f32 z = -0.085f * u;

            extra.centra[o]  = _v(0.0f, y, z);
            intus.centra[o]  = _v(ULTRA * (f32)sin(g), y, ULTRA
                * (f32)cos(g));
            per (k = ZEPHYRUM; k <= TOGAE_LATERA; k++)
            {
                f64 a = (f64)(((f32)p * 90.0f - 45.0f + (f32)k
                    * 11.25f) * GRADUS);
                f32 s = (f32)sin(a);
                f32 c = (f32)cos(a);
                f32 h = o + I == TOGAE_ORDINES ? (k % II ? 0.022f
                    : 0.0f) : 0.0f;

                StereometriaVector r = heros_unicornis_toga(p, o, k);

                r.y                 += h;
                extra.puncta[o][k]  = r;
                intus.puncta[o][k] = _v(r.x - 0.022f * s, r.y, r.z
                    - 0.022f * c);
            }
        }
        ora.centra[ZEPHYRUM]  = _v(0.0f, ULTRA, 0.0f);
        ora.centra[I]         = ora.centra[ZEPHYRUM];
        per (k = ZEPHYRUM; k <= TOGAE_LATERA; k++)
        {
            ora.puncta[ZEPHYRUM][k]  = extra.puncta[TOGAE_ORDINES
                - I][k];
            ora.puncta[I][k]         = intus.puncta[TOGAE_ORDINES
                - I][k];
        }
        _telam(f, NODI[p], &extra, p + II, FALSUM);
        incola_fabrica_cancellum(f, NODI[p], P_TOGA_INTUS, &intus,
            &regiones[ZEPHYRUM]);
        incola_fabrica_cancellum(f, NODI[p], P_ORA, &ora, &regiones[I]);
    }
}


/* ==================================================
 * Pallium
 * ================================================== */

/* syrma: y, z medii, dimidia latitudo, quantum orae antrorsum */
hic_manens constans f32 SYRMA[HEROIS_SYRMATIS_ORDINES][IV] = {
    { 2.420f, -0.270f, 0.310f, 0.090f },
    { 2.220f, -0.350f, 0.350f, 0.130f },
    { 1.980f, -0.420f, 0.340f, 0.120f },
    { 1.700f, -0.485f, 0.330f, 0.110f },
    { 1.400f, -0.560f, 0.335f, 0.105f },
    { 1.100f, -0.645f, 0.350f, 0.105f },
    { 0.800f, -0.735f, 0.385f, 0.110f },
    { 0.500f, -0.835f, 0.440f, 0.130f },
    { 0.240f, -0.960f, 0.490f, 0.140f },
    { 0.085f, -1.130f, 0.520f, 0.110f },
    { 0.040f, -1.340f, 0.500f, 0.050f },
    { 0.034f, -1.560f, 0.420f, -0.040f },
    { 0.030f, -1.740f, 0.260f, -0.120f }
};

StereometriaVector
heros_unicornis_syrma (
    f32 ordo,
    f32 latus)
{
    i32 o = ordo > 0.0f ? (i32)ordo : ZEPHYRUM;
    f32 q[IV];
    i32 k;

    o = o > HEROIS_SYRMATIS_ORDINES - II ? HEROIS_SYRMATIS_ORDINES - II
        : o;
    per (k = ZEPHYRUM; k < IV; k++)
    {
        q[k] = _miscere(SYRMA[o][k], SYRMA[o + I][k], ordo - (f32)o);
    }
    redde _v(q[II] * latus * (1.0f - 0.10f * latus * latus),
        q[ZEPHYRUM], q[I] + q[III] * latus * latus);
}

StereometriaVector
heros_unicornis_syrma_pendens (
    f32 ordo,
    f32 latus)
{
    /* ultimus ordo ante solum; deinde secundum declivitatem eandem */
          constans f32 limes  = 7.0f;
    StereometriaVector a      = heros_unicornis_syrma(ordo, latus);
    StereometriaVector b;
    StereometriaVector c;
                   f32 l = 0.0f;
                   i32 k;

    si (ordo <= limes)
    {
        redde a;
    }
    b = heros_unicornis_syrma(limes, 0.0f);
    per (k = (i32)limes; (f32)k < ordo; k++)
    {
        f32 o = (f32)(k + I) < ordo ? (f32)(k + I) : ordo;

        l += stereometria_longitudo(stereometria_subtrahere(
            heros_unicornis_syrma(o, 0.0f), heros_unicornis_syrma(
                (f32)k, 0.0f)));
    }
    c = stereometria_addere(b, stereometria_scalare(
        stereometria_normalizare(stereometria_subtrahere(b,
            heros_unicornis_syrma(limes - 1.0f, 0.0f))), l));
    c.x = a.x;
    c.z += 0.10f * latus * latus;
    redde c;
}

interior vacuum
_pallium (
    IncolaFabrica* f)
{
    /* cucullus: ab umeris ad cuspidem in tergo */
    hic_manens constans HerosPlaga CUCULLUS[VIII] = {
        { 2.560f, 0.225f, 0.205f, -0.010f, 50.0f, 310.0f },
        { 2.600f, 0.262f, 0.240f, -0.015f, 46.0f, 314.0f },
        { 2.560f, 0.360f, 0.290f, -0.015f, 42.0f, 318.0f },
        { 2.480f, 0.530f, 0.330f, -0.015f, 46.0f, 314.0f },
        { 2.350f, 0.600f, 0.355f, -0.020f, 64.0f, 296.0f },
        { 2.180f, 0.580f, 0.400f, -0.025f, 108.0f, 252.0f },
        { 2.010f, 0.540f, 0.450f, -0.030f, 139.0f, 221.0f },
        { 1.800f, 0.480f, 0.490f, -0.035f, 174.0f, 186.0f }
    };
    IncolaCancellus extra;
    IncolaCancellus intus;
    IncolaCancellus ora;
        IncolaRegio regio;
                i32 o;
                i32 k;

    memset(&regio, ZEPHYRUM, magnitudo(regio));
    incola_fabrica_notare(f, CUCULLUS);
    heros_pannum(f, HEROIS_CORPUS, P_PALLIUM, P_PALLIUM_INTUS, CUCULLUS,
        VIII, XXII, 0.026f, FALSUM);
    incola_fabrica_notare(f, NIHIL);

    extra.ordines   = XIII;
    extra.columnae  = XIII;
    intus.ordines   = XIII;
    intus.columnae  = XIII;
    per (o = ZEPHYRUM; o < XIII; o++)
    {
        f32 m = o < IX ? 0.0f : (f32)(o - VIII) / 4.0f;
        /* ab verticali ad planum: crassitudo et rugae vertuntur */
        StereometriaVector n = stereometria_normalizare(_v(0.0f,
            m * 1.4f
            + 0.15f, m - 1.05f));

        per (k = ZEPHYRUM; k < XIII; k++)
        {
            f32 s = (f32)k / 6.0f - 1.0f;
            f32 r = (k % II ? 0.022f : 0.0f) * (o ? 1.0f : 0.3f);
            StereometriaVector p = heros_unicornis_syrma((f32)o, s);

            extra.puncta[o][k] = stereometria_addere(p,
                stereometria_scalare(n, r + 0.016f));
            intus.puncta[o][k] = stereometria_addere(p,
                stereometria_scalare(n, r - 0.004f));
        }
        extra.centra[o] = _v(0.0f, 1.0f - m * 4.0f, 2.0f);
        intus.centra[o] = _v(0.0f, 2.0f, -ULTRA);
    }
    incola_fabrica_cancellum(f, HEROIS_PALLIUM, P_PALLIUM, &extra,
        NIHIL);
    incola_fabrica_cancellum(f, HEROIS_PALLIUM, P_PALLIUM_INTUS, &intus,
        NIHIL);
    /* orae: latus, ima, latus */
    per (k = ZEPHYRUM; k < III; k++)
    {
        i32 j;

        ora.ordines   = XIII;
        ora.columnae  = II;
        per (j = ZEPHYRUM; j < XIII; j++)
        {
            i32 a = k == I ? XII : j;
            i32 b = k == ZEPHYRUM ? ZEPHYRUM : k == I ? j : XII;

            ora.puncta[j][ZEPHYRUM]  = extra.puncta[a][b];
            ora.puncta[j][I]         = intus.puncta[a][b];
            ora.centra[j] = k == I ? _v(0.0f, 0.0f, ULTRA) : _v(k
                ? -ULTRA : ULTRA, 1.0f, 0.0f);
        }
        incola_fabrica_cancellum(f, HEROIS_PALLIUM, P_PALLIUM, &ora,
            NIHIL);
    }
    /* fibulae */
    per (k = ZEPHYRUM; k < II; k++)
    {
                       f32 s = k ? -1.0f : 1.0f;
        StereometriaVector n = stereometria_normalizare(_v(s * 0.42f,
            0.45f, 1.0f));
        StereometriaVector p = _v(s * 0.300f, 2.500f, 0.222f);
        StereometriaVector g = stereometria_addere(p,
            stereometria_scalare(n, 0.016f));

        heros_bullam(f, HEROIS_CORPUS, P_AURUM, p, n, 0.066f, &regio);
        heros_globum(f, HEROIS_CORPUS, P_GEMMA, g.x, g.y, g.z, 0.034f,
            0.034f, 0.030f, VIII, NIHIL);
    }
}


/* ==================================================
 * Membra
 * ================================================== */

/* Sinus manicae: tubus oblique sectus. Ora ad carpum foras et
 * antrorsum spectat, cuspis longa a tergo pendet */
interior vacuum
_sinum (
    IncolaFabrica* f,
              i32  latus)
{
    IncolaCancellus extra;
    IncolaCancellus intus;
    IncolaCancellus ora;
                s32 nodus  = (s32)(HEROIS_SINUS_SINISTER + latus);
                f32 s      = latus ? -1.0f : 1.0f;
                f32 h      = s * 0.42f;
                i32 o;
                i32 k;
                i32 q;

    extra.ordines   = SINUS_ORDINES;
    extra.columnae  = SINUS_LATERA + I;
    intus.ordines   = SINUS_ORDINES;
    intus.columnae  = SINUS_LATERA + I;
    per (k = ZEPHYRUM; k <= SINUS_LATERA; k++)
    {
        f32 g   = 18.0f * (f32)k;
        f64 a   = (f64)((g + 36.0f) * GRADUS);
        f32 sa  = s * (f32)sin(a);
        f32 ca  = (f32)cos(a);
        f32 im  = 1.600f - 1.100f * (f32)pow(0.5 - 0.5 * cos((f64)(g
            * GRADUS)), 1.5);

        per (o = ZEPHYRUM; o < SINUS_ORDINES; o++)
        {
            f32 u      = (f32)o / (f32)(SINUS_ORDINES - I);
            f32 y      = SINUS_SUMMUM + (im - SINUS_SUMMUM) * u;
            f32 m      = (SINUS_SUMMUM - y) / 1.45f;
            f32 rx     = 0.152f + 0.120f * m;
            f32 altum  = 0.172f + 0.130f * m;

            extra.puncta[o][k] = _v(h + s * 0.300f * m + rx * sa, y,
                altum * ca
                + 0.030f * m);
            intus.puncta[o][k] = _v(h + s * 0.300f * m + (rx
                - 0.016f) * sa,
                y, (altum - 0.016f) * ca + 0.030f * m);
        }
        ora.puncta[ZEPHYRUM][k]  = extra.puncta[SINUS_ORDINES - I][k];
        ora.puncta[I][k]         = intus.puncta[SINUS_ORDINES - I][k];
    }
    per (o = ZEPHYRUM; o < SINUS_ORDINES; o++)
    {
        extra.centra[o] = _v(h, 1.5f, 0.0f);
    }
    _telam(f, nodus, &extra, latus + VI, VERUM);
    per (q = ZEPHYRUM; q < IV; q++)
    {
        IncolaCancellus d;
                    f64 a = (f64)((90.0f * (f32)q + 45.0f + 36.0f)
                        * GRADUS);

        d.ordines   = SINUS_ORDINES;
        d.columnae  = VI;
        per (o = ZEPHYRUM; o < SINUS_ORDINES; o++)
        {
            d.centra[o] = _v(h + s * ULTRA * (f32)sin(a), 1.4f, ULTRA
                * (f32)cos(a));
            per (k = ZEPHYRUM; k < VI; k++)
            {
                d.puncta[o][k] = intus.puncta[o][q * V + k];
            }
        }
        incola_fabrica_cancellum(f, nodus, P_VIRGAE, &d, NIHIL);
    }
    ora.ordines           = II;
    ora.columnae          = SINUS_LATERA + I;
    ora.centra[ZEPHYRUM]  = _v(h, ULTRA, -ULTRA);
    ora.centra[I]         = ora.centra[ZEPHYRUM];
    incola_fabrica_cancellum(f, nodus, P_ORA, &ora, NIHIL);
}

interior vacuum
_bracchium (
    IncolaFabrica* f,
              i32  latus,
              i32  quid)
{
    hic_manens constans HerosLinea SUPERIOR[VII] = {
        { 2.500f, 0.0f, 0.0f, 0.0f }, { 2.475f, 0.078f, 0.084f, 0.0f },
        { 2.380f, 0.122f, 0.130f, 0.0f }, { 2.200f, 0.132f, 0.142f,
            0.0f },
        { 2.020f, 0.142f, 0.156f, 0.0f }, { 1.900f, 0.148f, 0.166f,
            0.0f },
        { 1.840f, 0.0f, 0.0f, 0.0f }
    };
    hic_manens constans HerosLinea CUBITUS[V] = {
        { 1.950f, 0.0f, 0.0f, 0.0f }, { 1.900f, 0.072f, 0.078f, 0.0f },
        { 1.720f, 0.066f, 0.072f, 0.0f }, { 1.540f, 0.052f, 0.060f,
            0.0f },
        { 1.480f, 0.0f, 0.0f, 0.0f }
    };
    s32 superior  = (s32)(HEROIS_BRACCHIUM_SINISTRUM + II * latus);
    s32 manus     = (s32)(HEROIS_MANUS_SINISTRA + latus);
    f32 s         = latus ? -1.0f : 1.0f;
    f32 h         = s * 0.42f;
    i32 k;

    si (quid & HEROS_MANICAE)
    {
        IncolaCancellus c;

        _cancellare(SUPERIOR, VII, h, XIV, &c);
        _telam(f, superior, &c, latus + VIII, FALSUM);
        _sinum(f, latus);
    }
    si (!(quid & HEROS_MANUS))
    {
        redde;
    }
    heros_lineas(f, superior + I, P_MEMBRUM, h, CUBITUS, V, XII, 0.0f,
        NIHIL);
    heros_globum(f, manus, P_MEMBRUM, h, 1.445f, 0.0f, 0.056f, 0.088f,
        0.078f, XII, NIHIL);
    per (k = ZEPHYRUM; k < IV; k++)
    {
        /* digiti tres deorsum, paulum intus flexi; pollex ante */
        StereometriaVector via[IV];
                       f32 radii[IV];
                       f32 z = -0.048f + 0.046f * (f32)k;

        via[ZEPHYRUM]  = _v(h, 1.430f, z);
        via[I]         = _v(h + s * 0.008f, 1.350f, z * 1.1f);
        via[II]        = _v(h - s * 0.008f, 1.285f, z * 1.1f + 0.006f);
        via[III]       = _v(h - s * 0.026f, 1.250f, z * 1.05f + 0.010f);
        si (k == III)
        {
            via[ZEPHYRUM]  = _v(h - s * 0.020f, 1.470f, 0.050f);
            via[I]         = _v(h - s * 0.034f, 1.420f, 0.088f);
            via[II]        = _v(h - s * 0.040f, 1.370f, 0.096f);
            via[III]       = _v(h - s * 0.042f, 1.345f, 0.094f);
        }
        radii[ZEPHYRUM]  = 0.032f;
        radii[I]         = 0.031f;
        radii[II]        = 0.027f;
        radii[III]       = 0.0f;
        heros_tubum(f, manus, P_MEMBRUM, via, radii, IV, VII, NIHIL);
    }
}

interior vacuum
_crus (
    IncolaFabrica* f,
              i32  latus,
      IncolaRegio* regiones)
{
    hic_manens constans HerosLinea FEMUR[VI] = {
        { 1.320f, 0.0f, 0.0f, 0.0f }, { 1.260f, 0.120f, 0.130f, 0.0f },
        { 1.080f, 0.132f, 0.145f, 0.0f }, { 0.860f, 0.108f, 0.118f,
            0.0f },
        { 0.680f, 0.088f, 0.095f, 0.0f }, { 0.610f, 0.0f, 0.0f, 0.0f }
    };
    hic_manens constans HerosLinea TIBIA[VI] = {
        { 0.790f, 0.0f, 0.0f, 0.0f }, { 0.750f, 0.080f, 0.086f, 0.0f },
        { 0.580f, 0.084f, 0.092f, 0.0f }, { 0.340f, 0.064f, 0.070f,
            0.0f },
        { 0.200f, 0.062f, 0.068f, 0.0f }, { 0.140f, 0.0f, 0.0f, 0.0f }
    };
    /* cirrus super ungulam */
    hic_manens constans HerosLinea CIRRUS[IV] = {
        { 0.300f, 0.0f, 0.0f, 0.0f }, { 0.260f, 0.070f, 0.076f, 0.0f },
        { 0.135f, 0.112f, 0.122f, 0.010f }, { 0.150f, 0.0f, 0.0f,
            0.010f }
    };
    hic_manens constans HerosLinea UNGULA[V] = {
        { 0.200f, 0.0f, 0.0f, 0.005f }, { 0.180f, 0.078f, 0.086f,
            0.005f },
        { 0.080f, 0.102f, 0.118f, 0.022f }, { 0.004f, 0.118f, 0.140f,
            0.034f },
        { 0.004f, 0.0f, 0.0f, 0.034f }
    };
    f32 x    = latus ? -0.225f : 0.225f;
    s32 pes  = (s32)(HEROIS_PES_SINISTER + latus);

    heros_lineas(f, (s32)(HEROIS_CRUS_SINISTRUM + latus), P_MEMBRUM, x,
        FEMUR, VI, XII, 0.0f, &regiones[ZEPHYRUM]);
    heros_lineas(f, (s32)(HEROIS_TIBIA_SINISTRA + latus), P_MEMBRUM, x,
        TIBIA, VI, XII, 0.0f, &regiones[I]);
    heros_lineas(f, pes, P_MEMBRUM, x, CIRRUS, IV, XII, 0.16f,
        &regiones[II]);
    heros_lineas(f, pes, P_UNGULA, x, UNGULA, V, XIV, 0.0f,
        &regiones[III]);
}


/* ==================================================
 * Trica
 * ================================================== */

nomen structura {
    f32 via[TRICAE_NODI][IV];      /* x y z, dimidia latitudo */
    f32 limites[III];              /* unde cauda, apex, cuspis incipiant */
    f32 nexus;                     /* ubi ligata sit */
} Trica;

/* trans umerum sinistrum, ante pectus */
hic_manens constans Trica TRICA_UMERI = {
    { { 0.135f, 2.880f, -0.220f, 0.098f }, { 0.225f, 2.740f, -0.190f,
          0.112f },
      { 0.315f, 2.655f, -0.060f, 0.120f }, { 0.345f, 2.625f, 0.110f,
          0.122f },
      { 0.315f, 2.520f, 0.285f, 0.120f }, { 0.285f, 2.300f, 0.370f,
          0.116f },
      { 0.275f, 2.020f, 0.405f, 0.110f }, { 0.285f, 1.700f, 0.450f,
          0.102f },
      { 0.300f, 1.380f, 0.505f, 0.092f }, { 0.310f, 1.100f, 0.550f,
          0.080f },
      { 0.315f, 0.960f, 0.575f, 0.070f } },
    { 2.3f, 6.3f, 7.9f }, 9.6f
};

/* per tergum medium, super pallium */
hic_manens constans Trica TRICA_TERGI = {
    { { 0.120f, 2.900f, -0.225f, 0.098f }, { 0.120f, 2.760f, -0.330f,
          0.112f },
      { 0.105f, 2.600f, -0.400f, 0.120f }, { 0.090f, 2.440f, -0.435f,
          0.122f },
      { 0.075f, 2.260f, -0.470f, 0.120f }, { 0.060f, 2.060f, -0.520f,
          0.116f },
      { 0.050f, 1.840f, -0.560f, 0.110f }, { 0.045f, 1.600f, -0.610f,
          0.102f },
      { 0.040f, 1.340f, -0.670f, 0.092f }, { 0.040f, 1.100f, -0.740f,
          0.080f },
      { 0.040f, 0.960f, -0.780f, 0.070f } },
    { 2.3f, 5.6f, 7.6f }, 9.6f
};

interior vacuum
_in_trica (
    constans Trica* q,
               f32  t,
               f32* r)
{
    i32 k = (i32)t;
    f32 u;
    i32 j;

    k = k > TRICAE_NODI - II ? TRICAE_NODI - II : k;
    u = t - (f32)k;
    per (j = ZEPHYRUM; j < IV; j++)
    {
        f32 a = q->via[k ? k - I : ZEPHYRUM][j];
        f32 b = q->via[k][j];
        f32 c = q->via[k + I][j];
        f32 d = q->via[k + II < TRICAE_NODI ? k + II : k + I][j];

        r[j] = b + 0.5f * u * (c - a + u * (2.0f * a - 5.0f * b + 4.0f
            * c - d + u * (3.0f * (b - c) + d - a)));
    }
}

interior s32
_nodus_tricae (
    constans Trica* q,
               f32  t)
{
    redde t < q->limites[ZEPHYRUM] ? (s32)HEROIS_CAPUT
        : t < q->limites[I] ? (s32)HEROIS_CAUDA : t < q->limites[II]
        ? (s32)HEROIS_CAUDA_APEX : (s32)HEROIS_CAUDA_CUSPIS;
}

/* globi obliqui alterni, ut spica: ab ora ad medium descendunt */
interior vacuum
_tricam (
     IncolaFabrica* f,
    constans Trica* q)
{
    hic_manens constans s32 NODI[III] = {
        (s32)HEROIS_CAUDA, (s32)HEROIS_CAUDA_APEX,
        (s32)HEROIS_CAUDA_CUSPIS
    };
    f32 t = 0.05f;
    f32 p[IV];
    i32 k;

    per (k = ZEPHYRUM; k < III; k++)
    {
        _in_trica(q, q->limites[k], p);
        incola_fabrica_cardinem_ponere(f, NODI[k], _v(p[ZEPHYRUM], p[I],
            p[II]));
    }
    per (k = ZEPHYRUM; k < LX && t < q->nexus; k++)
    {
                       f32 a[IV];
                       f32 b[IV];
                       f32 l;
                       f32 s = k % II ? -1.0f : 1.0f;
        StereometriaVector d;
        StereometriaVector w;
        StereometriaVector n;
        StereometriaVector v;
        StereometriaVector m;
                    Crinis c;

        _in_trica(q, t, p);
        _in_trica(q, t > 0.1f ? t - 0.1f : 0.0f, a);
        _in_trica(q, t + 0.1f, b);
        d = _v(b[ZEPHYRUM] - a[ZEPHYRUM], b[I] - a[I], b[II] - a[II]);
        l = stereometria_longitudo(d) / (t > 0.1f ? 0.2f : 0.1f + t);
        d = stereometria_normalizare(d);
        /* facies a corpore et in umero sursum spectat */
        n = stereometria_normalizare(_v(p[ZEPHYRUM] * 0.25f, p[I]
            > 2.45f
            && p[II] > -0.25f ? 0.60f : 0.0f, p[II]));
        w = stereometria_normalizare(stereometria_crux(n, d));
        n = stereometria_crux(d, w);
        v  = stereometria_normalizare(stereometria_subtrahere(
            stereometria_scalare(d, -0.78f), stereometria_scalare(w, -s
                * 0.62f)));
        m  = stereometria_addere(_v(p[ZEPHYRUM], p[I], p[II]),
            stereometria_scalare(w, s * p[III] * 0.42f));
        c.color  = k * II;
        c.fila   = VIII;
        incola_fabrica_notare(f, &c);
        incola_fabrica_globum(f, _nodus_tricae(q, t), P_CRINIS, m,
            stereometria_scalare(stereometria_crux(v, n), p[III]
                * 0.70f), stereometria_scalare(v, p[III] * 1.12f),
                stereometria_scalare(n, p[III] * 0.84f), VIII, NIHIL);
        t += p[III] * 0.56f / l;
    }
    incola_fabrica_notare(f, NIHIL);
    /* vinculum, deinde crines soluti */
    _in_trica(q, q->nexus + 0.1f, p);
    {
        HerosLinea l[V];

        per (k = ZEPHYRUM; k < V; k++)
        {
            l[k].y         = p[I] + 0.050f - 0.030f * (f32)k;
            l[k].rx        = k == ZEPHYRUM || k == IV ? 0.0f : 0.058f;
            l[k].radius_z  = l[k].rx;
            l[k].z         = p[II];
        }
        l[ZEPHYRUM].y  = l[I].y;
        l[IV].y        = l[III].y;
        heros_lineas(f, HEROIS_CAUDA_CUSPIS, P_NEXUS, p[ZEPHYRUM], l, V,
            XII, 0.0f, NIHIL);
    }
    per (k = ZEPHYRUM; k < IX; k++)
    {
        f32 v[XI][IV];
        f64 g      = (f64)((f32)k * 40.0f * GRADUS);
        f32 r      = k % II ? 0.085f : 0.045f;
        f32 longa  = 0.50f + 0.09f * _casus(k, LXVII);
     Crinis c;
        i32 j;

        per (j = ZEPHYRUM; j < XI; j++)
        {
            f32 u = (f32)j / 10.0f;
            f32 e = r * (f32)sin((f64)(u * 2.5f)) + 0.030f;

            v[j][ZEPHYRUM] = p[ZEPHYRUM] + e * (f32)sin(g) + 0.060f * u
                * (f32)sin((f64)(u * 15.0f + (f32)k * 0.9f));
            v[j][I]   = p[I] - 0.010f - longa * u;
            v[j][II]  = p[II] + e * (f32)cos(g) * 0.75f + (p[II] > 0.0f
                ? 0.07f : -0.10f) * u + 0.045f * u * (f32)cos((f64)(u
                    * 13.0f + (f32)k));
            v[j][III] = j == X ? 0.0f : 0.036f * (1.0f - 0.5f * u);
        }
        c.color  = k;
        c.fila   = III;
        incola_fabrica_notare(f, &c);
        _fistulam(f, HEROIS_CAUDA_CUSPIS, P_CRINIS, v, XI, V);
    }
    incola_fabrica_notare(f, NIHIL);
}


/* ==================================================
 * Partes
 * ================================================== */

interior vacuum
_bracchia (
    IncolaFabrica* f,
              i32  quid)
{
    _bracchium(f, ZEPHYRUM, quid);
    _bracchium(f, I, quid);
}

interior vacuum
_pars_bracchiorum (
    IncolaFabrica* f)
{
    _bracchia(f, HEROS_MANICAE | HEROS_MANUS);
}

interior vacuum
_pars_manicarum (
    IncolaFabrica* f)
{
    _bracchia(f, HEROS_MANICAE);
}

interior vacuum
_pars_manuum (
    IncolaFabrica* f)
{
    _bracchia(f, HEROS_MANUS);
}

interior vacuum
_pars_crurum (
    IncolaFabrica* f)
{
    IncolaRegio regiones[IV];

    memset(regiones, ZEPHYRUM, magnitudo(regiones));
    _crus(f, ZEPHYRUM, regiones);
    _crus(f, I, regiones);
}

interior vacuum
_pars_tricae (
    IncolaFabrica* f)
{
    _tricam(f, &TRICA_UMERI);
}

interior vacuum
_pars_tricae_tergi (
    IncolaFabrica* f)
{
    _tricam(f, &TRICA_TERGI);
}

/* fusi tres decussati */
interior vacuum
_sidus (
         IncolaFabrica* f,
    StereometriaVector  c,
                   f32  l)
{
    i32 k;
    i32 j;

    per (k = ZEPHYRUM; k < III; k++)
    {
              IncolaAnulus a[III];
        StereometriaVector w = k == ZEPHYRUM ? _v(0.0f, 1.0f, 0.0f)
            : k == I ? _v(1.0f, 0.0f, 0.0f) : _v(0.0f, 0.0f, 1.0f);
        StereometriaVector u = k == ZEPHYRUM ? _v(1.0f, 0.0f, 0.0f)
            : _v(0.0f, 1.0f, 0.0f);

        per (j = ZEPHYRUM; j < III; j++)
        {
            f32 r = j == I ? l * 0.20f : 0.0f;

            a[j].centrum  = stereometria_addere(c, stereometria_scalare(
                w, l * (1.0f - (f32)j)));
            a[j].u        = stereometria_scalare(u, r);
            a[j].v        = stereometria_scalare(stereometria_crux(w,
                u), r);
            a[j].dentes   = 0.0f;
        }
        incola_fabrica_anulos(f, HEROIS_SCINTILLA, P_STELLA, a, III, IV,
            -180.0f, 180.0f, NIHIL);
    }
}

/* ictu cornus: stella magna et parvae quae cum ea crescente
 * disperguntur. In apicem heros_motus eas ponit */
interior vacuum
_pars_siderum (
    IncolaFabrica* f)
{
    hic_manens constans f32 PARVA[VII][IV] = {
        { 0.34f, 0.24f, 0.06f, 0.13f }, { -0.30f, 0.32f, -0.04f,
            0.10f },
        { -0.40f, -0.08f, 0.10f, 0.12f }, { 0.26f, -0.30f, 0.12f,
            0.10f }, { -0.14f, -0.38f, -0.06f, 0.08f },
        { 0.04f, 0.50f, 0.10f, 0.09f }, { 0.50f, -0.06f, -0.08f, 0.08f }
    };
    StereometriaVector c = heros_articuli_locus(HEROIS_SCINTILLA);
                   i32 k;

    _sidus(f, c, 0.30f);
    per (k = ZEPHYRUM; k < VII; k++)
    {
        _sidus(f, stereometria_addere(c, _v(PARVA[k][ZEPHYRUM],
            PARVA[k][I], PARVA[k][II])), PARVA[k][III]);
    }
}

hic_manens constans HerosPars PARTES[] = {
    { "caput", _caput, 0.0f, -1, { 0.0f, 0.0f, 0.0f } },
    { "pilleus", _coronam, 0.0f, -1, { 0.0f, 0.0f, 0.0f } },
    { "truncus", _truncum, 0.0f, -1, { 0.0f, 0.0f, 0.0f } },
    { "cingulum", _cingulum, 0.0f, -1, { 0.0f, 0.0f, 0.0f } },
    { "toga", _togam, HEROIS_UNICORNIS_VESTIS, -1, { 0.0f, 0.0f,
        0.0f } },
    { "pallium", _pallium, 0.0f, -1, { 0.0f, 0.0f, 0.0f } },
    { "bracchia", _pars_bracchiorum, 0.0f, -1, { 0.0f, 0.0f, 0.0f } },
    { "manicae", _pars_manicarum, 0.0f, -1, { 0.0f, 0.0f, 0.0f } },
    { "manus", _pars_manuum, 0.0f, -1, { 0.0f, 0.0f, 0.0f } },
    { "crura", _pars_crurum, 0.0f, -1, { 0.0f, 0.0f, 0.0f } },
    { "trica", _pars_tricae, 0.0f, -1, { 0.0f, 0.0f, 0.0f } },
    { "trica_tergi", _pars_tricae_tergi, 0.0f, -1, { 0.0f, 0.0f,
        0.0f } },
    { "sidera", _pars_siderum, 0.0f, -1, { 0.0f, 0.0f, 0.0f } }
};

hic_manens constans HerosGenus GENUS = {
    "unicornis", _pingere, PARTES,
    (i32)(magnitudo(PARTES) / magnitudo(PARTES[ZEPHYRUM]))
};

constans HerosGenus*
heros_unicornis_genus (vacuum)
{
    redde &GENUS;
}
