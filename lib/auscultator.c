/* auscultator.c - portus localis rogationum (vide auscultator.h) */

#include "postulata_posix.h"
#ifdef _WIN32
#include "systema_windows.h"   /* ANTE latina.h */
#endif

#include "auscultator.h"
#include "piscina.h"
#include "processus.h"
#include "chorda.h"
#include "filum.h"
#include "tcp.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#define getpid _getpid   /* <process.h> per systema_windows.h */
#else
#include <unistd.h>
#endif

#define HOSPES_LOCALIS   "127.0.0.1"
#define ROGANTIS_MORA    5000
#define EXPLORANTIS_MORA 1000

structura Auscultator {
        Piscina* piscina;      /* servus et haec structura */
        Piscina* fugax;        /* connexio currens; post eam vacatur */
      TcpServus* servus;
    TcpConnexio* connexio;
            b32  pendet;       /* linea tradita, responsum debetur */
            i32  lectum;
            i32  tacuit;       /* vocationes sine litteris */
            i32  portus;
      character  linea[AUSCULTATOR_LINEA_MAXIMA];
      character  via[DXII];
};

/* connexionem currentem claudere et memoriam eius reddere */
interior vacuum
_abicere (
    Auscultator* a)
{
    si (a->connexio)
    {
        tcp_claudere(a->connexio);
    }
    a->connexio  = NIHIL;
    a->pendet    = FALSUM;
    a->lectum    = ZEPHYRUM;
    a->tacuit    = ZEPHYRUM;
    piscina_vacare(a->fugax);
}

/* directorium plagulae creare si deest */
interior vacuum
_directorium_parare (
    constans character* via)
{
    character directorium[DXII];
          s32 k;
          s32 ultimum = -I;

    per (k = ZEPHYRUM; via[k] && k < DXII - I; k++)
    {
        si (via[k] == '/' || via[k] == '\\')
        {
            ultimum = k;
        }
    }
    si (ultimum <= ZEPHYRUM)
    {
        redde;
    }
    memcpy(directorium, via, (memoriae_index)ultimum);
    directorium[ultimum] = '\0';
    (vacuum)filum_directorium_creare_si_necesse(directorium);
}

/* plagula: linea I portus, linea II processus auscultans (plagulae
 * veteres lineam secundam non habent). Redde: portus, ZEPHYRUM si
 * deest aut vitiosus; *pid_out (NIHIL licet) ZEPHYRUM si deest */
interior i32
_plagulam_legere (
    constans character* via,
                   s32* pid_out,
               Piscina* piscina)
{
        chorda  textus = filum_legere_totum(via, piscina);
     character  numerus[XXXII];
     character* finis;
           i32  k;
        longus  valor;
        longus  pid;

    si (pid_out)
    {
        *pid_out = ZEPHYRUM;
    }
    si (textus.mensura == ZEPHYRUM || !textus.datum)
    {
        redde ZEPHYRUM;
    }
    per (k = ZEPHYRUM; k < textus.mensura && k < XXXI; k++)
    {
        numerus[k] = (character)textus.datum[k];
    }
    numerus[k]  = '\0';
    valor       = strtol(numerus, &finis, X);
    si (valor <= 0 || valor > 65535)
    {
        redde ZEPHYRUM;
    }
    pid = strtol(finis, NIHIL, X);
    si (pid_out && pid > 0 && pid <= 2147483647L)
    {
        *pid_out = (s32)pid;
    }
    redde (i32)valor;
}

s32
auscultator_tenens (
    constans character* via_portus)
{
    TcpOptiones  optiones;
    TcpResultus  res;
        Piscina* piscina;
            i32  portus;
            s32  pid;
            s32  tenens = ZEPHYRUM;

    si (!via_portus)
    {
        redde ZEPHYRUM;
    }
    piscina = piscina_generare_dynamicum("auscultator explorans",
        (memoriae_index)4096);
    si (!piscina)
    {
        redde ZEPHYRUM;
    }
    portus = _plagulam_legere(via_portus, &pid, piscina);
    /* pid vivus non sufficit (systema numeros iterum dat), nec portus
     * apertus (alius eum post ruinam accipere potuit): ambo simul */
    si (   portus != ZEPHYRUM && pid != ZEPHYRUM
        && processus_vivus(pid, NIHIL, piscina))
    {
        optiones             = tcp_optiones_default();
        optiones.timeout_ms  = EXPLORANTIS_MORA;
        res = tcp_connectere_cum_optionibus(HOSPES_LOCALIS, portus,
            &optiones, piscina);
        si (res.successus)
        {
            tcp_claudere(res.connexio);
            tenens = pid;
        }
    }
    piscina_destruere(piscina);
    redde tenens;
}

Auscultator*
auscultator_creare (
    constans character* via_portus)
{
    TcpServusOptiones  optiones;
    TcpServusResultus  res;
              Piscina* piscina;
          Auscultator* a;
            character  textus[LXIV];

    si (!via_portus || strlen(via_portus) >= DXII)
    {
        redde NIHIL;
    }
    piscina = piscina_generare_dynamicum("auscultator",
        (memoriae_index)4096);
    si (!piscina)
    {
        redde NIHIL;
    }
    a = (Auscultator*)piscina_conari_allocare(piscina,
        magnitudo(Auscultator));
    si (!a)
    {
        piscina_destruere(piscina);
        redde NIHIL;
    }
    memset(a, ZEPHYRUM, magnitudo(Auscultator));
    a->piscina  = piscina;
    a->fugax    = piscina_generare_dynamicum("auscultator fugax",
        (memoriae_index)4096);
    strcpy(a->via, via_portus);
    optiones              = tcp_servus_optiones_default();
    optiones.non_blocans  = VERUM;
    res = tcp_servus_creare_cum_optionibus(HOSPES_LOCALIS, ZEPHYRUM,
        &optiones, piscina);
    si (   !a->fugax || !res.successus
        || tcp_servus_auscultare(res.servus, IV) != TCP_OK)
    {
        si (res.successus)
        {
            tcp_servus_claudere(res.servus);
        }
        si (a->fugax)
        {
            piscina_destruere(a->fugax);
        }
        piscina_destruere(piscina);
        redde NIHIL;
    }
    a->servus = res.servus;
    a->portus = tcp_servus_obtinere_portum(res.servus);
    _directorium_parare(via_portus);
    sprintf(textus, "%u\n%ld\n", (insignatus integer)a->portus,
        (longus)getpid());
    si (!filum_scribere_literis(via_portus, textus))
    {
        auscultator_destruere(a);
        redde NIHIL;
    }
    redde a;
}

i32
auscultator_portus (
    constans Auscultator* auscultator)
{
    redde auscultator ? auscultator->portus : ZEPHYRUM;
}

b32
auscultator_rogatum (
    Auscultator* auscultator,
      character* linea,
            i32  capacitas)
{
    Auscultator* a = auscultator;
            s32  n;
            i32  k;

    si (!a || !linea || capacitas < AUSCULTATOR_LINEA_MAXIMA)
    {
        redde FALSUM;
    }
    si (a->pendet)
    {
        /* vocans non respondit: rogatio prior abicitur */
        _abicere(a);
    }
    si (!a->connexio)
    {
        TcpResultus res = tcp_servus_accipere(a->servus, a->fugax);

        si (!res.successus)
        {
            redde FALSUM;
        }
        a->connexio = res.connexio;
        (vacuum)tcp_ponere_non_blocans(a->connexio, VERUM);
    }
    n = tcp_recipere(a->connexio, (i8*)(vacuum*)(a->linea + a->lectum),
        (i32)(AUSCULTATOR_LINEA_MAXIMA - I) - a->lectum);
    si (n == TCP_ITERUM)
    {
        a->tacuit++;
        si (a->tacuit > AUSCULTATOR_PATIENTIA)
        {
            _abicere(a);
        }
        redde FALSUM;
    }
    si (n <= 0)
    {
        _abicere(a);
        redde FALSUM;
    }
    a->lectum += (i32)n;
    a->tacuit = ZEPHYRUM;
    per (k = ZEPHYRUM; k < a->lectum; k++)
    {
        si (a->linea[k] == '\n')
        {
            i32 finis = k;

            si (finis > ZEPHYRUM && a->linea[finis - I] == '\r')
            {
                finis--;
            }
            memcpy(linea, a->linea, (memoriae_index)finis);
            linea[finis]  = '\0';
            a->pendet     = VERUM;
            redde VERUM;
        }
    }
    si (a->lectum >= (i32)(AUSCULTATOR_LINEA_MAXIMA - I))
    {
        /* linea nimis longa */
        _abicere(a);
    }
    redde FALSUM;
}

vacuum
auscultator_respondere (
            Auscultator* auscultator,
     constans character* responsum)
{
    si (!auscultator || !auscultator->pendet)
    {
        redde;
    }
    si (responsum && responsum[ZEPHYRUM])
    {
        /* missio obstruens: responsum breve in alveum socketi it */
        (vacuum)tcp_ponere_non_blocans(auscultator->connexio, FALSUM);
        (vacuum)tcp_mittere_omnia(auscultator->connexio,
            (constans i8*)(constans vacuum*)responsum,
            (i32)strlen(responsum));
    }
    _abicere(auscultator);
}

vacuum
auscultator_destruere (
    Auscultator* auscultator)
{
    Auscultator* a = auscultator;
        Piscina* piscina;

    si (!a)
    {
        redde;
    }
    _abicere(a);
    si (a->servus)
    {
        tcp_servus_claudere(a->servus);
    }
    si (_plagulam_legere(a->via, NIHIL, a->fugax) == a->portus)
    {
        (vacuum)filum_delere(a->via);
    }
    piscina_destruere(a->fugax);
    piscina = a->piscina;
    piscina_destruere(piscina);
}

s32
auscultator_rogare (
    constans character* via_portus,
    constans character* linea,
             character* responsum,
                   i32  capacitas)
{
    TcpOptiones  optiones;
    TcpResultus  res;
        Piscina* piscina;
            i32  portus;
            i32  lectum = ZEPHYRUM;
            s32  exitus = -I;

    si (!via_portus || !linea || !responsum || capacitas < II)
    {
        redde -I;
    }
    piscina = piscina_generare_dynamicum("auscultator rogans",
        (memoriae_index)4096);
    si (!piscina)
    {
        redde -I;
    }
    portus = _plagulam_legere(via_portus, NIHIL, piscina);
    si (portus != ZEPHYRUM)
    {
        optiones             = tcp_optiones_default();
        optiones.timeout_ms  = ROGANTIS_MORA;
        res = tcp_connectere_cum_optionibus(HOSPES_LOCALIS, portus,
            &optiones, piscina);
        si (res.successus)
        {
            si (   tcp_mittere_omnia(res.connexio,
                       (constans i8*)(constans vacuum*)linea,
                       (i32)strlen(linea))
                && tcp_mittere_omnia(res.connexio,
                       (constans i8*)(constans vacuum*)"\n", I))
            {
                per (;;)
                {
                    s32 n;

                    si (lectum >= capacitas - I)
                    {
                        /* responsum capacitatem excedit */
                        frange;
                    }
                    n = tcp_recipere(res.connexio,
                        (i8*)(vacuum*)(responsum + lectum),
                        capacitas - I - lectum);
                    si (n == 0)
                    {
                        exitus = (s32)lectum;
                        frange;
                    }
                    si (n < 0)
                    {
                        /* error aut mora */
                        frange;
                    }
                    lectum += (i32)n;
                }
            }
            tcp_claudere(res.connexio);
        }
    }
    responsum[exitus >= 0 ? lectum : ZEPHYRUM] = '\0';
    piscina_destruere(piscina);
    redde exitus;
}
