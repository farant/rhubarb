/* communio_applicatio.h - latus applicationis communionis
 * (communio-applicatio-plan; communio-spec IX)
 *
 * Quod omnis applicatio communicans circa clientem communionis
 * (communio_cliens.h) agit, semel: tessera ex filo (0600), cliens
 * incipit et renovatur, tessera recusata (401: revocatus) -> desinit,
 * filum delet, mutata; index apparatuum spatii (GET
 * /communio/apparatus) in praesentia "communio/apparatus" servatur ut
 * attributiones ("Amanda · iPhone") etiam sine rete respondeant;
 * inscriptio (CommunioInscriptio). Applicatio se per FORMAS describit
 * (thema, clavis, textus notificationum, mora quietis) et per UNCOS
 * (mutata, res actorum, replicae, tactus) - nihil hic de picturis.
 *
 * Partes: nucleus (vita clientis, revocatio, index, inscriptio);
 * pulsus (inscriptio, eventus, statim) et tactus; fenestra tergi
 * (excitatio in tergo).
 *
 * Nullus status globalis: plura exempla in processu uno licent.
 *
 * CLAUDERE EX UNCO: unci mutata et tactus bibliothecam claudere
 * possunt (communio_applicationem_claudere) - post clausuram nullus
 * uncus, nulla hora. Unci res_actorum et replicae INTERROGATIONES
 * sunt: numquam claudant. Memoria (piscina, reactor) intra uncum
 * numquam destruatur, et piscina horas reactoris pendentes superet.
 * INCIPERE / EXCITARE EX UNCO licet: intra adventum actorum cliens
 * non renovatur (iam vivit; cyclum suum ipse continuat) - inscriptio
 * et index tamen inspiciuntur. */
#ifndef COMMUNIO_APPLICATIO_H
#define COMMUNIO_APPLICATIO_H
/* <aedilis corpus="lib/communio_applicatio.c"/> */

#include "latina.h"
#include "piscina.h"
#include "chorda.h"
#include "xar.h"
#include "reactor.h"
#include "volumen.h"
#include "veredarius.h"
#include "communio_cliens.h"
#include "testa_cursus.h"

/* limites formarum (pulsus C10) */
#define COMMUNIO_APPLICATIO_THEMA_MAXIMA  CXXVIII
#define COMMUNIO_APPLICATIO_TEXTUS_MAXIMUS CCLVI
#define COMMUNIO_APPLICATIO_MORA_MAXIMA   MMMDC

/* inscripta aut non, index apparatuum, acta advecta, gradus
 * inscriptionis: aliquid mutatum quod applicatio monstrat */
nomen vacuum (*CommunioApplicatioMutata)(vacuum* ctx);

/* acta propria a servo accepta -> ids rerum applicationis quas tangunt
 * (Xar de chorda in p; NIHIL aut vacuum = nullae: nullus eventus).
 * Bibliotheca eventum "<replica propria>:<id>" nuntiat (C ad summum
 * per eventum). */
nomen Xar* (*CommunioApplicatioRes)(
                   vacuum* ctx,
    constans VolumenActum* acta,
                      i32  numerus,
                  Piscina* p);

/* replicae alienae quarum data applicatio monstrat (Xar de chorda in
 * p). Post omnem adventum: si qua in indice servato deest, index
 * iterum petitur (apparatus novus). */
nomen Xar* (*CommunioApplicatioReplicae)(
     vacuum* ctx,
    Piscina* p);

/* tactus notificationis: bibliotheca exspectat, applicatio aperit.
 * res = Xar de chorda "<replica>:<id>" aut NIHIL.
 *   PRIMUS     res: aperi SOLUM si omnes notae (aliter FALSUM, nihil
 *              mutatum); res NIHIL: summarium
 *   EXSPECTANS res NIHIL: summarium cum linea "onerans"
 *   ITERUM     post adventum: ut PRIMUS, et solum si summarium adhuc
 *              monstratur
 *   ULTIMUS    mora transacta: lineam tolle, aperi notas, aliter
 *              summarium
 *   FINIS      res NIHIL: exspectatio finita sine ULTIMO - lineam tolle
 * VERUM = apertum. Post ULTIMUM nulla vocatio eiusdem tactus (etiam si
 * uncus in eo claudit). 'res' valet donec uncus redit AUT bibliothecam
 * claudit: post clausuram ex unco ne legatur. */
nomen enumeratio {
    COMMUNIO_TACTUS_PRIMUS = ZEPHYRUM,
    COMMUNIO_TACTUS_EXSPECTANS,
    COMMUNIO_TACTUS_ITERUM,
    COMMUNIO_TACTUS_ULTIMUS,
    COMMUNIO_TACTUS_FINIS
} CommunioTactusModus;

nomen b32 (*CommunioApplicatioTactus)(
                 vacuum* ctx,
           constans Xar* res,
    CommunioTactusModus  modus);

/* Chordae in aperiendo COPIANTUR (vocans eas statim delere potest);
 * NIHIL = "". Unci NIHIL = applicatio id non agit. */
nomen structura {
           constans character* thema;    /* <= CXXVIII octeti */
           constans character* clavis;   /* <= CXXVIII */
           constans character* unus;     /* <= CCLVI */
           constans character* plures;   /* <= CCLVI */
                          i32  mora_s;   /* quies; 0..MMMDC */
     CommunioApplicatioMutata  mutata;
        CommunioApplicatioRes  res_actorum;
   CommunioApplicatioReplicae  replicae;
     CommunioApplicatioTactus  tactus;
                       vacuum* ctx;
} CommunioApplicatioFormae;

nomen structura CommunioApplicatio CommunioApplicatio;

/* NIHIL si argumentum NIHIL aut limes formarum excessus. Nihil petit
 * donec incipere. */
CommunioApplicatio*
communio_applicationem_aperire (
                              Piscina* piscina,
                              Reactor* reactor,
                           Veredarius* veredarius,
                              Volumen* volumen,
                   constans character* via_tesserae,
                   constans character* basis,
    constans CommunioApplicatioFormae* formae);

/* tessera valida in filo et a servo non recusata (inscriptio pendens:
 * FALSUM) */
b32
communio_applicatio_inscripta (
    constans CommunioApplicatio* ca);

/* cliens incipit (si tessera; aliter nihil) et index apparatuum
 * petitur; post recusationem et tesseram novam: cliens novus */
vacuum
communio_applicatio_incipere (
    CommunioApplicatio* ca);

/* resumptio (applicatio redit, rete redit): inscriptio pendens statim
 * inspicit; petitiones clientis in itinere (fortasse post somnum
 * mortuae) abrumpuntur et statim iterum incipiunt; index petitur */
vacuum
communio_applicatio_excitare (
    CommunioApplicatio* ca);

/* "Persona · Titulus" apparatus replicae (ex indice servato); "" si
 * ignota */
chorda
communio_applicatio_auctor (
    constans CommunioApplicatio* ca,
                         chorda  replica,
                        Piscina* p);

/* persona huius apparatus ("Amanda"); "" si ignota */
chorda
communio_applicatio_persona (
    constans CommunioApplicatio* ca,
                        Piscina* p);

/* mora tractionis in secundis (probationes: 0) */
vacuum
communio_applicatio_moram_ponere (
    CommunioApplicatio* ca,
                   i32  secundae);

/* status clientis (ZEPHYRUM si nullus) - lectio sola. 'recusata' VERUM
 * etiam si 401 ab indice apparatuum venit (non a cliente ipso). */
CommunioStatus
communio_applicatio_status (
    constans CommunioApplicatio* ca);

/* petitiones abrumpit, tesseram e memoria delet; inscriptio pendens
 * RELINQUITUR (filum et entrium manent: applicatio proxima resumit).
 * Post clausuram nullus uncus vocatur. */
vacuum
communio_applicationem_claudere (
    CommunioApplicatio* ca);


/* ==================================================
 * inscriptio (CommunioInscriptio)
 * ================================================== */

/* incipit (prior non inscripta abicitur); FALSUM si iam inscripta aut
 * argumenta mala. Inscripta -> cliens incipit, mutata. */
b32
communio_applicatio_inscriptionem_incipere (
     CommunioApplicatio* ca,
                 chorda  epistula,
     constans character* titulus);

/* FALSUM (sine petitione) si codex malus aut nulla inscriptio */
b32
communio_applicatio_codicem_dare (
    CommunioApplicatio* ca,
                chorda  codex);

/* -1 nulla; aliter InscriptioGradus */
s32
communio_applicatio_inscriptionis_gradus (
    constans CommunioApplicatio* ca);

/* epistula ad quam codex missus est, dum inscriptio exspectat - in
 * memoria sola; "" post resumptionem, abiectionem, inscriptionem */
chorda
communio_applicatio_epistula_missa (
    constans CommunioApplicatio* ca,
                        Piscina* p);

vacuum
communio_applicatio_inscriptionem_abicere (
    CommunioApplicatio* ca);

/* pendens in volumine resumitur; VERUM si resumpta */
b32
communio_applicatio_inscriptionem_resumere (
    CommunioApplicatio* ca);

/* probationes: mora inspectionis et vita (ms; 0 = ordinaria) */
vacuum
communio_applicatio_inscriptionis_ponere (
    CommunioApplicatio* ca,
                   i32  mora_ms,
                   i32  vita_ms);


/* ==================================================
 * pulsus (T2): notificationes
 *
 * Acta propria a servo accepta -> uncus res_actorum -> eventus
 * formae.clavis cum rebus "<replica>:<id>", formae.mora_s, textibus
 * formae.unus / formae.plures - SEMPER cum inscripta, etiam sine
 * permissione in hoc apparatu (notificatio aliis est).
 * ================================================== */

/* testa pulsum praebet (iOS): permissio petitur nunc si inscripta, aut
 * statim post inscriptionem - numquam ante; semel per exemplum.
 * Tessera apparatus -> communio_cliens_pulsum_inscribere(.., ambitus
 * testae (ordinarie "productio"), formae.thema), et iterum cum cliens
 * novus (post revocationem). a NIHIL aut a->pulsum_petere NIHIL
 * (macOS, Android): nihil. Etiam excitationem testae inscribit (infra)
 * si a->excitationem_ponere adest. */
vacuum
communio_applicatio_pulsum_parare (
       CommunioApplicatio* ca,
    constans TestaAmbitus* a);

/* "Notify now": eventus statim cum re propria 'id' (NIHIL = sine re:
 * servus fasciculum pendentem statim mittit, aut nihil). FALSUM si non
 * inscripta aut cliens nondum. */
b32
communio_applicatio_pulsum_statim (
     CommunioApplicatio* ca,
     constans character* id);

/* notificatio pressa (tactus testae, post pulsum_parare) cuius clavis
 * = formae.clavis: uncus tactus per modos supra. Res ignotae ->
 * EXSPECTANS, communio excitatur, ITERUM post omnem adventum; mora
 * transacta (ordinarie XV s) -> ULTIMUS. Probationes: mora in ms
 * (0 = ordinaria). */
vacuum
communio_applicatio_tactus_moram_ponere (
    CommunioApplicatio* ca,
                   i32  ms);


/* ==================================================
 * excitatio in tergo (T3; tergum-spec III.4)
 *
 * pulsum_parare etiam excitationem testae inscribit (a->
 * excitationem_ponere; NIHIL in macOS, Android). Pulsus advenit:
 * corpus malum aut clavis non formae.clavis -> NIHIL; clausa, cliens
 * recusatus aut nullus -> DEFECTUS; aliter recepta et tractiones_vacuae
 * notantur, mora 0, renovare; cum tractiones_vacuae notatas transeunt
 * (assecuta) -> NOVA si recepta crevit, aliter NIHIL. Terminus (XX s)
 * -> DEFECTUS. Pulsus propinqui (IV ad summum) fenestram communicant:
 * posterior iterum notat et renovat; omnes simul finiuntur. Mora
 * semper restituitur: posita (moram_ponere) aut
 * COMMUNIO_MORA_ORDINARIA - numquam 0 nisi posita.
 *
 * Tessera recusata (401) et clausura fenestram apertam statim finiunt
 * (DEFECTUS) et exspectationem tactus (uncus FINIS).
 * ================================================== */

/* probationes: terminus fenestrae in ms (0 = ordinarius, XX s) */
vacuum
communio_applicatio_excitationis_terminum_ponere (
    CommunioApplicatio* ca,
                   i32  ms);

#endif /* COMMUNIO_APPLICATIO_H */
