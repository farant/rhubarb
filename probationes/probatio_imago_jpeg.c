/* probatio_imago_jpeg.c - decodificator JPEG domus (imago T6..)
 *
 * ORACULUM: djpeg -dct int (libjpeg-turbo 3.0.3; islow + upsampling
 * 'fancy', praefinitum). Fixa in probationes/fixa/imago_jpeg/ a
 * generare.sh: fontes.py imagines scribit, cjpeg comprimit, djpeg
 * aurea PNM dat. Scala plena: OCTETIM aequalis (spec D11).
 *
 * T6: 4:4:4 et griseum sequentialia; recusationes nominatae;
 * impletio et RST (Review Focus 3); notae; index segmentorum contra
 * oraculum Python (segmenta.tsv); caput.
 */
#include "latina.h"
#include "piscina.h"
#include "chorda.h"
#include "credo.h"
#include "filum.h"
#include "imago_jpeg.h"
#include <stdio.h>
#include <string.h>

#define VIA_FIXORUM "probationes/fixa/imago_jpeg/"


/* ==================================================
 * Auxilia
 * ================================================== */

interior chorda
_legere (
         CredoContextus* c,
     constans character* titulus,
     constans character* suffixum)
{
    character via[CCLVI];

    sprintf(via, "%s%s%s", VIA_FIXORUM, titulus, suffixum);
    redde filum_legere_totum(via, c->piscina);
}

/* copia cum spatio addito (venena et insertiones) */
interior chorda
_copia (
     CredoContextus* c,
    constans chorda  fons,
                i32  extra)
{
    chorda copia;

    copia.mensura = fons.mensura;
    copia.datum   = (i8*)piscina_allocare(c->piscina,
        (memoriae_index)(fons.mensura + extra + XVI));
    memcpy(copia.datum, fons.datum, (size_t)fons.mensura);
    redde copia;
}

/* PNM (P5/P6, maxval 255) in RGBA; NIHIL si malum */
interior i8*
_pnm_legere (
          CredoContextus* c,
         constans chorda  pnm,
                     i32* latitudo,
                     i32* altitudo)
{
    i32  positus = II;
    i32  valores[III];
    i32  k;
    i32  canales;
    i32  n;
    i32  i;
     i8* rgba;

    si (   pnm.mensura < III || pnm.datum[0] != 'P'
        || (pnm.datum[1] != '5' && pnm.datum[1] != '6'))
    {
        redde NIHIL;
    }
    canales = pnm.datum[1] == '6' ? III : I;
    per (k = 0; k < (i32)III; k++)
    {
        dum (   positus < pnm.mensura && (pnm.datum[positus] == ' '
            || pnm.datum[positus] == '\n' || pnm.datum[positus] == '\t'
            || pnm.datum[positus] == '\r'))
        {
            positus++;
        }
        valores[k] = 0;
        dum (   positus < pnm.mensura && pnm.datum[positus] >= '0'
             && pnm.datum[positus] <= '9')
        {
            valores[k] = valores[k] * X + (i32)(pnm.datum[positus]
                - '0');
            positus++;
        }
    }
    positus++;
    *latitudo  = valores[0];
    *altitudo  = valores[1];
    n          = valores[0] * valores[1];
    si (valores[II] != CCLV || positus + n * canales > pnm.mensura)
    {
        redde NIHIL;
    }
    rgba = (i8*)piscina_allocare(c->piscina, (memoriae_index)(n * IV));
    per (i = 0; i < n; i++)
    {
        rgba[i * IV]       = pnm.datum[positus + i * canales];
        rgba[i * IV + I]   = pnm.datum[positus + i * canales
            + (canales == III ? I : 0)];
        rgba[i * IV + II]  = pnm.datum[positus + i * canales
            + (canales == III ? II : 0)];
        rgba[i * IV + III] = (i8)CCLV;
    }
    redde rgba;
}

interior ImagoStatus
_decodere (
     CredoContextus* c,
    constans chorda  datum,
              Imago* imago,
       ImagoRelatio* relatio)
{
    ImagoOptiones optiones;

    memset(&optiones, ZEPHYRUM, magnitudo(optiones));
    memset(imago, ZEPHYRUM, magnitudo(*imago));
    memset(relatio, ZEPHYRUM, magnitudo(*relatio));
    redde imago_jpeg_decodere(datum.datum, (i32)datum.mensura,
        &optiones, c->piscina, imago, relatio);
}

/* decodere et cum aureo PNM (titulus.pnm) octetim comparare */
interior b32
_aureo_aequalis (
         CredoContextus* c,
        constans chorda  datum,
     constans character* aureum)
{
           Imago  imago;
    ImagoRelatio  relatio;
     ImagoStatus  status;
              i8* exspectata;
             i32  lat;
             i32  alt;

    status = _decodere(c, datum, &imago, &relatio);
    exspectata = _pnm_legere(c, _legere(c, aureum, ".pnm"), &lat, &alt);
    si (   status         != IMAGO_STATUS_BENE || exspectata == NIHIL
        || imago.latitudo != lat || imago.altitudo != alt
        || memcmp(imago.pixela, exspectata, (size_t)(lat * alt * IV))
           != ZEPHYRUM)
    {
        i32 i;
        s32 primus = -1;

        si (   status == IMAGO_STATUS_BENE && exspectata != NIHIL
            && imago.latitudo == lat && imago.altitudo == alt)
        {
            per (i = 0; i < lat * alt * IV && primus < 0; i++)
            {
                si (imago.pixela[i] != exspectata[i])
                {
                    primus = (s32)i;
                }
            }
        }
        imprimere("  discrepat: %s (status %s, causa '%s', "
            "octetus %d)\n",
            aureum, imago_status_titulus(status),
            relatio.causa != NIHIL ? relatio.causa : "",
            (integer)primus);
        redde FALSUM;
    }
    redde VERUM;
}

interior ImagoStatus
_status_fixi (
         CredoContextus*  c,
        constans chorda   datum,
     constans character** causa)
{
           Imago imago;
    ImagoRelatio relatio;
     ImagoStatus status;

    status = _decodere(c, datum, &imago, &relatio);
    si (causa != NIHIL)
    {
        *causa = relatio.causa != NIHIL ? relatio.causa : "";
    }
    redde status;
}

/* positiones signorum (FF xx) post SOI, data entropiae transiliens;
 * numerus redditur */
interior i32
_signa_invenire (
    constans chorda  datum,
                i32* positus,
                i32  capacitas)
{
    i32 i = II;
    i32 n = 0;

    dum (i + I < datum.mensura && n < capacitas)
    {
        i8 m;

        si (datum.datum[i] != 0xFF)
        {
            i++;
            perge;
        }
        m = datum.datum[i + I];
        si (m == 0x00 || m == 0xFF)
        {
            i++;
            perge;
        }
        positus[n++] = i;
        si (m == 0xD9)
        {
            frange;
        }
        si ((m >= 0xD0 && m <= 0xD7) || m == 0xD8 || m == 0x01)
        {
            i += II;
            perge;
        }
        /* segmentum cum longitudine; post SOS data entropiae ambulantur
         * octetim (RST et FF 00 supra) */
        i += II + (((i32)datum.datum[i + II] << VIII)
            | (i32)datum.datum[i + III]);
    }
    redde n;
}

/* positus signi m primi; -1 si abest */
interior s32
_signum (
    constans chorda datum,
                 i8 m)
{
    i32 positus[CCLVI];
    i32 n;
    i32 k;

    n = _signa_invenire(datum, positus, CCLVI);
    per (k = 0; k < n; k++)
    {
        si (datum.datum[positus[k] + I] == m)
        {
            redde (s32)positus[k];
        }
    }
    redde -1;
}

interior b32
_continet (
    constans character* fenum,
    constans character* acus)
{
    redde fenum != NIHIL && strstr(fenum, acus) != NIHIL;
}


/* ==================================================
 * 4:4:4 et griseum, octetim contra djpeg
 * ================================================== */

interior vacuum
_plena_444_probare (
    CredoContextus* c)
{
    constans character* tituli[] = {
        "gradus_1x1_q50", "gradus_1x1_q50_r1", "gradus_1x1_q95",
        "gradus_1x1_q95_r1", "gradus_1x1_opt", "gradus_gray_q50",
        "gradus_gray_q50_r1", "gradus_gray_q95", "gradus_gray_q95_r1",
        "margines_1x1_q50", "margines_1x1_q50_r1", "margines_1x1_q95",
        "margines_1x1_q95_r1", "margines_1x1_opt", "margines_gray_q50",
        "margines_gray_q50_r1", "margines_gray_q95",
        "margines_gray_q95_r1", "minima_1x1_1x1", "minima_1x17_1x1",
        "minima_17x1_1x1", "minima_1x1_gray", "minima_1x17_gray",
        "minima_17x1_gray", NIHIL
    };
    i32 i;

    per (i = 0; tituli[i] != NIHIL; i++)
    {
        chorda datum = _legere(c, tituli[i], ".jpg");

        CREDO_NECESSE(datum.mensura > ZEPHYRUM);
        CREDO_VERUM(_aureo_aequalis(c, datum, tituli[i]));
    }
}


/* ==================================================
 * Recusationes nominatae (spec D9)
 * ================================================== */

interior vacuum
_recusationes_probare (
    CredoContextus* c)
{
     constans character* causa;
                 chorda  fons;
                 chorda  datum;
                    s32  positus;

    CREDO_AEQUALIS_I32((i32)_status_fixi(c,
        _legere(c, "recusatio_arithmeticus", ".jpg"), &causa),
        (i32)IMAGO_STATUS_NON_SUSTENTATUM);
    CREDO_VERUM(_continet(causa, "arithmeticus"));
    CREDO_AEQUALIS_I32((i32)_status_fixi(c,
        _legere(c, "recusatio_praecisio", ".jpg"), &causa),
        (i32)IMAGO_STATUS_NON_SUSTENTATUM);
    CREDO_VERUM(_continet(causa, "praecisio"));
    CREDO_AEQUALIS_I32((i32)_status_fixi(c,
        _legere(c, "recusatio_cmyk", ".jpg"), &causa),
        (i32)IMAGO_STATUS_NON_SUSTENTATUM);
    CREDO_VERUM(_continet(causa, "componentes"));

    fons = _legere(c, "gradus_1x1_q50", ".jpg");
    CREDO_NECESSE(fons.mensura > ZEPHYRUM);
    positus = _signum(fons, 0xC0);
    CREDO_NECESSE(positus > ZEPHYRUM);

    /* SOF3 sine damno, SOF5 hierarchicus (octetus signi mutatus) */
    datum                     = _copia(c, fons, 0);
    datum.datum[positus + I]  = 0xC3;
    CREDO_AEQUALIS_I32((i32)_status_fixi(c, datum, &causa),
        (i32)IMAGO_STATUS_NON_SUSTENTATUM);
    CREDO_VERUM(_continet(causa, "sine damno"));
    datum.datum[positus + I] = 0xC5;
    CREDO_AEQUALIS_I32((i32)_status_fixi(c, datum, &causa),
        (i32)IMAGO_STATUS_NON_SUSTENTATUM);
    CREDO_VERUM(_continet(causa, "hierarchicus"));
    datum.datum[positus + I] = 0xC9;
    CREDO_AEQUALIS_I32((i32)_status_fixi(c, datum, &causa),
        (i32)IMAGO_STATUS_NON_SUSTENTATUM);
    CREDO_VERUM(_continet(causa, "arithmeticus"));

    /* scansio ante tabulam: SOF in APP15 versum */
    datum.datum[positus + I] = 0xEF;
    CREDO_AEQUALIS_I32((i32)_status_fixi(c, datum, NIHIL),
        (i32)IMAGO_STATUS_CAPUT_MALUM);

    /* componens ignotus in SOS (selector IX) */
    datum    = _copia(c, fons, 0);
    positus  = _signum(datum, 0xDA);
    CREDO_NECESSE(positus > ZEPHYRUM);
    datum.datum[positus + V] = IX;
    CREDO_AEQUALIS_I32((i32)_status_fixi(c, datum, NIHIL),
        (i32)IMAGO_STATUS_CAPUT_MALUM);

    /* DHT cum CCC codicibus et plus (BITS ultimi XLV + CCLV; summa
     * > CCLVI) */
    datum    = _copia(c, fons, 0);
    positus  = _signum(datum, 0xC4);
    CREDO_NECESSE(positus > ZEPHYRUM);
    datum.datum[positus + V + XIV]  = (i8)XLV;
    datum.datum[positus + V + XV]   = (i8)CCLV;
    CREDO_AEQUALIS_I32((i32)_status_fixi(c, datum, NIHIL),
        (i32)IMAGO_STATUS_HUFFMAN_MALUM);

    /* codex abesens: XVI unitates (FF 00 FF 00) initio entropiae */
    datum    = _copia(c, fons, 0);
    positus  = _signum(datum, 0xDA);
    positus += II + (((s32)datum.datum[positus + II] << VIII)
        | (s32)datum.datum[positus + III]);
    datum.datum[positus]        = 0xFF;
    datum.datum[positus + I]    = 0x00;
    datum.datum[positus + II]   = 0xFF;
    datum.datum[positus + III]  = 0x00;
    CREDO_AEQUALIS_I32((i32)_status_fixi(c, datum, NIHIL),
        (i32)IMAGO_STATUS_HUFFMAN_MALUM);
}


/* ==================================================
 * Impletio et restitutio (Review Focus 3)
 * ================================================== */

interior vacuum
_impletio_probare (
    CredoContextus* c)
{
          chorda fons;
          chorda datum;
           Imago imago;
           Imago pura;
    ImagoRelatio relatio;
             i32 positus[CCLVI];
             i32 n;
             i32 k;
             i32 ex;
             i32 ab;

    fons = _legere(c, "gradus_1x1_q50_r1", ".jpg");
    CREDO_NECESSE(fons.mensura > ZEPHYRUM);
    n = _signa_invenire(fons, positus, CCLVI);
    CREDO_VERUM(n > X);
    datum = _copia(c, fons, n * V);
    /* V octeti FF ante omne signum post SOI (etiam RST et EOI) */
    ex = 0;
    ab = 0;
    per (k = 0; k < n; k++)
    {
        memcpy(datum.datum + ex, fons.datum + ab,
            (size_t)(positus[k] - ab));
        ex += positus[k] - ab;
        memset(datum.datum + ex, 0xFF, V);
        ex += V;
        ab = positus[k];
    }
    memcpy(datum.datum + ex, fons.datum + ab, (size_t)(fons.mensura
        - ab));
    datum.mensura = ex + fons.mensura - ab;

    CREDO_AEQUALIS_I32((i32)_decodere(c, fons, &pura, &relatio),
        (i32)IMAGO_STATUS_BENE);
    CREDO_AEQUALIS_I32((i32)_decodere(c, datum, &imago, &relatio),
        (i32)IMAGO_STATUS_BENE);
    CREDO_AEQUALIS_I32(relatio.notae, ZEPHYRUM);
    CREDO_AEQUALIS_I32(relatio.octeti_errantes, ZEPHYRUM);
    CREDO_VERUM(memcmp(imago.pixela, pura.pixela,
        (size_t)(pura.latitudo * pura.altitudo * IV)) == ZEPHYRUM);
}

interior vacuum
_restitutio_mala_probare (
    CredoContextus* c)
{
    chorda fons;
    chorda datum;
       s32 r2;
       s32 r3;
       s32 r1;

    fons = _legere(c, "gradus_1x1_q50_r1", ".jpg");
    CREDO_NECESSE(fons.mensura > ZEPHYRUM);

    /* RST2 et RST3 permutati */
    datum  = _copia(c, fons, 0);
    r2     = _signum(datum, 0xD2);
    r3     = _signum(datum, 0xD3);
    CREDO_NECESSE(r2 > ZEPHYRUM && r3 > r2);
    datum.datum[r2 + I] = 0xD3;
    datum.datum[r3 + I] = 0xD2;
    CREDO_AEQUALIS_I32((i32)_status_fixi(c, datum, NIHIL),
        (i32)IMAGO_STATUS_SIGNUM_MALUM);

    /* RST1 remotus */
    datum  = _copia(c, fons, 0);
    r1     = _signum(datum, 0xD1);
    CREDO_NECESSE(r1 > ZEPHYRUM);
    memmove(datum.datum + r1, datum.datum + r1 + II,
        (size_t)(datum.mensura - (i32)r1 - II));
    datum.mensura -= II;
    CREDO_AEQUALIS_I32((i32)_status_fixi(c, datum, NIHIL),
        (i32)IMAGO_STATUS_SIGNUM_MALUM);
}


/* ==================================================
 * Accepta cum nota
 * ================================================== */

interior vacuum
_notae_probare (
    CredoContextus* c)
{
          chorda fons;
          chorda datum;
           Imago imago;
           Imago pura;
    ImagoRelatio relatio;
             s32 dqt;
             s32 sos;

    fons = _legere(c, "margines_1x1_q95", ".jpg");
    CREDO_NECESSE(fons.mensura > ZEPHYRUM);
    CREDO_AEQUALIS_I32((i32)_decodere(c, fons, &pura, &relatio),
        (i32)IMAGO_STATUS_BENE);
    CREDO_AEQUALIS_I32(relatio.notae, ZEPHYRUM);
    CREDO_AEQUALIS_I32((i32)relatio.forma, (i32)IMAGO_FORMA_JPEG);
    CREDO_AEQUALIS_I32(relatio.versio, IMAGO_DECODIFICATOR_VERSIO);

    /* sine EOI */
    datum          = _copia(c, fons, 0);
    datum.mensura  -= II;
    CREDO_AEQUALIS_I32((i32)_decodere(c, datum, &imago, &relatio),
        (i32)IMAGO_STATUS_BENE);
    CREDO_VERUM((relatio.notae & IMAGO_NOTA_SINE_FINE) != ZEPHYRUM);
    CREDO_VERUM(memcmp(imago.pixela, pura.pixela,
        (size_t)(pura.latitudo * pura.altitudo * IV)) == ZEPHYRUM);

    /* C octeti post EOI */
    datum = _copia(c, fons, C);
    memset(datum.datum + datum.mensura, 0x5A, C);
    datum.mensura += C;
    CREDO_AEQUALIS_I32((i32)_decodere(c, datum, &imago, &relatio),
        (i32)IMAGO_STATUS_BENE);
    CREDO_VERUM((relatio.notae & IMAGO_NOTA_POST_FINEM) != ZEPHYRUM);

    /* III octeti errantes inter APP0 et DQT */
    datum  = _copia(c, fons, III);
    dqt    = _signum(fons, 0xDB);
    CREDO_NECESSE(dqt > ZEPHYRUM);
    memmove(datum.datum + dqt + III, datum.datum + dqt,
        (size_t)(fons.mensura - (i32)dqt));
    datum.datum[dqt]       = 0x12;
    datum.datum[dqt + I]   = 0x34;
    datum.datum[dqt + II]  = 0x56;
    datum.mensura          += III;
    CREDO_AEQUALIS_I32((i32)_decodere(c, datum, &imago, &relatio),
        (i32)IMAGO_STATUS_BENE);
    CREDO_VERUM((relatio.notae & IMAGO_NOTA_OCTETI_ERRANTES)
        != ZEPHYRUM);
    CREDO_AEQUALIS_I32(relatio.octeti_errantes, III);
    CREDO_VERUM(memcmp(imago.pixela, pura.pixela,
        (size_t)(pura.latitudo * pura.altitudo * IV)) == ZEPHYRUM);

    /* entropia in medio scansionis abscisa */
    datum          = _copia(c, fons, 0);
    sos            = _signum(fons, 0xDA);
    datum.mensura  = (i32)sos + (fons.mensura - (i32)sos) / II;
    CREDO_AEQUALIS_I32((i32)_decodere(c, datum, &imago, &relatio),
        (i32)IMAGO_STATUS_TRUNCATUM);
    CREDO_NIHIL(imago.pixela);
}


/* ==================================================
 * Index segmentorum contra oraculum Python
 * ================================================== */

interior vacuum
_segmenta_probare (
    CredoContextus* c)
{
           chorda tsv;
    ImagoOptiones optiones;
              i32 positus = 0;
        character via_prior[CCLVI];
     ImagoRelatio relatio;
              i32 index   = 0;
              i32 lineae  = 0;

    tsv = _legere(c, "segmenta", ".tsv");
    CREDO_NECESSE(tsv.mensura > ZEPHYRUM);
    memset(&optiones, ZEPHYRUM, magnitudo(optiones));
    optiones.segmenta  = VERUM;
    via_prior[0]       = '\0';

    dum (positus < tsv.mensura)
    {
        character via[CCLVI];
              i32 campi[III];
              i32 n = 0;
              i32 k;

        /* via */
        dum (   positus < tsv.mensura && tsv.datum[positus] != '\t'
             && n < (i32)CCLV)
        {
            via[n++] = (character)tsv.datum[positus++];
        }
        via[n] = '\0';
        positus++;
        per (k = 0; k < (i32)III; k++)
        {
            campi[k] = 0;
            dum (   positus < tsv.mensura && tsv.datum[positus] >= '0'
                 && tsv.datum[positus] <= '9')
            {
                campi[k] = campi[k] * X
                    + (i32)(tsv.datum[positus] - '0');
                positus++;
            }
            positus++;
        }
        lineae++;

        si (strcmp(via, via_prior) != ZEPHYRUM)
        {
            chorda datum;
             Imago imago;

            datum = filum_legere_totum(via, c->piscina);
            CREDO_NECESSE(datum.mensura > ZEPHYRUM);
            memset(&relatio, ZEPHYRUM, magnitudo(relatio));
            /* status non probatur: index etiam in recusatione impletur
             * (signa usque ad SOS primum ante iudicium) */
            (vacuum)imago_jpeg_decodere(datum.datum, (i32)datum.mensura,
                &optiones, c->piscina, &imago, &relatio);
            strcpy(via_prior, via);
            index = 0;
        }
        CREDO_NECESSE(index < relatio.segmenta_numerus);
        CREDO_AEQUALIS_I32(relatio.segmenta[index].genus, campi[0]);
        CREDO_AEQUALIS_I32(relatio.segmenta[index].positus, campi[I]);
        CREDO_AEQUALIS_I32(relatio.segmenta[index].longitudo,
            campi[II]);
        index++;
    }
    CREDO_AEQUALIS_I32(lineae, X);
}


/* ==================================================
 * Caput solum
 * ================================================== */

interior vacuum
_caput_probare (
    CredoContextus* c)
{
    /* mensurae omnium fixorum contra aurea djpeg; status pro T6 */
    constans character* tituli[] = {
        "gradus_1x1_q50", "gradus_2x2_q50", "gradus_2x1_q95_r1",
        "gradus_1x2_prog", "gradus_gray_prog", "gradus_sa",
        "gradus_separatus_r7b", "margines_1x1_q50", "margines_2x2_opt",
        "margines_gray_q95", "minima_1x17_2x2", "minima_17x1_1x2",
        NIHIL
    };
    ImagoOptiones optiones;
     ImagoRelatio relatio;
              i32 i;

    memset(&optiones, ZEPHYRUM, magnitudo(optiones));
    per (i = 0; tituli[i] != NIHIL; i++)
    {
        chorda  datum  = _legere(c, tituli[i], ".jpg");
           i32  lat    = 0;
           i32  alt    = 0;
            i8* aureum;

        aureum = _pnm_legere(c, _legere(c, tituli[i], ".pnm"), &lat,
            &alt);
        CREDO_NECESSE_NON_NIHIL(aureum);
        memset(&relatio, ZEPHYRUM, magnitudo(relatio));
        (vacuum)imago_jpeg_caput(datum.datum, (i32)datum.mensura,
            &optiones, &relatio);
        CREDO_AEQUALIS_I32(relatio.latitudo_plena, lat);
        CREDO_AEQUALIS_I32(relatio.altitudo_plena, alt);
        CREDO_AEQUALIS_I32((i32)relatio.forma, (i32)IMAGO_FORMA_JPEG);
        CREDO_NIHIL(relatio.segmenta);
    }

    /* sequentialia 4:4:4 et grisea: BENE; recusationes nominatae */
    memset(&relatio, ZEPHYRUM, magnitudo(relatio));
    CREDO_AEQUALIS_I32((i32)imago_jpeg_caput(
        _legere(c, "margines_1x1_q50", ".jpg").datum,
        (i32)_legere(c, "margines_1x1_q50", ".jpg").mensura, &optiones,
        &relatio), (i32)IMAGO_STATUS_BENE);
    CREDO_AEQUALIS_I32(relatio.latitudo, LXXV);
    CREDO_AEQUALIS_I32(relatio.altitudo, LIII);
    CREDO_AEQUALIS_I32((i32)imago_jpeg_caput(
        _legere(c, "recusatio_cmyk", ".jpg").datum,
        (i32)_legere(c, "recusatio_cmyk", ".jpg").mensura, &optiones,
        &relatio), (i32)IMAGO_STATUS_NON_SUSTENTATUM);
    CREDO_VERUM(_continet(relatio.causa, "componentes"));

    /* limites vocantis */
    optiones.latus_maximum = L;
    CREDO_AEQUALIS_I32((i32)imago_jpeg_caput(
        _legere(c, "margines_1x1_q50", ".jpg").datum,
        (i32)_legere(c, "margines_1x1_q50", ".jpg").mensura, &optiones,
        &relatio), (i32)IMAGO_STATUS_NIMIS_MAGNA);
    CREDO_AEQUALIS_I32(relatio.latitudo_plena, LXXV);

    /* truncatum ante SOF */
    optiones.latus_maximum = 0;
    CREDO_AEQUALIS_I32((i32)imago_jpeg_caput(
        _legere(c, "margines_1x1_q50", ".jpg").datum, XX, &optiones,
        &relatio), (i32)IMAGO_STATUS_TRUNCATUM);
}


hic_manens constans CredoSectio SECTIONES[] = {
    { "plena 4:4:4 et grisea", _plena_444_probare, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "recusationes", _recusationes_probare, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "impletio", _impletio_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "restitutio mala", _restitutio_mala_probare, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "notae", _notae_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "segmenta", _segmenta_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "caput", _caput_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("imago_jpeg", SECTIONES);
}
