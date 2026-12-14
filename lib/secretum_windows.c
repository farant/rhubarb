/* secretum_windows.c - Plagulae secretae sub Windows (pactum in
 * capite)
 *
 * Windows bita modi non habet; protectio per INDICEM ADITUS plagulae
 * fit. Domini liciti tres: usor processus (ex signo processus),
 * systema (SYSTEM) et administratores - hi duo ut radix POSIX, quae
 * omnia legere potest.
 *
 * SCRIBERE: plagula CREATE_NEW cum indice proprio trium dominorum,
 * PROTECTO (hereditas a directorio abscissa): in disco D:\ directoria
 * usoribus omnibus inscriptis aditum hereditarium dant, qui aliter
 * plagulam secretam aperiret. Index post creationem iterum ponitur
 * (SetSecurityInfo), ne protectio a moribus CreateFile pendeat.
 *
 * LEGERE: plagula sine sequendo puncto iterationis aperitur; index
 * relegitur et QUISQUE introitus permittens inspicitur - alius quam
 * tres domini (hereditatus quoque), aut genus introitus ignotum, aut
 * index absens (omnibus patet): SECRETUM_PATET. Introitus vetantes
 * nihil aperiunt et praetereuntur.
 */
#ifdef _WIN32
#include "systema_windows.h"   /* ANTE latina.h */
#endif
/* inclusio domus EXTRA bracchium _WIN32: aedilis clausuram per
 * expansionem sine _WIN32 legit */
#include "secretum.h"

#ifdef _WIN32
#include <aclapi.h>
#include <string.h>

#pragma comment(lib, "advapi32")

/* SID maximus LXVIII octeti; DWORD ad ordinationem */
#define SID_VERBA XX

nomen structura {
    DWORD usor[SID_VERBA];
    DWORD systema[SID_VERBA];
    DWORD administri[SID_VERBA];
} Domini;

interior b32
_dominos_parare (
    Domini* d)
{
    unio {
        TOKEN_USER  usor;
             DWORD  verba[LXIV];
    } signum_usoris;
    HANDLE signum;
     DWORD mensura  = ZEPHYRUM;
       b32 bene     = FALSUM;

    si (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &signum))
    {
        redde FALSUM;
    }
    si (GetTokenInformation(signum, TokenUser, &signum_usoris,
            (DWORD)magnitudo(signum_usoris), &mensura))
    {
        bene = CopySid((DWORD)magnitudo(d->usor), (PSID)d->usor,
            signum_usoris.usor.User.Sid) != 0;
    }
    (vacuum)CloseHandle(signum);
    si (bene)
    {
        mensura  = (DWORD)magnitudo(d->systema);
        bene     = CreateWellKnownSid(WinLocalSystemSid, NIHIL,
            (PSID)d->systema, &mensura) != 0;
    }
    si (bene)
    {
        mensura  = (DWORD)magnitudo(d->administri);
        bene     = CreateWellKnownSid(WinBuiltinAdministratorsSid,
            NIHIL, (PSID)d->administri, &mensura) != 0;
    }
    redde bene;
}

interior b32
_dominus_est (
    Domini* d,
      PSID  sid)
{
    redde    EqualSid(sid, (PSID)d->usor)
          || EqualSid(sid, (PSID)d->systema)
          || EqualSid(sid, (PSID)d->administri);
}

/* index aditus: VERUM si soli domini aditum habent */
interior b32
_index_strictus (
    Domini* d,
      PACL  index)
{
    ACL_SIZE_INFORMATION notitia;
                   DWORD k;

    si (index == NIHIL)
    {
        redde FALSUM;    /* index absens: omnibus patet */
    }
    si (!GetAclInformation(index, &notitia, (DWORD)magnitudo(notitia),
            AclSizeInformation))
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < notitia.AceCount; k++)
    {
        LPVOID introitus = NIHIL;

        si (!GetAce(index, k, &introitus))
        {
            redde FALSUM;
        }
        si (((ACE_HEADER*)introitus)->AceType == ACCESS_DENIED_ACE_TYPE)
        {
            perge;    /* vetans: nihil aperit */
        }
        si (   ((ACE_HEADER*)introitus)->AceType
            != ACCESS_ALLOWED_ACE_TYPE)
        {
            redde FALSUM;    /* genus ignotum: recusare */
        }
        si (   ((ACCESS_ALLOWED_ACE*)introitus)->Mask != ZEPHYRUM
            && !_dominus_est(d,
                (PSID)&((ACCESS_ALLOWED_ACE*)introitus)->SidStart))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

SecretumStatus
secretum_legere (
    constans character* via,
                    i8* alveus,
                   i32  capacitas,
                   i32* lecta)
{
    BY_HANDLE_FILE_INFORMATION  notitia;
           PSECURITY_DESCRIPTOR  descriptor = NIHIL;
                           PACL  index      = NIHIL;
                         Domini  domini;
                         HANDLE  ansa;
                            i32  n          = ZEPHYRUM;
                 SecretumStatus  status     = SECRETUM_BENE;

    si (lecta)
    {
        *lecta = ZEPHYRUM;
    }
    si (!via || !alveus || !lecta || capacitas == ZEPHYRUM)
    {
        redde SECRETUM_ERROR;
    }
    memset(alveus, ZEPHYRUM, (size_t)capacitas);
    si (!_dominos_parare(&domini))
    {
        redde SECRETUM_ERROR;
    }
    /* FILE_FLAG_OPEN_REPARSE_POINT: nexus ipse aperitur, non scopus -
     * et infra recusatur */
    ansa = CreateFileA(via, GENERIC_READ | READ_CONTROL,
        FILE_SHARE_READ, NIHIL, OPEN_EXISTING,
        FILE_FLAG_OPEN_REPARSE_POINT, NIHIL);
    si (ansa == INVALID_HANDLE_VALUE)
    {
        DWORD error = GetLastError();

        redde (   error == ERROR_FILE_NOT_FOUND
               || error == ERROR_PATH_NOT_FOUND)
            ? SECRETUM_ABEST : SECRETUM_ERROR;
    }
    si (!GetFileInformationByHandle(ansa, &notitia))
    {
        status = SECRETUM_ERROR;
    }
    alioquin si (   (notitia.dwFileAttributes
                & (FILE_ATTRIBUTE_REPARSE_POINT
                | FILE_ATTRIBUTE_DIRECTORY)) != ZEPHYRUM
             || GetFileType(ansa) != FILE_TYPE_DISK)
    {
        status = SECRETUM_NON_REGULARE;
    }
    alioquin si (GetSecurityInfo(ansa, SE_FILE_OBJECT,
                 DACL_SECURITY_INFORMATION, NIHIL, NIHIL, &index, NIHIL,
                 &descriptor) != ERROR_SUCCESS)
    {
        status = SECRETUM_ERROR;
    }
    alioquin si (!_index_strictus(&domini, index))
    {
        status = SECRETUM_PATET;
    }
    si (descriptor != NIHIL)
    {
        (vacuum)LocalFree(descriptor);
    }
    dum (status == SECRETUM_BENE && n < capacitas)
    {
        DWORD r = ZEPHYRUM;

        si (   !ReadFile(ansa, alveus + n, (DWORD)(capacitas - n), &r,
                NIHIL)
            || r == ZEPHYRUM)
        {
            frange;
        }
        n += (i32)r;
    }
    (vacuum)CloseHandle(ansa);
    si (status == SECRETUM_BENE)
    {
        *lecta = n;
    }
    redde status;
}

SecretumStatus
secretum_scribere_novum (
    constans character* via,
           constans i8* datum,
                   i32  mensura)
{
    SECURITY_DESCRIPTOR  descriptor;
    SECURITY_ATTRIBUTES  attributa;
                  DWORD  alveus_indicis[CXXVIII];
                   PACL  index = (PACL)alveus_indicis;
                 Domini  domini;
                 HANDLE  ansa;
                    i32  n = ZEPHYRUM;
                    b32  bene;

    si (!via || (!datum && mensura > ZEPHYRUM))
    {
        redde SECRETUM_ERROR;
    }
    si (   !_dominos_parare(&domini)
        || !InitializeAcl(index, (DWORD)magnitudo(alveus_indicis),
            ACL_REVISION)
        || !AddAccessAllowedAce(index, ACL_REVISION, FILE_ALL_ACCESS,
            (PSID)domini.usor)
        || !AddAccessAllowedAce(index, ACL_REVISION, FILE_ALL_ACCESS,
            (PSID)domini.systema)
        || !AddAccessAllowedAce(index, ACL_REVISION, FILE_ALL_ACCESS,
            (PSID)domini.administri)
        || !InitializeSecurityDescriptor(&descriptor,
            SECURITY_DESCRIPTOR_REVISION)
        || !SetSecurityDescriptorDacl(&descriptor, TRUE, index, FALSE)
        || !SetSecurityDescriptorControl(&descriptor,
            SE_DACL_PROTECTED, SE_DACL_PROTECTED))
    {
        redde SECRETUM_ERROR;
    }
    attributa.nLength               = (DWORD)magnitudo(attributa);
    attributa.lpSecurityDescriptor  = &descriptor;
    attributa.bInheritHandle        = FALSE;

    /* CREATE_NEW: numquam supra exsistentem (nexus quoque exsistit) */
    ansa = CreateFileA(via, GENERIC_WRITE | WRITE_DAC, ZEPHYRUM,
        &attributa, CREATE_NEW, FILE_ATTRIBUTE_NORMAL, NIHIL);
    si (ansa == INVALID_HANDLE_VALUE)
    {
        redde GetLastError() == ERROR_FILE_EXISTS
            ? SECRETUM_EXSTAT : SECRETUM_ERROR;
    }
    /* index iterum, PROTECTUS, ANTE octetum primum */
    bene = SetSecurityInfo(ansa, SE_FILE_OBJECT,
        DACL_SECURITY_INFORMATION | PROTECTED_DACL_SECURITY_INFORMATION,
        NIHIL, NIHIL, index, NIHIL) == ERROR_SUCCESS;
    dum (bene && n < mensura)
    {
        DWORD w = ZEPHYRUM;

        si (   !WriteFile(ansa, datum + n, (DWORD)(mensura - n), &w,
                NIHIL)
            || w == ZEPHYRUM)
        {
            frange;
        }
        n += (i32)w;
    }
    bene = bene && n == mensura && FlushFileBuffers(ansa) != 0;
    bene = CloseHandle(ansa) != 0 && bene;
    si (!bene)
    {
        (vacuum)DeleteFileA(via);
        redde SECRETUM_ERROR;
    }
    redde SECRETUM_BENE;
}

#else
nomen integer secretum_windows_vacuum;
#endif
