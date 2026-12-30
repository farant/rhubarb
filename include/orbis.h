/*
 * orbis.h - STRATA LATA mundi generati (project-specs/orbis-spec.md)
 *
 * ADUMBRATIO gradus I: elevatio (quantum terra hic tollitur) ex iugis
 * montium, et altitudo lata ex ea. Strata cetera (aqua, humus, plaga)
 * gradibus sequentibus accedunt.
 *
 * CELLA LATA: quadratum ORBIS_CELLA unitatum mundi. Coordinatae
 * cellae duo numeri signati; mundus sine fine est. Functiones puncti
 * PURAE sunt (semen et cella dant numerum) et in PUNCTO FIXO (fixus.h)
 * computantur: eadem cella eundem numerum in omni machina dat.
 *
 * IUGA: mundus in REGIONES (ORBIS formula.regio cellarum) dividitur.
 * Quaeque regio NODUM unum habet; nodus MONTANUS est ubi larva lata
 * (strepitus lentus) limen superat. Nodi montani vicini iugo
 * iunguntur. Elevatio prope iugum summa est et cum distantia cadit.
 *
 * Exemplum:
 *   OrbisMundus o = orbis_mundus(VII);
 *   s32 h = orbis_altitudo(&o, 40, -12);     (unitates * FIXUS_UNUM)
 *   f32 unitates = (f32)h / (f32)FIXUS_UNUM;
 */

#ifndef ORBIS_H
#define ORBIS_H

/* <aedilis corpus="lib/orbis.c"/> */

#include "latina.h"
#include "piscina.h"
#include "fixus.h"

/* latus cellae latae in unitatibus mundi */
#define ORBIS_CELLA          XVI
/* latus tegulae in cellis */
#define ORBIS_TEGULA_LATUS   CXXVIII

/* numeri formae mundi; orbis_mundus ordinarios ponit, mutari possunt
 * antequam functiones puncti vocantur */
nomen structura {
    s32 regio;            /* latus regionis iugorum, cellae */
    s32 iugi_latitudo;    /* a crista ad pedem montis, cellae */
    s32 montium_limen;    /* larva supra hoc: nodus montanus
                           * (0 .. FIXUS_UNUM; maius = rariores) */
    s32 montis_altitudo;  /* crista summa supra planum, unitates */
    s32 collium_altitudo; /* colles plani, unitates (supra et infra) */
    s32 continens;        /* latus strepitus terrae et maris, cellae */
    s32 maris_limen;      /* strepitus infra hoc: mare
                           * (0 .. FIXUS_UNUM; maius = plus maris) */
    s32 maris_profundum;  /* fundus maris alti infra aquam, unitates */
    s32 plani_altitudo;   /* terra longe a mari supra aquam, unitates */
    s32 terrae_clivus;    /* terra a litore ad interiora lente surgit:
                           * unitates ubi terra plenissima est */
    s32 asperitas;        /* solum inaequale inter cellas vicinas
                           * (unitates, +-): sine ea aqua in clivis
                           * levibus lineis rectis currit */
    s32 fluminis_limen;   /* cellae per hanc fluentes: flumen */
    /* CURSUS FLUMINUM (orbis_flumen.h) */
    s32 fluminis_latitudo;   /* unitates ubi area = fluminis_limen;
                              * crescit cum radice areae */
    s32 fluminis_latissimum; /* unitates: numquam latius */
    s32 fluminis_clivus;     /* aqua lenis: descensus in 10000
                              * unitatibus viae */
    s32 lapsus_minimus;      /* aqua desiliens: altitudo minima
                              * lapsus (unitates) ... */
    s32 lapsus_maximus;      /* ... et ubi in clivo leni certe
                              * desilit */
    s32 lapsus_summus;       /* in clivo arduo lapsus altiores
                              * colliguntur usque ad hoc; ultra,
                              * ut solum ipsum cadit */
    s32 lacus_profundum;  /* lacus minus profundus (unitates) non
                           * numeratur: humus uda manet */
    s32 lacus_cellae;     /* lacus paucioribus cellis non numeratur */
    s32 lacus_summum;     /* aqua stans numquam profundior (unitates):
                           * pelvis profundior per FAUCES incisas
                           * exhauritur */
    /* INSULA (gradus IV): terra intra hoc latus (cellae, circa cellam
     * 0 0) manet, extra mare est: omne flumen in mare SUUM exit et
     * aqua insulae a nulla alia terra pendet. 0: terra sine fine */
    s32 insulae_latus;
    s32 vallis_clivus;        /* unitates inter cellas vicinas: latera
                               * faucium non arduiora (fauces in valles
                               * dilatantur) */
    /* SOLUM (gradus III) */
    s32 caloris_medium;       /* calor ad mare in cella z = 0
                               * (0 .. FIXUS_UNUM) */
    s32 latitudinis_cellae;   /* tot cellae ad septentrionem (z minus)
                               * calorem totum tollunt */
    s32 altitudinis_unitates; /* tot unitates altitudinis calorem totum
                               * tollunt */
    s32 arborum_limen;        /* calor infra hunc: nullae arbores */
    s32 nivis_limen;          /* calor infra hunc: nix perpetua */
    s32 expositionis_radius;  /* cellae: circa quas altitudo media */
    s32 expositionis_unitates;/* tot unitates supra mediam: expositio
                               * plena */
    s32 paludis_umor;         /* umor ab hoc in plano: palus */
    s32 prati_limen;          /* strepitus supra hunc in plano: pratum
                               * (maius = prata rariora) */
    s32 litoris_latitudo;     /* cellae a mari: litus arenosum */
    s32 litoris_altitudo;     /* unitates supra mare: litus */
    s32 rupis_clivus;         /* unitates inter cellas vicinas: saxum
                               * nudum */
} OrbisFormula;

/* CAMPUS: altitudines alibi factae (e.g. orbis_insula.h) pro formula.
 * Ordine [z * latus + x]; extra fenestram mare altum. */
nomen structura {
             s32  x0;
             s32  z0;
             s32  latus;
    constans s32* altitudo;   /* unitates * FIXUS_UNUM; mare infra 0 */
    constans s32* summum;     /* per cellam: aqua stans numquam
                               * profundior (unitates); NIHIL aut 0:
                               * formula.lacus_summum */
} OrbisCampus;

nomen structura {
                     s64  semen;
            OrbisFormula  formula;
    constans OrbisCampus* campus;   /* NIHIL: formula ipsa */
} OrbisMundus;

/* tegula: ORBIS_TEGULA_LATUS x ORBIS_TEGULA_LATUS cellae, ordine
 * [z * latus + x]; cella prima est (x * latus, z * latus) */
nomen structura {
    s32  x;           /* numerus tegulae */
    s32  z;
    s32* elevatio;    /* 0 .. FIXUS_UNUM */
    s32* altitudo;    /* unitates * FIXUS_UNUM; mare infra 0 */
} OrbisTegula;

/*
 * AQUA (gradus II): aqua in craticula lata deorsum fluit.
 *
 * Fenestra cellarum (x0, z0, latus x latus) computatur. Exitus sunt
 * mare et margo fenestrae. Quaeque pelvis ad punctum effusionis suum
 * impletur: ita LACUS quisque libram suam habet, et ex omni cella via
 * ad exitum est. Pelvis profundior quam 'lacus_summum' non tota
 * impletur: via effusionis eius INCIDITUR (fauces), ut lacus in imo
 * solo maneat et vallis reliqua sicca sit. Post incisionem inundatio
 * ITERUM fit: cella uda vicinam infra libram suam numquam habet.
 * Ordine [z * latus + x].
 *
 * MARGO: flumen quod fenestram intrat aream supra marginem non
 * numerat; fenestra ergo latior quam pars quae adhibetur sumenda est
 * (bin/orbis -margo mensurat quantum intersit).
 */
#define ORBIS_FLUXUS_NULLUS  VIII     /* exitus: mare aut margo */
#define ORBIS_MARE           (-I)     /* in 'lacus' */

nomen structura {
    s32  x0;          /* cella prima fenestrae */
    s32  z0;
    s32  latus;       /* cellae per latus */
    s32* altitudo;    /* solum: orbis_altitudo, sed ubi fauces incisae
                       * sunt inferius */
    s32* aqua;        /* libra impleta: >= altitudo; supra eam ubi aqua
                       * stat; mare 0 */
     i8* fluxus;      /* 0 .. VII: ad quem vicinum fluit
                       * (orbis_fluxus_vicinus); ORBIS_FLUXUS_NULLUS */
    s32* area;        /* cellae quae per hanc fluunt, ipsa numerata */
    s32* lacus;       /* 0 nullus; > 0 numerus lacus; ORBIS_MARE */
    s32  lacuum;      /* lacus numerati (numeri I .. lacuum) */
} OrbisAqua;

/*
 * SOLUM (gradus III): campi ex aqua et altitudine DERIVATI (nihil
 * fortuiti praeter strepitum pratorum) et PLAGA cuiusque cellae.
 * Fenestra eadem ac aquae; ordine [z * latus + x].
 */
#define ORBIS_LONGE  CCLV     /* distantia: ultra limitem quaesitum */

enumeratio {
    ORBIS_PLAGA_MARE = 0,
    ORBIS_PLAGA_LACUS,
    ORBIS_PLAGA_LITUS,       /* arena iuxta mare */
    ORBIS_PLAGA_PALUS,       /* planum udum */
    ORBIS_PLAGA_PRATUM,      /* planum apertum sine arboribus */
    ORBIS_PLAGA_SILVA,       /* silva (pinetum hodiernum) */
    ORBIS_PLAGA_SILVA_ALTA,   /* arbores humiles sub limite arborum */
    ORBIS_PLAGA_ALPINA,      /* supra arbores: herba et saxum */
    ORBIS_PLAGA_RUPES,       /* clivus arduus: saxum nudum */
    ORBIS_PLAGA_NIX,         /* nix perpetua */
    ORBIS_PLAGAE_NUMERUS
};

nomen structura {
    s32  x0;
    s32  z0;
    s32  latus;
    s32* calor;            /* 0 .. FIXUS_UNUM */
    s32* umor;             /* 0 .. FIXUS_UNUM */
    s32* expositio;        /* -FIXUS_UNUM cavum .. FIXUS_UNUM iugum */
    s32* clivus;           /* gradus maximus ad vicinam (punctum
                            * fixum, unitates) */
     i8* litus;            /* cellae a mari; ORBIS_LONGE */
     i8* aquae_distantia;  /* cellae ab aqua qualibet; ORBIS_LONGE */
     i8* plaga;            /* ORBIS_PLAGA_* */
} OrbisSolum;

/* mundus cum numeris ordinariis */
OrbisMundus
orbis_mundus (
    s64 semen);

/* STREPITUS LATUS: summa octavarum in plano sine fine (latus
 * dimidiatur, pondus dimidiatur): 0 .. FIXUS_UNUM */
s32
orbis_moles (
    s32 x,
    s32 z,
    s32 latus,
    s32 octavae,
    i32 semen);

/* ELEVATIO cellae: 0 (planum) .. FIXUS_UNUM (crista summa) */
s32
orbis_elevatio (
    constans OrbisMundus* mundus,
                     s32  cella_x,
                     s32  cella_z);

/* TERRA: 0 (mare altum) .. FIXUS_UNUM (longe a mari); litus ubi
 * formula.maris_limen transitur */
s32
orbis_terra (
    constans OrbisMundus* mundus,
                     s32  cella_x,
                     s32  cella_z);

/* ALTITUDO LATA cellae in unitatibus * FIXUS_UNUM; aqua maris in 0 */
s32
orbis_altitudo (
    constans OrbisMundus* mundus,
                     s32  cella_x,
                     s32  cella_z);

/* tegulam creare et implere; NIHIL si memoria deest. Valores iidem
 * sunt ac functionum puncti */
OrbisTegula*
orbis_tegulam_creare (
                 Piscina* piscina,
    constans OrbisMundus* mundus,
                     s32  x,
                     s32  z);

/* aquam fenestrae computare; NIHIL si memoria deest aut latus < III */
OrbisAqua*
orbis_aquam_computare (
                 Piscina* piscina,
    constans OrbisMundus* mundus,
                     s32  x0,
                     s32  z0,
                     s32  latus);

/* gressus fluxus 'f' (0 .. VII) in x et z; FALSUM si f exitus est */
b32
orbis_fluxus_vicinus (
    s32  f,
    s32* gressus_x,
    s32* gressus_z);

/* solum aquae (OrbisAqua.altitudo) in puncto mundi (unitates, non
 * cellae), LENITER inter centra cellarum (cubice: sine plicis).
 * Extra fenestram cella proxima valet. Hoc terrenum subtile legit. */
f32
orbis_aquae_solum_in (
    constans OrbisAqua* aqua,
                   f32  x,
                   f32  z);

/* PONDERA PLAGARUM in puncto mundi (unitates): pondera[p] pars
 * plagae p (ORBIS_PLAGA_*) inter quattuor centra cellarum proxima
 * (bilineare; summa I). Extra fenestram cella proxima valet.
 * pondera ORBIS_PLAGAE_NUMERUS numeros capiat. solum NIHIL: omnia 0 */
vacuum
orbis_soli_pondera_in (
    constans OrbisSolum* solum,
                    f32  x,
                    f32  z,
                    f32* pondera);

/* solum fenestrae aquae computare; NIHIL si memoria deest */
OrbisSolum*
orbis_solum_computare (
                 Piscina* piscina,
    constans OrbisMundus* mundus,
      constans OrbisAqua* aqua);

/* titulus plagae ("silva", "palus"...); NIHIL si ignota */
constans character*
orbis_plagae_titulus (
    s32 plaga);


/* ==================================================
 * Libra aquae propinquae (gradus IV d)
 * ================================================== */

/* Duo campi per cellam, ordine [z * latus + x], punctum fixum:
 *
 * AQUA (plana): superficies aquae quae in cella PINGITUR et NATATUR.
 * Corpus aquae quodque (lacus, mare, stagnum parvum: pelvis impleta
 * plus quam ORBIS_STAGNI_ALTITUDO alta) UNAM libram habet. Cella
 * corporis eam fert; cella sicca intra ORBIS_AQUAE_ORA cellas
 * quoque, si solum eius non plus quam
 * ORBIS_AQUAE_INFRA sub libra est et terra aquam undique TENET (in
 * nullo fine cum vicina inferiore solum sub libra: aliter aqua in
 * clivo penderet; ita litus ubi terra subtilis
 * libram secat fit, non in margine cellae). Cella PALUDIS corpori
 * aut tali cellae contigua eandem libram sumit si solum eius prope
 * libram est (ORBIS_PALUDIS_SUPRA): palus ora uda lacus est.
 * STAGNUM (1): aqua quieta (stagnum parvum aut palus): sine spuma.
 * Alibi ORBIS_AQUA_NULLA: nulla aqua. Aqua extra corpus numquam
 * inferior stat: altitudines diversae terra separantur.
 *
 * LIBRA (lenis): eadem in aqua et iuxta eam; longius cadit
 * (ORBIS_LIBRAE_CASUS per cellam) usque ad ORBIS_LIBRAE_SPATIUM
 * cellas; ultra solum cellae minus ORBIS_LIBRAE_SICCUM. CONTINUA cum
 * inter centra cellarum miscetur: terram solum FORMAT (fundus lacus
 * levis, litus lene), aquam non ponit. */
#define ORBIS_LIBRAE_SPATIUM  IV
#define ORBIS_LIBRAE_CASUS    (FIXUS_UNUM * III)
#define ORBIS_LIBRAE_SICCUM   (FIXUS_UNUM * XXX)
#define ORBIS_AQUAE_ORA       II
#define ORBIS_AQUAE_INFRA     (FIXUS_UNUM / IV)
#define ORBIS_PALUDIS_SUPRA   (FIXUS_UNUM / II)
#define ORBIS_STAGNI_ALTITUDO (FIXUS_UNUM / X)
#define ORBIS_AQUA_NULLA      (-FIXUS_UNUM * M)

nomen structura {
    s32  x0;
    s32  z0;
    s32  latus;
    s32* libra;
    s32* aqua;
     i8* stagnum;
} OrbisLibra;

/* solum NIHIL licet (paludes tum siccae manent). NIHIL si memoria
 * deest aut piscina vel aqua NIHIL */
OrbisLibra*
orbis_libram_computare (
                Piscina* piscina,
     constans OrbisAqua* aqua,
    constans OrbisSolum* solum);

/* libra LENIS in puncto mundi (unitates), inter quattuor centra
 * cellarum mixta; extra fenestram cella proxima. libra NIHIL: 0 */
f32
orbis_librae_in (
    constans OrbisLibra* libra,
                    f32  x,
                    f32  z);

/* AQUA plana in puncto: libra cellae in qua punctum est (extra
 * fenestram cella proxima); ubi nulla aqua, -1000. libra NIHIL: 0 */
f32
orbis_aquae_planae_in (
    constans OrbisLibra* libra,
                    f32  x,
                    f32  z);

#endif /* ORBIS_H */
