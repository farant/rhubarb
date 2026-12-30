/* genitor_rupes_schisti.c - vide genitor_rupes_schisti.h */
#include "genitor_rupes_schisti.h"
#include "fixus.h"
#include "mathematica.h"
#include "schistus.h"
#include "schistus_moles.h"
#include "schistus_petra.h"
#include "schistus_ruina.h"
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

#define RIVUS_SINUS        541u
#define RIVUS_CULMINIS     547u

#define GRADUS_IN_RADIANTES  0.01745329252
#define DUO_PI               6.283185307179586

/* iuncturae transversae crebriores quam ceterae: gradus modici */
#define TRANSVERSA_PARS  0.65f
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
         SchistusMoles  moles;
                   f32  crassa;
                   f32  cursus;     /* foras per unitatem descensus */
                   f32  medium;     /* origo a crista, foras */
                   f32  flexus;     /* altitudo sinuum */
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

/*
 * quantum punctum mundi EXTRA corpus rupis sit (negativum: intus).
 * Frons recta aut clivus; sinus et columnae lente per murum
 */
interior f32
_extra (
       constans vacuum* contextus,
    StereometriaVector  p,
                   s32  fasciculus)
{
    constans Rupes* r = (constans Rupes*)contextus;
    f32 l     = stereometria_productum(p, r->moles.secundum);
    f32 w     = stereometria_productum(p, r->moles.foras) + r->medium;
    f32 pars  = l < 0.0f ? -l / r->moles.longa : l / r->moles.longa;
    f64 phasis = DUO_PI * (f64)schistus_petrae_fortuna(&r->moles.petra,
        ZEPHYRUM, ZEPHYRUM, RIVUS_SINUS);
    f32 alta;
    f32 frons;

    (vacuum)fasciculus;
    /* culmen: ad fines et passim humilius */
    alta = r->moles.alta * (1.0f - 0.3f * _gradatio(0.6f, 1.0f, pars))
        - r->moles.alta * 0.06f * (1.0f + (f32)mathematica_sinus(
            (f64)l * 0.31 + phasis * 1.7)) * r->moles.fractura;
    frons = (r->moles.alta - p.y) * r->cursus + r->flexus
        * (f32)(0.6 * mathematica_sinus((f64)l * 0.42 + phasis)
            + 0.4 * mathematica_sinus((f64)l * 0.97 + phasis * 2.3))
        - r->moles.alta * 0.12f * _gradatio(0.75f, 1.0f, pars);
    /* distantia vera a fronte inclinata */
    frons = (w - frons) / (1.0f + 0.5f * r->cursus * r->cursus
        / (1.0f + 0.5f * r->cursus));
    redde _maior(_maior(frons, p.y - alta), _maior(-r->crassa - w,
        (pars - 1.0f) * r->moles.longa));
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
    si (!schistus_petram_parare(r->familia, petitio->semen, &r->moles.petra))
    {
        redde FALSUM;
    }
    mathematica_sinus_cosinus((f64)(v[SCHISTUS_DIRECTIO] + 90.0f)
        * GRADUS_IN_RADIANTES, &sinus, &cosinus);
    r->moles.foras       = stereometria_vector((f32)cosinus, 0.0f,
        (f32)sinus);
    r->moles.secundum    = stereometria_vector((f32)sinus, 0.0f,
        -(f32)cosinus);
    r->moles.longa       = schistus_unitates(v[PAR_LONGITUDO]) * 0.5f;
    r->moles.alta        = schistus_unitates(v[PAR_ALTITUDO]);
    r->crassa      = schistus_unitates(v[PAR_CRASSITUDO]);
    r->moles.fractura    = _maior(0.0f, _minor(1.0f, v[PAR_FRACTURA]));
    r->moles.transversa  = r->moles.petra.campus.spatium * TRANSVERSA_PARS;
    /* frons petita; sed ubi laminae foras cadunt et lapsui satis
     * arduae sunt, clivus lamina ipsa est */
    mathematica_sinus_cosinus((f64)_maior(45.0f, _minor(90.0f,
        v[PAR_CLIVUS])) * GRADUS_IN_RADIANTES, &sinus, &cosinus);
    recta   = (f32)(cosinus / sinus);
    lapsa   = r->moles.petra.campus.cosinus / _maior(0.3f,
        r->moles.petra.campus.sinus);
    mathematica_sinus_cosinus((f64)nutus * GRADUS_IN_RADIANTES, &sinus,
        &cosinus);
    labens = _gradatio(0.35f, 0.85f, (f32)cosinus)
        * _gradatio(0.36f, 0.53f, r->moles.petra.campus.sinus);
    r->cursus  = recta + _maior(0.0f, lapsa - recta) * labens;
    r->flexus  = _maior(0.0f, _minor(1.0f, v[PAR_SINUS])) * 1.8f
        * (1.0f - labens);
    r->medium       = (r->moles.alta * r->cursus - r->crassa) * 0.5f;
    r->moles.fines[ZEPHYRUM]  = -r->crassa - r->medium;
    r->moles.fines[I]         = r->moles.alta * r->cursus + r->flexus
        - r->medium;
    r->moles.folia            = v[PAR_FOLIA];
    r->moles.commissurae      = v[PAR_COMMISSURAE];
    r->moles.cella            = v[PAR_CELLA];
    r->moles.extra            = _extra;
    r->moles.contextus        = r;
    r->moles.petra.longa  = r->moles.longa + r->moles.alta;
    redde VERUM;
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
    ruina.pes = stereometria_scalare(r->moles.foras, r->moles.alta * r->cursus
        - r->medium - 0.6f - r->moles.alta * r->cursus * 0.3f * pars
            * _gradatio(0.4f, 0.9f, r->cursus));
    ruina.secundum  = r->moles.secundum;
    ruina.foras     = r->moles.foras;
    ruina.longa     = r->moles.longa * 0.97f;
    ruina.alta      = r->moles.alta * 0.42f * pars;
    ruina.tabula    = schistus_unitates(_maior(1.0f,
        r->v[PAR_TABULA]));
    ruina.semen     = r->moles.petra.semen;
    (vacuum)schistus_ruinam_struere(&ruina, vestis, structor);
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
                 Rupes  r;
                   i32  triangula;
                   b32  bene;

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
    bene = schistus_molem_sculpere(&r.moles, labor, &anguli, &triangula)
        && schistus_vestem_parare(&r.moles.petra,
                !(r.v[PAR_VESTIS] >= 0.5f), structor, labor, &vestis);
    si (bene)
    {
        schistus_petram_pingere(&r.moles.petra, &vestis, structor, anguli,
            triangula, r.moles.primus, r.moles.ultimus);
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
