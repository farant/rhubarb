/* probatio_harena_arbor.c - tabella artium clavibus et baculo */
#include "latina.h"
#include "artes.h"
#include "eventus.h"
#include "harena_arbor.h"
#include "harena_fenestra.h"
#include "iactus.h"
#include "ligamina.h"
#include "moderamen.h"
#include "credo.h"
#include <string.h>

/* pressa et soluta inter duos gradus */
interior vacuum
_premere (
    Ligamina* l,
         i32  runa)
{
    Eventus e;

    memset(&e, ZEPHYRUM, magnitudo(e));
    e.genus                = EVENTUS_CLAVIS_DEPRESSUS;
    e.datum.clavis.clavis  = (clavis_t)runa;
    e.datum.clavis.runa    = (s32)runa;
    (vacuum)ligamina_eventum_accipere(l, &e);
    e.genus = EVENTUS_CLAVIS_LIBERATUS;
    (vacuum)ligamina_eventum_accipere(l, &e);
}

interior vacuum
_baculum (
    Ligamina* l,
         s16  x)
{
    ModeramenNotitia n;

    memset(&n, ZEPHYRUM, magnitudo(n));
    n.genus              = MODERAMEN_NOTITIA_MUTATA;
    n.lectio.sinister_x  = x;
    ligamina_notitiam_accipere(l, &n);
}

interior vacuum
_sectio_claves (
    CredoContextus* c)
{
    HarenaArbor a;
       Ligamina l;
          Artes artes;

    (vacuum)c;
    CREDO_VERUM(harena_ligamina_initiare(&l));
    artes_incipere(&artes);
    harena_arborem_aperire(&a, ZEPHYRUM);
    CREDO_VERUM(a.patet);

    CREDO_GRADUS("ictus nodum emit, iterum reddit");
    _premere(&l, 'j');
    CREDO_VERUM(harena_arborem_curare(&a, &l, &artes));
    CREDO_VERUM(artes.nodi[ZEPHYRUM] != ZEPHYRUM);
    CREDO_FALSUM(harena_arborem_curare(&a, &l, &artes));
    _premere(&l, 'j');
    CREDO_VERUM(harena_arborem_curare(&a, &l, &artes));
    CREDO_AEQUALIS_I32(artes.nodi[ZEPHYRUM], ZEPHYRUM);

    CREDO_GRADUS("directio nodum mutat, artes non");
    {
        i32 nodus = a.tabella.nodus;

        _premere(&l, 'd');
        CREDO_FALSUM(harena_arborem_curare(&a, &l, &artes));
        CREDO_VERUM(a.tabella.nodus != nodus);
    }

    CREDO_GRADUS("K paginam vertit");
    _premere(&l, 'k');
    (vacuum)harena_arborem_curare(&a, &l, &artes);
    CREDO_AEQUALIS_I32((i32)a.tabella.pagina,
        (i32)ARTES_PAGINA_SERVATAE);

    CREDO_GRADUS("T claudit; ictus glandis hic pressus perit");
    _premere(&l, 'l');
    _premere(&l, 't');
    (vacuum)harena_arborem_curare(&a, &l, &artes);
    CREDO_FALSUM(a.patet);
    CREDO_FALSUM(ligamina_ictum(&l, HARENA_ACTIO_IACTUS));
    CREDO_FALSUM(ligamina_ictum(&l, HARENA_ACTIO_ARBOR));
}

interior vacuum
_sectio_baculus (
    CredoContextus* c)
{
    HarenaArbor a;
       Ligamina l;
          Artes artes;
            i32 nodus;
            i32 mutationes = ZEPHYRUM;
            i32 k;

    (vacuum)c;
    CREDO_VERUM(harena_ligamina_initiare(&l));
    artes_incipere(&artes);
    harena_arborem_aperire(&a, ZEPHYRUM);

    CREDO_GRADUS("inclinatus semel statim movet, deinde exspectat");
    _baculum(&l, 32000);
    per (k = ZEPHYRUM; k < XX; k++)
    {
        nodus = a.tabella.nodus;
        (vacuum)harena_arborem_curare(&a, &l, &artes);
        mutationes += a.tabella.nodus != nodus ? I : ZEPHYRUM;
    }
    CREDO_AEQUALIS_I32(mutationes, I);

    CREDO_GRADUS("diu tentus repetit");
    per (k = ZEPHYRUM; k < VI; k++)
    {
        nodus = a.tabella.nodus;
        (vacuum)harena_arborem_curare(&a, &l, &artes);
        mutationes += a.tabella.nodus != nodus ? I : ZEPHYRUM;
    }
    CREDO_AEQUALIS_I32(mutationes, III);

    CREDO_GRADUS("solutus et iterum inclinatus statim movet");
    _baculum(&l, ZEPHYRUM);
    (vacuum)harena_arborem_curare(&a, &l, &artes);
    _baculum(&l, 32000);
    nodus = a.tabella.nodus;
    (vacuum)harena_arborem_curare(&a, &l, &artes);
    CREDO_VERUM(a.tabella.nodus != nodus);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "claves", _sectio_claves, NIHIL, NIHIL, NIHIL, NIHIL },
    { "baculus", _sectio_baculus, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("harena_arbor", SECTIONES);
}
