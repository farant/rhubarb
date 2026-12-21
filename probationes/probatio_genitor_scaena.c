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

hic_manens constans CredoSectio SECTIONES[] = {
    { "ordinaria", _sectio_ordinaria, NIHIL, NIHIL, NIHIL, NIHIL },
    { "humus", _sectio_humus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "regulae", _sectio_regulae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "dispersiones", _sectio_dispersiones, NIHIL, NIHIL, NIHIL,
      NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("genitor_scaena", SECTIONES);
}
