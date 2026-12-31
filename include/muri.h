/*
 * muri.h - murus aedificii ut cellulae, et ruina eius per aetates
 * (project-specs/castella-spec.md III, IV; aedificia-spec.md strata
 * 5 et 6)
 *
 * MURUS est via cum crassitudine. CELLULA eius: LOCUS secundum viam
 * (k), ORDO sursum (h), STRATUM per murum (d: 0 facies exterior,
 * I nucleus, II facies interior). Ordines impares dimidio loco moti
 * sunt (nexus currens): quaeque cellula in duabus inferioribus
 * iacet (MuriLocus.sub). Index cellulae: (h * loci + k) * III + d.
 *
 * RUINA: sedecim aetates, quaeque fere generatio. Aetas n + I est
 * aetas n pluribus amissis. In quaque aetate, hoc ordine, NUMERIS
 * INTEGRIS (fixus.h):
 *
 *   1. TEMPESTAS  damnum cuique stanti secundum quantum summum eius
 *                 apertum est; nucleus facie carens paulum plus
 *   2. RAPINA     damnum faciebus sex ordinum imorum (anguli plus,
 *                 lateres minus, prope portam plus); quae hic cedit
 *                 ABLATA est et rudera non relinquit. Deinde omnis
 *                 cuius damnum robur attigit LABITUR
 *   3. RUINA      in quibusdam aetatibus cuneus totus cadit ubi
 *                 murus iam infirmissimus est
 *   4. SUSTENTATIO donec nihil mutatur (muri_sustinere)
 *
 * Nihil perit: structae = stantes + lapsae + ablatae.
 *
 * STRUCTIO (gradus II operis castellorum): e_x CONSILIO (anguli cum
 * turribus, aut turris sola) VIA ducitur - linea una secundum faciem
 * exteriorem, circa quamque turrim foras et retro - et e_x via
 * cellulae: summa cuiusque cursus et turris aequa, pinnae, porta cum
 * limine, fenestrae turrium, fasciae, robur e_x lapide. Consilium et
 * via numeris fluitantibus (f64) computantur; ruina integris.
 *
 * ARCUS (MuriConsilium.arcus) apertura rotunda est, elective: CUNEI
 * eius (lapides numero impari, medius CLAVIS) cellulae sunt post
 * cellulas ordinum (muri_cuneus), ordines ad eos secantur, et forma
 * cuiusque lapidis ex muri_arcus.h petitur. Arcus stat dum ambo pedes
 * eius et cunei omnes stant; aliter soli cunei imi manent.
 *
 * Haec bibliotheca nec graphica nec terram novit: altitudo humi per
 * functionem datur (MuriAltitudo). Unitas una duo pedes est.
 *
 * Fons regularum: exemplaria/castella/fabrica/muri.js (quod Franus
 * vidit et probavit) et exemplaria/castella/decay.c.txt; L muri in
 * exemplaria/castella/aurea/ per omnes aetates octeto conveniunt
 * (probationes/probatio_muri.c).
 */

#ifndef MURI_H
#define MURI_H

/* <aedilis corpus="lib/muri.c"/> */

#include "latina.h"
#include "piscina.h"

#define MURI_AETATES           XVI
#define MURI_STRATA            III
#define MURI_VERTICES_MAXIMI   LXIV
#define MURI_SEGMENTA_MAXIMA   CCLVI
#define MURI_FORAMINA_MAXIMA   VI      /* per segmentum */
#define MURI_FENESTRAE_MAXIMAE XXXII   /* per consilium */
#define MURI_ARCUS_MAXIMI      XVI     /* per consilium */
#define MURI_CUNEI_MAXIMI      XXI     /* per arcum */

/* status cellulae */
enumeratio {
    MURI_NULLA = 0,     /* numquam structa aut apertura */
    MURI_STANS,
    MURI_LAPSA,         /* rudera relinquit */
    MURI_ABLATA,        /* a vicinis ablata: nulla rudera */
    MURI_SEPULTA        /* sub humo: stat et sustinet, non perit */
};

/* genus cellulae */
enumeratio {
    MURI_FACIES = 0,
    MURI_NUCLEUS,
    MURI_ANGULUS,
    MURI_FASCIA,        /* ordo aequans (lateres aut tabulae) */
    MURI_LIMEN_SUPERUM     /* trabs super aperturam */
};

/* latus in quod cellula cecidit (Murus.latus) */
enumeratio {
    MURI_LATUS_NULLUM = 0,      /* in loco suo dilapsa */
    MURI_LATUS_FORAS,
    MURI_LATUS_INTRO
};

/* locus unus in ordinibus paribus aut imparibus */
nomen structura {
    s32 humus;          /* ordo primus supra humum */
    s32 summum;         /* ordo primus supra murum */
    b32 turris;         /* in muro rotundo */
    b32 prope_portam;
    s32 sub[II];        /* loci ordinis inferioris in quibus iacet;
                         * -I: nullus */

    /* geometria (a muri_struere impleta; ruina eam non legit) */
    s32 segmentum;      /* index in Murus.via */
    f64 s;              /* distantia secundum viam */
    f64 x;              /* punctum in facie exteriore */
    f64 z;
    f64 n_x;             /* via intro (unitas) */
    f64 n_z;
    f64 y;              /* altitudo humi sub medio muro */
    s32 ordo_cursus;    /* ordo a quo altitudo cursus numeratur */
    f64 porta_distantia;
} MuriLocus;

/* angulus consilii; radius 0: sine turri */
nomen structura {
    f64 x;
    f64 z;
    f64 radius;
} MuriVertex;

/* apertura in cursu recto: fenestra aut ostium. Limen superum
 * bibliotheca ipsa ponit. Lapides integri tolluntur, non secantur:
 * latera dentata sunt, et spatium liberum usque ad cellulam unam
 * angustius esse potest quam II * latitudo. Latera recta:
 * MuriPraecepta.angulares.aperturae */
nomen structura {
    s32 cursus;         /* index anguli unde cursus incipit */
    f64 s;              /* medium: distantia ab eo angulo */
    s32 imum;           /* ordines supra ordinem cursus, inclusi;
                         * ostium: negativum, ut humum attingat */
    s32 summum;
    f64 latitudo;       /* dimidia */
} MuriFenestra;

/* apertura rotunda in cursu recto: infra ORTUM recta, supra eum
 * semicirculus. Ab angulo cursus locus unus saltem (et anulus
 * cuneorum) distare debet; ad finem viae apertae anulus ipse finire
 * potest: sic arcus inter duas domus iacet, quae eum FULCIUNT */
nomen structura {
    s32 cursus;         /* index anguli unde cursus incipit */
    f64 s;              /* medium: distantia ab eo angulo */
    f64 latitudo;       /* dimidia: radius arcus */
    s32 imum;           /* ordines supra ordinem cursus; ostium:
                         * negativum, ut humum attingat */
    s32 ortus;          /* ordo unde arcus incipit, > imum */
    f64 crassitudo;     /* altitudo cuneorum trans anulum */
    s32 cunei;          /* impar, III .. MURI_CUNEI_MAXIMI; 0:
                         * bibliotheca eligit */
    b32 fultus[II];     /* pes ab alia re (domo) sustinetur: sub eo
                         * murus hic nullus est. Ad finem viae apertae
                         * tantum */
} MuriArcus;

/* consilium viae unius */
nomen structura {
             b32 clausus;
             b32 porta;          /* medium portae datum */
             f64 porta_x;
             f64 porta_z;
             b32 rotundum;       /* turris sola: circulus totus */
      MuriVertex turris;
             s32 vertices_numerus;
      MuriVertex vertices[MURI_VERTICES_MAXIMI];
             s32 fenestrae_numerus;
    MuriFenestra fenestrae[MURI_FENESTRAE_MAXIMAE];
             s32 arcus_numerus;
       MuriArcus arcus[MURI_ARCUS_MAXIMI];
} MuriConsilium;

/* apertura in segmento: fenestra aut ostium. In praeceptis turrium s
 * PARS longitudinis est (0 .. 1) */
nomen structura {
    f64 s;              /* medium, a principio segmenti */
    s32 imum;           /* ordines supra ordinem cursus, inclusi */
    s32 summum;
    f64 loci;           /* dimidia latitudo: tot loci ... */
    f64 latitudo;       /* ... et tot unitates */
} MuriForamen;

/* pars viae: recta aut arcus */
nomen structura {
            b32 arcus;
            f64 p_x;            /* recta: initium et directio */
            f64 p_z;
            f64 d_x;
            f64 d_z;
            f64 c_x;            /* arcus: centrum, axes, radius */
            f64 c_z;
            f64 q_x;
            f64 q_z;
            f64 b_x;
            f64 b_z;
            f64 radius;
            f64 longitudo;
            f64 crassitudo;
            b32 turris;
            s32 grex;          /* cursus aut turris: summum aequum */
            s32 cursus;        /* index cursus; -I: turris */
            f64 origo;         /* initium ab angulo cursus */
            f64 s0;
            f64 s1;
            s32 foramina_numerus;
    MuriForamen foramina[MURI_FORAMINA_MAXIMA];
} MuriSegmentum;

nomen structura {
              s32 numerus;
    MuriSegmentum segmenta[MURI_SEGMENTA_MAXIMA];
              f64 summa;       /* longitudo tota */
              s32 greges;
} MuriVia;

/* lapis: quam longus et quam firmus. Vocans suum dare potest: tres
 * infra parati sunt */
nomen structura {
    f64 cellula;        /* longitudo loci */
    s32 facies;         /* robur per genus */
    s32 nucleus;
    s32 angulus;
    s32 fascia;         /* ordo aequans */
    s32 limen;          /* trabs super aperturam */
} MuriLapis;

/* lapides angulares (muri_anguli.h): maiores, per ordines longi et
 * breves; 0: nulli */
nomen structura {
    f64 longior;        /* ab angulo, in facie una ... */
    f64 brevior;        /* ... et in altera */
    b32 aperturae;      /* et ad latera fenestrarum et arcuum: latera
                         * recta, limen superum trabs una */
    f64 trabs;          /* quantum trabs utrimque iaceat; 0:
                         * bibliotheca eligit */
} MuriAngulares;

/* pes in clivo (muri_pes.h); omnia 0: murus in ordinibus integris
 * incipit */
nomen structura {
    b32 sequitur;       /* lapides imi ad humum secantur */
    f64 mersio;         /* quantum infra humum; 0: dimidius ordo */
    b32 libratus;       /* cursus omnes eundem ordinem primum habent,
                         * ergo idem summum, qualiscumque humus: */
    f64 y;              /* ... altitudinem hanc (ordo proximus) */
} MuriPes;

/* praecepta muri unius */
nomen structura {
    MuriLapis lapis;
          s32 ordines;         /* altitudo cursus */
          f64 ordo_altitudo;   /* unius ordinis; 0: unitas */
          b32 fines_recti;     /* via aperta: ordines impares ad
                                * initium extenduntur, ne finis
                                * dentatus sit */
          MuriAngulares angulares;
          MuriPes pes;
          f64 crassitudo;
          f64 turris;          /* radius turrium castelli */
          s32 pinnae;
          s32 pinnae_passus;   /* intervallum quoto quoque loco; 0:
                                * lorica continua */
          s32 turris_ordines;  /* quot ordines turris in angulo murum
                                * superet */
          b32 fasciae;         /* ordines aequantes ... */
          s32 fasciae_passus;  /* ... quoto quoque ordine */
          b32 lateres;         /* fasciae latericiae */
          s32 aqua;
          s32 rapina;
          s32 ruinae;
          i32 semen;
          f64 facilis;         /* angulus accessus lenissimi */
    /* porta (MuriConsilium.porta) */
          f64 porta_latitudo;  /* dimidia */
          f64 porta_limen;     /* quantum trabs ultra eam pateat */
          s32 porta_ordines;   /* altitudo; muro humili minor */
    /* fenestrae turrium (s: pars arcus); numerus 0: nullae */
          s32 turris_foramina_numerus;       /* turris in angulo */
  MuriForamen turris_foramina[MURI_FORAMINA_MAXIMA];
          s32 sola_foramina_numerus;         /* turris sola */
  MuriForamen sola_foramina[MURI_FORAMINA_MAXIMA];
} MuriPraecepta;

/* altitudo humi in puncto */
nomen f64 (*MuriAltitudo)(
    vacuum* datum,
       f64  x,
       f64  z);

/* cuneus unus arcus; strata eius cellulae tres */
nomen structura {
    s32 arcus;
    s32 numerus;        /* in arcu, ab initio viae */
    s32 locus;          /* ubi in ordinibus fere iacet */
    s32 ordo;
} MuriCuneus;

/* arcus in via positus */
nomen structura {
    s32 segmentum;
    f64 s;              /* medium in via TOTA */
    f64 y;              /* altitudo ortus */
    f64 intus;          /* radii */
    f64 extra;
    s32 imum;           /* ordines a 0 muri */
    s32 ortus;
    s32 cunei;
    s32 primus;         /* index in Murus.cunei */
    s32 pes[II];        /* cellula (stratum 0) sub pede; -I: nulla */
    b32 fultus[II];     /* mutabile: vocans FALSUM scribit cum domus
                         * vicina cadit, deinde muri_sustinere */
    f64 cosinus[MURI_CUNEI_MAXIMI + I];     /* iuncturarum */
    f64 sinus[MURI_CUNEI_MAXIMI + I];
} MuriArcusPositus;

/* pars viae quam lapis ordinis re vera occupat */
nomen structura {
    f64 s0;
    f64 s1;
    s32 arcus;          /* a cuius anulo secatur; -I: a nullo */
    b32 mutata;         /* non cellula tota: forma e_x muri_arcus.h */
    b32 absumpta;       /* residuum minimum: cuneus id fert */
    b32 angularis;      /* lapis maior (muri_anguli.h) */
    b32 trabs;          /* fine utroque iacet, aut cadit */
} MuriSectio;

nomen structura {
    /* vocans implet ante muri_incipere */
           s32 loci;
           s32 ordines;
           b32 clausus;        /* anulus: via in se redit */
           s32 pinnae;         /* ordines summi solius faciei
                                 * exterioris */
           s32 aqua;           /* tempestas, 0 .. C */
           s32 rapina;         /* 0 .. C */
           s32 ruinae;         /* quot cunei per historiam cadunt */
           b32 porta;          /* murus portam habet */
           b32 lateres;        /* fasciae latericiae (tardius
                                 * rapiuntur) */
           i32  semen;
     MuriLocus* locus[II];      /* [0] ordines pares, [I] impares */
            i8* genera;         /* per cellulam */
            i8* status;         /* per cellulam: status PRAESENS */
           s32* robur;          /* per cellulam */

    /* bibliothecae */
           s32  aetas;          /* -I ante muri_incipere */
           s32* damnum;         /* per cellulam */
            i8* gradus;         /* per cellulam: ordines dimidio
                                 * lecto continui */
           s32* umor;           /* per locum */
           s32* raptores;       /* per locum */
            i8* latus;          /* per cellulam: MURI_LATUS_* */

    /* a muri_struere (NIHIL / 0 si murus manu factus) */
       MuriVia* via;
           f64  passus;         /* longitudo loci vera */
           s32  basis;          /* ordines: ordo 0 in altitudine
                                 * basis * ordo_altitudo incipit */
           f64 ordo_altitudo;

    /* a muri_struere, si arcus, anguli, pes aut fines recti
     * petuntur (aliter
     * NIHIL / 0) */
              s32  arcus_numerus;
 MuriArcusPositus* arcus;
              s32  cunei_numerus;
       MuriCuneus* cunei;
       MuriSectio* sectiones;   /* ordo * loci + locus */
              f64* humi;        /* muri_pes.h: lineae IV */
              s32  humi_puncta;
              f64  mersio;
              s32* fulcra;      /* bina per idem: cellula (stratum 0);
                                 * -I nulla, -II ut altera */
} Murus;

nomen structura {
    i32 stantes;
    i32 lapsae;
    i32 ablatae;
} MuriSumma;

/*
 * muri_creare - murum vacuum: series omnes allocatae et nullae,
 * aetas -I. Vocans deinde campos, locos, genera, status et robur
 * implet.
 *
 * Redde: NIHIL si piscina NIHIL, loci aut ordines non positivi, aut
 *        memoria deficit
 */
Murus*
muri_creare (
    Piscina* piscina,
        s32  loci,
        s32  ordines);

/* granitum: lapis solus adhuc cogitatus */
MuriLapis
muri_lapis_granitum (
    vacuum);

/* saxum arenarium et calcarium: coniecturae officinae de colore et
 * robore, ad rem temptandam */
MuriLapis
muri_lapis_arenarius (
    vacuum);

MuriLapis
muri_lapis_calcarius (
    vacuum);

/* praecepta officinae ordinaria (granitum, XII ordines, crassitudo
 * V, turres VI, pinnae II, fasciae latericiae) */
MuriPraecepta
muri_praecepta_ordinaria (
    vacuum);

/*
 * muri_viam_ducere - viam e_x consilio: cursus recti inter angulos, et
 * circa quamque turrim latus, arcus, latus. Turris sola: circulus
 * totus cum ostio et fenestris.
 *
 * Redde: FALSUM si argumentum NIHIL, vertices pauciores quam II aut
 *        plures quam MURI_VERTICES_MAXIMI, fenestra in cursu qui non
 *        est aut extra eum, aut segmenta (foramina) non capiunt.
 *        Arcus muri_struere probat
 */
b32
muri_viam_ducere (
    constans MuriConsilium* consilium,
    constans MuriPraecepta* praecepta,
                   MuriVia* via);

/* punctum in facie exteriore ad s intra segmentum, et via intro */
vacuum
muri_in_via (
    constans MuriSegmentum* segmentum,
                       f64  s,
                       f64* x,
                       f64* z,
                       f64* n_x,
                       f64* n_z);

/*
 * muri_struere - murum totum e_x consilio: via, loci, cellulae
 * (genera, status, robur), fulcra locorum. Quod stare numquam potuit
 * tollitur. Aetas -I: vocans muri_incipere vocat. Campus ruinae
 * numerum VERUM tenet (murus brevis tertiam partem accipit).
 *
 * Redde: NIHIL si argumentum NIHIL, via duci non potest, aut memoria
 *        deficit
 */
Murus*
muri_struere (
                   Piscina* piscina,
    constans MuriConsilium* consilium,
    constans MuriPraecepta* praecepta,
              MuriAltitudo  altitudo,
                    vacuum* datum);

/* index cellulae; argumenta intra fines esse debent */
s32
muri_cellula (
    constans Murus* m,
               s32  ordo,
               s32  locus,
               s32  stratum);

/* cellula cunei (index in Murus.cunei) */
s32
muri_cuneus (
    constans Murus* m,
               s32  cuneus,
               s32  stratum);

/* quot cellulae sint, cuneis inclusis: longitudo serierum "per
 * cellulam" */
s32
muri_cellulae (
    constans Murus* m);

/*
 * muri_incipere - aetas 0: lineae lentae umoris et raptorum e_x
 * semine, damnum nullum. Status NON mutatur (quod stare numquam
 * potuit iam a vocante sublatum esse debet).
 *
 * Redde: FALSUM si m NIHIL
 */
b32
muri_incipere (
    Murus* m);

/*
 * muri_aetatem_agere - aetatem proximam agere (tempestas, rapina,
 * ruinae, sustentatio)
 *
 * Redde: FALSUM si m NIHIL, muri_incipere non vocatum, aut aetas iam
 *        MURI_AETATES
 */
b32
muri_aetatem_agere (
    Murus* m);

/*
 * muri_sustinere - regula sustentationis donec nihil mutatur.
 * Cellula stat si in stante aut sepulta iacet (sed dimidio lecto non
 * plus tribus ordinibus continuis), aut limen superum est utroque fine
 * cursus sui fultum, aut facies in nucleo stante pendens super non
 * plus duos ordines amissos. Cunei: arcus totus stat, aut soli imi
 * (intra triginta gradus) super pedem suum continui.
 *
 * Redde: quot cellulae lapsae sint (0 si m NIHIL)
 */
i32
muri_sustinere (
    Murus* m);

/* stantes, lapsae, ablatae nunc; argumentum NIHIL: nihil fit */
vacuum
muri_numerare (
    constans Murus* m,
         MuriSumma* summa);

/*
 * muri_rudera - quam alte rudera ad utramque faciem iaceant, per
 * locum
 *
 * Ex cellulis LAPSIS (ablatae rudera non relinquunt): quaeque partem
 * crassitudinis suae dat, foras aut intro secundum latus quo ruina
 * eam iecit (Murus.latus) aut stratum suum; ter per vicinos lenitur;
 * acervus ad triginta quinque fere gradus, non altior VIII.
 *
 * @copia: 0 .. C, quantum ruderum relictum sit (ordinarium LV)
 * @foris, @intus: m->loci numeri scribuntur
 *
 * Redde: FALSUM si argumentum NIHIL aut murus sine via
 */
b32
muri_rudera (
    constans Murus* m,
               s32  copia,
               f64* foris,
               f64* intus);

/* digestum statuum (FNV-1a XXXII bitorum); 0 si m NIHIL */
i32
muri_digestum (
    constans Murus* m);

#endif /* MURI_H */
