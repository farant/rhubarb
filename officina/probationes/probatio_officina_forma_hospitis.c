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
        MachinulaExitus exitus;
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

#define TABULA_PLENA_POSIX    112
#define TABULA_PLENA_WINDOWS  (TABULA_PLENA_POSIX - ABSENTIA_NUMERUS)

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
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("officina_forma_hospitis", SECTIONES);
}
