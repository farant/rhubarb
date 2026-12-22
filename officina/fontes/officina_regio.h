/* officina_regio.h - Regio: memoria possessa machinulae (M2a)
 *
 * DECISUS (officina-m2-interview.md Q9/Q10 + diagnostica):
 * UNA reservatio mmap magna cum BASI FIXA (determinismus: cursus
 * identici -> monstratores identici -> vestigia differibilia; later
 * primus itineris-temporis v2). Paginae pigre committuntur (macOS
 * nativum) - reservatio gratis, pretium physicum = tactum solum.
 *
 * Monstratores veri SUNT monstratores machinulae (DECISUS 6 -
 * probatio_piscina identitatem monstratorum et ordinationem XVI
 * per valores veros asserit; ansae fictae corpus fallerent).
 *
 * TRES AREAE intra reservationem:
 *   globalia - collocatio conexionis (data, descriptores, cellae
 *              externae); cumulus simplex, numquam liberatur
 *   stiva    - arcae + tabulae registrorum machinulae (cursor
 *              machinulae est; regio fines solum praebet)
 *   acervus  - pons malloc/free/realloc (aedificata); allocator
 *              indicis liberi, bases >=XVI ordinatae SEMPER
 *              (piscina %XVI == 0 per valorem verum asserit),
 *              memoria INDETERMINATA manet (numquam zephyrum -
 *              custodia venenum recognoscibile ponit, non zerum)
 *
 * CUSTODIA (vexillum diagnosticum): venenum 0xAA in allocatione,
 * 0xDD in liberatione; probationes validitatis in liberare semper
 * (viles). Machinula regio_continet ad custodes legere/scribere
 * adhibet.
 *
 * UNA regio uno tempore (basis fixa) - figura, non defectus.
 *
 * PRAESTATIO GRADIBUS (M6 II.4). LEX: memoria scriptibilis est
 * postquam regio eam DEDIT (globalia allocata, acervus allocatus,
 * stiva praestita) - numquam "tota reservatio". Windows non
 * supercommittit: reservatio ibi spatium solum est, et pars quaeque
 * gradibus I MB praestatur dum crescit, nihil ante; pagina non
 * praestita ibi vitium accessus dat. In macOS et Linux paginae tactu
 * dantur ut semper, sed signa graduum ubique currunt. Praestatio
 * recusata (limes systematis in Windows, aut limes positus): acervus
 * et globalia NIHIL reddunt, stiva FALSUM, regio_causa_ultima causam
 * NOMINAT; data priora integra manent.
 */

#ifndef OFFICINA_REGIO_H
#define OFFICINA_REGIO_H

#include "latina.h"
#include "piscina.h"

nomen structura Regio Regio;


/* ==================================================
 * Vita
 * ================================================== */

/* Reservat aream ad basim fixam; NIHIL si basis non data est
 * (numquam basim aliam tacite accipit - determinismus ante
 * commodum). Structura moderaminis ex piscina. */
Regio*
regio_generare (
    Piscina* piscina);

/* Causa recusationis novissimae: cur regio_generare NIHIL reddidit
 * (errno aut basis aliena, nominata), aut cur praestatio recusata
 * est. regio_generare felix eam vacuat. */
constans character*
regio_causa_ultima (
    vacuum);
vacuum
regio_destruere (
    Regio* regio);


/* ==================================================
 * Fines + custodia
 * ================================================== */

vacuum*
regio_basis (
    constans Regio* regio);
memoriae_index
regio_magnitudo_tota (
    constans Regio* regio);
b32
regio_continet (
     constans Regio* regio,
    constans vacuum* locus);

/* SPATIUM ABSENTIAE (M5b II.1b). Symbolum datorum externum quod
 * nullus modulus definit sedem in spatio RESERVATO accipit, numquam
 * legibili (PROT_NONE): loculus unus per symbolum, tam latus ut
 * offset quivis verisimilis in loculo suo maneat. Machinula omnem
 * accessum contra hoc spatium probat et halitu NOMINATO sistit;
 * codex nativus aut hospes qui eo tangit vitium paginae accipit,
 * numquam data aliena legit. Basis fixa statim post regionem
 * (determinismus). */
#define REGIO_ABSENTIA_BASIS    ((memoriae_index)0x301000000000UL)
#define REGIO_ABSENTIA_LOCULUS  ((memoriae_index)0x40000000UL) /* 1GB */
#define REGIO_ABSENTIA_LOCULI   512
#define REGIO_ABSENTIA_TOTA \
    (REGIO_ABSENTIA_LOCULUS * (memoriae_index)REGIO_ABSENTIA_LOCULI)

/* sedes loculi 'index'; NIHIL extra [0, REGIO_ABSENTIA_LOCULI) */
vacuum*
regio_absentiae_sedes (
    constans Regio* regio,
               s32  index);
/* index loculi qui 'locus' continet; -I si extra spatium */
s32
regio_absentiae_index (
    constans vacuum* locus);

/* PRAESTATIO (M6 II.4; vide caput plagulae) */

/* Octeti toti quos regio praestitit (omnes partes); multiplum I MB */
memoriae_index
regio_praestita (
    constans Regio* regio);

/* LIMES PRAESTANDI: summa quam regio praestare licet (octeti);
 * ZEPHYRUM = sine limite (ordinarius). Petitio quae limitem
 * excederet TOTA recusatur. Probationes viam recusationis in omni
 * hospite sic aperiunt; applicatio scriptum sic coercere potest. */
vacuum
regio_limitem_praestandi_ponere (
             Regio* regio,
    memoriae_index  octeti);

/* MODUS SEVERUS (instrumentum probationis): regiones POSTEA generatae
 * paginas non praestitas vetant etiam in hospite POSIX (PROT_NONE +
 * mprotect), ut Windows semper facit - scriptio extra datum ruit
 * ubique. Ordinarius FALSUM. */
vacuum
regio_severitatem_ponere (
    b32 severa);

vacuum
regio_custodiam_ponere (
    Regio* regio,
      b32  custodia);
b32
regio_custodia (
    constans Regio* regio);


/* ==================================================
 * Globalia (collocatio conexionis; cumulus, sine liberatione)
 * ================================================== */

/* ordinatio = potestas duorum (0 -> I); NIHIL si spatium deest */
vacuum*
regio_globalia_allocare (
             Regio* regio,
    memoriae_index  magnitudo_octetorum,
    memoriae_index  ordinatio);
memoriae_index
regio_globalia_usus (
    constans Regio* regio);


/* ==================================================
 * Stiva (fines pro machinula)
 * ================================================== */

vacuum*
regio_stiva_initium (
    constans Regio* regio);
memoriae_index
regio_stiva_magnitudo_octetorum (
    constans Regio* regio);

/* Stivam usque ad offset 'finis' (ab initio stivae) scriptibilem
 * facit. Machinula ANTE scriptionem tabulati novi vocat. FALSUM si
 * finis ultra partem aut praestatio recusata (causa nominata). */
b32
regio_stivam_praestare (
             Regio* regio,
    memoriae_index  finis);
/* offset quo usque stiva iam praestita est (multiplum I MB) */
memoriae_index
regio_stiva_praestita (
    constans Regio* regio);


/* ==================================================
 * Acervus (pons malloc/free/realloc)
 * ================================================== */

/* n rotundatur ad XVI; fructus semper XVI-ordinatus; NIHIL si
 * spatium deest aut n == 0 */
vacuum*
regio_allocare (
             Regio* regio,
    memoriae_index  n);

/* FALSUM = monstrator alienus / iam liber / caput corruptum -
 * machinula halitum honestum ex hoc facit */
b32
regio_liberare (
     Regio* regio,
    vacuum* locus);

/* locus NIHIL -> allocare; contractio -> idem monstrator;
 * amplificatio -> novus + copia + liberatio veteris */
vacuum*
regio_reallocare (
             Regio* regio,
            vacuum* locus,
    memoriae_index  n);

/* census (numeratores diagnosticorum) */
memoriae_index
regio_acervus_usus (
    constans Regio* regio);
memoriae_index
regio_acervus_apex (
    constans Regio* regio);
memoriae_index
regio_numerus_allocationum (
    constans Regio* regio);
memoriae_index
regio_numerus_liberationum (
    constans Regio* regio);

#endif /* OFFICINA_REGIO_H */
