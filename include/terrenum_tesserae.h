/* terrenum_tesserae.h - solum generatum SINE FINE: tesserae circa
 * punctum struuntur et procul dimittuntur (project-specs/
 * terrenum-spec.md VI; pictura-gpu-spec.md regula IX, gradus VIII)
 *
 * TESSERA quadratum soli est, TERRENUM_TESSERAE_LATUS unitatum,
 * indicibus integris (tx, t_z) nominatum: angulus eius in mundo
 * (tx * latus, t_z * latus). Tessera ex SEMINE et LOCO solis pendet,
 * numquam ex vicinis: quovis ordine structa eadem est.
 *
 * Quaeque tessera viva tenet:
 *   - statuam suam (terrenum_statua.h: solum, aqua, res quarum pes
 *     in ea stat), cum matricibus et sphaeris partium;
 *   - partem suam tabulae gressus (genus et altitudo per cellam):
 *     altitudo FACIEI PICTAE in medio cellae (generator in angulis
 *     facierum solis rogatur), aqua ubi facies sub aqua est, solidum
 *     ubi truncus aut saxum stat; SCANDIBILIS ubi facies picta
 *     praerupta est (clivus saltem TERRENUM_RUPIS_CLIVUS): rupes.
 *
 * CURARE (quoque quadro): tesserae ultra radium picturae plus I
 * dimittuntur; deinde usque ad N tesserae absentes intra radium
 * picturae struuntur, proximae primum. Vocans N eligit: sumptus
 * quadri in manu eius est.
 *
 * FENESTRA GRESSUS: tabula una (MundusSolum) tesseras intra radium
 * gressus circa tesseram mediam tegit. Cum punctum in tesseram aliam
 * transit ET omnes tesserae fenestrae novae vivunt, tabula IN LOCO
 * rescribitur (index idem manet: Mundus eam tenere potest). Donec
 * vivunt fenestra vetus manet.
 *
 * Machinam graphicam nescit. Vocans qui statuas in machinam tulit
 * dimissionem audit (terrenum_tesserae_dimissionem_ponere): vocatur
 * ANTE quam memoria tesserae solvitur.
 *
 * NONDUM: versiones tesserarum et editio (res posita aut remota);
 * iudicium tesserarum extra visum; f32 procul ab origine tremit.
 */
/* <aedilis corpus="lib/terrenum_tesserae.c"/> */
#ifndef TERRENUM_TESSERAE_H
#define TERRENUM_TESSERAE_H

#include "latina.h"
#include "piscina.h"
#include "statua.h"
#include "statua_pictura.h"
#include "mundus_solum.h"
#include "terrenum.h"
#include "terrenum_statua.h"

#define TERRENUM_TESSERAE_LATUS            32.0f
/* cellae tabulae gressus in latere tesserae */
#define TERRENUM_TESSERAE_CELLAE           CXXVIII
#define TERRENUM_TESSERAE_RADIUS_MAXIMUS   V
/* (2 * (radius maximus + 1) + 1) quadratum */
#define TERRENUM_TESSERAE_MAXIMAE          CLXIX

nomen structura TerrenumTesserae TerrenumTesserae;

nomen vacuum (*TerrenumTesseraeDimissio)(
             vacuum* ctx,
    constans Statua* statua);

nomen structura {
    i32 vivae;       /* nunc */
    i32 structae;    /* ab initio */
    i32 dimissae;    /* ab initio */
    i32 fenestrae;   /* quotiens fenestra gressus scripta est */
    i32 vestitae;    /* tesserae vivae quae molem rupis habent */
} TerrenumTesseraeNumeri;

/*
 * terrenum_tesserae_creare
 *
 * @regio:           transcribitur
 * @radius_picturae: tesserae in quamque partem a media (I ..
 *                   TERRENUM_TESSERAE_RADIUS_MAXIMUS); latus quadrati
 *                   picti 2 * radius + 1 tesserae
 * @radius_gressus:  fenestra gressus (0 .. radius_picturae)
 * @piscina:         copia ipsa et fenestra; tesserae piscinas suas
 *                   habent
 *
 * Redde: NIHIL si argumenta prava aut memoria deficit
 */
TerrenumTesserae*
terrenum_tesserae_creare (
    constans TerrenumRegio* regio,
                       i32  radius_picturae,
                       i32  radius_gressus,
                   Piscina* piscina);

/* omnes tesserae dimittuntur (dimissio vocatur) */
vacuum
terrenum_tesserae_destruere (
    TerrenumTesserae* t);

/*
 * terrenum_tesserae_rupem_ponere - materia rupis tesserarum POSTHAC
 * structarum (terrenum_statua.h; structura copiatur, imagines non:
 * vivant quamdiu copia). NIHIL: color petrae unus, ut initio.
 */
vacuum
terrenum_tesserae_rupem_ponere (
                 TerrenumTesserae* t,
    constans TerrenumRupesMateria* rupes);

/*
 * terrenum_tesserae_vestitum_ponere - rupes VESTITAE (terrenum_moles.h)
 *
 * Cum VERUM, terrenum_tesserae_curare quoque vocatu UNI tesserae
 * vivae molem rupis struit: statuam alteram, materia rupis
 * (terrenum_tesserae_rupem_ponere) si data est. Tesserae FENESTRAE
 * GRESSUS primum et quovis vocatu; ceterae (proxima primum) solum
 * vocatu quo nulla tessera soli structa est. Structio lenta est
 * (centena millisecunda): una per quadrum. Tessera sine rupe molem
 * non habet. Dimissio pro statua molis quoque vocatur.
 *
 * TABULA GRESSUS molem novit: cella super quam moles solum superat
 * altitudinem summam molis accipit et scandibilis fit (summa
 * cellularum ambulantur, latera scanduntur). Una altitudo per
 * cellam: sub tecto ambulari non potest. FENESTRA GRESSUS ergo non
 * scribitur donec moles cuiusque tesserae suae temptata est:
 * terrenum_tesserae_solum NIHIL reddit per vocatus primos (vocans
 * curare iteret).
 */
vacuum
terrenum_tesserae_vestitum_ponere (
    TerrenumTesserae* t,
                 b32  vestita);

/* dimissio NIHIL: nemo audit */
vacuum
terrenum_tesserae_dimissionem_ponere (
            TerrenumTesserae* t,
    TerrenumTesseraeDimissio  dimissio,
                      vacuum* ctx);

/*
 * terrenum_tesserae_curare - copiam ad punctum (x, z) aptare
 *
 * @struendae: tesserae summum hoc vocatu struendae
 *
 * Redde: numerus structarum hoc vocatu
 */
i32
terrenum_tesserae_curare (
    TerrenumTesserae* t,
                 f32  x,
                 f32  z,
                 i32  struendae);

/*
 * terrenum_tesserae_curare_circa - ut terrenum_tesserae_curare, sed
 * media PICTURAE (x, z) et media GRESSUS (gressus_x, gressus_z)
 * seiunctae: tesserae circa (x, z) struuntur et dimittuntur, fenestra
 * gressus circa (gressus_x, gressus_z) scribitur (tormentum dirigens:
 * pictura circa medium iactus, gressus circa personam). Fenestra non
 * scribitur dum tessera eius deest (prior manet).
 */
i32
terrenum_tesserae_curare_circa (
    TerrenumTesserae* t,
                 f32  x,
                 f32  z,
                 f32  gressus_x,
                 f32  gressus_z,
                 i32  struendae);

/* VERUM si tessera (tx, t_z) vivit */
b32
terrenum_tesserae_vivit (
    constans TerrenumTesserae* t,
                          s32  tx,
                          s32  t_z);

/* index tesserae quae punctum tenet (pavimentum, etiam negativum) */
s32
terrenum_tesserae_index (
    f32 v);

/*
 * terrenum_tesserae_descensus - licetne in (x, z) ex alto descendere
 * (tormentum), et qua altitudine? Ex GENERATORE respondet, ergo
 * ubivis, etiam ubi nulla tessera structa est.
 *
 * *y: superficies aquae ubi aqua alta est (natatur), aliter solum.
 * Redde: FALSUM si t aut y NIHIL, aut truncus arboris aut saxum
 * propius quam TERRENUM_TESSERAE_DESCENSUS_SPATIUM a margine suo est
 */
#define TERRENUM_TESSERAE_DESCENSUS_SPATIUM 0.5f
b32
terrenum_tesserae_descensus (
    constans TerrenumTesserae* t,
                          f32  x,
                          f32  z,
                          f32* y);

/* tabula gressus; NIHIL donec fenestra prima scripta est. Index
 * idem manet dum copia vivit. */
MundusSolum*
terrenum_tesserae_solum (
    TerrenumTesserae* t);

/*
 * terrenum_tesserae_locatas - tesserae vivae ut locatae (statua,
 * matrices, sphaerae, locatio identitas), pro pictore
 *
 * Redde: numerus scriptarum (non plus capacitate)
 */
i32
terrenum_tesserae_locatas (
    constans TerrenumTesserae* t,
                 StatuaLocata* locatae,
                          i32  capacitas);

/* moles rupium tesserarum vivarum ut locatae, ut
 * terrenum_tesserae_locatas; Redde: numerus scriptarum */
i32
terrenum_tesserae_moles_locatas (
    constans TerrenumTesserae* t,
                 StatuaLocata* locatae,
                          i32  capacitas);

/* statua VACUA (nodus unus sine reti), finita: locus pro hospite qui
 * statuam loci postulat dum tesserae solum ferunt */
Statua*
terrenum_tesserae_locus_vacuus (
    TerrenumTesserae* t);

vacuum
terrenum_tesserae_numeri (
    constans TerrenumTesserae* t,
       TerrenumTesseraeNumeri* numeri);

#endif /* TERRENUM_TESSERAE_H */
