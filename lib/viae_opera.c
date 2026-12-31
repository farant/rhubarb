/* viae_opera.c - vide viae_opera.h */
#include "viae_opera.h"
#include "statua_structor.h"
#include "stereometria.h"
#include <math.h>
#include <string.h>

#define PI                3.14159265f
#define PONS_BREVISSIMUS  3.0f
#define LORICA_LATA       0.38f
#define LORICA_ALTA       0.62f
#define FORNIX_SUMMUS     13.0f     /* latior: pilae mediae */
#define PILA              1.5f
#define RIPAE_MURUS       1.2f
#define CORONA            0.62f     /* lapis summus supra fornicem */
#define FORNICIS_PARTES   XII
#define FUNDAMENTUM       1.5f      /* infra alveum */
#define FAUCES_LIGNI      6.0f      /* altius: capreoli, non pali */
#define ASSER             0.52f
#define PALORUM_SPATIUM   5.0f
#define LAPIDIS_SPATIUM   1.60f
#define ACCESSUS          3.5f      /* ante caput: angulum ripae tegit */
#define ACCESSUS_IMUS     0.55f     /* finis eius sub via latet */

/* color linearis fere planus; materiae indices */
nomen structura {
    StatuaStructor* s;
               s32  strata;        /* opus quadratum */
               s32  cunei[II];     /* lapides fornicis, alterni */
               s32  tectum;        /* lorica summa */
               s32  dorsum;        /* via super pontem */
} Lapides;

interior StereometriaVector
_v (
    f32 x,
    f32 y,
    f32 z)
{
    redde stereometria_vector(x, y, z);
}

interior f32
_radix (
    f32 v)
{
    redde v > 0.0f ? (f32)sqrt((f64)v) : 0.0f;
}

interior f32
_longitudo (
    constans TerrenumViaeTransitus* t)
{
    f32 d_x = t->x1 - t->x0;
    f32 d_z = t->z1 - t->z0;

    redde _radix(d_x * d_x + d_z * d_z);
}

f32
viae_operis_angulus (
    f32 d_x,
    f32 d_z)
{
    redde (f32)atan2((f64)d_x, (f64)d_z);
}

f32
viae_pontis_dorsum (
    constans TerrenumViaeTransitus* t,
                               f32  iter)
{
    f32 altum = _longitudo(t) * 0.05f;

    altum = altum > 1.2f ? 1.2f : altum;
    si (t->via_genus < (i32)ORBIS_VIA_COMMUNIS)
    {
        altum *= 0.35f;
    }
    redde (t->y1 - t->y0) * iter + altum * 4.0f * iter * (1.0f - iter);
}

/* quadrangulum a b c d, aversum ab @intus */
interior vacuum
_quadrum (
        StatuaStructor* s,
                   s32  materia,
    StereometriaVector  a,
    StereometriaVector  b,
    StereometriaVector  c,
    StereometriaVector  d,
    StereometriaVector  intus)
{
    statua_structor_triangulum(s, materia, a, b, c, intus, NIHIL);
    statua_structor_triangulum(s, materia, a, c, d, intus, NIHIL);
}

/* materia lapidea: tegula per locum proiecta, colore petrae tincta */
interior s32
_lapidem_parare (
            StatuaStructor* s,
      constans MuriMateria* texturae,
    constans TexturaGenita* tegula,
                       f32  latus,
                       f32  umbra)
{
    s32 exemplar;
    s32 materia;

    si (!texturae || !tegula || !tegula->color.pixela)
    {
        redde statua_structor_materia(s, 158.0f * umbra, 150.0f * umbra,
            134.0f * umbra, FALSUM);
    }
    exemplar = statua_structor_materia_texturae(s, &tegula->color);
    si (exemplar < ZEPHYRUM)
    {
        redde exemplar;
    }
    si (tegula->normales.pixela)
    {
        (vacuum)statua_structor_tabulam_normalium(s, exemplar,
            &tegula->normales, 1.0f);
    }
    si (tegula->physica.pixela)
    {
        (vacuum)statua_structor_tabulam_physicam(s, exemplar,
            &tegula->physica, 0.6f);
    }
    (vacuum)statua_structor_materiam_proicere(s, exemplar, latus);
    materia = statua_structor_materia_similis(s, exemplar,
        texturae->medius[ZEPHYRUM] * umbra,
        texturae->medius[I] * umbra, texturae->medius[II] * umbra);
    redde materia < ZEPHYRUM ? exemplar : materia;
}

interior b32
_lapides_parare (
                 Lapides* l,
          StatuaStructor* s,
    constans MuriMateria* t)
{
    constans TexturaGenita* solus = t ? &t->lapis : NIHIL;

    l->s = s;
    statua_structor_texturas_alienas(s, VERUM);
    l->strata = _lapidem_parare(s, t, t ? &t->strata : NIHIL,
        (f32)MURI_MATERIA_TEGULA, 0.94f);
    l->cunei[ZEPHYRUM] = _lapidem_parare(s, t, solus,
        MURI_MATERIA_LAPIDIS_TEGULA, 1.0f);
    l->cunei[I] = _lapidem_parare(s, t, solus,
        MURI_MATERIA_LAPIDIS_TEGULA, 0.86f);
    l->tectum = _lapidem_parare(s, t, solus,
        MURI_MATERIA_LAPIDIS_TEGULA, 1.04f);
    l->dorsum = _lapidem_parare(s, t, t ? &t->rudis : NIHIL,
        (f32)MURI_MATERIA_TEGULA, 0.80f);
    redde l->strata >= ZEPHYRUM && l->cunei[ZEPHYRUM] >= ZEPHYRUM
        && l->cunei[I] >= ZEPHYRUM && l->tectum >= ZEPHYRUM
        && l->dorsum >= ZEPHYRUM;
}


/* ==================================================
 * Pons lapideus
 * ================================================== */

nomen structura {
    constans TerrenumViaeTransitus* t;
                               f32  longitudo;
                               f32  latus;       /* dimidium totum */
                               f32  imum;
} Corpus;

interior f32
_dorsum (
    constans Corpus* c,
                f32  z)
{
    redde viae_pontis_dorsum(c->t, z / c->longitudo);
}

/* pars corporis inter z0 et z1, cuius imum b0 .. b1 est: latera, dorsum,
 * lorica, et (si @subtus) venter */
interior vacuum
_segmentum (
    constans Lapides* l,
     constans Corpus* c,
                 f32  z0,
                 f32  b0,
                 f32  z1,
                 f32  b1,
                 b32  subtus)
{
                   f32 a   = _dorsum(c, z0);
                   f32 b   = _dorsum(c, z1);
                   f32 w   = c->latus;
                   f32 i   = w - LORICA_LATA;
                   f32 h   = LORICA_ALTA;
    StereometriaVector intus;
                   s32 k;

    si (z1 - z0 < 1.0e-4f)
    {
        redde;
    }
    per (k = -I; k <= I; k += II)
    {
        f32 u = (f32)k;

        intus = _v(0.0f, (a + b0) * 0.5f, (z0 + z1) * 0.5f);
        _quadrum(l->s, l->strata, _v(u * w, b0, z0), _v(u * w, b1, z1),
            _v(u * w, b + h, z1), _v(u * w, a + h, z0), intus);
        /* lorica: facies interior et summa */
        intus = _v(u * (w - LORICA_LATA * 0.5f), (a + b) * 0.5f,
            (z0 + z1) * 0.5f);
        _quadrum(l->s, l->strata, _v(u * i, a, z0), _v(u * i, b, z1),
            _v(u * i, b + h, z1), _v(u * i, a + h, z0), intus);
        _quadrum(l->s, l->tectum, _v(u * (w + 0.07f), a + h, z0),
            _v(u * (w + 0.07f), b + h, z1), _v(u * (i - 0.05f), b + h,
            z1), _v(u * (i - 0.05f), a + h, z0), intus);
    }
    intus = _v(0.0f, a - 5.0f, z0);
    _quadrum(l->s, l->dorsum, _v(-i, a, z0), _v(-i, b, z1),
        _v(i, b, z1), _v(i, a, z0), intus);
    si (subtus)
    {
        intus = _v(0.0f, a + 50.0f, (z0 + z1) * 0.5f);
        _quadrum(l->s, l->cunei[I], _v(-w, b0, z0), _v(-w, b1, z1),
            _v(w, b1, z1), _v(w, b0, z0), intus);
    }
}

/* murus pilae ad z, a fundamento ad @summum; versus ad @versus (+-I) */
interior vacuum
_pilae_faciem (
    constans Lapides* l,
     constans Corpus* c,
                 f32  z,
                 f32  summum,
                 f32  versus)
{
    f32 w = c->latus;

    si (summum > c->imum)
    {
        _quadrum(l->s, l->strata, _v(-w, c->imum, z), _v(w, c->imum, z),
            _v(w, summum, z), _v(-w, summum, z), _v(0.0f, summum,
            z - versus));
    }
}

/* ante utrumque caput: solum paulo sub viam descendens, ut inter viam
 * obliquam et pontem aqua non hiet. @corpus: latera quoque et tergum */
interior vacuum
_accessus_struere (
    StatuaStructor* s,
               s32  dorsum,
               s32  latera,
    constans Corpus* c,
               f32  w,
               b32  corpus)
{
    s32 k;
    s32 j;

    per (k = ZEPHYRUM; k < II; k++)
    {
                       f32 z0    = k == ZEPHYRUM ? 0.0f : c->longitudo;
                       f32 z1    = k == ZEPHYRUM ? -ACCESSUS
                           : c->longitudo + ACCESSUS;
                       f32 a     = _dorsum(c, z0) - 0.03f;
                       f32 b     = _dorsum(c, z0) - ACCESSUS_IMUS;
        StereometriaVector intus = _v(0.0f, a - 50.0f, z0);

        _quadrum(s, dorsum, _v(-w, a, z0), _v(-w, b, z1), _v(w, b, z1),
            _v(w, a, z0), intus);
        si (!corpus)
        {
            perge;
        }
        intus = _v(0.0f, c->imum, z0);
        per (j = -I; j <= I; j += II)
        {
            f32 u = (f32)j * w;

            _quadrum(s, latera, _v(u, c->imum, z0), _v(u, c->imum, z1),
                _v(u, b, z1), _v(u, a, z0), intus);
        }
        _quadrum(s, latera, _v(-w, c->imum, z1), _v(w, c->imum, z1),
            _v(w, b, z1), _v(-w, b, z1), intus);
    }
}

/* prora pilae: aquam secat */
interior vacuum
_proram_struere (
    constans Lapides* l,
     constans Corpus* c,
                 f32  z,
                 f32  summum)
{
    f32 w   = c->latus;
    f32 r   = PILA * 0.5f;
    s32 k;

    per (k = -I; k <= I; k += II)
    {
        f32 u = (f32)k;
        StereometriaVector intus  = _v(0.0f, summum - 1.0f, z);
        StereometriaVector imum   = _v(u * (w + 1.0f), c->imum, z);
        StereometriaVector cuspis = _v(u * (w + 1.0f), summum, z);
        StereometriaVector apex   = _v(u * w, summum + 0.9f, z);

        _quadrum(l->s, l->strata, _v(u * w, c->imum, z - r), imum,
            cuspis, _v(u * w, summum, z - r), intus);
        _quadrum(l->s, l->strata, _v(u * w, c->imum, z + r), imum,
            cuspis, _v(u * w, summum, z + r), intus);
        statua_structor_triangulum(l->s, l->tectum, _v(u * w, summum,
            z - r), cuspis, apex, intus, NIHIL);
        statua_structor_triangulum(l->s, l->tectum, _v(u * w, summum,
            z + r), cuspis, apex, intus, NIHIL);
    }
}

interior vacuum
_fornicem_struere (
    constans Lapides* l,
     constans Corpus* c,
                 f32  z0,
                 f32  z1,
                 f32  aqua)
{
    f32 medium  = (z0 + z1) * 0.5f;
    f32 radius  = (z1 - z0) * 0.5f;
    f32 corona  = _dorsum(c, medium) - CORONA;
    f32 altum   = corona - aqua;
    f32 origo;
    f32 z_prior = z0;
    f32 b_prior;
    s32 k;
    s32 j;

    /* summus fornix etiam oris dorsi inclinati parcat */
    altum    = altum > radius ? radius : altum < 0.45f ? 0.45f : altum;
    origo    = corona - altum;
    b_prior  = origo;
    _pilae_faciem(l, c, z0, origo, 1.0f);
    _pilae_faciem(l, c, z1, origo, -1.0f);
    per (k = I; k <= FORNICIS_PARTES; k++)
    {
        f32 angulus = PI * (f32)k / (f32)FORNICIS_PARTES;
        f32 z       = medium - radius * (f32)cos((f64)angulus);
        f32 b       = k == FORNICIS_PARTES ? origo : origo + altum
            * (f32)sin((f64)angulus);
        f32 licet   = _dorsum(c, z) - 0.3f;

        b = b > licet ? licet : b;
        _segmentum(l, c, z_prior, b_prior, z, b, VERUM);
        /* cunei: corona lapidum paulum eminens */
        per (j = -I; j <= I; j += II)
        {
            f32 x    = (f32)j * (c->latus + 0.06f);
            f32 e    = 1.0f + CORONA * 0.8f / radius;
            f32 f    = 1.0f + CORONA * 0.8f / altum;
            f32 z_a  = medium + (z_prior - medium) * e;
            f32 z_b  = medium + (z - medium) * e;
            f32 b_a  = origo + (b_prior - origo) * f;
            f32 b_b  = origo + (b - origo) * f;

            _quadrum(l->s, l->cunei[k & I], _v(x, b_prior, z_prior),
                _v(x, b, z), _v(x, b_b, z_b), _v(x, b_a, z_a),
                _v(0.0f, origo, medium));
        }
        z_prior  = z;
        b_prior  = b;
    }
}

interior vacuum
_lapideum_struere (
    constans Lapides* l,
     constans Corpus* c)
{
    f32 aqua     = c->t->aqua - c->t->y0;
    f32 apertum  = c->longitudo - RIPAE_MURUS * 2.0f;
    s32 n        = (s32)ceil((f64)(apertum / FORNIX_SUMMUS));
    f32 latus;
    f32 z        = RIPAE_MURUS;
    s32 k;
    s32 j;

    n      = n < I ? I : n;
    latus  = (apertum - (f32)(n - I) * PILA) / (f32)n;
    _segmentum(l, c, 0.0f, c->imum, RIPAE_MURUS, c->imum, FALSUM);
    per (k = ZEPHYRUM; k < n; k++)
    {
        _fornicem_struere(l, c, z, z + latus, aqua);
        z += latus;
        si (k + I < n)
        {
            _segmentum(l, c, z, c->imum, z + PILA, c->imum, FALSUM);
            _proram_struere(l, c, z + PILA * 0.5f, aqua + 0.9f);
            z += PILA;
        }
    }
    _segmentum(l, c, c->longitudo - RIPAE_MURUS, c->imum, c->longitudo,
        c->imum, FALSUM);
    _accessus_struere(l->s, l->dorsum, l->strata, c, c->latus, VERUM);
    /* pilae breves ad quattuor capita loricae */
    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 u = k == ZEPHYRUM ? 0.0f : c->longitudo;

        per (j = -I; j <= I; j += II)
        {
            f32 x = (f32)j * (c->latus - LORICA_LATA * 0.5f);

            statua_structor_capsa(l->s, l->strata, _v(x, _dorsum(c, u)
                - 1.6f, u), _v(0.62f, 2.65f, 0.62f));
            statua_structor_capsa(l->s, l->tectum, _v(x, _dorsum(c, u)
                + 1.05f, u), _v(0.78f, 0.16f, 0.78f));
        }
    }
}


/* ==================================================
 * Pons ligneus
 * ================================================== */

interior vacuum
_tignum (
    StatuaStructor* s,
               s32  materia,
StereometriaVector  a,
StereometriaVector  b,
               f32  radius)
{
    statua_structor_tubus(s, materia, a, radius, b, radius * 0.92f, VI,
        0.0f, 1.0f, VERUM);
}

interior vacuum
_ligneum_struere (
     StatuaStructor* s,
    constans Corpus* c,
                f32  fundus)
{
    s32 asseres[III];
    s32 tignum;
    f32 l       = c->longitudo;
    f32 w       = c->latus;
    f32 altum   = _dorsum(c, l * 0.5f) - fundus;
    s32 n       = (s32)(l / ASSER);
    s32 pali    = (s32)ceil((f64)(l / PALORUM_SPATIUM));
    s32 k;
    s32 j;

    asseres[ZEPHYRUM]  = statua_structor_materia(s, 128.0f, 104.0f,
        78.0f, FALSUM);
    asseres[I]         = statua_structor_materia(s, 114.0f, 92.0f,
        69.0f, FALSUM);
    asseres[II]        = statua_structor_materia(s, 138.0f, 116.0f,
        90.0f, FALSUM);
    tignum = statua_structor_materia(s, 92.0f, 72.0f, 53.0f, FALSUM);
    n = n < I ? I : n;
    per (k = ZEPHYRUM; k < n; k++)
    {
        f32 passus  = l / (f32)n;
        f32 z       = ((f32)k + 0.5f) * passus;
        f32 exstat  = (f32)((k * VII) % V) * 0.035f;

        statua_structor_capsa(s, asseres[(k * V + k / III) % III],
            _v(exstat - 0.07f, _dorsum(c, z) - 0.12f, z),
            _v(w * 2.0f + exstat, 0.12f, passus * 0.90f));
    }
    _accessus_struere(s, asseres[ZEPHYRUM], tignum, c, w, FALSUM);
    per (j = -I; j <= I; j += II)
    {
        f32 x = (f32)j * w * 0.72f;
        f32 e = (f32)j * (w - 0.10f);

        /* trabes sub asseribus, et cancelli */
        per (k = ZEPHYRUM; k < pali; k++)
        {
            f32 a    = l * (f32)k / (f32)pali;
            f32 b    = l * (f32)(k + I) / (f32)pali;
            f32 y_a  = _dorsum(c, a);
            f32 y_b  = _dorsum(c, b);

            _tignum(s, tignum, _v(x, y_a - 0.30f, a), _v(x, y_b
                - 0.30f, b), 0.17f);
            _tignum(s, tignum, _v(e, y_a + 0.95f, a), _v(e, y_b
                + 0.95f, b), 0.075f);
            _tignum(s, tignum, _v(e, y_a + 0.50f, a), _v(e, y_b
                + 0.50f, b), 0.055f);
        }
        per (k = ZEPHYRUM; k <= pali * II; k++)
        {
            f32 z = l * (f32)k / (f32)(pali * II);
            f32 y = _dorsum(c, z);

            _tignum(s, tignum, _v(e, y - 0.35f, z), _v(e, y + 1.02f,
                z), 0.085f);
        }
        si (altum > FAUCES_LIGNI)
        {
            /* capreoli: a ripa utraque ad tertias partes */
            f32 infra  = l * 0.26f;
            f32 a      = l * 0.34f;
            f32 b      = l * 0.66f;

            _tignum(s, tignum, _v(x, _dorsum(c, 0.0f) - infra, 0.6f),
                _v(x, _dorsum(c, a) - 0.45f, a), 0.19f);
            _tignum(s, tignum, _v(x, _dorsum(c, l) - infra, l - 0.6f),
                _v(x, _dorsum(c, b) - 0.45f, b), 0.19f);
            _tignum(s, tignum, _v(x, _dorsum(c, a) - 0.52f, a),
                _v(x, _dorsum(c, b) - 0.52f, b), 0.17f);
            _tignum(s, tignum, _v(x, _dorsum(c, a * 0.5f) - 0.35f,
                a * 0.5f), _v(x, _dorsum(c, 0.0f) - infra * 0.55f,
                0.6f + (a - 0.6f) * 0.45f), 0.12f);
            _tignum(s, tignum, _v(x, _dorsum(c, l - a * 0.5f) - 0.35f,
                l - a * 0.5f), _v(x, _dorsum(c, l) - infra * 0.55f,
                l - 0.6f - (a - 0.6f) * 0.45f), 0.12f);
        }
    }
    si (altum > FAUCES_LIGNI)
    {
        _tignum(s, tignum, _v(-w * 0.72f, _dorsum(c, l * 0.34f)
            - 0.5f, l * 0.34f), _v(w * 0.72f, _dorsum(c, l * 0.34f)
            - 0.5f, l * 0.34f), 0.15f);
        _tignum(s, tignum, _v(-w * 0.72f, _dorsum(c, l * 0.66f)
            - 0.5f, l * 0.66f), _v(w * 0.72f, _dorsum(c, l * 0.66f)
            - 0.5f, l * 0.66f), 0.15f);
        redde;
    }
    per (k = I; k < pali; k++)
    {
        f32 z = l * (f32)k / (f32)pali;
        f32 y = _dorsum(c, z) - 0.40f;

        /* pali paulum divaricati, transtrum, decussis */
        _tignum(s, tignum, _v(-w * 1.05f, c->imum, z), _v(-w * 0.78f,
            y, z), 0.17f);
        _tignum(s, tignum, _v(w * 1.05f, c->imum, z), _v(w * 0.78f, y,
            z), 0.17f);
        _tignum(s, tignum, _v(-w * 1.05f, y, z), _v(w * 1.05f, y, z),
            0.15f);
        si (y - fundus > 1.4f)
        {
            _tignum(s, tignum, _v(-w, fundus + 0.6f, z + 0.12f),
                _v(w * 0.8f, y - 0.1f, z + 0.12f), 0.08f);
            _tignum(s, tignum, _v(w, fundus + 0.6f, z - 0.12f),
                _v(-w * 0.8f, y - 0.1f, z - 0.12f), 0.08f);
        }
    }
}

/* dorsum solum, paulo ultra capita, ut a via sine gradu ascendatur */
interior Statua*
_gressum_struere (
            Piscina* piscina,
    constans Corpus* c,
                b32  lorica)
{
    StatuaStructor* s = statua_structor_creare(piscina);
               s32  m;
               s32  k;
               s32  j;
               f32  w = c->latus;

    si (!s)
    {
        redde NIHIL;
    }
    m = statua_structor_materia(s, 128.0f, 128.0f, 128.0f, FALSUM);
    per (k = ZEPHYRUM; k < XVI; k++)
    {
        f32 z0 = c->longitudo * (f32)k / 16.0f;
        f32 z1 = c->longitudo * (f32)(k + I) / 16.0f;
        f32 a  = _dorsum(c, z0);
        f32 b  = _dorsum(c, z1);

        _quadrum(s, m, _v(-w, a, z0), _v(-w, b, z1), _v(w, b, z1),
            _v(w, a, z0), _v(0.0f, a - 50.0f, z0));
        /* margo altior est quam gradus: nemo in aquam cadit */
        per (j = -I; j <= I; j += II)
        {
            f32 u = (f32)j;
            f32 e = lorica ? LORICA_LATA : 0.25f;
            f32 h = lorica ? LORICA_ALTA + 0.6f : 1.2f;

            _quadrum(s, m, _v(u * (w + 0.7f), a + h, z0),
                _v(u * (w + 0.7f), b + h, z1), _v(u * (w - e), b + h,
                z1), _v(u * (w - e), a + h, z0), _v(0.0f, a - 50.0f,
                z0));
        }
    }
    _accessus_struere(s, m, m, c, w, FALSUM);
    redde statua_structor_finire(s);
}

b32
viae_pontem_struere (
                           Piscina* piscina,
    constans TerrenumViaeTransitus* t,
              constans MuriMateria* texturae,
                          ViaeOpus* opus)
{
    StatuaStructor* s;
            Corpus  c;
           Lapides  l;
               b32  lapideus;

    si (!piscina || !t || !opus || t->genus != ORBIS_TRANSITUS_PONS)
    {
        redde FALSUM;
    }
    c.t          = t;
    c.longitudo  = _longitudo(t);
    c.imum       = t->imum - t->y0 - FUNDAMENTUM;
    lapideus     = t->via_genus >= (i32)ORBIS_VIA_COMMUNIS;
    c.latus      = t->dimidium + (lapideus ? 0.65f : 0.35f);
    si (c.longitudo < PONS_BREVISSIMUS)
    {
        redde FALSUM;
    }
    s = statua_structor_creare(piscina);
    si (!s)
    {
        redde FALSUM;
    }
    si (lapideus)
    {
        si (!_lapides_parare(&l, s, texturae))
        {
            redde FALSUM;
        }
        _lapideum_struere(&l, &c);
    }
    alioquin
    {
        _ligneum_struere(s, &c, t->imum - t->y0);
    }
    opus->gressus = _gressum_struere(piscina, &c, lapideus);
    redde opus->gressus
        && forma_locanda_finire(piscina, s, &opus->pictura);
}


/* ==================================================
 * Vadum et miliarium
 * ================================================== */

b32
viae_vadum_struere (
                           Piscina* piscina,
    constans TerrenumViaeTransitus* t,
              constans MuriMateria* texturae,
                               i32  semen,
                          ViaeOpus* opus)
{
    StatuaStructor* s;
    StatuaStructor* g;
               s32  materiae[II];
               s32  m;
               f32  l;
               f32  altum;
               s32  n;
               s32  k;

    si (!piscina || !t || !opus || t->genus != ORBIS_TRANSITUS_VADUM)
    {
        redde FALSUM;
    }
    s = statua_structor_creare(piscina);
    g = statua_structor_creare(piscina);
    l = _longitudo(t);
    n = (s32)(l / LAPIDIS_SPATIUM);
    si (!s || !g || n < I)
    {
        redde FALSUM;
    }
    statua_structor_texturas_alienas(s, VERUM);
    per (k = ZEPHYRUM; k < II; k++)
    {
        materiae[k] = _lapidem_parare(s, texturae, texturae
            ? &texturae->lapis : NIHIL, MURI_MATERIA_LAPIDIS_TEGULA,
            k == ZEPHYRUM ? 0.92f : 0.80f);
    }
    m      = statua_structor_materia(g, 128.0f, 128.0f, 128.0f, FALSUM);
    altum  = t->aqua - t->imum + 0.6f;
    per (k = ZEPHYRUM; k < n; k++)
    {
        i32 f = (semen + (i32)k) * 2654435761U;
        f32 a = (f32)(f >> XXIV) / 255.0f - 0.5f;
        f32 b = (f32)((f >> XVI) & 255u) / 255.0f - 0.5f;
        f32 e = (f32)((f >> VIII) & 255u) / 255.0f;
        f32 x = t->dimidium + 0.75f + a * 0.35f;
        f32 z = ((f32)k + 0.5f) * l / (f32)n + b * 0.25f;

        /* truncus latus: tabula plana supra aquam, latera sub ea */
        statua_structor_tubus(s, materiae[k & I], _v(x, -altum, z),
            0.80f + e * 0.10f, _v(x + a * 0.08f, 0.13f + e * 0.05f, z),
            0.66f + e * 0.10f, VII, 0.0f, 1.0f, VERUM);
        statua_structor_tubus(s, materiae[(k + I) & I], _v(x + a
            * 0.08f, 0.13f + e * 0.05f, z), 0.66f + e * 0.10f, _v(x
            + a * 0.08f, 0.21f + e * 0.05f, z), 0.56f + e * 0.10f, VII,
            0.0f, 1.0f, VERUM);
        statua_structor_capsa(g, m, _v(x, -altum, z), _v(1.1f, altum
            + 0.21f, 1.1f));
    }
    opus->gressus = statua_structor_finire(g);
    redde opus->gressus
        && forma_locanda_finire(piscina, s, &opus->pictura);
}

/* linea sculpta in facie tabellae */
interior vacuum
_sulcum (
    StatuaStructor* s,
               s32  materia,
               f32  x0,
               f32  y0,
               f32  x1,
               f32  y1,
               f32  z)
{
    f32 d_x = x1 - x0;
    f32 d_y = y1 - y0;
    f32 l   = _radix(d_x * d_x + d_y * d_y);
    f32 p   = l > 0.0f ? 0.024f / l : 0.0f;
    f32 n_x = -d_y * p;
    f32 n_y = d_x * p;

    _quadrum(s, materia, _v(x0 + n_x, y0 + n_y, z), _v(x1 + n_x, y1
        + n_y, z), _v(x1 - n_x, y1 - n_y, z), _v(x0 - n_x, y0 - n_y,
        z), _v(x0, y0, z - 1.0f));
}

/* litterae numeri Romani; redde quot */
interior s32
_numerum_scribere (
          s32  numerus,
    character* litterae)
{
    hic_manens constans structura {
                       s32  valor;
        constans character* signa;
    } GRADUS[] = {
        { 90, "XC" }, { 50, "L" }, { 40, "XL" }, { 10, "X" },
        { 9, "IX" }, { 5, "V" }, { 4, "IV" }, { 1, "I" }
    };
    s32 n = ZEPHYRUM;
    s32 k;

    per (k = ZEPHYRUM; k < VIII; k++)
    {
        dum (numerus >= GRADUS[k].valor)
        {
            constans character* q;

            per (q = GRADUS[k].signa; *q; q++)
            {
                litterae[n++] = *q;
            }
            numerus -= GRADUS[k].valor;
        }
    }
    litterae[n] = '\0';
    redde n;
}

b32
viae_miliarium_struere (
                 Piscina* piscina,
                     s32  numerus,
    constans MuriMateria* texturae,
                ViaeOpus* opus)
{
    StatuaStructor* s;
    StatuaStructor* g;
         character  litterae[XVI];
               s32  lapis;
               s32  clarus;
               s32  sulcus;
               f32  summa  = 0.0f;
               f32  x;
               f32  h      = 0.30f;     /* altitudo litterarum */
               f32  scala;
               s32  n;
               s32  k;

    si (   !piscina || !opus || numerus < I
        || numerus > VIAE_MILIARIUM_MAXIMUM)
    {
        redde FALSUM;
    }
    s = statua_structor_creare(piscina);
    g = statua_structor_creare(piscina);
    si (!s || !g)
    {
        redde FALSUM;
    }
    statua_structor_texturas_alienas(s, VERUM);
    lapis   = _lapidem_parare(s, texturae, texturae ? &texturae->lapis
        : NIHIL, MURI_MATERIA_LAPIDIS_TEGULA, 0.98f);
    clarus  = _lapidem_parare(s, texturae, texturae ? &texturae->lapis
        : NIHIL, MURI_MATERIA_LAPIDIS_TEGULA, 1.12f);
    sulcus  = statua_structor_materia(s, 52.0f, 46.0f, 40.0f, FALSUM);
    statua_structor_capsa(s, lapis, _v(0.0f, -0.6f, 0.0f), _v(1.0f,
        0.92f, 1.0f));
    statua_structor_tubus(s, lapis, _v(0.0f, 0.30f, 0.0f), 0.36f,
        _v(0.0f, 2.15f, 0.0f), 0.32f, XII, 0.0f, 1.0f, VERUM);
    statua_structor_tubus(s, clarus, _v(0.0f, 2.15f, 0.0f), 0.40f,
        _v(0.0f, 2.30f, 0.0f), 0.38f, XII, 0.0f, 1.0f, VERUM);
    statua_structor_tubus(s, clarus, _v(0.0f, 2.30f, 0.0f), 0.34f,
        _v(0.0f, 2.46f, 0.0f), 0.12f, XII, 0.0f, 1.0f, VERUM);
    /* tabella plana in fronte columnae */
    statua_structor_capsa(s, clarus, _v(0.0f, 1.25f, 0.20f), _v(0.62f,
        0.60f, 0.40f));
    n = _numerum_scribere(numerus, litterae);
    per (k = ZEPHYRUM; k < n; k++)
    {
        summa += litterae[k] == 'I' ? 0.35f : litterae[k] == 'L'
            ? 0.65f : 0.85f;
    }
    /* litterae in tabella manent: numerus longus minuitur */
    scala  = summa * h > 0.54f ? 0.54f / summa : h;
    x      = -summa * scala * 0.5f;
    per (k = ZEPHYRUM; k < n; k++)
    {
        f32 l  = (litterae[k] == 'I' ? 0.35f : litterae[k] == 'L'
            ? 0.65f : 0.85f) * scala;
        f32 a  = x + l * 0.14f;
        f32 b  = x + l * 0.86f;
        f32 c  = x + l * 0.5f;
        f32 y0 = 1.55f - h * 0.5f;
        f32 y1 = 1.55f + h * 0.5f;
        f32 z  = 0.408f;

        commutatio (litterae[k])
        {
            casus 'I':
                _sulcum(s, sulcus, c, y0, c, y1, z);
                frange;
            casus 'V':
                _sulcum(s, sulcus, a, y1, c, y0, z);
                _sulcum(s, sulcus, c, y0, b, y1, z);
                frange;
            casus 'X':
                _sulcum(s, sulcus, a, y0, b, y1, z);
                _sulcum(s, sulcus, a, y1, b, y0, z);
                frange;
            casus 'L':
                _sulcum(s, sulcus, a, y1, a, y0, z);
                _sulcum(s, sulcus, a, y0, b, y0, z);
                frange;
            casus 'C':
                _sulcum(s, sulcus, b, y1, a, y1 - h * 0.2f, z);
                _sulcum(s, sulcus, a, y1 - h * 0.2f, a, y0 + h * 0.2f,
                    z);
                _sulcum(s, sulcus, a, y0 + h * 0.2f, b, y0, z);
                frange;
            ordinarius:
                frange;
        }
        x += l;
    }
    statua_structor_capsa(g, statua_structor_materia(g, 128.0f, 128.0f,
        128.0f, FALSUM), _v(0.0f, -0.6f, 0.0f), _v(1.2f, 3.0f, 1.2f));
    opus->gressus = statua_structor_finire(g);
    redde opus->gressus
        && forma_locanda_finire(piscina, s, &opus->pictura);
}
