/* genitor_rupes_schisti.c - vide genitor_rupes_schisti.h */
#include "genitor_rupes_schisti.h"
#include "fixus.h"
#include "mathematica.h"
#include "polyhedrum.h"
#include "schistus.h"
#include "schistus_petra.h"
#include "schistus_ruina.h"
#include "solidum.h"
#include "statua_structor.h"
#include <string.h>

#define PAR_NUTUS       (SCHISTUS_PARAMETRA)
#define PAR_LONGITUDO   (SCHISTUS_PARAMETRA + I)
#define PAR_ALTITUDO    (SCHISTUS_PARAMETRA + II)
#define PAR_CRASSITUDO  (SCHISTUS_PARAMETRA + III)
#define PAR_CLIVUS      (SCHISTUS_PARAMETRA + IV)
#define PAR_FRACTURA    (SCHISTUS_PARAMETRA + V)
#define PAR_SINUS       (SCHISTUS_PARAMETRA + VI)
#define PAR_FOLIA       (SCHISTUS_PARAMETRA + VII)
#define PAR_COMMISSURAE (SCHISTUS_PARAMETRA + VIII)
#define PAR_RUINA       (SCHISTUS_PARAMETRA + IX)
#define PAR_TABULA      (SCHISTUS_PARAMETRA + X)
#define PAR_VESTIS      (SCHISTUS_PARAMETRA + XI)
#define PAR_CELLA       (SCHISTUS_PARAMETRA + XII)
#define PROPRIA         XIII

#define RIVUS_TRANSVERSA   503u
#define RIVUS_CASUS        509u
#define RIVUS_FOLIORUM     521u
#define RIVUS_HIATUS       523u
#define RIVUS_SINUS        541u
#define RIVUS_CULMINIS     547u

#define GRADUS_IN_RADIANTES  0.01745329252
#define DUO_PI               6.283185307179586

#define PLANA_TABULAE    VI
#define FOLIA_MAXIMA     III
#define FOLIUM_CELLAE    2.2f
#define EXTENSIO_CELLAE  1.5f
#define INFRA_CELLAE     3.0f
#define FASCICULI_MAXIMI 200
#define ORDINES_MAXIMI   LXIV
/* iuncturae transversae crebriores quam ceterae: gradus modici */
#define TRANSVERSA_PARS  0.65f
#define PUNCTA_MAXIMA    1500000.0f
#define PISCINA_LABORIS  ((memoriae_index)XVI * MXXIV * MXXIV)

hic_manens constans GenitorParametrum PARAMETRA_RUPIS[PROPRIA] = {
    { "nutus", "lean: 0 out .. 180 into hill",
        0.0f, 180.0f, 180.0f, 15.0f },
    { "longitudo", "length of the cliff (ft)",
        20.0f, 120.0f, 64.0f, 4.0f },
    { "altitudo", "height of the cliff (ft)",
        10.0f, 60.0f, 34.0f, 2.0f },
    { "crassitudo", "depth at the top (ft)",
        4.0f, 30.0f, 10.0f, 1.0f },
    { "clivus", "steepness of face (deg)",
        50.0f, 90.0f, 80.0f, 2.0f },
    { "fractura", "ragged: blocks fallen out",
        0.0f, 1.0f, 0.5f, 0.05f },
    { "sinus", "bays and buttresses", 0.0f, 1.0f, 0.4f, 0.05f },
    { "folia", "thin leaves split at the edges",
        0.0f, 1.0f, 0.5f, 0.05f },
    { "commissurae", "share of seams standing open",
        0.0f, 1.0f, 0.4f, 0.05f },
    { "ruina", "slab pile at the foot", 0.0f, 1.0f, 0.5f, 0.05f },
    { "tabula", "largest fallen slab (ft)",
        2.0f, 12.0f, 7.0f, 0.5f },
    { "vestis", "surface: 0 = plain gray", 0.0f, 1.0f, 0.0f, 1.0f },
    { "cella", "mesh cell: 0 = 0.5 .. 3 = 0.18 units",
        0.0f, 3.0f, 2.0f, 1.0f }
};

/* corpus rupis: 'foras' a crista ad humum, 'secundum' per murum */
nomen structura {
          constans f32* v;
                   f32  familia[SCHISTUS_PARAMETRA];
         SchistusPetra  petra;
    StereometriaVector  foras;
    StereometriaVector  secundum;
                   f32  longa;      /* dimidia */
                   f32  alta;
                   f32  crassa;
                   f32  cursus;     /* foras per unitatem descensus */
                   f32  medium;     /* origo a crista, foras */
                   f32  fractura;
                   f32  flexus;     /* altitudo sinuum */
                   f32  transversa; /* spatium iuncturarum */
                   s32  primus;     /* fasciculi, iuncturae, ordines */
                   s32  ultimus;
                   s32  iunctura;
                   s32  iuncturae;
                   s32  ordo;
                   s32  ordines;
                    i8* adsunt;
} Rupes;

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

interior f32
_gradatio (
    f32 a,
    f32 b,
    f32 v)
{
    f32 t = _maior(0.0f, _minor(1.0f, (v - a) / (b - a)));

    redde t * t * (3.0f - 2.0f * t);
}

/* index integer infra v */
interior s32
_pavimentum (
    f32 v)
{
    s32 n = (s32)v;

    redde (f32)n > v ? n - I : n;
}

/* punctum mundi in axes petrae (sine undis) */
interior StereometriaVector
_in_petram (
        constans Rupes* r,
    StereometriaVector  p)
{
    redde stereometria_vector(
        stereometria_productum(p, r->petra.campus.ascensus),
        stereometria_productum(p, r->petra.campus.normalis),
        stereometria_productum(p, r->petra.campus.directio));
}

interior StereometriaVector
_in_mundum (
        constans Rupes* r,
    StereometriaVector  p)
{
    redde stereometria_addere(
        stereometria_scalare(r->petra.campus.ascensus, p.x),
        stereometria_addere(
            stereometria_scalare(r->petra.campus.normalis, p.y),
            stereometria_scalare(r->petra.campus.directio, p.z)));
}

/* locus iuncturae transversae secundum ascensum */
interior f32
_transversa (
    constans Rupes* r,
               s32  fasciculus,
               s32  index)
{
    redde ((f32)index + schistus_petrae_fortuna(&r->petra, fasciculus,
        -I, RIVUS_TRANSVERSA) + 0.6f * (schistus_petrae_fortuna(
            &r->petra, fasciculus, index, RIVUS_TRANSVERSA) - 0.5f))
        * r->transversa;
}

/*
 * quantum punctum mundi EXTRA corpus rupis sit (negativum: intus).
 * Frons recta aut clivus; sinus et columnae lente per murum
 */
interior f32
_extra (
        constans Rupes* r,
    StereometriaVector  p)
{
    f32 l     = stereometria_productum(p, r->secundum);
    f32 w     = stereometria_productum(p, r->foras) + r->medium;
    f32 pars  = l < 0.0f ? -l / r->longa : l / r->longa;
    f64 phasis = DUO_PI * (f64)schistus_petrae_fortuna(&r->petra,
        ZEPHYRUM, ZEPHYRUM, RIVUS_SINUS);
    f32 alta;
    f32 frons;

    /* culmen: ad fines et passim humilius */
    alta = r->alta * (1.0f - 0.3f * _gradatio(0.6f, 1.0f, pars))
        - r->alta * 0.06f * (1.0f + (f32)mathematica_sinus(
            (f64)l * 0.31 + phasis * 1.7)) * r->fractura;
    frons = (r->alta - p.y) * r->cursus + r->flexus
        * (f32)(0.6 * mathematica_sinus((f64)l * 0.42 + phasis)
            + 0.4 * mathematica_sinus((f64)l * 0.97 + phasis * 2.3))
        - r->alta * 0.12f * _gradatio(0.75f, 1.0f, pars);
    /* distantia vera a fronte inclinata */
    frons = (w - frons) / (1.0f + 0.5f * r->cursus * r->cursus
        / (1.0f + 0.5f * r->cursus));
    redde _maior(_maior(frons, p.y - alta), _maior(-r->crassa - w,
        (pars - 1.0f) * r->longa));
}

interior i32
_clavis (
    constans Rupes* r,
               s32  fasciculus,
               s32  iunctura,
               s32  ordo)
{
    redde (i32)(((fasciculus - r->primus) * r->iuncturae + iunctura
        - r->iunctura) * r->ordines + ordo - r->ordo);
}

interior b32
_adest (
    constans Rupes* r,
               s32  fasciculus,
               s32  iunctura,
               s32  ordo)
{
    si (   fasciculus < r->primus || fasciculus > r->ultimus
        || iunctura < r->iunctura
        || iunctura >= r->iunctura + r->iuncturae
        || ordo < r->ordo || ordo >= r->ordo + r->ordines)
    {
        redde FALSUM;
    }
    redde r->adsunt[_clavis(r, fasciculus, iunctura, ordo)]
        != ZEPHYRUM;
}

/* fines tabulae in axibus petrae: n, d, t */
interior vacuum
_fines (
    constans Rupes* r,
               s32  fasciculus,
               s32  iunctura,
               s32  ordo,
               f32  n[II],
               f32  d[II],
               f32  t[II])
{
    s32 campi = r->petra.basis + fasciculus;
    s32 k;

    per (k = ZEPHYRUM; k < II; k++)
    {
        n[k] = schistus_petrae_locus(&r->petra, fasciculus + k);
        d[k] = schistus_iuncturae_locus(&r->petra.campus, campi,
            iunctura + k);
        t[k] = _transversa(r, fasciculus, ordo + k);
    }
}

/* quae tabulae manent */
interior vacuum
_tabulas_eligere (
    Rupes* r)
{
    s32 f;
    s32 i;
    s32 o;

    per (f = r->primus; f <= r->ultimus; f++)
    {
        per (i = r->iunctura; i < r->iunctura + r->iuncturae; i++)
        {
            per (o = r->ordo; o < r->ordo + r->ordines; o++)
            {
                f32 n[II];
                f32 d[II];
                f32 t[II];
                f32 fortuna = schistus_petrae_fortuna(&r->petra,
                    f * CCLVI + i, o, RIVUS_CASUS);

                _fines(r, f, i, o, n, d, t);
                r->adsunt[_clavis(r, f, i, o)] = _extra(r, _in_mundum(
                    r, stereometria_vector((t[ZEPHYRUM] + t[I]) * 0.5f,
                        (n[ZEPHYRUM] + n[I]) * 0.5f,
                        (d[ZEPHYRUM] + d[I]) * 0.5f)))
                    + r->fractura * (fortuna * 2.6f - 1.3f) < 0.0f
                    ? I : ZEPHYRUM;
            }
        }
    }
}

/* foramina claudere: tabula inter duo paria vicinarum oppositarum
 * excidere non potest; rima caeca manet, fenestra per murum numquam */
interior vacuum
_foramina_claudere (
    Rupes* r)
{
    s32 cursus;
    s32 f;
    s32 i;
    s32 o;

    per (cursus = ZEPHYRUM; cursus < II; cursus++)
    {
        per (f = r->primus; f <= r->ultimus; f++)
        {
            per (i = r->iunctura; i < r->iunctura + r->iuncturae; i++)
            {
                per (o = r->ordo; o < r->ordo + r->ordines; o++)
                {
                    s32 paria = ZEPHYRUM;

                    si (_adest(r, f, i, o))
                    {
                        perge;
                    }
                    paria += _adest(r, f - I, i, o)
                        && _adest(r, f + I, i, o) ? I : ZEPHYRUM;
                    paria += _adest(r, f, i - I, o)
                        && _adest(r, f, i + I, o) ? I : ZEPHYRUM;
                    paria += _adest(r, f, i, o - I)
                        && _adest(r, f, i, o + I) ? I : ZEPHYRUM;
                    si (paria >= II)
                    {
                        r->adsunt[_clavis(r, f, i, o)] = I;
                    }
                }
            }
        }
    }
}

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

/* tabula una; ubi latus liberum est in folia solvitur */
interior vacuum
_tabulam_struere (
    constans Rupes* r,
           Solidum* solidum,
               s32  fasciculus,
               s32  iunctura,
               s32  ordo)
{
    f32 gradus    = r->petra.gradus;
    f32 extensio  = gradus * EXTENSIO_CELLAE;
    f32 n[II];
    f32 d[II];
    f32 t[II];
    f32 obliquum;
    f32 soluta = _maior(0.0f, _minor(1.0f, r->v[PAR_FOLIA]));
    s32 clavis = fasciculus * CCLVI + iunctura;
    s32 folia;
    s32 integrum;
    s32 q;
    b32 libera[IV];

    _fines(r, fasciculus, iunctura, ordo, n, d, t);
    libera[ZEPHYRUM]  = !_adest(r, fasciculus, iunctura, ordo - I);
    libera[I]         = !_adest(r, fasciculus, iunctura, ordo + I);
    libera[II]        = !_adest(r, fasciculus, iunctura - I, ordo);
    libera[III]       = !_adest(r, fasciculus, iunctura + I, ordo);
    folia = soluta > 0.0f && (libera[ZEPHYRUM] || libera[I]
        || libera[II] || libera[III]) ? fixus_coge((s32)((n[I]
            - n[ZEPHYRUM]) / (gradus * FOLIUM_CELLAE)), I,
            FOLIA_MAXIMA) : I;
    integrum = fixus_coge((s32)(schistus_petrae_fortuna(&r->petra,
        clavis, ordo, RIVUS_FOLIORUM) * (f32)folia), ZEPHYRUM,
        folia - I);
    obliquum = (schistus_petrae_fortuna(&r->petra, clavis, ordo,
        RIVUS_FOLIORUM + I) - 0.5f) * 0.7f * r->fractura;
    per (q = ZEPHYRUM; q < folia; q++)
    {
          PolyhedrumPlanum plana[PLANA_TABULAE];
        StereometriaVector imum;
        StereometriaVector summum;
        StereometriaVector medium;
                       f32 recessus[IV];
                       f32 fn[II];
                       f32 laxum;
                       s32 k;

        per (k = ZEPHYRUM; k < IV; k++)
        {
            recessus[k] = !libera[k] ? -extensio : q == integrum
                ? 0.0f : soluta * 0.9f * schistus_petrae_fortuna(
                    &r->petra, clavis, ordo * XVI + q * IV + k,
                    RIVUS_FOLIORUM + II);
        }
        per (k = ZEPHYRUM; k < II; k++)
        {
            fn[k] = n[ZEPHYRUM] + (n[I] - n[ZEPHYRUM])
                * (f32)(q + k) / (f32)folia;
        }
        /* deorsum producitur: moles una fit */
        fn[ZEPHYRUM] -= extensio;
        medium = stereometria_vector((t[ZEPHYRUM] + t[I]) * 0.5f,
            0.0f, (d[ZEPHYRUM] + d[I]) * 0.5f);
        plana[ZEPHYRUM] = _planum(stereometria_vector(0.0f, -1.0f,
            0.0f), stereometria_vector(0.0f, fn[ZEPHYRUM], 0.0f));
        plana[I] = _planum(stereometria_vector(0.0f, 1.0f, 0.0f),
            stereometria_vector(0.0f, fn[I], 0.0f));
        plana[II] = _planum(stereometria_vector(-1.0f, 0.0f,
            libera[ZEPHYRUM] ? obliquum : 0.0f), stereometria_vector(
            t[ZEPHYRUM] + recessus[ZEPHYRUM], 0.0f, medium.z));
        plana[III] = _planum(stereometria_vector(1.0f, 0.0f,
            libera[I] ? obliquum : 0.0f), stereometria_vector(
            t[I] - recessus[I], 0.0f, medium.z));
        plana[IV] = _planum(stereometria_vector(
            libera[II] ? -obliquum * 0.6f : 0.0f, 0.0f, -1.0f),
            stereometria_vector(medium.x, 0.0f, d[ZEPHYRUM]
                + recessus[II]));
        plana[V] = _planum(stereometria_vector(
            libera[III] ? obliquum * 0.6f : 0.0f, 0.0f, 1.0f),
            stereometria_vector(medium.x, 0.0f, d[I]
                - recessus[III]));
        laxum = gradus * 3.0f + extensio + (t[I] - t[ZEPHYRUM] + d[I]
            - d[ZEPHYRUM]) * 0.2f;
        imum = stereometria_vector(t[ZEPHYRUM] - laxum, fn[ZEPHYRUM]
            - laxum, d[ZEPHYRUM] - laxum);
        summum = stereometria_vector(t[I] + laxum, fn[I] + laxum, d[I]
            + laxum);
        solidum_addere_in_capsa(solidum, plana, PLANA_TABULAE, imum,
            summum);
    }
}

/* capsa rupis in axibus petrae; craticula quae eam tenet */
interior Solidum*
_craticulam_creare (
                 Rupes* r,
               Piscina* labor,
    StereometriaVector* imum,
    StereometriaVector* summum)
{
    hic_manens constans f32 GRADUS[IV] = { 0.5f, 0.35f, 0.25f, 0.18f };
                        s32 k;
                        s32 conatus;

    r->petra.gradus = GRADUS[fixus_coge((s32)(_maior(0.0f,
        r->v[PAR_CELLA]) + 0.5f), ZEPHYRUM, III)];
    per (conatus = ZEPHYRUM; conatus < XXIV; conatus++)
    {
        f32 gradus = r->petra.gradus;
        /* tabula media intus esse potest, dimidia extra */
        f32 margo  = 0.6f * r->petra.campus.spatium + 1.3f
            + II * gradus;
        f32 foras[II];
        f32 lata;
        f32 alta;
        f32 longa;

        r->petra.imum    = -INFRA_CELLAE * gradus;
        foras[ZEPHYRUM]  = -r->crassa - r->medium - margo;
        foras[I]         = r->alta * r->cursus + r->flexus - r->medium
            + margo;
        per (k = ZEPHYRUM; k < VIII; k++)
        {
            StereometriaVector p = stereometria_addere(
                stereometria_scalare(r->secundum, (k & I ? 1.0f
                    : -1.0f) * (r->longa + margo)),
                stereometria_scalare(r->foras, foras[(k >> I) & I]));

            p.y  = k & IV ? r->alta + margo : r->petra.imum - gradus;
            p    = _in_petram(r, p);
            si (k == ZEPHYRUM)
            {
                *imum    = p;
                *summum  = p;
            }
            imum->x    = _minor(imum->x, p.x);
            imum->y    = _minor(imum->y, p.y);
            imum->z    = _minor(imum->z, p.z);
            summum->x  = _maior(summum->x, p.x);
            summum->y  = _maior(summum->y, p.y);
            summum->z  = _maior(summum->z, p.z);
        }
        lata   = (summum->x - imum->x) / gradus + 2.0f;
        alta   = (summum->y - imum->y) / gradus + 2.0f;
        longa  = (summum->z - imum->z) / gradus + 2.0f;
        si (lata * alta * longa < PUNCTA_MAXIMA)
        {
            redde solidum_creare(labor, (s32)lata, (s32)alta,
                (s32)longa, gradus, *imum);
        }
        r->petra.gradus *= 1.12f;
    }
    redde NIHIL;
}

/* mensurae rupis ex parametris */
interior b32
_rupem_parare (
                        Rupes* r,
    constans GenitorPetitio* petitio)
{
    constans f32* v = petitio->valores;
             f32  nutus = _maior(0.0f, _minor(180.0f, v[PAR_NUTUS]));
             f32  directio = v[SCHISTUS_DIRECTIO] + 90.0f - nutus;
             f32  recta;
             f32  lapsa;
             f32  labens;
             f64  sinus;
             f64  cosinus;

    memset(r, ZEPHYRUM, magnitudo(*r));
    r->v = v;
    memcpy(r->familia, v, magnitudo(r->familia));
    directio                       += directio < 0.0f ? 360.0f : 0.0f;
    directio                       -= directio > 360.0f ? 360.0f : 0.0f;
    r->familia[SCHISTUS_DIRECTIO]  = directio;
    si (!schistus_petram_parare(r->familia, petitio->semen, &r->petra))
    {
        redde FALSUM;
    }
    mathematica_sinus_cosinus((f64)(v[SCHISTUS_DIRECTIO] + 90.0f)
        * GRADUS_IN_RADIANTES, &sinus, &cosinus);
    r->foras       = stereometria_vector((f32)cosinus, 0.0f,
        (f32)sinus);
    r->secundum    = stereometria_vector((f32)sinus, 0.0f,
        -(f32)cosinus);
    r->longa       = schistus_unitates(v[PAR_LONGITUDO]) * 0.5f;
    r->alta        = schistus_unitates(v[PAR_ALTITUDO]);
    r->crassa      = schistus_unitates(v[PAR_CRASSITUDO]);
    r->fractura    = _maior(0.0f, _minor(1.0f, v[PAR_FRACTURA]));
    r->transversa  = r->petra.campus.spatium * TRANSVERSA_PARS;
    /* frons petita; sed ubi laminae foras cadunt et lapsui satis
     * arduae sunt, clivus lamina ipsa est */
    mathematica_sinus_cosinus((f64)_maior(45.0f, _minor(90.0f,
        v[PAR_CLIVUS])) * GRADUS_IN_RADIANTES, &sinus, &cosinus);
    recta   = (f32)(cosinus / sinus);
    lapsa   = r->petra.campus.cosinus / _maior(0.3f,
        r->petra.campus.sinus);
    mathematica_sinus_cosinus((f64)nutus * GRADUS_IN_RADIANTES, &sinus,
        &cosinus);
    labens = _gradatio(0.35f, 0.85f, (f32)cosinus)
        * _gradatio(0.36f, 0.53f, r->petra.campus.sinus);
    r->cursus  = recta + _maior(0.0f, lapsa - recta) * labens;
    r->flexus  = _maior(0.0f, _minor(1.0f, v[PAR_SINUS])) * 1.8f
        * (1.0f - labens);
    r->medium       = (r->alta * r->cursus - r->crassa) * 0.5f;
    r->petra.longa  = r->longa + r->alta;
    redde VERUM;
}

/* fasciculi, iuncturae, ordines qui capsam tangunt */
interior b32
_indices_parare (
                 Rupes* r,
               Piscina* labor,
    StereometriaVector  imum,
    StereometriaVector  summum)
{
    constans SchistusCampus* campus = &r->petra.campus;
             memoriae_index  numerus;

    r->primus   = _pavimentum(imum.y / campus->fasciculus) - II;
    r->ultimus  = _pavimentum(summum.y / campus->fasciculus) + II;
    r->ultimus    = r->ultimus - r->primus > FASCICULI_MAXIMI
        ? r->primus + FASCICULI_MAXIMI : r->ultimus;
    r->iunctura   = _pavimentum(imum.z / campus->spatium) - II;
    r->iuncturae  = fixus_coge(_pavimentum(summum.z / campus->spatium)
        + II - r->iunctura, I, CCLVI);
    r->ordo       = _pavimentum(imum.x / r->transversa) - II;
    r->ordines    = fixus_coge(_pavimentum(summum.x / r->transversa)
        + II - r->ordo, I, CCLVI);
    numerus = (memoriae_index)(r->ultimus - r->primus + I)
        * (memoriae_index)r->iuncturae * (memoriae_index)r->ordines;
    r->adsunt = (i8*)piscina_allocare(labor, numerus);
    redde r->adsunt != NIHIL;
}

interior vacuum
_commissuras_aperire (
     constans Rupes* r,
            Solidum* solidum,
    constans Solidum* corpus)
{
    f32 latitudo = _maior(r->petra.gradus * 1.6f, 0.34f);
    s32 k;

    per (k = r->primus; k <= r->ultimus; k++)
    {
        si (schistus_petrae_fortuna(&r->petra, k, ZEPHYRUM,
                RIVUS_HIATUS) < r->v[PAR_COMMISSURAE])
        {
            solidum_sulcare(solidum, corpus, stereometria_vector(0.0f,
                1.0f, 0.0f), schistus_petrae_locus(&r->petra, k)
                + latitudo * 0.5f + r->petra.gradus * 0.5f, latitudo,
                0.5f, 0.5f, 5.0f, fixus_dispersio((i32)k, RIVUS_HIATUS,
                r->petra.semen));
        }
    }
}

interior vacuum
_ruinam_addere (
             constans Rupes* r,
    constans SchistusVestis* vestis,
             StatuaStructor* structor)
{
              f32 pars = _maior(0.0f, _minor(1.0f, r->v[PAR_RUINA]));
    SchistusRuina ruina;

    si (!(pars > 0.0f))
    {
        redde;
    }
    /* paulum sub murum: acervus eum tangit */
    ruina.pes = stereometria_scalare(r->foras, r->alta * r->cursus
        - r->medium - 0.6f - r->alta * r->cursus * 0.3f * pars
            * _gradatio(0.4f, 0.9f, r->cursus));
    ruina.secundum  = r->secundum;
    ruina.foras     = r->foras;
    ruina.longa     = r->longa * 0.97f;
    ruina.alta      = r->alta * 0.42f * pars;
    ruina.tabula    = schistus_unitates(_maior(1.0f,
        r->v[PAR_TABULA]));
    ruina.semen     = r->petra.semen;
    (vacuum)schistus_ruinam_struere(&ruina, vestis, structor);
}

interior Statua*
_gignere (
    constans GenitorPetitio* petitio,
                    Piscina* piscina)
{
        StatuaStructor* structor = statua_structor_creare(piscina);
               Piscina* labor;
               Solidum* solidum;
    StereometriaVector* anguli;
    StereometriaVector  imum;
    StereometriaVector  summum;
        SchistusVestis  vestis;
                 Rupes  r;
                   i32  triangula;
                   b32  bene;
                   s32  f;
                   s32  i;
                   s32  o;

    si (!structor || !_rupem_parare(&r, petitio))
    {
        redde NIHIL;
    }
    labor = piscina_generare_dynamicum("genitor_rupes_schisti",
        PISCINA_LABORIS);
    si (!labor)
    {
        redde NIHIL;
    }
    solidum  = _craticulam_creare(&r, labor, &imum, &summum);
    bene     = solidum && _indices_parare(&r, labor, imum, summum);
    si (bene)
    {
        _tabulas_eligere(&r);
        _foramina_claudere(&r);
        per (f = r.primus; f <= r.ultimus; f++)
        {
            per (i = r.iunctura; i < r.iunctura + r.iuncturae; i++)
            {
                per (o = r.ordo; o < r.ordo + r.ordines; o++)
                {
                    si (_adest(&r, f, i, o))
                    {
                        _tabulam_struere(&r, solidum, f, i, o);
                    }
                }
            }
        }
        _commissuras_aperire(&r, solidum, solidum_duplicare(solidum,
            labor));
        /* tabulae quae nihil tenet cadunt */
        (vacuum)solidum_purgare_ad_planum(solidum,
            stereometria_vector(r.petra.campus.sinus,
                r.petra.campus.cosinus, 0.0f), 0.0f);
        bene = solidum_reticulum_acutum(solidum, labor, 1.0f, &anguli,
                &triangula)
            && triangula > ZEPHYRUM
            && schistus_vestem_parare(&r.petra,
                !(r.v[PAR_VESTIS] >= 0.5f), structor, labor, &vestis);
    }
    si (bene)
    {
        schistus_petram_pingere(&r.petra, &vestis, structor, anguli,
            triangula, r.primus, r.ultimus);
        _ruinam_addere(&r, &vestis, structor);
    }
    piscina_destruere(labor);
    redde bene && statua_structor_triangula(structor) > ZEPHYRUM
        ? statua_structor_finire(structor) : NIHIL;
}

constans Genitor*
genitor_rupes_schisti (vacuum)
{
    hic_manens constans Genitor RUPES = {
        "rupes_schisti", "schist cliff with a slab pile",
        PARAMETRA_RUPIS, PROPRIA, _gignere, &SCHISTUS_FAMILIA,
        "6.1 cliff", VERUM
    };

    redde &RUPES;
}
