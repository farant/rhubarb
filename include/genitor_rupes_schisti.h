/*
 * genitor_rupes_schisti.h - genitor "rupes_schisti": murus schisti,
 * cum acervo tabularum ad pedem
 *
 * Petra eadem ac scopulus "schistus" (familia schisti): fasciculi,
 * iuncturae suae cuiusque, et iuncturae transversae eam in TABULAS
 * secant. Rupes sunt tabulae quarum medium intra corpus rupis iacet;
 * tabula tota aut manet aut cecidit. Ergo omnis facies aut planum
 * laminae est aut iunctura, et vultus rupis ex UNO angulo nascitur,
 * inter descensum laminarum et frontem rupis (nutus):
 *
 *       0   laminae FORAS cum clivo cadunt: tabulae delapsae sunt,
 *           planum laminae ipsum clivus levis est
 *      90   a LATERE visae: striae obliquae per totum murum, culmen
 *           serratum
 *     180   laminae in collem RECUMBUNT: gradus, crepidines, tecta
 *
 * Frons rupis ad +z spectat; 'directio' totum vertit. Mensurae in
 * PEDIBUS. Origo: medium vestigii, humus y = 0.
 */

#ifndef GENITOR_RUPES_SCHISTI_H
#define GENITOR_RUPES_SCHISTI_H

/* <aedilis corpus="lib/genitor_rupes_schisti.c"/> */

#include "genitor.h"

constans Genitor*
genitor_rupes_schisti (vacuum);

#endif /* GENITOR_RUPES_SCHISTI_H */
