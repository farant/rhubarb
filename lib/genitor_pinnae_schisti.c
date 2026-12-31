/* genitor_pinnae_schisti.c - vide genitor_pinnae_schisti.h */
#include "genitor_pinnae_schisti.h"
#include "fixus.h"
#include "mathematica.h"
#include "polyhedrum.h"
#include "schistus.h"
#include "schistus_moles.h"
#include "schistus_petra.h"
#include "schistus_ruina.h"
#include "statua_structor.h"
#include <string.h>

#define PAR_NUMERUS     (SCHISTUS_PARAMETRA)
#define PAR_LONGITUDO   (SCHISTUS_PARAMETRA + I)
#define PAR_ALTITUDO    (SCHISTUS_PARAMETRA + II)
#define PAR_CRASSITUDO  (SCHISTUS_PARAMETRA + III)
#define PAR_INTERVALLUM (SCHISTUS_PARAMETRA + IV)
#define PAR_VARIETAS    (SCHISTUS_PARAMETRA + V)
#define PAR_FRACTURA    (SCHISTUS_PARAMETRA + VI)
#define PAR_ACUMEN      (SCHISTUS_PARAMETRA + VII)
#define PAR_DORSUM      (SCHISTUS_PARAMETRA + VIII)
#define PAR_FOLIA       (SCHISTUS_PARAMETRA + IX)
#define PAR_COMMISSURAE (SCHISTUS_PARAMETRA + X)
#define PAR_RUINA       (SCHISTUS_PARAMETRA + XI)
#define PAR_VESTIS      (SCHISTUS_PARAMETRA + XII)
#define PAR_CELLA       (SCHISTUS_PARAMETRA + XIII)
#define PROPRIA         XIV

#define RIVUS_PINNAE     601u
#define RIVUS_CRISTAE    607u
#define RIVUS_ACIEI      613u

#define PINNAE_MAXIMAE   VIII
#define INCLINATIO_MINIMA 50.0f
/* tabulae altiores quam latae: pinna, non murus lateribus structus */
#define TRANSVERSA_PARS  0.8f
/* fasciculus inter pinnas extra corpus: nulla fortuna eum servat */
#define LONGE_EXTRA      10.0f
#define PISCINA_LABORIS  ((memoriae_index)XVI * MXXIV * MXXIV)

hic_manens constans GenitorParametrum PARAMETRA_PINNARUM[PROPRIA] = {
    { "numerus", "how many fins", 1.0f, 8.0f, 4.0f, 1.0f },
    { "longitudo", "length of the group (ft)",
        10.0f, 100.0f, 44.0f, 2.0f },
    { "altitudo", "height of the tallest (ft)",
        6.0f, 60.0f, 26.0f, 2.0f },
    { "crassitudo", "thickness of a fin (ft)",
        1.0f, 12.0f, 3.0f, 0.5f },
    { "intervallum", "gap between fins (ft)",
        2.0f, 20.0f, 7.0f, 0.5f },
    { "varietas", "how unequal the fins are",
        0.0f, 1.0f, 0.6f, 0.05f },
    { "fractura", "jagged crest", 0.0f, 1.0f, 0.5f, 0.05f },
    { "acumen", "crest: 0 = stepped .. 1 = pointed",
        0.0f, 1.0f, 0.5f, 0.05f },
    { "dorsum", "bedrock between fins (ft)",
        0.0f, 12.0f, 2.0f, 0.5f },
    { "folia", "thin leaves split at the edges",
        0.0f, 1.0f, 0.5f, 0.05f },
    { "commissurae", "share of seams standing open",
        0.0f, 1.0f, 0.4f, 0.05f },
    { "ruina", "fallen slabs at the foot", 0.0f, 1.0f, 0.4f, 0.05f },
    { "vestis", "surface: 0 = plain gray", 0.0f, 1.0f, 1.0f, 1.0f },
    { "cella", "mesh cell: 0 = 0.5 .. 3 = 0.18 units",
        0.0f, 3.0f, 2.0f, 1.0f }
};

nomen structura {
    s32 primus;    /* fasciculi: [primus, finis) */
    s32 finis;
    f32 locus;     /* in humo, secundum 'foras' */
    f32 medium;    /* secundum directionem */
    f32 longa;     /* dimidia */
    f32 alta;
    f32 apex;      /* ubi crista summa, pars longae: -0.5 .. 0.5 */
} Pinna;

nomen structura {
              f32 familia[SCHISTUS_PARAMETRA];
    SchistusMoles moles;
            Pinna pinnae[PINNAE_MAXIMAE];
              s32 numerus;
              f32 dorsum;
              f32 lata;      /* dimidia, omnium */
              f32 fractura;
              f32 acumen;    /* 0: gradus .. 1: acies obliquae */
} Pinnae;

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

/* tectum aciei unius fasciculi in loco l: ab apice primum lente, ad
 * fines praeceps descendit */
interior f32
_tectum (
    constans Pinnae* q,
                s32  index,
                s32  fasciculus,
                f32  l,
                f32* apex)
{
    constans Pinna* p = &q->pinnae[index];
               f32  a = schistus_petrae_fortuna(&q->moles.petra,
                   fasciculus, ZEPHYRUM, RIVUS_ACIEI);
               f32 b = schistus_petrae_fortuna(&q->moles.petra,
                   fasciculus, I, RIVUS_ACIEI);
               f32 pars = p->apex + (a - 0.5f) * 0.7f;
               f32 alta;
               f32 t;

    pars = _maior(-0.8f, _minor(0.8f, pars));
    alta = p->alta * (p->finis - p->primus > I ? 1.0f - 0.45f * b
        : 1.0f);
    *apex  = p->medium + pars * p->longa;
    t      = (l - *apex) / p->longa;
    t      = t > 0.0f ? t / (1.0f - pars) : -t / (1.0f + pars);
    redde alta * (1.0f - (0.3f + 0.5f * q->acumen) * t
        * (0.45f + 0.55f * t));
}

/* altitudo cristae in loco l; fasciculi exteriores humiliores: pinna
 * sursum in laminam unam tenuatur */
interior f32
_crista (
    constans Pinnae* q,
                s32  index,
                s32  fasciculus,
                f32  l)
{
    constans Pinna* p     = &q->pinnae[index];
               f32  pars  = (l - p->medium) / p->longa;
               f64  phasis = 6.283 * (f64)schistus_petrae_fortuna(
                   &q->moles.petra, index, IX, RIVUS_PINNAE);
               f32 alta;
               f32 apex;

    si (pars > 1.0f || pars < -1.0f)
    {
        redde -LONGE_EXTRA;
    }
    /* crista ab apice utrimque descendit */
    pars   = pars > p->apex ? (pars - p->apex) / (1.0f - p->apex)
        : (p->apex - pars) / (1.0f + p->apex);
    alta   = p->alta * (1.0f - 0.3f * pars - 0.45f
        * _gradatio(0.35f, 1.0f, pars));
    alta  -= p->alta * 0.16f * q->fractura * (1.0f
        + (f32)mathematica_sinus((f64)l * 0.9 + phasis));
    alta  *= 1.0f - 0.4f * schistus_petrae_fortuna(&q->moles.petra,
        fasciculus, index, RIVUS_CRISTAE)
        * (p->finis - p->primus > I ? 1.0f : 0.0f);
    /* acies: plana obliqua tabulas secabunt, ergo altius manent */
    si (q->acumen > 0.0f)
    {
        f32 tectum = _tectum(q, index, fasciculus, l, &apex);

        alta += (tectum + 0.5f * q->moles.transversa - alta)
            * q->acumen;
    }
    redde alta;
}

/* quantum punctum extra pinnas dorsumque sit */
interior f32
_extra (
       constans vacuum* contextus,
    StereometriaVector  p,
                   s32  fasciculus)
{
    constans Pinnae* q = (constans Pinnae*)contextus;
                f32  l = stereometria_productum(p, q->moles.secundum);
                f32  w = stereometria_productum(p, q->moles.foras);
                f32  a = l / (q->moles.longa * 1.05f);
                f32  b = w / (q->lata * 1.15f);
                f32  summa;
                s32  k;

    /* dorsum: humile, ad margines in humum descendit */
    summa = q->dorsum * (1.0f - (a * a + b * b)) - 0.5f;
    summa = a * a + b * b > 1.0f ? -LONGE_EXTRA : summa;
    per (k = ZEPHYRUM; k < q->numerus; k++)
    {
        si (   fasciculus >= q->pinnae[k].primus
            && fasciculus < q->pinnae[k].finis)
        {
            summa = _maior(summa, _crista(q, k, fasciculus, l));
        }
    }
    redde p.y - summa;
}

/* quaeque columna inter iuncturas plano suo obliquo desinit, plerumque
 * praecipitiore quam tectum: crista serrata. Columna apicis duo habet:
 * cuspis */
interior i32
_sectio (
     constans vacuum* contextus,
                 s32  fasciculus,
                 s32  iunctura,
    PolyhedrumPlanum* plana)
{
           constans Pinnae* q      = (constans Pinnae*)contextus;
    constans SchistusPetra* petra  = &q->moles.petra;
                       f32  d[II];
                       f32  apex;
                       f32  casus_columnae;
                       f32  vis;
                       s32  k;
                       s32  j;
                       b32  cuspis;

    per (k = ZEPHYRUM; k < q->numerus; k++)
    {
        si (   fasciculus >= q->pinnae[k].primus
            && fasciculus < q->pinnae[k].finis)
        {
            frange;
        }
    }
    si (k == q->numerus)
    {
        redde ZEPHYRUM;
    }
    per (j = ZEPHYRUM; j < II; j++)
    {
        d[j] = schistus_iuncturae_locus(&petra->campus, petra->basis
            + fasciculus, iunctura + j);
    }
    (vacuum)_tectum(q, k, fasciculus, d[ZEPHYRUM], &apex);
    cuspis = apex > d[ZEPHYRUM] && apex < d[I];
    casus_columnae = cuspis ? 0.0f : schistus_petrae_fortuna(petra,
        fasciculus, iunctura, RIVUS_ACIEI + I) * 0.2f * q->fractura
        * q->pinnae[k].alta;
    vis = 1.0f + 1.6f * q->fractura * schistus_petrae_fortuna(petra,
        fasciculus, iunctura, RIVUS_ACIEI + II);
    per (j = ZEPHYRUM; j < (cuspis ? II : I); j++)
    {
        /* linea per duo puncta tecti: fines columnae, aut apex et
         * finis */
                       f32 a = cuspis && j ? apex : d[ZEPHYRUM];
                       f32 b = cuspis && !j ? apex : d[I];
                       f32 alta_a = _tectum(q, k, fasciculus, a,
                           &apex);
                       f32 alta_b = _tectum(q, k, fasciculus, b,
                           &apex);
                       f32 clivus = (alta_a - alta_b) / _maior(0.1f, b
                           - a)
                           * vis;
                       f32 locus = cuspis ? apex : (a + b) * 0.5f;
                       f32 alta = (cuspis ? (j ? alta_a : alta_b)
                           : (alta_a + alta_b) * 0.5f) - casus_columnae
                           + (1.0f - q->acumen) * q->moles.transversa;
        StereometriaVector n = stereometria_addere(
            stereometria_vector(0.0f, 1.0f, 0.0f),
            stereometria_scalare(q->moles.secundum, clivus));
        f32 longitudo = stereometria_longitudo(n);

        plana[j].normalis   = stereometria_scalare(n, 1.0f / longitudo);
        plana[j].distantia  = (alta + clivus * locus) / longitudo;
    }
    redde cuspis ? II : I;
}

/* quae pinna ubi stet: loci fere aequales, in fasciculos versi */
interior vacuum
_pinnas_disponere (
           Pinnae* q,
    constans f32* v)
{
    constans SchistusPetra* petra = &q->moles.petra;
    f32 varietas = _maior(0.0f, _minor(1.0f, v[PAR_VARIETAS]));
    f32 passus = schistus_unitates(v[PAR_CRASSITUDO]
        + v[PAR_INTERVALLUM]);
    s32 fasciculi = fixus_coge((s32)(schistus_unitates(
        v[PAR_CRASSITUDO]) / petra->campus.fasciculus + 0.5f), I,
        XXXII);
    s32 maxima;
    s32 k;

    q->numerus = fixus_coge((s32)(v[PAR_NUMERUS] + 0.5f), I,
        PINNAE_MAXIMAE);
    q->lata  = passus * (f32)q->numerus * 0.5f;
    maxima   = q->numerus / II;
    per (k = ZEPHYRUM; k < q->numerus; k++)
    {
        Pinna* p = &q->pinnae[k];
          f32  a = schistus_petrae_fortuna(petra, k, ZEPHYRUM,
              RIVUS_PINNAE);
          f32 b = schistus_petrae_fortuna(petra, k, I, RIVUS_PINNAE);
          f32 c = schistus_petrae_fortuna(petra, k, II, RIVUS_PINNAE);
          f32 d = schistus_petrae_fortuna(petra, k, III,
              RIVUS_PINNAE);
          f32 n;

        p->locus = ((f32)k - (f32)(q->numerus - I) * 0.5f) * passus
            + (a - 0.5f) * passus * 0.5f * varietas;
        /* planum per locum in humo: n = w sin(inclinatio) */
        n = p->locus * petra->campus.sinus / petra->campus.fasciculus;
        p->primus = (s32)(n + 1000.5f) - M - fasciculi / II;
        p->finis = p->primus + fasciculi;
        p->longa = q->moles.longa * (1.0f - 0.55f * varietas * b);
        p->medium = (q->moles.longa - p->longa) * (2.0f * c - 1.0f);
        p->apex    = schistus_petrae_fortuna(petra, k, IV,
            RIVUS_PINNAE) - 0.5f;
        p->alta    = q->moles.alta * (k == maxima ? 1.0f
            : 1.0f - 0.65f * varietas * d);
    }
}

interior b32
_pinnas_parare (
                      Pinnae* q,
    constans GenitorPetitio* petitio)
{
               constans f32* v = petitio->valores;
    constans SchistusCampus* campus;

    memset(q, ZEPHYRUM, magnitudo(*q));
    memcpy(q->familia, v, magnitudo(q->familia));
    q->familia[SCHISTUS_INCLINATIO] = _maior(INCLINATIO_MINIMA,
        v[SCHISTUS_INCLINATIO]);
    si (!schistus_petram_parare(q->familia, petitio->semen,
            &q->moles.petra))
    {
        redde FALSUM;
    }
    campus             = &q->moles.petra.campus;
    q->moles.secundum  = campus->directio;
    /* laminae arduae: normalis fere iacet */
    q->moles.foras = stereometria_normalizare(stereometria_vector(
        campus->normalis.x, 0.0f, campus->normalis.z));
    q->moles.longa        = schistus_unitates(v[PAR_LONGITUDO]) * 0.5f;
    q->moles.alta         = schistus_unitates(v[PAR_ALTITUDO]);
    q->fractura           = _maior(0.0f, _minor(1.0f, v[PAR_FRACTURA]));
    q->acumen             = _maior(0.0f, _minor(1.0f, v[PAR_ACUMEN]));
    q->moles.fractura     = q->fractura * (1.0f - 0.7f * q->acumen);
    q->moles.sectio       = q->acumen > 0.0f ? _sectio : NIHIL;
    q->moles.transversa   = campus->spatium * TRANSVERSA_PARS;
    q->moles.folia        = v[PAR_FOLIA];
    q->moles.commissurae  = v[PAR_COMMISSURAE];
    q->moles.cella        = v[PAR_CELLA];
    q->moles.extra        = _extra;
    q->moles.contextus    = q;
    q->dorsum             = schistus_unitates(v[PAR_DORSUM]);
    q->moles.petra.longa  = q->moles.longa + q->moles.alta;
    _pinnas_disponere(q, v);
    /* pinnae inclinatae: vertex versus -foras recumbit */
    q->moles.fines[ZEPHYRUM] = -q->lata * 1.15f - q->moles.alta
        * campus->cosinus / campus->sinus;
    q->moles.fines[I] = q->lata * 1.15f;
    redde VERUM;
}

/* tabulae delapsae utrimque: acervi humiles ad pedes extremos */
interior vacuum
_ruinam_addere (
            constans Pinnae* q,
             constans f32* v,
    constans SchistusVestis* vestis,
             StatuaStructor* structor)
{
              f32 pars = _maior(0.0f, _minor(1.0f, v[PAR_RUINA]));
              s32 latus;
    SchistusRuina ruina;

    si (!(pars > 0.0f))
    {
        redde;
    }
    per (latus = ZEPHYRUM; latus < II; latus++)
    {
        ruina.foras = stereometria_scalare(q->moles.foras,
            latus ? -1.0f : 1.0f);
        ruina.secundum  = q->moles.secundum;
        ruina.pes       = stereometria_scalare(ruina.foras,
            q->lata * 0.8f);
        ruina.longa   = q->moles.longa * 0.9f;
        ruina.alta    = (0.6f + q->moles.alta * 0.14f) * pars;
        ruina.tabula  = 1.0f + q->moles.alta * 0.14f;
        ruina.semen   = q->moles.petra.semen + (i32)latus * 7919u;
        (vacuum)schistus_ruinam_struere(&ruina, vestis, structor);
    }
}

interior Statua*
_gignere (
    constans GenitorPetitio* petitio,
                    Piscina* piscina)
{
        StatuaStructor* structor = statua_structor_creare(piscina);
               Piscina* labor;
    StereometriaVector* anguli;
        SchistusVestis  vestis;
                Pinnae  q;
                   i32  triangula;
                   b32  bene;

    si (!structor || !_pinnas_parare(&q, petitio))
    {
        redde NIHIL;
    }
    labor = piscina_generare_dynamicum("genitor_pinnae_schisti",
        PISCINA_LABORIS);
    si (!labor)
    {
        redde NIHIL;
    }
    bene = schistus_molem_sculpere(&q.moles, labor, &anguli,
            &triangula)
        && schistus_vestem_parare(&q.moles.petra,
            !(petitio->valores[PAR_VESTIS] >= 0.5f), structor, labor,
            &vestis);
    si (bene)
    {
        schistus_petram_pingere(&q.moles.petra, &vestis, structor,
            anguli, triangula, q.moles.primus, q.moles.ultimus);
        _ruinam_addere(&q, petitio->valores, &vestis, structor);
    }
    piscina_destruere(labor);
    redde bene && statua_structor_triangula(structor) > ZEPHYRUM
        ? statua_structor_finire(structor) : NIHIL;
}

constans Genitor*
genitor_pinnae_schisti (vacuum)
{
    hic_manens constans Genitor PINNAE = {
        "pinnae_schisti", "schist fins (thin standing walls)",
        PARAMETRA_PINNARUM, PROPRIA, _gignere, &SCHISTUS_FAMILIA,
        "6.2.4 fins", VERUM
    };

    redde &PINNAE;
}
