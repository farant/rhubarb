/* hypogeum.h - HYPOGEUM: consilium soli subterranei sub castello
 *
 * Ex semine insulae, quadro castelli et profunditate cubicula, ostia,
 * porta clausa, clavis et trochlea fiunt; deinde incolae
 * distribuuntur. Consilium solum: neque pictura, neque fenestra, neque
 * statua, neque pugna.
 *
 * SEMINA DUO. Structura ex semine, quadro, profunditate SOLIS pendet.
 * Incolae ex structura ipsa, numero descensuum et moribus: descensus
 * alius incolas mutat, nihil aliud.
 *
 * STRUCTURA (leges, non mores: mutatae sola iam visa mutarent)
 *   - VII .. IX cubicula in craticula IV x III; ostia inter quadra
 *     latere communi iuncta
 *   - ostium unum PORTA est; ultra eam II aut III cubicula, scala citra
 *   - DEMERSUM: cubiculum primum ultra portam (ibi scala obstructa in
 *     solum inferius); numquam trochleae
 *   - TROCHLEA: ultra portam, a porta remotissimum (ostiis numeratis;
 *     inter paria minimus index)
 *   - CLAVIS citra portam: neque in cubiculo scalae neque in VESTIBULO
 *     (cubiculo ante portam), neque in ulla via brevissima a scala ad
 *     vestibulum. Vestibulum ipsum numquam scalam habet
 *   - ostia addita I aut II ansas faciunt, semper intra partem unam:
 *     nulla ansa portam circumit
 *
 *   - ADDITA: cubicula I .. III in quadris liberis citra portam, ostio
 *     uno (ergo voluntaria): SACELLUM sanat, THESAURUS custodes et
 *     arcam habet, SALTUS pulpita super hiatum
 *   - ARENA: solo tertio quoque quadrum alterum trochleae, sine muro;
 *     a solo ARENAE_MAGNAE cum ALIS duabus: quadra IV, aula una
 *   - AULA MAGNA: a solo AULAE_PRIMA, ubi arena non est: quadra IV
 *     citra portam sine muris ('magnum'), numquam scala; ibi turba est
 *   - FORMAE cubiculorum, et ostium 'amplum' quod murum nullum habet:
 *     vide hypogeum_partes.h. Nulla via necessaria saltum poscit
 *
 * MENSURAE integrae: quadrum HYPOGEUM_LATUS unitatum, origo soli in
 * angulo quadri (0, 0), x ad dextram, z deorsum. Numeri integri soli:
 * eadem data idem solum in omni machina.
 *
 * USUS:
 *   HypogeumMores mores = hypogeum_mores_ordinarii();
 *   si (   hypogeum_struere(semen, x, z, I, &solum, &vitium)
 *       && hypogeum_incolas_distribuere(&solum, &mores, descensus,
 *              &incolae, &vitium)) ...
 *   aliter: hypogeum_vitium_textus(vitium)
 */
#ifndef HYPOGEUM_H
#define HYPOGEUM_H

/* <aedilis corpus="lib/hypogeum.c"/> */

#include "latina.h"
#include "chorda.h"
#include "piscina.h"

#define HYPOGEUM_COLUMNAE            4
#define HYPOGEUM_ORDINES             3
#define HYPOGEUM_QUADRA              12     /* columnae x ordines */
#define HYPOGEUM_LATUS               12     /* unitates per quadrum */
#define HYPOGEUM_CUBICULA_MINIMA     7
#define HYPOGEUM_PRIMA_MAXIMA        9      /* sine additis */
#define HYPOGEUM_CUBICULA_MAXIMA     12
#define HYPOGEUM_ADDITA_MAXIMA       3
#define HYPOGEUM_ARENAE_PERIODUS     3      /* soli tertii cuiusque */
#define HYPOGEUM_ARENAE_MAGNAE       6      /* ab hoc solo */
#define HYPOGEUM_AULAE_PRIMA         4      /* ab hoc solo */
#define HYPOGEUM_AULAE_QUADRA        4
#define HYPOGEUM_SALTUS_FORMAE       3      /* et totidem inversae */
#define HYPOGEUM_ABEST               (-1)   /* index cubiculi */
#define HYPOGEUM_ULTRA_MINIMA        2      /* cubicula ultra portam */
#define HYPOGEUM_ULTRA_MAXIMA        3
#define HYPOGEUM_ANSAE_MAXIMAE       2
#define HYPOGEUM_OSTIA_MAXIMA        14     /* XII - I + ansae, arena */
#define HYPOGEUM_CONATUS_MAXIMI      256
/* cubicula sine munere: numerus primorum minus V munera */
#define HYPOGEUM_COMMUNIA_MAXIMA     4
#define HYPOGEUM_FUNGI_MAXIMI      8      /* per cubiculum */
#define HYPOGEUM_LIMI_MAXIMI         4
#define HYPOGEUM_INCOLAE_MAXIMI      132    /* XI cubicula plena */

nomen enumeratio {
    HYPOGEUM_COMMUNE = ZEPHYRUM,
    HYPOGEUM_SCALA,
    HYPOGEUM_VESTIBULUM,
    HYPOGEUM_CLAVIS,
    HYPOGEUM_DEMERSUM,
    HYPOGEUM_TROCHLEA,
    HYPOGEUM_SACELLUM,
    HYPOGEUM_THESAURUS,
    HYPOGEUM_SALTUS,
    HYPOGEUM_ARENA,
    HYPOGEUM_CASTRA,                  /* mercator: hypogeum_castra.h */
    HYPOGEUM_ALA                      /* arenae magnae pars */
} HypogeumMunus;

nomen enumeratio {
    HYPOGEUM_PLANA = ZEPHYRUM,
    HYPOGEUM_COLUMNATA,
    HYPOGEUM_ANGUSTA,                 /* ostia II adversa solum */
    HYPOGEUM_PULPITA,
    HYPOGEUM_PONTES                   /* super hiatum */
} HypogeumForma;

nomen enumeratio {
    HYPOGEUM_BENE = ZEPHYRUM,
    HYPOGEUM_VITIUM_ARGUMENTUM,       /* NIHIL datum */
    HYPOGEUM_VITIUM_PROFUNDITAS,      /* infra I */
    HYPOGEUM_VITIUM_CONATUS,          /* CONATUS_MAXIMI consumpti */
    HYPOGEUM_VITIUM_DESCENSUS,        /* infra 0 */
    HYPOGEUM_VITIUM_SOLUM,            /* non ex hypogeum_struere */
    HYPOGEUM_VITIUM_MORES,            /* numerus extra fines */
    HYPOGEUM_VITIUM_LOCUS             /* incolae in cubiculum non
                                       * capiuntur */
} HypogeumVitium;

#define HYPOGEUM_DOLIA  3             /* in cubiculo, maxima */

nomen structura {
              s32 quadrum_x;          /* 0 .. COLUMNAE - I */
              s32 quadrum_z;          /* 0 .. ORDINES - I */
    HypogeumMunus munus;
    HypogeumForma forma;
              s32 varietas;           /* formae; sensus in partibus */
              s32 dolia;              /* quot; 0 .. HYPOGEUM_DOLIA */
              s32 dolii_locus;        /* 0 .. III: a quo loco */
              b32 magnum;             /* pars aulae magnae */
} HypogeumCubiculum;

/* cubiculum a semper minor index quam b. Locus: medium lateris
 * communis, in unitatibus soli */
nomen structura {
    s32 a;
    s32 b;
    s32 x;
    s32 z;
    b32 amplum;                       /* sine muro: aula una */
} HypogeumOstium;

/* cubicula ordine quadrorum (z, deinde x), ostia ordine (a, b) */
nomen structura {
                  s64 semen;
                  s32 castellum_x;
                  s32 castellum_z;
                  s32 profunditas;
                  s32 cubiculorum;
    HypogeumCubiculum cubicula[HYPOGEUM_CUBICULA_MAXIMA];
                  s32 ostiorum;
       HypogeumOstium ostia[HYPOGEUM_OSTIA_MAXIMA];
                  s32 porta;          /* index ostii */
    /* indices cubiculorum */
                  s32 scala;
                  s32 vestibulum;
                  s32 clavis;
                  s32 demersum;
                  s32 trochlea;
    /* addita: HYPOGEUM_ABEST licet */
                  s32 sacellum;
                  s32 thesaurus;
                  s32 saltus;
                  s32 arena;
                  s32 conatus;        /* quot temptati sint; notitia */
} Hypogeum;


/* ==================================================
 * Mores: numeri incolarum
 * ================================================== */

/* quot in cubiculo sint */
nomen structura {
    s32 fungi;
    s32 limi;
} HypogeumPortio;

/* Scala, sacellum, saltus portionem non habent: ibi nemo umquam est */
nomen structura {
    HypogeumPortio vestibulum;
    HypogeumPortio clavis;
    HypogeumPortio demersum;
    HypogeumPortio trochlea;
    HypogeumPortio thesaurus;
    HypogeumPortio arena;
    HypogeumPortio pontes;            /* commune super hiatum */
    HypogeumPortio aula;              /* quadrum quodque aulae magnae */
    /* cubicula communia sunt II .. IV: tot primae portiones sumuntur
     * et quoque descensu inter ea miscentur */
    HypogeumPortio communia[HYPOGEUM_COMMUNIA_MAXIMA];
    /* tot fungi cubiculi uni lusori; ceteri 'duorum' notantur */
               s32 fungi_soli;
    /* sors remedii: numerator / denominator */
               s32 remedii_numerator;
               s32 remedii_denominator;
    /* loca, in unitatibus */
               s32 margo;             /* a latere quadri */
               s32 spatium;           /* inter incolas, et a re media */
               s32 spatium_ostii;     /* a medio ostii */
    /* dolia ardentia; solum haec numeros non legit, lusus legit */
               s32 dolii_mora;        /* gradus ab ictu */
               s32 dolii_radius;      /* in quartis unitatis */
               s32 dolii_damnum;      /* creaturis, in medio */
               s32 dolii_damnum_athletae;  /* 0: tuti */
} HypogeumMores;

nomen enumeratio {
    HYPOGEUM_FUNGUS = ZEPHYRUM,
    HYPOGEUM_LIMUS
} HypogeumGenus;

nomen structura {
    HypogeumGenus genus;
              s32 cubiculum;
              s32 x;                  /* in unitatibus soli */
              s32 z;
              b32 duorum;             /* solum cum duobus lusoribus */
    /* victus remedium relinquit? Fungus: [0]. Limus in duos parvos
     * scinditur: responsum utriusque */
              b32 remedia[II];
} HypogeumIncola;

/* ordine cubiculorum; in cubiculo fungi, deinde limi */
nomen structura {
               s32 descensus;
               s32 numerus;
    HypogeumIncola incolae[HYPOGEUM_INCOLAE_MAXIMI];
               s32 conatus;           /* cubiculi difficillimi */
} HypogeumIncolae;

HypogeumMores
hypogeum_mores_ordinarii (vacuum);


/* ==================================================
 * Actiones
 * ================================================== */

/*
 * hypogeum_struere - cubicula, ostia, portam, clavem, trochleam
 *
 * @profunditas: I et ultra
 * @exitus: si vitium, totus nullus
 * @vitium: NIHIL licet
 *
 * Redde: FALSUM si vitium
 */
b32
hypogeum_struere (
               s64  semen,
               s32  castellum_x,
               s32  castellum_z,
               s32  profunditas,
          Hypogeum* exitus,
    HypogeumVitium* vitium);

/*
 * hypogeum_incolas_distribuere - incolas cum locis et remediis
 *
 * @descensus: quotiens lusores descenderint (0 et ultra)
 * @exitus: si vitium, totus nullus
 * @vitium: NIHIL licet
 *
 * Redde: FALSUM si vitium
 */
b32
hypogeum_incolas_distribuere (
         constans Hypogeum* solum,
    constans HypogeumMores* mores,
                       s32  descensus,
           HypogeumIncolae* exitus,
            HypogeumVitium* vitium);

/* medium cubiculi in unitatibus soli: ibi scala, clavis, trochlea */
vacuum
hypogeum_medium (
    constans Hypogeum* solum,
                  s32  cubiculum,
                  s32* x,
                  s32* z);

/* arena, alae, trochlea si arena adest: aula custodis una */
b32
hypogeum_in_arena (
    constans Hypogeum* solum,
                  s32  cubiculum);

/* titulus muneris ("SCALA" ...); COMMUNE: "" */
constans character*
hypogeum_munus_titulus (
    HypogeumMunus munus);

/* causa hominibus legenda */
constans character*
hypogeum_vitium_textus (
    HypogeumVitium vitium);

/* tabula literis picta. @incolae: NIHIL licet */
chorda
hypogeum_mappam_scribere (
           constans Hypogeum* solum,
    constans HypogeumIncolae* incolae,
                     Piscina* piscina);

#endif /* HYPOGEUM_H */
