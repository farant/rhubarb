/* probatio_genitor_scaena.c - scaena probationis: humus, res
 * sparsae, tabula gressus.
 *
 * Determinata; fines coacti; res intra humum, extra locum liberum,
 * inter se distantes; formae partitae; tabula altitudinem faciei
 * pictae fert et solidum circa pedem rei; tempus anni humum et res
 * mutat. */

#include "latina.h"
#include "credo.h"
#include "piscina.h"
#include "statua.h"
#include "statua_pictura.h"
#include "mundus_solum.h"
#include "genitor.h"
#include "genitor_betula.h"
#include "genitor_scaena.h"
#include "genitor_saxum.h"
#include "genitor_scopulus.h"
#include "granitum.h"
#include "mundus.h"
#include <string.h>

interior Piscina*
_piscina (vacuum)
{
    redde piscina_generare_dynamicum("probatio_genitor_scaena",
        (memoriae_index)XVI * MXXIV * MXXIV);
}

interior i32
_formae_diversae (
    constans StatuaLocata* locatae,
                      i32  numerus)
{
    i32 diversae = ZEPHYRUM;
    i32 k;
    i32 q;

    per (k = I; k < numerus; k++)
    {
        b32 nova = VERUM;

        per (q = I; q < k; q++)
        {
            si (locatae[q].statua == locatae[k].statua)
            {
                nova = FALSUM;
            }
        }
        si (nova)
        {
            diversae++;
        }
    }
    redde diversae;
}

interior vacuum
_sectio_ordinaria (
    CredoContextus* c)
{
           constans Genitor* g        = genitor_betula();
                    Piscina* piscina  = _piscina();
    GenitorScaenaDescriptio  d;
              GenitorScaena* s;
              GenitorScaena* iterum;
               StatuaLocata  locatae[CCC];
               StatuaLocata  alterae[CCC];
            constans Statua* statuae[C];
                MundusSolum* solum;
                        i32  n;
                        i32  k;
                        i32  q;

    (vacuum)c;
    genitor_scaena_descriptio_ordinaria(g, NIHIL, &d);
    CREDO_AEQUALIS_S32 ((s32)d.regularum, II);
    CREDO_F32_PROXIMUS (d.tempus_anni, GENITOR_AESTAS, 0.0001f);
    CREDO_VERUM (d.regulae[ZEPHYRUM].genitor == g);
    CREDO_AEQUALIS_S32 ((s32)d.regulae[ZEPHYRUM].numerus, I);
    genitor_scaena_descriptio_ordinaria(NIHIL, NIHIL, &d);
    genitor_scaena_descriptio_ordinaria(g, NIHIL, NIHIL);

    CREDO_VERUM (genitor_scaena_struere(NIHIL, piscina) == NIHIL);
    CREDO_VERUM (genitor_scaena_struere(&d, NIHIL) == NIHIL);
    s = genitor_scaena_struere(&d, piscina);
    CREDO_VERUM (s != NIHIL);
    CREDO_VERUM (genitor_scaena_humus(s) != NIHIL);
    CREDO_VERUM (genitor_scaena_humus(NIHIL) == NIHIL);
    CREDO_VERUM (genitor_scaena_solum(NIHIL) == NIHIL);
    CREDO_AEQUALIS_S32 ((s32)genitor_scaena_res(NIHIL), ZEPHYRUM);
    /* res una et lucus: paene omnes locum inveniunt */
    CREDO_VERUM (genitor_scaena_res(s) > XX);
    CREDO_VERUM (genitor_scaena_res(s) <= XXIX);

    n = genitor_scaena_locatas(s, locatae, CCC);
    CREDO_AEQUALIS_S32 ((s32)n, (s32)genitor_scaena_res(s) + I);
    CREDO_VERUM (locatae[ZEPHYRUM].statua == genitor_scaena_humus(s));
    CREDO_VERUM (locatae[ZEPHYRUM].matrices != NIHIL);
    CREDO_F32_PROXIMUS (locatae[ZEPHYRUM].locatio.e[XII], 0.0f,
        0.0001f);
    /* capacitas servatur */
    CREDO_AEQUALIS_S32 ((s32)genitor_scaena_locatas(s, alterae, V),
        V);
    CREDO_AEQUALIS_S32 ((s32)genitor_scaena_locatas(s, NIHIL, V),
        ZEPHYRUM);
    CREDO_AEQUALIS_S32 ((s32)genitor_scaena_locatas(NIHIL, alterae,
        V), ZEPHYRUM);
    /* formae: una rei primae, VI luci */
    CREDO_AEQUALIS_S32 ((s32)_formae_diversae(locatae, n), VII);
    CREDO_AEQUALIS_S32 ((s32)genitor_scaena_statuas(s, statuae, C),
        VIII);
    CREDO_VERUM (statuae[ZEPHYRUM] == genitor_scaena_humus(s));
    CREDO_AEQUALIS_S32 ((s32)genitor_scaena_statuas(s, statuae, III),
        III);

    /* res prima in centro regulae suae, in humo */
    CREDO_F32_PROXIMUS (locatae[I].locatio.e[XII], 0.0f, 0.0001f);
    CREDO_F32_PROXIMUS (locatae[I].locatio.e[XIV], 0.0f, 0.0001f);
    CREDO_F32_PROXIMUS (locatae[I].locatio.e[XIII],
        genitor_scaena_altitudo(s, 0.0f, 0.0f), 0.0001f);
    /* res luci: intra humum, extra locum liberum, inter se
     * distantes, in humo stantes */
    per (k = II; k < n; k++)
    {
        f32 x = locatae[k].locatio.e[XII];
        f32 z = locatae[k].locatio.e[XIV];

        CREDO_VERUM (x > -31.0f && x < 31.0f && z > -31.0f
            && z < 31.0f);
        CREDO_VERUM ((x - d.vacuum_x) * (x - d.vacuum_x)
            + (z - d.vacuum_z) * (z - d.vacuum_z)
            >= d.vacuum_radius * d.vacuum_radius);
        CREDO_F32_PROXIMUS (locatae[k].locatio.e[XIII],
            genitor_scaena_altitudo(s, x, z), 0.0001f);
        per (q = II; q < k; q++)
        {
            f32 a = locatae[q].locatio.e[XII] - x;
            f32 b = locatae[q].locatio.e[XIV] - z;

            CREDO_VERUM (a * a + b * b >= 4.5f * 4.5f - 0.001f);
        }
    }

    /* tabula gressus: latus LXIV, cellae 0.25 */
    solum = genitor_scaena_solum(s);
    CREDO_AEQUALIS_S32 ((s32)solum->latitudo, CCLVI);
    CREDO_AEQUALIS_S32 ((s32)solum->altitudo, CCLVI);
    CREDO_F32_PROXIMUS (solum->origo_x, -32.0f, 0.0001f);
    /* locus liber gressibilis, altitudine faciei pictae */
    CREDO_AEQUALIS_S32 ((s32)mundus_solum_genus(solum, d.vacuum_x,
        d.vacuum_z), (s32)MUNDUS_SOLUM_GRESSIBILE);
    CREDO_F32_PROXIMUS (solum->altitudines[CXXVIII * CCLVI + C],
        genitor_scaena_altitudo(s, -32.0f + 100.5f * 0.25f,
            -32.0f + 128.5f * 0.25f), 0.0001f);
    /* pes rei solidus; paulo longius gressibile */
    CREDO_AEQUALIS_S32 ((s32)mundus_solum_genus(solum, 0.1f, 0.1f),
        (s32)MUNDUS_SOLUM_SOLIDUM);
    CREDO_AEQUALIS_S32 ((s32)mundus_solum_genus(solum, 0.9f, 0.1f),
        (s32)MUNDUS_SOLUM_GRESSIBILE);
    CREDO_AEQUALIS_S32 ((s32)mundus_solum_genus(solum,
        locatae[V].locatio.e[XII], locatae[V].locatio.e[XIV]),
        (s32)MUNDUS_SOLUM_SOLIDUM);
    /* extra humum nihil */
    CREDO_AEQUALIS_S32 ((s32)mundus_solum_genus(solum, 40.0f, 0.0f),
        (s32)MUNDUS_SOLUM_NIHIL);
    CREDO_F32_PROXIMUS (genitor_scaena_altitudo(s, 40.0f, 0.0f), 0.0f,
        0.0001f);
    CREDO_F32_PROXIMUS (genitor_scaena_altitudo(NIHIL, 0.0f, 0.0f),
        0.0f, 0.0001f);

    /* determinata */
    iterum = genitor_scaena_struere(&d, piscina);
    CREDO_AEQUALIS_S32 ((s32)genitor_scaena_locatas(iterum, alterae,
        CCC), (s32)n);
    per (k = ZEPHYRUM; k < n; k++)
    {
        CREDO_VERUM (memcmp(&locatae[k].locatio, &alterae[k].locatio,
            magnitudo(StereometriaMatrix)) == ZEPHYRUM);
    }
    CREDO_VERUM (memcmp(solum->genera,
        genitor_scaena_solum(iterum)->genera,
        (memoriae_index)CCLVI * CCLVI) == ZEPHYRUM);
    piscina_destruere(piscina);
}

interior vacuum
_sectio_humus (
    CredoContextus* c)
{
           constans Genitor* g        = genitor_betula();
                    Piscina* piscina  = _piscina();
    GenitorScaenaDescriptio  d;
              GenitorScaena* s;
              GenitorScaena* plana;
              GenitorScaena* hiems;
                     Statua* humus;
                        f32  maxima = 0.0f;
                        i32  k;

    (vacuum)c;
    genitor_scaena_descriptio_ordinaria(g, NIHIL, &d);
    d.regularum  = ZEPHYRUM;
    s            = genitor_scaena_struere(&d, piscina);
    humus        = genitor_scaena_humus(s);
    CREDO_AEQUALIS_S32 ((s32)genitor_scaena_res(s), ZEPHYRUM);
    /* XXXII facies per latus, duo triangula quaeque */
    CREDO_AEQUALIS_S32 ((s32)humus->indicum, XXXII * XXXII * VI);
    CREDO_VERUM (humus->unitates_mundi);
    /* facies sursum spectant; tumuli intra altitudinem datam */
    per (k = ZEPHYRUM; k < humus->verticum; k++)
    {
        f32 y = humus->positiones[k * III + I];

        CREDO_VERUM (humus->normales[k * III + I] > 0.5f);
        si (y > maxima)
        {
            maxima = y;
        }
        si (-y > maxima)
        {
            maxima = -y;
        }
    }
    CREDO_VERUM (maxima > 0.3f);
    CREDO_VERUM (maxima <= d.tumuli);
    /* altitudo in angulo faciei verticem ipsum dat: vertex primus
     * angulus (-32, -32) */
    CREDO_F32_PROXIMUS (genitor_scaena_altitudo(s,
        humus->positiones[ZEPHYRUM] + 0.0001f,
        humus->positiones[II] + 0.0001f), humus->positiones[I],
        0.001f);
    /* et in medio lateris trianguli medium verticum (vertex alter
     * lateris z = -32: secundus aut tertius, ex ordine verticum) */
    k = humus->positiones[V] < -31.0f ? IV : VII;
    CREDO_F32_PROXIMUS (genitor_scaena_altitudo(s, -31.0f, -32.0f
        + 0.0001f), (humus->positiones[I] + humus->positiones[k])
        * 0.5f, 0.001f);

    /* sine tumulis plana */
    d.tumuli  = 0.0f;
    plana     = genitor_scaena_struere(&d, piscina);
    CREDO_F32_PROXIMUS (genitor_scaena_altitudo(plana, 7.3f, -11.1f),
        0.0f, 0.0001f);
    /* latus cogitur */
    d.latus = 4.0f;
    CREDO_AEQUALIS_S32 ((s32)genitor_scaena_solum(
        genitor_scaena_struere(&d, piscina))->latitudo, LXIV);
    d.latus = 9999.0f;
    CREDO_AEQUALIS_S32 ((s32)genitor_scaena_solum(
        genitor_scaena_struere(&d, piscina))->latitudo, DXII);

    /* hiems: humus alba (aestate viridis) */
    d.latus        = 64.0f;
    d.tempus_anni  = GENITOR_HIEMS;
    hiems          = genitor_scaena_struere(&d, piscina);
    CREDO_VERUM (genitor_scaena_humus(hiems)->materiae[ZEPHYRUM]
        .color[ZEPHYRUM] > 0.7f);
    CREDO_VERUM (humus->materiae[ZEPHYRUM].color[ZEPHYRUM] < 0.3f);
    piscina_destruere(piscina);
}

interior vacuum
_sectio_regulae (
    CredoContextus* c)
{
           constans Genitor* g        = genitor_betula();
                    Piscina* piscina  = _piscina();
    GenitorScaenaDescriptio  d;
              GenitorScaena* s;
               StatuaLocata  locatae[CCC];
                        i32  n;

    (vacuum)c;
    genitor_scaena_descriptio_ordinaria(g, NIHIL, &d);
    /* hiems scaenae rebus datur, quidquid petitio dicit: folia nulla
     * (materiae II et III partes non habent) */
    d.tempus_anni  = GENITOR_HIEMS;
    d.regularum    = I;
    s              = genitor_scaena_struere(&d, piscina);
    n              = genitor_scaena_locatas(s, locatae, CCC);
    CREDO_AEQUALIS_S32 ((s32)n, II);
    CREDO_AEQUALIS_S32 ((s32)locatae[I].statua->partium, II);
    d.tempus_anni  = GENITOR_AESTAS;
    s              = genitor_scaena_struere(&d, piscina);
    n              = genitor_scaena_locatas(s, locatae, CCC);
    CREDO_AEQUALIS_S32 ((s32)locatae[I].statua->partium, IV);

    /* regula sine genitore et numerus nullus praetereuntur; formae
     * plures quam res ad numerum rerum coguntur */
    d.regularum               = III;
    d.regulae[I].genitor      = NIHIL;
    d.regulae[II]             = d.regulae[ZEPHYRUM];
    d.regulae[II].numerus     = III;
    d.regulae[II].formae      = XCIX;
    d.regulae[II].radius      = 10.0f;
    d.regulae[II].centrum_x   = 15.0f;
    d.regulae[II].spatium     = 2.0f;
    d.regulae[II].obstaculum  = 0.0f;
    s                         = genitor_scaena_struere(&d, piscina);
    n                         = genitor_scaena_locatas(s, locatae, CCC);
    CREDO_AEQUALIS_S32 ((s32)n, V);
    CREDO_AEQUALIS_S32 ((s32)_formae_diversae(locatae, n), IV);
    /* sine obstaculo res non obstat */
    CREDO_AEQUALIS_S32 ((s32)mundus_solum_genus(
        genitor_scaena_solum(s), locatae[II].locatio.e[XII],
        locatae[II].locatio.e[XIV]), (s32)MUNDUS_SOLUM_GRESSIBILE);
    /* res sparsa magnitudinem intra 0.85 .. 1.15 habet */
    CREDO_VERUM (locatae[II].locatio.e[V] >= 0.85f
        && locatae[II].locatio.e[V] <= 1.15f);
    /* area extra humum tota: res nulla locum invenit */
    d.regulae[II].centrum_x  = 500.0f;
    s                        = genitor_scaena_struere(&d, piscina);
    CREDO_AEQUALIS_S32 ((s32)genitor_scaena_res(s), I);
    /* semen sparsionis aliud: loca alia */
    d.regulae[II].centrum_x  = 15.0f;
    d.regulae[II].semen      = d.regulae[II].semen + I;
    {
        StatuaLocata alterae[CCC];

        s = genitor_scaena_struere(&d, piscina);
        CREDO_AEQUALIS_S32 ((s32)genitor_scaena_locatas(s, alterae,
            CCC), V);
        CREDO_VERUM (alterae[II].locatio.e[XII]
            != locatae[II].locatio.e[XII]);
    }
    piscina_destruere(piscina);
}

/* summum y statuae (nodus unus, sine transformatione) */
interior f32
_summum (
    constans Statua* statua)
{
    f32 summum = -1000.0f;
    i32 k;

    per (k = ZEPHYRUM; k < statua->verticum; k++)
    {
        si (statua->positiones[k * III + I] > summum)
        {
            summum = statua->positiones[k * III + I];
        }
    }
    redde summum;
}

interior vacuum
_sectio_dispersiones (
    CredoContextus* c)
{
           constans Genitor* g        = genitor_betula();
                    Piscina* piscina  = _piscina();
    GenitorScaenaDescriptio  d;
              GenitorScaena* s;
            constans Statua* planae[XXXII];
            constans Statua* variae[XXXII];
            constans Statua* alterae[XXXII];
                        f32  imum    = 1000.0f;
                        f32  summum  = -1000.0f;
                        i32  n;
                        i32  k;

    (vacuum)c;
    genitor_scaena_descriptio_ordinaria(g, NIHIL, &d);
    d.regulae[I].formae = VIII;
    /* sine dispersione: formae altitudine vicinae (semen solum) */
    s = genitor_scaena_struere(&d, piscina);
    n = genitor_scaena_statuas(s, planae, XXXII);
    CREDO_AEQUALIS_S32 ((s32)n, X);
    per (k = II; k < n; k++)
    {
        f32 y = _summum(planae[k]);

        imum    = y < imum ? y : imum;
        summum  = y > summum ? y : summum;
    }
    CREDO_VERUM (summum - imum < 2.0f);
    /* altitudo +- 4: formae inter se multum differunt, intra fines
     * (5.5 .. 13.5 et paulum supra propter comam) */
    d.regulae[I].dispersiones[ZEPHYRUM] = 4.0f;
    s = genitor_scaena_struere(&d, piscina);
    n = genitor_scaena_statuas(s, variae, XXXII);
    imum = 1000.0f;
    summum = -1000.0f;
    per (k = II; k < n; k++)
    {
        f32 y = _summum(variae[k]);

        imum    = y < imum ? y : imum;
        summum  = y > summum ? y : summum;
    }
    CREDO_VERUM (summum - imum > 3.0f);
    CREDO_VERUM (imum > 4.5f && summum < 16.0f);
    /* res prima (regula 0) dispersionem non habet: eadem */
    CREDO_VERUM (_summum(variae[I]) == _summum(planae[I]));
    /* determinata */
    s = genitor_scaena_struere(&d, piscina);
    n = genitor_scaena_statuas(s, alterae, XXXII);
    per (k = I; k < n; k++)
    {
        CREDO_VERUM (_summum(alterae[k]) == _summum(variae[k]));
    }
    /* dispersio parametri alterius altitudines non movet */
    d.regulae[I].dispersiones[II] = 0.05f;
    s = genitor_scaena_struere(&d, piscina);
    n = genitor_scaena_statuas(s, alterae, XXXII);
    {
        f32 y_ante = _summum(variae[III]);
        f32 y_post = _summum(alterae[III]);

        CREDO_VERUM (y_post - y_ante < 0.6f && y_ante - y_post < 0.6f);
    }
    piscina_destruere(piscina);
}

/* regula: scopulus unus cellularum rectarum in (x, z), 'alta'
 * crustas altus: moles III x IV unitatum, II per crustam */
interior vacuum
_regula_molis (
    GenitorScaenaRegula* r,
                    f32  x,
                    f32  alta)
{
    memset(r, ZEPHYRUM, magnitudo(*r));
    r->genitor = genitor_scopulus();
    genitor_petitio_ordinaria(r->genitor, &r->petitio);
    r->petitio.valores[GRANITUM_DIRECTIO]          = 0.0f;
    r->petitio.valores[GRANITUM_VARIATIO]          = 0.0f;
    r->petitio.valores[GRANITUM_PARAMETRA]         = 1.0f;
    r->petitio.valores[GRANITUM_PARAMETRA + I]     = 1.0f;
    r->petitio.valores[GRANITUM_PARAMETRA + II]    = alta;
    r->petitio.valores[GRANITUM_PARAMETRA + III]   = 0.0f;
    r->petitio.valores[GRANITUM_PARAMETRA + IV]    = 0.0f;
    r->petitio.valores[GRANITUM_PARAMETRA + V]     = 0.0f;
    r->petitio.valores[GRANITUM_PARAMETRA + VI]    = 0.0f;
    r->petitio.valores[GRANITUM_PARAMETRA + VII]   = 0.0f;
    r->petitio.valores[GRANITUM_PARAMETRA + VIII]  = 0.0f;
    r->petitio.valores[GRANITUM_PARAMETRA + IX]    = 0.0f;
    r->numerus                                     = I;
    r->formae                                      = I;
    r->centrum_x                                   = x;
    r->obstaculum                                  = 5.0f;
}

/* summum statuae super (x, z), statua in (motus_x, 0, motus_z)
 * posita sine gyro: maximum per OMNIA triangula quae punctum
 * tegunt, ordine neglecto. Nullum: -1 */
interior f32
_summum_statuae (
    constans Statua* statua,
                f32  x,
                f32  z)
{
    f32 summum = -1.0f;
    i32 j;

    per (j = ZEPHYRUM; j + II < statua->indicum; j += III)
    {
        constans f32* a = &statua->positiones[
            statua->indices[j] * III];
        constans f32* b = &statua->positiones[
            statua->indices[j + I] * III];
        constans f32* d = &statua->positiones[
            statua->indices[j + II] * III];
                 f32 area = (b[ZEPHYRUM] - a[ZEPHYRUM]) * (d[II]
                     - a[II]) - (d[ZEPHYRUM] - a[ZEPHYRUM]) * (b[II]
                     - a[II]);
                 f32 u;
                 f32 v;
                 f32 y;

        si (area > -0.000001f && area < 0.000001f)
        {
            perge;
        }
        u = ((x - a[ZEPHYRUM]) * (d[II] - a[II]) - (d[ZEPHYRUM]
            - a[ZEPHYRUM]) * (z - a[II])) / area;
        v = ((b[ZEPHYRUM] - a[ZEPHYRUM]) * (z - a[II]) - (x
            - a[ZEPHYRUM]) * (b[II] - a[II])) / area;
        si (u < 0.0f || v < 0.0f || u + v > 1.0f)
        {
            perge;
        }
        y       = a[I] + u * (b[I] - a[I]) + v * (d[I] - a[I]);
        summum  = y > summum ? y : summum;
    }
    redde summum;
}

/* PETRA: res genitoris gressibilis
 superficiem suam in tabulam
 * gressus inscribit - summum solum est, paries gradus altitudinis,
 * clivus arduus solidus */
interior vacuum
_sectio_petra (
    CredoContextus* c)
{
                    Piscina* piscina = _piscina();
    GenitorScaenaDescriptio  d;
              GenitorScaena* s;
                MundusSolum* solum;
                     Mundus  mundus;
               MundusCorpus  corpus;
                        f32  y        = -1.0f;
                        i32  solidae  = ZEPHYRUM;
                        i32  petrae   = ZEPHYRUM;
                        i32  i;
                        i32  k;
                        i32  semen;
               StatuaLocata  locatae[IV];
                        i32  discordes    = ZEPHYRUM;
                        i32  scandibiles  = ZEPHYRUM;

    (vacuum)c;
    CREDO_VERUM (genitor_scopulus()->gressibilis);
    CREDO_VERUM (genitor_saxum()->gressibilis);
    CREDO_FALSUM (genitor_betula()->gressibilis);

    /* moles humilis (summum II) circa originem, x in [-1.5, 1.5],
     * z in [-2, 2]; moles alta (summum IV) iuxta, x in [1.5, 4.5] */
    memset(&d, ZEPHYRUM, magnitudo(d));
    d.latus          = 32.0f;
    d.tempus_anni    = 1.0f;
    d.vacuum_z       = 8.0f;
    d.vacuum_radius  = 1.0f;
    d.regularum      = II;
    _regula_molis(&d.regulae[ZEPHYRUM], 0.0f, 1.0f);
    _regula_molis(&d.regulae[I], 3.0f, 2.0f);
    s = genitor_scaena_struere(&d, piscina);
    CREDO_NECESSE (s != NIHIL);
    CREDO_AEQUALIS_S32 ((s32)genitor_scaena_res(s), II);
    solum = genitor_scaena_solum(s);
    /* summum molis gressibile, altitudine vera; humus circa manet */
    CREDO_AEQUALIS_S32 ((s32)mundus_solum_genus(solum, 0.1f, 0.1f),
        (s32)MUNDUS_SOLUM_GRESSIBILE);
    CREDO_VERUM (mundus_solum_altitudo(solum, 0.1f, 0.1f, &y));
    CREDO_F32_PROXIMUS (y, 2.0f, 0.001f);
    CREDO_VERUM (mundus_solum_altitudo(solum, 1.3f, 1.8f, &y));
    CREDO_F32_PROXIMUS (y, 2.0f, 0.001f);
    CREDO_VERUM (mundus_solum_altitudo(solum, 3.1f, 0.1f, &y));
    CREDO_F32_PROXIMUS (y, 4.0f, 0.001f);
    CREDO_VERUM (mundus_solum_altitudo(solum, -1.7f, 0.1f, &y));
    CREDO_F32_PROXIMUS (y, 0.0f, 0.001f);
    CREDO_VERUM (mundus_solum_altitudo(solum, 0.1f, 2.2f, &y));
    CREDO_F32_PROXIMUS (y, 0.0f, 0.001f);
    /* discus obstaculi (radius V) NON ponitur: extra molem humus
     * gressibilis; paries rectus nullam cellam solidam habet */
    CREDO_AEQUALIS_S32 ((s32)mundus_solum_genus(solum, 0.1f, 3.0f),
        (s32)MUNDUS_SOLUM_GRESSIBILE);
    per (k = ZEPHYRUM; k < solum->altitudo; k++)
    {
        per (i = ZEPHYRUM; i < solum->latitudo; i++)
        {
            si (solum->genera[k * solum->latitudo + i]
                == (i8)MUNDUS_SOLUM_SOLIDUM)
            {
                solidae++;
            }
        }
    }
    CREDO_AEQUALIS_I32 (solidae, ZEPHYRUM);
    /* gressus: in summo ambulatur; ab humo in molem et a mole humili
     * in altam non itur (paries); in aere supra summum locus patet,
     * infra non */
    CREDO_VERUM (mundus_solum_stare(solum, 0.1f, 0.1f, 0.5f));
    CREDO_VERUM (mundus_solum_licet(solum, 0.1f, 0.1f, 0.3f, 0.1f,
        0.5f));
    CREDO_FALSUM (mundus_solum_licet(solum, 0.1f, 2.8f, 0.1f, 2.4f,
        0.5f));
    CREDO_FALSUM (mundus_solum_licet(solum, 0.6f, 0.1f, 1.2f, 0.1f,
        0.5f));
    CREDO_VERUM (mundus_solum_patet(solum, 0.1f, 0.1f, 0.5f, 2.2f));
    CREDO_FALSUM (mundus_solum_patet(solum, 0.1f, 0.1f, 0.5f, 1.0f));
    CREDO_FALSUM (mundus_solum_patet(solum, 3.1f, 0.1f, 0.5f, 2.2f));

    /* CORPUS: in parietem ambulans sistitur in humo; saliens in
     * summum molis humilis descendit et ibi stat */
    memset(&corpus, ZEPHYRUM, magnitudo(corpus));
    corpus.radius    = MUNDUS_CORPORIS_RADIUS;
    mundus.solum     = solum;
    mundus.corpora   = &corpus;
    mundus.corporum  = I;
    CREDO_NECESSE (mundus_corpus_ponere(&mundus, &corpus, 0.1f, 5.0f));
    corpus.intendit    = VERUM;
    corpus.intentum_z  = -1.0f;
    per (k = ZEPHYRUM; k < CXX; k++)
    {
        mundus_gradi(&mundus, 1.0f / 60.0f);
    }
    CREDO_VERUM (corpus.z > 2.3f && corpus.z < 3.0f);
    CREDO_F32_PROXIMUS (corpus.y, 0.0f, 0.001f);
    corpus.salire_vult = VERUM;
    per (k = ZEPHYRUM; k < CXX; k++)
    {
        /* post saltum sistit, ne ultra molem ambulet */
        corpus.intendit = k < XLV;
        mundus_gradi(&mundus, 1.0f / 60.0f);
    }
    corpus.intendit = VERUM;
    CREDO_FALSUM (corpus.in_aere);
    CREDO_F32_PROXIMUS (corpus.y, 2.0f, 0.001f);
    CREDO_VERUM (corpus.z < 2.0f);
    /* inde in molem altam (paries II unitatum) ambulans sistitur */
    corpus.intentum_z = 0.0f;
    corpus.intentum_x = 1.0f;
    per (k = ZEPHYRUM; k < CXX; k++)
    {
        mundus_gradi(&mundus, 1.0f / 60.0f);
    }
    CREDO_VERUM (corpus.x < 1.5f);
    CREDO_F32_PROXIMUS (corpus.y, 2.0f, 0.001f);
    /* et de margine molis in humum cadit */
    corpus.intentum_x = -1.0f;
    per (k = ZEPHYRUM; k < CLXXX; k++)
    {
        mundus_gradi(&mundus, 1.0f / 60.0f);
    }
    CREDO_VERUM (corpus.x < -2.0f);
    CREDO_F32_PROXIMUS (corpus.y, 0.0f, 0.001f);
    piscina_vacare(piscina);

    /* CLIVUS ARDUUS: saxa ordinaria (facies obliquae, nutus) per
     * semina - cella petrae solida est SI ET SOLUM SI ab uno latere
     * vicina plus quam 0.45 superest et ab adverso plus quam 0.45
     * subest; utrumque genus occurrit */
    solidae = ZEPHYRUM;
    per (semen = ZEPHYRUM; semen < VI; semen++)
    {
        memset(&d, ZEPHYRUM, magnitudo(d));
        d.latus                      = 16.0f;
        d.tempus_anni                = 1.0f;
        d.vacuum_z                   = 6.0f;
        d.vacuum_radius              = 1.0f;
        d.regularum                  = I;
        d.regulae[ZEPHYRUM].genitor  = genitor_saxum();
        genitor_petitio_ordinaria(genitor_saxum(),
            &d.regulae[ZEPHYRUM].petitio);
        d.regulae[ZEPHYRUM].petitio.semen = semen;
        d.regulae[ZEPHYRUM].petitio.valores[
            genitor_parametrum_invenire(genitor_saxum(), "tabula")]
            = 0.0f;
        d.regulae[ZEPHYRUM].petitio.valores[
            genitor_parametrum_invenire(genitor_saxum(), "nutus")]
            = 25.0f;
        d.regulae[ZEPHYRUM].numerus = I;
        d.regulae[ZEPHYRUM].formae = I;
        s = genitor_scaena_struere(&d, piscina);
        CREDO_NECESSE (s != NIHIL);
        solum = genitor_scaena_solum(s);
        CREDO_AEQUALIS_S32 ((s32)genitor_scaena_locatas(s, locatae,
            IV), II);
        per (k = I; k + I < solum->altitudo; k++)
        {
            per (i = I; i + I < solum->latitudo; i++)
            {
                constans f32* a = &solum->altitudines[
                    k * solum->latitudo + i];
                         f32 supra  = a[ZEPHYRUM] + 0.45f;
                         f32 infra  = a[ZEPHYRUM] - 0.45f;
                         s32 lata   = (s32)solum->latitudo;
                         b32 arduum;

                si (   solum->scandibilia
                    && solum->scandibilia[k * solum->latitudo + i])
                {
                    scandibiles++;
                }
                si (!(a[ZEPHYRUM] > 0.0f))
                {
                    CREDO_AEQUALIS_S32 ((s32)solum->genera[
                        k * solum->latitudo + i],
                        (s32)MUNDUS_SOLUM_GRESSIBILE);
                    perge;
                }
                petrae++;
                /* altitudo cellae = SUMMUM statuae super centrum
                 * cellae (saxum in origine, sine gyro) */
                {
                    f32 verum = _summum_statuae(locatae[I].statua,
                        solum->origo_x + ((f32)i + 0.5f) * 0.25f,
                        solum->origo_z + ((f32)k + 0.5f) * 0.25f);

                    si (   verum - a[ZEPHYRUM] > 0.0005f
                        || a[ZEPHYRUM] - verum > 0.0005f)
                    {
                        discordes++;
                    }
                }
                arduum = (a[-I] > supra && a[I] < infra)
                    || (a[I] > supra && a[-I] < infra)
                    || (a[-lata] > supra && a[lata] < infra)
                    || (a[lata] > supra && a[-lata] < infra);
                CREDO_AEQUALIS_S32 ((s32)solum->genera[
                    k * solum->latitudo + i],
                    (s32)(arduum ? MUNDUS_SOLUM_SOLIDUM
                        : MUNDUS_SOLUM_GRESSIBILE));
                si (arduum)
                {
                    solidae++;
                }
            }
        }
        piscina_vacare(piscina);
    }
    CREDO_VERUM (petrae > CC);
    /* cellae petrae, nec aliae, scandibiles */
    CREDO_AEQUALIS_I32 (scandibiles, petrae);
    CREDO_AEQUALIS_I32 (discordes, ZEPHYRUM);
    CREDO_VERUM (solidae > ZEPHYRUM);
    CREDO_VERUM (solidae < petrae / II);
    piscina_destruere(piscina);
}

hic_manens constans CredoSectio SECTIONES[] = {

    { "ordinaria", _sectio_ordinaria, NIHIL, NIHIL, NIHIL, NIHIL },
    { "humus", _sectio_humus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "regulae", _sectio_regulae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "dispersiones", _sectio_dispersiones, NIHIL, NIHIL, NIHIL,
      NIHIL },
    { "petra", _sectio_petra, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("genitor_scaena", SECTIONES);
}
