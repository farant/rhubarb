/* flatura.c - DEFLATE/gzip Compressio et Decompressio
 *
 * Implementatio DEFLATE (RFC 1951) et gzip (RFC 1952).
 */

#include "flatura.h"
#include <string.h>
#include <stdio.h>

/* Debug flag - set to 1 to enable debug output */
#define FLATURA_DEBUG 0


/* ========================================================================
 * CONSTANTIAE INTERNAE
 * ======================================================================== */

#define FLATURA_LITERAE_MAXIMA      286         /* 286 literal/length codes */
#define FLATURA_DISTANTIAE_MAXIMA   XXX         /* 30 distance codes */
#define FLATURA_CODEX_LONGITUDO_MAXIMA  XIX     /* 19 code length codes */
#define FLATURA_BITS_MAXIMA         XV          /* 15 max Huffman code length */
#define FLATURA_END_BLOCK           256         /* End of block symbol */
#define FLATURA_FIRST_LEN           257         /* First length symbol */

/* Numerus bitorum legendorum/scribendorum uno ictu. Fines censiti
 * (liturgia 01KYN533VY): literales I-XVI, tabulae extra-bitorum
 * ZEPHYRUM ferunt (symbola sine bitis extra), maxima_bits <= XV. */
/* <contractus intra="0,16"/> */
nomen i32 NumerusBitorum;


/* ========================================================================
 * CRC-32 TABULA (Slice-by-4 optimizatio)
 * ======================================================================== */

/* Quattuor tabulae pro slice-by-4 algorithm */
hic_manens i32 crc32_tabula[IV][CCLVI];
hic_manens b32 crc32_initiatum = FALSUM;

interior vacuum
_flatura_crc32_initium (vacuum)
{
    i32 i;
    i32 j;
    i32 c;

    si (crc32_initiatum)
    {
        redde;
    }

    /* Prima tabula: standard CRC32 */
    per (i = 0; i < CCLVI; i++)
    {
        c = i;
        per (j = 0; j < VIII; j++)
        {
            si (c & I)
            {
                c = (i32)0xEDB88320 ^ ((c >> I) & 0x7FFFFFFF);
            }
            alioquin
            {
                c = (c >> I) & 0x7FFFFFFF;
            }
        }
        crc32_tabula[0][i] = c;
    }

    /* Tabulae 1-3: derivatae ex prima tabula */
    per (i = 0; i < CCLVI; i++)
    {
        c = crc32_tabula[0][i];
        per (j = I; j < IV; j++)
        {
            c = crc32_tabula[0][c & 0xFF] ^ ((c >> VIII) & 0xFFFFFF);
            crc32_tabula[j][i] = c;
        }
    }

    crc32_initiatum = VERUM;
}

i32
flatura_crc32_continuare (
            i32  crc,
    constans i8* datum,
            i32  mensura)
{
    i32 i;
    i32 remaining;

    _flatura_crc32_initium();

    /* Processare 4 bytes simul (slice-by-4) */
    remaining  = mensura;
    i          = 0;

    dum (remaining >= IV)
    {
        i32 word;

        /* Legere 4 bytes et XOR cum CRC */
        word = crc ^ (
               ((i32)(datum[i] & 0xFF))
            | ((i32)(datum[i + I] & 0xFF) << VIII)
            | ((i32)(datum[i + II] & 0xFF) << XVI)
            | ((i32)(datum[i + III] & 0xFF) << XXIV));

        crc = crc32_tabula[III][word & 0xFF]
            ^ crc32_tabula[II][(word >> VIII) & 0xFF]
            ^ crc32_tabula[I][(word >> XVI) & 0xFF]
            ^ crc32_tabula[0][(word >> XXIV) & 0xFF];

        i          += IV;
        remaining  -= IV;
    }

    /* Processare bytes residuos */
    dum (remaining > 0)
    {
        crc = crc32_tabula[0][(crc ^ datum[i]) & 0xFF] ^ ((crc
            >> VIII) & 0xFFFFFF);
        i++;
        remaining--;
    }

    redde crc;
}

i32
flatura_crc32 (
    constans i8* datum,
            i32  mensura)
{
    i32 crc;

    crc = 0xFFFFFFFF;
    crc = flatura_crc32_continuare(crc, datum, mensura);

    redde crc ^ 0xFFFFFFFF;
}


/* ========================================================================
 * BIT LECTOR (pro decompressione)
 * ======================================================================== */

nomen structura {
    constans i8* datum;
            i32  mensura;
            i32  positus;
            i32  bit_buffer;
            i32  bits_in_buffer;
    /* EXHAUSTUS (2026-10-27): lector ultra finem datorum legere
     * conatus est (aut symbolum Huffman bits plures poscebat quam
     * restabant) - fractura quae sequitur TRUNCATIO est, non
     * corruptio: flatura_inflare INCOMPLETUS reddit (lib/git fenestram
     * sarcinae tunc auget) */
            b32 exhaustus;
} FlaturaLector;


interior vacuum
_flatura_lector_initium (
    FlaturaLector* lector,
      constans i8* datum,
              i32  mensura)
{
    lector->datum           = datum;
    lector->mensura         = mensura;
    lector->positus         = 0;
    lector->bit_buffer      = 0;
    lector->bits_in_buffer  = 0;
    lector->exhaustus       = FALSUM;
}

/* <contractus reditus="-1,65535"/> */
interior s32
_flatura_legere_bits (
     FlaturaLector* lector,
    NumerusBitorum  numerus_bits)
{
    i32 valor;

    /* Implere buffer si necessarium */
    dum (lector->bits_in_buffer < numerus_bits)
    {
        si (lector->positus >= lector->mensura)
        {
            lector->exhaustus = VERUM;
            redde -1; /* Non satis datum */
        }
        lector->bit_buffer |= ((i32)lector->datum[lector->positus]
            << lector->bits_in_buffer);
        lector->positus++;
        lector->bits_in_buffer += VIII;
    }

    /* Extrahere bits - larva probata fluxu: NumerusBitorum
     * contractus [0,16] => (1 << n) - 1 in [0, 65535] */
    valor = lector->bit_buffer & (i32)((I << numerus_bits) - I);
    lector->bit_buffer >>= numerus_bits;
    lector->bits_in_buffer -= numerus_bits;

    redde (s32)valor;
}

interior vacuum
_flatura_saltare_ad_byte (
    FlaturaLector* lector)
{
    /* bitus partiales solum abiciuntur: lector Huffman bitus non
     * usatos reponit, ergo alveus octetos integros nondum consumptos
     * tenere potest (EOB XIV bitis brevior quam codex longissimus:
     * octetus perditus, blocus repositus sequens falso legebatur -
     * recensio imago M5, parcum 01M8SEVRT62D) */
    i32 partiales = lector->bits_in_buffer & VII;

    lector->bit_buffer      >>= partiales;
    lector->bits_in_buffer  -= partiales;
}


/* ========================================================================
 * BIT SCRIPTOR (pro compressione)
 * ======================================================================== */

nomen structura {
         i8* datum;
        i32  capacitas;
        i32  positus;
        i32  bit_buffer;
        i32  bits_in_buffer;
    Piscina* piscina;
} FlaturaScriptor;


interior vacuum
_flatura_scriptor_initium (
    FlaturaScriptor* scriptor,
            Piscina* piscina,
                i32  capacitas_initialis)
{
    scriptor->piscina    = piscina;
    scriptor->capacitas  = capacitas_initialis;
    scriptor->datum = (i8*)piscina_allocare(piscina,
        (memoriae_index)capacitas_initialis);
    scriptor->positus         = 0;
    scriptor->bit_buffer      = 0;
    scriptor->bits_in_buffer  = 0;
}

interior vacuum
_flatura_scriptor_crescere (
    FlaturaScriptor* scriptor)
{
    i32  nova_capacitas;
     i8* novum_datum;

    nova_capacitas = scriptor->capacitas * II;
    novum_datum = (i8*)piscina_allocare(scriptor->piscina,
        (memoriae_index)nova_capacitas);
    memcpy(novum_datum, scriptor->datum, (size_t)scriptor->positus);
    scriptor->datum      = novum_datum;
    scriptor->capacitas  = nova_capacitas;
}


/* Macro pro scribere bits (inlined pro velocitate) */
#define FLATURA_SCRIBERE_BITS(scriptor, valor, numerus_bits) \
    fac { \
        (scriptor)->bit_buffer |= ((valor) << (scriptor)->bits_in_buffer); \
        (scriptor)->bits_in_buffer += (numerus_bits); \
        dum ((scriptor)->bits_in_buffer >= VIII) \
        { \
            si ((scriptor)->positus >= (scriptor)->capacitas) \
            { \
                _flatura_scriptor_crescere(scriptor); \
            } \
            (scriptor)->datum[(scriptor)->positus] = (i8)((scriptor)->bit_buffer & 0xFF); \
            (scriptor)->positus++; \
            (scriptor)->bit_buffer >>= VIII; \
            (scriptor)->bits_in_buffer -= VIII; \
        } \
    } dum (0)

/* Keep function version for complex cases */
interior vacuum
_flatura_scribere_bits (
    FlaturaScriptor* scriptor,
                i32  valor,
     NumerusBitorum  numerus_bits)
{
    FLATURA_SCRIBERE_BITS(scriptor, valor, numerus_bits);
}

interior vacuum
_flatura_scriptor_finire (
    FlaturaScriptor* scriptor)
{
    /* Flush bits residuos */
    si (scriptor->bits_in_buffer > 0)
    {
        si (scriptor->positus >= scriptor->capacitas)
        {
            _flatura_scriptor_crescere(scriptor);
        }
        scriptor->datum[scriptor->positus] =
            (i8)(scriptor->bit_buffer & 0xFF);
        scriptor->positus++;
        scriptor->bit_buffer      = 0;
        scriptor->bits_in_buffer  = 0;
    }
}


/* ========================================================================
 * HUFFMAN ARBOR
 * ======================================================================== */

/* Tabula pro decodificando Huffman symbola */
nomen structura {
    s16* symbola;       /* Symbolum pro quoque codice (-1 = invalidus) */
     i8* longitudines;  /* Longitudo codi pro quoque codice */
    i32  numerus;       /* Numerus symbolorum */
    i32  maxima_bits;   /* Maxima longitudo codi */
    /* introitus allocati: tabula per blocos iterum adhibetur, crescit
     * solum si codex longior venit (recensio imago C3: olim tabulae
     * novae per blocum, apex piscinae numero blocorum crescebat) */
    i32 capacitas;
} HuffmanTabula;

interior vacuum
_flatura_tabulam_initiare (
    HuffmanTabula* tabula)
{
    tabula->symbola       = NIHIL;
    tabula->longitudines  = NIHIL;
    tabula->numerus       = 0;
    tabula->maxima_bits   = 0;
    tabula->capacitas     = 0;
}

/* introitus 2^bits praeparare (allocatio solum si capacitas minor);
 * FALSUM si piscina deficit */
interior b32
_flatura_tabulam_parare (
    HuffmanTabula* tabula,
              i32  maxima_bits,
          Piscina* piscina)
{
    i32 magnitudo_tabulae = I << maxima_bits;

    si (tabula->capacitas < magnitudo_tabulae)
    {
        tabula->symbola = (s16*)piscina_conari_allocare(piscina,
            (memoriae_index)magnitudo_tabulae * magnitudo(s16));
        tabula->longitudines = (i8*)piscina_conari_allocare(piscina,
            (memoriae_index)magnitudo_tabulae);
        si (tabula->symbola == NIHIL || tabula->longitudines == NIHIL)
        {
            tabula->capacitas = 0;
            redde FALSUM;
        }
        tabula->capacitas = magnitudo_tabulae;
    }
    tabula->maxima_bits = maxima_bits;
    redde VERUM;
}


/* Extra bits pro longitudinibus (symbola 257-285) */
hic_manens constans i8 longitudo_extra_bits[XXIX] = {
    0, 0, 0, 0, 0, 0, 0, 0,
    1, 1, 1, 1, 2, 2, 2, 2,
    3, 3, 3, 3, 4, 4, 4, 4,
    5, 5, 5, 5, 0
};

hic_manens constans i16 longitudo_basis[XXIX] = {
    3, 4, 5, 6, 7, 8, 9, 10,
    11, 13, 15, 17, 19, 23, 27, 31,
    35, 43, 51, 59, 67, 83, 99, 115,
    131, 163, 195, 227, 258
};


/* Extra bits pro distantiis (symbola 0-29) */
hic_manens constans i8 distantia_extra_bits[XXX] = {
    0, 0, 0, 0, 1, 1, 2, 2,
    3, 3, 4, 4, 5, 5, 6, 6,
    7, 7, 8, 8, 9, 9, 10, 10,
    11, 11, 12, 12, 13, 13
};

hic_manens constans i16 distantia_basis[XXX] = {
    1, 2, 3, 4, 5, 7, 9, 13,
    17, 25, 33, 49, 65, 97, 129, 193,
    257, 385, 513, 769, 1025, 1537, 2049, 3073,
    4097, 6145, 8193, 12289, 16385, 24577
};


/* Ordo codicum longitudinum pro dynamic Huffman */
hic_manens constans i8 codex_longitudo_ordo[XIX] = {
    16, 17, 18, 0, 8, 7, 9, 6, 10, 5, 11, 4, 12, 3, 13, 2, 14, 1, 15
};


interior FlaturaStatus
_flatura_huffman_construere (
    HuffmanTabula* tabula,
      constans i8* longitudines,
              i32  numerus,
          Piscina* piscina)
{
    i32 bl_count[XVI];  /* Numerus codicum per longitudinem */
    i32 next_code[XVI]; /* Proximus codex pro quaque longitudine */
    s32 codices[288];   /* HLIT <= CCLXXXVIII, HDIST <= XXXII */
    i32 i;
    i32 bits;
    i32 codex;
    i32 maxima_bits;
    i32 tabula_magnitudo;

    si (numerus > 288)
    {
        redde FLATURA_STATUS_FRACTA_HUFFMAN;
    }
    /* Initium */
    per (i = 0; i < XVI; i++)
    {
        bl_count[i]   = 0;
        next_code[i]  = 0;
    }

    /* Numerare codices per longitudinem */
    maxima_bits = 0;
    per (i = 0; i < numerus; i++)
    {
        si (longitudines[i] > 0)
        {
            bl_count[(i32)longitudines[i]]++;
            si ((i32)longitudines[i] > maxima_bits)
            {
                maxima_bits = (i32)longitudines[i];
            }
        }
    }

    si (maxima_bits == 0)
    {
        redde FLATURA_STATUS_FRACTA_HUFFMAN;
    }

    /* Calculare initium codicum */
    codex = 0;
    per (bits = 1; bits <= maxima_bits; bits++)
    {
        codex            = (codex + bl_count[bits - I]) << I;
        next_code[bits]  = codex;
    }

    /* Assignare codices */
    per (i = 0; i < numerus; i++)
    {
        si (longitudines[i] > 0)
        {
            codices[i] = (s32)next_code[(i32)longitudines[i]];
            next_code[(i32)longitudines[i]]++;
        }
        alioquin
        {
            codices[i] = -1;
        }
    }

    /* Construere tabula lookup */
    tabula_magnitudo = I << maxima_bits;
    si (!_flatura_tabulam_parare(tabula, maxima_bits, piscina))
    {
        redde FLATURA_STATUS_FRACTA_ALLOCATIO;
    }
    tabula->numerus = numerus;

    /* Initium cum valoribus invalidis */
    per (i = 0; i < tabula_magnitudo; i++)
    {
        tabula->symbola[i]       = -1;
        tabula->longitudines[i]  = 0;
    }

    /* Implere tabula */
    per (i = 0; i < numerus; i++)
    {
        si (longitudines[i] > 0)
        {
            i32 codex_rev;
            i32 bits_codex;
            i32 j;
            i32 incrementum;

            bits_codex = (i32)longitudines[i];

            /* Invertere bits (DEFLATE uses reversed bit order) */
            codex_rev = 0;
            per (j = 0; j < bits_codex; j++)
            {
                codex_rev = (codex_rev << I) | ((codices[i] >> j) & I);
            }

            /* Implere omnes entries cum hoc prefixo */
            incrementum = I << bits_codex;
            per (j = codex_rev; j < tabula_magnitudo; j += incrementum)
            {
                tabula->symbola[j]       = (s16)i;
                tabula->longitudines[j]  = (i8)bits_codex;
            }
        }
    }

    redde FLATURA_STATUS_OK;
}

interior s32
_flatura_huffman_legere (
    FlaturaLector* lector,
    HuffmanTabula* tabula)
{
    s32 bits;
    s32 symbolum;
    i32 longitudo;
    i32 bits_non_usati;
    i32 bits_reponere;
    i32 bits_disponibiles;

    /* Calculare bits disponibiles */
    bits_disponibiles = lector->bits_in_buffer
        + (lector->mensura - lector->positus) * VIII;

    si (bits_disponibiles <= 0)
    {
#if FLATURA_DEBUG
        printf("  [HUFFMAN] No bits available\n");
#endif
        lector->exhaustus = VERUM;
        redde -1;
    }

    /* Legere usque ad maxima bits (vel minus si in fine) */
    si (bits_disponibiles >= tabula->maxima_bits)
    {
        bits = _flatura_legere_bits(lector, tabula->maxima_bits);
    }
    alioquin
    {
        /* In fine - legere quod habemus et pad cum zeros */
        bits = _flatura_legere_bits(lector, bits_disponibiles);
        si (bits < 0)
        {
#if FLATURA_DEBUG
            printf("  [HUFFMAN] legere_bits failed at end\n");
#endif
            redde -1;
        }
        /* Bits iam in positu correcto (low bits), high bits sunt zero */
    }

    si (bits < 0)
    {
#if FLATURA_DEBUG
        printf("  [HUFFMAN] legere_bits failed: pos=%d, mensura=%d, bits_in_buffer=%d\n",
               lector->positus, lector->mensura,
                   lector->bits_in_buffer);
#endif
        redde -1;
    }

    symbolum   = tabula->symbola[bits];
    longitudo  = (i32)tabula->longitudines[bits];

    si (symbolum < 0)
    {
#if FLATURA_DEBUG
        printf("  [HUFFMAN] Invalid symbol: bits=0x%X, lookup=%d\n",
            bits, symbolum);
#endif
        redde -1;
    }

    /* Verificare habuimus satis bits */
    si (   bits_disponibiles < tabula->maxima_bits
        && longitudo > bits_disponibiles)
    {
#if FLATURA_DEBUG
        printf("  [HUFFMAN] Not enough bits for symbol: needed=%d, had=%d\n",
               longitudo, bits_disponibiles);
#endif
        lector->exhaustus = VERUM;
        redde -1;
    }

    /* Reponere bits non usatos - debent esse in FUNDO bit_buffer */
    si (bits_disponibiles >= tabula->maxima_bits)
    {
        bits_non_usati = tabula->maxima_bits - longitudo;
    }
    alioquin
    {
        bits_non_usati = bits_disponibiles - longitudo;
    }

    /* <tolera codex="SUBTRACTIO_COMPARATA" (>custos supra: longitudo numquam excedit maxima_bits nec bits_disponibiles (reditus praecox) */
    si (bits_non_usati > 0)
    {
        bits_reponere = ((i32)bits >> longitudo)
            & (i32)((I << bits_non_usati) - I);
        lector->bit_buffer = (lector->bit_buffer << bits_non_usati)
            | bits_reponere;
        lector->bits_in_buffer += bits_non_usati;
    }

    redde symbolum;
}


/* ========================================================================
 * FIXED HUFFMAN TABULAE
 * ======================================================================== */

interior FlaturaStatus
_flatura_construere_tabulam_fixam_literarum (
    HuffmanTabula* tabula,
          Piscina* piscina)
{
    i32 tabula_magnitudo;
    i32 i;
    i32 codex;
    i32 codex_rev;
    i32 j;
    i32 bits;
    i32 incrementum;

    /* Fixed Huffman: 9 bits maxima */
    tabula_magnitudo = I << IX;
    si (!_flatura_tabulam_parare(tabula, IX, piscina))
    {
        redde FLATURA_STATUS_FRACTA_ALLOCATIO;
    }
    tabula->numerus = 288;

    /* Initium */
    per (i = 0; i < tabula_magnitudo; i++)
    {
        tabula->symbola[i]       = -1;
        tabula->longitudines[i]  = 0;
    }

    /* Per RFC 1951 - exact codes, not canonical:
     *   0-143:   8 bits, codes 00110000-10111111 (0x30-0xBF)
     *   144-255: 9 bits, codes 110010000-111111111 (0x190-0x1FF)
     *   256-279: 7 bits, codes 0000000-0010111 (0x00-0x17)
     *   280-287: 8 bits, codes 11000000-11000111 (0xC0-0xC7)
     */

    /* 0-143: 8 bit codes starting at 0x30 */
    per (i = 0; i <= CXLIII; i++)
    {
        codex      = 0x30 + i;
        bits       = VIII;
        codex_rev  = 0;
        per (j = 0; j < bits; j++)
        {
            codex_rev = (codex_rev << I) | ((codex >> j) & I);
        }
        incrementum = I << bits;
        per (j = codex_rev; j < tabula_magnitudo; j += incrementum)
        {
            tabula->symbola[j]       = (s16)i;
            tabula->longitudines[j]  = (i8)bits;
        }
    }

    /* 144-255: 9 bit codes starting at 0x190 */
    per (i = CXLIV; i <= CCLV; i++)
    {
        codex      = 0x190 + (i - CXLIV);
        bits       = IX;
        codex_rev  = 0;
        per (j = 0; j < bits; j++)
        {
            codex_rev = (codex_rev << I) | ((codex >> j) & I);
        }
        /* For 9-bit codes, no incrementum needed */
        tabula->symbola[codex_rev]       = (s16)i;
        tabula->longitudines[codex_rev]  = (i8)bits;
    }

    /* 256-279: 7 bit codes starting at 0x00 */
    per (i = FLATURA_END_BLOCK; i <= 279; i++)
    {
        codex      = i - FLATURA_END_BLOCK;
        bits       = VII;
        codex_rev  = 0;
        per (j = 0; j < bits; j++)
        {
            codex_rev = (codex_rev << I) | ((codex >> j) & I);
        }
        incrementum = I << bits;
        per (j = codex_rev; j < tabula_magnitudo; j += incrementum)
        {
            tabula->symbola[j]       = (s16)i;
            tabula->longitudines[j]  = (i8)bits;
        }
    }

    /* 280-287: 8 bit codes starting at 0xC0 */
    per (i = CCLXXX; i <= 287; i++)
    {
        codex      = 0xC0 + (i - CCLXXX);
        bits       = VIII;
        codex_rev  = 0;
        per (j = 0; j < bits; j++)
        {
            codex_rev = (codex_rev << I) | ((codex >> j) & I);
        }
        incrementum = I << bits;
        per (j = codex_rev; j < tabula_magnitudo; j += incrementum)
        {
            tabula->symbola[j]       = (s16)i;
            tabula->longitudines[j]  = (i8)bits;
        }
    }

    redde FLATURA_STATUS_OK;
}

interior FlaturaStatus
_flatura_construere_tabulam_fixam_distantiarum (
    HuffmanTabula* tabula,
          Piscina* piscina)
{
     i8 longitudines[XXXII];  /* 32 symbola */
    i32 i;

    /* Per RFC 1951: omnes 5 bits */
    per (i = 0; i < XXXII; i++)
    {
        longitudines[i] = V;
    }

    redde _flatura_huffman_construere(tabula, longitudines, XXXII,
        piscina);
}


/* ========================================================================
 * FENESTRA MOBILIS (Sliding Window)
 * ======================================================================== */

nomen structura {
     i8* datum;
    i32  amplitudo;
    i32  positus;
} FlaturaFenestra;


interior vacuum
_flatura_fenestra_initium (
    FlaturaFenestra* fenestra,
            Piscina* piscina)
{
    fenestra->datum = (i8*)piscina_allocare(piscina,
        FLATURA_FENESTRA_MAGNITUDO);
    fenestra->amplitudo  = FLATURA_FENESTRA_MAGNITUDO;
    fenestra->positus    = 0;
}

interior vacuum
_flatura_fenestra_scribere (
    FlaturaFenestra* fenestra,
                 i8  valor)
{
    fenestra->datum[fenestra->positus & (fenestra->amplitudo - I)] =
        valor;
    fenestra->positus++;
}

interior i8
_flatura_fenestra_legere (
    FlaturaFenestra* fenestra,
                i32  distantia)
{
    i32 index;
    index = (fenestra->positus - distantia) & (fenestra->amplitudo - I);
    redde fenestra->datum[index];
}


/* ========================================================================
 * OUTPUT BUFFER
 * ======================================================================== */

/* LIMITATUM (imago T3): buffer VOCANTIS, numquam crescit; scriptura
 * ultra capacitatem non fit sed 'nimis' ponit (adhaerens) et nucleus
 * NIMIS reddit. Fenestra tunc ex ipso output legitur (continuum
 * est). */
nomen structura {
          i8* datum;
         i32  capacitas;
         i32  positus;
     Piscina* piscina;
         b32  limitatum;
         b32  nimis;
} FlaturaOutput;


interior vacuum
_flatura_output_initium (
    FlaturaOutput* output,
          Piscina* piscina,
              i32  capacitas_initialis)
{
    output->piscina    = piscina;
    output->capacitas  = capacitas_initialis;
    output->datum = (i8*)piscina_allocare(piscina,
        (memoriae_index)capacitas_initialis);
    output->positus    = 0;
    output->limitatum  = FALSUM;
    output->nimis      = FALSUM;
}

interior vacuum
_flatura_output_externum_initium (
    FlaturaOutput* output,
               i8* destinatio,
              i32  capacitas)
{
    output->piscina    = NIHIL;
    output->capacitas  = capacitas;
    output->datum      = destinatio;
    output->positus    = 0;
    output->limitatum  = VERUM;
    output->nimis      = FALSUM;
}

interior vacuum
_flatura_output_crescere (
    FlaturaOutput* output)
{
    i32  nova_capacitas;
     i8* novum_datum;

    nova_capacitas = output->capacitas * II;
    novum_datum = (i8*)piscina_allocare(output->piscina,
        (memoriae_index)nova_capacitas);
    memcpy(novum_datum, output->datum, (size_t)output->positus);
    output->datum      = novum_datum;
    output->capacitas  = nova_capacitas;
}

interior vacuum
_flatura_output_scribere (
      FlaturaOutput* output,
    FlaturaFenestra* fenestra,
                 i8  valor)
{
    /* limes ANTE scripturam: octetus ultra capacitatem numquam
     * scribitur */
    si (output->limitatum && output->positus >= output->capacitas)
    {
        output->nimis = VERUM;
        redde;
    }
    /* crescit solum buffer proprium (piscina NIHIL in modo limitato) */
    si (!output->limitatum && output->positus >= output->capacitas)
    {
        _flatura_output_crescere(output);
    }
    output->datum[output->positus] = valor;
    output->positus++;

    si (fenestra->datum != NIHIL)
    {
        _flatura_fenestra_scribere(fenestra, valor);
    }
}

/* FALSUM = distantia ultra initium output (solum in modo limitato
 * probatur; modus crescens fenestram suam legit ut antea) */
interior b32
_flatura_output_copiare (
      FlaturaOutput* output,
    FlaturaFenestra* fenestra,
                i32  distantia,
                i32  longitudo)
{
    i32 i;
     i8 valor;

    si (output->limitatum)
    {
        si (distantia == 0 || distantia > output->positus)
        {
            redde FALSUM;
        }
        per (i = 0; i < longitudo && !output->nimis; i++)
        {
            valor = output->datum[output->positus - distantia];
            _flatura_output_scribere(output, fenestra, valor);
        }
        redde VERUM;
    }
    per (i = 0; i < longitudo; i++)
    {
        valor = _flatura_fenestra_legere(fenestra, distantia);
        _flatura_output_scribere(output, fenestra, valor);
    }
    redde VERUM;
}


/* ========================================================================
 * INFLATIO (Decompressio)
 * ======================================================================== */

/* Nucleus inflationis: output a vocante paratum (crescens aut
 * limitatum). Fenestra propria solum in modo crescenti. */
interior FlaturaStatus
_flatura_inflare_nucleus (
    FlaturaLector* lector,
    FlaturaOutput* output,
          Piscina* piscina)
{
    FlaturaFenestra fenestra;
    /* tabulae semel per inflationem (recensio imago C3): fixae semel
     * constructae, dynamicae per blocos iterum adhibitae */
      HuffmanTabula  fixa_literarum;
      HuffmanTabula  fixa_distantiarum;
      HuffmanTabula  dynamica_literarum;
      HuffmanTabula  dynamica_distantiarum;
      HuffmanTabula  tabula_cl;
      HuffmanTabula* tabula_literarum     = NIHIL;
      HuffmanTabula* tabula_distantiarum  = NIHIL;
      FlaturaStatus  constructio;
                b32  fixae_paratae        = FALSUM;
                b32  finalis;
                s32  modus;
#if FLATURA_DEBUG
    i32              symbola_count;
    symbola_count = 0;
#endif
    fenestra.datum      = NIHIL;
    fenestra.amplitudo  = 0;
    fenestra.positus    = 0;
    _flatura_tabulam_initiare(&fixa_literarum);
    _flatura_tabulam_initiare(&fixa_distantiarum);
    _flatura_tabulam_initiare(&dynamica_literarum);
    _flatura_tabulam_initiare(&dynamica_distantiarum);
    _flatura_tabulam_initiare(&tabula_cl);
    si (!output->limitatum)
    {
        _flatura_fenestra_initium(&fenestra, piscina);
    }

    finalis = FALSUM;

    dum (!finalis)
    {
        /* Legere block header */
        finalis  = _flatura_legere_bits(lector, I) ? VERUM : FALSUM;
        modus    = _flatura_legere_bits(lector, II);

        si (modus < 0)
        {
            redde FLATURA_STATUS_FRACTA_DATUM;
        }

        si (modus == 0)
        {
            /* Stored block (sine compressione) */
            s32 len;
            s32 nlen;
            i32 i;

            _flatura_saltare_ad_byte(lector);

            len   = _flatura_legere_bits(lector, XVI);
            nlen  = _flatura_legere_bits(lector, XVI);

            si (len < 0 || nlen < 0 || (len ^ 0xFFFF) != nlen)
            {
                redde FLATURA_STATUS_FRACTA_DATUM;
            }

            per (i = 0; (s32)i < len; i++)
            {
                s32 b;
                b = _flatura_legere_bits(lector, VIII);
                si (b < 0)
                {
                    redde FLATURA_STATUS_FRACTA_DATUM;
                }
                _flatura_output_scribere(output, &fenestra, (i8)b);
                si (output->nimis)
                {
                    redde FLATURA_STATUS_NIMIS;
                }
            }
        }
        alioquin si (modus == I || modus == II)
        {
            /* Huffman compressed block */

            si (modus == I)
            {
                /* Fixed Huffman: tabulae semel */
                si (!fixae_paratae)
                {
                    constructio =
                        _flatura_construere_tabulam_fixam_literarum(
                            &fixa_literarum, piscina);
                    si (constructio == FLATURA_STATUS_OK)
                    {
                        constructio =
                            _flatura_construere_tabulam_fixam_distantiarum(
                                &fixa_distantiarum, piscina);
                    }
                    si (constructio != FLATURA_STATUS_OK)
                    {
                        redde constructio;
                    }
                    fixae_paratae = VERUM;
                }
                tabula_literarum     = &fixa_literarum;
                tabula_distantiarum  = &fixa_distantiarum;
            }
            alioquin
            {
                /* Dynamic Huffman */
                          s32 hlit;
                          s32 hdist;
                          s32 hclen;
                           i8 cl_lengths[XIX];
                           i8 all_lengths[288 + XXXII];
                          i32 i;
                          s32 total;
                          s32 index;

                hlit = _flatura_legere_bits(lector, V)
                    + FLATURA_FIRST_LEN;
                hdist = _flatura_legere_bits(lector, V) + 1;
                hclen = _flatura_legere_bits(lector, IV) + 4;

                si (hlit < 0 || hdist < 0 || hclen < 0)
                {
                    redde FLATURA_STATUS_FRACTA_DATUM;
                }

                /* Legere code length code lengths */
                per (i = 0; i < XIX; i++)
                {
                    cl_lengths[i] = 0;
                }
                per (i = 0; (s32)i < hclen; i++)
                {
                    s32 len;
                    len = _flatura_legere_bits(lector, III);
                    si (len < 0)
                    {
                        redde FLATURA_STATUS_FRACTA_DATUM;
                    }
                    cl_lengths[(i32)codex_longitudo_ordo[i]] = (i8)len;
                }

                /* Construere code length tabula */
                constructio = _flatura_huffman_construere(&tabula_cl,
                    cl_lengths, XIX, piscina);
                si (constructio != FLATURA_STATUS_OK)
                {
                    redde constructio;
                }

                /* Legere literal/length et distance lengths */
                total = hlit + hdist;
                index = 0;

                dum (index < total)
                {
                    s32 sym;
                    sym = _flatura_huffman_legere(lector, &tabula_cl);

                    si (sym < 0)
                    {
                        redde FLATURA_STATUS_FRACTA_DATUM;
                    }

                    si (sym < XVI)
                    {
                        /* Valor literal */
                        all_lengths[index] = (i8)sym;
                        index++;
                    }
                    alioquin si (sym == XVI)
                    {
                        /* Repetere praecedentum 3-6 times */
                        s32 count;
                         i8 prev;

                        si (index == 0)
                        {
                            redde FLATURA_STATUS_FRACTA_DATUM;
                        }

                        count  = _flatura_legere_bits(lector, II) + 3;
                        prev   = all_lengths[index - I];

                        per (i = 0; (s32)i < count
                            && index < total; i++)
                        {
                            all_lengths[index] = prev;
                            index++;
                        }
                    }
                    alioquin si (sym == XVII)
                    {
                        /* Repetere 0 pro 3-10 times */
                        s32 count;
                        count = _flatura_legere_bits(lector, III) + 3;

                        per (i = 0; (s32)i < count
                            && index < total; i++)
                        {
                            all_lengths[index] = 0;
                            index++;
                        }
                    }
                    alioquin /* sym == 18 */
                    {
                        /* Repetere 0 pro 11-138 times */
                        s32 count;
                        count = _flatura_legere_bits(lector, VII) + 11;

                        per (i = 0; (s32)i < count
                            && index < total; i++)
                        {
                            all_lengths[index] = 0;
                            index++;
                        }
                    }
                }

                /* Construere tabulae */
                constructio = _flatura_huffman_construere(
                    &dynamica_literarum, all_lengths, (i32)hlit,
                    piscina);
                si (constructio == FLATURA_STATUS_OK)
                {
                    constructio = _flatura_huffman_construere(
                        &dynamica_distantiarum, all_lengths + hlit,
                        (i32)hdist, piscina);
                }
                si (constructio != FLATURA_STATUS_OK)
                {
                    redde constructio;
                }
                tabula_literarum     = &dynamica_literarum;
                tabula_distantiarum  = &dynamica_distantiarum;
            }

            /* Decodificare symbola */
            per (;;)
            {
                s32 sym;

                sym = _flatura_huffman_legere(lector,
                    tabula_literarum);
                si (sym < 0)
                {
#if FLATURA_DEBUG
                    printf("  [DEBUG] sym < 0 at output=%d, count=%d\n",
                        output->positus, symbola_count);
#endif
                    redde FLATURA_STATUS_FRACTA_DATUM;
                }

#if FLATURA_DEBUG
                symbola_count++;
#endif

                si (sym < CCLVI)
                {
                    /* Literal byte */
                    _flatura_output_scribere(output, &fenestra,
                        (i8)sym);
                    si (output->nimis)
                    {
                        redde FLATURA_STATUS_NIMIS;
                    }
#if FLATURA_DEBUG
                    si (symbola_count <= X)
                    {
                        printf("  [DEBUG] sym %d: literal '%c'\n",
                            symbola_count, sym);
                    }
#endif
                }
                alioquin si (sym == FLATURA_END_BLOCK)
                {
                    /* End of block */
#if FLATURA_DEBUG
                    printf("  [DEBUG] End of block at output=%d, count=%d\n",
                        output->positus, symbola_count);
#endif
                    frange;
                }
                alioquin
                {
                    /* Length/distance pair */
                    s32 len_index;
                    i32 longitudo;
                    s32 extra;
                    s32 dist_sym;
                    i32 distantia;

                    len_index = sym - FLATURA_FIRST_LEN;

                    si (len_index >= XXIX)
                    {
#if FLATURA_DEBUG
                        printf("  [DEBUG] len_index >= 29: sym=%d, len_index=%d\n",
                            sym, len_index);
#endif
                        redde FLATURA_STATUS_FRACTA_DATUM;
                    }

                    longitudo = longitudo_basis[len_index];
                    si (longitudo_extra_bits[len_index] > 0)
                    {
                        extra = _flatura_legere_bits(lector,
                            (i32)longitudo_extra_bits[len_index]);
                        si (extra < 0)
                        {
#if FLATURA_DEBUG
                            printf("  [DEBUG] Failed to read length extra bits\n");
#endif
                            redde FLATURA_STATUS_FRACTA_DATUM;
                        }
                        longitudo += (i32)extra;
                    }

                    dist_sym = _flatura_huffman_legere(lector,
                        tabula_distantiarum);
                    si (dist_sym < 0 || dist_sym >= XXX)
                    {
#if FLATURA_DEBUG
                        printf("  [DEBUG] Invalid dist_sym=%d at output=%d\n",
                            dist_sym, output->positus);
#endif
                        redde FLATURA_STATUS_FRACTA_DISTANTIA;
                    }

                    distantia = distantia_basis[dist_sym];
                    si (distantia_extra_bits[dist_sym] > 0)
                    {
                        extra = _flatura_legere_bits(lector,
                            (i32)distantia_extra_bits[dist_sym]);
                        si (extra < 0)
                        {
#if FLATURA_DEBUG
                            printf("  [DEBUG] Failed to read distance extra bits\n");
#endif
                            redde FLATURA_STATUS_FRACTA_DATUM;
                        }
                        distantia += (i32)extra;
                    }

#if FLATURA_DEBUG
                    si (symbola_count <= X)
                    {
                        printf("  [DEBUG] sym %d: len=%d, dist=%d\n",
                            symbola_count, longitudo, distantia);
                    }
#endif
                    si (!_flatura_output_copiare(output, &fenestra,
                        distantia, longitudo))
                    {
                        redde FLATURA_STATUS_FRACTA_DISTANTIA;
                    }
                    si (output->nimis)
                    {
                        redde FLATURA_STATUS_NIMIS;
                    }
                }
            }
        }
        alioquin
        {
            /* modus == 3: reservatus, error */
            redde FLATURA_STATUS_FRACTA_DATUM;
        }
    }

    redde FLATURA_STATUS_OK;
}

/* Modus crescens (flatura_inflare, gzip): output ex piscina, fructus
 * ut antea */
interior FlaturaFructus
_flatura_inflare_internus (
    FlaturaLector* lector,
          Piscina* piscina)
{
    FlaturaFructus fructus;
     FlaturaOutput output;

    _flatura_output_initium(&output, piscina, IV * MXXIV);
    fructus.status = _flatura_inflare_nucleus(lector, &output, piscina);
    si (fructus.status != FLATURA_STATUS_OK)
    {
        fructus.datum    = NIHIL;
        fructus.mensura  = 0;
        redde fructus;
    }
    fructus.datum    = output.datum;
    fructus.mensura  = output.positus;
    redde fructus;
}

FlaturaFructus
flatura_inflare (
    constans i8* datum,
            i32  mensura,
        Piscina* piscina)
{
    FlaturaLector lector;

    si (datum == NIHIL || piscina == NIHIL)
    {
        FlaturaFructus fructus;
        fructus.status   = FLATURA_STATUS_FRACTA_DATUM;
        fructus.datum    = NIHIL;
        fructus.mensura  = 0;
        redde fructus;
    }

    _flatura_lector_initium(&lector, datum, mensura);

    {
        FlaturaFructus fructus = _flatura_inflare_internus(&lector,
            piscina);

        /* fractura post datum exhaustum = fluxus truncatus */
        si (fructus.status != FLATURA_STATUS_OK && lector.exhaustus)
        {
            fructus.status   = FLATURA_STATUS_INCOMPLETUS;
            fructus.datum    = NIHIL;
            fructus.mensura  = 0;
        }
        redde fructus;
    }
}


/* ========================================================================
 * GZIP INFLATIO
 * ======================================================================== */

FlaturaFructus
flatura_gzip_inflare (
    constans i8* datum,
            i32  mensura,
        Piscina* piscina)
{
    FlaturaFructus fructus;
     FlaturaLector lector;
               i32 positus;
               i32 flags;
               i32 crc_calculatus;
               i32 crc_expectatus;
               i32 isize_expectatus;

    si (datum == NIHIL || piscina == NIHIL || mensura < XVIII)
    {
        fructus.status   = FLATURA_STATUS_GZIP_FRACTA;
        fructus.datum    = NIHIL;
        fructus.mensura  = 0;
        redde fructus;
    }

    /* Verificare magic number */
    si (datum[0] != (i8)0x1F || datum[I] != (i8)0x8B)
    {
        fructus.status   = FLATURA_STATUS_GZIP_FRACTA;
        fructus.datum    = NIHIL;
        fructus.mensura  = 0;
        redde fructus;
    }

    /* Verificare compression method (8 = deflate) */
    si (datum[II] != VIII)
    {
        fructus.status   = FLATURA_STATUS_GZIP_FRACTA;
        fructus.datum    = NIHIL;
        fructus.mensura  = 0;
        redde fructus;
    }

    flags    = (i32)datum[III];
    positus  = X;  /* Post header fixum */

    /* Saltare FEXTRA si praesens */
    si (flags & IV)
    {
        i32 xlen;
        si (positus + II > mensura)
        {
            fructus.status   = FLATURA_STATUS_GZIP_FRACTA;
            fructus.datum    = NIHIL;
            fructus.mensura  = 0;
            redde fructus;
        }
        xlen = (i32)datum[positus] | ((i32)datum[positus + I] << VIII);
        positus += II + xlen;
    }

    /* Saltare FNAME si praesens */
    si (flags & VIII)
    {
        dum (positus < mensura && datum[positus] != 0)
        {
            positus++;
        }
        positus++;  /* Saltare null terminator */
    }

    /* Saltare FCOMMENT si praesens */
    si (flags & XVI)
    {
        dum (positus < mensura && datum[positus] != 0)
        {
            positus++;
        }
        positus++;  /* Saltare null terminator */
    }

    /* Saltare FHCRC si praesens */
    si (flags & II)
    {
        positus += II;
    }

    si (positus >= mensura - VIII)
    {
        fructus.status   = FLATURA_STATUS_GZIP_FRACTA;
        fructus.datum    = NIHIL;
        fructus.mensura  = 0;
        redde fructus;
    }

    /* Inflare DEFLATE datum */
    _flatura_lector_initium(&lector, datum + positus, mensura - positus
        - VIII);
    fructus = _flatura_inflare_internus(&lector, piscina);

    si (fructus.status != FLATURA_STATUS_OK)
    {
        redde fructus;
    }

    /* Legere et verificare CRC-32 et ISIZE ex trailer */
    {
        constans i8* trailer;
        trailer = datum + mensura - VIII;

        crc_expectatus = (i32)((i32)trailer[0]
            | ((i32)trailer[I] << VIII)
            | ((i32)trailer[II] << XVI)
            | ((i32)trailer[III] << XXIV));

        isize_expectatus = (i32)((i32)trailer[IV]
            | ((i32)trailer[V] << VIII)
            | ((i32)trailer[VI] << XVI)
            | ((i32)trailer[VII] << XXIV));

        crc_calculatus = flatura_crc32(fructus.datum, fructus.mensura);

        si (crc_calculatus != crc_expectatus)
        {
            fructus.status   = FLATURA_STATUS_GZIP_FRACTA;
            fructus.datum    = NIHIL;
            fructus.mensura  = 0;
            redde fructus;
        }

        si (fructus.mensura != isize_expectatus)
        {
            fructus.status   = FLATURA_STATUS_GZIP_FRACTA;
            fructus.datum    = NIHIL;
            fructus.mensura  = 0;
            redde fructus;
        }
    }

    redde fructus;
}


/* ==================================================
 * ZLIB INFLATIO IN BUFFER VOCANTIS (RFC 1950)
 * ================================================== */

/* Adler-32: summae modulo 65521; modulus semel per 5552 octetos (NMAX
 * RFC 1950 - maximus n ubi 255 n (n + 1) / 2 + (n + 1) (BASE - 1) in
 * i32 manet) */
#define FLATURA_ADLER_BASIS    65521
#define FLATURA_ADLER_BLOCUS   5552

i32
flatura_adler32 (
    constans i8* datum,
            i32  mensura)
{
    i32 a;
    i32 b;
    i32 i;

    a = I;
    b = 0;
    i = 0;
    dum (i < mensura)
    {
        i32 finis;

        finis = mensura - i;
        si (finis > FLATURA_ADLER_BLOCUS)
        {
            finis = FLATURA_ADLER_BLOCUS;
        }
        finis += i;
        per (; i < finis; i++)
        {
            a += (i32)datum[i];
            b += a;
        }
        a %= FLATURA_ADLER_BASIS;
        b %= FLATURA_ADLER_BASIS;
    }
    redde (b << XVI) | a;
}

FlaturaStatus
flatura_zlib_inflare_in (
    constans i8* datum,
            i32  mensura,
             i8* destinatio,
            i32  capacitas,
            i32* scripta,
            i32* consumpta,
        Piscina* piscina)
{
    FlaturaLector lector;
    FlaturaOutput output;
    FlaturaStatus status;
              i32 methodus;
              i32 vexilla;
              i32 finis;
              i32 adler;

    si (scripta != NIHIL)
    {
        *scripta = 0;
    }
    si (consumpta != NIHIL)
    {
        *consumpta = 0;
    }
    si (   datum == NIHIL || piscina == NIHIL
        || (destinatio == NIHIL && capacitas > 0))
    {
        redde FLATURA_STATUS_FRACTA_DATUM;
    }
    si (mensura < II)
    {
        redde FLATURA_STATUS_INCOMPLETUS;
    }

    /* CMF: CM = 8 (deflate), CINFO <= 7 (fenestra <= 32K); FLG: FCHECK
     * (CMF * 256 + FLG multiplex XXXI), FDICT (dictionarium
     * praepositum) non sustinetur */
    methodus  = (i32)datum[0];
    vexilla   = (i32)datum[I];
    si (   (methodus & 0x0F)                     != VIII
        || (methodus >> IV) > VII
        || ((methodus << VIII) | vexilla) % XXXI != 0
        || (vexilla & 0x20)                      != 0)
    {
        redde FLATURA_STATUS_ZLIB_FRACTA;
    }

    _flatura_lector_initium(&lector, datum + II, mensura - II);
    _flatura_output_externum_initium(&output, destinatio, capacitas);
    status = _flatura_inflare_nucleus(&lector, &output, piscina);
    si (scripta != NIHIL)
    {
        *scripta = output.positus;
    }
    si (status != FLATURA_STATUS_OK)
    {
        /* fractura post datum exhaustum = fluxus truncatus (NIMIS
         * tamen manet: limes vocantis, non truncatio) */
        si (status != FLATURA_STATUS_NIMIS && lector.exhaustus)
        {
            redde FLATURA_STATUS_INCOMPLETUS;
        }
        redde status;
    }

    /* finis deflate: octeti integri in bit_buffer nondum consumpti
     * sunt (lector Huffman bits reponit); bits partiales = impletio
     * octeti ultimi */
    finis = II + lector.positus - (lector.bits_in_buffer >> III);
    si (finis + IV > mensura)
    {
        redde FLATURA_STATUS_INCOMPLETUS;
    }
    adler = ((i32)datum[finis] << XXIV) | ((i32)datum[finis + I] << XVI)
        | ((i32)datum[finis + II] << VIII) | (i32)datum[finis + III];
    si (adler != flatura_adler32(destinatio, output.positus))
    {
        redde FLATURA_STATUS_ADLER_FRACTA;
    }
    si (consumpta != NIHIL)
    {
        *consumpta = finis + IV;
    }
    redde FLATURA_STATUS_OK;
}


/* ========================================================================
 * COMPRESSIO (DEFLATE)
 * ======================================================================== */

/* Hash tabula pro LZ77 matching */
#define HASH_MAGNITUDO  32768
#define HASH_MASK       0x7FFF
#define MIN_MATCH       III
#define MAX_MATCH       258

/* Catena limites per compression level */
#define CATENA_RAPIDA    VIII      /* Level 1: fast, minimal searching */
#define CATENA_ORDINARIA CXXVIII   /* Level 6: default balance */
#define CATENA_OPTIMA    (IV * MXXIV)  /* Level 9: thorough searching */


/* ========================================================================
 * PRE-COMPUTED HUFFMAN TABULAE (pro compressione veloce)
 * ======================================================================== */

/* Pre-computed fixed Huffman codes (iam reversed) */
hic_manens i16 huffman_literal_codes[288];
hic_manens i8  huffman_literal_bits[288];
hic_manens i8  huffman_distance_codes[XXX];  /* 5 bits, reversed */
hic_manens b32 huffman_tabulae_initiatae = FALSUM;

/* Direct lookup: length (3-258) -> symbol index (0-28) */
hic_manens i8 longitudo_ad_indicem[CCLVI];  /* 256 entries covers 3-258 */

/* Direct lookup: distance (1-256) -> symbol */
hic_manens i8 distantia_ad_symbolum_tabula[CCLVI];

interior vacuum
_flatura_huffman_tabulae_initium (vacuum)
{
    i32 i;
    i32 j;
    i32 codex;
    i32 bits;
    i32 rev_codex;

    si (huffman_tabulae_initiatae)
    {
        redde;
    }

    /* Build literal/length codes (reversed) */
    per (i = 0; i < 288; i++)
    {
        si (i <= CXLIII)
        {
            codex  = 0x30 + i;
            bits   = VIII;
        }
        alioquin si (i <= CCLV)
        {
            codex  = 0x190 + (i - CXLIV);
            bits   = IX;
        }
        alioquin si (i <= 279)
        {
            codex  = i - FLATURA_END_BLOCK;
            bits   = VII;
        }
        alioquin
        {
            codex  = 0xC0 + (i - CCLXXX);
            bits   = VIII;
        }

        /* Reverse bits */
        rev_codex = 0;
        per (j = 0; j < bits; j++)
        {
            rev_codex = (rev_codex << I) | ((codex >> j) & I);
        }

        huffman_literal_codes[i]  = (i16)rev_codex;
        huffman_literal_bits[i]   = (i8)bits;
    }

    /* Build distance codes (5 bits, reversed) */
    per (i = 0; i < XXX; i++)
    {
        rev_codex = 0;
        per (j = 0; j < V; j++)
        {
            rev_codex = (rev_codex << I) | ((i >> j) & I);
        }
        huffman_distance_codes[i] = (i8)rev_codex;
    }

    /* Build length -> symbol index lookup */
    per (i = 0; i < CCLVI; i++)
    {
        i32 len = i + III;  /* lengths 3-258 */
        i32 idx;

        per (idx = 0; idx < XXVIII; idx++)
        {
            si (len <= (i32)(longitudo_basis[idx + I] - I))
            {
                longitudo_ad_indicem[i] = (i8)idx;
                frange;
            }
        }
        si (idx == XXVIII)
        {
            longitudo_ad_indicem[i] = XXVIII;  /* 258 */
        }
    }

    /* Build distance -> symbol lookup (1-256) */
    per (i = 0; i < CCLVI; i++)
    {
        i32 dist = i + I;  /* distances 1-256 */
        i32 sym;

        per (sym = 0; sym < XXIX; sym++)
        {
            si (dist <= (i32)(distantia_basis[sym + I] - I))
            {
                distantia_ad_symbolum_tabula[i] = (i8)sym;
                frange;
            }
        }
        si (sym == XXIX)
        {
            distantia_ad_symbolum_tabula[i] = XXIX;
        }
    }

    huffman_tabulae_initiatae = VERUM;
}

nomen structura {
    s16* capites;     /* Caput catenarum hash (-1 = nullus) */
    s16* praevia;     /* Praevius in catena */
    i32  fenestra_positus;
} HashTabula;


interior vacuum
_flatura_hash_initium (
    HashTabula* hash,
       Piscina* piscina)
{
    i32 i;

    hash->capites = (s16*)piscina_allocare(piscina,
        HASH_MAGNITUDO * (memoriae_index)magnitudo(s16));
    hash->praevia = (s16*)piscina_allocare(piscina,
        FLATURA_FENESTRA_MAGNITUDO * (memoriae_index)magnitudo(s16));
    hash->fenestra_positus = 0;

    per (i = 0; i < HASH_MAGNITUDO; i++)
    {
        hash->capites[i] = -1;
    }
}


/* Macro pro hash calculation (inlined pro velocitate) */
#define FLATURA_HASH_CALCULARE(datum, positus) \
    ((((i32)(datum)[(positus)] << X) ^ \
      ((i32)(datum)[(positus) + I] << V) ^ \
      ((i32)(datum)[(positus) + II])) & HASH_MASK)

/* Macro pro hash insertion (inlined pro velocitate) */
#define FLATURA_HASH_INSERERE(hash, datum, positus) \
    fac { \
        i32 _h = FLATURA_HASH_CALCULARE(datum, positus); \
        i32 _fi = (positus) & (FLATURA_FENESTRA_MAGNITUDO - I); \
        (hash)->praevia[_fi] = (hash)->capites[_h]; \
        (hash)->capites[_h] = (s16)_fi; \
    } dum (0)

interior i32
_flatura_quaerere_concordantiam (
     HashTabula* hash,
    constans i8* datum,
            i32  positus,
            i32  mensura,
            i32  catena_maxima,
            i32* distantia_output)
{
    i32 h;
    i32 optima_longitudo;
    i32 optima_distantia;
    s16 currens;
    i32 catena_longitudo;

    si (positus + MIN_MATCH > mensura)
    {
        redde 0;
    }

    h                 = FLATURA_HASH_CALCULARE(datum, positus);
    currens           = hash->capites[h];
    optima_longitudo  = 0;
    optima_distantia  = 0;
    catena_longitudo  = 0;

    dum (currens >= 0 && catena_longitudo < catena_maxima)
    {
        i32 candidatus_positus;
        i32 distantia;
        i32 longitudo;
        i32 max_longitudo;

        /* currens >= 0 custodia ansae probatum - conversio tuta */
        i32 basis_fenestrae;
        i32 currens_i;

        basis_fenestrae = positus
            & (i32)~(i32)(FLATURA_FENESTRA_MAGNITUDO - I);
        currens_i           = (i32)(s32)currens;
        candidatus_positus  = basis_fenestrae | currens_i;

        /* Verificare si in fenestra */
        si (candidatus_positus >= positus)
        {
            candidatus_positus -= FLATURA_FENESTRA_MAGNITUDO;
        }

        distantia = positus - candidatus_positus;

        /* <tolera codex="SUBTRACTIO_COMPARATA" (>involutio a disiuncto altero capta: distantia legitima intra FENESTRAM */
        si (distantia <= 0 || distantia > FLATURA_FENESTRA_MAGNITUDO)
        {
            frange;
        }

        /* Comparare strings */
        max_longitudo = mensura - positus;
        si (max_longitudo > MAX_MATCH)
        {
            max_longitudo = MAX_MATCH;
        }

        /* Compare 4 bytes at a time for speed */
        longitudo = 0;
        dum (longitudo + IV <= max_longitudo)
        {
            i32 a;
            i32 b;

            memcpy(&a, datum + candidatus_positus + longitudo, IV);
            memcpy(&b, datum + positus + longitudo, IV);

            si (a != b)
            {
                frange;
            }
            longitudo += IV;
        }

        /* Finish with byte-by-byte (remainder or finding exact mismatch) */
        dum (   longitudo < max_longitudo
             && datum[candidatus_positus + longitudo] == datum[positus
                 + longitudo])
        {
            longitudo++;
        }

        si (longitudo > optima_longitudo)
        {
            optima_longitudo = longitudo;
            optima_distantia = distantia;

            si (longitudo >= MAX_MATCH)
            {
                frange;
            }
        }

        currens = hash->praevia[currens];
        catena_longitudo++;
    }

    si (optima_longitudo >= MIN_MATCH)
    {
        *distantia_output = optima_distantia;
        redde optima_longitudo;
    }

    redde 0;
}

/* Invenire symbolum distantiae (used for distances > 256) */
interior i32
_flatura_distantia_ad_symbolum (
    i32 distantia)
{
    i32 i;

    per (i = 0; i < XXIX; i++)
    {
        si (distantia <= (i32)(distantia_basis[i + I] - I))
        {
            redde i;
        }
    }

    redde XXIX;
}


/* Scribere fixed Huffman codex pro literal/length (using pre-computed table) */
#define FLATURA_SCRIBERE_LITERALEM_FIXAM(scriptor, symbolum) \
    FLATURA_SCRIBERE_BITS(scriptor, (i32)huffman_literal_codes[symbolum], (i32)huffman_literal_bits[symbolum])

/* Scribere fixed Huffman codex pro distantia (using pre-computed table) */
#define FLATURA_SCRIBERE_DISTANTIAM_FIXAM(scriptor, symbolum) \
    FLATURA_SCRIBERE_BITS(scriptor, (i32)huffman_distance_codes[symbolum], V)


FlaturaFructus
flatura_deflare (
                  constans i8* datum,
                          i32  mensura,
    FlaturaCompressioNivellus  nivellus,
                      Piscina* piscina)
{
     FlaturaFructus fructus;
    FlaturaScriptor scriptor;
         HashTabula hash;
                i32 positus;
                i32 catena_maxima;

    si (datum == NIHIL || piscina == NIHIL)
    {
        fructus.status   = FLATURA_STATUS_FRACTA_DATUM;
        fructus.datum    = NIHIL;
        fructus.mensura  = 0;
        redde fructus;
    }

    /* Initialize lookup tables (once) */
    _flatura_huffman_tabulae_initium();

    /* Determinare catena limit ex compression level */
    si (nivellus <= FLATURA_COMPRESSIO_RAPIDA)
    {
        catena_maxima = CATENA_RAPIDA;
    }
    alioquin si (nivellus >= FLATURA_COMPRESSIO_OPTIMA)
    {
        catena_maxima = CATENA_OPTIMA;
    }
    alioquin
    {
        catena_maxima = CATENA_ORDINARIA;
    }

    _flatura_scriptor_initium(&scriptor, piscina, mensura + CCLVI);

    si (mensura == 0)
    {
        /* Datum vacuus - unus stored block vacuus */
        /* Block header: BFINAL=1, BTYPE=00 */
        _flatura_scribere_bits(&scriptor, I, I);
        _flatura_scribere_bits(&scriptor, 0, II);

        /* Align to byte */
        _flatura_scriptor_finire(&scriptor);

        /* LEN = 0 */
        _flatura_scribere_bits(&scriptor, 0, VIII);
        _flatura_scribere_bits(&scriptor, 0, VIII);

        /* NLEN = 0xFFFF */
        _flatura_scribere_bits(&scriptor, 0xFF, VIII);
        _flatura_scribere_bits(&scriptor, 0xFF, VIII);
    }
    alioquin si (nivellus == FLATURA_COMPRESSIO_NULLA)
    {
        /* Stored block (sine compressione) */
        i32 i;
        i32 block_positus;

        block_positus = 0;
        dum (block_positus < mensura)
        {
            i32 block_len;
            b32 finalis;

            block_len = mensura - block_positus;
            si (block_len > 65535)
            {
                block_len = 65535;
            }

            finalis = (block_positus + block_len
                >= mensura) ? VERUM : FALSUM;

            /* Block header: BFINAL=1/0, BTYPE=00 */
            _flatura_scribere_bits(&scriptor, finalis ? I : 0, I);
            _flatura_scribere_bits(&scriptor, 0, II);

            /* Align to byte */
            _flatura_scriptor_finire(&scriptor);

            /* LEN et NLEN */
            _flatura_scribere_bits(&scriptor, block_len & 0xFF, VIII);
            _flatura_scribere_bits(&scriptor, (block_len
                >> VIII) & 0xFF, VIII);
            _flatura_scribere_bits(&scriptor, (~block_len) & 0xFF,
                VIII);
            _flatura_scribere_bits(&scriptor, ((~block_len)
                >> VIII) & 0xFF, VIII);

            /* Datum */
            per (i = 0; i < block_len; i++)
            {
                _flatura_scribere_bits(&scriptor,
                    (i32)datum[block_positus + i], VIII);
            }

            block_positus += block_len;
        }
    }
    alioquin
    {
        /* Fixed Huffman compression */

        /* Block header: BFINAL=1, BTYPE=01 */
        _flatura_scribere_bits(&scriptor, I, I);
        _flatura_scribere_bits(&scriptor, I, II);

        _flatura_hash_initium(&hash, piscina);

        positus = 0;
        dum (positus < mensura)
        {
            i32 longitudo;
            i32 distantia;

            longitudo = 0;
            si (positus + MIN_MATCH <= mensura)
            {
                longitudo = _flatura_quaerere_concordantiam(&hash,
                    datum, positus, mensura, catena_maxima, &distantia);
            }

            si (longitudo >= MIN_MATCH)
            {
                /* Emit length/distance pair */
                i32 len_sym;
                i32 dist_sym;
                i32 len_extra;
                i32 dist_extra;
                i32 len_index;
                i32 i;

                /* Use lookup table for length->symbol */
                len_index  = longitudo_ad_indicem[longitudo - III];
                len_sym    = FLATURA_FIRST_LEN + len_index;
                FLATURA_SCRIBERE_LITERALEM_FIXAM(&scriptor, len_sym);

                si (longitudo_extra_bits[len_index] > 0)
                {
                    len_extra = longitudo - longitudo_basis[len_index];
                    FLATURA_SCRIBERE_BITS(&scriptor, len_extra,
                        (i32)longitudo_extra_bits[len_index]);
                }

                /* Use lookup table for distance->symbol (or linear for large) */
                si (distantia <= CCLVI)
                {
                    dist_sym = distantia_ad_symbolum_tabula[distantia
                        - I];
                }
                alioquin
                {
                    dist_sym =
                        _flatura_distantia_ad_symbolum(distantia);
                }
                FLATURA_SCRIBERE_DISTANTIAM_FIXAM(&scriptor, dist_sym);

                si (distantia_extra_bits[dist_sym] > 0)
                {
                    dist_extra = distantia - distantia_basis[dist_sym];
                    FLATURA_SCRIBERE_BITS(&scriptor, dist_extra,
                        (i32)distantia_extra_bits[dist_sym]);
                }

                /* Inserere in hash (using inlined macro) */
                per (i = 0; i < longitudo; i++)
                {
                    si (positus + i + MIN_MATCH <= mensura)
                    {
                        FLATURA_HASH_INSERERE(&hash, datum, positus
                            + i);
                    }
                }

                positus += longitudo;
            }
            alioquin
            {
                /* Emit literal */
                FLATURA_SCRIBERE_LITERALEM_FIXAM(&scriptor,
                    (i32)(datum[positus] & 0xFF));

                si (positus + MIN_MATCH <= mensura)
                {
                    FLATURA_HASH_INSERERE(&hash, datum, positus);
                }

                positus++;
            }
        }

        /* End of block symbol (256) */
        FLATURA_SCRIBERE_LITERALEM_FIXAM(&scriptor, CCLVI);
    }

    _flatura_scriptor_finire(&scriptor);

    fructus.status   = FLATURA_STATUS_OK;
    fructus.datum    = scriptor.datum;
    fructus.mensura  = scriptor.positus;

    redde fructus;
}


/* ========================================================================
 * GZIP DEFLATIO
 * ======================================================================== */

FlaturaFructus
flatura_gzip_deflare (
                  constans i8* datum,
                          i32  mensura,
    FlaturaCompressioNivellus  nivellus,
                      Piscina* piscina)
{
    FlaturaFructus  fructus;
    FlaturaFructus  deflate_fructus;
                i8* output;
               i32  output_positus;
               i32  crc;

    si (datum == NIHIL || piscina == NIHIL)
    {
        fructus.status   = FLATURA_STATUS_FRACTA_DATUM;
        fructus.datum    = NIHIL;
        fructus.mensura  = 0;
        redde fructus;
    }

    /* Deflare datum */
    deflate_fructus = flatura_deflare(datum, mensura, nivellus,
        piscina);

    si (deflate_fructus.status != FLATURA_STATUS_OK)
    {
        redde deflate_fructus;
    }

    /* Calculare CRC-32 */
    crc = flatura_crc32(datum, mensura);

    /* Allocare output: header(10) + deflate + trailer(8) */
    output = (i8*)piscina_allocare(piscina, (memoriae_index)(X
        + deflate_fructus.mensura + VIII));
    output_positus = 0;

    /* Gzip header */
    output[output_positus++] = (i8)0x1F;           /* Magic 1 */
    output[output_positus++] = (i8)0x8B;           /* Magic 2 */
    output[output_positus++] = VIII;               /* Compression method: deflate */
    output[output_positus++] = 0;                  /* Flags: nulla */
    output[output_positus++] = 0;                  /* MTIME[0] */
    output[output_positus++] = 0;                  /* MTIME[1] */
    output[output_positus++] = 0;                  /* MTIME[2] */
    output[output_positus++] = 0;                  /* MTIME[3] */
    output[output_positus++] = 0;                  /* XFL */
    output[output_positus++] = (i8)0xFF;           /* OS: unknown */

    /* Deflate datum */
    memcpy(output + output_positus, deflate_fructus.datum,
        (size_t)deflate_fructus.mensura);
    output_positus += deflate_fructus.mensura;

    /* Gzip trailer: CRC-32 (little-endian) */
    output[output_positus++] = (i8)(crc & 0xFF);
    output[output_positus++] = (i8)((crc >> VIII) & 0xFF);
    output[output_positus++] = (i8)((crc >> XVI) & 0xFF);
    output[output_positus++] = (i8)((crc >> XXIV) & 0xFF);

    /* Gzip trailer: ISIZE (little-endian) */
    output[output_positus++] = (i8)(mensura & 0xFF);
    output[output_positus++] = (i8)((mensura >> VIII) & 0xFF);
    output[output_positus++] = (i8)((mensura >> XVI) & 0xFF);
    output[output_positus++] = (i8)((mensura >> XXIV) & 0xFF);

    fructus.status   = FLATURA_STATUS_OK;
    fructus.datum    = output;
    fructus.mensura  = output_positus;

    redde fructus;
}


/* ========================================================================
 * UTILITAS
 * ======================================================================== */

i32
flatura_maxima_magnitudo_compressa (
    i32 mensura_originalis)
{
    /* Worst case: stored blocks with overhead */
    /* Per 65535 bytes: 5 bytes header */
    i32 numerus_blocks;

    numerus_blocks = (mensura_originalis + 65534) / 65535;

    redde mensura_originalis + (numerus_blocks * V) + XVIII;  /* +18 pro gzip header/trailer */
}

constans character*
flatura_status_nuntium (
    FlaturaStatus status)
{
    commutatio (status)
    {
        casus FLATURA_STATUS_OK:
            redde "Successus";
        casus FLATURA_STATUS_FRACTA_DATUM:
            redde "Datum invalidum";
        casus FLATURA_STATUS_FRACTA_HUFFMAN:
            redde "Arbor Huffman invalida";
        casus FLATURA_STATUS_FRACTA_DISTANTIA:
            redde "Distantia invalida";
        casus FLATURA_STATUS_FRACTA_ALLOCATIO:
            redde "Allocatio fallita";
        casus FLATURA_STATUS_INCOMPLETUS:
            redde "Datum incompletus";
        casus FLATURA_STATUS_GZIP_FRACTA:
            redde "Gzip format invalidum";
        casus FLATURA_STATUS_NIMIS:
            redde "Fluxus plus vult quam capacitas";
        casus FLATURA_STATUS_ZLIB_FRACTA:
            redde "Caput zlib invalidum";
        casus FLATURA_STATUS_ADLER_FRACTA:
            redde "Adler-32 non congruit";
        ordinarius:
            redde "Error ignotus";
    }
}
