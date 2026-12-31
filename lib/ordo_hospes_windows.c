/* ordo_hospes_windows.c - ordo cursuum in Windows (vide caput) */
#ifdef _WIN32
#include "systema_windows.h"   /* ANTE latina.h */
#endif

/* inclusiones domus EXTRA bracchium _WIN32: aedilis inclusiones sine
 * _WIN32 legit (lacuna nota) */
#include "ordo_hospes.h"

#ifdef _WIN32

#include <fcntl.h>
#include <io.h>
#include <share.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>

/* linea imperii: limes CreateProcess (signa, NUL incluso) */
#define ORDO_LINEA_MAXIMA  32767

#pragma comment(lib, "user32")

/* inspectio ludorum: mora maxima, fenestrae inspectae */
#define INSPECTIONIS_MORA_MS  2000
#define FENESTRAE_MAXIMAE     CCLVI
#define OPERA_MAXIMA          XVI

structura OrdoProles {
    HANDLE processus;
    HANDLE opus;
};

vacuum
ordo_hospes_parare (
    vacuum)
{
    (vacuum)_setmode(I, _O_BINARY);
    (vacuum)_setmode(II, _O_BINARY);
}

/* '"argumentum"' lineae addere; FALSUM si non capit */
interior b32
_addere (
             character* linea,
    constans character* argumentum)
{
    memoriae_index l = strlen(linea);
    memoriae_index n = strlen(argumentum);

    si (   l + n + IV > ORDO_LINEA_MAXIMA
        || strchr(argumentum, '"') != NIHIL
        || (n > ZEPHYRUM && argumentum[n - I] == '\\'))
    {
        redde FALSUM;
    }
    sprintf(linea + l, "%s\"%s\"", l > ZEPHYRUM ? " " : "", argumentum);
    redde VERUM;
}

/* Processus hic in opere est quod prolem cum clausura sua occidit? */
interior b32
_opus_occidit (
    vacuum)
{
    JOBOBJECT_EXTENDED_LIMIT_INFORMATION limites;

    memset(&limites, ZEPHYRUM, magnitudo(limites));
    redde QueryInformationJobObject(NIHIL,
               JobObjectExtendedLimitInformation, &limites,
               (DWORD)magnitudo(limites), NIHIL)
        && (limites.BasicLimitInformation.LimitFlags
               & JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE) != 0;
}

/* Programma hoc iterum, sine ansis hereditatis. exspectare: usque ad
 * finem eius, *codex_out exitus. *fugit_out: extra opus vocantis. */
interior b32
_gignere (
    constans character* via_programmatis,
    constans character* mandatum,
    constans character* argumentum,
                   b32  exspectare,
                 DWORD* codex_out,
                   b32* fugit_out)
{
    hic_manens character linea[ORDO_LINEA_MAXIMA + I];
            STARTUPINFOA forma;
     PROCESS_INFORMATION notitia;
                   DWORD vexilla;

    linea[0]    = '\0';
    *fugit_out  = VERUM;
    si (   !_addere(linea, via_programmatis)
        || !_addere(linea, mandatum)
        || !_addere(linea, argumentum))
    {
        redde FALSUM;
    }
    memset(&forma, ZEPHYRUM, magnitudo(forma));
    forma.cb = (DWORD)magnitudo(forma);
    /* CREATE_NO_WINDOW, non DETACHED_PROCESS: proles consolam occultam
     * hereditant, aliter quaeque fenestram suam aperiret */
    vexilla = CREATE_NO_WINDOW | CREATE_NEW_PROCESS_GROUP;
    si (!CreateProcessA(via_programmatis, linea, NIHIL, NIHIL, FALSE,
            vexilla | CREATE_BREAKAWAY_FROM_JOB, NIHIL, NIHIL, &forma,
            &notitia))
    {
        *fugit_out = FALSUM;
        si (   GetLastError() != ERROR_ACCESS_DENIED
            || !CreateProcessA(via_programmatis, linea, NIHIL, NIHIL,
                   FALSE, vexilla, NIHIL, NIHIL, &forma, &notitia))
        {
            redde FALSUM;
        }
    }
    si (exspectare)
    {
        (vacuum)WaitForSingleObject(notitia.hProcess, INFINITE);
        (vacuum)GetExitCodeProcess(notitia.hProcess, codex_out);
    }
    CloseHandle(notitia.hThread);
    CloseHandle(notitia.hProcess);
    redde VERUM;
}

/* PER MEDIUM: qui sessionem finit arborem processuum per parentes
 * occidere solet (taskkill /T). Medius statim moritur, ergo custos
 * parentem vivum non habet et ex arbore vocantis non invenitur. */
b32
ordo_hospes_solvere (
    constans character* via_programmatis,
    constans character* mandatum,
    constans character* argumentum,
                   b32* solutus_out)
{
    DWORD codex = 0;
      b32 fugit;

    (vacuum)mandatum;
    si (!_gignere(via_programmatis, "-medius", argumentum, VERUM,
        &codex,
            &fugit))
    {
        redde FALSUM;
    }
    *solutus_out = fugit || codex == ZEPHYRUM;
    redde codex <= I;
}

s32
ordo_hospes_medius (
    constans character* via_programmatis,
    constans character* mandatum,
    constans character* argumentum)
{
    DWORD codex;
      b32 fugit;

    si (!_gignere(via_programmatis, mandatum, argumentum, FALSUM,
        &codex,
            &fugit))
    {
        redde II;
    }
    redde (!fugit && _opus_occidit()) ? I : ZEPHYRUM;
}

/* "C:/x/opus/7" -> "Local\\rhubarb C:/x/opus/7" */
interior b32
_opus_nominare (
    constans character* via,
             character* titulus)
{
    character* p;

    si (strlen(via) + XXXII > MAX_PATH)
    {
        redde FALSUM;
    }
    strcpy(titulus, "Local\\rhubarb ");
    p = titulus + strlen(titulus);
    strcpy(p, via);
    per (; *p != '\0'; p++)
    {
        si (*p == '\\')
        {
            *p = '/';
        }
    }
    redde VERUM;
}

interior HANDLE
_exitum_aperire (
    constans character* via)
{
    SECURITY_ATTRIBUTES s;

    s.nLength               = (DWORD)magnitudo(s);
    s.lpSecurityDescriptor  = NIHIL;
    s.bInheritHandle        = TRUE;
    /* non FILE_APPEND_DATA solum: MSYS ansam talem non scriptoriam
     * putat et effusio tacite perit (mensum 2026-12-28). Ansae
     * hereditatae locum scribendi communem habent. */
    redde CreateFileA(via, GENERIC_WRITE | FILE_READ_ATTRIBUTES,
        FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, &s,
        CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NIHIL);
}

/* Opus nominatum: custodes ceteri fenestras prolis nostrae agnoscunt.
 * Si nomen iam est aut non licet, sine nomine: opus alienum cum
 * KILL_ON_JOB_CLOSE numquam participatur. */
interior HANDLE
_opus_creare (
    constans character* nomen_operis)
{
    character titulus[MAX_PATH];
       HANDLE opus;

    si (_opus_nominare(nomen_operis, titulus))
    {
        opus = CreateJobObjectA(NIHIL, titulus);
        si (opus != NIHIL && GetLastError() != ERROR_ALREADY_EXISTS)
        {
            redde opus;
        }
        si (opus != NIHIL)
        {
            CloseHandle(opus);
        }
    }
    redde CreateJobObjectA(NIHIL, NIHIL);
}

OrdoProles*
ordo_hospes_incipere (
    constans character* constans* argumenta,
             constans character*  via_effusionis,
             constans character*  via_errati,
             constans character*  opus,
                         Piscina* piscina)
{
               hic_manens character  linea[ORDO_LINEA_MAXIMA + I];
                         OrdoProles* p;
                       STARTUPINFOA  forma;
                PROCESS_INFORMATION  notitia;
                SECURITY_ATTRIBUTES  s;
    JOBOBJECT_EXTENDED_LIMIT_INFORMATION limites;
                                i32  k;
                                b32  bene;

    p = (OrdoProles*)piscina_allocare(piscina,
        (memoriae_index)magnitudo(OrdoProles));
    linea[0] = '\0';
    per (k = ZEPHYRUM; argumenta[k] != NIHIL; k++)
    {
        si (!_addere(linea, argumenta[k]))
        {
            redde NIHIL;
        }
    }
    s.nLength               = (DWORD)magnitudo(s);
    s.lpSecurityDescriptor  = NIHIL;
    s.bInheritHandle        = TRUE;
    memset(&forma, ZEPHYRUM, magnitudo(forma));
    forma.cb          = (DWORD)magnitudo(forma);
    forma.dwFlags     = STARTF_USESTDHANDLES;
    forma.hStdInput   = CreateFileA("NUL", GENERIC_READ,
        FILE_SHARE_READ | FILE_SHARE_WRITE, &s, OPEN_EXISTING, 0,
            NIHIL);
    forma.hStdOutput  = _exitum_aperire(via_effusionis);
    forma.hStdError   = _exitum_aperire(via_errati);
    p->opus = _opus_creare(opus);
    memset(&limites, ZEPHYRUM, magnitudo(limites));
    limites.BasicLimitInformation.LimitFlags
        = JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE;
    bene = p->opus != NIHIL
        && forma.hStdOutput != INVALID_HANDLE_VALUE
        && forma.hStdError != INVALID_HANDLE_VALUE
        && SetInformationJobObject(p->opus,
               JobObjectExtendedLimitInformation, &limites,
               (DWORD)magnitudo(limites))
        && CreateProcessA(argumenta[0], linea, NIHIL, NIHIL, TRUE,
               CREATE_SUSPENDED, NIHIL, NIHIL, &forma, &notitia);
    CloseHandle(forma.hStdInput);
    CloseHandle(forma.hStdOutput);
    CloseHandle(forma.hStdError);
    si (!bene)
    {
        redde NIHIL;
    }
    /* suspensus nascitur: operi additur antequam prolem generet */
    si (!AssignProcessToJobObject(p->opus, notitia.hProcess))
    {
        (vacuum)TerminateProcess(notitia.hProcess, I);
        CloseHandle(notitia.hThread);
        CloseHandle(notitia.hProcess);
        redde NIHIL;
    }
    (vacuum)ResumeThread(notitia.hThread);
    CloseHandle(notitia.hThread);
    p->processus = notitia.hProcess;
    redde p;
}

b32
ordo_hospes_finitum (
    OrdoProles* proles,
           i32* codex_out)
{
    DWORD codex = 0;

    si (WaitForSingleObject(proles->processus, 0) != WAIT_OBJECT_0)
    {
        redde FALSUM;
    }
    (vacuum)GetExitCodeProcess(proles->processus, &codex);
    *codex_out = (i32)codex;
    redde VERUM;
}

s64
ordo_hospes_labor (
    OrdoProles* proles)
{
    JOBOBJECT_BASIC_ACCOUNTING_INFORMATION ratio;

    si (!QueryInformationJobObject(proles->opus,
            JobObjectBasicAccountingInformation, &ratio,
            (DWORD)magnitudo(ratio), NIHIL))
    {
        redde -I;
    }
    /* partes centenae nanosecundarum */
    redde (s64)((ratio.TotalUserTime.QuadPart
        + ratio.TotalKernelTime.QuadPart) / 10000);
}

vacuum
ordo_hospes_terminare (
    OrdoProles* proles,
           b32  vi)
{
    (vacuum)vi;
    (vacuum)TerminateJobObject(proles->opus, CXXXVII);
}

i32
ordo_hospes_claudere (
    OrdoProles* proles)
{
    JOBOBJECT_BASIC_ACCOUNTING_INFORMATION ratio;
                                       i32 relicti = ZEPHYRUM;
                                       i32 k;

    per (k = ZEPHYRUM; k < V; k++)
    {
        relicti = ZEPHYRUM;
        si (QueryInformationJobObject(proles->opus,
                JobObjectBasicAccountingInformation, &ratio,
                (DWORD)magnitudo(ratio), NIHIL))
        {
            relicti = (i32)ratio.ActiveProcesses;
        }
        si (relicti == ZEPHYRUM)
        {
            frange;
        }
        Sleep(CC);
    }
    (vacuum)TerminateJobObject(proles->opus, CXXXVII);
    CloseHandle(proles->opus);
    CloseHandle(proles->processus);
    redde relicti;
}

integer
ordo_hospes_veterem_capere (
    constans character* via,
                   b32  communis,
    constans character* textus)
{
    (vacuum)via;
    (vacuum)communis;
    (vacuum)textus;
    redde ZEPHYRUM;
}

vacuum
ordo_hospes_veterem_solvere (
    integer descriptor,
        b32 communis)
{
    (vacuum)descriptor;
    (vacuum)communis;
}

integer
ordo_hospes_plagulam_aperire (
    constans character* via)
{
    /* <tolera codex="CANALIS_PRAETERITUS" (>effusio crescens, nulli
     * iudicio ingressus */
    redde _sopen(via, _O_RDONLY | _O_BINARY | _O_NOINHERIT, _SH_DENYNO);
}

s32
ordo_hospes_partem_legere (
      integer  descriptor,
    character* capsa,
          i32  capax)
{
    /* <tolera codex="CANALIS_PRAETERITUS" (>vide supra */
    redde (s32)_read(descriptor, capsa, capax);
}

b32
ordo_hospes_scribere (
               integer  flumen,
    constans character* capsa,
                   i32  numerus)
{
    i32 factum = ZEPHYRUM;

    dum (factum < numerus)
    {
        integer n = _write(flumen, capsa + factum, numerus - factum);

        si (n <= ZEPHYRUM)
        {
            redde FALSUM;
        }
        factum += (i32)n;
    }
    redde VERUM;
}

/* Filum inspectionis solum hanc structuram tangit. Statica: si filum
 * tardat, vocans abit et filum in memoria viva finit. */
nomen structura {
    character  classis[LXIV];
       HANDLE  opera[OPERA_MAXIMA];
          i32  operum;
          b32  bene;
          b32  apertus;
          b32  in_fronte;
    character  programma[ORDO_PROGRAMMA_MAXIMUM];
} Inspectio;

/* Fenestra cursus nostri? *programma_out titulus programmatis.
 * Processus qui iam obiit aut aperiri nequit: fenestra neglegitur. */
interior b32
_fenestra_aliena (
    Inspectio* s,
        DWORD  pid,
    character* programma_out)
{
     HANDLE  processus;
     character  via[MAX_PATH];
      DWORD  mensura  = MAX_PATH;
        b32  aliena   = VERUM;
        i32  k;

    processus = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE,
        pid);
    si (processus == NIHIL)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < s->operum; k++)
    {
        BOOL intus = FALSE;

        si (IsProcessInJob(processus, s->opera[k], &intus) && intus)
        {
            aliena = FALSUM;
        }
    }
    strcpy(programma_out, "ludus");
    si (QueryFullProcessImageNameA(processus, 0, via, &mensura))
    {
        character* p = strrchr(via, '\\');

        p = (p == NIHIL) ? via : p + I;
        si (strlen(p) < ORDO_PROGRAMMA_MAXIMUM)
        {
            strcpy(programma_out, p);
        }
    }
    CloseHandle(processus);
    redde aliena;
}

interior DWORD WINAPI
_inspicere (
    LPVOID datum)
{
    Inspectio* s      = (Inspectio*)datum;
         HWND  frons  = GetForegroundWindow();
         HWND  f      = NIHIL;
          i32  k;

    /* per classem et ordinem fenestrarum: nullus nuntius mittitur */
    per (k = ZEPHYRUM; k < FENESTRAE_MAXIMAE; k++)
    {
        character  programma[ORDO_PROGRAMMA_MAXIMUM];
            DWORD  pid = 0;

        f = FindWindowExA(NIHIL, f, s->classis, NIHIL);
        si (f == NIHIL)
        {
            frange;
        }
        si (!IsWindowVisible(f))
        {
            perge;
        }
        (vacuum)GetWindowThreadProcessId(f, &pid);
        si (pid == 0 || !_fenestra_aliena(s, pid, programma))
        {
            perge;
        }
        si (!s->apertus || f == frons)
        {
            strcpy(s->programma, programma);
        }
        s->apertus = VERUM;
        si (f == frons)
        {
            s->in_fronte = VERUM;
        }
    }
    s->bene = VERUM;
    redde 0;
}

b32
ordo_hospes_ludum_quaerere (
             constans character*  classis,
    constans character* constans* opera,
                             b32* apertus_out,
                             b32* in_fronte_out,
                       character* programma_out)
{
    hic_manens Inspectio s;
    hic_manens       b32 pendet = FALSUM;
                  HANDLE filum;
                     i32 k;

    /* inspectio prior numquam rediit: hic custos amplius non quaerit */
    si (pendet || strlen(classis) >= magnitudo(s.classis))
    {
        redde FALSUM;
    }
    memset(&s, ZEPHYRUM, magnitudo(s));
    strcpy(s.classis, classis);
    per (k = ZEPHYRUM; opera[k] != NIHIL && s.operum < OPERA_MAXIMA;
         k++)
    {
        character titulus[MAX_PATH];
           HANDLE opus = NIHIL;

        si (_opus_nominare(opera[k], titulus))
        {
            opus = OpenJobObjectA(JOB_OBJECT_QUERY, FALSE, titulus);
        }
        si (opus != NIHIL)
        {
            s.opera[s.operum++] = opus;
        }
    }
    filum = CreateThread(NIHIL, 0, _inspicere, &s, 0, NIHIL);
    si (filum == NIHIL)
    {
        redde FALSUM;
    }
    pendet = WaitForSingleObject(filum, INSPECTIONIS_MORA_MS)
        != WAIT_OBJECT_0;
    CloseHandle(filum);
    si (pendet)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < s.operum; k++)
    {
        CloseHandle(s.opera[k]);
    }
    *apertus_out    = s.apertus;
    *in_fronte_out  = s.in_fronte;
    strcpy(programma_out, s.programma);
    redde s.bene;
}

#endif /* _WIN32 */
