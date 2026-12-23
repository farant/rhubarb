/* probatio_officina_amalgama.c - prooemium amalgamatis COMMISSI et
 * hospites (M6 gradus 2, opus 5)
 *
 * Amalgama una plagula est quae in omni hospite compilari debet.
 * Capita systematis in prooemium tolluntur; caput quod hospes unus
 * solus habet sub custode eius stare debet, aliter compilator
 * alterius hospitis in prima linea cadit. Haec probatio prooemium
 * officina/amalgama/officina.c legit:
 *   - caput POSIX solius numquam nudum (sine custode qui Windows
 *     excludit);
 *   - caput Windows solius numquam extra 'defined(_WIN32)';
 *   - <windows.h> adest (corpora Windows eo egent).
 * Compilatio vera sub cl in Alienware currit (decretum D6); haec
 * probatio in domo errorem eundem ante capit. */

#include "latina.h"
#include "lectiones.h"   /* lectiones_fopen: canalis (examen 96) */
#include "credo.h"

#include <stdio.h>
#include <string.h>

hic_manens constans character* constans CAPITA_POSIX[] = {
    "unistd.h", "sys/time.h", "sys/wait.h", "dirent.h", "poll.h",
    "sys/ucontext.h", "sys/mman.h", "pthread.h",
    "libkern/OSCacheControl.h", NIHIL
};
hic_manens constans character* constans CAPITA_WINDOWS[] = {
    "windows.h", "io.h", "direct.h", "process.h", NIHIL
};

interior b32
_in_indice (
    constans character* constans* index,
              constans character* titulus)
{
    s32 k;

    per (k = ZEPHYRUM; index[k] != NIHIL; k++)
    {
        si (strcmp(index[k], titulus) == ZEPHYRUM)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

interior vacuum
_sectio_prooemii (
    CredoContextus* c)
{
         FILE* plagula;
    character  linea[DXII];
    character  custos[CCLVI];
          s32  altitudo        = ZEPHYRUM;
          s32  includenda      = ZEPHYRUM;
          b32  windows_adest   = FALSUM;

    (vacuum)c;
    custos[ZEPHYRUM] = '\0';
    plagula = lectiones_fopen("officina/amalgama/officina.c", "r");
    CREDO_NON_NIHIL (plagula);
    si (plagula == NIHIL)
    {
        redde;
    }
    dum (fgets(linea, (integer)magnitudo(linea), plagula) != NIHIL)
    {
        character titulus[CXXVIII];

        /* finis prooemii: caput publicum incipit */
        si (strstr(linea, "officina.h (verbatim)") != NIHIL)
        {
            frange;
        }
        si (strncmp(linea, "#if ", IV) == ZEPHYRUM)
        {
            si (altitudo == ZEPHYRUM)
            {
                strncpy(custos, linea + IV, magnitudo(custos) - I);
                custos[magnitudo(custos) - I] = '\0';
            }
            altitudo++;
            perge;
        }
        si (strncmp(linea, "#endif", VI) == ZEPHYRUM)
        {
            altitudo--;
            si (altitudo == ZEPHYRUM)
            {
                custos[ZEPHYRUM] = '\0';
            }
            perge;
        }
        si (sscanf(linea, "#include <%127[^>]>", titulus) != I)
        {
            perge;
        }
        includenda++;
        si (_in_indice(CAPITA_POSIX, titulus))
        {
            b32 tutum =    strstr(custos, "!defined(_WIN32)") != NIHIL
                        || strstr(custos, "defined(__APPLE__)") != NIHIL
                        || strstr(custos, "defined(__linux__)")
                            != NIHIL;

            si (!tutum)
            {
                imprimere("  NUDUM (POSIX): <%s> custos '%s'\n",
                    titulus, custos);
            }
            CREDO_VERUM (tutum);
        }
        si (_in_indice(CAPITA_WINDOWS, titulus))
        {
            b32 tutum = strncmp(custos, "defined(_WIN32)", XV)
                == ZEPHYRUM;

            si (!tutum)
            {
                imprimere("  NUDUM (Windows): <%s> custos '%s'\n",
                    titulus, custos);
            }
            CREDO_VERUM (tutum);
            si (strcmp(titulus, "windows.h") == ZEPHYRUM)
            {
                windows_adest = VERUM;
            }
        }
    }
    fclose(plagula);
    CREDO_AEQUALIS_S32 (altitudo, ZEPHYRUM);
    CREDO_VERUM (includenda >= X);
    CREDO_VERUM (windows_adest);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "prooemium et hospites", _sectio_prooemii, NIHIL, NIHIL, NIHIL,
      NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("officina_amalgama", SECTIONES);
}
