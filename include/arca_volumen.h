/* arca_volumen.h - quae arca in PLAGULA voluminis tangit (arca-spec
 * II.7; arca-plan-2 T2-T4): incarnatio, acta et massae ordine,
 * imago, acta verbatim restituta.
 *
 * Per volumen_scrinium laborat et tabulas voluminis NOVIT ('acta',
 * 'massae', 'praesentia'): haec cognitio probationibus contra
 * volumen more solito factum pinnatur (probatio_arca_volumen).
 *
 * PARS LEGENS (T2) nihil scribit praeter
 * arca_volumen_incarnationem_novare. Volumen ipsum modum "solum
 * legendi" non habet (scrinium READWRITE aperit): sigillator volumen
 * vivum more solito aperit et SOLOS lectores huius capitis vocat.
 *
 * INCARNATIO (arca-spec I, II.9): identitas huius VITAE voluminis.
 * Restitutio ex situla replicam servat et incarnationem novat;
 * servus communionis incarnationem apparatibus dicit, qui mutatam
 * videntes ab initio resynchronizant. In 'praesentia' sub clave
 * "volumen/incarnatio" stat; absens = replica ipsa (volumen numquam
 * restitutum nihil mutat). */
#ifndef ARCA_VOLUMEN_H
#define ARCA_VOLUMEN_H

/* <aedilis corpus="lib/arca_volumen.c"/> */

#include "latina.h"
#include "chorda.h"
#include "piscina.h"
#include "xar.h"
#include "volumen.h"
#include "arca_segmentum.h"

#define ARCA_CLAVIS_INCARNATIONIS "volumen/incarnatio"

/* incarnatio voluminis: valor notatus, aliter replica. Nihil scribit. */
chorda
arca_volumen_incarnatio (
    Volumen* volumen,
    Piscina* piscina);

/* incarnationem novam (ULID fortuitum) notare; replica immutata */
b32
arca_volumen_incarnationem_novare (
    Volumen* volumen);

/* idem, sed incarnatio nova ordine octetorum SUPRA 'infima' est
 * (vacua = sine limite): si ULID horologii eam non superat (horologium
 * retro), pars temporis ex 'infima' sumitur et uno augetur. FALSUM
 * (nihil scriptum) si 'infima' non XXVI signa Crockford est et ULID
 * eam non superat, aut tempus ultra finem ULID iret. */
b32
arca_volumen_incarnationem_novare_supra (
    Volumen* volumen,
     chorda  infima);

/* acta cum seq > post_seq, ordine seq: Xar de VolumenActum, omnes
 * columnae ut volumen_acta_legere. Sistit post 'limes' acta AUT cum
 * lineae eorum (arca_segmentum_actum_metiri) 'octeti_maximi'
 * excederent - sed SEMPER saltem unum actum reddit si ullum est
 * (actum fine maius solum segmentum facit). Xar vacuum si nulla;
 * NIHIL si vitium. */
Xar*
arca_volumen_acta_post (
    Volumen* volumen,
        s64  post_seq,
        i32  limes,
        i32  octeti_maximi,
    Piscina* piscina);

/* massae cum ordine (rowid tabulae) > post_ordine, ordine tabulae,
 * ad plurimum 'limes': Xar de ArcaMassaNota (sigillum, mensura
 * contenti). *ad_ordinem = ordo ultimae redditae (post_ordine si
 * nulla). NIHIL si vitium. */
Xar*
arca_volumen_massae_post (
    Volumen* volumen,
        s64  post_ordine,
        i32  limes,
        s64* ad_ordinem,
    Piscina* piscina);

/* termini praesentes: seq actus ultimi et ordo massae ultimae (0 si
 * nulla), in transactione legendi UNA */
b32
arca_volumen_terminos (
    Volumen* volumen,
        s64* seq_ultimum,
        s64* massa_ultima);


/* ==================================================
 * IMAGO (T3; arca-spec II.7, arca-plan-2 C8)
 * ================================================== */

/* imago voluminis in plagulam NOVAM: omnes tabulae, indices,
 * conspectus et incitamenta ex definitionibus servatis
 * (sqlite_master), omnes ordines copiati - PRAETER contenta massarum:
 * quaeque massa sigillum et ordinem suum servat, contentum vacuum.
 * Tabulae quas arca ignorat (applicationum) quoque copiantur.
 *
 * In transactione legendi UNA super fontem (per connexionem
 * secundam): imago statum unum et constantem tenet etiam dum scriptor
 * alius appendit; nihil in fonte scribitur.
 *
 * *seq et *massa_ordo: termini fontis in illo statu (acta cum seq <=
 * *seq in imagine sunt, nulla alia).
 *
 * Recusat (FALSUM, nulla plagula relicta): via_exitus iam exsistit;
 * fons tabulam virtualem habet (nominatur in arca_volumen_causa).
 * Ordines implicitos (rowid) tabularum applicationis non promittit;
 * massarum servat. */
b32
arca_volumen_imaginem_scribere (
               Volumen* volumen,
    constans character* via_exitus,
                   s64* seq,
                   s64* massa_ordo);

/* causa recusationis ultimae huius capitis (litterae staticae aut
 * nomen tabulae; numquam secretum); vacua si nulla */
constans character*
arca_volumen_causa (vacuum);


/* ==================================================
 * RESTITUTIO (T4; arca-spec II.7, II.9) - volumen quod NEMO ALIUS
 * apertum tenet
 * ================================================== */

/* volumen NOVUM VACUUM cum replica data: tabula actorum vacua (sine
 * acto "volumen-creatum" quod volumen novum more solito scribit -
 * acta restituenda seq I incipiunt). NIHIL si via iam exsistit aut
 * replica non XXVI signa Crockford. */
Volumen*
arca_volumen_condere (
               Piscina* piscina,
    constans character* via,
                chorda  replica);

/* ordinem massae cum contento VACUO ponere si nullus est (ordo
 * tabulae: ordo vocationum). VERUM etiam si iam aderat. */
b32
arca_volumen_massam_vacuam_ponere (
    Volumen* volumen,
     chorda  sigillum);

/* actum VERBATIM restituere: actum->seq debet esse numerus proximus
 * (seq ultimum + I); omnes columnae ut datae (seq_originis actus
 * proprii cum seq aequalis NULL scribitur, basis absens NULL - ut
 * volumen ipsum scribit). Effectus plagulae ut volumen originale
 * fecit: "plagula-condita" ponit, "plagula-remota" tollit - actus
 * replicae PROPRIAE in via sua, alienae sub "aliena/<replica>/".
 * Massa quam plagula condita nominat iam adesse debet (vel vacua).
 * FALSUM = nihil scriptum. */
b32
arca_volumen_actum_restituere (
                  Volumen* volumen,
    constans VolumenActum* actum);

/* contentum massae ex filo supplere: ordo sigilli adesse debet;
 * SHA-256 fili sigillo aequalis esse debet (aliter FALSUM, ordo
 * vacuus manet). Ordo iam plenus: VERUM, filum non legitur. Per
 * partes (memoria finita). */
b32
arca_volumen_massam_supplere (
               Volumen* volumen,
                chorda  sigillum,
    constans character* via_fili);

/* massae quarum contentum adhuc vacuum est (praeter massam chordae
 * vacuae, cuius contentum vere vacuum est); -I si vitium */
s32
arca_volumen_massae_vacuae (
    Volumen* volumen);

#endif /* ARCA_VOLUMEN_H */
