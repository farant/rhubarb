/*
 * genitor_lectio.h - adiutoria communia plagularum STML genitorum
 * (genitor_scaena_plagula.h, genitor_electum.h): lectio STRICTA
 *
 * Quod ignotum est RECUSATUR, numquam neglegitur: attributum ignotum,
 * numerus extra fines, parametrum ignotum. Causa Anglice scribitur
 * ("line N: <elementum> ...") in alveum GENITOR_LECTIO_CAUSA
 * characterum, ut is qui plagulam scripsit eam legat.
 */
#ifndef GENITOR_LECTIO_H
#define GENITOR_LECTIO_H

/* <aedilis corpus="lib/genitor_lectio.c"/> */

#include "latina.h"
#include "stml.h"
#include "genitor.h"

#define GENITOR_LECTIO_CAUSA  CC

/* causam scribere. Redde semper FALSUM:
 * 'redde genitor_lectio_recusare(...)'. @nodus, @res: NIHIL licet */
b32
genitor_lectio_recusare (
             character* causa,
    constans StmlNodus* nodus,
    constans character* quid,
    constans character* res);

/* nodus elementum tituli dati est? */
b32
genitor_lectio_elementum_est (
    constans StmlNodus* nodus,
    constans character* titulus);

/* omnia attributa nodi in indice @licita (NIHIL finito) sunt? Aliter
 * causa et FALSUM */
b32
genitor_lectio_attributa_licita (
                       character* causa,
              constans StmlNodus* nodus,
    constans character* constans* licita);

/* numerus attributi intra [minimum, maximum]; absens: @absens et
 * VERUM. Non numerus aut extra fines: causa et FALSUM */
b32
genitor_lectio_numerus (
             character* causa,
    constans StmlNodus* nodus,
    constans character* titulus,
                   f32  absens,
                   f32  minimum,
                   f32  maximum,
                   f32* exitus);

/* textus attributi in alveum (truncatus). FALSUM si absens aut
 * vacuum (alveus vacuus) */
b32
genitor_lectio_textus (
    constans StmlNodus* nodus,
    constans character* titulus,
             character* alveus,
                   i32  capacitas);

/*
 * genitor_lectio_parametra - liberos <par titulus valor dispersio> nodi
 * legere: valor in petitionem, dispersio in @dispersiones
 *
 * @fixa: NIHIL licet; aliter fixa[index] VERUM fit cuique parametro
 *     lecto
 * @dispersio_licet: FALSUM: dispersio supra 0 recusatur
 *
 * Liber alius quam <par>, parametrum ignotum, valor extra fines
 * parametri, dispersio supra dimidium spatii: causa et FALSUM
 */
b32
genitor_lectio_parametra (
             character* causa,
    constans StmlNodus* nodus,
      constans Genitor* g,
        GenitorPetitio* petitio,
                   f32* dispersiones,
                   b32* fixa,
                   b32  dispersio_licet);

#endif /* GENITOR_LECTIO_H */
