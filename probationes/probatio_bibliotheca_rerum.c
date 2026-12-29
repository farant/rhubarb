/* probatio_bibliotheca_rerum.c - radix electa, via inventa, index
 * lectus et iudicium contra directorium verum */
#include "latina.h"
#include "bibliotheca_rerum.h"
#include "bibliotheca_rerum_index.h"
#include "chorda.h"
#include "credo.h"
#include "filum.h"
#include "piscina.h"
#include "sigillum.h"

#include <stdio.h>
#include <string.h>

#define COMMUNIA "assets__communia"

/* directorium sectionis: semper cum SPATIIS in nomine */
interior constans character*
_radix (
         CredoContextus* c,
     constans character* titulus,
              character* via)
{
    sprintf(via, "%s/res cum spatiis %s", credo_area(c), titulus);
    CREDO_VERUM(filum_directorium_creare_cum_parentibus(via));
    redde via;
}

interior vacuum
_plagulam (
     constans character* radix,
     constans character* via,
     constans character* contentum)
{
     character  plena[MXXIV];
     character* finis;

    sprintf(plena, "%s/%s", radix, via);
    finis   = strrchr(plena, '/');
    *finis  = '\0';
    CREDO_VERUM(filum_directorium_creare_cum_parentibus(plena));
    *finis  = '/';
    CREDO_VERUM(filum_scribere_literis(plena, contentum));
}

/* <res> cum sigillo contenti dati */
interior vacuum
_rem_scribere (
              character* textus,
     constans character* collectio,
     constans character* via,
     constans character* contentum)
{
     Sigillum sigillum = sigillum_computare(contentum,
         strlen(contentum));
    character hex[SIGILLUM_HEX_MENSURA];

    sigillum_hex(&sigillum, hex);
    sprintf(textus + strlen(textus),
        "<res titulus=\"t\" genus=\"sonus\" collectio=\"%s\" via=\"%s\""
        " mensura=\"%u\" sigillum=\"%s\" fons=\"f\" auctor=\"ignota\""
        " licentia=\"ignota\" redistributio=\"ignota\" derivatio=\"d\""
        " exemplar=\"falsum\"/>", collectio, via,
        (insignatus integer)strlen(contentum), hex);
}

interior b32
_index_recusatur (
         CredoContextus* c,
     constans character* textus,
     constans character* pars)
{
    chorda causa;

    causa.datum    = NIHIL;
    causa.mensura  = ZEPHYRUM;
    redde index_rerum_legere(chorda_ex_literis(textus, c->piscina),
            c->piscina, &causa) == NIHIL
        && strstr(chorda_ut_cstr(causa, c->piscina), pars) != NIHIL;
}

interior vacuum
_sectio_radix (
    CredoContextus* c)
{
    BibliothecaRerum b;
           character optio[DXII];
           character ambitus[DXII];
           character vicina[DXII];
           character cum_virgula[DXII + II];

    (vacuum)_radix(c, "optio", optio);
    (vacuum)_radix(c, "ambitus", ambitus);
    (vacuum)_radix(c, "vicina", vicina);
    CREDO_VERUM(bibliotheca_rerum_aperire(&b, optio, ambitus, vicina));
    CREDO_AEQUALIS_S32((s32)b.origo, BIBLIOTHECA_RERUM_OPTIO);
    CREDO_VERUM(strcmp(b.radix, optio) == ZEPHYRUM);
    CREDO_VERUM(bibliotheca_rerum_aperire(&b, "", ambitus, vicina));
    CREDO_AEQUALIS_S32((s32)b.origo, BIBLIOTHECA_RERUM_EX_AMBITU);
    CREDO_VERUM(bibliotheca_rerum_aperire(&b, NIHIL, NIHIL, vicina));
    CREDO_AEQUALIS_S32((s32)b.origo, BIBLIOTHECA_RERUM_IUXTA);
    /* virgula finalis non obstat */
    sprintf(cum_virgula, "%s/", optio);
    CREDO_VERUM(bibliotheca_rerum_aperire(&b, cum_virgula, NIHIL,
        NIHIL));
    CREDO_VERUM(strcmp(b.radix, optio) == ZEPHYRUM);
    /* data sed absens: NON labitur in proximam */
    CREDO_FALSUM(bibliotheca_rerum_aperire(&b, "non/est/usquam",
        ambitus, vicina));
    CREDO_AEQUALIS_S32((s32)b.origo, BIBLIOTHECA_RERUM_OPTIO);
    CREDO_FALSUM(b.adest);
    /* nihil datum, vicina abest */
    CREDO_FALSUM(bibliotheca_rerum_aperire(&b, NIHIL, NIHIL,
        "non/est/usquam"));
    CREDO_AEQUALIS_S32((s32)b.origo, BIBLIOTHECA_RERUM_NULLA);
}

interior vacuum
_sectio_invenire (
    CredoContextus* c)
{
    BibliothecaRerum b;
           character radix[DXII];
           character vetus[MXXIV];
           character via[MXXIV];
           character angusta[XVI];

    (vacuum)_radix(c, "inventio", radix);
    _plagulam(radix, COMMUNIA "/soni/a.wav", "nova");
    _plagulam(radix, "vetus/a.wav", "vetus");
    sprintf(vetus, "%s/vetus/a.wav", radix);
    (vacuum)bibliotheca_rerum_aperire(&b, radix, NIHIL, NIHIL);
    CREDO_VERUM(bibliotheca_rerum_invenire(&b, COMMUNIA, "soni/a.wav",
        vetus, via, MXXIV));
    CREDO_VERUM(strstr(via, COMMUNIA "/soni/a.wav") != NIHIL);
    /* in bibliotheca abest: via vetus */
    CREDO_VERUM(bibliotheca_rerum_invenire(&b, COMMUNIA, "soni/b.wav",
        vetus, via, MXXIV));
    CREDO_VERUM(strcmp(via, vetus) == ZEPHYRUM);
    /* neutra: exitus locum in bibliotheca nominat */
    CREDO_FALSUM(bibliotheca_rerum_invenire(&b, COMMUNIA, "soni/b.wav",
        "non/est.wav", via, MXXIV));
    CREDO_VERUM(strstr(via, COMMUNIA "/soni/b.wav") != NIHIL);
    /* capsa angusta: numquam scinditur */
    CREDO_FALSUM(bibliotheca_rerum_invenire(&b, COMMUNIA, "soni/a.wav",
        NIHIL, angusta, XVI));
    CREDO_VERUM(angusta[ZEPHYRUM] == '\0');
    /* sine bibliotheca: sicut antea */
    (vacuum)bibliotheca_rerum_aperire(&b, NIHIL, NIHIL, "non/est");
    CREDO_VERUM(bibliotheca_rerum_invenire(&b, COMMUNIA, "soni/a.wav",
        vetus, via, MXXIV));
    CREDO_VERUM(strcmp(via, vetus) == ZEPHYRUM);
    CREDO_FALSUM(bibliotheca_rerum_invenire(&b, COMMUNIA, "soni/a.wav",
        "non/est.wav", via, MXXIV));
    CREDO_VERUM(strcmp(via, "non/est.wav") == ZEPHYRUM);
}

interior vacuum
_sectio_iudicium (
    CredoContextus* c)
{
      character  radix[DXII];
      character* textus;
         chorda  causa;
     IndexRerum* index;
            Xar* vitia;
      ResVitium* v;

    textus     = (character*)piscina_allocare(c->piscina, 8192);
    (vacuum)_radix(c, "iudicium", radix);
    _plagulam(radix, COMMUNIA "/soni/sana.wav", "sana");
    _plagulam(radix, COMMUNIA "/soni/mutata.wav", "alia");
    _plagulam(radix, COMMUNIA "/soni/longa.wav", "longior");
    _plagulam(radix, COMMUNIA "/alta/ima/ignota.wav", "x");
    _plagulam(radix, "extra/collectiones.wav", "x");
    strcpy(textus, "<bibliotheca><collectio titulus=\"" COMMUNIA
        "\"/>");
    _rem_scribere(textus, COMMUNIA, "soni/sana.wav", "sana");
    _rem_scribere(textus, COMMUNIA, "soni/mutata.wav", "olim");
    _rem_scribere(textus, COMMUNIA, "soni/longa.wav", "l");
    _rem_scribere(textus, COMMUNIA, "soni/absens.wav", "abest");
    strcat(textus, "</bibliotheca>");
    index = index_rerum_legere(chorda_ex_literis(textus, c->piscina),
        c->piscina, &causa);
    CREDO_NON_NIHIL(index);
    si (index == NIHIL)
    {
        redde;
    }
    CREDO_AEQUALIS_I32(xar_numerus(index->res), IV);
    vitia = index_rerum_iudicare(index, radix, c->piscina, &causa);
    CREDO_NON_NIHIL(vitia);
    si (vitia == NIHIL || xar_numerus(vitia) != IV)
    {
        CREDO_FALSUM(VERUM);
        redde;
    }
    /* mensura eadem, contentum aliud: sigillum solum id videt */
    v = (ResVitium*)xar_obtinere(vitia, ZEPHYRUM);
    CREDO_AEQUALIS_S32((s32)v->genus, RES_MUTATA);
    CREDO_VERUM(chorda_aequalis_literis(v->causa, "sigillum aliud"));
    CREDO_VERUM(chorda_aequalis_literis(v->via,
        COMMUNIA "/soni/mutata.wav"));
    v = (ResVitium*)xar_obtinere(vitia, I);
    CREDO_AEQUALIS_S32((s32)v->genus, RES_MUTATA);
    CREDO_VERUM(chorda_aequalis_literis(v->causa, "mensura alia"));
    v = (ResVitium*)xar_obtinere(vitia, II);
    CREDO_AEQUALIS_S32((s32)v->genus, RES_ABEST);
    v = (ResVitium*)xar_obtinere(vitia, III);
    CREDO_AEQUALIS_S32((s32)v->genus, RES_NON_INSCRIPTA);
    CREDO_VERUM(chorda_aequalis_literis(v->via,
        COMMUNIA "/alta/ima/ignota.wav"));
    /* radix absens: NIHIL, numquam "sana" */
    CREDO_VERUM(index_rerum_iudicare(index, "non/est/usquam",
        c->piscina, &causa) == NIHIL);
}

interior vacuum
_sectio_index (
    CredoContextus* c)
{
    character* textus = (character*)piscina_allocare(c->piscina, 8192);
    character* locus;
       chorda  contentum;
       chorda  causa;

    CREDO_VERUM(_index_recusatur(c, "<aliud/>", "bibliotheca"));
    CREDO_VERUM(_index_recusatur(c, "", "bibliotheca"));
    strcpy(textus, "<bibliotheca>");
    _rem_scribere(textus, COMMUNIA, "a.wav", "a");
    strcat(textus, "</bibliotheca>");
    CREDO_VERUM(_index_recusatur(c, textus, "collectio ignota"));
    strcpy(textus, "<bibliotheca><collectio titulus=\"k\"/>");
    _rem_scribere(textus, "k", "../a.wav", "a");
    strcat(textus, "</bibliotheca>");
    CREDO_VERUM(_index_recusatur(c, textus, "exit"));
    strcpy(textus, "<bibliotheca><collectio titulus=\"k\"/>");
    _rem_scribere(textus, "k", "a.wav", "a");
    _rem_scribere(textus, "k", "a.wav", "a");
    strcat(textus, "</bibliotheca>");
    CREDO_VERUM(_index_recusatur(c, textus, "bis"));
    strcpy(textus, "<bibliotheca><collectio titulus=\"k\"/>");
    _rem_scribere(textus, "k", "a.wav", "a");
    strcat(textus, "</bibliotheca>");
    locus   = strstr(textus, "sigillum=\"") + X;
    *locus  = 'Z';
    CREDO_VERUM(_index_recusatur(c, textus, "sigillum"));
    /* index verus domus legitur */
    contentum = filum_legere_totum("bibliotheca_rerum.stml",
        c->piscina);
    CREDO_NON_NIHIL(index_rerum_legere(contentum, c->piscina, &causa));
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "radix", _sectio_radix, NIHIL, NIHIL, NIHIL, NIHIL },
    { "invenire", _sectio_invenire, NIHIL, NIHIL, NIHIL, NIHIL },
    { "iudicium", _sectio_iudicium, NIHIL, NIHIL, NIHIL, NIHIL },
    { "index", _sectio_index, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("bibliotheca_rerum", SECTIONES);
}
