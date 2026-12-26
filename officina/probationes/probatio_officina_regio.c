/* probatio_officina_regio.c - Regio: memoria possessa (M2a)
 *
 * Probat: basim fixam (determinismus), fines (continet), globalia
 * (ordinatio), acervum (XVI-ordinatio, reusus LIFO identicus,
 * scissio, validitas liberationis, venenum custodiae), reallocare
 * (contractio idem monstrator, amplificatio copiat), censum,
 * praestationem gradibus et recusationem eius (M6 II.4). */

#ifdef _WIN32
#include "../../lib/systema_windows.h"   /* ANTE latina.h */
#endif
#include "officina_regio.h"
#include "credo.h"

#include <stdio.h>
#include <string.h>


/* ==================================================
 * PROBARE: vita + basis fixa + fines
 * ================================================== */

interior vacuum
_sectio_prima (
    CredoContextus* c)
{
    Piscina* piscina;

    piscina = c->piscina;
    {
        Regio* regio;
           i8* basis;

        regio = regio_generare(piscina);
        CREDO_NON_NIHIL (regio);
        basis = (i8*)regio_basis(regio);

        /* basis fixa = determinismus (pinna: valor ipse) */
        CREDO_VERUM ((memoriae_index)(vacuum*)basis
            == (memoriae_index)0x300000000000UL);

        /* fines */
        CREDO_VERUM (regio_continet(regio, basis));
        CREDO_VERUM (regio_continet(regio,
            basis + regio_magnitudo_tota(regio) - I));
        CREDO_FALSUM (regio_continet(regio,
            basis + regio_magnitudo_tota(regio)));
        CREDO_FALSUM (regio_continet(regio, (vacuum*)&piscina));

        regio_destruere(regio);

        /* iterum generare -> EADEM basis (determinismus trans
         * cyclos) */
        regio = regio_generare(piscina);
        CREDO_NON_NIHIL (regio);
        CREDO_AEQUALIS_PTR (regio_basis(regio), (vacuum*)basis);
        regio_destruere(regio);
    }
}


/* ==================================================
 * PROBARE: globalia - cumulus cum ordinatione
 * ================================================== */

interior vacuum
_sectio_secunda (
    CredoContextus* c)
{
    Piscina* piscina;

    piscina = c->piscina;
    {
        Regio* regio = regio_generare(piscina);
           i8* a;
           i8* b;
           i8* tertium;

        CREDO_NON_NIHIL (regio);

        a = (i8*)regio_globalia_allocare(regio, III, I);
        CREDO_NON_NIHIL (a);
        CREDO_AEQUALIS_PTR ((vacuum*)a, regio_basis(regio));

        /* ordinatio VIII: cursor III rotundatur ad VIII */
        b = (i8*)regio_globalia_allocare(regio, VIII, VIII);
        CREDO_NON_NIHIL (b);
        CREDO_VERUM ((memoriae_index)(vacuum*)b % VIII == ZEPHYRUM);
        CREDO_AEQUALIS_PTR ((vacuum*)b, (vacuum*)(a + VIII));

        /* ordinatio XVI */
        tertium = (i8*)regio_globalia_allocare(regio, I, XVI);
        CREDO_NON_NIHIL (tertium);
        CREDO_VERUM ((memoriae_index)(vacuum*)tertium % XVI
            == ZEPHYRUM);

        /* usus crescit */
        CREDO_VERUM (regio_globalia_usus(regio) >= XVI + I);

        /* scribere/legere per aream */
        memset(a, 0x5A, III);
        CREDO_AEQUALIS_I32 ((i32)a[ZEPHYRUM], 0x5A);

        regio_destruere(regio);
    }
}


/* ==================================================
 * PROBARE: stiva - fines intra regionem
 * ================================================== */

interior vacuum
_sectio_tertia (
    CredoContextus* c)
{
    Piscina* piscina;

    piscina = c->piscina;
    {
        Regio* regio = regio_generare(piscina);
           i8* stiva;

        stiva = (i8*)regio_stiva_initium(regio);
        CREDO_NON_NIHIL (stiva);
        CREDO_VERUM (regio_continet(regio, stiva));
        CREDO_VERUM (regio_continet(regio,
            stiva + regio_stiva_magnitudo_octetorum(regio) - I));
        CREDO_VERUM (regio_stiva_magnitudo_octetorum(regio)
            >= 1073741824UL);

        regio_destruere(regio);
    }
}


/* ==================================================
 * PROBARE: acervus - ordinatio + reusus LIFO + scissio
 * ================================================== */

interior vacuum
_sectio_quarta (
    CredoContextus* c)
{
    Piscina* piscina;

    piscina = c->piscina;
    {
        Regio* regio = regio_generare(piscina);
           i8* a;
           i8* b;
           i8* magnum;
           i8* iterum;

        a = (i8*)regio_allocare(regio, 100);
        b = (i8*)regio_allocare(regio, 50);
        CREDO_NON_NIHIL (a);
        CREDO_NON_NIHIL (b);
        CREDO_VERUM ((memoriae_index)(vacuum*)a % XVI == ZEPHYRUM);
        CREDO_VERUM ((memoriae_index)(vacuum*)b % XVI == ZEPHYRUM);
        CREDO_VERUM (a != b);
        CREDO_VERUM (regio_continet(regio, a));

        /* scribere/legere */
        memset(a, 0x42, 100);
        memset(b, 0x24, 50);
        CREDO_AEQUALIS_I32 ((i32)a[99], 0x42);
        CREDO_AEQUALIS_I32 ((i32)b[49], 0x24);

        /* reusus LIFO: liberare b, allocare 50 -> IDEM monstrator
         * (determinismus allocatoris - pinna) */
        CREDO_VERUM (regio_liberare(regio, b));
        iterum = (i8*)regio_allocare(regio, 50);
        CREDO_AEQUALIS_PTR ((vacuum*)iterum, (vacuum*)b);

        /* scissio: liberare locellum magnum, allocare parvum ->
         * basis eadem, residuum reusabile */
        magnum = (i8*)regio_allocare(regio, 1000);
        CREDO_NON_NIHIL (magnum);
        CREDO_VERUM (regio_liberare(regio, magnum));
        iterum = (i8*)regio_allocare(regio, 100);
        CREDO_AEQUALIS_PTR ((vacuum*)iterum, (vacuum*)magnum);
        /* residuum scissum in indice libero: allocatio parva sequens
         * intra locellum veterem cadit */
        iterum = (i8*)regio_allocare(regio, 100);
        CREDO_VERUM (iterum > magnum && iterum < magnum + 1000);

        regio_destruere(regio);
    }
}


/* ==================================================
 * PROBARE: liberare - validitas
 * ================================================== */

interior vacuum
_sectio_quinta (
    CredoContextus* c)
{
    Piscina* piscina;

    piscina = c->piscina;
    {
        Regio* regio = regio_generare(piscina);
           i8* a;
           i8  alienus[64];

        a = (i8*)regio_allocare(regio, 64);
        CREDO_NON_NIHIL (a);

        /* monstrator alienus (extra regionem) */
        CREDO_FALSUM (regio_liberare(regio, alienus + XVI));
        /* NIHIL */
        CREDO_FALSUM (regio_liberare(regio, NIHIL));
        /* medium locelli (non XVI-ordinatum ad caput) */
        CREDO_FALSUM (regio_liberare(regio, a + I));

        /* liberatio recta */
        CREDO_VERUM (regio_liberare(regio, a));
        /* liberatio duplex */
        CREDO_FALSUM (regio_liberare(regio, a));

        regio_destruere(regio);
    }
}


/* ==================================================
 * PROBARE: custodia - venenum
 * ================================================== */

interior vacuum
_sectio_sexta (
    CredoContextus* c)
{
    Piscina* piscina;

    piscina = c->piscina;
    {
        Regio* regio = regio_generare(piscina);
           i8* a;

        CREDO_FALSUM (regio_custodia(regio));
        regio_custodiam_ponere(regio, VERUM);
        CREDO_VERUM (regio_custodia(regio));

        /* venenum allocationis 0xAA */
        a = (i8*)regio_allocare(regio, 32);
        CREDO_AEQUALIS_I32 ((i32)a[ZEPHYRUM], 0xAA);
        CREDO_AEQUALIS_I32 ((i32)a[31], 0xAA);

        /* venenum liberationis 0xDD (legere post liberationem -
         * allocator noster, probatio nostra) */
        CREDO_VERUM (regio_liberare(regio, a));
        CREDO_AEQUALIS_I32 ((i32)a[ZEPHYRUM], 0xDD);

        regio_destruere(regio);
    }
}


/* ==================================================
 * PROBARE: reallocare
 * ================================================== */

interior vacuum
_sectio_septima (
    CredoContextus* c)
{
    Piscina* piscina;

    piscina = c->piscina;
    {
        Regio* regio = regio_generare(piscina);
           i8* a;
           i8* b;

        a = (i8*)regio_allocare(regio, 64);
        memset(a, 0x77, 64);

        /* contractio: idem monstrator */
        b = (i8*)regio_reallocare(regio, a, 32);
        CREDO_AEQUALIS_PTR ((vacuum*)b, (vacuum*)a);

        /* amplificatio: novus monstrator, contenta copiata */
        b = (i8*)regio_reallocare(regio, a, 256);
        CREDO_NON_NIHIL (b);
        CREDO_VERUM (b != a);
        CREDO_AEQUALIS_I32 ((i32)b[ZEPHYRUM], 0x77);
        CREDO_AEQUALIS_I32 ((i32)b[63], 0x77);

        /* NIHIL -> allocare */
        a = (i8*)regio_reallocare(regio, NIHIL, XVI);
        CREDO_NON_NIHIL (a);

        regio_destruere(regio);
    }
}


/* ==================================================
 * PROBARE: census
 * ================================================== */

interior vacuum
_sectio_octava (
    CredoContextus* c)
{
    Piscina* piscina;

    piscina = c->piscina;
    {
        Regio* regio = regio_generare(piscina);
           i8* a;
           i8* b;

        a = (i8*)regio_allocare(regio, 100);
        b = (i8*)regio_allocare(regio, 200);
        CREDO_NON_NIHIL (a);
        CREDO_NON_NIHIL (b);
        /* 100->112, 200->208 rotundata */
        CREDO_VERUM (regio_acervus_usus(regio) == 320UL);
        CREDO_VERUM (regio_acervus_apex(regio) == 320UL);
        CREDO_VERUM (regio_numerus_allocationum(regio) == II);

        regio_liberare(regio, a);
        CREDO_VERUM (regio_acervus_usus(regio) == 208UL);
        CREDO_VERUM (regio_acervus_apex(regio) == 320UL);
        CREDO_VERUM (regio_numerus_liberationum(regio) == I);

        regio_destruere(regio);
    }
}


/* ==================================================
 * PROBARE: partes datae, gradibus praestitae (M6 I.1, II.4)
 * ================================================== */

#define MB  ((memoriae_index)1048576UL)

/* LEX (M6 II.4): memoria scriptibilis est postquam regio eam DEDIT.
 * Pars quaeque gradibus I MB praestatur dum crescit, nihil ante.
 * Modo severo hospes POSIX paginas non praestitas vetat (ut Windows
 * semper): scriptio extra datum hic rueret. Octetus primus et ultimus
 * cuiusque dati scribuntur et releguntur, trans plures gradus. */
interior vacuum
_sectio_nona (
    CredoContextus* c)
{
    Regio* regio;

    regio_severitatem_ponere(VERUM);
    regio = regio_generare(c->piscina);
    CREDO_NON_NIHIL (regio);
    si (regio != NIHIL)
    {
         i8* globale;
         i8* stiva;
         i8* acervus;
         i8* loca[VI];
        s32  k;

        /* nihil ante praestitum */
        CREDO_VERUM (regio_praestita(regio) == ZEPHYRUM);
        CREDO_VERUM (regio_stiva_praestita(regio) == ZEPHYRUM);

        /* globalia: III MB et octetus -> IV gradus */
        globale = (i8*)regio_globalia_allocare(regio, III * MB + I, I);
        CREDO_NON_NIHIL (globale);
        CREDO_VERUM (regio_praestita(regio) == IV * MB);

        /* stiva: ad V MB exacte -> V gradus; minus petitum nihil
         * mutat (signum numquam recedit) */
        stiva = (i8*)regio_stiva_initium(regio);
        CREDO_VERUM (regio_stivam_praestare(regio, V * MB));
        CREDO_VERUM (regio_stiva_praestita(regio) == V * MB);
        CREDO_VERUM (regio_stivam_praestare(regio, MB));
        CREDO_VERUM (regio_stiva_praestita(regio) == V * MB);
        CREDO_VERUM (regio_praestita(regio) == IX * MB);
        /* ultra partem: recusatur */
        CREDO_FALSUM (regio_stivam_praestare(regio,
            regio_stiva_magnitudo_octetorum(regio) + I));

        /* acervus: II MB + caput XVI -> III gradus */
        acervus = (i8*)regio_allocare(regio, II * MB);
        CREDO_NON_NIHIL (acervus);
        CREDO_VERUM (regio_praestita(regio) == XII * MB);
        /* allocatio parva intra praestitum: nihil novi */
        CREDO_NON_NIHIL (regio_allocare(regio, 64));
        CREDO_VERUM (regio_praestita(regio) == XII * MB);

        si (globale != NIHIL && acervus != NIHIL)
        {
            loca[ZEPHYRUM]  = globale;
            loca[I]         = globale + III * MB;
            loca[II]        = stiva;
            loca[III]       = stiva + V * MB - I;
            loca[IV]        = acervus;
            loca[V]         = acervus + II * MB - I;

            per (k = ZEPHYRUM; k < VI; k++)
            {
                CREDO_VERUM (regio_continet(regio, loca[k]));
                *loca[k] = (i8)(0x31 + k);
            }
            per (k = ZEPHYRUM; k < VI; k++)
            {
                CREDO_AEQUALIS_I32 ((i32)*loca[k], (i32)(0x31 + k));
            }
        }

        regio_destruere(regio);
    }

    /* regio nova a zephyro incipit */
    regio = regio_generare(c->piscina);
    CREDO_NON_NIHIL (regio);
    si (regio != NIHIL)
    {
        CREDO_VERUM (regio_praestita(regio) == ZEPHYRUM);
        regio_destruere(regio);
    }
    regio_severitatem_ponere(FALSUM);
}


/* ==================================================
 * PROBARE: regio negata causam dicit (M6 I.1)
 * ================================================== */

/* UNA regio uno tempore: secunda, dum prima vivit, basim fixam
 * accipere nequit - NIHIL redditur, causa NOMINATUR, prima integra
 * manet. Post successum causa vacua est. */
interior vacuum
_sectio_decima (
    CredoContextus* c)
{
    Regio* prima;
    Regio* secunda;
       i8* globale;
       i8* acervus;

    prima = regio_generare(c->piscina);
    CREDO_NON_NIHIL (prima);
    si (prima == NIHIL)
    {
        /* etiam hic causa dicenda est, numquam silentium */
        CREDO_VERUM (regio_causa_ultima()[ZEPHYRUM] != '\0');
        redde;
    }
    CREDO_VERUM (regio_causa_ultima()[ZEPHYRUM] == '\0');

    secunda = regio_generare(c->piscina);
    CREDO_NIHIL (secunda);
    CREDO_VERUM (strstr(regio_causa_ultima(), "basis aliena")
        != NIHIL);
    CREDO_VERUM (strstr(regio_causa_ultima(), "0x300000000000")
        != NIHIL);

    /* prima integra: dat et scriptibilis est in utraque parte */
    globale = (i8*)regio_globalia_allocare(prima, XVI, XVI);
    acervus = (i8*)regio_allocare(prima, 4096);
    CREDO_NON_NIHIL (globale);
    CREDO_NON_NIHIL (acervus);
    si (globale != NIHIL && acervus != NIHIL)
    {
        globale[ZEPHYRUM]  = 0x4D;
        acervus[4095]      = 0x4E;
        CREDO_AEQUALIS_I32 ((i32)globale[ZEPHYRUM], 0x4D);
        CREDO_AEQUALIS_I32 ((i32)acervus[4095], 0x4E);
    }

    regio_destruere(prima);

    /* post destructionem iterum datur, causa iterum vacua */
    prima = regio_generare(c->piscina);
    CREDO_NON_NIHIL (prima);
    CREDO_VERUM (regio_causa_ultima()[ZEPHYRUM] == '\0');
    regio_destruere(prima);
}


/* ==================================================
 * PROBARE: praestatio recusata - limes positus (M6 II.4)
 * ================================================== */

/* Limes praestandi (octeti toti) viam recusationis in omni hospite
 * aperit: acervus NIHIL reddit (malloc programmatis NULL), globalia
 * NIHIL, stiva FALSUM; causa limitem NOMINAT; data priora integra
 * manent; limite sublato eadem petitio datur. */
interior vacuum
_sectio_undecima (
    CredoContextus* c)
{
    Regio* regio;
       i8* parvum;
       i8* magnum;

    regio = regio_generare(c->piscina);
    CREDO_NON_NIHIL (regio);
    si (regio == NIHIL)
    {
        redde;
    }
    regio_limitem_praestandi_ponere(regio, IV * MB);

    /* I MB + caput -> II gradus: intra limitem */
    parvum = (i8*)regio_allocare(regio, MB);
    CREDO_NON_NIHIL (parvum);
    CREDO_VERUM (regio_praestita(regio) == II * MB);
    si (parvum != NIHIL)
    {
        memset(parvum, 0x61, (size_t)MB);
    }

    /* VIII MB: ultra limitem - NIHIL, causa nominat */
    magnum = (i8*)regio_allocare(regio, VIII * MB);
    CREDO_NIHIL (magnum);
    CREDO_VERUM (strstr(regio_causa_ultima(), "limes") != NIHIL);
    CREDO_VERUM (strstr(regio_causa_ultima(), "acerv") != NIHIL);
    /* nihil partim praestitum, census intactus */
    CREDO_VERUM (regio_praestita(regio) == II * MB);
    CREDO_VERUM (regio_numerus_allocationum(regio) == I);

    CREDO_NIHIL (regio_globalia_allocare(regio, VIII * MB, I));
    CREDO_VERUM (strstr(regio_causa_ultima(), "global") != NIHIL);
    CREDO_VERUM (regio_globalia_usus(regio) == ZEPHYRUM);
    CREDO_FALSUM (regio_stivam_praestare(regio, VIII * MB));
    CREDO_VERUM (strstr(regio_causa_ultima(), "stiv") != NIHIL);
    CREDO_VERUM (regio_praestita(regio) == II * MB);

    /* data priora integra; petitio quae capit adhuc datur */
    si (parvum != NIHIL)
    {
        CREDO_AEQUALIS_I32 ((i32)parvum[ZEPHYRUM], 0x61);
        CREDO_AEQUALIS_I32 ((i32)parvum[MB - I], 0x61);
    }
    CREDO_NON_NIHIL (regio_allocare(regio, 4096));
    CREDO_NON_NIHIL (regio_globalia_allocare(regio, 4096, XVI));
    CREDO_VERUM (regio_praestita(regio) == III * MB);

    /* limite sublato eadem petitio datur */
    regio_limitem_praestandi_ponere(regio, ZEPHYRUM);
    magnum = (i8*)regio_allocare(regio, VIII * MB);
    CREDO_NON_NIHIL (magnum);
    si (magnum != NIHIL)
    {
        magnum[ZEPHYRUM]       = 0x62;
        magnum[VIII * MB - I]  = 0x63;
        CREDO_AEQUALIS_I32 ((i32)magnum[VIII * MB - I], 0x63);
    }

    regio_destruere(regio);
}


#ifdef _WIN32


/* ==================================================
 * PROBARE: praestatio a SYSTEMATE recusata (Windows; M6 II.4)
 * ================================================== */

/* Limes memoriae processus per obiectum operis (Job): VirtualAlloc
 * MEM_COMMIT vere recusat (error 1455 mensus). Acervus NIHIL reddit,
 * causa numerum fert, data priora scriptibilia manent. Limes post
 * probationem tollitur. Limes CXXVIII MB: sub tecto memoriae quod
 * credo sectioni ponit (CCLVI MiB). */
interior vacuum
_sectio_systematis (
    CredoContextus* c)
{
    JOBOBJECT_EXTENDED_LIMIT_INFORMATION  limites;
                                  HANDLE  opus;
                                   Regio* regio;
                                      i8* primum = NIHIL;
                                      i8* datum = NIHIL;
                                     s32  k;

    opus = CreateJobObjectA(NIHIL, NIHIL);
    CREDO_VERUM (opus != NIHIL);
    memset(&limites, ZEPHYRUM, magnitudo(limites));
    limites.BasicLimitInformation.LimitFlags =
        JOB_OBJECT_LIMIT_PROCESS_MEMORY;
    limites.ProcessMemoryLimit = (SIZE_T)(128UL * 1048576UL);
    CREDO_VERUM (SetInformationJobObject(opus,
        JobObjectExtendedLimitInformation, &limites,
        (DWORD)magnitudo(limites)));
    CREDO_VERUM (AssignProcessToJobObject(opus, GetCurrentProcess()));

    regio = regio_generare(c->piscina);
    CREDO_NON_NIHIL (regio);
    si (regio != NIHIL)
    {
        per (k = ZEPHYRUM; k < LXIV; k++)
        {
            datum = (i8*)regio_allocare(regio, XVI * MB);
            si (datum == NIHIL)
            {
                frange;
            }
            si (primum == NIHIL)
            {
                primum = datum;
            }
        }
        CREDO_NIHIL (datum);
        CREDO_VERUM (k > ZEPHYRUM && k < LXIV);
        CREDO_VERUM (strstr(regio_causa_ultima(), "1455") != NIHIL);
        si (primum != NIHIL)
        {
            primum[ZEPHYRUM]        = 0x71;
            primum[XVI * MB - I]    = 0x72;
            CREDO_AEQUALIS_I32 ((i32)primum[XVI * MB - I], 0x72);
        }
        regio_destruere(regio);
    }

    limites.BasicLimitInformation.LimitFlags = ZEPHYRUM;
    CREDO_VERUM (SetInformationJobObject(opus,
        JobObjectExtendedLimitInformation, &limites,
        (DWORD)magnitudo(limites)));
}
#endif /* _WIN32 */

hic_manens constans CredoSectio SECTIONES[] = {
    { "vitam + basim fixam", _sectio_prima, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "globalia", _sectio_secunda, NIHIL, NIHIL, NIHIL, NIHIL },
    { "stivam", _sectio_tertia, NIHIL, NIHIL, NIHIL, NIHIL },
    { "acervum", _sectio_quarta, NIHIL, NIHIL, NIHIL, NIHIL },
    { "validitatem liberationis", _sectio_quinta, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "custodiam (venenum)", _sectio_sexta, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "reallocare", _sectio_septima, NIHIL, NIHIL, NIHIL, NIHIL },
    { "censum", _sectio_octava, NIHIL, NIHIL, NIHIL, NIHIL },
    { "partes datas gradibus", _sectio_nona, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "regionem negatam cum causa", _sectio_decima, NIHIL, NIHIL,
        NIHIL, NIHIL },
    { "praestationem recusatam (limes)", _sectio_undecima, NIHIL,
        NIHIL, NIHIL, NIHIL },
#ifdef _WIN32
    { "praestationem a systemate recusatam", _sectio_systematis,
        NIHIL, NIHIL, NIHIL, NIHIL },
#endif
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("officina_regio", SECTIONES);
}
