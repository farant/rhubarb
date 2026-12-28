/* orbis.c - imagines stratorum latorum mundi (project-specs/
 * orbis-spec.md IX gradus I). ADUMBRATIO.
 *
 * Usus: orbis -imago VIA [-semen N] [-stratum S] [-cx X] [-c_z Z]
 *             [-latus C] [-pixela P] [-exaggeratio N]
 *
 *   -stratum   altitudo (ordinarium): color altitudinis cum umbra
 *                clivi, mare caeruleum
 *              elevatio: griseum, album = crista summa
 *              terra: griseum, linea rubra = litus
 *              sectio: latus terrae ab occidente ad orientem per
 *                centrum; linea caerulea = mare; vitta flava =
 *                quantum terra hodierna (terrenum.h) variat (XXIV
 *                unitates); signum rubrum = M unitates (prospectus
 *                longinquus)
 *              aqua: tabula altitudinis cum lacubus (caeruleum
 *                clarum), fluminibus (caeruleum obscurum, lata cum
 *                area) et mari
 *              area: quot cellae per quamque fluant (griseum,
 *                logarithmicum)
 *              mensura: nulla imago utilis; aqua cum margine dato et
 *                cum margine quadruplo computatur, et quot cellae
 *                fluminis in parte media differant imprimitur
 *              flumina: cursus fluminum (orbis_flumen.h) lati ut in
 *                mundo; album = aqua desiliens (II unitates et plus)
 *              decursus: latus fluminis quod altissime descendit et in
 *                prospectu desinit, a fonte ad finem: solum et aqua
 *   -margo     (aqua, area, mensura) cellae circum prospectum quae
 *              computantur sed non pinguntur (ordinarie LXIV)
 *   -cx -c_z   cella lata in centro imaginis (ordinarie 0 0)
 *   -latus     latus prospectus in cellis latis (ordinarie DXII =
 *              8192 unitates)
 *   -insula    latus insulae in cellis (ut ambulator -orbis N)
 *   -pixela    latus imaginis in pixelis (ordinarie MXXIV)
 *   -ab -spatium  (decursus) solum pars viae: ab U unitatibus a fonte,
 *              U unitates longa (ordinarie totum)
 *   -exaggeratio  (sectio) altitudo N-plo aucta (ordinarie IV)
 *
 * Septentrio sursum; x ad dextram, z deorsum. Numeri mundi quoque
 * imprimuntur (pars maris, pars montium, altitudo summa).
 * Codex exitus: 0 bene; 1 fractum; 2 usus.
 *
 * Aedificatio: ./tools/orbis_struere.sh; in Windows
 * ./tools/windows/instrumentum_struere.sh orbis */
/* <aedilis obiectum="build/fabrica/provenientia/orbis.c"/> */
#include "postulata_posix.h"
#include "latina.h"
#include "piscina.h"
#include "imago.h"
#include "imago_png.h"
#include "orbis.h"
#include "orbis_flumen.h"
#include "provenientia.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

externus constans ProvenientiaRelatio provenientia_orbis;

enumeratio {
    STRATUM_ALTITUDO = 0,
    STRATUM_ELEVATIO,
    STRATUM_TERRA,
    STRATUM_SECTIO,
    STRATUM_AQUA,
    STRATUM_AREA,
    STRATUM_MENSURA,
    STRATUM_FLUMINA,
    STRATUM_DECURSUS,
    STRATUM_PLAGA,
    STRATUM_UMOR,
    STRATUM_EXPOSITIO,
    STRATUM_CALOR
};

nomen structura {
    constans character* via;
                   s64  semen;
                   s32  stratum;
                   s32  centrum_x;
                   s32  centrum_z;
                   s32  latus;
                   s32  pixela;
                   s32  exaggeratio;
                   s32  margo;
                   s32  ab;                /* decursus: unitates */
                   s32  spatium;           /* 0: totum */
                   s32  lacus_profundum;   /* -I: ordinarium */
                   s32  fluminis_limen;    /* -I: ordinarium */
                   s32  lacus_summum;      /* -I: ordinarium */
                   s32  insula;            /* 0: ordinaria */
} Optiones;

interior s32
usum_imprimere (vacuum)
{
    fprintf(stderr,
        "usus: orbis -imago VIA [-semen N] [-cx X] [-c_z Z]\n"
        "             [-stratum altitudo|elevatio|terra|sectio|aqua|"
        "area|mensura|flumina|\n"
        "              decursus|plaga|umor|expositio|calor]\n"
        "             [-latus C] [-pixela P] [-exaggeratio N]"
        " [-margo C]\n"
        "             [-ab U] [-spatium U]\n");
    redde II;
}

interior b32
_optiones_legere (
      integer   argc,
    character** argv,
     Optiones*  o)
{
    integer k;

    memset(o, ZEPHYRUM, magnitudo(*o));
    o->semen            = I;
    o->latus            = DXII;
    o->pixela           = MXXIV;
    o->exaggeratio      = IV;
    o->margo            = LXIV;
    o->lacus_profundum  = -I;
    o->fluminis_limen   = -I;
    o->lacus_summum     = -I;
    o->insula           = ZEPHYRUM;
    per (k = I; k + I < argc; k += II)
    {
        constans character* valor = argv[k + I];

        si (strcmp(argv[k], "-imago") == ZEPHYRUM)
        {
            o->via = valor;
        }
        alioquin si (strcmp(argv[k], "-semen") == ZEPHYRUM)
        {
            o->semen = (s64)strtol(valor, NIHIL, X);
        }
        alioquin si (strcmp(argv[k], "-cx") == ZEPHYRUM)
        {
            o->centrum_x = (s32)strtol(valor, NIHIL, X);
        }
        alioquin si (strcmp(argv[k], "-c_z") == ZEPHYRUM)
        {
            o->centrum_z = (s32)strtol(valor, NIHIL, X);
        }
        alioquin si (strcmp(argv[k], "-latus") == ZEPHYRUM)
        {
            o->latus = (s32)strtol(valor, NIHIL, X);
        }
        alioquin si (strcmp(argv[k], "-pixela") == ZEPHYRUM)
        {
            o->pixela = (s32)strtol(valor, NIHIL, X);
        }
        alioquin si (strcmp(argv[k], "-margo") == ZEPHYRUM)
        {
            o->margo = (s32)strtol(valor, NIHIL, X);
        }
        alioquin si (strcmp(argv[k], "-ab") == ZEPHYRUM)
        {
            o->ab = (s32)strtol(valor, NIHIL, X);
        }
        alioquin si (strcmp(argv[k], "-spatium") == ZEPHYRUM)
        {
            o->spatium = (s32)strtol(valor, NIHIL, X);
        }
        alioquin si (strcmp(argv[k], "-lacus-profundum") == ZEPHYRUM)
        {
            o->lacus_profundum = (s32)strtol(valor, NIHIL, X);
        }
        alioquin si (strcmp(argv[k], "-lacus-summum") == ZEPHYRUM)
        {
            o->lacus_summum = (s32)strtol(valor, NIHIL, X);
        }
        alioquin si (strcmp(argv[k], "-insula") == ZEPHYRUM)
        {
            o->insula = (s32)strtol(valor, NIHIL, X);
        }
        alioquin si (strcmp(argv[k], "-fluminis-limen") == ZEPHYRUM)
        {
            o->fluminis_limen = (s32)strtol(valor, NIHIL, X);
        }
        alioquin si (strcmp(argv[k], "-exaggeratio") == ZEPHYRUM)
        {
            o->exaggeratio = (s32)strtol(valor, NIHIL, X);
        }
        alioquin si (strcmp(argv[k], "-stratum") == ZEPHYRUM)
        {
            si (strcmp(valor, "altitudo") == ZEPHYRUM)
            {
                o->stratum = STRATUM_ALTITUDO;
            }
            alioquin si (strcmp(valor, "elevatio") == ZEPHYRUM)
            {
                o->stratum = STRATUM_ELEVATIO;
            }
            alioquin si (strcmp(valor, "terra") == ZEPHYRUM)
            {
                o->stratum = STRATUM_TERRA;
            }
            alioquin si (strcmp(valor, "sectio") == ZEPHYRUM)
            {
                o->stratum = STRATUM_SECTIO;
            }
            alioquin si (strcmp(valor, "aqua") == ZEPHYRUM)
            {
                o->stratum = STRATUM_AQUA;
            }
            alioquin si (strcmp(valor, "area") == ZEPHYRUM)
            {
                o->stratum = STRATUM_AREA;
            }
            alioquin si (strcmp(valor, "mensura") == ZEPHYRUM)
            {
                o->stratum = STRATUM_MENSURA;
            }
            alioquin si (strcmp(valor, "flumina") == ZEPHYRUM)
            {
                o->stratum = STRATUM_FLUMINA;
            }
            alioquin si (strcmp(valor, "decursus") == ZEPHYRUM)
            {
                o->stratum = STRATUM_DECURSUS;
            }
            alioquin si (strcmp(valor, "plaga") == ZEPHYRUM)
            {
                o->stratum = STRATUM_PLAGA;
            }
            alioquin si (strcmp(valor, "umor") == ZEPHYRUM)
            {
                o->stratum = STRATUM_UMOR;
            }
            alioquin si (strcmp(valor, "expositio") == ZEPHYRUM)
            {
                o->stratum = STRATUM_EXPOSITIO;
            }
            alioquin si (strcmp(valor, "calor") == ZEPHYRUM)
            {
                o->stratum = STRATUM_CALOR;
            }
            alioquin
            {
                redde FALSUM;
            }
        }
        alioquin
        {
            redde FALSUM;
        }
    }
    redde k == argc && o->via && o->latus >= XVI && o->latus <= 16384
        && o->pixela >= LXIV && o->pixela <= 4096
        && o->exaggeratio >= I && o->exaggeratio <= C
        && o->margo >= ZEPHYRUM && o->margo <= 2048
        && o->latus + II * o->margo <= 8192;
}

interior vacuum
_pixelum (
    Imago* imago,
      s32  x,
      s32  y,
      f32  r,
      f32  g,
      f32  b)
{
    i8* p;

    si (   x < ZEPHYRUM || y < ZEPHYRUM || x >= (s32)imago->latitudo
        || y >= (s32)imago->altitudo)
    {
        redde;
    }
    p = imago->pixela + ((memoriae_index)y * imago->latitudo
        + (memoriae_index)x) * IV;
    p[ZEPHYRUM]  = (i8)(r < 0.0f ? 0.0f : r > 255.0f ? 255.0f : r);
    p[I]         = (i8)(g < 0.0f ? 0.0f : g > 255.0f ? 255.0f : g);
    p[II]        = (i8)(b < 0.0f ? 0.0f : b > 255.0f ? 255.0f : b);
    p[III]       = (i8)255;
}

interior f32
_unitates (
    s32 fixa)
{
    redde (f32)fixa / (f32)FIXUS_UNUM;
}

/* color altitudinis: viride planum, fulvum, griseum, album */
interior vacuum
_color_altitudinis (
    f32  h,
    f32  summa,
    f32* r,
    f32* g,
    f32* b)
{
    hic_manens constans f32 gradus[V][IV] = {
        { 0.00f, 108.0f, 150.0f,  92.0f },
        { 0.10f, 150.0f, 172.0f, 104.0f },
        { 0.30f, 176.0f, 160.0f, 112.0f },
        { 0.60f, 150.0f, 142.0f, 134.0f },
        { 1.00f, 246.0f, 246.0f, 248.0f }
    };
    f32 t = summa > 0.0f ? h / summa : 0.0f;
    s32 k;

    t = t < 0.0f ? 0.0f : t > 1.0f ? 1.0f : t;
    per (k = I; k < IV && t > gradus[k][ZEPHYRUM]; k++)
    {
    }
    t  = (t - gradus[k - I][ZEPHYRUM])
        / (gradus[k][ZEPHYRUM] - gradus[k - I][ZEPHYRUM]);
    *r = gradus[k - I][I] + (gradus[k][I] - gradus[k - I][I]) * t;
    *g = gradus[k - I][II] + (gradus[k][II] - gradus[k - I][II]) * t;
    *b = gradus[k - I][III] + (gradus[k][III] - gradus[k - I][III]) * t;
}

/* cella lata sub pixelo (px, py) */
interior vacuum
_cella (
    constans Optiones* o,
                  s32  px,
                  s32  py,
                  s32* cx,
                  s32* c_z)
{
    *cx = o->centrum_x - o->latus / II
        + (s32)(((s64)px * o->latus) / o->pixela);
    *c_z = o->centrum_z - o->latus / II
        + (s32)(((s64)py * o->latus) / o->pixela);
}

hic_manens constans i8 COLORES_PLAGARUM[ORBIS_PLAGAE_NUMERUS][III] = {
    { 60, 110, 160 },    /* mare */
    { 120, 176, 222 },   /* lacus */
    { 236, 220, 164 },   /* litus */
    { 92, 112, 70 },     /* palus */
    { 178, 204, 104 },   /* pratum */
    { 58, 116, 64 },     /* silva */
    { 110, 138, 104 },   /* silva alta */
    { 176, 164, 128 },   /* alpina */
    { 132, 128, 124 },   /* rupes */
    { 244, 246, 250 }    /* nix */
};

/* cella (cx, c_z) in fenestra aquae; -I si extra */
interior s32
_index_aquae (
    constans OrbisAqua* a,
                   s32  cx,
                   s32  c_z)
{
    s32 x = cx - a->x0;
    s32 z = c_z - a->z0;

    redde x < ZEPHYRUM || z < ZEPHYRUM || x >= a->latus
        || z >= a->latus ? -I : z * a->latus + x;
}

/* area fluminis maxima in quadrato 'gradus' cellarum ab (cx, c_z);
 * lacus et mare non numerantur */
interior s32
_fluminis_area (
    constans OrbisAqua* a,
                   s32  cx,
                   s32  c_z,
                   s32  gradus)
{
    s32 summa = ZEPHYRUM;
    s32 j;
    s32 k;

    per (j = ZEPHYRUM; j < gradus; j++)
    {
        per (k = ZEPHYRUM; k < gradus; k++)
        {
            s32 q = _index_aquae(a, cx + k, c_z + j);

            si (   q >= ZEPHYRUM && a->lacus[q] == ZEPHYRUM
                && a->area[q] > summa)
            {
                summa = a->area[q];
            }
        }
    }
    redde summa;
}

interior vacuum
_numeros_imprimere (
       constans Optiones* o,
    constans OrbisMundus* mundus)
{
    s32 passus = o->latus / CXXVIII > ZEPHYRUM ? o->latus / CXXVIII : I;
    s32 omnes = ZEPHYRUM;
    s32 maris = ZEPHYRUM;
    s32 montes = ZEPHYRUM;
    s32 alti = ZEPHYRUM;
    f32 summa = -1.0e9f;
    f32 minima = 1.0e9f;
    s32 j;
    s32 k;

    per (j = ZEPHYRUM; j < o->latus; j += passus)
    {
        per (k = ZEPHYRUM; k < o->latus; k += passus)
        {
            s32 cx   = o->centrum_x - o->latus / II + k;
            s32 c_z  = o->centrum_z - o->latus / II + j;
            f32 h    = _unitates(orbis_altitudo(mundus, cx, c_z));

            omnes++;
            maris   += h < 0.0f ? I : ZEPHYRUM;
            montes  += h > 40.0f ? I : ZEPHYRUM;
            alti    += h > 120.0f ? I : ZEPHYRUM;
            summa   = h > summa ? h : summa;
            minima  = h < minima ? h : minima;
        }
    }
    printf("semen %ld  centrum %d,%d  latus %d cellae (%d unitates)\n"
        "altitudo %.1f .. %.1f unitates; mare %d%%; supra 40: %d%%;"
        " supra 120: %d%%\n",
        (longus)o->semen, o->centrum_x, o->centrum_z, o->latus,
        o->latus * ORBIS_CELLA, (f64)minima, (f64)summa,
        maris * C / omnes, montes * C / omnes, alti * C / omnes);
}

/* orbis plenus circa (x, y), pixela */
interior vacuum
_guttam_pingere (
    Imago* imago,
      f32  x,
      f32  y,
      f32  radius,
      f32  r,
      f32  g,
      f32  b)
{
    s32 a_x = (s32)(x - radius);
    s32 a_y = (s32)(y - radius);
    s32 j;
    s32 k;

    si (radius <= 0.5f)
    {
        _pixelum(imago, (s32)x, (s32)y, r, g, b);
        redde;
    }
    per (j = a_y; j <= (s32)(y + radius); j++)
    {
        per (k = a_x; k <= (s32)(x + radius); k++)
        {
            f32 dx = (f32)k + 0.5f - x;
            f32 dy = (f32)j + 0.5f - y;

            si (dx * dx + dy * dy <= radius * radius)
            {
                _pixelum(imago, k, j, r, g, b);
            }
        }
    }
}

/* flumina lata ut in mundo (minime pixelum unum); deinde lapsus */
interior vacuum
_flumina_pingere (
        constans Optiones* o,
    constans OrbisFlumina* f,
                    Imago* imago)
{
    f32 scala  = (f32)o->pixela / (f32)(o->latus * ORBIS_CELLA);
    f32 x0     = (f32)((o->centrum_x - o->latus / II) * ORBIS_CELLA);
    f32 z0     = (f32)((o->centrum_z - o->latus / II) * ORBIS_CELLA);
    s32 transitus;
    s32 c;
    s32 k;

    per (transitus = ZEPHYRUM; transitus < II; transitus++)
    {
        per (c = ZEPHYRUM; c < f->cursuum; c++)
        {
            per (k = ZEPHYRUM; k + I < f->cursus[c].numerus; k++)
            {
                constans OrbisFluminisPunctum* p =
                    &f->puncta[f->cursus[c].primum + k];
                f32 a_x = ((f32)p->x / (f32)ORBIS_FLUMINIS_UNITAS - x0)
                       * scala;
                f32 a_y = ((f32)p->z / (f32)ORBIS_FLUMINIS_UNITAS - z0)
                       * scala;
                f32 b_x = ((f32)p[I].x / (f32)ORBIS_FLUMINIS_UNITAS
                       - x0) * scala;
                f32 b_y = ((f32)p[I].z / (f32)ORBIS_FLUMINIS_UNITAS
                       - z0) * scala;
                f32 radius   = _unitates(p->latitudo) * scala * 0.5f;
                f32 longa = (f32)sqrt((f64)((b_x - a_x) * (b_x - a_x)
                    + (b_y - a_y) * (b_y - a_y)));
                s32 gradus   = (s32)(longa * 2.0f) + I;
                s32 g;

                si (transitus == I)
                {
                    si (p->lapsus >= II * FIXUS_UNUM)
                    {
                        _guttam_pingere(imago, a_x, a_y, radius, 250.0f,
                            250.0f, 255.0f);
                    }
                    perge;
                }
                per (g = ZEPHYRUM; g <= gradus; g++)
                {
                    f32 t = (f32)g / (f32)gradus;

                    _guttam_pingere(imago, a_x + (b_x - a_x) * t,
                        a_y + (b_y - a_y) * t, radius, 28.0f, 74.0f,
                        160.0f);
                }
            }
        }
    }
}

/* latus fluminis quod altissime descendit et in prospectu desinit: x = via ab
 * fonte, caeruleum = aqua, viride = solum cellae latae */
interior b32
_decursum_pingere (
        constans Optiones* o,
       constans OrbisAqua* a,
    constans OrbisFlumina* f,
                  Piscina* piscina)
{
                            Imago  imago;
                              s32  n           = o->pixela;
                              s32  alta        = n * III / VIII;
                              s32  optimus     = -I;
                              s32  maximus     = ZEPHYRUM;
                              s32  altissimus  = ZEPHYRUM;
                              s32  primum      = ZEPHYRUM;
                              s32  ultimum     = I;
                              f32  via         = 0.0f;
                              f32  longa       = 0.0f;
                              f32  summa;
                              f32  imum;
                              s32  k;
                              s32  x;
                              s32  y;
    constans OrbisFluminisPunctum* p;

    per (k = ZEPHYRUM; k < f->cursuum; k++)
    {
                 constans OrbisCursus* c = &f->cursus[k];
        constans OrbisFluminisPunctum* u =
            &f->puncta[c->primum + c->numerus - I];
        s32 d_x = u->x / ORBIS_FLUMINIS_UNITAS / ORBIS_CELLA
                - o->centrum_x;
        s32 d_z = u->z / ORBIS_FLUMINIS_UNITAS / ORBIS_CELLA
                - o->centrum_z;

        si (   f->puncta[c->primum].libra - u->libra > altissimus
            && abs(d_x) <= o->latus / II
            && abs(d_z) <= o->latus / II)
        {
            altissimus  = f->puncta[c->primum].libra - u->libra;
            maximus     = c->numerus;
            optimus     = k;
        }
    }
    si (optimus < ZEPHYRUM)
    {
        fprintf(stderr, "orbis: nullum flumen in prospectu\n");
        redde FALSUM;
    }
    p = &f->puncta[f->cursus[optimus].primum];
    per (k = ZEPHYRUM; k + I < maximus; k++)
    {
        f32 dx   = (f32)(p[k + I].x - p[k].x);
        f32 d_z  = (f32)(p[k + I].z - p[k].z);

        longa += (f32)sqrt((f64)(dx * dx + d_z * d_z))
            / (f32)ORBIS_FLUMINIS_UNITAS;
        /* pars picta: libra eius sola altitudinem imaginis dat */
        si (longa < (f32)o->ab)
        {
            primum = k;
        }
        si (   o->spatium <= ZEPHYRUM
            || longa      <= (f32)(o->ab + o->spatium))
        {
            ultimum = k + I;
        }
    }
    summa  = _unitates(p[primum].libra) + 6.0f;
    imum   = _unitates(p[ultimum].libra) - 6.0f;
    printf("decursus: cursus %d, via %.0f unitates, descendit %.0f;"
        " fons in cella %d %d, finis in cella %d %d\n", optimus,
        (f64)longa, (f64)_unitates(p[ZEPHYRUM].libra - p[maximus
            - I].libra),
        p[ZEPHYRUM].x / ORBIS_FLUMINIS_UNITAS / ORBIS_CELLA,
        p[ZEPHYRUM].z / ORBIS_FLUMINIS_UNITAS / ORBIS_CELLA,
        p[maximus - I].x / ORBIS_FLUMINIS_UNITAS / ORBIS_CELLA,
        p[maximus - I].z / ORBIS_FLUMINIS_UNITAS / ORBIS_CELLA);
    memset(&imago, ZEPHYRUM, magnitudo(imago));
    imago.latitudo = (i32)n;
    imago.altitudo = (i32)alta;
    imago.pixela   = (i8*)piscina_allocare(piscina,
        (memoriae_index)n * (memoriae_index)alta * IV);
    si (!imago.pixela)
    {
        redde FALSUM;
    }
    k = ZEPHYRUM;
    per (x = ZEPHYRUM; x < n; x++)
    {
        f32 ad = (f32)o->ab + (o->spatium > ZEPHYRUM
               ? (f32)o->spatium : longa - (f32)o->ab)
               * ((f32)x + 0.5f) / (f32)n;
        f32 d  = 0.0f;
        f32 libra;
        f32 solum;

        per (; k + I < maximus; k++)
        {
            f32 dx   = (f32)(p[k + I].x - p[k].x);
            f32 d_z  = (f32)(p[k + I].z - p[k].z);

            d = (f32)sqrt((f64)(dx * dx + d_z * d_z))
                / (f32)ORBIS_FLUMINIS_UNITAS;
            si (via + d >= ad)
            {
                frange;
            }
            via += d;
        }
        si (k + I >= maximus)
        {
            k = maximus - II;
        }
        libra = _unitates(p[k].libra) + (d > 0.0f ? (ad - via) / d
            : 0.0f) * _unitates(p[k + I].libra - p[k].libra);
        solum = orbis_aquae_solum_in(a,
            (f32)p[k].x / (f32)ORBIS_FLUMINIS_UNITAS,
            (f32)p[k].z / (f32)ORBIS_FLUMINIS_UNITAS);
        per (y = ZEPHYRUM; y < alta; y++)
        {
            f32 h = summa - (summa - imum) * ((f32)y + 0.5f)
                  / (f32)alta;

            si (h <= libra)
            {
                _pixelum(&imago, x, y, 52.0f, 108.0f, 190.0f);
            }
            alioquin si (h <= solum)
            {
                _pixelum(&imago, x, y, 150.0f, 172.0f, 104.0f);
            }
            alioquin
            {
                _pixelum(&imago, x, y, 226.0f, 232.0f, 238.0f);
            }
        }
    }
    redde imago_png_scribere(&imago, o->via, piscina).successus;
}

interior b32
_tabulam_pingere (
       constans Optiones* o,
    constans OrbisMundus* mundus,
      constans OrbisAqua* aqua,
     constans OrbisSolum* solum,
   constans OrbisFlumina* flumina,
                 Piscina* piscina)
{
    Imago  imago;
      f32* altitudines;
      s32  n      = o->pixela;
      f32  summa  = (f32)mundus->formula.montis_altitudo;
      s32  x;
      s32  y;

    memset(&imago, ZEPHYRUM, magnitudo(imago));
    imago.latitudo = (i32)n;
    imago.altitudo = (i32)n;
    imago.pixela   = (i8*)piscina_allocare(piscina,
        (memoriae_index)n * (memoriae_index)n * IV);
    altitudines = (f32*)piscina_allocare(piscina,
        (memoriae_index)(n + I) * (memoriae_index)(n + I)
        * magnitudo(f32));
    si (!imago.pixela || !altitudines)
    {
        redde FALSUM;
    }
    per (y = ZEPHYRUM; y <= n; y++)
    {
        per (x = ZEPHYRUM; x <= n; x++)
        {
            s32 cx;
            s32 c_z;

            _cella(o, x, y, &cx, &c_z);
            altitudines[y * (n + I) + x] =
                _unitates(orbis_altitudo(mundus, cx, c_z));
        }
    }
    per (y = ZEPHYRUM; y < n; y++)
    {
        per (x = ZEPHYRUM; x < n; x++)
        {
            f32 h = altitudines[y * (n + I) + x];
            f32 r;
            f32 g;
            f32 b;
            s32 cx;
            s32 c_z;

            _cella(o, x, y, &cx, &c_z);
            si (o->stratum == STRATUM_ELEVATIO)
            {
                r = g = b = 255.0f
                    * _unitates(orbis_elevatio(mundus, cx, c_z));
            }
            alioquin si (o->stratum == STRATUM_TERRA)
            {
                s32 terra  = orbis_terra(mundus, cx, c_z);
                s32 d      = terra - mundus->formula.maris_limen;

                r = g = b = 255.0f * _unitates(terra);
                si (d > -FIXUS_UNUM / CCC && d < FIXUS_UNUM / CCC)
                {
                    r = 230.0f;
                    g = 40.0f;
                    b = 40.0f;
                }
            }
            alioquin si (h < 0.0f)
            {
                f32 t = -h / (f32)mundus->formula.maris_profundum;

                t = t > 1.0f ? 1.0f : t;
                r = 96.0f - 60.0f * t;
                g = 150.0f - 70.0f * t;
                b = 190.0f - 50.0f * t;
            }
            alioquin
            {
                /* umbra clivi: lux a septentrione et occidente */
                /* clivus ex cellis vicinis, non ex pixelis: pixela
                 * plura in cella una gradus falsos darent */
                s32 gradus = o->latus / n > ZEPHYRUM ? o->latus / n : I;
                f32 hic = _unitates(orbis_altitudo(mundus, cx, c_z));
                f32 dx = (_unitates(orbis_altitudo(mundus, cx + gradus,
                    c_z)) - hic) / (f32)(gradus * ORBIS_CELLA);
                f32 d_z = (_unitates(orbis_altitudo(mundus, cx,
                    c_z + gradus)) - hic) / (f32)(gradus * ORBIS_CELLA);
                f32 lux = (1.0f + 1.1f * (dx + d_z))
                        / (f32)sqrt((f64)(1.0f + dx * dx + d_z * d_z));

                lux = lux < 0.35f ? 0.35f : lux > 1.35f ? 1.35f : lux;
                _color_altitudinis(h, summa, &r, &g, &b);
                si (   solum && o->stratum == STRATUM_PLAGA
                    && _index_aquae(aqua, cx, c_z) >= ZEPHYRUM)
                {
                    constans i8* c = COLORES_PLAGARUM[solum->plaga[
                        _index_aquae(aqua, cx, c_z)]];

                    r    = (f32)c[ZEPHYRUM];
                    g    = (f32)c[I];
                    b    = (f32)c[II];
                    lux  = 0.55f + 0.45f * lux;
                }
                r *= lux;
                g *= lux;
                b *= lux;
            }
            si (aqua)
            {
                s32 gradus = o->latus / n > ZEPHYRUM ? o->latus / n : I;
                s32 limen = mundus->formula.fluminis_limen;
                s32 q = _index_aquae(aqua, cx, c_z);
                s32 area = _fluminis_area(aqua, cx, c_z, gradus);

                si (   solum && q >= ZEPHYRUM && h >= 0.0f
                    && (o->stratum == STRATUM_UMOR
                    || o->stratum == STRATUM_EXPOSITIO
                    || o->stratum == STRATUM_CALOR))
                {
                    s32 v = o->stratum == STRATUM_UMOR ? solum->umor[q]
                        : o->stratum == STRATUM_CALOR ? solum->calor[q]
                        : solum->expositio[q] / II + FIXUS_DIMIDIUM;

                    r = g = b = 255.0f * _unitates(v);
                }
                alioquin si (o->stratum == STRATUM_AREA)
                {
                    f32 v = q < ZEPHYRUM ? 0.0f
                        : (f32)(log((f64)aqua->area[q]) / log(2.0))
                          * 12.0f;

                    r = g = b = v;
                }
                alioquin si (q >= ZEPHYRUM && aqua->lacus[q] > ZEPHYRUM)
                {
                    r = 120.0f;
                    g = 176.0f;
                    b = 222.0f;
                }
                alioquin si (   o->stratum != STRATUM_FLUMINA
                             && h          >= 0.0f && (area >= limen
                             || _fluminis_area(aqua, cx - gradus, c_z,
                             gradus)
                             >= limen * XVI
                             || _fluminis_area(aqua, cx, c_z - gradus,
                             gradus)
                             >= limen * XVI))
                {
                    r = 28.0f;
                    g = 74.0f;
                    b = 160.0f;
                }
            }
            _pixelum(&imago, x, y, r, g, b);
        }
    }
    si (flumina)
    {
        _flumina_pingere(o, flumina, &imago);
    }
    si (!imago_png_scribere(&imago, o->via, piscina).successus)
    {
        fprintf(stderr, "orbis: '%s' scribi non potest\n", o->via);
        redde FALSUM;
    }
    redde VERUM;
}

/* aqua prospectus cum margine; numeri imprimuntur */
interior OrbisAqua*
_aquam_parare (
    constans Optiones*    o,
    constans OrbisMundus* mundus,
                Piscina*  piscina,
                    s32   margo)
{
      clock_t  initium = clock();
    OrbisAqua* a = orbis_aquam_computare(piscina, mundus,
        o->centrum_x - o->latus / II - margo,
        o->centrum_z - o->latus / II - margo, o->latus + II * margo);
    s32 flumina  = ZEPHYRUM;
    s32 stantes  = ZEPHYRUM;
    s32 maxima   = ZEPHYRUM;
    s32 k;

    si (!a)
    {
        redde NIHIL;
    }
    per (k = ZEPHYRUM; k < a->latus * a->latus; k++)
    {
        stantes += a->lacus[k] > ZEPHYRUM ? I : ZEPHYRUM;
        si (a->lacus[k] == ZEPHYRUM)
        {
            flumina += a->area[k] >= mundus->formula.fluminis_limen
                ? I : ZEPHYRUM;
            maxima = a->area[k] > maxima ? a->area[k] : maxima;
        }
    }
    {
        /* quot cellae aqua stante quam profunda tegantur */
        s32 limites[VI] = { I, II, IV, VIII, XVI, XXXII };
        s32 numeri[VII] = { 0, 0, 0, 0, 0, 0, 0 };
        s32 g;
        s32 incisae = ZEPHYRUM;
        s32 incisio = ZEPHYRUM;

        /* fauces: exemplar cellae cuiusque septimae */
        per (k = ZEPHYRUM; k < a->latus * a->latus; k += VII)
        {
            s32 d = orbis_altitudo(mundus, a->x0 + k % a->latus,
                a->z0 + k / a->latus) - a->altitudo[k];

            si (a->lacus[k] != ORBIS_MARE && d > FIXUS_UNUM)
            {
                incisae++;
                incisio = d > incisio ? d : incisio;
            }
        }
        printf("fauces (exemplar 1/7): cellae incisae %d, incisio"
            " maxima %.0f unitates\n", incisae,
            (f64)incisio / (f64)FIXUS_UNUM);
        per (k = ZEPHYRUM; k < a->latus * a->latus; k++)
        {
            s32 p = a->aqua[k] - a->altitudo[k];

            si (a->lacus[k] == ORBIS_MARE || p <= ZEPHYRUM)
            {
                perge;
            }
            per (g = ZEPHYRUM; g < VI
                && p >= limites[g] * FIXUS_UNUM; g++)
            {
            }
            numeri[g]++;
        }
        printf("aqua stans, cellae per profunditatem (unitates):"
            " <1 %d, <2 %d, <4 %d, <8 %d, <16 %d, <32 %d, plus %d\n",
            numeri[0], numeri[I], numeri[II], numeri[III], numeri[IV],
            numeri[V], numeri[VI]);
    }
    printf("aqua: fenestra %d cellae (margo %d), %.2f s; lacus %d"
        " (cellae %d); cellae fluminis %d; area maxima %d\n",
        a->latus, margo,
        (f64)(clock() - initium) / (f64)CLOCKS_PER_SEC, a->lacuum,
        stantes, flumina, maxima);
    redde a;
}

/* quantum margo intersit: cellae fluminis partis mediae cum margine
 * dato et cum quadruplo */
interior b32
_marginem_metiri (
       constans Optiones* o,
    constans OrbisMundus* mundus,
                 Piscina* piscina)
{
          s32 latior = o->margo * IV
              > ZEPHYRUM ? o->margo * IV : LXIV;
    OrbisAqua* a = _aquam_parare(o, mundus, piscina, o->margo);
    OrbisAqua* b = _aquam_parare(o, mundus, piscina, latior);
          s32  limen = mundus->formula.fluminis_limen;
          s32  flumina = ZEPHYRUM;
          s32  differunt = ZEPHYRUM;
          s32  lacus_differunt = ZEPHYRUM;
          s32  j;
          s32  k;

    si (!a || !b)
    {
        redde FALSUM;
    }
    per (j = ZEPHYRUM; j < o->latus; j++)
    {
        per (k = ZEPHYRUM; k < o->latus; k++)
        {
            s32 cx   = o->centrum_x - o->latus / II + k;
            s32 c_z  = o->centrum_z - o->latus / II + j;
            s32 p    = _index_aquae(a, cx, c_z);
            s32 q    = _index_aquae(b, cx, c_z);
            b32 fa   = a->lacus[p] == ZEPHYRUM && a->area[p] >= limen;
            b32 fb   = b->lacus[q] == ZEPHYRUM && b->area[q] >= limen;

            flumina    += fb ? I : ZEPHYRUM;
            differunt  += fa != fb ? I : ZEPHYRUM;
            lacus_differunt += (a->lacus[p] > ZEPHYRUM)
                != (b->lacus[q] > ZEPHYRUM) ? I : ZEPHYRUM;
        }
    }
    printf("mensura: pars media %d cellae; margo %d contra %d:"
        " cellae fluminis %d, differunt %d; cellae lacus differunt"
        " %d\n", o->latus, o->margo, latior, flumina, differunt,
        lacus_differunt);
    redde VERUM;
}

/* latus terrae ab occidente ad orientem per centrum */
interior b32
_sectionem_pingere (
       constans Optiones* o,
    constans OrbisMundus* mundus,
                 Piscina* piscina)
{
    Imago imago;
      s32 n     = o->pixela;
      s32 alta  = n * III / VIII;
      /* unitates per pixelum, idem in utramque partem ante
       * exaggerationem */
      f32 passus   = (f32)(o->latus * ORBIS_CELLA) / (f32)n;
      s32 maris_y  = alta * III / IV;
      s32 x;
      s32 y;

    memset(&imago, ZEPHYRUM, magnitudo(imago));
    imago.latitudo = (i32)n;
    imago.altitudo = (i32)alta;
    imago.pixela   = (i8*)piscina_allocare(piscina,
        (memoriae_index)n * (memoriae_index)alta * IV);
    si (!imago.pixela)
    {
        redde FALSUM;
    }
    per (x = ZEPHYRUM; x < n; x++)
    {
        s32 cx;
        s32 c_z;
        f32 h;
        s32 summum;

        _cella(o, x, n / II, &cx, &c_z);
        h       = _unitates(orbis_altitudo(mundus, cx, c_z));
        summum  = maris_y - (s32)(h * (f32)o->exaggeratio / passus);
        per (y = ZEPHYRUM; y < alta; y++)
        {
            /* vitta: quantum terra hodierna variat (XXIV unitates) */
            s32 vitta = maris_y - (s32)(24.0f * (f32)o->exaggeratio
                      / passus);

            si (y >= summum)
            {
                _pixelum(&imago, x, y, 96.0f, 104.0f, 92.0f);
            }
            alioquin si (y >= maris_y)
            {
                _pixelum(&imago, x, y, 86.0f, 130.0f, 176.0f);
            }
            alioquin
            {
                _pixelum(&imago, x, y, 214.0f, 226.0f, 235.0f);
            }
            si (y == maris_y)
            {
                _pixelum(&imago, x, y, 40.0f, 80.0f, 160.0f);
            }
            si (y == vitta && (x / IV) % II == ZEPHYRUM)
            {
                _pixelum(&imago, x, y, 220.0f, 180.0f, 30.0f);
            }
        }
    }
    /* signum M unitatum (prospectus longinquus), in summo sinistro */
    per (x = VIII; x < VIII + (s32)(1000.0f / passus); x++)
    {
        _pixelum(&imago, x, VIII, 220.0f, 40.0f, 40.0f);
        _pixelum(&imago, x, IX, 220.0f, 40.0f, 40.0f);
    }
    si (!imago_png_scribere(&imago, o->via, piscina).successus)
    {
        fprintf(stderr, "orbis: '%s' scribi non potest\n", o->via);
        redde FALSUM;
    }
    redde VERUM;
}

interior OrbisFlumina*
_flumina_parare (
    constans OrbisMundus* mundus,
      constans OrbisAqua* aqua,
                 Piscina* piscina)
{
         clock_t  initium  = clock();
    OrbisFlumina* f        = orbis_flumina_computare(piscina, mundus,
        aqua);
    s32 fines[V]    = { 0, 0, 0, 0, 0 };
    s32 lapsus[V]   = { 0, 0, 0, 0, 0 };
    s32 maximus     = ZEPHYRUM;
    s32 latissimum  = ZEPHYRUM;
    s32 k;

    si (!f)
    {
        redde NIHIL;
    }
    per (k = ZEPHYRUM; k < f->cursuum; k++)
    {
        fines[f->cursus[k].finis]++;
    }
    per (k = ZEPHYRUM; k < f->punctorum; k++)
    {
        s32 l = f->puncta[k].lapsus / FIXUS_UNUM;

        latissimum = f->puncta[k].latitudo > latissimum
            ? f->puncta[k].latitudo : latissimum;
        maximus = l > maximus ? l : maximus;
        si (f->puncta[k].lapsus > ZEPHYRUM)
        {
            lapsus[l < I ? ZEPHYRUM : l < II ? I : l < IV ? II
                : l < VIII ? III : IV]++;
        }
    }
    printf("flumina: %.2f s; cursus %d (in lacum %d, mare %d, flumen"
        " %d, marginem %d); puncta %d; latitudo maxima %.1f\n",
        (f64)(clock() - initium) / (f64)CLOCKS_PER_SEC, f->cursuum,
        fines[ORBIS_FINIS_LACUS], fines[ORBIS_FINIS_MARE],
        fines[ORBIS_FINIS_FLUMEN], fines[ORBIS_FINIS_MARGO],
        f->punctorum, (f64)_unitates(latissimum));
    printf("lapsus per altitudinem: <1 %d, <2 %d, <4 %d, <8 %d, plus"
        " %d; maximus %d\n", lapsus[ZEPHYRUM], lapsus[I], lapsus[II],
        lapsus[III], lapsus[IV], maximus);
    redde f;
}

s32
principale (
      integer   argc,
    character** argv)
{
       Optiones  optiones;
    OrbisMundus  mundus;
        Piscina* piscina;
            b32  bene;

    si (provenientia_respondere((s32)argc, argv, &provenientia_orbis))
    {
        redde ZEPHYRUM;
    }
    si (!_optiones_legere(argc, argv, &optiones))
    {
        redde usum_imprimere();
    }
    piscina = piscina_generare_dynamicum("orbis",
        (memoriae_index)1536 * MXXIV * MXXIV);
    si (!piscina)
    {
        fprintf(stderr, "orbis: memoria deest\n");
        redde I;
    }
    mundus = orbis_mundus(optiones.semen);
    si (optiones.lacus_profundum >= ZEPHYRUM)
    {
        mundus.formula.lacus_profundum = optiones.lacus_profundum;
    }
    si (optiones.insula > ZEPHYRUM)
    {
        mundus.formula.insulae_latus = optiones.insula;
    }
    si (optiones.lacus_summum > ZEPHYRUM)
    {
        mundus.formula.lacus_summum = optiones.lacus_summum;
    }
    si (optiones.fluminis_limen > ZEPHYRUM)
    {
        mundus.formula.fluminis_limen = optiones.fluminis_limen;
    }
    _numeros_imprimere(&optiones, &mundus);
    si (optiones.stratum == STRATUM_MENSURA)
    {
        bene = _marginem_metiri(&optiones, &mundus, piscina);
    }
    alioquin si (optiones.stratum == STRATUM_SECTIO)
    {
        bene = _sectionem_pingere(&optiones, &mundus, piscina);
    }
    alioquin si (   optiones.stratum == STRATUM_FLUMINA
                 || optiones.stratum == STRATUM_DECURSUS)
    {
        OrbisAqua* aqua = _aquam_parare(&optiones, &mundus,
            piscina, optiones.margo);
        OrbisFlumina* flumina = aqua ? _flumina_parare(&mundus, aqua,
            piscina) : NIHIL;

        bene = flumina && (optiones.stratum == STRATUM_FLUMINA
            ? _tabulam_pingere(&optiones, &mundus, aqua, NIHIL,
            flumina, piscina)
            : _decursum_pingere(&optiones, aqua, flumina, piscina));
    }
    alioquin si (optiones.stratum >= STRATUM_PLAGA)
    {
        OrbisAqua* aqua = _aquam_parare(&optiones, &mundus, piscina,
            optiones.margo);
        OrbisSolum* solum = aqua ? orbis_solum_computare(piscina,
            &mundus, aqua) : NIHIL;

        si (solum)
        {
            s32 numeri[ORBIS_PLAGAE_NUMERUS];
            s32 cellae = solum->latus * solum->latus;
            s32 k;

            memset(numeri, ZEPHYRUM, magnitudo(numeri));
            per (k = ZEPHYRUM; k < cellae; k++)
            {
                numeri[solum->plaga[k]]++;
            }
            printf("plagae (centesimae cellarum):");
            per (k = ZEPHYRUM; k < ORBIS_PLAGAE_NUMERUS; k++)
            {
                printf(" %s %.1f", orbis_plagae_titulus(k),
                    100.0 * (f64)numeri[k] / (f64)cellae);
            }
            printf("\n");
        }
        bene = solum && _tabulam_pingere(&optiones, &mundus, aqua,
            solum, NIHIL, piscina);
    }
    alioquin si (   optiones.stratum == STRATUM_AQUA
                 || optiones.stratum == STRATUM_AREA)
    {
        OrbisAqua* aqua = _aquam_parare(&optiones, &mundus, piscina,
            optiones.margo);

        bene = aqua && _tabulam_pingere(&optiones, &mundus, aqua,
            NIHIL, NIHIL, piscina);
    }
    alioquin
    {
        bene = _tabulam_pingere(&optiones, &mundus, NIHIL, NIHIL,
            NIHIL, piscina);
    }
    piscina_destruere(piscina);
    redde bene ? ZEPHYRUM : I;
}
