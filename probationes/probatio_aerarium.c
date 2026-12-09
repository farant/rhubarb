/* probatio_aerarium.c - aerarium: clavis aerarii sub phrasi
 * (aerarium-plan T1), secretum unum sub clave aerarii (T2),
 * aerarium in disco (T3)
 *
 * CLAUSTRUM_AUREUM extra codicem nostrum computatum est:
 * probationes/fixa/aerarium/lector_independens.py (ChaCha20-Poly1305
 * Pythone puro ex RFC 8439) caput et sigillationem reficit. Argon2id
 * ibi NON reficitur: clavis ex pinna CLAVIS_PHRASIS sumitur (argon2id
 * domus contra RFC 9106 probatur), quam haec probatio ipsa per
 * argon2id_computare confirmat.
 * Claves et phrases hic fixae sunt, numquam verae. */
#include "postulata_posix.h"
#include "latina.h"
#include "piscina.h"
#include "credo.h"
#include "aerarium.h"
#include "aead.h"
#include "argon2id.h"
#include "chorda.h"
#include "sigillum.h"
#include "filum.h"
#include "iter_directoria.h"
#include "moneta.h"
#include "xar.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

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

/* ===== T3: aerarium in disco ===== */

#define VIA_PROBATIONIS  CCLVI
#define CAPSA_SECRETI    CXXVIII

/* radix nova sub /tmp (nondum creata) */
interior vacuum
_radix_nova (
    character* radix)
{
    character n[MONETA_NANOID_PLAGULAE_MENSURA];

    (vacuum)moneta_nanoid_plagulae(n);
    sprintf(radix, "/tmp/aerarium_probatio_%s", n);
}

interior vacuum
_via (
              character* via,
     constans character* radix,
     constans character* titulus)
{
    sprintf(via, "%s/%s", radix, titulus);
}

/* aerarium novum conditum et reseratum */
interior vacuum
_aerarium_novum (
    character* radix,
           i8* clavis)
{
    _radix_nova(radix);
    CREDO_NECESSE(aerarium_condere(radix, (constans i8*)PHRASIS_FIXA,
        PHRASIS_FIXA_N) == AERARIUM_BENE);
    CREDO_NECESSE(aerarium_reserare(radix, (constans i8*)PHRASIS_FIXA,
        PHRASIS_FIXA_N, clavis) == AERARIUM_BENE);
}

interior AerariumExitus
_ponere (
     constans character* radix,
            constans i8* clavis,
         CredoContextus* cx,
     constans character* titulus,
     constans character* secretum,
                    b32  renovare)
{
    redde aerarium_ponere(radix, clavis, _titulus(cx, titulus),
        (constans i8*)secretum, (i32)strlen(secretum), renovare);
}

/* secretum sub titulo litteris datis aequale est */
interior vacuum
_capitur (
     constans character* radix,
            constans i8* clavis,
        CredoContextus* cx,
     constans character* titulus,
     constans character* secretum)
{
     i8 capsa[CAPSA_SECRETI];
    i32 n = 0x5a5a;

    memset(capsa, 0x5a, magnitudo(capsa));
    CREDO_AEQUALIS_I32((i32)aerarium_capere(radix, clavis,
        _titulus(cx, titulus), capsa, CAPSA_SECRETI, &n),
        (i32)AERARIUM_BENE);
    CREDO_AEQUALIS_I32(n, (i32)strlen(secretum));
    si (n == (i32)strlen(secretum))
    {
        CREDO_OCTETI_AEQUALES(capsa, (constans i8*)secretum, n);
    }
}

/* captio exitu dato recusatur, capsa nulla */
interior vacuum
_non_capitur (
     constans character* radix,
            constans i8* clavis,
        CredoContextus* cx,
     constans character* titulus,
         AerariumExitus  exspectatus)
{
     i8 capsa[CAPSA_SECRETI];
    i32 n = 0x5a5a;

    memset(capsa, 0x5a, magnitudo(capsa));
    CREDO_AEQUALIS_I32((i32)aerarium_capere(radix, clavis,
        _titulus(cx, titulus), capsa, CAPSA_SECRETI, &n),
        (i32)exspectatus);
    CREDO_AEQUALIS_I32(n, ZEPHYRUM);
    CREDO_VERUM(_nulli(capsa, CAPSA_SECRETI));
}

interior b32
_continet (
                chorda  fenum,
    constans character* acus)
{
    i32 n = (i32)strlen(acus);
    i32 k;

    per (k = ZEPHYRUM; k + n <= fenum.mensura; k++)
    {
        si (memcmp(fenum.datum + k, acus, n) == ZEPHYRUM)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* numerus introituum directorii (omnium generum) */
interior i32
_introitus_numerare (
    constans character* radix,
               Piscina* p)
{
     DirectoriumIterator* iter = directorium_iterator_aperire(radix, p);
                     i32  numerus = ZEPHYRUM;

    si (!iter)
    {
        redde ZEPHYRUM;
    }
    dum (directorium_iterator_proximum(iter) != NIHIL)
    {
        numerus++;
    }
    directorium_iterator_claudere(iter);
    redde numerus;
}

interior vacuum
_sectio_condere (
    CredoContextus* cx)
{
      character radix[VIA_PROBATIONIS];
      character via[VIA_PROBATIONIS];
    FilumStatus st;
             i8 clavis[AERARIUM_CLAVIS];
             i8 altera[AERARIUM_CLAVIS];
         chorda ante;
         chorda post;

    _radix_nova(radix);
    _via(via, radix, "claustrum");

    CREDO_GRADUS("phrasis brevis nihil creat");
    CREDO_AEQUALIS_I32((i32)aerarium_condere(radix,
        (constans i8*)"undecim sig", XI), (i32)AERARIUM_PHRASIS_BREVIS);
    CREDO_FALSUM(filum_existit(via));

    CREDO_GRADUS("condere: 0700 et 0600");
    CREDO_AEQUALIS_I32((i32)aerarium_condere(radix,
        (constans i8*)PHRASIS_FIXA, PHRASIS_FIXA_N),
        (i32)AERARIUM_BENE);
    CREDO_NECESSE(filum_status(radix, &st));
    CREDO_VERUM(st.est_directorium);
    CREDO_AEQUALIS_I32((i32)(st.modus & 0777), (i32)0700);
    CREDO_NECESSE(filum_status(via, &st));
    CREDO_VERUM(st.est_filum);
    CREDO_AEQUALIS_I32((i32)(st.modus & 0777), (i32)0600);
    CREDO_AEQUALIS_I32((i32)st.mensura, AERARIUM_CLAUSTRUM_MENSURA);
    _via(via, radix, "claustrum.novum");
    CREDO_FALSUM(filum_existit(via));
    _via(via, radix, "claustrum");

    CREDO_GRADUS("iterum: iam adest, filum intactum");
    ante = filum_legere_totum(via, cx->piscina);
    CREDO_AEQUALIS_I32((i32)aerarium_condere(radix,
        (constans i8*)"alia phrasis longa", XVIII),
        (i32)AERARIUM_IAM_ADEST);
    post = filum_legere_totum(via, cx->piscina);
    CREDO_NECESSE(ante.mensura == AERARIUM_CLAUSTRUM_MENSURA
        && post.mensura == ante.mensura);
    CREDO_OCTETI_AEQUALES(ante.datum, post.datum, ante.mensura);

    CREDO_GRADUS("reserare");
    memset(clavis, ZEPHYRUM, magnitudo(clavis));
    CREDO_AEQUALIS_I32((i32)aerarium_reserare(radix,
        (constans i8*)PHRASIS_FIXA, PHRASIS_FIXA_N, clavis),
        (i32)AERARIUM_BENE);
    CREDO_FALSUM(_nulli(clavis, AERARIUM_CLAVIS));
    memset(altera, 0x5a, magnitudo(altera));
    CREDO_AEQUALIS_I32((i32)aerarium_reserare(radix,
        (constans i8*)"phrasis probationiz", PHRASIS_FIXA_N, altera),
        (i32)AERARIUM_PHRASIS);
    CREDO_VERUM(_nulli(altera, AERARIUM_CLAVIS));
    CREDO_AEQUALIS_I32((i32)aerarium_reserare(radix,
        (constans i8*)PHRASIS_FIXA, PHRASIS_FIXA_N, altera),
        (i32)AERARIUM_BENE);
    CREDO_OCTETI_AEQUALES(altera, clavis, AERARIUM_CLAVIS);
    (vacuum)filum_arborem_delere(radix);

    CREDO_GRADUS("clavis cuique aerario nova");
    _aerarium_novum(radix, altera);
    CREDO_VERUM(memcmp(altera, clavis, AERARIUM_CLAVIS) != ZEPHYRUM);
    (vacuum)filum_arborem_delere(radix);

    CREDO_GRADUS("directorium vacuum 0700 praeexsistens sufficit");
    _radix_nova(radix);
    CREDO_NECESSE(filum_directorium_creare_cum_modo(radix, 0700));
    CREDO_AEQUALIS_I32((i32)aerarium_condere(radix,
        (constans i8*)PHRASIS_FIXA, PHRASIS_FIXA_N),
        (i32)AERARIUM_BENE);
    (vacuum)filum_arborem_delere(radix);

    CREDO_GRADUS("directorium 0755 praeexsistens recusatur");
    _radix_nova(radix);
    _via(via, radix, "claustrum");
    CREDO_NECESSE(filum_directorium_creare_cum_modo(radix, 0755));
    CREDO_AEQUALIS_I32((i32)aerarium_condere(radix,
        (constans i8*)PHRASIS_FIXA, PHRASIS_FIXA_N),
        (i32)AERARIUM_MODUS);
    CREDO_FALSUM(filum_existit(via));
    CREDO_NECESSE(filum_status(radix, &st));
    CREDO_AEQUALIS_I32((i32)(st.modus & 0777), (i32)0755);
    (vacuum)filum_arborem_delere(radix);

    CREDO_GRADUS("parens absens");
    CREDO_AEQUALIS_I32((i32)aerarium_condere(
        "/tmp/aerarium_probatio_parens_absens/aerarium",
        (constans i8*)PHRASIS_FIXA, PHRASIS_FIXA_N),
        (i32)AERARIUM_SYSTEMA);
}

interior vacuum
_sectio_ponere_et_capere (
    CredoContextus* cx)
{
      character  radix[VIA_PROBATIONIS];
      character  via[VIA_PROBATIONIS];
      character  nexus[VIA_PROBATIONIS];
    FilumStatus  st;
             i8  clavis[AERARIUM_CLAVIS];
             i8  mixtum[CCC];
             i8  capsa[CCC];
            i32  n;
            i32  k;
            Xar* tituli = NIHIL;

    _aerarium_novum(radix, clavis);
    per (k = ZEPHYRUM; k < CCC; k++)
    {
        mixtum[k] = (i8)((k * VII) & 0xff);
    }

    CREDO_GRADUS("aerarium vacuum");
    CREDO_AEQUALIS_I32((i32)aerarium_enumerare(radix, &tituli,
        cx->piscina), (i32)AERARIUM_BENE);
    CREDO_NECESSE(tituli != NIHIL);
    CREDO_AEQUALIS_I32(xar_numerus(tituli), ZEPHYRUM);

    CREDO_GRADUS("tria secreta");
    CREDO_AEQUALIS_I32((i32)_ponere(radix, clavis, cx, "beta",
        "secretum-beta-0002", FALSUM), (i32)AERARIUM_BENE);
    CREDO_AEQUALIS_I32((i32)_ponere(radix, clavis, cx, "gamma.x_y-9",
        "g", FALSUM), (i32)AERARIUM_BENE);
    CREDO_AEQUALIS_I32((i32)aerarium_ponere(radix, clavis,
        _titulus(cx, "alpha"), mixtum, CCC, FALSUM),
        (i32)AERARIUM_BENE);
    _capitur(radix, clavis, cx, "beta", "secretum-beta-0002");
    _capitur(radix, clavis, cx, "gamma.x_y-9", "g");
    n = ZEPHYRUM;
    CREDO_AEQUALIS_I32((i32)aerarium_capere(radix, clavis,
        _titulus(cx, "alpha"), capsa, CCC, &n), (i32)AERARIUM_BENE);
    CREDO_AEQUALIS_I32(n, CCC);
    CREDO_OCTETI_AEQUALES(capsa, mixtum, CCC);

    CREDO_GRADUS("plagulae 0600, nullum .novum");
    _via(via, radix, "beta.secretum");
    CREDO_NECESSE(filum_status(via, &st));
    CREDO_AEQUALIS_I32((i32)(st.modus & 0777), (i32)0600);
    CREDO_AEQUALIS_I32((i32)st.mensura,
        AERARIUM_SECRETI_CAPUT + XVIII + AERARIUM_SIGNUM);
    _via(via, radix, "beta.secretum.novum");
    CREDO_FALSUM(filum_existit(via));

    CREDO_GRADUS("enumerare: ordinata, aliena omissa");
    _via(via, radix, "nota.txt");
    CREDO_NECESSE(filum_scribere_literis(via, "aliena"));
    _via(via, radix, "delta.secretum.novum");
    CREDO_NECESSE(filum_scribere_literis(via, "fragmentum"));
    _via(via, radix, "Malus.secretum");
    CREDO_NECESSE(filum_scribere_literis(via, "aliena"));
    _via(via, radix, ".secretum");
    CREDO_NECESSE(filum_scribere_literis(via, "aliena"));
    _via(via, radix, "cella.secretum");
    CREDO_NECESSE(filum_directorium_creare(via));
    _via(via, radix, "beta.secretum");
    _via(nexus, radix, "nexus.secretum");
    /* <tolera codex="SCRIPTURA_PRAETERITA" (>nexus symbolicus ut
     * fixura probationis (filum nexum non creat) */
    CREDO_NECESSE(symlink(via, nexus) == ZEPHYRUM);
    tituli = NIHIL;
    CREDO_AEQUALIS_I32((i32)aerarium_enumerare(radix, &tituli,
        cx->piscina), (i32)AERARIUM_BENE);
    CREDO_NECESSE(tituli != NIHIL && xar_numerus(tituli) == III);
    CREDO_CHORDA_AEQUALIS_LITERIS(*(chorda*)xar_obtinere(tituli,
        ZEPHYRUM), "alpha");
    CREDO_CHORDA_AEQUALIS_LITERIS(*(chorda*)xar_obtinere(tituli, I),
        "beta");
    CREDO_CHORDA_AEQUALIS_LITERIS(*(chorda*)xar_obtinere(tituli, II),
        "gamma.x_y-9");

    CREDO_GRADUS("absens, titulus malus, mensura mala");
    _non_capitur(radix, clavis, cx, "delta", AERARIUM_ABEST);
    _non_capitur(radix, clavis, cx, "Malus", AERARIUM_TITULUS);
    _non_capitur(radix, clavis, cx, "../beta", AERARIUM_TITULUS);
    CREDO_AEQUALIS_I32((i32)_ponere(radix, clavis, cx, "a/b", "x",
        FALSUM), (i32)AERARIUM_TITULUS);
    CREDO_AEQUALIS_I32((i32)_ponere(radix, clavis, cx, "vacuum", "",
        FALSUM), (i32)AERARIUM_MENSURA);
    _via(via, radix, "vacuum.secretum");
    CREDO_FALSUM(filum_existit(via));
    memset(capsa, 0x5a, magnitudo(capsa));
    n = 0x5a5a;
    CREDO_AEQUALIS_I32((i32)aerarium_capere(radix, clavis,
        _titulus(cx, "alpha"), capsa, CCXCIX, &n),
        (i32)AERARIUM_MENSURA);
    CREDO_AEQUALIS_I32(n, ZEPHYRUM);
    CREDO_VERUM(_nulli(capsa, CCXCIX));
    CREDO_AEQUALIS_I32(capsa[CCXCIX], 0x5a);

    CREDO_GRADUS("clavis aliena: laesum");
    clavis[ZEPHYRUM] = (i8)(clavis[ZEPHYRUM] ^ I);
    _non_capitur(radix, clavis, cx, "beta", AERARIUM_LAESUM);
    (vacuum)filum_arborem_delere(radix);
}

interior vacuum
_sectio_renovare (
    CredoContextus* cx)
{
      character radix[VIA_PROBATIONIS];
      character via[VIA_PROBATIONIS];
    FilumStatus st;
             i8 clavis[AERARIUM_CLAVIS];

    _aerarium_novum(radix, clavis);
    CREDO_NECESSE(_ponere(radix, clavis, cx, "alpha", "vetus-secretum",
        FALSUM) == AERARIUM_BENE);

    CREDO_GRADUS("sine renovare recusatur, vetus manet");
    CREDO_AEQUALIS_I32((i32)_ponere(radix, clavis, cx, "alpha",
        "novum-secretum-longius", FALSUM), (i32)AERARIUM_IAM_ADEST);
    _capitur(radix, clavis, cx, "alpha", "vetus-secretum");
    _via(via, radix, "alpha.secretum.novum");
    CREDO_FALSUM(filum_existit(via));

    CREDO_GRADUS("cum renovare substituitur");
    CREDO_AEQUALIS_I32((i32)_ponere(radix, clavis, cx, "alpha",
        "novum-secretum-longius", VERUM), (i32)AERARIUM_BENE);
    _capitur(radix, clavis, cx, "alpha", "novum-secretum-longius");
    CREDO_FALSUM(filum_existit(via));
    _via(via, radix, "alpha.secretum");
    CREDO_NECESSE(filum_status(via, &st));
    CREDO_AEQUALIS_I32((i32)(st.modus & 0777), (i32)0600);

    CREDO_GRADUS("renovare titulum absentem creat");
    CREDO_AEQUALIS_I32((i32)_ponere(radix, clavis, cx, "beta", "b",
        VERUM), (i32)AERARIUM_BENE);
    _capitur(radix, clavis, cx, "beta", "b");
    (vacuum)filum_arborem_delere(radix);
}

interior vacuum
_sectio_delere (
    CredoContextus* cx)
{
    character  radix[VIA_PROBATIONIS];
    character  via[VIA_PROBATIONIS];
           i8  clavis[AERARIUM_CLAVIS];
          Xar* tituli = NIHIL;

    _aerarium_novum(radix, clavis);
    CREDO_NECESSE(_ponere(radix, clavis, cx, "alpha", "a", FALSUM)
        == AERARIUM_BENE);
    CREDO_NECESSE(_ponere(radix, clavis, cx, "beta", "b", FALSUM)
        == AERARIUM_BENE);

    CREDO_AEQUALIS_I32((i32)aerarium_delere(radix,
        _titulus(cx, "alpha")), (i32)AERARIUM_BENE);
    _via(via, radix, "alpha.secretum");
    CREDO_FALSUM(filum_existit(via));
    _non_capitur(radix, clavis, cx, "alpha", AERARIUM_ABEST);
    _capitur(radix, clavis, cx, "beta", "b");
    CREDO_AEQUALIS_I32((i32)aerarium_enumerare(radix, &tituli,
        cx->piscina), (i32)AERARIUM_BENE);
    CREDO_NECESSE(tituli != NIHIL && xar_numerus(tituli) == I);
    CREDO_CHORDA_AEQUALIS_LITERIS(*(chorda*)xar_obtinere(tituli,
        ZEPHYRUM), "beta");

    CREDO_AEQUALIS_I32((i32)aerarium_delere(radix,
        _titulus(cx, "alpha")), (i32)AERARIUM_ABEST);
    CREDO_AEQUALIS_I32((i32)aerarium_delere(radix,
        _titulus(cx, "../claustrum")), (i32)AERARIUM_TITULUS);
    /* claustrum per delere attingi nequit */
    CREDO_AEQUALIS_I32((i32)aerarium_delere(radix,
        _titulus(cx, "claustrum")), (i32)AERARIUM_ABEST);
    _via(via, radix, "claustrum");
    CREDO_VERUM(filum_existit(via));
    (vacuum)filum_arborem_delere(radix);
}

interior vacuum
_sectio_phrasis_mutata (
    CredoContextus* cx)
{
    constans character* nova = "phrasis altera nova";
             character  radix[VIA_PROBATIONIS];
             character  via[VIA_PROBATIONIS];
                    i8  clavis[AERARIUM_CLAVIS];
                    i8  altera[AERARIUM_CLAVIS];
                chorda  ante_alpha;
                chorda  ante_beta;
                chorda  ante_claustrum;
                chorda  post;
           FilumStatus  st;

    _aerarium_novum(radix, clavis);
    CREDO_NECESSE(_ponere(radix, clavis, cx, "alpha", "secretum-a",
        FALSUM) == AERARIUM_BENE);
    CREDO_NECESSE(_ponere(radix, clavis, cx, "beta", "secretum-b",
        FALSUM) == AERARIUM_BENE);
    _via(via, radix, "alpha.secretum");
    ante_alpha = filum_legere_totum(via, cx->piscina);
    _via(via, radix, "beta.secretum");
    ante_beta = filum_legere_totum(via, cx->piscina);
    _via(via, radix, "claustrum");
    ante_claustrum = filum_legere_totum(via, cx->piscina);

    CREDO_GRADUS("phrasis vetus falsa: nihil mutatur");
    CREDO_AEQUALIS_I32((i32)aerarium_phrasim_mutare(radix,
        (constans i8*)"phrasis probationiz", PHRASIS_FIXA_N,
        (constans i8*)nova, (i32)strlen(nova)), (i32)AERARIUM_PHRASIS);
    post = filum_legere_totum(via, cx->piscina);
    CREDO_NECESSE(post.mensura == AERARIUM_CLAUSTRUM_MENSURA);
    CREDO_OCTETI_AEQUALES(post.datum, ante_claustrum.datum,
        post.mensura);

    CREDO_GRADUS("phrasis nova brevis: nihil mutatur");
    CREDO_AEQUALIS_I32((i32)aerarium_phrasim_mutare(radix,
        (constans i8*)PHRASIS_FIXA, PHRASIS_FIXA_N,
        (constans i8*)"undecim sig", XI),
        (i32)AERARIUM_PHRASIS_BREVIS);
    post = filum_legere_totum(via, cx->piscina);
    CREDO_NECESSE(post.mensura == AERARIUM_CLAUSTRUM_MENSURA);
    CREDO_OCTETI_AEQUALES(post.datum, ante_claustrum.datum,
        post.mensura);

    CREDO_GRADUS("mutare");
    CREDO_AEQUALIS_I32((i32)aerarium_phrasim_mutare(radix,
        (constans i8*)PHRASIS_FIXA, PHRASIS_FIXA_N,
        (constans i8*)nova, (i32)strlen(nova)), (i32)AERARIUM_BENE);
    CREDO_NECESSE(filum_status(via, &st));
    CREDO_AEQUALIS_I32((i32)(st.modus & 0777), (i32)0600);
    post = filum_legere_totum(via, cx->piscina);
    CREDO_NECESSE(post.mensura == AERARIUM_CLAUSTRUM_MENSURA);
    CREDO_VERUM(memcmp(post.datum, ante_claustrum.datum, post.mensura)
        != ZEPHYRUM);
    _via(via, radix, "claustrum.novum");
    CREDO_FALSUM(filum_existit(via));

    CREDO_GRADUS("vetus recusatur, nova eandem clavem dat");
    memset(altera, 0x5a, magnitudo(altera));
    CREDO_AEQUALIS_I32((i32)aerarium_reserare(radix,
        (constans i8*)PHRASIS_FIXA, PHRASIS_FIXA_N, altera),
        (i32)AERARIUM_PHRASIS);
    CREDO_VERUM(_nulli(altera, AERARIUM_CLAVIS));
    CREDO_AEQUALIS_I32((i32)aerarium_reserare(radix,
        (constans i8*)nova, (i32)strlen(nova), altera),
        (i32)AERARIUM_BENE);
    CREDO_OCTETI_AEQUALES(altera, clavis, AERARIUM_CLAVIS);

    CREDO_GRADUS("secreta intacta et aperta");
    _via(via, radix, "alpha.secretum");
    post = filum_legere_totum(via, cx->piscina);
    CREDO_NECESSE(post.mensura == ante_alpha.mensura);
    CREDO_OCTETI_AEQUALES(post.datum, ante_alpha.datum, post.mensura);
    _via(via, radix, "beta.secretum");
    post = filum_legere_totum(via, cx->piscina);
    CREDO_NECESSE(post.mensura == ante_beta.mensura);
    CREDO_OCTETI_AEQUALES(post.datum, ante_beta.datum, post.mensura);
    _capitur(radix, altera, cx, "alpha", "secretum-a");
    _capitur(radix, altera, cx, "beta", "secretum-b");
    (vacuum)filum_arborem_delere(radix);
}

interior vacuum
_sectio_recusationes (
    CredoContextus* cx)
{
      character  radix[VIA_PROBATIONIS];
      character  absens[VIA_PROBATIONIS];
      character  via[VIA_PROBATIONIS];
      character  alia[VIA_PROBATIONIS];
      character  extra[VIA_PROBATIONIS];
             i8  clavis[AERARIUM_CLAVIS];
             i8  altera[AERARIUM_CLAVIS];
         chorda  plagula;
            Xar* tituli = NIHIL;
    FilumStatus  st;

    _aerarium_novum(radix, clavis);
    CREDO_NECESSE(_ponere(radix, clavis, cx, "alpha", "secretum-a",
        FALSUM) == AERARIUM_BENE);
    CREDO_NECESSE(_ponere(radix, clavis, cx, "beta", "secretum-b",
        FALSUM) == AERARIUM_BENE);

    CREDO_GRADUS("claustrum modo latiore");
    _via(via, radix, "claustrum");
    CREDO_NECESSE(filum_modum_ponere(via, 0644));
    memset(altera, 0x5a, magnitudo(altera));
    CREDO_AEQUALIS_I32((i32)aerarium_reserare(radix,
        (constans i8*)PHRASIS_FIXA, PHRASIS_FIXA_N, altera),
        (i32)AERARIUM_MODUS);
    CREDO_VERUM(_nulli(altera, AERARIUM_CLAVIS));
    CREDO_AEQUALIS_I32((i32)aerarium_phrasim_mutare(radix,
        (constans i8*)PHRASIS_FIXA, PHRASIS_FIXA_N,
        (constans i8*)"phrasis altera nova", XIX),
        (i32)AERARIUM_MODUS);
    CREDO_NECESSE(filum_modum_ponere(via, 0640));
    CREDO_AEQUALIS_I32((i32)aerarium_reserare(radix,
        (constans i8*)PHRASIS_FIXA, PHRASIS_FIXA_N, altera),
        (i32)AERARIUM_MODUS);
    CREDO_NECESSE(filum_modum_ponere(via, 0600));
    CREDO_AEQUALIS_I32((i32)aerarium_reserare(radix,
        (constans i8*)PHRASIS_FIXA, PHRASIS_FIXA_N, altera),
        (i32)AERARIUM_BENE);

    CREDO_GRADUS("secretum modo latiore");
    _via(via, radix, "alpha.secretum");
    CREDO_NECESSE(filum_modum_ponere(via, 0644));
    _non_capitur(radix, clavis, cx, "alpha", AERARIUM_MODUS);
    CREDO_NECESSE(filum_modum_ponere(via, 0600));
    _capitur(radix, clavis, cx, "alpha", "secretum-a");

    CREDO_GRADUS("directorium pro secreto");
    _via(alia, radix, "cella.secretum");
    CREDO_NECESSE(filum_directorium_creare_cum_modo(alia, 0700));
    _non_capitur(radix, clavis, cx, "cella", AERARIUM_MODUS);
    CREDO_AEQUALIS_I32((i32)aerarium_delere(radix,
        _titulus(cx, "cella")), (i32)AERARIUM_MODUS);
    CREDO_VERUM(filum_directorium_existit(alia));
    CREDO_AEQUALIS_I32((i32)_ponere(radix, clavis, cx, "cella", "c",
        FALSUM), (i32)AERARIUM_IAM_ADEST);

    CREDO_GRADUS("nexus pro secreto");
    _via(alia, radix, "nexus.secretum");
    /* <tolera codex="SCRIPTURA_PRAETERITA" (>nexus symbolicus ut
     * fixura probationis (filum nexum non creat) */
    CREDO_NECESSE(symlink(via, alia) == ZEPHYRUM);
    _non_capitur(radix, clavis, cx, "nexus", AERARIUM_MODUS);
    /* sine renovare: iam adest; cum renovare: nexus ipse cedit,
     * destinatio intacta */
    CREDO_AEQUALIS_I32((i32)_ponere(radix, clavis, cx, "nexus", "n",
        FALSUM), (i32)AERARIUM_IAM_ADEST);
    CREDO_AEQUALIS_I32((i32)_ponere(radix, clavis, cx, "nexus", "n",
        VERUM), (i32)AERARIUM_BENE);
    _capitur(radix, clavis, cx, "nexus", "n");
    _capitur(radix, clavis, cx, "alpha", "secretum-a");

    CREDO_GRADUS("plagula laesa, truncata, sub alio nomine");
    plagula = filum_legere_totum(via, cx->piscina);
    CREDO_NECESSE(plagula.mensura > AERARIUM_SECRETI_CAPUT);
    _via(alia, radix, "gamma.secretum");
    CREDO_NECESSE(filum_scribere(alia, plagula));
    CREDO_NECESSE(filum_modum_ponere(alia, 0600));
    _non_capitur(radix, clavis, cx, "gamma", AERARIUM_LAESUM);
    plagula.datum[AERARIUM_SECRETI_CAPUT] =
        (i8)(plagula.datum[AERARIUM_SECRETI_CAPUT] ^ I);
    CREDO_NECESSE(filum_scribere(alia, plagula));
    _non_capitur(radix, clavis, cx, "gamma", AERARIUM_LAESUM);
    plagula.mensura = AERARIUM_SECRETI_CAPUT + AERARIUM_SIGNUM;
    CREDO_NECESSE(filum_scribere(alia, plagula));
    _non_capitur(radix, clavis, cx, "gamma", AERARIUM_LAESUM);
    plagula.mensura = X;
    CREDO_NECESSE(filum_scribere(alia, plagula));
    _non_capitur(radix, clavis, cx, "gamma", AERARIUM_LAESUM);

    CREDO_GRADUS("claustrum truncatum et auctum");
    _via(via, radix, "claustrum");
    plagula = filum_legere_totum(via, cx->piscina);
    CREDO_NECESSE(plagula.mensura == AERARIUM_CLAUSTRUM_MENSURA);
    _via(extra, radix, "claustrum.servatum");
    CREDO_NECESSE(filum_scribere(extra, plagula));
    plagula.mensura = C;
    CREDO_NECESSE(filum_scribere(via, plagula));
    CREDO_NECESSE(filum_modum_ponere(via, 0600));
    memset(altera, 0x5a, magnitudo(altera));
    CREDO_AEQUALIS_I32((i32)aerarium_reserare(radix,
        (constans i8*)PHRASIS_FIXA, PHRASIS_FIXA_N, altera),
        (i32)AERARIUM_LAESUM);
    CREDO_VERUM(_nulli(altera, AERARIUM_CLAVIS));
    CREDO_NECESSE(filum_scribere_literis(via,
        "0123456789012345678901234567890123456789012345678901234567890"
        "0123456789012345678901234567890123456789012345678901234567890"
        "0123456789012345678901234567890123456789"));
    CREDO_AEQUALIS_I32((i32)aerarium_reserare(radix,
        (constans i8*)PHRASIS_FIXA, PHRASIS_FIXA_N, altera),
        (i32)AERARIUM_LAESUM);

    CREDO_GRADUS("nexus pro claustro");
    CREDO_NECESSE(filum_delere(via));
    CREDO_NECESSE(filum_modum_ponere(extra, 0600));
    /* <tolera codex="SCRIPTURA_PRAETERITA" (>nexus symbolicus ut
     * fixura probationis (filum nexum non creat) */
    CREDO_NECESSE(symlink(extra, via) == ZEPHYRUM);
    memset(altera, 0x5a, magnitudo(altera));
    CREDO_AEQUALIS_I32((i32)aerarium_reserare(radix,
        (constans i8*)PHRASIS_FIXA, PHRASIS_FIXA_N, altera),
        (i32)AERARIUM_MODUS);
    CREDO_VERUM(_nulli(altera, AERARIUM_CLAVIS));
    /* condere super nexum: iam adest, nexus manet */
    CREDO_AEQUALIS_I32((i32)aerarium_condere(radix,
        (constans i8*)PHRASIS_FIXA, PHRASIS_FIXA_N),
        (i32)AERARIUM_IAM_ADEST);
    CREDO_NECESSE(filum_delere(via));
    CREDO_NECESSE(filum_movere(extra, via));
    CREDO_AEQUALIS_I32((i32)aerarium_reserare(radix,
        (constans i8*)PHRASIS_FIXA, PHRASIS_FIXA_N, altera),
        (i32)AERARIUM_BENE);

    CREDO_GRADUS("directorium modo latiore: omnia recusantur");
    CREDO_NECESSE(filum_modum_ponere(radix, 0755));
    CREDO_AEQUALIS_I32((i32)aerarium_reserare(radix,
        (constans i8*)PHRASIS_FIXA, PHRASIS_FIXA_N, altera),
        (i32)AERARIUM_MODUS);
    CREDO_VERUM(_nulli(altera, AERARIUM_CLAVIS));
    _non_capitur(radix, clavis, cx, "alpha", AERARIUM_MODUS);
    CREDO_AEQUALIS_I32((i32)_ponere(radix, clavis, cx, "delta", "d",
        FALSUM), (i32)AERARIUM_MODUS);
    _via(alia, radix, "delta.secretum");
    CREDO_FALSUM(filum_existit(alia));
    CREDO_AEQUALIS_I32((i32)aerarium_enumerare(radix, &tituli,
        cx->piscina), (i32)AERARIUM_MODUS);
    CREDO_AEQUALIS_I32((i32)aerarium_delere(radix,
        _titulus(cx, "alpha")), (i32)AERARIUM_MODUS);
    CREDO_AEQUALIS_I32((i32)aerarium_phrasim_mutare(radix,
        (constans i8*)PHRASIS_FIXA, PHRASIS_FIXA_N,
        (constans i8*)"phrasis altera nova", XIX),
        (i32)AERARIUM_MODUS);
    CREDO_NECESSE(filum_modum_ponere(radix, 0700));
    _capitur(radix, clavis, cx, "alpha", "secretum-a");

    CREDO_GRADUS("radix nexus est");
    _radix_nova(absens);
    /* <tolera codex="SCRIPTURA_PRAETERITA" (>nexus symbolicus ut
     * fixura probationis (filum nexum non creat) */
    CREDO_NECESSE(symlink(radix, absens) == ZEPHYRUM);
    CREDO_AEQUALIS_I32((i32)aerarium_reserare(absens,
        (constans i8*)PHRASIS_FIXA, PHRASIS_FIXA_N, altera),
        (i32)AERARIUM_MODUS);
    CREDO_NECESSE(filum_delere(absens));

    CREDO_GRADUS("radix filum est");
    CREDO_NECESSE(filum_scribere_literis(absens, "filum"));
    CREDO_NECESSE(filum_modum_ponere(absens, 0600));
    CREDO_AEQUALIS_I32((i32)aerarium_reserare(absens,
        (constans i8*)PHRASIS_FIXA, PHRASIS_FIXA_N, altera),
        (i32)AERARIUM_MODUS);
    CREDO_AEQUALIS_I32((i32)aerarium_condere(absens,
        (constans i8*)PHRASIS_FIXA, PHRASIS_FIXA_N),
        (i32)AERARIUM_MODUS);
    CREDO_NECESSE(filum_delere(absens));

    CREDO_GRADUS("aerarium absens");
    memset(altera, 0x5a, magnitudo(altera));
    CREDO_AEQUALIS_I32((i32)aerarium_reserare(absens,
        (constans i8*)PHRASIS_FIXA, PHRASIS_FIXA_N, altera),
        (i32)AERARIUM_ABEST);
    CREDO_VERUM(_nulli(altera, AERARIUM_CLAVIS));
    _non_capitur(absens, clavis, cx, "alpha", AERARIUM_ABEST);
    CREDO_AEQUALIS_I32((i32)_ponere(absens, clavis, cx, "alpha", "a",
        FALSUM), (i32)AERARIUM_ABEST);
    CREDO_FALSUM(filum_status(absens, &st));
    CREDO_AEQUALIS_I32((i32)aerarium_enumerare(absens, &tituli,
        cx->piscina), (i32)AERARIUM_ABEST);
    CREDO_AEQUALIS_I32((i32)aerarium_delere(absens,
        _titulus(cx, "alpha")), (i32)AERARIUM_ABEST);
    CREDO_AEQUALIS_I32((i32)aerarium_phrasim_mutare(absens,
        (constans i8*)PHRASIS_FIXA, PHRASIS_FIXA_N,
        (constans i8*)"phrasis altera nova", XIX),
        (i32)AERARIUM_ABEST);

    CREDO_GRADUS("directorium sine claustro");
    CREDO_NECESSE(filum_directorium_creare_cum_modo(absens, 0700));
    CREDO_AEQUALIS_I32((i32)aerarium_reserare(absens,
        (constans i8*)PHRASIS_FIXA, PHRASIS_FIXA_N, altera),
        (i32)AERARIUM_ABEST);
    (vacuum)filum_arborem_delere(absens);
    (vacuum)filum_arborem_delere(radix);
}

interior vacuum
_sectio_scriptura_interrupta (
    CredoContextus* cx)
{
    character radix[VIA_PROBATIONIS];
    character via[VIA_PROBATIONIS];
    character extra[VIA_PROBATIONIS];
           i8 clavis[AERARIUM_CLAVIS];
           i8 altera[AERARIUM_CLAVIS];
       chorda lectum;

    _aerarium_novum(radix, clavis);
    CREDO_NECESSE(_ponere(radix, clavis, cx, "alpha", "secretum-a",
        FALSUM) == AERARIUM_BENE);

    CREDO_GRADUS("fragmenta relicta: vetera aperiuntur");
    _via(via, radix, "claustrum.novum");
    CREDO_NECESSE(filum_scribere_literis(via, "fragmentum ruinae"));
    _via(via, radix, "alpha.secretum.novum");
    CREDO_NECESSE(filum_scribere_literis(via, "fragmentum ruinae"));
    CREDO_AEQUALIS_I32((i32)aerarium_reserare(radix,
        (constans i8*)PHRASIS_FIXA, PHRASIS_FIXA_N, altera),
        (i32)AERARIUM_BENE);
    _capitur(radix, clavis, cx, "alpha", "secretum-a");

    CREDO_GRADUS("scriptura proxima succedit, nullum .novum");
    CREDO_AEQUALIS_I32((i32)_ponere(radix, clavis, cx, "alpha",
        "secretum-novum", VERUM), (i32)AERARIUM_BENE);
    _capitur(radix, clavis, cx, "alpha", "secretum-novum");
    CREDO_FALSUM(filum_existit(via));
    CREDO_AEQUALIS_I32((i32)aerarium_phrasim_mutare(radix,
        (constans i8*)PHRASIS_FIXA, PHRASIS_FIXA_N,
        (constans i8*)"phrasis altera nova", XIX), (i32)AERARIUM_BENE);
    _via(via, radix, "claustrum.novum");
    CREDO_FALSUM(filum_existit(via));
    CREDO_AEQUALIS_I32((i32)aerarium_reserare(radix,
        (constans i8*)"phrasis altera nova", XIX, altera),
        (i32)AERARIUM_BENE);
    CREDO_OCTETI_AEQUALES(altera, clavis, AERARIUM_CLAVIS);

    CREDO_GRADUS("fragmentum relictum titulo novo (sine renovare)");
    _via(via, radix, "beta.secretum.novum");
    CREDO_NECESSE(filum_scribere_literis(via, "fragmentum ruinae"));
    CREDO_AEQUALIS_I32((i32)_ponere(radix, clavis, cx, "beta", "b",
        FALSUM), (i32)AERARIUM_BENE);
    _capitur(radix, clavis, cx, "beta", "b");
    CREDO_FALSUM(filum_existit(via));

    CREDO_GRADUS(".novum nexus ad filum externum: externum intactum");
    _radix_nova(extra);
    CREDO_NECESSE(filum_scribere_literis(extra, "externum"));
    _via(via, radix, "alpha.secretum.novum");
    /* <tolera codex="SCRIPTURA_PRAETERITA" (>nexus symbolicus ut
     * fixura probationis (filum nexum non creat) */
    CREDO_NECESSE(symlink(extra, via) == ZEPHYRUM);
    CREDO_AEQUALIS_I32((i32)_ponere(radix, clavis, cx, "alpha",
        "secretum-tertium", VERUM), (i32)AERARIUM_BENE);
    _capitur(radix, clavis, cx, "alpha", "secretum-tertium");
    lectum = filum_legere_totum(extra, cx->piscina);
    CREDO_CHORDA_AEQUALIS_LITERIS(lectum, "externum");
    (vacuum)filum_delere(extra);
    (vacuum)filum_arborem_delere(radix);
}

/* post omnia opera: nullum filum sub radice secretum aut phrasim
 * planam continet */
interior vacuum
_sectio_nihil_planum (
    CredoContextus* cx)
{
    constans character* secreta[] = {
        "secretum-primum-AAAA", "secretum-alterum-BBBB",
        "secretum-tertium-CCCC", PHRASIS_FIXA, "phrasis altera nova"
    };
    constans character* fila[] = {
        "claustrum", "alpha.secretum", "beta.secretum"
    };
    character  radix[VIA_PROBATIONIS];
    character  via[VIA_PROBATIONIS];
           i8  clavis[AERARIUM_CLAVIS];
       chorda  lectum;
          Xar* tituli = NIHIL;
          i32  k;
          i32  j;

    lectum = chorda_ex_literis("ante secretum-primum-AAAA post",
        cx->piscina);
    CREDO_VERUM(_continet(lectum, secreta[ZEPHYRUM]));
    CREDO_FALSUM(_continet(lectum, secreta[I]));
    _aerarium_novum(radix, clavis);
    CREDO_NECESSE(_ponere(radix, clavis, cx, "alpha", secreta[ZEPHYRUM],
        FALSUM) == AERARIUM_BENE);
    CREDO_NECESSE(_ponere(radix, clavis, cx, "beta", secreta[I], FALSUM)
        == AERARIUM_BENE);
    CREDO_NECESSE(_ponere(radix, clavis, cx, "gamma", secreta[I],
        FALSUM) == AERARIUM_BENE);
    CREDO_NECESSE(_ponere(radix, clavis, cx, "alpha", secreta[II],
        VERUM) == AERARIUM_BENE);
    CREDO_NECESSE(aerarium_delere(radix, _titulus(cx, "gamma"))
        == AERARIUM_BENE);
    CREDO_NECESSE(aerarium_phrasim_mutare(radix,
        (constans i8*)PHRASIS_FIXA, PHRASIS_FIXA_N,
        (constans i8*)"phrasis altera nova", XIX) == AERARIUM_BENE);
    _capitur(radix, clavis, cx, "alpha", secreta[II]);

    /* in directorio haec tria fila sola */
    CREDO_NECESSE(aerarium_enumerare(radix, &tituli, cx->piscina)
        == AERARIUM_BENE);
    CREDO_AEQUALIS_I32(xar_numerus(tituli), II);
    CREDO_AEQUALIS_I32(_introitus_numerare(radix, cx->piscina), III);
    per (k = ZEPHYRUM; k < III; k++)
    {
        _via(via, radix, fila[k]);
        lectum = filum_legere_totum(via, cx->piscina);
        CREDO_VERUM(lectum.mensura > ZEPHYRUM);
        per (j = ZEPHYRUM; j < V; j++)
        {
            CREDO_FALSUM(_continet(lectum, secreta[j]));
        }
    }
    (vacuum)filum_arborem_delere(radix);
}

/* sententia cuique exitui: non vacua, inter se diversae */
interior vacuum
_sectio_nomina_exituum (
    CredoContextus* cx)
{
    i32 k;
    i32 j;

    (vacuum)cx;
    per (k = ZEPHYRUM; k <= (i32)AERARIUM_SYSTEMA; k++)
    {
        constans character* a =
            aerarium_exitus_nomen((AerariumExitus)k);

        CREDO_NECESSE(a != NIHIL);
        CREDO_VERUM(strlen(a) > ZEPHYRUM);
        CREDO_VERUM(strcmp(a, "exitus ignotus") != ZEPHYRUM);
        per (j = ZEPHYRUM; j < k; j++)
        {
            CREDO_VERUM(strcmp(a,
                aerarium_exitus_nomen((AerariumExitus)j)) != ZEPHYRUM);
        }
    }
    CREDO_VERUM(strcmp(aerarium_exitus_nomen((AerariumExitus)XCIX),
        "exitus ignotus") == ZEPHYRUM);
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
    { "condere", _sectio_condere, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "ponere et capere", _sectio_ponere_et_capere, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "renovare", _sectio_renovare, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "delere", _sectio_delere, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "phrasis mutata", _sectio_phrasis_mutata, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "recusationes", _sectio_recusationes, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "scriptura interrupta", _sectio_scriptura_interrupta, NIHIL,
        NIHIL, NIHIL,
        NIHIL },
    { "nihil planum in disco", _sectio_nihil_planum, NIHIL, NIHIL,
        NIHIL,
        NIHIL },
    { "nomina exituum", _sectio_nomina_exituum, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("aerarium", SECTIONES);
}
