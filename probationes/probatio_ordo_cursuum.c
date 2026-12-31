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
#include <stdio.h>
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
    t.petitum  = "";
    t.coeptum  = "";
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

    /* levis programmatis prioris gravem exspectantem non praevenit */
    t[0] = _tesseram_fingere(I, FALSUM, VERUM, "/a", "");
    t[1] = _tesseram_fingere(II, VERUM, FALSUM, "/b", "");
    t[2] = _tesseram_fingere(III, FALSUM, FALSUM, "/c", "");
    CREDO_FALSUM (ordo_licet(t, III, 1U, &obstat));
    CREDO_AEQUALIS_I32 (obstat, 0U);
    CREDO_FALSUM (ordo_licet(t, III, 2U, &obstat));
    CREDO_AEQUALIS_I32 (obstat, 1U);
}


    /* ==================================================
     * TRANSITUS: levis gravem exspectantem praevenit, ter ad summum
     * ================================================== */

interior vacuum
_sectio_transitus (
    CredoContextus* c)
{
    OrdoTessera t[IV];
            i32 obstat = ZEPHYRUM;

    (vacuum)c;
    t[0]          = _tesseram_fingere(I, VERUM, FALSUM, "/a", "");
    t[1]          = _tesseram_fingere(II, FALSUM, FALSUM, "/b", "");
    t[1].transit  = VERUM;
    CREDO_VERUM (ordo_licet(t, II, 1U, &obstat));
    /* gravi quoque licet, sed cedit */
    CREDO_VERUM (ordo_licet(t, II, 0U, &obstat));
    CREDO_VERUM (ordo_cedit(t, II, 0U));
    CREDO_FALSUM (ordo_cedit(t, II, 1U));

    /* limes: bis transita adhuc licet, ter non iam */
    t[0].transitus = ORDO_TRANSITUS_MAXIMI - I;
    CREDO_VERUM (ordo_licet(t, II, 1U, &obstat));
    t[0].transitus = ORDO_TRANSITUS_MAXIMI;
    CREDO_FALSUM (ordo_licet(t, II, 1U, &obstat));
    CREDO_AEQUALIS_I32 (obstat, 0U);
    CREDO_FALSUM (ordo_cedit(t, II, 0U));

    /* gravis arboris suae numquam praevenitur */
    t[0].transitus  = ZEPHYRUM;
    t[1].arbor      = "/a";
    CREDO_FALSUM (ordo_licet(t, II, 1U, &obstat));
    CREDO_FALSUM (ordo_cedit(t, II, 0U));
    t[1].arbor = "/b";

    /* programma prius: nec transit nec ei ceditur */
    t[1].transit = FALSUM;
    CREDO_FALSUM (ordo_licet(t, II, 1U, &obstat));
    CREDO_FALSUM (ordo_cedit(t, II, 0U));
    t[1].transit = VERUM;

    /* gravis currens numquam transitur; gravis gravem numquam */
    t[0].currit = VERUM;
    CREDO_FALSUM (ordo_licet(t, II, 1U, &obstat));
    t[0].currit = FALSUM;
    t[1].gravis = VERUM;
    CREDO_FALSUM (ordo_licet(t, II, 1U, &obstat));
    CREDO_FALSUM (ordo_cedit(t, II, 0U));
    t[1].gravis = FALSUM;

    /* levis prior quae transire nequit (programma prius, aut arbor
     * gravis) ceteras non tenet; sine gravi ante eam ordo manet */
    t[2]          = _tesseram_fingere(III, FALSUM, FALSUM, "/c", "");
    t[2].transit  = VERUM;
    t[1].transit  = FALSUM;
    CREDO_VERUM (ordo_licet(t, III, 2U, &obstat));
    t[0].transitus = ORDO_TRANSITUS_MAXIMI;
    CREDO_FALSUM (ordo_licet(t, III, 2U, &obstat));
    t[0].transitus  = ZEPHYRUM;
    t[1].transit    = VERUM;
    t[1].arbor      = "/a";
    CREDO_VERUM (ordo_licet(t, III, 2U, &obstat));
    t[1].arbor    = "/b";
    t[1].transit  = FALSUM;
    CREDO_FALSUM (ordo_licet(t + I, II, 1U, &obstat));
    t[1].transit = VERUM;

    /* levis levem exspectantem non praevenit; duo simul ad summum */
    t[2]          = _tesseram_fingere(III, FALSUM, FALSUM, "/c", "");
    t[2].transit  = VERUM;
    CREDO_FALSUM (ordo_licet(t, III, 2U, &obstat));
    CREDO_AEQUALIS_I32 (obstat, 1U);
    t[1].currit = VERUM;
    CREDO_VERUM (ordo_licet(t, III, 2U, &obstat));
    CREDO_FALSUM (ordo_licet(t, III, 0U, &obstat));
    t[2].currit   = VERUM;
    t[3]          = _tesseram_fingere(IV, FALSUM, FALSUM, "/d", "");
    t[3].transit  = VERUM;
    CREDO_FALSUM (ordo_licet(t, IV, 3U, &obstat));

    /* gravis utraque quae ante stat numeratur */
    t[0]            = _tesseram_fingere(I, VERUM, FALSUM, "/a", "");
    t[1]            = _tesseram_fingere(II, VERUM, FALSUM, "/b", "");
    t[2].currit     = FALSUM;
    t[1].transitus  = ORDO_TRANSITUS_MAXIMI;
    CREDO_FALSUM (ordo_licet(t, III, 2U, &obstat));
    CREDO_AEQUALIS_I32 (obstat, 1U);
}

/* numerus ex tabula: posteriores qui coeperunt, finiti quoque */
interior vacuum
_sectio_transitus_numerati (
    CredoContextus* c)
{
                Piscina* p      = c->piscina;
     constans character* sedes  = credo_area(c);
            OrdoTessera  t;
            OrdoTessera  v[II];
                    i32  k;

    CREDO_NECESSE_NON_NIHIL (sedes);
    CREDO_NECESSE (ordo_sedem_parare(sedes, p));
    /* I levis coepit; II gravis; III, IV leves coeperunt (IV finita);
     * V gravis; VI levis exspectat; VII coepit */
    per (k = I; k <= VII; k++)
    {
        t = _tesseram_fingere(ZEPHYRUM, k == II || k == V, FALSUM, "/a",
            "");
        CREDO_AEQUALIS_I32 (ordo_tesseram_creare(sedes, &t, p), k);
        CREDO_VERUM (ordo_statum_scribere(sedes, k,
            (k == II || k == V || k == VI) ? ZEPHYRUM : M, "", p));
    }
    CREDO_VERUM (ordo_exitum_scribere(sedes, IV, ZEPHYRUM, "finitus",
        p));
    CREDO_NECESSE (ordo_tesseram_legere(sedes, II, &v[0], p));
    CREDO_NECESSE (ordo_tesseram_legere(sedes, V, &v[1], p));
    CREDO_VERUM (v[0].transit);
    ordo_transitus_numerare(sedes, v, II, p);
    CREDO_AEQUALIS_I32 (v[0].transitus, III);
    CREDO_AEQUALIS_I32 (v[1].transitus, I);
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
    t.petitum   = "abc";
    t.mensura   = VERUM;
    n           = ordo_tesseram_creare(sedes, &t, p);
    CREDO_AEQUALIS_I32 (n, I);
    CREDO_NECESSE (ordo_tesseram_legere(sedes, n, &lecta, p));
    CREDO_VERUM (lecta.gravis);
    CREDO_VERUM (lecta.mensura);
    CREDO_AEQUALIS_S64 (lecta.petita, MMXXVI);
    CREDO_AEQUALIS_S64 (lecta.terminus, LX);
    CREDO_VERUM (strcmp(lecta.arbor, "/arbor cum spatio") == ZEPHYRUM);
    CREDO_VERUM (strcmp(lecta.fixae, " f.c ") == ZEPHYRUM);

    /* commissum petitum et coeptum */
    CREDO_VERUM (strcmp(ordo_commissum_scribere(&lecta, p), "abc")
        == ZEPHYRUM);
    CREDO_NECESSE (ordo_plagulam_scribere(
        ordo_via(sedes, "cursus", n, "coeptum", p), "coeptum=abc\n",
        p));
    CREDO_NECESSE (ordo_tesseram_legere(sedes, n, &lecta, p));
    CREDO_VERUM (strcmp(ordo_commissum_scribere(&lecta, p), "abc")
        == ZEPHYRUM);
    CREDO_NECESSE (ordo_plagulam_scribere(
        ordo_via(sedes, "cursus", n, "coeptum", p), "coeptum=xyz+7\n",
        p));
    CREDO_NECESSE (ordo_tesseram_legere(sedes, n, &lecta, p));
    CREDO_VERUM (strcmp(ordo_commissum_scribere(&lecta, p),
        "xyz+7, petitum abc (interim mutatum)") == ZEPHYRUM);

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

interior vacuum
_sectio_ludus (
    CredoContextus* c)
{
                Piscina* p      = c->piscina;
     constans character* sedes  = credo_area(c);
              character* via;
              OrdoLudus  l;
              OrdoLudus  m;
                    s64  t = 100000;
                    s64  k;

    CREDO_NECESSE_NON_NIHIL (sedes);
    CREDO_NECESSE (ordo_sedem_parare(sedes, p));
    /* plagula absens: nullus ludus */
    ordo_ludum_legere(sedes, &l, p);
    CREDO_FALSUM (l.apertus);
    CREDO_FALSUM (ordo_ludus_tenet(&l, t, 900));
    /* primum visus, etsi non in fronte, tenet */
    l = ordo_ludum_promovere(&l, VERUM, FALSUM, "a.exe", t, 900);
    CREDO_VERUM (ordo_ludus_tenet(&l, t, 900));
    CREDO_VERUM (l.ab == t);
    /* transitus per plagulam */
    CREDO_VERUM (ordo_ludum_scribere(sedes, &l, p));
    ordo_ludum_legere(sedes, &m, p);
    CREDO_VERUM (m.apertus && m.ab == l.ab && m.fronte == l.fronte
        && m.visum == l.visum);
    CREDO_VERUM (strcmp(m.programma, "a.exe") == ZEPHYRUM);
    /* retro manet: post 900 secundas neminem tenet, ab manet */
    per (k = XV; k <= 900; k += XV)
    {
        CREDO_VERUM (ordo_ludus_tenet(&l, t + k - I, 900));
        l = ordo_ludum_promovere(&l, VERUM, FALSUM, "a.exe", t + k,
            900);
    }
    CREDO_FALSUM (ordo_ludus_tenet(&l, t + 900, 900));
    CREDO_VERUM (l.ab == t);
    /* oblitus post lacunam oblitus manet */
    m = ordo_ludum_promovere(&l, VERUM, FALSUM, "a.exe", t + 5000, 900);
    CREDO_FALSUM (ordo_ludus_tenet(&m, t + 5000, 900));
    /* iterum in fronte: tenet */
    m = ordo_ludum_promovere(&m, VERUM, VERUM, "a.exe", t + 5015, 900);
    CREDO_VERUM (ordo_ludus_tenet(&m, t + 5015, 900));
    /* nondum oblitus, deinde lacuna: ignoratur, ergo tenet */
    m = ordo_ludum_promovere(&m, VERUM, FALSUM, "a.exe", t + 9000, 900);
    CREDO_VERUM (ordo_ludus_tenet(&m, t + 9000, 900));
    /* clausus */
    m = ordo_ludum_promovere(&m, FALSUM, FALSUM, "", t + 9015, 900);
    CREDO_FALSUM (ordo_ludus_tenet(&m, t + 9015, 900));
    /* clavis */
    CREDO_FALSUM (ordo_ludus_observatur(sedes, p));
    via = (character*)piscina_allocare(p, strlen(sedes) + XXXII);
    sprintf(via, "%s/ludus.observa", sedes);
    CREDO_VERUM (ordo_plagulam_scribere(via, "", p));
    CREDO_VERUM (ordo_ludus_observatur(sedes, p));
}

interior vacuum
_horam (
    constans character* sedes,
    constans character* titulus,
                   s64  hora,
               Piscina* p)
{
    character t[XXXII];

    sprintf(t, "%lld\n", hora);
    CREDO_VERUM (ordo_plagulam_scribere(
        ordo_via(sedes, "cursus", VII, titulus, p), t, p));
}

interior vacuum
_sectio_monitum (
    CredoContextus* c)
{
               Piscina* p      = c->piscina;
    constans character* sedes  = credo_area(c);
           OrdoTessera  t;
                   s64  nunc   = 100000;
                   i32  k;

    CREDO_NECESSE_NON_NIHIL (sedes);
    CREDO_NECESSE (ordo_sedem_parare(sedes, p));
    memset(&t, ZEPHYRUM, magnitudo(t));
    t.arbor    = t.scopus = t.fixae = t.causa = "";
    t.petitum  = t.coeptum = "";
    /* tesserae I ad VII: directorium cursus VII sic nascitur */
    per (k = ZEPHYRUM; k < VII; k++)
    {
        CREDO_NECESSE (ordo_tesseram_creare(sedes, &t, p) != ZEPHYRUM);
    }
    t.numerus  = VII;
    t.currit   = VERUM;
    t.coepta   = nunc - 1500;
    /* labor ignotus (custos prior): solum silentium */
    CREDO_VERUM (ordo_otium(sedes, &t, nunc, p) == ZEPHYRUM);
    CREDO_VERUM (ordo_monitum(sedes, &t, nunc, 1800, 600, p)[0]
        == '\0');
    CREDO_VERUM (strstr(ordo_monitum(sedes, &t, nunc, 600, 600, p),
        "fortasse pendet") != NIHIL);
    /* laborat sed tacet */
    _horam(sedes, "labor", nunc - X, p);
    CREDO_VERUM (ordo_otium(sedes, &t, nunc, p) == X);
    CREDO_VERUM (strstr(ordo_monitum(sedes, &t, nunc, 600, 600, p),
        "in circulo") != NIHIL);
    CREDO_VERUM (ordo_monitum(sedes, &t, nunc, 1800, 600, p)[0]
        == '\0');
    /* scribit sed vix laborat */
    _horam(sedes, "ultimum", nunc - I, p);
    _horam(sedes, "labor", nunc - 599, p);
    CREDO_VERUM (ordo_monitum(sedes, &t, nunc, 600, 600, p)[0]
        == '\0');
    _horam(sedes, "labor", nunc - 600, p);
    CREDO_VERUM (strstr(ordo_monitum(sedes, &t, nunc, 600, 600, p),
        "vix laborat (10m00s)") != NIHIL);
    /* exspectans numquam monetur */
    t.currit = FALSUM;
    CREDO_VERUM (ordo_otium(sedes, &t, nunc, p) == ZEPHYRUM);
    CREDO_VERUM (ordo_monitum(sedes, &t, nunc, 600, 600, p)[0]
        == '\0');
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "licet", _sectio_licet, NIHIL, NIHIL, NIHIL, NIHIL },
    { "transitus", _sectio_transitus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "transitus numerati", _sectio_transitus_numerati, NIHIL, NIHIL,
        NIHIL, NIHIL },
    { "pondus", _sectio_pondus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "fixae", _sectio_fixae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "tabula", _sectio_tabula, NIHIL, NIHIL, NIHIL, NIHIL },
    { "putatio", _sectio_putatio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "mora", _sectio_mora, NIHIL, NIHIL, NIHIL, NIHIL },
    { "ludus", _sectio_ludus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "monitum", _sectio_monitum, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("ordo_cursuum", SECTIONES);
}
