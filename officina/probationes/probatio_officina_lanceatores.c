/* probatio_officina_lanceatores.c - lanceatores officinae VERE
 * currere (colloquium.sh, interpretare.sh, cursor.sh, vindex.sh):
 * aedificatio + cursus
 * per processum, effusio capta. Nulla porta olim lanceatorem
 * colloquii currebat - ideo nexus fractus (nexus_ordines, parcum
 * 01M4XR3Q) a 8bbf97f7 usque ad 2026-11-02 latuit.
 *
 * Probat: scriptum #! (fixum salutatio.scriptum) per colloquium.sh
 * - exitus 0, ambae lineae effusionis; interpretare.sh sine
 * -plagulae - mundus ex indice + aedile (officina-bibliothecae T4). */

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

interior constans character*
_radix (vacuum)
{
    constans character* radix = getenv("RHUBARB_RADIX");

    redde radix != NIHIL ? radix : ".";
}

interior vacuum
_sectio_colloquium (
    CredoContextus* c)
{
               Piscina* piscina = c->piscina;
     ProcessusOptiones  optiones;
     ProcessusResultus  r;
    constans character* argumenta[] = {
        "officina/colloquium.sh",
        "officina/probationes/fixa/sessio_scripta/salutatio.scriptum",
        "-posix",   /* bibliothecae ex #include scripti (T3) */
        NIHIL
    };

    memset(&optiones, ZEPHYRUM, magnitudo(ProcessusOptiones));
    optiones.directorium = _radix();
    r = processus_exsequi_cum(argumenta, &optiones, MORA_AEDIFICATIONIS,
        piscina);
    CREDO_VERUM(r.successus);
    CREDO_AEQUALIS_I32(r.codex_exitus, ZEPHYRUM);
    CREDO_CHORDA_CONTINET(r.effusio,
        chorda_ex_literis("ave ex scripto (14 octeti)", piscina));
    CREDO_CHORDA_CONTINET(r.effusio,
        chorda_ex_literis("relectum: scriptum scripsit", piscina));
}

/* interpretare sine -plagulae: domus functionis ex indice
 * (build/nexus.tsv), clausura per aedilem - piscina.h solum
 * piscina.c onerat (olim: lib/ totus, ~30 s) */
interior vacuum
_sectio_interpretare (
    CredoContextus* c)
{
               Piscina* piscina = c->piscina;
     ProcessusOptiones  optiones;
     ProcessusResultus  r;
    constans character* argumenta[] = {
        "officina/interpretare.sh",
        "piscina_generare_dynamicum",
        "\"x\"",
        "1024",
        NIHIL
    };

    memset(&optiones, ZEPHYRUM, magnitudo(ProcessusOptiones));
    optiones.directorium = _radix();
    r = processus_exsequi_cum(argumenta, &optiones, MORA_AEDIFICATIONIS,
        piscina);
    CREDO_VERUM(r.successus);
    CREDO_AEQUALIS_I32(r.codex_exitus, ZEPHYRUM);
    CREDO_CHORDA_CONTINET(r.erratum,
        chorda_ex_literis("mundus: 1 moduli", piscina));
    CREDO_CHORDA_CONTINET(r.erratum,
        chorda_ex_literis("[BENE", piscina));
}

/* fasti_est_bissextilis: caput fasti.h -> fasti.c + clausura; sine
 * monito mundi totius */
interior vacuum
_sectio_fasti (
    CredoContextus* c)
{
               Piscina* piscina = c->piscina;
     ProcessusOptiones  optiones;
     ProcessusResultus  r;
    constans character* argumenta[] = {
        "officina/interpretare.sh",
        "fasti_est_bissextilis",
        "2024",
        NIHIL
    };

    memset(&optiones, ZEPHYRUM, magnitudo(ProcessusOptiones));
    optiones.directorium = _radix();
    r = processus_exsequi_cum(argumenta, &optiones, MORA_AEDIFICATIONIS,
        piscina);
    CREDO_VERUM(r.successus);
    CREDO_AEQUALIS_I32(r.codex_exitus, ZEPHYRUM);
    CREDO_VERUM(chorda_aequalis_literis(r.effusio, "1\n"));
    CREDO_FALSUM(chorda_continet(r.erratum,
        chorda_ex_literis("mundus totus", piscina)));
}

/* M5 T0: cursor mundum per bibliothecae_mundum_totum nectit (una
 * implementatio per caput) - olim testa.c + testa_android.c ambo
 * in mundo, omnis suites NEXUS FRACTUS (testa_principale; parcum
 * 01M6FZMA) */
interior vacuum
_sectio_cursor_sola (
    CredoContextus* c)
{
               Piscina* piscina = c->piscina;
     ProcessusOptiones  optiones;
     ProcessusResultus  r;
    constans character* argumenta[] = {
        "officina/cursor.sh",
        "-sola",
        "probatio_piscina",
        NIHIL
    };

    memset(&optiones, ZEPHYRUM, magnitudo(ProcessusOptiones));
    optiones.directorium = _radix();
    r = processus_exsequi_cum(argumenta, &optiones, MORA_AEDIFICATIONIS,
        piscina);
    /* M5b I.3: suita credo in machinula TOTA currit (setjmp I.1,
     * getpid I.2, fork I.3) - PRAETERIIT, sine halitu. Sub
     * -custodia nondum: getenv monstratorem hospitis reddit
     * (desideratum 01M7EKXS9M9VPZBE0Z7EGT0AQ8) */
    CREDO_VERUM(r.successus);
    CREDO_AEQUALIS_I32(r.codex_exitus, ZEPHYRUM);
    CREDO_FALSUM(chorda_continet(r.erratum,
        chorda_ex_literis("NEXUS FRACTUS", piscina)));
    CREDO_CHORDA_CONTINET(r.erratum,
        chorda_ex_literis("0 nexus fracti / 1 suites", piscina));
    CREDO_CHORDA_CONTINET(r.erratum,
        chorda_ex_literis("PRAETERIIT", piscina));
    CREDO_CHORDA_CONTINET(r.erratum,
        chorda_ex_literis("1 praeteritae", piscina));
    CREDO_FALSUM(chorda_continet(r.erratum,
        chorda_ex_literis("instructiones exsecutae", piscina)));
}

/* M5b I.4: cursor -plagula <via> suitam UNAM per viam currit;
 * effusio (stdout interpretatum) redditur */
interior ProcessusResultus
_cursorem_plagulae_currere (
               Piscina* piscina,
    constans character* via)
{
     ProcessusOptiones  optiones;
    constans character* argumenta[IV];

    argumenta[ZEPHYRUM]  = "officina/cursor.sh";
    argumenta[I]         = "-plagula";
    argumenta[II]        = via;
    argumenta[III]       = NIHIL;
    memset(&optiones, ZEPHYRUM, magnitudo(ProcessusOptiones));
    optiones.directorium = _radix();
    redde processus_exsequi_cum(argumenta, &optiones,
        MORA_AEDIFICATIONIS, piscina);
}

interior chorda
_aureum_legere (
               Piscina* piscina,
    constans character* via_partis)
{
    character via[DXII];

    sprintf(via, "%s/%s", _radix(), via_partis);
    redde filum_legere_totum(via, piscina);
}

/* longjmp credonis (NECESSE sex vocationes profunde) et fork
 * (CREDO_NON_RUIT) sub machinula: effusio = nativa octetim */
interior vacuum
_sectio_cursor_plagula (
    CredoContextus* c)
{
              Piscina* piscina = c->piscina;
    ProcessusResultus  r = _cursorem_plagulae_currere(piscina,
        "officina/probationes/fixa/cursor/probatio_fixa_saltus.c");
               chorda aureum = _aureum_legere(piscina,
                   "officina/probationes/fixa/cursor/"
                   "probatio_fixa_saltus.stdout");

    CREDO_VERUM(r.successus);
    CREDO_AEQUALIS_I32(r.codex_exitus, ZEPHYRUM);
    CREDO_VERUM(aureum.mensura > ZEPHYRUM);
    CREDO_VERUM(chorda_aequalis(r.effusio, aureum));
    CREDO_CHORDA_CONTINET(r.erratum,
        chorda_ex_literis("1 praeteritae", piscina));
    CREDO_CHORDA_CONTINET(r.erratum,
        chorda_ex_literis("/ 1 suites", piscina));
}

/* halitus in prole furcata honeste finitur (spec B2): suita FRACTA
 * ut nativa, effusio = nativa octetim (linea quaeque semel); proles
 * versum tabulae cursoris numquam imprimit */
interior vacuum
_sectio_cursor_proles (
    CredoContextus* c)
{
              Piscina* piscina = c->piscina;
    ProcessusResultus  r = _cursorem_plagulae_currere(piscina,
        "officina/probationes/fixa/cursor/probatio_fixa_proles.c");
               chorda aureum = _aureum_legere(piscina,
                   "officina/probationes/fixa/cursor/"
                   "probatio_fixa_proles.stdout");

    CREDO_VERUM(r.codex_exitus != ZEPHYRUM);
    CREDO_VERUM(aureum.mensura > ZEPHYRUM);
    CREDO_VERUM(chorda_aequalis(r.effusio, aureum));
    CREDO_CHORDA_CONTINET(r.erratum,
        chorda_ex_literis("EXITUS 1", piscina));
    CREDO_CHORDA_CONTINET(r.erratum,
        chorda_ex_literis("1 exitus mali", piscina));
    CREDO_FALSUM(chorda_continet(r.erratum,
        chorda_ex_literis("PRAETERIIT", piscina)));
    CREDO_FALSUM(chorda_continet(r.erratum,
        chorda_ex_literis("EXITUS 3", piscina)));
    CREDO_FALSUM(chorda_continet(r.erratum,
        chorda_ex_literis("VITIUM (", piscina)));
}

/* functio hospitis absens in prole: DECIPULA -> SIGABRT -> assertio
 * FRACTA, numquam transitus falsus */
interior vacuum
_sectio_cursor_decipula (
    CredoContextus* c)
{
              Piscina* piscina = c->piscina;
    ProcessusResultus  r = _cursorem_plagulae_currere(piscina,
        "officina/probationes/fixa/cursor/probatio_fixa_decipula.c");

    CREDO_VERUM(r.codex_exitus != ZEPHYRUM);
    CREDO_CHORDA_CONTINET(r.effusio,
        chorda_ex_literis("FRACTA (credo_non_ruit)", piscina));
    CREDO_CHORDA_CONTINET(r.effusio,
        chorda_ex_literis("Receptus: ABRT", piscina));
    CREDO_CHORDA_CONTINET(r.effusio,
        chorda_ex_literis("Conditio: FRACTA", piscina));
    CREDO_CHORDA_CONTINET(r.erratum,
        chorda_ex_literis("decipula vocata: getppid", piscina));
}

/* via absens: vitium nominatum, NON cursus totus */
interior vacuum
_sectio_cursor_plagula_absens (
    CredoContextus* c)
{
              Piscina* piscina = c->piscina;
    ProcessusResultus  r = _cursorem_plagulae_currere(piscina,
        "officina/probationes/fixa/cursor/probatio_nulla.c");

    CREDO_VERUM(r.codex_exitus != ZEPHYRUM);
    CREDO_CHORDA_CONTINET(r.erratum,
        chorda_ex_literis("cursor: plagula deest:", piscina));
    CREDO_FALSUM(chorda_continet(r.erratum,
        chorda_ex_literis("=== TABULA", piscina)));
}

/* porta nativa assertionum processus sub machinula: SEGV et
 * SIGKILL visa (antea 'Receptus: exitus normalis') */
interior vacuum
_sectio_cursor_credo_processus (
    CredoContextus* c)
{
               Piscina* piscina = c->piscina;
     ProcessusOptiones  optiones;
     ProcessusResultus  r;
    constans character* argumenta[] = {
        "officina/cursor.sh",
        "-sola",
        "probatio_credo_processus",
        NIHIL
    };

    memset(&optiones, ZEPHYRUM, magnitudo(ProcessusOptiones));
    optiones.directorium = _radix();
    r = processus_exsequi_cum(argumenta, &optiones, MORA_AEDIFICATIONIS,
        piscina);
    CREDO_VERUM(r.successus);
    CREDO_AEQUALIS_I32(r.codex_exitus, ZEPHYRUM);
    CREDO_CHORDA_CONTINET(r.erratum,
        chorda_ex_literis("1 praeteritae", piscina));
    CREDO_CHORDA_CONTINET(r.effusio,
        chorda_ex_literis("Conditio: OMNIA PRAETERIERUNT", piscina));
}

/* M5 T0: enumeratio sine tecto - olim CCLVI suites tacite
 * (parcum 01M6FZMG); probatio_xar alphabetice post sectionem */
/* M5b I.7: lexicon officinae __ARM_FEATURE_SHA2 tollit - demissio
 * ramum portabilem sigilli capit (vld1q_u32 numquam vocatur);
 * mundus integer nectitur (nulla functio bis definita) */
interior vacuum
_sectio_cursor_sigillum (
    CredoContextus* c)
{
               Piscina* piscina = c->piscina;
     ProcessusOptiones  optiones;
     ProcessusResultus  r;
    constans character* argumenta[] = {
        "officina/cursor.sh",
        "-mora",
        "300",
        "-plagula",
        "probationes/probatio_sigillum.c",
        NIHIL
    };

    /* suita gravis (1.1e9 instructiones, ~22 s machina quieta): tectum
     * ordinarium XXX s sub onere excedit - tectum hic longius */
    memset(&optiones, ZEPHYRUM, magnitudo(ProcessusOptiones));
    optiones.directorium = _radix();
    r = processus_exsequi_cum(argumenta, &optiones, MORA_AEDIFICATIONIS,
        piscina);
    CREDO_VERUM(r.successus);
    CREDO_AEQUALIS_I32(r.codex_exitus, ZEPHYRUM);
    CREDO_CHORDA_CONTINET(r.erratum,
        chorda_ex_literis("PRAETERIIT", piscina));
    CREDO_CHORDA_CONTINET(r.erratum,
        chorda_ex_literis("0 nexus fracti / 1 suites", piscina));
    CREDO_FALSUM(chorda_continet(r.erratum,
        chorda_ex_literis("vld1q_u32", piscina)));
}

/* M5b I.7: codex domus super vendorem in mundo manet - suita quae
 * olim ad volumen_temporarium (domus!) sistebat nunc ad functionem
 * VENDORIS nominatam sistit; fons praeteritus nominatur */
interior vacuum
_sectio_cursor_vendor (
    CredoContextus* c)
{
              Piscina* piscina = c->piscina;
    ProcessusResultus  r = _cursorem_plagulae_currere(piscina,
        "probationes/probatio_admissio.c");

    CREDO_CHORDA_CONTINET(r.erratum,
        chorda_ex_literis("decipula vocata: sqlite3_", piscina));
    CREDO_FALSUM(chorda_continet(r.erratum,
        chorda_ex_literis("decipula vocata: volumen_", piscina)));
    CREDO_CHORDA_CONTINET(r.erratum,
        chorda_ex_literis("mundus praeterit vendor/sqlite3.c:",
            piscina));
    CREDO_CHORDA_CONTINET(r.erratum,
        chorda_ex_literis("0 nexus fracti / 1 suites", piscina));
}

/* M5b I.8: cursor -porta suitas INDICIS solas currit (-transitus
 * <via> indicem alium dat) et effusionem cum NATIVA confert (-nativa
 * <dir>: nativa iam capta, sine captare.sh) */
interior ProcessusResultus
_cursorem_portae_currere (
               Piscina* piscina,
    constans character* via_indicis,
    constans character* dir_nativae)
{
     ProcessusOptiones  optiones;
    constans character* argumenta[VII];
                   i32  n = ZEPHYRUM;

    argumenta[n++] = "officina/cursor.sh";
    argumenta[n++] = "-porta";
    argumenta[n++] = "-transitus";
    argumenta[n++] = via_indicis;
    si (dir_nativae != NIHIL)
    {
        argumenta[n++] = "-nativa";
        argumenta[n++] = dir_nativae;
    }
    argumenta[n] = NIHIL;
    memset(&optiones, ZEPHYRUM, magnitudo(ProcessusOptiones));
    optiones.directorium = _radix();
    redde processus_exsequi_cum(argumenta, &optiones,
        MORA_AEDIFICATIONIS, piscina);
}

/* suita indicis quae non praeterit (hic: non exstat) = REGRESSA,
 * exitus non 0; suita sana iuxta eam numeratur */
interior vacuum
_sectio_cursor_porta (
    CredoContextus* c)
{
              Piscina* piscina = c->piscina;
            character  via[DXII];
    ProcessusResultus  r;

    sprintf(via, "%s/index.txt", credo_area(c));
    CREDO_VERUM(filum_scribere_literis(via,
        "probatio_nulla_est\nprobatio_piscina\n"));
    r = _cursorem_portae_currere(piscina, via, NIHIL);
    CREDO_VERUM(r.codex_exitus != ZEPHYRUM);
    CREDO_CHORDA_CONTINET(r.erratum,
        chorda_ex_literis("REGRESSA", piscina));
    CREDO_CHORDA_CONTINET(r.erratum,
        chorda_ex_literis("probatio_nulla_est", piscina));
    CREDO_CHORDA_CONTINET(r.erratum,
        chorda_ex_literis(
            "=== PORTA CURSORIS: 1 sanae | 1 regressae / 2 ===",
            piscina));
}

/* index sanus (commentarium licet): exitus 0, effusio interpretata
 * = nativa hic capta */
interior vacuum
_sectio_cursor_porta_sana (
    CredoContextus* c)
{
              Piscina* piscina = c->piscina;
            character  via[DXII];
    ProcessusResultus  r;

    sprintf(via, "%s/index.txt", credo_area(c));
    CREDO_VERUM(filum_scribere_literis(via,
        "# commentarium\nprobatio_piscina\n"));
    r = _cursorem_portae_currere(piscina, via, NIHIL);
    CREDO_VERUM(r.successus);
    CREDO_AEQUALIS_I32(r.codex_exitus, ZEPHYRUM);
    CREDO_FALSUM(chorda_continet(r.erratum,
        chorda_ex_literis("REGRESSA", piscina)));
    CREDO_CHORDA_CONTINET(r.erratum,
        chorda_ex_literis(
            "=== PORTA CURSORIS: 1 sanae | 0 regressae / 1 ===",
            piscina));
}

/* suita PRAETERIIT sed effusio a nativa differt = REGRESSA cum causa
 * (nativa falsa per -nativa data) */
interior vacuum
_sectio_cursor_porta_effusio (
    CredoContextus* c)
{
               Piscina* piscina  = c->piscina;
    constans character* area     = credo_area(c);
             character  via[DXII];
             character  via_nativae[DXII];
     ProcessusResultus  r;

    sprintf(via, "%s/index.txt", area);
    sprintf(via_nativae, "%s/probatio_piscina.stdout", area);
    CREDO_VERUM(filum_scribere_literis(via, "probatio_piscina\n"));
    CREDO_VERUM(filum_scribere_literis(via_nativae, "falsum\n"));
    r = _cursorem_portae_currere(piscina, via, area);
    CREDO_VERUM(r.codex_exitus != ZEPHYRUM);
    CREDO_CHORDA_CONTINET(r.erratum,
        chorda_ex_literis("REGRESSA (stdout differt)", piscina));
    CREDO_CHORDA_CONTINET(r.erratum,
        chorda_ex_literis(
            "=== PORTA CURSORIS: 0 sanae | 1 regressae / 1 ===",
            piscina));
}

/* M5b II.1b: suita quae datum externum extra mundum legit (capsula
 * speculi generata) halitu NOMINATO sistit - olim 'memoria:
 * monstrator nullus/humilis' sine nomine */
interior vacuum
_sectio_cursor_datum_absens (
    CredoContextus* c)
{
              Piscina* piscina = c->piscina;
    ProcessusResultus  r = _cursorem_plagulae_currere(piscina,
        "probationes/probatio_speculum.c");

    CREDO_VERUM(r.codex_exitus != ZEPHYRUM);
    CREDO_CHORDA_CONTINET(r.erratum,
        chorda_ex_literis("datum externum non solutum: ", piscina));
    CREDO_FALSUM(chorda_continet(r.erratum,
        chorda_ex_literis("monstrator nullus/humilis", piscina)));
}

/* optio ignota recusatur ANTE mundum - olim tacite neglecta: cursus
 * TOTUS (XX minuta) pro errore scripturae (M5b I.8) */
interior vacuum
_sectio_cursor_optio_ignota (
    CredoContextus* c)
{
               Piscina* piscina = c->piscina;
     ProcessusOptiones  optiones;
     ProcessusResultus  r;
    constans character* argumenta[] = {
        "officina/cursor.sh",
        "-ignotum",
        NIHIL
    };

    memset(&optiones, ZEPHYRUM, magnitudo(ProcessusOptiones));
    optiones.directorium = _radix();
    r = processus_exsequi_cum(argumenta, &optiones, MORA_AEDIFICATIONIS,
        piscina);
    CREDO_VERUM(r.codex_exitus != ZEPHYRUM);
    CREDO_CHORDA_CONTINET(r.erratum,
        chorda_ex_literis("cursor: optio ignota: -ignotum", piscina));
    CREDO_FALSUM(chorda_continet(r.erratum,
        chorda_ex_literis("=== TABULA", piscina)));
}

interior vacuum
_sectio_cursor_tectum (
    CredoContextus* c)
{
               Piscina* piscina = c->piscina;
     ProcessusOptiones  optiones;
     ProcessusResultus  r;
                   i32  lineae = ZEPHYRUM;
                   i32  k;
    constans character* argumenta[] = {
        "officina/cursor.sh",
        "-enumerare",
        NIHIL
    };

    memset(&optiones, ZEPHYRUM, magnitudo(ProcessusOptiones));
    optiones.directorium = _radix();
    r = processus_exsequi_cum(argumenta, &optiones, MORA_AEDIFICATIONIS,
        piscina);
    CREDO_VERUM(r.successus);
    CREDO_AEQUALIS_I32(r.codex_exitus, ZEPHYRUM);
    CREDO_CHORDA_CONTINET(r.effusio,
        chorda_ex_literis("probationes/probatio_xar.c", piscina));
    per (k = ZEPHYRUM; k < r.effusio.mensura; k++)
    {
        si (r.effusio.datum[k] == '\n')
        {
            lineae++;
        }
    }
    CREDO_VERUM(lineae >= CD);
}

/* M5 T0: functio in indice ignota (index absens) -> mundus totus
 * per bibliothecas, non lib/ totus (parcum 01M6FG1G) */
interior vacuum
_sectio_interpretare_totus (
    CredoContextus* c)
{
               Piscina* piscina = c->piscina;
     ProcessusOptiones  optiones;
     ProcessusResultus  r;
    constans character* argumenta[] = {
        "officina/interpretare.sh",
        "-index",
        "officina/probationes/fixa/bibliothecae/absens.tsv",
        "fasti_est_bissextilis",
        "2024",
        NIHIL
    };

    memset(&optiones, ZEPHYRUM, magnitudo(ProcessusOptiones));
    optiones.directorium = _radix();
    r = processus_exsequi_cum(argumenta, &optiones, MORA_AEDIFICATIONIS,
        piscina);
    CREDO_VERUM(r.successus);
    CREDO_AEQUALIS_I32(r.codex_exitus, ZEPHYRUM);
    CREDO_VERUM(chorda_aequalis_literis(r.effusio, "1\n"));
    CREDO_CHORDA_CONTINET(r.erratum,
        chorda_ex_literis("mundus totus", piscina));
    CREDO_FALSUM(chorda_continet(r.erratum,
        chorda_ex_literis("NEXUS FRACTUS", piscina)));
}

/* vindex.sh: lanceator debuggeris ligatur et currit. A 8bbf97f7
 * usque ad 2026-11-12 non ligabatur (nexus_ordines deerat - idem
 * vitium ac colloquii); nulla porta eum currebat. -imago: punctum
 * in credo_suitam_currere, cursus ad pausam, effigies una. */
interior vacuum
_sectio_vindex (
    CredoContextus* c)
{
               Piscina* piscina = c->piscina;
     ProcessusOptiones  optiones;
     ProcessusResultus  r;
    constans character* argumenta[] = {
        "officina/vindex.sh",
        "probationes/probatio_chorda.c",
        "-plagulae", "chorda,credo",
        "-imago", "credo_suitam_currere",
        NIHIL
    };

    memset(&optiones, ZEPHYRUM, magnitudo(ProcessusOptiones));
    optiones.directorium = _radix();
    r = processus_exsequi_cum(argumenta, &optiones, MORA_AEDIFICATIONIS,
        piscina);
    CREDO_VERUM(r.successus);
    CREDO_AEQUALIS_I32(r.codex_exitus, ZEPHYRUM);
    CREDO_CHORDA_CONTINET(r.effusio,
        chorda_ex_literis("VINDEX  lib/credo.c  [PAUSA]", piscina));
    CREDO_CHORDA_CONTINET(r.effusio,
        chorda_ex_literis("g gradus", piscina));
}

/* interpretare -nativum (M5 T7): scopus per dorsum compilatur ante
 * cursum - fructus et exitus idem; scopus quem dorsum recusat
 * interpretatus currit, causa nominata, exitus immutatus */
interior vacuum
_sectio_interpretare_nativum (
    CredoContextus* c)
{
               Piscina* piscina = c->piscina;
     ProcessusOptiones  optiones;
     ProcessusResultus  r;
    constans character* argumenta[] = {
        "officina/interpretare.sh",
        "-nativum",
        "fasti_est_bissextilis",
        "2024",
        NIHIL
    };
    /* malloc per pontem et memoria (M5 T8): functio vera lib/ */
    constans character* cum_acervo[] = {
        "officina/interpretare.sh",
        "-nativum",
        "piscina_generare_dynamicum",
        "\"x\"",
        "1024",
        NIHIL
    };
    /* fluitantia (M5 T9 gradus II): parametrum et reditus f64, pow
     * directe vocata - nativa idem scribit ac interpretata */
    constans character* cum_fluitantibus[] = {
        "officina/interpretare.sh",
        "-nativum",
        "color_srgb_ad_linearem",
        "0.5",
        NIHIL
    };
    /* recusata (setjmp, ex consilio - fixum, -fons): causa in stderr,
     * interpretata currit, fructus idem */
    constans character* recusanda[] = {
        "officina/interpretare.sh",
        "-fons",
        "officina/probationes/fixa/nativum/recusanda.c",
        "-nativum",
        "fixum_recusanda",
        "10",
        NIHIL
    };

    memset(&optiones, ZEPHYRUM, magnitudo(ProcessusOptiones));
    optiones.directorium = _radix();
    r = processus_exsequi_cum(argumenta, &optiones, MORA_AEDIFICATIONIS,
        piscina);
    CREDO_VERUM(r.successus);
    CREDO_AEQUALIS_I32(r.codex_exitus, ZEPHYRUM);
    CREDO_VERUM(chorda_aequalis_literis(r.effusio, "1\n"));
    CREDO_CHORDA_CONTINET(r.erratum, chorda_ex_literis(
        "nativum: fasti_est_bissextilis compilata", piscina));
    CREDO_CHORDA_CONTINET(r.erratum,
        chorda_ex_literis("[BENE", piscina));

    r = processus_exsequi_cum(cum_acervo, &optiones,
        MORA_AEDIFICATIONIS, piscina);
    CREDO_VERUM(r.successus);
    CREDO_AEQUALIS_I32(r.codex_exitus, ZEPHYRUM);
    CREDO_CHORDA_CONTINET(r.erratum, chorda_ex_literis(
        "nativum: piscina_generare_dynamicum compilata", piscina));
    CREDO_CHORDA_CONTINET(r.erratum,
        chorda_ex_literis("[BENE", piscina));

    r = processus_exsequi_cum(cum_fluitantibus, &optiones,
        MORA_AEDIFICATIONIS,
        piscina);
    CREDO_VERUM(r.successus);
    CREDO_AEQUALIS_I32(r.codex_exitus, ZEPHYRUM);
    CREDO_VERUM(chorda_aequalis_literis(r.effusio, "0.214041\n"));
    CREDO_CHORDA_CONTINET(r.erratum, chorda_ex_literis(
        "nativum: color_srgb_ad_linearem compilata", piscina));
    CREDO_CHORDA_CONTINET(r.erratum,
        chorda_ex_literis("[BENE", piscina));

    r = processus_exsequi_cum(recusanda, &optiones, MORA_AEDIFICATIONIS,
        piscina);
    CREDO_VERUM(r.successus);
    CREDO_AEQUALIS_I32(r.codex_exitus, ZEPHYRUM);
    CREDO_VERUM(chorda_aequalis_literis(r.effusio, "1\n"));
    CREDO_CHORDA_CONTINET(r.erratum, chorda_ex_literis(
        "nativum recusatum: dorsum: aedificatum interpretis solius",
        piscina));
    CREDO_CHORDA_CONTINET(r.erratum, chorda_ex_literis(
        "mundus: 1 moduli", piscina));
    CREDO_CHORDA_CONTINET(r.erratum,
        chorda_ex_literis("[BENE", piscina));
}

/* lanceatorem cum argumentis datis currit (ultimum NIHIL) */
interior ProcessusResultus
_interpretare_currere (
                Piscina*  piscina,
     constans character** argumenta)
{
    ProcessusOptiones optiones;

    memset(&optiones, ZEPHYRUM, magnitudo(ProcessusOptiones));
    optiones.directorium = _radix();
    redde processus_exsequi_cum(argumenta, &optiones,
        MORA_AEDIFICATIONIS, piscina);
}

/* M5 T10 "fasti": fasti_est_bissextilis super annos regulae
 * Gregorianae (centuriae, quadringenti) - nativa idem scribit ac
 * interpretata, utraque quod regula dicit */
interior vacuum
_sectio_fasti_nativa (
    CredoContextus* c)
{
    hic_manens constans character* anni[] = {
        "1900", "2000", "2023", "2024", "2100", "2400"
    };
    hic_manens constans character* exspectata[] = {
        "0\n", "1\n", "0\n", "1\n", "0\n", "1\n"
    };
    Piscina* piscina = c->piscina;
        s32  k;

    per (k = ZEPHYRUM; k < VI; k++)
    {
         constans character* interpretata[IV];
         constans character* nativa[V];
          ProcessusResultus  r;
          ProcessusResultus  n;

        interpretata[ZEPHYRUM] = "officina/interpretare.sh";
        interpretata[I] = "fasti_est_bissextilis";
        interpretata[II] = anni[k];
        interpretata[III] = NIHIL;
        nativa[ZEPHYRUM] = "officina/interpretare.sh";
        nativa[I] = "-nativum";
        nativa[II] = "fasti_est_bissextilis";
        nativa[III] = anni[k];
        nativa[IV] = NIHIL;
        r = _interpretare_currere(piscina, interpretata);
        n = _interpretare_currere(piscina, nativa);
        CREDO_VERUM(r.successus);
        CREDO_VERUM(n.successus);
        CREDO_AEQUALIS_I32(r.codex_exitus, ZEPHYRUM);
        CREDO_AEQUALIS_I32(n.codex_exitus, ZEPHYRUM);
        CREDO_VERUM(chorda_aequalis_literis(r.effusio, exspectata[k]));
        CREDO_CHORDA_AEQUALIS(n.effusio, r.effusio);
        CREDO_CHORDA_CONTINET(n.erratum, chorda_ex_literis(
            "nativum: fasti_est_bissextilis compilata", piscina));
    }
}

/* M5b II.2: HUGE_VAL lexici infinitum est, interpretatum et nativum
 * (fixa/nativum/valor_ingens.c per lexicon verum, <math.h>). Fructus
 * = signa bitorum: I maior maximo finito | II, IV idem ac strtod
 * superfluens | VIII imago statica | XVI vere infinitum | XXXII
 * maximus finitus finitus manet. LXIII = omnia. */
interior vacuum
_sectio_valor_ingens (
    CredoContextus* c)
{
               Piscina* piscina = c->piscina;
    constans character* interpretata[] = {
        "officina/interpretare.sh", "-fons",
        "officina/probationes/fixa/nativum/valor_ingens.c",
        "fixum_valor_ingens", NIHIL
    };
    constans character* nativa[] = {
        "officina/interpretare.sh", "-fons",
        "officina/probationes/fixa/nativum/valor_ingens.c",
        "-nativum", "fixum_valor_ingens", NIHIL
    };
    ProcessusResultus r = _interpretare_currere(piscina,
        interpretata);
    ProcessusResultus n = _interpretare_currere(piscina, nativa);

    CREDO_VERUM(r.successus);
    CREDO_VERUM(n.successus);
    CREDO_AEQUALIS_I32(r.codex_exitus, ZEPHYRUM);
    CREDO_AEQUALIS_I32(n.codex_exitus, ZEPHYRUM);
    CREDO_VERUM(chorda_aequalis_literis(r.effusio, "63\n"));
    CREDO_VERUM(chorda_aequalis_literis(n.effusio, "63\n"));
    CREDO_CHORDA_CONTINET(n.erratum, chorda_ex_literis(
        "nativum: fixum_valor_ingens compilata", piscina));
}

/* M5b II.3: 'a * b + c' gradibus duobus, interpretatum et nativum
 * (fixa/nativum/productum_summa.c; I = nihil, II = fusum). Clang idem
 * facere tools/vexilla_fumus.sh VIII probat (-ffp-contract=off). */
interior vacuum
_sectio_productum_summa (
    CredoContextus* c)
{
               Piscina* piscina = c->piscina;
    constans character* interpretata[] = {
        "officina/interpretare.sh", "-fons",
        "officina/probationes/fixa/nativum/productum_summa.c",
        "fixum_productum_summa", NIHIL
    };
    constans character* nativa[] = {
        "officina/interpretare.sh", "-fons",
        "officina/probationes/fixa/nativum/productum_summa.c",
        "-nativum", "fixum_productum_summa", NIHIL
    };
    ProcessusResultus r = _interpretare_currere(piscina,
        interpretata);
    ProcessusResultus n = _interpretare_currere(piscina, nativa);

    CREDO_VERUM(r.successus);
    CREDO_VERUM(n.successus);
    CREDO_VERUM(chorda_aequalis_literis(r.effusio, "1\n"));
    CREDO_VERUM(chorda_aequalis_literis(n.effusio, "1\n"));
    CREDO_CHORDA_CONTINET(n.erratum, chorda_ex_literis(
        "nativum: fixum_productum_summa compilata", piscina));
}

/* M5b II.7: comparationes et incrementa VIII et XVI bitorum ut C ea
 * scribit (fixa/nativum/angusta.c) - functio COMPILATUR (olim
 * "operatio addere nondum nativa") et idem reddit ac interpretata.
 * Exspectata ex regulis C: signa bitorum condicionum. */
interior vacuum
_sectio_angusta (
    CredoContextus* c)
{
    hic_manens constans character* semina[] = {
        "255", "0", "97", "200", "127", "128"
    };
    hic_manens constans character* exspectata[] = {
        "511\n", "64\n", "64\n", "98\n", "64\n", "98\n"
    };
    Piscina* piscina = c->piscina;
        s32  k;

    per (k = ZEPHYRUM; k < VI; k++)
    {
        constans character* interpretata[VI];
        constans character* nativa[VII];
         ProcessusResultus  r;
         ProcessusResultus  n;

        interpretata[ZEPHYRUM]  = "officina/interpretare.sh";
        interpretata[I]         = "-fons";
        interpretata[II] =
            "officina/probationes/fixa/nativum/angusta.c";
        interpretata[III] = "fixum_angusta";
        interpretata[IV] = semina[k];
        interpretata[V] = NIHIL;
        nativa[ZEPHYRUM] = "officina/interpretare.sh";
        nativa[I] = "-fons";
        nativa[II] = "officina/probationes/fixa/nativum/angusta.c";
        nativa[III] = "-nativum";
        nativa[IV] = "fixum_angusta";
        nativa[V] = semina[k];
        nativa[VI] = NIHIL;
        r = _interpretare_currere(piscina, interpretata);
        n = _interpretare_currere(piscina, nativa);
        CREDO_VERUM(r.successus);
        CREDO_VERUM(n.successus);
        CREDO_VERUM(chorda_aequalis_literis(r.effusio, exspectata[k]));
        CREDO_CHORDA_AEQUALIS(n.effusio, r.effusio);
        CREDO_CHORDA_CONTINET(n.erratum, chorda_ex_literis(
            "nativum: fixum_angusta compilata", piscina));
    }
}

/* M5b II.8: functiones quae se invicem vocant (fixa/nativum/
 * circulus.c) ut grex COMPILANTUR (olim "vocat $x interpretatum") et
 * idem reddunt ac interpretatae; grex cuius membrum unum recusatur
 * totus interpretatus manet et causa membrum VITIOSUM nominat, a
 * quocumque membro petitur. */
nomen structura {
    constans character* functio;
    constans character* numerus;
    constans character* exspectatum;
} CasusCirculi;

interior vacuum
_sectio_circulus (
    CredoContextus* c)
{
    hic_manens constans CasusCirculi boni[] = {
        { "fixum_circulus_par", "0", "1\n" },
        { "fixum_circulus_par", "1", "0\n" },
        { "fixum_circulus_par", "10", "1\n" },
        { "fixum_circulus_par", "1001", "0\n" },
        { "fixum_circulus_impar", "1001", "1\n" },
        { "fixum_gyrus_a", "10", "22\n" },
        { "fixum_gyrus_b", "10", "33\n" },
        { "fixum_gyrus_c", "10", "11\n" }
    };
    hic_manens constans CasusCirculi vitiosi[] = {
        { "fixum_vitiosus_a", "10", "22\n" },
        { "fixum_vitiosus_b", "10", "33\n" },
        { "fixum_vitiosus_c", "10", "11\n" }
    };
    Piscina* piscina = c->piscina;
        s32  k;

    per (k = ZEPHYRUM; k < VIII + III; k++)
    {
        constans CasusCirculi* casus_circuli = (k < VIII) ? &boni[k]
            : &vitiosi[k - VIII];
           constans character* interpretata[VI];
           constans character* nativa[VII];
                    character  nuntius[CXXVIII];
            ProcessusResultus  r;
            ProcessusResultus  n;

        interpretata[ZEPHYRUM]  = "officina/interpretare.sh";
        interpretata[I]         = "-fons";
        interpretata[II] =
            "officina/probationes/fixa/nativum/circulus.c";
        interpretata[III] = casus_circuli->functio;
        interpretata[IV] = casus_circuli->numerus;
        interpretata[V] = NIHIL;
        nativa[ZEPHYRUM] = "officina/interpretare.sh";
        nativa[I] = "-fons";
        nativa[II] = "officina/probationes/fixa/nativum/circulus.c";
        nativa[III] = "-nativum";
        nativa[IV] = casus_circuli->functio;
        nativa[V] = casus_circuli->numerus;
        nativa[VI] = NIHIL;
        r = _interpretare_currere(piscina, interpretata);
        n = _interpretare_currere(piscina, nativa);
        CREDO_VERUM(r.successus);
        CREDO_VERUM(n.successus);
        CREDO_VERUM(chorda_aequalis_literis(r.effusio,
            casus_circuli->exspectatum));
        CREDO_CHORDA_AEQUALIS(n.effusio, r.effusio);
        si (k < VIII)
        {
            sprintf(nuntius, "nativum: %s compilata",
                casus_circuli->functio);
        }
        alioquin
        {
            sprintf(nuntius, "nativum recusatum: circulus: "
                "$fixum_vitiosus_c recusatum: dorsum: aedificatum "
                "interpretis solius");
        }
        CREDO_CHORDA_CONTINET(n.erratum, chorda_ex_literis(nuntius,
            piscina));
    }
}

/* M5b II.4: census nativus (officina/census_nativus.sh) - omnem
 * functionem mundi per dorsum compilat; linea una per causam
 * radicalem recusationis, deinde summa. Recusata quia vocata
 * recusata est sub causa RADICALI vocatae numeratur. */
interior ProcessusResultus
_censum_currere (
                Piscina*  piscina,
     constans character** argumenta)
{
    ProcessusOptiones optiones;

    memset(&optiones, ZEPHYRUM, magnitudo(ProcessusOptiones));
    optiones.directorium = _radix();
    redde processus_exsequi_cum(argumenta, &optiones,
        MORA_AEDIFICATIONIS, piscina);
}

/* mundus fixi (fixa/nativum/census.c): numeri exacti */
interior vacuum
_sectio_census_fixi (
    CredoContextus* c)
{
               Piscina* piscina  = c->piscina;
    constans character* area     = credo_area(c);
             character  via[DXII];
                chorda  tabula;
     ProcessusResultus  r;
    constans character* cum_tabula[VI];
    constans character* infra[VI];
    constans character* supra[VI];

    sprintf(via, "%s/census.tsv", area);
    cum_tabula[ZEPHYRUM] = "officina/census_nativus.sh";
    cum_tabula[I] = "-fons";
    cum_tabula[II] = "officina/probationes/fixa/nativum/census.c";
    cum_tabula[III] = "-tsv";
    cum_tabula[IV] = via;
    cum_tabula[V] = NIHIL;
    r = _censum_currere(piscina, cum_tabula);
    CREDO_VERUM(r.successus);
    CREDO_AEQUALIS_I32(r.codex_exitus, ZEPHYRUM);
    CREDO_VERUM(chorda_aequalis_literis(r.effusio,
        "    4  vocatum absens: census_hospes_absens\n"
        "    2  dorsum: aedificatum interpretis solius\n"
        "=== CENSUS NATIVUS: 5 compilatae | 6 recusatae / 11"
        " (45.4%) ===\n"));
    tabula = filum_legere_totum(via, piscina);
    CREDO_AEQUALIS_I32((i32)chorda_numerare_occurrentia(tabula,
        chorda_ex_literis("\n", piscina)), XI);
    CREDO_CHORDA_CONTINET(tabula, chorda_ex_literis(
        "\tfixum_census_planum\tCOMPILATA\t\t\n", piscina));
    CREDO_CHORDA_CONTINET(tabula, chorda_ex_literis(
        "\tfixum_census_duplex\tCOMPILATA\t\t\n", piscina));
    /* circulus bonus (M5b II.8): membra et vocans compilata */
    CREDO_CHORDA_CONTINET(tabula, chorda_ex_literis(
        "\tfixum_census_par\tCOMPILATA\t\t\n", piscina));
    CREDO_CHORDA_CONTINET(tabula, chorda_ex_literis(
        "\tfixum_census_impar\tCOMPILATA\t\t\n", piscina));
    CREDO_CHORDA_CONTINET(tabula, chorda_ex_literis(
        "\tfixum_census_vocans\tCOMPILATA\t\t\n", piscina));
    /* causa radicalis vocatae, non textus dorsi */
    CREDO_CHORDA_CONTINET(tabula, chorda_ex_literis(
        "\tfixum_census_catena\tRECUSATA\t"
        "vocat $fixum_census_hospes interpretatum\t"
        "vocatum absens: census_hospes_absens\n", piscina));
    /* grex recusatus: radix causae INTERIORIS membri nominati, a
     * quocumque membro */
    CREDO_CHORDA_CONTINET(tabula, chorda_ex_literis(
        "\tfixum_census_gyrus_a\tRECUSATA\t"
        "circulus: $fixum_census_gyrus_b recusatum: "
        "vocat $census_hospes_absens: aedificatum deest\t"
        "vocatum absens: census_hospes_absens\n", piscina));
    CREDO_CHORDA_CONTINET(tabula, chorda_ex_literis(
        "\tfixum_census_gyrus_b\tRECUSATA\t"
        "circulus: $fixum_census_gyrus_b recusatum: "
        "vocat $census_hospes_absens: aedificatum deest\t"
        "vocatum absens: census_hospes_absens\n", piscina));
    CREDO_CHORDA_CONTINET(tabula, chorda_ex_literis(
        "\tfixum_census_rota_a\tRECUSATA\t"
        "circulus: $fixum_census_rota_b recusatum: "
        "dorsum: aedificatum interpretis solius\t"
        "dorsum: aedificatum interpretis solius\n", piscina));
    CREDO_CHORDA_CONTINET(tabula, chorda_ex_literis(
        "\tfixum_census_hospes\tRECUSATA\t"
        "vocat $census_hospes_absens: aedificatum deest\t"
        "vocatum absens: census_hospes_absens\n", piscina));

    /* -minimum: 45.4% infra XLVI (exitus I), non infra XLV */
    infra[ZEPHYRUM]  = "officina/census_nativus.sh";
    infra[I]         = "-fons";
    infra[II]        = "officina/probationes/fixa/nativum/census.c";
    infra[III]       = "-minimum";
    infra[IV]        = "46";
    infra[V]         = NIHIL;
    r                = _censum_currere(piscina, infra);
    CREDO_AEQUALIS_I32(r.codex_exitus, I);
    CREDO_CHORDA_CONTINET(r.effusio, chorda_ex_literis(
        "=== CENSUS NATIVUS: 5 compilatae | 6 recusatae / 11",
        piscina));
    memcpy(supra, infra, magnitudo(infra));
    supra[IV]  = "45";
    r          = _censum_currere(piscina, supra);
    CREDO_AEQUALIS_I32(r.codex_exitus, ZEPHYRUM);
}

/* optio ignota et -minimum sine numero: exitus II ante mundum */
interior vacuum
_sectio_census_usus (
    CredoContextus* c)
{
               Piscina* piscina = c->piscina;
     ProcessusResultus  r;
    constans character* ignota[] = {
        "officina/census_nativus.sh", "-ignotum", NIHIL
    };
    constans character* sine_numero[] = {
        "officina/census_nativus.sh", "-minimum", "multum", NIHIL
    };

    r = _censum_currere(piscina, ignota);
    CREDO_AEQUALIS_I32(r.codex_exitus, II);
    CREDO_CHORDA_CONTINET(r.erratum,
        chorda_ex_literis("optio ignota: -ignotum", piscina));
    r = _censum_currere(piscina, sine_numero);
    CREDO_AEQUALIS_I32(r.codex_exitus, II);
}

/* mundus totus (idem ac cursoris): forma summae, K supra VII milia,
 * tabula K lineas habet, numeri summae congruunt */
interior vacuum
_sectio_census_mundi (
    CredoContextus* c)
{
               Piscina* piscina  = c->piscina;
    constans character* area     = credo_area(c);
             character  via[DXII];
             character  summa[CCLVI];
                chorda  tabula;
                chorda  signum;
     ProcessusResultus  r;
    constans character* argumenta[IV];
                   s32  locus;
               integer  compilatae  = ZEPHYRUM;
               integer  recusatae   = ZEPHYRUM;
               integer  omnes       = ZEPHYRUM;

    sprintf(via, "%s/mundus.tsv", area);
    argumenta[ZEPHYRUM]  = "officina/census_nativus.sh";
    argumenta[I]         = "-tsv";
    argumenta[II]        = via;
    argumenta[III]       = NIHIL;
    r                    = _censum_currere(piscina, argumenta);
    CREDO_VERUM(r.successus);
    CREDO_AEQUALIS_I32(r.codex_exitus, ZEPHYRUM);
    signum  = chorda_ex_literis("=== CENSUS NATIVUS: ", piscina);
    locus   = (s32)chorda_invenire_index(r.effusio, signum);
    CREDO_NECESSE(locus >= ZEPHYRUM);
    CREDO_NECESSE(r.effusio.mensura - (i32)locus < CCLVI);
    memcpy(summa, r.effusio.datum + locus,
        (memoriae_index)(r.effusio.mensura - (i32)locus));
    summa[r.effusio.mensura - (i32)locus] = '\0';
    CREDO_AEQUALIS_I32((i32)sscanf(summa,
        "=== CENSUS NATIVUS: %d compilatae | %d recusatae / %d",
        &compilatae, &recusatae, &omnes), III);
    CREDO_VERUM(omnes > 7000);
    CREDO_VERUM(compilatae + recusatae == omnes);
    CREDO_VERUM(compilatae > ZEPHYRUM && recusatae > ZEPHYRUM);
    tabula = filum_legere_totum(via, piscina);
    CREDO_AEQUALIS_I32((i32)chorda_numerare_occurrentia(tabula,
        chorda_ex_literis("\n", piscina)), (i32)omnes);
    CREDO_AEQUALIS_I32((i32)chorda_numerare_occurrentia(tabula,
        chorda_ex_literis("\tCOMPILATA\t", piscina)),
        (i32)compilatae);
}

/* M5b II.10: porta 'census-nativus' (officina/census_porta.sh) -
 * pars nativa infra minimum plagulae fixae cadere non potest. Hic
 * contra mundum fixi (45.4%) cum plagula minimi temporaria; plagula
 * vera contra mundum totum est porta ipsa. */
interior ProcessusResultus
_portam_census_currere (
                Piscina* piscina,
     constans character* via_minimi)
{
    constans character* argumenta[VI];

    argumenta[ZEPHYRUM]  = "officina/census_porta.sh";
    argumenta[I]         = "-minimum-via";
    argumenta[II]        = via_minimi;
    argumenta[III]       = "-fons";
    argumenta[IV]        = "officina/probationes/fixa/nativum/census.c";
    argumenta[V]         = NIHIL;
    redde _censum_currere(piscina, argumenta);
}

interior vacuum
_sectio_census_porta (
    CredoContextus* c)
{
              Piscina* piscina = c->piscina;
            character  via[DXII];
            character  absens[DXII];
    ProcessusResultus  r;

    sprintf(via, "%s/minimum.txt", credo_area(c));
    sprintf(absens, "%s/nulla.txt", credo_area(c));

    /* minimum supra partem: INFRA, exitus I */
    CREDO_VERUM(filum_scribere_literis(via, "46\n"));
    r = _portam_census_currere(piscina, via);
    CREDO_AEQUALIS_I32(r.codex_exitus, I);
    CREDO_CHORDA_CONTINET(r.effusio, chorda_ex_literis(
        "PORTA CENSUS: 45.4% nativae, minimum 46% - INFRA\n",
        piscina));

    /* minimum infra partem (commentarium licet): sana, exitus 0 */
    CREDO_VERUM(filum_scribere_literis(via,
        "# commentarium\n45\n"));
    r = _portam_census_currere(piscina, via);
    CREDO_VERUM(r.successus);
    CREDO_AEQUALIS_I32(r.codex_exitus, ZEPHYRUM);
    CREDO_CHORDA_CONTINET(r.effusio, chorda_ex_literis(
        "PORTA CENSUS: 45.4% nativae, minimum 45% - sana\n",
        piscina));

    /* plagula minimi vitiosa NUMQUAM minimum nullum est: sine
     * numero, numerus non integer, numeri duo, absens - exitus II */
    CREDO_VERUM(filum_scribere_literis(via, "# solum\n"));
    r = _portam_census_currere(piscina, via);
    CREDO_AEQUALIS_I32(r.codex_exitus, II);
    CREDO_CHORDA_CONTINET(r.erratum, chorda_ex_literis(
        "plagula minimi vitiosa", piscina));
    CREDO_VERUM(filum_scribere_literis(via, "multum\n"));
    r = _portam_census_currere(piscina, via);
    CREDO_AEQUALIS_I32(r.codex_exitus, II);
    CREDO_VERUM(filum_scribere_literis(via, "45\n46\n"));
    r = _portam_census_currere(piscina, via);
    CREDO_AEQUALIS_I32(r.codex_exitus, II);
    r = _portam_census_currere(piscina, absens);
    CREDO_AEQUALIS_I32(r.codex_exitus, II);
    CREDO_CHORDA_CONTINET(r.erratum, chorda_ex_literis(
        "plagula minimi vitiosa", piscina));
}

/* M5 T10: onera mensurae (fixa/nativum) per lanceatorem. -fons cum
 * -plagulae = plagula data ET plagulae lib/ nominatae; -tempus lineam
 * '[tempus  cursus N us  compilatio M us]' in stderr addit. Fructus
 * contra oraculum (clang, extra arborem computatum) et inter se. */
interior vacuum
_sectio_onera (
    CredoContextus* c)
{
               Piscina* piscina = c->piscina;
    constans character* fasti[] = {
        "officina/interpretare.sh", "-fons",
        "officina/probationes/fixa/nativum/fasti_ansa.c",
        "-plagulae", "fasti", "-tempus", "fixum_fasti_ansa", "2400",
        NIHIL
    };
    constans character* fasti_nativa[] = {
        "officina/interpretare.sh", "-fons",
        "officina/probationes/fixa/nativum/fasti_ansa.c",
        "-plagulae", "fasti", "-tempus", "-nativum",
        "fixum_fasti_ansa", "2400", NIHIL
    };
    constans character* integer_i[] = {
        "officina/interpretare.sh", "-fons",
        "officina/probationes/fixa/nativum/nucleus_integer.c",
        "-tempus", "fixum_nucleus_integer", "1000", NIHIL
    };
    constans character* integer_n[] = {
        "officina/interpretare.sh", "-fons",
        "officina/probationes/fixa/nativum/nucleus_integer.c",
        "-tempus", "-nativum", "fixum_nucleus_integer", "1000", NIHIL
    };
    constans character* memoria_i[] = {
        "officina/interpretare.sh", "-fons",
        "officina/probationes/fixa/nativum/nucleus_memoria.c",
        "-tempus", "fixum_nucleus_memoria", "256", NIHIL
    };
    constans character* memoria_n[] = {
        "officina/interpretare.sh", "-fons",
        "officina/probationes/fixa/nativum/nucleus_memoria.c",
        "-tempus", "-nativum", "fixum_nucleus_memoria", "256", NIHIL
    };
    constans character** cursus[VI];
    constans character*  exspectata[VI];
    constans character*  compilatae[VI];
                   s32   k;

    cursus[ZEPHYRUM]  = fasti;
    cursus[I]         = fasti_nativa;
    cursus[II]        = integer_i;
    cursus[III]       = integer_n;
    cursus[IV]        = memoria_i;
    cursus[V]         = memoria_n;
    /* 2400 / 4 - 24 + 6 */
    exspectata[ZEPHYRUM]  = "582\n";
    exspectata[I]         = "582\n";
    exspectata[II]        = "3953324939\n";
    exspectata[III]       = "3953324939\n";
    exspectata[IV]        = "1369013061\n";
    exspectata[V]         = "1369013061\n";
    compilatae[ZEPHYRUM]  = NIHIL;
    compilatae[I]         = "nativum: fixum_fasti_ansa compilata";
    compilatae[II]        = NIHIL;
    compilatae[III]       = "nativum: fixum_nucleus_integer compilata";
    compilatae[IV]        = NIHIL;
    compilatae[V]         = "nativum: fixum_nucleus_memoria compilata";

    per (k = ZEPHYRUM; k < VI; k++)
    {
        ProcessusResultus r = _interpretare_currere(piscina,
            cursus[k]);

        CREDO_VERUM(r.successus);
        CREDO_AEQUALIS_I32(r.codex_exitus, ZEPHYRUM);
        CREDO_VERUM(chorda_aequalis_literis(r.effusio, exspectata[k]));
        CREDO_CHORDA_CONTINET(r.erratum,
            chorda_ex_literis("[tempus  cursus ", piscina));
        CREDO_CHORDA_CONTINET(r.erratum,
            chorda_ex_literis(" us  compilatio ", piscina));
        CREDO_CHORDA_CONTINET(r.erratum,
            chorda_ex_literis("[BENE", piscina));
        si (compilatae[k] != NIHIL)
        {
            CREDO_CHORDA_CONTINET(r.erratum,
                chorda_ex_literis(compilatae[k], piscina));
            /* compilatio vere mensa */
            CREDO_FALSUM(chorda_continet(r.erratum,
                chorda_ex_literis("compilatio 0 us]", piscina)));
            /* nativa: involucrum solum interpretatum manet */
            CREDO_CHORDA_CONTINET(r.erratum,
                chorda_ex_literis("[BENE  3 instructiones]", piscina));
        }
        alioquin
        {
            CREDO_CHORDA_CONTINET(r.erratum,
                chorda_ex_literis("compilatio 0 us]", piscina));
            /* cursus interpretatus vere mensus (milia
             * instructionum: numquam 0 us) */
            CREDO_FALSUM(chorda_continet(r.erratum,
                chorda_ex_literis("cursus 0 us", piscina)));
        }
    }
    /* plagula data ET fasti.c (et fasti_fontes.c): plus quam unus */
    {
        ProcessusResultus r = _interpretare_currere(piscina, fasti);

        CREDO_FALSUM(chorda_continet(r.erratum,
            chorda_ex_literis("mundus: 1 moduli", piscina)));
    }
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "colloquium scriptum", _sectio_colloquium, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "interpretare sine plagulis", _sectio_interpretare, NIHIL, NIHIL,
        NIHIL, NIHIL },
    { "interpretare fasti", _sectio_fasti, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "cursor sola", _sectio_cursor_sola, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "cursor plagula", _sectio_cursor_plagula, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "cursor proles", _sectio_cursor_proles, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "cursor decipula", _sectio_cursor_decipula, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "cursor plagula absens", _sectio_cursor_plagula_absens, NIHIL,
        NIHIL, NIHIL, NIHIL },
    { "cursor credo processus", _sectio_cursor_credo_processus, NIHIL,
        NIHIL, NIHIL, NIHIL },
    { "cursor sigillum", _sectio_cursor_sigillum, NIHIL, NIHIL, NIHIL,
      NIHIL },
    { "cursor vendor", _sectio_cursor_vendor, NIHIL, NIHIL, NIHIL,
      NIHIL },
    { "cursor porta", _sectio_cursor_porta, NIHIL, NIHIL, NIHIL,
      NIHIL },
    { "cursor porta sana", _sectio_cursor_porta_sana, NIHIL, NIHIL,
      NIHIL, NIHIL },
    { "cursor porta effusio", _sectio_cursor_porta_effusio, NIHIL,
      NIHIL, NIHIL, NIHIL },
    { "cursor datum absens", _sectio_cursor_datum_absens, NIHIL,
        NIHIL, NIHIL, NIHIL },
    { "cursor optio ignota", _sectio_cursor_optio_ignota, NIHIL,
        NIHIL, NIHIL, NIHIL },
    { "cursor sine tecto", _sectio_cursor_tectum, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "interpretare mundus totus", _sectio_interpretare_totus, NIHIL,
        NIHIL, NIHIL, NIHIL },
    { "vindex imago", _sectio_vindex, NIHIL, NIHIL, NIHIL, NIHIL },
    /* signum 'nativum' (M6 I.5): sectio codicem nativum in hospite
     * EXSEQUITUR ("nativum: <f> compilata") - extra arm64 cursor eam
     * omittit et numerat (index operis gradus 2). Census nativus
     * infra signum NON fert: codicem emittit, non exsequitur */
    { "interpretare -nativum", _sectio_interpretare_nativum, NIHIL,
        NIHIL, "nativum", NIHIL },
    { "fasti nativa", _sectio_fasti_nativa, NIHIL, NIHIL, "nativum",
        NIHIL },
    { "valor ingens", _sectio_valor_ingens, NIHIL, NIHIL, "nativum",
        NIHIL },
    { "productum et summa", _sectio_productum_summa, NIHIL, NIHIL,
        "nativum", NIHIL },
    { "angusta", _sectio_angusta, NIHIL, NIHIL, "nativum", NIHIL },
    { "circulus", _sectio_circulus, NIHIL, NIHIL, "nativum", NIHIL },
    { "census nativus fixi", _sectio_census_fixi, NIHIL, NIHIL,
        NIHIL, NIHIL },
    { "census nativus usus", _sectio_census_usus, NIHIL, NIHIL,
        NIHIL, NIHIL },
    { "census nativus mundi", _sectio_census_mundi, NIHIL, NIHIL,
        NIHIL, NIHIL },
    { "census porta", _sectio_census_porta, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "onera mensurae", _sectio_onera, NIHIL, NIHIL, "nativum",
        NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("officina_lanceatores", SECTIONES);
}
