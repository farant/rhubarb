/* tcp_windows.c - Implementatio TCP pro Windows (Winsock 2)
 *
 * Forma eadem ac tcp_posix.c, functio pro functione; differentiae:
 *  - socketum est SOCKET (ansa LXIV bitorum cuius valores in XXXII
 *    cadunt): in `integer fd` servatur, per NEXUS() redditur.
 *  - errata per WSAGetLastError, non errno; signum EINTR non est.
 *  - connexio non-obstruens pendens WSAEWOULDBLOCK reddit (POSIX:
 *    EINPROGRESS).
 *  - SO_RCVTIMEO / SO_SNDTIMEO millisecunda (DWORD) capiunt; mora
 *    elapsa WSAETIMEDOUT est, hic ut "iterum" redditur (POSIX: EAGAIN).
 *  - SIGPIPE non est.
 *  - tcp_redintegrare: dup2 socketorum non est - NUMERUS FOSSAE
 *    MUTATUR (vide tcp.h); vocans qui numerum in reactore inscripsit
 *    iterum inscribat.
 *  - reuti_inscriptio: SO_REUSEADDR in Windows processui ALII eundem
 *    portum ligare permittit (raptus); pro eo SO_EXCLUSIVEADDRUSE.
 *    Portus post clausuram statim iterum ligari potest sine vexillo.
 *
 * Sub systemate alio plagula vacua est (ut fossa_windows.c). */

#ifdef _WIN32

#include "systema_windows.h"
#include "tcp.h"

#include <string.h>

#pragma comment(lib, "ws2_32")

#define NEXUS(fd) ((SOCKET)(UINT_PTR)(fd))


/* ========================================================================
 * STRUCTURA INTERNA
 * ======================================================================== */

structura TcpConnexio {
    Piscina* piscina;
    integer  fd;              /* Socket file descriptor (signed!) */
        b32  clausa;          /* Connexio clausa? */
    /* par ad connexionem memoratus (tcp_redintegrare): getpeername post
     * RST fallit; par_n 0 = ignotus */
    structura sockaddr_storage  par;
                     integer par_n;
};

/* WSAStartup semel (a systemate numeratur; fossa_windows.c idem
 * facit) */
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

/* nuntius errati Winsock (alveus staticus; filum unum) */
interior constans character*
_nuntius (
    integer codex)
{
    hic_manens character alveus[CCLVI];
                   DWORD n;

    n = FormatMessageA(
        FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
        NIHIL, (DWORD)codex, 0, alveus, (DWORD)magnitudo(alveus) - 1,
        NIHIL);
    dum (n > 0 && (alveus[n - 1] == '\n' || alveus[n - 1] == '\r'
        || alveus[n - 1] == ' ' || alveus[n - 1] == '.'))
    {
        n--;
    }
    alveus[n] = '\0';
    si (n == 0)
    {
        redde "erratum Winsock";
    }
    redde alveus;
}

/* nihil paratum: non-obstruens (WSAEWOULDBLOCK) aut mora socketi
 * elapsa (WSAETIMEDOUT - POSIX ibi EAGAIN dat) */
interior b32
_iterum_tentandum (
    integer codex)
{
    redde codex == WSAEWOULDBLOCK || codex == WSAETIMEDOUT;
}

/* parem memorare (addressus crudus) */

interior vacuum
_parem_memorare (
                 TcpConnexio* conn,
    constans structura sockaddr* sa,
                    integer  n)
{
    si (sa != NIHIL && n > 0 && n <= (integer)magnitudo(conn->par))
    {
        memcpy(&conn->par, sa, (size_t)n);
        conn->par_n = n;
    }
    alioquin
    {
        conn->par_n = 0;
    }
}


/* ========================================================================
 * FUNCTIONES INTERNAE
 * ======================================================================== */

interior TcpResultus
_creare_error (
              TcpError  error,
    constans character* msg,
               Piscina* piscina)
{
    TcpResultus res;
    res.successus  = FALSUM;
    res.connexio   = NIHIL;
    res.error      = error;
    si (msg && piscina)
    {
        res.error_descriptio = chorda_ex_literis(msg, piscina);
    }
    alioquin
    {
        res.error_descriptio.datum    = NIHIL;
        res.error_descriptio.mensura  = 0;
    }
    redde res;
}

interior vacuum
_applicare_optiones (
                 integer  fd,
    constans TcpOptiones* opt)
{
    integer flag;

    si (!opt)
    {
        redde;
    }

    /* TCP_NODELAY */
    si (opt->nodelay)
    {
        flag = 1;
        setsockopt(NEXUS(fd), IPPROTO_TCP, TCP_NODELAY,
            (constans character*)&flag, (integer)magnitudo(flag));
    }

    /* SO_KEEPALIVE */
    si (opt->keepalive)
    {
        flag = 1;
        setsockopt(NEXUS(fd), SOL_SOCKET, SO_KEEPALIVE,
            (constans character*)&flag, (integer)magnitudo(flag));
    }

    /* Timeout */
    si (opt->timeout_ms > 0)
    {
        /* Winsock: millisecunda, non timeval */
        DWORD mora = (DWORD)opt->timeout_ms;

        setsockopt(NEXUS(fd), SOL_SOCKET, SO_RCVTIMEO,
            (constans character*)&mora, (integer)magnitudo(mora));
        setsockopt(NEXUS(fd), SOL_SOCKET, SO_SNDTIMEO,
            (constans character*)&mora, (integer)magnitudo(mora));
    }
}


/* ========================================================================
 * FUNCTIONES PUBLICAE - CONNEXIO
 * ======================================================================== */

TcpOptiones
tcp_optiones_default (vacuum)
{
    TcpOptiones opt;
    opt.timeout_ms  = XXX * M;  /* 30 seconds */
    opt.nodelay     = VERUM;
    opt.keepalive   = FALSUM;
    redde opt;
}

TcpResultus
tcp_connectere (
    constans character* hospes,
                   i32  portus,
               Piscina* piscina)
{
    TcpOptiones opt = tcp_optiones_default();
    redde tcp_connectere_cum_optionibus(hospes, portus, &opt, piscina);
}

TcpResultus
tcp_connectere_cum_optionibus (
      constans character* hospes,
                     i32  portus,
    constans TcpOptiones* optiones,
                 Piscina* piscina)
{
           TcpResultus  res;
           TcpConnexio* conn;
    structura addrinfo  hints;
    structura addrinfo* result;
    structura addrinfo* rp;
             character portus_str[VIII];
               integer status;
               integer fd;
               integer erratum_ultimum = 0;
    structura sockaddr_storage par;
                     integer par_n;

    /* Validare argumenta */
    si (!hospes || !piscina)
    {
        redde _creare_error(TCP_ERROR_CONNEXIO, "Argumenta invalida",
            piscina);
    }

    /* Convertere portus ad chorda */
    {
              i32 p = portus;
              i32 i = 0;
        character temp[VIII];
              i32 len;

        si (p == 0)
        {
            portus_str[0] = '0';
            portus_str[I] = '\0';
        }
        alioquin
        {
            dum (p > 0 && i < VII)
            {
                temp[i++]  = (character)('0' + (p % X));
                p          /= X;
            }
            len = i;
            per (i = 0; i < len; i++)
            {
                portus_str[i] = temp[len - I - i];
            }
            portus_str[len] = '\0';
        }
    }

    si (!_initiare())
    {
        redde _creare_error(TCP_ERROR_CONNEXIO, "WSAStartup fallitum",
            piscina);
    }

    /* Setup hints pro getaddrinfo */
    memset(&hints, 0, magnitudo(hints));
    hints.ai_family    = AF_UNSPEC;      /* IPv4 vel IPv6 */
    hints.ai_socktype  = SOCK_STREAM;  /* TCP */
    hints.ai_protocol  = IPPROTO_TCP;

    /* DNS resolutio */
    status = getaddrinfo(hospes, portus_str, &hints, &result);
    si (status != 0)
    {
        redde _creare_error(TCP_ERROR_DNS, gai_strerrorA(status),
            piscina);
    }

    /* Probare omnes addresses */
    fd = -1;
    memset(&par, 0, magnitudo(par));
    par_n = 0;
    per (rp = result; rp != NIHIL; rp = rp->ai_next)
    {
        fd = (integer)socket(rp->ai_family, rp->ai_socktype,
            rp->ai_protocol);
        si (fd == -1)
        {
            perge;
        }

        {
            integer r = connect(NEXUS(fd), rp->ai_addr,
                (integer)rp->ai_addrlen);

            si (r == 0)
            {
                /* Successus! - par memoratur ante freeaddrinfo */
                si (rp->ai_addrlen <= magnitudo(par))
                {
                    memcpy(&par, rp->ai_addr, (size_t)rp->ai_addrlen);
                    par_n = (integer)rp->ai_addrlen;
                }
                frange;
            }
            erratum_ultimum = WSAGetLastError();
        }

        closesocket(NEXUS(fd));
        fd = -1;
    }

    freeaddrinfo(result);

    si (fd == -1)
    {
        redde _creare_error(TCP_ERROR_CONNEXIO,
            _nuntius(erratum_ultimum), piscina);
    }

    /* Applicare optiones */
    _applicare_optiones(fd, optiones);

    /* Allocare connexio */
    conn = (TcpConnexio*)piscina_allocare(piscina,
        (i64)magnitudo(TcpConnexio));
    si (!conn)
    {
        closesocket(NEXUS(fd));
        redde _creare_error(TCP_ERROR_CONNEXIO, "Allocatio fallita",
            piscina);
    }

    conn->piscina  = piscina;
    conn->fd       = fd;
    conn->clausa   = FALSUM;
    _parem_memorare(conn, (constans structura sockaddr*)(vacuum*)&par,
        par_n);

    res.successus                 = VERUM;
    res.connexio                  = conn;
    res.error                     = TCP_OK;
    res.error_descriptio.datum    = NIHIL;
    res.error_descriptio.mensura  = 0;

    redde res;
}


/* --- connexio non-blocans (http-vocatio II.2) --- */

interior TcpError
_ponere_non_blocans_fd (
    integer fd,
        b32 non_blocans);

interior TcpConnexio*
_connexionem_creare (
    integer  fd,
    Piscina* piscina)
{
    TcpConnexio* conn;

    conn = (TcpConnexio*)piscina_allocare(piscina,
        (i64)magnitudo(TcpConnexio));
    si (!conn)
    {
        redde NIHIL;
    }
    conn->piscina  = piscina;
    conn->fd       = fd;
    conn->clausa   = FALSUM;
    conn->par_n    = 0;
    redde conn;
}

TcpResultus
tcp_incipere (
    constans i8* addressus,
            i32  mensura,
        Piscina* piscina)
{
    constans structura sockaddr* sa;
                  TcpResultus  res;
                  TcpOptiones  opt;
                  TcpConnexio* conn;
                      integer  fd;
                      integer  r;
                      integer  erratum;

    si (!addressus || mensura == 0 || !piscina)
    {
        redde _creare_error(TCP_ERROR_CONNEXIO, "Argumenta invalida",
            piscina);
    }
    si (!_initiare())
    {
        redde _creare_error(TCP_ERROR_CONNEXIO, "WSAStartup fallitum",
            piscina);
    }
    sa = (constans structura sockaddr*)(constans vacuum*)addressus;
    fd = (integer)socket(sa->sa_family, SOCK_STREAM, IPPROTO_TCP);
    si (fd == -1)
    {
        redde _creare_error(TCP_ERROR_CONNEXIO,
            _nuntius(WSAGetLastError()), piscina);
    }
    si (_ponere_non_blocans_fd(fd, VERUM) != TCP_OK)
    {
        closesocket(NEXUS(fd));
        redde _creare_error(TCP_ERROR_CONNEXIO, "O_NONBLOCK fallitum",
            piscina);
    }
    opt.timeout_ms  = 0;          /* tempora vocantis, non socket */
    opt.nodelay     = VERUM;
    opt.keepalive   = FALSUM;
    _applicare_optiones(fd, &opt);

    /* WSAEWOULDBLOCK = in fundo pergit (POSIX: EINPROGRESS) */
    r = connect(NEXUS(fd), sa, (integer)mensura);
    si (r == -1 && WSAGetLastError() != WSAEWOULDBLOCK)
    {
        erratum = WSAGetLastError();
        closesocket(NEXUS(fd));
        redde _creare_error(TCP_ERROR_CONNEXIO, _nuntius(erratum),
            piscina);
    }

    conn = _connexionem_creare(fd, piscina);
    si (!conn)
    {
        closesocket(NEXUS(fd));
        redde _creare_error(TCP_ERROR_CONNEXIO, "Allocatio fallita",
            piscina);
    }
    _parem_memorare(conn, sa, (integer)mensura);
    res.successus                 = VERUM;
    res.connexio                  = conn;
    res.error                     = TCP_OK;
    res.error_descriptio.datum    = NIHIL;
    res.error_descriptio.mensura  = 0;
    redde res;
}

TcpError
tcp_incipere_perficere (
    TcpConnexio* connexio,
         chorda* descriptio,
        Piscina* piscina)
{
      integer erratum  = 0;
    integer n        = (integer)magnitudo(erratum);

    si (!connexio || connexio->fd < 0)
    {
        redde TCP_ERROR_IO;
    }
    si (getsockopt(NEXUS(connexio->fd), SOL_SOCKET, SO_ERROR,
        (character*)&erratum, &n) != 0)
    {
        erratum = WSAGetLastError();
    }
    si (erratum == 0)
    {
        redde TCP_OK;
    }
    si (descriptio && piscina)
    {
        *descriptio = chorda_ex_literis(_nuntius(erratum), piscina);
    }
    redde TCP_ERROR_CONNEXIO;
}

TcpResultus
tcp_redintegrare (
             TcpConnexio* connexio,
    constans TcpOptiones* optiones,
                 Piscina* piscina)
{
    structura sockaddr_storage  par;
                     integer mensura = (integer)magnitudo(par);
                   TcpResultus res;
                       integer nova;
                       integer r;
                       integer erratum;

    si (!connexio || connexio->fd < 0)
    {
        redde _creare_error(TCP_ERROR_CONNEXIO, "par ignotus", piscina);
    }
    /* par memoratus primum (getpeername post RST fallit), deinde
     * fossa */
    si (connexio->par_n > 0)
    {
        memcpy(&par, &connexio->par, (size_t)connexio->par_n);
        mensura = connexio->par_n;
    }
    alioquin si (getpeername(NEXUS(connexio->fd),
                 (structura sockaddr*)(vacuum*)&par, &mensura) != 0)
    {
        redde _creare_error(TCP_ERROR_CONNEXIO, "par ignotus", piscina);
    }
    si (!_initiare())
    {
        redde _creare_error(TCP_ERROR_CONNEXIO, "WSAStartup fallitum",
            piscina);
    }
    nova = (integer)socket(
        ((structura sockaddr*)(vacuum*)&par)->sa_family,
        SOCK_STREAM, IPPROTO_TCP);
    si (nova == -1)
    {
        redde _creare_error(TCP_ERROR_CONNEXIO,
            _nuntius(WSAGetLastError()), piscina);
    }
    si (optiones == NIHIL)
    {
        TcpOptiones opt;

        si (_ponere_non_blocans_fd(nova, VERUM) != TCP_OK)
        {
            closesocket(NEXUS(nova));
            redde _creare_error(TCP_ERROR_CONNEXIO,
                "O_NONBLOCK fallitum", piscina);
        }
        opt.timeout_ms  = 0;
        opt.nodelay     = VERUM;
        opt.keepalive   = FALSUM;
        _applicare_optiones(nova, &opt);
        /* WSAEWOULDBLOCK = in fundo pergit (ut tcp_incipere) */
        r = connect(NEXUS(nova), (structura sockaddr*)(vacuum*)&par,
            mensura);
        si (r == -1 && WSAGetLastError() != WSAEWOULDBLOCK)
        {
            erratum = WSAGetLastError();
            closesocket(NEXUS(nova));
            redde _creare_error(TCP_ERROR_CONNEXIO, _nuntius(erratum),
                piscina);
        }
    }
    alioquin
    {
        r = connect(NEXUS(nova), (structura sockaddr*)(vacuum*)&par,
            mensura);
        si (r != 0)
        {
            erratum = WSAGetLastError();
            closesocket(NEXUS(nova));
            redde _creare_error(TCP_ERROR_CONNEXIO, _nuntius(erratum),
                piscina);
        }
        _applicare_optiones(nova, optiones);
    }
    /* Windows dup2 socketorum non habet: fossa vetus clauditur (par
     * EOF videt) et connexio NUMERUM NOVUM accipit - vocans qui
     * veterem in reactore inscripsit iterum inscribat (tcp.h) */
    closesocket(NEXUS(connexio->fd));
    connexio->fd = nova;
    connexio->clausa              = FALSUM;
    res.successus                 = VERUM;
    res.connexio                  = connexio;
    res.error                     = TCP_OK;
    res.error_descriptio.datum    = NIHIL;
    res.error_descriptio.mensura  = 0;
    redde res;
}

TcpConnexio*
tcp_ex_fossa (
    integer  fossa,
    Piscina* piscina)
{
    TcpConnexio* conn;

    si (fossa < 0 || !piscina)
    {
        redde NIHIL;
    }
    conn = _connexionem_creare(fossa, piscina);
    si (conn)
    {
        conn->par_n = (integer)magnitudo(conn->par);
        si (getpeername(NEXUS(fossa),
            (structura sockaddr*)(vacuum*)&conn->par, &conn->par_n)
            != 0)
        {
            conn->par_n = 0;
        }
    }
    redde conn;
}


/* ========================================================================
 * FUNCTIONES PUBLICAE - I/O
 * ======================================================================== */

s32
tcp_mittere (
    TcpConnexio* connexio,
    constans i8* data,
            i32  mensura)
{
    integer n;

    si (!connexio || connexio->clausa || connexio->fd < 0)
    {
        redde -1;
    }

    si (!data || mensura <= 0)
    {
        redde 0;
    }

    n = send(NEXUS(connexio->fd), (constans character*)data,
        (integer)mensura, 0);

    si (n < 0)
    {
        si (_iterum_tentandum(WSAGetLastError()))
        {
            redde 0;
        }
        redde -1;
    }

    redde (s32)n;
}

b32
tcp_mittere_omnia (
    TcpConnexio* connexio,
    constans i8* data,
            i32  mensura)
{
    i32 totalis = 0;
    i32 restans = mensura;

    si (!connexio || connexio->clausa || !data || mensura <= 0)
    {
        redde FALSUM;
    }

    dum (restans > 0)
    {
        s32 n = tcp_mittere(connexio, data + totalis, restans);
        si (n < 0)
        {
            redde FALSUM;
        }
        si (n == 0)
        {
            /* Socket non paratus, breve mora et retry */
            Sleep(1);  /* 1ms */
            perge;
        }
        totalis += (i32)n;
        restans -= (i32)n;
    }

    redde VERUM;
}

s32
tcp_recipere (
    TcpConnexio* connexio,
             i8* buffer,
            i32  capacitas)
{
    integer n;

    si (!connexio || connexio->clausa || connexio->fd < 0)
    {
        redde -1;
    }

    si (!buffer || capacitas <= 0)
    {
        redde 0;
    }

    n = recv(NEXUS(connexio->fd), (character*)buffer,
        (integer)capacitas, 0);

    si (n < 0)
    {
        si (_iterum_tentandum(WSAGetLastError()))
        {
            redde TCP_ITERUM;
        }
        redde -1;
    }

    si (n == 0)
    {
        /* Connexio clausa ab hospite */
        connexio->clausa = VERUM;
    }

    redde (s32)n;
}

vacuum
tcp_claudere (
    TcpConnexio* connexio)
{
    si (!connexio)
    {
        redde;
    }

    /* SEMPER claudere: clausa a tcp_recipere poni potest (par clausit)
     * dum fossa nostra adhuc aperta est - olim close() omittebatur et
     * fossa omnis connexionis ab hospite clausae peribat (http-vocatio
     * R5; omnis http_exsequi legit usque ad clausuram) */
    si (connexio->fd >= 0)
    {
        closesocket(NEXUS(connexio->fd));
        connexio->fd = -1;
    }
    connexio->clausa = VERUM;
}


/* ========================================================================
 * FUNCTIONES PUBLICAE - UTILITAS
 * ======================================================================== */

s32
tcp_obtinere_fd (
    TcpConnexio* connexio)
{
    si (!connexio)
    {
        redde -1;
    }
    redde connexio->fd;
}

b32
tcp_est_valida (
    TcpConnexio* connexio)
{
    redde connexio != NIHIL && !connexio->clausa && connexio->fd >= 0;
}

constans character*
tcp_error_descriptio (
    TcpError error)
{
    commutatio (error)
    {
        casus TCP_OK:              redde "OK";
        casus TCP_ERROR_DNS:       redde "DNS resolutio fallita";
        casus TCP_ERROR_CONNEXIO:  redde "Connexio fallita";
        casus TCP_ERROR_TIMEOUT:   redde "Timeout";
        casus TCP_ERROR_CLAUSUM:   redde "Connexio clausa";
        casus TCP_ERROR_IO:        redde "I/O error";
        casus TCP_ERROR_ITERUM:    redde "Nihil paratum - iterum";
        ordinarius:                redde "Error ignotus";
    }
}


/* ========================================================================
 * STRUCTURA INTERNA - SERVUS
 * ======================================================================== */

structura TcpServus {
       Piscina* piscina;
       integer  fd;
           b32  auscultans;
           b32  non_blocans;
    TcpAddress  ligatum;
};


/* ========================================================================
 * FUNCTIONES INTERNAE - SERVUS
 * ======================================================================== */

interior TcpServusResultus
_creare_servus_error (
              TcpError  error,
    constans character* msg,
               Piscina* piscina)
{
    TcpServusResultus res;
    res.successus  = FALSUM;
    res.servus     = NIHIL;
    res.error      = error;
    si (msg && piscina)
    {
        res.error_descriptio = chorda_ex_literis(msg, piscina);
    }
    alioquin
    {
        res.error_descriptio.datum    = NIHIL;
        res.error_descriptio.mensura  = 0;
    }
    redde res;
}

interior TcpError
_ponere_non_blocans_fd (
    integer fd,
        b32 non_blocans)
{
    u_long modus = non_blocans ? 1u : 0u;

    si (ioctlsocket(NEXUS(fd), (long)FIONBIO, &modus) != 0)
    {
        redde TCP_ERROR_IO;
    }

    redde TCP_OK;
}


/* ========================================================================
 * FUNCTIONES PUBLICAE - SERVUS
 * ======================================================================== */

TcpServusOptiones
tcp_servus_optiones_default (vacuum)
{
    TcpServusOptiones opt;
    opt.tergum            = CXXVIII;        /* 128 backlog */
    opt.reuti_inscriptio  = VERUM;
    opt.non_blocans       = VERUM;
    redde opt;
}

TcpServusResultus
tcp_servus_creare (
        i32  portus,
    Piscina* piscina)
{
    TcpServusOptiones opt = tcp_servus_optiones_default();
    redde tcp_servus_creare_cum_optionibus(NIHIL, portus, &opt,
        piscina);
}

TcpServusResultus
tcp_servus_creare_cum_optionibus (
            constans character* hospes,
                           i32  portus,
    constans TcpServusOptiones* optiones,
                       Piscina* piscina)
{
        TcpServusResultus  res;
                TcpServus* servus;
                  integer  fd;
                  integer  flag;
    structura sockaddr_in  addr;
                integer addr_len;

    /* Validare argumenta */
    si (!piscina)
    {
        redde _creare_servus_error(TCP_ERROR_CONNEXIO, "Piscina NIHIL",
            NIHIL);
    }

    si (!optiones)
    {
        redde _creare_servus_error(TCP_ERROR_CONNEXIO, "Optiones NIHIL",
            piscina);
    }

    si (!_initiare())
    {
        redde _creare_servus_error(TCP_ERROR_CONNEXIO,
            "WSAStartup fallitum", piscina);
    }

    /* Creare socket */
    fd = (integer)socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    si (fd == -1)
    {
        redde _creare_servus_error(TCP_ERROR_CONNEXIO,
            _nuntius(WSAGetLastError()), piscina);
    }

    /* SO_EXCLUSIVEADDRUSE, non SO_REUSEADDR (vide caput plagulae) */
    si (optiones->reuti_inscriptio)
    {
        flag = 1;
        si (setsockopt(NEXUS(fd), SOL_SOCKET, SO_EXCLUSIVEADDRUSE,
                       (constans character*)&flag,
                       (integer)magnitudo(flag)) == -1)
        {
            closesocket(NEXUS(fd));
            redde _creare_servus_error(TCP_ERROR_CONNEXIO,
                                        "SO_EXCLUSIVEADDRUSE fallita",
                                        piscina);
        }
    }

    /* Non-blocking mode */
    si (optiones->non_blocans)
    {
        si (_ponere_non_blocans_fd(fd, VERUM) != TCP_OK)
        {
            closesocket(NEXUS(fd));
            redde _creare_servus_error(TCP_ERROR_IO,
                                        "Non-blocking mode fallita",
                                        piscina);
        }
    }

    /* Setup address */
    memset(&addr, 0, magnitudo(addr));
    addr.sin_family  = AF_INET;
    addr.sin_port    = htons((u_short)portus);

    si (hospes != NIHIL && hospes[0] != '\0')
    {
        /* Ligare ad specifica interface */
        structura addrinfo  hints;
        structura addrinfo* result;
                   integer status;

        memset(&hints, 0, magnitudo(hints));
        hints.ai_family    = AF_INET;
        hints.ai_socktype  = SOCK_STREAM;

        status = getaddrinfo(hospes, NIHIL, &hints, &result);
        si (status != 0)
        {
            closesocket(NEXUS(fd));
            redde _creare_servus_error(TCP_ERROR_DNS,
                gai_strerrorA(status), piscina);
        }

        memcpy(&addr.sin_addr,
               &((structura sockaddr_in*)result->ai_addr)->sin_addr,
               magnitudo(addr.sin_addr));
        freeaddrinfo(result);
    }
    alioquin
    {
        /* INADDR_ANY - omnes interfaces */
        addr.sin_addr.s_addr = htonl(INADDR_ANY);
    }

    /* Bind */
    si (bind(NEXUS(fd), (structura sockaddr*)&addr,
        (integer)magnitudo(addr)) == -1)
    {
        closesocket(NEXUS(fd));
        redde _creare_servus_error(TCP_ERROR_CONNEXIO,
            _nuntius(WSAGetLastError()), piscina);
    }

    /* Obtinere actual port (si portus 0) */
    addr_len = (integer)magnitudo(addr);
    si (getsockname(NEXUS(fd), (structura sockaddr*)&addr, &addr_len)
        == -1)
    {
        closesocket(NEXUS(fd));
        redde _creare_servus_error(TCP_ERROR_IO,
            _nuntius(WSAGetLastError()), piscina);
    }

    /* Allocare servus */
    servus = (TcpServus*)piscina_allocare(piscina,
        (i64)magnitudo(TcpServus));
    si (!servus)
    {
        closesocket(NEXUS(fd));
        redde _creare_servus_error(TCP_ERROR_CONNEXIO,
            "Allocatio fallita", piscina);
    }

    servus->piscina         = piscina;
    servus->fd              = fd;
    servus->auscultans      = FALSUM;
    servus->non_blocans     = optiones->non_blocans;
    servus->ligatum.portus  = (i32)ntohs(addr.sin_port);

    /* Obtinere hospes string */
    si (hospes != NIHIL && hospes[0] != '\0')
    {
        i32 i;
        per (i = 0; i < CCLV && hospes[i] != '\0'; i++)
        {
            servus->ligatum.hospes[i] = hospes[i];
        }
        servus->ligatum.hospes[i] = '\0';
    }
    alioquin
    {
        servus->ligatum.hospes[0]    = '0';
        servus->ligatum.hospes[I]    = '.';
        servus->ligatum.hospes[II]   = '0';
        servus->ligatum.hospes[III]  = '.';
        servus->ligatum.hospes[IV]   = '0';
        servus->ligatum.hospes[V]    = '.';
        servus->ligatum.hospes[VI]   = '0';
        servus->ligatum.hospes[VII]  = '\0';
    }

    res.successus                 = VERUM;
    res.servus                    = servus;
    res.error                     = TCP_OK;
    res.error_descriptio.datum    = NIHIL;
    res.error_descriptio.mensura  = 0;

    redde res;
}

TcpError
tcp_servus_auscultare (
    TcpServus* servus,
          i32  tergum)
{
    si (!servus || servus->fd < 0)
    {
        redde TCP_ERROR_IO;
    }

    si (servus->auscultans)
    {
        /* Iam auscultans */
        redde TCP_OK;
    }

    si (tergum <= 0)
    {
        tergum = CXXVIII;
    }

    si (listen(NEXUS(servus->fd), (integer)tergum) == -1)
    {
        redde TCP_ERROR_IO;
    }

    servus->auscultans = VERUM;
    redde TCP_OK;
}

TcpResultus
tcp_servus_accipere (
    TcpServus* servus,
      Piscina* piscina)
{
              TcpResultus  res;
              TcpConnexio* conn;
                  integer  client_fd;
    structura sockaddr_in  client_addr;
                integer addr_len;

    si (!servus || !piscina)
    {
        redde _creare_error(TCP_ERROR_CONNEXIO, "Argumenta invalida",
            piscina);
    }

    si (!servus->auscultans)
    {
        redde _creare_error(TCP_ERROR_IO, "Servus non auscultans",
            piscina);
    }

    addr_len = (integer)magnitudo(client_addr);
    client_fd = (integer)accept(NEXUS(servus->fd),
        (structura sockaddr*)&client_addr, &addr_len);

    si (client_fd == -1)
    {
        si (WSAGetLastError() == WSAEWOULDBLOCK)
        {
            /* Non-blocking et nullae connexiones - non est error */
            redde _creare_error(TCP_ERROR_ITERUM, "Nullae connexiones",
                piscina);
        }
        redde _creare_error(TCP_ERROR_CONNEXIO,
            _nuntius(WSAGetLastError()), piscina);
    }


    /* TCP_NODELAY in fd accepto - responsa parva sine mora Nagle */
    {
        TcpOptiones opt_accepti;
        opt_accepti.timeout_ms  = 0;
        opt_accepti.nodelay     = VERUM;
        opt_accepti.keepalive   = FALSUM;
        _applicare_optiones(client_fd, &opt_accepti);
    }

    /* Inherit non-blocking mode */
    si (servus->non_blocans)
    {
        _ponere_non_blocans_fd(client_fd, VERUM);
    }

    /* Allocare connexio */
    conn = (TcpConnexio*)piscina_allocare(piscina,
        (i64)magnitudo(TcpConnexio));
    si (!conn)
    {
        closesocket(NEXUS(client_fd));
        redde _creare_error(TCP_ERROR_CONNEXIO, "Allocatio fallita",
            piscina);
    }

    conn->piscina  = piscina;
    conn->fd       = client_fd;
    conn->clausa   = FALSUM;
    _parem_memorare(conn, (constans structura sockaddr*)(vacuum*)
        &client_addr, addr_len);

    res.successus                 = VERUM;
    res.connexio                  = conn;
    res.error                     = TCP_OK;
    res.error_descriptio.datum    = NIHIL;
    res.error_descriptio.mensura  = 0;

    redde res;
}

integer
tcp_servus_obtinere_fd (
    TcpServus* servus)
{
    si (!servus)
    {
        redde -1;
    }
    redde servus->fd;
}

i32
tcp_servus_obtinere_portum (
    TcpServus* servus)
{
    si (!servus)
    {
        redde 0;
    }
    redde servus->ligatum.portus;
}

TcpAddress
tcp_servus_obtinere_address (
    TcpServus* servus)
{
    TcpAddress addr;

    si (!servus)
    {
        addr.hospes[0]  = '\0';
        addr.portus     = 0;
        redde addr;
    }

    redde servus->ligatum;
}

vacuum
tcp_servus_claudere (
    TcpServus* servus)
{
    si (!servus)
    {
        redde;
    }

    si (servus->fd >= 0)
    {
        closesocket(NEXUS(servus->fd));
        servus->fd = -1;
    }

    servus->auscultans = FALSUM;
}


/* ========================================================================
 * FUNCTIONES PUBLICAE - NON-BLOCKING
 * ======================================================================== */

TcpError
tcp_ponere_non_blocans (
    TcpConnexio* connexio,
            b32  non_blocans)
{
    si (!connexio || connexio->fd < 0)
    {
        redde TCP_ERROR_IO;
    }

    redde _ponere_non_blocans_fd(connexio->fd, non_blocans);
}

TcpAddress
tcp_obtinere_peer_address (
    TcpConnexio* connexio)
{
               TcpAddress addr;
    structura sockaddr_in peer_addr;
                integer addr_len;

    addr.hospes[0]  = '\0';
    addr.portus     = 0;

    si (!connexio || connexio->fd < 0)
    {
        redde addr;
    }

    addr_len = (integer)magnitudo(peer_addr);
    si (getpeername(NEXUS(connexio->fd),
        (structura sockaddr*)&peer_addr, &addr_len) == 0)
    {
        inet_ntop(AF_INET, &peer_addr.sin_addr, addr.hospes,
            magnitudo(addr.hospes));
        addr.portus = (i32)ntohs(peer_addr.sin_port);
    }

    redde addr;
}

#else /* !_WIN32 */

#include "latina.h"
nomen integer tcp_windows_vacuum;

#endif /* _WIN32 */
