/* fossa_windows.c - fossae systematis sub Windows: WSAPoll(), par
 * socketorum in 127.0.0.1, signal() CRT. Vide caput fossa.h.
 *
 * WSAPoll socketa sola capit. Ante Windows 10 versionem 2004
 * connexionem non-obstruentem FRACTAM non nuntiabat (vocator in
 * aeternum exspectabat); domus systemata vetustiora non sustinet.
 *
 * Par: Windows socketpair() non habet et fistula anonyma in WSAPoll
 * non intrat. Ergo auscultator in 127.0.0.1 portu libero, cliens
 * iungitur, acceptio; par ACCEPTI contra nomen CLIENTIS probatur, ne
 * processus alius localis in fenestra illa se interponat.
 *
 * Sub systemate alio plagula vacua est (ut
 * memoria_processus_windows.c):
 * percursus Linux et Mac eam sine capitibus Windows compilant. */

#ifdef _WIN32

#include "systema_windows.h"
#include "fossa.h"

#include <signal.h>

#include <mmsystem.h>   /* timeBeginPeriod */

#pragma comment(lib, "ws2_32")
#pragma comment(lib, "winmm")

/* ICTUS HOROLOGII I ms (Franus 2026-12-11): Windows dormientes in
 * ictu suo excitat, ordinarie circa 15.6 ms - exspectatio I ms XV
 * durabat. timeBeginPeriod(I) semel, per vitam processus (numquam
 * timeEndPeriod - cum processu perit); pretium: potentia dum processus
 * currit. Effectus processum totum tangit: Sleep alibi quoque. */
interior vacuum
_ictum_ponere (vacuum)
{
    hic_manens b32 positus = FALSUM;

    si (!positus)
    {
        (vacuum)timeBeginPeriod(I);
        positus = VERUM;
    }
}

/* WSAStartup semel (numeratur a systemate; numquam WSACleanup - cum
 * processu perit) */
interior b32
_initiare (vacuum)
{
    hic_manens b32 initiatum = FALSUM;

    si (!initiatum)
    {
        WSADATA data;

        si (WSAStartup(MAKEWORD(2, 2), &data) != 0)
        {
            redde FALSUM;
        }
        initiatum = VERUM;
    }
    redde VERUM;
}

s32
fossa_exspectare (
    FossaExspectata* fossae,
                i32  numerus,
                s32  mora_ms)
{
    WSAPOLLFD  tabula[FOSSA_EXSPECTATAE_MAXIMAE];
      integer  exitus;
          i32  k;
          s32  paratae = ZEPHYRUM;

    _ictum_ponere();
    si (   numerus > FOSSA_EXSPECTATAE_MAXIMAE
        || (numerus > ZEPHYRUM && fossae == NIHIL))
    {
        redde FOSSA_EXSPECTATIO_ERROR;
    }
    si (numerus == ZEPHYRUM)
    {
        /* WSAPoll sine fossis WSAEINVAL reddit */
        si (mora_ms < ZEPHYRUM)
        {
            redde FOSSA_EXSPECTATIO_ERROR;
        }
        Sleep((DWORD)mora_ms);
        redde ZEPHYRUM;
    }
    si (!_initiare())
    {
        redde FOSSA_EXSPECTATIO_ERROR;
    }
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        SHORT petita = 0;

        /* POLLRDNORM / POLLWRNORM: WSAPoll POLLPRI in petitis
         * recusat */
        si (fossae[k].petita & FOSSA_LEGERE)
        {
            petita = (SHORT)(petita | POLLRDNORM);
        }
        si (fossae[k].petita & FOSSA_SCRIBERE)
        {
            petita = (SHORT)(petita | POLLWRNORM);
        }
        tabula[k].fd       = (SOCKET)(UINT_PTR)fossae[k].fossa;
        tabula[k].events   = petita;
        tabula[k].revents  = 0;
        fossae[k].reddita  = ZEPHYRUM;
    }
    exitus = WSAPoll(tabula, (ULONG)numerus, (INT)mora_ms);
    si (exitus < 0)
    {
        redde FOSSA_EXSPECTATIO_ERROR;
    }
    si (exitus == 0)
    {
        redde ZEPHYRUM;
    }
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        SHORT  reddita  = tabula[k].revents;
          i32  eventus  = ZEPHYRUM;

        si (reddita & POLLRDNORM)
        {
            eventus |= (i32)FOSSA_LEGERE;
        }
        si (reddita & POLLWRNORM)
        {
            eventus |= (i32)FOSSA_SCRIBERE;
        }
        si (reddita & (POLLERR | POLLNVAL))
        {
            eventus |= (i32)FOSSA_ERROR;
        }
        si (reddita & POLLHUP)
        {
            eventus |= (i32)FOSSA_CLAUSUM;
        }
        fossae[k].reddita = eventus;
        si (reddita != 0)
        {
            paratae++;
        }
    }
    redde paratae;
}

/* non obstruens, a filiis non hereditata */
interior b32
_fossam_parare (
    SOCKET s)
{
    u_long non_obstruens = 1;

    si (ioctlsocket(s, (long)FIONBIO, &non_obstruens) != 0)
    {
        redde FALSUM;
    }
    (vacuum)SetHandleInformation((HANDLE)s, HANDLE_FLAG_INHERIT, 0);
    redde VERUM;
}

b32
fossa_par_creare (
    integer fines[II])
{
    structura sockaddr_in  locus;
    structura sockaddr_in  clientis;
    structura sockaddr_in  paris;
         structura linger  abruptio;
                  integer  mensura;
                   SOCKET  auscultator  = INVALID_SOCKET;
                   SOCKET  scribenda    = INVALID_SOCKET;
                   SOCKET  legenda      = INVALID_SOCKET;
                     BOOL  sine_mora    = TRUE;

    si (fines == NIHIL)
    {
        redde FALSUM;
    }
    fines[ZEPHYRUM]  = -I;
    fines[I]         = -I;
    si (!_initiare())
    {
        redde FALSUM;
    }
    auscultator  = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    scribenda    = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    si (auscultator == INVALID_SOCKET || scribenda == INVALID_SOCKET)
    {
        salta defectus;
    }
    memset(&locus, 0, magnitudo(locus));
    locus.sin_family       = AF_INET;
    locus.sin_addr.s_addr  = htonl(INADDR_LOOPBACK);
    locus.sin_port         = 0;
    mensura                = (integer)magnitudo(locus);
    si (   bind(auscultator, (structura sockaddr*)&locus,
               (integer)magnitudo(locus)) != 0
        || getsockname(auscultator, (structura sockaddr*)&locus,
               &mensura) != 0
        || listen(auscultator, 1) != 0
        || connect(scribenda, (structura sockaddr*)&locus,
               (integer)magnitudo(locus)) != 0)
    {
        salta defectus;
    }
    mensura = (integer)magnitudo(clientis);
    si (getsockname(scribenda, (structura sockaddr*)&clientis, &mensura)
        != 0)
    {
        salta defectus;
    }
    mensura  = (integer)magnitudo(paris);
    legenda  = accept(auscultator, (structura sockaddr*)&paris,
        &mensura);
    si (   legenda == INVALID_SOCKET
        || paris.sin_port != clientis.sin_port
        || paris.sin_addr.s_addr != clientis.sin_addr.s_addr)
    {
        /* alius se interposuit */
        salta defectus;
    }
    (vacuum)closesocket(auscultator);
    auscultator = INVALID_SOCKET;
    /* octetus unus statim eat (Nagle exstinctus) */
    (vacuum)setsockopt(scribenda, IPPROTO_TCP, TCP_NODELAY,
        (constans character*)&sine_mora, (integer)magnitudo(sine_mora));
    /* Finis LEGENDUS clausus abrumpit (RST), ut fistula cuius lector
     * abiit. Sine hoc par quodque clausum portus duos ephemeros per
     * TIME_WAIT (circa XXX s) tenet, et mille paria creata copiam
     * systematis TOTIUS (16384) exhauriunt: WSAENOBUFS, WSAEADDRINUSE.
     * Scriptor prior clausus finem ordinarium (FIN) adhuc dat. */
    abruptio.l_onoff   = 1;
    abruptio.l_linger  = 0;
    (vacuum)setsockopt(legenda, SOL_SOCKET, SO_LINGER,
        (constans character*)&abruptio, (integer)magnitudo(abruptio));
    si (!_fossam_parare(legenda) || !_fossam_parare(scribenda))
    {
        salta defectus;
    }
    fines[ZEPHYRUM]  = (integer)legenda;
    fines[I]         = (integer)scribenda;
    redde VERUM;

defectus:
    si (auscultator != INVALID_SOCKET)
    {
        (vacuum)closesocket(auscultator);
    }
    si (scribenda != INVALID_SOCKET)
    {
        (vacuum)closesocket(scribenda);
    }
    si (legenda != INVALID_SOCKET)
    {
        (vacuum)closesocket(legenda);
    }
    redde FALSUM;
}

s32
fossa_legere (
    integer  fossa,
     vacuum* alveus,
        i32  mensura)
{
    integer n = recv((SOCKET)(UINT_PTR)fossa, (character*)alveus,
        (integer)mensura, 0);

    redde n < 0 ? -I : (s32)n;
}

s32
fossa_scribere (
            integer  fossa,
    constans vacuum* data,
                i32  mensura)
{
    integer n = send((SOCKET)(UINT_PTR)fossa, (constans character*)data,
        (integer)mensura, 0);

    redde n < 0 ? -I : (s32)n;
}

vacuum
fossa_claudere (
    integer fossa)
{
    si (fossa >= ZEPHYRUM)
    {
        (vacuum)closesocket((SOCKET)(UINT_PTR)fossa);
    }
}

/* signal() CRT tractatorem post quodque signum TOLLIT et signum
 * ignotum per tractatorem "parametri invalidi" processum necat: ergo
 * tabula signorum notorum et trabs quae se iterum ponit */
#define SIGNA_NOTA_MAXIMA  XXXII

hic_manens FossaSigniTractator _tractatores[SIGNA_NOTA_MAXIMA];

interior b32
_signum_notum (
    integer signum)
{
    redde signum == SIGINT || signum == SIGBREAK || signum == SIGTERM
        || signum == SIGABRT;
}

interior vacuum
_trabs (
    integer signum)
{
    FossaSigniTractator tractator;

    si (signum <= 0 || signum >= SIGNA_NOTA_MAXIMA)
    {
        redde;
    }
    tractator = _tractatores[signum];
    si (tractator != NIHIL)
    {
        (vacuum)signal(signum, _trabs);
        tractator(signum);
    }
}

b32
fossa_signum_capere (
                integer  signum,
    FossaSigniTractator  tractator)
{
    si (   tractator == NIHIL || signum >= SIGNA_NOTA_MAXIMA
        || !_signum_notum(signum))
    {
        redde FALSUM;
    }
    _tractatores[signum] = tractator;
    si (signal(signum, _trabs) == SIG_ERR)
    {
        _tractatores[signum] = NIHIL;
        redde FALSUM;
    }
    redde VERUM;
}

vacuum
fossa_signum_dimittere (
    integer signum)
{
    si (signum >= SIGNA_NOTA_MAXIMA || !_signum_notum(signum))
    {
        redde;
    }
    _tractatores[signum] = NIHIL;
    (vacuum)signal(signum, SIG_DFL);
}

#else /* !_WIN32 */

#include "latina.h"
nomen integer fossa_windows_vacuum;

#endif /* _WIN32 */
