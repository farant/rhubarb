/* incola_vita.h - VITA INCOLARUM in vico: quis ibi habitet, quo eat, ubi
 * stet et cum quo loquatur
 *
 * Nihil pingitur (vide incola_vita_pictura.h) nec oppidum ullum noscitur:
 * vocans vias ut rete dat, in unitatibus mundi. Semen idem, homines iidem.
 *
 * LEGES:
 *   - In dextra viae quisque it; stanti et personae cedit; si locus
 *     deest, exspectat, deinde alia via abit.
 *   - Bini obvii in via satis lata interdum consistunt et loquuntur;
 *     item bini in stationibus paribus.
 *   - Raedarius ad portam manet et interdum bucinam canit; puer diarius
 *     in area versatur.
 *   - Pistor inter furnum et mensam alternat. Qui manus vacuas habet
 *     interdum e ianua cum situla ad puteum aut cum corbe ad mensam
 *     it, onustus ad ianuam redit.
 *   - Ubi ferraria est, faber vicum auget (ultimus incolarum): inter
 *     fornacem et incudem alternat, interdum ambulatum it.
 *   - Persona propinqua aspicitur: caput, et stanti corpus, ad eam
 *     vertitur.
 *
 * USUS:
 *   v = incola_vitam_creare(piscina, &rete, semen, XX);
 *   quoque quadro: incola_vitam_agere(v, dt, &spectator);
 *   v->incolae[k].x, .angulus, .cyclus, .tempus ...
 */
#ifndef INCOLA_VITA_H
#define INCOLA_VITA_H

/* <aedilis corpus="lib/incola_vita.c"/> */

#include "latina.h"
#include "incola.h"
#include "incola_motus.h"
#include "piscina.h"
#include "sors.h"

#define INCOLA_VITA_MAXIMI      XL
#define INCOLA_VITAE_VIA        CC      /* loci viae unius */
#define INCOLA_VITAE_RADIUS     0.45f   /* corporis */
#define INCOLA_VITAE_ANGUSTUM   1.3f    /* angustius: non ambulatur */


/* ==================================================
 * Rete viarum
 * ================================================== */

enumeratio {
    VITA_STATIO_AREA = 0,
    VITA_STATIO_IANUA,
    VITA_STATIO_ECCLESIA,
    VITA_STATIO_SPECULA,
    VITA_STATIO_PUTEUS,
    VITA_STATIO_PORTA
};

/* quid in statione agatur; statio operis non otiantibus patet */
enumeratio {
    VITA_OPUS_NULLUM = 0,
    VITA_OPUS_HAURIT,
    VITA_OPUS_COQUIT,
    VITA_OPUS_VENDIT,
    VITA_OPUS_EMIT,
    VITA_OPUS_CALEFACIT,    /* ferrum in igne */
    VITA_OPUS_TUNDIT
};

/* itinera eius: vicini[primus .. primus + numerus - I] */
nomen structura {
    f32 x;
    f32 y;
    f32 z;
    f32 latitudo;    /* libera trans viam */
    s32 primus;
    s32 numerus;
} VitaPunctum;

nomen structura {
    s32 a;
    s32 b;
    f32 longitudo;
    f32 latitudo;    /* angustissima */
} VitaIter;

nomen structura {
    f32 x;
    f32 y;
    f32 z;
    f32 d_x;         /* quo spectet, longitudo I */
    f32 d_z;
    s32 genus;       /* VITA_STATIO_* */
    s32 punctum;
    s32 par;         /* socii index; -I: solus */
    s32 opus;        /* VITA_OPUS_* */
} VitaStatio;

nomen structura {
            s32  punctorum;
    VitaPunctum* puncta;
            s32  iterum;
       VitaIter* itinera;
            s32* vicini;
            s32  stationum;
     VitaStatio* stationes;
} VitaRete;


/* ==================================================
 * Incolae
 * ================================================== */

enumeratio {
    VITA_MUNUS_VAGUS = 0,
    VITA_MUNUS_RAEDARIUS,
    VITA_MUNUS_DIARIUS,
    VITA_MUNUS_PISTOR,
    VITA_MUNUS_FABER
};

/* cycli fabri, qui aliud corpus habet (incola_faber.h): post opera
 * incolarum */
#define VITA_CYCLUS_CALEFACIT  ((s32)INCOLAE_CYCLUS_OPUS_PRIMUM \
    + (s32)INCOLAE_OPERUM)
#define VITA_CYCLUS_TUNDIT     (VITA_CYCLUS_CALEFACIT + 1)

enumeratio {
    VITA_STAT = 0,
    VITA_AMBULAT,
    VITA_LOQUITUR,
    VITA_CANIT,
    VITA_OPERATUR
};

enumeratio {
    VITA_MANDATUM_NULLUM = 0,
    VITA_MANDATUM_AQUA,
    VITA_MANDATUM_PANIS
};

/* partes mandati */
enumeratio {
    VITA_GRADUS_AD_IANUAM = 0,    /* unde vas sumit */
    VITA_GRADUS_AD_OPUS,
    VITA_GRADUS_DOMUM
};

/* locus viae, et quantum a medio recedi liceat */
nomen structura {
    f32 x;
    f32 y;
    f32 z;
    f32 spatium;
    s32 punctum;    /* -I: statio aut locus liber */
} VitaLocus;

nomen structura {
    IncolaePraescriptum praescriptum;
                    s32 munus;
                    s32 status;

    /* quod pingitur */
                    f32 x;
                    f32 y;
                    f32 z;
                    f32 angulus;          /* frons +z ad (sin, cos) */
                    f32 caput;            /* ad laevam +, radiani */
                    s32 cyclus;           /* INCOLAE_CYCLUS_* */
                    s32 cyclus_prior;
                    f32 tempus;
                    f32 tempus_prior;
                    f32 mixtio;           /* I: cyclus solus */

    /* iter */
                    f32 celeritas;
                    f32 cadentia;         /* cycli in secunda gressus */
              VitaLocus via[INCOLA_VITAE_VIA];
                    s32 viae;             /* loci in via */
                    s32 locus;            /* proxime relictus */
                    f32 progressus;       /* ab eo, unitates */
                    f32 latus;            /* a medio ad dextram */
                    f32 velox;            /* celeritas vera */
                    f32 latus_velox;      /* ad dextram, in secunda */
                    f32 petitum;          /* latus quod tenere vult */
                    s32 transit;          /* quem premere liceat; -I */
                    f32 haesitat;         /* donec iterum procedat */
                    b32 integra;          /* via ad finem pervenit */
                    s32 punctum;          /* ultimum tactum */
                    s32 statio;           /* petita aut occupata; -I */

    /* opera */
                    b32 operarius;        /* manus vacuae */
                    s32 mandatum;         /* VITA_MANDATUM_* */
                    s32 gradus;           /* VITA_GRADUS_* */
                    b32 perfecta;         /* pars mandati */
                    s32 res;              /* INCOLAE_INSTRUMENTUM_* */
                    f32 funis;            /* haurientis: quantum situla
                                           * putei infra locum suum sit,
                                           * unitates */

    /* mores */
                    s32 socius;           /* -I: nullus */
                    b32 dicit;
                    f32 vices;            /* donec alter dicat */
                    f32 mora;
                    f32 taciturnus;       /* donec iterum loqui velit */
                    f32 patientia;        /* quamdiu impeditus */
} VitaIncola;

/* persona ludi; adest FALSUM: nemo */
nomen structura {
    b32 adest;
    f32 x;
    f32 y;
    f32 z;
} VitaSpectator;

nomen structura {
       VitaRete  rete;
            s32  incolarum;
     VitaIncola* incolae;
            s32* occupatae;    /* stationis incola; -I vacua */
            f32* distantiae;
            s32* sequentes;
            s32* ordo;
            s32  clausum;      /* punctum vitandum; -I nullum */
            f32  personae_x;   /* gradu priore */
            f32  personae_z;
            f32  personae_velox;    /* lenita */
           Sors  sors;
    /* corpora aliena (viatores) quibus vicani cedunt; vocantis */
    constans VitaSpectator* hospites;
                       s32  hospitum;
} IncolaVita;

/*
 * incola_vitam_creare
 *
 * @rete: series eius vivant quamdiu vita
 * @numerus: ultra INCOLA_VITA_MAXIMI cogitur; faber, si ferraria est,
 *           super numerum accedit (v->incolarum)
 *
 * Redde: NIHIL si argumentum NIHIL, rete vacuum aut fractum, aut
 *        memoria deficit
 */
IncolaVita*
incola_vitam_creare (
              Piscina* piscina,
    constans VitaRete* rete,
                  i32  semen,
                  s32  numerus);

/* @dt: secundae; ultra 0.1 cogitur */
vacuum
incola_vitam_agere (
                IncolaVita* v,
                       f32  dt,
    constans VitaSpectator* spectator);

/* @hospites vivant quamdiu vita; vocans loca eorum quoque quadro mutat.
 * Qui via clausa diu haeret, hospitem ut vicanum praeterit */
vacuum
incola_vitae_hospites_dare (
                IncolaVita* v,
    constans VitaSpectator* hospites,
                       s32  numerus);

/* quis @index-tus huius vici sit: ordo ex semine, pauci noti primi */
vacuum
incola_vitae_praescriptum (
                    i32  semen,
                    s32  index,
    IncolaePraescriptum* p,
                    s32* munus);

/* ars eiusdem: "raedarius", "pistor" ...; "corvus" sine arte.
 * Tituli oppidanorum: incola_oppidanus */
constans character*
incola_vitae_ars (
    i32 semen,
    s32 index);

/* primus, numerus, vicini, longitudines, latitudines itinerum ex
 * punctis et finibus itinerum computare; @r->vicini locum II * iterum
 * habeat */
vacuum
incola_vitae_rete_nectere (
    VitaRete* r);

/* vicus parvus fictus in plano, circa originem: specimini et
 * probationibus. FALSUM: memoria deficit */
b32
incola_vitae_exemplar (
     Piscina* piscina,
    VitaRete* r);

#endif /* INCOLA_VITA_H */
