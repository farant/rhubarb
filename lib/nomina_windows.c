/* nomina_windows.c - resolutio nominum sub Windows (vide caput
 * nomina.h).
 *
 * GRADUS PRIMUS: getaddrinfo IN PROCESSU IPSO. Windows fork non habet
 * (via nomina_posix.c clausa) et domus fila non habet. Ergo:
 * - IP litteralis (AI_NUMERICHOST): numquam obstat, ut alibi.
 * - nomen verum: getaddrinfo INTRA nomina_quaerere_incipere vocatur et
 *   OBSTAT donec resolutor systematis respondeat (hosts, DNS, mora
 *   resolutoris ipsius). Reactor vocantis interim stat.
 * Contractus ceterus idem: finis SEMEL, per timer reactoris (0 ms),
 * numquam intra nomina_quaerere_incipere; abrumpere timer tollit et
 * finis numquam venit. Fossa nulla in reactorem intrat.
 *
 * Gradus alter (non factus): GetAddrInfoExW cum OVERLAPPED - responsum
 * in filo systematis venit, quod octetum unum in par fossarum
 * (fossa_par_creare) scriberet; tunc incipere iam non obstaret.
 *
 * Portus ut "servitium" numericum datur (AI_NUMERICSERV): getaddrinfo
 * sockaddr portu posito reddit. */
#ifdef _WIN32
#include "systema_windows.h"
#include "nomina.h"

#include <stdio.h>
#include <string.h>

#pragma comment(lib, "ws2_32")

structura NominaQuaestio {
             Reactor* reactor;
         NominaFinis  finis;
              vacuum* datum;
             Piscina* piscina;
     NominaAddressus  addressus[NOMINA_ADDRESSUS_MAXIMI];
                 i32  numerus;
      ReactorTimerId  mora;
                 b32  mora_posita;
                 b32  finita;
              chorda  error;
};

/* Winsock semel initiatur; numquam dimittitur (processus finis id
 * facit) */
interior b32
_initiare (vacuum)
{
    hic_manens b32 initiatum = FALSUM;
           WSADATA data;

    si (initiatum)
    {
        redde VERUM;
    }
    si (WSAStartup(MAKEWORD(II, II), &data) != ZEPHYRUM)
    {
        redde FALSUM;
    }
    initiatum = VERUM;
    redde VERUM;
}

interior vacuum
_moram_tollere (
    NominaQuaestio* q)
{
    si (q->mora_posita)
    {
        (vacuum)reactor_timer_cancellare(q->reactor, q->mora);
        q->mora_posita = FALSUM;
    }
}

interior vacuum
_finire (
    vacuum* datum)
{
    NominaQuaestio* q = (NominaQuaestio*)datum;

    q->mora_posita = FALSUM;   /* incensus */
    si (q->finita)
    {
        redde;
    }
    q->finita = VERUM;
    si (q->numerus == ZEPHYRUM && q->error.mensura == ZEPHYRUM)
    {
        q->error = chorda_ex_literis("nomen ignotum", q->piscina);
    }
    nomina_familias_alternare(q->addressus, q->numerus);
    q->finis(q->datum, q->addressus, q->error.mensura > ZEPHYRUM
        ? ZEPHYRUM : q->numerus, q->error);
}

interior b32
_finire_post (
    NominaQuaestio* q)
{
    _moram_tollere(q);
    q->mora         = reactor_timer_adicere(q->reactor, ZEPHYRUM,
        FALSUM, _finire, q);
    q->mora_posita  = (q->mora != REACTOR_TIMER_ERROR);
    redde q->mora_posita;
}

/* addrinfo -> quaestio */
interior vacuum
_addressus_accipere (
        NominaQuaestio* q,
    structura addrinfo* ai)
{
    structura addrinfo* p;

    per (p = ai; p && q->numerus < NOMINA_ADDRESSUS_MAXIMI;
         p = p->ai_next)
    {
        NominaAddressus* a = &q->addressus[q->numerus];

        si (   (p->ai_family != AF_INET && p->ai_family != AF_INET6)
            || p->ai_addr == NIHIL || p->ai_addrlen == ZEPHYRUM
            || p->ai_addrlen > (size_t)NOMINA_ADDRESSUS_OCTETI)
        {
            perge;
        }
        memcpy(a->octeti, p->ai_addr, p->ai_addrlen);
        a->mensura = (i32)p->ai_addrlen;
        a->familia = (s32)p->ai_family;
        q->numerus++;
    }
}

/* codex erratus getaddrinfo -> error nominatus */
interior vacuum
_erratum_accipere (
    NominaQuaestio* q,
           integer  erratum)
{
    character nuntius[CXXVIII];

    si (   erratum == EAI_NONAME || erratum == WSAHOST_NOT_FOUND
        || erratum == WSANO_DATA)
    {
        q->error = chorda_ex_literis("nomen ignotum", q->piscina);
        redde;
    }
    sprintf(nuntius, "DNS erratum: %d", erratum);
    q->error = chorda_ex_literis(nuntius, q->piscina);
}

NominaQuaestio*
nomina_quaerere_incipere (
        Reactor* reactor,
         chorda  hospes,
            i32  portus,
    NominaFinis  finis,
         vacuum* datum,
        Piscina* piscina,
         chorda* error)
{
        NominaQuaestio* q;
             character* hospes_c;
             character  servitium[XVI];
    structura addrinfo  hints;
    structura addrinfo* ai = NIHIL;
               integer  erratum;

    si (!reactor || !finis || !piscina || hospes.mensura <= ZEPHYRUM)
    {
        si (error && piscina)
        {
            *error = chorda_ex_literis("hospes vacuus", piscina);
        }
        redde NIHIL;
    }
    si (!_initiare())
    {
        si (error)
        {
            *error = chorda_ex_literis("Winsock initiari non potest",
                piscina);
        }
        redde NIHIL;
    }
    q = (NominaQuaestio*)piscina_allocare(piscina,
        (memoriae_index)magnitudo(NominaQuaestio));
    memset(q, ZEPHYRUM, magnitudo(NominaQuaestio));
    q->reactor  = reactor;
    q->finis    = finis;
    q->datum    = datum;
    q->piscina  = piscina;
    hospes_c    = chorda_ut_cstr(hospes, piscina);
    sprintf(servitium, "%u", (insignatus integer)portus);

    /* IP litteralis primum (numquam obstat); deinde nomen verum, quod
     * HIC OBSTAT (vide caput plagulae) */
    memset(&hints, ZEPHYRUM, magnitudo(hints));
    hints.ai_family    = AF_UNSPEC;
    hints.ai_socktype  = SOCK_STREAM;
    hints.ai_flags     = AI_NUMERICHOST | AI_NUMERICSERV;
    erratum            = getaddrinfo(hospes_c, servitium, &hints, &ai);
    si (erratum != ZEPHYRUM)
    {
        ai              = NIHIL;
        hints.ai_flags  = AI_NUMERICSERV;
        erratum         = getaddrinfo(hospes_c, servitium, &hints, &ai);
    }
    si (erratum == ZEPHYRUM)
    {
        _addressus_accipere(q, ai);
        freeaddrinfo(ai);
    }
    alioquin
    {
        _erratum_accipere(q, erratum);
    }
    si (!_finire_post(q))
    {
        si (error)
        {
            *error = chorda_ex_literis(
                "timer DNS in reactorem non intrat", piscina);
        }
        redde NIHIL;
    }
    redde q;
}

vacuum
nomina_quaerere_abrumpere (
    NominaQuaestio* q)
{
    si (!q || q->finita)
    {
        redde;
    }
    q->finita = VERUM;
    _moram_tollere(q);
}

#else
#include "latina.h"

nomen integer nomina_windows_vacuum;
#endif
