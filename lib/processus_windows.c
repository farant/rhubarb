/* processus_windows.c - Implementatio generationis processuum pro
 * Windows
 *
 * Forma: fistulae II anonymae + CreateProcess + ansa quae fistulas
 * INSPICIT (PeekNamedPipe) et legit quod paratum est. Structura ansae
 * eadem ac in processus_posix.c - functiones eodem nomine, eodem
 * ordine - ut duae plagulae iuxta legantur. Quae differunt:
 *
 * LINEA IMPERII. Windows infanti lineam UNAM tradit, non vectorem;
 * infans (CRT) eam ipse in argumenta scindit. Pactum domus "nulla
 * concha, argumenta intacta" ergo CITATIONE servatur: quodque
 * argumentum secundum regulas CRT citatur (_lineam_struere). Plagulae
 * .bat et .cmd RECUSANTUR: cmd.exe lineam aliis regulis legit, et
 * citatio CRT ibi foramen iniectionis notum est.
 *
 * QUAESTIO PROGRAMMATIS. CreateProcess ipse directorium programmatis
 * vocantis et directorium currens ANTE PATH quaerit, et PATH parentis
 * adhibet. Pactum domus (PATH infantis, nihil aliud) hic manu
 * servatur: _programma_invenire viam plenam invenit, et CreateProcess
 * eam ut lpApplicationName accipit - nulla quaestio eius fit.
 *
 * HEREDITAS. Fossae (sockets) in Windows ex more hereditabiles sunt;
 * infans omnes nexus parentis tacite acciperet. Index manuum
 * EXPLICITUS datur (PROC_THREAD_ATTRIBUTE_HANDLE_LIST): fines
 * scribendi duarum fistularum et NUL pro introitu, nihil aliud.
 * (Sub POSIX infans introitum parentis hereditat; hic NUL legit.)
 *
 * GREX PROPRIUS = objectum operis (job) cum KILL_ON_JOB_CLOSE:
 * terminus, memoria, abruptio arborem totam occidunt, et si parens
 * ipse moritur (Ctrl-C quoque) manus operis clauditur et arbor cum eo
 * - ergo custodia signorum POSIX hic non requiritur.
 *
 * SIGNA non sunt: resultus.signum semper ZEPHYRUM. processus_
 * transformare (exec in eodem PID) in Windows non exsistit: FALSUM.
 */

#ifdef _WIN32
#include "systema_windows.h"
#endif

/* inclusiones domus EXTRA bracchium _WIN32: aedilis inclusiones sine
 * _WIN32 legit (lacuna nota) */
#include "processus.h"
#include "memoria_processus.h"
#include "lectiones.h"

#ifdef _WIN32

#include <errno.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

/* magnitudo lectionis unius; sacculus ab hoc incipit et duplicat */
#define PROCESSUS_FRUSTUM 4096

/* Frusta maxima quae pulsus UNUS haurit (vide processus_posix.c) */
#define PROCESSUS_FRUSTA_PER_PULSUM LXIV

/* memoria infantis legitur ad summum semel per hoc intervallum (ms) */
#define PROCESSUS_MEMORIA_INTERVALLUM_MS XX

/* Fistulae anonymae exspectari non possunt (nullum poll); ansa ergo
 * inspicit, et si nihil paratum est manum INFANTIS tot ms ad summum
 * exspectat - exitus infantis eam statim excitat. */
#define PROCESSUS_GRADUS_SOMNI_MS V

/* linea imperii: limes CreateProcess (signa, NUL incluso) */
#define PROCESSUS_LINEA_MAXIMA 32767

/* via programmatis inventi */
#define PROCESSUS_VIA_MAXIMA 1024


/* ========================================================================
 * STATUS
 * ======================================================================== */

nomen structura {
     i8* datum;
    i32  mensura;
    i32  capacitas;
} Sacculus;

structura Processus {
    Piscina* piscina;

    /* manus; NIHIL = clausa (custos contra clausuram duplam) */
    HANDLE h_processus;
    HANDLE h_grex;           /* objectum operis, si grex_proprius */
    HANDLE h_ef;             /* fines LEGENDI */
    HANDLE h_er;
     DWORD pid;

    Sacculus sac_ef;
    Sacculus sac_er;

    i64 initium;
    i32 mora_maxima_ms;
    i32 mora_ms;

    i64 memoria_maxima;
    i64 memoria_visa;
    i64 memoria_lecta_ms;

    b32 ef_apertus;
    b32 er_apertus;
    b32 memoria_fracta;      /* piscina NOSTRA exhausta */
    b32 memoria_excessa;     /* vestigium INFANTIS supra tectum */
    b32 tempus_excessum;
    b32 abruptus;
    b32 relicti;
    b32 occisus;
    b32 messus;
    b32 perfectus;

    DWORD codex;

    /* error ANTE generationem aut IN ea (argumenta prava, programma
     * absens). Manubrium validum manet et statim PARATUS est. Nuntius
     * litterae STATICAE sunt. */
        ProcessusError  error_initialis;
    constans character* nuntius_initialis;
};


/* ========================================================================
 * FUNCTIONES INTERNAE
 * ======================================================================== */

/* HOROLOGIUM VIGILANS: tempus quo machina VIGILAT, somno non crescit
 * (vide processus_posix.c). QueryUnbiasedInterruptTime: C ns. */
interior i64
_tempus_ms (vacuum)
{
    ULONGLONG t = 0;

    si (!QueryUnbiasedInterruptTime(&t))
    {
        redde (i64)ZEPHYRUM;
    }
    redde (i64)(t / (ULONGLONG)10000);
}

#define PROCESSUS_SINE_TERMINO 2147483647

interior s64
_terminum_reliquum (
    Processus* p)
{
    s64 reliquum;

    si (p->mora_maxima_ms == ZEPHYRUM || p->messus)
    {
        redde (s64)PROCESSUS_SINE_TERMINO;
    }
    reliquum = (s64)p->mora_maxima_ms
        - (s64)(_tempus_ms() - p->initium);
    si (reliquum <= (s64)ZEPHYRUM)
    {
        p->tempus_excessum = VERUM;
    }
    redde reliquum;
}

interior vacuum
_memoriam_custodire (
    Processus* p)
{
    MemoriaProcessus m;
                 i64 nunc;

    si (   p->memoria_maxima == (i64)ZEPHYRUM || p->messus
        || p->memoria_excessa || p->h_processus == NIHIL)
    {
        redde;
    }
    nunc = _tempus_ms();
    si (   p->memoria_lecta_ms != (i64)ZEPHYRUM
        && nunc - p->memoria_lecta_ms
           < (i64)PROCESSUS_MEMORIA_INTERVALLUM_MS)
    {
        redde;
    }
    p->memoria_lecta_ms = nunc;
    si (   memoria_processus_legere((s32)p->pid, &m)
        && m.vestigium > p->memoria_maxima)
    {
        p->memoria_visa     = m.vestigium;
        p->memoria_excessa  = VERUM;
    }
}

interior vacuum
_dormire_ms (
    i32 ms)
{
    Sleep((DWORD)ms);
}

interior vacuum
_sacculum_incipere (
    Sacculus* s)
{
    s->datum      = NIHIL;
    s->mensura    = ZEPHYRUM;
    s->capacitas  = ZEPHYRUM;
}

interior b32
_sacculum_addere (
       Sacculus* s,
    constans i8* fons,
            i32  numerus,
        Piscina* piscina)
{
    si (numerus <= ZEPHYRUM)
    {
        redde VERUM;
    }
    si (s->mensura + numerus > s->capacitas)
    {
        i32 nova_capacitas = (s->capacitas > ZEPHYRUM)
            ? s->capacitas : (i32)PROCESSUS_FRUSTUM;
        i8* nova_datum;

        dum (nova_capacitas < s->mensura + numerus)
        {
            nova_capacitas *= II;
        }
        nova_datum = (i8*)piscina_allocare(piscina,
            (memoriae_index)nova_capacitas);
        si (nova_datum == NIHIL)
        {
            redde FALSUM;
        }
        si (s->mensura > ZEPHYRUM)
        {
            memcpy(nova_datum, s->datum, (memoriae_index)s->mensura);
        }
        s->datum      = nova_datum;
        s->capacitas  = nova_capacitas;
    }
    memcpy(s->datum + s->mensura, fons, (memoriae_index)numerus);
    s->mensura += numerus;
    redde VERUM;
}

interior chorda
_sacculum_finire (
    constans Sacculus* s)
{
    chorda c;

    c.datum    = s->datum;
    c.mensura  = s->mensura;
    redde c;
}

interior vacuum
_manum_claudere (
    HANDLE* h)
{
    si (*h != NIHIL)
    {
        CloseHandle(*h);
        *h = NIHIL;
    }
}

interior ProcessusResultus
_resultus_vacuus (vacuum)
{
    ProcessusResultus r;

    r.successus                 = FALSUM;
    r.codex_exitus              = ZEPHYRUM;
    r.signum                    = ZEPHYRUM;
    r.effusio.datum             = NIHIL;
    r.effusio.mensura           = ZEPHYRUM;
    r.erratum.datum             = NIHIL;
    r.erratum.mensura           = ZEPHYRUM;
    r.mora_ms                   = ZEPHYRUM;
    r.error                     = PROCESSUS_OK;
    r.error_descriptio.datum    = NIHIL;
    r.error_descriptio.mensura  = ZEPHYRUM;
    r.relicti                   = FALSUM;
    redde r;
}

/* occisio: opus totum si grex proprius, aliter infans solus */
interior vacuum
_occidere (
    Processus* p)
{
    si (p->h_grex != NIHIL)
    {
        (vacuum)TerminateJobObject(p->h_grex, I);
    }
    alioquin si (p->h_processus != NIHIL)
    {
        (vacuum)TerminateProcess(p->h_processus, I);
    }
}

interior ProcessusResultus
_error_reddere (
        ProcessusError  error,
    constans character* nuntius,
               Piscina* piscina)
{
    ProcessusResultus r = _resultus_vacuus();

    r.error = error;
    si (nuntius != NIHIL && piscina != NIHIL)
    {
        r.error_descriptio = chorda_ex_literis(nuntius, piscina);
    }
    redde r;
}

/* fistulam unam haurire donec exhauriatur aut terminus frustorum
 * attingatur. PeekNamedPipe numquam obstat: dicit quot octeti parati
 * sint, et DEFICIT cum scriptores omnes clauserunt et fistula vacua
 * est (= EOF). Redde: VERUM si aliquid actum est (datum aut finis). */
interior b32
_fistulam_haurire (
    Processus* p,
       HANDLE  h,
          b32* apertus,
     Sacculus* sac)
{
    i32 frusta  = ZEPHYRUM;
    b32 actum   = FALSUM;

    dum (*apertus && frusta < (i32)PROCESSUS_FRUSTA_PER_PULSUM)
    {
           i8 frustum[PROCESSUS_FRUSTUM];
        DWORD parata  = 0;
        DWORD lecta   = 0;

        si (!PeekNamedPipe(h, NIHIL, 0, NIHIL, &parata, NIHIL))
        {
            *apertus = FALSUM;   /* EOF (aut error verus) */
            redde VERUM;
        }
        si (parata == 0)
        {
            redde actum;         /* exhausta in praesenti - normale */
        }
        si (parata > (DWORD)PROCESSUS_FRUSTUM)
        {
            parata = (DWORD)PROCESSUS_FRUSTUM;
        }
        si (!ReadFile(h, frustum, parata, &lecta, NIHIL) || lecta == 0)
        {
            *apertus = FALSUM;
            redde VERUM;
        }
        si (!_sacculum_addere(sac, frustum, (i32)lecta, p->piscina))
        {
            p->memoria_fracta  = VERUM;
            *apertus           = FALSUM;
            redde VERUM;
        }
        frusta++;
        actum = VERUM;
    }
    redde actum;
}

/* ambas fistulas semel haurire */
interior b32
_fistulas_haurire (
    Processus* p)
{
    b32 actum = FALSUM;

    si (p->ef_apertus)
    {
        si (_fistulam_haurire(p, p->h_ef, &p->ef_apertus, &p->sac_ef))
        {
            actum = VERUM;
        }
    }
    si (p->er_apertus)
    {
        si (_fistulam_haurire(p, p->h_er, &p->er_apertus, &p->sac_er))
        {
            actum = VERUM;
        }
    }
    si (p->memoria_fracta)
    {
        p->ef_apertus = FALSUM;
        p->er_apertus = FALSUM;
    }
    redde actum;
}

/* GRADUS UNUS ansae - corpus quod AMBAE semitae communicant.
 *
 * mora_gradus_ms = ZEPHYRUM : inspicit et redit (pulsus faciei).
 * mora_gradus_ms > ZEPHYRUM : ad summum tot ms exspectat donec
 *                             aliquid paratum sit.
 *
 * Exspectatio: manus INFANTIS gradibus parvis (fistulae ipsae
 * exspectari nequeunt). Infans abiens exspectationem statim solvit;
 * tum haustus ultimus fit et vocator eum metit. */
interior vacuum
_ansam_pulsare (
    Processus* p,
          i32  mora_gradus_ms)
{
    i64 finis;
    i64 gradus    = (i64)mora_gradus_ms;
    s64 reliquum;

    si (!p->ef_apertus && !p->er_apertus)
    {
        redde;
    }

    /* TERMINUS TOTALIS semper primo (vide processus_posix.c) */
    reliquum = _terminum_reliquum(p);
    si (p->tempus_excessum)
    {
        redde;
    }
    _memoriam_custodire(p);
    si (p->memoria_excessa)
    {
        redde;
    }
    si (reliquum < (s64)gradus)
    {
        gradus = (i64)reliquum;
    }
    finis = _tempus_ms() + gradus;

    dum (VERUM)
    {
          i64 nunc;
        DWORD somnus;

        si (_fistulas_haurire(p) || gradus == (i64)ZEPHYRUM)
        {
            redde;
        }
        si (!p->ef_apertus && !p->er_apertus)
        {
            redde;
        }
        nunc = _tempus_ms();
        si (nunc >= finis)
        {
            redde;
        }
        somnus = (finis - nunc < (i64)PROCESSUS_GRADUS_SOMNI_MS)
            ? (DWORD)(finis - nunc) : (DWORD)PROCESSUS_GRADUS_SOMNI_MS;
        si (   p->h_processus == NIHIL
            || WaitForSingleObject(p->h_processus, somnus)
               != WAIT_TIMEOUT)
        {
            /* infans abiit: quod in sinu fistulae restat */
            (vacuum)_fistulas_haurire(p);
            redde;
        }
    }
}

/* infantem metere. obstans=FALSUM non exspectat.
 * Redde: VERUM si messus (aut nihil metendum). */
interior b32
_reficere (
    Processus* p,
          b32  obstans)
{
    DWORD r;

    si (p->messus)
    {
        redde VERUM;
    }
    si (p->h_processus == NIHIL)
    {
        p->messus = VERUM;
        redde VERUM;
    }
    r = WaitForSingleObject(p->h_processus,
        obstans ? INFINITE : (DWORD)0);
    si (r == WAIT_TIMEOUT)
    {
        redde FALSUM;   /* adhuc currit */
    }
    p->codex = 0;
    si (r == WAIT_OBJECT_0)
    {
        (vacuum)GetExitCodeProcess(p->h_processus, &p->codex);
    }
    p->messus = VERUM;
    redde VERUM;
}

/* RELICTI: manetne in opere processus ALIUS quam infans noster?
 * Index processuum operis legitur et pid infantis praeteritur (infans
 * modo mortuus in indice breviter manere potest). Index maior quam
 * alveus = relicti certe. */
#define PROCESSUS_INDEX_OPERIS LXIV

interior b32
_grex_relictos_habet (
    Processus* p)
{
    unio {
        JOBOBJECT_BASIC_PROCESS_ID_LIST index;
                              ULONG_PTR spatium[PROCESSUS_INDEX_OPERIS
                                  + IV];
    } u;
    DWORD k;

    memset(&u, ZEPHYRUM, magnitudo(u));
    si (!QueryInformationJobObject(p->h_grex,
            JobObjectBasicProcessIdList, &u, (DWORD)magnitudo(u),
            NIHIL))
    {
        redde (GetLastError() == ERROR_MORE_DATA) ? VERUM : FALSUM;
    }
    per (k = 0; k < u.index.NumberOfProcessIdsInList; k++)
    {
        si (u.index.ProcessIdList[k] != (ULONG_PTR)p->pid)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* processum ad finem ducere. obstans=FALSUM redit FALSUM si nondum
 * paratus est. Ordo et rationes: vide _perficere in processus_posix.c
 * - gradus iidem, commentarii ibi. */
interior b32
_perficere (
    Processus* p,
          b32  obstans)
{
    si (p->perfectus)
    {
        redde VERUM;
    }
    /* INFANS MESSUS = PERFECTUM, ETIAM FISTULIS APERTIS (nepos eas
     * tenere potest): messis non obstans primo */
    si (   !p->messus && p->h_processus != NIHIL
        && !p->tempus_excessum && !p->memoria_fracta && !p->abruptus
        && !p->memoria_excessa)
    {
        si (_reficere(p, FALSUM))
        {
            i32 h;

            per (h = ZEPHYRUM;
                h < (i32)VIII && (p->ef_apertus || p->er_apertus);
                h++)
            {
                _ansam_pulsare(p, ZEPHYRUM);
            }
        }
    }

    /* CONDICIO TERMINALIS iam nota => NOLI haurire */
    si (   !p->messus && (p->ef_apertus || p->er_apertus)
        && !p->tempus_excessum && !p->memoria_fracta && !p->abruptus
        && !p->memoria_excessa)
    {
        si (!obstans)
        {
            redde FALSUM;
        }
        /* GRADUS TERMINATI: post quemque infantem inspicimus */
        dum (   (p->ef_apertus || p->er_apertus)
             && !p->tempus_excessum && !p->memoria_fracta
             && !p->memoria_excessa)
        {
            _ansam_pulsare(p, (i32)C);
            si (_reficere(p, FALSUM))
            {
                i32 h;

                per (h = ZEPHYRUM;
                    h < (i32)VIII
                        && (p->ef_apertus || p->er_apertus);
                    h++)
                {
                    _ansam_pulsare(p, ZEPHYRUM);
                }
                frange;
            }
        }
    }
    /* TERMINUS SINE FISTULIS: infans qui fistulas clausit sed vivit */
    (vacuum)_terminum_reliquum(p);
    _memoriam_custodire(p);

    si (   (   p->tempus_excessum || p->memoria_fracta || p->abruptus
            || p->memoria_excessa)
        && !p->occisus && !p->messus)
    {
        _occidere(p);
        p->occisus = VERUM;
    }
    /* fistulas claudere ANTE messem: infans in scriptione haerens
     * aliter exspectationem in aeternum teneret */
    _manum_claudere(&p->h_ef);
    _manum_claudere(&p->h_er);
    p->ef_apertus = FALSUM;
    p->er_apertus = FALSUM;

    /* messis obstans termino subiecta */
    si (   obstans && !p->messus && !p->occisus
        && (   p->mora_maxima_ms > ZEPHYRUM
            || p->memoria_maxima > (i64)ZEPHYRUM))
    {
        dum (!_reficere(p, FALSUM))
        {
            s64 reliquum = _terminum_reliquum(p);

            _memoriam_custodire(p);
            si (p->tempus_excessum || p->memoria_excessa)
            {
                _occidere(p);
                p->occisus = VERUM;
                frange;
            }
            _dormire_ms((reliquum < (s64)X)
                ? (i32)reliquum : (i32)X);
        }
    }

    si (!_reficere(p, obstans))
    {
        redde FALSUM;
    }
    /* RELICTI: opus post messem infantis non vacuum = nepotes qui eum
     * supervixerunt - occiduntur. Manus operis clausa reliquos quoque
     * occidit (KILL_ON_JOB_CLOSE). */
    si (p->h_grex != NIHIL)
    {
        si (_grex_relictos_habet(p))
        {
            (vacuum)TerminateJobObject(p->h_grex, I);
            p->relicti = VERUM;
        }
        _manum_claudere(&p->h_grex);
    }
    _manum_claudere(&p->h_processus);
    p->mora_ms    = (i32)(_tempus_ms() - p->initium);
    p->perfectus  = VERUM;
    redde VERUM;
}

interior ProcessusResultus
_resultus_aedificare (
    Processus* p)
{
    ProcessusResultus r = _resultus_vacuus();

    si (p->error_initialis != PROCESSUS_OK)
    {
        r.error = p->error_initialis;
        si (p->nuntius_initialis != NIHIL)
        {
            r.error_descriptio = chorda_ex_literis(
                p->nuntius_initialis, p->piscina);
        }
        redde r;
    }

    r.effusio = _sacculum_finire(&p->sac_ef);
    r.erratum = _sacculum_finire(&p->sac_er);
    r.mora_ms = p->mora_ms;
    r.relicti = p->relicti;

    si (p->memoria_fracta)
    {
        r.error = PROCESSUS_ERROR_IO;
        r.error_descriptio = chorda_ex_literis("piscina exhausta",
            p->piscina);
        redde r;
    }
    si (p->memoria_excessa)
    {
        character nuntius[CXXVIII];

        sprintf(nuntius, "memoria maxima excessa (vestigium %ld MiB >"
            " %ld MiB) - processus occisus",
            (longus)(p->memoria_visa / ((i64)MXXIV * (i64)MXXIV)),
            (longus)(p->memoria_maxima / ((i64)MXXIV * (i64)MXXIV)));
        r.error             = PROCESSUS_ERROR_MEMORIA;
        r.error_descriptio  = chorda_ex_literis(nuntius, p->piscina);
        redde r;
    }
    si (p->abruptus)
    {
        r.error = PROCESSUS_ERROR_TEMPUS;
        r.error_descriptio = chorda_ex_literis(
            "abruptus a vocatore - processus occisus", p->piscina);
        redde r;
    }
    si (p->tempus_excessum)
    {
        r.error = PROCESSUS_ERROR_TEMPUS;
        r.error_descriptio = chorda_ex_literis(
            "mora maxima excessa - processus occisus", p->piscina);
        redde r;
    }

    /* signa in Windows non sunt: codex exitus solus */
    r.successus     = VERUM;
    r.codex_exitus  = (i32)p->codex;
    redde r;
}

interior Processus*
_manubrium_novum (
    Piscina* piscina)
{
    Processus* p = (Processus*)piscina_allocare(piscina,
        magnitudo(Processus));

    si (p == NIHIL)
    {
        redde NIHIL;
    }
    memset(p, 0, magnitudo(Processus));
    p->piscina = piscina;
    _sacculum_incipere(&p->sac_ef);
    _sacculum_incipere(&p->sac_er);
    p->error_initialis = PROCESSUS_OK;
    redde p;
}

interior Processus*
_manubrium_fractum (
               Piscina* piscina,
        ProcessusError  error,
    constans character* nuntius)
{
    Processus* p = _manubrium_novum(piscina);

    si (p == NIHIL)
    {
        redde NIHIL;
    }
    p->error_initialis    = error;
    p->nuntius_initialis  = nuntius;
    p->perfectus          = VERUM;
    p->messus             = VERUM;
    redde p;
}


/* ==================================================
 * LINEA IMPERII - citatio secundum regulas CRT
 *
 * Infans (CRT Microsoft) lineam sic scindit: spatium et tabula
 * argumenta separant nisi inter virgulas duplices; obliquae inversae
 * LITTERALES sunt nisi virgulam duplicem praecedunt - tum 2n obliquae
 * + virgula = n obliquae et virgula quae citationem mutat; 2n+1
 * obliquae + virgula = n obliquae et virgula LITTERALIS.
 *
 * Ergo: argumentum sine spatio, tabula, linea nova, virgula et non
 * vacuum NUDUM transit; aliter inter virgulas ponitur, obliquae ante
 * virgulam (et ante virgulam claudentem) duplicantur, virgula ipsa
 * obliqua praecedente scribitur.
 *
 * argumenta[0] aliter legitur (obliquae semper litterales, virgula
 * solum claudit): semper inter virgulas, et virgula IN eo recusatur
 * (repraesentari nequit).
 * ================================================== */

interior b32
_signum_addere (
         character* linea,
    memoriae_index* n,
         character  signum)
{
    si (*n + I >= (memoriae_index)PROCESSUS_LINEA_MAXIMA)
    {
        redde FALSUM;
    }
    linea[(*n)++] = signum;
    redde VERUM;
}

interior b32
_signa_addere (
         character* linea,
    memoriae_index* n,
         character  signum,
    memoriae_index  quot)
{
    memoriae_index k;

    per (k = ZEPHYRUM; k < quot; k++)
    {
        si (!_signum_addere(linea, n, signum))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

interior b32
_argumentum_citare (
              character* linea,
         memoriae_index* n,
    constans character*  s)
{
    si (*s != '\0' && strpbrk(s, " \t\n\v\"") == NIHIL)
    {
        dum (*s != '\0')
        {
            si (!_signum_addere(linea, n, *s++))
            {
                redde FALSUM;
            }
        }
        redde VERUM;
    }
    si (!_signum_addere(linea, n, '"'))
    {
        redde FALSUM;
    }
    dum (VERUM)
    {
        memoriae_index obliquae = ZEPHYRUM;

        dum (*s == '\\')
        {
            obliquae++;
            s++;
        }
        si (*s == '\0')
        {
            /* ante virgulam claudentem: duplica */
            si (!_signa_addere(linea, n, '\\', obliquae * II))
            {
                redde FALSUM;
            }
            frange;
        }
        si (*s == '"')
        {
            si (   !_signa_addere(linea, n, '\\', obliquae * II + I)
                || !_signum_addere(linea, n, '"'))
            {
                redde FALSUM;
            }
        }
        alioquin
        {
            si (   !_signa_addere(linea, n, '\\', obliquae)
                || !_signum_addere(linea, n, *s))
            {
                redde FALSUM;
            }
        }
        s++;
    }
    redde _signum_addere(linea, n, '"');
}

/* lineam totam in piscina struere; NIHIL si nimis longa, piscina
 * exhausta, aut argumenta[0] virgulam duplicem continet */
interior character*
_lineam_struere (
    constans character* constans* argumenta,
                         Piscina* piscina)
{
         character* linea;
    memoriae_index  n = ZEPHYRUM;
               i32  k;

    si (strchr(argumenta[0], '"') != NIHIL)
    {
        redde NIHIL;
    }
    linea = (character*)piscina_allocare(piscina,
        (memoriae_index)PROCESSUS_LINEA_MAXIMA);
    si (linea == NIHIL)
    {
        redde NIHIL;
    }
    si (!_signum_addere(linea, &n, '"'))
    {
        redde NIHIL;
    }
    {
        constans character* s = argumenta[0];

        dum (*s != '\0')
        {
            si (!_signum_addere(linea, &n, *s++))
            {
                redde NIHIL;
            }
        }
    }
    si (!_signum_addere(linea, &n, '"'))
    {
        redde NIHIL;
    }
    per (k = I; argumenta[k] != NIHIL; k++)
    {
        si (   !_signum_addere(linea, &n, ' ')
            || !_argumentum_citare(linea, &n, argumenta[k]))
        {
            redde NIHIL;
        }
    }
    linea[n] = '\0';
    redde linea;
}


/* ==================================================
 * QUAESTIO PROGRAMMATIS - PATH infantis, nihil aliud
 * ================================================== */

interior b32
_plagula_est (
    constans character* via)
{
    DWORD a = GetFileAttributesA(via);

    redde (   a != INVALID_FILE_ATTRIBUTES
           && !(a & FILE_ATTRIBUTE_DIRECTORY)) ? VERUM : FALSUM;
}

/* candidatum 'directorium/titulus' probare: ut datum, deinde cum
 * ".exe" (CreateProcess cum via plena extensionem non addit).
 * directorium NIHIL = titulus solus. Via inventa in alveo. */
interior b32
_candidatum_probare (
    constans character* directorium,
    constans character* titulus,
             character* alveus)
{
    memoriae_index md = (directorium != NIHIL) ? strlen(directorium)
        : (memoriae_index)ZEPHYRUM;
    memoriae_index mt = strlen(titulus);

    si (md + mt + (memoriae_index)VI >= (memoriae_index)
        PROCESSUS_VIA_MAXIMA)
    {
        redde FALSUM;
    }
    alveus[0] = '\0';
    si (md > ZEPHYRUM)
    {
        memcpy(alveus, directorium, md);
        si (directorium[md - I] != '/' && directorium[md - I] != '\\')
        {
            alveus[md++] = '/';
        }
    }
    memcpy(alveus + md, titulus, mt + I);
    si (_plagula_est(alveus))
    {
        redde VERUM;
    }
    memcpy(alveus + md + mt, ".exe", V);
    redde _plagula_est(alveus);
}

/* valor PATH in ambitu dato (nomen sine respectu magnitudinis
 * litterarum, ut Windows); NIHIL si abest */
interior constans character*
_semitam_ambitus (
    constans character* constans* ambitus)
{
    i32 k;

    per (k = ZEPHYRUM; ambitus[k] != NIHIL; k++)
    {
        si (_strnicmp(ambitus[k], "PATH=", V) == ZEPHYRUM)
        {
            redde ambitus[k] + V;
        }
    }
    redde NIHIL;
}

/* viam programmatis invenire. Nomen cum separatore (aut littera agri)
 * ut datum sumitur - relativum contra directorium INFANTIS, ut sub
 * POSIX ubi chdir exec praecedit. Nomen nudum per PATH quaeritur:
 * ambitus dati si datus, aliter parentis; PATH absens = directorium
 * systematis (ut semita ordinaria execvp). */
interior b32
_programma_invenire (
           constans character* titulus,
    constans ProcessusOptiones* optiones,
                    character* alveus)
{
    constans character* semita;
             character  systema[MAX_PATH + I];
                   b32  absoluta;

    absoluta = (   titulus[0] == '/' || titulus[0] == '\\'
                || (titulus[0] != '\0' && titulus[I] == ':'))
        ? VERUM : FALSUM;
    si (absoluta || strpbrk(titulus, "/\\") != NIHIL)
    {
        redde _candidatum_probare(
            (!absoluta && optiones != NIHIL) ? optiones->directorium
                : NIHIL,
            titulus, alveus);
    }

    semita = (optiones != NIHIL && optiones->ambitus != NIHIL)
        ? _semitam_ambitus(optiones->ambitus) : getenv("PATH");
    si (semita == NIHIL)
    {
        UINT m = GetSystemDirectoryA(systema, MAX_PATH);

        si (m == 0 || m >= MAX_PATH)
        {
            redde FALSUM;
        }
        semita = systema;
    }
    dum (*semita != '\0')
    {
        constans character* finis = strchr(semita, ';');
             memoriae_index m = (finis != NIHIL)
                 ? (memoriae_index)(finis - semita) : strlen(semita);
                  character directorium[PROCESSUS_VIA_MAXIMA];

        si (m > ZEPHYRUM && m < (memoriae_index)PROCESSUS_VIA_MAXIMA)
        {
            memcpy(directorium, semita, m);
            directorium[m] = '\0';
            si (_candidatum_probare(directorium, titulus, alveus))
            {
                redde VERUM;
            }
        }
        semita += m;
        si (*semita == ';')
        {
            semita++;
        }
    }
    redde FALSUM;
}

/* estne plagula mandatorum (.bat, .cmd)? */
interior b32
_mandatorum_est (
    constans character* via)
{
    memoriae_index m = strlen(via);

    si (m < IV)
    {
        redde FALSUM;
    }
    redde (   _stricmp(via + m - IV, ".bat") == ZEPHYRUM
           || _stricmp(via + m - IV, ".cmd") == ZEPHYRUM)
        ? VERUM : FALSUM;
}

/* ambitum exactum ut truncum Windows ("N=V\0...\0") in piscina */
interior character*
_ambitum_struere (
    constans character* constans* ambitus,
                         Piscina* piscina)
{
    memoriae_index  summa = II;
    memoriae_index  n     = ZEPHYRUM;
         character* truncus;
               i32  k;

    per (k = ZEPHYRUM; ambitus[k] != NIHIL; k++)
    {
        summa += strlen(ambitus[k]) + I;
    }
    truncus = (character*)piscina_allocare(piscina, summa);
    si (truncus == NIHIL)
    {
        redde NIHIL;
    }
    per (k = ZEPHYRUM; ambitus[k] != NIHIL; k++)
    {
        memoriae_index m = strlen(ambitus[k]) + I;

        memcpy(truncus + n, ambitus[k], m);
        n += m;
    }
    truncus[n]      = '\0';
    truncus[n + I]  = '\0';
    redde truncus;
}

/* nuntius defectus generationis: verba errno ubi sensus idem est (ut
 * vocantes et probationes nuntium POSIX videant) */
interior constans character*
_nuntius_generationis (
    DWORD error)
{
    commutatio (error)
    {
        casus ERROR_FILE_NOT_FOUND:
        casus ERROR_PATH_NOT_FOUND:
        casus ERROR_INVALID_NAME:
        casus ERROR_DIRECTORY:
            redde strerror(ENOENT);
        casus ERROR_ACCESS_DENIED:
            redde strerror(EACCES);
        casus ERROR_BAD_EXE_FORMAT:
            redde strerror(ENOEXEC);
        ordinarius:
            redde "CreateProcess defecit";
    }
}


/* ========================================================================
 * FUNCTIONES PUBLICAE
 * ======================================================================== */

constans character*
processus_error_nomen (
    ProcessusError error)
{
    commutatio (error)
    {
        casus PROCESSUS_OK:                redde "nullus";
        casus PROCESSUS_ERROR_ARGUMENTA:   redde "argumenta invalida";
        casus PROCESSUS_ERROR_GENERARE:    redde "generatio fallita";
        casus PROCESSUS_ERROR_EXEC:        redde "binarium non exsecutabile";
        casus PROCESSUS_ERROR_TEMPUS:      redde "mora excessa";
        casus PROCESSUS_ERROR_IO:          redde "defectus I/O";
        casus PROCESSUS_ERROR_MEMORIA:     redde "memoria excessa";
        ordinarius:                        redde "ignotus";
    }
}

/* incipere cum optionibus (NIHIL = hereditas): semita UNA pro
 * processus_incipere et processus_exsequi_cum */
interior Processus*
_incipere_cum (
    constans character* constans* argumenta,
      constans ProcessusOptiones* optiones,
                              i32 mora_maxima_ms,
                         Piscina* piscina)
{
                         Processus* p;
                         character  programma[PROCESSUS_VIA_MAXIMA];
                         character* linea;
                         character* truncus  = NIHIL;
               SECURITY_ATTRIBUTES  securitas;
                   STARTUPINFOEXA   forma;
               PROCESS_INFORMATION  notitia;
      LPPROC_THREAD_ATTRIBUTE_LIST  index    = NIHIL;
                            SIZE_T  mensura_indicis = 0;
                            HANDLE  lege_ef    = NIHIL;
                            HANDLE  scribe_ef  = NIHIL;
                            HANDLE  lege_er    = NIHIL;
                            HANDLE  scribe_er  = NIHIL;
                            HANDLE  introitus  = INVALID_HANDLE_VALUE;
                            HANDLE  hereditatae[III];
                             DWORD  vexilla;
                             DWORD  error;
                               b32  grex;
                               b32  generatus;

    si (piscina == NIHIL)
    {
        redde NIHIL;
    }
    si (argumenta == NIHIL || argumenta[0] == NIHIL)
    {
        redde _manubrium_fractum(piscina, PROCESSUS_ERROR_ARGUMENTA,
            "vector argumentorum vacuus");
    }
    p = _manubrium_novum(piscina);
    si (p == NIHIL)
    {
        redde NIHIL;
    }
    p->mora_maxima_ms = mora_maxima_ms;
    p->memoria_maxima = (optiones != NIHIL) ? optiones->memoria_maxima
        : (i64)ZEPHYRUM;
    grex = (optiones != NIHIL && optiones->grex_proprius)
        ? VERUM : FALSUM;

    /* EXSECUTIO in libro (P): ante generationem, ut sub POSIX */
    lectiones_notare(LECTIO_EXSECUTIO, argumenta[0]);

    /* directorium infantis absens: nihil currit (POSIX: chdir
     * fallit) */
    si (optiones != NIHIL && optiones->directorium != NIHIL)
    {
        DWORD a = GetFileAttributesA(optiones->directorium);

        si (   a == INVALID_FILE_ATTRIBUTES
            || !(a & FILE_ATTRIBUTE_DIRECTORY))
        {
            redde _manubrium_fractum(piscina, PROCESSUS_ERROR_EXEC,
                strerror(ENOENT));
        }
    }
    si (!_programma_invenire(argumenta[0], optiones, programma))
    {
        redde _manubrium_fractum(piscina, PROCESSUS_ERROR_EXEC,
            strerror(ENOENT));
    }
    si (_mandatorum_est(programma))
    {
        redde _manubrium_fractum(piscina, PROCESSUS_ERROR_EXEC,
            "plagulae .bat et .cmd non exsequuntur (cmd.exe lineam"
            " aliter legit)");
    }
    linea = _lineam_struere(argumenta, piscina);
    si (linea == NIHIL)
    {
        redde _manubrium_fractum(piscina, PROCESSUS_ERROR_ARGUMENTA,
            "linea imperii strui non potuit (nimis longa, aut"
            " virgula duplex in nomine programmatis)");
    }
    si (optiones != NIHIL && optiones->ambitus != NIHIL)
    {
        truncus = _ambitum_struere(optiones->ambitus, piscina);
        si (truncus == NIHIL)
        {
            redde _manubrium_fractum(piscina, PROCESSUS_ERROR_GENERARE,
                "ambitus strui non potuit");
        }
    }

    /* fistulae: fines scribendi hereditabiles, legendi non */
    securitas.nLength               = (DWORD)magnitudo(securitas);
    securitas.lpSecurityDescriptor  = NIHIL;
    securitas.bInheritHandle        = TRUE;
    si (!CreatePipe(&lege_ef, &scribe_ef, &securitas, 0))
    {
        redde _manubrium_fractum(piscina, PROCESSUS_ERROR_GENERARE,
            "fistula effusionis fracta");
    }
    si (!CreatePipe(&lege_er, &scribe_er, &securitas, 0))
    {
        CloseHandle(lege_ef);
        CloseHandle(scribe_ef);
        redde _manubrium_fractum(piscina, PROCESSUS_ERROR_GENERARE,
            "fistula errati fracta");
    }
    (vacuum)SetHandleInformation(lege_ef, HANDLE_FLAG_INHERIT, 0);
    (vacuum)SetHandleInformation(lege_er, HANDLE_FLAG_INHERIT, 0);
    introitus = CreateFileA("NUL", GENERIC_READ,
        FILE_SHARE_READ | FILE_SHARE_WRITE, &securitas, OPEN_EXISTING,
        0, NIHIL);

    /* index manuum hereditatarum EXPLICITUS: hae tres, nihil aliud */
    hereditatae[0]   = introitus;
    hereditatae[I]   = scribe_ef;
    hereditatae[II]  = scribe_er;
    generatus        = FALSUM;
    error            = ERROR_NOT_ENOUGH_MEMORY;
    memset(&notitia, ZEPHYRUM, magnitudo(notitia));
    (vacuum)InitializeProcThreadAttributeList(NIHIL, I, 0,
        &mensura_indicis);
    si (introitus != INVALID_HANDLE_VALUE && mensura_indicis > 0)
    {
        index = (LPPROC_THREAD_ATTRIBUTE_LIST)piscina_allocare(piscina,
            (memoriae_index)mensura_indicis);
    }
    si (   index != NIHIL
        && InitializeProcThreadAttributeList(index, I, 0,
               &mensura_indicis))
    {
        si (UpdateProcThreadAttribute(index, 0,
                PROC_THREAD_ATTRIBUTE_HANDLE_LIST, hereditatae,
                magnitudo(hereditatae), NIHIL, NIHIL))
        {
            memset(&forma, ZEPHYRUM, magnitudo(forma));
            forma.StartupInfo.cb          = (DWORD)magnitudo(forma);
            forma.StartupInfo.dwFlags     = STARTF_USESTDHANDLES;
            forma.StartupInfo.hStdInput   = introitus;
            forma.StartupInfo.hStdOutput  = scribe_ef;
            forma.StartupInfo.hStdError   = scribe_er;
            forma.lpAttributeList         = index;

            /* grex: infans SUSPENSUS nascitur, operi additur, deinde
             * solvitur - ne nepotem extra opus generet */
            vexilla = EXTENDED_STARTUPINFO_PRESENT
                | (grex ? CREATE_SUSPENDED : (DWORD)0);
            p->initium = _tempus_ms();
            generatus = CreateProcessA(programma, linea, NIHIL, NIHIL,
                TRUE, vexilla, truncus,
                (optiones != NIHIL) ? optiones->directorium : NIHIL,
                &forma.StartupInfo, &notitia) ? VERUM : FALSUM;
            si (!generatus)
            {
                error = GetLastError();
            }
        }
        DeleteProcThreadAttributeList(index);
    }
    CloseHandle(scribe_ef);
    CloseHandle(scribe_er);
    si (introitus != INVALID_HANDLE_VALUE)
    {
        CloseHandle(introitus);
    }
    si (!generatus)
    {
        CloseHandle(lege_ef);
        CloseHandle(lege_er);
        redde _manubrium_fractum(piscina,
            (error == ERROR_NOT_ENOUGH_MEMORY)
                ? PROCESSUS_ERROR_GENERARE : PROCESSUS_ERROR_EXEC,
            _nuntius_generationis(error));
    }

    si (grex)
    {
        JOBOBJECT_EXTENDED_LIMIT_INFORMATION limites;
                                        b32  positus = FALSUM;

        p->h_grex = CreateJobObjectA(NIHIL, NIHIL);
        si (p->h_grex != NIHIL)
        {
            memset(&limites, ZEPHYRUM, magnitudo(limites));
            limites.BasicLimitInformation.LimitFlags
                = JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE;
            positus = (   SetInformationJobObject(p->h_grex,
                              JobObjectExtendedLimitInformation,
                              &limites, (DWORD)magnitudo(limites))
                       && AssignProcessToJobObject(p->h_grex,
                              notitia.hProcess)) ? VERUM : FALSUM;
        }
        si (!positus)
        {
            (vacuum)TerminateProcess(notitia.hProcess, I);
            CloseHandle(notitia.hThread);
            CloseHandle(notitia.hProcess);
            _manum_claudere(&p->h_grex);
            CloseHandle(lege_ef);
            CloseHandle(lege_er);
            redde _manubrium_fractum(piscina, PROCESSUS_ERROR_GENERARE,
                "grex proprius (opus) poni non potuit");
        }
        (vacuum)ResumeThread(notitia.hThread);
    }
    CloseHandle(notitia.hThread);
    p->h_processus  = notitia.hProcess;
    p->pid          = notitia.dwProcessId;
    p->h_ef         = lege_ef;
    p->h_er         = lege_er;
    p->ef_apertus   = VERUM;
    p->er_apertus   = VERUM;
    redde p;
}

Processus*
processus_incipere (
    constans character* constans* argumenta,
    i32 mora_maxima_ms,
    Piscina* piscina)
{
    redde _incipere_cum(argumenta, NIHIL, mora_maxima_ms, piscina);
}

ProcessusStatus
processus_pulsare (
    Processus* processus)
{
    si (processus == NIHIL || processus->perfectus)
    {
        redde PROCESSUS_PARATUS;
    }
    _ansam_pulsare(processus, ZEPHYRUM);
    si (_perficere(processus, FALSUM))
    {
        redde PROCESSUS_PARATUS;
    }
    redde PROCESSUS_CURRIT;
}

chorda
processus_effusio_hactenus (
    constans Processus* processus)
{
    chorda vacua;

    si (processus == NIHIL)
    {
        vacua.datum    = NIHIL;
        vacua.mensura  = 0;
        redde vacua;
    }
    redde _sacculum_finire(&processus->sac_ef);
}

chorda
processus_erratum_hactenus (
    constans Processus* processus)
{
    chorda vacua;

    si (processus == NIHIL)
    {
        vacua.datum    = NIHIL;
        vacua.mensura  = 0;
        redde vacua;
    }
    redde _sacculum_finire(&processus->sac_er);
}

ProcessusResultus
processus_metere (
    Processus* processus)
{
    si (processus == NIHIL)
    {
        ProcessusResultus r = _resultus_vacuus();

        r.error = PROCESSUS_ERROR_ARGUMENTA;
        redde r;
    }
    si (processus->error_initialis == PROCESSUS_OK)
    {
        (vacuum)_perficere(processus, VERUM);
    }
    redde _resultus_aedificare(processus);
}

vacuum
processus_abrumpere (
    Processus* processus)
{
    si (processus == NIHIL || processus->perfectus)
    {
        redde;
    }
    processus->abruptus = VERUM;
    (vacuum)_perficere(processus, VERUM);
}

ProcessusResultus
processus_exsequi (
    constans character* constans* argumenta,
    i32 mora_maxima_ms,
    Piscina* piscina)
{
    Processus* p;

    si (piscina == NIHIL)
    {
        redde _error_reddere(PROCESSUS_ERROR_ARGUMENTA,
            "piscina requiritur", NIHIL);
    }
    p = processus_incipere(argumenta, mora_maxima_ms, piscina);
    si (p == NIHIL)
    {
        redde _error_reddere(PROCESSUS_ERROR_GENERARE,
            "manubrium allocari non potuit", piscina);
    }
    redde processus_metere(p);
}

ProcessusResultus
processus_exsequi_cum (
    constans character* constans* argumenta,
      constans ProcessusOptiones* optiones,
                              i32 mora_maxima_ms,
                         Piscina* piscina)
{
    Processus* p;

    si (piscina == NIHIL)
    {
        redde _error_reddere(PROCESSUS_ERROR_ARGUMENTA,
            "piscina requiritur", NIHIL);
    }
    p = _incipere_cum(argumenta, optiones, mora_maxima_ms, piscina);
    si (p == NIHIL)
    {
        redde _error_reddere(PROCESSUS_ERROR_GENERARE,
            "manubrium allocari non potuit", piscina);
    }
    redde processus_metere(p);
}

/* Windows processum in loco substituere nequit (nullum exec): semper
 * FALSUM, et vocator pergit - defectus ex pacto non fatalis. */
b32
processus_transformare (
    constans character* constans* argumenta)
{
    (vacuum)argumenta;
    redde FALSUM;
}

/* aetas 'ps' ([[dd-]hh:]mm:ss): PURA, ex processus_posix.c textu
 * immutato (Windows 'ps' non habet, sed functio publica est) */

/* numerus cifrarum ab *i (saltem una); FALSUM si nulla cifra */
interior b32
_digitos_legere (
    chorda  c,
       i32* i,
       s64* valor)
{
    i32 initium = *i;

    *valor = (s64)ZEPHYRUM;
    dum (*i < c.mensura && c.datum[*i] >= '0' && c.datum[*i] <= '9')
    {
        *valor = *valor * (s64)X + (s64)(c.datum[*i] - '0');
        (*i)++;
    }
    redde (*i > initium) ? VERUM : FALSUM;
}

b32
processus_aetatem_legere (
    chorda  textus,
       s64* secundae_out)
{
    s64 partes[III];
    s64 dies;
    s64 summa;
    i32 n;
    i32 i;
    i32 k;

    si (secundae_out == NIHIL || textus.datum == NIHIL)
    {
        redde FALSUM;
    }
    i     = ZEPHYRUM;
    dies  = (s64)ZEPHYRUM;
    si (!_digitos_legere(textus, &i, &partes[ZEPHYRUM]))
    {
        redde FALSUM;
    }
    si (i < textus.mensura && textus.datum[i] == '-')
    {
        /* dd- : horae tunc necessariae (ps: dd-hh:mm:ss) */
        dies = partes[ZEPHYRUM];
        i++;
        si (!_digitos_legere(textus, &i, &partes[ZEPHYRUM]))
        {
            redde FALSUM;
        }
    }
    n = I;
    dum (i < textus.mensura && textus.datum[i] == ':')
    {
        si (n >= III)
        {
            redde FALSUM;
        }
        i++;
        si (!_digitos_legere(textus, &i, &partes[n]))
        {
            redde FALSUM;
        }
        n++;
    }
    si (i != textus.mensura || n < II || (dies > ZEPHYRUM && n != III))
    {
        redde FALSUM;
    }
    summa = (s64)ZEPHYRUM;
    per (k = ZEPHYRUM; k < n; k++)
    {
        summa = summa * (s64)LX + partes[k];
    }
    *secundae_out = dies * ((s64)LXXXVI * (s64)M + (s64)CD) + summa;
    redde VERUM;
}

/* VIVUS: per manum processus (nullum 'ps'). Processus cuius manus
 * aperiri nequit (abest, aut systematis protectus) FALSUM reddit.
 * Initium: tempus creationis (C ns ab anno MDCI) in ms ab epocha. */
b32
processus_vivus (
         s32  pid,
         s64* initium_ms_out,
     Piscina* piscina)
{
      HANDLE h;
       DWORD codex = 0;
    FILETIME creatio;
    FILETIME exitus;
    FILETIME nucleus;
    FILETIME usor;

    si (initium_ms_out != NIHIL)
    {
        *initium_ms_out = (s64)ZEPHYRUM;
    }
    si (pid <= ZEPHYRUM || piscina == NIHIL)
    {
        redde FALSUM;
    }
    h = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE,
        (DWORD)pid);
    si (h == NIHIL)
    {
        redde FALSUM;
    }
    si (!GetExitCodeProcess(h, &codex) || codex != STILL_ACTIVE)
    {
        CloseHandle(h);
        redde FALSUM;
    }
    si (   initium_ms_out != NIHIL
        && GetProcessTimes(h, &creatio, &exitus, &nucleus, &usor))
    {
        ULONGLONG t = ((ULONGLONG)creatio.dwHighDateTime << XXXII)
            | (ULONGLONG)creatio.dwLowDateTime;
        /* MDCI -> MCMLXX: 11644473600 s */
        ULONGLONG epocha = (ULONGLONG)116444736
            * (ULONGLONG)1000000000;

        si (t > epocha)
        {
            *initium_ms_out = (s64)((t - epocha) / (ULONGLONG)10000);
        }
    }
    CloseHandle(h);
    redde VERUM;
}

#else

/* extra Windows plagula vacua (C89 unitatem vacuam vetat) */
nomen integer processus_windows_vacuum;

#endif /* _WIN32 */
