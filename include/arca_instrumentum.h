/* arca_instrumentum.h - quae bin/arca AGIT (arca-spec II.11;
 * arca-plan-2 T10): profilum, lineae relationis, mandata. tools/arca.c
 * solum argumenta legit, horreum aperit et scribit: omnia hic contra
 * situlam fictam probantur.
 *
 * PROFILUM (C11), ~/.rhubarb/arca/<titulus>.stml - NULLUM secretum:
 *
 *   <arca horreum="r2-arca" situla="domus-arca"
 *         anulus="~/.rhubarb/arca/domus.anulus" opus="/var/tmp/arca">
 *     <volumen via="/var/lib/exemplar/pictor.volumen"/>
 *   </arca>
 *
 *   horreum  titulus aut via profili horrei (ibi credentiale)
 *   situla   nomen situlae
 *   opus     directorium EXSISTENS pro filis temporariis
 *   anulus   via fili anuli (0600). Deest: machina sine anulo
 *            (status; restitutio ex phrasi) - tunc 'arca' necessaria
 *   arca     identitas arcae (ex kit). Cum anulus adest, ex anulo
 *            sumitur et haec, si data, congruere debet
 *   volumen  via voluminis vivi; replica ex volumine legitur
 *
 * "~/" in anulo, opere et via voluminis per 'domus' expanditur.
 *
 * LINEAE: una per volumen in exitum; monita et vitia singula in
 * monita. NULLA linea secretum fert; phrasis solum per
 * 'phrasis_exitus' vocatori redditur, qui eam semel monstrat et
 * delet. Linea defectus vias sub "/.rhubarb/" celat.
 *
 * SERA: sigillatio et imago seram "<via voluminis>.arca.sera" tenent
 * (scriptor unus per volumen, arca.h); occupata = defectus, nihil
 * exspectatur.
 *
 * Reditus mandatorum: ARCA_EXITUS_BENE aut ARCA_EXITUS_DEFECTUS (et
 * vitium verificationis defectus est). Usus malus tools/arca.c est. */
#ifndef ARCA_INSTRUMENTUM_H
#define ARCA_INSTRUMENTUM_H

/* <aedilis corpus="lib/arca_instrumentum.c"/> */

#include "latina.h"
#include "chorda.h"
#include "chorda_aedificator.h"
#include "piscina.h"
#include "xar.h"
#include "fasti.h"
#include "horreum.h"
#include "arca.h"

#define ARCA_EXITUS_BENE      ZEPHYRUM
#define ARCA_EXITUS_DEFECTUS  I
#define ARCA_EXITUS_USUS      II

nomen structura {
                chorda  horreum;
                chorda  situla;
                chorda  arca;       /* vacua = non data */
    constans character* anulus;     /* NIHIL = nullus */
    constans character* opus;
                   Xar* volumina;   /* Xar de chorda (viae) */
} ArcaProfilum;

/* profilum legere et probare. Recusat (causa attributum aut elementum
 * NOMINAT, numquam viam): filum non STML; radix non 'arca';
 * attributum ignotum; horreum, situla aut opus deest aut vacuum; arca
 * non XXVI signa; nec anulus nec arca; filum anuli exsistens quod non
 * est filum regulare modi 0600; opus non directorium; elementum
 * ignotum; volumen sine via. domus NIHIL: "~/" recusatur. */
b32
arca_profilum_legere (
    constans character* via,
    constans character* domus,
          ArcaProfilum* profilum,
                chorda* causa,
               Piscina* piscina);

/* "arca <mandatum> <subiectum>: segmenta N acta N massae N (iam N)
 * octeti N imago N finis kkkkkkkk-M16-B16" */
chorda
arca_relationem_formare (
      constans character* mandatum,
                  chorda  subiectum,
    constans ArcaRelatio* relatio,
                 Piscina* piscina);

/* "arca verify <replica>: incarnatio I segmenta N massae N imagines N
 * specimen N acta N vitia N finis ..."; comparata < 0 (acta non
 * comparata): "acta -" */
chorda
arca_inspectionem_formare (
                    chorda  replica,
    constans ArcaInspectio* inspectio,
                       s64  comparata,
                       i32  vitia,
                   Piscina* piscina);

/* "arca status <replica>: incarnatio I finis ... segmentum N s imago
 * N s claves N": aetates in secundis (nunc - momentum, numquam infra
 * 0); momentum 0: "nullum" / "nulla" */
chorda
arca_statum_formare (
                 chorda  replica,
    constans ArcaStatus* status,
            MomentumSec  nunc,
                Piscina* piscina);

/* "arca <mandatum> <subiectum>: DEFECTUS <causa>": lineae novae in
 * causa spatia fiunt; verbum quod "/.rhubarb/" continet "(via
 * celata)" fit */
chorda
arca_defectum_formare (
    constans character* mandatum,
                chorda  subiectum,
                chorda  causa,
               Piscina* piscina);

nomen structura {
    constans ArcaProfilum* profilum;
                  Horreum* horreum;
        ChordaAedificator* exitus;    /* lineae relationis */
        ChordaAedificator* monita;    /* monita et vitia */
              MomentumSec  nunc;      /* pro aetatibus status */
} ArcaInstrumentum;

/* init: arca nova. Profilum anulum nominare debet qui NON exsistit,
 * et 'arca' vacuam habere. phrasis_exitus (>= ARCA_PHRASIS_MENSURA):
 * phrasis canonica, SECRETUM. Linea: "arca init <arca>: claves 1". */
s32
arca_instrumentum_condere (
    ArcaInstrumentum* instrumentum,
           character* phrasis_exitus,
             Piscina* piscina);

/* seal: quodque volumen profili sub sera sigillatur (memoria localis
 * "<via>.arca"). Volumen deficiens cetera non impedit. */
s32
arca_instrumentum_sigillare (
    ArcaInstrumentum* instrumentum,
             Piscina* piscina);

/* snapshot: quodque volumen primum sigillatur, deinde imago ponitur
 * (imago ultra finem rivi restitutioni inutilis esset). Linea una. */
s32
arca_instrumentum_imaginem (
    ArcaInstrumentum* instrumentum,
             Piscina* piscina);

/* restore: anulus ex filo profili si exsistit; aliter ex situla cum
 * phrasi (tunc profilum 'arca' dare debet). Phrasis versionem
 * veterem aperiens: monitum. Si profilum anulum nominat qui abest et
 * phrasis versionem SUMMAM aperuit, filum anuli scribitur (servus
 * restitutus iterum sigillare potest). incarnatio vacua = novissima.
 * sine_imagine: ex segmentis solis (cum imago laesa est; recusatio
 * ob imaginem hoc in monitis suadet). */
s32
arca_instrumentum_restituere (
       ArcaInstrumentum* instrumentum,
                 chorda  replica,
     constans character* via_exitus,
                 chorda  incarnatio,
                    b32  sine_imagine,
                 chorda  phrasis,
                Piscina* piscina);

/* verify: replica data = illa sola, sine volumine vivo (acta tunc
 * ARCA_EXITUS_USUS); vacua = volumina profili. acta: praeterea
 * arca_volumen_acta_comparare. Vitium quodque in monita:
 * "vitium <titulus>: <quid>". */
s32
arca_instrumentum_verificare (
    ArcaInstrumentum* instrumentum,
              chorda  replica,
                 i32  specimen,
                 b32  acta,
             Piscina* piscina);

/* status: replica ut in verify. Anulo non eget (credentiale solum
 * legens sufficit). */
s32
arca_instrumentum_statum (
    ArcaInstrumentum* instrumentum,
              chorda  replica,
             Piscina* piscina);

/* rotate: magistra nova; phrasis praesens poscitur. Linea: "arca
 * rotate <arca>: claves N". */
s32
arca_instrumentum_magistram (
    ArcaInstrumentum* instrumentum,
              chorda  phrasis,
             Piscina* piscina);

/* phrase: phrasis nova in phrasis_exitus. Monitum: phrasis vetus
 * versiones veteres adhuc aperit (kit vetus non revocatur). */
s32
arca_instrumentum_phrasim (
    ArcaInstrumentum* instrumentum,
           character* phrasis_exitus,
             Piscina* piscina);

#endif /* ARCA_INSTRUMENTUM_H */
