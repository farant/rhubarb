/* probatio_pannus.c - pannus, partes statuae in pannum versae, tunica
 * procyonis: quies, membra, saltus, motus */

#include "credo.h"
#include "heros.h"
#include "heros_descriptio.h"
#include "heros_motus.h"
#include "heros_pannus.h"
#include "heros_plagula.h"
#include "heros_procyon.h"
#include "heros_cunicula.h"
#include "heros_salamandra.h"
#include "heros_fungus.h"
#include "heros_vulpes.h"
#include "pannus.h"
#include "statua_glb.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define ORDINES    VI
#define COLUMNAE   VIII
#define PUNCTA     (ORDINES * COLUMNAE)
#define QUADRUM    (1.0f / 60.0f)

hic_manens Piscina* piscina_suitae;

/* numerus infra (supra) limitem; fractus scribitur */
interior b32
_infra (
    f32 numerus,
    f32 limes)
{
    si (!(numerus < limes))
    {
        imprimere("  %.5f non infra %.5f\n", (duplex)numerus,
            (duplex)limes);
        redde FALSUM;
    }
    redde VERUM;
}

interior StereometriaVector
_v (
    f32 x,
    f32 y,
    f32 z)
{
    redde stereometria_vector(x, y, z);
}

/* velum planum: x -0.5 .. 0.5, y 1 .. 0, z 0; foras +z */
interior Pannus*
_velum (
    constans PannusMembrum* membra,
                       i32  membrorum)
{
    StereometriaVector puncta[PUNCTA];
           PannusForma f;
                   i32 k;

    per (k = ZEPHYRUM; k < PUNCTA; k++)
    {
        puncta[k] = _v((f32)(k % COLUMNAE) / (f32)(COLUMNAE - I) - 0.5f,
            1.0f - (f32)(k / COLUMNAE) / (f32)(ORDINES - I), 0.0f);
    }
    memset(&f, ZEPHYRUM, magnitudo(f));
    f.puncta     = puncta;
    f.plagae     = I;
    f.ordines    = ORDINES;
    f.columnae   = COLUMNAE;
    f.medium     = _v(0.0f, 0.0f, -0.5f);
    f.membra     = membra;
    f.membrorum  = membrorum;
    f.mores      = pannus_mores_ordinarii();
    redde pannus_creare(piscina_suitae, &f);
}

/* distantia maxima puncti a loco quietis in sede */
interior f32
_vagatio (
                constans Pannus* p,
             StereometriaMatrix  sedes)
{
    f32 maxima = 0.0f;
    i32 k;

    per (k = ZEPHYRUM; k < pannus_punctorum(p); k++)
    {
        StereometriaVector q = _v((f32)(k % COLUMNAE) / (f32)(COLUMNAE
            - I) - 0.5f, 1.0f - (f32)(k / COLUMNAE) / (f32)(ORDINES
            - I), 0.0f);
        f32 d = stereometria_longitudo(stereometria_subtrahere(
            stereometria_addere(pannus_puncta(p)[k], pannus_origo(p)),
            stereometria_punctum_transformare(sedes, q, NIHIL)));

        /* numerus non finitus quoque deprehenditur */
        si (!(d <= maxima))
        {
            maxima = d;
        }
    }
    redde maxima;
}

interior vacuum
_sectio_quies (
    CredoContextus* ctx)
{
              Pannus* p = _velum(NIHIL, ZEPHYRUM);
  StereometriaMatrix  s = stereometria_multiplicare(
      stereometria_translatio(_v(300.0f, 20.0f, -700.0f)),
      stereometria_rotatio_y(1.1f));
                 i32 k;

    (vacuum)ctx;
    CREDO_NON_NIHIL(p);
    CREDO_GRADUS("figura recta stat: rete non movetur");
    per (k = ZEPHYRUM; k < 600u; k++)
    {
        pannus_gradi(p, s, NIHIL, _v(0.0f, 0.0f, 0.0f), QUADRUM);
    }
    CREDO_VERUM(_infra(_vagatio(p, s), 0.001f));
    CREDO_GRADUS("inclinata: ad verticalem vergit, summum haeret");
    s = stereometria_rotatio_x(0.5f);
    pannus_quiescere(p);
    per (k = ZEPHYRUM; k < 240u; k++)
    {
        pannus_gradi(p, s, NIHIL, _v(0.0f, 0.0f, 0.0f), QUADRUM);
    }
    CREDO_VERUM(_infra(0.05f, _vagatio(p, s)));
    CREDO_VERUM(_infra((f32)fabs((f64)(pannus_puncta(p)[ZEPHYRUM].z
        - 1.0f * (f32)sin(0.5))), 0.001f));
    CREDO_GRADUS("ventus pannum movet, sine vento redit");
    s = stereometria_identitas();
    pannus_quiescere(p);
    per (k = ZEPHYRUM; k < 120u; k++)
    {
        pannus_gradi(p, s, NIHIL, _v(0.0f, 0.0f, 8.0f), QUADRUM);
    }
    CREDO_VERUM(_infra(0.05f, pannus_puncta(p)[PUNCTA - I].z));
    per (k = ZEPHYRUM; k < 600u; k++)
    {
        pannus_gradi(p, s, NIHIL, _v(0.0f, 0.0f, 0.0f), QUADRUM);
    }
    CREDO_VERUM(_infra(_vagatio(p, s), 0.01f));
}

interior vacuum
_sectio_membrum (
    CredoContextus* ctx)
{
         PannusMembrum  m;
                Pannus* p;
                   i32  k;
                   f32  pessima = 0.0f;

    (vacuum)ctx;
    m.a         = _v(-0.6f, 0.4f, -0.30f);
    m.b         = _v(0.6f, 0.4f, -0.30f);
    m.radius_a  = 0.2f;
    m.radius_b  = 0.2f;
    m.latus     = 1.0f;
    p           = _velum(&m, I);
    CREDO_NON_NIHIL(p);
    CREDO_GRADUS("membrum velum impellit neque transit");
    per (k = ZEPHYRUM; k < 180u; k++)
    {
        /* prorsum usque ad 0.40, ergo 0.30 ultra planum velo */
                       f32 z = (f32)(k < 60u ? k : 60u) / 60.0f * 0.40f;
        StereometriaMatrix t = stereometria_translatio(_v(0.0f, 0.0f,
            z));
        f32 d;

        pannus_gradi(p, stereometria_identitas(), &t, _v(0.0f, 0.0f,
            0.0f), QUADRUM);
        d        = pannus_penetratio(p, &t);
        pessima  = d > pessima ? d : pessima;
    }
    CREDO_VERUM(_infra(pessima, 0.005f));
    CREDO_VERUM(_infra(0.25f, pannus_puncta(p)[III * COLUMNAE
        + III].z));
    CREDO_GRADUS("retractum: velum ad quietem redit");
    per (k = ZEPHYRUM; k < 600u; k++)
    {
        StereometriaMatrix t = stereometria_identitas();

        pannus_gradi(p, stereometria_identitas(), &t, _v(0.0f, 0.0f,
            0.0f), QUADRUM);
    }
    CREDO_VERUM(_infra(_vagatio(p, stereometria_identitas()), 0.01f));
}

interior vacuum
_sectio_saltus (
    CredoContextus* ctx)
{
                Pannus* p        = _velum(NIHIL, ZEPHYRUM);
                Pannus* q        = _velum(NIHIL, ZEPHYRUM);
    StereometriaVector  locus    = _v(0.0f, 0.0f, 0.0f);
                   f32  pessima  = 0.0f;
                   f32  dt[V];
                   i32  k;

    (vacuum)ctx;
    dt[ZEPHYRUM]  = 0.004f;
    dt[I]         = QUADRUM;
    dt[II]        = 0.05f;
    dt[III]       = 0.4f;
    dt[IV]        = 0.0f;
    CREDO_NON_NIHIL(p);
    CREDO_NON_NIHIL(q);
    CREDO_GRADUS("impetus, translatio, quadra inaequalia: intra fines");
    per (k = ZEPHYRUM; k < 2000u; k++)
    {
        StereometriaMatrix s;
                       f32 t = dt[k * VII % XI % V];
                       f32 v;

        locus.x += (k % 40u < XX ? 25.0f : -25.0f) * t;
        locus.y += (k % 90u < XLV ? 9.0f : -9.0f) * t;
        si (k % 250u == 249u)
        {
            locus.z += 4000.0f;
        }
        s = stereometria_multiplicare(stereometria_translatio(locus),
            stereometria_multiplicare(stereometria_rotatio_y((f32)k
                * 0.35f), stereometria_rotatio_x((f32)(k % 70u)
                * 0.1f)));
        pannus_gradi(p, s, NIHIL, _v(3.0f, 0.0f, -6.0f), t);
        pannus_gradi(q, s, NIHIL, _v(3.0f, 0.0f, -6.0f), t);
        v = t > 0.0f ? _vagatio(p, s) : 0.0f;
        si (!(v <= pessima))
        {
            pessima = v;
        }
    }
    CREDO_VERUM(_infra(pessima, pannus_mores_ordinarii().vagatio
        + 0.01f));
    CREDO_GRADUS("idem cursus, idem pannus");
    CREDO_AEQUALIS_S32((s32)memcmp(pannus_puncta(p), pannus_puncta(q),
        PUNCTA * magnitudo(StereometriaVector)), ZEPHYRUM);
}

interior s32
_cyclus (
       constans Statua* s,
    constans character* titulus)
{
    i32 k;

    per (k = ZEPHYRUM; k < s->cyclorum; k++)
    {
        si (chorda_aequalis_literis(s->cycli[k].titulus, titulus))
        {
            redde (s32)k;
        }
    }
    redde -I;
}

/* distantia maxima verticum panni a statua rigida in quiete */
interior f32
_a_rigida (
         constans Statua* s,
    constans StatuaLocata* l)
{
    StereometriaMatrix quies[HEROIS_ARTICULI];
                   f32 maxima  = 0.0f;
                   i32 n       = ZEPHYRUM;
                   b32 stola   = heros_nodus_pingitur(s,
                       (i32)HEROIS_STOLA_ANTERIOR);
                   i32 nodi[IV];
                   i32 m;
                   i32 j;
                   i32 k;
                   i32 i;

    statua_positura(s, -1, 0.0f, quies);
    /* ordine quo heros_pannus eos sumit */
    nodi[ZEPHYRUM]              = (i32)HEROIS_STOLA_ANTERIOR;
    nodi[stola ? I : ZEPHYRUM]  = (i32)HEROIS_LACINIA_SINISTRA;
    nodi[stola ? III : I]       = (i32)HEROIS_LACINIA_DEXTRA;
    nodi[II]                    = (i32)HEROIS_STOLA_POSTERIOR;
    per (m = ZEPHYRUM; m < (i32)(stola ? IV : II); m++)
    {
        constans StatuaRete* r = &s->retia[s->nodi[nodi[m]].rete];

        j = nodi[m];
        per (k = r->pars_prima; k < r->pars_prima + r->partium; k++)
        {
            per (i = ZEPHYRUM; i < s->partes[k].indicum; i++, n++)
            {
                constans f32* a = s->positiones + III * s->indices[
                    s->partes[k].index_primus + i];
                constans f32* b = l->statua->positiones + III
                    * l->statua->indices[n];
                f32 d = stereometria_longitudo(stereometria_subtrahere(
                    stereometria_punctum_transformare(quies[j],
                        _v(a[ZEPHYRUM], a[I], a[II]), NIHIL),
                    stereometria_punctum_transformare(l->locatio,
                        _v(b[ZEPHYRUM], b[I], b[II]), NIHIL)));

                si (!(d <= maxima))
                {
                    maxima = d;
                }
            }
        }
    }
    CREDO_AEQUALIS_I32(n, l->statua->indicum);
    redde maxima;
}

interior vacuum
_figuram_probare (
    Statua* s,
       f32  latus,
       f32  limes)
{
    hic_manens constans character* constans CYCLI[] = { "idle", "walk",
        "run", "jump_takeoff", "fall", "attack_1" };
     StereometriaMatrix  matrices[HEROIS_ARTICULI];
     StereometriaMatrix  locatio  = stereometria_identitas();
           PannusStatua* p;
           StatuaLocata  l;
                    i32  c;
                    i32  k;

    CREDO_NON_NIHIL(s);
    CREDO_VERUM(heros_motus_vestiti_addere(s, latus,
        piscina_suitae));
    p = heros_pannus_creare(piscina_suitae, s, NIHIL);
    CREDO_NON_NIHIL(p);
    CREDO_GRADUS("stans: forma eadem quam faber fecit");
    statua_positura(s, -1, 0.0f, matrices);
    per (k = ZEPHYRUM; k < 120u; k++)
    {
        pannus_statua_gradi(p, matrices, &locatio, _v(0.0f, 0.0f, 0.0f),
            QUADRUM);
    }
    pannus_statua_locare(p, &l);
    CREDO_VERUM(_infra(_a_rigida(s, &l), 0.003f));
    per (c = ZEPHYRUM; c < (i32)(magnitudo(CYCLI)
        / magnitudo(CYCLI[ZEPHYRUM])); c++)
    {
        f32 pessima  = 0.0f;
        s32 cyclus   = _cyclus(s, CYCLI[c]);

        CREDO_GRADUS(CYCLI[c]);
        CREDO_VERUM(cyclus >= 0);
        pannus_statua_quiescere(p);
        per (k = ZEPHYRUM; k < 240u; k++)
        {
            f32 d;

            statua_positura(s, cyclus, (f32)k * QUADRUM, matrices);
            pannus_statua_gradi(p, matrices, &locatio, _v(0.0f, 0.0f,
                0.0f), QUADRUM);
            d        = pannus_statua_penetratio(p);
            pessima  = d > pessima ? d : pessima;
        }
        imprimere("  %s: penetratio maxima %.4f\n", CYCLI[c],
            (duplex)pessima);
        CREDO_VERUM(_infra(pessima, limes));
    }
    CREDO_GRADUS("partes rigidae celantur");
    pannus_statua_celare(p, matrices);
    CREDO_VERUM(matrices[HEROIS_LACINIA_DEXTRA].e[V] == 0.0f);
    CREDO_GRADUS("ex plagula: tituli nodos dant");
    {
        StatuaFructus f = statua_glb_legere(heros_plagulam_scribere(s,
            piscina_suitae), piscina_suitae);

        CREDO_VERUM(f.successus);
        CREDO_NON_NIHIL(heros_pannus_creare(piscina_suitae, f.statua,
            f.tituli));
    }
}

interior vacuum
_sectio_solum (
    CredoContextus* ctx)
{
                Pannus* p = _velum(NIHIL, ZEPHYRUM);
    StereometriaMatrix  s;
                   f32  imum = 1.0f;
                   i32  k;
                   i32  n;

    (vacuum)ctx;
    CREDO_NON_NIHIL(p);
    CREDO_GRADUS("velum descendit: ora in solo iacet, summum haeret");
    per (k = ZEPHYRUM; k < 180u; k++)
    {
        s = stereometria_translatio(_v(0.0f, k < 90u ? 50.0f
            - (f32)k * 0.004f : 49.64f, 0.0f));
        pannus_solum_ponere(p, 50.0f);
        pannus_gradi(p, s, NIHIL, _v(0.0f, 0.0f, 0.0f), QUADRUM);
        per (n = COLUMNAE; n < PUNCTA; n++)
        {
            f32 y = pannus_puncta(p)[n].y + pannus_origo(p).y - 50.0f;

            imum = y < imum ? y : imum;
        }
    }
    CREDO_VERUM(_infra(-0.001f, imum));
    CREDO_VERUM(_infra(imum, 0.05f));
    CREDO_VERUM(_infra((f32)fabs((f64)(pannus_puncta(p)[ZEPHYRUM].y
        - 1.0f)), 0.001f));
}

interior vacuum
_sectio_procyon (
    CredoContextus* ctx)
{
    (vacuum)ctx;
    _figuram_probare(heros_procyon(piscina_suitae),
        HEROIS_PROCYONIS_VESTIS, 0.05f);
}

/* quam longe nodus a loco rigido foras (x) motus sit */
interior f32
_peram_movere (
            PannusStatua* p,
      StereometriaMatrix* matrices,
      StereometriaMatrix* locatio)
{
    f32 x;
    i32 k;

    pannus_statua_quiescere(p);
    per (k = ZEPHYRUM; k < 120u; k++)
    {
        pannus_statua_gradi(p, matrices, locatio, _v(0.0f, 0.0f, 0.0f),
            QUADRUM);
    }
    x = matrices[HEROIS_PERA].e[XII];
    pannus_statua_innixum_ponere(p, matrices, locatio);
    redde matrices[HEROIS_PERA].e[XII] - x;
}

interior vacuum
_sectio_fungus (
    CredoContextus* ctx)
{
     StereometriaMatrix  matrices[HEROIS_ARTICULI];
     StereometriaMatrix  locatio;
                 Statua* s = heros_fungus(piscina_suitae);
           PannusStatua* p;
          HerosMensurae  m;

    (vacuum)ctx;
    _figuram_probare(s, HEROIS_FUNGI_VESTIS, 0.05f);
    heros_mensurae(&m);
    p = heros_pannus_creare(piscina_suitae, s, NIHIL);
    CREDO_NON_NIHIL(p);
    CREDO_GRADUS("pera in panno quieto non movetur");
    locatio = stereometria_translatio(_v(900.0f, 30.0f, -400.0f));
    statua_positura(s, -1, 0.0f, matrices);
    CREDO_VERUM(_infra(_peram_movere(p, matrices, &locatio), 0.002f));
    CREDO_GRADUS("femur elatum pannum, pannus peram foras pellit");
    statua_positura(s, -1, 0.0f, matrices);
    matrices[HEROIS_CRUS_SINISTRUM].e[XII] += 0.25f * m.scala;
    CREDO_VERUM(_infra(0.01f, _peram_movere(p, matrices, &locatio)));
    CREDO_GRADUS("figura sine pera nihil movet");
    p = heros_pannus_creare(piscina_suitae,
        heros_procyon(piscina_suitae), NIHIL);
    CREDO_NON_NIHIL(p);
    CREDO_VERUM(_peram_movere(p, matrices, &locatio) == 0.0f);
}

interior vacuum
_sectio_cunicula (
    CredoContextus* ctx)
{
    (vacuum)ctx;
    _figuram_probare(heros_cunicula(piscina_suitae),
        HEROIS_CUNICULAE_VESTIS, 0.05f);
}

/* praecinctorium: cauda inter oras posteriores */
interior vacuum
_sectio_salamandra (
    CredoContextus* ctx)
{
    (vacuum)ctx;
    _figuram_probare(heros_salamandra(piscina_suitae),
        HEROIS_SALAMANDRAE_VESTIS, 0.05f);
}

interior vacuum
_sectio_prava (
    CredoContextus* ctx)
{
    PannusForma f;
         chorda tituli[HEROIS_ARTICULI];

    (vacuum)ctx;
    memset(&f, ZEPHYRUM, magnitudo(f));
    memset(tituli, ZEPHYRUM, magnitudo(tituli));
    CREDO_NIHIL(pannus_creare(piscina_suitae, &f));
    CREDO_NIHIL(pannus_creare(piscina_suitae, NIHIL));
    CREDO_GRADUS("tunica vulpis idem patitur");
    CREDO_NON_NIHIL(heros_pannus_creare(piscina_suitae,
        heros_vulpes(piscina_suitae), NIHIL));
    CREDO_GRADUS("figura sine laciniis");
    CREDO_NIHIL(heros_pannus_creare(piscina_suitae,
        heros_vulpes(piscina_suitae), tituli));
}

/* medium puncti imi tubi a talo cruris, in plano xz et altitudine;
 * crure elato tubus sequi debet */
interior vacuum
_sectio_bracae (
    CredoContextus* ctx)
{
    constans character* TEXTUS = "<figura titulus=\"b\">"
        "<pars genus=\"salamandra.truncus\"/>"
        "<pars genus=\"salamandra.crura\"/>"
        "<pictura titulus=\"i\" modus=\"maculae\" color=\"#223\""
        " alter=\"#446\" magnitudo=\"8\"/><forma pars=\"bracae\">"
        "<tubus articulus=\"lacinia_sin\" pictura=\"i\" par=\"verum\""
        " via=\"0.262 1.6 0 0, 0.262 1.54 0 0.22, 0.262 1.1 0 0.29,"
        " 0.262 0.6 0 0.29, 0.262 0.16 0 0.32, 0.262 0.15 0 0\"/>"
        "</forma></figura>";
    HerosFigura f = heros_descriptionem_legere(chorda_ex_literis(TEXTUS,
        piscina_suitae), NIHIL, NIHIL, piscina_suitae);
     StereometriaMatrix  matrices[HEROIS_ARTICULI];
     StereometriaMatrix  locatio = stereometria_identitas();
     StereometriaMatrix  flexa;
           PannusStatua* p;
        constans Pannus* rete;
                    i32  k;
                    i32  g;

    (vacuum)ctx;
    CREDO_NON_NIHIL(f.statua);
    /* genu flexo pannus inter femur et suram premitur */
    _figuram_probare(f.statua, 0.0f, 0.08f);
    p = heros_pannus_creare(piscina_suitae, f.statua, NIHIL);
    CREDO_NON_NIHIL(p);
    rete = pannus_statua_pannus(p);
    CREDO_GRADUS("femur elatum: ora ima tibiam sequitur, alterum"
        " crus manet");
    statua_positura(f.statua, -1, 0.0f, matrices);
    flexa = stereometria_multiplicare(stereometria_multiplicare(
        matrices[HEROIS_CRUS_SINISTRUM], stereometria_rotatio_x(
            -1.2f)), stereometria_identitas());
    matrices[HEROIS_TIBIA_SINISTRA] = stereometria_multiplicare(flexa,
        stereometria_translatio(stereometria_vector(0.0f,
            matrices[HEROIS_TIBIA_SINISTRA].e[XIII]
                - matrices[HEROIS_CRUS_SINISTRUM].e[XIII], 0.0f)));
    matrices[HEROIS_CRUS_SINISTRUM] = flexa;
    per (k = ZEPHYRUM; k < 120u; k++)
    {
        pannus_statua_gradi(p, matrices, &locatio, _v(0.0f, 0.0f, 0.0f),
            QUADRUM);
    }
    per (g = ZEPHYRUM; g < II; g++)
    {
                       i32 n         = pannus_punctorum(rete) / II;
                       i32 columnae  = n / VIII;
        StereometriaVector m         = _v(0.0f, 0.0f, 0.0f);
        StereometriaVector talus = stereometria_punctum_transformare(
            matrices[HEROIS_TIBIA_SINISTRA + g], _v(0.0f, 0.0f, 0.0f),
            NIHIL);

        per (k = ZEPHYRUM; k < columnae; k++)
        {
            m = stereometria_addere(m, pannus_puncta(rete)[(g + I) * n
                - columnae + k]);
        }
        m = stereometria_addere(stereometria_scalare(m, 1.0f
            / (f32)columnae), pannus_origo(rete));
        m = stereometria_subtrahere(m, talus);
        imprimere("  latus %u: ora a genu %.3f %.3f %.3f\n", g,
            (duplex)m.x, (duplex)m.y, (duplex)m.z);
        CREDO_VERUM(g ? m.z < 0.05f && m.z > -0.05f : m.z > 0.10f);
    }
}

/* plagae duae oram x = 0 communem habentes; pendentia: eadem, imo
 * sursum sublato */
interior vacuum
_sectio_sutura (
    CredoContextus* ctx)
{
    StereometriaVector  puncta[PUNCTA * II];
    StereometriaVector  pendentia[PUNCTA * II];
           PannusForma  f;
                Pannus* p;
    StereometriaMatrix  s       = stereometria_identitas();
                   f32  hiatus  = 0.0f;
                   i32  k;
                   i32  j;

    (vacuum)ctx;
    per (k = ZEPHYRUM; k < PUNCTA * II; k++)
    {
        i32 n = k % PUNCTA;

        puncta[k] = _v((f32)(n % COLUMNAE) / (f32)(COLUMNAE - I)
            - (k < PUNCTA ? 1.0f : 0.0f), 1.0f - (f32)(n / COLUMNAE)
            / (f32)(ORDINES - I), 0.0f);
        pendentia[k]    = puncta[k];
        pendentia[k].z  = 0.5f * (1.0f - puncta[k].y);
    }
    memset(&f, ZEPHYRUM, magnitudo(f));
    f.puncta     = puncta;
    f.pendentia  = pendentia;
    f.consuta    = VERUM;
    f.plagae     = II;
    f.ordines    = ORDINES;
    f.columnae   = COLUMNAE;
    f.medium     = _v(0.0f, 0.0f, -0.5f);
    f.mores      = pannus_mores_ordinarii();
    p            = pannus_creare(piscina_suitae, &f);
    CREDO_NON_NIHIL(p);
    CREDO_GRADUS("sutura in motu et vento numquam hiat");
    per (k = ZEPHYRUM; k < 120u; k++)
    {
        s = stereometria_rotatio_y(0.8f * (f32)sin((f64)k * 0.2));
        pannus_gradi(p, s, NIHIL, _v(4.0f, 0.0f, 6.0f), QUADRUM);
        per (j = ZEPHYRUM; j < ORDINES; j++)
        {
            f32 d = stereometria_longitudo(stereometria_subtrahere(
                pannus_puncta(p)[j * COLUMNAE + COLUMNAE - I],
                pannus_puncta(p)[PUNCTA + j * COLUMNAE]));

            hiatus = d <= hiatus ? hiatus : d;
        }
    }
    CREDO_VERUM(_infra(hiatus, 0.00001f));
    CREDO_GRADUS("suspensus in quietem alteram transit et redit");
    s = stereometria_identitas();
    pannus_quiescere(p);
    pannus_suspendere(p, 1.0f);
    per (k = ZEPHYRUM; k < 300u; k++)
    {
        pannus_gradi(p, s, NIHIL, _v(0.0f, 0.0f, 0.0f), QUADRUM);
    }
    CREDO_VERUM(_infra(0.1f, pannus_puncta(p)[PUNCTA - IV].z));
    pannus_suspendere(p, 0.0f);
    per (k = ZEPHYRUM; k < 600u; k++)
    {
        pannus_gradi(p, s, NIHIL, _v(0.0f, 0.0f, 0.0f), QUADRUM);
    }
    CREDO_VERUM(_infra((f32)fabs((f64)pannus_puncta(p)[PUNCTA
        - IV].z), 0.01f));
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "sutura", _sectio_sutura, NIHIL, NIHIL, NIHIL, NIHIL },
    { "quies", _sectio_quies, NIHIL, NIHIL, NIHIL, NIHIL },
    { "membrum", _sectio_membrum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "saltus", _sectio_saltus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "solum", _sectio_solum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "procyon", _sectio_procyon, NIHIL, NIHIL, NIHIL, NIHIL },
    { "fungus", _sectio_fungus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "cunicula", _sectio_cunicula, NIHIL, NIHIL, NIHIL, NIHIL },
    { "salamandra", _sectio_salamandra, NIHIL, NIHIL, NIHIL, NIHIL },
    { "bracae", _sectio_bracae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "prava", _sectio_prava, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    s32 exitus;

    piscina_suitae  = piscina_generare_dynamicum("probatio_pannus",
        I << XXII);
    exitus          = credo_suitam_currere("pannus", SECTIONES);
    piscina_destruere(piscina_suitae);
    redde exitus;
}
