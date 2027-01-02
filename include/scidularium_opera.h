/* scidularium_opera.h - PICTURAE LIBRORUM IN FILIS OPERARIIS
 *
 * Quod diu computatur (plagulas legere, typaria secare, materias
 * generare) per opifices.h fit, ne quadrum haereat. Vocans octetos
 * plagularum legit et mittit (COPIANTUR: R1), exitum metit, texturam
 * ipse creat: nec canalis nec machina in operario tangitur.
 *
 * Idem ingressus idem exitus quodcumque filum currit (R8).
 */
#ifndef SCIDULARIUM_OPERA_H
#define SCIDULARIUM_OPERA_H

/* <aedilis corpus="lib/scidularium_opera.c"/> */

#include "latina.h"
#include "chorda.h"
#include "imago_typus.h"
#include "opifices.h"
#include "piscina.h"
#include "typarium.h"

#define SCIDULARII_OPERIS_FONTES  III

nomen enumeratio {
    SCIDULARII_OPUS_FRONTIS = ZEPHYRUM, /* ad fenestram scidulae
                                         * @latitudo latae */
    SCIDULARII_OPUS_UMBRAE,     /* ad loculum @latitudo latum */
    SCIDULARII_OPUS_TYPARII,
    SCIDULARII_OPUS_CHARTAE,    /* ut est */
    SCIDULARII_OPUS_MENSAE,     /* color, normales, asperitates */
    SCIDULARII_OPUS_ORNAMENTORUM,       /* angulus, dorsum; utrumque
                                         * deesse licet */
    SCIDULARII_OPUS_TITULI,     /* fons primus PIXELA sunt, @latitudo x
                                 * @altitudo, non plagula */
    SCIDULARII_OPUS_CORII,
    SCIDULARII_OPUS_LIGNI,
    SCIDULARII_OPUS_TOFI
} ScidulariumOpusGenus;

nomen structura {
    ScidulariumOpusGenus genus;
                     i32 latitudo;
                     i32 altitudo;
        TypariumOptiones typarium;
} ScidulariumPetitio;

nomen structura {
                  Imago  imago;         /* pixela NIHIL: defecit */
                  Imago  normales;      /* mensarum et materiarum */
     constans character* causa;         /* Anglice, aut NIHIL */
} ScidulariumFructus;

/* Semel a domino, ante opus primum: tabulae flaturae quae tarde
 * parantur hic parantur */
vacuum
scidularium_opera_initiare (vacuum);

/* @fontes: octeti plagularum, mensura 0 si deest; statim post
 * reditum liberi sunt. @officina ad tempus usurpatur. Exitus operis:
 * ScidulariumFructus. Redde: 0 si recusatum */
OpificisTessera
scidularium_opus_mittere (
                       Opifices* opifices,
    constans ScidulariumPetitio* petitio,
                constans chorda  fontes[SCIDULARII_OPERIS_FONTES],
                        Piscina* officina);

#endif /* SCIDULARIUM_OPERA_H */
