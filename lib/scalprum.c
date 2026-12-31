/* scalprum.c - vide scalprum.h */

#include "scalprum.h"
#include "mathematica.h"
#include <math.h>
#include <string.h>

#define GRADUS_MANUS     1.0f    /* motus manus in partes dividitur */
#define INCISI_PASSUS    0.7f    /* inter puncta incisa */
#define PERFECTI_MARGO   0.8f    /* tam prope fini: perfectus */
#define ORIS_SPATIUM     12.0f   /* in capite et fine via vera regit */
#define TANGENS_SPATIUM  3.0f    /* DIRECTUS: directio ante mucronem */
#define ABERRATIO_CITA   0.04f   /* per gradum manus */
#define ABERRATIO_MAXIMA 15.0f
#define PARS_FINIS       0.35f   /* tractus breves: finis arctior */
#define GRADUS_PER_RAD   57.29577951308232

interior f32
_radix (
    f32 x)
{
    redde (f32)sqrt((f64)x);
}

interior f32
_distantia (
    f32 ax,
    f32 ay,
    f32 bx,
    f32 by)
{
    redde _radix((ax - bx) * (ax - bx) + (ay - by) * (ay - by));
}

interior constans DuctusTractus*
_tractus (
    constans DuctusLittera* littera,
                       i32  k)
{
    redde &ductus_tractus[littera->primus + k];
}

ScalprumMores
scalprum_mores_ordinarii (vacuum)
{
    ScalprumMores m;

    m.initium                     = 20.0f;
    m.finis                       = 20.0f;
    m.sequela                     = 22.0f;
    m.erratio                     = 34.0f;
    m.fenestra                    = 14.0f;
    m.attractio                   = 0.5f;
    m.attractio_auxilii           = 0.85f;
    m.celeritas                   = 73.0f;
    m.cosinus                     = 0.5f;
    m.elegans_liber[ZEPHYRUM]     = 10.0f;
    m.elegans_liber[I]            = 5.0f;
    m.elegans_directus[ZEPHYRUM]  = 35.0f;
    m.elegans_directus[I]         = 20.0f;
    redde m;
}

f32
scalprum_tractus_longitudo (
    constans DuctusLittera* littera,
                       i32  tractus)
{
    constans DuctusTractus* t      = _tractus(littera, tractus);
                       f32  summa  = 0.0f;
                       f32  ax;
                       f32  ay;
                       f32  bx;
                       f32  by;
                       i32  k;

    ductus_punctum(t, ZEPHYRUM, &ax, &ay);
    per (k = I; k < t->numerus; k++)
    {
        ductus_punctum(t, k, &bx, &by);
        summa  += _distantia(ax, ay, bx, by);
        ax     = bx;
        ay     = by;
    }
    redde summa;
}

/* puncta aeque distant: via per passum dividitur */
interior vacuum
_viae_punctum (
    constans DuctusTractus* t,
                       f32  passus,
                       f32  via,
                       f32* x,
                       f32* y)
{
    f32 u = passus > 0.0f ? via / passus : 0.0f;
    f32 ax;
    f32 ay;
    f32 bx;
    f32 by;
    i32 k;

    u = u < 0.0f ? 0.0f : u;
    k = (i32)u;
    si (k + I >= t->numerus)
    {
        ductus_punctum(t, t->numerus - I, x, y);
        redde;
    }
    u -= (f32)k;
    ductus_punctum(t, k, &ax, &ay);
    ductus_punctum(t, k + I, &bx, &by);
    *x = ax + (bx - ax) * u;
    *y = ay + (by - ay) * u;
}

vacuum
scalprum_viae_punctum (
    constans DuctusLittera* littera,
                       i32  tractus,
                       f32  via,
                       f32* x,
                       f32* y)
{
    constans DuctusTractus* t = _tractus(littera, tractus);

    _viae_punctum(t, scalprum_tractus_longitudo(littera, tractus)
        / (f32)(t->numerus - I), via, x, y);
}

interior vacuum
_tractum_parare (
    Scalprum* s)
{
    s->incidit      = FALSUM;
    s->directus     = FALSUM;
    s->via          = 0.0f;
    s->summa        = 0.0f;
    s->pondus       = 0.0f;
    s->experimenta  = ZEPHYRUM;
    si (!scalprum_finitum(s))
    {
        s->longitudo  = scalprum_tractus_longitudo(s->littera,
            s->tractus);
        s->passus     = s->longitudo
            / (f32)(_tractus(s->littera, s->tractus)->numerus - I);
    }
}

vacuum
scalprum_litteram (
                  Scalprum* s,
    constans DuctusLittera* littera,
    constans ScalprumMores* mores)
{
    memset(s, ZEPHYRUM, magnitudo(*s));
    s->mores    = mores ? *mores : scalprum_mores_ordinarii();
    s->littera  = littera && littera->numerus <= SCALPRUM_TRACTUS_MAXIMI
        ? littera : NIHIL;
    _tractum_parare(s);
}

b32
scalprum_finitum (
    constans Scalprum* s)
{
    redde !s->littera || s->tractus >= s->littera->numerus;
}


/* ==================================================
 * Incisio
 * ================================================== */

interior vacuum
_incidere (
    Scalprum* s,
         f32  x,
         f32  y)
{
    ScalprumPunctum* p;

    si (s->incisorum > ZEPHYRUM)
    {
        p = &s->incisa[s->incisorum - I];
        si (_distantia(p->x, p->y, x, y) < INCISI_PASSUS)
        {
            redde;
        }
    }
    si (s->incisorum >= SCALPRUM_INCISA_MAXIMA)
    {
        redde;      /* manus tremens: linea iam satis plena est */
    }
    p       = &s->incisa[s->incisorum++];
    p->x    = x;
    p->y    = y;
    p->via  = s->via;
}

interior vacuum
_incipere (
    Scalprum* s,
         b32  directus)
{
    f32 x;
    f32 y;

    s->incidit    = VERUM;
    s->directus   = directus;
    s->via        = 0.0f;
    s->summa      = 0.0f;
    s->pondus     = 0.0f;
    s->incisorum  = ZEPHYRUM;
    _viae_punctum(_tractus(s->littera, s->tractus), s->passus, 0.0f, &x,
        &y);
    _incidere(s, x, y);
}

interior i32
_notae_tractus (
    constans Scalprum* s)
{
    constans f32* limites = s->directus ? s->mores.elegans_directus
        : s->mores.elegans_liber;
             f32 medium  = s->pondus > 0.0f ? s->summa / s->pondus
                 : 0.0f;

    redde medium < limites[I] ? III : medium < limites[ZEPHYRUM] ? II
        : I;
}

interior ScalprumEventus
_perficere (
    Scalprum* s)
{
    f32 x;
    f32 y;

    s->via = s->longitudo;
    _viae_punctum(_tractus(s->littera, s->tractus), s->passus, s->via,
        &x, &y);
    _incidere(s, x, y);
    s->notae[s->tractus] = _notae_tractus(s);
    s->tractus++;
    _tractum_parare(s);
    redde scalprum_finitum(s) ? SCALPRUM_LITTERA : SCALPRUM_TRACTUS;
}

interior ScalprumEventus
_errare (
    Scalprum* s)
{
    s->incidit  = FALSUM;
    s->via      = 0.0f;
    s->experimenta++;
    redde SCALPRUM_ERRAVIT;
}

vacuum
scalprum_deserere (
    Scalprum* s)
{
    s->incidit    = FALSUM;
    s->via        = 0.0f;
    s->incisorum  = ZEPHYRUM;
}


/* ==================================================
 * Liber
 * ================================================== */

/* punctum viae manui proximum inter via et via + fenestra */
interior f32
_proximum (
    constans Scalprum* s,
                  f32  x,
                  f32  y,
                  f32* via)
{
    constans DuctusTractus* t       = _tractus(s->littera, s->tractus);
                       f32  finis   = s->via + s->mores.fenestra;
                       f32  a       = s->via;
                       f32  optima  = -1.0f;
                       f32  ax;
                       f32  ay;

    finis = finis > s->longitudo ? s->longitudo : finis;
    _viae_punctum(t, s->passus, a, &ax, &ay);
    *via    = a;
    optima  = _distantia(x, y, ax, ay);
    dum (a < finis)
    {
        f32 b = a + s->passus > finis ? finis : a + s->passus;
        f32 bx;
        f32 by;
        f32 dx;
        f32 dy;
        f32 qq;
        f32 u;
        f32 d;

        _viae_punctum(t, s->passus, b, &bx, &by);
        dx  = bx - ax;
        dy  = by - ay;
        qq  = dx * dx + dy * dy;
        u   = qq > 0.0f ? ((x - ax) * dx + (y - ay) * dy) / qq : 0.0f;
        u   = u < 0.0f ? 0.0f : u > 1.0f ? 1.0f : u;
        d   = _distantia(x, y, ax + dx * u, ay + dy * u);
        si (d < optima)
        {
            optima  = d;
            *via    = a + (b - a) * u;
        }
        a   = b;
        ax  = bx;
        ay  = by;
    }
    redde optima;
}

interior vacuum
_aberrationem_discere (
    Scalprum* s,
         f32  dx,
         f32  dy)
{
    f32 l;

    s->aberratio_x += (dx - s->aberratio_x) * ABERRATIO_CITA;
    s->aberratio_y += (dy - s->aberratio_y) * ABERRATIO_CITA;
    l = _distantia(s->aberratio_x, s->aberratio_y, 0.0f, 0.0f);
    si (l > ABERRATIO_MAXIMA)
    {
        s->aberratio_x *= ABERRATIO_MAXIMA / l;
        s->aberratio_y *= ABERRATIO_MAXIMA / l;
    }
}

interior ScalprumEventus
_sequi (
    Scalprum* s,
         f32  x,
         f32  y)
{
    f32 via;
    f32 qx;
    f32 qy;
    f32 trahit;
    f32 ora;
    f32 d;

    /* Manus litteram totam paulum a loco ducit; ubi ansa parva est
     * (は, よ) punctum proximum tum haereret. Ergo aberratio manus
     * lente discitur et ante quaestionem demitur */
    (vacuum)_proximum(s, x - s->aberratio_x, y - s->aberratio_y, &via);
    _viae_punctum(_tractus(s->littera, s->tractus), s->passus, via, &qx,
        &qy);
    d = _distantia(x, y, qx, qy);

    si (d > s->mores.erratio)
    {
        redde _errare(s);
    }
    si (d > s->mores.sequela)
    {
        redde SCALPRUM_NIHIL;       /* mucro exspectat */
    }
    si (!(via > s->via))
    {
        redde SCALPRUM_NIHIL;
    }
    s->summa   += d * (via - s->via);
    s->pondus  += via - s->via;
    s->via     = via;
    trahit      = s->experimenta >= SCALPRUM_EXPERIMENTA
        ? s->mores.attractio_auxilii : s->mores.attractio;
    /* in capite et in fine linea in punctum verum cogitur */
    ora = s->longitudo - via < via ? s->longitudo - via : via;
    si (ora < ORIS_SPATIUM)
    {
        trahit += (1.0f - trahit) * (1.0f - ora / ORIS_SPATIUM);
    }
    _aberrationem_discere(s, x - qx, y - qy);
    _incidere(s, x + (qx - x) * trahit, y + (qy - y) * trahit);
    redde via > s->longitudo - PERFECTI_MARGO ? _perficere(s)
        : SCALPRUM_NIHIL;
}

ScalprumEventus
scalprum_premere (
    Scalprum* s,
         f32  x,
         f32  y)
{
    f32 ax;
    f32 ay;

    si (scalprum_finitum(s) || s->incidit)
    {
        redde SCALPRUM_NIHIL;
    }
    ductus_punctum(_tractus(s->littera, s->tractus), ZEPHYRUM, &ax,
        &ay);
    si (_distantia(x, y, ax, ay) > s->mores.initium)
    {
        redde SCALPRUM_LONGE;
    }
    _incipere(s, FALSUM);
    s->aberratio_x = 0.0f;
    s->aberratio_y = 0.0f;
    _aberrationem_discere(s, (x - ax) / ABERRATIO_CITA,
        (y - ay) / ABERRATIO_CITA);
    s->manus_x = x;
    s->manus_y = y;
    redde SCALPRUM_COEPIT;
}

ScalprumEventus
scalprum_movere (
    Scalprum* s,
         f32  x,
         f32  y)
{
    f32 ax = s->manus_x;
    f32 ay = s->manus_y;
    f32 d;
    i32 partes;
    i32 k;

    si (!s->incidit || s->directus)
    {
        redde SCALPRUM_NIHIL;
    }
    d           = _distantia(ax, ay, x, y);
    partes      = d > 4000.0f ? 4000u : (i32)(d / GRADUS_MANUS) + I;
    s->manus_x  = x;
    s->manus_y  = y;
    per (k = I; k <= partes; k++)
    {
                    f32 u = (f32)k / (f32)partes;
        ScalprumEventus e = _sequi(s, ax + (x - ax) * u,
            ay + (y - ay) * u);

        si (e != SCALPRUM_NIHIL)
        {
            redde e;
        }
    }
    redde SCALPRUM_NIHIL;
}

ScalprumEventus
scalprum_solvere (
    Scalprum* s)
{
    f32 deest;

    si (!s->incidit)
    {
        redde SCALPRUM_NIHIL;
    }
    deest = s->longitudo * PARS_FINIS;
    deest = deest > s->mores.finis ? s->mores.finis : deest;
    redde s->via >= s->longitudo - deest ? _perficere(s) : _errare(s);
}


/* ==================================================
 * Directus
 * ================================================== */

ScalprumEventus
scalprum_dirigere (
    Scalprum* s,
         f32  dx,
         f32  dy,
         f32  secundae)
{
    constans DuctusTractus* t;
                       f32  vis = _radix(dx * dx + dy * dy);
                       f32  restat;
                       b32  coepit = FALSUM;

    si (scalprum_finitum(s) || (s->incidit && !s->directus))
    {
        redde SCALPRUM_NIHIL;
    }
    si (!s->incidit)
    {
        _incipere(s, VERUM);
        coepit = VERUM;
    }
    t       = _tractus(s->littera, s->tractus);
    restat  = vis > 0.25f ? s->mores.celeritas * secundae
        * (vis > 1.0f ? 1.0f : vis) : 0.0f;
    dum (restat > 0.0f)
    {
        f32 pars = restat > s->passus ? s->passus : restat;
        f32 ax;
        f32 ay;
        f32 bx;
        f32 by;
        f32 l;
        f32 c;

        _viae_punctum(t, s->passus, s->via, &ax, &ay);
        _viae_punctum(t, s->passus, s->via + TANGENS_SPATIUM, &bx, &by);
        l = _distantia(ax, ay, bx, by);
        c = l > 0.0f ? ((bx - ax) * dx + (by - ay) * dy) / (l * vis)
            : 1.0f;
        si (c < s->mores.cosinus)
        {
            frange;                 /* directio falsa: exspectat */
        }
        c           = c > 1.0f ? 1.0f : c;
        s->summa   += pars * (f32)(mathematica_arcus_tangens(
            sqrt((f64)(1.0f - c * c)), (f64)c) * GRADUS_PER_RAD);
        s->pondus  += pars;
        s->via     += pars;
        restat     -= pars;
        si (s->via > s->longitudo - PERFECTI_MARGO)
        {
            redde _perficere(s);
        }
        _viae_punctum(t, s->passus, s->via, &ax, &ay);
        _incidere(s, ax, ay);
    }
    redde coepit ? SCALPRUM_COEPIT : SCALPRUM_NIHIL;
}

i32
scalprum_notae (
    constans Scalprum* s)
{
    i32 summa = ZEPHYRUM;
    i32 k;

    si (!s->littera || !scalprum_finitum(s))
    {
        redde ZEPHYRUM;
    }
    per (k = ZEPHYRUM; k < s->littera->numerus; k++)
    {
        summa += s->notae[k];
    }
    /* media, ad proximum rotundata */
    redde (summa * II + s->littera->numerus) / (s->littera->numerus
        * II);
}
