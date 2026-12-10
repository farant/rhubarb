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
 * T6-T8: componentes I aut III; factores I..IV, rationes
 * subsampulationis (hmax/h, vmax/v) I aut II; scansio una intertexta
 * (fluens), scansiones separatae (plana tota), progressivus (acervus
 * coefficientium, fasciae per IDCT ex eo). T9: scala 1/2, 1/4, 1/8.
 *
 * PROGRESSIVUS (jdphuff.c lectum): DC primum/refinitio, AC primum
 * (cursus EOB) et refinitio (bitus correctionis 'nisi iam positus',
 * ZRL, cursus EOB). Historia cuiusque coefficientis: Ah inconstans
 * accipitur cum IMAGO_NOTA_PROGRESSIO_INCONSTANS ut libjpeg (quae
 * solum monet); AC ante DC recusatur (limes datorum ante allocationem,
 * recensio I2); cursus EOB trans restitutionem = HUFFMAN_MALUM.
 * Tabula quantizationis in scansione prima componentis ligatur
 * (latch_quant_tables). Tabulae Annex K solum sequentialibus,
 * ut libjpeg. Refinitio DC (lectio unius biti) ad signum non prospicit:
 * restitutio usque ad signum legit.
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
    /* tabula in scansione prima componentis ligata (libjpeg
     * latch_quant_tables): DQT inter scansiones progressivas
     * componentes iam coeptos non mutat (recensio I1) */
    b32 quant_ligata;
    i32 quant[LXIV];
    i32 tabula_dc;
    i32 tabula_ac;
    /* arithmetica insignata: involutio definita */
    i32 praedictor;
    i32 quadra_versus;     /* quadra per versum (MCU impleta) */
    i32 latitudo_vera;     /* ceil(latitudo * h / hmax) */
    i32 altitudo_vera;     /* ceil(altitudo * v / vmax) */
    i32 ratio_h;           /* hmax / h: I aut II */
    i32 ratio_v;           /* vmax / v: I aut II */
    /* plena: planum totum; fluens: versus MCU currens */
     i8* plana;
    /* fluens: versus MCU sequens (upsampling versum infra poscit) */
     i8* plana_proxima;
    /* fluens: versus ultimus versus MCU prioris */
     i8* supra;
    /* versus post upsampling (latitudo specimina) */
     i8* versus_ampliatus;
    /* quo quadra scansionis currentis scribuntur */
     i8* scopus;
    i32  gradus_planae;
    b32  decodificatus;
    /* progressivus: coefficientes ordine naturali, LXIV per quadrum,
     * quadra_versus x quadra_altitudo (MCU impleta) */
    s16* coefficientes;
    i32  quadra_altitudo;
    /* scala (T9): latus IDCT reductae per axem (VIII, IV, II, I); in
     * acervo servantur solum latus_v x latus_h coefficientes primi */
    i32 latus_h;
    i32 latus_v;
    i32 servati;
    /* coefficientes non servati: bitus 'non nullus' per quadrum
     * (refinitio AC eum poscit ad bitus correctionis legendos); NIHIL
     * si omnes servantur */
    i64* larva;
    /* magnitudo componentis plena (numerus quadrorum ex ea) */
    i32 latitudo_plena;
    i32 altitudo_plena;
    /* Al ultimus cuiusque coefficientis; -1 = numquam missus */
    s32 historia[LXIV];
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
              i64 alveus;
              i32 bitus;
              i32 ficti;
              i32 signum_pendens;
              i32 positus_signi;

    /* fascia */
               i8* fascia;
              i32  fascia_versus;
              i32  fascia_proxima;
              b32  finitum;
              b32  plena;         /* scansiones plures: plana tota */
              b32  progressivus;
              i32  scala;
              i32  latitudo_emissa;
              i32  altitudo_emissa;
              i32  ss;
              i32  se;
              i32  ah;
              i32  al;
              i32  cursus_eob;
              b32  finis_visus;   /* EOI aut finis datorum */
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

/* data desinunt: recusatio dilata vincit (eadem quae ad SOS
 * redderetur) - caput 65535 x 65535 sine datis NIMIS_MAGNA est, non
 * TRUNCATUM, etiam cum indice segmentorum petito */
interior ImagoStatus
_truncatum (
    ImagoJpeg* j)
{
    si (j->dilata != IMAGO_STATUS_BENE)
    {
        redde _recusare(j->relatio, j->dilata, j->dilata_causa);
    }
    redde _recusare(j->relatio, IMAGO_STATUS_TRUNCATUM, "");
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

        /* codices nimii ANTE impletionem: codex ex unitatibus solis non
         * licet (ut libjpeg). Olim post impletionem probabatur - DHT
         * {3} tabulam rapidam ultra finem scribebat (recensio C1) */
        si (codex + n >= ((i32)I << l))
        {
            redde FALSUM;
        }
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

                    per (r = 0; r < ((i32)I << (PROSPECTUS - l)); r++)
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
        codex  <<= I;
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

/* alveum implere ut n bitos saltem habeat (n <= XXIV). Avide usque
 * ad LVII-LXIV bitos: octetus sine FF et sine signo pendente via
 * rapida legitur, ceteri per _octetum_capere (T10: refectio octetim
 * per viam plenam XXXV centesimas temporis tenebat). Lector signum
 * numquam transit, ergo bitus in alveo semper scansionis currentis
 * sunt (integri ad finem et ad RST iidem numerantur). */
interior vacuum
_implere (
    ImagoJpeg* j,
          i32  n)
{
             i64  alveus;
             i32  bitus;
             i32  positus;
     constans i8* datum;

    si (j->bitus >= n)
    {
        redde;
    }
    /* in variabilibus localibus: datum (i8*) omnia aliasare potest,
     * ergo
     * campi j post omnem octetum aliter relegerentur */
    alveus   = j->alveus;
    bitus    = j->bitus;
    positus  = j->positus;
    datum    = j->datum;
    dum (bitus <= LVI)
    {
        si (   j->signum_pendens == 0 && positus < j->mensura
            && datum[positus]    != 0xFF)
        {
            alveus = (alveus << VIII) | (i64)datum[positus];
            positus++;
        }
        alioquin
        {
            j->positus  = positus;
            alveus      = (alveus << VIII) | (i64)_octetum_capere(j);
            positus     = j->positus;
        }
        bitus += VIII;
    }
    j->alveus   = alveus;
    j->bitus    = bitus;
    j->positus  = positus;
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
    v         = (i32)((j->alveus >> (j->bitus - n))
        & (i64)((I << n) - I));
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
    aspectus  = (i32)((j->alveus >> (j->bitus - PROSPECTUS)) & 0x1FF);
    e         = (i32)(s32)tabula->rapida[aspectus];
    si (e != 0)
    {
        j->bitus -= e >> VIII;
        redde (s32)(e & 0xFF);
    }
    per (l = PROSPECTUS + I; l <= XVI; l++)
    {
        codex = (i32)((j->alveus >> (j->bitus - l))
            & (i64)((I << l) - I));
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
    si (v < ((i32)I << (s - I)))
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
            /* LEFT_SHIFT libjpeg: translatio insignata, XXXII bitis
             * involuta (olim multiplicatio s32: mores indefiniti cum
             * DQT XVI bitorum - recensio M4); productum in s32 capit
             * (|coef| <= 32768, q <= 65535) */
            s32 dc = (s32)((i32)(in[0] * (s32)q[0])
                << IDCT_BITUS_PRIMI);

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
 * IDCT reducta (T9, spec D4) - NOSTRA, non jidctred libjpeg
 * ==================================================
 *
 * DERIVATIO: arca s x s speciminum basis cosinus VIII punctorum
 * cos((2x+1) u pi/16) in medio arcae cadit in cosinum n punctorum
 * cos((2i+1) u pi/(2n)) (n = 8/s), sed PONDERE: media duorum = factor
 * cos(u pi/16), media quattuor = (cos(u pi/16) + cos(3u pi/16)) / 2,
 * media octo = 0 pro u >= 1. Ergo emissio = IDCT n punctorum primorum n
 * coefficientium, quoque pondere suo multiplicato, cum normalizatione
 * JPEG C(u)/2: EXACTE media arcae partis frequentiarum humilium. Error
 * contra arcam veram solum ex frequentiis altis omissis (D4). Quodque
 * latus emissiones 2*sqrt(2) maiores dat, ut islow: reductio finalis
 * +III bitorum eadem; latera misceri possunt (8 x 4 pro 4:2:2 ad 1/2).
 * Solum coefficientes superiores sinistri leguntur.
 *
 * Nuclei unius axis, ad CONST_BITS XIII ut islow:
 *   VIII: islow ipsum.
 *   IV (pondera cos(u pi/16)): T0,1 = F0 << 13 +- 7568 F2;
 *         O0 = 10498 F1 + 3686 F3; O1 = 4348 F1 - 8900 F3; emissio
 *         T0+O0, T1+O1, T1-O1, T0-O0 (constantiae = FIX(sqrt2 w(u)
 *         cos(k pi/8))).
 *   II (pondus w(1) = 0.906127): F0 << 13 +- 7423 F1.
 *   I:    F0 << 13 -> in 2D (DC q + 4) >> 3 + 128 (= jpeg_idct_1x1).
 */

#define IV_W2       7568
#define IV_O0_F1    10498
#define IV_O0_F3    3686
#define IV_O1_F1    4348
#define IV_O1_F3    8900
#define II_W1       7423

/* nucleus unius axis n punctorum: in[k * gradus_in] (k < n) -> ex[0..n)
 * scalata 2^13 */
interior vacuum
_nucleus_reductus (
    constans s64* in,
             i32  gradus_in,
             i32  n,
             s64* ex)
{
    s64 t0, t1, t2, t3, t10, t11, t12, t13;
    s64 z1, z2, z3, z4, z5;

    si (n == I)
    {
        ex[0] = in[0] * ((s64)I << IDCT_CONST);
        redde;
    }
    si (n == II)
    {
        ex[0] = in[0] * ((s64)I << IDCT_CONST) + in[gradus_in] * II_W1;
        ex[1] = in[0] * ((s64)I << IDCT_CONST) - in[gradus_in] * II_W1;
        redde;
    }
    si (n == IV)
    {
        t0 = in[0] * ((s64)I << IDCT_CONST)
            + in[II * gradus_in] * IV_W2;
        t1 = in[0] * ((s64)I << IDCT_CONST)
            - in[II * gradus_in] * IV_W2;
        t2 = in[gradus_in] * IV_O0_F1 + in[III * gradus_in] * IV_O0_F3;
        t3 = in[gradus_in] * IV_O1_F1 - in[III * gradus_in] * IV_O1_F3;
        ex[0] = t0 + t2;
        ex[3] = t0 - t2;
        ex[1] = t1 + t3;
        ex[2] = t1 - t3;
        redde;
    }
    /* VIII: islow (jidctint.c), pars par et impar */
    z2     = in[II * gradus_in];
    z3     = in[VI * gradus_in];
    z1     = (z2 + z3) * F_0_541196100;
    t2     = z1 + z3 * (-F_1_847759065);
    t3     = z1 + z2 * F_0_765366865;
    t0     = (in[0] + in[IV * gradus_in]) * ((s64)I << IDCT_CONST);
    t1     = (in[0] - in[IV * gradus_in]) * ((s64)I << IDCT_CONST);
    t10    = t0 + t3;
    t13    = t0 - t3;
    t11    = t1 + t2;
    t12    = t1 - t2;
    t0     = in[VII * gradus_in];
    t1     = in[V * gradus_in];
    t2     = in[III * gradus_in];
    t3     = in[gradus_in];
    z1     = t0 + t3;
    z2     = t1 + t2;
    z3     = t0 + t2;
    z4     = t1 + t3;
    z5     = (z3 + z4) * F_1_175875602;
    t0     = t0 * F_0_298631336;
    t1     = t1 * F_2_053119869;
    t2     = t2 * F_3_072711026;
    t3     = t3 * F_1_501321110;
    z1     = z1 * (-F_0_899976223);
    z2     = z2 * (-F_2_562915447);
    z3     = z3 * (-F_1_961570560);
    z4     = z4 * (-F_0_390180644);
    z3     += z5;
    z4     += z5;
    t0     += z1 + z3;
    t1     += z2 + z4;
    t2     += z2 + z3;
    t3     += z1 + z4;
    ex[0]  = t10 + t3;
    ex[7]  = t10 - t3;
    ex[1]  = t11 + t2;
    ex[6]  = t11 - t2;
    ex[2]  = t12 + t1;
    ex[5]  = t12 - t1;
    ex[3]  = t13 + t0;
    ex[4]  = t13 - t0;
}

/* IDCT latus_h x latus_v ex coefficientibus superioribus sinistris;
 * VIII x VIII = _idct_integra (octetim islow) */
interior vacuum
_idct_reducta (
    constans s32* coef,
    constans i32* quant,
             i8* ex,
             i32  gradus,
             i32  latus_h,
             i32  latus_v)
{
    s64 columna[VIII];
    s64 temp[VIII];
    s32 spatium[LXIV];
    i32 c;
    i32 r;
    i32 k;

    si (latus_h == VIII && latus_v == VIII)
    {
        _idct_integra(coef, quant, ex, gradus);
        redde;
    }
    si (latus_h == I && latus_v == I)
    {
        /* solus coefficiens primus: (DC q + 4) >> 3, +128 (ut 1x1) */
        ex[0] = _limitare_idct(REDUCERE((s64)(coef[0] * (s32)quant[0]),
            III));
        redde;
    }
    /* nucleus solum n puncta legit; reliqua nulla ne indefinita sint */
    memset(columna, ZEPHYRUM, magnitudo(columna));
    /* transitus I: columnae c < latus_h, latus_v puncta */
    per (c = 0; c < latus_h; c++)
    {
        per (k = 0; k < latus_v; k++)
        {
            columna[k] = (s64)(coef[k * VIII + c]
                * (s32)quant[k * VIII + c]);
        }
        _nucleus_reductus(columna, I, latus_v, temp);
        per (r = 0; r < latus_v; r++)
        {
            spatium[r * VIII + c] = (s32)REDUCERE(temp[r],
                IDCT_CONST - IDCT_BITUS_PRIMI);
        }
    }
    /* transitus II: versus r < latus_v, latus_h puncta */
    per (r = 0; r < latus_v; r++)
    {
        per (k = 0; k < latus_h; k++)
        {
            columna[k] = (s64)spatium[r * VIII + k];
        }
        _nucleus_reductus(columna, I, latus_h, temp);
        per (k = 0; k < latus_h; k++)
        {
            ex[r * gradus + k] = _limitare_idct(REDUCERE(temp[k],
                IDCT_CONST + IDCT_BITUS_PRIMI + III));
        }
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
    /* rationes subsampulationis (hmax/h, vmax/v) I aut II in utroque
     * axe (4:4:4, 4:2:2, 4:2:0, 4:4:0); factores ipsi I..IV
     * (4x1,2x1,2x1; 3x1 ter - fixa margines_f*, octetim ut djpeg);
     * aliae nominatim recusantur */
    per (k = 0; k < III && k < j->componentes; k++)
    {
        si (   j->hmax % j->comp[k].h != 0
            || j->vmax % j->comp[k].v != 0
            || j->hmax / j->comp[k].h > II
            || j->vmax / j->comp[k].v > II)
        {
            _differre(j, IMAGO_STATUS_NON_SUSTENTATUM,
                "factores subsampulationis ultra II");
        }
    }

    /* scala 1/1, 1/2, 1/4, 1/8 (D4): emissio ceil(w/s) x ceil(h/s), ut
     * jdiv_round_up libjpeg; limites in magnitudine plena */
    j->scala = optiones != NIHIL
        && optiones->scala > I ? optiones->scala
        : I;
    si (   j->scala != I && j->scala != II && j->scala != IV
        && j->scala != VIII)
    {
        _differre(j, IMAGO_STATUS_NON_SUSTENTATUM, "scala illicita");
        j->scala = I;
    }
    j->latitudo_emissa    = (j->latitudo + j->scala - I) / j->scala;
    j->altitudo_emissa    = (j->altitudo + j->scala - I) / j->scala;
    j->relatio->latitudo  = j->latitudo_emissa;
    j->relatio->altitudo  = j->altitudo_emissa;
    pixela                = (i64)j->latitudo * (i64)j->altitudo;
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
    /* scansio_ordo III sedes habet; componentes plures quam SOF aut
     * iterati recusantur (recensio C2: IV in III ultra ordinem legebat,
     * componens iteratus planum non scriptum emittebat) */
    si (ns > j->componentes)
    {
        redde _recusare(j->relatio, IMAGO_STATUS_CAPUT_MALUM,
            "SOS componentes plures quam SOF");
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
        per (m = 0; m < k; m++)
        {
            si (j->scansio_ordo[m] == (i32)index)
            {
                redde _recusare(j->relatio, IMAGO_STATUS_CAPUT_MALUM,
                    "componens iteratus in SOS");
            }
        }
        j->scansio_ordo[k]             = (i32)index;
        j->comp[(i32)index].tabula_dc  = td;
        j->comp[(i32)index].tabula_ac  = ta;
    }
    j->scansio_numerus  = ns;
    j->ss               = (i32)p[I + ns * II];
    j->se               = (i32)p[II + ns * II];
    j->ah               = (i32)p[III + ns * II] >> IV;
    j->al               = (i32)p[III + ns * II] & XV;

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
#define AMBULATIO_INTER    IV  /* inter scansiones: ad SOS aut EOI */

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
            si (modus == AMBULATIO_FINIS || modus == AMBULATIO_INTER)
            {
                j->relatio->notae  |= IMAGO_NOTA_SINE_FINE;
                j->finis_visus     = VERUM;
                redde IMAGO_STATUS_BENE;
            }
            redde _truncatum(j);
        }
        m = (i32)j->datum[i + I];
        i += II;

        si (m == SIGNUM_EOI)
        {
            si (modus != AMBULATIO_FINIS && modus != AMBULATIO_INTER)
            {
                redde _recusare(j->relatio, IMAGO_STATUS_CAPUT_MALUM,
                    "EOI ante scansionem");
            }
            si (i < j->mensura)
            {
                j->relatio->notae |= IMAGO_NOTA_POST_FINEM;
            }
            j->finis_visus = VERUM;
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
        /* post scansionem segmentum abscisum = finis sine EOI (D9:
         * scansio integra sine EOI accipitur); recensio M2 */
        si (   i + II > j->mensura
            && (modus == AMBULATIO_FINIS || modus == AMBULATIO_INTER))
        {
            j->relatio->notae  |= IMAGO_NOTA_SINE_FINE;
            j->finis_visus     = VERUM;
            redde IMAGO_STATUS_BENE;
        }
        si (i + II > j->mensura)
        {
            redde _truncatum(j);
        }
        longitudo = _legere_duo(j->datum + i);
        si (longitudo < II)
        {
            redde _recusare(j->relatio, IMAGO_STATUS_CAPUT_MALUM,
                "longitudo segmenti mala");
        }
        si (   i + longitudo > j->mensura
            && (modus == AMBULATIO_FINIS || modus == AMBULATIO_INTER))
        {
            j->relatio->notae  |= IMAGO_NOTA_SINE_FINE;
            j->finis_visus     = VERUM;
            redde IMAGO_STATUS_BENE;
        }
        si (i + longitudo > j->mensura)
        {
            redde _truncatum(j);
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
 * Tabulae Huffman praefinitae (norma JPEG, Annex K)
 * ================================================== */

/* Motion JPEG DHT omittit: tabulae Annex K in sedes 0 et I, ut libjpeg
 * (std_huff_tables). Ex norma; cjpeg sine -optimize easdem scribit. */
hic_manens constans i8 K_DC_LUCIS_BITS[XVI] = {
    0, 1, 5, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0 };
hic_manens constans i8 K_DC_CHROMA_BITS[XVI] = {
    0, 3, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0 };
hic_manens constans i8 K_DC_VALORES[XII] = {
    0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11 };
hic_manens constans i8 K_AC_LUCIS_BITS[XVI] = {
    0, 2, 1, 3, 3, 2, 4, 3, 5, 5, 4, 4, 0, 0, 1, 0x7D };
hic_manens constans i8 K_AC_LUCIS_VALORES[CLXII] = {
    0x01, 0x02, 0x03, 0x00, 0x04, 0x11, 0x05, 0x12, 0x21, 0x31, 0x41,
    0x06, 0x13, 0x51, 0x61, 0x07, 0x22, 0x71, 0x14, 0x32, 0x81, 0x91,
    0xA1, 0x08, 0x23, 0x42, 0xB1, 0xC1, 0x15, 0x52, 0xD1, 0xF0, 0x24,
    0x33, 0x62, 0x72, 0x82, 0x09, 0x0A, 0x16, 0x17, 0x18, 0x19, 0x1A,
    0x25, 0x26, 0x27, 0x28, 0x29, 0x2A, 0x34, 0x35, 0x36, 0x37, 0x38,
    0x39, 0x3A, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49, 0x4A, 0x53,
    0x54, 0x55, 0x56, 0x57, 0x58, 0x59, 0x5A, 0x63, 0x64, 0x65, 0x66,
    0x67, 0x68, 0x69, 0x6A, 0x73, 0x74, 0x75, 0x76, 0x77, 0x78, 0x79,
    0x7A, 0x83, 0x84, 0x85, 0x86, 0x87, 0x88, 0x89, 0x8A, 0x92, 0x93,
    0x94, 0x95, 0x96, 0x97, 0x98, 0x99, 0x9A, 0xA2, 0xA3, 0xA4, 0xA5,
    0xA6, 0xA7, 0xA8, 0xA9, 0xAA, 0xB2, 0xB3, 0xB4, 0xB5, 0xB6, 0xB7,
    0xB8, 0xB9, 0xBA, 0xC2, 0xC3, 0xC4, 0xC5, 0xC6, 0xC7, 0xC8, 0xC9,
    0xCA, 0xD2, 0xD3, 0xD4, 0xD5, 0xD6, 0xD7, 0xD8, 0xD9, 0xDA, 0xE1,
    0xE2, 0xE3, 0xE4, 0xE5, 0xE6, 0xE7, 0xE8, 0xE9, 0xEA, 0xF1, 0xF2,
    0xF3, 0xF4, 0xF5, 0xF6, 0xF7, 0xF8, 0xF9, 0xFA };
hic_manens constans i8 K_AC_CHROMA_BITS[XVI] = {
    0, 2, 1, 2, 4, 4, 3, 4, 7, 5, 4, 4, 0, 1, 2, 0x77 };
hic_manens constans i8 K_AC_CHROMA_VALORES[CLXII] = {
    0x00, 0x01, 0x02, 0x03, 0x11, 0x04, 0x05, 0x21, 0x31, 0x06, 0x12,
    0x41, 0x51, 0x07, 0x61, 0x71, 0x13, 0x22, 0x32, 0x81, 0x08, 0x14,
    0x42, 0x91, 0xA1, 0xB1, 0xC1, 0x09, 0x23, 0x33, 0x52, 0xF0, 0x15,
    0x62, 0x72, 0xD1, 0x0A, 0x16, 0x24, 0x34, 0xE1, 0x25, 0xF1, 0x17,
    0x18, 0x19, 0x1A, 0x26, 0x27, 0x28, 0x29, 0x2A, 0x35, 0x36, 0x37,
    0x38, 0x39, 0x3A, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49, 0x4A,
    0x53, 0x54, 0x55, 0x56, 0x57, 0x58, 0x59, 0x5A, 0x63, 0x64, 0x65,
    0x66, 0x67, 0x68, 0x69, 0x6A, 0x73, 0x74, 0x75, 0x76, 0x77, 0x78,
    0x79, 0x7A, 0x82, 0x83, 0x84, 0x85, 0x86, 0x87, 0x88, 0x89, 0x8A,
    0x92, 0x93, 0x94, 0x95, 0x96, 0x97, 0x98, 0x99, 0x9A, 0xA2, 0xA3,
    0xA4, 0xA5, 0xA6, 0xA7, 0xA8, 0xA9, 0xAA, 0xB2, 0xB3, 0xB4, 0xB5,
    0xB6, 0xB7, 0xB8, 0xB9, 0xBA, 0xC2, 0xC3, 0xC4, 0xC5, 0xC6, 0xC7,
    0xC8, 0xC9, 0xCA, 0xD2, 0xD3, 0xD4, 0xD5, 0xD6, 0xD7, 0xD8, 0xD9,
    0xDA, 0xE2, 0xE3, 0xE4, 0xE5, 0xE6, 0xE7, 0xE8, 0xE9, 0xEA, 0xF2,
    0xF3, 0xF4, 0xF5, 0xF6, 0xF7, 0xF8, 0xF9, 0xFA };

/* tabulam Annex K in sedem (0 aut I) construere */
interior vacuum
_tabulam_praefinitam (
     JpegHuffman* tabula,
             b32  continuus,
             i32  sedes)
{
    constans i8* bits;
    constans i8* valores;
            i32  k;

    si (continuus)
    {
        bits     = sedes == 0 ? K_DC_LUCIS_BITS : K_DC_CHROMA_BITS;
        valores  = K_DC_VALORES;
    }
    alioquin
    {
        bits = sedes == 0 ? K_AC_LUCIS_BITS : K_AC_CHROMA_BITS;
        valores = sedes
            == 0 ? K_AC_LUCIS_VALORES : K_AC_CHROMA_VALORES;
    }
    tabula->numerus = 0;
    per (k = 0; k < XVI; k++)
    {
        tabula->numerus += (i32)bits[k];
    }
    memcpy(tabula->valores, valores, (size_t)tabula->numerus);
    (vacuum)_huffman_construere(tabula, bits, continuus);
}


/* ==================================================
 * Scansio: initium, quadra, versus
 * ================================================== */

/* tabulas scansionis probare (Annex K pro sedibus 0/I vacuis), lectorem
 * et praedictores renovare */
/* parametra scansionis progressivae (jdphuff start_pass: 'bad' ->
 * ERREXIT); sine historia, ergo etiam ante allocationem */
interior ImagoStatus
_parametra_progressiva_probare (
    ImagoJpeg* j)
{
    b32 continuus = j->ss == 0;

    si (   (continuus && j->se != 0)
        || (!continuus && (j->ss > j->se || j->se > LXIII
            || j->scansio_numerus != I))
        || (j->ah != 0 && j->al != j->ah - I) || j->al > XIII)
    {
        redde _recusare(j->relatio, IMAGO_STATUS_CAPUT_MALUM,
            "scansio progressiva illicita (Ss/Se/Ah/Al)");
    }
    redde IMAGO_STATUS_BENE;
}

/* progressio: parametra, deinde historia cuiusque coefficientis. Ah
 * non Al prior: libjpeg monet (JWRN_BOGUS_PROGRESSION) et decodificat
 * - nos idem cum nota (decisio Frani, recensio). AC ante DC recusatur:
 * limes datorum ante allocationem (_data_sufficiunt) scansionem DC
 * primam supponit (ruling recensionis I2). */
interior ImagoStatus
_progressionem_probare (
    ImagoJpeg* j)
{
    b32 continuus = j->ss == 0;
    i32 s;
    i32 k;

    si (_parametra_progressiva_probare(j) != IMAGO_STATUS_BENE)
    {
        redde j->relatio->status;
    }
    per (s = 0; s < j->scansio_numerus; s++)
    {
        JpegComponens* c = &j->comp[j->scansio_ordo[s]];

        si (!continuus && c->historia[0] < 0)
        {
            redde _recusare(j->relatio, IMAGO_STATUS_CAPUT_MALUM,
                "scansio AC ante DC");
        }
        per (k = j->ss; k <= j->se; k++)
        {
            s32 exspectatum = c->historia[k] < 0 ? 0 : c->historia[k];

            si ((s32)j->ah != exspectatum)
            {
                j->relatio->notae |= IMAGO_NOTA_PROGRESSIO_INCONSTANS;
            }
            c->historia[k] = (s32)j->al;
        }
    }
    redde IMAGO_STATUS_BENE;
}

interior ImagoStatus
_scansionem_incipere (
    ImagoJpeg* j)
{
    i32 s;
    b32 eget_dc = VERUM;
    b32 eget_ac = VERUM;

    si (j->progressivus)
    {
        ImagoStatus status = _progressionem_probare(j);

        si (status != IMAGO_STATUS_BENE)
        {
            redde status;
        }
        /* DC primum tabulam DC, AC tabulam AC, refinitio DC nullam */
        eget_dc = j->ss == 0 && j->ah == 0;
        eget_ac = j->ss != 0;
    }
    per (s = 0; s < j->scansio_numerus; s++)
    {
        JpegComponens* c = &j->comp[j->scansio_ordo[s]];

        si (!c->quant_ligata)
        {
            si (!j->quant_definita[c->tabula_quant])
            {
                redde _recusare(j->relatio, IMAGO_STATUS_CAPUT_MALUM,
                    "tabula quantizationis absens");
            }
            memcpy(c->quant, j->quant[c->tabula_quant],
                magnitudo(c->quant));
            c->quant_ligata = VERUM;
        }
        si (j->progressivus)
        {
            si (   (eget_dc && !j->dc[c->tabula_dc].definita)
                || (eget_ac && !j->ac[c->tabula_ac].definita))
            {
                /* libjpeg tabulas Annex K progressivis non supplet */
                redde _recusare(j->relatio, IMAGO_STATUS_CAPUT_MALUM,
                    "tabula Huffman absens");
            }
        }
        alioquin si (!j->dc[c->tabula_dc].definita)
        {
            si (c->tabula_dc > I)
            {
                redde _recusare(j->relatio, IMAGO_STATUS_CAPUT_MALUM,
                    "tabula Huffman absens");
            }
            _tabulam_praefinitam(&j->dc[c->tabula_dc], VERUM,
                c->tabula_dc);
            j->relatio->notae |= IMAGO_NOTA_TABULAE_PRAEFINITAE;
        }
        si (!j->progressivus && !j->ac[c->tabula_ac].definita)
        {
            si (c->tabula_ac > I)
            {
                redde _recusare(j->relatio, IMAGO_STATUS_CAPUT_MALUM,
                    "tabula Huffman absens");
            }
            _tabulam_praefinitam(&j->ac[c->tabula_ac], FALSUM,
                c->tabula_ac);
            j->relatio->notae |= IMAGO_NOTA_TABULAE_PRAEFINITAE;
        }
        si (j->plena)
        {
            si (c->decodificatus)
            {
                redde _recusare(j->relatio, IMAGO_STATUS_CAPUT_MALUM,
                    "componens in scansionibus duabus");
            }
            c->decodificatus = VERUM;
        }
        c->praedictor = 0;
    }
    j->alveus             = 0;
    j->bitus              = 0;
    j->ficti              = 0;
    j->signum_pendens     = 0;
    j->restitutiones      = 0;
    j->mcu_in_intervallo  = 0;
    j->cursus_eob         = 0;
    redde IMAGO_STATUS_BENE;
}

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
    i32 s;

    /* progressivus: cursus EOB intra intervallum finiri debet; plura
     * quadra promissa quam intervallum habet = codex mendax */
    si (j->cursus_eob > 0)
    {
        _recusare(j->relatio, IMAGO_STATUS_HUFFMAN_MALUM,
            "cursus EOB trans restitutionem");
        j->finitum = VERUM;
        redde FALSUM;
    }
    integri = (j->bitus - j->ficti) / VIII;
    /* lector ad signum fortasse nondum pervenit: lectio unius biti non
     * prospicit (refinitio DC progressiva). Usque ad signum legere;
     * octeti datorum in via errantes sunt */
    dum (j->signum_pendens == 0)
    {
        (vacuum)_octetum_capere(j);
        si (j->signum_pendens == 0)
        {
            integri++;
        }
    }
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
    per (s = 0; s < j->scansio_numerus; s++)
    {
        j->comp[j->scansio_ordo[s]].praedictor = 0;
    }
    redde VERUM;
}

/* quadra scansionis non intertextae: ceil(cw/8) x ceil(ch/8), NON
 * MCU impleta (Review Focus 2) */
interior vacuum
_quadra_separata (
    constans JpegComponens* c,
                       i32* per_versum,
                       i32* versus)
{
    *per_versum  = (c->latitudo_plena + VII) / VIII;
    *versus      = (c->altitudo_plena + VII) / VIII;
}

interior i32
_versus_scansionis (
    constans ImagoJpeg* j)
{
    i32 per_versum;
    i32 versus;

    si (j->scansio_numerus == I)
    {
        _quadra_separata(&j->comp[j->scansio_ordo[0]], &per_versum,
            &versus);
        redde versus;
    }
    redde j->mcu_altitudo;
}

/* restitutio ante MCU proximum si intervallum plenum */
interior b32
_restitutionem_curare (
    ImagoJpeg* j)
{
    si (j->intervallum > 0 && j->mcu_in_intervallo == j->intervallum)
    {
        si (!_restituere(j))
        {
            redde FALSUM;
        }
        j->mcu_in_intervallo = 0;
    }
    redde VERUM;
}

interior b32
_post_mcu (
    ImagoJpeg* j)
{
    si (_fictos_consumpsit(j))
    {
        _recusare(j->relatio, IMAGO_STATUS_TRUNCATUM, "");
        j->finitum = VERUM;
        redde FALSUM;
    }
    j->mcu_in_intervallo++;
    redde VERUM;
}

/* quadrum progressivum (jdphuff.c): DC primum/refinitio, AC primum
 * (cursus EOB), AC refinitio (bitus correctionis nisi iam positus) */
interior b32
_quadrum_progressivum (
        ImagoJpeg* j,
    JpegComponens* c,
              s16* q)
{
    s32 s;
    i32 k;

    si (j->ss == 0)
    {
        si (j->ah == 0)
        {
            s = _symbolum(j, &j->dc[c->tabula_dc]);
            si (s < 0)
            {
                redde _in_medio_recusare(j, IMAGO_STATUS_HUFFMAN_MALUM,
                    "codex Huffman absens (DC)");
            }
            c->praedictor += (i32)_extendere(_bitus_legere(j, (i32)s),
                (i32)s);
            q[0] = (s16)_ad_sedecim(c->praedictor << j->al);
        }
        alioquin si (_bitus_legere(j, I) != 0)
        {
            q[0] = (s16)_ad_sedecim((i32)((s32)q[0] | ((s32)I
                << j->al)));
        }
        redde VERUM;
    }

    si (j->ah == 0)
    {
        /* AC primum */
        si (j->cursus_eob > 0)
        {
            j->cursus_eob--;
            redde VERUM;
        }
        per (k = j->ss; k <= j->se; k++)
        {
            i32 r;

            s = _symbolum(j, &j->ac[c->tabula_ac]);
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
                si (k > j->se)
                {
                    redde _in_medio_recusare(j,
                        IMAGO_STATUS_HUFFMAN_MALUM,
                        "cursus ultra bandam");
                }
                q[ORDO_NATURALIS[k]] =
                    (s16)_ad_sedecim((i32)(_extendere(
                    _bitus_legere(j, (i32)s), (i32)s) * ((s32)I
                    << j->al)));
            }
            alioquin si (r == XV)
            {
                k += XV;
            }
            alioquin
            {
                j->cursus_eob = (I << r) + _bitus_legere(j, r) - I;
                frange;
            }
        }
        redde VERUM;
    }

    /* AC refinitio */
    {
        s32 p1 = (s32)I << j->al;
        s32 m1 = -p1;

        k = j->ss;
        si (j->cursus_eob == 0)
        {
            per (; k <= j->se; k++)
            {
                s32 r;
                s32 novus = 0;

                s = _symbolum(j, &j->ac[c->tabula_ac]);
                si (s < 0)
                {
                    redde _in_medio_recusare(j,
                        IMAGO_STATUS_HUFFMAN_MALUM,
                        "codex Huffman absens (AC refinitio)");
                }
                r = s >> IV;
                s &= XV;
                si (s != 0)
                {
                    novus = _bitus_legere(j, I) != 0 ? p1 : m1;
                }
                alioquin si (r != XV)
                {
                    j->cursus_eob = (I << (i32)r) + _bitus_legere(j,
                        (i32)r);
                    frange;
                }
                /* coefficientes iam non nulli: bitus correctionis;
                 * nulli: r numerantur usque ad scopum */
                fac
                {
                    s16* coef = q + ORDO_NATURALIS[k];

                    si (*coef != 0)
                    {
                        si (   _bitus_legere(j, I) != 0
                            && ((s32)*coef & p1)   == 0)
                        {
                            *coef = (s16)_ad_sedecim((i32)((s32)*coef
                                + (*coef >= 0 ? p1 : m1)));
                        }
                    }
                    alioquin
                    {
                        si (--r < 0)
                        {
                            frange;
                        }
                    }
                    k++;
                }
                dum (k <= j->se);
                si (novus != 0)
                {
                    si (k > j->se)
                    {
                        redde _in_medio_recusare(j,
                            IMAGO_STATUS_HUFFMAN_MALUM,
                            "coefficiens novus ultra bandam");
                    }
                    q[ORDO_NATURALIS[k]] = (s16)novus;
                }
            }
        }
        si (j->cursus_eob > 0)
        {
            /* reliqua post finem bandae: bitus correctionis solum */
            per (; k <= j->se; k++)
            {
                s16* coef = q + ORDO_NATURALIS[k];

                si (*coef != 0)
                {
                    si (   _bitus_legere(j, I) != 0
                        && ((s32)*coef & p1)   == 0)
                    {
                        *coef = (s16)_ad_sedecim((i32)((s32)*coef
                            + (*coef >= 0 ? p1 : m1)));
                    }
                }
            }
            j->cursus_eob--;
        }
    }
    redde VERUM;
}

/* positus coefficientis naturalis in acervo; -1 si non servatur */
interior s32
_servatus (
    constans JpegComponens* c,
                       i32  naturalis)
{
    i32 r   = naturalis >> III;
    i32 co  = naturalis & VII;

    si (r >= c->latus_v || co >= c->latus_h)
    {
        redde -1;
    }
    redde (s32)(r * c->latus_h + co);
}

/* quadrum (columna, ordo globales) tractare: sequentialis decodificat
 * et IDCT (reductam) in scopum facit; progressivus in acervum
 * decodificat (coefficientes non servati per larvam 'non nullus') */
interior b32
_quadrum_tractare (
        ImagoJpeg* j,
    JpegComponens* c,
              i32  columna,
              i32  ordo,
              i32  ordo_localis)
{
    s32 coef[LXIV];

    si (j->progressivus)
    {
        memoriae_index index = (memoriae_index)ordo
            * (memoriae_index)c->quadra_versus
                + (memoriae_index)columna;
                  s16* acervus = c->coefficientes
                      + index * (memoriae_index)c->servati;
                   s16 q[LXIV];
                   i32 m;

        si (c->larva == NIHIL)
        {
            redde _quadrum_progressivum(j, c, acervus);
        }
        per (m = 0; m < LXIV; m++)
        {
            s32 positus = _servatus(c, m);

            q[m] = positus >= 0 ? acervus[positus]
                : (s16)((c->larva[index] >> m) & I);
        }
        si (!_quadrum_progressivum(j, c, q))
        {
            redde FALSUM;
        }
        per (m = 0; m < LXIV; m++)
        {
            s32 positus = _servatus(c, m);

            si (positus >= 0)
            {
                acervus[positus] = q[m];
            }
            alioquin si (q[m] != 0)
            {
                c->larva[index] |= (i64)I << m;
            }
        }
        redde VERUM;
    }
    si (!_quadrum_decodere(j, c, coef))
    {
        redde FALSUM;
    }
    _idct_reducta(coef, c->quant, c->scopus
        + (memoriae_index)(j->plena ? ordo : ordo_localis)
        * (memoriae_index)c->latus_v * (memoriae_index)c->gradus_planae
        + columna * c->latus_h, c->gradus_planae, c->latus_h,
        c->latus_v);
    redde VERUM;
}

/* versum my scansionis currentis decodificare */
interior b32
_versum_scansionis_decodere (
    ImagoJpeg* j,
          i32  my)
{
    i32 mx;

    si (j->scansio_numerus == I)
    {
         JpegComponens* c = &j->comp[j->scansio_ordo[0]];
                   i32  per_versum;
                   i32  versus;

        _quadra_separata(c, &per_versum, &versus);
        per (mx = 0; mx < per_versum; mx++)
        {
            si (   !_restitutionem_curare(j)
                || !_quadrum_tractare(j, c, mx, my, 0) || !_post_mcu(j))
            {
                redde FALSUM;
            }
        }
        redde VERUM;
    }

    per (mx = 0; mx < j->mcu_latitudo; mx++)
    {
        i32 s;

        si (!_restitutionem_curare(j))
        {
            redde FALSUM;
        }
        per (s = 0; s < j->scansio_numerus; s++)
        {
             JpegComponens* c = &j->comp[j->scansio_ordo[s]];
                       i32  ordo_quadri;
                       i32  columna_quadri;

            per (ordo_quadri = 0; ordo_quadri < c->v; ordo_quadri++)
            {
                per (columna_quadri = 0; columna_quadri < c->h;
                     columna_quadri++)
                {
                    si (!_quadrum_tractare(j, c, mx * c->h
                        + columna_quadri, my * c->v + ordo_quadri,
                        ordo_quadri))
                    {
                        redde FALSUM;
                    }
                }
            }
        }
        si (!_post_mcu(j))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

/* post scansionem: octeti residui, positus signi proximi */
interior i32
_post_scansionem (
    ImagoJpeg* j)
{
    i32 integri;

    integri = (j->bitus - j->ficti) / VIII;
    si (integri > 0)
    {
        j->relatio->notae            |= IMAGO_NOTA_OCTETI_ERRANTES;
        j->relatio->octeti_errantes  += integri;
    }
    redde j->signum_pendens != 0 ? j->positus_signi : j->positus;
}

/* progressivus perfectus: coefficiens quisque cuiusque componentis ad
 * Al 0 perductus (historia scansionum) */
interior b32
_progressivus_perfectus (
    constans ImagoJpeg* j)
{
    i32 k;
    i32 m;

    per (k = 0; k < j->componentes && k < III; k++)
    {
        per (m = 0; m < LXIV; m++)
        {
            si (j->comp[k].historia[m] != 0)
            {
                redde FALSUM;
            }
        }
    }
    redde VERUM;
}

/* scansiones plures: sequentialis separata (in plana tota) aut
 * progressivus (in acervum coefficientium) */
interior b32
_scansiones_omnes_decodere (
    ImagoJpeg* j)
{
    i32 k;

    dum (VERUM)
    {
        i32 versus;
        i32 my;
        i32 s;

        si (_scansionem_incipere(j) != IMAGO_STATUS_BENE)
        {
            redde FALSUM;
        }
        per (s = 0; s < j->scansio_numerus; s++)
        {
            JpegComponens* c = &j->comp[j->scansio_ordo[s]];

            c->scopus = c->plana;
        }
        versus = _versus_scansionis(j);
        per (my = 0; my < versus; my++)
        {
            si (!_versum_scansionis_decodere(j, my))
            {
                redde FALSUM;
            }
        }
        si (j->signum_pendens == FINIS_DATORUM)
        {
            (vacuum)_post_scansionem(j);
            j->relatio->notae |= IMAGO_NOTA_SINE_FINE;
            frange;
        }
        si (_signa_ambulare(j, _post_scansionem(j), AMBULATIO_INTER,
            NIHIL)
            != IMAGO_STATUS_BENE)
        {
            redde FALSUM;
        }
        si (j->finis_visus)
        {
            frange;
        }
    }
    /* progressivus sine EOI: scansionum numerus ignotus, ergo solum
     * imago perfecta est 'scansio integra sine EOI' (D9); imperfecta =
     * fluxus inter scansiones truncatus, pixela falsa. Cum EOI
     * scansiones
     * paucae propositum codificatoris sunt (libjpeg idem reddit). */
    si (   j->progressivus
        && (j->relatio->notae & IMAGO_NOTA_SINE_FINE) != 0
        && !_progressivus_perfectus(j))
    {
        _recusare(j->relatio, IMAGO_STATUS_TRUNCATUM,
            "progressivus sine EOI imperfectus");
        redde FALSUM;
    }
    per (k = 0; k < j->componentes && !j->progressivus; k++)
    {
        si (!j->comp[k].decodificatus)
        {
            _recusare(j->relatio, IMAGO_STATUS_TRUNCATUM,
                "componens sine scansione");
            redde FALSUM;
        }
    }
    redde VERUM;
}


/* ==================================================
 * Aperire
 * ================================================== */

/*
 * _data_sufficiunt - caput mendax ante allocationem capitur: in
 * scansione
 * prima quadrum quodque symbolum Huffman unum saltem fert (>= I bit) -
 * sequentialis (continuus et AC), aut progressivus, cuius scansio prima
 * continuorum est (AC prima ante hanc functionem recusatur, recensio
 * I2; refinitio DC unum bitum per quadrum legit; cursus EOB solum in
 * AC). Data
 * entropiae breviora quam quadra / VIII imaginem implere non possunt:
 * caput 20000 x 20000 cum XVI octetis aliter 1.6 GB peteret (T10).
 * Octeti RST, impletio, data post finem modo augent: limes inferior
 * tutus manet.
 */
interior b32
_data_sufficiunt (
    constans ImagoJpeg* j)
{
    i64 quadra = 0;

    si (j->scansio_numerus == I)
    {
         constans JpegComponens* c = &j->comp[j->scansio_ordo[0]];
                            i64  cw;
                            i64  ch;

        cw = ((i64)j->latitudo * c->h + j->hmax - I) / j->hmax;
        ch = ((i64)j->altitudo * c->v + j->vmax - I) / j->vmax;

        quadra = ((cw + VII) / VIII) * ((ch + VII) / VIII);
    }
    alioquin
    {
        i64 mcu = (((i64)j->latitudo + VIII * j->hmax - I)
            / (VIII * j->hmax)) * (((i64)j->altitudo + VIII * j->vmax
            - I)
            / (VIII * j->vmax));
        i32 s;

        per (s = 0; s < j->scansio_numerus && s < III; s++)
        {
            constans JpegComponens* c = &j->comp[j->scansio_ordo[s]];

            quadra += mcu * c->h * c->v;
        }
    }
    redde (i64)(j->mensura - j->positus) * VIII >= quadra;
}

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
    /* limites ANTE allocationem ullam (spec V.3: apex piscinae
     * immutatus): caput in acervo usque ad SOF. Cum indice petito
     * recusatio ad SOS differtur ut index plenus sit (T6); index ipse
     * allocatio petita est, plana numquam. */
    si (optiones == NIHIL || !optiones->segmenta)
    {
        si (imago_jpeg_caput(datum, mensura, optiones, relatio)
            == IMAGO_STATUS_NIMIS_MAGNA)
        {
            redde NIHIL;
        }
        /* ambulatio plena notas (octetos errantes) iterum numerat */
        _relationem_initiare(relatio);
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
    j->progressivus = j->varians == VARIANS_PROGRESSIVUS;
    /* progressivus: scansio prima ante allocationem iudicatur - AC
     * prima limitem datorum fallit (cursus EOB quadra XXXII milia
     * paucis bitis tegit: caput mendax CCLVIII octetorum 96 MB
     * petebat, recensio I2) */
    si (   j->progressivus
        && (_parametra_progressiva_probare(j) != IMAGO_STATUS_BENE))
    {
        redde NIHIL;
    }
    si (j->progressivus && j->ss != 0)
    {
        _recusare(relatio, IMAGO_STATUS_CAPUT_MALUM,
            "scansio AC ante DC");
        redde NIHIL;
    }
    si (!_data_sufficiunt(j))
    {
        _recusare(relatio, IMAGO_STATUS_TRUNCATUM,
            "data breviora quam quadra capitis");
        redde NIHIL;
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

    /* geometria: MCU, componentes, modus (fluens aut plenus) */
    j->mcu_latitudo = (j->latitudo + VIII * j->hmax - I)
        / (VIII * j->hmax);
    j->mcu_altitudo = (j->altitudo + VIII * j->vmax - I)
        / (VIII * j->vmax);
    j->plena          = !j->progressivus
        && j->scansio_numerus != j->componentes;
    /* fascia emissa: versus MCU ad scalam */
    j->fascia_versus  = VIII * j->vmax / j->scala;
    per (k = 0; k < j->componentes; k++)
    {
         JpegComponens* c = &j->comp[k];
        memoriae_index  versus;
                   i32  per_mcu;

        /* latus IDCT: (8/s) (hmax/h), capta ad VIII (spec D4) */
        c->latus_h = VIII * (j->hmax / c->h) / j->scala;
        c->latus_v = VIII * (j->vmax / c->v) / j->scala;
        si (c->latus_h > VIII)
        {
            c->latus_h = VIII;
        }
        si (c->latus_v > VIII)
        {
            c->latus_v = VIII;
        }
        c->servati = c->latus_h * c->latus_v;
        /* upsampling restans: pixela emissa per MCU / specimina
         * componentis per MCU (I aut II) */
        per_mcu     = VIII * j->hmax / j->scala;
        c->ratio_h  = per_mcu / (c->h * c->latus_h);
        per_mcu     = VIII * j->vmax / j->scala;
        c->ratio_v  = per_mcu / (c->v * c->latus_v);
        c->latitudo_plena = (j->latitudo * c->h + j->hmax - I)
            / j->hmax;
        c->altitudo_plena = (j->altitudo * c->v + j->vmax - I)
            / j->vmax;
        /* magnitudo vera ad scalam (jdmaster.c) */
        c->latitudo_vera = (j->latitudo * c->h * c->latus_h
            + j->hmax * VIII - I) / (j->hmax * VIII);
        c->altitudo_vera = (j->altitudo * c->v * c->latus_v
            + j->vmax * VIII - I) / (j->vmax * VIII);
        c->quadra_versus = j->mcu_latitudo * c->h;
        c->gradus_planae = c->quadra_versus * c->latus_h;
        versus = (memoriae_index)c->v * (memoriae_index)c->latus_v
            * (j->plena ? (memoriae_index)j->mcu_altitudo : I);
        c->plana = (i8*)piscina_conari_allocare(piscina,
            (memoriae_index)c->gradus_planae * versus);
        c->versus_ampliatus = (i8*)piscina_conari_allocare(piscina,
            (memoriae_index)j->latitudo_emissa);
        si (c->plana == NIHIL || c->versus_ampliatus == NIHIL)
        {
            _recusare(relatio, IMAGO_STATUS_MEMORIA, "");
            redde NIHIL;
        }
        si (!j->plena)
        {
            c->plana_proxima = (i8*)piscina_conari_allocare(piscina,
                (memoriae_index)c->gradus_planae * versus);
            c->supra = (i8*)piscina_conari_allocare(piscina,
                (memoriae_index)c->gradus_planae);
            si (c->plana_proxima == NIHIL || c->supra == NIHIL)
            {
                _recusare(relatio, IMAGO_STATUS_MEMORIA, "");
                redde NIHIL;
            }
        }
        si (j->progressivus)
        {
            /* acervus: II octeti x servati x quadra (MCU impleta), et
             * larva LXIV bitorum si non omnes servantur (D4/D5) */
            memoriae_index quadra;
            memoriae_index octeti;
                       i32 m;

            c->quadra_altitudo = j->mcu_altitudo * c->v;
            quadra = (memoriae_index)c->quadra_versus
                * (memoriae_index)c->quadra_altitudo;
            octeti =
                quadra * (memoriae_index)c->servati * magnitudo(s16);
            c->coefficientes = (s16*)piscina_conari_allocare(piscina,
                octeti);
            si (c->coefficientes == NIHIL)
            {
                _recusare(relatio, IMAGO_STATUS_MEMORIA, "");
                redde NIHIL;
            }
            memset(c->coefficientes, ZEPHYRUM, (size_t)octeti);
            si (c->servati < LXIV)
            {
                c->larva = (i64*)piscina_conari_allocare(piscina,
                    quadra * magnitudo(i64));
                si (c->larva == NIHIL)
                {
                    _recusare(relatio, IMAGO_STATUS_MEMORIA, "");
                    redde NIHIL;
                }
                memset(c->larva, ZEPHYRUM, (size_t)(quadra
                    * magnitudo(i64)));
            }
            per (m = 0; m < LXIV; m++)
            {
                c->historia[m] = -1;
            }
        }
    }
    j->fascia = (i8*)piscina_conari_allocare(piscina,
        (memoriae_index)j->latitudo_emissa * IV
        * (memoriae_index)j->fascia_versus);
    si (j->fascia == NIHIL)
    {
        _recusare(relatio, IMAGO_STATUS_MEMORIA, "");
        redde NIHIL;
    }

    si (j->plena || j->progressivus)
    {
        /* scansiones separatae aut progressivae: omnes nunc */
        si (!_scansiones_omnes_decodere(j))
        {
            redde NIHIL;
        }
    }
    alioquin si (_scansionem_incipere(j) != IMAGO_STATUS_BENE)
    {
        redde NIHIL;
    }
    relatio->status = IMAGO_STATUS_BENE;
    redde j;
}


/* ==================================================
 * Upsampling 'fancy' (jdsample.c) et fasciae
 * ================================================== */

/* columna dextra vicina, ad marginem replicata */
interior i32
_columna_dextra (
    i32 i,
    i32 latitudo_vera)
{
    redde i + I < latitudo_vera ? i + I : latitudo_vera - I;
}

interior i32
_columna_sinistra (
    i32 i)
{
    redde i > 0 ? i - I : 0;
}

/* versus r componentis (r iam intra [0, altitudo_vera - 1]) */
interior constans i8*
_versus_componentis (
        constans ImagoJpeg* j,
    constans JpegComponens* c,
                       i32  r)
{
    i32 altitudo_quadri;
    i32 basis;

    si (j->plena)
    {
        redde c->plana + (memoriae_index)r
            * (memoriae_index)c->gradus_planae;
    }
    altitudo_quadri  = c->v * c->latus_v;
    basis            = j->fascia_proxima * altitudo_quadri;
    si (r < basis)
    {
        redde c->supra;
    }
    si (r < basis + altitudo_quadri)
    {
        redde c->plana + (r - basis) * c->gradus_planae;
    }
    redde c->plana_proxima + (r - basis - altitudo_quadri)
        * c->gradus_planae;
}

interior i32
_versum_coercere (
    s32 r,
    i32 altitudo_vera)
{
    si (r < 0)
    {
        redde 0;
    }
    redde (i32)r >= altitudo_vera ? altitudo_vera - I : (i32)r;
}

/* versum y imaginis componentis c ad latitudinem plenam ampliare:
 * h2v1 / h2v2 'fancy' si latitudo vera > II (aliter replicatio),
 * h1v2 'fancy' semper; vicini ad margines replicati (forma clausa
 * casuum specialium libjpeg) */
interior constans i8*
_versum_ampliare (
     constans ImagoJpeg* j,
          JpegComponens* c,
                    i32  y)
{
             i32  cw = c->latitudo_vera;
             i32  r;
     constans i8* proximus;
     constans i8* remotus;
              i8* ex = c->versus_ampliatus;
             i32  i;
             i32  x;

    r = _versum_coercere((s32)(y / c->ratio_v), c->altitudo_vera);
    proximus = _versus_componentis(j, c, r);
    si (c->ratio_v == I && c->ratio_h == I)
    {
        redde proximus;
    }
    si (c->ratio_v == I)
    {
        si (cw > II)
        {
            per (i = 0; i < cw; i++)
            {
                s32 a = (s32)proximus[i] * III;

                ex[i * II] = (i8)((a
                    + (s32)proximus[_columna_sinistra(i)]
                    + I) >> II);
                si (i * II + I < j->latitudo_emissa)
                {
                    ex[i * II + I] = (i8)((a
                        + (s32)proximus[_columna_dextra(i, cw)] + II)
                        >> II);
                }
            }
        }
        alioquin
        {
            per (x = 0; x < j->latitudo_emissa; x++)
            {
                ex[x] = proximus[x / II];
            }
        }
        redde ex;
    }

    /* ratio_v II: versus remotus supra (y par) aut infra (y impar) */
    remotus = _versus_componentis(j, c, _versum_coercere((y & I) == 0
        ? (s32)r - I : (s32)r + I, c->altitudo_vera));
    si (c->ratio_h == I)
    {
        s32 inclinatio = (y & I) == 0 ? I : II;

        per (x = 0; x < j->latitudo_emissa; x++)
        {
            ex[x] = (i8)(((s32)proximus[x] * III + (s32)remotus[x]
                + inclinatio) >> II);
        }
        redde ex;
    }
    si (cw > II)
    {
        per (i = 0; i < cw; i++)
        {
            i32 sn         = _columna_sinistra(i);
            i32 dx         = _columna_dextra(i, cw);
            s32 hic_summa  = (s32)proximus[i] * III + (s32)remotus[i];
            s32 summa_sinistra = (s32)proximus[sn] * III
                + (s32)remotus[sn];
            s32 summa_dextra = (s32)proximus[dx] * III
                + (s32)remotus[dx];

            ex[i * II] = (i8)((hic_summa * III + summa_sinistra + VIII)
                >> IV);
            si (i * II + I < j->latitudo_emissa)
            {
                ex[i * II + I] = (i8)((hic_summa * III + summa_dextra
                    + VII) >> IV);
            }
        }
    }
    alioquin
    {
        per (x = 0; x < j->latitudo_emissa; x++)
        {
            ex[x] = proximus[x / II];
        }
    }
    redde ex;
}

/* fasciam k ex planis in RGBA */
interior vacuum
_fasciam_convertere (
    ImagoJpeg* j,
          i32  linea_prima,
          i32  lineae)
{
    i32 y;
    i32 x;

    per (y = 0; y < lineae; y++)
    {
        i8* ex = j->fascia + y * j->latitudo_emissa * IV;

        si (j->componentes == I)
        {
            constans i8* g = _versum_ampliare(j, &j->comp[0],
                linea_prima + y);

            per (x = 0; x < j->latitudo_emissa; x++)
            {
                ex[x * IV] = ex[x * IV + I] = ex[x * IV + II] = g[x];
                ex[x * IV + III] = (i8)CCLV;
            }
        }
        alioquin
        {
            constans i8* c0 = _versum_ampliare(j, &j->comp[0],
                linea_prima + y);
            constans i8* c1 = _versum_ampliare(j, &j->comp[1],
                linea_prima + y);
            constans i8* c2 = _versum_ampliare(j, &j->comp[2],
                linea_prima + y);

            per (x = 0; x < j->latitudo_emissa; x++)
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

                    ex[x * IV] = _coercere(lux + ((CR_R * cr
                        + DIMIDIUM_XVI) >> XVI));
                    ex[x * IV + I] = _coercere(lux + ((-CB_G * cb
                        - CR_G * cr + DIMIDIUM_XVI) >> XVI));
                    ex[x * IV + II] = _coercere(lux + ((CB_B * cb
                        + DIMIDIUM_XVI) >> XVI));
                }
                ex[x * IV + III] = (i8)CCLV;
            }
        }
    }
}

/* fluens: versum MCU my in planas (scopus datus) decodificare */
interior b32
_versum_mcu_in (
    ImagoJpeg* j,
          i32  my,
          b32  proximus)
{
    i32 k;

    per (k = 0; k < j->componentes; k++)
    {
        j->comp[k].scopus = proximus ? j->comp[k].plana_proxima
            : j->comp[k].plana;
    }
    si (j->progressivus)
    {
        /* scansiones iam lectae: IDCT (reducta) ex acervo */
        per (k = 0; k < j->componentes; k++)
        {
             JpegComponens* c = &j->comp[k];
                       i32  ordo;
                       i32  columna;

            per (ordo = 0; ordo < c->v; ordo++)
            {
                per (columna = 0; columna < c->quadra_versus; columna++)
                {
                    constans s16* q = c->coefficientes
                        + ((memoriae_index)(my * c->v + ordo)
                        * (memoriae_index)c->quadra_versus
                        + (memoriae_index)columna)
                        * (memoriae_index)c->servati;
                             s32 coef[LXIV];
                             i32 r;
                             i32 m;

                    memset(coef, ZEPHYRUM, magnitudo(coef));
                    per (r = 0; r < c->latus_v; r++)
                    {
                        per (m = 0; m < c->latus_h; m++)
                        {
                            coef[r * VIII + m] = (s32)q[r * c->latus_h
                                + m];
                        }
                    }
                    _idct_reducta(coef, c->quant,
                        c->scopus + (memoriae_index)ordo
                        * (memoriae_index)c->latus_v
                        * (memoriae_index)c->gradus_planae + columna
                        * c->latus_h, c->gradus_planae, c->latus_h,
                        c->latus_v);
                }
            }
        }
        redde VERUM;
    }
    redde _versum_scansionis_decodere(j, my);
}

/* post MCU ultimum (fluens): signa usque ad EOI (notae) */
interior b32
_finem_legere (
    ImagoJpeg* j)
{
    i32 positus;

    positus = _post_scansionem(j);
    si (j->signum_pendens == FINIS_DATORUM)
    {
        j->relatio->notae |= IMAGO_NOTA_SINE_FINE;
        redde VERUM;
    }
    redde _signa_ambulare(j, positus, AMBULATIO_FINIS, NIHIL)
        == IMAGO_STATUS_BENE;
}

b32
imago_jpeg_fascia (
      ImagoJpeg* j,
    ImagoFascia* fascia)
{
    i32 k;
    i32 lineae;
    i32 linea_prima;
    i32 c;

    si (   j                 == NIHIL || j->finitum
        || j->fascia_proxima >= j->mcu_altitudo)
    {
        redde FALSUM;
    }
    k = j->fascia_proxima;
    si (!j->plena)
    {
        /* mora unius versus MCU: upsampling versum infra poscit */
        si (k == 0 && !_versum_mcu_in(j, 0, FALSUM))
        {
            redde FALSUM;
        }
        si (k + I < j->mcu_altitudo && !_versum_mcu_in(j, k + I, VERUM))
        {
            redde FALSUM;
        }
    }
    linea_prima  = k * j->fascia_versus;
    lineae       = j->altitudo_emissa - linea_prima;
    si (lineae > j->fascia_versus)
    {
        lineae = j->fascia_versus;
    }
    _fasciam_convertere(j, linea_prima, lineae);

    fascia->pixela       = j->fascia;
    fascia->linea_prima  = linea_prima;
    fascia->lineae       = lineae;
    fascia->latitudo     = j->latitudo_emissa;

    si (!j->plena)
    {
        per (c = 0; c < j->componentes; c++)
        {
            JpegComponens* comp = &j->comp[c];
                       i8* tempus;

            memcpy(comp->supra, comp->plana + (comp->v * comp->latus_v
                - I)
                * comp->gradus_planae, (size_t)comp->gradus_planae);
            tempus               = comp->plana;
            comp->plana          = comp->plana_proxima;
            comp->plana_proxima  = tempus;
        }
    }
    j->fascia_proxima++;

    si (j->fascia_proxima >= j->mcu_altitudo)
    {
        j->finitum = VERUM;
        si (!j->plena && !j->progressivus && !_finem_legere(j))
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
    versus_octeti = j->latitudo_emissa * IV;
    pixela = (i8*)piscina_conari_allocare(piscina,
        (memoriae_index)versus_octeti
        * (memoriae_index)j->altitudo_emissa);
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
    si (versus_facti != j->altitudo_emissa)
    {
        redde _recusare(relatio, IMAGO_STATUS_TRUNCATUM, "");
    }
    imago->pixela    = pixela;
    imago->latitudo  = j->latitudo_emissa;
    imago->altitudo  = j->altitudo_emissa;
    redde IMAGO_STATUS_BENE;
}
