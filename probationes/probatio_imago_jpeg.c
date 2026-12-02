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
#include "imago.h"
#include "friatio.h"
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


/* ==================================================
 * T7: subsampulatio, upsampling 'fancy', fasciae, repositorium
 * ================================================== */

interior vacuum
_tituli_probare (
         CredoContextus* c,
    constans character** tituli)
{
    i32 i;

    per (i = 0; tituli[i] != NIHIL; i++)
    {
        chorda datum = _legere(c, tituli[i], ".jpg");

        CREDO_NECESSE(datum.mensura > ZEPHYRUM);
        CREDO_VERUM(_aureo_aequalis(c, datum, tituli[i]));
    }
}

interior vacuum
_plena_deminuta_probare (
    CredoContextus* c)
{
    constans character* tituli[] = {
        "gradus_2x1_q50", "gradus_2x1_q50_r1", "gradus_2x1_q95",
        "gradus_2x1_q95_r1", "gradus_2x2_q50", "gradus_2x2_q50_r1",
        "gradus_2x2_q95", "gradus_2x2_q95_r1", "gradus_1x2_q50",
        "gradus_1x2_q50_r1", "gradus_1x2_q95", "gradus_1x2_q95_r1",
        "gradus_2x2_opt", "margines_2x1_q50", "margines_2x1_q50_r1",
        "margines_2x1_q95", "margines_2x1_q95_r1", "margines_2x2_q50",
        "margines_2x2_q50_r1", "margines_2x2_q95",
            "margines_2x2_q95_r1",
        "margines_1x2_q50", "margines_1x2_q50_r1", "margines_1x2_q95",
        "margines_1x2_q95_r1", "margines_2x2_opt", NIHIL
    };

    _tituli_probare(c, tituli);
}

/* Review Focus 1: chroma specimen unum, upsampling sine vicino */
interior vacuum
_minimae_probare (
    CredoContextus* c)
{
    constans character* tituli[] = {
        "minima_1x1_2x1", "minima_1x1_2x2", "minima_1x1_1x2",
        "minima_1x17_2x1", "minima_1x17_2x2", "minima_1x17_1x2",
        "minima_17x1_2x1", "minima_17x1_2x2", "minima_17x1_1x2", NIHIL
    };

    _tituli_probare(c, tituli);
}

/* Review Focus 2: scansio una per componentem (quadra ceil(cw/8),
 * non MCU impleta); restitutio VII quadrorum versum non dividens */
interior vacuum
_scansiones_separatae_probare (
    CredoContextus* c)
{
    constans character* tituli[] = {
        "gradus_separatus", "gradus_separatus_r7b",
            "margines_separatus",
        "margines_separatus_r7b", NIHIL
    };

    _tituli_probare(c, tituli);
}

interior vacuum
_adobe_rgb_probare (
    CredoContextus* c)
{
    constans character* tituli[] = { "gradus_rgb", NIHIL };

    _tituli_probare(c, tituli);
}

/* DHT omnia remota: tabulae Annex K suppositae (cjpeg sine -optimize
 * eas ipsas scribit), nota TABULAE_PRAEFINITAE */
interior vacuum
_tabulae_praefinitae_probare (
    CredoContextus* c)
{
    constans character* tituli[] = {
        "gradus_1x1_q50", "gradus_gray_q50", "margines_2x2_q95",
            NIHIL };
    i32 t;

    per (t = 0; tituli[t] != NIHIL; t++)
    {
              chorda fons;
              chorda datum;
               Imago imago;
               Imago pura;
        ImagoRelatio relatio;
                 i32 ex      = 0;
                 i32 i       = 0;
                 i32 remota  = 0;

        fons = _legere(c, tituli[t], ".jpg");
        CREDO_NECESSE(fons.mensura > ZEPHYRUM);
        CREDO_AEQUALIS_I32((i32)_decodere(c, fons, &pura, &relatio),
            (i32)IMAGO_STATUS_BENE);
        CREDO_AEQUALIS_I32(relatio.notae, ZEPHYRUM);

        /* segmenta DHT ante SOS omittere */
        datum = _copia(c, fons, 0);
        memcpy(datum.datum, fons.datum, II);
        ex  = II;
        i   = II;
        dum (i + III < fons.mensura)
        {
             i8 m = fons.datum[i + I];
            i32 longitudo = ((i32)fons.datum[i + II] << VIII)
                | (i32)fons.datum[i + III];

            si (m == 0xDA)
            {
                frange;
            }
            si (m == 0xC4)
            {
                remota++;
            }
            alioquin
            {
                memcpy(datum.datum + ex, fons.datum + i,
                    (size_t)(II + longitudo));
                ex += II + longitudo;
            }
            i += II + longitudo;
        }
        memcpy(datum.datum + ex, fons.datum + i, (size_t)(fons.mensura
            - i));
        datum.mensura = ex + fons.mensura - i;
        CREDO_VERUM(remota > 0);

        CREDO_AEQUALIS_I32((i32)_decodere(c, datum, &imago, &relatio),
            (i32)IMAGO_STATUS_BENE);
        CREDO_VERUM((relatio.notae & IMAGO_NOTA_TABULAE_PRAEFINITAE)
            != ZEPHYRUM);
        CREDO_NECESSE_NON_NIHIL(imago.pixela);
        CREDO_VERUM(memcmp(imago.pixela, pura.pixela,
            (size_t)(pura.latitudo * pura.altitudo * IV)) == ZEPHYRUM);
    }
}

/* fasciae concatenatae == decodificatio tota; altitudo 8 * vmax,
 * ultima brevis */
interior vacuum
_fasciae_probare (
    CredoContextus* c)
{
    constans character* tituli[] = {
        "margines_2x2_q50", "gradus_1x2_q95", "margines_1x1_q50_r1",
        NIHIL };
    constans i32 altitudines[] = { XVI, XVI, VIII };
             i32 t;

    per (t = 0; tituli[t] != NIHIL; t++)
    {
               chorda  datum;
                Imago  tota;
         ImagoRelatio  relatio;
        ImagoOptiones  optiones;
            ImagoJpeg* jpeg;
          ImagoFascia  fascia;
                  i32  linea = 0;

        datum = _legere(c, tituli[t], ".jpg");
        CREDO_AEQUALIS_I32((i32)_decodere(c, datum, &tota, &relatio),
            (i32)IMAGO_STATUS_BENE);
        CREDO_NECESSE_NON_NIHIL(tota.pixela);
        memset(&optiones, ZEPHYRUM, magnitudo(optiones));
        jpeg = imago_jpeg_aperire(datum.datum, (i32)datum.mensura,
            &optiones, c->piscina, &relatio);
        CREDO_NECESSE_NON_NIHIL(jpeg);
        dum (imago_jpeg_fascia(jpeg, &fascia))
        {
            CREDO_AEQUALIS_I32(fascia.linea_prima, linea);
            CREDO_AEQUALIS_I32(fascia.latitudo, tota.latitudo);
            CREDO_VERUM(fascia.lineae == altitudines[t]
                || linea + fascia.lineae == tota.altitudo);
            CREDO_VERUM(memcmp(fascia.pixela, tota.pixela
                + linea * tota.latitudo * IV, (size_t)(fascia.lineae
                * tota.latitudo * IV)) == ZEPHYRUM);
            linea += fascia.lineae;
        }
        CREDO_AEQUALIS_I32(linea, tota.altitudo);
        CREDO_AEQUALIS_I32((i32)relatio.status, (i32)IMAGO_STATUS_BENE);
    }
}

/* reposita.tsv: via, latitudo, altitudo, SHA-256 octetorum RGB djpeg */
interior b32
_reposita_linea (
    constans chorda  tsv,
                i32* positus,
          character* via,
                i32* latitudo,
                i32* altitudo,
          character* hex)
{
    i32 n = 0;
    i32 k;

    si (*positus >= tsv.mensura)
    {
        redde FALSUM;
    }
    dum (*positus < tsv.mensura && tsv.datum[*positus] != '\t')
    {
        via[n++] = (character)tsv.datum[(*positus)++];
    }
    via[n] = '\0';
    (*positus)++;
    per (k = 0; k < (i32)II; k++)
    {
        i32 v = 0;

        dum (tsv.datum[*positus] >= '0' && tsv.datum[*positus] <= '9')
        {
            v = v * X + (i32)(tsv.datum[(*positus)++] - '0');
        }
        (*positus)++;
        si (k == 0)
        {
            *latitudo = v;
        }
        alioquin
        {
            *altitudo = v;
        }
    }
    n = 0;
    dum (*positus < tsv.mensura && tsv.datum[*positus] != '\n')
    {
        hex[n++] = (character)tsv.datum[(*positus)++];
    }
    hex[n] = '\0';
    (*positus)++;
    redde VERUM;
}

interior vacuum
_reposita_probare (
    CredoContextus* c)
{
       chorda tsv;
          i32 positus = 0;
    character via[CCLVI];
    character hex[LXXX];
          i32 lat;
          i32 alt;
          i32 probata = 0;

    tsv = _legere(c, "reposita", ".tsv");
    CREDO_NECESSE(tsv.mensura > ZEPHYRUM);
    dum (_reposita_linea(tsv, &positus, via, &lat, &alt, hex))
    {
              chorda  datum;
               Imago  imago;
        ImagoRelatio  relatio;
                  i8  digestum[SHA256_DIGEST_MENSURA];
           character  noster[LXXX];
                  i8* rgb;
                 i32  n;
                 i32  i;

        datum = filum_legere_totum(via, c->piscina);
        CREDO_NECESSE(datum.mensura > ZEPHYRUM);
        CREDO_AEQUALIS_I32((i32)_decodere(c, datum, &imago, &relatio),
            (i32)IMAGO_STATUS_BENE);
        CREDO_AEQUALIS_I32(imago.latitudo, lat);
        CREDO_AEQUALIS_I32(imago.altitudo, alt);
        CREDO_NECESSE_NON_NIHIL(imago.pixela);
        n = lat * alt;
        rgb = (i8*)piscina_allocare(c->piscina,
            (memoriae_index)(n * III));
        per (i = 0; i < n; i++)
        {
            rgb[i * III]       = imago.pixela[i * IV];
            rgb[i * III + I]   = imago.pixela[i * IV + I];
            rgb[i * III + II]  = imago.pixela[i * IV + II];
        }
        sha256_friare(rgb, n * III, digestum);
        per (i = 0; i < SHA256_DIGEST_MENSURA; i++)
        {
            sprintf(noster + i * II, "%02x",
                (insignatus integer)digestum[i]);
        }
        si (strcmp(noster, hex) != ZEPHYRUM)
        {
            imprimere("  repositum discrepat: %s\n", via);
        }
        CREDO_VERUM(strcmp(noster, hex) == ZEPHYRUM);
        probata++;
    }
    CREDO_AEQUALIS_I32(probata, IV);
}

/* TEMPORARIUM (T12 delet): contra stb - differentia maxima et numerus
 * speciminum differentium mensurata et congelata */
interior vacuum
_stb_collatio_probare (
    CredoContextus* c)
{
    constans character* viae[] = {
        "probationes/fixa/quadrans/assumptio.jpg",
        "probationes/fixa/quadrans/christus_sculptus.jpg",
        "vindex-screenshot.jpg", "exaltation-of-the-cross.jpg", NIHIL };
    /* mensurata 2026-12-01 (T7), congelata: mensurata + 0 */
    constans i32 delta_maxima[]        = { III, III, III, III };
    constans i32 differentia_maxima[]  = { 75684, 45706, 98385,
        121462 };
             i32 v;

    per (v = 0; viae[v] != NIHIL; v++)
    {
              chorda datum;
        ImagoFructus stb;
               Imago nostra;
        ImagoRelatio relatio;
                 i32 i;
                 i32 n;
                 i32 delta        = 0;
                 i32 differentes  = 0;

        datum = filum_legere_totum(viae[v], c->piscina);
        CREDO_NECESSE(datum.mensura > ZEPHYRUM);
        stb = imago_caricare_ex_memoria(datum.datum, (i32)datum.mensura,
            c->piscina);
        CREDO_NECESSE(stb.successus);
        CREDO_AEQUALIS_I32((i32)_decodere(c, datum, &nostra, &relatio),
            (i32)IMAGO_STATUS_BENE);
        CREDO_NECESSE_NON_NIHIL(nostra.pixela);
        CREDO_AEQUALIS_I32(nostra.latitudo, stb.imago.latitudo);
        CREDO_AEQUALIS_I32(nostra.altitudo, stb.imago.altitudo);
        n = nostra.latitudo * nostra.altitudo * IV;
        per (i = 0; i < n; i++)
        {
            s32 d = (s32)nostra.pixela[i] - (s32)stb.imago.pixela[i];

            si (d != 0)
            {
                differentes++;
                si (d < 0)
                {
                    d = -d;
                }
                si ((i32)d > delta)
                {
                    delta = (i32)d;
                }
            }
        }
        imprimere("  stb %s: delta maxima %u, specimina differentia "
            "%u ex %u\n", viae[v], (insignatus integer)delta,
            (insignatus integer)differentes, (insignatus integer)n);
        CREDO_VERUM(delta <= delta_maxima[v]);
        CREDO_VERUM(differentes <= differentia_maxima[v]);
    }
}


/* ==================================================
 * T8: progressivus
 * ================================================== */

interior vacuum
_progressivus_probare (
    CredoContextus* c)
{
    constans character* tituli[] = {
        "gradus_1x1_prog", "gradus_2x1_prog", "gradus_2x2_prog",
        "gradus_1x2_prog", "gradus_gray_prog", "gradus_sa",
        "gradus_1x1_prog_r1", "gradus_2x2_prog_r1",
            "gradus_gray_prog_r1",
        "margines_1x1_prog", "margines_2x1_prog", "margines_2x2_prog",
        "margines_1x2_prog", "margines_gray_prog", "margines_sa",
        "margines_1x1_prog_r1", "margines_2x2_prog_r1",
        "margines_gray_prog_r1", NIHIL
    };

    _tituli_probare(c, tituli);
}

/* positus signi SOS numero n (I = primum); -1 si abest */
interior s32
_sos_numero (
    constans chorda datum,
                i32 n)
{
    i32 positus[CCLVI];
    i32 numerus;
    i32 k;
    i32 visa = 0;

    numerus = _signa_invenire(datum, positus, CCLVI);
    per (k = 0; k < numerus; k++)
    {
        si (datum.datum[positus[k] + I] == 0xDA && ++visa == n)
        {
            redde (s32)positus[k];
        }
    }
    redde -1;
}

/* octetos inserere in positu (copia cum spatio) */
interior chorda
_inserere (
         CredoContextus* c,
        constans chorda  fons,
                    i32  positus,
            constans i8* octeti,
                    i32  numerus)
{
    chorda datum = _copia(c, fons, numerus);

    memcpy(datum.datum + positus, octeti, (size_t)numerus);
    memcpy(datum.datum + positus + numerus, fons.datum + positus,
        (size_t)(fons.mensura - positus));
    datum.mensura = fons.mensura + numerus;
    redde datum;
}

interior vacuum
_progressivus_mali_probare (
    CredoContextus* c)
{
         chorda fons;
         chorda datum;
            s32 sos;
    constans i8 dri[VI] = { 0xFF, 0xDD, 0x00, 0x04, 0x00, 0x03 };

    /* refinitio DC ante scansionem DC primam (Ah II) */
    fons = _legere(c, "gradus_gray_prog", ".jpg");
    CREDO_NECESSE(fons.mensura > ZEPHYRUM);
    datum  = _copia(c, fons, 0);
    sos    = _sos_numero(datum, I);
    CREDO_NECESSE(sos > ZEPHYRUM);
    datum.datum[sos + VIII] = 0x21;
    CREDO_AEQUALIS_I32((i32)_status_fixi(c, datum, NIHIL),
        (i32)IMAGO_STATUS_CAPUT_MALUM);

    /* Ss > Se (scansio secunda 1-5 -> 6-5) */
    datum  = _copia(c, fons, 0);
    sos    = _sos_numero(datum, II);
    CREDO_NECESSE(sos > ZEPHYRUM);
    datum.datum[sos + VI] = VI;
    CREDO_AEQUALIS_I32((i32)_status_fixi(c, datum, NIHIL),
        (i32)IMAGO_STATUS_CAPUT_MALUM);

    /* scansio AC cum duobus componentibus (norma vetat) */
    fons = _legere(c, "gradus_2x2_prog", ".jpg");
    CREDO_NECESSE(fons.mensura > ZEPHYRUM);
    sos = _sos_numero(fons, III);
    CREDO_NECESSE(sos > ZEPHYRUM);
    {
        constans i8 componens[II] = { 0x02, 0x11 };

        /* post Cs/Td primum componentem alterum inserere, L et Ns
         * augere */
        datum = _inserere(c, fons, (i32)sos + VII, componens, II);
        datum.datum[sos + III] = (i8)(datum.datum[sos + III] + II);
        datum.datum[sos + IV] = II;
    }
    CREDO_AEQUALIS_I32((i32)_status_fixi(c, datum, NIHIL),
        (i32)IMAGO_STATUS_CAPUT_MALUM);

    /* cursus EOB trans restitutionem: DRI III quadrorum ante scansionem
     * AC 6-63 inserta - cursus EOB primus plura quadra tegit */
    fons  = _legere(c, "gradus_gray_prog", ".jpg");
    sos   = _sos_numero(fons, III);
    CREDO_NECESSE(sos > ZEPHYRUM);
    datum = _inserere(c, fons, (i32)sos, dri, VI);
    CREDO_AEQUALIS_I32((i32)_status_fixi(c, datum, NIHIL),
        (i32)IMAGO_STATUS_HUFFMAN_MALUM);
}

/* progressivus truncatus inter scansiones (T10, verritio truncationis):
 * sine EOI imago perfecta esse debet - coefficiens quisque cuiusque
 * componentis ad Al 0 perductus; aliter fluxus truncatus est (D9) et
 * pixela falsa darentur. Cum EOI scansiones paucae propositum
 * codificatoris sunt (libjpeg idem decodificat): accipitur. */
interior vacuum
_progressivus_truncatus_probare (
    CredoContextus* c)
{
    constans character* tituli[] = {
        "gradus_2x2_prog", "gradus_sa", "gradus_gray_prog", NIHIL };
    i32 t;

    per (t = 0; tituli[t] != NIHIL; t++)
    {
        chorda fons = _legere(c, tituli[t], ".jpg");
        chorda datum;
           i32 n;
           s32 sos;
           i32 truncata = 0;

        CREDO_NECESSE(fons.mensura > ZEPHYRUM);
        per (n = II; (sos = _sos_numero(fons, n)) > 0; n++)
        {
            datum          = _copia(c, fons, II);
            datum.mensura  = (i32)sos;
            si (_status_fixi(c, datum, NIHIL) == IMAGO_STATUS_TRUNCATUM)
            {
                truncata++;
            }
            /* cum EOI: propositum codificatoris */
            datum.datum[sos]      = 0xFF;
            datum.datum[sos + I]  = 0xD9;
            datum.mensura         = (i32)sos + II;
            CREDO_AEQUALIS_I32((i32)_status_fixi(c, datum, NIHIL),
                (i32)IMAGO_STATUS_BENE);
        }
        imprimere("  %s: %u scansiones, %u praefixa sine EOI "
            "truncata\n",
            tituli[t], (insignatus integer)(n - I),
            (insignatus integer)truncata);
        CREDO_VERUM(n > III);
        CREDO_AEQUALIS_I32(truncata, n - II);

        /* scansio ultima integra sine EOI: perfecta, accipitur */
        datum          = _copia(c, fons, 0);
        datum.mensura  = fons.mensura - II;
        CREDO_AEQUALIS_I32((i32)_status_fixi(c, datum, NIHIL),
            (i32)IMAGO_STATUS_BENE);
    }
}

/* fasciae == tota; apex piscinae post aperire = acervus coefficientium
 * + tabulae (dictus) */
interior vacuum
_progressivus_fasciae_probare (
    CredoContextus* c)
{
    constans character* tituli[] = {
        "gradus_2x2_prog", "margines_gray_prog", NIHIL };
    /* quadra MCU impleta: 2x2 96x64 -> Y 12x8, Cb/Cr 6x4; grisea 75x53
     * -> 10x7 */
    constans i32 quadra[] = { XII * VIII + II * VI * IV, X * VII };
             i32 t;

    per (t = 0; tituli[t] != NIHIL; t++)
    {
               chorda  datum;
                Imago  tota;
         ImagoRelatio  relatio;
        ImagoOptiones  optiones;
            ImagoJpeg* jpeg;
          ImagoFascia  fascia;
                  i32  linea = 0;
       memoriae_index  ante;
       memoriae_index  post;
       memoriae_index  acervus;

        datum = _legere(c, tituli[t], ".jpg");
        CREDO_AEQUALIS_I32((i32)_decodere(c, datum, &tota, &relatio),
            (i32)IMAGO_STATUS_BENE);
        CREDO_NECESSE_NON_NIHIL(tota.pixela);
        memset(&optiones, ZEPHYRUM, magnitudo(optiones));
        ante = piscina_summa_apex_usus(c->piscina);
        jpeg = imago_jpeg_aperire(datum.datum, (i32)datum.mensura,
            &optiones, c->piscina, &relatio);
        post = piscina_summa_apex_usus(c->piscina);
        CREDO_NECESSE_NON_NIHIL(jpeg);
        acervus = (memoriae_index)quadra[t] * LXIV * II;
        imprimere("  %s: apex post aperire %lu octeti, acervus "
            "coefficientium %lu\n", tituli[t], (insignatus longus)(post
            - ante), (insignatus longus)acervus);
        CREDO_VERUM(post - ante >= acervus);
        CREDO_VERUM(post - ante <= acervus + LXIV * MXXIV);
        dum (imago_jpeg_fascia(jpeg, &fascia))
        {
            CREDO_AEQUALIS_I32(fascia.linea_prima, linea);
            CREDO_VERUM(memcmp(fascia.pixela, tota.pixela
                + linea * tota.latitudo * IV, (size_t)(fascia.lineae
                * tota.latitudo * IV)) == ZEPHYRUM);
            linea += fascia.lineae;
        }
        CREDO_AEQUALIS_I32(linea, tota.altitudo);
        CREDO_AEQUALIS_I32((i32)relatio.status, (i32)IMAGO_STATUS_BENE);
    }
}


/* ==================================================
 * T9: scala 1/2, 1/4, 1/8 (spec D4)
 * ================================================== */

hic_manens constans character* constans FIXA_SEQUENTIALIA[] = {
    "gradus_1x1_opt", "gradus_1x1_q50", "gradus_1x1_q50_r1",
    "gradus_1x1_q95", "gradus_1x1_q95_r1", "gradus_1x2_q50",
    "gradus_1x2_q50_r1", "gradus_1x2_q95", "gradus_1x2_q95_r1",
    "gradus_2x1_q50", "gradus_2x1_q50_r1", "gradus_2x1_q95",
    "gradus_2x1_q95_r1", "gradus_2x2_opt", "gradus_2x2_q50",
    "gradus_2x2_q50_r1", "gradus_2x2_q95", "gradus_2x2_q95_r1",
    "gradus_gray_q50", "gradus_gray_q50_r1", "gradus_gray_q95",
    "gradus_gray_q95_r1", "gradus_rgb", "gradus_separatus",
    "gradus_separatus_r7b", "margines_1x1_opt", "margines_1x1_q50",
    "margines_1x1_q50_r1", "margines_1x1_q95", "margines_1x1_q95_r1",
    "margines_1x2_q50", "margines_1x2_q50_r1", "margines_1x2_q95",
    "margines_1x2_q95_r1", "margines_2x1_q50", "margines_2x1_q50_r1",
    "margines_2x1_q95", "margines_2x1_q95_r1", "margines_2x2_opt",
    "margines_2x2_q50", "margines_2x2_q50_r1", "margines_2x2_q95",
    "margines_2x2_q95_r1", "margines_gray_q50", "margines_gray_q50_r1",
    "margines_gray_q95", "margines_gray_q95_r1", "margines_separatus",
    "margines_separatus_r7b", "minima_17x1_1x1", "minima_17x1_1x2",
    "minima_17x1_2x1", "minima_17x1_2x2", "minima_17x1_gray",
    "minima_1x17_1x1", "minima_1x17_1x2", "minima_1x17_2x1",
    "minima_1x17_2x2", "minima_1x17_gray", "minima_1x1_1x1",
    "minima_1x1_1x2", "minima_1x1_2x1", "minima_1x1_2x2",
    "minima_1x1_gray", NIHIL
};

hic_manens constans character* constans FIXA_PROGRESSIVA[] = {
    "gradus_1x1_prog", "gradus_1x1_prog_r1", "gradus_1x2_prog",
    "gradus_2x1_prog", "gradus_2x2_prog", "gradus_2x2_prog_r1",
    "gradus_gray_prog", "gradus_gray_prog_r1", "gradus_sa",
    "margines_1x1_prog", "margines_1x1_prog_r1", "margines_1x2_prog",
    "margines_2x1_prog", "margines_2x2_prog", "margines_2x2_prog_r1",
    "margines_gray_prog", "margines_gray_prog_r1", "margines_sa", NIHIL
};

/* tolerantiae mensuratae 2026-12-01 et congelatae (T9; mensurata
 * + 0): per scalam II, IV, VIII; media in milesimis (summa |d| * 1000
 * / specimina RGB); maximum sequentialium et progressivorum.
 * ARCA (oraculum primum): contra nostram decodificationem plenam per
 * arcam exactam contractam - error solum ex frequentiis altis omissis
 * (D4), maximus in marginibus duris et strepitu. Delta 1/8 includit
 * vindex (49: textus acutus, pixela saturata). ALTERIUS (djpeg): IDCT
 * quadratam solam habet, ergo 4:2:2 et 4:4:0 ad scalam chroma minus
 * accurate dat quam nos (gradus_1x2 1/8: nos 0.57 contra arcam,
 * djpeg 10.6). */
hic_manens constans i32 ARCA_DELTA[III]   = { 79, 46, 49 };
hic_manens constans i32 ARCA_MEDIA[III]   = { 5165, 2599, 787 };
hic_manens constans i32 ALTERIUS_DELTA[III]  = { 105, 97, 27 };
hic_manens constans i32 ALTERIUS_MEDIA[III]  = { 5339, 3357, 1937 };

nomen structura {
    i32 delta;
    i64 summa;
    i64 specimina;
} Discrepantia;

interior ImagoStatus
_decodere_scala (
     CredoContextus* c,
    constans chorda  datum,
                i32  scala,
              Imago* imago,
       ImagoRelatio* relatio)
{
    ImagoOptiones optiones;

    memset(&optiones, ZEPHYRUM, magnitudo(optiones));
    optiones.scala = scala;
    memset(imago, ZEPHYRUM, magnitudo(*imago));
    memset(relatio, ZEPHYRUM, magnitudo(*relatio));
    redde imago_jpeg_decodere(datum.datum, (i32)datum.mensura,
        &optiones, c->piscina, imago, relatio);
}

/* imago plena per arcam s x s exactam contracta (arcae marginales
 * pixela sua mediant, rotunde) */
interior i8*
_arca (
         CredoContextus* c,
         constans Imago* plena,
                    i32  scala,
                    i32  latitudo,
                    i32  altitudo)
{
     i8* ex;
    i32  x;
    i32  y;
    i32  k;

    ex = (i8*)piscina_allocare(c->piscina, (memoriae_index)(latitudo
        * altitudo * IV));
    per (y = 0; y < altitudo; y++)
    {
        per (x = 0; x < latitudo; x++)
        {
            per (k = 0; k < (i32)IV; k++)
            {
                i32 summa  = 0;
                i32 n      = 0;
                i32 y_plena;
                i32 x_plena;

                per (y_plena = y * scala; y_plena < (y + I) * scala
                     && y_plena < plena->altitudo; y_plena++)
                {
                    per (x_plena = x * scala; x_plena < (x + I) * scala
                         && x_plena < plena->latitudo; x_plena++)
                    {
                        summa += (i32)plena->pixela[(y_plena
                            * plena->latitudo + x_plena) * IV + k];
                        n++;
                    }
                }
                ex[(y * latitudo + x) * IV + k] = (i8)((summa + n / II)
                    / n);
            }
        }
    }
    redde ex;
}

interior vacuum
_discrepantiam_addere (
      Discrepantia* d,
       constans i8* a,
       constans i8* b,
               i32  pixela)
{
    i32 i;
    i32 k;

    per (i = 0; i < pixela; i++)
    {
        per (k = 0; k < (i32)III; k++)
        {
            s32 v = (s32)a[i * IV + k] - (s32)b[i * IV + k];

            si (v < 0)
            {
                v = -v;
            }
            si ((i32)v > d->delta)
            {
                d->delta = (i32)v;
            }
            d->summa += (i64)v;
            d->specimina++;
        }
    }
}

interior i32
_media (
    constans Discrepantia* d)
{
    redde d->specimina == 0 ? 0 : (i32)(d->summa * M / d->specimina);
}

/* fixa ad scalas: mensurae == aurea djpeg; contra arcam et djpeg
 * discrepantiae per scalam */
interior vacuum
_scalas_probare (
                   CredoContextus* c,
    constans character* constans* tituli,
                              b32  tolerantias)
{
    constans i32 scalae[III] = { II, IV, VIII };
             i32 si_index;

    per (si_index = 0; si_index < (i32)III; si_index++)
    {
        Discrepantia arca;
        Discrepantia alterius;
                 i32 t;

        memset(&arca, ZEPHYRUM, magnitudo(arca));
        memset(&alterius, ZEPHYRUM, magnitudo(alterius));
        per (t = 0; tituli[t] != NIHIL; t++)
        {
                  chorda  datum;
                   Imago  plena;
                   Imago  reducta;
            ImagoRelatio  relatio;
               character  suffixum[XVI];
                      i8* aureum;
                     i32  lat  = 0;
                     i32  alt  = 0;
                     i32  s    = scalae[si_index];

            datum = _legere(c, tituli[t], ".jpg");
            CREDO_NECESSE(datum.mensura > ZEPHYRUM);
            sprintf(suffixum, "_s%u.pnm", (insignatus integer)s);
            aureum = _pnm_legere(c, _legere(c, tituli[t], suffixum),
                &lat,
                &alt);
            CREDO_NECESSE_NON_NIHIL(aureum);
            CREDO_AEQUALIS_I32((i32)_decodere_scala(c, datum, s,
                &reducta,
                &relatio), (i32)IMAGO_STATUS_BENE);
            CREDO_NECESSE_NON_NIHIL(reducta.pixela);
            CREDO_AEQUALIS_I32(reducta.latitudo, lat);
            CREDO_AEQUALIS_I32(reducta.altitudo, alt);
            CREDO_AEQUALIS_I32(relatio.latitudo, lat);
            si (reducta.latitudo != lat || reducta.altitudo != alt)
            {
                perge;
            }
            CREDO_AEQUALIS_I32((i32)_decodere(c, datum, &plena,
                &relatio),
                (i32)IMAGO_STATUS_BENE);
            CREDO_NECESSE_NON_NIHIL(plena.pixela);
            _discrepantiam_addere(&arca, reducta.pixela, _arca(c,
                &plena,
                s, lat, alt), lat * alt);
            _discrepantiam_addere(&alterius, reducta.pixela, aureum,
                lat * alt);
        }
        imprimere("  scala 1/%u: arca delta %u media %u/1000; djpeg "
            "delta %u media %u/1000\n",
            (insignatus integer)scalae[si_index],
            (insignatus integer)arca.delta,
            (insignatus integer)_media(&arca),
            (insignatus integer)alterius.delta,
            (insignatus integer)_media(&alterius));
        si (tolerantias)
        {
            CREDO_VERUM(arca.delta <= ARCA_DELTA[si_index]);
            CREDO_VERUM(_media(&arca) <= ARCA_MEDIA[si_index]);
            CREDO_VERUM(alterius.delta <= ALTERIUS_DELTA[si_index]);
            CREDO_VERUM(_media(&alterius) <= ALTERIUS_MEDIA[si_index]);
        }
    }
}

/* mensurae ad omnes scalas == aurea djpeg (ceil(w/s) x ceil(h/s)) */
interior vacuum
_dimensiones_titulorum (
                   CredoContextus* c,
    constans character* constans* tituli)
{
    constans i32 scalae[III] = { II, IV, VIII };
             i32 t;
             i32 si_index;

    per (t = 0; tituli[t] != NIHIL; t++)
    {
        per (si_index = 0; si_index < (i32)III; si_index++)
        {
                    chorda datum;
             ImagoOptiones optiones;
              ImagoRelatio relatio;
                 character suffixum[XVI];
                       i32 lat = 0;
                       i32 alt = 0;

            datum = _legere(c, tituli[t], ".jpg");
            sprintf(suffixum, "_s%u.pnm",
                (insignatus integer)scalae[si_index]);
            CREDO_NECESSE_NON_NIHIL(_pnm_legere(c, _legere(c, tituli[t],
                suffixum), &lat, &alt));
            memset(&optiones, ZEPHYRUM, magnitudo(optiones));
            optiones.scala = scalae[si_index];
            memset(&relatio, ZEPHYRUM, magnitudo(relatio));
            CREDO_AEQUALIS_I32((i32)imago_jpeg_caput(datum.datum,
                (i32)datum.mensura, &optiones, &relatio),
                (i32)IMAGO_STATUS_BENE);
            CREDO_AEQUALIS_I32(relatio.latitudo, lat);
            CREDO_AEQUALIS_I32(relatio.altitudo, alt);
        }
    }
}

interior vacuum
_scala_dimensiones_probare (
    CredoContextus* c)
{
    _dimensiones_titulorum(c, FIXA_SEQUENTIALIA);
    _dimensiones_titulorum(c, FIXA_PROGRESSIVA);
}

interior vacuum
_scala_arca_probare (
    CredoContextus* c)
{
    _scalas_probare(c, FIXA_SEQUENTIALIA, VERUM);
}

interior vacuum
_scala_progressivus_probare (
    CredoContextus* c)
{
            chorda  datum;
      ImagoRelatio  relatio;
     ImagoOptiones  optiones;
         ImagoJpeg* jpeg;
    memoriae_index  ante;
    memoriae_index  post;
    memoriae_index  acervus;

    _scalas_probare(c, FIXA_PROGRESSIVA, VERUM);

    /* acervus ad 1/8: gradus_2x2_prog (96x64, 4:2:0) - Y 12x8 quadra,
     * latus 1 (DC solum, II octeti) + larva VIII; Cb/Cr 6x4, latus II
     * (IV coefficientes, VIII octeti) + larva VIII */
    datum = _legere(c, "gradus_2x2_prog", ".jpg");
    memset(&optiones, ZEPHYRUM, magnitudo(optiones));
    optiones.scala  = VIII;
    ante            = piscina_summa_apex_usus(c->piscina);
    jpeg = imago_jpeg_aperire(datum.datum, (i32)datum.mensura,
        &optiones,
        c->piscina, &relatio);
    post = piscina_summa_apex_usus(c->piscina);
    CREDO_NECESSE_NON_NIHIL(jpeg);
    acervus = (memoriae_index)(XII * VIII) * (II + VIII)
        + (memoriae_index)(II * VI * IV) * (VIII + VIII);
    imprimere("  gradus_2x2_prog 1/8: apex post aperire %lu octeti, "
        "acervus %lu (plena scala 18432)\n", (insignatus longus)(post
        - ante), (insignatus longus)acervus);
    CREDO_VERUM(post - ante >= acervus);
    CREDO_VERUM(post - ante <= acervus + LXIV * MXXIV);
}

/* vindex 3794x2170 ad 1/8 = 475x272, intra tolerantiam primam */
interior vacuum
_scala_reposita_probare (
    CredoContextus* c)
{
          chorda datum;
           Imago plena;
           Imago reducta;
    ImagoRelatio relatio;
    Discrepantia d;

    datum = filum_legere_totum("vindex-screenshot.jpg", c->piscina);
    CREDO_NECESSE(datum.mensura > ZEPHYRUM);
    CREDO_AEQUALIS_I32((i32)_decodere_scala(c, datum, VIII, &reducta,
        &relatio), (i32)IMAGO_STATUS_BENE);
    CREDO_NECESSE_NON_NIHIL(reducta.pixela);
    CREDO_AEQUALIS_I32(reducta.latitudo, CDLXXV);
    CREDO_AEQUALIS_I32(reducta.altitudo, CCLXXII);
    CREDO_AEQUALIS_I32((i32)_decodere(c, datum, &plena, &relatio),
        (i32)IMAGO_STATUS_BENE);
    CREDO_NECESSE_NON_NIHIL(plena.pixela);
    memset(&d, ZEPHYRUM, magnitudo(d));
    _discrepantiam_addere(&d, reducta.pixela, _arca(c, &plena, VIII,
        CDLXXV, CCLXXII), CDLXXV * CCLXXII);
    imprimere("  vindex 1/8: arca delta %u media %u/1000\n",
        (insignatus integer)d.delta, (insignatus integer)_media(&d));
    CREDO_VERUM(d.delta <= ARCA_DELTA[II]);
    CREDO_VERUM(_media(&d) <= ARCA_MEDIA[II]);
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
    { "plena subsampulata", _plena_deminuta_probare, NIHIL, NIHIL,
        NIHIL, NIHIL },
    { "minimae", _minimae_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "scansiones separatae", _scansiones_separatae_probare, NIHIL,
        NIHIL, NIHIL, NIHIL },
    { "adobe rgb", _adobe_rgb_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "tabulae praefinitae", _tabulae_praefinitae_probare, NIHIL, NIHIL,
        NIHIL, NIHIL },
    { "fasciae", _fasciae_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "reposita", _reposita_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "stb collatio (temporaria)", _stb_collatio_probare, NIHIL, NIHIL,
        NIHIL, NIHIL },
    { "progressivus", _progressivus_probare, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "progressivus malus", _progressivus_mali_probare, NIHIL, NIHIL,
        NIHIL, NIHIL },
    { "progressivus fasciae", _progressivus_fasciae_probare, NIHIL,
        NIHIL, NIHIL, NIHIL },
    { "progressivus truncatus", _progressivus_truncatus_probare, NIHIL,
        NIHIL, NIHIL, NIHIL },
    { "scala dimensiones", _scala_dimensiones_probare, NIHIL, NIHIL,
        NIHIL, NIHIL },
    { "scala arca", _scala_arca_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "scala progressivus", _scala_progressivus_probare, NIHIL, NIHIL,
        NIHIL, NIHIL },
    { "scala reposita", _scala_reposita_probare, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("imago_jpeg", SECTIONES);
}
