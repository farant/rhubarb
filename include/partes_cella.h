/* partes_cella.h - thema CELLA partium: lapides quadrati, ferrum,
 * candelae. Per partes_hypogei_struere vocatur.
 */
#ifndef PARTES_CELLA_H
#define PARTES_CELLA_H

/* <aedilis corpus="lib/partes_cella.c"/> */

#include "latina.h"
#include "partes_forma.h"
#include "piscina.h"
#include "statua.h"

/* @forma valida; NIHIL si memoria deest */
Statua*
partes_cellam_struere (
                 Piscina* piscina,
    constans PartisForma* forma);

#endif /* PARTES_CELLA_H */
