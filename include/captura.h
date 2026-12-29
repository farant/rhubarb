/*
 * captura.h - CAPTURAE: imagines quadri ex ludo currente, pro eo qui
 * ludum probat aut scribit
 *
 * Tres viae imaginem poscendi:
 *   PETITIO  alius processus plagulam vacuam DIR/petitio creat; ludus
 *            DIR/ambulator.png (titulus a vocante) scribit, DEINDE
 *            petitionem delet: qui eam deletam videt imaginem habet
 *   INDEX    quadra certa cursus passu fixo (passus_fixus.h):
 *            BASIS_NNNNNN.png
 *   TITULUS  nomen plagulae a portu rogationum datum, prius iudicatum
 *            (captura_titulus_valet): nulla via, solum png
 *
 * Quomodo quadrum pingatur bibliotheca non scit: vocans functionem dat
 * quae quadrum PRAESENS in viam scribit (CapturaScriptor). Ubi pictrix
 * praesentat, captura_quadrum_scribere hoc facit; ANTE praesentationem
 * vocanda est.
 *
 * USUS:
 *   c.directorium = "build/petitiones";
 *   c.titulus     = "ludus.png";
 *   quoque quadro, post pictionem et ANTE praesentationem:
 *     captura_petitioni_respondere(&c, scriptor, ctx);
 *   scriptor ipse: captura_quadrum_scribere(&c, pictrix, piscina,
 *       via);
 */

#ifndef CAPTURA_H
#define CAPTURA_H

/* <aedilis corpus="lib/captura.c"/> */

#include "latina.h"
#include "passus_fixus.h"
#include "pictrix.h"
#include "piscina.h"

#define CAPTURA_TITULUS_MAXIMUS  LXIV

/* quadrum praesens in plagulam @via scribere; FALSUM si fracta */
nomen b32 (*CapturaScriptor)(
    vacuum* ctx,
    constans character* via);

nomen enumeratio {
    CAPTURA_NULLA = ZEPHYRUM,   /* nihil petitum erat */
    CAPTURA_SCRIPTA,
    CAPTURA_FRACTA
} CapturaEventus;

/* Structura nullata: nihil petitur. basis, directorium: vocantis,
 * vivant dum captura; ponere licet post initium */
nomen structura {
    constans character* directorium;  /* petitionum; NIHIL: nullae */
    constans character* titulus;      /* imaginis petitae, sine via */
    constans character* basis;        /* viae indicis */
                   i32  scriptae;     /* ex indice (legendum) */
    /* interni: quadrum relectum, cum fenestra crescit */
                    i8* relectum;
                   i32  relecti_capacitas;
} Captura;

/* quadrum @pictricis relegere et ut PNG scribere (ANTE praesentare).
 * Memoria relecti ex @piscina, semel (aut cum fenestra crescit) */
b32
captura_quadrum_scribere (
               Captura* captura,
               Pictrix* pictrix,
               Piscina* piscina,
    constans character* via);

/* estne petitio in directorio? */
b32
captura_petita (
    constans Captura* captura);

/* petitioni, si adest, respondere. Petitio et post fracturam deletur
 * (aliter quoque quadro iterum temptaretur) */
CapturaEventus
captura_petitioni_respondere (
    constans Captura* captura,
     CapturaScriptor  scriptor,
              vacuum* ctx);

/* quadrum praesens @passus, si in indice est, scribere */
CapturaEventus
captura_indicis_curare (
              Captura* captura,
 constans PassusFixus* passus,
      CapturaScriptor  scriptor,
               vacuum* ctx);

/* titulus plagulae ab extra datus: litterae, numeri, '_', '-', '.';
 * non '.' in initio; ".png" in fine; V .. CAPTURA_TITULUS_MAXIMUS
 * litterae. Nulla via ergo ex directorio exit */
b32
captura_titulus_valet (
    constans character* titulus);

#endif /* CAPTURA_H */
