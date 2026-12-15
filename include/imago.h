/* imago.h - imagines e filis legere (image loading, decoding)
 *
 * Abstractio pro caricare imagines ex file vel memoria: JPEG et PNG.
 * Forma ex octetis primis agnoscitur (imago_forma.h) et ad
 * decodificatorem domus mittitur (imago_jpeg.h, imago_png_lector.h).
 * Formae agnitae sed non decodificatae (HEIF, AVIF, WebP, GIF, BMP, TIFF)
 * cum IMAGO_STATUS_FORMA_NON_DECODIFICATA recusantur, forma in errore
 * nominata.
 *
 * Quattuor functiones antiquae signaturas suas servant (spec D7);
 * novae iuxta eas: optiones (scala, limites, index segmentorum),
 * status, lector fasciarum. Lector clausuram non habet: piscina omnia
 * possidet.
 */

#ifndef IMAGO_H
#define IMAGO_H

#include "latina.h"
#include "chorda.h"
#include "piscina.h"
#include "imago_typus.h"   /* Imago ipsa - typus decodificatorem non trahit */
#include "imago_forma.h"   /* status, optiones, relatio, fascia */


/* ============================================================
 * Typi
 * ============================================================ */

/*
 * ImagoFructus - Fructus operationis caricare
 */
nomen structura {
            b32 successus; /* VERUM si carricatio successit */
          Imago imago;     /* Imago carricata (si successus) */
         chorda error;     /* Nuntius erroris (si non successus) */
    ImagoStatus status; /* IMAGO_STATUS_BENE si successus */
} ImagoFructus;

/*
 * ImagoLector - fasciae versuum ex imagine quavis (JPEG aut PNG)
 */
nomen structura ImagoLector ImagoLector;


/* ============================================================
 * Functiones
 * ============================================================ */

/*
 * imago_caricare_ex_file - Caricare imaginem ex file
 *
 * @via:     Via ad file (JPEG aut PNG); per filum legitur
 * @piscina: Piscina pro allocare pixela
 *
 * Redde: ImagoFructus cum successus=VERUM si bene, alioquin error
 */
ImagoFructus
imago_caricare_ex_file (
    constans character* via,
               Piscina* piscina);

/*
 * imago_caricare_ex_memoria - Caricare imaginem ex buffer memoriae
 *
 * @datum:   Pointer ad datum imaginis
 * @mensura: Mensura datorum in bytes
 * @piscina: Piscina pro allocare pixela
 *
 * Redde: ImagoFructus cum successus=VERUM si bene, alioquin error
 */
ImagoFructus
imago_caricare_ex_memoria (
    constans i8* datum,
            i32  mensura,
        Piscina* piscina);

/*
 * imago_mensuras_ex_file / _ex_memoria - latitudo et altitudo SINE
 * decodificatione: caput solum legitur (PNG IHDR, JPEG SOF...), nulla
 * pixela allocantur. FALSUM si file abest aut forma ignota (tunc
 * *latitudo = *altitudo = 0).
 */
b32
imago_mensuras_ex_file (
    constans character* via,
                   i32* latitudo,
                   i32* altitudo);

b32
imago_mensuras_ex_memoria (
    constans i8* datum,
            i32  mensura,
            i32* latitudo,
            i32* altitudo);


/* ============================================================
 * Functiones novae (spec IV, D7)
 * ============================================================ */

/*
 * imago_caricare_optionibus - ut imago_caricare_ex_memoria, cum
 * optionibus (NIHIL = omnia nulla) et relatione plena (NIHIL licet):
 * scala, limites ante allocationem, index segmentorum, notae.
 */
ImagoFructus
imago_caricare_optionibus (
               constans i8* datum,
                       i32  mensura,
    constans ImagoOptiones* optiones,
                   Piscina* piscina,
              ImagoRelatio* relatio);

/*
 * imago_caput - forma et mensurae ex capite solo (SOF / IHDR); nihil
 * allocat. FORMA_NON_DECODIFICATA pro formis agnitis non decodificatis.
 */
ImagoStatus
imago_caput (
     constans i8* datum,
             i32  mensura,
    ImagoRelatio* relatio);

/*
 * imago_lectorem_aperire / imago_lector_fascia - imaginem fascia post
 * fasciam legere (reductor super fascias apicem memoriae parvum tenet).
 * NIHIL si recusatum; fascia FALSUM in fine aut recusatione
 * (relatio->status dicit utrum).
 */
ImagoLector*
imago_lectorem_aperire (
               constans i8* datum,
                       i32  mensura,
    constans ImagoOptiones* optiones,
                   Piscina* piscina,
              ImagoRelatio* relatio);

b32
imago_lector_fascia (
    ImagoLector* lector,
    ImagoFascia* fascia);

#endif /* IMAGO_H */
