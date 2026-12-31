/* ambulator_sedes.h - ubi in insula nova opera hominum stare liceat
 *
 * Castella, castra, antra ex cellis suis nascuntur, quarum nulla vicinas
 * novit: in insula magna nimis multa essent. Hic insula tota SEMEL
 * legitur, antequam quidquam struitur, et cellae eliguntur: optima
 * quaeque prima, deinde ceterae quae ab electis satis distant. Regio
 * ergo nulla vacat, nec duo opera confinia sunt.
 *
 *   CASTELLA  ex situ ipso (castella_situs.h): terra aptissima prima
 *   ANTRA     ubi terra maxime surgit
 *   CASTRA    apud castella electa, deinde ex semine
 *   GIGANTES  ubi rupes plurimae locum cingunt, procul a castellis
 *
 * SERVATA: ubi formae graniti et schisti stabunt et in circis (loca
 * insulae, orbis_insulae_loca.h) nihil horum stat, ne quid moveatur cum
 * formae veniunt.
 *
 * OPPIDA: locus oppidi electus (mores.oppida) servatus est
 * eodem modo: castella, castra, antra, gigantes, stelae extra stant.
 *
 * Numeri omnes in ambulator_sedes_mores_ordinarii. In mundo sine insula nihil
 * agitur, et regio eadem manet.
 *
 * USUS (post saxa regionis, ante castella):
 *   (vacuum)ambulator_sedes_parare(&sedes, piscina, orbis, &mores,
 *       &regio);
 */
#ifndef AMBULATOR_SEDES_H
#define AMBULATOR_SEDES_H

/* <aedilis corpus="lib/ambulator_sedes.c"/> */

#include "latina.h"
#include "orbis_terrenum.h"
#include "piscina.h"
#include "terrenum.h"

#define AMBULATOR_SEDES_TENENDAE  IV
#define AMBULATOR_SEDES_OPPIDA    IV
/* terra oppidi, unitates mundi a turri: ut craticula soli in oppidum.h */
#define AMBULATOR_SEDES_OPPIDI_SEMI_LATITUDO  176
#define AMBULATOR_SEDES_OPPIDI_SUPRA     XLVIII
#define AMBULATOR_SEDES_OPPIDI_INFRA     144

/* locus cuius cella semper licet, prope initium ludi */
nomen structura {
    i32 genus;         /* TERRENUM_SEDES_* */
    f32 x;
    f32 z;
} AmbulatorSedesTenenda;

/* locus oppidi: turris, et quo oppidum descendit
 * (oppidum_situs_directio) */
nomen structura {
    s32 x;
    s32 z;
    s32 directio;
} AmbulatorSedesOppidum;

nomen structura {
    /* unitates inter puncta cellarum; propiores non ambae licent */
                      f32 distantia[TERRENUM_SEDIUM_GENERA];
                      i32 tenendarum;
    AmbulatorSedesTenenda tenendae[AMBULATOR_SEDES_TENENDAE];
                      i32 oppidorum;
    AmbulatorSedesOppidum oppida[AMBULATOR_SEDES_OPPIDA];
} AmbulatorSedesMores;

/* cellae generis unius: quadratum circa initium mundi */
nomen structura {
    f32  latus;        /* cellae, unitates */
    s32  semis;        /* cellae -semis .. semis - 1 */
     i8* licet;
    s32  numerus;      /* quot liceant */
} AmbulatorSedesGenus;

/* vivat quamdiu regio et transcripta */
nomen structura {
       AmbulatorSedesGenus  genera[TERRENUM_SEDIUM_GENERA];
                       i32  oppidorum;
     AmbulatorSedesOppidum  oppida[AMBULATOR_SEDES_OPPIDA];
    constans OrbisTerrenum* orbis;
} AmbulatorSedes;

/* circiter XXV castella, XL castra, CLXXX antra, LX gigantes in
 * insula DXII; in insula
 * communi nova (ambulator_mundi.h) etiam quae prope initium stant */
AmbulatorSedesMores
ambulator_sedes_mores_ordinarii (
    s32 semen,
    s32 latus);

/* sedes eligere et regioni dare. FALSUM: insula aut memoria deest, et
 * regio intacta manet. */
b32
ambulator_sedes_parare (
                   AmbulatorSedes* sedes,
                          Piscina* piscina,
           constans OrbisTerrenum* orbis,
     constans AmbulatorSedesMores* mores,
                    TerrenumRegio* regio);

#endif /* AMBULATOR_SEDES_H */
