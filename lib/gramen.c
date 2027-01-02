/* gramen.c - gramen soli generati: vide gramen.h */
#include "gramen.h"
#include <math.h>
#include <string.h>

#define DUO_PI       6.2831853f
#define MERSIO       0.03f   /* radix sub solo */
#define SEMEN_LOCI   0x4752414DU
#define UNDA_MACULAE 11.0f   /* maculae rarae et densae */
#define UNDA_VIGORIS 17.0f   /* plagae altae et humiles */
/* larvae saxeti et silvae in quoque quarto angulo rogantur, inter eos
 * linealiter: lentae sunt et carae (quaeque altitudinem et clivum
 * denuo computat - XIV ms ex XIX per tesseram erant) */
#define LARVAE_PASSUS  IV

/* integri mixti: (a, b, semen) -> XXXII bits */
interior i32
_miscere (
    i32 a,
    i32 b,
    i32 semen)
{
    i32 h;

    h = a * 0x9E3779B1U + b * 0x85EBCA77U + semen * 0xC2B2AE3DU;
    h ^= h >> XV;
    h *= 0x2C1B3C6DU;
    h ^= h >> XII;
    h *= 0x297A2D39U;
    h ^= h >> XV;
    redde h;
}

/* [0, 1) ex bitis XXIV */
interior f32
_unitas (
    i32 h)
{
    redde (f32)(h & 0xFFFFFFU) / 16777216.0f;
}

/* 0 sub a, 1 supra b, lenis inter */
interior f32
_gradus_lenis (
    f32 a,
    f32 b,
    f32 v)
{
    f32 t = (v - a) / (b - a);

    si (t <= 0.0f)
    {
        redde 0.0f;
    }
    si (t >= 1.0f)
    {
        redde 1.0f;
    }
    redde t * t * (3.0f - 2.0f * t);
}

/* strepitus valoris lenis in [0, 1), cella una unitas */
interior f32
_strepitus (
    f32 x,
    f32 z,
    i32 semen)
{
    f32 px   = (f32)floor((f64)x);
    f32 p_z  = (f32)floor((f64)z);
    f32 u    = x - px;
    f32 v    = z - p_z;
    i32 ix   = (i32)(s32)px;
    i32 i_z  = (i32)(s32)p_z;
    f32 a    = _unitas(_miscere(ix, i_z, semen));
    f32 b    = _unitas(_miscere(ix + I, i_z, semen));
    f32 c    = _unitas(_miscere(ix, i_z + I, semen));
    f32 d    = _unitas(_miscere(ix + I, i_z + I, semen));

    u = u * u * (3.0f - 2.0f * u);
    v = v * v * (3.0f - 2.0f * v);
    redde (a + (b - a) * u) * (1.0f - v) + (c + (d - c) * u) * v;
}

GramenMores
gramen_mores_ordinarii (
    vacuum)
{
    GramenMores m;

    m.densitas      = 9.0f;
    m.laminae       = V;
    m.altitudo      = 0.38f;
    m.latitudo      = 0.07f;
    m.pars          = NIHIL;
    m.partis_datum  = NIHIL;
    redde m;
}

/* pars copiae ex aqua et clivo sola (vilis) */
interior f32
_copia_loci (
    f32 supra_aquam,
    f32 clivus)
{
    redde _gradus_lenis(0.35f, 1.1f, supra_aquam)
        * (1.0f - _gradus_lenis(0.7f, 1.2f, clivus));
}

/* pars copiae ex larvis saxeti et silvae */
interior f32
_copia_larvarum (
    f32 saxetum,
    f32 silva)
{
    redde (1.0f - _gradus_lenis(0.3f, 0.6f, saxetum))
        * (1.0f - 0.7f * silva);
}

/* via trita: gramen a margine paulatim crescit; inter orbitas viae
 * plaustrorum rarum manet */
interior f32
_copia_viae (
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z)
{
    TerrenumViaeLocus via;
                  f32 c;

    si (   !regio->via.quaerere
        || !regio->via.quaerere(regio->via.datum, x, z, &via))
    {
        redde 1.0f;
    }
    c = _gradus_lenis(-0.2f, 1.6f, via.spatium);
    si (via.genus == TERRENUM_VIAE_HERBOSA)
    {
        f32 m = 0.35f * (1.0f - _gradus_lenis(0.3f, 0.8f, via.a_media));

        c = c > m ? c : m;
    }
    redde c;
}

f32
gramen_copia (
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z,
                       f32  altitudo,
                       f32  clivus)
{
    f32 c;

    si (!regio)
    {
        redde 0.0f;
    }
    c = _copia_loci(altitudo - terrenum_aqua_loci(regio, x, z), clivus);
    si (c <= 0.0f)
    {
        redde 0.0f;
    }
    /* forma posita: gramen in muro non crescit */
    {
        constans TerrenumForma* posita = terrenum_forma_loci(regio, x,
            z, NIHIL);

        si (   posita && posita->spatium
            && posita->spatium(posita->datum, x - posita->x,
                z - posita->z) < posita->spatium_graminis)
        {
            redde 0.0f;
        }
        si (   !posita && regio->nudum
            && regio->nudum(regio->nudi_datum, x, z)
                < TERRENUM_NUDUM_GRAMINIS)
        {
            redde 0.0f;
        }
    }
    c *= _copia_viae(regio, x, z);
    si (c <= 0.0f)
    {
        redde 0.0f;
    }
    redde c * _copia_larvarum(terrenum_saxetum(regio, x, z),
        terrenum_silva(regio, x, z));
}

/* maculae: hic densum, illic rarum */
interior f32
_macula (
    f32 x,
    f32 z,
    i32 semen)
{
    redde 0.55f + 0.9f * _strepitus(x / UNDA_MACULAE, z / UNDA_MACULAE,
        semen + VII);
}

/* quam altae laminae hic sint, ex copia (caesa ad I) */
interior f32
_vigor (
    f32 x,
    f32 z,
    f32 copia,
    f32 laeta,
    i32 semen)
{
    redde (0.65f + 0.7f * _strepitus(x / UNDA_VIGORIS, z / UNDA_VIGORIS,
        semen + XI))
        * (0.5f + 0.5f * (copia > 1.0f ? 1.0f : copia))
        * (1.0f + 0.9f * laeta);
}

f32
gramen_tegimen (
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z)
{
    f32 copia;
    f32 laeta;
    i32 semen;

    si (!regio)
    {
        redde 0.0f;
    }
    copia = gramen_copia(regio, x, z, terrenum_altitudo(regio, x, z),
        terrenum_clivus(regio, x, z));
    si (copia <= 0.0f)
    {
        redde 0.0f;
    }
    semen = (i32)regio->semen ^ SEMEN_LOCI;
    copia *= _macula(x, z, semen);
    laeta = terrenum_formae_luxuria(regio, x, z);
    si (copia < laeta)
    {
        copia = laeta;
    }
    redde (copia > 1.0f ? 1.0f : copia)
        * _vigor(x, z, copia, laeta, semen);
}

/* opus unum: bis percurritur (numerat, deinde scribit) */
nomen structura {
    constans TerrenumRegio* regio;
      constans GramenMores* mores;
                       f32  x0;
                       f32  z0;
                       f32  latus;
                       f32  passus;
                       i32  n;        /* facies in latere */
              constans f32* anguli;   /* (n + I) * (n + I) */
              constans f32* larvae;   /* copia larvarum in angulis:
                                       * inter eos linealiter (larvae
                                       * lentae sunt; per radicem
                                       * rogare decies carius erat) */
                       f32  cella;    /* latus cellae caespitis */
                    Statua* statua;   /* NIHIL: numerat solum */
                       i32  cursor;   /* vertices scripti */
                       i32  caespites;
              constans f32* viae;     /* pars graminis iuxta vias in
                                       * angulis, aut NIHIL */
              constans f32* laetae;   /* fascia laeta in angulis,
                                       * aut NIHIL (regio sine ea) */
} Opus;

interior vacuum
_verticem (
    Opus* o,
     f32  x,
     f32  y,
     f32  z,
     f32  s,
     f32  t)
{
    memoriae_index q = (memoriae_index)o->cursor;

    o->statua->positiones[q * III]       = x;
    o->statua->positiones[q * III + I]   = y;
    o->statua->positiones[q * III + II]  = z;
    /* sursum: gramen ut solum sub eo illuminatur */
    o->statua->normales[q * III]        = 0.0f;
    o->statua->normales[q * III + I]    = 1.0f;
    o->statua->normales[q * III + II]   = 0.0f;
    o->statua->coordinatae[q * II]      = s;
    o->statua->coordinatae[q * II + I]  = t;
    o->statua->indices[q]               = o->cursor;
    o->cursor++;
}

interior vacuum
_caespitem (
    Opus* o,
     f32  x,
     f32  z,
     f32  h,
     f32  vigor,
     i32  sors)
{
    f32 s = _unitas(sors);
    i32 k;

    o->caespites++;
    si (!o->statua)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < o->mores->laminae; k++)
    {
        i32 sors_laminae   = _miscere(sors, k, SEMEN_LOCI);
        f32 angulus = DUO_PI * ((f32)k + _unitas(sors_laminae))
            / (f32)o->mores->laminae;
        f32 alt  = o->mores->altitudo * vigor
            * (0.7f + 0.6f * _unitas(_miscere(sors_laminae, I,
            SEMEN_LOCI)));
        f32 lat  = 0.5f * o->mores->latitudo
            * (0.8f + 0.4f * _unitas(_miscere(sors_laminae, II,
            SEMEN_LOCI)));
        f32 inclinatio = (0.15f + 0.45f
            * _unitas(_miscere(sors_laminae, III, SEMEN_LOCI))) * alt;
        f32 dx       = (f32)cos((f64)angulus);
        f32 d_z      = (f32)sin((f64)angulus);
        f32 basis_x  = x + dx * 0.03f;
        f32 basis_z  = z + d_z * 0.03f;

        _verticem(o, basis_x - d_z * lat, h - MERSIO, basis_z
            + dx * lat,
            s, 0.0f);
        _verticem(o, basis_x + d_z * lat, h - MERSIO, basis_z
            - dx * lat,
            s, 0.0f);
        _verticem(o, basis_x + dx * inclinatio, h + alt,
            basis_z + d_z * inclinatio, s, 1.0f);
    }
}

interior s32
_cella_faciei (
    f32 v,
    i32 n)
{
    s32 k = (s32)v;

    si (k < ZEPHYRUM)
    {
        k = ZEPHYRUM;
    }
    si (k > (s32)n - I)
    {
        k = (s32)n - I;
    }
    redde k;
}

interior vacuum
_percurrere (
    Opus* o)
{
    i32 semen  = (i32)o->regio->semen ^ SEMEN_LOCI;
    s32 i0     = (s32)floor((f64)(o->x0 / o->cella));
    s32 i1     = (s32)floor((f64)((o->x0 + o->latus) / o->cella));
    s32 k0     = (s32)floor((f64)(o->z0 / o->cella));
    s32 k1     = (s32)floor((f64)((o->z0 + o->latus) / o->cella));
    i32 m      = o->n + I;
    s32 ix;
    s32 i_z;

    o->cursor     = ZEPHYRUM;
    o->caespites  = ZEPHYRUM;
    per (i_z = k0; i_z <= k1; i_z++)
    {
        per (ix = i0; ix <= i1; ix++)
        {
            i32 sors  = _miscere((i32)ix, (i32)i_z, semen);
            f32 x     = ((f32)ix + _unitas(sors)) * o->cella;
            f32 z    = ((f32)i_z
                + _unitas(_miscere(sors, I, semen))) * o->cella;
                     f32  fx;
                     f32  f_z;
                     s32  cx;
                     s32  c_z;
                     f32  g_x;
                     f32  g_z;
                     f32  h;
                     f32  copia;
                     f32  laeta;
            constans f32* a;

            si (   x < o->x0 || x >= o->x0 + o->latus
                || z < o->z0 || z >= o->z0 + o->latus)
            {
                perge;
            }
            fx   = (x - o->x0) / o->passus;
            f_z  = (z - o->z0) / o->passus;
            cx   = _cella_faciei(fx, o->n);
            c_z  = _cella_faciei(f_z, o->n);
            a    = &o->anguli[(memoriae_index)c_z * m
                + (memoriae_index)cx];
            h    = terrenum_faciei_altitudo(a[ZEPHYRUM], a[I],
                a[m + I], a[m], fx - (f32)cx, f_z - (f32)c_z,
                &g_x, &g_z);
            /* aqua LOCI: in lacu et flumine nullum gramen */
            copia = _copia_loci(h - terrenum_aqua_loci(o->regio, x, z),
                (f32)sqrt((f64)(g_x * g_x + g_z * g_z)) / o->passus);
            si (copia <= 0.0f)
            {
                perge;
            }
            {
                constans f32* l = &o->larvae[(memoriae_index)c_z * m
                    + (memoriae_index)cx];
                         f32 u = fx - (f32)cx;
                         f32 v = f_z - (f32)c_z;

                copia *= (l[ZEPHYRUM] + (l[I] - l[ZEPHYRUM]) * u)
                    * (1.0f - v) + (l[m] + (l[m + I] - l[m]) * u) * v;
            }
            si (copia <= 0.0f)
            {
                perge;
            }
            si (o->viae)
            {
                constans f32* l = &o->viae[(memoriae_index)c_z * m
                    + (memoriae_index)cx];
                         f32 u = fx - (f32)cx;
                         f32 v = f_z - (f32)c_z;

                copia *= (l[ZEPHYRUM] + (l[I] - l[ZEPHYRUM]) * u)
                    * (1.0f - v) + (l[m] + (l[m + I] - l[m]) * u) * v;
                si (copia <= 0.0f)
                {
                    perge;
                }
            }
            copia *= _macula(x, z, semen);
            /* fascia laeta ad pedem operis (castella-spec C24):
             * densius et altius */
            laeta = 0.0f;
            si (o->laetae)
            {
                /* inter angulos faciei: fascia lata est, per
                 * caespitem rogare bis carius erat */
                constans f32* l = &o->laetae[(memoriae_index)c_z * m
                    + (memoriae_index)cx];
                         f32 u = fx - (f32)cx;
                         f32 v = f_z - (f32)c_z;

                laeta = (l[ZEPHYRUM] + (l[I] - l[ZEPHYRUM]) * u)
                    * (1.0f - v) + (l[m] + (l[m + I] - l[m]) * u) * v;
            }
            si (laeta > 0.0f && copia < laeta)
            {
                copia = laeta;
            }
            si (o->mores->pars)
            {
                copia *= o->mores->pars(o->mores->partis_datum, x, z);
            }
            si (_unitas(_miscere(sors, II, semen)) >= copia)
            {
                perge;
            }
            _caespitem(o, x, z, h, _vigor(x, z, copia, laeta, semen),
                _miscere(sors, III, semen));
        }
    }
}

Statua*
gramen_tesseram_struere (
    constans TerrenumRegio* regio,
                       f32  x0,
                       f32  z0,
                       f32  latus,
                       f32  passus,
      constans GramenMores* mores,
            constans Imago* solum,
                   Piscina* piscina,
              GramenNumeri* numeri)
{
             Opus  o;
           Statua* statua;
      StatuaNodus* nodus;
    StatuaMateria* materia;
              f32* anguli;
              f32* larvae;
              i32  vertices;
              i32  rarae;     /* passus larvarum in angulis */
              b32  formae = FALSUM;
              i32  ix;
              i32  i_z;

    si (numeri)
    {
        memset(numeri, ZEPHYRUM, magnitudo(*numeri));
    }
    si (   !regio || !mores || !piscina || !solum || !solum->pixela
        || solum->latitudo < I || solum->altitudo < I
        || !(latus > 0.0f) || !(passus > 0.0f)
        || latus / passus > 2048.0f
        || !(mores->densitas >= GRAMEN_DENSITAS_MINIMA)
        || !(mores->densitas <= GRAMEN_DENSITAS_MAXIMA)
        || mores->laminae < I
        || mores->laminae > GRAMEN_LAMINAE_MAXIMAE
        || !(mores->altitudo > 0.0f) || !(mores->latitudo > 0.0f))
    {
        redde NIHIL;
    }
    memset(&o, ZEPHYRUM, magnitudo(o));
    o.regio  = regio;
    o.mores  = mores;
    o.x0     = x0;
    o.z0     = z0;
    o.latus  = latus;
    o.n      = (i32)(latus / passus + 0.5f);
    si (o.n < I)
    {
        redde NIHIL;
    }
    o.passus  = latus / (f32)o.n;
    o.cella   = 1.0f / (f32)sqrt((f64)mores->densitas);
    anguli = (f32*)piscina_allocare(piscina,
        (memoriae_index)(o.n + I) * (o.n + I) * magnitudo(f32));
    larvae = (f32*)piscina_allocare(piscina,
        (memoriae_index)(o.n + I) * (o.n + I) * magnitudo(f32));
    si (!anguli || !larvae)
    {
        redde NIHIL;
    }
    {
        i32 q;

        per (q = ZEPHYRUM; q < TERRENUM_FORMAE_MAXIMAE; q++)
        {
            si (   regio->formae[q].altitudo
                && regio->formae[q].luxuria > 0.0f)
            {
                formae = VERUM;
            }
        }
    }
    si (formae)
    {
        f32* laetae = (f32*)piscina_allocare(piscina,
            (memoriae_index)(o.n + I) * (o.n + I) * magnitudo(f32));
        b32 ulla = FALSUM;

        si (!laetae)
        {
            redde NIHIL;
        }
        per (i_z = ZEPHYRUM; i_z <= o.n; i_z++)
        {
            per (ix = ZEPHYRUM; ix <= o.n; ix++)
            {
                f32 l = terrenum_formae_luxuria(regio,
                    x0 + (f32)ix * o.passus, z0 + (f32)i_z * o.passus);

                laetae[(memoriae_index)i_z * (o.n + I) + ix] = l;
                si (l > 0.0f)
                {
                    ulla = VERUM;
                }
            }
        }
        o.laetae = ulla ? laetae : NIHIL;
    }
    /* via angusta est: in quoque angulo rogatur, non rarius */
    si (regio->via.quaerere)
    {
        f32* viae = (f32*)piscina_allocare(piscina,
            (memoriae_index)(o.n + I) * (o.n + I) * magnitudo(f32));
        b32 ulla = FALSUM;

        si (!viae)
        {
            redde NIHIL;
        }
        per (i_z = ZEPHYRUM; i_z <= o.n; i_z++)
        {
            per (ix = ZEPHYRUM; ix <= o.n; ix++)
            {
                f32 l = _copia_viae(regio, x0 + (f32)ix * o.passus,
                    z0 + (f32)i_z * o.passus);

                viae[(memoriae_index)i_z * (o.n + I) + ix] = l;
                si (l < 1.0f)
                {
                    ulla = VERUM;
                }
            }
        }
        o.viae = ulla ? viae : NIHIL;
    }
    rarae = o.n % LARVAE_PASSUS == ZEPHYRUM ? LARVAE_PASSUS : I;
    per (i_z = ZEPHYRUM; i_z <= o.n; i_z++)
    {
        per (ix = ZEPHYRUM; ix <= o.n; ix++)
        {
            f32 x = x0 + (f32)ix * o.passus;
            f32 z = z0 + (f32)i_z * o.passus;

            anguli[(memoriae_index)i_z * (o.n + I) + ix]
                = terrenum_altitudo(regio, x, z);
            si (ix % rarae == ZEPHYRUM && i_z % rarae == ZEPHYRUM)
            {
                larvae[(memoriae_index)i_z * (o.n + I) + ix]
                    = _copia_larvarum(terrenum_saxetum(regio, x, z),
                        terrenum_silva(regio, x, z));
            }
        }
    }
    /* anguli ceteri: inter quattuor rogatos (hi non scribuntur) */
    per (i_z = ZEPHYRUM; i_z <= o.n; i_z++)
    {
        per (ix = ZEPHYRUM; ix <= o.n; ix++)
        {
                     i32  a_x  = ix - ix % rarae;
                     i32  a_z  = i_z - i_z % rarae;
                     i32  b_x  = a_x + rarae > o.n ? o.n : a_x + rarae;
                     i32  b_z  = a_z + rarae > o.n ? o.n : a_z + rarae;
                     f32  u    = (f32)(ix - a_x) / (f32)rarae;
                     f32  v    = (f32)(i_z - a_z) / (f32)rarae;
            constans f32* l    = larvae;
          memoriae_index  m    = (memoriae_index)o.n + I;

            si (ix == a_x && i_z == a_z)
            {
                perge;
            }
            larvae[(memoriae_index)i_z * m + ix]
                = (l[a_z * m + a_x] + (l[a_z * m + b_x]
                    - l[a_z * m + a_x]) * u) * (1.0f - v)
                + (l[b_z * m + a_x] + (l[b_z * m + b_x]
                    - l[b_z * m + a_x]) * u) * v;
        }
    }
    o.anguli = anguli;
    o.larvae = larvae;
    _percurrere(&o);
    si (o.caespites == ZEPHYRUM)
    {
        redde NIHIL;
    }
    vertices  = o.caespites * mores->laminae * III;
    statua    = (Statua*)piscina_allocare(piscina, magnitudo(Statua));
    si (!statua)
    {
        redde NIHIL;
    }
    memset(statua, ZEPHYRUM, magnitudo(*statua));
    statua->verticum  = vertices;
    statua->indicum   = vertices;
    statua->positiones   = (f32*)piscina_allocare(piscina,
        (memoriae_index)vertices * III * magnitudo(f32));
    statua->normales     = (f32*)piscina_allocare(piscina,
        (memoriae_index)vertices * III * magnitudo(f32));
    statua->coordinatae  = (f32*)piscina_allocare(piscina,
        (memoriae_index)vertices * II * magnitudo(f32));
    statua->indices      = (i32*)piscina_allocare(piscina,
        (memoriae_index)vertices * magnitudo(i32));
    statua->nodi         = (StatuaNodus*)piscina_allocare(piscina,
        magnitudo(StatuaNodus));
    statua->retia        = (StatuaRete*)piscina_allocare(piscina,
        magnitudo(StatuaRete));
    statua->partes       = (StatuaPars*)piscina_allocare(piscina,
        magnitudo(StatuaPars));
    statua->materiae     = (StatuaMateria*)piscina_allocare(piscina,
        magnitudo(StatuaMateria));
    statua->texturae     = (Imago*)piscina_allocare(piscina,
        magnitudo(Imago));
    si (   !statua->positiones || !statua->normales
        || !statua->coordinatae || !statua->indices || !statua->nodi
        || !statua->retia || !statua->partes || !statua->materiae
        || !statua->texturae)
    {
        redde NIHIL;
    }
    o.statua = statua;
    _percurrere(&o);

    statua->texturarum          = I;
    statua->texturae[ZEPHYRUM]  = *solum;
    statua->materiarum          = I;
    materia                     = &statua->materiae[ZEPHYRUM];
    memset(materia, ZEPHYRUM, magnitudo(*materia));
    materia->color[ZEPHYRUM]               = 1.0f;
    materia->color[I]                      = 1.0f;
    materia->color[II]                     = 1.0f;
    materia->color[III]                    = 1.0f;
    materia->limen_alpha                   = -1.0f;
    materia->textura                       = ZEPHYRUM;
    materia->repetit_s                     = VERUM;
    materia->repetit_t                     = VERUM;
    materia->bilateralis                   = VERUM;
    materia->herbosa                       = latus;
    statua->partium                        = I;
    statua->partes[ZEPHYRUM].index_primus  = ZEPHYRUM;
    statua->partes[ZEPHYRUM].indicum       = o.cursor;
    statua->partes[ZEPHYRUM].materia       = ZEPHYRUM;
    statua->retium                         = I;
    statua->retia[ZEPHYRUM].pars_prima     = ZEPHYRUM;
    statua->retia[ZEPHYRUM].partium        = I;
    statua->nodorum                        = I;
    nodus                                  = &statua->nodi[ZEPHYRUM];
    memset(nodus, ZEPHYRUM, magnitudo(*nodus));
    nodus->parens           = -I;
    nodus->rete             = ZEPHYRUM;
    nodus->rotatio.w        = 1.0f;
    nodus->scala.x          = 1.0f;
    nodus->scala.y          = 1.0f;
    nodus->scala.z          = 1.0f;
    statua->unitates_mundi  = VERUM;
    si (!statua_finire(statua, piscina))
    {
        redde NIHIL;
    }
    si (numeri)
    {
        numeri->caespites = o.caespites;
        numeri->triangula = o.cursor / III;
    }
    redde statua;
}
