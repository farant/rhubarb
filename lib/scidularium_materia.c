/* scidularium_materia.c - vide scidularium_materia.h */

#include "scidularium_materia.h"
#include "fixus.h"
#include "superficies.h"
#include "textura_genita.h"
#include "tofus.h"
#include "tofus_superficies.h"
#include <math.h>
#include <string.h>

#define UNUM      FIXUS_UNUM
#define DIMIDIUM  FIXUS_DIMIDIUM
#define PI        3.14159265f
#define LATUS     SCIDULARII_MATERIAE_LATUS
#define CELLA     SCIDULARII_ORNAMENTI_LATUS

interior s32
_centesimae (
    s32 n)
{
    redde (UNUM * n) / C;
}

/* strepitus cuius cellae non quadratae sunt: cellae_u secundum u,
 * cellae_v secundum v; repetit */
interior s32
_fibra (
    s32 u,
    s32 v,
    i32 cellae_u,
    i32 cellae_v,
    i32 semen)
{
    s32 x   = (u & (UNUM - I)) * (s32)cellae_u;
    s32 y   = (v & (UNUM - I)) * (s32)cellae_v;
    i32 i   = (i32)(x >> XVI);
    i32 j   = (i32)(y >> XVI);
    s32 fx  = fixus_gradatio(ZEPHYRUM, UNUM, x & (UNUM - I));
    s32 fy  = fixus_gradatio(ZEPHYRUM, UNUM, y & (UNUM - I));
    i32 k   = (i + I) % cellae_u;
    i32 l   = (j + I) % cellae_v;

    redde fixus_misce(
        fixus_misce(fixus_fortuitum(i, j, semen),
            fixus_fortuitum(k, j, semen), fx),
        fixus_misce(fixus_fortuitum(i, l, semen),
            fixus_fortuitum(k, l, semen), fx), fy);
}

interior i8*
_octeti (
    Piscina* piscina,
      Imago* imago,
        i32  latitudo,
        i32  altitudo)
{
    imago->latitudo = latitudo;
    imago->altitudo = altitudo;
    imago->pixela = (i8*)piscina_conari_allocare(piscina,
        (memoriae_index)latitudo * altitudo * IV);
    redde imago->pixela;
}

/* tres imagines generatae in duas */
interior b32
_componere (
    constans TexturaGenita* t,
                   Piscina* piscina,
        ScidulariumMateria* exitus)
{
    i32 k;

    si (   !_octeti(piscina, &exitus->color, LATUS, LATUS)
        || !_octeti(piscina, &exitus->normales, LATUS, LATUS))
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < LATUS * LATUS * IV; k += IV)
    {
        memcpy(exitus->color.pixela + k, t->color.pixela + k, III);
        exitus->color.pixela[k + III] = t->physica.pixela[k + I];
        memcpy(exitus->normales.pixela + k, t->normales.pixela + k, II);
        exitus->normales.pixela[k + II]   = t->physica.pixela[k];
        exitus->normales.pixela[k + III]  = 255;
    }
    redde VERUM;
}


/* ==================================================
 * Corium
 * ================================================== */

b32
scidularium_corium_generare (
    Piscina* piscina,
      Imago* exitus)
{
      Superficies* s = superficies_creare(piscina, LATUS);
    TexturaGenita  t;
              s32  passus = UNUM / (s32)LATUS;
              i32  x;
              i32  y;
              i32  k;

    si (!s)
    {
        redde FALSUM;
    }
    per (y = ZEPHYRUM; y < LATUS; y++)
    {
        per (x = ZEPHYRUM; x < LATUS; x++)
        {
            s32 u       = (s32)x * passus + passus / II;
            s32 v       = (s32)y * passus + passus / II;
            s32 macula  = fixus_moles(u, v, III, IV, 11u);
            s32 color[III];
            s32 prima;
            s32 secunda;
            s32 a_x;
            s32 a_y;
            s32 tumor;
            s32 tonus;
            i32 signum;

            /* grana inaequalia: cellulae paulum detortae */
            u += fixus_moles(u, v, X, II, 12u) / XL;
            v += fixus_moles(u, v, X, II, 13u) / XL;
            fixus_cellulae(u & (UNUM - I), v & (UNUM - I), XLIV, 14u,
                &prima, &secunda, &signum, &a_x, &a_y);
            tumor = fixus_gradatio(ZEPHYRUM, _centesimae(XLII), secunda
                - prima);
            tumor = fixus_duc(tumor, _centesimae(LXXV)
                + fixus_fortuitum(signum, I, 15u) / IV);
            tonus = _centesimae(LXX) + fixus_duc(tumor,
                _centesimae(XX)) + fixus_duc(macula - DIMIDIUM,
                    _centesimae(XXXIV));
            color[ZEPHYRUM]  = tonus;
            color[I]         = tonus;
            color[II]        = tonus;
            superficies_miscere(s, x, y, color, tumor / II + macula
                / V, _centesimae(LXIV) - fixus_duc(tumor,
                    _centesimae(XXII)) + fixus_duc(macula - DIMIDIUM,
                    _centesimae(XX)), UNUM, UNUM);
        }
    }
    si (   !superficies_finire(s, _centesimae(I) / III, piscina, &t)
        || !_octeti(piscina, exitus, LATUS, LATUS))
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < LATUS * LATUS * IV; k += IV)
    {
        exitus->pixela[k]        = t.normales.pixela[k];
        exitus->pixela[k + I]    = t.normales.pixela[k + I];
        exitus->pixela[k + II]   = t.color.pixela[k];
        exitus->pixela[k + III]  = t.physica.pixela[k + I];
    }
    redde VERUM;
}


/* ==================================================
 * Lignum
 * ================================================== */

/* pori: cavi breves secundum fibras; quantum cavi, [0, UNUM] */
interior s32
_cavum_ligni (
    s32 u,
    s32 v,
    i32 cellae_u,
    i32 cellae_v,
    s32 pars,
    i32 semen)
{
    s32 y = (v & (UNUM - I)) * (s32)cellae_v;
    i32 j = (i32)(y >> XVI);
    s32 x   = ((u + fixus_fortuitum(j, VII, semen)) & (UNUM - I))
        * (s32)cellae_u;
    i32 i   = (i32)(x >> XVI);
    s32 fx  = x & (UNUM - I);
    s32 fy  = (y & (UNUM - I)) - DIMIDIUM;
    s32 longitudo;

    si (fixus_fortuitum(i, j, semen) >= pars)
    {
        redde ZEPHYRUM;
    }
    longitudo = _centesimae(XXX) + fixus_duc(fixus_fortuitum(i, j, semen
        + I), _centesimae(LXV));
    si (fx >= longitudo)
    {
        redde ZEPHYRUM;
    }
    fy = fy < ZEPHYRUM ? -fy : fy;
    redde fixus_duc(UNUM - fixus_gradatio(_centesimae(XII),
        _centesimae(XLV), fy), fixus_duc(fixus_gradatio(ZEPHYRUM,
        _centesimae(VIII), fx), UNUM - fixus_gradatio(longitudo
        - _centesimae(XII), longitudo, fx)));
}

interior vacuum
_lignum_pingere (
    Superficies* s,
            i32  x,
            i32  y,
            s32  u,
            s32  v)
{
    hic_manens constans s32 CLARUM[III] = { 41000, 25600, 14300 };
    hic_manens constans s32 FUSCUM[III] = { 19800, 10600, 5600 };
                        s32 color[III];
                        s32 unda;
                        s32 anulus;
                        s32 serum;
                        s32 tenuis;
                        s32 cavum;
                        s32 t;
                        i32 k;

    /* anuli anni: lineae longae quae undant, ora serotina acuta */
    unda = _fibra(u, v, II, II, 21u) + _fibra(u, v, V, III, 22u) / III
        + _fibra(u, v, XIII, VII, 23u) / XVI;
    t       = v * VI + unda * II + _fibra(u, v, III, XL, 24u) / X;
    anulus  = t & (UNUM - I);
    serum   = fixus_duc(fixus_gradatio(_centesimae(X),
        _centesimae(LXXXVIII), anulus), UNUM - fixus_gradatio(
        _centesimae(LXXXVIII), UNUM, anulus));
    serum   = fixus_duc(serum, _centesimae(XLV) + fixus_duc(
        fixus_fortuitum((i32)((t >> XVI) % VI), III, 25u),
        _centesimae(LV)));
    tenuis  = (_fibra(u, v, XII, CXXVIII, 26u) * II + _fibra(u, v, XXX,
        CCLVI, 27u)) / III;
    cavum   = _cavum_ligni(u, v, XXIV, CC, _centesimae(XX) + serum
        / III, 28u);
    t      = _cavum_ligni(u, v, XL, CCLVI, _centesimae(XXV), 29u);
    cavum  = cavum > t ? cavum : t;
    t = fixus_coge(fixus_duc(serum, _centesimae(LII)) + fixus_duc(tenuis
        - DIMIDIUM, _centesimae(LX)) + fixus_duc(_fibra(u, v, III, II,
        30u), _centesimae(XXXIV)), ZEPHYRUM, UNUM);
    per (k = ZEPHYRUM; k < III; k++)
    {
        color[k] = fixus_misce(CLARUM[k], FUSCUM[k], t);
        color[k] = fixus_misce(color[k], FUSCUM[k] / II,
            fixus_duc(cavum, _centesimae(XLVIII)));
    }
    superficies_miscere(s, x, y, color, fixus_coge(_centesimae(LXX)
        + fixus_duc(serum, _centesimae(XIV)) + fixus_duc(tenuis
        - DIMIDIUM, _centesimae(XVI)) - fixus_duc(cavum,
        _centesimae(XXX)), ZEPHYRUM, UNUM), fixus_coge(
        _centesimae(XLIV) - fixus_duc(serum, _centesimae(XII))
        + fixus_duc(tenuis - DIMIDIUM, _centesimae(XX))
        + fixus_duc(cavum, _centesimae(XL)), ZEPHYRUM, UNUM), UNUM
        - fixus_duc(cavum, _centesimae(LV)), UNUM);
}

b32
scidularium_lignum_generare (
               Piscina* piscina,
    ScidulariumMateria* exitus)
{
      Superficies* s = superficies_creare(piscina, LATUS);
    TexturaGenita  t;
              s32  passus = UNUM / (s32)LATUS;
              i32  x;
              i32  y;

    si (!s)
    {
        redde FALSUM;
    }
    per (y = ZEPHYRUM; y < LATUS; y++)
    {
        per (x = ZEPHYRUM; x < LATUS; x++)
        {
            _lignum_pingere(s, x, y, (s32)x * passus + passus / II,
                (s32)y * passus + passus / II);
        }
    }
    redde superficies_finire(s, _centesimae(I) / III, piscina, &t)
        && _componere(&t, piscina, exitus);
}

b32
scidularium_tofum_generare (
               Piscina* piscina,
    ScidulariumMateria* exitus)
{
    TofusSuperficiesPetitio petitio;
              TexturaGenita t;
                        f32 valores[TOFUS_PARAMETRA];
                        i32 k;

    per (k = ZEPHYRUM; k < TOFUS_PARAMETRA; k++)
    {
        valores[k] = TOFUS_FAMILIA.parametra[k].initialis;
    }
    petitio.valores  = valores;
    petitio.semen    = V;
    petitio.latus    = LATUS;
    petitio.facies   = TOFUS_FACIES_DURA;
    redde tofus_superficies_generare(&petitio, piscina, &t)
        && _componere(&t, piscina, exitus);
}


/* ==================================================
 * Ornamenta
 * ================================================== */

nomen structura {
     i8* alpha;          /* canalis IV imaginis */
    i32  latitudo;
    i32  initium;        /* cellae */
    b32  transversa;     /* x et y mutantur: pars altera anguli */
} Tabella;

/* calamus rotundus; omnia in partibus cellae */
interior vacuum
_punctum (
    constans Tabella* t,
                 f32  x,
                 f32  y,
                 f32  radius)
{
    f32 px  = (t->transversa ? y : x) * (f32)CELLA;
    f32 py  = (t->transversa ? x : y) * (f32)CELLA;
    f32 r   = radius * (f32)CELLA;
    s32 i;
    s32 j;

    per (j = (s32)(py - r) - I; j <= (s32)(py + r) + II; j++)
    {
        per (i = (s32)(px - r) - I; i <= (s32)(px + r) + II; i++)
        {
            f32  dx  = (f32)i + 0.5f - px;
            f32  dy  = (f32)j + 0.5f - py;
            f32  a   = r + 0.5f - (f32)sqrt((f64)(dx * dx + dy * dy));
             i8* p;
            i32  v;

            si (   i < ZEPHYRUM || j < ZEPHYRUM || i >= (s32)CELLA
                || j >= (s32)CELLA || a <= 0.0f)
            {
                perge;
            }
            v  = a >= 1.0f ? 255u : (i32)(a * 255.0f);
            p  = t->alpha + ((i32)j * t->latitudo + t->initium + (i32)i)
                * IV;
            si (v > (i32)*p)
            {
                *p = (i8)v;
            }
        }
    }
}

/* folium acutum a (x, y), @angulus in gradibus (0 dextrorsum, XC
 * deorsum), @flexus curvat */
interior vacuum
_folium (
    constans Tabella* t,
                 f32  x,
                 f32  y,
                 f32  angulus,
                 f32  longitudo,
                 f32  latitudo,
                 f32  flexus)
{
    i32 k;

    per (k = ZEPHYRUM; k <= CC; k++)
    {
        f32 u = (f32)k / 200.0f;
        f32 a = (angulus + flexus * u) * PI / 180.0f;

        _punctum(t, x, y, 0.004f + latitudo * 0.5f * (f32)pow(
            sin((f64)(PI * (f32)pow((f64)u, 0.8))), 1.25));
        x += (f32)cos((f64)a) * longitudo / 200.0f;
        y += (f32)sin((f64)a) * longitudo / 200.0f;
    }
}

/* voluta: a (x, y) versus @angulum procedit, curvatura crescente, et
 * in globulum desinit */
interior vacuum
_voluta (
    constans Tabella* t,
                 f32  x,
                 f32  y,
                 f32  angulus,
                 f32  longitudo,
                 f32  gyrus,
                 f32  latitudo)
{
    f32 a = angulus * PI / 180.0f;
    i32 k;

    per (k = ZEPHYRUM; k <= CD; k++)
    {
        f32 u = (f32)k / 400.0f;

        _punctum(t, x, y, latitudo * 0.5f * (0.45f + 0.75f
            * (f32)sin((f64)(PI * u)) * (1.0f - 0.4f * u)));
        a += gyrus * PI / 180.0f * 3.0f * u * u / 400.0f;
        x += (f32)cos((f64)a) * longitudo / 400.0f;
        y += (f32)sin((f64)a) * longitudo / 400.0f;
    }
    _punctum(t, x, y, latitudo * 0.85f);
}

interior vacuum
_angulum_pingere (
    constans Tabella* t)
{
    /* folia ad medium; volutae secundum oras */
    _folium(t, 0.07f, 0.07f, 45.0f, 0.74f, 0.13f, 0.0f);
    _folium(t, 0.15f, 0.13f, 24.0f, 0.56f, 0.10f, 14.0f);
    _voluta(t, 0.06f, 0.05f, 2.0f, 0.98f, 400.0f, 0.040f);
    _voluta(t, 0.52f, 0.045f, 2.0f, 0.60f, 330.0f, 0.032f);
    _folium(t, 0.44f, 0.06f, 62.0f, 0.15f, 0.060f, -30.0f);
    _punctum(t, 0.50f, 0.33f, 0.021f);
    _punctum(t, 0.58f, 0.36f, 0.015f);
    _punctum(t, 0.05f, 0.05f, 0.036f);
}

interior vacuum
_flosculum_pingere (
    constans Tabella* t)
{
    s32 latus;

    _folium(t, 0.50f, 0.56f, -90.0f, 0.50f, 0.14f, 0.0f);
    _folium(t, 0.50f, 0.52f, 90.0f, 0.43f, 0.055f, 0.0f);
    per (latus = -1; latus <= I; latus += II)
    {
        f32 f = (f32)latus;

        _folium(t, 0.50f + f * 0.03f, 0.54f, -90.0f + f * 34.0f, 0.44f,
            0.115f, f * 26.0f);
        _folium(t, 0.50f + f * 0.04f, 0.57f, -90.0f + f * 72.0f, 0.38f,
            0.095f, f * 30.0f);
        _voluta(t, 0.50f + f * 0.01f, 0.60f, 90.0f - f * 62.0f, 0.78f,
            f * 430.0f, 0.042f);
        _folium(t, 0.50f + f * 0.01f, 0.80f, 90.0f - f * 52.0f, 0.24f,
            0.075f, -f * 50.0f);
        _punctum(t, 0.50f + f * 0.135f, 0.13f, 0.018f);
    }
    _punctum(t, 0.50f, 0.965f, 0.024f);
    _punctum(t, 0.50f, 0.585f, 0.046f);
}

b32
scidularium_ornamenta_pingere (
    Piscina* piscina,
      Imago* exitus)
{
    Tabella t;

    si (!_octeti(piscina, exitus, CELLA * II, CELLA))
    {
        redde FALSUM;
    }
    memset(exitus->pixela, ZEPHYRUM, (memoriae_index)CELLA * CELLA * II
        * IV);
    t.alpha       = exitus->pixela + III;
    t.latitudo    = CELLA * II;
    t.initium     = ZEPHYRUM;
    t.transversa  = FALSUM;
    _angulum_pingere(&t);
    t.transversa = VERUM;
    _angulum_pingere(&t);
    t.transversa  = FALSUM;
    t.initium     = CELLA;
    _flosculum_pingere(&t);
    redde VERUM;
}


/* ==================================================
 * Materia ex picturis
 * ================================================== */

#define NORMALIUM_VIS      0.25     /* deviatio communis */
#define NORMALIUM_LIMES    0.95
#define ORAE               XVI
#define ASPERITAS_MINIMA   140u     /* 0.55 */
#define ASPERITAS_SPATIUM  102u     /* ad 0.95 */

/* octetus medius et deviatio canalis */
interior f64
_canalem_metiri (
    constans Imago* imago,
               i32  canalis,
               f64* medium)
{
    i32 numeri[CCLVI];
    i32 n      = imago->latitudo * imago->altitudo;
    i32 summa  = ZEPHYRUM;
    f64 d      = 0.0;
    i32 k;

    memset(numeri, ZEPHYRUM, magnitudo(numeri));
    per (k = ZEPHYRUM; k < n; k++)
    {
        numeri[imago->pixela[k * IV + canalis]]++;
    }
    per (k = ZEPHYRUM; k < CCLV; k++)
    {
        summa += numeri[k];
        si (summa * II >= n)
        {
            frange;
        }
    }
    *medium = (f64)k;
    per (k = ZEPHYRUM; k < CCLVI; k++)
    {
        f64 x = (f64)k - *medium;

        d += x * x * (f64)numeri[k];
    }
    redde sqrt(d / (f64)n);
}

/* orae oppositae ad medium commune: correctio intra ORAE pixela
 * evanescit, minutiae manent. : inter pixela trans suturam */
interior vacuum
_suturam_lenire (
     i8* linea,
    i32  numerus,
    i32  passus)
{
    i32 j;
    i32 k;

    si (numerus < ORAE * IV)
    {
        redde;
    }
    per (j = ZEPHYRUM; j < II; j++)
    {
         i8* a = linea + j;
         i8* b = linea + (memoriae_index)(numerus - I) * passus + j;
        s32  d = (s32)*b - (s32)*a;

        per (k = ZEPHYRUM; k < ORAE; k++)
        {
            s32 c = d * (s32)(ORAE - k) / (s32)(ORAE * II);
            s32 u = (s32)a[k * passus] + c;
            s32 v = (s32)*(b - k * passus) - c;

            a[k * passus]      = (i8)(u < 0 ? 0 : u > 255 ? 255 : u);
            *(b - k * passus)  = (i8)(v < 0 ? 0 : v > 255 ? 255 : v);
        }
    }
}

interior b32
_par (
    constans Imago* a,
    constans Imago* b)
{
    redde b->pixela && b->latitudo == a->latitudo
        && b->altitudo == a->altitudo;
}

b32
scidularium_materiam_componere (
               Piscina* piscina,
        constans Imago* color,
        constans Imago* normales,
        constans Imago* asperitates,
    ScidulariumMateria* exitus)
{
    f64 media[II];
    f64 vis = 0.0;
    i32 n;
    i32 k;

    si (   !color || !color->pixela || color->latitudo == ZEPHYRUM
        || color->altitudo == ZEPHYRUM
        || (normales && !_par(color, normales))
        || (asperitates && !_par(color, asperitates))
        || !_octeti(piscina, &exitus->color, color->latitudo,
            color->altitudo)
        || !_octeti(piscina, &exitus->normales, color->latitudo,
            color->altitudo))
    {
        redde FALSUM;
    }
    n = color->latitudo * color->altitudo;
    si (normales)
    {
        f64 a = _canalem_metiri(normales, ZEPHYRUM, &media[ZEPHYRUM]);
        f64 b = _canalem_metiri(normales, I, &media[I]);

        /* vis una ambobus, ne directiones distorqueantur */
        vis = sqrt((a * a + b * b) * 0.5);
        vis = vis > 0.5 ? NORMALIUM_VIS / vis : 0.0;
    }
    per (k = ZEPHYRUM; k < n; k++)
    {
         i8* c = exitus->color.pixela + k * IV;
         i8* d = exitus->normales.pixela + k * IV;
        f64  x = 0.0;
        f64  y = 0.0;
        f64  m;

        memcpy(c, color->pixela + k * IV, III);
        c[III] = (i8)(asperitates ? ASPERITAS_MINIMA
            + asperitates->pixela[k * IV] * ASPERITAS_SPATIUM / CCLV
            : 191u);
        si (vis > 0.0)
        {
            x = ((f64)normales->pixela[k * IV] - media[ZEPHYRUM]) * vis;
            y = ((f64)normales->pixela[k * IV + I] - media[I]) * vis;
            m = sqrt(x * x + y * y);
            si (m > NORMALIUM_LIMES)
            {
                x *= NORMALIUM_LIMES / m;
                y *= NORMALIUM_LIMES / m;
            }
        }
        d[ZEPHYRUM]  = (i8)(127.5 + x * 127.5 + 0.5);
        d[I]         = (i8)(127.5 + y * 127.5 + 0.5);
        d[II]        = CCLV;
        d[III]       = CCLV;
    }
    per (k = ZEPHYRUM; k < color->altitudo; k++)
    {
        _suturam_lenire(exitus->normales.pixela + k * color->latitudo
            * IV, color->latitudo, IV);
    }
    per (k = ZEPHYRUM; k < color->latitudo; k++)
    {
        _suturam_lenire(exitus->normales.pixela + k * IV,
            color->altitudo, color->latitudo * IV);
    }
    redde VERUM;
}
