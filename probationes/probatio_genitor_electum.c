/* probatio_genitor_electum.c - electa genitorum: plagula scripta et
 * relecta, valores ordinarii, recusationes, et repositorium in disco
 * (claves, enumeratio, servatio sine superscriptione). */

#include "latina.h"
#include "credo.h"
#include "piscina.h"
#include "chorda.h"
#include "filum.h"
#include "genitor.h"
#include "genitor_betula.h"
#include "genitor_granitum.h"
#include "genitor_saxum.h"
#include "granitum.h"
#include "genitores.h"
#include "genitores_ordinarii.h"
#include "genitor_electum.h"
#include "genitor_electa.h"
#include <stdio.h>
#include <string.h>

/* radix repositorii probationis: sub area sectionis (credo_area), non
 * in build/ arboris - fabrica scripturam extra aream membri recusat
 * ('scripsit extra vestigium'). Receptacula sectionis propria sunt
 * (credo statum inter sectiones manentem recusat). */
#define VIA_PROBATIONIS_MAXIMA  (MXXIV + CXXVIII)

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

interior vacuum
_radicem_parare (
    CredoContextus* c,
         character* radix)
{
    constans character* area = credo_area(c);

    sprintf(radix, "%s/electa_probationis",
        area != NIHIL ? area : "build");
}

/* via sub radice in receptaculo vocantis */
interior constans character*
_sub_radice (
             character* via,
    constans character* radix,
    constans character* suffixum)
{
    sprintf(via, "%s%s", radix, suffixum);
    redde via;
}

interior Piscina*
_piscina (vacuum)
{
    redde piscina_generare_dynamicum("probatio_genitor_electum",
        (memoriae_index)XVI * MXXIV * MXXIV);
}

interior b32
_legere (
               Piscina* piscina,
    constans character* textus,
        GenitorElectum* e,
             character* causa)
{
    redde genitor_electum_legere(&index_domus,
        chorda_ex_literis(textus, piscina),
        piscina, e, causa);
}

/* recusatum, et causa verbum datum continet */
interior b32
_recusatum (
               Piscina* piscina,
    constans character* textus,
    constans character* verbum)
{
    GenitorElectum e;
         character causa[GENITOR_LECTIO_CAUSA];

    redde !_legere(piscina, textus, &e, causa)
        && strstr(causa, verbum) != NIHIL;
}

interior vacuum
_sectio_plagula (
    CredoContextus* c)
{
             Piscina* piscina  = _piscina();
    constans Genitor* g        = genitor_betula();
      GenitorPetitio  petitio;
      GenitorElectum  e;
      GenitorElectum  r;
                 f32  dispersiones[GENITOR_PARAMETRA_MAXIMA];
           character  textus[VIII * MXXIV];
           character  causa[GENITOR_LECTIO_CAUSA];
                 s32  alt = genitor_parametrum_invenire(g, "altitudo");
                 s32  crassa = genitor_parametrum_invenire(g,
                     "crassitudo");
                 i32 n;

    (vacuum)c;
    CREDO_NON_NIHIL (g);
    CREDO_VERUM (alt >= ZEPHYRUM && crassa >= ZEPHYRUM);
    /* minima: valores ordinarii, semen 0, dispersiones nullae */
    CREDO_VERUM (_legere(piscina,
        "<electum titulus=\"a\" genitor=\"betula\"/>", &e, causa));
    CREDO_AEQUALIS_S32 ((s32)causa[ZEPHYRUM], ZEPHYRUM);
    CREDO_VERUM (strcmp(e.titulus, "a") == ZEPHYRUM);
    CREDO_VERUM (e.genitor == g);
    CREDO_AEQUALIS_S32 ((s32)e.petitio.semen, ZEPHYRUM);
    CREDO_VERUM (e.petitio.valores[alt] == genitor_parametrum(g,
        (i32)alt)->initialis);
    CREDO_VERUM (e.petitio.tempus_anni == (f32)GENITOR_AESTAS);
    CREDO_VERUM (e.dispersiones[alt] == 0.0f);
    /* plena */
    CREDO_VERUM (_legere(piscina,
        "<electum titulus=\"tall\" genitor=\"betula\" semen=\"12\">\n"
        "  <par titulus=\"altitudo\" valor=\"16\" dispersio=\"2\"/>\n"
        "  <par titulus=\"crassitudo\" valor=\"0.3\"/>\n"
        "</electum>\n", &e, causa));
    CREDO_AEQUALIS_S32 ((s32)e.petitio.semen, XII);
    CREDO_VERUM (e.petitio.valores[alt] == 16.0f);
    CREDO_VERUM (e.dispersiones[alt] == 2.0f);
    CREDO_VERUM (e.petitio.valores[crassa] == 0.3f);
    CREDO_VERUM (e.dispersiones[crassa] == 0.0f);
    /* valor et dispersio IN FINE ipso leguntur (finis 0.35 ut f32
     * minor est quam "0.35" ut f64) */
    {
        character plagula[CD];

        sprintf(plagula, "<electum titulus=\"f\" genitor=\"betula\">"
            "<par titulus=\"crassitudo\" valor=\"%.6g\""
            " dispersio=\"%.6g\"/></electum>",
            (duplex)genitor_parametrum(g, (i32)crassa)->maximum,
            (duplex)((genitor_parametrum(g, (i32)crassa)->maximum
                - genitor_parametrum(g, (i32)crassa)->minimum) * 0.5f));
        CREDO_VERUM (_legere(piscina, plagula, &e, causa));
        CREDO_VERUM (e.petitio.valores[crassa]
            == genitor_parametrum(g, (i32)crassa)->maximum);
    }
    /* componere: valores coguntur, dispersio ad dimidium spatii,
     * titulus purgatur */
    genitor_petitio_ordinaria(g, &petitio);
    memset(dispersiones, ZEPHYRUM, magnitudo(dispersiones));
    petitio.valores[alt]     = 14.0f;
    petitio.valores[crassa]  = 1000.0f;
    petitio.semen            = XLII;
    petitio.tempus_anni      = (f32)GENITOR_HIEMS;
    dispersiones[alt]        = 1.5f;
    dispersiones[crassa]     = 1000.0f;
    CREDO_VERUM (genitor_electum_componere(&e, "my \"best\" <one>", g,
        &petitio, dispersiones));
    CREDO_VERUM (strcmp(e.titulus, "my  best   one ") == ZEPHYRUM);
    CREDO_VERUM (e.petitio.valores[alt] == 14.0f);
    CREDO_VERUM (e.petitio.valores[crassa]
        == genitor_parametrum(g, (i32)crassa)->maximum);
    CREDO_VERUM (e.dispersiones[crassa] == (genitor_parametrum(g,
        (i32)crassa)->maximum
        - genitor_parametrum(g, (i32)crassa)->minimum) * 0.5f);
    CREDO_AEQUALIS_S32 ((s32)e.petitio.semen, XLII);
    /* tempus anni electum non tenet */
    CREDO_VERUM (e.petitio.tempus_anni == (f32)GENITOR_AESTAS);
    CREDO_FALSUM (genitor_electum_componere(&e, "x", NIHIL, &petitio,
        NIHIL));
    CREDO_FALSUM (genitor_electum_componere(&e, "x", g, NIHIL, NIHIL));
    /* sine dispersionibus datis: nullae */
    CREDO_VERUM (genitor_electum_componere(&e, "x", g, &petitio,
        NIHIL));
    CREDO_VERUM (e.dispersiones[alt] == 0.0f);
    /* scriptum et relectum idem est */
    CREDO_VERUM (genitor_electum_componere(&e, "round trip", g,
        &petitio, dispersiones));
    n = genitor_electum_scribere(&e, textus, VIII * MXXIV);
    CREDO_VERUM (n > ZEPHYRUM && (i32)strlen(textus) == n);
    CREDO_VERUM (_legere(piscina, textus, &r, causa));
    CREDO_VERUM (strcmp(r.titulus, "round trip") == ZEPHYRUM);
    CREDO_VERUM (r.genitor == g);
    CREDO_AEQUALIS_S32 ((s32)r.petitio.semen, XLII);
    CREDO_VERUM (r.petitio.valores[alt] == e.petitio.valores[alt]);
    CREDO_VERUM (r.petitio.valores[crassa]
        == e.petitio.valores[crassa]);
    CREDO_VERUM (r.dispersiones[alt] == e.dispersiones[alt]);
    CREDO_VERUM (r.dispersiones[crassa] == e.dispersiones[crassa]);
    /* valor quem sex figurae non reddunt (tertia pars) figuris
     * novem scribitur et idem relegitur */
    {
        f32 tertia = (f32)(1.0 / 3.0);

        e.petitio.valores[crassa] = tertia;
        (vacuum)genitor_electum_scribere(&e, textus, VIII * MXXIV);
        CREDO_VERUM (_legere(piscina, textus, &r, causa));
        CREDO_VERUM (r.petitio.valores[crassa] == tertia);
    }
    /* dispersio nulla non scribitur */
    CREDO_VERUM (genitor_electum_componere(&e, "exact", g, &petitio,
        NIHIL));
    CREDO_VERUM (genitor_electum_scribere(&e, textus, VIII * MXXIV)
        > ZEPHYRUM);
    CREDO_VERUM (strstr(textus, "dispersio") == NIHIL);
    /* capacitas parva, argumenta NIHIL */
    CREDO_AEQUALIS_S32 ((s32)genitor_electum_scribere(&e, textus, C),
        ZEPHYRUM);
    CREDO_AEQUALIS_S32 ((s32)genitor_electum_scribere(NIHIL, textus,
        VIII * MXXIV), ZEPHYRUM);
    CREDO_AEQUALIS_S32 ((s32)genitor_electum_scribere(&e, NIHIL,
        VIII * MXXIV), ZEPHYRUM);
    piscina_destruere(piscina);
}

interior vacuum
_sectio_recusationes (
    CredoContextus* c)
{
           Piscina* piscina = _piscina();
    GenitorElectum  e;
         character  causa[GENITOR_LECTIO_CAUSA];

    (vacuum)c;
    CREDO_FALSUM (genitor_electum_legere(&index_domus,
        chorda_ex_literis("x",
        piscina), NIHIL, &e, causa));
    CREDO_FALSUM (genitor_electum_legere(&index_domus,
        chorda_ex_literis(
        "<electum titulus=\"a\" genitor=\"betula\"/>", piscina),
        piscina, NIHIL, causa));
    /* causa NIHIL licet */
    CREDO_FALSUM (_legere(piscina, "<electum", &e, NIHIL));
    CREDO_VERUM (_recusatum(piscina, "<electum", "not valid STML"));
    CREDO_VERUM (_recusatum(piscina,
        "<mundus titulus=\"a\"/>", "must be <electum>"));
    CREDO_VERUM (_recusatum(piscina,
        "<electum genitor=\"betula\"/>", "'titulus'"));
    CREDO_VERUM (_recusatum(piscina,
        "<electum titulus=\"a\"/>", "'genitor'"));
    CREDO_VERUM (_recusatum(piscina,
        "<electum titulus=\"a\" genitor=\"quercus\"/>",
        "unknown generator 'quercus'"));
    CREDO_VERUM (_recusatum(piscina,
        "<electum titulus=\"a\" genitor=\"betula\" tempus=\"3\"/>",
        "unknown attribute 'tempus'"));
    CREDO_VERUM (_recusatum(piscina,
        "<electum titulus=\"a\" genitor=\"betula\" semen=\"-1\"/>",
        "'semen'"));
    CREDO_VERUM (_recusatum(piscina,
        "<electum titulus=\"a\" genitor=\"betula\">"
        "<par titulus=\"cornua\" valor=\"1\"/></electum>",
        "unknown parameter 'cornua'"));
    CREDO_VERUM (_recusatum(piscina,
        "<electum titulus=\"a\" genitor=\"betula\">"
        "<par titulus=\"altitudo\" valor=\"9999\"/></electum>",
        "'valor'"));
    CREDO_VERUM (_recusatum(piscina,
        "<electum titulus=\"a\" genitor=\"betula\">"
        "<par titulus=\"altitudo\" dispersio=\"9999\"/></electum>",
        "'dispersio'"));
    CREDO_VERUM (_recusatum(piscina,
        "<electum titulus=\"a\" genitor=\"betula\">"
        "<res genitor=\"betula\"/></electum>", "only <par>"));
    CREDO_VERUM (_recusatum(piscina,
        "<electum titulus=\"a\" genitor=\"betula\">\n"
        "<par titulus=\"altitudo\" gradus=\"1\"/></electum>",
        "line 2"));
    piscina_destruere(piscina);
}

interior vacuum
_sectio_repositorium (
    CredoContextus* c)
{
          constans Genitor* g = genitor_betula();
            GenitorPetitio  petitio;
            GenitorElectum  e;
            GenitorElectum  r;
    GenitorElectaIntroitus  index[VIII];
                 character  clavis[GENITOR_ELECTA_CLAVIS];
                 character  causa[GENITOR_LECTIO_CAUSA];
                 character  radix[MXXIV];
                 character  via[VIA_PROBATIONIS_MAXIMA];
                       s32  alt = genitor_parametrum_invenire(g,
                           "altitudo");

    _radicem_parare(c, radix);
    (vacuum)filum_arborem_delere(radix);
    /* claves */
    CREDO_VERUM (genitor_electa_clavis_licita("electum_001"));
    CREDO_VERUM (genitor_electa_clavis_licita("alta-pallida"));
    CREDO_FALSUM (genitor_electa_clavis_licita(NIHIL));
    CREDO_FALSUM (genitor_electa_clavis_licita(""));
    CREDO_FALSUM (genitor_electa_clavis_licita("../secretum"));
    CREDO_FALSUM (genitor_electa_clavis_licita("a/b"));
    CREDO_FALSUM (genitor_electa_clavis_licita("Alta"));
    CREDO_FALSUM (genitor_electa_clavis_licita("a b"));
    CREDO_FALSUM (genitor_electa_clavis_licita(
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"));
    /* repositorium absens: nulla, et lectio causam dat */
    CREDO_AEQUALIS_S32 ((s32)genitor_electa_enumerare(&index_domus,
        radix,
        g, index, VIII), ZEPHYRUM);
    CREDO_FALSUM (genitor_electa_legere(&index_domus, radix, g,
        "electum_001", &r, causa));
    CREDO_VERUM (strstr(causa, "no such favourite") != NIHIL);
    CREDO_FALSUM (genitor_electa_legere(&index_domus, radix, g,
        "../x", &r, causa));
    CREDO_VERUM (strstr(causa, "not allowed") != NIHIL);
    /* servare: directoria creantur, clavis prima, titulus datus */
    genitor_petitio_ordinaria(g, &petitio);
    petitio.valores[alt]  = 14.0f;
    petitio.semen         = VII;
    CREDO_VERUM (genitor_electum_componere(&e, "", g, &petitio, NIHIL));
    CREDO_VERUM (genitor_electa_servare(radix, &e, clavis));
    CREDO_VERUM (strcmp(clavis, "electum_001") == ZEPHYRUM);
    CREDO_VERUM (strcmp(e.titulus, "favourite 1") == ZEPHYRUM);
    CREDO_VERUM (filum_existit(_sub_radice(via, radix,
        "/betula/electa/electum_001.stml")));
    /* alterum: clavis proxima, prius non superscriptum */
    petitio.valores[alt] = 9.0f;
    CREDO_VERUM (genitor_electum_componere(&e, "short", g, &petitio,
        NIHIL));
    CREDO_VERUM (genitor_electa_servare(radix, &e, clavis));
    CREDO_VERUM (strcmp(clavis, "electum_002") == ZEPHYRUM);
    CREDO_VERUM (strcmp(e.titulus, "short") == ZEPHYRUM);
    CREDO_VERUM (genitor_electa_legere(&index_domus, radix, g,
        "electum_001", &r, causa));
    CREDO_VERUM (r.petitio.valores[alt] == 14.0f);
    CREDO_AEQUALIS_S32 ((s32)r.petitio.semen, VII);
    CREDO_VERUM (genitor_electa_legere(&index_domus, radix, g,
        "electum_002", &r, NIHIL));
    CREDO_VERUM (r.petitio.valores[alt] == 9.0f);
    /* clavis exitus NIHIL licet; lacuna impletur */
    CREDO_VERUM (filum_delere(_sub_radice(via, radix,
        "/betula/electa/electum_001.stml")));
    CREDO_VERUM (genitor_electum_componere(&e, "", g, &petitio, NIHIL));
    CREDO_VERUM (genitor_electa_servare(radix, &e, NIHIL));
    CREDO_VERUM (strcmp(e.titulus, "favourite 1") == ZEPHYRUM);
    /* fila manu scripta: nomen proprium, plagula fracta, nomen
     * illicitum, filum alius generis */
    CREDO_VERUM (filum_scribere_literis(_sub_radice(via, radix,
        "/betula/electa/alta.stml"),
        "<electum titulus=\"tall one\" genitor=\"betula\"/>"));
    CREDO_VERUM (filum_scribere_literis(_sub_radice(via, radix,
        "/betula/electa/fracta.stml"), "<electum"));
    CREDO_VERUM (filum_scribere_literis(_sub_radice(via, radix,
        "/betula/electa/Mala Clavis.stml"),
        "<electum titulus=\"x\" genitor=\"betula\"/>"));
    CREDO_VERUM (filum_scribere_literis(_sub_radice(via, radix,
        "/betula/electa/nota.txt"), "x"));
    CREDO_AEQUALIS_S32 ((s32)genitor_electa_enumerare(&index_domus,
        radix,
        g, index, VIII), IV);
    CREDO_VERUM (strcmp(index[ZEPHYRUM].clavis, "alta") == ZEPHYRUM);
    CREDO_VERUM (strcmp(index[ZEPHYRUM].titulus, "tall one")
        == ZEPHYRUM);
    CREDO_VERUM (index[ZEPHYRUM].valet);
    CREDO_VERUM (strcmp(index[I].clavis, "electum_001") == ZEPHYRUM);
    CREDO_VERUM (strcmp(index[I].titulus, "favourite 1") == ZEPHYRUM);
    CREDO_VERUM (strcmp(index[II].clavis, "electum_002") == ZEPHYRUM);
    CREDO_VERUM (strcmp(index[II].titulus, "short") == ZEPHYRUM);
    CREDO_VERUM (strcmp(index[III].clavis, "fracta") == ZEPHYRUM);
    CREDO_FALSUM (index[III].valet);
    CREDO_AEQUALIS_S32 ((s32)index[III].titulus[ZEPHYRUM], ZEPHYRUM);
    /* capacitas */
    CREDO_AEQUALIS_S32 ((s32)genitor_electa_enumerare(&index_domus,
        radix,
        g, index, II), II);
    CREDO_AEQUALIS_S32 ((s32)genitor_electa_enumerare(&index_domus,
        radix,
        NIHIL, index, VIII), ZEPHYRUM);
    CREDO_AEQUALIS_S32 ((s32)genitor_electa_enumerare(&index_domus,
        radix,
        g, NIHIL, VIII), ZEPHYRUM);
    /* quaesitor: ctx radix */
    CREDO_VERUM (genitor_electa_quaerere((vacuum*)radix,
        &index_domus, g,
        "alta", &r));
    CREDO_VERUM (strcmp(r.titulus, "tall one") == ZEPHYRUM);
    CREDO_FALSUM (genitor_electa_quaerere((vacuum*)radix,
        &index_domus, g,
        "nulla", &r));
    CREDO_FALSUM (genitor_electa_legere(&index_domus,
        radix, g, "fracta",
        &r, causa));
    CREDO_VERUM (strstr(causa, "not valid STML") != NIHIL);
    CREDO_FALSUM (genitor_electa_servare(radix, NIHIL,
        clavis));
    (vacuum)filum_arborem_delere(radix);
}

/* familia: electum copiam familiae et propria simul tenet; tria
 * granita nominata documenti (2.6) in repositorio leguntur */
interior vacuum
_sectio_granitum (
    CredoContextus* c)
{
                  constans Genitor* g        = genitor_granitum();
                           Piscina* piscina  = _piscina();
                    GenitorPetitio  petitio;
                    GenitorElectum  e;
                    GenitorElectum  r;
            GenitorElectaIntroitus  index[VIII];
                         character  textus[XVI * MXXIV];
                         character  causa[GENITOR_LECTIO_CAUSA];
                               f32  dispersiones[
                                   GENITOR_PARAMETRA_MAXIMA];
                               f32 derivata[GENITOR_DERIVATA_MAXIMA];
                               f32 color[III];
                               f32 cinereus[III];
                               i32 n;

    (vacuum)c;
    /* scriptum et relectum: parametra familiae et propria */
    genitor_petitio_ordinaria(g, &petitio);
    memset(dispersiones, ZEPHYRUM, magnitudo(dispersiones));
    petitio.valores[GRANITUM_COLOR_ORTHOCLASII]  = 3.0f;
    petitio.valores[GRANITUM_GRANUM]             = 0.46f;
    petitio.valores[GRANITUM_PARAMETRA]          = 20.0f;
    dispersiones[GRANITUM_PARAMETRA]             = 4.0f;
    petitio.semen                                = VII;
    CREDO_VERUM (genitor_electum_componere(&e, "rosea", g, &petitio,
        dispersiones));
    n = genitor_electum_scribere(&e, textus, XVI * MXXIV);
    CREDO_VERUM (n > ZEPHYRUM);
    CREDO_NON_NIHIL (strstr(textus,
        "<par titulus=\"color_orthoclasii\" valor=\"3\"/>"));
    CREDO_NON_NIHIL (strstr(textus,
        "<par titulus=\"altitudo\" valor=\"20\" dispersio=\"4\"/>"));
    CREDO_VERUM (genitor_electum_legere(&index_domus,
        chorda_ex_literis(textus,
        piscina), piscina, &r, causa));
    CREDO_VERUM (r.genitor == g);
    CREDO_VERUM (memcmp(r.petitio.valores, e.petitio.valores,
        (memoriae_index)genitor_parametra_numerus(g) * magnitudo(f32))
        == ZEPHYRUM);
    CREDO_VERUM (r.dispersiones[GRANITUM_PARAMETRA] == 4.0f);
    /* repositorium: Barre, Conway, Kinsman */
    n = genitor_electa_enumerare(&index_domus,
        GENITOR_ELECTA_RADIX, g, index,
        VIII);
    CREDO_VERUM (n >= III);
    CREDO_VERUM (genitor_electa_legere(&index_domus,
        GENITOR_ELECTA_RADIX, g,
        "barre", &r, causa));
    CREDO_NON_NIHIL (strstr(r.titulus, "Barre"));
    granitum_color_medius(r.petitio.valores, cinereus);
    /* Barre cinereum: canales prope pares */
    CREDO_VERUM (cinereus[ZEPHYRUM] - cinereus[II] < 12.0f);
    (vacuum)genitor_derivata(g, &r.petitio, derivata);
    CREDO_F32_PROXIMUS (derivata[GRANITUM_DERIVATUM_CLASSIS], 1.0f,
        0.0001f);
    CREDO_VERUM (genitor_electa_legere(&index_domus,
        GENITOR_ELECTA_RADIX, g,
        "conway", &r, causa));
    CREDO_NON_NIHIL (strstr(r.titulus, "Conway"));
    granitum_color_medius(r.petitio.valores, color);
    /* Conway roseum et grossum */
    CREDO_VERUM (color[ZEPHYRUM] - color[II] > 20.0f);
    (vacuum)genitor_derivata(g, &r.petitio, derivata);
    CREDO_F32_PROXIMUS (derivata[GRANITUM_DERIVATUM_CLASSIS], 2.0f,
        0.0001f);
    CREDO_VERUM (genitor_electa_legere(&index_domus,
        GENITOR_ELECTA_RADIX, g,
        "kinsman", &r, causa));
    CREDO_NON_NIHIL (strstr(r.titulus, "Kinsman"));
    /* Kinsman: crystalli magni */
    CREDO_F32_PROXIMUS (r.petitio.valores[GRANITUM_CRYSTALLI], 0.16f,
        0.0001f);
    CREDO_F32_PROXIMUS (r.petitio.valores[GRANITUM_CRYSTALLI_MENSURA],
        2.5f, 0.0001f);
    /* electa FAMILIAE communia: genitor frater (saxum) eadem legit -
     * parametra familiae ex electo, propria sua ordinaria */
    {
         constans Genitor* frater = genitor_saxum();
           GenitorElectum  f;
           GenitorPetitio  ordinaria;

        CREDO_NECESSE (frater != NIHIL);
        genitor_petitio_ordinaria(frater, &ordinaria);
        CREDO_AEQUALIS_I32 (genitor_electa_enumerare(&index_domus,
            GENITOR_ELECTA_RADIX, frater, index, VIII), n);
        CREDO_VERUM (genitor_electa_legere(&index_domus,
            GENITOR_ELECTA_RADIX,
            frater, "kinsman", &f, causa));
        CREDO_VERUM (f.genitor == frater);
        CREDO_NON_NIHIL (strstr(f.titulus, "Kinsman"));
        CREDO_VERUM (memcmp(f.petitio.valores, r.petitio.valores,
            (memoriae_index)GRANITUM_PARAMETRA * magnitudo(f32))
            == ZEPHYRUM);
        CREDO_AEQUALIS_I32 (f.petitio.semen, r.petitio.semen);
        /* propria molis (altitudo et cetera) in saxum NON transeunt */
        CREDO_VERUM (memcmp(&f.petitio.valores[GRANITUM_PARAMETRA],
            &ordinaria.valores[GRANITUM_PARAMETRA],
            (memoriae_index)VI * magnitudo(f32)) == ZEPHYRUM);
        CREDO_VERUM (f.dispersiones[GRANITUM_PARAMETRA] == 0.0f);
        /* electum a mole scriptum cum semine et dispersionibus:
         * sub titulo FAMILIAE servatur; saxum semen et dispersiones
         * familiae sumit, dispersionem propriam molis non */
        {
            GenitorPetitio petitio;
            GenitorElectum e;
                       f32 dispersiones[GENITOR_PARAMETRA_MAXIMA];
                 character clavis[GENITOR_ELECTA_CLAVIS];
                 character radix[MXXIV];
                 character via[VIA_PROBATIONIS_MAXIMA];

            _radicem_parare(c, radix);
            (vacuum)filum_arborem_delere(radix);
            memset(dispersiones, ZEPHYRUM, magnitudo(dispersiones));
            dispersiones[GRANITUM_GRANUM]     = 0.25f;
            dispersiones[GRANITUM_PARAMETRA]  = 2.0f;
            genitor_petitio_ordinaria(g, &petitio);
            petitio.semen = XLI;
            CREDO_VERUM (genitor_electum_componere(&e, "moles", g,
                &petitio, dispersiones));
            CREDO_VERUM (genitor_electa_servare(radix, &e,
                clavis));
            CREDO_VERUM (filum_existit(_sub_radice(via, radix,
                "/granitum/electa/electum_001.stml")));
            CREDO_VERUM (genitor_electa_legere(&index_domus, radix,
                frater, clavis, &f, causa));
            CREDO_AEQUALIS_S32 ((s32)f.petitio.semen, XLI);
            CREDO_VERUM (f.dispersiones[GRANITUM_GRANUM] == 0.25f);
            CREDO_VERUM (f.dispersiones[GRANITUM_PARAMETRA] == 0.0f);
            /* saxum ipsum ibidem servat */
            genitor_petitio_ordinaria(frater, &petitio);
            CREDO_VERUM (genitor_electum_componere(&e, "saxum", frater,
                &petitio, NIHIL));
            CREDO_VERUM (genitor_electa_servare(radix, &e,
                clavis));
            CREDO_VERUM (strcmp(clavis, "electum_002") == ZEPHYRUM);
            CREDO_VERUM (filum_existit(_sub_radice(via, radix,
                "/granitum/electa/electum_002.stml")));
            (vacuum)filum_arborem_delere(radix);
        }
        /* genitor extra familiam electa graniti non legit */
        CREDO_FALSUM (genitor_electa_legere(&index_domus,
            GENITOR_ELECTA_RADIX,
            genitor_betula(), "kinsman", &f, causa));
    }
    piscina_destruere(piscina);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "granitum", _sectio_granitum, _genitores_parare, NIHIL,
      NIHIL, NIHIL },
    { "plagula", _sectio_plagula, _genitores_parare, NIHIL,
      NIHIL, NIHIL },
    { "recusationes", _sectio_recusationes, _genitores_parare, NIHIL,
      NIHIL, NIHIL },
    { "repositorium", _sectio_repositorium, _genitores_parare, NIHIL,
      NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("genitor_electum", SECTIONES);
}
