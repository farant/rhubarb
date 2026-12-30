/* genitor_schistus.c - vide genitor_schistus.h */
#include "genitor_schistus.h"
#include "fixus.h"
#include "mathematica.h"
#include "polyhedrum.h"
#include "schistus.h"
#include "schistus_superficies.h"
#include "solidum.h"
#include "statua_structor.h"

#define PAR_LONGITUDO   (SCHISTUS_PARAMETRA)
#define PAR_LATITUDO    (SCHISTUS_PARAMETRA + I)
#define PAR_ALTITUDO    (SCHISTUS_PARAMETRA + II)
#define PAR_FRACTURA    (SCHISTUS_PARAMETRA + III)
#define PAR_FOLIA       (SCHISTUS_PARAMETRA + IV)
#define PAR_RELIQUIAE   (SCHISTUS_PARAMETRA + V)
#define PAR_COMMISSURAE (SCHISTUS_PARAMETRA + VI)
#define PAR_IUNCTURAE   (SCHISTUS_PARAMETRA + VII)
#define PAR_HIATUS      (SCHISTUS_PARAMETRA + VIII)
#define PAR_ROTUNDITAS  (SCHISTUS_PARAMETRA + IX)
#define PAR_CELLA       (SCHISTUS_PARAMETRA + X)
#define PROPRIA         XI

#define RIVUS_LOCI         431u
#define RIVUS_CULMINIS     433u
#define RIVUS_FINIS        439u
#define RIVUS_FOLIORUM     443u
#define RIVUS_COMMISSURAE  449u
#define RIVUS_IUNCTURAE    457u
#define RIVUS_UNDAE        461u
#define RIVUS_LATERIS      463u
#define RIVUS_VESTIS       467u

#define PLANA_TABULAE    VI
/* toni materiarum per faciem */
#define TONI             III
/* cosinus: facies magis quam hoc ad normalem versa LAMINA est */
#define PLANUM_LAMINAE   0.72f
#define FOLIA_MAXIMA     IV
/* fasciculi et tabulae numerandi: fines parametrorum pauciores dant */
#define FASCICULI_MAXIMI CCLVI
#define TABULAE_MAXIMAE  LXIV

/* folium tenuius quam tot cellae reticulum non tenet */
#define FOLIUM_CELLAE    2.2f
/* quantum tabula in vicinam et deorsum producitur, in cellis: moles
 * una fit, sine rima ubi facies communes sunt */
#define EXTENSIO_CELLAE  1.5f
/* petra infra humum: cellae */
#define INFRA_CELLAE     3.0f
/* craticula maxima: infra SOLIDUM_PUNCTA_MAXIMA, ne scopulus ingens
 * cella minima plus CC MiB laboris poscat */
#define PUNCTA_MAXIMA    1500000.0f

#define DUO_PI           6.283185307179586

#define PISCINA_LABORIS  ((memoriae_index)XVI * MXXIV * MXXIV)

hic_manens constans GenitorParametrum PARAMETRA_SCHISTI[PROPRIA] = {
    { "longitudo", "length along the strike (ft)",
        6.0f, 60.0f, 26.0f, 1.0f },
    { "latitudo", "width across the strike (ft)",
        4.0f, 40.0f, 20.0f, 1.0f },
    { "altitudo", "height of the crest (ft)",
        3.0f, 40.0f, 14.0f, 1.0f },
    { "fractura", "ragged slab ends", 0.0f, 1.0f, 0.5f, 0.05f },
    { "folia", "thin leaves split at the edges",
        0.0f, 1.0f, 0.5f, 0.05f },
    { "reliquiae", "slabs left lying on the ramp",
        0.0f, 1.0f, 0.4f, 0.05f },
    { "commissurae", "share of packet seams that stand open",
        0.0f, 1.0f, 0.5f, 0.05f },
    { "iuncturae", "share of joints that stand open",
        0.0f, 1.0f, 0.35f, 0.05f },
    { "hiatus", "depth of an open seam (ft)",
        0.0f, 3.0f, 1.0f, 0.25f },
    { "rotunditas", "weathering reach", 0.0f, 1.0f, 0.0f, 0.05f },
    { "cella", "mesh cell: 0 = 0.5 .. 3 = 0.18 units",
        0.0f, 3.0f, 2.0f, 1.0f }
};

/* quod generatio per gradus fert. SECTIO: planum per normalem et
 * ascensum; ibi u iacens est, versus ascensum (positivum = posticum),
 * y altitudo. Locus (n, t): u = t cos - n sin; y = n cos + t sin.
 *
 * Solidum in axibus PETRAE sculpitur (x ascensus, y normalis, z
 * directio): facies laminarum et iuncturae craticulam sequuntur et
 * rectae manent, quaecumque inclinatio; vertices demum in mundum
 * vertuntur */
nomen structura {
      constans f32* v;
    SchistusCampus  campus;
               i32  semen;
               s32  basis;        /* fasciculus campi in origine */
               f32  locus_basis;
               f32  longa;        /* dimidia */
               f32  lata;         /* dimidia */
               f32  alta;
               f32  gradus;
               f32  imum;         /* y infima */
               f32  fractura;
               f32  posticum;     /* quantum latus posticum recumbit */
               f32  frons;
               f32  pes;          /* u infima quam clivus attingit */
               f32  clivus;       /* 0 .. 1: regimen inclinatum */
               f32  arduum;       /* 0 .. 1: regimen arduum */
               f32  culmen_n;     /* lamina quae cristam tangit */
} Scopulus;

/* tabula una: pars fasciculi inter duas iuncturas */
nomen structura {
    s32 fasciculus;
    s32 iunctura;
    f32 n[II];
    f32 d[II];
    f32 t[II];
    b32 aperta[II];   /* latus secundum directionem liberum */
    b32 pendet;       /* finis imus supra humum */
} Tabula;

interior s32
_numerus (
    f32 valor,
    s32 infimus,
    s32 summus)
{
    s32 n = valor < 0.0f ? ZEPHYRUM : (s32)(valor + 0.5f);

    redde fixus_coge(n, infimus, summus);
}

interior f32
_minor (
    f32 a,
    f32 b)
{
    redde a < b ? a : b;
}

interior f32
_maior (
    f32 a,
    f32 b)
{
    redde a > b ? a : b;
}

/* 0 infra a, 1 supra b, lenis inter */
interior f32
_gradatio (
    f32 a,
    f32 b,
    f32 v)
{
    f32 t = _maior(0.0f, _minor(1.0f, (v - a) / (b - a)));

    redde t * t * (3.0f - 2.0f * t);
}

/* fortuitum [0, 1) ex duobus indicibus et rivo */
interior f32
_fortuna (
    constans Scopulus* s,
                  s32  a,
                  s32  b,
                  i32  rivus)
{
    redde (f32)fixus_fortuitum((i32)a, (i32)b,
        fixus_dispersio(rivus, s->semen, ZEPHYRUM))
        / (f32)FIXUS_UNUM;
}

/* locus faciei imae fasciculi, ab origine scopuli numerati */
interior f32
_locus (
    constans Scopulus* s,
                  s32  fasciculus)
{
    redde schistus_fasciculi_locus(&s->campus, s->basis + fasciculus)
        - s->locus_basis;
}

/* punctum solidi ex coordinatis petrae */
interior StereometriaVector
_punctum (
    f32 d,
    f32 t,
    f32 n)
{
    redde stereometria_vector(t, n, d);
}

/* planum per punctum datum */
interior PolyhedrumPlanum
_planum (
    StereometriaVector normalis,
    StereometriaVector punctum)
{
    PolyhedrumPlanum p;

    p.normalis   = stereometria_normalizare(normalis);
    p.distantia  = stereometria_productum(p.normalis, punctum);
    redde p;
}

/* inclinatio formam eligit (3.3) */
interior vacuum
_regimen (
    Scopulus* s)
{
    f32 sinus    = s->campus.sinus;
    f32 cosinus  = s->campus.cosinus;

    /* sinus: 0.26 = XV gradus, 0.42 = XXV, 0.77 = L, 0.88 = LXII */
    s->arduum = _gradatio(0.68f, 0.88f, sinus);
    s->clivus = _gradatio(0.22f, 0.40f, sinus) * (1.0f - s->arduum);
    /* posticum: prope rectum ubi laminae iacent; ubi stant crista
     * in medio est et latera utrimque descendunt */
    s->posticum  = 0.15f + 0.45f * s->arduum;
    s->frons     = 0.12f;
    /* clivus usque in humum descendit, etiam extra vestigium */
    s->pes = s->lata * (1.0f + s->clivus);
    s->culmen_n = s->alta * cosinus
        - (s->lata - s->posticum * s->alta) * sinus;
}

/* altitudo quam fasciculus attingere licet: culmen, minus quo
 * longius a crista abest */
interior f32
_culmen (
    constans Scopulus* s,
                  s32  fasciculus,
                  f32  n,
                  f32  d)
{
    f32 fortuna  = _fortuna(s, fasciculus, ZEPHYRUM, RIVUS_CULMINIS);
    f32 pars     = d < 0.0f ? -d / s->longa : d / s->longa;
    f32 ultra    = (n - s->culmen_n) / s->campus.fasciculus;
    f32 culmen   = s->alta;

    si (ultra > 0.05f)
    {
        /* SUPRA laminam cristae. Inclinata: reliquiae in clivo.
         * Ardua: laminae stantes, gradatim humiliores */
        f32 reliquiae = _maior(0.0f, _minor(1.0f,
            s->v[PAR_RELIQUIAE])) * (0.4f + 1.4f * fortuna)
            * (1.0f / (1.0f + 0.25f * ultra));
        f32 stantes = (1.0f / (1.0f + 0.2f * ultra))
            * (1.0f - 0.9f * s->fractura * fortuna);
        f32 plana = 1.0f - 0.2f * s->fractura * fortuna;

        culmen *= s->clivus * _minor(1.0f, reliquiae)
            + s->arduum * stantes
            + (1.0f - s->clivus - s->arduum) * plana;
    }
    alioquin
    {
        culmen *= 1.0f - 0.7f * s->arduum * s->fractura * fortuna;
    }
    /* ad fines scopulus descendit */
    pars = _minor(pars, 1.0f);
    redde culmen * (1.0f - 0.55f * pars * pars * pars);
}

/*
 * tabulae fines secundum ascensum: a pede (aut a fronte) donec
 * culmen aut posticum attingit. FALSUM: tabula tota abest
 */
interior b32
_porrigere (
    constans Scopulus* s,
               Tabula* t)
{
    f32 sinus    = s->campus.sinus;
    f32 cosinus  = s->campus.cosinus;
    f32 n        = (t->n[ZEPHYRUM] + t->n[I]) * 0.5f;
    f32 d        = (t->d[ZEPHYRUM] + t->d[I]) * 0.5f;
    f32 culmen   = _culmen(s, t->fasciculus, n, d);
    f32 imus     = -1.0e6f;
    f32 summus   = 1.0e6f;
    f32 per_u;
    f32 locus;

    /* summa facies fasciculi culmen non superet */
    si (sinus > 0.02f)
    {
        summus  = (culmen - t->n[I] * cosinus) / sinus;
        imus    = (s->imum - t->n[I] * cosinus) / sinus
            - s->gradus * 2.0f;
    }
    alioquin si (t->n[I] > culmen + s->campus.fasciculus * 0.3f)
    {
        redde FALSUM;
    }
    /* posticum: u + posticum * y <= lata */
    per_u = cosinus + s->posticum * sinus;
    summus = _minor(summus, (s->lata + n * (sinus - s->posticum
        * cosinus)) / per_u);
    /* frons: u - frons * y >= -lata. Laminae prope stantes eam non
     * secant: pes earum intra vestigium esse debet */
    t->pendet  = FALSUM;
    per_u      = cosinus - s->frons * sinus;
    si (s->arduum < 0.5f && per_u > 0.25f)
    {
        locus = (-(n > s->culmen_n ? s->lata : s->pes)
            + n * (sinus + s->frons * cosinus)) / per_u;
        si (locus > imus)
        {
            t->pendet = VERUM;
            imus = locus + s->fractura * 1.6f * _fortuna(s,
                t->fasciculus, t->iunctura, RIVUS_LATERIS);
        }
    }
    alioquin si (n * sinus > s->lata)
    {
        redde FALSUM;
    }
    summus -= s->fractura * (1.4f + 0.12f * s->alta * s->arduum)
        * _fortuna(s, t->fasciculus, t->iunctura, RIVUS_FINIS);
    t->t[ZEPHYRUM]  = imus;
    t->t[I]         = summus;
    /* mica: aut brevior quam crassa, aut tota sub humo */
    redde summus - imus > (t->n[I] - t->n[ZEPHYRUM]) * 0.8f
        && t->n[I] * cosinus + summus * sinus > s->gradus;
}

/* solidum convexum addere, capsa ex angulis suis laxatis */
interior vacuum
_solidum_addere (
    constans Scopulus* s,
              Solidum* solidum,
      constans Tabula* t,
     PolyhedrumPlanum  plana[PLANA_TABULAE])
{
    StereometriaVector imum;
    StereometriaVector summum;
                   f32 laxum = s->gradus * 3.0f + (t->d[I]
                       - t->d[ZEPHYRUM]) * 0.3f + (t->n[I]
                       - t->n[ZEPHYRUM]) * 0.3f;
                   i32 k;

    imum    = _punctum(t->d[ZEPHYRUM], t->t[ZEPHYRUM],
        t->n[ZEPHYRUM]);
    summum  = imum;
    per (k = I; k < VIII; k++)
    {
        StereometriaVector p = _punctum(t->d[k & I],
            t->t[(k >> I) & I], t->n[(k >> II) & I]);

        imum.x    = _minor(imum.x, p.x);
        imum.y    = _minor(imum.y, p.y);
        imum.z    = _minor(imum.z, p.z);
        summum.x  = _maior(summum.x, p.x);
        summum.y  = _maior(summum.y, p.y);
        summum.z  = _maior(summum.z, p.z);
    }
    imum.x    -= laxum;
    imum.y    -= laxum;
    imum.z    -= laxum;
    summum.x  += laxum;
    summum.y  += laxum;
    summum.z  += laxum;
    solidum_addere_in_capsa(solidum, plana, PLANA_TABULAE, imum,
        summum);
}

/* normalis iuncturae: directio, paulum in lamina gyrata (numquam
 * recta: murus esse videretur, 10.1.5) */
interior StereometriaVector
_normalis_iuncturae (
    constans Scopulus* s,
                  s32  fasciculus,
                  s32  iunctura)
{
    f32 obliquum = (_fortuna(s, fasciculus, iunctura, RIVUS_LATERIS
        + I) - 0.5f) * 0.5f;

    redde stereometria_normalizare(_punctum(1.0f, obliquum, 0.0f));
}

/* GRADUS I: tabula, in folia prope fines soluta */
interior vacuum
_tabulam_struere (
    constans Scopulus* s,
              Solidum* solidum,
      constans Tabula* t)
{
    f32 extensio  = s->gradus * EXTENSIO_CELLAE;
    f32 crassa    = t->n[I] - t->n[ZEPHYRUM];
    f32 soluta    = _maior(0.0f, _minor(1.0f, s->v[PAR_FOLIA]));
    s32 folia     = soluta > 0.0f ? fixus_coge((s32)(crassa
        / (s->gradus * FOLIUM_CELLAE)), I, FOLIA_MAXIMA) : I;
    s32 integrum;     /* folium quod ad finem pertinet */
    s32 clavis = t->fasciculus * LXIV + t->iunctura;
    /* cardo iuncturarum obliquarum: media altitudo scopuli */
    f32 cardo = s->alta * 0.5f * s->campus.sinus;
    f32 obliquum;
    s32 q;

    integrum = fixus_coge((s32)(_fortuna(s, clavis, XCIX,
        RIVUS_FOLIORUM) * (f32)folia), ZEPHYRUM, folia - I);
    obliquum = (_fortuna(s, clavis, ZEPHYRUM, RIVUS_FINIS + I)
        - 0.5f) * 0.9f * s->fractura;
    per (q = ZEPHYRUM; q < folia; q++)
    {
        PolyhedrumPlanum plana[PLANA_TABULAE];
                  Tabula folium = *t;
                     f32 medium;

        /* limites foliorum inaequales */
        si (q > ZEPHYRUM)
        {
            folium.n[ZEPHYRUM] = t->n[ZEPHYRUM] + crassa * ((f32)q
                + 0.5f * (_fortuna(s, clavis, q, RIVUS_FOLIORUM)
                - 0.5f)) / (f32)folia;
        }
        si (q + I < folia)
        {
            folium.n[I] = t->n[ZEPHYRUM] + crassa * ((f32)(q + I)
                + 0.5f * (_fortuna(s, clavis, q + I, RIVUS_FOLIORUM)
                - 0.5f)) / (f32)folia;
        }
        si (q != integrum)
        {
            folium.t[I] -= soluta * 1.3f * _fortuna(s, clavis,
                q + XVI, RIVUS_FOLIORUM);
            si (t->pendet)
            {
                folium.t[ZEPHYRUM] += soluta * 1.0f * _fortuna(s,
                    clavis, q + XXXII, RIVUS_FOLIORUM);
            }
            si (t->aperta[ZEPHYRUM])
            {
                folium.d[ZEPHYRUM] += soluta * 0.8f * _fortuna(s,
                    clavis, q + XL, RIVUS_FOLIORUM);
            }
            si (t->aperta[I])
            {
                folium.d[I] -= soluta * 0.8f * _fortuna(s, clavis,
                    q + XLVIII, RIVUS_FOLIORUM);
            }
        }
        si (   folium.t[I] - folium.t[ZEPHYRUM] < s->gradus * 2.0f
            || folium.d[I] - folium.d[ZEPHYRUM] < s->gradus * 2.0f)
        {
            perge;
        }
        /* deorsum et in tabulas vicinas producitur */
        folium.n[ZEPHYRUM]  -= extensio;
        folium.d[ZEPHYRUM]  -= t->aperta[ZEPHYRUM] ? 0.0f : extensio;
        folium.d[I]         += t->aperta[I] ? 0.0f : extensio;
        medium              = (folium.d[ZEPHYRUM] + folium.d[I]) * 0.5f;

        plana[ZEPHYRUM] = _planum(_punctum(0.0f, 0.0f, -1.0f),
            _punctum(0.0f, 0.0f,
            folium.n[ZEPHYRUM]));
        plana[I] = _planum(_punctum(0.0f, 0.0f, 1.0f), _punctum(0.0f,
            0.0f, folium.n[I]));
        plana[II] = _planum(stereometria_scalare(_normalis_iuncturae(
            s, t->fasciculus, t->iunctura), -1.0f),
            _punctum(folium.d[ZEPHYRUM], cardo, 0.0f));
        plana[III] = _planum(_normalis_iuncturae(s, t->fasciculus,
            t->iunctura + I), _punctum(folium.d[I], cardo, 0.0f));
        plana[IV] = _planum(_punctum(0.0f, -1.0f, 0.0f),
            _punctum(0.0f, folium.t[ZEPHYRUM], 0.0f));
        /* finis fractus: obliquus in lamina */
        plana[V] = _planum(_punctum(obliquum, 1.0f, 0.0f),
            _punctum(medium, folium.t[I], 0.0f));
        _solidum_addere(s, solidum, &folium, plana);
    }
}

/* fasciculus unus in tabulas sectus; Redde: tabulae structae */
interior s32
_fasciculum_struere (
    constans Scopulus* s,
              Solidum* solidum,
                  s32  fasciculus)
{
       s32 campi = s->basis + fasciculus;
       f32 longa = s->longa * (1.0f - 0.35f * s->fractura * _fortuna(s,
           fasciculus, I, RIVUS_CULMINIS));
    Tabula tabulae[TABULAE_MAXIMAE];
       b32 adsunt[TABULAE_MAXIMAE];
       s32 prima;
       s32 k;
       s32 structae = ZEPHYRUM;

    /* index primus cuius iunctura ante finem est */
    prima = -(s32)(longa / s->campus.spatium) - III;
    per (k = ZEPHYRUM; k < TABULAE_MAXIMAE; k++)
    {
        Tabula* t = &tabulae[k];
           f32  medium;

        t->fasciculus   = fasciculus;
        t->iunctura     = prima + k;
        t->n[ZEPHYRUM]  = _locus(s, fasciculus);
        t->n[I]         = _locus(s, fasciculus + I);
        t->d[ZEPHYRUM] = schistus_iuncturae_locus(&s->campus, campi,
            prima + k);
        t->d[I] = schistus_iuncturae_locus(&s->campus, campi,
            prima + k + I);
        medium = (t->d[ZEPHYRUM] + t->d[I]) * 0.5f;
        /* tabula cuius medium intra est; et quae originem tegit
         * semper, ne fasciculus latis iuncturis totus pereat */
        adsunt[k] = ((medium > -longa && medium < longa)
            || (t->d[ZEPHYRUM] <= 0.0f && t->d[I] > 0.0f));
        /* tabula nimis longa ad finem scopuli secatur */
        t->d[ZEPHYRUM]  = _maior(t->d[ZEPHYRUM], -longa);
        t->d[I]         = _minor(t->d[I], longa);
        adsunt[k]       = adsunt[k] && _porrigere(s, t);
    }
    per (k = ZEPHYRUM; k < TABULAE_MAXIMAE; k++)
    {
        si (!adsunt[k])
        {
            perge;
        }
        tabulae[k].aperta[ZEPHYRUM] = k == ZEPHYRUM || !adsunt[k - I];
        tabulae[k].aperta[I] = k + I >= TABULAE_MAXIMAE
            || !adsunt[k + I];
        _tabulam_struere(s, solidum, &tabulae[k]);
        structae++;
    }
    redde structae;
}

/* GRADUS II: commissurae apertae, sub fasciculo superiore cavatae.
 * Una linea per totum scopulum currit (10.1.3) */
interior vacuum
_commissuras_aperire (
     constans Scopulus* s,
               Solidum* solidum,
      constans Solidum* corpus,
                   s32  primus,
                   s32  ultimus)
{
    f32 profundum = schistus_unitates(_maior(0.0f, _minor(3.0f,
        s->v[PAR_HIATUS])));
    f32 latitudo = _maior(s->gradus * 1.6f, 0.34f);
    s32 k;

    si (!(profundum > 0.0f))
    {
        redde;
    }
    per (k = primus; k <= ultimus; k++)
    {
        si (!(_fortuna(s, k, ZEPHYRUM, RIVUS_COMMISSURAE)
            < s->v[PAR_COMMISSURAE]))
        {
            perge;
        }
        /* supra faciem communem: dorsum fasciculi inferioris (clivus)
         * integrum manet */
        solidum_sulcare(solidum, corpus, _punctum(0.0f, 0.0f, 1.0f),
            _locus(s, k) + latitudo * 0.5f + s->gradus * 0.5f,
            latitudo, profundum, 0.5f, 5.0f, fixus_dispersio((i32)k,
            RIVUS_COMMISSURAE, s->semen));
    }
}

/* GRADUS III: iuncturae apertae, quaeque intra fasciculum suum */
interior vacuum
_iuncturas_aperire (
    constans Scopulus* s,
              Solidum* solidum,
                  s32  primus,
                  s32  ultimus)
{
    f32 profundum = schistus_unitates(_maior(0.0f, _minor(3.0f,
        s->v[PAR_HIATUS]))) * 0.6f;
    f32 latitudo  = _maior(s->gradus * 1.5f, 0.25f);
    f32 cardo     = s->alta * 0.5f * s->campus.sinus;
    s32 k;
    s32 i;

    si (!(profundum > 0.0f))
    {
        redde;
    }
    per (k = primus; k <= ultimus; k++)
    {
        s32 prima = -(s32)(s->longa / s->campus.spatium) - III;

        per (i = ZEPHYRUM; i < TABULAE_MAXIMAE; i++)
        {
              PolyhedrumPlanum plana[IV];
            StereometriaVector normalis;
                           f32 d = schistus_iuncturae_locus(
                               &s->campus, s->basis + k, prima + i);

            si (d > s->longa)
            {
                frange;
            }
            si (   d < -s->longa || !(_fortuna(s, k, prima + i,
                    RIVUS_IUNCTURAE) < s->v[PAR_IUNCTURAE]))
            {
                perge;
            }
            normalis = _normalis_iuncturae(s, k, prima + i);
            plana[ZEPHYRUM] = _planum(normalis, _punctum(d
                + latitudo * 0.5f, cardo, 0.0f));
            plana[I] = _planum(stereometria_scalare(normalis, -1.0f),
                _punctum(d - latitudo * 0.5f, cardo, 0.0f));
            plana[II] = _planum(_punctum(0.0f, 0.0f, 1.0f), _punctum(
                0.0f, 0.0f, _locus(s, k + I) + s->gradus));
            plana[III] = _planum(_punctum(0.0f, 0.0f, -1.0f), _punctum(
                0.0f, 0.0f, _locus(s, k)));
            solidum_demere(solidum, plana, IV, stereometria_vector(
                0.0f, 0.0f, 0.0f), 0.0f, profundum);
        }
    }
}

/* GRADUS V: undae lenes, et punctum solidi in mundum versum. Vertex
 * secundum normalem laminarum movetur, omnes fasciculi simul:
 * commissurae parallelae manent */
interior StereometriaVector
_in_mundum (
      constans Scopulus* s,
     StereometriaVector  p)
{
    f32 alta = _maior(0.0f, s->v[SCHISTUS_UNDA_ALTA])
        / (12.0f * SCHISTUS_PEDES_PER_UNITATEM);
    f64 longa = (f64)schistus_unitates(_maior(0.5f,
        s->v[SCHISTUS_UNDA_LONGA]));
    f64 d = (f64)p.z;
    f64 t = (f64)p.x;
    f64 phasis = DUO_PI * (f64)_fortuna(s, ZEPHYRUM, ZEPHYRUM,
        RIVUS_UNDAE);
    f64 altera = DUO_PI * (f64)_fortuna(s, I, ZEPHYRUM, RIVUS_UNDAE);
    f64 unda;

    /* unda princeps secundum ascensum, altera longior secundum
     * directionem; summa in [-1, 1] */
    unda = 0.6 * mathematica_sinus(DUO_PI * t / longa + phasis
            + 0.8 * mathematica_sinus(DUO_PI * d / (longa * 2.3)))
        + 0.4 * mathematica_sinus(DUO_PI * d / (longa * 1.7)
            + altera);
    redde stereometria_addere(
        stereometria_scalare(s->campus.directio, p.z),
        stereometria_addere(
            stereometria_scalare(s->campus.ascensus, p.x),
            stereometria_scalare(s->campus.normalis, p.y + alta
                * (f32)unda)));
}

/* craticula scopulum totum tenens; cella crescit donec capitur */
interior Solidum*
_craticulam_creare (
    Scopulus* s,
     Piscina* labor)
{
    hic_manens constans f32 GRADUS[IV]  = { 0.5f, 0.35f, 0.25f, 0.18f };
                        f32 sinus       =
                            s->campus.sinus;
                        f32 cosinus     =
                            s->campus.cosinus;
                        s32 conatus;

    s->gradus = GRADUS[_numerus(s->v[PAR_CELLA], ZEPHYRUM, III)];
    per (conatus = ZEPHYRUM; conatus < XVI; conatus++)
    {
        /* sectio: capsa (u, y) in axes petrae versa */
        f32 margo = 0.5f + II * s->gradus;
        f32 t_imum;
        f32 n_imum;
        f32 lata;
        f32 alta;
        f32 longa;

        s->imum  = -INFRA_CELLAE * s->gradus;
        t_imum   = -s->pes * cosinus + s->imum * sinus - margo;
        n_imum   = -s->lata * sinus + s->imum * cosinus - margo;
        lata     = (s->lata * cosinus + s->alta * sinus + margo
            - t_imum) / s->gradus + 2.0f;
        alta     = (s->pes * sinus + s->alta * cosinus + margo
            - n_imum) / s->gradus + 2.0f;
        longa    = 2.0f * (s->longa + margo) / s->gradus + 2.0f;
        si (lata * alta * longa < PUNCTA_MAXIMA)
        {
            redde solidum_creare(labor, (s32)lata, (s32)alta,
                (s32)longa, s->gradus, _punctum(-s->longa - margo,
                t_imum, n_imum));
        }
        s->gradus *= 1.15f;
    }
    redde NIHIL;
}

/* materiae scopuli: TONI per faciem. Fasciculus et tabula tonum
 * suum habent (2.1.2), textura eadem */
nomen structura {
    s32 indices[SCHISTUS_FACIERUM][TONI];
    s32 primus;       /* fasciculus primus et ultimus loci noti */
    s32 ultimus;
    f32 loci[FASCICULI_MAXIMI + III];
} Vestis;

interior b32
_vestire (
      constans Scopulus* s,
         StatuaStructor* structor,
                Piscina* labor,
                    s32  primus,
                    s32  ultimus,
                 Vestis* vestis)
{
    hic_manens constans f32 GRADUS_TONI[TONI] = { 255.0f, 238.0f,
        220.0f };
    SchistusSuperficiesPetitio petitio;
                           i32 facies;
                           s32 k;

    petitio.valores  = s->v;
    petitio.semen    = s->semen;
    petitio.latus    = SCHISTUS_SUPERFICIES_LATUS;
    per (facies = ZEPHYRUM; facies < SCHISTUS_FACIERUM; facies++)
    {
        TexturaGenita tabulae;
                  s32 materia;

        petitio.facies = facies;
        si (!schistus_superficies_generare(&petitio, labor, &tabulae))
        {
            redde FALSUM;
        }
        materia = statua_structor_materia_texturae(structor,
            &tabulae.color);
        si (   materia < ZEPHYRUM
            || !statua_structor_tabulam_normalium(structor, materia,
                &tabulae.normales, 1.0f)
            || !statua_structor_tabulam_physicam(structor, materia,
                &tabulae.physica, 1.0f))
        {
            redde FALSUM;
        }
        vestis->indices[facies][ZEPHYRUM] = materia;
        per (k = I; k < TONI; k++)
        {
            vestis->indices[facies][k]
                = statua_structor_materia_similis(structor, materia,
                    GRADUS_TONI[k], GRADUS_TONI[k], GRADUS_TONI[k]);
            si (vestis->indices[facies][k] < ZEPHYRUM)
            {
                redde FALSUM;
            }
        }
    }
    vestis->primus   = primus;
    vestis->ultimus  = ultimus;
    per (k = primus; k <= ultimus + I; k++)
    {
        vestis->loci[k - primus] = _locus(s, k);
    }
    redde VERUM;
}

/*
 * triangulum (in axibus petrae: x ascensus, y normalis, z directio)
 * materiam et coordinatas accipit; redde materiam.
 *
 * Planum laminae: s directio, t ascensus. Margo fractus: s secundum
 * faciem, t NORMALIS: striae ergo laminas sequuntur, quaecumque
 * inclinatio est, et cum unda flectuntur. Quaeque tabula t suum movet:
 * striae in iuncturis franguntur (10.2.4).
 */
interior s32
_triangulum_vestire (
              constans Scopulus* s,
                constans Vestis* vestis,
    constans StereometriaVector* p,
                            f32  coordinatae[VI])
{
    f32 tegula  = SCHISTUS_SUPERFICIES_TEGULA
        / (12.0f * SCHISTUS_PEDES_PER_UNITATEM);
    f32 cardo   = s->alta * 0.5f * s->campus.sinus;
    StereometriaVector n = stereometria_normalizare(
        stereometria_crux(stereometria_subtrahere(p[I], p[ZEPHYRUM]),
            stereometria_subtrahere(p[II], p[ZEPHYRUM])));
    /* medium, paulum in petram motum: tabula CUIUS facies est */
    StereometriaVector m = stereometria_subtrahere(
        stereometria_scalare(stereometria_addere(p[ZEPHYRUM],
            stereometria_addere(p[I], p[II])), 1.0f / 3.0f),
        stereometria_scalare(n, s->gradus * 0.6f));
    s32 fasciculus  = vestis->primus;
    s32 iunctura;
    s32 clavis;
    s32 tonus;
    i32 facies = n.y > PLANUM_LAMINAE || n.y < -PLANUM_LAMINAE
        ? SCHISTUS_FACIES_LAMINA : SCHISTUS_FACIES_FRACTURA;
    b32 lateralis = n.x * n.x < n.z * n.z;
    f32 motus_s;
    f32 motus_t;
    i32 k;

    dum (fasciculus < vestis->ultimus && vestis->loci[fasciculus + I
        - vestis->primus] <= m.y)
    {
        fasciculus++;
    }
    iunctura = -(s32)(s->longa / s->campus.spatium) - III;
    per (k = ZEPHYRUM; k < TABULAE_MAXIMAE; k++)
    {
        StereometriaVector normalis = _normalis_iuncturae(s,
            fasciculus, iunctura + I);
        f32 d = schistus_iuncturae_locus(&s->campus,
            s->basis + fasciculus, iunctura + I);

        si (normalis.z * (m.z - d) + normalis.x * (m.x - cardo)
            < 0.0f)
        {
            frange;
        }
        iunctura++;
    }
    clavis   = fasciculus * LXIV + iunctura;
    motus_s  = _fortuna(s, clavis, ZEPHYRUM, RIVUS_VESTIS);
    motus_t  = _fortuna(s, clavis, I, RIVUS_VESTIS);
    tonus = fixus_coge((s32)(_fortuna(s, clavis, II, RIVUS_VESTIS)
        * (f32)TONI), ZEPHYRUM, TONI - I);
    per (k = ZEPHYRUM; k < III; k++)
    {
        si (facies == SCHISTUS_FACIES_LAMINA)
        {
            coordinatae[k * II]      = p[k].z / tegula + motus_s;
            coordinatae[k * II + I]  = p[k].x / tegula + motus_t;
        }
        alioquin
        {
            coordinatae[k * II] = (lateralis ? p[k].x : p[k].z)
                / tegula + motus_s;
            coordinatae[k * II + I] = p[k].y / tegula + motus_t;
        }
    }
    redde vestis->indices[facies][tonus];
}

interior Statua*
_gignere (
    constans GenitorPetitio* petitio,
                    Piscina* piscina)
{
           constans f32* v         = petitio->valores;
         StatuaStructor* structor  = statua_structor_creare(piscina);
                Piscina* labor;
                Solidum* solidum;
     StereometriaVector* anguli;
               Scopulus  s;
                    f32  fines[II];
                 Vestis  vestis;
                    f32  coordinatae[VI];
                    f32  rotunditas;
                    s32  materia;
                    s32  primus;
                    s32  ultimus;
                    s32  k;
                    i32  triangula;
                    i32  i;

    si (!structor || !schistus_campum_parare(v, &s.campus))
    {
        redde NIHIL;
    }
    s.v         = v;
    s.semen     = petitio->semen;
    s.longa     = schistus_unitates(v[PAR_LONGITUDO]) * 0.5f;
    s.lata      = schistus_unitates(v[PAR_LATITUDO]) * 0.5f;
    s.alta      = schistus_unitates(v[PAR_ALTITUDO]);
    s.fractura  = _maior(0.0f, _minor(1.0f, v[PAR_FRACTURA]));
    s.basis = (s32)(fixus_dispersio(s.semen, I, RIVUS_LOCI) & 1023u)
        - DXII;
    s.locus_basis  = schistus_fasciculi_locus(&s.campus, s.basis);
    _regimen(&s);
    labor = piscina_generare_dynamicum("genitor_schistus",
        PISCINA_LABORIS);
    si (!labor)
    {
        redde NIHIL;
    }
    solidum = _craticulam_creare(&s, labor);
    si (!solidum)
    {
        piscina_destruere(labor);
        redde NIHIL;
    }
    /* fasciculi qui scopulum tangere possunt: ab angulo postico imo
     * ad angulum anticum summum */
    fines[ZEPHYRUM] = -s.lata * s.campus.sinus
        + s.imum * s.campus.cosinus;
    fines[I]  = s.pes * s.campus.sinus + s.alta * s.campus.cosinus;
    primus    = -I - (s32)(-fines[ZEPHYRUM] / s.campus.fasciculus);
    ultimus   = (s32)(fines[I] / s.campus.fasciculus) + I;
    si (ultimus - primus > FASCICULI_MAXIMI)
    {
        ultimus = primus + FASCICULI_MAXIMI;
    }
    per (k = primus; k <= ultimus; k++)
    {
        (vacuum)_fasciculum_struere(&s, solidum, k);
    }
    /* rimae a superficie corporis integri mensurantur */
    _commissuras_aperire(&s, solidum, solidum_duplicare(solidum,
        labor), primus, ultimus);
    _iuncturas_aperire(&s, solidum, primus, ultimus);
    rotunditas = _maior(0.0f, _minor(1.0f, v[PAR_ROTUNDITAS]));
    si (!solidum_atterere(solidum, rotunditas, rotunditas * 1.5f))
    {
        piscina_destruere(labor);
        redde NIHIL;
    }
    (vacuum)solidum_purgare_ad_planum(solidum, stereometria_vector(
        s.campus.sinus, s.campus.cosinus, 0.0f), 0.0f);
    si (   !solidum_reticulum_acutum(solidum, labor, 1.0f, &anguli,
               &triangula)
        || triangula < I)
    {
        piscina_destruere(labor);
        redde NIHIL;
    }
    si (!_vestire(&s, structor, labor, primus, ultimus, &vestis))
    {
        piscina_destruere(labor);
        redde NIHIL;
    }
    per (i = ZEPHYRUM; i < triangula; i++)
    {
        StereometriaVector a = _in_mundum(&s, anguli[i * III]);
        StereometriaVector b = _in_mundum(&s, anguli[i * III + I]);
        StereometriaVector c = _in_mundum(&s, anguli[i * III + II]);
        StereometriaVector n;

        /* alte sub humo nihil videtur */
        si (a.y < s.imum && b.y < s.imum && c.y < s.imum)
        {
            perge;
        }
        materia = _triangulum_vestire(&s, &vestis, &anguli[i * III],
            coordinatae);
        n = stereometria_normalizare(stereometria_crux(
            stereometria_subtrahere(b, a), stereometria_subtrahere(c,
            a)));
        statua_structor_triangulum(structor, materia, a, b, c,
            stereometria_subtrahere(a, n), coordinatae);
    }
    piscina_destruere(labor);
    redde statua_structor_triangula(structor) > ZEPHYRUM
        ? statua_structor_finire(structor) : NIHIL;
}

constans Genitor*
genitor_schistus (vacuum)
{
    hic_manens constans Genitor SCHISTUS = {
        "schistus", "schist outcrop (tilted sheets)",
        PARAMETRA_SCHISTI, PROPRIA, _gignere, &SCHISTUS_FAMILIA,
        "6.2 outcrop", VERUM
    };

    redde &SCHISTUS;
}
