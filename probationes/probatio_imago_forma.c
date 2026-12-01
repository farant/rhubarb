/* probatio_imago_forma.c - agnitio formae ex octetis primis, tituli
 * formarum et statuum, clausura capitis (spec IV, D8)
 *
 * Octeti manu facti: signum quodque, deinde breves ante finem cum
 * canario post eos (numquam ultra datum + mensura legitur), deinde
 * clausura per bin/aedilis --partes (decodificatorem nullum trahit;
 * effusio in stdout, nihil scribitur - vestigium probationis purum).
 */
/* <aedilis instrumentum="bin/aedilis"/> */
#include "latina.h"
#include "piscina.h"
#include "chorda.h"
#include "credo.h"
#include "processus.h"
#include "imago_forma.h"
#include <string.h>

#define FORMA(o) \
    ((i32)imago_forma_agnoscere((o), (i32)magnitudo(o)))


/* ==================================================
 * Signa
 * ================================================== */

interior vacuum
_signa_probare (
    CredoContextus* c)
{
    constans i8 jpeg[]         = { 0xFF, 0xD8, 0xFF, 0xE0 };
    constans i8 jpeg_brevis[]  = { 0xFF, 0xD8 };
    constans i8 png[] = {
        0x89, 'P', 'N', 'G', 0x0D, 0x0A, 0x1A, 0x0A };
    /* ftyp: magnitudo(4) 'ftyp' maior(4) minor(4) compatibiles... */
    constans i8 heif[] = {
        0, 0, 0, 24, 'f', 't', 'y', 'p', 'h', 'e', 'i', 'c',
        0, 0, 0, 0, 'm', 'i', 'f', '1', 'h', 'e', 'i', 'c' };
    constans i8 generica_heif[] = {
        0, 0, 0, 24, 'f', 't', 'y', 'p', 'm', 'i', 'f', '1',
        0, 0, 0, 0, 'm', 'i', 'f', '1', 'h', 'e', 'i', 'c' };
    constans i8 generica_sola[] = {
        0, 0, 0, 20, 'f', 't', 'y', 'p', 'm', 'i', 'f', '1',
        0, 0, 0, 0, 'm', 'i', 'f', '1' };
    constans i8 avif[] = {
        0, 0, 0, 28, 'f', 't', 'y', 'p', 'a', 'v', 'i', 'f',
        0, 0, 0, 0, 'm', 'i', 'f', '1', 'm', 'i', 'a', 'f',
        'a', 'v', 'i', 'f' };
    constans i8 avis[] = {
        0, 0, 0, 16, 'f', 't', 'y', 'p', 'a', 'v', 'i', 's',
        0, 0, 0, 0 };
    /* mif1 maior, avif in compatibilibus: AVIF, non HEIF */
    constans i8 generica_avif[] = {
        0, 0, 0, 24, 'f', 't', 'y', 'p', 'm', 'i', 'f', '1',
        0, 0, 0, 0, 'm', 'i', 'a', 'f', 'a', 'v', 'i', 'f' };
    /* brand compatibilis ultra magnitudinem capsae declaratam */
    constans i8 extra_capsam[] = {
        0, 0, 0, 16, 'f', 't', 'y', 'p', 'i', 's', 'o', 'm',
        0, 0, 0, 0, 'h', 'e', 'i', 'c' };
    constans i8 video[] = {
        0, 0, 0, 20, 'f', 't', 'y', 'p', 'i', 's', 'o', 'm',
        0, 0, 0, 0, 'm', 'p', '4', '1' };
    constans i8 webp[] = {
        'R', 'I', 'F', 'F', 0x24, 0, 0, 0, 'W', 'E', 'B', 'P' };
    constans i8 sonus[] = {
        'R', 'I', 'F', 'F', 0x24, 0, 0, 0, 'W', 'A', 'V', 'E' };
    constans i8 gif_vetus[]   = { 'G', 'I', 'F', '8', '7', 'a' };
    constans i8 gif_novus[]   = { 'G', 'I', 'F', '8', '9', 'a' };
    constans i8 gif_falsus[]  = { 'G', 'I', 'F', '8', '8', 'a' };
    constans i8 bmp[] = {
        'B', 'M', 0x3A, 0, 0, 0, 0, 0, 0, 0, 0x36, 0, 0, 0 };
    constans i8 tiff_parvum[] = { 'I', 'I', 0x2A, 0 };
    constans i8 tiff_magnum[] = { 'M', 'M', 0, 0x2A };

    (vacuum)c;
    CREDO_AEQUALIS_I32(FORMA(jpeg), (i32)IMAGO_FORMA_JPEG);
    CREDO_AEQUALIS_I32(FORMA(jpeg_brevis), (i32)IMAGO_FORMA_IGNOTA);
    CREDO_AEQUALIS_I32(FORMA(png), (i32)IMAGO_FORMA_PNG);
    CREDO_AEQUALIS_I32(FORMA(heif), (i32)IMAGO_FORMA_HEIF);
    CREDO_AEQUALIS_I32(FORMA(generica_heif), (i32)IMAGO_FORMA_HEIF);
    CREDO_AEQUALIS_I32(FORMA(generica_sola), (i32)IMAGO_FORMA_HEIF);
    CREDO_AEQUALIS_I32(FORMA(avif), (i32)IMAGO_FORMA_AVIF);
    CREDO_AEQUALIS_I32(FORMA(avis), (i32)IMAGO_FORMA_AVIF);
    CREDO_AEQUALIS_I32(FORMA(generica_avif), (i32)IMAGO_FORMA_AVIF);
    CREDO_AEQUALIS_I32(FORMA(extra_capsam), (i32)IMAGO_FORMA_IGNOTA);
    CREDO_AEQUALIS_I32(FORMA(video), (i32)IMAGO_FORMA_IGNOTA);
    CREDO_AEQUALIS_I32(FORMA(webp), (i32)IMAGO_FORMA_WEBP);
    CREDO_AEQUALIS_I32(FORMA(sonus), (i32)IMAGO_FORMA_IGNOTA);
    CREDO_AEQUALIS_I32(FORMA(gif_vetus), (i32)IMAGO_FORMA_GIF);
    CREDO_AEQUALIS_I32(FORMA(gif_novus), (i32)IMAGO_FORMA_GIF);
    CREDO_AEQUALIS_I32(FORMA(gif_falsus), (i32)IMAGO_FORMA_IGNOTA);
    CREDO_AEQUALIS_I32(FORMA(bmp), (i32)IMAGO_FORMA_BMP);
    CREDO_AEQUALIS_I32(FORMA(tiff_parvum), (i32)IMAGO_FORMA_TIFF);
    CREDO_AEQUALIS_I32(FORMA(tiff_magnum), (i32)IMAGO_FORMA_TIFF);
    CREDO_AEQUALIS_I32((i32)imago_forma_agnoscere(NIHIL, ZEPHYRUM),
        (i32)IMAGO_FORMA_IGNOTA);
}


/* ==================================================
 * Breves: numquam ultra datum + mensura
 * ================================================== */

/* Praefixum signi in fine areae, canarius statim post eum. Si
 * agnitio canarium legeret, aliquis valor eius responsum mutaret. */
interior vacuum
_breves_probare (
    CredoContextus* c)
{
    constans i8 png[] = {
        0x89, 'P', 'N', 'G', 0x0D, 0x0A, 0x1A, 0x0A };
    constans i8 heif[] = {
        0, 0, 0, 16, 'f', 't', 'y', 'p', 'h', 'e', 'i', 'c',
        0, 0, 0, 0 };
    constans i8 webp[] = {
        'R', 'I', 'F', 'F', 0x24, 0, 0, 0, 'W', 'E', 'B', 'P' };
    constans i8 gif[] = { 'G', 'I', 'F', '8', '9', 'a' };
    constans i8 bmp[] = {
        'B', 'M', 0x3A, 0, 0, 0, 0, 0, 0, 0, 0x36, 0, 0, 0 };
     constans i8  tiff[] = { 'I', 'I', 0x2A, 0 };
     constans i8  jpeg[] = { 0xFF, 0xD8, 0xFF, 0xE0 };
     constans i8* signa[VII];
             i32  longitudines[VII];
             i32  mensurae[IV];
             i32 s, m, v;
             i8* area;

    signa[0] = png;   longitudines[0] = (i32)magnitudo(png);
    signa[1] = heif;  longitudines[1] = (i32)magnitudo(heif);
    signa[2] = webp;  longitudines[2] = (i32)magnitudo(webp);
    signa[3] = gif;   longitudines[3] = (i32)magnitudo(gif);
    signa[4] = bmp;   longitudines[4] = (i32)magnitudo(bmp);
    signa[5] = tiff;  longitudines[5] = (i32)magnitudo(tiff);
    signa[6] = jpeg;  longitudines[6] = (i32)magnitudo(jpeg);
    mensurae[0] = ZEPHYRUM;
    mensurae[1] = I;
    mensurae[2] = III;
    mensurae[3] = VII;

    area = (i8*)piscina_allocare(c->piscina, (memoriae_index)XVI);
    CREDO_NECESSE_NON_NIHIL(area);

    per (s = ZEPHYRUM; s < (i32)VII; s++)
    {
        per (m = ZEPHYRUM; m < (i32)IV; m++)
        {
            i32 mensura;
            i32 responsum_primum;
            b32 constans_manet;

            mensura = mensurae[m];
            si (mensura > longitudines[s])
            {
                perge;
            }
            memcpy(area, signa[s], (size_t)mensura);
            responsum_primum  = ZEPHYRUM;
            constans_manet    = VERUM;
            per (v = ZEPHYRUM; v <= (i32)CCLV; v++)
            {
                i32 responsum;

                area[mensura] = (i8)v;
                responsum = (i32)imago_forma_agnoscere(area, mensura);
                si (v == ZEPHYRUM)
                {
                    responsum_primum = responsum;
                }
                alioquin si (responsum != responsum_primum)
                {
                    constans_manet = FALSUM;
                }
            }
            CREDO_VERUM(constans_manet);
            /* praefixum brevius signo integro numquam formam dat,
             * praeter JPEG cuius signum III octetis constat */
            si (s != (i32)VI || mensura < (i32)III)
            {
                CREDO_AEQUALIS_I32((i32)responsum_primum,
                    (i32)IMAGO_FORMA_IGNOTA);
            }
            alioquin
            {
                CREDO_AEQUALIS_I32((i32)responsum_primum,
                    (i32)IMAGO_FORMA_JPEG);
            }
        }
    }
}


/* ==================================================
 * Tituli
 * ================================================== */

interior vacuum
_tituli_probare (
    CredoContextus* c)
{
    i32 a, b;

    (vacuum)c;
    per (a = (i32)IMAGO_FORMA_IGNOTA; a <= (i32)IMAGO_FORMA_TIFF; a++)
    {
        constans character* t = imago_forma_titulus((ImagoForma)a);

        CREDO_NECESSE_NON_NIHIL(t);
        CREDO_VERUM(t[0] != '\0');
        per (b = ZEPHYRUM; b < a; b++)
        {
            CREDO_VERUM(strcmp(t,
                imago_forma_titulus((ImagoForma)b)) != ZEPHYRUM);
        }
    }
    CREDO_VERUM(strcmp(imago_forma_titulus(IMAGO_FORMA_WEBP), "WebP")
        == ZEPHYRUM);
    CREDO_VERUM(strcmp(imago_forma_titulus(IMAGO_FORMA_IGNOTA),
        "ignota") == ZEPHYRUM);

    per (a = (i32)IMAGO_STATUS_BENE; a <= (i32)IMAGO_STATUS_FILUM; a++)
    {
        constans character* t = imago_status_titulus((ImagoStatus)a);

        CREDO_NECESSE_NON_NIHIL(t);
        CREDO_VERUM(t[0] != '\0');
        per (b = ZEPHYRUM; b < a; b++)
        {
            CREDO_VERUM(strcmp(t,
                imago_status_titulus((ImagoStatus)b)) != ZEPHYRUM);
        }
    }
    /* valor extra enumerationem: titulus, non NIHIL */
    CREDO_NON_NIHIL(imago_status_titulus((ImagoStatus)XCIX));
    CREDO_NON_NIHIL(imago_forma_titulus((ImagoForma)XCIX));
}


/* ==================================================
 * Partes: clausura decodificatorem nullum trahit
 * ================================================== */

interior vacuum
_partes_probare (
    CredoContextus* c)
{
     constans character* argumenta[IV];
      ProcessusResultus  resultus;
                 chorda  partes;

    argumenta[0] = "./bin/aedilis";
    argumenta[1] = "lib/imago_forma.c";
    argumenta[2] = "--partes";
    argumenta[3] = NIHIL;
    resultus = processus_exsequi(argumenta, (i32)XXX * (i32)M,
        c->piscina);
    CREDO_NECESSE(resultus.successus);
    CREDO_AEQUALIS_I32(resultus.codex_exitus, ZEPHYRUM);

    /* TSV: O obiecta, C capita, S systemata, V vendores */
    partes = resultus.effusio;
    CREDO_NECESSE(partes.mensura > ZEPHYRUM);
    CREDO_VERUM(chorda_continet(partes,
        chorda_ex_literis("C\tinclude/imago_forma.h", c->piscina)));
    CREDO_FALSUM(chorda_continet(partes,
        chorda_ex_literis("imago_jpeg", c->piscina)));
    CREDO_FALSUM(chorda_continet(partes,
        chorda_ex_literis("imago_png_lector", c->piscina)));
    CREDO_FALSUM(chorda_continet(partes,
        chorda_ex_literis("stb", c->piscina)));
}


hic_manens constans CredoSectio SECTIONES[] = {
    { "signa", _signa_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "breves", _breves_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "tituli", _tituli_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "partes", _partes_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("imago_forma", SECTIONES);
}
