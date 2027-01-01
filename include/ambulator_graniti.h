/* ambulator_graniti.h - THOLI graniti in insula: petrae nudae ingentes,
 * integrae aut dimidiae, in cacuminibus montium
 *
 * orbis_insulae_loca.h dicit ubi formae sint, genitor_tholus_graniti.h
 * qua figura; hic quaeque in solo suo statuitur. Strui, dari, dimitti,
 * procul videri: ut pinnae schisti, per easdem functiones
 * (ambulator_schisti.h), copia propria.
 *
 * PES sub solo infimo vestigii iacet; crista stat ubi locus dicit.
 * THOLUS dimidius planum sectum ad vallem vertit.
 * CIRCUS: cavum ingens in latere montis, parte una apertum, lacus in
 * imo. Muri intus supra solum stant, latus exterius in clivum descendit
 * donec sub terra evanescat; lacum petra non tegit.
 *
 * OPERA PROPRIA: forma una fere secundam poscit, ergo operarius suus
 * unus est et solum propinquum numquam moratur; et multo ante tesseras
 * struitur (AMBULATOR_GRANITI_ANTE).
 *
 * USUS:
 *   ambulator_graniti_incipere(&g, piscina, loca, n, &regio, radius,
 *       I, dimissio, ctx);
 *   ambulator_graniti_regioni_dare(&g, &schisti, &regio);
 *   deinde ambulator_schisti_omnia, _curare, _procul_curare,
 *   _procul_locare, _finire cum &g.formae
 */
#ifndef AMBULATOR_GRANITI_H
#define AMBULATOR_GRANITI_H

/* <aedilis corpus="lib/ambulator_graniti.c"/> */

#include "latina.h"
#include "ambulator_schisti.h"
#include "orbis_insulae_loca.h"
#include "piscina.h"
#include "terrenum.h"

/* tholi simul praesentes: quisque C milia triangulorum habet */
#define AMBULATOR_GRANITI_VICINAE  IV
#define AMBULATOR_GRANITI_ANTE     160.0f
#define AMBULATOR_GRANITI_STRUES   VI

nomen structura {
             AmbulatorSchisti formae;    /* tholi et acus */
             AmbulatorSchisti strues;    /* parvae: loculi proprii,
                                           * ne tholum excludant */
    constans AmbulatorSchisti* schisti;   /* nudum commune; aut NIHIL */
                TerrenumRegio  solum;     /* copia: operarii eam diu
                                           * post initium legunt */
} AmbulatorGraniti;

/* functio pura. FALSUM: genus alienum, aut mons ipse cristam superat */
b32
ambulator_graniti_locum_ponere (
    constans OrbisInsulaLocus* locus,
       constans TerrenumRegio* regio,
        AmbulatorSchistiLocus* exitus);

/* tholo integro solum verum dare: petra ex clivo surgit, tabulae in eo
 * iacent, plantae usque ad petram crescunt. Dimidius idem manet.
 * Tabulae in . FALSUM: memoria deest */
b32
ambulator_graniti_solum_dare (
    AmbulatorSchistiLocus* locus,
   constans TerrenumRegio* regio,
                  Piscina* piscina);

/* ut AmbulatorSchistiStructor (ambulator_schisti.h) */
Statua*
ambulator_graniti_struere (
    constans AmbulatorSchistiLocus* locus,
                    constans Imago* texturae,
                               i32  texturarum,
                               b32  procul,
                           Piscina* piscina);

/* genera cetera in 'loca' neglegit. FALSUM: memoria deest aut locus
 * nullus */
b32
ambulator_graniti_incipere (
             AmbulatorGraniti* g,
                      Piscina* piscina,
    constans OrbisInsulaLocus* loca,
                          s32  locorum,
       constans TerrenumRegio* regio,
                          f32  radius,
                          s32  operarii,
     AmbulatorSchistiDimissio  dimissio,
                       vacuum* contextus);

/* nudum regionis: et granitum et @schisti (aut NIHIL). 'g' vivat dum
 * regio et copiae eius vivunt */
vacuum
ambulator_graniti_regioni_dare (
             AmbulatorGraniti* g,
    constans AmbulatorSchisti* schisti,
                TerrenumRegio* regio);

#endif /* AMBULATOR_GRANITI_H */
