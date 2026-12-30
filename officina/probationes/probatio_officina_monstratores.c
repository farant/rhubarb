/* probatio_officina_monstratores.c - aedificata monstratores probant
 * (M5b II.7b)
 *
 * Monstrator aedificato traditus probatur UT lectio aut scriptura
 * interpretata eorundem octetorum: malus = halitus nominatus
 * (VITIUM), numquam ruina hospitis. TABULA omnia aedificata
 * enumerat: quodque aut in PROBATA (cum generibus argumentorum) aut
 * in SINE_MONSTRATORIBUS stat - aedificatum novum sine declaratione
 * suitam frangit.
 *
 * Genera argumentorum (signum unum per argumentum):
 *   S catena lecta          s catena, NIHIL licet
 *   D sedes octetorum       p sedes verbi, NIHIL licet
 *   t structura, NIHIL licet
 *   q sedes verbi, NIHIL licet, sed vocatio SANA hospitis solius est
 *     (aedificata Windows): NIHIL non curritur, extra regionem sic
 *   n i64 8    k s32 8    i s32 10    z i64 0
 *   e ansa 2 (stderr)       h ansa ex tmpfile
 *   . variadicum (finis)                                         */

#include "postulata_posix.h"
#include "officina_machinula.h"
#include "officina_medulla_textus.h"
#include "credo.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TEXTUS_CAPACITAS  ((memoriae_index)262144)
#define SEDES_MAGNITUDO   256
#define VIA_EXTRA         "/nulla/officina_monstratores"
#define AMBITUS_TITULUS   "RHUBARB_PROBA_MONSTRATORUM"
#define AMBITUS_ABSENS    "RHUBARB_PROBA_MONSTRATORUM_ABSENS"
#define NUNTIUS_NULLUS    "memoria: monstrator nullus/humilis"
#define NUNTIUS_EXTRA     "memoria: extra regionem"

nomen structura {
    constans character* titulus;
    constans character* reditus;
    constans character* argumenta;
} AedificatumProbatum;

hic_manens constans AedificatumProbatum PROBATA[] = {
    { "strlen", "i64", "S" },
    { "strcpy", "i64", "DS" },
    { "memcpy", "i64", "DDn" },
    { "memset", "i64", "Din" },
    { "memcmp", "s32", "DDn" },
    { "printf", "s32", "S." },
    { "fprintf", "s32", "eS." },
    { "snprintf", "s32", "DnS." },
    { "sprintf", "s32", "DS." },
    { "strcmp", "s32", "SS" },
    { "strncmp", "s32", "SSn" },
    { "strchr", "i64", "Si" },
    { "strstr", "i64", "SS" },
    { "strncpy", "i64", "DSn" },
    { "memmove", "i64", "DDn" },
    { "atoi", "s32", "S" },
    { "atof", "f64", "S" },
    { "strtod", "f64", "Sp" },
    { "strtol", "i64", "Spi" },
    { "strtoul", "i64", "Spi" },
    { "time", "i64", "p" },
    { "fopen", "i64", "SS" },
    { "fread", "i64", "Dnnh" },
    { "fwrite", "i64", "Dnne" },
    { "fgets", "i64", "Dkh" },
    { "remove", "s32", "S" },
    { "rename", "s32", "SS" },
    { "stat", "s32", "SD" },
    { "mkdir", "s32", "Si" },
    { "getcwd", "i64", "Dn" },
#ifndef _WIN32
    { "gettimeofday", "s32", "tz" },
#endif /* !_WIN32 */
    { "localtime", "i64", "D" },
    { "unlink", "s32", "S" },
    { "getenv", "i64", "S" },
    { "setjmp", "s32", "D" },
    { "longjmp", "s32", "Di" },
#ifndef _WIN32
    { "lstat", "s32", "SD" },
    { "opendir", "i64", "S" },
#endif /* !_WIN32 */
    { "rmdir", "s32", "S" },
#ifndef _WIN32
    { "symlink", "s32", "SS" },
    { "setenv", "s32", "SSi" },
    { "unsetenv", "s32", "S" },
    { "waitpid", "s32", "ipi" },
    { "nanosleep", "s32", "Dt" },
#endif /* !_WIN32 */
    { "memchr", "i64", "Din" },
    { "strcat", "i64", "DS" },
    { "strrchr", "i64", "Si" },
    { "fputs", "s32", "Se" },
    { "open", "s32", "Si." },
    { "read", "i64", "iDn" },
    { "write", "i64", "iDn" },
#ifndef _WIN32
    { "pipe", "s32", "D" },
    { "poll", "s32", "Dki" },
#endif /* !_WIN32 */
    { "chmod", "s32", "Si" },
    { "system", "s32", "s" },
    { "qsort", "s32", "Dnnz" },
    { "sscanf", "s32", "SS." },
#ifndef _WIN32
    { "clock_gettime", "s32", "iD" },
#endif /* !_WIN32 */
    { "strncat", "i64", "DSn" },
    { "strpbrk", "i64", "SS" },
    { "strspn", "i64", "SS" },
    { "_systema_assertio_fracta", "s32", "SSi" }
};

#define PROBATA_NUMERUS \
    ((s32)(magnitudo(PROBATA) / magnitudo(PROBATA[ZEPHYRUM])))

/* M6 2b.3: aedificata Windows sola. Lineae eorum in omni hospite
 * stant et sub tabula "windows" probantur: monstrator malus ANTE
 * vocationem hospitis sistit, ergo probatio in omni hospite currit. */
hic_manens constans AedificatumProbatum PROBATA_WINDOWS[] = {
    { "_open", "s32", "Si." },
    { "_write", "s32", "iDn" },
    { "_chmod", "s32", "Si" },
    { "_mkdir", "s32", "S" },
    { "_rmdir", "s32", "S" },
    { "_getcwd", "i64", "Dn" },
    { "FindFirstFileA", "i64", "SD" },
    { "FindNextFileA", "s32", "nD" },
    { "GetFileAttributesA", "s32", "S" },
    { "GetFileAttributesExA", "s32", "SzD" },
    { "GetFullPathNameA", "s32", "SnDq" },
    { "DeleteFileA", "s32", "S" },
    { "MoveFileExA", "s32", "SSi" },
    { "RemoveDirectoryA", "s32", "S" },
    { "SetFileAttributesA", "s32", "Si" },
    /* M6 2b.4: credo sine custode */
    { "GetSystemTimeAsFileTime", "s32", "D" },
    { "CreateDirectoryA", "s32", "Sq" },
    { "GetProcessMemoryInfo", "s32", "nDn" },
    { "_putenv_s", "s32", "SS" },
    /* M6 2b.6: numerator pulsuum */
    { "QueryPerformanceCounter", "s32", "D" },
    { "QueryPerformanceFrequency", "s32", "D" },
    /* M6 2b.6: processus alii */
    { "QueryUnbiasedInterruptTime", "s32", "D" },
    { "GetSystemDirectoryA", "s32", "Dn" },
    { "_stricmp", "s32", "SS" },
    { "CreatePipe", "s32", "DDqi" },
    { "CreateFileA", "i64", "Siiqiiz" },
    { "ReadFile", "s32", "nDnDz" },
    { "PeekNamedPipe", "s32", "nqnqqq" },
    { "GetExitCodeProcess", "s32", "nD" },
    { "GetProcessTimes", "s32", "nDDDD" },
    { "CreateJobObjectA", "i64", "qq" },
    { "SetInformationJobObject", "s32", "niDn" },
    { "QueryInformationJobObject", "s32", "niDnq" },
    { "InitializeProcThreadAttributeList", "s32", "qiiD" },
    { "UpdateProcThreadAttribute", "s32", "DinDnqq" },
    { "DeleteProcThreadAttributeList", "s32", "D" },
    { "CreateProcessA", "s32", "qqqqiiqqDD" },
    { "BCryptGenRandom", "s32", "zDni" }
};

#define PROBATA_WINDOWS_NUMERUS \
    ((s32)(magnitudo(PROBATA_WINDOWS) \
        / magnitudo(PROBATA_WINDOWS[ZEPHYRUM])))

/* Windows sola sine monstratoribus (numeri, ansae quas machinula
 * ipsa in catena sua quaerit) */
hic_manens constans character* constans SINE_WINDOWS[] = {
    "_close", "_lseek", "_commit", "_locking", "GetLastError", "Sleep",
    "FindClose", "GetCurrentProcessId", "GetCurrentProcess",
    "CloseHandle", "SetHandleInformation", "WaitForSingleObject",
    "OpenProcess", "TerminateProcess", "ResumeThread",
    "AssignProcessToJobObject", "TerminateJobObject"
};

#define SINE_WINDOWS_NUMERUS \
    ((s32)(magnitudo(SINE_WINDOWS) / magnitudo(SINE_WINDOWS[ZEPHYRUM])))

/* nullum monstratorem hospiti tradunt: numeri, ansae (per tabulam
 * ansarum solutae), aut monstratores quos regio ipsa validat (free,
 * realloc, readdir, closedir) */
hic_manens constans character* constans SINE_MONSTRATORIBUS[] = {
    "malloc", "free", "realloc", "fabs", "exit", "fclose", "fseek",
    "ftell", "fputc", "fflush", "setbuf", "feof", "labs", "abs",
    "rewind", "srand", "rand", "acos",
    "asin", "tan", "tanh",
        "isalpha", "isdigit",
        "islower",
    "isupper", "isspace", "iscntrl", "tolower", "toupper", "sin", "cos",
    "sqrt", "floor", "pow", "fmod", "ldexp", "clock", "getpid",
    "_exit", "exp", "ceil", "fgetc", "close", "dup2", "calloc",
    "ungetc", "tmpfile", "log", "log10", "atan2", "ferror", "strerror",
    "porta hospitis"   /* argumenta hospes per machinulam probat */
#ifndef _WIN32
    /* in Windows absunt (tabula aedificatorum: '#ifndef _WIN32') */
, "readdir", "closedir", "fork", "kill", "WIFEXITED",
    "WIFSIGNALED", "WTERMSIG", "WEXITSTATUS", "fcntl", "fsync"
#endif /* !_WIN32 */
};

#define SINE_NUMERUS \
    ((s32)(magnitudo(SINE_MONSTRATORIBUS) \
        / magnitudo(SINE_MONSTRATORIBUS[ZEPHYRUM])))

#define TEXTUS_STATICUS \
    "functio $sana () -> s32\n" \
    "@initium:\n" \
    "    redde 42\n" \
    "\n" \
    "functio $forma_catenae () -> s32\n" \
    "@initium:\n" \
    "    %f = locus $forma_s\n" \
    "    %q = locus $malus\n" \
    "    %p = legere.i64 %q\n" \
    "    %r = vocare.s32 $printf, i64 %f, i64 %p\n" \
    "    redde 0\n" \
    "\n" \
    "functio $nihil_octetorum () -> s32\n" \
    "@initium:\n" \
    "    %q = locus $malus\n" \
    "    %p = legere.i64 %q\n" \
    "    %b = locus $bona\n" \
    "    %r = vocare.i64 $memcpy, i64 %p, i64 %p, i64 0\n" \
    "    %r = vocare.i64 $memmove, i64 %p, i64 %p, i64 0\n" \
    "    %r = vocare.i64 $memset, i64 %p, s32 0, i64 0\n" \
    "    %s = vocare.s32 $memcmp, i64 %p, i64 %p, i64 0\n" \
    "    %r = vocare.i64 $memchr, i64 %p, s32 10, i64 0\n" \
    "    %r = vocare.i64 $strncpy, i64 %p, i64 %p, i64 0\n" \
    "    %s = vocare.s32 $strncmp, i64 %p, i64 %p, i64 0\n" \
    "    %r = vocare.i64 $fwrite, i64 %p, i64 8, i64 0, i64 2\n" \
    "    %s = vocare.s32 $snprintf, i64 %p, i64 0, i64 %b\n" \
    "    redde %s\n" \
    "\n" \
    "functio $finis_extra_impletio () -> s32\n" \
    "@initium:\n" \
    "    %d = locus $sedes\n" \
    "    %r = vocare.i64 $memset, i64 %d, s32 0, i64 1099511627776\n" \
    "    redde 0\n" \
    "\n" \
    "functio $finis_extra_exscriptio () -> s32\n" \
    "@initium:\n" \
    "    %d = locus $sedes\n" \
    "    %r = vocare.i64 $memcpy, i64 %d, i64 %d, i64 1099511627776\n" \
    "    redde 0\n" \
    "\n" \
    "functio $finis_revolutus () -> s32\n" \
    "@initium:\n" \
    "    %d = locus $sedes\n" \
    "    %r = vocare.i64 $memset, i64 %d, s32 0, i64 -1\n" \
    "    redde 0\n" \
    "\n" \
    "functio $capacitas_ingens () -> s32\n" \
    "@initium:\n" \
    "    %d = locus $sedes\n" \
    "    %b = locus $bona\n" \
    "    %s = vocare.s32 $snprintf, i64 %d, i64 1099511627776, " \
    "i64 %b\n" \
    "    %c = legere.i8 %d\n" \
    "    %s = addere.s32 %s, %c\n" \
    "    redde %s\n" \
    "\n" \
    "functio $lectio_superfluens () -> s32\n" \
    "@initium:\n" \
    "    %d = locus $sedes\n" \
    "    %h = vocare.i64 $tmpfile\n" \
    "    %r = vocare.i64 $fread, i64 %d, i64 4611686018427387904, " \
    "i64 4, i64 %h\n" \
    "    redde 0\n" \
    "\n" \
    "functio $scriptio_superfluens () -> s32\n" \
    "@initium:\n" \
    "    %d = locus $sedes\n" \
    "    %r = vocare.i64 $fwrite, i64 %d, i64 4611686018427387904, " \
    "i64 4, i64 2\n" \
    "    redde 0\n" \
    "\n" \
    "functio $ambitus_legit () -> s32\n" \
    "@initium:\n" \
    "    %n = locus $titulus_ambitus\n" \
    "    %v = vocare.i64 $getenv, i64 %n\n" \
    "    %c = legere.i8 %v\n" \
    "    redde %c\n" \
    "\n" \
    "functio $ambitus_longitudo () -> s32\n" \
    "@initium:\n" \
    "    %n = locus $titulus_ambitus\n" \
    "    %v = vocare.i64 $getenv, i64 %n\n" \
    "    %l = vocare.i64 $strlen, i64 %v\n" \
    "    redde %l\n" \
    "\n" \
    "functio $ambitus_idem () -> s32\n" \
    "@initium:\n" \
    "    %n = locus $titulus_ambitus\n" \
    "    %v = vocare.i64 $getenv, i64 %n\n" \
    "    %w = vocare.i64 $getenv, i64 %n\n" \
    "    %z = aequalis.i64 %v, %w\n" \
    "    redde %z\n" \
    "\n" \
    "functio $ambitus_absens () -> s32\n" \
    "@initium:\n" \
    "    %n = locus $titulus_absens\n" \
    "    %v = vocare.i64 $getenv, i64 %n\n" \
    "    %z = aequalis.i64 %v, 0\n" \
    "    redde %z\n" \
    "\n" \
    "functio $nuntius_erroris () -> s32\n" \
    "@initium:\n" \
    "    %v = vocare.i64 $strerror, s32 2\n" \
    "    %w = vocare.i64 $strerror, s32 13\n" \
    "    %c = legere.i8 %v\n" \
    "    redde %c\n" \
    "\n" \
    "functio $nuntius_erroris_idem () -> s32\n" \
    "@initium:\n" \
    "    %v = vocare.i64 $strerror, s32 2\n" \
    "    %w = vocare.i64 $strerror, s32 2\n" \
    "    %z = aequalis.i64 %v, %w\n" \
    "    redde %z\n" \
    "\n" \
    "functio $tempus_locale () -> s32\n" \
    "@initium:\n" \
    "    %t = arca 8, 8\n" \
    "    scribere.i64 %t, 1000000000\n" \
    "    %r = vocare.i64 $localtime, i64 %t\n" \
    "    %p = addere.i64 %r, 20\n" \
    "    %y = legere.s32 %p\n" \
    "    redde %y\n" \
    "\n"

interior chorda
_ch (
    constans character* literis)
{
    chorda c;
    unio { constans character* c; i8* m; } u;

    u.c        = literis;
    c.datum    = u.m;
    c.mensura  = (i32)strlen(literis);
    redde c;
}

interior b32
_genus_monstratoris (
    character genus)
{
    redde (b32)(   genus == 'S' || genus == 's' || genus == 'D'
                || genus == 'p' || genus == 't' || genus == 'q');
}

interior b32
_nihil_licet (
    character genus)
{
    redde (b32)(genus == 's' || genus == 'p' || genus == 't');
}

interior constans character*
_typus_generis (
    character genus)
{
    redde (genus == 'i' || genus == 'k') ? "s32" : "i64";
}

/* 'datum $titulus' cum octetis (literae aut zephyra si NIHIL) */
interior character*
_datum_addere (
             character* cursor,
    constans character* titulus,
    constans character* literae,
        memoriae_index  magnitudo_octetorum,
                   s32  ordinatio)
{
    memoriae_index k;

    cursor += sprintf(cursor, "datum $%s magnitudo %lu ordinatio %d\n",
        titulus, (unsigned long)magnitudo_octetorum, (int)ordinatio);
    per (k = ZEPHYRUM; k < magnitudo_octetorum; k++)
    {
        si (k % XVI == ZEPHYRUM)
        {
            cursor += sprintf(cursor, "%s    octeti",
                (k > ZEPHYRUM) ? "\n" : "");
        }
        cursor += sprintf(cursor, " %02x",
            (literae != NIHIL)
                ? (unsigned)(insignatus character)literae[k] : 0U);
    }
    cursor += sprintf(cursor, "\n\n");
    redde cursor;
}

/* functio $t_<ordo>_<positio>: aedificatum vocat, argumento
 * <positio> ex $malus lecto, ceteris sanis */
interior character*
_functionem_struere (
                       character* cursor,
    constans AedificatumProbatum* tabula,
                             s32  ordo,
                             s32  positio)
{
    constans AedificatumProbatum* p = &tabula[ordo];
                             s32  k;

    cursor += sprintf(cursor, "functio $t_%d_%d () -> s32\n@initium:\n",
        (int)ordo, (int)positio);
    per (k = ZEPHYRUM;
        p->argumenta[k] != '\0' && p->argumenta[k] != '.'; k++)
    {
        character genus = p->argumenta[k];

        si (k == positio)
        {
            cursor += sprintf(cursor, "    %%q = locus $malus\n"
                "    %%a%d = legere.i64 %%q\n", (int)k);
            perge;
        }
        commutatio (genus)
        {
        casus 'S':
        casus 's':
            cursor += sprintf(cursor, "    %%a%d = locus $bona\n",
                (int)k);
            frange;
        casus 'D':
        casus 'p':
        casus 't':
        casus 'q':
            cursor += sprintf(cursor, "    %%a%d = locus $sedes\n",
                (int)k);
            frange;
        casus 'n':
            cursor += sprintf(cursor, "    %%a%d = movere.i64 8\n",
                (int)k);
            frange;
        casus 'k':
            cursor += sprintf(cursor, "    %%a%d = movere.s32 8\n",
                (int)k);
            frange;
        casus 'i':
            cursor += sprintf(cursor, "    %%a%d = movere.s32 10\n",
                (int)k);
            frange;
        casus 'e':
            cursor += sprintf(cursor, "    %%a%d = movere.i64 2\n",
                (int)k);
            frange;
        casus 'h':
            cursor += sprintf(cursor,
                "    %%a%d = vocare.i64 $tmpfile\n", (int)k);
            frange;
        ordinarius:
            cursor += sprintf(cursor, "    %%a%d = movere.i64 0\n",
                (int)k);
            frange;
        }
    }
    cursor += sprintf(cursor, "    %%r = vocare.%s $%s", p->reditus,
        p->titulus);
    per (k = ZEPHYRUM;
        p->argumenta[k] != '\0' && p->argumenta[k] != '.'; k++)
    {
        cursor += sprintf(cursor, ", %s %%a%d",
            _typus_generis(p->argumenta[k]), (int)k);
    }
    cursor += sprintf(cursor, "\n    redde 0\n\n");
    redde cursor;
}

interior vacuum
_textum_struere (
                       character* textus,
    constans AedificatumProbatum* tabula,
                             s32  numerus,
                             b32  plenus)
{
    character  sedes[SEDES_MAGNITUDO];
    character* cursor = textus;
          s32  ordo;
          s32  k;

    cursor += sprintf(cursor, "modulus \"monstratores.medulla\"\n\n");
    per (ordo = ZEPHYRUM; ordo < numerus; ordo++)
    {
        constans AedificatumProbatum* p = &tabula[ordo];

        cursor += sprintf(cursor, "externum $%s (", p->titulus);
        per (k = ZEPHYRUM; p->argumenta[k] != '\0'; k++)
        {
            cursor += sprintf(cursor, "%s%s",
                (k > ZEPHYRUM) ? ", " : "",
                (p->argumenta[k] == '.')
                    ? "..." : _typus_generis(p->argumenta[k]));
        }
        cursor += sprintf(cursor, ") -> %s\n", p->reditus);
    }
    si (plenus)
    {
        cursor += sprintf(cursor, "externum $tmpfile () -> i64\n");
        cursor += sprintf(cursor, "externum $strerror (s32) -> i64\n");
    }
    cursor += sprintf(cursor, "\n");
    per (ordo = ZEPHYRUM; ordo < numerus; ordo++)
    {
        per (k = ZEPHYRUM; tabula[ordo].argumenta[k] != '\0'; k++)
        {
            si (_genus_monstratoris(tabula[ordo].argumenta[k]))
            {
                cursor = _functionem_struere(cursor, tabula, ordo, k);
            }
        }
    }
    si (plenus)
    {
        cursor += sprintf(cursor, "%s", TEXTUS_STATICUS);
    }
    alioquin
    {
        cursor += sprintf(cursor,
            "functio $sana () -> s32\n@initium:\n    redde 42\n\n");
    }
    memset(sedes, ZEPHYRUM, magnitudo(sedes));
    cursor = _datum_addere(cursor, "bona", "abc", IV, I);
    cursor = _datum_addere(cursor, "forma_s", "%s", III, I);
    cursor = _datum_addere(cursor, "titulus_ambitus", AMBITUS_TITULUS,
        magnitudo(AMBITUS_TITULUS), I);
    cursor = _datum_addere(cursor, "titulus_absens", AMBITUS_ABSENS,
        magnitudo(AMBITUS_ABSENS), I);
    cursor = _datum_addere(cursor, "sedes", NIHIL, SEDES_MAGNITUDO,
        VIII);
    cursor = _datum_addere(cursor, "malus", NIHIL, VIII, VIII);
    (vacuum)cursor;
}

/* machinula super textum generatum, custodia regionis posita;
 * *malus_out = sedes verbi ex quo functiones monstratorem legunt */
interior Machinula*
_machinulam_tabulae_parare (
                  CredoContextus*  c,
    constans AedificatumProbatum*  tabula,
                             s32   numerus,
                             b32   plenus,
                           Regio** regio_out,
                             i64** malus_out)
{
               i32  linea_erroris = ZEPHYRUM;
         character* textus = piscina_allocare(c->piscina,
             TEXTUS_CAPACITAS);
    MedullaModulus* modulus;
             Regio* regio;
           Conexio* conexio;

    si (textus == NIHIL)
    {
        redde NIHIL;
    }
    _textum_struere(textus, tabula, numerus, plenus);
    si (strlen(textus) >= TEXTUS_CAPACITAS)
    {
        redde NIHIL;
    }
    modulus = medulla_textum_legere(c->piscina, _ch(textus),
        &linea_erroris);
    si (modulus == NIHIL)
    {
        imprimere("FRACTA lectio (linea %d)\n", (int)linea_erroris);
        redde NIHIL;
    }
    regio    = regio_generare(c->piscina);
    conexio  = conexio_creare(c->piscina, regio);
    si (   !conexio_modulum_addere(conexio, modulus)
        || !conexio_nectere(conexio))
    {
        redde NIHIL;
    }
    regio_custodiam_ponere(regio, VERUM);
    *regio_out = regio;
    *malus_out = conexio_sedes_quaerere(conexio, _ch("malus"));
    redde machinula_creare(c->piscina, conexio, regio);
}

interior Machinula*
_machinulam_parare (
    CredoContextus*  c,
             Regio** regio_out,
               i64** malus_out)
{
    redde _machinulam_tabulae_parare(c, PROBATA, PROBATA_NUMERUS,
        VERUM, regio_out, malus_out);
}

/* halitus VITIUM cum nuntio exacto, et machinula postea currit */
interior vacuum
_vitium_probare (
              Machinula* machinula,
    constans character* functio,
    constans character* modus,
    constans character* nuntius)
{
    MachinulaExitus exitus = machinula_currere(machinula,
        _ch(functio));

    si (   exitus.genus != MACHINULA_VITIUM
        || !chorda_aequalis_literis(exitus.nuntius, nuntius))
    {
        imprimere("DISPAR %s (%s): genus %d (%.*s)\n", functio, modus,
            (int)exitus.genus, (int)exitus.nuntius.mensura,
            (constans character*)exitus.nuntius.datum);
    }
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_VITIUM);
    CREDO_VERUM (chorda_aequalis_literis(exitus.nuntius, nuntius));
    exitus = machinula_currere(machinula, _ch("sana"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
    CREDO_VERUM (exitus.codex == (s64)XLII);
}


/* ==================================================
 * PROBARE: tabula omnia aedificata tegit
 * ================================================== */

interior vacuum
_sectio_tabula_plena (
    CredoContextus* c)
{
    s32 numerus = ZEPHYRUM;
    s32 k;

    (vacuum)c;
#ifdef _WIN32
    imprimere("OMISSA: XXI aedificata POSIX (gettimeofday, lstat, "
        "opendir, readdir, closedir, symlink, setenv, unsetenv, fork, "
        "waitpid, kill, nanosleep, WIFEXITED, WIFSIGNALED, WTERMSIG, "
        "WEXITSTATUS, pipe, fcntl, poll, clock_gettime, fsync): in "
        "Windows absunt\n");
#endif
    dum (machinula_aedificatum_titulus(numerus) != NIHIL)
    {
        constans character* titulus =
            machinula_aedificatum_titulus(numerus);
                       s32 inventa = ZEPHYRUM;

        per (k = ZEPHYRUM; k < PROBATA_NUMERUS; k++)
        {
            si (strcmp(PROBATA[k].titulus, titulus) == ZEPHYRUM)
            {
                inventa++;
            }
        }
        per (k = ZEPHYRUM; k < SINE_NUMERUS; k++)
        {
            si (strcmp(SINE_MONSTRATORIBUS[k], titulus) == ZEPHYRUM)
            {
                inventa++;
            }
        }
        per (k = ZEPHYRUM; k < PROBATA_WINDOWS_NUMERUS; k++)
        {
            si (strcmp(PROBATA_WINDOWS[k].titulus, titulus) == ZEPHYRUM)
            {
                inventa++;
            }
        }
        per (k = ZEPHYRUM; k < SINE_WINDOWS_NUMERUS; k++)
        {
            si (strcmp(SINE_WINDOWS[k], titulus) == ZEPHYRUM)
            {
                inventa++;
            }
        }
        si (inventa != I)
        {
            imprimere("AEDIFICATUM %s: in tabulis %d (debet 1)\n",
                titulus, (int)inventa);
        }
        CREDO_AEQUALIS_S32 (inventa, I);
        numerus++;
    }
    CREDO_AEQUALIS_S32 (numerus, PROBATA_NUMERUS + SINE_NUMERUS
        + PROBATA_WINDOWS_NUMERUS + SINE_WINDOWS_NUMERUS);
    CREDO_VERUM (machinula_aedificatum_titulus(-I) == NIHIL);
    /* fructum in regionem exscribunt, ergo statum tangunt: NON pura
     * (codex nativus per pontem venit et monstratorem regionis
     * accipit) */
    CREDO_FALSUM (machinula_aedificatum_purum(
        machinula_aedificatum_quaerere(_ch("getenv"))));
    CREDO_FALSUM (machinula_aedificatum_purum(
        machinula_aedificatum_quaerere(_ch("localtime"))));
    per (k = ZEPHYRUM; k < PROBATA_NUMERUS; k++)
    {
        CREDO_VERUM (machinula_aedificatum_quaerere(
            _ch(PROBATA[k].titulus)) >= ZEPHYRUM);
    }
}


/* ==================================================
 * PROBARE: fructus hospitis in regione (getenv, localtime)
 * ================================================== */

interior vacuum
_sectio_fructus_hospitis (
    CredoContextus* c)
{
              Regio* regio = NIHIL;
                i64* malus = NIHIL;
          Machinula* machinula;
    MachinulaExitus  exitus;

    CREDO_NECESSE (setenv(AMBITUS_TITULUS, "valor", I) == ZEPHYRUM);
    (vacuum)unsetenv(AMBITUS_ABSENS);
    machinula = _machinulam_parare(c, &regio, &malus);
    CREDO_NECESSE_NON_NIHIL (machinula);

    /* valor legitur DIRECTE (custodia posita) et aedificato traditur */
    exitus = machinula_currere(machinula, _ch("ambitus_legit"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
    CREDO_VERUM (exitus.codex == (s64)'v');
    exitus = machinula_currere(machinula, _ch("ambitus_longitudo"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
    CREDO_VERUM (exitus.codex == (s64)V);
    /* valor immutatus: monstrator idem (nulla allocatio nova) */
    exitus = machinula_currere(machinula, _ch("ambitus_idem"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
    CREDO_VERUM (exitus.codex == (s64)I);
    exitus = machinula_currere(machinula, _ch("ambitus_absens"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
    CREDO_VERUM (exitus.codex == (s64)I);
    /* valor mutatus: lectio nova valorem novum videt */
    CREDO_NECESSE (setenv(AMBITUS_TITULUS, "alter", I) == ZEPHYRUM);
    exitus = machinula_currere(machinula, _ch("ambitus_legit"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
    CREDO_VERUM (exitus.codex == (s64)'a');

    /* strerror (M6 2b.6): textus in regione legibilis; nuntius prior
     * post alterum manet ("No such file or directory") */
    exitus = machinula_currere(machinula, _ch("nuntius_erroris"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
    CREDO_VERUM (exitus.codex == (s64)'N');
    exitus = machinula_currere(machinula, _ch("nuntius_erroris_idem"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
    CREDO_VERUM (exitus.codex == (s64)I);

    /* tm: annus 2001 (1000000000 s) in zona quavis = 101 */
    exitus = machinula_currere(machinula, _ch("tempus_locale"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
    CREDO_VERUM (exitus.codex == (s64)101);

    (vacuum)unsetenv(AMBITUS_TITULUS);
    regio_destruere(regio);
}


/* ==================================================
 * PROBARE: quisque monstrator cuiusque aedificati - nullus et
 * extra regionem
 * ================================================== */

interior vacuum
_monstratores_tabulae_probare (
                  CredoContextus* c,
    constans AedificatumProbatum* tabula,
                             s32  numerus,
                             b32  plenus)
{
          character  extra[LXIV];
          character  functio[XLVIII];
              Regio* regio = NIHIL;
                i64* malus = NIHIL;
          Machinula* machinula  = _machinulam_tabulae_parare(c,
              tabula, numerus, plenus, &regio, &malus);
    MachinulaExitus exitus;
                s32 ordo;
                s32 k;

    CREDO_NECESSE_NON_NIHIL (machinula);
    CREDO_NECESSE_NON_NIHIL (malus);
    per (ordo = ZEPHYRUM; ordo < numerus; ordo++)
    {
        per (k = ZEPHYRUM; tabula[ordo].argumenta[k] != '\0'; k++)
        {
            character genus = tabula[ordo].argumenta[k];

            si (!_genus_monstratoris(genus))
            {
                perge;
            }
            sprintf(functio, "t_%d_%d", (int)ordo, (int)k);

            /* NULLUS: halitus, nisi lex C NIHIL permittit */
            *malus = ZEPHYRUM;
            si (genus == 'q')
            {
                /* NIHIL licet, sed vocatio sana hospitis solius */
            }
            alioquin si (_nihil_licet(genus))
            {
                exitus = machinula_currere(machinula, _ch(functio));
                si (exitus.genus != MACHINULA_BENE)
                {
                    imprimere("DISPAR %s %s (nullus licitus): genus "
                        "%d (%.*s)\n", tabula[ordo].titulus, functio,
                        (int)exitus.genus, (int)exitus.nuntius.mensura,
                        (constans character*)exitus.nuntius.datum);
                }
                CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
            }
            alioquin
            {
                _vitium_probare(machinula, functio, "nullus",
                    NUNTIUS_NULLUS);
            }

            /* EXTRA REGIONEM: memoria hospitis vera, sed non
             * programmatis - semper halitus */
            strcpy(extra, VIA_EXTRA);
            *malus = (i64)(memoriae_index)extra;
            _vitium_probare(machinula, functio, "extra",
                NUNTIUS_EXTRA);
            CREDO_VERUM (strcmp(extra, VIA_EXTRA) == ZEPHYRUM);
        }
    }
    regio_destruere(regio);
}

interior vacuum
_sectio_monstratores_mali (
    CredoContextus* c)
{
    _monstratores_tabulae_probare(c, PROBATA, PROBATA_NUMERUS, VERUM);
}

/* M6 2b.3: aedificata Windows sub tabula "windows", in omni hospite */
interior vacuum
_sectio_monstratores_windows (
    CredoContextus* c)
{
    CREDO_NECESSE (machinula_tabulam_hospitis_ponere("windows"));
    _monstratores_tabulae_probare(c, PROBATA_WINDOWS,
        PROBATA_WINDOWS_NUMERUS, FALSUM);
    (vacuum)machinula_tabulam_hospitis_ponere(NIHIL);
}


/* ==================================================
 * PROBARE: fines et casus liciti
 * ================================================== */

interior vacuum
_sectio_fines (
    CredoContextus* c)
{
          character  extra[LXIV];
              Regio* regio      = NIHIL;
                i64* malus      = NIHIL;
          Machinula* machinula  = _machinulam_parare(c, &regio, &malus);
    MachinulaExitus  exitus;

    CREDO_NECESSE_NON_NIHIL (machinula);
    CREDO_NECESSE_NON_NIHIL (malus);

    /* numerus octetorum nullus: monstrator non tangitur, ne nullus
     * quidem (snprintf capacitatis 0 longitudinem reddit) */
    *malus = ZEPHYRUM;
    exitus = machinula_currere(machinula, _ch("nihil_octetorum"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
    CREDO_VERUM (exitus.codex == (s64)III);

    /* initium in regione, FINIS extra: ante scripturam ullam */
    _vitium_probare(machinula, "finis_extra_impletio", "finis",
        NUNTIUS_EXTRA);
    _vitium_probare(machinula, "finis_extra_exscriptio", "finis",
        NUNTIUS_EXTRA);

    /* numerus tantus ut inscriptio + numerus REVOLVATUR */
    _vitium_probare(machinula, "finis_revolutus", "finis",
        NUNTIUS_EXTRA);
    /* snprintf: octeti VERE scripti probantur (IV), non capacitas
     * declarata - 3 + 'a' */
    exitus = machinula_currere(machinula, _ch("capacitas_ingens"));
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
    CREDO_VERUM (exitus.codex == (s64)C);

    /* mensura * numerus superfluens: halitus nominatus */
    _vitium_probare(machinula, "lectio_superfluens", "superfluxus",
        "fread: mensura superfluens");
    _vitium_probare(machinula, "scriptio_superfluens", "superfluxus",
        "fwrite: mensura superfluens");

    /* %s cum monstratore extra regionem */
    strcpy(extra, VIA_EXTRA);
    *malus = (i64)(memoriae_index)extra;
    _vitium_probare(machinula, "forma_catenae", "extra",
        NUNTIUS_EXTRA);
    regio_destruere(regio);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "tabula plena", _sectio_tabula_plena, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "fructus hospitis in regione", _sectio_fructus_hospitis, NIHIL,
        NIHIL, NIHIL, NIHIL },
    { "fines et casus liciti", _sectio_fines, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "monstratores mali", _sectio_monstratores_mali, NIHIL, NIHIL,
        NIHIL, NIHIL },
    { "monstratores mali windows", _sectio_monstratores_windows, NIHIL,
        NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("officina_monstratores", SECTIONES);
}
