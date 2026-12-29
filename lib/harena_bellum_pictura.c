/* harena_bellum_pictura.c - vide harena_bellum_pictura.h */

#include "harena_bellum_pictura.h"
#include "harena_lateris_formae.h"
#include "partes_hypogei.h"
#include "statua_structor.h"
#include "stereometria.h"
#include <math.h>
#include <string.h>

#define PI             3.14159265f
#define TEGULA         12.0f
#define TEGULAE_X      VI
#define TEGULAE_Z      III
#define TEGULAE_VARIAE III
#define RUPES_VARIAE   IV
#define ORNATUS_VARII  X
#define MURI_LATUS     6.0f
#define MURI_VARII     III
#define FLAMMARUM      XVI        /* explosiones simul visae */
#define FLAMMAE_GRADUS XX
#define FLAMMAE_FORMAE V
#define REPULSUS       0.16f      /* secundae */
#define REPAGULI_CASUS 0.7f
#define AUDITUR        13.0f
#define VIAE_PASSUS    1.5f

nomen structura {
    f32 x;
    f32 y;
    f32 z;
    i32 gradus;                   /* residui; 0: vacat */
} Flamma;

structura HarenaBellumPictura {
                  Piscina* piscina;       /* soli huius; NIHIL: nullum */
    constans HarenaBellum* b;
              HarenaForma  solum[TEGULAE_VARIAE];
              HarenaForma  rupes[RUPES_VARIAE];
              HarenaForma  muri[MURI_VARII];
              HarenaForma  ornatus[ORNATUS_VARII];
              HarenaForma  lapides;       /* tramitum */
              HarenaForma  basis[TURRIUM_GENERA][II];
              HarenaForma  caput[TURRIUM_GENERA][II];
              HarenaForma  res[TURRIUM_GENERA];
              HarenaForma  flammae[FLAMMAE_FORMAE];
              HarenaForma  signum;
              HarenaForma  crystallus[III];   /* quiescit, fulget,
                                               * laesum */
              HarenaForma  anulus[II];
              HarenaForma  repagulum;
              HarenaForma  repaguli_lux;
              HarenaForma  nidus;
              HarenaForma  scala;
              HarenaForma  lucerna;
                   Flamma  ardentes[FLAMMARUM];
                      i32  proxima;
};

interior StereometriaVector
_v (
    f32 x,
    f32 y,
    f32 z)
{
    redde stereometria_vector(x, y, z);
}


/* ==================================================
 * Formae
 * ================================================== */

interior b32
_partem (
    HarenaBellumPictura* p,
             PartesThema  thema,
             PartisForma  f,
             HarenaForma* forma)
{
    Statua* statua = partes_hypogei_struere(p->piscina, thema, &f);

    si (!statua)
    {
        redde FALSUM;
    }
    forma->statua    = statua;
    forma->matrices  = (StereometriaMatrix*)piscina_allocare_ordinatum(
        p->piscina, statua->nodorum * magnitudo(StereometriaMatrix),
        VIII);
    si (!forma->matrices)
    {
        redde FALSUM;
    }
    statua_positura(statua, -I, 0.0f, forma->matrices);
    redde VERUM;
}

interior b32
_campum_struere (
    HarenaBellumPictura* p,
            PartesThema  thema)
{
    hic_manens constans PartisGenus GENERA[ORNATUS_VARII] = {
        PARS_CRYSTALLI, PARS_FUNGI, PARS_FILICES, PARS_RUDERA,
        PARS_OSSA, PARS_CRYSTALLI, PARS_FUNGI, PARS_FILICES,
        PARS_RUDERA, PARS_STALAGMITAE
    };
    PartisForma f;
            b32 bene = VERUM;
            i32 k;

    per (k = ZEPHYRUM; k < TEGULAE_VARIAE && bene; k++)
    {
        f            = partes_hypogei_forma(PARS_SOLUM);
        f.longitudo  = (i32)(TEGULA * 4.0f);
        f.latitudo   = (i32)(TEGULA * 4.0f);
        f.varietas   = k;
        bene         = _partem(p, thema, f, &p->solum[k]);
    }
    per (k = ZEPHYRUM; k < RUPES_VARIAE && bene; k++)
    {
        f            = partes_hypogei_forma(PARS_MOLES);
        f.longitudo  = HARENA_RUPIS_LONGA;
        f.latitudo   = HARENA_RUPIS_LATA;
        f.summum     = HARENA_RUPIS_ALTA;
        f.varietas   = k;
        bene         = _partem(p, thema, f, &p->rupes[k]);
    }
    per (k = ZEPHYRUM; k < MURI_VARII && bene; k++)
    {
        f            = partes_hypogei_forma(PARS_MURUS);
        f.longitudo  = (i32)(MURI_LATUS * 4.0f);
        f.varietas   = k;
        bene         = _partem(p, thema, f, &p->muri[k]);
    }
    per (k = ZEPHYRUM; k < ORNATUS_VARII && bene; k++)
    {
        f           = partes_hypogei_forma(GENERA[k]);
        f.varietas  = k;
        bene        = _partem(p, thema, f, &p->ornatus[k]);
    }
    redde bene;
}

/* circulus aut quadrum planum lucens in solo */
interior vacuum
_anulum (
    StatuaStructor* s,
               s32  materia,
               f32  intus,
               f32  extra,
               f32  y)
{
    i32 k;

    per (k = ZEPHYRUM; k < XLVIII; k++)
    {
        f32 a  = 2.0f * PI * (f32)k / 48.0f;
        f32 b  = 2.0f * PI * ((f32)k + 0.72f) / 48.0f;
        f32 ca = (f32)cos((f64)a);
        f32 sa = (f32)sin((f64)a);
        f32 cb = (f32)cos((f64)b);
        f32 sb = (f32)sin((f64)b);

        statua_structor_triangulum(s, materia, _v(ca * intus, y, sa
            * intus), _v(ca * extra, y, sa * extra), _v(cb * extra, y,
            sb * extra), _v(0.0f, y - 5.0f, 0.0f), NIHIL);
        statua_structor_triangulum(s, materia, _v(ca * intus, y, sa
            * intus), _v(cb * extra, y, sb * extra), _v(cb * intus, y,
            sb * intus), _v(0.0f, y - 5.0f, 0.0f), NIHIL);
    }
}

/* turris: basis lapidea stat, caput ad hostem vertitur (+z ante).
 * SIMPLEX caerulea cum tubis geminis, DISPLODENS aurantia, brevis et
 * lata. Dormiens obscura est */
interior b32
_turrem_struere (
    HarenaBellumPictura* p,
            TurrisGenus  genus,
                    i32  vigil)
{
    b32 simplex  = genus == TURRIS_SIMPLEX;
    f32 r        = vigil ? (simplex ? 96.0f : 255.0f) : 104.0f;
    f32 g        = vigil ? (simplex ? 206.0f : 150.0f) : 110.0f;
    f32 b        = vigil ? (simplex ? 255.0f : 62.0f) : 120.0f;
    StatuaStructor* s = statua_structor_creare(p->piscina);
               s32 lapis;
               s32 margo;
               s32 lux;
               s32 metallum;
               i32 k;

    si (!s)
    {
        redde FALSUM;
    }
    lapis = statua_structor_materia(s, vigil ? 160.0f : 84.0f, vigil
        ? 162.0f : 86.0f, vigil ? 172.0f : 96.0f,
        FALSUM);
    margo = statua_structor_materia(s, vigil ? 112.0f : 62.0f, vigil
        ? 114.0f : 64.0f, vigil ? 128.0f : 74.0f,
        FALSUM);
    lux = statua_structor_materia(s, r, g, b, FALSUM);
    statua_structor_capsa(s, margo, _v(0.0f, 0.0f, 0.0f), _v(1.24f,
        0.2f, 1.24f));
    statua_structor_tubus(s, lapis, _v(0.0f, 0.2f, 0.0f), 0.52f,
        _v(0.0f, 0.98f, 0.0f), 0.42f, VIII, 0.0f, 1.0f, VERUM);
    statua_structor_tubus(s, margo, _v(0.0f, 0.98f, 0.0f), 0.54f,
        _v(0.0f, 1.12f, 0.0f), 0.54f, VIII, 0.0f, 1.0f, VERUM);
    per (k = ZEPHYRUM; k < IV; k++)
    {
        f32 a = (f32)k * PI * 0.5f;

        statua_structor_capsa(s, lux, _v(0.5f * (f32)sin((f64)a), 0.42f,
            0.5f * (f32)cos((f64)a)), _v(0.16f, 0.34f, 0.16f));
    }
    si (!harena_formam_finire(p->piscina, s, &p->basis[genus][vigil],
        vigil ? lux : -I))
    {
        redde FALSUM;
    }
    s         = statua_structor_creare(p->piscina);
    metallum  = statua_structor_materia(s, !vigil
        ? 66.0f : simplex ? 74.0f : 132.0f, !vigil ? 68.0f : simplex
        ? 104.0f : 78.0f, !vigil ? 78.0f : simplex ? 150.0f : 62.0f, FALSUM);
    lux = statua_structor_materia(s, r, g, b, FALSUM);
    si (simplex)
    {
        statua_structor_gleba(s, metallum, _v(0.0f, 0.24f, -0.06f),
            _v(0.38f, 0.3f, 0.42f), 0.0f, I);
        per (k = ZEPHYRUM; k < II; k++)
        {
            f32 x = k ? 0.17f : -0.17f;

            statua_structor_tubus(s, metallum, _v(x, 0.28f, 0.1f),
                0.1f, _v(x, 0.32f, 0.82f), 0.08f, VI, 0.0f, 1.0f,
                VERUM);
            statua_structor_tubus(s, lux, _v(x, 0.32f, 0.8f), 0.11f,
                _v(x, 0.325f, 0.92f), 0.11f, VI, 0.0f, 1.0f, VERUM);
        }
        statua_structor_capsa(s, lux, _v(0.0f, 0.44f, -0.1f), _v(0.16f,
            0.16f, 0.4f));
    }
    alioquin
    {
        statua_structor_gleba(s, metallum, _v(0.0f, 0.2f, -0.05f),
            _v(0.52f, 0.3f, 0.52f), 0.0f, II);
        statua_structor_tubus(s, metallum, _v(0.0f, 0.18f, -0.05f),
            0.34f, _v(0.0f, 0.82f, 0.46f), 0.29f, VIII, 0.0f, 1.0f,
            VERUM);
        statua_structor_tubus(s, lux, _v(0.0f, 0.76f, 0.415f), 0.35f,
            _v(0.0f, 0.88f, 0.51f), 0.35f, VIII, 0.0f, 1.0f, VERUM);
    }
    redde harena_formam_finire(p->piscina, s, &p->caput[genus][vigil],
        vigil ? lux : -I);
}

interior b32
_res_struere (
    HarenaBellumPictura* p)
{
    StatuaStructor* s = statua_structor_creare(p->piscina);
               s32  lux = statua_structor_materia(s, 150.0f, 230.0f,
                   255.0f, FALSUM);
               s32 ferrum;
               i32 k;

    statua_structor_tubus(s, lux, _v(0.0f, 0.12f, -0.42f), 0.03f,
        _v(0.0f, 0.12f, 0.24f), 0.11f, VI, 0.0f, 1.0f, VERUM);
    si (!harena_formam_finire(p->piscina, s, &p->res[TURRIS_SIMPLEX],
        lux))
    {
        redde FALSUM;
    }
    s       = statua_structor_creare(p->piscina);
    ferrum  = statua_structor_materia(s, 58.0f, 54.0f, 66.0f, FALSUM);
    lux     = statua_structor_materia(s, 255.0f, 168.0f, 60.0f, FALSUM);
    statua_structor_gleba(s, ferrum, _v(0.0f, 0.24f, 0.0f), _v(0.27f,
        0.27f, 0.27f), 0.0f, III);
    statua_structor_capsa(s, lux, _v(0.0f, 0.46f, 0.0f), _v(0.13f,
        0.17f, 0.13f));
    si (!harena_formam_finire(p->piscina, s, &p->res[TURRIS_DISPLODENS],
        lux))
    {
        redde FALSUM;
    }
    /* flamma crescit, deinde in anulum tenuatur */
    per (k = ZEPHYRUM; k < FLAMMAE_FORMAE; k++)
    {
        f32 t = ((f32)k + 1.0f) / (f32)FLAMMAE_FORMAE;

        s    = statua_structor_creare(p->piscina);
        lux  = statua_structor_materia(s, 255.0f, 226.0f - 90.0f * t,
            150.0f - 110.0f * t, FALSUM);
        _anulum(s, lux, 2.4f * t - 0.5f + 0.38f * t, 2.4f * t, 0.09f);
        si (k < III)
        {
            statua_structor_gleba(s, lux, _v(0.0f, 0.4f, 0.0f), _v(0.5f
                + 0.42f * (f32)k, 0.45f + 0.34f * (f32)k, 0.5f + 0.42f
                * (f32)k), 0.16f, k + V);
        }
        si (!harena_formam_finire(p->piscina, s, &p->flammae[k], lux))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

interior b32
_signum_struere (
    HarenaBellumPictura* p)
{
    hic_manens constans f32 COLOR[III][III] = {
        { 122.0f, 176.0f, 190.0f }, { 124.0f, 255.0f, 214.0f },
        { 255.0f, 120.0f, 96.0f }
    };
    StatuaStructor* s = statua_structor_creare(p->piscina);
               s32  lapis = statua_structor_materia(s, 168.0f,
                   174.0f, 186.0f,
        FALSUM);
               s32 margo = statua_structor_materia(s, 112.0f,
                   118.0f, 134.0f,
        FALSUM);
               s32 lux;
               i32 k;

    statua_structor_tubus(s, margo, _v(0.0f, 0.0f, 0.0f), 1.25f,
        _v(0.0f, 0.22f, 0.0f), 1.15f, XII, 0.0f, 1.0f, VERUM);
    statua_structor_tubus(s, lapis, _v(0.0f, 0.22f, 0.0f), 0.9f,
        _v(0.0f, 0.62f, 0.0f), 0.7f, VIII, 0.0f, 1.0f, VERUM);
    per (k = ZEPHYRUM; k < IV; k++)
    {
        f32 a = ((f32)k + 0.5f) * PI * 0.5f;
        f32 x = (f32)cos((f64)a);
        f32 z = (f32)sin((f64)a);

        statua_structor_tubus(s, lapis, _v(x * 0.95f, 0.1f, z * 0.95f),
            0.2f, _v(x * 0.8f, 1.7f, z * 0.8f), 0.07f, V, 0.0f, 1.0f,
            VERUM);
    }
    si (!harena_formam_finire(p->piscina, s, &p->signum, -I))
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < III; k++)
    {
        s    = statua_structor_creare(p->piscina);
        lux  = statua_structor_materia(s, COLOR[k][ZEPHYRUM],
            COLOR[k][I], COLOR[k][II], FALSUM);
        statua_structor_tubus(s, lux, _v(0.0f, 0.0f, 0.0f), 0.02f,
            _v(0.0f, 0.62f, 0.0f), 0.42f, VI, 0.0f, 1.0f, VERUM);
        statua_structor_tubus(s, lux, _v(0.0f, 0.62f, 0.0f), 0.42f,
            _v(0.0f, 1.55f, 0.0f), 0.02f, VI, 0.0f, 1.0f, VERUM);
        si (!harena_formam_finire(p->piscina, s, &p->crystallus[k],
            lux))
        {
            redde FALSUM;
        }
    }
    per (k = ZEPHYRUM; k < II; k++)
    {
        s    = statua_structor_creare(p->piscina);
        lux  = statua_structor_materia(s, COLOR[k][ZEPHYRUM] * 0.8f,
            COLOR[k][I] * 0.8f, COLOR[k][II] * 0.8f, FALSUM);
        _anulum(s, lux, HARENA_BELLI_AREA - 0.16f, HARENA_BELLI_AREA,
            0.05f);
        si (!harena_formam_finire(p->piscina, s, &p->anulus[k], lux))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

/* postes cum lineis lucentibus inter eos */
interior b32
_repagulum_struere (
    HarenaBellumPictura* p)
{
    StatuaStructor* s = statua_structor_creare(p->piscina);
               s32  lapis = statua_structor_materia(s, 120.0f,
                   126.0f, 142.0f,
        FALSUM);
               s32 lux;
               i32 k;

    statua_structor_capsa(s, lapis, _v(0.0f, 0.0f, 0.0f), _v(0.6f, 1.5f,
        0.6f));
    statua_structor_capsa(s, lapis, _v(0.0f, 1.5f, 0.0f), _v(0.76f,
        0.2f, 0.76f));
    si (!harena_formam_finire(p->piscina, s, &p->repagulum, -I))
    {
        redde FALSUM;
    }
    s    = statua_structor_creare(p->piscina);
    lux  = statua_structor_materia(s, 255.0f, 112.0f, 150.0f, FALSUM);
    per (k = ZEPHYRUM; k < III; k++)
    {
        statua_structor_capsa(s, lux, _v(0.0f, 0.3f + 0.45f * (f32)k,
            2.5f), _v(0.1f, 0.1f, 4.6f));
    }
    redde harena_formam_finire(p->piscina, s, &p->repaguli_lux, lux);
}

/* os unde turba exit, versus -x */
interior b32
_nidum_struere (
    HarenaBellumPictura* p)
{
    StatuaStructor* s = statua_structor_creare(p->piscina);
               s32  lapis = statua_structor_materia(s, 74.0f, 70.0f,
                   92.0f,
        FALSUM);
               s32 tenebra = statua_structor_materia(s, 26.0f, 12.0f,
                   38.0f, FALSUM);
               s32 lux = statua_structor_materia(s, 196.0f, 92.0f,
                   255.0f, FALSUM);
               i32 k;

    statua_structor_capsa(s, tenebra, _v(1.1f, 0.0f, 0.0f), _v(0.3f,
        2.0f, 2.6f));
    per (k = ZEPHYRUM; k < VII; k++)
    {
        f32 a = PI * (f32)k / 6.0f;
        f32 z = 1.7f * (f32)cos((f64)a);
        f32 y = 2.1f * (f32)sin((f64)a);

        statua_structor_gleba(s, lapis, _v(1.2f, y + 0.1f, z), _v(0.8f,
            0.62f, 0.62f), 0.2f, k + I);
        statua_structor_tubus(s, lux, _v(0.6f, y * 0.92f + 0.1f, z
            * 0.92f), 0.13f, _v(0.1f, y * 1.05f + 0.35f, z * 1.05f),
            0.015f, V, 0.0f, 1.0f, VERUM);
    }
    redde harena_formam_finire(p->piscina, s, &p->nidus, lux);
}

/* lapis planus: tramites eis signantur */
interior b32
_lapides_struere (
    HarenaBellumPictura* p)
{
    StatuaStructor* s = statua_structor_creare(p->piscina);
               s32  a = statua_structor_materia(s, 186.0f, 166.0f,
                   140.0f,
        FALSUM);
               s32 b = statua_structor_materia(s, 170.0f, 150.0f,
                   126.0f,
        FALSUM);

    statua_structor_capsa(s, a, _v(0.0f, 0.0f, 0.9f), _v(0.82f, 0.035f,
        0.6f));
    statua_structor_capsa(s, b, _v(0.3f, 0.0f, 0.1f), _v(0.6f, 0.03f,
        0.74f));
    statua_structor_capsa(s, a, _v(-0.2f, 0.0f, -0.8f), _v(0.74f,
        0.035f, 0.66f));
    redde harena_formam_finire(p->piscina, s, &p->lapides, -I);
}


/* ==================================================
 * Initium et finis
 * ================================================== */

HarenaBellumPictura*
harena_bellum_pictura_creare (
    Piscina* piscina)
{
    HarenaBellumPictura* p = (HarenaBellumPictura*)
        piscina_allocare_ordinatum(piscina, magnitudo(*p), VIII);

    si (p)
    {
        memset(p, ZEPHYRUM, magnitudo(*p));
    }
    redde p;
}

interior vacuum
_formas_dimittere (
           StatuaPictrix* sp,
    constans HarenaForma* formae,
                     i32  numerus)
{
    i32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        si (formae[k].statua)
        {
            statua_pictrix_dimittere(sp, formae[k].statua);
        }
    }
}

vacuum
harena_bellum_picturam_dimittere (
    HarenaBellumPictura* p,
          StatuaPictrix* pictrix)
{
    i32 k;

    si (!p->piscina)
    {
        redde;
    }
    _formas_dimittere(pictrix, p->solum, TEGULAE_VARIAE);
    _formas_dimittere(pictrix, p->rupes, RUPES_VARIAE);
    _formas_dimittere(pictrix, p->muri, MURI_VARII);
    _formas_dimittere(pictrix, p->ornatus, ORNATUS_VARII);
    _formas_dimittere(pictrix, &p->lapides, I);
    per (k = ZEPHYRUM; k < TURRIUM_GENERA; k++)
    {
        _formas_dimittere(pictrix, p->basis[k], II);
        _formas_dimittere(pictrix, p->caput[k], II);
    }
    _formas_dimittere(pictrix, p->res, TURRIUM_GENERA);
    _formas_dimittere(pictrix, p->flammae, FLAMMAE_FORMAE);
    _formas_dimittere(pictrix, &p->signum, I);
    _formas_dimittere(pictrix, p->crystallus, III);
    _formas_dimittere(pictrix, p->anulus, II);
    _formas_dimittere(pictrix, &p->repagulum, I);
    _formas_dimittere(pictrix, &p->repaguli_lux, I);
    _formas_dimittere(pictrix, &p->nidus, I);
    _formas_dimittere(pictrix, &p->scala, I);
    _formas_dimittere(pictrix, &p->lucerna, I);
    piscina_destruere(p->piscina);
    memset(p, ZEPHYRUM, magnitudo(*p));
}

b32
harena_bellum_picturam_incipere (
     HarenaBellumPictura* p,
           StatuaPictrix* pictrix,
   constans HarenaBellum* bellum)
{
    i32 altum = (i32)(bellum->profunditas > ZEPHYRUM
        ? bellum->profunditas : I);
    i32 pallium = altum / VI % HARENA_PALLIA;
    PartesThema thema = altum / VI % II ? PARTES_CAVERNA : PARTES_CELLA;
    StatuaStructor* s;
               b32  bene = VERUM;
               s32  lucens;
               i32  k;

    harena_bellum_picturam_dimittere(p, pictrix);
    p->piscina = piscina_generare_dynamicum("harena_bellum_pictura",
        M * M);
    si (!p->piscina)
    {
        redde FALSUM;
    }
    p->b = bellum;
    per (k = ZEPHYRUM; k < TURRIUM_GENERA * II && bene; k++)
    {
        bene = _turrem_struere(p, (TurrisGenus)(k / II), k % II);
    }
    s = statua_structor_creare(p->piscina);
    si (!bene || !s)
    {
        redde FALSUM;
    }
    lucens = harena_formam_scalae(s, pallium);
    redde harena_formam_finire(p->piscina, s, &p->scala, lucens)
        && _campum_struere(p, thema) && _res_struere(p)
        && _signum_struere(p)
        && _repagulum_struere(p)
        && _nidum_struere(p) && _lapides_struere(p)
        && harena_formam_lucernae(p->piscina, &p->lucerna, VERUM);
}


/* ==================================================
 * Gradus
 * ================================================== */

interior vacuum
_flammam_addere (
    HarenaBellumPictura* p,
                    f32  x,
                    f32  y,
                    f32  z)
{
    Flamma* f = &p->ardentes[p->proxima];

    p->proxima  = (p->proxima + I) % FLAMMARUM;
    f->x        = x;
    f->y        = y;
    f->z        = z;
    f->gradus   = FLAMMAE_GRADUS;
}

vacuum
harena_bellum_picturam_gradui (
    HarenaBellumPictura* p,
          HarenaPictura* pictura)
{
    constans HarenaBellum* b = p->b;
                      i32  k;

    si (!b)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < FLAMMARUM; k++)
    {
        p->ardentes[k].gradus -= p->ardentes[k].gradus ? I : ZEPHYRUM;
    }
    per (k = ZEPHYRUM; k < b->turres.missilia.eventuum; k++)
    {
        constans MissiliaEventus* e = &b->turres.missilia.eventus[k];

        si (e->genus != MISSILIA_EVENTUS_RUMPITUR)
        {
            perge;
        }
        si (e->vis > 1.0f)
        {
            _flammam_addere(p, e->x, e->y, e->z);
            harena_picturam_spargere(pictura, HARENA_FRUSTUM_FLAMMAE,
                e->x, e->y + 0.2f, e->z, X, 6.0f, 0.3f, 0.55f);
            harena_picturam_spargere(pictura, HARENA_FRUSTUM_PULVERIS,
                e->x, e->y + 0.2f, e->z, IV, 2.5f, 0.5f, 0.8f);
        }
        alioquin
        {
            harena_picturam_spargere(pictura,
                HARENA_FRUSTUM_SCINTILLAE, e->x, e->y + 0.1f, e->z, III,
                4.0f, 0.12f, 0.25f);
        }
    }
    per (k = ZEPHYRUM; k < b->caterva.eventuum; k++)
    {
        constans CatervaEventus* e = &b->caterva.eventus[k];

        si (e->genus == CATERVA_EVENTUS_IMPINGIT)
        {
            harena_picturam_spargere(pictura, HARENA_FRUSTUM_STELLAE,
                e->x, e->y + 0.6f, e->z, X, 7.0f, 0.22f, 0.45f);
            harena_picturam_quatere(pictura, 0.05f);
        }
        alioquin si (e->genus == CATERVA_EVENTUS_TRANSIIT)
        {
            harena_picturam_spargere(pictura, HARENA_FRUSTUM_PULVERIS,
                e->x, e->y + 0.3f, e->z, V, 2.0f, 0.45f, 0.6f);
        }
    }
    si (b->signum.eventus == PROPOSITUM_EVENTUS_CADIT)
    {
        harena_picturam_spargere(pictura, HARENA_FRUSTUM_LAPIDIS, 0.0f,
            1.4f, 0.0f, XXIV, 9.0f, 0.3f, 0.9f);
        harena_picturam_quatere(pictura, 0.25f);
    }
    si (b->signum.eventus == PROPOSITUM_EVENTUS_PERACTUM)
    {
        harena_picturam_spargere(pictura, HARENA_FRUSTUM_STELLAE, 0.0f,
            1.8f, 0.0f, XL, 11.0f, 0.26f, 1.0f);
        harena_picturam_quatere(pictura, 0.2f);
    }
}


/* ==================================================
 * Quadrum
 * ================================================== */

interior vacuum
_campum_locare (
    HarenaBellumPictura* p,
          StatuaLocatae* index)
{
    constans HarenaBellumCampus* c = &p->b->campus;
    i32 k;
    i32 j;

    per (k = ZEPHYRUM; k < TEGULAE_X; k++)
    {
        per (j = ZEPHYRUM; j < TEGULAE_Z; j++)
        {
            harena_formam_locare(index, &p->solum[(k * II + j)
                % TEGULAE_VARIAE], ((f32)k + 0.5f) * TEGULA
                - HARENA_BELLI_LONGUM, 0.0f, ((f32)j - 1.0f) * TEGULA,
                (f32)((k + j) % IV) * PI * 0.5f);
        }
        per (j = ZEPHYRUM; j < II; j++)
        {
            f32 x = ((f32)k + (j ? 0.75f : 0.25f)) * TEGULA
                - HARENA_BELLI_LONGUM;

            harena_formam_locare(index, &p->muri[(k + j) % MURI_VARII],
                x, 0.0f, -HARENA_BELLI_LATUM - 0.5f, 0.0f);
            harena_formam_locare(index, &p->muri[(k + j + I)
                % MURI_VARII], x, 0.0f, HARENA_BELLI_LATUM + 0.5f, PI);
        }
    }
    per (k = ZEPHYRUM; k < VI; k++)
    {
        f32 z = ((f32)k - 2.5f) * MURI_LATUS;

        harena_formam_locare(index, &p->muri[k % MURI_VARII],
            -HARENA_BELLI_LONGUM - 0.5f, 0.0f, z, PI * 0.5f);
        harena_formam_locare(index, &p->muri[(k + I) % MURI_VARII],
            HARENA_BELLI_LONGUM + 0.5f, 0.0f, z, -PI * 0.5f);
    }
    per (k = ZEPHYRUM; k < HARENA_BELLI_RUPES; k++)
    {
        harena_formam_locare(index, &p->rupes[c->rupes[k].varietas
            % RUPES_VARIAE], c->rupes[k].x, 0.0f, c->rupes[k].z, 0.0f);
    }
    per (k = ZEPHYRUM; k < c->ornatuum; k++)
    {
        harena_formam_locare(index, &p->ornatus[c->ornatus[k].varietas
            % ORNATUS_VARII], c->ornatus[k].x, 0.0f, c->ornatus[k].z,
            (f32)(c->ornatus[k].varietas % VII));
    }
    per (k = ZEPHYRUM; k < HARENA_BELLI_TRAMITES; k++)
    {
        constans Trames* t     = &c->tramites[k];
                    f32  summa = trames_longitudo(t);
                    f32  iter;

        per (iter = 1.0f, j = ZEPHYRUM; iter < summa - 1.0f;
            iter += VIAE_PASSUS, j++)
        {
            f32 x;
            f32 z;
            f32 post_x;
            f32 post_z;

            trames_locus(t, iter, j % II ? 0.3f : -0.3f, &x, &z);
            trames_locus(t, iter + 0.5f, j % II ? 0.3f : -0.3f, &post_x,
                &post_z);
            harena_formam_locare(index, &p->lapides, x, 0.0f, z,
                (f32)atan2((f64)(post_x - x), (f64)(post_z - z))
                + (f32)(j % III) * 0.4f);
        }
        harena_formam_locare(index, &p->nidus, HARENA_BELLI_NIDUS
            + 0.6f, 0.0f, t->z[ZEPHYRUM], 0.0f);
    }
    harena_formam_locare(index, &p->scala, HARENA_BELLI_SCALA, 0.0f,
        c->scala_z, -PI * 0.5f);
    per (k = ZEPHYRUM; k < II; k++)
    {
        harena_formam_locare(index, &p->lucerna, HARENA_BELLI_INITIUM
            - 0.8f, 0.0f, k ? 4.0f : -4.0f, 0.0f);
    }
}

interior vacuum
_turres_locare (
    HarenaBellumPictura* p,
          StatuaLocatae* index,
                    f32  pars)
{
    constans Turres* t = &p->b->turres;
                i32  k;

    per (k = ZEPHYRUM; k < t->numerus; k++)
    {
        constans Turris* s     = &t->singulae[k];
                    i32  vigil = s->vigil ? I : ZEPHYRUM;
                    f32  retro = s->iecit < REPULSUS
                        ? 0.16f * (1.0f - s->iecit / REPULSUS) : 0.0f;

        harena_formam_locare(index, &p->basis[s->genus][vigil], s->x,
            s->y, s->z, 0.0f);
        harena_formam_locare(index, &p->caput[s->genus][vigil], s->x
            - s->ante_x * retro, s->y + (vigil ? 1.12f : 1.0f), s->z
            - s->ante_z * retro, (f32)atan2((f64)s->ante_x,
            (f64)s->ante_z));
    }
    per (k = ZEPHYRUM; k < MISSILIA_MAXIMA; k++)
    {
        constans Missile* v = &t->missilia.volantia[k];

        si (v->adest)
        {
            harena_formam_locare(index, &p->res[v->forma.campi[
                IACTUS_AREA] > 1.0f ? TURRIS_DISPLODENS
                : TURRIS_SIMPLEX], v->prior_x + (v->x - v->prior_x)
                * pars, v->prior_y + (v->y - v->prior_y) * pars,
                v->prior_z + (v->z - v->prior_z) * pars,
                (f32)atan2((f64)v->vx, (f64)v->vz));
        }
    }
    per (k = ZEPHYRUM; k < FLAMMARUM; k++)
    {
        constans Flamma* f = &p->ardentes[k];

        si (f->gradus)
        {
            i32 j = (FLAMMAE_GRADUS - f->gradus) * FLAMMAE_FORMAE
                / FLAMMAE_GRADUS;

            harena_formam_locare(index, &p->flammae[j < FLAMMAE_FORMAE
                ? j : FLAMMAE_FORMAE - I], f->x, f->y, f->z, 0.0f);
        }
    }
}

interior vacuum
_signum_locare (
    HarenaBellumPictura* p,
          StatuaLocatae* index,
                    f32  mundi)
{
    constans HarenaBellum* b = p->b;
      constans Propositum* s = &b->signum;
                      b32  fulget  = s->phasis == PROPOSITUM_DEFENDITUR
                          || s->phasis == PROPOSITUM_PERACTUM;
                      i32  color = s->laesum < 0.15f ? II : fulget ? I
                          : ZEPHYRUM;
                      f32 lapsus = b->patet_tempus / REPAGULI_CASUS;
                      f32 z;

    harena_formam_locare(index, &p->signum, 0.0f, 0.0f, 0.0f, 0.0f);
    si (s->phasis != PROPOSITUM_CECIDIT)
    {
        harena_formam_locare(index, &p->crystallus[color], 0.0f, 0.95f
            + 0.1f * (f32)sin((f64)(mundi * 2.0f)), 0.0f, mundi
            * (fulget ? 2.0f : 0.6f));
    }
    si (s->phasis != PROPOSITUM_PERACTUM)
    {
        harena_formam_locare(index, &p->anulus[fulget && !s->desertum
            ? I : ZEPHYRUM], 0.0f, 0.0f, 0.0f, mundi * 0.15f);
    }
    lapsus = lapsus > 1.0f ? 1.0f : lapsus;
    per (z = -HARENA_BELLI_LATUM; z <= HARENA_BELLI_LATUM + 0.1f;
        z += 5.0f)
    {
        harena_formam_locare(index, &p->repagulum,
            HARENA_BELLI_REPAGULUM, -1.4f * lapsus, z, 0.0f);
        si (lapsus < 1.0f && z < HARENA_BELLI_LATUM - 1.0f)
        {
            harena_formam_locare(index, &p->repaguli_lux,
                HARENA_BELLI_REPAGULUM, -1.5f * lapsus, z, 0.0f);
        }
    }
}

vacuum
harena_bellum_locare (
    HarenaBellumPictura* p,
          StatuaLocatae* index,
                    f32  mundi,
                    f32  pars)
{
    si (!p->b)
    {
        redde;
    }
    _campum_locare(p, index);
    _turres_locare(p, index, pars);
    _signum_locare(p, index, mundi);
}

vacuum
harena_bellum_sonare (
    constans HarenaBellum* bellum,
              HarenaSonus* sonus)
{
    b32 rumpitur  = FALSUM;
    b32 iacitur   = FALSUM;
    i32 k;

    /* sonus quisque semel per gradum */
    per (k = ZEPHYRUM; k < bellum->turres.missilia.eventuum; k++)
    {
        constans MissiliaEventus* e =
            &bellum->turres.missilia.eventus[k];
        f32 d_x = e->x - bellum->lusor_x;
        f32 d_z = e->z - bellum->lusor_z;

        si (d_x * d_x + d_z * d_z < AUDITUR * AUDITUR)
        {
            rumpitur  = rumpitur || (e->genus
                == MISSILIA_EVENTUS_RUMPITUR && e->vis > 1.0f);
            iacitur   = iacitur || e->genus == MISSILIA_EVENTUS_IACTUM;
        }
    }
    si (rumpitur)
    {
        harena_sonum_rei(sonus, HARENA_SONUS_ACCENDITUR);
    }
    si (iacitur)
    {
        harena_sonum_rei(sonus, HARENA_SONUS_IACTUS);
    }
    si (bellum->excitata)
    {
        harena_sonum_rei(sonus, HARENA_SONUS_GERMINAT);
    }
    per (k = ZEPHYRUM; k < bellum->caterva.eventuum; k++)
    {
        si (bellum->caterva.eventus[k].genus
            == CATERVA_EVENTUS_IMPINGIT)
        {
            harena_sonum_rei(sonus, HARENA_SONUS_FRANGITUR);
            frange;
        }
    }
    si (   bellum->signum.eventus == PROPOSITUM_EVENTUS_PERACTUM
        || bellum->signum.eventus == PROPOSITUM_EVENTUS_INCIPIT)
    {
        harena_sonum_rei(sonus, HARENA_SONUS_EMPTIO);
    }
    si (bellum->signum.eventus == PROPOSITUM_EVENTUS_CADIT)
    {
        harena_sonum_rei(sonus, HARENA_SONUS_NEGAT);
    }
}
