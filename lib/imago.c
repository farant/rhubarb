/*
 * imago.c - imagines legere: missio ad decodificatores domus
 *
 * Forma ex octetis primis (imago_forma_agnoscere): JPEG ->
 * imago_jpeg, PNG -> imago_png_lector; formae agnitae aliae
 * IMAGO_STATUS_FORMA_NON_DECODIFICATA, forma in errore nominata. Nihil
 * hic decodificatur; ex_file per filum legit (octeti in piscina manent,
 * spec D6a). stb_image deletum est (imago T12, spec D14): verritio
 * omnium imaginum repositorii et voluminis vivi prius facta.
 */

#include "imago.h"
#include "imago_jpeg.h"
#include "imago_png_lector.h"
#include "filum.h"
#include <stdio.h>
#include <string.h>

/* lector: forma et decodificator suus */
structura ImagoLector {
         ImagoForma  forma;
          ImagoJpeg* jpeg;
     ImagoPngLector* png;
};


/* ==================================================
 * Auxilia
 * ================================================== */

/* error chorda ex relatione: titulus status + causa; forma non
 * decodificata nominatur ("HEIF non decodificatur") */
interior chorda
_errorem_scribere (
    constans ImagoRelatio* relatio,
                  Piscina* piscina)
{
    character textus[CCLVI];

    si (relatio->status == IMAGO_STATUS_FORMA_NON_DECODIFICATA)
    {
        sprintf(textus, "%s non decodificatur (solum JPEG et PNG)",
            imago_forma_titulus(relatio->forma));
    }
    alioquin si (relatio->causa != NIHIL && relatio->causa[0] != '\0')
    {
        sprintf(textus, "%.100s: %.140s",
            imago_status_titulus(relatio->status), relatio->causa);
    }
    alioquin
    {
        sprintf(textus, "%.200s",
            imago_status_titulus(relatio->status));
    }
    redde chorda_ex_literis(textus, piscina);
}

interior vacuum
_relationem_initiare (
     ImagoRelatio* relatio,
       ImagoForma  forma)
{
    memset(relatio, ZEPHYRUM, magnitudo(*relatio));
    relatio->status  = IMAGO_STATUS_BENE;
    relatio->forma   = forma;
    relatio->causa   = "";
    relatio->versio  = IMAGO_DECODIFICATOR_VERSIO;
}

/* forma non decodificata aut ignota: relatio impleta, status redditur;
 * BENE si JPEG aut PNG */
interior ImagoStatus
_formam_probare (
     constans i8* datum,
             i32  mensura,
    ImagoRelatio* relatio)
{
    ImagoForma forma;

    si (datum == NIHIL || mensura == ZEPHYRUM)
    {
        _relationem_initiare(relatio, IMAGO_FORMA_IGNOTA);
        relatio->status = IMAGO_STATUS_TRUNCATUM;
        redde relatio->status;
    }
    forma = imago_forma_agnoscere(datum, mensura);
    _relationem_initiare(relatio, forma);
    si (forma == IMAGO_FORMA_IGNOTA)
    {
        relatio->status = IMAGO_STATUS_FORMA_IGNOTA;
    }
    alioquin si (forma != IMAGO_FORMA_JPEG && forma != IMAGO_FORMA_PNG)
    {
        relatio->status = IMAGO_STATUS_FORMA_NON_DECODIFICATA;
    }
    redde relatio->status;
}

interior ImagoFructus
_fructus_initium (vacuum)
{
    ImagoFructus fructus;

    memset(&fructus, ZEPHYRUM, magnitudo(fructus));
    fructus.successus = FALSUM;
    redde fructus;
}


/* ==================================================
 * Functiones novae (spec IV, D7)
 * ================================================== */

ImagoFructus
imago_caricare_optionibus (
               constans i8* datum,
                       i32  mensura,
    constans ImagoOptiones* optiones,
                   Piscina* piscina,
              ImagoRelatio* relatio)
{
    ImagoFructus fructus = _fructus_initium();
    ImagoRelatio localis;

    si (relatio == NIHIL)
    {
        relatio = &localis;
    }
    si (piscina == NIHIL)
    {
        _relationem_initiare(relatio, IMAGO_FORMA_IGNOTA);
        relatio->status  = IMAGO_STATUS_MEMORIA;
        fructus.status   = IMAGO_STATUS_MEMORIA;
        redde fructus;
    }
    si (_formam_probare(datum, mensura, relatio) == IMAGO_STATUS_BENE)
    {
        si (relatio->forma == IMAGO_FORMA_JPEG)
        {
            (vacuum)imago_jpeg_decodere(datum, mensura, optiones,
                piscina, &fructus.imago, relatio);
        }
        alioquin
        {
            (vacuum)imago_png_lector_decodere(datum, mensura, optiones,
                piscina, &fructus.imago, relatio);
        }
    }
    fructus.status = relatio->status;
    si (relatio->status == IMAGO_STATUS_BENE)
    {
        fructus.successus = VERUM;
    }
    alioquin
    {
        memset(&fructus.imago, ZEPHYRUM, magnitudo(fructus.imago));
        fructus.error = _errorem_scribere(relatio, piscina);
    }
    redde fructus;
}

ImagoStatus
imago_caput (
     constans i8* datum,
             i32  mensura,
    ImagoRelatio* relatio)
{
    ImagoRelatio localis;

    si (relatio == NIHIL)
    {
        relatio = &localis;
    }
    si (_formam_probare(datum, mensura, relatio) != IMAGO_STATUS_BENE)
    {
        redde relatio->status;
    }
    si (relatio->forma == IMAGO_FORMA_JPEG)
    {
        redde imago_jpeg_caput(datum, mensura, NIHIL, relatio);
    }
    redde imago_png_lector_caput(datum, mensura, NIHIL, relatio);
}

ImagoLector*
imago_lectorem_aperire (
               constans i8* datum,
                       i32  mensura,
    constans ImagoOptiones* optiones,
                   Piscina* piscina,
              ImagoRelatio* relatio)
{
    ImagoRelatio  localis;
     ImagoLector* lector;

    si (relatio == NIHIL)
    {
        relatio = &localis;
    }
    si (piscina == NIHIL)
    {
        _relationem_initiare(relatio, IMAGO_FORMA_IGNOTA);
        relatio->status = IMAGO_STATUS_MEMORIA;
        redde NIHIL;
    }
    si (_formam_probare(datum, mensura, relatio) != IMAGO_STATUS_BENE)
    {
        redde NIHIL;
    }
    lector = (ImagoLector*)piscina_conari_allocare(piscina,
        magnitudo(ImagoLector));
    si (lector == NIHIL)
    {
        relatio->status = IMAGO_STATUS_MEMORIA;
        redde NIHIL;
    }
    memset(lector, ZEPHYRUM, magnitudo(*lector));
    lector->forma = relatio->forma;
    /* relatio localis decodificatori non datur: monstratorem retinet
     * et fascia eam renovat - in piscina igitur */
    si (relatio == &localis)
    {
        relatio = (ImagoRelatio*)piscina_conari_allocare(piscina,
            magnitudo(ImagoRelatio));
        si (relatio == NIHIL)
        {
            redde NIHIL;
        }
    }
    si (lector->forma == IMAGO_FORMA_JPEG)
    {
        lector->jpeg = imago_jpeg_aperire(datum, mensura, optiones,
            piscina, relatio);
        redde lector->jpeg != NIHIL ? lector : NIHIL;
    }
    lector->png = imago_png_lector_aperire(datum, mensura, optiones,
        piscina, relatio);
    redde lector->png != NIHIL ? lector : NIHIL;
}

b32
imago_lector_fascia (
    ImagoLector* lector,
    ImagoFascia* fascia)
{
    si (lector == NIHIL || fascia == NIHIL)
    {
        redde FALSUM;
    }
    si (lector->forma == IMAGO_FORMA_JPEG)
    {
        redde imago_jpeg_fascia(lector->jpeg, fascia);
    }
    redde imago_png_lector_fascia(lector->png, fascia);
}


/* ==================================================
 * Functiones antiquae (signaturae servatae, D7)
 * ================================================== */

ImagoFructus
imago_caricare_ex_memoria (
    constans i8* datum,
            i32  mensura,
        Piscina* piscina)
{
    redde imago_caricare_optionibus(datum, mensura, NIHIL, piscina,
        NIHIL);
}

ImagoFructus
imago_caricare_ex_file (
    constans character* via,
               Piscina* piscina)
{
    ImagoFructus fructus = _fructus_initium();
          chorda octeti;
       character textus[DXII];

    si (via == NIHIL || piscina == NIHIL)
    {
        fructus.status = IMAGO_STATUS_FILUM;
        si (piscina != NIHIL)
        {
            fructus.error = chorda_ex_literis("Argumenta invalida",
                piscina);
        }
        redde fructus;
    }
    octeti = filum_legere_totum(via, piscina);
    si (octeti.datum == NIHIL)
    {
        fructus.status = IMAGO_STATUS_FILUM;
        sprintf(textus, "%.40s: %.400s",
            imago_status_titulus(IMAGO_STATUS_FILUM), via);
        fructus.error = chorda_ex_literis(textus, piscina);
        redde fructus;
    }
    redde imago_caricare_ex_memoria(octeti.datum, (i32)octeti.mensura,
        piscina);
}

b32
imago_mensuras_ex_memoria (
    constans i8* datum,
            i32  mensura,
            i32* latitudo,
            i32* altitudo)
{
    ImagoRelatio relatio;

    *latitudo = ZEPHYRUM;
    *altitudo = ZEPHYRUM;
    si (   imago_caput(datum, mensura, &relatio) != IMAGO_STATUS_BENE
        || relatio.latitudo_plena                == ZEPHYRUM
        || relatio.altitudo_plena                == ZEPHYRUM)
    {
        redde FALSUM;
    }
    *latitudo = relatio.latitudo_plena;
    *altitudo = relatio.altitudo_plena;
    redde VERUM;
}

/* filum totum in piscinam temporariam (caput JPEG post APPn magna stare
 * potest); nihil vocatori allocatur */
b32
imago_mensuras_ex_file (
    constans character* via,
                   i32* latitudo,
                   i32* altitudo)
{
     Piscina* piscina;
      chorda  octeti;
         b32  bene;

    *latitudo = ZEPHYRUM;
    *altitudo = ZEPHYRUM;
    si (via == NIHIL)
    {
        redde FALSUM;
    }
    piscina = piscina_generare_dynamicum("imago_mensurae", IV * MXXIV);
    si (piscina == NIHIL)
    {
        redde FALSUM;
    }
    octeti = filum_legere_totum(via, piscina);
    bene = octeti.datum != NIHIL
        && imago_mensuras_ex_memoria(octeti.datum, (i32)octeti.mensura,
               latitudo, altitudo);
    piscina_destruere(piscina);
    redde bene;
}
