/* probatio_imago_png_lector.c - decodificator PNG domus (imago T4)
 *
 * ORACULUM: magick (probationes/fixa/imago_png/generare.sh). Fixa a
 * fontes.py manu scripta (omne genus x profunditas x tRNS, formae
 * hostiles), duo per libpng (m_*); aureum = decodificatio magick,
 * octetus altus XVI bitorum. Scriptor et oraculum independentes.
 *
 * Severitas (spec D9): CRC omnis fragmenti, Adler, inflatio exacta;
 * fragmentum accessorium cum CRC malo omittitur cum nota.
 *
 * TEMPORARIUM: _stb_collatio_probare stb hodiernum contra lectorem
 * novum comparat; cum stb in T12 deletur.
 */
#include "latina.h"
#include "piscina.h"
#include "chorda.h"
#include "credo.h"
#include "filum.h"
#include "flatura.h"
#include "imago.h"
#include "imago_png.h"
#include "imago_png_lector.h"
#include <stdio.h>
#include <string.h>

#define VIA_FIXORUM "probationes/fixa/imago_png/"
#define LATITUDO_FIXI  XIII
#define ALTITUDO_FIXI  VII

#define GENUS_FRAGMENTI(a, b, c, d) \
    (((i32)(a) << XXIV) | ((i32)(b) << XVI) | ((i32)(c) << VIII) \
     | (i32)(d))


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

/* copia mutabilis fixi (venena in loco ponuntur) */
interior chorda
_copia (
     CredoContextus* c,
    constans chorda  fons)
{
    chorda copia;

    copia.mensura = fons.mensura;
    copia.datum   = (i8*)piscina_allocare(c->piscina,
        (memoriae_index)(fons.mensura + XVI));
    memcpy(copia.datum, fons.datum, (size_t)fons.mensura);
    redde copia;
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
    redde imago_png_lector_decodere(datum.datum, (i32)datum.mensura,
        &optiones, c->piscina, imago, relatio);
}

/* positus fragmenti (campi longitudinis) generis dati; -1 si abest */
interior s32
_fragmentum_invenire (
       constans chorda  datum,
    constans character* genus)
{
    i32 positus = VIII;

    dum (positus + XII <= datum.mensura)
    {
        i32 longitudo;

        longitudo = ((i32)datum.datum[positus] << XXIV)
            | ((i32)datum.datum[positus + I] << XVI)
            | ((i32)datum.datum[positus + II] << VIII)
            | (i32)datum.datum[positus + III];
        si (memcmp(datum.datum + positus + IV, genus, IV) == ZEPHYRUM)
        {
            redde (s32)positus;
        }
        positus += XII + longitudo;
    }
    redde -1;
}

interior i32
_longitudo_fragmenti (
    constans chorda datum,
                i32 positus)
{
    redde ((i32)datum.datum[positus] << XXIV)
        | ((i32)datum.datum[positus + I] << XVI)
        | ((i32)datum.datum[positus + II] << VIII)
        | (i32)datum.datum[positus + III];
}

/* unum bitum in CRC fragmenti vertere */
interior vacuum
_crc_venenare (
    chorda datum,
       i32 positus)
{
    i32 finis;

    finis = positus + VIII + _longitudo_fragmenti(datum, positus);
    datum.datum[finis + III] = (i8)(datum.datum[finis + III] ^ 0x01);
}

/* CRC fragmenti recomputare (post mutationem oneris) */
interior vacuum
_crc_reficere (
    chorda datum,
       i32 positus)
{
    i32 longitudo;
    i32 crc;
    i32 finis;

    longitudo = _longitudo_fragmenti(datum, positus);
    crc = flatura_crc32(datum.datum + positus + IV, longitudo + IV);
    finis = positus + VIII + longitudo;
    datum.datum[finis] = (i8)((crc >> XXIV) & 0xFF);
    datum.datum[finis + I] = (i8)((crc >> XVI) & 0xFF);
    datum.datum[finis + II] = (i8)((crc >> VIII) & 0xFF);
    datum.datum[finis + III] = (i8)(crc & 0xFF);
}

/* decodere et cum aureo (titulus.rgba) comparare */
interior b32
_aureo_aequalis (
         CredoContextus* c,
        constans chorda  datum,
     constans character* aureum)
{
           Imago imago;
    ImagoRelatio relatio;
     ImagoStatus status;
          chorda exspectata;

    status      = _decodere(c, datum, &imago, &relatio);
    exspectata  = _legere(c, aureum, ".rgba");
    si (   status             != IMAGO_STATUS_BENE
        || imago.latitudo     != LATITUDO_FIXI
        || imago.altitudo     != ALTITUDO_FIXI
        || exspectata.mensura != LATITUDO_FIXI * ALTITUDO_FIXI * IV
        || memcmp(imago.pixela, exspectata.datum,
               (size_t)exspectata.mensura) != ZEPHYRUM)
    {
        imprimere("  discrepat: %s (status %s)\n", aureum,
            imago_status_titulus(status));
        redde FALSUM;
    }
    redde VERUM;
}

interior ImagoStatus
_status_fixi (
         CredoContextus* c,
     constans character* titulus)
{
           Imago imago;
    ImagoRelatio relatio;

    redde _decodere(c, _legere(c, titulus, ".png"), &imago, &relatio);
}


/* ==================================================
 * Matrix: omne genus x profunditas == aureum
 * ================================================== */

interior vacuum
_matrix_probare (
    CredoContextus* c)
{
    constans character* tituli[] = {
        "g1", "g2", "g4", "g8", "g16", "g2_trns", "g8_trns",
        "g16_trns", "rgb8", "rgb16", "rgb8_trns", "rgb16_trns", "p1",
        "p2", "p4", "p8", "p2_trns", "p8_trns", "ga8", "ga16", "rgba8",
        "rgba16", "m_rgba8", "m_p8", NIHIL
    };
    i32 i;

    per (i = ZEPHYRUM; tituli[i] != NIHIL; i++)
    {
        chorda datum = _legere(c, tituli[i], ".png");

        CREDO_NECESSE(datum.mensura > ZEPHYRUM);
        CREDO_VERUM(_aureo_aequalis(c, datum, tituli[i]));
    }
}


/* ==================================================
 * CRC: critica recusantur, accessoria omittuntur
 * ================================================== */

interior vacuum
_crc_probare (
    CredoContextus* c)
{
          chorda fons;
          chorda datum;
           Imago imago;
    ImagoRelatio relatio;
             s32 positus;

    fons = _legere(c, "rgb8", ".png");
    CREDO_NECESSE(fons.mensura > ZEPHYRUM);

    datum = _copia(c, fons);
    _crc_venenare(datum, (i32)_fragmentum_invenire(datum, "IHDR"));
    CREDO_AEQUALIS_I32((i32)_decodere(c, datum, &imago, &relatio),
        (i32)IMAGO_STATUS_CRC_MALUM);
    CREDO_NIHIL(imago.pixela);

    datum = _copia(c, fons);
    _crc_venenare(datum, (i32)_fragmentum_invenire(datum, "IDAT"));
    CREDO_AEQUALIS_I32((i32)_decodere(c, datum, &imago, &relatio),
        (i32)IMAGO_STATUS_CRC_MALUM);

    /* CRC IEND fixum: AE 42 60 82 */
    datum    = _copia(c, fons);
    positus  = _fragmentum_invenire(datum, "IEND");
    CREDO_NECESSE(positus > ZEPHYRUM);
    CREDO_AEQUALIS_I32(((i32)datum.datum[positus + VIII] << XXIV)
        | ((i32)datum.datum[positus + IX] << XVI)
        | ((i32)datum.datum[positus + X] << VIII)
        | (i32)datum.datum[positus + XI], (i32)0xAE426082);
    _crc_venenare(datum, (i32)positus);
    CREDO_AEQUALIS_I32((i32)_decodere(c, datum, &imago, &relatio),
        (i32)IMAGO_STATUS_CRC_MALUM);

    /* tEXt accessorium: omittitur, imago integra, nota */
    datum = _copia(c, _legere(c, "h_segmenta", ".png"));
    _crc_venenare(datum, (i32)_fragmentum_invenire(datum, "tEXt"));
    CREDO_AEQUALIS_I32((i32)_decodere(c, datum, &imago, &relatio),
        (i32)IMAGO_STATUS_BENE);
    CREDO_VERUM((relatio.notae & IMAGO_NOTA_CRC_ACCESSORII)
        != ZEPHYRUM);
    CREDO_VERUM(_aureo_aequalis(c, datum, "rgb8"));
}


/* ==================================================
 * Adler et inflatio exacta
 * ================================================== */

interior vacuum
_adler_probare (
    CredoContextus* c)
{
          chorda datum;
           Imago imago;
    ImagoRelatio relatio;
             s32 positus;
             i32 finis;

    datum    = _copia(c, _legere(c, "rgb8", ".png"));
    positus  = _fragmentum_invenire(datum, "IDAT");
    CREDO_NECESSE(positus > ZEPHYRUM);
    /* octetus ultimus oneris = octetus ultimus Adler */
    finis = (i32)positus + VIII + _longitudo_fragmenti(datum,
        (i32)positus) - I;
    datum.datum[finis] = (i8)(datum.datum[finis] ^ 0x04);
    _crc_reficere(datum, (i32)positus);
    CREDO_AEQUALIS_I32((i32)_decodere(c, datum, &imago, &relatio),
        (i32)IMAGO_STATUS_ADLER_MALUM);
    CREDO_NIHIL(imago.pixela);
}

interior vacuum
_inflatio_probare (
    CredoContextus* c)
{
    CREDO_AEQUALIS_I32((i32)_status_fixi(c, "h_nimis"),
        (i32)IMAGO_STATUS_NIMIS_DATORUM);
    CREDO_AEQUALIS_I32((i32)_status_fixi(c, "h_brevis"),
        (i32)IMAGO_STATUS_TRUNCATUM);
}


/* ==================================================
 * Capita: quodque nomine recusatum
 * ================================================== */

interior vacuum
_capitis_probare (
    CredoContextus* c)
{
           chorda datum;
            Imago imago;
     ImagoRelatio relatio;
    ImagoOptiones optiones;

    datum = _legere(c, "h_criticum", ".png");
    CREDO_AEQUALIS_I32((i32)_decodere(c, datum, &imago, &relatio),
        (i32)IMAGO_STATUS_NON_SUSTENTATUM);
    CREDO_NECESSE_NON_NIHIL(relatio.causa);
    CREDO_VERUM(relatio.causa[0] != '\0');

    CREDO_VERUM(_aureo_aequalis(c, _legere(c, "h_accessorium", ".png"),
        "rgb8"));
    CREDO_AEQUALIS_I32((i32)_status_fixi(c, "h_p16"),
        (i32)IMAGO_STATUS_CAPUT_MALUM);
    CREDO_AEQUALIS_I32((i32)_status_fixi(c, "h_genus5"),
        (i32)IMAGO_STATUS_CAPUT_MALUM);
    CREDO_AEQUALIS_I32((i32)_status_fixi(c, "h_lat0"),
        (i32)IMAGO_STATUS_CAPUT_MALUM);
    CREDO_AEQUALIS_I32((i32)_status_fixi(c, "h_idat_primum"),
        (i32)IMAGO_STATUS_CAPUT_MALUM);
    CREDO_AEQUALIS_I32((i32)_status_fixi(c, "h_filtrum5"),
        (i32)IMAGO_STATUS_DATUM_MALUM);

    /* methodus intexturae II ignota (0 planum, I Adam7): CRC
     * recomputatus, caput malum */
    datum = _copia(c, _legere(c, "rgb8", ".png"));
    datum.datum[VIII + VIII + XII] = (i8)II;
    _crc_reficere(datum, VIII);
    CREDO_AEQUALIS_I32((i32)_decodere(c, datum, &imago, &relatio),
        (i32)IMAGO_STATUS_CAPUT_MALUM);

    /* signum non PNG */
    datum           = _copia(c, _legere(c, "rgb8", ".png"));
    datum.datum[I]  = (i8)'Q';
    CREDO_AEQUALIS_I32((i32)_decodere(c, datum, &imago, &relatio),
        (i32)IMAGO_STATUS_FORMA_IGNOTA);

    /* scala II: solum JPEG */
    memset(&optiones, ZEPHYRUM, magnitudo(optiones));
    optiones.scala  = II;
    datum           = _legere(c, "rgb8", ".png");
    CREDO_AEQUALIS_I32((i32)imago_png_lector_decodere(datum.datum,
        (i32)datum.mensura, &optiones, c->piscina, &imago, &relatio),
        (i32)IMAGO_STATUS_NON_SUSTENTATUM);
}


/* ==================================================
 * Tabula colorum (Review Focus 4)
 * ================================================== */

interior vacuum
_tabula_colorum_probare (
    CredoContextus* c)
{
    CREDO_AEQUALIS_I32((i32)_status_fixi(c, "h_index"),
        (i32)IMAGO_STATUS_DATUM_MALUM);
    CREDO_AEQUALIS_I32((i32)_status_fixi(c, "h_trns_longa"),
        (i32)IMAGO_STATUS_CAPUT_MALUM);
    /* PLTE in genere 2 suggestio est, neglegitur */
    CREDO_VERUM(_aureo_aequalis(c, _legere(c, "h_plte_rgb", ".png"),
        "rgb8"));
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
    ImagoRelatio relatio;

    fons = _legere(c, "rgb8", ".png");
    CREDO_NECESSE(fons.mensura > ZEPHYRUM);

    /* octeti post IEND */
    datum = _copia(c, fons);
    memcpy(datum.datum + datum.mensura, "post!", V);
    datum.mensura += V;
    CREDO_AEQUALIS_I32((i32)_decodere(c, datum, &imago, &relatio),
        (i32)IMAGO_STATUS_BENE);
    CREDO_VERUM((relatio.notae & IMAGO_NOTA_POST_FINEM) != ZEPHYRUM);
    CREDO_VERUM(_aureo_aequalis(c, datum, "rgb8"));

    /* sine IEND, IDAT integrum */
    datum          = _copia(c, fons);
    datum.mensura  -= XII;
    CREDO_AEQUALIS_I32((i32)_decodere(c, datum, &imago, &relatio),
        (i32)IMAGO_STATUS_BENE);
    CREDO_VERUM((relatio.notae & IMAGO_NOTA_SINE_FINE) != ZEPHYRUM);
    CREDO_VERUM(_aureo_aequalis(c, datum, "rgb8"));

    /* truncatum in medio IDAT: non nota, recusatio */
    datum          = _copia(c, fons);
    datum.mensura  = (i32)_fragmentum_invenire(fons, "IDAT") + XX;
    CREDO_AEQUALIS_I32((i32)_decodere(c, datum, &imago, &relatio),
        (i32)IMAGO_STATUS_TRUNCATUM);

    /* fixum purum: nullae notae */
    CREDO_AEQUALIS_I32((i32)_decodere(c, fons, &imago, &relatio),
        (i32)IMAGO_STATUS_BENE);
    CREDO_AEQUALIS_I32(relatio.notae, ZEPHYRUM);
    CREDO_AEQUALIS_I32(relatio.versio, IMAGO_DECODIFICATOR_VERSIO);
    CREDO_AEQUALIS_I32((i32)relatio.forma, (i32)IMAGO_FORMA_PNG);
}


/* ==================================================
 * Index segmentorum
 * ================================================== */

interior vacuum
_segmenta_probare (
    CredoContextus* c)
{
    /* ordo et longitudines ut fontes.py scribit (ante IDAT) */
    constans character* genera[] = {
        "iCCP", "eXIf", "gAMA", "sRGB", "cICP", "tEXt", "iTXt" };
     constans i32 longitudines[] = { 20, X, IV, I, IV, XI, XVIII };
           chorda datum;
            Imago imago;
     ImagoRelatio relatio;
    ImagoOptiones optiones;
              i32 positus;
              i32 k;

    datum = _legere(c, "h_segmenta", ".png");
    memset(&optiones, ZEPHYRUM, magnitudo(optiones));
    optiones.segmenta = VERUM;
    memset(&relatio, ZEPHYRUM, magnitudo(relatio));
    CREDO_AEQUALIS_I32((i32)imago_png_lector_decodere(datum.datum,
        (i32)datum.mensura, &optiones, c->piscina, &imago, &relatio),
        (i32)IMAGO_STATUS_BENE);
    CREDO_AEQUALIS_I32(relatio.segmenta_numerus, VII);
    CREDO_NECESSE_NON_NIHIL(relatio.segmenta);

    /* signum VIII + IHDR (XII + XIII) = XXXIII; onus post VIII */
    positus = XXXIII;
    per (k = ZEPHYRUM; k < (i32)VII; k++)
    {
        constans character* g = genera[k];

        CREDO_AEQUALIS_I32(relatio.segmenta[k].genus,
            GENUS_FRAGMENTI(g[0], g[1], g[2], g[3]));
        CREDO_AEQUALIS_I32(relatio.segmenta[k].positus, positus + VIII);
        CREDO_AEQUALIS_I32(relatio.segmenta[k].longitudo,
            longitudines[k]);
        positus += XII + longitudines[k];
    }

    /* sine optione: NIHIL */
    CREDO_AEQUALIS_I32((i32)_decodere(c, datum, &imago, &relatio),
        (i32)IMAGO_STATUS_BENE);
    CREDO_NIHIL(relatio.segmenta);
    CREDO_AEQUALIS_I32(relatio.segmenta_numerus, ZEPHYRUM);
}


/* ==================================================
 * Fasciae
 * ================================================== */

interior vacuum
_fasciae_probare (
    CredoContextus* c)
{
            Imago  fons;
            Imago  tota;
       PngFructus  png;
     ImagoRelatio  relatio;
    ImagoOptiones  optiones;
   ImagoPngLector* lector;
      ImagoFascia  fascia;
              i32 x, y;
              i32 linea_exspectata;
              i32 numerus;

    /* XXXVII x LIII: fasciae 0, 16, 32, 48 (ultima V versuum) */
    fons.latitudo = XXXVII;
    fons.altitudo = LIII;
    fons.pixela = (i8*)piscina_allocare(c->piscina,
        (memoriae_index)(XXXVII * LIII * IV));
    per (y = ZEPHYRUM; y < (i32)LIII; y++)
    {
        per (x = ZEPHYRUM; x < (i32)XXXVII; x++)
        {
            i8* p = fons.pixela + (y * (i32)XXXVII + x) * (i32)IV;

            p[0] = (i8)(x * VII);
            p[1] = (i8)(y * V);
            p[2] = (i8)((x * y) & 0xFF);
            p[3] = (i8)(CCLV - x);
        }
    }
    png = imago_png_codificare(&fons, c->piscina);
    CREDO_NECESSE(png.successus);

    memset(&optiones, ZEPHYRUM, magnitudo(optiones));
    memset(&relatio, ZEPHYRUM, magnitudo(relatio));
    CREDO_AEQUALIS_I32((i32)imago_png_lector_decodere(png.datum,
        png.mensura, &optiones, c->piscina, &tota, &relatio),
        (i32)IMAGO_STATUS_BENE);
    CREDO_VERUM(memcmp(tota.pixela, fons.pixela,
        (size_t)(XXXVII * LIII * IV)) == ZEPHYRUM);

    lector = imago_png_lector_aperire(png.datum, png.mensura, &optiones,
        c->piscina, &relatio);
    CREDO_NECESSE_NON_NIHIL(lector);
    linea_exspectata  = ZEPHYRUM;
    numerus           = ZEPHYRUM;
    dum (imago_png_lector_fascia(lector, &fascia))
    {
        CREDO_AEQUALIS_I32(fascia.linea_prima, linea_exspectata);
        CREDO_AEQUALIS_I32(fascia.latitudo, (i32)XXXVII);
        CREDO_VERUM(fascia.lineae >= I && fascia.lineae <= XVI);
        CREDO_VERUM(memcmp(fascia.pixela, fons.pixela
            + linea_exspectata * (i32)XXXVII * (i32)IV,
            (size_t)(fascia.lineae * (i32)XXXVII * (i32)IV))
                == ZEPHYRUM);
        linea_exspectata += fascia.lineae;
        numerus++;
    }
    CREDO_AEQUALIS_I32(linea_exspectata, (i32)LIII);
    CREDO_AEQUALIS_I32(numerus, IV);
    CREDO_AEQUALIS_I32((i32)relatio.status, (i32)IMAGO_STATUS_BENE);
    /* post finem: FALSUM iterum */
    CREDO_FALSUM(imago_png_lector_fascia(lector, &fascia));
}


/* ==================================================
 * Caput solum
 * ================================================== */

interior vacuum
_caput_probare (
    CredoContextus* c)
{
           chorda datum;
     ImagoRelatio relatio;
    ImagoOptiones optiones;

    datum = _legere(c, "rgb8", ".png");
    memset(&optiones, ZEPHYRUM, magnitudo(optiones));
    memset(&relatio, ZEPHYRUM, magnitudo(relatio));
    CREDO_AEQUALIS_I32((i32)imago_png_lector_caput(datum.datum,
        (i32)datum.mensura, &optiones, &relatio),
        (i32)IMAGO_STATUS_BENE);
    CREDO_AEQUALIS_I32(relatio.latitudo, LATITUDO_FIXI);
    CREDO_AEQUALIS_I32(relatio.altitudo, ALTITUDO_FIXI);
    CREDO_AEQUALIS_I32(relatio.latitudo_plena, LATITUDO_FIXI);
    CREDO_AEQUALIS_I32((i32)relatio.forma, (i32)IMAGO_FORMA_PNG);
    CREDO_NIHIL(relatio.segmenta);

    /* limites vocantis: mensurae tamen redduntur */
    optiones.latus_maximum = X;
    CREDO_AEQUALIS_I32((i32)imago_png_lector_caput(datum.datum,
        (i32)datum.mensura, &optiones, &relatio),
        (i32)IMAGO_STATUS_NIMIS_MAGNA);
    CREDO_AEQUALIS_I32(relatio.latitudo_plena, LATITUDO_FIXI);
    optiones.latus_maximum = ZEPHYRUM;
    optiones.pixela_maxima = XC;
    CREDO_AEQUALIS_I32((i32)imago_png_lector_caput(datum.datum,
        (i32)datum.mensura, &optiones, &relatio),
        (i32)IMAGO_STATUS_NIMIS_MAGNA);
    optiones.pixela_maxima = XCI;
    CREDO_AEQUALIS_I32((i32)imago_png_lector_caput(datum.datum,
        (i32)datum.mensura, &optiones, &relatio),
        (i32)IMAGO_STATUS_BENE);

    datum = _legere(c, "h_lat0", ".png");
    CREDO_AEQUALIS_I32((i32)imago_png_lector_caput(datum.datum,
        (i32)datum.mensura, &optiones, &relatio),
        (i32)IMAGO_STATUS_CAPUT_MALUM);
    CREDO_AEQUALIS_I32((i32)imago_png_lector_caput(datum.datum, XX,
        &optiones, &relatio), (i32)IMAGO_STATUS_TRUNCATUM);
}


/* ==================================================
 * stb hodiernum (TEMPORARIUM, T12 delet)
 * ================================================== */

interior vacuum
_stb_collatio_probare (
    CredoContextus* c)
{
    constans character* viae[] = {
        "apps/pictor/icon.png",
        "briar/icon/app-icon-transparent.png",
        "probationes/fixa/exemplaria/lapis_600.png",
        "probationes/fixa/exemplaria/pratum_600.png",
        "probationes/fixa/icones/fons_256.png",
        "probationes/fixa/icones/sips_16.png",
        "probationes/pictor/specimina/mandata_prima.png",
        "probationes/pictor/specimina/pictor_prima.png",
        NIHIL
    };
    i32 i;

    per (i = ZEPHYRUM; viae[i] != NIHIL; i++)
    {
              chorda datum;
        ImagoFructus stb;
               Imago nostra;
        ImagoRelatio relatio;
         ImagoStatus status;

        datum = filum_legere_totum(viae[i], c->piscina);
        CREDO_NECESSE(datum.mensura > ZEPHYRUM);
        stb = imago_caricare_ex_memoria(datum.datum, (i32)datum.mensura,
            c->piscina);
        CREDO_NECESSE(stb.successus);
        status = _decodere(c, datum, &nostra, &relatio);
        si (   status          != IMAGO_STATUS_BENE
            || nostra.latitudo != stb.imago.latitudo
            || nostra.altitudo != stb.imago.altitudo
            || memcmp(nostra.pixela, stb.imago.pixela,
                   (size_t)(nostra.latitudo * nostra.altitudo * IV))
               != ZEPHYRUM)
        {
            imprimere("  stb discrepat: %s (status %s)\n", viae[i],
                imago_status_titulus(status));
            CREDO_VERUM(FALSUM);
        }
    }
}


/* ==================================================
 * Adam7 (T5)
 * ================================================== */

/* omne fixum matricis intertextum == aureum gemini plani */
interior vacuum
_adam7_probare (
    CredoContextus* c)
{
    constans character* tituli[] = {
        "g1", "g2", "g4", "g8", "g16", "g2_trns", "g8_trns",
        "g16_trns", "rgb8", "rgb16", "rgb8_trns", "rgb16_trns", "p1",
        "p2", "p4", "p8", "p2_trns", "p8_trns", "ga8", "ga16", "rgba8",
        "rgba16", "m_rgba8", "m_p8", NIHIL
    };
    i32 i;

    per (i = ZEPHYRUM; tituli[i] != NIHIL; i++)
    {
        character titulus_i[LXIV];
           chorda datum;

        sprintf(titulus_i, "%s_i", tituli[i]);
        datum = _legere(c, titulus_i, ".png");
        CREDO_NECESSE(datum.mensura > ZEPHYRUM);
        /* octetus intexturae re vera I */
        CREDO_AEQUALIS_I32((i32)datum.datum[XXVIII], I);
        CREDO_VERUM(_aureo_aequalis(c, datum, tituli[i]));
    }
}

/* minimae (Review Focus 1): transitus sine pixelis nullos octetos
 * ferunt; aureum proprium (magick) */
interior vacuum
_adam7_minimae_probare (
    CredoContextus* c)
{
    constans character* tituli[] = {
        "a1x1", "a3x2", "a1x9", "a3x2_g1", NIHIL };
    constans i32 latitudines[] = { I, III, I, III };
    constans i32 altitudines[] = { I, II, IX, II };
             i32 i;

    per (i = ZEPHYRUM; tituli[i] != NIHIL; i++)
    {
                chorda datum;
                chorda aureum;
                 Imago imago;
          ImagoRelatio relatio;

        datum   = _legere(c, tituli[i], ".png");
        aureum  = _legere(c, tituli[i], ".rgba");
        CREDO_NECESSE(datum.mensura > ZEPHYRUM);
        CREDO_AEQUALIS_I32((i32)_decodere(c, datum, &imago, &relatio),
            (i32)IMAGO_STATUS_BENE);
        CREDO_AEQUALIS_I32(imago.latitudo, latitudines[i]);
        CREDO_AEQUALIS_I32(imago.altitudo, altitudines[i]);
        CREDO_AEQUALIS_I32(aureum.mensura,
            latitudines[i] * altitudines[i] * IV);
        CREDO_NECESSE_NON_NIHIL(imago.pixela);
        CREDO_VERUM(memcmp(imago.pixela, aureum.datum,
            (size_t)aureum.mensura) == ZEPHYRUM);
    }
}

/* intertextum: fascia una, imago tota */
interior vacuum
_adam7_fasciae_probare (
    CredoContextus* c)
{
            chorda  datum;
            chorda  aureum;
      ImagoRelatio  relatio;
     ImagoOptiones  optiones;
    ImagoPngLector* lector;
       ImagoFascia  fascia;

    datum   = _legere(c, "rgba8_i", ".png");
    aureum  = _legere(c, "rgba8", ".rgba");
    memset(&optiones, ZEPHYRUM, magnitudo(optiones));
    lector = imago_png_lector_aperire(datum.datum, (i32)datum.mensura,
        &optiones, c->piscina, &relatio);
    CREDO_NECESSE_NON_NIHIL(lector);
    CREDO_VERUM(imago_png_lector_fascia(lector, &fascia));
    CREDO_AEQUALIS_I32(fascia.linea_prima, ZEPHYRUM);
    CREDO_AEQUALIS_I32(fascia.lineae, ALTITUDO_FIXI);
    CREDO_AEQUALIS_I32(fascia.latitudo, LATITUDO_FIXI);
    CREDO_VERUM(memcmp(fascia.pixela, aureum.datum,
        (size_t)aureum.mensura) == ZEPHYRUM);
    CREDO_FALSUM(imago_png_lector_fascia(lector, &fascia));
    CREDO_AEQUALIS_I32((i32)relatio.status, (i32)IMAGO_STATUS_BENE);
}


/* ==================================================
 * Reditus cum imago_png_codificare (spec V.2)
 * ================================================== */

interior vacuum
_reditus_probare (
    CredoContextus* c)
{
    /* alpha 0 (colores tamen servandi), alpha I, alpha CCLV, 1x1,
     * CCLVII x III (latitudo ultra CCLVI) */
    constans i32 latitudines[]    = { XVII, XVII, XVII, I, CCLVII };
    constans i32 altitudines[]    = { IX, IX, IX, I, III };
    constans s32 valores_alpha[]  = { 0, I, CCLV, -1, -1 };
             i32 k;

    per (k = ZEPHYRUM; k < (i32)V; k++)
    {
               Imago fons;
               Imago reddita;
        ImagoRelatio relatio;
          PngFructus png;
              chorda codificata;
                 i32 n;
                 i32 i;

        fons.latitudo  = latitudines[k];
        fons.altitudo  = altitudines[k];
        n              = latitudines[k] * altitudines[k];
        fons.pixela = (i8*)piscina_allocare(c->piscina,
            (memoriae_index)(n * IV));
        per (i = ZEPHYRUM; i < n; i++)
        {
            fons.pixela[i * IV]       = (i8)(i * XXXVII);
            fons.pixela[i * IV + I]   = (i8)(i * XI + k);
            fons.pixela[i * IV + II]  = (i8)(CCLV - i);
            fons.pixela[i * IV + III] = valores_alpha[k] >= 0
                ? (i8)valores_alpha[k] : (i8)(i * XIII);
        }
        png = imago_png_codificare(&fons, c->piscina);
        CREDO_NECESSE(png.successus);
        codificata.mensura  = png.mensura;
        codificata.datum    = png.datum;
        CREDO_AEQUALIS_I32((i32)_decodere(c, codificata, &reddita,
            &relatio), (i32)IMAGO_STATUS_BENE);
        CREDO_AEQUALIS_I32(reddita.latitudo, latitudines[k]);
        CREDO_AEQUALIS_I32(reddita.altitudo, altitudines[k]);
        CREDO_VERUM(memcmp(reddita.pixela, fons.pixela,
            (size_t)(n * IV)) == ZEPHYRUM);
    }
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "matrix", _matrix_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "crc", _crc_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "adler", _adler_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "inflatio", _inflatio_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "capita", _capitis_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "tabula colorum", _tabula_colorum_probare, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "quirks", _notae_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "segmenta", _segmenta_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "fasciae", _fasciae_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "caput", _caput_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "adam7", _adam7_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "adam7 minimae", _adam7_minimae_probare, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "adam7 fasciae", _adam7_fasciae_probare, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "reditus", _reditus_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "stb collatio (temporaria)", _stb_collatio_probare, NIHIL, NIHIL,
        NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("imago_png_lector", SECTIONES);
}
