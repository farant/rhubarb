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
 *   5. incarnatio NOVA notatur (replica eadem).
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

#endif /* ARCA_H */
