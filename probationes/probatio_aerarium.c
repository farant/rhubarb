/* probatio_aerarium.c - aerarium: clavis aerarii sub phrasi
 * (aerarium-plan T1) et secretum unum sub clave aerarii (T2)
 *
 * CLAUSTRUM_AUREUM extra codicem nostrum computatum est:
 * probationes/fixa/aerarium/lector_independens.py (ChaCha20-Poly1305
 * Pythone puro ex RFC 8439) caput et sigillationem reficit. Argon2id
 * ibi NON reficitur: clavis ex pinna CLAVIS_PHRASIS sumitur (argon2id
 * domus contra RFC 9106 probatur), quam haec probatio ipsa per
 * argon2id_computare confirmat.
 * Claves et phrases hic fixae sunt, numquam verae. */
#include "latina.h"
#include "piscina.h"
#include "credo.h"
#include "aerarium.h"
#include "aead.h"
#include "argon2id.h"
#include "chorda.h"
#include "sigillum.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PHRASIS_FIXA     "phrasis probationis"
#define PHRASIS_FIXA_N   XIX
#define MEMORIA_CELERIS  AERARIUM_ARGON2ID_MEMORIA_MINIMA
#define TRANSITUS_CELER  I

/* Argon2id(PHRASIS_FIXA, sal fixum, 8192 KiB, I, I), XXXII octeti */
#define CLAVIS_PHRASIS \
    "e23380dff8da2288b7583563776d915fe1041930f5fcfa7b592d6de03b0442ab"

/* claustrum totum (CXLIV octeti) ex lectore independente */
#define CLAUSTRUM_AUREUM \
    "414552415249554d0000000100000001404142434445464748494a4b4c4d4e4f" \
    "505152535455565758595a5b5c5d5e5f00002000000000010000000100000000" \
    "0000000000000000000000000000000000000000000000000000000000000000" \
    "9259947247934494cbb624e6201fa7e106b92f404a771268c440f788acde62cc" \
    "af5744786e1c8a0577b7ca9756d907e9"

/* loci in capite */
#define LOCUS_FORMAE     VIII
#define LOCUS_GENERIS    XII
#define LOCUS_SALIS      XVI
#define LOCUS_MEMORIAE   XLVIII
#define LOCUS_TRANSITUS  LII
#define LOCUS_LANARUM    LVI
#define LOCUS_IMPLETIONIS LX

interior vacuum
_clavis_fixa (
    i8* clavis)
{
    i32 k;

    per (k = ZEPHYRUM; k < AERARIUM_CLAVIS; k++)
    {
        clavis[k] = (i8)k;
    }
}

interior vacuum
_sal_fixum (
    i8* sal)
{
    i32 k;

    per (k = ZEPHYRUM; k < AERARIUM_SAL; k++)
    {
        sal[k] = (i8)(0x40 + k);
    }
}

interior b32
_nulli (
    constans i8* octeti,
            i32  n)
{
    i32 k;

    per (k = ZEPHYRUM; k < n; k++)
    {
        si (octeti[k] != ZEPHYRUM)
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

interior i32
_hex_signum (
    character c)
{
    si (c >= '0' && c <= '9')
    {
        redde (i32)(c - '0');
    }
    redde (i32)(c - 'a') + X;
}

/* hex minusculum in octetos; numerum octetorum reddit */
interior i32
_ex_hex (
    constans character* hex,
                    i8* exitus,
                   i32  capacitas)
{
    i32 n = (i32)(strlen(hex) / II);
    i32 k;

    si (n > capacitas)
    {
        n = capacitas;
    }
    per (k = ZEPHYRUM; k < n; k++)
    {
        exitus[k] = (i8)((_hex_signum(hex[k * II]) << IV)
            | _hex_signum(hex[k * II + I]));
    }
    redde n;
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

/* claustrum fixum celere */
interior vacuum
_claustrum_fixum (
    i8* claustrum)
{
    i8 clavis[AERARIUM_CLAVIS];
    i8 sal[AERARIUM_SAL];

    _clavis_fixa(clavis);
    _sal_fixum(sal);
    CREDO_NECESSE(aerarium_claustrum_sigillare_cum(clavis,
        (constans i8*)PHRASIS_FIXA, PHRASIS_FIXA_N, sal,
        MEMORIA_CELERIS, TRANSITUS_CELER, claustrum));
}

/* apertio recusatur et clavis nulla manet */
interior vacuum
_recusatur (
    constans i8* claustrum,
            i32  mensura)
{
    i8 clavis[AERARIUM_CLAVIS];

    memset(clavis, 0x5a, magnitudo(clavis));
    CREDO_FALSUM(aerarium_claustrum_aperire(claustrum, mensura,
        (constans i8*)PHRASIS_FIXA, PHRASIS_FIXA_N, clavis));
    CREDO_VERUM(_nulli(clavis, AERARIUM_CLAVIS));
}

interior vacuum
_sectio_iter (
    CredoContextus* cx)
{
    i8 claustrum[AERARIUM_CLAUSTRUM_MENSURA];
    i8 clavis[AERARIUM_CLAVIS];
    i8 aperta[AERARIUM_CLAVIS];

    (vacuum)cx;
    _clavis_fixa(clavis);
    _claustrum_fixum(claustrum);
    memset(aperta, 0x5a, magnitudo(aperta));
    CREDO_VERUM(aerarium_claustrum_aperire(claustrum,
        AERARIUM_CLAUSTRUM_MENSURA, (constans i8*)PHRASIS_FIXA,
        PHRASIS_FIXA_N, aperta));
    CREDO_OCTETI_AEQUALES(aperta, clavis, AERARIUM_CLAVIS);
}

interior vacuum
_sectio_forma_fixa (
    CredoContextus* cx)
{
    Argon2idParametri  par;
              Piscina* p = piscina_generare_dynamicum("aerarium_forma",
                  MXXIV * MXXIV);
                   i8 claustrum[AERARIUM_CLAUSTRUM_MENSURA];
                   i8 aureum[AERARIUM_CLAUSTRUM_MENSURA];
                   i8 sal[AERARIUM_SAL];
                   i8 derivata[AERARIUM_CLAVIS];
                   i8 pinna[AERARIUM_CLAVIS];

    (vacuum)cx;
    _sal_fixum(sal);
    _claustrum_fixum(claustrum);

    /* caput in locis dictis */
    CREDO_OCTETI_AEQUALES(claustrum, (constans i8*)"AERARIUM", VIII);
    CREDO_AEQUALIS_I32(_numerum_legere(claustrum + LOCUS_FORMAE), I);
    CREDO_AEQUALIS_I32(_numerum_legere(claustrum + LOCUS_GENERIS), I);
    CREDO_OCTETI_AEQUALES(claustrum + LOCUS_SALIS, sal, AERARIUM_SAL);
    CREDO_AEQUALIS_I32(_numerum_legere(claustrum + LOCUS_MEMORIAE),
        MEMORIA_CELERIS);
    CREDO_AEQUALIS_I32(_numerum_legere(claustrum + LOCUS_TRANSITUS),
        TRANSITUS_CELER);
    CREDO_AEQUALIS_I32(_numerum_legere(claustrum + LOCUS_LANARUM), I);
    CREDO_VERUM(_nulli(claustrum + LOCUS_IMPLETIONIS, XXXVI));

    /* pinna clavis: argon2id domus eam dat */
    memset(&par, ZEPHYRUM, magnitudo(par));
    par.t_cost      = TRANSITUS_CELER;
    par.m_cost_kib  = MEMORIA_CELERIS;
    par.lanae       = I;
    par.longitudo   = AERARIUM_CLAVIS;
    CREDO_NECESSE(argon2id_computare(&par, (constans i8*)PHRASIS_FIXA,
        PHRASIS_FIXA_N, sal, AERARIUM_SAL, derivata, p));
    CREDO_AEQUALIS_I32(_ex_hex(CLAVIS_PHRASIS, pinna, AERARIUM_CLAVIS),
        AERARIUM_CLAVIS);
    CREDO_OCTETI_AEQUALES(derivata, pinna, AERARIUM_CLAVIS);

    /* octeti toti ex lectore independente */
    CREDO_AEQUALIS_I32(_ex_hex(CLAUSTRUM_AUREUM, aureum,
        AERARIUM_CLAUSTRUM_MENSURA), AERARIUM_CLAUSTRUM_MENSURA);
    CREDO_OCTETI_AEQUALES(claustrum, aureum,
        AERARIUM_CLAUSTRUM_MENSURA);
    piscina_destruere(p);
}

/* introitus ordinarius: sal novus cuique vocationi, parametri
 * scripti ordinarii */
interior vacuum
_sectio_sal_novus (
    CredoContextus* cx)
{
    i8 primum[AERARIUM_CLAUSTRUM_MENSURA];
    i8 alterum[AERARIUM_CLAUSTRUM_MENSURA];
    i8 clavis[AERARIUM_CLAVIS];
    i8 aperta[AERARIUM_CLAVIS];

    (vacuum)cx;
    _clavis_fixa(clavis);
    CREDO_NECESSE(aerarium_claustrum_sigillare(clavis,
        (constans i8*)PHRASIS_FIXA, PHRASIS_FIXA_N, primum));
    CREDO_NECESSE(aerarium_claustrum_sigillare(clavis,
        (constans i8*)PHRASIS_FIXA, PHRASIS_FIXA_N, alterum));
    CREDO_VERUM(memcmp(primum + LOCUS_SALIS, alterum + LOCUS_SALIS,
        AERARIUM_SAL) != ZEPHYRUM);
    CREDO_VERUM(memcmp(primum + AERARIUM_CLAUSTRI_CAPUT,
        alterum + AERARIUM_CLAUSTRI_CAPUT, AERARIUM_CLAVIS)
            != ZEPHYRUM);
    CREDO_AEQUALIS_I32(_numerum_legere(primum + LOCUS_MEMORIAE),
        AERARIUM_ARGON2ID_MEMORIA);
    CREDO_AEQUALIS_I32(_numerum_legere(primum + LOCUS_TRANSITUS),
        AERARIUM_ARGON2ID_TRANSITUS);
    CREDO_AEQUALIS_I32(_numerum_legere(primum + LOCUS_LANARUM),
        AERARIUM_ARGON2ID_LANAE);

    memset(aperta, 0x5a, magnitudo(aperta));
    CREDO_VERUM(aerarium_claustrum_aperire(primum,
        AERARIUM_CLAUSTRUM_MENSURA, (constans i8*)PHRASIS_FIXA,
        PHRASIS_FIXA_N, aperta));
    CREDO_OCTETI_AEQUALES(aperta, clavis, AERARIUM_CLAVIS);
    memset(aperta, 0x5a, magnitudo(aperta));
    CREDO_VERUM(aerarium_claustrum_aperire(alterum,
        AERARIUM_CLAUSTRUM_MENSURA, (constans i8*)PHRASIS_FIXA,
        PHRASIS_FIXA_N, aperta));
    CREDO_OCTETI_AEQUALES(aperta, clavis, AERARIUM_CLAVIS);
}

interior vacuum
_sectio_phrasis_falsa (
    CredoContextus* cx)
{
    i8 claustrum[AERARIUM_CLAUSTRUM_MENSURA];
    i8 aperta[AERARIUM_CLAVIS];

    (vacuum)cx;
    _claustrum_fixum(claustrum);
    memset(aperta, 0x5a, magnitudo(aperta));
    CREDO_FALSUM(aerarium_claustrum_aperire(claustrum,
        AERARIUM_CLAUSTRUM_MENSURA, (constans i8*)"phrasis probationiz",
        PHRASIS_FIXA_N, aperta));
    CREDO_VERUM(_nulli(aperta, AERARIUM_CLAVIS));
    /* phrasis praefixo brevior */
    memset(aperta, 0x5a, magnitudo(aperta));
    CREDO_FALSUM(aerarium_claustrum_aperire(claustrum,
        AERARIUM_CLAUSTRUM_MENSURA, (constans i8*)PHRASIS_FIXA,
        PHRASIS_FIXA_N - I, aperta));
    CREDO_VERUM(_nulli(aperta, AERARIUM_CLAVIS));
}

interior vacuum
_sectio_claustrum_laesum (
    CredoContextus* cx)
{
     i8 claustrum[AERARIUM_CLAUSTRUM_MENSURA + I];
     i8 laesum[AERARIUM_CLAUSTRUM_MENSURA + I];
    i32 k;

    (vacuum)cx;
    _claustrum_fixum(claustrum);
    claustrum[AERARIUM_CLAUSTRUM_MENSURA] = ZEPHYRUM;

    /* octetus quisque vicissim mutatus */
    per (k = ZEPHYRUM; k < AERARIUM_CLAUSTRUM_MENSURA; k++)
    {
        memcpy(laesum, claustrum, magnitudo(laesum));
        laesum[k] = (i8)(laesum[k] ^ I);
        _recusatur(laesum, AERARIUM_CLAUSTRUM_MENSURA);
    }

    /* mensura falsa */
    _recusatur(claustrum, AERARIUM_CLAUSTRUM_MENSURA - I);
    _recusatur(claustrum, AERARIUM_CLAUSTRUM_MENSURA + I);
    _recusatur(claustrum, ZEPHYRUM);

    /* signum magicum, forma, genus */
    memcpy(laesum, claustrum, magnitudo(laesum));
    memcpy(laesum, "aerarium", VIII);
    _recusatur(laesum, AERARIUM_CLAUSTRUM_MENSURA);
    memcpy(laesum, claustrum, magnitudo(laesum));
    _numerum_ponere(laesum + LOCUS_FORMAE, II);
    _recusatur(laesum, AERARIUM_CLAUSTRUM_MENSURA);
    memcpy(laesum, claustrum, magnitudo(laesum));
    _numerum_ponere(laesum + LOCUS_GENERIS, II);
    _recusatur(laesum, AERARIUM_CLAUSTRUM_MENSURA);

    /* impletio non nulla */
    memcpy(laesum, claustrum, magnitudo(laesum));
    laesum[AERARIUM_CLAUSTRI_CAPUT - I] = I;
    _recusatur(laesum, AERARIUM_CLAUSTRUM_MENSURA);
}

/* caput alienum RECTE sigillatum (clave pinnata, extra codicem
 * aerarii): signum congruit, ergo sola lectio stricta capitis
 * recusat */
interior vacuum
_caput_alienum (
    constans character* magicum,
                   i32  forma,
                   i32  genus,
                   i32  locus_impletus)
{
    i8 claustrum[AERARIUM_CLAUSTRUM_MENSURA];
    i8 clavis_phrasis[AERARIUM_CLAVIS];
    i8 vector[AEAD_VECTOR];

    _claustrum_fixum(claustrum);
    CREDO_AEQUALIS_I32(_ex_hex(CLAVIS_PHRASIS, clavis_phrasis,
        AERARIUM_CLAVIS), AERARIUM_CLAVIS);
    memcpy(claustrum, magicum, VIII);
    _numerum_ponere(claustrum + LOCUS_FORMAE, forma);
    _numerum_ponere(claustrum + LOCUS_GENERIS, genus);
    si (locus_impletus > ZEPHYRUM)
    {
        claustrum[locus_impletus] = I;
    }
    _clavis_fixa(claustrum + AERARIUM_CLAUSTRI_CAPUT);
    memset(vector, ZEPHYRUM, magnitudo(vector));
    aead_sigillare(clavis_phrasis, vector, claustrum,
        AERARIUM_CLAUSTRI_CAPUT, claustrum + AERARIUM_CLAUSTRI_CAPUT,
        AERARIUM_CLAVIS,
        claustrum + AERARIUM_CLAUSTRI_CAPUT + AERARIUM_CLAVIS);
    _recusatur(claustrum, AERARIUM_CLAUSTRUM_MENSURA);
}

interior vacuum
_sectio_caput_alienum (
    CredoContextus* cx)
{
    i8 claustrum[AERARIUM_CLAUSTRUM_MENSURA];
    i8 clavis_phrasis[AERARIUM_CLAVIS];
    i8 clavis[AERARIUM_CLAVIS];
    i8 aperta[AERARIUM_CLAVIS];
    i8 vector[AEAD_VECTOR];

    (vacuum)cx;
    /* instrumentum ipsum valet: caput rectum sic sigillatum aperitur */
    _clavis_fixa(clavis);
    _claustrum_fixum(claustrum);
    CREDO_AEQUALIS_I32(_ex_hex(CLAVIS_PHRASIS, clavis_phrasis,
        AERARIUM_CLAVIS), AERARIUM_CLAVIS);
    _clavis_fixa(claustrum + AERARIUM_CLAUSTRI_CAPUT);
    memset(vector, ZEPHYRUM, magnitudo(vector));
    aead_sigillare(clavis_phrasis, vector, claustrum,
        AERARIUM_CLAUSTRI_CAPUT, claustrum + AERARIUM_CLAUSTRI_CAPUT,
        AERARIUM_CLAVIS,
        claustrum + AERARIUM_CLAUSTRI_CAPUT + AERARIUM_CLAVIS);
    CREDO_VERUM(aerarium_claustrum_aperire(claustrum,
        AERARIUM_CLAUSTRUM_MENSURA, (constans i8*)PHRASIS_FIXA,
        PHRASIS_FIXA_N, aperta));
    CREDO_OCTETI_AEQUALES(aperta, clavis, AERARIUM_CLAVIS);

    _caput_alienum("aerarium", I, I, ZEPHYRUM);
    _caput_alienum("AERARIUM", II, I, ZEPHYRUM);
    _caput_alienum("AERARIUM", ZEPHYRUM, I, ZEPHYRUM);
    _caput_alienum("AERARIUM", I, II, ZEPHYRUM);
    _caput_alienum("AERARIUM", I, I, LOCUS_IMPLETIONIS);
    _caput_alienum("AERARIUM", I, I, AERARIUM_CLAUSTRI_CAPUT - I);
}

/* claustrum parametris datis RECTE sigillatum (clavis per argon2id
 * domus, sigillatio per aead - extra codicem aerarii) */
interior vacuum
_claustrum_parametris (
     i8* claustrum,
    i32  memoria,
    i32  transitus,
    i32  lanae)
{
    Argon2idParametri  par;
              Piscina* p = piscina_generare_dynamicum("aerarium_fines",
                             XVI * MXXIV * MXXIV);
                   i8 clavis_phrasis[AERARIUM_CLAVIS];
                   i8 vector[AEAD_VECTOR];
                   i8 sal[AERARIUM_SAL];

    _sal_fixum(sal);
    _claustrum_fixum(claustrum);
    _numerum_ponere(claustrum + LOCUS_MEMORIAE, memoria);
    _numerum_ponere(claustrum + LOCUS_TRANSITUS, transitus);
    _numerum_ponere(claustrum + LOCUS_LANARUM, lanae);
    memset(&par, ZEPHYRUM, magnitudo(par));
    par.t_cost      = transitus;
    par.m_cost_kib  = memoria;
    par.lanae       = lanae;
    par.longitudo   = AERARIUM_CLAVIS;
    CREDO_NECESSE(argon2id_computare(&par, (constans i8*)PHRASIS_FIXA,
        PHRASIS_FIXA_N, sal, AERARIUM_SAL, clavis_phrasis, p));
    _clavis_fixa(claustrum + AERARIUM_CLAUSTRI_CAPUT);
    memset(vector, ZEPHYRUM, magnitudo(vector));
    aead_sigillare(clavis_phrasis, vector, claustrum,
        AERARIUM_CLAUSTRI_CAPUT, claustrum + AERARIUM_CLAUSTRI_CAPUT,
        AERARIUM_CLAVIS,
        claustrum + AERARIUM_CLAUSTRI_CAPUT + AERARIUM_CLAVIS);
    piscina_destruere(p);
}

/* parametri extra fines recusantur. Tria prima claustra RECTE
 * sigillata sunt (lector sine finibus ea APERIRET); cetera caput
 * solum mutant, modice: lector sine finibus ea computaret et signo
 * recusaret, ergo ibi fines solum sumptum cavent. Valores immanes hic
 * consulto absunt: in macOS allocatio IV TiB succedit et processus
 * memoriam vorat, non perit (inventum per plantam P1, 2026-12-08). */
interior vacuum
_sectio_fines_lectoris (
    CredoContextus* cx)
{
    i8 claustrum[AERARIUM_CLAUSTRUM_MENSURA];
    i8 laesum[AERARIUM_CLAUSTRUM_MENSURA];
    i8 clavis[AERARIUM_CLAVIS];
    i8 sal[AERARIUM_SAL];

    (vacuum)cx;
    _clavis_fixa(clavis);
    _sal_fixum(sal);

    /* instrumentum valet: intra fines sic sigillatum aperitur */
    _claustrum_parametris(laesum, MEMORIA_CELERIS, II, II);
    CREDO_VERUM(aerarium_claustrum_aperire(laesum,
        AERARIUM_CLAUSTRUM_MENSURA, (constans i8*)PHRASIS_FIXA,
        PHRASIS_FIXA_N, claustrum));
    CREDO_OCTETI_AEQUALES(claustrum, clavis, AERARIUM_CLAVIS);
    _claustrum_parametris(laesum, 4096, I, I);
    _recusatur(laesum, AERARIUM_CLAUSTRUM_MENSURA);
    _claustrum_parametris(laesum, MEMORIA_CELERIS, IX, I);
    _recusatur(laesum, AERARIUM_CLAUSTRUM_MENSURA);
    _claustrum_parametris(laesum, MEMORIA_CELERIS, I, V);
    _recusatur(laesum, AERARIUM_CLAUSTRUM_MENSURA);

    _claustrum_fixum(claustrum);

    memcpy(laesum, claustrum, magnitudo(laesum));
    _numerum_ponere(laesum + LOCUS_MEMORIAE, 4096);
    _recusatur(laesum, AERARIUM_CLAUSTRUM_MENSURA);
    memcpy(laesum, claustrum, magnitudo(laesum));
    _numerum_ponere(laesum + LOCUS_MEMORIAE, 524288);
    _recusatur(laesum, AERARIUM_CLAUSTRUM_MENSURA);
    memcpy(laesum, claustrum, magnitudo(laesum));
    _numerum_ponere(laesum + LOCUS_TRANSITUS, ZEPHYRUM);
    _recusatur(laesum, AERARIUM_CLAUSTRUM_MENSURA);
    memcpy(laesum, claustrum, magnitudo(laesum));
    _numerum_ponere(laesum + LOCUS_TRANSITUS, IX);
    _recusatur(laesum, AERARIUM_CLAUSTRUM_MENSURA);
    memcpy(laesum, claustrum, magnitudo(laesum));
    _numerum_ponere(laesum + LOCUS_LANARUM, V);
    _recusatur(laesum, AERARIUM_CLAUSTRUM_MENSURA);
    memcpy(laesum, claustrum, magnitudo(laesum));
    _numerum_ponere(laesum + LOCUS_LANARUM, ZEPHYRUM);
    _recusatur(laesum, AERARIUM_CLAUSTRUM_MENSURA);

    /* scriptor nuclei eosdem fines servat */
    memset(laesum, 0x5a, magnitudo(laesum));
    CREDO_FALSUM(aerarium_claustrum_sigillare_cum(clavis,
        (constans i8*)PHRASIS_FIXA, PHRASIS_FIXA_N, sal, 4096,
        TRANSITUS_CELER, laesum));
    CREDO_VERUM(_nulli(laesum, AERARIUM_CLAUSTRUM_MENSURA));
    memset(laesum, 0x5a, magnitudo(laesum));
    CREDO_FALSUM(aerarium_claustrum_sigillare_cum(clavis,
        (constans i8*)PHRASIS_FIXA, PHRASIS_FIXA_N, sal,
        MEMORIA_CELERIS,
        IX, laesum));
    CREDO_VERUM(_nulli(laesum, AERARIUM_CLAUSTRUM_MENSURA));
}

interior vacuum
_sectio_phrasis_brevis (
    CredoContextus* cx)
{
    i8 claustrum[AERARIUM_CLAUSTRUM_MENSURA];
    i8 clavis[AERARIUM_CLAVIS];
    i8 sal[AERARIUM_SAL];

    (vacuum)cx;
    _clavis_fixa(clavis);
    _sal_fixum(sal);
    memset(claustrum, 0x5a, magnitudo(claustrum));
    CREDO_FALSUM(aerarium_claustrum_sigillare(clavis,
        (constans i8*)"undecim sig", XI, claustrum));
    CREDO_VERUM(_nulli(claustrum, AERARIUM_CLAUSTRUM_MENSURA));
    memset(claustrum, 0x5a, magnitudo(claustrum));
    CREDO_FALSUM(aerarium_claustrum_sigillare_cum(clavis,
        (constans i8*)"undecim sig", XI, sal, MEMORIA_CELERIS,
        TRANSITUS_CELER, claustrum));
    CREDO_VERUM(_nulli(claustrum, AERARIUM_CLAUSTRUM_MENSURA));
    /* duodecim sufficiunt */
    CREDO_VERUM(aerarium_claustrum_sigillare_cum(clavis,
        (constans i8*)"duodecim sig", XII, sal, MEMORIA_CELERIS,
        TRANSITUS_CELER, claustrum));
}

/* ===== T2: secretum unum sub clave aerarii ===== */

#define LOCUS_MENSURAE_SECRETI  XLVIII
#define LOCUS_MENSURAE_TITULI   LII
#define LOCUS_TITULI            LVI
#define LOCUS_CAUDAE            CXX
#define SIGNACULUM_CLAVIS       "aerarium/secretum/1:"
#define SIGNACULUM_CLAVIS_N     XX
#define CAPACITAS_PARVA         LXIV
#define CUSTODES                VIII

/* secretum "abcde" sub titulo "alpha" (CLXV octeti) ex lectore
 * independente */
#define SECRETUM_AUREUM \
    "414552415249554d0000000100000002404142434445464748494a4b4c4d4e4f" \
    "505152535455565758595a5b5c5d5e5f0000000500000005616c706861000000" \
    "0000000000000000000000000000000000000000000000000000000000000000" \
    "0000000000000000000000000000000000000000000000000000000000000000" \
    "000000000000000000000000000000007fcfff3af8069d50c79170a91283a1c9" \
    "1d3fd60f04"

interior chorda
_titulus (
        CredoContextus* cx,
    constans character* litterae)
{
    redde chorda_ex_literis(litterae, cx->piscina);
}

/* caput secreti RECTUM (sal fixum); vocator id postea mutare potest */
interior vacuum
_caput_secreti (
                     i8* caput,
     constans character* titulus,
                    i32  n)
{
     i8 sal[AERARIUM_SAL];
    i32 tituli_n = (i32)strlen(titulus);

    _sal_fixum(sal);
    memset(caput, ZEPHYRUM, AERARIUM_SECRETI_CAPUT);
    memcpy(caput, "AERARIUM", VIII);
    _numerum_ponere(caput + LOCUS_FORMAE, I);
    _numerum_ponere(caput + LOCUS_GENERIS, II);
    memcpy(caput + LOCUS_SALIS, sal, AERARIUM_SAL);
    _numerum_ponere(caput + LOCUS_MENSURAE_SECRETI, n);
    _numerum_ponere(caput + LOCUS_MENSURAE_TITULI, tituli_n);
    memcpy(caput + LOCUS_TITULI, titulus, tituli_n);
}

/* secretum sub capite DATO manu sigillatum (HMAC + aead, extra
 * codicem aerarii): signum congruit qualecumque caput est */
interior chorda
_secretum_claudere (
    CredoContextus* cx,
       constans i8* clavis_aerarii,
       constans i8* caput,
       constans i8* secretum,
               i32  n)
{
      chorda fructus;
    Sigillum sigillum;
          i8 nuntius[SIGNACULUM_CLAVIS_N + AERARIUM_SAL];
          i8 vector[AEAD_VECTOR];

    fructus.mensura  = AERARIUM_SECRETI_CAPUT + n + AERARIUM_SIGNUM;
    fructus.datum    = (i8*)piscina_allocare(cx->piscina,
        fructus.mensura);
    memcpy(nuntius, SIGNACULUM_CLAVIS, SIGNACULUM_CLAVIS_N);
    memcpy(nuntius + SIGNACULUM_CLAVIS_N, caput + LOCUS_SALIS,
        AERARIUM_SAL);
    sigillum = sigillum_hmac(clavis_aerarii, AERARIUM_CLAVIS, nuntius,
        magnitudo(nuntius));
    memcpy(fructus.datum, caput, AERARIUM_SECRETI_CAPUT);
    si (n > ZEPHYRUM)
    {
        memcpy(fructus.datum + AERARIUM_SECRETI_CAPUT, secretum, n);
    }
    memset(vector, ZEPHYRUM, magnitudo(vector));
    aead_sigillare(sigillum.octeti, vector, fructus.datum,
        AERARIUM_SECRETI_CAPUT,
        fructus.datum + AERARIUM_SECRETI_CAPUT, n,
        fructus.datum + AERARIUM_SECRETI_CAPUT + n);
    redde fructus;
}

/* apertio recusatur: exitus per capacitatem TOTAM nullus, n nullus,
 * custodes ultra capacitatem intacti */
interior vacuum
_secretum_recusatur (
    constans i8* clavis_aerarii,
         chorda  titulus,
         chorda  sigillatum)
{
     i8 exitus[CAPACITAS_PARVA + CUSTODES];
    i32 n = 0x5a5a;
    i32 k;

    memset(exitus, 0x5a, magnitudo(exitus));
    CREDO_FALSUM(aerarium_secretum_aperire(clavis_aerarii, titulus,
        sigillatum, exitus, CAPACITAS_PARVA, &n));
    CREDO_VERUM(_nulli(exitus, CAPACITAS_PARVA));
    CREDO_AEQUALIS_I32(n, ZEPHYRUM);
    per (k = ZEPHYRUM; k < CUSTODES; k++)
    {
        CREDO_AEQUALIS_I32(exitus[CAPACITAS_PARVA + k], 0x5a);
    }
}

/* sigillare et aperire: secretum octetim redit */
interior vacuum
_iter_secreti (
    CredoContextus* cx,
       constans i8* secretum,
               i32  n)
{
        i8  clavis[AERARIUM_CLAVIS];
    chorda  titulus = _titulus(cx, "cloudflare-admin");
    chorda  sigillatum;
        i8* apertum = (i8*)piscina_allocare(cx->piscina, n
            + CUSTODES);
       i32 apertum_n = ZEPHYRUM;

    _clavis_fixa(clavis);
    sigillatum = aerarium_secretum_sigillare(clavis, titulus, secretum,
        n, cx->piscina);
    CREDO_AEQUALIS_I32(sigillatum.mensura,
        AERARIUM_SECRETI_CAPUT + n + AERARIUM_SIGNUM);
    si (sigillatum.mensura == ZEPHYRUM)
    {
        redde;
    }
    memset(apertum, 0x5a, n + CUSTODES);
    CREDO_VERUM(aerarium_secretum_aperire(clavis, titulus, sigillatum,
        apertum, n, &apertum_n));
    CREDO_AEQUALIS_I32(apertum_n, n);
    CREDO_OCTETI_AEQUALES(apertum, secretum, n);
    CREDO_AEQUALIS_I32(apertum[n], 0x5a);
}

interior vacuum
_sectio_secretum_iter (
    CredoContextus* cx)
{
     i8  clavis[AERARIUM_CLAVIS];
     i8  mixtum[CCC];
     i8* magnum = (i8*)piscina_allocare(cx->piscina,
                      AERARIUM_SECRETUM_MAXIMUM + I);
    chorda titulus = _titulus(cx, "alpha");
    chorda primum;
    chorda alterum;
       i32 k;

    _clavis_fixa(clavis);
    per (k = ZEPHYRUM; k < CCC; k++)
    {
        mixtum[k] = (i8)((k * VII) & 0xff);
    }
    mixtum[I]       = '\n';
    mixtum[II]      = 0xff;
    mixtum[CCXCIX]  = ZEPHYRUM;
    per (k = ZEPHYRUM; k <= AERARIUM_SECRETUM_MAXIMUM; k++)
    {
        magnum[k] = (i8)((k * XIII + (k >> VIII)) & 0xff);
    }

    _iter_secreti(cx, (constans i8*)"x", I);
    _iter_secreti(cx, mixtum, CCC);
    _iter_secreti(cx, magnum, AERARIUM_SECRETUM_MAXIMUM);

    /* sal cuique sigillationi novus */
    primum   = aerarium_secretum_sigillare(clavis, titulus, mixtum, CCC,
        cx->piscina);
    alterum  = aerarium_secretum_sigillare(clavis, titulus, mixtum, CCC,
        cx->piscina);
    CREDO_NECESSE(primum.mensura == alterum.mensura
        && primum.mensura > AERARIUM_SECRETI_CAPUT);
    CREDO_VERUM(memcmp(primum.datum + LOCUS_SALIS,
        alterum.datum + LOCUS_SALIS, AERARIUM_SAL) != ZEPHYRUM);
    CREDO_VERUM(memcmp(primum.datum + AERARIUM_SECRETI_CAPUT,
        alterum.datum + AERARIUM_SECRETI_CAPUT, CCC) != ZEPHYRUM);

    /* recusata: vacuum, nimium, titulus malus */
    CREDO_AEQUALIS_I32(aerarium_secretum_sigillare(clavis, titulus,
        mixtum, ZEPHYRUM, cx->piscina).mensura, ZEPHYRUM);
    CREDO_AEQUALIS_I32(aerarium_secretum_sigillare(clavis, titulus,
        magnum, AERARIUM_SECRETUM_MAXIMUM + I, cx->piscina).mensura,
        ZEPHYRUM);
    CREDO_AEQUALIS_I32(aerarium_secretum_sigillare(clavis,
        _titulus(cx, "Alpha"), mixtum, CCC, cx->piscina).mensura,
        ZEPHYRUM);
}

interior vacuum
_sectio_secretum_forma_fixa (
    CredoContextus* cx)
{
        i8 clavis[AERARIUM_CLAVIS];
        i8 sal[AERARIUM_SAL];
        i8 caput[AERARIUM_SECRETI_CAPUT];
        i8 aureum[CLXV];
    chorda sigillatum;
    chorda manu;

    _clavis_fixa(clavis);
    _sal_fixum(sal);
    sigillatum = aerarium_secretum_sigillare_cum(clavis,
        _titulus(cx, "alpha"), (constans i8*)"abcde", V, sal,
        cx->piscina);
    CREDO_NECESSE(sigillatum.mensura == CLXV);

    /* caput in locis dictis */
    CREDO_OCTETI_AEQUALES(sigillatum.datum, (constans i8*)"AERARIUM",
        VIII);
    CREDO_AEQUALIS_I32(_numerum_legere(sigillatum.datum + LOCUS_FORMAE),
        I);
    CREDO_AEQUALIS_I32(_numerum_legere(sigillatum.datum
        + LOCUS_GENERIS),
        II);
    CREDO_OCTETI_AEQUALES(sigillatum.datum + LOCUS_SALIS, sal,
        AERARIUM_SAL);
    CREDO_AEQUALIS_I32(_numerum_legere(sigillatum.datum
        + LOCUS_MENSURAE_SECRETI), V);
    CREDO_AEQUALIS_I32(_numerum_legere(sigillatum.datum
        + LOCUS_MENSURAE_TITULI), V);
    CREDO_OCTETI_AEQUALES(sigillatum.datum + LOCUS_TITULI,
        (constans i8*)"alpha", V);
    CREDO_VERUM(_nulli(sigillatum.datum + LOCUS_TITULI + V,
        AERARIUM_SECRETI_CAPUT - LOCUS_TITULI - V));

    /* compositio manu facta (HMAC + aead) eosdem octetos dat */
    _caput_secreti(caput, "alpha", V);
    manu = _secretum_claudere(cx, clavis, caput, (constans i8*)"abcde",
        V);
    CREDO_OCTETI_AEQUALES(sigillatum.datum, manu.datum, CLXV);

    /* octeti toti ex lectore independente */
    CREDO_AEQUALIS_I32(_ex_hex(SECRETUM_AUREUM, aureum, CLXV), CLXV);
    CREDO_OCTETI_AEQUALES(sigillatum.datum, aureum, CLXV);
}

interior vacuum
_sectio_titulus_ligatus (
    CredoContextus* cx)
{
        i8 clavis[AERARIUM_CLAVIS];
        i8 sal[AERARIUM_SAL];
        i8 caput[AERARIUM_SECRETI_CAPUT];
        i8 apertum[CAPACITAS_PARVA];
       i32 n      = ZEPHYRUM;
    chorda alpha  = _titulus(cx, "alpha");
    chorda beta   = _titulus(cx, "beta");
    chorda sigillatum;
    chorda manu;

    _clavis_fixa(clavis);
    _sal_fixum(sal);
    sigillatum = aerarium_secretum_sigillare_cum(clavis, alpha,
        (constans i8*)"abcde", V, sal, cx->piscina);
    CREDO_NECESSE(sigillatum.mensura == CLXV);
    CREDO_VERUM(aerarium_secretum_aperire(clavis, alpha, sigillatum,
        apertum, CAPACITAS_PARVA, &n));

    /* plagula sub alio titulo posita */
    _secretum_recusatur(clavis, beta, sigillatum);
    _secretum_recusatur(clavis, _titulus(cx, "alph"), sigillatum);
    _secretum_recusatur(clavis, _titulus(cx, "alphaa"), sigillatum);
    _secretum_recusatur(clavis, _titulus(cx, "alphb"), sigillatum);

    /* titulus in capite manu mutatus: signum non congruit */
    memset(sigillatum.datum + LOCUS_TITULI, ZEPHYRUM, V);
    memcpy(sigillatum.datum + LOCUS_TITULI, "beta", IV);
    _numerum_ponere(sigillatum.datum + LOCUS_MENSURAE_TITULI, IV);
    _secretum_recusatur(clavis, beta, sigillatum);
    _secretum_recusatur(clavis, alpha, sigillatum);

    /* instrumentum valet: sub "beta" RECTE sigillatum ut beta
     * aperitur, ut alpha recusatur */
    _caput_secreti(caput, "beta", V);
    manu = _secretum_claudere(cx, clavis, caput, (constans i8*)"abcde",
        V);
    CREDO_VERUM(aerarium_secretum_aperire(clavis, beta, manu, apertum,
        CAPACITAS_PARVA, &n));
    CREDO_AEQUALIS_I32(n, V);
    CREDO_OCTETI_AEQUALES(apertum, (constans i8*)"abcde", V);
    _secretum_recusatur(clavis, alpha, manu);
}

interior vacuum
_sectio_secretum_laesum (
    CredoContextus* cx)
{
        i8 clavis[AERARIUM_CLAVIS];
        i8 sal[AERARIUM_SAL];
        i8 laesum[CLXV + I];
       i32 k;
    chorda alpha = _titulus(cx, "alpha");
    chorda sigillatum;
    chorda plagula;

    _clavis_fixa(clavis);
    _sal_fixum(sal);
    sigillatum = aerarium_secretum_sigillare_cum(clavis, alpha,
        (constans i8*)"abcde", V, sal, cx->piscina);
    CREDO_NECESSE(sigillatum.mensura == CLXV);
    plagula.datum = laesum;

    /* octetus quisque (caput, corpus, signum) vicissim mutatus */
    plagula.mensura = CLXV;
    per (k = ZEPHYRUM; k < CLXV; k++)
    {
        memcpy(laesum, sigillatum.datum, CLXV);
        laesum[k] = (i8)(laesum[k] ^ I);
        _secretum_recusatur(clavis, alpha, plagula);
    }

    /* octeto brevior, octeto longior, sine corpore, vacua */
    memcpy(laesum, sigillatum.datum, CLXV);
    laesum[CLXV]     = ZEPHYRUM;
    plagula.mensura  = CLXIV;
    _secretum_recusatur(clavis, alpha, plagula);
    plagula.mensura  = CLXVI;
    _secretum_recusatur(clavis, alpha, plagula);
    plagula.mensura  = AERARIUM_SECRETI_CAPUT + AERARIUM_SIGNUM;
    _secretum_recusatur(clavis, alpha, plagula);
    plagula.mensura  = AERARIUM_SECRETI_CAPUT;
    _secretum_recusatur(clavis, alpha, plagula);
    plagula.mensura  = ZEPHYRUM;
    _secretum_recusatur(clavis, alpha, plagula);

    /* mensura in capite aucta et minuta */
    plagula.mensura = CLXV;
    memcpy(laesum, sigillatum.datum, CLXV);
    _numerum_ponere(laesum + LOCUS_MENSURAE_SECRETI, VI);
    _secretum_recusatur(clavis, alpha, plagula);
    memcpy(laesum, sigillatum.datum, CLXV);
    _numerum_ponere(laesum + LOCUS_MENSURAE_SECRETI, IV);
    _secretum_recusatur(clavis, alpha, plagula);
}

/* caput alienum RECTE sigillatum: sola lectio stricta recusat */
interior vacuum
_sectio_caput_secreti_alienum (
    CredoContextus* cx)
{
             i8  clavis[AERARIUM_CLAVIS];
             i8  caput[AERARIUM_SECRETI_CAPUT];
             i8  apertum[CAPACITAS_PARVA];
            i32  n      = ZEPHYRUM;
         chorda  alpha  = _titulus(cx, "alpha");
         chorda  vacua;
    constans i8* secretum = (constans i8*)"abcde";
             i8* magnum;
             i8* capsa;

    _clavis_fixa(clavis);
    vacua.datum    = NIHIL;
    vacua.mensura  = ZEPHYRUM;

    /* instrumentum valet */
    _caput_secreti(caput, "alpha", V);
    CREDO_VERUM(aerarium_secretum_aperire(clavis, alpha,
        _secretum_claudere(cx, clavis, caput, secretum, V), apertum,
        CAPACITAS_PARVA, &n));
    CREDO_AEQUALIS_I32(n, V);

    /* signum magicum, forma, genus */
    _caput_secreti(caput, "alpha", V);
    memcpy(caput, "aerarium", VIII);
    _secretum_recusatur(clavis, alpha,
        _secretum_claudere(cx, clavis, caput, secretum, V));
    _caput_secreti(caput, "alpha", V);
    _numerum_ponere(caput + LOCUS_FORMAE, II);
    _secretum_recusatur(clavis, alpha,
        _secretum_claudere(cx, clavis, caput, secretum, V));
    _caput_secreti(caput, "alpha", V);
    _numerum_ponere(caput + LOCUS_GENERIS, I);
    _secretum_recusatur(clavis, alpha,
        _secretum_claudere(cx, clavis, caput, secretum, V));

    /* impletio non nulla: post titulum, in cauda */
    _caput_secreti(caput, "alpha", V);
    caput[LOCUS_TITULI + V] = I;
    _secretum_recusatur(clavis, alpha,
        _secretum_claudere(cx, clavis, caput, secretum, V));
    _caput_secreti(caput, "alpha", V);
    caput[LOCUS_CAUDAE - I] = I;
    _secretum_recusatur(clavis, alpha,
        _secretum_claudere(cx, clavis, caput, secretum, V));
    _caput_secreti(caput, "alpha", V);
    caput[LOCUS_CAUDAE] = I;
    _secretum_recusatur(clavis, alpha,
        _secretum_claudere(cx, clavis, caput, secretum, V));
    _caput_secreti(caput, "alpha", V);
    caput[AERARIUM_SECRETI_CAPUT - I] = I;
    _secretum_recusatur(clavis, alpha,
        _secretum_claudere(cx, clavis, caput, secretum, V));

    /* mensura scripta a corpore differt (utrimque), aut nulla */
    _caput_secreti(caput, "alpha", IV);
    _secretum_recusatur(clavis, alpha,
        _secretum_claudere(cx, clavis, caput, secretum, V));
    _caput_secreti(caput, "alpha", VI);
    _secretum_recusatur(clavis, alpha,
        _secretum_claudere(cx, clavis, caput, secretum, V));
    _caput_secreti(caput, "alpha", ZEPHYRUM);
    _secretum_recusatur(clavis, alpha,
        _secretum_claudere(cx, clavis, caput, secretum, ZEPHYRUM));

    /* mensura tituli: nulla, brevior vero, ultra campum */
    _caput_secreti(caput, "", V);
    _secretum_recusatur(clavis, vacua,
        _secretum_claudere(cx, clavis, caput, secretum, V));
    _caput_secreti(caput, "alpha", V);
    _numerum_ponere(caput + LOCUS_MENSURAE_TITULI, IV);
    _secretum_recusatur(clavis, _titulus(cx, "alph"),
        _secretum_claudere(cx, clavis, caput, secretum, V));
    _caput_secreti(caput, "alpha", V);
    _numerum_ponere(caput + LOCUS_MENSURAE_TITULI, LXV);
    _secretum_recusatur(clavis, alpha,
        _secretum_claudere(cx, clavis, caput, secretum, V));

    /* titulus in capite invalidus, etiam si idem exspectatur */
    _caput_secreti(caput, "Alpha", V);
    _secretum_recusatur(clavis, _titulus(cx, "Alpha"),
        _secretum_claudere(cx, clavis, caput, secretum, V));

    /* secretum supra maximum RECTE sigillatum, capsa sufficiente:
     * solus finis lectoris recusat */
    magnum = (i8*)piscina_allocare(cx->piscina,
        AERARIUM_SECRETUM_MAXIMUM + I);
    capsa = (i8*)piscina_allocare(cx->piscina,
        AERARIUM_SECRETUM_MAXIMUM + I);
    memset(magnum, 'a', AERARIUM_SECRETUM_MAXIMUM + I);
    memset(capsa, 0x5a, AERARIUM_SECRETUM_MAXIMUM + I);
    _caput_secreti(caput, "alpha", AERARIUM_SECRETUM_MAXIMUM + I);
    n = 0x5a5a;
    CREDO_FALSUM(aerarium_secretum_aperire(clavis, alpha,
        _secretum_claudere(cx, clavis, caput, magnum,
            AERARIUM_SECRETUM_MAXIMUM + I), capsa,
        AERARIUM_SECRETUM_MAXIMUM + I, &n));
    CREDO_AEQUALIS_I32(n, ZEPHYRUM);
    CREDO_VERUM(_nulli(capsa, AERARIUM_SECRETUM_MAXIMUM + I));
}

interior vacuum
_sectio_clavis_aliena (
    CredoContextus* cx)
{
        i8 clavis[AERARIUM_CLAVIS];
        i8 sal[AERARIUM_SAL];
       i32 k;
    chorda alpha = _titulus(cx, "alpha");
    chorda sigillatum;

    _clavis_fixa(clavis);
    _sal_fixum(sal);
    sigillatum = aerarium_secretum_sigillare_cum(clavis, alpha,
        (constans i8*)"abcde", V, sal, cx->piscina);
    CREDO_NECESSE(sigillatum.mensura == CLXV);
    per (k = ZEPHYRUM; k < AERARIUM_CLAVIS; k++)
    {
        clavis[k] = (i8)(clavis[k] ^ I);
        _secretum_recusatur(clavis, alpha, sigillatum);
        clavis[k] = (i8)(clavis[k] ^ I);
    }
}

interior vacuum
_sectio_tituli (
    CredoContextus* cx)
{
    constans character* longus_bonus =
        "abcdefghijklmnopqrstuvwxyz0123456789"
        "abcdefghijklmnopqrstuvwxyz01";
    constans character* longus_malus =
        "abcdefghijklmnopqrstuvwxyz0123456789"
        "abcdefghijklmnopqrstuvwxyz012";
    chorda vacua;

    vacua.datum    = NIHIL;
    vacua.mensura  = ZEPHYRUM;
    CREDO_AEQUALIS_I32((i32)strlen(longus_bonus), LXIV);
    CREDO_VERUM(aerarium_titulus_validus(_titulus(cx, "a")));
    CREDO_VERUM(aerarium_titulus_validus(_titulus(cx,
        "cloudflare-admin")));
    CREDO_VERUM(aerarium_titulus_validus(_titulus(cx, "x.y_z-9")));
    CREDO_VERUM(aerarium_titulus_validus(_titulus(cx, "9")));
    CREDO_VERUM(aerarium_titulus_validus(_titulus(cx, "_a")));
    CREDO_VERUM(aerarium_titulus_validus(_titulus(cx, longus_bonus)));

    CREDO_FALSUM(aerarium_titulus_validus(vacua));
    CREDO_FALSUM(aerarium_titulus_validus(_titulus(cx, longus_malus)));
    CREDO_FALSUM(aerarium_titulus_validus(_titulus(cx, ".x")));
    CREDO_FALSUM(aerarium_titulus_validus(_titulus(cx, "-x")));
    CREDO_FALSUM(aerarium_titulus_validus(_titulus(cx, "A")));
    CREDO_FALSUM(aerarium_titulus_validus(_titulus(cx, "aZ")));
    CREDO_FALSUM(aerarium_titulus_validus(_titulus(cx, "a b")));
    CREDO_FALSUM(aerarium_titulus_validus(_titulus(cx, "a/b")));
    CREDO_FALSUM(aerarium_titulus_validus(_titulus(cx, "a\nb")));
    CREDO_FALSUM(aerarium_titulus_validus(_titulus(cx, "\xc3\xa9")));
    CREDO_FALSUM(aerarium_titulus_validus(_titulus(cx, "a~")));
    CREDO_FALSUM(aerarium_titulus_validus(_titulus(cx, "a`")));
    CREDO_FALSUM(aerarium_titulus_validus(_titulus(cx, "a{")));
    CREDO_FALSUM(aerarium_titulus_validus(_titulus(cx, "a:")));
    CREDO_FALSUM(aerarium_titulus_validus(_titulus(cx, "a,")));
}

interior vacuum
_sectio_capacitas (
    CredoContextus* cx)
{
        i8 clavis[AERARIUM_CLAVIS];
        i8 exitus[X + CUSTODES];
       i32 n;
       i32 k;
    chorda alpha = _titulus(cx, "alpha");
    chorda sigillatum;

    _clavis_fixa(clavis);
    sigillatum = aerarium_secretum_sigillare(clavis, alpha,
        (constans i8*)"0123456789", X, cx->piscina);
    CREDO_NECESSE(sigillatum.mensura > ZEPHYRUM);

    /* capsa octeto minor: FALSUM, nihil ultra eam scriptum */
    memset(exitus, 0x5a, magnitudo(exitus));
    n = 0x5a5a;
    CREDO_FALSUM(aerarium_secretum_aperire(clavis, alpha, sigillatum,
        exitus, IX, &n));
    CREDO_AEQUALIS_I32(n, ZEPHYRUM);
    CREDO_VERUM(_nulli(exitus, IX));
    per (k = IX; k < X + CUSTODES; k++)
    {
        CREDO_AEQUALIS_I32(exitus[k], 0x5a);
    }

    /* capsa exacta sufficit */
    memset(exitus, 0x5a, magnitudo(exitus));
    CREDO_VERUM(aerarium_secretum_aperire(clavis, alpha, sigillatum,
        exitus, X, &n));
    CREDO_AEQUALIS_I32(n, X);
    CREDO_OCTETI_AEQUALES(exitus, (constans i8*)"0123456789", X);
    per (k = X; k < X + CUSTODES; k++)
    {
        CREDO_AEQUALIS_I32(exitus[k], 0x5a);
    }

    /* capsa nulla, numerus nullus */
    n = 0x5a5a;
    CREDO_FALSUM(aerarium_secretum_aperire(clavis, alpha, sigillatum,
        NIHIL, ZEPHYRUM, &n));
    CREDO_AEQUALIS_I32(n, ZEPHYRUM);
    CREDO_FALSUM(aerarium_secretum_aperire(clavis, alpha, sigillatum,
        exitus, X, NIHIL));
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "iter", _sectio_iter, NIHIL, NIHIL, NIHIL, NIHIL },
    { "forma fixa", _sectio_forma_fixa, NIHIL, NIHIL, NIHIL, NIHIL },
    { "sal novus", _sectio_sal_novus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "phrasis falsa", _sectio_phrasis_falsa, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "claustrum laesum", _sectio_claustrum_laesum, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "caput alienum", _sectio_caput_alienum, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "fines lectoris", _sectio_fines_lectoris, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "phrasis brevis", _sectio_phrasis_brevis, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "secretum iter", _sectio_secretum_iter, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "secretum forma fixa", _sectio_secretum_forma_fixa, NIHIL, NIHIL,
        NIHIL,
        NIHIL },
    { "titulus ligatus", _sectio_titulus_ligatus, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "secretum laesum", _sectio_secretum_laesum, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "caput secreti alienum", _sectio_caput_secreti_alienum, NIHIL,
        NIHIL, NIHIL,
        NIHIL },
    { "clavis aliena", _sectio_clavis_aliena, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "tituli", _sectio_tituli, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "capacitas", _sectio_capacitas, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("aerarium", SECTIONES);
}
