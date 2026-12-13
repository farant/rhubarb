/* probatio_imago_caricare.c - imago.h super decodificatores domus
 * (imago T12): missio ex forma, formae agnitae non decodificatae,
 * ex_file per filum, mensurae ex capite, lector fasciarum, clausura
 * sine stb_image (bin/aedilis --partes), arithmetica integra sola (D3).
 */
/* <aedilis instrumentum="bin/aedilis"/> */
#include "latina.h"
#include "piscina.h"
#include "chorda.h"
#include "credo.h"
#include "filum.h"
#include "processus.h"
#include "imago.h"
#include "imago_jpeg.h"
#include "imago_png_lector.h"
#include <stdio.h>
#include <string.h>

#define FIXUM_JPEG "probationes/fixa/imago_jpeg/gradus_2x2_q50.jpg"
#define FIXUM_PNG  "probationes/fixa/imago_png/rgba8.png"


/* ==================================================
 * Auxilia
 * ================================================== */

interior b32
_imagines_aequales (
    constans Imago* a,
    constans Imago* b)
{
    redde a->pixela != NIHIL && b->pixela != NIHIL
        && a->latitudo == b->latitudo && a->altitudo == b->altitudo
        && memcmp(a->pixela, b->pixela, (size_t)a->latitudo
               * (size_t)a->altitudo * IV) == ZEPHYRUM;
}

interior b32
_continet (
        CredoContextus* c,
                chorda  textus,
    constans character* quaesitum)
{
    redde textus.datum != NIHIL
        && chorda_continet(textus, chorda_ex_literis(quaesitum,
               c->piscina));
}


/* ==================================================
 * Sectiones
 * ================================================== */

/* forma ex octetis -> decodificator suus; fructus == eius ipsius */
interior vacuum
_dispatch_probare (
    CredoContextus* c)
{
    constans character* viae[II] = { FIXUM_JPEG, FIXUM_PNG };
                   i32  k;

    per (k = 0; k < II; k++)
    {
               chorda d = filum_legere_totum(viae[k], c->piscina);
        ImagoOptiones optiones;
         ImagoRelatio relatio;
         ImagoRelatio propria;
                Imago imago;
         ImagoFructus fructus;
          ImagoStatus status;

        CREDO_NECESSE_NON_NIHIL(d.datum);
        memset(&optiones, ZEPHYRUM, magnitudo(optiones));
        status = k == 0
            ? imago_jpeg_decodere(d.datum, (i32)d.mensura, &optiones,
                  c->piscina, &imago, &propria)
            : imago_png_lector_decodere(d.datum, (i32)d.mensura,
                  &optiones, c->piscina, &imago, &propria);
        CREDO_AEQUALIS_I32((i32)status, (i32)IMAGO_STATUS_BENE);

        fructus = imago_caricare_ex_memoria(d.datum, (i32)d.mensura,
            c->piscina);
        CREDO_VERUM(fructus.successus);
        CREDO_AEQUALIS_I32((i32)fructus.status, (i32)IMAGO_STATUS_BENE);
        CREDO_VERUM(_imagines_aequales(&fructus.imago, &imago));

        fructus = imago_caricare_optionibus(d.datum, (i32)d.mensura,
            NIHIL, c->piscina, &relatio);
        CREDO_VERUM(fructus.successus);
        CREDO_VERUM(_imagines_aequales(&fructus.imago, &imago));
        CREDO_AEQUALIS_I32(relatio.versio, IMAGO_DECODIFICATOR_VERSIO);
        CREDO_AEQUALIS_I32((i32)relatio.forma,
            (i32)(k == 0 ? IMAGO_FORMA_JPEG : IMAGO_FORMA_PNG));
    }
}

/* ftyp heic: agnita, non decodificata; error HEIF nominat */
interior vacuum
_heif_probare (
    CredoContextus* c)
{
    hic_manens constans i8 CAPSA_HEIF[XXIV] = {
        0x00, 0x00, 0x00, 0x18, 'f', 't', 'y', 'p', 'h', 'e', 'i', 'c',
        0x00, 0x00, 0x00, 0x00, 'm', 'i', 'f', '1', 'h', 'e', 'i',
            'c' };
     ImagoFructus fructus;
     ImagoRelatio relatio;
      ImagoStatus status;
              i32 l = VII;
              i32 a = VII;

    fructus = imago_caricare_ex_memoria(CAPSA_HEIF, XXIV, c->piscina);
    CREDO_FALSUM(fructus.successus);
    CREDO_AEQUALIS_I32((i32)fructus.status,
        (i32)IMAGO_STATUS_FORMA_NON_DECODIFICATA);
    CREDO_VERUM(_continet(c, fructus.error, "HEIF"));
    CREDO_FALSUM(_continet(c, fructus.error, "stb"));

    status = imago_caput(CAPSA_HEIF, XXIV, &relatio);
    CREDO_AEQUALIS_I32((i32)status,
        (i32)IMAGO_STATUS_FORMA_NON_DECODIFICATA);
    CREDO_AEQUALIS_I32((i32)relatio.forma, (i32)IMAGO_FORMA_HEIF);
    CREDO_FALSUM(imago_mensuras_ex_memoria(CAPSA_HEIF, XXIV, &l, &a));
    CREDO_AEQUALIS_I32(l, 0);
    CREDO_AEQUALIS_I32(a, 0);
}

interior vacuum
_ignota_probare (
    CredoContextus* c)
{
    hic_manens constans i8 FORTUITA[XVI] = {
        0x3A, 0x91, 0x07, 0xC4, 0x5E, 0x22, 0xB8, 0x6D, 0x10, 0xF3,
        0x4B, 0x99, 0x0E, 0x77, 0xA2, 0x58 };
    ImagoFructus fructus;

    fructus = imago_caricare_ex_memoria(FORTUITA, XVI, c->piscina);
    CREDO_FALSUM(fructus.successus);
    CREDO_AEQUALIS_I32((i32)fructus.status,
        (i32)IMAGO_STATUS_FORMA_IGNOTA);
    CREDO_VERUM(fructus.error.mensura > 0);

    /* NIHIL et mensura nulla: recusatio, non ruina */
    fructus = imago_caricare_ex_memoria(NIHIL, 0, c->piscina);
    CREDO_FALSUM(fructus.successus);
    CREDO_AEQUALIS_I32((i32)fructus.status,
        (i32)IMAGO_STATUS_TRUNCATUM);
}

interior vacuum
_ex_file_probare (
    CredoContextus* c)
{
    constans character* viae[II] = { FIXUM_JPEG, FIXUM_PNG };
    constans character* absens =
        "probationes/fixa/imago_png/absens.png";
          ImagoFructus fructus;
          ImagoFructus memoria;
                   i32 k;

    per (k = 0; k < II; k++)
    {
        chorda d = filum_legere_totum(viae[k], c->piscina);

        CREDO_NECESSE_NON_NIHIL(d.datum);
        fructus = imago_caricare_ex_file(viae[k], c->piscina);
        memoria = imago_caricare_ex_memoria(d.datum, (i32)d.mensura,
            c->piscina);
        CREDO_VERUM(fructus.successus);
        CREDO_VERUM(_imagines_aequales(&fructus.imago, &memoria.imago));
    }
    fructus = imago_caricare_ex_file(absens, c->piscina);
    CREDO_FALSUM(fructus.successus);
    CREDO_AEQUALIS_I32((i32)fructus.status, (i32)IMAGO_STATUS_FILUM);
    CREDO_VERUM(_continet(c, fructus.error, absens));
}

interior vacuum
_mensuras_probare (
    CredoContextus* c)
{
    chorda j = filum_legere_totum(FIXUM_JPEG, c->piscina);
    chorda p = filum_legere_totum(FIXUM_PNG, c->piscina);
       i32 l = 0;
       i32 a = 0;

    CREDO_NECESSE_NON_NIHIL(j.datum);
    CREDO_NECESSE_NON_NIHIL(p.datum);
    CREDO_VERUM(imago_mensuras_ex_memoria(j.datum, (i32)j.mensura, &l,
        &a));
    CREDO_AEQUALIS_I32(l, XCVI);
    CREDO_AEQUALIS_I32(a, LXIV);
    CREDO_VERUM(imago_mensuras_ex_memoria(p.datum, (i32)p.mensura, &l,
        &a));
    CREDO_AEQUALIS_I32(l, XIII);
    CREDO_AEQUALIS_I32(a, VII);
    CREDO_VERUM(imago_mensuras_ex_file(FIXUM_JPEG, &l, &a));
    CREDO_AEQUALIS_I32(l, XCVI);
    CREDO_AEQUALIS_I32(a, LXIV);
    CREDO_FALSUM(imago_mensuras_ex_file("probationes/absens.jpg", &l,
        &a));
    CREDO_AEQUALIS_I32(l, 0);
    CREDO_AEQUALIS_I32(a, 0);
    /* caput truncatum ante SOF */
    CREDO_FALSUM(imago_mensuras_ex_memoria(j.datum, XX, &l, &a));
}

/* lector scala IV: fasciae concatenatae == imago_caricare_optionibus */
interior vacuum
_lector_probare (
    CredoContextus* c)
{
    constans character* viae[II] = { FIXUM_JPEG, FIXUM_PNG };
                   i32  k;

    per (k = 0; k < II; k++)
    {
              chorda  d = filum_legere_totum(viae[k], c->piscina);
       ImagoOptiones  optiones;
        ImagoRelatio  relatio;
        ImagoFructus  tota;
         ImagoLector* lector;
         ImagoFascia  fascia;
                  i8* collecta;
                 i32  versus = 0;
                 i32  gradus;

        CREDO_NECESSE_NON_NIHIL(d.datum);
        memset(&optiones, ZEPHYRUM, magnitudo(optiones));
        optiones.scala = k == 0 ? IV : I;
        tota = imago_caricare_optionibus(d.datum, (i32)d.mensura,
            &optiones, c->piscina, NIHIL);
        CREDO_NECESSE(tota.successus);
        lector = imago_lectorem_aperire(d.datum, (i32)d.mensura,
            &optiones, c->piscina, &relatio);
        CREDO_NECESSE_NON_NIHIL(lector);
        CREDO_AEQUALIS_I32(relatio.latitudo, tota.imago.latitudo);
        gradus   = tota.imago.latitudo * IV;
        collecta = (i8*)piscina_allocare(c->piscina,
            (memoriae_index)(gradus * tota.imago.altitudo));
        dum (imago_lector_fascia(lector, &fascia))
        {
            CREDO_AEQUALIS_I32(fascia.linea_prima, versus);
            memcpy(collecta + fascia.linea_prima * gradus,
                fascia.pixela,
                (size_t)(fascia.lineae * gradus));
            versus += fascia.lineae;
        }
        CREDO_AEQUALIS_I32((i32)relatio.status, (i32)IMAGO_STATUS_BENE);
        CREDO_AEQUALIS_I32(versus, tota.imago.altitudo);
        CREDO_VERUM(memcmp(collecta, tota.imago.pixela,
            (size_t)(gradus * tota.imago.altitudo)) == ZEPHYRUM);
    }
}

/* instrumentum quod imagines legit: clausura sine stb_image */
interior vacuum
_partes_probare (
    CredoContextus* c)
{
    constans character* argumenta[IV];
     ProcessusResultus  resultus;

    argumenta[0] = "./bin/aedilis";
    argumenta[1] = "tools/icones_instrumentum.c";
    argumenta[2] = "--partes";
    argumenta[3] = NIHIL;
    resultus = processus_exsequi(argumenta, (i32)XXX * (i32)M,
        c->piscina);
    CREDO_NECESSE(resultus.successus);
    CREDO_AEQUALIS_I32(resultus.codex_exitus, ZEPHYRUM);
    CREDO_NECESSE(resultus.effusio.mensura > ZEPHYRUM);
    CREDO_VERUM(_continet(c, resultus.effusio, "O\tlib/imago_jpeg.c"));
    CREDO_VERUM(_continet(c, resultus.effusio,
        "O\tlib/imago_png_lector.c"));
    CREDO_FALSUM(_continet(c, resultus.effusio, "stb"));
}

/* D3: nulla arithmetica fluitans in decodificatoribus (verbum
 * integrum, etiam in commentariis) */
interior vacuum
_integra_probare (
    CredoContextus* c)
{
    constans character* viae[III] = {
        "lib/imago_jpeg.c", "lib/imago_png_lector.c",
            "lib/imago_forma.c"
    };
    constans character* vetita[V] = {
        "f32", "f64", "float", "double", "math.h" };
    i32 k;

    per (k = 0; k < III; k++)
    {
        chorda fons = filum_legere_totum(viae[k], c->piscina);
           i32 v;

        CREDO_NECESSE_NON_NIHIL(fons.datum);
        per (v = 0; v < V; v++)
        {
            i32 n = (i32)strlen(vetita[v]);
            i32 i;
            i32 inventa = 0;

            per (i = 0; i + n <= (i32)fons.mensura; i++)
            {
                b32 ante = i == 0
                    || !((fons.datum[i - I] >= 'a'
                          && fons.datum[i - I] <= 'z')
                         || fons.datum[i - I] == '_');
                b32 post = i + n == (i32)fons.mensura
                    || !((fons.datum[i + n] >= 'a'
                          && fons.datum[i + n] <= 'z')
                         || (fons.datum[i + n] >= '0'
                             && fons.datum[i + n] <= '9')
                         || fons.datum[i + n] == '_');

                si (   ante && post && memcmp(fons.datum + i, vetita[v],
                    (size_t)n) == ZEPHYRUM)
                {
                    inventa++;
                }
            }
            si (inventa > 0)
            {
                imprimere("  %s: '%s' %u\n", viae[k], vetita[v],
                    (insignatus integer)inventa);
            }
            CREDO_AEQUALIS_I32(inventa, 0);
        }
    }
}


hic_manens constans CredoSectio SECTIONES[] = {
    { "dispatch", _dispatch_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "heif", _heif_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "ignota", _ignota_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "ex file", _ex_file_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "mensurae", _mensuras_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "lector", _lector_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "partes", _partes_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "integra", _integra_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("imago_caricare", SECTIONES);
}
