/* loculi_ludi.h - LOCULI LUDI: ludi servati in serie, pro pagina una
 * indicis
 *
 * Plagula "loculus-N.volumen" per loculum in directorio uno. Quid
 * servetur ludus dicit (ludus_servatus.h, stratum PROGRESSUS tabulae
 * suae); hic solum: quid in loculo sit, linea eius, via, vacatio.
 *
 * VACARE NIHIL DELET: plagula seponitur (".prior-N"). Pagina bis
 * rogat: loculi_ludi_vacare primum confirmationem poscit.
 *
 * USUS:
 *   loculi_ludi_initiare(&l, sedes, &FORMA, III);
 *   loculi_ludi_lineas_addere(&l, &pagina, IUSSUM_LOCULI);
 *   homo loculum k elegit:
 *     si (loculi_ludi_licet(&l, k))
 *         s = ludus_servatus_aperire(loculi_ludi_via(&l, k, via), ...)
 */

#ifndef LOCULI_LUDI_H
#define LOCULI_LUDI_H

/* <aedilis corpus="lib/loculi_ludi.c"/> */

#include "latina.h"
#include "index_ludi.h"
#include "ludus_servatus.h"
#include "piscina.h"

#define LOCULI_LUDI_MAXIMI  IX
#define LOCULI_LUDI_SEDES   900u
#define LOCULI_LUDI_VIA     1024u

nomen structura {
             character  sedes[LOCULI_LUDI_SEDES];
    LudusServatusForma  forma;
                   i32  numerus;
  LudusServatusNotitia  notitiae[LOCULI_LUDI_MAXIMI];
                   i32  vacandus;   /* + I: semel petitus */
               Piscina* piscina;    /* propria: notitiae */
} LoculiLudi;

/* @numerus I .. LOCULI_LUDI_MAXIMI. Loculos inspicit, nihil creat */
b32
loculi_ludi_initiare (
                       LoculiLudi* l,
               constans character* sedes,
      constans LudusServatusForma* forma,
                              i32  numerus);

/* denuo legere (post ludum clausum) */
vacuum
loculi_ludi_inspicere (
    LoculiLudi* l);

/* redde @via */
constans character*
loculi_ludi_via (
    constans LoculiLudi* l,
                    i32  k,
              character  via[LOCULI_LUDI_VIA]);

/* vacuus aut bonus: aperiri potest */
b32
loculi_ludi_licet (
    constans LoculiLudi* l,
                    i32  k);

/* bulla una per loculum ("1  Round 4"), iussa @primum + k. Summa ex
 * indice servati; status malus verbis dicitur */
vacuum
loculi_ludi_lineas_addere (
    constans LoculiLudi* l,
              IndexLudi* p,
                    i32  primum);

/* Prima vocatio: FALSUM, loculus vacandus notatur; eadem iterum:
 * seponitur. Loculus vacuus aut occupatus: nihil */
b32
loculi_ludi_vacare (
    LoculiLudi* l,
           i32  k);

/* Anglice, pro homine */
constans character*
loculi_ludi_status_verba (
    LudusServatusStatus status);

vacuum
loculi_ludi_claudere (
    LoculiLudi* l);

#endif /* LOCULI_LUDI_H */
