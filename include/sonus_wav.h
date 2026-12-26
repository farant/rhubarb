/* sonus_wav.h - Exempla soni in plagulam WAV (RIFF, PCM XVI bitorum)
 *
 * Forma imago_png: codificare = computatio PURA in octetos (sine
 * plagula probabilis), scribere = commoditas (codificare + filum).
 * Separatum a sonus.c, ut primitiva sine I/O maneant.
 *
 * Exitus: PCM integer XVI bitorum signatus, 'little-endian', mono aut
 * stereo intertextus (L R L R ...), caput XLIV octetorum. Exemplum f32
 * x -> rotundatum(x * 32767), extra [-1, 1] COERCETUR (numquam
 * circumvolvitur - crepitus maximus). Symmetricum: -1 -> -32767.
 *
 * Usus: auditio (tools/auditio.c), aurea probationum, exportatio
 * replay. Lectio frequentiam non convertit (auris-spec VII); qui
 * aliam vult, sonus_wav_frequentiam_convertere vocat.
 *
 * LECTIO (auris-spec III, D11): decodificare = computatio PURA ex
 * octetis, legere = commoditas (filum_legere_totum + decodificare).
 * Accipit PCM XVI et XXIV bitorum, fluitans XXXII (IEEE), utrumque
 * etiam intra WAVE_FORMAT_EXTENSIBLE; canales I aut II; frequentiam
 * quamlibet. Fragmenta ignota (LIST, fact, bext ...) praetereuntur,
 * octetus impletionis post fragmentum imparis longitudinis servatur.
 * Exitus: f32 intercalata (forma scriptoris).
 *   XVI bitorum: codex / 32767 - iter rotundum EXACTUM cum scriptore
 *     (symmetricus); -32768 paulo infra -1 legitur et servatur.
 *   XXIV bitorum: codex / 8388607, idem.
 *   fluitans: valores ipsi, etiam ultra [-1, 1] et NaN/inf - tonsura
 *     et vitia visibilia manent (auris ea numerat, non lector).
 * Cetera RECUSANTUR causa nominata (quid inventum sit): VIII aut
 * XXXII bitorum integri, canales plures quam II, compressio,
 * fragmentum 'data' ultra plagulam, 'fmt ' absens, non RIFF/WAVE.
 * Recusatio nihil in SonusWav scribit; numquam ruina.
 *
 * USUS:
 *   chorda octeti = sonus_wav_codificare(x, n, I, SONUS_FREQUENTIA,
 *                                        piscina);
 *   si (!sonus_wav_scribere("/tmp/radius.wav", x, n, I,
 *                           SONUS_FREQUENTIA, piscina)) ...
 */
/* <aedilis corpus="lib/sonus_wav.c"/> */
#ifndef SONUS_WAV_H
#define SONUS_WAV_H

#include "latina.h"
#include "chorda.h"
#include "piscina.h"
#include "chorda_aedificator.h"

#define SONUS_WAV_CAPUT XLIV   /* octeti capitis RIFF/fmt/data */

/* quadra = exempla per canalem (stereo: quadrum = L + R); exempla
 * habet quadra x canales valores. canales I aut II, frequentia > 0;
 * aliter chorda mensurae 0. Mensura successus = XLIV + quadra x
 * canales x II */
chorda
sonus_wav_codificare (
    constans f32* exempla,
             i32  quadra,
             i32  canales,
             i32  frequentia,
         Piscina* piscina);

/* codificare + filum_scribere (via filum - examen 96); FALSUM si
 * codificatio aut scriptio deficit */
b32
sonus_wav_scribere (
    constans character* via,
          constans f32* exempla,
                   i32  quadra,
                   i32  canales,
                   i32  frequentia,
               Piscina* piscina);


/* ==================================================
 * LECTIO
 * ================================================== */

nomen structura {
    f32* exempla;     /* intercalata, quadra x canales (e piscina) */
    i32  quadra;      /* exempla per canalem */
    i32  canales;     /* I aut II */
    i32  frequentia;  /* exempla per secundum, ut in plagula */
} SonusWav;

/* octeti plagulae WAV -> exempla. FALSUM: forma non accepta (causa
 * scripta, si causa non NIHIL), memoria deest; exitus intactus */
b32
sonus_wav_decodificare (
                chorda  octeti,
               Piscina* piscina,
              SonusWav* exitus,
     ChordaAedificator* causa);

/* filum_legere_totum + decodificare; via absens aut legi non potest =
 * FALSUM, causa viam nominat */
b32
sonus_wav_legere (
    constans character* via,
               Piscina* piscina,
              SonusWav* exitus,
     ChordaAedificator* causa);


/* ==================================================
 * CONVERSIO FREQUENTIAE
 * ================================================== */

/* Exempla ad frequentiam aliam (44100 aut 96000 -> 48000). Sinus
 * cardinalis fenestratus (Blackman-Harris, XVI transitus per zephyrum
 * utrimque), tabula polyphasica: phases = ad / mcd(ex, ad). Cum
 * frequentia CADIT, limes coli ad Nyquist novam descendit (nucleus
 * latior), ne acuta replicentur. Lucrum in frequentia zephyra I
 * exacte (quaeque phasis ad summam I aequatur). Ultra fines fontis
 * silentium sumitur. Canales servantur, quisque separatim.
 *
 * quadra exitus = sursum(quadra fontis x ad / ex).
 *
 * FALSUM (exitus intactus): fons aut exitus NIHIL, canales non I aut
 * II, frequentia aliqua 0, phases plures quam
 * SONUS_WAV_CONVERSIO_VICES (frequentiae inter se alienae), memoria
 * deest. Frequentiae pares: exempla copiantur. Fons non mutatur;
 * exitus e piscina. */
#define SONUS_WAV_CONVERSIO_TRANSITUS  XVI
#define SONUS_WAV_CONVERSIO_VICES     4096

b32
sonus_wav_frequentiam_convertere (
    constans SonusWav* fons,
                  i32  frequentia,
              Piscina* piscina,
             SonusWav* exitus);

#endif /* SONUS_WAV_H */
