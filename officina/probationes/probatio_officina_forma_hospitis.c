/* probatio_officina_forma_hospitis.c - forma hospitis in officina
 * (M6 gradus 2, opus 3): demissio et indicium latitudinem longi ex
 * MAGNITUDINE typi eligunt, non ex nomine. Programmata parva sub
 * forma "windows" (longus IV octetorum) et sub formis LP64
 * demittuntur et in machinula currunt.
 *
 * Programmata caput systematis NON includunt: forma sola (silva
 * II.1) magnitudines dat, ergo forma et caput dissentire nequeunt.
 * Aedificata quae per 'long*' scribunt (sscanf "%ld") longum
 * HOSPITIS adhibent - forma aliena in hospite alio ad demissionem
 * et computationem puram valet, non ad talia; hic nulla vocantur. */

#include "officina_indicium.h"
#include "officina_demissio.h"
#include "officina_medulla_textus.h"
#include "officina_machinula.h"
#include "officina_regio.h"
#include "praeparator.h"
#include "filum.h"
#include "credo.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

nomen structura {
    constans character* titulus;
    constans character* fons;
                   s64  exitus_brevis;   /* longus IV (windows) */
                   s64  exitus_lp64;     /* longus VIII */
} CasusFormae;

hic_manens constans CasusFormae CASUS[] = {
    { "summa circumit",
      "int main(void) { long x = 2147483647; x = x + 1;"
      " return x < 0; }\n",
      I, ZEPHYRUM },
    { "insignatus circumit",
      "int main(void) { unsigned long u = 0; u = u - 1;"
      " return (u >> 16) == 65535; }\n",
      I, ZEPHYRUM },
    { "signum extenditur",
      "int main(void) { long v = -5; long long w = v;"
      " return w == -5; }\n",
      I, I },
    { "insignatus zephyro extenditur",
      "int main(void) { unsigned long u = 4294967295UL;"
      " unsigned long long w = u; return w == 4294967295ULL; }\n",
      I, I },
    { "forma structurae",
      "struct s { char c; long l; char d; };\n"
      "int main(void) { struct s a; return (int)sizeof(struct s) * 100"
      " + (int)((char*)&a.l - (char*)&a); }\n",
      1204, 2408 },
    { "gradus aciei",
      "int main(void) { long a[2];"
      " return (int)((char*)&a[1] - (char*)&a[0]); }\n",
      IV, VIII },
    { "sizeof et differentia manent",
      "int main(void) { char a[4]; return (int)sizeof(sizeof(int)) * 10"
      " + (int)sizeof(&a[3] - &a[0]); }\n",
      LXXXVIII, LXXXVIII },
    { "latitudo scripturae",
      "int main(void) { long a[2]; int* p; a[1] = 0; a[0] = -1;"
      " p = (int*)a; return p[1] == -1; }\n",
      ZEPHYRUM, I },
    { "parametrum et reditus",
      "long f(long a) { return a * 2; }\n"
      "int main(void) { long r = f(1073741824); return r < 0; }\n",
      I, ZEPHYRUM },
    { "signa mixta",
      "int main(void) { long l = -1; unsigned int u = 1;"
      " return l < u; }\n",
      ZEPHYRUM, I },
    { "index longus negativus",
      "int main(void) { int a[3]; int* p = &a[1]; long i = -1;"
      " a[0] = 7; a[1] = 0; a[2] = 0; return p[i]; }\n",
      VII, VII },
    { "index longus insignatus",
      "int main(void) { int a[3]; unsigned long i = 2;"
      " a[0] = 0; a[1] = 0; a[2] = 9; return a[i] + *(a + i); }\n",
      XVIII, XVIII },
    { "divisio et dextrorsum signata",
      "int main(void) { long v = -2147483647 - 1;"
      " return (v / 2 == -1073741824) + (v >> 31 == -1) * 2; }\n",
      III, III }
};

#define CASUS_NUMERUS ((i32)(magnitudo(CASUS) / magnitudo(CASUS[0])))

/* fons primi casus etiam textu et indicio inspicitur */
#define FONS_INSPECTUS (CASUS[ZEPHYRUM].fons)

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
_continet (
                chorda  textus,
    constans character* quaesitum)
{
    i32 n = (i32)strlen(quaesitum);
    i32 k;

    per (k = ZEPHYRUM; k + n <= textus.mensura; k++)
    {
        si (memcmp(textus.datum + k, quaesitum, (memoriae_index)n)
            == ZEPHYRUM)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* via vera fistulae: parsura cum oraculo, analysis clausa (sub forma
 * hospitis POSITA), demissio. parsura et sem redduntur (indicium) */
interior MedullaModulus*
_demittere (
                Piscina*  piscina,
           SilvaPiscina*  piscina_silvae,
     constans character*  fons,
           SilvaParsura** parsura_out,
         SilvaSemantica** sem_out)
{
     SilvaOraculum* oraculum = silva_oraculum_creare(piscina_silvae);
      SilvaParsura* parsura  = silva_c89_parsare(piscina_silvae,
          "forma.c", fons, (i32)strlen(fons), oraculum);
    SilvaSemantica* sem;

    si (parsura == NIHIL || parsura->numerus_errorum != ZEPHYRUM)
    {
        redde NIHIL;
    }
    sem = silva_c89_semantica_analysare_clausa(piscina_silvae, parsura,
        NIHIL, oraculum, SILVA_CLAUSURA_ORDINARIA, NIHIL);
    si (sem == NIHIL)
    {
        redde NIHIL;
    }
    si (parsura_out != NIHIL)
    {
        *parsura_out = parsura;
    }
    si (sem_out != NIHIL)
    {
        *sem_out = sem;
    }
    redde demissio_currere(piscina, parsura, sem, _ch("forma.c"));
}

/* omnes casus sub forma posita: demittere, nectere, currere */
interior vacuum
_casus_currere (
    CredoContextus* c,
               b32  longus_brevis)
{
    SilvaPiscina* piscina_silvae = (SilvaPiscina*)c->datum;
             i32  i;

    si (piscina_silvae == NIHIL)
    {
        redde;   /* sine assertione: sectio VACUA, suita FRACTA */
    }
    per (i = ZEPHYRUM; i < CASUS_NUMERUS; i++)
    {
        MedullaModulus* modulus = _demittere(c->piscina, piscina_silvae,
            CASUS[i].fons, NIHIL, NIHIL);
                  Regio* regio;
                Conexio* conexio;
              Machinula* machinula;
        MachinulaExitus  exitus;
                    s64  expectatus = longus_brevis
                        ? CASUS[i].exitus_brevis : CASUS[i].exitus_lp64;

        imprimere("  casus: %s\n", CASUS[i].titulus);
        CREDO_NON_NIHIL (modulus);
        si (modulus == NIHIL)
        {
            perge;
        }
        CREDO_AEQUALIS_I32 ((i32)xar_numerus(modulus->causae),
            ZEPHYRUM);
        regio    = regio_generare(c->piscina);
        conexio  = conexio_creare(c->piscina, regio);
        CREDO_VERUM (   conexio_modulum_addere(conexio, modulus)
                     && conexio_nectere(conexio));
        machinula = machinula_creare(c->piscina, conexio, regio);
        CREDO_NON_NIHIL (machinula);
        si (machinula == NIHIL)
        {
            regio_destruere(regio);
            perge;
        }
        exitus = machinula_currere(machinula, _ch("main"));
        CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
        si (exitus.codex != expectatus)
        {
            imprimere("    codex %ld, expectatus %ld\n",
                (long)exitus.codex, (long)expectatus);
        }
        CREDO_VERUM (exitus.codex == expectatus);
        regio_destruere(regio);
    }
}

/* textus demissus et tabula indicii pro 'long x' primi casus */
interior vacuum
_tabulas_inspicere (
    CredoContextus* c,
               b32  longus_brevis)
{
           SilvaPiscina* piscina_silvae  = (SilvaPiscina*)c->datum;
     constans character* area            = credo_area(c);
           SilvaParsura* parsura         = NIHIL;
         SilvaSemantica* sem             = NIHIL;
         MedullaModulus* modulus;
       IndiciumScriptor* scriptor;
                  Regio* regio;
                Conexio* conexio;
         IndiciumLector* lector;
              character  via[DXII];
                 chorda  textus;

    si (piscina_silvae == NIHIL || area == NIHIL)
    {
        redde;
    }
    modulus = _demittere(c->piscina, piscina_silvae, FONS_INSPECTUS,
        &parsura, &sem);
    CREDO_NON_NIHIL (modulus);
    si (modulus == NIHIL)
    {
        redde;
    }
    /* textus: additio in latitudine longi */
    textus = medulla_textum_scribere(c->piscina, modulus);
    CREDO_VERUM (_continet(textus, longus_brevis ? "addere.s32"
                                                 : "addere.s64"));
    CREDO_VERUM (!_continet(textus, longus_brevis ? "addere.s64"
                                                  : "addere.s32"));

    /* indicium: variabile 'x' latitudinem longi fert */
    scriptor = indicium_scriptor_creare(c->piscina);
    CREDO_NON_NIHIL (scriptor);
    CREDO_VERUM (indicium_modulum_colligere(scriptor, modulus, parsura,
        sem));
    regio    = regio_generare(c->piscina);
    conexio  = conexio_creare(c->piscina, regio);
    CREDO_VERUM (   conexio_modulum_addere(conexio, modulus)
                 && conexio_nectere(conexio));
    sprintf(via, "%s/forma.indicium", area);
    CREDO_VERUM (indicium_scribere(scriptor, conexio, via));
    lector = indicium_aperire(c->piscina, via);
    CREDO_NON_NIHIL (lector);
    si (lector != NIHIL)
    {
        constans IndiciumVariabile* acies = NIHIL;
                               s32  functio =
                                   indicium_functionem_quaerere(lector,
                                       _ch("main"));
                               i32 numerus;
                               i32 k;
                               b32 inventum = FALSUM;

        CREDO_VERUM (functio >= ZEPHYRUM);
        numerus = indicium_variabilia_functionis(lector, (i32)functio,
            &acies);
        per (k = ZEPHYRUM; k < numerus; k++)
        {
            chorda t = indicium_chorda(lector, acies[k].titulus);

            si (t.mensura == I && t.datum[ZEPHYRUM] == (i8)'x')
            {
                inventum = VERUM;
                CREDO_AEQUALIS_S32 (acies[k].typus_medulla,
                    longus_brevis ? (s32)MEDULLA_TYPUS_S32
                                  : (s32)MEDULLA_TYPUS_S64);
            }
        }
        CREDO_VERUM (inventum);
    }
    regio_destruere(regio);
}

interior vacuum
_silvam_parare (
    CredoContextus* c)
{
    c->datum = silva_piscina_generare_dynamicum(
        "probatio_forma_hospitis_silva", 33554432);
    si (c->datum == NIHIL)
    {
        imprimere("FRACTA: piscina silvae\n");
    }
}

/* forma ad nativam redit: sectio sequens formam alienam non heredat */
interior vacuum
_silvam_purgare (
    CredoContextus* c)
{
    (vacuum)silva_c89_formam_hospitis_ponere(NIHIL);
    si (c->datum != NIHIL)
    {
        silva_piscina_destruere((SilvaPiscina*)c->datum);
    }
}


/* ==================================================
 * PROBARE: forma "windows" - longus IV octetorum
 * ================================================== */

interior vacuum
_sectio_windows (
    CredoContextus* c)
{
    CREDO_VERUM (silva_c89_formam_hospitis_ponere("windows"));
    _casus_currere(c, VERUM);
    _tabulas_inspicere(c, VERUM);
}


/* ==================================================
 * PROBARE: formae LP64 nominatae - responsa quae ante erant
 * ================================================== */

interior vacuum
_sectio_macos (
    CredoContextus* c)
{
    CREDO_VERUM (silva_c89_formam_hospitis_ponere("macos"));
    _casus_currere(c, FALSUM);
    _tabulas_inspicere(c, FALSUM);
}

interior vacuum
_sectio_linux (
    CredoContextus* c)
{
    CREDO_VERUM (silva_c89_formam_hospitis_ponere("linux"));
    _casus_currere(c, FALSUM);
    _tabulas_inspicere(c, FALSUM);
}


/* ==================================================
 * PROBARE: sine positione forma hospitis nativi valet
 * ================================================== */

interior vacuum
_sectio_nativa (
    CredoContextus* c)
{
    b32 curtus = strcmp(silva_lexicon_hospes_nativus(), "windows")
        == ZEPHYRUM;

    CREDO_VERUM (silva_c89_formam_hospitis_ponere(NIHIL));
    _casus_currere(c, curtus);
    _tabulas_inspicere(c, curtus);
}


/* ==================================================
 * PROBARE: tabula aedificatorum pro hospite (M6 II.5)
 * ================================================== */

/* XXI nomina POSIX quibus bibliotheca C Microsoft responsum non
 * habet (cl mensum): in Windows ABSUNT a tabula. */
hic_manens constans character* constans ABSENTIA_WINDOWS[] = {
    "fork", "waitpid", "kill", "WIFEXITED", "WIFSIGNALED", "WTERMSIG",
    "WEXITSTATUS", "pipe", "fcntl", "poll", "lstat", "symlink",
    "opendir", "readdir", "closedir", "setenv", "unsetenv",
    "nanosleep", "gettimeofday", "clock_gettime", "fsync"
};
#define ABSENTIA_NUMERUS \
    ((s32)(magnitudo(ABSENTIA_WINDOWS) \
        / magnitudo(ABSENTIA_WINDOWS[0])))

/* XII nomina POSIX quae bibliotheca Microsoft eodem nomine et sensu
 * fert: in Windows ADSUNT */
hic_manens constans character* constans PROPINQUA_WINDOWS[] = {
    "getcwd", "rmdir", "unlink", "getpid", "open", "close", "read",
    "write", "dup2", "chmod", "stat", "mkdir"
};
#define PROPINQUA_NUMERUS \
    ((s32)(magnitudo(PROPINQUA_WINDOWS) \
        / magnitudo(PROPINQUA_WINDOWS[0])))

/* LIV nomina Windows sola: bibliotheca C Microsoft (sub linea) et
 * Win32 pro plagulis et viis (M6 2b.3), sex quae credo sine custode
 * attingit (M6 2b.4), numerator pulsuum et processus alii (M6 2b.6).
 * In tabula "windows" ADSUNT, in tabula
 * POSIX celantur. */
hic_manens constans character* constans PROPRIA_WINDOWS[] = {
    "_open", "_close", "_write", "_lseek", "_commit", "_locking",
    "_chmod", "_mkdir", "_rmdir", "_getcwd", "FindFirstFileA",
    "FindNextFileA", "FindClose", "GetFileAttributesA",
    "GetFileAttributesExA", "GetFullPathNameA", "DeleteFileA",
    "MoveFileExA", "RemoveDirectoryA", "SetFileAttributesA",
    "GetLastError", "Sleep", "GetSystemTimeAsFileTime",
    "GetCurrentProcessId", "CreateDirectoryA", "GetCurrentProcess",
    "GetProcessMemoryInfo", "_putenv_s", "QueryPerformanceCounter",
    "QueryPerformanceFrequency",
    "QueryUnbiasedInterruptTime", "GetSystemDirectoryA", "_stricmp",
    "CloseHandle", "CreatePipe", "CreateFileA", "ReadFile",
    "PeekNamedPipe", "SetHandleInformation", "WaitForSingleObject",
    "GetExitCodeProcess", "GetProcessTimes", "OpenProcess",
    "TerminateProcess", "ResumeThread", "CreateJobObjectA",
    "SetInformationJobObject", "QueryInformationJobObject",
    "AssignProcessToJobObject", "TerminateJobObject",
    "InitializeProcThreadAttributeList", "UpdateProcThreadAttribute",
    "DeleteProcThreadAttributeList", "CreateProcessA",
    "BCryptGenRandom"
};
#define PROPRIA_NUMERUS \
    ((s32)(magnitudo(PROPRIA_WINDOWS) \
        / magnitudo(PROPRIA_WINDOWS[0])))

#define TABULA_PLENA_POSIX    125
#define TABULA_PLENA_WINDOWS \
    (TABULA_PLENA_POSIX - ABSENTIA_NUMERUS + PROPRIA_NUMERUS)

/* nomina quae tabula NUNC solvit (omnis linea titulum habet et per
 * titulum suum invenitur, nisi hospes positus eam celat) */
interior s32
_tabulam_numerare (vacuum)
{
    s32 numerus  = ZEPHYRUM;
    s32 visa     = ZEPHYRUM;

    dum (machinula_aedificatum_titulus(numerus) != NIHIL)
    {
        s32 index = machinula_aedificatum_quaerere(
            _ch(machinula_aedificatum_titulus(numerus)));

        si (index >= ZEPHYRUM)
        {
            CREDO_AEQUALIS_S32 (index, numerus);
            visa++;
        }
        numerus++;
    }
    redde visa;
}

interior vacuum
_tabulam_windows_probare (vacuum)
{
    s32 k;

    CREDO_AEQUALIS_S32 (_tabulam_numerare(), TABULA_PLENA_WINDOWS);
    per (k = ZEPHYRUM; k < ABSENTIA_NUMERUS; k++)
    {
        si (machinula_aedificatum_quaerere(_ch(ABSENTIA_WINDOWS[k]))
            >= ZEPHYRUM)
        {
            imprimere("  ADEST quod abesse debet: %s\n",
                ABSENTIA_WINDOWS[k]);
        }
        CREDO_VERUM (machinula_aedificatum_quaerere(
            _ch(ABSENTIA_WINDOWS[k])) < ZEPHYRUM);
    }
    per (k = ZEPHYRUM; k < PROPINQUA_NUMERUS; k++)
    {
        si (machinula_aedificatum_quaerere(_ch(PROPINQUA_WINDOWS[k]))
            < ZEPHYRUM)
        {
            imprimere("  ABEST quod adesse debet: %s\n",
                PROPINQUA_WINDOWS[k]);
        }
        CREDO_VERUM (machinula_aedificatum_quaerere(
            _ch(PROPINQUA_WINDOWS[k])) >= ZEPHYRUM);
    }
    per (k = ZEPHYRUM; k < PROPRIA_NUMERUS; k++)
    {
        si (machinula_aedificatum_quaerere(_ch(PROPRIA_WINDOWS[k]))
            < ZEPHYRUM)
        {
            imprimere("  ABEST nomen Windows: %s\n",
                PROPRIA_WINDOWS[k]);
        }
        CREDO_VERUM (machinula_aedificatum_quaerere(
            _ch(PROPRIA_WINDOWS[k])) >= ZEPHYRUM);
    }
    CREDO_VERUM (machinula_aedificatum_quaerere(_ch("malloc"))
        >= ZEPHYRUM);
    CREDO_VERUM (machinula_aedificatum_quaerere(_ch("longjmp"))
        >= ZEPHYRUM);
}

/* programma currit; genus exitus et nuntius redduntur */
interior MachinulaExitus
_programma_currere (
        CredoContextus* c,
    constans character* fons)
{
       SilvaPiscina* piscina_silvae = (SilvaPiscina*)c->datum;
     MedullaModulus* modulus;
              Regio* regio;
            Conexio* conexio;
          Machinula* machinula;
    MachinulaExitus  exitus;

    exitus.genus            = -I;
    exitus.codex            = ZEPHYRUM;
    exitus.nuntius.datum    = NIHIL;
    exitus.nuntius.mensura  = ZEPHYRUM;
    si (piscina_silvae == NIHIL)
    {
        redde exitus;
    }
    modulus = _demittere(c->piscina, piscina_silvae, fons, NIHIL,
        NIHIL);
    CREDO_NON_NIHIL (modulus);
    si (modulus == NIHIL)
    {
        redde exitus;
    }
    regio    = regio_generare(c->piscina);
    conexio  = conexio_creare(c->piscina, regio);
    CREDO_VERUM (   conexio_modulum_addere(conexio, modulus)
                 && conexio_nectere(conexio));
    machinula = machinula_creare(c->piscina, conexio, regio);
    CREDO_NON_NIHIL (machinula);
    si (machinula != NIHIL)
    {
        exitus = machinula_currere(machinula, _ch("main"));
        /* nuntius in piscina machinulae vivit: regio solvi potest */
    }
    regio_destruere(regio);
    redde exitus;
}

hic_manens constans character FONS_FORK_VOCAT[] =
    "int fork(void);\n"
    "int main(void) { return fork() + 7; }\n";
hic_manens constans character FONS_FORK_TENET[] =
    "int fork(void);\n"
    "int main(int argc, char** argv) { if (argc > 5) { return fork(); }"
    " return 41; }\n";
hic_manens constans character FONS_GETPID[] =
    "int getpid(void);\n"
    "int main(void) { return getpid() > 0; }\n";

/* Sub tabula "windows" (in omni hospite): nomen absens NECTITUR ut
 * decipula - programma quod id VOCAT nomine sistitur, programma quod
 * id solum TENET currit. In Windows vero tabula nativa eadem est. */
interior vacuum
_sectio_tabula (
    CredoContextus* c)
{
    MachinulaExitus exitus;
                b32 windows_nativus = strcmp(
                    silva_lexicon_hospes_nativus(), "windows")
                    == ZEPHYRUM;

    /* hospes ignotus recusatur, tabula non mutatur */
    CREDO_FALSUM (machinula_tabulam_hospitis_ponere("amiga"));

    /* tabula nativa plena */
    CREDO_VERUM (machinula_tabulam_hospitis_ponere(NIHIL));
    si (windows_nativus)
    {
        _tabulam_windows_probare();
        /* in Windows tabula POSIX non exstat: peti nequit */
        CREDO_FALSUM (machinula_tabulam_hospitis_ponere("linux"));
    }
    alioquin
    {
        CREDO_AEQUALIS_S32 (_tabulam_numerare(), TABULA_PLENA_POSIX);
        {
            s32 k;

            /* nomina Windows sola in tabula POSIX celantur */
            per (k = ZEPHYRUM; k < PROPRIA_NUMERUS; k++)
            {
                CREDO_VERUM (machinula_aedificatum_quaerere(
                    _ch(PROPRIA_WINDOWS[k])) < ZEPHYRUM);
            }
        }
        exitus = _programma_currere(c, FONS_FORK_TENET);
        CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
        CREDO_VERUM (exitus.codex == 41);
    }

    /* tabula windows, in omni hospite */
    CREDO_VERUM (machinula_tabulam_hospitis_ponere("windows"));
    _tabulam_windows_probare();

    exitus = _programma_currere(c, FONS_FORK_VOCAT);
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_DECIPULA);
    CREDO_VERUM (_continet(exitus.nuntius, "fork"));

    exitus = _programma_currere(c, FONS_FORK_TENET);
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
    CREDO_VERUM (exitus.codex == 41);

    exitus = _programma_currere(c, FONS_GETPID);
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
    CREDO_VERUM (exitus.codex == I);

    CREDO_VERUM (machinula_tabulam_hospitis_ponere(NIHIL));
}


/* ==================================================
 * PROBARE: capita systematis pro Windows (M6 II.6)
 * ================================================== */

/* Lexicon officinae pro hospite "windows" in OMNI hospite componitur
 * (C89 + POSIX, quodque cum supplemento suo) et programmata cum
 * capitibus contra id demittuntur. */
nomen structura {
     SilvaContextus* ctx;
       SilvaParsura* systema_parsura;
     SilvaSemantica* systema_semantica;
} LexiconWindows;

interior constans character*
_textum_componere (
        CredoContextus* c,
    constans character* via_communis,
    constans character* via_hospitis,
                   i32* mensura)
{
       chorda commune = filum_legere_totum(via_communis,
           c->piscina);
       chorda supplementum = filum_legere_totum(via_hospitis,
           c->piscina);
             character  causa[CCLVI];
    constans character* e;
                   i32  nondum = XCIX;

    *mensura = ZEPHYRUM;
    CREDO_VERUM (commune.mensura > ZEPHYRUM);
    CREDO_VERUM (supplementum.mensura > ZEPHYRUM);
    si (commune.mensura <= ZEPHYRUM || supplementum.mensura <= ZEPHYRUM)
    {
        redde NIHIL;
    }
    e = silva_lexicon_hospitis_componere((SilvaPiscina*)c->datum,
        (constans character*)commune.datum, (i32)commune.mensura,
        (constans character*)supplementum.datum,
        (i32)supplementum.mensura, mensura, &nondum, causa, CCLVI);
    si (e == NIHIL)
    {
        imprimere("  causa: %s\n", causa);
    }
    CREDO_NON_NIHIL (e);
    CREDO_VERUM (nondum == ZEPHYRUM);
    redde e;
}

interior b32
_lexicon_windows_parare (
    CredoContextus* c,
    LexiconWindows* lexicon)
{
           SilvaPiscina* piscina_silvae = (SilvaPiscina*)c->datum;
     constans character* iso;
     constans character* posix;
              character* systema;
                    i32  m_iso    = ZEPHYRUM;
                    i32  m_posix  = ZEPHYRUM;
                   long  mensura  = 0L;

    memset(lexicon, ZEPHYRUM, magnitudo(*lexicon));
    si (piscina_silvae == NIHIL)
    {
        redde FALSUM;
    }
    iso = _textum_componere(c, "silva/fontes/systema_c89.h",
        silva_lexicon_hospitis_via_c89("windows"), &m_iso);
    posix = _textum_componere(c, "silva/fontes/systema_posix.h",
        silva_lexicon_hospitis_via("windows"), &m_posix);
    si (iso == NIHIL || posix == NIHIL)
    {
        redde FALSUM;
    }
    systema = officina_lexicon_componere(c->piscina, iso, (long)m_iso,
        posix, (long)m_posix, &mensura);
    CREDO_NON_NIHIL (systema);
    si (systema == NIHIL)
    {
        redde FALSUM;
    }
    /* componere indicem pro hospite NATIVO posuit; hic hospes
     * "windows" nominatur, in omni hospite */
    demissio_capita_absentia_ex_lexico(posix, "windows");

    lexicon->ctx = silva_contextus_creare(piscina_silvae);
    CREDO_NON_NIHIL (lexicon->ctx);
    si (   lexicon->ctx == NIHIL
        || !silva_contextus_lexicon_addere(lexicon->ctx,
               "systema_c89.h", systema, (unsigned int)mensura))
    {
        redde FALSUM;
    }
    lexicon->systema_parsura = silva_c89_parsare(piscina_silvae,
        "systema_c89.h", systema, (unsigned int)mensura, NIHIL);
    CREDO_NON_NIHIL (lexicon->systema_parsura);
    si (lexicon->systema_parsura == NIHIL)
    {
        redde FALSUM;
    }
    /* textus Windows sub forma Windows SINE errore parsatur */
    CREDO_AEQUALIS_I32 ((i32)lexicon->systema_parsura->numerus_errorum,
        ZEPHYRUM);
    lexicon->systema_semantica = silva_c89_semantica_analysare(
        piscina_silvae, lexicon->systema_parsura);
    CREDO_NON_NIHIL (lexicon->systema_semantica);
    redde lexicon->systema_semantica != NIHIL;
}

/* programma cum capitibus contra lexicon Windows: demittere, nectere,
 * currere */
interior MachinulaExitus
_cum_capitibus_et_vexillis_currere (
           CredoContextus* c,
    constans LexiconWindows* lexicon,
       constans character* fons,
                      i32  vexilla)
{
       SilvaPiscina* piscina_silvae = (SilvaPiscina*)c->datum;
      SilvaOraculum* oraculum;
       SilvaParsura* parsura;
     SilvaSemantica* sem;
     MedullaModulus* modulus;
              Regio* regio;
            Conexio* conexio;
          Machinula* machinula;
    MachinulaExitus  exitus;

    exitus.genus            = -I;
    exitus.codex            = ZEPHYRUM;
    exitus.nuntius.datum    = NIHIL;
    exitus.nuntius.mensura  = ZEPHYRUM;

    oraculum = silva_oraculum_creare(piscina_silvae);
    si (oraculum != NIHIL)
    {
        (vacuum)silva_c89_semantica_oraculum_augere(
            lexicon->systema_semantica, oraculum);
    }
    parsura = silva_c89_parsare_cum_contextu(piscina_silvae,
        lexicon->ctx, "capita.c", fons, (unsigned int)strlen(fons),
        oraculum);
    CREDO_NON_NIHIL (parsura);
    si (parsura == NIHIL)
    {
        redde exitus;
    }
    si (parsura->numerus_errorum != ZEPHYRUM)
    {
        imprimere("  parsura: %d errores\n",
            (int)parsura->numerus_errorum);
    }
    CREDO_AEQUALIS_I32 ((i32)parsura->numerus_errorum, ZEPHYRUM);
    sem = silva_c89_semantica_analysare_clausa(piscina_silvae, parsura,
        lexicon->systema_parsura, oraculum, SILVA_CLAUSURA_ORDINARIA,
        NIHIL);
    CREDO_NON_NIHIL (sem);
    si (sem == NIHIL)
    {
        redde exitus;
    }
    modulus = demissio_currere(c->piscina, parsura, sem,
        _ch("capita.c"));
    CREDO_NON_NIHIL (modulus);
    si (modulus == NIHIL)
    {
        redde exitus;
    }
    regio    = regio_generare(c->piscina);
    conexio  = conexio_creare(c->piscina, regio);
    CREDO_VERUM (   conexio_modulum_addere(conexio, modulus)
                 && conexio_nectere(conexio));
    machinula = machinula_creare(c->piscina, conexio, regio);
    CREDO_NON_NIHIL (machinula);
    si (machinula != NIHIL)
    {
        machinula_recusationes_ponere(machinula, vexilla);
        exitus = machinula_currere(machinula, _ch("main"));
    }
    regio_destruere(regio);
    redde exitus;
}

interior MachinulaExitus
_cum_capitibus_currere (
             CredoContextus* c,
    constans LexiconWindows* lexicon,
         constans character* fons)
{
    redde _cum_capitibus_et_vexillis_currere(c, lexicon, fons,
        ZEPHYRUM);
}

/* valores et formae Windows ex capitibus: struct stat XLVIII octeti,
 * st_size ad XX, O_CREAT 256, ENAMETOOLONG 38, int64_t VIII */
hic_manens constans character FONS_VALORES[] =
    "#include <sys/stat.h>\n"
    "#include <fcntl.h>\n"
    "#include <errno.h>\n"
    "int main(void) {\n"
    "    struct stat s;\n"
    "    if (sizeof(s) != 48) { return 1; }\n"
    "    if ((char*)&s.st_size - (char*)&s != 20) { return 2; }\n"
    "    if (sizeof(s.st_size) != 4) { return 3; }\n"
    "    if ((char*)&s.st_mtime - (char*)&s != 32) { return 4; }\n"
    "    if (O_CREAT != 256 || O_TRUNC != 512) { return 5; }\n"
    "    if (ENAMETOOLONG != 38 || EAGAIN != 11) { return 6; }\n"
    "    if (sizeof(int64_t) != 8 || sizeof(intptr_t) != 8)"
    " { return 7; }\n"
    "    if (sizeof(long) != 4 || sizeof(size_t) != 8) { return 8; }\n"
    "    return 77;\n"
    "}\n";

hic_manens constans character FONS_PROPRIA[] =
    "#include <stdio.h>\n"
    "#include <io.h>\n"
    "#include <direct.h>\n"
    "#include <process.h>\n"
    "int main(void) {\n"
    "#ifdef _WIN32\n"
    "    return getpid() > 0 ? 55 : 1;\n"
    "#else\n"
    "    return 2;\n"
    "#endif\n"
    "}\n";

hic_manens constans character FONS_POSIX_SOLIUS[] =
    "#include <stdio.h>\n"
    "#include <unistd.h>\n"
    "int main(void) { return 3; }\n";

/* windows.h PARTE praebetur (M6 2b.2): formae Win32 sub forma
 * hospitis Windows eaedem esse debent quas cl dat (mensae: programma
 * sub cl 19.52 currens; auspex_posix.sh textum nostrum sub cl
 * certificat - hic MACHINA NOSTRA eundem textum eodem modo ponit).
 * Quodque assertum bitum suum addit; omnia = 1023. */
hic_manens constans character FONS_WINDOWS_H[] =
    "#include <windows.h>\n"
    "#include <psapi.h>\n"
    "int main(void)\n"
    "{\n"
    "    WIN32_FIND_DATAA d;\n"
    "    STARTUPINFOA s;\n"
    "    PROCESS_INFORMATION p;\n"
    "    JOBOBJECT_EXTENDED_LIMIT_INFORMATION j;\n"
    "    PROCESS_MEMORY_COUNTERS m;\n"
    "    ULARGE_INTEGER u;\n"
    "    int r = 0;\n"
    "    u.QuadPart = 0;\n"
    "    u.u.HighPart = 1;\n"
    "    if (sizeof(d) == 320\n"
    "        && (char*)d.cFileName - (char*)&d == 44) { r += 1; }\n"
    "    if (sizeof(s) == 104\n"
    "        && (char*)&s.hStdError - (char*)&s == 96) { r += 2; }\n"
    "    if (sizeof(p) == 24\n"
    "        && (char*)&p.dwProcessId - (char*)&p == 16) { r += 4; }\n"
    "    if (sizeof(j) == 144\n"
    "        && (char*)&j.BasicLimitInformation.LimitFlags\n"
    "            - (char*)&j == 16\n"
    "        && (char*)&j.ProcessMemoryLimit - (char*)&j == 112)\n"
    "    { r += 8; }\n"
    "    if (sizeof(m) == 72\n"
    "        && (char*)&m.PeakPagefileUsage - (char*)&m == 64)\n"
    "    { r += 16; }\n"
    "    if (sizeof(HANDLE) == 8 && sizeof(DWORD) == 4\n"
    "        && sizeof(LONG) == 4 && sizeof(SIZE_T) == 8) { r += 32; }\n"
    "    if ((u.QuadPart >> 32) == 1 && sizeof(u) == 8) { r += 64; }\n"
    "    if (MAX_PATH == 260 && INFINITE == 4294967295UL\n"
    "        && INVALID_FILE_ATTRIBUTES == 4294967295UL) { r += 128; }\n"
    "    if (INVALID_HANDLE_VALUE == (HANDLE)(long long)-1\n"
    "        && sizeof(WIN32_FILE_ATTRIBUTE_DATA) == 36) { r += 256; }\n"
    "    if (_O_NOINHERIT == 128 && _LK_NBLCK == 2\n"
    "        && FILE_ATTRIBUTE_REPARSE_POINT == 1024) { r += 512; }\n"
    "    return r;\n"
    "}\n";

hic_manens constans character FONS_SOCKET[] =
    "#include <stdlib.h>\n"
    "#include <sys/socket.h>\n"
    "static int auxilium(void) { return 4; }\n"
    "int main(void) { return auxilium(); }\n";

#ifdef _WIN32
/* in Windows vero: plagula per aedificata scribitur et stat eam
 * metitur - forma struct stat et vexilla open per bibliothecam C
 * ipsam probantur. %s = area probationis. */
hic_manens constans character FONS_CIRCUITUS[] =
    "#include <stdio.h>\n"
    "#include <string.h>\n"
    "#include <sys/stat.h>\n"
    "#include <fcntl.h>\n"
    "#include <io.h>\n"
    "#include <direct.h>\n"
    "int main(void) {\n"
    "    struct stat s;\n"
    "    char via[600];\n"
    "    int f;\n"
    "    if (mkdir(\"%s/dir_capita\") != 0) { return 1; }\n"
    "    if (stat(\"%s/dir_capita\", &s) != 0) { return 2; }\n"
    "    if ((s.st_mode & S_IFMT) != S_IFDIR) { return 3; }\n"
    "    strcpy(via, \"%s/dir_capita/plagula.bin\");\n"
    "    f = open(via, O_WRONLY | O_CREAT | O_TRUNC | O_BINARY,"
    " 0600);\n"
    "    if (f < 0) { return 4; }\n"
    "    if (write(f, \"duodecim!!!\\n\", 12) != 12) { return 5; }\n"
    "    if (close(f) != 0) { return 6; }\n"
    "    if (stat(via, &s) != 0) { return 7; }\n"
    "    if ((s.st_mode & S_IFMT) != S_IFREG) { return 8; }\n"
    "    if (s.st_size != 12) { return 9; }\n"
    "    if (s.st_mtime < 1700000000) { return 10; }\n"
    "    if (unlink(via) != 0) { return 11; }\n"
    "    if (rmdir(\"%s/dir_capita\") != 0) { return 12; }\n"
    "    if (stat(via, &s) == 0) { return 13; }\n"
    "    return 99;\n"
    "}\n";
#endif

interior vacuum
_sectio_capita_windows (
    CredoContextus* c)
{
     LexiconWindows lexicon;
    MachinulaExitus exitus;

    CREDO_VERUM (silva_c89_formam_hospitis_ponere("windows"));
    CREDO_VERUM (machinula_tabulam_hospitis_ponere("windows"));
    si (!_lexicon_windows_parare(c, &lexicon))
    {
        (vacuum)machinula_tabulam_hospitis_ponere(NIHIL);
        demissio_capita_absentia_ponere(NIHIL, NIHIL);
        redde;
    }

    exitus = _cum_capitibus_currere(c, &lexicon, FONS_VALORES);
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
    si (exitus.codex != 77)
    {
        imprimere("  valores: codex %ld\n", (long)exitus.codex);
    }
    CREDO_VERUM (exitus.codex == 77);

    exitus = _cum_capitibus_currere(c, &lexicon, FONS_PROPRIA);
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
    CREDO_VERUM (exitus.codex == 55);

    /* caput POSIX solius: NOMINE recusatur */
    exitus = _cum_capitibus_currere(c, &lexicon, FONS_POSIX_SOLIUS);
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_SISTERE);
    CREDO_VERUM (_continet(exitus.nuntius, "<unistd.h>"));
    CREDO_VERUM (_continet(exitus.nuntius, "windows"));
    CREDO_VERUM (_continet(exitus.nuntius, "abest"));

    /* windows.h: pars praebita (M6 2b.2) - formae ut sub cl */
    exitus = _cum_capitibus_currere(c, &lexicon, FONS_WINDOWS_H);
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
    si (exitus.codex != 1023)
    {
        imprimere("  windows.h: codex %ld (1023 exspectatus)\n",
            (long)exitus.codex);
    }
    CREDO_VERUM (exitus.codex == 1023);

    /* caput in titulo sectionis pluris; functio principalis alia
     * vocat - PRIMA functio attacta sistit */
    exitus = _cum_capitibus_currere(c, &lexicon, FONS_SOCKET);
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_SISTERE);
    CREDO_VERUM (_continet(exitus.nuntius, "<sys/socket.h>"));

#ifdef _WIN32
    {
        constans character* area = credo_area(c);
                 character  fons[4096];

        CREDO_NON_NIHIL (area);
        si (area != NIHIL && strlen(area) < 400)
        {
            sprintf(fons, FONS_CIRCUITUS, area, area, area, area);
            exitus = _cum_capitibus_currere(c, &lexicon, fons);
            CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
            si (exitus.codex != 99)
            {
                imprimere("  circuitus: codex %ld\n",
                    (long)exitus.codex);
            }
            CREDO_VERUM (exitus.codex == 99);
        }
    }
#endif

    /* index sublatus: idem programma currit (nihil haeret) */
    demissio_capita_absentia_ponere(NIHIL, NIHIL);
    exitus = _cum_capitibus_currere(c, &lexicon, FONS_POSIX_SOLIUS);
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
    CREDO_VERUM (exitus.codex == III);

    (vacuum)machinula_tabulam_hospitis_ponere(NIHIL);
}


/* ==================================================
 * M6 2b.3: aedificata Windows pro plagulis et viis
 * ================================================== */

/* monstrator fictus (8): quodque aedificatum VITIO memoriae sistit,
 * ante vocationem hospitis - ergo in omni hospite probatur */
hic_manens constans character* constans FONTES_MONSTRATORIS_MALI[] = {
    "#include <windows.h>\n"
    "#include <io.h>\n"
    "#include <direct.h>\n"
    "#include <fcntl.h>\n"
    "#include <sys/stat.h>\n"
    "#include <sys/locking.h>\n"
    "#include <string.h>\n"
    "int main(void) {\n"
    "    WIN32_FIND_DATAA d; WIN32_FILE_ATTRIBUTE_DATA ad;\n"
    "    char alveus[64]; char* pars;\n"
    "    (void)d; (void)ad; (void)alveus; (void)pars;\n"
    "    FindFirstFileA((const char*)8, &d);\n"
    "    return 0;\n"
    "}\n",
    "#include <windows.h>\n"
    "#include <io.h>\n"
    "#include <direct.h>\n"
    "#include <fcntl.h>\n"
    "#include <sys/stat.h>\n"
    "#include <sys/locking.h>\n"
    "#include <string.h>\n"
    "int main(void) {\n"
    "    WIN32_FIND_DATAA d; WIN32_FILE_ATTRIBUTE_DATA ad;\n"
    "    char alveus[64]; char* pars;\n"
    "    (void)d; (void)ad; (void)alveus; (void)pars;\n"
    "    FindFirstFileA(\".\", (WIN32_FIND_DATAA*)8);\n"
    "    return 0;\n"
    "}\n",
    "#include <windows.h>\n"
    "#include <io.h>\n"
    "#include <direct.h>\n"
    "#include <fcntl.h>\n"
    "#include <sys/stat.h>\n"
    "#include <sys/locking.h>\n"
    "#include <string.h>\n"
    "int main(void) {\n"
    "    WIN32_FIND_DATAA d; WIN32_FILE_ATTRIBUTE_DATA ad;\n"
    "    char alveus[64]; char* pars;\n"
    "    (void)d; (void)ad; (void)alveus; (void)pars;\n"
    "    FindNextFileA((HANDLE)0, (WIN32_FIND_DATAA*)8);\n"
    "    return 0;\n"
    "}\n",
    "#include <windows.h>\n"
    "#include <io.h>\n"
    "#include <direct.h>\n"
    "#include <fcntl.h>\n"
    "#include <sys/stat.h>\n"
    "#include <sys/locking.h>\n"
    "#include <string.h>\n"
    "int main(void) {\n"
    "    WIN32_FIND_DATAA d; WIN32_FILE_ATTRIBUTE_DATA ad;\n"
    "    char alveus[64]; char* pars;\n"
    "    (void)d; (void)ad; (void)alveus; (void)pars;\n"
    "    GetFileAttributesA((const char*)8);\n"
    "    return 0;\n"
    "}\n",
    "#include <windows.h>\n"
    "#include <io.h>\n"
    "#include <direct.h>\n"
    "#include <fcntl.h>\n"
    "#include <sys/stat.h>\n"
    "#include <sys/locking.h>\n"
    "#include <string.h>\n"
    "int main(void) {\n"
    "    WIN32_FIND_DATAA d; WIN32_FILE_ATTRIBUTE_DATA ad;\n"
    "    char alveus[64]; char* pars;\n"
    "    (void)d; (void)ad; (void)alveus; (void)pars;\n"
    "    GetFileAttributesExA((const char*)8, 0, &ad);\n"
    "    return 0;\n"
    "}\n",
    "#include <windows.h>\n"
    "#include <io.h>\n"
    "#include <direct.h>\n"
    "#include <fcntl.h>\n"
    "#include <sys/stat.h>\n"
    "#include <sys/locking.h>\n"
    "#include <string.h>\n"
    "int main(void) {\n"
    "    WIN32_FIND_DATAA d; WIN32_FILE_ATTRIBUTE_DATA ad;\n"
    "    char alveus[64]; char* pars;\n"
    "    (void)d; (void)ad; (void)alveus; (void)pars;\n"
    "    GetFileAttributesExA(\".\", 0, (void*)8);\n"
    "    return 0;\n"
    "}\n",
    "#include <windows.h>\n"
    "#include <io.h>\n"
    "#include <direct.h>\n"
    "#include <fcntl.h>\n"
    "#include <sys/stat.h>\n"
    "#include <sys/locking.h>\n"
    "#include <string.h>\n"
    "int main(void) {\n"
    "    WIN32_FIND_DATAA d; WIN32_FILE_ATTRIBUTE_DATA ad;\n"
    "    char alveus[64]; char* pars;\n"
    "    (void)d; (void)ad; (void)alveus; (void)pars;\n"
    "    GetFullPathNameA((const char*)8, 64, alveus, &pars);\n"
    "    return 0;\n"
    "}\n",
    "#include <windows.h>\n"
    "#include <io.h>\n"
    "#include <direct.h>\n"
    "#include <fcntl.h>\n"
    "#include <sys/stat.h>\n"
    "#include <sys/locking.h>\n"
    "#include <string.h>\n"
    "int main(void) {\n"
    "    WIN32_FIND_DATAA d; WIN32_FILE_ATTRIBUTE_DATA ad;\n"
    "    char alveus[64]; char* pars;\n"
    "    (void)d; (void)ad; (void)alveus; (void)pars;\n"
    "    GetFullPathNameA(\".\", 64, (char*)8, &pars);\n"
    "    return 0;\n"
    "}\n",
    "#include <windows.h>\n"
    "#include <io.h>\n"
    "#include <direct.h>\n"
    "#include <fcntl.h>\n"
    "#include <sys/stat.h>\n"
    "#include <sys/locking.h>\n"
    "#include <string.h>\n"
    "int main(void) {\n"
    "    WIN32_FIND_DATAA d; WIN32_FILE_ATTRIBUTE_DATA ad;\n"
    "    char alveus[64]; char* pars;\n"
    "    (void)d; (void)ad; (void)alveus; (void)pars;\n"
    "    GetFullPathNameA(\".\", 64, alveus, (char**)8);\n"
    "    return 0;\n"
    "}\n",
    "#include <windows.h>\n"
    "#include <io.h>\n"
    "#include <direct.h>\n"
    "#include <fcntl.h>\n"
    "#include <sys/stat.h>\n"
    "#include <sys/locking.h>\n"
    "#include <string.h>\n"
    "int main(void) {\n"
    "    WIN32_FIND_DATAA d; WIN32_FILE_ATTRIBUTE_DATA ad;\n"
    "    char alveus[64]; char* pars;\n"
    "    (void)d; (void)ad; (void)alveus; (void)pars;\n"
    "    DeleteFileA((const char*)8);\n"
    "    return 0;\n"
    "}\n",
    "#include <windows.h>\n"
    "#include <io.h>\n"
    "#include <direct.h>\n"
    "#include <fcntl.h>\n"
    "#include <sys/stat.h>\n"
    "#include <sys/locking.h>\n"
    "#include <string.h>\n"
    "int main(void) {\n"
    "    WIN32_FIND_DATAA d; WIN32_FILE_ATTRIBUTE_DATA ad;\n"
    "    char alveus[64]; char* pars;\n"
    "    (void)d; (void)ad; (void)alveus; (void)pars;\n"
    "    MoveFileExA((const char*)8, \"b\", 0);\n"
    "    return 0;\n"
    "}\n",
    "#include <windows.h>\n"
    "#include <io.h>\n"
    "#include <direct.h>\n"
    "#include <fcntl.h>\n"
    "#include <sys/stat.h>\n"
    "#include <sys/locking.h>\n"
    "#include <string.h>\n"
    "int main(void) {\n"
    "    WIN32_FIND_DATAA d; WIN32_FILE_ATTRIBUTE_DATA ad;\n"
    "    char alveus[64]; char* pars;\n"
    "    (void)d; (void)ad; (void)alveus; (void)pars;\n"
    "    MoveFileExA(\"a\", (const char*)8, 0);\n"
    "    return 0;\n"
    "}\n",
    "#include <windows.h>\n"
    "#include <io.h>\n"
    "#include <direct.h>\n"
    "#include <fcntl.h>\n"
    "#include <sys/stat.h>\n"
    "#include <sys/locking.h>\n"
    "#include <string.h>\n"
    "int main(void) {\n"
    "    WIN32_FIND_DATAA d; WIN32_FILE_ATTRIBUTE_DATA ad;\n"
    "    char alveus[64]; char* pars;\n"
    "    (void)d; (void)ad; (void)alveus; (void)pars;\n"
    "    RemoveDirectoryA((const char*)8);\n"
    "    return 0;\n"
    "}\n",
    "#include <windows.h>\n"
    "#include <io.h>\n"
    "#include <direct.h>\n"
    "#include <fcntl.h>\n"
    "#include <sys/stat.h>\n"
    "#include <sys/locking.h>\n"
    "#include <string.h>\n"
    "int main(void) {\n"
    "    WIN32_FIND_DATAA d; WIN32_FILE_ATTRIBUTE_DATA ad;\n"
    "    char alveus[64]; char* pars;\n"
    "    (void)d; (void)ad; (void)alveus; (void)pars;\n"
    "    SetFileAttributesA((const char*)8, 0);\n"
    "    return 0;\n"
    "}\n",
    "#include <windows.h>\n"
    "#include <io.h>\n"
    "#include <direct.h>\n"
    "#include <fcntl.h>\n"
    "#include <sys/stat.h>\n"
    "#include <sys/locking.h>\n"
    "#include <string.h>\n"
    "int main(void) {\n"
    "    WIN32_FIND_DATAA d; WIN32_FILE_ATTRIBUTE_DATA ad;\n"
    "    char alveus[64]; char* pars;\n"
    "    (void)d; (void)ad; (void)alveus; (void)pars;\n"
    "    _getcwd((char*)8, 64);\n"
    "    return 0;\n"
    "}\n",
    "#include <windows.h>\n"
    "#include <io.h>\n"
    "#include <direct.h>\n"
    "#include <fcntl.h>\n"
    "#include <sys/stat.h>\n"
    "#include <sys/locking.h>\n"
    "#include <string.h>\n"
    "int main(void) {\n"
    "    WIN32_FIND_DATAA d; WIN32_FILE_ATTRIBUTE_DATA ad;\n"
    "    char alveus[64]; char* pars;\n"
    "    (void)d; (void)ad; (void)alveus; (void)pars;\n"
    "    _open((const char*)8, 0);\n"
    "    return 0;\n"
    "}\n",
    "#include <windows.h>\n"
    "#include <io.h>\n"
    "#include <direct.h>\n"
    "#include <fcntl.h>\n"
    "#include <sys/stat.h>\n"
    "#include <sys/locking.h>\n"
    "#include <string.h>\n"
    "int main(void) {\n"
    "    WIN32_FIND_DATAA d; WIN32_FILE_ATTRIBUTE_DATA ad;\n"
    "    char alveus[64]; char* pars;\n"
    "    (void)d; (void)ad; (void)alveus; (void)pars;\n"
    "    _write(1, (const void*)8, 4);\n"
    "    return 0;\n"
    "}\n",
    "#include <windows.h>\n"
    "#include <io.h>\n"
    "#include <direct.h>\n"
    "#include <fcntl.h>\n"
    "#include <sys/stat.h>\n"
    "#include <sys/locking.h>\n"
    "#include <string.h>\n"
    "int main(void) {\n"
    "    WIN32_FIND_DATAA d; WIN32_FILE_ATTRIBUTE_DATA ad;\n"
    "    char alveus[64]; char* pars;\n"
    "    (void)d; (void)ad; (void)alveus; (void)pars;\n"
    "    _chmod((const char*)8, 0);\n"
    "    return 0;\n"
    "}\n",
    "#include <windows.h>\n"
    "#include <io.h>\n"
    "#include <direct.h>\n"
    "#include <fcntl.h>\n"
    "#include <sys/stat.h>\n"
    "#include <sys/locking.h>\n"
    "#include <string.h>\n"
    "int main(void) {\n"
    "    WIN32_FIND_DATAA d; WIN32_FILE_ATTRIBUTE_DATA ad;\n"
    "    char alveus[64]; char* pars;\n"
    "    (void)d; (void)ad; (void)alveus; (void)pars;\n"
    "    _mkdir((const char*)8);\n"
    "    return 0;\n"
    "}\n",
    "#include <windows.h>\n"
    "#include <io.h>\n"
    "#include <direct.h>\n"
    "#include <fcntl.h>\n"
    "#include <sys/stat.h>\n"
    "#include <sys/locking.h>\n"
    "#include <string.h>\n"
    "int main(void) {\n"
    "    WIN32_FIND_DATAA d; WIN32_FILE_ATTRIBUTE_DATA ad;\n"
    "    char alveus[64]; char* pars;\n"
    "    (void)d; (void)ad; (void)alveus; (void)pars;\n"
    "    _rmdir((const char*)8);\n"
    "    return 0;\n"
    "}\n",
    "#include <windows.h>\n"
    "#include <psapi.h>\n"
    "#include <io.h>\n"
    "#include <direct.h>\n"
    "#include <fcntl.h>\n"
    "#include <sys/stat.h>\n"
    "#include <sys/locking.h>\n"
    "#include <string.h>\n"
    "int main(void) {\n"
    "    WIN32_FIND_DATAA d; WIN32_FILE_ATTRIBUTE_DATA ad;\n"
    "    char alveus[64]; char* pars;\n"
    "    (void)d; (void)ad; (void)alveus; (void)pars;\n"
    "    GetSystemTimeAsFileTime((FILETIME*)8);\n"
    "    return 0;\n"
    "}\n",
    "#include <windows.h>\n"
    "#include <psapi.h>\n"
    "#include <io.h>\n"
    "#include <direct.h>\n"
    "#include <fcntl.h>\n"
    "#include <sys/stat.h>\n"
    "#include <sys/locking.h>\n"
    "#include <string.h>\n"
    "int main(void) {\n"
    "    WIN32_FIND_DATAA d; WIN32_FILE_ATTRIBUTE_DATA ad;\n"
    "    char alveus[64]; char* pars;\n"
    "    (void)d; (void)ad; (void)alveus; (void)pars;\n"
    "    CreateDirectoryA((const char*)8, 0);\n"
    "    return 0;\n"
    "}\n",
    "#include <windows.h>\n"
    "#include <psapi.h>\n"
    "#include <io.h>\n"
    "#include <direct.h>\n"
    "#include <fcntl.h>\n"
    "#include <sys/stat.h>\n"
    "#include <sys/locking.h>\n"
    "#include <string.h>\n"
    "int main(void) {\n"
    "    WIN32_FIND_DATAA d; WIN32_FILE_ATTRIBUTE_DATA ad;\n"
    "    char alveus[64]; char* pars;\n"
    "    (void)d; (void)ad; (void)alveus; (void)pars;\n"
    "    CreateDirectoryA(\"abest_omnino\",\n"
    "        (SECURITY_ATTRIBUTES*)8);\n"
    "    return 0;\n"
    "}\n",
    "#include <windows.h>\n"
    "#include <psapi.h>\n"
    "#include <io.h>\n"
    "#include <direct.h>\n"
    "#include <fcntl.h>\n"
    "#include <sys/stat.h>\n"
    "#include <sys/locking.h>\n"
    "#include <string.h>\n"
    "int main(void) {\n"
    "    WIN32_FIND_DATAA d; WIN32_FILE_ATTRIBUTE_DATA ad;\n"
    "    char alveus[64]; char* pars;\n"
    "    (void)d; (void)ad; (void)alveus; (void)pars;\n"
    "    GetProcessMemoryInfo(INVALID_HANDLE_VALUE,\n"
    "        (PROCESS_MEMORY_COUNTERS*)8, 72);\n"
    "    return 0;\n"
    "}\n",
    "#include <windows.h>\n"
    "#include <psapi.h>\n"
    "#include <io.h>\n"
    "#include <direct.h>\n"
    "#include <fcntl.h>\n"
    "#include <sys/stat.h>\n"
    "#include <sys/locking.h>\n"
    "#include <string.h>\n"
    "int main(void) {\n"
    "    WIN32_FIND_DATAA d; WIN32_FILE_ATTRIBUTE_DATA ad;\n"
    "    char alveus[64]; char* pars;\n"
    "    (void)d; (void)ad; (void)alveus; (void)pars;\n"
    "    _putenv_s((const char*)8, \"v\");\n"
    "    return 0;\n"
    "}\n",
    "#include <windows.h>\n"
    "#include <psapi.h>\n"
    "#include <io.h>\n"
    "#include <direct.h>\n"
    "#include <fcntl.h>\n"
    "#include <sys/stat.h>\n"
    "#include <sys/locking.h>\n"
    "#include <string.h>\n"
    "int main(void) {\n"
    "    WIN32_FIND_DATAA d; WIN32_FILE_ATTRIBUTE_DATA ad;\n"
    "    char alveus[64]; char* pars;\n"
    "    (void)d; (void)ad; (void)alveus; (void)pars;\n"
    "    _putenv_s(\"RHUBARB_PROBA_T\", (const char*)8);\n"
    "    return 0;\n"
    "}\n",
    "#include <windows.h>\n"
    "#include <psapi.h>\n"
    "#include <io.h>\n"
    "#include <direct.h>\n"
    "#include <fcntl.h>\n"
    "#include <sys/stat.h>\n"
    "#include <sys/locking.h>\n"
    "#include <string.h>\n"
    "int main(void) {\n"
    "    WIN32_FIND_DATAA d; WIN32_FILE_ATTRIBUTE_DATA ad;\n"
    "    char alveus[64]; char* pars;\n"
    "    (void)d; (void)ad; (void)alveus; (void)pars;\n"
    "    QueryPerformanceCounter((LARGE_INTEGER*)8);\n"
    "    return 0;\n"
    "}\n",
    "#include <windows.h>\n"
    "#include <psapi.h>\n"
    "#include <io.h>\n"
    "#include <direct.h>\n"
    "#include <fcntl.h>\n"
    "#include <sys/stat.h>\n"
    "#include <sys/locking.h>\n"
    "#include <string.h>\n"
    "int main(void) {\n"
    "    WIN32_FIND_DATAA d; WIN32_FILE_ATTRIBUTE_DATA ad;\n"
    "    char alveus[64]; char* pars;\n"
    "    (void)d; (void)ad; (void)alveus; (void)pars;\n"
    "    QueryPerformanceFrequency((LARGE_INTEGER*)8);\n"
    "    return 0;\n"
    "}\n"
};
#define MALI_NUMERUS \
    ((s32)(magnitudo(FONTES_MONSTRATORIS_MALI) \
        / magnitudo(FONTES_MONSTRATORIS_MALI[0])))

nomen structura {
    constans character* titulus;
    constans character* fons;
} FonsNominatus;

/* sessio (MACHINULA_RECUSARE_SCRIPTURAS): scripturae NOMINE
 * recusantur */
hic_manens constans FonsNominatus FONTES_SESSIONIS[] = {
    { "DeleteFileA",
    "#include <windows.h>\n"
    "#include <io.h>\n"
    "#include <direct.h>\n"
    "#include <fcntl.h>\n"
    "#include <sys/stat.h>\n"
    "#include <sys/locking.h>\n"
    "#include <string.h>\n"
    "int main(void) {\n"
    "    WIN32_FIND_DATAA d; WIN32_FILE_ATTRIBUTE_DATA ad;\n"
    "    char alveus[64]; char* pars;\n"
    "    (void)d; (void)ad; (void)alveus; (void)pars;\n"
    "    DeleteFileA(\"abest_omnino\");\n"
    "    return 0;\n"
    "}\n" },
    { "MoveFileExA",
    "#include <windows.h>\n"
    "#include <io.h>\n"
    "#include <direct.h>\n"
    "#include <fcntl.h>\n"
    "#include <sys/stat.h>\n"
    "#include <sys/locking.h>\n"
    "#include <string.h>\n"
    "int main(void) {\n"
    "    WIN32_FIND_DATAA d; WIN32_FILE_ATTRIBUTE_DATA ad;\n"
    "    char alveus[64]; char* pars;\n"
    "    (void)d; (void)ad; (void)alveus; (void)pars;\n"
    "    MoveFileExA(\"abest_a\", \"abest_b\", 0);\n"
    "    return 0;\n"
    "}\n" },
    { "RemoveDirectoryA",
    "#include <windows.h>\n"
    "#include <io.h>\n"
    "#include <direct.h>\n"
    "#include <fcntl.h>\n"
    "#include <sys/stat.h>\n"
    "#include <sys/locking.h>\n"
    "#include <string.h>\n"
    "int main(void) {\n"
    "    WIN32_FIND_DATAA d; WIN32_FILE_ATTRIBUTE_DATA ad;\n"
    "    char alveus[64]; char* pars;\n"
    "    (void)d; (void)ad; (void)alveus; (void)pars;\n"
    "    RemoveDirectoryA(\"abest_omnino\");\n"
    "    return 0;\n"
    "}\n" },
    { "SetFileAttributesA",
    "#include <windows.h>\n"
    "#include <io.h>\n"
    "#include <direct.h>\n"
    "#include <fcntl.h>\n"
    "#include <sys/stat.h>\n"
    "#include <sys/locking.h>\n"
    "#include <string.h>\n"
    "int main(void) {\n"
    "    WIN32_FIND_DATAA d; WIN32_FILE_ATTRIBUTE_DATA ad;\n"
    "    char alveus[64]; char* pars;\n"
    "    (void)d; (void)ad; (void)alveus; (void)pars;\n"
    "    SetFileAttributesA(\"abest_omnino\", 0);\n"
    "    return 0;\n"
    "}\n" },
    { "chmod",
    "#include <windows.h>\n"
    "#include <io.h>\n"
    "#include <direct.h>\n"
    "#include <fcntl.h>\n"
    "#include <sys/stat.h>\n"
    "#include <sys/locking.h>\n"
    "#include <string.h>\n"
    "int main(void) {\n"
    "    WIN32_FIND_DATAA d; WIN32_FILE_ATTRIBUTE_DATA ad;\n"
    "    char alveus[64]; char* pars;\n"
    "    (void)d; (void)ad; (void)alveus; (void)pars;\n"
    "    _chmod(\"abest_omnino\", 0);\n"
    "    return 0;\n"
    "}\n" },
    { "mkdir",
    "#include <windows.h>\n"
    "#include <io.h>\n"
    "#include <direct.h>\n"
    "#include <fcntl.h>\n"
    "#include <sys/stat.h>\n"
    "#include <sys/locking.h>\n"
    "#include <string.h>\n"
    "int main(void) {\n"
    "    WIN32_FIND_DATAA d; WIN32_FILE_ATTRIBUTE_DATA ad;\n"
    "    char alveus[64]; char* pars;\n"
    "    (void)d; (void)ad; (void)alveus; (void)pars;\n"
    "    _mkdir(\"abest_omnino\");\n"
    "    return 0;\n"
    "}\n" },
    { "rmdir",
    "#include <windows.h>\n"
    "#include <io.h>\n"
    "#include <direct.h>\n"
    "#include <fcntl.h>\n"
    "#include <sys/stat.h>\n"
    "#include <sys/locking.h>\n"
    "#include <string.h>\n"
    "int main(void) {\n"
    "    WIN32_FIND_DATAA d; WIN32_FILE_ATTRIBUTE_DATA ad;\n"
    "    char alveus[64]; char* pars;\n"
    "    (void)d; (void)ad; (void)alveus; (void)pars;\n"
    "    _rmdir(\"abest_omnino\");\n"
    "    return 0;\n"
    "}\n" },
    { "_commit",
    "#include <windows.h>\n"
    "#include <io.h>\n"
    "#include <direct.h>\n"
    "#include <fcntl.h>\n"
    "#include <sys/stat.h>\n"
    "#include <sys/locking.h>\n"
    "#include <string.h>\n"
    "int main(void) {\n"
    "    WIN32_FIND_DATAA d; WIN32_FILE_ATTRIBUTE_DATA ad;\n"
    "    char alveus[64]; char* pars;\n"
    "    (void)d; (void)ad; (void)alveus; (void)pars;\n"
    "    _commit(77);\n"
    "    return 0;\n"
    "}\n" },
    { "_locking",
    "#include <windows.h>\n"
    "#include <io.h>\n"
    "#include <direct.h>\n"
    "#include <fcntl.h>\n"
    "#include <sys/stat.h>\n"
    "#include <sys/locking.h>\n"
    "#include <string.h>\n"
    "int main(void) {\n"
    "    WIN32_FIND_DATAA d; WIN32_FILE_ATTRIBUTE_DATA ad;\n"
    "    char alveus[64]; char* pars;\n"
    "    (void)d; (void)ad; (void)alveus; (void)pars;\n"
    "    _locking(77, _LK_UNLCK, 1L);\n"
    "    return 0;\n"
    "}\n" },
    { "CreateDirectoryA",
    "#include <windows.h>\n"
    "#include <psapi.h>\n"
    "#include <io.h>\n"
    "#include <direct.h>\n"
    "#include <fcntl.h>\n"
    "#include <sys/stat.h>\n"
    "#include <sys/locking.h>\n"
    "#include <string.h>\n"
    "int main(void) {\n"
    "    WIN32_FIND_DATAA d; WIN32_FILE_ATTRIBUTE_DATA ad;\n"
    "    char alveus[64]; char* pars;\n"
    "    (void)d; (void)ad; (void)alveus; (void)pars;\n"
    "    CreateDirectoryA(\"abest_omnino\", 0);\n"
    "    return 0;\n"
    "}\n" },
    { "_putenv_s",
    "#include <windows.h>\n"
    "#include <psapi.h>\n"
    "#include <io.h>\n"
    "#include <direct.h>\n"
    "#include <fcntl.h>\n"
    "#include <sys/stat.h>\n"
    "#include <sys/locking.h>\n"
    "#include <string.h>\n"
    "int main(void) {\n"
    "    WIN32_FIND_DATAA d; WIN32_FILE_ATTRIBUTE_DATA ad;\n"
    "    char alveus[64]; char* pars;\n"
    "    (void)d; (void)ad; (void)alveus; (void)pars;\n"
    "    _putenv_s(\"RHUBARB_PROBA_T\", \"v\");\n"
    "    return 0;\n"
    "}\n" }
};
#define SESSIONIS_NUMERUS \
    ((s32)(magnitudo(FONTES_SESSIONIS) \
        / magnitudo(FONTES_SESSIONIS[0])))

#ifndef _WIN32
/* extra Windows: vocatio recta NOMINE sistit (hospes eam non habet) */
hic_manens constans FonsNominatus FONTES_HOSPITIS_ALIENI[] = {
    { "FindFirstFileA",
    "#include <windows.h>\n"
    "#include <io.h>\n"
    "#include <direct.h>\n"
    "#include <fcntl.h>\n"
    "#include <sys/stat.h>\n"
    "#include <sys/locking.h>\n"
    "#include <string.h>\n"
    "int main(void) {\n"
    "    WIN32_FIND_DATAA d; WIN32_FILE_ATTRIBUTE_DATA ad;\n"
    "    char alveus[64]; char* pars;\n"
    "    (void)d; (void)ad; (void)alveus; (void)pars;\n"
    "    FindFirstFileA(\"*\", &d);\n"
    "    return 0;\n"
    "}\n" },
    { "GetFileAttributesA",
    "#include <windows.h>\n"
    "#include <io.h>\n"
    "#include <direct.h>\n"
    "#include <fcntl.h>\n"
    "#include <sys/stat.h>\n"
    "#include <sys/locking.h>\n"
    "#include <string.h>\n"
    "int main(void) {\n"
    "    WIN32_FIND_DATAA d; WIN32_FILE_ATTRIBUTE_DATA ad;\n"
    "    char alveus[64]; char* pars;\n"
    "    (void)d; (void)ad; (void)alveus; (void)pars;\n"
    "    GetFileAttributesA(\".\");\n"
    "    return 0;\n"
    "}\n" },
    { "GetFileAttributesExA",
    "#include <windows.h>\n"
    "#include <io.h>\n"
    "#include <direct.h>\n"
    "#include <fcntl.h>\n"
    "#include <sys/stat.h>\n"
    "#include <sys/locking.h>\n"
    "#include <string.h>\n"
    "int main(void) {\n"
    "    WIN32_FIND_DATAA d; WIN32_FILE_ATTRIBUTE_DATA ad;\n"
    "    char alveus[64]; char* pars;\n"
    "    (void)d; (void)ad; (void)alveus; (void)pars;\n"
    "    GetFileAttributesExA(\".\", 0, &ad);\n"
    "    return 0;\n"
    "}\n" },
    { "GetFullPathNameA",
    "#include <windows.h>\n"
    "#include <io.h>\n"
    "#include <direct.h>\n"
    "#include <fcntl.h>\n"
    "#include <sys/stat.h>\n"
    "#include <sys/locking.h>\n"
    "#include <string.h>\n"
    "int main(void) {\n"
    "    WIN32_FIND_DATAA d; WIN32_FILE_ATTRIBUTE_DATA ad;\n"
    "    char alveus[64]; char* pars;\n"
    "    (void)d; (void)ad; (void)alveus; (void)pars;\n"
    "    GetFullPathNameA(\".\", 64, alveus, &pars);\n"
    "    return 0;\n"
    "}\n" },
    { "DeleteFileA",
    "#include <windows.h>\n"
    "#include <io.h>\n"
    "#include <direct.h>\n"
    "#include <fcntl.h>\n"
    "#include <sys/stat.h>\n"
    "#include <sys/locking.h>\n"
    "#include <string.h>\n"
    "int main(void) {\n"
    "    WIN32_FIND_DATAA d; WIN32_FILE_ATTRIBUTE_DATA ad;\n"
    "    char alveus[64]; char* pars;\n"
    "    (void)d; (void)ad; (void)alveus; (void)pars;\n"
    "    DeleteFileA(\"abest_omnino\");\n"
    "    return 0;\n"
    "}\n" },
    { "MoveFileExA",
    "#include <windows.h>\n"
    "#include <io.h>\n"
    "#include <direct.h>\n"
    "#include <fcntl.h>\n"
    "#include <sys/stat.h>\n"
    "#include <sys/locking.h>\n"
    "#include <string.h>\n"
    "int main(void) {\n"
    "    WIN32_FIND_DATAA d; WIN32_FILE_ATTRIBUTE_DATA ad;\n"
    "    char alveus[64]; char* pars;\n"
    "    (void)d; (void)ad; (void)alveus; (void)pars;\n"
    "    MoveFileExA(\"abest_a\", \"abest_b\", 0);\n"
    "    return 0;\n"
    "}\n" },
    { "RemoveDirectoryA",
    "#include <windows.h>\n"
    "#include <io.h>\n"
    "#include <direct.h>\n"
    "#include <fcntl.h>\n"
    "#include <sys/stat.h>\n"
    "#include <sys/locking.h>\n"
    "#include <string.h>\n"
    "int main(void) {\n"
    "    WIN32_FIND_DATAA d; WIN32_FILE_ATTRIBUTE_DATA ad;\n"
    "    char alveus[64]; char* pars;\n"
    "    (void)d; (void)ad; (void)alveus; (void)pars;\n"
    "    RemoveDirectoryA(\"abest_omnino\");\n"
    "    return 0;\n"
    "}\n" },
    { "SetFileAttributesA",
    "#include <windows.h>\n"
    "#include <io.h>\n"
    "#include <direct.h>\n"
    "#include <fcntl.h>\n"
    "#include <sys/stat.h>\n"
    "#include <sys/locking.h>\n"
    "#include <string.h>\n"
    "int main(void) {\n"
    "    WIN32_FIND_DATAA d; WIN32_FILE_ATTRIBUTE_DATA ad;\n"
    "    char alveus[64]; char* pars;\n"
    "    (void)d; (void)ad; (void)alveus; (void)pars;\n"
    "    SetFileAttributesA(\"abest_omnino\", 0);\n"
    "    return 0;\n"
    "}\n" },
    { "Sleep",
    "#include <windows.h>\n"
    "#include <io.h>\n"
    "#include <direct.h>\n"
    "#include <fcntl.h>\n"
    "#include <sys/stat.h>\n"
    "#include <sys/locking.h>\n"
    "#include <string.h>\n"
    "int main(void) {\n"
    "    WIN32_FIND_DATAA d; WIN32_FILE_ATTRIBUTE_DATA ad;\n"
    "    char alveus[64]; char* pars;\n"
    "    (void)d; (void)ad; (void)alveus; (void)pars;\n"
    "    Sleep(1);\n"
    "    return 0;\n"
    "}\n" },
    { "_lseek",
    "#include <windows.h>\n"
    "#include <io.h>\n"
    "#include <direct.h>\n"
    "#include <fcntl.h>\n"
    "#include <sys/stat.h>\n"
    "#include <sys/locking.h>\n"
    "#include <string.h>\n"
    "int main(void) {\n"
    "    WIN32_FIND_DATAA d; WIN32_FILE_ATTRIBUTE_DATA ad;\n"
    "    char alveus[64]; char* pars;\n"
    "    (void)d; (void)ad; (void)alveus; (void)pars;\n"
    "    _lseek(77, 0L, 0);\n"
    "    return 0;\n"
    "}\n" },
    { "_commit",
    "#include <windows.h>\n"
    "#include <io.h>\n"
    "#include <direct.h>\n"
    "#include <fcntl.h>\n"
    "#include <sys/stat.h>\n"
    "#include <sys/locking.h>\n"
    "#include <string.h>\n"
    "int main(void) {\n"
    "    WIN32_FIND_DATAA d; WIN32_FILE_ATTRIBUTE_DATA ad;\n"
    "    char alveus[64]; char* pars;\n"
    "    (void)d; (void)ad; (void)alveus; (void)pars;\n"
    "    _commit(77);\n"
    "    return 0;\n"
    "}\n" },
    { "_locking",
    "#include <windows.h>\n"
    "#include <io.h>\n"
    "#include <direct.h>\n"
    "#include <fcntl.h>\n"
    "#include <sys/stat.h>\n"
    "#include <sys/locking.h>\n"
    "#include <string.h>\n"
    "int main(void) {\n"
    "    WIN32_FIND_DATAA d; WIN32_FILE_ATTRIBUTE_DATA ad;\n"
    "    char alveus[64]; char* pars;\n"
    "    (void)d; (void)ad; (void)alveus; (void)pars;\n"
    "    _locking(77, _LK_UNLCK, 1L);\n"
    "    return 0;\n"
    "}\n" },
    { "GetSystemTimeAsFileTime",
    "#include <windows.h>\n"
    "#include <psapi.h>\n"
    "#include <io.h>\n"
    "#include <direct.h>\n"
    "#include <fcntl.h>\n"
    "#include <sys/stat.h>\n"
    "#include <sys/locking.h>\n"
    "#include <string.h>\n"
    "int main(void) {\n"
    "    WIN32_FIND_DATAA d; WIN32_FILE_ATTRIBUTE_DATA ad;\n"
    "    char alveus[64]; char* pars;\n"
    "    (void)d; (void)ad; (void)alveus; (void)pars;\n"
    "    FILETIME ft; GetSystemTimeAsFileTime(&ft);\n"
    "    return 0;\n"
    "}\n" },
    { "QueryPerformanceCounter",
    "#include <windows.h>\n"
    "#include <psapi.h>\n"
    "#include <io.h>\n"
    "#include <direct.h>\n"
    "#include <fcntl.h>\n"
    "#include <sys/stat.h>\n"
    "#include <sys/locking.h>\n"
    "#include <string.h>\n"
    "int main(void) {\n"
    "    WIN32_FIND_DATAA d; WIN32_FILE_ATTRIBUTE_DATA ad;\n"
    "    char alveus[64]; char* pars;\n"
    "    (void)d; (void)ad; (void)alveus; (void)pars;\n"
    "    LARGE_INTEGER p; QueryPerformanceCounter(&p);\n"
    "    return 0;\n"
    "}\n" },
    { "QueryPerformanceFrequency",
    "#include <windows.h>\n"
    "#include <psapi.h>\n"
    "#include <io.h>\n"
    "#include <direct.h>\n"
    "#include <fcntl.h>\n"
    "#include <sys/stat.h>\n"
    "#include <sys/locking.h>\n"
    "#include <string.h>\n"
    "int main(void) {\n"
    "    WIN32_FIND_DATAA d; WIN32_FILE_ATTRIBUTE_DATA ad;\n"
    "    char alveus[64]; char* pars;\n"
    "    (void)d; (void)ad; (void)alveus; (void)pars;\n"
    "    LARGE_INTEGER p; QueryPerformanceFrequency(&p);\n"
    "    return 0;\n"
    "}\n" },
    { "GetCurrentProcessId",
    "#include <windows.h>\n"
    "#include <psapi.h>\n"
    "#include <io.h>\n"
    "#include <direct.h>\n"
    "#include <fcntl.h>\n"
    "#include <sys/stat.h>\n"
    "#include <sys/locking.h>\n"
    "#include <string.h>\n"
    "int main(void) {\n"
    "    WIN32_FIND_DATAA d; WIN32_FILE_ATTRIBUTE_DATA ad;\n"
    "    char alveus[64]; char* pars;\n"
    "    (void)d; (void)ad; (void)alveus; (void)pars;\n"
    "    GetCurrentProcessId();\n"
    "    return 0;\n"
    "}\n" },
    { "CreateDirectoryA",
    "#include <windows.h>\n"
    "#include <psapi.h>\n"
    "#include <io.h>\n"
    "#include <direct.h>\n"
    "#include <fcntl.h>\n"
    "#include <sys/stat.h>\n"
    "#include <sys/locking.h>\n"
    "#include <string.h>\n"
    "int main(void) {\n"
    "    WIN32_FIND_DATAA d; WIN32_FILE_ATTRIBUTE_DATA ad;\n"
    "    char alveus[64]; char* pars;\n"
    "    (void)d; (void)ad; (void)alveus; (void)pars;\n"
    "    CreateDirectoryA(\"abest_omnino\", 0);\n"
    "    return 0;\n"
    "}\n" },
    { "GetCurrentProcess",
    "#include <windows.h>\n"
    "#include <psapi.h>\n"
    "#include <io.h>\n"
    "#include <direct.h>\n"
    "#include <fcntl.h>\n"
    "#include <sys/stat.h>\n"
    "#include <sys/locking.h>\n"
    "#include <string.h>\n"
    "int main(void) {\n"
    "    WIN32_FIND_DATAA d; WIN32_FILE_ATTRIBUTE_DATA ad;\n"
    "    char alveus[64]; char* pars;\n"
    "    (void)d; (void)ad; (void)alveus; (void)pars;\n"
    "    GetCurrentProcess();\n"
    "    return 0;\n"
    "}\n" },
    { "_putenv_s",
    "#include <windows.h>\n"
    "#include <psapi.h>\n"
    "#include <io.h>\n"
    "#include <direct.h>\n"
    "#include <fcntl.h>\n"
    "#include <sys/stat.h>\n"
    "#include <sys/locking.h>\n"
    "#include <string.h>\n"
    "int main(void) {\n"
    "    WIN32_FIND_DATAA d; WIN32_FILE_ATTRIBUTE_DATA ad;\n"
    "    char alveus[64]; char* pars;\n"
    "    (void)d; (void)ad; (void)alveus; (void)pars;\n"
    "    _putenv_s(\"RHUBARB_PROBA_T\", \"v\");\n"
    "    return 0;\n"
    "}\n" }
};
#define ALIENI_NUMERUS \
    ((s32)(magnitudo(FONTES_HOSPITIS_ALIENI) \
        / magnitudo(FONTES_HOSPITIS_ALIENI[0])))
#endif

/* ansa quam machinula non dedit: NOMINE recusatur */
hic_manens constans character FONS_ANSA_IGNOTA_PROXIMA[] =
    "#include <windows.h>\n"
    "#include <io.h>\n"
    "#include <direct.h>\n"
    "#include <fcntl.h>\n"
    "#include <sys/stat.h>\n"
    "#include <sys/locking.h>\n"
    "#include <string.h>\n"
    "int main(void) {\n"
    "    WIN32_FIND_DATAA d; WIN32_FILE_ATTRIBUTE_DATA ad;\n"
    "    char alveus[64]; char* pars;\n"
    "    (void)d; (void)ad; (void)alveus; (void)pars;\n"
    "    FindNextFileA((HANDLE)12345, &d);\n"
    "    return 0;\n"
    "}\n";
hic_manens constans character FONS_ANSA_IGNOTA_CLAUSA[] =
    "#include <windows.h>\n"
    "#include <io.h>\n"
    "#include <direct.h>\n"
    "#include <fcntl.h>\n"
    "#include <sys/stat.h>\n"
    "#include <sys/locking.h>\n"
    "#include <string.h>\n"
    "int main(void) {\n"
    "    WIN32_FIND_DATAA d; WIN32_FILE_ATTRIBUTE_DATA ad;\n"
    "    char alveus[64]; char* pars;\n"
    "    (void)d; (void)ad; (void)alveus; (void)pars;\n"
    "    FindClose((HANDLE)12345);\n"
    "    return 0;\n"
    "}\n";
/* GetProcessMemoryInfo: ansa quae pseudo-ansa processus currentis non
 * est NOMINE recusatur; mensura falsa item */
hic_manens constans character FONS_MEMORIA_ANSA_ALIENA[] =
    "#include <windows.h>\n"
    "#include <psapi.h>\n"
    "#include <io.h>\n"
    "#include <direct.h>\n"
    "#include <fcntl.h>\n"
    "#include <sys/stat.h>\n"
    "#include <sys/locking.h>\n"
    "#include <string.h>\n"
    "int main(void) {\n"
    "    WIN32_FIND_DATAA d; WIN32_FILE_ATTRIBUTE_DATA ad;\n"
    "    char alveus[64]; char* pars;\n"
    "    (void)d; (void)ad; (void)alveus; (void)pars;\n"
    "    PROCESS_MEMORY_COUNTERS n;\n"
    "    GetProcessMemoryInfo((HANDLE)12345, &n, sizeof(n));\n"
    "    return 0;\n"
    "}\n";
/* tempus in sessione (MACHINULA_RECUSARE_TEMPUS) recusatur */
hic_manens constans character FONS_TEMPUS_SESSIONIS[] =
    "#include <windows.h>\n"
    "#include <psapi.h>\n"
    "#include <io.h>\n"
    "#include <direct.h>\n"
    "#include <fcntl.h>\n"
    "#include <sys/stat.h>\n"
    "#include <sys/locking.h>\n"
    "#include <string.h>\n"
    "int main(void) {\n"
    "    WIN32_FIND_DATAA d; WIN32_FILE_ATTRIBUTE_DATA ad;\n"
    "    char alveus[64]; char* pars;\n"
    "    (void)d; (void)ad; (void)alveus; (void)pars;\n"
    "    FILETIME ft; GetSystemTimeAsFileTime(&ft);\n"
    "    return 0;\n"
    "}\n";
hic_manens constans character FONS_PULSUS_SESSIONIS[] =
    "#include <windows.h>\n"
    "#include <psapi.h>\n"
    "#include <io.h>\n"
    "#include <direct.h>\n"
    "#include <fcntl.h>\n"
    "#include <sys/stat.h>\n"
    "#include <sys/locking.h>\n"
    "#include <string.h>\n"
    "int main(void) {\n"
    "    WIN32_FIND_DATAA d; WIN32_FILE_ATTRIBUTE_DATA ad;\n"
    "    char alveus[64]; char* pars;\n"
    "    (void)d; (void)ad; (void)alveus; (void)pars;\n"
    "    LARGE_INTEGER p; QueryPerformanceCounter(&p);\n"
    "    return 0;\n"
    "}\n";
hic_manens constans character FONS_FREQUENTIA_SESSIONIS[] =
    "#include <windows.h>\n"
    "#include <psapi.h>\n"
    "#include <io.h>\n"
    "#include <direct.h>\n"
    "#include <fcntl.h>\n"
    "#include <sys/stat.h>\n"
    "#include <sys/locking.h>\n"
    "#include <string.h>\n"
    "int main(void) {\n"
    "    WIN32_FIND_DATAA d; WIN32_FILE_ATTRIBUTE_DATA ad;\n"
    "    char alveus[64]; char* pars;\n"
    "    (void)d; (void)ad; (void)alveus; (void)pars;\n"
    "    LARGE_INTEGER p; QueryPerformanceFrequency(&p);\n"
    "    return 0;\n"
    "}\n";
/* GetLastError: valor SERVATUS machinulae, initio zephyrum */
hic_manens constans character FONS_ERROR_INITIALIS[] =
    "#include <windows.h>\n"
    "#include <io.h>\n"
    "#include <direct.h>\n"
    "#include <fcntl.h>\n"
    "#include <sys/stat.h>\n"
    "#include <sys/locking.h>\n"
    "#include <string.h>\n"
    "int main(void) {\n"
    "    WIN32_FIND_DATAA d; WIN32_FILE_ATTRIBUTE_DATA ad;\n"
    "    char alveus[64]; char* pars;\n"
    "    (void)d; (void)ad; (void)alveus; (void)pars;\n"
    "    if (GetLastError() == 0) { return 41; }\n"
    "    return 0;\n"
    "}\n";

#ifdef _WIN32
/* circuitus VERUS per vocationes interpretatas: creare, scribere,
 * quaerere, attributa, renominare, delere. Numeri: SEEK_END 2,
 * ERROR_FILE_NOT_FOUND 2, ERROR_NO_MORE_FILES 18. */
hic_manens constans character FONS_CIRCUITUS_WIN32[] =
    "#include <windows.h>\n"
    "#include <psapi.h>\n"
    "#include <io.h>\n"
    "#include <direct.h>\n"
    "#include <fcntl.h>\n"
    "#include <sys/stat.h>\n"
    "#include <sys/locking.h>\n"
    "#include <string.h>\n"
    "#include <stdlib.h>\n"
    "static const char* AREA = \"%s\";\n"
    "static void via(char* v, const char* cauda) {\n"
    "    strcpy(v, AREA); strcat(v, cauda);\n"
    "}\n"
    "int main(void) {\n"
    "    WIN32_FIND_DATAA d; WIN32_FILE_ATTRIBUTE_DATA ad;\n"
    "    HANDLE h; DWORD at; int f; int n = 0;\n"
    "    char dir[700]; char dir2[700];\n"
    "    char unus[700]; char duo[700];\n"
    "    char abest[700]; char stella[700]; char plena[900];\n"
    "    char cwd[900]; char* pars = 0;\n"
    "    via(dir, \"/dir_w\"); via(dir2, \"/dir_w2\");\n"
    "    via(unus, \"/dir_w/unus.txt\");\n"
    "    via(duo, \"/dir_w/duo.txt\");\n"
    "    via(abest, \"/dir_w/abest.txt\"); via(stella, \"/dir_w/*\");\n"
    "    if (_mkdir(dir) != 0) { return 1; }\n"
    "    f = _open(unus, _O_WRONLY | _O_CREAT | _O_TRUNC | _O_BINARY,\n"
    "        _S_IREAD | _S_IWRITE);\n"
    "    if (f < 0) { return 2; }\n"
    "    if (_write(f, \"salve munde\\n\", 12) != 12) { return 3; }\n"
    "    if (_lseek(f, 0L, 2) != 12L) { return 4; }\n"
    "    if (_lseek(f, 0L, 0) != 0L) { return 5; }\n"
    "    if (_locking(f, _LK_NBLCK, 12L) != 0) { return 6; }\n"
    "    if (_lseek(f, 0L, 0) != 0L) { return 5; }\n"
    "    if (_locking(f, _LK_UNLCK, 12L) != 0) { return 7; }\n"
    "    if (_commit(f) != 0) { return 8; }\n"
    "    if (_close(f) != 0) { return 9; }\n"
    "    at = GetFileAttributesA(unus);\n"
    "    if (at == INVALID_FILE_ATTRIBUTES) { return 10; }\n"
    "    if (at & FILE_ATTRIBUTE_DIRECTORY) { return 11; }\n"
    "    if (!(GetFileAttributesA(dir) & FILE_ATTRIBUTE_DIRECTORY))\n"
    "        { return 12; }\n"
    "    if (!GetFileAttributesExA(unus, GetFileExInfoStandard, &ad))\n"
    "        { return 13; }\n"
    "    if (ad.nFileSizeLow != 12 || ad.nFileSizeHigh != 0)\n"
    "        { return 14; }\n"
    "    if (GetFileAttributesA(abest) != INVALID_FILE_ATTRIBUTES)\n"
    "        { return 15; }\n"
    "    if (GetLastError() != 2) { return 16; }\n"
    "    h = FindFirstFileA(stella, &d);\n"
    "    if (h == INVALID_HANDLE_VALUE) { return 17; }\n"
    "    do {\n"
    "        if (strcmp(d.cFileName, \"unus.txt\") == 0) {\n"
    "            n++;\n"
    "            if (d.nFileSizeLow != 12) { return 18; }\n"
    "        }\n"
    "    } while (FindNextFileA(h, &d));\n"
    "    if (GetLastError() != 18) { return 19; }\n"
    "    if (!FindClose(h)) { return 20; }\n"
    "    if (n != 1) { return 21; }\n"
    "    if (GetFullPathNameA(unus, 900, plena, &pars) == 0)\n"
    "        { return 22; }\n"
    "    if (pars == 0 || strcmp(pars, \"unus.txt\") != 0)\n"
    "        { return 23; }\n"
    "    if (!MoveFileExA(unus, duo, MOVEFILE_REPLACE_EXISTING))\n"
    "        { return 24; }\n"
    "    if (!SetFileAttributesA(duo, FILE_ATTRIBUTE_READONLY))\n"
    "        { return 25; }\n"
    "    if (!(GetFileAttributesA(duo) & FILE_ATTRIBUTE_READONLY))\n"
    "        { return 26; }\n"
    "    if (_chmod(duo, _S_IREAD | _S_IWRITE) != 0) { return 27; }\n"
    "    if (!DeleteFileA(duo)) { return 28; }\n"
    "    if (_mkdir(dir2) != 0) { return 29; }\n"
    "    if (_rmdir(dir2) != 0) { return 30; }\n"
    "    if (!RemoveDirectoryA(dir)) { return 31; }\n"
    "    if (GetFileAttributesA(dir) != INVALID_FILE_ATTRIBUTES)\n"
    "        { return 32; }\n"
    "    if (_getcwd(cwd, 900) == 0) { return 33; }\n"
    "    if (strlen(cwd) == 0) { return 34; }\n"
    "    Sleep(1);\n"
    "    {\n"
    "        FILETIME ft; PROCESS_MEMORY_COUNTERS nm;\n"
    "        ft.dwLowDateTime = 0; ft.dwHighDateTime = 0;\n"
    "        GetSystemTimeAsFileTime(&ft);\n"
    "        if (ft.dwHighDateTime < 30000000) { return 35; }\n"
    "        if (GetCurrentProcessId() == 0) { return 36; }\n"
    "        if (!CreateDirectoryA(dir2, 0)) { return 37; }\n"
    "        if (CreateDirectoryA(dir2, 0)) { return 38; }\n"
    "        if (GetLastError() != 183) { return 39; }\n"
    "        if (!RemoveDirectoryA(dir2)) { return 40; }\n"
    "        nm.WorkingSetSize = 0;\n"
    "        if (!GetProcessMemoryInfo(GetCurrentProcess(), &nm,\n"
    "            sizeof(nm))) { return 41; }\n"
    "        if (nm.WorkingSetSize == 0) { return 42; }\n"
    "        if (_putenv_s(\"RHUBARB_PROBA_T\", \"valor\") != 0)\n"
    "            { return 43; }\n"
    "        if (getenv(\"RHUBARB_PROBA_T\") == 0) { return 44; }\n"
    "        if (strcmp(getenv(\"RHUBARB_PROBA_T\"), \"valor\") != 0)\n"
    "            { return 45; }\n"
    "        (void)_putenv_s(\"RHUBARB_PROBA_T\", \"\");\n"
    "    }\n"
    "    {\n"
    "        LARGE_INTEGER fr; LARGE_INTEGER p1; LARGE_INTEGER p2;\n"
    "        fr.QuadPart = 0; p1.QuadPart = 0; p2.QuadPart = 0;\n"
    "        if (!QueryPerformanceFrequency(&fr)) { return 46; }\n"
    "        if (fr.QuadPart <= 0) { return 47; }\n"
    "        if (!QueryPerformanceCounter(&p1)) { return 48; }\n"
    "        Sleep(2);\n"
    "        if (!QueryPerformanceCounter(&p2)) { return 49; }\n"
    "        if (p2.QuadPart <= p1.QuadPart) { return 50; }\n"
    "    }\n"
    "    return 99;\n"
    "}\n";
#endif

interior vacuum
_sectio_aedificata_windows (
    CredoContextus* c)
{
     LexiconWindows lexicon;
    MachinulaExitus exitus;
                s32 k;

    CREDO_VERUM (silva_c89_formam_hospitis_ponere("windows"));
    CREDO_VERUM (machinula_tabulam_hospitis_ponere("windows"));
    si (!_lexicon_windows_parare(c, &lexicon))
    {
        (vacuum)machinula_tabulam_hospitis_ponere(NIHIL);
        demissio_capita_absentia_ponere(NIHIL, NIHIL);
        redde;
    }

    per (k = ZEPHYRUM; k < MALI_NUMERUS; k++)
    {
        exitus = _cum_capitibus_currere(c, &lexicon,
            FONTES_MONSTRATORIS_MALI[k]);
        si (   exitus.genus != MACHINULA_VITIUM
            || !_continet(exitus.nuntius, "memoria"))
        {
            imprimere("  monstrator malus %d: genus %d\n", (int)k,
                (int)exitus.genus);
        }
        CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_VITIUM);
        CREDO_VERUM (_continet(exitus.nuntius, "memoria"));
    }

    per (k = ZEPHYRUM; k < SESSIONIS_NUMERUS; k++)
    {
        exitus = _cum_capitibus_et_vexillis_currere(c, &lexicon,
            FONTES_SESSIONIS[k].fons, MACHINULA_RECUSARE_SCRIPTURAS);
        si (exitus.genus != MACHINULA_RECUSATIO)
        {
            imprimere("  sessio %s: genus %d\n",
                FONTES_SESSIONIS[k].titulus, (int)exitus.genus);
        }
        CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_RECUSATIO);
        CREDO_VERUM (_continet(exitus.nuntius,
            FONTES_SESSIONIS[k].titulus));
        CREDO_VERUM (_continet(exitus.nuntius,
            "in sessione recusatum"));
    }

    exitus = _cum_capitibus_currere(c, &lexicon,
        FONS_ANSA_IGNOTA_PROXIMA);
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_VITIUM);
    CREDO_VERUM (_continet(exitus.nuntius, "FindNextFileA"));
    exitus = _cum_capitibus_currere(c, &lexicon,
        FONS_ANSA_IGNOTA_CLAUSA);
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_VITIUM);
    CREDO_VERUM (_continet(exitus.nuntius, "FindClose"));

    exitus = _cum_capitibus_currere(c, &lexicon,
        FONS_MEMORIA_ANSA_ALIENA);
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_VITIUM);
    CREDO_VERUM (_continet(exitus.nuntius, "GetProcessMemoryInfo"));
    exitus = _cum_capitibus_et_vexillis_currere(c, &lexicon,
        FONS_TEMPUS_SESSIONIS, MACHINULA_RECUSARE_TEMPUS);
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_RECUSATIO);
    CREDO_VERUM (_continet(exitus.nuntius,
        "GetSystemTimeAsFileTime in sessione recusatum"));
    exitus = _cum_capitibus_et_vexillis_currere(c, &lexicon,
        FONS_PULSUS_SESSIONIS, MACHINULA_RECUSARE_TEMPUS);
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_RECUSATIO);
    CREDO_VERUM (_continet(exitus.nuntius,
        "QueryPerformanceCounter in sessione recusatum"));
    exitus = _cum_capitibus_et_vexillis_currere(c, &lexicon,
        FONS_FREQUENTIA_SESSIONIS, MACHINULA_RECUSARE_TEMPUS);
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_RECUSATIO);
    CREDO_VERUM (_continet(exitus.nuntius,
        "QueryPerformanceFrequency in sessione recusatum"));

    exitus = _cum_capitibus_currere(c, &lexicon, FONS_ERROR_INITIALIS);
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
    CREDO_VERUM (exitus.codex == 41);

#ifndef _WIN32
    per (k = ZEPHYRUM; k < ALIENI_NUMERUS; k++)
    {
        exitus = _cum_capitibus_currere(c, &lexicon,
            FONTES_HOSPITIS_ALIENI[k].fons);
        si (exitus.genus != MACHINULA_RECUSATIO)
        {
            imprimere("  hospes alienus %s: genus %d\n",
                FONTES_HOSPITIS_ALIENI[k].titulus, (int)exitus.genus);
        }
        CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_RECUSATIO);
        CREDO_VERUM (_continet(exitus.nuntius,
            FONTES_HOSPITIS_ALIENI[k].titulus));
        CREDO_VERUM (_continet(exitus.nuntius, "in hoc hospite abest"));
    }
#else
    {
        constans character* area = credo_area(c);
                 character  fons[8192];

        CREDO_NON_NIHIL (area);
        si (area != NIHIL && strlen(area) < 400)
        {
            sprintf(fons, FONS_CIRCUITUS_WIN32, area);
            exitus = _cum_capitibus_currere(c, &lexicon, fons);
            CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
            si (exitus.codex != 99)
            {
                imprimere("  circuitus win32: codex %ld\n",
                    (long)exitus.codex);
            }
            CREDO_VERUM (exitus.codex == 99);
        }
    }
#endif

    demissio_capita_absentia_ponere(NIHIL, NIHIL);
    (vacuum)machinula_tabulam_hospitis_ponere(NIHIL);
}


/* ==================================================
 * PROBARE: processus alii Windows (M6 2b.6, grex II)
 * ================================================== */

/* ansa aut index quem machinula non dedit: NOMINE sistit, in omni
 * hospite, ANTE vocationem */
hic_manens constans FonsNominatus FONTES_ANSAE_FICTAE[] = {
    { "BCryptGenRandom",
    "#include <windows.h>\n"
    "#include <bcrypt.h>\n"
    "int main(void) {\n"
    "    unsigned char b[32];\n"
    "    BCryptGenRandom((BCRYPT_ALG_HANDLE)4096, b, 32, 0);\n"
    "    return 0;\n"
    "}\n" },
    { "CloseHandle",
    "#include <windows.h>\n"
    "#include <string.h>\n"
    "#include <stdlib.h>\n"
    "int main(void) {\n"
    "    static char b[256]; static STARTUPINFOEXA f;\n"
    "    static PROCESS_INFORMATION pi; DWORD d; FILETIME t;\n"
    "    ULONGLONG u; SIZE_T z; HANDLE h;\n"
    "    (void)b; (void)f; (void)pi; (void)d; (void)t; (void)u;\n"
    "    (void)z; (void)h;\n"
    "    CloseHandle((HANDLE)12345);\n"
    "    return 0;\n"
    "}\n" },
    { "ReadFile",
    "#include <windows.h>\n"
    "#include <string.h>\n"
    "#include <stdlib.h>\n"
    "int main(void) {\n"
    "    static char b[256]; static STARTUPINFOEXA f;\n"
    "    static PROCESS_INFORMATION pi; DWORD d; FILETIME t;\n"
    "    ULONGLONG u; SIZE_T z; HANDLE h;\n"
    "    (void)b; (void)f; (void)pi; (void)d; (void)t; (void)u;\n"
    "    (void)z; (void)h;\n"
    "    ReadFile((HANDLE)12345, b, 8, &d, 0);\n"
    "    return 0;\n"
    "}\n" },
    { "PeekNamedPipe",
    "#include <windows.h>\n"
    "#include <string.h>\n"
    "#include <stdlib.h>\n"
    "int main(void) {\n"
    "    static char b[256]; static STARTUPINFOEXA f;\n"
    "    static PROCESS_INFORMATION pi; DWORD d; FILETIME t;\n"
    "    ULONGLONG u; SIZE_T z; HANDLE h;\n"
    "    (void)b; (void)f; (void)pi; (void)d; (void)t; (void)u;\n"
    "    (void)z; (void)h;\n"
    "    PeekNamedPipe((HANDLE)12345, 0, 0, 0, &d, 0);\n"
    "    return 0;\n"
    "}\n" },
    { "SetHandleInformation",
    "#include <windows.h>\n"
    "#include <string.h>\n"
    "#include <stdlib.h>\n"
    "int main(void) {\n"
    "    static char b[256]; static STARTUPINFOEXA f;\n"
    "    static PROCESS_INFORMATION pi; DWORD d; FILETIME t;\n"
    "    ULONGLONG u; SIZE_T z; HANDLE h;\n"
    "    (void)b; (void)f; (void)pi; (void)d; (void)t; (void)u;\n"
    "    (void)z; (void)h;\n"
    "    SetHandleInformation((HANDLE)12345,\n"
    "        HANDLE_FLAG_INHERIT, 0);\n"
    "    return 0;\n"
    "}\n" },
    { "WaitForSingleObject",
    "#include <windows.h>\n"
    "#include <string.h>\n"
    "#include <stdlib.h>\n"
    "int main(void) {\n"
    "    static char b[256]; static STARTUPINFOEXA f;\n"
    "    static PROCESS_INFORMATION pi; DWORD d; FILETIME t;\n"
    "    ULONGLONG u; SIZE_T z; HANDLE h;\n"
    "    (void)b; (void)f; (void)pi; (void)d; (void)t; (void)u;\n"
    "    (void)z; (void)h;\n"
    "    WaitForSingleObject((HANDLE)12345, 0);\n"
    "    return 0;\n"
    "}\n" },
    { "GetExitCodeProcess",
    "#include <windows.h>\n"
    "#include <string.h>\n"
    "#include <stdlib.h>\n"
    "int main(void) {\n"
    "    static char b[256]; static STARTUPINFOEXA f;\n"
    "    static PROCESS_INFORMATION pi; DWORD d; FILETIME t;\n"
    "    ULONGLONG u; SIZE_T z; HANDLE h;\n"
    "    (void)b; (void)f; (void)pi; (void)d; (void)t; (void)u;\n"
    "    (void)z; (void)h;\n"
    "    GetExitCodeProcess((HANDLE)12345, &d);\n"
    "    return 0;\n"
    "}\n" },
    { "GetProcessTimes",
    "#include <windows.h>\n"
    "#include <string.h>\n"
    "#include <stdlib.h>\n"
    "int main(void) {\n"
    "    static char b[256]; static STARTUPINFOEXA f;\n"
    "    static PROCESS_INFORMATION pi; DWORD d; FILETIME t;\n"
    "    ULONGLONG u; SIZE_T z; HANDLE h;\n"
    "    (void)b; (void)f; (void)pi; (void)d; (void)t; (void)u;\n"
    "    (void)z; (void)h;\n"
    "    GetProcessTimes((HANDLE)12345, &t, &t, &t, &t);\n"
    "    return 0;\n"
    "}\n" },
    { "TerminateProcess",
    "#include <windows.h>\n"
    "#include <string.h>\n"
    "#include <stdlib.h>\n"
    "int main(void) {\n"
    "    static char b[256]; static STARTUPINFOEXA f;\n"
    "    static PROCESS_INFORMATION pi; DWORD d; FILETIME t;\n"
    "    ULONGLONG u; SIZE_T z; HANDLE h;\n"
    "    (void)b; (void)f; (void)pi; (void)d; (void)t; (void)u;\n"
    "    (void)z; (void)h;\n"
    "    TerminateProcess(INVALID_HANDLE_VALUE, 1);\n"
    "    return 0;\n"
    "}\n" },
    { "ResumeThread",
    "#include <windows.h>\n"
    "#include <string.h>\n"
    "#include <stdlib.h>\n"
    "int main(void) {\n"
    "    static char b[256]; static STARTUPINFOEXA f;\n"
    "    static PROCESS_INFORMATION pi; DWORD d; FILETIME t;\n"
    "    ULONGLONG u; SIZE_T z; HANDLE h;\n"
    "    (void)b; (void)f; (void)pi; (void)d; (void)t; (void)u;\n"
    "    (void)z; (void)h;\n"
    "    ResumeThread((HANDLE)12345);\n"
    "    return 0;\n"
    "}\n" },
    { "SetInformationJobObject",
    "#include <windows.h>\n"
    "#include <string.h>\n"
    "#include <stdlib.h>\n"
    "int main(void) {\n"
    "    static char b[256]; static STARTUPINFOEXA f;\n"
    "    static PROCESS_INFORMATION pi; DWORD d; FILETIME t;\n"
    "    ULONGLONG u; SIZE_T z; HANDLE h;\n"
    "    (void)b; (void)f; (void)pi; (void)d; (void)t; (void)u;\n"
    "    (void)z; (void)h;\n"
    "    SetInformationJobObject((HANDLE)12345,\n"
    "        JobObjectExtendedLimitInformation, b, 8);\n"
    "    return 0;\n"
    "}\n" },
    { "QueryInformationJobObject",
    "#include <windows.h>\n"
    "#include <string.h>\n"
    "#include <stdlib.h>\n"
    "int main(void) {\n"
    "    static char b[256]; static STARTUPINFOEXA f;\n"
    "    static PROCESS_INFORMATION pi; DWORD d; FILETIME t;\n"
    "    ULONGLONG u; SIZE_T z; HANDLE h;\n"
    "    (void)b; (void)f; (void)pi; (void)d; (void)t; (void)u;\n"
    "    (void)z; (void)h;\n"
    "    QueryInformationJobObject(0,\n"
    "        JobObjectBasicProcessIdList, b, 8, 0);\n"
    "    return 0;\n"
    "}\n" },
    { "AssignProcessToJobObject",
    "#include <windows.h>\n"
    "#include <string.h>\n"
    "#include <stdlib.h>\n"
    "int main(void) {\n"
    "    static char b[256]; static STARTUPINFOEXA f;\n"
    "    static PROCESS_INFORMATION pi; DWORD d; FILETIME t;\n"
    "    ULONGLONG u; SIZE_T z; HANDLE h;\n"
    "    (void)b; (void)f; (void)pi; (void)d; (void)t; (void)u;\n"
    "    (void)z; (void)h;\n"
    "    AssignProcessToJobObject((HANDLE)12345,\n"
    "        (HANDLE)12345);\n"
    "    return 0;\n"
    "}\n" },
    { "TerminateJobObject",
    "#include <windows.h>\n"
    "#include <string.h>\n"
    "#include <stdlib.h>\n"
    "int main(void) {\n"
    "    static char b[256]; static STARTUPINFOEXA f;\n"
    "    static PROCESS_INFORMATION pi; DWORD d; FILETIME t;\n"
    "    ULONGLONG u; SIZE_T z; HANDLE h;\n"
    "    (void)b; (void)f; (void)pi; (void)d; (void)t; (void)u;\n"
    "    (void)z; (void)h;\n"
    "    TerminateJobObject((HANDLE)12345, 1);\n"
    "    return 0;\n"
    "}\n" },
    { "DeleteProcThreadAttributeList",
    "#include <windows.h>\n"
    "#include <string.h>\n"
    "#include <stdlib.h>\n"
    "int main(void) {\n"
    "    static char b[256]; static STARTUPINFOEXA f;\n"
    "    static PROCESS_INFORMATION pi; DWORD d; FILETIME t;\n"
    "    ULONGLONG u; SIZE_T z; HANDLE h;\n"
    "    (void)b; (void)f; (void)pi; (void)d; (void)t; (void)u;\n"
    "    (void)z; (void)h;\n"
    "    "
    "DeleteProcThreadAttributeList((LPPROC_THREAD_ATTRIBUTE_LIST)b);\n"
    "    return 0;\n"
    "}\n" },
    { "UpdateProcThreadAttribute",
    "#include <windows.h>\n"
    "#include <string.h>\n"
    "#include <stdlib.h>\n"
    "int main(void) {\n"
    "    static char b[256]; static STARTUPINFOEXA f;\n"
    "    static PROCESS_INFORMATION pi; DWORD d; FILETIME t;\n"
    "    ULONGLONG u; SIZE_T z; HANDLE h;\n"
    "    (void)b; (void)f; (void)pi; (void)d; (void)t; (void)u;\n"
    "    (void)z; (void)h;\n"
    "    UpdateProcThreadAttribute((LPPROC_THREAD_ATTRIBUTE_LIST)b,\n"
    "        0, PROC_THREAD_ATTRIBUTE_HANDLE_LIST, b, 8, 0,\n"
    "        0);\n"
    "    return 0;\n"
    "}\n" },
    { "CreateProcessA",
    "#include <windows.h>\n"
    "#include <string.h>\n"
    "#include <stdlib.h>\n"
    "int main(void) {\n"
    "    static char b[256]; static STARTUPINFOEXA f;\n"
    "    static PROCESS_INFORMATION pi; DWORD d; FILETIME t;\n"
    "    ULONGLONG u; SIZE_T z; HANDLE h;\n"
    "    (void)b; (void)f; (void)pi; (void)d; (void)t; (void)u;\n"
    "    (void)z; (void)h;\n"
    "    f.StartupInfo.dwFlags = STARTF_USESTDHANDLES;\n"
    "        f.StartupInfo.hStdInput = (HANDLE)12345;\n"
    "        CreateProcessA(\"x\", 0, 0, 0, 0, 0, 0, 0,\n"
    "        &f.StartupInfo, &pi);\n"
    "    return 0;\n"
    "}\n" },
    { "CreateProcessA",
    "#include <windows.h>\n"
    "#include <string.h>\n"
    "#include <stdlib.h>\n"
    "int main(void) {\n"
    "    static char b[256]; static STARTUPINFOEXA f;\n"
    "    static PROCESS_INFORMATION pi; DWORD d; FILETIME t;\n"
    "    ULONGLONG u; SIZE_T z; HANDLE h;\n"
    "    (void)b; (void)f; (void)pi; (void)d; (void)t; (void)u;\n"
    "    (void)z; (void)h;\n"
    "    f.lpAttributeList = (LPPROC_THREAD_ATTRIBUTE_LIST)b;\n"
    "        CreateProcessA(\"x\", 0, 0, 0, 0,\n"
    "        EXTENDED_STARTUPINFO_PRESENT, 0, 0,\n"
    "        &f.StartupInfo, &pi);\n"
    "    return 0;\n"
    "}\n" }
};
#define FONTES_ANSAE_FICTAE_NUMERUS \
    ((s32)(magnitudo(FONTES_ANSAE_FICTAE) \
        / magnitudo(FONTES_ANSAE_FICTAE[0])))

/* sessio recusat; extra Windows sine sessione hospes abest */
hic_manens constans FonsNominatus FONTES_PROCESSUS_ALIENI[] = {
    { "BCryptGenRandom",
    "#include <windows.h>\n"
    "#include <bcrypt.h>\n"
    "int main(void) {\n"
    "    unsigned char b[32];\n"
    "    BCryptGenRandom(0, b, 32,\n"
    "        BCRYPT_USE_SYSTEM_PREFERRED_RNG);\n"
    "    return 0;\n"
    "}\n" },
    { "QueryUnbiasedInterruptTime",
    "#include <windows.h>\n"
    "#include <string.h>\n"
    "#include <stdlib.h>\n"
    "int main(void) {\n"
    "    static char b[256]; static STARTUPINFOEXA f;\n"
    "    static PROCESS_INFORMATION pi; DWORD d; FILETIME t;\n"
    "    ULONGLONG u; SIZE_T z; HANDLE h;\n"
    "    (void)b; (void)f; (void)pi; (void)d; (void)t; (void)u;\n"
    "    (void)z; (void)h;\n"
    "    QueryUnbiasedInterruptTime(&u);\n"
    "    return 0;\n"
    "}\n" },
    { "GetSystemDirectoryA",
    "#include <windows.h>\n"
    "#include <string.h>\n"
    "#include <stdlib.h>\n"
    "int main(void) {\n"
    "    static char b[256]; static STARTUPINFOEXA f;\n"
    "    static PROCESS_INFORMATION pi; DWORD d; FILETIME t;\n"
    "    ULONGLONG u; SIZE_T z; HANDLE h;\n"
    "    (void)b; (void)f; (void)pi; (void)d; (void)t; (void)u;\n"
    "    (void)z; (void)h;\n"
    "    GetSystemDirectoryA(b, 64);\n"
    "    return 0;\n"
    "}\n" },
    { "_stricmp",
    "#include <windows.h>\n"
    "#include <string.h>\n"
    "#include <stdlib.h>\n"
    "int main(void) {\n"
    "    static char b[256]; static STARTUPINFOEXA f;\n"
    "    static PROCESS_INFORMATION pi; DWORD d; FILETIME t;\n"
    "    ULONGLONG u; SIZE_T z; HANDLE h;\n"
    "    (void)b; (void)f; (void)pi; (void)d; (void)t; (void)u;\n"
    "    (void)z; (void)h;\n"
    "    _stricmp(\"a\", \"A\");\n"
    "    return 0;\n"
    "}\n" },
    { "CreatePipe",
    "#include <windows.h>\n"
    "#include <string.h>\n"
    "#include <stdlib.h>\n"
    "int main(void) {\n"
    "    static char b[256]; static STARTUPINFOEXA f;\n"
    "    static PROCESS_INFORMATION pi; DWORD d; FILETIME t;\n"
    "    ULONGLONG u; SIZE_T z; HANDLE h;\n"
    "    (void)b; (void)f; (void)pi; (void)d; (void)t; (void)u;\n"
    "    (void)z; (void)h;\n"
    "    CreatePipe(&h, &h, 0, 0);\n"
    "    return 0;\n"
    "}\n" },
    { "CreateFileA",
    "#include <windows.h>\n"
    "#include <string.h>\n"
    "#include <stdlib.h>\n"
    "int main(void) {\n"
    "    static char b[256]; static STARTUPINFOEXA f;\n"
    "    static PROCESS_INFORMATION pi; DWORD d; FILETIME t;\n"
    "    ULONGLONG u; SIZE_T z; HANDLE h;\n"
    "    (void)b; (void)f; (void)pi; (void)d; (void)t; (void)u;\n"
    "    (void)z; (void)h;\n"
    "    CreateFileA(\"NUL\", GENERIC_READ, FILE_SHARE_READ, 0,\n"
    "        OPEN_EXISTING, 0, 0);\n"
    "    return 0;\n"
    "}\n" },
    { "OpenProcess",
    "#include <windows.h>\n"
    "#include <string.h>\n"
    "#include <stdlib.h>\n"
    "int main(void) {\n"
    "    static char b[256]; static STARTUPINFOEXA f;\n"
    "    static PROCESS_INFORMATION pi; DWORD d; FILETIME t;\n"
    "    ULONGLONG u; SIZE_T z; HANDLE h;\n"
    "    (void)b; (void)f; (void)pi; (void)d; (void)t; (void)u;\n"
    "    (void)z; (void)h;\n"
    "    OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, 0,\n"
    "        4);\n"
    "    return 0;\n"
    "}\n" },
    { "CreateJobObjectA",
    "#include <windows.h>\n"
    "#include <string.h>\n"
    "#include <stdlib.h>\n"
    "int main(void) {\n"
    "    static char b[256]; static STARTUPINFOEXA f;\n"
    "    static PROCESS_INFORMATION pi; DWORD d; FILETIME t;\n"
    "    ULONGLONG u; SIZE_T z; HANDLE h;\n"
    "    (void)b; (void)f; (void)pi; (void)d; (void)t; (void)u;\n"
    "    (void)z; (void)h;\n"
    "    CreateJobObjectA(0, 0);\n"
    "    return 0;\n"
    "}\n" },
    { "InitializeProcThreadAttributeList",
    "#include <windows.h>\n"
    "#include <string.h>\n"
    "#include <stdlib.h>\n"
    "int main(void) {\n"
    "    static char b[256]; static STARTUPINFOEXA f;\n"
    "    static PROCESS_INFORMATION pi; DWORD d; FILETIME t;\n"
    "    ULONGLONG u; SIZE_T z; HANDLE h;\n"
    "    (void)b; (void)f; (void)pi; (void)d; (void)t; (void)u;\n"
    "    (void)z; (void)h;\n"
    "    InitializeProcThreadAttributeList(0, 1, 0, &z);\n"
    "    return 0;\n"
    "}\n" },
    { "CreateProcessA",
    "#include <windows.h>\n"
    "#include <string.h>\n"
    "#include <stdlib.h>\n"
    "int main(void) {\n"
    "    static char b[256]; static STARTUPINFOEXA f;\n"
    "    static PROCESS_INFORMATION pi; DWORD d; FILETIME t;\n"
    "    ULONGLONG u; SIZE_T z; HANDLE h;\n"
    "    (void)b; (void)f; (void)pi; (void)d; (void)t; (void)u;\n"
    "    (void)z; (void)h;\n"
    "    CreateProcessA(\"x\", 0, 0, 0, 0, 0, \"A=B\\0C=D\\0\", 0,\n"
    "        &f.StartupInfo, &pi);\n"
    "    return 0;\n"
    "}\n" }
};
#define FONTES_PROCESSUS_ALIENI_NUMERUS \
    ((s32)(magnitudo(FONTES_PROCESSUS_ALIENI) \
        / magnitudo(FONTES_PROCESSUS_ALIENI[0])))

#ifdef _WIN32
/* circuitus VERUS: infans cmd.exe cum fistula, indice ansarum,
 * opere, ambitu suo; deinde infans occisus. ERROR_BROKEN_PIPE 109. */
hic_manens constans character FONS_CIRCUITUS_PROCESSUS[] =
    "#include <windows.h>\n"
    "#include <bcrypt.h>\n"
    "#include <string.h>\n"
    "#include <stdlib.h>\n"
    "int main(void) {\n"
    "    SECURITY_ATTRIBUTES s; STARTUPINFOEXA f; "
    "PROCESS_INFORMATION pi;\n"
    "    JOBOBJECT_EXTENDED_LIMIT_INFORMATION jl;\n"
    "    union { JOBOBJECT_BASIC_PROCESS_ID_LIST i; ULONG_PTR "
    "s[20]; } q;\n"
    "    LPPROC_THREAD_ATTRIBUTE_LIST index; SIZE_T z = 0;\n"
    "    HANDLE r = 0; HANDLE w = 0; HANDLE nul; HANDLE job; "
    "HANDLE o;\n"
    "    HANDLE tres[2]; DWORD n = 0; DWORD c = 0; char via[300];\n"
    "    char linea[64]; char b[64]; ULONGLONG u1 = 0; ULONGLONG "
    "u2 = 0;\n"
    "    FILETIME t1; FILETIME t2; FILETIME t3; FILETIME t4; int k;\n"
    "    if (_stricmp(\"Rhu.EXE\", \"rhu.exe\") != 0) { return 1; }\n"
    "    if (_stricmp(\"a\", \"b\") >= 0) { return 2; }\n"
    "    if (!QueryUnbiasedInterruptTime(&u1) || u1 == 0) { return "
    "3; }\n"
    "    if (GetSystemDirectoryA(via, 260) == 0) { return 4; }\n"
    "    strcat(via, \"\\\\cmd.exe\");\n"
    "    strcpy(linea, \"cmd.exe /d /c \\\"set PROBA& exit 7\\\"\");\n"
    "    memset(&s, 0, sizeof(s)); s.nLength = sizeof(s);\n"
    "    s.bInheritHandle = TRUE;\n"
    "    if (!CreatePipe(&r, &w, &s, 0)) { return 5; }\n"
    "    if (!SetHandleInformation(r, HANDLE_FLAG_INHERIT, 0)) { "
    "return 6; }\n"
    "    nul = CreateFileA(\"NUL\", GENERIC_READ, FILE_SHARE_READ\n"
    "        | FILE_SHARE_WRITE, &s, OPEN_EXISTING, 0, 0);\n"
    "    if (nul == INVALID_HANDLE_VALUE) { return 7; }\n"
    "    if (CreateFileA(\"Z:\\\\abest\\\\omnino\", GENERIC_READ, "
    "0, 0,\n"
    "        OPEN_EXISTING, 0, 0) != INVALID_HANDLE_VALUE) { "
    "return 8; }\n"
    "    if (GetLastError() != ERROR_PATH_NOT_FOUND) { return 9; }\n"
    "    (void)InitializeProcThreadAttributeList(0, 1, 0, &z);\n"
    "    if (z == 0) { return 10; }\n"
    "    index = (LPPROC_THREAD_ATTRIBUTE_LIST)malloc(z);\n"
    "    if (!InitializeProcThreadAttributeList(index, 1, 0, &z))\n"
    "        { return 11; }\n"
    "    tres[0] = nul; tres[1] = w;\n"
    "    if (!UpdateProcThreadAttribute(index, 0,\n"
    "        PROC_THREAD_ATTRIBUTE_HANDLE_LIST, tres, "
    "sizeof(tres), 0, 0))\n"
    "        { return 12; }\n"
    "    memset(&f, 0, sizeof(f)); f.StartupInfo.cb = sizeof(f);\n"
    "    f.StartupInfo.dwFlags = STARTF_USESTDHANDLES;\n"
    "    f.StartupInfo.hStdInput = nul; f.StartupInfo.hStdOutput = w;\n"
    "    f.StartupInfo.hStdError = w; f.lpAttributeList = index;\n"
    "    if (CreateProcessA(\"Z:\\\\abest.exe\", 0, 0, 0, TRUE,\n"
    "        EXTENDED_STARTUPINFO_PRESENT, 0, 0, &f.StartupInfo, "
    "&pi))\n"
    "        { return 13; }\n"
    "    if (GetLastError() == 0) { return 14; }\n"
    "    if (!CreateProcessA(via, linea, 0, 0, TRUE,\n"
    "        EXTENDED_STARTUPINFO_PRESENT | CREATE_SUSPENDED,\n"
    "        \"PROBA=salve\\0\", 0, &f.StartupInfo, &pi)) { return "
    "15; }\n"
    "    DeleteProcThreadAttributeList(index);\n"
    "    job = CreateJobObjectA(0, 0);\n"
    "    if (job == 0) { return 16; }\n"
    "    memset(&jl, 0, sizeof(jl));\n"
    "    jl.BasicLimitInformation.LimitFlags\n"
    "        = JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE;\n"
    "    if (!SetInformationJobObject(job,\n"
    "        JobObjectExtendedLimitInformation, &jl, sizeof(jl)))\n"
    "        { return 17; }\n"
    "    if (!AssignProcessToJobObject(job, pi.hProcess)) { return "
    "18; }\n"
    "    if (!QueryInformationJobObject(job, "
    "JobObjectBasicProcessIdList,\n"
    "        &q, sizeof(q), 0)) { return 19; }\n"
    "    if (q.i.NumberOfProcessIdsInList != 1) { return 20; }\n"
    "    if (q.i.ProcessIdList[0] != (ULONG_PTR)pi.dwProcessId)\n"
    "        { return 21; }\n"
    "    if (WaitForSingleObject(pi.hProcess, 0) != WAIT_TIMEOUT)\n"
    "        { return 22; }\n"
    "    if (!GetExitCodeProcess(pi.hProcess, &c) || c != "
    "STILL_ACTIVE)\n"
    "        { return 23; }\n"
    "    o = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE,\n"
    "        pi.dwProcessId);\n"
    "    if (o == 0) { return 24; }\n"
    "    if (!GetProcessTimes(o, &t1, &t2, &t3, &t4)) { return 25; }\n"
    "    if (t1.dwHighDateTime < 30000000) { return 26; }\n"
    "    if (!CloseHandle(o) || !CloseHandle(w) || !CloseHandle(nul))\n"
    "        { return 27; }\n"
    "    if (ResumeThread(pi.hThread) != 1) { return 28; }\n"
    "    if (WaitForSingleObject(pi.hProcess, 20000) != "
    "WAIT_OBJECT_0)\n"
    "        { return 29; }\n"
    "    if (!GetExitCodeProcess(pi.hProcess, &c) || c != 7)\n"
    "        { return 30; }\n"
    "    if (!PeekNamedPipe(r, 0, 0, 0, &n, 0) || n != 13) { "
    "return 31; }\n"
    "    if (!ReadFile(r, b, 63, &n, 0) || n != 13) { return 32; }\n"
    "    if (memcmp(b, \"PROBA=salve\\r\\n\", 13) != 0) { return "
    "33; }\n"
    "    if (PeekNamedPipe(r, 0, 0, 0, &n, 0)) { return 34; }\n"
    "    if (GetLastError() != 109) { return 35; }\n"
    "    if (!TerminateJobObject(job, 1)) { return 36; }\n"
    "    if (!CloseHandle(r) || !CloseHandle(job)\n"
    "        || !CloseHandle(pi.hThread) || "
    "!CloseHandle(pi.hProcess))\n"
    "        { return 37; }\n"
    "    strcpy(linea, \"cmd.exe /d /c pause\");\n"
    "    memset(&f, 0, sizeof(f)); f.StartupInfo.cb = 104;\n"
    "    if (!CreateProcessA(via, linea, 0, 0, FALSE, "
    "CREATE_SUSPENDED, 0,\n"
    "        0, &f.StartupInfo, &pi)) { return 38; }\n"
    "    if (!TerminateProcess(pi.hProcess, 5)) { return 39; }\n"
    "    if (WaitForSingleObject(pi.hProcess, 20000) != "
    "WAIT_OBJECT_0)\n"
    "        { return 40; }\n"
    "    if (!GetExitCodeProcess(pi.hProcess, &c) || c != 5)\n"
    "        { return 41; }\n"
    "    if (!QueryUnbiasedInterruptTime(&u2) || u2 <= u1) { "
    "return 42; }\n"
    "    memset(b, 0, sizeof(b));\n"
    "    if (BCryptGenRandom(0, (PUCHAR)b, 32,\n"
    "        BCRYPT_USE_SYSTEM_PREFERRED_RNG) != 0) { return 43; }\n"
    "    if (BCryptGenRandom(0, (PUCHAR)b + 32, 32,\n"
    "        BCRYPT_USE_SYSTEM_PREFERRED_RNG) != 0) { return 44; }\n"
    "    if (memcmp(b, b + 32, 32) == 0) { return 45; }\n"
    "    k = 99;\n"
    "    return k;\n"
    "}\n";
#endif

/* quae in sessione licent */
interior b32
_in_sessione_licet (
    constans character* titulus)
{
    redde (b32)(   strcmp(titulus, "GetSystemDirectoryA") == ZEPHYRUM
                || strcmp(titulus, "_stricmp") == ZEPHYRUM);
}

interior vacuum
_sectio_processus_windows (
    CredoContextus* c)
{
     LexiconWindows lexicon;
    MachinulaExitus exitus;
                s32 k;

    CREDO_VERUM (silva_c89_formam_hospitis_ponere("windows"));
    CREDO_VERUM (machinula_tabulam_hospitis_ponere("windows"));
    si (!_lexicon_windows_parare(c, &lexicon))
    {
        (vacuum)machinula_tabulam_hospitis_ponere(NIHIL);
        demissio_capita_absentia_ponere(NIHIL, NIHIL);
        redde;
    }

    per (k = ZEPHYRUM; k < FONTES_ANSAE_FICTAE_NUMERUS; k++)
    {
        exitus = _cum_capitibus_currere(c, &lexicon,
            FONTES_ANSAE_FICTAE[k].fons);
        si (   exitus.genus != MACHINULA_VITIUM
            || !_continet(exitus.nuntius, "insan"))
        {
            imprimere("  ansa ficta %s: genus %d (%.*s)\n",
                FONTES_ANSAE_FICTAE[k].titulus, (int)exitus.genus,
                (int)exitus.nuntius.mensura,
                (constans character*)exitus.nuntius.datum);
        }
        CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_VITIUM);
        CREDO_VERUM (_continet(exitus.nuntius,
            FONTES_ANSAE_FICTAE[k].titulus));
        CREDO_VERUM (_continet(exitus.nuntius, "insan"));
    }

    per (k = ZEPHYRUM; k < FONTES_PROCESSUS_ALIENI_NUMERUS; k++)
    {
        constans character* titulus =
            FONTES_PROCESSUS_ALIENI[k].titulus;

        si (!_in_sessione_licet(titulus))
        {
            exitus = _cum_capitibus_et_vexillis_currere(c, &lexicon,
                FONTES_PROCESSUS_ALIENI[k].fons,
                MACHINULA_RECUSARE_PROCESSUS
                    | MACHINULA_RECUSARE_DESCRIPTORES
                    | MACHINULA_RECUSARE_TEMPUS);
            CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_RECUSATIO);
            CREDO_VERUM (_continet(exitus.nuntius, titulus));
            CREDO_VERUM (_continet(exitus.nuntius,
                "in sessione recusatum"));
        }
#ifndef _WIN32
        exitus = _cum_capitibus_currere(c, &lexicon,
            FONTES_PROCESSUS_ALIENI[k].fons);
        CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_RECUSATIO);
        CREDO_VERUM (_continet(exitus.nuntius, titulus));
        CREDO_VERUM (_continet(exitus.nuntius, "in hoc hospite abest"));
#endif
    }

#ifdef _WIN32
    exitus = _cum_capitibus_currere(c, &lexicon,
        FONS_CIRCUITUS_PROCESSUS);
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
    si (exitus.codex != 99)
    {
        imprimere("  circuitus processus: codex %ld (%.*s)\n",
            (long)exitus.codex, (int)exitus.nuntius.mensura,
            (constans character*)exitus.nuntius.datum);
    }
    CREDO_VERUM (exitus.codex == 99);
#endif

    demissio_capita_absentia_ponere(NIHIL, NIHIL);
    (vacuum)machinula_tabulam_hospitis_ponere(NIHIL);
}


/* M6 II.7b: via PRAEPARATORIS (sessio, vindex_onerator).
 * Praeparator lexicon hospitis ipse componit; ante hoc opus index
 * capitum absentium per eam viam non ponebatur, ergo '#include
 * <unistd.h>' in Windows tacite transibat. cfg.hospes hospitem
 * nominat (NIHIL = nativus), ergo in OMNI hospite probatur: textus
 * compositus signum absentiae fert et praeparatio hospitem servat -
 * ex his consumptor indicem ponit (sessio ipsa:
 * probatio_officina_sessio 'capita absentia'). */
interior vacuum
_sectio_praeparator_capita (
    CredoContextus* c)
{
             LexiconWindows  lexicon;
            MachinulaExitus  exitus;
                Praeparatio  praeparatio;
    PraeparatorConfiguratio  cfg;
         constans character* radix = getenv("RHUBARB_RADIX");

    CREDO_VERUM (silva_c89_formam_hospitis_ponere("windows"));
    CREDO_VERUM (machinula_tabulam_hospitis_ponere("windows"));
    si (!_lexicon_windows_parare(c, &lexicon))
    {
        (vacuum)machinula_tabulam_hospitis_ponere(NIHIL);
        (vacuum)silva_c89_formam_hospitis_ponere(NIHIL);
        demissio_capita_absentia_ponere(NIHIL, NIHIL);
        redde;
    }

    /* index sublatus: programma currit */
    demissio_capita_absentia_ponere(NIHIL, NIHIL);
    exitus = _cum_capitibus_currere(c, &lexicon, FONS_POSIX_SOLIUS);
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);

    /* praeparatio pro hospite "windows": index positus, caput NOMINE
     * recusatur */
    memset(&cfg, ZEPHYRUM, magnitudo(PraeparatorConfiguratio));
    cfg.radix           = (radix != NIHIL) ? radix : ".";
    cfg.cum_posix       = I;
    cfg.sine_capitibus  = I;
    cfg.hospes          = "windows";
    CREDO_VERUM (praeparator_praeparare(&praeparatio, c->piscina,
        &cfg) != ZEPHYRUM);
    CREDO_NON_NIHIL (praeparatio.hospes);
    demissio_capita_absentia_ex_lexico(praeparatio.fons_posix,
        praeparatio.hospes);
    exitus = _cum_capitibus_currere(c, &lexicon, FONS_POSIX_SOLIUS);
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_SISTERE);
    CREDO_VERUM (_continet(exitus.nuntius, "<unistd.h>"));
    CREDO_VERUM (_continet(exitus.nuntius, "windows"));
    CREDO_VERUM (_continet(exitus.nuntius, "abest"));
    praeparator_destruere(&praeparatio);

    /* praeparatio pro hospite "macos" (supplemento caret): index
     * vacuatur, idem programma iterum currit */
    cfg.hospes = "macos";
    CREDO_VERUM (praeparator_praeparare(&praeparatio, c->piscina,
        &cfg) != ZEPHYRUM);
    demissio_capita_absentia_ex_lexico(praeparatio.fons_posix,
        praeparatio.hospes);
    exitus = _cum_capitibus_currere(c, &lexicon, FONS_POSIX_SOLIUS);
    CREDO_AEQUALIS_S32 (exitus.genus, MACHINULA_BENE);
    praeparator_destruere(&praeparatio);

    demissio_capita_absentia_ponere(NIHIL, NIHIL);
    (vacuum)machinula_tabulam_hospitis_ponere(NIHIL);
    (vacuum)silva_c89_formam_hospitis_ponere(NIHIL);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "windows", _sectio_windows, _silvam_parare, _silvam_purgare,
      NIHIL, NIHIL },
    { "macos", _sectio_macos, _silvam_parare, _silvam_purgare, NIHIL,
      NIHIL },
    { "linux", _sectio_linux, _silvam_parare, _silvam_purgare, NIHIL,
      NIHIL },
    { "nativa", _sectio_nativa, _silvam_parare, _silvam_purgare, NIHIL,
      NIHIL },
    { "tabula aedificatorum", _sectio_tabula, _silvam_parare,
      _silvam_purgare, NIHIL, NIHIL },
    { "capita windows", _sectio_capita_windows, _silvam_parare,
      _silvam_purgare, NIHIL, NIHIL },
    { "aedificata windows", _sectio_aedificata_windows, _silvam_parare,
      _silvam_purgare, "gravis", NIHIL },
    { "processus windows", _sectio_processus_windows, _silvam_parare,
      _silvam_purgare, "gravis", NIHIL },
    { "capita per praeparatorem", _sectio_praeparator_capita,
      _silvam_parare, _silvam_purgare, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("officina_forma_hospitis", SECTIONES);
}
