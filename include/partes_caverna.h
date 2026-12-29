/* partes_caverna.h - thema CAVERNA partium: saxum rude, muscus, fungi
 * lucentes, lignum. Per partes_hypogei_struere vocatur.
 */
#ifndef PARTES_CAVERNA_H
#define PARTES_CAVERNA_H

/* <aedilis corpus="lib/partes_caverna.c"/> */

#include "latina.h"
#include "partes_forma.h"
#include "piscina.h"
#include "statua.h"

/* @forma valida; NIHIL si memoria deest */
Statua*
partes_cavernam_struere (
                 Piscina* piscina,
    constans PartisForma* forma);

#endif /* PARTES_CAVERNA_H */
