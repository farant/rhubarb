/* tcp.h - Bibliotheca TCP (Connexiones Rete)
 *
 * API platform-agnostica pro connexionibus TCP.
 * Implementatio: tcp_posix.c (macOS, Linux), tcp_windows.c (Winsock)
 *
 * USUS:
 *   TcpResultus res = tcp_connectere("httpbin.org", 80, piscina);
 *   si (res.successus) {
 *       tcp_mittere(res.connexio, data, mensura);
 *       s32 n = tcp_recipere(res.connexio, buffer, capacitas);
 *       tcp_claudere(res.connexio);
 *   }
 */

#ifndef TCP_H
#define TCP_H

#include "latina.h"
#include "piscina.h"
#include "chorda.h"


/* ========================================================================
 * TYPI
 * ======================================================================== */

/* Opaque handle - implementatio in tcp_posix.c / tcp_windows.c */
nomen structura TcpConnexio TcpConnexio;

/* Error codes */
nomen enumeratio {
    TCP_OK = 0,
    TCP_ERROR_DNS,           /* DNS resolutio fallita */
    TCP_ERROR_CONNEXIO,      /* Connexio fallita */
    TCP_ERROR_TIMEOUT,       /* Operatio timeout */
    TCP_ERROR_CLAUSUM,       /* Connexio clausa ab hospite */
    TCP_ERROR_IO,            /* I/O error */
    TCP_ERROR_ITERUM         /* Non-blocans: nihil paratum, iterum tentare */
} TcpError;

/* Resultus connexionis */
nomen structura {
            b32  successus;
    TcpConnexio* connexio;
       TcpError  error;
         chorda  error_descriptio;
} TcpResultus;

/* Optiones */
nomen structura {
    i32 timeout_ms;          /* Timeout in milliseconds (0 = infinitus) */
    b32 nodelay;             /* TCP_NODELAY (disable Nagle) */
    b32 keepalive;           /* SO_KEEPALIVE */
} TcpOptiones;


/* ========================================================================
 * FUNCTIONES - CONNEXIO
 * ======================================================================== */

/* Connectere ad hospes:portus
 *
 * hospes:  Nomen DNS vel IP address
 * portus:  Numerus portus (e.g., 80, 443)
 * piscina: Arena pro allocationibus
 *
 * Redde: Resultus cum connexio vel error
 */
TcpResultus
tcp_connectere (
    constans character* hospes,
                   i32  portus,
               Piscina* piscina);

/* Connectere cum optionibus */
TcpResultus
tcp_connectere_cum_optionibus (
      constans character* hospes,
                     i32  portus,
    constans TcpOptiones* optiones,
                 Piscina* piscina);

/* Connexio NON-BLOCANS (http-vocatio II.2): socket O_NONBLOCK + connect
 * ad addressum crudum (sockaddr, PORTU POSITO - nomina.h). successus:
 * connexio PENDENS; vocans fossam (tcp_obtinere_fd) ad SCRIBENDUM
 * exspectat, deinde tcp_incipere_perficere. Nullum SO_RCVTIMEO /
 * SO_SNDTIMEO: tempora vocantis sunt (timers reactoris). */
TcpResultus
tcp_incipere (
    constans i8* addressus,
            i32  mensura,
        Piscina* piscina);

/* Post scribibilitatem SOLUM (ante eam SO_ERROR 0 falso diceret):
 * TCP_OK = connexa; aliter TCP_ERROR_CONNEXIO et *descriptio
 * (strerror SO_ERROR) */
TcpError
tcp_incipere_perficere (
    TcpConnexio* connexio,
         chorda* descriptio,
        Piscina* piscina);

/* REDINTEGRARE (tls13-spec II.3, descensus TLS): eundem parem (ad
 * connexionem memoratum; getpeername si ignotus) per fossam NOVAM, deinde dup2 in numerum fossae VETEREM
 * - registrationes vocantium numero innixae (reactor poll()) manent;
 * connexio vetus clauditur (par EOF videt). optiones NIHIL:
 * non-blocans, connexio PENDENS - exspecta scribibilem, deinde
 * tcp_incipere_perficere (ut tcp_incipere). Aliter: connexio obstruens
 * (ut tcp_connectere_cum_optionibus), deinde optiones (moris fossae)
 * applicantur. FALSUM si par ignotus (connexio clausa) aut connexio
 * fallit - connexio tunc non mutatur.
 *
 * WINDOWS: dup2 socketorum non est - connexio eadem manet sed NUMERUS
 * FOSSAE MUTATUR. Vocans qui numerum veterem in reactore inscripsit
 * post successum tcp_obtinere_fd iterum roget, veterem removeat,
 * novum inscribat. Numerus idem sub POSIX solo promittitur. */
TcpResultus
tcp_redintegrare (
             TcpConnexio* connexio,
    constans TcpOptiones* optiones,
                 Piscina* piscina);

/* Fossam exsistentem involvit (probationes, fossae aliunde acceptae);
 * fossa a connexione possidetur - tcp_claudere eam claudit. Fossa
 * negativa -> NIHIL. Sub Windows fossa SOCKETUM esse debet. */
TcpConnexio*
tcp_ex_fossa (
    integer  fossa,
    Piscina* piscina);

/* Optiones default */
TcpOptiones
tcp_optiones_default (vacuum);


/* ========================================================================
 * FUNCTIONES - I/O
 * ======================================================================== */

/* Mittere data
 *
 * Redde: Numerus bytes missi, 0 si socket non paratus (would-block),
 *        -1 si error
 * NOTA: asymmetria deliberata cum tcp_recipere - in mittere 0 nullam
 * collisionem cum EOF habet, ergo 0 = "iterum tentare" hic manet.
 */
s32
tcp_mittere (
    TcpConnexio* connexio,
    constans i8* data,
            i32  mensura);

/* Mittere omnia data (blocking usque omnia missa)
 *
 * Redde: VERUM si omnia missa, FALSUM si error
 */
b32
tcp_mittere_omnia (
    TcpConnexio* connexio,
    constans i8* data,
            i32  mensura);

/* Valor redditus tcp_recipere si non-blocans et nihil paratum (EAGAIN) */
#define TCP_ITERUM (-2)

/* Recipere data
 *
 * Redde: >0          numerus bytes recepti
 *        0           connexio clausa ab hospite (EOF)
 *        TCP_ITERUM  non-blocans et nihil paratum
 *        -1          error
 */
s32
tcp_recipere (
    TcpConnexio* connexio,
             i8* buffer,
            i32  capacitas);

/* Claudere connexionem: fossa SEMPER clauditur (etiam post clausuram
 * paris, quam tcp_recipere notat); iterum vocare tutum */
vacuum
tcp_claudere (
    TcpConnexio* connexio);


/* ========================================================================
 * FUNCTIONES - UTILITAS
 * ======================================================================== */

/* Obtinere file descriptor (pro select/poll) */
s32
tcp_obtinere_fd (
    TcpConnexio* connexio);

/* Verificare si connexio valida */
b32
tcp_est_valida (
    TcpConnexio* connexio);

/* Obtinere error descriptio */
constans character*
tcp_error_descriptio (
    TcpError error);


/* ========================================================================
 * TYPI - SERVUS (SERVER)
 * ======================================================================== */

/* Opaque handle pro server socket */
nomen structura TcpServus TcpServus;

/* Address info */
nomen structura {
    character hospes[CCLVI];
          i32 portus;
} TcpAddress;

/* Server optiones */
nomen structura {
    i32 tergum;              /* listen() backlog (default CXXVIII) */
    b32 reuti_inscriptio;    /* SO_REUSEADDR (default VERUM); sub
                              * Windows SO_EXCLUSIVEADDRUSE - ibi
                              * REUSEADDR raptum portus permittit */
    b32 non_blocans;         /* O_NONBLOCK (default VERUM) */
} TcpServusOptiones;

/* Server resultus */
nomen structura {
          b32  successus;
    TcpServus* servus;
     TcpError  error;
       chorda  error_descriptio;
} TcpServusResultus;


/* ========================================================================
 * FUNCTIONES - SERVUS
 * ======================================================================== */

/* Creare server et ligare ad portum
 *
 * portus:  Numerus portus (0 = auto-select)
 * piscina: Arena pro allocationibus
 *
 * Redde: Resultus cum servus vel error
 */
TcpServusResultus
tcp_servus_creare (
        i32  portus,
    Piscina* piscina);

/* Creare server cum optionibus
 *
 * hospes:   Interface ad ligandum (NIHIL = INADDR_ANY = omnes interfaces)
 * portus:   Numerus portus
 * optiones: Optiones server
 * piscina:  Arena pro allocationibus
 */
TcpServusResultus
tcp_servus_creare_cum_optionibus (
            constans character* hospes,
                           i32  portus,
    constans TcpServusOptiones* optiones,
                       Piscina* piscina);

/* Optiones default pro server */
TcpServusOptiones
tcp_servus_optiones_default (vacuum);

/* Incipere auscultare pro connexionibus
 *
 * tergum: Maximum pending connexiones (0 = use default)
 *
 * Redde: TCP_OK vel error
 */
TcpError
tcp_servus_auscultare (
    TcpServus* servus,
          i32  tergum);

/* Accipere connexionem (blocking vel non-blocking secundum optiones)
 *
 * servus:  Server socket
 * piscina: Arena pro nova connexione
 *
 * Redde: Resultus cum nova TcpConnexio vel error
 *        Si non_blocans et nullae connexiones, error = TCP_ERROR_ITERUM
 */
TcpResultus
tcp_servus_accipere (
    TcpServus* servus,
      Piscina* piscina);

/* Obtinere file descriptor (pro reactor/poll) */
integer
tcp_servus_obtinere_fd (
    TcpServus* servus);

/* Obtinere portum ligatum (utilis si portus 0 usus) */
i32
tcp_servus_obtinere_portum (
    TcpServus* servus);

/* Obtinere address ligatam */
TcpAddress
tcp_servus_obtinere_address (
    TcpServus* servus);

/* Claudere server */
vacuum
tcp_servus_claudere (
    TcpServus* servus);


/* ========================================================================
 * FUNCTIONES - NON-BLOCKING
 * ======================================================================== */

/* Ponere non-blocking mode pro connexione
 *
 * Redde: TCP_OK vel error
 */
TcpError
tcp_ponere_non_blocans (
    TcpConnexio* connexio,
            b32  non_blocans);

/* Obtinere peer address ex connexione */
TcpAddress
tcp_obtinere_peer_address (
    TcpConnexio* connexio);


#endif /* TCP_H */
