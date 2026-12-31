/* probatio_officina_proles.c - interpretare -cursus: programma
 * quodque ut PROLES currit, terminus temporis a PARENTE tenetur
 * (officina M6 II.7a, decretum D5).
 *
 * In omni hospite currit: programmata hic scripta bibliothecam C
 * solam vocant (in Windows bibliothecae domus nondum interpretantur -
 * decretum A). Probat quod sine fork, alarm et signis dici debet:
 *   - ruina VERA interpretis (monstrator vagus altus custodias
 *     machinulae praeterit) versum RUINA dat et programma PROXIMUM
 *     currit;
 *   - gyrus sine fine sub -mora versum TEMPUS dat.
 *
 * Lanceator per hospitem: POSIX officina/interpretare.sh (aedificat
 * et currit); Windows officina/build/windows/interpretare.exe, a
 * officina/probationes_windows.sh ante suitam structum. */

#include "latina.h"
#include "piscina.h"
#include "chorda.h"
#include "processus.h"
#include "credo.h"
#include "filum.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* aedificatio frigida lanceatoris (omnia obiecta) tempus eget */
#define MORA_AEDIFICATIONIS 600000

#ifdef _WIN32
#define VIA_INSTRUMENTI "officina/build/windows/interpretare.exe"
#else
#define VIA_INSTRUMENTI "officina/interpretare.sh"
#endif

hic_manens constans character* constans FONS_SALVE =
    "#include <stdio.h>\n"
    "int main(void)\n"
    "{\n"
    "    printf(\"salve ex prole\\n\");\n"
    "    return 0;\n"
    "}\n";

/* caput domus per titulum nudum: include/latina.h, non gemellus
 * fixurae (briar/probationes/fixa/amalgama/fabrica/include/latina.h,
 * sine 'enumeratio') quem ambulatio arboris in Windows PRIMUM videt */
hic_manens constans character* constans FONS_CAPUT_DOMUS =
    "#include \"latina.h\"\n"
    "nomen enumeratio { PRIMUM, ALTERUM } Ordo;\n"
    "int main(void)\n"
    "{\n"
    "    Ordo ordo = ALTERUM;\n"
    "    return (int)ordo - 1;\n"
    "}\n";

/* programma quod BIBLIOTHECAS DOMUS vocat (M6 2b.1): sine -plagulae
 * proles clausuram programmatis ipsa onerat; olim ad primam
 * vocationem sistebat ('decipula vocata: piscina_generare_dynamicum') */
hic_manens constans character* constans FONS_BIBLIOTHECAE =
    "#include \"latina.h\"\n"
    "#include \"piscina.h\"\n"
    "#include \"chorda.h\"\n"
    "#include <stdio.h>\n"
    "int main(void)\n"
    "{\n"
    "    Piscina* p = piscina_generare_dynamicum(\"proles\", 4096);\n"
    "    chorda a;\n"
    "    chorda b;\n"
    "    if (p == NULL) { return 2; }\n"
    "    a = chorda_ex_literis(\"salve, \", p);\n"
    "    b = chorda_concatenare(a, chorda_ex_literis(\"domus\", p), p);\n"
    "    printf(\"iuncta %u\\n\", (unsigned)b.mensura);\n"
    "    piscina_destruere(p);\n"
    "    return 0;\n"
    "}\n";

/* caput quod nusquam est: clausura derivari nequit - programma
 * NOMINATIM recusatur, non tacite sine corporibus currit */
hic_manens constans character* constans FONS_ONUS_RECUSATUM =
    "#include \"caput_nusquam_inventum.h\"\n"
    "int main(void)\n"
    "{\n"
    "    return 0;\n"
    "}\n";

/* nomen non declaratum: demissio id non recusat sed instructionem
 * 'sistere' ponit quae ad cursum demum sistit - census -sistentia
 * eam ANTE cursum nominat (M6 2b.2) */
hic_manens constans character* constans FONS_SISTENS =
    "int main(void)\n"
    "{\n"
    "    return CONSTANS_NUSQUAM_DECLARATA;\n"
    "}\n";

hic_manens constans character* constans FONS_EXITUS =
    "int main(void)\n"
    "{\n"
    "    return 3;\n"
    "}\n";

/* monstrator vagus ALTUS: custodia 'nullus/humilis' machinulae eum
 * non capit - interpres ipse ruit (hospes: signum aut exceptio) */
hic_manens constans character* constans FONS_RUINA =
    "#include <stddef.h>\n"
    "int main(void)\n"
    "{\n"
    "    char* vagus = (char*)((size_t)1 << 45);\n"
    "    return *vagus;\n"
    "}\n";

hic_manens constans character* constans FONS_GYRUS =
    "int main(void)\n"
    "{\n"
    "    volatile int n = 0;\n"
    "    for (;;) { n = n + 1; }\n"
    "    return 0;\n"
    "}\n";

/* argumenta programmatis: argc, quodque argv in parenthesibus, finis
 * NIHIL; scriptio in argv licet (C89 5.1.2.2.1); exitus = argc */
hic_manens constans character* constans FONS_ARGUMENTA =
    "#include <stdio.h>\n"
    "#include <string.h>\n"
    "int main(int argc, char** argv)\n"
    "{\n"
    "    int i;\n"
    "    for (i = 1; i < argc; i++) { printf(\"[%s]\", argv[i]); }\n"
    "    printf(\" %d %s\", argc, strrchr(argv[0], '/') + 1);\n"
    "    if (argv[argc] == NULL) { printf(\" finis\"); }\n"
    "    if (argc > 1) { argv[1][0] = 'X'; "
    "printf(\" %s\", argv[1]); }\n"
    "    return argc - 1;\n"
    "}\n";

interior constans character*
_radix (vacuum)
{
    constans character* radix = getenv("RHUBARB_RADIX");

    redde radix != NIHIL ? radix : ".";
}

/* programma in aream sectionis scribere; via in 'via' (DXII) */
interior b32
_programma_scribere (
        CredoContextus* c,
    constans character* titulus,
    constans character* fons,
             character* via)
{
    sprintf(via, "%s/%s", credo_area(c), titulus);
    redde filum_scribere_literis(via, fons);
}

interior ProcessusResultus
_instrumentum_currere (
                        Piscina* piscina,
    constans character* constans* argumenta)
{
    ProcessusOptiones optiones;

    memset(&optiones, ZEPHYRUM, magnitudo(ProcessusOptiones));
    optiones.directorium = _radix();
    redde processus_exsequi_cum(argumenta, &optiones,
        MORA_AEDIFICATIONIS, piscina);
}

/* programma sanum: effusio eius ad stdout parentis, versus
 * PRAETERIIT, exitus 0 */
interior vacuum
_sectio_salve (
    CredoContextus* c)
{
               Piscina* piscina = c->piscina;
             character  via[DXII];
     ProcessusResultus  r;
    constans character* argumenta[IV];

    CREDO_VERUM(_programma_scribere(c, "salve.c", FONS_SALVE, via));
    argumenta[ZEPHYRUM]  = VIA_INSTRUMENTI;
    argumenta[I]         = "-cursus";
    argumenta[II]        = via;
    argumenta[III]       = NIHIL;
    r                    = _instrumentum_currere(piscina, argumenta);
    CREDO_VERUM(r.successus);
    CREDO_AEQUALIS_I32(r.codex_exitus, ZEPHYRUM);
    CREDO_CHORDA_CONTINET(r.effusio,
        chorda_ex_literis("salve ex prole", piscina));
    /* effusio prolis OCTETIM redditur (M6 II.8): in Windows proles
     * iam CR LF scripsit; parens eam modo textus iterum scribens CR
     * geminaret - effusio cum nativa numquam consentiret */
    CREDO_FALSUM(chorda_continet(r.effusio,
        chorda_ex_literis("\r\r", piscina)));
    CREDO_CHORDA_CONTINET(r.erratum,
        chorda_ex_literis("PRAETERIIT", piscina));
    CREDO_CHORDA_CONTINET(r.erratum,
        chorda_ex_literis("1 praeteritae", piscina));
    CREDO_CHORDA_CONTINET(r.erratum,
        chorda_ex_literis("0 ruinae | 0 tempora", piscina));
    CREDO_CHORDA_CONTINET(r.erratum,
        chorda_ex_literis("/ 1 suites", piscina));
}

/* caput eiusdem tituli bis in arbore: include/ praefertur, in omni
 * hospite (M6 II.9: in Windows DXX suitae radicis parsuram fregerunt -
 * ordo ambulationis hospitis gemellum fixurae primum dedit) */
interior vacuum
_sectio_caput_domus (
    CredoContextus* c)
{
               Piscina* piscina = c->piscina;
             character  via[DXII];
     ProcessusResultus  r;
    constans character* argumenta[IV];

    CREDO_VERUM(_programma_scribere(c, "caput_domus.c",
        FONS_CAPUT_DOMUS, via));
    argumenta[ZEPHYRUM]  = VIA_INSTRUMENTI;
    argumenta[I]         = "-cursus";
    argumenta[II]        = via;
    argumenta[III]       = NIHIL;
    r                    = _instrumentum_currere(piscina, argumenta);
    CREDO_VERUM(r.successus);
    CREDO_AEQUALIS_I32(r.codex_exitus, ZEPHYRUM);
    CREDO_FALSUM(chorda_continet(r.erratum,
        chorda_ex_literis("parsura fracta", piscina)));
    CREDO_CHORDA_CONTINET(r.erratum,
        chorda_ex_literis("PRAETERIIT", piscina));
}

/* main reddit 3: versus EXITUS 3, exitus instrumenti non 0 */
/* bibliothecae domus: clausura programmatis sponte oneratur */
interior vacuum
_sectio_bibliothecae (
    CredoContextus* c)
{
               Piscina* piscina = c->piscina;
             character  via[DXII];
     ProcessusResultus  r;
    constans character* argumenta[IV];

    CREDO_VERUM(_programma_scribere(c, "bibliothecae.c",
        FONS_BIBLIOTHECAE, via));
    argumenta[ZEPHYRUM]  = VIA_INSTRUMENTI;
    argumenta[I]         = "-cursus";
    argumenta[II]        = via;
    argumenta[III]       = NIHIL;
    r                    = _instrumentum_currere(piscina, argumenta);
    CREDO_VERUM(r.successus);
    CREDO_AEQUALIS_I32(r.codex_exitus, ZEPHYRUM);
    CREDO_CHORDA_CONTINET(r.effusio,
        chorda_ex_literis("iuncta 12", piscina));
    CREDO_CHORDA_CONTINET(r.erratum,
        chorda_ex_literis("PRAETERIIT", piscina));
    CREDO_FALSUM(chorda_continet(r.erratum,
        chorda_ex_literis("decipula vocata", piscina)));
}

/* suita domus (M6 2b.4): credo interpretata. In Windows credo sine
 * custode currit (CREDO_ISOLATIO=intra a parente positum): scriptura
 * per monstratorem nullum in sectione a machinula capitur. */
hic_manens constans character* constans FONS_SUITA_RUENS =
    "#include \"latina.h\"\n"
    "#include \"credo.h\"\n"
    "interior vacuum\n"
    "_sectio_ruens (CredoContextus* c)\n"
    "{\n"
    "    integer* vagus = (integer*)NIHIL;\n"
    "    (vacuum)c;\n"
    "    CREDO_VERUM (I == I);\n"
    "    *vagus = I;\n"
    "}\n"
    "hic_manens constans CredoSectio SECTIONES[] = {\n"
    "    { \"ruens\", _sectio_ruens, NIHIL, NIHIL, NIHIL, NIHIL },\n"
    "    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }\n"
    "};\n"
    "s32\n"
    "principale (vacuum)\n"
    "{\n"
    "    redde credo_suitam_currere(\"suita_ruens\", SECTIONES);\n"
    "}\n";

/* suita domus VERA interpretata praeterit, in omni hospite */
interior vacuum
_sectio_suita_domus (
    CredoContextus* c)
{
               Piscina* piscina = c->piscina;
     ProcessusResultus  r;
    constans character* argumenta[IV];

    argumenta[ZEPHYRUM]  = VIA_INSTRUMENTI;
    argumenta[I]         = "-cursus";
    argumenta[II]        = "probationes/probatio_piscina.c";
    argumenta[III]       = NIHIL;
    r                    = _instrumentum_currere(piscina, argumenta);
    CREDO_VERUM(r.successus);
    CREDO_AEQUALIS_I32(r.codex_exitus, ZEPHYRUM);
    CREDO_CHORDA_CONTINET(r.effusio,
        chorda_ex_literis("OMNIA PRAETERIERUNT", piscina));
    CREDO_CHORDA_CONTINET(r.erratum,
        chorda_ex_literis("PRAETERIIT", piscina));
    CREDO_CHORDA_CONTINET(r.erratum,
        chorda_ex_literis("1 praeteritae", piscina));
}

/* suita cum ruina plantata: versus NOMINATUS, programma proximum
 * tamen currit */
interior vacuum
_sectio_suita_ruens (
    CredoContextus* c)
{
               Piscina* piscina = c->piscina;
             character  via_ruentis[DXII];
             character  via_salve[DXII];
     ProcessusResultus  r;
    constans character* argumenta[V];

    CREDO_VERUM(_programma_scribere(c, "suita_ruens.c",
        FONS_SUITA_RUENS, via_ruentis));
    CREDO_VERUM(_programma_scribere(c, "salve.c", FONS_SALVE,
        via_salve));
    argumenta[ZEPHYRUM]  = VIA_INSTRUMENTI;
    argumenta[I]         = "-cursus";
    argumenta[II]        = via_ruentis;
    argumenta[III]       = via_salve;
    argumenta[IV]        = NIHIL;
    r                    = _instrumentum_currere(piscina, argumenta);
    CREDO_VERUM(r.successus);
    CREDO_VERUM(r.codex_exitus != ZEPHYRUM);
    CREDO_FALSUM(chorda_continet(r.erratum,
        chorda_ex_literis("decipula vocata", piscina)));
    CREDO_FALSUM(chorda_continet(r.erratum,
        chorda_ex_literis("ONUS RECUSATUM", piscina)));
#ifdef _WIN32
    CREDO_CHORDA_CONTINET(r.erratum,
        chorda_ex_literis("VITIUM (memoria: monstrator nullus",
            piscina));
#endif
    CREDO_CHORDA_CONTINET(r.effusio,
        chorda_ex_literis("salve ex prole", piscina));
    CREDO_CHORDA_CONTINET(r.erratum,
        chorda_ex_literis("1 praeteritae", piscina));
    CREDO_CHORDA_CONTINET(r.erratum,
        chorda_ex_literis("/ 2 suites", piscina));
}

/* clausura quae derivari nequit: versus ONUS RECUSATUM cum causa */
interior vacuum
_sectio_onus_recusatum (
    CredoContextus* c)
{
               Piscina* piscina = c->piscina;
             character  via[DXII];
     ProcessusResultus  r;
    constans character* argumenta[IV];

    CREDO_VERUM(_programma_scribere(c, "onus_recusatum.c",
        FONS_ONUS_RECUSATUM, via));
    argumenta[ZEPHYRUM]  = VIA_INSTRUMENTI;
    argumenta[I]         = "-cursus";
    argumenta[II]        = via;
    argumenta[III]       = NIHIL;
    r                    = _instrumentum_currere(piscina, argumenta);
    CREDO_VERUM(r.successus);
    CREDO_VERUM(r.codex_exitus != ZEPHYRUM);
    CREDO_CHORDA_CONTINET(r.erratum,
        chorda_ex_literis("ONUS RECUSATUM", piscina));
    CREDO_CHORDA_CONTINET(r.erratum,
        chorda_ex_literis("caput_nusquam_inventum.h", piscina));
    CREDO_CHORDA_CONTINET(r.erratum,
        chorda_ex_literis("1 onera recusata", piscina));
}

/* -sistentia: mundus demittitur, nihil currit; instructiones
 * 'sistere' cum plagula, functione et causa nominantur */
interior vacuum
_sectio_sistentia (
    CredoContextus* c)
{
               Piscina* piscina = c->piscina;
             character  via[DXII];
     ProcessusResultus  r;
    constans character* argumenta[IV];

    CREDO_VERUM(_programma_scribere(c, "sistentia_nulla.c",
        FONS_BIBLIOTHECAE, via));
    argumenta[ZEPHYRUM]  = VIA_INSTRUMENTI;
    argumenta[I]         = "-sistentia";
    argumenta[II]        = via;
    argumenta[III]       = NIHIL;
    r                    = _instrumentum_currere(piscina, argumenta);
    CREDO_VERUM(r.successus);
    CREDO_AEQUALIS_I32(r.codex_exitus, ZEPHYRUM);
    CREDO_CHORDA_CONTINET(r.erratum,
        chorda_ex_literis("SISTENTIA 0 in 4 plagulis", piscina));
    /* nihil cucurrit: effusio programmatis abest */
    CREDO_FALSUM(chorda_continet(r.effusio,
        chorda_ex_literis("iuncta", piscina)));

    CREDO_VERUM(_programma_scribere(c, "sistentia_una.c", FONS_SISTENS,
        via));
    r = _instrumentum_currere(piscina, argumenta);
    CREDO_VERUM(r.successus);
    CREDO_AEQUALIS_I32(r.codex_exitus, ZEPHYRUM);
    CREDO_CHORDA_CONTINET(r.erratum,
        chorda_ex_literis("SISTENTIA 1 in 1 plagulis", piscina));
    CREDO_CHORDA_CONTINET(r.erratum,
        chorda_ex_literis("[sistere]", piscina));
    CREDO_CHORDA_CONTINET(r.erratum,
        chorda_ex_literis("main: identificator sine symbolo", piscina));
}

interior vacuum
_sectio_exitus (
    CredoContextus* c)
{
               Piscina* piscina = c->piscina;
             character  via[DXII];
     ProcessusResultus  r;
    constans character* argumenta[IV];

    CREDO_VERUM(_programma_scribere(c, "exitus.c", FONS_EXITUS, via));
    argumenta[ZEPHYRUM]  = VIA_INSTRUMENTI;
    argumenta[I]         = "-cursus";
    argumenta[II]        = via;
    argumenta[III]       = NIHIL;
    r                    = _instrumentum_currere(piscina, argumenta);
    CREDO_VERUM(r.successus);
    CREDO_VERUM(r.codex_exitus != ZEPHYRUM);
    CREDO_CHORDA_CONTINET(r.erratum,
        chorda_ex_literis("EXITUS 3", piscina));
    CREDO_CHORDA_CONTINET(r.erratum,
        chorda_ex_literis("1 exitus mali", piscina));
}

/* interpres ipse ruit: versus RUINA cum causa hospitis; programma
 * PROXIMUM tamen currit (parens vivit) */
interior vacuum
_sectio_ruina (
    CredoContextus* c)
{
               Piscina* piscina = c->piscina;
             character  via_ruinae[DXII];
             character  via_salve[DXII];
     ProcessusResultus  r;
    constans character* argumenta[V];

    CREDO_VERUM(_programma_scribere(c, "ruina.c", FONS_RUINA,
        via_ruinae));
    CREDO_VERUM(_programma_scribere(c, "salve.c", FONS_SALVE,
        via_salve));
    argumenta[ZEPHYRUM]  = VIA_INSTRUMENTI;
    argumenta[I]         = "-cursus";
    argumenta[II]        = via_ruinae;
    argumenta[III]       = via_salve;
    argumenta[IV]        = NIHIL;
    r                    = _instrumentum_currere(piscina, argumenta);
    CREDO_VERUM(r.successus);
    CREDO_VERUM(r.codex_exitus != ZEPHYRUM);
#ifdef _WIN32
    CREDO_CHORDA_CONTINET(r.erratum,
        chorda_ex_literis("RUINA (exceptio 0xC0000005 accessus)",
            piscina));
#else
    CREDO_CHORDA_CONTINET(r.erratum,
        chorda_ex_literis("RUINA (signum ", piscina));
#endif
    CREDO_CHORDA_CONTINET(r.effusio,
        chorda_ex_literis("salve ex prole", piscina));
    CREDO_CHORDA_CONTINET(r.erratum,
        chorda_ex_literis("1 praeteritae", piscina));
    CREDO_CHORDA_CONTINET(r.erratum,
        chorda_ex_literis("1 ruinae | 0 tempora", piscina));
    CREDO_CHORDA_CONTINET(r.erratum,
        chorda_ex_literis("/ 2 suites", piscina));
}

/* gyrus sine fine: terminus PARENTIS eum finit, versus TEMPUS */
interior vacuum
_sectio_tempus (
    CredoContextus* c)
{
               Piscina* piscina = c->piscina;
             character  via[DXII];
     ProcessusResultus  r;
    constans character* argumenta[VI];

    CREDO_VERUM(_programma_scribere(c, "gyrus.c", FONS_GYRUS, via));
    argumenta[ZEPHYRUM]  = VIA_INSTRUMENTI;
    argumenta[I]         = "-mora";
    argumenta[II]        = "2";
    argumenta[III]       = "-cursus";
    argumenta[IV]        = via;
    argumenta[V]         = NIHIL;
    r                    = _instrumentum_currere(piscina, argumenta);
    CREDO_VERUM(r.successus);
    CREDO_VERUM(r.codex_exitus != ZEPHYRUM);
    CREDO_CHORDA_CONTINET(r.erratum,
        chorda_ex_literis("TEMPUS (>2s)", piscina));
    CREDO_CHORDA_CONTINET(r.erratum,
        chorda_ex_literis("0 ruinae | 1 tempora", piscina));
    /* terminus tenuit: non aedificatio tota exspectata */
    CREDO_FALSUM(chorda_continet(r.erratum,
        chorda_ex_literis("PRAETERIIT", piscina)));
}

/* plagula absens: versus nominatus, non ruina instrumenti */
interior vacuum
_sectio_absens (
    CredoContextus* c)
{
               Piscina* piscina = c->piscina;
             character  via[DXII];
     ProcessusResultus  r;
    constans character* argumenta[IV];

    sprintf(via, "%s/nulla.c", credo_area(c));
    argumenta[ZEPHYRUM]  = VIA_INSTRUMENTI;
    argumenta[I]         = "-cursus";
    argumenta[II]        = via;
    argumenta[III]       = NIHIL;
    r                    = _instrumentum_currere(piscina, argumenta);
    CREDO_VERUM(r.successus);
    CREDO_VERUM(r.codex_exitus != ZEPHYRUM);
    CREDO_CHORDA_CONTINET(r.erratum,
        chorda_ex_literis("plagula deest", piscina));
}

/* '--' argumenta programmatis incipit: spatia, vacuum, virgulae et
 * verba quae optiones instrumenti sunt integra perveniunt */
interior vacuum
_sectio_argumenta (
    CredoContextus* c)
{
               Piscina* piscina = c->piscina;
             character  via[DXII];
     ProcessusResultus  r;
    constans character* argumenta[XII];

    CREDO_VERUM(_programma_scribere(c, "argumenta.c", FONS_ARGUMENTA,
        via));
    argumenta[ZEPHYRUM]  = VIA_INSTRUMENTI;
    argumenta[I]         = "-cursus";
    argumenta[II]        = via;
    argumenta[III]       = NIHIL;
    /* sine '--': argc 1, titulus programmatis solus */
    r = _instrumentum_currere(piscina, argumenta);
    CREDO_VERUM(r.successus);
    CREDO_AEQUALIS_I32(r.codex_exitus, ZEPHYRUM);
    CREDO_CHORDA_CONTINET(r.effusio,
        chorda_ex_literis(" 1 argumenta.c finis", piscina));

    argumenta[III]   = "--";
    argumenta[IV]    = "unum";
    argumenta[V]     = "duo tria";
    argumenta[VI]    = "";
    argumenta[VII]   = "ait \"salve\"\\";
    argumenta[VIII]  = "-mora";
    argumenta[IX]    = "--";
    argumenta[X]     = NIHIL;
    r                = _instrumentum_currere(piscina, argumenta);
    CREDO_VERUM(r.successus);
    CREDO_CHORDA_CONTINET(r.effusio, chorda_ex_literis(
        "[unum][duo tria][][ait \"salve\"\\][-mora][--]"
        " 7 argumenta.c finis Xnum", piscina));
    CREDO_CHORDA_CONTINET(r.erratum,
        chorda_ex_literis("EXITUS 6", piscina));
    /* programma UNUM: argumenta non sunt programmata */
    CREDO_CHORDA_CONTINET(r.erratum,
        chorda_ex_literis("/ 1 suites", piscina));
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "salve", _sectio_salve, NIHIL, NIHIL, NIHIL, NIHIL },
    { "caput domus", _sectio_caput_domus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "bibliothecae domus", _sectio_bibliothecae, NIHIL, NIHIL, NIHIL,
      NIHIL },
    { "onus recusatum", _sectio_onus_recusatum, NIHIL, NIHIL, NIHIL,
      NIHIL },
    { "suita domus", _sectio_suita_domus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "suita ruens", _sectio_suita_ruens, NIHIL, NIHIL, NIHIL, NIHIL },
    { "sistentia", _sectio_sistentia, NIHIL, NIHIL, NIHIL, NIHIL },
    { "argumenta", _sectio_argumenta, NIHIL, NIHIL, NIHIL, NIHIL },
    { "exitus", _sectio_exitus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "ruina", _sectio_ruina, NIHIL, NIHIL, NIHIL, NIHIL },
    { "tempus", _sectio_tempus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "plagula absens", _sectio_absens, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("officina_proles", SECTIONES);
}
