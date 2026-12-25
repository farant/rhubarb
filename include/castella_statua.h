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
 * MATERIAE: sine texturis materia una coloris plani per genus lapidis
 * et gradum umbrae. Cum texturis (castella_materia.h; gradus V operis
 * castellorum) facies muri tegulam STRATAM ferunt, coordinatis
 * secundum viam et altitudinem (ordo tegulae ordo muri est; fasciae
 * latericiae mensura minore), cetera - nucleus, summa, latera,
 * subtus, acervi - tegulam RUDEM; color materiae texturam multiplicat.
 * Muscus et herbae hic non sunt.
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
#include "castella_materia.h"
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
    /* eadem, tegula RUDI: omnes facies praeter frontem et tergum
     * muri (sine texturis eaedem ac genera) */
    s32 rudia[CASTELLA_STATUA_GENERA][CASTELLA_STATUA_UMBRAE];
    s32 rudera[III];
    s32 saxa[III];
    s32 later;          /* saxum solutum latericium */
    /* MUSCUS (castella-spec C26: "a second, mossy face material"):
     * facies frontis et tergi muri musco tinctae, duo gradus (levis,
     * densus), et LICHEN pallidus in faciebus siccis; summa fracta
     * muscosa (tegula rudis) */
    s32 muscus[CASTELLA_STATUA_GENERA][II];
    s32 lichen[CASTELLA_STATUA_GENERA];
    s32 cacumen;
    b32 lateres;
    b32 texturae;       /* triangula coordinatas texturae ferunt */
    b32 gressus;        /* VERUM: superficies AMBULANDA, non pictura
                         * (castella_statua_materias_gressus) */
} CastellaStatuaMateriae;

/* numeri de eo quod additum est */
nomen structura {
    i32 cellulae;       /* cellulae quae faciem saltem unam dederunt */
    i32 facies;         /* quadrata muri */
    i32 acervi;         /* quadrata ruderum */
    i32 saxa;           /* saxa soluta */
    i32 muscosae;       /* cellulae musco tinctae */
    i32 lichenosae;     /* cellulae lichene tinctae */
    i32 cacumina;       /* summa fracta muscosa */
} CastellaStatuaSumma;

/*
 * castella_statua_materias_parare - materias muri addere
 *
 * @lapis:    CASTELLA_LAPIS_*
 * @lateres:  fasciae latericiae (VERUM) aut lapidis loci
 * @texturae: tegulae operis lapidei, aut NIHIL (colores plani).
 *            Imagines NON transcribuntur (castella-spec C20): vivere
 *            debent dum statua vivit. Si petra loci in eis est et
 *            lapis granitum, color muri color medius petrae est
 *
 * Redde: FALSUM si argumentum NIHIL, lapis ignotus aut structor
 *        materias non capit
 */
b32
castella_statua_materias_parare (
              StatuaStructor* structor,
                         s32  lapis,
                         b32  lateres,
    constans CastellaMateria* texturae,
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

/*
 * MURUS LONGINQUUS (longinqua-spec gradus IV): forma simplex muri
 * ad aetatem suam, procul videnda - pro quoque loco et quoque SPATIO
 * stanti eius (series cellularum continuarum; quod totum sub humo
 * iacet omittitur) arca una per crassitudinem totam; loci continui
 * eorundem spatiorum in cursu recto in unam iunguntur. Linea summa
 * fracta manet; porta et fenestrae patent (limen superum super
 * vacuum pendet). Ordines impares dimidia cellula non moventur.
 * Materia una coloris plani.
 *
 * castella_statua_materia_longinqua: color medius lapidis (aut
 * petrae loci, ut castella_statua_materias_parare). Redde: index
 * materiae, aut -I.
 *
 * castella_statua_murum_longinquum_addere:
 * @facies: aut NIHIL; quadrata addita ADDUNTUR
 * Redde: FALSUM si argumentum NIHIL, materia negativa aut murus sine
 *        via
 */
s32
castella_statua_materia_longinqua (
              StatuaStructor* structor,
                         s32  lapis,
    constans CastellaMateria* texturae);

b32
castella_statua_murum_longinquum_addere (
    StatuaStructor* structor,
               s32  materia,
    constans Murus* murus,
               i32* facies);

/* sectio acervi ruderum trans murum in loco uno: septem puncta a
 * pede exteriore (0) per summum muri (III) ad pedem interiorem (VI),
 * in spatio muri. Eadem puncta quibus castella_statua_murum_addere
 * acervos pingit. */
#define CASTELLA_STATUA_ACERVI_PUNCTA VII

nomen structura {
    f64 x[CASTELLA_STATUA_ACERVI_PUNCTA];
    f64 y[CASTELLA_STATUA_ACERVI_PUNCTA];
    f64 z[CASTELLA_STATUA_ACERVI_PUNCTA];
    b32 adest;      /* acervus hic iacet */
} CastellaStatuaAcervus;

/*
 * castella_statua_acervi - sectiones acervorum muri, una per locum
 * (murus->loci), sine pictura. Argumenta ut
 * castella_statua_murum_addere.
 *
 * Redde: NIHIL si argumentum NIHIL, rudera non maiora ZEPHYRO, murus
 *        sine via aut memoria deficit
 */
CastellaStatuaAcervus*
castella_statua_acervi (
           Piscina* piscina,
    constans Murus* murus,
               s32  rudera,
               f64  turris,
      MuriAltitudo  altitudo,
            vacuum* datum);

#endif /* CASTELLA_STATUA_H */
