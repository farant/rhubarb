/*
 * statua_structor.h - statuam ex triangulis in codice struere
 *
 * Generatores rerum (arbores, saxa: genitor.h) figuras suas hic
 * componunt: materiae, triangula, tubi, glebae. statua_structor_finire
 * Statuam finitam reddit (statua.h): nodus unus, rete unum, pars una
 * per materiam adhibitam. Omnia quae statuam pingunt aut condunt eam
 * sine mutatione accipiunt.
 *
 * Umbratio PLANA: normalis una per triangulum. Ordo verticum ex
 * puncto 'intus' corrigitur: facies ab eo aversa est.
 *
 * Mensurae: unitas una = unitas mundi (persona II alta); y sursum;
 * humus y = 0 (Statua.unitates_mundi VERUM).
 *
 * Determinatum: vocationes eaedem statuam eandem dant, octetum pro
 * octeto. Nihil de plagulis, pixelis aut mundo scit.
 */

#ifndef STATUA_STRUCTOR_H
#define STATUA_STRUCTOR_H

/* <aedilis corpus="lib/statua_structor.c"/> */

#include "latina.h"
#include "piscina.h"
#include "statua.h"
#include "imago_typus.h"
#include "stereometria.h"

#define STATUA_STRUCTOR_MATERIAE_MAXIMAE CXXVIII

nomen structura StatuaStructor StatuaStructor;

/* Redde: NIHIL si piscina NIHIL aut memoria deficit */
StatuaStructor*
statua_structor_creare (
    Piscina* piscina);

/*
 * statua_structor_materia - materiam coloris plani addere
 *
 * @rubrum, @viride, @caeruleum: sRGB 0 .. 255
 * @bilateralis: tergum quoque pingitur (folia, coni aperti)
 *
 * Redde: index materiae, aut -I si structor NIHIL aut materiae
 * STATUA_STRUCTOR_MATERIAE_MAXIMAE iam sunt
 */
s32
statua_structor_materia (
    StatuaStructor* s,
               f32  rubrum,
               f32  viride,
               f32  caeruleum,
               b32  bilateralis);

/*
 * statua_structor_materia_texturae - materiam cum textura addere
 *
 * Imago transcribitur (vocans suam postea mutare potest). Color
 * materiae albus: textura sola colorem dat. Textura utrimque
 * repetitur.
 *
 * Redde: index materiae, aut -I si argumenta prava (imago vacua),
 * materiae nimis multae aut memoria deficit
 */
s32
statua_structor_materia_texturae (
    StatuaStructor* s,
    constans Imago* imago);

/*
 * statua_structor_texturas_alienas - an imagines ALIENAE maneant
 *
 * Initio (FALSUM) structor quamque imaginem transcribit. Cum VERUM,
 * imagines postea datae (statua_structor_materia_texturae, tabulae)
 * NON transcribuntur: statua pixela vocantis monstrat, quae vivere
 * debent dum statua vivit et mutari non debent. Sic multae statuae
 * easdem texturas habent et pictor machinae eas semel onerat (per
 * locum pixelorum numerat).
 */
vacuum
statua_structor_texturas_alienas (
    StatuaStructor* s,
               b32  alienae);

/*
 * statua_structor_materia_similis - materiam iam additam iterare cum
 * colore alio: eandem texturam et tabulas (nullae imagines novae) et
 * eosdem mores habet; color (sRGB 0 .. 255) texturam multiplicat.
 *
 * Redde: index materiae novae, aut -I si structor NIHIL, materia extra
 *        fines aut materiae nimis multae
 */
s32
statua_structor_materia_similis (
    StatuaStructor* s,
               s32  materia,
               f32  rubrum,
               f32  viride,
               f32  caeruleum);

/*
 * statua_structor_tabulam_normalium - tabulam relevi materiae iam
 * additae dare (imago copiatur): rgb normalis in spatio tangente,
 * viride sursum imaginis. Materia sine textura coloris utrimque
 * repetit.
 *
 * @vis: declinatio per hoc multiplicatur (I ordinaria)
 *
 * Redde: FALSUM si argumenta prava, texturae nimis multae aut
 * memoria deficit
 */
b32
statua_structor_tabulam_normalium (
    StatuaStructor* s,
               s32  materia,
    constans Imago* imago,
               f32  vis);

/*
 * statua_structor_tabulam_physicam - tabulam asperitatis (viride),
 * metalli (caeruleum) et occlusionis (rubrum) materiae dare. Viride
 * per (I minus nitorem) materiae multiplicatur, caeruleum per
 * metallum eius: materia cuius metallum ZEPHYRUM est metallica non
 * fit, quidquid tabula dicit.
 *
 * @obscuratio: 0 .. 1, quantum rubrum lucem ambientem minuit; cogitur
 */
b32
statua_structor_tabulam_physicam (
    StatuaStructor* s,
               s32  materia,
    constans Imago* imago,
               f32  obscuratio);

/*
 * statua_structor_materiam_polire - nitorem et metallum materiae
 * iam additae ponere (ambo initio ZEPHYRUM: hebes, non metallica)
 *
 * @materia: index a statua_structor_materia redditus
 * @nitor: 0 hebes .. 1 speculum (I minus asperitatem); cogitur
 * @metallum: 0 .. 1; cogitur
 *
 * Redde: FALSUM si structor NIHIL aut materia extra fines
 */
b32
statua_structor_materiam_polire (
    StatuaStructor* s,
               s32  materia,
               f32  nitor,
               f32  metallum);

/*
 * statua_structor_materiam_proicere - materiam iam additam
 * PROIECTAM facere: textura et tabulae eius per locum in statua
 * leguntur, non per coordinatas texturae (StatuaMateria.proiecta).
 * Materia utrimque repetit.
 *
 * @tegula: latus tegulae in unitatibus statuae; maius ZEPHYRO et
 *          finitum
 *
 * Redde: FALSUM si structor NIHIL, materia extra fines aut tegula
 *        prava
 */
b32
statua_structor_materiam_proicere (
    StatuaStructor* s,
               s32  materia,
               f32  tegula);

/*
 * statua_structor_materiam_miscere - materiae iam PROIECTAE
 * mixtionem mensurarum dare (StatuaMateria.mixtio): textura coloris
 * iterum legitur, tegula @ratio maiore, et strepitu lento cum prima
 * miscetur; tonus late variatur.
 *
 * @ratio: maior uno, non maior mille
 *
 * Redde: FALSUM si structor NIHIL, materia extra fines aut non
 *        proiecta, aut ratio prava
 */
b32
statua_structor_materiam_miscere (
    StatuaStructor* s,
               s32  materia,
               f32  ratio);

/*
 * statua_structor_materiae_tempestatem - materiae iam PROIECTAE
 * tempestatem dare (StatuaMateria.tempestas): coordinatae texturae
 * triangulorum eius tum PONDERA sunt, non coordinatae - s
 * expositio, t stria, utrumque in [0, 1]
 * (statua_structor_triangulum, @coordinatae).
 *
 * @vis: maior ZEPHYRO, non maior uno
 *
 * Redde: FALSUM si structor NIHIL, materia extra fines aut non
 *        proiecta, aut vis prava
 */
b32
statua_structor_materiae_tempestatem (
    StatuaStructor* s,
               s32  materia,
               f32  vis);

/*
 * statua_structor_materia_nivalis - an materia NIVEM accipiat
 * (StatuaMateria.nivalis). Omnis materia structoris eam accipit;
 * hoc eam tollit (res quae nive non tegitur: flamma, lux) aut
 * reddit.
 *
 * Redde: FALSUM si structor NIHIL aut materia extra fines
 */
b32
statua_structor_materia_nivalis (
    StatuaStructor* s,
               s32  materia,
               b32  nivalis);

/* res quae inter oculum et personam celatam cedit (StatuaMateria
 * .cedens). Redde: ut statua_structor_materia_ubique */
b32
statua_structor_materia_cedens (
    StatuaStructor* s,
               s32  materia,
               b32  cedens);

/* res parva quae prope oculum evanescit (StatuaMateria.parva). Redde: ut
 * statua_structor_materia_ubique */
b32
statua_structor_materia_parva (
    StatuaStructor* s,
               s32  materia,
               b32  parva);

/* color texturae e longinquo leniter legitur (StatuaMateria
 * .procul_lenis). Redde: ut statua_structor_materia_ubique */
b32
statua_structor_materia_procul_lenis (
    StatuaStructor* s,
               s32  materia,
               b32  lenis);

/*
 * statua_structor_materia_ubique - res quae etiam extra terram
 * propinquam pingitur (StatuaMateria.ubique): aves procul visae.
 * Materia structoris initio talis non est.
 *
 * Redde: FALSUM si structor NIHIL aut materia extra fines
 */
b32
statua_structor_materia_ubique (
    StatuaStructor* s,
               s32  materia,
               b32  ubique);

/*
 * statua_structor_materia_fluens - AQUA quae fluit
 * (StatuaMateria.fluens). Coordinatae triangulorum eius unitates
 * sunt: s trans cursum, t via secundum cursum.
 *
 * Redde: FALSUM si structor NIHIL aut materia extra fines
 */
b32
statua_structor_materia_fluens (
    StatuaStructor* s,
               s32  materia,
               b32  fluens);

/*
 * statua_structor_materiam_ventilare - quantum materia VENTO
 * moveatur (StatuaMateria.ventosa, .tremula; ZEPHYRUM utrumque: stat,
 * ut omnis materia structoris initio). Negativa ut ZEPHYRUM.
 *
 * Redde: FALSUM si structor NIHIL aut materia extra fines
 */
b32
statua_structor_materiam_ventilare (
    StatuaStructor* s,
               s32  materia,
               f32  ventosa,
               f32  tremula);

/*
 * statua_structor_triangulum - triangulum unum
 *
 * @intus: punctum a quo facies aversa esse debet
 * @coordinatae: sex numeri (s t per verticem, ordine a b c), aut
 *         NIHIL (0.5 0.5 ubique)
 *
 * Triangulum sine area, materia extra fines aut structor NIHIL:
 * nihil fit.
 */
vacuum
statua_structor_triangulum (
        StatuaStructor* s,
                   s32  materia,
    StereometriaVector  a,
    StereometriaVector  b,
    StereometriaVector  c,
    StereometriaVector  intus,
          constans f32* coordinatae);

/*
 * statua_structor_tubus - tubus aut conus truncatus inter duo puncta
 *
 * @radius_a, @radius_b: radii in finibus; radius_b 0 = conus
 * @latera:  III .. XXXII
 * @t_a, @t_b: coordinata texturae t in finibus (s circum tubum a 0
 *           ad 1 it)
 * @clausus: finis b operculo clauditur (truncus sectus)
 *
 * Fines apertos relinquit nisi 'clausus'. Longitudo nulla aut latera
 * extra fines: nihil fit.
 */
vacuum
statua_structor_tubus (
        StatuaStructor* s,
                   s32  materia,
    StereometriaVector  a,
                   f32  radius_a,
    StereometriaVector  b,
                   f32  radius_b,
                   i32  latera,
                   f32  t_a,
                   f32  t_b,
                   b32  clausus);

/*
 * statua_structor_gleba - gleba facierum planarum (coma foliorum,
 * saxum): icosaedron cuius vertices fortuito moventur
 *
 * @radii:     semiaxes (x y z)
 * @asperitas: 0 .. 1; quantum radius cuiusque verticis variatur
 * @semen:     fortuita; semen idem, gleba eadem
 *
 * XX triangula. Radius nullus aut negativus: nihil fit.
 */
vacuum
statua_structor_gleba (
        StatuaStructor* s,
                   s32  materia,
    StereometriaVector  centrum,
    StereometriaVector  radii,
                   f32  asperitas,
                   i32  semen);

/* statua_structor_capsa - capsa recta: @imum medium faciei imae,
 * @mensura latitudo (x), altitudo (y), profunditas (z). XII
 * triangula */
vacuum
statua_structor_capsa (
        StatuaStructor* s,
                   s32  materia,
    StereometriaVector  imum,
    StereometriaVector  mensura);

/* triangula adhuc addita (0 si NIHIL) */
i32
statua_structor_triangula (
    constans StatuaStructor* s);

/*
 * statua_structor_finire - Statuam finitam reddere
 *
 * Nodus unus (radix, sine signis), rete unum, pars una per materiam
 * quae triangula habet, ordine materiarum. Structor postea adhuc
 * adhiberi potest (triangula addere, iterum finire: statua nova).
 *
 * Redde: NIHIL si structor NIHIL, triangula nulla, aut memoria
 * deficit
 */
Statua*
statua_structor_finire (
    StatuaStructor* s);

#endif /* STATUA_STRUCTOR_H */
