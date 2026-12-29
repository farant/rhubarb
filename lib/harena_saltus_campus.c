/* harena_saltus_campus.c - vide harena_saltus_campus.h */

#include "harena_saltus_campus.h"
#include "saltator_acta.h"
#include "saltator_via.h"
#include "sors.h"
#include <stdio.h>
#include <string.h>

#define PARTES_MINIMAE    IV
#define PARTES_MAXIMAE    VII
#define PROFUNDA          9.0f      /* hinc difficultas non crescit */
#define TABULATI_LATUS    5.5f
#define CRASSITUDO        12.0f     /* saxum sub tabulato */
#define FOVEAE_ALTITUDO   3.6f      /* a tabulato imo ad spinas */
#define SPINARUM          0.7f
#define STATIONIS_LOCUS   1.6f      /* a margine sinistro tabulati */

nomen structura {
    SaltatorCampus* campus;
              Sors  sors;
               f32  x;              /* margo dexter tabulati ultimi */
               f32  y;              /* summum eius */
               f32  difficultas;    /* 0 .. 1 */
} Genitura;

SaltatorMores
harena_saltus_mores_corporis (vacuum)
{
    SaltatorMores m = saltator_mores_ordinarii();

    m.oculi_altitudo = 1.4f;        /* fovea quoque videtur */
    redde m;
}


/* ==================================================
 * Res
 * ================================================== */

interior SaltatorRes*
_rem_addere (
         Genitura* g,
    SaltatorGenus  genus,
    SaltatorColor  color,
              f32  x,
              f32  y,
              f32  latitudo,
              f32  altitudo)
{
    SaltatorCampus* c   = g->campus;
       SaltatorRes* res = &c->res[c->numerus < SALTATOR_RES_MAXIMAE
           ? c->numerus : SALTATOR_RES_MAXIMAE - I];

    memset(res, ZEPHYRUM, magnitudo(*res));
    sprintf(res->id, "r%u", c->numerus);
    res->genus        = genus;
    res->color        = color;
    res->x            = x;
    res->y            = y;
    res->latitudo     = latitudo;
    res->altitudo     = altitudo;
    res->profunditas  = 4.0f;
    si (c->numerus < SALTATOR_RES_MAXIMAE)
    {
        c->numerus++;
    }
    redde res;
}

/* saxum a @a ad @b, summum in @y */
interior vacuum
_saxum (
    Genitura* g,
         f32  a,
         f32  b,
         f32  y)
{
    (vacuum)_rem_addere(g, SALTATOR_SOLIDUM, SALTATOR_SAXUM,
        (a + b) * 0.5f, y - CRASSITUDO, b - a, CRASSITUDO);
}

/* spinae a @a ad @b, infra summum @imum tabulatorum vicinorum */
interior vacuum
_foveam (
    Genitura* g,
         f32  a,
         f32  b,
         f32  imum)
{
    f32 y = imum - FOVEAE_ALTITUDO - SPINARUM;

    (vacuum)_rem_addere(g, SALTATOR_PERICULUM, SALTATOR_RUBER,
        (a + b) * 0.5f, y, b - a, SPINARUM);
    (vacuum)_rem_addere(g, SALTATOR_SOLIDUM, SALTATOR_SAXUM,
        (a + b) * 0.5f, y - 6.0f, b - a, 6.0f);
}

/* tabulatum quietis cum lucerna, a margine praesenti */
interior vacuum
_tabulatum (
    Genitura* g,
         f32  latitudo)
{
    _saxum(g, g->x, g->x + latitudo, g->y);
    (vacuum)_rem_addere(g, SALTATOR_STATIO, SALTATOR_CAERULEUS,
        g->x + STATIONIS_LOCUS, g->y, 0.6f, 2.0f);
    g->x += latitudo;
}

/* [a, b) */
interior f32
_inter (
    Genitura* g,
         f32  a,
         f32  b)
{
    redde a + (b - a) * sors_f32(&g->sors);
}

interior f32
_minor (
    f32 a,
    f32 b)
{
    redde a < b ? a : b;
}


/* ==================================================
 * Partes: quaeque a margine tabulati ad initium proximi
 * ================================================== */

interior vacuum
_lacunas (
    Genitura* g)
{
    f32 a     = g->x;
    f32 imum  = g->y;
    i32 n     = II + sors_intra(&g->sors, II);
    i32 k;

    per (k = ZEPHYRUM; k < n; k++)
    {
        f32 lacuna   = _inter(g, 2.4f, 3.2f) + g->difficultas * 1.1f;
        f32 columna  = _inter(g, 2.0f, 2.8f) - g->difficultas * 0.7f;

        g->x += lacuna;
        g->y += _inter(g, -1.3f, 1.1f);
        si (k + I < n)
        {
            _saxum(g, g->x, g->x + columna, g->y);
            g->x += columna;
        }
        imum = _minor(imum, g->y);
    }
    _foveam(g, a, g->x, imum);
}

interior vacuum
_spinas (
    Genitura* g)
{
    i32 n          = II + (g->difficultas > 0.5f ? I : ZEPHYRUM);
    f32 a          = g->x;
    f32 longitudo  = 1.0f;
    i32 k;

    per (k = ZEPHYRUM; k < n; k++)
    {
        f32 latus = _inter(g, 1.0f, 1.5f) + g->difficultas * 0.9f;

        (vacuum)_rem_addere(g, SALTATOR_PERICULUM, SALTATOR_RUBER,
            a + longitudo + latus * 0.5f, g->y, latus, SPINARUM);
        longitudo += latus + _inter(g, 3.0f, 3.8f);
    }
    _saxum(g, a, a + longitudo, g->y);
    g->x += longitudo;
}

interior vacuum
_descensum (
    Genitura* g)
{
    f32 a     = g->x;
    f32 imum;
    i32 k;

    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 columna = _inter(g, 2.6f, 3.2f) - g->difficultas * 0.6f;

        g->x += _inter(g, 2.0f, 2.8f) + g->difficultas * 0.8f;
        g->y -= _inter(g, 2.2f, 3.0f);
        si (k == ZEPHYRUM)
        {
            _saxum(g, g->x, g->x + columna, g->y);
            g->x += columna;
        }
    }
    imum = g->y;
    _foveam(g, a, g->x, imum);
}

/* asseres alternis lateribus ad rupem; solum sub eis tutum est */
interior vacuum
_ascensum (
    Genitura* g)
{
    f32 latus  = 7.0f;
    f32 rise   = _inter(g, 2.0f, 2.3f);
    i32 n      = II + sors_intra(&g->sors, II);
    i32 k;

    _saxum(g, g->x, g->x + latus, g->y);
    per (k = ZEPHYRUM; k < n; k++)
    {
        /* ultimus a latere rupis */
        f32 x = g->x + ((n - k) % II ? latus - 1.6f : 1.8f);

        (vacuum)_rem_addere(g, SALTATOR_PERVIUM, SALTATOR_LIGNUM, x,
            g->y + rise * (f32)(k + I) - 0.3f, 2.8f, 0.3f);
    }
    g->x += latus;
    g->y += rise * (f32)n + 1.4f;
}

interior vacuum
_vectorem (
    Genitura* g)
{
            f32 lata = _inter(g, 8.5f, 10.5f)
                + g->difficultas * 2.0f;
            f32  tabulae = 3.0f - g->difficultas * 0.8f;
    SaltatorRes* res;

    res = _rem_addere(g, SALTATOR_SOLIDUM, SALTATOR_LIGNUM,
        g->x + 0.6f + tabulae * 0.5f, g->y - 0.5f, tabulae, 0.5f);
    res->iter_x       = lata - tabulae - 1.2f;
    res->periodus     = _inter(g, 5.0f, 6.0f) - g->difficultas;
    res->phasis       = _inter(g, 0.0f, 0.9f);
    res->profunditas  = 2.4f;
    _foveam(g, g->x, g->x + lata, g->y);
    g->x += lata;
}

interior vacuum
_elevatorem (
    Genitura* g)
{
            f32  altitudo  = _inter(g, 4.5f, 6.5f);
            f32  lata      = 3.8f;
    SaltatorRes* res;

    res = _rem_addere(g, SALTATOR_SOLIDUM, SALTATOR_LIGNUM,
        g->x + lata * 0.5f, g->y - 0.5f, 2.8f, 0.5f);
    res->iter_y       = altitudo;
    res->periodus     = _inter(g, 5.0f, 6.0f) - g->difficultas;
    res->phasis       = _inter(g, 0.0f, 0.9f);
    res->profunditas  = 2.4f;
    _foveam(g, g->x, g->x + lata, g->y);
    g->x += lata;
    g->y += altitudo;
}

/* cor in assere super tabulatum: qui ascendit capit */
interior vacuum
_cor (
    Genitura* g)
{
    f32 x = g->x - 2.0f;

    (vacuum)_rem_addere(g, SALTATOR_PERVIUM, SALTATOR_LIGNUM, x,
        g->y + 2.2f, 2.0f, 0.3f);
    (vacuum)_rem_addere(g, SALTATOR_NUMMUS, SALTATOR_RUBER, x,
        g->y + 4.4f, 0.7f, 0.7f);
}

interior vacuum
_partem (
            Genitura* g,
    HarenaSaltusPars  pars)
{
    commutatio (pars)
    {
        casus HARENA_PARS_SPINAE:
            _spinas(g);
            frange;
        casus HARENA_PARS_DESCENSUS:
            _descensum(g);
            frange;
        casus HARENA_PARS_ASCENSUS:
            _ascensum(g);
            frange;
        casus HARENA_PARS_VECTOR:
            _vectorem(g);
            frange;
        casus HARENA_PARS_ELEVATOR:
            _elevatorem(g);
            frange;
        casus HARENA_PARS_LACUNAE:
        ordinarius:
            _lacunas(g);
            frange;
    }
}


/* ==================================================
 * Campus
 * ================================================== */

vacuum
harena_saltus_campum_generare (
               i64  semen,
               s32  profunditas,
               i32  varietas,
    SaltatorCampus* campus)
{
    Genitura g;
         i32 ordo[HARENA_PARTES];
         i32 n = PARTES_MINIMAE + (i32)(profunditas > ZEPHYRUM
             ? profunditas : ZEPHYRUM) / III;
         i32 k;

    memset(campus, ZEPHYRUM, magnitudo(*campus));
    sprintf(campus->titulus, "Floor %d", profunditas);
    g.campus = campus;
    sors_seminare(&g.sors, semen, (i64)profunditas * C + (i64)varietas);
    g.difficultas  = (f32)profunditas / PROFUNDA;
    g.difficultas  = g.difficultas > 1.0f ? 1.0f : g.difficultas;
    g.x            = 5.0f;
    g.y            = 0.0f;
    n              = n > PARTES_MAXIMAE ? PARTES_MAXIMAE : n;

    campus->sinister  = -5.0f;
    campus->initium   = campus->numerus;
    (vacuum)_rem_addere(&g, SALTATOR_INITIUM, SALTATOR_HERBA, -2.0f,
        0.0f, 1.0f, 1.0f);
    _saxum(&g, -8.0f, g.x, 0.0f);

    /* partes omnes in ordine fortuito antequam ulla redit */
    per (k = ZEPHYRUM; k < HARENA_PARTES; k++)
    {
        ordo[k] = k;
    }
    sors_miscere(&g.sors, ordo, HARENA_PARTES, magnitudo(i32));
    per (k = ZEPHYRUM; k < n; k++)
    {
        _partem(&g, (HarenaSaltusPars)ordo[k % HARENA_PARTES]);
        si (k + I < n)
        {
            _tabulatum(&g, TABULATI_LATUS);
        }
        si (k == n / II)
        {
            _cor(&g);
        }
    }
    /* tabulatum ultimum: scala deorsum */
    _tabulatum(&g, 10.0f);
    (vacuum)_rem_addere(&g, SALTATOR_META, SALTATOR_AURUM, g.x - 3.0f,
        g.y, 1.2f, 2.4f);
    campus->dexter  = g.x - 1.0f;
    campus->imum    = 0.0f;
    per (k = ZEPHYRUM; k < campus->numerus; k++)
    {
        /* spinae omnes supra hoc sunt: cautela sola */
        campus->imum = _minor(campus->imum, campus->res[k].y - 2.0f);
    }
}

interior i8
_gradus_viae (
    constans SaltatorVoluntas* v)
{
    redde (i8)((v->x > 0.0f ? HARENA_VIA_DEXTRORSUM : ZEPHYRUM)
        | (v->x < 0.0f ? HARENA_VIA_SINISTRORSUM : ZEPHYRUM)
        | (v->saltus ? HARENA_VIA_SALTUS : ZEPHYRUM)
        | (v->deorsum ? HARENA_VIA_DEORSUM : ZEPHYRUM));
}

b32
harena_saltus_campum_probare (
    constans SaltatorCampus* campus,
                    Piscina* piscina,
            HarenaSaltusVia* via)
{
       SaltatorMores mores = harena_saltus_mores_corporis();
    SaltatorVoluntas v;
            ActaLudi acta;

    si (   !saltator_acta_creare(&acta, piscina)
        || !saltator_via_quaerere(campus, &mores, piscina, &acta,
            NIHIL))
    {
        redde FALSUM;
    }
    si (!via)
    {
        redde VERUM;
    }
    via->numerus = ZEPHYRUM;
    dum (saltator_acta_proxima(&acta, &v))
    {
        si (via->numerus >= HARENA_SALTUS_VIA_MAXIMA)
        {
            redde FALSUM;
        }
        via->gradus[via->numerus++] = _gradus_viae(&v);
    }
    redde VERUM;
}
