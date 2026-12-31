/* probatio_harena_arbor.c - tabella artium clavibus et baculo */
#include "latina.h"
#include "ambulator_artes.h"
#include "artes.h"
#include "experientia.h"
#include "eventus.h"
#include "harena_arbor.h"
#include "harena_fenestra.h"
#include "harena_merces.h"
#include "iactus.h"
#include "ligamina.h"
#include "moderamen.h"
#include "credo.h"
#include "delineare_mandata.h"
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
    harena_arborem_aperire(&a, &l, ZEPHYRUM);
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

    CREDO_GRADUS("numerus paginam eligit, personam non mutat");
    _premere(&l, '3');
    (vacuum)harena_arborem_curare(&a, &l, &artes);
    CREDO_AEQUALIS_I32((i32)a.tabella.pagina,
        (i32)ARTES_PAGINA_ICTUS);
    CREDO_FALSUM(ligamina_ictum(&l, HARENA_ACTIO_PERSONA_I + II));

    CREDO_GRADUS("T claudit; ictus glandis hic pressus perit");
    _premere(&l, 'l');
    _premere(&l, 't');
    (vacuum)harena_arborem_curare(&a, &l, &artes);
    CREDO_FALSUM(a.patet);
    CREDO_FALSUM(ligamina_ictum(&l, HARENA_ACTIO_IACTUS));
    CREDO_FALSUM(ligamina_ictum(&l, HARENA_ACTIO_ARBOR));
}

interior vacuum
_bullam (
           Ligamina* l,
     ModeramenBulla  bulla,
                b32  tenta)
{
    ModeramenNotitia n;

    memset(&n, ZEPHYRUM, magnitudo(n));
    n.genus          = MODERAMEN_NOTITIA_MUTATA;
    n.lectio.bullae  = tenta ? (i32)I << (i32)bulla : ZEPHYRUM;
    ligamina_notitiam_accipere(l, &n);
}

/* umeri paginas vertunt; B claudit, neque in ludo fugit */
interior vacuum
_sectio_moderamen (
    CredoContextus* c)
{
    HarenaArbor a;
       Ligamina l;
          Artes artes;
            i32 k;

    (vacuum)c;
    CREDO_VERUM(harena_ligamina_initiare(&l));
    artes_incipere(&artes);
    harena_arborem_aperire(&a, &l, ZEPHYRUM);

    CREDO_GRADUS("umerus dexter per omnes it, sinister redit");
    per (k = I; k <= (i32)ARTES_PAGINAE; k++)
    {
        _bullam(&l, MODERAMEN_BULLA_UMERUS_DEXTER, VERUM);
        CREDO_FALSUM(harena_arborem_curare(&a, &l, &artes));
        _bullam(&l, MODERAMEN_BULLA_UMERUS_DEXTER, FALSUM);
        CREDO_AEQUALIS_I32((i32)a.tabella.pagina,
            k % (i32)ARTES_PAGINAE);
    }
    _bullam(&l, MODERAMEN_BULLA_UMERUS_SINISTER, VERUM);
    CREDO_FALSUM(harena_arborem_curare(&a, &l, &artes));
    _bullam(&l, MODERAMEN_BULLA_UMERUS_SINISTER, FALSUM);
    CREDO_AEQUALIS_I32((i32)a.tabella.pagina, (i32)ARTES_PAGINA_LIBER);
    CREDO_FALSUM(ligamina_ictum(&l, HARENA_ACTIO_PERSONA));
    CREDO_FALSUM(ligamina_ictum(&l, HARENA_ACTIO_PERSONA_PRIOR));

    CREDO_GRADUS("Y in servatis statim servat, paginam non vertit");
    harena_arborem_aperire(&a, &l, ZEPHYRUM);
    a.tabella.pagina = ARTES_PAGINA_SERVATAE;
    _bullam(&l, MODERAMEN_BULLA_SUPERA, VERUM);
    CREDO_VERUM(harena_arborem_curare(&a, &l, &artes));
    _bullam(&l, MODERAMEN_BULLA_SUPERA, FALSUM);
    CREDO_AEQUALIS_I32((i32)a.tabella.pagina,
        (i32)ARTES_PAGINA_SERVATAE);
    a.tabella.pagina = ARTES_PAGINA_ARBOR;

    CREDO_GRADUS("B cum solvitur claudit; fuga nulla restat");
    _bullam(&l, MODERAMEN_BULLA_DEXTRA, VERUM);
    (vacuum)harena_arborem_curare(&a, &l, &artes);
    CREDO_VERUM(a.patet);
    _bullam(&l, MODERAMEN_BULLA_DEXTRA, FALSUM);
    (vacuum)harena_arborem_curare(&a, &l, &artes);
    CREDO_FALSUM(a.patet);
    CREDO_FALSUM(ligamina_ictum(&l, HARENA_ACTIO_FUGA));
    CREDO_FALSUM(ligamina_tenta(&l, HARENA_ACTIO_FUGA));
}

/* quod ante tabellam pressum est nec ludus legit: olim F aut Y in antro
 * pressa artes omnes reddebat cum tabella aperiretur */
interior vacuum
_sectio_ictus_veteres (
    CredoContextus* c)
{
    HarenaArbor a;
       Ligamina l;
          Artes artes;
            i32 nodi;

    (vacuum)c;
    CREDO_VERUM(harena_ligamina_initiare(&l));
    artes_incipere(&artes);
    harena_arborem_aperire(&a, &l, ZEPHYRUM);
    _premere(&l, 'j');
    CREDO_VERUM(harena_arborem_curare(&a, &l, &artes));
    nodi = artes.nodi[ZEPHYRUM];
    CREDO_VERUM(nodi != ZEPHYRUM);

    CREDO_GRADUS("ictus veteres artes et paginam non mutant");
    _premere(&l, 'f');
    _premere(&l, 'r');
    _premere(&l, 'j');
    _premere(&l, '2');
    _bullam(&l, MODERAMEN_BULLA_SUPERA, VERUM);
    _bullam(&l, MODERAMEN_BULLA_SUPERA, FALSUM);
    _bullam(&l, MODERAMEN_BULLA_UMERUS_DEXTER, VERUM);
    _bullam(&l, MODERAMEN_BULLA_UMERUS_DEXTER, FALSUM);
    harena_arborem_aperire(&a, &l, ZEPHYRUM);
    CREDO_FALSUM(harena_arborem_curare(&a, &l, &artes));
    CREDO_AEQUALIS_I32(artes.nodi[ZEPHYRUM], nodi);
    CREDO_AEQUALIS_I32((i32)a.tabella.pagina, (i32)ARTES_PAGINA_ARBOR);
    CREDO_VERUM(a.patet);

    CREDO_GRADUS("F tacta nihil reddit");
    _premere(&l, 'f');
    CREDO_FALSUM(harena_arborem_curare(&a, &l, &artes));
    CREDO_AEQUALIS_I32(artes.nodi[ZEPHYRUM], nodi);
}

/* artes omnes redduntur solum si Y hic pressa et diu tenta est */
interior vacuum
_sectio_reddere (
    CredoContextus* c)
{
    HarenaArbor a;
       Ligamina l;
          Artes artes;
            i32 nodi;
            i32 k;
            b32 mutatae = FALSUM;

    (vacuum)c;
    CREDO_VERUM(harena_ligamina_initiare(&l));
    artes_incipere(&artes);
    harena_arborem_aperire(&a, &l, ZEPHYRUM);
    _premere(&l, 'j');
    CREDO_VERUM(harena_arborem_curare(&a, &l, &artes));
    nodi = artes.nodi[ZEPHYRUM];

    CREDO_GRADUS("ante tabellam iam tenta non valet");
    _bullam(&l, MODERAMEN_BULLA_SUPERA, VERUM);
    harena_arborem_aperire(&a, &l, ZEPHYRUM);
    per (k = ZEPHYRUM; k < II * ARTES_REDDENDI_MORA; k++)
    {
        mutatae = harena_arborem_curare(&a, &l, &artes) || mutatae;
    }
    CREDO_FALSUM(mutatae);
    _bullam(&l, MODERAMEN_BULLA_SUPERA, FALSUM);
    CREDO_FALSUM(harena_arborem_curare(&a, &l, &artes));

    CREDO_GRADUS("ante moram soluta nihil reddit, iterum ab initio");
    _bullam(&l, MODERAMEN_BULLA_SUPERA, VERUM);
    per (k = ZEPHYRUM; k < ARTES_REDDENDI_MORA; k++)
    {
        mutatae = harena_arborem_curare(&a, &l, &artes) || mutatae;
    }
    CREDO_FALSUM(mutatae);
    CREDO_AEQUALIS_I32(a.tabella.reddenda, ARTES_REDDENDI_MORA);
    _bullam(&l, MODERAMEN_BULLA_SUPERA, FALSUM);
    CREDO_FALSUM(harena_arborem_curare(&a, &l, &artes));
    CREDO_AEQUALIS_I32(a.tabella.reddenda, ZEPHYRUM);
    CREDO_AEQUALIS_I32(artes.nodi[ZEPHYRUM], nodi);

    CREDO_GRADUS("tota mora tenta semel omnia reddit");
    _bullam(&l, MODERAMEN_BULLA_SUPERA, VERUM);
    per (k = ZEPHYRUM; k < ARTES_REDDENDI_MORA; k++)
    {
        CREDO_FALSUM(harena_arborem_curare(&a, &l, &artes));
    }
    CREDO_VERUM(harena_arborem_curare(&a, &l, &artes));
    CREDO_AEQUALIS_I32(artes.nodi[ZEPHYRUM], ZEPHYRUM);
    CREDO_FALSUM(harena_arborem_curare(&a, &l, &artes));
    CREDO_AEQUALIS_I32(a.tabella.reddenda, ZEPHYRUM);
    _bullam(&l, MODERAMEN_BULLA_SUPERA, FALSUM);

    CREDO_GRADUS("in pagina arcus arcum solum reddit");
    CREDO_VERUM(artes_punctum_addere(&artes));
    (vacuum)artes_ponere(&artes, ZEPHYRUM, nodi);
    (vacuum)artes_ponere(&artes, ARTES_ARCUS(ZEPHYRUM), I);
    a.tabella.pagina = ARTES_PAGINA_ARCUS;
    _bullam(&l, MODERAMEN_BULLA_SUPERA, VERUM);
    per (k = ZEPHYRUM; k < ARTES_REDDENDI_MORA; k++)
    {
        CREDO_FALSUM(harena_arborem_curare(&a, &l, &artes));
    }
    CREDO_VERUM(harena_arborem_curare(&a, &l, &artes));
    CREDO_AEQUALIS_I32(artes.nodi[ARTES_ARCUS(ZEPHYRUM)], ZEPHYRUM);
    CREDO_AEQUALIS_I32(artes.nodi[ZEPHYRUM], nodi);

    CREDO_GRADUS("tabella cum arcu in manu in pagina eius aperitur");
    artes_telum_mutare(&artes, ZEPHYRUM, FALSUM);
    harena_arborem_teli_aperire(&a, &l, &artes, ZEPHYRUM);
    CREDO_AEQUALIS_I32((i32)a.tabella.pagina, (i32)ARTES_PAGINA_ARCUS);
}

/* littera sex pixela lata est, tabella CCCXX: libri descriptio a
 * CVI incipit */
interior vacuum
_sectio_lineae (
    CredoContextus* c)
{
    i32 k;

    (vacuum)c;
    per (k = ZEPHYRUM; k < (i32)ARTES_CONCURSUUM; k++)
    {
        ArtesConcursus q = (ArtesConcursus)k;

        CREDO_VERUM(strlen(artes_concursus_titulus(q)) < 16);
        CREDO_VERUM(strlen(artes_concursus_descriptio(q)) <= 35);
        CREDO_VERUM(strlen(artes_concursus_indicium(q)) <= 35);
    }
}

/* baculus dexter pressus: idem ac T */
interior vacuum
_sectio_bulla (
    CredoContextus* c)
{
    ModeramenNotitia n;
         HarenaArbor a;
            Ligamina l;
               Artes artes;

    (vacuum)c;
    CREDO_VERUM(harena_ligamina_initiare(&l));
    artes_incipere(&artes);
    memset(&n, ZEPHYRUM, magnitudo(n));
    n.genus          = MODERAMEN_NOTITIA_MUTATA;
    n.lectio.bullae  = (i32)I << MODERAMEN_BULLA_BACULUS_DEXTER;
    ligamina_notitiam_accipere(&l, &n);
    CREDO_VERUM(ligamina_ictum(&l, HARENA_ACTIO_ARBOR));
    harena_arborem_aperire(&a, &l, ZEPHYRUM);

    CREDO_GRADUS("tenta non claudit; iterum pressa claudit");
    ligamina_notitiam_accipere(&l, &n);
    (vacuum)harena_arborem_curare(&a, &l, &artes);
    CREDO_VERUM(a.patet);
    n.lectio.bullae = ZEPHYRUM;
    ligamina_notitiam_accipere(&l, &n);
    n.lectio.bullae = (i32)I << MODERAMEN_BULLA_BACULUS_DEXTER;
    ligamina_notitiam_accipere(&l, &n);
    (vacuum)harena_arborem_curare(&a, &l, &artes);
    CREDO_FALSUM(a.patet);
}

hic_manens HarenaMerces _merces;

interior vacuum
_victos_parare (
    CredoContextus* c)
{
    (vacuum)c;
    memset(&_merces, ZEPHYRUM, magnitudo(_merces));
}

/* victi semel numerantur */
interior vacuum
_sectio_victi (
    CredoContextus* c)
{
     ExperientiaVisus v;
     ExperientiaMores m = experientia_mores_ordinarii();
                Artes artes;
      HarenaScriptura s;
                  i32 k;
                  i32 quot[II];

    memset(&v, ZEPHYRUM, magnitudo(v));
    harena_merces_incipere(&_merces, ZEPHYRUM, I);
    artes_incipere(&artes);
    m.primus                         = X;
    m.crescit                        = ZEPHYRUM;
    m.fontes[EXPERIENTIA_GIGAS]      = XII;
    CREDO_FALSUM(harena_arbor_victos_curare(&v, &artes, &m, &_merces,
        0.02f));
    _merces.victi[EXPERIENTIA_GIGAS] = II;
    CREDO_VERUM(harena_arbor_victos_curare(&v, &artes, &m, &_merces,
        0.02f));
    CREDO_FALSUM(harena_arbor_victos_curare(&v, &artes, &m, &_merces,
        0.02f));
    CREDO_AEQUALIS_S32(artes.merita, II);
    CREDO_AEQUALIS_S32(artes.experientia, IV);
    CREDO_VERUM(_merces.emit);

    CREDO_GRADUS("linea pingitur dum restat, sub tabella tacet");
    memset(&s, ZEPHYRUM, magnitudo(s));
    s.piscina  = c->piscina;
    s.tabula   = tabula_pixelorum_creare_nuda(c->piscina,
        HARENA_SCRIPTURAE_LATITUDO, HARENA_SCRIPTURAE_ALTITUDO);
    CREDO_NECESSE(s.tabula != NIHIL);
    per (k = ZEPHYRUM; k < II; k++)
    {
        i32 x;

        tabula_pixelorum_vacare(s.tabula, ZEPHYRUM);
        s.tacet = k == I;
        harena_arbor_experientiam_pingere(&v, &artes, "Monitum",
            HARENA_EXPERIENTIA_SUMMA, &s);
        quot[k] = ZEPHYRUM;
        per (x = ZEPHYRUM; x < HARENA_SCRIPTURAE_LATITUDO; x++)
        {
            quot[k] += tabula_pixelorum_obtinere_pixelum(s.tabula, x,
                XV) != ZEPHYRUM ? I : ZEPHYRUM;
        }
    }
    CREDO_AEQUALIS_I32(quot[ZEPHYRUM], CII);
    CREDO_AEQUALIS_I32(quot[I], ZEPHYRUM);
    /* infra: summum schirmi vacuum manet */
    tabula_pixelorum_vacare(s.tabula, ZEPHYRUM);
    s.tacet = FALSUM;
    harena_arbor_experientiam_pingere(&v, &artes, "Monitum",
        HARENA_EXPERIENTIA_TURBAE, &s);
    quot[ZEPHYRUM]  = ZEPHYRUM;
    quot[I]         = ZEPHYRUM;
    per (k = ZEPHYRUM; k < HARENA_SCRIPTURAE_LATITUDO; k++)
    {
        quot[ZEPHYRUM] += tabula_pixelorum_obtinere_pixelum(s.tabula, k,
            XV) != ZEPHYRUM ? I : ZEPHYRUM;
        quot[I]        += tabula_pixelorum_obtinere_pixelum(s.tabula, k,
            CLXXIII) != ZEPHYRUM ? I : ZEPHYRUM;
    }
    CREDO_AEQUALIS_I32(quot[ZEPHYRUM], ZEPHYRUM);
    CREDO_AEQUALIS_I32(quot[I], CII);
}

/* sub caelo: clavis aut bulla quae aperuit adhuc tenta non claudit */
interior vacuum
_sectio_caelum (
    CredoContextus* c)
{
      AmbulatorArtes a;
    ModeramenNotitia n;
             Eventus e;
               Artes artes;

    artes_incipere(&artes);
    CREDO_VERUM(ambulator_artes_creare(&a, c->piscina));
    CREDO_FALSUM(ambulator_artes_agere(&a, &artes, C));
    memset(&n, ZEPHYRUM, magnitudo(n));
    n.genus          = MODERAMEN_NOTITIA_MUTATA;
    n.lectio.bullae  = (i32)I << MODERAMEN_BULLA_BACULUS_DEXTER;
    ambulator_artes_aperire(&a, NIHIL, &n);
    ambulator_artes_notitia(&a, &n);
    (vacuum)ambulator_artes_agere(&a, &artes, C);
    CREDO_VERUM(a.arbor.patet);

    CREDO_GRADUS("emitur; clausa semel nuntiat artes mutatas");
    memset(&e, ZEPHYRUM, magnitudo(e));
    e.genus              = EVENTUS_CLAVIS_DEPRESSUS;
    e.datum.clavis.runa  = 'j';
    ambulator_artes_clavis(&a, &e);
    CREDO_FALSUM(ambulator_artes_agere(&a, &artes, C));
    CREDO_VERUM(artes.nodi[ZEPHYRUM] != ZEPHYRUM);
    e.datum.clavis.runa = 'u';
    ambulator_artes_clavis(&a, &e);
    CREDO_VERUM(ambulator_artes_agere(&a, &artes, C));
    CREDO_FALSUM(a.arbor.patet);
    CREDO_FALSUM(ambulator_artes_agere(&a, &artes, C));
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
    harena_arborem_aperire(&a, &l, ZEPHYRUM);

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
    { "bulla", _sectio_bulla, NIHIL, NIHIL, NIHIL, NIHIL },
    { "moderamen", _sectio_moderamen, NIHIL, NIHIL, NIHIL, NIHIL },
    { "ictus veteres", _sectio_ictus_veteres, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "reddere", _sectio_reddere, NIHIL, NIHIL, NIHIL, NIHIL },
    { "lineae", _sectio_lineae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "victi", _sectio_victi, _victos_parare, NIHIL, NIHIL, NIHIL },
    { "caelum", _sectio_caelum, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("harena_arbor", SECTIONES);
}
