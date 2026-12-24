/*
 * castella_statua.h - murum dirutum in statuam vertere
 *
 * muri.h dicit QUAE cellulae stent; haec bibliotheca eas PINGIT, nihil
 * de eo decernit quid stet. Ex muro ad aetatem suam triangula in
 * StatuaStructor addit:
 *
 *   MURUS    cuiusque cellulae stantis facies quarum vicina deest.
 *            Cellula quae angulum viae transit in angulo secatur; in
 *            arcu ad quemque dimidium locum, ut omnes ordines easdem
 *            facies habeant. In summo fracto anguli super quos nihil
 *            iacet usque ad dimidium unitatis demittuntur.
 *   RUDERA   acervi ad utrumque pedem ex muri_rudera, et saxa soluta
 *            in eis.
 *
 * COLORES PLANI: materia una per genus lapidis et gradum umbrae (nulla
 * textura; ea gradus V operis castellorum est). Muscus, herbae, nix
 * hic non sunt.
 *
 * Portus `walls` et `heaps` ex exemplaria/castella/fabrica/view.js.
 * Inclinatio (castella-spec C11) nondum pingitur.
 *
 * Mensurae: unitas muri = unitas statuae; y sursum.
 */

#ifndef CASTELLA_STATUA_H
#define CASTELLA_STATUA_H

/* <aedilis corpus="lib/castella_statua.c"/> */

#include "latina.h"
#include "muri.h"
#include "piscina.h"
#include "statua_structor.h"

#define CASTELLA_STATUA_UMBRAE  IV    /* gradus umbrae per genus;
                                       * primus pes muri et subtus */
#define CASTELLA_STATUA_GENERA  V     /* MURI_FACIES .. LIMEN_SUPERUM */

enumeratio {
    CASTELLA_LAPIS_GRANITUM = ZEPHYRUM,
    CASTELLA_LAPIS_ARENARIUS,
    CASTELLA_LAPIS_CALCARIUS,
    CASTELLA_LAPIDES
};

/* materiae in structore, semel paratae, omnibus muris communes */
nomen structura {
    s32 genera[CASTELLA_STATUA_GENERA][CASTELLA_STATUA_UMBRAE];
    s32 rudera[III];
    s32 saxa[III];
    s32 later;          /* saxum solutum latericium */
    b32 lateres;
    b32 gressus;        /* VERUM: superficies AMBULANDA, non pictura
                         * (castella_statua_materias_gressus) */
} CastellaStatuaMateriae;

/* numeri de eo quod additum est */
nomen structura {
    i32 cellulae;       /* cellulae quae faciem saltem unam dederunt */
    i32 facies;         /* quadrata muri */
    i32 acervi;         /* quadrata ruderum */
    i32 saxa;           /* saxa soluta */
} CastellaStatuaSumma;

/*
 * castella_statua_materias_parare - materias colorum planorum addere
 *
 * @lapis:   CASTELLA_LAPIS_*
 * @lateres: fasciae latericiae (VERUM) aut lapidis loci
 *
 * Redde: FALSUM si argumentum NIHIL, lapis ignotus aut structor
 *        materias non capit
 */
b32
castella_statua_materias_parare (
            StatuaStructor* structor,
                       s32  lapis,
                       b32  lateres,
    CastellaStatuaMateriae* materiae);

/*
 * castella_statua_materias_gressus - materiae ad SUPERFICIEM AMBULANDAM
 * (castella-spec C21), non ad picturam: una materia cinerea.
 *
 * Cum his materiis castella_statua_murum_addere dat solum:
 * - summa cellularum stantium quibus nihil incumbit (murus scanditur,
 *   summum eius ambulatur), NISI humus in eo loco per tres ordines
 *   patet (porta, ostium, ruina ad pedem): ibi humus vincit et arcus
 *   supra solum pingitur;
 * - acervos ruderum, sine saxis solutis.
 * Tabula gressus altitudinem summam per cellam suam sumit.
 *
 * Redde: FALSUM si argumentum NIHIL aut structor materiam non capit
 */
b32
castella_statua_materias_gressus (
            StatuaStructor* structor,
    CastellaStatuaMateriae* materiae);

/*
 * castella_statua_murum_addere - murum ad aetatem suam pingere
 *
 * @piscina:  memoria operis (series ruderum)
 * @rudera:   0 .. C, quantum ruderum relictum (0: nulla)
 * @turris:   radius turrium castelli (spatium ruderum intra turrim)
 * @altitudo: humus, ut in muri_struere; rudera in ea iacent
 * @summa:    aut NIHIL
 *
 * Redde: FALSUM si argumentum NIHIL, murus sine via aut memoria
 *        deficit
 */
b32
castella_statua_murum_addere (
                            Piscina* piscina,
                     StatuaStructor* structor,
    constans CastellaStatuaMateriae* materiae,
                     constans Murus* murus,
                                s32  rudera,
                                f64  turris,
                       MuriAltitudo  altitudo,
                             vacuum* datum,
                CastellaStatuaSumma* summa);

#endif /* CASTELLA_STATUA_H */
