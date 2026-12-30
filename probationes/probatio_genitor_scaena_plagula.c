/* probatio_genitor_scaena_plagula.c - praescripta mundorum
 * probationis: plagula lecta, valores ordinarii, recusationes cum
 * causa, parametra fixa contra tabellam, electa nominata, plagulae
 * repositorii. */

#include "latina.h"
#include "credo.h"
#include "piscina.h"
#include "chorda.h"
#include "filum.h"
#include "genitor.h"
#include "genitor_betula.h"
#include "genitor_scaena.h"
#include "genitor_scaena_plagula.h"
#include "genitor_electa.h"
#include "genitores.h"
#include "genitores_ordinarii.h"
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
    redde piscina_generare_dynamicum("probatio_genitor_plagula",
        (memoriae_index)XXXII * MXXIV * MXXIV);
}

/* quaesitor fictus: clavis "alta" sola nota (altitudo XVI cum
 * dispersione II, crassitudo 0.3, semen XL); ctx non NIHIL: nihil
 * notum */
interior b32
_electum_fictum (
                vacuum* ctx,
    constans Genitores* genitores,
      constans Genitor* g,
    constans character* clavis,
        GenitorElectum* e)
{
    GenitorPetitio petitio;
               f32 dispersiones[GENITOR_PARAMETRA_MAXIMA];

    (vacuum)genitores;
    si (ctx || !g || strcmp(clavis, "alta") != ZEPHYRUM)
    {
        redde FALSUM;
    }
    genitor_petitio_ordinaria(g, &petitio);
    memset(dispersiones, ZEPHYRUM, magnitudo(dispersiones));
    petitio.valores[genitor_parametrum_invenire(g, "altitudo")]
        = 16.0f;
    petitio.valores[genitor_parametrum_invenire(g, "crassitudo")]
        = 0.3f;
    petitio.semen                                             = XL;
    dispersiones[genitor_parametrum_invenire(g, "altitudo")]  = 2.0f;
    redde genitor_electum_componere(e, "tall", g, &petitio,
        dispersiones);
}

interior b32
_legere (
                 Piscina* piscina,
      constans character* textus,
    GenitorScaenaPlagula* p)
{
    redde genitor_scaena_plagula_legere(&index_domus,
        chorda_ex_literis(textus,
        piscina), piscina, _electum_fictum, NIHIL, p);
}

/* recusata, et causa verbum datum continet */
interior b32
_recusata (
               Piscina* piscina,
    constans character* textus,
    constans character* verbum)
{
    GenitorScaenaPlagula p;

    redde !_legere(piscina, textus, &p)
        && strstr(p.causa, verbum) != NIHIL;
}

interior vacuum
_sectio_lectio (
    CredoContextus* c)
{
                    Piscina* piscina = _piscina();
       GenitorScaenaPlagula  p;
    GenitorScaenaDescriptio* d = &p.descriptio;

    (vacuum)c;
    /* minima: valores ordinarii */
    CREDO_VERUM (_legere(piscina, "<mundus titulus=\"a\"/>", &p));
    CREDO_VERUM (strcmp(p.titulus, "a") == ZEPHYRUM);
    CREDO_VERUM (d->latus == 64.0f);
    CREDO_VERUM (d->tumuli == 1.6f);
    CREDO_AEQUALIS_S32 ((s32)d->semen, I);
    CREDO_VERUM (d->tempus_anni == (f32)GENITOR_AESTAS);
    CREDO_VERUM (d->nix == 0.0f);
    CREDO_VERUM (d->vacuum_z == 7.0f && d->vacuum_radius == 4.0f);
    CREDO_AEQUALIS_S32 ((s32)d->regularum, ZEPHYRUM);
    CREDO_AEQUALIS_S32 ((s32)p.causa[ZEPHYRUM], ZEPHYRUM);
    /* plena */
    CREDO_VERUM (_legere(piscina,
        "<mundus titulus=\"silva\" latus=\"96\" tumuli=\"0\""
        " semen=\"5\" tempus=\"3\" nix=\"0.5\">\n"
        "  <vacuum x=\"2\" z=\"-3\" radius=\"6\"/>\n"
        "  <res genitor=\"betula\" x=\"4\" z=\"5\" obstaculum=\"1\">\n"
        "    <par titulus=\"altitudo\" valor=\"12\"/>\n"
        "  </res>\n"
        "  <sparsio genitor=\"betula\" numerus=\"30\" formae=\"9\""
        " x=\"1\" z=\"-14\" radius=\"17\" spatium=\"4.5\" semen=\"7\""
        " forma=\"3\">\n"
        "    <par titulus=\"crassitudo\" valor=\"0.3\""
        " dispersio=\"0.05\"/>\n"
        "  </sparsio>\n"
        "</mundus>\n", &p));
    CREDO_VERUM (strcmp(p.titulus, "silva") == ZEPHYRUM);
    CREDO_VERUM (d->latus == 96.0f && d->tumuli == 0.0f);
    CREDO_AEQUALIS_S32 ((s32)d->semen, V);
    CREDO_VERUM (d->tempus_anni == (f32)GENITOR_HIEMS);
    CREDO_VERUM (d->nix == 0.5f);
    CREDO_VERUM (d->vacuum_x == 2.0f && d->vacuum_z == -3.0f
        && d->vacuum_radius == 6.0f);
    CREDO_AEQUALIS_S32 ((s32)d->regularum, II);
    /* res una */
    CREDO_VERUM (d->regulae[ZEPHYRUM].genitor == genitor_betula());
    CREDO_AEQUALIS_S32 ((s32)d->regulae[ZEPHYRUM].numerus, I);
    CREDO_VERUM (d->regulae[ZEPHYRUM].radius == 0.0f);
    CREDO_VERUM (d->regulae[ZEPHYRUM].centrum_x == 4.0f
        && d->regulae[ZEPHYRUM].centrum_z == 5.0f);
    CREDO_VERUM (d->regulae[ZEPHYRUM].obstaculum == 1.0f);
    CREDO_VERUM (d->regulae[ZEPHYRUM].petitio.valores[ZEPHYRUM]
        == 12.0f);
    CREDO_VERUM (p.fixa[ZEPHYRUM][ZEPHYRUM]);
    CREDO_FALSUM (p.fixa[ZEPHYRUM][II]);
    /* 'forma' absens: index regulae */
    CREDO_AEQUALIS_S32 ((s32)p.formae_semen[ZEPHYRUM], ZEPHYRUM);
    /* sparsio */
    CREDO_AEQUALIS_S32 ((s32)d->regulae[I].numerus, XXX);
    CREDO_AEQUALIS_S32 ((s32)d->regulae[I].formae, IX);
    CREDO_VERUM (d->regulae[I].centrum_x == 1.0f
        && d->regulae[I].centrum_z == -14.0f);
    CREDO_VERUM (d->regulae[I].radius == 17.0f
        && d->regulae[I].spatium == 4.5f);
    CREDO_AEQUALIS_S32 ((s32)d->regulae[I].semen, VII);
    CREDO_VERUM (d->regulae[I].obstaculum == 0.35f);
    CREDO_AEQUALIS_S32 ((s32)p.formae_semen[I], III);
    CREDO_VERUM (d->regulae[I].petitio.valores[II] == 0.3f);
    CREDO_VERUM (d->regulae[I].dispersiones[II] == 0.05f);
    CREDO_VERUM (p.fixa[I][II]);
    CREDO_FALSUM (p.fixa[I][ZEPHYRUM]);
    /* forma absens in regula secunda: index eius */
    {
        GenitorScaenaPlagula duae;

        CREDO_VERUM (_legere(piscina,
            "<mundus titulus=\"a\"><res genitor=\"betula\"/>"
            "<res genitor=\"betula\"/></mundus>", &duae));
        CREDO_AEQUALIS_S32 ((s32)duae.formae_semen[I], I);
        CREDO_AEQUALIS_S32 (
            (s32)duae.descriptio.regulae[I].petitio.semen, I);
    }
    /* parametra non fixa: initialia */
    CREDO_VERUM (d->regulae[I].petitio.valores[ZEPHYRUM] == 9.5f);
    /* scaena ex ea strui potest */
    {
        GenitorScaena* s = genitor_scaena_struere(d, piscina);

        CREDO_NON_NIHIL (s);
        CREDO_VERUM (s && genitor_scaena_res(s) > X);
    }
    piscina_destruere(piscina);
}

interior vacuum
_sectio_recusationes (
    CredoContextus* c)
{
                 Piscina* piscina = _piscina();
    GenitorScaenaPlagula  p;

    (vacuum)c;
    CREDO_FALSUM (genitor_scaena_plagula_legere(&index_domus,
        chorda_ex_literis("x",
        piscina), piscina, NIHIL, NIHIL, NIHIL));
    CREDO_FALSUM (genitor_scaena_plagula_legere(&index_domus,
        chorda_ex_literis(
        "<mundus titulus=\"a\"/>", piscina), NIHIL, NIHIL, NIHIL, &p));
    CREDO_VERUM (_recusata(piscina, "<mundus titulus=\"a\"", "STML"));
    CREDO_VERUM (_recusata(piscina, "<locus titulus=\"a\"/>",
        "<mundus>"));
    CREDO_VERUM (_recusata(piscina, "<mundus/>", "'titulus'"));
    CREDO_VERUM (_recusata(piscina,
        "<mundus titulus=\"a\" color=\"3\"/>", "'color'"));
    CREDO_VERUM (_recusata(piscina,
        "<mundus titulus=\"a\" latus=\"4\"/>", "'latus'"));
    CREDO_VERUM (_recusata(piscina,
        "<mundus titulus=\"a\" latus=\"magnus\"/>", "'latus'"));
    CREDO_VERUM (_recusata(piscina,
        "<mundus titulus=\"a\" tempus=\"4\"/>", "'tempus'"));
    CREDO_VERUM (_recusata(piscina,
        "<mundus titulus=\"a\" nix=\"1.5\"/>", "'nix'"));
    CREDO_VERUM (_recusata(piscina,
        "<mundus titulus=\"a\"><arbor/></mundus>", "<arbor>"));
    CREDO_VERUM (_recusata(piscina,
        "<mundus titulus=\"a\">\n<vacuum/>\n<vacuum/></mundus>",
        "line 3"));
    CREDO_VERUM (_recusata(piscina,
        "<mundus titulus=\"a\"><res x=\"1\"/></mundus>",
        "'genitor'"));
    CREDO_VERUM (_recusata(piscina,
        "<mundus titulus=\"a\"><res genitor=\"quercus\"/></mundus>",
        "'quercus'"));
    CREDO_VERUM (_recusata(piscina,
        "<mundus titulus=\"a\"><res genitor=\"betula\""
        " radius=\"3\"/></mundus>", "'radius'"));
    CREDO_VERUM (_recusata(piscina,
        "<mundus titulus=\"a\"><sparsio genitor=\"betula\""
        " numerus=\"0\"/></mundus>", "'numerus'"));
    CREDO_VERUM (_recusata(piscina,
        "<mundus titulus=\"a\"><sparsio genitor=\"betula\""
        " formae=\"17\"/></mundus>", "'formae'"));
    CREDO_VERUM (_recusata(piscina,
        "<mundus titulus=\"a\"><res genitor=\"betula\"><par"
        " titulus=\"folia\" valor=\"1\"/></res></mundus>", "'folia'"));
    CREDO_VERUM (_recusata(piscina,
        "<mundus titulus=\"a\"><res genitor=\"betula\"><par"
        " valor=\"1\"/></res></mundus>", "'titulus'"));
    CREDO_VERUM (_recusata(piscina,
        "<mundus titulus=\"a\"><res genitor=\"betula\"><par"
        " titulus=\"altitudo\" valor=\"99\"/></res></mundus>",
        "'valor'"));
    CREDO_VERUM (_recusata(piscina,
        "<mundus titulus=\"a\"><res genitor=\"betula\"><par"
        " titulus=\"altitudo\" dispersio=\"1\"/></res></mundus>",
        "spread"));
    CREDO_VERUM (_recusata(piscina,
        "<mundus titulus=\"a\"><sparsio genitor=\"betula\"><par"
        " titulus=\"altitudo\" dispersio=\"9\"/></sparsio></mundus>",
        "'dispersio'"));
    CREDO_VERUM (_recusata(piscina,
        "<mundus titulus=\"a\"><res genitor=\"betula\">"
        "<res genitor=\"betula\"/></res></mundus>", "<par>"));
    /* regulae novem: una nimis */
    CREDO_VERUM (_recusata(piscina,
        "<mundus titulus=\"a\">"
        "<res genitor=\"betula\"/><res genitor=\"betula\"/>"
        "<res genitor=\"betula\"/><res genitor=\"betula\"/>"
        "<res genitor=\"betula\"/><res genitor=\"betula\"/>"
        "<res genitor=\"betula\"/><res genitor=\"betula\"/>"
        "<res genitor=\"betula\"/></mundus>", "too many"));
    piscina_destruere(piscina);
}

interior vacuum
_sectio_applicatio (
    CredoContextus* c)
{
           constans Genitor* g        = genitor_betula();
                    Piscina* piscina  = _piscina();
       GenitorScaenaPlagula  p;
    GenitorScaenaDescriptio  d;
             GenitorPetitio  petitio;
                        f32  dispersiones[GENITOR_PARAMETRA_MAXIMA];

    (vacuum)c;
    memset(dispersiones, ZEPHYRUM, magnitudo(dispersiones));
    CREDO_VERUM (_legere(piscina,
        "<mundus titulus=\"a\" tempus=\"0\">"
        "<res genitor=\"betula\" forma=\"10\">"
        "<par titulus=\"altitudo\" valor=\"12\"/></res>"
        "<sparsio genitor=\"betula\" forma=\"20\">"
        "<par titulus=\"crassitudo\" valor=\"0.3\""
        " dispersio=\"0.05\"/></sparsio>"
        "</mundus>", &p));
    genitor_petitio_ordinaria(g, &petitio);
    petitio.valores[ZEPHYRUM]  = 7.0f;
    petitio.valores[I]         = 2.0f;
    petitio.valores[II]        = 0.4f;
    petitio.semen              = C;
    petitio.tempus_anni        = (f32)GENITOR_AUTUMNUS;
    dispersiones[ZEPHYRUM]     = 3.0f;
    dispersiones[II]           = 0.1f;
    /* sine petitione: plagula ipsa */
    genitor_scaena_plagula_applicare(&p, g, NIHIL, NIHIL, &d);
    CREDO_VERUM (d.tempus_anni == (f32)GENITOR_VER);
    CREDO_VERUM (d.regulae[I].petitio.valores[ZEPHYRUM] == 9.5f);
    CREDO_AEQUALIS_S32 ((s32)d.regulae[I].petitio.semen, XX);
    genitor_scaena_plagula_applicare(&p, g, &petitio, dispersiones,
        &d);
    CREDO_VERUM (d.tempus_anni == (f32)GENITOR_AUTUMNUS);
    /* res: fixum manet, cetera ex tabella; dispersio nulla */
    CREDO_VERUM (d.regulae[ZEPHYRUM].petitio.valores[ZEPHYRUM]
        == 12.0f);
    CREDO_VERUM (d.regulae[ZEPHYRUM].petitio.valores[I] == 2.0f);
    CREDO_VERUM (d.regulae[ZEPHYRUM].petitio.valores[II] == 0.4f);
    CREDO_VERUM (d.regulae[ZEPHYRUM].dispersiones[ZEPHYRUM] == 0.0f);
    CREDO_VERUM (d.regulae[ZEPHYRUM].dispersiones[II] == 0.0f);
    CREDO_AEQUALIS_S32 ((s32)d.regulae[ZEPHYRUM].petitio.semen, CX);
    /* sparsio: fixum cum dispersione sua manet, cetera ex tabella */
    CREDO_VERUM (d.regulae[I].petitio.valores[ZEPHYRUM] == 7.0f);
    CREDO_VERUM (d.regulae[I].dispersiones[ZEPHYRUM] == 3.0f);
    CREDO_VERUM (d.regulae[I].petitio.valores[II] == 0.3f);
    CREDO_VERUM (d.regulae[I].dispersiones[II] == 0.05f);
    CREDO_AEQUALIS_S32 ((s32)d.regulae[I].petitio.semen, CXX);
    /* plagula ipsa non mutatur */
    CREDO_VERUM (p.descriptio.regulae[I].petitio.valores[ZEPHYRUM]
        == 9.5f);
    /* sine dispersionibus datis: plagulae */
    genitor_scaena_plagula_applicare(&p, g, &petitio, NIHIL, &d);
    CREDO_VERUM (d.regulae[I].dispersiones[ZEPHYRUM] == 0.0f);
    CREDO_VERUM (d.regulae[I].dispersiones[II] == 0.05f);
    genitor_scaena_plagula_applicare(NIHIL, g, &petitio, NIHIL, &d);
    genitor_scaena_plagula_applicare(&p, g, &petitio, NIHIL, NIHIL);
    piscina_destruere(piscina);
}

/* plagulae in repositorio leguntur et struuntur */
interior vacuum
_sectio_electum (
    CredoContextus* c)
{
                    Piscina* piscina  = _piscina();
           constans Genitor* g        = genitor_betula();
       GenitorScaenaPlagula  p;
    GenitorScaenaDescriptio  d;
             GenitorPetitio  petitio;
                        f32  dispersiones[GENITOR_PARAMETRA_MAXIMA];
                        s32  alt = genitor_parametrum_invenire(g,
                            "altitudo");
                        s32 crassa = genitor_parametrum_invenire(g,
                            "crassitudo");
                        i32 q;

    (vacuum)c;
    CREDO_VERUM (_legere(piscina,
        "<mundus titulus=\"e\">\n"
        "  <res genitor=\"betula\" electum=\"alta\"/>\n"
        "  <sparsio genitor=\"betula\" electum=\"alta\" forma=\"3\">\n"
        "    <par titulus=\"altitudo\" valor=\"10\"/>\n"
        "  </sparsio>\n"
        "  <res genitor=\"betula\"/>\n"
        "</mundus>\n", &p));
    CREDO_AEQUALIS_S32 ((s32)p.descriptio.regularum, III);
    /* res: res ipsa electi - valores, semen, dispersio nulla */
    CREDO_VERUM (p.descriptio.regulae[ZEPHYRUM].petitio.valores[alt]
        == 16.0f);
    CREDO_VERUM (p.descriptio.regulae[ZEPHYRUM].petitio.valores[crassa]
        == 0.3f);
    CREDO_VERUM (p.descriptio.regulae[ZEPHYRUM].dispersiones[alt]
        == 0.0f);
    CREDO_AEQUALIS_S32 (
        (s32)p.descriptio.regulae[ZEPHYRUM].petitio.semen, XL);
    CREDO_VERUM (p.semen_fixum[ZEPHYRUM]);
    per (q = ZEPHYRUM; q < genitor_parametra_numerus(g); q++)
    {
        CREDO_VERUM (p.fixa[ZEPHYRUM][q]);
    }
    /* sparsio: <par> post electum superscribit (et dispersionem
     * eius parametri); cetera electi manent; forma semini additur */
    CREDO_VERUM (p.descriptio.regulae[I].petitio.valores[alt] == 10.0f);
    CREDO_VERUM (p.descriptio.regulae[I].dispersiones[alt] == 0.0f);
    CREDO_VERUM (p.descriptio.regulae[I].petitio.valores[crassa]
        == 0.3f);
    CREDO_AEQUALIS_S32 ((s32)p.descriptio.regulae[I].petitio.semen,
        XLIII);
    CREDO_VERUM (p.semen_fixum[I]);
    CREDO_FALSUM (p.semen_fixum[II]);
    CREDO_FALSUM (p.fixa[II][alt]);
    /* sparsio sine <par>: dispersio electi */
    {
        GenitorScaenaPlagula s;

        CREDO_VERUM (_legere(piscina,
            "<mundus titulus=\"e\">"
            "<sparsio genitor=\"betula\" electum=\"alta\"/>"
            "</mundus>", &s));
        CREDO_VERUM (s.descriptio.regulae[ZEPHYRUM].dispersiones[alt]
            == 2.0f);
        CREDO_AEQUALIS_S32 (
            (s32)s.descriptio.regulae[ZEPHYRUM].petitio.semen, XL);
    }
    /* tabella regulas electi non mutat (nec semen); regulam liberam
     * mutat */
    genitor_petitio_ordinaria(g, &petitio);
    memset(dispersiones, ZEPHYRUM, magnitudo(dispersiones));
    petitio.valores[alt]     = 7.0f;
    petitio.valores[crassa]  = 0.5f;
    petitio.semen            = C;
    dispersiones[crassa]     = 0.1f;
    genitor_scaena_plagula_applicare(&p, g, &petitio, dispersiones, &d);
    CREDO_VERUM (d.regulae[ZEPHYRUM].petitio.valores[alt] == 16.0f);
    CREDO_VERUM (d.regulae[ZEPHYRUM].petitio.valores[crassa] == 0.3f);
    CREDO_AEQUALIS_S32 ((s32)d.regulae[ZEPHYRUM].petitio.semen, XL);
    CREDO_VERUM (d.regulae[I].petitio.valores[alt] == 10.0f);
    CREDO_VERUM (d.regulae[I].dispersiones[crassa] == 0.0f);
    CREDO_AEQUALIS_S32 ((s32)d.regulae[I].petitio.semen, XLIII);
    CREDO_VERUM (d.regulae[II].petitio.valores[alt] == 7.0f);
    CREDO_AEQUALIS_S32 ((s32)d.regulae[II].petitio.semen, CII);
    /* recusationes */
    CREDO_VERUM (_recusata(piscina,
        "<mundus titulus=\"e\">"
        "<res genitor=\"betula\" electum=\"nulla\"/></mundus>",
        "unknown or unreadable favourite 'nulla'"));
    CREDO_FALSUM (genitor_scaena_plagula_legere(&index_domus,
        chorda_ex_literis(
        "<mundus titulus=\"e\">"
        "<res genitor=\"betula\" electum=\"alta\"/></mundus>",
        piscina), piscina, NIHIL, NIHIL, &p));
    CREDO_VERUM (strstr(p.causa, "none can be looked up") != NIHIL);
    /* ctx ad quaesitorem pervenit (fictus cum ctx nihil novit) */
    CREDO_FALSUM (genitor_scaena_plagula_legere(&index_domus,
        chorda_ex_literis(
        "<mundus titulus=\"e\">"
        "<res genitor=\"betula\" electum=\"alta\"/></mundus>",
        piscina), piscina, _electum_fictum, (vacuum*)&p, &p));
    /* sine electo quaesitor NIHIL licet */
    CREDO_VERUM (genitor_scaena_plagula_legere(&index_domus,
        chorda_ex_literis(
        "<mundus titulus=\"e\"><res genitor=\"betula\"/></mundus>",
        piscina), piscina, NIHIL, NIHIL, &p));
    piscina_destruere(piscina);
}

interior vacuum
_sectio_repositorium (
    CredoContextus* c)
{
    hic_manens constans character* constans VIAE[] = {
        "genitores/betula/mundi/lucus.stml",
        "genitores/betula/mundi/silva_hiemalis.stml",
        "genitores/betula/mundi/ordo.stml",
        "genitores/lapis/mundi/rupes.stml",
        "genitores/granitum/mundi/specimina.stml",
        "genitores/saxum/mundi/saxa.stml",
        "genitores/saxum/mundi/ager.stml",
        "genitores/scopulus/mundi/scopuli.stml",
        "genitores/scopulus/mundi/rupes.stml",
        "genitores/cautes/mundi/cautes.stml",
        "genitores/cautes/mundi/conway.stml",
        "genitores/granitum/mundi/hiems.stml",
        "genitores/schistus/mundi/schistus.stml",
        "genitores/schistus/mundi/inclinationes.stml",
        NIHIL
    };
    hic_manens constans i32 RES_MINIMAE[]  = { VI, VI, VI, III, III,
        VIII,
                                                X, III, I, III, II,
                                                    XL, I, IV };
                    Piscina* piscina        = _piscina();
                        i32  k;

    (vacuum)c;
    per (k = ZEPHYRUM; VIAE[k]; k++)
    {
        GenitorScaenaPlagula p;
                      chorda textus = filum_legere_totum(VIAE[k],
                          piscina);
               GenitorScaena* s;

        CREDO_VERUM (textus.mensura > ZEPHYRUM);
        CREDO_VERUM (genitor_scaena_plagula_legere(&index_domus,
            textus, piscina,
            genitor_electa_quaerere, NIHIL, &p));
        CREDO_AEQUALIS_S32 ((s32)p.causa[ZEPHYRUM], ZEPHYRUM);
        CREDO_VERUM (p.titulus[ZEPHYRUM] != '\0');
        s = genitor_scaena_struere(&p.descriptio, piscina);
        CREDO_NON_NIHIL (s);
        CREDO_VERUM (s && genitor_scaena_res(s) >= RES_MINIMAE[k]);
        /* mundus quisque seorsum: memoria prioris redditur */
        piscina_vacare(piscina);
    }
    piscina_destruere(piscina);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "lectio", _sectio_lectio, _genitores_parare, NIHIL,
      NIHIL, NIHIL },
    { "recusationes", _sectio_recusationes, _genitores_parare, NIHIL,
      NIHIL, NIHIL },
    { "applicatio", _sectio_applicatio, _genitores_parare, NIHIL,
      NIHIL, NIHIL },
    { "electum", _sectio_electum, _genitores_parare, NIHIL,
      NIHIL, NIHIL },
    { "repositorium", _sectio_repositorium, _genitores_parare, NIHIL,
      NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("genitor_scaena_plagula", SECTIONES);
}
