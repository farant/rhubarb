/* genitor_iugum_schisti.c - vide genitor_iugum_schisti.h */
#include "genitor_iugum_schisti.h"
#include "mathematica.h"
#include "schistus.h"
#include "schistus_moles.h"
#include "schistus_petra.h"
#include "schistus_ruina.h"
#include "statua_structor.h"
#include <string.h>

#define PAR_LONGITUDO   (SCHISTUS_PARAMETRA)
#define PAR_ALTITUDO    (SCHISTUS_PARAMETRA + I)
#define PAR_FRONS       (SCHISTUS_PARAMETRA + II)
#define PAR_CRISTA      (SCHISTUS_PARAMETRA + III)
#define PAR_LAPSUS      (SCHISTUS_PARAMETRA + IV)
#define PAR_FRACTURA    (SCHISTUS_PARAMETRA + V)
#define PAR_FOLIA       (SCHISTUS_PARAMETRA + VI)
#define PAR_COMMISSURAE (SCHISTUS_PARAMETRA + VII)
#define PAR_RUINA       (SCHISTUS_PARAMETRA + VIII)
#define PAR_VESTIS      (SCHISTUS_PARAMETRA + IX)
#define PAR_CELLA       (SCHISTUS_PARAMETRA + X)
#define PROPRIA         XI

#define RIVUS_CRISTAE    619u

#define GRADUS_IN_RADIANTES  0.01745329252
#define DUO_PI               6.283185307179586

#define INCLINATIO_MINIMA 15.0f
#define INCLINATIO_MAXIMA 50.0f
#define TRANSVERSA_PARS  0.8f
/* clivus lamina una esse debet: fortuna tabularum ibi minus valet */
#define CLIVI_VIS        3.0f
#define PISCINA_LABORIS  ((memoriae_index)XVI * MXXIV * MXXIV)

hic_manens constans GenitorParametrum PARAMETRA_IUGI[PROPRIA] = {
    { "longitudo", "length of the ridge (ft)",
        30.0f, 200.0f, 110.0f, 5.0f },
    { "altitudo", "height of the crest (ft)",
        8.0f, 60.0f, 28.0f, 2.0f },
    { "frons", "steepness of broken side (deg)",
        45.0f, 85.0f, 68.0f, 1.0f },
    { "crista", "how uneven the crest line is",
        0.0f, 1.0f, 0.5f, 0.05f },
    { "lapsus", "sheets slid off the ramp",
        0.0f, 1.0f, 0.4f, 0.05f },
    { "fractura", "ragged: blocks fallen out",
        0.0f, 1.0f, 0.5f, 0.05f },
    { "folia", "thin leaves split at the edges",
        0.0f, 1.0f, 0.5f, 0.05f },
    { "commissurae", "share of seams standing open",
        0.0f, 1.0f, 0.4f, 0.05f },
    { "ruina", "slab pile at the foot", 0.0f, 1.0f, 0.5f, 0.05f },
    { "vestis", "surface: 0 = plain gray", 0.0f, 1.0f, 1.0f, 1.0f },
    { "cella", "mesh cell: 0 = 0.5 .. 3 = 0.18 units",
        0.0f, 3.0f, 2.0f, 1.0f }
};

/* sectio: 'foras' deorsum per clivum spectat, frons retro */
/* tabulae in clivo passim relictae infra hanc partem altitudinis
 * manent (_delapsi); supra eam sola nulla */
#define SOLAE_PARS  0.62f

nomen structura {
              f32 familia[SCHISTUS_PARAMETRA];
    SchistusMoles moles;
              f32 crista;      /* locus cristae secundum 'foras' */
              f32 recessus;    /* foras per unitatem descensus */
              f32 pes_clivi;
              f32 pes_frontis;
              f32 inaequalis;
              f32 lapsus;
              f32 fractura;
              f64 phasis[III];
} Iugum;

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

/* altitudo cristae: ad fines in humum descendit, sellis interrupta */
interior f32
_crista (
    constans Iugum* q,
               f32  l)
{
    f32 pars = (l < 0.0f ? -l : l) / q->moles.longa;
    f32 unda = (f32)(0.6 * mathematica_sinus((f64)l * 0.16
        + q->phasis[ZEPHYRUM]) + 0.4 * mathematica_sinus((f64)l * 0.53
        + q->phasis[I]));

    redde q->moles.alta * (1.0f - 0.85f * _gradatio(0.35f, 1.0f, pars)
        - 0.24f * q->inaequalis * (1.0f + unda));
}

/* fasciculi de clivo delapsi: quot, in loco l et altitudine y. Infra
 * cicatricem omnia abierunt */
interior f32
_delapsi (
    constans Iugum* q,
               f32  l,
               f32  y,
               f32  alta)
{
    f32 a = (f32)mathematica_sinus((f64)l * 0.17 + q->phasis[II]);
    f32 b = (f32)mathematica_sinus((f64)l * 0.43
        + q->phasis[ZEPHYRUM]);
    f32 vis = 0.5f + 0.3f * a + 0.2f * b;

    si (vis > q->lapsus || y > alta * (0.55f + 0.35f * b))
    {
        /* tabulae passim in clivo relictae */
        redde vis > 0.72f && y > alta * 0.2f && y < alta * 0.62f
            ? -1.0f : 0.0f;
    }
    redde vis > q->lapsus * 0.45f || y > alta * 0.3f ? 1.0f : 2.0f;
}

interior f32
_extra (
       constans vacuum* contextus,
    StereometriaVector  p,
                   s32  fasciculus)
{
             constans Iugum* q       = (constans Iugum*)contextus;
    constans SchistusCampus* campus  = &q->moles.petra.campus;
                        f32  l = stereometria_productum(p,
                            q->moles.secundum);
                        f32 w = stereometria_productum(p,
                            q->moles.foras);
                        f32 n = stereometria_productum(p,
                            campus->normalis);
                        f32 alta  = _crista(q, l);
                        f32 locus = q->crista + 0.8f * q->inaequalis
                            * (f32)mathematica_sinus((f64)l * 0.37
                                + q->phasis[I]);
                        f32 clivus;
                        f32 frons;

    (vacuum)fasciculus;
    clivus = n - (locus * campus->sinus + alta * campus->cosinus
        - campus->fasciculus * _delapsi(q, l, p.y, alta));
    frons  = locus - (alta - p.y) * q->recessus - w;
    redde _maior(_maior(clivus * CLIVI_VIS, frons),
        (l < 0.0f ? -l : l) - q->moles.longa);
}

interior b32
_iugum_parare (
                       Iugum* q,
    constans GenitorPetitio* petitio)
{
               constans f32* v = petitio->valores;
    constans SchistusCampus* campus;
                        f32  cotangens;
                        f64  sinus;
                        f64  cosinus;
                        s32  k;

    memset(q, ZEPHYRUM, magnitudo(*q));
    memcpy(q->familia, v, magnitudo(q->familia));
    q->familia[SCHISTUS_INCLINATIO] = _minor(INCLINATIO_MAXIMA,
        _maior(INCLINATIO_MINIMA, v[SCHISTUS_INCLINATIO]));
    si (!schistus_petram_parare(q->familia, petitio->semen,
            &q->moles.petra))
    {
        redde FALSUM;
    }
    campus = &q->moles.petra.campus;
    per (k = ZEPHYRUM; k < III; k++)
    {
        q->phasis[k] = DUO_PI * (f64)schistus_petrae_fortuna(
            &q->moles.petra, k, ZEPHYRUM, RIVUS_CRISTAE);
    }
    mathematica_sinus_cosinus((f64)_maior(40.0f, _minor(88.0f,
        v[PAR_FRONS])) * GRADUS_IN_RADIANTES, &sinus, &cosinus);
    q->recessus        = (f32)(cosinus / sinus);
    q->moles.secundum  = campus->directio;
    q->moles.foras     = stereometria_normalizare(stereometria_vector(
        campus->normalis.x, 0.0f, campus->normalis.z));
    q->moles.longa  = schistus_unitates(v[PAR_LONGITUDO]) * 0.5f;
    q->moles.alta   = schistus_unitates(v[PAR_ALTITUDO]);
    q->inaequalis   = _maior(0.0f, _minor(1.0f, v[PAR_CRISTA]));
    q->lapsus       = _maior(0.0f, _minor(1.0f, v[PAR_LAPSUS]));
    q->fractura     = _maior(0.0f, _minor(1.0f, v[PAR_FRACTURA]));
    /* origo in medio vestigii */
    cotangens = campus->cosinus / campus->sinus;
    q->crista = q->moles.alta * (q->recessus - cotangens) * 0.5f;
    q->pes_clivi = q->crista + q->moles.alta * cotangens;
    q->pes_frontis = q->crista - q->moles.alta * q->recessus;
    q->moles.fines[ZEPHYRUM] = q->pes_frontis - 0.8f;
    q->moles.fines[I] = q->pes_clivi + 0.8f;
    q->moles.fractura = q->fractura;
    q->moles.transversa = campus->spatium * TRANSVERSA_PARS;
    q->moles.folia = v[PAR_FOLIA];
    q->moles.commissurae = v[PAR_COMMISSURAE];
    q->moles.cella = v[PAR_CELLA];
    q->moles.solae_supra = q->moles.alta * SOLAE_PARS;
    q->moles.extra = _extra;
    q->moles.contextus = q;
    q->moles.petra.longa = q->moles.longa + q->moles.alta;
    redde VERUM;
}

/* ad pedem frontis acervus altus; ad pedem clivi humilis, tabulae
 * delapsae */
interior vacuum
_ruinam_addere (
             constans Iugum* q,
              constans f32* v,
    constans SchistusVestis* vestis,
             StatuaStructor* structor)
{
              f32 pars = _maior(0.0f, _minor(1.0f, v[PAR_RUINA]));
    SchistusRuina ruina;

    ruina.secundum  = q->moles.secundum;
    ruina.tabula    = 1.2f + q->moles.alta * 0.14f;
    ruina.longa     = q->moles.longa * 0.72f;
    si (pars > 0.0f)
    {
        ruina.foras  = stereometria_scalare(q->moles.foras, -1.0f);
        ruina.pes    = stereometria_scalare(q->moles.foras,
            q->pes_frontis + 0.8f);
        ruina.alta   = q->moles.alta * 0.36f * pars;
        ruina.semen  = q->moles.petra.semen;
        (vacuum)schistus_ruinam_struere(&ruina, vestis, structor);
    }
    si (pars * q->lapsus > 0.0f)
    {
        ruina.foras  = q->moles.foras;
        ruina.pes    = stereometria_scalare(q->moles.foras,
            q->pes_clivi - q->moles.alta * 0.35f);
        ruina.alta   = q->moles.alta * 0.2f * pars * q->lapsus;
        ruina.semen  = q->moles.petra.semen + 7919u;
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
                 Iugum  q;
                   i32  triangula;
                   b32  bene;

    si (!structor || !_iugum_parare(&q, petitio))
    {
        redde NIHIL;
    }
    labor = piscina_generare_dynamicum("genitor_iugum_schisti",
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
genitor_iugum_schisti (vacuum)
{
    hic_manens constans Genitor IUGUM = {
        "iugum_schisti", "schist ridge: smooth ramp, broken side",
        PARAMETRA_IUGI, PROPRIA, _gignere, &SCHISTUS_FAMILIA,
        "6.1.1 lopsided ridge", VERUM
    };

    redde &IUGUM;
}
