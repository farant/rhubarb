/* probatio_processus.c - Probationes bibliothecae processuum.
 *
 * OFFLINE integre: infans est PROGRAMMA HOC IPSUM, cum "--infans
 * <modus>" denuo vocatum (vide _infans). Nulla concha: /bin/sh in
 * Windows non est, et bibliotheca ipsa concham non pollicetur - concha
 * solum via commoda erat infantem male se gerentem parandi. Sic
 * probatio una in omni systemate eadem asserit.
 *
 * Probat inter alia duas res quas system() praestare NON potest et
 * propter quas haec bibliotheca exsistit:
 *   - stdout et stderr SEPARATIM captos
 *   - argumenta cum spatiis/virgulis/lineis novis INTACTA (nulla
 *     concha ea interpretatur)
 */

#include "postulata_posix.h"
#ifdef _WIN32
#include "../lib/systema_windows.h"   /* ANTE latina */
#include <fcntl.h>
#endif
#include "latina.h"
#include "piscina.h"
#include "chorda.h"
#include "credo.h"
#include "processus.h"
#include "fossa.h"
#include "filum.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#ifndef _WIN32
#include <signal.h>
#include <sys/types.h>
#include <fcntl.h>
#include <unistd.h>
#endif

#define VIA_MAXIMA 4096

/* via absoluta programmatis huius (separatores "/"), directorium eius
 * et nomen nudum - ex quibus vector infantis fit */
hic_manens constans character* _via_propria           = "";
hic_manens constans character* _directorium_proprium  = "";
hic_manens constans character* _nomen_proprium        = "";

interior vacuum
_viam_propriam_parare (
    constans character* argumentum)
{
    /* alvei hic manent; sectiones eos per indices constantes solum
     * LEGUNT (semel implentur, ante suitam) */
    hic_manens character  _via_alveus[VIA_MAXIMA];
    hic_manens character  _directorium_alveus[VIA_MAXIMA];
               character* p;
               character* ultima = NIHIL;

#ifdef _WIN32
    (vacuum)argumentum;
    si (GetModuleFileNameA(NIHIL, _via_alveus,
        (DWORD)(VIA_MAXIMA - I)) == ZEPHYRUM)
    {
        _via_alveus[0] = '\0';
    }
#else
    si (realpath(argumentum, _via_alveus) == NIHIL)
    {
        _via_alveus[0] = '\0';
    }
#endif
    per (p = _via_alveus; *p != '\0'; p++)
    {
        si (*p == '\\')
        {
            *p = '/';
        }
        si (*p == '/')
        {
            ultima = p;
        }
    }
    strcpy(_directorium_alveus, _via_alveus);
    si (ultima != NIHIL)
    {
        _directorium_alveus[ultima - _via_alveus]  = '\0';
        _nomen_proprium                            = ultima + I;
    }
    _via_propria           = _via_alveus;
    _directorium_proprium  = _directorium_alveus;
}

/* vector infantis: programma hoc cum modo et argumentis duobus ad
 * summum (NIHIL = finis). Tabula VI elementa capiat. */
interior vacuum
_infantem_parare (
    constans character** argumenta,
    constans character*  modus,
    constans character*  primum,
    constans character*  secundum)
{
    argumenta[0]    = _via_propria;
    argumenta[I]    = "--infans";
    argumenta[II]   = modus;
    argumenta[III]  = primum;
    argumenta[IV]   = (primum != NIHIL) ? secundum : NIHIL;
    argumenta[V]    = NIHIL;
}

interior vacuum
_dormire (
    s32 ms)
{
    (vacuum)fossa_exspectare(NIHIL, ZEPHYRUM, ms);
}

/* vivitne processus 'pid'? (POSIX: larva nondum messa adhuc vivit) */
interior b32
_vivit (
    s32 pid)
{
#ifdef _WIN32
    HANDLE h = OpenProcess(SYNCHRONIZE, FALSE, (DWORD)pid);
       b32 vivus;

    si (h == NIHIL)
    {
        redde FALSUM;
    }
    vivus = (WaitForSingleObject(h, 0) == WAIT_TIMEOUT)
        ? VERUM : FALSUM;
    CloseHandle(h);
    redde vivus;
#else
    redde (kill((pid_t)pid, 0) == ZEPHYRUM) ? VERUM : FALSUM;
#endif
}

interior vacuum
_necare (
    s32 pid)
{
#ifdef _WIN32
    HANDLE h = OpenProcess(PROCESS_TERMINATE, FALSE, (DWORD)pid);

    si (h != NIHIL)
    {
        (vacuum)TerminateProcess(h, I);
        CloseHandle(h);
    }
#else
    (vacuum)kill((pid_t)pid, SIGKILL);
#endif
}

/* usque ad II s exspectare donec 'pid' abierit */
interior vacuum
_mortem_exspectare (
    s32 pid)
{
    i32 k;

    per (k = ZEPHYRUM; k < CC && _vivit(pid); k++)
    {
        _dormire(X);
    }
}


/* ==============================================================
 * INFANS - modi quos probatio de se ipsa vocat
 * ============================================================== */

/* nepotem generare qui 'ms' dormit. tacitus: effusionem et
 * erratum claudit; aliter fistulas avi TENET (ssh ControlPersist).
 * Redde pid, ZEPHYRUM si generatio fallit. */
interior s32
_nepotem_generare (
    constans character* ms,
                   b32  tacitus)
{
#ifdef _WIN32
    intptr_t h = _spawnl(_P_NOWAIT, _via_propria, "infans",
        "--infans", tacitus ? "claude" : "dormi", ms, NIHIL);

    si (h == (intptr_t)-I)
    {
        redde ZEPHYRUM;
    }
    redde (s32)GetProcessId((HANDLE)h);
#else
    pid_t pid = fork();

    si (pid == (pid_t)ZEPHYRUM)
    {
        si (tacitus)
        {
            fclose(stdout);
            fclose(stderr);
        }
        _dormire((s32)atoi(ms));
        _exit(ZEPHYRUM);
    }
    redde (pid > (pid_t)ZEPHYRUM) ? (s32)pid : ZEPHYRUM;
#endif
}

interior s32
_infans (
       integer   argc,
     character** argv)
{
    constans character* modus   = argv[II];
    constans character* primum  = (argc > III) ? argv[III] : "0";
               integer  k;

#ifdef _WIN32
    /* modus textus "\n" in "\r\n" verteret */
    (vacuum)_setmode(_fileno(stdout), _O_BINARY);
    (vacuum)_setmode(_fileno(stderr), _O_BINARY);
#endif

    /* dic: argumenta spatiis iuncta + linea nova (ut echo) */
    si (strcmp(modus, "dic") == ZEPHYRUM)
    {
        per (k = III; k < argc; k++)
        {
            printf("%s%s", (k > III) ? " " : "", argv[k]);
        }
        printf("\n");
        redde ZEPHYRUM;
    }
    /* argumenta: quodque inter uncos, linea propria */
    si (strcmp(modus, "argumenta") == ZEPHYRUM)
    {
        per (k = III; k < argc; k++)
        {
            printf("[%s]\n", argv[k]);
        }
        redde ZEPHYRUM;
    }
    si (strcmp(modus, "exi") == ZEPHYRUM)
    {
        redde (s32)atoi(primum);
    }
    /* ambo: linea in effusionem, linea in erratum, codex datus */
    si (strcmp(modus, "ambo") == ZEPHYRUM)
    {
        printf("ad-effusionem\n");
        fflush(stdout);
        fprintf(stderr, "ad-erratum\n");
        redde (s32)atoi(primum);
    }
    si (strcmp(modus, "dormi") == ZEPHYRUM)
    {
        _dormire((s32)atoi(primum));
        redde ZEPHYRUM;
    }
    /* flumen: MMM lineae (plus quam sinus fistulae) */
    si (strcmp(modus, "flumen") == ZEPHYRUM)
    {
        per (k = ZEPHYRUM; k < 3000; k++)
        {
            printf("linea-longa-ad-sacculum-implendum\n");
        }
        redde ZEPHYRUM;
    }
    /* claude: fistulas claudit sed vivere pergit */
    si (strcmp(modus, "claude") == ZEPHYRUM)
    {
        fclose(stdout);
        fclose(stderr);
        _dormire((s32)atoi(primum));
        redde ZEPHYRUM;
    }
    /* nepos: salutat, nepotem fistulas tenentem relinquit, abit */
    si (strcmp(modus, "nepos") == ZEPHYRUM)
    {
        printf("salve\n");
        fflush(stdout);
        (vacuum)_nepotem_generare(primum, FALSUM);
        redde ZEPHYRUM;
    }
    /* nepos_tacitus: nepotem tacitum relinquit, pid eius nuntiat */
    si (strcmp(modus, "nepos_tacitus") == ZEPHYRUM)
    {
        printf("%d\n", (integer)_nepotem_generare(primum, VERUM));
        redde ZEPHYRUM;
    }
    /* ubi: directorium currens, separatores "/" */
    si (strcmp(modus, "ubi") == ZEPHYRUM)
    {
        character  via[VIA_MAXIMA];
        character* p;

#ifdef _WIN32
        si (_getcwd(via, VIA_MAXIMA) == NIHIL)
#else
        si (getcwd(via, VIA_MAXIMA) == NIHIL)
#endif
        {
            redde I;
        }
        per (p = via; *p != '\0'; p++)
        {
            si (*p == '\\')
            {
                *p = '/';
            }
        }
        printf("%s\n", via);
        redde ZEPHYRUM;
    }
    /* ambitus: pro quoque nomine dato "N=V" aut "N abest". Non index
     * totus: systema infanti variabiles suas addere potest (macOS). */
    si (strcmp(modus, "ambitus") == ZEPHYRUM)
    {
        per (k = III; k < argc; k++)
        {
            constans character* valor = getenv(argv[k]);

            si (valor != NIHIL)
            {
                printf("%s=%s\n", argv[k], valor);
            }
            alioquin
            {
                printf("%s abest\n", argv[k]);
            }
        }
        redde ZEPHYRUM;
    }
    si (strcmp(modus, "pid") == ZEPHYRUM)
    {
#ifdef _WIN32
        printf("%d\n", (integer)_getpid());
#else
        printf("%d\n", (integer)getpid());
#endif
        redde ZEPHYRUM;
    }
    /* memoria: tot MiB allocat ET tangit, deinde tot ms dormit */
    si (strcmp(modus, "memoria") == ZEPHYRUM)
    {
        memoriae_index n = (memoriae_index)atoi(primum)
            * (memoriae_index)MXXIV * (memoriae_index)MXXIV;
           volatile i8* m = (volatile i8*)malloc(n);
        memoriae_index  i;
                   i32  summa = ZEPHYRUM;

        si (m == NIHIL)
        {
            redde I;
        }
        per (i = ZEPHYRUM; i < n; i += (memoriae_index)MXXIV)
        {
            m[i] = (i8)I;
        }
        _dormire((argc > IV) ? (s32)atoi(argv[IV]) : ZEPHYRUM);
        per (i = ZEPHYRUM; i < n; i += (memoriae_index)MXXIV)
        {
            summa += (i32)m[i];
        }
        redde (summa > ZEPHYRUM) ? ZEPHYRUM : I;
    }
    fprintf(stderr, "infans: modus ignotus '%s'\n", modus);
    redde II;
}

/* chordam ut litterae NUL-terminatas in piscina (pro strstr/strcmp) */
interior constans character*
_litterae_ex (
    Piscina* piscina,
     chorda  c)
{
    character* l = (character*)piscina_allocare(piscina,
        (memoriae_index)(c.mensura + I));

    si (l == NIHIL)
    {
        redde "";
    }
    si (c.mensura > ZEPHYRUM)
    {
        memcpy(l, c.datum, (memoriae_index)c.mensura);
    }
    l[c.mensura] = '\0';
    redde l;
}

/* I. exsecutio simplex: effusio capta, codex zerus */
interior vacuum
_sectio_prima (
    CredoContextus* c)
{
    Piscina* piscina;

    piscina = c->piscina;
    {
        constans character* argumenta[VI];
         ProcessusResultus  r;

        _infantem_parare(argumenta, "dic", "salve", NIHIL);
        r              = processus_exsequi(argumenta, 5000, piscina);

        CREDO_VERUM (r.successus);
        CREDO_AEQUALIS_I32 (r.codex_exitus, ZEPHYRUM);
        CREDO_VERUM (r.error == PROCESSUS_OK);
        CREDO_VERUM (strcmp(_litterae_ex(piscina, r.effusio),
            "salve\n") == ZEPHYRUM);
        CREDO_AEQUALIS_I32 (r.erratum.mensura, ZEPHYRUM);
    }
}

/* II. codex exitus non-zerus = SUCCESSUS (processus cucurrit
 * et respondit; successus significat generationem, non
 * felicitatem imperii) */
interior vacuum
_sectio_secunda (
    CredoContextus* c)
{
    Piscina* piscina;

    piscina = c->piscina;
    {
        constans character* argumenta[VI];
         ProcessusResultus  r;

        _infantem_parare(argumenta, "exi", "5", NIHIL);
        r               = processus_exsequi(argumenta, 5000, piscina);

        CREDO_VERUM (r.successus);
        CREDO_AEQUALIS_I32 (r.codex_exitus, V);
        CREDO_VERUM (r.error == PROCESSUS_OK);
    }
}

/* III. stdout et stderr SEPARATIM (quod system() nequit) */
interior vacuum
_sectio_tertia (
    CredoContextus* c)
{
    Piscina* piscina;

    piscina = c->piscina;
    {
        constans character* argumenta[VI];
         ProcessusResultus  r;
        constans character* ef;
        constans character* er;

        _infantem_parare(argumenta, "ambo", "0", NIHIL);
        r               = processus_exsequi(argumenta, 5000, piscina);

        CREDO_VERUM (r.successus);
        ef = _litterae_ex(piscina, r.effusio);
        er = _litterae_ex(piscina, r.erratum);
        CREDO_VERUM (strstr(ef, "ad-effusionem") != NIHIL);
        CREDO_VERUM (strstr(ef, "ad-erratum") == NIHIL);
        CREDO_VERUM (strstr(er, "ad-erratum") != NIHIL);
        CREDO_VERUM (strstr(er, "ad-effusionem") == NIHIL);
    }
}

/* IV. NULLA CONCHA: argumentum cum spatiis, virgulis, linea
 * nova INTACTUM transit. Hoc est ratio propter quam vector
 * adhibetur - sub /bin/sh haec omnia frangerentur aut
 * imperium alienum pararent. */
interior vacuum
_sectio_quarta (
    CredoContextus* c)
{
    Piscina* piscina;

    piscina = c->piscina;
    {
        constans character* argumenta[VI];
         ProcessusResultus  r;
        constans character* ef;

        _infantem_parare(argumenta, "dic", NIHIL, NIHIL);
        argumenta[III] = "spatium 'virgula' \"duplex\" ; rm -rf /\n"
            "linea nova";
        argumenta[IV]  = NIHIL;
        r              = processus_exsequi(argumenta, 5000, piscina);

        CREDO_VERUM (r.successus);
        ef = _litterae_ex(piscina, r.effusio);
        CREDO_VERUM (strstr(ef, "'virgula'") != NIHIL);
        CREDO_VERUM (strstr(ef, "\"duplex\"") != NIHIL);
        CREDO_VERUM (strstr(ef, "; rm -rf /") != NIHIL);
        CREDO_VERUM (strstr(ef, "linea nova") != NIHIL);
    }
}

/* V. terminus temporis: processus occisus, error nominatus */
interior vacuum
_sectio_quinta (
    CredoContextus* c)
{
    Piscina* piscina;

    piscina = c->piscina;
    {
        constans character* argumenta[VI];
         ProcessusResultus  r;

        _infantem_parare(argumenta, "dormi", "10000", NIHIL);
        r               = processus_exsequi(argumenta, 300, piscina);

        CREDO_FALSUM (r.successus);
        CREDO_VERUM (r.error == PROCESSUS_ERROR_TEMPUS);
        /* occisus intra tempus rationabile, non post X secunda */
        CREDO_VERUM (r.mora_ms < 3000);
    }
}

/* VI. binarium absens: EXEC distinctum a codice 127.
 * MOMENTI PRO VILLA: ssh ipse 127 reddit cum imperium REMOTUM
 * deest - si eos confunderemus, "ssh non installatum" et
 * "systemctl in capsa remota abest" idem viderentur. */
interior vacuum
_sectio_sexta (
    CredoContextus* c)
{
    Piscina* piscina;

    piscina = c->piscina;
    {
        constans character* argumenta[III];
         ProcessusResultus  r;

        argumenta[0]  = "/bin/nullum-tale-binarium-est";
        argumenta[I]  = NIHIL;
        r             = processus_exsequi(argumenta, 5000, piscina);

        CREDO_FALSUM (r.successus);
        CREDO_VERUM (r.error == PROCESSUS_ERROR_EXEC);

        /* contra: processus VERUS qui 127 reddit */
        {
            constans character* arg2[VI];
             ProcessusResultus  r2;

            _infantem_parare(arg2, "exi", "127", NIHIL);
            r2         = processus_exsequi(arg2, 5000, piscina);

            CREDO_VERUM (r2.successus);
            CREDO_AEQUALIS_I32 (r2.codex_exitus, CXXVII);
            CREDO_VERUM (r2.error == PROCESSUS_OK);
        }
    }
}

/* VII. effusio maior quam frustum unum (sacculus crescens) */
interior vacuum
_sectio_septima (
    CredoContextus* c)
{
    Piscina* piscina;

    piscina = c->piscina;
    {
        constans character* argumenta[VI];
         ProcessusResultus  r;

        _infantem_parare(argumenta, "flumen", NIHIL, NIHIL);
        r               = processus_exsequi(argumenta, 10000, piscina);

        CREDO_VERUM (r.successus);
        CREDO_AEQUALIS_I32 (r.codex_exitus, ZEPHYRUM);
        /* 3000 x XXXI octeti > IV KiB frustum multiplex */
        CREDO_VERUM (r.effusio.mensura > 90000);
    }
}

/* VIII. argumenta invalida recusantur clare */
interior vacuum
_sectio_octava (
    CredoContextus* c)
{
    Piscina* piscina;

    piscina = c->piscina;
    {
        constans character* argumenta[II];
         ProcessusResultus  r;

        argumenta[0]  = NIHIL;
        r             = processus_exsequi(argumenta, 5000, piscina);
        CREDO_FALSUM (r.successus);
        CREDO_VERUM (r.error == PROCESSUS_ERROR_ARGUMENTA);

        r = processus_exsequi(NIHIL, 5000, piscina);
        CREDO_FALSUM (r.successus);
        CREDO_VERUM (r.error == PROCESSUS_ERROR_ARGUMENTA);
    }
}


/* ==============================================================
 * IX-XVI. SEMITA INCREMENTALIS
 *
 * Ratio exsistendi: domus filis CARET, ergo facies vitreae
 * filum UNUM habet. processus_exsequi cum mora V secundorum
 * fenestram per V secunda congelaret. Probationes sequentes id
 * quod maxime importat figunt: PULSUM NON OBSTARE.
 * ============================================================== */

/* IX. AEQUIVALENTIA: semita incrementalis idem quod obstans.
 * Haec probatio adfirmationem 'duae semitae, ansa una' custodit
 * - si ansae dissidere inciperent, hic primum clamaret. */
interior vacuum
_sectio_nona (
    CredoContextus* c)
{
    Piscina* piscina;

    piscina = c->piscina;
    {
        constans character* argumenta[VI];
         ProcessusResultus  obstans;
         ProcessusResultus  incrementalis;
                 Processus* p;

        _infantem_parare(argumenta, "ambo", "3", NIHIL);

        obstans = processus_exsequi(argumenta, 5000, piscina);

        p = processus_incipere(argumenta, 5000, piscina);
        CREDO_NON_NIHIL (p);
        dum (processus_pulsare(p) == PROCESSUS_CURRIT)
        {
            /* nihil - pulsamus donec paratus */
        }
        incrementalis = processus_metere(p);

        CREDO_VERUM (obstans.successus);
        CREDO_VERUM (incrementalis.successus);
        CREDO_AEQUALIS_I32 (incrementalis.codex_exitus,
            obstans.codex_exitus);
        CREDO_AEQUALIS_I32 (incrementalis.codex_exitus, III);
        CREDO_VERUM (strcmp(_litterae_ex(piscina,
            incrementalis.effusio),
            _litterae_ex(piscina, obstans.effusio)) == ZEPHYRUM);
        CREDO_VERUM (strcmp(_litterae_ex(piscina,
            incrementalis.erratum),
            _litterae_ex(piscina, obstans.erratum)) == ZEPHYRUM);
    }
}

/* X. PULSUS NON OBSTAT - probatio quae totam rem portat.
 *
 * Infans per ~CCC ms dormit et NIHIL effundit. Si pulsus
 * obstaret, ansa SEMEL curreret. Numerus pulsuum ergo mensura
 * DIRECTA est: milia = non obstat, unum = obstat.
 *
 * Nullum horologium hic adhibetur consulto - numerus pulsuum
 * per se probat, et adsertiones temporis in machinis oneratis
 * fluctuant. */
interior vacuum
_sectio_decima (
    CredoContextus* c)
{
    Piscina* piscina;

    piscina = c->piscina;
    {
        constans character* argumenta[VI];
                 Processus* p;
         ProcessusResultus  r;
                       i32  pulsus = ZEPHYRUM;

        _infantem_parare(argumenta, "dormi", "300", NIHIL);

        p = processus_incipere(argumenta, 10000, piscina);
        CREDO_NON_NIHIL (p);
        dum (processus_pulsare(p) == PROCESSUS_CURRIT)
        {
            pulsus++;
            si (pulsus > 5000000)
            {
                frange;   /* custos contra ansam aeternam */
            }
        }
        r = processus_metere(p);

        CREDO_VERUM (r.successus);
        CREDO_AEQUALIS_I32 (r.codex_exitus, ZEPHYRUM);
        /* si pulsus obstaret, hic I esset */
        CREDO_VERUM (pulsus > 1000);
        /* et infans vere per ~CCC ms cucurrit */
        CREDO_VERUM (r.mora_ms > 100);
    }
}

/* XI. terminus custoditur in modo PULSANTE quoque - vocator
 * tardus processum aeternum parere non debet */
interior vacuum
_sectio_decima_prima (
    CredoContextus* c)
{
    Piscina* piscina;

    piscina = c->piscina;
    {
        constans character* argumenta[VI];
                 Processus* p;
         ProcessusResultus  r;
                       i32  pulsus = ZEPHYRUM;

        _infantem_parare(argumenta, "dormi", "10000", NIHIL);

        p = processus_incipere(argumenta, 300, piscina);
        CREDO_NON_NIHIL (p);
        dum (processus_pulsare(p) == PROCESSUS_CURRIT)
        {
            pulsus++;
            si (pulsus > 5000000)
            {
                frange;
            }
        }
        r = processus_metere(p);

        CREDO_FALSUM (r.successus);
        CREDO_VERUM (r.error == PROCESSUS_ERROR_TEMPUS);
        CREDO_VERUM (r.mora_ms < 3000);
    }
}

/* XII. abrumpere: pyxis 'siste' faciei */
interior vacuum
_sectio_decima_secunda (
    CredoContextus* c)
{
    Piscina* piscina;

    piscina = c->piscina;
    {
        constans character* argumenta[VI];
                 Processus* p;
         ProcessusResultus  r;
                       i32  i;

        _infantem_parare(argumenta, "dormi", "10000", NIHIL);

        p = processus_incipere(argumenta, 30000, piscina);
        CREDO_NON_NIHIL (p);
        per (i = ZEPHYRUM; i < X; i++)
        {
            (vacuum)processus_pulsare(p);
        }
        processus_abrumpere(p);
        r = processus_metere(p);

        CREDO_FALSUM (r.successus);
        CREDO_VERUM (r.error == PROCESSUS_ERROR_TEMPUS);
        /* mora X secundorum NON exspectata est */
        CREDO_VERUM (r.mora_ms < 3000);
        /* iam perfectus: pulsus posterior PARATUS statim */
        CREDO_VERUM (processus_pulsare(p) == PROCESSUS_PARATUS);
    }
}

/* XIII. manubrium FRACTUM: error ante generationem manubrium
 * VALIDUM reddit quod statim paratus est - vocator semitam
 * UNAM tractat, non duas */
interior vacuum
_sectio_decima_tertia (
    CredoContextus* c)
{
    Piscina* piscina;

    piscina = c->piscina;
    {
        constans character* argumenta[II];
                 Processus* p;
         ProcessusResultus  r;

        argumenta[0] = NIHIL;

        p = processus_incipere(argumenta, 5000, piscina);
        CREDO_NON_NIHIL (p);
        CREDO_VERUM (processus_pulsare(p) == PROCESSUS_PARATUS);
        r = processus_metere(p);
        CREDO_FALSUM (r.successus);
        CREDO_VERUM (r.error == PROCESSUS_ERROR_ARGUMENTA);

        /* piscina NIHIL est unicus casus qui NIHIL reddit */
        CREDO_NIHIL (processus_incipere(argumenta, 5000, NIHIL));
    }
}

/* XIV. metere sine pulsando (commoditas) + idempotentia */
interior vacuum
_sectio_decima_quarta (
    CredoContextus* c)
{
    Piscina* piscina;

    piscina = c->piscina;
    {
        constans character* argumenta[VI];
                 Processus* p;
         ProcessusResultus  prima;
         ProcessusResultus  secunda;

        _infantem_parare(argumenta, "dic", "salve", NIHIL);

        p = processus_incipere(argumenta, 5000, piscina);
        CREDO_NON_NIHIL (p);
        /* nullus pulsus - metere obstat et perficit */
        prima = processus_metere(p);
        CREDO_VERUM (prima.successus);
        CREDO_VERUM (strcmp(_litterae_ex(piscina, prima.effusio),
            "salve\n") == ZEPHYRUM);

        /* idempotens: idem resultum, nulla messis dupla */
        secunda = processus_metere(p);
        CREDO_VERUM (secunda.successus);
        CREDO_AEQUALIS_I32 (secunda.codex_exitus, prima.codex_exitus);
        CREDO_VERUM (strcmp(_litterae_ex(piscina, secunda.effusio),
            "salve\n") == ZEPHYRUM);
    }
}

/* XV. effusio MAGNA per pulsus - sacculus per multos pulsus
 * crescit, nihil amittitur */
interior vacuum
_sectio_decima_quinta (
    CredoContextus* c)
{
    Piscina* piscina;

    piscina = c->piscina;
    {
        constans character* argumenta[VI];
                 Processus* p;
         ProcessusResultus  r;
                       i32  pulsus = ZEPHYRUM;

        _infantem_parare(argumenta, "flumen", NIHIL, NIHIL);

        p = processus_incipere(argumenta, 10000, piscina);
        CREDO_NON_NIHIL (p);
        dum (processus_pulsare(p) == PROCESSUS_CURRIT)
        {
            pulsus++;
            si (pulsus > 5000000)
            {
                frange;
            }
        }
        r = processus_metere(p);

        CREDO_VERUM (r.successus);
        CREDO_AEQUALIS_I32 (r.codex_exitus, ZEPHYRUM);
        CREDO_VERUM (r.effusio.mensura > 90000);
    }
}

/* XVI. exec fallitum per semitam incrementalem - distinctio
 * EXEC/CXXVII quam villa postulat per hanc semitam quoque
 * servatur */
interior vacuum
_sectio_decima_sexta (
    CredoContextus* c)
{
    Piscina* piscina;

    piscina = c->piscina;
    {
        constans character* argumenta[III];
                 Processus* p;
         ProcessusResultus  r;

        argumenta[0] = "/bin/nullum-tale-binarium-est";
        argumenta[I] = NIHIL;

        p = processus_incipere(argumenta, 5000, piscina);
        CREDO_NON_NIHIL (p);
        dum (processus_pulsare(p) == PROCESSUS_CURRIT)
        {
            /* nihil */
        }
        r = processus_metere(p);
        CREDO_FALSUM (r.successus);
        CREDO_VERUM (r.error == PROCESSUS_ERROR_EXEC);
    }
}


/* XVII. NEPOS FISTULAM TENENS - infans abit, nepos vivit.
 *
 * CASUS VERUS QUI HOC REVELAVIT: ssh cum 'ControlPersist'
 * magistrum in tergo relinquit qui stdout/stderr NOSTRA
 * hereditat. Imperium nostrum finitur, infans abit, sed EOF
 * numquam venit quia magister finem scribendi TENET. Villa
 * contra servum verum in aeternum pendebat dum stipes (qui
 * magistrum non habet) feliciter transibat.
 *
 * Hic idem forma minima: 'echo; sleep 30 &' - concha effusionem
 * scribit, nepotem generat qui fistulam hereditat, et statim
 * abit. Ante emendationem haec probatio XXX secunda penderet.
 * ============================================================ */

interior vacuum
_sectio_decima_septima (
    CredoContextus* c)
{
    Piscina* piscina;

    piscina = c->piscina;
    {
        constans character* argumenta[VI];
         ProcessusResultus  r;

        _infantem_parare(argumenta, "nepos", "8000", NIHIL);
        r               = processus_exsequi(argumenta, 10000, piscina);

        CREDO_VERUM (r.successus);
        CREDO_AEQUALIS_I32 (r.codex_exitus, ZEPHYRUM);
        /* effusio ANTE exitum scripta capitur - messis reliquias
         * haurit, non solum EOF exspectat */
        CREDO_VERUM (strstr(_litterae_ex(piscina, r.effusio),
            "salve") != NIHIL);
        /* ET NON EXSPECTAVIMUS nepotem: XXX secunda vs < III */
        CREDO_VERUM (r.mora_ms < 3000);
        CREDO_VERUM (r.error == PROCESSUS_OK);
    }
}

/* XVIII. idem per semitam INCREMENTALEM */
interior vacuum
_sectio_decima_octava (
    CredoContextus* c)
{
    Piscina* piscina;

    piscina = c->piscina;
    {
        constans character* argumenta[VI];
                 Processus* p;
         ProcessusResultus  r;
                       i32  pulsus = ZEPHYRUM;

        _infantem_parare(argumenta, "nepos", "8000", NIHIL);

        p = processus_incipere(argumenta, 10000, piscina);
        CREDO_NON_NIHIL (p);
        dum (processus_pulsare(p) == PROCESSUS_CURRIT)
        {
            pulsus++;
            si (pulsus > 5000000)
            {
                frange;
            }
        }
        r = processus_metere(p);
        CREDO_VERUM (r.successus);
        CREDO_VERUM (strstr(_litterae_ex(piscina, r.effusio),
            "salve") != NIHIL);
        CREDO_VERUM (r.mora_ms < 3000);
    }
}

/* XIX. transformare: SOLUM semitae defectus hic probantur -
 * exsecutio felix hunc ipsum processum substitueret (semita
 * felix in probatio_officina_renovatio integre agitur) */
interior vacuum
_sectio_decima_nona (
    CredoContextus* c)
{
    (vacuum)c;
    {
        constans character* argumenta[II];

        argumenta[0] = "/bin/nullum-tale-binarium-est";
        argumenta[I] = NIHIL;
        CREDO_FALSUM (processus_transformare(argumenta));

        argumenta[0] = NIHIL;
        CREDO_FALSUM (processus_transformare(argumenta));
        CREDO_FALSUM (processus_transformare(NIHIL));
    }
}


/* XX. TERMINUS SINE FISTULIS - infans fistulas claudit sed
 * vivere pergit. Imago speculi XVII: illic fistulae apertae
 * infante mortuo, hic fistulae CLAUSAE infante VIVO.
 *
 * MENSURATUM 2026-07-30 ante emendationem: 'exec >&- 2>&-;
 * sleep 3' sub termino 500 ms moram TOTAM (3009 ms) vixit et
 * SUCCESSUS rediit - custodia termini in _ansam_pulsare habitat
 * quae fistulis clausis ante eam redit, et waitpid obstans
 * finalis terminum nullum habebat.
 * ============================================================ */

interior vacuum
_sectio_vicesima (
    CredoContextus* c)
{
    Piscina* piscina;

    piscina = c->piscina;
    {
        constans character* argumenta[VI];
         ProcessusResultus  r;

        _infantem_parare(argumenta, "claude", "3000", NIHIL);
        r               = processus_exsequi(argumenta, 500, piscina);

        CREDO_FALSUM (r.successus);
        CREDO_VERUM (r.error == PROCESSUS_ERROR_TEMPUS);
        /* terminus rexit: nec ante eum finitum (>= 400) nec mora
         * infantis tota exspectata (< 2500) */
        CREDO_VERUM (r.mora_ms >= 400);
        CREDO_VERUM (r.mora_ms < 2500);
    }
}

/* XXI. idem per semitam INCREMENTALEM - sine emendatione
 * pulsans CURRIT in aeternum acciperet (custodia termini
 * fistulis clausis numquam attingebatur) */
interior vacuum
_sectio_vicesima_prima (
    CredoContextus* c)
{
    Piscina* piscina;

    piscina = c->piscina;
    {
        constans character* argumenta[VI];
                 Processus* p;
         ProcessusResultus  r;
                       i32  pulsus = ZEPHYRUM;

        _infantem_parare(argumenta, "claude", "3000", NIHIL);

        p = processus_incipere(argumenta, 500, piscina);
        CREDO_NON_NIHIL (p);
        dum (processus_pulsare(p) == PROCESSUS_CURRIT)
        {
            pulsus++;
            si (pulsus > 50000000)
            {
                frange;
            }
        }
        r = processus_metere(p);
        CREDO_FALSUM (r.successus);
        CREDO_VERUM (r.error == PROCESSUS_ERROR_TEMPUS);
        CREDO_VERUM (r.mora_ms < 2500);
    }
}

/* XXII. OPTIONES (fabrica-6 T6): directorium infantis */
interior vacuum
_sectio_vicesima_secunda (
    CredoContextus* c)
{
    Piscina* piscina;

    piscina = c->piscina;
    {
         constans character* argumenta[VI];
          ProcessusOptiones  optiones;
          ProcessusResultus  r;
                  character  exspectata[VIA_MAXIMA + II];

        _infantem_parare(argumenta, "ubi", NIHIL, NIHIL);
        memset(&optiones, ZEPHYRUM, magnitudo(optiones));
        optiones.directorium = _directorium_proprium;
        optiones.ambitus = NIHIL;
        r = processus_exsequi_cum(argumenta, &optiones, 5000, piscina);
        CREDO_VERUM (r.successus);
        sprintf(exspectata, "%s\n", _directorium_proprium);
#ifdef _WIN32
        /* littera agri et forma nominum a systemate normantur */
        CREDO_VERUM (_stricmp(_litterae_ex(piscina, r.effusio),
            exspectata) == ZEPHYRUM);
#else
        CREDO_VERUM (strcmp(_litterae_ex(piscina, r.effusio),
            exspectata) == ZEPHYRUM);
#endif
    }
}

/* XXIII. ambitus EXACTUS: nihil hereditatur, parens intactus */
interior vacuum
_sectio_vicesima_tertia (
    CredoContextus* c)
{
    Piscina* piscina;

    piscina = c->piscina;
    {
         constans character* argumenta[VIII];
         constans character* ambitus[III];
          ProcessusOptiones  optiones;
          ProcessusResultus  r;

        /* variabilis parentis: infans eam videre NON debet */
        (vacuum)setenv("PROCESSUS_PARENTIS", "1", I);
        _infantem_parare(argumenta, "ambitus", "A", "PATH");
        argumenta[V]   = "PROCESSUS_PARENTIS";
        argumenta[VI]  = NIHIL;
        ambitus[0]     = "A=1";
        ambitus[I]     = "PATH=/usr/bin:/bin";
        ambitus[II]    = NIHIL;
        memset(&optiones, ZEPHYRUM, magnitudo(optiones));
        optiones.directorium = NIHIL;
        optiones.ambitus = ambitus;
        r = processus_exsequi_cum(argumenta, &optiones, 5000, piscina);
        CREDO_VERUM (r.successus);
        CREDO_VERUM (strcmp(_litterae_ex(piscina, r.effusio),
            "A=1\nPATH=/usr/bin:/bin\nPROCESSUS_PARENTIS abest\n")
            == ZEPHYRUM);
        (vacuum)unsetenv("PROCESSUS_PARENTIS");
        CREDO_NON_NIHIL (getenv("PATH"));
        CREDO_NIHIL (getenv("A"));
    }
}

/* XXIV. quaestio PATH per ambitum datum: nomen NUDUM programmatis
 * huius per PATH infantis invenitur, non per PATH parentis */
interior vacuum
_sectio_vicesima_quarta (
    CredoContextus* c)
{
    Piscina* piscina;

    piscina = c->piscina;
    {
         constans character* argumenta[VI];
         constans character* ambitus[II];
          ProcessusOptiones  optiones;
          ProcessusResultus  r;
                  character  semita[VIA_MAXIMA + VIII];
                  character  exspectata[VIA_MAXIMA + X];

        _infantem_parare(argumenta, "ambitus", "PATH", NIHIL);
        argumenta[0]  = _nomen_proprium;
        sprintf(semita, "PATH=%s", _directorium_proprium);
        sprintf(exspectata, "%s\n", semita);
        ambitus[0] = semita;
        ambitus[I] = NIHIL;
        memset(&optiones, ZEPHYRUM, magnitudo(optiones));
        optiones.directorium = NIHIL;
        optiones.ambitus = ambitus;
        r = processus_exsequi_cum(argumenta, &optiones, 5000, piscina);
        CREDO_VERUM (r.successus);
        CREDO_VERUM (strcmp(_litterae_ex(piscina, r.effusio),
            exspectata) == ZEPHYRUM);
        ambitus[0] = "PATH=/nusquam_directorium";
        r = processus_exsequi_cum(argumenta, &optiones, 5000, piscina);
        CREDO_FALSUM (r.successus);
        CREDO_VERUM (r.error == PROCESSUS_ERROR_EXEC);
    }
}

/* XXV. directorium absens: error EXEC nominatus, nihil cucurrit */
interior vacuum
_sectio_vicesima_quinta (
    CredoContextus* c)
{
    Piscina* piscina;

    piscina = c->piscina;
    {
         constans character* argumenta[VI];
          ProcessusOptiones  optiones;
          ProcessusResultus  r;

        _infantem_parare(argumenta, "ubi", NIHIL, NIHIL);
        memset(&optiones, ZEPHYRUM, magnitudo(optiones));
        optiones.directorium = "/nusquam_directorium";
        optiones.ambitus = NIHIL;
        r = processus_exsequi_cum(argumenta, &optiones, 5000, piscina);
        CREDO_FALSUM (r.successus);
        CREDO_VERUM (r.error == PROCESSUS_ERROR_EXEC);
        CREDO_VERUM (strstr(_litterae_ex(piscina, r.error_descriptio),
            "No such file") != NIHIL);
        CREDO_AEQUALIS_I32 (r.effusio.mensura, ZEPHYRUM);
    }
}

/* XXVI. optiones NIHIL = processus_exsequi */
interior vacuum
_sectio_vicesima_sexta (
    CredoContextus* c)
{
    Piscina* piscina;

    piscina = c->piscina;
    {
        constans character* argumenta[VI];
         ProcessusResultus  r;

        _infantem_parare(argumenta, "dic", "salve", NIHIL);
        r = processus_exsequi_cum(argumenta, NIHIL, 5000, piscina);
        CREDO_VERUM (r.successus);
        CREDO_VERUM (strcmp(_litterae_ex(piscina, r.effusio),
            "salve\n") == ZEPHYRUM);
    }
}

/* XXVII. aetas 'ps -o etime=' ([[dd-]hh:]mm:ss) - colloquia T8 */
interior vacuum
_sectio_vicesima_septima (
    CredoContextus* c)
{
    Piscina* piscina;

    piscina = c->piscina;
    {
         s64 secundae;

        CREDO_VERUM (processus_aetatem_legere(chorda_ex_literis("05:07",
            piscina), &secundae));
        CREDO_AEQUALIS_S64 (secundae, (s64)CCCVII);
        CREDO_VERUM (processus_aetatem_legere(chorda_ex_literis(
            "1:02:03", piscina), &secundae));
        CREDO_AEQUALIS_S64 (secundae, (s64)MMMDCCXXIII);
        CREDO_VERUM (processus_aetatem_legere(chorda_ex_literis(
            "2-01:02:03", piscina), &secundae));
        /* II dies (LXXXVI CD s quisque) + 01:02:03 */
        CREDO_AEQUALIS_S64 (secundae, (s64)II * ((s64)LXXXVI * (s64)M
            + (s64)CD) + (s64)MMMDCCXXIII);
        CREDO_VERUM (processus_aetatem_legere(chorda_ex_literis("00:00",
            piscina), &secundae));
        CREDO_AEQUALIS_S64 (secundae, (s64)ZEPHYRUM);
        /* deformes */
        CREDO_FALSUM (processus_aetatem_legere(chorda_ex_literis("",
            piscina), &secundae));
        CREDO_FALSUM (processus_aetatem_legere(chorda_ex_literis("abc",
            piscina), &secundae));
        CREDO_FALSUM (processus_aetatem_legere(chorda_ex_literis("05",
            piscina), &secundae));
        CREDO_FALSUM (processus_aetatem_legere(chorda_ex_literis("05:",
            piscina), &secundae));
        CREDO_FALSUM (processus_aetatem_legere(chorda_ex_literis(":07",
            piscina), &secundae));
        CREDO_FALSUM (processus_aetatem_legere(chorda_ex_literis(
            "1:2:3:4", piscina), &secundae));
        CREDO_FALSUM (processus_aetatem_legere(chorda_ex_literis("5-",
            piscina), &secundae));
        CREDO_FALSUM (processus_aetatem_legere(chorda_ex_literis(
            "05:7x", piscina), &secundae));
        CREDO_FALSUM (processus_aetatem_legere(chorda_ex_literis(
            " 05:07", piscina), &secundae));
        /* dies sine horis: ps semper dd-hh:mm:ss */
        CREDO_FALSUM (processus_aetatem_legere(chorda_ex_literis(
            "2-01:02", piscina), &secundae));
    }
}

/* XXVIII. vivus: processus ipse exstat et nuper coepit; infans messus
 * non exstat; pid nullus/negativus FALSUM */
interior vacuum
_sectio_vicesima_octava (
    CredoContextus* c)
{
    Piscina* piscina;

    piscina = c->piscina;
    {
        constans character* argumenta[VI];
         ProcessusResultus  r;
                       s32  ipse;
                       s32  mortuus;
                       s64  initium;
                       s64  nunc;

#ifdef _WIN32
        ipse = (s32)_getpid();
#else
        ipse = (s32)getpid();
#endif
        _infantem_parare(argumenta, "pid", NIHIL, NIHIL);
        r = processus_exsequi(argumenta, 5000, piscina);
        CREDO_NECESSE (r.successus && r.codex_exitus == ZEPHYRUM);
        mortuus = (s32)atoi(_litterae_ex(piscina, r.effusio));
        CREDO_VERUM (ipse > ZEPHYRUM && mortuus > ZEPHYRUM);

        nunc     = (s64)time(NIHIL) * (s64)M;
        initium  = (s64)ZEPHYRUM;
        CREDO_VERUM (processus_vivus(ipse, &initium, piscina));
        /* probatio modo coepit: initium intra decem minuta ante nunc */
        CREDO_VERUM (initium >= nunc - (s64)DC * (s64)M);
        CREDO_VERUM (initium <= nunc + (s64)II * (s64)M);

#ifndef _WIN32
        /* aetas vere subtrahitur: launchd (pid I) ab initio machinae.
         * Windows pid I non habet. */
        CREDO_VERUM (processus_vivus((s32)I, &initium, piscina));
        CREDO_VERUM (initium > (s64)ZEPHYRUM);
        CREDO_VERUM (initium < nunc - (s64)LX * (s64)M);
#endif

        initium = (s64)I;
        CREDO_FALSUM (processus_vivus(mortuus, &initium, piscina));
        CREDO_AEQUALIS_S64 (initium, (s64)ZEPHYRUM);
        CREDO_FALSUM (processus_vivus((s32)ZEPHYRUM, &initium,
            piscina));
        CREDO_FALSUM (processus_vivus(-(s32)I, &initium, piscina));
        CREDO_FALSUM (processus_vivus(ipse, &initium, NIHIL));
        /* initium_out NIHIL licet */
        CREDO_VERUM (processus_vivus(ipse, NIHIL, piscina));
    }
}

/* XXIX. tectum memoriae (credo memoria T5): infans CCLVI MiB allocat
 * et tangit, deinde V s dormit - sub tecto LXIV MiB occisus MEMORIA
 * multo ante finem, descriptio vestigium nominat; infans parvus
 * (VIII MiB) sub eodem tecto intactus; tectum ZEPHYRUM nihil
 * custodit */
interior vacuum
_sectio_vicesima_nona (
    CredoContextus* c)
{
               Piscina* piscina = c->piscina;
    constans character* magnus[VI];
    constans character* parvus[VI];
     ProcessusOptiones  optiones;
     ProcessusResultus  r;

    _infantem_parare(magnus, "memoria", "256", "5000");
    _infantem_parare(parvus, "memoria", "8", "0");
    memset(&optiones, ZEPHYRUM, magnitudo(optiones));
    optiones.memoria_maxima = (i64)LXIV * (i64)MXXIV * (i64)MXXIV;

    r = processus_exsequi_cum(magnus, &optiones, LX * M, piscina);
    CREDO_FALSUM (r.successus);
    CREDO_AEQUALIS_I32 ((i32)r.error, (i32)PROCESSUS_ERROR_MEMORIA);
    CREDO_MINOR_I32 ((i32)r.mora_ms, (i32)MM);
    CREDO_VERUM (strstr(_litterae_ex(piscina, r.error_descriptio),
        "memoria maxima excessa (vestigium ") != NIHIL);
    CREDO_VERUM (strstr(_litterae_ex(piscina, r.error_descriptio),
        "> 64 MiB) - processus occisus") != NIHIL);
    CREDO_LITERAE_AEQUALES (processus_error_nomen(
        PROCESSUS_ERROR_MEMORIA), "memoria excessa");

    r = processus_exsequi_cum(parvus, &optiones, LX * M, piscina);
    CREDO_VERUM (r.successus);
    CREDO_AEQUALIS_I32 ((i32)r.error, (i32)PROCESSUS_OK);
    CREDO_AEQUALIS_I32 (r.codex_exitus, ZEPHYRUM);

    /* tectum nullum: infans magnus (sine somno) perficit */
    _infantem_parare(magnus, "memoria", "256", "0");
    optiones.memoria_maxima = (i64)ZEPHYRUM;
    r = processus_exsequi_cum(magnus, &optiones, LX * M, piscina);
    CREDO_VERUM (r.successus);
    CREDO_AEQUALIS_I32 ((i32)r.error, (i32)PROCESSUS_OK);
    CREDO_AEQUALIS_I32 (r.codex_exitus, ZEPHYRUM);
}

/* GREX PROPRIUS (2026-10-26, mensor relictus a
 * vicus_admonitiones): infans nepotem in tergo relinquens - cum grege
 * proprio nepos occiditur et relicti VERUM; sine grege nepos vivit
 * (relicti FALSUM) et probatio eum ipsa occidit */
interior vacuum
_sectio_grex_proprius (
    CredoContextus* c)
{
     constans character* argumenta[VI];
      ProcessusOptiones  optiones;
      ProcessusResultus  r;
                    s32  nepos;

    _infantem_parare(argumenta, "nepos_tacitus", "30000", NIHIL);

    /* cum grege: nepos occisus, relicti */
    memset(&optiones, ZEPHYRUM, magnitudo(optiones));
    optiones.grex_proprius = VERUM;
    r = processus_exsequi_cum(argumenta, &optiones, 5000, c->piscina);
    CREDO_NECESSE(r.successus);
    nepos = (s32)atoi(_litterae_ex(c->piscina, r.effusio));
    CREDO_NECESSE(nepos > ZEPHYRUM);
    CREDO_VERUM(r.relicti);
    /* occisio data; POSIX: nepos orbatus a launchd/init metitur (larva
     * usque ad messem adhuc "vivit") - II s ad summum */
    _mortem_exspectare(nepos);
    CREDO_FALSUM(_vivit(nepos));

    /* sine grege: nepos vivit, relicti FALSUM - deinde occisus manu */
    memset(&optiones, ZEPHYRUM, magnitudo(optiones));
    r = processus_exsequi_cum(argumenta, &optiones, 5000, c->piscina);
    CREDO_NECESSE(r.successus);
    nepos = (s32)atoi(_litterae_ex(c->piscina, r.effusio));
    CREDO_NECESSE(nepos > ZEPHYRUM);
    CREDO_FALSUM(r.relicti);
    CREDO_VERUM(_vivit(nepos));
    _necare(nepos);
    /* messis per launchd/init expectatur: aliter larva in grege
     * membri relinquitur et fabrica 'relicti' nuntiat */
    _mortem_exspectare(nepos);

    /* grex sine relictis: relicti FALSUM */
    {
        _infantem_parare(argumenta, "exi", "0", NIHIL);
        memset(&optiones, ZEPHYRUM, magnitudo(optiones));
        optiones.grex_proprius = VERUM;
        r = processus_exsequi_cum(argumenta, &optiones, 5000,
            c->piscina);
        CREDO_VERUM(r.successus);
        CREDO_FALSUM(r.relicti);
    }
}

/* ARGUMENTA DURA: quodque argumentum infanti INTACTUM advenit. Sub
 * POSIX vector ipse traditur; in Windows infans lineam UNAM accipit
 * quam bibliotheca citare debet - hic citatio probatur: vacuum,
 * spatia, virgulae duplices, obliquae inversae ante virgulam et in
 * fine, tabula, signa conchae. */
interior vacuum
_sectio_argumenta_dura (
    CredoContextus* c)
{
    constans character* argumenta[XVI];
     ProcessusResultus  r;

    argumenta[0]     = _via_propria;
    argumenta[I]     = "--infans";
    argumenta[II]    = "argumenta";
    argumenta[III]   = "";
    argumenta[IV]    = "a b";
    argumenta[V]     = "c\"d";
    argumenta[VI]    = "e\\";
    argumenta[VII]   = "f\\\"g";
    argumenta[VIII]  = "h i\\";
    argumenta[IX]    = "j\\\\k";
    argumenta[X]     = "tab\tula";
    argumenta[XI]    = "%PATH% & | < > ^ $HOME `x` *";
    argumenta[XII]   = "\"";
    argumenta[XIII]  = NIHIL;
    r                = processus_exsequi(argumenta, 5000, c->piscina);

    CREDO_VERUM (r.successus);
    CREDO_AEQUALIS_I32 (r.codex_exitus, ZEPHYRUM);
    CREDO_LITERAE_AEQUALES (_litterae_ex(c->piscina, r.effusio),
        "[]\n"
        "[a b]\n"
        "[c\"d]\n"
        "[e\\]\n"
        "[f\\\"g]\n"
        "[h i\\]\n"
        "[j\\\\k]\n"
        "[tab\tula]\n"
        "[%PATH% & | < > ^ $HOME `x` *]\n"
        "[\"]\n");
}

#ifndef _WIN32
/* Sectiones XXX-XXXV in POSIX solo currunt: lib/processus_windows.c
 * introitum et effusionem hereditatam NONDUM gerit, et hae sectiones
 * descriptores processus ipsius vertunt et cat/sh adhibent. */
/* ===== introitus et effusio hereditata (aerarium-plan T4) ===== */

#define INTROITUS_MAGNUS  PROCESSUS_INTROITUS_MAXIMUS

/* octeti mixti (NUL, lineae novae, 0xff inclusa) */
interior i8*
_octeti_mixti (
    Piscina* piscina,
        i32  n)
{
     i8* o = (i8*)piscina_allocare(piscina, (memoriae_index)n + I);
    i32  k;

    per (k = ZEPHYRUM; k < n; k++)
    {
        o[k] = (i8)((k * XIII + (k >> VIII)) & 0xff);
    }
    redde o;
}

interior vacuum
_via_probationis (
              character* via,
     constans character* titulus)
{
    sprintf(via, "/tmp/processus_probatio_%d_%s", (integer)getpid(),
        titulus);
}

/* XXX. introitus: octeti dati infanti in stdin, deinde EOF */
interior vacuum
_sectio_introitus (
    CredoContextus* c)
{
    constans character* argumenta[II];
     ProcessusOptiones  optiones;
     ProcessusResultus  r;
                    i8* magnum = _octeti_mixti(c->piscina,
                                     INTROITUS_MAGNUS);
                    i8 parvum[III];

    argumenta[0]  = "/bin/cat";
    argumenta[I]  = NIHIL;
    parvum[0]     = 'a';
    parvum[I]     = ZEPHYRUM;
    parvum[II]    = 0xff;

    CREDO_GRADUS("tres octeti");
    memset(&optiones, ZEPHYRUM, magnitudo(optiones));
    optiones.introitus.datum = parvum;
    optiones.introitus.mensura = III;
    r = processus_exsequi_cum(argumenta, &optiones, 5000, c->piscina);
    CREDO_VERUM(r.successus);
    CREDO_AEQUALIS_I32(r.codex_exitus, ZEPHYRUM);
    CREDO_AEQUALIS_I32(r.effusio.mensura, III);
    si (r.effusio.mensura == III)
    {
        CREDO_OCTETI_AEQUALES(r.effusio.datum, parvum, III);
    }
    CREDO_AEQUALIS_I32(r.erratum.mensura, ZEPHYRUM);

    CREDO_GRADUS("maximum, cum NUL");
    optiones.introitus.datum = magnum;
    optiones.introitus.mensura = INTROITUS_MAGNUS;
    r = processus_exsequi_cum(argumenta, &optiones, 10000, c->piscina);
    CREDO_VERUM(r.successus);
    CREDO_AEQUALIS_I32(r.effusio.mensura, INTROITUS_MAGNUS);
    si (r.effusio.mensura == INTROITUS_MAGNUS)
    {
        CREDO_OCTETI_AEQUALES(r.effusio.datum, magnum,
            INTROITUS_MAGNUS);
    }

    CREDO_GRADUS("lector tardus: scriptura per gradus");
    argumenta[0] = "/bin/sh";
    {
        constans character* tardus[IV];

        tardus[0] = "/bin/sh";
        tardus[I] = "-c";
        tardus[II] = "sleep 0.4; cat";
        tardus[III] = NIHIL;
        r = processus_exsequi_cum(tardus, &optiones, 10000, c->piscina);
    }
    CREDO_VERUM(r.successus);
    CREDO_AEQUALIS_I32(r.effusio.mensura, INTROITUS_MAGNUS);
    si (r.effusio.mensura == INTROITUS_MAGNUS)
    {
        CREDO_OCTETI_AEQUALES(r.effusio.datum, magnum,
            INTROITUS_MAGNUS);
    }
}

/* XXXI. introitus vacuus: infans EOF statim videt */
interior vacuum
_sectio_introitus_vacuus (
    CredoContextus* c)
{
    constans character* argumenta[II];
     ProcessusOptiones  optiones;
     ProcessusResultus  r;
                    i8  nullum[I];

    argumenta[0]  = "/bin/cat";
    argumenta[I]  = NIHIL;
    nullum[0]     = ZEPHYRUM;
    memset(&optiones, ZEPHYRUM, magnitudo(optiones));
    optiones.introitus.datum = nullum;
    optiones.introitus.mensura = ZEPHYRUM;
    r = processus_exsequi_cum(argumenta, &optiones, 5000, c->piscina);
    CREDO_VERUM(r.successus);
    CREDO_AEQUALIS_I32((i32)r.error, (i32)PROCESSUS_OK);
    CREDO_AEQUALIS_I32(r.codex_exitus, ZEPHYRUM);
    CREDO_AEQUALIS_I32(r.effusio.mensura, ZEPHYRUM);
    CREDO_VERUM(r.mora_ms < MM);
}

/* XXXII. infans qui introitum non legit: parens SIGPIPE non
 * occiditur, codex infantis redditur */
interior vacuum
_sectio_infans_non_legit (
    CredoContextus* c)
{
     constans character* argumenta[IV];
      ProcessusOptiones  optiones;
      ProcessusResultus  r;
    structura sigaction  actio;

    memset(&optiones, ZEPHYRUM, magnitudo(optiones));
    optiones.introitus.datum    = _octeti_mixti(c->piscina,
        INTROITUS_MAGNUS);
    optiones.introitus.mensura  = INTROITUS_MAGNUS;

    CREDO_GRADUS("true");
    argumenta[0] = "/usr/bin/true";
    argumenta[I] = NIHIL;
    r = processus_exsequi_cum(argumenta, &optiones, 5000, c->piscina);
    CREDO_VERUM(r.successus);
    CREDO_AEQUALIS_I32(r.codex_exitus, ZEPHYRUM);
    CREDO_AEQUALIS_I32(r.signum, ZEPHYRUM);
    CREDO_VERUM(r.mora_ms < MM);

    CREDO_GRADUS("exit 7");
    argumenta[0] = "/bin/sh";
    argumenta[I] = "-c";
    argumenta[II] = "exit 7";
    argumenta[III] = NIHIL;
    r = processus_exsequi_cum(argumenta, &optiones, 5000, c->piscina);
    CREDO_VERUM(r.successus);
    CREDO_AEQUALIS_I32(r.codex_exitus, VII);
    CREDO_VERUM(r.mora_ms < MM);

    CREDO_GRADUS("octetum unum legit, deinde exit 3");
    argumenta[II] = "head -c 1 >/dev/null; exit 3";
    r = processus_exsequi_cum(argumenta, &optiones, 5000, c->piscina);
    CREDO_VERUM(r.successus);
    CREDO_AEQUALIS_I32(r.codex_exitus, III);

    CREDO_GRADUS("stdin clausum, infans vivere pergit");
    argumenta[II] = "exec <&-; sleep 0.3; echo vivus";
    r = processus_exsequi_cum(argumenta, &optiones, 5000, c->piscina);
    CREDO_VERUM(r.successus);
    CREDO_AEQUALIS_I32(r.codex_exitus, ZEPHYRUM);
    CREDO_VERUM(strcmp(_litterae_ex(c->piscina, r.effusio), "vivus\n")
        == ZEPHYRUM);

    CREDO_GRADUS("dispositio SIGPIPE parentis restituta");
    memset(&actio, ZEPHYRUM, magnitudo(actio));
    CREDO_VERUM(sigaction(SIGPIPE, NIHIL, &actio) == ZEPHYRUM);
    CREDO_VERUM(actio.sa_handler == SIG_DFL);
}

/* XXXIII. introitus supra maximum: recusatur, nihil incipit */
interior vacuum
_sectio_introitus_nimius (
    CredoContextus* c)
{
    constans character* argumenta[IV];
     ProcessusOptiones  optiones;
     ProcessusResultus  r;
             character  via[CXXVIII];
             character  mandatum[CCLVI];

    _via_probationis(via, "nimius");
    (vacuum)filum_delere(via);
    sprintf(mandatum, "echo coepi > %s", via);
    argumenta[0]    = "/bin/sh";
    argumenta[I]    = "-c";
    argumenta[II]   = mandatum;
    argumenta[III]  = NIHIL;
    memset(&optiones, ZEPHYRUM, magnitudo(optiones));
    optiones.introitus.datum    = _octeti_mixti(c->piscina,
        INTROITUS_MAGNUS + I);
    optiones.introitus.mensura = INTROITUS_MAGNUS + I;
    r = processus_exsequi_cum(argumenta, &optiones, 5000, c->piscina);
    CREDO_FALSUM(r.successus);
    CREDO_AEQUALIS_I32((i32)r.error, (i32)PROCESSUS_ERROR_ARGUMENTA);
    CREDO_FALSUM(filum_existit(via));

    /* instrumentum valet: maximo ipso idem mandatum currit */
    optiones.introitus.mensura = INTROITUS_MAGNUS;
    r = processus_exsequi_cum(argumenta, &optiones, 5000, c->piscina);
    CREDO_VERUM(r.successus);
    CREDO_VERUM(filum_existit(via));
    (vacuum)filum_delere(via);
}

/* descriptorem 'fd' ad filum 'via' vertere; reddit copiam prioris
 * (restituenda per _descriptorem_restituere) */
interior integer
_descriptorem_vertere (
                integer  fd,
     constans character* via,
                integer  vexilla)
{
    integer servatus = dup(fd);
    /* <tolera codex="CANALIS_PRAETERITUS" (>fixura probationis:
     * descriptor ordinarius processus IPSIUS ad filum vertitur */
    integer novus = open(via, vexilla, 0600);

    si (servatus < 0 || novus < 0 || dup2(novus, fd) < 0)
    {
        redde -I;
    }
    close(novus);
    redde servatus;
}

interior vacuum
_descriptorem_restituere (
    integer fd,
    integer servatus)
{
    si (servatus >= 0)
    {
        (vacuum)dup2(servatus, fd);
        close(servatus);
    }
}

/* XXXIV. effusio hereditata: infans stdout et stderr PARENTIS tenet,
 * nihil capitur */
interior vacuum
_sectio_effusio_hereditata (
    CredoContextus* c)
{
    constans character* argumenta[IV];
     ProcessusOptiones  optiones;
     ProcessusResultus  r;
             character  via[CXXVIII];
               integer  effusio_servata;
               integer  erratum_servatum;
                chorda  lectum;

    _via_probationis(via, "hereditata");
    argumenta[0]    = "/bin/sh";
    argumenta[I]    = "-c";
    argumenta[II]   = "printf hereditas; printf erratum >&2; exit 5";
    argumenta[III]  = NIHIL;
    memset(&optiones, ZEPHYRUM, magnitudo(optiones));
    optiones.effusio_hereditata = VERUM;

    CREDO_GRADUS("effusio et erratum in filo parentis");
    fflush(stdout);
    fflush(stderr);
    effusio_servata   = _descriptorem_vertere(STDOUT_FILENO, via,
        O_WRONLY | O_CREAT | O_TRUNC);
    erratum_servatum  = _descriptorem_vertere(STDERR_FILENO, via,
        O_WRONLY | O_APPEND);
    r = processus_exsequi_cum(argumenta, &optiones, 5000, c->piscina);
    _descriptorem_restituere(STDOUT_FILENO, effusio_servata);
    _descriptorem_restituere(STDERR_FILENO, erratum_servatum);
    CREDO_NECESSE(effusio_servata >= 0 && erratum_servatum >= 0);
    CREDO_VERUM(r.successus);
    CREDO_AEQUALIS_I32(r.codex_exitus, V);
    CREDO_AEQUALIS_I32(r.effusio.mensura, ZEPHYRUM);
    CREDO_AEQUALIS_I32(r.erratum.mensura, ZEPHYRUM);
    lectum = filum_legere_totum(via, c->piscina);
    CREDO_VERUM(strstr(_litterae_ex(c->piscina, lectum), "hereditas")
        != NIHIL);
    CREDO_VERUM(strstr(_litterae_ex(c->piscina, lectum), "erratum")
        != NIHIL);

    CREDO_GRADUS("cum introitu: cat in filum parentis");
    argumenta[0] = "/bin/cat";
    argumenta[I] = NIHIL;
    optiones.introitus.datum    = _octeti_mixti(c->piscina,
        INTROITUS_MAGNUS);
    optiones.introitus.mensura  = INTROITUS_MAGNUS;
    fflush(stdout);
    effusio_servata = _descriptorem_vertere(STDOUT_FILENO, via,
        O_WRONLY | O_CREAT | O_TRUNC);
    r = processus_exsequi_cum(argumenta, &optiones, 10000, c->piscina);
    _descriptorem_restituere(STDOUT_FILENO, effusio_servata);
    CREDO_NECESSE(effusio_servata >= 0);
    CREDO_VERUM(r.successus);
    CREDO_AEQUALIS_I32(r.effusio.mensura, ZEPHYRUM);
    lectum = filum_legere_totum(via, c->piscina);
    CREDO_AEQUALIS_I32(lectum.mensura, INTROITUS_MAGNUS);
    si (lectum.mensura == INTROITUS_MAGNUS)
    {
        CREDO_OCTETI_AEQUALES(lectum.datum, optiones.introitus.datum,
            INTROITUS_MAGNUS);
    }

    CREDO_GRADUS("terminus sine fistulis capturae");
    argumenta[0] = "/bin/sleep";
    argumenta[I] = "5";
    argumenta[II] = NIHIL;
    optiones.introitus.datum = NIHIL;
    optiones.introitus.mensura = ZEPHYRUM;
    r = processus_exsequi_cum(argumenta, &optiones, CCC, c->piscina);
    CREDO_FALSUM(r.successus);
    CREDO_AEQUALIS_I32((i32)r.error, (i32)PROCESSUS_ERROR_TEMPUS);
    CREDO_VERUM(r.mora_ms < MM);

    CREDO_GRADUS("exec fallitum");
    argumenta[0] = "/nullum/binarium/aerarii";
    argumenta[I] = NIHIL;
    r = processus_exsequi_cum(argumenta, &optiones, 5000, c->piscina);
    CREDO_FALSUM(r.successus);
    CREDO_AEQUALIS_I32((i32)r.error, (i32)PROCESSUS_ERROR_EXEC);
    (vacuum)filum_delere(via);
}

/* XXXV. sine introitu (datum NIHIL) infans stdin PARENTIS hereditat,
 * ut semper */
interior vacuum
_sectio_introitus_hereditatus (
    CredoContextus* c)
{
    constans character* argumenta[II];
     ProcessusOptiones  optiones;
     ProcessusResultus  r;
             character  via[CXXVIII];
               integer  servatus;

    _via_probationis(via, "stdin");
    CREDO_NECESSE(filum_scribere_literis(via, "parens\n"));
    argumenta[0] = "/bin/cat";
    argumenta[I] = NIHIL;
    memset(&optiones, ZEPHYRUM, magnitudo(optiones));
    servatus = _descriptorem_vertere(STDIN_FILENO, via, O_RDONLY);
    r = processus_exsequi_cum(argumenta, &optiones, 5000, c->piscina);
    _descriptorem_restituere(STDIN_FILENO, servatus);
    CREDO_NECESSE(servatus >= 0);
    CREDO_VERUM(r.successus);
    CREDO_VERUM(strcmp(_litterae_ex(c->piscina, r.effusio), "parens\n")
        == ZEPHYRUM);
    (vacuum)filum_delere(via);
}
#endif /* !_WIN32 */

hic_manens constans CredoSectio SECTIONES[] = {
    { "I. exsecutio simplex", _sectio_prima, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "II. codex exitus non-zerus", _sectio_secunda, NIHIL, NIHIL,
        NIHIL, NIHIL },
    { "III. effusio et erratum separata", _sectio_tertia, NIHIL, NIHIL,
        NIHIL, NIHIL },
    { "IV. argumenta sine concha", _sectio_quarta, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "argumenta dura", _sectio_argumenta_dura, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "V. mora excessa", _sectio_quinta, NIHIL, NIHIL, NIHIL, NIHIL },
    { "VI. exec fallitum vs codex CXXVII", _sectio_sexta, NIHIL, NIHIL,
        NIHIL, NIHIL },
    { "VII. effusio magna", _sectio_septima, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "VIII. argumenta invalida", _sectio_octava, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "IX. aequivalentia semitarum", _sectio_nona, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "X. pulsus non obstat", _sectio_decima, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "XI. terminus in modo pulsante", _sectio_decima_prima, NIHIL,
        NIHIL, NIHIL, NIHIL },
    { "XII. abrumpere", _sectio_decima_secunda, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "XIII. manubrium fractum", _sectio_decima_tertia, NIHIL, NIHIL,
        NIHIL, NIHIL },
    { "XIV. metere sine pulsu, bis", _sectio_decima_quarta, NIHIL,
        NIHIL, NIHIL, NIHIL },
    { "XV. effusio magna per pulsus", _sectio_decima_quinta, NIHIL,
        NIHIL, NIHIL, NIHIL },
    { "XVI. exec fallitum incrementaliter", _sectio_decima_sexta, NIHIL,
        NIHIL, NIHIL, NIHIL },
    { "XVII. nepos fistulam tenens", _sectio_decima_septima, NIHIL,
        NIHIL, NIHIL, NIHIL },
    { "XVIII. nepos, semita incrementalis", _sectio_decima_octava,
        NIHIL, NIHIL, NIHIL, NIHIL },
    { "XIX. transformare (defectus soli)", _sectio_decima_nona, NIHIL,
        NIHIL, NIHIL, NIHIL },
    { "XX. terminus sine fistulis", _sectio_vicesima, NIHIL, NIHIL,
        NIHIL, NIHIL },
    { "XXI. terminus sine fistulis, incrementalis",
        _sectio_vicesima_prima, NIHIL, NIHIL, NIHIL, NIHIL },
    { "XXII. directorium infantis", _sectio_vicesima_secunda, NIHIL,
        NIHIL, NIHIL, NIHIL },
    { "XXIII. ambitus exactus", _sectio_vicesima_tertia, NIHIL, NIHIL,
        NIHIL, NIHIL },
    { "XXIV. PATH ambitus dati", _sectio_vicesima_quarta, NIHIL, NIHIL,
        NIHIL, NIHIL },
    { "XXV. directorium absens", _sectio_vicesima_quinta, NIHIL, NIHIL,
        NIHIL, NIHIL },
    { "XXVI. optiones NIHIL", _sectio_vicesima_sexta, NIHIL, NIHIL,
        NIHIL, NIHIL },
    { "XXVII. aetas ex etime", _sectio_vicesima_septima, NIHIL, NIHIL,
        NIHIL, NIHIL },
    { "grex proprius: relicti occisi", _sectio_grex_proprius, NIHIL,
        NIHIL, NIHIL, NIHIL },
    { "XXVIII. vivus", _sectio_vicesima_octava, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "XXIX. tectum memoriae", _sectio_vicesima_nona, NIHIL, NIHIL,
        NIHIL, NIHIL },
#ifndef _WIN32
    { "XXX. introitus", _sectio_introitus, NIHIL, NIHIL,
        NIHIL, NIHIL },
    { "XXXI. introitus vacuus", _sectio_introitus_vacuus, NIHIL, NIHIL,
        NIHIL, NIHIL },
    { "XXXII. infans non legit", _sectio_infans_non_legit, NIHIL, NIHIL,
        NIHIL, NIHIL },
    { "XXXIII. introitus nimis magnus", _sectio_introitus_nimius, NIHIL,
        NIHIL,
        NIHIL, NIHIL },
    { "XXXIV. effusio hereditata", _sectio_effusio_hereditata, NIHIL,
        NIHIL,
        NIHIL, NIHIL },
    { "XXXV. sine optionibus: stdin parentis",
        _sectio_introitus_hereditatus, NIHIL, NIHIL,
        NIHIL, NIHIL },
#endif
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (
       integer   argc,
     character** argv)
{
    _viam_propriam_parare(argv[0]);
    si (argc >= III && strcmp(argv[I], "--infans") == ZEPHYRUM)
    {
        redde _infans(argc, argv);
    }
    redde credo_suitam_currere("processus", SECTIONES);
}
