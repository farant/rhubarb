/* scidularium_liber.c - vide scidularium_liber.h */

#include "scidularium_liber.h"
#include <math.h>
#include <string.h>

#define PI                   3.14159265f
#define ANULI_RADIUS         1.75f
#define ANULI_ALTITUDO       1.30f    /* centri super tabulam */
#define FOLII_CRASSITUDO     0.17f    /* in strue */
#define GRADUS_MAXIMUS       0.004f   /* secundae */
#define FLEXUS_TENTI         0.17f    /* medium pendet */
#define FLEXUS_AERIS         0.035f   /* per celeritatem */
#define FLEXUS_VIS           16.0f
#define ANGULI_VIS           0.10f
#define MANUS_VIS            26.0f    /* folium manum sequitur */
#define CELERITAS_MAXIMA     2.7f
#define CELERITAS_MINIMA     0.60f
#define CELERITAS_PER_VIAM   6.5f
#define CELERITATIS_TEMPUS   0.085f
#define CELERITAS_IACTUS     0.55f    /* ultra quam iactum est */
#define MORA_INTER_FOLIA     0.085f
#define DISTANTIA_FOLIORUM   0.045f
#define TEGUMENTI_MAXIMA     1.9f
#define TEGUMENTI_MINIMA     0.45f

interior f32
_coerce (
    f32 x,
    f32 a,
    f32 b)
{
    redde x < a ? a : x > b ? b : x;
}

interior f32
_sinus (
    f32 x)
{
    redde (f32)sin((f64)x);
}

interior vacuum
_eventum_addere (
                Liber* l,
    LiberEventusGenus  genus,
                  f32  vis,
                  f32  positio)
{
    LiberEventus* e;

    si (l->eventuum >= LIBRI_EVENTUS_MAXIMI)
    {
        redde;
    }
    e           = &l->eventus[l->eventuum++];
    e->genus    = genus;
    e->vis      = _coerce(vis, 0.0f, 1.0f);
    e->positio  = positio;
}


/* ==================================================
 * Initium
 * ================================================== */

b32
liber_initiare (
    Liber* l,
      i32  foliorum)
{
    memset(l, ZEPHYRUM, magnitudo(*l));
    si (foliorum == ZEPHYRUM || foliorum > LIBRI_FOLIA_MAXIMA)
    {
        redde FALSUM;
    }
    l->foliorum      = foliorum;
    l->anguli_latus  = 1.0f;
    liber_ponere(l, ZEPHYRUM, FALSUM);
    redde VERUM;
}

vacuum
liber_ponere (
    Liber* l,
      i32  apertura,
      b32  apertus)
{
    i32 k;

    l->apertura             = apertura > l->foliorum ? l->foliorum
        : apertura;
    l->apertus              = apertus;
    l->tegumentum           = apertus ? 1.0f : 0.0f;
    l->tegumenti_celeritas  = 0.0f;
    l->tractum              = l->foliorum;
    per (k = ZEPHYRUM; k < l->foliorum; k++)
    {
        memset(&l->folia[k], ZEPHYRUM, magnitudo(l->folia[k]));
        l->folia[k].positio  = apertus && k < l->apertura ? 1.0f
            : 0.0f;
        l->folia[k].iacet    = VERUM;
    }
}


/* ==================================================
 * Iussa
 * ================================================== */

vacuum
liber_petere (
    Liber* l,
      i32  apertura)
{
    i32 prior = l->apertura;
    i32 k;

    apertura    = apertura > l->foliorum ? l->foliorum : apertura;
    l->apertus  = VERUM;
    si (liber_trahitur(l))
    {
        redde;
    }
    l->apertura      = apertura;
    l->anguli_latus  = 1.0f;
    per (k = prior; k < apertura; k++)
    {
        l->folia[k].mora = (f32)(k - prior) * MORA_INTER_FOLIA;
    }
    per (k = apertura; k < prior; k++)
    {
        l->folia[k].mora = (f32)(prior - I - k) * MORA_INTER_FOLIA;
    }
}

vacuum
liber_claudere (
    Liber* l)
{
    si (!liber_trahitur(l))
    {
        liber_petere(l, ZEPHYRUM);
        l->apertus = FALSUM;
    }
}

b32
liber_prehendere (
    Liber* l,
      b32  dextrum,
      b32  imum)
{
    i32 k;

    si (   !l->apertus || l->tegumentum < 0.97f || liber_trahitur(l)
        || (dextrum ? l->apertura >= l->foliorum
            : l->apertura == ZEPHYRUM))
    {
        redde FALSUM;
    }
    k                 = dextrum ? l->apertura : l->apertura - I;
    l->tractum        = k;
    l->tractus        = l->folia[k].positio;
    l->anguli_latus   = imum ? 1.0f : -1.0f;
    l->folia[k].mora  = 0.0f;
    redde VERUM;
}

vacuum
liber_trahere (
    Liber* l,
      f32  positio)
{
    si (liber_trahitur(l))
    {
        l->tractus = _coerce(positio, 0.0f, 1.0f);
    }
}

vacuum
liber_demittere (
    Liber* l)
{
    constans LiberFolium* f;
                     b32  sinistrorsum;

    si (!liber_trahitur(l))
    {
        redde;
    }
    f            = &l->folia[l->tractum];
    sinistrorsum = f->celeritas > CELERITAS_IACTUS ? VERUM
        : f->celeritas < -CELERITAS_IACTUS ? FALSUM
        : f->positio > 0.5f;
    l->apertura  = sinistrorsum ? l->tractum + I : l->tractum;
    l->tractum   = l->foliorum;
}

b32
liber_trahitur (
    constans Liber* l)
{
    redde l->tractum < l->foliorum;
}

b32
liber_quiescit (
    constans Liber* l)
{
    i32 k;

    si (   liber_trahitur(l)
        || l->tegumentum != (l->apertus ? 1.0f : 0.0f))
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < l->foliorum; k++)
    {
        si (!l->folia[k].iacet)
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}


/* ==================================================
 * Motus
 * ================================================== */

/* celeritas quae ad metam ducit: incitatur, in fine non haeret */
interior vacuum
_ad_metam (
    f32* positio,
    f32* celeritas,
    f32  meta,
    f32  maxima,
    f32  minima,
    f32  h)
{
    f32 via    = meta - *positio;
    f32 longe  = via < 0.0f ? -via : via;
    f32 v      = _coerce(longe * CELERITAS_PER_VIAM, minima, maxima);

    v = via < 0.0f ? -v : v;
    *celeritas += (v - *celeritas) * _coerce(h / CELERITATIS_TEMPUS,
        0.0f, 1.0f);
    *positio   += *celeritas * h;
}

interior vacuum
_folium_gradi (
    Liber* l,
      i32  k,
      f32  h)
{
    LiberFolium* f      = &l->folia[k];
            f32  meta   = k < l->apertura ? 1.0f : 0.0f;
            f32  prior  = f->positio;
            f32  arcus;
            f32  flexus;

    si (k == l->tractum)
    {
        f32 a = (l->tractus - f->positio) * MANUS_VIS * MANUS_VIS
            - f->celeritas * 2.0f * MANUS_VIS;

        f->celeritas += a * h;
        f->positio    = _coerce(f->positio + f->celeritas * h, 0.0f,
            1.0f);
    }
    alioquin si (f->mora > 0.0f)
    {
        f->mora -= h;
    }
    alioquin si (!f->iacet || f->positio != meta)
    {
        /* tegumentum prius aperitur; folia ante clausuram redeunt */
        si (l->tegumentum < 0.55f && meta > 0.5f)
        {
            redde;
        }
        _ad_metam(&f->positio, &f->celeritas, meta, CELERITAS_MAXIMA,
            CELERITAS_MINIMA, h);
    }
    /* folium posterius prius non transit */
    si (k > ZEPHYRUM && !l->folia[k - I].iacet)
    {
        f32 p      = l->folia[k - I].positio;
        f32 limes  = p - DISTANTIA_FOLIORUM * 4.0f * p * (1.0f - p);

        si (f->positio > limes)
        {
            f->positio    = limes < 0.0f ? 0.0f : limes;
            f->celeritas  = f->celeritas > l->folia[k - I].celeritas
                ? l->folia[k - I].celeritas : f->celeritas;
        }
    }
    si (   k != l->tractum && f->mora <= 0.0f && !f->iacet
        && (meta > 0.5f ? f->positio >= 1.0f : f->positio <= 0.0f))
    {
        _eventum_addere(l, LIBRI_EVENTUS_CADIT, (f->celeritas < 0.0f
            ? -f->celeritas : f->celeritas) / CELERITAS_MAXIMA,
            meta > 0.5f ? -0.5f : 0.5f);
        f->positio    = meta;
        f->celeritas  = 0.0f;
        f->iacet      = VERUM;
    }
    si (f->iacet && f->positio != prior)
    {
        /* modo surrexit, aut modo cecidit (tum positio = meta) */
        si (f->positio != meta || k == l->tractum)
        {
            f->iacet = FALSUM;
            _eventum_addere(l, LIBRI_EVENTUS_VERTITUR, k == l->tractum
                ? 0.5f : 1.0f, prior > 0.5f ? -0.5f : 0.5f);
        }
    }
    f->positio  = _coerce(f->positio, 0.0f, 1.0f);
    arcus       = _sinus(PI * f->positio);
    flexus      = FLEXUS_TENTI * _sinus(2.0f * PI * f->positio)
        - FLEXUS_AERIS * f->celeritas * arcus;
    si (k == l->tractum)
    {
        /* manus oram ducit, folium sequitur */
        flexus += 0.05f * (l->tractus - f->positio);
    }
    f->flexus  += (flexus - f->flexus) * _coerce(h * FLEXUS_VIS, 0.0f,
        1.0f);
    f->angulus += (ANGULI_VIS * arcus * l->anguli_latus * (meta > 0.5f
        || f->celeritas > 0.0f ? 1.0f : -1.0f) - f->angulus)
        * _coerce(h * 9.0f, 0.0f, 1.0f);
}

interior b32
_folia_dextra (
    constans Liber* l)
{
    i32 k;

    per (k = ZEPHYRUM; k < l->foliorum; k++)
    {
        si (l->folia[k].positio > 0.25f)
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

interior vacuum
_tegumentum_gradi (
    Liber* l,
      f32  h)
{
    f32 meta = l->apertus ? 1.0f : 0.0f;

    si (   l->tegumentum == meta
        || (!l->apertus && !_folia_dextra(l)))
    {
        redde;
    }
    _ad_metam(&l->tegumentum, &l->tegumenti_celeritas, meta,
        TEGUMENTI_MAXIMA, TEGUMENTI_MINIMA, h);
    si (meta > 0.5f ? l->tegumentum >= 1.0f : l->tegumentum <= 0.0f)
    {
        l->tegumentum           = meta;
        l->tegumenti_celeritas  = 0.0f;
        _eventum_addere(l, LIBRI_EVENTUS_TEGUMENTUM, 1.0f, meta > 0.5f
            ? -0.5f : 0.5f);
    }
}

vacuum
liber_gradi (
    Liber* l,
      f32  secundae)
{
    i32 gradus = (i32)(_coerce(secundae, 0.0f, 0.25f) / GRADUS_MAXIMUS)
        + I;
    f32 h      = _coerce(secundae, 0.0f, 0.25f) / (f32)gradus;
    i32 n;
    i32 k;

    per (n = ZEPHYRUM; n < gradus; n++)
    {
        _tegumentum_gradi(l, h);
        per (k = ZEPHYRUM; k < l->foliorum; k++)
        {
            _folium_gradi(l, k, h);
        }
    }
}


/* ==================================================
 * Forma
 * ================================================== */

vacuum
liber_anulus (
    constans Liber* l,
               f32* x,
               f32* y,
               f32* radius)
{
    /* anuli in dorso stant: dorsum circa oram dextram surgit dum liber
     * clauditur */
    f32 a = (1.0f - l->tegumentum) * PI * 0.5f;
    f32 c = (f32)cos((f64)a);
    f32 s = _sinus(a);
    f32 h = LIBRI_TABULAE_CRASSITUDO + ANULI_ALTITUDO;

    *x       = LIBRI_DORSI_DIMIDIUM - c * LIBRI_DORSI_DIMIDIUM + s * h;
    *y       = s * LIBRI_DORSI_DIMIDIUM + c * h;
    *radius  = ANULI_RADIUS;
}

f32
liber_curvae_gradus (vacuum)
{
    redde (LIBRI_FOLII_MARGO + LIBRI_FOLII_LATITUDO)
        / (f32)(LIBRI_CURVAE_PUNCTA - I);
}

/* quantum folium usque ad s flexum sit, -I ad radicem .. I ad oram:
 * in margine et inter loculos multum, in scidulis paulum */
interior f32
_flexus_ad (
    f32 s)
{
    hic_manens constans f32 S[VII] = { 0.0f, 1.5f, 8.7f, 8.9f, 16.1f,
        16.5f, 99.0f };
    hic_manens constans f32 F[VII] = { -1.0f, -0.52f, -0.06f, 0.16f,
        0.92f, 1.0f, 1.0f };
    i32 k;

    si (s <= 0.0f)
    {
        redde -1.0f;
    }
    per (k = I; k < VII && s > S[k]; k++)
    {
    }
    redde F[k - I] + (F[k] - F[k - I]) * (s - S[k - I])
        / (S[k] - S[k - I]);
}

vacuum
liber_curva (
    constans Liber* l,
               i32  folium,
               f32  v,
      LiberPunctum* puncta)
{
    constans LiberFolium* f       = &l->folia[folium];
                     f32  gradus  = liber_curvae_gradus();
                     f32  ax;
                     f32  ay;
                     f32  radius;
                     f32  imum   = LIBRI_TABULAE_CRASSITUDO
                         + FOLII_CRASSITUDO;
                     f32 dextra;
                     f32 sinistra;
                     f32 radix;
                     f32 x;
                     f32 y;
                     i32 foramen;
                     i32 k;
                     i32 j;

    liber_anulus(l, &ax, &ay, &radius);
    dextra = (f32)asin((f64)_coerce((imum + (f32)(l->foliorum - I
        - folium) * FOLII_CRASSITUDO - ay) / radius, -0.98f, 0.98f));
    sinistra = PI - (f32)asin((f64)_coerce((imum + (f32)folium
        * FOLII_CRASSITUDO - ay) / radius, -0.98f, 0.98f));
    radix = _coerce(f->positio - f->flexus, 0.0f, 1.0f);
    radix = dextra + (sinistra - dextra) * radix;
    /* punctum curvae foramini proximum: inde utroque */
    foramen  = (i32)(LIBRI_FOLII_MARGO / gradus + 0.5f);
    x        = ax + radius * (f32)cos((f64)radix);
    y        = ay + radius * _sinus(radix);
    per (j = ZEPHYRUM; j < LIBRI_CURVAE_PUNCTA; j++)
    {
        /* primum a foramine ad oram, deinde retro in marginem */
        b32 retro = j >= LIBRI_CURVAE_PUNCTA - foramen;
        f32 s;
        f32 h;
        f32 a;

        k = retro ? LIBRI_CURVAE_PUNCTA - I - j : foramen + j;
        s = (f32)k * gradus - LIBRI_FOLII_MARGO;
        h = _flexus_ad(s);
        a = PI * _coerce(f->positio + f->flexus * h + (h > 0.0f
            ? f->angulus * v * h * 0.5f : 0.0f), 0.0f, 1.0f);
        puncta[k].dx = (f32)cos((f64)a);
        puncta[k].dy = _sinus(a);
        si (k == foramen)
        {
            puncta[k].x = x;
            puncta[k].y = y;
        }
        alioquin si (retro)
        {
            puncta[k].x = puncta[k + I].x - gradus * 0.5f
                * (puncta[k].dx + puncta[k + I].dx);
            puncta[k].y = puncta[k + I].y - gradus * 0.5f
                * (puncta[k].dy + puncta[k + I].dy);
        }
        alioquin
        {
            puncta[k].x = puncta[k - I].x + gradus * 0.5f
                * (puncta[k].dx + puncta[k - I].dx);
            puncta[k].y = puncta[k - I].y + gradus * 0.5f
                * (puncta[k].dy + puncta[k - I].dy);
        }
    }
}

LiberPunctum
liber_punctum (
    constans Liber* l,
               i32  folium,
               f32  s,
               f32  z)
{
    LiberPunctum summa[LIBRI_CURVAE_PUNCTA];
    LiberPunctum ima[LIBRI_CURVAE_PUNCTA];
    LiberPunctum p;
             f32 t = _coerce((s + LIBRI_FOLII_MARGO)
                 / liber_curvae_gradus(), 0.0f,
                 (f32)(LIBRI_CURVAE_PUNCTA - I) - 0.001f);
             i32 k = (i32)t;
             f32 u = t - (f32)k;
             f32 v = _coerce(z / LIBRI_FOLII_DIMIDIUM * 0.5f + 0.5f,
                 0.0f, 1.0f);
             f32 m;

#define MIXTUM(campus) \
    ((summa[k].campus * (1.0f - u) + summa[k + I].campus * u) \
        * (1.0f - v) + (ima[k].campus * (1.0f - u) \
        + ima[k + I].campus * u) * v)
    liber_curva(l, folium, -1.0f, summa);
    liber_curva(l, folium, 1.0f, ima);
    p.x   = MIXTUM(x);
    p.y   = MIXTUM(y);
    p.dx  = MIXTUM(dx);
    p.dy  = MIXTUM(dy);
#undef MIXTUM
    m     = (f32)sqrt((f64)(p.dx * p.dx + p.dy * p.dy));
    p.dx  /= m;
    p.dy  /= m;
    redde p;
}


/* ==================================================
 * Loculi et electio
 * ================================================== */

vacuum
liber_loculus (
    b32  tergum,
    i32  loculus,
    f32* s_initium,
    f32* s_finis,
    f32* z_initium,
    f32* z_finis)
{
    i32 columna = loculus & I;
    f32 s;
    f32 z;

    columna     = tergum ? I - columna : columna;
    s           = 1.5f + 7.4f * (f32)columna
        + (7.2f - LIBRI_SCIDULAE_LATITUDO) * 0.5f;
    z           = loculus < II ? -10.20f : 0.45f;
    *s_initium  = s;
    *s_finis    = s + LIBRI_SCIDULAE_LATITUDO;
    *z_initium  = z;
    *z_finis    = z + LIBRI_SCIDULAE_ALTITUDO;
}

b32
liber_locus_patet (
    constans Liber* l,
               i32  locus)
{
    i32 pagina = locus / LIBRI_LOCULI;

    redde locus < l->foliorum * II * LIBRI_LOCULI
        && (pagina + I) / II == l->apertura;
}

i32
liber_locum_accommodare (
    constans Liber* l,
               i32  locus)
{
    i32 a = l->apertura;

    si (liber_locus_patet(l, locus))
    {
        redde locus;
    }
    /* post paginam versam: loculus idem, pagina dextra si est */
    redde (a < l->foliorum ? a * II : a * II - I) * LIBRI_LOCULI
        + locus % LIBRI_LOCULI;
}

i32
liber_locum_movere (
    Liber* l,
      i32  locus,
      s32  dextrorsum,
      s32  deorsum)
{
    i32 a       = l->apertura;
    i32 loculus;
    i32 ordo;
    s32 columna;

    locus    = liber_locum_accommodare(l, locus);
    loculus  = locus % LIBRI_LOCULI;
    ordo     = loculus / II;
    columna  = (s32)(loculus & I) + (locus / LIBRI_LOCULI == a * II
        ? II : ZEPHYRUM) + dextrorsum;
    si (deorsum != ZEPHYRUM)
    {
        ordo = deorsum > ZEPHYRUM ? I : ZEPHYRUM;
    }
    si (columna > (s32)III || (columna > (s32)I && a == l->foliorum))
    {
        si (a == l->foliorum)
        {
            redde locus;
        }
        liber_petere(l, a + I);
        redde (a * II + I) * LIBRI_LOCULI + ordo * II;
    }
    si (columna < ZEPHYRUM || (columna < (s32)II && a == ZEPHYRUM))
    {
        si (a == ZEPHYRUM)
        {
            redde locus;
        }
        liber_petere(l, a - I);
        redde (a * II - II) * LIBRI_LOCULI + ordo * II + I;
    }
    redde (columna > (s32)I ? a * II : a * II - I) * LIBRI_LOCULI
        + ordo * II + ((i32)columna & I);
}
