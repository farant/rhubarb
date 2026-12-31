/* probatio_genitor.c - Genitor: structor statuae, petitio et fines,
 * tempora anni, index genitorum, betula.
 *
 * Structor: triangula, ordo verticum ex puncto 'intus', partes per
 * materiam, tubus, gleba. Genitor: valores coacti, tempus involutum,
 * pondera temporum. Betula: determinata; semen et parametra figuram
 * mutant; tempus folia sola mutat. */

#include "latina.h"
#include "credo.h"
#include "piscina.h"
#include "statua.h"
#include "statua_structor.h"
#include "genitor.h"
#include "genitores.h"
#include "genitores_ordinarii.h"
#include "genitor_betula.h"
#include "genitor_acer.h"
#include "genitor_conifera.h"
#include "genitor_lapis.h"
#include "genitor_granitum.h"
#include "genitor_saxum.h"
#include "genitor_scopulus.h"
#include "genitor_cautes.h"
#include "stereometria.h"
#include "granitum.h"
#include "granitum_superficies.h"
#include "granitum_campus.h"
#include "granitum_iuncturae.h"
#include "fixus.h"
#include <math.h>
#include "textura_genita.h"
#include <stdio.h>
#include <string.h>

/* index probationis: genitores domus; ante sectionem impletur */
hic_manens Genitores index_domus;

interior vacuum
_genitores_parare (
    CredoContextus* c)
{
    (vacuum)c;
    genitores_initiare(&index_domus);
    (vacuum)genitores_ordinarios_addere(&index_domus);
}

interior Piscina*
_piscina (vacuum)
{
    redde piscina_generare_dynamicum("probatio_genitor",
        (memoriae_index)IV * MXXIV * MXXIV);
}

/* summa y maxima verticum partis cuius materia data est; -1000 si
 * pars nulla */
interior f32
_summum_materiae (
    constans Statua* s,
                s32  materia)
{
    f32 summum = -1000.0f;
    i32 p;
    i32 k;

    per (p = ZEPHYRUM; p < s->partium; p++)
    {
        si (s->partes[p].materia != materia)
        {
            perge;
        }
        per (k = ZEPHYRUM; k < s->partes[p].indicum; k++)
        {
            i32 v = s->indices[s->partes[p].index_primus + k];

            si (s->positiones[v * III + I] > summum)
            {
                summum = s->positiones[v * III + I];
            }
        }
    }
    redde summum;
}

/* area media triangulorum materiae datae; 0 si nulla */
interior f32
_area_media (
    constans Statua* s,
                s32  materia)
{
    f32 summa    = 0.0f;
    i32 numerus  = ZEPHYRUM;
    i32 p;
    i32 k;

    per (p = ZEPHYRUM; p < s->partium; p++)
    {
        si (s->partes[p].materia != materia)
        {
            perge;
        }
        per (k = ZEPHYRUM; k + II < s->partes[p].indicum; k += III)
        {
            constans f32* a = s->positiones
                + s->indices[s->partes[p].index_primus + k] * III;
            constans f32* b = s->positiones
                + s->indices[s->partes[p].index_primus + k + I] * III;
            constans f32* d = s->positiones
                + s->indices[s->partes[p].index_primus + k + II]
                    * III;

            summa += 0.5f * stereometria_longitudo(stereometria_crux(
                stereometria_vector(b[ZEPHYRUM] - a[ZEPHYRUM],
                    b[I] - a[I], b[II] - a[II]),
                stereometria_vector(d[ZEPHYRUM] - a[ZEPHYRUM],
                    d[I] - a[I], d[II] - a[II])));
            numerus++;
        }
    }
    redde numerus > ZEPHYRUM ? summa / (f32)numerus : 0.0f;
}

/* y minima verticum omnium */
interior f32
_imum (
    constans Statua* s)
{
    f32 imum = 1000.0f;
    i32 k;

    per (k = ZEPHYRUM; k < s->verticum; k++)
    {
        si (s->positiones[k * III + I] < imum)
        {
            imum = s->positiones[k * III + I];
        }
    }
    redde imum;
}

/* triangula partis cuius materia data est */
interior i32
_triangula_materiae (
    constans Statua* s,
                s32  materia)
{
    i32 numerus = ZEPHYRUM;
    i32 p;

    per (p = ZEPHYRUM; p < s->partium; p++)
    {
        si (s->partes[p].materia == materia)
        {
            numerus += s->partes[p].indicum / III;
        }
    }
    redde numerus;
}

interior b32
_statuae_aequales (
    constans Statua* a,
    constans Statua* b)
{
    redde a->verticum == b->verticum && a->indicum == b->indicum
        && memcmp(a->positiones, b->positiones,
            (memoriae_index)a->verticum * III * magnitudo(f32))
            == ZEPHYRUM
        && memcmp(a->coordinatae, b->coordinatae,
            (memoriae_index)a->verticum * II * magnitudo(f32))
            == ZEPHYRUM;
}

interior vacuum
_sectio_structor (
    CredoContextus* c)
{
               Piscina* piscina  = _piscina();
        StatuaStructor* s        = statua_structor_creare(piscina);
                Statua* statua;
                   s32  rubra;
                   s32  vacua;
                   s32  viridis;
                   f32  coordinatae[VI];
    StereometriaVector  a = stereometria_vector(0.0f, 0.0f, 0.0f);
    StereometriaVector  b = stereometria_vector(1.0f, 0.0f, 0.0f);
    StereometriaVector  d = stereometria_vector(0.0f, 0.0f, 1.0f);

    (vacuum)c;
    CREDO_VERUM (s != NIHIL);
    CREDO_VERUM (statua_structor_creare(NIHIL) == NIHIL);
    CREDO_VERUM (statua_structor_finire(s) == NIHIL);
    rubra    = statua_structor_materia(s, 255.0f, 0.0f, 0.0f, FALSUM);
    vacua    = statua_structor_materia(s, 0.0f, 0.0f, 255.0f, FALSUM);
    viridis  = statua_structor_materia(s, 0.0f, 255.0f, 0.0f, VERUM);
    CREDO_AEQUALIS_S32 (rubra, ZEPHYRUM);
    CREDO_AEQUALIS_S32 (viridis, II);
    CREDO_AEQUALIS_S32 (statua_structor_materia(NIHIL, 1.0f, 1.0f,
        1.0f, FALSUM), -I);
    /* nitor et metallum: coguntur; materia extra fines recusatur */
    CREDO_VERUM (statua_structor_materiam_polire(s, viridis, 0.75f,
        0.25f));
    CREDO_VERUM (statua_structor_materiam_polire(s, vacua, 3.0f,
        -1.0f));
    CREDO_FALSUM (statua_structor_materiam_polire(s, III, 0.5f, 0.5f));
    CREDO_FALSUM (statua_structor_materiam_polire(s, -I, 0.5f, 0.5f));
    CREDO_FALSUM (statua_structor_materiam_polire(NIHIL, rubra, 0.5f,
        0.5f));
    /* materia proiecta: tegula positiva; prava recusantur */
    CREDO_VERUM (statua_structor_materiam_proicere(s, rubra, 2.5f));
    CREDO_FALSUM (statua_structor_materiam_proicere(s, rubra, 0.0f));
    CREDO_FALSUM (statua_structor_materiam_proicere(s, rubra, -1.0f));
    CREDO_FALSUM (statua_structor_materiam_proicere(s, III, 1.0f));
    CREDO_FALSUM (statua_structor_materiam_proicere(s, -I, 1.0f));
    CREDO_FALSUM (statua_structor_materiam_proicere(NIHIL, rubra,
        1.0f));
    /* mixtio mensurarum: materiae proiectae solum, ratio maior uno */
    CREDO_FALSUM (statua_structor_materiam_miscere(s, rubra + I,
        4.0f));
    CREDO_VERUM (statua_structor_materiam_miscere(s, rubra, 4.5f));
    CREDO_FALSUM (statua_structor_materiam_miscere(s, rubra, 1.0f));
    CREDO_FALSUM (statua_structor_materiam_miscere(s, rubra,
        2000.0f));
    CREDO_FALSUM (statua_structor_materiam_miscere(s, III, 4.0f));
    CREDO_FALSUM (statua_structor_materiam_miscere(NIHIL, rubra,
        4.0f));
    /* nix: omnis materia structoris nivalis; tolli et reddi potest */
    CREDO_VERUM (statua_structor_materia_nivalis(s, rubra, FALSUM));
    CREDO_VERUM (statua_structor_materia_nivalis(s, I, FALSUM));
    CREDO_VERUM (statua_structor_materia_nivalis(s, I, VERUM));
    CREDO_FALSUM (statua_structor_materia_nivalis(s, III, VERUM));
    CREDO_FALSUM (statua_structor_materia_nivalis(NIHIL, rubra,
        VERUM));
    CREDO_VERUM (statua_structor_materiam_ventilare(s, rubra, 1.0f,
        0.5f));
    CREDO_VERUM (statua_structor_materiam_ventilare(s, I, -2.0f,
        -1.0f));
    CREDO_FALSUM (statua_structor_materiam_ventilare(s, III, 1.0f,
        1.0f));
    CREDO_FALSUM (statua_structor_materiam_ventilare(NIHIL, rubra, 1.0f,
        1.0f));
    /* tempestas: materiae proiectae solum, vis in (0, 1] */
    CREDO_FALSUM (statua_structor_materiae_tempestatem(s, rubra + I,
        0.5f));
    CREDO_VERUM (statua_structor_materiae_tempestatem(s, rubra,
        0.5f));
    CREDO_FALSUM (statua_structor_materiae_tempestatem(s, rubra,
        0.0f));
    CREDO_FALSUM (statua_structor_materiae_tempestatem(s, rubra,
        1.5f));
    CREDO_FALSUM (statua_structor_materiae_tempestatem(s, III,
        0.5f));
    CREDO_FALSUM (statua_structor_materiae_tempestatem(NIHIL, rubra,
        0.5f));

    /* intus SUB triangulo: normalis sursum, ordo verticum mutatur
     * (a b d normalem deorsum haberet) et coordinatae cum
     * verticibus eunt */
    coordinatae[ZEPHYRUM]  = 0.1f;
    coordinatae[I]         = 0.2f;
    coordinatae[II]        = 0.3f;
    coordinatae[III]       = 0.4f;
    coordinatae[IV]        = 0.5f;
    coordinatae[V]         = 0.6f;
    statua_structor_triangulum(s, viridis, a, b, d,
        stereometria_vector(0.0f, -1.0f, 0.0f), coordinatae);
    /* intus SUPER: normalis deorsum, ordo manet */
    statua_structor_triangulum(s, rubra, a, b, d,
        stereometria_vector(0.0f, 1.0f, 0.0f), coordinatae);
    CREDO_AEQUALIS_S32 ((s32)statua_structor_triangula(s), II);
    /* sine area, materia ignota, structor NIHIL: nihil fit */
    statua_structor_triangulum(s, rubra, a, a, b, d, NIHIL);
    statua_structor_triangulum(s, VII, a, b, d, a, NIHIL);
    statua_structor_triangulum(s, -I, a, b, d, a, NIHIL);
    statua_structor_triangulum(NIHIL, rubra, a, b, d, a, NIHIL);
    CREDO_AEQUALIS_S32 ((s32)statua_structor_triangula(s), II);
    CREDO_AEQUALIS_S32 ((s32)statua_structor_triangula(NIHIL),
        ZEPHYRUM);

    statua = statua_structor_finire(s);
    CREDO_VERUM (statua != NIHIL);
    CREDO_AEQUALIS_S32 ((s32)statua->verticum, VI);
    CREDO_AEQUALIS_S32 ((s32)statua->nodorum, I);
    CREDO_AEQUALIS_S32 ((s32)statua->retium, I);
    CREDO_VERUM (statua->unitates_mundi);
    /* materia sine triangulis partem non habet; ordo materiarum */
    CREDO_AEQUALIS_S32 ((s32)statua->partium, II);
    CREDO_AEQUALIS_S32 ((s32)statua->materiarum, III);
    CREDO_AEQUALIS_S32 (statua->partes[ZEPHYRUM].materia, rubra);
    /* materia proiecta: tegula data, utrimque repetens */
    CREDO_F32_PROXIMUS (statua->materiae[rubra].proiecta, 2.5f,
        0.0001f);
    /* nix: rubra sublata, I reddita, II ut creata */
    CREDO_FALSUM (statua->materiae[rubra].nivalis);
    CREDO_VERUM (statua->materiae[I].nivalis);
    CREDO_VERUM (statua->materiae[II].nivalis);
    CREDO_VERUM (statua->materiae[rubra].ventosa == 1.0f
        && statua->materiae[rubra].tremula == 0.5f);
    CREDO_VERUM (statua->materiae[I].ventosa == 0.0f
        && statua->materiae[I].tremula == 0.0f);
    CREDO_VERUM (statua->materiae[II].ventosa == 0.0f);
    CREDO_F32_PROXIMUS (statua->materiae[rubra].mixtio, 4.5f,
        0.0001f);
    CREDO_VERUM (statua->materiae[rubra].repetit_s
        && statua->materiae[rubra].repetit_t);
    CREDO_AEQUALIS_S32 (statua->partes[I].materia, viridis);
    CREDO_AEQUALIS_S32 ((s32)statua->partes[I].index_primus, III);
    CREDO_AEQUALIS_S32 ((s32)_triangula_materiae(statua, vacua),
        ZEPHYRUM);
    /* rubra: normalis deorsum, vertex secundus b */
    CREDO_F32_PROXIMUS (statua->normales[I], -1.0f, 0.0001f);
    CREDO_F32_PROXIMUS (statua->positiones[III], 1.0f, 0.0001f);
    CREDO_F32_PROXIMUS (statua->coordinatae[II], 0.3f, 0.0001f);
    /* viridis: normalis sursum, vertex secundus d, coordinatae
     * eius */
    CREDO_F32_PROXIMUS (statua->normales[III * III + I], 1.0f,
        0.0001f);
    CREDO_F32_PROXIMUS (statua->positiones[IV * III + II], 1.0f,
        0.0001f);
    CREDO_F32_PROXIMUS (statua->coordinatae[IV * II], 0.5f, 0.0001f);
    CREDO_F32_PROXIMUS (statua->coordinatae[IV * II + I], 0.6f,
        0.0001f);
    /* colores lineares; bilateralis servatur */
    CREDO_F32_PROXIMUS (statua->materiae[rubra].color[ZEPHYRUM], 1.0f,
        0.0001f);
    CREDO_F32_PROXIMUS (statua->materiae[rubra].color[I], 0.0f,
        0.0001f);
    CREDO_VERUM (statua->materiae[viridis].bilateralis);
    CREDO_VERUM (statua->materiae[viridis].nitor == 0.75f);
    CREDO_VERUM (statua->materiae[viridis].metallum == 0.25f);
    CREDO_VERUM (statua->materiae[rubra].nitor == 0.0f);
    CREDO_VERUM (statua->materiae[vacua].nitor == 1.0f);
    CREDO_VERUM (statua->materiae[vacua].metallum == 0.0f);
    CREDO_VERUM (statua->materiae[rubra].metallum == 0.0f);
    CREDO_FALSUM (statua->materiae[rubra].bilateralis);
    piscina_destruere(piscina);
}

interior vacuum
_sectio_figurae (
    CredoContextus* c)
{
           Piscina* piscina  = _piscina();
    StatuaStructor* s        = statua_structor_creare(piscina);
            Statua* statua;
             Imago  imago;
                i8  pixela[XVI];
               s32  cortex;
               s32  folia;
               i32  k;
               f32  maximum = 0.0f;

    (vacuum)c;
    memset(pixela, 200, magnitudo(pixela));
    imago.pixela = pixela;
    imago.latitudo = II;
    imago.altitudo = II;
    cortex = statua_structor_materia_texturae(s, &imago);
    folia = statua_structor_materia(s, 10.0f, 200.0f, 10.0f, FALSUM);
    CREDO_AEQUALIS_S32 (cortex, ZEPHYRUM);
    /* tabulae: materiae sine textura utrimque repetunt; obscuratio
     * cogitur; argumenta prava recusantur */
    CREDO_VERUM (statua_structor_tabulam_normalium(s, folia, &imago,
        0.5f));
    CREDO_VERUM (statua_structor_tabulam_physicam(s, folia, &imago,
        7.0f));
    CREDO_VERUM (statua_structor_tabulam_physicam(s, cortex, &imago,
        0.25f));
    CREDO_FALSUM (statua_structor_tabulam_normalium(s, IX, &imago,
        1.0f));
    CREDO_FALSUM (statua_structor_tabulam_normalium(s, folia, NIHIL,
        1.0f));
    CREDO_FALSUM (statua_structor_tabulam_physicam(NIHIL, folia,
        &imago, 1.0f));
    CREDO_AEQUALIS_S32 (statua_structor_materia_texturae(s, NIHIL),
        -I);
    imago.latitudo = ZEPHYRUM;
    CREDO_AEQUALIS_S32 (statua_structor_materia_texturae(s, &imago),
        -I);

    /* tubus VI laterum clausus: XII latera et VI operculi */
    statua_structor_tubus(s, cortex,
        stereometria_vector(0.0f, 0.0f, 0.0f), 1.0f,
        stereometria_vector(0.0f, 4.0f, 0.0f), 0.5f, VI, 1.0f, 0.0f,
        VERUM);
    CREDO_AEQUALIS_S32 ((s32)statua_structor_triangula(s), XVIII);
    /* conus (radius finis nullus): VI tantum, latera altera sine
     * area sunt */
    statua_structor_tubus(s, cortex,
        stereometria_vector(5.0f, 0.0f, 0.0f), 1.0f,
        stereometria_vector(5.0f, 2.0f, 0.0f), 0.0f, VI, 0.0f, 1.0f,
        VERUM);
    CREDO_AEQUALIS_S32 ((s32)statua_structor_triangula(s), XXIV);
    /* prava: longitudo nulla, latera extra fines, radii nulli */
    statua_structor_tubus(s, cortex,
        stereometria_vector(0.0f, 0.0f, 0.0f), 1.0f,
        stereometria_vector(0.0f, 0.0f, 0.0f), 1.0f, VI, 0.0f, 1.0f,
        FALSUM);
    statua_structor_tubus(s, cortex,
        stereometria_vector(0.0f, 0.0f, 0.0f), 1.0f,
        stereometria_vector(0.0f, 1.0f, 0.0f), 1.0f, II, 0.0f, 1.0f,
        FALSUM);
    statua_structor_tubus(s, cortex,
        stereometria_vector(0.0f, 0.0f, 0.0f), 0.0f,
        stereometria_vector(0.0f, 1.0f, 0.0f), 0.0f, VI, 0.0f, 1.0f,
        FALSUM);
    CREDO_AEQUALIS_S32 ((s32)statua_structor_triangula(s), XXIV);

    /* gleba: XX triangula intra radium (asperitas 0: in sphaera) */
    statua_structor_gleba(s, folia,
        stereometria_vector(0.0f, 10.0f, 0.0f),
        stereometria_vector(2.0f, 2.0f, 2.0f), 0.0f, VII);
    CREDO_AEQUALIS_S32 ((s32)statua_structor_triangula(s), XLIV);
    statua_structor_gleba(s, folia,
        stereometria_vector(0.0f, 10.0f, 0.0f),
        stereometria_vector(2.0f, 0.0f, 2.0f), 0.0f, VII);
    CREDO_AEQUALIS_S32 ((s32)statua_structor_triangula(s), XLIV);

    statua = statua_structor_finire(s);
    CREDO_VERUM (statua != NIHIL);
    CREDO_AEQUALIS_S32 ((s32)statua->texturarum, IV);
    CREDO_AEQUALIS_I32 (statua->materiae[folia].tabula_normalium, II);
    CREDO_VERUM (statua->materiae[folia].vis_normalium == 0.5f);
    CREDO_AEQUALIS_I32 (statua->materiae[folia].tabula_physica, III);
    CREDO_VERUM (statua->materiae[folia].obscuratio == 1.0f);
    CREDO_VERUM (statua->materiae[folia].repetit_s);
    CREDO_VERUM (statua->materiae[folia].repetit_t);
    CREDO_AEQUALIS_S32 (statua->materiae[folia].textura, -I);
    CREDO_AEQUALIS_I32 (statua->materiae[cortex].tabula_physica, IV);
    CREDO_AEQUALIS_I32 (statua->materiae[cortex].tabula_normalium,
        ZEPHYRUM);
    CREDO_VERUM (statua->materiae[cortex].obscuratio == 0.25f);
    CREDO_AEQUALIS_S32 ((s32)statua->texturae[II].pixela[V], 200);
    CREDO_AEQUALIS_S32 (statua->materiae[cortex].textura, ZEPHYRUM);
    CREDO_VERUM (statua->materiae[cortex].repetit_s);
    /* imago transcripta, non mutuata */
    CREDO_VERUM (statua->texturae[ZEPHYRUM].pixela != pixela);
    CREDO_AEQUALIS_S32 ((s32)statua->texturae[ZEPHYRUM].pixela[V],
        200);
    CREDO_AEQUALIS_S32 ((s32)_triangula_materiae(statua, folia),
        XX);
    /* tubus: summum in fine b; t in fine a datum (1.0) */
    CREDO_F32_PROXIMUS (statua->coordinatae[I], 1.0f, 0.0001f);
    per (k = statua->partes[I].index_primus;
        k < statua->partes[I].index_primus + statua->partes[I].indicum;
        k++)
    {
        f32 x = statua->positiones[k * III];
        f32 y = statua->positiones[k * III + I] - 10.0f;
        f32 z = statua->positiones[k * III + II];
        f32 r = x * x + y * y + z * z;

        si (r > maximum)
        {
            maximum = r;
        }
        /* facies a centro aversa */
        CREDO_VERUM (statua->normales[k * III] * x
            + statua->normales[k * III + I] * y
            + statua->normales[k * III + II] * z > 0.0f);
    }
    CREDO_F32_PROXIMUS (maximum, 4.0f, 0.01f);
    piscina_destruere(piscina);
}

interior Statua*
_nihil_gignit (
    constans GenitorPetitio* petitio,
                    Piscina* piscina)
{
    (vacuum)petitio;
    (vacuum)piscina;
    redde NIHIL;
}

interior vacuum
_sectio_petitio (
    CredoContextus* c)
{
    hic_manens constans GenitorParametrum PARAMETRA[II] = {
        { "primum", "first", 1.0f, 5.0f, 2.0f, 0.5f },
        { "alterum", "second", -1.0f, 1.0f, 0.0f, 0.25f }
    };
           Genitor g;
    GenitorPetitio p;
               f32 pondera[IV];
               f32 nullus = 0.0f;

    (vacuum)c;
    g.titulus       = "proba";
    g.descriptio    = "test";
    g.parametra     = PARAMETRA;
    g.parametrorum  = II;
    g.functio       = _nihil_gignit;
    g.familia       = NIHIL;
    g.coetus        = NIHIL;
    memset(&p, 0x7f, magnitudo(p));
    genitor_petitio_ordinaria(&g, &p);
    CREDO_F32_PROXIMUS (p.valores[ZEPHYRUM], 2.0f, 0.0001f);
    CREDO_F32_PROXIMUS (p.valores[I], 0.0f, 0.0001f);
    CREDO_AEQUALIS_S32 ((s32)p.semen, ZEPHYRUM);
    CREDO_F32_PROXIMUS (p.tempus_anni, GENITOR_AESTAS, 0.0001f);
    genitor_petitio_ordinaria(NIHIL, &p);
    genitor_petitio_ordinaria(&g, NIHIL);

    CREDO_AEQUALIS_S32 (genitor_parametrum_invenire(&g, "alterum"),
        I);
    CREDO_AEQUALIS_S32 (genitor_parametrum_invenire(&g, "tertium"),
        -I);
    CREDO_AEQUALIS_S32 (genitor_parametrum_invenire(&g, NIHIL), -I);
    CREDO_AEQUALIS_S32 (genitor_parametrum_invenire(NIHIL, "primum"),
        -I);

    /* valores intra fines coguntur */
    CREDO_VERUM (genitor_valorem_ponere(&g, &p, ZEPHYRUM, 3.5f));
    CREDO_F32_PROXIMUS (p.valores[ZEPHYRUM], 3.5f, 0.0001f);
    CREDO_VERUM (genitor_valorem_ponere(&g, &p, ZEPHYRUM, 99.0f));
    CREDO_F32_PROXIMUS (p.valores[ZEPHYRUM], 5.0f, 0.0001f);
    CREDO_VERUM (genitor_valorem_ponere(&g, &p, ZEPHYRUM, -99.0f));
    CREDO_F32_PROXIMUS (p.valores[ZEPHYRUM], 1.0f, 0.0001f);
    /* non numerus: valor initialis */
    CREDO_VERUM (genitor_valorem_ponere(&g, &p, ZEPHYRUM,
        nullus / nullus));
    CREDO_F32_PROXIMUS (p.valores[ZEPHYRUM], 2.0f, 0.0001f);
    CREDO_FALSUM (genitor_valorem_ponere(&g, &p, II, 1.0f));
    CREDO_FALSUM (genitor_valorem_ponere(&g, &p, -I, 1.0f));
    CREDO_FALSUM (genitor_valorem_ponere(NIHIL, &p, ZEPHYRUM, 1.0f));
    CREDO_FALSUM (genitor_valorem_ponere(&g, NIHIL, ZEPHYRUM, 1.0f));

    /* gradus: passus parametri, intra fines */
    CREDO_VERUM (genitor_valorem_gradi(&g, &p, I, III));
    CREDO_F32_PROXIMUS (p.valores[I], 0.75f, 0.0001f);
    CREDO_VERUM (genitor_valorem_gradi(&g, &p, I, III));
    CREDO_F32_PROXIMUS (p.valores[I], 1.0f, 0.0001f);
    CREDO_VERUM (genitor_valorem_gradi(&g, &p, I, -V));
    CREDO_F32_PROXIMUS (p.valores[I], -0.25f, 0.0001f);
    CREDO_FALSUM (genitor_valorem_gradi(&g, &p, II, I));

    /* tempus involvitur */
    CREDO_F32_PROXIMUS (genitor_tempus_cogere(2.5f), 2.5f, 0.0001f);
    CREDO_F32_PROXIMUS (genitor_tempus_cogere(4.0f), 0.0f, 0.0001f);
    CREDO_F32_PROXIMUS (genitor_tempus_cogere(5.25f), 1.25f, 0.0001f);
    CREDO_F32_PROXIMUS (genitor_tempus_cogere(-0.5f), 3.5f, 0.0001f);
    CREDO_F32_PROXIMUS (genitor_tempus_cogere(nullus / nullus),
        GENITOR_AESTAS, 0.0001f);

    /* pondera: duo proxima, summa I; hiems in ver redit */
    genitor_temporum_pondera(GENITOR_AUTUMNUS, pondera);
    CREDO_F32_PROXIMUS (pondera[II], 1.0f, 0.0001f);
    CREDO_F32_PROXIMUS (pondera[ZEPHYRUM] + pondera[I] + pondera[III],
        0.0f, 0.0001f);
    genitor_temporum_pondera(1.25f, pondera);
    CREDO_F32_PROXIMUS (pondera[I], 0.75f, 0.0001f);
    CREDO_F32_PROXIMUS (pondera[II], 0.25f, 0.0001f);
    genitor_temporum_pondera(3.75f, pondera);
    CREDO_F32_PROXIMUS (pondera[III], 0.25f, 0.0001f);
    CREDO_F32_PROXIMUS (pondera[ZEPHYRUM], 0.75f, 0.0001f);
    CREDO_F32_PROXIMUS (pondera[I] + pondera[II], 0.0f, 0.0001f);

    /* gignere: argumenta prava et genitor qui NIHIL reddit */
    {
        Piscina* piscina = _piscina();

        CREDO_VERUM (genitor_gignere(&g, &p, piscina) == NIHIL);
        CREDO_VERUM (genitor_gignere(NIHIL, &p, piscina) == NIHIL);
        CREDO_VERUM (genitor_gignere(&g, NIHIL, piscina) == NIHIL);
        CREDO_VERUM (genitor_gignere(&g, &p, NIHIL) == NIHIL);
        g.functio = NIHIL;
        CREDO_VERUM (genitor_gignere(&g, &p, piscina) == NIHIL);
        piscina_destruere(piscina);
    }
}

/* genitor qui petitionem acceptam servat */
hic_manens GenitorPetitio ACCEPTA;

interior Statua*
_petitionem_servat (
    constans GenitorPetitio* petitio,
                    Piscina* piscina)
{
    (vacuum)piscina;
    ACCEPTA = *petitio;
    redde NIHIL;
}

interior vacuum
_coactio_parare (
    CredoContextus* c)
{
    (vacuum)c;
    memset(&ACCEPTA, ZEPHYRUM, magnitudo(ACCEPTA));
}

interior vacuum
_sectio_coactio (
    CredoContextus* c)
{
    hic_manens constans GenitorParametrum PARAMETRA[I] = {
        { "primum", "first", 1.0f, 5.0f, 2.0f, 0.5f }
    };
           Genitor  g;
    GenitorPetitio  p;
           Piscina* piscina = _piscina();

    (vacuum)c;
    g.titulus       = "proba";
    g.descriptio    = "test";
    g.parametra     = PARAMETRA;
    g.parametrorum  = I;
    g.functio       = _petitionem_servat;
    g.familia       = NIHIL;
    g.coetus        = NIHIL;
    genitor_petitio_ordinaria(&g, &p);
    p.valores[ZEPHYRUM]  = 77.0f;
    p.semen              = GENITOR_SEMEN_MAXIMUM + V;
    p.tempus_anni        = 6.5f;
    genitor_gignere(&g, &p, piscina);
    /* genitor petitionem coactam accipit; vocantis non mutatur */
    CREDO_F32_PROXIMUS (ACCEPTA.valores[ZEPHYRUM], 5.0f, 0.0001f);
    CREDO_AEQUALIS_S32 ((s32)ACCEPTA.semen, IV);
    CREDO_F32_PROXIMUS (ACCEPTA.tempus_anni, 2.5f, 0.0001f);
    CREDO_F32_PROXIMUS (p.valores[ZEPHYRUM], 77.0f, 0.0001f);
    CREDO_F32_PROXIMUS (p.tempus_anni, 6.5f, 0.0001f);
    piscina_destruere(piscina);
}

/* index ludi: additio, ordo, recusationes */
interior vacuum
_indicem_probare (
    CredoContextus* c)
{
    Genitores index;
      Genitor alius;
      Genitor multi[GENITORES_MAXIMI + I];
    character tituli[GENITORES_MAXIMI + I][VIII];
    character causa[GENITORES_CAUSA];
          i32 k;

    (vacuum)c;
    genitores_initiare(&index);
    CREDO_AEQUALIS_I32 (genitores_numerus(&index), ZEPHYRUM);
    CREDO_VERUM (genitores_obtinere(&index, ZEPHYRUM) == NIHIL);
    CREDO_VERUM (genitores_invenire(&index, "betula") == NIHIL);
    CREDO_VERUM (genitores_addere(&index, genitor_acer()));
    CREDO_VERUM (genitores_addere(&index, genitor_betula()));
    CREDO_VERUM (genitores_obtinere(&index, ZEPHYRUM)
        == genitor_acer());
    /* titulus iam adest: prior manet, etiam si genitor alius est */
    alius          = *genitor_betula();
    alius.functio  = NIHIL;
    CREDO_FALSUM (genitores_addere(&index, &alius));
    CREDO_VERUM (genitores_invenire(&index, "betula")
        == genitor_betula());
    CREDO_FALSUM (genitores_addere(&index, NIHIL));
    CREDO_FALSUM (genitores_addere(NIHIL, genitor_acer()));
    alius.titulus = NIHIL;
    CREDO_FALSUM (genitores_addere(&index, &alius));
    /* duo iam adsunt: ceteri adduntur, duo illi recusantur */
    CREDO_FALSUM (genitores_ordinarios_addere(&index));
    CREDO_AEQUALIS_I32 (genitores_numerus(&index),
        genitores_numerus(&index_domus));
    /* plenus */
    genitores_initiare(&index);
    per (k = ZEPHYRUM; k <= GENITORES_MAXIMI; k++)
    {
        sprintf(tituli[k], "g%u", (insignatus integer)k);
        multi[k]          = *genitor_acer();
        multi[k].titulus  = tituli[k];
        CREDO_AEQUALIS_S32 (genitores_addere(&index, &multi[k]),
            k < GENITORES_MAXIMI ? VERUM : FALSUM);
    }
    CREDO_AEQUALIS_I32 (genitores_numerus(&index), GENITORES_MAXIMI);
    /* index plenus clamat: numeri ambo in causa */
    CREDO_FALSUM (genitores_omnes(&index, causa));
    CREDO_VERUM (strstr(causa, "petiti 65, recepti 64, loca 64")
        != NIHIL);
    CREDO_FALSUM (genitores_omnes(NIHIL, causa));
    /* genitores domus omnes recepti */
    CREDO_VERUM (genitores_omnes(&index_domus, causa));
    CREDO_AEQUALIS_S32 ((s32)causa[ZEPHYRUM], ZEPHYRUM);
    CREDO_AEQUALIS_I32 (genitores_numerus(NIHIL), ZEPHYRUM);
}


interior vacuum
_sectio_index (
    CredoContextus* c)
{
    i32 k;

    (vacuum)c;
    CREDO_VERUM (genitores_numerus(&index_domus) >= I);
    CREDO_VERUM (genitores_obtinere(&index_domus,
        genitores_numerus(&index_domus)) == NIHIL);
    CREDO_VERUM (genitores_invenire(&index_domus, "betula")
        == genitor_betula());
    CREDO_VERUM (genitores_invenire(&index_domus, "nemo") == NIHIL);
    CREDO_VERUM (genitores_invenire(&index_domus, NIHIL) == NIHIL);
    _indicem_probare(c);
    /* declarationes omnium sanae: fines, initialis intra eos, gradus
     * positivus, tituli singuli */
    per (k = ZEPHYRUM; k < genitores_numerus(&index_domus); k++)
    {
        constans Genitor* g = genitores_obtinere(&index_domus, k);
                     i32  p;

        CREDO_VERUM (g != NIHIL && g->functio != NIHIL);
        CREDO_VERUM (genitores_invenire(&index_domus, g->titulus) == g);
        CREDO_VERUM (genitor_parametra_numerus(g)
            <= GENITOR_PARAMETRA_MAXIMA);
        per (p = ZEPHYRUM; p < genitor_parametra_numerus(g); p++)
        {
            constans GenitorParametrum* q = genitor_parametrum(g, p);

            CREDO_VERUM (q->minimum < q->maximum);
            CREDO_VERUM (q->initialis >= q->minimum
                && q->initialis <= q->maximum);
            CREDO_VERUM (q->gradus > 0.0f);
            CREDO_VERUM (q->descriptio != NIHIL);
            CREDO_AEQUALIS_S32 (genitor_parametrum_invenire(g,
                q->titulus), (s32)p);
        }
    }
}

/* materiae betulae, ordine quo adduntur */
#define CORTEX         ZEPHYRUM
#define VIRGAE         I
#define FOLIA_CLARA    II
#define FOLIA_OBSCURA  III

interior i32
_folia (
    constans Statua* s)
{
    redde _triangula_materiae(s, FOLIA_CLARA)
        + _triangula_materiae(s, FOLIA_OBSCURA);
}

interior vacuum
_sectio_betula (
    CredoContextus* c)
{
    constans Genitor* g        = genitor_betula();
             Piscina* piscina  = _piscina();
      GenitorPetitio  p;
              Statua* aestas;
              Statua* iterum;
              Statua* alia;
              Statua* hiems;
              Statua* autumnus;
              Statua* ver;
              Statua* alta;
              Statua* trina;
                 s32  altitudo = genitor_parametrum_invenire(g,
                     "altitudo");
                 s32 trunci   = genitor_parametrum_invenire(g,
                     "trunci");

    (vacuum)c;
    CREDO_VERUM (altitudo >= ZEPHYRUM && trunci >= ZEPHYRUM);
    genitor_petitio_ordinaria(g, &p);
    p.semen  = XI;
    aestas   = genitor_gignere(g, &p, piscina);
    iterum   = genitor_gignere(g, &p, piscina);
    CREDO_VERUM (aestas != NIHIL && iterum != NIHIL);
    /* determinata */
    CREDO_VERUM (_statuae_aequales(aestas, iterum));
    CREDO_VERUM (aestas->unitates_mundi);
    CREDO_AEQUALIS_S32 ((s32)aestas->materiarum, IV);
    CREDO_AEQUALIS_S32 ((s32)aestas->texturarum, I);
    CREDO_AEQUALIS_S32 (aestas->materiae[CORTEX].textura, ZEPHYRUM);
    CREDO_VERUM (_folia(aestas) > C);
    CREDO_VERUM (aestas->indicum / III < MMM);
    /* truncus ad altitudinem petitam it (inclinatus: paulo minus);
     * pes sub humo */
    CREDO_VERUM (_summum_materiae(aestas, CORTEX)
        > p.valores[altitudo] * 0.9f - 0.3f);
    CREDO_VERUM (_summum_materiae(aestas, CORTEX)
        < p.valores[altitudo]);
    CREDO_VERUM (_imum(aestas) < 0.0f);
    CREDO_VERUM (_imum(aestas) > -0.5f);

    /* semen aliud: arbor alia */
    p.semen  = XII;
    alia     = genitor_gignere(g, &p, piscina);
    CREDO_FALSUM (_statuae_aequales(aestas, alia));
    p.semen = XI;

    /* hiems: folia nulla; truncus et rami IDEM ac aestate */
    p.tempus_anni  = GENITOR_HIEMS;
    hiems          = genitor_gignere(g, &p, piscina);
    CREDO_AEQUALIS_S32 ((s32)_folia(hiems), ZEPHYRUM);
    CREDO_AEQUALIS_S32 ((s32)_triangula_materiae(hiems, CORTEX),
        (s32)_triangula_materiae(aestas, CORTEX));
    CREDO_AEQUALIS_S32 ((s32)_triangula_materiae(hiems, VIRGAE),
        (s32)_triangula_materiae(aestas, VIRGAE));
    CREDO_VERUM (memcmp(hiems->positiones, aestas->positiones,
        (memoriae_index)_triangula_materiae(aestas, CORTEX) * IX
            * magnitudo(f32)) == ZEPHYRUM);
    CREDO_F32_PROXIMUS (_summum_materiae(hiems, VIRGAE),
        _summum_materiae(aestas, VIRGAE), 0.0001f);

    /* autumnus: pars foliorum lapsa, color flavus (rubrum super
     * viride), aestate viride super rubrum */
    p.tempus_anni  = GENITOR_AUTUMNUS;
    autumnus       = genitor_gignere(g, &p, piscina);
    CREDO_VERUM (_folia(autumnus) < _folia(aestas));
    CREDO_VERUM (_folia(autumnus) > _folia(aestas) / III);
    CREDO_VERUM (autumnus->materiae[FOLIA_CLARA].color[ZEPHYRUM]
        > autumnus->materiae[FOLIA_CLARA].color[I]);
    CREDO_VERUM (aestas->materiae[FOLIA_CLARA].color[I]
        > aestas->materiae[FOLIA_CLARA].color[ZEPHYRUM]);
    /* ver: folia minora quam aestate (area media triangulorum) */
    p.tempus_anni  = GENITOR_VER;
    ver            = genitor_gignere(g, &p, piscina);
    CREDO_VERUM (_folia(ver) > ZEPHYRUM);
    CREDO_VERUM (_area_media(ver, FOLIA_CLARA)
        < _area_media(aestas, FOLIA_CLARA) * 0.7f);
    CREDO_VERUM (_area_media(ver, FOLIA_CLARA)
        > _area_media(aestas, FOLIA_CLARA) * 0.3f);
    p.tempus_anni = GENITOR_AESTAS;

    /* parametra figuram mutant */
    CREDO_VERUM (genitor_valorem_ponere(g, &p, altitudo, 15.0f));
    alta = genitor_gignere(g, &p, piscina);
    CREDO_VERUM (_summum_materiae(alta, CORTEX)
        > _summum_materiae(aestas, CORTEX) + 3.0f);
    genitor_petitio_ordinaria(g, &p);
    p.semen = XI;
    CREDO_VERUM (genitor_valorem_ponere(g, &p, trunci, 3.0f));
    trina = genitor_gignere(g, &p, piscina);
    CREDO_AEQUALIS_S32 ((s32)_triangula_materiae(trina, CORTEX),
        (s32)_triangula_materiae(aestas, CORTEX) * III);
    piscina_destruere(piscina);
}

/* folia (materiae II et III): y minima et distantia maxima ab axe
 * erecto per originem */
interior vacuum
_fines_foliorum (
    constans Statua* s,
                f32* imum,
                f32* radius)
{
    i32 p;
    i32 k;

    *imum    = 1000.0f;
    *radius  = 0.0f;
    per (p = ZEPHYRUM; p < s->partium; p++)
    {
        si (   s->partes[p].materia != FOLIA_CLARA
            && s->partes[p].materia != FOLIA_OBSCURA)
        {
            perge;
        }
        per (k = ZEPHYRUM; k < s->partes[p].indicum; k++)
        {
            constans f32* v = s->positiones
                + s->indices[s->partes[p].index_primus + k] * III;
                     f32 r = (f32)sqrt((f64)(v[ZEPHYRUM] * v[ZEPHYRUM]
                         + v[II] * v[II]));

            *imum    = v[I] < *imum ? v[I] : *imum;
            *radius  = r > *radius ? r : *radius;
        }
    }
}

/* pixela texturae primae quorum canalis ruber sub limite est */
interior i32
_pixela_obscura (
    constans Statua* s,
                i32  limes)
{
    constans Imago* imago    = &s->texturae[ZEPHYRUM];
               i32  numerus  = ZEPHYRUM;
               i32  k;

    per (k = ZEPHYRUM; k < imago->latitudo * imago->altitudo; k++)
    {
        numerus += (i32)imago->pixela[k * IV] < limes ? I : ZEPHYRUM;
    }
    redde numerus;
}

/* y minima verticum partis cuius materia data est; 1000 si pars
 * nulla */
interior f32
_imum_materiae (
    constans Statua* s,
                s32  materia)
{
    f32 imum = 1000.0f;
    i32 p;
    i32 k;

    per (p = ZEPHYRUM; p < s->partium; p++)
    {
        si (s->partes[p].materia != materia)
        {
            perge;
        }
        per (k = ZEPHYRUM; k < s->partes[p].indicum; k++)
        {
            i32 v = s->indices[s->partes[p].index_primus + k];

            si (s->positiones[v * III + I] < imum)
            {
                imum = s->positiones[v * III + I];
            }
        }
    }
    redde imum;
}

#define RADIX_MATERIA  IV
#define SAXI_MATERIA   V

/* betula in saxo: saxum suum facit, in summo eius sedet, radices
 * super saxum in humum ducit; radices et saxum vento non moventur;
 * claves luteae eodem ordine */
interior vacuum
_sectio_betula_in_saxo (
    CredoContextus* c)
{
    constans Genitor* g        = genitor_betula_in_saxo();
    constans Genitor* lutea    = genitor_betula_lutea();
             Piscina* piscina  = _piscina();
      GenitorPetitio  p;
              Statua* aestas;
              Statua* iterum;
              Statua* alia;
              Statua* hiems;
              Statua* paucae;
              Statua* multae;
              Statua* parvum;
              Statua* magnum;
                 f32  saxi_summum;
                 i32  k;

    (vacuum)c;
    CREDO_VERUM (genitores_invenire(&index_domus, "betula_in_saxo")
        == g);
    CREDO_AEQUALIS_S32 ((s32)genitor_parametra_numerus(g),
        (s32)genitor_parametra_numerus(lutea) + III);
    per (k = ZEPHYRUM; k < genitor_parametra_numerus(lutea); k++)
    {
        CREDO_AEQUALIS_S32 (genitor_parametrum_invenire(g,
            genitor_parametrum(lutea, k)->titulus), (s32)k);
    }
    genitor_petitio_ordinaria(g, &p);
    p.semen  = V;
    aestas   = genitor_gignere(g, &p, piscina);
    iterum   = genitor_gignere(g, &p, piscina);
    CREDO_NECESSE (aestas != NIHIL && iterum != NIHIL);
    CREDO_VERUM (_statuae_aequales(aestas, iterum));
    CREDO_AEQUALIS_S32 ((s32)aestas->materiarum, VI);

    CREDO_GRADUS ("ventus: arbor movetur, radices et saxum non");
    {
        CREDO_VERUM (aestas->materiae[CORTEX].ventosa == 1.0f);
        CREDO_VERUM (aestas->materiae[RADIX_MATERIA].ventosa == 0.0f);
        CREDO_VERUM (aestas->materiae[SAXI_MATERIA].ventosa == 0.0f);
    }

    CREDO_GRADUS ("saxum adest; arbor in summo eius sedet");
    {
        saxi_summum = _summum_materiae(aestas, SAXI_MATERIA);
        CREDO_VERUM (_triangula_materiae(aestas, SAXI_MATERIA) > XX);
        CREDO_VERUM (saxi_summum > 0.5f);
        /* saxum partim sub humo */
        CREDO_VERUM (_imum_materiae(aestas, SAXI_MATERIA) < -0.05f);
        /* truncus supra saxum incipit: altitudo fere tota super */
        CREDO_VERUM (_summum_materiae(aestas, CORTEX)
            > saxi_summum + 0.8f * p.valores[ZEPHYRUM]);
        CREDO_VERUM (_folia(aestas) > ZEPHYRUM);
    }

    CREDO_GRADUS ("radices a trunco supra saxum in humum");
    {
        CREDO_VERUM (_triangula_materiae(aestas, RADIX_MATERIA)
            > CCC);
        CREDO_VERUM (_summum_materiae(aestas, RADIX_MATERIA)
            > saxi_summum - 0.3f);
        CREDO_VERUM (_imum_materiae(aestas, RADIX_MATERIA) < -0.25f);
        CREDO_VERUM (_imum_materiae(aestas, RADIX_MATERIA) > -0.6f);
    }

    CREDO_GRADUS ("numerus radicum; mensura saxi");
    {
        s32 radices  = genitor_parametrum_invenire(g, "radices");
        s32 saxum    = genitor_parametrum_invenire(g, "saxum");

        CREDO_NECESSE (radices >= ZEPHYRUM && saxum >= ZEPHYRUM);
        (vacuum)genitor_valorem_ponere(g, &p, radices, 3.0f);
        paucae = genitor_gignere(g, &p, piscina);
        (vacuum)genitor_valorem_ponere(g, &p, radices, 9.0f);
        multae = genitor_gignere(g, &p, piscina);
        CREDO_NECESSE (paucae != NIHIL && multae != NIHIL);
        CREDO_VERUM (_triangula_materiae(multae, RADIX_MATERIA)
            > II * _triangula_materiae(paucae, RADIX_MATERIA));
        CREDO_AEQUALIS_S32 (
            (s32)_triangula_materiae(multae, SAXI_MATERIA),
            (s32)_triangula_materiae(paucae, SAXI_MATERIA));
        CREDO_AEQUALIS_S32 ((s32)_folia(multae), (s32)_folia(paucae));

        genitor_petitio_ordinaria(g, &p);
        p.semen  = V;
        (vacuum)genitor_valorem_ponere(g, &p, saxum, 0.4f);
        parvum = genitor_gignere(g, &p, piscina);
        (vacuum)genitor_valorem_ponere(g, &p, saxum, 1.0f);
        magnum = genitor_gignere(g, &p, piscina);
        CREDO_NECESSE (parvum != NIHIL && magnum != NIHIL);
        CREDO_VERUM (_summum_materiae(magnum, SAXI_MATERIA)
            > _summum_materiae(parvum, SAXI_MATERIA) + 0.2f);
        /* arbor cum saxo surgit */
        CREDO_F32_PROXIMUS (
            _summum_materiae(magnum, CORTEX)
                - _summum_materiae(parvum, CORTEX),
            _summum_materiae(magnum, SAXI_MATERIA)
                - _summum_materiae(parvum, SAXI_MATERIA), 0.5f);
    }

    CREDO_GRADUS ("semen aliud; hiems nuda, saxum et radices eadem");
    {
        genitor_petitio_ordinaria(g, &p);
        p.semen  = VI;
        alia     = genitor_gignere(g, &p, piscina);
        CREDO_NECESSE (alia != NIHIL);
        CREDO_FALSUM (_statuae_aequales(aestas, alia));
        p.semen        = V;
        p.tempus_anni  = 3.0f;
        hiems          = genitor_gignere(g, &p, piscina);
        CREDO_NECESSE (hiems != NIHIL);
        CREDO_AEQUALIS_S32 ((s32)_folia(hiems), ZEPHYRUM);
        CREDO_AEQUALIS_S32 (
            (s32)_triangula_materiae(hiems, RADIX_MATERIA),
            (s32)_triangula_materiae(aestas, RADIX_MATERIA));
        CREDO_AEQUALIS_S32 (
            (s32)_triangula_materiae(hiems, SAXI_MATERIA),
            (s32)_triangula_materiae(aestas, SAXI_MATERIA));
    }
}

/* acer: materiae ordine eodem ac betulae (cortex, virgae, folia
 * exteriora, folia interiora) */
interior vacuum
_sectio_acer (
    CredoContextus* c)
{
       constans Genitor* g        = genitor_acer();
                Piscina* piscina  = _piscina();
         GenitorPetitio  p;
    GenitorAcerMensurae  m;
    GenitorAcerMensurae  alia_m;
                 Statua* aestas;
                 Statua* iterum;
                 Statua* alia;
                 Statua* hiems;
                 Statua* autumnus;
                 Statua* ver;
                    s32  aetas     = genitor_parametrum_invenire(g,
                        "aetas");
                    s32 apertura  = genitor_parametrum_invenire(g,
                        "apertura");
                    s32 color     = genitor_parametrum_invenire(g,
                        "color_autumni");
                    s32 laminae   = genitor_parametrum_invenire(g,
                        "laminae");
                    s32 scala     = genitor_parametrum_invenire(g,
                        "altitudo");
                    f32 imum;
                    f32 radius;
                    f32 radius_silvae;
                    f32 viride_aureum;

    (vacuum)c;
    CREDO_VERUM (genitores_invenire(&index_domus, "acer") == g);
    CREDO_VERUM (aetas >= ZEPHYRUM && apertura >= ZEPHYRUM
        && color >= ZEPHYRUM && laminae >= ZEPHYRUM
        && scala >= ZEPHYRUM);

    CREDO_GRADUS("mensurae: aetas et apertura");
    genitor_petitio_ordinaria(g, &p);
    genitor_acer_mensurae(NIHIL, &m);
    genitor_acer_mensurae(&p, NIHIL);
    genitor_acer_mensurae(&p, &m);
    CREDO_VERUM (m.altitudo > 10.0f && m.altitudo < 20.0f);
    CREDO_VERUM (m.coma_initium > 0.15f * m.altitudo
        && m.coma_initium < 0.6f * m.altitudo);
    CREDO_VERUM (genitor_valorem_ponere(g, &p, aetas, 0.0f));
    genitor_acer_mensurae(&p, &alia_m);
    CREDO_VERUM (alia_m.altitudo < m.altitudo * 0.6f);
    CREDO_VERUM (alia_m.radius_trunci < m.radius_trunci * 0.5f);
    CREDO_VERUM (alia_m.coma_radius < m.coma_radius * 0.6f);
    CREDO_VERUM (genitor_valorem_ponere(g, &p, aetas, 1.0f));
    genitor_acer_mensurae(&p, &alia_m);
    CREDO_VERUM (alia_m.altitudo > m.altitudo * 1.15f);
    CREDO_VERUM (alia_m.radius_trunci > m.radius_trunci * 1.4f);
    genitor_petitio_ordinaria(g, &p);
    /* arbor campi: brevior, crassior, coma latior et inferior */
    CREDO_VERUM (genitor_valorem_ponere(g, &p, apertura, 1.0f));
    genitor_acer_mensurae(&p, &alia_m);
    CREDO_VERUM (genitor_valorem_ponere(g, &p, apertura, 0.0f));
    genitor_acer_mensurae(&p, &m);
    CREDO_VERUM (alia_m.altitudo < m.altitudo);
    CREDO_VERUM (alia_m.radius_trunci > m.radius_trunci);
    CREDO_VERUM (alia_m.coma_radius > m.coma_radius * 1.1f);
    CREDO_VERUM (alia_m.coma_initium / alia_m.altitudo
        < m.coma_initium / m.altitudo - 0.1f);
    /* scala altitudinis */
    genitor_petitio_ordinaria(g, &p);
    genitor_acer_mensurae(&p, &m);
    CREDO_VERUM (genitor_valorem_ponere(g, &p, scala, 1.4f));
    genitor_acer_mensurae(&p, &alia_m);
    CREDO_F32_PROXIMUS (alia_m.altitudo, m.altitudo * 1.4f, 0.01f);

    CREDO_GRADUS("statua: determinata, in mensuris suis");
    genitor_petitio_ordinaria(g, &p);
    p.semen  = XI;
    genitor_acer_mensurae(&p, &m);
    aestas = genitor_gignere(g, &p, piscina);
    iterum = genitor_gignere(g, &p, piscina);
    CREDO_NECESSE (aestas != NIHIL && iterum != NIHIL);
    CREDO_VERUM (_statuae_aequales(aestas, iterum));
    CREDO_VERUM (aestas->unitates_mundi);
    CREDO_AEQUALIS_S32 ((s32)aestas->materiarum, IV);
    CREDO_AEQUALIS_S32 ((s32)aestas->texturarum, I);
    CREDO_AEQUALIS_S32 (aestas->materiae[CORTEX].textura, ZEPHYRUM);
    CREDO_VERUM (_folia(aestas) > CCC);
    CREDO_VERUM (aestas->indicum / III < MMM + M);
    /* cortex (truncus et rami) circa apicem, non multo supra; folia
     * quoque */
    CREDO_VERUM (_summum_materiae(aestas, CORTEX)
        < m.altitudo * 1.08f);
    CREDO_VERUM (_summum_materiae(aestas, CORTEX)
        > m.altitudo * 0.85f);
    CREDO_VERUM (_summum_materiae(aestas, FOLIA_CLARA)
        > m.altitudo * 0.9f);
    CREDO_VERUM (_summum_materiae(aestas, FOLIA_CLARA)
        < m.altitudo * 1.12f);
    CREDO_VERUM (_imum(aestas) < 0.0f);
    CREDO_VERUM (_imum(aestas) > -0.5f);
    /* coma: non sub initio suo (minus glebam), circa lineam suam */
    _fines_foliorum(aestas, &imum, &radius);
    CREDO_VERUM (imum > m.coma_initium - 0.6f * m.coma_radius);
    CREDO_VERUM (radius > m.coma_radius * 0.75f);
    CREDO_VERUM (radius < m.coma_radius * 1.45f);

    CREDO_GRADUS("semen aliud: arbor alia");
    p.semen  = XII;
    alia     = genitor_gignere(g, &p, piscina);
    CREDO_FALSUM (_statuae_aequales(aestas, alia));
    p.semen = XI;

    CREDO_GRADUS("hiems nuda, lignum idem");
    p.tempus_anni  = GENITOR_HIEMS;
    hiems          = genitor_gignere(g, &p, piscina);
    CREDO_AEQUALIS_S32 ((s32)_folia(hiems), ZEPHYRUM);
    CREDO_AEQUALIS_S32 ((s32)_triangula_materiae(hiems, CORTEX),
        (s32)_triangula_materiae(aestas, CORTEX));
    CREDO_AEQUALIS_S32 ((s32)_triangula_materiae(hiems, VIRGAE),
        (s32)_triangula_materiae(aestas, VIRGAE));
    CREDO_VERUM (_triangula_materiae(hiems, VIRGAE) > XX);
    CREDO_F32_PROXIMUS (_summum_materiae(hiems, VIRGAE),
        _summum_materiae(aestas, VIRGAE), 0.0001f);
    CREDO_F32_PROXIMUS (_summum_materiae(hiems, CORTEX),
        _summum_materiae(aestas, CORTEX), 0.0001f);

    CREDO_GRADUS("autumnus: pars lapsa, color ex parametro");
    p.tempus_anni  = GENITOR_AUTUMNUS;
    autumnus       = genitor_gignere(g, &p, piscina);
    CREDO_VERUM (_folia(autumnus) < _folia(aestas));
    CREDO_VERUM (_folia(autumnus) > _folia(aestas) / II);
    CREDO_VERUM (autumnus->materiae[FOLIA_CLARA].color[ZEPHYRUM]
        > autumnus->materiae[FOLIA_CLARA].color[I]);
    CREDO_VERUM (aestas->materiae[FOLIA_CLARA].color[I]
        > aestas->materiae[FOLIA_CLARA].color[ZEPHYRUM]);
    /* exteriora rubriora quam interiora (viride minus) */
    CREDO_VERUM (autumnus->materiae[FOLIA_CLARA].color[I]
        < autumnus->materiae[FOLIA_OBSCURA].color[I]);
    CREDO_VERUM (genitor_valorem_ponere(g, &p, color, 0.0f));
    alia           = genitor_gignere(g, &p, piscina);
    viride_aureum  = alia->materiae[FOLIA_OBSCURA].color[I];
    CREDO_VERUM (genitor_valorem_ponere(g, &p, color, 1.0f));
    alia = genitor_gignere(g, &p, piscina);
    CREDO_VERUM (alia->materiae[FOLIA_OBSCURA].color[I]
        < viride_aureum * 0.7f);
    /* color figuram non mutat */
    CREDO_AEQUALIS_S32 ((s32)alia->indicum, (s32)autumnus->indicum);
    CREDO_VERUM (genitor_valorem_ponere(g, &p, color, 0.5f));

    CREDO_GRADUS("ver: folia minora");
    p.tempus_anni  = GENITOR_VER;
    ver            = genitor_gignere(g, &p, piscina);
    CREDO_VERUM (_folia(ver) > ZEPHYRUM);
    CREDO_VERUM (_area_media(ver, FOLIA_CLARA)
        < _area_media(aestas, FOLIA_CLARA) * 0.75f);
    p.tempus_anni = GENITOR_AESTAS;

    CREDO_GRADUS("aetas: plures rami; apertura: coma latior");
    CREDO_VERUM (genitor_valorem_ponere(g, &p, aetas, 1.0f));
    alia = genitor_gignere(g, &p, piscina);
    CREDO_VERUM (_triangula_materiae(alia, CORTEX)
        > _triangula_materiae(aestas, CORTEX));
    CREDO_VERUM (_summum_materiae(alia, CORTEX)
        > _summum_materiae(aestas, CORTEX) + 2.0f);
    CREDO_VERUM (genitor_valorem_ponere(g, &p, aetas, 0.0f));
    alia = genitor_gignere(g, &p, piscina);
    CREDO_VERUM (alia != NIHIL && _folia(alia) > C);
    genitor_petitio_ordinaria(g, &p);
    p.semen = XI;
    CREDO_VERUM (genitor_valorem_ponere(g, &p, apertura, 0.0f));
    alia = genitor_gignere(g, &p, piscina);
    _fines_foliorum(alia, &imum, &radius_silvae);
    CREDO_VERUM (genitor_valorem_ponere(g, &p, apertura, 1.0f));
    alia = genitor_gignere(g, &p, piscina);
    _fines_foliorum(alia, &imum, &radius);
    CREDO_VERUM (radius > radius_silvae * 1.15f);

    CREDO_GRADUS("cortex: laminae ex parametro et aetate");
    genitor_petitio_ordinaria(g, &p);
    p.semen = XI;
    CREDO_VERUM (genitor_valorem_ponere(g, &p, laminae, 0.0f));
    alia = genitor_gignere(g, &p, piscina);
    CREDO_AEQUALIS_S32 ((s32)_pixela_obscura(alia, C), ZEPHYRUM);
    CREDO_VERUM (genitor_valorem_ponere(g, &p, laminae, 1.0f));
    CREDO_VERUM (genitor_valorem_ponere(g, &p, aetas, 1.0f));
    alia = genitor_gignere(g, &p, piscina);
    CREDO_VERUM (_pixela_obscura(alia, C) > D);
    CREDO_VERUM (genitor_valorem_ponere(g, &p, aetas, 0.0f));
    iterum = genitor_gignere(g, &p, piscina);
    CREDO_VERUM (_pixela_obscura(iterum, C)
        < _pixela_obscura(alia, C) / IV);
    piscina_destruere(piscina);
}

/* fines verticum statuae secundum axem (0 x, 1 y, 2 z) */
interior vacuum
_fines_axis (
    constans Statua* s,
                i32  axis,
                f32* imum,
                f32* summum)
{
    i32 k;

    *imum    = 1000.0f;
    *summum  = -1000.0f;
    per (k = ZEPHYRUM; k < s->verticum; k++)
    {
        f32 v = s->positiones[k * III + axis];

        *imum    = v < *imum ? v : *imum;
        *summum  = v > *summum ? v : *summum;
    }
}

interior vacuum
_sectio_lapis (
    CredoContextus* c)
{
                    constans Genitor* g        = genitor_lapis();
                             Piscina* piscina  = _piscina();
    constans TexturaGenitaParametrum* parametra;
                      GenitorPetitio  p;
                              Statua* s;
                              Statua* iterum;
                              Statua* alia;
                                 i32  numerus;
                                 i32  k;
                                 f32  imum;
                                 f32  summum;
                                 f32  u_imum;
                                 f32  u_summum;
                                 s32  altitudo;
                                 s32  latitudo;
                                 s32  crassitudo;
                                 s32  tegula;
                                 s32  eminentia;
                                 s32  claritas;

    (vacuum)c;
    CREDO_VERUM (genitores_invenire(&index_domus, "lapis") == g);
    /* parametra texturae PRIMA sunt, eodem ordine, titulo et valore
     * initiali quo textura_genita ea declarat (genitor valores recta
     * tradit) */
    parametra = textura_genita_parametra(TEXTURA_GENITA_LAPIS,
        &numerus);
    CREDO_NECESSE (parametra != NIHIL
        && genitor_parametra_numerus(g) >= numerus + V);
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        CREDO_VERUM (strcmp(genitor_parametrum(g, k)->titulus,
            parametra[k].titulus) == ZEPHYRUM);
        CREDO_VERUM (strcmp(genitor_parametrum(g, k)->descriptio,
            parametra[k].descriptio) == ZEPHYRUM);
        CREDO_F32_PROXIMUS (genitor_parametrum(g, k)->initialis,
            parametra[k].initialis, 0.00001f);
        CREDO_F32_PROXIMUS (genitor_parametrum(g, k)->minimum, 0.0f,
            0.00001f);
        CREDO_F32_PROXIMUS (genitor_parametrum(g, k)->maximum, 1.0f,
            0.00001f);
    }
    altitudo    = genitor_parametrum_invenire(g, "altitudo");
    latitudo    = genitor_parametrum_invenire(g, "latitudo");
    crassitudo  = genitor_parametrum_invenire(g, "crassitudo");
    tegula      = genitor_parametrum_invenire(g, "tegula");
    eminentia   = genitor_parametrum_invenire(g, "eminentia");
    claritas    = genitor_parametrum_invenire(g, "claritas");
    CREDO_NECESSE (altitudo >= ZEPHYRUM && latitudo >= ZEPHYRUM
        && crassitudo >= ZEPHYRUM && tegula >= ZEPHYRUM
        && eminentia >= ZEPHYRUM && claritas >= ZEPHYRUM);

    genitor_petitio_ordinaria(g, &p);
    p.semen                = IV;
    p.valores[altitudo]    = 6.0f;
    p.valores[latitudo]    = 8.0f;
    p.valores[crassitudo]  = 2.0f;
    p.valores[tegula]      = 4.0f;
    p.valores[eminentia]   = 1.5f;
    s                      = genitor_gignere(g, &p, piscina);
    iterum                 = genitor_gignere(g, &p, piscina);
    CREDO_NECESSE (s != NIHIL && iterum != NIHIL);
    CREDO_VERUM (_statuae_aequales(s, iterum));
    /* quinque facies (fundus deest), materia una cum tribus
     * imaginibus: color, relevum, tabula physica */
    CREDO_AEQUALIS_I32 (s->indicum, XXX);
    CREDO_AEQUALIS_I32 (s->materiarum, I);
    CREDO_AEQUALIS_I32 (s->texturarum, III);
    CREDO_AEQUALIS_S32 (s->materiae[ZEPHYRUM].textura, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (s->materiae[ZEPHYRUM].tabula_normalium, II);
    CREDO_AEQUALIS_I32 (s->materiae[ZEPHYRUM].tabula_physica, III);
    CREDO_F32_PROXIMUS (s->materiae[ZEPHYRUM].vis_normalium, 1.5f,
        0.0001f);
    CREDO_F32_PROXIMUS (s->materiae[ZEPHYRUM].obscuratio, 1.0f,
        0.0001f);
    CREDO_VERUM (s->materiae[ZEPHYRUM].repetit_s
        && s->materiae[ZEPHYRUM].repetit_t);
    CREDO_AEQUALIS_I32 (s->texturae[ZEPHYRUM].latitudo, CCLVI);
    /* mensurae: pes sub humo, summum in altitudine */
    _fines_axis(s, ZEPHYRUM, &imum, &summum);
    CREDO_F32_PROXIMUS (imum, -4.0f, 0.0001f);
    CREDO_F32_PROXIMUS (summum, 4.0f, 0.0001f);
    _fines_axis(s, I, &imum, &summum);
    CREDO_F32_PROXIMUS (imum, -0.5f, 0.0001f);
    CREDO_F32_PROXIMUS (summum, 6.0f, 0.0001f);
    _fines_axis(s, II, &imum, &summum);
    CREDO_F32_PROXIMUS (imum, -1.0f, 0.0001f);
    CREDO_F32_PROXIMUS (summum, 1.0f, 0.0001f);
    /* textura secundum locum mundi: u ab (x + z) / tegula, ergo
     * -(4 + 1) / 4 .. (4 + 1) / 4; v ab -y / tegula in lateribus
     * (-1.5 .. 0.125) et z / tegula in summo */
    u_imum    = 1000.0f;
    u_summum  = -1000.0f;
    imum      = 1000.0f;
    summum    = -1000.0f;
    per (k = ZEPHYRUM; k < s->verticum; k++)
    {
        f32 u = s->coordinatae[k * II];
        f32 v = s->coordinatae[k * II + I];

        u_imum    = u < u_imum ? u : u_imum;
        u_summum  = u > u_summum ? u : u_summum;
        imum      = v < imum ? v : imum;
        summum    = v > summum ? v : summum;
    }
    CREDO_F32_PROXIMUS (u_imum, -1.25f, 0.0001f);
    CREDO_F32_PROXIMUS (u_summum, 1.25f, 0.0001f);
    CREDO_F32_PROXIMUS (imum, -1.5f, 0.0001f);
    CREDO_F32_PROXIMUS (summum, 0.25f, 0.0001f);
    /* tegula maior: coordinatae minores (textura latior iacet) */
    p.valores[tegula]  = 8.0f;
    alia               = genitor_gignere(g, &p, piscina);
    CREDO_NECESSE (alia != NIHIL);
    u_summum = -1000.0f;
    per (k = ZEPHYRUM; k < alia->verticum; k++)
    {
        u_summum = alia->coordinatae[k * II] > u_summum
            ? alia->coordinatae[k * II] : u_summum;
    }
    CREDO_F32_PROXIMUS (u_summum, 0.625f, 0.0001f);
    p.valores[tegula] = 4.0f;
    /* parametrum texturae texturam mutat, formam non */
    p.valores[claritas]  = 1.0f;
    alia                 = genitor_gignere(g, &p, piscina);
    CREDO_NECESSE (alia != NIHIL);
    CREDO_VERUM (memcmp(alia->positiones, s->positiones,
        (memoriae_index)s->verticum * III * magnitudo(f32))
        == ZEPHYRUM);
    CREDO_VERUM (memcmp(alia->texturae[ZEPHYRUM].pixela,
        s->texturae[ZEPHYRUM].pixela,
        (memoriae_index)CCLVI * CCLVI * IV) != ZEPHYRUM);
    /* semen aliud, textura alia */
    genitor_petitio_ordinaria(g, &p);
    p.semen  = V;
    alia     = genitor_gignere(g, &p, piscina);
    genitor_petitio_ordinaria(g, &p);
    p.semen  = IV;
    s        = genitor_gignere(g, &p, piscina);
    CREDO_NECESSE (alia != NIHIL && s != NIHIL);
    CREDO_VERUM (memcmp(alia->texturae[I].pixela,
        s->texturae[I].pixela, (memoriae_index)CCLVI * CCLVI * IV)
        != ZEPHYRUM);
    piscina_destruere(piscina);
}

/* familia: series iuncta, coetus, optiones, derivata */
interior vacuum
_sectio_familia (
    CredoContextus* c)
{
           constans Genitor* g       = genitor_granitum();
           constans Genitor* betula  = genitor_betula();
    constans GenitorFamilia* f       = &GRANITUM_FAMILIA;
              GenitorCoetus  coetus;
             GenitorPetitio  p;
                        f32  derivata[GENITOR_DERIVATA_MAXIMA];
                        f32  alia[GENITOR_DERIVATA_MAXIMA];
                        f32  summa;
                        f32  nullus = 0.0f;
                        i32  proximum;
                        i32  k;

    (vacuum)c;
    /* genitor sine familia: omnia ut antea */
    CREDO_AEQUALIS_S32 ((s32)genitor_parametra_numerus(betula),
        (s32)betula->parametrorum);
    CREDO_VERUM (genitor_parametrum(betula, ZEPHYRUM)
        == &betula->parametra[ZEPHYRUM]);
    CREDO_NIHIL (genitor_parametrum(betula, betula->parametrorum));
    CREDO_AEQUALIS_S32 ((s32)genitor_coetus_numerus(betula), ZEPHYRUM);
    CREDO_FALSUM (genitor_coetum(betula, ZEPHYRUM, &coetus));
    CREDO_NIHIL (genitor_optio(betula, ZEPHYRUM, 1.0f));
    genitor_petitio_ordinaria(betula, &p);
    CREDO_AEQUALIS_S32 ((s32)genitor_derivata(betula, &p, derivata),
        ZEPHYRUM);
    CREDO_NIHIL (genitor_derivatum(betula, ZEPHYRUM));
    CREDO_AEQUALIS_S32 ((s32)genitor_parametra_numerus(NIHIL),
        ZEPHYRUM);
    CREDO_NIHIL (genitor_parametrum(NIHIL, ZEPHYRUM));
    /* genitor familiae: parametra familiae PRIMA, deinde propria */
    CREDO_VERUM (genitores_invenire(&index_domus, "granitum") == g);
    CREDO_VERUM (g->familia == f);
    CREDO_AEQUALIS_S32 ((s32)genitor_parametra_numerus(g),
        GRANITUM_PARAMETRA + III);
    CREDO_VERUM (genitor_parametra_numerus(g)
        <= GENITOR_PARAMETRA_MAXIMA);
    CREDO_VERUM (genitor_parametrum(g, GRANITUM_QUARZUM)
        == &f->parametra[GRANITUM_QUARZUM]);
    CREDO_VERUM (genitor_parametrum(g, GRANITUM_ORAE)
        == &f->parametra[GRANITUM_ORAE]);
    CREDO_VERUM (genitor_parametrum(g, GRANITUM_PARAMETRA)
        == &g->parametra[ZEPHYRUM]);
    CREDO_VERUM (genitor_parametrum(g, GRANITUM_PARAMETRA + II)
        == &g->parametra[II]);
    CREDO_NIHIL (genitor_parametrum(g, GRANITUM_PARAMETRA + III));
    CREDO_AEQUALIS_S32 (genitor_parametrum_invenire(g, "quarzum"),
        GRANITUM_QUARZUM);
    CREDO_AEQUALIS_S32 (genitor_parametrum_invenire(g, "granum"),
        GRANITUM_GRANUM);
    CREDO_AEQUALIS_S32 (genitor_parametrum_invenire(g, "altitudo"),
        GRANITUM_PARAMETRA);
    genitor_petitio_ordinaria(g, &p);
    CREDO_F32_PROXIMUS (p.valores[GRANITUM_ORTHOCLASIUM], 0.32f,
        0.00001f);
    CREDO_F32_PROXIMUS (p.valores[GRANITUM_PARAMETRA], 8.0f,
        0.00001f);
    /* valor proprius intra fines suos cogitur, non familiae */
    CREDO_VERUM (genitor_valorem_ponere(g, &p, GRANITUM_PARAMETRA + I,
        999.0f));
    CREDO_F32_PROXIMUS (p.valores[GRANITUM_PARAMETRA + I], 64.0f,
        0.00001f);
    CREDO_FALSUM (genitor_valorem_ponere(g, &p,
        GRANITUM_PARAMETRA + III, 1.0f));
    /* quodque parametrum familiae numerum documenti fert */
    per (k = ZEPHYRUM; k < f->parametrorum; k++)
    {
        CREDO_VERUM (strncmp(f->parametra[k].descriptio, "2.", II)
                == ZEPHYRUM
            || strncmp(f->parametra[k].descriptio, "3.", II)
                == ZEPHYRUM);
    }
    /* coetus: familiae quattuor, deinde propria; seriem totam tegunt */
    CREDO_AEQUALIS_S32 ((s32)genitor_coetus_numerus(g), V);
    proximum = ZEPHYRUM;
    per (k = ZEPHYRUM; k < genitor_coetus_numerus(g); k++)
    {
        CREDO_VERUM (genitor_coetum(g, k, &coetus));
        CREDO_AEQUALIS_S32 ((s32)coetus.primum, (s32)proximum);
        CREDO_VERUM (coetus.numerus > ZEPHYRUM);
        CREDO_VERUM (coetus.titulus && coetus.titulus[ZEPHYRUM]);
        proximum += coetus.numerus;
    }
    CREDO_AEQUALIS_S32 ((s32)proximum,
        (s32)genitor_parametra_numerus(g));
    CREDO_VERUM (genitor_coetum(g, ZEPHYRUM, &coetus));
    CREDO_VERUM (strcmp(coetus.titulus, "2.1 mineral mix")
        == ZEPHYRUM);
    CREDO_AEQUALIS_S32 ((s32)coetus.numerus, GRANITUM_MINERALIA);
    CREDO_VERUM (genitor_coetum(g, III, &coetus));
    CREDO_VERUM (strcmp(coetus.titulus, "3.1 joints") == ZEPHYRUM);
    CREDO_AEQUALIS_S32 ((s32)coetus.primum, GRANITUM_DIRECTIO);
    CREDO_AEQUALIS_S32 ((s32)coetus.numerus, VIII);
    CREDO_VERUM (genitor_coetum(g, IV, &coetus));
    CREDO_VERUM (strcmp(coetus.titulus, "preview block") == ZEPHYRUM);
    CREDO_AEQUALIS_S32 ((s32)coetus.primum, GRANITUM_PARAMETRA);
    CREDO_AEQUALIS_S32 ((s32)coetus.numerus, III);
    CREDO_FALSUM (genitor_coetum(g, V, &coetus));
    CREDO_FALSUM (genitor_coetum(g, ZEPHYRUM, NIHIL));
    /* optiones: nomen valoris proximi, intra fines coactum */
    CREDO_VERUM (strcmp(genitor_optio(g, GRANITUM_COLOR_ORTHOCLASII,
        0.0f), "white") == ZEPHYRUM);
    CREDO_VERUM (strcmp(genitor_optio(g, GRANITUM_COLOR_ORTHOCLASII,
        3.0f), "pink") == ZEPHYRUM);
    CREDO_VERUM (strcmp(genitor_optio(g, GRANITUM_COLOR_ORTHOCLASII,
        2.6f), "pink") == ZEPHYRUM);
    CREDO_VERUM (strcmp(genitor_optio(g, GRANITUM_COLOR_ORTHOCLASII,
        2.4f), "salmon") == ZEPHYRUM);
    CREDO_VERUM (strcmp(genitor_optio(g, GRANITUM_COLOR_ORTHOCLASII,
        99.0f), "brick red") == ZEPHYRUM);
    CREDO_VERUM (strcmp(genitor_optio(g, GRANITUM_COLOR_ORTHOCLASII,
        -3.0f), "white") == ZEPHYRUM);
    CREDO_VERUM (strcmp(genitor_optio(g, GRANITUM_COLOR_ORTHOCLASII,
        nullus / nullus), "white") == ZEPHYRUM);
    CREDO_VERUM (strcmp(genitor_optio(g, GRANITUM_GENUS_OBSCURORUM,
        1.0f), "hornblende") == ZEPHYRUM);
    CREDO_VERUM (strcmp(genitor_optio(g, GRANITUM_ORAE, 1.0f), "on")
        == ZEPHYRUM);
    CREDO_NIHIL (genitor_optio(g, GRANITUM_QUARZUM, 0.3f));
    CREDO_NIHIL (genitor_optio(g, GRANITUM_PARAMETRA, 1.0f));
    /* parametrum enumeratum: fines 0 .. numerus - I, gradus I */
    per (k = ZEPHYRUM; k < f->optionum; k++)
    {
        constans GenitorParametrum* par
            = &f->parametra[f->optiones[k].parametrum];

        CREDO_F32_PROXIMUS (par->minimum, 0.0f, 0.00001f);
        CREDO_F32_PROXIMUS (par->maximum,
            (f32)(f->optiones[k].numerus - I), 0.00001f);
        CREDO_F32_PROXIMUS (par->gradus, 1.0f, 0.00001f);
    }
    /* derivata: partes verae (summa I), classis grani, rationes */
    genitor_petitio_ordinaria(g, &p);
    CREDO_AEQUALIS_S32 ((s32)genitor_derivata(g, &p, derivata),
        GRANITUM_DERIVATA);
    CREDO_F32_PROXIMUS (derivata[GRANITUM_QUARZUM], 0.28f, 0.0001f);
    CREDO_F32_PROXIMUS (derivata[GRANITUM_MICA], 0.02f, 0.0001f);
    p.valores[GRANITUM_QUARZUM] = 0.40f;
    (vacuum)genitor_derivata(g, &p, derivata);
    summa = 0.0f;
    per (k = ZEPHYRUM; k < GRANITUM_MINERALIA; k++)
    {
        summa += derivata[k];
    }
    CREDO_F32_PROXIMUS (summa, 1.0f, 0.0001f);
    CREDO_F32_PROXIMUS (derivata[GRANITUM_QUARZUM], 0.40f / 1.12f,
        0.0001f);
    CREDO_F32_PROXIMUS (derivata[GRANITUM_OBSCURA], 0.08f / 1.12f,
        0.0001f);
    /* petitio extra fines: derivata ex valoribus COACTIS */
    p.valores[GRANITUM_QUARZUM] = 7.0f;
    (vacuum)genitor_derivata(g, &p, alia);
    CREDO_F32_PROXIMUS (alia[GRANITUM_QUARZUM], 0.40f / 1.12f,
        0.0001f);
    /* classis grani: fines documenti 0.04 et 0.2 pollices */
    genitor_petitio_ordinaria(g, &p);
    p.valores[GRANITUM_GRANUM] = 0.02f;
    (vacuum)genitor_derivata(g, &p, derivata);
    CREDO_F32_PROXIMUS (derivata[GRANITUM_DERIVATUM_CLASSIS], 0.0f,
        0.0001f);
    CREDO_F32_PROXIMUS (derivata[GRANITUM_DERIVATUM_ACIES], 1.0f,
        0.0001f);
    p.valores[GRANITUM_GRANUM] = 0.12f;
    (vacuum)genitor_derivata(g, &p, derivata);
    CREDO_F32_PROXIMUS (derivata[GRANITUM_DERIVATUM_CLASSIS], 1.0f,
        0.0001f);
    /* medium classis mediae: granum normale dimidium */
    CREDO_F32_PROXIMUS (derivata[GRANITUM_DERIVATUM_ACIES], 0.5f,
        0.0001f);
    p.valores[GRANITUM_GRANUM] = 0.19f;
    (vacuum)genitor_derivata(g, &p, derivata);
    CREDO_F32_PROXIMUS (derivata[GRANITUM_DERIVATUM_CLASSIS], 1.0f,
        0.0001f);
    p.valores[GRANITUM_GRANUM] = 0.21f;
    (vacuum)genitor_derivata(g, &p, derivata);
    CREDO_F32_PROXIMUS (derivata[GRANITUM_DERIVATUM_CLASSIS], 2.0f,
        0.0001f);
    p.valores[GRANITUM_GRANUM] = 1.0f;
    (vacuum)genitor_derivata(g, &p, derivata);
    CREDO_F32_PROXIMUS (derivata[GRANITUM_DERIVATUM_ACIES], 0.0f,
        0.0001f);
    /* 2.4.2 rubigo: obscura sola, per fines suos */
    p.valores[GRANITUM_OBSCURA] = 0.02f;
    (vacuum)genitor_derivata(g, &p, derivata);
    CREDO_F32_PROXIMUS (derivata[GRANITUM_DERIVATUM_RUBIGO], 0.0f,
        0.0001f);
    /* 2.4.1 rotundatio: granum maximum sine obscuris 0.7 */
    CREDO_F32_PROXIMUS (derivata[GRANITUM_DERIVATUM_ROTUNDATIO], 0.7f,
        0.0001f);
    p.valores[GRANITUM_OBSCURA] = 0.11f;
    (vacuum)genitor_derivata(g, &p, derivata);
    CREDO_F32_PROXIMUS (derivata[GRANITUM_DERIVATUM_RUBIGO], 0.5f,
        0.0001f);
    CREDO_F32_PROXIMUS (derivata[GRANITUM_DERIVATUM_ROTUNDATIO],
        0.85f, 0.0001f);
    p.valores[GRANITUM_OBSCURA] = 0.20f;
    (vacuum)genitor_derivata(g, &p, derivata);
    CREDO_F32_PROXIMUS (derivata[GRANITUM_DERIVATUM_RUBIGO], 1.0f,
        0.0001f);
    CREDO_F32_PROXIMUS (derivata[GRANITUM_DERIVATUM_ROTUNDATIO], 1.0f,
        0.0001f);
    /* descriptiones derivatorum */
    CREDO_VERUM (genitor_derivatum(g, GRANITUM_DERIVATUM_CLASSIS)
        && genitor_derivatum(g, GRANITUM_DERIVATUM_CLASSIS)->optionum
            == III);
    CREDO_VERUM (strcmp(genitor_derivatum(g,
        GRANITUM_DERIVATUM_RUBIGO)->titulus, "rubigo") == ZEPHYRUM);
    CREDO_NIHIL (genitor_derivatum(g, GRANITUM_DERIVATA));
    CREDO_AEQUALIS_S32 ((s32)genitor_derivata(g, NIHIL, derivata),
        ZEPHYRUM);
    CREDO_AEQUALIS_S32 ((s32)genitor_derivata(g, &p, NIHIL),
        ZEPHYRUM);
}

/* granitum: color medius et moles */
/* media canalis texturae coloris materiae primae, 0 .. 255 */
interior f32
_media_texturae (
    constans Statua* s,
                i32  canalis)
{
    constans Imago* imago = &s->texturae[ZEPHYRUM];
    memoriae_index  n     = (memoriae_index)imago->latitudo
        * imago->altitudo;
    memoriae_index j;
               f32 summa = 0.0f;

    per (j = ZEPHYRUM; j < n; j++)
    {
        summa += (f32)imago->pixela[j * IV + canalis];
    }
    redde summa / (f32)n;
}

interior vacuum
_sectio_granitum (
    CredoContextus* c)
{
    constans Genitor* g        = genitor_granitum();
             Piscina* piscina  = _piscina();
      GenitorPetitio  p;
              Statua* s;
              Statua* alia;
                 f32  v[GRANITUM_PARAMETRA];
                 f32  color[III];
                 f32  alter[III];
                 f32  imum;
                 f32  summum;
                 i32  k;

    (vacuum)c;
    CREDO_F32_PROXIMUS (granitum_unitates(4.0f), 2.0f, 0.00001f);
    /* minerale UNUM: color eius ipse (partes pondus per summam) */
    memset(v, ZEPHYRUM, magnitudo(v));
    v[GRANITUM_QUARZUM] = 0.3f;
    granitum_color_medius(v, color);
    CREDO_F32_PROXIMUS (color[ZEPHYRUM], 176.0f, 0.01f);
    CREDO_F32_PROXIMUS (color[I], 178.0f, 0.01f);
    CREDO_F32_PROXIMUS (color[II], 180.0f, 0.01f);
    v[GRANITUM_TONUS_QUARZI] = 1.0f;
    granitum_color_medius(v, color);
    CREDO_F32_PROXIMUS (color[ZEPHYRUM], 104.0f, 0.01f);
    CREDO_F32_PROXIMUS (color[II], 94.0f, 0.01f);
    memset(v, ZEPHYRUM, magnitudo(v));
    v[GRANITUM_ORTHOCLASIUM]       = 1.0f;
    v[GRANITUM_COLOR_ORTHOCLASII]  = 4.0f;
    granitum_color_medius(v, color);
    CREDO_F32_PROXIMUS (color[ZEPHYRUM], 170.0f, 0.01f);
    CREDO_F32_PROXIMUS (color[I], 84.0f, 0.01f);
    CREDO_F32_PROXIMUS (color[II], 66.0f, 0.01f);
    v[GRANITUM_COLOR_ORTHOCLASII] = 2.0f;
    granitum_color_medius(v, color);
    CREDO_F32_PROXIMUS (color[I], 160.0f, 0.01f);
    memset(v, ZEPHYRUM, magnitudo(v));
    v[GRANITUM_PLAGIOCLASIUM]       = 1.0f;
    v[GRANITUM_TONUS_PLAGIOCLASII]  = 1.0f;
    granitum_color_medius(v, color);
    CREDO_F32_PROXIMUS (color[ZEPHYRUM], 140.0f, 0.01f);
    CREDO_F32_PROXIMUS (color[II], 146.0f, 0.01f);
    v[GRANITUM_TONUS_PLAGIOCLASII] = 0.5f;
    granitum_color_medius(v, color);
    CREDO_F32_PROXIMUS (color[ZEPHYRUM], 188.0f, 0.01f);
    memset(v, ZEPHYRUM, magnitudo(v));
    v[GRANITUM_OBSCURA] = 1.0f;
    granitum_color_medius(v, color);
    CREDO_F32_PROXIMUS (color[I], 32.0f, 0.01f);
    v[GRANITUM_GENUS_OBSCURORUM] = 1.0f;
    granitum_color_medius(v, color);
    CREDO_F32_PROXIMUS (color[I], 38.0f, 0.01f);
    v[GRANITUM_GENUS_OBSCURORUM] = 2.0f;
    granitum_color_medius(v, color);
    CREDO_F32_PROXIMUS (color[I], 35.0f, 0.01f);
    memset(v, ZEPHYRUM, magnitudo(v));
    v[GRANITUM_MICA] = 0.05f;
    granitum_color_medius(v, color);
    CREDO_F32_PROXIMUS (color[II], 190.0f, 0.01f);
    /* mixtura duorum: medium ponderatum */
    memset(v, ZEPHYRUM, magnitudo(v));
    v[GRANITUM_QUARZUM] = 0.3f;
    v[GRANITUM_OBSCURA] = 0.1f;
    granitum_color_medius(v, color);
    CREDO_F32_PROXIMUS (color[ZEPHYRUM], 0.75f * 176.0f + 0.25f * 36.0f,
        0.01f);
    /* argumenta NIHIL: nihil scribitur */
    alter[ZEPHYRUM] = -1.0f;
    granitum_color_medius(NIHIL, alter);
    CREDO_F32_PROXIMUS (alter[ZEPHYRUM], -1.0f, 0.00001f);
    granitum_color_medius(v, NIHIL);
    /* moles: mensurae in PEDIBUS, II pedes per unitatem; materia una
     * cum superficie genita - color, relevum, physica */
    genitor_petitio_ordinaria(g, &p);
    s = genitor_gignere(g, &p, piscina);
    CREDO_NECESSE (s != NIHIL);
    CREDO_AEQUALIS_S32 ((s32)s->indicum, XXX);
    CREDO_AEQUALIS_S32 ((s32)s->materiarum, I);
    CREDO_AEQUALIS_S32 ((s32)s->texturarum, III);
    CREDO_AEQUALIS_S32 ((s32)s->materiae[ZEPHYRUM].textura, ZEPHYRUM);
    CREDO_AEQUALIS_S32 ((s32)s->materiae[ZEPHYRUM].tabula_normalium,
        II);
    CREDO_AEQUALIS_S32 ((s32)s->materiae[ZEPHYRUM].tabula_physica,
        III);
    CREDO_AEQUALIS_S32 ((s32)s->texturae[ZEPHYRUM].latitudo,
        GRANITUM_SUPERFICIES_LATUS);
    CREDO_AEQUALIS_S32 ((s32)s->texturae[II].altitudo,
        GRANITUM_SUPERFICIES_LATUS);
    CREDO_VERUM (s->materiae[ZEPHYRUM].repetit_s
        && s->materiae[ZEPHYRUM].repetit_t);
    /* tegula XLVIII pollicum = II unitates; coordinatae ex loco
     * mundi: in lateribus u = (x + z) per tegulam, ergo ab
     * (-2.5 - 1.5) / 2 ad (2.5 + 1.5) / 2 */
    {
        f32 u_imum    = s->coordinatae[ZEPHYRUM];
        f32 u_summum  = s->coordinatae[ZEPHYRUM];
        i32 j;

        per (j = ZEPHYRUM; j < s->verticum; j++)
        {
            f32 u = s->coordinatae[j * II];

            u_imum    = u < u_imum ? u : u_imum;
            u_summum  = u > u_summum ? u : u_summum;
        }
        CREDO_F32_PROXIMUS (u_summum - u_imum, 4.0f, 0.0001f);
    }
    /* textura materiae superficies ipsa est, eodem semine */
    {
        GranitumSuperficiesPetitio superficies;
                     TexturaGenita t;

        granitum_superficies_ordinaria(p.valores, &superficies);
        superficies.semen = p.semen;
        CREDO_NECESSE (granitum_superficies_generare(&superficies,
            piscina, &t));
        CREDO_VERUM (memcmp(t.color.pixela,
            s->texturae[ZEPHYRUM].pixela,
            (memoriae_index)GRANITUM_SUPERFICIES_LATUS
                * GRANITUM_SUPERFICIES_LATUS * IV) == ZEPHYRUM);
        CREDO_VERUM (memcmp(t.normales.pixela,
            s->texturae[I].pixela,
            (memoriae_index)GRANITUM_SUPERFICIES_LATUS
                * GRANITUM_SUPERFICIES_LATUS * IV) == ZEPHYRUM);
        CREDO_VERUM (memcmp(t.physica.pixela,
            s->texturae[II].pixela,
            (memoriae_index)GRANITUM_SUPERFICIES_LATUS
                * GRANITUM_SUPERFICIES_LATUS * IV) == ZEPHYRUM);
    }
    _fines_axis(s, ZEPHYRUM, &imum, &summum);
    CREDO_F32_PROXIMUS (imum, -2.5f, 0.0001f);
    CREDO_F32_PROXIMUS (summum, 2.5f, 0.0001f);
    _fines_axis(s, I, &imum, &summum);
    CREDO_F32_PROXIMUS (imum, -0.5f, 0.0001f);
    CREDO_F32_PROXIMUS (summum, 4.0f, 0.0001f);
    _fines_axis(s, II, &imum, &summum);
    CREDO_F32_PROXIMUS (imum, -1.5f, 0.0001f);
    CREDO_F32_PROXIMUS (summum, 1.5f, 0.0001f);
    granitum_color_medius(p.valores, color);
    /* color in textura est: color materiae albus manet */
    per (k = ZEPHYRUM; k < III; k++)
    {
        CREDO_F32_PROXIMUS (s->materiae[ZEPHYRUM].color[k], 1.0f,
            0.0001f);
    }
    /* petra ordinaria cinerea est: canales prope pares */
    CREDO_VERUM (color[ZEPHYRUM] - color[II] < 12.0f
        && color[II] - color[ZEPHYRUM] < 12.0f);
    /* parametrum familiae colorem mutat, formam non */
    p.valores[GRANITUM_COLOR_ORTHOCLASII] = 3.0f;
    alia = genitor_gignere(g, &p, piscina);
    CREDO_NECESSE (alia != NIHIL);
    CREDO_VERUM (memcmp(alia->positiones, s->positiones,
        (memoriae_index)s->verticum * III * magnitudo(f32))
        == ZEPHYRUM);
    granitum_color_medius(p.valores, alter);
    /* roseum: rubrum manet, viride et caeruleum cadunt */
    CREDO_VERUM (alter[ZEPHYRUM] - alter[I] > 15.0f);
    CREDO_VERUM (alter[I] < color[I] - 10.0f);
    CREDO_VERUM (_media_texturae(alia, I) < _media_texturae(s, I)
        - 8.0f);
    CREDO_VERUM (_media_texturae(alia, ZEPHYRUM)
        > _media_texturae(alia, I) + 12.0f);
    /* semen aliud, grana alia */
    genitor_petitio_ordinaria(g, &p);
    p.semen  = XLI;
    alia     = genitor_gignere(g, &p, piscina);
    CREDO_NECESSE (alia != NIHIL);
    CREDO_VERUM (memcmp(alia->texturae[ZEPHYRUM].pixela,
        s->texturae[ZEPHYRUM].pixela, (memoriae_index)MXXIV)
        != ZEPHYRUM);
    /* plura obscura: petra obscurior */
    genitor_petitio_ordinaria(g, &p);
    p.valores[GRANITUM_OBSCURA] = 0.20f;
    granitum_color_medius(p.valores, alter);
    CREDO_VERUM (alter[I] < color[I] - 10.0f);
    /* parametrum proprium formam mutat */
    genitor_petitio_ordinaria(g, &p);
    p.valores[GRANITUM_PARAMETRA]  = 24.0f;
    alia                           = genitor_gignere(g, &p, piscina);
    CREDO_NECESSE (alia != NIHIL);
    _fines_axis(alia, I, &imum, &summum);
    CREDO_F32_PROXIMUS (summum, 12.0f, 0.0001f);
    /* 3.3 regimen iuncturarum: ex spatio MEDIO duorum ordinum -
     * supra LX pedes latum (0), a V ad LX medium (I), infra artum
     * (II) */
    {
        hic_manens constans f32 SPATIA[VII][III] = {
            { 6.0f, 8.0f, 1.0f }, { 100.0f, 100.0f, 0.0f },
            { 2.0f, 2.0f, 2.0f }, { 60.0f, 60.0f, 1.0f },
            { 5.0f, 5.0f, 1.0f }, { 4.0f, 5.0f, 2.0f },
            { 20.0f, 110.0f, 0.0f }
        };
        constans GenitorDerivatum* d = genitor_derivatum(g,
            GRANITUM_DERIVATUM_REGIMEN);
        f32 derivata[GENITOR_DERIVATA_MAXIMA];

        CREDO_NECESSE (d != NIHIL);
        CREDO_NON_NIHIL (strstr(d->descriptio, "3.3"));
        CREDO_AEQUALIS_I32 (d->optionum, III);
        CREDO_NON_NIHIL (strstr(d->optiones[ZEPHYRUM], "wide"));
        CREDO_NON_NIHIL (strstr(d->optiones[II], "close"));
        per (k = ZEPHYRUM; k < VII; k++)
        {
            genitor_petitio_ordinaria(g, &p);
            p.valores[GRANITUM_SPATIUM_PRIMUM]   = SPATIA[k][ZEPHYRUM];
            p.valores[GRANITUM_SPATIUM_ALTERUM]  = SPATIA[k][I];
            CREDO_AEQUALIS_I32 (genitor_derivata(g, &p, derivata),
                GRANITUM_DERIVATA);
            CREDO_F32_PROXIMUS (derivata[GRANITUM_DERIVATUM_REGIMEN],
                SPATIA[k][II], 0.0001f);
        }
    }
    piscina_destruere(piscina);
}

/* maximum normae ellipsoidis cellulae rectae (dimidia a, b, c circa
 * centrum in altitudine b): I in superficie ellipsoidis, III in
 * angulo cellulae */
interior f32
_norma_maxima (
    constans Statua* s,
                f32  a,
                f32  b,
                f32  d)
{
    f32 maxima = 0.0f;
    i32 k;

    per (k = ZEPHYRUM; k < s->verticum; k++)
    {
        f32 x = s->positiones[k * III] / a;
        f32 y = (s->positiones[k * III + I] - b) / b;
        f32 z = s->positiones[k * III + II] / d;
        f32 n = x * x + y * y + z * z;

        maxima = n > maxima ? n : maxima;
    }
    redde maxima;
}

/* numerus triangulorum quorum normalis a centro (0, altitudo, 0)
 * NON aversa est */
interior i32
_triangula_versa (
    constans Statua* s,
                f32  altitudo)
{
    i32 versa = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k + II < s->indicum; k += III)
    {
        constans f32* a = &s->positiones[s->indices[k] * III];
        constans f32* b = &s->positiones[s->indices[k + I] * III];
        constans f32* d = &s->positiones[s->indices[k + II] * III];
        StereometriaVector u = stereometria_vector(b[ZEPHYRUM]
            - a[ZEPHYRUM], b[I] - a[I], b[II] - a[II]);
        StereometriaVector w = stereometria_vector(d[ZEPHYRUM]
            - a[ZEPHYRUM], d[I] - a[I], d[II] - a[II]);
        StereometriaVector e = stereometria_vector(a[ZEPHYRUM],
            a[I] - altitudo, a[II]);

        si (stereometria_productum(stereometria_crux(u, w), e) <= 0.0f)
        {
            versa++;
        }
    }
    redde versa;
}

/* numerus triangulorum quorum normalis a medio verticum aversa est */
interior i32
_triangula_aversa_a_medio (
    constans Statua* s)
{
    f32 medium[III];
    i32 aversa = ZEPHYRUM;
    i32 k;

    medium[ZEPHYRUM] = medium[I] = medium[II] = 0.0f;
    per (k = ZEPHYRUM; k < s->verticum * III; k++)
    {
        medium[k % III] += s->positiones[k] / (f32)s->verticum;
    }
    per (k = ZEPHYRUM; k + II < s->indicum; k += III)
    {
        constans f32* a = &s->positiones[s->indices[k] * III];
        constans f32* b = &s->positiones[s->indices[k + I] * III];
        constans f32* d = &s->positiones[s->indices[k + II] * III];
        StereometriaVector u = stereometria_vector(b[ZEPHYRUM]
            - a[ZEPHYRUM], b[I] - a[I], b[II] - a[II]);
        StereometriaVector w = stereometria_vector(d[ZEPHYRUM]
            - a[ZEPHYRUM], d[I] - a[I], d[II] - a[II]);
        StereometriaVector e = stereometria_vector(a[ZEPHYRUM]
            - medium[ZEPHYRUM], a[I] - medium[I], a[II] - medium[II]);

        si (stereometria_productum(stereometria_crux(u, w), e) > 0.0f)
        {
            aversa++;
        }
    }
    redde aversa;
}

/* volumen solidi clausi (summa tetraedrorum ab origine) */
interior f32
_volumen (
    constans Statua* s)
{
    f32 summa = 0.0f;
    i32 k;

    per (k = ZEPHYRUM; k + II < s->indicum; k += III)
    {
        constans f32* a = &s->positiones[s->indices[k] * III];
        constans f32* b = &s->positiones[s->indices[k + I] * III];
        constans f32* d = &s->positiones[s->indices[k + II] * III];

        summa += stereometria_productum(stereometria_vector(
            a[ZEPHYRUM], a[I], a[II]), stereometria_crux(
                stereometria_vector(b[ZEPHYRUM], b[I], b[II]),
                stereometria_vector(d[ZEPHYRUM], d[I], d[II])));
    }
    redde (summa < 0.0f ? -summa : summa) / 6.0f;
}

/* pars areae superficiei cuius triangula a medio verticum NON aversa
 * sunt (solidum convexum clausum: nulla) */
interior f32
_pars_versa (
    constans Statua* s)
{
    f32 medium[III];
    f32 tota   = 0.0f;
    f32 versa  = 0.0f;
    i32 k;

    medium[ZEPHYRUM] = medium[I] = medium[II] = 0.0f;
    per (k = ZEPHYRUM; k < s->verticum * III; k++)
    {
        medium[k % III] += s->positiones[k] / (f32)s->verticum;
    }
    per (k = ZEPHYRUM; k + II < s->indicum; k += III)
    {
        constans f32* a = &s->positiones[s->indices[k] * III];
        constans f32* b = &s->positiones[s->indices[k + I] * III];
        constans f32* d = &s->positiones[s->indices[k + II] * III];
        StereometriaVector n = stereometria_crux(
            stereometria_vector(b[ZEPHYRUM] - a[ZEPHYRUM], b[I] - a[I],
                b[II] - a[II]),
            stereometria_vector(d[ZEPHYRUM] - a[ZEPHYRUM], d[I] - a[I],
                d[II] - a[II]));
        StereometriaVector e = stereometria_vector(a[ZEPHYRUM]
            - medium[ZEPHYRUM], a[I] - medium[I], a[II] - medium[II]);
                       f32 area = stereometria_longitudo(n);

        tota += area;
        si (!(stereometria_productum(n, e) > 0.0f))
        {
            versa += area;
        }
    }
    redde tota > 0.0f ? versa / tota : 0.0f;
}

/*
 * pars areae superficiei quae in @plana planis maximis iacet:
 * triangula secundum normales congregantur (intra X gradus), et
 * areae congregationum maximarum summantur. Saxum angulosum partem
 * magnam dat (facies paucae planae formam ferunt); tuber rotundum
 * parvam.
 */
interior f32
_pars_plana (
    constans Statua* s,
            Piscina* piscina,
                i32  plana)
{
    i32  triangula = s->indicum / III;
    f32* normales = (f32*)piscina_allocare(piscina,
        (memoriae_index)triangula * IV * magnitudo(f32));
    f32 tota   = 0.0f;
    f32 summa  = 0.0f;
    i32 k;
    i32 j;
    i32 p;

    si (!normales)
    {
        redde 0.0f;
    }
    per (k = ZEPHYRUM; k < triangula; k++)
    {
        constans f32* a = &s->positiones[s->indices[k * III] * III];
        constans f32* b = &s->positiones[s->indices[k * III + I] * III];
        constans f32* d = &s->positiones[s->indices[k * III + II]
            * III];
        StereometriaVector n = stereometria_crux(
            stereometria_vector(b[ZEPHYRUM] - a[ZEPHYRUM], b[I] - a[I],
                b[II] - a[II]),
            stereometria_vector(d[ZEPHYRUM] - a[ZEPHYRUM], d[I] - a[I],
                d[II] - a[II]));
                       f32 area = stereometria_longitudo(n);

        n = stereometria_scalare(n, 1.0f / (area > 0.0f ? area : 1.0f));
        normales[k * IV] = n.x;
        normales[k * IV + I] = n.y;
        normales[k * IV + II] = n.z;
        normales[k * IV + III] = area;
        tota += area;
    }
    per (p = ZEPHYRUM; p < plana; p++)
    {
        f32 maxima    = 0.0f;
        i32 optimum   = ZEPHYRUM;
        b32 inventum  = FALSUM;

        per (k = ZEPHYRUM; k < triangula; k++)
        {
            f32 area = 0.0f;

            si (!(normales[k * IV + III] > 0.0f))
            {
                perge;
            }
            per (j = ZEPHYRUM; j < triangula; j++)
            {
                si (   normales[k * IV] * normales[j * IV]
                    + normales[k * IV + I] * normales[j * IV + I]
                    + normales[k * IV + II] * normales[j * IV + II]
                    > 0.985f)
                {
                    area += normales[j * IV + III];
                }
            }
            si (area > maxima)
            {
                maxima    = area;
                optimum   = k;
                inventum  = VERUM;
            }
        }
        si (!inventum)
        {
            frange;
        }
        summa += maxima;
        /* congregatio electa tollitur */
        per (j = ZEPHYRUM; j < triangula; j++)
        {
            si (   j != optimum
                && normales[optimum * IV] * normales[j * IV]
                + normales[optimum * IV + I] * normales[j * IV + I]
                + normales[optimum * IV + II] * normales[j * IV + II]
                > 0.985f)
            {
                normales[j * IV + III] = 0.0f;
            }
        }
        normales[optimum * IV + III] = 0.0f;
    }
    redde tota > 0.0f ? summa / tota : 0.0f;
}

/* altitudo media (areis ponderata, supra @medium) triangulorum
 * quorum normalis nulli axi parallela est: in cellula recta facies
 * assularum solae */
interior f32
_altitudo_obliquorum (
    constans Statua* s,
                f32  medium)
{
    f32 tota   = 0.0f;
    f32 summa  = 0.0f;
    i32 k;

    per (k = ZEPHYRUM; k + II < s->indicum; k += III)
    {
        constans f32* a = &s->positiones[s->indices[k] * III];
        constans f32* b = &s->positiones[s->indices[k + I] * III];
        constans f32* d = &s->positiones[s->indices[k + II] * III];
        StereometriaVector n = stereometria_crux(
            stereometria_vector(b[ZEPHYRUM] - a[ZEPHYRUM], b[I] - a[I],
                b[II] - a[II]),
            stereometria_vector(d[ZEPHYRUM] - a[ZEPHYRUM], d[I] - a[I],
                d[II] - a[II]));
                       f32 area  = stereometria_longitudo(n);
                       f32 x     = n.x < 0.0f ? -n.x : n.x;
                       f32 y     = n.y < 0.0f ? -n.y : n.y;
                       f32 z     = n.z < 0.0f ? -n.z : n.z;

        si (   area > 0.0f && x < 0.99f * area && y < 0.99f * area
            && z < 0.99f * area)
        {
            tota   += area;
            summa  += area * ((a[I] + b[I] + d[I]) / 3.0f - medium);
        }
    }
    redde tota > 0.0f ? summa / tota : 0.0f;
}

/*
 * pars punctorum superficiei (X per triangulum) ubi textura coloris
 * CAMPUM PETRAE in loco suo refert (granitum_campus.h). 'origo':
 * locus petrae originis saxi, in unitatibus mundi (centrum cellulae,
 * minus motus sepulturae); saxum sine nutu.
 */
interior f32
_pars_congrua (
       constans Statua* s,
          constans f32* valores,
    StereometriaVector  origo)
{
         GranitumCampus  campus;
    GranitumCampusValor  v;
         constans Imago* imago    = &s->texturae[ZEPHYRUM];
                    f32  latus    = (f32)imago->latitudo;
                    f32  gradus   = 0.0f;
                    i32  puncta   = ZEPHYRUM;
                    i32  congrua  = ZEPHYRUM;
                    i32  k;
                    i32  j;

    /* texella per unitatem mundi: ex triangulo primo non evanido */
    per (k = ZEPHYRUM; k + II < s->indicum && !(gradus > 0.0f);
        k += III)
    {
        constans f32* a   = &s->positiones[s->indices[k] * III];
        constans f32* b   = &s->positiones[s->indices[k + I] * III];
        constans f32* ta  = &s->coordinatae[s->indices[k] * II];
        constans f32* tb  = &s->coordinatae[s->indices[k + I] * II];
                 f32  longe = stereometria_longitudo(
                     stereometria_vector(b[ZEPHYRUM] - a[ZEPHYRUM],
                         b[I] - a[I], b[II] - a[II]));
                 f32 gressus_s = (tb[ZEPHYRUM] - ta[ZEPHYRUM]) * latus;
                 f32 gressus_t = (tb[I] - ta[I]) * latus;

        si (longe > 0.001f)
        {
            gradus = (f32)sqrt((duplex)(gressus_s * gressus_s
                + gressus_t * gressus_t)) / longe;
        }
    }
    si (   !(gradus > 0.0f)
        || !granitum_campus_parare(valores, ZEPHYRUM, 24.0f / gradus,
            GRANITUM_CAMPUS_OMNIA, &campus))
    {
        redde 0.0f;
    }
    per (k = ZEPHYRUM; k + II < s->indicum; k += III)
    {
        constans f32* p[III];
        constans f32* t[III];

        per (j = ZEPHYRUM; j < III; j++)
        {
            p[j] = &s->positiones[s->indices[k + j] * III];
            t[j] = &s->coordinatae[s->indices[k + j] * II];
        }
        per (j = ZEPHYRUM; j < X; j++)
        {
            f32 a = 0.1f + 0.8f * (f32)fixus_fortuitum(k, j * II, 97u)
                / 65536.0f;
            f32 b = (1.0f - a) * (0.1f + 0.8f * (f32)fixus_fortuitum(
                k, j * II + I, 97u) / 65536.0f);
            f32 d = 1.0f - a - b;
            f32 locus[III];
            s32 partes[III];
            i32 x;
            i32 y;
            i32 n;
            b32 par = VERUM;

            per (n = ZEPHYRUM; n < III; n++)
            {
                locus[n] = p[ZEPHYRUM][n] * a + p[I][n] * b
                    + p[II][n] * d;
            }
            partes[ZEPHYRUM] = granitum_campus_partes((locus[ZEPHYRUM]
                + origo.x) * 24.0f);
            partes[I] = granitum_campus_partes((locus[I] + origo.y)
                * 24.0f);
            partes[II] = granitum_campus_partes((locus[II] + origo.z)
                * 24.0f);
            granitum_campus_legere(&campus, partes, &v);
            x = (i32)((t[ZEPHYRUM][ZEPHYRUM] * a + t[I][ZEPHYRUM] * b
                + t[II][ZEPHYRUM] * d) * latus);
            y = (i32)((t[ZEPHYRUM][I] * a + t[I][I] * b
                + t[II][I] * d) * latus);
            si (x >= imago->latitudo || y >= imago->altitudo)
            {
                puncta++;
                perge;
            }
            per (n = ZEPHYRUM; n < III; n++)
            {
                s32 octetus = (s32)imago->pixela[((memoriae_index)y
                    * imago->latitudo + x) * IV + n];
                s32 campi = (v.color[n] * CCLV) / 65536;

                si (octetus - campi > XX || campi - octetus > XX)
                {
                    par = FALSUM;
                }
            }
            puncta++;
            si (par)
            {
                congrua++;
            }
        }
    }
    redde puncta ? (f32)congrua / (f32)puncta : 0.0f;
}

/* centrum cellulae quam semen (et cella_prima) eligit, minus
 * dimidia altitudo saxi super humum iacentis: origo saxi in petra */
interior StereometriaVector
_origo_saxi (
    constans GenitorPetitio* p,
            constans Statua* s)
{
     GranitumIuncturae iuncturae;
    StereometriaVector centrum;
                   s32 indices[GRANITUM_IUNCTURAE_ORDINES];
                   f32 imum;
                   f32 summum;

    (vacuum)granitum_iuncturae_parare(p->valores, ZEPHYRUM,
        &iuncturae);
    indices[ZEPHYRUM] = (s32)(fixus_dispersio(p->semen, I, 211u) & 63u)
        - XXXII + (s32)p->valores[GRANITUM_PARAMETRA + IV];
    indices[I] = (s32)(fixus_dispersio(p->semen, II, 211u) & 63u)
        - XXXII + (s32)p->valores[GRANITUM_PARAMETRA + V];
    indices[II]  = (s32)(fixus_dispersio(p->semen, III, 211u) & 7u);
    centrum      = granitum_iuncturae_centrum(&iuncturae, indices);
    _fines_axis(s, I, &imum, &summum);
    centrum.y -= (summum - imum) * 0.5f;
    redde centrum;
}

/* saxum simplex: cellula sola, sine obliquitate, fracturis, assulis,
 * nutu */
interior vacuum
_saxum_simplex (
    GenitorPetitio* p)
{
    p->valores[GRANITUM_PARAMETRA + II]    = 6.0f;
    p->valores[GRANITUM_PARAMETRA + VI]    = 0.0f;
    p->valores[GRANITUM_PARAMETRA + VII]   = 0.0f;
    p->valores[GRANITUM_PARAMETRA + VIII]  = 0.0f;
    p->valores[GRANITUM_PARAMETRA + IX]    = 0.0f;
    /* tabula minima: probationes formae celeres */
    p->valores[GRANITUM_PARAMETRA + X]     = 0.0f;
}

interior vacuum
_sectio_saxum (
    CredoContextus* c)
{
    constans Genitor* g        = genitor_saxum();
             Piscina* piscina  = _piscina();
      GenitorPetitio  p;
       GenitorCoetus  coetus;
              Statua* s;
              Statua* alia;
                 f32  imum;
                 f32  summum;
                 f32  latitudo;
                 f32  prius   = 0.0f;
  StereometriaVector  origo_prima;
                 i32  mutata  = ZEPHYRUM;
                 i32  k;

    (vacuum)c;
    CREDO_NECESSE (g != NIHIL);
    CREDO_VERUM (genitores_invenire(&index_domus, "saxum") == g);
    CREDO_VERUM (g->familia == &GRANITUM_FAMILIA);
    CREDO_VERUM (g->familia == genitor_granitum()->familia);
    CREDO_AEQUALIS_S32 ((s32)genitor_parametra_numerus(g),
        GRANITUM_PARAMETRA + XI);
    CREDO_VERUM (genitor_parametra_numerus(g)
        <= GENITOR_PARAMETRA_MAXIMA);
    CREDO_AEQUALIS_S32 (genitor_parametrum_invenire(g, "rotunditas"),
        GRANITUM_PARAMETRA + I);
    CREDO_AEQUALIS_S32 (genitor_parametrum_invenire(g,
        "spatium_primum"),
        GRANITUM_SPATIUM_PRIMUM);
    CREDO_VERUM (genitor_coetum(g, IV, &coetus));
    CREDO_VERUM (strcmp(coetus.titulus, "9.2 boulder") == ZEPHYRUM);
    CREDO_AEQUALIS_S32 ((s32)coetus.primum, GRANITUM_PARAMETRA);
    CREDO_AEQUALIS_S32 ((s32)coetus.numerus, XI);
    CREDO_AEQUALIS_S32 (genitor_parametrum_invenire(g, "tabula"),
        GRANITUM_PARAMETRA + X);
    CREDO_AEQUALIS_S32 (genitor_parametrum_invenire(g, "obliquitas"),
        GRANITUM_PARAMETRA + VI);
    CREDO_AEQUALIS_S32 (genitor_parametrum_invenire(g, "fracturae"),
        GRANITUM_PARAMETRA + VII);
    CREDO_AEQUALIS_S32 (genitor_parametrum_invenire(g, "fragmenta"),
        GRANITUM_PARAMETRA + VIII);
    CREDO_AEQUALIS_S32 (genitor_parametrum_invenire(g, "nutus"),
        GRANITUM_PARAMETRA + IX);

    /* cellula recta: directio 0, sine variatione, sine rotundatione,
     * super humum. Spatia VI, VIII, IV pedum = III, IV, II unitates */
    genitor_petitio_ordinaria(g, &p);
    _saxum_simplex(&p);
    p.valores[GRANITUM_DIRECTIO] = 0.0f;
    p.valores[GRANITUM_VARIATIO] = 0.0f;
    p.valores[GRANITUM_PARAMETRA + I] = 0.0f;
    p.valores[GRANITUM_PARAMETRA + III] = 0.0f;
    s = genitor_gignere(g, &p, piscina);
    CREDO_NECESSE (s != NIHIL);
    /* sex facies planae: quaeque flabellum quattuor triangulorum
     * solum (margines curvi nulli) */
    CREDO_AEQUALIS_I32 (s->indicum, XXIV * III);
    /* solidum clausum: volumen cellulae */
    CREDO_F32_PROXIMUS (_volumen(s), 24.0f, 0.001f);
    CREDO_AEQUALIS_I32 (s->materiarum, I);
    CREDO_AEQUALIS_I32 (s->texturarum, III);
    CREDO_AEQUALIS_I32 (s->materiae[ZEPHYRUM].tabula_normalium, II);
    CREDO_AEQUALIS_I32 (s->materiae[ZEPHYRUM].tabula_physica, III);
    CREDO_AEQUALIS_I32 (s->texturae[ZEPHYRUM].latitudo, LXIV);
    CREDO_VERUM (s->materiae[ZEPHYRUM].repetit_s
        && s->materiae[ZEPHYRUM].repetit_t);
    _fines_axis(s, ZEPHYRUM, &imum, &summum);
    CREDO_F32_PROXIMUS (imum, -1.5f, 0.001f);
    CREDO_F32_PROXIMUS (summum, 1.5f, 0.001f);
    _fines_axis(s, I, &imum, &summum);
    CREDO_F32_PROXIMUS (imum, 0.0f, 0.001f);
    CREDO_F32_PROXIMUS (summum, 2.0f, 0.001f);
    _fines_axis(s, II, &imum, &summum);
    CREDO_F32_PROXIMUS (imum, -2.0f, 0.001f);
    CREDO_F32_PROXIMUS (summum, 2.0f, 0.001f);
    /* anguli acuti: angulus cellulae attingitur */
    CREDO_F32_PROXIMUS (_norma_maxima(s, 1.5f, 1.0f, 2.0f), 3.0f,
        0.001f);
    /* omnia triangula extra spectant */
    CREDO_AEQUALIS_I32 (_triangula_versa(s, 1.0f), ZEPHYRUM);
    /* idem bis: idem */
    alia = genitor_gignere(g, &p, piscina);
    CREDO_NECESSE (alia != NIHIL);
    CREDO_VERUM (memcmp(alia->positiones, s->positiones,
        (memoriae_index)s->verticum * III * magnitudo(f32))
        == ZEPHYRUM);

    /* rotunditas plena, secundum EXPOSITIONEM: mediae facies ubi
     * erant manent (fines iidem), costae et anguli cedunt. Solidum
     * est cellula radio 0.95 contracta et sphaera aucta: angulus
     * cellulae ad normam circa 1.6 venit (ellipsoides inscripta I
     * daret, angulus acutus III), volumen 18.18 */
    p.valores[GRANITUM_PARAMETRA + I] = 1.0f;
    alia = genitor_gignere(g, &p, piscina);
    CREDO_NECESSE (alia != NIHIL);
    CREDO_VERUM (alia->indicum > s->indicum);
    CREDO_VERUM (_volumen(alia) > 17.0f && _volumen(alia) < 18.2f);
    _fines_axis(alia, II, &imum, &summum);
    CREDO_F32_PROXIMUS (imum, -2.0f, 0.001f);
    CREDO_F32_PROXIMUS (summum, 2.0f, 0.001f);
    _fines_axis(alia, ZEPHYRUM, &imum, &summum);
    CREDO_F32_PROXIMUS (imum, -1.5f, 0.001f);
    CREDO_F32_PROXIMUS (summum, 1.5f, 0.001f);
    _fines_axis(alia, I, &imum, &summum);
    CREDO_F32_PROXIMUS (imum, 0.0f, 0.001f);
    CREDO_F32_PROXIMUS (summum, 2.0f, 0.001f);
    CREDO_F32_PROXIMUS (_norma_maxima(alia, 1.5f, 1.0f, 2.0f), 1.59f,
        0.05f);
    CREDO_AEQUALIS_I32 (_triangula_versa(alia, 1.0f), ZEPHYRUM);
    /* rotunditas media: inter utrumque; minima: anguli soli */
    p.valores[GRANITUM_PARAMETRA + I] = 0.5f;
    alia = genitor_gignere(g, &p, piscina);
    CREDO_NECESSE (alia != NIHIL);
    latitudo = _norma_maxima(alia, 1.5f, 1.0f, 2.0f);
    CREDO_F32_PROXIMUS (latitudo, 2.2f, 0.05f);
    CREDO_AEQUALIS_I32 (_triangula_versa(alia, 1.0f), ZEPHYRUM);
    p.valores[GRANITUM_PARAMETRA + I] = 0.1f;
    alia = genitor_gignere(g, &p, piscina);
    CREDO_NECESSE (alia != NIHIL);
    latitudo = _norma_maxima(alia, 1.5f, 1.0f, 2.0f);
    CREDO_VERUM (latitudo > 2.6f && latitudo < 2.95f);
    p.valores[GRANITUM_PARAMETRA + I] = 0.0f;

    /* sepultura dimidia: dimidium sub humo */
    p.valores[GRANITUM_PARAMETRA + III] = 0.5f;
    alia = genitor_gignere(g, &p, piscina);
    CREDO_NECESSE (alia != NIHIL);
    _fines_axis(alia, I, &imum, &summum);
    CREDO_F32_PROXIMUS (imum, -1.0f, 0.001f);
    CREDO_F32_PROXIMUS (summum, 1.0f, 0.001f);
    p.valores[GRANITUM_PARAMETRA + III] = 0.0f;

    /* mensura dimidia: cellula dimidia */
    p.valores[GRANITUM_PARAMETRA]  = 0.5f;
    alia                           = genitor_gignere(g, &p, piscina);
    CREDO_NECESSE (alia != NIHIL);
    _fines_axis(alia, ZEPHYRUM, &imum, &summum);
    CREDO_F32_PROXIMUS (summum - imum, 1.5f, 0.001f);
    _fines_axis(alia, I, &imum, &summum);
    CREDO_F32_PROXIMUS (imum, 0.0f, 0.001f);
    CREDO_F32_PROXIMUS (summum, 1.0f, 0.001f);
    _fines_axis(alia, II, &imum, &summum);
    CREDO_F32_PROXIMUS (summum - imum, 2.0f, 0.001f);
    p.valores[GRANITUM_PARAMETRA] = 1.0f;

    /* spatia et crusta proportiones ponunt */
    p.valores[GRANITUM_SPATIUM_PRIMUM] = 12.0f;
    p.valores[GRANITUM_CRUSTA] = 2.0f;
    alia = genitor_gignere(g, &p, piscina);
    CREDO_NECESSE (alia != NIHIL);
    _fines_axis(alia, ZEPHYRUM, &imum, &summum);
    CREDO_F32_PROXIMUS (summum - imum, 6.0f, 0.001f);
    _fines_axis(alia, I, &imum, &summum);
    CREDO_F32_PROXIMUS (summum, 1.0f, 0.001f);
    p.valores[GRANITUM_SPATIUM_PRIMUM]  = 6.0f;
    p.valores[GRANITUM_CRUSTA]          = 4.0f;

    /* facies V: cuneus (duo triangula et tria quadrilatera); IV:
     * alius; IX et XII: anguli abscisi. Omnes intra cellulam */
    per (k = IV; k <= XIV; k++)
    {
        p.valores[GRANITUM_PARAMETRA + II] = (f32)k;
        alia = genitor_gignere(g, &p, piscina);
        CREDO_NECESSE (alia != NIHIL);
        si (k == V)
        {
            CREDO_AEQUALIS_I32 (alia->indicum, XVIII * III);
            CREDO_F32_PROXIMUS (_volumen(alia), 12.0f, 0.001f);
        }
        si (k == VI)
        {
            CREDO_AEQUALIS_I32 (alia->indicum, s->indicum);
        }
        si (k > VI)
        {
            /* quisque angulus abscisus faciem trium angulorum addit
             * et tribus faciebus angulum */
            CREDO_VERUM (alia->indicum > s->indicum);
            /* sectio nova nihil addit (aliquando nihil tollit) */
            CREDO_VERUM (_volumen(alia) < prius + 0.001f);
        }
        si (k >= VI)
        {
            prius = _volumen(alia);
        }
        si (k == IV)
        {
            /* pyramis: quattuor triangula */
            CREDO_AEQUALIS_I32 (alia->indicum, XII * III);
            /* angulus cellulae: sexta pars */
            CREDO_F32_PROXIMUS (_volumen(alia), 4.0f, 0.001f);
        }
        /* omnia triangula a medio aversa: nulla facies inversa */
        CREDO_AEQUALIS_I32 (_triangula_aversa_a_medio(alia),
            alia->indicum / III);
        _fines_axis(alia, ZEPHYRUM, &imum, &summum);
        CREDO_VERUM (imum > -1.501f && summum < 1.501f);
        _fines_axis(alia, I, &imum, &summum);
        CREDO_F32_PROXIMUS (imum, 0.0f, 0.001f);
        CREDO_VERUM (summum < 2.001f);
        _fines_axis(alia, II, &imum, &summum);
        CREDO_VERUM (imum > -2.001f && summum < 2.001f);
    }
    /* sectiones multae multum tollunt */
    CREDO_VERUM (prius < 21.0f && prius > 12.0f);
    /* rotunditas plena in omni numero facierum: solidum clausum
     * manet (nulla facies inversa) et intra cellulam */
    p.valores[GRANITUM_PARAMETRA + I] = 1.0f;
    per (k = IV; k <= XII; k += (k < VI ? I : III))
    {
        p.valores[GRANITUM_PARAMETRA + II] = (f32)k;
        alia = genitor_gignere(g, &p, piscina);
        CREDO_NECESSE (alia != NIHIL);
        CREDO_AEQUALIS_I32 (_triangula_aversa_a_medio(alia),
            alia->indicum / III);
        _fines_axis(alia, ZEPHYRUM, &imum, &summum);
        CREDO_VERUM (imum > -1.501f && summum < 1.501f);
        /* nec in laminam collabitur */
        CREDO_VERUM (summum - imum > 1.0f);
        _fines_axis(alia, I, &imum, &summum);
        CREDO_VERUM (summum - imum > 0.7f && summum < 2.001f);
        _fines_axis(alia, II, &imum, &summum);
        CREDO_VERUM (summum - imum > 1.3f);
    }
    p.valores[GRANITUM_PARAMETRA + I]   = 0.0f;
    p.valores[GRANITUM_PARAMETRA + II]  = 6.0f;
    /* numerus non integer rotundatur */
    p.valores[GRANITUM_PARAMETRA + II] = 4.6f;
    alia = genitor_gignere(g, &p, piscina);
    CREDO_NECESSE (alia != NIHIL);
    CREDO_AEQUALIS_I32 (alia->indicum, XVIII * III);
    p.valores[GRANITUM_PARAMETRA + II] = 6.0f;

    /* OBLIQUITAS facies cellulae flectit: forma alia, solidum
     * clausum, volumen prope idem; fines paulum alii */
    p.valores[GRANITUM_PARAMETRA + VI] = 1.0f;
    alia = genitor_gignere(g, &p, piscina);
    CREDO_NECESSE (alia != NIHIL);
    CREDO_AEQUALIS_I32 (alia->indicum, s->indicum);
    CREDO_VERUM (memcmp(alia->positiones, s->positiones,
        (memoriae_index)s->verticum * III * magnitudo(f32))
        != ZEPHYRUM);
    CREDO_AEQUALIS_I32 (_triangula_aversa_a_medio(alia),
        alia->indicum / III);
    CREDO_VERUM (_volumen(alia) > 19.0f && _volumen(alia) < 29.0f);
    CREDO_VERUM (_volumen(alia) > 24.05f || _volumen(alia) < 23.95f);
    p.valores[GRANITUM_PARAMETRA + VI] = 0.0f;

    /* FRACTURAE serae partem solidi abscindunt: quaeque volumen
     * minuit et faciem addit */
    p.valores[GRANITUM_PARAMETRA + VII] = 1.0f;
    alia = genitor_gignere(g, &p, piscina);
    CREDO_NECESSE (alia != NIHIL);
    CREDO_VERUM (alia->indicum > s->indicum);
    latitudo = _volumen(alia);
    CREDO_VERUM (latitudo < 23.5f && latitudo > 12.0f);
    p.valores[GRANITUM_PARAMETRA + VII] = 2.0f;
    alia = genitor_gignere(g, &p, piscina);
    CREDO_NECESSE (alia != NIHIL);
    CREDO_VERUM (_volumen(alia) < latitudo - 0.05f);
    CREDO_VERUM (_volumen(alia) > 8.0f);
    CREDO_AEQUALIS_I32 (_triangula_aversa_a_medio(alia),
        alia->indicum / III);
    /* fractura sera DURA est: rotunditas plena eam non tollit -
     * solidum minus manet quam solidum rotundum sine fractura
     * (18.18), et facies eius plana est: triangula magna supersunt */
    p.valores[GRANITUM_PARAMETRA + I] = 1.0f;
    alia = genitor_gignere(g, &p, piscina);
    CREDO_NECESSE (alia != NIHIL);
    CREDO_VERUM (_volumen(alia) < 17.7f && _volumen(alia) > 15.6f);
    /* (fractura MOLLIS radium inscriptum minueret et cum saxo
     * rotundaretur: volumen circa 14.6 pro 16.6) */
    CREDO_AEQUALIS_I32 (_triangula_aversa_a_medio(alia),
        alia->indicum / III);
    p.valores[GRANITUM_PARAMETRA + I]    = 0.0f;
    p.valores[GRANITUM_PARAMETRA + VII]  = 0.0f;

    /* FRAGMENTA: assulae parvae - volumen paulum minuunt, facies
     * addunt */
    p.valores[GRANITUM_PARAMETRA + VIII] = 8.0f;
    alia = genitor_gignere(g, &p, piscina);
    CREDO_NECESSE (alia != NIHIL);
    CREDO_VERUM (alia->indicum > s->indicum + XII * III);
    CREDO_VERUM (_volumen(alia) < 23.99f && _volumen(alia) > 21.0f);
    CREDO_AEQUALIS_I32 (_triangula_aversa_a_medio(alia),
        alia->indicum / III);
    p.valores[GRANITUM_PARAMETRA + VIII] = 1.0f;
    alia = genitor_gignere(g, &p, piscina);
    CREDO_NECESSE (alia != NIHIL);
    CREDO_VERUM (_volumen(alia) < 23.999f && _volumen(alia) > 23.5f);
    /* assulae saepius ad IMUM (documenti iterationum 3.2): per
     * semina multa facies earum infra medium saxi iacent */
    p.valores[GRANITUM_PARAMETRA + VIII]  = 8.0f;
    latitudo                              = 0.0f;
    per (k = ZEPHYRUM; k < XVI; k++)
    {
        p.semen  = k;
        alia     = genitor_gignere(g, &p, piscina);
        CREDO_NECESSE (alia != NIHIL);
        latitudo += _altitudo_obliquorum(alia, 1.0f);
    }
    p.semen = ZEPHYRUM;
    CREDO_VERUM (latitudo / 16.0f < -0.3f);
    /* assulae quas rotunditas plena iam abstulit evanescunt: solidum
     * idem est ac sine eis */
    p.valores[GRANITUM_PARAMETRA + VIII] = 8.0f;
    p.valores[GRANITUM_PARAMETRA + I] = 1.0f;
    alia = genitor_gignere(g, &p, piscina);
    CREDO_NECESSE (alia != NIHIL);
    CREDO_VERUM (_volumen(alia) > 17.0f && _volumen(alia) < 18.2f);
    p.valores[GRANITUM_PARAMETRA + VIII]  = 0.0f;
    p.valores[GRANITUM_PARAMETRA + I]     = 0.0f;

    /* NUTUS saxum inclinat (X ad XX gradus ex XX): altius stat,
     * imum in humo manet, volumen idem */
    p.valores[GRANITUM_PARAMETRA + IX] = 20.0f;
    alia = genitor_gignere(g, &p, piscina);
    CREDO_NECESSE (alia != NIHIL);
    CREDO_AEQUALIS_I32 (alia->indicum, s->indicum);
    CREDO_F32_PROXIMUS (_volumen(alia), 24.0f, 0.01f);
    _fines_axis(alia, I, &imum, &summum);
    CREDO_F32_PROXIMUS (imum, 0.0f, 0.001f);
    CREDO_VERUM (summum > 2.3f && summum < 3.4f);
    p.valores[GRANITUM_PARAMETRA + IX] = 0.0f;

    prius = 0.0f;
    /* TUBER (documenti iterationum 10.4): saxum ordinarium formam in
     * faciebus paucis planis fert - tres congregationes normalium
     * maximae partem magnam areae tenent; rotunditas eam minuit,
     * sed solidum clausum manet cum omnibus rebus (sectiones,
     * fractura, assulae, nutus, obliquitas): nulla pars areae
     * mensurabilis introrsum spectat (assulae tenuissimae in
     * marginibus aliquando, infra partem vicies millesimam) */
    per (k = ZEPHYRUM; k < VIII; k++)
    {
        GenitorPetitio  q;
               Piscina* propria = _piscina();
                   f32  acuta;
                   f32  media;

        genitor_petitio_ordinaria(g, &q);
        q.semen = k;
        q.valores[GRANITUM_PARAMETRA + I] = 0.0f;
        alia = genitor_gignere(g, &q, propria);
        CREDO_NECESSE (alia != NIHIL);
        acuta = _pars_plana(alia, propria, III);
        CREDO_VERUM (acuta > 0.4f);
        CREDO_VERUM (_pars_versa(alia) < 0.00005f);
        q.valores[GRANITUM_PARAMETRA + I] = 0.35f;
        alia = genitor_gignere(g, &q, propria);
        CREDO_NECESSE (alia != NIHIL);
        media = _pars_plana(alia, propria, III);
        CREDO_VERUM (media > 0.3f && media < acuta + 0.02f);
        CREDO_VERUM (_pars_versa(alia) < 0.00005f);
        prius += media;
        q.valores[GRANITUM_PARAMETRA + I] = 1.0f;
        alia = genitor_gignere(g, &q, propria);
        CREDO_NECESSE (alia != NIHIL);
        CREDO_VERUM (_pars_plana(alia, propria, III) < media);
        CREDO_VERUM (_pars_versa(alia) < 0.00005f);
        CREDO_VERUM (alia->indicum / III < MMM + MMM);
        piscina_destruere(propria);
    }
    CREDO_VERUM (prius / 8.0f > 0.38f);

    /* sine variatione omnis cellula eadem: semen nihil mutat */
    p.semen  = XIII;
    alia     = genitor_gignere(g, &p, piscina);
    CREDO_NECESSE (alia != NIHIL);
    CREDO_VERUM (memcmp(alia->positiones, s->positiones,
        (memoriae_index)s->verticum * III * magnitudo(f32))
        == ZEPHYRUM);
    /* cum variatione semen cellulam aliam eligit: latitudines
     * variae, omnes intra fines variationis (III +- 0.9 * 0.3 * III) */
    p.valores[GRANITUM_VARIATIO]  = 0.3f;
    latitudo                      = 0.0f;
    per (k = ZEPHYRUM; k < VIII; k++)
    {
        p.semen  = k;
        alia     = genitor_gignere(g, &p, piscina);
        CREDO_NECESSE (alia != NIHIL);
        _fines_axis(alia, ZEPHYRUM, &imum, &summum);
        CREDO_VERUM (summum - imum > 2.18f && summum - imum < 3.82f);
        si (   k > ZEPHYRUM && (summum - imum > latitudo + 0.01f
            || summum - imum < latitudo - 0.01f))
        {
            mutata++;
        }
        latitudo = summum - imum;
    }
    CREDO_VERUM (mutata >= V);
    /* cella_prima vicinam eligit: latitudo secundum ordinem primum
     * mutatur; cella_altera secundum alterum */
    p.semen  = III;
    alia     = genitor_gignere(g, &p, piscina);
    CREDO_NECESSE (alia != NIHIL);
    _fines_axis(alia, ZEPHYRUM, &imum, &summum);
    latitudo = summum - imum;
    p.valores[GRANITUM_PARAMETRA + IV] = 1.0f;
    alia = genitor_gignere(g, &p, piscina);
    CREDO_NECESSE (alia != NIHIL);
    _fines_axis(alia, ZEPHYRUM, &imum, &summum);
    CREDO_VERUM (summum - imum > latitudo + 0.01f
        || summum - imum < latitudo - 0.01f);
    p.valores[GRANITUM_PARAMETRA + IV] = 0.0f;
    _fines_axis(alia, II, &imum, &summum);
    latitudo = summum - imum;
    p.valores[GRANITUM_PARAMETRA + V] = -1.0f;
    alia = genitor_gignere(g, &p, piscina);
    CREDO_NECESSE (alia != NIHIL);
    _fines_axis(alia, II, &imum, &summum);
    CREDO_VERUM (summum - imum > latitudo + 0.01f
        || summum - imum < latitudo - 0.01f);
    p.valores[GRANITUM_PARAMETRA + V] = 0.0f;

    /* TABULA SAXI: textura campum petrae in loco cellulae refert.
     * Saxum parvum (decima cellulae), grana magna, sine crystallis:
     * granum multa texella tenet */
    genitor_petitio_ordinaria(g, &p);
    _saxum_simplex(&p);
    p.valores[GRANITUM_DIRECTIO] = 0.0f;
    p.valores[GRANITUM_VARIATIO] = 0.0f;
    p.valores[GRANITUM_PARAMETRA] = 0.1f;
    p.valores[GRANITUM_PARAMETRA + I] = 0.0f;
    p.valores[GRANITUM_PARAMETRA + III] = 0.0f;
    p.valores[GRANITUM_PARAMETRA + X] = 2.0f;
    p.valores[GRANITUM_GRANUM] = 0.8f;
    p.valores[GRANITUM_AEQUALITAS] = 1.0f;
    p.valores[GRANITUM_CRYSTALLI] = 0.0f;
    p.semen = III;
    s = genitor_gignere(g, &p, piscina);
    CREDO_NECESSE (s != NIHIL);
    CREDO_AEQUALIS_I32 (s->texturae[ZEPHYRUM].latitudo, CCLVI);
    {
        StereometriaVector origo = _origo_saxi(&p, s);
        StereometriaVector falsa = origo;

        origo_prima = origo;
        CREDO_VERUM (_pars_congrua(s, p.valores, origo) > 0.85f);
        /* origo falsa (pedem motus): textura campum non refert -
         * mensura discernit */
        falsa.x += 0.5f;
        CREDO_VERUM (_pars_congrua(s, p.valores, falsa) < 0.6f);
    }
    /* idem bis: octeti iidem */
    alia = genitor_gignere(g, &p, piscina);
    CREDO_NECESSE (alia != NIHIL);
    CREDO_VERUM (memcmp(alia->texturae[ZEPHYRUM].pixela,
        s->texturae[ZEPHYRUM].pixela,
        (memoriae_index)CCLVI * CCLVI * IV) == ZEPHYRUM);
    /* cellula vicina: pars ALIA eiusdem petrae - textura alia, et
     * campum in loco SUO refert (granum trans iuncturam continuatur) */
    p.valores[GRANITUM_PARAMETRA + IV] = 1.0f;
    alia = genitor_gignere(g, &p, piscina);
    CREDO_NECESSE (alia != NIHIL);
    CREDO_VERUM (memcmp(alia->texturae[ZEPHYRUM].pixela,
        s->texturae[ZEPHYRUM].pixela,
        (memoriae_index)CCLVI * CCLVI * IV) != ZEPHYRUM);
    CREDO_VERUM (_pars_congrua(alia, p.valores, _origo_saxi(&p, alia))
        > 0.85f);
    CREDO_VERUM (_pars_congrua(alia, p.valores, origo_prima) < 0.6f);
    p.valores[GRANITUM_PARAMETRA + IV] = 0.0f;
    /* saxum ROTUNDATUM: locus texelli superficiem rotundam sequitur */
    p.valores[GRANITUM_PARAMETRA + I] = 0.6f;
    alia = genitor_gignere(g, &p, piscina);
    CREDO_NECESSE (alia != NIHIL);
    CREDO_VERUM (_pars_congrua(alia, p.valores, _origo_saxi(&p, alia))
        > 0.8f);
    /* tabula: mensura texturae */
    p.valores[GRANITUM_PARAMETRA + X] = 1.0f;
    alia = genitor_gignere(g, &p, piscina);
    CREDO_NECESSE (alia != NIHIL);
    CREDO_AEQUALIS_I32 (alia->texturae[ZEPHYRUM].latitudo, CXXVIII);
    CREDO_AEQUALIS_I32 (alia->texturae[I].latitudo, CXXVIII);
    CREDO_AEQUALIS_I32 (alia->texturae[II].latitudo, CXXVIII);

    /* parametrum familiae superficiem mutat, formam non */
    genitor_petitio_ordinaria(g, &p);
    s = genitor_gignere(g, &p, piscina);
    CREDO_NECESSE (s != NIHIL);
    p.valores[GRANITUM_COLOR_ORTHOCLASII] = 3.0f;
    alia = genitor_gignere(g, &p, piscina);
    CREDO_NECESSE (alia != NIHIL);
    CREDO_VERUM (memcmp(alia->positiones, s->positiones,
        (memoriae_index)s->verticum * III * magnitudo(f32))
        == ZEPHYRUM);
    CREDO_VERUM (_media_texturae(alia, I) < _media_texturae(s, I)
        - 8.0f);
    /* directio cellulam vertit: fines alii, altitudo eadem */
    genitor_petitio_ordinaria(g, &p);
    p.valores[GRANITUM_DIRECTIO]  = 110.0f;
    alia                          = genitor_gignere(g, &p, piscina);
    CREDO_NECESSE (alia != NIHIL);
    CREDO_VERUM (memcmp(alia->positiones, s->positiones,
        (memoriae_index)s->verticum * III * magnitudo(f32))
        != ZEPHYRUM);
    _fines_axis(s, I, &imum, &latitudo);
    _fines_axis(alia, I, &imum, &summum);
    CREDO_F32_PROXIMUS (summum, latitudo, 0.001f);
    piscina_destruere(piscina);
}

/* scopulus simplex: cellulae rectae (directio 0, sine variatione),
 * sine rotundatione, fractis, obliquitate, assulis, sepultura;
 * tabula minima. Cellula VI x VIII x IV pedum = III x IV x II
 * unitates */
interior vacuum
_scopulus_simplex (
    constans Genitor* g,
      GenitorPetitio* p,
                 f32  lata,
                 f32  longa,
                 f32  alta)
{
    genitor_petitio_ordinaria(g, p);
    p->valores[GRANITUM_DIRECTIO]          = 0.0f;
    p->valores[GRANITUM_VARIATIO]          = 0.0f;
    p->valores[GRANITUM_PARAMETRA]         = lata;
    p->valores[GRANITUM_PARAMETRA + I]     = longa;
    p->valores[GRANITUM_PARAMETRA + II]    = alta;
    p->valores[GRANITUM_PARAMETRA + III]   = 0.0f;
    p->valores[GRANITUM_PARAMETRA + IV]    = 0.0f;
    p->valores[GRANITUM_PARAMETRA + V]     = 0.0f;
    p->valores[GRANITUM_PARAMETRA + VI]    = 0.0f;
    p->valores[GRANITUM_PARAMETRA + VII]   = 0.0f;
    p->valores[GRANITUM_PARAMETRA + VIII]  = 0.0f;
    p->valores[GRANITUM_PARAMETRA + IX]    = 0.0f;
}

/* area in coordinatis texturae triangulorum reticuli quorum normalis
 * secundum x est (signum datum) */
interior f32
_area_texturae (
    constans GenitorSaxumRete* rete,
                          f32  signum)
{
    f32 summa = 0.0f;
    i32 k;

    per (k = ZEPHYRUM; k < rete->numerus; k++)
    {
        StereometriaVector n = stereometria_normalizare(
            stereometria_crux(
                stereometria_subtrahere(rete->anguli[k * III + I],
                    rete->anguli[k * III]),
                stereometria_subtrahere(rete->anguli[k * III + II],
                    rete->anguli[k * III])));
              constans f32* t = &rete->coordinatae[k * VI];
                       f32  a;

        si (n.x * signum < 0.9f)
        {
            perge;
        }
        a = (t[II] - t[ZEPHYRUM]) * (t[V] - t[I])
            - (t[IV] - t[ZEPHYRUM]) * (t[III] - t[I]);
        summa += (a < 0.0f ? -a : a) * 0.5f;
    }
    redde summa;
}

interior vacuum
_sectio_scopulus (
    CredoContextus* c)
{
       constans Genitor* g        = genitor_scopulus();
                Piscina* piscina  = _piscina();
         GenitorPetitio  p;
          GenitorCoetus  coetus;
    GenitorSaxumCellula  cellula;
       GenitorSaxumRete  rete;
         StatuaStructor* structor;
                 Statua* s;
                 Statua* alia;
                    f32  imum;
                    f32  summum;
                    f32  aperta;
                    f32  tecta;
                    s32  a;
                    s32  b;
                    s32  summa_plena    = ZEPHYRUM;
                    s32  summa_detrita  = ZEPHYRUM;
                    s32  ora            = ZEPHYRUM;
                    s32  media          = ZEPHYRUM;
                    i32  variae         = ZEPHYRUM;
                    i32  prior          = ZEPHYRUM;
                    i32  k;

    (vacuum)c;
    CREDO_NECESSE (g != NIHIL);
    CREDO_VERUM (genitores_invenire(&index_domus, "scopulus") == g);
    CREDO_VERUM (g->familia == &GRANITUM_FAMILIA);
    CREDO_AEQUALIS_S32 ((s32)genitor_parametra_numerus(g),
        GRANITUM_PARAMETRA + X);
    CREDO_VERUM (genitor_parametra_numerus(g)
        <= GENITOR_PARAMETRA_MAXIMA);
    CREDO_AEQUALIS_S32 (genitor_parametrum_invenire(g, "erosio"),
        GRANITUM_PARAMETRA + III);
    CREDO_AEQUALIS_S32 (genitor_parametrum_invenire(g, "tabula"),
        GRANITUM_PARAMETRA + IX);
    CREDO_VERUM (genitor_coetum(g, IV, &coetus));
    CREDO_VERUM (strcmp(coetus.titulus, "9.1 outcrop") == ZEPHYRUM);
    CREDO_AEQUALIS_S32 ((s32)coetus.numerus, X);

    /* COLUMNAE: sine erosione omnes plenae; extra fines nullae */
    _scopulus_simplex(g, &p, 5.0f, 4.0f, 4.0f);
    CREDO_AEQUALIS_S32 (genitor_scopulus_columna(NIHIL, I, ZEPHYRUM,
        ZEPHYRUM), ZEPHYRUM);
    per (a = ZEPHYRUM; a < V; a++)
    {
        per (b = ZEPHYRUM; b < IV; b++)
        {
            CREDO_AEQUALIS_S32 (genitor_scopulus_columna(p.valores,
                VII, a, b), IV);
        }
    }
    CREDO_AEQUALIS_S32 (genitor_scopulus_columna(p.valores, VII, V,
        ZEPHYRUM), ZEPHYRUM);
    CREDO_AEQUALIS_S32 (genitor_scopulus_columna(p.valores, VII,
        ZEPHYRUM, IV), ZEPHYRUM);
    CREDO_AEQUALIS_S32 (genitor_scopulus_columna(p.valores, VII, -I,
        ZEPHYRUM), ZEPHYRUM);
    /* erosio: nulla columna crescit; orae magis quam medium
     * deteruntur (per XVI semina); columna media numquam perit */
    _scopulus_simplex(g, &p, 5.0f, 5.0f, 5.0f);
    per (k = ZEPHYRUM; k < XVI; k++)
    {
        per (a = ZEPHYRUM; a < V; a++)
        {
            per (b = ZEPHYRUM; b < V; b++)
            {
                s32 dimidia;
                s32 plena;

                p.valores[GRANITUM_PARAMETRA + III] = 0.5f;
                dimidia = genitor_scopulus_columna(p.valores, k, a, b);
                p.valores[GRANITUM_PARAMETRA + III] = 1.0f;
                plena = genitor_scopulus_columna(p.valores, k, a, b);
                CREDO_VERUM (dimidia <= V && plena <= dimidia
                    && plena >= ZEPHYRUM);
                summa_plena    += dimidia;
                summa_detrita  += plena;
                si (   a == ZEPHYRUM || b == ZEPHYRUM || a == IV
                    || b == IV)
                {
                    ora += plena;
                }
                si (a == II && b == II)
                {
                    CREDO_VERUM (plena >= I);
                    media += plena;
                }
            }
        }
    }
    CREDO_VERUM (summa_detrita < summa_plena);
    /* crusta una, erosio plena: columna media manet per omnia
     * semina (sine regula in parte seminum periret) */
    _scopulus_simplex(g, &p, 3.0f, 3.0f, 1.0f);
    p.valores[GRANITUM_PARAMETRA + III] = 1.0f;
    per (k = ZEPHYRUM; k < XXXII; k++)
    {
        CREDO_AEQUALIS_S32 (genitor_scopulus_columna(p.valores, k, I,
            I), I);
    }
    CREDO_VERUM (summa_plena < XVI * XXV * V);
    /* XVI columnae orae per semen: media orae minor quam medii */
    CREDO_VERUM (ora * I < media * XVI);

    /* CELLULA UNA: ut saxum cellulae - XXIV triangula, volumen
     * cellulae, super humum */
    _scopulus_simplex(g, &p, 1.0f, 1.0f, 1.0f);
    s = genitor_gignere(g, &p, piscina);
    CREDO_NECESSE (s != NIHIL);
    CREDO_AEQUALIS_I32 (s->indicum, XXIV * III);
    CREDO_F32_PROXIMUS (_volumen(s), 24.0f, 0.001f);
    CREDO_AEQUALIS_I32 (s->materiarum, I);
    CREDO_AEQUALIS_I32 (s->texturarum, III);
    CREDO_AEQUALIS_I32 (s->texturae[ZEPHYRUM].latitudo, LXIV);
    _fines_axis(s, I, &imum, &summum);
    CREDO_F32_PROXIMUS (imum, 0.0f, 0.001f);
    CREDO_F32_PROXIMUS (summum, 2.0f, 0.001f);
    _fines_axis(s, ZEPHYRUM, &imum, &summum);
    CREDO_F32_PROXIMUS (imum, -1.5f, 0.001f);
    CREDO_F32_PROXIMUS (summum, 1.5f, 0.001f);
    /* sepultura: pars crustae imae sub humo */
    p.valores[GRANITUM_PARAMETRA + VIII] = 0.5f;
    alia = genitor_gignere(g, &p, piscina);
    CREDO_NECESSE (alia != NIHIL);
    _fines_axis(alia, I, &imum, &summum);
    CREDO_F32_PROXIMUS (imum, -1.0f, 0.001f);
    CREDO_F32_PROXIMUS (summum, 1.0f, 0.001f);
    /* tabula: latus texturae cuiusque cellulae */
    p.valores[GRANITUM_PARAMETRA + VIII] = 0.0f;
    p.valores[GRANITUM_PARAMETRA + IX] = 1.0f;
    alia = genitor_gignere(g, &p, piscina);
    CREDO_NECESSE (alia != NIHIL);
    CREDO_AEQUALIS_I32 (alia->texturae[ZEPHYRUM].latitudo, CXXVIII);

    /* DUAE secundum ordinem primum: latitudo dupla circa originem,
     * materia cuique cellulae */
    _scopulus_simplex(g, &p, 2.0f, 1.0f, 1.0f);
    s = genitor_gignere(g, &p, piscina);
    CREDO_NECESSE (s != NIHIL);
    CREDO_F32_PROXIMUS (_volumen(s), 48.0f, 0.001f);
    CREDO_AEQUALIS_I32 (s->materiarum, II);
    CREDO_AEQUALIS_I32 (s->texturarum, VI);
    _fines_axis(s, ZEPHYRUM, &imum, &summum);
    CREDO_F32_PROXIMUS (imum, -3.0f, 0.001f);
    CREDO_F32_PROXIMUS (summum, 3.0f, 0.001f);
    /* crustae: altitudo */
    _scopulus_simplex(g, &p, 1.0f, 2.0f, 3.0f);
    s = genitor_gignere(g, &p, piscina);
    CREDO_NECESSE (s != NIHIL);
    CREDO_F32_PROXIMUS (_volumen(s), 144.0f, 0.01f);
    _fines_axis(s, I, &imum, &summum);
    CREDO_F32_PROXIMUS (summum, 6.0f, 0.001f);
    _fines_axis(s, II, &imum, &summum);
    CREDO_F32_PROXIMUS (summum - imum, 8.0f, 0.001f);
    /* III x III x III plena: cellula media undique tecta NON
     * struitur, nec media crustae imae (humus eam tegit) - XXV
     * materiae (ultra XVI: limes structoris auctus) */
    _scopulus_simplex(g, &p, 3.0f, 3.0f, 3.0f);
    s = genitor_gignere(g, &p, piscina);
    CREDO_NECESSE (s != NIHIL);
    CREDO_AEQUALIS_I32 (s->materiarum, XXV);
    CREDO_AEQUALIS_I32 (s->texturarum, XXV * III);
    CREDO_F32_PROXIMUS (_volumen(s), 25.0f * 24.0f, 0.05f);
    /* idem bis: idem */
    alia = genitor_gignere(g, &p, piscina);
    CREDO_NECESSE (alia != NIHIL);
    CREDO_AEQUALIS_I32 (alia->verticum, s->verticum);
    CREDO_VERUM (memcmp(alia->positiones, s->positiones,
        (memoriae_index)s->verticum * III * magnitudo(f32))
        == ZEPHYRUM);
    /* erosio et semen: scopuli varii, minores quam moles plena */
    p.valores[GRANITUM_PARAMETRA + III] = 0.6f;
    per (k = ZEPHYRUM; k < VIII; k++)
    {
        p.semen  = k;
        alia     = genitor_gignere(g, &p, piscina);
        CREDO_NECESSE (alia != NIHIL);
        CREDO_VERUM (alia->materiarum < XXV);
        CREDO_VERUM (alia->materiarum >= I);
        si (k > ZEPHYRUM && alia->indicum != prior)
        {
            variae++;
        }
        prior = alia->indicum;
    }
    CREDO_VERUM (variae >= V);
    /* rotunditas et fracta formam mutant: triangula plura */
    _scopulus_simplex(g, &p, 2.0f, 2.0f, 1.0f);
    s = genitor_gignere(g, &p, piscina);
    CREDO_NECESSE (s != NIHIL);
    p.valores[GRANITUM_PARAMETRA + IV] = 0.3f;
    alia = genitor_gignere(g, &p, piscina);
    CREDO_NECESSE (alia != NIHIL);
    CREDO_VERUM (alia->indicum > s->indicum);
    CREDO_VERUM (_volumen(alia) < _volumen(s));
    p.valores[GRANITUM_PARAMETRA + IV] = 0.0f;
    p.valores[GRANITUM_PARAMETRA + V] = 1.0f;
    alia = genitor_gignere(g, &p, piscina);
    CREDO_NECESSE (alia != NIHIL);
    CREDO_VERUM (_volumen(alia) < _volumen(s) - 1.0f);

    /* genitor_saxum_cellulam: recusationes; LATUS TECTUM texella
     * pauciora accipit (pars areae 0.35 x 0.35), apertum plura */
    structor = statua_structor_creare(piscina);
    CREDO_NECESSE (structor != NIHIL);
    _scopulus_simplex(g, &p, 1.0f, 1.0f, 1.0f);
    cellula.valores            = p.valores;
    cellula.indices[ZEPHYRUM]  = I;
    cellula.indices[I]         = II;
    cellula.indices[II]        = III;
    cellula.mensura            = 1.0f;
    cellula.rotunditas         = 0.0f;
    cellula.obliquitas         = 0.0f;
    cellula.facies             = VI;
    cellula.fracturae          = ZEPHYRUM;
    cellula.fragmenta          = ZEPHYRUM;
    cellula.tabula             = I;
    cellula.tecta              = ZEPHYRUM;
    CREDO_FALSUM (genitor_saxum_cellulam(NIHIL, piscina, &cellula,
        &rete));
    CREDO_FALSUM (genitor_saxum_cellulam(structor, NIHIL, &cellula,
        &rete));
    CREDO_FALSUM (genitor_saxum_cellulam(structor, piscina, NIHIL,
        &rete));
    CREDO_FALSUM (genitor_saxum_cellulam(structor, piscina, &cellula,
        NIHIL));
    CREDO_VERUM (genitor_saxum_cellulam(structor, piscina, &cellula,
        &rete));
    CREDO_AEQUALIS_I32 (rete.numerus, XXIV);
    CREDO_AEQUALIS_S32 (rete.materia, ZEPHYRUM);
    /* centrum cellulae (I, II, III): spatia III, IV, II unitatum */
    CREDO_F32_PROXIMUS (rete.centrum.x, 4.5f, 0.001f);
    CREDO_F32_PROXIMUS (rete.centrum.y, 7.0f, 0.001f);
    aperta = _area_texturae(&rete, 1.0f);
    CREDO_VERUM (aperta > 0.0f);
    cellula.tecta = II;
    CREDO_VERUM (genitor_saxum_cellulam(structor, piscina, &cellula,
        &rete));
    CREDO_AEQUALIS_S32 (rete.materia, I);
    tecta = _area_texturae(&rete, 1.0f);
    CREDO_VERUM (tecta > 0.0f && tecta < aperta * 0.3f);
    /* latus adversum, non tectum, texella plura accipit quam prius
     * (tabula eadem inter pauciores dividitur) */
    CREDO_VERUM (_area_texturae(&rete, -1.0f) > aperta);
}

/* cautes simplex: cellulae rectae (directio 0, sine variatione),
 * sine erosione, rimis, tempestate, cavis, fracturis, ruina,
 * sepultura; cella reticuli 0.25. Cellula III x IV x II unitates */
/* angulus molis III x IV x II non attritae: verus 5.5; reticulum
 * hebes circa 5.3 attingit */
#define ANGULUS_ACUTUS  5.42f

interior vacuum
_cautes_simplex (
    constans Genitor* g,
      GenitorPetitio* p,
                 f32  lata,
                 f32  longa,
                 f32  alta)
{
    i32 k;

    genitor_petitio_ordinaria(g, p);
    p->valores[GRANITUM_DIRECTIO]        = 0.0f;
    p->valores[GRANITUM_VARIATIO]        = 0.0f;
    p->valores[GRANITUM_PARAMETRA]       = lata;
    p->valores[GRANITUM_PARAMETRA + I]   = longa;
    p->valores[GRANITUM_PARAMETRA + II]  = alta;
    per (k = III; k < XII; k++)
    {
        p->valores[GRANITUM_PARAMETRA + k] = 0.0f;
    }
    p->valores[GRANITUM_PARAMETRA + XII] = 2.0f;
}

interior vacuum
_sectio_cautes (
    CredoContextus* c)
{
    constans Genitor* g        = genitor_cautes();
             Piscina* piscina  = _piscina();
      GenitorPetitio  p;
       GenitorCoetus  coetus;
              Statua* s;
              Statua* alia;
                 f32  imum;
                 f32  summum;
                 f32  culmen;
                 i32  k;

    (vacuum)c;
    CREDO_NECESSE (g != NIHIL);
    CREDO_VERUM (genitores_invenire(&index_domus, "cautes") == g);
    CREDO_VERUM (g->familia == &GRANITUM_FAMILIA);
    CREDO_VERUM (g->gressibilis);
    CREDO_AEQUALIS_S32 ((s32)genitor_parametra_numerus(g),
        GRANITUM_PARAMETRA + XIII);
    CREDO_VERUM (genitor_parametra_numerus(g)
        <= GENITOR_PARAMETRA_MAXIMA);
    /* quattuor prima eadem ac scopuli (columnae communes) */
    CREDO_AEQUALIS_S32 (genitor_parametrum_invenire(g, "latitudo"),
        genitor_parametrum_invenire(genitor_scopulus(), "latitudo"));
    CREDO_AEQUALIS_S32 (genitor_parametrum_invenire(g, "erosio"),
        genitor_parametrum_invenire(genitor_scopulus(), "erosio"));
    CREDO_AEQUALIS_S32 (genitor_parametrum_invenire(g, "cella"),
        GRANITUM_PARAMETRA + XII);
    CREDO_VERUM (genitor_coetum(g, IV, &coetus));
    CREDO_VERUM (strcmp(coetus.titulus, "9.1 outcrop (volume)")
        == ZEPHYRUM);
    CREDO_AEQUALIS_S32 ((s32)coetus.numerus, XIII);

    /* CELLULA UNA: moles III x IV, II alta super humum, reticulum
     * unum materiae unius sine textura, infra humum apertum */
    _cautes_simplex(g, &p, 1.0f, 1.0f, 1.0f);
    s = genitor_gignere(g, &p, piscina);
    CREDO_NECESSE (s != NIHIL);
    CREDO_AEQUALIS_S32 ((s32)s->materiarum, I);
    /* tegula graniti PROIECTA: tres tabulae, latus II unitatum
     * (XLVIII pollices), utrimque repetens */
    CREDO_AEQUALIS_S32 ((s32)s->texturarum, III);
    CREDO_F32_PROXIMUS (s->materiae[ZEPHYRUM].proiecta, 2.0f, 0.001f);
    CREDO_F32_PROXIMUS (s->materiae[ZEPHYRUM].mixtio, 5.3f, 0.001f);
    /* TEMPESTAS: coordinatae PONDERA sunt. Moles sola sub caelo:
     * vertex in summo plane apertus (expositio I) sine stria;
     * vertex in latere paulo sub ora summa striam fert, in imo
     * latere (plus III unitates sub ora... moles II alta: omnes
     * intra) minorem quam prope oram */
    CREDO_F32_PROXIMUS (s->materiae[ZEPHYRUM].tempestas, 1.0f,
        0.001f);
    CREDO_VERUM (s->materiae[ZEPHYRUM].nivalis);
    {
        i32 k;
        f32 expositio_summi  = -1.0f;
        f32 stria_summi      = -1.0f;
        f32 stria_alta       = -1.0f;
        f32 stria_infima     = -1.0f;
        b32 intra            = VERUM;

        per (k = ZEPHYRUM; k < s->verticum; k++)
        {
            f32 x = s->positiones[k * III];
            f32 y = s->positiones[k * III + I];
            f32 z = s->positiones[k * III + II];
            f32 e = s->coordinatae[k * II];
            f32 t = s->coordinatae[k * II + I];

            si (e < 0.0f || e > 1.0f || t < 0.0f || t > 1.0f)
            {
                intra = FALSUM;
            }
            si (   y > 1.9f && x > -0.5f && x < 0.5f && z > -0.5f
                && z < 0.5f)
            {
                expositio_summi  = e;
                stria_summi      = t;
            }
            si (x > 1.4f && z > -0.5f && z < 0.5f)
            {
                si (y > 1.2f && y < 1.6f)
                {
                    stria_alta = t;
                }
                si (y > 0.2f && y < 0.5f)
                {
                    stria_infima = t;
                }
            }
        }
        CREDO_VERUM (intra);
        CREDO_F32_PROXIMUS (expositio_summi, 1.0f, 0.001f);
        CREDO_F32_PROXIMUS (stria_summi, 0.0f, 0.001f);
        CREDO_VERUM (stria_alta > 0.6f);
        CREDO_VERUM (stria_infima > 0.2f
            && stria_infima + 0.2f < stria_alta);
    }
    CREDO_VERUM (s->materiae[ZEPHYRUM].repetit_s
        && s->materiae[ZEPHYRUM].repetit_t);
    CREDO_VERUM (s->materiae[ZEPHYRUM].tabula_normalium > ZEPHYRUM
        && s->materiae[ZEPHYRUM].tabula_physica > ZEPHYRUM);
    CREDO_VERUM (s->indicum / III > D);
    _fines_axis(s, ZEPHYRUM, &imum, &summum);
    CREDO_F32_PROXIMUS (imum, -1.5f, 0.13f);
    CREDO_F32_PROXIMUS (summum, 1.5f, 0.13f);
    _fines_axis(s, II, &imum, &summum);
    CREDO_F32_PROXIMUS (imum, -2.0f, 0.13f);
    CREDO_F32_PROXIMUS (summum, 2.0f, 0.13f);
    _fines_axis(s, I, &imum, &summum);
    CREDO_F32_PROXIMUS (summum, 2.0f, 0.13f);
    CREDO_VERUM (imum < -0.2f && imum > -0.6f);
    culmen = summum;
    /* reticulum ACUTUM: angulus molis non attritae prope angulum
     * verum (1.5, 2, 2) est; reticulum hebes eum cella fere tota
     * praecidit */
    {
        f32 angulus = -1.0e9f;

        per (k = ZEPHYRUM; k < s->verticum; k++)
        {
            f32 d = s->positiones[k * III]
                + s->positiones[k * III + I]
                + s->positiones[k * III + II];

            angulus = d > angulus ? d : angulus;
        }
        CREDO_F32_PROXIMUS (angulus, 5.5f, 5.5f - ANGULUS_ACUTUS);
    }
    /* omnia triangula a medio aversa (nullum introrsum versum) */
    CREDO_AEQUALIS_I32 (_triangula_aversa_a_medio(s),
        s->indicum / III);
    /* idem bis idem */
    alia = genitor_gignere(g, &p, piscina);
    CREDO_NECESSE (alia != NIHIL);
    CREDO_VERUM (_statuae_aequales(s, alia));
    /* sepultura molem deprimit */
    p.valores[GRANITUM_PARAMETRA + XI] = 0.5f;
    alia = genitor_gignere(g, &p, piscina);
    CREDO_NECESSE (alia != NIHIL);
    _fines_axis(alia, I, &imum, &summum);
    CREDO_F32_PROXIMUS (summum, 1.0f, 0.13f);
    p.valores[GRANITUM_PARAMETRA + XI] = 0.0f;
    /* cella reticuli: subtilior plura triangula */
    p.valores[GRANITUM_PARAMETRA + XII] = 0.0f;
    alia = genitor_gignere(g, &p, piscina);
    CREDO_NECESSE (alia != NIHIL);
    CREDO_VERUM (alia->indicum * II < s->indicum);
    p.valores[GRANITUM_PARAMETRA + XII] = 2.0f;
    /* TEMPESTAS: culmen non surgit, forma mutatur; radius ad summum
     * solum quoque mutat */
    p.valores[GRANITUM_PARAMETRA + VI] = 0.5f;
    alia = genitor_gignere(g, &p, piscina);
    CREDO_NECESSE (alia != NIHIL);
    CREDO_FALSUM (_statuae_aequales(s, alia));
    _fines_axis(alia, I, &imum, &summum);
    CREDO_VERUM (summum < culmen + 0.001f);
    _fines_axis(alia, ZEPHYRUM, &imum, &summum);
    CREDO_VERUM (summum < 1.5f + 0.001f && summum > 1.2f);
    p.valores[GRANITUM_PARAMETRA + VI] = 0.0f;
    p.valores[GRANITUM_PARAMETRA + VII] = 0.6f;
    alia = genitor_gignere(g, &p, piscina);
    CREDO_NECESSE (alia != NIHIL);
    CREDO_FALSUM (_statuae_aequales(s, alia));
    p.valores[GRANITUM_PARAMETRA + VII]  = 0.0f;
    /* FRACTURA: aliquid aufert */
    p.valores[GRANITUM_PARAMETRA + IX] = 2.0f;
    alia = genitor_gignere(g, &p, piscina);
    CREDO_NECESSE (alia != NIHIL);
    CREDO_FALSUM (_statuae_aequales(s, alia));
    p.valores[GRANITUM_PARAMETRA + IX] = 0.0f;
    /* RUINA: moles ad pedem extra vestigium */
    p.valores[GRANITUM_PARAMETRA + X] = 6.0f;
    alia = genitor_gignere(g, &p, piscina);
    CREDO_NECESSE (alia != NIHIL);
    CREDO_VERUM (alia->indicum > s->indicum);
    _fines_axis(alia, I, &imum, &summum);
    CREDO_F32_PROXIMUS (summum, culmen, 0.001f);
    p.valores[GRANITUM_PARAMETRA + X] = 0.0f;
    /* COLUMNA MEDIA numquam excidit: columna una trium crustarum
     * cavis plenis per VIII semina culmen servat */
    _cautes_simplex(g, &p, 1.0f, 1.0f, 3.0f);
    p.valores[GRANITUM_PARAMETRA + VIII] = 0.6f;
    per (k = ZEPHYRUM; k < VIII; k++)
    {
        p.semen  = (i32)k;
        alia     = genitor_gignere(g, &p, piscina);
        CREDO_NECESSE (alia != NIHIL);
        _fines_axis(alia, I, &imum, &summum);
        CREDO_F32_PROXIMUS (summum, 6.0f, 0.13f);
    }

    /* ACERVUS III x III x III plenus: mensurae; corpus UNUM (nulla
     * rima inter cellulas: triangula pauciora quam XXVII cellulae
     * singulae haberent) */
    _cautes_simplex(g, &p, 3.0f, 3.0f, 3.0f);
    s = genitor_gignere(g, &p, piscina);
    CREDO_NECESSE (s != NIHIL);
    _fines_axis(s, ZEPHYRUM, &imum, &summum);
    CREDO_F32_PROXIMUS (imum, -4.5f, 0.13f);
    CREDO_F32_PROXIMUS (summum, 4.5f, 0.13f);
    _fines_axis(s, I, &imum, &summum);
    CREDO_F32_PROXIMUS (summum, 6.0f, 0.13f);
    {
        /* superficies circiter 108 + 2 x (9 + 12) x 6.5 = 381
         * unitates quadratae; cella 0.25: circa 12200 triangula */
        i32 triangula = s->indicum / III;

        CREDO_VERUM (triangula > 10000 && triangula < 14500);
    }
    /* RIMAE: iuncturae apertae superficiem augent, culmen manet */
    p.valores[GRANITUM_PARAMETRA + IV] = 1.0f;
    p.valores[GRANITUM_PARAMETRA + V] = 0.6f;
    alia = genitor_gignere(g, &p, piscina);
    CREDO_NECESSE (alia != NIHIL);
    CREDO_VERUM (alia->indicum > s->indicum + C * III);
    _fines_axis(alia, I, &imum, &summum);
    CREDO_F32_PROXIMUS (summum, 6.0f, 0.13f);
    _fines_axis(alia, ZEPHYRUM, &imum, &summum);
    CREDO_F32_PROXIMUS (summum, 4.5f, 0.13f);
    p.valores[GRANITUM_PARAMETRA + IV]  = 0.0f;
    /* CAVA: cellulae excisae formam mutant, culmen (columna media)
     * manet */
    p.valores[GRANITUM_PARAMETRA + VIII] = 0.6f;
    alia = genitor_gignere(g, &p, piscina);
    CREDO_NECESSE (alia != NIHIL);
    CREDO_FALSUM (_statuae_aequales(s, alia));
    _fines_axis(alia, I, &imum, &summum);
    CREDO_F32_PROXIMUS (summum, 6.0f, 0.13f);
    p.valores[GRANITUM_PARAMETRA + VIII] = 0.0f;
    /* EROSIO: columnae eaedem ac scopuli; culmen non altius quam
     * columna altissima */
    p.valores[GRANITUM_PARAMETRA + III] = 1.0f;
    alia = genitor_gignere(g, &p, piscina);
    CREDO_NECESSE (alia != NIHIL);
    {
        s32 altissima = ZEPHYRUM;
        s32 a;
        s32 b;

        per (a = ZEPHYRUM; a < III; a++)
        {
            per (b = ZEPHYRUM; b < III; b++)
            {
                s32 h = genitor_scopulus_columna(p.valores, p.semen,
                    a, b);

                altissima = h > altissima ? h : altissima;
            }
        }
        _fines_axis(alia, I, &imum, &summum);
        CREDO_VERUM (altissima >= I && altissima < III);
        CREDO_F32_PROXIMUS (summum, 2.0f * (f32)altissima, 0.13f);
    }
    p.valores[GRANITUM_PARAMETRA + III] = 0.0f;
    /* semina varia locos varios petrae eligunt (variatione data) */
    genitor_petitio_ordinaria(g, &p);
    s = genitor_gignere(g, &p, piscina);
    CREDO_NECESSE (s != NIHIL);
    per (k = I; k <= III; k++)
    {
        p.semen  = (i32)k;
        alia     = genitor_gignere(g, &p, piscina);
        CREDO_NECESSE (alia != NIHIL);
        CREDO_FALSUM (_statuae_aequales(s, alia));
    }
    piscina_destruere(piscina);
}

/* partes duarum materiarum supra altitudinem datam: x minima et
 * maxima (0, 0 si nullae) */
interior vacuum
_partes_in_latus (
    constans Statua* s,
                s32  materia_a,
                s32  materia_b,
                f32  supra,
                f32* sinistrum,
                f32* dextrum)
{
    i32 p;
    i32 k;

    *sinistrum  = 0.0f;
    *dextrum    = 0.0f;
    per (p = ZEPHYRUM; p < s->partium; p++)
    {
        si (   s->partes[p].materia != materia_a
            && s->partes[p].materia != materia_b)
        {
            perge;
        }
        per (k = ZEPHYRUM; k < s->partes[p].indicum; k++)
        {
            constans f32* v = s->positiones
                + s->indices[s->partes[p].index_primus + k] * III;

            si (v[I] < supra)
            {
                perge;
            }
            *sinistrum  = v[ZEPHYRUM] < *sinistrum ? v[ZEPHYRUM]
                : *sinistrum;
            *dextrum    = v[ZEPHYRUM] > *dextrum ? v[ZEPHYRUM]
                : *dextrum;
        }
    }
}

/* quod piceae et pino commune est: mensurae contra aetatem,
 * aperturam et scalam; statua determinata in mensuris suis; semper
 * virens (acus per annum eaedem numero, lignum idem, hiems
 * obscurior, ver clarius); cortex ex parametro et aetate */
nomen vacuum (*ConiferaeMensor) (
        constans GenitorPetitio* petitio,
        GenitorConiferaMensurae* mensurae);

interior vacuum
_coniferam_probare (
    constans Genitor* g,
     ConiferaeMensor  mensor,
     constans character* cortex)
{
                    Piscina* piscina   = _piscina();
             GenitorPetitio  p;
    GenitorConiferaMensurae  m;
    GenitorConiferaMensurae  alia_m;
                     Statua* aestas;
                     Statua* iterum;
                     Statua* alia;
                        s32  aetas     = genitor_parametrum_invenire(g,
                            "aetas");
                        s32 apertura  = genitor_parametrum_invenire(g,
                            "apertura");
                        s32 scala     = genitor_parametrum_invenire(g,
                            "altitudo");
                        s32 squamae   = genitor_parametrum_invenire(g,
                            cortex);
                        f32 imum;
                        f32 radius;
                        f32 radius_silvae;

    CREDO_VERUM (aetas >= ZEPHYRUM && apertura >= ZEPHYRUM
        && scala >= ZEPHYRUM && squamae >= ZEPHYRUM);

    CREDO_GRADUS("mensurae: aetas, apertura, scala");
    genitor_petitio_ordinaria(g, &p);
    mensor(NIHIL, &m);
    mensor(&p, NIHIL);
    mensor(&p, &m);
    CREDO_VERUM (m.altitudo > 9.0f && m.altitudo < 22.0f);
    CREDO_VERUM (m.coma_initium > 0.1f * m.altitudo
        && m.coma_initium < 0.6f * m.altitudo);
    CREDO_VERUM (genitor_valorem_ponere(g, &p, aetas, 0.0f));
    mensor(&p, &alia_m);
    CREDO_VERUM (alia_m.altitudo < m.altitudo * 0.6f);
    CREDO_VERUM (alia_m.radius_trunci < m.radius_trunci * 0.5f);
    CREDO_VERUM (alia_m.coma_radius < m.coma_radius * 0.6f);
    CREDO_VERUM (genitor_valorem_ponere(g, &p, aetas, 1.0f));
    mensor(&p, &alia_m);
    CREDO_VERUM (alia_m.altitudo > m.altitudo * 1.15f);
    CREDO_VERUM (alia_m.radius_trunci > m.radius_trunci * 1.4f);
    genitor_petitio_ordinaria(g, &p);
    /* arbor campi: brevior, crassior, coma latior et inferior */
    CREDO_VERUM (genitor_valorem_ponere(g, &p, apertura, 1.0f));
    mensor(&p, &alia_m);
    CREDO_VERUM (genitor_valorem_ponere(g, &p, apertura, 0.0f));
    mensor(&p, &m);
    CREDO_VERUM (alia_m.altitudo < m.altitudo);
    CREDO_VERUM (alia_m.radius_trunci > m.radius_trunci);
    CREDO_VERUM (alia_m.coma_radius > m.coma_radius * 1.1f);
    CREDO_VERUM (alia_m.coma_initium / alia_m.altitudo
        < m.coma_initium / m.altitudo - 0.1f);
    genitor_petitio_ordinaria(g, &p);
    mensor(&p, &m);
    CREDO_VERUM (genitor_valorem_ponere(g, &p, scala, 1.4f));
    mensor(&p, &alia_m);
    CREDO_F32_PROXIMUS (alia_m.altitudo, m.altitudo * 1.4f, 0.01f);

    CREDO_GRADUS("statua: determinata, in mensuris suis");
    genitor_petitio_ordinaria(g, &p);
    p.semen  = XI;
    mensor(&p, &m);
    aestas = genitor_gignere(g, &p, piscina);
    iterum = genitor_gignere(g, &p, piscina);
    CREDO_NECESSE (aestas != NIHIL && iterum != NIHIL);
    CREDO_VERUM (_statuae_aequales(aestas, iterum));
    CREDO_VERUM (aestas->unitates_mundi);
    CREDO_AEQUALIS_S32 ((s32)aestas->materiarum, IV);
    CREDO_AEQUALIS_S32 ((s32)aestas->texturarum, I);
    CREDO_AEQUALIS_S32 (aestas->materiae[CORTEX].textura, ZEPHYRUM);
    CREDO_VERUM (_folia(aestas) > CCC);
    CREDO_VERUM (aestas->indicum / III < MMM + M);
    CREDO_VERUM (_summum_materiae(aestas, CORTEX) < m.altitudo);
    CREDO_VERUM (_summum_materiae(aestas, CORTEX)
        > m.altitudo * 0.85f);
    CREDO_VERUM (_summum_materiae(aestas, FOLIA_CLARA)
        > m.altitudo * 0.9f);
    CREDO_VERUM (_summum_materiae(aestas, FOLIA_CLARA)
        < m.altitudo * 1.08f);
    CREDO_VERUM (_imum(aestas) < 0.0f);
    CREDO_VERUM (_imum(aestas) > -0.5f);
    _fines_foliorum(aestas, &imum, &radius);
    CREDO_VERUM (imum > m.coma_initium - 0.7f * m.coma_radius);
    CREDO_VERUM (radius > m.coma_radius * 0.7f);
    CREDO_VERUM (radius < m.coma_radius * 1.6f);
    p.semen  = XII;
    alia     = genitor_gignere(g, &p, piscina);
    CREDO_FALSUM (_statuae_aequales(aestas, alia));
    p.semen = XI;

    CREDO_GRADUS("semper virens: forma per annum eadem");
    p.tempus_anni  = GENITOR_HIEMS;
    alia           = genitor_gignere(g, &p, piscina);
    CREDO_NECESSE (alia != NIHIL);
    CREDO_AEQUALIS_S32 ((s32)_folia(alia), (s32)_folia(aestas));
    CREDO_VERUM (memcmp(alia->positiones, aestas->positiones,
        (memoriae_index)aestas->verticum * III * magnitudo(f32))
        == ZEPHYRUM);
    /* hiems obscurior, ver clarius (viride) */
    CREDO_VERUM (alia->materiae[FOLIA_CLARA].color[I]
        < aestas->materiae[FOLIA_CLARA].color[I]);
    p.tempus_anni  = GENITOR_VER;
    alia           = genitor_gignere(g, &p, piscina);
    CREDO_VERUM (alia->materiae[FOLIA_CLARA].color[I]
        > aestas->materiae[FOLIA_CLARA].color[I]);
    /* exteriores clariores quam interiores */
    CREDO_VERUM (aestas->materiae[FOLIA_CLARA].color[I]
        > aestas->materiae[FOLIA_OBSCURA].color[I]);
    p.tempus_anni = GENITOR_AESTAS;

    CREDO_GRADUS("aetas: altior, plures ordines; apertura: latior");
    CREDO_VERUM (genitor_valorem_ponere(g, &p, aetas, 1.0f));
    alia = genitor_gignere(g, &p, piscina);
    CREDO_VERUM (_summum_materiae(alia, CORTEX)
        > _summum_materiae(aestas, CORTEX) + 2.0f);
    CREDO_VERUM (genitor_valorem_ponere(g, &p, aetas, 0.0f));
    iterum = genitor_gignere(g, &p, piscina);
    CREDO_NECESSE (iterum != NIHIL);
    CREDO_VERUM (_folia(iterum) > L);
    CREDO_VERUM (_folia(iterum) < _folia(alia));
    genitor_petitio_ordinaria(g, &p);
    p.semen = XI;
    CREDO_VERUM (genitor_valorem_ponere(g, &p, apertura, 0.0f));
    alia = genitor_gignere(g, &p, piscina);
    _fines_foliorum(alia, &imum, &radius_silvae);
    /* arbor silvae vetus: stipites mortui sub coma */
    CREDO_VERUM (_triangula_materiae(alia, VIRGAE) > ZEPHYRUM);
    CREDO_VERUM (genitor_valorem_ponere(g, &p, apertura, 1.0f));
    alia = genitor_gignere(g, &p, piscina);
    _fines_foliorum(alia, &imum, &radius);
    CREDO_VERUM (radius > radius_silvae * 1.1f);

    CREDO_GRADUS("cortex: ex parametro et aetate");
    genitor_petitio_ordinaria(g, &p);
    p.semen = XI;
    CREDO_VERUM (genitor_valorem_ponere(g, &p, squamae, 0.0f));
    alia = genitor_gignere(g, &p, piscina);
    CREDO_AEQUALIS_S32 ((s32)_pixela_obscura(alia, LXXXV), ZEPHYRUM);
    CREDO_VERUM (genitor_valorem_ponere(g, &p, squamae, 1.0f));
    CREDO_VERUM (genitor_valorem_ponere(g, &p, aetas, 1.0f));
    alia = genitor_gignere(g, &p, piscina);
    CREDO_VERUM (_pixela_obscura(alia, LXXXV) > D);
    piscina_destruere(piscina);
}

interior vacuum
_sectio_conifera (
    CredoContextus* c)
{
           constans Genitor* picea = genitor_picea();
           constans Genitor* pinus = genitor_pinus();
           constans Genitor* abies = genitor_abies();
                        s32  ventus;
    GenitorConiferaMensurae  m_abietis;
    GenitorConiferaMensurae  m_venti;
                        f32  sinistrum;
                        f32  dextrum;
                    Piscina* piscina  = _piscina();
             GenitorPetitio  p;
    GenitorConiferaMensurae  m_piceae;
    GenitorConiferaMensurae  m_pinus;
                     Statua* a;
                     Statua* b;
                        f32  imum_a;
                        f32  imum_b;
                        f32  radius;

    (vacuum)c;
    CREDO_VERUM (genitores_invenire(&index_domus, "picea") == picea);
    CREDO_VERUM (genitores_invenire(&index_domus, "pinus") == pinus);
    CREDO_VERUM (picea != pinus);
    CREDO_VERUM (genitores_invenire(&index_domus, "abies") == abies);
    CREDO_VERUM (abies != picea && abies != pinus);

    _coniferam_probare(picea, genitor_picea_mensurae, "squamae");
    _coniferam_probare(pinus, genitor_pinus_mensurae, "iuga");
    _coniferam_probare(abies, genitor_abies_mensurae, "vesiculae");

    CREDO_GRADUS("genera: pinus altior, picea angustior");
    genitor_petitio_ordinaria(picea, &p);
    genitor_picea_mensurae(&p, &m_piceae);
    genitor_petitio_ordinaria(pinus, &p);
    genitor_pinus_mensurae(&p, &m_pinus);
    CREDO_VERUM (m_pinus.altitudo > m_piceae.altitudo * 1.15f);
    CREDO_VERUM (m_piceae.coma_radius / m_piceae.altitudo
        < m_pinus.coma_radius / m_pinus.altitudo);
    /* pinus caerulea magis quam picea (caeruleum ad viride) */
    genitor_petitio_ordinaria(picea, &p);
    a = genitor_gignere(picea, &p, piscina);
    genitor_petitio_ordinaria(pinus, &p);
    b = genitor_gignere(pinus, &p, piscina);
    CREDO_NECESSE (a != NIHIL && b != NIHIL);
    CREDO_VERUM (b->materiae[FOLIA_CLARA].color[II]
            / b->materiae[FOLIA_CLARA].color[I]
        > a->materiae[FOLIA_CLARA].color[II]
            / a->materiae[FOLIA_CLARA].color[I] + 0.1f);
    /* picea: rami acuum sine virgis nudis in arbore campi; pinus:
     * rami nudi (virgae) acus ferunt */
    CREDO_VERUM (_triangula_materiae(b, VIRGAE) > C);

    CREDO_GRADUS("picea: declinatio ramos imos demittit");
    genitor_petitio_ordinaria(picea, &p);
    p.semen = V;
    CREDO_VERUM (genitor_valorem_ponere(picea, &p,
        genitor_parametrum_invenire(picea, "declinatio"), 0.0f));
    a = genitor_gignere(picea, &p, piscina);
    CREDO_VERUM (genitor_valorem_ponere(picea, &p,
        genitor_parametrum_invenire(picea, "declinatio"), 1.0f));
    b = genitor_gignere(picea, &p, piscina);
    CREDO_NECESSE (a != NIHIL && b != NIHIL);
    _fines_foliorum(a, &imum_a, &radius);
    _fines_foliorum(b, &imum_b, &radius);
    CREDO_VERUM (imum_b < imum_a - 0.2f);
    CREDO_AEQUALIS_S32 ((s32)a->indicum, (s32)b->indicum);

    CREDO_GRADUS("pinus: inaequalitas ramos veteris tollit");
    genitor_petitio_ordinaria(pinus, &p);
    p.semen = V;
    CREDO_VERUM (genitor_valorem_ponere(pinus, &p,
        genitor_parametrum_invenire(pinus, "aetas"), 1.0f));
    CREDO_VERUM (genitor_valorem_ponere(pinus, &p,
        genitor_parametrum_invenire(pinus, "inaequalitas"), 0.0f));
    a = genitor_gignere(pinus, &p, piscina);
    CREDO_VERUM (genitor_valorem_ponere(pinus, &p,
        genitor_parametrum_invenire(pinus, "inaequalitas"), 1.0f));
    b = genitor_gignere(pinus, &p, piscina);
    CREDO_NECESSE (a != NIHIL && b != NIHIL);
    CREDO_VERUM (_triangula_materiae(b, VIRGAE)
        < _triangula_materiae(a, VIRGAE));
    /* densitas acuum: glebae plures */
    genitor_petitio_ordinaria(pinus, &p);
    a = genitor_gignere(pinus, &p, piscina);
    CREDO_VERUM (genitor_valorem_ponere(pinus, &p,
        genitor_parametrum_invenire(pinus, "folia_densitas"), 1.5f));
    b = genitor_gignere(pinus, &p, piscina);
    CREDO_VERUM (_folia(b) > _folia(a));

    CREDO_GRADUS("abies: minor et angustior quam picea");
    ventus = genitor_parametrum_invenire(abies, "ventus");
    CREDO_NECESSE (ventus >= ZEPHYRUM);
    genitor_petitio_ordinaria(picea, &p);
    genitor_picea_mensurae(&p, &m_piceae);
    genitor_petitio_ordinaria(abies, &p);
    genitor_abies_mensurae(&p, &m_abietis);
    CREDO_VERUM (m_abietis.altitudo < m_piceae.altitudo);
    CREDO_VERUM (m_abietis.coma_radius < m_piceae.coma_radius);
    CREDO_F32_PROXIMUS (p.valores[ventus], 0.0f, 0.0001f);

    CREDO_GRADUS("abies: ventus arborem premit, tapes crescit");
    CREDO_VERUM (genitor_valorem_ponere(abies, &p, ventus, 0.5f));
    genitor_abies_mensurae(&p, &m_venti);
    CREDO_VERUM (m_venti.altitudo < m_abietis.altitudo * 0.7f);
    CREDO_VERUM (m_venti.altitudo > m_abietis.altitudo * 0.3f);
    CREDO_F32_PROXIMUS (m_venti.coma_initium, 0.0f, 0.0001f);
    CREDO_VERUM (genitor_valorem_ponere(abies, &p, ventus, 1.0f));
    genitor_abies_mensurae(&p, &m_venti);
    /* tapes: humilior quam persona (II), latior quam alta */
    CREDO_VERUM (m_venti.altitudo < 2.0f);
    CREDO_VERUM (m_venti.altitudo > 0.8f);
    CREDO_VERUM (m_venti.coma_radius > m_venti.altitudo * 0.8f);
    CREDO_VERUM (m_venti.radius_trunci
        < m_abietis.radius_trunci * 0.6f);
    b = genitor_gignere(abies, &p, piscina);
    CREDO_NECESSE (b != NIHIL);
    CREDO_VERUM (_summum_materiae(b, CORTEX) < 2.0f);
    _fines_foliorum(b, &imum_a, &radius);
    CREDO_VERUM (radius > m_venti.altitudo);
    CREDO_VERUM (radius < m_venti.coma_radius * 1.8f);
    /* apex mortuus: folia infra apicem trunci manent */
    CREDO_VERUM (_summum_materiae(b, FOLIA_CLARA)
        < _summum_materiae(b, CORTEX));
    CREDO_VERUM (_summum_materiae(b, FOLIA_OBSCURA)
        < _summum_materiae(b, CORTEX));

    CREDO_GRADUS("abies: vexillum in latus tutum (+x)");
    genitor_petitio_ordinaria(abies, &p);
    p.semen  = VII;
    a        = genitor_gignere(abies, &p, piscina);
    CREDO_NECESSE (a != NIHIL);
    _partes_in_latus(a, FOLIA_CLARA, FOLIA_OBSCURA, 2.0f, &sinistrum,
        &dextrum);
    /* sine vento: coma circa truncum aequa, sine stipitibus supra
     * comae initium in arbore campi */
    CREDO_VERUM (dextrum < -sinistrum * 1.5f);
    CREDO_VERUM (-sinistrum < dextrum * 1.5f);
    CREDO_VERUM (genitor_valorem_ponere(abies, &p, ventus, 0.6f));
    genitor_abies_mensurae(&p, &m_venti);
    b = genitor_gignere(abies, &p, piscina);
    CREDO_NECESSE (b != NIHIL);
    CREDO_VERUM (_statuae_aequales(b,
        genitor_gignere(abies, &p, piscina)));
    _partes_in_latus(b, FOLIA_CLARA, FOLIA_OBSCURA, 1.8f, &sinistrum,
        &dextrum);
    CREDO_VERUM (dextrum > 1.0f);
    CREDO_VERUM (dextrum > -sinistrum * 2.0f);
    /* stipites nudi in latere venti */
    CREDO_VERUM (_triangula_materiae(b, VIRGAE) > ZEPHYRUM);
    CREDO_VERUM (_summum_materiae(b, CORTEX)
        > m_venti.altitudo * 0.85f);
    /* tapes sub nive: folia humi latiora quam conus */
    _fines_foliorum(b, &imum_a, &radius);
    CREDO_VERUM (imum_a < 0.6f);
    CREDO_VERUM (radius > 1.2f);
    /* semper virens etiam cum vento */
    p.tempus_anni  = GENITOR_HIEMS;
    a              = genitor_gignere(abies, &p, piscina);
    CREDO_NECESSE (a != NIHIL);
    CREDO_VERUM (memcmp(a->positiones, b->positiones,
        (memoriae_index)b->verticum * III * magnitudo(f32))
        == ZEPHYRUM);

    CREDO_GRADUS("abies: truncus a vento inclinatur, apex nudus");
    genitor_petitio_ordinaria(abies, &p);
    p.semen = VII;
    CREDO_VERUM (genitor_valorem_ponere(abies, &p, ventus, 0.8f));
    genitor_abies_mensurae(&p, &m_venti);
    b = genitor_gignere(abies, &p, piscina);
    CREDO_NECESSE (b != NIHIL);
    _partes_in_latus(b, CORTEX, CORTEX, m_venti.altitudo * 0.9f,
        &sinistrum, &dextrum);
    CREDO_VERUM (dextrum > m_venti.altitudo * 0.15f);
    CREDO_VERUM (_summum_materiae(b, FOLIA_CLARA)
        < m_venti.altitudo * 0.82f);
    CREDO_VERUM (_summum_materiae(b, FOLIA_OBSCURA)
        < m_venti.altitudo * 0.82f);
    piscina_destruere(piscina);
}

/* VENTUS: arbores genitae TOTAE ventosae sunt (omnis materia
 * pariter, ne partes discedant) et folia sola tremunt; saxa stant */
interior vacuum
_sectio_ventus (
    CredoContextus* c)
{
    constans Genitor* arbores[IV];
    constans Genitor* saxum    = genitor_saxum();
             Piscina* piscina  = _piscina();
      GenitorPetitio  p;
              Statua* s;
                 i32  k;
                 i32  m;
                 i32  tremulae;

    (vacuum)c;
    arbores[ZEPHYRUM]  = genitor_betula();
    arbores[I]         = genitor_acer();
    arbores[II]        = genitor_picea();
    arbores[III]       = genitor_pinus();
    per (k = ZEPHYRUM; k < IV; k++)
    {
        genitor_petitio_ordinaria(arbores[k], &p);
        s = genitor_gignere(arbores[k], &p, piscina);
        CREDO_NECESSE (s != NIHIL);
        CREDO_VERUM (s->materiarum >= II);
        tremulae = ZEPHYRUM;
        per (m = ZEPHYRUM; m < s->materiarum; m++)
        {
            CREDO_VERUM (s->materiae[m].ventosa == 1.0f);
            si (s->materiae[m].tremula > 0.0f)
            {
                tremulae++;
            }
        }
        CREDO_VERUM (tremulae >= I && tremulae < s->materiarum);
    }
    genitor_petitio_ordinaria(saxum, &p);
    s = genitor_gignere(saxum, &p, piscina);
    CREDO_NECESSE (s != NIHIL);
    per (m = ZEPHYRUM; m < s->materiarum; m++)
    {
        CREDO_VERUM (s->materiae[m].ventosa == 0.0f);
        CREDO_VERUM (s->materiae[m].tremula == 0.0f);
    }
    piscina_destruere(piscina);
}

/* BETULA LUTEA: idem structor ac betula alba, species alia. In
 * indice est; cortex aeneus (ruber supra caeruleum longe; alba fere
 * grisea); coma latior quam albae eiusdem seminis et parametrorum;
 * autumno flava; hieme nuda; truncus per annum idem; alba ipsa
 * speciebus additis non mutata (materiae et cortex ut antea) */
interior vacuum
_sectio_betula_lutea (
    CredoContextus* c)
{
    constans Genitor* lutea    = genitor_betula_lutea();
    constans Genitor* alba     = genitor_betula();
             Piscina* piscina  = _piscina();
      GenitorPetitio  p;
      GenitorPetitio  q;
              Statua* aestas;
              Statua* iterum;
              Statua* hiems;
              Statua* autumnus;
              Statua* candida;
              Statua* par_alba;
              Statua* par_lutea;
                 f32  imum;
                 f32  radius_luteae;
                 f32  radius_albae;
                 i32  k;

    (vacuum)c;
    CREDO_VERUM (lutea != alba);
    CREDO_VERUM (genitores_invenire(&index_domus, "betula_lutea")
        == lutea);
    CREDO_AEQUALIS_S32 ((s32)genitor_parametra_numerus(lutea),
        (s32)genitor_parametra_numerus(alba));
    /* claves eaedem eodem ordine */
    per (k = ZEPHYRUM; k < genitor_parametra_numerus(alba); k++)
    {
        CREDO_AEQUALIS_S32 (genitor_parametrum_invenire(lutea,
            genitor_parametrum(alba, k)->titulus), (s32)k);
    }
    genitor_petitio_ordinaria(lutea, &p);
    p.semen  = XI;
    aestas   = genitor_gignere(lutea, &p, piscina);
    iterum   = genitor_gignere(lutea, &p, piscina);
    CREDO_NECESSE (aestas != NIHIL && iterum != NIHIL);
    CREDO_VERUM (_statuae_aequales(aestas, iterum));
    CREDO_AEQUALIS_S32 ((s32)aestas->materiarum, IV);
    CREDO_AEQUALIS_S32 ((s32)aestas->texturarum, I);
    CREDO_VERUM (_folia(aestas) > C);
    CREDO_VERUM (aestas->indicum / III < MMM);
    CREDO_VERUM (_imum(aestas) < 0.0f && _imum(aestas) > -0.5f);

    CREDO_GRADUS ("cortex aeneus, albae griseus");
    genitor_petitio_ordinaria(alba, &q);
    q.semen = XI;
    candida = genitor_gignere(alba, &q, piscina);
    CREDO_NECESSE (candida != NIHIL);
    imprimere("    cortex luteae %.0f %.0f %.0f, albae %.0f %.0f %.0f\n",
        (f64)_media_texturae(aestas, ZEPHYRUM),
        (f64)_media_texturae(aestas, I),
        (f64)_media_texturae(aestas, II),
        (f64)_media_texturae(candida, ZEPHYRUM),
        (f64)_media_texturae(candida, I),
        (f64)_media_texturae(candida, II));
    CREDO_VERUM (_media_texturae(aestas, ZEPHYRUM)
        > _media_texturae(aestas, II) + 40.0f);
    CREDO_VERUM (_media_texturae(aestas, ZEPHYRUM)
        > _media_texturae(aestas, I) + 10.0f);
    CREDO_VERUM (_media_texturae(candida, ZEPHYRUM)
        < _media_texturae(candida, II) + 25.0f);
    /* alba ut antea: quattuor materiae, rami obscuri */
    CREDO_AEQUALIS_S32 ((s32)candida->materiarum, IV);
    CREDO_VERUM (candida->materiae[VIRGAE].color[ZEPHYRUM]
        < aestas->materiae[VIRGAE].color[ZEPHYRUM]);

    CREDO_GRADUS ("coma latior parametris eisdem");
    /* valores albae ordinarii utrique dati: species sola differt */
    par_alba   = candida;
    q.semen    = XI;
    par_lutea  = genitor_gignere(lutea, &q, piscina);
    CREDO_NECESSE (par_lutea != NIHIL);
    _fines_foliorum(par_alba, &imum, &radius_albae);
    _fines_foliorum(par_lutea, &imum, &radius_luteae);
    imprimere("    radius comae: luteae %.2f, albae %.2f\n",
        (f64)radius_luteae, (f64)radius_albae);
    CREDO_VERUM (radius_luteae > radius_albae * 1.08f);
    /* pes validior: eodem radio petito truncus imus latior */
    CREDO_AEQUALIS_S32 ((s32)_triangula_materiae(par_lutea, CORTEX),
        (s32)_triangula_materiae(par_alba, CORTEX));
    CREDO_FALSUM (memcmp(par_lutea->positiones, par_alba->positiones,
        (memoriae_index)_triangula_materiae(par_alba, CORTEX) * IX
            * magnitudo(f32)) == ZEPHYRUM);

    CREDO_GRADUS ("furcae: rami secundi et bracchia");
    {
           s32  furcae = genitor_parametrum_invenire(lutea, "furcae");
        Statua* recta;
        Statua* plena;
        Statua* alba_plena;

        CREDO_NECESSE (furcae >= ZEPHYRUM);
        CREDO_VERUM (p.valores[furcae] > 0.3f);
        CREDO_VERUM (q.valores[furcae] == 0.0f);
        CREDO_VERUM (genitor_valorem_ponere(lutea, &p, furcae, 0.0f));
        recta = genitor_gignere(lutea, &p, piscina);
        CREDO_VERUM (genitor_valorem_ponere(lutea, &p, furcae, 1.0f));
        plena = genitor_gignere(lutea, &p, piscina);
        CREDO_NECESSE (recta != NIHIL && plena != NIHIL);
        imprimere("    virgae: rectae %u, ordinariae %u, furcatae %u\n",
            _triangula_materiae(recta, VIRGAE),
            _triangula_materiae(aestas, VIRGAE),
            _triangula_materiae(plena, VIRGAE));
        CREDO_VERUM (_triangula_materiae(aestas, VIRGAE)
            > _triangula_materiae(recta, VIRGAE) * V / IV);
        CREDO_VERUM (_triangula_materiae(plena, VIRGAE)
            > _triangula_materiae(aestas, VIRGAE));
        /* truncus furcis non mutatur */
        CREDO_VERUM (memcmp(recta->positiones, aestas->positiones,
            (memoriae_index)_triangula_materiae(aestas, CORTEX) * IX
                * magnitudo(f32)) == ZEPHYRUM);
        /* alba quoque furcari potest; ordinaria non furcatur */
        CREDO_VERUM (genitor_valorem_ponere(alba, &q, furcae, 0.8f));
        alba_plena = genitor_gignere(alba, &q, piscina);
        CREDO_NECESSE (alba_plena != NIHIL);
        CREDO_VERUM (_triangula_materiae(alba_plena, VIRGAE)
            > _triangula_materiae(candida, VIRGAE));
        genitor_petitio_ordinaria(lutea, &p);
        p.semen = XI;
    }

    CREDO_GRADUS ("radices grallatoriae");
    {
           s32 radicum_altitudo = genitor_parametrum_invenire(lutea,
               "grallae");
        Statua* nulla;
        Statua* elata;

        CREDO_NECESSE (radicum_altitudo >= ZEPHYRUM);
        CREDO_VERUM (p.valores[radicum_altitudo] == 0.0f);
        CREDO_VERUM (genitor_parametrum_invenire(alba, "grallae")
            == radicum_altitudo);
        /* 0 dictum: arbor eadem ac ordinaria */
        CREDO_VERUM (genitor_valorem_ponere(lutea, &p, radicum_altitudo,
            0.0f));
        nulla = genitor_gignere(lutea, &p, piscina);
        CREDO_NECESSE (nulla != NIHIL);
        CREDO_VERUM (_statuae_aequales(nulla, aestas));
        CREDO_VERUM (genitor_valorem_ponere(lutea, &p, radicum_altitudo,
            1.2f));
        elata = genitor_gignere(lutea, &p, piscina);
        CREDO_NECESSE (elata != NIHIL);
        imprimere("    radicum_altitudo: cortex %u -> %u triangula, summum "
            "%.2f -> %.2f, imum %.2f\n",
            _triangula_materiae(aestas, CORTEX),
            _triangula_materiae(elata, CORTEX),
            (f64)_summum_materiae(aestas, CORTEX),
            (f64)_summum_materiae(elata, CORTEX), (f64)_imum(elata));
        /* radices (IV - VI, ternae partes, V latera) et conus */
        CREDO_VERUM (_triangula_materiae(elata, CORTEX)
            >= _triangula_materiae(aestas, CORTEX) + IV * III * X);
        /* truncus altitudine grallarum (et pede sub humo priore)
         * tollitur; radices sub humum eunt */
        CREDO_F32_PROXIMUS (_summum_materiae(elata, CORTEX),
            _summum_materiae(aestas, CORTEX) + 1.2f + 0.25f, 0.05f);
        CREDO_VERUM (_imum(elata) < -0.2f && _imum(elata) > -0.5f);
        /* rami et folia eadem numero */
        CREDO_AEQUALIS_S32 ((s32)_triangula_materiae(elata, VIRGAE),
            (s32)_triangula_materiae(aestas, VIRGAE));
        CREDO_AEQUALIS_S32 ((s32)_folia(elata), (s32)_folia(aestas));
        /* arbor supra radices EADEM, tantum elata (radices rivum
         * fortuitorum proprium habent) */
        CREDO_F32_PROXIMUS (_summum_materiae(elata, VIRGAE),
            _summum_materiae(aestas, VIRGAE) + 1.2f + 0.25f, 0.01f);
        CREDO_F32_PROXIMUS (_summum_materiae(elata, FOLIA_CLARA),
            _summum_materiae(aestas, FOLIA_CLARA) + 1.2f + 0.25f,
            0.01f);
        genitor_petitio_ordinaria(lutea, &p);
        p.semen = XI;
    }

    CREDO_GRADUS ("tempora anni");
    p.tempus_anni  = GENITOR_HIEMS;
    hiems          = genitor_gignere(lutea, &p, piscina);
    CREDO_NECESSE (hiems != NIHIL);
    CREDO_AEQUALIS_S32 ((s32)_folia(hiems), ZEPHYRUM);
    CREDO_VERUM (memcmp(hiems->positiones, aestas->positiones,
        (memoriae_index)_triangula_materiae(aestas, CORTEX) * IX
            * magnitudo(f32)) == ZEPHYRUM);
    p.tempus_anni  = GENITOR_AUTUMNUS;
    autumnus       = genitor_gignere(lutea, &p, piscina);
    CREDO_NECESSE (autumnus != NIHIL);
    CREDO_VERUM (_folia(autumnus) < _folia(aestas));
    CREDO_VERUM (_folia(autumnus) > _folia(aestas) / II);
    /* flava: rubrum et viride alta, caeruleum imum */
    CREDO_VERUM (autumnus->materiae[FOLIA_CLARA].color[ZEPHYRUM]
        > autumnus->materiae[FOLIA_CLARA].color[I]);
    CREDO_VERUM (autumnus->materiae[FOLIA_CLARA].color[I]
        > autumnus->materiae[FOLIA_CLARA].color[II] * 2.0f);
    CREDO_VERUM (aestas->materiae[FOLIA_CLARA].color[I]
        > aestas->materiae[FOLIA_CLARA].color[ZEPHYRUM]);
    piscina_destruere(piscina);
}

hic_manens constans CredoSectio SECTIONES[] = {

    { "structor", _sectio_structor, _genitores_parare, NIHIL,
      NIHIL, NIHIL },
    { "figurae", _sectio_figurae, _genitores_parare, NIHIL,
      NIHIL, NIHIL },
    { "petitio", _sectio_petitio, _genitores_parare, NIHIL,
      NIHIL, NIHIL },
    { "coactio", _sectio_coactio, _coactio_parare, NIHIL, NIHIL,
        NIHIL },
    { "index", _sectio_index, _genitores_parare, NIHIL,
      NIHIL, NIHIL },
    { "betula", _sectio_betula, _genitores_parare, NIHIL,
      NIHIL, NIHIL },
    { "betula_lutea", _sectio_betula_lutea, _genitores_parare, NIHIL,
      NIHIL, NIHIL },
    { "betula_in_saxo", _sectio_betula_in_saxo, _genitores_parare,
        NIHIL,
      NIHIL, NIHIL },
    { "acer", _sectio_acer, _genitores_parare, NIHIL,
      NIHIL, NIHIL },
    { "coniferas", _sectio_conifera, _genitores_parare, NIHIL,
      NIHIL, NIHIL },
    { "lapis", _sectio_lapis, _genitores_parare, NIHIL,
      NIHIL, NIHIL },
    { "familia", _sectio_familia, _genitores_parare, NIHIL,
      NIHIL, NIHIL },
    { "granitum", _sectio_granitum, _genitores_parare, NIHIL,
      NIHIL, NIHIL },
    { "saxum", _sectio_saxum, _genitores_parare, NIHIL,
      NIHIL, NIHIL },
    { "scopulus", _sectio_scopulus, _genitores_parare, NIHIL,
      NIHIL, NIHIL },
    { "cautes", _sectio_cautes, _genitores_parare, NIHIL,
      NIHIL, NIHIL },
    { "ventum", _sectio_ventus, _genitores_parare, NIHIL,
      NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("genitor", SECTIONES);
}
