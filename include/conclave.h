/* conclave.h - CONCLAVE: locus interior domus ut mundus parvus suus.
 * CONSILIUM solum, numeri integri: quae res ubi stent, ubi ianua et
 * fenestrae, unde lux veniat, quo oculus spectet
 *
 * Nihil pingitur et oppidum nescitur: vocans mensuras domus, aperturas
 * parietis et MUNUS dat (oppidum_conclave.h), stilus res pingit
 * (conclave_statua.h), ludus corpus ducit. Munus novum = functio una
 * hic; stilus novus = plagula alia.
 *
 * AXES: partes CONCLAVE_UNITATIS. x secundum parietem ianuae (dextra
 * eius qui e via domum spectat), y sursum (pavimentum 0), z FORAS a
 * facie intima parietis ianuae: conclave a z = 0 ad z = -profunditas
 * iacet. Iidem axes ac faciei domus.
 *
 * OCULUS in dato est: genus novum (prima persona) ianuam non mutat.
 *
 * Semen idem et petitio eadem, conclave idem in omni machina.
 *
 * USUS:
 *   conclave_petitio_ordinaria(&p);  p.semen = ...; p.ianua = ...;
 *   si (conclave_disponere(&p, &c)) ... c.res[k] ...
 */
#ifndef CONCLAVE_H
#define CONCLAVE_H

/* <aedilis corpus="lib/conclave.c"/> */

#include "latina.h"

#define CONCLAVE_UNITAS             LXIV
#define CONCLAVE_APERTURAE_MAXIMAE  VIII
#define CONCLAVE_RES_MAXIMAE        XL
#define CONCLAVE_LUCES_MAXIMAE      VIII

/* fines mensurarum: petitio extra eos cogitur */
#define CONCLAVE_LATITUDO_MINIMA    480      /* VII et dimidia */
#define CONCLAVE_LATITUDO_MAXIMA    704
#define CONCLAVE_PROFUNDITAS_MINIMA 576      /* IX */
#define CONCLAVE_PROFUNDITAS_MAXIMA 704

enumeratio {
    CONCLAVE_PISTRINUM = 0,
    CONCLAVE_DOMUS,          /* ubi quis habitat */
    CONCLAVE_FERRARIA,       /* officina fabri */
    CONCLAVE_CAUPONA,        /* ubi bibitur */
    CONCLAVE_MUNERUM
};

/* DOMUS: quis habitet; supellex ex eo est */
enumeratio {
    CONCLAVE_AGRICOLA = 0,
    CONCLAVE_TEXTRIX,
    CONCLAVE_VINITOR,
    CONCLAVE_FAMILIA,        /* cum infante */
    CONCLAVE_SCRIBA,
    CONCLAVE_VIDUA,
    CONCLAVE_HABITATORUM
};

/* quomodo conclave videatur */
enumeratio {
    CONCLAVE_OCULUS_OBLIQUUS = 0,   /* desuper, parietes proximi secti,
                                     * nigrum circa */
    CONCLAVE_OCULUS_PRIMUS          /* ex oculis personae */
};

/* apertura parietis ianuae */
nomen structura {
    s32 x;               /* medium */
    s32 semi;
    s32 imum;
    s32 summum;
} ConclaveApertura;

nomen structura {
                 i32 semen;
                 s32 munus;
                 s32 habitator;      /* CONCLAVE_AGRICOLA ...; domus */
                 b32 focus;          /* fumarium est; aliter foculus */
                 s32 oculus;         /* CONCLAVE_OCULUS_* */
                 s32 latitudo;       /* intus */
                 s32 profunditas;
                 s32 altitudo;
    ConclaveApertura ianua;          /* imum 0 */
                 s32 fenestrarum;
    ConclaveApertura fenestrae[CONCLAVE_APERTURAE_MAXIMAE];
                 /* pistrinum: ubi foris os furni sit et ubi vendatur;
                  * -I: nusquam */
                 s32 furnus_x;
    ConclaveApertura taberna;        /* semi 0: nulla */
} ConclavePetitio;

enumeratio {
    CONCLAVE_FURNUS = 0,
    CONCLAVE_MENSA,          /* ubi subigitur */
    CONCLAVE_ALVEUS,         /* ubi massa crescit */
    CONCLAVE_TABERNA,        /* mensa sub apertura */
    CONCLAVE_PLUTEI,         /* panes */
    CONCLAVE_SACCI,
    CONCLAVE_DOLIUM,         /* aqua */
    CONCLAVE_LIGNA,
    CONCLAVE_LECTUS,
    CONCLAVE_ARCA,
    CONCLAVE_SCAMNUM,
    CONCLAVE_CRUX,           /* in pariete, lucerna sub ea */
    CONCLAVE_OLLAE,          /* in pariete */
    CONCLAVE_ALLIUM,         /* in pariete */
    CONCLAVE_PALA,           /* ad parietem inclinata */
    CONCLAVE_SCOPAE,
    CONCLAVE_TAPETE,
    CONCLAVE_CORBIS,
    CONCLAVE_FOCUS,          /* sub fumario */
    CONCLAVE_FOCULUS,        /* aeneus, sine fumario */
    CONCLAVE_MENSA_CENAE,
    CONCLAVE_ARMARIUM,
    CONCLAVE_VASARIUM,       /* plutei cum vasis */
    CONCLAVE_LIBRI,
    CONCLAVE_SCRINIUM,       /* ubi scribitur */
    CONCLAVE_TELA,
    CONCLAVE_LANAE,          /* corbes lanae */
    CONCLAVE_CUPAE,
    CONCLAVE_CUNAE,
    CONCLAVE_SELLA,
    CONCLAVE_INSTRUMENTA,    /* agri, in pariete */
    CONCLAVE_HERBAE,         /* siccantur, in pariete */
    CONCLAVE_FELIS,          /* dormit */
    CONCLAVE_FORNAX,         /* fabri, cum folle */
    CONCLAVE_INCUS,
    CONCLAVE_LACUS,          /* ubi ferrum tinguitur */
    CONCLAVE_CARBONES,
    CONCLAVE_FERRAMENTA,     /* instrumenta fabri, in pariete */
    CONCLAVE_MENSA_FABRI,
    CONCLAVE_ABACUS,         /* ubi caupo vinum dat */
    CONCLAVE_RERUM
};

/* quo res spectet: +z (ad ianuam), +x, -z, -x */
nomen structura {
    s32 genus;
    s32 x;               /* medium vestigii */
    s32 y;               /* pes */
    s32 z;
    s32 gyrus;           /* 0 .. III */
    s32 semi;            /* secundum latus suum */
    s32 profunda;        /* dimidia, quo spectat */
    s32 altitudo;
    b32 solida;          /* corpus obstat */
    i32 semen;
} ConclaveRes;

enumeratio {
    CONCLAVE_LUX_IGNIS = 0,   /* dum furnus ardet */
    CONCLAVE_LUX_LUCERNA,     /* accenditur cum obscurum est */
    CONCLAVE_LUX_PERPETUA,    /* ante crucem */
    CONCLAVE_LUX_FENESTRAE    /* caelum per aperturam */
};

nomen structura {
    s32 genus;
    s32 x;
    s32 y;
    s32 z;
    s32 radius;
    s32 color[III];      /* partes millesimae; vis in eis est. FENESTRAE:
                          * nihil (caelum foris eam dat) */
    s32 micat;           /* quantum flamma vacillet, millesimae visu */
} ConclaveLux;

nomen structura {
     ConclavePetitio petitio;        /* mensurae coactae */
                 s32 latus;          /* -I aut I: ubi paries lateralis
                                      * qui VIDETUR; oculus contra */
    /* SUGGESTUS in fundo: rupes ibi altior est */
                 s32 suggestus_z;    /* margo; ab eo ad fundum */
                 s32 suggestus_y;
                 s32 scalae_x;       /* medium */
                 s32 scalae_semi;
                 s32 scalae_z;       /* pes earum, supra suggestus_z */
                 s32 graduum;
                 s32 rerum;
         ConclaveRes res[CONCLAVE_RES_MAXIMAE];
                 s32 lucum;
         ConclaveLux luces[CONCLAVE_LUCES_MAXIMAE];
    /* ubi persona intrans stet; spectat ad -z */
                 s32 introitus_x;
                 s32 introitus_z;
} Conclave;

/* pistrinum mediocre: ianua in medio, fenestra una, taberna, furnus */
vacuum
conclave_petitio_ordinaria (
    ConclavePetitio* p);

/*
 * conclave_disponere
 *
 * Redde: FALSUM si argumentum NIHIL, munus ignotum aut res nimis multae
 */
b32
conclave_disponere (
    constans ConclavePetitio* petitio,
                    Conclave* exitus);

/* vestigium rei in axibus conclavis: semiaxes x et z */
vacuum
conclave_vestigium (
    constans ConclaveRes* r,
                     s32* semi_x,
                     s32* semi_z);

/* altitudo pavimenti (scalis et suggestu inclusis), rebus omissis */
s32
conclave_pavimentum (
    constans Conclave* c,
                  s32  x,
                  s32  z);

/* res solidae quae se tangunt, conclave egrediuntur, ante ianuam aut
 * scalas stant: summa, 0 esse debet */
s32
conclave_iudicare (
    constans Conclave* c);

#endif /* CONCLAVE_H */
