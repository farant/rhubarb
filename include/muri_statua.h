/*
 * muri_statua.h - murum dirutum in statuam vertere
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
 * et gradum umbrae. Cum texturis (muri_materia.h; gradus V operis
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

#ifndef MURI_STATUA_H
#define MURI_STATUA_H

/* <aedilis corpus="lib/muri_statua.c"/> */

#include "latina.h"
#include "muri_materia.h"
#include "muri.h"
#include "piscina.h"
#include "statua_structor.h"

#define MURI_STATUA_UMBRAE  IV    /* gradus umbrae per genus;
                                       * primus pes muri et subtus */
#define MURI_STATUA_GENERA  V     /* MURI_FACIES .. LIMEN_SUPERUM */

/* colores lapidis unius, sRGB 0 .. 1. Vocans suos dare potest; tres
 * parati sunt (muri_statua_colores) */
nomen structura {
    f64 facies[III];
    f64 nucleus[III];          /* et rudera */
    f64 angulus[III];          /* et limen superum */
    f64 tabula[III];           /* fascia sine lateribus */
    f64 later[III];            /* fascia latericia */
    f64 muscus[III];
    f64 lichen[III];
    f64 muscus_mixtio[II];     /* quantum ad muscum: levis, densus */
    f64 lichen_mixtio;
    f64 cacumen_mixtio;        /* summa fracta */
    b32 petra;                 /* VERUM: si texturae petram loci
                                * habent, facies colorem medium eius
                                * sumit, ceteri lapides pro rata */
} MuriColores;

/* lapides parati */
enumeratio {
    MURI_LAPIS_GRANITUM = ZEPHYRUM,
    MURI_LAPIS_ARENARIUS,
    MURI_LAPIS_CALCARIUS,
    MURI_LAPIDES
};

/*
 * CLAUSURA: murus aedis quam nemo intrat (domus procul aut clausa).
 * Quod foris videri non potest non pingitur: strata interiora, latera
 * lapidum in angulis iunctis, et si petitur summa sub tecto. Post
 * strata picta TABULA una obscura per cursum stat: per fenestram aut
 * ostium recessus obscurus videtur, numquam foramen.
 *
 * RUINA: clausura murum INTEGRUM solum tangit. Lapis primus ubi cadit
 * (aut aetas prima ubi agitur) murus TOTUS pingitur, sine tabula, ut
 * sine clausura: lapides soluti et margines quos relinquunt solidi
 * manent. Vocans statuam muri iterum struit cum lapis cadit, ut
 * semper; nihil aliud mutat. Vocans tectum tum tollat aut relinquat.
 * Murus apertus (non clausus) semper totus pingitur: utrimque
 * videtur. Omnia 0: murus ut sine hac.
 */
nomen structura {
    s32 strata;     /* quot strata a facie: I (0.2 crassitudinis), II
                     * (0.8), III (tota); 0: nulla clausura */
    b32 tecta;      /* summum muri sub tecto vocantis latet */
    b32 iuncta;     /* pauciora triangula, iuncturae paulo inaequales:
                     * lapides vicini eiusdem toni quadratum unum sunt,
                     * et tegula per lapidem sectum tota tenditur */
    s32 tabula;     /* materia tabularum in structore */
} MuriStatuaClausura;

/* materiae in structore, semel paratae, omnibus muris communes */
nomen structura {
    s32 genera[MURI_STATUA_GENERA][MURI_STATUA_UMBRAE];
    /* eadem, tegula RUDI: omnes facies praeter frontem et tergum
     * muri (sine texturis eaedem ac genera) */
    s32 rudia[MURI_STATUA_GENERA][MURI_STATUA_UMBRAE];
    s32 rudera[III];
    s32 saxa[III];
    s32 later;          /* saxum solutum latericium */
    /* MUSCUS (castella-spec C26: "a second, mossy face material"):
     * facies frontis et tergi muri musco tinctae, duo gradus (levis,
     * densus), et LICHEN pallidus in faciebus siccis; summa fracta
     * muscosa (tegula rudis) */
    s32 muscus[MURI_STATUA_GENERA][II];
    s32 lichen[MURI_STATUA_GENERA];
    s32 cacumen;
    b32 lateres;
    b32 texturae;       /* triangula coordinatas texturae ferunt */
    s32 lapides;        /* opus quadratum (MuriMateria.lapides):
                         * coordinatae cellulas sequuntur */
    /* CUNEI arcuum (muri_statua_cuneos_parare); nisi parati, lapides
     * angulorum sine iuncturis sunt */
                   s32 cunei[III];
                   s32 iuncturae;
                   f64 iunctura;       /* latitudo tota */
                   b32 cunei_parati;
    MuriStatuaClausura clausura;    /* 0: nulla; muris omnibus his
                                     * materiis pictis communis */
    b32 gressus;        /* VERUM: superficies AMBULANDA, non pictura
                         * (muri_statua_materias_gressus) */
} MuriStatuaMateriae;

/* numeri de eo quod additum est */
nomen structura {
    i32 cellulae;       /* cellulae quae faciem saltem unam dederunt */
    i32 facies;         /* quadrata muri */
    i32 acervi;         /* quadrata ruderum */
    i32 saxa;           /* saxa soluta */
    i32 muscosae;       /* cellulae musco tinctae */
    i32 lichenosae;     /* cellulae lichene tinctae */
    i32 cacumina;       /* summa fracta muscosa */
    i32 cunei;          /* strata cuneorum picta */
    i32 tabulae;        /* quadrata tabularum clausurae; 0: murus
                         * totus pictus est */
} MuriStatuaSumma;

/*
 * muri_statua_colores - colores lapidis parati
 *
 * @lapis: MURI_LAPIS_*
 *
 * Redde: FALSUM si lapis ignotus aut colores NIHIL
 */
b32
muri_statua_colores (
            s32  lapis,
    MuriColores* colores);

/* sintne colores et mixtiones omnes intra 0 .. 1? */
b32
muri_statua_colores_valent (
    constans MuriColores* colores);

/*
 * muri_statua_materias_parare - materias muri addere
 *
 * @colores:  lapidis
 * @lateres:  fasciae latericiae (VERUM) aut lapidis loci
 * @texturae: tegulae operis lapidei, aut NIHIL (colores plani).
 *            Imagines NON transcribuntur (castella-spec C20): vivere
 *            debent dum statua vivit
 *
 * Redde: FALSUM si argumentum NIHIL, colores extra fines aut structor
 *        materias non capit
 */
b32
muri_statua_materias_parare (
              StatuaStructor* structor,
        constans MuriColores* colores,
                         b32  lateres,
        constans MuriMateria* texturae,
          MuriStatuaMateriae* materiae);

/*
 * muri_statua_cuneos_parare - materias arcuum addere, post
 * muri_statua_materias_parare: lapis solus coloris angulorum, tribus
 * tonis, et calx iuncturarum. Qui arcus non habet hanc non vocat.
 *
 * @iunctura: latitudo tota inter cuneos, unitates muri
 *
 * Redde: FALSUM si argumentum NIHIL, colores aut iunctura prava, aut
 *        structor materias non capit
 */
b32
muri_statua_cuneos_parare (
              StatuaStructor* structor,
        constans MuriColores* colores,
        constans MuriMateria* texturae,
                         f64  iunctura,
          MuriStatuaMateriae* materiae);

/*
 * muri_statua_materias_gressus - materiae ad SUPERFICIEM AMBULANDAM
 * (castella-spec C21), non ad picturam: una materia cinerea.
 *
 * Cum his materiis muri_statua_murum_addere dat solum:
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
muri_statua_materias_gressus (
            StatuaStructor* structor,
        MuriStatuaMateriae* materiae);

/*
 * muri_statua_murum_addere - murum ad aetatem suam pingere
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
muri_statua_murum_addere (
                            Piscina* piscina,
                     StatuaStructor* structor,
        constans MuriStatuaMateriae* materiae,
                     constans Murus* murus,
                                s32  rudera,
                                f64  turris,
                       MuriAltitudo  altitudo,
                             vacuum* datum,
                    MuriStatuaSumma* summa);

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
 * muri_statua_materia_longinqua: color medius lapidis (aut
 * petrae loci, ut muri_statua_materias_parare). Redde: index
 * materiae, aut -I.
 *
 * muri_statua_murum_longinquum_addere:
 * @facies: aut NIHIL; quadrata addita ADDUNTUR
 * Redde: FALSUM si argumentum NIHIL, materia negativa aut murus sine
 *        via
 */
s32
muri_statua_materia_longinqua (
              StatuaStructor* structor,
        constans MuriColores* colores,
        constans MuriMateria* texturae);

b32
muri_statua_murum_longinquum_addere (
    StatuaStructor* structor,
               s32  materia,
    constans Murus* murus,
               i32* facies);

/* sectio acervi ruderum trans murum in loco uno: septem puncta a
 * pede exteriore (0) per summum muri (III) ad pedem interiorem (VI),
 * in spatio muri. Eadem puncta quibus muri_statua_murum_addere
 * acervos pingit. */
#define MURI_STATUA_ACERVI_PUNCTA VII

nomen structura {
    f64 x[MURI_STATUA_ACERVI_PUNCTA];
    f64 y[MURI_STATUA_ACERVI_PUNCTA];
    f64 z[MURI_STATUA_ACERVI_PUNCTA];
    b32 adest;      /* acervus hic iacet */
} MuriStatuaAcervus;

/*
 * muri_statua_acervi - sectiones acervorum muri, una per locum
 * (murus->loci), sine pictura. Argumenta ut
 * muri_statua_murum_addere.
 *
 * Redde: NIHIL si argumentum NIHIL, rudera non maiora ZEPHYRO, murus
 *        sine via aut memoria deficit
 */
MuriStatuaAcervus*
muri_statua_acervi (
           Piscina* piscina,
    constans Murus* murus,
               s32  rudera,
               f64  turris,
      MuriAltitudo  altitudo,
            vacuum* datum);

#endif /* MURI_STATUA_H */
