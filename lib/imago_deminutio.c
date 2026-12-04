/* imago_deminutio.c - deminutor areae per fascias, coopertura rationali
 * exacta (imago_photographica T4, spec D4; regula in capite)
 *
 * UNITATES: in axe x pixelum fontis i tegit [i*w, (i+1)*w),
 * destinationis j tegit [j*W, (j+1)*W). Quia w <= W, pixelum fontis
 * duas columnas destinationis ad summum tangit: columna prima j0 =
 * (i*w) / W, pars in j0 = min((i+1)*w, (j0+1)*W) - i*w, reliquum
 * (w - pars) in j0+1.
 * Tabula per columnam fontis semel computatur. Verticaliter idem per
 * versum fontis, in ansa.
 *
 * ACCUMULATORES: duo versus destinationis (praesens et proximus), IV
 * summae i64 per pixelum: S(c*a*p) pro R, G, B et S(a*p). S(p) pro omni
 * pixelo destinationis = W * H (area eius in unitatibus), constans.
 * Cum versus fontis finem versus praesentis attingit, praesens in
 * imaginem emissam finitur, accumulatores permutantur, novus proximus
 * purgatur.
 *
 * LIMES: S(c*a*p) <= 255 * 255 * W * H; 2n + d in i64 sine signo
 * tenendum: W * H <= 2^46 (aperire recusat ultra).
 */
#include "imago_deminutio.h"
#include <string.h>

#define AREA_MAXIMA ((i64)I << XLVI)

structura ImagoDeminutor {
      i32  lat_fontis;
      i32  alt_fontis;
      i32  latitudo;
      i32  altitudo;
      i64  area;              /* W * H = S(p) */
      i32  versus_proximus;   /* fontis exspectatus */
      i32  destinatio;        /* versus destinationis praesens */
      i32* columna_prima;     /* per columnam fontis: j0 */
      i32* pars_prima;        /* per columnam fontis: pars in j0 */
      i64* praesens;          /* latitudo * IV */
      i64* proximus;
    Imago  ex;
};

ImagoDeminutor*
imago_deminutorem_aperire (
         i32  latitudo_fontis,
         i32  altitudo_fontis,
         i32  latitudo,
         i32  altitudo,
     Piscina* piscina)
{
    ImagoDeminutor* d;
               i64  initium;
               i64  finis;
               i64  limes;
               i32  i;

    si (   latitudo == 0 || altitudo == 0 || latitudo > latitudo_fontis
        || altitudo > altitudo_fontis)
    {
        redde NIHIL;
    }
    si ((i64)latitudo_fontis * (i64)altitudo_fontis > AREA_MAXIMA)
    {
        redde NIHIL;
    }

    d = (ImagoDeminutor*)piscina_conari_allocare(piscina,
        (memoriae_index)magnitudo(ImagoDeminutor));
    si (d == NIHIL)
    {
        redde NIHIL;
    }
    d->lat_fontis       = latitudo_fontis;
    d->alt_fontis       = altitudo_fontis;
    d->latitudo         = latitudo;
    d->altitudo         = altitudo;
    d->area             = (i64)latitudo_fontis * (i64)altitudo_fontis;
    d->versus_proximus  = 0;
    d->destinatio       = 0;
    d->columna_prima = (i32*)piscina_conari_allocare(piscina,
        (memoriae_index)latitudo_fontis * magnitudo(i32));
    d->pars_prima = (i32*)piscina_conari_allocare(piscina,
        (memoriae_index)latitudo_fontis * magnitudo(i32));
    d->praesens = (i64*)piscina_conari_allocare(piscina,
        (memoriae_index)latitudo * IV * magnitudo(i64));
    d->proximus = (i64*)piscina_conari_allocare(piscina,
        (memoriae_index)latitudo * IV * magnitudo(i64));
    d->ex.latitudo = latitudo;
    d->ex.altitudo = altitudo;
    d->ex.pixela = (i8*)piscina_conari_allocare(piscina,
        (memoriae_index)latitudo * altitudo * IV);
    si (   d->columna_prima == NIHIL || d->pars_prima == NIHIL
        || d->praesens      == NIHIL || d->proximus == NIHIL
        || d->ex.pixela     == NIHIL)
    {
        redde NIHIL;
    }
    memset(d->praesens, 0, (size_t)latitudo * IV * magnitudo(i64));
    memset(d->proximus, 0, (size_t)latitudo * IV * magnitudo(i64));

    per (i = 0; i < latitudo_fontis; i++)
    {
        initium = (i64)i * latitudo;
        finis = initium + latitudo;
        d->columna_prima[i] = (i32)(initium / latitudo_fontis);
        limes = ((i64)d->columna_prima[i] + I) * latitudo_fontis;
        d->pars_prima[i] = (i32)((finis < limes ? finis : limes)
            - initium);
    }
    redde d;
}

/* round(n/d) = (2n + d) / (2d) */
interior i8
_rotundare (
    i64 n,
    i64 d)
{
    redde (i8)((II * n + d) / (II * d));
}

interior vacuum
_versum_finire (
    ImagoDeminutor* d)
{
     i8* q;
    i64* s;
    i64* tempus;
    i32  j;

    q = d->ex.pixela + (memoriae_index)d->destinatio * d->latitudo * IV;
    s = d->praesens;
    per (j = 0; j < d->latitudo; j++)
    {
        q[III] = _rotundare(s[III], d->area);
        si (s[III] == 0)
        {
            q[0]   = 0;
            q[I]   = 0;
            q[II]  = 0;
        }
        alioquin
        {
            q[0]   = _rotundare(s[0], s[III]);
            q[I]   = _rotundare(s[I], s[III]);
            q[II]  = _rotundare(s[II], s[III]);
        }
        q += IV;
        s += IV;
    }
    tempus       = d->praesens;
    d->praesens  = d->proximus;
    d->proximus  = tempus;
    memset(d->proximus, 0, (size_t)d->latitudo * IV * magnitudo(i64));
    d->destinatio++;
}

/* pixelum unum in versum accumulatorum, pondere verticali py */
interior vacuum
_versum_addere (
    constans ImagoDeminutor* d,
                        i64* acc,
                constans i8* versus,
                        i64  py)
{
    constans i8* p;
            i64* s;
            i64  alpha;
            i64  px;
            i64  ap;
            i32  i;
            i32  j;

    per (i = 0; i < d->lat_fontis; i++)
    {
        p      = versus + (memoriae_index)i * IV;
        alpha  = p[III];
        si (alpha == 0)
        {
            perge;
        }
        j       = d->columna_prima[i];
        px      = d->pars_prima[i];
        ap      = alpha * px * py;
        s       = acc + (memoriae_index)j * IV;
        s[0]    += p[0] * ap;
        s[I]    += p[I] * ap;
        s[II]   += p[II] * ap;
        s[III]  += ap;
        si (px < (i64)d->latitudo)
        {
            ap      = alpha * ((i64)d->latitudo - px) * py;
            s       += IV;
            s[0]    += p[0] * ap;
            s[I]    += p[I] * ap;
            s[II]   += p[II] * ap;
            s[III]  += ap;
        }
    }
}

b32
imago_deminutori_fasciam_dare (
             ImagoDeminutor* deminutor,
       constans ImagoFascia* fascia)
{
    ImagoDeminutor* d;
       constans i8* versus;
               i64  initium;
               i64  finis;
               i64  limes;
               i64  pars;
               i32  r;

    d = deminutor;
    si (   d                   == NIHIL || fascia == NIHIL
        || fascia->latitudo    != d->lat_fontis
        || fascia->linea_prima != d->versus_proximus
        || (i64)fascia->linea_prima + fascia->lineae > d->alt_fontis
        || d->versus_proximus  >= d->alt_fontis
        || (fascia->lineae > 0 && fascia->pixela == NIHIL))
    {
        redde FALSUM;
    }

    per (r = 0; r < fascia->lineae; r++)
    {
        versus = fascia->pixela
            + (memoriae_index)r * d->lat_fontis * IV;
        initium  = (i64)d->versus_proximus * d->altitudo;
        finis    = initium + d->altitudo;
        limes    = ((i64)d->destinatio + I) * d->alt_fontis;
        pars     = (finis < limes ? finis : limes) - initium;
        _versum_addere(d, d->praesens, versus, pars);
        si ((i64)d->altitudo > pars)
        {
            _versum_addere(d, d->proximus, versus,
                (i64)d->altitudo - pars);
        }
        d->versus_proximus++;
        si (finis >= limes)
        {
            _versum_finire(d);
        }
    }
    redde VERUM;
}

b32
imago_deminutoris_imago (
    ImagoDeminutor* deminutor,
             Imago* ex)
{
    si (   deminutor                  == NIHIL
        || deminutor->versus_proximus != deminutor->alt_fontis)
    {
        redde FALSUM;
    }
    *ex = deminutor->ex;
    redde VERUM;
}

Imago
imago_deminuere (
    constans Imago* fons,
               i32  latitudo,
               i32  altitudo,
           Piscina* piscina)
{
    ImagoDeminutor* d;
       ImagoFascia  f;
             Imago  ex;

    ex.pixela    = NIHIL;
    ex.latitudo  = 0;
    ex.altitudo  = 0;
    d = imago_deminutorem_aperire(fons->latitudo, fons->altitudo,
        latitudo, altitudo, piscina);
    si (d == NIHIL)
    {
        redde ex;
    }
    f.pixela       = fons->pixela;
    f.linea_prima  = 0;
    f.lineae       = fons->altitudo;
    f.latitudo     = fons->latitudo;
    si (   !imago_deminutori_fasciam_dare(d, &f)
        || !imago_deminutoris_imago(d, &ex))
    {
        ex.pixela    = NIHIL;
        ex.latitudo  = 0;
        ex.altitudo  = 0;
    }
    redde ex;
}
