/* probatio_ordo_cursuum.c - regula admissionis, pondus, tabula sedis.
 *
 * Processus veri (custos occisus, ordo vocantium, sera vetus) in
 * tools/ordo_fumus.sh probantur; hic quae sine processu iudicari
 * possunt.
 */
#include "latina.h"
#include "piscina.h"
#include "credo.h"
#include "filum.h"
#include "ordo_cursuum.h"
#include <string.h>

interior OrdoTessera
_tesseram_fingere (
                   i32  numerus,
                   b32  gravis,
                   b32  currit,
    constans character* arbor,
    constans character* fixae)
{
    OrdoTessera t;

    memset(&t, 0, magnitudo(t));
    t.numerus  = numerus;
    t.gravis   = gravis;
    t.currit   = currit;
    t.arbor    = arbor;
    t.scopus   = "probatio";
    t.fixae    = fixae;
    t.causa    = "";
    redde t;
}

interior OrdoPondus
_pondus (
    constans character* a,
    constans character* b,
    constans character* c,
               Piscina* piscina)
{
    constans character* argumenta[III];
                   i32  n = I;

    argumenta[ZEPHYRUM] = a;
    si (b != NIHIL)
    {
        argumenta[n++] = b;
    }
    si (c != NIHIL)
    {
        argumenta[n++] = c;
    }
    redde ordo_pondus_derivare(argumenta, n, ".", ".", piscina);
}


    /* ==================================================
     * REGULA: quis nunc incipere possit
     * ================================================== */

interior vacuum
_sectio_licet (
    CredoContextus* c)
{
    OrdoTessera t[IV];
            i32 obstat = ZEPHYRUM;

    (vacuum)c;
    /* gravis sola incipit; secunda exspectat */
    t[0] = _tesseram_fingere(I, VERUM, FALSUM, "/a", "");
    t[1] = _tesseram_fingere(II, VERUM, FALSUM, "/b", "");
    CREDO_VERUM (ordo_licet(t, II, 0U, &obstat));
    CREDO_FALSUM (ordo_licet(t, II, 1U, &obstat));
    CREDO_AEQUALIS_I32 (obstat, 0U);

    /* leves duae arborum diversarum simul, tertia non */
    t[0] = _tesseram_fingere(I, FALSUM, VERUM, "/a", "");
    t[1] = _tesseram_fingere(II, FALSUM, FALSUM, "/b", "");
    t[2] = _tesseram_fingere(III, FALSUM, FALSUM, "/c", "");
    CREDO_VERUM (ordo_licet(t, III, 1U, &obstat));
    t[1].currit = VERUM;
    CREDO_FALSUM (ordo_licet(t, III, 2U, &obstat));

    /* eadem arbor: numquam simul */
    t[1] = _tesseram_fingere(II, FALSUM, FALSUM, "/a", "");
    CREDO_FALSUM (ordo_licet(t, II, 1U, &obstat));
    CREDO_AEQUALIS_I32 (obstat, 0U);

    /* eadem suita viarum fixarum: numquam simul */
    t[0].fixae  = " x.c y.c ";
    t[1]        = _tesseram_fingere(II, FALSUM, FALSUM, "/b", " y.c ");
    CREDO_FALSUM (ordo_licet(t, II, 1U, &obstat));
    t[1].fixae = " z.c ";
    CREDO_VERUM (ordo_licet(t, II, 1U, &obstat));

    /* levis gravem exspectantem non praevenit */
    t[0] = _tesseram_fingere(I, FALSUM, VERUM, "/a", "");
    t[1] = _tesseram_fingere(II, VERUM, FALSUM, "/b", "");
    t[2] = _tesseram_fingere(III, FALSUM, FALSUM, "/c", "");
    CREDO_FALSUM (ordo_licet(t, III, 1U, &obstat));
    CREDO_AEQUALIS_I32 (obstat, 0U);
    CREDO_FALSUM (ordo_licet(t, III, 2U, &obstat));
    CREDO_AEQUALIS_I32 (obstat, 1U);
}


    /* ==================================================
     * PONDUS: leve solum quod certe parvum est
     * ================================================== */

interior vacuum
_sectio_pondus (
    CredoContextus* c)
{
    Piscina* p = c->piscina;

    /* radix currentis = radix domus: probationes/ ibi stat */
    CREDO_FALSUM (_pondus("./compile_tests.sh", "ordo_cursuum", NIHIL,
        p).gravis);
    CREDO_FALSUM (_pondus("bash", "./compile_tests.sh", "ordo_cursuum",
        p).gravis);
    /* sine nomine, nomine vacuo, optione ignota, nomine latissimo */
    CREDO_VERUM (_pondus("./compile_tests.sh", NIHIL, NIHIL, p).gravis);
    CREDO_VERUM (_pondus("./compile_tests.sh", "", NIHIL, p).gravis);
    CREDO_VERUM (_pondus("./compile_tests.sh", "-omnia", NIHIL,
        p).gravis);
    CREDO_VERUM (_pondus("./compile_tests.sh", "probatio", NIHIL,
        p).gravis);
    /* quod nullam suitam tangit, et mandatum ignotum */
    CREDO_VERUM (_pondus("./compile_tests.sh", "nullahabetur", NIHIL,
        p).gravis);
    CREDO_VERUM (_pondus("make", "sors", NIHIL, p).gravis);
}

interior vacuum
_sectio_fixae (
    CredoContextus* c)
{
    (vacuum)c;
    CREDO_VERUM (ordo_fixae_communes(" a.c b.c ", " b.c "));
    CREDO_FALSUM (ordo_fixae_communes(" a.c ", " b.c "));
    /* pars nominis non sufficit */
    CREDO_FALSUM (ordo_fixae_communes(" ab.c ", " b.c "));
    CREDO_FALSUM (ordo_fixae_communes("", ""));
}


    /* ==================================================
     * TABULA: tessera scripta relegitur; exitus
     * ================================================== */

interior vacuum
_sectio_tabula (
    CredoContextus* c)
{
                Piscina* p      = c->piscina;
     constans character* sedes  = credo_area(c);
     constans character* causa  = NIHIL;
            OrdoTessera  t;
            OrdoTessera  lecta;
                    i32  n;
                    i32  codex = ZEPHYRUM;

    CREDO_NECESSE_NON_NIHIL (sedes);
    CREDO_NECESSE (ordo_sedem_parare(sedes, p));
    t = _tesseram_fingere(ZEPHYRUM, VERUM, FALSUM, "/arbor cum spatio",
        " f.c ");
    t.petita    = MMXXVI;
    t.terminus  = LX;
    n           = ordo_tesseram_creare(sedes, &t, p);
    CREDO_AEQUALIS_I32 (n, I);
    CREDO_NECESSE (ordo_tesseram_legere(sedes, n, &lecta, p));
    CREDO_VERUM (lecta.gravis);
    CREDO_AEQUALIS_S64 (lecta.petita, MMXXVI);
    CREDO_AEQUALIS_S64 (lecta.terminus, LX);
    CREDO_VERUM (strcmp(lecta.arbor, "/arbor cum spatio") == ZEPHYRUM);
    CREDO_VERUM (strcmp(lecta.fixae, " f.c ") == ZEPHYRUM);

    CREDO_FALSUM (ordo_exitum_legere(sedes, n, &codex, &causa, p));
    CREDO_VERUM (ordo_exitum_scribere(sedes, n, XLII, "finitus", p));
    CREDO_NECESSE (ordo_exitum_legere(sedes, n, &codex, &causa, p));
    CREDO_AEQUALIS_I32 (codex, XLII);
    CREDO_VERUM (strcmp(causa, "finitus") == ZEPHYRUM);
}

/* ultra C finitos veterrimi delentur; viva manet, quamvis vetus */
interior vacuum
_sectio_putatio (
    CredoContextus* c)
{
                Piscina* p      = c->piscina;
     constans character* sedes  = credo_area(c);
            OrdoTessera  t;
            OrdoTessera  lecta;
                    i32  k;
                    i32  n = ZEPHYRUM;

    CREDO_NECESSE_NON_NIHIL (sedes);
    CREDO_NECESSE (ordo_sedem_parare(sedes, p));
    t = _tesseram_fingere(ZEPHYRUM, FALSUM, FALSUM, "/a", "");
    /* tessera I vivit (sera in viva/); II ad CIV finitae */
    CREDO_NECESSE (ordo_plagulam_scribere(
        ordo_via(sedes, "viva", I, NIHIL, p), "", p));
    per (k = ZEPHYRUM; k < CIV; k++)
    {
        n = ordo_tesseram_creare(sedes, &t, p);
        si (n != I)
        {
            CREDO_VERUM (ordo_exitum_scribere(sedes, n, ZEPHYRUM,
                "finitus", p));
        }
    }
    n = ordo_tesseram_creare(sedes, &t, p);
    CREDO_AEQUALIS_I32 (n, CV);
    CREDO_VERUM (ordo_tesseram_legere(sedes, I, &lecta, p));
    CREDO_FALSUM (ordo_tesseram_legere(sedes, II, &lecta, p));
    CREDO_VERUM (ordo_tesseram_legere(sedes, CIV, &lecta, p));
}

interior vacuum
_sectio_mora (
    CredoContextus* c)
{
    CREDO_VERUM (strcmp(ordo_mora_scribere(XII, c->piscina), "12s")
        == ZEPHYRUM);
    CREDO_VERUM (strcmp(ordo_mora_scribere(249, c->piscina), "4m09s")
        == ZEPHYRUM);
    CREDO_VERUM (strcmp(ordo_mora_scribere(11040, c->piscina), "3h04m")
        == ZEPHYRUM);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "licet", _sectio_licet, NIHIL, NIHIL, NIHIL, NIHIL },
    { "pondus", _sectio_pondus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "fixae", _sectio_fixae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "tabula", _sectio_tabula, NIHIL, NIHIL, NIHIL, NIHIL },
    { "putatio", _sectio_putatio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "mora", _sectio_mora, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("ordo_cursuum", SECTIONES);
}
