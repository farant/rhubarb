/*
 * genitor_lectio.h - parametra genitoris ex plagula STML
 * (genitor_scaena_plagula.h, genitor_electum.h): lectio STRICTA, causis
 * ut in stml_stricte.h; parametrum ignotum recusatur
 */
#ifndef GENITOR_LECTIO_H
#define GENITOR_LECTIO_H

/* <aedilis corpus="lib/genitor_lectio.c"/> */

#include "latina.h"
#include "stml.h"
#include "stml_stricte.h"
#include "genitor.h"

/* causae ut in stml_stricte.h */
#define GENITOR_LECTIO_CAUSA  STML_STRICTE_CAUSA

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
