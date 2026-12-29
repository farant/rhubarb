/* probatio_officina_tabula_cursus.c - cursus plenus Windows
 * (officina M6 2b.5): officina/cursor_windows.sh et
 * officina/tabula_cursus.sh.
 *
 * Scripta in omni hospite POSIX hic probantur (in Windows suita
 * omittitur: lanceator .sh per CreateProcessA non currit; ibi cursus
 * ipse testis est). Programmata nativa ficta sunt scripta bash nomine
 * '.exe' - forma directorii eadem quam tools/windows/probationes.sh
 * relinquit.
 *
 * Probat:
 *   - classes tabulae: PRAETERIIT (PAR, DISPAR, NONDETERMINISTA,
 *     SINE_NATIVA), causae primae, CUSTOS, TEMPUS, VERSUS_DEEST;
 *   - causae primae numeratae et ordinatae;
 *   - captura: stdout solum, sine custode credonis, bis, sub termino;
 *   - cursus verus per interpretem: terminus nominatur, proximum
 *     programma currit;
 *   - index transitus (-transitus): suita quae non iam par praeterit
 *     REGRESSA nominatur, exitus 1. */

#include "latina.h"
#include "piscina.h"
#include "chorda.h"
#include "processus.h"
#include "credo.h"
#include "filum.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* aedificatio frigida interpretis tempus eget */
#define MORA_AEDIFICATIONIS 600000

interior constans character*
_radix (vacuum)
{
    constans character* radix = getenv("RHUBARB_RADIX");

    redde radix != NIHIL ? radix : ".";
}

/* mandatum testae ex radice; "$A" = area sectionis */
interior ProcessusResultus
_testam_currere (
        CredoContextus* c,
    constans character* mandatum)
{
     ProcessusOptiones  optiones;
             character  textus[4096];
    constans character* argumenta[IV];

    sprintf(textus, "A='%s'; %s", credo_area(c), mandatum);
    argumenta[ZEPHYRUM]  = "/bin/bash";
    argumenta[I]         = "-c";
    argumenta[II]        = textus;
    argumenta[III]       = NIHIL;
    memset(&optiones, ZEPHYRUM, magnitudo(ProcessusOptiones));
    optiones.directorium = _radix();
    redde processus_exsequi_cum(argumenta, &optiones,
        MORA_AEDIFICATIONIS, c->piscina);
}

#define CONTINET(textus, pars) \
    CREDO_CHORDA_CONTINET((textus), \
        chorda_ex_literis((pars), c->piscina))

/* ---- tabula ---- */

/* opus fictum: S n = suita n cum versu tabulae; N = status nativus */
#define OPUS_FICTUM \
    "mkdir -p $A/o/int $A/n; : > $A/o/index.txt; " \
    "S () { echo \"p/$1.c\" >> $A/o/index.txt; " \
    "printf '%s' \"$3\" > $A/o/int/$1.out; " \
    "{ echo 'garritus suitae'; [ -z \"$2\" ] || " \
    "printf '%-44s %s\\r\\n' \"p/$1.c\" \"$2\"; echo; " \
    "echo '=== TABULA: 1 ==='; } > $A/o/int/$1.err; }; " \
    "N () { echo \"$2\" > $A/n/$1.status; " \
    "[ -z \"${3+x}\" ] || printf '%s' \"$3\" > $A/n/$1.stdout; }; "

interior vacuum
_sectio_tabula_classes (
    CredoContextus* c)
{
    ProcessusResultus r = _testam_currere(c, OPUS_FICTUM
        "S par 'PRAETERIIT  5 ms  9 instr' $'x\\n'; "
        "N par CAPTA $'x\\r\\n'; "
        "S dispar 'PRAETERIIT  5 ms  9 instr' a; N dispar CAPTA b; "
        "S vaga 'PRAETERIIT  5 ms  9 instr' a; "
        "N vaga NONDETERMINISTA; "
        "S sola 'PRAETERIIT  5 ms  9 instr' a; "
        "S mala 'EXITUS 3  5 ms' a; N mala 'FRACTA 3'; "
        "S lenta 'TEMPUS (>60s)' a; N lenta CAPTA b; "
        "S muta '' a; "
        "S onus 'ONUS RECUSATUM (fons (x) vendoris)' a; "
        "S probatio_credo 'EXITUS 1  5 ms' a; "
        "./officina/tabula_cursus.sh $A/o $A/n; e=$?; "
        "cat $A/o/tabula.txt; exit $e");

    CREDO_AEQUALIS_I32(r.codex_exitus, ZEPHYRUM);
    /* suita, classis, collatio, status nativus, causa */
    CONTINET(r.effusio, "par\tPRAETERIIT\tPAR\tCAPTA\t-\n");
    CONTINET(r.effusio, "dispar\tPRAETERIIT\tDISPAR\tCAPTA\t-\n");
    CONTINET(r.effusio,
        "vaga\tPRAETERIIT\tNONDETERMINISTA\tNONDETERMINISTA\t-\n");
    CONTINET(r.effusio, "sola\tPRAETERIIT\tSINE_NATIVA\tDEEST\t-\n");
    CONTINET(r.effusio, "mala\tEXITUS\t-\tFRACTA\t3\n");
    CONTINET(r.effusio, "lenta\tTEMPUS\t-\tCAPTA\t>60s\n");
    CONTINET(r.effusio, "muta\tVERSUS_DEEST\t-\tDEEST\t-\n");
    CONTINET(r.effusio,
        "onus\tONUS_RECUSATUM\t-\tDEEST\tfons (x) vendoris\n");
    CONTINET(r.effusio, "probatio_credo\tCUSTOS\t-\tDEEST\tEXITUS 1\n");
    /* summa: omnes suitae numerantur, nulla tacite cadit */
    CONTINET(r.effusio, "CURSUS: 9 suitae | 4 praeterierunt "
        "(1 par, 1 dispar, 1 nondeterminista, 1 sine nativa)");
    CONTINET(r.effusio, "sine fructu nativo: 4");
}

interior vacuum
_sectio_causae_primae (
    CredoContextus* c)
{
    ProcessusResultus r = _testam_currere(c, OPUS_FICTUM
        "S a 'DECIPULA (decipula vocata: tan)  1 ms' ''; "
        "S b 'SISTERE (forma localis ignota)  2 ms' ''; "
        "S d 'DECIPULA (decipula vocata: tan)  345 ms' ''; "
        "S e 'EXITUS 1  2 ms' ''; S f 'TEMPUS (>60s)' ''; "
        "S probatio_memoria_custodita "
        "'SISTERE (forma localis ignota)  2 ms' ''; "
        "./officina/tabula_cursus.sh $A/o $A/n > /dev/null || exit 9; "
        "cat $A/o/causae.txt");

    CREDO_AEQUALIS_I32(r.codex_exitus, ZEPHYRUM);
    /* frequentior prima; exitus, tempus et custos causae non sunt */
    CREDO_VERUM(chorda_aequalis_literis(r.effusio,
        "2\tDECIPULA\tdecipula vocata: tan\n"
        "1\tSISTERE\tforma localis ignota\n"));
}

/* ---- captura nativa ---- */

#define PORTA_FICTA \
    "P=$A/porta; mkdir -p $P/exe; : > $P/summa.txt; " \
    "X () { mkdir -p $P/exe/$1; echo \"$1 VIRIDIS\" >> $P/summa.txt; " \
    "printf '#!/bin/bash\\n%s\\n' \"$2\" > $P/exe/$1/$1.exe; " \
    "chmod +x $P/exe/$1/$1.exe; }; "

interior vacuum
_sectio_captare (
    CredoContextus* c)
{
    ProcessusResultus r = _testam_currere(c, PORTA_FICTA
        "X constans 'echo \"modus $CREDO_ISOLATIO\"; echo err >&2'; "
        "X vaga 'echo \"$$\"'; "
        "X mala 'echo x; exit 3'; "
        "X lenta 'echo x; sleep 30'; "
        "echo 'rubra FRACTA 7' >> $P/summa.txt; "
        "echo 'absens NON_AEDIFICATA nexus: fork' >> $P/summa.txt; "
        "mkdir $A/n; echo vetus > $A/n/mala.stdout; "
        "echo CAPTA > $A/n/aliena.status; "
        "./officina/cursor_windows.sh -captare -mora 2 -porta $P "
        "-nativa $A/n || exit 9; cd $A/n; "
        "grep -H . *.status; grep -H . *.stdout");

    CREDO_AEQUALIS_I32(r.codex_exitus, ZEPHYRUM);
    CONTINET(r.effusio, "constans.status:CAPTA\n");
    CONTINET(r.effusio, "vaga.status:NONDETERMINISTA\n");
    CONTINET(r.effusio, "mala.status:FRACTA 3\n");
    CONTINET(r.effusio, "lenta.status:TEMPUS\n");
    CONTINET(r.effusio, "rubra.status:FRACTA 7\n");
    CONTINET(r.effusio, "absens.status:NON_AEDIFICATA\n");
    /* stdout solum (sine stderr), credo sine custode */
    CONTINET(r.effusio, "constans.stdout:modus intra\n");
    CREDO_FALSUM(chorda_continet(r.effusio,
        chorda_ex_literis("stdout:err", c->piscina)));
    /* effusio vetus suitae non captae tollitur; suita extra summam
     * (porta partialis) intacta manet */
    CREDO_FALSUM(chorda_continet(r.effusio,
        chorda_ex_literis("stdout:vetus", c->piscina)));
    CONTINET(r.effusio, "aliena.status:CAPTA\n");
    CONTINET(r.effusio, "CAPTARE: 1 captae | 1 nondeterministae | "
        "1 ultra terminum | 2 fractae | 1 non aedificatae");
}

interior vacuum
_sectio_captare_sine_porta (
    CredoContextus* c)
{
    ProcessusResultus r = _testam_currere(c,
        "./officina/cursor_windows.sh -captare -porta $A/nulla "
        "-nativa $A/n");

    CREDO_AEQUALIS_I32(r.codex_exitus, II);
    CONTINET(r.erratum, "tools/windows/probationes.sh");
}

/* ---- cursus verus ---- */

interior vacuum
_sectio_cursus (
    CredoContextus* c)
{
    ProcessusResultus r = _testam_currere(c,
        "mkdir $A/n; F () { printf '%s\\n' \"$2\" > $A/$1.c; "
        "echo $A/$1.c >> $A/index.txt; }; "
        "F salve $'#include <stdio.h>\\n"
        "int main(void) { printf(\"salve\\\\n\"); return 0; }'; "
        "F gyrus 'int main(void) { volatile int n = 0; "
        "for (;;) { n = n + 1; } return 0; }'; "
        "F tres 'int main(void) { return 3; }'; "
        "echo CAPTA > $A/n/salve.status; "
        "echo salve > $A/n/salve.stdout; "
        "mkdir -p $A/o/int; echo x > $A/o/int/vetus.err; "
        "./officina/cursor_windows.sh -mora 5 -index $A/index.txt "
        "-opus $A/o -nativa $A/n || exit 9; "
        "cat $A/o/tabula.txt; ls $A/o/int");

    CREDO_AEQUALIS_I32(r.codex_exitus, ZEPHYRUM);
    CONTINET(r.effusio, "salve\tPRAETERIIT\tPAR\tCAPTA\t-\n");
    CONTINET(r.effusio, "gyrus\tTEMPUS\t-\tDEEST\t>5s\n");
    CONTINET(r.effusio, "tres\tEXITUS\t-\tDEEST\t3\n");
    CONTINET(r.effusio, "CURSUS: 3 suitae");
    CREDO_FALSUM(chorda_continet(r.effusio,
        chorda_ex_literis("vetus.err", c->piscina)));
}

/* suitae indicis quae PRAETERIERUNT PAR transeunt; ceterae nomine
 * cum causa dicuntur, etiam sine effusione nativa */
#define INDEX_FICTUS \
    "mkdir $A/n; F () { printf '%s\\n' \"$2\" > $A/$1.c; " \
    "echo $A/$1.c >> $A/index.txt; }; " \
    "echo '# commentarium' > $A/index.txt; " \
    "F bona 'int main(void) { return 0; }'; " \
    "echo CAPTA > $A/n/bona.status; : > $A/n/bona.stdout; "

#define TRANSITUM_CURRERE \
    "./officina/cursor_windows.sh -transitus -index $A/index.txt " \
    "-opus $A/o -nativa $A/n"

interior vacuum
_sectio_transitus (
    CredoContextus* c)
{
    ProcessusResultus r = _testam_currere(c, INDEX_FICTUS
        TRANSITUM_CURRERE);

    CREDO_AEQUALIS_I32(r.codex_exitus, ZEPHYRUM);
    CONTINET(r.effusio, "TRANSITUS WINDOWS: 1 sanae | 0 regressae / 1");

    r = _testam_currere(c,
        "rm -rf $A/n $A/o; " INDEX_FICTUS
        "F tres 'int main(void) { return 3; }'; "
        "F alia 'int main(void) { return 0; }'; "
        "echo CAPTA > $A/n/alia.status; echo x > $A/n/alia.stdout; "
        "F sola 'int main(void) { return 0; }'; "
        "echo $A/nulla.c >> $A/index.txt; "
        TRANSITUM_CURRERE);
    CREDO_AEQUALIS_I32(r.codex_exitus, I);
    CONTINET(r.effusio, "REGRESSA tres: EXITUS 3\n");
    CONTINET(r.effusio, "REGRESSA alia: PRAETERIIT DISPAR\n");
    CONTINET(r.effusio, "REGRESSA sola: PRAETERIIT SINE_NATIVA\n");
    CONTINET(r.effusio, "REGRESSA nulla: ");
    CONTINET(r.effusio, "TRANSITUS WINDOWS: 1 sanae | 4 regressae / 5");

    r = _testam_currere(c,
        "./officina/cursor_windows.sh -transitus -index $A/nullus.txt");
    CREDO_AEQUALIS_I32(r.codex_exitus, II);
    CONTINET(r.erratum, "index deest");
}

interior vacuum
_sectio_optiones (
    CredoContextus* c)
{
    ProcessusResultus r = _testam_currere(c,
        "./officina/cursor_windows.sh -census");

    CREDO_AEQUALIS_I32(r.codex_exitus, II);
    CONTINET(r.erratum, "optio non sustinetur: -census");
    r = _testam_currere(c, "./officina/cursor_windows.sh -mora sex");
    CREDO_AEQUALIS_I32(r.codex_exitus, II);
    CONTINET(r.erratum, "-mora numerum poscit");
    r = _testam_currere(c,
        "./officina/cursor_windows.sh -index $A/nullus.txt");
    CREDO_AEQUALIS_I32(r.codex_exitus, II);
    CONTINET(r.erratum, "index deest");
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "tabula classes", _sectio_tabula_classes, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "causae primae", _sectio_causae_primae, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "captare", _sectio_captare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "captare sine porta", _sectio_captare_sine_porta, NIHIL, NIHIL,
        NIHIL, NIHIL },
    { "cursus", _sectio_cursus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "transitus", _sectio_transitus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "optiones", _sectio_optiones, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("officina_tabula_cursus", SECTIONES);
}
