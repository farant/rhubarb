/*
 * proscaenium.h - fenestra, pictrix, moderamen ludi: aperire, claudere
 *
 * Quod ludus quisque eodem ordine facere debet: fenestra, deinde
 * pictrix et pictor statuarum et index scaenae, deinde moderamen; et
 * contrario ordine solvere. NON COMPAGES: ansam, eventus, pictionem et
 * praesentationem ludus ipse tenet, et partes nudae sunt
 * (p.fenestra, p.pictrix ...).
 *
 * TRES GRADUS, separati quia ludus inter eos aliquid facere potest
 * (ambulator limen pingit dum mundus paratur). Gradus omissus licet:
 * sine pictrice, sine moderamine.
 *
 *   Proscaenium p;
 *   memset(&p, 0, sizeof p);
 *   proscaenium_fenestram_aperire(&p, piscina, &configuratio);
 *   proscaenium_pictricem_aperire(&p, piscina, &optiones);
 *   proscaenium_moderamen_aperire(&p, piscina);
 *   ... ansa ludi:
 *       proscaenium_moderamen_colligere(&p);
 *       dum (proscaenium_notitiam_haurire(&p, &notitia)) { ... }
 *   relictae = proscaenium_claudere(&p);
 */

#ifndef PROSCAENIUM_H
#define PROSCAENIUM_H

/* <aedilis corpus="lib/proscaenium.c"/> */

#include "latina.h"
#include "fenestra.h"
#include "moderamen.h"
#include "moderamen_fons.h"
#include "moderamen_frons.h"
#include "moderamen_introitus.h"
#include "pictrix.h"
#include "piscina.h"
#include "statua_locatae.h"
#include "statua_pictrix.h"

/* ubi umbratores versi manent; per arborem, a git neglectum */
#define PROSCAENII_UMBRATORES  "build/umbratores"

/* memset ZEPHYRUM = nihil apertum */
nomen structura {
          Fenestra* fenestra;
           Pictrix* pictrix;     /* NIHIL: machina deest */
     StatuaPictrix* sp;
     StatuaLocatae* index;
         Moderamen  moderamen;
     ModeramenFons* fons;        /* NIHIL: moderamen non auditur */
    ModeramenFrons  frons;
} Proscaenium;

nomen structura {
    PictrixOptiones pictrix;
                i32 pictiones;   /* statua_pictrix_creare */
                i32 locatae;     /* statua_locatae_creare */
} ProscaeniumOptiones;

/* FALSUM si fenestra creari non potest */
b32
proscaenium_fenestram_aperire (
                      Proscaenium* p,
                          Piscina* piscina,
    constans FenestraConfiguratio* configuratio);

/* Pictrix, pictor statuarum, index. FALSUM si quid deest; quod
 * creatum est tamen manet (pictrix sine statuis licet) et
 * proscaenium_claudere id solvit */
b32
proscaenium_pictricem_aperire (
                     Proscaenium* p,
                         Piscina* piscina,
    constans ProscaeniumOptiones* optiones);

/* FALSUM: platforma sine fonte aut fons iam apertus (claves manent) */
b32
proscaenium_moderamen_aperire (
    Proscaenium* p,
        Piscina* piscina);

/* moderamina vera legere, semel per gradum; sine fonte nihil */
vacuum
proscaenium_moderamen_colligere (
    Proscaenium* p);

/* notitiam proximam; dum fenestra in fronte non est, tacet
 * (moderamen_frons.h) */
b32
proscaenium_notitiam_haurire (
         Proscaenium* p,
    ModeramenNotitia* notitia);

/* fontem solum claudere; notitiae ultimae (omnia soluta) adhuc
 * hauriri possunt */
vacuum
proscaenium_moderamen_claudere (
    Proscaenium* p);

/* pictorem et pictricem solvere, fenestra manente. Redde: res machinae
 * a ludo relictae (0 si omnia soluta) */
i32
proscaenium_pictricem_claudere (
    Proscaenium* p);

/* omnia ordine contrario; iterum vocare licet. Redde ut supra */
i32
proscaenium_claudere (
    Proscaenium* p);

#endif /* PROSCAENIUM_H */
