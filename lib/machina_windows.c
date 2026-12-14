/*
 * machina_windows.c - Identitas machinae sub Windows: fons platformae
 * et nota. Nucleus purus et identitas persistens in machina.c sunt.
 *
 * FONS: MachineGuid in registro systematis
 * (HKLM\SOFTWARE\Microsoft\Cryptography). Id quod /etc/machine-id
 * Linux est: textus (UUID) in institutione systematis semel scriptus,
 * stabilis per cursus, reboot et renovationes; omnibus usoribus
 * legibilis. Institutio nova eum mutat; imago disci clonata eum cum
 * machina altera communicat (ut /etc/machine-id). Visio LXIV bitorum
 * petitur (KEY_WOW64_64KEY): processus XXXII bitorum aliter clavem
 * aliam videret.
 *
 * NOTA: systema = "Windows <maior>.<minor>.<aedificium>" ex registro
 * (GetVersionEx sine manifesto mentitur); architectura et nuclei ex
 * GetNativeSystemInfo.
 */
#ifdef _WIN32
#include "systema_windows.h"   /* ANTE latina.h */
#endif
/* inclusio domus EXTRA bracchium _WIN32: aedilis clausuram per
 * expansionem sine _WIN32 legit */
#include "machina.h"

#ifdef _WIN32
#include <stdio.h>
#include <string.h>

#pragma comment(lib, "advapi32")

#define CLAVIS_IDENTITATIS "SOFTWARE\\Microsoft\\Cryptography"
#define CLAVIS_VERSIONIS \
    "SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion"

/* valor textus ex HKLM; redde octetos sine NUL finali, 0 si deest */
interior i32
_registrum_textum (
    constans character* clavis,
    constans character* titulus,
             character* alveus,
                   i32  capacitas)
{
     HKEY ansa;
    DWORD genus    = ZEPHYRUM;
    DWORD mensura  = (DWORD)(capacitas - I);
     LONG status;

    si (RegOpenKeyExA(HKEY_LOCAL_MACHINE, clavis, ZEPHYRUM,
            KEY_READ | KEY_WOW64_64KEY, &ansa) != ERROR_SUCCESS)
    {
        redde ZEPHYRUM;
    }
    status = RegQueryValueExA(ansa, titulus, NIHIL, &genus,
        (LPBYTE)alveus, &mensura);
    (vacuum)RegCloseKey(ansa);
    si (status != ERROR_SUCCESS || genus != REG_SZ)
    {
        redde ZEPHYRUM;
    }
    alveus[mensura] = '\0';
    redde (i32)strlen(alveus);
}

/* valor numericus (DWORD) ex HKLM; FALSUM si deest */
interior b32
_registrum_numerum (
    constans character* clavis,
    constans character* titulus,
                 DWORD* exitus)
{
     HKEY ansa;
    DWORD genus    = ZEPHYRUM;
    DWORD mensura  = (DWORD)magnitudo(DWORD);
     LONG status;

    si (RegOpenKeyExA(HKEY_LOCAL_MACHINE, clavis, ZEPHYRUM,
            KEY_READ | KEY_WOW64_64KEY, &ansa) != ERROR_SUCCESS)
    {
        redde FALSUM;
    }
    status = RegQueryValueExA(ansa, titulus, NIHIL, &genus,
        (LPBYTE)exitus, &mensura);
    (vacuum)RegCloseKey(ansa);
    redde status == ERROR_SUCCESS && genus == REG_DWORD;
}

chorda
machina_identitas (
    Piscina* piscina)
{
       chorda vacua;
       chorda fons;
    character tabula[CXXVIII];
          i32 lecta;

    vacua.datum    = NIHIL;
    vacua.mensura  = ZEPHYRUM;

    si (piscina == NIHIL)
    {
        redde vacua;
    }
    lecta = _registrum_textum(CLAVIS_IDENTITATIS, "MachineGuid",
        tabula, (i32)magnitudo(tabula));
    si (lecta > ZEPHYRUM)
    {
        fons.datum    = (i8*)tabula;
        fons.mensura  = lecta;
        redde machina_identitas_ex_fonte(fons, piscina);
    }

    /* RECUSAT (vide machina.h): constans hic mensuras omnium
     * machinarum confunderet */
    redde vacua;
}

MachinaNota
machina_nota (
    Piscina* piscina)
{
            MachinaNota nota;
            SYSTEM_INFO systema;
              character aedificium[XXXII];
              character textus[XCVI];
                  DWORD maior = ZEPHYRUM;
                  DWORD minor = ZEPHYRUM;
    constans character* architectura;

    nota.valida                = FALSUM;
    nota.identitas.datum       = NIHIL;
    nota.identitas.mensura     = ZEPHYRUM;
    nota.systema.datum         = NIHIL;
    nota.systema.mensura       = ZEPHYRUM;
    nota.architectura.datum    = NIHIL;
    nota.architectura.mensura  = ZEPHYRUM;
    nota.nuclei                = ZEPHYRUM;
    nota.causa.datum           = NIHIL;
    nota.causa.mensura         = ZEPHYRUM;

    si (piscina == NIHIL)
    {
        redde nota;
    }

    nota.identitas = machina_identitas(piscina);
    si (nota.identitas.mensura == ZEPHYRUM)
    {
        nota.causa = chorda_ex_literis(
            "Identitas machinae deprehendi non potest "
            "(MachineGuid in registro Windows legi non potest)",
            piscina);
        redde nota;
    }

    si (   _registrum_textum(CLAVIS_VERSIONIS, "CurrentBuildNumber",
            aedificium, (i32)magnitudo(aedificium)) > ZEPHYRUM
        && _registrum_numerum(CLAVIS_VERSIONIS,
            "CurrentMajorVersionNumber", &maior))
    {
        (vacuum)_registrum_numerum(CLAVIS_VERSIONIS,
            "CurrentMinorVersionNumber", &minor);
        sprintf(textus, "Windows %lu.%lu.%.31s",
            (insignatus longus)maior, (insignatus longus)minor,
            aedificium);
        nota.systema = chorda_ex_literis(textus, piscina);
    }

    GetNativeSystemInfo(&systema);
    commutatio (systema.wProcessorArchitecture)
    {
        casus PROCESSOR_ARCHITECTURE_AMD64:
            architectura = "x86_64";
            frange;
        casus PROCESSOR_ARCHITECTURE_ARM64:
            architectura = "arm64";
            frange;
        casus PROCESSOR_ARCHITECTURE_INTEL:
            architectura = "x86";
            frange;
        ordinarius:
            architectura = "ignota";
            frange;
    }
    nota.architectura = chorda_ex_literis(architectura, piscina);
    si (systema.dwNumberOfProcessors > ZEPHYRUM)
    {
        nota.nuclei = (i32)systema.dwNumberOfProcessors;
    }

    nota.valida = VERUM;

    redde nota;
}

#else
nomen integer machina_windows_vacuum;
#endif
