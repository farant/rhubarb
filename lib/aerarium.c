/* aerarium.c - AERARIUM: clavis aerarii sub phrasi (aerarium-plan
 * T1) et secretum unum sub clave aerarii (T2). Forma in aerarium.h.
 *
 * Omnes capsae secretae (clavis phrasis, copia clavis aerarii, clavis
 * secreti) per _purgare ante reditum nullae fiunt. */
#include "aerarium.h"
#include "aead.h"
#include "argon2id.h"
#include "moneta.h"
#include "piscina.h"
#include "sigillum.h"
#include <string.h>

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
