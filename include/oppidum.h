/* oppidum.h - OPPIDUM in clivo (exemplar: Castello di Postignano,
 * Umbria): CONSILIUM solum, numeri integri, nullum triangulum
 *
 * Triangulum in clivo: turris in puncto summo, muri duo deorsum
 * divergentes, ad imum ordo domorum continuus qui ipse murus est.
 *
 * ORDO CONSILII
 *   I.   VIAE terram veram sequuntur: quaeque via lineam aequae
 *        altitudinis soli dati legit, leniter flexa.
 *   II.  SERIES domorum spatia inter vias implent, parietibus
 *        communibus. Domus ipsa murus retinens est: a tergo via
 *        superior, a fronte via inferior.
 *   III. SCALAE recta deorsum inter vias; AREA iuxta ecclesiam in
 *        gradu sustento; PORTAE duae; VIA CARRARIA oblique ad portam
 *        inferiorem ascendit.
 *   IV.  SOLUM: craticula altitudinum, sola loca viarum incisa;
 *        cetera terra vera manet.
 *
 * AXES: x ad dextram, z DEORSUM per clivum, y sursum. Punctum (0, 0)
 * prope turrim. Omnia in OPPIDUM_UNITAS partibus unitatis mundi:
 * semen idem et solum idem, oppidum idem in omni machina.
 *
 * INCREMENTUM: quodque aedificium et quisque murus GRADUM fert quo
 * aedificatus est (OPPIDUM_GRADUS_*).
 *
 * USUS:
 *   praecepta = oppidum_praecepta_ordinaria();
 *   o = oppidum_struere(piscina, &praecepta, altitudo, datum);
 *   statuae: oppidum_statua.h; iudicium: oppidum_iudicium.h
 */
#ifndef OPPIDUM_H
#define OPPIDUM_H

/* <aedilis corpus="lib/oppidum.c"/> */

#include "latina.h"
#include "piscina.h"

#define OPPIDUM_UNITAS              LXIV

#define OPPIDUM_AEDIFICIA_MAXIMA    CXXVIII
#define OPPIDUM_VIARUM_MAXIMUM      VI
#define OPPIDUM_TAENIAE_MAXIMAE     XXXII
#define OPPIDUM_TAENIAE_PUNCTA      CC
#define OPPIDUM_MURI_MAXIMI         512
#define OPPIDUM_ARCUS_MAXIMI        XVI
#define OPPIDUM_SOLES               III
#define OPPIDUM_VIA_ULTIMA          168

/* craticula soli: puncta per unitatem I mundi */
#define OPPIDUM_SOLI_SINISTRA       (-176)
#define OPPIDUM_SOLI_SUMMUM         (-48)
#define OPPIDUM_SOLI_LATITUDO       353
#define OPPIDUM_SOLI_LONGITUDO      193

/* altitudo soli veri; PURA sit */
nomen s32 (*OppidumAltitudo)(
    constans vacuum* datum,
                s32  x,
                s32  z);

enumeratio {
    OPPIDUM_GRADUS_TURRIS = 0,
    OPPIDUM_GRADUS_SUPERIOR,     /* domus superiores, ecclesia */
    OPPIDUM_GRADUS_MOENIA,       /* muri, portae, series inferiores */
    OPPIDUM_GRADUS_SUBURBIUM,    /* extra portam inferiorem */
    OPPIDUM_GRADUUM
};

nomen structura {
    i32 semen;
    s32 latitudo;        /* ad imum, unitates mundi */
    s32 longitudo;       /* a turri ad imum */
    s32 viae;            /* II .. IV */
    s32 frons_minima;    /* domorum, unitates mundi */
    s32 frons_maxima;
    s32 turris;          /* altitudo eius, unitates mundi */
    s32 suburbium;       /* domus extra portam, 0 .. III */
    /* via carraria: usque ad hanc x (a turri utrimque) aut hanc
     * altitudinem supra 0 consilii, unitates mundi. Infra ordinarium
     * finis ille pro valle habetur: ibi viae regionis excipiunt */
    s32 via_ultima;      /* LX .. OPPIDUM_VIA_ULTIMA */
    s32 via_ima;
    s32 via_cadit;       /* casus eius, partes millesimae: X .. CCC */
    b32 specula;         /* hiatus ad vallem (oppidum_specula.h) */
    /* aqua loci; NIHIL aut infra solum: nulla */
    OppidumAltitudo aqua;
} OppidumPraecepta;

enumeratio {
    OPPIDUM_DOMUS = 0,
    OPPIDUM_ECCLESIA,
    OPPIDUM_TURRIS,
    OPPIDUM_PORTA,
    OPPIDUM_TURRICULA,   /* angulus moenium */
    OPPIDUM_SACELLUM,    /* in fine semitae */
    OPPIDUM_SPECULA      /* domus omissa: cornix pavimentum est */
};

enumeratio {
    OPPIDUM_TECTUM_SECUNDUM = 0,   /* culmen secundum viam */
    OPPIDUM_TECTUM_TRANSVERSUM,    /* culmen deorsum spectat */
    OPPIDUM_TECTUM_PRONUM,         /* planum unum, deorsum inclinatum */
    OPPIDUM_TECTUM_PLANUM          /* pinnae */
};

/* vestigium: anguli 0 et I ad viam superiorem (sinister, dexter), II
 * et III ad inferiorem (dexter, sinister) */
nomen structura {
    i32 genus;
    i32 gradus;
    s32 series;          /* 0 summa; -I extra series */
    s32 x[IV];
    s32 z[IV];
    s32 pes[IV];         /* imum parietis: infra solum */
    s32 limen_superum;   /* via (aut solum) ad parietem superiorem */
    s32 limen_inferum;
    b32 ianua_superior;
    b32 ianua_inferior;
    s32 cornix;          /* imum tecti */
    s32 fastigium;       /* quantum culmen supra cornicem surgit */
    i32 tectum;
    s32 hiatus;          /* porta: latitudo viae sub ea */
    s32 fornix;          /* porta: altitudo viae sub ea */
    s32 frons;           /* ecclesia: -I aut I, quo area iaceat */
    b32 caminus;         /* domus: focus intus, fumarium in tecto */
    i32 semen;           /* minutiae (fenestrae, caminus) */
} OppidumAedificium;

enumeratio {
    OPPIDUM_VIA = 0,
    OPPIDUM_SCALAE,
    OPPIDUM_VIA_PORTAE,
    OPPIDUM_SEMITA
};

/* TAENIA strata: margines duo et altitudo per punctum */
nomen structura {
    i32 genus;
    i32 gradus;
    s32 series;          /* via: index; scalae: series quam secant */
    s32 puncta;
    s32 strata;          /* puncta lapide strata; ultra ea via TRITA
                          * est: solum ipsum, nullum pavimentum */
    s32 a_x[OPPIDUM_TAENIAE_PUNCTA];
    s32 a_z[OPPIDUM_TAENIAE_PUNCTA];
    s32 b_x[OPPIDUM_TAENIAE_PUNCTA];
    s32 b_z[OPPIDUM_TAENIAE_PUNCTA];
    s32 y[OPPIDUM_TAENIAE_PUNCTA];
} OppidumTaenia;

enumeratio {
    OPPIDUM_MOENIA = 0,
    OPPIDUM_PLUTEUS       /* murus humilis ad marginem viae */
};

/* murus rectus: linea media, imum et summum */
nomen structura {
    i32 genus;
    i32 gradus;
    s32 x[II];
    s32 z[II];
    s32 imum[II];
    s32 summum[II];
    s32 crassitudo;
} OppidumMurus;

/* ARCUS supra viam: pingitur solum, gressum non impedit */
nomen structura {
    b32 camera;          /* conclave tectum; FALSUM: arcus nudus */
    i32 gradus;
    s32 x[IV];           /* ut aedificii */
    s32 z[IV];
    s32 via;             /* altitudo viae sub eo */
    s32 imum;            /* summum fornicis */
    s32 summum;
} OppidumArcus;

nomen structura {
    b32 adest;
    s32 x[IV];
    s32 z[IV];
    s32 y;
    s32 imum;            /* via inferior ad murum eius */
} OppidumArea;

/* ostium cellae in rupe incisum: limen medium ad pedem rupis */
#define OPPIDUM_CELLAE_MAXIMAE      VI

nomen structura {
    s32 x;
    s32 z;
    s32 y;
} OppidumCella;

/* PARS PARIETIS ab alio petita (officina, taberna): res domesticae et
 * fenestrae absunt, viae minuuntur. t0, t1: partes ab angulo sinistro
 * faciei (0 superioris, III inferioris); altitudo supra limen.
 * aedificium -I: puteus areae ab alio pingitur (oppidum_munia.h) */
#define OPPIDUM_OCCUPATORUM_MAXIMUM XVI

nomen structura {
    s32 aedificium;
    b32 superior;
    s32 t0;
    s32 t1;
    s32 altitudo;
    s32 profunditas;
} OppidumOccupatum;

/* SPECULA (oppidum_specula.h): qui prospicit ad (x, z) stat */
nomen structura {
    b32 adest;
    s32 aedificium;
    s32 vicina[II];      /* domus a sinistra, a dextra */
    s32 y[IV];           /* pavimentum ad angulos aedificii */
    s32 x;
    s32 z;
    s32 d_x;             /* ad vallem, longitudo 1024 */
    s32 d_z;
    s32 angulus_x[II];   /* ubi frontes vicinarum desinunt: a sinistra,
                          * a dextra; ultra eos specula eminet */
    s32 angulus_z[II];
    s32 despectus_x;     /* quo flumen optime videtur, longitudo 1024 */
    s32 despectus_z;
    b32 aqua_visa;
    s32 scamnum_x[II];   /* linea media sedilis */
    s32 scamnum_z[II];
    s32 visus;
} OppidumSpecula;

nomen structura {
     OppidumPraecepta  praecepta;
                  s32  aedificiorum;
    OppidumAedificium  aedificia[OPPIDUM_AEDIFICIA_MAXIMA];
                  s32  taeniarum;
        OppidumTaenia* taeniae;      /* OPPIDUM_TAENIAE_MAXIMAE */
                  s32  murorum;
         OppidumMurus* muri;         /* OPPIDUM_MURI_MAXIMI */
                  s32  arcuum;
         OppidumArcus  arcus[OPPIDUM_ARCUS_MAXIMI];
          OppidumArea  area;
       OppidumSpecula  specula;
    /* +I: porta inferior ad dextram (x crescens), -I ad sinistram */
                  s32 latus_portae;
                  s32 cellarum;
         OppidumCella cellae[OPPIDUM_CELLAE_MAXIMAE];
    /* post oppidum_struere: nulla; vocans addit */
                  s32 occupatorum;
    /* ad solem mane, meridie, post meridiem, in axibus OPPIDI (x, y, z,
     * longitudo 1024): qui oppidum in mundo vertit hos vertit antequam
     * supellex ponitur (oppidum_apparatus.h) */
                  s32 soles[OPPIDUM_SOLES][III];
     OppidumOccupatum occupata[OPPIDUM_OCCUPATORUM_MAXIMUM];
    /* chors ab alio in solo calcata (oppidum_munia.h): arbores cedunt */
                  b32 calcatum;
    /* viae ALIENAE (regionis, extra oppidum): spatium a margine viae
     * proximae in partibus; NIHIL: nullae. Ponitur post
     * oppidum_struere, ante chortem et arbores */
      OppidumAltitudo  alienae;
      constans vacuum* alienarum_datum;
    /* SOLUM: altitudines punctorum, ordo z primus; spatium ad opus
     * proximum (negativum intra opus) */
                  s32* altitudines;
                  s32* spatia;
    /* via trita: 0 .. FIXUS_UNUM, oris mollibus */
                  s32* trita;
      OppidumAltitudo  altitudo;
      constans vacuum* datum;
} Oppidum;

/* CX x XC, viae IV, frontes VI .. X, turris XXX, suburbium III */
OppidumPraecepta
oppidum_praecepta_ordinaria (
    vacuum);

/*
 * oppidum_struere - consilium totum
 *
 * @altitudo, @datum: solum verum, in partibus OPPIDUM_UNITATIS. Vivat
 *         quamdiu oppidum (oppidum_solum extra craticulam id legit)
 *
 * Redde: NIHIL si argumentum NIHIL, praecepta extra fines, aut memoria
 *        deficit
 */
Oppidum*
oppidum_struere (
                      Piscina* piscina,
    constans OppidumPraecepta* praecepta,
              OppidumAltitudo  altitudo,
              constans vacuum* datum);

/* altitudo soli cum incisionibus viarum: in craticula per facies, extra
 * eam solum verum */
s32
oppidum_solum (
    constans Oppidum* o,
                 s32  x,
                 s32  z);

/* distantia ad opus proximum; magna extra craticulam */
s32
oppidum_spatium (
    constans Oppidum* o,
                 s32  x,
                 s32  z);

/* spatium ad viam alienam proximam; sine ea OPPIDUM_ALIENAE_PROCUL */
#define OPPIDUM_ALIENAE_PROCUL  (1024 * OPPIDUM_UNITAS)

s32
oppidum_ab_alienis (
    constans Oppidum* o,
                 s32  x,
                 s32  z);

/* quantum via trita punctum teneat: 0 .. FIXUS_UNUM */
s32
oppidum_tritum (
    constans Oppidum* o,
                 s32  x,
                 s32  z);

#endif /* OPPIDUM_H */
