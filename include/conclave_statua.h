/* conclave_statua.h - STILUS Italicus conclavium (conclave.h): opus
 * tectorium, pavimentum latericium, lignum vetus
 *
 * Statuae quattuor in axibus conclavis, unitatibus mundi. Visus
 * OBLIQUUS: parietes proximi ad plintum secti sunt, facies sectae
 * atrae, et CORTEX non visus (StatuaMateria.umbra_sola) parietes
 * integros et tectum agit: sol per aperturas solas intrat. Visus
 * PRIMUS: parietes integri.
 */
#ifndef CONCLAVE_STATUA_H
#define CONCLAVE_STATUA_H

/* <aedilis corpus="lib/conclave_statua.c"/> */

#include "latina.h"
#include "conclave.h"
#include "imago_typus.h"
#include "piscina.h"
#include "statua.h"
#include "textura_genita.h"

/* NIHIL quaevis: colores plani. Pixela non transcribuntur: vivant dum
 * statuae */
nomen structura {
    constans TexturaGenita* lapis;
    constans TexturaGenita* lignum;
    constans TexturaGenita* tectorium;
} ConclaveTexturae;

nomen structura {
    Statua* fixa;
    Statua* ignis;       /* dum furnus ardet: flamma, panes recentes;
                          * NIHIL licet */
    Statua* lucernae;    /* cum accensae sunt */
    Statua* perpetua;    /* flamma ante crucem */
       i32  triangula;
} ConclaveStatuae;

/* Redde: FALSUM si argumentum NIHIL aut memoria deficit */
b32
conclave_statuas_struere (
                      Piscina* piscina,
            constans Conclave* c,
    constans ConclaveTexturae* texturae,
              ConclaveStatuae* exitus);

#endif /* CONCLAVE_STATUA_H */
