/* probatio_heros.c - heroes: ossa, cycli, gressus, partes */

#include "credo.h"
#include "heros.h"
#include "heros_motus.h"
#include "heros_pannus.h"
#include "heros_plagula.h"
#include "heros_cunicula.h"
#include "heros_salamandra.h"
#include "heros_fungus.h"
#include "heros_procyon.h"
#include "heros_sagittarius.h"
#include "heros_vulpes.h"
#include "incola.h"
#include "mundus_forma.h"
#include "personae_ludi.h"
#include "statua_glb.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

hic_manens Piscina* piscina_suitae;

interior Statua*
_vulpes (vacuum)
{
    Statua* s = heros_vulpes(piscina_suitae);

    CREDO_NON_NIHIL(s);
    CREDO_VERUM(heros_motus_addere(s, piscina_suitae));
    redde s;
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

interior f32
_distantia (
    constans StereometriaMatrix* a,
    constans StereometriaMatrix* b)
{
    redde stereometria_longitudo(stereometria_subtrahere(
        stereometria_vector(a->e[XII], a->e[XIII], a->e[XIV]),
        stereometria_vector(b->e[XII], b->e[XIII], b->e[XIV])));
}

interior vacuum
_sectio_ossa (
    CredoContextus* ctx)
{
           Statua* s = _vulpes();
    HerosMensurae  m;
              i32  k;

    (vacuum)ctx;
    CREDO_GRADUS("ordo communis cum incolis");
    CREDO_AEQUALIS_S32((s32)HEROIS_CORPUS, (s32)INCOLAE_CORPUS);
    CREDO_AEQUALIS_S32((s32)HEROIS_CAPUT, (s32)INCOLAE_CAPUT);
    CREDO_AEQUALIS_S32((s32)HEROIS_BRACCHIUM_SINISTRUM,
        (s32)INCOLAE_BRACCHIUM_SINISTRUM);
    CREDO_AEQUALIS_S32((s32)HEROIS_ANTEBRACCHIUM_DEXTRUM,
        (s32)INCOLAE_ANTEBRACCHIUM_DEXTRUM);
    CREDO_AEQUALIS_S32((s32)HEROIS_CRUS_SINISTRUM,
        (s32)INCOLAE_CRUS_SINISTRUM);
    CREDO_AEQUALIS_S32((s32)HEROIS_CAUDA, (s32)INCOLAE_CAUDA);
    CREDO_AEQUALIS_S32((s32)HEROIS_MANUS_DEXTRA,
        (s32)INCOLAE_MANUS_DEXTRA);
    CREDO_AEQUALIS_S32((s32)HEROIS_PES_DEXTER, (s32)INCOLAE_PES_DEXTER);
    CREDO_GRADUS("genera et altitudo");
    CREDO_AEQUALIS_I32(s->nodorum, (i32)HEROIS_ARTICULI);
    CREDO_VERUM(s->unitates_mundi);
    heros_mensurae(&m);
    CREDO_VERUM(m.genu.y < m.coxa.y && m.talus.y < m.genu.y);
    per (k = ZEPHYRUM; k < (i32)HEROIS_ARTICULI; k++)
    {
        CREDO_NON_NIHIL(heros_articuli_titulus(k));
        CREDO_AEQUALIS_S32(s->nodi[k].parens, heros_articuli_parens(k));
    }
    CREDO_NIHIL(heros_articuli_titulus(HEROIS_ARTICULI));
}

/* titulos quos ludi petunt */
interior vacuum
_sectio_cycli (
    CredoContextus* ctx)
{
    hic_manens constans character* constans TITULI[] = {
        "idle", "walk", "run", "jump_takeoff", "fall", "jump_land",
        "somersault", "tread_water", "breaststroke", "air_dash",
        "wall_hang", "wall_grab", "climb", "wall_shuffle_left",
        "wall_shuffle_right", "wall_lunge_up", "ledge_climb",
        "attack_1", "attack_2", "attack_3", "stomp_windup",
        "stomp_drop", "stomp_hit", "hurt", "down", "get_up"
    };
         Statua* s = _vulpes();
    MundusForma  f = mundus_forma(s, piscina_suitae);
            i32  k;

    (vacuum)ctx;
    per (k = ZEPHYRUM; k < (i32)(magnitudo(TITULI)
        / magnitudo(TITULI[ZEPHYRUM])); k++)
    {
        CREDO_VERUM(_cyclus(s, TITULI[k]) >= ZEPHYRUM);
    }
    CREDO_GRADUS("mundus quemque suo loco invenit");
    CREDO_AEQUALIS_S32(f.cyclus_ambulandi, _cyclus(s, "walk"));
    CREDO_AEQUALIS_S32(f.cyclus_scandendi, _cyclus(s, "climb"));
    CREDO_AEQUALIS_S32(f.cyclus_emersionis, _cyclus(s, "ledge_climb"));
    CREDO_AEQUALIS_S32(f.cyclus_prosilitionis, _cyclus(s,
        "wall_lunge_up"));
    CREDO_AEQUALIS_S32(f.cyclus_ictus, _cyclus(s, "air_dash"));
    CREDO_VERUM(f.altitudo > 1.9f && f.altitudo < 2.2f);
    CREDO_GRADUS("momenta ictuum");
    CREDO_VERUM(heros_motus_ictus(s, _cyclus(s, "attack_1")) > 0.1f);
    CREDO_VERUM(heros_motus_ictus(s, _cyclus(s, "walk")) < 0.0f);
    CREDO_VERUM(heros_motus_ictus(s, -I) < 0.0f);
    CREDO_GRADUS("syrma: quando solum sub corpore deest");
    per (k = ZEPHYRUM; k <= (i32)MUNDUS_STATUS_EMERGIT; k++)
    {
        MundusCorpus corpus;
                 b32 aerius;

        si (   k == MUNDUS_STATUS_SALIT || k == MUNDUS_STATUS_VOLVIT
            || k == MUNDUS_STATUS_ICIT)
        {
            perge;
        }
        memset(&corpus, ZEPHYRUM, magnitudo(corpus));
        corpus.status  = (s32)k;
        aerius         = k == MUNDUS_STATUS_CADIT
            || k == MUNDUS_STATUS_NATAT || k == MUNDUS_STATUS_FLUITAT
            || k >= MUNDUS_STATUS_PREHENDIT;
        CREDO_VERUM(!heros_pannus_sine_solo(s, mundus_corporis_cyclus(
            &corpus, &f)) == !aerius);
    }
    CREDO_AEQUALIS_S32(mundus_corporis_cyclus(NIHIL, &f), -I);
}

/* ossa non extenduntur; pes humum non penetrat; circulus clauditur */
interior vacuum
_sectio_motus (
    CredoContextus* ctx)
{
    StereometriaMatrix  quies[HEROIS_ARTICULI];
    StereometriaMatrix  m[HEROIS_ARTICULI];
    StereometriaMatrix  initium[HEROIS_ARTICULI];
                Statua* s = _vulpes();
                   i32  c;
                   i32  k;

    (vacuum)ctx;
    statua_positura(s, -I, 0.0f, quies);
    per (c = ZEPHYRUM; c < s->cyclorum; c++)
    {
        f32 error   = 0.0f;
        f32 saltus  = 0.0f;
        f32 imum    = 9.0f;

        per (k = ZEPHYRUM; k < XXX; k++)
        {
            f32 d;
            i32 l;

            statua_positura(s, (s32)c, s->cycli[c].duratio * (f32)k
                / 30.0f, m);
            si (!k)
            {
                memcpy(initium, m, magnitudo(m));
            }
            per (l = ZEPHYRUM; l < II; l++)
            {
                d = (f32)fabs((f64)(_distantia(
                    &m[HEROIS_CRUS_SINISTRUM + l],
                    &m[HEROIS_PES_SINISTER + l]) - 0.0f));
                error = d > error ? d : error;
                imum = m[HEROIS_PES_SINISTER + l].e[XIII] < imum
                    ? m[HEROIS_PES_SINISTER + l].e[XIII] : imum;
            }
        }
        statua_positura(s, (s32)c, s->cycli[c].duratio * 0.9999f, m);
        per (k = ZEPHYRUM; k < (i32)HEROIS_ARTICULI; k++)
        {
            f32 d = _distantia(&m[k], &initium[k]);

            saltus = d > saltus ? d : saltus;
        }
        /* crus totum numquam longius quam in quiete */
        CREDO_VERUM(error <= _distantia(&quies[HEROIS_CRUS_SINISTRUM],
            &quies[HEROIS_PES_SINISTER]) + 0.002f);
        CREDO_VERUM(imum > 0.06f);
        si (   (s32)c == _cyclus(s, "walk") || (s32)c == _cyclus(s,
            "run") || (s32)c == _cyclus(s, "idle"))
        {
            CREDO_VERUM(saltus < 0.03f);
        }
    }
}

interior vacuum
_sectio_partes (
    CredoContextus* ctx)
{
    StereometriaMatrix  m[HEROIS_ARTICULI];
                Statua* s = _vulpes();

    (vacuum)ctx;
    statua_positura(s, _cyclus(s, "walk"), 0.1f, m);
    CREDO_GRADUS("baculum in manu, non in sarcina");
    CREDO_VERUM(fabs((f64)m[HEROIS_BACULUM].e[V]) > 0.1);
    CREDO_VERUM(fabs((f64)m[HEROIS_BACULUM_SARCINAE].e[V]) < 0.001);
    statua_positura(s, _cyclus(s, "climb"), 0.1f, m);
    CREDO_GRADUS("scandens baculum in sarcina habet");
    CREDO_VERUM(fabs((f64)m[HEROIS_BACULUM].e[V]) < 0.001);
    CREDO_VERUM(fabs((f64)m[HEROIS_BACULUM_SARCINAE].e[V]) > 0.1);
    CREDO_GRADUS("sarcina demitur, corpus manet");
    heros_partes_celare(m, HEROS_PARS_SARCINA);
    CREDO_VERUM(fabs((f64)m[HEROIS_SARCINA].e[V]) < 0.001);
    CREDO_VERUM(fabs((f64)m[HEROIS_PATINA].e[V]) < 0.001);
    CREDO_VERUM(fabs((f64)m[HEROIS_SACCUS].e[V]) < 0.001);
    CREDO_VERUM(fabs((f64)m[HEROIS_PILLEUS].e[V]) > 0.1);
}

/* memoriam quae proxime dabitur numeris non finitis implet */
interior vacuum
_memoriam_inquinare (vacuum)
{
    Piscina* sordes[VIII];
        i32  k;

    per (k = ZEPHYRUM; k < VIII; k++)
    {
        vacuum* p;

        sordes[k] = piscina_generare_dynamicum("sordes", I << XX);
        p = sordes[k] ? piscina_allocare(sordes[k], D * M) : NIHIL;
        si (p)
        {
            memset(p, 0xFF, D * M);
        }
    }
    per (k = ZEPHYRUM; k < VIII; k++)
    {
        si (sordes[k])
        {
            piscina_destruere(sordes[k]);
        }
    }
}

/* cucullus corpus sequitur: in cyclo nullo ipse vertitur. Sedes eius
 * olim nusquam ponebatur: reliquiae memoriae in plagulam ibant, et si
 * numerus infinitus erat figura tota deerat */
interior vacuum
_sectio_cucullus_quietus (
    CredoContextus* ctx)
{
    i32 figura;

    (vacuum)ctx;
    per (figura = ZEPHYRUM; heros_plagulae_titulus(figura); figura++)
    {
            character via[C];
               chorda octeti;
               chorda iterum;
        StatuaFructus f;
                  i32 cycli;
                  i32 k;
                  i32 j;
                  f32 summum   = 0.0f;
                  i32 canales  = ZEPHYRUM;

        sprintf(via, "statuae/%s.glb", heros_plagulae_titulus(figura));
        octeti = heros_plagula(via, piscina_suitae);
        _memoriam_inquinare();
        iterum = heros_plagula(via, piscina_suitae);
        CREDO_VERUM(octeti.mensura > ZEPHYRUM);
        CREDO_VERUM(chorda_aequalis(octeti, iterum));
        f = statua_glb_legere(octeti, piscina_suitae);
        CREDO_VERUM(f.successus);
        si (!f.successus)
        {
            perge;
        }
        per (cycli = ZEPHYRUM; cycli < f.statua->cyclorum; cycli++)
        {
            constans StatuaCyclus* c = &f.statua->cycli[cycli];

            per (k = ZEPHYRUM; k < c->canalium; k++)
            {
                constans StatuaCanalis* q = &c->canales[k];

                si (   q->nodus      != (s32)HEROIS_CUCULLUS
                    || q->proprietas != STATUA_ROTATIO)
                {
                    perge;
                }
                canales++;
                per (j = ZEPHYRUM; j < q->clavium; j++)
                {
                    f32 w = (f32)fabs((f64)q->valores[j * IV + III]);

                    summum = 1.0f - w > summum ? 1.0f - w : summum;
                }
            }
        }
        CREDO_AEQUALIS_I32(canales, f.statua->cyclorum);
        CREDO_VERUM(summum < 0.0001f);
    }
}

interior vacuum
_sectio_plagula (
    CredoContextus* ctx)
{
    constans PersonaLudi* p = persona_ludi(personam_ludi_invenire(
        "vulpes"));
           StatuaFructus f;
                  chorda octeti;
                     i32 k;

    (vacuum)ctx;
    CREDO_NON_NIHIL(p);
    CREDO_AEQUALIS_I32((i32)strcmp(p->statua, heros_plagulae_titulus(
        ZEPHYRUM)), ZEPHYRUM);
    octeti = heros_plagula(p->via, piscina_suitae);
    CREDO_VERUM(octeti.mensura > ZEPHYRUM);
    f = statua_glb_legere(octeti, piscina_suitae);
    CREDO_VERUM(f.successus);
    CREDO_GRADUS("ossa et cycli lectorem transeunt");
    CREDO_AEQUALIS_I32(f.statua->nodorum, (i32)HEROIS_ARTICULI);
    CREDO_AEQUALIS_I32(f.statua->cyclorum, _vulpes()->cyclorum
        + II);                       /* otia */
    per (k = ZEPHYRUM; k < f.statua->nodorum; k++)
    {
        CREDO_VERUM(chorda_aequalis_literis(f.tituli[k],
            heros_articuli_titulus(k)));
    }
    CREDO_AEQUALIS_I32(f.momentorum, IV);
    CREDO_GRADUS("exemplar emptum ex disco legitur");
    CREDO_AEQUALIS_I32(heros_plagula("statuae/fox-tinkerer.glb",
        piscina_suitae).mensura, ZEPHYRUM);
    CREDO_AEQUALIS_I32((i32)strcmp(heros_plagulae_vetus(ZEPHYRUM),
        "fox-tinkerer"), ZEPHYRUM);
    CREDO_NIHIL(heros_plagulae_vetus(IV));
    CREDO_GRADUS("tituli servati utrique figuram nostram dant");
    CREDO_AEQUALIS_I32(personam_ludi_invenire("vulpes"),
        personam_ludi_invenire("fox"));
    CREDO_AEQUALIS_I32(personam_ludi_invenire("procyon"),
        personam_ludi_invenire("raccoon"));
    CREDO_AEQUALIS_I32(personam_ludi_invenire("fungus"),
        personam_ludi_invenire("mushroom"));
    CREDO_AEQUALIS_I32((i32)strcmp(persona_ludi(personam_ludi_invenire(
        "mushroom"))->statua, "mushroom-remade"), ZEPHYRUM);
    CREDO_GRADUS("figura sola plagula descripta ex binario fit");
    p = persona_ludi(personam_ludi_invenire("meerkat"));
    CREDO_NON_NIHIL(p);
    octeti = heros_plagula(p->via, piscina_suitae);
    CREDO_VERUM(octeti.mensura > ZEPHYRUM);
    f = statua_glb_legere(octeti, piscina_suitae);
    CREDO_VERUM(f.successus);
    CREDO_AEQUALIS_I32(f.statua->nodorum, (i32)HEROIS_ARTICULI);
    CREDO_AEQUALIS_I32(f.statua->cyclorum, _vulpes()->cyclorum
        + II);
    CREDO_GRADUS("salamandra in ludo lucet et otia duo habet");
    p = persona_ludi(personam_ludi_invenire("salamander"));
    CREDO_NON_NIHIL(p);
    octeti = heros_plagula(p->via, piscina_suitae);
    CREDO_VERUM(octeti.mensura > ZEPHYRUM);
    f = statua_glb_legere(octeti, piscina_suitae);
    CREDO_VERUM(f.successus);
    CREDO_AEQUALIS_I32(f.statua->nodorum, (i32)HEROIS_ARTICULI);
    CREDO_AEQUALIS_I32(f.statua->materiarum, II);
    CREDO_AEQUALIS_I32(f.statua->cyclorum, _vulpes()->cyclorum + II);
}

interior vacuum
_sectio_procyon (
    CredoContextus* ctx)
{
    StereometriaMatrix  m[HEROIS_ARTICULI];
                Statua* s = heros_procyon(piscina_suitae);
                   s32  ictus;

    (vacuum)ctx;
    CREDO_NON_NIHIL(s);
    CREDO_AEQUALIS_I32(s->nodorum, (i32)HEROIS_ARTICULI);
    CREDO_VERUM(heros_motus_vestiti_addere(s,
        HEROIS_PROCYONIS_VESTIS, piscina_suitae));
    CREDO_GRADUS("stella virgae solum cum ferit micat");
    ictus = _cyclus(s, "attack_1");
    statua_positura(s, _cyclus(s, "walk"), 0.2f, m);
    CREDO_VERUM(fabs((f64)m[HEROIS_SCINTILLA].e[V]) < 0.001);
    statua_positura(s, ictus, heros_motus_ictus(s, ictus), m);
    CREDO_VERUM(stereometria_longitudo(stereometria_vector(
        m[HEROIS_SCINTILLA].e[ZEPHYRUM], m[HEROIS_SCINTILLA].e[I],
        m[HEROIS_SCINTILLA].e[II])) > 0.3f);
    CREDO_GRADUS("petasus, perspicilla, virga demuntur");
    heros_partes_celare(m, HEROS_PARS_PILLEUS | HEROS_PARS_BACULUM
        | HEROS_PARS_PERSPICILLA);
    CREDO_VERUM(fabs((f64)m[HEROIS_PETASI_APEX].e[V]) < 0.001);
    CREDO_VERUM(fabs((f64)m[HEROIS_PERSPICILLA].e[V]) < 0.001);
    CREDO_VERUM(fabs((f64)m[HEROIS_SCINTILLA].e[V]) < 0.001);
    CREDO_GRADUS("in ludis eligitur");
    {
        constans PersonaLudi* p = persona_ludi(personam_ludi_invenire(
            "procyon"));

        CREDO_NON_NIHIL(p);
        CREDO_VERUM(statua_glb_legere(heros_plagula(p->via,
            piscina_suitae), piscina_suitae).successus);
    }
}

interior vacuum
_sectio_fungus (
    CredoContextus* ctx)
{
      StereometriaMatrix  m[HEROIS_ARTICULI];
                  Statua* s = heros_fungus(piscina_suitae);
    constans PersonaLudi* p = persona_ludi(personam_ludi_invenire(
        "fungus"));

    (vacuum)ctx;
    CREDO_NON_NIHIL(s);
    CREDO_AEQUALIS_I32(s->nodorum, (i32)HEROIS_ARTICULI);
    CREDO_VERUM(heros_motus_vestiti_addere(s, HEROIS_FUNGI_VESTIS,
        piscina_suitae));
    CREDO_GRADUS("pileus et pera demuntur");
    statua_positura(s, _cyclus(s, "walk"), 0.2f, m);
    CREDO_VERUM(fabs((f64)m[HEROIS_PERA].e[V]) > 0.1);
    heros_partes_celare(m, HEROS_PARS_PILLEUS | HEROS_PARS_PERA);
    CREDO_VERUM(fabs((f64)m[HEROIS_PILLEUS].e[V]) < 0.001);
    CREDO_VERUM(fabs((f64)m[HEROIS_PERA].e[V]) < 0.001);
    CREDO_GRADUS("in ludis eligitur");
    CREDO_NON_NIHIL(p);
    CREDO_VERUM(statua_glb_legere(heros_plagula(p->via, piscina_suitae),
        piscina_suitae).successus);
}

interior vacuum
_sectio_cunicula (
    CredoContextus* ctx)
{
    hic_manens constans i32 PLAGAE[IV] = {
        HEROIS_STOLA_ANTERIOR, HEROIS_LACINIA_SINISTRA,
        HEROIS_STOLA_POSTERIOR, HEROIS_LACINIA_DEXTRA
    };
      StereometriaMatrix  m[HEROIS_ARTICULI];
                  Statua* s = heros_cunicula(piscina_suitae);
    constans PersonaLudi* p = persona_ludi(personam_ludi_invenire(
        "rabbit"));
                     i32 k;
                     i32 j;

    (vacuum)ctx;
    CREDO_NON_NIHIL(s);
    CREDO_AEQUALIS_I32(s->nodorum, (i32)HEROIS_ARTICULI);
    CREDO_VERUM(heros_motus_vestiti_addere(s, HEROIS_CUNICULAE_VESTIS,
        piscina_suitae));
    CREDO_GRADUS("stola sine panno clausa manet: plagae cum corpore");
    statua_positura(s, _cyclus(s, "run"), 0.15f, m);
    per (k = ZEPHYRUM; k < IV; k++)
    {
        CREDO_VERUM(heros_nodus_pingitur(s, PLAGAE[k]));
        per (j = ZEPHYRUM; j < XII; j++)
        {
            CREDO_VERUM(fabs((f64)(m[PLAGAE[k]].e[j]
                - m[HEROIS_CORPUS].e[j])) < 0.001);
        }
    }
    CREDO_GRADUS("taenia capitis demitur");
    heros_partes_celare(m, HEROS_PARS_PILLEUS);
    CREDO_VERUM(fabs((f64)m[HEROIS_PETASI_APEX].e[V]) < 0.001);
    CREDO_GRADUS("in ludis eligitur");
    CREDO_NON_NIHIL(p);
    CREDO_AEQUALIS_I32((i32)strcmp(p->statua, "rabbit-remade"),
        ZEPHYRUM);
    CREDO_VERUM(statua_glb_legere(heros_plagula(p->via, piscina_suitae),
        piscina_suitae).successus);
}

/* quantum articulus dilatetur */
interior f64
_dilatatio (
    constans StereometriaMatrix* m)
{
    redde sqrt((f64)(m->e[IV] * m->e[IV] + m->e[V] * m->e[V] + m->e[VI]
        * m->e[VI]));
}

interior vacuum
_sectio_salamandra (
    CredoContextus* ctx)
{
     StereometriaMatrix  m[HEROIS_ARTICULI];
     StereometriaMatrix  n[HEROIS_ARTICULI];
                 Statua* s       = heros_salamandra(piscina_suitae);
                 Statua* vulpes  = heros_vulpes(piscina_suitae);
    constans StatuaRete* rete;
                    i32  lucentes = ZEPHYRUM;
                    i32  k;

    (vacuum)ctx;
    CREDO_NON_NIHIL(s);
    CREDO_NON_NIHIL(vulpes);
    CREDO_AEQUALIS_I32(s->nodorum, (i32)HEROIS_ARTICULI);
    CREDO_VERUM(heros_motus_vestiti_addere(s, HEROIS_SALAMANDRAE_VESTIS,
        piscina_suitae));
    CREDO_GRADUS("maculae materiam lucentem habent, ceterae non");
    CREDO_AEQUALIS_I32(s->materiarum, II);
    CREDO_FALSUM(s->materiae[ZEPHYRUM].emissiva);
    CREDO_VERUM(s->materiae[I].emissiva);
    CREDO_AEQUALIS_I32(vulpes->materiarum, I);
    CREDO_FALSUM(vulpes->materiae[ZEPHYRUM].emissiva);
    per (k = ZEPHYRUM; k < s->partium; k++)
    {
        lucentes += s->partes[k].materia == I && s->partes[k].indicum
            ? I : ZEPHYRUM;
    }
    /* caput, crura, tibiae, pedes, cauda tripertita, flamma */
    CREDO_AEQUALIS_I32(lucentes, XI);
    CREDO_GRADUS("flamma tota lucet");
    rete = &s->retia[s->nodi[HEROIS_FLAMMA].rete];
    /* pars communis semper adest, hic vacua */
    CREDO_AEQUALIS_I32(rete->partium, II);
    CREDO_AEQUALIS_I32(s->partes[rete->pars_prima].indicum, ZEPHYRUM);
    CREDO_AEQUALIS_I32((i32)s->partes[rete->pars_prima + I].materia, I);
    CREDO_VERUM(s->partes[rete->pars_prima + I].indicum > ZEPHYRUM);
    CREDO_GRADUS("rutabulum cum pala in manu est, scandenti neutrum");
    statua_positura(s, _cyclus(s, "idle"), 0.4f, m);
    statua_positura(s, _cyclus(s, "climb"), 0.3f, n);
    CREDO_VERUM(_dilatatio(&m[HEROIS_BACULUM]) > 0.1);
    CREDO_VERUM(_dilatatio(&m[HEROIS_RUTABULUM]) > 0.1);
    CREDO_VERUM(_dilatatio(&n[HEROIS_BACULUM]) < 0.001);
    CREDO_VERUM(_dilatatio(&n[HEROIS_RUTABULUM]) < 0.001);
    CREDO_GRADUS("favilla demitur, flamma cum ea");
    CREDO_VERUM(_dilatatio(&m[HEROIS_FLAMMA]) > 0.1);
    heros_partes_celare(m, HEROS_PARS_FAVILLA);
    CREDO_VERUM(_dilatatio(&m[HEROIS_FAVILLA]) < 0.001);
    CREDO_VERUM(_dilatatio(&m[HEROIS_FLAMMA]) < 0.001);
    CREDO_GRADUS("cauda in humum non mergitur stanti");
    statua_positura(s, _cyclus(s, "idle"), 0.4f, m);
    CREDO_VERUM(m[HEROIS_CAUDA_CUSPIS].e[XIII] > 0.10f);
    CREDO_VERUM(m[HEROIS_CAUDA_CUSPIS].e[XIII] < 0.30f);
    CREDO_GRADUS("nec sedenti");
    statua_positura(s, _cyclus(s, "sit"), 1.0f, m);
    CREDO_VERUM(m[HEROIS_CAUDA_APEX].e[XIII] > 0.10f);
    CREDO_VERUM(m[HEROIS_CAUDA_CUSPIS].e[XIII] > 0.10f);
    CREDO_GRADUS("rutabulum protensum pungit");
    statua_positura(s, _cyclus(s, "attack_1"), 0.25f, m);
    statua_positura(s, _cyclus(s, "attack_1"), 0.10f, n);
    CREDO_VERUM(m[HEROIS_RUTABULUM].e[XIV] > n[HEROIS_RUTABULUM].e[XIV]
        + 0.35f);
    CREDO_GRADUS("palae lamina, non ansa, ferit");
    statua_positura(s, _cyclus(s, "attack_2"), heros_motus_ictus(s,
        _cyclus(s, "attack_2")), m);
    CREDO_VERUM(m[HEROIS_BACULUM].e[VI] > 0.5f * (f32)_dilatatio(
        &m[HEROIS_BACULUM]));
    statua_positura(s, _cyclus(s, "attack_3"), heros_motus_ictus(s,
        _cyclus(s, "attack_3")), m);
    CREDO_VERUM(m[HEROIS_BACULUM].e[VI] > 0.5f * (f32)_dilatatio(
        &m[HEROIS_BACULUM]));
}

interior StereometriaVector
_pugnus (
    constans StereometriaMatrix* m,
                            f32  longitudo)
{
    redde stereometria_punctum_transformare(*m,
        stereometria_vector(0.0f,
        -longitudo, 0.0f), NIHIL);
}

interior vacuum
_sectio_sagittarius (
    CredoContextus* ctx)
{
                Statua* s = _vulpes();
      HerosSagittarius* h = (HerosSagittarius*)piscina_allocare(
          piscina_suitae, magnitudo(HerosSagittarius));
    StereometriaMatrix m[HEROIS_ARTICULI];
          StatuaLocata l;
            HerosArcus a;
    HerosTractusGradus g;
         HerosMensurae q;
                   f32 tarde;
                   i32 k;

    (vacuum)ctx;
    heros_mensurae(&q);
    memset(h, ZEPHYRUM, magnitudo(*h));
    memset(&a, ZEPHYRUM, magnitudo(a));
    memset(&l, ZEPHYRUM, magnitudo(l));
    statua_positura(s, _cyclus(s, "quies"), 0.0f, m);
    l.statua    = s;
    l.locatio   = stereometria_translatio(stereometria_vector(3.0f,
        1.0f, -2.0f));
    a.ante = stereometria_vector(0.0f, 0.0f, 1.0f);
    CREDO_VERUM(heros_tractum_metiri(&a.tractus, s, 1.0f));
    heros_tractus_gradum(&a.tractus, 1.0f, &g);
    a.manubrium = stereometria_vector(3.0f - a.tractus.dextra, 1.0f
        + a.tractus.altum, -2.0f + g.ante);
    a.nervus = stereometria_vector(3.0f - a.tractus.dextra, 1.0f
        + a.tractus.altum, -2.0f + g.ante + g.nervus);
    CREDO_VERUM(heros_figura_est(s));
    CREDO_FALSUM(heros_figura_est(NIHIL));
    CREDO_GRADUS("sine arcu cyclus manet");
    l.matrices = m;
    heros_sagittarium_locare(h, &a, 0.0f, &l);
    CREDO_VERUM(l.matrices == m);
    CREDO_GRADUS("arcus plenus: manus manubrium et nervum tenent");
    a.intentus  = VERUM;
    a.tendit    = VERUM;
    a.tensio    = 1.0f;
    per (k = I; k <= 60u; k++)
    {
        l.matrices = m;
        heros_sagittarium_locare(h, &a, (f32)k / 60.0f, &l);
    }
    CREDO_VERUM(l.matrices != m);
    CREDO_VERUM(stereometria_longitudo(stereometria_subtrahere(
        stereometria_addere(_pugnus(&l.matrices[HEROIS_MANUS_SINISTRA],
        q.pugnus), stereometria_vector(3.0f, 1.0f, -2.0f)),
        a.manubrium)) < 0.06f);
    CREDO_VERUM(stereometria_longitudo(stereometria_subtrahere(
        stereometria_addere(_pugnus(&l.matrices[HEROIS_MANUS_DEXTRA],
        q.pugnus), stereometria_vector(3.0f, 1.0f, -2.0f)), a.nervus))
        < 0.06f);
    CREDO_GRADUS("ossa non extenduntur, crura manent");
    CREDO_VERUM(fabs((f64)(_distantia(&l.matrices[
        HEROIS_BRACCHIUM_DEXTRUM],
        &l.matrices[HEROIS_ANTEBRACCHIUM_DEXTRUM])
        - _distantia(&m[HEROIS_BRACCHIUM_DEXTRUM],
        &m[HEROIS_ANTEBRACCHIUM_DEXTRUM]))) < 0.001);
    CREDO_VERUM(_distantia(&l.matrices[HEROIS_PES_DEXTER],
        &m[HEROIS_PES_DEXTER]) < 0.0001f);
    tarde = h->tractus;
    CREDO_GRADUS("post emissionem ad cyclum redit");
    a.tendit = FALSUM;
    a.tensio = 0.0f;
    per (k = 61u; k <= 180u; k++)
    {
        l.matrices = m;
        heros_sagittarium_locare(h, &a, (f32)k / 60.0f, &l);
    }
    CREDO_VERUM(l.matrices == m);
    CREDO_GRADUS("iactus celer: tractus brevis");
    a.tendit = VERUM;
    a.tensio = 0.1f;
    heros_sagittarium_locare(h, &a, 3.02f, &l);
    CREDO_VERUM(h->tractus < tarde * 0.2f);
}

/* ludus figuram ex titulo petit ("statuae/TITULUS.glb"); via alia
 * personam in electione bonam, in mundo absentem facit */
interior vacuum
_sectio_viae (
    CredoContextus* ctx)
{
    character via[C];
          i32 visae = ZEPHYRUM;
          i32 n;
          i32 k;

    (vacuum)ctx;
    per (n = ZEPHYRUM; n < PERSONAE_LUDI; n++)
    {
        constans PersonaLudi* p = persona_ludi(n);

        per (k = ZEPHYRUM; heros_plagulae_titulus(k); k++)
        {
            si (strcmp(heros_plagulae_titulus(k), p->statua)
                != ZEPHYRUM)
            {
                perge;
            }
            sprintf(via, "statuae/%s.glb", p->statua);
            CREDO_AEQUALIS_I32((i32)strcmp(via, p->via), ZEPHYRUM);
            visae++;
        }
    }
    CREDO_GRADUS("omnis figura domestica eligi potest");
    CREDO_AEQUALIS_I32(visae, k);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "ossa", _sectio_ossa, NIHIL, NIHIL, NIHIL, NIHIL },
    { "cycli", _sectio_cycli, NIHIL, NIHIL, NIHIL, NIHIL },
    { "motus", _sectio_motus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "partes", _sectio_partes, NIHIL, NIHIL, NIHIL, NIHIL },
    { "cucullus quietus", _sectio_cucullus_quietus, NIHIL, NIHIL,
        NIHIL, NIHIL },
    { "plagula", _sectio_plagula, NIHIL, NIHIL, NIHIL, NIHIL },
    { "viae", _sectio_viae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "procyon", _sectio_procyon, NIHIL, NIHIL, NIHIL, NIHIL },
    { "fungus", _sectio_fungus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "cunicula", _sectio_cunicula, NIHIL, NIHIL, NIHIL, NIHIL },
    { "salamandra", _sectio_salamandra, NIHIL, NIHIL, NIHIL, NIHIL },
    { "sagittarius", _sectio_sagittarius, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    s32 exitus;

    piscina_suitae  = piscina_generare_dynamicum("probatio_heros",
        I << XXII);
    exitus          = credo_suitam_currere("heros", SECTIONES);
    piscina_destruere(piscina_suitae);
    redde exitus;
}
