/* r2_gubernatio.h - R2 GUBERNATIO: vocationes Cloudflare pro situlis
 * et seris (project-specs/aerarium-plan.md T6).
 *
 * PURA: petitiones (HttpPetitio) aedificat et responsa (HttpResponsum)
 * legit; nihil mittit, nihil ex disco legit. Instrumentum (T7) per
 * HttpVecturam exsequitur.
 *
 * VOCATIONES (documenta Cloudflare lecta 2026-12-08 et 2026-12-09;
 * hospes api.cloudflare.com, praefixum /client/v4):
 *
 *   GET  /accounts/<id>/r2/buckets/<titulus>        situlam legere
 *   POST /accounts/<id>/r2/buckets                  situlam creare
 *   GET  /accounts/<id>/r2/buckets/<titulus>/lock   seram legere
 *   PUT  /accounts/<id>/r2/buckets/<titulus>/lock   seram ponere
 *
 * Capita: Authorization: Bearer <signum>; cf-r2-jurisdiction.
 * NULLA petitio DELETE hic aedificatur. Sera ponenda regulam UNAM
 * fert; vocatio Cloudflare indicem regularum TOTUM substituit, ergo
 * vocator eam mittit SOLUM cum index lectus vacuus est.
 *
 * SIGNUM (tessera administrationis) SECRETUM est: in capite
 * Authorization stat et nusquam alibi - numquam in via, corpore aut
 * causa. Petitio in piscina vocatoris iacet (cum signo): piscina
 * brevis sit. Causae responsorum ex statu et ex nuntiis Cloudflare
 * fiunt (JSON solum; corpus non JSON numquam transcribitur). */
#ifndef R2_GUBERNATIO_H
#define R2_GUBERNATIO_H

/* <aedilis corpus="lib/r2_gubernatio.c"/> */

#include "latina.h"
#include "chorda.h"
#include "piscina.h"
#include "xar.h"
#include "http.h"
#include "chorda_aedificator.h"

#define R2_HOSPES             "api.cloudflare.com"
#define R2_SERA_IDENTITAS     "aerarium-sera"
#define R2_RATIONARIUM_MENSURA XXXII
#define R2_TITULUS_MINIMUS    III
#define R2_TITULUS_MAXIMUS    LXIII
#define R2_DIES_MAXIMI        36500
#define R2_SECUNDAE_DIEI      86400
#define R2_SIGNUM_MAXIMUM     4096

nomen enumeratio {
    R2_SERA_NULLA = 0,
    R2_SERA_DIES,
    R2_SERA_PERPETUA,
    R2_SERA_ALIA       /* lecta solum: condicio quam non describimus */
} R2SeraGenus;

nomen structura {
    R2SeraGenus genus;
            i32 dies;   /* R2_SERA_DIES solum */
} R2Sera;

nomen structura {
    chorda titulus;
    chorda iurisdictio;
    chorda locus;        /* vacua = sine monitu loci */
    R2Sera sera;
} R2Situla;

nomen structura {
    chorda  rationarium;
       Xar* situlae;      /* Xar de R2Situla */
} R2Descriptio;

nomen structura {
       b32 adest;
    chorda titulus;
    chorda locus;
    chorda iurisdictio;
    chorda classis;
} R2SitulaStatus;

nomen structura {
    chorda identitas;
    chorda prefixum;
       b32 activa;
    R2Sera sera;
} R2Regula;

/* rationarium: XXXII characteres ex 0-9 a-f */
b32
r2_rationarium_validum (
    chorda rationarium);

/* titulus situlae: III..LXIII ex a-z 0-9 - ; nec primus nec ultimus
 * hyphen */
b32
r2_titulus_validus (
    chorda titulus);

/* signum in caput tuto poni potest: I..R2_SIGNUM_MAXIMUM octeti,
 * quisque 0x21..0x7E */
b32
r2_signum_validum (
    chorda signum);

/* descriptionem legere, STRICTE:
 *
 *   <r2 rationarium="...">
 *     <situla titulus="..." iurisdictio="default|eu|us" [locus="..."]>
 *       <sera dies="N"/>   aut   <sera perpetua="verum"/>
 *     </situla>
 *   </r2>
 *
 * locus: apac eeur enam weur wnam oc, aut abest. dies I..36500.
 * Attributum aut elementum ignotum, titulus iteratus, sera absens aut
 * duplex: FALSUM, causa rem NOMINAT ("descriptio: ..."). */
b32
r2_descriptionem_legere (
          chorda  stml,
    R2Descriptio* descriptio,
          chorda* causa,
         Piscina* p);

/* PETITIONES. NIHIL si rationarium aut titulus invalidus, iurisdictio
 * aut locus ignotus, aut signum vacuum, supra R2_SIGNUM_MAXIMUM aut
 * cum charactere extra 0x21..0x7E (caput iniici non potest). */
HttpPetitio*
r2_petitio_situlam_legere (
               chorda  rationarium,
    constans R2Situla* situla,
               chorda  signum,
              Piscina* p);

/* corpus {"name","locationHint"?,"storageClass":"Standard"} */
HttpPetitio*
r2_petitio_situlam_creare (
               chorda  rationarium,
    constans R2Situla* situla,
               chorda  signum,
              Piscina* p);

HttpPetitio*
r2_petitio_seram_legere (
               chorda  rationarium,
    constans R2Situla* situla,
               chorda  signum,
              Piscina* p);

/* regula una: id R2_SERA_IDENTITAS, activa, praefixum vacuum; Age cum
 * maxAgeSeconds = dies * 86400, aut Indefinite. NIHIL etiam si sera
 * situlae NULLA aut ALIA aut dies extra I..R2_DIES_MAXIMI. */
HttpPetitio*
r2_petitio_seram_ponere (
               chorda  rationarium,
    constans R2Situla* situla,
               chorda  signum,
              Piscina* p);

/* RESPONSA. Involucrum Cloudflare: {"success","errors":[{"code",
 * "message"}],"messages","result"}. FALSUM: causa "r2: status N[:
 * <codex> <nuntius>]..." aut "r2: status N: <quid deest>".
 *
 * situla (GET aut POST): 404 = adest FALSUM, VERUM redditur. 2xx:
 * result.name necessarium; location, jurisdiction, storage_class si
 * absunt vacuae. */
b32
r2_responsum_situlae (
    constans HttpResponsum* responsum,
            R2SitulaStatus* status,
                    chorda* causa,
                   Piscina* p);

/* sera (GET): regulae = Xar de R2Regula. Index VACUUS est solum
 * "rules":[]; clavis rules absens aut non tabulatum RECUSATUR (forma
 * male intellecta ad positionem serae duceret). Age cuius
 * maxAgeSeconds multiplum dierum intra I..R2_DIES_MAXIMI non est,
 * Date, et genus ignotum: R2_SERA_ALIA
 * (lectio non deficit - regula ALIA est, nihil mutabitur). */
b32
r2_responsum_serae (
    constans HttpResponsum*  responsum,
                       Xar** regulae,
                    chorda*  causa,
                   Piscina*  p);

/* VERUM solum si regula EXACTE una, activa, praefixo vacuo, condicione
 * eadem ac petita (DIES cum diebus aequis, aut PERPETUA). */
b32
r2_sera_congruit (
       constans Xar* regulae,
    constans R2Sera* petita);

/* responsum sine fructu (seram ponere): VERUM si status 2xx et
 * success verum; result non inspicitur. */
b32
r2_responsum_successus (
    constans HttpResponsum* responsum,
                    chorda* causa,
                   Piscina* p);

/* ===== cursus totus (T7) ===== */

/* CONDERE aut (solum_inspicere) INSPICERE: per situlam descriptionis,
 * ordine:
 *
 *   situlam legit; si abest, creat (inspicere: "abest", differt);
 *   seram legit; si index regularum VACUUS, seram descriptam ponit
 *   (inspicere: "nulla", differt); post mutationem relegit;
 *   lineam unam scribit:
 *
 *   r2 <titulus>: <creata|iam aderat|abest> locus <l> iurisdictio <i>
 *       sera <dies N|perpetua|nulla|ALIA>          (in linea una)
 *
 * SERA NUMQUAM LAXATUR: si index lectus non vacuus est, NIHIL
 * mittitur - regula quae descriptioni non congruit "ALIA" dicitur,
 * monitum descriptam et inventas ostendit, exitus I. Nulla petitio
 * DELETE umquam mittitur.
 *
 * Defectus (vectura, status, responsum malum): monitum causam nominat,
 * cursus SISTIT (situlae sequentes non tanguntur), exitus I. Locus
 * alius ac monitus solum monetur (locationHint petitio est, non
 * iussum). Signum in nullam lineam nec monitum venit: omnis exitus
 * ante scriptionem purgatur ("[signum]").
 *
 * Reddit 0 (omnia congruunt) aut I. Petitiones cum signo in p iacent:
 * p brevis sit. */
i32
r2_condere (
    constans R2Descriptio* descriptio,
                   chorda  signum,
              HttpVectura  vectura,
                      b32  solum_inspicere,
        ChordaAedificator* lineae,
        ChordaAedificator* monita,
                  Piscina* p);

#endif /* R2_GUBERNATIO_H */
