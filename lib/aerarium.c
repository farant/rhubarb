/* aerarium.c - AERARIUM: clavis aerarii sub phrasi (aerarium-plan
 * T1), secretum unum sub clave aerarii (T2), aerarium in disco (T3).
 * Forma in aerarium.h.
 *
 * Omnes capsae secretae (clavis phrasis, copia clavis aerarii, clavis
 * secreti) per _purgare ante reditum nullae fiunt. */
#include "postulata_posix.h"
#include "aerarium.h"
#include "aead.h"
#include "argon2id.h"
#include "filum.h"
#include "iter_directoria.h"
#include "moneta.h"
#include "piscina.h"
#include "sigillum.h"
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#define FORMA_PRIMA        I
#define GENUS_CLAUSTRI     I

#define LOCUS_FORMAE       VIII
#define LOCUS_GENERIS      XII
#define LOCUS_SALIS        XVI
#define LOCUS_MEMORIAE     XLVIII
#define LOCUS_TRANSITUS    LII
#define LOCUS_LANARUM      LVI
#define LOCUS_IMPLETIONIS  LX
#define LOCUS_SIGNI        (AERARIUM_CLAUSTRI_CAPUT + AERARIUM_CLAVIS)

/* secretum (genus II) */
#define GENUS_SECRETI           II
#define LOCUS_MENSURAE_SECRETI  XLVIII
#define LOCUS_MENSURAE_TITULI   LII
#define LOCUS_TITULI            LVI
#define LOCUS_CAUDAE            CXX
#define SIGNACULUM_CLAVIS       "aerarium/secretum/1:"
#define SIGNACULUM_CLAVIS_N     XX

hic_manens constans character SIGNUM_MAGICUM[] = "AERARIUM";

/* purgatio quam compilator tollere nequit (monstrator volatilis) */
interior vacuum
_purgare (
    vacuum* locus,
       i32  n)
{
    volatilis i8* o = (volatilis i8*)locus;
             i32  k;

    per (k = ZEPHYRUM; k < n; k++)
    {
        o[k] = ZEPHYRUM;
    }
}

interior vacuum
_numerum_ponere (
     i8* locus,
    i32  valor)
{
    locus[ZEPHYRUM]  = (i8)((valor >> XXIV) & 0xff);
    locus[I]         = (i8)((valor >> XVI) & 0xff);
    locus[II]        = (i8)((valor >> VIII) & 0xff);
    locus[III]       = (i8)(valor & 0xff);
}

interior i32
_numerum_legere (
    constans i8* locus)
{
    redde ((i32)locus[ZEPHYRUM] << XXIV) | ((i32)locus[I] << XVI)
        | ((i32)locus[II] << VIII) | (i32)locus[III];
}

/* fines LECTORIS (et scriptoris nuclei): ante ullam allocationem */
interior b32
_fines_boni (
    i32 memoria,
    i32 transitus,
    i32 lanae)
{
    redde memoria >= AERARIUM_ARGON2ID_MEMORIA_MINIMA
        && memoria <= AERARIUM_ARGON2ID_MEMORIA_MAXIMA
        && transitus >= I
        && transitus <= AERARIUM_ARGON2ID_TRANSITUS_MAXIMI
        && lanae >= I && lanae <= AERARIUM_ARGON2ID_LANAE_MAXIMAE;
}

/* clavis ex phrasi et sale; piscina PROPRIA brevis (memoria Argon2id
 * post opus redditur) */
interior b32
_clavem_derivare (
    constans i8* phrasis,
            i32  phrasis_n,
    constans i8* sal,
            i32  memoria,
            i32  transitus,
            i32  lanae,
             i8* clavis)
{
    Argon2idParametri  par;
              Piscina* p;
                  b32  bene;

    p = piscina_generare_dynamicum("aerarium_argon2id",
        (memoriae_index)memoria * MXXIV + MXXIV * MXXIV);
    si (!p)
    {
        redde FALSUM;
    }
    memset(&par, ZEPHYRUM, magnitudo(par));
    par.t_cost      = transitus;
    par.m_cost_kib  = memoria;
    par.lanae       = lanae;
    par.longitudo   = AERARIUM_CLAVIS;
    bene = argon2id_computare(&par, phrasis, phrasis_n, sal,
        AERARIUM_SAL, clavis, p);
    piscina_destruere(p);
    redde bene;
}

b32
aerarium_claustrum_sigillare_cum (
    constans i8* clavis_aerarii,
    constans i8* phrasis,
            i32  phrasis_n,
    constans i8* sal,
            i32  memoria,
            i32  transitus,
             i8* exitus)
{
    i8 clavis[AERARIUM_CLAVIS];
    i8 vector[AEAD_VECTOR];

    si (!exitus)
    {
        redde FALSUM;
    }
    memset(exitus, ZEPHYRUM, AERARIUM_CLAUSTRUM_MENSURA);
    si (   !clavis_aerarii || !phrasis || !sal
        || phrasis_n < AERARIUM_PHRASIS_MINIMA
        || !_fines_boni(memoria, transitus,
               AERARIUM_ARGON2ID_LANAE))
    {
        redde FALSUM;
    }

    memcpy(exitus, SIGNUM_MAGICUM, VIII);
    _numerum_ponere(exitus + LOCUS_FORMAE, FORMA_PRIMA);
    _numerum_ponere(exitus + LOCUS_GENERIS, GENUS_CLAUSTRI);
    memcpy(exitus + LOCUS_SALIS, sal, AERARIUM_SAL);
    _numerum_ponere(exitus + LOCUS_MEMORIAE, memoria);
    _numerum_ponere(exitus + LOCUS_TRANSITUS, transitus);
    _numerum_ponere(exitus + LOCUS_LANARUM, AERARIUM_ARGON2ID_LANAE);

    si (!_clavem_derivare(phrasis, phrasis_n, sal, memoria,
            transitus, AERARIUM_ARGON2ID_LANAE, clavis))
    {
        _purgare(clavis, AERARIUM_CLAVIS);
        memset(exitus, ZEPHYRUM, AERARIUM_CLAUSTRUM_MENSURA);
        redde FALSUM;
    }
    memset(vector, ZEPHYRUM, magnitudo(vector));
    memcpy(exitus + AERARIUM_CLAUSTRI_CAPUT, clavis_aerarii,
        AERARIUM_CLAVIS);
    aead_sigillare(clavis, vector, exitus, AERARIUM_CLAUSTRI_CAPUT,
        exitus + AERARIUM_CLAUSTRI_CAPUT, AERARIUM_CLAVIS,
        exitus + LOCUS_SIGNI);
    _purgare(clavis, AERARIUM_CLAVIS);
    redde VERUM;
}

b32
aerarium_claustrum_sigillare (
    constans i8* clavis_aerarii,
    constans i8* phrasis,
            i32  phrasis_n,
             i8* exitus)
{
     i8 sal[AERARIUM_SAL];

    si (!exitus)
    {
        redde FALSUM;
    }
    si (!moneta_octeti_fortuiti(sal, AERARIUM_SAL))
    {
        memset(exitus, ZEPHYRUM, AERARIUM_CLAUSTRUM_MENSURA);
        redde FALSUM;
    }
    redde aerarium_claustrum_sigillare_cum(clavis_aerarii, phrasis,
        phrasis_n, sal, AERARIUM_ARGON2ID_MEMORIA,
        AERARIUM_ARGON2ID_TRANSITUS, exitus);
}

b32
aerarium_claustrum_aperire (
    constans i8* claustrum,
            i32  mensura,
    constans i8* phrasis,
            i32  phrasis_n,
             i8* clavis_aerarii)
{
     i8 clavis[AERARIUM_CLAVIS];
     i8 corpus[AERARIUM_CLAVIS];
     i8 vector[AEAD_VECTOR];
    i32 memoria;
    i32 transitus;
    i32 lanae;
    i32 k;
    b32 bene;

    si (!clavis_aerarii)
    {
        redde FALSUM;
    }
    memset(clavis_aerarii, ZEPHYRUM, AERARIUM_CLAVIS);
    si (   !claustrum || !phrasis
        || mensura != AERARIUM_CLAUSTRUM_MENSURA
        || memcmp(claustrum, SIGNUM_MAGICUM, VIII) != ZEPHYRUM
        || _numerum_legere(claustrum + LOCUS_FORMAE) != FORMA_PRIMA
        || _numerum_legere(claustrum + LOCUS_GENERIS) != GENUS_CLAUSTRI)
    {
        redde FALSUM;
    }
    memoria    = _numerum_legere(claustrum + LOCUS_MEMORIAE);
    transitus  = _numerum_legere(claustrum + LOCUS_TRANSITUS);
    lanae      = _numerum_legere(claustrum + LOCUS_LANARUM);
    si (!_fines_boni(memoria, transitus, lanae))
    {
        redde FALSUM;
    }
    per (k = LOCUS_IMPLETIONIS; k < AERARIUM_CLAUSTRI_CAPUT; k++)
    {
        si (claustrum[k] != ZEPHYRUM)
        {
            redde FALSUM;
        }
    }

    si (!_clavem_derivare(phrasis, phrasis_n, claustrum + LOCUS_SALIS,
            memoria, transitus, lanae, clavis))
    {
        _purgare(clavis, AERARIUM_CLAVIS);
        redde FALSUM;
    }
    memset(vector, ZEPHYRUM, magnitudo(vector));
    memcpy(corpus, claustrum + AERARIUM_CLAUSTRI_CAPUT,
        AERARIUM_CLAVIS);
    bene = aead_aperire(clavis, vector, claustrum,
        AERARIUM_CLAUSTRI_CAPUT, corpus, AERARIUM_CLAVIS,
        claustrum + LOCUS_SIGNI);
    si (bene)
    {
        memcpy(clavis_aerarii, corpus, AERARIUM_CLAVIS);
    }
    _purgare(clavis, AERARIUM_CLAVIS);
    _purgare(corpus, AERARIUM_CLAVIS);
    redde bene;
}

b32
aerarium_titulus_validus (
    chorda titulus)
{
    i32 k;
     i8 c;

    si (   !titulus.datum || titulus.mensura < I
        || titulus.mensura > AERARIUM_TITULUS_MAXIMUS
        || titulus.datum[ZEPHYRUM] == '.'
        || titulus.datum[ZEPHYRUM] == '-')
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < titulus.mensura; k++)
    {
        c = titulus.datum[k];
        si (!(   (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9')
              || c == '.' || c == '_' || c == '-'))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

/* clavis secreti = HMAC-SHA256(clavis aerarii, signaculum + sal) */
interior vacuum
_clavem_secreti (
    constans i8* clavis_aerarii,
    constans i8* sal,
             i8* clavis)
{
    Sigillum sigillum;
          i8 nuntius[SIGNACULUM_CLAVIS_N + AERARIUM_SAL];

    memcpy(nuntius, SIGNACULUM_CLAVIS, SIGNACULUM_CLAVIS_N);
    memcpy(nuntius + SIGNACULUM_CLAVIS_N, sal, AERARIUM_SAL);
    sigillum = sigillum_hmac(clavis_aerarii, AERARIUM_CLAVIS, nuntius,
        magnitudo(nuntius));
    memcpy(clavis, sigillum.octeti, AERARIUM_CLAVIS);
    _purgare(&sigillum, (i32)magnitudo(sigillum));
}

chorda
aerarium_secretum_sigillare_cum (
    constans i8* clavis_aerarii,
         chorda  titulus,
    constans i8* secretum,
            i32  n,
    constans i8* sal,
        Piscina* p)
{
    chorda  fructus;
        i8  clavis[AERARIUM_CLAVIS];
        i8  vector[AEAD_VECTOR];
        i8* o;

    fructus.datum    = NIHIL;
    fructus.mensura  = ZEPHYRUM;
    si (   !clavis_aerarii || !secretum || !sal || !p || n < I
        || n > AERARIUM_SECRETUM_MAXIMUM
        || !aerarium_titulus_validus(titulus))
    {
        redde fructus;
    }
    o = (i8*)piscina_conari_allocare(p,
        (memoriae_index)(AERARIUM_SECRETI_CAPUT + n + AERARIUM_SIGNUM));
    si (!o)
    {
        redde fructus;
    }
    memset(o, ZEPHYRUM, AERARIUM_SECRETI_CAPUT);
    memcpy(o, SIGNUM_MAGICUM, VIII);
    _numerum_ponere(o + LOCUS_FORMAE, FORMA_PRIMA);
    _numerum_ponere(o + LOCUS_GENERIS, GENUS_SECRETI);
    memcpy(o + LOCUS_SALIS, sal, AERARIUM_SAL);
    _numerum_ponere(o + LOCUS_MENSURAE_SECRETI, n);
    _numerum_ponere(o + LOCUS_MENSURAE_TITULI, titulus.mensura);
    memcpy(o + LOCUS_TITULI, titulus.datum, titulus.mensura);
    memcpy(o + AERARIUM_SECRETI_CAPUT, secretum, n);

    _clavem_secreti(clavis_aerarii, sal, clavis);
    memset(vector, ZEPHYRUM, magnitudo(vector));
    aead_sigillare(clavis, vector, o, AERARIUM_SECRETI_CAPUT,
        o + AERARIUM_SECRETI_CAPUT, n,
        o + AERARIUM_SECRETI_CAPUT + n);
    _purgare(clavis, AERARIUM_CLAVIS);
    fructus.datum    = o;
    fructus.mensura  = AERARIUM_SECRETI_CAPUT + n + AERARIUM_SIGNUM;
    redde fructus;
}

chorda
aerarium_secretum_sigillare (
    constans i8* clavis_aerarii,
         chorda  titulus,
    constans i8* secretum,
            i32  n,
        Piscina* p)
{
    chorda vacua;
        i8 sal[AERARIUM_SAL];

    si (!moneta_octeti_fortuiti(sal, AERARIUM_SAL))
    {
        vacua.datum    = NIHIL;
        vacua.mensura  = ZEPHYRUM;
        redde vacua;
    }
    redde aerarium_secretum_sigillare_cum(clavis_aerarii, titulus,
        secretum, n, sal, p);
}

b32
aerarium_secretum_aperire (
    constans i8* clavis_aerarii,
         chorda  titulus_exspectatus,
         chorda  sigillatum,
             i8* exitus,
            i32  capacitas,
            i32* n)
{
    constans i8* caput = sigillatum.datum;
             i8  clavis[AERARIUM_CLAVIS];
             i8  vector[AEAD_VECTOR];
            i32  mensura;
            i32  tituli_n;
            i32  k;
            b32  bene;

    si (n)
    {
        *n = ZEPHYRUM;
    }
    si (exitus && capacitas > ZEPHYRUM)
    {
        memset(exitus, ZEPHYRUM, capacitas);
    }
    si (   !clavis_aerarii || !exitus || !n || !caput
        || sigillatum.mensura < AERARIUM_SECRETI_CAPUT
        || !aerarium_titulus_validus(titulus_exspectatus)
        || memcmp(caput, SIGNUM_MAGICUM, VIII)    != ZEPHYRUM
        || _numerum_legere(caput + LOCUS_FORMAE)  != FORMA_PRIMA
        || _numerum_legere(caput + LOCUS_GENERIS) != GENUS_SECRETI)
    {
        redde FALSUM;
    }
    mensura   = _numerum_legere(caput + LOCUS_MENSURAE_SECRETI);
    tituli_n  = _numerum_legere(caput + LOCUS_MENSURAE_TITULI);
    si (   mensura < I || mensura > AERARIUM_SECRETUM_MAXIMUM
        || sigillatum.mensura
               != AERARIUM_SECRETI_CAPUT + mensura + AERARIUM_SIGNUM
        || tituli_n != titulus_exspectatus.mensura
        || memcmp(caput + LOCUS_TITULI, titulus_exspectatus.datum,
               tituli_n) != ZEPHYRUM)
    {
        redde FALSUM;
    }
    per (k = LOCUS_TITULI + tituli_n; k < AERARIUM_SECRETI_CAPUT; k++)
    {
        si (caput[k] != ZEPHYRUM)
        {
            redde FALSUM;
        }
    }
    si (capacitas < mensura)
    {
        redde FALSUM;
    }

    _clavem_secreti(clavis_aerarii, caput + LOCUS_SALIS, clavis);
    memset(vector, ZEPHYRUM, magnitudo(vector));
    memcpy(exitus, caput + AERARIUM_SECRETI_CAPUT, mensura);
    bene = aead_aperire(clavis, vector, caput, AERARIUM_SECRETI_CAPUT,
        exitus, mensura, caput + AERARIUM_SECRETI_CAPUT + mensura);
    _purgare(clavis, AERARIUM_CLAVIS);
    si (!bene)
    {
        _purgare(exitus, capacitas);
        redde FALSUM;
    }
    *n = mensura;
    redde VERUM;
}


/* ==================================================
 * aerarium in disco (T3)
 * ================================================== */

#define VIA_MAXIMA        MXXIV
#define SUFFIXUM_SECRETI  ".secretum"
#define SUFFIXUM_N        IX
#define PLAGULA_MINIMA \
    (AERARIUM_SECRETI_CAPUT + I + AERARIUM_SIGNUM)
#define PLAGULA_MAXIMA \
    (AERARIUM_SECRETI_CAPUT + AERARIUM_SECRETUM_MAXIMUM \
        + AERARIUM_SIGNUM)

constans character*
aerarium_exitus_nomen (
    AerariumExitus exitus)
{
    commutatio (exitus)
    {
        casus AERARIUM_BENE:
            redde "bene";
        casus AERARIUM_ABEST:
            redde "abest";
        casus AERARIUM_IAM_ADEST:
            redde "iam adest";
        casus AERARIUM_PHRASIS:
            redde "phrasis falsa aut claustrum laesum";
        casus AERARIUM_PHRASIS_BREVIS:
            redde "phrasis brevior duodecim characteribus";
        casus AERARIUM_LAESUM:
            redde "filum laesum aut alienum";
        casus AERARIUM_MODUS:
            redde "modus latior, dominus alienus aut nexus";
        casus AERARIUM_TITULUS:
            redde "titulus invalidus";
        casus AERARIUM_MENSURA:
            redde "mensura secreti aut capsae mala";
        casus AERARIUM_SYSTEMA:
            redde "defectus systematis";
        ordinarius:
            frange;
    }
    redde "exitus ignotus";
}

/* status introitus IPSIUS (nexus non sequitur); FALSUM si abest aut
 * legi nequit */
interior b32
_status_ipsius (
    constans character* via,
        structura stat* st)
{
    /* <tolera codex="CANALIS_PRAETERITUS" (>aerarium: status NEXUS
     * ipsius requiritur (filum_status nexum sequitur) */
    redde lstat(via, st) == ZEPHYRUM;
}

/* directorium aerarii: adest, directorium verum (non nexus), 0700,
 * usoris ipsius */
interior AerariumExitus
_radicem_probare (
    constans character* radix)
{
    structura stat st;

    si (   !radix || radix[ZEPHYRUM] == '\0'
        || strlen(radix) + AERARIUM_TITULUS_MAXIMUS + XXXII
               > VIA_MAXIMA)
    {
        redde AERARIUM_SYSTEMA;
    }
    si (!_status_ipsius(radix, &st))
    {
        redde errno == ENOENT ? AERARIUM_ABEST : AERARIUM_SYSTEMA;
    }
    si (   !S_ISDIR(st.st_mode) || (st.st_mode & 077) != ZEPHYRUM
        || st.st_uid != geteuid())
    {
        redde AERARIUM_MODUS;
    }
    redde AERARIUM_BENE;
}

interior vacuum
_viam_claustri (
              character* via,
     constans character* radix)
{
    sprintf(via, "%s/claustrum", radix);
}

/* titulus IAM validus (I..LXIV characteres tuti) */
interior vacuum
_viam_secreti (
              character* via,
     constans character* radix,
                 chorda  titulus)
{
    sprintf(via, "%s/%.*s" SUFFIXUM_SECRETI, radix,
        (integer)titulus.mensura, (constans character*)titulus.datum);
}

/* filum sigillatum totum legere (plagulae sigillatae secreta non
 * sunt, sed modus et genus fili hic PROBANTUR, ergo lectio cruda) */
interior AerariumExitus
_legere (
    constans character* via,
                    i8* capsa,
                   i32  capacitas,
                   i32* n)
{
    structura stat st;
          integer fd;
              i32 lecta = ZEPHYRUM;

    *n = ZEPHYRUM;
    /* <tolera codex="CANALIS_PRAETERITUS" (>filum aerarii: O_NOFOLLOW
     * et fstat modi in eodem descriptore, extra librum consulto */
    fd = open(via, O_RDONLY | O_NOFOLLOW);
    si (fd < ZEPHYRUM)
    {
        si (errno == ENOENT)
        {
            redde AERARIUM_ABEST;
        }
        /* O_NOFOLLOW nexum recusavit? */
        redde (_status_ipsius(via, &st) && S_ISLNK(st.st_mode))
            ? AERARIUM_MODUS : AERARIUM_SYSTEMA;
    }
    si (   fstat(fd, &st)     != ZEPHYRUM || !S_ISREG(st.st_mode)
        || (st.st_mode & 077) != ZEPHYRUM || st.st_uid != geteuid())
    {
        close(fd);
        redde AERARIUM_MODUS;
    }
    dum (lecta < capacitas)
    {
        ssize_t r = read(fd, capsa + lecta,
            (size_t)(capacitas - lecta));

        si (r <= ZEPHYRUM)
        {
            frange;
        }
        lecta += (i32)r;
    }
    close(fd);
    /* mensura mala (vacuum, longius capsa) hic cadit */
    si ((off_t)lecta != st.st_size)
    {
        redde AERARIUM_LAESUM;
    }
    *n = lecta;
    redde AERARIUM_BENE;
}

/* directorium post rename/link/unlink firmare (optimus conatus) */
interior vacuum
_radicem_firmare (
    constans character* radix)
{
    /* <tolera codex="CANALIS_PRAETERITUS" (>directorium aerarii ad
     * fsync solum aperitur, nihil legitur */
    integer fd = open(radix, O_RDONLY);

    si (fd >= ZEPHYRUM)
    {
        (vacuum)fsync(fd);
        close(fd);
    }
}

/* filum sigillatum scribere: <via>.novum (0600, O_EXCL | O_NOFOLLOW),
 * fsync, deinde rename (substituere) aut link (filum vetus numquam
 * superscribitur: IAM_ADEST - link ipse iudex est, sine inspectione
 * praevia quae cursum pateretur) */
interior AerariumExitus
_scribere (
    constans character* radix,
    constans character* via,
           constans i8* data,
                   i32  n,
                   b32  substituere)
{
         character nova[VIA_MAXIMA + VIII];
           integer fd;
               i32 scripta = ZEPHYRUM;
               b32 bene;
    AerariumExitus exitus = AERARIUM_BENE;

    sprintf(nova, "%s.novum", via);
    /* fragmentum ruinae prioris: filum vetus 'via' integrum manet */
    (vacuum)filum_delere(nova);
    /* <tolera codex="CANALIS_PRAETERITUS" (>filum aerarii: 0600 ab
     * ortu, O_EXCL | O_NOFOLLOW, extra librum consulto */
    fd = open(nova, O_WRONLY | O_CREAT | O_EXCL | O_NOFOLLOW, 0600);
    si (fd < ZEPHYRUM)
    {
        redde AERARIUM_SYSTEMA;
    }
    dum (scripta < n)
    {
        ssize_t w = write(fd, data + scripta, (size_t)(n - scripta));

        si (w <= ZEPHYRUM)
        {
            frange;
        }
        scripta += (i32)w;
    }
    bene = scripta == n && fsync(fd) == ZEPHYRUM;
    close(fd);
    si (!bene)
    {
        (vacuum)filum_delere(nova);
        redde AERARIUM_SYSTEMA;
    }
    si (substituere)
    {
        /* <tolera codex="SCRIPTURA_PRAETERITA" (>filum aerarii: rename
         * atomicum super filum vetus, extra librum consulto */
        si (rename(nova, via) != ZEPHYRUM)
        {
            exitus = AERARIUM_SYSTEMA;
        }
    }
    alioquin
    {
        /* <tolera codex="SCRIPTURA_PRAETERITA" (>filum aerarii: link
         * atomice recusat si 'via' iam adest, extra librum consulto */
        si (link(nova, via) != ZEPHYRUM)
        {
            exitus = errno == EEXIST ? AERARIUM_IAM_ADEST
                : AERARIUM_SYSTEMA;
        }
    }
    si (exitus != AERARIUM_BENE || !substituere)
    {
        (vacuum)filum_delere(nova);
    }
    _radicem_firmare(radix);
    redde exitus;
}

AerariumExitus
aerarium_condere (
     constans character* radix,
            constans i8* phrasis,
                    i32  phrasis_n)
{
         character via[VIA_MAXIMA];
                i8 clavis[AERARIUM_CLAVIS];
                i8 claustrum[AERARIUM_CLAUSTRUM_MENSURA];
    AerariumExitus exitus;

    si (!radix || !phrasis)
    {
        redde AERARIUM_SYSTEMA;
    }
    si (phrasis_n < AERARIUM_PHRASIS_MINIMA)
    {
        redde AERARIUM_PHRASIS_BREVIS;
    }
    exitus = _radicem_probare(radix);
    si (exitus == AERARIUM_ABEST)
    {
        si (!filum_directorium_creare_cum_modo(radix, 0700))
        {
            redde AERARIUM_SYSTEMA;
        }
        exitus = _radicem_probare(radix);
    }
    si (exitus != AERARIUM_BENE)
    {
        redde exitus;
    }
    _viam_claustri(via, radix);
    si (   !moneta_octeti_fortuiti(clavis, AERARIUM_CLAVIS)
        || !aerarium_claustrum_sigillare(clavis, phrasis, phrasis_n,
               claustrum))
    {
        _purgare(clavis, AERARIUM_CLAVIS);
        redde AERARIUM_SYSTEMA;
    }
    _purgare(clavis, AERARIUM_CLAVIS);
    redde _scribere(radix, via, claustrum, AERARIUM_CLAUSTRUM_MENSURA,
        FALSUM);
}

AerariumExitus
aerarium_reserare (
     constans character* radix,
            constans i8* phrasis,
                    i32  phrasis_n,
                     i8* clavis_aerarii)
{
         character via[VIA_MAXIMA];
                i8 claustrum[AERARIUM_CLAUSTRUM_MENSURA];
               i32 n;
    AerariumExitus exitus;

    si (!clavis_aerarii)
    {
        redde AERARIUM_SYSTEMA;
    }
    memset(clavis_aerarii, ZEPHYRUM, AERARIUM_CLAVIS);
    si (!phrasis)
    {
        redde AERARIUM_SYSTEMA;
    }
    exitus = _radicem_probare(radix);
    si (exitus != AERARIUM_BENE)
    {
        redde exitus;
    }
    _viam_claustri(via, radix);
    exitus = _legere(via, claustrum, AERARIUM_CLAUSTRUM_MENSURA, &n);
    si (exitus != AERARIUM_BENE)
    {
        redde exitus;
    }
    si (n != AERARIUM_CLAUSTRUM_MENSURA)
    {
        redde AERARIUM_LAESUM;
    }
    redde aerarium_claustrum_aperire(claustrum, n, phrasis, phrasis_n,
        clavis_aerarii) ? AERARIUM_BENE : AERARIUM_PHRASIS;
}

AerariumExitus
aerarium_ponere (
    constans character* radix,
            constans i8* clavis_aerarii,
                 chorda  titulus,
            constans i8* secretum,
                    i32  n,
                    b32  renovare)
{
         character  via[VIA_MAXIMA];
           Piscina* p;
            chorda  sigillatum;
    AerariumExitus  exitus;

    si (!clavis_aerarii || !secretum)
    {
        redde AERARIUM_SYSTEMA;
    }
    si (!aerarium_titulus_validus(titulus))
    {
        redde AERARIUM_TITULUS;
    }
    si (n < I || n > AERARIUM_SECRETUM_MAXIMUM)
    {
        redde AERARIUM_MENSURA;
    }
    exitus = _radicem_probare(radix);
    si (exitus != AERARIUM_BENE)
    {
        redde exitus;
    }
    _viam_secreti(via, radix, titulus);
    p = piscina_generare_dynamicum("aerarium_ponere",
        (memoriae_index)PLAGULA_MAXIMA + MXXIV);
    si (!p)
    {
        redde AERARIUM_SYSTEMA;
    }
    sigillatum = aerarium_secretum_sigillare(clavis_aerarii, titulus,
        secretum, n, p);
    exitus = sigillatum.mensura == ZEPHYRUM ? AERARIUM_SYSTEMA
        : _scribere(radix, via, sigillatum.datum, sigillatum.mensura,
              renovare);
    piscina_destruere(p);
    redde exitus;
}

AerariumExitus
aerarium_capere (
    constans character* radix,
            constans i8* clavis_aerarii,
                 chorda  titulus,
                     i8* exitus,
                    i32  capacitas,
                    i32* n)
{
         character  via[VIA_MAXIMA];
           Piscina* p;
            chorda  sigillatum;
    AerariumExitus  status;

    si (n)
    {
        *n = ZEPHYRUM;
    }
    si (exitus && capacitas > ZEPHYRUM)
    {
        memset(exitus, ZEPHYRUM, capacitas);
    }
    si (!clavis_aerarii || !exitus || !n)
    {
        redde AERARIUM_SYSTEMA;
    }
    si (!aerarium_titulus_validus(titulus))
    {
        redde AERARIUM_TITULUS;
    }
    status = _radicem_probare(radix);
    si (status != AERARIUM_BENE)
    {
        redde status;
    }
    _viam_secreti(via, radix, titulus);
    p = piscina_generare_dynamicum("aerarium_capere",
        (memoriae_index)PLAGULA_MAXIMA + MXXIV);
    si (!p)
    {
        redde AERARIUM_SYSTEMA;
    }
    sigillatum.datum    = (i8*)piscina_allocare(p, PLAGULA_MAXIMA);
    sigillatum.mensura  = ZEPHYRUM;
    status = _legere(via, sigillatum.datum, PLAGULA_MAXIMA,
        &sigillatum.mensura);
    si (status == AERARIUM_BENE && sigillatum.mensura < PLAGULA_MINIMA)
    {
        status = AERARIUM_LAESUM;
    }
    si (   status == AERARIUM_BENE
        && capacitas < sigillatum.mensura - AERARIUM_SECRETI_CAPUT
               - AERARIUM_SIGNUM)
    {
        status = AERARIUM_MENSURA;
    }
    si (   status == AERARIUM_BENE
        && !aerarium_secretum_aperire(clavis_aerarii, titulus,
               sigillatum, exitus, capacitas, n))
    {
        status = AERARIUM_LAESUM;
    }
    piscina_destruere(p);
    redde status;
}

interior s32
_titulos_comparare (
    constans vacuum* a,
    constans vacuum* b)
{
    redde chorda_comparare(*(constans chorda*)a, *(constans chorda*)b);
}

AerariumExitus
aerarium_enumerare (
    constans character*  radix,
                   Xar** tituli,
               Piscina*  p)
{
     DirectoriumIterator* iter;
    DirectoriumIntroitus* introitus;
                     Xar* xar;
                  chorda  titulus;
                  chorda* locus;
          AerariumExitus  exitus;

    si (!tituli || !p)
    {
        redde AERARIUM_SYSTEMA;
    }
    *tituli  = NIHIL;
    exitus   = _radicem_probare(radix);
    si (exitus != AERARIUM_BENE)
    {
        redde exitus;
    }
    xar   = xar_creare(p, (i32)magnitudo(chorda));
    iter  = directorium_iterator_aperire(radix, p);
    si (!xar || !iter)
    {
        redde AERARIUM_SYSTEMA;
    }
    dum ((introitus = directorium_iterator_proximum(iter)) != NIHIL)
    {
        si (   introitus->genus != INTROITUS_FILUM
            || introitus->est_nexus
            || introitus->titulus.mensura < SUFFIXUM_N
            || memcmp(introitus->titulus.datum
                   + introitus->titulus.mensura - SUFFIXUM_N,
                   SUFFIXUM_SECRETI, SUFFIXUM_N) != ZEPHYRUM)
        {
            perge;
        }
        titulus.datum    = introitus->titulus.datum;
        titulus.mensura  = introitus->titulus.mensura - SUFFIXUM_N;
        si (!aerarium_titulus_validus(titulus))
        {
            perge;
        }
        locus = (chorda*)xar_addere(xar);
        si (!locus)
        {
            directorium_iterator_claudere(iter);
            redde AERARIUM_SYSTEMA;
        }
        locus->datum    = (i8*)piscina_allocare(p, titulus.mensura);
        locus->mensura  = titulus.mensura;
        memcpy(locus->datum, titulus.datum, titulus.mensura);
    }
    directorium_iterator_claudere(iter);
    xar_ordinare(xar, _titulos_comparare);
    *tituli = xar;
    redde AERARIUM_BENE;
}

AerariumExitus
aerarium_delere (
    constans character* radix,
                chorda  titulus)
{
         character via[VIA_MAXIMA];
    structura stat st;
    AerariumExitus exitus;

    si (!aerarium_titulus_validus(titulus))
    {
        redde AERARIUM_TITULUS;
    }
    exitus = _radicem_probare(radix);
    si (exitus != AERARIUM_BENE)
    {
        redde exitus;
    }
    _viam_secreti(via, radix, titulus);
    si (!_status_ipsius(via, &st))
    {
        redde errno == ENOENT ? AERARIUM_ABEST : AERARIUM_SYSTEMA;
    }
    /* filum aut nexus ipse; directorium numquam */
    si (!S_ISREG(st.st_mode) && !S_ISLNK(st.st_mode))
    {
        redde AERARIUM_MODUS;
    }
    si (!filum_delere(via))
    {
        redde AERARIUM_SYSTEMA;
    }
    _radicem_firmare(radix);
    redde AERARIUM_BENE;
}

AerariumExitus
aerarium_phrasim_mutare (
     constans character* radix,
            constans i8* vetus,
                    i32  vetus_n,
            constans i8* nova,
                    i32  nova_n)
{
         character via[VIA_MAXIMA];
                i8 clavis[AERARIUM_CLAVIS];
                i8 claustrum[AERARIUM_CLAUSTRUM_MENSURA];
    AerariumExitus exitus;

    si (!vetus || !nova)
    {
        redde AERARIUM_SYSTEMA;
    }
    si (nova_n < AERARIUM_PHRASIS_MINIMA)
    {
        redde AERARIUM_PHRASIS_BREVIS;
    }
    exitus = aerarium_reserare(radix, vetus, vetus_n, clavis);
    si (exitus != AERARIUM_BENE)
    {
        redde exitus;
    }
    si (!aerarium_claustrum_sigillare(clavis, nova, nova_n, claustrum))
    {
        _purgare(clavis, AERARIUM_CLAVIS);
        redde AERARIUM_SYSTEMA;
    }
    _purgare(clavis, AERARIUM_CLAVIS);
    _viam_claustri(via, radix);
    redde _scribere(radix, via, claustrum, AERARIUM_CLAUSTRUM_MENSURA,
        VERUM);
}
