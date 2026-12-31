/* atramentum.c - vide atramentum.h */

#include "atramentum.h"
#include <string.h>

#define PARS         256             /* partes pixeli */
#define AREA_PLENA   (2 * PARS * PARS)
#define GRADUS_MAXIMI  LXIV          /* lineae per curvam */
#define PUNCTUM_MAXIMUM  0x00400000  /* extra: pictura nimis magna */

nomen structura {
      s32* area;        /* cellulae: II * area sinistra ab ora dextra */
      s32* tectum;      /* cellulae: altitudo signata transita */
      s32  latitudo;
      s32  altitudo;
} Tabula;

interior s64
_pavimentum (
    s64 a,
    s64 b)      /* b > 0 */
{
    s64 q = a / b;

    redde q * b > a ? q - I : q;
}

/* ad proximum, medium sursum */
interior s64
_proximum (
    s64 a,
    s64 b)
{
    redde _pavimentum(a * II + b, b * II);
}


/* ==================================================
 * Linea in cellulas
 * ================================================== */

/* Segmentum in versu uno. x in PARTIBUS, y_a et y_b intra versum */
interior vacuum
_versum (
    Tabula* t,
       s32  versus,
       s32  xa,
       s32  y_a,
       s32  xb,
       s32  y_b)
{
    s32 ca  = xa / PARS;
    s32 cb  = xb / PARS;
    s32 dy  = y_b - y_a;
    s32 y   = y_a;
    s32 passus;
    s32 cellula;

    si (dy == ZEPHYRUM)
    {
        redde;
    }
    t->area    += versus * t->latitudo;
    t->tectum  += versus * t->latitudo;
    /* ora dextra cellulae ad sinistram pertinet cum inde venitur */
    si (xb < xa && xa % PARS == ZEPHYRUM && ca > ZEPHYRUM)
    {
        ca--;
    }
    si (xa < xb && xb % PARS == ZEPHYRUM && cb > ca)
    {
        cb--;
    }
    passus = cb >= ca ? I : -I;
    per (cellula = ca; ; cellula += passus)
    {
        s32 x_initium = cellula == ca ? xa
            : (passus > ZEPHYRUM ? cellula : cellula + I) * PARS;
        s32 x_finis   = cellula == cb ? xb
            : (passus > ZEPHYRUM ? cellula + I : cellula) * PARS;
        s32 y_finis   = cellula == cb ? y_b
            : y_a + (s32)_proximum((s64)dy * (x_finis - xa)
                * (xb > xa ? I : -I), xb > xa ? xb - xa : xa - xb);
        s32 h         = y_finis - y;

        t->tectum[cellula] += h;
        t->area[cellula]   += h * (II * PARS
            - (x_initium - cellula * PARS)
            - (x_finis - cellula * PARS));
        y = y_finis;
        si (cellula == cb)
        {
            frange;
        }
    }
    t->area    -= versus * t->latitudo;
    t->tectum  -= versus * t->latitudo;
}

/* Linea integra: per versus secta. Puncta sectionis ex linea TOTA
 * computantur, ergo errores non accumulantur; altitudines exactae
 * sunt, ergo contornus clausus semper ad ZEPHYRUM redit. */
interior vacuum
_lineam (
    Tabula* t,
       s32  xa,
       s32  y_a,
       s32  xb,
       s32  y_b)
{
    s32 va  = y_a / PARS;
    s32 vb  = y_b / PARS;
    s32 dy  = y_b - y_a;
    s32 x   = xa;
    s32 y   = y_a;
    s32 passus;
    s32 versus;

    si (dy == ZEPHYRUM)
    {
        redde;
    }
    si (dy < ZEPHYRUM && y_a % PARS == ZEPHYRUM)
    {
        va--;
    }
    si (dy > ZEPHYRUM && y_b % PARS == ZEPHYRUM)
    {
        vb--;
    }
    passus = dy > ZEPHYRUM ? I : -I;
    per (versus = va; ; versus += passus)
    {
        s32 y_finis = versus == vb ? y_b
            : (passus > ZEPHYRUM ? versus + I : versus) * PARS;
        s32 x_finis = versus == vb ? xb
            : xa + (s32)_proximum((s64)(xb - xa) * (y_finis - y_a)
                * passus, (s64)dy * passus);

        _versum(t, versus, x, y - versus * PARS, x_finis,
            y_finis - versus * PARS);
        x = x_finis;
        y = y_finis;
        si (versus == vb)
        {
            frange;
        }
    }
}


/* ==================================================
 * Semita
 * ================================================== */

nomen structura {
    Tabula* tabula;       /* NIHIL: fines solos metiri */
       s64  scala;        /* PARS * mensura */
       s64  divisor;
       s32  motus_x;      /* fractio, deinde origo picturae */
       s32  motus_y;
       s32  x;
       s32  y;
       s32  initium_x;
       s32  initium_y;
       s32  minimum_x;
       s32  minimum_y;
       s32  maximum_x;
       s32  maximum_y;
       b32  aliquid;
       b32  nimium;
} Stilus;

/* y deorsum vertitur */
interior LineamentaPunctum
_ad_partes (
               Stilus* s,
    LineamentaPunctum  p)
{
    LineamentaPunctum r;
                  s64 x = _proximum((s64)p.x * s->scala, s->divisor);
                  s64 y = _proximum(-(s64)p.y * s->scala, s->divisor);

    r.x = ZEPHYRUM;
    r.y = ZEPHYRUM;
    si (   x > PUNCTUM_MAXIMUM || x < -PUNCTUM_MAXIMUM
        || y > PUNCTUM_MAXIMUM || y < -PUNCTUM_MAXIMUM)
    {
        s->nimium = VERUM;
        redde r;
    }
    r.x = (s32)x + s->motus_x;
    r.y = (s32)y + s->motus_y;
    redde r;
}

interior vacuum
_tangere (
    Stilus* s,
       s32  x,
       s32  y)
{
    si (!s->aliquid)
    {
        s->minimum_x  = x;
        s->maximum_x  = x;
        s->minimum_y  = y;
        s->maximum_y  = y;
        s->aliquid    = VERUM;
    }
    s->minimum_x = x < s->minimum_x ? x : s->minimum_x;
    s->maximum_x = x > s->maximum_x ? x : s->maximum_x;
    s->minimum_y = y < s->minimum_y ? y : s->minimum_y;
    s->maximum_y = y > s->maximum_y ? y : s->maximum_y;
}

interior vacuum
_ducere (
    Stilus* s,
       s32  x,
       s32  y)
{
    si (s->tabula)
    {
        _lineam(s->tabula, s->x, s->y, x, y);
    }
    s->x = x;
    s->y = y;
}

interior s32
_maior (
    s32 a,
    s32 b)
{
    a = a < ZEPHYRUM ? -a : a;
    b = b < ZEPHYRUM ? -b : b;
    redde a > b ? a : b;
}

/* gradus n (potentia II) ut error curvae infra PARS/32 maneat: error
 * n rectarum <= flexus / (8 n^2), ubi flexus derivata secunda est */
interior i32
_gradus (
    s64 flexus)
{
    i32 n = I;

    dum (n < GRADUS_MAXIMI && flexus > (s64)(n * n) * (PARS / IV))
    {
        n *= II;
    }
    redde n;
}

interior vacuum
_quadraticam (
               Stilus* s,
    LineamentaPunctum  m,
    LineamentaPunctum  f)
{
    s64 ax = s->x;
    s64 ay = s->y;
    s64 n  = _gradus((s64)_maior(s->x - II * m.x + f.x,
        s->y - II * m.y + f.y) * II);
    s64 k;

    per (k = I; k < n; k++)
    {
        s64 u = n - k;

        _ducere(s,
            (s32)_proximum(ax * u * u + II * m.x * u * k + f.x * k * k,
                n * n),
            (s32)_proximum(ay * u * u + II * m.y * u * k + f.y * k * k,
                n * n));
    }
    _ducere(s, f.x, f.y);
}

interior vacuum
_cubicam (
               Stilus* s,
    LineamentaPunctum  a,
    LineamentaPunctum  b,
    LineamentaPunctum  f)
{
    s64 ox  = s->x;
    s64 oy  = s->y;
    s32 p   = _maior(s->x - II * a.x + b.x, s->y - II * a.y + b.y);
    s32 q   = _maior(a.x - II * b.x + f.x, a.y - II * b.y + f.y);
    s64 n   = _gradus((s64)(p > q ? p : q) * VI);
    s64 k;

    per (k = I; k < n; k++)
    {
        s64 u    = n - k;
        s64 w_a  = u * u * u;
        s64 w_b  = III * u * u * k;
        s64 w_c  = III * u * k * k;
        s64 w_d  = k * k * k;

        _ducere(s,
            (s32)_proximum(ox * w_a + a.x * w_b + b.x * w_c + f.x * w_d,
                n * n * n),
            (s32)_proximum(oy * w_a + a.y * w_b + b.y * w_c + f.y * w_d,
                n * n * n));
    }
    _ducere(s, f.x, f.y);
}

interior vacuum
_semitam (
                 Stilus* s,
    constans Lineamenta* l)
{
    constans LineamentaPunctum* p = l->puncta;
                           i32  k;

    s->x          = ZEPHYRUM;
    s->y          = ZEPHYRUM;
    s->initium_x  = ZEPHYRUM;
    s->initium_y  = ZEPHYRUM;
    per (k = ZEPHYRUM; k < l->iussa_numerus; k++)
    {
        LineamentaPunctum c[III];
                      i32 numerus = l->iussa[k] == LINEAMENTA_CUBICA
                          ? III : l->iussa[k]
                              == LINEAMENTA_QUADRATICA ? II : I;
                      i32 j;

        per (j = ZEPHYRUM; j < numerus; j++)
        {
            c[j] = _ad_partes(s, p[j]);
            si (!s->tabula)
            {
                _tangere(s, c[j].x, c[j].y);
            }
        }
        p += numerus;
        si (l->iussa[k] == LINEAMENTA_MOTUS)
        {
            _ducere(s, s->initium_x, s->initium_y);
            s->x          = c[ZEPHYRUM].x;
            s->y          = c[ZEPHYRUM].y;
            s->initium_x  = s->x;
            s->initium_y  = s->y;
        }
        alioquin si (!s->tabula || numerus == I)
        {
            _ducere(s, c[numerus - I].x, c[numerus - I].y);
        }
        alioquin si (numerus == II)
        {
            _quadraticam(s, c[ZEPHYRUM], c[I]);
        }
        alioquin
        {
            _cubicam(s, c[ZEPHYRUM], c[I], c[II]);
        }
    }
    _ducere(s, s->initium_x, s->initium_y);
}

/* cellulae -> tectura */
interior vacuum
_colligere (
    constans Tabula* t,
                 i8* tectura)
{
    s32 versus;
    s32 x;

    per (versus = ZEPHYRUM; versus < t->altitudo; versus++)
    {
        s32 summa = ZEPHYRUM;

        per (x = ZEPHYRUM; x < t->latitudo; x++)
        {
            s32 k = versus * t->latitudo + x;
            s64 v = (s64)summa * II * PARS + t->area[k];

            summa  += t->tectum[k];
            v      = v < ZEPHYRUM ? -v : v;
            v      = v > AREA_PLENA ? AREA_PLENA : v;
            tectura[k] = (i8)((v * CCLV + AREA_PLENA / II)
                / AREA_PLENA);
        }
    }
}

b32
atramentum_pingere (
             Atramentum* a,
    constans Lineamenta* l,
                    i32  unitates,
                    i32  mensura,
                    i32  fractio,
                Piscina* piscina)
{
            Stilus s;
            Tabula t;
    memoriae_index cellulae;
               s32 sinistra;
               s32 summa;
               s32 dextra;
               s32 imum;

    memset(a, ZEPHYRUM, magnitudo(*a));
    memset(&s, ZEPHYRUM, magnitudo(s));
    si (   unitates == ZEPHYRUM
        || mensura > ATRAMENTUM_LATUS_MAXIMUM * ATRAMENTUM_PIXELUM)
    {
        redde FALSUM;
    }
    s.scala    = (s64)PARS * mensura;
    s.divisor  = (s64)unitates * LINEAMENTA_UNITAS * ATRAMENTUM_PIXELUM;
    s.motus_x  = (s32)(fractio % ATRAMENTUM_PIXELUM) * (PARS / LXIV);
    _semitam(&s, l);
    si (s.nimium)
    {
        redde FALSUM;
    }
    sinistra  = (s32)_pavimentum(s.minimum_x, PARS);
    summa     = (s32)_pavimentum(s.minimum_y, PARS);
    dextra    = -(s32)_pavimentum(-(s64)s.maximum_x, PARS);
    imum      = -(s32)_pavimentum(-(s64)s.maximum_y, PARS);
    si (   !s.aliquid || dextra <= sinistra || imum <= summa)
    {
        redde VERUM;
    }
    t.latitudo = dextra - sinistra;
    t.altitudo = imum - summa;
    si (   (i32)t.latitudo > ATRAMENTUM_LATUS_MAXIMUM
        || (i32)t.altitudo > ATRAMENTUM_LATUS_MAXIMUM)
    {
        redde FALSUM;
    }
    /* cellula una ultra: linea in ora dextra ipsa stans */
    t.latitudo++;
    cellulae  = (memoriae_index)t.latitudo * (memoriae_index)t.altitudo;
    t.area    = (s32*)piscina_allocare(piscina,
        cellulae * magnitudo(s32));
    t.tectum  = (s32*)piscina_allocare(piscina,
        cellulae * magnitudo(s32));
    memset(t.area, ZEPHYRUM, cellulae * magnitudo(s32));
    memset(t.tectum, ZEPHYRUM, cellulae * magnitudo(s32));
    s.tabula   = &t;
    s.motus_x  -= sinistra * PARS;
    s.motus_y  -= summa * PARS;
    _semitam(&s, l);
    a->tectura   = (i8*)piscina_allocare(piscina, cellulae);
    a->latitudo  = (i32)t.latitudo;
    a->altitudo  = (i32)t.altitudo;
    a->x         = sinistra;
    a->y         = -summa;
    _colligere(&t, a->tectura);
    redde VERUM;
}

/* color (alpha a) super pixelum p; pixelum opacum formula simpliciore */
interior vacuum
_pixelum_miscere (
     i8* p,
    i32  color,
    i32  a)
{
    i32 sub    = (i32)p[III];
    i32 manet  = sub * (CCLV - a);      /* subiecti pondus, CCLV^II */
    i32 summa  = a * CCLV + manet;
    i32 j;

    per (j = ZEPHYRUM; j < III; j++)
    {
        i32 novus = (color >> (XVI - VIII * j)) & 0xFFu;

        si (sub == CCLV)
        {
            p[j] = (i8)(((i32)p[j] * (CCLV - a) + novus * a + 127u)
                / CCLV);
        }
        alioquin
        {
            p[j] = (i8)(((i32)p[j] * manet + novus * a * CCLV
                + summa / II) / summa);
        }
    }
    p[III] = (i8)((summa + 127u) / CCLV);
}

vacuum
atramentum_miscere (
    constans Atramentum* a,
                     i8* pixela,
                    i32  latitudo,
                    i32  altitudo,
                    s32  x,
                    s32  y,
                    i32  color,
                    i32  opacitas)
{
    i32 versus;
    i32 k;

    per (versus = ZEPHYRUM; versus < a->altitudo; versus++)
    {
        s32 py = y - a->y + (s32)versus;

        si (py < ZEPHYRUM || py >= (s32)altitudo)
        {
            perge;
        }
        per (k = ZEPHYRUM; k < a->latitudo; k++)
        {
            s32 px    = x + a->x + (s32)k;
            i32 alpha = ((i32)a->tectura[versus * a->latitudo + k]
                * opacitas + 127u) / CCLV;

            si (   alpha > ZEPHYRUM && px >= ZEPHYRUM
                && px < (s32)latitudo)
            {
                _pixelum_miscere(pixela + ((i32)py * latitudo
                    + (i32)px) * IV, color, alpha);
            }
        }
    }
}
