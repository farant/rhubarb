/* probatio_aerarium.c - aerarium: clavis aerarii sub phrasi
 * (aerarium-plan T1)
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
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("aerarium", SECTIONES);
}
