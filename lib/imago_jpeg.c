/* imago_jpeg.c - decodificator JPEG domus (spec II)
 *
 * ORDO: _signa_ambulare signa legit (caput usque ad SOF; aperire usque
 * ad SOS primum, segmenta indicans, recusationes NON_SUSTENTATUM et
 * NIMIS_MAGNA DIFFERENS ut index segmentorum etiam in recusatione
 * plenus sit). Fascia versum MCU decodificat: Huffman, IDCT islow,
 * conversio coloris in RGBA.
 *
 * OCTETIM UT djpeg -dct int (D11), ex libjpeg-turbo 3.0.3 lecto (non
 * copiato): IDCT islow (CONST_BITS XIII, PASS1_BITS II, factorizatio
 * Loeffler-Ligtenberg-Moschytz, intermedia LXIV bitorum ut JLONG,
 * spatium operis XXXII bitorum); tabula limitis post IDCT forma
 * clausa: valor ad X bitos signatos involvitur, +CXXVIII, coercetur;
 * coefficientes ad XVI bitos ut JCOEF; YCbCr JFIF SCALEBITS XVI
 * constantibus integris (FIX(1.40200) = 91881 ...).
 *
 * LECTOR BITORUM: FF 00 = FF; FF impletionis ante signum transiliuntur;
 * ad signum (aut finem datorum) consistit et zephyros fictos dat, eos
 * numerans: quadrum quod fictos consumit = TRUNCATUM (spec D9).
 *
 * RST STRICTE: post omne intervallum signum RSTn proximum ordine
 * exspectatur; aliud aut nullum = SIGNUM_MALUM (non resynchronizatio).
 *
 * T6: componentes I aut III factoribus 1x1, scansio una intertexta.
 * Subsampulatio (T7), progressivus (T8), scala (T9) NON_SUSTENTATUM.
 *
 * ARITHMETICA INTEGRA SOLA (D3). Omnis allocatio ex piscina (D6).
 * Translatio dextra numeri signati: arithmetica (clang, ut libjpeg
 * RIGHT_SHIFT).
 */
#include "imago_jpeg.h"
#include <string.h>

/* signa (octetus secundus) */
#define SIGNUM_SOI   0xD8
#define SIGNUM_EOI   0xD9
#define SIGNUM_SOS   0xDA
#define SIGNUM_DQT   0xDB
#define SIGNUM_DNL   0xDC
#define SIGNUM_DRI   0xDD
#define SIGNUM_DHT   0xC4
#define SIGNUM_COM   0xFE
#define SIGNUM_RST_PRIMUM  0xD0
/* signum pendens fictum: data defecerunt */
#define FINIS_DATORUM 0x100

#define IDCT_CONST   XIII
#define IDCT_BITUS_PRIMI   II

/* constantiae islow (FIX(x) ad CONST_BITS XIII) */
#define F_0_298631336  2446
#define F_0_390180644  3196
#define F_0_541196100  4433
#define F_0_765366865  6270
#define F_0_899976223  7373
#define F_1_175875602  9633
#define F_1_501321110  12299
#define F_1_847759065  15137
#define F_1_961570560  16069
#define F_2_053119869  16819
#define F_2_562915447  20995
#define F_3_072711026  25172

/* YCbCr -> RGB, SCALEBITS XVI (jdcolor.c) */
#define CR_R  91881
#define CB_B  116130
#define CR_G  46802
#define CB_G  22554
#define DIMIDIUM_XVI 32768

/* descalare cum rotundatione (DESCALE libjpeg) */
#define REDUCERE(x, n) (((x) + ((s64)I << ((n) - I))) >> (n))

#define PROSPECTUS     IX

/* variantes SOF */
#define VARIANS_SEQUENTIALIS  I
#define VARIANS_PROGRESSIVUS  II

/* ordo naturalis ex zigzag (index zigzag -> index naturalis) */
hic_manens constans i8 ORDO_NATURALIS[LXIV] = {
     0,  1,  8, 16,  9,  2,  3, 10,
    17, 24, 32, 25, 18, 11,  4,  5,
    12, 19, 26, 33, 40, 48, 41, 34,
    27, 20, 13,  6,  7, 14, 21, 28,
    35, 42, 49, 56, 57, 50, 43, 36,
    29, 22, 15, 23, 30, 37, 44, 51,
    58, 59, 52, 45, 38, 31, 39, 46,
    53, 60, 61, 54, 47, 55, 62, 63
};


/* ==================================================
 * Typi
 * ================================================== */

nomen structura {
     b32 definita;
     i32 numerus;
      i8 valores[CCLVI];
     s32 maximus[XVIII];   /* codex maximus per longitudinem; -1 */
     s32 delta[XVII];      /* index valoris - codex minimus */
     /* (longitudo << VIII) | symbolum; 0 = via lenta */
     i16 rapida[DXII];
} JpegHuffman;

nomen structura {
    i32 identitas;
    i32 h;
    i32 v;
    i32 tabula_quant;
    i32 tabula_dc;
    i32 tabula_ac;
    /* arithmetica insignata: involutio definita */
    i32  praedictor;
    i32  quadra_versus;     /* quadra per versum (MCU impleta) */
     i8* plana;             /* quadra_versus*8 x v*8 specimina */
    i32  gradus_planae;
} JpegComponens;

structura ImagoJpeg {
      constans i8* datum;
              i32  mensura;
     ImagoRelatio* relatio;
          Piscina* piscina;
              b32  segmenta_petita;
              i32  capacitas_segmentorum;

    /* caput */
               i32 varians;
               b32 sof_visum;
               i32 latitudo;
               i32 altitudo;
               i32 componentes;
     JpegComponens comp[III];
               i32 hmax;
               i32 vmax;
               i32 quant[IV][LXIV];   /* ordine naturali */
               b32 quant_definita[IV];
       JpegHuffman dc[IV];
       JpegHuffman ac[IV];
               i32 intervallum;
               b32 jfif;
               b32 adobe;
               i32 adobe_transformatio;
               b32 rgb;

    /* recusatio dilata usque ad SOS */
           ImagoStatus  dilata;
    constans character* dilata_causa;

    /* scansio */
              i32 scansio_numerus;
              i32 scansio_ordo[III];
              i32 mcu_latitudo;
              i32 mcu_altitudo;
              i32 mcu_versus_proximus;
              i32 mcu_in_intervallo;
              i32 restitutiones;

    /* lector bitorum */
              i32 positus;
              i32 alveus;
              i32 bitus;
              i32 ficti;
              i32 signum_pendens;
              i32 positus_signi;

    /* fascia */
               i8* fascia;
              i32  fascia_versus;
              b32  finitum;
};


/* ==================================================
 * Auxilia
 * ================================================== */

interior i32
_legere_duo (
    constans i8* p)
{
    redde ((i32)p[0] << VIII) | (i32)p[1];
}

interior ImagoStatus
_recusare (
          ImagoRelatio* relatio,
           ImagoStatus  status,
    constans character* causa)
{
    relatio->status  = status;
    relatio->causa   = causa;
    redde status;
}

/* recusatio dilata: prima vincit */
interior vacuum
_differre (
             ImagoJpeg* j,
           ImagoStatus  status,
    constans character* causa)
{
    si (j->dilata == IMAGO_STATUS_BENE)
    {
        j->dilata        = status;
        j->dilata_causa  = causa;
    }
}

interior vacuum
_relationem_initiare (
    ImagoRelatio* relatio)
{
    memset(relatio, ZEPHYRUM, magnitudo(*relatio));
    relatio->status  = IMAGO_STATUS_BENE;
    relatio->forma   = IMAGO_FORMA_JPEG;
    relatio->causa   = "";
    relatio->versio  = IMAGO_DECODIFICATOR_VERSIO;
}

/* coefficiens ad XVI bitos signatos (JCOEF short) */
interior s32
_ad_sedecim (
    i32 valor)
{
    i32 humilis = valor & 0xFFFF;

    redde humilis >= 0x8000 ? (s32)humilis - 65536 : (s32)humilis;
}

/* limes post IDCT (forma clausa tabulae range_limit libjpeg) */
interior i8
_limitare_idct (
    s64 x)
{
    i32 m = (i32)x & 1023;
    s32 v = (m < 512 ? (s32)m : (s32)m - 1024) + CXXVIII;

    redde v < 0 ? (i8)0 : (v > CCLV ? (i8)CCLV : (i8)v);
}

interior i8
_coercere (
    s32 v)
{
    redde v < 0 ? (i8)0 : (v > CCLV ? (i8)CCLV : (i8)v);
}


/* ==================================================
 * Huffman
 * ================================================== */

/* tabulam derivatam construere (Annex C); FALSUM si codices nimii */
interior b32
_huffman_construere (
     JpegHuffman* tabula,
     constans i8* bits,
             b32  continuus)
{
    i32 codex  = 0;
    i32 k      = 0;
    i32 l;
    i32 i;

    per (i = 0; i < DXII; i++)
    {
        tabula->rapida[i] = 0;
    }
    per (l = I; l <= XVI; l++)
    {
        i32 n = (i32)bits[l - I];

        si (n > 0)
        {
            tabula->delta[l]    = (s32)k - (s32)codex;
            tabula->maximus[l]  = (s32)(codex + n - I);
            /* codices breves in tabulam rapidam */
            si (l <= PROSPECTUS)
            {
                per (i = 0; i < n; i++)
                {
                    i32 basis = (codex + i) << (PROSPECTUS - l);
                    i32 r;

                    per (r = 0; r < (I << (PROSPECTUS - l)); r++)
                    {
                        tabula->rapida[basis + r] = (i16)((l << VIII)
                            | (i32)tabula->valores[k + i]);
                    }
                }
            }
        }
        alioquin
        {
            tabula->maximus[l] = -1;
        }
        codex  += n;
        k      += n;
        /* codex ex unitatibus solis non licet (ut libjpeg) */
        si (codex >= (I << l))
        {
            redde FALSUM;
        }
        codex <<= I;
    }
    tabula->maximus[XVII] = 0x7FFFFFFF;
    /* symbola DC (magnitudines) ultra XV non licent */
    si (continuus)
    {
        per (i = 0; i < tabula->numerus; i++)
        {
            si (tabula->valores[i] > XV)
            {
                redde FALSUM;
            }
        }
    }
    tabula->definita = VERUM;
    redde VERUM;
}


/* ==================================================
 * Lector bitorum
 * ================================================== */

interior i32
_octetum_capere (
    ImagoJpeg* j)
{
    i32 o;
    i32 c;

    si (j->signum_pendens != 0)
    {
        j->ficti += VIII;
        redde 0;
    }
    si (j->positus >= j->mensura)
    {
        j->signum_pendens  = FINIS_DATORUM;
        j->positus_signi   = j->mensura;
        j->ficti           += VIII;
        redde 0;
    }
    o = (i32)j->datum[j->positus++];
    si (o != 0xFF)
    {
        redde o;
    }
    /* FF: impletio transilitur, FF 00 = FF, aliud = signum */
    dum (j->positus < j->mensura && j->datum[j->positus] == 0xFF)
    {
        j->positus++;
    }
    si (j->positus >= j->mensura)
    {
        j->signum_pendens  = FINIS_DATORUM;
        j->positus_signi   = j->mensura;
        j->ficti           += VIII;
        redde 0;
    }
    c = (i32)j->datum[j->positus];
    si (c == 0)
    {
        j->positus++;
        redde 0xFF;
    }
    j->signum_pendens  = c;
    j->positus_signi   = j->positus - I;
    j->positus++;
    j->ficti += VIII;
    redde 0;
}

/* alveum implere usque ad n bitos (n <= XXIV) */
interior vacuum
_implere (
    ImagoJpeg* j,
          i32  n)
{
    dum (j->bitus < n)
    {
        j->alveus  = (j->alveus << VIII) | _octetum_capere(j);
        j->bitus   += VIII;
    }
}

interior i32
_bitus_legere (
    ImagoJpeg* j,
          i32  n)
{
    i32 v;

    si (n == 0)
    {
        redde 0;
    }
    _implere(j, n);
    v         = (j->alveus >> (j->bitus - n)) & (i32)((I << n) - I);
    j->bitus  -= n;
    redde v;
}

/* bitus ficti consumpti? (ficti in fundo alvei stant) */
interior b32
_fictos_consumpsit (
    constans ImagoJpeg* j)
{
    redde j->bitus < j->ficti;
}

/* symbolum Huffman; -1 si codex abest */
interior s32
_symbolum (
               ImagoJpeg* j,
    constans JpegHuffman* tabula)
{
    i32 aspectus;
    i32 e;
    i32 l;
    i32 codex;

    _implere(j, XVI);
    aspectus  = (j->alveus >> (j->bitus - PROSPECTUS)) & 0x1FF;
    e         = (i32)(s32)tabula->rapida[aspectus];
    si (e != 0)
    {
        j->bitus -= e >> VIII;
        redde (s32)(e & 0xFF);
    }
    per (l = PROSPECTUS + I; l <= XVI; l++)
    {
        codex = (j->alveus >> (j->bitus - l)) & (i32)((I << l) - I);
        si (tabula->maximus[l] >= 0 && (s32)codex <= tabula->maximus[l])
        {
            j->bitus -= l;
            redde (s32)tabula->valores[(s32)codex + tabula->delta[l]];
        }
    }
    redde -1;
}

/* valorem s bitorum extendere (F.12) */
interior s32
_extendere (
    i32 v,
    i32 s)
{
    si (s == 0)
    {
        redde 0;
    }
    si (v < (I << (s - I)))
    {
        redde (s32)v - ((s32)I << s) + I;
    }
    redde (s32)v;
}


/* ==================================================
 * IDCT islow (jidctint.c)
 * ================================================== */

interior vacuum
_idct_integra (
    constans s32* coef,
    constans i32* quant,
             i8* ex,
             i32  gradus)
{
    s32 spatium[LXIV];
    s64 t0, t1, t2, t3;
    s64 t10, t11, t12, t13;
    s64 z1, z2, z3, z4, z5;
    i32 c;

    /* transitus I: columnae */
    per (c = 0; c < VIII; c++)
    {
        constans s32* in  = coef + c;
        constans i32* q   = quant + c;
                 s32* w   = spatium + c;

        si (   in[VIII]  == 0 && in[XVI] == 0 && in[XXIV] == 0
            && in[XXXII] == 0 && in[XL] == 0 && in[XLVIII] == 0
            && in[LVI]   == 0)
        {
            s32 dc = (in[0] * (s32)q[0]) * (s32)(I << IDCT_BITUS_PRIMI);

            w[0]      = w[VIII] = w[XVI] = w[XXIV] = dc;
            w[XXXII]  = w[XL] = w[XLVIII] = w[LVI] = dc;
            perge;
        }
        z2   = (s64)(in[XVI] * (s32)q[XVI]);
        z3   = (s64)(in[XLVIII] * (s32)q[XLVIII]);
        z1   = (z2 + z3) * F_0_541196100;
        t2   = z1 + z3 * (-F_1_847759065);
        t3   = z1 + z2 * F_0_765366865;
        z2   = (s64)(in[0] * (s32)q[0]);
        z3   = (s64)(in[XXXII] * (s32)q[XXXII]);
        t0   = (z2 + z3) * ((s64)I << IDCT_CONST);
        t1   = (z2 - z3) * ((s64)I << IDCT_CONST);
        t10  = t0 + t3;
        t13  = t0 - t3;
        t11  = t1 + t2;
        t12  = t1 - t2;

        t0 = (s64)(in[LVI] * (s32)q[LVI]);
        t1 = (s64)(in[XL] * (s32)q[XL]);
        t2 = (s64)(in[XXIV] * (s32)q[XXIV]);
        t3 = (s64)(in[VIII] * (s32)q[VIII]);
        z1 = t0 + t3;
        z2 = t1 + t2;
        z3 = t0 + t2;
        z4 = t1 + t3;
        z5 = (z3 + z4) * F_1_175875602;
        t0 = t0 * F_0_298631336;
        t1 = t1 * F_2_053119869;
        t2 = t2 * F_3_072711026;
        t3 = t3 * F_1_501321110;
        z1 = z1 * (-F_0_899976223);
        z2 = z2 * (-F_2_562915447);
        z3 = z3 * (-F_1_961570560);
        z4 = z4 * (-F_0_390180644);
        z3 += z5;
        z4 += z5;
        t0 += z1 + z3;
        t1 += z2 + z4;
        t2 += z2 + z3;
        t3 += z1 + z4;

        w[0] = (s32)REDUCERE(t10 + t3, IDCT_CONST
            - IDCT_BITUS_PRIMI);
        w[LVI] = (s32)REDUCERE(t10 - t3, IDCT_CONST
            - IDCT_BITUS_PRIMI);
        w[VIII] = (s32)REDUCERE(t11 + t2, IDCT_CONST
            - IDCT_BITUS_PRIMI);
        w[XLVIII] = (s32)REDUCERE(t11 - t2, IDCT_CONST
            - IDCT_BITUS_PRIMI);
        w[XVI] = (s32)REDUCERE(t12 + t1, IDCT_CONST
            - IDCT_BITUS_PRIMI);
        w[XL] = (s32)REDUCERE(t12 - t1, IDCT_CONST
            - IDCT_BITUS_PRIMI);
        w[XXIV] = (s32)REDUCERE(t13 + t0, IDCT_CONST
            - IDCT_BITUS_PRIMI);
        w[XXXII] = (s32)REDUCERE(t13 - t0, IDCT_CONST
            - IDCT_BITUS_PRIMI);
    }

    /* transitus II: versus */
    per (c = 0; c < VIII; c++)
    {
        constans s32* w = spatium + c * VIII;
                  i8* o = ex + c * gradus;

        si (   w[1] == 0 && w[2] == 0 && w[3] == 0 && w[4] == 0
            && w[5] == 0 && w[6] == 0 && w[7] == 0)
        {
            i8 dc = _limitare_idct(REDUCERE((s64)w[0], IDCT_BITUS_PRIMI
                + III));

            o[0] = o[1] = o[2] = o[3] = dc;
            o[4] = o[5] = o[6] = o[7] = dc;
            perge;
        }
        z2   = (s64)w[2];
        z3   = (s64)w[6];
        z1   = (z2 + z3) * F_0_541196100;
        t2   = z1 + z3 * (-F_1_847759065);
        t3   = z1 + z2 * F_0_765366865;
        t0   = ((s64)w[0] + (s64)w[4]) * ((s64)I << IDCT_CONST);
        t1   = ((s64)w[0] - (s64)w[4]) * ((s64)I << IDCT_CONST);
        t10  = t0 + t3;
        t13  = t0 - t3;
        t11  = t1 + t2;
        t12  = t1 - t2;

        t0 = (s64)w[7];
        t1 = (s64)w[5];
        t2 = (s64)w[3];
        t3 = (s64)w[1];
        z1 = t0 + t3;
        z2 = t1 + t2;
        z3 = t0 + t2;
        z4 = t1 + t3;
        z5 = (z3 + z4) * F_1_175875602;
        t0 = t0 * F_0_298631336;
        t1 = t1 * F_2_053119869;
        t2 = t2 * F_3_072711026;
        t3 = t3 * F_1_501321110;
        z1 = z1 * (-F_0_899976223);
        z2 = z2 * (-F_2_562915447);
        z3 = z3 * (-F_1_961570560);
        z4 = z4 * (-F_0_390180644);
        z3 += z5;
        z4 += z5;
        t0 += z1 + z3;
        t1 += z2 + z4;
        t2 += z2 + z3;
        t3 += z1 + z4;

        o[0] = _limitare_idct(REDUCERE(t10 + t3,
            IDCT_CONST + IDCT_BITUS_PRIMI + III));
        o[7] = _limitare_idct(REDUCERE(t10 - t3,
            IDCT_CONST + IDCT_BITUS_PRIMI + III));
        o[1] = _limitare_idct(REDUCERE(t11 + t2,
            IDCT_CONST + IDCT_BITUS_PRIMI + III));
        o[6] = _limitare_idct(REDUCERE(t11 - t2,
            IDCT_CONST + IDCT_BITUS_PRIMI + III));
        o[2] = _limitare_idct(REDUCERE(t12 + t1,
            IDCT_CONST + IDCT_BITUS_PRIMI + III));
        o[5] = _limitare_idct(REDUCERE(t12 - t1,
            IDCT_CONST + IDCT_BITUS_PRIMI + III));
        o[3] = _limitare_idct(REDUCERE(t13 + t0,
            IDCT_CONST + IDCT_BITUS_PRIMI + III));
        o[4] = _limitare_idct(REDUCERE(t13 - t0,
            IDCT_CONST + IDCT_BITUS_PRIMI + III));
    }
}


/* ==================================================
 * Segmenta (tabulae, SOF, SOS)
 * ================================================== */

interior b32
_segmentum_addere (
    ImagoJpeg* j,
          i32  genus,
          i32  positus,
          i32  longitudo)
{
      ImagoRelatio* r = j->relatio;
    ImagoSegmentum* s;

    si (r->segmenta_numerus >= j->capacitas_segmentorum)
    {
                    i32  nova;
         ImagoSegmentum* novum;

        nova = j->capacitas_segmentorum == 0 ? VIII
            : j->capacitas_segmentorum * II;
        novum = (ImagoSegmentum*)piscina_conari_allocare(j->piscina,
            (memoriae_index)nova * magnitudo(ImagoSegmentum));
        si (novum == NIHIL)
        {
            redde FALSUM;
        }
        si (r->segmenta_numerus > 0)
        {
            memcpy(novum, r->segmenta, (size_t)r->segmenta_numerus
                * magnitudo(ImagoSegmentum));
        }
        r->segmenta               = novum;
        j->capacitas_segmentorum  = nova;
    }
    s             = r->segmenta + r->segmenta_numerus;
    s->genus      = genus;
    s->positus    = positus;
    s->longitudo  = longitudo;
    r->segmenta_numerus++;
    redde VERUM;
}

interior ImagoStatus
_dqt_legere (
        ImagoJpeg* j,
      constans i8* p,
              i32  n)
{
    i32 i = 0;

    dum (i < n)
    {
        i32 praecisio_q  = (i32)p[i] >> IV;
        i32 numerus_q    = (i32)p[i] & XV;
        i32 k;

        i++;
        si (   praecisio_q > I || numerus_q > III
            || i + LXIV * (praecisio_q + I) > n)
        {
            redde _recusare(j->relatio, IMAGO_STATUS_CAPUT_MALUM,
                "DQT malum");
        }
        per (k = 0; k < LXIV; k++)
        {
            j->quant[numerus_q][ORDO_NATURALIS[k]] = praecisio_q
                == 0 ? (i32)p[i + k]
                : _legere_duo(p + i + k * II);
        }
        i                             += LXIV * (praecisio_q + I);
        j->quant_definita[numerus_q]  = VERUM;
    }
    redde IMAGO_STATUS_BENE;
}

interior ImagoStatus
_dht_legere (
        ImagoJpeg* j,
      constans i8* p,
              i32  n)
{
    i32 i = 0;

    dum (i < n)
    {
                 i32  classis;
                 i32  numerus_tabulae;
                 i32  numerus = 0;
                 i32  k;
         JpegHuffman* tabula;

        si (i + XVII > n)
        {
            redde _recusare(j->relatio, IMAGO_STATUS_CAPUT_MALUM,
                "DHT malum");
        }
        classis          = (i32)p[i] >> IV;
        numerus_tabulae  = (i32)p[i] & XV;
        si (classis > I || numerus_tabulae > III)
        {
            redde _recusare(j->relatio, IMAGO_STATUS_CAPUT_MALUM,
                "DHT index malus");
        }
        per (k = 0; k < XVI; k++)
        {
            numerus += (i32)p[i + I + k];
        }
        si (numerus > CCLVI || i + XVII + numerus > n)
        {
            redde _recusare(j->relatio, IMAGO_STATUS_HUFFMAN_MALUM,
                "DHT codices nimii");
        }
        tabula = classis
            == 0 ? &j->dc[numerus_tabulae] : &j->ac[numerus_tabulae];
        tabula->numerus = numerus;
        memcpy(tabula->valores, p + i + XVII, (size_t)numerus);
        si (!_huffman_construere(tabula, p + i + I, classis == 0))
        {
            redde _recusare(j->relatio, IMAGO_STATUS_HUFFMAN_MALUM,
                "tabula Huffman mala");
        }
        i += XVII + numerus;
    }
    redde IMAGO_STATUS_BENE;
}

/* SOF: structura mala statim; varietates non sustentatae et limites
 * DIFFERUNTUR (index segmentorum plenus usque ad SOS) */
interior ImagoStatus
_sof_legere (
                 ImagoJpeg* j,
                       i32  signum,
               constans i8* p,
                       i32  n,
    constans ImagoOptiones* optiones)
{
    i32 praecisio;
    i32 k;
    i64 pixela;

    si (j->sof_visum)
    {
        redde _recusare(j->relatio, IMAGO_STATUS_CAPUT_MALUM,
            "SOF iteratum");
    }
    j->sof_visum = VERUM;
    si (n < VI || n != VI + III * (i32)p[V])
    {
        redde _recusare(j->relatio, IMAGO_STATUS_CAPUT_MALUM,
            "SOF longitudo mala");
    }
    praecisio                   = (i32)p[0];
    j->altitudo                 = _legere_duo(p + I);
    j->latitudo                 = _legere_duo(p + III);
    j->componentes              = (i32)p[V];
    j->relatio->latitudo        = j->latitudo;
    j->relatio->altitudo        = j->altitudo;
    j->relatio->latitudo_plena  = j->latitudo;
    j->relatio->altitudo_plena  = j->altitudo;

    /* varians: anti-scopus est 'alioquin baseline'; quodque
     * nominatur */
    si (signum == 0xC0 || signum == 0xC1)
    {
        j->varians = VARIANS_SEQUENTIALIS;
    }
    alioquin si (signum == 0xC2)
    {
        j->varians = VARIANS_PROGRESSIVUS;
        _differre(j, IMAGO_STATUS_NON_SUSTENTATUM, "progressivus (T8)");
    }
    alioquin si (signum >= 0xC9)
    {
        _differre(j, IMAGO_STATUS_NON_SUSTENTATUM, "JPEG arithmeticus");
    }
    alioquin si (signum == 0xC3)
    {
        _differre(j, IMAGO_STATUS_NON_SUSTENTATUM, "JPEG sine damno");
    }
    alioquin
    {
        _differre(j, IMAGO_STATUS_NON_SUSTENTATUM, "JPEG hierarchicus");
    }

    si (praecisio != VIII)
    {
        si (praecisio != XII && praecisio != XVI)
        {
            redde _recusare(j->relatio, IMAGO_STATUS_CAPUT_MALUM,
                "praecisio illicita");
        }
        _differre(j, IMAGO_STATUS_NON_SUSTENTATUM,
            "praecisio non VIII");
    }
    si (j->latitudo == 0)
    {
        redde _recusare(j->relatio, IMAGO_STATUS_CAPUT_MALUM,
            "latitudo nulla");
    }
    si (j->altitudo == 0)
    {
        _differre(j, IMAGO_STATUS_NON_SUSTENTATUM, "altitudo per DNL");
    }
    si (j->componentes == 0 || j->componentes > IV)
    {
        redde _recusare(j->relatio, IMAGO_STATUS_CAPUT_MALUM,
            "numerus componentium illicitus");
    }
    si (j->componentes == II || j->componentes == IV)
    {
        _differre(j, IMAGO_STATUS_NON_SUSTENTATUM,
            "componentes II aut IV (CMYK/YCCK)");
    }

    j->hmax = I;
    j->vmax = I;
    per (k = 0; k < j->componentes; k++)
    {
        constans i8* c = p + VI + k * III;
                i32  h = (i32)c[I] >> IV;
                i32  v = (i32)c[I] & XV;
                i32  m;

        si (h < I || h > IV || v < I || v > IV || c[II] > III)
        {
            redde _recusare(j->relatio, IMAGO_STATUS_CAPUT_MALUM,
                "componens malus in SOF");
        }
        per (m = 0; m < k; m++)
        {
            si ((i32)p[VI + m * III] == (i32)c[0])
            {
                redde _recusare(j->relatio, IMAGO_STATUS_CAPUT_MALUM,
                    "componens iteratus");
            }
        }
        si (k < III)
        {
            j->comp[k].identitas     = (i32)c[0];
            j->comp[k].h             = h;
            j->comp[k].v             = v;
            j->comp[k].tabula_quant  = (i32)c[II];
            si (h > j->hmax)
            {
                j->hmax = h;
            }
            si (v > j->vmax)
            {
                j->vmax = v;
            }
        }
    }
    /* componens unus: scansio non intertexta, MCU = quadrum unum */
    si (j->componentes == I)
    {
        j->comp[0].h  = I;
        j->comp[0].v  = I;
        j->hmax       = I;
        j->vmax       = I;
    }
    si (j->hmax > I || j->vmax > I)
    {
        _differre(j, IMAGO_STATUS_NON_SUSTENTATUM,
            "chroma deminutum (T7)");
    }

    /* scala (T9) et limites */
    si (optiones != NIHIL && optiones->scala > I)
    {
        _differre(j, IMAGO_STATUS_NON_SUSTENTATUM,
            optiones->scala == II || optiones->scala == IV
            || optiones->scala
                == VIII ? "scala (T9)" : "scala illicita");
    }
    pixela = (i64)j->latitudo * (i64)j->altitudo;
    si (   optiones != NIHIL && optiones->latus_maximum > 0
        && (   j->latitudo > optiones->latus_maximum
            || j->altitudo > optiones->latus_maximum))
    {
        _differre(j, IMAGO_STATUS_NIMIS_MAGNA,
            "latus ultra limitem vocantis");
    }
    si (   optiones != NIHIL && optiones->pixela_maxima > 0
        && pixela > (i64)optiones->pixela_maxima)
    {
        _differre(j, IMAGO_STATUS_NIMIS_MAGNA,
            "pixela ultra limitem vocantis");
    }
    si (pixela > (i64)IMAGO_PIXELA_LIMES_DURUS)
    {
        _differre(j, IMAGO_STATUS_NIMIS_MAGNA,
            "pixela ultra limitem durum");
    }
    redde IMAGO_STATUS_BENE;
}

interior ImagoStatus
_sos_legere (
        ImagoJpeg* j,
      constans i8* p,
              i32  n)
{
    i32 ns;
    i32 k;

    si (!j->sof_visum)
    {
        redde _recusare(j->relatio, IMAGO_STATUS_CAPUT_MALUM,
            "SOS ante SOF");
    }
    si (n < I)
    {
        redde _recusare(j->relatio, IMAGO_STATUS_CAPUT_MALUM,
            "SOS malum");
    }
    ns = (i32)p[0];
    si (ns < I || ns > IV || n != IV + II * ns)
    {
        redde _recusare(j->relatio, IMAGO_STATUS_CAPUT_MALUM,
            "SOS longitudo mala");
    }
    per (k = 0; k < ns; k++)
    {
        i32 cs = (i32)p[I + k * II];
        i32 td = (i32)p[II + k * II] >> IV;
        i32 ta = (i32)p[II + k * II] & XV;
        i32 m;
        s32 index = -1;

        per (m = 0; m < j->componentes && m < III; m++)
        {
            si (j->comp[m].identitas == cs)
            {
                index = (s32)m;
            }
        }
        si (index < 0 || td > III || ta > III)
        {
            redde _recusare(j->relatio, IMAGO_STATUS_CAPUT_MALUM,
                "componens ignotus in SOS");
        }
        si (k < III)
        {
            j->scansio_ordo[k] = (i32)index;
        }
        j->comp[(i32)index].tabula_dc = td;
        j->comp[(i32)index].tabula_ac = ta;
    }
    j->scansio_numerus = ns;

    si (   j->varians == VARIANS_SEQUENTIALIS
        && (p[I + ns * II] != 0 || p[II + ns * II] != LXIII
            || p[III + ns * II] != 0))
    {
        redde _recusare(j->relatio, IMAGO_STATUS_CAPUT_MALUM,
            "SOS sequentialis Ss/Se/A mala");
    }
    redde IMAGO_STATUS_BENE;
}


/* ==================================================
 * Ambulatio signorum
 * ================================================== */

#define AMBULATIO_CAPUT    I   /* usque ad SOF */
#define AMBULATIO_TABULAE  II  /* usque ad SOS primum */
#define AMBULATIO_FINIS    III /* post scansionem usque ad EOI */

/* positus = initium (post SOI aut ad signum post scansionem); redde
 * status. In TABULAE consistit post segmentum SOS (j->positus = initium
 * entropiae). In FINIS notas ponit. */
interior ImagoStatus
_signa_ambulare (
                 ImagoJpeg* j,
                       i32  initium,
                       i32  modus,
    constans ImagoOptiones* optiones)
{
            i32 i = initium;
    ImagoStatus status;

    dum (VERUM)
    {
                i32  errantes = 0;
                i32  m;
                i32  longitudo;
        constans i8* onus;

        dum (i < j->mensura && j->datum[i] != 0xFF)
        {
            i++;
            errantes++;
        }
        si (errantes > 0)
        {
            j->relatio->notae            |= IMAGO_NOTA_OCTETI_ERRANTES;
            j->relatio->octeti_errantes  += errantes;
        }
        dum (i + I < j->mensura && j->datum[i + I] == 0xFF)
        {
            i++;
        }
        si (i + I >= j->mensura)
        {
            si (modus == AMBULATIO_FINIS)
            {
                j->relatio->notae |= IMAGO_NOTA_SINE_FINE;
                redde IMAGO_STATUS_BENE;
            }
            redde _recusare(j->relatio, IMAGO_STATUS_TRUNCATUM, "");
        }
        m = (i32)j->datum[i + I];
        i += II;

        si (m == SIGNUM_EOI)
        {
            si (modus != AMBULATIO_FINIS)
            {
                redde _recusare(j->relatio, IMAGO_STATUS_CAPUT_MALUM,
                    "EOI ante scansionem");
            }
            si (i < j->mensura)
            {
                j->relatio->notae |= IMAGO_NOTA_POST_FINEM;
            }
            redde IMAGO_STATUS_BENE;
        }
        si (   (m >= SIGNUM_RST_PRIMUM && m <= SIGNUM_RST_PRIMUM + VII)
            || m == 0x01)
        {
            perge;
        }
        si (m == SIGNUM_SOI)
        {
            redde _recusare(j->relatio, IMAGO_STATUS_CAPUT_MALUM,
                "SOI iteratum");
        }
        si (i + II > j->mensura)
        {
            redde _recusare(j->relatio, IMAGO_STATUS_TRUNCATUM, "");
        }
        longitudo = _legere_duo(j->datum + i);
        si (longitudo < II)
        {
            redde _recusare(j->relatio, IMAGO_STATUS_CAPUT_MALUM,
                "longitudo segmenti mala");
        }
        si (i + longitudo > j->mensura)
        {
            redde _recusare(j->relatio, IMAGO_STATUS_TRUNCATUM, "");
        }
        onus = j->datum + i + II;

        si ((m >= 0xE0 && m <= 0xEF) || m == SIGNUM_COM)
        {
            si (   j->segmenta_petita && modus != AMBULATIO_CAPUT
                && !_segmentum_addere(j, m, i + II, longitudo - II))
            {
                redde _recusare(j->relatio, IMAGO_STATUS_MEMORIA, "");
            }
            si (   m                         == 0xE0 && longitudo >= VII
                && memcmp(onus, "JFIF\0", V) == ZEPHYRUM)
            {
                j->jfif = VERUM;
            }
            si (   m                        == 0xEE && longitudo >= XIV
                && memcmp(onus, "Adobe", V) == ZEPHYRUM)
            {
                j->adobe                = VERUM;
                j->adobe_transformatio  = (i32)onus[XI];
            }
        }
        alioquin si (modus == AMBULATIO_FINIS)
        {
            /* post scansionem: scansio altera aut tabulae pixela iam
             * decodificata mutare non possunt */
            si (m == SIGNUM_SOS)
            {
                j->relatio->notae |= IMAGO_NOTA_POST_FINEM;
                redde IMAGO_STATUS_BENE;
            }
        }
        alioquin si (m == SIGNUM_DQT)
        {
            status = _dqt_legere(j, onus, longitudo - II);
            si (status != IMAGO_STATUS_BENE)
            {
                redde status;
            }
        }
        alioquin si (m == SIGNUM_DHT)
        {
            status = _dht_legere(j, onus, longitudo - II);
            si (status != IMAGO_STATUS_BENE)
            {
                redde status;
            }
        }
        alioquin si (m == SIGNUM_DRI)
        {
            si (longitudo != IV)
            {
                redde _recusare(j->relatio, IMAGO_STATUS_CAPUT_MALUM,
                    "DRI malum");
            }
            j->intervallum = _legere_duo(onus);
        }
        alioquin si (m >= 0xC0 && m <= 0xCF && m != 0xC8 && m != 0xCC)
        {
            status = _sof_legere(j, m, onus, longitudo - II, optiones);
            si (status != IMAGO_STATUS_BENE)
            {
                redde status;
            }
            si (modus == AMBULATIO_CAPUT)
            {
                si (j->dilata != IMAGO_STATUS_BENE)
                {
                    redde _recusare(j->relatio, j->dilata,
                        j->dilata_causa);
                }
                redde IMAGO_STATUS_BENE;
            }
        }
        alioquin si (m == SIGNUM_SOS)
        {
            /* recusatio dilata vincit: scansio formae non sustentatae
             * non iudicatur (CMYK SOS componentem quartum nominat) */
            si (j->dilata != IMAGO_STATUS_BENE)
            {
                j->positus = i + longitudo;
                redde IMAGO_STATUS_BENE;
            }
            status = _sos_legere(j, onus, longitudo - II);
            si (status != IMAGO_STATUS_BENE)
            {
                redde status;
            }
            j->positus = i + longitudo;
            redde IMAGO_STATUS_BENE;
        }
        alioquin si (m == SIGNUM_DNL)
        {
            _differre(j, IMAGO_STATUS_NON_SUSTENTATUM, "DNL");
        }
        i += longitudo;
    }
}


/* ==================================================
 * Caput
 * ================================================== */

interior ImagoStatus
_initium_probare (
     constans i8* datum,
             i32  mensura,
    ImagoRelatio* relatio)
{
    _relationem_initiare(relatio);
    si (datum == NIHIL || mensura < II)
    {
        redde _recusare(relatio, IMAGO_STATUS_TRUNCATUM, "");
    }
    si (datum[0] != 0xFF || datum[1] != SIGNUM_SOI)
    {
        relatio->forma = imago_forma_agnoscere(datum, mensura);
        redde _recusare(relatio, IMAGO_STATUS_FORMA_IGNOTA, "");
    }
    redde IMAGO_STATUS_BENE;
}

ImagoStatus
imago_jpeg_caput (
               constans i8* datum,
                       i32  mensura,
    constans ImagoOptiones* optiones,
              ImagoRelatio* relatio)
{
    ImagoRelatio localis;
       ImagoJpeg j;
     ImagoStatus status;

    si (relatio == NIHIL)
    {
        relatio = &localis;
    }
    status = _initium_probare(datum, mensura, relatio);
    si (status != IMAGO_STATUS_BENE)
    {
        redde status;
    }
    memset(&j, ZEPHYRUM, magnitudo(j));
    j.datum    = datum;
    j.mensura  = mensura;
    j.relatio  = relatio;
    j.dilata   = IMAGO_STATUS_BENE;
    redde _signa_ambulare(&j, II, AMBULATIO_CAPUT, optiones);
}


/* ==================================================
 * Aperire
 * ================================================== */

ImagoJpeg*
imago_jpeg_aperire (
               constans i8* datum,
                       i32  mensura,
    constans ImagoOptiones* optiones,
                   Piscina* piscina,
              ImagoRelatio* relatio)
{
      ImagoJpeg* j;
    ImagoStatus  status;
            i32  k;

    si (piscina == NIHIL)
    {
        redde NIHIL;
    }
    si (relatio == NIHIL)
    {
        relatio = (ImagoRelatio*)piscina_conari_allocare(piscina,
            magnitudo(ImagoRelatio));
        si (relatio == NIHIL)
        {
            redde NIHIL;
        }
    }
    status = _initium_probare(datum, mensura, relatio);
    si (status != IMAGO_STATUS_BENE)
    {
        redde NIHIL;
    }
    j = (ImagoJpeg*)piscina_conari_allocare(piscina,
        magnitudo(ImagoJpeg));
    si (j == NIHIL)
    {
        _recusare(relatio, IMAGO_STATUS_MEMORIA, "");
        redde NIHIL;
    }
    memset(j, ZEPHYRUM, magnitudo(*j));
    j->datum            = datum;
    j->mensura          = mensura;
    j->relatio          = relatio;
    j->piscina          = piscina;
    j->dilata           = IMAGO_STATUS_BENE;
    j->segmenta_petita  = optiones != NIHIL && optiones->segmenta;

    status = _signa_ambulare(j, II, AMBULATIO_TABULAE, optiones);
    si (status != IMAGO_STATUS_BENE)
    {
        redde NIHIL;
    }
    si (j->dilata != IMAGO_STATUS_BENE)
    {
        _recusare(relatio, j->dilata, j->dilata_causa);
        redde NIHIL;
    }
    si (j->scansio_numerus != j->componentes)
    {
        _recusare(relatio, IMAGO_STATUS_NON_SUSTENTATUM,
            "scansiones separatae (T7)");
        redde NIHIL;
    }

    /* tabulae scansionis definitae? (tabulae K.3 praefinitae non
     * supplentur: Motion JPEG solum eas omittit) */
    per (k = 0; k < j->componentes; k++)
    {
        JpegComponens* c = &j->comp[k];

        si (   !j->quant_definita[c->tabula_quant]
            || !j->dc[c->tabula_dc].definita
            || !j->ac[c->tabula_ac].definita)
        {
            _recusare(relatio, IMAGO_STATUS_CAPUT_MALUM,
                "tabula quantizationis aut Huffman absens");
            redde NIHIL;
        }
    }

    /* spatium coloris (default_decompress_parms libjpeg) */
    si (j->componentes == III)
    {
        si (j->jfif)
        {
            j->rgb = FALSUM;
        }
        alioquin si (j->adobe)
        {
            j->rgb = j->adobe_transformatio == 0;
        }
        alioquin
        {
            j->rgb = j->comp[0].identitas == 'R'
                && j->comp[1].identitas == 'G'
                && j->comp[2].identitas == 'B';
        }
    }

    /* geometria MCU et planae */
    j->mcu_latitudo = (j->latitudo + VIII * j->hmax - I)
        / (VIII * j->hmax);
    j->mcu_altitudo = (j->altitudo + VIII * j->vmax - I)
        / (VIII * j->vmax);
    per (k = 0; k < j->componentes; k++)
    {
        JpegComponens* c = &j->comp[k];

        c->quadra_versus = j->mcu_latitudo * c->h;
        c->gradus_planae = c->quadra_versus * VIII;
        c->plana = (i8*)piscina_conari_allocare(piscina,
            (memoriae_index)c->gradus_planae * (memoriae_index)(c->v
            * VIII));
        si (c->plana == NIHIL)
        {
            _recusare(relatio, IMAGO_STATUS_MEMORIA, "");
            redde NIHIL;
        }
    }
    j->fascia_versus = VIII * j->vmax;
    j->fascia = (i8*)piscina_conari_allocare(piscina,
        (memoriae_index)j->latitudo * IV
        * (memoriae_index)j->fascia_versus);
    si (j->fascia == NIHIL)
    {
        _recusare(relatio, IMAGO_STATUS_MEMORIA, "");
        redde NIHIL;
    }
    relatio->status = IMAGO_STATUS_BENE;
    redde j;
}


/* ==================================================
 * Decodificatio MCU
 * ================================================== */

/* recusare in medio scansionis: fictis consumptis truncatio est */
interior b32
_in_medio_recusare (
             ImagoJpeg* j,
           ImagoStatus  status,
    constans character* causa)
{
    si (_fictos_consumpsit(j))
    {
        _recusare(j->relatio, IMAGO_STATUS_TRUNCATUM, "");
    }
    alioquin
    {
        _recusare(j->relatio, status, causa);
    }
    j->finitum = VERUM;
    redde FALSUM;
}

interior b32
_quadrum_decodere (
        ImagoJpeg* j,
    JpegComponens* c,
              s32* coef)
{
    constans JpegHuffman* dc = &j->dc[c->tabula_dc];
    constans JpegHuffman* ac = &j->ac[c->tabula_ac];
                     s32  s;
                     i32  k;

    memset(coef, ZEPHYRUM, LXIV * magnitudo(s32));
    s = _symbolum(j, dc);
    si (s < 0)
    {
        redde _in_medio_recusare(j, IMAGO_STATUS_HUFFMAN_MALUM,
            "codex Huffman absens (DC)");
    }
    c->praedictor  += (i32)_extendere(_bitus_legere(j, (i32)s), (i32)s);
    coef[0]        = _ad_sedecim(c->praedictor);

    per (k = I; k < LXIV; k++)
    {
        i32 r;

        s = _symbolum(j, ac);
        si (s < 0)
        {
            redde _in_medio_recusare(j, IMAGO_STATUS_HUFFMAN_MALUM,
                "codex Huffman absens (AC)");
        }
        r = (i32)s >> IV;
        s &= XV;
        si (s != 0)
        {
            k += r;
            si (k > LXIII)
            {
                redde _in_medio_recusare(j, IMAGO_STATUS_HUFFMAN_MALUM,
                    "cursus ultra LXIV coefficientes");
            }
            coef[ORDO_NATURALIS[k]] = _ad_sedecim((i32)_extendere(
                _bitus_legere(j, (i32)s), (i32)s));
        }
        alioquin si (r == XV)
        {
            k += XV;
        }
        alioquin
        {
            frange;
        }
    }
    redde VERUM;
}

/* restitutio: bitus residui abiciuntur; signum RSTn proximum ordine
 * exspectatur STRICTE */
interior b32
_restituere (
    ImagoJpeg* j)
{
    i32 exspectatum;
    i32 integri;
    i32 k;

    integri = (j->bitus - j->ficti) / VIII;
    si (integri > 0)
    {
        j->relatio->notae            |= IMAGO_NOTA_OCTETI_ERRANTES;
        j->relatio->octeti_errantes  += integri;
    }
    exspectatum = SIGNUM_RST_PRIMUM + (j->restitutiones & VII);
    si (j->signum_pendens != exspectatum)
    {
        _recusare(j->relatio, j->signum_pendens == FINIS_DATORUM
            ? IMAGO_STATUS_TRUNCATUM : IMAGO_STATUS_SIGNUM_MALUM,
            "RST extra ordinem aut absens");
        j->finitum = VERUM;
        redde FALSUM;
    }
    j->alveus          = 0;
    j->bitus           = 0;
    j->ficti           = 0;
    j->signum_pendens  = 0;
    j->restitutiones++;
    per (k = 0; k < j->componentes; k++)
    {
        j->comp[k].praedictor = 0;
    }
    redde VERUM;
}

/* versum MCU decodificare in planas componentium */
interior b32
_versum_mcu_decodere (
    ImagoJpeg* j)
{
    s32 coef[LXIV];
    i32 mx;

    per (mx = 0; mx < j->mcu_latitudo; mx++)
    {
        i32 s;

        si (   j->intervallum > 0
            && j->mcu_in_intervallo == j->intervallum)
        {
            si (!_restituere(j))
            {
                redde FALSUM;
            }
            j->mcu_in_intervallo = 0;
        }
        per (s = 0; s < j->scansio_numerus; s++)
        {
            JpegComponens* c = &j->comp[j->scansio_ordo[s]];
                      i32  ordo_quadri;
                      i32  columna_quadri;

            per (ordo_quadri = 0; ordo_quadri < c->v; ordo_quadri++)
            {
                per (columna_quadri = 0; columna_quadri
                    < c->h; columna_quadri++)
                {
                    si (!_quadrum_decodere(j, c, coef))
                    {
                        redde FALSUM;
                    }
                    _idct_integra(coef, j->quant[c->tabula_quant],
                        c->plana + ordo_quadri * VIII * c->gradus_planae
                        + (mx * c->h + columna_quadri) * VIII,
                        c->gradus_planae);
                }
            }
        }
        si (_fictos_consumpsit(j))
        {
            _recusare(j->relatio, IMAGO_STATUS_TRUNCATUM, "");
            j->finitum = VERUM;
            redde FALSUM;
        }
        j->mcu_in_intervallo++;
    }
    redde VERUM;
}

/* post MCU ultimum: signa usque ad EOI (notae) */
interior b32
_finem_legere (
    ImagoJpeg* j)
{
    i32 positus;
    i32 integri;

    integri = (j->bitus - j->ficti) / VIII;
    si (integri > 0)
    {
        j->relatio->notae            |= IMAGO_NOTA_OCTETI_ERRANTES;
        j->relatio->octeti_errantes  += integri;
    }
    si (j->signum_pendens == FINIS_DATORUM)
    {
        j->relatio->notae |= IMAGO_NOTA_SINE_FINE;
        redde VERUM;
    }
    positus = j->signum_pendens != 0 ? j->positus_signi : j->positus;
    redde _signa_ambulare(j, positus, AMBULATIO_FINIS, NIHIL)
        == IMAGO_STATUS_BENE;
}


/* ==================================================
 * Fasciae et decodere
 * ================================================== */

b32
imago_jpeg_fascia (
      ImagoJpeg* j,
    ImagoFascia* fascia)
{
    i32 lineae;
    i32 y;
    i32 x;
    i32 linea_prima;

    si (   j == NIHIL || j->finitum || j->mcu_versus_proximus
        >= j->mcu_altitudo)
    {
        redde FALSUM;
    }
    si (!_versum_mcu_decodere(j))
    {
        redde FALSUM;
    }
    linea_prima  = j->mcu_versus_proximus * j->fascia_versus;
    lineae       = j->altitudo - linea_prima;
    si (lineae > j->fascia_versus)
    {
        lineae = j->fascia_versus;
    }

    /* conversio coloris (T6: factores 1x1) */
    per (y = 0; y < lineae; y++)
    {
        i8* ex = j->fascia + y * j->latitudo * IV;

        si (j->componentes == I)
        {
            constans i8* g = j->comp[0].plana
                + y * j->comp[0].gradus_planae;

            per (x = 0; x < j->latitudo; x++)
            {
                ex[x * IV] = ex[x * IV + I] = ex[x * IV + II] = g[x];
                ex[x * IV + III] = (i8)CCLV;
            }
        }
        alioquin
        {
            constans i8* c0 = j->comp[0].plana
                + y * j->comp[0].gradus_planae;
            constans i8* c1 = j->comp[1].plana
                + y * j->comp[1].gradus_planae;
            constans i8* c2 = j->comp[2].plana
                + y * j->comp[2].gradus_planae;

            per (x = 0; x < j->latitudo; x++)
            {
                si (j->rgb)
                {
                    ex[x * IV]       = c0[x];
                    ex[x * IV + I]   = c1[x];
                    ex[x * IV + II]  = c2[x];
                }
                alioquin
                {
                    s32 lux  = (s32)c0[x];
                    s32 cb   = (s32)c1[x] - CXXVIII;
                    s32 cr   = (s32)c2[x] - CXXVIII;

                    ex[x * IV] = _coercere(lux
                        + ((CR_R * cr + DIMIDIUM_XVI) >> XVI));
                    ex[x * IV + I] = _coercere(lux
                        + ((-CB_G * cb - CR_G * cr + DIMIDIUM_XVI)
                        >> XVI));
                    ex[x * IV + II] = _coercere(lux
                        + ((CB_B * cb + DIMIDIUM_XVI) >> XVI));
                }
                ex[x * IV + III] = (i8)CCLV;
            }
        }
    }

    fascia->pixela       = j->fascia;
    fascia->linea_prima  = linea_prima;
    fascia->lineae       = lineae;
    fascia->latitudo     = j->latitudo;
    j->mcu_versus_proximus++;

    si (j->mcu_versus_proximus >= j->mcu_altitudo)
    {
        j->finitum = VERUM;
        si (!_finem_legere(j))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

ImagoStatus
imago_jpeg_decodere (
               constans i8* datum,
                       i32  mensura,
    constans ImagoOptiones* optiones,
                   Piscina* piscina,
                     Imago* imago,
              ImagoRelatio* relatio)
{
     ImagoRelatio  localis;
        ImagoJpeg* j;
      ImagoFascia  fascia;
               i8* pixela;
              i32  versus_octeti;
              i32  versus_facti = 0;

    si (relatio == NIHIL)
    {
        relatio = &localis;
    }
    si (imago != NIHIL)
    {
        memset(imago, ZEPHYRUM, magnitudo(*imago));
    }
    j = imago_jpeg_aperire(datum, mensura, optiones, piscina, relatio);
    si (j == NIHIL)
    {
        si (piscina == NIHIL)
        {
            _relationem_initiare(relatio);
            redde _recusare(relatio, IMAGO_STATUS_MEMORIA, "");
        }
        redde relatio->status;
    }
    si (imago == NIHIL)
    {
        redde relatio->status;
    }
    versus_octeti = j->latitudo * IV;
    pixela = (i8*)piscina_conari_allocare(piscina,
        (memoriae_index)versus_octeti * (memoriae_index)j->altitudo);
    si (pixela == NIHIL)
    {
        redde _recusare(relatio, IMAGO_STATUS_MEMORIA, "");
    }
    dum (imago_jpeg_fascia(j, &fascia))
    {
        memcpy(pixela + (memoriae_index)fascia.linea_prima
            * (memoriae_index)versus_octeti, fascia.pixela,
            (size_t)fascia.lineae * (size_t)versus_octeti);
        versus_facti += fascia.lineae;
    }
    si (relatio->status != IMAGO_STATUS_BENE)
    {
        redde relatio->status;
    }
    si (versus_facti != j->altitudo)
    {
        redde _recusare(relatio, IMAGO_STATUS_TRUNCATUM, "");
    }
    imago->pixela    = pixela;
    imago->latitudo  = j->latitudo;
    imago->altitudo  = j->altitudo;
    redde IMAGO_STATUS_BENE;
}
