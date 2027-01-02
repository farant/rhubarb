/* sonus_plagula.h - PLAGULA SONI cuiusvis formae: WAV aut QOA
 *
 * Ludus sonum titulo nominat ("ventus"); haec unitas plagulam invenit
 * et legit, ludus formam nescit.
 *
 * QUAE PRAESTET: in loco eodem FONS.qoa ante FONS.wav quaeritur. Ergo
 * originalia WAV iuxta copias compressas integra manent, et ludus
 * copias legit. WAV mutata ut audiatur: tools/soni_comprimere.sh copiam
 * renovat (aut copia tollitur: tum WAV legitur).
 *
 * LECTIO ex OCTETIS primis iudicat ("qoaf" aut RIFF), non ex titulo.
 *
 * USUS:
 *   si (sonus_plagulam_invenire(&bibliotheca, "ventus", NIHIL, via,
 *           magnitudo(via)))
 *       sonus_plagulam_legere(via, 45, piscina, &wav, NIHIL);
 */
/* <aedilis corpus="lib/sonus_plagula.c"/> */
#ifndef SONUS_PLAGULA_H
#define SONUS_PLAGULA_H

#include "latina.h"
#include "bibliotheca_rerum.h"
#include "chorda_aedificator.h"
#include "piscina.h"
#include "sonus_wav.h"

#define SONUS_PLAGULA_FONS_MAXIMUS C   /* litterae tituli */

/* DIRECTORIUM/FONS.qoa, deinde .wav. FALSUM: neutra est aut via non
 * capitur; 'via' tum .wav exspectatam fert (ad nuntium) aut "" */
b32
sonus_plagulam_in_directorio_invenire (
    constans character* directorium,
    constans character* fons,
             character* via,
                   i32  mensura);

/* RADIX/assets__communia/soni/FONS, deinde directorium 'vetus' (aut
 * NIHIL). Exitus ut supra */
b32
sonus_plagulam_invenire (
    constans BibliothecaRerum* bibliotheca,
           constans character* fons,
           constans character* vetus,
                    character* via,
                          i32  mensura);

/* exempla f32 intercalata, canales et frequentia ut in plagula.
 * 'secundae' > 0: pars prima sola (ex QOA cetera nec decodificantur);
 * 0 = tota. FALSUM: causa scripta (si non NIHIL), exitus intactus */
b32
sonus_plagulam_legere (
    constans character* via,
                   i32  secundae,
               Piscina* piscina,
              SonusWav* exitus,
     ChordaAedificator* causa);

#endif /* SONUS_PLAGULA_H */
