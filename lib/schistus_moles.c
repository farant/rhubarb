/* schistus_moles.c - vide schistus_moles.h */
#include "schistus_moles.h"
#include "fixus.h"
#include "polyhedrum.h"
#include "schistus.h"
#include "solidum.h"

#define RIVUS_TRANSVERSA   503u
#define RIVUS_CASUS        509u
#define RIVUS_FOLIORUM     521u
#define RIVUS_HIATUS       523u

#define PLANA_TABULAE    VI
#define FOLIA_MAXIMA     III
#define FOLIUM_CELLAE    2.2f
#define EXTENSIO_CELLAE  1.5f
#define INFRA_CELLAE     3.0f
#define FASCICULI_MAXIMI 200
#define PUNCTA_MAXIMA    1500000.0f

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
        constans SchistusMoles* m,
            StereometriaVector  p)
{
    redde stereometria_vector(
        stereometria_productum(p, m->petra.campus.ascensus),
        stereometria_productum(p, m->petra.campus.normalis),
        stereometria_productum(p, m->petra.campus.directio));
}

interior StereometriaVector
_in_mundum (
        constans SchistusMoles* m,
            StereometriaVector  p)
{
    redde stereometria_addere(
        stereometria_scalare(m->petra.campus.ascensus, p.x),
        stereometria_addere(
            stereometria_scalare(m->petra.campus.normalis, p.y),
            stereometria_scalare(m->petra.campus.directio, p.z)));
}

/* locus iuncturae transversae secundum ascensum */
interior f32
_transversa (
    constans SchistusMoles* m,
                       s32  fasciculus,
                       s32  index)
{
    redde ((f32)index + schistus_petrae_fortuna(&m->petra, fasciculus,
        -I, RIVUS_TRANSVERSA) + 0.6f * (schistus_petrae_fortuna(
            &m->petra, fasciculus, index, RIVUS_TRANSVERSA) - 0.5f))
        * m->transversa;
}

interior i32
_clavis (
    constans SchistusMoles* m,
                       s32  fasciculus,
                       s32  iunctura,
                       s32  ordo)
{
    redde (i32)(((fasciculus - m->primus) * m->iuncturae + iunctura
        - m->iunctura) * m->ordines + ordo - m->ordo);
}

interior b32
_adest (
    constans SchistusMoles* m,
                       s32  fasciculus,
                       s32  iunctura,
                       s32  ordo)
{
    si (   fasciculus < m->primus || fasciculus > m->ultimus
        || iunctura < m->iunctura
        || iunctura >= m->iunctura + m->iuncturae
        || ordo < m->ordo || ordo >= m->ordo + m->ordines)
    {
        redde FALSUM;
    }
    redde m->adsunt[_clavis(m, fasciculus, iunctura, ordo)]
        != ZEPHYRUM;
}

/* fines tabulae in axibus petrae: n, d, t */
interior vacuum
_fines (
    constans SchistusMoles* m,
                       s32  fasciculus,
                       s32  iunctura,
                       s32  ordo,
                       f32  n[II],
                       f32  d[II],
                       f32  t[II])
{
    s32 campi = m->petra.basis + fasciculus;
    s32 k;

    per (k = ZEPHYRUM; k < II; k++)
    {
        n[k] = schistus_petrae_locus(&m->petra, fasciculus + k);
        d[k] = schistus_iuncturae_locus(&m->petra.campus, campi,
            iunctura + k);
        t[k] = _transversa(m, fasciculus, ordo + k);
    }
}

/* quae tabulae manent */
interior vacuum
_tabulas_eligere (
    SchistusMoles* m)
{
    s32 f;
    s32 i;
    s32 o;

    per (f = m->primus; f <= m->ultimus; f++)
    {
        per (i = m->iunctura; i < m->iunctura + m->iuncturae; i++)
        {
            per (o = m->ordo; o < m->ordo + m->ordines; o++)
            {
                f32 n[II];
                f32 d[II];
                f32 t[II];
                f32 fortuna = schistus_petrae_fortuna(&m->petra,
                    f * CCLVI + i, o, RIVUS_CASUS);

                _fines(m, f, i, o, n, d, t);
                m->adsunt[_clavis(m, f, i, o)] = m->extra(m->contextus,
                    _in_mundum(
                    m, stereometria_vector((t[ZEPHYRUM] + t[I]) * 0.5f,
                        (n[ZEPHYRUM] + n[I]) * 0.5f,
                        (d[ZEPHYRUM] + d[I]) * 0.5f)), f)
                    + m->fractura * (fortuna * 2.6f - 1.3f) < 0.0f
                    ? I : ZEPHYRUM;
            }
        }
    }
}

/* tabulas SOLAS supra limitem tollere: una tabula in crista relicta,
 * cuius frons infra eam nigra est, fenestra muri videtur. Sola
 * vicinam non habet, ergo ordo ablationum nihil mutat */
interior vacuum
_solas_tollere (
    SchistusMoles* m)
{
    s32 f;
    s32 i;
    s32 o;

    si (!(m->solae_supra > 0.0f))
    {
        redde;
    }
    per (f = m->primus; f <= m->ultimus; f++)
    {
        per (i = m->iunctura; i < m->iunctura + m->iuncturae; i++)
        {
            per (o = m->ordo; o < m->ordo + m->ordines; o++)
            {
                f32 n[II];
                f32 d[II];
                f32 t[II];

                si (   !_adest(m, f, i, o)
                    || _adest(m, f, i - I, o) || _adest(m, f, i + I, o)
                    || _adest(m, f, i, o - I) || _adest(m, f, i, o + I)
                    || _adest(m, f + I, i, o))
                {
                    perge;
                }
                _fines(m, f, i, o, n, d, t);
                si (_in_mundum(m, stereometria_vector(
                    (t[ZEPHYRUM] + t[I]) * 0.5f,
                    (n[ZEPHYRUM] + n[I]) * 0.5f,
                    (d[ZEPHYRUM] + d[I]) * 0.5f)).y > m->solae_supra)
                {
                    m->adsunt[_clavis(m, f, i, o)] = ZEPHYRUM;
                }
            }
        }
    }
}

/* foramina claudere: tabula inter duo paria vicinarum oppositarum
 * excidere non potest; rima caeca manet, fenestra per murum numquam */
interior vacuum
_foramina_claudere (
    SchistusMoles* m)
{
    s32 cursus;
    s32 f;
    s32 i;
    s32 o;

    per (cursus = ZEPHYRUM; cursus < II; cursus++)
    {
        per (f = m->primus; f <= m->ultimus; f++)
        {
            per (i = m->iunctura; i < m->iunctura + m->iuncturae; i++)
            {
                per (o = m->ordo; o < m->ordo + m->ordines; o++)
                {
                    s32 paria = ZEPHYRUM;

                    si (_adest(m, f, i, o))
                    {
                        perge;
                    }
                    paria += _adest(m, f - I, i, o)
                        && _adest(m, f + I, i, o) ? I : ZEPHYRUM;
                    paria += _adest(m, f, i - I, o)
                        && _adest(m, f, i + I, o) ? I : ZEPHYRUM;
                    paria += _adest(m, f, i, o - I)
                        && _adest(m, f, i, o + I) ? I : ZEPHYRUM;
                    si (paria >= II)
                    {
                        m->adsunt[_clavis(m, f, i, o)] = I;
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
    constans SchistusMoles* m,
                   Solidum* solidum,
                       s32  fasciculus,
                       s32  iunctura,
                       s32  ordo)
{
    f32 gradus    = m->petra.gradus;
    f32 extensio  = gradus * EXTENSIO_CELLAE;
    f32 n[II];
    f32 d[II];
    f32 t[II];
    f32 obliquum;
    f32 soluta = _maior(0.0f, _minor(1.0f, m->folia));
    s32 clavis = fasciculus * CCLVI + iunctura;
    s32 folia;
    s32 integrum;
    s32 q;
    b32 libera[IV];

    _fines(m, fasciculus, iunctura, ordo, n, d, t);
    libera[ZEPHYRUM]  = !_adest(m, fasciculus, iunctura, ordo - I);
    libera[I]         = !_adest(m, fasciculus, iunctura, ordo + I);
    libera[II]        = !_adest(m, fasciculus, iunctura - I, ordo);
    libera[III]       = !_adest(m, fasciculus, iunctura + I, ordo);
    folia = soluta > 0.0f && (libera[ZEPHYRUM] || libera[I]
        || libera[II] || libera[III]) ? fixus_coge((s32)((n[I]
            - n[ZEPHYRUM]) / (gradus * FOLIUM_CELLAE)), I,
            FOLIA_MAXIMA) : I;
    integrum = fixus_coge((s32)(schistus_petrae_fortuna(&m->petra,
        clavis, ordo, RIVUS_FOLIORUM) * (f32)folia), ZEPHYRUM,
        folia - I);
    obliquum = (schistus_petrae_fortuna(&m->petra, clavis, ordo,
        RIVUS_FOLIORUM + I) - 0.5f) * 0.7f * m->fractura;
    per (q = ZEPHYRUM; q < folia; q++)
    {
          PolyhedrumPlanum plana[PLANA_TABULAE
              + SCHISTUS_SECTIONES_MAXIMAE];
        StereometriaVector imum;
        StereometriaVector summum;
        StereometriaVector medium;
                       f32 recessus[IV];
                       f32 fn[II];
                       f32 laxum;
                       i32 numerus;
                       s32 k;

        per (k = ZEPHYRUM; k < IV; k++)
        {
            recessus[k] = !libera[k] ? -extensio : q == integrum
                ? 0.0f : soluta * 0.9f * schistus_petrae_fortuna(
                    &m->petra, clavis, ordo * XVI + q * IV + k,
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
        numerus = PLANA_TABULAE;
        si (m->sectio)
        {
            numerus += m->sectio(m->contextus, fasciculus, iunctura,
                plana + PLANA_TABULAE);
            per (k = PLANA_TABULAE; k < (s32)numerus; k++)
            {
                plana[k].normalis = _in_petram(m, plana[k].normalis);
            }
        }
        laxum = gradus * 3.0f + extensio + (t[I] - t[ZEPHYRUM] + d[I]
            - d[ZEPHYRUM]) * 0.2f;
        imum = stereometria_vector(t[ZEPHYRUM] - laxum, fn[ZEPHYRUM]
            - laxum, d[ZEPHYRUM] - laxum);
        summum = stereometria_vector(t[I] + laxum, fn[I] + laxum, d[I]
            + laxum);
        solidum_addere_in_capsa(solidum, plana, numerus, imum,
            summum);
    }
}

/* capsa rupis in axibus petrae; craticula quae eam tenet */
interior Solidum*
_craticulam_creare (
                 SchistusMoles* m,
                       Piscina* labor,
            StereometriaVector* imum,
            StereometriaVector* summum)
{
    hic_manens constans f32 GRADUS[IV] = { 0.5f, 0.35f, 0.25f, 0.18f };
                        s32 k;
                        s32 conatus;

    m->petra.gradus = GRADUS[fixus_coge((s32)(_maior(0.0f,
        m->cella) + 0.5f), ZEPHYRUM, III)];
    per (conatus = ZEPHYRUM; conatus < XXIV; conatus++)
    {
        f32 gradus = m->petra.gradus;
        /* tabula media intus esse potest, dimidia extra */
        f32 margo  = 0.6f * m->petra.campus.spatium + 1.3f
            + II * gradus;
        f32 foras[II];
        f32 lata;
        f32 alta;
        f32 longa;

        m->petra.imum    = -INFRA_CELLAE * gradus;
        foras[ZEPHYRUM]  = m->fines[ZEPHYRUM] - margo;
        foras[I]         = m->fines[I] + margo;
        per (k = ZEPHYRUM; k < VIII; k++)
        {
            StereometriaVector p = stereometria_addere(
                stereometria_scalare(m->secundum, (k & I ? 1.0f
                    : -1.0f) * (m->longa + margo)),
                stereometria_scalare(m->foras, foras[(k >> I) & I]));

            p.y  = k & IV ? m->alta + margo : m->petra.imum - gradus;
            p    = _in_petram(m, p);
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
        m->petra.gradus *= 1.12f;
    }
    redde NIHIL;
}

/* fasciculi, iuncturae, ordines qui capsam tangunt */
interior b32
_indices_parare (
                 SchistusMoles* m,
                       Piscina* labor,
            StereometriaVector  imum,
            StereometriaVector  summum)
{
    constans SchistusCampus* campus = &m->petra.campus;
             memoriae_index  numerus;

    m->primus   = _pavimentum(imum.y / campus->fasciculus) - II;
    m->ultimus  = _pavimentum(summum.y / campus->fasciculus) + II;
    m->ultimus    = m->ultimus - m->primus > FASCICULI_MAXIMI
        ? m->primus + FASCICULI_MAXIMI : m->ultimus;
    m->iunctura   = _pavimentum(imum.z / campus->spatium) - II;
    m->iuncturae  = fixus_coge(_pavimentum(summum.z / campus->spatium)
        + II - m->iunctura, I, CCLVI);
    m->ordo       = _pavimentum(imum.x / m->transversa) - II;
    m->ordines    = fixus_coge(_pavimentum(summum.x / m->transversa)
        + II - m->ordo, I, CCLVI);
    numerus = (memoriae_index)(m->ultimus - m->primus + I)
        * (memoriae_index)m->iuncturae * (memoriae_index)m->ordines;
    m->adsunt = (i8*)piscina_allocare(labor, numerus);
    redde m->adsunt != NIHIL;
}

interior vacuum
_commissuras_aperire (
     constans SchistusMoles* m,
                    Solidum* solidum,
           constans Solidum* corpus)
{
    f32 latitudo = _maior(m->petra.gradus * 1.6f, 0.34f);
    s32 k;

    per (k = m->primus; k <= m->ultimus; k++)
    {
        si (schistus_petrae_fortuna(&m->petra, k, ZEPHYRUM,
                RIVUS_HIATUS) < m->commissurae)
        {
            solidum_sulcare(solidum, corpus, stereometria_vector(0.0f,
                1.0f, 0.0f), schistus_petrae_locus(&m->petra, k)
                + latitudo * 0.5f + m->petra.gradus * 0.5f, latitudo,
                0.5f, 0.5f, 5.0f, fixus_dispersio((i32)k, RIVUS_HIATUS,
                m->petra.semen));
        }
    }
}

/* alveus: aqua petram super se limavit, sub se numquam cava est */
interior vacuum
_limare (
    constans SchistusMoles* m,
                   Solidum* solidum)
{
    s32 i;
    s32 j;
    s32 k;

    per (k = ZEPHYRUM; k < solidum->longa; k++)
    {
        per (j = ZEPHYRUM; j < solidum->alta; j++)
        {
            per (i = ZEPHYRUM; i < solidum->lata; i++)
            {
                f32* v = &solidum->valores[(k * solidum->alta + j)
                    * solidum->lata + i];
                StereometriaVector p = _in_mundum(m, solidum_locus(
                    solidum, i, j, k));
                f32 imum;
                f32 summum;

                si (   p.y < 0.0f
                    || !m->lima(m->contextus, p, &imum, &summum))
                {
                    perge;
                }
                *v = _maior(_minor(*v, p.y - imum), p.y - summum);
            }
        }
    }
}

b32
schistus_molem_sculpere (
         SchistusMoles*  m,
               Piscina*  labor,
    StereometriaVector** anguli,
                   i32*  triangula)
{
    StereometriaVector  imum;
    StereometriaVector  summum;
               Solidum* solidum;
                   s32  f;
                   s32  i;
                   s32  o;

    si (!m || !labor || !anguli || !triangula || !m->extra)
    {
        redde FALSUM;
    }
    solidum = _craticulam_creare(m, labor, &imum, &summum);
    si (!solidum || !_indices_parare(m, labor, imum, summum))
    {
        redde FALSUM;
    }
    _tabulas_eligere(m);
    _solas_tollere(m);
    _foramina_claudere(m);
    per (f = m->primus; f <= m->ultimus; f++)
    {
        per (i = m->iunctura; i < m->iunctura + m->iuncturae; i++)
        {
            per (o = m->ordo; o < m->ordo + m->ordines; o++)
            {
                si (_adest(m, f, i, o))
                {
                    _tabulam_struere(m, solidum, f, i, o);
                }
            }
        }
    }
    _commissuras_aperire(m, solidum, solidum_duplicare(solidum,
        labor));
    si (m->lima)
    {
        _limare(m, solidum);
    }
    /* tabulae quae nihil tenet cadunt */
    (vacuum)solidum_purgare_ad_planum(solidum, stereometria_vector(
        m->petra.campus.sinus, m->petra.campus.cosinus, 0.0f), 0.0f);
    redde solidum_reticulum_acutum(solidum, labor, 1.0f, anguli,
            triangula) && *triangula > ZEPHYRUM;
}
