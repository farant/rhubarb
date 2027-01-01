/* charta_signa.c - vide charta_signa.h */

#include "charta_signa.h"
#include <math.h>
#include <string.h>

#define PUNCTA  LXIV
#define PI_BIS  6.2831853f

/* signum quod ducitur: coordinatae suae (altitudo = 1, y sursum) */
nomen structura {
    Charta* c;
       f32  x;
       f32  y;
       f32  s;
       i32  semen;
       i32  sortes;
} Signum;

interior f32
_sors (
    Signum* g,
       f32  imum,
       f32  summum)
{
    redde imum + (summum - imum)
        * charta_sors(g->semen, (s32)g->sortes++, 71);
}

/* puncta signi in pixela chartae */
interior vacuum
_vertere (
    constans Signum* g,
       constans f32* p,
                s32  n,
                f32* q)
{
    s32 k;

    per (k = ZEPHYRUM; k < n; k++)
    {
        q[k * II]      = g->x + p[k * II] * g->s;
        q[k * II + I]  = g->y - p[k * II + I] * g->s;
    }
}

interior vacuum
_stilo (
          Signum* g,
             i32  atramentum,
             f32  latitudo,
             f32  tremor,
    constans f32* p,
             s32  n)
{
    ChartaStilus stilus = charta_stilus(atramentum, latitudo);
             f32 q[PUNCTA * II];

    stilus.tremor = tremor;
    _vertere(g, p, n, q);
    charta_ducere(g->c, &stilus, q, n);
}

interior vacuum
_recta (
    Signum* g,
       i32  atramentum,
       f32  latitudo,
       f32  x0,
       f32  y0,
       f32  x1,
       f32  y1)
{
    f32 p[IV];

    p[ZEPHYRUM]  = x0;
    p[I]         = y0;
    p[II]        = x1;
    p[III]       = y1;
    _stilo(g, atramentum, latitudo, 0.6f, p, II);
}

interior vacuum
_tegere (
          Signum* g,
    constans f32* p,
             s32  n)
{
    f32 q[PUNCTA * II];

    _vertere(g, p, n, q);
    charta_tegere(g->c, q, n);
}

interior vacuum
_lavare (
          Signum* g,
             i32  atramentum,
             f32  vis,
    constans f32* p,
             s32  n)
{
    f32 q[PUNCTA * II];

    _vertere(g, p, n, q);
    si (atramentum == CHARTA_LAVATIO_FUSCA)
    {
        charta_lavare(g->c, atramentum, vis, g->y - g->s * 0.5f, g->y,
            q, n);
        redde;
    }
    charta_implere(g->c, atramentum, vis, q, n);
}

/* arcus ellipsis ab angulo a ad b (partes circuli, 0 dextra, 0.25
 * summum) */
interior s32
_arcus (
    f32* p,
    s32  n,
    f32  x,
    f32  y,
    f32  rx,
    f32  ry,
    f32  a,
    f32  b)
{
    s32 k;

    per (k = ZEPHYRUM; k < n; k++)
    {
        f64 t = (f64)(PI_BIS * (a + (b - a) * (f32)k / (f32)(n - I)));

        p[k * II]      = x + rx * (f32)cos(t);
        p[k * II + I]  = y + ry * (f32)sin(t);
    }
    redde n;
}


/* ==================================================
 * Mons
 * ================================================== */

interior f32
_profilum (
    constans ChartaMons* m,
                    f32  u)
{
    f32 t = (u * 0.5f + 0.5f) * (f32)(CHARTA_PROFILI_PUNCTA - I);
    s32 k;

    si (t <= 0.0f || t >= (f32)(CHARTA_PROFILI_PUNCTA - I))
    {
        redde 0.0f;
    }
    k = (s32)t;
    redde m->profilum[k] + (m->profilum[k + I] - m->profilum[k])
        * (t - (f32)k);
}

vacuum
charta_montem (
              Charta* c,
 constans ChartaMons* mons)
{
             f32 ora[CHARTA_PROFILI_PUNCTA * II + IV];
             f32 dorsum[XII * II];
             f32 umbra[(CHARTA_PROFILI_PUNCTA + XXIV) * II];
    ChartaStilus stilus   = charta_stilus(CHARTA_FUSCUM, 3.4f);
             f32 grandis  = mons->altitudo / 110.0f;
             s32 cacumen  = ZEPHYRUM;
             s32 n        = ZEPHYRUM;
             f32 cx;
             f32 cy;
             s32 k;
             s32 hachurae;

    grandis = grandis < 0.42f ? 0.42f : grandis
        > 1.25f ? 1.25f : grandis;
    per (k = ZEPHYRUM; k < CHARTA_PROFILI_PUNCTA; k++)
    {
        f32 u = (f32)k / (f32)(CHARTA_PROFILI_PUNCTA - I) * 2.0f - 1.0f;
        f32 h = mons->profilum[k];
        f32 r = (charta_sors(mons->semen, k, III) - 0.5f)
            * mons->asperitas * 0.10f * (h > 0.08f ? 1.0f : 0.0f);

        ora[k * II]      = mons->x + u * mons->semilatus;
        ora[k * II + I]  = mons->y - (h + r) * mons->altitudo;
        si (ora[k * II + I] < ora[cacumen * II + I])
        {
            cacumen = k;
        }
    }
    cx = ora[cacumen * II];
    cy = ora[cacumen * II + I];
    si (mons->tenuis)
    {
        stilus                 = charta_stilus(CHARTA_FUSCUM, 2.3f);
        stilus.acumen_primum   = 0.1f;
        stilus.acumen_ultimum  = 0.1f;
        charta_ducere(c, &stilus, ora, CHARTA_PROFILI_PUNCTA);
        redde;
    }
    charta_tegere(c, ora, CHARTA_PROFILI_PUNCTA);

    /* DORSUM: a cacumine deorsum serpit, lucem ab umbra dividit */
    per (k = ZEPHYRUM; k < XII; k++)
    {
        f32 t = (f32)k / 11.0f;
        f32 e = (charta_sors(mons->semen, k, XI) - 0.5f)
            * mons->semilatus * (0.06f + 0.13f * mons->asperitas)
            * (k > ZEPHYRUM ? 1.0f : 0.0f);

        dorsum[k * II]      = cx + (mons->x + mons->semilatus * 0.10f
            - cx) * t + e + (f32)sin((f64)(t * 5.0f
            + charta_sors(mons->semen, I, XII) * 6.0f))
            * mons->semilatus * 0.055f * t;
        dorsum[k * II + I]  = cy + (mons->y - cy) * t * 0.94f;
    }
    /* umbra diluta: a dorso ad oram dextram */
    per (k = ZEPHYRUM; k < XII; k++)
    {
        umbra[n * II]      = dorsum[(XI - k) * II];
        umbra[n * II + I]  = dorsum[(XI - k) * II + I];
        n++;
    }
    per (k = cacumen; k < CHARTA_PROFILI_PUNCTA; k++)
    {
        umbra[n * II]      = ora[k * II];
        umbra[n * II + I]  = ora[k * II + I];
        n++;
    }
    charta_lavare(c, CHARTA_LAVATIO_FUSCA, 0.85f,
        cy + (mons->y - cy) * 0.45f, mons->y - 2.0f, umbra, n);

    /* HACHURAE: a dorso oblique deorsum, lateri dextro parallelae */
    hachurae = (s32)(mons->altitudo / (4.6f + grandis * 2.4f));
    per (k = I; k < hachurae; k++)
    {
        f32 t = (f32)k / (f32)hachurae;
        f32 i = t * 11.0f;
        s32 j = (s32)i;
        f32 x0     = dorsum[j * II] + (dorsum[j * II + II]
            - dorsum[j * II]) * (i - (f32)j);
        f32 y0     = dorsum[j * II + I] + (dorsum[j * II + III]
            - dorsum[j * II + I]) * (i - (f32)j);
        f32 longa  = mons->semilatus * (0.20f + 0.50f
            * charta_sors(mons->semen, k, XXI)) * (1.05f - t * 0.75f);
        f32 clivus = mons->altitudo / mons->semilatus
            * (0.55f + 0.2f * charta_sors(mons->semen, k, XXII));
        f32 x1;
        f32 y1;

        /* intra oram et supra pedem maneat */
        per (;;)
        {
            f32 u;

            x1  = x0 + longa;
            y1  = y0 + longa * clivus;
            u   = (x1 - mons->x) / mons->semilatus;
            si (   longa < 5.0f || (y1 <= mons->y - 1.0f
                && mons->y - _profilum(mons, u) * mons->altitudo
                    < y1 - 1.0f))
            {
                frange;
            }
            longa *= 0.82f;
        }
        si (longa < 5.0f)
        {
            perge;
        }
        stilus                  = charta_stilus(CHARTA_FUSCUM,
            1.5f + grandis * 0.9f);
        stilus.acumen_ultimum  = 0.15f;
        stilus.acumen_primum   = 0.9f;
        stilus.tremor          = 0.8f;
        charta_lineam(c, &stilus, x0 + 1.0f, y0, x1, y1);
    }
    /* latus luce plenum: pauca vestigia */
    per (k = ZEPHYRUM; k < (s32)(mons->altitudo / 26.0f); k++)
    {
        f32 t   = 0.22f + 0.6f * charta_sors(mons->semen, k, XXXI);
        f32 u   = (cx - mons->x) / mons->semilatus - 0.85f * t
            * (0.35f + 0.5f * charta_sors(mons->semen, k, XXXII));
        f32 h   = _profilum(mons, u) * 0.80f;
        f32 x0  = mons->x + u * mons->semilatus;
        f32 l   = mons->semilatus * (0.08f + 0.10f
            * charta_sors(mons->semen, k, XXXIII));

        si (h * mons->altitudo < 14.0f)
        {
            perge;
        }
        stilus                 = charta_stilus(CHARTA_FUSCUM, 1.6f);
        stilus.acumen_ultimum  = 0.1f;
        charta_lineam(c, &stilus, x0, mons->y - h * mons->altitudo,
            x0 - l, mons->y - h * mons->altitudo
            + l * mons->altitudo / mons->semilatus * 0.8f);
    }
    stilus                 = charta_stilus(CHARTA_FUSCUM,
        2.0f + 0.9f * grandis);
    stilus.acumen_ultimum  = 0.2f;
    si (mons->altitudo > 40.0f)
    {
        charta_ducere(c, &stilus, dorsum, (s32)(VII
            + (mons->semen & III)));
    }
    /* ora: sinistra tenuis, dextra gravis */
    stilus                 = charta_stilus(CHARTA_FUSCUM,
        1.9f + 0.9f * grandis);
    stilus.acumen_primum   = 0.3f;
    stilus.acumen_ultimum  = 1.0f;
    charta_ducere(c, &stilus, ora, cacumen + I);
    stilus                 = charta_stilus(CHARTA_FUSCUM,
        2.6f + 1.5f * grandis);
    stilus.acumen_primum   = 0.9f;
    stilus.acumen_ultimum  = 0.3f;
    charta_ducere(c, &stilus, ora + cacumen * II,
        CHARTA_PROFILI_PUNCTA - cacumen);
}


/* ==================================================
 * Arbores
 * ================================================== */

interior vacuum
_piceam (
    Signum* g)
{
    f32 p[VI];
    f32 lata = _sors(g, 0.25f, 0.32f);
    s32 k;

    p[ZEPHYRUM] = -lata;  p[I]   = 0.12f;
    p[II]       = 0.0f;   p[III] = 1.0f;
    p[IV]       = lata;   p[V]   = 0.12f;
    _tegere(g, p, III);
    _recta(g, CHARTA_FUSCUM, 1.7f, 0.0f, 1.0f, 0.0f, 0.0f);
    per (k = I; k <= IV; k++)
    {
        f32 t = (f32)k / 4.0f;
        f32 y = 1.0f - t * 0.72f;
        f32 l = lata * t * _sors(g, 0.85f, 1.15f);

        _recta(g, CHARTA_FUSCUM, 1.6f, 0.0f, y, -l, y - 0.14f);
        _recta(g, CHARTA_FUSCUM, 2.5f, 0.0f, y, l, y - 0.14f);
    }
}

interior vacuum
_pinum (
    Signum* g)
{
    f32 p[XVI * II];
    s32 k;

    _recta(g, CHARTA_FUSCUM, 2.0f, 0.0f, 0.0f, 0.0f, 0.95f);
    per (k = ZEPHYRUM; k < III; k++)
    {
        f32 y = 0.42f + 0.24f * (f32)k;
        f32 l = 0.36f - 0.09f * (f32)k;
        f32 e = _sors(g, -0.07f, 0.07f);

        (vacuum)_arcus(p, XII, e, y, l, 0.12f, 0.0f, 0.5f);
        _tegere(g, p, XII);
        _stilo(g, CHARTA_FUSCUM, 1.8f, 0.8f, p, XII);
        _recta(g, CHARTA_FUSCUM, 1.6f, e - l, y, e + l, y - 0.02f);
        _recta(g, CHARTA_FUSCUM, 1.5f, e + l * 0.3f, y + 0.02f,
            e + l * 0.75f, y + 0.03f);
    }
}

interior vacuum
_frondosam (
    Signum* g)
{
    f32 p[XXXII * II];
    f32 r       = _sors(g, 0.33f, 0.40f);
    f32 lobi    = (f32)(V + (s32)(_sors(g, 0.0f, 2.9f)));
    f32 phasis  = _sors(g, 0.0f, 6.0f);
    s32 k;

    _recta(g, CHARTA_FUSCUM, 2.1f, 0.0f, 0.0f, 0.0f, 0.34f);
    per (k = ZEPHYRUM; k < XXV; k++)
    {
        f32 t = PI_BIS * (f32)k / 24.0f;
        f32 q = r * (0.90f + 0.20f * (f32)fabs(sin((f64)(t * lobi * 0.5f
            + phasis))));

        p[k * II]      = q * (f32)cos((f64)t);
        p[k * II + I]  = 0.60f + q * 0.95f * (f32)sin((f64)t);
    }
    _tegere(g, p, XXIV);
    _stilo(g, CHARTA_FUSCUM, 1.8f, 0.7f, p, XXV);
    per (k = ZEPHYRUM; k < III; k++)
    {
        f32 y = 0.72f - 0.15f * (f32)k;

        _recta(g, CHARTA_FUSCUM, 1.6f, r * 0.80f, y, r * _sors(g, 0.0f,
            0.30f), y - 0.09f);
    }
}

interior vacuum
_cupressum (
    Signum* g)
{
    f32 p[IX * II];
    f32 l = _sors(g, 0.11f, 0.15f);
    s32 k;

    per (k = ZEPHYRUM; k < IX; k++)
    {
        f32 t = (f32)k / 8.0f;
        f32 y = t < 0.5f ? t * 2.0f : 2.0f - t * 2.0f;

        p[k * II]      = (t < 0.5f ? -l : l)
            * (f32)sqrt((f64)(y * (1.0f - y) * 3.2f) + 0.0);
        p[k * II + I]  = 0.08f + y * 0.92f;
    }
    _tegere(g, p, IX);
    _stilo(g, CHARTA_FUSCUM, 1.8f, 0.4f, p, IX);
    _recta(g, CHARTA_FUSCUM, 2.4f, l * 0.45f, 0.78f, l * 0.50f, 0.18f);
    _recta(g, CHARTA_FUSCUM, 1.8f, 0.0f, 0.10f, 0.0f, 0.0f);
}

interior vacuum
_pineam (
    Signum* g)
{
    f32 p[XXIV * II];
    f32 l = _sors(g, 0.36f, 0.44f);
    f32 e = _sors(g, -0.06f, 0.06f);

    _recta(g, CHARTA_FUSCUM, 2.1f, 0.0f, 0.0f, e, 0.66f);
    _recta(g, CHARTA_FUSCUM, 1.5f, e, 0.50f, e - l * 0.5f, 0.70f);
    (vacuum)_arcus(p, XXI, e, 0.70f, l, 0.24f, -0.04f, 0.54f);
    _tegere(g, p, XXI);
    _stilo(g, CHARTA_FUSCUM, 1.9f, 0.8f, p, XXI);
    _recta(g, CHARTA_FUSCUM, 2.2f, e - l, 0.68f, e + l, 0.67f);
    _recta(g, CHARTA_FUSCUM, 1.5f, e + l * 0.25f, 0.76f, e + l * 0.8f,
        0.75f);
}

interior vacuum
_paludem (
    Signum* g)
{
    s32 k;

    per (k = -II; k <= II; k++)
    {
        f32 x = (f32)k * 0.17f;

        _recta(g, CHARTA_FUSCUM, 1.6f, x, 0.0f, x * 1.5f, _sors(g,
            0.45f,
            0.85f));
    }
    _recta(g, CHARTA_CAERULEUM, 1.9f, -0.75f, -0.05f, 0.7f, -0.05f);
    _recta(g, CHARTA_CAERULEUM, 1.6f, -0.35f, -0.22f, 0.95f, -0.22f);
}

interior vacuum
_herbam (
    Signum* g)
{
    _recta(g, CHARTA_FUSCUM, 1.5f, -0.10f, 0.0f, -0.50f, 0.75f);
    _recta(g, CHARTA_FUSCUM, 1.5f, 0.0f, 0.0f, 0.05f, 1.0f);
    _recta(g, CHARTA_FUSCUM, 1.5f, 0.10f, 0.0f, 0.55f, 0.70f);
}


/* ==================================================
 * Saxa
 * ================================================== */

interior vacuum
_tholum (
    Signum* g,
       b32  sectus)
{
    f32 p[XXIV * II];
    f32 l      = sectus ? 0.62f : _sors(g, 0.72f, 0.82f);
    s32 n      = _arcus(p, XXI, 0.0f, 0.0f, l, 1.0f, 0.5f, sectus
        ? 0.17f : 0.0f);
    s32 k;

    si (sectus)
    {
        p[n * II]      = p[n * II - II] + 0.03f;
        p[n * II + I]  = 0.0f;
        n++;
    }
    _tegere(g, p, n);
    si (sectus)
    {
        f32 x = p[n * II - II];
        f32 y = p[n * II - III];

        _stilo(g, CHARTA_FUSCUM, 2.7f, 0.8f, p, n - I);
        _recta(g, CHARTA_FUSCUM, 4.2f, x - 0.03f, y, x, 0.0f);
        {
            f32 u[VIII];

            u[ZEPHYRUM] = x;         u[I]   = y;
            u[II]       = x + 0.02f; u[III] = 0.02f;
            u[IV]       = x - 0.36f; u[V]   = 0.10f;
            u[VI]       = x - 0.40f; u[VII] = y + 0.10f;
            _lavare(g, CHARTA_LAVATIO_FUSCA, 0.75f, u, IV);
        }
        /* paries sectus: lineae rectae */
        per (k = I; k < V; k++)
        {
            f32 d = 0.085f * (f32)k;

            _recta(g, CHARTA_FUSCUM, 1.8f, x - 0.02f - d, y
                + 0.05f * (f32)k, x - d, y * _sors(g, 0.05f, 0.45f));
        }
        redde;
    }
    _stilo(g, CHARTA_FUSCUM, 3.0f, 0.8f, p, n);
    {
        f32 u[XXIV * II];
        s32 m = _arcus(u, XII, 0.0f, 0.0f, l, 1.0f, 0.0f, 0.22f);

        m += _arcus(u + m * II, XII, -0.10f, 0.0f, l * 0.72f, 0.96f,
            0.22f, 0.0f);
        _lavare(g, CHARTA_LAVATIO_FUSCA, 0.75f, u, m);
    }
    /* petra foliatim soluta: arcus dextri intra arcum */
    per (k = I; k <= IV; k++)
    {
        f32 q = 1.0f - 0.13f * (f32)k;

        (vacuum)_arcus(p, XII, 0.02f, 0.0f, l * q, q, 0.02f,
            0.20f - 0.03f * (f32)k + _sors(g, -0.02f, 0.03f));
        _stilo(g, CHARTA_FUSCUM, 1.8f, 0.7f, p, XII);
    }
    (vacuum)_arcus(p, XII, 0.0f, 0.0f, l * 0.72f, 0.80f, 0.36f, 0.45f);
    _stilo(g, CHARTA_FUSCUM, 1.5f, 0.6f, p, XII);
}

interior vacuum
_acus (
    Signum* g)
{
    s32 k;

    per (k = ZEPHYRUM; k < V; k++)
    {
        hic_manens constans f32 loca[V] = {
            -0.44f, 0.42f, -0.20f, 0.22f, 0.02f };
        f32 h = k == IV ? 1.0f : _sors(g, 0.50f, 0.85f);
        f32 x = loca[k];
        f32 l = 0.12f;
        f32 p[X];

        p[ZEPHYRUM] = x - l;         p[I]    = 0.0f;
        p[II]       = x - l * 0.45f; p[III]  = h * 0.72f;
        p[IV]       = x;             p[V]    = h;
        p[VI]       = x + l * 0.6f;  p[VII]  = h * 0.66f;
        p[VIII]     = x + l;         p[IX]   = 0.0f;
        _tegere(g, p, V);
        _stilo(g, CHARTA_FUSCUM, 2.3f, 0.6f, p, III);
        _stilo(g, CHARTA_FUSCUM, 3.2f, 0.6f, p + IV, III);
        _recta(g, CHARTA_FUSCUM, 1.7f, x + l * 0.15f, h * 0.70f,
            x + l * 0.30f, h * 0.10f);
        _recta(g, CHARTA_FUSCUM, 1.7f, x + l * 0.45f, h * 0.45f,
            x + l * 0.60f, h * 0.05f);
    }
}

interior vacuum
_struem (
    Signum* g)
{
    hic_manens constans f32 saxa[V][IV] = {
        { -0.40f, 0.22f, 0.36f, 0.24f }, { 0.38f, 0.20f, 0.36f, 0.22f },
        { -0.14f, 0.55f, 0.36f, 0.20f }, { 0.28f, 0.58f, 0.24f, 0.18f },
        { 0.04f, 0.84f, 0.24f, 0.16f }
    };
    f32 p[XX * II];
    s32 k;

    per (k = ZEPHYRUM; k < V; k++)
    {
        f32 e = _sors(g, -0.05f, 0.05f);

        (vacuum)_arcus(p, XVII, saxa[k][ZEPHYRUM] + e, saxa[k][I],
            saxa[k][II], saxa[k][III], 0.0f, 1.0f);
        _tegere(g, p, XVI);
        _stilo(g, CHARTA_FUSCUM, 2.2f, 0.9f, p, XVII);
        _recta(g, CHARTA_FUSCUM, 1.6f, saxa[k][ZEPHYRUM] + e
            + saxa[k][II] * 0.75f, saxa[k][I] + 0.03f,
            saxa[k][ZEPHYRUM] + e + saxa[k][II] * 0.3f,
            saxa[k][I] - saxa[k][III] * 0.6f);
    }
}

interior vacuum
_pinnas (
    Signum* g)
{
    s32 k;

    per (k = ZEPHYRUM; k < III; k++)
    {
        f32 x = -0.78f + 0.42f * (f32)k;
        f32 h = _sors(g, 0.50f, 0.72f) + (k == I ? 0.28f : 0.0f);
        f32 p[VIII];

        /* lamina ad dextram inclinata, a sinistra praerupta */
        p[ZEPHYRUM] = x;          p[I]   = 0.0f;
        p[II]       = x + 0.40f;  p[III] = h;
        p[IV]       = x + 0.56f;  p[V]   = h * 0.72f;
        p[VI]       = x + 0.52f;  p[VII] = 0.0f;
        _tegere(g, p, IV);
        _stilo(g, CHARTA_FUSCUM, 2.4f, 0.6f, p, III);
        _recta(g, CHARTA_FUSCUM, 3.3f, p[IV], p[V], p[VI], p[VII]);
        p[ZEPHYRUM]  = x + 0.30f;
        p[I]         = 0.0f;
        _lavare(g, CHARTA_LAVATIO_FUSCA, 0.75f, p, IV);
        _recta(g, CHARTA_FUSCUM, 1.6f, x + 0.43f, h * 0.76f, x + 0.33f,
            h * 0.20f);
        _recta(g, CHARTA_FUSCUM, 1.6f, x + 0.50f, h * 0.58f, x + 0.43f,
            h * 0.10f);
    }
}

interior vacuum
_iugum (
    Signum* g)
{
    f32 p[XII];
    s32 k;

    p[ZEPHYRUM] = -1.15f; p[I]    = 0.0f;
    p[II]       = -0.35f; p[III]  = 0.46f;
    p[IV]       = 0.30f;  p[V]    = 0.92f;
    p[VI]       = 0.50f;  p[VII]  = 0.80f;
    p[VIII]     = 0.58f;  p[IX]   = 0.35f;
    p[X]        = 0.80f;  p[XI]   = 0.0f;
    _tegere(g, p, VI);
    _stilo(g, CHARTA_FUSCUM, 2.4f, 1.0f, p, III);
    _stilo(g, CHARTA_FUSCUM, 3.6f, 0.9f, p + IV, IV);
    /* strata clivo parallela, in facie praerupta */
    per (k = I; k < VI; k++)
    {
        f32 t = (f32)k / 6.0f;

        _recta(g, CHARTA_FUSCUM, 1.7f, 0.42f + 0.22f * t,
            0.84f * (1.0f - t) + 0.02f, 0.42f + 0.22f * t
            - _sors(g, 0.25f, 0.6f), (0.84f * (1.0f - t)) * 0.62f);
    }
}

interior vacuum
_circum (
    Signum* g)
{
    f32 p[XX * II];
    s32 n = _arcus(p, XVII, 0.0f, 0.12f, 0.80f, 0.85f, 0.52f, -0.02f);
    s32 k;

    _stilo(g, CHARTA_FUSCUM, 3.2f, 1.2f, p, n);
    per (k = I; k < XIV; k++)
    {
        f64 t = (f64)(PI_BIS * (0.03f + 0.44f * (f32)k / 14.0f));
        f32 q = _sors(g, 0.60f, 0.78f);

        _recta(g, CHARTA_FUSCUM, 1.7f, 0.80f * (f32)cos(t),
            0.12f + 0.85f * (f32)sin(t), 0.80f * q * (f32)cos(t),
            0.12f + 0.85f * q * (f32)sin(t) - 0.04f);
    }
    (vacuum)_arcus(p, XVII, 0.0f, 0.18f, 0.32f, 0.13f, 0.0f, 1.0f);
    _tegere(g, p, XVI);
    _lavare(g, CHARTA_LAVATIO_CAERULEA, 1.0f, p, XVI);
    _stilo(g, CHARTA_CAERULEUM, 2.2f, 0.5f, p, XVII);
}

interior vacuum
_igniferum (
    Signum* g)
{
    /* conus latus, cratere aperto cum lacu */
    f32 p[XXXII * II];
    f32 r = 0.62f;
    s32 n;
    s32 k;

    p[ZEPHYRUM] = -1.75f;  p[I]   = 0.0f;
    p[II]       = -1.15f; p[III] = 0.30f;
    p[IV]       = -r;     p[V]   = 0.86f;
    n = III + _arcus(p + VI, XV, 0.0f, 0.86f, r, 0.20f, 0.5f, 0.0f);
    p[n * II] = 1.12f; p[n * II + I] = 0.32f; n++;
    p[n * II]     = 1.75f;  p[n * II + I] = 0.0f;  n++;
    _tegere(g, p, n);
    _stilo(g, CHARTA_FUSCUM, 2.4f, 1.2f, p, III);
    _stilo(g, CHARTA_FUSCUM, 3.8f, 1.2f, p + (n - III) * II, III);
    /* latera radiata */
    per (k = ZEPHYRUM; k < XXII; k++)
    {
        f32 t   = (f32)k / 21.0f;
        f64 a   = (f64)(PI_BIS * (0.53f + 0.44f * t));
        f32 x0  = r * (f32)cos(a);
        f32 y0  = 0.86f + 0.20f * (f32)sin(a) - 0.03f;
        f32 l   = _sors(g, 0.25f, 0.55f) * (t > 0.5f ? 1.35f : 0.7f);

        _recta(g, CHARTA_FUSCUM, t > 0.5f ? 2.3f : 1.6f, x0, y0,
            x0 * (1.0f + l * 1.35f), y0 - l * (0.80f
            + 0.12f * (f32)cos(a)));
    }
    /* paries interior post lacum */
    (vacuum)_arcus(p, XXV, 0.0f, 0.86f, r, 0.20f, 0.0f, 1.0f);
    _tegere(g, p, XXIV);
    _stilo(g, CHARTA_FUSCUM, 2.8f, 0.9f, p, XXV);
    per (k = I; k < XII; k++)
    {
        f64 a = (f64)(PI_BIS * (0.04f + 0.42f * (f32)k / 12.0f));

        _recta(g, CHARTA_FUSCUM, 1.6f, r * (f32)cos(a), 0.86f
            + 0.20f * (f32)sin(a), r * 0.90f * (f32)cos(a), 0.80f
            + 0.15f * (f32)sin(a));
    }
    (vacuum)_arcus(p, XXV, 0.0f, 0.81f, r * 0.72f, 0.115f, 0.0f, 1.0f);
    _tegere(g, p, XXIV);
    _lavare(g, CHARTA_LAVATIO_CAERULEA, 1.0f, p, XXIV);
    _stilo(g, CHARTA_CAERULEUM, 2.2f, 0.5f, p, XXV);
    _recta(g, CHARTA_CAERULEUM, 1.6f, -0.22f, 0.82f, 0.10f, 0.82f);
    _recta(g, CHARTA_CAERULEUM, 1.6f, -0.04f, 0.77f, 0.26f, 0.77f);
}


/* ==================================================
 * Opera hominum
 * ================================================== */

interior vacuum
_castellum (
    Signum* g)
{
    /* turris fracta cum muro ruinoso */
    f32 turris[XVIII];
    f32 murus[XII];

    murus[ZEPHYRUM] = -0.62f; murus[I]    = 0.0f;
    murus[II]       = -0.62f; murus[III]  = 0.38f;
    murus[IV]       = -0.42f; murus[V]    = _sors(g, 0.30f, 0.50f);
    murus[VI]       = 0.45f;  murus[VII]  = _sors(g, 0.25f, 0.42f);
    murus[VIII]     = 0.62f;  murus[IX]   = 0.16f;
    murus[X]        = 0.66f;  murus[XI]   = 0.0f;
    _tegere(g, murus, VI);
    _stilo(g, CHARTA_RUBRUM, 2.8f, 0.7f, murus, VI);
    turris[ZEPHYRUM] = -0.24f; turris[I]    = 0.0f;
    turris[II]       = -0.22f; turris[III]  = 1.0f;
    turris[IV]       = -0.10f; turris[V]    = 1.0f;
    turris[VI]       = -0.09f; turris[VII]  = 0.88f;
    turris[VIII]     = 0.03f;  turris[IX]   = 0.88f;
    turris[X]        = 0.05f;  turris[XI]   = 0.98f;
    turris[XII]      = 0.14f;  turris[XIII] = 0.76f;
    turris[XIV]      = 0.22f;  turris[XV]   = 0.66f;
    turris[XVI]      = 0.24f;  turris[XVII] = 0.0f;
    _tegere(g, turris, IX);
    _stilo(g, CHARTA_RUBRUM, 3.2f, 0.5f, turris, IX);
    _recta(g, CHARTA_RUBRUM, 3.0f, -0.05f, 0.62f, -0.05f, 0.48f);
    _recta(g, CHARTA_RUBRUM, 2.0f, 0.10f, 0.60f, 0.10f, 0.05f);
    _recta(g, CHARTA_RUBRUM, 2.0f, 0.17f, 0.52f, 0.17f, 0.05f);
    _recta(g, CHARTA_RUBRUM, 2.4f, -0.80f, 0.0f, 0.82f, 0.0f);
}

interior vacuum
_castra (
    Signum* g)
{
    f32 p[VI];

    p[ZEPHYRUM] = -0.62f; p[I]   = 0.0f;
    p[II]       = 0.0f;   p[III] = 0.88f;
    p[IV]       = 0.62f;  p[V]   = 0.0f;
    _tegere(g, p, III);
    _stilo(g, CHARTA_RUBRUM, 2.8f, 0.5f, p, III);
    _recta(g, CHARTA_RUBRUM, 2.4f, 0.0f, 0.62f, -0.16f, 0.0f);
    _recta(g, CHARTA_RUBRUM, 2.4f, 0.0f, 0.62f, 0.16f, 0.0f);
    _recta(g, CHARTA_RUBRUM, 2.2f, -0.05f, 0.84f, 0.09f, 1.05f);
    _recta(g, CHARTA_RUBRUM, 2.2f, -0.72f, 0.0f, 0.72f, 0.0f);
}

interior vacuum
_antrum (
    Signum* g)
{
    f32 p[XIV * II];

    (vacuum)_arcus(p, XI, 0.0f, 0.0f, 0.62f, 1.0f, 0.5f, 0.0f);
    _tegere(g, p, XI);
    _stilo(g, CHARTA_FUSCUM, 2.4f, 0.4f, p, XI);
    (vacuum)_arcus(p, XI, 0.04f, 0.0f, 0.36f, 0.70f, 0.5f, 0.0f);
    _lavare(g, CHARTA_FUSCUM, 1.0f, p, XI);
}

/* domus cum fastigio, medium pedis ad (x, y) */
interior vacuum
_domum (
    Signum* g,
       f32  x,
       f32  y,
       f32  semis,
       f32  altitudo)
{
    f32 p[XII];

    p[ZEPHYRUM] = x - semis;  p[I]   = y;
    p[II]       = x - semis;  p[III] = y + altitudo * 0.55f;
    p[IV]       = x;          p[V]   = y + altitudo;
    p[VI]       = x + semis;  p[VII] = y + altitudo * 0.55f;
    p[VIII]     = x + semis;  p[IX]  = y;
    p[X]        = x - semis;  p[XI]  = y;
    _tegere(g, p, V);
    _stilo(g, CHARTA_RUBRUM, 2.4f, 0.4f, p, VI);
    _recta(g, CHARTA_RUBRUM, 2.0f, x - semis * 1.2f,
        y + altitudo * 0.48f, x, y + altitudo * 1.03f);
    _recta(g, CHARTA_RUBRUM, 2.8f, x + semis * 1.2f,
        y + altitudo * 0.48f, x, y + altitudo * 1.03f);
    _recta(g, CHARTA_RUBRUM, 2.4f, x, y + 0.02f, x,
        y + altitudo * 0.26f);
}

interior vacuum
_oppidum (
    Signum* g)
{
    f32 p[X];

    /* turris post domos */
    p[ZEPHYRUM] = -0.13f; p[I]   = 0.20f;
    p[II]       = -0.13f; p[III] = 0.84f;
    p[IV]       = 0.0f;   p[V]   = 1.16f;
    p[VI]       = 0.13f;  p[VII] = 0.84f;
    p[VIII]     = 0.13f;  p[IX]  = 0.20f;
    _tegere(g, p, V);
    _stilo(g, CHARTA_RUBRUM, 2.8f, 0.4f, p, V);
    _recta(g, CHARTA_RUBRUM, 2.4f, -0.17f, 0.84f, 0.17f, 0.84f);
    _recta(g, CHARTA_RUBRUM, 2.6f, 0.0f, 0.72f, 0.0f, 0.60f);
    _domum(g, -0.54f, 0.16f, 0.20f, 0.46f);
    _domum(g, 0.53f, 0.18f, 0.21f, 0.48f);
    _domum(g, -0.22f, 0.0f, 0.23f, 0.50f);
    _domum(g, 0.28f, 0.0f, 0.21f, 0.44f);
}

interior vacuum
_portum (
    Signum* g)
{
    f32 p[XIV * II];

    /* nihil tegit: litus sub ancora manet */
    (vacuum)_arcus(p, IX, 0.0f, 0.96f, 0.10f, 0.10f, 0.0f, 1.0f);
    _stilo(g, CHARTA_RUBRUM, 2.4f, 0.2f, p, IX);
    _recta(g, CHARTA_RUBRUM, 3.2f, 0.0f, 0.86f, 0.0f, 0.02f);
    _recta(g, CHARTA_RUBRUM, 2.8f, -0.24f, 0.72f, 0.24f, 0.72f);
    (vacuum)_arcus(p, XI, 0.0f, 0.44f, 0.42f, 0.42f, 0.53f, 0.97f);
    _stilo(g, CHARTA_RUBRUM, 3.2f, 0.3f, p, XI);
    _recta(g, CHARTA_RUBRUM, 2.4f, -0.55f, 0.26f, -0.41f, 0.46f);
    _recta(g, CHARTA_RUBRUM, 2.4f, -0.25f, 0.34f, -0.41f, 0.46f);
    _recta(g, CHARTA_RUBRUM, 2.4f, 0.55f, 0.26f, 0.41f, 0.46f);
    _recta(g, CHARTA_RUBRUM, 2.4f, 0.25f, 0.34f, 0.41f, 0.46f);
}

vacuum
charta_signum (
    Charta* c,
       i32  signum,
       f32  x,
       f32  y,
       f32  altitudo,
       i32  semen)
{
    Signum g;

    g.c       = c;
    g.x       = x;
    g.y       = y;
    g.s       = altitudo;
    g.semen   = semen;
    g.sortes  = ZEPHYRUM;
    commutatio (signum)
    {
        casus CHARTA_SIGNUM_PICEA:      _piceam(&g);          frange;
        casus CHARTA_SIGNUM_PINUS:      _pinum(&g);           frange;
        casus CHARTA_SIGNUM_FRONDOSA:   _frondosam(&g);       frange;
        casus CHARTA_SIGNUM_CUPRESSUS:  _cupressum(&g);       frange;
        casus CHARTA_SIGNUM_PINEA:      _pineam(&g);          frange;
        casus CHARTA_SIGNUM_PALUS:      _paludem(&g);         frange;
        casus CHARTA_SIGNUM_HERBA:      _herbam(&g);          frange;
        casus CHARTA_SIGNUM_THOLUS:     _tholum(&g, FALSUM);  frange;
        casus CHARTA_SIGNUM_DIMIDIUS:   _tholum(&g, VERUM);   frange;
        casus CHARTA_SIGNUM_ACUS:       _acus(&g);            frange;
        casus CHARTA_SIGNUM_STRUES:     _struem(&g);          frange;
        casus CHARTA_SIGNUM_PINNAE:     _pinnas(&g);          frange;
        casus CHARTA_SIGNUM_IUGUM:      _iugum(&g);           frange;
        casus CHARTA_SIGNUM_CIRCUS:     _circum(&g);          frange;
        casus CHARTA_SIGNUM_IGNIFER:    _igniferum(&g);       frange;
        casus CHARTA_SIGNUM_CASTELLUM:  _castellum(&g);       frange;
        casus CHARTA_SIGNUM_CASTRA:     _castra(&g);          frange;
        casus CHARTA_SIGNUM_ANTRUM:     _antrum(&g);          frange;
        casus CHARTA_SIGNUM_OPPIDUM:    _oppidum(&g);         frange;
        casus CHARTA_SIGNUM_PORTUS:     _portum(&g);          frange;
        ordinarius:                                           frange;
    }
}

vacuum
charta_rosam (
    Charta* c,
       f32  x,
       f32  y,
       f32  radius)
{
    Signum g;
       f32 p[XXV * II];
       s32 k;

    g.c       = c;
    g.x       = x;
    g.y       = y;
    g.s       = radius;
    g.semen   = c->semen;
    g.sortes  = ZEPHYRUM;
    (vacuum)_arcus(p, XXV, 0.0f, 0.0f, 0.52f, 0.52f, 0.0f, 1.0f);
    _stilo(&g, CHARTA_FUSCUM, 2.0f, 1.2f, p, XXV);
    /* radii breves primum, deinde quattuor longi */
    per (k = VII; k >= ZEPHYRUM; k--)
    {
        b32 longus_est = k < IV;
        f64 a = (f64)(PI_BIS * ((f32)k * 0.25f + (longus_est ? 0.0f
            : 0.125f)));
        f32 l   = !longus_est ? 0.44f : k == I ? 1.0f : 0.80f;
        f32 d   = longus_est ? 0.12f : 0.08f;
        f32 ax  = (f32)cos(a);
        f32 ay  = (f32)sin(a);
        f32 q[VIII];

        q[ZEPHYRUM] = 0.0f;                   q[I]   = 0.0f;
        q[II]       = d * (ax - ay);          q[III] = d * (ay + ax);
        q[IV]       = l * ax;                 q[V]   = l * ay;
        q[VI]       = d * (ax + ay);          q[VII] = d * (ay - ax);
        _tegere(&g, q, IV);
        _lavare(&g, k == I ? CHARTA_RUBRUM : CHARTA_FUSCUM, 0.95f, q,
            III);
        _stilo(&g, CHARTA_FUSCUM, 1.8f, 0.4f, q + II, III);
        _recta(&g, CHARTA_FUSCUM, 1.6f, 0.0f, 0.0f, q[IV], q[V]);
    }
    /* septentrio: crux parva supra radium, non littera */
    _recta(&g, CHARTA_RUBRUM, 3.0f, 0.0f, 1.08f, 0.0f, 1.36f);
    _recta(&g, CHARTA_RUBRUM, 3.0f, -0.09f, 1.26f, 0.09f, 1.26f);
}
