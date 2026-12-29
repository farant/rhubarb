/* partes_cisterna.h - thema CISTERNA partium: lateres et arcus caeci,
 * columnae marmoreae, pavimenta lacunis plena, aqua clara. Per partes_hypogei_struere vocatur.
 */
#ifndef PARTES_CISTERNA_H
#define PARTES_CISTERNA_H

/* <aedilis corpus="lib/partes_cisterna.c"/> */

#include "latina.h"
#include "partes_forma.h"
#include "piscina.h"
#include "statua.h"

/* @forma valida; NIHIL si memoria deest */
Statua*
partes_cisternam_struere (
                 Piscina* piscina,
    constans PartisForma* forma);

#endif /* PARTES_CISTERNA_H */
