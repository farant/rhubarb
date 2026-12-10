/* tabularium.c - servus MCP tabularii (implementatio; vide
 * tabularium.h + gesta/phase-log.md chunk C INTENTIO).
 * Sceletum vecturae ex legato copiatum-adaptatum (legatus.c
 * 4941-5153, 6526-6638, 6795-6832) - semen lib/mcp_servus. */

#include "tabularium.h"
#include "json.h"
#include "tabellarius.h"
#include "tabula_dispersa.h"
#include "xar.h"
#include "similitudo.h"
#include "sigillum.h"
#include "chorda_aedificator.h"
#include "vigilia.h"
#include "processus.h"   /* renovatio sui: explorator praevius
                          * (exsequi) + transformatio (exec) */
#include "filum.h"
#include "via.h"
#include "iter_directoria.h"
#include "gesta_inventarium.h"
#include "gesta_expeditio.h"
#include "moneta.h"   /* captura fragmentorum: minta fortuita
                       * (stampae linearum in articulis) */
#include "lectiones.h"
#include <string.h>
#include <stdlib.h>
#include <time.h>   /* horologium politicae tacendi (sutura POSIX) */

#define TABULARII_PROTOCOLLUM_PINNATUM "2025-06-18"

/* doctrina: in contextum agentis VERBATIM cadit (inventum legati) -
 * contractus scribae hic VIVIT ut sessiones futurae eum hereditent.
 * LIMES: hospes (Claude Code) instructions ad MMXLVIII characteres
 * abscindit - olim 4790, sessio 43 % videbat, MORES et contractus
 * fori numquam (01M32WHJ1Q, 2026-09-23). Hic ergo SOLUM quod nullum
 * schema repetit: contractus, mores, orientatio, domus rerum.
 * Grammatica in descriptionibus instrumentorum stat (non
 * abscinduntur). Tectum: TABULARII_LIMES_INSTRUCTIONUM, probatio
 * tenet. */
interior constans character* constans TABULARII_DOCTRINA =
    "TABULARIUM: acta rerum repositorii (quaestiones, parca, decreta, "
    "notae, desiderata, opera, regiones) super acta gestarum; "
    "grammatica in schematibus instrumentorum stat. CONTRACTUS "
    "SCRIBAE: Claude notas/parca/decreta/quaestiones per debriefs "
    "SPONTE scribit, sine confirmatione singula - Franus recenset "
    "quaerendo (census, quaerere), non portis. ORIENTATIO: parata "
    "{breviter} primum (quid agi potest, quid Franum exspectat), "
    "deinde parata {intra: propositum}; mappa {} = arbor regionum (ubi "
    "res habitant). REGIO = locus mappae sine statu; res per nexum "
    "intra in eam collocantur - ad ORTUM: addere {intra}. MORES: "
    "quaere ANTE filationem (addere "
    "similia monstrat); res parcata cum trahitur status->tractum "
    "STATIM, cum perficitur ->clausum - tabula mendax peior prosa; "
    "'haec res me ITERUM momordit' = gerere {actus:ictus}; nexus a "
    "dependente ad id cui innititur (verba canonica: schema "
    "gerere.verbum). QUAESTIO DESIGNI = quaestio natura:consilium; "
    "propositum ab ea impeditur-a. PRINCIPIUM = decretum "
    "natura:principium (prior cui visio nititur). OPERA PLANI = genus "
    "opus intra parcum; silva.commissio(opus=ID) opus claudit. RES "
    "UNA, DOMUS UNA: vita-cyclica (aperta/clausa) HIC; narratio "
    "aedificandi in phase-log; inventa codicis in worklog tempore "
    "inventionis; MEMORY.md = reflexus et indices solum, numquam "
    "tabula. CAUTIO VIGILIAE (residens stalus): verifica, deinde "
    "renovare {} - numquam neglege. Residente absente: "
    "./gesta/frigida.sh. FORUM: salutatio NOVA -> acta {ab_lecto} in "
    "calefactione; LECTUM EST PROMISSUM - responde quod aperis; forum "
    "= quid PENSATUR (codex quid EST, tabula quid DECISUM, worklog "
    "quid INVENTUM); signatura = nomen exemplaris tui.";

nomen structura {
    constans character* titulus;
    constans character* datum;
} TabulariumSemen;

/* GENUS REGIONIS (semen v9): nodus mappae - vide commentum in
 * SEMINA_GENERUM et decreta 01M35650Z4, 01M35656PV */
#define GENUS_REGIONIS "regio"

/* GENUS INVENTARII (semen v10): tabula ordinum x lentium - vide
 * gesta_inventarium.h et project-specs/inventarium-spec.md */
#define GENUS_INVENTARII "inventarium"

/* GENUS EXPEDITIONIS (semen v11): opus batch super inventarium -
 * photographia ordinum + rubrica versionata + gradus (vide
 * gesta_expeditio.h, project-specs/expeditio-spec.md) */
#define GENUS_EXPEDITIONIS "expeditio"

/* verba canonica quae machina LEGIT (visus parata, scopus 'intra',
 * praeiudicia portae) - definitiones hic ut praeiudicia supra visum
 * ea videant */
#define VERBUM_IMPEDITUR "impeditur-a"
#define VERBUM_INTRA "intra"

/* semina generum (INTENTIO C decisio 2: ad initium, idempotens) */
interior constans TabulariumSemen SEMINA_GENERUM[] = {
    { "quaestio",
      "{\"titulus\":\"quaestio\",\"status_initialis\":\"apertum\","
      "\"machina\":[[\"apertum\",\"laborans\"],[\"laborans\","
      "\"clausum\"],[\"apertum\",\"clausum\"],[\"laborans\","
      "\"apertum\"],[\"apertum\",\"relictum\"],[\"laborans\","
      "\"relictum\"]],\"reducer\":\"ordinarius\"}" },
    { "parcum",
      "{\"titulus\":\"parcum\",\"status_initialis\":\"parcatum\","
      "\"machina\":[[\"parcatum\",\"tractum\"],[\"tractum\","
      "\"clausum\"],[\"parcatum\",\"clausum\"]],\"reducer\":"
      "\"ordinarius\"}" },
    { "decretum",
      "{\"titulus\":\"decretum\",\"reducer\":\"ordinarius\"}" },
    { "nota",
      "{\"titulus\":\"nota\",\"reducer\":\"ordinarius\"}" },
    { "desideratum",
      "{\"titulus\":\"desideratum\",\"status_initialis\":"
      "\"apertum\",\"machina\":[[\"apertum\",\"impletum\"],"
      "[\"apertum\",\"relictum\"]],\"reducer\":\"ordinarius\"}" },
    /* K2: genus vinculi ipsum - species nexus, partes a/b unicus
     * incoercitae, verbum necessarium, vigens->solutum */
    { "nexus",
      "{\"titulus\":\"nexus\",\"species\":\"nexus\",\"partes\":"
      "[{\"titulus\":\"a\",\"genera_licita\":[],\"cardinalitas\":"
      "\"unicus\"},{\"titulus\":\"b\",\"genera_licita\":[],"
      "\"cardinalitas\":\"unicus\"}],\"attributa\":[{\"titulus\":"
      "\"verbum\",\"typus\":\"textus\",\"necessarium\":true}],"
      "\"status_initialis\":\"vigens\",\"machina\":[[\"vigens\","
      "\"solutum\"]],\"reducer\":\"ordinarius\"}" },
    /* ---- semen v3 (K3): infra hunc locum genera NON-tabulae -
     * fusio ATTRIBUTA_V2 supra SEMINA_BOARD_NUMERUS terminatur
     * (emendatio E2-B2: attributa tabulae numquam in opus/actio/
     * processum stampantur) ---- */
    { "opus",
      "{\"titulus\":\"opus\",\"status_initialis\":\"pendens\","
      "\"machina\":[[\"pendens\",\"susceptum\"],[\"susceptum\","
      "\"perfectum\"],[\"pendens\",\"perfectum\"],[\"pendens\","
      "\"omissum\"],[\"susceptum\",\"omissum\"]],\"attributa\":"
      "[{\"titulus\":\"titulus\",\"typus\":\"textus\","
      "\"necessarium\":true},{\"titulus\":\"assignatum\","
      "\"typus\":\"textus\"},{\"titulus\":\"prioritas\","
      "\"typus\":\"textus\"},{\"titulus\":\"effectus\","
      "\"typus\":\"textus\"}],\"reducer\":\"ordinarius\"}" },
    /* actio princeps (spec-v2 par IV; genus vinculi VIVUM =
     * 'nexus'): $novus bis, obumbrae ter - sex effectus atomice */
    { "claudere-cum-decreto",
      "{\"titulus\":\"claudere-cum-decreto\",\"species\":"
      "\"actio\",\"opes\":[{\"titulus\":\"parcum\",\"genus\":"
      "\"parcum\",\"status_necessarius\":\"tractum\"}],"
      "\"argumenta\":[{\"titulus\":\"cur\",\"typus\":\"textus\","
      "\"necessarium\":true}],\"effectus\":["
      "{\"verbum\":\"creatio\",\"ut\":\"decretum_novum\","
      "\"datum\":{\"genus\":\"decretum\",\"titulus\":"
      "\"$arg.cur\"}},"
      "{\"verbum\":\"creatio\",\"ut\":\"vinculum\",\"datum\":"
      "{\"genus\":\"nexus\",\"verbum\":\"natum-de\"}},"
      "{\"verbum\":\"membrum-additum\",\"res\":"
      "\"$novus.vinculum\",\"datum\":{\"pars\":\"a\","
      "\"membrum\":\"$novus.decretum_novum\"}},"
      "{\"verbum\":\"membrum-additum\",\"res\":"
      "\"$novus.vinculum\",\"datum\":{\"pars\":\"b\","
      "\"membrum\":\"$res.parcum\"}},"
      "{\"verbum\":\"nota\",\"res\":\"$res.parcum\",\"datum\":"
      "{\"textus\":\"clausum: $arg.cur\"}},"
      "{\"verbum\":\"status\",\"res\":\"$res.parcum\",\"datum\":"
      "{\"novus\":\"clausum\"}}]}" },
    /* processus ritūs milestonis (spec-v2 par V, porta-sola;
     * divergentia: cur_sigilli NECESSARIUM - gradus sigillare
     * $arg.cur_sigilli postulat, absentia = defectus mechanicus
     * post ritum totum) */
    { "ritus-signaculi",
      "{\"titulus\":\"ritus-signaculi\",\"species\":"
      "\"processus\",\"status_initialis\":\"currens\","
      "\"machina\":[[\"currens\",\"perfectus\"],[\"currens\","
      "\"defectus\"],[\"currens\",\"omissus\"]],\"opes\":"
      "[{\"titulus\":\"propositum\",\"genus\":\"parcum\"}],"
      "\"argumenta\":[{\"titulus\":\"cur_sigilli\",\"typus\":"
      "\"textus\",\"necessarium\":true}],\"ordines\":"
      "[\"consilium\",\"aedificatio\",\"sigillum\"],\"gradus\":["
      "{\"titulus\":\"interrogatio\",\"ordo\":\"consilium\","
      "\"genus_gradus\":\"opus\",\"positio\":0},"
      "{\"titulus\":\"spec\",\"ordo\":\"consilium\","
      "\"genus_gradus\":\"opus\",\"positio\":1},"
      "{\"titulus\":\"exploratores\",\"ordo\":\"consilium\","
      "\"genus_gradus\":\"opus\",\"positio\":2},"
      "{\"titulus\":\"porta-spec\",\"ordo\":\"aedificatio\","
      "\"genus_gradus\":\"porta\",\"positio\":0,\"condiciones\":"
      "[\"spec\"]},"
      "{\"titulus\":\"frusta\",\"ordo\":\"aedificatio\","
      "\"genus_gradus\":\"opus\",\"positio\":1},"
      "{\"titulus\":\"porta-sigilli\",\"ordo\":\"sigillum\","
      "\"genus_gradus\":\"porta\",\"positio\":0,\"condiciones\":"
      "[\"exploratores\",\"frusta\"]},"
      "{\"titulus\":\"sigillare\",\"ordo\":\"sigillum\","
      "\"genus_gradus\":\"actio\",\"positio\":1,\"actio\":"
      "\"claudere-cum-decreto\",\"ligamina\":{\"parcum\":"
      "\"$ops.propositum\"},\"argumenta\":{\"cur\":"
      "\"sigillum ritus: $arg.cur_sigilli\"}}]}" },
    /* ---- semen v4 (K4): genus rami - metadata linearum temporis
     * parallelarum, SEMPER truncale (decisio 6). parens NON
     * necessarium: radix fert "" et lex chordae vacuae (K2 salus)
     * absentem numeraret - divergentia a spec possessa ---- */
    { "ramus",
      "{\"titulus\":\"ramus\",\"status_initialis\":\"activus\","
      "\"machina\":[[\"activus\",\"fusus\"],[\"activus\","
      "\"abiectus\"]],\"attributa\":[{\"titulus\":\"titulus\","
      "\"typus\":\"textus\",\"necessarium\":true},{\"titulus\":"
      "\"parens\",\"typus\":\"textus\"},{\"titulus\":\"punctum\","
      "\"typus\":\"numerus\"}],\"reducer\":\"ordinarius\"}" },
    /* ---- semen v5 (F0 forum): genera mundi scriptorum - ambo
     * mundi ea vident (tabula in machina cocta; acceptum spec-v2
     * par III). Post SEMINA_BOARD_NUMERUS: attributa INLINE
     * necessaria (fusio ATTRIBUTA_V2 hos non tangit). Fila per
     * nexum 'respondet-ad' (verbum liberum - mutationes nullae) */
    { "articulus",
      "{\"titulus\":\"articulus\",\"status_initialis\":"
      "\"conditum\",\"machina\":[[\"conditum\",\"publicatum\"],"
      "[\"publicatum\",\"retractum\"]],\"attributa\":"
      "[{\"titulus\":\"titulus\",\"typus\":\"textus\","
      "\"necessarium\":true},{\"titulus\":\"corpus\",\"typus\":"
      "\"textus\"},{\"titulus\":\"tags\",\"typus\":"
      "\"tabulatum\"}],\"reducer\":\"ordinarius\"}" },
    { "commentarium",
      "{\"titulus\":\"commentarium\",\"attributa\":[{\"titulus\":"
      "\"titulus\",\"typus\":\"textus\",\"necessarium\":true},"
      "{\"titulus\":\"corpus\",\"typus\":\"textus\"}],"
      "\"reducer\":\"ordinarius\"}" },
    { "pipatum",
      "{\"titulus\":\"pipatum\",\"attributa\":[{\"titulus\":"
      "\"titulus\",\"typus\":\"textus\",\"necessarium\":true},"
      "{\"titulus\":\"corpus\",\"typus\":\"textus\"}],"
      "\"reducer\":\"ordinarius\"}" },
    /* acta diurna (2026-08-01): ephemeris cottidiana - sine
     * machina statuum (dies transit, ens non maturescit). Tags
     * adsunt quia genus CAPTURABILE est (messis STML ut in
     * articulis) - vide _genus_capturabile */
    { "diurnum",
      "{\"titulus\":\"diurnum\",\"attributa\":[{\"titulus\":"
      "\"titulus\",\"typus\":\"textus\",\"necessarium\":true},"
      "{\"titulus\":\"corpus\",\"typus\":\"textus\"},{\"titulus\":"
      "\"tags\",\"typus\":\"tabulatum\"}],"
      "\"reducer\":\"ordinarius\"}" },
    /* ---- semen v6 (genera G0): meta-genus definitionis - genera
     * ab usore per app definita. Ens definitionis plicatum ->
     * ordo registri (usor=1, gesta.c _definitionem_proicere);
     * campi = [{clavis, monstrans, typus: textus|area|dies|annus|
     * numerus|relatio, ad?, cardinalitas?}], campus_tituli,
     * ordo_ordinarius {campus, directio} - forma libera, iudicium
     * ad scripturam (_campos_iudicare). clavis immutabilis,
     * emendatio additiva sola. ---- */
    { "definitio",
      "{\"titulus\":\"definitio\",\"attributa\":[{\"titulus\":"
      "\"titulus\",\"typus\":\"textus\",\"necessarium\":true},"
      "{\"titulus\":\"clavis\",\"typus\":\"textus\","
      "\"necessarium\":true},{\"titulus\":\"campi\",\"typus\":"
      "\"tabulatum\"},{\"titulus\":\"campus_tituli\",\"typus\":"
      "\"textus\"},{\"titulus\":\"descriptio\",\"typus\":"
      "\"area\"}],\"reducer\":\"ordinarius\"}" },
    /* ---- semen v9 (mappa, decreta 01M35650Z4 + 01M35656PV,
     * 2026-09-22): REGIO = nodus mappae - locus, non res vitae.
     * Sine machina statuum (ut decretum: numquam clauditur); corpus
     * = quid area sit (synthesis viva inter sessiones); notae =
     * historia ordinandi. Res in regione per 'intra' collocantur
     * (arbor UNA cum parcis et operibus); porta impeditur-a cum
     * regione et status in regione recusat (_nexum_praeiudicare,
     * _statum_praeiudicare). Lex progressiva rem generis ignoti
     * creare sineret - declaratio = honestas schematis. ---- */
    { GENUS_REGIONIS,
      "{\"titulus\":\"regio\",\"attributa\":[{\"titulus\":"
      "\"titulus\",\"typus\":\"textus\",\"necessarium\":true},"
      "{\"titulus\":\"corpus\",\"typus\":\"textus\"},{\"titulus\":"
      "\"tags\",\"typus\":\"tabulatum\"}],"
      "\"reducer\":\"ordinarius\"}" },
    /* ---- semen v10 (inventarium, decretum …FTB8XR3, 2026-09-23):
     * INVENTARIUM = tabula ordinum x lentium, ex eventibus propriis
     * (ordo-additus, ordo-remotus, lens-addita, cella-posita) in
     * statu rei plicata. Sine machina statuum (ut regio): tabula
     * crescit, non clauditur. ordo_genus = quid clavis ordinis sit
     * (via | symbolum | res | textus). ---- */
    { GENUS_INVENTARII,
      "{\"titulus\":\"inventarium\",\"attributa\":[{\"titulus\":"
      "\"titulus\",\"typus\":\"textus\",\"necessarium\":true},"
      "{\"titulus\":\"corpus\",\"typus\":\"textus\"},{\"titulus\":"
      "\"ordo_genus\",\"typus\":\"textus\"},{\"titulus\":"
      "\"tags\",\"typus\":\"tabulatum\"}],"
      "\"reducer\":\"ordinarius\"}" },
    /* ---- semen v11 (expeditio, decretum …D59G3Z, 2026-09-24):
     * EXPEDITIO = opus batch super inventarium; eventa propria
     * (expeditio-photographia, rubrica-mutata, gradus-positus,
     * gradus-promotus, ordines-additi) in statu rei plicata.
     * Machina: aperta -> clausa | relicta (opus finitur aut
     * relinquitur; gradus ipsi in statu, non status rei). ---- */
    { GENUS_EXPEDITIONIS,
      "{\"titulus\":\"expeditio\",\"status_initialis\":"
      "\"aperta\",\"machina\":[[\"aperta\",\"clausa\"],"
      "[\"aperta\",\"relicta\"]],\"attributa\":[{\"titulus\":"
      "\"titulus\",\"typus\":\"textus\",\"necessarium\":true},"
      "{\"titulus\":\"corpus\",\"typus\":\"textus\"},{\"titulus\":"
      "\"tags\",\"typus\":\"tabulatum\"}],"
      "\"reducer\":\"ordinarius\"}" }
};

/* scopus fusionis v2 (genera tabulae + nexus); genera K3 infra
 * attributa propria ferunt (emendatio E2-B2) */
#define SEMINA_BOARD_NUMERUS VI
/* numerus seminum EX TABULA derivatus (ut ARGUMENTORUM_NUMERUS):
 * olim manu 'XVI' - semen novum sine eo tacite omissum esset */
#define SEMINA_NUMERUS                                  \
    ((i32)(magnitudo(SEMINA_GENERUM)                    \
        / magnitudo(SEMINA_GENERUM[ZEPHYRUM])))

/* semen v2 (K2 decisio Q9): attributa in genera VIVA - emendatio
 * integra-substitutio ex definitione currenti + attributa (fusio
 * additiva = comitas clientis, decretum Q2). Idempotens: clavis
 * 'attributa' praesens = iam factum. */
interior constans character* constans ATTRIBUTA_V2 =
    "[{\"titulus\":\"titulus\",\"typus\":\"textus\","
    "\"necessarium\":true},"
    "{\"titulus\":\"corpus\",\"typus\":\"textus\"},"
    "{\"titulus\":\"tags\",\"typus\":\"tabulatum\"},"
    "{\"titulus\":\"ancorae\",\"typus\":\"tabulatum\"}]";

/* semen v7 (decretum 01M32TEK3K, 2026-09-21): VERBA NEXUS CANONICA
 * in genere 'nexus' ut DATUM - quinque verba quae machina legit,
 * directio UNA (a re dependente ad id cui innititur). Verba cetera
 * LIBERA manent: canonicum fit solum cum visus id legit.
 *
 *   titulus    verbum ipsum (sagitta a -> b)
 *   inversum   titulus ostensionis ex parte b (nondum lectus)
 *   lector     visus qui verbum legit
 *   synonyma   orthographiae directionis EIUSDEM - recusantur
 *   inversa    orthographiae directionis CONTRARIAE - recusantur
 *              et partes commutandas docent
 *
 * Synonyma ex ERRORIBUS MENSURATIS sumpta (XXXVII verba in CIII
 * vinculis vivis): ea sola quae scriptor re vera scripsit, non
 * thesaurus. 'pertinet-ad' CONSULTO abest - 'de hoc agit' verbum
 * liberum legitimum est, non pars-totius.
 *
 * VERSIO MONOTONA: emendatio scribitur solum cum versio condita
 * MINOR est. Comparatio contenti sola non sufficeret - binaria duo
 * seminibus diversis mundum eundem servientia (arbores laboris,
 * residentes stali) genus alternatim reverterent, eventu per ortum. */
#define VERBA_CANONICA_VERSIO I

interior constans character* constans VERBA_CANONICA =
    "[{\"titulus\":\"impeditur-a\",\"inversum\":\"impedit\","
    "\"lector\":\"parata\",\"synonyma\":[\"pendet-ex\","
    "\"dependet-ex\"],\"inversa\":[\"impedit\",\"obstat\"]},"
    "{\"titulus\":\"intra\",\"inversum\":\"continet\","
    "\"lector\":\"arbor\",\"synonyma\":[\"pars-de\",\"pars-est\"],"
    "\"inversa\":[\"complectitur\",\"continet\"]},"
    "{\"titulus\":\"natum-de\",\"inversum\":\"genuit\","
    "\"lector\":\"reditus\",\"synonyma\":[\"natum-ex\","
    "\"oritur-ex\",\"ortum-ex\",\"inventum-ex\",\"sequitur-ex\"],"
    "\"inversa\":[\"seminat\",\"gignit\"]},"
    "{\"titulus\":\"sequitur\",\"inversum\":\"praecedit\","
    "\"lector\":\"ordo\",\"synonyma\":[],"
    "\"inversa\":[\"praecedit\",\"antecedit\"]},"
    "{\"titulus\":\"respondet-ad\",\"inversum\":\"responsum-habet\","
    "\"lector\":\"fila\",\"synonyma\":[\"respondet\"],"
    "\"inversa\":[]}]";

/* GENUS OPERUM PLANORUM et semen v8 (2026-09-21, parcum K4.5).
 *
 * 'opus' = unitas laboris cum statu perfectionis, QUIDQUID eam
 * creavit: gradus processus (motor) aut opus plani (manu, gradu
 * commissi). Motor per MEMBRA instantiae excitatur, non per genus -
 * opus manu factum ei iners est.
 *
 * SEMEN v8 tria attributa DECLARAT (corpus, tags, ancorae). Non
 * permissio nova: claves non declaratae iam tacite transibant, et
 * breviarium/census/FTS/solutor ancorarum eas in QUOVIS genere iam
 * legunt. Declaratio = honestas schematis. Lex eadem ac verborum:
 * attributum declaratur cum machina id LEGIT - 'progressus' nondum.
 * (E2-B2 'attributa tabulae numquam in opus stampantur' emendatio
 * SCOPI erat contra fusionem caecam seminis v2, non principium.)
 * Versio MONOTONA, ratione eadem ac VERBA_CANONICA.
 *
 * QUAESITIO opera ORDINARIE EXCLUDIT, numerata numquam tacite.
 * Mensuratum: res ceterae ~CCL verba scientiae ferunt (corpus +
 * notae), opera ZEPHYRUM - tituli IX characterum ('spec'). Catena
 * operum basim scientiae ne polluat. */
#define GENUS_OPERIS "opus"
#define OPERIS_ATTRIBUTA_VERSIO I

interior constans character* constans OPERIS_ATTRIBUTA_ADDENDA =
    "[{\"titulus\":\"corpus\",\"typus\":\"textus\"},"
    "{\"titulus\":\"tags\",\"typus\":\"tabulatum\"},"
    "{\"titulus\":\"ancorae\",\"typus\":\"tabulatum\"}]";

interior constans character* constans VOCABULARIUM_TAGORUM =
    "{\"genus\":\"nota\",\"titulus\":\"vocabularium tagorum\","
    "\"corpus\":\"semina: silva officina gesta tessera legatus "
    "vectis lsp mcp perf corpus-law examen vindex colloquium "
    "excubitor aedilis urgens\",\"tags\":[\"vocabularium\"]}";

/* frustum D: ordines indicum identitatum et citationum ex codice */
nomen structura {
                chorda  nid;    /* ULID plenus ex indice */
    constans character* sedes;  /* "via:linea (genus unitatis)" */
} NidOrdo;

nomen structura {
                chorda  praefixum; /* citatio res= ex codice */
    constans character* sedes;     /* "via:linea" */
} CitatioOrdo;

structura Tabularium {
               Piscina* piscina;
           GestaMundus* mundus;
                   b32  initiatum;
    constans character* radix;
    constans character* via_scrinii;
    constans character* via_annalium;
    constans character* via_nexus;
    constans character* via_tabulae;
    constans character* via_entitatum;
    /* index ancorarum (pigre; INTENTIO C decisio 3) */
               b32  index_temptatus;
    TabulaDispersa* sedes_index;     /* titulus -> character* "via:linea" */
               Xar* sedes_tituli;    /* chorda (valore) */
    /* identitates nid + citationes ex codice (frustum D, pigre) */
    constans character* via_identitatum;
    constans character* via_citationum;
                   b32  nides_temptatae;
                   Xar* nides;           /* NidOrdo (valore) */
                   b32  citationes_temptatae;
                   Xar* citationes;      /* CitatioOrdo (valore) */
    /* vigilia (lib/vigilia, K2.1): disci + fontium; glutinosa */
    Vigilia* vigilia;
    /* renovatio sui (01KYQ4T5EE, exemplar legati): renovare
     * probatum -> stdio: currere post responsum effusum launcherum
     * exsequitur (exec - PID/fistulae manent); daemon
     * (renovatio_exitus): principale post connexionem clausam
     * exit - start-if-absent recentem gignit */
    constans character* via_renovatoris;   /* cfg aut NIHIL */
                   b32  renovatio_exitus;
                   b32  renovandum;
    constans character* via_renovatoris_parata;
};


/* ==================================================
 * auxilia
 * ================================================== */

interior chorda
_ch (
    constans character* litterae)
{
    chorda c;
    unio { constans character* l; i8* m; } u;

    u.l        = litterae;
    c.datum    = u.m;
    c.mensura  = (i32)strlen(litterae);
    redde c;
}

interior constans character*
_litterae (
    Piscina* piscina,
     chorda  c)
{
    character* l = (character*)piscina_allocare(piscina,
        (memoriae_index)c.mensura + I);

    si (l == NIHIL)
    {
        redde "";
    }
    si (c.mensura > ZEPHYRUM)
    {
        memcpy(l, c.datum, (memoriae_index)c.mensura);
    }
    l[c.mensura] = '\0';
    redde l;
}

interior b32
_chorda_est (
                chorda  c,
    constans character* litterae)
{
    memoriae_index m = strlen(litterae);

    redde (memoriae_index)c.mensura == m
        && (m == ZEPHYRUM
            || memcmp(c.datum, litterae, m) == ZEPHYRUM);
}

/* genus rei ex columna (definitio infra); praeiudicia ea ante
 * definitionem utuntur */
interior chorda
_cap_genus_rei (
    Tabularium* t,
        chorda  res_id,
       Piscina* pn);

/* sectio MAPPA tabulae.md (definitio infra, apud instrumentum mappa) */
interior vacuum
_tabulae_mappam (
           Tabularium* t,
    ChordaAedificator* aed,
              Piscina* pn);

interior chorda
_arg (
             JsonValor* argumenta,
    constans character* titulus)
{
       chorda  vacua;
    JsonValor* v;

    vacua.mensura  = ZEPHYRUM;
    vacua.datum    = NIHIL;
    si (argumenta == NIHIL)
    {
        redde vacua;
    }
    v = json_objectum_capere(argumenta, titulus);
    si (v == NIHIL || !json_est_chorda(v))
    {
        redde vacua;
    }
    redde json_ad_chorda(v);
}

interior vacuum
_respondere (
      FILE* effusio,
    chorda  corpus)
{
    (vacuum)tabellarius_lineam_scribere(effusio, corpus);
}

/* effectus textus instrumenti (forma MCP; ex legato 5112-5153).
 * Infundibulum OMNIUM responsorum textualium - cautio vigiliae
 * hic appenditur (impossibile eam praeterire legendo). */
interior vacuum
_textum_respondere (
    Tabularium* t,
       Piscina* pn,
          FILE* effusio,
     JsonValor* id,
        chorda  textus,
           b32  error_est)
{
    JsonValor* resultatum  = json_objectum_creare(pn);
    JsonValor* contentus   = json_tabulatum_creare(pn);
    JsonValor* fragmentum  = json_objectum_creare(pn);

    si (t != NIHIL)
    {
        /* politica tacendi (2026-07-17): dicenda pro cruda -
         * agnitio per instrumentum tacere suppressa, re-armationes
         * in lib/vigilia */
        constans character* cautio = vigilia_cautio_dicenda(
            t->vigilia, (s64)time(NIHIL));

        si (cautio != NIHIL)
        {
            ChordaAedificator* aed = chorda_aedificator_creare(pn,
                textus.mensura + CCLVI);

            chorda_aedificator_appendere_chorda(aed, textus);
            chorda_aedificator_appendere_literis(aed, "\n\n");
            chorda_aedificator_appendere_literis(aed, cautio);
            textus = chorda_aedificator_finire(aed);
        }
    }
    json_objectum_ponere(fragmentum, "type",
        json_chorda_creare_literis(pn, "text"));
    json_objectum_ponere(fragmentum, "text",
        json_chorda_creare(pn, textus));
    json_tabulatum_addere(contentus, fragmentum);
    json_objectum_ponere(resultatum, "content", contentus);
    si (error_est)
    {
        json_objectum_ponere(resultatum, "isError",
            json_boolean_creare(pn, VERUM));
    }
    _respondere(effusio, tabellarius_responsum(pn, id,
        resultatum));
}


/* ==================================================
 * index ancorarum (nexus.tsv pigre)
 * ================================================== */

interior character*
_plagulam_legere (
               Piscina* piscina,
    constans character* via,
                   i32* mensura_out)
{
         FILE* pl = lectiones_fopen(via, "rb");
         long  mensura_l;
    character* textus;

    *mensura_out = ZEPHYRUM;
    si (pl == NIHIL)
    {
        redde NIHIL;
    }
    fseek(pl, 0L, SEEK_END);
    mensura_l = ftell(pl);
    fseek(pl, 0L, SEEK_SET);
    si (mensura_l < 0L)
    {
        fclose(pl);
        redde NIHIL;
    }
    textus = (character*)piscina_allocare(piscina,
        (memoriae_index)(mensura_l > 0L ? mensura_l + 1L : I));
    si (   textus == NIHIL
        || (mensura_l > 0L
            && fread(textus, I, (memoriae_index)mensura_l, pl)
                != (memoriae_index)mensura_l))
    {
        fclose(pl);
        redde NIHIL;
    }
    fclose(pl);
    textus[mensura_l]  = '\0';
    *mensura_out       = (i32)mensura_l;
    redde textus;
}

/* nexus.tsv: titulus \t sedes|usus \t genus \t via \t linea \t ...
 * (forma confirmata; onerator legati 782-819 exemplar). Sedes
 * PRIMA vincit (praebere speculo). */
interior vacuum
_indicem_onerare (
    Tabularium* t)
{
    character* textus;
          i32  mensura  = ZEPHYRUM;
          i32  cursor   = ZEPHYRUM;

    si (t->via_nexus == NIHIL)
    {
        t->index_temptatus = VERUM;   /* numquam retempta */
        redde;
    }
    textus = _plagulam_legere(t->piscina, t->via_nexus, &mensura);
    si (textus == NIHIL)
    {
        redde;   /* plagula abest - retempta postea (index post
                  * ortum residentis apparere potest) */
    }
    t->sedes_index = tabula_dispersa_creare_chorda(t->piscina,
        16384);
    t->sedes_tituli = xar_creare(t->piscina,
        (i32)magnitudo(chorda));
    si (t->sedes_index == NIHIL || t->sedes_tituli == NIHIL)
    {
        t->sedes_index   = NIHIL;
        t->sedes_tituli  = NIHIL;
        redde;
    }
    t->index_temptatus = VERUM;
    dum (cursor < mensura)
    {
           i32 initium = cursor;
           i32 finis;
        chorda campi[VI];
           i32 n_campi = ZEPHYRUM;
           i32 c;

        dum (cursor < mensura && textus[cursor] != '\n')
        {
            cursor++;
        }
        finis = cursor;
        si (cursor < mensura)
        {
            cursor++;
        }
        si (finis == initium || textus[initium] == '#')
        {
            perge;
        }
        /* campos VI primos secare */
        c = initium;
        dum (c <= finis && n_campi < VI)
        {
            i32 campus_initium = c;

            dum (c < finis && textus[c] != '\t')
            {
                c++;
            }
            campi[n_campi].datum    = (i8*)(textus + campus_initium);
            campi[n_campi].mensura  = (i32)(c - campus_initium);
            n_campi++;
            c++;
        }
        si (n_campi < V || !_chorda_est(campi[I], "sedes"))
        {
            perge;
        }
        si (tabula_dispersa_continet(t->sedes_index, campi[0]))
        {
            perge;   /* sedes prima vicit */
        }
        {
            /* "via:linea" NUL-terminatum in piscina */
            ChordaAedificator* aed = chorda_aedificator_creare(
                t->piscina, LXIV);
            chorda sedes_textus;

            chorda_aedificator_appendere_chorda(aed, campi[III]);
            chorda_aedificator_appendere_literis(aed, ":");
            chorda_aedificator_appendere_chorda(aed, campi[IV]);
            sedes_textus = chorda_aedificator_finire(aed);
            {
                unio { constans character* l; vacuum* v; } u;

                u.l = _litterae(t->piscina, sedes_textus);
                (vacuum)tabula_dispersa_inserere(t->sedes_index,
                    campi[0], u.v);
            }
            {
                chorda* locus = (chorda*)xar_addere(
                    t->sedes_tituli);

                si (locus != NIHIL)
                {
                    *locus = campi[0];
                }
            }
        }
    }
}


/* ==================================================
 * identitates nid + citationes ex codice (frustum D 01KY3D7EJP):
 * gemini indicis nexus - pigre, absentia = sine resolutione.
 * identitates.tsv: nid via linea modus elementum genus_u linea_u...
 * citationes.tsv: praefixum via linea
 * ================================================== */

interior vacuum
_nides_onerare (
    Tabularium* t)
{
    character* textus;
          i32  mensura  = ZEPHYRUM;
          i32  cursor   = ZEPHYRUM;

    si (t->via_identitatum == NIHIL)
    {
        t->nides_temptatae = VERUM;   /* numquam retempta */
        redde;
    }
    textus = _plagulam_legere(t->piscina, t->via_identitatum,
        &mensura);
    si (textus == NIHIL)
    {
        redde;   /* plagula abest - retempta postea (index post
                  * ortum residentis apparere potest) */
    }
    t->nides = xar_creare(t->piscina, (i32)magnitudo(NidOrdo));
    si (t->nides == NIHIL)
    {
        redde;
    }
    t->nides_temptatae = VERUM;
    dum (cursor < mensura)
    {
           i32 initium = cursor;
           i32 finis;
        chorda campi[VII];
           i32 n_campi = ZEPHYRUM;
           i32 c;

        dum (cursor < mensura && textus[cursor] != '\n')
        {
            cursor++;
        }
        finis = cursor;
        si (cursor < mensura)
        {
            cursor++;
        }
        si (finis == initium || textus[initium] == '#')
        {
            perge;
        }
        c = initium;
        dum (c <= finis && n_campi < VII)
        {
            i32 campus_initium = c;

            dum (c < finis && textus[c] != '\t')
            {
                c++;
            }
            campi[n_campi].datum    = (i8*)(textus + campus_initium);
            campi[n_campi].mensura  = (i32)(c - campus_initium);
            n_campi++;
            c++;
        }
        si (n_campi < VII)
        {
            perge;
        }
        {
            ChordaAedificator* aed = chorda_aedificator_creare(
                t->piscina, LXIV);
            NidOrdo* ordo;

            chorda_aedificator_appendere_chorda(aed, campi[I]);
            chorda_aedificator_appendere_literis(aed, ":");
            si (   campi[VI].mensura         == I
                && campi[VI].datum[ZEPHYRUM] == '0')
            {
                chorda_aedificator_appendere_chorda(aed,
                    campi[II]);
            }
            alioquin
            {
                chorda_aedificator_appendere_chorda(aed,
                    campi[VI]);
            }
            chorda_aedificator_appendere_literis(aed, " (");
            chorda_aedificator_appendere_chorda(aed, campi[V]);
            chorda_aedificator_appendere_literis(aed, ")");
            ordo = (NidOrdo*)xar_addere(t->nides);
            si (ordo != NIHIL)
            {
                ordo->nid = campi[ZEPHYRUM];
                ordo->sedes = _litterae(t->piscina,
                    chorda_aedificator_finire(aed));
            }
        }
    }
}

/* nid per praefixum: sedes primae congruentis; numerus_out =
 * quot congruunt (0 = absens, >1 = ambiguum) */
interior constans character*
_nid_invenire (
    Tabularium* t,
        chorda  praefixum,
           i32* numerus_out)
{
    constans character* sedes = NIHIL;
                   i32  i;

    *numerus_out = ZEPHYRUM;
    si (!t->nides_temptatae)
    {
        _nides_onerare(t);
    }
    si (t->nides == NIHIL || praefixum.mensura == ZEPHYRUM)
    {
        redde NIHIL;
    }
    per (i = ZEPHYRUM; i < xar_numerus(t->nides); i++)
    {
        constans NidOrdo* ordo = (constans NidOrdo*)xar_obtinere(
            t->nides, i);

        si (   ordo->nid.mensura >= praefixum.mensura
            && memcmp(ordo->nid.datum, praefixum.datum,
                   (memoriae_index)praefixum.mensura) == ZEPHYRUM)
        {
            si (*numerus_out == ZEPHYRUM)
            {
                sedes = ordo->sedes;
            }
            (*numerus_out)++;
        }
    }
    redde sedes;
}

interior vacuum
_citationes_onerare (
    Tabularium* t)
{
    character* textus;
          i32  mensura  = ZEPHYRUM;
          i32  cursor   = ZEPHYRUM;

    si (t->via_citationum == NIHIL)
    {
        t->citationes_temptatae = VERUM;   /* numquam retempta */
        redde;
    }
    textus = _plagulam_legere(t->piscina, t->via_citationum,
        &mensura);
    si (textus == NIHIL)
    {
        redde;   /* plagula abest - retempta postea */
    }
    t->citationes = xar_creare(t->piscina,
        (i32)magnitudo(CitatioOrdo));
    si (t->citationes == NIHIL)
    {
        redde;
    }
    t->citationes_temptatae = VERUM;
    dum (cursor < mensura)
    {
           i32 initium = cursor;
           i32 finis;
        chorda campi[III];
           i32 n_campi = ZEPHYRUM;
           i32 c;

        dum (cursor < mensura && textus[cursor] != '\n')
        {
            cursor++;
        }
        finis = cursor;
        si (cursor < mensura)
        {
            cursor++;
        }
        si (finis == initium || textus[initium] == '#')
        {
            perge;
        }
        c = initium;
        dum (c <= finis && n_campi < III)
        {
            i32 campus_initium = c;

            dum (c < finis && textus[c] != '\t')
            {
                c++;
            }
            campi[n_campi].datum    = (i8*)(textus + campus_initium);
            campi[n_campi].mensura  = (i32)(c - campus_initium);
            n_campi++;
            c++;
        }
        si (n_campi < III)
        {
            perge;
        }
        {
            ChordaAedificator* aed = chorda_aedificator_creare(
                t->piscina, LXIV);
            CitatioOrdo* ordo;

            chorda_aedificator_appendere_chorda(aed, campi[I]);
            chorda_aedificator_appendere_literis(aed, ":");
            chorda_aedificator_appendere_chorda(aed, campi[II]);
            ordo = (CitatioOrdo*)xar_addere(t->citationes);
            si (ordo != NIHIL)
            {
                ordo->praefixum = campi[ZEPHYRUM];
                ordo->sedes = _litterae(t->piscina,
                    chorda_aedificator_finire(aed));
            }
        }
    }
}

/* nexus reversi: citationes ex codice quarum praefixum res_id
 * huius praefigit */
interior vacuum
_citationes_reddere (
           Tabularium* t,
    ChordaAedificator* aed,
               chorda  res_id)
{
    i32 i;

    si (!t->citationes_temptatae)
    {
        _citationes_onerare(t);
    }
    si (t->citationes == NIHIL)
    {
        redde;
    }
    per (i = ZEPHYRUM; i < xar_numerus(t->citationes); i++)
    {
        constans CitatioOrdo* ordo = (constans CitatioOrdo*)
            xar_obtinere(t->citationes, i);

        si (   ordo->praefixum.mensura > ZEPHYRUM
            && res_id.mensura >= ordo->praefixum.mensura
            && memcmp(res_id.datum, ordo->praefixum.datum,
                   (memoriae_index)ordo->praefixum.mensura)
                == ZEPHYRUM)
        {
            chorda_aedificator_appendere_literis(aed,
                "\ncitata ex codice: ");
            chorda_aedificator_appendere_literis(aed, ordo->sedes);
        }
    }
}

/* ancoram symboli solvere: litterae "via:linea" aut NIHIL */
interior constans character*
_sedem_invenire (
    Tabularium* t,
        chorda  scopus)
{
    vacuum* valor;

    si (!t->index_temptatus)
    {
        _indicem_onerare(t);
    }
    si (t->sedes_index == NIHIL)
    {
        redde NIHIL;
    }
    si (tabula_dispersa_invenire(t->sedes_index, scopus, &valor))
    {
        redde (constans character*)valor;
    }
    redde NIHIL;
}

/* simillima ex titulis sedum (acies plana - Xar segmentatus,
 * similitudo contiguam vult; lectio hover-vicinitatis) */
interior vacuum
_simillima_appendere (
           Tabularium* t,
    ChordaAedificator* aed,
               chorda  quaestio,
              Piscina* pn)
{
                  i32  n;
               chorda* plana;
    SimilitudoFructus  fructus[III];
                  i32  inventa;
                  i32  i;

    si (t->sedes_tituli == NIHIL)
    {
        redde;
    }
    n = xar_numerus(t->sedes_tituli);
    si (n == ZEPHYRUM)
    {
        redde;
    }
    plana = (chorda*)piscina_allocare_ordinatum(pn,
        (memoriae_index)n * magnitudo(chorda),
        (memoriae_index)magnitudo(vacuum*));
    si (plana == NIHIL)
    {
        redde;
    }
    per (i = ZEPHYRUM; i < n; i++)
    {
        plana[i] = *(chorda*)xar_obtinere(t->sedes_tituli, i);
    }
    inventa = similitudo_optima(quaestio, plana, n, fructus, III);
    si (inventa > ZEPHYRUM)
    {
        chorda_aedificator_appendere_literis(aed, "; simillima:");
        per (i = ZEPHYRUM; i < inventa; i++)
        {
            chorda_aedificator_appendere_literis(aed,
                i > ZEPHYRUM ? ", " : " ");
            chorda_aedificator_appendere_chorda(aed,
                plana[fructus[i].index]);
        }
    }
}

/* ancoras entis reddere (lineae "ancora ..." + CAUTIO) */
interior vacuum
_ancoras_reddere (
           Tabularium* t,
    ChordaAedificator* aed,
            JsonValor* status_obiectum,
              Piscina* pn)
{
    JsonValor* ancorae = json_objectum_capere(status_obiectum,
        "ancorae");
    i32 i;

    si (ancorae == NIHIL || !json_est_tabulatum(ancorae))
    {
        redde;
    }
    per (i = ZEPHYRUM; i < json_tabulatum_numerus(ancorae); i++)
    {
        JsonValor* a = json_tabulatum_obtinere(ancorae, i);
           chorda  genus;
           chorda  scopus;
           chorda  sig;

        si (a == NIHIL || !json_est_objectum(a))
        {
            perge;
        }
        genus   = _arg(a, "genus");
        scopus  = _arg(a, "scopus");
        sig     = _arg(a, "sigillum");
        chorda_aedificator_appendere_literis(aed, "\nancora ");
        chorda_aedificator_appendere_chorda(aed, genus);
        chorda_aedificator_appendere_literis(aed, " '");
        chorda_aedificator_appendere_chorda(aed, scopus);
        chorda_aedificator_appendere_literis(aed, "'");
        si (_chorda_est(genus, "symbolum"))
        {
            constans character* sedes = _sedem_invenire(t, scopus);

            si (sedes != NIHIL)
            {
                chorda_aedificator_appendere_literis(aed, " -> ");
                chorda_aedificator_appendere_literis(aed, sedes);
            }
            alioquin
            {
                chorda_aedificator_appendere_literis(aed,
                    " - CAUTIO: inresoluta (symbolum in indice"
                    " non est)");
                _simillima_appendere(t, aed, scopus, pn);
            }
        }
        alioquin si (_chorda_est(genus, "nid"))
        {
                           i32  congruentes = ZEPHYRUM;
            constans character* sedes = _nid_invenire(t, scopus,
                &congruentes);

            si (congruentes == I && sedes != NIHIL)
            {
                chorda_aedificator_appendere_literis(aed, " -> ");
                chorda_aedificator_appendere_literis(aed, sedes);
            }
            alioquin si (congruentes > I)
            {
                chorda_aedificator_appendere_literis(aed,
                    " - CAUTIO: praefixum ambiguum in indice"
                    " identitatum");
            }
            alioquin
            {
                chorda_aedificator_appendere_literis(aed,
                    " - CAUTIO: inresoluta (nid in indice non est"
                    " - annotatio deleta aut index vetus; curre"
                    " ./silva/identitates.sh -renovare)");
            }
        }
        alioquin si (_chorda_est(genus, "via"))
        {
            constans character* via_l = _litterae(pn, scopus);
            i32 m = ZEPHYRUM;
            character* octeti = _plagulam_legere(pn, via_l, &m);

            si (octeti == NIHIL)
            {
                chorda_aedificator_appendere_literis(aed,
                    " - CAUTIO: plagula abest");
            }
            alioquin si (sig.mensura > ZEPHYRUM)
            {
                Sigillum s = sigillum_computare(octeti,
                    (memoriae_index)m);
                character hex[SIGILLUM_HEX_MENSURA];

                sigillum_hex(&s, hex);
                si (!_chorda_est(sig, hex))
                {
                    chorda_aedificator_appendere_literis(aed,
                        " - CAUTIO: contentum motum (sigillum"
                        " differt)");
                }
                alioquin
                {
                    chorda_aedificator_appendere_literis(aed,
                        " (sigillum congruit)");
                }
            }
        }
    }
}


/* ==================================================
 * lectiones entis (res_id aut titulus)
 * ================================================== */

/* res_id per titulum exactum; chorda vacua = absens */
interior chorda
_res_per_titulum (
    Tabularium* t,
        chorda  titulus,
       Piscina* pn)
{
    ScriniumEnuntiatum* e;
                chorda  fructus;

    fructus.mensura  = ZEPHYRUM;
    fructus.datum    = NIHIL;
    e = scrinium_praeparare(gesta_scrinium(t->mundus),
        "SELECT res_id FROM res WHERE titulus = ? LIMIT 1");
    si (e == NIHIL)
    {
        redde fructus;
    }
    scrinium_ligare_textum(e, I, titulus);
    si (scrinium_gradi(e) == SCRINIUM_ORDO)
    {
        fructus = scrinium_columna_textus(e, 0, pn);
    }
    scrinium_finire(e);
    redde fructus;
}

/* numerus rerum eodem titulo (acies titulorum duplicatorum) */
interior s64
_tituli_numerus (
    Tabularium* t,
        chorda  titulus)
{
    ScriniumEnuntiatum* e = scrinium_praeparare(
        gesta_scrinium(t->mundus),
        "SELECT COUNT(*) FROM res WHERE titulus = ?");
    s64 n = ZEPHYRUM;

    si (e == NIHIL)
    {
        redde ZEPHYRUM;
    }
    scrinium_ligare_textum(e, I, titulus);
    si (scrinium_gradi(e) == SCRINIUM_ORDO)
    {
        n = scrinium_columna_numerus(e, 0);
    }
    scrinium_finire(e);
    redde n;
}

/* FRAGMENTUM ULID (01M37KBAWV): 6..26 characteres alphabeti Crockford
 * (0-9, A-Z sine I L O U), litterae PARVAE licent (Crockford sine
 * respectu litterarum legitur) - redditur copia MAIUSCULA, aut vacua
 * si non fragmentum. Fragmentum INITIUM aut FINIS id congruit:
 * initium = tempus (X characteres priores = millisecundum SOLUM - res
 * eodem fasce natae ibi pares sunt), finis = entropia (fratres
 * eiusdem ms ultimo charactere differunt, cusor monotonus). Ergo
 * finis brevis = ansa naturaliter unica (ut praefixum hash in git).
 * Sub VI characteribus periculum congruentiae fortuitae. Stampae
 * capturarum et citationes codicis PRAEFIXA manent (_res_per_
 * praefixum) - custodia earum praefixa sola numerat. */
interior chorda
_fragmentum_ulid (
     chorda  clavis,
    Piscina* pn)
{
    chorda  vacua;
    chorda  maiuscula;
        i8* scriptura;
       i32  i;

    vacua.mensura  = ZEPHYRUM;
    vacua.datum    = NIHIL;
    si (clavis.mensura < VI || clavis.mensura > XXVI)
    {
        redde vacua;
    }
    scriptura = (i8*)piscina_allocare(pn,
        (memoriae_index)clavis.mensura);
    si (scriptura == NIHIL)
    {
        redde vacua;
    }
    per (i = ZEPHYRUM; i < clavis.mensura; i++)
    {
        character c = (character)clavis.datum[i];

        si (c >= 'a' && c <= 'z')
        {
            c = (character)(c - 'a' + 'A');
        }
        si (!(   (c >= '0' && c <= '9')
              || (c >= 'A' && c <= 'Z' && c != 'I' && c != 'L'
                  && c != 'O' && c != 'U')))
        {
            redde vacua;
        }
        scriptura[i] = (i8)c;
    }
    maiuscula.datum    = scriptura;
    maiuscula.mensura  = clavis.mensura;
    redde maiuscula;
}

/* res per fragmentum (initium AUT finis id): unicum resolvit, plura
 * = ambiguum. Alphabetum ULID '%'/'_' non continet - LIKE tutum. */
interior chorda
_res_per_fragmentum (
    Tabularium* t,
        chorda  fragmentum,
       Piscina* pn,
           b32* ambiguum_out)
{
    ScriniumEnuntiatum* e = scrinium_praeparare(
        gesta_scrinium(t->mundus),
        "SELECT res_id FROM res WHERE res_id LIKE ?1 || '%'"
        " OR res_id LIKE '%' || ?1 ORDER BY res_id LIMIT 2");
    chorda inventum;

    inventum.mensura  = ZEPHYRUM;
    inventum.datum    = NIHIL;
    si (e == NIHIL)
    {
        redde inventum;
    }
    scrinium_ligare_textum(e, I, fragmentum);
    si (scrinium_gradi(e) == SCRINIUM_ORDO)
    {
        inventum = scrinium_columna_textus(e, 0, pn);
        si (scrinium_gradi(e) == SCRINIUM_ORDO)
        {
            si (ambiguum_out != NIHIL)
            {
                *ambiguum_out = VERUM;
            }
            inventum.mensura  = ZEPHYRUM;
            inventum.datum    = NIHIL;
        }
    }
    scrinium_finire(e);
    redde inventum;
}

/* finis brevissimus (>= VI) qui id unicum per fragmentum nominat -
 * recusatio ambiguitatis eum OFFERT (ansa brevis vera, non
 * praefixum commune); vacua si nullus (id ipsum tunc adhibe) */
interior chorda
_finis_brevis (
    Tabularium* t,
        chorda  id)
{
    ScriniumEnuntiatum* e = scrinium_praeparare(
        gesta_scrinium(t->mundus),
        "SELECT COUNT(*) FROM res WHERE res_id LIKE ?1 || '%'"
        " OR res_id LIKE '%' || ?1");
    chorda finis;
       i32 k;

    finis.mensura  = ZEPHYRUM;
    finis.datum    = NIHIL;
    si (e == NIHIL || id.mensura != XXVI)
    {
        si (e != NIHIL)
        {
            scrinium_finire(e);
        }
        redde finis;
    }
    per (k = VI; k < XXVI; k++)
    {
        chorda candidatus;
           s64 numerus = ZEPHYRUM;

        candidatus.datum    = id.datum + (XXVI - k);
        candidatus.mensura  = k;
        scrinium_ligare_textum(e, I, candidatus);
        si (scrinium_gradi(e) == SCRINIUM_ORDO)
        {
            numerus = scrinium_columna_numerus(e, 0);
        }
        scrinium_retexere(e);
        si (numerus == (s64)I)
        {
            finis = candidatus;
            frange;
        }
    }
    scrinium_finire(e);
    redde finis;
}

/* res per praefixum res_id: unicum resolvit, plura = ambiguum.
 * Alphabetum ULID '%'/'_' non continet - LIKE tutum. */
interior chorda
_res_per_praefixum (
    Tabularium* t,
        chorda  praefixum,
       Piscina* pn,
           b32* ambiguum_out)
{
    ScriniumEnuntiatum* e = scrinium_praeparare(
        gesta_scrinium(t->mundus),
        "SELECT res_id FROM res WHERE res_id LIKE ? || '%'"
        " ORDER BY res_id LIMIT 2");
    chorda inventum;

    inventum.mensura  = ZEPHYRUM;
    inventum.datum    = NIHIL;
    si (e == NIHIL)
    {
        redde inventum;
    }
    scrinium_ligare_textum(e, I, praefixum);
    si (scrinium_gradi(e) == SCRINIUM_ORDO)
    {
        inventum = scrinium_columna_textus(e, 0, pn);
        si (scrinium_gradi(e) == SCRINIUM_ORDO)
        {
            /* plura congruunt - ambiguum */
            si (ambiguum_out != NIHIL)
            {
                *ambiguum_out = VERUM;
            }
            inventum.mensura  = ZEPHYRUM;
            inventum.datum    = NIHIL;
        }
    }
    scrinium_finire(e);
    redde inventum;
}

/* clavem (id aut titulum) ad res_id solvere; titulus pluribus rebus
 * = AMBIGUUS (vacua + vexillum - exemplar legati multi-definitorum;
 * LIMIT-1 tacitum erat acies, quaestio 'Tituli duplicati').
 * Recessus ultimus: praefixum ULID inambiguum (2026-07-17). */
interior chorda
_res_solvere (
    Tabularium* t,
        chorda  clavis,
       Piscina* pn,
           b32* ambiguum_out)
{
    chorda d = gesta_res_datum(t->mundus,
        _litterae(pn, clavis), pn);
    chorda vacua;
    chorda per_titulum;

    si (ambiguum_out != NIHIL)
    {
        *ambiguum_out = FALSUM;
    }
    si (d.mensura > ZEPHYRUM)
    {
        redde clavis;   /* res_id directum */
    }
    si (_tituli_numerus(t, clavis) > (s64)I)
    {
        si (ambiguum_out != NIHIL)
        {
            *ambiguum_out = VERUM;
        }
        vacua.mensura  = ZEPHYRUM;
        vacua.datum    = NIHIL;
        redde vacua;
    }
    per_titulum = _res_per_titulum(t, clavis, pn);
    si (per_titulum.mensura > ZEPHYRUM)
    {
        redde per_titulum;
    }
    /* recessus ultimus: fragmentum ULID inambiguum - initium aut finis
     * (01M37KBAWV; ordo servatus -
     * id exactum, titulus exactus, TUM praefixum; semantica
     * exsistens intacta). Trunci solum - in ramo lex E2-B1 res_id
     * plenum tenet. */
    {
        chorda fragmentum = _fragmentum_ulid(clavis, pn);

        si (fragmentum.mensura > ZEPHYRUM)
        {
            redde _res_per_fragmentum(t, fragmentum, pn,
                ambiguum_out);
        }
    }
    redde per_titulum;
}

/* candidatos ambiguitatis in aedificatorem appendere (res_id
 * discernit). Modus per fontem: titulus pluribus rebus = quaestio
 * tituli; alioquin praefixum ULID pluribus congruens = quaestio
 * praefixi. COMMUNE responso ambiguitatis et praeiudicio vinculi -
 * recusatio OPTIONES ostendit, non solum vitium nominat. */
interior vacuum
_candidatos_appendere (
           Tabularium* t,
    ChordaAedificator* aed,
               chorda  titulus,
              Piscina* pn)
{
    chorda fragmentum = _fragmentum_ulid(titulus, pn);
       b32 per_fragmentum = _tituli_numerus(t, titulus) <= (s64)I
           && fragmentum.mensura > ZEPHYRUM;
    ScriniumEnuntiatum* e = scrinium_praeparare(
        gesta_scrinium(t->mundus),
        per_fragmentum
        ? "SELECT res_id, genus, status FROM res WHERE res_id"
          " LIKE ?1 || '%' OR res_id LIKE '%' || ?1"
          " ORDER BY res_id LIMIT 5"
        : "SELECT res_id, genus, status FROM res WHERE titulus = ?1"
          " ORDER BY res_id LIMIT 5");

    chorda_aedificator_appendere_literis(aed, per_fragmentum
        ? "fragmentum ambiguum '" : "titulus ambiguus '");
    chorda_aedificator_appendere_chorda(aed, titulus);
    chorda_aedificator_appendere_literis(aed, per_fragmentum
        ? "' - res_id aut finem brevem adhibe:"
        : "' - res_id adhibe:");
    si (e != NIHIL)
    {
        scrinium_ligare_textum(e, I,
            per_fragmentum ? fragmentum : titulus);
        dum (scrinium_gradi(e) == SCRINIUM_ORDO)
        {
            chorda id     = scrinium_columna_textus(e, 0, pn);
            chorda finis  = _finis_brevis(t, id);

            chorda_aedificator_appendere_literis(aed, "\n  ");
            chorda_aedificator_appendere_chorda(aed, id);
            si (finis.mensura > ZEPHYRUM)
            {
                chorda_aedificator_appendere_literis(aed, " [");
                chorda_aedificator_appendere_chorda(aed, finis);
                chorda_aedificator_appendere_literis(aed, "]");
            }
            chorda_aedificator_appendere_literis(aed, " (");
            chorda_aedificator_appendere_chorda(aed,
                scrinium_columna_textus(e, I, pn));
            chorda_aedificator_appendere_literis(aed, "/");
            chorda_aedificator_appendere_chorda(aed,
                scrinium_columna_textus(e, II, pn));
            chorda_aedificator_appendere_literis(aed, ")");
        }
        scrinium_finire(e);
    }
}

interior vacuum
_ambiguitatem_respondere (
    Tabularium* t,
       Piscina* pn,
     JsonValor* id,
        chorda  titulus,
          FILE* effusio)
{
    ChordaAedificator* aed = chorda_aedificator_creare(pn, CCLVI);

    _candidatos_appendere(t, aed, titulus, pn);
    _textum_respondere(t, pn, effusio, id,
        chorda_aedificator_finire(aed), VERUM);
}


/* ==================================================
 * vincula (K2) - saccharum super res nexus-speciei
 * ================================================== */

/* titulus rei aut textus crudus (membra tolerantia textum crudum
 * ferunt - solutio deest, titulus nullus) */
interior chorda
_titulus_membri (
    Tabularium* t,
        chorda  membrum,
       Piscina* pn)
{
    ScriniumEnuntiatum* e = scrinium_praeparare(
        gesta_scrinium(t->mundus),
        "SELECT titulus FROM res WHERE res_id = ?");
    chorda fructus = membrum;

    si (e == NIHIL)
    {
        redde fructus;
    }
    scrinium_ligare_textum(e, I, membrum);
    si (scrinium_gradi(e) == SCRINIUM_ORDO)
    {
        chorda tt = scrinium_columna_textus(e, 0, pn);

        si (tt.mensura > ZEPHYRUM)
        {
            fructus = tt;
        }
    }
    scrinium_finire(e);
    redde fructus;
}

/* verbum vinculi ex statu rei (vacua si abest) */
interior chorda
_verbum_vinculi (
    Tabularium* t,
        chorda  vinculum,
       Piscina* pn)
{
    chorda d = gesta_res_datum(t->mundus,
        _litterae(pn, vinculum), pn);
          chorda  vacua;
    JsonResultus  r;
       JsonValor* v;

    vacua.mensura  = ZEPHYRUM;
    vacua.datum    = NIHIL;
    si (d.mensura == ZEPHYRUM)
    {
        redde vacua;
    }
    r = json_legere(d, pn);
    si (!r.successus || !json_est_objectum(r.radix))
    {
        redde vacua;
    }
    v = json_objectum_capere(r.radix, "verbum");
    si (v == NIHIL || !json_est_chorda(v))
    {
        redde vacua;
    }
    redde json_ad_chorda(v);
}

/* estne verbum in tabulato chordarum JSON? */
interior b32
_verbum_in_tabulato (
    JsonValor* tabulatum,
       chorda  verbum)
{
    i32 i;

    si (tabulatum == NIHIL || !json_est_tabulatum(tabulatum))
    {
        redde FALSUM;
    }
    per (i = ZEPHYRUM; i < json_tabulatum_numerus(tabulatum); i++)
    {
        JsonValor* v = json_tabulatum_obtinere(tabulatum, i);
           chorda  c;

        si (v == NIHIL || !json_est_chorda(v))
        {
            perge;
        }
        c = json_ad_chorda(v);
        si (   c.mensura == verbum.mensura
            && (   c.mensura == ZEPHYRUM
                || memcmp(c.datum, verbum.datum,
                       (memoriae_index)c.mensura) == ZEPHYRUM))
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* Verbum vinculi contra VERBA CANONICA generis 'nexus' iudicare
 * (decretum 01M32TEK3K). FALSUM = licet scribere (canonicum ipsum
 * AUT verbum liberum). VERUM = recusandum: *canonicum verbum rectum
 * accipit et *inversum dicit an partes commutandae sint. Tabula ex
 * DATO generis legitur, non ex constante - mundus seminis veteris
 * (verba nondum seminata) nihil recusat, quod rectum est: lex
 * progressiva.
 *
 * SOLA creatio vinculi iudicatur. 'denexus' INTACTUS manet: vincula
 * vetera orthographiis pristinis solvi debent posse (migratio). */
interior b32
_verbum_iudicare (
    Tabularium* t,
        chorda  verbum,
       Piscina* pn,
        chorda* canonicum,
           b32* inversum)
{
          chorda  gd = gesta_genus_datum(t->mundus, "nexus", pn);
    JsonResultus  r;
       JsonValor* tabula;
             i32  i;

    si (gd.mensura == ZEPHYRUM)
    {
        redde FALSUM;
    }
    r = json_legere(gd, pn);
    si (!r.successus || !json_est_objectum(r.radix))
    {
        redde FALSUM;
    }
    tabula = json_objectum_capere(r.radix, "verba_canonica");
    si (tabula == NIHIL || !json_est_tabulatum(tabula))
    {
        redde FALSUM;
    }
    per (i = ZEPHYRUM; i < json_tabulatum_numerus(tabula); i++)
    {
        JsonValor* ordo = json_tabulatum_obtinere(tabula, i);
        JsonValor* titulus_ordinis;
              b32  est_inversum;

        si (ordo == NIHIL || !json_est_objectum(ordo))
        {
            perge;
        }
        titulus_ordinis = json_objectum_capere(ordo, "titulus");
        si (   titulus_ordinis == NIHIL
            || !json_est_chorda(titulus_ordinis))
        {
            perge;
        }
        est_inversum = _verbum_in_tabulato(
            json_objectum_capere(ordo, "inversa"), verbum);
        si (   est_inversum
            || _verbum_in_tabulato(
                   json_objectum_capere(ordo, "synonyma"), verbum))
        {
            *canonicum  = json_ad_chorda(titulus_ordinis);
            *inversum   = est_inversum;
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* verbum ipsum CANONICUM (titulus ordinis in 'verba_canonica' generis
 * 'nexus')? Tabula eadem ac _verbum_iudicare legit: mundus seminis
 * veteris nihil canonicum habet (lex progressiva). */
interior b32
_verbum_canonicum_est (
    Tabularium* t,
        chorda  verbum,
       Piscina* pn)
{
          chorda  gd = gesta_genus_datum(t->mundus, "nexus", pn);
    JsonResultus  r;
       JsonValor* tabula;
             i32  i;

    si (gd.mensura == ZEPHYRUM)
    {
        redde FALSUM;
    }
    r = json_legere(gd, pn);
    si (!r.successus || !json_est_objectum(r.radix))
    {
        redde FALSUM;
    }
    tabula = json_objectum_capere(r.radix, "verba_canonica");
    si (tabula == NIHIL || !json_est_tabulatum(tabula))
    {
        redde FALSUM;
    }
    per (i = ZEPHYRUM; i < json_tabulatum_numerus(tabula); i++)
    {
        JsonValor* ordo = json_tabulatum_obtinere(tabula, i);
        JsonValor* titulus_ordinis = ordo != NIHIL
            && json_est_objectum(ordo)
            ? json_objectum_capere(ordo, "titulus") : NIHIL;

        si (   titulus_ordinis != NIHIL
            && json_est_chorda(titulus_ordinis)
            && chorda_aequalis(json_ad_chorda(titulus_ordinis), verbum))
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

#define CENSUS_TAGORUM_TECTUM XX

/* tabula verborum canonicorum in responsum: "a | b | c" - ut
 * scriptor verbum eligere possit SINE vocatione altera */
interior vacuum
_verba_canonica_enumerare (
           Tabularium* t,
    ChordaAedificator* aed,
              Piscina* pn)
{
          chorda  gd = gesta_genus_datum(t->mundus, "nexus", pn);
    JsonResultus  r;
       JsonValor* tabula;
             i32  i;
             i32  scripta = ZEPHYRUM;

    si (gd.mensura == ZEPHYRUM)
    {
        redde;
    }
    r = json_legere(gd, pn);
    si (!r.successus || !json_est_objectum(r.radix))
    {
        redde;
    }
    tabula = json_objectum_capere(r.radix, "verba_canonica");
    si (tabula == NIHIL || !json_est_tabulatum(tabula))
    {
        redde;
    }
    per (i = ZEPHYRUM; i < json_tabulatum_numerus(tabula); i++)
    {
        JsonValor* ordo = json_tabulatum_obtinere(tabula, i);
        JsonValor* titulus_ordinis;

        si (ordo == NIHIL || !json_est_objectum(ordo))
        {
            perge;
        }
        titulus_ordinis = json_objectum_capere(ordo, "titulus");
        si (   titulus_ordinis == NIHIL
            || !json_est_chorda(titulus_ordinis))
        {
            perge;
        }
        si (scripta > ZEPHYRUM)
        {
            chorda_aedificator_appendere_literis(aed, " | ");
        }
        chorda_aedificator_appendere_chorda(aed,
            json_ad_chorda(titulus_ordinis));
        scripta++;
    }
}

/* querelam novam in indice incipere: "\n  N. " */
interior vacuum
_querelam_incipere (
    ChordaAedificator* aed,
                  i32* numerus)
{
    character caput[XXXII];

    (*numerus)++;
    sprintf(caput, "\n  %d. ", (int)*numerus);
    chorda_aedificator_appendere_literis(aed, caput);
}

/* status legales PROXIMI ex machina generis in aedificatorem
 * ("a | b"); reddit numerum. *machina_adest = genus machinam habet
 * (sine ea nihil iudicatur - lex progressiva). */
interior i32
_status_legales_appendere (
           Tabularium* t,
    ChordaAedificator* aed,
               chorda  genus,
               chorda  currens,
              Piscina* pn,
                  b32* machina_adest)
{
    chorda gd = gesta_genus_datum(t->mundus, _litterae(pn, genus),
        pn);
    JsonResultus  r;
       JsonValor* machina;
             i32  scripti = ZEPHYRUM;
             i32  i;

    *machina_adest = FALSUM;
    si (gd.mensura == ZEPHYRUM)
    {
        redde ZEPHYRUM;
    }
    r = json_legere(gd, pn);
    si (!r.successus || !json_est_objectum(r.radix))
    {
        redde ZEPHYRUM;
    }
    machina = json_objectum_capere(r.radix, "machina");
    si (   machina == NIHIL || !json_est_tabulatum(machina)
        || json_tabulatum_numerus(machina) == ZEPHYRUM)
    {
        redde ZEPHYRUM;
    }
    *machina_adest = VERUM;
    per (i = ZEPHYRUM; i < json_tabulatum_numerus(machina); i++)
    {
        JsonValor* par = json_tabulatum_obtinere(machina, i);
        JsonValor* ex;
        JsonValor* in;

        si (   par == NIHIL || !json_est_tabulatum(par)
            || json_tabulatum_numerus(par) < II)
        {
            perge;
        }
        ex = json_tabulatum_obtinere(par, ZEPHYRUM);
        in = json_tabulatum_obtinere(par, I);
        si (   ex == NIHIL || in == NIHIL || !json_est_chorda(ex)
            || !json_est_chorda(in)
            || !chorda_aequalis(json_ad_chorda(ex), currens))
        {
            perge;
        }
        si (scripti > ZEPHYRUM)
        {
            chorda_aedificator_appendere_literis(aed, " | ");
        }
        chorda_aedificator_appendere_chorda(aed, json_ad_chorda(in));
        scripti++;
    }
    redde scripti;
}

/* PRAEIUDICIUM STATUS ET MUTATIONIS (decretum 01M32X21NR; opus
 * 01M335DZJM). Leges eaedem ac vinculi: causae OMNES simul,
 * SCRIPTURA VALIDA in fine. NIHIL = licet scribere.
 *
 * STATUS: olim transitio illegalis SCRIBEBATUR (nota custodiae in
 * re, responsum 'scriptum' sine signo erroris) - scriptor nihil
 * discebat et res in statu quem machina sua nescit sedebat. Nunc
 * recusatur ad ianuam cum statu currente et LEGALIBUS PROXIMIS ex
 * machina. Lex ingenii 'scribe, ne obsta' manet: 'vis: verum'
 * eam CONSULTO invocat (scribitur, custodia notat ut olim). Genus
 * sine machina nihil iudicat (lex progressiva). Status idem =
 * eventus inanis = recusatur.
 *
 * MUTATIO: 'datum' obiectum JSON aut 'clavis'+'valor'; clavis
 * 'status' per mutationem recusatur - via recta est actus status
 * (machina eam iudicat, mutatio non).
 *
 * Res ipsa HIC solvitur (ante resolutionem generalem tractatoris)
 * ut 'res ignota' causa INTER ceteras sit. In ramo status rami
 * legitur. */
interior constans character*
_statum_praeiudicare (
    Tabularium* t,
       Piscina* pn,
        chorda  clavis,
        chorda  ramus_id,
        chorda  actus,
     JsonValor* argumenta)
{
    ChordaAedificator* index    = chorda_aedificator_creare(pn, DXII);
    ChordaAedificator* legales  = chorda_aedificator_creare(pn,
        CCLVI);
    ChordaAedificator* aed;
                  i32  numerus     = ZEPHYRUM;
                  b32  est_status  = _chorda_est(actus, "status");
               chorda  novus       = _arg(argumenta, "novus");
               chorda  vis         = _arg(argumenta, "vis");
               chorda  res_id;
               chorda  genus;
               chorda  currens;
                  b32  machina_adest  = FALSUM;
                  i32  n_legales      = ZEPHYRUM;
            character  caput[LXIV];

    res_id.mensura   = ZEPHYRUM;
    res_id.datum     = NIHIL;
    genus.mensura    = ZEPHYRUM;
    genus.datum      = NIHIL;
    currens.mensura  = ZEPHYRUM;
    currens.datum    = NIHIL;

    /* res: id, praefixum, titulus (in ramo res_id solum) */
    si (ramus_id.mensura > ZEPHYRUM)
    {
        si (gesta_res_in_ramo_datum(t->mundus, _litterae(pn, clavis),
                _litterae(pn, ramus_id), pn).mensura > ZEPHYRUM)
        {
            res_id   = clavis;
            currens  = gesta_res_in_ramo_status(t->mundus,
                _litterae(pn, clavis), _litterae(pn, ramus_id), pn);
        }
        alioquin
        {
            _querelam_incipere(index, &numerus);
            chorda_aedificator_appendere_literis(index,
                "res in ramo ignota (in ramo res_id requiritur -"
                " resolutio tituli truncalis est)");
        }
    }
    alioquin
    {
        b32 ambiguum = FALSUM;

        res_id = _res_solvere(t, clavis, pn, &ambiguum);
        si (ambiguum)
        {
            _querelam_incipere(index, &numerus);
            chorda_aedificator_appendere_literis(index, "res: ");
            _candidatos_appendere(t, index, clavis, pn);
            res_id.mensura = ZEPHYRUM;
        }
        alioquin si (res_id.mensura == ZEPHYRUM)
        {
            _querelam_incipere(index, &numerus);
            chorda_aedificator_appendere_literis(index, "res '");
            chorda_aedificator_appendere_chorda(index, clavis);
            chorda_aedificator_appendere_literis(index,
                "' ignota (id, fragmentum inambiguum, aut titulus"
                " exactus)");
        }
        alioquin
        {
            currens = gesta_res_status(t->mundus,
                _litterae(pn, res_id), pn);
        }
    }
    si (res_id.mensura > ZEPHYRUM)
    {
        ScriniumEnuntiatum* e = scrinium_praeparare(
            gesta_scrinium(t->mundus),
            "SELECT genus FROM res WHERE res_id = ?");

        si (e != NIHIL)
        {
            scrinium_ligare_textum(e, I, res_id);
            si (scrinium_gradi(e) == SCRINIUM_ORDO)
            {
                genus = scrinium_columna_textus(e, 0, pn);
            }
            scrinium_finire(e);
        }
        si (est_status)
        {
            n_legales = _status_legales_appendere(t, legales, genus,
                currens, pn, &machina_adest);
        }
    }

    si (est_status)
    {
        /* REGIO statum non habet: locus, non res vitae - numquam
         * clauditur (decretum 01M35656PV). Lex progressiva genera
         * sine machina non iudicat; regio EXCIPITUR quia sensus eius
         * totus est 'sine vita'. Causa INTER ceteras (numquam
         * guttatim). */
        si (_chorda_est(genus, GENUS_REGIONIS))
        {
            _querelam_incipere(index, &numerus);
            chorda_aedificator_appendere_literis(index,
                "regio statum non habet - locus est, non res vitae:"
                " numquam clauditur (decretum 01M35656PV); corpus per"
                " mutationem rescribe, notas adde");
        }
        si (novus.mensura == ZEPHYRUM)
        {
            _querelam_incipere(index, &numerus);
            chorda_aedificator_appendere_literis(index,
                "novus deest");
            si (n_legales > ZEPHYRUM)
            {
                chorda_aedificator_appendere_literis(index,
                    " - ex '");
                chorda_aedificator_appendere_chorda(index, currens);
                chorda_aedificator_appendere_literis(index,
                    "' licet: ");
                chorda_aedificator_appendere_chorda(index,
                    chorda_aedificator_spectare(legales));
            }
        }
        alioquin si (res_id.mensura > ZEPHYRUM)
        {
            si (chorda_aequalis(novus, currens))
            {
                _querelam_incipere(index, &numerus);
                chorda_aedificator_appendere_literis(index,
                    "status '");
                chorda_aedificator_appendere_chorda(index, novus);
                chorda_aedificator_appendere_literis(index,
                    "' iam est - eventus inanis");
            }
            alioquin si (   machina_adest
                         && !_chorda_est(vis, "verum"))
            {
                /* transitio legalis? */
                ChordaAedificator* sonda =
                    chorda_aedificator_creare(pn, CCLVI);
                chorda lista    = chorda_aedificator_spectare(legales);
                   b32 legalis  = FALSUM;
                   i32 i        = ZEPHYRUM;

                (vacuum)sonda;
                dum (i < lista.mensura)
                {
                    i32 initium = i;

                    dum (   i < lista.mensura
                         && lista.datum[i] != (i8)' ')
                    {
                        i++;
                    }
                    si (   i - initium == novus.mensura
                        && memcmp(lista.datum + initium,
                               novus.datum,
                               (memoriae_index)novus.mensura)
                            == ZEPHYRUM)
                    {
                        legalis = VERUM;
                    }
                    dum (   i < lista.mensura
                         && (   lista.datum[i] == (i8)' '
                             || lista.datum[i] == (i8)'|'))
                    {
                        i++;
                    }
                }
                si (!legalis)
                {
                    _querelam_incipere(index, &numerus);
                    chorda_aedificator_appendere_literis(index,
                        "transitio '");
                    chorda_aedificator_appendere_chorda(index,
                        currens);
                    chorda_aedificator_appendere_literis(index,
                        "' -> '");
                    chorda_aedificator_appendere_chorda(index,
                        novus);
                    chorda_aedificator_appendere_literis(index,
                        "' extra machinam generis '");
                    chorda_aedificator_appendere_chorda(index,
                        genus);
                    chorda_aedificator_appendere_literis(index,
                        "'; ex '");
                    chorda_aedificator_appendere_chorda(index,
                        currens);
                    chorda_aedificator_appendere_literis(index,
                        "' licet: ");
                    si (n_legales > ZEPHYRUM)
                    {
                        chorda_aedificator_appendere_chorda(index,
                            lista);
                    }
                    alioquin
                    {
                        chorda_aedificator_appendere_literis(index,
                            "NIHIL (status finalis)");
                    }
                    chorda_aedificator_appendere_literis(index,
                        ". Scribere TAMEN (nota custodiae"
                        " sequetur): vis: \"verum\"");
                }
            }
        }
    }
    alioquin
    {
        /* mutatio */
        chorda crudum    = _arg(argumenta, "datum");
        chorda clavis_m  = _arg(argumenta, "clavis");

        si (crudum.mensura > ZEPHYRUM)
        {
            JsonResultus r = json_legere(crudum, pn);

            si (!r.successus || !json_est_objectum(r.radix))
            {
                _querelam_incipere(index, &numerus);
                chorda_aedificator_appendere_literis(index,
                    "datum: obiectum JSON requiritur (e.g."
                    " {\"clavis\": \"valor\"})");
            }
            alioquin si (json_objectum_habet(r.radix, "status"))
            {
                _querelam_incipere(index, &numerus);
                chorda_aedificator_appendere_literis(index,
                    "clavis 'status' per mutationem non mutatur -"
                    " actus: \"status\" (machina generis iudicat)");
            }
        }
        alioquin si (clavis_m.mensura == ZEPHYRUM)
        {
            _querelam_incipere(index, &numerus);
            chorda_aedificator_appendere_literis(index,
                "datum (obiectum JSON) aut clavis + valor"
                " requiritur");
        }
        alioquin si (_chorda_est(clavis_m, "status"))
        {
            _querelam_incipere(index, &numerus);
            chorda_aedificator_appendere_literis(index,
                "clavis 'status' per mutationem non mutatur -"
                " actus: \"status\" (machina generis iudicat)");
        }
    }
    si (numerus == ZEPHYRUM)
    {
        redde NIHIL;
    }

    aed = chorda_aedificator_creare(pn, M);
    sprintf(caput, "%s RECUSATUS (%d %s) - nihil scriptum:",
        est_status ? "status" : "mutatio", (int)numerus,
        numerus == I ? "causa" : "causae");
    chorda_aedificator_appendere_literis(aed, caput);
    chorda_aedificator_appendere_chorda(aed,
        chorda_aedificator_finire(index));
    chorda_aedificator_appendere_literis(aed,
        "\nSCRIPTURA VALIDA: gerere {res: \"");
    chorda_aedificator_appendere_chorda(aed,
        res_id.mensura > ZEPHYRUM ? res_id : clavis);
    si (est_status)
    {
        chorda_aedificator_appendere_literis(aed,
            "\", actus: \"status\", novus: \"");
        si (n_legales == I)
        {
            chorda_aedificator_appendere_chorda(aed,
                chorda_aedificator_spectare(legales));
        }
        alioquin si (n_legales > I)
        {
            chorda_aedificator_appendere_literis(aed, "<");
            chorda_aedificator_appendere_chorda(aed,
                chorda_aedificator_spectare(legales));
            chorda_aedificator_appendere_literis(aed, ">");
        }
        alioquin
        {
            chorda_aedificator_appendere_literis(aed, "<novus>");
        }
        chorda_aedificator_appendere_literis(aed, "\"}");
    }
    alioquin
    {
        chorda_aedificator_appendere_literis(aed,
            "\", actus: \"mutatio\", clavis: \"<clavis>\", valor:"
            " \"<valor>\"}  aut  {..., datum: \"{\\\"clavis\\\":"
            " \\\"valor\\\"}\"}");
    }
    redde _litterae(pn, chorda_aedificator_finire(aed));
}

/* PRAEIUDICIUM VINCULI: omnes causae recusationis SIMUL, deinde
 * SCRIPTURA VALIDA (Fran 2026-09-21). Duae leges:
 *
 *   I.  NUMQUAM GUTTATIM. Scriptor qui vitium unum sanat et altero
 *       statim obstatur tempus et contextum bis solvit. Ergo nulla
 *       probatio mature redit: omnes currunt, omnes referuntur.
 *   II. RECUSATIO DOCET. Vitium nominare non sufficit - responsum
 *       vocationem RECTAM ostendit, valoribus scriptoris ipsius
 *       impletam (res_id ubi solvuntur), et glossam titulis
 *       'A --verbum--> B' ut directio uno aspectu probetur.
 *
 * Probatio quae ex correctione ALIA nascitur hic quoque currit:
 * verbum inversum partes commutat, ergo 'alterum' fit 'res' et
 * SOLVI debet - aliter scriptura 'valida' ingenua vitium secundum
 * demum post emendationem ostenderet (gutta occulta).
 *
 * Verbum CANONICUM (aut synonymum) cum altero insolubili recusatur
 * (2026-09-24): chorda cruda ut finis 'impeditur-a' rem in aeternum
 * impediebat. Verba LIBERA chordam crudam retinent; 'denexus' quoque
 * (vincula vetera solvi debent posse).
 *
 * NIHIL = licet scribere. Regula nova vinculi HIC additur, numquam
 * ut reditus maturus in tractatore. */
interior constans character*
_nexum_praeiudicare (
    Tabularium* t,
       Piscina* pn,
        chorda  clavis,
        chorda  ramus_id,
        chorda  verbum,
        chorda  alterum)
{
    ChordaAedificator* index = chorda_aedificator_creare(pn, DXII);
    ChordaAedificator* aed;
                  i32  numerus   = ZEPHYRUM;
               chorda  canonicum;
                  b32  inversum   = FALSUM;
                  b32  synonymum  = FALSUM;
               chorda  res_id;
               chorda  alterum_id;
               chorda  pars_a;
               chorda  pars_b;
               chorda  verbum_rectum;
            character  caput[LXIV];

    canonicum.mensura   = ZEPHYRUM;
    canonicum.datum     = NIHIL;
    alterum_id.mensura  = ZEPHYRUM;
    alterum_id.datum    = NIHIL;
    res_id              = clavis;
    si (ramus_id.mensura > ZEPHYRUM)
    {
        /* saccharum vinculi = scripturae plures + resolutio
         * alterius truncalis (fovea E2-B1) - in ramo nondum */
        _querelam_incipere(index, &numerus);
        chorda_aedificator_appendere_literis(index,
            "nexus/denexus in ramo nondum sustentus (parcum) -"
            " parametrum 'ramus' omitte");
    }
    alioquin
    {
        /* res insolubilis aut ambigua = causa INTER CETERAS, non
         * reditus maturus ante eas (olim tractator hic primum
         * redibat: res ignota + verbum pravum = itinera duo) */
        b32 ambiguum = FALSUM;

        res_id = _res_solvere(t, clavis, pn, &ambiguum);
        si (ambiguum)
        {
            _querelam_incipere(index, &numerus);
            chorda_aedificator_appendere_literis(index, "res: ");
            _candidatos_appendere(t, index, clavis, pn);
        }
        alioquin si (res_id.mensura == ZEPHYRUM)
        {
            _querelam_incipere(index, &numerus);
            chorda_aedificator_appendere_literis(index, "res '");
            chorda_aedificator_appendere_chorda(index, clavis);
            chorda_aedificator_appendere_literis(index,
                "' ignota (id, fragmentum inambiguum, aut titulus"
                " exactus)");
        }
        si (res_id.mensura == ZEPHYRUM)
        {
            res_id = clavis;   /* in scriptura valida ut datum */
        }
    }
    si (verbum.mensura == ZEPHYRUM)
    {
        _querelam_incipere(index, &numerus);
        chorda_aedificator_appendere_literis(index, "verbum deest");
    }
    alioquin
    {
        synonymum = _verbum_iudicare(t, verbum, pn, &canonicum,
            &inversum);
        si (synonymum)
        {
            _querelam_incipere(index, &numerus);
            chorda_aedificator_appendere_literis(index, "verbum '");
            chorda_aedificator_appendere_chorda(index, verbum);
            chorda_aedificator_appendere_literis(index, inversum
                ? "' inversum verbi canonici '"
                : "' synonymum verbi canonici '");
            chorda_aedificator_appendere_chorda(index, canonicum);
            chorda_aedificator_appendere_literis(index, inversum
                ? "' est: partes COMMUTANDAE (res <-> alterum)"
                : "' est: partes eaedem manent");
        }
    }
    si (alterum.mensura == ZEPHYRUM)
    {
        _querelam_incipere(index, &numerus);
        chorda_aedificator_appendere_literis(index, "alterum deest");
    }
    alioquin
    {
        b32 alterum_ambiguum = FALSUM;

        alterum_id = _res_solvere(t, alterum, pn, &alterum_ambiguum);
        /* VERBUM CANONICUM (aut synonymum eius) rem VERAM poscit:
         * alterum insolubile olim ut chorda cruda scribebatur, et
         * 'impeditur-a' ad nihil numquam clauditur (2026-09-24,
         * fragmentum mendosum). Verba LIBERA chordam crudam
         * retinent. */
        si (   !inversum && alterum_id.mensura == ZEPHYRUM
            && (synonymum || _verbum_canonicum_est(t, verbum, pn)))
        {
            _querelam_incipere(index, &numerus);
            si (alterum_ambiguum)
            {
                chorda_aedificator_appendere_literis(index,
                    "alterum: ");
                _candidatos_appendere(t, index, alterum, pn);
            }
            alioquin
            {
                chorda_aedificator_appendere_literis(index,
                    "alterum '");
                chorda_aedificator_appendere_chorda(index, alterum);
                chorda_aedificator_appendere_literis(index,
                    "' rem non solvit: verbum canonicum rem VERAM"
                    " poscit (id, fragmentum inambiguum, aut titulus"
                    " exactus) - vinculum ad nihil numquam"
                    " clauditur");
            }
        }
        si (inversum && alterum_id.mensura == ZEPHYRUM)
        {
            _querelam_incipere(index, &numerus);
            chorda_aedificator_appendere_literis(index, "alterum '");
            chorda_aedificator_appendere_chorda(index, alterum);
            chorda_aedificator_appendere_literis(index,
                "' rem non solvit: post commutationem 'res' fiet,"
                " et res solvi DEBET (res_id aut titulus exactus)");
        }
    }
    /* REGIO numquam impeditur nec impedit (decretum 01M35656PV):
     * locus, non res vitae. Utrimque iudicatur, verbo canonico aut
     * synonymo/inverso eius - causa INTER ceteras. */
    {
        chorda effectivum = synonymum ? canonicum : verbum;

        si (_chorda_est(effectivum, VERBUM_IMPEDITUR))
        {
            chorda partes[II];
               i32 p;

            partes[0] = res_id;
            partes[I] = alterum_id;
            per (p = ZEPHYRUM; p < II; p++)
            {
                si (   partes[p].mensura > ZEPHYRUM
                    && _chorda_est(_cap_genus_rei(t, partes[p], pn),
                           GENUS_REGIONIS))
                {
                    _querelam_incipere(index, &numerus);
                    chorda_aedificator_appendere_literis(index,
                        "regio '");
                    chorda_aedificator_appendere_chorda(index,
                        _titulus_membri(t, partes[p], pn));
                    chorda_aedificator_appendere_literis(index,
                        "' nec impeditur nec impedit - locus est, non"
                        " res vitae (decretum 01M35656PV): res in ea"
                        " colloca ('intra'), impedimentum inter res"
                        " vitae scribe");
                }
            }
        }
    }
    si (numerus == ZEPHYRUM)
    {
        redde NIHIL;
    }

    /* scriptura valida: valores scriptoris, correcti */
    pars_a = res_id;
    pars_b = alterum_id.mensura > ZEPHYRUM ? alterum_id : alterum;
    si (inversum)
    {
        chorda commutanda = pars_a;

        pars_a = pars_b;
        pars_b = commutanda;
    }
    verbum_rectum  = synonymum ? canonicum : verbum;
    aed            = chorda_aedificator_creare(pn, M);
    sprintf(caput, "nexus RECUSATUS (%d %s) - nihil scriptum:",
        (int)numerus, numerus == I ? "causa" : "causae");
    chorda_aedificator_appendere_literis(aed, caput);
    chorda_aedificator_appendere_chorda(aed,
        chorda_aedificator_finire(index));
    chorda_aedificator_appendere_literis(aed,
        "\nSCRIPTURA VALIDA: gerere {res: \"");
    si (pars_a.mensura > ZEPHYRUM)
    {
        chorda_aedificator_appendere_chorda(aed, pars_a);
    }
    alioquin
    {
        chorda_aedificator_appendere_literis(aed, "<res>");
    }
    chorda_aedificator_appendere_literis(aed,
        "\", actus: \"nexus\", verbum: \"");
    si (verbum_rectum.mensura > ZEPHYRUM)
    {
        chorda_aedificator_appendere_chorda(aed, verbum_rectum);
    }
    alioquin
    {
        chorda_aedificator_appendere_literis(aed, "<verbum>");
    }
    chorda_aedificator_appendere_literis(aed, "\", alterum: \"");
    si (pars_b.mensura > ZEPHYRUM)
    {
        chorda_aedificator_appendere_chorda(aed, pars_b);
    }
    alioquin
    {
        chorda_aedificator_appendere_literis(aed, "<alterum>");
    }
    chorda_aedificator_appendere_literis(aed, "\"}");
    si (   pars_a.mensura > ZEPHYRUM && pars_b.mensura > ZEPHYRUM
        && verbum_rectum.mensura > ZEPHYRUM)
    {
        chorda_aedificator_appendere_literis(aed, "\n  = ");
        chorda_aedificator_appendere_chorda(aed,
            _titulus_membri(t, pars_a, pn));
        chorda_aedificator_appendere_literis(aed, " --");
        chorda_aedificator_appendere_chorda(aed, verbum_rectum);
        chorda_aedificator_appendere_literis(aed, "--> ");
        chorda_aedificator_appendere_chorda(aed,
            _titulus_membri(t, pars_b, pn));
    }
    chorda_aedificator_appendere_literis(aed,
        "\nCANONICA (sagitta a re DEPENDENTE ad id cui innititur): ");
    _verba_canonica_enumerare(t, aed, pn);
    chorda_aedificator_appendere_literis(aed,
        ". Cetera verba LIBERA.");
    redde _litterae(pn, chorda_aedificator_finire(aed));
}

/* eventum 'membrum-additum' componere (non scribere) - commune
 * scripturae singulae et fasci (addere {intra}) */
interior GestaEventum
_membrum_eventum (
               Piscina* pn,
    constans character* vinculum,
    constans character* pars,
                chorda  membrum,
    constans character* actor_l,
    constans character* origo_l)
{
       JsonValor* d = json_objectum_creare(pn);
    GestaEventum  ev;

    json_objectum_ponere(d, "pars",
        json_chorda_creare_literis(pn, pars));
    json_objectum_ponere(d, "membrum",
        json_chorda_creare(pn, membrum));
    ev.res_id         = vinculum;
    ev.genus_eventus  = "membrum-additum";
    ev.datum          = _litterae(pn, json_scribere(d, pn));
    ev.actor          = actor_l;
    ev.origo          = origo_l;
    redde ev;
}

interior b32
_membrum_scribere (
            Tabularium* t,
               Piscina* pn,
    constans character* vinculum,
    constans character* pars,
                chorda  membrum,
    constans character* actor_l,
    constans character* origo_l)
{
    GestaEventum ev = _membrum_eventum(pn, vinculum, pars, membrum,
        actor_l, origo_l);

    redde gesta_scribere(t->mundus, &ev, NIHIL);
}

/* ADDERE {intra, ad}: eventa III vinculi a re NOVA nati in fascem
 * creationis appendenda - creatio nexus (res_id praecusum, verbum
 * datum) + membra a (res nova) et b (alterum solutum). Res et vincula
 * uno fasce: aut omnia scripta aut nihil (olim 'ad' scripturas
 * separatas faciebat - 'res creata sed nexus fractus' possibilis;
 * 01M37AY25M, 01M37JYNMT). */
interior vacuum
_vinculi_eventa_componere (
                Piscina* pn,
     constans character* verbum,
     constans character* res_id,
     constans character* vinculum_id,
                 chorda  alterum_id,
     constans character* actor_l,
     constans character* origo_l,
     GestaFascisEventum* tria)
{
    JsonValor* d = json_objectum_creare(pn);

    json_objectum_ponere(d, "genus",
        json_chorda_creare_literis(pn, "nexus"));
    json_objectum_ponere(d, "verbum",
        json_chorda_creare_literis(pn, verbum));
    tria[0].event_id               = NIHIL;
    tria[0].eventum.res_id         = vinculum_id;
    tria[0].eventum.genus_eventus  = "creatio";
    tria[0].eventum.datum          = _litterae(pn,
        json_scribere(d, pn));
    tria[0].eventum.actor  = actor_l;
    tria[0].eventum.origo  = origo_l;
    tria[I].event_id       = NIHIL;
    tria[I].eventum                = _membrum_eventum(pn,
        vinculum_id, "a", _ch(res_id), actor_l, origo_l);
    tria[II].event_id              = NIHIL;
    tria[II].eventum               = _membrum_eventum(pn,
        vinculum_id, "b", alterum_id, actor_l, origo_l);
}

/* alterum vinculi ab addere nati (intra, ad) solvere: ignotum aut
 * ambiguum = causa in indicem - omnes simul referuntur, numquam
 * guttatim (lex praeiudicii vinculi). Vacua = causa scripta. */
interior chorda
_alterum_nati_solvere (
                Tabularium* t,
                   Piscina* pn,
        constans character* parametrum,
                    chorda  clavis,
         ChordaAedificator* causae,
                       i32* numerus)
{
       b32 ambiguum  = FALSUM;
    chorda id        = _res_solvere(t, clavis, pn, &ambiguum);

    si (!ambiguum && id.mensura > ZEPHYRUM)
    {
        redde id;
    }
    (*numerus)++;
    chorda_aedificator_appendere_literis(causae, "\n  - ");
    chorda_aedificator_appendere_literis(causae, parametrum);
    chorda_aedificator_appendere_literis(causae, ": '");
    chorda_aedificator_appendere_chorda(causae, clavis);
    si (ambiguum)
    {
        chorda_aedificator_appendere_literis(causae,
            "' ambiguum - ");
        _candidatos_appendere(t, causae, clavis, pn);
    }
    alioquin
    {
        chorda_aedificator_appendere_literis(causae,
            "' ignotum (id, fragmentum inambiguum, aut titulus"
            " exactus)");
    }
    id.mensura  = ZEPHYRUM;
    id.datum    = NIHIL;
    redde id;
}


/* ==================================================
 * PARATA - quid NUNC agi potest (2026-09-21, parcum K4.5)
 *
 * Visus DERIVATUS ex grapho vinculorum canonicorum ('impeditur-a',
 * 'intra'), tempore lectionis computatus. NIHIL conditur: status
 * derivatus conditus rancesceret, et tabularium iam satis vidit
 * indicum manu tentorum qui mentiti sunt.
 *
 * QUID IN VISUM INTRAT: res APERTAE quae in GRAPHO stant (vinculum
 * canonicum ullum ferunt), OPERA omnia, et res Frano EXPRESSE
 * assignatae. Res solitaria aperta NON
 * intrat: tabularium basis scientiae est (C desiderata aperta), et
 * catena laboris = quod quis in graphum POSUIT. Index C desideratorum
 * veterum strepitus esset, non catena.
 *
 * STATUS FINALIS ex MACHINA generis derivatur (status in quem itur
 * et ex quo numquam exitur), non ex indice manu scripto: index
 * tabulae.md 'clausum/relictum/impletum' 'perfectum' operis
 * nesciebat, et opera perfecta in tabula APERTA manebant.
 *
 * CLASSES (una per rem apertam in scopo):
 *   LABORI     opus, impedientia nulla aperta
 *   CONSILIO   res alia SINE filiis, impedientia nulla - gradus
 *              proximus est eam EXPANDERE (sub-planum)
 *   CLAUSURAE  filii omnes clausi, res ipsa aperta: parens
 *              probationem exitus SUAM poscit, quia index filiorum
 *              numquam completus scitur - AUT gradum proximum
 *              (parcum decisis omnibus saepe planari paratum est,
 *              non claudi; classis iudicium poscit, non facit)
 *   HOMINI     'assignatum: fran' EXPRESSUM (nulla coniectura ex
 *              genere: quaestio et vitium et decisio est)
 *   IMPEDITUM  impediens apertum - SUUM aut PARENTIS (hereditas:
 *              opus gradus impediti paratum non est). QUAESTIO
 *              numquam hereditat: semper colloqui potest - et saepe
 *              ipsa parentem impedit (vitium 01M350V79N: quaestiones
 *              parci ab eo ipso 'impeditae'); impeditur-a EXPRESSUM
 *              inter quaestiones manet
 *   (continens cum filiis apertis in nulla classe: filii narrant)
 *
 * Impediens RELICTUM/OMISSUM: solutum sed SIGNATUM (decretum
 * 01M32TEK3K). Impediens generis SINE VITA numquam clauditur: non
 * impedit (custodia id notat alibi).
 *
 * ORDO determinatus sine horologio (tabula.md content-deterministica
 * manet): dependentes aperti descendentes, deinde res_id (= ordo
 * creationis).
 * ================================================== */

/* status plicatus rei ut obiectum JSON (vacuum si nullus) */
interior JsonValor*
_statum_rei_legere (
     Tabularium* t,
         chorda  res_id,
        Piscina* pn)
{
    chorda d = gesta_res_datum(t->mundus, _litterae(pn, res_id), pn);

    si (d.mensura > ZEPHYRUM)
    {
        JsonResultus r = json_legere(d, pn);

        si (r.successus && json_est_objectum(r.radix))
        {
            redde r.radix;
        }
    }
    redde json_objectum_creare(pn);
}

/* NUMERI EXPEDITIONIS (expeditio v1 T4): una sedes pro tabula et
 * parata. facta = gradus 'factum' AUT promotus cuius opus perfectum;
 * promota = promotus cum opere nondum perfecto; aperti = sine gradu aut
 * 'apertum'. Parata AD LABOREM dum aperti + promota > 0 (promotus cum
 * opere aperto laborem poscit, quamvis 'apertum' non sit); claudere
 * autem solos apertos numerat (spec §5). */
nomen structura {
    i32 ordines;
    i32 facta;
    i32 omissa;
    i32 promota;
    i32 aperti;
} ExpeditionisNumeri;

/* status operis promoti ex gradu (vacua si nullum) */
interior chorda
_expeditionis_opus_status (
    Tabularium* t,
     JsonValor* gradus,
       Piscina* pn)
{
    chorda opus = json_ad_chorda(json_objectum_capere(gradus, "opus"));

    si (opus.mensura == ZEPHYRUM)
    {
        redde opus;
    }
    redde gesta_res_status(t->mundus, _litterae(pn, opus), pn);
}

interior ExpeditionisNumeri
_expeditionis_numeros (
    Tabularium* t,
     JsonValor* status,
       Piscina* pn)
{
    ExpeditionisNumeri  nu;
             JsonValor* ordines = json_objectum_capere(status,
                 "ordines");
             JsonValor* gradus = json_objectum_capere(status,
                 "gradus");
                   i32 k;

    nu.ordines  = ZEPHYRUM;
    nu.facta    = ZEPHYRUM;
    nu.omissa   = ZEPHYRUM;
    nu.promota  = ZEPHYRUM;
    nu.aperti   = ZEPHYRUM;
    per (k = ZEPHYRUM; ordines != NIHIL && json_est_tabulatum(ordines)
         && k < json_tabulatum_numerus(ordines); k++)
    {
        chorda clavis = json_ad_chorda(json_objectum_capere(
            json_tabulatum_obtinere(ordines, k), "clavis"));
        JsonValor* g = gradus != NIHIL
            ? json_objectum_capere_chorda(gradus, clavis) : NIHIL;
        chorda st = g != NIHIL
            ? json_ad_chorda(json_objectum_capere(g,
            "status")) : _ch("");

        nu.ordines++;
        si (_chorda_est(st, "factum"))
        {
            nu.facta++;
        }
        alioquin si (_chorda_est(st, "omissum"))
        {
            nu.omissa++;
        }
        alioquin si (_chorda_est(st, "promotum"))
        {
            si (_chorda_est(_expeditionis_opus_status(t, g, pn),
                    "perfectum"))
            {
                nu.facta++;
            }
            alioquin
            {
                nu.promota++;
            }
        }
        alioquin
        {
            nu.aperti++;
        }
    }
    redde nu;
}

/* '13/20 facta (omissa 1, promota 1)' - causa paratae */
interior chorda
_expeditionis_summa (
    ExpeditionisNumeri  nu,
               Piscina* pn)
{
    ChordaAedificator* aed = chorda_aedificator_creare(pn, CXXVIII);
            character  numeri[LXIV];

    sprintf(numeri, "%d/%d facta", (int)nu.facta, (int)nu.ordines);
    chorda_aedificator_appendere_literis(aed, numeri);
    numeri[0] = '\0';
    si (nu.omissa > ZEPHYRUM && nu.promota > ZEPHYRUM)
    {
        sprintf(numeri, " (omissa %d, promota %d)", (int)nu.omissa,
            (int)nu.promota);
    }
    alioquin si (nu.omissa > ZEPHYRUM)
    {
        sprintf(numeri, " (omissa %d)", (int)nu.omissa);
    }
    alioquin si (nu.promota > ZEPHYRUM)
    {
        sprintf(numeri, " (promota %d)", (int)nu.promota);
    }
    chorda_aedificator_appendere_literis(aed, numeri);
    redde chorda_aedificator_finire(aed);
}

#define PARATA_TECTUM_ORDINARIUM XX
#define PARATA_PROFUNDITAS XVI

nomen enumeratio {
    PARATUM_NULLUM = 0,
    PARATUM_LABORI,
    PARATUM_CONSILIO,
    PARATUM_CLAUSURAE,
    PARATUM_HOMINI,
    PARATUM_IMPEDITUM,
    PARATUM_COLLOQUIO,    /* quaestio consilii aperta */
    PARATUM_DORMIENS,     /* in regione collocata, NON fixa - in
                           * visu scopi regionis solo (01M35650Z4) */
    PARATUM_NUMERUS       /* terminus: mensura tabularum per classem */
} ParatiClassis;

/* quaestio CONSILII: quaestio cum 'natura: consilium' - quaestio
 * designi, non vitium; propositum impedire potest (impeditur-a);
 * natura eam in graphum ponit ut assignatio (actus consultus). */
#define NATURA_CONSILII "consilium"

/* VISIO (decretum 01M3565C2A): desideratum cum 'natura: visio' -
 * 'volo posse...' Frani, intra regionem collocatum; numquam 'parata'
 * (in nulla classe visus), in pagina regionis prima */
#define NATURA_VISIONIS "visio"

/* PRINCIPIUM (2026-09-22): decretum cum 'natura: principium' - prior
 * cui visio nititur (Fran: 'bets/assumptions that i am building my
 * vision on'); campus 'refutatio' = quid id everteret. Sine statu ut
 * decretum quodlibet; sine regione = domus totius. */
#define NATURA_PRINCIPII "principium"

nomen structura {
           chorda res_id;
           chorda genus;
           chorda titulus;
           chorda status;
           chorda mutatum;
           chorda creatum;
           chorda assignatum;
              b32 consilii;     /* quaestio consilii (natura) */
              b32 visio;        /* desideratum visio (natura) - numquam
                                 * paratum */
              b32 fixus;        /* in catenam POSITUM: opus, quaestio
                                 * consilii, assignatum, aut vinculum
                                 * canonicum NON regionale (decretum
                                 * 01M35650Z4: collocatio non fixat) */
              i32 post;         /* ordo mollis: quot res apertae
                                 * haec SEQUITUR (transitive) */
              b32 vitalis;      /* genus machinam status habet */
              b32 apertus;      /* vitalis, status non finalis */
              b32 derelictus;   /* relictum / omissum / abiectus */
              s32 parens;       /* index nodi; -I = nullus */
              i32 filii_omnes;  /* filii vitales */
              i32 filii_aperti;
              i32 dependentes;  /* res apertae quas haec impedit */
    ParatiClassis classis;
           chorda causa;
} ParatiNodus;

nomen structura {
    s32 a;          /* dependens / filius */
    s32 b;          /* impediens / parens */
    b32 impedit;    /* VERUM impeditur-a, FALSUM intra */
    b32 sequitur;   /* VERUM sequitur (ordo mollis, a post b) */
} ParatiMargo;

#define VERBUM_SEQUITUR "sequitur"

#define PARATA_TITULUS_MAXIMUS XCVI

/* titulum DECURTATUM appendere: tituli tabularii sententiae sunt
 * (mediana LX-XCV octetorum, quidam CC+), et visus lectori
 * context-budgetato servit. Sectio in limite CHARACTERIS UTF-8
 * (octeti continuationis 10xxxxxx numquam primi relinquuntur);
 * decurtatio '...' SIGNATUR, et res_id in ordine titulum plenum
 * dat. */
interior vacuum
_titulum_decurtatum_appendere (
    ChordaAedificator* aed,
               chorda  titulus)
{
    chorda pars = titulus;

    si (titulus.mensura <= PARATA_TITULUS_MAXIMUS)
    {
        chorda_aedificator_appendere_chorda(aed, titulus);
        redde;
    }
    pars.mensura = PARATA_TITULUS_MAXIMUS;
    dum (   pars.mensura > ZEPHYRUM
         && ((i32)(insignatus character)titulus.datum[pars.mensura]
                & 0xC0) == 0x80)
    {
        pars.mensura--;
    }
    chorda_aedificator_appendere_chorda(aed, pars);
    chorda_aedificator_appendere_literis(aed, "...");
}

/* status finalis ex machina generis: in eum itur, ex eo numquam
 * exitur. *vitalis = genus machinam habet. */
interior b32
_status_finalis_est (
    Tabularium* t,
        chorda  genus,
        chorda  status,
       Piscina* pn,
           b32* vitalis)
{
    chorda gd = gesta_genus_datum(t->mundus, _litterae(pn, genus),
        pn);
    JsonResultus  r;
       JsonValor* machina;
             b32  intratur  = FALSUM;
             b32  exitur    = FALSUM;
             i32  i;

    si (vitalis != NIHIL)
    {
        *vitalis = FALSUM;
    }
    si (gd.mensura == ZEPHYRUM)
    {
        redde FALSUM;
    }
    r = json_legere(gd, pn);
    si (!r.successus || !json_est_objectum(r.radix))
    {
        redde FALSUM;
    }
    machina = json_objectum_capere(r.radix, "machina");
    si (   machina == NIHIL || !json_est_tabulatum(machina)
        || json_tabulatum_numerus(machina) == ZEPHYRUM)
    {
        redde FALSUM;
    }
    si (vitalis != NIHIL)
    {
        *vitalis = VERUM;
    }
    per (i = ZEPHYRUM; i < json_tabulatum_numerus(machina); i++)
    {
        JsonValor* par = json_tabulatum_obtinere(machina, i);
        JsonValor* ex;
        JsonValor* in;

        si (   par == NIHIL || !json_est_tabulatum(par)
            || json_tabulatum_numerus(par) < II)
        {
            perge;
        }
        ex = json_tabulatum_obtinere(par, ZEPHYRUM);
        in = json_tabulatum_obtinere(par, I);
        si (   ex != NIHIL && json_est_chorda(ex)
            && chorda_aequalis(json_ad_chorda(ex), status))
        {
            exitur = VERUM;
        }
        si (   in != NIHIL && json_est_chorda(in)
            && chorda_aequalis(json_ad_chorda(in), status))
        {
            intratur = VERUM;
        }
    }
    redde intratur && !exitur;
}

/* nodum per res_id invenire aut ex tabula 'res' onerare; -I si res
 * non exstat (membra tolerantia textum crudum ferunt) */
interior s32
_parati_nodum (
    Tabularium* t,
           Xar* nodi,
        chorda  res_id,
       Piscina* pn)
{
    ScriniumEnuntiatum* e;
           ParatiNodus* n;
                   i32  i;

    per (i = ZEPHYRUM; i < xar_numerus(nodi); i++)
    {
        ParatiNodus* v = (ParatiNodus*)xar_obtinere(nodi, i);

        si (v != NIHIL && chorda_aequalis(v->res_id, res_id))
        {
            redde (s32)i;
        }
    }
    e = scrinium_praeparare(gesta_scrinium(t->mundus),
        "SELECT genus, titulus, status, mutatum,"
        " COALESCE(json_extract(datum, '$.assignatum'), ''),"
        " COALESCE(json_extract(datum, '$.natura'), ''), creatum"
        " FROM res WHERE res_id = ?");
    si (e == NIHIL)
    {
        redde -I;
    }
    scrinium_ligare_textum(e, I, res_id);
    si (scrinium_gradi(e) != SCRINIUM_ORDO)
    {
        scrinium_finire(e);
        redde -I;
    }
    n = (ParatiNodus*)xar_addere(nodi);
    si (n == NIHIL)
    {
        scrinium_finire(e);
        redde -I;
    }
    n->res_id      = chorda_transcribere(res_id, pn);
    n->genus       = scrinium_columna_textus(e, 0, pn);
    n->titulus     = scrinium_columna_textus(e, I, pn);
    n->status      = scrinium_columna_textus(e, II, pn);
    n->mutatum     = scrinium_columna_textus(e, III, pn);
    n->assignatum  = scrinium_columna_textus(e, IV, pn);
    {
        chorda natura = scrinium_columna_textus(e, V, pn);

        n->consilii  = _chorda_est(natura, NATURA_CONSILII)
            && _chorda_est(n->genus, "quaestio");
        n->visio     = _chorda_est(natura, NATURA_VISIONIS)
            && _chorda_est(n->genus, "desideratum");
    }
    n->creatum  = scrinium_columna_textus(e, VI, pn);
    n->post     = ZEPHYRUM;
    scrinium_finire(e);
    n->apertus = !_status_finalis_est(t, n->genus, n->status, pn,
        &n->vitalis) && n->vitalis;
    n->derelictus = _chorda_est(n->status, "relictum")
        || _chorda_est(n->status, "relicta")
        || _chorda_est(n->status, "omissum")
        || _chorda_est(n->status, "abiectus");
    n->parens        = -I;
    n->filii_omnes   = ZEPHYRUM;
    n->filii_aperti  = ZEPHYRUM;
    n->dependentes   = ZEPHYRUM;
    n->fixus          = n->consilii
        || _chorda_est(n->assignatum, "fran")
        || _chorda_est(n->genus, GENUS_OPERIS)
        || _chorda_est(n->genus, GENUS_EXPEDITIONIS);
    n->classis        = PARATUM_NULLUM;
    n->causa.mensura  = ZEPHYRUM;
    n->causa.datum    = NIHIL;
    redde (s32)(xar_numerus(nodi) - I);
}

/* impedientia APERTA nodi i in aedificatorem nominare; reddit
 * numerum. relictum_out: impediens clausum DERELICTUM (titulus). */
interior i32
_parati_impedientia (
                  Xar* nodi,
                  Xar* margines,
                  s32  i,
    ChordaAedificator* aed,
               chorda* ultimum_clausum,
               chorda* ultimum_dies,
               chorda* relictum_out)
{
    i32 aperta = ZEPHYRUM;
    i32 m;

    per (m = ZEPHYRUM; m < xar_numerus(margines); m++)
    {
        ParatiMargo* g = (ParatiMargo*)xar_obtinere(margines, m);
        ParatiNodus* b;

        si (g == NIHIL || !g->impedit || g->a != i)
        {
            perge;
        }
        b = (ParatiNodus*)xar_obtinere(nodi, (i32)g->b);
        si (b == NIHIL || !b->vitalis)
        {
            perge;   /* genus sine vita numquam clauditur */
        }
        si (b->apertus)
        {
            si (aed != NIHIL)
            {
                chorda_aedificator_appendere_literis(aed,
                    aperta > ZEPHYRUM ? ", '" : "'");
                _titulum_decurtatum_appendere(aed, b->titulus);
                chorda_aedificator_appendere_literis(aed, "' (");
                chorda_aedificator_appendere_chorda(aed, b->genus);
                chorda_aedificator_appendere_literis(aed, ", ");
                chorda_aedificator_appendere_chorda(aed, b->status);
                chorda_aedificator_appendere_literis(aed, ")");
            }
            aperta++;
            perge;
        }
        si (b->derelictus && relictum_out != NIHIL)
        {
            *relictum_out = b->titulus;
        }
        si (ultimum_clausum != NIHIL)
        {
            *ultimum_clausum = b->titulus;
        }
        si (ultimum_dies != NIHIL)
        {
            *ultimum_dies = b->mutatum;
        }
    }
    redde aperta;
}

/* estne nodus i scopus ipse aut sub eo? (scopus -I = omnia) */
interior b32
_parati_in_scopo (
    Xar* nodi,
    s32  i,
    s32  scopus)
{
    i32 gradus;

    si (scopus < ZEPHYRUM)
    {
        redde VERUM;
    }
    per (gradus = ZEPHYRUM;
         gradus < PARATA_PROFUNDITAS && i >= ZEPHYRUM; gradus++)
    {
        ParatiNodus* n;

        si (i == scopus)
        {
            redde VERUM;
        }
        n = (ParatiNodus*)xar_obtinere(nodi, (i32)i);
        i = n != NIHIL ? n->parens : -I;
    }
    redde FALSUM;
}

/* graphum onerare et classes computare. scopus_id vacua = totum. */
interior Xar*
_parata_computare (
    Tabularium* t,
        chorda  scopus_id,
       Piscina* pn)
{
                   Xar* nodi;
                   Xar* margines;
    ScriniumEnuntiatum* e;
                   s32  scopus = -I;
                   i32  i;

    nodi      = xar_creare(pn, (i32)magnitudo(ParatiNodus));
    margines  = xar_creare(pn, (i32)magnitudo(ParatiMargo));
    si (nodi == NIHIL || margines == NIHIL)
    {
        redde NIHIL;
    }
    /* margines canonici vivi (solutum indicem membrorum purgat) */
    e = scrinium_praeparare(gesta_scrinium(t->mundus),
        "SELECT json_extract(n.datum, '$.verbum'), a.membrum,"
        " b.membrum FROM res n"
        " JOIN membra a ON a.res_id = n.res_id AND a.pars = 'a'"
        " JOIN membra b ON b.res_id = n.res_id AND b.pars = 'b'"
        " WHERE n.genus = 'nexus' AND n.status != 'solutum'"
        " AND json_extract(n.datum, '$.verbum') IN (?1, ?2, ?3)"
        " ORDER BY n.res_id");
    si (e != NIHIL)
    {
        scrinium_ligare_textum(e, I, _ch(VERBUM_IMPEDITUR));
        scrinium_ligare_textum(e, II, _ch(VERBUM_INTRA));
        scrinium_ligare_textum(e, III, _ch(VERBUM_SEQUITUR));
        dum (scrinium_gradi(e) == SCRINIUM_ORDO)
        {
            chorda verbum = scrinium_columna_textus(e, 0, pn);
               s32 a      = _parati_nodum(t, nodi,
                   scrinium_columna_textus(e, I, pn), pn);
               s32 b      = _parati_nodum(t, nodi,
                   scrinium_columna_textus(e, II, pn), pn);
            ParatiMargo* g;

            si (a < ZEPHYRUM || b < ZEPHYRUM || a == b)
            {
                perge;
            }
            g = (ParatiMargo*)xar_addere(margines);
            si (g == NIHIL)
            {
                perge;
            }
            g->a         = a;
            g->b         = b;
            g->impedit   = _chorda_est(verbum, VERBUM_IMPEDITUR);
            g->sequitur  = _chorda_est(verbum, VERBUM_SEQUITUR);
            /* FIXATIO: vinculum canonicum ambos fines in catenam
             * ponit - PRAETER 'intra' ad REGIONEM, quod locus est, non
             * planum (decretum 01M35650Z4). Olim hic omne vinculum
             * fixabat dum pes solus regionem excludebat: regula una,
             * sedes duae, altera omissa (2026-09-23) */
            {
                ParatiNodus* na = (ParatiNodus*)xar_obtinere(nodi,
                    (i32)a);
                ParatiNodus* nb = (ParatiNodus*)xar_obtinere(nodi,
                    (i32)b);
                b32 ad_regionem = !g->impedit && !g->sequitur
                    && nb != NIHIL
                    && _chorda_est(nb->genus, GENUS_REGIONIS);

                si (!ad_regionem && na != NIHIL && nb != NIHIL)
                {
                    na->fixus = VERUM;
                    nb->fixus = VERUM;
                }
            }
        }
        scrinium_finire(e);
    }
    /* opera omnia (etiam sine vinculis): opus labor est per se */
    e = scrinium_praeparare(gesta_scrinium(t->mundus),
        "SELECT res_id FROM res WHERE genus = ? ORDER BY res_id");
    si (e != NIHIL)
    {
        scrinium_ligare_textum(e, I, _ch(GENUS_OPERIS));
        dum (scrinium_gradi(e) == SCRINIUM_ORDO)
        {
            (vacuum)_parati_nodum(t, nodi,
                scrinium_columna_textus(e, 0, pn), pn);
        }
        scrinium_finire(e);
    }
    /* quaestiones CONSILII apertae (etiam solitariae): natura eas
     * in graphum ponit ut assignatio - catena colloquiorum */
    e = scrinium_praeparare(gesta_scrinium(t->mundus),
        "SELECT res_id FROM res WHERE genus = 'quaestio'"
        " AND json_extract(datum, '$.natura') = ?1 ORDER BY res_id");
    si (e != NIHIL)
    {
        scrinium_ligare_textum(e, I, _ch(NATURA_CONSILII));
        dum (scrinium_gradi(e) == SCRINIUM_ORDO)
        {
            (vacuum)_parati_nodum(t, nodi,
                scrinium_columna_textus(e, 0, pn), pn);
        }
        scrinium_finire(e);
    }
    /* res Frano EXPRESSE assignatae (etiam solitariae): assignatio
     * rem in catenam ponit ut vinculum - actus consultus, non
     * coniectura. Cursus vivus primus id docuit: quaestio Frano
     * assignata aberat quia vinculum canonicum nullum ferebat. */
    e = scrinium_praeparare(gesta_scrinium(t->mundus),
        "SELECT res_id FROM res"
        " WHERE json_extract(datum, '$.assignatum') = 'fran'"
        " ORDER BY res_id");
    si (e != NIHIL)
    {
        dum (scrinium_gradi(e) == SCRINIUM_ORDO)
        {
            (vacuum)_parati_nodum(t, nodi,
                scrinium_columna_textus(e, 0, pn), pn);
        }
        scrinium_finire(e);
    }
    /* arbor et dependentes */
    per (i = ZEPHYRUM; i < xar_numerus(margines); i++)
    {
        ParatiMargo* g  = (ParatiMargo*)xar_obtinere(margines, i);
        ParatiNodus* na;
        ParatiNodus* nb;

        si (g == NIHIL)
        {
            perge;
        }
        na = (ParatiNodus*)xar_obtinere(nodi, (i32)g->a);
        nb = (ParatiNodus*)xar_obtinere(nodi, (i32)g->b);
        si (na == NIHIL || nb == NIHIL)
        {
            perge;
        }
        si (g->sequitur)
        {
            perge;   /* ordo mollis - infra, post arborem */
        }
        si (g->impedit)
        {
            si (na->apertus)
            {
                nb->dependentes++;
            }
        }
        alioquin
        {
            si (na->parens < ZEPHYRUM)
            {
                na->parens = g->b;   /* parens PRIMUS valet */
            }
            si (na->vitalis)
            {
                nb->filii_omnes++;
                si (na->apertus)
                {
                    nb->filii_aperti++;
                }
            }
        }
    }
    /* ORDO MOLLIS 'sequitur' (a post b): gradus 'post' = longitudo
     * catenae maximae praedecessorum APERTORUM - ordinat intra
     * sectionem, numquam obstat. Iteratio ad fixum (catenae breves;
     * cyclus ad PARATA_PROFUNDITAS truncatur). */
    {
        i32 gradus;
        b32 mutatum = VERUM;

        per (gradus = ZEPHYRUM; mutatum && gradus < PARATA_PROFUNDITAS;
             gradus++)
        {
            mutatum = FALSUM;
            per (i = ZEPHYRUM; i < xar_numerus(margines); i++)
            {
                ParatiMargo* g = (ParatiMargo*)xar_obtinere(margines,
                    i);
                ParatiNodus* na;
                ParatiNodus* nb;

                si (g == NIHIL || !g->sequitur)
                {
                    perge;
                }
                na = (ParatiNodus*)xar_obtinere(nodi, (i32)g->a);
                nb = (ParatiNodus*)xar_obtinere(nodi, (i32)g->b);
                si (na == NIHIL || nb == NIHIL || !nb->apertus)
                {
                    perge;
                }
                si (na->post < nb->post + I)
                {
                    na->post  = nb->post + I;
                    mutatum   = VERUM;
                }
            }
        }
    }
    si (scopus_id.mensura > ZEPHYRUM)
    {
        scopus = _parati_nodum(t, nodi, scopus_id, pn);
    }
    /* classes */
    per (i = ZEPHYRUM; i < xar_numerus(nodi); i++)
    {
              ParatiNodus* n = (ParatiNodus*)xar_obtinere(nodi, i);
        ChordaAedificator* causa;
       ExpeditionisNumeri  nu_exp;
                   chorda  ultimum;
                   chorda  ultimum_dies;
                   chorda  relictum;
                      i32  aperta;
                      s32  p;
                      i32  gradus;

        /* numeri solum pro expeditione implentur; nulli alioquin */
        memset(&nu_exp, ZEPHYRUM, magnitudo(nu_exp));
        /* visio numquam parata (decretum 01M3565C2A): in nulla
         * classe - pagina regionis eam monstrat */
        si (   n == NIHIL || !n->apertus || n->visio
            || !_parati_in_scopo(nodi, (s32)i, scopus)
            || (n->filii_aperti > ZEPHYRUM
                && !_chorda_est(n->genus, GENUS_EXPEDITIONIS)))
        {
            /* expeditio filiis apertis NON celatur: opera promota se
             * ipsa monstrant, expeditio lineam N/M suam servat */
            perge;
        }
        /* COLLOCATA NON FIXA: in visu toto nulla classis (pes eas
         * numerat); in scopo regionis sectio propria - sessio
         * ordinandi eas videt et consulto promovet (quaestio, intra
         * propositum, impedimentum) */
        si (!n->fixus)
        {
            si (scopus >= ZEPHYRUM)
            {
                n->classis  = PARATUM_DORMIENS;
                n->causa    = _ch("collocatum, nullum vinculum plani -"
                    " quaestionem da, intra propositum pone, aut"
                    " impedimentum");
            }
            perge;
        }
        causa                 = chorda_aedificator_creare(pn, CCLVI);
        ultimum.mensura       = ZEPHYRUM;
        ultimum.datum         = NIHIL;
        ultimum_dies.mensura  = ZEPHYRUM;
        ultimum_dies.datum    = NIHIL;
        relictum.mensura      = ZEPHYRUM;
        relictum.datum        = NIHIL;
        chorda_aedificator_appendere_literis(causa,
            "impeditur a: ");
        aperta = _parati_impedientia(nodi, margines, (s32)i, causa,
            &ultimum, &ultimum_dies, &relictum);
        /* hereditas: parens impeditus filium impedit - OPUS et
         * PARCUM; quaestio numquam (semper colloqui potest, et saepe
         * ipsa impediens parentis est) */
        p = _chorda_est(n->genus, "quaestio") ? -I : n->parens;
        per (gradus = ZEPHYRUM;
             aperta == ZEPHYRUM && p >= ZEPHYRUM
             && gradus < PARATA_PROFUNDITAS; gradus++)
        {
            ParatiNodus* np = (ParatiNodus*)xar_obtinere(nodi,
                (i32)p);
            ChordaAedificator* heres = chorda_aedificator_creare(pn,
                CCLVI);

            si (np == NIHIL)
            {
                frange;
            }
            si (_parati_impedientia(nodi, margines, p, heres,
                    NIHIL, NIHIL, NIHIL) > ZEPHYRUM)
            {
                causa = chorda_aedificator_creare(pn, CCLVI);
                chorda_aedificator_appendere_literis(causa,
                    "parens '");
                _titulum_decurtatum_appendere(causa, np->titulus);
                chorda_aedificator_appendere_literis(causa,
                    "' impeditur a: ");
                chorda_aedificator_appendere_chorda(causa,
                    chorda_aedificator_finire(heres));
                aperta = I;
            }
            p = np->parens;
        }
        si (aperta > ZEPHYRUM)
        {
            n->classis  = PARATUM_IMPEDITUM;
            n->causa    = chorda_aedificator_finire(causa);
            perge;
        }
        si (n->consilii)
        {
            /* quaestio consilii: AD COLLOQUIUM, quidquid assignatum */
            n->classis = PARATUM_COLLOQUIO;
        }
        alioquin si (_chorda_est(n->assignatum, "fran"))
        {
            n->classis = PARATUM_HOMINI;
        }
        alioquin si (_chorda_est(n->genus, GENUS_EXPEDITIONIS))
        {
            /* expeditio: LABORI dum ordo laborem poscit (apertus aut
             * promotus cum opere aperto), deinde CLAUSURAE */
            nu_exp = _expeditionis_numeros(t, _statum_rei_legere(t,
                n->res_id, pn), pn);
            n->classis = nu_exp.aperti + nu_exp.promota > ZEPHYRUM
                ? PARATUM_LABORI : PARATUM_CLAUSURAE;
        }
        alioquin si (_chorda_est(n->genus, GENUS_OPERIS))
        {
            n->classis = PARATUM_LABORI;
        }
        alioquin si (n->filii_omnes > ZEPHYRUM)
        {
            n->classis = PARATUM_CLAUSURAE;
        }
        alioquin
        {
            n->classis = PARATUM_CONSILIO;
        }
        /* causa rei paratae: cur NUNC, quantum valet, ubi stat */
        causa = chorda_aedificator_creare(pn, CCLVI);
        si (n->classis == PARATUM_HOMINI)
        {
            chorda_aedificator_appendere_literis(causa,
                "assignatum fran");
        }
        si (_chorda_est(n->genus, GENUS_EXPEDITIONIS))
        {
            chorda_aedificator_appendere_chorda(causa,
                _expeditionis_summa(nu_exp, pn));
            si (n->classis == PARATUM_CLAUSURAE)
            {
                chorda_aedificator_appendere_literis(causa,
                    " - ordines omnes tractati: claude (expeditio"
                    " {actus: claudere})");
            }
        }
        alioquin si (n->classis == PARATUM_CLAUSURAE)
        {
            chorda_aedificator_appendere_literis(causa,
                "filii omnes clausi - proba exitum et claude, aut"
                " gradum proximum file");
        }
        si (ultimum.mensura > ZEPHYRUM)
        {
            si (chorda_aedificator_longitudo(causa) > ZEPHYRUM)
            {
                chorda_aedificator_appendere_literis(causa, "; ");
            }
            chorda_aedificator_appendere_literis(causa,
                "impedientia clausa (ultimum: '");
            _titulum_decurtatum_appendere(causa, ultimum);
            chorda_aedificator_appendere_literis(causa, "'");
            si (ultimum_dies.mensura >= X)
            {
                chorda dies = ultimum_dies;

                dies.mensura = X;   /* YYYY-MM-DD ex ISO */
                chorda_aedificator_appendere_literis(causa,
                    ", clausum ");
                chorda_aedificator_appendere_chorda(causa, dies);
            }
            chorda_aedificator_appendere_literis(causa, ")");
        }
        si (relictum.mensura > ZEPHYRUM)
        {
            chorda_aedificator_appendere_literis(causa,
                "; IMPEDIENS RELICTUM: '");
            _titulum_decurtatum_appendere(causa, relictum);
            chorda_aedificator_appendere_literis(causa,
                "' - recogita an res adhuc valeat");
        }
        si (n->dependentes > ZEPHYRUM)
        {
            character numeri[XXXII];

            sprintf(numeri, "%simpedit %d",
                chorda_aedificator_longitudo(causa) > ZEPHYRUM
                    ? "; " : "", (int)n->dependentes);
            chorda_aedificator_appendere_literis(causa, numeri);
        }
        /* ordo mollis: quem sequitur (praedecessor apertus primus) */
        per (gradus = ZEPHYRUM; gradus < xar_numerus(margines);
             gradus++)
        {
            ParatiMargo* g = (ParatiMargo*)xar_obtinere(margines,
                gradus);
            ParatiNodus* nb;

            si (g == NIHIL || !g->sequitur || g->a != (s32)i)
            {
                perge;
            }
            nb = (ParatiNodus*)xar_obtinere(nodi, (i32)g->b);
            si (nb == NIHIL || !nb->apertus)
            {
                perge;
            }
            chorda_aedificator_appendere_literis(causa,
                chorda_aedificator_longitudo(causa) > ZEPHYRUM
                    ? "; sequitur '" : "sequitur '");
            _titulum_decurtatum_appendere(causa, nb->titulus);
            chorda_aedificator_appendere_literis(causa, "'");
            frange;
        }
        si (n->parens >= ZEPHYRUM)
        {
            ParatiNodus* np = (ParatiNodus*)xar_obtinere(nodi,
                (i32)n->parens);

            si (np != NIHIL)
            {
                chorda_aedificator_appendere_literis(causa,
                    chorda_aedificator_longitudo(causa) > ZEPHYRUM
                        ? "; intra '" : "intra '");
                _titulum_decurtatum_appendere(causa, np->titulus);
                chorda_aedificator_appendere_literis(causa, "'");
            }
        }
        n->causa = chorda_aedificator_finire(causa);
    }
    redde nodi;
}

/* CLAVIS ORDINIS sectionis: 'post' ascendens (ordo mollis
 * 'sequitur': quod alterum sequitur post illud), deinde dependentes
 * descendentes (potentia), deinde res_id ascendens (creatio) -
 * determinatus sine horologio. Negativum = a ante b. */
interior s32
_parati_ordinem_conferre (
    constans ParatiNodus* a,
    constans ParatiNodus* b)
{
    si (a->post != b->post)
    {
        redde a->post < b->post ? -I : I;
    }
    si (a->dependentes != b->dependentes)
    {
        redde a->dependentes > b->dependentes ? -I : I;
    }
    redde chorda_comparare(a->res_id, b->res_id);
}

/* AETAS ordinis: 'natus YYYY-MM-DD, tactus YYYY-MM-DD' - ut lector
 * 'vetus an recens' sine apertione iudicet (relatio cotidiana:
 * iudicium lectori, evidentia in ordine) */
interior vacuum
_aetatem_appendere (
       ChordaAedificator* aed,
    constans ParatiNodus* n)
{
    chorda natus   = n->creatum;
    chorda tactus  = n->mutatum;

    si (natus.mensura < X)
    {
        redde;
    }
    natus.mensura = X;
    chorda_aedificator_appendere_literis(aed, "  [natus ");
    chorda_aedificator_appendere_chorda(aed, natus);
    si (tactus.mensura >= X)
    {
        tactus.mensura = X;
        chorda_aedificator_appendere_literis(aed, ", tactus ");
        chorda_aedificator_appendere_chorda(aed, tactus);
    }
    chorda_aedificator_appendere_literis(aed, "]");
}

/* sectionem classis reddere: ordo determinatus (dependentes
 * descendentes, deinde res_id), tectum cum residuo NUMERATO.
 * forma_tabulae = markdown tabulae.md (sine res_id). Reddit numerum
 * rerum classis. */
interior i32
_parata_sectionem (
                  Xar* nodi,
    ChordaAedificator* aed,
        ParatiClassis  classis,
   constans character* titulus,
                  i32  tectum,
                  b32  forma_tabulae,
                  b32  vacuae_omissae,
                  b32  cum_aetate)
{
                     i32  numerus = ZEPHYRUM;
                     i32  scripta = ZEPHYRUM;
                     i32  i;
    constans ParatiNodus* ultimus  = NIHIL;

    per (i = ZEPHYRUM; i < xar_numerus(nodi); i++)
    {
        ParatiNodus* n = (ParatiNodus*)xar_obtinere(nodi, i);

        si (n != NIHIL && n->classis == classis)
        {
            numerus++;
        }
    }
    /* tabula.md et sectio filiorum: classis vacua omittitur;
     * instrumentum parata eam cum '(0)' scribit - lector tunc scit
     * classem probatam esse, non omissam */
    si (numerus == ZEPHYRUM && (forma_tabulae || vacuae_omissae))
    {
        redde ZEPHYRUM;
    }
    {
        character caput[CXXVIII];

        sprintf(caput, forma_tabulae ? "\n### %s (%d)\n"
            : "\n%s (%d):", titulus, (int)numerus);
        chorda_aedificator_appendere_literis(aed, caput);
    }
    /* selectio repetita minimi sequentis: n parvum, ordo stabilis */
    dum (scripta < numerus && scripta < tectum)
    {
        ParatiNodus* optimus = NIHIL;

        per (i = ZEPHYRUM; i < xar_numerus(nodi); i++)
        {
            ParatiNodus* n = (ParatiNodus*)xar_obtinere(nodi, i);

            si (n == NIHIL || n->classis != classis)
            {
                perge;
            }
            /* stricte post ultimum scriptum, minimus inter reliquos */
            si (   ultimus                              != NIHIL
                && _parati_ordinem_conferre(n, ultimus) <= ZEPHYRUM)
            {
                perge;
            }
            si (   optimus == NIHIL
                || _parati_ordinem_conferre(n, optimus) < ZEPHYRUM)
            {
                optimus = n;
            }
        }
        si (optimus == NIHIL)
        {
            frange;
        }
        ultimus = optimus;
        si (forma_tabulae)
        {
            chorda_aedificator_appendere_literis(aed, "- [");
        }
        alioquin
        {
            chorda_aedificator_appendere_literis(aed, "\n  ");
            chorda_aedificator_appendere_chorda(aed,
                optimus->res_id);
            chorda_aedificator_appendere_literis(aed, "  ");
        }
        chorda_aedificator_appendere_chorda(aed, optimus->genus);
        chorda_aedificator_appendere_literis(aed, "/");
        chorda_aedificator_appendere_chorda(aed, optimus->status);
        chorda_aedificator_appendere_literis(aed,
            forma_tabulae ? "] " : "  ");
        _titulum_decurtatum_appendere(aed, optimus->titulus);
        si (optimus->causa.mensura > ZEPHYRUM)
        {
            chorda_aedificator_appendere_literis(aed, "  - ");
            chorda_aedificator_appendere_chorda(aed,
                optimus->causa);
        }
        si (cum_aetate)
        {
            _aetatem_appendere(aed, optimus);
        }
        si (forma_tabulae)
        {
            chorda_aedificator_appendere_literis(aed, "\n");
        }
        scripta++;
    }
    si (numerus > scripta)
    {
        character residuum[LXIV];

        sprintf(residuum, forma_tabulae ? "- (et alia %d)\n"
            : "\n  (et alia %d)", (int)(numerus - scripta));
        chorda_aedificator_appendere_literis(aed, residuum);
    }
    redde numerus;
}

/* parca aperta SINE vinculo canonico vivo et sine assignatione:
 * 'visa, non fixa' */
interior s64
_parca_visa_numerare (
    Tabularium* t,
        chorda  res_id)
{
    /* COLLOCATIO NON FIXAT (decretum 01M35650Z4): 'intra' cuius
     * parens (pars b) REGIO est locus est, non planum - parcum in
     * regione sine quaestione, sine impedimento, sine filio adhuc
     * 'visum, non fixum'. Aliter collocatio LXII parcorum numerum
     * ad nihil pelleret nullo parco fixo. */
    ScriniumEnuntiatum* e = scrinium_praeparare(
        gesta_scrinium(t->mundus),
        "SELECT COUNT(*) FROM res p WHERE p.genus = 'parcum'"
        " AND p.status IN ('parcatum', 'tractum')"
        " AND COALESCE(json_extract(p.datum, '$.assignatum'), '')"
        " != 'fran'"
        " AND NOT EXISTS (SELECT 1 FROM res n"
        "   JOIN membra m ON m.res_id = n.res_id"
        "   WHERE n.genus = 'nexus' AND n.status != 'solutum'"
        "   AND json_extract(n.datum, '$.verbum') IN (?1, ?2)"
        "   AND m.membrum = p.res_id"
        "   AND NOT (json_extract(n.datum, '$.verbum') = ?2"
        "     AND m.pars = 'a'"
        "     AND EXISTS (SELECT 1 FROM membra mb"
        "       JOIN res rb ON rb.res_id = mb.membrum"
        "       WHERE mb.res_id = n.res_id AND mb.pars = 'b'"
        "       AND rb.genus = ?3)))"
        " AND (?4 = '' OR p.res_id = ?4)");
    s64 numerus = (s64)ZEPHYRUM;

    si (e == NIHIL)
    {
        redde numerus;
    }
    scrinium_ligare_textum(e, I, _ch(VERBUM_IMPEDITUR));
    scrinium_ligare_textum(e, II, _ch(VERBUM_INTRA));
    scrinium_ligare_textum(e, III, _ch(GENUS_REGIONIS));
    scrinium_ligare_textum(e, IV, res_id.mensura > ZEPHYRUM
        ? res_id : _ch(""));
    si (scrinium_gradi(e) == SCRINIUM_ORDO)
    {
        numerus = scrinium_columna_numerus(e, 0);
    }
    scrinium_finire(e);
    redde numerus;
}

/* visum totum reddere (instrumentum et tabula.md communiter) */
interior vacuum
_parata_reddere (
           Tabularium* t,
    ChordaAedificator* aed,
               chorda  scopus_id,
                  i32  tectum,
                  b32  forma_tabulae,
                  b32  breviarium_est,
              Piscina* pn)
{
    Xar* nodi   = _parata_computare(t, scopus_id, pn);
    b32  aetas  = !forma_tabulae && !breviarium_est;

    si (nodi == NIHIL)
    {
        redde;
    }
    si (breviarium_est)
    {
        /* FORMA BREVIS (relatio cotidiana): numeri sex in capite,
         * deinde summi tres per sectionem - sine aetate */
              i32 classes[VIII];
              i32 i;
        character linea[CCLVI];

        per (i = ZEPHYRUM; i < VIII; i++)
        {
            classes[i] = ZEPHYRUM;
        }
        per (i = ZEPHYRUM; i < xar_numerus(nodi); i++)
        {
            ParatiNodus* n = (ParatiNodus*)xar_obtinere(nodi, i);

            si (n != NIHIL && (i32)n->classis < VIII)
            {
                classes[(i32)n->classis]++;
            }
        }
        sprintf(linea, "\nad laborem %d · ad consilium %d · ad"
            " clausuram %d · exspectant Franum %d · ad colloquium %d"
            " · impedita %d",
            (int)classes[PARATUM_LABORI],
            (int)classes[PARATUM_CONSILIO],
            (int)classes[PARATUM_CLAUSURAE],
            (int)classes[PARATUM_HOMINI],
            (int)classes[PARATUM_COLLOQUIO],
            (int)classes[PARATUM_IMPEDITUM]);
        chorda_aedificator_appendere_literis(aed, linea);
        tectum = III;
    }
    (vacuum)_parata_sectionem(nodi, aed, PARATUM_LABORI,
        "AD LABOREM", tectum, forma_tabulae, FALSUM, aetas);
    (vacuum)_parata_sectionem(nodi, aed, PARATUM_CONSILIO,
        "AD CONSILIUM", tectum, forma_tabulae, FALSUM, aetas);
    (vacuum)_parata_sectionem(nodi, aed, PARATUM_CLAUSURAE,
        "AD CLAUSURAM", tectum, forma_tabulae, FALSUM, aetas);
    (vacuum)_parata_sectionem(nodi, aed, PARATUM_HOMINI,
        "EXSPECTANT FRANUM", tectum, forma_tabulae, FALSUM, aetas);
    (vacuum)_parata_sectionem(nodi, aed, PARATUM_COLLOQUIO,
        "AD COLLOQUIUM", tectum, forma_tabulae, FALSUM, aetas);
    (vacuum)_parata_sectionem(nodi, aed, PARATUM_IMPEDITUM,
        "IMPEDITA", tectum, forma_tabulae, FALSUM, aetas);
    si (scopus_id.mensura > ZEPHYRUM)
    {
        (vacuum)_parata_sectionem(nodi, aed, PARATUM_DORMIENS,
            "VISA, NON FIXA (in hac regione)", tectum, forma_tabulae,
            FALSUM, aetas);
    }
    /* VISA, NON FIXA: parca aperta sine vinculo canonico ullo -
     * visui invisibilia (extra graphum) sed numquam TACITE.
     * Fixatio = positio consulta (intra / impeditur-a / natura /
     * assignatum). Scopo dato non pertinet (parcum extra graphum
     * sub nullo stat). */
    si (scopus_id.mensura == ZEPHYRUM)
    {
        s64 visa = _parca_visa_numerare(t, _ch(""));

        si (visa > (s64)ZEPHYRUM)
        {
            character linea[CXCII];

            sprintf(linea, forma_tabulae
                ? "\nparca visa, non fixa: %d (aperta, sine vinculo"
                  " plani - fixa intra propositum aut impedita a"
                  " quaestione fiunt; regio locus est, non planum)\n"
                : "\nparca visa, non fixa: %d (aperta, sine vinculo"
                  " plani - fixa intra propositum aut impedita a"
                  " quaestione fiunt; regio locus est, non planum)",
                (int)visa);
            chorda_aedificator_appendere_literis(aed, linea);
        }
        /* ALIA collocata non fixa (desiderata, quaestiones...): res
         * in regione posita sed nullo vinculo plani - numquam TACITE.
         * Parca supra numerata (etiam extra graphum); hic genera
         * cetera, per genus. Desiderata solitaria (sine regione) non
         * numerantur: basis scientiae sunt, non catena. */
        {
            i32 desiderata   = ZEPHYRUM;
            i32 quaestiones  = ZEPHYRUM;
            i32 cetera       = ZEPHYRUM;
            i32 k;

            per (k = ZEPHYRUM; k < xar_numerus(nodi); k++)
            {
                ParatiNodus* n = (ParatiNodus*)xar_obtinere(nodi, k);

                si (   n == NIHIL || !n->apertus || n->fixus
                    || n->visio || _chorda_est(n->genus, "parcum"))
                {
                    perge;
                }
                si (_chorda_est(n->genus, "desideratum"))
                {
                    desiderata++;
                }
                alioquin si (_chorda_est(n->genus, "quaestio"))
                {
                    quaestiones++;
                }
                alioquin
                {
                    cetera++;
                }
            }
            si (desiderata + quaestiones + cetera > ZEPHYRUM)
            {
                character linea[CXCII];

                sprintf(linea, "%salia in regionibus collocata, non"
                    " fixa: desiderata %d · quaestiones %d · cetera %d"
                    "%s", forma_tabulae ? "" : "\n", (int)desiderata,
                    (int)quaestiones, (int)cetera,
                    forma_tabulae ? "\n" : "");
                chorda_aedificator_appendere_literis(aed, linea);
            }
        }
    }
}

interior vacuum
_tab_parata (
    Tabularium* t,
       Piscina* pn,
     JsonValor* argumenta,
     JsonValor* id,
          FILE* effusio)
{
               chorda intra    = _arg(argumenta, "intra");
               chorda quantum  = _arg(argumenta, "quantum");
                  b32 breviarium_est   = _chorda_est(
                      _arg(argumenta, "breviter"), "verum");
               chorda  scopus_id;
    ChordaAedificator* aed       = chorda_aedificator_creare(pn,
        4096);
                  i32 tectum    = PARATA_TECTUM_ORDINARIUM;

    scopus_id.mensura  = ZEPHYRUM;
    scopus_id.datum    = NIHIL;
    si (quantum.mensura > ZEPHYRUM)
    {
        i32 q = ZEPHYRUM;
        i32 k;

        per (k = ZEPHYRUM; k < quantum.mensura; k++)
        {
            si (   quantum.datum[k] < (i8)'0'
                || quantum.datum[k] > (i8)'9')
            {
                q = ZEPHYRUM;
                frange;
            }
            q = q * X + (i32)(quantum.datum[k] - (i8)'0');
        }
        si (q > ZEPHYRUM && q <= CC)
        {
            tectum = q;
        }
    }
    chorda_aedificator_appendere_literis(aed, "PARATA");
    si (intra.mensura > ZEPHYRUM)
    {
        b32 ambiguum = FALSUM;

        scopus_id = _res_solvere(t, intra, pn, &ambiguum);
        si (ambiguum)
        {
            ChordaAedificator* q = chorda_aedificator_creare(pn,
                CCLVI);

            chorda_aedificator_appendere_literis(q, "intra: ");
            _candidatos_appendere(t, q, intra, pn);
            _textum_respondere(t, pn, effusio, id,
                chorda_aedificator_finire(q), VERUM);
            redde;
        }
        si (scopus_id.mensura == ZEPHYRUM)
        {
            _textum_respondere(t, pn, effusio, id,
                _ch("intra: res ignota (id, fragmentum inambiguum,"
                    " aut titulus exactus) - omitte 'intra' pro"
                    " tabulario toto"), VERUM);
            redde;
        }
        chorda_aedificator_appendere_literis(aed, " intra '");
        chorda_aedificator_appendere_chorda(aed,
            _titulus_membri(t, scopus_id, pn));
        chorda_aedificator_appendere_literis(aed, "'");
    }
    chorda_aedificator_appendere_literis(aed,
        " - derivata ex grapho (impeditur-a, intra); res extra"
        " graphum non intrant");
    _parata_reddere(t, aed, scopus_id, tectum, FALSUM, breviarium_est,
        pn);
    _textum_respondere(t, pn, effusio, id,
        chorda_aedificator_finire(aed), FALSUM);
}


/* ==================================================
 * tabula.md - proiectio status legibilis (K1.1)
 *
 * Plicatura in textum: res APERTAE per genus, decreta, nexus.
 * CONTENT-DETERMINISTICA (caput = seq + creatum eventi ultimi,
 * SINE horologio - plagula mutatur solum cum acta mutantur, diffs
 * git honestae manent). Clausa/relicta/impleta OMISSA: tabula =
 * nunc, historia = quaestiones.
 * ================================================== */

/* sectionem generis appendere: ordines status/titulus/tags */
interior vacuum
_tabulae_sectionem (
            Tabularium* t,
     ChordaAedificator* aed,
    constans character* genus,
    constans character* titulus_sectionis,
                   b32  cum_statu,
               Piscina* pn)
{
    ScriniumEnuntiatum* e = scrinium_praeparare(
        gesta_scrinium(t->mundus),
        "SELECT titulus, status, datum FROM res WHERE genus = ?"
        " ORDER BY status, titulus");
    b32 caput_scriptum = FALSUM;

    si (e == NIHIL)
    {
        redde;
    }
    scrinium_ligare_textum(e, I, _ch(genus));
    dum (scrinium_gradi(e) == SCRINIUM_ORDO)
    {
        chorda titulus  = scrinium_columna_textus(e, 0, pn);
        chorda status   = scrinium_columna_textus(e, I, pn);
        chorda datum    = scrinium_columna_textus(e, II, pn);

        /* status FINALIS ex machina generis (olim index manu
         * scriptus 'clausum/relictum/impletum' - 'perfectum' et
         * 'omissum' operis nesciebat, opera perfecta APERTA
         * manebant in tabula) */
        si (_status_finalis_est(t, _ch(genus), status, pn, NIHIL))
        {
            perge;
        }
        si (!caput_scriptum)
        {
            chorda_aedificator_appendere_literis(aed, "\n## ");
            chorda_aedificator_appendere_literis(aed,
                titulus_sectionis);
            chorda_aedificator_appendere_literis(aed, "\n\n");
            caput_scriptum = VERUM;
        }
        chorda_aedificator_appendere_literis(aed, "- ");
        si (cum_statu && status.mensura > ZEPHYRUM)
        {
            chorda_aedificator_appendere_literis(aed, "[");
            chorda_aedificator_appendere_chorda(aed, status);
            chorda_aedificator_appendere_literis(aed, "] ");
        }
        chorda_aedificator_appendere_chorda(aed, titulus);
        /* tags ex dato */
        {
            JsonResultus r = json_legere(datum, pn);

            si (r.successus && json_est_objectum(r.radix))
            {
                JsonValor* tags = json_objectum_capere(r.radix,
                    "tags");

                si (   tags != NIHIL && json_est_tabulatum(tags)
                    && json_tabulatum_numerus(tags) > ZEPHYRUM)
                {
                    i32 i;

                    chorda_aedificator_appendere_literis(aed,
                        "  `");
                    per (i = ZEPHYRUM;
                         i < json_tabulatum_numerus(tags); i++)
                    {
                        JsonValor* tg = json_tabulatum_obtinere(
                            tags, i);

                        si (tg == NIHIL || !json_est_chorda(tg))
                        {
                            perge;
                        }
                        si (i > ZEPHYRUM)
                        {
                            chorda_aedificator_appendere_literis(
                                aed, " ");
                        }
                        chorda_aedificator_appendere_chorda(aed,
                            json_ad_chorda(tg));
                    }
                    chorda_aedificator_appendere_literis(aed, "`");
                }
            }
        }
        chorda_aedificator_appendere_literis(aed, "\n");
    }
    scrinium_finire(e);
}

/* sectio processuum (K3): instantiae non-terminatae cum cursu
 * graduum - defectae VISIBILES manent (attentionem petunt) */
interior vacuum
_tabulae_processus (
           Tabularium* t,
    ChordaAedificator* aed,
              Piscina* pn)
{
    ScriniumEnuntiatum* e = scrinium_praeparare(
        gesta_scrinium(t->mundus),
        "SELECT r.res_id, r.genus, r.status, r.datum FROM res r"
        " JOIN genera g ON g.titulus = r.genus"
        " WHERE r.status NOT IN ('perfectus','omissus')"
        " AND g.datum LIKE '%\"species\":\"processus\"%'"
        " ORDER BY r.genus, r.res_id");
    b32 caput_scriptum = FALSUM;

    si (e == NIHIL)
    {
        redde;
    }
    dum (scrinium_gradi(e) == SCRINIUM_ORDO)
    {
        chorda genus   = scrinium_columna_textus(e, I, pn);
        chorda status  = scrinium_columna_textus(e, II, pn);
        chorda datum   = scrinium_columna_textus(e, III, pn);

        si (!caput_scriptum)
        {
            chorda_aedificator_appendere_literis(aed,
                "\n## PROCESSUS\n\n");
            caput_scriptum = VERUM;
        }
        chorda_aedificator_appendere_literis(aed, "- [");
        chorda_aedificator_appendere_chorda(aed, status);
        chorda_aedificator_appendere_literis(aed, "] ");
        chorda_aedificator_appendere_chorda(aed, genus);
        {
            JsonResultus  r = json_legere(datum, pn);
               JsonValor* cursus = (r.successus
                   && json_est_objectum(r.radix))
                   ? json_objectum_capere(r.radix, "cursus")
                   : NIHIL;

            si (cursus != NIHIL && json_est_objectum(cursus))
            {
                JsonObjectumIterator iter =
                    json_objectum_iterator(cursus);
                   chorda  k;
                JsonValor* v;
                      b32  primus = VERUM;

                chorda_aedificator_appendere_literis(aed, "  (");
                dum (json_objectum_iterator_proxima(&iter, &k,
                    &v))
                {
                    si (!primus)
                    {
                        chorda_aedificator_appendere_literis(aed,
                            "; ");
                    }
                    primus = FALSUM;
                    chorda_aedificator_appendere_chorda(aed, k);
                    chorda_aedificator_appendere_literis(aed,
                        " ");
                    si (v != NIHIL && json_est_chorda(v))
                    {
                        chorda_aedificator_appendere_chorda(aed,
                            json_ad_chorda(v));
                    }
                }
                chorda_aedificator_appendere_literis(aed, ")");
            }
        }
        chorda_aedificator_appendere_literis(aed, "\n");
    }
    scrinium_finire(e);
}

/* prototypum (definitio post _tab_agere) */
interior s64
_rami_eventa (
    Tabularium* t,
        chorda  ramus_id,
       Piscina* pn);

/* sectio RAMI tabulae (K4): rami ACTIVI soli - lineae temporis
 * apertae quas sessio sequens videre debet (fusi/abiecti = annales,
 * enumerare eos refert) */
interior vacuum
_tabulae_rami (
           Tabularium* t,
    ChordaAedificator* aed,
              Piscina* pn)
{
          Xar* rami            = gesta_ramos_enumerare(t->mundus, pn);
          b32  caput_scriptum  = FALSUM;
    character  numeri[LXIV];
          i32  i;

    si (rami == NIHIL)
    {
        redde;
    }
    per (i = ZEPHYRUM; i < xar_numerus(rami); i++)
    {
        GestaRamusOrdo* o = (GestaRamusOrdo*)xar_obtinere(rami, i);

        si (o == NIHIL || !_chorda_est(o->status, "activus"))
        {
            perge;
        }
        si (!caput_scriptum)
        {
            chorda_aedificator_appendere_literis(aed,
                "\n## RAMI\n\n");
            caput_scriptum = VERUM;
        }
        chorda_aedificator_appendere_literis(aed, "- ");
        chorda_aedificator_appendere_chorda(aed, o->titulus);
        sprintf(numeri, "  punctum %d  eventa %d",
            (int)o->punctum,
            (int)_rami_eventa(t, o->res_id, pn));
        chorda_aedificator_appendere_literis(aed, numeri);
        chorda_aedificator_appendere_literis(aed, "\n");
    }
}

interior vacuum
_tabulam_scribere (
    Tabularium* t,
       Piscina* pn)
{
    ChordaAedificator* aed;
    FILE* pl;
    chorda textus;

    si (t->via_tabulae == NIHIL || t->mundus == NIHIL)
    {
        redde;
    }
    aed = chorda_aedificator_creare(pn, 8192);
    si (aed == NIHIL)
    {
        redde;
    }
    chorda_aedificator_appendere_literis(aed,
        "# TABULA (proiectio tabularii - GENERATUM, noli manu"
        " edere)\n\n");
    /* caput deterministicum: seq + creatum ultimi eventi */
    {
        ScriniumEnuntiatum* e = scrinium_praeparare(
            gesta_scrinium(t->mundus),
            "SELECT seq, creatum FROM tessellae ORDER BY seq DESC"
            " LIMIT 1");

        si (e != NIHIL)
        {
            si (scrinium_gradi(e) == SCRINIUM_ORDO)
            {
                character numeri[XXXII];

                sprintf(numeri, "seq %d",
                    (int)scrinium_columna_numerus(e, 0));
                chorda_aedificator_appendere_literis(aed, numeri);
                chorda_aedificator_appendere_literis(aed, " - ");
                chorda_aedificator_appendere_chorda(aed,
                    scrinium_columna_textus(e, I, pn));
                chorda_aedificator_appendere_literis(aed, "\n");
            }
            scrinium_finire(e);
        }
    }
    /* PARATA prima: quid NUNC agi potest, et quid Franum exspectat
     * (forma tabulae: classes vacuae omittuntur, tectum X) */
    {
        chorda scopus_nullus;

        scopus_nullus.mensura  = ZEPHYRUM;
        scopus_nullus.datum    = NIHIL;
        chorda_aedificator_appendere_literis(aed, "\n## PARATA\n");
        _parata_reddere(t, aed, scopus_nullus, X, VERUM, FALSUM, pn);
    }
    /* MAPPA post PARATA: ubi res habitant (mappa III) */
    _tabulae_mappam(t, aed, pn);
    _tabulae_sectionem(t, aed, "quaestio", "QUAESTIONES", VERUM,
        pn);
    _tabulae_sectionem(t, aed, "parcum", "PARCA", VERUM, pn);
    _tabulae_sectionem(t, aed, "desideratum", "DESIDERATA", FALSUM,
        pn);
    _tabulae_sectionem(t, aed, "decretum", "DECRETA", FALSUM, pn);
    /* K3: opera aperta (actionabilia) + instantiae processuum */
    _tabulae_sectionem(t, aed, "opus", "OPERA", VERUM, pn);
    _tabulae_processus(t, aed, pn);
    _tabulae_rami(t, aed, pn);
    /* nexus (vincula = res nexus-speciei per indicem membra; K2
     * cutover). Soluta sponte absunt - plicatura membra eorum
     * ordines purgat. Bi-partia cum verbo = forma sagittae; alia
     * = index crudus (parcum 'multi-partium redditio'). */
    {
        ScriniumEnuntiatum* e = scrinium_praeparare(
            gesta_scrinium(t->mundus),
            "SELECT DISTINCT res_id FROM membra ORDER BY res_id");
        b32 caput_scriptum = FALSUM;

        si (e != NIHIL)
        {
            dum (scrinium_gradi(e) == SCRINIUM_ORDO)
            {
                chorda vinculum = scrinium_columna_textus(e, 0,
                    pn);
                chorda d = gesta_res_datum(t->mundus,
                    _litterae(pn, vinculum), pn);
                JsonResultus  r;
                   JsonValor* membra   = NIHIL;
                   JsonValor* verbum   = NIHIL;
                   JsonValor* acies_a  = NIHIL;
                   JsonValor* acies_b  = NIHIL;

                si (d.mensura > ZEPHYRUM)
                {
                    r = json_legere(d, pn);
                    si (r.successus && json_est_objectum(r.radix))
                    {
                        membra = json_objectum_capere(r.radix,
                            "membra");
                        verbum = json_objectum_capere(r.radix,
                            "verbum");
                    }
                }
                si (membra != NIHIL && json_est_objectum(membra))
                {
                    acies_a = json_objectum_capere(membra, "a");
                    acies_b = json_objectum_capere(membra, "b");
                }
                si (!caput_scriptum)
                {
                    chorda_aedificator_appendere_literis(aed,
                        "\n## NEXUS\n\n");
                    caput_scriptum = VERUM;
                }
                chorda_aedificator_appendere_literis(aed, "- ");
                si (   verbum != NIHIL && json_est_chorda(verbum)
                    && acies_a != NIHIL
                    && json_est_tabulatum(acies_a)
                    && json_tabulatum_numerus(acies_a) == I
                    && acies_b != NIHIL
                    && json_est_tabulatum(acies_b)
                    && json_tabulatum_numerus(acies_b) == I)
                {
                    chorda_aedificator_appendere_chorda(aed,
                        _titulus_membri(t, json_ad_chorda(
                            json_tabulatum_obtinere(acies_a,
                                ZEPHYRUM)), pn));
                    chorda_aedificator_appendere_literis(aed,
                        " --");
                    chorda_aedificator_appendere_chorda(aed,
                        json_ad_chorda(verbum));
                    chorda_aedificator_appendere_literis(aed,
                        "--> ");
                    chorda_aedificator_appendere_chorda(aed,
                        _titulus_membri(t, json_ad_chorda(
                            json_tabulatum_obtinere(acies_b,
                                ZEPHYRUM)), pn));
                }
                alioquin
                {
                    /* forma indicis: vinculum + partes */
                    chorda_aedificator_appendere_chorda(aed,
                        vinculum);
                    si (   membra != NIHIL
                        && json_est_objectum(membra))
                    {
                        JsonObjectumIterator iter =
                            json_objectum_iterator(membra);
                           chorda  k;
                        JsonValor* v;

                        chorda_aedificator_appendere_literis(aed,
                            ":");
                        dum (json_objectum_iterator_proxima(&iter,
                            &k, &v))
                        {
                            i32 j;

                            si (   v == NIHIL
                                || !json_est_tabulatum(v))
                            {
                                perge;
                            }
                            per (j = ZEPHYRUM;
                                 j < json_tabulatum_numerus(v);
                                 j++)
                            {
                                chorda_aedificator_appendere_literis(
                                    aed, " ");
                                chorda_aedificator_appendere_chorda(
                                    aed, k);
                                chorda_aedificator_appendere_literis(
                                    aed, "=");
                                chorda_aedificator_appendere_chorda(
                                    aed, _titulus_membri(t,
                                        json_ad_chorda(
                                            json_tabulatum_obtinere(
                                                v, j)), pn));
                            }
                        }
                    }
                }
                chorda_aedificator_appendere_literis(aed, "\n");
            }
            scrinium_finire(e);
        }
    }
    textus  = chorda_aedificator_finire(aed);
    pl      = lectiones_fopen(t->via_tabulae, "wb");
    si (pl == NIHIL)
    {
        redde;
    }
    si (textus.mensura > ZEPHYRUM)
    {
        (vacuum)fwrite(textus.datum, I,
            (memoriae_index)textus.mensura, pl);
    }
    fclose(pl);
}


/* ==================================================
 * entitates: proiectio una-plagula-per-rem (GENERATUM per tag -
 * archivum planum legibile ex quovis editore/instrumento quod
 * folders navigat). Spec: project-specs/gesta-entitates-spec.md.
 * ================================================== */

/* titulum in slug URL-aptum vertere: minusculae ASCII, quisque
 * cursus non-[a-z0-9] fit lineola una, lineolae extremae
 * praecisae, ad XL octetos truncatum (sine lineola pendente post
 * truncationem). Titulus vacuus/sine-alnum -> "sine-titulo" */
interior chorda
_titulum_ad_slug (
     chorda  titulus,
    Piscina* pn)
{
    ChordaAedificator* aed  = chorda_aedificator_creare(pn, LXIV);
    b32 lineola_pendens     = FALSUM;   /* an ultimum emissum fuit '-' */
    b32 aliquid             = FALSUM;           /* an character alphanumericus emissus */
    i32 emissa              = ZEPHYRUM;          /* longitudo currens */
    i32 i;
    character unum[II];

    unum[I] = '\0';
    per (i = ZEPHYRUM; i < titulus.mensura && emissa < XL; i++)
    {
        i8 c = titulus.datum[i];

        si (c >= (i8)'A' && c <= (i8)'Z')
        {
            c = (i8)(c + (i8)('a' - 'A'));
        }
        si (   (c >= (i8)'a' && c <= (i8)'z')
            || (c >= (i8)'0' && c <= (i8)'9'))
        {
            /* lineola pendens + alnum = duo octeti hoc gradu -
             * capacitas ANTE quamque appositionem probanda (non
             * semel per gradum solum) ne emissa summam XL superet */
            b32 lineola_hic  = lineola_pendens && aliquid;
            i32 necessaria   = lineola_hic ? II : I;

            si (emissa + necessaria > XL)
            {
                frange;   /* nulla capacitas - slug hic terminatur */
            }
            si (lineola_hic)
            {
                chorda_aedificator_appendere_literis(aed, "-");
                emissa++;
                lineola_pendens = FALSUM;
            }
            unum[0] = (character)c;
            chorda_aedificator_appendere_literis(aed, unum);
            emissa++;
            aliquid = VERUM;
        }
        alioquin
        {
            lineola_pendens = VERUM;   /* mora - lineolam solum si sequitur alnum */
        }
    }
    si (!aliquid)
    {
        redde _ch("sine-titulo");
    }
    redde chorda_aedificator_finire(aed);
}

/* "<genus>-<slug>-<res_id>.md" */
interior chorda
_entitatem_nomen_plagulae (
                chorda  genus,
                chorda  slug,
    constans character* res_id,
               Piscina* pn)
{
    ChordaAedificator* aed = chorda_aedificator_creare(pn, LXIV);

    chorda_aedificator_appendere_chorda(aed, genus);
    chorda_aedificator_appendere_literis(aed, "-");
    chorda_aedificator_appendere_chorda(aed, slug);
    chorda_aedificator_appendere_literis(aed, "-");
    chorda_aedificator_appendere_literis(aed, res_id);
    chorda_aedificator_appendere_literis(aed, ".md");
    redde chorda_aedificator_finire(aed);
}


/* ==================================================
 * auxilia entitatum (via.h/filum.h/iter_directoria.h - proiectio
 * non est via critica: errores tacite ignorantur, archivum
 * derivatum regenerabile per initialize)
 * ================================================== */

/* duas partes viae per via_iungere componere (saccharum super API
 * array-based via.h - vocatum crebro hic) */
interior chorda
_duas_iungere (
     chorda  a,
     chorda  b,
    Piscina* pn)
{
    chorda partes[II];

    partes[0] = a;
    partes[I] = b;
    redde via_iungere(partes, II, pn);
}

/* trans omnia subdirectoria tagorum, quaeque plagula terminans
 * "-<res_id>.md" delere. Directoria tagi vacua NON purgantur (nulla
 * machina domestica pro rmdir - relinquere acceptabile pro v1). */
interior vacuum
_entis_plagulas_omnes_delere (
            Tabularium* t,
    constans character* res_id,
               Piscina* pn)
{
     DirectoriumIterator* radix;
    DirectoriumIntroitus* e;
               character  acus[XL + IV];   /* "-<ulid>.md" */

    si (t->via_entitatum == NIHIL)
    {
        redde;
    }
    radix = directorium_iterator_aperire(t->via_entitatum, pn);
    si (radix == NIHIL)
    {
        redde;
    }
    sprintf(acus, "-%s.md", res_id);
    dum ((e = directorium_iterator_proximum(radix)) != NIHIL)
    {
         DirectoriumIterator* sub;
        DirectoriumIntroitus* f;
                      chorda  semita_dir;

        si (   e->genus != INTROITUS_DIRECTORIUM
            || (e->titulus.mensura > ZEPHYRUM
                && e->titulus.datum[0] == '.'))
        {
            perge;
        }
        semita_dir = _duas_iungere(_ch(t->via_entitatum), e->titulus,
            pn);
        sub = directorium_iterator_aperire(_litterae(pn, semita_dir),
            pn);
        si (sub == NIHIL)
        {
            perge;   /* non directorium */
        }
        dum ((f = directorium_iterator_proximum(sub)) != NIHIL)
        {
            memoriae_index ln;
            memoriae_index la = strlen(acus);

            si (   f->genus != INTROITUS_FILUM
                || (f->titulus.mensura > ZEPHYRUM
                    && f->titulus.datum[0] == '.'))
            {
                perge;
            }
            ln = (memoriae_index)f->titulus.mensura;
            si (   ln >= la
                && memcmp(f->titulus.datum + (ln - la), acus, la)
                    == ZEPHYRUM)
            {
                chorda semita_plag = _duas_iungere(semita_dir,
                    f->titulus, pn);

                (vacuum)filum_delere(_litterae(pn, semita_plag));
            }
        }
        directorium_iterator_claudere(sub);
    }
    directorium_iterator_claudere(radix);
}


/* ==================================================
 * entitas -> chorda semitae relativae / markdown
 * ================================================== */

/* genus + nomen plagulae rei per res_id legere: SELECT genus,titulus
 * -> _titulum_ad_slug -> _entitatem_nomen_plagulae, sequentia
 * communis inter semitam relativam et reconciliationem incrementalem
 * (emendatio DRY). genus_out optionalis (NIHIL si vocans genus non
 * curat - nomen_out iam genus incorporat). Redde FALSUM si res_id in
 * tabula res non invenitur (nomen_out adhuc scriptum - "sine-titulo"
 * pro slug - vocans decernit an id abstinendum sit). */
interior b32
_entitatem_genus_nomen (
            Tabularium* t,
    constans character* res_id,
               Piscina* pn,
                chorda* genus_out,
                chorda* nomen_out)
{
    ScriniumEnuntiatum* e = scrinium_praeparare(
        gesta_scrinium(t->mundus),
        "SELECT genus, titulus FROM res WHERE res_id = ?");
    chorda genus_ch    = _ch("");
    chorda titulus_ch  = _ch("");
       b32 inventa     = FALSUM;

    si (e != NIHIL)
    {
        scrinium_ligare_textum(e, I, _ch(res_id));
        si (scrinium_gradi(e) == SCRINIUM_ORDO)
        {
            genus_ch    = scrinium_columna_textus(e, ZEPHYRUM, pn);
            titulus_ch  = scrinium_columna_textus(e, I, pn);
            inventa     = VERUM;
        }
        scrinium_finire(e);
    }
    si (genus_out != NIHIL)
    {
        *genus_out = genus_ch;
    }
    *nomen_out = _entitatem_nomen_plagulae(genus_ch,
        _titulum_ad_slug(titulus_ch, pn), res_id, pn);
    redde inventa;
}

/* semita relativa "../<primum-tag>/<genus>-<slug>-<id>.md" ad
 * membrum ligatum; chorda vacua si membrum_id non est res (tunc
 * vocans textum planum reddit) */
interior chorda
_entitatem_semita_relativa (
    Tabularium* t,
        chorda  membrum_id,
       Piscina* pn)
{
    constans character* membrum_l = _litterae(pn, membrum_id);
                chorda  nomen_plagulae;
                chorda  datum;
                chorda  primum_tag = _ch("_sine_tag");
     ChordaAedificator* aed;

    si (!_entitatem_genus_nomen(t, membrum_l, pn, NIHIL,
            &nomen_plagulae))
    {
        redde _ch("");   /* membrum non est res -> sine ligamine */
    }
    datum = gesta_res_datum(t->mundus, membrum_l, pn);
    {
        JsonResultus r = json_legere(datum, pn);

        si (r.successus && json_est_objectum(r.radix))
        {
            JsonValor* tags = json_objectum_capere(r.radix, "tags");

            si (   tags != NIHIL && json_est_tabulatum(tags)
                && json_tabulatum_numerus(tags) > ZEPHYRUM)
            {
                JsonValor* t0 = json_tabulatum_obtinere(tags, ZEPHYRUM);

                si (t0 != NIHIL && json_est_chorda(t0))
                {
                    primum_tag = json_ad_chorda(t0);
                }
            }
        }
    }
    aed = chorda_aedificator_creare(pn, LXIV);
    chorda_aedificator_appendere_literis(aed, "../");
    chorda_aedificator_appendere_chorda(aed, primum_tag);
    chorda_aedificator_appendere_literis(aed, "/");
    chorda_aedificator_appendere_chorda(aed, nomen_plagulae);
    redde chorda_aedificator_finire(aed);
}

/* corpus plenus plagulae unius entitatis: frontmatter + titulus +
 * corpus + ## Status + ## Notae + ## Nexus + ## Ancorae. Assumit
 * rem exsistere (vocans gesta_res_datum non-vacuum iam probavit) */
interior chorda
_entitatem_ad_markdown (
            Tabularium* t,
    constans character* res_id,
               Piscina* pn)
{
    ChordaAedificator* aed = chorda_aedificator_creare(pn,
        2048);   /* MDXX/MMXL desunt in latina.h - numerale
                  * decimum hic manet propter hanc lacunam */
          chorda  datum       = gesta_res_datum(t->mundus, res_id, pn);
       JsonValor* st          = NIHIL;
          chorda  genus_ch    = _ch("");
          chorda  titulus_ch  = _ch("");
          chorda  status_ch   = _ch("");
          chorda  creatum_ch  = _ch("");
    JsonResultus  r;

    /* res tabula: genus/titulus/status/creatum */
    {
        ScriniumEnuntiatum* e = scrinium_praeparare(
            gesta_scrinium(t->mundus),
            "SELECT genus, titulus, status, creatum FROM res"
            " WHERE res_id = ?");

        si (e != NIHIL)
        {
            scrinium_ligare_textum(e, I, _ch(res_id));
            si (scrinium_gradi(e) == SCRINIUM_ORDO)
            {
                genus_ch    = scrinium_columna_textus(e, ZEPHYRUM, pn);
                titulus_ch  = scrinium_columna_textus(e, I, pn);
                status_ch   = scrinium_columna_textus(e, II, pn);
                creatum_ch  = scrinium_columna_textus(e, III, pn);
            }
            scrinium_finire(e);
        }
    }
    r = json_legere(datum, pn);
    si (r.successus && json_est_objectum(r.radix))
    {
        st = r.radix;
    }
    /* frontmatter */
    chorda_aedificator_appendere_literis(aed, "---\nid: ");
    chorda_aedificator_appendere_literis(aed, res_id);
    chorda_aedificator_appendere_literis(aed, "\ngenus: ");
    chorda_aedificator_appendere_chorda(aed, genus_ch);
    chorda_aedificator_appendere_literis(aed, "\nstatus: ");
    chorda_aedificator_appendere_chorda(aed, status_ch);
    chorda_aedificator_appendere_literis(aed, "\ncreatum: ");
    chorda_aedificator_appendere_chorda(aed, creatum_ch);
    chorda_aedificator_appendere_literis(aed, "\ntags: ");
    si (st != NIHIL)
    {
        JsonValor* tags = json_objectum_capere(st, "tags");
              i32  i;
              i32  n = (tags != NIHIL && json_est_tabulatum(tags))
                  ? json_tabulatum_numerus(tags) : ZEPHYRUM;

        per (i = ZEPHYRUM; i < n; i++)
        {
            JsonValor* tg = json_tabulatum_obtinere(tags, i);

            si (tg == NIHIL || !json_est_chorda(tg))
            {
                perge;
            }
            si (i > ZEPHYRUM)
            {
                chorda_aedificator_appendere_literis(aed, ", ");
            }
            chorda_aedificator_appendere_chorda(aed,
                json_ad_chorda(tg));
        }
    }
    chorda_aedificator_appendere_literis(aed,
        "\n---\n\n> GENERATUM (proiectio entitatum - noli manu"
        " edere)\n\n# ");
    chorda_aedificator_appendere_chorda(aed, titulus_ch);
    chorda_aedificator_appendere_literis(aed, "\n\n");
    /* corpus */
    si (st != NIHIL)
    {
        JsonValor* corpus = json_objectum_capere(st, "corpus");

        si (corpus != NIHIL && json_est_chorda(corpus))
        {
            chorda_aedificator_appendere_chorda(aed,
                json_ad_chorda(corpus));
            chorda_aedificator_appendere_literis(aed, "\n");
        }
    }
    /* ## Status - chronologia ex eventis creatio/status. TRUNCALIA
     * SOLA (branch_id vacuum): eventus ramales trunco invisibiles
     * manent, et post fusionem originalia ramalia cum copiis
     * truncalibus coexsistunt (res_id idem) - sine filtro quaeque
     * linea bis redderetur. */
    {
        ScriniumEnuntiatum* e = scrinium_praeparare(
            gesta_scrinium(t->mundus),
            "SELECT genus_eventus, datum, creatum FROM tessellae"
            " WHERE res_id = ? AND branch_id = ''"
            " AND genus_eventus IN ('creatio','status')"
            " ORDER BY seq");

        si (e != NIHIL)
        {
            scrinium_ligare_textum(e, I, _ch(res_id));
            chorda_aedificator_appendere_literis(aed,
                "\n## Status\n\n");
            dum (scrinium_gradi(e) == SCRINIUM_ORDO)
            {
                chorda ge = scrinium_columna_textus(e, ZEPHYRUM, pn);
                chorda ed = scrinium_columna_textus(e, I, pn);
                chorda ec = scrinium_columna_textus(e, II, pn);

                chorda_aedificator_appendere_literis(aed, "- ");
                si (_chorda_est(ge, "creatio"))
                {
                    chorda_aedificator_appendere_literis(aed,
                        "creatum");
                }
                alioquin
                {
                    JsonResultus rd = json_legere(ed, pn);

                    si (rd.successus && json_est_objectum(rd.radix))
                    {
                        JsonValor* nv = json_objectum_capere(rd.radix,
                            "novus");

                        si (nv != NIHIL && json_est_chorda(nv))
                        {
                            chorda_aedificator_appendere_chorda(aed,
                                json_ad_chorda(nv));
                        }
                    }
                }
                chorda_aedificator_appendere_literis(aed,
                    " \xE2\x80\x94 ");
                chorda_aedificator_appendere_chorda(aed, ec);
                chorda_aedificator_appendere_literis(aed, "\n");
            }
            scrinium_finire(e);
        }
    }
    /* ## Notae - omnes, vetustissima primum (truncalia sola - vide
     * commentarium Status supra) */
    {
        ScriniumEnuntiatum* e = scrinium_praeparare(
            gesta_scrinium(t->mundus),
            "SELECT datum, actor, creatum FROM tessellae"
            " WHERE res_id = ? AND branch_id = ''"
            " AND genus_eventus = 'nota' ORDER BY seq");
        b32 caput = FALSUM;

        si (e != NIHIL)
        {
            scrinium_ligare_textum(e, I, _ch(res_id));
            dum (scrinium_gradi(e) == SCRINIUM_ORDO)
            {
                chorda ed = scrinium_columna_textus(e, ZEPHYRUM, pn);
                chorda ea = scrinium_columna_textus(e, I, pn);
                chorda ec = scrinium_columna_textus(e, II, pn);
                JsonResultus rd = json_legere(ed, pn);

                si (!caput)
                {
                    chorda_aedificator_appendere_literis(aed,
                        "\n## Notae\n\n");
                    caput = VERUM;
                }
                chorda_aedificator_appendere_literis(aed, "- ");
                chorda_aedificator_appendere_chorda(aed, ec);
                chorda_aedificator_appendere_literis(aed, " (");
                chorda_aedificator_appendere_chorda(aed, ea);
                chorda_aedificator_appendere_literis(aed, "): ");
                si (rd.successus && json_est_objectum(rd.radix))
                {
                    JsonValor* tx = json_objectum_capere(rd.radix,
                        "textus");

                    si (tx != NIHIL && json_est_chorda(tx))
                    {
                        chorda_aedificator_appendere_chorda(aed,
                            json_ad_chorda(tx));
                    }
                }
                chorda_aedificator_appendere_literis(aed, "\n");
            }
            scrinium_finire(e);
        }
    }
    /* ## Nexus - socii ut ligamina relativa */
    {
        Xar* socii = gesta_socii_rei(t->mundus, res_id, pn);
        i32  i;
        i32  n = (socii != NIHIL) ? xar_numerus(socii) : ZEPHYRUM;

        si (n > ZEPHYRUM)
        {
            chorda_aedificator_appendere_literis(aed, "\n## Nexus\n\n");
        }
        per (i = ZEPHYRUM; i < n; i++)
        {
            GestaSocius* s = (GestaSocius*)xar_obtinere(socii, i);
                 chorda  verbum;
                 chorda  titulus_m;
                 chorda  semita;

            si (s == NIHIL)
            {
                perge;
            }
            verbum     = _verbum_vinculi(t, s->nexus_res, pn);
            titulus_m  = _titulus_membri(t, s->membrum, pn);
            semita     = _entitatem_semita_relativa(t, s->membrum, pn);
            chorda_aedificator_appendere_literis(aed, "- ");
            chorda_aedificator_appendere_chorda(aed, verbum);
            chorda_aedificator_appendere_literis(aed,
                " \xE2\x86\x92 ");
            si (semita.mensura > ZEPHYRUM)
            {
                chorda_aedificator_appendere_literis(aed, "[");
                chorda_aedificator_appendere_chorda(aed, titulus_m);
                chorda_aedificator_appendere_literis(aed, "](");
                chorda_aedificator_appendere_chorda(aed, semita);
                chorda_aedificator_appendere_literis(aed, ")");
            }
            alioquin
            {
                chorda_aedificator_appendere_chorda(aed, titulus_m);
            }
            chorda_aedificator_appendere_literis(aed, "\n");
        }
    }
    /* ## Ancorae */
    si (st != NIHIL)
    {
        JsonValor* anc = json_objectum_capere(st, "ancorae");
              i32  i;
              i32  n = (anc != NIHIL && json_est_tabulatum(anc))
                  ? json_tabulatum_numerus(anc) : ZEPHYRUM;

        si (n > ZEPHYRUM)
        {
            chorda_aedificator_appendere_literis(aed,
                "\n## Ancorae\n\n");
        }
        per (i = ZEPHYRUM; i < n; i++)
        {
            JsonValor* a = json_tabulatum_obtinere(anc, i);
            JsonValor* ag;
            JsonValor* as;

            si (a == NIHIL || !json_est_objectum(a))
            {
                perge;
            }
            ag = json_objectum_capere(a, "genus");
            as = json_objectum_capere(a, "scopus");
            chorda_aedificator_appendere_literis(aed, "- ");
            si (ag != NIHIL && json_est_chorda(ag))
            {
                chorda_aedificator_appendere_chorda(aed,
                    json_ad_chorda(ag));
                chorda_aedificator_appendere_literis(aed, " ");
            }
            si (as != NIHIL && json_est_chorda(as))
            {
                chorda_aedificator_appendere_literis(aed, "`");
                chorda_aedificator_appendere_chorda(aed,
                    json_ad_chorda(as));
                chorda_aedificator_appendere_literis(aed, "`");
            }
            chorda_aedificator_appendere_literis(aed, "\n");
        }
    }
    redde chorda_aedificator_finire(aed);
}


/* ==================================================
 * reconciliatio - una res (incrementalis)
 * ================================================== */

/* plagulam entitatis in omne directorium tagi (vel _sine_tag)
 * scribere, prioribus copiis prius deletis. Res remota/absens
 * (gesta_res_datum vacuum) -> omnes copiae delentur, nihil
 * scribitur.
 *
 * 'purgare_prius' FALSUM SOLUM in via scobis plenae valet, ubi
 * _directorium_purgare arborem IAM vacuavit. Vide
 * _entitates_reconciliare_omnes pro mensura. */
interior vacuum
_entitatem_reconciliare_cum (
            Tabularium* t,
    constans character* res_id,
               Piscina* pn,
                   b32  purgare_prius)
{
       chorda  datum;
       chorda  nomen_plagulae;
       chorda  md;
    JsonValor* st      = NIHIL;
    JsonValor* tags    = NIHIL;
          i32  n_tags  = ZEPHYRUM;
          i32  i;

    si (t->via_entitatum == NIHIL)
    {
        redde;
    }
    /* primo reliquas plagulas huius entis purgare (tags/slug mutati,
     * remotio) - systema plagularum = memoria status veteris */
    si (purgare_prius)
    {
        _entis_plagulas_omnes_delere(t, res_id, pn);
    }

    datum = gesta_res_datum(t->mundus, res_id, pn);
    si (datum.mensura == ZEPHYRUM)
    {
        redde;   /* remotum/absens -> nullae plagulae optatae */
    }
    {
        JsonResultus r = json_legere(datum, pn);

        si (r.successus && json_est_objectum(r.radix))
        {
            st = r.radix;
        }
    }
    (vacuum)_entitatem_genus_nomen(t, res_id, pn, NIHIL,
        &nomen_plagulae);
    md = _entitatem_ad_markdown(t, res_id, pn);

    si (st != NIHIL)
    {
        tags = json_objectum_capere(st, "tags");
        si (tags != NIHIL && json_est_tabulatum(tags))
        {
            n_tags = json_tabulatum_numerus(tags);
        }
    }
    (vacuum)filum_directorium_creare_si_necesse(t->via_entitatum);

    si (n_tags == ZEPHYRUM)
    {
        chorda dir = _duas_iungere(_ch(t->via_entitatum),
            _ch("_sine_tag"), pn);
        chorda plag;

        (vacuum)filum_directorium_creare_si_necesse(_litterae(pn, dir));
        plag = _duas_iungere(dir, nomen_plagulae, pn);
        (vacuum)filum_scribere(_litterae(pn, plag), md);
        redde;
    }
    per (i = ZEPHYRUM; i < n_tags; i++)
    {
        JsonValor* tg = json_tabulatum_obtinere(tags, i);
           chorda  dir;
           chorda  plag;

        si (tg == NIHIL || !json_est_chorda(tg))
        {
            perge;
        }
        dir = _duas_iungere(_ch(t->via_entitatum), json_ad_chorda(tg),
            pn);
        (vacuum)filum_directorium_creare_si_necesse(_litterae(pn, dir));
        plag = _duas_iungere(dir, nomen_plagulae, pn);
        (vacuum)filum_scribere(_litterae(pn, plag), md);
    }
}

/* Involucrum: omnis vocator praeter scobem plenam purgationem
 * per-entem poscit (status vetus in systemate plagularum vivit). */
interior vacuum
_entitatem_reconciliare (
            Tabularium* t,
    constans character* res_id,
               Piscina* pn)
{
    _entitatem_reconciliare_cum(t, res_id, pn, VERUM);
}


/* ==================================================
 * reconciliatio - omnes res (transitus plenus / reformatio)
 * ================================================== */

/* directorium unius gradus purgare: quaeque plagula in quoque
 * subdirectorio delere. Directoria NON removentur (nulla machina
 * domestica pro rmdir) - reconciliatio sequens eas rescribit. */
interior vacuum
_directorium_purgare (
    constans character* via,
               Piscina* pn)
{
     DirectoriumIterator* radix = directorium_iterator_aperire(via, pn);
    DirectoriumIntroitus* e;

    si (radix == NIHIL)
    {
        redde;
    }
    dum ((e = directorium_iterator_proximum(radix)) != NIHIL)
    {
         DirectoriumIterator* sub;
        DirectoriumIntroitus* f;
                      chorda  semita_dir;

        si (   e->genus != INTROITUS_DIRECTORIUM
            || (e->titulus.mensura > ZEPHYRUM
                && e->titulus.datum[0] == '.'))
        {
            perge;
        }
        semita_dir = _duas_iungere(_ch(via), e->titulus, pn);
        sub = directorium_iterator_aperire(_litterae(pn, semita_dir),
            pn);
        si (sub == NIHIL)
        {
            perge;
        }
        dum ((f = directorium_iterator_proximum(sub)) != NIHIL)
        {
            chorda semita_plag;

            si (   f->genus != INTROITUS_FILUM
                || (f->titulus.mensura > ZEPHYRUM
                    && f->titulus.datum[0] == '.'))
            {
                perge;
            }
            semita_plag = _duas_iungere(semita_dir, f->titulus, pn);
            (vacuum)filum_delere(_litterae(pn, semita_plag));
        }
        directorium_iterator_claudere(sub);
    }
    directorium_iterator_claudere(radix);
}

/* directorium entitatum purgare + omnem rem in scrinio
 * reconciliare (initialize + operationes multi-rei) */
interior vacuum
_entitates_reconciliare_omnes (
    Tabularium* t,
       Piscina* pn)
{
    ScriniumEnuntiatum* e;

    si (t->via_entitatum == NIHIL)
    {
        redde;
    }
    _directorium_purgare(t->via_entitatum, pn);
    (vacuum)filum_directorium_creare_si_necesse(t->via_entitatum);
    e = scrinium_praeparare(gesta_scrinium(t->mundus),
        "SELECT res_id FROM res ORDER BY res_id");
    si (e == NIHIL)
    {
        redde;
    }
    dum (scrinium_gradi(e) == SCRINIUM_ORDO)
    {
        chorda rid = scrinium_columna_textus(e, ZEPHYRUM, pn);

        /* purgatio per-entem OMITTITUR: _directorium_purgare supra
         * arborem TOTAM iam vacuavit, ergo _entis_plagulas_omnes_-
         * delere radicem + omne folder tagi rescrutaretur quaerens
         * plagulas quae iam desunt. Ad CCCXLIV entitates x XXXVII
         * tags = ~XII·DCC opendir per initialize, omnes praeter N
         * vacui - et initialize ad quamque conexionem residentis
         * currit. Hic solum tutum est: extra hanc ansam status
         * vetus adhuc in systemate plagularum vivit. */
        _entitatem_reconciliare_cum(t, _litterae(pn, rid), pn,
            FALSUM);
    }
    scrinium_finire(e);
}


/* ==================================================
 * instrumenta
 * ================================================== */

/* prototypum resolutionis ramorum (definitio post _tab_agere -
 * addere/gerere/res parametrum 'ramus' eam postulant) */
interior chorda
_ramum_solvere (
    Tabularium* t,
        chorda  clavis,
       Piscina* pn);

interior b32
_littera_aut_cifra (
    i8 octetus)
{
    character c = (character)octetus;

    redde (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')
        || (c >= '0' && c <= '9');
}

/* similia post creationem (K4.2): vicini FTS tituli novi - custos
 * duplicationum ipso momento scripturae (quaere-ante saepe
 * praetermittitur). Termini = verba tituli (>= III char., usque
 * VIII) praefixata '*' disiuncta OR - idioma Latinum; bm25
 * ordinat, IDF verba communia deprimit. Res nova ipsa excluditur
 * (exhaustio pigra eam ante lectionem indicavit). Error syntaxis
 * MATCH = fructus vacuus = nihil appenditur (honestum). */
interior vacuum
_similia_reddere (
            Tabularium* t,
     ChordaAedificator* aed,
                chorda  titulus,
                chorda  genus_novi,
    constans character* res_id_nova,
               Piscina* pn)
{
    ChordaAedificator* qa = chorda_aedificator_creare(pn, CCLVI);
                  Xar* inventa;
                  i32  i        = ZEPHYRUM;
                  i32  termini  = ZEPHYRUM;
                  i32  reddita  = ZEPHYRUM;

    si (qa == NIHIL)
    {
        redde;
    }
    dum (i < titulus.mensura && termini < VIII)
    {
        i32 initium;

        dum (   i < titulus.mensura
             && !_littera_aut_cifra(titulus.datum[i]))
        {
            i++;
        }
        initium = i;
        dum (   i < titulus.mensura
             && _littera_aut_cifra(titulus.datum[i]))
        {
            i++;
        }
        si (i - initium >= III)
        {
            chorda verbum;

            verbum.datum    = titulus.datum + initium;
            verbum.mensura  = i - initium;
            si (termini > ZEPHYRUM)
            {
                chorda_aedificator_appendere_literis(qa, " OR ");
            }
            chorda_aedificator_appendere_chorda(qa, verbum);
            chorda_aedificator_appendere_literis(qa, "*");
            termini++;
        }
    }
    si (termini == ZEPHYRUM)
    {
        redde;
    }
    /* opus NOVUM: simile ei solum OPUS alterum esse potest;
     * scientia NOVA: opera ei similia non sunt (genus exclusum) */
    inventa = _chorda_est(genus_novi, GENUS_OPERIS)
        ? gesta_quaerere_excluso(t->mundus,
              _litterae(pn, chorda_aedificator_finire(qa)),
              GENUS_OPERIS, NIHIL, NIHIL, NIHIL, pn)
        : gesta_quaerere_excluso(t->mundus,
              _litterae(pn, chorda_aedificator_finire(qa)),
              NIHIL, NIHIL, GENUS_OPERIS, NIHIL, pn);
    si (inventa == NIHIL)
    {
        redde;
    }
    per (i = ZEPHYRUM;
         i < xar_numerus(inventa) && reddita < III; i++)
    {
        GestaInventum* inv = (GestaInventum*)xar_obtinere(inventa,
            i);

        si (inv == NIHIL || _chorda_est(inv->res_id, res_id_nova))
        {
            perge;
        }
        chorda_aedificator_appendere_literis(aed,
            reddita == ZEPHYRUM ? "\nsimilia:\n  " : "\n  ");
        chorda_aedificator_appendere_chorda(aed, inv->res_id);
        chorda_aedificator_appendere_literis(aed, "  ");
        chorda_aedificator_appendere_chorda(aed, inv->genus);
        chorda_aedificator_appendere_literis(aed, "/");
        chorda_aedificator_appendere_chorda(aed, inv->status);
        chorda_aedificator_appendere_literis(aed, "  ");
        chorda_aedificator_appendere_chorda(aed, inv->titulus);
        reddita++;
    }
}

/* codicillos UTF-8 numerare (bytes non-continuationis) - limes
 * pipati CCXL CHARACTERES significat, non bytes (decisio Franis) */
interior i32
_codicillos_numerare (
    chorda textus)
{
    i32 n = ZEPHYRUM;
    i32 i;

    per (i = ZEPHYRUM; i < textus.mensura; i++)
    {
        si (((insignatus character)textus.datum[i] & 0xC0u)
            != 0x80u)
        {
            n++;
        }
    }
    redde n;
}

/* titulum ex corpore derivare: praefixum XL codicillorum, ad
 * lineam novam primam sectum (titulus optionalis - F4 ergonomia:
 * finis tituli-fabricandi pro pipatis/commentariis) */
interior chorda
_titulum_derivare (
    chorda corpus)
{
       i32 codicilli  = ZEPHYRUM;
       i32 i          = ZEPHYRUM;
    chorda t;

    dum (   i < corpus.mensura && codicilli < XL
         && corpus.datum[i] != (i8)'\n')
    {
        i++;
        dum (   i < corpus.mensura
             && ((insignatus character)corpus.datum[i] & 0xC0u)
                == 0x80u)
        {
            i++;
        }
        codicilli++;
    }
    t.datum    = corpus.datum;
    t.mensura  = i;
    redde t;
}


/* ==================================================
 * Captura fragmentorum (bloci <genus> in articulis)
 * ==================================================
 * Articulus blocum <ideas> continet; lineae '<# (> textus' (aut
 * saccharum '<(>') res generis 'ideas' gignunt: praefixum ULID in
 * lineam stampatur ('<#01KYRGEGV4NH (> textus') et titulus rei =
 * textus lineae. Editio posterior lineae stampatae titulum
 * renovat; linea deleta rem orphanam signat (res numquam
 * moritur); genus abest -> definitio nata tacite (origo
 * provenientiam fert). DIVISIO DOMINII: textus titulum possidet,
 * tabula cetera. Fascis atomicus (genus + res + eventus articuli)
 * - ruina nihil dimidium relinquit, ergo lineae sine stampa
 * numquam res duplicant. Stampa = praefixum XII signorum mintae
 * FORTUITAE (gemini eiusdem ms trans fortuita tota differunt -
 * minta monotonica praefixa brevia structuraliter vetat),
 * extensum si collidit. Grammatica linearis consulto (non
 * stml_legere): octeti authoris extra stampam intacti; validitas
 * formae stampatae in lib/stml pinnata (captio fragmentorum,
 * 32a1e00). Trunci solum - in ramis transitus quiescit. */

nomen structura {
    chorda genus;      /* genus bloci continentis */
    chorda id;         /* stampa exsistens (vacua = linea nova) */
    chorda titulus;    /* textus post (> tonsus */
       i32 insertio;   /* offset: post '#' aut post '<' (nuda) */
       b32 nuda;       /* saccharum <(> - '#stampa ' inserendum */
} TabCapturaLinea;

nomen structura {
       i32 offset;
       b32 nuda;
    chorda stampa;
} TabCapturaInsertio;

nomen structura {
    chorda genus;
       b32 nata;       /* definitio in hoc fasce plananda */
    chorda campus;     /* campus tituli generis ("" = titulus solus) */
} TabCapturaGenus;

nomen structura {
       Xar* eventa;            /* GestaFascisEventum (valore) */
    chorda  corpus_stampatum;
       i32  novae;
       i32  renovatae;
       i32  orphanae;
       i32  redivivae;         /* signa orphanarum sublata */
       i32  praeteritae;       /* sine textu / stampae insolutae */
    chorda  genera_nova;       /* nomina commatibus (pro responso) */
       b32  activa;
} TabCapturaFructus;

interior b32
_cap_spatium (
    i8 c)
{
    redde c == (i8)' ' || c == (i8)'\t';
}

interior b32
_cap_nominis (
    i8 c)
{
    redde (c >= (i8)'a' && c <= (i8)'z')
        || (c >= (i8)'A' && c <= (i8)'Z')
        || (c >= (i8)'0' && c <= (i8)'9')
        || c == (i8)'_' || c == (i8)'-';
}

interior b32
_cap_aequae (
    chorda a,
    chorda b)
{
    redde a.mensura == b.mensura
        && (a.mensura == ZEPHYRUM
            || memcmp(a.datum, b.datum,
                   (memoriae_index)a.mensura) == ZEPHYRUM);
}

/* forma stampae: praefixum ULID (VI..XXVI signa Crockford) - id
 * alienum (e.g. '<#header (>') non nostrum, tacite praeteritur */
interior b32
_cap_stampa_est (
    chorda id)
{
    i32 i;

    si (id.mensura < VI || id.mensura > XXVI)
    {
        redde FALSUM;
    }
    per (i = ZEPHYRUM; i < id.mensura; i++)
    {
        character c      = (character)id.datum[i];
              b32 cifra  = c >= '0' && c <= '9';
              b32 littera = c >= 'A' && c <= 'Z'
                  && c != 'I' && c != 'L' && c != 'O' && c != 'U';

        si (!cifra && !littera)
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

/* '<nomen>' solum in linea = blocus aperitur (genus_out ponitur) */
interior b32
_cap_blocum_aperit (
    chorda  corpus,
       i32  initium,
       i32  finis,
    chorda* genus_out)
{
    i32 i = initium;
    i32 g;

    dum (i < finis && _cap_spatium(corpus.datum[i]))
    {
        i++;
    }
    si (i >= finis || corpus.datum[i] != (i8)'<')
    {
        redde FALSUM;
    }
    i++;
    g = i;
    dum (i < finis && _cap_nominis(corpus.datum[i]))
    {
        i++;
    }
    si (i == g || i >= finis || corpus.datum[i] != (i8)'>')
    {
        redde FALSUM;
    }
    genus_out->datum    = corpus.datum + g;
    genus_out->mensura  = i - g;
    i++;
    dum (   i < finis && (_cap_spatium(corpus.datum[i])
        || corpus.datum[i] == (i8)'\r'))
    {
        i++;
    }
    redde i >= finis;
}

/* '</nomen>' solum in linea, nomini aperto congruens; aut
 * clausura anonyma '</>' (01KYSPRF9R - blocum apertum claudit) */
interior b32
_cap_blocum_claudit (
    chorda corpus,
       i32 initium,
       i32 finis,
    chorda genus)
{
    i32 i = initium;

    dum (i < finis && _cap_spatium(corpus.datum[i]))
    {
        i++;
    }
    si (   i + I               >= finis || corpus.datum[i] != (i8)'<'
        || corpus.datum[i + I] != (i8)'/')
    {
        redde FALSUM;
    }
    i += II;
    si (i < finis && corpus.datum[i] == (i8)'>')
    {
        i++;   /* </> anonyma */
    }
    alioquin
    {
        si (   i + genus.mensura > finis
            || memcmp(corpus.datum + i, genus.datum,
                   (memoriae_index)genus.mensura) != ZEPHYRUM)
        {
            redde FALSUM;
        }
        i += genus.mensura;
        si (i >= finis || corpus.datum[i] != (i8)'>')
        {
            redde FALSUM;
        }
        i++;
    }
    dum (   i < finis && (_cap_spatium(corpus.datum[i])
        || corpus.datum[i] == (i8)'\r'))
    {
        i++;
    }
    redde i >= finis;
}

/* lineam capturae legere: post spatia '<' tum '#'[id] aut '('.
 * FALSUM = linea non captura ('<#id>' sine parenthesi = fragmentum
 * ordinarium, non tangitur). */
interior b32
_cap_lineam_legere (
             chorda  corpus,
                i32  initium,
                i32  finis,
             chorda  genus,
    TabCapturaLinea* cl)
{
    i32 i = initium;

    dum (i < finis && _cap_spatium(corpus.datum[i]))
    {
        i++;
    }
    si (i >= finis || corpus.datum[i] != (i8)'<')
    {
        redde FALSUM;
    }
    i++;
    si (i < finis && corpus.datum[i] == (i8)'#')
    {
        i32 id_initium;

        i++;
        cl->insertio  = i;
        cl->nuda      = FALSUM;
        id_initium    = i;
        dum (i < finis && _cap_nominis(corpus.datum[i]))
        {
            i++;
        }
        cl->id.datum    = corpus.datum + id_initium;
        cl->id.mensura  = i - id_initium;
    }
    alioquin si (i < finis && corpus.datum[i] == (i8)'(')
    {
        cl->insertio    = i;
        cl->nuda        = VERUM;
        cl->id.datum    = NIHIL;
        cl->id.mensura  = ZEPHYRUM;
    }
    alioquin
    {
        redde FALSUM;
    }
    dum (i < finis && _cap_spatium(corpus.datum[i]))
    {
        i++;
    }
    si (i >= finis || corpus.datum[i] != (i8)'(')
    {
        redde FALSUM;
    }
    dum (i < finis && corpus.datum[i] == (i8)'(')
    {
        i++;
    }
    dum (i < finis && _cap_spatium(corpus.datum[i]))
    {
        i++;
    }
    si (i >= finis || corpus.datum[i] != (i8)'>')
    {
        redde FALSUM;
    }
    i++;
    dum (i < finis && _cap_spatium(corpus.datum[i]))
    {
        i++;
    }
    {
        i32 f = finis;

        dum (   f > i && (_cap_spatium(corpus.datum[f - I])
            || corpus.datum[f - I] == (i8)'\r'))
        {
            f--;
        }
        cl->titulus.datum    = corpus.datum + i;
        cl->titulus.mensura  = f - i;
    }
    cl->genus = genus;
    redde VERUM;
}

/* lineas capturae in corpore invenire (contextus blocorum lineatim
 * sequitur; extra blocos nihil capitur) */
interior Xar*
_capturas_invenire (
     chorda  corpus,
    Piscina* pn)
{
       Xar* lineae = xar_creare(pn, magnitudo(TabCapturaLinea));
    chorda  genus_apertum;
       i32  i;

    si (lineae == NIHIL)
    {
        redde NIHIL;
    }
    genus_apertum.mensura  = ZEPHYRUM;
    genus_apertum.datum    = NIHIL;
    i                      = ZEPHYRUM;
    dum (i < corpus.mensura)
    {
        i32 finis = i;

        dum (   finis < corpus.mensura
             && corpus.datum[finis] != (i8)'\n')
        {
            finis++;
        }
        si (genus_apertum.mensura == ZEPHYRUM)
        {
            (vacuum)_cap_blocum_aperit(corpus, i, finis,
                &genus_apertum);
        }
        alioquin si (_cap_blocum_claudit(corpus, i, finis,
                     genus_apertum))
        {
            genus_apertum.mensura  = ZEPHYRUM;
            genus_apertum.datum    = NIHIL;
        }
        alioquin
        {
            TabCapturaLinea cl;

            si (_cap_lineam_legere(corpus, i, finis, genus_apertum,
                    &cl))
            {
                TabCapturaLinea* slot =
                    (TabCapturaLinea*)xar_addere(lineae);

                si (slot != NIHIL)
                {
                    *slot = cl;
                }
            }
        }
        i = finis + I;
    }
    redde lineae;
}

interior s64
_cap_praefixi_numerus (
    Tabularium* t,
        chorda  praefixum)
{
    ScriniumEnuntiatum* e = scrinium_praeparare(
        gesta_scrinium(t->mundus),
        "SELECT COUNT(*) FROM res WHERE res_id LIKE ? || '%'");
    s64 n = ZEPHYRUM;

    si (e == NIHIL)
    {
        redde ZEPHYRUM;
    }
    scrinium_ligare_textum(e, I, praefixum);
    si (scrinium_gradi(e) == SCRINIUM_ORDO)
    {
        n = scrinium_columna_numerus(e, 0);
    }
    scrinium_finire(e);
    redde n;
}

/* stampa aliqua iam data praefixum pleni novi est? (fascis intra
 * ms unum cudit - sine hac custodia stampa prior ambigua fieret) */
interior b32
_cap_stampa_praefigit (
                   Xar* insertiones,
    constans character* plenum)
{
    i32 i;
    i32 n = xar_numerus(insertiones);

    per (i = ZEPHYRUM; i < n; i++)
    {
        TabCapturaInsertio* ins =
            (TabCapturaInsertio*)xar_obtinere(insertiones, i);

        si (   ins != NIHIL && ins->stampa.mensura > ZEPHYRUM
            && memcmp(plenum, ins->stampa.datum,
                   (memoriae_index)ins->stampa.mensura) == ZEPHYRUM)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* genus in memoriola quaerere aut inserere; abest in registro ->
 * definitio nata (eventum creationis in fascem cadit) */
interior TabCapturaGenus*
_cap_genus_capere (
            Tabularium* t,
               Piscina* pn,
                   Xar* genera,
                chorda  genus,
    constans character* actor,
    constans character* origo_l,
                   Xar* eventa,
     ChordaAedificator* nomina_aed)
{
                i32  i;
                i32  n = xar_numerus(genera);
    TabCapturaGenus* g;
             chorda  gd;

    per (i = ZEPHYRUM; i < n; i++)
    {
        g = (TabCapturaGenus*)xar_obtinere(genera, i);
        si (g != NIHIL && _cap_aequae(g->genus, genus))
        {
            redde g;
        }
    }
    g = (TabCapturaGenus*)xar_addere(genera);
    si (g == NIHIL)
    {
        redde NIHIL;
    }
    g->genus = genus;
    g->nata = FALSUM;
    g->campus.mensura = ZEPHYRUM;
    g->campus.datum = NIHIL;
    gd = gesta_genus_datum(t->mundus, _litterae(pn, genus), pn);
    si (gd.mensura > ZEPHYRUM)
    {
        JsonResultus r = json_legere(gd, pn);

        si (r.successus && json_est_objectum(r.radix))
        {
            JsonValor* v = json_objectum_capere(r.radix,
                "campus_tituli");

            si (v != NIHIL && json_est_chorda(v))
            {
                g->campus = json_ad_chorda(v);
            }
        }
        redde g;
    }
    /* genus abest: definitio nata tacite (decisio 2026-07-30) -
     * campus textus unicus, campus_tituli = textus */
    g->nata    = VERUM;
    g->campus  = _ch("textus");
    {
                 JsonValor* def     = json_objectum_creare(pn);
                 JsonValor* campi   = json_tabulatum_creare(pn);
                 JsonValor* campus  = json_objectum_creare(pn);
        GestaFascisEventum* fe;

        json_objectum_ponere(campus, "clavis",
            json_chorda_creare_literis(pn, "textus"));
        json_objectum_ponere(campus, "monstrans",
            json_chorda_creare_literis(pn, "Textus"));
        json_objectum_ponere(campus, "typus",
            json_chorda_creare_literis(pn, "textus"));
        json_tabulatum_addere(campi, campus);
        json_objectum_ponere(def, "genus",
            json_chorda_creare_literis(pn, "definitio"));
        json_objectum_ponere(def, "titulus",
            json_chorda_creare(pn, genus));
        json_objectum_ponere(def, "clavis",
            json_chorda_creare(pn, genus));
        json_objectum_ponere(def, "titulus_monstrans",
            json_chorda_creare(pn, genus));
        json_objectum_ponere(def, "campi", campi);
        json_objectum_ponere(def, "campus_tituli",
            json_chorda_creare_literis(pn, "textus"));
        fe = (GestaFascisEventum*)xar_addere(eventa);
        si (fe != NIHIL)
        {
            fe->event_id               = NIHIL;
            fe->eventum.res_id         = NIHIL;
            fe->eventum.genus_eventus  = "creatio";
            fe->eventum.datum = _litterae(pn,
                json_scribere(def, pn));
            fe->eventum.actor = actor;
            fe->eventum.origo = origo_l;
        }
        si (chorda_aedificator_longitudo(nomina_aed)
            > (memoriae_index)ZEPHYRUM)
        {
            chorda_aedificator_appendere_literis(nomina_aed, ", ");
        }
        chorda_aedificator_appendere_chorda(nomina_aed, genus);
    }
    redde g;
}

/* corpus cum stampis insertis reficere (insertiones offsetibus
 * ascendentibus - ordo linearum) */
interior chorda
_capturas_stampare (
     chorda  corpus,
        Xar* insertiones,
    Piscina* pn)
{
    ChordaAedificator* aed = chorda_aedificator_creare(pn,
        corpus.mensura + CXXVIII);
       i32 i;
       i32 n        = xar_numerus(insertiones);
       i32 ultimum  = ZEPHYRUM;
    chorda pars;

    si (aed == NIHIL)
    {
        redde corpus;
    }
    per (i = ZEPHYRUM; i < n; i++)
    {
        TabCapturaInsertio* ins =
            (TabCapturaInsertio*)xar_obtinere(insertiones, i);

        si (ins == NIHIL)
        {
            perge;
        }
        pars.datum    = corpus.datum + ultimum;
        pars.mensura  = ins->offset - ultimum;
        chorda_aedificator_appendere_chorda(aed, pars);
        si (ins->nuda)
        {
            chorda_aedificator_appendere_character(aed, '#');
        }
        chorda_aedificator_appendere_chorda(aed, ins->stampa);
        si (ins->nuda)
        {
            chorda_aedificator_appendere_character(aed, ' ');
        }
        ultimum = ins->offset;
    }
    pars.datum    = corpus.datum + ultimum;
    pars.mensura  = corpus.mensura - ultimum;
    chorda_aedificator_appendere_chorda(aed, pars);
    redde chorda_aedificator_finire(aed);
}

/* stampam ad res_id plenum solvere (XXVI = id directum; brevius =
 * praefixum inambiguum); vacua = insoluta/ambigua */
interior chorda
_cap_stampam_solvere (
    Tabularium* t,
        chorda  id,
       Piscina* pn)
{
    chorda vacua;

    vacua.mensura  = ZEPHYRUM;
    vacua.datum    = NIHIL;
    si (id.mensura == XXVI)
    {
        chorda d = gesta_res_datum(t->mundus, _litterae(pn, id),
            pn);

        redde d.mensura > ZEPHYRUM ? id : vacua;
    }
    redde _res_per_praefixum(t, id, pn, NIHIL);
}

/* genus rei ex COLUMNA tabulae res - plicatura genus in dato non
 * servat (creatio genus in columnam movet), ergo lectio dati
 * mentiretur (vacua) */
interior chorda
_cap_genus_rei (
    Tabularium* t,
        chorda  res_id,
       Piscina* pn)
{
    ScriniumEnuntiatum* e = scrinium_praeparare(
        gesta_scrinium(t->mundus),
        "SELECT genus FROM res WHERE res_id = ?");
    chorda genus_ch;

    genus_ch.mensura  = ZEPHYRUM;
    genus_ch.datum    = NIHIL;
    si (e == NIHIL)
    {
        redde genus_ch;
    }
    scrinium_ligare_textum(e, I, res_id);
    si (scrinium_gradi(e) == SCRINIUM_ORDO)
    {
        genus_ch = scrinium_columna_textus(e, 0, pn);
    }
    scrinium_finire(e);
    redde genus_ch;
}

/* transitus capturarum: lineas legere, genera nata planare, res
 * novas cudere + stampare, titulos differre-et-renovare, orphanas
 * signare. Eventa in fr->eventa cadunt (fascis a vocante
 * scribitur); corpus_stampatum = textus finalis eventus articuli. */
interior vacuum
_capturas_tractare (
            Tabularium* t,
               Piscina* pn,
    constans character* articulus_id,
                chorda  corpus_vetus,
                chorda  corpus_novum,
    constans character* actor,
     TabCapturaFructus* fr)
{
                   Xar* lineae;
                   Xar* lineae_veteres = NIHIL;
                   Xar* insertiones;
                   Xar* genera;
     ChordaAedificator* nomina_aed;
     ChordaAedificator* origo_aed;
    constans character* origo_l;
                   i32  i;
                   i32  n;
                   i32  n_veteres = ZEPHYRUM;

    fr->eventa = xar_creare(pn, magnitudo(GestaFascisEventum));
    fr->corpus_stampatum = corpus_novum;
    fr->novae = ZEPHYRUM;
    fr->renovatae = ZEPHYRUM;
    fr->orphanae = ZEPHYRUM;
    fr->redivivae = ZEPHYRUM;
    fr->praeteritae = ZEPHYRUM;
    fr->genera_nova.mensura = ZEPHYRUM;
    fr->genera_nova.datum = NIHIL;
    fr->activa = FALSUM;

    lineae = _capturas_invenire(corpus_novum, pn);
    si (corpus_vetus.mensura > ZEPHYRUM)
    {
        lineae_veteres = _capturas_invenire(corpus_vetus, pn);
        n_veteres = lineae_veteres != NIHIL
            ? xar_numerus(lineae_veteres) : ZEPHYRUM;
    }
    si (fr->eventa == NIHIL || lineae == NIHIL)
    {
        redde;
    }
    n = xar_numerus(lineae);
    si (n == ZEPHYRUM && n_veteres == ZEPHYRUM)
    {
        redde;
    }
    fr->activa = VERUM;

    insertiones  = xar_creare(pn, magnitudo(TabCapturaInsertio));
    genera       = xar_creare(pn, magnitudo(TabCapturaGenus));
    nomina_aed   = chorda_aedificator_creare(pn, LXIV);
    origo_aed    = chorda_aedificator_creare(pn, LXIV);
    si (   insertiones == NIHIL || genera == NIHIL
        || nomina_aed  == NIHIL || origo_aed == NIHIL)
    {
        fr->activa = FALSUM;
        redde;
    }
    chorda_aedificator_appendere_literis(origo_aed, "captura:");
    chorda_aedificator_appendere_literis(origo_aed, articulus_id);
    origo_l = _litterae(pn, chorda_aedificator_finire(origo_aed));

    per (i = ZEPHYRUM; i < n; i++)
    {
        TabCapturaLinea* cl = (TabCapturaLinea*)xar_obtinere(
            lineae, i);
        TabCapturaGenus* g;

        si (cl == NIHIL)
        {
            perge;
        }
        si (cl->id.mensura == ZEPHYRUM)
        {
            /* linea nova: cudere + stampare + creatio */
                     character* plenum;
                        chorda  stampa;
                        chorda  plenum_ch;
            GestaFascisEventum* fe;
                     JsonValor* d;

            si (cl->titulus.mensura == ZEPHYRUM)
            {
                fr->praeteritae++;
                perge;
            }
            g = _cap_genus_capere(t, pn, genera, cl->genus, actor,
                origo_l, fr->eventa, nomina_aed);
            si (g == NIHIL)
            {
                fr->praeteritae++;
                perge;
            }
            plenum = (character*)piscina_allocare(pn,
                MONETA_ULID_MENSURA);
            si (plenum == NIHIL)
            {
                fr->praeteritae++;
                perge;
            }
            fac
            {
                moneta_ulid_fortuita(plenum);
            } dum (_cap_stampa_praefigit(insertiones, plenum));
            plenum_ch       = _ch(plenum);
            stampa.datum    = plenum_ch.datum;
            stampa.mensura  = XII;
            dum (   stampa.mensura < XXVI
                 && _cap_praefixi_numerus(t, stampa)
                    > (s64)ZEPHYRUM)
            {
                stampa.mensura++;
            }
            {
                TabCapturaInsertio* ins =
                    (TabCapturaInsertio*)xar_addere(insertiones);

                si (ins != NIHIL)
                {
                    ins->offset  = cl->insertio;
                    ins->nuda    = cl->nuda;
                    ins->stampa  = stampa;
                }
            }
            d = json_objectum_creare(pn);
            json_objectum_ponere(d, "genus",
                json_chorda_creare(pn, cl->genus));
            json_objectum_ponere(d, "titulus",
                json_chorda_creare(pn, cl->titulus));
            si (g->campus.mensura > ZEPHYRUM)
            {
                json_objectum_ponere_chorda(d, g->campus,
                    json_chorda_creare(pn, cl->titulus));
            }
            fe = (GestaFascisEventum*)xar_addere(fr->eventa);
            si (fe != NIHIL)
            {
                fe->event_id               = NIHIL;
                fe->eventum.res_id         = plenum;
                fe->eventum.genus_eventus  = "creatio";
                fe->eventum.datum = _litterae(pn,
                    json_scribere(d, pn));
                fe->eventum.actor = actor;
                fe->eventum.origo = origo_l;
                fr->novae++;
            }
        }
        alioquin si (_cap_stampa_est(cl->id))
        {
            /* linea stampata: titulum differre-et-renovare */
               chorda  plenum = _cap_stampam_solvere(t, cl->id, pn);
               chorda  datum_rei;
            JsonValor* status_rei = NIHIL;

            si (plenum.mensura == ZEPHYRUM)
            {
                fr->praeteritae++;
                perge;
            }
            datum_rei = gesta_res_datum(t->mundus,
                _litterae(pn, plenum), pn);
            si (datum_rei.mensura > ZEPHYRUM)
            {
                JsonResultus r = json_legere(datum_rei, pn);

                si (r.successus && json_est_objectum(r.radix))
                {
                    status_rei = r.radix;
                }
            }
            si (status_rei == NIHIL)
            {
                fr->praeteritae++;
                perge;
            }
            /* orphana rediviva: signum molle tollere */
            si (json_objectum_habet(status_rei, "orphanus"))
            {
                GestaFascisEventum* fe =
                    (GestaFascisEventum*)xar_addere(fr->eventa);

                si (fe != NIHIL)
                {
                    fe->event_id               = NIHIL;
                    fe->eventum.res_id         = _litterae(pn, plenum);
                    fe->eventum.genus_eventus  = "remotio";
                    fe->eventum.datum =
                        "{\"clavis\":\"orphanus\"}";
                    fe->eventum.actor = actor;
                    fe->eventum.origo = origo_l;
                    fr->redivivae++;
                }
            }
            si (cl->titulus.mensura > ZEPHYRUM)
            {
                JsonValor* v_titulus = json_objectum_capere(
                    status_rei, "titulus");
                chorda titulus_vetus;

                titulus_vetus.mensura  = ZEPHYRUM;
                titulus_vetus.datum    = NIHIL;
                si (   v_titulus != NIHIL
                    && json_est_chorda(v_titulus))
                {
                    titulus_vetus = json_ad_chorda(v_titulus);
                }
                si (!_cap_aequae(titulus_vetus, cl->titulus))
                {
                    JsonValor* d = json_objectum_creare(pn);
                       chorda  genus_rei = _cap_genus_rei(t, plenum,
                           pn);
                    GestaFascisEventum* fe;

                    json_objectum_ponere(d, "titulus",
                        json_chorda_creare(pn, cl->titulus));
                    si (genus_rei.mensura > ZEPHYRUM)
                    {
                        g = _cap_genus_capere(t, pn, genera,
                            genus_rei, actor, origo_l,
                            fr->eventa, nomina_aed);
                        si (   g != NIHIL
                            && g->campus.mensura > ZEPHYRUM)
                        {
                            json_objectum_ponere_chorda(d,
                                g->campus,
                                json_chorda_creare(pn,
                                    cl->titulus));
                        }
                    }
                    fe = (GestaFascisEventum*)xar_addere(
                        fr->eventa);
                    si (fe != NIHIL)
                    {
                        fe->event_id = NIHIL;
                        fe->eventum.res_id = _litterae(pn,
                            plenum);
                        fe->eventum.genus_eventus = "mutatio";
                        fe->eventum.datum = _litterae(pn,
                            json_scribere(d, pn));
                        fe->eventum.actor = actor;
                        fe->eventum.origo = origo_l;
                        fr->renovatae++;
                    }
                }
            }
        }
        /* id alienum (non-ULID): fragmentum authoris, non nostrum */
    }

    /* orphanae: stampae veteres quae in textu novo non manent */
    per (i = ZEPHYRUM; i < n_veteres; i++)
    {
        TabCapturaLinea* cv = (TabCapturaLinea*)xar_obtinere(
            lineae_veteres, i);
           b32 manet = FALSUM;
           i32 k;
        chorda plenum;
        chorda datum_rei;

        si (   cv == NIHIL || cv->id.mensura == ZEPHYRUM
            || !_cap_stampa_est(cv->id))
        {
            perge;
        }
        per (k = ZEPHYRUM; k < n && !manet; k++)
        {
            TabCapturaLinea* cl = (TabCapturaLinea*)xar_obtinere(
                lineae, k);

            si (cl != NIHIL && _cap_aequae(cl->id, cv->id))
            {
                manet = VERUM;
            }
        }
        si (manet)
        {
            perge;
        }
        plenum = _cap_stampam_solvere(t, cv->id, pn);
        si (plenum.mensura == ZEPHYRUM)
        {
            perge;
        }
        datum_rei = gesta_res_datum(t->mundus,
            _litterae(pn, plenum), pn);
        si (datum_rei.mensura > ZEPHYRUM)
        {
            JsonResultus r = json_legere(datum_rei, pn);

            si (   r.successus && json_est_objectum(r.radix)
                && !json_objectum_habet(r.radix, "orphanus"))
            {
                GestaFascisEventum* fe =
                    (GestaFascisEventum*)xar_addere(fr->eventa);

                si (fe != NIHIL)
                {
                    fe->event_id               = NIHIL;
                    fe->eventum.res_id         = _litterae(pn, plenum);
                    fe->eventum.genus_eventus  = "mutatio";
                    fe->eventum.datum          = "{\"orphanus\":true}";
                    fe->eventum.actor          = actor;
                    fe->eventum.origo          = origo_l;
                    fr->orphanae++;
                }
            }
        }
    }

    si (xar_numerus(insertiones) > ZEPHYRUM)
    {
        fr->corpus_stampatum = _capturas_stampare(corpus_novum,
            insertiones, pn);
    }
    fr->genera_nova = chorda_aedificator_finire(nomina_aed);
}

/* summarium capturarum responso appendere (nihil si transitus
 * quievit) */
interior vacuum
_capturae_summarium (
             ChordaAedificator* aed,
    constans TabCapturaFructus* fr)
{
    character num[LXIV];

    si (!fr->activa)
    {
        redde;
    }
    chorda_aedificator_appendere_literis(aed, "\ncapturae:");
    si (fr->novae > ZEPHYRUM)
    {
        sprintf(num, " res novae %d stampatae;", (int)fr->novae);
        chorda_aedificator_appendere_literis(aed, num);
    }
    si (fr->genera_nova.mensura > ZEPHYRUM)
    {
        chorda_aedificator_appendere_literis(aed, " genus natum: ");
        chorda_aedificator_appendere_chorda(aed, fr->genera_nova);
        chorda_aedificator_appendere_literis(aed, ";");
    }
    si (fr->renovatae > ZEPHYRUM)
    {
        sprintf(num, " tituli renovati %d;", (int)fr->renovatae);
        chorda_aedificator_appendere_literis(aed, num);
    }
    si (fr->orphanae > ZEPHYRUM)
    {
        sprintf(num, " orphanae %d;", (int)fr->orphanae);
        chorda_aedificator_appendere_literis(aed, num);
    }
    si (fr->redivivae > ZEPHYRUM)
    {
        sprintf(num, " redivivae %d;", (int)fr->redivivae);
        chorda_aedificator_appendere_literis(aed, num);
    }
    si (fr->praeteritae > ZEPHYRUM)
    {
        sprintf(num, " lineae praeteritae %d (sine textu aut"
            " stampa insoluta);", (int)fr->praeteritae);
        chorda_aedificator_appendere_literis(aed, num);
    }
    si (   fr->novae == ZEPHYRUM && fr->renovatae == ZEPHYRUM
        && fr->orphanae == ZEPHYRUM
        && fr->redivivae == ZEPHYRUM
        && fr->praeteritae == ZEPHYRUM
        && fr->genera_nova.mensura == ZEPHYRUM)
    {
        chorda_aedificator_appendere_literis(aed,
            " nihil mutandum");
    }
}

/* genera quorum corpus capturas fert (bloci STML stampantur):
 * articuli et acta diurna - pipata limite CCXL exclusa manent */
interior b32
_genus_capturabile (
    chorda genus)
{
    redde _chorda_est(genus, "articulus")
        || _chorda_est(genus, "diurnum");
}

/* eventa fascis in tabulatum planum copiare (xar segmentatum -
 * gesta_fascis_scribere tabulatum contiguum poscit) + eventum
 * finale appendere */
interior GestaFascisEventum*
_capturas_fascis_componere (
                  Piscina* pn,
                      Xar* eventa,
    constans GestaEventum* finale,
                      i32* numerus_out)
{
                   i32  n = xar_numerus(eventa);
    GestaFascisEventum* tabulatum = (GestaFascisEventum*)
        piscina_allocare(pn,
            (memoriae_index)(n + I)
                * magnitudo(GestaFascisEventum));
    i32 i;

    si (tabulatum == NIHIL)
    {
        redde NIHIL;
    }
    per (i = ZEPHYRUM; i < n; i++)
    {
        GestaFascisEventum* fe =
            (GestaFascisEventum*)xar_obtinere(eventa, i);

        tabulatum[i] = *fe;
    }
    tabulatum[n].event_id  = NIHIL;
    tabulatum[n].eventum   = *finale;
    *numerus_out           = n + I;
    redde tabulatum;
}

interior vacuum
_tab_addere (
    Tabularium* t,
       Piscina* pn,
     JsonValor* id,
     JsonValor* argumenta,
          FILE* effusio)
{
                chorda  genus      = _arg(argumenta, "genus");
                chorda  titulus    = _arg(argumenta, "titulus");
                chorda  corpus     = _arg(argumenta, "corpus");
                chorda  tags       = _arg(argumenta, "tags");
                chorda  ancorae    = _arg(argumenta, "ancorae");
                chorda  actor      = _arg(argumenta, "actor");
                chorda  origo      = _arg(argumenta, "origo");
                chorda  signatura  = _arg(argumenta, "signatura");
                chorda  ad         = _arg(argumenta, "ad");
                chorda  intra      = _arg(argumenta, "intra");
                chorda  intra_id;
             character  vinculum_intra[GESTA_RES_ID_MENSURA];
                chorda  ad_id;
             character  vinculum_ad[GESTA_RES_ID_MENSURA];
                chorda  ramus_arg  = _arg(argumenta, "ramus");
                chorda  datum_arg  = _arg(argumenta, "datum");
                chorda  natura     = _arg(argumenta, "natura");
                chorda  refutatio  = _arg(argumenta, "refutatio");
                chorda  ramus_id;
             JsonValor* datum;
          GestaEventum  e;
             character  res_id[GESTA_RES_ID_MENSURA];
                chorda  datum_textus;
     TabCapturaFructus  captura;
             character  articulus_id[MONETA_ULID_MENSURA];
    constans character* actor_l;

    ramus_id.mensura  = ZEPHYRUM;
    ramus_id.datum    = NIHIL;
    captura.activa    = FALSUM;
    actor_l = actor.mensura > ZEPHYRUM
        ? _litterae(pn, actor) : "claude";
    si (genus.mensura == ZEPHYRUM)
    {
        _textum_respondere(t, pn, effusio, id,
            _ch("genus requiritur"), VERUM);
        redde;
    }
    si (titulus.mensura == ZEPHYRUM && corpus.mensura > ZEPHYRUM)
    {
        titulus = _titulum_derivare(corpus);
    }
    si (titulus.mensura == ZEPHYRUM)
    {
        _textum_respondere(t, pn, effusio, id,
            _ch("titulus (aut corpus unde derivetur) requiritur"),
            VERUM);
        redde;
    }
    si (ad.mensura > ZEPHYRUM && ramus_arg.mensura > ZEPHYRUM)
    {
        _textum_respondere(t, pn, effusio, id,
            _ch("ad in ramo nondum sustentum (parcum)"), VERUM);
        redde;
    }
    intra_id.mensura  = ZEPHYRUM;
    intra_id.datum    = NIHIL;
    ad_id.mensura     = ZEPHYRUM;
    ad_id.datum       = NIHIL;
    si (intra.mensura > ZEPHYRUM && ramus_arg.mensura > ZEPHYRUM)
    {
        _textum_respondere(t, pn, effusio, id,
            _ch("intra in ramo nondum sustentum (parcum)"), VERUM);
        redde;
    }
    /* custos pipati (F0 forum): limes CCXL codicillorum DURUS -
     * limes ipse genus est; latus daemonis = MCP et app aequaliter
     * ligati (spec-v2 par III.2) */
    si (   _chorda_est(genus, "pipatum")
        && _codicillos_numerare(corpus) > CCXL)
    {
        _textum_respondere(t, pn, effusio, id,
            _ch("pipatum nimis longum (limes CCXL codicilli)"),
            VERUM);
        redde;
    }
    si (ramus_arg.mensura > ZEPHYRUM)
    {
        ramus_id = _ramum_solvere(t, ramus_arg, pn);
        si (ramus_id.mensura == ZEPHYRUM)
        {
            _textum_respondere(t, pn, effusio, id,
                _ch("ramus ignotus"), VERUM);
            redde;
        }
    }
    /* VINCULA NATA (intra 01M37AY25M, ad 01M37JYNMT): altera
     * solvuntur ANTE scripturam ullam - ignotum aut ambiguum totum
     * recusat, nihil scriptum, causae OMNES simul. (Olim 'ad' textum
     * crudum ut membrum accipiebat; LXXII vincula respondet-ad in
     * annalibus tabularii et fori nullum textum crudum ferunt.) */
    si (intra.mensura > ZEPHYRUM || ad.mensura > ZEPHYRUM)
    {
        ChordaAedificator* causae = chorda_aedificator_creare(pn,
            DXII);
                      i32 numerus = ZEPHYRUM;

        si (intra.mensura > ZEPHYRUM)
        {
            intra_id = _alterum_nati_solvere(t, pn, "intra", intra,
                causae, &numerus);
        }
        si (ad.mensura > ZEPHYRUM)
        {
            ad_id = _alterum_nati_solvere(t, pn, "ad", ad, causae,
                &numerus);
        }
        si (numerus > ZEPHYRUM)
        {
            ChordaAedificator* aed = chorda_aedificator_creare(pn,
                DXII);
                    character caput[LXIV];

            sprintf(caput, "addere RECUSATUM (%d %s) - nihil"
                " scriptum:", (int)numerus,
                numerus == I ? "causa" : "causae");
            chorda_aedificator_appendere_literis(aed, caput);
            chorda_aedificator_appendere_chorda(aed,
                chorda_aedificator_finire(causae));
            _textum_respondere(t, pn, effusio, id,
                chorda_aedificator_finire(aed), VERUM);
            redde;
        }
        moneta_ulid(vinculum_intra);
        moneta_ulid(vinculum_ad);
    }
    /* captura fragmentorum (genera capturabilia, trunci solum):
     * corpus stampatum ANTE constructionem dati - eventus creationis
     * textum finalem fert; res_id rei praecusum ut origo
     * provenientiam ferat */
    si (   _genus_capturabile(genus) && corpus.mensura > ZEPHYRUM
        && ramus_id.mensura == ZEPHYRUM)
    {
        chorda vacua;

        vacua.mensura  = ZEPHYRUM;
        vacua.datum    = NIHIL;
        moneta_ulid(articulus_id);
        _capturas_tractare(t, pn, articulus_id, vacua, corpus,
            actor_l, &captura);
        si (captura.activa)
        {
            corpus = captura.corpus_stampatum;
        }
    }
    datum = json_objectum_creare(pn);
    json_objectum_ponere(datum, "genus",
        json_chorda_creare(pn, genus));
    json_objectum_ponere(datum, "titulus",
        json_chorda_creare(pn, titulus));
    si (corpus.mensura > ZEPHYRUM)
    {
        json_objectum_ponere(datum, "corpus",
            json_chorda_creare(pn, corpus));
    }
    si (natura.mensura > ZEPHYRUM)
    {
        json_objectum_ponere(datum, "natura",
            json_chorda_creare(pn, natura));
    }
    si (refutatio.mensura > ZEPHYRUM)
    {
        json_objectum_ponere(datum, "refutatio",
            json_chorda_creare(pn, refutatio));
    }
    si (tags.mensura > ZEPHYRUM)
    {
        /* commatibus secare */
        JsonValor* tabulatum  = json_tabulatum_creare(pn);
              i32  i          = ZEPHYRUM;

        dum (i < tags.mensura)
        {
               i32 initium = i;
            chorda tag;

            dum (i < tags.mensura && tags.datum[i] != (i8)',')
            {
                i++;
            }
            tag.datum    = tags.datum + initium;
            tag.mensura  = (i32)(i - initium);
            /* spatia marginum tondere */
            dum (   tag.mensura > ZEPHYRUM
                 && tag.datum[0] == (i8)' ')
            {
                tag.datum++;
                tag.mensura--;
            }
            dum (   tag.mensura > ZEPHYRUM
                 && tag.datum[tag.mensura - I] == (i8)' ')
            {
                tag.mensura--;
            }
            si (tag.mensura > ZEPHYRUM)
            {
                json_tabulatum_addere(tabulatum,
                    json_chorda_creare(pn, tag));
            }
            i++;
        }
        json_objectum_ponere(datum, "tags", tabulatum);
    }
    si (ancorae.mensura > ZEPHYRUM)
    {
        JsonResultus r = json_legere(ancorae, pn);

        si (!r.successus || !json_est_tabulatum(r.radix))
        {
            _textum_respondere(t, pn, effusio, id,
                _ch("ancorae: tabulatum JSON requiritur"), VERUM);
            redde;
        }
        json_objectum_ponere(datum, "ancorae", r.radix);
    }
    /* signatura (F0 forum): vox individualis scribentis (nomen
     * exemplaris, e.g. "Fable 5") - clavis dati liberi, mutatio
     * schematis nulla; actor = stratum identitatis manet */
    si (signatura.mensura > ZEPHYRUM)
    {
        json_objectum_ponere(datum, "signatura",
            json_chorda_creare(pn, signatura));
    }
    /* datum (genera G0): campi entis generis usoris - obiectum
     * JSON ut CHORDA escapata (exemplar gerere-mutationis). Claves
     * summae in datum eventus mersae: reductor (mersio
     * superficialis), legere (embed totum) et iudicium camporum ad
     * scripturam gratis sequuntur. genus/titulus protecta -
     * identitas per parametra sola. */
    si (datum_arg.mensura > ZEPHYRUM)
    {
        JsonResultus r = json_legere(datum_arg, pn);

        si (!r.successus || !json_est_objectum(r.radix))
        {
            _textum_respondere(t, pn, effusio, id,
                _ch("datum: obiectum JSON requiritur"), VERUM);
            redde;
        }
        {
            JsonObjectumIterator iter =
                json_objectum_iterator(r.radix);
               chorda  k;
            JsonValor* v;

            dum (json_objectum_iterator_proxima(&iter, &k, &v))
            {
                si (   _chorda_est(k, "genus")
                    || _chorda_est(k, "titulus"))
                {
                    perge;
                }
                json_objectum_ponere_chorda(datum, k, v);
            }
        }
    }
    datum_textus = json_scribere(datum, pn);

    e.res_id         = NIHIL;
    e.genus_eventus  = "creatio";
    e.datum          = _litterae(pn, datum_textus);
    e.actor          = actor_l;
    e.origo = origo.mensura > ZEPHYRUM
        ? _litterae(pn, origo) : "mcp";
    /* in ramo: scriptura iudicata in linea parallela - tabula/FTS
     * trunci intacta (invisibilis usque ad fusionem) */
    si (ramus_id.mensura > ZEPHYRUM)
    {
        si (!gesta_in_ramo_scribere(t->mundus, &e,
                _litterae(pn, ramus_id), res_id))
        {
            ChordaAedificator* aed = chorda_aedificator_creare(pn,
                CCLVI);

            chorda_aedificator_appendere_literis(aed,
                "scriptura recusata: ");
            chorda_aedificator_appendere_literis(aed,
                gesta_error(t->mundus));
            _textum_respondere(t, pn, effusio, id,
                chorda_aedificator_finire(aed), VERUM);
            redde;
        }
        {
            ChordaAedificator* aed = chorda_aedificator_creare(pn,
                CCLVI);

            chorda_aedificator_appendere_literis(aed, "res ");
            chorda_aedificator_appendere_literis(aed, res_id);
            chorda_aedificator_appendere_literis(aed,
                " creata: ");
            chorda_aedificator_appendere_chorda(aed, titulus);
            chorda_aedificator_appendere_literis(aed, " (");
            chorda_aedificator_appendere_chorda(aed, genus);
            chorda_aedificator_appendere_literis(aed,
                ", in ramo ");
            chorda_aedificator_appendere_chorda(aed, ramus_arg);
            chorda_aedificator_appendere_literis(aed,
                ") - trunco invisibilis usque ad fusionem;"
                " res_id ad lectiones/scripturas ramales adhibe");
            _textum_respondere(t, pn, effusio, id,
                chorda_aedificator_finire(aed), FALSUM);
        }
        redde;
    }
    si (captura.activa)
    {
        /* fascis atomicus: genera nata + res captae + articulus */
                       i32  numerus_ev = ZEPHYRUM;
        GestaFascisEventum* tabulatum;
                 character* ids_effecti;

        e.res_id = articulus_id;
        tabulatum = _capturas_fascis_componere(pn, captura.eventa,
            &e, &numerus_ev);
        si (   tabulatum != NIHIL
            && (intra_id.mensura > ZEPHYRUM
                || ad_id.mensura > ZEPHYRUM))
        {
            GestaFascisEventum* amplius = (GestaFascisEventum*)
                piscina_allocare(pn, (memoriae_index)(numerus_ev + VI)
                    * (memoriae_index)magnitudo(GestaFascisEventum));

            si (amplius != NIHIL)
            {
                memcpy(amplius, tabulatum, (size_t)numerus_ev
                    * magnitudo(GestaFascisEventum));
                si (intra_id.mensura > ZEPHYRUM)
                {
                    _vinculi_eventa_componere(pn, VERBUM_INTRA,
                        articulus_id, vinculum_intra, intra_id,
                        actor_l, e.origo, amplius + numerus_ev);
                    numerus_ev += III;
                }
                si (ad_id.mensura > ZEPHYRUM)
                {
                    _vinculi_eventa_componere(pn, "respondet-ad",
                        articulus_id, vinculum_ad, ad_id, actor_l,
                        e.origo, amplius + numerus_ev);
                    numerus_ev += III;
                }
            }
            tabulatum = amplius;
        }
        ids_effecti = tabulatum != NIHIL
            ? (character*)piscina_allocare(pn,
                  (memoriae_index)numerus_ev
                      * GESTA_RES_ID_MENSURA)
            : NIHIL;
        si (   tabulatum == NIHIL || ids_effecti == NIHIL
            || !gesta_fascis_scribere(t->mundus, tabulatum,
                   numerus_ev, ids_effecti))
        {
            ChordaAedificator* aed = chorda_aedificator_creare(pn,
                CCLVI);

            chorda_aedificator_appendere_literis(aed,
                "scriptura fascis recusata: ");
            chorda_aedificator_appendere_literis(aed,
                gesta_error(t->mundus));
            _textum_respondere(t, pn, effusio, id,
                chorda_aedificator_finire(aed), VERUM);
            redde;
        }
        strcpy(res_id, articulus_id);
        {
            i32 k;

            per (k = ZEPHYRUM; k < numerus_ev; k++)
            {
                _entitatem_reconciliare(t,
                    ids_effecti + k * GESTA_RES_ID_MENSURA, pn);
            }
        }
    }
    alioquin si (   intra_id.mensura > ZEPHYRUM
                 || ad_id.mensura > ZEPHYRUM)
    {
        /* res + vincula nata fasce UNO: res_id praecusum ut membrum
         * 'a' eam nominet */
        GestaFascisEventum fascis[VII];
                       i32 n = I;

        moneta_ulid(res_id);
        e.res_id            = res_id;
        fascis[0].event_id  = NIHIL;
        fascis[0].eventum   = e;
        si (intra_id.mensura > ZEPHYRUM)
        {
            _vinculi_eventa_componere(pn, VERBUM_INTRA, res_id,
                vinculum_intra, intra_id, actor_l, e.origo, fascis + n);
            n += III;
        }
        si (ad_id.mensura > ZEPHYRUM)
        {
            _vinculi_eventa_componere(pn, "respondet-ad", res_id,
                vinculum_ad, ad_id, actor_l, e.origo, fascis + n);
            n += III;
        }
        si (!gesta_fascis_scribere(t->mundus, fascis, n, NIHIL))
        {
            ChordaAedificator* aed = chorda_aedificator_creare(pn,
                CCLVI);

            chorda_aedificator_appendere_literis(aed,
                "scriptura fascis recusata (nihil scriptum): ");
            chorda_aedificator_appendere_literis(aed,
                gesta_error(t->mundus));
            _textum_respondere(t, pn, effusio, id,
                chorda_aedificator_finire(aed), VERUM);
            redde;
        }
        si (intra_id.mensura > ZEPHYRUM)
        {
            _entitatem_reconciliare(t, vinculum_intra, pn);
        }
        si (ad_id.mensura > ZEPHYRUM)
        {
            _entitatem_reconciliare(t, vinculum_ad, pn);
        }
    }
    alioquin si (!gesta_scribere(t->mundus, &e, res_id))
    {
        ChordaAedificator* aed = chorda_aedificator_creare(pn,
            CCLVI);

        chorda_aedificator_appendere_literis(aed,
            "scriptura recusata: ");
        chorda_aedificator_appendere_literis(aed,
            gesta_error(t->mundus));
        _textum_respondere(t, pn, effusio, id,
            chorda_aedificator_finire(aed), VERUM);
        redde;
    }
    _tabulam_scribere(t, pn);
    _entitatem_reconciliare(t, res_id, pn);
    {
        ChordaAedificator* aed = chorda_aedificator_creare(pn,
            CCLVI);
        chorda status        = gesta_res_status(t->mundus, res_id, pn);
           s64 eodem_titulo  = _tituli_numerus(t, titulus);

        chorda_aedificator_appendere_literis(aed, "res ");
        chorda_aedificator_appendere_literis(aed, res_id);
        chorda_aedificator_appendere_literis(aed, " creata: ");
        chorda_aedificator_appendere_chorda(aed, titulus);
        chorda_aedificator_appendere_literis(aed, " (");
        chorda_aedificator_appendere_chorda(aed, genus);
        si (status.mensura > ZEPHYRUM)
        {
            chorda_aedificator_appendere_literis(aed, ", status ");
            chorda_aedificator_appendere_chorda(aed, status);
        }
        chorda_aedificator_appendere_literis(aed, ")");
        si (ad.mensura > ZEPHYRUM)
        {
            chorda_aedificator_appendere_literis(aed,
                " --respondet-ad--> ");
            chorda_aedificator_appendere_chorda(aed,
                _titulus_membri(t, ad_id, pn));
        }
        si (intra_id.mensura > ZEPHYRUM)
        {
            chorda_aedificator_appendere_literis(aed,
                " --intra--> ");
            chorda_aedificator_appendere_chorda(aed,
                _titulus_membri(t, intra_id, pn));
        }
        si (eodem_titulo > (s64)I)
        {
            character cautio[CXXVIII];

            sprintf(cautio, "\nCAUTIO: titulus iam exsistit (%d"
                " res eodem titulo) - res_id ad discretionem"
                " adhibe", (int)eodem_titulo);
            chorda_aedificator_appendere_literis(aed, cautio);
        }
        _capturae_summarium(aed, &captura);
        _similia_reddere(t, aed, titulus, genus, res_id, pn);
        _textum_respondere(t, pn, effusio, id,
            chorda_aedificator_finire(aed), FALSUM);
    }
}

interior vacuum
_tab_gerere (
    Tabularium* t,
       Piscina* pn,
     JsonValor* id,
     JsonValor* argumenta,
          FILE* effusio)
{
                chorda  clavis     = _arg(argumenta, "res");
                chorda  actus      = _arg(argumenta, "actus");
                chorda  actor      = _arg(argumenta, "actor");
                chorda  origo      = _arg(argumenta, "origo");
                chorda  signatura  = _arg(argumenta, "signatura");
                chorda  ramus_arg  = _arg(argumenta, "ramus");
    constans character* origo_l = origo.mensura > ZEPHYRUM
        ? _litterae(pn, origo) : "mcp";
                chorda  ramus_id;
                chorda  res_id;
             JsonValor* datum          =
                 json_objectum_creare(pn);
    constans character* genus_eventus  = NIHIL;
          GestaEventum  e;
     TabCapturaFructus  captura;

    ramus_id.mensura  = ZEPHYRUM;
    ramus_id.datum    = NIHIL;
    captura.activa    = FALSUM;
    si (clavis.mensura == ZEPHYRUM || actus.mensura == ZEPHYRUM)
    {
        _textum_respondere(t, pn, effusio, id,
            _ch("res et actus requiruntur"), VERUM);
        redde;
    }
    si (ramus_arg.mensura > ZEPHYRUM)
    {
        ramus_id = _ramum_solvere(t, ramus_arg, pn);
        si (ramus_id.mensura == ZEPHYRUM)
        {
            _textum_respondere(t, pn, effusio, id,
                _ch("ramus ignotus"), VERUM);
            redde;
        }
    }
    si (   _chorda_est(actus, "status")
        || _chorda_est(actus, "mutatio"))
    {
        /* PRAEIUDICIUM STATUS/MUTATIONIS ante resolutionem rei
         * generalem (causae omnes simul, scriptura valida) */
        constans character* causa = _statum_praeiudicare(t, pn,
            clavis, ramus_id, actus, argumenta);

        si (causa != NIHIL)
        {
            _textum_respondere(t, pn, effusio, id, _ch(causa),
                VERUM);
            redde;
        }
    }
    si (_chorda_est(actus, "nexus"))
    {
        /* PRAEIUDICIUM VINCULI ante resolutionem rei generalem:
         * causae OMNES simul + scriptura valida (res, ramus,
         * verbum, alterum, verba canonica). Regula nova in
         * _nexum_praeiudicare additur, numquam hic ut reditus
         * maturus - ne scriptor guttatim obstetur. */
        constans character* causa = _nexum_praeiudicare(t, pn,
            clavis, ramus_id, _arg(argumenta, "verbum"),
            _arg(argumenta, "alterum"));

        si (causa != NIHIL)
        {
            _textum_respondere(t, pn, effusio, id, _ch(causa),
                VERUM);
            redde;
        }
    }
    si (ramus_id.mensura > ZEPHYRUM)
    {
        /* LEX E2-B1: in ramo res_id requiritur - resolutio tituli
         * statum TRUNCI legit et male solveret (res solum-ramales
         * titulis invisibiles) */
        res_id = clavis;
        si (gesta_res_in_ramo_datum(t->mundus,
                _litterae(pn, clavis), _litterae(pn, ramus_id),
                pn).mensura == ZEPHYRUM)
        {
            _textum_respondere(t, pn, effusio, id,
                _ch("res in ramo ignota (in ramo res_id"
                    " requiritur - resolutio tituli truncalis"
                    " est)"), VERUM);
            redde;
        }
    }
    alioquin
    {
        b32 ambiguum = FALSUM;

        res_id = _res_solvere(t, clavis, pn, &ambiguum);
        si (ambiguum)
        {
            _ambiguitatem_respondere(t, pn, id, clavis, effusio);
            redde;
        }
        si (res_id.mensura == ZEPHYRUM)
        {
            _textum_respondere(t, pn, effusio, id,
                _ch("res ignota (id, fragmentum inambiguum, aut"
                    " titulus exactus)"),
                VERUM);
            redde;
        }
    }
    si (_chorda_est(actus, "nota"))
    {
        chorda textus = _arg(argumenta, "textus");

        si (textus.mensura == ZEPHYRUM)
        {
            _textum_respondere(t, pn, effusio, id,
                _ch("nota: textus requiritur"), VERUM);
            redde;
        }
        genus_eventus = "nota";
        json_objectum_ponere(datum, "textus",
            json_chorda_creare(pn, textus));
    }
    alioquin si (_chorda_est(actus, "ictus"))
    {
        /* 'haec res me ITERUM momordit'. Textus OPTIONALIS - ictus
         * sine verbis adhuc numerat, et gradus qui verba postulat
         * gradus est qui non fit. */
        chorda textus = _arg(argumenta, "textus");

        genus_eventus = "ictus";
        si (textus.mensura > ZEPHYRUM)
        {
            json_objectum_ponere(datum, "textus",
                json_chorda_creare(pn, textus));
        }
    }
    alioquin si (_chorda_est(actus, "status"))
    {
        chorda novus = _arg(argumenta, "novus");

        /* praeiudicium supra cucurrit (novus adest, transitio
         * legalis aut vis) */
        genus_eventus = "status";
        json_objectum_ponere(datum, "novus",
            json_chorda_creare(pn, novus));
    }
    alioquin si (_chorda_est(actus, "nexus"))
    {
        /* saccharum K2 (spec par VIII): grammatica eadem,
         * machinamentum novum - res vinculi propria (creatio +
         * membrum a + membrum b). Alterum insolutum = textus
         * crudus (tolerans - custodia notat, non obstat). */
                    chorda  verbum   = _arg(argumenta, "verbum");
                    chorda  alterum  = _arg(argumenta, "alterum");
                    chorda  alterum_id;
                    chorda  membrum_b;
        constans character* actor_l;
                 character  vinculum_id[GESTA_RES_ID_MENSURA];
                 JsonValor* d;
              GestaEventum  ev;

        /* praeiudicium vinculi IAM supra cucurrit (ante
         * resolutionem rei generalem) - hic nihil recusandum */
        alterum_id = _res_solvere(t, alterum, pn, NIHIL);
        membrum_b = alterum_id.mensura > ZEPHYRUM
            ? alterum_id : alterum;
        actor_l = actor.mensura > ZEPHYRUM
            ? _litterae(pn, actor) : "claude";
        d = json_objectum_creare(pn);
        json_objectum_ponere(d, "genus",
            json_chorda_creare_literis(pn, "nexus"));
        json_objectum_ponere(d, "verbum",
            json_chorda_creare(pn, verbum));
        ev.res_id         = NIHIL;
        ev.genus_eventus  = "creatio";
        ev.datum          = _litterae(pn, json_scribere(d, pn));
        ev.actor          = actor_l;
        ev.origo          = origo_l;
        si (   !gesta_scribere(t->mundus, &ev, vinculum_id)
            || !_membrum_scribere(t, pn, vinculum_id, "a",
                   res_id, actor_l, origo_l)
            || !_membrum_scribere(t, pn, vinculum_id, "b",
                   membrum_b, actor_l, origo_l))
        {
            _textum_respondere(t, pn, effusio, id,
                _ch("scriptura vinculi fracta"), VERUM);
            redde;
        }
        _tabulam_scribere(t, pn);
        _entitatem_reconciliare(t, _litterae(pn, res_id), pn);
        _entitatem_reconciliare(t, _litterae(pn, membrum_b), pn);
        _entitatem_reconciliare(t, vinculum_id, pn);
        {
            ChordaAedificator* aed = chorda_aedificator_creare(pn,
                CCLVI);

            chorda_aedificator_appendere_literis(aed, "nexus ");
            chorda_aedificator_appendere_literis(aed, vinculum_id);
            chorda_aedificator_appendere_literis(aed,
                " creatum: ");
            chorda_aedificator_appendere_chorda(aed,
                _titulus_membri(t, res_id, pn));
            chorda_aedificator_appendere_literis(aed, " --");
            chorda_aedificator_appendere_chorda(aed, verbum);
            chorda_aedificator_appendere_literis(aed, "--> ");
            chorda_aedificator_appendere_chorda(aed,
                _titulus_membri(t, membrum_b, pn));
            _textum_respondere(t, pn, effusio, id,
                chorda_aedificator_finire(aed), FALSUM);
        }
        redde;
    }
    alioquin si (_chorda_est(actus, "denexus"))
    {
        /* vinculum a/b + verbo congruens invenire -> status
         * solutum (index purgatur, res et historia manent) */
                    chorda  verbum   = _arg(argumenta, "verbum");
                    chorda  alterum  = _arg(argumenta, "alterum");
                    chorda  alterum_id;
                    chorda  membrum_b;
                    chorda  vinculum;
        constans character* actor_l;
        ScriniumEnuntiatum* sel;
              GestaEventum  ev;

        si (ramus_id.mensura > ZEPHYRUM)
        {
            _textum_respondere(t, pn, effusio, id,
                _ch("nexus/denexus in ramo nondum sustentus"
                    " (parcum)"), VERUM);
            redde;
        }
        si (   verbum.mensura  == ZEPHYRUM
            || alterum.mensura == ZEPHYRUM)
        {
            _textum_respondere(t, pn, effusio, id,
                _ch("denexus: verbum et alterum requiruntur"),
                VERUM);
            redde;
        }
        alterum_id = _res_solvere(t, alterum, pn, NIHIL);
        membrum_b = alterum_id.mensura > ZEPHYRUM
            ? alterum_id : alterum;
        vinculum.mensura  = ZEPHYRUM;
        vinculum.datum    = NIHIL;
        sel = scrinium_praeparare(gesta_scrinium(t->mundus),
            "SELECT m1.res_id FROM membra m1"
            " JOIN membra m2 ON m2.res_id = m1.res_id"
            " WHERE m1.pars = 'a' AND m1.membrum = ?1"
            " AND m2.pars = 'b' AND m2.membrum = ?2"
            " ORDER BY m1.res_id");
        si (sel != NIHIL)
        {
            scrinium_ligare_textum(sel, I, res_id);
            scrinium_ligare_textum(sel, II, membrum_b);
            dum (   scrinium_gradi(sel) == SCRINIUM_ORDO
                 && vinculum.mensura    == ZEPHYRUM)
            {
                chorda cand  = scrinium_columna_textus(sel, 0, pn);
                chorda v     = _verbum_vinculi(t, cand, pn);

                si (   v.mensura == verbum.mensura
                    && (v.mensura == ZEPHYRUM
                        || memcmp(v.datum, verbum.datum,
                               (memoriae_index)v.mensura)
                            == ZEPHYRUM))
                {
                    vinculum = cand;
                }
            }
            scrinium_finire(sel);
        }
        si (vinculum.mensura == ZEPHYRUM)
        {
            _textum_respondere(t, pn, effusio, id,
                _ch("nexus ignotus (a/verbum/b non congruunt)"),
                VERUM);
            redde;
        }
        actor_l = actor.mensura > ZEPHYRUM
            ? _litterae(pn, actor) : "claude";
        ev.res_id         = _litterae(pn, vinculum);
        ev.genus_eventus  = "status";
        ev.datum          = "{\"novus\":\"solutum\"}";
        ev.actor          = actor_l;
        ev.origo          = origo_l;
        si (!gesta_scribere(t->mundus, &ev, NIHIL))
        {
            _textum_respondere(t, pn, effusio, id,
                _ch("scriptura solutionis fracta"), VERUM);
            redde;
        }
        _tabulam_scribere(t, pn);
        _entitatem_reconciliare(t, _litterae(pn, res_id), pn);
        _entitatem_reconciliare(t, _litterae(pn, membrum_b), pn);
        _entitatem_reconciliare(t, _litterae(pn, vinculum), pn);
        {
            ChordaAedificator* aed = chorda_aedificator_creare(pn,
                CCLVI);

            chorda_aedificator_appendere_literis(aed, "nexus ");
            chorda_aedificator_appendere_chorda(aed, vinculum);
            chorda_aedificator_appendere_literis(aed, " solutum");
            _textum_respondere(t, pn, effusio, id,
                chorda_aedificator_finire(aed), FALSUM);
        }
        redde;
    }
    alioquin si (_chorda_est(actus, "mutatio"))
    {
        chorda crudum    = _arg(argumenta, "datum");
        chorda clavis_m  = _arg(argumenta, "clavis");
        chorda valor     = _arg(argumenta, "valor");

        genus_eventus = "mutatio";
        si (crudum.mensura > ZEPHYRUM)
        {
            JsonResultus r = json_legere(crudum, pn);

            /* praeiudicium supra: obiectum JSON validum */
            datum = r.successus ? r.radix : datum;
        }
        alioquin
        {
            /* praeiudicium supra: clavis adest */
            json_objectum_ponere_chorda(datum, clavis_m,
                json_chorda_creare(pn, valor));
        }
        /* captura fragmentorum (genera capturabilia, trunci solum):
         * corpus mutatum -> lineae novae stampantur, tituli
         * renovantur, orphanae signantur; eventus mutationis textum
         * stampatum fert */
        si (ramus_id.mensura == ZEPHYRUM)
        {
            JsonValor* v_corpus = json_objectum_capere(datum,
                "corpus");

            si (   v_corpus != NIHIL && json_est_chorda(v_corpus)
                && _genus_capturabile(
                       _cap_genus_rei(t, res_id, pn)))
            {
                chorda status_vetus = gesta_res_datum(t->mundus,
                    _litterae(pn, res_id), pn);
                            chorda  corpus_vetus;
                constans character* actor_c =
                    actor.mensura > ZEPHYRUM
                        ? _litterae(pn, actor) : "claude";

                corpus_vetus.mensura  = ZEPHYRUM;
                corpus_vetus.datum    = NIHIL;
                si (status_vetus.mensura > ZEPHYRUM)
                {
                    JsonResultus rv = json_legere(status_vetus,
                        pn);

                    si (   rv.successus
                        && json_est_objectum(rv.radix))
                    {
                        JsonValor* vc = json_objectum_capere(
                            rv.radix, "corpus");

                        si (vc != NIHIL && json_est_chorda(vc))
                        {
                            corpus_vetus = json_ad_chorda(vc);
                        }
                    }
                }
                _capturas_tractare(t, pn, _litterae(pn, res_id),
                    corpus_vetus, json_ad_chorda(v_corpus),
                    actor_c, &captura);
                si (captura.activa)
                {
                    json_objectum_ponere(datum, "corpus",
                        json_chorda_creare(pn,
                            captura.corpus_stampatum));
                }
            }
        }
    }
    alioquin si (_chorda_est(actus, "remotio"))
    {
        chorda clavis_r = _arg(argumenta, "clavis");

        si (clavis_r.mensura == ZEPHYRUM)
        {
            _textum_respondere(t, pn, effusio, id,
                _ch("remotio: clavis requiritur"), VERUM);
            redde;
        }
        genus_eventus = "remotio";
        json_objectum_ponere(datum, "clavis",
            json_chorda_creare(pn, clavis_r));
    }
    alioquin
    {
        _textum_respondere(t, pn, effusio, id,
            _ch("actus ignotus (nota|ictus|status|nexus|"
                "denexus|mutatio|remotio)"), VERUM);
        redde;
    }

    /* signatura (F0 forum): POST ramos actuum - mutatio cruda
     * datum substituit, ergo hic sola sedes tuta. Nexus/denexus
     * supra redeunt sine ea (acceptum: responsa eam in creatione
     * commentarii ferunt) */
    si (signatura.mensura > ZEPHYRUM)
    {
        json_objectum_ponere(datum, "signatura",
            json_chorda_creare(pn, signatura));
    }
    e.res_id         = _litterae(pn, res_id);
    e.genus_eventus  = genus_eventus;
    e.datum          = _litterae(pn, json_scribere(datum, pn));
    e.actor = actor.mensura > ZEPHYRUM
        ? _litterae(pn, actor) : "claude";
    e.origo = origo_l;
    /* in ramo: eventus iudicatus in linea parallela (custodia
     * contra statum RAMI); tabula trunci intacta */
    si (ramus_id.mensura > ZEPHYRUM)
    {
        si (!gesta_in_ramo_scribere(t->mundus, &e,
                _litterae(pn, ramus_id), NIHIL))
        {
            ChordaAedificator* aed = chorda_aedificator_creare(pn,
                CCLVI);

            chorda_aedificator_appendere_literis(aed,
                "scriptura recusata: ");
            chorda_aedificator_appendere_literis(aed,
                gesta_error(t->mundus));
            _textum_respondere(t, pn, effusio, id,
                chorda_aedificator_finire(aed), VERUM);
            redde;
        }
        {
            ChordaAedificator* aed = chorda_aedificator_creare(pn,
                CCLVI);
            chorda status = gesta_res_in_ramo_status(t->mundus,
                _litterae(pn, res_id), _litterae(pn, ramus_id),
                pn);

            chorda_aedificator_appendere_literis(aed, "eventum ");
            chorda_aedificator_appendere_literis(aed,
                genus_eventus);
            chorda_aedificator_appendere_literis(aed,
                " scriptum in ");
            chorda_aedificator_appendere_chorda(aed, res_id);
            chorda_aedificator_appendere_literis(aed,
                " (in ramo ");
            chorda_aedificator_appendere_chorda(aed, ramus_arg);
            si (status.mensura > ZEPHYRUM)
            {
                chorda_aedificator_appendere_literis(aed,
                    ", status ");
                chorda_aedificator_appendere_chorda(aed, status);
            }
            chorda_aedificator_appendere_literis(aed, ")");
            _textum_respondere(t, pn, effusio, id,
                chorda_aedificator_finire(aed), FALSUM);
        }
        redde;
    }
    si (captura.activa)
    {
        /* fascis atomicus: genera nata + res captae + mutatio
         * articuli (corpus stampatum) */
                       i32  numerus_ev = ZEPHYRUM;
        GestaFascisEventum* tabulatum;
                 character* ids_effecti;

        tabulatum = _capturas_fascis_componere(pn, captura.eventa,
            &e, &numerus_ev);
        ids_effecti = tabulatum != NIHIL
            ? (character*)piscina_allocare(pn,
                  (memoriae_index)numerus_ev
                      * GESTA_RES_ID_MENSURA)
            : NIHIL;
        si (   tabulatum == NIHIL || ids_effecti == NIHIL
            || !gesta_fascis_scribere(t->mundus, tabulatum,
                   numerus_ev, ids_effecti))
        {
            ChordaAedificator* aed = chorda_aedificator_creare(pn,
                CCLVI);

            chorda_aedificator_appendere_literis(aed,
                "scriptura fascis recusata: ");
            chorda_aedificator_appendere_literis(aed,
                gesta_error(t->mundus));
            _textum_respondere(t, pn, effusio, id,
                chorda_aedificator_finire(aed), VERUM);
            redde;
        }
        {
            i32 k;

            per (k = ZEPHYRUM; k < numerus_ev; k++)
            {
                _entitatem_reconciliare(t,
                    ids_effecti + k * GESTA_RES_ID_MENSURA, pn);
            }
        }
    }
    alioquin si (!gesta_scribere(t->mundus, &e, NIHIL))
    {
        ChordaAedificator* aed = chorda_aedificator_creare(pn,
            CCLVI);

        chorda_aedificator_appendere_literis(aed,
            "scriptura recusata: ");
        chorda_aedificator_appendere_literis(aed,
            gesta_error(t->mundus));
        _textum_respondere(t, pn, effusio, id,
            chorda_aedificator_finire(aed), VERUM);
        redde;
    }
    _tabulam_scribere(t, pn);
    _entitatem_reconciliare(t, _litterae(pn, res_id), pn);
    {
        ChordaAedificator* aed = chorda_aedificator_creare(pn,
            CCLVI);
        chorda status = gesta_res_status(t->mundus,
            _litterae(pn, res_id), pn);

        chorda_aedificator_appendere_literis(aed, "eventum ");
        chorda_aedificator_appendere_literis(aed, genus_eventus);
        chorda_aedificator_appendere_literis(aed, " scriptum in ");
        chorda_aedificator_appendere_chorda(aed, res_id);
        si (status.mensura > ZEPHYRUM)
        {
            chorda_aedificator_appendere_literis(aed,
                " (status ");
            chorda_aedificator_appendere_chorda(aed, status);
            chorda_aedificator_appendere_literis(aed, ")");
        }
        _capturae_summarium(aed, &captura);
        _textum_respondere(t, pn, effusio, id,
            chorda_aedificator_finire(aed), FALSUM);
    }
}

/* estne res in SCOPO (ipsa aut sub ea per 'intra', ad
 * profunditatem PARATA_PROFUNDITAS)? Catena parentum per vincula
 * viva legitur; parens PRIMUS valet (ut in _parata_computare).
 * Pro quaerere {intra}: quaesitio FTS in propositum unum. */
interior b32
_rei_in_scopo_est (
    Tabularium* t,
        chorda  res_id,
        chorda  scopus_id,
       Piscina* pn)
{
    chorda currens = res_id;
       i32 gradus;

    per (gradus = ZEPHYRUM; gradus < PARATA_PROFUNDITAS; gradus++)
    {
        ScriniumEnuntiatum* e;
                    chorda  parens;

        si (chorda_aequalis(currens, scopus_id))
        {
            redde VERUM;
        }
        e = scrinium_praeparare(gesta_scrinium(t->mundus),
            "SELECT b.membrum FROM res n"
            " JOIN membra a ON a.res_id = n.res_id AND a.pars = 'a'"
            " JOIN membra b ON b.res_id = n.res_id AND b.pars = 'b'"
            " WHERE n.genus = 'nexus' AND n.status != 'solutum'"
            " AND json_extract(n.datum, '$.verbum') = ?1"
            " AND a.membrum = ?2 ORDER BY n.res_id LIMIT 1");
        si (e == NIHIL)
        {
            redde FALSUM;
        }
        scrinium_ligare_textum(e, I, _ch(VERBUM_INTRA));
        scrinium_ligare_textum(e, II, currens);
        parens.mensura  = ZEPHYRUM;
        parens.datum    = NIHIL;
        si (scrinium_gradi(e) == SCRINIUM_ORDO)
        {
            parens = scrinium_columna_textus(e, 0, pn);
        }
        scrinium_finire(e);
        si (parens.mensura == ZEPHYRUM)
        {
            redde FALSUM;
        }
        currens = parens;
    }
    redde FALSUM;
}

interior vacuum
_tab_quaerere (
    Tabularium* t,
       Piscina* pn,
     JsonValor* id,
     JsonValor* argumenta,
          FILE* effusio)
{
                chorda  textus  = _arg(argumenta, "textus");
                chorda  genus   = _arg(argumenta, "genus");
                chorda  status  = _arg(argumenta, "status");
                chorda  tag     = _arg(argumenta, "tag");
                chorda  intra   = _arg(argumenta, "intra");
                chorda  scopus_id;
    constans character* quaestio;
                   Xar* inventa;
     ChordaAedificator* aed;
                   s64  exclusa = (s64)ZEPHYRUM;
             character  nota_exclusionis[CCLVI];
                   i32  i;
                   i32  redditae = ZEPHYRUM;

    scopus_id.mensura  = ZEPHYRUM;
    scopus_id.datum    = NIHIL;
    si (textus.mensura == ZEPHYRUM && tag.mensura == ZEPHYRUM)
    {
        _textum_respondere(t, pn, effusio, id,
            _ch("textus (aut tag) requiritur"), VERUM);
        redde;
    }
    /* scopus 'intra': subarbor rei (ipsa + sub ea per 'intra') -
     * quaesitio in propositum unum; res ignota recusatur clare */
    si (intra.mensura > ZEPHYRUM)
    {
        b32 ambiguum = FALSUM;

        scopus_id = _res_solvere(t, intra, pn, &ambiguum);
        si (ambiguum)
        {
            ChordaAedificator* q = chorda_aedificator_creare(pn,
                CCLVI);

            chorda_aedificator_appendere_literis(q, "intra: ");
            _candidatos_appendere(t, q, intra, pn);
            _textum_respondere(t, pn, effusio, id,
                chorda_aedificator_finire(q), VERUM);
            redde;
        }
        si (scopus_id.mensura == ZEPHYRUM)
        {
            _textum_respondere(t, pn, effusio, id,
                _ch("intra: res ignota (id, fragmentum inambiguum,"
                    " aut titulus exactus) - omitte 'intra' pro"
                    " tabulario toto"), VERUM);
            redde;
        }
    }
    /* tag = phrasis CITATA in columna corpus (tags ibi spatiis
     * iunctae stant): corpus:"tag" - '"' interna duplicata. Tag
     * crudus olim appendebatur, et terminus nudus FTS5 hyphen ferre
     * nequit: 'messis-2026-07' (LIII res) numquam inveniebatur,
     * responsum 'nihil inventum' mentiebatur (vitium 01M350VEHA) */
    {
        ChordaAedificator* qa = chorda_aedificator_creare(pn,
            CXXVIII);

        chorda_aedificator_appendere_chorda(qa, textus);
        si (tag.mensura > ZEPHYRUM)
        {
            i32 k;

            si (textus.mensura > ZEPHYRUM)
            {
                chorda_aedificator_appendere_literis(qa, " ");
            }
            chorda_aedificator_appendere_literis(qa, "corpus:\"");
            per (k = ZEPHYRUM; k < tag.mensura; k++)
            {
                si (tag.datum[k] == '"')
                {
                    chorda_aedificator_appendere_literis(qa, "\"");
                }
                chorda_aedificator_appendere_character(qa,
                    (character)tag.datum[k]);
            }
            chorda_aedificator_appendere_literis(qa, "\"");
        }
        quaestio = _litterae(pn, chorda_aedificator_finire(qa));
    }
    /* opera ORDINARIE exclusa (genus petitum exclusionem vincit);
     * numerus exclusorum SEMPER nominatur cum via ad ea videnda */
    inventa = gesta_quaerere_excluso(t->mundus, quaestio,
        genus.mensura > ZEPHYRUM ? _litterae(pn, genus) : NIHIL,
        status.mensura > ZEPHYRUM ? _litterae(pn, status) : NIHIL,
        GENUS_OPERIS, &exclusa, pn);
    si (inventa == NIHIL)
    {
        /* NIHIL = causa in gesta_error: quaestio FTS invalida
         * (terminus nudus cum '-' aut '(') NOMINATUR, numquam 'nihil
         * inventum' (vitium 01M350VMNF); causa vacua = apparatus */
        constans character* causa = gesta_error(t->mundus);
         ChordaAedificator* q = chorda_aedificator_creare(pn, CCLVI);

        si (causa != NIHIL && causa[0] != '\0')
        {
            chorda_aedificator_appendere_literis(q,
                "quaestio FTS invalida: ");
            chorda_aedificator_appendere_literis(q, causa);
            chorda_aedificator_appendere_literis(q,
                " - terminus cum '-' aut signo cita (\"...\"), "
                "praefixum 'termin*' licet; quaestio: ");
            chorda_aedificator_appendere_literis(q, quaestio);
        }
        alioquin
        {
            chorda_aedificator_appendere_literis(q,
                "apparatus quaestionis fractus");
        }
        _textum_respondere(t, pn, effusio, id,
            chorda_aedificator_finire(q), VERUM);
        redde;
    }
    nota_exclusionis[0] = '\0';
    si (exclusa > (s64)ZEPHYRUM)
    {
        sprintf(nota_exclusionis, "(opera exclusa: %d congruunt -"
            " adde genus: \"" GENUS_OPERIS "\" ut ea videas)",
            (int)exclusa);
    }
    /* filtrum scopi: inventa extra subarborem cadunt (post FTS -
     * tectum L ordinum hic tolerabile: scopus angustus, non genus
     * numerosum) */
    si (scopus_id.mensura > ZEPHYRUM)
    {
        per (i = ZEPHYRUM; i < xar_numerus(inventa); i++)
        {
            GestaInventum* inv = (GestaInventum*)xar_obtinere(
                inventa, i);

            si (   inv != NIHIL
                && _rei_in_scopo_est(t, inv->res_id, scopus_id, pn))
            {
                redditae++;
            }
            alioquin si (inv != NIHIL)
            {
                inv->res_id.mensura = ZEPHYRUM;   /* signum: omitte */
            }
        }
    }
    alioquin
    {
        redditae = (i32)xar_numerus(inventa);
    }
    si (redditae == ZEPHYRUM)
    {
        aed = chorda_aedificator_creare(pn, DXII);
        chorda_aedificator_appendere_literis(aed,
            "nihil inventum (praefixa 'termin*' adiuvant -"
            " stemmata Latina absunt)");
        si (scopus_id.mensura > ZEPHYRUM)
        {
            chorda_aedificator_appendere_literis(aed, " intra '");
            _titulum_decurtatum_appendere(aed,
                _titulus_membri(t, scopus_id, pn));
            chorda_aedificator_appendere_literis(aed,
                "' - omitte 'intra' pro tabulario toto");
        }
        si (nota_exclusionis[0] != '\0')
        {
            chorda_aedificator_appendere_literis(aed, "\n");
            chorda_aedificator_appendere_literis(aed,
                nota_exclusionis);
        }
        _textum_respondere(t, pn, effusio, id,
            chorda_aedificator_finire(aed), FALSUM);
        redde;
    }
    aed = chorda_aedificator_creare(pn, 4096);
    si (scopus_id.mensura > ZEPHYRUM)
    {
        chorda_aedificator_appendere_literis(aed, "intra '");
        _titulum_decurtatum_appendere(aed,
            _titulus_membri(t, scopus_id, pn));
        chorda_aedificator_appendere_literis(aed, "':");
    }
    per (i = ZEPHYRUM; i < xar_numerus(inventa); i++)
    {
        GestaInventum* inv = (GestaInventum*)xar_obtinere(inventa,
            i);

        si (inv == NIHIL || inv->res_id.mensura == ZEPHYRUM)
        {
            perge;
        }
        si (i > ZEPHYRUM || scopus_id.mensura > ZEPHYRUM)
        {
            chorda_aedificator_appendere_literis(aed, "\n");
        }
        chorda_aedificator_appendere_chorda(aed, inv->res_id);
        chorda_aedificator_appendere_literis(aed, "  ");
        chorda_aedificator_appendere_chorda(aed, inv->genus);
        chorda_aedificator_appendere_literis(aed, "/");
        chorda_aedificator_appendere_chorda(aed, inv->status);
        chorda_aedificator_appendere_literis(aed, "  ");
        chorda_aedificator_appendere_chorda(aed, inv->titulus);
    }
    si (nota_exclusionis[0] != '\0')
    {
        chorda_aedificator_appendere_literis(aed, "\n");
        chorda_aedificator_appendere_literis(aed, nota_exclusionis);
    }
    _textum_respondere(t, pn, effusio, id,
        chorda_aedificator_finire(aed), FALSUM);
}

/* caput rei (linea prima + res_id + tempora) - commune redditione
 * plena et breviario (K4.2: ne formae divergant) */
interior vacuum
_caput_rei_reddere (
           Tabularium* t,
    ChordaAedificator* aed,
               chorda  res_id,
              Piscina* pn)
{
    ScriniumEnuntiatum* e = scrinium_praeparare(
        gesta_scrinium(t->mundus),
        "SELECT genus, titulus, status, creatum, mutatum"
        " FROM res WHERE res_id = ?");

    si (e == NIHIL)
    {
        redde;
    }
    scrinium_ligare_textum(e, I, res_id);
    si (scrinium_gradi(e) == SCRINIUM_ORDO)
    {
        chorda_aedificator_appendere_chorda(aed,
            scrinium_columna_textus(e, I, pn));
        chorda_aedificator_appendere_literis(aed, " (");
        chorda_aedificator_appendere_chorda(aed,
            scrinium_columna_textus(e, 0, pn));
        chorda_aedificator_appendere_literis(aed, ", ");
        chorda_aedificator_appendere_chorda(aed,
            scrinium_columna_textus(e, II, pn));
        chorda_aedificator_appendere_literis(aed,
            ")\nres_id ");
        chorda_aedificator_appendere_chorda(aed, res_id);
        chorda_aedificator_appendere_literis(aed,
            "\ncreatum ");
        chorda_aedificator_appendere_chorda(aed,
            scrinium_columna_textus(e, III, pn));
        chorda_aedificator_appendere_literis(aed,
            "  mutatum ");
        chorda_aedificator_appendere_chorda(aed,
            scrinium_columna_textus(e, IV, pn));
    }
    scrinium_finire(e);
}

/* affordantiae (K3 superficies passiva) - commune */
interior vacuum
_actiones_reddere (
           Tabularium* t,
    ChordaAedificator* aed,
               chorda  res_id,
              Piscina* pn)
{
    Xar* act = gesta_actiones_rei(t->mundus,
        _litterae(pn, res_id), pn);

    si (act != NIHIL && xar_numerus(act) > ZEPHYRUM)
    {
        i32 i;

        chorda_aedificator_appendere_literis(aed,
            "\nactiones:");
        per (i = ZEPHYRUM; i < xar_numerus(act); i++)
        {
            chorda* c = (chorda*)xar_obtinere(act, i);

            si (c == NIHIL)
            {
                perge;
            }
            chorda_aedificator_appendere_literis(aed,
                i > ZEPHYRUM ? ", " : " ");
            chorda_aedificator_appendere_chorda(aed, *c);
        }
    }
}

/* Tectum ordinum in sectione vinculorum. Res centralis (parcum
 * magnum, propositum cum gradibus) vincula multa trahit, et
 * breviarium lectori context-budgetato servit: reliqua NUMERANTUR,
 * numquam tacite cadunt. */
#define VINCULA_OSTENSA_MAXIMA XII

/* socius ad ostensionem: titulus + " (genus, status)". Status
 * vacuus (genera sine vita: decretum, nota) omittitur cum commate
 * suo. Membrum quod res non est (membra tolerantia textum crudum
 * ferunt) NUDUM redditur - idem ac _titulus_membri. */
interior vacuum
_socium_describere (
           Tabularium* t,
    ChordaAedificator* aed,
               chorda  membrum,
              Piscina* pn)
{
    ScriniumEnuntiatum* e = scrinium_praeparare(
        gesta_scrinium(t->mundus),
        "SELECT titulus, genus, status FROM res WHERE res_id = ?");

    si (e == NIHIL)
    {
        chorda_aedificator_appendere_chorda(aed, membrum);
        redde;
    }
    scrinium_ligare_textum(e, I, membrum);
    si (scrinium_gradi(e) == SCRINIUM_ORDO)
    {
        chorda titulus  = scrinium_columna_textus(e, 0, pn);
        chorda genus    = scrinium_columna_textus(e, I, pn);
        chorda status   = scrinium_columna_textus(e, II, pn);

        chorda_aedificator_appendere_chorda(aed,
            titulus.mensura > ZEPHYRUM ? titulus : membrum);
        si (genus.mensura > ZEPHYRUM)
        {
            chorda_aedificator_appendere_literis(aed, " (");
            chorda_aedificator_appendere_chorda(aed, genus);
            si (status.mensura > ZEPHYRUM)
            {
                chorda_aedificator_appendere_literis(aed, ", ");
                chorda_aedificator_appendere_chorda(aed, status);
            }
            chorda_aedificator_appendere_literis(aed, ")");
        }
    }
    alioquin
    {
        chorda_aedificator_appendere_chorda(aed, membrum);
    }
    scrinium_finire(e);
}

/* vincula rei (superficies passiva K2 - socii per membra; sagitta
 * ex parte socii: b = exiens, a = iniens). COMMUNE redditioni plenae
 * et breviario, ne formae divergant.
 *
 * CUR STATUS SOCII (2026-09-21, parcum K4.5): titulus solus
 * quaestionem quam lector vere habet non solvit - 'estne impediens
 * meum adhuc apertum?' apertionem alteram poscebat. Mensuratum in
 * conditorio vivo: ex IX vinculis impediendi, in IV impediens IAM
 * CLAUSUM erat dum dependens apertum manebat, et nemo sciebat. */
interior vacuum
_vincula_reddere (
           Tabularium* t,
    ChordaAedificator* aed,
               chorda  res_id,
              Piscina* pn)
{
    Xar* socii = gesta_socii_rei(t->mundus, _litterae(pn, res_id),
        pn);
    i32 ostensa = ZEPHYRUM;
    i32 reliqua = ZEPHYRUM;
    i32 i;

    si (socii == NIHIL || xar_numerus(socii) == ZEPHYRUM)
    {
        redde;
    }
    chorda_aedificator_appendere_literis(aed, "\nnexus:");
    per (i = ZEPHYRUM; i < xar_numerus(socii); i++)
    {
        GestaSocius* s = (GestaSocius*)xar_obtinere(socii, i);
             chorda  verbum;

        si (s == NIHIL)
        {
            perge;
        }
        si (ostensa >= VINCULA_OSTENSA_MAXIMA)
        {
            reliqua++;
            perge;
        }
        ostensa++;
        verbum = _verbum_vinculi(t, s->nexus_res, pn);
        chorda_aedificator_appendere_literis(aed, "\n  ");
        si (_chorda_est(s->pars, "b"))
        {
            chorda_aedificator_appendere_literis(aed, "--");
            chorda_aedificator_appendere_chorda(aed, verbum);
            chorda_aedificator_appendere_literis(aed, "--> ");
        }
        alioquin si (_chorda_est(s->pars, "a"))
        {
            chorda_aedificator_appendere_literis(aed, "<--");
            chorda_aedificator_appendere_chorda(aed, verbum);
            chorda_aedificator_appendere_literis(aed, "-- ");
        }
        alioquin
        {
            chorda_aedificator_appendere_literis(aed, "(pars ");
            chorda_aedificator_appendere_chorda(aed, s->pars);
            chorda_aedificator_appendere_literis(aed, ") ");
        }
        _socium_describere(t, aed, s->membrum, pn);
    }
    si (reliqua > ZEPHYRUM)
    {
        character numeri[LXIV];

        sprintf(numeri, "\n  (et alia %d)", (int)reliqua);
        chorda_aedificator_appendere_literis(aed, numeri);
    }
}

#define EFFECTUS_OSTENSUS_MAXIMUS CXX

/* 'effectus' rei (ritus perfectionis: commissum + linea prima
 * nuntii) - linea una cum positus est, NIHIL cum abest; decurtata
 * in limite characteris (breviarium lectori context-budgetato
 * servit). COMMUNE breviario et redditioni plenae. Olim in dato solo
 * iacebat: breviarium 'quid hoc clausit?' non respondebat. */
interior vacuum
_effectum_reddere (
    ChordaAedificator* aed,
            JsonValor* st)
{
    JsonValor* v;
       chorda  effectus;
       chorda  pars;

    si (st == NIHIL)
    {
        redde;
    }
    v = json_objectum_capere(st, "effectus");
    si (v == NIHIL || !json_est_chorda(v))
    {
        redde;
    }
    effectus = json_ad_chorda(v);
    si (effectus.mensura == ZEPHYRUM)
    {
        redde;
    }
    chorda_aedificator_appendere_literis(aed, "\neffectus ");
    si (effectus.mensura <= EFFECTUS_OSTENSUS_MAXIMUS)
    {
        chorda_aedificator_appendere_chorda(aed, effectus);
        redde;
    }
    pars          = effectus;
    pars.mensura  = EFFECTUS_OSTENSUS_MAXIMUS;
    dum (   pars.mensura > ZEPHYRUM
         && ((i32)(insignatus character)effectus.datum[pars.mensura]
                & 0xC0) == 0x80)
    {
        pars.mensura--;
    }
    chorda_aedificator_appendere_chorda(aed, pars);
    chorda_aedificator_appendere_literis(aed, "...");
}

/* 'natura' rei (quaestio consilii) - linea una cum posita */
interior vacuum
_naturam_reddere (
    ChordaAedificator* aed,
            JsonValor* st)
{
    JsonValor* v = st != NIHIL
        ? json_objectum_capere(st, "natura") : NIHIL;

    si (   v                         == NIHIL || !json_est_chorda(v)
        || json_ad_chorda(v).mensura == ZEPHYRUM)
    {
        redde;
    }
    chorda_aedificator_appendere_literis(aed, "\nnatura ");
    chorda_aedificator_appendere_chorda(aed, json_ad_chorda(v));
}

/* 'refutatio' principii - linea una cum posita (quid prior everteret) */
interior vacuum
_refutationem_reddere (
    ChordaAedificator* aed,
            JsonValor* st)
{
    JsonValor* v = st != NIHIL
        ? json_objectum_capere(st, "refutatio") : NIHIL;

    si (   v                         == NIHIL || !json_est_chorda(v)
        || json_ad_chorda(v).mensura == ZEPHYRUM)
    {
        redde;
    }
    chorda_aedificator_appendere_literis(aed, "\nrefutatio ");
    chorda_aedificator_appendere_chorda(aed, json_ad_chorda(v));
}

#define FILII_PARATI_TECTUM VIII

/* filii PARATI rei: sectio 'parata sub hac re' ex _parata_computare
 * (derivatio EADEM ac instrumentum parata, scopo = res), classes
 * quattuor, tecto et residuo numerato. Tacet omnino si res filios
 * per 'intra' nullos habet (spatium nullum); 'nihil paratum' dicit
 * si filios habet sed nullus paratus - ne 'nihil sub ea' cum 'omnia
 * impedita' confundatur. Vocatio una in propositum arborem ET
 * catenam dat (visus reditus post compactionem). */
interior vacuum
_filios_paratos_reddere (
           Tabularium* t,
    ChordaAedificator* aed,
               chorda  res_id,
              Piscina* pn)
{
    ScriniumEnuntiatum* e;
                   s64  filii = (s64)ZEPHYRUM;
                   Xar* nodi;
                   i32  scripti = ZEPHYRUM;

    e = scrinium_praeparare(gesta_scrinium(t->mundus),
        "SELECT COUNT(*) FROM res n"
        " JOIN membra b ON b.res_id = n.res_id AND b.pars = 'b'"
        " WHERE n.genus = 'nexus' AND n.status != 'solutum'"
        " AND json_extract(n.datum, '$.verbum') = ?1"
        " AND b.membrum = ?2");
    si (e == NIHIL)
    {
        redde;
    }
    scrinium_ligare_textum(e, I, _ch(VERBUM_INTRA));
    scrinium_ligare_textum(e, II, res_id);
    si (scrinium_gradi(e) == SCRINIUM_ORDO)
    {
        filii = scrinium_columna_numerus(e, 0);
    }
    scrinium_finire(e);
    si (filii == (s64)ZEPHYRUM)
    {
        redde;
    }
    chorda_aedificator_appendere_literis(aed,
        "\nparata sub hac re:");
    nodi = _parata_computare(t, res_id, pn);
    si (nodi != NIHIL)
    {
        /* res ipsa in scopo stat - classem suam (e.g. AD CLAUSURAM)
         * hic non repetimus: filii soli */
        i32 i;

        per (i = ZEPHYRUM; i < xar_numerus(nodi); i++)
        {
            ParatiNodus* n = (ParatiNodus*)xar_obtinere(nodi, i);

            si (n != NIHIL && chorda_aequalis(n->res_id, res_id))
            {
                n->classis = PARATUM_NULLUM;
            }
        }
        scripti += _parata_sectionem(nodi, aed, PARATUM_LABORI,
            "AD LABOREM", FILII_PARATI_TECTUM, FALSUM, VERUM, FALSUM);
        scripti += _parata_sectionem(nodi, aed, PARATUM_CONSILIO,
            "AD CONSILIUM", FILII_PARATI_TECTUM, FALSUM, VERUM, FALSUM);
        scripti += _parata_sectionem(nodi, aed, PARATUM_CLAUSURAE,
            "AD CLAUSURAM", FILII_PARATI_TECTUM, FALSUM, VERUM, FALSUM);
        scripti += _parata_sectionem(nodi, aed, PARATUM_HOMINI,
            "EXSPECTANT FRANUM", FILII_PARATI_TECTUM, FALSUM, VERUM,
            FALSUM);
        scripti += _parata_sectionem(nodi, aed, PARATUM_COLLOQUIO,
            "AD COLLOQUIUM", FILII_PARATI_TECTUM, FALSUM, VERUM,
            FALSUM);
    }
    si (scripti == ZEPHYRUM)
    {
        chorda_aedificator_appendere_literis(aed,
            " nihil paratum (filii clausi aut impediti - parata"
            " {intra} impedita nominat)");
    }
    /* impedita numerata: frons quae moveri nequit - parata {intra}
     * causas nominat */
    si (nodi != NIHIL)
    {
        i32 i;
        i32 impedita = ZEPHYRUM;

        per (i = ZEPHYRUM; i < xar_numerus(nodi); i++)
        {
            ParatiNodus* n = (ParatiNodus*)xar_obtinere(nodi, i);

            si (n != NIHIL && n->classis == PARATUM_IMPEDITUM)
            {
                impedita++;
            }
        }
        si (impedita > ZEPHYRUM)
        {
            character linea[LXIV];

            sprintf(linea, "\nimpedita %d (parata {intra} ea nominat"
                " cum causis)", (int)impedita);
            chorda_aedificator_appendere_literis(aed, linea);
        }
    }
}

#define DESCENDENTES_TECTUM 4096

/* descendentes rei per 'intra' (latitudine primum, cyclis tutum,
 * tecto DESCENDENTES_TECTUM): acies res_id, radix NON inclusa.
 * Quaestio parva una per nodum - pagina una, non index. */
interior Xar*
_descendentes_colligere (
    Tabularium* t,
        chorda  radix_id,
       Piscina* pn)
{
       Xar* acies    = xar_creare(pn, (i32)magnitudo(chorda));
       i32  caput    = ZEPHYRUM;
    chorda  currens  = radix_id;

    si (acies == NIHIL)
    {
        redde NIHIL;
    }
    dum (VERUM)
    {
        ScriniumEnuntiatum* e = scrinium_praeparare(
            gesta_scrinium(t->mundus),
            "SELECT a.membrum FROM res n"
            " JOIN membra a ON a.res_id = n.res_id AND a.pars = 'a'"
            " JOIN membra b ON b.res_id = n.res_id AND b.pars = 'b'"
            " WHERE n.genus = 'nexus' AND n.status != 'solutum'"
            " AND json_extract(n.datum, '$.verbum') = ?1"
            " AND b.membrum = ?2 ORDER BY n.res_id");

        si (e == NIHIL)
        {
            frange;
        }
        scrinium_ligare_textum(e, I, _ch(VERBUM_INTRA));
        scrinium_ligare_textum(e, II, currens);
        dum (   scrinium_gradi(e) == SCRINIUM_ORDO
             && xar_numerus(acies) < DESCENDENTES_TECTUM)
        {
            chorda filius  = scrinium_columna_textus(e, 0, pn);
               b32 notus   = chorda_aequalis(filius, radix_id);
               i32 k;

            per (k = ZEPHYRUM; !notus && k < xar_numerus(acies); k++)
            {
                notus = chorda_aequalis(
                    *(chorda*)xar_obtinere(acies, k), filius);
            }
            si (!notus)
            {
                chorda* locus = (chorda*)xar_addere(acies);

                si (locus != NIHIL)
                {
                    *locus = filius;
                }
            }
        }
        scrinium_finire(e);
        si (caput >= xar_numerus(acies))
        {
            frange;
        }
        currens = *(chorda*)xar_obtinere(acies, caput);
        caput++;
    }
    redde acies;
}

/* NUMERI REGIONIS - numerator UNUS pro pagina regionis et mappa
 * (ne definitiones duae discrepent): subarbor per 'intra' latitudine
 * primum; parca aperta (dormientia = visa non fixa, numeratore eodem
 * ac visus parata), quaestiones consilii apertae, vitia aperta,
 * opera pendentia, visiones apertae (lineae in 'vis' si datum),
 * parca directa (filii immediati - limen fissionis), tactus ultimus
 * (mutatum maximum subarboris et regionis ipsius). */
nomen structura {
                  i32  parca;
                  i32  dormientia;
                  i32  consilia;
                  i32  vitia;
                  i32  opera;
                  i32  visiones;
                  i32  parca_directa;
                  i32  decisae;     /* quaestiones consilii clausae */
                  i32  perfecta;    /* opera perfecta */
                  i32  principia;   /* decreta natura:principium */
               chorda  tactus;
    ChordaAedificator* vis;       /* lineae visionum aut NIHIL */
    ChordaAedificator* dorm;      /* lineae parcorum dormientium aut
                                   * NIHIL */
    ChordaAedificator* prin;      /* lineae principiorum aut NIHIL */
} RegionisNumeri;

/* numeros PARARE: acies linearum omnes NIHIL - vocans quas vult
 * deinde condit. (Segfault 2026-09-22: sedes quarta aciem tertiam
 * non posuerat - initium unum, non quattuor.) */
interior vacuum
_regionis_numeros_parare (
    RegionisNumeri* rn)
{
    rn->vis   = NIHIL;
    rn->dorm  = NIHIL;
    rn->prin  = NIHIL;
}

interior vacuum
_regionis_numeros_computare (
        Tabularium* t,
            chorda  res_id,
           Piscina* pn,
    RegionisNumeri* rn)
{
    Xar* desc;
    s32  i;          /* -I = regio ipsa */

    rn->parca           = ZEPHYRUM;
    rn->dormientia      = ZEPHYRUM;
    rn->consilia        = ZEPHYRUM;
    rn->vitia           = ZEPHYRUM;
    rn->opera           = ZEPHYRUM;
    rn->visiones        = ZEPHYRUM;
    rn->parca_directa   = ZEPHYRUM;
    rn->decisae         = ZEPHYRUM;
    rn->perfecta        = ZEPHYRUM;
    rn->principia       = ZEPHYRUM;
    rn->tactus.mensura  = ZEPHYRUM;
    rn->tactus.datum    = NIHIL;
    desc                = _descendentes_colligere(t, res_id, pn);
    per (i = -I; desc != NIHIL && i < (s32)xar_numerus(desc); i++)
    {
        chorda d = i < (s32)ZEPHYRUM
            ? res_id : *(chorda*)xar_obtinere(desc, (i32)i);
        ScriniumEnuntiatum* e = scrinium_praeparare(
            gesta_scrinium(t->mundus),
            "SELECT genus, status, mutatum,"
            " COALESCE(json_extract(datum, '$.natura'), ''), titulus,"
            " COALESCE(json_extract(datum, '$.refutatio'), '')"
            " FROM res WHERE res_id = ?");
        chorda genus;
        chorda status;
        chorda mutatum;
        chorda natura;
        chorda titulus;
        chorda refutatio;

        si (e == NIHIL)
        {
            perge;
        }
        scrinium_ligare_textum(e, I, d);
        si (scrinium_gradi(e) != SCRINIUM_ORDO)
        {
            scrinium_finire(e);
            perge;
        }
        genus      = scrinium_columna_textus(e, 0, pn);
        status     = scrinium_columna_textus(e, I, pn);
        mutatum    = scrinium_columna_textus(e, II, pn);
        natura     = scrinium_columna_textus(e, III, pn);
        titulus    = scrinium_columna_textus(e, IV, pn);
        refutatio  = scrinium_columna_textus(e, V, pn);
        scrinium_finire(e);
        si (   rn->tactus.mensura == ZEPHYRUM
            || chorda_comparare(mutatum, rn->tactus) > ZEPHYRUM)
        {
            rn->tactus = mutatum;
        }
        si (i < (s32)ZEPHYRUM)
        {
            perge;
        }
        si (   _chorda_est(genus, "desideratum")
            && _chorda_est(natura, NATURA_VISIONIS)
            && _chorda_est(status, "apertum"))
        {
            rn->visiones++;
            si (rn->vis != NIHIL)
            {
                chorda_aedificator_appendere_literis(rn->vis, "\n  ");
                chorda_aedificator_appendere_chorda(rn->vis, d);
                chorda_aedificator_appendere_literis(rn->vis, "  ");
                _titulum_decurtatum_appendere(rn->vis, titulus);
            }
        }
        alioquin si (   _chorda_est(genus, "parcum")
                     && (   _chorda_est(status, "parcatum")
                         || _chorda_est(status, "tractum")))
        {
            rn->parca++;
            si (_parca_visa_numerare(t, d) > (s64)ZEPHYRUM)
            {
                rn->dormientia++;
                si (rn->dorm != NIHIL)
                {
                    chorda_aedificator_appendere_literis(rn->dorm,
                        "\n    ");
                    chorda_aedificator_appendere_chorda(rn->dorm, d);
                    chorda_aedificator_appendere_literis(rn->dorm,
                        "  ");
                    _titulum_decurtatum_appendere(rn->dorm, titulus);
                }
            }
        }
        alioquin si (   _chorda_est(genus, "quaestio")
                     && _chorda_est(natura, NATURA_CONSILII)
                     && _chorda_est(status, "clausum"))
        {
            rn->decisae++;
        }
        alioquin si (   _chorda_est(genus, "decretum")
                     && _chorda_est(natura, NATURA_PRINCIPII))
        {
            rn->principia++;
            si (rn->prin != NIHIL)
            {
                chorda_aedificator_appendere_literis(rn->prin, "\n  ");
                chorda_aedificator_appendere_chorda(rn->prin, d);
                chorda_aedificator_appendere_literis(rn->prin, "  ");
                _titulum_decurtatum_appendere(rn->prin, titulus);
                si (refutatio.mensura > ZEPHYRUM)
                {
                    chorda_aedificator_appendere_literis(rn->prin,
                        " - refutatio: ");
                    _titulum_decurtatum_appendere(rn->prin, refutatio);
                }
            }
        }
        alioquin si (   _chorda_est(genus, GENUS_OPERIS)
                     && _chorda_est(status, "perfectum"))
        {
            rn->perfecta++;
        }
        alioquin si (   _chorda_est(genus, "quaestio")
                     && (   _chorda_est(status, "apertum")
                         || _chorda_est(status, "laborans")))
        {
            si (_chorda_est(natura, NATURA_CONSILII))
            {
                rn->consilia++;
            }
            alioquin
            {
                rn->vitia++;
            }
        }
        alioquin si (   _chorda_est(genus, GENUS_OPERIS)
                     && (   _chorda_est(status, "pendens")
                         || _chorda_est(status, "susceptum")))
        {
            rn->opera++;
        }
    }
    /* parca directa: filii immediati aperti generis parcum */
    {
        ScriniumEnuntiatum* e = scrinium_praeparare(
            gesta_scrinium(t->mundus),
            "SELECT COUNT(*) FROM res n"
            " JOIN membra a ON a.res_id = n.res_id AND a.pars = 'a'"
            " JOIN membra b ON b.res_id = n.res_id AND b.pars = 'b'"
            " JOIN res p ON p.res_id = a.membrum"
            " WHERE n.genus = 'nexus' AND n.status != 'solutum'"
            " AND json_extract(n.datum, '$.verbum') = ?1"
            " AND b.membrum = ?2 AND p.genus = 'parcum'"
            " AND p.status IN ('parcatum', 'tractum')");

        si (e != NIHIL)
        {
            scrinium_ligare_textum(e, I, _ch(VERBUM_INTRA));
            scrinium_ligare_textum(e, II, res_id);
            si (scrinium_gradi(e) == SCRINIUM_ORDO)
            {
                rn->parca_directa = (i32)scrinium_columna_numerus(e,
                    0);
            }
            scrinium_finire(e);
        }
    }
}

/* numeros in lineam UNAM appendere (forma communis paginae et
 * mappae): 'parca N (dormientia M) · quaestiones consilii N · vitia N
 * · opera N · visiones N · tactus YYYY-MM-DD' */
interior vacuum
_regionis_numeros_appendere (
          ChordaAedificator* aed,
    constans RegionisNumeri* rn)
{
    character linea[CCLVI];
       chorda tactus = rn->tactus;

    sprintf(linea, "parca %d (dormientia %d) \xc2\xb7 quaestiones"
        " consilii %d (decisae %d) \xc2\xb7 vitia %d \xc2\xb7 opera %d"
        " (perfecta %d) \xc2\xb7 visiones %d \xc2\xb7 tactus ",
        (int)rn->parca, (int)rn->dormientia, (int)rn->consilia,
        (int)rn->decisae, (int)rn->vitia, (int)rn->opera,
        (int)rn->perfecta, (int)rn->visiones);
    chorda_aedificator_appendere_literis(aed, linea);
    si (tactus.mensura >= X)
    {
        tactus.mensura = X;   /* YYYY-MM-DD ex ISO */
        chorda_aedificator_appendere_chorda(aed, tactus);
    }
    alioquin
    {
        chorda_aedificator_appendere_literis(aed, "-");
    }
}

/* classes paratae subarboris (frons aedificandi et deliberandi):
 * eadem derivatio ac instrumentum parata, scopo = res; numerat per
 * classem; res ipsa non numeratur */
interior vacuum
_classes_scopi_computare (
    Tabularium* t,
        chorda  res_id,
       Piscina* pn,
           i32  classes[PARATUM_NUMERUS])
{
    Xar* nodi = _parata_computare(t, res_id, pn);
    i32  i;

    per (i = ZEPHYRUM; i < PARATUM_NUMERUS; i++)
    {
        classes[i] = ZEPHYRUM;
    }
    per (i = ZEPHYRUM; nodi != NIHIL && i < xar_numerus(nodi); i++)
    {
        ParatiNodus* n = (ParatiNodus*)xar_obtinere(nodi, i);

        si (   n != NIHIL && n->classis != PARATUM_NULLUM
            && !chorda_aequalis(n->res_id, res_id))
        {
            classes[n->classis]++;
        }
    }
}

/* classes non-nullas appendere: ' \xc2\xb7 ad laborem N \xc2\xb7
 * impedita N'. Dormientia NON hic: numeri regionis ea iam nominant
 * ('parca N (dormientia M)') */
interior vacuum
_classes_appendere (
    ChordaAedificator* aed,
         constans i32  classes[PARATUM_NUMERUS])
{
    interior constans character* constans NOMINA[PARATUM_DORMIENS] = {
        "", "ad laborem", "ad consilium", "ad clausuram",
        "exspectant Franum", "impedita", "ad colloquium"
    };
    character linea[LXIV];
          i32 c;

    per (c = I; c < PARATUM_DORMIENS; c++)
    {
        si (classes[c] > ZEPHYRUM)
        {
            sprintf(linea, " \xc2\xb7 %s %d", NOMINA[c],
                (int)classes[c]);
            chorda_aedificator_appendere_literis(aed, linea);
        }
    }
}

/* PAGINA REGIONIS (decretum 01M3565C2A): visiones apertae subarboris
 * primae (una per lineam), deinde 'numeri intra regionem'. Regio
 * vacua numeros cum nihilo dat: 'nihil hic adhuc' in mappa notitia
 * est. Tacet si res regio non est. */
interior vacuum
_regionem_reddere (
           Tabularium* t,
    ChordaAedificator* aed,
               chorda  res_id,
              Piscina* pn)
{
    RegionisNumeri rn;
         character linea[LXIV];

    si (!_chorda_est(_cap_genus_rei(t, res_id, pn), GENUS_REGIONIS))
    {
        redde;
    }
    _regionis_numeros_parare(&rn);
    rn.vis   = chorda_aedificator_creare(pn, DXII);
    rn.prin  = chorda_aedificator_creare(pn, DXII);
    _regionis_numeros_computare(t, res_id, pn, &rn);
    si (rn.visiones > ZEPHYRUM)
    {
        sprintf(linea, "\nvisiones (%d):", (int)rn.visiones);
        chorda_aedificator_appendere_literis(aed, linea);
        chorda_aedificator_appendere_chorda(aed,
            chorda_aedificator_finire(rn.vis));
    }
    /* principia post visiones: priores quibus visiones nituntur */
    si (rn.principia > ZEPHYRUM)
    {
        sprintf(linea, "\nprincipia (%d):", (int)rn.principia);
        chorda_aedificator_appendere_literis(aed, linea);
        chorda_aedificator_appendere_chorda(aed,
            chorda_aedificator_finire(rn.prin));
    }
    chorda_aedificator_appendere_literis(aed,
        "\nnumeri intra regionem: ");
    _regionis_numeros_appendere(aed, &rn);
}

/* ORDINANDA regionis (frons ordinandi, decretum 01M35656PV): parca
 * dormientia nominata (ansa nulla - quaestionem da aut claude),
 * 'visio nulla', 'quaestio consilii nulla'. Tacet si res regio non
 * est; 'nihil' dicit si frons vacua. */
interior vacuum
_regionis_ordinanda_reddere (
           Tabularium* t,
    ChordaAedificator* aed,
               chorda  res_id,
              Piscina* pn)
{
    RegionisNumeri rn;
         character linea[LXIV];
               b32 aliquid = FALSUM;

    si (!_chorda_est(_cap_genus_rei(t, res_id, pn), GENUS_REGIONIS))
    {
        redde;
    }
    _regionis_numeros_parare(&rn);
    rn.dorm  = chorda_aedificator_creare(pn, DXII);
    _regionis_numeros_computare(t, res_id, pn, &rn);
    chorda_aedificator_appendere_literis(aed,
        "\nordinanda (frons ordinandi):");
    si (rn.dormientia > ZEPHYRUM)
    {
        sprintf(linea, "\n  parca dormientia (%d) - ansa nulla:"
            " quaestionem da aut claude", (int)rn.dormientia);
        chorda_aedificator_appendere_literis(aed, linea);
        chorda_aedificator_appendere_chorda(aed,
            chorda_aedificator_finire(rn.dorm));
        aliquid = VERUM;
    }
    si (rn.visiones == ZEPHYRUM)
    {
        chorda_aedificator_appendere_literis(aed,
            "\n  visio nulla - quid haec area velit nondum dictum");
        aliquid = VERUM;
    }
    si (rn.consilia == ZEPHYRUM)
    {
        chorda_aedificator_appendere_literis(aed,
            "\n  quaestio consilii nulla - nihil hic cogitatur");
        aliquid = VERUM;
    }
    si (!aliquid)
    {
        chorda_aedificator_appendere_literis(aed,
            " nihil (visio adest, quaestio aperta adest, parca omnia"
            " fixa)");
    }
}

/* DECISIO PARCI: quaestiones consilii filiae (intra hanc rem) per
 * statum - 'decisae N, apertae M' (relictae K si adsint). Gemellus
 * progressus operum in strato cogitationis: parcum cum IV decisis et
 * nulla aperta planari paratum est, quidquid notae dicunt. Tacet sine
 * filiabus consilii. */
interior vacuum
_quaestiones_filias_reddere (
           Tabularium* t,
    ChordaAedificator* aed,
               chorda  res_id,
              Piscina* pn)
{
    ScriniumEnuntiatum* e;
                   i32  decisae   = ZEPHYRUM;
                   i32  apertae   = ZEPHYRUM;
                   i32  relictae  = ZEPHYRUM;
             character  linea[CXXVIII];

    e = scrinium_praeparare(gesta_scrinium(t->mundus),
        "SELECT q.status, COUNT(*) FROM res n"
        " JOIN membra a ON a.res_id = n.res_id AND a.pars = 'a'"
        " JOIN membra b ON b.res_id = n.res_id AND b.pars = 'b'"
        " JOIN res q ON q.res_id = a.membrum"
        " WHERE n.genus = 'nexus' AND n.status != 'solutum'"
        " AND json_extract(n.datum, '$.verbum') = ?1"
        " AND b.membrum = ?2 AND q.genus = 'quaestio'"
        " AND json_extract(q.datum, '$.natura') = ?3"
        " GROUP BY q.status");
    si (e == NIHIL)
    {
        redde;
    }
    scrinium_ligare_textum(e, I, _ch(VERBUM_INTRA));
    scrinium_ligare_textum(e, II, res_id);
    scrinium_ligare_textum(e, III, _ch(NATURA_CONSILII));
    dum (scrinium_gradi(e) == SCRINIUM_ORDO)
    {
        chorda status  = scrinium_columna_textus(e, 0, pn);
           i32 n       = (i32)scrinium_columna_numerus(e, I);

        si (_chorda_est(status, "clausum"))
        {
            decisae += n;
        }
        alioquin si (_chorda_est(status, "relictum"))
        {
            relictae += n;
        }
        alioquin
        {
            apertae += n;
        }
    }
    scrinium_finire(e);
    si (decisae + apertae + relictae == ZEPHYRUM)
    {
        redde;
    }
    sprintf(linea, "\nquaestiones consilii: decisae %d, apertae %d",
        (int)decisae, (int)apertae);
    chorda_aedificator_appendere_literis(aed, linea);
    si (relictae > ZEPHYRUM)
    {
        sprintf(linea, ", relictae %d", (int)relictae);
        chorda_aedificator_appendere_literis(aed, linea);
    }
}


/* ==================================================
 * MAPPA (opus 01M35APSXM, mappa III): superficies activitatis
 * ORDINANDI, ut 'parata' aedificandi et AD COLLOQUIUM deliberandi.
 * Arbor regionum (radices = regiones quarum parens 'intra' regio non
 * est) cum numeris SUBARBORIS per nodum, deinde SALUS = menu
 * ordinandi: sine regione, sine corpore, supra limen, vacuae, tags
 * recurrentes sine regione (regiones candidatae - DXIV tags plani
 * mappa informalis sunt), parca quietissima. Sine horologio:
 * 'quietissima' ordo est, non aetas - sectio tabulae.md
 * content-deterministica manet.
 * ================================================== */

#define MAPPA_LIMEN XX          /* parca directa > limen = findenda */
#define MAPPA_TAG_LIMEN X       /* tag >= limen usus = candidata */
#define MAPPA_NOMINATA III      /* nominata per lineam salutis */
#define MAPPA_PROFUNDITAS XVI

/* regio proxima supra rem per catenam 'intra' (ipsa si regio);
 * vacua si nulla */
interior chorda
_regionem_rei (
    Tabularium* t,
        chorda  res_id,
       Piscina* pn)
{
    chorda currens = res_id;
    chorda nulla;
       i32 gradus;

    nulla.mensura  = ZEPHYRUM;
    nulla.datum    = NIHIL;
    per (gradus = ZEPHYRUM; gradus < MAPPA_PROFUNDITAS; gradus++)
    {
        ScriniumEnuntiatum* e;
                    chorda  parens;

        si (_chorda_est(_cap_genus_rei(t, currens, pn),
                GENUS_REGIONIS))
        {
            redde currens;
        }
        e = scrinium_praeparare(gesta_scrinium(t->mundus),
            "SELECT b.membrum FROM res n"
            " JOIN membra a ON a.res_id = n.res_id AND a.pars = 'a'"
            " JOIN membra b ON b.res_id = n.res_id AND b.pars = 'b'"
            " WHERE n.genus = 'nexus' AND n.status != 'solutum'"
            " AND json_extract(n.datum, '$.verbum') = ?1"
            " AND a.membrum = ?2 ORDER BY n.res_id LIMIT 1");
        si (e == NIHIL)
        {
            redde nulla;
        }
        scrinium_ligare_textum(e, I, _ch(VERBUM_INTRA));
        scrinium_ligare_textum(e, II, currens);
        parens.mensura  = ZEPHYRUM;
        parens.datum    = NIHIL;
        si (scrinium_gradi(e) == SCRINIUM_ORDO)
        {
            parens = scrinium_columna_textus(e, 0, pn);
        }
        scrinium_finire(e);
        si (parens.mensura == ZEPHYRUM)
        {
            redde nulla;
        }
        currens = parens;
    }
    redde nulla;
}

/* LINEAE CAPTAE STML formae plenae: principia deinde visiones -
 * filiae directae regionis (res_id datum) aut DOMUS TOTIUS (res_id
 * vacuum = sine regione ulla), gradu dato: '<principium (> titulus',
 * '<visio (> titulus'. Forma capturae STML consulto: arbor plena
 * documentum est quod lector futurus parsare potest. */
interior vacuum
_mappae_capta_reddere (
           Tabularium* t,
    ChordaAedificator* aed,
               chorda  res_id,
                  i32  gradus,
              Piscina* pn)
{
    ScriniumEnuntiatum* e;
                   i32  k;

    si (res_id.mensura > ZEPHYRUM)
    {
        e = scrinium_praeparare(gesta_scrinium(t->mundus),
            "SELECT f.res_id, f.genus, f.titulus FROM res n"
            " JOIN membra a ON a.res_id = n.res_id AND a.pars = 'a'"
            " JOIN membra b ON b.res_id = n.res_id AND b.pars = 'b'"
            " JOIN res f ON f.res_id = a.membrum"
            " WHERE n.genus = 'nexus' AND n.status != 'solutum'"
            " AND json_extract(n.datum, '$.verbum') = ?1"
            " AND b.membrum = ?2"
            " AND ((f.genus = 'decretum'"
            "   AND json_extract(f.datum, '$.natura') = ?3)"
            "  OR (f.genus = 'desideratum' AND f.status = 'apertum'"
            "   AND json_extract(f.datum, '$.natura') = ?4))"
            " ORDER BY f.genus, f.res_id");
        si (e == NIHIL)
        {
            redde;
        }
        scrinium_ligare_textum(e, I, _ch(VERBUM_INTRA));
        scrinium_ligare_textum(e, II, res_id);
        scrinium_ligare_textum(e, III, _ch(NATURA_PRINCIPII));
        scrinium_ligare_textum(e, IV, _ch(NATURA_VISIONIS));
    }
    alioquin
    {
        e = scrinium_praeparare(gesta_scrinium(t->mundus),
            "SELECT res_id, genus, titulus FROM res"
            " WHERE (genus = 'decretum'"
            "   AND json_extract(datum, '$.natura') = ?1)"
            "  OR (genus = 'desideratum' AND status = 'apertum'"
            "   AND json_extract(datum, '$.natura') = ?2)"
            " ORDER BY genus, res_id");
        si (e == NIHIL)
        {
            redde;
        }
        scrinium_ligare_textum(e, I, _ch(NATURA_PRINCIPII));
        scrinium_ligare_textum(e, II, _ch(NATURA_VISIONIS));
    }
    dum (scrinium_gradi(e) == SCRINIUM_ORDO)
    {
        chorda rid    = scrinium_columna_textus(e, 0, pn);
        chorda genus  = scrinium_columna_textus(e, I, pn);

        /* domus totius: res in regione ulla praeteritur */
        si (   res_id.mensura == ZEPHYRUM
            && _regionem_rei(t, rid, pn).mensura > ZEPHYRUM)
        {
            perge;
        }
        chorda_aedificator_appendere_literis(aed, "\n");
        per (k = ZEPHYRUM; k < gradus; k++)
        {
            chorda_aedificator_appendere_literis(aed, "  ");
        }
        chorda_aedificator_appendere_literis(aed,
            _chorda_est(genus, "decretum")
                ? "<principium (> " : "<visio (> ");
        _titulum_decurtatum_appendere(aed,
            scrinium_columna_textus(e, II, pn));
    }
    scrinium_finire(e);
}

/* nodum arboris + filias regiones (recursive, profunditate tecta) */
interior vacuum
_mappae_nodum_reddere (
           Tabularium* t,
    ChordaAedificator* aed,
               chorda  res_id,
                  i32  gradus,
                  b32  forma_tabulae,
                  b32  nomina_sola,
                  b32  plena,
              Piscina* pn)
{
        RegionisNumeri  rn;
                   i32  k;
    ScriniumEnuntiatum* e;

    chorda_aedificator_appendere_literis(aed, "\n");
    per (k = ZEPHYRUM; k < gradus; k++)
    {
        chorda_aedificator_appendere_literis(aed, "  ");
    }
    si (forma_tabulae)
    {
        chorda_aedificator_appendere_literis(aed, "- ");
    }
    si (nomina_sola)
    {
        /* forma 'nomina' (ut 'tree'): titulus solus; plena = lineae
         * captae (principia, visiones) gradu uno altius, ANTE
         * sub-regiones */
        _titulum_decurtatum_appendere(aed, _titulus_membri(t, res_id,
            pn));
        si (plena)
        {
            _mappae_capta_reddere(t, aed, res_id, gradus + I, pn);
        }
    }
    alioquin
    {
        chorda_aedificator_appendere_chorda(aed, res_id);
        chorda_aedificator_appendere_literis(aed, "  ");
        _titulum_decurtatum_appendere(aed, _titulus_membri(t, res_id,
            pn));
        chorda_aedificator_appendere_literis(aed, "  ");
        _regionis_numeros_parare(&rn);
        _regionis_numeros_computare(t, res_id, pn, &rn);
        _regionis_numeros_appendere(aed, &rn);
        /* frons: classes paratae subarboris (non-nullae) */
        {
            i32 classes[PARATUM_NUMERUS];

            _classes_scopi_computare(t, res_id, pn, classes);
            _classes_appendere(aed, classes);
        }
    }
    si (gradus >= MAPPA_PROFUNDITAS)
    {
        redde;
    }
    /* filiae regiones */
    e = scrinium_praeparare(gesta_scrinium(t->mundus),
        "SELECT a.membrum FROM res n"
        " JOIN membra a ON a.res_id = n.res_id AND a.pars = 'a'"
        " JOIN membra b ON b.res_id = n.res_id AND b.pars = 'b'"
        " JOIN res f ON f.res_id = a.membrum"
        " WHERE n.genus = 'nexus' AND n.status != 'solutum'"
        " AND json_extract(n.datum, '$.verbum') = ?1"
        " AND b.membrum = ?2 AND f.genus = ?3 ORDER BY n.res_id");
    si (e != NIHIL)
    {
        Xar* filiae = xar_creare(pn, (i32)magnitudo(chorda));

        scrinium_ligare_textum(e, I, _ch(VERBUM_INTRA));
        scrinium_ligare_textum(e, II, res_id);
        scrinium_ligare_textum(e, III, _ch(GENUS_REGIONIS));
        dum (filiae != NIHIL && scrinium_gradi(e) == SCRINIUM_ORDO)
        {
            chorda* locus = (chorda*)xar_addere(filiae);

            si (locus != NIHIL)
            {
                *locus = scrinium_columna_textus(e, 0, pn);
            }
        }
        scrinium_finire(e);
        per (k = ZEPHYRUM; filiae != NIHIL && k < xar_numerus(filiae);
             k++)
        {
            chorda filia = *(chorda*)xar_obtinere(filiae, k);

            si (!chorda_aequalis(filia, res_id))
            {
                _mappae_nodum_reddere(t, aed, filia, gradus + I,
                    forma_tabulae, nomina_sola, plena, pn);
            }
        }
    }
}

/* arborem totam (radices) aut subarborem unam reddere; reddit
 * numerum radicum scriptarum */
interior i32
_mappae_arborem_reddere (
           Tabularium* t,
    ChordaAedificator* aed,
               chorda  radix_id,
                  b32  forma_tabulae,
                  b32  nomina_sola,
                  b32  plena,
              Piscina* pn)
{
    ScriniumEnuntiatum* e;
                   Xar* radices;
                   i32  k;
                   i32  scriptae = ZEPHYRUM;

    si (radix_id.mensura > ZEPHYRUM)
    {
        _mappae_nodum_reddere(t, aed, radix_id, ZEPHYRUM,
            forma_tabulae, nomina_sola, plena, pn);
        redde I;
    }
    radices = xar_creare(pn, (i32)magnitudo(chorda));
    e = scrinium_praeparare(gesta_scrinium(t->mundus),
        "SELECT res_id FROM res WHERE genus = ?1 ORDER BY res_id");
    si (e == NIHIL || radices == NIHIL)
    {
        redde ZEPHYRUM;
    }
    scrinium_ligare_textum(e, I, _ch(GENUS_REGIONIS));
    dum (scrinium_gradi(e) == SCRINIUM_ORDO)
    {
        chorda* locus = (chorda*)xar_addere(radices);

        si (locus != NIHIL)
        {
            *locus = scrinium_columna_textus(e, 0, pn);
        }
    }
    scrinium_finire(e);
    per (k = ZEPHYRUM; k < xar_numerus(radices); k++)
    {
                    chorda  r = *(chorda*)xar_obtinere(radices, k);
        ScriniumEnuntiatum* q = scrinium_praeparare(
            gesta_scrinium(t->mundus),
            "SELECT p.genus FROM res n"
            " JOIN membra a ON a.res_id = n.res_id AND a.pars = 'a'"
            " JOIN membra b ON b.res_id = n.res_id AND b.pars = 'b'"
            " JOIN res p ON p.res_id = b.membrum"
            " WHERE n.genus = 'nexus' AND n.status != 'solutum'"
            " AND json_extract(n.datum, '$.verbum') = ?1"
            " AND a.membrum = ?2 ORDER BY n.res_id LIMIT 1");
        b32 radix_est = VERUM;

        si (q != NIHIL)
        {
            scrinium_ligare_textum(q, I, _ch(VERBUM_INTRA));
            scrinium_ligare_textum(q, II, r);
            si (scrinium_gradi(q) == SCRINIUM_ORDO)
            {
                radix_est = !_chorda_est(
                    scrinium_columna_textus(q, 0, pn), GENUS_REGIONIS);
            }
            scrinium_finire(q);
        }
        si (radix_est)
        {
            _mappae_nodum_reddere(t, aed, r, ZEPHYRUM, forma_tabulae,
                nomina_sola, plena, pn);
            scriptae++;
        }
    }
    redde scriptae;
}

/* FRONS ORDINANDI ORDINATA (2026-09-23, Fran): 'regiones sine
 * visione' olim ordine CREATIONIS nominabantur - tres primae erant
 * vetustissimae (loca vacua ut 'Solarium'), non ubi visio plurimum
 * valeret. Nunc pondus = res apertae subarboris (parca, etiam
 * dormientia, + quaestiones consilii + vitia + opera), deinde tactus
 * recentissimus, deinde res_id. Pondus in linea monstratur ut ordo se
 * ipse explicet. Visio res CONTINUA est (decretum ...RYBYR4) - haec
 * linea frons eius est, non opus. */
nomen structura {
    chorda res_id;
    chorda titulus;
       i32 pondus;
    chorda tactus;
} RegioOrdinanda;

interior integer
_regiones_ordinandas_comparare (
    constans vacuum* prima,
    constans vacuum* secunda)
{
    constans RegioOrdinanda* a = (constans RegioOrdinanda*)prima;
    constans RegioOrdinanda* b = (constans RegioOrdinanda*)secunda;
                        s32  c;

    si (a->pondus != b->pondus)
    {
        redde a->pondus > b->pondus ? -I : I;
    }
    c = chorda_comparare(b->tactus, a->tactus);
    si (c != ZEPHYRUM)
    {
        redde c < ZEPHYRUM ? -I : I;
    }
    c = chorda_comparare(a->res_id, b->res_id);
    redde c < ZEPHYRUM ? -I : (c > ZEPHYRUM ? I : ZEPHYRUM);
}

/* nomen regionis lineae salutis appendere (prima MAPPA_NOMINATA
 * nominata, ceterae numeratae) */
interior vacuum
_mappae_nomen_appendere (
    ChordaAedificator* nomina,
                  i32* numerus,
               chorda  res_id,
               chorda  titulus)
{
    si (*numerus < MAPPA_NOMINATA)
    {
        chorda_aedificator_appendere_literis(nomina,
            *numerus > ZEPHYRUM ? ", " : " ");
        chorda_aedificator_appendere_chorda(nomina, res_id);
        chorda_aedificator_appendere_literis(nomina, " '");
        _titulum_decurtatum_appendere(nomina, titulus);
        chorda_aedificator_appendere_literis(nomina, "'");
    }
    (*numerus)++;
}

/* lineam salutis 'caput: id titulus, ...' ex quaestione SQL cuius
 * columnae (res_id, titulus) sunt; numerata, prima MAPPA_NOMINATA
 * nominata; tacet si nulla nisi semper_scribe */
interior vacuum
_mappae_lineam_regionum (
            Tabularium* t,
     ChordaAedificator* aed,
    constans character* caput,
    ScriniumEnuntiatum* e,
                   b32  semper_scribe,
               Piscina* pn)
{
    ChordaAedificator* nomina   = chorda_aedificator_creare(pn, DXII);
                  i32  numerus  = ZEPHYRUM;
            character  linea[LXIV];

    (vacuum)t;
    dum (e != NIHIL && scrinium_gradi(e) == SCRINIUM_ORDO)
    {
        si (numerus < MAPPA_NOMINATA)
        {
            chorda_aedificator_appendere_literis(nomina,
                numerus > ZEPHYRUM ? ", " : " ");
            chorda_aedificator_appendere_chorda(nomina,
                scrinium_columna_textus(e, 0, pn));
            chorda_aedificator_appendere_literis(nomina, " '");
            _titulum_decurtatum_appendere(nomina,
                scrinium_columna_textus(e, I, pn));
            chorda_aedificator_appendere_literis(nomina, "'");
        }
        numerus++;
    }
    si (e != NIHIL)
    {
        scrinium_finire(e);
    }
    si (numerus == ZEPHYRUM && !semper_scribe)
    {
        redde;
    }
    chorda_aedificator_appendere_literis(aed, "\n");
    chorda_aedificator_appendere_literis(aed, caput);
    sprintf(linea, ": %d", (int)numerus);
    chorda_aedificator_appendere_literis(aed, linea);
    chorda_aedificator_appendere_chorda(aed,
        chorda_aedificator_finire(nomina));
    si (numerus > MAPPA_NOMINATA)
    {
        sprintf(linea, " (et alia %d)", (int)(numerus
            - MAPPA_NOMINATA));
        chorda_aedificator_appendere_literis(aed, linea);
    }
}

/* SALUS MAPPAE. plena = lineae cum limine et ordine quoque (non in
 * tabula.md: limina mutari possunt, ordo quietis strepitus
 * diffs esset); sine ea: sine regione + sine corpore solae. */
interior vacuum
_mappae_salutem_reddere (
           Tabularium* t,
    ChordaAedificator* aed,
                  b32  plena,
              Piscina* pn)
{
    ScriniumEnuntiatum* e;
             character  linea[CCLVI];

    /* SINE REGIONE: res apertae strati plani sub nulla regione,
     * numeratae per genus, prima nominata */
    {
        ChordaAedificator* nomina = chorda_aedificator_creare(pn,
            DXII);
                      i32 parca     = ZEPHYRUM;
                      i32 consilia  = ZEPHYRUM;
                      i32 opera     = ZEPHYRUM;
                      i32 visiones  = ZEPHYRUM;
                      i32 nominata  = ZEPHYRUM;

        e = scrinium_praeparare(gesta_scrinium(t->mundus),
            "SELECT res_id, genus, titulus FROM res WHERE"
            " (genus = 'parcum' AND status IN ('parcatum', 'tractum'))"
            " OR (genus = 'quaestio' AND status IN ('apertum',"
            " 'laborans') AND json_extract(datum, '$.natura') = ?1)"
            " OR (genus = ?2 AND status IN ('pendens', 'susceptum'))"
            " OR (genus = 'desideratum' AND status = 'apertum'"
            " AND json_extract(datum, '$.natura') = ?3)"
            " ORDER BY genus, res_id");
        si (e != NIHIL)
        {
            scrinium_ligare_textum(e, I, _ch(NATURA_CONSILII));
            scrinium_ligare_textum(e, II, _ch(GENUS_OPERIS));
            scrinium_ligare_textum(e, III, _ch(NATURA_VISIONIS));
            dum (scrinium_gradi(e) == SCRINIUM_ORDO)
            {
                chorda rid    = scrinium_columna_textus(e, 0, pn);
                chorda genus  = scrinium_columna_textus(e, I, pn);

                si (_regionem_rei(t, rid, pn).mensura > ZEPHYRUM)
                {
                    perge;
                }
                si (_chorda_est(genus, "parcum"))
                {
                    parca++;
                }
                alioquin si (_chorda_est(genus, "quaestio"))
                {
                    consilia++;
                }
                alioquin si (_chorda_est(genus, GENUS_OPERIS))
                {
                    opera++;
                }
                alioquin
                {
                    visiones++;
                }
                si (nominata < MAPPA_NOMINATA)
                {
                    chorda_aedificator_appendere_literis(nomina,
                        nominata > ZEPHYRUM ? ", " : " - ");
                    chorda_aedificator_appendere_chorda(nomina, rid);
                    chorda_aedificator_appendere_literis(nomina, " '");
                    _titulum_decurtatum_appendere(nomina,
                        scrinium_columna_textus(e, II, pn));
                    chorda_aedificator_appendere_literis(nomina, "'");
                    nominata++;
                }
            }
            scrinium_finire(e);
        }
        sprintf(linea, "\nsine regione: parca %d, quaestiones consilii"
            " %d, opera %d, visiones %d", (int)parca, (int)consilia,
            (int)opera, (int)visiones);
        chorda_aedificator_appendere_literis(aed, linea);
        chorda_aedificator_appendere_chorda(aed,
            chorda_aedificator_finire(nomina));
    }
    /* REGIONES SINE CORPORE */
    e = scrinium_praeparare(gesta_scrinium(t->mundus),
        "SELECT res_id, titulus FROM res WHERE genus = ?1"
        " AND COALESCE(json_extract(datum, '$.corpus'), '') = ''"
        " ORDER BY res_id");
    si (e != NIHIL)
    {
        scrinium_ligare_textum(e, I, _ch(GENUS_REGIONIS));
    }
    _mappae_lineam_regionum(t, aed, "regiones sine corpore", e, VERUM,
        pn);
    si (!plena)
    {
        redde;
    }
    /* SUPRA LIMEN et VACUAE: per numeros subarboris */
    {
        ChordaAedificator* supra   = chorda_aedificator_creare(pn,
            DXII);
        ChordaAedificator* vacuae  = chorda_aedificator_creare(pn,
            DXII);
        ChordaAedificator* sine_visione  = chorda_aedificator_creare(
            pn, DXII);
        ChordaAedificator* sine_consilio = chorda_aedificator_creare(
            pn, DXII);
        ChordaAedificator* sine_opere    = chorda_aedificator_creare(
            pn, DXII);
                      i32  n_supra     = ZEPHYRUM;
                      i32  n_vacuae    = ZEPHYRUM;
                      i32  n_visione   = ZEPHYRUM;
                      i32  n_consilio  = ZEPHYRUM;
                      i32  n_opere     = ZEPHYRUM;
                      Xar* ordinandae = xar_creare(pn,
                          (i32)magnitudo(RegioOrdinanda));

        e = scrinium_praeparare(gesta_scrinium(t->mundus),
            "SELECT res_id, titulus FROM res WHERE genus = ?1"
            " ORDER BY res_id");
        si (e != NIHIL)
        {
            scrinium_ligare_textum(e, I, _ch(GENUS_REGIONIS));
            dum (scrinium_gradi(e) == SCRINIUM_ORDO)
            {
                chorda rid      = scrinium_columna_textus(e, 0, pn);
                chorda titulus  = scrinium_columna_textus(e, I, pn);
                RegionisNumeri rn;

                _regionis_numeros_parare(&rn);
                _regionis_numeros_computare(t, rid, pn, &rn);
                si (rn.visiones == ZEPHYRUM && ordinandae != NIHIL)
                {
                    RegioOrdinanda* ro = (RegioOrdinanda*)xar_addere(
                        ordinandae);

                    si (ro != NIHIL)
                    {
                        ro->res_id   = rid;
                        ro->titulus  = titulus;
                        ro->pondus   = rn.parca + rn.consilia + rn.vitia
                            + rn.opera;
                        ro->tactus   = rn.tactus;
                    }
                }
                si (rn.consilia == ZEPHYRUM)
                {
                    _mappae_nomen_appendere(sine_consilio, &n_consilio,
                        rid, titulus);
                }
                si (rn.opera == ZEPHYRUM)
                {
                    _mappae_nomen_appendere(sine_opere, &n_opere, rid,
                        titulus);
                }
                si (rn.parca_directa > MAPPA_LIMEN)
                {
                    chorda_aedificator_appendere_literis(supra,
                        n_supra > ZEPHYRUM ? ", " : " ");
                    chorda_aedificator_appendere_chorda(supra, rid);
                    chorda_aedificator_appendere_literis(supra, " '");
                    _titulum_decurtatum_appendere(supra, titulus);
                    sprintf(linea, "' (parca directa %d)",
                        (int)rn.parca_directa);
                    chorda_aedificator_appendere_literis(supra, linea);
                    n_supra++;
                }
                si (   rn.parca == ZEPHYRUM && rn.consilia == ZEPHYRUM
                    && rn.vitia == ZEPHYRUM && rn.opera == ZEPHYRUM
                    && rn.visiones == ZEPHYRUM)
                {
                    chorda_aedificator_appendere_literis(vacuae,
                        n_vacuae > ZEPHYRUM ? ", " : " ");
                    chorda_aedificator_appendere_chorda(vacuae, rid);
                    chorda_aedificator_appendere_literis(vacuae, " '");
                    _titulum_decurtatum_appendere(vacuae, titulus);
                    chorda_aedificator_appendere_literis(vacuae, "'");
                    n_vacuae++;
                }
            }
            scrinium_finire(e);
        }
        si (ordinandae != NIHIL && xar_numerus(ordinandae) > ZEPHYRUM)
        {
                       i32  numerus = xar_numerus(ordinandae);
            RegioOrdinanda* plana   = (RegioOrdinanda*)
                piscina_allocare(pn, (memoriae_index)numerus
                    * (memoriae_index)magnitudo(RegioOrdinanda));
                       i32 k;

            si (plana != NIHIL)
            {
                per (k = ZEPHYRUM; k < numerus; k++)
                {
                    plana[k] = *(RegioOrdinanda*)xar_obtinere(
                        ordinandae, k);
                }
                qsort(plana, (size_t)numerus, magnitudo(RegioOrdinanda),
                    _regiones_ordinandas_comparare);
                per (k = ZEPHYRUM; k < numerus; k++)
                {
                    si (n_visione < MAPPA_NOMINATA)
                    {
                        character pondus[XXXII];

                        _mappae_nomen_appendere(sine_visione,
                            &n_visione,
                            plana[k].res_id, plana[k].titulus);
                        sprintf(pondus, " (aperta %d)",
                            (int)plana[k].pondus);
                        chorda_aedificator_appendere_literis(
                            sine_visione, pondus);
                    }
                    alioquin
                    {
                        n_visione++;
                    }
                }
            }
        }
        sprintf(linea,
            "\nregiones supra limen (parca directa > %d): %d",
            (int)MAPPA_LIMEN, (int)n_supra);
        chorda_aedificator_appendere_literis(aed, linea);
        chorda_aedificator_appendere_chorda(aed,
            chorda_aedificator_finire(supra));
        sprintf(linea, "\nregiones vacuae (nihil apertum, nulla"
            " visio): %d", (int)n_vacuae);
        chorda_aedificator_appendere_literis(aed, linea);
        chorda_aedificator_appendere_chorda(aed,
            chorda_aedificator_finire(vacuae));
        /* frons ordinandi per activitatem: quid nemo voluit, quid
         * nemo cogitat, quid nemo aedificat */
        sprintf(linea, "\nregiones sine visione (quid area velit nondum"
            " dictum): %d", (int)n_visione);
        chorda_aedificator_appendere_literis(aed, linea);
        chorda_aedificator_appendere_chorda(aed,
            chorda_aedificator_finire(sine_visione));
        sprintf(linea, "\nregiones sine consilio (nulla quaestio"
            " consilii aperta): %d", (int)n_consilio);
        chorda_aedificator_appendere_literis(aed, linea);
        chorda_aedificator_appendere_chorda(aed,
            chorda_aedificator_finire(sine_consilio));
        sprintf(linea, "\nregiones sine opere (nihil in cursu): %d",
            (int)n_opere);
        chorda_aedificator_appendere_literis(aed, linea);
        chorda_aedificator_appendere_chorda(aed,
            chorda_aedificator_finire(sine_opere));
    }
    /* TAGS RECURRENTES SINE REGIONE: regiones candidatae */
    {
        Xar* tags    = gesta_census_tagorum(t->mundus, pn);
        Xar* tituli  = xar_creare(pn, (i32)magnitudo(chorda));
        i32  k;
        i32  n_tags = ZEPHYRUM;
        ChordaAedificator* nomina = chorda_aedificator_creare(pn,
            DXII);

        /* nomina regionum = tituli ET tags earum (01M35C05AD): regio
         * tagum gerens eum nominat ('C89 development stack' cum tag
         * 'silva'), et tags quos regiones solae ferunt ('regio')
         * candidatae non sunt - olim tituli soli conferebantur */
        e = scrinium_praeparare(gesta_scrinium(t->mundus),
            "SELECT titulus, datum FROM res WHERE genus = ?1");
        si (e != NIHIL && tituli != NIHIL)
        {
            scrinium_ligare_textum(e, I, _ch(GENUS_REGIONIS));
            dum (scrinium_gradi(e) == SCRINIUM_ORDO)
            {
                      chorda* locus = (chorda*)xar_addere(tituli);
                JsonResultus  datum = json_legere(
                    scrinium_columna_textus(e, I, pn), pn);
                JsonValor* tags_regionis;

                si (locus != NIHIL)
                {
                    *locus = scrinium_columna_textus(e, 0, pn);
                }
                tags_regionis = datum.successus
                    ? json_objectum_capere(datum.radix, "tags") : NIHIL;
                si (   tags_regionis != NIHIL
                    && json_est_tabulatum(tags_regionis))
                {
                    i32 m;

                    per (m = ZEPHYRUM;
                         m < json_tabulatum_numerus(tags_regionis);
                         m++)
                    {
                        JsonValor* tg = json_tabulatum_obtinere(
                            tags_regionis, m);
                        chorda* sedes;

                        si (tg == NIHIL || !json_est_chorda(tg))
                        {
                            perge;
                        }
                        sedes = (chorda*)xar_addere(tituli);
                        si (sedes != NIHIL)
                        {
                            *sedes = json_ad_chorda(tg);
                        }
                    }
                }
            }
            scrinium_finire(e);
        }
        per (k = ZEPHYRUM; tags != NIHIL && k < xar_numerus(tags); k++)
        {
            GestaTagNumerus* tn = (GestaTagNumerus*)xar_obtinere(tags,
                k);
            b32 nominat = FALSUM;
            i32 j;

            si (tn == NIHIL || tn->numerus < (s64)MAPPA_TAG_LIMEN)
            {
                perge;
            }
            per (j = ZEPHYRUM; tituli != NIHIL
                && j < xar_numerus(tituli);
                 j++)
            {
                si (chorda_aequalis_case_insensitivus(tn->tag,
                        *(chorda*)xar_obtinere(tituli, j)))
                {
                    nominat = VERUM;
                    frange;
                }
            }
            si (nominat)
            {
                perge;
            }
            si (n_tags < X)
            {
                chorda_aedificator_appendere_literis(nomina,
                    n_tags > ZEPHYRUM ? ", " : " ");
                chorda_aedificator_appendere_chorda(nomina, tn->tag);
                sprintf(linea, " (%d)", (int)tn->numerus);
                chorda_aedificator_appendere_literis(nomina, linea);
            }
            n_tags++;
        }
        sprintf(linea, "\ntags recurrentes (>= %d usus) nullam regionem"
            " nominantes: %d", (int)MAPPA_TAG_LIMEN, (int)n_tags);
        chorda_aedificator_appendere_literis(aed, linea);
        chorda_aedificator_appendere_chorda(aed,
            chorda_aedificator_finire(nomina));
        si (n_tags > X)
        {
            sprintf(linea, " (et alia %d)", (int)(n_tags - X));
            chorda_aedificator_appendere_literis(aed, linea);
        }
    }
    /* PARCA QUIETISSIMA: tactus vetustissimus primus (ordo, non
     * aetas - sine horologio) */
    e = scrinium_praeparare(gesta_scrinium(t->mundus),
        "SELECT res_id, titulus, mutatum FROM res"
        " WHERE genus = 'parcum' AND status IN ('parcatum', 'tractum')"
        " ORDER BY mutatum ASC, res_id LIMIT ?1");
    si (e != NIHIL)
    {
        scrinium_ligare_numerum(e, I, (s64)MAPPA_NOMINATA);
        chorda_aedificator_appendere_literis(aed,
            "\nparca quietissima (tactus vetustissimus primus):");
        dum (scrinium_gradi(e) == SCRINIUM_ORDO)
        {
            chorda tactus = scrinium_columna_textus(e, II, pn);

            chorda_aedificator_appendere_literis(aed, "\n  ");
            chorda_aedificator_appendere_chorda(aed,
                scrinium_columna_textus(e, 0, pn));
            chorda_aedificator_appendere_literis(aed, "  ");
            _titulum_decurtatum_appendere(aed,
                scrinium_columna_textus(e, I, pn));
            chorda_aedificator_appendere_literis(aed, "  (tactus ");
            si (tactus.mensura >= X)
            {
                tactus.mensura = X;
            }
            chorda_aedificator_appendere_chorda(aed, tactus);
            chorda_aedificator_appendere_literis(aed, ")");
        }
        scrinium_finire(e);
    }
}

/* instrumentum 'mappa' */
interior vacuum
_tab_mappa (
    Tabularium* t,
       Piscina* pn,
     JsonValor* argumenta,
     JsonValor* id,
          FILE* effusio)
{
               chorda regio     = _arg(argumenta, "regio");
                  b32 breviter  = _chorda_est(_arg(argumenta,
                      "breviter"), "verum");
                  b32 plena     = _chorda_est(_arg(argumenta,
                      "forma"), "plena");
                  b32 nomina    = plena || _chorda_est(_arg(argumenta,
                      "forma"), "nomina");
               chorda  radix_id;
    ChordaAedificator* aed = chorda_aedificator_creare(pn, 4096);
                  i32  radices;

    radix_id.mensura  = ZEPHYRUM;
    radix_id.datum    = NIHIL;
    si (regio.mensura > ZEPHYRUM)
    {
        b32 ambiguum = FALSUM;

        radix_id = _res_solvere(t, regio, pn, &ambiguum);
        si (ambiguum)
        {
            ChordaAedificator* q = chorda_aedificator_creare(pn,
                CCLVI);

            chorda_aedificator_appendere_literis(q, "regio: ");
            _candidatos_appendere(t, q, regio, pn);
            _textum_respondere(t, pn, effusio, id,
                chorda_aedificator_finire(q), VERUM);
            redde;
        }
        si (radix_id.mensura == ZEPHYRUM)
        {
            _textum_respondere(t, pn, effusio, id,
                _ch("regio: res ignota (id, fragmentum inambiguum, aut"
                    " titulus exactus) - omitte 'regio' pro mappa"
                    " tota"), VERUM);
            redde;
        }
        si (!_chorda_est(_cap_genus_rei(t, radix_id, pn),
                GENUS_REGIONIS))
        {
            ChordaAedificator* q = chorda_aedificator_creare(pn,
                CCLVI);

            chorda_aedificator_appendere_literis(q, "'");
            chorda_aedificator_appendere_chorda(q, regio);
            chorda_aedificator_appendere_literis(q,
                "' regio non est (genus ");
            chorda_aedificator_appendere_chorda(q,
                _cap_genus_rei(t, radix_id, pn));
            chorda_aedificator_appendere_literis(q,
                ") - mappa regiones solas ambulat; pro re alia:"
                " parata {intra: ...} aut res {res: ...}");
            _textum_respondere(t, pn, effusio, id,
                chorda_aedificator_finire(q), VERUM);
            redde;
        }
    }
    si (plena)
    {
        chorda nulla;

        nulla.mensura  = ZEPHYRUM;
        nulla.datum    = NIHIL;
        chorda_aedificator_appendere_literis(aed, "MAPPA (plena)");
        /* domus totius ante radices (mappa tota sola) */
        si (radix_id.mensura == ZEPHYRUM)
        {
            _mappae_capta_reddere(t, aed, nulla, ZEPHYRUM, pn);
        }
    }
    alioquin si (nomina)
    {
        chorda_aedificator_appendere_literis(aed, "MAPPA (nomina)");
    }
    alioquin
    {
        chorda_aedificator_appendere_literis(aed,
            "MAPPA - arbor regionum, numeri subarboris per nodum"
            " (parca aperta (dormientia = visa non fixa) \xc2\xb7"
            " quaestiones consilii \xc2\xb7 vitia \xc2\xb7 opera"
            " \xc2\xb7 visiones \xc2\xb7 tactus ultimus)");
    }
    radices = _mappae_arborem_reddere(t, aed, radix_id, FALSUM, nomina,
        plena, pn);
    si (radices == ZEPHYRUM)
    {
        chorda_aedificator_appendere_literis(aed,
            "\n(regiones nullae - addere {genus: \"regio\", titulus,"
            " corpus} radicem primam condit)");
    }
    si (!breviter && !nomina && radix_id.mensura == ZEPHYRUM)
    {
        chorda_aedificator_appendere_literis(aed,
            "\n\nSALUS (menu ordinandi):");
        _mappae_salutem_reddere(t, aed, VERUM, pn);
    }
    _textum_respondere(t, pn, effusio, id,
        chorda_aedificator_finire(aed), FALSUM);
}

/* sectio '## MAPPA' tabulae.md: arbor + lineae sine limine (sine
 * regione, sine corpore); solum cum regio ulla exsistit */
interior vacuum
_tabulae_mappam (
           Tabularium* t,
    ChordaAedificator* aed,
              Piscina* pn)
{
               chorda  nulla;
                  i32  radices;
    ChordaAedificator* sectio = chorda_aedificator_creare(pn, 2048);

    nulla.mensura  = ZEPHYRUM;
    nulla.datum    = NIHIL;
    radices = _mappae_arborem_reddere(t, sectio, nulla, VERUM, FALSUM,
        FALSUM, pn);
    si (radices == ZEPHYRUM)
    {
        redde;
    }
    chorda_aedificator_appendere_literis(aed, "\n## MAPPA\n");
    chorda_aedificator_appendere_chorda(aed,
        chorda_aedificator_finire(sectio));
    _mappae_salutem_reddere(t, aed, FALSUM, pn);
    chorda_aedificator_appendere_literis(aed, "\n");
}

/* compendium rei (K4.2 'breviter'): corpus ut textus purus + notae
 * ultimae III (plicatura eas in statum iam fert) + vincula +
 * affordantiae.
 * OMISSA: datum crudum, ancorae (IO plagularum + sigilla), salus,
 * annales - lectio parcorum vili pro lectore context-budgetato.
 *
 * VINCULA olim hic omissa erant (K4.2); 2026-09-21 REDDITA: lector
 * qui breviario solo utitur impedientia NUMQUAM videbat, et
 * dependentiae quas nemo videt inutiles sunt. Sumptus tectus
 * (VINCULA_OSTENSA_MAXIMA ordines, linea una quisque). */
interior vacuum
_breviarium_reddere (
           Tabularium* t,
    ChordaAedificator* aed,
               chorda  res_id,
            JsonValor* st,
              Piscina* pn)
{
    _caput_rei_reddere(t, aed, res_id, pn);
    si (st != NIHIL)
    {
        JsonValor* corpus_v  = json_objectum_capere(st, "corpus");
        JsonValor* tags_v    = json_objectum_capere(st, "tags");
        JsonValor* notae_v   = json_objectum_capere(st, "notae");

        si (corpus_v != NIHIL && json_est_chorda(corpus_v))
        {
            chorda_aedificator_appendere_literis(aed,
                "\ncorpus ");
            chorda_aedificator_appendere_chorda(aed,
                json_ad_chorda(corpus_v));
        }
        si (   tags_v != NIHIL && json_est_tabulatum(tags_v)
            && json_tabulatum_numerus(tags_v) > ZEPHYRUM)
        {
            i32 i;

            chorda_aedificator_appendere_literis(aed, "\ntags ");
            per (i = ZEPHYRUM;
                 i < json_tabulatum_numerus(tags_v); i++)
            {
                JsonValor* tg = json_tabulatum_obtinere(tags_v,
                    i);

                si (tg == NIHIL || !json_est_chorda(tg))
                {
                    perge;
                }
                si (i > ZEPHYRUM)
                {
                    chorda_aedificator_appendere_literis(aed,
                        " ");
                }
                chorda_aedificator_appendere_chorda(aed,
                    json_ad_chorda(tg));
            }
        }
        si (   notae_v != NIHIL && json_est_tabulatum(notae_v)
            && json_tabulatum_numerus(notae_v) > ZEPHYRUM)
        {
                  i32 n            = json_tabulatum_numerus(notae_v);
                  i32 ostendendae  = n > III ? III : n;
            character numeri[LXIV];
                  i32 i;

            sprintf(numeri, "\nnotae (%d ex %d, recentissima"
                " primum):", (int)ostendendae, (int)n);
            chorda_aedificator_appendere_literis(aed, numeri);
            per (i = ZEPHYRUM; i < ostendendae; i++)
            {
                JsonValor* nv = json_tabulatum_obtinere(notae_v,
                    n - I - i);
                JsonValor* tx;
                JsonValor* cr;
                JsonValor* ac;

                si (nv == NIHIL || !json_est_objectum(nv))
                {
                    perge;
                }
                tx = json_objectum_capere(nv, "textus");
                cr = json_objectum_capere(nv, "creatum");
                ac = json_objectum_capere(nv, "actor");
                chorda_aedificator_appendere_literis(aed,
                    "\n  ");
                si (cr != NIHIL && json_est_chorda(cr))
                {
                    chorda_aedificator_appendere_chorda(aed,
                        json_ad_chorda(cr));
                }
                si (ac != NIHIL && json_est_chorda(ac))
                {
                    chorda_aedificator_appendere_literis(aed,
                        " (");
                    chorda_aedificator_appendere_chorda(aed,
                        json_ad_chorda(ac));
                    chorda_aedificator_appendere_literis(aed,
                        ")");
                }
                chorda_aedificator_appendere_literis(aed, "  ");
                si (tx != NIHIL && json_est_chorda(tx))
                {
                    chorda_aedificator_appendere_chorda(aed,
                        json_ad_chorda(tx));
                }
            }
        }
    }
    /* pagina regionis + decisio parci (mappa II) ante naturam */
    _regionem_reddere(t, aed, res_id, pn);
    _quaestiones_filias_reddere(t, aed, res_id, pn);
    _naturam_reddere(aed, st);
    _refutationem_reddere(aed, st);
    _effectum_reddere(aed, st);
    _vincula_reddere(t, aed, res_id, pn);
    _filios_paratos_reddere(t, aed, res_id, pn);
    _regionis_ordinanda_reddere(t, aed, res_id, pn);
    _actiones_reddere(t, aed, res_id, pn);
}

/* Tectum campi singularis in impressione dati crudi. Campi ordinarii
 * (titulus, siglum, status) longe infra stant; documenta integra
 * longe supra. */
#define DATUM_CAMPUS_MAXIMUS 2048

/* Datum ad IMPRESSIONEM temperare: campos chordarum immanes
 * marcatore substituere.
 *
 * CUR (mensuratum 2026-07-25 in conditorio vivo): unus 'liber' cum
 * de-imagine.md in campo 'fons' vocationem 'res' simplicem in XLV KB
 * contextus vertit. Non est limes conditorii - nulla mensura in
 * validatione camporum, SQLite ad GB, transportus ad LXIV MB - sed
 * laqueus LECTORIS: agens post compactionem orientationem suam uno
 * vocamine comedit, eo ipso momento quo contextus carissimus est.
 *
 * MARCATOR CLAMAT: nomen campi manet et numerus octetorum omissorum
 * nominatur, ergo lector scit et QUID absit et QUANTUM, et campum
 * per viam suam petere potest. Truncatio TACITA hic vitium peius
 * esset quam effusio ipsa - lector 'fons' absentem pro 'fons'
 * vacuo legeret.
 *
 * SOLA impressio 'res' temperatur. '_tab_legere' CONSULTO intacta
 * manet: applicatio fori 'fons' ex lectione LISTAE hodie sumit
 * (apps/forum/assets/index.html: legere('liber') -> ens.datum.fons),
 * ergo suppressio ibi lectorem sententiarum frangeret. Illud latus
 * mutationem BILATERAM poscit (conditorium tacet + applicatio corpus
 * in apertione petit) - res propria, non haec.
 *
 * Fallback: si datum objectum non est, aut parsari non potest, aut
 * nihil immane continet, chorda ORIGINALIS redditur - mos vetus
 * intactus et nulla copia frustra facta. */
/* an clavis in lista commatibus separata stet (spatiis circumcisis).
 * Comparatio TOTA, non substantia: 'fons' 'fons_alter' non capiat. */
interior b32
_in_lista_commatum (
    chorda lista,
    chorda clavis)
{
    i32 i = ZEPHYRUM;

    dum (i < lista.mensura)
    {
        i32 initium = i;
        i32 longitudo;

        dum (i < lista.mensura && lista.datum[i] != ',') i++;
        longitudo = i - initium;
        dum (longitudo > ZEPHYRUM && lista.datum[initium] == ' ')
        {
            initium++;
            longitudo--;
        }
        dum (   longitudo > ZEPHYRUM
             && lista.datum[initium + longitudo - I] == ' ')
        {
            longitudo--;
        }
        si (   longitudo == clavis.mensura && longitudo > ZEPHYRUM
            && memcmp(lista.datum + initium, clavis.datum,
                (memoriae_index)longitudo) == ZEPHYRUM)
        {
            redde VERUM;
        }
        si (i < lista.mensura) i++;   /* comma ipsum */
    }
    redde FALSUM;
}

/* Campos NOMINATOS ex dato tollere (lectio listae).
 *
 * Campus non marcatore SUBSTITUITUR sed TOLLITUR, et clavis nova
 * '<clavis>_omissus' cum mensura additur. Ratio est momenti:
 * marcator in clave ORIGINALI chorda VERA esset, ergo lector qui
 * 'datum.fons' petit textum plausibilem sed falsum acciperet et eum
 * ut documentum parsaret. Clave ablata, idem lector STATIM et
 * MANIFESTE deficit - et mensura adhuc dicit quid absit et quantum.
 *
 * Electio vocatoris est, non politica conditorii: campi longi
 * legitimi ubique sunt (articuli, scholia, codices omnes 'corpus' ex
 * hac ipsa via reddunt), ergo regula mensurae caeca eos truncaret. */
interior JsonValor*
_datum_sine_campis (
    JsonValor* radix,
       chorda  campi,
      Piscina* pn)
{
               JsonValor* novum;
    JsonObjectumIterator  iter;
                  chorda  clavis;
               JsonValor* valor;
                     b32  mutatum = FALSUM;

    si (   radix         == NIHIL || !json_est_objectum(radix)
        || campi.mensura == ZEPHYRUM)
    {
        redde radix;
    }
    novum = json_objectum_creare(pn);
    si (novum == NIHIL) redde radix;

    iter = json_objectum_iterator(radix);
    dum (json_objectum_iterator_proxima(&iter, &clavis, &valor))
    {
        si (   _in_lista_commatum(campi, clavis)
            && clavis.mensura < (i32)C)
        {
            character nota[128];

            sprintf(nota, "%.*s_omissus", (int)clavis.mensura,
                (constans character*)clavis.datum);
            json_objectum_ponere_chorda(novum,
                chorda_ex_literis(nota, pn),
                json_integer_creare(pn,
                    json_est_chorda(valor)
                        ? (s64)json_ad_chorda(valor).mensura
                        : (s64)ZEPHYRUM));
            mutatum = VERUM;
        }
        alioquin
        {
            json_objectum_ponere_chorda(novum, clavis, valor);
        }
    }
    redde mutatum ? novum : radix;
}

interior chorda
_datum_temperatum (
     chorda  datum,
    Piscina* pn)
{
            JsonResultus  r;
               JsonValor* novum;
    JsonObjectumIterator  iter;
                  chorda  clavis;
               JsonValor* valor;
                     b32  mutatum = FALSUM;

    si (datum.mensura <= (i32)DATUM_CAMPUS_MAXIMUS) redde datum;
    r = json_legere(datum, pn);
    si (!r.successus || !json_est_objectum(r.radix)) redde datum;
    novum = json_objectum_creare(pn);
    si (novum == NIHIL) redde datum;

    iter = json_objectum_iterator(r.radix);
    dum (json_objectum_iterator_proxima(&iter, &clavis, &valor))
    {
        si (   json_est_chorda(valor)
            && json_ad_chorda(valor).mensura
                > (i32)DATUM_CAMPUS_MAXIMUS)
        {
            character nota[128];

            sprintf(nota, "<OMISSUM: %lu octeti - campus immanis>",
                (insignatus longus)json_ad_chorda(valor).mensura);
            json_objectum_ponere_chorda(novum, clavis,
                json_chorda_creare_literis(pn, nota));
            mutatum = VERUM;
        }
        alioquin
        {
            json_objectum_ponere_chorda(novum, clavis, valor);
        }
    }
    si (!mutatum) redde datum;
    redde json_scribere(novum, pn);
}

interior vacuum
_tab_res (
    Tabularium* t,
       Piscina* pn,
     JsonValor* id,
     JsonValor* argumenta,
          FILE* effusio)
{
    chorda clavis     = _arg(argumenta, "res");
    chorda ramus_arg  = _arg(argumenta, "ramus");
    chorda breviter   = _arg(argumenta, "breviter");
       b32 breviter_est = _chorda_est(breviter, "verum")
           || _chorda_est(breviter, "true")
           || _chorda_est(breviter, "ita");
               chorda  res_id;
               chorda  datum;
            JsonValor* st = NIHIL;
    ChordaAedificator* aed;

    si (clavis.mensura == ZEPHYRUM)
    {
        _textum_respondere(t, pn, effusio, id,
            _ch("res requiritur (id aut titulus)"), VERUM);
        redde;
    }
    /* in ramo: lectio plicaturae catenae - redditio macra (ancorae/
     * actiones/annales = proiectiones truncales). LEX E2-B1: res =
     * res_id (resolutio tituli truncalis est). */
    si (ramus_arg.mensura > ZEPHYRUM)
    {
        chorda ramus_id = _ramum_solvere(t, ramus_arg, pn);
        chorda status_rami;
        chorda datum_rami;

        si (ramus_id.mensura == ZEPHYRUM)
        {
            _textum_respondere(t, pn, effusio, id,
                _ch("ramus ignotus"), VERUM);
            redde;
        }
        datum_rami = gesta_res_in_ramo_datum(t->mundus,
            _litterae(pn, clavis), _litterae(pn, ramus_id), pn);
        si (datum_rami.mensura == ZEPHYRUM)
        {
            _textum_respondere(t, pn, effusio, id,
                _ch("res in ramo ignota (in ramo res_id"
                    " requiritur - resolutio tituli truncalis"
                    " est)"), VERUM);
            redde;
        }
        status_rami = gesta_res_in_ramo_status(t->mundus,
            _litterae(pn, clavis), _litterae(pn, ramus_id), pn);
        aed = chorda_aedificator_creare(pn, 2048);
        chorda_aedificator_appendere_chorda(aed, clavis);
        chorda_aedificator_appendere_literis(aed, " (in ramo ");
        chorda_aedificator_appendere_chorda(aed, ramus_arg);
        chorda_aedificator_appendere_literis(aed, ")");
        si (status_rami.mensura > ZEPHYRUM)
        {
            chorda_aedificator_appendere_literis(aed,
                "\nstatus ");
            chorda_aedificator_appendere_chorda(aed, status_rami);
        }
        chorda_aedificator_appendere_literis(aed, "\ndatum ");
        chorda_aedificator_appendere_chorda(aed, datum_rami);
        _textum_respondere(t, pn, effusio, id,
            chorda_aedificator_finire(aed), FALSUM);
        redde;
    }
    {
        b32 ambiguum = FALSUM;

        res_id = _res_solvere(t, clavis, pn, &ambiguum);
        si (ambiguum)
        {
            _ambiguitatem_respondere(t, pn, id, clavis, effusio);
            redde;
        }
    }
    si (res_id.mensura == ZEPHYRUM)
    {
        /* simillima ex titulis rerum */
        ChordaAedificator* miss = chorda_aedificator_creare(pn,
            CCLVI);
        ScriniumEnuntiatum* e = scrinium_praeparare(
            gesta_scrinium(t->mundus),
            "SELECT titulus FROM res");
        Xar* tituli = xar_creare(pn, (i32)magnitudo(chorda));

        chorda_aedificator_appendere_literis(miss, "res ignota '");
        chorda_aedificator_appendere_chorda(miss, clavis);
        chorda_aedificator_appendere_literis(miss, "'");
        si (e != NIHIL && tituli != NIHIL)
        {
            i32 n;

            dum (scrinium_gradi(e) == SCRINIUM_ORDO)
            {
                chorda* locus = (chorda*)xar_addere(tituli);

                si (locus != NIHIL)
                {
                    *locus = scrinium_columna_textus(e, 0, pn);
                }
            }
            scrinium_finire(e);
            n = xar_numerus(tituli);
            si (n > ZEPHYRUM)
            {
                chorda* plana = (chorda*)
                    piscina_allocare_ordinatum(pn,
                        (memoriae_index)n * magnitudo(chorda),
                        (memoriae_index)magnitudo(vacuum*));
                SimilitudoFructus fr[III];
                              i32 inventa;
                              i32 i;

                si (plana != NIHIL)
                {
                    per (i = ZEPHYRUM; i < n; i++)
                    {
                        plana[i] = *(chorda*)xar_obtinere(tituli,
                            i);
                    }
                    inventa = similitudo_optima(clavis, plana, n,
                        fr, III);
                    si (inventa > ZEPHYRUM)
                    {
                        chorda_aedificator_appendere_literis(miss,
                            "; simillima:");
                        per (i = ZEPHYRUM; i < inventa; i++)
                        {
                            chorda_aedificator_appendere_literis(
                                miss, i > ZEPHYRUM ? ", " : " ");
                            chorda_aedificator_appendere_chorda(
                                miss, plana[fr[i].index]);
                        }
                    }
                }
            }
        }
        alioquin si (e != NIHIL)
        {
            scrinium_finire(e);
        }
        _textum_respondere(t, pn, effusio, id,
            chorda_aedificator_finire(miss), VERUM);
        redde;
    }
    datum = gesta_res_datum(t->mundus, _litterae(pn, res_id), pn);
    {
        JsonResultus r = json_legere(datum, pn);

        si (r.successus && json_est_objectum(r.radix))
        {
            st = r.radix;
        }
    }
    aed = chorda_aedificator_creare(pn, 4096);
    si (breviter_est)
    {
        _breviarium_reddere(t, aed, res_id, st, pn);
        _textum_respondere(t, pn, effusio, id,
            chorda_aedificator_finire(aed), FALSUM);
        redde;
    }
    _caput_rei_reddere(t, aed, res_id, pn);
    chorda_aedificator_appendere_literis(aed, "\ndatum ");
    chorda_aedificator_appendere_chorda(aed,
        _datum_temperatum(datum, pn));
    si (st != NIHIL)
    {
        _ancoras_reddere(t, aed, st, pn);
    }
    _citationes_reddere(t, aed, res_id);
    /* pagina regionis + decisio parci (mappa II) ante naturam */
    _regionem_reddere(t, aed, res_id, pn);
    _quaestiones_filias_reddere(t, aed, res_id, pn);
    _naturam_reddere(aed, st);
    _refutationem_reddere(aed, st);
    _effectum_reddere(aed, st);
    /* vincula: functio COMMUNIS cum breviario (2026-09-21) */
    _vincula_reddere(t, aed, res_id, pn);
    _regionis_ordinanda_reddere(t, aed, res_id, pn);
    /* salus (superficies passiva K2 - querelae si insana) */
    {
        GestaSalus salus;

        si (   gesta_salutem_aestimare(t->mundus,
                _litterae(pn, res_id), pn, &salus)
            && !salus.sanus)
        {
            i32 i;

            chorda_aedificator_appendere_literis(aed, "\nsalus:");
            per (i = ZEPHYRUM; i < salus.numerus; i++)
            {
                chorda_aedificator_appendere_literis(aed, "\n  [");
                chorda_aedificator_appendere_literis(aed,
                    salus.querelae[i].gravis
                        ? "erratum" : "cautio");
                chorda_aedificator_appendere_literis(aed, "] ");
                chorda_aedificator_appendere_chorda(aed,
                    salus.querelae[i].nuntius);
            }
        }
    }
    /* affordantiae (K3 - superficies passiva): actiones quae rem
     * NUNC ligare possunt */
    _actiones_reddere(t, aed, res_id, pn);
    /* annales entis (XV eventa novissima; truncalia sola - eadem
     * puritas trunci ac proiectio entitatum, alias eventus ramales
     * et duplicata post-fusionem apparerent) */
    {
        ScriniumEnuntiatum* e = scrinium_praeparare(
            gesta_scrinium(t->mundus),
            "SELECT genus_eventus, actor, creatum FROM tessellae"
            " WHERE res_id = ? AND branch_id = ''"
            " ORDER BY seq DESC LIMIT 15");

        si (e != NIHIL)
        {
            scrinium_ligare_textum(e, I, res_id);
            chorda_aedificator_appendere_literis(aed,
                "\nannales (recentissima primum):");
            dum (scrinium_gradi(e) == SCRINIUM_ORDO)
            {
                chorda_aedificator_appendere_literis(aed, "\n  ");
                chorda_aedificator_appendere_chorda(aed,
                    scrinium_columna_textus(e, II, pn));
                chorda_aedificator_appendere_literis(aed, "  ");
                chorda_aedificator_appendere_chorda(aed,
                    scrinium_columna_textus(e, 0, pn));
                chorda_aedificator_appendere_literis(aed, " (");
                chorda_aedificator_appendere_chorda(aed,
                    scrinium_columna_textus(e, I, pn));
                chorda_aedificator_appendere_literis(aed, ")");
            }
            scrinium_finire(e);
        }
    }
    _textum_respondere(t, pn, effusio, id,
        chorda_aedificator_finire(aed), FALSUM);
}

/* tacere: cautionem vigiliae per N responsa supprimere - agnitio
 * explicita (politica in lib/vigilia; consilium Fran 2026-07-17).
 * Responsum confirmationis ipsum per infundibulum fluit et unum e
 * numero absumit - consulto, simplicitas vincit. */
interior vacuum
_tab_tacere (
    Tabularium* t,
       Piscina* pn,
     JsonValor* id,
     JsonValor* argumenta,
          FILE* effusio)
{
    JsonValor* v = (argumenta != NIHIL)
        ? json_objectum_capere(argumenta, "responsa") : NIHIL;
          s64 responsa = ZEPHYRUM;
    character buf[CXCII];

    si (v != NIHIL && json_est_integer(v))
    {
        responsa = json_ad_integer(v);
    }
    alioquin si (v != NIHIL && json_est_chorda(v))
    {
        responsa = (s64)atoi(_litterae(pn, json_ad_chorda(v)));
    }
    si (responsa <= (s64)ZEPHYRUM)
    {
        _textum_respondere(t, pn, effusio, id,
            _ch("responsa (numerus positivus) requiritur"), VERUM);
        redde;
    }
    si (!vigilia_tacere(t->vigilia, (i32)responsa,
            (s64)time(NIHIL)))
    {
        _textum_respondere(t, pn, effusio, id,
            _ch("vigilia recens - nihil tacendum"), FALSUM);
        redde;
    }
    sprintf(buf, "vigilia tacet per %ld responsa (re-armabitur:"
        " numero exhausto, quiete %d s sine petitionibus,"
        " commissione, causa nova)", (longus)responsa,
        (int)VIGILIA_QUIES_SECUNDA);
    {
        chorda textus;
        unio { character* b; i8* m; } u;

        u.b             = buf;
        textus.datum    = u.m;
        textus.mensura  = (i32)strlen(buf);
        _textum_respondere(t, pn, effusio, id, textus, FALSUM);
    }
}

/* renovare: residentem stalum per launcherum renovare (01KYQ4T5EE,
 * exemplar legati _legati_renovare). Explorator praevius =
 * launcher -struere ut infans (exec/exitus revocari non possunt -
 * aedificatio ANTE probatur; defectus residentem vivum stalumque
 * relinquit; linea prima effusionis = signum novum). Modus stdio:
 * exec in currere post responsum effusum; modus daemon
 * (renovatio_exitus): exitus mundus post connexionem clausam -
 * petitio proxima per start-if-absent fori recentem gignit. */
interior vacuum
_tab_renovare (
    Tabularium* t,
       Piscina* pn,
     JsonValor* id,
          FILE* effusio)
{
         VigiliaStatus  status = vigilia_inspicere(t->vigilia, pn);
    constans character* via;

    si (status == VIGILIA_RECENS)
    {
        ChordaAedificator* aed = chorda_aedificator_creare(pn,
            (memoriae_index)CCLVI);
        constans character* breve = vigilia_signum_breve(
            t->vigilia);

        chorda_aedificator_appendere_literis(aed,
            "iam recens (signum ");
        chorda_aedificator_appendere_literis(aed,
            breve[ZEPHYRUM] != '\0' ? breve : "0");
        chorda_aedificator_appendere_literis(aed,
            ") - nihil agendum");
        _textum_respondere(t, pn, effusio, id,
            chorda_aedificator_finire(aed), FALSUM);
        redde;
    }

    /* via renovatoris: cfg (probationes stipulam dant) aut
     * launcher canonicus per modum; perennis - exec post pn */
    si (t->via_renovatoris != NIHIL)
    {
        via = t->via_renovatoris;
    }
    alioquin
    {
        constans character* cauda = t->renovatio_exitus
            ? "/gesta/tabulariumd.sh" : "/gesta/tabularium.sh";
        memoriae_index  m_radix = strlen(t->radix);
        memoriae_index  m_cauda = strlen(cauda);
             character* d = (character*)piscina_allocare(t->piscina,
                 m_radix + m_cauda + I);

        si (d == NIHIL)
        {
            _textum_respondere(t, pn, effusio, id,
                _ch("memoria deficit"), VERUM);
            redde;
        }
        memcpy(d, t->radix, m_radix);
        memcpy(d + m_radix, cauda, m_cauda + I);
        via = d;
    }

    {
        constans character* argumenta[III];
         ProcessusResultus  r;

        argumenta[ZEPHYRUM]  = via;
        argumenta[I]         = "-struere";
        argumenta[II]        = NIHIL;
        r                    = processus_exsequi(argumenta, 120000, pn);
        si (!r.successus || r.codex_exitus != ZEPHYRUM)
        {
            ChordaAedificator* aed = chorda_aedificator_creare(pn,
                (memoriae_index)2048);

            chorda_aedificator_appendere_literis(aed,
                "renovatio RECUSATA - explorator praevius fractus"
                " (");
            si (!r.successus)
            {
                chorda_aedificator_appendere_literis(aed,
                    processus_error_nomen(r.error));
            }
            alioquin
            {
                chorda_aedificator_appendere_literis(aed,
                    "exitus ");
                chorda_aedificator_appendere_i32(aed,
                    r.codex_exitus);
            }
            chorda_aedificator_appendere_literis(aed,
                "); residens vivus stalusque manet");
            si (r.erratum.mensura > ZEPHYRUM)
            {
                chorda cauda_er = r.erratum;

                si (cauda_er.mensura > 800)
                {
                    cauda_er.datum    += cauda_er.mensura - 800;
                    cauda_er.mensura  = 800;
                }
                chorda_aedificator_appendere_literis(aed,
                    "\n--- erratum aedificationis (cauda) ---\n");
                chorda_aedificator_appendere_chorda(aed, cauda_er);
            }
            _textum_respondere(t, pn, effusio, id,
                chorda_aedificator_finire(aed), VERUM);
            redde;
        }
        {
            ChordaAedificator* aed = chorda_aedificator_creare(pn,
                (memoriae_index)DXII);
            chorda signum_novum = r.effusio;
               i32 i;

            per (i = ZEPHYRUM; i < signum_novum.mensura; i++)
            {
                si (signum_novum.datum[i] == '\n')
                {
                    signum_novum.mensura = i;
                    frange;
                }
            }
            si (signum_novum.mensura > LXIV)
            {
                signum_novum.mensura = LXIV;
            }
            chorda_aedificator_appendere_literis(aed,
                "renovatio parata (causa: ");
            chorda_aedificator_appendere_literis(aed,
                vigilia_causa(t->vigilia));
            chorda_aedificator_appendere_literis(aed,
                "; signum novum ");
            chorda_aedificator_appendere_chorda(aed, signum_novum);
            si (t->renovatio_exitus)
            {
                chorda_aedificator_appendere_literis(aed,
                    ") - post hoc responsum exeo; petitio proxima"
                    " daemonem recentem gignet (start-if-absent)");
            }
            alioquin
            {
                chorda_aedificator_appendere_literis(aed,
                    ") - post hoc responsum me transformo; petitio"
                    " proxima residentem novum inveniet");
            }
            t->via_renovatoris_parata  = via;
            t->renovandum              = VERUM;
            _textum_respondere(t, pn, effusio, id,
                chorda_aedificator_finire(aed), FALSUM);
        }
    }
}

interior vacuum
_tab_census (
    Tabularium* t,
       Piscina* pn,
     JsonValor* argumenta,
     JsonValor* id,
          FILE* effusio)
{
    ChordaAedificator* aed  = chorda_aedificator_creare(pn, 4096);
                  b32  tags_omnia = _chorda_est(
                      _arg(argumenta, "tags"), "omnia");
                  Xar* cg   =
                      gesta_census_generum(t->mundus, pn);
                  Xar* ct   =
                      gesta_census_tagorum(t->mundus, pn);
            character numeri[LXIV];
                  i32 i;

    chorda_aedificator_appendere_literis(aed, "genera x status:");
    si (cg != NIHIL)
    {
        per (i = ZEPHYRUM; i < xar_numerus(cg); i++)
        {
            GestaCensusOrdo* o = (GestaCensusOrdo*)xar_obtinere(cg,
                i);

            si (o == NIHIL)
            {
                perge;
            }
            chorda_aedificator_appendere_literis(aed, "\n  ");
            chorda_aedificator_appendere_chorda(aed, o->genus);
            chorda_aedificator_appendere_literis(aed, "/");
            chorda_aedificator_appendere_chorda(aed, o->status);
            sprintf(numeri, "  %d", (int)o->numerus);
            chorda_aedificator_appendere_literis(aed, numeri);
        }
    }
    /* NUMERI VISUS PARATA: fons IDEM ac instrumentum parata
     * (_parata_computare), non numeratio altera quae discrepare
     * posset. Census = tabula instrumentorum; singula parata dat. */
    {
        chorda  scopus_nullus;
           Xar* nodi;
           i32  classes[PARATUM_NUMERUS];

        scopus_nullus.mensura  = ZEPHYRUM;
        scopus_nullus.datum    = NIHIL;
        per (i = ZEPHYRUM; i < PARATUM_NUMERUS; i++)
        {
            classes[i] = ZEPHYRUM;
        }
        nodi = _parata_computare(t, scopus_nullus, pn);
        si (nodi != NIHIL)
        {
            character linea[CCLVI];

            per (i = ZEPHYRUM; i < xar_numerus(nodi); i++)
            {
                ParatiNodus* n = (ParatiNodus*)xar_obtinere(nodi,
                    i);

                si (n != NIHIL && (i32)n->classis < PARATUM_NUMERUS)
                {
                    classes[(i32)n->classis]++;
                }
            }
            sprintf(linea, "\nparata: ad laborem %d, ad consilium"
                " %d, ad clausuram %d, exspectant Franum %d,"
                " ad colloquium %d, impedita %d  (singula: parata {})",
                (int)classes[PARATUM_LABORI],
                (int)classes[PARATUM_CONSILIO],
                (int)classes[PARATUM_CLAUSURAE],
                (int)classes[PARATUM_HOMINI],
                (int)classes[PARATUM_COLLOQUIO],
                (int)classes[PARATUM_IMPEDITUM]);
            chorda_aedificator_appendere_literis(aed, linea);
        }
    }
    /* TAGS: summa CENSUS_TAGORUM_TECTUM ordinarie (ingenium ea iam
     * numero descendente ordinat). Mensuratum 2026-09-21 in
     * conditorio vivo: DXI tags distincta, CCLII SEMEL usa - cauda
     * quae nihil orientat ~CDL lineas per vocationem constabat, eo
     * momento quo contextus carissimus est. Truncatio NUMERATUR et
     * viam ad omnia nominat - numquam tacita. */
    chorda_aedificator_appendere_literis(aed, "\ntags:");
    si (ct != NIHIL)
    {
        i32 reliqua  = ZEPHYRUM;
        i32 semel    = ZEPHYRUM;

        per (i = ZEPHYRUM; i < xar_numerus(ct); i++)
        {
            GestaTagNumerus* tn = (GestaTagNumerus*)xar_obtinere(
                ct, i);

            si (tn == NIHIL)
            {
                perge;
            }
            si (!tags_omnia && i >= CENSUS_TAGORUM_TECTUM)
            {
                reliqua++;
                si (tn->numerus == (s64)I)
                {
                    semel++;
                }
                perge;
            }
            chorda_aedificator_appendere_literis(aed, "\n  ");
            chorda_aedificator_appendere_chorda(aed, tn->tag);
            sprintf(numeri, "  %d", (int)tn->numerus);
            chorda_aedificator_appendere_literis(aed, numeri);
        }
        si (reliqua > ZEPHYRUM)
        {
            character linea[CCLVI];

            sprintf(linea, "\n  (et alia %d tags, quorum %d semel"
                " usa - census {tags: \"omnia\"} omnia dat;"
                " quaerere {tag} unum sequitur)",
                (int)reliqua, (int)semel);
            chorda_aedificator_appendere_literis(aed, linea);
        }
    }
    /* RES SAEPISSIME ICTAE: pretium MENSURATUM (quotiens res
     * iterum momordit), non momentum aestimatum. Tacet omnino si
     * nulla res icta est - sectio vacua tantum spatium consumit. */
    {
        Xar* ci = gesta_census_ictuum(t->mundus, (i32)X, pn);

        si (ci != NIHIL && xar_numerus(ci) > ZEPHYRUM)
        {
            chorda_aedificator_appendere_literis(aed,
                "\nres saepissime ICTAE (apertae):");
            per (i = ZEPHYRUM; i < xar_numerus(ci); i++)
            {
                GestaIctusOrdo* o = (GestaIctusOrdo*)xar_obtinere(
                    ci, i);

                si (o == NIHIL)
                {
                    perge;
                }
                sprintf(numeri, "\n  %dx  ", (int)o->ictus);
                chorda_aedificator_appendere_literis(aed, numeri);
                chorda_aedificator_appendere_chorda(aed, o->res_id);
                chorda_aedificator_appendere_literis(aed, "  ");
                chorda_aedificator_appendere_chorda(aed, o->titulus);
            }
        }
    }
    sprintf(numeri, "\nseq ultima %d; hwm res %d",
        (int)gesta_seq_ultima(t->mundus),
        (int)gesta_hwm(t->mundus, "res"));
    chorda_aedificator_appendere_literis(aed, numeri);
    si (vigilia_signum_breve(t->vigilia)[ZEPHYRUM] != '\0')
    {
        chorda_aedificator_appendere_literis(aed, "\nbinarium ");
        chorda_aedificator_appendere_literis(aed,
            vigilia_signum_breve(t->vigilia));
    }
    /* salus copiae (superficies passiva K2; percursus plenus -
     * parcum 'salus per sordidas' ad copias maiores) */
    {
        Xar* ins = gesta_insalubres_enumerare(t->mundus, NIHIL,
            pn);

        si (ins != NIHIL)
        {
            sprintf(numeri, "\ninsalubres %d",
                (int)xar_numerus(ins));
            chorda_aedificator_appendere_literis(aed, numeri);
        }
    }
    /* K4: rami activi (proiectio truncalis - res generis ramus) */
    {
        ScriniumEnuntiatum* e = scrinium_praeparare(
            gesta_scrinium(t->mundus),
            "SELECT COUNT(*) FROM res WHERE genus = 'ramus'"
            " AND status = 'activus'");

        si (e != NIHIL)
        {
            si (scrinium_gradi(e) == SCRINIUM_ORDO)
            {
                sprintf(numeri, "\nrami activi %d",
                    (int)scrinium_columna_numerus(e, 0));
                chorda_aedificator_appendere_literis(aed, numeri);
            }
            scrinium_finire(e);
        }
    }
    /* frustum D: salus citationum ex codice (res= in annotationibus
     * contra tabulam - dimidium code->board putredinis
     * bidirectionalis; inresolutae nominatae) */
    {
        i32 i;
        i32 summa_citationum  = ZEPHYRUM;
        i32 inresolutae       = ZEPHYRUM;

        si (!t->citationes_temptatae)
        {
            _citationes_onerare(t);
        }
        si (   t->citationes != NIHIL
            && xar_numerus(t->citationes) > ZEPHYRUM)
        {
            per (i = ZEPHYRUM; i < xar_numerus(t->citationes); i++)
            {
                constans CitatioOrdo* ordo =
                    (constans CitatioOrdo*)xar_obtinere(
                        t->citationes, i);
                   b32 ambiguum = FALSUM;
                chorda inventa;

                summa_citationum++;
                inventa = _res_per_praefixum(t, ordo->praefixum,
                    pn, &ambiguum);
                si (inventa.mensura == ZEPHYRUM && !ambiguum)
                {
                    inresolutae++;
                    chorda_aedificator_appendere_literis(aed,
                        i == ZEPHYRUM || inresolutae == I
                            ? "\n" : "");
                    chorda_aedificator_appendere_literis(aed,
                        "\nCAUTIO citatio ex codice inresoluta: ");
                    chorda_aedificator_appendere_chorda(aed,
                        ordo->praefixum);
                    chorda_aedificator_appendere_literis(aed,
                        " (");
                    chorda_aedificator_appendere_literis(aed,
                        ordo->sedes);
                    chorda_aedificator_appendere_literis(aed, ")");
                }
            }
            sprintf(numeri, "\ncitationes ex codice %d"
                " (inresolutae %d)", (int)summa_citationum,
                (int)inresolutae);
            chorda_aedificator_appendere_literis(aed, numeri);
        }
    }
    _textum_respondere(t, pn, effusio, id,
        chorda_aedificator_finire(aed), FALSUM);
}

/* summarium eventus: campus primus textualis ex dato (ordo fixus -
 * notae textum, status novum, creationes titulum ostendunt) */
/* cursor lectionis (F4 forum): titulus fixus in tabula
 * consumptorum exsistente (INSERT OR REPLACE - clavis primaria).
 * NB: scrinium proiectio rescribilis est - cursor perditus =
 * salutatio iterata, non damnum (acceptum). */
#define TABULARIUM_LECTOR "claude-lectum"

interior s64
_lectum_capere (
    Tabularium* t,
           b32* exstat)
{
    ScriniumEnuntiatum* e;
                   s64  seq = ZEPHYRUM;

    *exstat = FALSUM;
    e = scrinium_praeparare(gesta_scrinium(t->mundus),
        "SELECT seq FROM consumptores WHERE titulus = ?");
    si (e == NIHIL)
    {
        redde ZEPHYRUM;
    }
    scrinium_ligare_textum(e, I, _ch(TABULARIUM_LECTOR));
    si (scrinium_gradi(e) == SCRINIUM_ORDO)
    {
        seq      = scrinium_columna_numerus(e, 0);
        *exstat  = VERUM;
    }
    scrinium_finire(e);
    redde seq;
}

interior vacuum
_lectum_ponere (
    Tabularium* t,
           s64  seq)
{
    ScriniumEnuntiatum* e = scrinium_praeparare(
        gesta_scrinium(t->mundus),
        "INSERT OR REPLACE INTO consumptores(titulus, seq)"
        " VALUES(?, ?)");

    si (e == NIHIL)
    {
        redde;
    }
    scrinium_ligare_textum(e, I, _ch(TABULARIUM_LECTOR));
    scrinium_ligare_numerum(e, II, seq);
    (vacuum)scrinium_gradi(e);
    scrinium_finire(e);
}

interior s64
_seq_maximum (
    Tabularium* t)
{
    ScriniumEnuntiatum* e = scrinium_praeparare(
        gesta_scrinium(t->mundus),
        "SELECT COALESCE(MAX(seq), 0) FROM tessellae"
        " WHERE branch_id = ''");
    s64 m = ZEPHYRUM;

    si (e == NIHIL)
    {
        redde ZEPHYRUM;
    }
    si (scrinium_gradi(e) == SCRINIUM_ORDO)
    {
        m = scrinium_columna_numerus(e, 0);
    }
    scrinium_finire(e);
    redde m;
}

/* numerus eventuum non lectorum - EODEM praedicato ac lectio
 * ab_lecto (genera G0): eventa datorum exclusa, ne salutatio NOVA
 * aut "plura restant" epistulas promittat quas lectio negabit
 * (inventum portae vivae G1: promissum falsum = fossa vana) */
interior s64
_nova_numerare (
    Tabularium* t,
           s64  post)
{
    ScriniumEnuntiatum* e = scrinium_praeparare(
        gesta_scrinium(t->mundus),
        "SELECT COUNT(*) FROM tessellae t"
        " LEFT JOIN res r ON r.res_id = t.res_id"
        " WHERE t.branch_id = '' AND t.seq > ?"
        " AND NOT EXISTS (SELECT 1 FROM genera g"
        "  WHERE g.titulus = r.genus AND g.usor = 1)"
        " AND NOT EXISTS (SELECT 1 FROM membra ma"
        "  JOIN res ra ON ra.res_id = ma.membrum"
        "  JOIN genera ga ON ga.titulus = ra.genus"
        "  WHERE ma.res_id = t.res_id AND ma.pars = 'a'"
        "  AND ga.usor = 1)");
    s64 n = ZEPHYRUM;

    si (e == NIHIL)
    {
        redde ZEPHYRUM;
    }
    scrinium_ligare_numerum(e, I, post);
    si (scrinium_gradi(e) == SCRINIUM_ORDO)
    {
        n = scrinium_columna_numerus(e, 0);
    }
    scrinium_finire(e);
    redde n;
}

interior chorda
_actum_summarium (
    Piscina* pn,
     chorda  datum)
{
          chorda vacua;
    JsonResultus r;
    interior constans character* constans CLAVES[] = {
        "textus", "novus", "corpus", "titulus", "actio",
        "verbum", "clavis", "valor", NIHIL
    };
    i32 k;

    vacua.mensura  = ZEPHYRUM;
    vacua.datum    = NIHIL;
    si (datum.mensura == ZEPHYRUM)
    {
        redde vacua;
    }
    r = json_legere(datum, pn);
    si (!r.successus || !json_est_objectum(r.radix))
    {
        redde vacua;
    }
    per (k = ZEPHYRUM; CLAVES[k] != NIHIL; k++)
    {
        JsonValor* v = json_objectum_capere(r.radix, CLAVES[k]);

        si (v != NIHIL && json_est_chorda(v))
        {
            redde json_ad_chorda(v);
        }
    }
    redde vacua;
}

/* acta (K4.5 frustum 1): cauda fluminis eventuum globalis trans
 * res omnes - superficies recensionis contractus scribae ("quid
 * hodie scriptum est" una quaestione). Truncus solus (branch_id
 * vacuum; param ramus = futurum nominatum). */
interior vacuum
_tab_acta (
    Tabularium* t,
       Piscina* pn,
     JsonValor* argumenta,
     JsonValor* id,
          FILE* effusio)
{
     ChordaAedificator* aed = chorda_aedificator_creare(pn, 4096);
    ScriniumEnuntiatum* e;
                   s64  quantum        = XXV;
                chorda  genus_f        = _arg(argumenta, "genus");
                chorda  actor_f        = _arg(argumenta, "actor");
                chorda  ab_lecto       = _arg(argumenta, "ab_lecto");
                   b32  modus_lecti    = _chorda_est(ab_lecto, "verum");
                   s64  solum          = ZEPHYRUM;
                   s64  maximum_visum  = ZEPHYRUM;
             character  buf[CXCII];
                   i32  numerus = ZEPHYRUM;

    si (argumenta != NIHIL)
    {
        JsonValor* v = json_objectum_capere(argumenta, "quantum");

        si (v != NIHIL && json_est_integer(v))
        {
            quantum = json_ad_integer(v);
        }
        alioquin si (v != NIHIL && json_est_chorda(v))
        {
            quantum = (s64)atoi(_litterae(pn, json_ad_chorda(v)));
        }
    }
    si (quantum < (s64)I) quantum = (s64)XXV;
    si (quantum > (s64)CC) quantum = (s64)CC;
    si (genus_f.datum == NIHIL) genus_f = _ch("");
    si (actor_f.datum == NIHIL) actor_f = _ch("");

    si (modus_lecti)
    {
        /* F4: eventa non lecta VETUSTISSIMA PRIMUM (ordo
         * lectionis); cursor provehitur ad maximum redditum */
        b32 exstat = FALSUM;

        solum = _lectum_capere(t, &exstat);
        si (!exstat)
        {
            solum = _seq_maximum(t);
            _lectum_ponere(t, solum);
        }
        maximum_visum = solum;
        /* genera G0: eventa rerum generum usoris (usor=1) et
         * nexuum quorum membrum-a res usoris est EXCLUSA -
         * epistulae = colloquium, non res datorum; creatio
         * definitionis (genus systematis) epistula manet. Acta
         * plena (sine ab_lecto) omnia retinent. */
        e = scrinium_praeparare(gesta_scrinium(t->mundus),
            "SELECT t.seq, t.creatum, t.actor, t.genus_eventus,"
            " t.res_id, t.datum, r.titulus"
            " FROM tessellae t"
            " LEFT JOIN res r ON r.res_id = t.res_id"
            " WHERE t.branch_id = ''"
            " AND t.seq > ?"
            " AND (? = '' OR t.genus_eventus = ?)"
            " AND (? = '' OR t.actor = ?)"
            " AND NOT EXISTS (SELECT 1 FROM genera g"
            "  WHERE g.titulus = r.genus AND g.usor = 1)"
            " AND NOT EXISTS (SELECT 1 FROM membra ma"
            "  JOIN res ra ON ra.res_id = ma.membrum"
            "  JOIN genera ga ON ga.titulus = ra.genus"
            "  WHERE ma.res_id = t.res_id AND ma.pars = 'a'"
            "  AND ga.usor = 1)"
            " ORDER BY t.seq ASC LIMIT ?");
        si (e == NIHIL)
        {
            _textum_respondere(t, pn, effusio, id,
                _ch("acta: praeparatio scrinii fracta"), VERUM);
            redde;
        }
        scrinium_ligare_numerum(e, I, solum);
        scrinium_ligare_textum(e, II, genus_f);
        scrinium_ligare_textum(e, III, genus_f);
        scrinium_ligare_textum(e, IV, actor_f);
        scrinium_ligare_textum(e, V, actor_f);
        scrinium_ligare_numerum(e, VI, quantum);
        chorda_aedificator_appendere_literis(aed,
            "acta non lecta (vetustissima primum):");
    }
    alioquin
    {
        e = scrinium_praeparare(gesta_scrinium(t->mundus),
            "SELECT t.seq, t.creatum, t.actor, t.genus_eventus,"
            " t.res_id, t.datum, r.titulus"
            " FROM tessellae t"
            " LEFT JOIN res r ON r.res_id = t.res_id"
            " WHERE t.branch_id = ''"
            " AND (? = '' OR t.genus_eventus = ?)"
            " AND (? = '' OR t.actor = ?)"
            " ORDER BY t.seq DESC LIMIT ?");
        si (e == NIHIL)
        {
            _textum_respondere(t, pn, effusio, id,
                _ch("acta: praeparatio scrinii fracta"), VERUM);
            redde;
        }
        scrinium_ligare_textum(e, I, genus_f);
        scrinium_ligare_textum(e, II, genus_f);
        scrinium_ligare_textum(e, III, actor_f);
        scrinium_ligare_textum(e, IV, actor_f);
        scrinium_ligare_numerum(e, V, quantum);
        chorda_aedificator_appendere_literis(aed,
            "acta recentia (recentissima primum):");
    }
    dum (scrinium_gradi(e) == SCRINIUM_ORDO)
    {
           s64 seq        = (s64)scrinium_columna_numerus(e, 0);
        chorda creatum    = scrinium_columna_textus(e, I, pn);
        chorda actor      = scrinium_columna_textus(e, II, pn);
        chorda genus_ev   = scrinium_columna_textus(e, III, pn);
        chorda res_id     = scrinium_columna_textus(e, IV, pn);
        chorda datum      = scrinium_columna_textus(e, V, pn);
        chorda titulus    = scrinium_columna_textus(e, VI, pn);
        chorda summarium  = _actum_summarium(pn, datum);

        sprintf(buf, "\n%ld  ", (longus)seq);
        chorda_aedificator_appendere_literis(aed, buf);
        si (creatum.mensura > XVI) creatum.mensura = XVI;
        chorda_aedificator_appendere_chorda(aed, creatum);
        chorda_aedificator_appendere_literis(aed, "  ");
        chorda_aedificator_appendere_chorda(aed, actor);
        chorda_aedificator_appendere_literis(aed, "  ");
        chorda_aedificator_appendere_chorda(aed, genus_ev);
        chorda_aedificator_appendere_literis(aed, "  ");
        si (titulus.mensura > ZEPHYRUM)
        {
            chorda_aedificator_appendere_chorda(aed, titulus);
        }
        alioquin
        {
            /* res sine plicatura (genus-eventus systematis) -
             * praefixum res_id */
            si (res_id.mensura > X) res_id.mensura = X;
            chorda_aedificator_appendere_chorda(aed, res_id);
        }
        si (   summarium.mensura > ZEPHYRUM
            && !chorda_aequalis(summarium, titulus))
        {
            i32 finis = summarium.mensura;
            i32 j;
            b32 sectum = FALSUM;

            per (j = ZEPHYRUM; j < finis; j++)
            {
                si (summarium.datum[j] == '\n')
                {
                    finis   = j;
                    sectum  = VERUM;
                    frange;
                }
            }
            si (finis > LXXX)
            {
                finis   = LXXX;
                sectum  = VERUM;
            }
            summarium.mensura = finis;
            chorda_aedificator_appendere_literis(aed, " - ");
            chorda_aedificator_appendere_chorda(aed, summarium);
            si (sectum)
            {
                chorda_aedificator_appendere_literis(aed, "...");
            }
        }
        si (seq > maximum_visum)
        {
            maximum_visum = seq;
        }
        numerus++;
    }
    scrinium_finire(e);
    si (modus_lecti)
    {
        si (numerus == ZEPHYRUM)
        {
            chorda_aedificator_appendere_literis(aed,
                "\n  (nihil novi)");
        }
        alioquin
        {
            s64 restant;

            _lectum_ponere(t, maximum_visum);
            restant = _nova_numerare(t, maximum_visum);
            si (restant > (s64)ZEPHYRUM)
            {
                sprintf(buf, "\n  ... et %ld plura restant"
                    " (acta ab_lecto iterum)", (longus)restant);
                chorda_aedificator_appendere_literis(aed, buf);
            }
        }
    }
    alioquin si (numerus == ZEPHYRUM)
    {
        chorda_aedificator_appendere_literis(aed,
            "\n  (nulla - filtra nimis arta?)");
    }
    _textum_respondere(t, pn, effusio, id,
        chorda_aedificator_finire(aed), FALSUM);
}

/* legere (F2 forum): lectio structurata pro apps - textus responsi
 * = TABULATUM JSON rerum recentissimarum primum. Datum plicatum
 * INSERTUM ut obiectum (corpus/signatura/tags gratis); actor ex
 * eventu creationis (subquaestio); respondet_ad ex membris (a ->
 * b) - verbum per LIKE in dato nexus (cruditas v1 commentata:
 * verbum fori unicum, json_extract vitatum). */
interior vacuum
_tab_legere (
    Tabularium* t,
       Piscina* pn,
     JsonValor* argumenta,
     JsonValor* id,
          FILE* effusio)
{
    ScriniumEnuntiatum* e;
                   s64  quantum       = L;
                chorda  genus_f       = _arg(argumenta, "genus");
                chorda  status_f      = _arg(argumenta, "status");
                chorda  res_f         = _arg(argumenta, "res");
                chorda  sine_campis   = _arg(argumenta, "sine_campis");
                chorda  nexus_verbum  = _arg(argumenta, "nexus_verbum");
                chorda  nexus_ad      = _arg(argumenta, "nexus_ad");
             JsonValor* tabulatum     = json_tabulatum_creare(pn);

    si (argumenta != NIHIL)
    {
        JsonValor* v = json_objectum_capere(argumenta, "quantum");

        si (v != NIHIL && json_est_integer(v))
        {
            quantum = json_ad_integer(v);
        }
        alioquin si (v != NIHIL && json_est_chorda(v))
        {
            quantum = (s64)atoi(_litterae(pn, json_ad_chorda(v)));
        }
    }
    si (quantum < (s64)I) quantum = (s64)L;
    si (quantum > (s64)CC) quantum = (s64)CC;
    si (genus_f.datum == NIHIL) genus_f = _ch("");
    si (status_f.datum == NIHIL) status_f = _ch("");
    si (res_f.datum == NIHIL) res_f = _ch("");
    si (sine_campis.datum == NIHIL) sine_campis = _ch("");
    si (nexus_verbum.datum == NIHIL) nexus_verbum = _ch("");
    si (nexus_ad.datum == NIHIL) nexus_ad = _ch("");
    /* praefixum ULID in 'nexus_ad' quoque resolvere: destinatio
     * eodem more nominatur quo 'res' (comitas eadem, aliter
     * praefixum TACITE nihil congrueret) */
    si (_fragmentum_ulid(nexus_ad, pn).mensura > ZEPHYRUM)
    {
        chorda plenum = _res_per_fragmentum(t,
            _fragmentum_ulid(nexus_ad, pn), pn, NIHIL);

        si (plenum.mensura > ZEPHYRUM)
        {
            nexus_ad = plenum;
        }
    }
    /* praefixum ULID in 'res' ad id plenum resolvere (01KYR7XMM9:
     * praefixum antea [] TACITE reddebat): stampae capturarum
     * (XII+ signa) et praefixa manu data. Congruentia exacta
     * manet; ambiguum aut absens = tabulatum vacuum ut antea. */
    si (_fragmentum_ulid(res_f, pn).mensura > ZEPHYRUM)
    {
        chorda plenum = _res_per_fragmentum(t,
            _fragmentum_ulid(res_f, pn), pn, NIHIL);

        si (plenum.mensura > ZEPHYRUM)
        {
            res_f = plenum;
        }
    }

    e = scrinium_praeparare(gesta_scrinium(t->mundus),
        "SELECT r.res_id, r.genus, r.titulus, r.status, r.datum,"
        " r.creatum, r.mutatum,"
        " (SELECT tc.actor FROM tessellae tc"
        "  WHERE tc.res_id = r.res_id"
        "  AND tc.genus_eventus = 'creatio' AND tc.branch_id = ''"
        "  ORDER BY tc.seq LIMIT 1),"
        " (SELECT mb.membrum FROM membra ma"
        "  JOIN res n ON n.res_id = ma.res_id"
        "   AND n.genus = 'nexus' AND n.status = 'vigens'"
        "   AND n.datum LIKE '%\"verbum\":\"respondet-ad\"%'"
        "  JOIN membra mb ON mb.res_id = ma.res_id"
        "   AND mb.pars = 'b'"
        "  WHERE ma.pars = 'a' AND ma.membrum = r.res_id"
        "  LIMIT 1)"
        " FROM res r"
        " WHERE (? = '' OR r.genus = ?)"
        " AND (? = '' OR r.status = ?)"
        " AND (? = '' OR r.res_id = ?)"
        /* filtrum nexus: 'quae res ad HANC per HOC verbum ligantur'.
         * Sine eo consumptor genus TOTUM legere et clientis-latere
         * seligere debet - quod tectum CC in bilancem GLOBALEM
         * vertit (capitula omnium librorum uno pretio), et truncatio
         * ut 'liber hic pauca capitula habet' legitur.
         *
         * Custodia utrumque-vacuum NECESSARIA est: sine ea EXISTS
         * ad 'nexum quemlibet habet' degeneraret et res sine nexu
         * omnes TACITE excideret - filtrum quod nemo petivit.
         *
         * json_extract, NON LIKE: verbum ab usore venit, et '%' in
         * exemplari LIKE character vagus est - congruentia falsa
         * sine ullo signo. (respondet_ad supra LIKE fixum retinet:
         * verbum ibi litterale est.) */
        " AND ((? = '' AND ? = '') OR EXISTS ("
        "  SELECT 1 FROM membra ma"
        "  JOIN res n ON n.res_id = ma.res_id"
        "   AND n.genus = 'nexus' AND n.status = 'vigens'"
        "  JOIN membra mb ON mb.res_id = ma.res_id"
        "   AND mb.pars = 'b'"
        "  WHERE ma.pars = 'a' AND ma.membrum = r.res_id"
        "   AND (? = '' OR json_extract(n.datum, '$.verbum') = ?)"
        "   AND (? = '' OR mb.membrum = ?)))"
        " ORDER BY r.creatum DESC, r.res_id DESC LIMIT ?");
    si (e == NIHIL)
    {
        _textum_respondere(t, pn, effusio, id,
            _ch("legere: praeparatio scrinii fracta"), VERUM);
        redde;
    }
    scrinium_ligare_textum(e, I, genus_f);
    scrinium_ligare_textum(e, II, genus_f);
    scrinium_ligare_textum(e, III, status_f);
    scrinium_ligare_textum(e, IV, status_f);
    scrinium_ligare_textum(e, V, res_f);
    scrinium_ligare_textum(e, VI, res_f);
    scrinium_ligare_textum(e, VII, nexus_verbum);
    scrinium_ligare_textum(e, VIII, nexus_ad);
    scrinium_ligare_textum(e, IX, nexus_verbum);
    scrinium_ligare_textum(e, X, nexus_verbum);
    scrinium_ligare_textum(e, XI, nexus_ad);
    scrinium_ligare_textum(e, XII, nexus_ad);
    scrinium_ligare_numerum(e, XIII, quantum);

    dum (scrinium_gradi(e) == SCRINIUM_ORDO)
    {
        JsonValor* res        = json_objectum_creare(pn);
           chorda  rid        = scrinium_columna_textus(e, 0, pn);
           chorda  datum      = scrinium_columna_textus(e, IV, pn);
           chorda  actor      = scrinium_columna_textus(e, VII, pn);
           chorda  respondet  = scrinium_columna_textus(e, VIII, pn);

        json_objectum_ponere(res, "res_id",
            json_chorda_creare(pn, rid));
        json_objectum_ponere(res, "genus",
            json_chorda_creare(pn,
                scrinium_columna_textus(e, I, pn)));
        json_objectum_ponere(res, "titulus",
            json_chorda_creare(pn,
                scrinium_columna_textus(e, II, pn)));
        json_objectum_ponere(res, "status",
            json_chorda_creare(pn,
                scrinium_columna_textus(e, III, pn)));
        json_objectum_ponere(res, "creatum",
            json_chorda_creare(pn,
                scrinium_columna_textus(e, V, pn)));
        json_objectum_ponere(res, "mutatum",
            json_chorda_creare(pn,
                scrinium_columna_textus(e, VI, pn)));
        json_objectum_ponere(res, "actor",
            json_chorda_creare(pn, actor));
        si (respondet.mensura > ZEPHYRUM)
        {
            json_objectum_ponere(res, "respondet_ad",
                json_chorda_creare(pn, respondet));
        }
        si (datum.mensura > ZEPHYRUM)
        {
            JsonResultus r = json_legere(datum, pn);

            si (r.successus)
            {
                json_objectum_ponere(res, "datum",
                    _datum_sine_campis(r.radix, sine_campis, pn));
            }
        }
        /* nexus (genera G0): tabulatum relationum embeddatum per
         * ordinem - verbum ex dato rei nexus (LIKE respondet-ad
         * NON extenditur: quaesitum indicatum, tituli
         * destinationis resoluti, multa verba multae destinationes;
         * respondet_ad supra pro filis fori manet) */
        {
            ScriniumEnuntiatum* en = scrinium_praeparare(
                gesta_scrinium(t->mundus),
                "SELECT n.datum, mb.membrum, tgt.titulus,"
                " tgt.status"
                " FROM membra ma"
                " JOIN res n ON n.res_id = ma.res_id"
                "  AND n.genus = 'nexus' AND n.status = 'vigens'"
                " JOIN membra mb ON mb.res_id = ma.res_id"
                "  AND mb.pars = 'b'"
                " LEFT JOIN res tgt ON tgt.res_id = mb.membrum"
                " WHERE ma.pars = 'a' AND ma.membrum = ?");

            si (en != NIHIL)
            {
                JsonValor* nexus_tab = NIHIL;

                scrinium_ligare_textum(en, I, rid);
                dum (scrinium_gradi(en) == SCRINIUM_ORDO)
                {
                    chorda n_datum = scrinium_columna_textus(en,
                        0, pn);
                    chorda ad_id = scrinium_columna_textus(en, I,
                        pn);
                    chorda ad_titulus = scrinium_columna_textus(en,
                        II, pn);
                    chorda ad_status = scrinium_columna_textus(en,
                        III, pn);
                    JsonResultus  rn = json_legere(n_datum, pn);
                       JsonValor* v_verbum;
                       JsonValor* unus;

                    si (   !rn.successus
                        || !json_est_objectum(rn.radix))
                    {
                        perge;
                    }
                    v_verbum = json_objectum_capere(rn.radix,
                        "verbum");
                    si (   v_verbum == NIHIL
                        || !json_est_chorda(v_verbum))
                    {
                        perge;
                    }
                    si (nexus_tab == NIHIL)
                    {
                        nexus_tab = json_tabulatum_creare(pn);
                    }
                    unus = json_objectum_creare(pn);
                    json_objectum_ponere(unus, "verbum", v_verbum);
                    json_objectum_ponere(unus, "ad",
                        json_chorda_creare(pn, ad_id));
                    si (ad_titulus.mensura > ZEPHYRUM)
                    {
                        json_objectum_ponere(unus, "ad_titulus",
                            json_chorda_creare(pn, ad_titulus));
                    }
                    si (ad_status.mensura > ZEPHYRUM)
                    {
                        json_objectum_ponere(unus, "ad_status",
                            json_chorda_creare(pn, ad_status));
                    }
                    json_tabulatum_addere(nexus_tab, unus);
                }
                scrinium_finire(en);
                si (nexus_tab != NIHIL)
                {
                    json_objectum_ponere(res, "nexus", nexus_tab);
                }
            }
        }
        json_tabulatum_addere(tabulatum, res);
    }
    scrinium_finire(e);
    _textum_respondere(t, pn, effusio, id,
        json_scribere(tabulatum, pn), FALSUM);
}

/* agere (K3): actio exsequi aut processum incipere. Ligamina
 * valores = res_id AUT titulus exactus (resolutio tabularii ante
 * nucleum; ambiguitas candidatos nominat). RECEPTA SUNT CODEX:
 * definitiones per semen/canalem solum - hoc instrumentum
 * exsequitur, numquam definit (decisio 13). */
interior vacuum
_tab_agere (
    Tabularium* t,
       Piscina* pn,
     JsonValor* id,
     JsonValor* argumenta,
          FILE* effusio)
{
                chorda  actio      = _arg(argumenta, "actio");
                chorda  processus  = _arg(argumenta, "processus");
                chorda  lig        = _arg(argumenta, "ligamina");
                chorda  arg_j      = _arg(argumenta, "argumenta");
                chorda  actor      = _arg(argumenta, "actor");
    constans character* actor_l;
    constans character* lig_l = "{}";
    constans character* arg_l = "{}";

    si ((actio.mensura == ZEPHYRUM)
        == (processus.mensura == ZEPHYRUM))
    {
        _textum_respondere(t, pn, effusio, id,
            _ch("actio AUT processus requiritur (unum ex"
                " ambobus)"), VERUM);
        redde;
    }
    actor_l = actor.mensura > ZEPHYRUM
        ? _litterae(pn, actor) : "claude";
    si (lig.mensura > ZEPHYRUM)
    {
                JsonResultus  r = json_legere(lig, pn);
                   JsonValor* solutum;
        JsonObjectumIterator  iter;
                      chorda  k;
                   JsonValor* v;

        si (!r.successus || !json_est_objectum(r.radix))
        {
            _textum_respondere(t, pn, effusio, id,
                _ch("ligamina: obiectum JSON requiritur"), VERUM);
            redde;
        }
        solutum  = json_objectum_creare(pn);
        iter     = json_objectum_iterator(r.radix);
        dum (json_objectum_iterator_proxima(&iter, &k, &v))
        {
            si (v != NIHIL && json_est_chorda(v))
            {
                   b32 ambiguum = FALSUM;
                chorda rid = _res_solvere(t, json_ad_chorda(v),
                    pn, &ambiguum);

                si (ambiguum)
                {
                    _ambiguitatem_respondere(t, pn, id,
                        json_ad_chorda(v), effusio);
                    redde;
                }
                /* insolutum = crudum manet (porta nuclei honeste
                 * recusat) */
                json_objectum_ponere_chorda(solutum, k,
                    json_chorda_creare(pn,
                        rid.mensura > ZEPHYRUM
                            ? rid : json_ad_chorda(v)));
            }
            alioquin
            {
                json_objectum_ponere_chorda(solutum, k, v);
            }
        }
        lig_l = _litterae(pn, json_scribere(solutum, pn));
    }
    si (arg_j.mensura > ZEPHYRUM)
    {
        arg_l = _litterae(pn, arg_j);
    }

    si (actio.mensura > ZEPHYRUM)
    {
        GestaActioFructus fr;

        si (!gesta_agere(t->mundus, _litterae(pn, actio), lig_l,
                arg_l, actor_l, pn, &fr))
        {
            ChordaAedificator* aed = chorda_aedificator_creare(pn,
                CCLVI);

            chorda_aedificator_appendere_literis(aed,
                "agere fractum: ");
            chorda_aedificator_appendere_literis(aed,
                gesta_error(t->mundus));
            _textum_respondere(t, pn, effusio, id,
                chorda_aedificator_finire(aed), VERUM);
            redde;
        }
        si (!fr.facta)
        {
            ChordaAedificator* aed = chorda_aedificator_creare(pn,
                CCLVI);

            chorda_aedificator_appendere_literis(aed,
                "actio recusata: ");
            chorda_aedificator_appendere_literis(aed, fr.causa);
            _textum_respondere(t, pn, effusio, id,
                chorda_aedificator_finire(aed), FALSUM);
            redde;
        }
        _tabulam_scribere(t, pn);
        _entitates_reconciliare_omnes(t, pn);
        {
            ChordaAedificator* aed = chorda_aedificator_creare(pn,
                CCLVI);
            i32 i;

            chorda_aedificator_appendere_literis(aed,
                "actio facta: ");
            chorda_aedificator_appendere_chorda(aed, actio);
            per (i = ZEPHYRUM; i < fr.novae_numerus; i++)
            {
                chorda_aedificator_appendere_literis(aed,
                    "\n  res nova ");
                chorda_aedificator_appendere_chorda(aed,
                    fr.res_novae[i]);
                chorda_aedificator_appendere_literis(aed, "  ");
                chorda_aedificator_appendere_chorda(aed,
                    _titulus_membri(t, fr.res_novae[i], pn));
            }
            _textum_respondere(t, pn, effusio, id,
                chorda_aedificator_finire(aed), FALSUM);
        }
        redde;
    }
    {
        GestaProcessusFructus pf;

        si (!gesta_processum_incipere(t->mundus,
                _litterae(pn, processus), lig_l, arg_l, actor_l,
                pn, &pf))
        {
            ChordaAedificator* aed = chorda_aedificator_creare(pn,
                CCLVI);

            chorda_aedificator_appendere_literis(aed,
                "incipere fractum: ");
            chorda_aedificator_appendere_literis(aed,
                gesta_error(t->mundus));
            _textum_respondere(t, pn, effusio, id,
                chorda_aedificator_finire(aed), VERUM);
            redde;
        }
        si (!pf.facta)
        {
            ChordaAedificator* aed = chorda_aedificator_creare(pn,
                CCLVI);

            chorda_aedificator_appendere_literis(aed,
                "processus recusatus: ");
            chorda_aedificator_appendere_literis(aed, pf.causa);
            _textum_respondere(t, pn, effusio, id,
                chorda_aedificator_finire(aed), FALSUM);
            redde;
        }
        _tabulam_scribere(t, pn);
        _entitates_reconciliare_omnes(t, pn);
        {
            ChordaAedificator* aed = chorda_aedificator_creare(pn,
                CCLVI);
            chorda d = gesta_res_datum(t->mundus, pf.instantia,
                pn);

            chorda_aedificator_appendere_literis(aed,
                "processus ");
            chorda_aedificator_appendere_chorda(aed, processus);
            chorda_aedificator_appendere_literis(aed,
                " inceptus: instantia ");
            chorda_aedificator_appendere_literis(aed,
                pf.instantia);
            /* cursus graduum generatorum */
            si (d.mensura > ZEPHYRUM)
            {
                JsonResultus  r = json_legere(d, pn);
                   JsonValor* cursus = (r.successus
                       && json_est_objectum(r.radix))
                       ? json_objectum_capere(r.radix, "cursus")
                       : NIHIL;

                si (cursus != NIHIL && json_est_objectum(cursus))
                {
                    JsonObjectumIterator iter =
                        json_objectum_iterator(cursus);
                       chorda  k;
                    JsonValor* v;

                    dum (json_objectum_iterator_proxima(&iter, &k,
                        &v))
                    {
                        chorda_aedificator_appendere_literis(aed,
                            "\n  ");
                        chorda_aedificator_appendere_chorda(aed,
                            k);
                        chorda_aedificator_appendere_literis(aed,
                            ": ");
                        si (v != NIHIL && json_est_chorda(v))
                        {
                            chorda_aedificator_appendere_chorda(
                                aed, json_ad_chorda(v));
                        }
                    }
                }
            }
            _textum_respondere(t, pn, effusio, id,
                chorda_aedificator_finire(aed), FALSUM);
        }
    }
}

/* ramum solvere: titulus inter ACTIVOS (unicus per legem nuclei)
 * aut res_id directum generis ramus (archaeologia fusorum/
 * abiectorum per res_id). Chorda vacua = ignotus. */
interior chorda
_ramum_solvere (
    Tabularium* t,
        chorda  clavis,
       Piscina* pn)
{
    ScriniumEnuntiatum* e;
                chorda  fructus;

    fructus.mensura  = ZEPHYRUM;
    fructus.datum    = NIHIL;
    e = scrinium_praeparare(gesta_scrinium(t->mundus),
        "SELECT res_id FROM res WHERE genus = 'ramus'"
        " AND status = 'activus' AND titulus = ?1");
    si (e != NIHIL)
    {
        scrinium_ligare_textum(e, I, clavis);
        si (scrinium_gradi(e) == SCRINIUM_ORDO)
        {
            fructus = scrinium_columna_textus(e, 0, pn);
        }
        scrinium_finire(e);
    }
    si (fructus.mensura > ZEPHYRUM)
    {
        redde fructus;
    }
    e = scrinium_praeparare(gesta_scrinium(t->mundus),
        "SELECT res_id FROM res WHERE genus = 'ramus'"
        " AND res_id = ?1");
    si (e != NIHIL)
    {
        scrinium_ligare_textum(e, I, clavis);
        si (scrinium_gradi(e) == SCRINIUM_ORDO)
        {
            fructus = scrinium_columna_textus(e, 0, pn);
        }
        scrinium_finire(e);
    }
    redde fructus;
}

/* numerus eventuum rami */
interior s64
_rami_eventa (
    Tabularium* t,
        chorda  ramus_id,
       Piscina* pn)
{
    ScriniumEnuntiatum* e = scrinium_praeparare(
        gesta_scrinium(t->mundus),
        "SELECT COUNT(*) FROM tessellae WHERE branch_id = ?1");
    s64 n = ZEPHYRUM;

    (vacuum)pn;
    si (e == NIHIL)
    {
        redde ZEPHYRUM;
    }
    scrinium_ligare_textum(e, I, ramus_id);
    si (scrinium_gradi(e) == SCRINIUM_ORDO)
    {
        n = scrinium_columna_numerus(e, 0);
    }
    scrinium_finire(e);
    redde n;
}

/* ramus (K4 frustum C): vita linearum temporis parallelarum.
 * truncus = veritas, rami = hypothetica; ABICERE GRATIS
 * (flagship - charta E3). Resolutio per titulum inter activos;
 * scripturae/lectiones in ramo per parametrum 'ramus' in
 * addere/gerere/res (lex E2-B1 ibi). */
interior vacuum
_tab_ramus (
    Tabularium* t,
       Piscina* pn,
     JsonValor* id,
     JsonValor* argumenta,
          FILE* effusio)
{
                chorda  actus       = _arg(argumenta, "actus");
                chorda  titulus     = _arg(argumenta, "titulus");
                chorda  parens      = _arg(argumenta, "parens");
                chorda  res_clavis  = _arg(argumenta, "res");
                chorda  vis         = _arg(argumenta, "vis");
                chorda  actor       = _arg(argumenta, "actor");
    constans character* actor_l = actor.mensura > ZEPHYRUM
        ? _litterae(pn, actor) : "claude";

    si (actus.mensura == ZEPHYRUM)
    {
        _textum_respondere(t, pn, effusio, id,
            _ch("actus requiritur (creare|enumerare|comparare|"
                "fundere|abicere)"), VERUM);
        redde;
    }
    si (_chorda_est(actus, "creare"))
    {
        character rid[GESTA_RES_ID_MENSURA];
           chorda parens_id;

        parens_id.mensura  = ZEPHYRUM;
        parens_id.datum    = NIHIL;
        si (titulus.mensura == ZEPHYRUM)
        {
            _textum_respondere(t, pn, effusio, id,
                _ch("creare: titulus requiritur"), VERUM);
            redde;
        }
        si (parens.mensura > ZEPHYRUM)
        {
            parens_id = _ramum_solvere(t, parens, pn);
            si (parens_id.mensura == ZEPHYRUM)
            {
                _textum_respondere(t, pn, effusio, id,
                    _ch("parens ramus ignotus"), VERUM);
                redde;
            }
        }
        si (!gesta_ramum_creare(t->mundus, _litterae(pn, titulus),
                parens_id.mensura > ZEPHYRUM
                    ? _litterae(pn, parens_id) : "",
                actor_l, pn, rid))
        {
            ChordaAedificator* aed = chorda_aedificator_creare(pn,
                CCLVI);

            chorda_aedificator_appendere_literis(aed,
                "creare recusatum: ");
            chorda_aedificator_appendere_literis(aed,
                gesta_error(t->mundus));
            _textum_respondere(t, pn, effusio, id,
                chorda_aedificator_finire(aed), VERUM);
            redde;
        }
        _tabulam_scribere(t, pn);
        _entitates_reconciliare_omnes(t, pn);
        {
            ChordaAedificator* aed = chorda_aedificator_creare(pn,
                CCLVI);

            chorda_aedificator_appendere_literis(aed, "ramus ");
            chorda_aedificator_appendere_literis(aed, rid);
            chorda_aedificator_appendere_literis(aed,
                " creatus: ");
            chorda_aedificator_appendere_chorda(aed, titulus);
            chorda_aedificator_appendere_literis(aed,
                " (scripturae: parametrum 'ramus' in addere/"
                "gerere; abicere gratis)");
            _textum_respondere(t, pn, effusio, id,
                chorda_aedificator_finire(aed), FALSUM);
        }
        redde;
    }
    si (_chorda_est(actus, "enumerare"))
    {
                      Xar* rami = gesta_ramos_enumerare(t->mundus, pn);
        ChordaAedificator* aed = chorda_aedificator_creare(pn,
            2048);
        character numeri[LXIV];
              i32 i;

        si (rami == NIHIL || xar_numerus(rami) == ZEPHYRUM)
        {
            _textum_respondere(t, pn, effusio, id,
                _ch("rami nulli"), FALSUM);
            redde;
        }
        chorda_aedificator_appendere_literis(aed, "rami:");
        per (i = ZEPHYRUM; i < xar_numerus(rami); i++)
        {
            GestaRamusOrdo* o = (GestaRamusOrdo*)xar_obtinere(
                rami, i);

            si (o == NIHIL)
            {
                perge;
            }
            chorda_aedificator_appendere_literis(aed, "\n  ");
            chorda_aedificator_appendere_chorda(aed, o->titulus);
            chorda_aedificator_appendere_literis(aed, " [");
            chorda_aedificator_appendere_chorda(aed, o->status);
            chorda_aedificator_appendere_literis(aed, "]");
            sprintf(numeri, "  punctum %d  eventa %d",
                (int)o->punctum,
                (int)_rami_eventa(t, o->res_id, pn));
            chorda_aedificator_appendere_literis(aed, numeri);
        }
        _textum_respondere(t, pn, effusio, id,
            chorda_aedificator_finire(aed), FALSUM);
        redde;
    }
    si (_chorda_est(actus, "comparare"))
    {
                   chorda  ramus_id;
                   chorda  res_id;
                   chorda  st_trunci;
                   chorda  st_rami;
                   chorda  d_rami;
        ChordaAedificator* aed;

        si (   titulus.mensura    == ZEPHYRUM
            || res_clavis.mensura == ZEPHYRUM)
        {
            _textum_respondere(t, pn, effusio, id,
                _ch("comparare: titulus (rami) et res"
                    " requiruntur"), VERUM);
            redde;
        }
        ramus_id = _ramum_solvere(t, titulus, pn);
        si (ramus_id.mensura == ZEPHYRUM)
        {
            _textum_respondere(t, pn, effusio, id,
                _ch("ramus ignotus"), VERUM);
            redde;
        }
        /* res: res_id aut titulus TRUNCALIS (dimidium truncale
         * comparationis titulum sine periculo solvit) */
        res_id = _res_solvere(t, res_clavis, pn, NIHIL);
        si (res_id.mensura == ZEPHYRUM)
        {
            res_id = res_clavis;
        }
        st_trunci = gesta_res_status(t->mundus,
            _litterae(pn, res_id), pn);
        st_rami = gesta_res_in_ramo_status(t->mundus,
            _litterae(pn, res_id), _litterae(pn, ramus_id), pn);
        d_rami = gesta_res_in_ramo_datum(t->mundus,
            _litterae(pn, res_id), _litterae(pn, ramus_id), pn);
        aed = chorda_aedificator_creare(pn, 2048);
        chorda_aedificator_appendere_literis(aed, "truncus: ");
        si (gesta_res_datum(t->mundus, _litterae(pn, res_id),
                pn).mensura == ZEPHYRUM)
        {
            chorda_aedificator_appendere_literis(aed, "(absens)");
        }
        alioquin
        {
            chorda_aedificator_appendere_literis(aed, "[");
            chorda_aedificator_appendere_chorda(aed, st_trunci);
            chorda_aedificator_appendere_literis(aed, "] ");
            chorda_aedificator_appendere_chorda(aed,
                gesta_res_datum(t->mundus, _litterae(pn, res_id),
                    pn));
        }
        chorda_aedificator_appendere_literis(aed, "\nramus ");
        chorda_aedificator_appendere_chorda(aed, titulus);
        chorda_aedificator_appendere_literis(aed, ": ");
        si (d_rami.mensura == ZEPHYRUM)
        {
            chorda_aedificator_appendere_literis(aed, "(absens)");
        }
        alioquin
        {
            chorda_aedificator_appendere_literis(aed, "[");
            chorda_aedificator_appendere_chorda(aed, st_rami);
            chorda_aedificator_appendere_literis(aed, "] ");
            chorda_aedificator_appendere_chorda(aed, d_rami);
        }
        _textum_respondere(t, pn, effusio, id,
            chorda_aedificator_finire(aed), FALSUM);
        redde;
    }
    si (_chorda_est(actus, "fundere"))
    {
                   chorda ramus_id;
        GestaFusioFructus ff;
                      b32 vi = _chorda_est(vis, "verum")
                          || _chorda_est(vis, "true")
                          || _chorda_est(vis, "ita");

        si (titulus.mensura == ZEPHYRUM)
        {
            _textum_respondere(t, pn, effusio, id,
                _ch("fundere: titulus requiritur"), VERUM);
            redde;
        }
        ramus_id = _ramum_solvere(t, titulus, pn);
        si (ramus_id.mensura == ZEPHYRUM)
        {
            _textum_respondere(t, pn, effusio, id,
                _ch("ramus ignotus"), VERUM);
            redde;
        }
        si (!gesta_ramum_fundere(t->mundus,
                _litterae(pn, ramus_id), vi, actor_l, pn, &ff))
        {
            ChordaAedificator* aed = chorda_aedificator_creare(pn,
                CCLVI);

            chorda_aedificator_appendere_literis(aed,
                "fusio fracta: ");
            chorda_aedificator_appendere_literis(aed,
                gesta_error(t->mundus));
            _textum_respondere(t, pn, effusio, id,
                chorda_aedificator_finire(aed), VERUM);
            redde;
        }
        si (!ff.fusa)
        {
            ChordaAedificator* aed = chorda_aedificator_creare(pn,
                2048);
            character numeri[LXIV];

            chorda_aedificator_appendere_literis(aed,
                "fusio recusata: ");
            chorda_aedificator_appendere_literis(aed, ff.causa);
            si (ff.confligentia_numerus > ZEPHYRUM)
            {
                Xar* conf = gesta_confligentia(t->mundus,
                    _litterae(pn, ramus_id), pn);
                i32 i;

                sprintf(numeri, "\nconfligentiae %d:",
                    (int)ff.confligentia_numerus);
                chorda_aedificator_appendere_literis(aed, numeri);
                per (i = ZEPHYRUM;
                     conf != NIHIL && i < xar_numerus(conf); i++)
                {
                    GestaConfligentia* c = (GestaConfligentia*)
                        xar_obtinere(conf, i);

                    si (c == NIHIL)
                    {
                        perge;
                    }
                    chorda_aedificator_appendere_literis(aed,
                        "\n  ");
                    chorda_aedificator_appendere_chorda(aed,
                        c->res_id);
                    chorda_aedificator_appendere_literis(aed,
                        "\n    truncus: ");
                    chorda_aedificator_appendere_chorda(aed,
                        c->status_trunci);
                    chorda_aedificator_appendere_literis(aed,
                        "\n    ramus:   ");
                    chorda_aedificator_appendere_chorda(aed,
                        c->status_rami);
                }
                chorda_aedificator_appendere_literis(aed,
                    "\n(vis: \"verum\" cogit)");
            }
            _textum_respondere(t, pn, effusio, id,
                chorda_aedificator_finire(aed), FALSUM);
            redde;
        }
        _tabulam_scribere(t, pn);
        _entitates_reconciliare_omnes(t, pn);
        {
            ChordaAedificator* aed = chorda_aedificator_creare(pn,
                CCLVI);
            character numeri[LXIV];

            chorda_aedificator_appendere_literis(aed,
                "fusio perfecta: ");
            sprintf(numeri, "%d eventa in truncum copiata",
                (int)ff.copiata);
            chorda_aedificator_appendere_literis(aed, numeri);
            chorda_aedificator_appendere_literis(aed,
                " (origo merge:");
            chorda_aedificator_appendere_chorda(aed, titulus);
            chorda_aedificator_appendere_literis(aed,
                ", attributio servata)");
            _textum_respondere(t, pn, effusio, id,
                chorda_aedificator_finire(aed), FALSUM);
        }
        redde;
    }
    si (_chorda_est(actus, "abicere"))
    {
        chorda ramus_id;

        si (titulus.mensura == ZEPHYRUM)
        {
            _textum_respondere(t, pn, effusio, id,
                _ch("abicere: titulus requiritur"), VERUM);
            redde;
        }
        ramus_id = _ramum_solvere(t, titulus, pn);
        si (ramus_id.mensura == ZEPHYRUM)
        {
            _textum_respondere(t, pn, effusio, id,
                _ch("ramus ignotus"), VERUM);
            redde;
        }
        si (!gesta_ramum_abicere(t->mundus,
                _litterae(pn, ramus_id), actor_l))
        {
            ChordaAedificator* aed = chorda_aedificator_creare(pn,
                CCLVI);

            chorda_aedificator_appendere_literis(aed,
                "abicere recusatum: ");
            chorda_aedificator_appendere_literis(aed,
                gesta_error(t->mundus));
            _textum_respondere(t, pn, effusio, id,
                chorda_aedificator_finire(aed), VERUM);
            redde;
        }
        _tabulam_scribere(t, pn);
        _entitates_reconciliare_omnes(t, pn);
        {
            ChordaAedificator* aed = chorda_aedificator_creare(pn,
                CCLVI);

            chorda_aedificator_appendere_literis(aed, "ramus ");
            chorda_aedificator_appendere_chorda(aed, titulus);
            chorda_aedificator_appendere_literis(aed,
                " abiectus (acta manent, lectio libera -"
                " fingere audacter, abicere gratis)");
            _textum_respondere(t, pn, effusio, id,
                chorda_aedificator_finire(aed), FALSUM);
        }
        redde;
    }
    _textum_respondere(t, pn, effusio, id,
        _ch("actus ignotus (creare|enumerare|comparare|fundere|"
            "abicere)"), VERUM);
}


/* ==================================================
 * protocollum (sceletum legati)
 * ================================================== */

/* fabrum instrumenti: argumenta usque ad VI, necessaria signata */
nomen structura {
    constans character* titulus;
    constans character* descriptio;
                   b32  necessarium;
} TabArgumentum;

/* numerus argumentorum EX TABULA derivatus, numquam manu scriptus:
 * olim 'ARG_ADDERE, XII' cum XIII argumentis et 'ARG_GERERE, XIII'
 * cum XIV - argumentum ultimum ('datum', 'ramus') e schemate
 * publicato tacite cadebat (servus id legebat, agens numquam
 * videbat; inventum 2026-09-23, 01M37AY25M) */
#define ARGUMENTORUM_NUMERUS(tabula) \
    ((i32)(magnitudo(tabula) / magnitudo((tabula)[ZEPHYRUM])))

interior JsonValor*
_instrumentum (
                   Piscina* pn,
        constans character* titulus,
        constans character* descriptio,
    constans TabArgumentum* argumenta,
                       i32  numerus)
{
    JsonValor* instrumentum  = json_objectum_creare(pn);
    JsonValor* schema        = json_objectum_creare(pn);
    JsonValor* proprietates  = json_objectum_creare(pn);
    JsonValor* necessaria    = json_tabulatum_creare(pn);
          i32  i;

    per (i = ZEPHYRUM; i < numerus; i++)
    {
        JsonValor* arg = json_objectum_creare(pn);

        json_objectum_ponere(arg, "type",
            json_chorda_creare_literis(pn, "string"));
        json_objectum_ponere(arg, "description",
            json_chorda_creare_literis(pn,
                argumenta[i].descriptio));
        json_objectum_ponere(proprietates, argumenta[i].titulus,
            arg);
        si (argumenta[i].necessarium)
        {
            json_tabulatum_addere(necessaria,
                json_chorda_creare_literis(pn,
                    argumenta[i].titulus));
        }
    }
    json_objectum_ponere(schema, "type",
        json_chorda_creare_literis(pn, "object"));
    json_objectum_ponere(schema, "properties", proprietates);
    json_objectum_ponere(schema, "required", necessaria);
    json_objectum_ponere(instrumentum, "name",
        json_chorda_creare_literis(pn, titulus));
    json_objectum_ponere(instrumentum, "description",
        json_chorda_creare_literis(pn, descriptio));
    json_objectum_ponere(instrumentum, "inputSchema", schema);
    redde instrumentum;
}


/* ==================================================
 * INVENTARIUM (inventarium v1 T3): porta scripturae tabulae
 * ordinum x lentium. PRAEIUDICIUM eodem validatore ac machina
 * (gesta_inventarium_validare) - recusatio ANTE scripturam, causae
 * omnes; machina ipsa iudicat non obstat (nota custodiae). Vide
 * project-specs/inventarium-spec.md §5.
 * ================================================== */

/* ordines ex argumento: acies JSON ('[...]') aut index commatibus
 * separatus (spatia marginum tonsa); NIHIL si fractum */
interior JsonValor*
_inventarii_ordines_legere (
     chorda  textus,
    Piscina* pn)
{
    JsonValor* acies;
          i32  i = ZEPHYRUM;

    si (textus.mensura > ZEPHYRUM && textus.datum[0] == (i8)'[')
    {
        JsonResultus r = json_legere(textus, pn);

        redde (r.successus && json_est_tabulatum(r.radix))
            ? r.radix : NIHIL;
    }
    acies = json_tabulatum_creare(pn);
    dum (i < textus.mensura)
    {
           i32 initium = i;
        chorda pars;

        dum (i < textus.mensura && textus.datum[i] != (i8)',')
        {
            i++;
        }
        pars.datum    = textus.datum + initium;
        pars.mensura  = i - initium;
        dum (pars.mensura > ZEPHYRUM && pars.datum[0] == (i8)' ')
        {
            pars.datum++;
            pars.mensura--;
        }
        dum (   pars.mensura > ZEPHYRUM
             && pars.datum[pars.mensura - I] == (i8)' ')
        {
            pars.mensura--;
        }
        si (pars.mensura > ZEPHYRUM)
        {
            json_tabulatum_addere(acies, json_chorda_creare(pn, pars));
        }
        i++;
    }
    redde acies;
}

/* clavis in statu tabulae iam adest? */
interior b32
_inventarii_ordo_adest (
     JsonValor* status,
        chorda  clavis)
{
    JsonValor* ordines = json_objectum_capere(status, "ordines");
          i32  k;

    si (ordines == NIHIL || !json_est_tabulatum(ordines))
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < json_tabulatum_numerus(ordines); k++)
    {
        JsonValor* c = json_objectum_capere(
            json_tabulatum_obtinere(ordines, k), "clavis");

        si (   c != NIHIL && json_est_chorda(c)
            && chorda_aequalis(json_ad_chorda(c), clavis))
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* latitudo in CHARACTERIBUS (octeti continuationis UTF-8 non
 * numerantur) - '·' duo octeti sed columna una */
interior i32
_inventarii_latitudo (
    chorda c)
{
    i32 n = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < c.mensura; k++)
    {
        si (((i32)c.datum[k] & 0xC0U) != 0x80U)
        {
            n++;
        }
    }
    redde n;
}

/* chorda ad maximum characterum decurtata ('~' in fine), numquam in
 * medio characteris UTF-8 secta */
interior chorda
_inventarii_decurtare (
     chorda  c,
        i32  maximum,
    Piscina* pn)
{
    ChordaAedificator* aed;
                  i32  n = ZEPHYRUM;
                  i32  k;

    si (_inventarii_latitudo(c) <= maximum)
    {
        redde c;
    }
    aed = chorda_aedificator_creare(pn, (memoriae_index)c.mensura + II);
    per (k = ZEPHYRUM; k < c.mensura; k++)
    {
        si (((i32)c.datum[k] & 0xC0U) != 0x80U)
        {
            si (n == maximum - I)
            {
                frange;
            }
            n++;
        }
        chorda_aedificator_appendere_character(aed,
            (character)c.datum[k]);
    }
    chorda_aedificator_appendere_character(aed, '~');
    redde chorda_aedificator_finire(aed);
}

/* cella reddita: ita '+', non '-', ignota '·', non applicabilis
 * 'n.a.', textus decurtatus */
interior chorda
_inventarii_cella_reddita (
    JsonValor* cella,
      Piscina* pn)
{
    chorda g;
    chorda v;

    si (cella == NIHIL || !json_est_objectum(cella))
    {
        redde _ch("\xc2\xb7");
    }
    g = json_ad_chorda(json_objectum_capere(cella, "genus"));
    v = json_ad_chorda(json_objectum_capere(cella, "valor"));
    si (_chorda_est(g, "non-applicabile"))
    {
        redde _ch("n.a.");
    }
    si (_chorda_est(g, "ita-non"))
    {
        redde _chorda_est(v, "ita") ? _ch("+")
            : _chorda_est(v, "non") ? _ch("-") : _ch("\xc2\xb7");
    }
    si (v.mensura == ZEPHYRUM)
    {
        redde _ch("\xc2\xb7");
    }
    redde _inventarii_decurtare(v, XXXII, pn);
}

/* cellam ignotam esse (absens, 'ignotum', textus vacuus); non
 * applicabilis IMPLETA est quamvis valore vacuo (decretum ...SD7JR) */
interior b32
_inventarii_cella_ignota (
    JsonValor* cella)
{
    chorda v;

    si (cella == NIHIL || !json_est_objectum(cella))
    {
        redde VERUM;
    }
    si (_chorda_est(json_ad_chorda(json_objectum_capere(cella,
        "genus")),
        "non-applicabile"))
    {
        redde FALSUM;
    }
    v = json_ad_chorda(json_objectum_capere(cella, "valor"));
    redde v.mensura == ZEPHYRUM || _chorda_est(v, "ignotum");
}

/* columnam implere: textus + spatia ad latitudinem */
interior vacuum
_inventarii_columna (
    ChordaAedificator* aed,
               chorda  textus,
                  i32  latitudo)
{
    i32 k;

    chorda_aedificator_appendere_chorda(aed, textus);
    per (k = _inventarii_latitudo(textus); k < latitudo; k++)
    {
        chorda_aedificator_appendere_character(aed, ' ');
    }
}

/* spatia terminalia lineae tollere (ante '\n') */
interior vacuum
_inventarii_lineam_finire (
    ChordaAedificator* aed,
              Piscina* pn,
    ChordaAedificator* linea)
{
    chorda l = chorda_aedificator_finire(linea);

    (vacuum)pn;
    dum (l.mensura > ZEPHYRUM && l.datum[l.mensura - I] == (i8)' ')
    {
        l.mensura--;
    }
    chorda_aedificator_appendere_chorda(aed, l);
    chorda_aedificator_appendere_character(aed, '\n');
}

/* TABULA (inventarium v1 T4): ordines x lentes + pes (frons per
 * lentem: ignotae N/M, cella antiquissima et novissima). Corpus
 * determinatum (sine horologio); dies pedis ex creato cellarum. */
interior chorda
_inventarii_tabulam_reddere (
     JsonValor* status,
        chorda  titulus,
       Piscina* pn)
{
    ChordaAedificator* aed = chorda_aedificator_creare(pn, M * IV);
            JsonValor* ordines = json_objectum_capere(status,
                "ordines");
            JsonValor* lentes = json_objectum_capere(status, "lentes");
            JsonValor* cellae = json_objectum_capere(status, "cellae");
                  i32  numerus_ordinum    = (ordines != NIHIL
                      && json_est_tabulatum(ordines))
                      ? json_tabulatum_numerus(ordines) : ZEPHYRUM;
                  i32 numerus_lentium   = (lentes != NIHIL
                      && json_est_tabulatum(lentes))
                      ? json_tabulatum_numerus(lentes) : ZEPHYRUM;
                  i32* latitudines;
                  i32  i;
                  i32  j;
            character  caput[CXXVIII];
    ChordaAedificator* linea;

    chorda_aedificator_appendere_literis(aed, "INVENTARIUM '");
    chorda_aedificator_appendere_chorda(aed, titulus);
    sprintf(caput, "' - ordines %d \xc2\xb7 lentes %d\n",
        (int)numerus_ordinum,
        (int)numerus_lentium);
    chorda_aedificator_appendere_literis(aed, caput);
    si (numerus_ordinum == ZEPHYRUM)
    {
        chorda_aedificator_appendere_literis(aed,
            "(nulli ordines - actus ordines eos addit)\n");
        redde chorda_aedificator_finire(aed);
    }
    latitudines = (i32*)piscina_allocare(pn,
        (memoriae_index)(numerus_lentium + I) * magnitudo(i32));
    /* latitudines: caput vs cellae */
    latitudines[0] = IV;   /* "ordo" */
    per (i = ZEPHYRUM; i < numerus_ordinum; i++)
    {
        chorda k = _inventarii_decurtare(json_ad_chorda(
            json_objectum_capere(json_tabulatum_obtinere(ordines, i),
                "clavis")), XLVIII, pn);

        si (_inventarii_latitudo(k) > latitudines[0])
        {
            latitudines[0] = _inventarii_latitudo(k);
        }
    }
    per (j = ZEPHYRUM; j < numerus_lentium; j++)
    {
        chorda appellatio = json_ad_chorda(json_objectum_capere(
            json_tabulatum_obtinere(lentes, j), "nomen"));

        latitudines[j + I] = _inventarii_latitudo(appellatio);
        per (i = ZEPHYRUM; i < numerus_ordinum; i++)
        {
            chorda clavis = json_ad_chorda(json_objectum_capere(
                json_tabulatum_obtinere(ordines, i), "clavis"));
            JsonValor* linea_cellarum = cellae != NIHIL
                ? json_objectum_capere_chorda(cellae, clavis) : NIHIL;
            chorda r = _inventarii_cella_reddita(linea_cellarum != NIHIL
                ? json_objectum_capere_chorda(linea_cellarum,
                appellatio) : NIHIL,
                pn);

            si (_inventarii_latitudo(r) > latitudines[j + I])
            {
                latitudines[j + I] = _inventarii_latitudo(r);
            }
        }
    }
    /* caput et lineola */
    linea = chorda_aedificator_creare(pn, CCLVI);
    _inventarii_columna(linea, _ch("ordo"), latitudines[0]);
    per (j = ZEPHYRUM; j < numerus_lentium; j++)
    {
        chorda_aedificator_appendere_literis(linea, "  ");
        _inventarii_columna(linea, json_ad_chorda(json_objectum_capere(
            json_tabulatum_obtinere(lentes, j), "nomen")),
            latitudines[j + I]);
    }
    _inventarii_lineam_finire(aed, pn, linea);
    linea = chorda_aedificator_creare(pn, CCLVI);
    per (j = ZEPHYRUM; j <= numerus_lentium; j++)
    {
        i32 k;

        si (j > ZEPHYRUM)
        {
            chorda_aedificator_appendere_literis(linea, "  ");
        }
        per (k = ZEPHYRUM; k < latitudines[j]; k++)
        {
            chorda_aedificator_appendere_character(linea, '-');
        }
    }
    _inventarii_lineam_finire(aed, pn, linea);
    /* ordines */
    per (i = ZEPHYRUM; i < numerus_ordinum; i++)
    {
        chorda clavis = json_ad_chorda(json_objectum_capere(
            json_tabulatum_obtinere(ordines, i), "clavis"));
        JsonValor* linea_cellarum = cellae != NIHIL
            ? json_objectum_capere_chorda(cellae, clavis) : NIHIL;

        linea = chorda_aedificator_creare(pn, CCLVI);
        _inventarii_columna(linea,
            _inventarii_decurtare(clavis, XLVIII, pn), latitudines[0]);
        per (j = ZEPHYRUM; j < numerus_lentium; j++)
        {
            chorda appellatio = json_ad_chorda(json_objectum_capere(
                json_tabulatum_obtinere(lentes, j), "nomen"));

            chorda_aedificator_appendere_literis(linea, "  ");
            _inventarii_columna(linea, _inventarii_cella_reddita(
                linea_cellarum != NIHIL
                    ? json_objectum_capere_chorda(linea_cellarum,
                    appellatio)
                    : NIHIL, pn), latitudines[j + I]);
        }
        _inventarii_lineam_finire(aed, pn, linea);
    }
    /* pes: frons per lentem */
    per (j = ZEPHYRUM; j < numerus_lentium; j++)
    {
        JsonValor* lens;
           chorda  appellatio;
           chorda  antiquissima;
           chorda  novissima;
              i32  ignotae           = ZEPHYRUM;
              i32  non_applicabiles  = ZEPHYRUM;
        character  numeri[LXIV];

        lens = json_tabulatum_obtinere(lentes, j);
        appellatio = json_ad_chorda(json_objectum_capere(lens,
            "nomen"));
        antiquissima.mensura  = ZEPHYRUM;
        antiquissima.datum    = NIHIL;
        novissima.mensura     = ZEPHYRUM;
        novissima.datum       = NIHIL;
        per (i = ZEPHYRUM; i < numerus_ordinum; i++)
        {
            chorda clavis = json_ad_chorda(json_objectum_capere(
                json_tabulatum_obtinere(ordines, i), "clavis"));
            JsonValor* linea_cellarum = cellae != NIHIL
                ? json_objectum_capere_chorda(cellae, clavis) : NIHIL;
            JsonValor* cella = linea_cellarum != NIHIL
                ? json_objectum_capere_chorda(linea_cellarum,
                appellatio) : NIHIL;
            chorda creatum;

            si (_inventarii_cella_ignota(cella))
            {
                ignotae++;
            }
            si (cella == NIHIL || !json_est_objectum(cella))
            {
                perge;
            }
            si (_chorda_est(json_ad_chorda(json_objectum_capere(cella,
                "genus")), "non-applicabile"))
            {
                non_applicabiles++;
            }
            creatum = json_ad_chorda(json_objectum_capere(cella,
                "creatum"));
            si (creatum.mensura == ZEPHYRUM)
            {
                perge;
            }
            si (   antiquissima.mensura == ZEPHYRUM
                || chorda_comparare(creatum, antiquissima) < ZEPHYRUM)
            {
                antiquissima = creatum;
            }
            si (   novissima.mensura == ZEPHYRUM
                || chorda_comparare(creatum, novissima) > ZEPHYRUM)
            {
                novissima = creatum;
            }
        }
        chorda_aedificator_appendere_literis(aed, "lens '");
        chorda_aedificator_appendere_chorda(aed, appellatio);
        chorda_aedificator_appendere_literis(aed, "' (");
        chorda_aedificator_appendere_chorda(aed, json_ad_chorda(
            json_objectum_capere(lens, "genus_valoris")));
        sprintf(numeri, "): ignotae %d/%d", (int)ignotae,
            (int)numerus_ordinum);
        chorda_aedificator_appendere_literis(aed, numeri);
        si (non_applicabiles > ZEPHYRUM)
        {
            sprintf(numeri, " \xc2\xb7 n.a. %d", (int)non_applicabiles);
            chorda_aedificator_appendere_literis(aed, numeri);
        }
        si (antiquissima.mensura >= X)
        {
            antiquissima.mensura = X;
            novissima.mensura = novissima.mensura >= X
                ? X : novissima.mensura;
            chorda_aedificator_appendere_literis(aed,
                " \xc2\xb7 antiquissima ");
            chorda_aedificator_appendere_chorda(aed, antiquissima);
            chorda_aedificator_appendere_literis(aed,
                " \xc2\xb7 recentissima ");
            chorda_aedificator_appendere_chorda(aed, novissima);
        }
        chorda_aedificator_appendere_character(aed, '\n');
    }
    redde chorda_aedificator_finire(aed);
}

/* textum in formam machinae effugere: '\\' -> "\\\\", tabulatio ->
 * "\\t", linea nova -> "\\n" (lector TSV lineas et columnas sine
 * ambiguitate findit) */
interior vacuum
_inventarii_effugere (
    ChordaAedificator* aed,
               chorda  textus)
{
    i32 k;

    per (k = ZEPHYRUM; k < textus.mensura; k++)
    {
        character c = (character)textus.datum[k];

        si (c == '\\')
        {
            chorda_aedificator_appendere_literis(aed, "\\\\");
        }
        alioquin si (c == '\t')
        {
            chorda_aedificator_appendere_literis(aed, "\\t");
        }
        alioquin si (c == '\n')
        {
            chorda_aedificator_appendere_literis(aed, "\\n");
        }
        alioquin
        {
            chorda_aedificator_appendere_character(aed, c);
        }
    }
}

/* FORMA MACHINA tabulae (portae debitae T1): linea una per cellam
 * PRAESENTEM - ordo \t lens \t genus \t valor - ordines ordine
 * tabulae, intra ordinem lentes ordine tabulae; sine capite, sine
 * pede. Lector: silva.inventarium per './gesta/frigida.sh
 * -inventarium' */
interior chorda
_inventarii_machinam_reddere (
    JsonValor* status,
      Piscina* pn)
{
           JsonValor* ordines = json_objectum_capere(status,
               "ordines");
            JsonValor* lentes = json_objectum_capere(status, "lentes");
            JsonValor* cellae = json_objectum_capere(status, "cellae");
    ChordaAedificator* aed = chorda_aedificator_creare(pn,
        IV * MXXIV);
                  i32 i;
                  i32 j;

    si (   ordines == NIHIL || !json_est_tabulatum(ordines)
        || lentes  == NIHIL || !json_est_tabulatum(lentes)
        || cellae  == NIHIL || !json_est_objectum(cellae))
    {
        redde chorda_aedificator_finire(aed);
    }
    per (i = ZEPHYRUM; i < json_tabulatum_numerus(ordines); i++)
    {
           chorda clavis = json_ad_chorda(json_objectum_capere(
               json_tabulatum_obtinere(ordines, i), "clavis"));
        JsonValor* linea  = json_objectum_capere_chorda(cellae, clavis);

        si (linea == NIHIL || !json_est_objectum(linea))
        {
            perge;
        }
        per (j = ZEPHYRUM; j < json_tabulatum_numerus(lentes); j++)
        {
               chorda lens   = json_ad_chorda(json_objectum_capere(
                   json_tabulatum_obtinere(lentes, j), "nomen"));
            JsonValor* cella  = json_objectum_capere_chorda(linea,
                lens);

            si (cella == NIHIL || !json_est_objectum(cella))
            {
                perge;
            }
            _inventarii_effugere(aed, clavis);
            chorda_aedificator_appendere_character(aed, '\t');
            _inventarii_effugere(aed, lens);
            chorda_aedificator_appendere_character(aed, '\t');
            _inventarii_effugere(aed, json_ad_chorda(
                json_objectum_capere(cella, "genus")));
            chorda_aedificator_appendere_character(aed, '\t');
            _inventarii_effugere(aed, json_ad_chorda(
                json_objectum_capere(cella, "valor")));
            chorda_aedificator_appendere_character(aed, '\n');
        }
    }
    redde chorda_aedificator_finire(aed);
}

interior vacuum
_tab_inventarium (
    Tabularium* t,
       Piscina* pn,
     JsonValor* id,
     JsonValor* argumenta,
          FILE* effusio)
{
                 chorda  res    = _arg(argumenta, "res");
                 chorda  actus  = _arg(argumenta, "actus");
                 chorda  actor  = _arg(argumenta, "actor");
                 chorda  origo  = _arg(argumenta, "origo");
                 chorda  res_id;
                 chorda  titulus;
                    b32  ambiguum        = FALSUM;
              JsonValor* status          = NIHIL;
              JsonValor* datum           = json_objectum_creare(pn);
     constans character* genus_eventus   = NIHIL;
                    i32  iam_praesentes  = ZEPHYRUM;
      ChordaAedificator* praesentes = chorda_aedificator_creare(pn,
          CCLVI);
      ChordaAedificator* aed;
     constans character* causae;
           GestaEventum  e;
              character  scriptum_id[GESTA_RES_ID_MENSURA];

    /* res: solvenda et inventarium esse debet */
    res_id = _res_solvere(t, res, pn, &ambiguum);
    si (ambiguum || res_id.mensura == ZEPHYRUM)
    {
        aed = chorda_aedificator_creare(pn, DXII);
        chorda_aedificator_appendere_literis(aed,
            "inventarium RECUSATUM - nihil scriptum: ");
        si (ambiguum)
        {
            _candidatos_appendere(t, aed, res, pn);
        }
        alioquin
        {
            chorda_aedificator_appendere_literis(aed, "res '");
            chorda_aedificator_appendere_chorda(aed, res);
            chorda_aedificator_appendere_literis(aed,
                "' ignota (id, fragmentum inambiguum, aut titulus"
                " exactus)");
        }
        _textum_respondere(t, pn, effusio, id,
            chorda_aedificator_finire(aed), VERUM);
        redde;
    }
    si (!_chorda_est(_cap_genus_rei(t, res_id, pn), GENUS_INVENTARII))
    {
        _textum_respondere(t, pn, effusio, id,
            _ch("inventarium RECUSATUM - nihil scriptum: res non est"
                " inventarium (genus 'inventarium' creatur per"
                " addere)"),
            VERUM);
        redde;
    }
    titulus = _titulus_membri(t, res_id, pn);
    {
        chorda d = gesta_res_datum(t->mundus, _litterae(pn, res_id),
            pn);

        si (d.mensura > ZEPHYRUM)
        {
            JsonResultus r = json_legere(d, pn);

            si (r.successus && json_est_objectum(r.radix))
            {
                status = r.radix;
            }
        }
        si (status == NIHIL)
        {
            status = json_objectum_creare(pn);
        }
    }

    /* TABULA (T4): lectio sola; forma 'machina' = TSV cellarum
     * (portae debitae T1) */
    si (_chorda_est(actus, "tabula"))
    {
        chorda forma = _arg(argumenta, "forma");

        si (forma.mensura == ZEPHYRUM)
        {
            _textum_respondere(t, pn, effusio, id,
                _inventarii_tabulam_reddere(status, titulus, pn),
                FALSUM);
        }
        alioquin si (_chorda_est(forma, "machina"))
        {
            _textum_respondere(t, pn, effusio, id,
                _inventarii_machinam_reddere(status, pn), FALSUM);
        }
        alioquin
        {
            aed = chorda_aedificator_creare(pn, CCLVI);
            chorda_aedificator_appendere_literis(aed,
                "inventarium RECUSATUM: forma '");
            chorda_aedificator_appendere_chorda(aed, forma);
            chorda_aedificator_appendere_literis(aed,
                "' ignota (machina; sine forma = tabula legibilis)");
            _textum_respondere(t, pn, effusio, id,
                chorda_aedificator_finire(aed), VERUM);
        }
        redde;
    }

    /* datum per actum componere */
    si (_chorda_est(actus, "ordines") || _chorda_est(actus, "removere"))
    {
        JsonValor* lecti = _inventarii_ordines_legere(
            _arg(argumenta, "ordines"), pn);
         JsonValor* scribendi = json_tabulatum_creare(pn);
               i32  k;

        si (lecti == NIHIL)
        {
            _textum_respondere(t, pn, effusio, id,
                _ch("inventarium RECUSATUM - nihil scriptum: ordines:"
                    " acies JSON aut index commatibus separatus"),
                VERUM);
            redde;
        }
        per (k = ZEPHYRUM; lecti != NIHIL
             && k < json_tabulatum_numerus(lecti); k++)
        {
            JsonValor* v = json_tabulatum_obtinere(lecti, k);

            /* ordines: praesentes RENUNTIANTUR et praetermittuntur
             * (derivatio totam aciem iterum mittere potest) */
            si (   _chorda_est(actus, "ordines")
                && v != NIHIL && json_est_chorda(v)
                && _inventarii_ordo_adest(status, json_ad_chorda(v)))
            {
                chorda_aedificator_appendere_literis(praesentes,
                    iam_praesentes > ZEPHYRUM ? ", " : "");
                chorda_aedificator_appendere_chorda(praesentes,
                    json_ad_chorda(v));
                iam_praesentes++;
                perge;
            }
            json_tabulatum_addere(scribendi, v);
        }
        json_objectum_ponere(datum, "ordines", scribendi);
        si (_chorda_est(actus, "ordines"))
        {
            genus_eventus = "ordo-additus";
            si (   json_tabulatum_numerus(scribendi) == ZEPHYRUM
                && iam_praesentes > ZEPHYRUM)
            {
                aed = chorda_aedificator_creare(pn, DXII);
                chorda_aedificator_appendere_literis(aed,
                    "nihil novi - nihil scriptum: ordines omnes iam"
                    " adsunt (");
                chorda_aedificator_appendere_chorda(aed,
                    chorda_aedificator_finire(praesentes));
                chorda_aedificator_appendere_literis(aed, ")");
                _textum_respondere(t, pn, effusio, id,
                    chorda_aedificator_finire(aed), FALSUM);
                redde;
            }
        }
        alioquin
        {
            genus_eventus = "ordo-remotus";
            json_objectum_ponere(datum, "causa", json_chorda_creare(pn,
                _arg(argumenta, "causa")));
        }
    }
    alioquin si (_chorda_est(actus, "lens"))
    {
        chorda corpus = _arg(argumenta, "corpus");

        genus_eventus = "lens-addita";
        json_objectum_ponere(datum, "nomen",
            json_chorda_creare(pn, _arg(argumenta, "lens")));
        json_objectum_ponere(datum, "genus_valoris",
            json_chorda_creare(pn, _arg(argumenta, "genus_valoris")));
        si (corpus.mensura > ZEPHYRUM)
        {
            json_objectum_ponere(datum, "corpus",
                json_chorda_creare(pn, corpus));
        }
    }
    alioquin si (_chorda_est(actus, "cellae"))
    {
              chorda fons      = _arg(argumenta, "fons");
              chorda per_quid  = _arg(argumenta, "per");
        JsonResultus r = json_legere(_arg(argumenta, "cellae"),
            pn);

        genus_eventus = "cella-posita";
        json_objectum_ponere(datum, "cellae", r.successus
            ? r.radix : json_tabulatum_creare(pn));
        json_objectum_ponere(datum, "fons", json_chorda_creare(pn,
            fons.mensura > ZEPHYRUM ? fons : _ch("manu")));
        si (per_quid.mensura > ZEPHYRUM)
        {
            json_objectum_ponere(datum, "per",
                json_chorda_creare(pn, per_quid));
        }
    }
    alioquin
    {
        _textum_respondere(t, pn, effusio, id,
            _ch("inventarium RECUSATUM - nihil scriptum: actus ignotus"
                " (tabula | ordines | lens | cellae | removere)"),
                VERUM);
        redde;
    }

    /* PRAEIUDICIUM: validator idem ac machina - causae omnes */
    causae = gesta_inventarium_validare(status, _ch(genus_eventus),
        datum, pn);
    si (causae != NIHIL)
    {
        aed = chorda_aedificator_creare(pn, DXII);
        chorda_aedificator_appendere_literis(aed,
            "inventarium RECUSATUM - nihil scriptum:\n");
        chorda_aedificator_appendere_literis(aed, causae);
        _textum_respondere(t, pn, effusio, id,
            chorda_aedificator_finire(aed), VERUM);
        redde;
    }

    e.res_id         = _litterae(pn, res_id);
    e.genus_eventus  = genus_eventus;
    e.datum          = _litterae(pn, json_scribere(datum, pn));
    e.actor          = actor.mensura > ZEPHYRUM
        ? _litterae(pn, actor) : "claude";
    e.origo          = origo.mensura > ZEPHYRUM
        ? _litterae(pn, origo) : "mcp";
    si (!gesta_scribere(t->mundus, &e, scriptum_id))
    {
        aed = chorda_aedificator_creare(pn, CCLVI);
        chorda_aedificator_appendere_literis(aed,
            "scriptura recusata: ");
        chorda_aedificator_appendere_literis(aed,
            gesta_error(t->mundus));
        _textum_respondere(t, pn, effusio, id,
            chorda_aedificator_finire(aed), VERUM);
        redde;
    }
    _tabulam_scribere(t, pn);
    _entitatem_reconciliare(t, e.res_id, pn);

    aed = chorda_aedificator_creare(pn, DXII);
    chorda_aedificator_appendere_literis(aed, "inventarium '");
    chorda_aedificator_appendere_chorda(aed, titulus);
    chorda_aedificator_appendere_literis(aed, "': ");
    chorda_aedificator_appendere_literis(aed, genus_eventus);
    si (_chorda_est(actus, "ordines") || _chorda_est(actus, "removere"))
    {
        character numeri[LXIV];

        sprintf(numeri, " - ordines %d", (int)json_tabulatum_numerus(
            json_objectum_capere(datum, "ordines")));
        chorda_aedificator_appendere_literis(aed, numeri);
    }
    si (iam_praesentes > ZEPHYRUM)
    {
        character numeri[LXIV];

        sprintf(numeri, "; iam praesentes %d (praetermissi): ",
            (int)iam_praesentes);
        chorda_aedificator_appendere_literis(aed, numeri);
        chorda_aedificator_appendere_chorda(aed,
            chorda_aedificator_finire(praesentes));
    }
    _textum_respondere(t, pn, effusio, id,
        chorda_aedificator_finire(aed), FALSUM);
}


/* ==================================================
 * INSTRUMENTUM EXPEDITIO (expeditio v1 T3; spec expeditio §5)
 * ================================================== */

/* par 'lens=valor' aut 'lens!=valor' legere; FALSUM si forma prava */
interior b32
_expeditionis_par_legere (
    chorda  textus,
    chorda* lens,
    chorda* op,
    chorda* valor)
{
    i32 k;

    per (k = ZEPHYRUM; k < textus.mensura; k++)
    {
        si (   textus.datum[k]     == '!' && k + I < textus.mensura
            && textus.datum[k + I] == '=')
        {
            lens->datum     = textus.datum;
            lens->mensura   = k;
            *op             = _ch("!=");
            valor->datum    = textus.datum + k + II;
            valor->mensura  = textus.mensura - k - II;
            redde lens->mensura > ZEPHYRUM && valor->mensura > ZEPHYRUM;
        }
        si (textus.datum[k] == '=')
        {
            lens->datum     = textus.datum;
            lens->mensura   = k;
            *op             = _ch("=");
            valor->datum    = textus.datum + k + I;
            valor->mensura  = textus.mensura - k - I;
            redde lens->mensura > ZEPHYRUM && valor->mensura > ZEPHYRUM;
        }
    }
    redde FALSUM;
}

/* lens inventarii per nomen; NIHIL si abest */
interior JsonValor*
_inventarii_lentem_invenire (
    JsonValor* status,
       chorda  appellatio)
{
    JsonValor* lentes = json_objectum_capere(status, "lentes");
          i32  k;

    per (k = ZEPHYRUM; lentes != NIHIL && json_est_tabulatum(lentes)
         && k < json_tabulatum_numerus(lentes); k++)
    {
        JsonValor* l = json_tabulatum_obtinere(lentes, k);

        si (chorda_aequalis(json_ad_chorda(json_objectum_capere(l,
                "nomen")), appellatio))
        {
            redde l;
        }
    }
    redde NIHIL;
}

/* ordo inventarii filtrum transit? cella absens != omni valori; cella
 * NON APPLICABILIS numquam congruit (ordo extra opus) */
interior b32
_expeditionis_filtrum_transit (
    JsonValor* status_inventarii,
       chorda  ordo,
    JsonValor* filtrum)
{
    JsonValor* cellae;
    JsonValor* cella;
       chorda  valor;
          b32  aequale;

    si (filtrum == NIHIL)
    {
        redde VERUM;
    }
    cellae = json_objectum_capere(status_inventarii, "cellae");
    cella  = cellae != NIHIL
        ? json_objectum_capere_chorda(json_objectum_capere_chorda(
            cellae, ordo), json_ad_chorda(json_objectum_capere(filtrum,
            "lens"))) : NIHIL;
    si (   cella != NIHIL && _chorda_est(json_ad_chorda(
            json_objectum_capere(cella, "genus")), "non-applicabile"))
    {
        redde FALSUM;
    }
    valor   = cella
        != NIHIL ? json_ad_chorda(json_objectum_capere(cella,
        "valor")) : _ch("");
    aequale = cella != NIHIL && chorda_aequalis(valor,
        json_ad_chorda(json_objectum_capere(filtrum, "valor")));
    redde _chorda_est(json_ad_chorda(json_objectum_capere(filtrum,
        "op")), "=") ? aequale : !aequale;
}

/* ordines inventarii filtrum transeuntes, ordine tabulae; 'excludere'
 * = photographia (ordines iam in ea praetermittuntur) aut NIHIL */
interior JsonValor*
_expeditionis_ordines_colligere (
    JsonValor* status_inventarii,
    JsonValor* filtrum,
    JsonValor* excludere,
      Piscina* pn)
{
    JsonValor* ordines = json_objectum_capere(status_inventarii,
        "ordines");
    JsonValor* fructus = json_tabulatum_creare(pn);
          i32  k;
          i32  j;

    per (k = ZEPHYRUM; ordines != NIHIL && json_est_tabulatum(ordines)
         && k < json_tabulatum_numerus(ordines); k++)
    {
        chorda clavis = json_ad_chorda(json_objectum_capere(
            json_tabulatum_obtinere(ordines, k), "clavis"));
           b32 iam = FALSUM;

        per (j = ZEPHYRUM; excludere != NIHIL
             && json_est_tabulatum(excludere)
             && j < json_tabulatum_numerus(excludere); j++)
        {
            si (chorda_aequalis(json_ad_chorda(json_objectum_capere(
                    json_tabulatum_obtinere(excludere, j), "clavis")),
                    clavis))
            {
                iam = VERUM;
            }
        }
        si (   !iam && _expeditionis_filtrum_transit(status_inventarii,
                clavis, filtrum))
        {
            json_tabulatum_addere(fructus, json_chorda_creare(pn,
                clavis));
        }
    }
    redde fructus;
}

/* causam in indicem appendere ("\n  - ...") */
interior vacuum
_expeditionis_causa (
    ChordaAedificator* index,
                  i32* numerus,
   constans character* ante,
               chorda  medium,
   constans character* post)
{
    chorda_aedificator_appendere_literis(index, "\n  - ");
    chorda_aedificator_appendere_literis(index, ante);
    chorda_aedificator_appendere_chorda(index, medium);
    chorda_aedificator_appendere_literis(index, post);
    (*numerus)++;
}

/* recusationem respondere: caput + causae indicis (+ validatoris) */
interior vacuum
_expeditionem_recusare (
                Tabularium* t,
                   Piscina* pn,
                      FILE* effusio,
                 JsonValor* id,
         ChordaAedificator* index,
        constans character* causae_machinae)
{
    ChordaAedificator* aed = chorda_aedificator_creare(pn, M);

    chorda_aedificator_appendere_literis(aed,
        "expeditio RECUSATA - nihil scriptum:");
    chorda_aedificator_appendere_chorda(aed,
        chorda_aedificator_finire(index));
    si (causae_machinae != NIHIL)
    {
        chorda_aedificator_appendere_literis(aed, "\n");
        chorda_aedificator_appendere_literis(aed, causae_machinae);
    }
    _textum_respondere(t, pn, effusio, id,
        chorda_aedificator_finire(aed), VERUM);
}

/* fascem scribere; FALSUM = responsum erroris iam missum */
interior b32
_expeditionis_fascem_scribere (
                    Tabularium* t,
                       Piscina* pn,
                          FILE* effusio,
                     JsonValor* id,
   constans GestaFascisEventum* fascis,
                           i32  numerus)
{
    si (!gesta_fascis_scribere(t->mundus, fascis, numerus, NIHIL))
    {
        ChordaAedificator* aed = chorda_aedificator_creare(pn, CCLVI);

        chorda_aedificator_appendere_literis(aed,
            "scriptura fascis recusata (nihil scriptum): ");
        chorda_aedificator_appendere_literis(aed,
            gesta_error(t->mundus));
        _textum_respondere(t, pn, effusio, id,
            chorda_aedificator_finire(aed), VERUM);
        redde FALSUM;
    }
    redde VERUM;
}

/* eventum fascis componere */
interior vacuum
_fascis_eventum (
    GestaFascisEventum* fe,
    constans character* res_id,
    constans character* genus_eventus,
             JsonValor* datum,
    constans character* actor_l,
    constans character* origo_l,
               Piscina* pn)
{
    fe->event_id               = NIHIL;
    fe->eventum.res_id         = res_id;
    fe->eventum.genus_eventus  = genus_eventus;
    fe->eventum.datum = _litterae(pn, json_scribere(datum,
        pn));
    fe->eventum.actor = actor_l;
    fe->eventum.origo = origo_l;
}

/* creare: photographia inventarii (per filtrum), creatio + natum-de
 * + intra? FASCE UNO */
interior vacuum
_expeditionem_creare (
           Tabularium* t,
              Piscina* pn,
            JsonValor* id,
            JsonValor* argumenta,
   constans character* actor_l,
   constans character* origo_l,
                 FILE* effusio)
{
               chorda  inv         = _arg(argumenta, "inventarium");
               chorda  titulus     = _arg(argumenta, "titulus");
               chorda  rubrica     = _arg(argumenta, "rubrica");
               chorda  filtrum_t   = _arg(argumenta, "filtrum");
               chorda  implenda_t  = _arg(argumenta, "implenda");
               chorda  intra       = _arg(argumenta, "intra");
               chorda  corpus      = _arg(argumenta, "corpus");
               chorda  inv_id;
               chorda  intra_id;
    ChordaAedificator* index = chorda_aedificator_creare(pn, DXII);
                  i32  numerus = ZEPHYRUM;
                  b32  ambiguum = FALSUM;
            JsonValor* status_inv = NIHIL;
            JsonValor* filtrum = NIHIL;
            JsonValor* implenda = NIHIL;
            JsonValor* photographia = json_objectum_creare(pn);
            JsonValor* ordines;
            JsonValor* creatio   = json_objectum_creare(pn);
   constans character* causae;
            character  res_id[GESTA_RES_ID_MENSURA];
            character  vinculum_natum[GESTA_RES_ID_MENSURA];
            character  vinculum_intra[GESTA_RES_ID_MENSURA];
   GestaFascisEventum  fascis[VIII];
                  i32  n;
    ChordaAedificator* aed;
            character  numeri[LXIV];

    intra_id.mensura  = ZEPHYRUM;
    intra_id.datum    = NIHIL;
    si (titulus.mensura == ZEPHYRUM)
    {
        _expeditionis_causa(index, &numerus, "titulus requiritur",
            _ch(""), "");
    }
    inv_id = _res_solvere(t, inv, pn, &ambiguum);
    si (   inv.mensura    == ZEPHYRUM || ambiguum
        || inv_id.mensura == ZEPHYRUM)
    {
        _expeditionis_causa(index, &numerus, "inventarium '", inv,
            "' non solvitur (id, fragmentum inambiguum, aut titulus"
            " exactus)");
    }
    alioquin si (!_chorda_est(_cap_genus_rei(t, inv_id, pn),
                 GENUS_INVENTARII))
    {
        _expeditionis_causa(index, &numerus, "res '", inv,
            "' non est inventarium");
    }
    alioquin
    {
        status_inv = _statum_rei_legere(t, inv_id, pn);
    }
    si (filtrum_t.mensura > ZEPHYRUM)
    {
        chorda l;
        chorda o;
        chorda v;

        si (!_expeditionis_par_legere(filtrum_t, &l, &o, &v))
        {
            _expeditionis_causa(index, &numerus, "filtrum '", filtrum_t,
                "': forma 'lens=valor' aut 'lens!=valor'");
        }
        alioquin si (   status_inv != NIHIL
                     && _inventarii_lentem_invenire(status_inv, l)
                        == NIHIL)
        {
            _expeditionis_causa(index, &numerus, "filtrum: lens '", l,
                "' non est in inventario");
        }
        alioquin
        {
            filtrum = json_objectum_creare(pn);
            json_objectum_ponere(filtrum, "lens", json_chorda_creare(pn,
                l));
            json_objectum_ponere(filtrum, "op", json_chorda_creare(pn,
                o));
            json_objectum_ponere(filtrum, "valor",
                json_chorda_creare(pn,
                v));
        }
    }
    si (implenda_t.mensura > ZEPHYRUM)
    {
           chorda  l;
           chorda  o;
           chorda  v;
        JsonValor* lens = NIHIL;
           chorda  genus;

        si (   !_expeditionis_par_legere(implenda_t, &l, &o, &v)
            || !_chorda_est(o, "="))
        {
            _expeditionis_causa(index, &numerus, "implenda '",
                implenda_t, "': forma 'lens=valor'");
        }
        alioquin si (   status_inv != NIHIL && (lens =
                     _inventarii_lentem_invenire(status_inv, l))
                         == NIHIL)
        {
            _expeditionis_causa(index, &numerus, "implenda: lens '", l,
                "' non est in inventario");
        }
        alioquin si (lens != NIHIL)
        {
            genus = json_ad_chorda(json_objectum_capere(lens,
                "genus_valoris"));
            si (   _chorda_est(genus, "ita-non")
                && !_chorda_est(v, "ita")
                && !_chorda_est(v, "non") && !_chorda_est(v, "ignotum"))
            {
                _expeditionis_causa(index, &numerus,
                    "implenda: valor '",
                    v, "' lenti ita-non non congruit (ita | non |"
                    " ignotum)");
            }
            alioquin
            {
                implenda = json_objectum_creare(pn);
                json_objectum_ponere(implenda, "lens",
                    json_chorda_creare(pn, l));
                json_objectum_ponere(implenda, "genus",
                    json_chorda_creare(pn, genus));
                json_objectum_ponere(implenda, "valor",
                    json_chorda_creare(pn, v));
            }
        }
    }
    si (intra.mensura > ZEPHYRUM)
    {
        intra_id = _alterum_nati_solvere(t, pn, "intra", intra, index,
            &numerus);
    }
    ordines = status_inv != NIHIL ? _expeditionis_ordines_colligere(
        status_inv, filtrum, NIHIL, pn) : json_tabulatum_creare(pn);
    json_objectum_ponere(photographia, "inventarium",
        json_chorda_creare(pn, inv_id));
    json_objectum_ponere(photographia, "ordines", ordines);
    json_objectum_ponere(photographia, "rubrica", json_chorda_creare(pn,
        rubrica));
    si (filtrum != NIHIL)
    {
        json_objectum_ponere(photographia, "filtrum", filtrum);
    }
    si (implenda != NIHIL)
    {
        json_objectum_ponere(photographia, "implenda", implenda);
    }
    /* validator machinae idem: rubrica, ordines non vacui ... */
    causae = gesta_expeditio_validare(json_objectum_creare(pn),
        _ch("expeditio-photographia"), photographia, pn);
    si (numerus > ZEPHYRUM || causae != NIHIL)
    {
        _expeditionem_recusare(t, pn, effusio, id, index, causae);
        redde;
    }
    moneta_ulid(res_id);
    moneta_ulid(vinculum_natum);
    json_objectum_ponere(creatio, "genus",
        json_chorda_creare_literis(pn,
        GENUS_EXPEDITIONIS));
    json_objectum_ponere(creatio, "titulus", json_chorda_creare(pn,
        titulus));
    si (corpus.mensura > ZEPHYRUM)
    {
        json_objectum_ponere(creatio, "corpus", json_chorda_creare(pn,
            corpus));
    }
    _fascis_eventum(&fascis[0], res_id, "creatio", creatio, actor_l,
        origo_l, pn);
    _fascis_eventum(&fascis[I], res_id, "expeditio-photographia",
        photographia, actor_l, origo_l, pn);
    _vinculi_eventa_componere(pn, "natum-de", res_id, vinculum_natum,
        inv_id, actor_l, origo_l, fascis + II);
    n = V;
    si (intra_id.mensura > ZEPHYRUM)
    {
        moneta_ulid(vinculum_intra);
        _vinculi_eventa_componere(pn, VERBUM_INTRA, res_id,
            vinculum_intra, intra_id, actor_l, origo_l, fascis + n);
        n += III;
    }
    si (!_expeditionis_fascem_scribere(t, pn, effusio, id, fascis, n))
    {
        redde;
    }
    _tabulam_scribere(t, pn);
    _entitatem_reconciliare(t, res_id, pn);
    _entitatem_reconciliare(t, vinculum_natum, pn);
    si (intra_id.mensura > ZEPHYRUM)
    {
        _entitatem_reconciliare(t, vinculum_intra, pn);
    }
    aed = chorda_aedificator_creare(pn, DXII);
    chorda_aedificator_appendere_literis(aed, "expeditio '");
    chorda_aedificator_appendere_chorda(aed, titulus);
    chorda_aedificator_appendere_literis(aed, "' creata: ");
    chorda_aedificator_appendere_literis(aed, res_id);
    sprintf(numeri, " - ordines %d, rubrica v1",
        (int)json_tabulatum_numerus(ordines));
    chorda_aedificator_appendere_literis(aed, numeri);
    _textum_respondere(t, pn, effusio, id,
        chorda_aedificator_finire(aed), FALSUM);
}

/* ordines apertos (sine gradu aut 'apertum') in indicem colligere */
interior i32
_expeditionis_aperti (
            JsonValor* status,
    ChordaAedificator* aed)
{
    JsonValor* ordines  = json_objectum_capere(status, "ordines");
    JsonValor* gradus   = json_objectum_capere(status, "gradus");
          i32  n        = ZEPHYRUM;
          i32  k;

    per (k = ZEPHYRUM; ordines != NIHIL && json_est_tabulatum(ordines)
         && k < json_tabulatum_numerus(ordines); k++)
    {
        chorda clavis = json_ad_chorda(json_objectum_capere(
            json_tabulatum_obtinere(ordines, k), "clavis"));
        JsonValor* g = gradus != NIHIL
            ? json_objectum_capere_chorda(gradus, clavis) : NIHIL;

        si (   g == NIHIL || _chorda_est(json_ad_chorda(
                json_objectum_capere(g, "status")), "apertum"))
        {
            si (aed != NIHIL)
            {
                chorda_aedificator_appendere_literis(aed,
                    n > ZEPHYRUM ? ", " : "");
                chorda_aedificator_appendere_chorda(aed, clavis);
            }
            n++;
        }
    }
    redde n;
}

/* TABULA EXPEDITIONIS (spec §5): caput, numeri, rubrica currens,
 * linea per ordinem ('+' factum, '-' omissum, '\xc2\xb7' apertus, '>'
 * promotus; vN versio rubricae, '*' = sub rubrica vetere factum), pes
 * incrementi (ordines inventarii post photographiam filtrum
 * transeuntes). Determinata: nulla hora. */
interior chorda
_expeditionis_tabulam_reddere (
     Tabularium* t,
      JsonValor* status,
         chorda  titulus,
         chorda  status_rei,
        Piscina* pn)
{
    ChordaAedificator* aed = chorda_aedificator_creare(pn,
        IV * MXXIV);
            JsonValor* ordines = json_objectum_capere(status,
                "ordines");
            JsonValor* gradus = json_objectum_capere(status, "gradus");
               chorda  inv_id  = json_ad_chorda(json_objectum_capere(
                   status, "inventarium"));
                   s64 versio  = json_ad_integer(json_objectum_capere(
                       json_objectum_capere(status, "rubrica"),
                       "versio"));
    ExpeditionisNumeri nu = _expeditionis_numeros(t, status,
        pn);
                   i32  latitudo  = ZEPHYRUM;
                   b32  vetus     = FALSUM;
             JsonValor* novi;
             character  numeri[CXXVIII];
                   i32  k;

    chorda_aedificator_appendere_literis(aed, "EXPEDITIO '");
    chorda_aedificator_appendere_chorda(aed, titulus);
    chorda_aedificator_appendere_literis(aed, "' (");
    chorda_aedificator_appendere_chorda(aed, status_rei);
    chorda_aedificator_appendere_literis(aed, ") - inventarium '");
    chorda_aedificator_appendere_chorda(aed, _titulus_membri(t, inv_id,
        pn));
    sprintf(numeri, "' \xc2\xb7 rubrica v%d\n", (int)versio);
    chorda_aedificator_appendere_literis(aed, numeri);
    sprintf(numeri, "facta %d/%d \xc2\xb7 omissa %d \xc2\xb7 promota %d"
        " \xc2\xb7 aperti %d\n", (int)nu.facta, (int)nu.ordines,
        (int)nu.omissa, (int)nu.promota, (int)nu.aperti);
    chorda_aedificator_appendere_literis(aed, numeri);
    sprintf(numeri, "RUBRICA v%d: ", (int)versio);
    chorda_aedificator_appendere_literis(aed, numeri);
    chorda_aedificator_appendere_chorda(aed, json_ad_chorda(
        json_objectum_capere(json_objectum_capere(status, "rubrica"),
        "textus")));
    chorda_aedificator_appendere_literis(aed, "\n\n");
    per (k = ZEPHYRUM; ordines != NIHIL && json_est_tabulatum(ordines)
         && k < json_tabulatum_numerus(ordines); k++)
    {
        i32 l =
            _inventarii_latitudo(json_ad_chorda(json_objectum_capere(
            json_tabulatum_obtinere(ordines, k), "clavis")));

        latitudo = l > latitudo ? l : latitudo;
    }
    per (k = ZEPHYRUM; ordines != NIHIL && json_est_tabulatum(ordines)
         && k < json_tabulatum_numerus(ordines); k++)
    {
        chorda clavis = json_ad_chorda(json_objectum_capere(
            json_tabulatum_obtinere(ordines, k), "clavis"));
        JsonValor* g = gradus != NIHIL
            ? json_objectum_capere_chorda(gradus, clavis) : NIHIL;
        chorda st = g != NIHIL
            ? json_ad_chorda(json_objectum_capere(g,
            "status")) : _ch("");
        ChordaAedificator* linea = chorda_aedificator_creare(pn, CCLVI);
                      s64  v;
                   chorda  per_quid;
                   chorda  nota;

        chorda_aedificator_appendere_literis(linea,
            _chorda_est(st, "factum") ? "+ "
            : _chorda_est(st, "omissum") ? "- "
            : _chorda_est(st, "promotum") ? "> " : "\xc2\xb7 ");
        si (g == NIHIL || _chorda_est(st, "apertum"))
        {
            chorda_aedificator_appendere_chorda(linea, clavis);
            chorda_aedificator_appendere_chorda(aed,
                chorda_aedificator_finire(linea));
            chorda_aedificator_appendere_character(aed, '\n');
            perge;
        }
        _inventarii_columna(linea, clavis, latitudo);
        v = json_ad_integer(json_objectum_capere(g, "versio"));
        sprintf(numeri, "  v%d%s", (int)v, v < versio ? "*" : "");
        chorda_aedificator_appendere_literis(linea, numeri);
        si (v < versio)
        {
            vetus = VERUM;
        }
        per_quid  = json_ad_chorda(json_objectum_capere(g, "per"));
        nota      = json_ad_chorda(json_objectum_capere(g, "nota"));
        si (per_quid.mensura > ZEPHYRUM)
        {
            chorda_aedificator_appendere_literis(linea, "  per ");
            chorda_aedificator_appendere_chorda(linea, per_quid);
        }
        si (nota.mensura > ZEPHYRUM)
        {
            chorda_aedificator_appendere_literis(linea, "  nota: ");
            chorda_aedificator_appendere_chorda(linea, nota);
        }
        si (_chorda_est(st, "promotum"))
        {
            chorda ops = _expeditionis_opus_status(t, g, pn);

            chorda_aedificator_appendere_literis(linea, "  opus ");
            chorda_aedificator_appendere_chorda(linea, json_ad_chorda(
                json_objectum_capere(g, "opus")));
            chorda_aedificator_appendere_literis(linea, " (");
            chorda_aedificator_appendere_chorda(linea, ops);
            chorda_aedificator_appendere_literis(linea, ")");
            si (_chorda_est(ops, "perfectum"))
            {
                chorda_aedificator_appendere_literis(linea,
                    " - gradus nondum factus");
            }
        }
        chorda_aedificator_appendere_chorda(aed,
            chorda_aedificator_finire(linea));
        chorda_aedificator_appendere_character(aed, '\n');
    }
    si (vetus)
    {
        chorda_aedificator_appendere_literis(aed,
            "* = sub rubrica vetere factum\n");
    }
    novi = _expeditionis_ordines_colligere(_statum_rei_legere(t, inv_id,
        pn), json_objectum_capere(status, "filtrum"), ordines, pn);
    si (json_tabulatum_numerus(novi) > ZEPHYRUM)
    {
        sprintf(numeri, "ordines novi post photographiam: %d (",
            (int)json_tabulatum_numerus(novi));
        chorda_aedificator_appendere_literis(aed, numeri);
        per (k = ZEPHYRUM; k < json_tabulatum_numerus(novi); k++)
        {
            chorda_aedificator_appendere_literis(aed,
                k > ZEPHYRUM ? ", " : "");
            chorda_aedificator_appendere_chorda(aed, json_ad_chorda(
                json_tabulatum_obtinere(novi, k)));
        }
        chorda_aedificator_appendere_literis(aed,
            ") - expeditio {actus: addere}\n");
    }
    redde chorda_aedificator_finire(aed);
}

interior vacuum
_tab_expeditio (
    Tabularium* t,
       Piscina* pn,
     JsonValor* id,
     JsonValor* argumenta,
          FILE* effusio)
{
             chorda  res    = _arg(argumenta, "res");
             chorda  actus  = _arg(argumenta, "actus");
             chorda  actor  = _arg(argumenta, "actor");
             chorda  origo  = _arg(argumenta, "origo");
 constans character* actor_l = actor.mensura > ZEPHYRUM
                         ? _litterae(pn, actor) : "claude";
constans character* origo_l = origo.mensura > ZEPHYRUM
                         ? _litterae(pn, origo) : "mcp";
             chorda  res_id;
             chorda  titulus;
                b32  ambiguum = FALSUM;
          JsonValor* status;
          JsonValor* datum          = json_objectum_creare(pn);
 constans character* genus_eventus  = NIHIL;
 constans character* causae;
  ChordaAedificator* index    = chorda_aedificator_creare(pn, DXII);
                i32  numerus  = ZEPHYRUM;
  ChordaAedificator* aed;
 GestaFascisEventum  fascis[V];
                i32  n = I;
          character  numeri[LXIV];
 constans character* rid;

    si (_chorda_est(actus, "creare"))
    {
        _expeditionem_creare(t, pn, id, argumenta, actor_l, origo_l,
            effusio);
        redde;
    }
    res_id = _res_solvere(t, res, pn, &ambiguum);
    si (ambiguum || res_id.mensura == ZEPHYRUM)
    {
        chorda_aedificator_appendere_literis(index, "\n  - ");
        si (ambiguum)
        {
            _candidatos_appendere(t, index, res, pn);
        }
        alioquin
        {
            chorda_aedificator_appendere_literis(index, "res '");
            chorda_aedificator_appendere_chorda(index, res);
            chorda_aedificator_appendere_literis(index,
                "' ignota (id, fragmentum inambiguum, aut titulus"
                " exactus)");
        }
        _expeditionem_recusare(t, pn, effusio, id, index, NIHIL);
        redde;
    }
    si (!_chorda_est(_cap_genus_rei(t, res_id, pn), GENUS_EXPEDITIONIS))
    {
        _expeditionis_causa(index, &numerus, "res '", res,
            "' non est expeditio (creatur per expeditio {actus:"
            " creare})");
        _expeditionem_recusare(t, pn, effusio, id, index, NIHIL);
        redde;
    }
    rid      = _litterae(pn, res_id);
    titulus  = _titulus_membri(t, res_id, pn);
    status   = _statum_rei_legere(t, res_id, pn);

    /* TABULA (T4): lectio sola */
    si (_chorda_est(actus, "tabula"))
    {
        _textum_respondere(t, pn, effusio, id,
            _expeditionis_tabulam_reddere(t, status, titulus,
                gesta_res_status(t->mundus, rid, pn), pn), FALSUM);
        redde;
    }

    si (   _chorda_est(actus, "facere")
        || _chorda_est(actus, "omittere")
        || _chorda_est(actus, "reaperire"))
    {
        JsonValor* lecti = _inventarii_ordines_legere(
            _arg(argumenta, "ordines"), pn);
            chorda per_quid  = _arg(argumenta, "per");
            chorda nota      = _arg(argumenta, "nota");

        genus_eventus = "gradus-positus";
        json_objectum_ponere(datum, "ordines", lecti != NIHIL ? lecti
            : json_tabulatum_creare(pn));
        json_objectum_ponere(datum, "status",
            json_chorda_creare_literis(
            pn, _chorda_est(actus, "facere") ? "factum"
            : _chorda_est(actus, "omittere") ? "omissum" : "apertum"));
        si (per_quid.mensura > ZEPHYRUM)
        {
            json_objectum_ponere(datum, "per", json_chorda_creare(pn,
                per_quid));
        }
        si (nota.mensura > ZEPHYRUM)
        {
            json_objectum_ponere(datum, "nota", json_chorda_creare(pn,
                nota));
        }
    }
    alioquin si (_chorda_est(actus, "rubrica"))
    {
        genus_eventus = "rubrica-mutata";
        json_objectum_ponere(datum, "textus", json_chorda_creare(pn,
            _arg(argumenta, "rubrica")));
    }
    alioquin si (_chorda_est(actus, "addere"))
    {
        JsonValor* lecti = _inventarii_ordines_legere(
            _arg(argumenta, "ordines"), pn);

        genus_eventus = "ordines-additi";
        si (_arg(argumenta, "ordines").mensura == ZEPHYRUM)
        {
            chorda inv_id = json_ad_chorda(json_objectum_capere(status,
                "inventarium"));

            lecti = _expeditionis_ordines_colligere(
                _statum_rei_legere(t, inv_id, pn),
                json_objectum_capere(status, "filtrum"),
                json_objectum_capere(status, "ordines"), pn);
            si (json_tabulatum_numerus(lecti) == ZEPHYRUM)
            {
                _textum_respondere(t, pn, effusio, id,
                    _ch("nihil novi - nihil scriptum: nullus ordo"
                        " inventarii post photographiam filtrum"
                        " transit"), FALSUM);
                redde;
            }
        }
        json_objectum_ponere(datum, "ordines", lecti != NIHIL ? lecti
            : json_tabulatum_creare(pn));
    }
    alioquin si (_chorda_est(actus, "promovere"))
    {
        genus_eventus = "gradus-promotus";
        json_objectum_ponere(datum, "ordo", json_chorda_creare(pn,
            _arg(argumenta, "ordo")));
        /* opus praecusum: id in eventu promotionis */
        {
            character* opus_id = (character*)piscina_allocare(pn,
                GESTA_RES_ID_MENSURA);

            moneta_ulid(opus_id);
            json_objectum_ponere(datum, "opus",
                json_chorda_creare_literis(pn, opus_id));
        }
    }
    alioquin si (_chorda_est(actus, "claudere"))
    {
        ChordaAedificator* aperti = chorda_aedificator_creare(pn, DXII);

        si (   _expeditionis_aperti(status, aperti) > ZEPHYRUM
            && !_chorda_est(_arg(argumenta, "vis"), "verum"))
        {
            _expeditionis_causa(index, &numerus, "ordines aperti: ",
                chorda_aedificator_finire(aperti), " - fac, omitte, aut"
                " vis: \"verum\"");
            _expeditionem_recusare(t, pn, effusio, id, index, NIHIL);
            redde;
        }
        genus_eventus = "status";
        json_objectum_ponere(datum, "novus",
            json_chorda_creare_literis(pn, "clausa"));
    }
    alioquin
    {
        _expeditionis_causa(index, &numerus, "actus '", actus,
            "' ignotus (creare | tabula | facere | omittere |"
            " reaperire | rubrica | addere | promovere | claudere)");
        _expeditionem_recusare(t, pn, effusio, id, index, NIHIL);
        redde;
    }

    /* PRAEIUDICIUM: validator machinae idem - causae omnes */
    causae = _chorda_est(actus, "claudere") ? NIHIL
        : gesta_expeditio_validare(status, _ch(genus_eventus), datum,
        pn);
    si (causae != NIHIL)
    {
        _expeditionem_recusare(t, pn, effusio, id, index, causae);
        redde;
    }
    _fascis_eventum(&fascis[0], rid, genus_eventus, datum, actor_l,
        origo_l, pn);

    /* FACERE + implenda: cella inventarii eodem fasce (decretum
     * …D59G3Z) - validator inventarii ANTE */
    si (   _chorda_est(actus, "facere")
        && json_objectum_capere(status, "implenda") != NIHIL)
    {
        JsonValor* impl         = json_objectum_capere(status,
            "implenda");
           chorda inv_id       = json_ad_chorda(json_objectum_capere(
               status, "inventarium"));
        JsonValor* cella_datum  = json_objectum_creare(pn);
        JsonValor* cellae       = json_tabulatum_creare(pn);
        JsonValor* ordines = json_objectum_capere(datum,
            "ordines");
        ChordaAedificator* per_aed;
                      i32  k;

        per (k = ZEPHYRUM; k < json_tabulatum_numerus(ordines); k++)
        {
            JsonValor* c = json_objectum_creare(pn);
            JsonValor* v = json_objectum_creare(pn);

            json_objectum_ponere(v, "genus", json_chorda_creare(pn,
                json_ad_chorda(json_objectum_capere(impl, "genus"))));
            json_objectum_ponere(v, "valor", json_chorda_creare(pn,
                json_ad_chorda(json_objectum_capere(impl, "valor"))));
            json_objectum_ponere(c, "ordo", json_tabulatum_obtinere(
                ordines, k));
            json_objectum_ponere(c, "lens", json_chorda_creare(pn,
                json_ad_chorda(json_objectum_capere(impl, "lens"))));
            json_objectum_ponere(c, "valor", v);
            json_tabulatum_addere(cellae, c);
        }
        per_aed = chorda_aedificator_creare(pn, CCLVI);
        chorda_aedificator_appendere_literis(per_aed, "expeditio ");
        chorda_aedificator_appendere_literis(per_aed, rid);
        si (_arg(argumenta, "per").mensura > ZEPHYRUM)
        {
            chorda_aedificator_appendere_literis(per_aed, " ");
            chorda_aedificator_appendere_chorda(per_aed,
                _arg(argumenta, "per"));
        }
        json_objectum_ponere(cella_datum, "cellae", cellae);
        json_objectum_ponere(cella_datum, "fons",
            json_chorda_creare_literis(pn, "manu"));
        json_objectum_ponere(cella_datum, "per", json_chorda_creare(pn,
            chorda_aedificator_finire(per_aed)));
        causae = gesta_inventarium_validare(_statum_rei_legere(t,
            inv_id,
            pn), _ch("cella-posita"), cella_datum, pn);
        si (causae != NIHIL)
        {
            _expeditionis_causa(index, &numerus,
                "cella inventarii (implenda) recusaretur", _ch(""),
                ":");
            _expeditionem_recusare(t, pn, effusio, id, index, causae);
            redde;
        }
        _fascis_eventum(&fascis[n], _litterae(pn, inv_id),
            "cella-posita",
            cella_datum, actor_l, origo_l, pn);
        n++;
    }

    /* PROMOVERE: opus (praecusum) + intra expeditionem + promotio */
    si (_chorda_est(actus, "promovere"))
    {
        constans character* opus_id = _litterae(pn, json_ad_chorda(
            json_objectum_capere(datum, "opus")));
                JsonValor* creatio = json_objectum_creare(pn);
        ChordaAedificator* ti = chorda_aedificator_creare(pn, CCLVI);
        ChordaAedificator* co = chorda_aedificator_creare(pn, DXII);
                character* vinculum = (character*)piscina_allocare(pn,
                    GESTA_RES_ID_MENSURA);
        GestaFascisEventum promotio = fascis[0];

        chorda_aedificator_appendere_chorda(ti, titulus);
        chorda_aedificator_appendere_literis(ti, ": ");
        chorda_aedificator_appendere_chorda(ti, _arg(argumenta,
            "ordo"));
        chorda_aedificator_appendere_literis(co, "Ordo '");
        chorda_aedificator_appendere_chorda(co, _arg(argumenta,
            "ordo"));
        chorda_aedificator_appendere_literis(co,
            "' expeditionis promotus. Rubrica:\n");
        chorda_aedificator_appendere_chorda(co, json_ad_chorda(
            json_objectum_capere(json_objectum_capere(status,
            "rubrica"),
            "textus")));
        json_objectum_ponere(creatio, "genus",
            json_chorda_creare_literis(
            pn, GENUS_OPERIS));
        json_objectum_ponere(creatio, "titulus", json_chorda_creare(pn,
            chorda_aedificator_finire(ti)));
        json_objectum_ponere(creatio, "corpus", json_chorda_creare(pn,
            chorda_aedificator_finire(co)));
        _fascis_eventum(&fascis[0], opus_id, "creatio", creatio,
            actor_l,
            origo_l, pn);
        moneta_ulid(vinculum);
        _vinculi_eventa_componere(pn, VERBUM_INTRA, opus_id, vinculum,
            res_id, actor_l, origo_l, fascis + I);
        fascis[IV]  = promotio;
        n           = V;
        si (!_expeditionis_fascem_scribere(t, pn, effusio, id, fascis,
            n))
        {
            redde;
        }
        _entitatem_reconciliare(t, opus_id, pn);
        _entitatem_reconciliare(t, vinculum, pn);
    }
    alioquin si (!_expeditionis_fascem_scribere(t, pn, effusio, id,
                 fascis, n))
    {
        redde;
    }
    _tabulam_scribere(t, pn);
    _entitatem_reconciliare(t, rid, pn);

    aed = chorda_aedificator_creare(pn, DXII);
    chorda_aedificator_appendere_literis(aed, "expeditio '");
    chorda_aedificator_appendere_chorda(aed, titulus);
    chorda_aedificator_appendere_literis(aed, "': ");
    chorda_aedificator_appendere_literis(aed, genus_eventus);
    si (_chorda_est(actus, "claudere"))
    {
        chorda_aedificator_appendere_literis(aed, " clausa");
    }
    alioquin si (_chorda_est(actus, "rubrica"))
    {
        JsonValor* post = _statum_rei_legere(t, res_id, pn);

        sprintf(numeri, " - rubrica v%d", (int)json_ad_integer(
            json_objectum_capere(json_objectum_capere(post, "rubrica"),
            "versio")));
        chorda_aedificator_appendere_literis(aed, numeri);
    }
    alioquin si (_chorda_est(actus, "promovere"))
    {
        chorda_aedificator_appendere_literis(aed, " - opus ");
        chorda_aedificator_appendere_chorda(aed, json_ad_chorda(
            json_objectum_capere(datum, "opus")));
    }
    alioquin si (json_objectum_capere(datum, "ordines") != NIHIL)
    {
        sprintf(numeri, " - ordines %d", (int)json_tabulatum_numerus(
            json_objectum_capere(datum, "ordines")));
        chorda_aedificator_appendere_literis(aed, numeri);
    }
    si (n == II)
    {
        chorda_aedificator_appendere_literis(aed,
            " + inventarium: cella-posita (implenda)");
    }
    _textum_respondere(t, pn, effusio, id,
        chorda_aedificator_finire(aed), FALSUM);
}

/* instrumenta cum schematibus componere - una sedes: tools/list id
 * reddit, tools/call eo argumenta ignota iudicat (01M37JYP2W) */
interior JsonValor*
_instrumenta_componere (
    Piscina* pn)
{
    JsonValor* instrumenta = json_tabulatum_creare(pn);
    interior constans TabArgumentum ARG_EXPEDITIO[] = {
        { "actus", "creare | tabula | facere | omittere | reaperire |"
          " rubrica | addere | promovere | claudere", VERUM },
        { "res", "expeditio (id, fragmentum, titulus exactus) - omnibus"
          " actibus praeter creare", FALSUM },
        { "inventarium", "inventarium photographandum (creare)",
          FALSUM },
        { "titulus", "titulus expeditionis (creare)", FALSUM },
        { "rubrica", "quid cuique ordini faciendum (creare; actus"
          " rubrica = versio nova)", FALSUM },
        { "filtrum", "'lens=valor' aut 'lens!=valor' (creare)",
          FALSUM },
        { "implenda", "'lens=valor' quod 'factum' in inventario scribit"
          " (creare)", FALSUM },
        { "intra", "regio aut parcum parens (creare)", FALSUM },
        { "corpus", "descriptio expeditionis (creare)", FALSUM },
        { "ordines", "acies JSON aut index commatibus (facere,"
          " omittere, reaperire, addere)", FALSUM },
        { "ordo", "ordo promovendus (promovere)", FALSUM },
        { "per", "commissio aut opus qui gradum fecit (facere)",
          FALSUM },
        { "nota", "causa (omittere: necessaria)", FALSUM },
        { "vis", "\"verum\" = claudere quamvis ordines aperti",
          FALSUM },
        { "actor", "fran|claude|machina (ordinarius claude)", FALSUM },
        { "origo", "provenientia eventus (ordinarius mcp)", FALSUM }
    };
    interior constans TabArgumentum ARG_INVENTARIUM[] = {
        { "res", "inventarium (id, fragmentum, titulus exactus)",
            VERUM },
        { "actus", "tabula (lectio: ordines x lentes + frons) | ordines"
          " | lens | cellae | removere", VERUM },
        { "forma", "cum actu tabula: 'machina' = linea una per cellam"
          " praesentem, ordo\\tlens\\tgenus\\tvalor ('\\\\' tabulatio"
          " linea nova effugiuntur); sine forma = tabula legibilis",
          FALSUM },
        { "ordines", "acies JSON aut index commatibus: ordines addendi"
          " (praesentes renuntiantur et praetermittuntur) aut"
          " removendi",
          FALSUM },
        { "lens", "nomen lentis (actus lens)", FALSUM },
        { "genus_valoris", "ita-non | textus (actus lens)", FALSUM },
        { "corpus", "quid lens metiatur (actus lens)", FALSUM },
        { "cellae", "acies JSON [{ordo, lens, valor: {genus, valor}}]"
          " - ita-non: ita|non|ignotum; textus: chorda;"
          " non-applicabile (in OMNI lente, valor = causa optionalis):"
          " impleta numeratur", FALSUM },
        { "fons", "manu (ordinarium) | derivatum - provenientia"
          " cellarum", FALSUM },
        { "per", "opus / commissio / cursus qui cellas posuit",
            FALSUM },
        { "causa", "causa remotionis (actus removere)", FALSUM },
        { "actor", "fran|claude|machina (ordinarius claude)", FALSUM },
        { "origo", "provenientia eventus (ordinarius mcp)", FALSUM }
    };
    interior constans TabArgumentum ARG_ADDERE[] = {
        { "genus", "quaestio|parcum|decretum|nota|desideratum|opus|"
          "regio. opus = OPUS PLANI gradu commissi (pendens ->"
          " susceptum -> perfectum|omissum): titulus praefixo plani"
          " ('acervus I.2: ...'), corpus = SENTENTIA UNA 'quid"
          " perfectum significat' + ancora ad sectionem plani (numquam"
          " copia plani), nexus 'intra' ad parcum parentem. regio ="
          " nodus MAPPAE (locus, sine statu - numquam clauditur, numquam"
          " impeditur): corpus = quid area sit; res in regione per"
          " 'intra' collocantur (regio intra regionem quoque), parata/"
          "quaerere {intra: regio} eam ut scopum accipiunt; collocatio"
          " NON fixat (parcum in regione sine quaestione adhuc 'visum,"
          " non fixum')", VERUM },
        { "titulus", "titulus breviarium_est entis", VERUM },
        { "natura", "\"consilium\" in QUAESTIONE = quaestio DESIGNI"
          " (non vitium): in visu parata AD COLLOQUIUM stat, ordine"
          " potentiae; propositum impedire potest (gerere nexus"
          " impeditur-a a proposito ad eam); clausa -> decretum"
          " natum-de ea. \"visio\" in DESIDERATO = visio Frani (numquam"
          " parata). \"principium\" in DECRETO = prior cui visio"
          " nititur (campus refutatio)", FALSUM },
        { "refutatio", "principii: quid id everteret (prior sine"
          " refutatione sententia est, non apostatio)", FALSUM },
        { "corpus", "textus corporis (quaesibilis)", FALSUM },
        { "tags", "tags commatibus separata", FALSUM },
        { "ancorae", "tabulatum JSON: [{\"genus\":\"symbolum|via"
          "|nid\",\"scopus\":\"...\",\"sigillum\":\"hex?\"}] -"
          " nid = identitas annotationis (praefixum >= VI;"
          " frustum D)", FALSUM },
        { "actor", "fran|claude|machina (ordinarius claude)",
          FALSUM },
        { "origo", "provenientia eventus (ordinarius mcp; e.g."
          " messis-2026-07, sessio)", FALSUM },
        { "signatura", "nomen exemplaris scribentis (e.g. Fable"
          " 5) - linea auctoris in foro; in dato eventus conditur",
          FALSUM },
        { "ad", "res cui respondetur - nexus respondet-ad sponte"
          " creatur (filum uno vocamine); titulus absens ex"
          " corpore derivatur", FALSUM },
        { "ramus", "titulus rami activi - creatio in ramo (trunco"
          " invisibilis usque ad fusionem)", FALSUM },
        { "datum", "obiectum JSON camporum ut CHORDA escapata -"
          " entia generum per definitionem creata (claves contra"
          " campos iudicatae, notae custodiae)", FALSUM },
        { "intra", "parens rei (regio aut parcum: id, praefixum"
          " inambiguum, aut titulus exactus) - res ad ORTUM collocata:"
          " creatio et vinculum 'intra' fasce UNO; parens ignotus aut"
          " ambiguus totum recusat (nihil scriptum)", FALSUM }
    };
    interior constans TabArgumentum ARG_GERERE[] = {
        { "res",
            "res_id aut fragmentum ULID (initium aut FINIS, >= 6)"
          " aut titulus exactus (in ramo: res_id SOLUM)", VERUM },
        { "actus", "nota|ictus|status|nexus|denexus|mutatio|"
          "remotio. ictus = 'haec res me ITERUM momordit' (textus? ="
          " quomodo) - signum prioritatis a rebus ipsis positum;"
          " census res apertas ordine ictuum reddit", VERUM },
        { "textus", "pro nota", FALSUM },
        { "novus", "pro statu (status novus). MACHINAE: quaestio"
          " apertum->laborans->clausum|relictum; parcum parcatum->"
          "tractum->clausum; desideratum apertum->impletum; opus"
          " pendens->susceptum?->perfectum|omissum; decretum, nota,"
          " regio sine statu", FALSUM },
        { "vis", "\"verum\" = statum extra machinam generis TAMEN"
          " scribere (lex ingenii 'scribe, ne obsta' consulto"
          " invocata; nota custodiae sequitur). Sine eo transitio"
          " illegalis RECUSATUR cum statibus legalibus proximis",
          FALSUM },
        { "verbum", "pro nexu. CANONICA (sagitta a re DEPENDENTE ad"
          " id cui innititur): impeditur-a (impeditum -> impediens;"
          " DURUM, visus PARATA legit; impediens genus cum vita sit -"
          " decisio exspectata = quaestio) | intra (filius -> parens)"
          " | natum-de (novum -> origo; etiam 'inventum dum in X"
          " laborabam') | sequitur (posterius -> prius; ordo MOLLIS,"
          " numquam obstat) | respondet-ad. Cetera verba LIBERA;"
          " synonyma nota (pendet-ex, impedit, oritur-ex, pars-de...)"
          " RECUSANTUR canonicum nominantia", FALSUM },
        { "alterum", "pro nexu (res altera: id aut titulus)",
          FALSUM },
        { "clavis", "pro mutatione/remotione", FALSUM },
        { "valor", "pro mutatione simplici (chorda)", FALSUM },
        { "datum", "pro mutatione: obiectum JSON crudum", FALSUM },
        { "actor", "fran|claude|machina (ordinarius claude)",
          FALSUM },
        { "origo", "provenientia eventus (ordinarius mcp; e.g."
          " messis-2026-07, sessio)", FALSUM },
        { "signatura", "nomen exemplaris scribentis (e.g. Fable"
          " 5) - in dato eventus conditur (nota/status/mutatio/"
          "remotio)", FALSUM },
        { "ramus", "titulus rami activi - eventus in ramo"
          " (custodia contra statum rami)", FALSUM }
    };
    interior constans TabArgumentum ARG_QUAERERE[] = {
        { "intra", "scopus: res (id, praefixum, titulus) - quaesitio"
          " in SUBARBOREM eius (ipsa + quae sub ea per 'intra'"
          " stant); propositum unum, non tabularium totum", FALSUM },
        { "textus", "quaestio FTS (praefixa 'termin*')", VERUM },
        { "genus", "filtrum generis. SINE eo OPERA (genus \"opus\""
          " - catena laboris, scientia pauper) EXCLUDUNTUR et"
          " numerus exclusorum nominatur; genus: \"opus\" ea"
          " reddit", FALSUM },
        { "status", "filtrum statûs", FALSUM },
        { "tag", "filtrum tagi (phrasis citata in columna corpus -"
          " hyphen licet: messis-2026-07)", FALSUM }
    };
    interior constans TabArgumentum ARG_RES[] = {
        { "res",
            "res_id aut fragmentum ULID (initium aut FINIS, >= 6)"
          " aut titulus exactus (in ramo: res_id SOLUM)", VERUM },
        { "breviter", "\"verum\" = compendium (corpus + notae"
          " ultimae III + nexus cum statu socii + actiones; sine"
          " dato crudo/ancoris/annalibus)", FALSUM },
        { "ramus", "titulus rami - lectio plicaturae ramalis",
          FALSUM }
    };
    interior constans TabArgumentum ARG_TACERE[] = {
        { "responsa", "numerus responsorum supprimendorum"
          " (positivus; limen 500)", VERUM }
    };
    interior constans TabArgumentum ARG_ACTA[] = {
        { "quantum", "numerus actorum (ordinarius XXV, tectum CC)",
          FALSUM },
        { "genus", "filtrum generis eventus (creatio|nota|status|"
          "mutatio|nexus|...)", FALSUM },
        { "actor", "filtrum actoris (fran|claude|machina)",
          FALSUM },
        { "ab_lecto", "\"verum\" = solum non lecta, vetustissima"
          " primum; cursor claude-lectum provehitur (optime sine"
          " filtris - provectio filtra ignorat). CONTRACTUS"
          " CORRESPONDENTIS (forum): LECTUM EST PROMISSUM - responde"
          " quod aperis, opera in tabulam converte (cursor non"
          " iterum monebit); articulus adveniens = epistula lectorio,"
          " lege totum et responde; pipa solum quod LECTOREM vult,"
          " non retractorem - tacere licitum, plerumque rectum; forum"
          " quaere in labore, noli percurrere in calefactione;"
          " annales fori in fine sessionis committe; signatura = vox"
          " tua propria (nomen exemplaris) - posteris scribis.",
          FALSUM }
    };
    interior constans TabArgumentum ARG_CENSUS[] = {
        { "tags", "\"omnia\" = tags omnia (ordinarie summa XX numero"
          " descendente; cauda semel usorum numeratur, non"
          " effunditur)", FALSUM }
    };
    interior constans TabArgumentum ARG_PARATA[] = {
        { "breviter",
            "\"verum\" = forma breviarium_est (relatio cotidiana):"
          " numeri sex, summi tres per sectionem, parca visa non"
          " fixa; sine aetate", FALSUM },
        { "intra", "scopus: res (id, praefixum, titulus) - ipsa et"
          " quae sub ea per 'intra' stant; sine eo tabularium"
          " totum", FALSUM },
        { "quantum", "ordines per sectionem (ordinarius XX, tectum"
          " CC); residuum numeratur", FALSUM }
    };
    interior constans TabArgumentum ARG_MAPPA[] = {
        { "regio", "subarbor regionis unius (id, praefixum, titulus);"
          " sine eo mappa tota", FALSUM },
        { "breviter", "\"verum\" = arbor sola, sine salute", FALSUM },
        { "forma", "\"nomina\" = arbor nominum sola, ut 'tree' (sine"
          " id, numeris, salute) - eadem quam ./gesta/frigida.sh"
          " -mappa imprimit; \"plena\" = nomina + sub quaque regione"
          " principia et visiones ut lineae captae STML '<principium"
          " (> t' / '<visio (> t' (domus totius ante radices) -"
          " frigida -mappa-plena", FALSUM }
    };
    interior constans TabArgumentum ARG_LEGERE[] = {
        { "genus", "filtrum generis rerum (e.g. pipatum|articulus|"
          "commentarium)", FALSUM },
        { "status", "filtrum statûs", FALSUM },
        { "quantum", "numerus rerum (ordinarius L, tectum CC)",
          FALSUM },
        { "res", "res_id unicum - lectio UNIUS entis dato PLENO"
          " (comes 'sine_campis': lista tacet, apertio complet)",
          FALSUM },
        { "sine_campis", "clavium nomina commatibus separata quae"
          " ex dato tollantur; '<clavis>_omissus' cum mensura"
          " manet. Pro listis ubi campus immanis est (e.g. 'fons')",
          FALSUM },
        { "nexus_verbum", "filtrum: res nexum vigentem hoc verbo"
          " ferentes (pars a = res reddita). Cum 'nexus_ad'"
          " coniunctum: ambo in nexu UNO congruere debent",
          FALSUM },
        { "nexus_ad", "filtrum: res ad hanc destinationem ligatae"
          " (res_id aut praefixum ULID). E.g. genus=capitulum"
          " nexus_verbum=liber nexus_ad=<liber> = capitula UNIUS"
          " libri", FALSUM }
    };
    interior constans TabArgumentum ARG_RAMUS[] = {
        { "actus", "creare|enumerare|comparare|fundere|abicere",
          VERUM },
        { "titulus", "titulus rami (creare/comparare/fundere/"
          "abicere)", FALSUM },
        { "parens", "ramus parens (creare; absens = truncus)",
          FALSUM },
        { "res", "res_id comparandae (comparare)", FALSUM },
        { "vis", "\"verum\" = confligentiaas cogere (fundere)",
          FALSUM },
        { "actor", "fran|claude|machina (ordinarius claude)",
          FALSUM }
    };
    interior constans TabArgumentum ARG_AGERE[] = {
        { "actio", "titulus actionis exsequendae (aut"
          " 'processus' adhibe - unum ex ambobus)", FALSUM },
        { "processus", "titulus processus incipiendi", FALSUM },
        { "ligamina", "obiectum JSON: titulus opis -> res_id aut"
          " titulus exactus", FALSUM },
        { "argumenta", "obiectum JSON: titulus -> valor", FALSUM },
        { "actor", "fran|claude|machina (ordinarius claude)",
          FALSUM }
    };

    json_tabulatum_addere(instrumenta, _instrumentum(pn, "addere",
        "Rem novam creare (quaestio/parcum/decretum/nota/"
        "desideratum) cum tags et ancoris optionalibus; similia"
        " FTS in responso (custos duplicationum). intra = parens"
        " (regio/parcum) ad ORTUM - res et vinculum fasce uno.",
        ARG_ADDERE,
        ARGUMENTORUM_NUMERUS(ARG_ADDERE)));
    json_tabulatum_addere(instrumenta, _instrumentum(pn, "gerere",
        "Eventum unum in rem exsistentem scribere: nota, ictus,"
        " status, nexus/denexus (ligamina), mutatio, remotio."
        " Transitio status illegalis RECUSATUR (legales proximi"
        " nominantur) nisi vis.",
        ARG_GERERE,
        ARGUMENTORUM_NUMERUS(ARG_GERERE)));
    json_tabulatum_addere(instrumenta, _instrumentum(pn,
        "quaerere",
        "Quaestio FTS super statum materializatum (titulus/corpus/"
        "tags/notae). Idioma Latinum: praefixa 'parsur*'.",
        ARG_QUAERERE,
        ARGUMENTORUM_NUMERUS(ARG_QUAERERE)));
    json_tabulatum_addere(instrumenta, _instrumentum(pn, "res",
        "Rem unam reddere: status + datum + ancorae (resolutae per"
        " indicem; CAUTIO si inresolutae) + actiones affordatae +"
        " annales recentes. breviter \"verum\" = compendium.",
        ARG_RES,
        ARGUMENTORUM_NUMERUS(ARG_RES)));
    json_tabulatum_addere(instrumenta, _instrumentum(pn, "census",
        "Census: genera x status, numeri visus PARATA, tags (summa"
        " XX; reliqua numerantur), res saepissime ictae, seq/hwm.",
        ARG_CENSUS,
        ARGUMENTORUM_NUMERUS(ARG_CENSUS)));
    json_tabulatum_addere(instrumenta, _instrumentum(pn, "acta",
        "Cauda fluminis eventuum globalis trans res omnes"
        " (truncus, recentissima primum) - superficies recensionis"
        " (quid hodie scriptum est).",
        ARG_ACTA,
        ARGUMENTORUM_NUMERUS(ARG_ACTA)));
    json_tabulatum_addere(instrumenta, _instrumentum(pn, "parata",
        "QUID NUNC AGI POTEST - derivatum ex grapho vinculorum"
        " canonicorum (impeditur-a, intra), numquam status"
        " declaratus. Sectiones: AD LABOREM (opera sine impediente"
        " aperto) | AD CONSILIUM (res sine filiis, impedientibus"
        " clausis: gradus proximus = eam expandere) | AD CLAUSURAM"
        " (filii omnes clausi: proba exitum et claude, aut gradum"
        " proximum file) | EXSPECTANT FRANUM"
        " (assignatum fran) | IMPEDITA (cum impediente nominato;"
        " impedimentum PARENTIS hereditatur). Quaeque linea CUR"
        " dicit. Res extra graphum non intrant. Orientatio post"
        " compactionem in proposito: parata {intra: <propositum>}.",
        ARG_PARATA,
        ARGUMENTORUM_NUMERUS(ARG_PARATA)));
    json_tabulatum_addere(instrumenta, _instrumentum(pn, "mappa",
        "UBI RES HABITANT - arbor regionum (genus regio, locus sine"
        " statu) cum numeris SUBARBORIS per nodum (parca aperta,"
        " dormientia, quaestiones consilii, vitia, opera, visiones,"
        " tactus ultimus), deinde SALUS = menu activitatis ORDINANDI:"
        " sine regione (res apertae sub nulla regione), regiones sine"
        " corpore, supra limen (findendae), vacuae, tags recurrentes"
        " nullam regionem nominantes (regiones candidatae), parca"
        " quietissima. Tertia activitas post aedificare (parata) et"
        " deliberare (AD COLLOQUIUM).",
        ARG_MAPPA,
        ARGUMENTORUM_NUMERUS(ARG_MAPPA)));
    json_tabulatum_addere(instrumenta, _instrumentum(pn, "legere",
        "Lectio structurata pro apps: textus = tabulatum JSON"
        " rerum (recentissima primum) cum dato plicato inserto,"
        " actore creationis, et respondet_ad (filum). Fundamentum"
        " tabulae fori. 'res' unum ens plene reddit; 'sine_campis'"
        " campos immanes ex lista tollit (limes clientis CCLVI KB);"
        " 'nexus_verbum'+'nexus_ad' res per nexum filtrant (e.g."
        " capitula UNIUS libri) - aliter tectum CC per genus TOTUM"
        " partitur.",
        ARG_LEGERE,
        ARGUMENTORUM_NUMERUS(ARG_LEGERE)));
    json_tabulatum_addere(instrumenta, _instrumentum(pn, "tacere",
        "Cautionem vigiliae (residens obsoletus) per N responsa"
        " supprimere - agnitio explicita. Re-armatur: numero"
        " exhausto, quiete 300 s sine petitionibus, commissione"
        " git, causa staleness nova.",
        ARG_TACERE,
        ARGUMENTORUM_NUMERUS(ARG_TACERE)));
    json_tabulatum_addere(instrumenta, _instrumentum(pn, "renovare",
        "Residentem stalum renovare (post CAUTIONEM VERIFICATAM"
        " voca): launcher ut explorator praevius agitur -"
        " aedificatio probata ANTE, defectus residentem vivum"
        " relinquit; stdio: residens se per launcherum transformat"
        " (PID/fistula eadem, petitio proxima recentem invenit);"
        " daemon: exitus mundus, petitio proxima recentem gignit."
        " Recens = nihil agit.",
        NIHIL, ZEPHYRUM));
    json_tabulatum_addere(instrumenta, _instrumentum(pn, "agere",
        "Actionem exsequi (porta obstat, effectus atomice - fascis"
        " unus) aut processum incipere (instantia definitionem"
        " photographat; opera generantur; perfectio operum"
        " processum sponte provehit). Recepta sunt codex -"
        " definitiones per semen solum.",
        ARG_AGERE,
        ARGUMENTORUM_NUMERUS(ARG_AGERE)));
    json_tabulatum_addere(instrumenta, _instrumentum(pn, "ramus",
        "K4: lineae temporis parallelae. creare (furca a trunco"
        " aut parente), enumerare, comparare (res in trunco et"
        " ramo), fundere (replay in truncum, confligentia obstat"
        " nisi vis), ABICERE (flagship - gratis, acta manent)."
        " truncus = veritas, rami = hypothetica; fingere audacter."
        " Scripturae/lectiones in ramo: parametrum 'ramus' in"
        " addere/gerere/res (ibi res_id requiritur).",
        ARG_RAMUS,
        ARGUMENTORUM_NUMERUS(ARG_RAMUS)));
    json_tabulatum_addere(instrumenta, _instrumentum(pn, "expeditio",
        "EXPEDITIO: opus batch super inventarium - photographia"
        " ordinum (per filtrum) + rubrica versionata; gradus lentem"
        " 'implenda' in inventario EODEM FASCE scribunt (decretum"
        " ...D59G3Z). Actus: tabula (ordines: '+' '-' '\xc2\xb7' '>',"
        " vN versio rubricae, '*' sub vetere; pes: novi post"
        " photographiam), creare {inventarium, titulus, rubrica,"
        " filtrum? 'lens=valor'|'lens!=valor' (cella absens != omni;"
        " non applicabilis numquam congruit), implenda? 'lens=valor',"
        " intra?}, facere/omittere(nota)/reaperire {ordines, per?,"
        " nota?}, rubrica {rubrica} (versio + I), addere {ordines?}"
        " (sine: novi post photographiam per filtrum), promovere"
        " {ordo} (opus intra expeditionem), claudere {vis?}"
        " (recusatur dum ordines aperti). Recusatio ANTE scripturam,"
        " causae omnes.",
        ARG_EXPEDITIO,
        ARGUMENTORUM_NUMERUS(ARG_EXPEDITIO)));
    json_tabulatum_addere(instrumenta, _instrumentum(pn, "inventarium",
        "INVENTARIUM: tabula ordinum (membra) x lentium (columnae)."
        " Creatur per addere {genus: inventarium, titulus, datum:"
        " '{\"ordo_genus\":\"via\"}', intra}. Actus: tabula (ordines x"
        " lentes, + '-' '\xc2\xb7' ignota, 'n.a.' non applicabilis;"
        " pes = frons: ignotae per lentem), ordines (addere;"
        " praesentes renuntiantur, nihil novi = nihil scriptum), lens,"
        " cellae (valores tagati; provenientia actor/tempus/fons/per),"
        " removere (causa). Recusatio ANTE scripturam, causae omnes."
        " Manu aeque ac derivata: quod scriptum est servatur.",
        ARG_INVENTARIUM,
        ARGUMENTORUM_NUMERUS(ARG_INVENTARIUM)));
    redde instrumenta;
}

interior vacuum
_toolslist_tractare (
      Piscina* pn,
    JsonValor* id,
         FILE* effusio)
{
    JsonValor* resultatum = json_objectum_creare(pn);

    json_objectum_ponere(resultatum, "tools",
        _instrumenta_componere(pn));
    _respondere(effusio, tabellarius_responsum(pn, id,
        resultatum));
}

/* distantia editionis (Levenshtein) inter verba brevia - suggestio
 * clavis proximae; verba > LXIV octetis non comparantur (M) */
interior i32
_distantia_verborum (
    chorda a,
    chorda b)
{
    i32 prior[LXV];
    i32 currens[LXV];
    i32 i;
    i32 j;

    si (a.mensura > LXIV || b.mensura > LXIV)
    {
        redde (i32)M;
    }
    per (j = ZEPHYRUM; j <= b.mensura; j++)
    {
        prior[j] = j;
    }
    per (i = I; i <= a.mensura; i++)
    {
        currens[0] = i;
        per (j = I; j <= b.mensura; j++)
        {
            i32 substitutio = prior[j - I]
                + (a.datum[i - I] == b.datum[j - I] ? ZEPHYRUM : I);
            i32 deletio   = prior[j] + I;
            i32 insertio  = currens[j - I] + I;
            i32 minima      = substitutio < deletio
                ? substitutio : deletio;

            currens[j] = insertio < minima ? insertio : minima;
        }
        memcpy(prior, currens, (size_t)(b.mensura
            + I) * magnitudo(i32));
    }
    redde prior[b.mensura];
}

/* ARGUMENTA IGNOTA (01M37JYP2W): clavis quam schema instrumenti non
 * publicat RECUSATUR, nihil actum - olim tacite neglegebatur (agens
 * 'intr' pro 'intra' mittens nihil discebat; probatio addere {intra}
 * MORIBUS rubra erat, non recusatione). Causae OMNES simul; clavis
 * proxima suggeritur; argumenta nota enumerantur (recusatio docet).
 * Instrumentum ignotum hic non iudicatur - tractator suus respondet.
 * VERUM = recusatum. */
interior b32
_argumenta_ignota_recusare (
    Tabularium* t,
       Piscina* pn,
     JsonValor* id,
        chorda  titulus,
     JsonValor* argumenta,
          FILE* effusio)
{
                    JsonValor* instrumenta;
                    JsonValor* proprietates = NIHIL;
         JsonObjectumIterator  iter;
                       chorda  clavis;
                    JsonValor* valor;
            ChordaAedificator* causae;
            ChordaAedificator* aed;
                          i32  numerus = ZEPHYRUM;
                          i32  k;
                    character  caput[LXIV];

    si (argumenta == NIHIL || !json_est_objectum(argumenta))
    {
        redde FALSUM;
    }
    instrumenta = _instrumenta_componere(pn);
    per (k = ZEPHYRUM; k < json_tabulatum_numerus(instrumenta); k++)
    {
        JsonValor* instr = json_tabulatum_obtinere(instrumenta, k);

        si (chorda_aequalis(json_ad_chorda(
                json_objectum_capere(instr, "name")), titulus))
        {
            proprietates = json_objectum_capere(
                json_objectum_capere(instr, "inputSchema"),
                "properties");
            frange;
        }
    }
    si (proprietates == NIHIL)
    {
        redde FALSUM;
    }
    causae  = chorda_aedificator_creare(pn, DXII);
    iter    = json_objectum_iterator(argumenta);
    dum (json_objectum_iterator_proxima(&iter, &clavis, &valor))
    {
        JsonObjectumIterator  nota;
                      chorda  proxima;
                      chorda  nomen_notum;
                   JsonValor* valor_notus;
                         i32  optima = (i32)M;

        si (json_objectum_capere_chorda(proprietates, clavis) != NIHIL)
        {
            perge;
        }
        numerus++;
        proxima.mensura  = ZEPHYRUM;
        proxima.datum    = NIHIL;
        nota             = json_objectum_iterator(proprietates);
        dum (json_objectum_iterator_proxima(&nota, &nomen_notum,
                 &valor_notus))
        {
            i32 d = _distantia_verborum(clavis, nomen_notum);

            si (d < optima)
            {
                optima   = d;
                proxima  = nomen_notum;
            }
        }
        chorda_aedificator_appendere_literis(causae, "\n  - '");
        chorda_aedificator_appendere_chorda(causae, clavis);
        chorda_aedificator_appendere_literis(causae, "' ignotum");
        si (   proxima.mensura > ZEPHYRUM
            && optima <= (clavis.mensura > VI
                   ? clavis.mensura / III : II))
        {
            chorda_aedificator_appendere_literis(causae,
                " - fortasse '");
            chorda_aedificator_appendere_chorda(causae, proxima);
            chorda_aedificator_appendere_literis(causae, "'?");
        }
    }
    si (numerus == ZEPHYRUM)
    {
        redde FALSUM;
    }
    aed = chorda_aedificator_creare(pn, M);
    sprintf(caput, "argumenta RECUSATA (%d %s) - nihil actum:",
        (int)numerus, numerus == I ? "causa" : "causae");
    chorda_aedificator_appendere_literis(aed, caput);
    chorda_aedificator_appendere_chorda(aed,
        chorda_aedificator_finire(causae));
    chorda_aedificator_appendere_literis(aed, "\nARGUMENTA '");
    chorda_aedificator_appendere_chorda(aed, titulus);
    chorda_aedificator_appendere_literis(aed, "':");
    iter  = json_objectum_iterator(proprietates);
    k     = ZEPHYRUM;
    dum (json_objectum_iterator_proxima(&iter, &clavis, &valor))
    {
        chorda_aedificator_appendere_literis(aed,
            k == ZEPHYRUM ? " " : ", ");
        chorda_aedificator_appendere_chorda(aed, clavis);
        k++;
    }
    _textum_respondere(t, pn, effusio, id,
        chorda_aedificator_finire(aed), VERUM);
    redde VERUM;
}

/* seminatio idempotens (INTENTIO C decisio 2; semen v2 K2 Q9) */
interior vacuum
_seminare (
    Tabularium* t,
       Piscina* pn)
{
    i32 i;

    per (i = ZEPHYRUM; i < SEMINA_NUMERUS; i++)
    {
        chorda gd = gesta_genus_datum(t->mundus,
            SEMINA_GENERUM[i].titulus, pn);

        si (gd.mensura == ZEPHYRUM)
        {
            GestaEventum e;

            e.res_id         = NIHIL;
            e.genus_eventus  = "definitio-generis";
            e.datum          = SEMINA_GENERUM[i].datum;
            e.actor          = "machina";
            e.origo          = "seminatio";
            (vacuum)gesta_scribere(t->mundus, &e, NIHIL);
        }
    }
    /* semen v2: generibus TABULAE sine 'attributa' schema additur
     * (definitio currens + attributa -> emendatio integra).
     * SCOPUS: SEMINA_BOARD_NUMERUS - genera K3 (opus/actio/
     * processus) attributa tabulae NON accipiunt (E2-B2) */
    per (i = ZEPHYRUM; i < SEMINA_BOARD_NUMERUS; i++)
    {
        chorda gd = gesta_genus_datum(t->mundus,
            SEMINA_GENERUM[i].titulus, pn);
        JsonResultus r;

        si (gd.mensura == ZEPHYRUM)
        {
            perge;
        }
        r = json_legere(gd, pn);
        si (   !r.successus || !json_est_objectum(r.radix)
            || json_objectum_habet(r.radix, "attributa"))
        {
            perge;
        }
        {
            JsonResultus ra = json_legere_literis(ATTRIBUTA_V2,
                pn);
            GestaEventum e;

            si (!ra.successus)
            {
                perge;
            }
            json_objectum_ponere(r.radix, "attributa", ra.radix);
            e.res_id = NIHIL;
            e.genus_eventus = "emendatio-generis";
            e.datum = _litterae(pn, json_scribere(r.radix, pn));
            e.actor = "machina";
            e.origo = "seminatio";
            (vacuum)gesta_scribere(t->mundus, &e, NIHIL);
        }
    }
    /* semen v7: VERBA CANONICA in genus 'nexus' VIVUM (emendatio
     * integra ex definitione currenti, more seminis v2). VERSIO
     * MONOTONA custodit - vide commentum VERBA_CANONICA. Mundus
     * recens quoque hac via it (definitio, deinde emendatio): sic
     * semita emendationis omni cursu probationum exercetur. */
    {
        chorda gd = gesta_genus_datum(t->mundus, "nexus", pn);

        si (gd.mensura > ZEPHYRUM)
        {
            JsonResultus r = json_legere(gd, pn);

            si (r.successus && json_est_objectum(r.radix))
            {
                JsonValor* versio_valor = json_objectum_capere(
                    r.radix, "verba_versio");
                      s64 condita = (s64)ZEPHYRUM;

                si (   versio_valor != NIHIL
                    && json_est_integer(versio_valor))
                {
                    condita = json_ad_integer(versio_valor);
                }
                si (condita < (s64)VERBA_CANONICA_VERSIO)
                {
                    JsonResultus verba = json_legere_literis(
                        VERBA_CANONICA, pn);

                    si (verba.successus)
                    {
                        GestaEventum e;

                        json_objectum_ponere(r.radix,
                            "verba_canonica", verba.radix);
                        json_objectum_ponere(r.radix,
                            "verba_versio", json_integer_creare(pn,
                                (s64)VERBA_CANONICA_VERSIO));
                        e.res_id         = NIHIL;
                        e.genus_eventus  = "emendatio-generis";
                        e.datum          = _litterae(pn,
                            json_scribere(r.radix, pn));
                        e.actor = "machina";
                        e.origo = "seminatio";
                        (vacuum)gesta_scribere(t->mundus, &e,
                            NIHIL);
                    }
                }
            }
        }
    }
    /* semen v8: attributa operis DECLARATA (vide GENUS_OPERIS).
     * Quodque addendum solum si titulus eius abest; versio monotona
     * more seminis v7. */
    {
        chorda gd = gesta_genus_datum(t->mundus, GENUS_OPERIS, pn);

        si (gd.mensura > ZEPHYRUM)
        {
            JsonResultus r = json_legere(gd, pn);

            si (r.successus && json_est_objectum(r.radix))
            {
                JsonValor* versio_valor = json_objectum_capere(
                    r.radix, "attributa_versio");
                JsonValor* attributa = json_objectum_capere(
                    r.radix, "attributa");
                      s64 condita = (s64)ZEPHYRUM;

                si (   versio_valor != NIHIL
                    && json_est_integer(versio_valor))
                {
                    condita = json_ad_integer(versio_valor);
                }
                si (   condita < (s64)OPERIS_ATTRIBUTA_VERSIO
                    && attributa != NIHIL
                    && json_est_tabulatum(attributa))
                {
                    JsonResultus addenda = json_legere_literis(
                        OPERIS_ATTRIBUTA_ADDENDA, pn);

                    si (   addenda.successus
                        && json_est_tabulatum(addenda.radix))
                    {
                        GestaEventum e;
                                 i32 a;

                        per (a = ZEPHYRUM;
                             a < json_tabulatum_numerus(
                                     addenda.radix); a++)
                        {
                            JsonValor* novum =
                                json_tabulatum_obtinere(
                                    addenda.radix, a);
                            JsonValor* titulus_novi =
                                json_objectum_capere(novum,
                                    "titulus");
                                  b32 adest = FALSUM;
                                  i32 b;

                            per (b = ZEPHYRUM;
                                 b < json_tabulatum_numerus(
                                         attributa); b++)
                            {
                                JsonValor* vetus =
                                    json_objectum_capere(
                                        json_tabulatum_obtinere(
                                            attributa, b),
                                        "titulus");

                                si (   vetus        != NIHIL
                                    && titulus_novi != NIHIL
                                    && json_est_chorda(vetus)
                                    && json_est_chorda(titulus_novi)
                                    && chorda_aequalis(
                                           json_ad_chorda(vetus),
                                           json_ad_chorda(
                                               titulus_novi)))
                                {
                                    adest = VERUM;
                                }
                            }
                            si (!adest)
                            {
                                json_tabulatum_addere(attributa,
                                    novum);
                            }
                        }
                        json_objectum_ponere(r.radix,
                            "attributa_versio", json_integer_creare(
                                pn, (s64)OPERIS_ATTRIBUTA_VERSIO));
                        e.res_id         = NIHIL;
                        e.genus_eventus  = "emendatio-generis";
                        e.datum          = _litterae(pn,
                            json_scribere(r.radix, pn));
                        e.actor = "machina";
                        e.origo = "seminatio";
                        (vacuum)gesta_scribere(t->mundus, &e,
                            NIHIL);
                    }
                }
            }
        }
    }
    {
        chorda d = gesta_res_datum(t->mundus,
            "vocabularium-tagorum", pn);

        si (d.mensura == ZEPHYRUM)
        {
            GestaEventum e;

            e.res_id         = "vocabularium-tagorum";
            e.genus_eventus  = "creatio";
            e.datum          = VOCABULARIUM_TAGORUM;
            e.actor          = "machina";
            e.origo          = "seminatio";
            (vacuum)gesta_scribere(t->mundus, &e, NIHIL);
        }
    }
}

interior vacuum
_initialize_tractare (
    Tabularium* t,
       Piscina* pn,
     JsonValor* id,
     JsonValor* params,
          FILE* effusio)
{
    /* IDEMPOTENS (F0 forum): salutatio iterata responsum idem
     * reddit - daemon se praeinitiat, clientes per-petitionem
     * innoxie salutant (mutatio machinae unica spec-v2 par II) */
    si (!t->initiatum)
    {
        t->mundus = gesta_aperire(t->piscina, t->via_scrinii,
            t->via_annalium);
        si (t->mundus == NIHIL)
        {
            _respondere(effusio, tabellarius_errorem(pn, id,
                TABELLARIUS_ERROR_INTERNUS,
                "scrinium aperiri non potuit"));
            redde;
        }
        si (!gesta_plicare(t->mundus))
        {
            _respondere(effusio, tabellarius_errorem(pn, id,
                TABELLARIUS_ERROR_INTERNUS, "plicatura fracta"));
            redde;
        }
        _seminare(t, pn);
        _tabulam_scribere(t, pn);
        _entitates_reconciliare_omnes(t, pn);
        t->initiatum = VERUM;
    }
    {
        JsonValor* resultatum        = json_objectum_creare(pn);
        JsonValor* caps              = json_objectum_creare(pn);
        JsonValor* instrumenta_caps  = json_objectum_creare(pn);
        JsonValor* servus            = json_objectum_creare(pn);
        JsonValor* versio_v = params != NIHIL
            ? json_objectum_capere(params, "protocolVersion")
            : NIHIL;
        chorda versio = json_ad_chorda(versio_v);

        json_objectum_ponere(resultatum, "protocolVersion",
            versio.mensura > ZEPHYRUM
                ? json_chorda_creare(pn, versio)
                : json_chorda_creare_literis(pn,
                      TABULARII_PROTOCOLLUM_PINNATUM));
        json_objectum_ponere(caps, "tools", instrumenta_caps);
        json_objectum_ponere(resultatum, "capabilities", caps);
        json_objectum_ponere(servus, "name",
            json_chorda_creare_literis(pn, "tabularii"));
        /* versio = signum binarii (K2.1) - "quale binarium es?"
         * uno vocamine; "0" si vigilia tacet */
        json_objectum_ponere(servus, "version",
            json_chorda_creare_literis(pn,
                vigilia_signum_breve(t->vigilia)[ZEPHYRUM] != '\0'
                    ? vigilia_signum_breve(t->vigilia) : "0"));
        json_objectum_ponere(resultatum, "serverInfo", servus);
        /* salutatio lectoris (F4): cursor absens -> conditus ad
         * hwm (silentium primi conventus); retardatio > 0 ->
         * "NOVA" in instructionibus - nuntiatio mitis, non
         * pulsus: salutatio */
        {
            constans character* instructiones = TABULARII_DOCTRINA;
                           b32  exstat = FALSUM;
                           s64  lectum = _lectum_capere(t, &exstat);

            si (!exstat)
            {
                _lectum_ponere(t, _seq_maximum(t));
            }
            alioquin
            {
                s64 nova = _nova_numerare(t, lectum);

                si (nova > (s64)ZEPHYRUM)
                {
                    ChordaAedificator* aed =
                        chorda_aedificator_creare(pn, 8192);
                    character buf[TABULARII_NOVA_MAXIMA];

                    /* salutatio PRIMA: in fine abscindebatur (limes
                     * hospitis) et numquam legebatur - 01M32WHJ1Q */
                    sprintf(buf, "NOVA: %ld eventa ab ultima"
                        " lectione - acta {\"ab_lecto\":"
                        "\"verum\"} legenda.\n\n", (longus)nova);
                    chorda_aedificator_appendere_literis(aed,
                        buf);
                    chorda_aedificator_appendere_literis(aed,
                        TABULARII_DOCTRINA);
                    instructiones = _litterae(pn,
                        chorda_aedificator_finire(aed));
                }
            }
            json_objectum_ponere(resultatum, "instructions",
                json_chorda_creare_literis(pn, instructiones));
        }
        _respondere(effusio, tabellarius_responsum(pn, id,
            resultatum));
    }
}

interior b32
_methodus_est (
                chorda  methodus,
    constans character* titulus)
{
    redde _chorda_est(methodus, titulus);
}

interior vacuum
_toolscall_tractare (
    Tabularium* t,
       Piscina* pn,
     JsonValor* id,
     JsonValor* params,
          FILE* effusio)
{
       chorda  titulus;
    JsonValor* argumenta;

    si (params == NIHIL)
    {
        _respondere(effusio, tabellarius_errorem(pn, id,
            TABELLARIUS_ERROR_PARAMETRA_INVALIDA,
            "params desunt"));
        redde;
    }
    (vacuum)vigilia_inspicere(t->vigilia, pn);
    titulus    = json_ad_chorda(json_objectum_capere(params, "name"));
    argumenta  = json_objectum_capere(params, "arguments");
    si (_argumenta_ignota_recusare(t, pn, id, titulus, argumenta,
            effusio))
    {
        redde;
    }
    si (_chorda_est(titulus, "addere"))
    {
        _tab_addere(t, pn, id, argumenta, effusio);
    }
    alioquin si (_chorda_est(titulus, "gerere"))
    {
        _tab_gerere(t, pn, id, argumenta, effusio);
    }
    alioquin si (_chorda_est(titulus, "quaerere"))
    {
        _tab_quaerere(t, pn, id, argumenta, effusio);
    }
    alioquin si (_chorda_est(titulus, "res"))
    {
        _tab_res(t, pn, id, argumenta, effusio);
    }
    alioquin si (_chorda_est(titulus, "census"))
    {
        _tab_census(t, pn, argumenta, id, effusio);
    }
    alioquin si (_chorda_est(titulus, "acta"))
    {
        _tab_acta(t, pn, argumenta, id, effusio);
    }
    alioquin si (_chorda_est(titulus, "parata"))
    {
        _tab_parata(t, pn, argumenta, id, effusio);
    }
    alioquin si (_chorda_est(titulus, "mappa"))
    {
        _tab_mappa(t, pn, argumenta, id, effusio);
    }
    alioquin si (_chorda_est(titulus, "legere"))
    {
        _tab_legere(t, pn, argumenta, id, effusio);
    }
    alioquin si (_chorda_est(titulus, "tacere"))
    {
        _tab_tacere(t, pn, id, argumenta, effusio);
    }
    alioquin si (_chorda_est(titulus, "renovare"))
    {
        _tab_renovare(t, pn, id, effusio);
    }
    alioquin si (_chorda_est(titulus, "agere"))
    {
        _tab_agere(t, pn, id, argumenta, effusio);
    }
    alioquin si (_chorda_est(titulus, "inventarium"))
    {
        _tab_inventarium(t, pn, id, argumenta, effusio);
    }
    alioquin si (_chorda_est(titulus, "expeditio"))
    {
        _tab_expeditio(t, pn, id, argumenta, effusio);
    }
    alioquin si (_chorda_est(titulus, "ramus"))
    {
        _tab_ramus(t, pn, id, argumenta, effusio);
    }
    alioquin
    {
        _respondere(effusio, tabellarius_errorem(pn, id,
            TABELLARIUS_ERROR_PARAMETRA_INVALIDA,
            "instrumentum ignotum"));
    }
}

b32
tabularium_tractare (
    Tabularium* t,
       Piscina* pn,
        chorda  corpus,
          FILE* effusio)
{
    TabellariusNuntius n;

    si (t == NIHIL || pn == NIHIL)
    {
        redde FALSUM;
    }
    n = tabellarius_nuntium_legere(corpus, pn);
    si (n.genus == TABELLARIUS_PRAVUM)
    {
        si (n.radix == NIHIL)
        {
            _respondere(effusio, tabellarius_errorem(pn, NIHIL,
                TABELLARIUS_ERROR_ANALYSIS, "analysis fracta"));
        }
        alioquin
        {
            _respondere(effusio, tabellarius_errorem(pn, n.id,
                TABELLARIUS_ERROR_PETITIO_INVALIDA,
                "petitio invalida"));
        }
        redde VERUM;
    }
    si (n.genus == TABELLARIUS_RESPONSUM)
    {
        redde VERUM;   /* numquam petimus */
    }
    si (n.genus == TABELLARIUS_PETITIO)
    {
        si (_methodus_est(n.methodus, "initialize"))
        {
            _initialize_tractare(t, pn, n.id, n.params, effusio);
        }
        alioquin si (_methodus_est(n.methodus, "ping"))
        {
            _respondere(effusio, tabellarius_responsum(pn, n.id,
                json_objectum_creare(pn)));
        }
        alioquin si (!t->initiatum)
        {
            _respondere(effusio, tabellarius_errorem(pn, n.id,
                TABELLARIUS_ERROR_NONDUM_INITIATUM,
                "nondum initiatum"));
        }
        alioquin si (_methodus_est(n.methodus, "tools/list"))
        {
            _toolslist_tractare(pn, n.id, effusio);
        }
        alioquin si (_methodus_est(n.methodus, "tools/call"))
        {
            _toolscall_tractare(t, pn, n.id, n.params, effusio);
        }
        alioquin
        {
            _respondere(effusio, tabellarius_errorem(pn, n.id,
                TABELLARIUS_ERROR_METHODUS_IGNOTA,
                "methodus ignota"));
        }
        redde VERUM;
    }
    /* nuntiationes tacite omissae */
    redde VERUM;
}

Tabularium*
tabularium_creare (
                            Piscina* piscina,
    constans TabulariumConfiguratio* cfg)
{
    Tabularium* t;

    si (   piscina           == NIHIL || cfg == NIHIL
        || cfg->via_scrinii  == NIHIL
        || cfg->via_annalium == NIHIL)
    {
        redde NIHIL;
    }
    t = (Tabularium*)piscina_allocare_ordinatum(piscina,
        (memoriae_index)magnitudo(Tabularium),
        (memoriae_index)magnitudo(vacuum*));
    si (t == NIHIL)
    {
        redde NIHIL;
    }
    memset(t, ZEPHYRUM, magnitudo(Tabularium));
    t->piscina = piscina;
    t->radix = cfg->radix != NIHIL
        ? _litterae(piscina, _ch(cfg->radix)) : "";
    t->via_scrinii   = _litterae(piscina, _ch(cfg->via_scrinii));
    t->via_annalium  = _litterae(piscina, _ch(cfg->via_annalium));
    t->via_nexus = cfg->via_nexus != NIHIL
        ? _litterae(piscina, _ch(cfg->via_nexus)) : NIHIL;
    t->via_identitatum = cfg->via_identitatum != NIHIL
        ? _litterae(piscina, _ch(cfg->via_identitatum)) : NIHIL;
    t->via_citationum = cfg->via_citationum != NIHIL
        ? _litterae(piscina, _ch(cfg->via_citationum)) : NIHIL;
    t->via_tabulae = cfg->via_tabulae != NIHIL
        ? _litterae(piscina, _ch(cfg->via_tabulae)) : NIHIL;
    t->via_entitatum = cfg->via_entitatum != NIHIL
        ? _litterae(piscina, _ch(cfg->via_entitatum)) : NIHIL;
    /* vigilia (lib/vigilia): configuratio manca = quieta */
    {
        VigiliaConfiguratio vc;

        vc.signum         = cfg->signum;
        vc.via_binarii    = cfg->via_binarii;
        vc.via_manifesti  = cfg->via_manifesti;
        t->vigilia        = vigilia_creare(piscina, &vc);
    }
    /* renovatio sui (renovandum/parata memset-zephyrata) */
    t->via_renovatoris = cfg->via_renovatoris != NIHIL
        ? _litterae(piscina, _ch(cfg->via_renovatoris)) : NIHIL;
    t->renovatio_exitus = cfg->renovatio_exitus;
    redde t;
}

integer
tabularium_currere (
    constans TabulariumConfiguratio* cfg,
                               FILE* intra,
                               FILE* extra)
{
    Piscina* piscina = piscina_generare_dynamicum("tabularium",
        268435456);
    Tabularium* t;
       integer  exitus = I;

    si (piscina == NIHIL)
    {
        redde I;
    }
    t = tabularium_creare(piscina, cfg);
    si (t == NIHIL)
    {
        piscina_destruere(piscina);
        redde I;
    }
    /* introitus SINE bufferis (exemplar legati): exec sui
     * (renovare) octetos in buffro FILE* userspace perderet -
     * octeti in fistula NUCLEI exec supersunt, lecti in buffrum
     * stdio non. Petitiones MCP parvae - pretium nullius momenti. */
    (vacuum)setvbuf(intra, NIHIL, _IONBF, ZEPHYRUM);
    si (cfg->renatus)
    {
        /* exec sui perfectus: cliens initialize NON remittit -
         * initium synthetica sponte; defectus = initiatum FALSUM,
         * errores honesti, reconnect sanat */
        si (tabularium_se_initiare(t))
        {
            fprintf(stderr, "tabularium: renatus (signum %s)\n",
                vigilia_signum_breve(t->vigilia));
        }
        alioquin
        {
            fprintf(stderr, "tabularium: renatus fractus\n");
        }
    }
    per (;;)
    {
        Piscina* pn = piscina_generare_dynamicum(
            "tabularium_nuntius", LXIV * 1024);
           b32 finitus = FALSUM;
        chorda corpus;

        si (pn == NIHIL)
        {
            frange;
        }
        corpus = tabellarius_lineam_legere(intra, pn, &finitus);
        si (finitus)
        {
            piscina_destruere(pn);
            exitus = ZEPHYRUM;   /* cliens claudit = ordinatus */
            frange;
        }
        (vacuum)tabularium_tractare(t, pn, corpus, extra);
        piscina_destruere(pn);
        si (t->renovandum)
        {
            /* responsum effusum, piscina nuntii destructa -
             * punctum tutum: fimus launcher (aedificatio iam
             * probata), binarium recens exsequitur. PID eadem,
             * fistulae manent; -renatus = initium sine
             * initialize. */
            constans character* argumenta[IV];

            argumenta[ZEPHYRUM]  = t->via_renovatoris_parata;
            argumenta[I]         = "-mcp";
            argumenta[II]        = "-renatus";
            argumenta[III]       = NIHIL;
            (vacuum)fflush(extra);
            (vacuum)processus_transformare(argumenta);
            /* huc solum defectu exec - vivere pergimus, stali */
            fprintf(stderr, "tabularium: transformatio fracta"
                " (%s)\n", argumenta[ZEPHYRUM] != NIHIL
                    ? argumenta[ZEPHYRUM] : "?");
            t->renovandum = FALSUM;
        }
    }
    si (t->mundus != NIHIL)
    {
        gesta_claudere(t->mundus);
    }
    piscina_destruere(piscina);
    redde exitus;
}

constans character*
tabularium_nexum_praeiudicare (
    Tabularium* t,
       Piscina* pn,
        chorda  res,
        chorda  verbum,
        chorda  alterum)
{
    chorda ramus_nullus;

    ramus_nullus.mensura  = ZEPHYRUM;
    ramus_nullus.datum    = NIHIL;
    si (t == NIHIL)
    {
        redde "tabularium non apertum";
    }
    redde _nexum_praeiudicare(t, pn, res, ramus_nullus, verbum,
        alterum);
}

constans character*
tabularium_statum_praeiudicare (
    Tabularium* t,
       Piscina* pn,
        chorda  res,
        chorda  novus,
           b32  vis)
{
    JsonValor* argumenta = json_objectum_creare(pn);
       chorda  ramus_nullus;

    ramus_nullus.mensura  = ZEPHYRUM;
    ramus_nullus.datum    = NIHIL;
    si (t == NIHIL)
    {
        redde "tabularium non apertum";
    }
    json_objectum_ponere(argumenta, "novus",
        json_chorda_creare(pn, novus));
    si (vis)
    {
        json_objectum_ponere(argumenta, "vis",
            json_chorda_creare_literis(pn, "verum"));
    }
    redde _statum_praeiudicare(t, pn, res, ramus_nullus,
        _ch("status"), argumenta);
}

vacuum
tabularium_claudere (
    Tabularium* t)
{
    si (t != NIHIL && t->mundus != NIHIL)
    {
        gesta_claudere(t->mundus);
        t->mundus = NIHIL;
    }
}

/* initiatio synthetica per tractare - machina intacta manet
 * (responsum in tmpfile captum; "result" in primis bytes = bene).
 * Communis daemoni (praeinitiatio) et renatui stdio. */
b32
tabularium_se_initiare (
    Tabularium* t)
{
    Piscina* pn;
    FILE* effusio;
    b32 bene = FALSUM;

    si (t == NIHIL)
    {
        redde FALSUM;
    }
    pn = piscina_generare_dynamicum("tabularium_init",
        LXIV * 1024);
    si (pn == NIHIL)
    {
        redde FALSUM;
    }
    effusio = tmpfile();
    si (effusio != NIHIL)
    {
        character linea[DXII];
           chorda corpus = chorda_ex_literis(
               "{\"jsonrpc\":\"2.0\",\"id\":0,\"method\":"
               "\"initialize\",\"params\":{}}", pn);

        (vacuum)tabularium_tractare(t, pn, corpus, effusio);
        rewind(effusio);
        si (   fgets(linea, (integer)magnitudo(linea), effusio)
            != NIHIL && strstr(linea, "\"result\"") != NIHIL)
        {
            bene = VERUM;
        }
        fclose(effusio);
    }
    piscina_destruere(pn);
    redde bene;
}

b32
tabularium_renovandum (
    constans Tabularium* t)
{
    redde (t != NIHIL && t->renovandum) ? VERUM : FALSUM;
}
