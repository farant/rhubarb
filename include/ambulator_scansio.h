/* ambulator_scansio.h - persona ducta domos, castella, rupes scandit
 * (scansio.h, scansor_figura.h)
 *
 * QUANDO PREHENDITUR: persona in aere est et non iam surgit, bulla
 * saltus iam aliquamdiu TENETUR, baculus versus murum tendit, et ansa
 * supra umeros est. Ergo qui ambulat, currit, de margine cadit aut
 * bullam solum tangit (etiam in aere iterum) numquam prehendit; quod
 * infra umeros est calcatur. Qui murum dimisit non iterum prehendit
 * donec bullam denuo premat.
 *
 * DUM TENET: persona ipsa pendet (bulla non iam tenenda). Baculus
 * versus murum = sursum, a muro = deorsum, a latere = a latere; saltus
 * = ad ansam longinquam eo quo baculus tendit, baculo a muro tento =
 * retro ad murum adversum; B (clavis x) dimittit. Corpus fertur
 * (mundus_corpus_ferre), sed 'scandit' VERUM habet ut pugna, vicani,
 * pedes id sciant.
 *
 * FACIES: triangula PICTA circa personam (solum, moles, saxa, opera
 * quae gressum habent) COPIANTUR, ansae in filo operarii quaeruntur;
 * solum postquam lusor bulla tenta salit. Ambulans nihil constat.
 *
 * USUS:
 *   ambulator_scansionem_initiare(&s, piscina, tesserae, operarii);
 *   gradu quoque ante mundum:
 *     ambulator_scansionem_personae(&s, persona, tituli, generatio);
 *     ambulator_scansionem_curare(&s, &lusor, dt);
 *   quadro quoque, post habitus ceteros, ante pedes et pannum:
 *     ambulator_scansionis_personam(&s, &lusor, ms, &locata);
 */
#ifndef AMBULATOR_SCANSIO_H
#define AMBULATOR_SCANSIO_H

/* <aedilis corpus="lib/ambulator_scansio.c"/> */

#include "latina.h"
#include "chorda.h"
#include "mundus_lusor.h"
#include "opifices.h"
#include "piscina.h"
#include "scansio.h"
#include "scansio_ansae.h"
#include "scansor_figura.h"
#include "statua_pictura.h"
#include "terrenum_tesserae.h"

nomen structura {
          ScansioFacies* facies;     /* NIHIL: nulla */
                Piscina* piscina;    /* triangulorum */
                Piscina* laboris;    /* indicum et ansarum */
     StereometriaVector  centrum;
} AmbulatorScansioRegio;

nomen structura {
    i32 prehensiones;       /* ab initio */
    i32 emersiones;
    i32 lapsus;
    i32 regiones;
    i32 frustra;            /* gradus quibus ansa nulla idonea erat */
    s64 collectio_summa;    /* ms, in filo ludi */
    s64 opus_summum;        /* ms, a petitione ad regionem paratam */
} AmbulatorScansioNumeri;

nomen structura {
         TerrenumTesserae* tesserae;
                 Opifices* opifices;
             StatuaLocata* locatae;     /* laboris */
                      b32* liberae;
    AmbulatorScansioRegio  regio;       /* cui scansor credit */
          OpificisTessera  opus;
                      s64  petita_ms;
    AmbulatorScansioRegio  futura;      /* in opere */
    /* figura */
                  Piscina* piscina_figurae;
          constans Statua* persona;
                      i32  generatio;
                      b32  figura_valet;
            ScansorFigura  figura;
       StereometriaMatrix* matrices;    /* pictae */
       StereometriaMatrix* ultimae;     /* in spatio figurae */
                      b32  ultimarum;
                      f32  mixtio;      /* 0 .. 1: quota scansoris */
                      s64  picta_ms;
    /* status */
                  Scansor scansor;
                      b32 tenet;
                      b32 soluta;      /* bulla post casum dimissa */
                      f32 tenta;       /* quamdiu bulla tenta sit */
                      f32 reliquum;    /* temporis nondum acti */
                      f32 scala;
    /* iussum FIXUM: sensus scipionis in muro (sursum, dextrorsum) manet
     * dum scipio idem tenetur, etsi murus aut oculus vertitur */
                      b32 iussum_valet;
                      f32 iussum_dextrorsum;
                      f32 iussum_sursum;
                      f32 scipio_dextrorsum;   /* cum fixum est */
                      f32 scipio_sursum;
   AmbulatorScansioNumeri numeri;
} AmbulatorScansio;

/* @operarii: ut opifices_creare. FALSUM: memoria deficit; tum cetera
 * nihil faciunt */
b32
ambulator_scansionem_initiare (
    AmbulatorScansio* s,
             Piscina* piscina,
    TerrenumTesserae* tesserae,
                 s32  operarii);

vacuum
ambulator_scansionem_destruere (
    AmbulatorScansio* s);

/* figura mutata: ossa denuo leguntur. Figura sine ossibus domus non
 * scandit */
vacuum
ambulator_scansionem_personae (
    AmbulatorScansio* s,
     constans Statua* persona,
     constans chorda* tituli,
                 i32  generatio);

b32
ambulator_scansio_tenet (
    constans AmbulatorScansio* s);

/* persona alio lata est aut ludus alius incipit */
vacuum
ambulator_scansionem_purgare (
    AmbulatorScansio* s,
         MundusLusor* lusor);

/* ANTE mundus_lusor_gradi. Redde: quadrum denuo pingendum */
b32
ambulator_scansionem_curare (
    AmbulatorScansio* s,
         MundusLusor* lusor,
                 f32  secundae);

/* positura scandentis pro cyclo; breviter mixta ubi incipit et
 * desinit. @l: matrices substituuntur, validae ad vocationem
 * proximam */
vacuum
ambulator_scansionis_personam (
        AmbulatorScansio* s,
    constans MundusLusor* lusor,
                     s64  ms,
            StatuaLocata* l);

#endif /* AMBULATOR_SCANSIO_H */
