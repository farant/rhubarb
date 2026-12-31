/* munia.h - MUNIA locorum: quid locus faciat, quid poscat, quid det, ubi
 * stare velit, quis ibi quid agat, quae vestigia relinquat
 *
 * Locus (puteus, pistrinum ...) hic DATUM est sine forma: nihil pingitur
 * et vicus nullus noscitur. Vocans SEDES dat (ubi quid stare possit) et
 * FORMAS (quantum spatii stilus eius cuique parti poscat); modulus loca
 * ponit, copias nectit, mandata scribit. Stilus alius, munia eadem.
 *
 * LEGES:
 *   - Quisque locus sedem optimam capit secundum leges generis sui;
 *     sedes ubi partes necessariae non stant recusatur.
 *   - Copiae SEMEL nectuntur, cum vicus fit: quidquid locus poscit aut
 *     locus proximus dat, aut locus novus additur, aut foris advehitur.
 *     Panis singuli non numerantur.
 *   - Locus VIGET si accensus est et omnes copiae eius veniunt:
 *     munia_accendere et munia_aliunde hoc ludo durante mutant.
 *
 * UNITATES: integrae, LXIV = unitas mundi I. Directiones longitudinis
 * MUNIA_DIRECTIO. Axes sedis: t secundum parietem a sinistra (foris
 * spectanti dextra eius est), d a pariete foras. Sedes libera: (0, 0)
 * medium. Semen idem et sedes eaedem, munia eadem in omni machina.
 *
 * USUS:
 *   m = munia_struere(piscina, &petitio);
 *   m->loci[k].partes[..], .stationes[..]; m->mandata[..]
 */
#ifndef MUNIA_H
#define MUNIA_H

/* <aedilis corpus="lib/munia.c"/> */

#include "latina.h"
#include "piscina.h"

#define MUNIA_UNITAS              LXIV
#define MUNIA_DIRECTIO            1024
#define MUNIA_VIS                 1024     /* vis plena vestigii */

#define MUNIA_PARTES_MAXIMAE      XII      /* loci unius */
#define MUNIA_STATIONES_MAXIMAE   VI
#define MUNIA_COPIAE_MAXIMAE      IV       /* poscit aut dat */
#define MUNIA_LEGES_MAXIMAE       IV
#define MUNIA_LOCI_MAXIMI         XXXII
#define MUNIA_NEXUS_MAXIMI        CXXVIII
#define MUNIA_MANDATA_MAXIMA      CXXVIII


/* ==================================================
 * Genera
 * ================================================== */

enumeratio {
    MUNIA_RES_AQUA = 0,
    MUNIA_RES_LIGNA,
    MUNIA_RES_FARINA,
    MUNIA_RES_PANIS,
    MUNIA_RES_CINIS,
    MUNIA_RES_CARBO,
    MUNIA_RES_FERRUM,
    MUNIA_RES_FERRAMENTA,      /* soleae, clavi, falces */
    MUNIA_RES_VINUM,
    MUNIA_RES_CENA,            /* cibus et potus in taberna */
    MUNIA_RES_OVA,
    MUNIA_RERUM
};

enumeratio {
    MUNIA_PUTEUS = 0,
    MUNIA_PISTRINUM,
    MUNIA_FERRARIA,            /* officina fabri */
    MUNIA_TABERNA,
    MUNIA_CHORS,               /* rustici, extra portam */
    MUNIA_GENERUM
};

enumeratio {
    MUNIA_SEDES_LIBERA = 0,    /* in area, undique aditur */
    MUNIA_SEDES_PARIES,        /* facies domus ad viam */
    MUNIA_SEDES_CHORS          /* extra muros: origo angulus aversus
                                * sinister, 'd' ad viam crescit */
};

/* distantiae sedis, partes unitatis; quo minor, eo propior */
enumeratio {
    MUNIA_AB_AREA = 0,
    MUNIA_A_PORTA,
    MUNIA_AB_AQUA,
    MUNIA_A_COMPITO,           /* ubi viae conveniunt */
    MUNIA_DISTANTIARUM
};

enumeratio {
    MUNIA_PARS_CAPUT_PUTEI = 0,
    MUNIA_PARS_ALVEUS,         /* labrum aquae, iumentis */
    MUNIA_PARS_SITULA,
    MUNIA_PARS_FURNUS,
    MUNIA_PARS_MENSA,          /* ubi venditur */
    MUNIA_PARS_PANES,
    MUNIA_PARS_SIGNUM,         /* pendet supra viam */
    MUNIA_PARS_LIGNA,
    MUNIA_PARS_SACCI,
    MUNIA_PARS_CINIS,
    MUNIA_PARS_FULIGO,         /* in pariete */
    MUNIA_PARS_HUMOR,          /* in pavimento */
    MUNIA_PARS_FUMUS,
    MUNIA_PARS_FORNAX,         /* fabri, sub fumario */
    MUNIA_PARS_INCUS,
    MUNIA_PARS_LACUS,          /* ubi ferrum tinguitur */
    MUNIA_PARS_CARBONES,
    MUNIA_PARS_ARMA,           /* instrumenta et venalia in pariete */
    MUNIA_PARS_DOLIA,          /* vini, in lignis iacentia */
    MUNIA_PARS_MENSULA,        /* cum sellis duabus */
    MUNIA_PARS_POCULA,
    MUNIA_PARS_LUCERNA,        /* in pariete */
    MUNIA_PARS_SAEPES,         /* circa chortem, ostio ad viam */
    MUNIA_PARS_META,           /* faeni circa malum */
    MUNIA_PARS_GALLINARIUM,
    MUNIA_PARS_FIMUS,
    MUNIA_PARS_CARRUS,
    MUNIA_PARTIUM
};

enumeratio {
    MUNIA_ACTIO_STAT = 0,
    MUNIA_ACTIO_HAURIT,
    MUNIA_ACTIO_SUBIGIT,
    MUNIA_ACTIO_COQUIT,
    MUNIA_ACTIO_VENDIT,
    MUNIA_ACTIO_EMIT,
    MUNIA_ACTIO_PORTAT,
    MUNIA_ACTIO_CALEFACIT,     /* ferrum in igne */
    MUNIA_ACTIO_TUNDIT,        /* in incude */
    MUNIA_ACTIO_MINISTRAT,     /* vinum e dolio promit */
    MUNIA_ACTIO_SEDET,         /* in sella: corpus muro propius */
    MUNIA_ACTIO_PASCIT,        /* gallinas */
    MUNIA_ACTIO_CUMULAT,       /* faenum */
    MUNIA_ACTIONUM
};

enumeratio {
    MUNIA_INSTRUMENTUM_NULLUM = 0,
    MUNIA_INSTRUMENTUM_SITULA,
    MUNIA_INSTRUMENTUM_PALA,       /* pistoris, longa */
    MUNIA_INSTRUMENTUM_CORBIS,
    MUNIA_INSTRUMENTUM_SACCUS,
    MUNIA_INSTRUMENTUM_FASCIS,     /* lignorum */
    MUNIA_INSTRUMENTUM_FORCEPS,
    MUNIA_INSTRUMENTUM_MALLEUS,
    MUNIA_INSTRUMENTUM_FURCA
};

/* quis agat */
enumeratio {
    MUNIA_MUNUS_VICINUS = 0,
    MUNIA_MUNUS_PISTOR,
    MUNIA_MUNUS_PUER,              /* pistoris */
    MUNIA_MUNUS_VECTOR,            /* foris advenit */
    MUNIA_MUNUS_FABER,
    MUNIA_MUNUS_CAUPO,
    MUNIA_MUNUS_RUSTICUS
};


/* ==================================================
 * Descriptio generis: datum solum
 * ================================================== */

enumeratio {
    MUNIA_LOCATIO_MEDIA = 0,   /* sedes libera: situs (t, d) */
    MUNIA_LOCATIO_PARIES,      /* ad parietem, 'ad' quam proxime */
    MUNIA_LOCATIO_HAERET       /* ad partem 'ad': (t, d) ab ea */
};

nomen structura {
    s32 genus;         /* MUNIA_PARS_* */
    s32 locatio;
    s32 ad;            /* index partis prioris; -I: ianua */
    s32 t;
    s32 d;
    b32 necessaria;    /* sine ea locus non stat */
    b32 viva;          /* solum dum locus viget: panes, fumus */
    s32 vis;           /* ordinaria; semen eam paulum mutat */
} MuniaPars;

enumeratio {
    MUNIA_VULTUS_PARTI = 0,
    MUNIA_VULTUS_VIAE,         /* iuxta partem, tergo ad parietem */
    MUNIA_VULTUS_LATERI        /* iuxta partem, ad medium eius */
};

/* ante partem 'pars', a cuius ora 'd' distat */
nomen structura {
    s32 munus;
    s32 actio;
    s32 instrumentum;
    s32 pars;
    s32 t;
    s32 d;
    s32 vultus;        /* MUNIA_VULTUS_* */
    s32 manus;         /* altitudo manuum operantium */
} MuniaOpus;

/* pondus > 0: prope esse vult; < 0: procul. Ultra 'finem' nihil refert */
nomen structura {
    s32 distantia;     /* MUNIA_AB_* */
    s32 finis;
    s32 pondus;
} MuniaLex;

nomen structura {
    constans character* titulus;      /* Anglice, relationibus */
                   s32  sedes;        /* MUNIA_SEDES_* */
                   s32  poscuntur;
                   s32  poscit[MUNIA_COPIAE_MAXIMAE];
                   s32  dantur;
                   s32  dat[MUNIA_COPIAE_MAXIMAE];
                   s32  legum;
              MuniaLex  leges[MUNIA_LEGES_MAXIMAE];
                   s32  partium;
             MuniaPars  partes[MUNIA_PARTES_MAXIMAE];
                   s32  operum;
             MuniaOpus  opera[MUNIA_STATIONES_MAXIMAE];
} MuniaDescriptio;

/* NIHIL extra genera */
constans MuniaDescriptio*
munia_descriptio (
    s32 genus);

/* tituli Anglici; "?" extra fines */
constans character*
munia_rei_titulus (
    s32 res);

constans character*
munia_partis_titulus (
    s32 pars);


/* ==================================================
 * Petitio
 * ================================================== */

nomen structura {
    s32 genus;           /* MUNIA_SEDES_* */
    s32 x;               /* origo axium: medium, aut angulus sinister */
    s32 y;
    s32 z;
    s32 d_x;             /* foras */
    s32 d_z;
    s32 longitudo;       /* parietis; liberae: radius vacuus */
    s32 profunditas;     /* quantum ante parietem occupari liceat */
    s32 altitudo;        /* parietis */
    s32 ianua[II];       /* t ianuae a .. ad; pares: nulla */
    s32 distantiae[MUNIA_DISTANTIARUM];
} MuniaSedes;

/* quantum spatii stilus parti det */
nomen structura {
    s32 semi;            /* dimidia latitudo secundum parietem */
    s32 profunditas;
    s32 altitudo;
} MuniaForma;

nomen structura {
                    i32  semen;
                    s32  sedium;
    constans MuniaSedes* sedes;
    constans MuniaForma* formae;     /* MUNIA_PARTIUM */
                    /* quot loca cuiusque generis vicus velit */
                    s32 copia[MUNIA_GENERUM];
                    s32 domuum;     /* quae panem et aquam petunt */
} MuniaPetitio;


/* ==================================================
 * Exitus
 * ================================================== */

nomen structura {
    s32 genus;
    s32 index;           /* in descriptione */
    s32 t;               /* medium */
    s32 d;               /* medium */
    s32 semi;
    s32 profunditas;     /* tota */
    s32 altitudo;
    b32 viva;
    s32 vis;             /* 0 .. MUNIA_VIS */
    i32 semen;
} MuniaPositura;

nomen structura {
    s32 x;
    s32 y;
    s32 z;
    s32 d_x;             /* quo spectet */
    s32 d_z;
    s32 munus;
    s32 actio;
    s32 instrumentum;
    s32 manus;
} MuniaStatio;

nomen structura {
              s32 genus;
              s32 sedes;
              s32 partium;
    MuniaPositura partes[MUNIA_PARTES_MAXIMAE];
              s32 stationum;
      MuniaStatio stationes[MUNIA_STATIONES_MAXIMAE];
              b32 additus;      /* non petitus: alius eum poposcit */
              b32 accensus;
              b32 viget;        /* accensus, et copiae veniunt */
} MuniaLocus;

#define MUNIA_FORIS   (-I)       /* per portam advehitur aut abit */
#define MUNIA_DOMUS   (-II)      /* domus vici */

nomen structura {
    s32 res;
    s32 a;               /* index loci aut MUNIA_FORIS */
    s32 ad;              /* index loci, MUNIA_DOMUS aut MUNIA_FORIS */
    b32 fluit;           /* fons viget */
} MuniaNexus;

/* iter cotidianum: rem a loco ad locum ferre */
nomen structura {
    s32 munus;
    s32 res;
    s32 instrumentum;
    s32 nexus;
    s32 a;               /* ut in nexu */
    s32 a_statio;        /* in loco 'a'; -I: porta */
    s32 ad;
    s32 ad_statio;       /* -I: ianua domus, aut porta */
    s32 domus;           /* 0 .. domuum - I; -I: nulla */
    s32 hora;            /* primi itineris, minuta diei */
    s32 vices;           /* per diem */
} MuniaMandatum;

nomen structura {
            i32  semen;
            s32  locorum;
     MuniaLocus* loci;
            s32  nexuum;
     MuniaNexus* nexus;
            s32  mandatorum;
  MuniaMandatum* mandata;
            b32  aliunde[MUNIA_RERUM];   /* an res foris veniat */
            s32  negata[MUNIA_GENERUM];  /* petita, sede carentia */
} Munia;

/*
 * munia_struere
 *
 * Redde: NIHIL si argumentum NIHIL aut memoria deficit. Loca quae sedem
 *        non inveniunt omittuntur (m->negata).
 */
Munia*
munia_struere (
                  Piscina* piscina,
    constans MuniaPetitio* petitio);

/*
 * munia_partes_disponere - partes generis in sede ponere
 *
 * Redde: numerus partium in 'exitu' (MUNIA_PARTES_MAXIMAE capiat);
 *        ZEPHYRUM si pars necessaria non stat
 */
s32
munia_partes_disponere (
                      s32  genus,
      constans MuniaSedes* sedes,
      constans MuniaForma* formae,
                      i32  semen,
            MuniaPositura* exitus);

/* punctum sedis (t, d) in axibus vocantis */
vacuum
munia_ad_mundum (
    constans MuniaSedes* sedes,
                    s32  t,
                    s32  d,
                    s32* x,
                    s32* z);

/* locum accendere aut exstinguere; quid ubique vigeat iterum
 * computatur. Redde: numerus locorum quorum status mutatus est */
s32
munia_accendere (
    Munia* m,
      s32  locus,
      b32  accensus);

/* res foris veniat necne (pons fractus, mola quieta). Redde: idem */
s32
munia_aliunde (
    Munia* m,
      s32  res,
      b32  venit);

/* an pars nunc videatur */
b32
munia_pars_apparet (
       constans MuniaLocus* locus,
    constans MuniaPositura* pars);

/* minuta diei 0 .. 1439: an mandatum hac hora incipiat; mandatum
 * cuius nexus non fluit numquam */
b32
munia_mandatum_instat (
            constans Munia* m,
    constans MuniaMandatum* mandatum,
                       s32  ab_hora,
                       s32  ad_horam);


/* ==================================================
 * Horae: minuta diei (extra 0 .. 1439: dies alius)
 * ================================================== */

/* an genus hac hora laboret aut pateat. Puteus et chors: tota luce */
b32
munia_laborat (
    s32 genus,
    s32 hora);

/* an genus ignem poscat qui per caminum fumat */
b32
munia_ignem_habet (
    s32 genus);

/* vis ignis loci hac hora, 0 .. MUNIA_VIS: paulatim crescit, lentius
 * decrescit. Locus qui non viget: 0 */
s32
munia_ignis (
    constans MuniaLocus* locus,
                    s32  hora);

/* idem de foco domus: vespere omnes, meridie et mane quaedam; quaeque
 * horas suas ex semine habet */
s32
munia_focus (
    i32 semen,
    s32 hora);

#endif /* MUNIA_H */
