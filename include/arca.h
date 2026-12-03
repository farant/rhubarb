/* arca.h - ARCA: volumen in situlam sigillatum (arca-spec II.8;
 * arca-plan-2 T6). Componit arca_volumen (plagula), arca_segmentum
 * (textus segmenti) et arca_situla (situla).
 *
 * SIGILLATIO (arca_volumen_sigillare), cursus unus:
 *   1. finis rivi: memoria localis creditur solum si enumeratio
 *      situlae congruit; aliter enumeratio vincit et memoria
 *      rescribitur. Lacuna in k error est.
 *   2. rivus vacuus et incarnatio sine imagine: imago prima.
 *   3. donec nihil novi: acta post M (ad summum X milia et VII MiB),
 *      DEINDE massae post B (ordo hic: massa quam actum nominat
 *      numquam segmento posteriori cadit); quaeque massa nova sub
 *      nomine suo clavato ponitur nisi iam adest; segmentum ponitur;
 *      memoria scribitur.
 *
 *      Pagina massarum PLENA (ARCA_SEGMENTI_MASSAE_MAXIMAE): segmentum
 *      massas SOLAS fert et acta cursu proximo eunt - aliter actum
 *      segmento PRIORE quam massa sua caderet (recensio C1).
 *
 * ANTE gradum 2 et 3 (recensio C2, C3, I4):
 *   - rivus non vacuus: segmentum ULTIMUM capitur et actum eius
 *     ultimum (et massa ultima) cum volumine comparatur; cauda sine
 *     actis: retro donec acta inveniuntur. Volumen cuius historia
 *     alia est recusatur ("discedit"). Sumptus: lectio una per cursum.
 *   - rivus vacuus: si situla incarnationem huius replicae RECENTIOREM
 *     tenet, recusatur (restitutio ordinaria novissimam sumit).
 *   - massa cuius contentum sigillo suo non congruit, et lacuna in
 *     ordine massarum: recusantur antequam segmentum ponitur.
 *
 * Ergo segmentum in situla = massae eius ibi sunt. Ruina in quovis
 * gradu statum relinquit quem cursus proximus complet: nihil
 * superscribitur, nulla lacuna. Nihil novi = nulla scriptio.
 *
 * RIVUS CUIUSQUE INCARNATIONIS AB ACTO I INCIPIT (sententia T6):
 * incarnatio post restitutionem acta omnia iterum sigillat (massae
 * iam adsunt: HEAD solum). Rivus ergo per se sufficit - restitutio
 * numquam incarnationem veterem poscit.
 *
 * Volumen SOLUM LEGITUR. Scriptor unus per volumen supponitur (servus
 * unus, horologium unum): duo sigillatores simul k idem bis ponere
 * possent, quod enumeratio postea ut errorem nominat.
 *
 * Memoria: quisque gradus in piscina sua brevi; in piscina vocantis
 * solum causa. */
#ifndef ARCA_H
#define ARCA_H

/* <aedilis corpus="lib/arca.c"/> */

#include "latina.h"
#include "chorda.h"
#include "piscina.h"
#include "xar.h"
#include "fasti.h"
#include "volumen.h"
#include "arca_situla.h"

/* acta segmenti: octeti plani ad summum (infra
 * ARCA_SEGMENTI_OCTETI_MAXIMI, ut index massarum locum habeat) */
#define ARCA_SEGMENTI_ACTA_OCTETI    (VII * MXXIV * MXXIV)
#define ARCA_SEGMENTI_MASSAE_MAXIMAE (V * M)

/* quid cursus fecit */
nomen structura {
             i32 segmenta;      /* segmenta posita */
             s64 acta;          /* acta in eis */
             i32 massae;        /* massae positae */
             i32 massae_iam;    /* massae quae iam aderant */
             i64 octeti;        /* octeti plani positi (omnia genera) */
             b32 imago;         /* imago posita */
    ArcaTerminus finis;         /* finis rivi post cursum */
} ArcaRelatio;

/* volumen sigillare usque ad statum praesentem. via_memoriae:
 * memoria localis (NIHIL = nulla; enumeratio semper). relatio NIHIL
 * licet. FALSUM: causa titulum aut gradum nominat, numquam secretum;
 * quod iam positum est manet et cursus proximus pergit. */
b32
arca_volumen_sigillare (
            ArcaSitula* s,
               Volumen* volumen,
    constans character* via_memoriae,
           ArcaRelatio* relatio,
                chorda* causa,
               Piscina* piscina);

/* imaginem nunc capere et ponere (hebdomadalis; ante mutationes
 * formae). relatio->imago et ->octeti augentur. */
b32
arca_volumen_imaginem_sigillare (
     ArcaSitula* s,
        Volumen* volumen,
    ArcaRelatio* relatio,
         chorda* causa,
        Piscina* piscina);

/* RESTITUTIO (arca-spec II.9; arca-plan-2 T7). In viam quae NON
 * exsistere debet; iuxta eam ut "<via_exitus>.restituens" aedificatur
 * et in fine renominatur (relictum prius deletur: restitutio
 * interrupta ab initio incipit). SITULA NUMQUAM SCRIBITUR.
 *
 *   1. incarnatio: data, aut (vacua) NOVISSIMA replicae.
 *   2. imago novissima cuius (M, B) finem rivi non superat (rivus
 *      sine segmentis: novissima); nulla: volumen vacuum cum replica
 *      data.
 *   3. segmenta ordine k quae ultra imaginem eunt: caput cum titulo
 *      et cum segmento priore congruere debet; ordines massarum vacui
 *      ANTE acta; acta supra M imaginis verbatim.
 *   4. omnis massa cuius contentum vacuum est ex situla capitur,
 *      sigillum eius probatur, ordo impletur. Nulla vacua manet.
 *   5. incarnatio NOVA notatur (replica eadem), ordine nominum SUPRA
 *      omnes incarnationes replicae in situla - etiam si horologium
 *      huius machinae retro est (recensio C3).
 *
 * FALSUM: causa obiectum nominat (titulum, aut k segmenti absentis);
 * nec via_exitus nec ".restituens" relinquitur. Imago laesa recusatio
 * est, non lapsus ad segmenta sola.
 *
 * relatio: segmenta et acta APPLICATA, massae captae, octeti plani
 * capti, imago = imago adhibita, finis = finis rivi. */
b32
arca_volumen_restituere (
            ArcaSitula* s,
                chorda  replica,
                chorda  incarnatio,
    constans character* via_exitus,
           ArcaRelatio* relatio,
                chorda* causa,
               Piscina* piscina);

/* idem, sed NULLA imago adhibetur: volumen vacuum cum replica et
 * OMNIA segmenta ab acto I (rivus per se sufficit). Via cum imago
 * laesa est aut titulo suo non congruit. Tabulae extra acta NON
 * redeunt; columnae NULL actorum et momenta manifesti non omnino ut
 * in fonte sunt (worklog). */
b32
arca_volumen_restituere_sine_imagine (
            ArcaSitula* s,
                chorda  replica,
                chorda  incarnatio,
    constans character* via_exitus,
           ArcaRelatio* relatio,
                chorda* causa,
               Piscina* piscina);


/* ==================================================
 * VERIFICATIO ET STATUS (arca-spec II.10; arca-plan-2 T8)
 *
 * VITIUM = quod in situla (aut in comparatione) inventum est; functio
 * tunc VERUM reddit et vitia enumerat. FALSUM = probatio ipsa currere
 * non potuit (enumeratio defecit, anulus abest, nulla incarnatio):
 * causa dicit cur. Vocator ergo ET reditum ET numerum vitiorum
 * spectet. SITULA NUMQUAM SCRIBITUR.
 * ================================================== */

/* vitia ad summum; ultra hunc numerum vitium unum "plura" additur et
 * probatio sistit */
#define ARCA_VITIA_MAXIMA C

/* titulus: obiectum situlae (segmentum absens: directorium + k VIII
 * signorum; M et B eius nesciuntur) aut "actum <seq>". vitium: quid,
 * numquam secretum. */
nomen structura {
    chorda titulus;
    chorda vitium;
} ArcaVitium;

/* quid verificatio inspexit */
nomen structura {
          chorda incarnatio;    /* incarnatio inspecta (novissima) */
             i32 segmenta;      /* segmenta aperta et sana */
             i32 massae;        /* massae nominatae quae adsunt */
             i32 imagines;      /* imagines enumeratae */
             i32 specimen;      /* obiecta capta et aperta */
    ArcaTerminus finis;         /* segmentum ultimum enumeratum */
} ArcaInspectio;

/* incarnationem NOVISSIMAM replicae verificare. Anulum poscit.
 *
 * SEMPER (enumeratio): k ab I sine lacuna et sine iteratione, M et B
 * non decrescentes; OMNE segmentum capitur, aperitur, legitur, caput
 * contra titulum et contra segmentum prius probatur (ut restitutio);
 * omnis massa quam segmentum nominat obiectum habere debet
 * (enumeratio una "<arca>/massae/", non HEAD per massam). Segmenta
 * rivi OMNES massas nominant (rivus ab acto I et massa I incipit):
 * imago ergo ad hoc non capitur.
 *
 * specimen > 0: praeterea tot obiecta FORTUITA ET DISTINCTA ex massis
 * praesentibus et imaginibus capiuntur et aperiuntur: massae SHA-256
 * contra segmentum, imago ut volumen aperta contra titulum
 * suum. specimen >= copia: omnia. Spatium operis: obiectum maximum
 * bis (sigillatum et planum).
 *
 * Quae NON videt: segmentum ULTIMUM deletum (rivus brevior apparet;
 * sigillatio proxima id iterum ponit); massam aut imaginem mutatam
 * extra specimen.
 *
 * inspectio NIHIL licet; vitia (Xar de ArcaVitium, in piscina
 * vocantis) necessaria. */
b32
arca_volumen_verificare (
       ArcaSitula*  s,
           chorda   replica,
              i32   specimen,
    ArcaInspectio*  inspectio,
              Xar** vitia,
           chorda*  causa,
          Piscina*  piscina);

/* acta rivi cum volumine VIVO comparare (incarnatio VIVI, non
 * novissima situlae). Acta sola restituuntur (sine imagine, sine
 * massis) in "<opus>/<fortuitum>.comparatio", quod semper deletur:
 * ergo simul probatur omne segmentum applicari posse. Deinde actum
 * quodque usque ad M rivi omni columna comparatur; acta viva ultra M
 * non spectantur. Vivum SOLUM LEGITUR.
 *
 * vitia: "actum <seq>" (differt, aut in vivo abest), aut
 * titulus segmenti quod capi, legi aut applicari non potuit (tunc
 * nihil comparatur). Lacuna in rivo: FALSUM (verificare eam nominat).
 * *comparata (NIHIL licet): acta comparata. */
b32
arca_volumen_acta_comparare (
    ArcaSitula*  s,
       Volumen*  vivum,
           s64*  comparata,
           Xar** vitia,
        chorda*  causa,
       Piscina*  piscina);

/* momenta: tempus mutationis obiecti secundum situlam (0 = nullum
 * tale obiectum); aetas = nunc - momentum, vocatoris est */
nomen structura {
          chorda incarnatio;            /* novissima replicae */
    ArcaTerminus finis;                 /* finis rivi (k 0 = vacuus) */
     MomentumSec segmentum_novissimum;
     MomentumSec imago_novissima;
             i32 claves_versio;         /* summa in situla; 0 = nulla */
} ArcaStatus;

/* status incarnationis novissimae. Solum enumerat: s->anulus NIHIL
 * licet (credentiale solum legens sufficit). Situla sine incarnatione
 * huius replicae: FALSUM, causa plana. Lacuna in rivo: FALSUM, causa
 * numerum nominat. */
b32
arca_volumen_status (
    ArcaSitula* s,
        chorda  replica,
    ArcaStatus* status,
        chorda* causa,
       Piscina* piscina);

#endif /* ARCA_H */
