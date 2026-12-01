/* imago_png_lector.c - decodificator PNG domus (spec III)
 *
 * ORDO: aperire omnia iudicat - fragmenta cum CRC, inflatio limitata
 * in buffer exacte magnum (flatura_zlib_inflare_in), defiltratio in
 * loco, indices tabulae colorum. Fascia deinde solum versus in RGBA
 * expandit et numquam deficit: omnis recusatio PNG in aperire stat.
 *
 * MEMORIA: crudum = altitudo * (1 + octeti versus) (exacte, ex IHDR),
 * fascia = XVI versus RGBA. Decodere imaginem totam addit.
 *
 * ARITHMETICA INTEGRA SOLA (spec D3). Mensurae in i64 ante omnem
 * allocationem; numquam ultra datum + mensura legitur.
 */
#include "imago_png_lector.h"
#include "flatura.h"
#include <string.h>

#define FASCIA_VERSUS        XVI
#define LONGITUDO_MAXIMA     0x7FFFFFFF
#define SEGMENTA_PRIMA       VIII

#define GENUS_GRISEUS        0
#define GENUS_RGB            II
#define GENUS_TABULA         III
#define GENUS_GRISEUS_ALPHA  IV
#define GENUS_RGBA           VI

hic_manens constans i8 SIGNUM_PNG[VIII] = {
    0x89, 'P', 'N', 'G', 0x0D, 0x0A, 0x1A, 0x0A
};

/* caput IHDR lectum */
nomen structura {
    i32 latitudo;
    i32 altitudo;
    i32 profunditas;
    i32 genus;
    i32 intertextura;
} PngCaput;

structura ImagoPngLector {
      ImagoRelatio* relatio;
               i32  latitudo;
               i32  altitudo;
               i32  genus;
               i32  profunditas;
               i32  canales;
               i32  gradus;          /* 1 + octeti versus */
                i8* crudum;          /* defiltratum post aperire */
                i8  tabula[CCLVI * IV];
               i32  tabula_numerus;
               b32  perspicuitas;
               i32  perspicuitas_valores[III];
                i8* fascia;
               i32  linea_proxima;
};


/* ==================================================
 * Auxilia
 * ================================================== */

interior i32
_legere_quattuor (
    constans i8* p)
{
    redde ((i32)p[0] << XXIV) | ((i32)p[1] << XVI) | ((i32)p[2] << VIII)
        | (i32)p[3];
}

interior b32
_genus_est (
           constans i8* p,
    constans character* genus)
{
    redde memcmp(p, genus, IV) == ZEPHYRUM;
}

interior b32
_littera (
    i8 o)
{
    redde (o >= 'A' && o <= 'Z') || (o >= 'a' && o <= 'z');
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

interior i32
_canales (
    i32 genus)
{
    commutatio (genus)
    {
        casus GENUS_RGB:           redde III;
        casus GENUS_GRISEUS_ALPHA: redde II;
        casus GENUS_RGBA:          redde IV;
        ordinarius:                redde I;
    }
}

/* profunditates a norma permissae per genus */
interior b32
_profunditas_licita (
    i32 genus,
    i32 profunditas)
{
    commutatio (genus)
    {
        casus GENUS_GRISEUS:
            redde profunditas == I || profunditas == II
                || profunditas == IV || profunditas == VIII
                || profunditas == XVI;
        casus GENUS_TABULA:
            redde profunditas == I || profunditas == II
                || profunditas == IV || profunditas == VIII;
        casus GENUS_RGB:
        casus GENUS_GRISEUS_ALPHA:
        casus GENUS_RGBA:
            redde profunditas == VIII || profunditas == XVI;
        ordinarius:
            redde FALSUM;
    }
}

interior vacuum
_relationem_initiare (
    ImagoRelatio* relatio)
{
    memset(relatio, ZEPHYRUM, magnitudo(*relatio));
    relatio->status  = IMAGO_STATUS_BENE;
    relatio->forma   = IMAGO_FORMA_PNG;
    relatio->causa   = "";
    relatio->versio  = IMAGO_DECODIFICATOR_VERSIO;
}


/* ==================================================
 * Caput (IHDR)
 * ================================================== */

interior ImagoStatus
_caput_legere (
               constans i8* datum,
                       i32  mensura,
    constans ImagoOptiones* optiones,
              ImagoRelatio* relatio,
                  PngCaput* caput)
{
     constans i8* ihdr;
             i32  scala;
             i64  pixela;
             i64  octeti_versus;
             i64  crudum;

    _relationem_initiare(relatio);
    si (datum == NIHIL)
    {
        redde _recusare(relatio, IMAGO_STATUS_TRUNCATUM, "");
    }
    si (memcmp(datum, SIGNUM_PNG, (size_t)(mensura < VIII ? mensura
        : VIII)) != ZEPHYRUM)
    {
        relatio->forma = imago_forma_agnoscere(datum, mensura);
        redde _recusare(relatio, IMAGO_STATUS_FORMA_IGNOTA, "");
    }
    /* signum VIII + longitudo IV + genus IV + IHDR XIII + CRC IV */
    si (mensura < XXXIII)
    {
        redde _recusare(relatio, IMAGO_STATUS_TRUNCATUM, "");
    }
    si (   _legere_quattuor(datum + VIII) != XIII
        || !_genus_est(datum + XII, "IHDR"))
    {
        redde _recusare(relatio, IMAGO_STATUS_CAPUT_MALUM,
            "IHDR primum non est");
    }
    si (flatura_crc32(datum + XII, XVII) != _legere_quattuor(datum
        + XXIX))
    {
        redde _recusare(relatio, IMAGO_STATUS_CRC_MALUM, "IHDR");
    }
    ihdr                     = datum + XVI;
    caput->latitudo          = _legere_quattuor(ihdr);
    caput->altitudo          = _legere_quattuor(ihdr + IV);
    caput->profunditas       = (i32)ihdr[VIII];
    caput->genus             = (i32)ihdr[IX];
    caput->intertextura      = (i32)ihdr[XII];
    relatio->latitudo        = caput->latitudo;
    relatio->altitudo        = caput->altitudo;
    relatio->latitudo_plena  = caput->latitudo;
    relatio->altitudo_plena  = caput->altitudo;

    si (   caput->latitudo == ZEPHYRUM || caput->altitudo == ZEPHYRUM
        || caput->latitudo > LONGITUDO_MAXIMA
        || caput->altitudo > LONGITUDO_MAXIMA)
    {
        redde _recusare(relatio, IMAGO_STATUS_CAPUT_MALUM,
            "mensura nulla aut nimia");
    }
    si (!_profunditas_licita(caput->genus, caput->profunditas))
    {
        redde _recusare(relatio, IMAGO_STATUS_CAPUT_MALUM,
            "genus coloris aut profunditas illicita");
    }
    si (ihdr[X] != 0 || ihdr[XI] != 0 || caput->intertextura > I)
    {
        redde _recusare(relatio, IMAGO_STATUS_CAPUT_MALUM,
            "compressio, filtrum aut intertextura ignota");
    }

    scala = optiones != NIHIL ? optiones->scala : ZEPHYRUM;
    si (scala > I)
    {
        redde _recusare(relatio, IMAGO_STATUS_NON_SUSTENTATUM,
            "scala PNG (solum I)");
    }

    /* limites ANTE allocationem, in i64 */
    pixela = (i64)caput->latitudo * (i64)caput->altitudo;
    si (   optiones != NIHIL && optiones->latus_maximum > ZEPHYRUM
        && (   caput->latitudo > optiones->latus_maximum
            || caput->altitudo > optiones->latus_maximum))
    {
        redde _recusare(relatio, IMAGO_STATUS_NIMIS_MAGNA,
            "latus ultra limitem vocantis");
    }
    si (   optiones != NIHIL && optiones->pixela_maxima > ZEPHYRUM
        && pixela > (i64)optiones->pixela_maxima)
    {
        redde _recusare(relatio, IMAGO_STATUS_NIMIS_MAGNA,
            "pixela ultra limitem vocantis");
    }
    si (pixela > (i64)IMAGO_PIXELA_LIMES_DURUS)
    {
        redde _recusare(relatio, IMAGO_STATUS_NIMIS_MAGNA,
            "pixela ultra limitem durum");
    }
    octeti_versus = ((i64)caput->latitudo * (i64)_canales(caput->genus)
        * (i64)caput->profunditas + (i64)VII) / (i64)VIII;
    crudum = (i64)caput->altitudo * ((i64)I + octeti_versus);
    si (   crudum > (i64)LONGITUDO_MAXIMA
        || (i64)caput->latitudo * (i64)IV * (i64)FASCIA_VERSUS
           > (i64)LONGITUDO_MAXIMA)
    {
        redde _recusare(relatio, IMAGO_STATUS_NIMIS_MAGNA,
            "data inflata ultra i32");
    }

    si (caput->intertextura == I)
    {
        redde _recusare(relatio, IMAGO_STATUS_NON_SUSTENTATUM,
            "intertextura Adam7");
    }
    redde IMAGO_STATUS_BENE;
}

ImagoStatus
imago_png_lector_caput (
               constans i8* datum,
                       i32  mensura,
    constans ImagoOptiones* optiones,
              ImagoRelatio* relatio)
{
    ImagoRelatio localis;
        PngCaput caput;

    redde _caput_legere(datum, mensura, optiones,
        relatio != NIHIL ? relatio : &localis, &caput);
}


/* ==================================================
 * Defiltratio (filtra 0-4, in loco)
 * ================================================== */

interior s32
_absolutum (
    s32 v)
{
    redde v < 0 ? -v : v;
}

interior i8
_paeth (
    i8 a,
    i8 b,
    i8 c)
{
    s32 p;
    s32 pa;
    s32 pb;
    s32 pc;

    p   = (s32)a + (s32)b - (s32)c;
    pa  = _absolutum(p - (s32)a);
    pb  = _absolutum(p - (s32)b);
    pc  = _absolutum(p - (s32)c);
    si (pa <= pb && pa <= pc)
    {
        redde a;
    }
    alioquin si (pb <= pc)
    {
        redde b;
    }
    redde c;
}

/* versus (sine octeto filtri) in loco; priores NIHIL in versu primo */
interior b32
_filtrum_solvere (
             i32  filtrum,
              i8* versus,
     constans i8* priores,
             i32  octeti,
             i32  octeti_pixeli)
{
    i32 i;

    commutatio (filtrum)
    {
        casus 0:
            redde VERUM;
        casus I:
            per (i = octeti_pixeli; i < octeti; i++)
            {
                versus[i] = (i8)(versus[i] + versus[i - octeti_pixeli]);
            }
            redde VERUM;
        casus II:
            si (priores != NIHIL)
            {
                per (i = 0; i < octeti; i++)
                {
                    versus[i] = (i8)(versus[i] + priores[i]);
                }
            }
            redde VERUM;
        casus III:
            per (i = 0; i < octeti; i++)
            {
                i32 a = i >= octeti_pixeli ? (i32)versus[i
                    - octeti_pixeli] : 0;
                i32 b = priores != NIHIL ? (i32)priores[i] : 0;

                versus[i] = (i8)((i32)versus[i] + ((a + b) >> I));
            }
            redde VERUM;
        casus IV:
            per (i = 0; i < octeti; i++)
            {
                i8 a = i >= octeti_pixeli ? versus[i
                    - octeti_pixeli] : (i8)0;
                i8 b = priores != NIHIL ? priores[i] : (i8)0;
                i8 c = (i >= octeti_pixeli && priores != NIHIL)
                    ? priores[i - octeti_pixeli] : (i8)0;

                versus[i] = (i8)(versus[i] + _paeth(a, b, c));
            }
            redde VERUM;
        ordinarius:
            redde FALSUM;
    }
}


/* ==================================================
 * Specimina et expansio in RGBA
 * ================================================== */

/* specimen s versus (index speciminis, non pixeli) profunditate
 * plena */
interior i32
_specimen (
    constans i8* versus,
            i32  s,
            i32  profunditas)
{
    i32 bitus;

    si (profunditas == XVI)
    {
        redde ((i32)versus[s * II] << VIII) | (i32)versus[s * II + I];
    }
    si (profunditas == VIII)
    {
        redde (i32)versus[s];
    }
    bitus = s * profunditas;
    redde ((i32)versus[bitus >> III] >> (VIII - profunditas
        - (bitus & VII)))
        & (i32)((I << profunditas) - I);
}

/* ad VIII bitos: XVI -> octetus altus (spec III); infra VIII scalatur
 * (1 -> x255, 2 -> x85, 4 -> x17) */
interior i8
_octetus (
    i32 valor,
    i32 profunditas)
{
    commutatio (profunditas)
    {
        casus XVI: redde (i8)(valor >> VIII);
        casus I:   redde (i8)(valor * CCLV);
        casus II:  redde (i8)(valor * LXXXV);
        casus IV:  redde (i8)(valor * XVII);
        ordinarius: redde (i8)valor;
    }
}

interior vacuum
_versum_expandere (
    constans ImagoPngLector* lector,
                constans i8* versus,
                         i8* ex)
{
    i32 x;
    i32 prof = lector->profunditas;

    per (x = 0; x < lector->latitudo; x++)
    {
        i8* p = ex + x * IV;

        commutatio (lector->genus)
        {
            casus GENUS_GRISEUS:
            {
                i32 g = _specimen(versus, x, prof);

                p[0] = p[1] = p[2] = _octetus(g, prof);
                p[3] = (lector->perspicuitas
                    && g == lector->perspicuitas_valores[0])
                    ? (i8)0 : (i8)CCLV;
                frange;
            }
            casus GENUS_RGB:
            {
                i32 r = _specimen(versus, x * III, prof);
                i32 g = _specimen(versus, x * III + I, prof);
                i32 b = _specimen(versus, x * III + II, prof);

                p[0] = _octetus(r, prof);
                p[1] = _octetus(g, prof);
                p[2] = _octetus(b, prof);
                p[3] = (   lector->perspicuitas
                    && r == lector->perspicuitas_valores[0]
                        && g == lector->perspicuitas_valores[1]
                        && b == lector->perspicuitas_valores[2])
                    ? (i8)0 : (i8)CCLV;
                frange;
            }
            casus GENUS_TABULA:
                memcpy(p, lector->tabula
                    + _specimen(versus, x, prof) * IV, IV);
                frange;
            casus GENUS_GRISEUS_ALPHA:
                p[0] = p[1] = p[2] = _octetus(
                    _specimen(versus, x * II, prof), prof);
                p[3] = _octetus(_specimen(versus, x * II + I, prof),
                    prof);
                frange;
            ordinarius:
                p[0] = _octetus(_specimen(versus, x * IV, prof), prof);
                p[1] = _octetus(_specimen(versus, x * IV + I, prof),
                    prof);
                p[2] = _octetus(_specimen(versus, x * IV + II, prof),
                    prof);
                p[3] = _octetus(_specimen(versus, x * IV + III, prof),
                    prof);
                frange;
        }
    }
}


/* ==================================================
 * Index segmentorum
 * ================================================== */

interior b32
_segmentum_est (
    constans i8* genus)
{
    redde _genus_est(genus, "iCCP") || _genus_est(genus, "eXIf")
        || _genus_est(genus, "gAMA") || _genus_est(genus, "sRGB")
        || _genus_est(genus, "cICP") || _genus_est(genus, "tEXt")
        || _genus_est(genus, "iTXt") || _genus_est(genus, "zTXt");
}

/* ImagoSegmentum addere; capacitas duplicatur (piscina) */
interior b32
_segmentum_addere (
    ImagoRelatio* relatio,
         Piscina* piscina,
             i32* capacitas,
             i32  genus,
             i32  positus,
             i32  longitudo)
{
    ImagoSegmentum* s;

    si (relatio->segmenta_numerus >= *capacitas)
    {
                    i32  nova;
         ImagoSegmentum* novum;

        nova = *capacitas == 0 ? SEGMENTA_PRIMA : *capacitas * II;

        novum = (ImagoSegmentum*)piscina_conari_allocare(piscina,
            (memoriae_index)nova * magnitudo(ImagoSegmentum));
        si (novum == NIHIL)
        {
            redde FALSUM;
        }
        si (relatio->segmenta_numerus > 0)
        {
            memcpy(novum, relatio->segmenta,
                (size_t)relatio->segmenta_numerus
                * magnitudo(ImagoSegmentum));
        }
        relatio->segmenta  = novum;
        *capacitas         = nova;
    }
    s             = relatio->segmenta + relatio->segmenta_numerus;
    s->genus      = genus;
    s->positus    = positus;
    s->longitudo  = longitudo;
    relatio->segmenta_numerus++;
    redde VERUM;
}


/* ==================================================
 * Aperire
 * ================================================== */

ImagoPngLector*
imago_png_lector_aperire (
               constans i8* datum,
                       i32  mensura,
    constans ImagoOptiones* optiones,
                   Piscina* piscina,
              ImagoRelatio* relatio)
{
      ImagoPngLector* lector;
            PngCaput  caput;
         ImagoStatus  status;
       FlaturaStatus  inflatio;
                 i32  positus;
                 i32  finis_ambulationis;
                 i32  tabula_positus          = 0;
                 i32  tabula_longitudo        = 0;
                 i32  perspicuitas_positus    = 0;
                 i32  perspicuitas_longitudo  = 0;
                 i32  idat_numerus            = 0;
                 i32  idat_prima              = 0;
                 i64  idat_summa              = 0;
                 b32  iend_visus              = FALSUM;
                 b32  abruptum                = FALSUM;
                 i32  capacitas_segmentorum   = 0;
         constans i8* idat;
                  i8* idat_copia;
                 i32  octeti_versus;
                 i32  octeti_pixeli;
                 i32  crudum_mensura;
                 i32  scripta;
                 i32  consumpta;
                 i32  y;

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
    status = _caput_legere(datum, mensura, optiones, relatio, &caput);
    si (status != IMAGO_STATUS_BENE)
    {
        redde NIHIL;
    }

    /* AMBULATIO FRAGMENTORUM: longitudo contra reliqua ANTE CRC */
    positus = XXXIII;
    dum (positus < mensura)
    {
        constans i8* genus;
                i32  longitudo;
                i32  reliqua;

        reliqua = mensura - positus;
        si (reliqua < XII)
        {
            abruptum = VERUM;
            frange;
        }
        longitudo  = _legere_quattuor(datum + positus);
        genus      = datum + positus + IV;
        si (   longitudo > LONGITUDO_MAXIMA || !_littera(genus[0])
            || !_littera(genus[1]) || !_littera(genus[2])
            || !_littera(genus[3]))
        {
            _recusare(relatio, IMAGO_STATUS_CAPUT_MALUM,
                "fragmentum malum");
            redde NIHIL;
        }
        si (longitudo > reliqua - XII)
        {
            abruptum = VERUM;
            frange;
        }
        si (flatura_crc32(genus, longitudo + IV)
            != _legere_quattuor(genus + IV + longitudo))
        {
            /* bitus V octeti primi: 0 = criticum */
            si ((genus[0] & 0x20) == 0)
            {
                _recusare(relatio, IMAGO_STATUS_CRC_MALUM,
                    "CRC fragmenti critici");
                redde NIHIL;
            }
            relatio->notae  |= IMAGO_NOTA_CRC_ACCESSORII;
            positus         += XII + longitudo;
            perge;
        }

        si (_genus_est(genus, "IDAT"))
        {
            si (idat_numerus == 0)
            {
                idat_prima = positus;
            }
            idat_numerus++;
            idat_summa += (i64)longitudo;
        }
        alioquin si (_genus_est(genus, "IEND"))
        {
            si (longitudo != 0)
            {
                _recusare(relatio, IMAGO_STATUS_CAPUT_MALUM,
                    "IEND non vacuum");
                redde NIHIL;
            }
            iend_visus = VERUM;
            si (positus + XII < mensura)
            {
                relatio->notae |= IMAGO_NOTA_POST_FINEM;
            }
            positus += XII;
            frange;
        }
        alioquin si (_genus_est(genus, "PLTE"))
        {
            si (tabula_positus != 0)
            {
                _recusare(relatio, IMAGO_STATUS_CAPUT_MALUM,
                    "PLTE iteratum");
                redde NIHIL;
            }
            tabula_positus    = positus + VIII;
            tabula_longitudo  = longitudo;
        }
        alioquin si (_genus_est(genus, "tRNS"))
        {
            si (perspicuitas_positus != 0)
            {
                _recusare(relatio, IMAGO_STATUS_CAPUT_MALUM,
                    "tRNS iteratum");
                redde NIHIL;
            }
            perspicuitas_positus    = positus + VIII;
            perspicuitas_longitudo  = longitudo;
        }
        alioquin si (_genus_est(genus, "IHDR"))
        {
            _recusare(relatio, IMAGO_STATUS_CAPUT_MALUM,
                "IHDR iteratum");
            redde NIHIL;
        }
        alioquin si (_segmentum_est(genus))
        {
            si (   optiones != NIHIL && optiones->segmenta
                && !_segmentum_addere(relatio, piscina,
                       &capacitas_segmentorum, _legere_quattuor(genus),
                       positus + VIII, longitudo))
            {
                _recusare(relatio, IMAGO_STATUS_MEMORIA, "");
                redde NIHIL;
            }
        }
        alioquin si ((genus[0] & 0x20) == 0)
        {
            _recusare(relatio, IMAGO_STATUS_NON_SUSTENTATUM,
                "fragmentum criticum ignotum");
            redde NIHIL;
        }
        positus += XII + longitudo;
    }
    finis_ambulationis = positus;

    si (idat_numerus == 0)
    {
        _recusare(relatio, iend_visus ? IMAGO_STATUS_CAPUT_MALUM
            : IMAGO_STATUS_TRUNCATUM, "IDAT absens");
        redde NIHIL;
    }

    /* tabula colorum et tRNS */
    lector = (ImagoPngLector*)piscina_conari_allocare(piscina,
        magnitudo(ImagoPngLector));
    si (lector == NIHIL)
    {
        _recusare(relatio, IMAGO_STATUS_MEMORIA, "");
        redde NIHIL;
    }
    memset(lector, ZEPHYRUM, magnitudo(*lector));
    lector->relatio      = relatio;
    lector->latitudo     = caput.latitudo;
    lector->altitudo     = caput.altitudo;
    lector->genus        = caput.genus;
    lector->profunditas  = caput.profunditas;
    lector->canales      = _canales(caput.genus);

    si (caput.genus == GENUS_TABULA)
    {
        i32 i;

        si (   tabula_positus         == 0 || tabula_longitudo == 0
            || tabula_longitudo % III != 0
            || tabula_longitudo / III > (I << caput.profunditas))
        {
            _recusare(relatio, IMAGO_STATUS_CAPUT_MALUM,
                tabula_positus == 0 ? "tabula colorum absens"
                : "PLTE malum");
            redde NIHIL;
        }
        lector->tabula_numerus = tabula_longitudo / III;
        per (i = 0; i < lector->tabula_numerus; i++)
        {
            memcpy(lector->tabula + i * IV, datum + tabula_positus
                + i * III, III);
            lector->tabula[i * IV + III] = (i8)CCLV;
        }
        si (perspicuitas_positus != 0)
        {
            si (perspicuitas_longitudo > lector->tabula_numerus)
            {
                _recusare(relatio, IMAGO_STATUS_CAPUT_MALUM,
                    "tRNS longior tabula colorum");
                redde NIHIL;
            }
            per (i = 0; i < perspicuitas_longitudo; i++)
            {
                lector->tabula[i * IV + III] =
                    datum[perspicuitas_positus + i];
            }
        }
    }
    alioquin si (   perspicuitas_positus != 0
                 && (   caput.genus == GENUS_GRISEUS
                     || caput.genus == GENUS_RGB))
    {
        i32 numerus = caput.genus == GENUS_GRISEUS ? I : III;
        i32 i;

        si (perspicuitas_longitudo != numerus * II)
        {
            _recusare(relatio, IMAGO_STATUS_CAPUT_MALUM, "tRNS malum");
            redde NIHIL;
        }
        per (i = 0; i < numerus; i++)
        {
            lector->perspicuitas_valores[i] =
                ((i32)datum[perspicuitas_positus + i * II] << VIII)
                | (i32)datum[perspicuitas_positus + i * II + I];
        }
        lector->perspicuitas = VERUM;
    }

    /* IDAT: unum directe, plura in buffer unum (summa <= mensura) */
    si (idat_numerus == I)
    {
        idat = datum + idat_prima + VIII;
    }
    alioquin
    {
        i32 scriptum = 0;

        idat_copia = (i8*)piscina_conari_allocare(piscina,
            (memoriae_index)idat_summa);
        si (idat_copia == NIHIL)
        {
            _recusare(relatio, IMAGO_STATUS_MEMORIA, "");
            redde NIHIL;
        }
        positus = idat_prima;
        dum (positus < finis_ambulationis)
        {
            i32 longitudo = _legere_quattuor(datum + positus);

            si (positus + XII + longitudo > finis_ambulationis)
            {
                frange;
            }
            si (_genus_est(datum + positus + IV, "IDAT"))
            {
                memcpy(idat_copia + scriptum, datum + positus + VIII,
                    (size_t)longitudo);
                scriptum += longitudo;
            }
            positus += XII + longitudo;
        }
        idat = idat_copia;
    }

    /* INFLATIO LIMITATA in buffer exacte magnum */
    octeti_versus = (i32)(((i64)caput.latitudo * (i64)lector->canales
        * (i64)caput.profunditas + (i64)VII) / (i64)VIII);
    lector->gradus = I + octeti_versus;
    crudum_mensura = caput.altitudo * lector->gradus;
    lector->crudum = (i8*)piscina_conari_allocare(piscina,
        (memoriae_index)crudum_mensura);
    si (lector->crudum == NIHIL)
    {
        _recusare(relatio, IMAGO_STATUS_MEMORIA, "");
        redde NIHIL;
    }
    inflatio = flatura_zlib_inflare_in(idat, (i32)idat_summa,
        lector->crudum, crudum_mensura, &scripta, &consumpta, piscina);
    commutatio (inflatio)
    {
        casus FLATURA_STATUS_OK:
            si (scripta < crudum_mensura)
            {
                _recusare(relatio, IMAGO_STATUS_TRUNCATUM,
                    "fluxus brevior capite");
                redde NIHIL;
            }
            frange;
        casus FLATURA_STATUS_NIMIS:
            _recusare(relatio, IMAGO_STATUS_NIMIS_DATORUM,
                "inflatio ultra mensuram capitis");
            redde NIHIL;
        casus FLATURA_STATUS_INCOMPLETUS:
            _recusare(relatio, IMAGO_STATUS_TRUNCATUM, "");
            redde NIHIL;
        casus FLATURA_STATUS_ADLER_FRACTA:
            _recusare(relatio, IMAGO_STATUS_ADLER_MALUM, "");
            redde NIHIL;
        ordinarius:
            _recusare(relatio, IMAGO_STATUS_DATUM_MALUM,
                "deflate fractum");
            redde NIHIL;
    }
    si (consumpta < (i32)idat_summa)
    {
        relatio->notae |= IMAGO_NOTA_POST_FINEM;
    }
    si (!iend_visus)
    {
        relatio->notae |= IMAGO_NOTA_SINE_FINE;
    }
    (vacuum)abruptum;

    /* DEFILTRATIO in loco, versus post versum */
    octeti_pixeli = (lector->canales * caput.profunditas) / VIII;
    si (octeti_pixeli < I)
    {
        octeti_pixeli = I;
    }
    per (y = 0; y < caput.altitudo; y++)
    {
        i8* versus = lector->crudum + y * lector->gradus;

        si (!_filtrum_solvere((i32)versus[0], versus + I,
            y > 0 ? versus + I - lector->gradus : NIHIL, octeti_versus,
            octeti_pixeli))
        {
            _recusare(relatio, IMAGO_STATUS_DATUM_MALUM,
                "filtrum ignotum");
            redde NIHIL;
        }
    }

    /* indices tabulae: pixelum ignotum = recusatio (spec D9) */
    si (caput.genus == GENUS_TABULA)
    {
        per (y = 0; y < caput.altitudo; y++)
        {
            constans i8* versus = lector->crudum + y * lector->gradus
                + I;
                    i32 x;

            per (x = 0; x < caput.latitudo; x++)
            {
                si (_specimen(versus, x, caput.profunditas)
                    >= lector->tabula_numerus)
                {
                    _recusare(relatio, IMAGO_STATUS_DATUM_MALUM,
                        "index tabulae colorum extra tabulam");
                    redde NIHIL;
                }
            }
        }
    }

    lector->fascia = (i8*)piscina_conari_allocare(piscina,
        (memoriae_index)caput.latitudo * IV * (memoriae_index)
        (caput.altitudo
            < FASCIA_VERSUS ? caput.altitudo : FASCIA_VERSUS));
    si (lector->fascia == NIHIL)
    {
        _recusare(relatio, IMAGO_STATUS_MEMORIA, "");
        redde NIHIL;
    }
    relatio->status = IMAGO_STATUS_BENE;
    redde lector;
}


/* ==================================================
 * Fasciae et decodere
 * ================================================== */

b32
imago_png_lector_fascia (
    ImagoPngLector* lector,
       ImagoFascia* fascia)
{
    i32 lineae;
    i32 r;

    si (lector == NIHIL || lector->linea_proxima >= lector->altitudo)
    {
        redde FALSUM;
    }
    lineae = lector->altitudo - lector->linea_proxima;
    si (lineae > FASCIA_VERSUS)
    {
        lineae = FASCIA_VERSUS;
    }
    per (r = 0; r < lineae; r++)
    {
        _versum_expandere(lector, lector->crudum
            + (lector->linea_proxima + r) * lector->gradus + I,
            lector->fascia + r * lector->latitudo * IV);
    }
    fascia->pixela         = lector->fascia;
    fascia->linea_prima    = lector->linea_proxima;
    fascia->lineae         = lineae;
    fascia->latitudo       = lector->latitudo;
    lector->linea_proxima  += lineae;
    redde VERUM;
}

ImagoStatus
imago_png_lector_decodere (
               constans i8* datum,
                       i32  mensura,
    constans ImagoOptiones* optiones,
                   Piscina* piscina,
                     Imago* imago,
              ImagoRelatio* relatio)
{
      ImagoRelatio  localis;
    ImagoPngLector* lector;
       ImagoFascia  fascia;
                i8* pixela;
               i32  versus_octeti;

    si (relatio == NIHIL)
    {
        relatio = &localis;
    }
    si (imago != NIHIL)
    {
        memset(imago, ZEPHYRUM, magnitudo(*imago));
    }
    lector = imago_png_lector_aperire(datum, mensura, optiones, piscina,
        relatio);
    si (lector == NIHIL)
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
    versus_octeti = lector->latitudo * IV;
    pixela = (i8*)piscina_conari_allocare(piscina,
        (memoriae_index)versus_octeti
        * (memoriae_index)lector->altitudo);
    si (pixela == NIHIL)
    {
        redde _recusare(relatio, IMAGO_STATUS_MEMORIA, "");
    }
    dum (imago_png_lector_fascia(lector, &fascia))
    {
        memcpy(pixela + (memoriae_index)fascia.linea_prima
            * (memoriae_index)versus_octeti, fascia.pixela,
            (size_t)fascia.lineae * (size_t)versus_octeti);
    }
    imago->pixela    = pixela;
    imago->latitudo  = lector->latitudo;
    imago->altitudo  = lector->altitudo;
    redde IMAGO_STATUS_BENE;
}
