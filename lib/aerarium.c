/* aerarium.c - AERARIUM: clavis aerarii sub phrasi (aerarium-plan
 * T1). Forma in aerarium.h.
 *
 * Omnes capsae secretae (clavis phrasis, copia clavis aerarii) per
 * _purgare ante reditum nullae fiunt. */
#include "aerarium.h"
#include "aead.h"
#include "argon2id.h"
#include "moneta.h"
#include "piscina.h"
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
