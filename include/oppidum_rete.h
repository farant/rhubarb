/* oppidum_rete.h - VIAE AMBULANDAE oppidi ut rete: puncta, itinera,
 * ianuae, stationes
 *
 * E consilio solo (oppidum.h) computatur: nihil pingitur, nulli numeri
 * fluitantes. Consilium idem, rete idem. Incolae in eo ambulant.
 *
 * UNITATES: situs, altitudines, latitudines in OPPIDUM_UNITAS partibus
 * (LXIV = unitas mundi I), axes oppidi (x dextra, z deorsum, y sursum).
 * Directiones d_x, d_z: longitudo OPPIDUM_RETIS_DIRECTIO.
 * y est superficies in qua pedes stant: pavimentum, gradus, via trita.
 */
#ifndef OPPIDUM_RETE_H
#define OPPIDUM_RETE_H

/* <aedilis corpus="lib/oppidum_rete.c"/> */

#include "latina.h"
#include "oppidum.h"
#include "piscina.h"

#define OPPIDUM_RETIS_DIRECTIO   1024

enumeratio {
    OPPIDUM_ITER_VIA = 0,
    OPPIDUM_ITER_SCALAE,     /* y inter fines recta; gradus veri ab ea
                              * gradu dimidio distant */
    OPPIDUM_ITER_PORTA,
    OPPIDUM_ITER_AREA,
    OPPIDUM_ITER_CARRARIA,
    OPPIDUM_ITER_SEMITA
};

/* itinera eius: vicini[primus .. primus + numerus - I] */
nomen structura {
    s32 x;
    s32 y;
    s32 z;
    s32 latitudo;        /* libera trans viam, punctum medium */
    s32 gradus;          /* OPPIDUM_GRADUS_* */
    s32 primus;
    s32 numerus;
} OppidumRetisPunctum;

/* utroque sensu ambulatur */
nomen structura {
    s32 a;
    s32 b;
    s32 genus;
    s32 longitudo;       /* secundum clivum */
    s32 latitudo;        /* angustissima */
    s32 clivus;          /* ascensus ab a ad b per 1024 plani */
    s32 caput;           /* altitudo libera sub arcu aut porta; 0:
                          * caelum */
    s32 gradus_altitudo; /* scalae; 0: nulli gradus */
} OppidumRetisIter;

/* limen medium in facie parietis; d ex aedificio in viam */
nomen structura {
    s32 x;
    s32 y;
    s32 z;
    s32 d_x;
    s32 d_z;
    s32 aedificium;      /* index in Oppidum.aedificia */
    s32 punctum;         /* recta ab eo ad limen via libera */
    s32 latitudo;        /* ostii */
    s32 altitudo;
} OppidumRetisIanua;

enumeratio {
    OPPIDUM_STATIO_AREA = 0,
    OPPIDUM_STATIO_IANUA,
    OPPIDUM_STATIO_ECCLESIA,
    OPPIDUM_STATIO_SPECULA,
    OPPIDUM_STATIO_PUTEUS,
    OPPIDUM_STATIO_PORTA     /* extra portam inferiorem, iuxta viam
                              * carrariam */
};

nomen structura {
    s32 x;
    s32 y;
    s32 z;
    s32 d_x;             /* quo spectet */
    s32 d_z;
    s32 genus;
    s32 punctum;
    s32 radius;          /* circulus liber */
    s32 par;             /* index socii quem spectat; -I: solus */
} OppidumRetisStatio;

nomen structura {
                    s32  punctorum;
    OppidumRetisPunctum* puncta;
                    s32  iterum;
       OppidumRetisIter* itinera;
                    s32* vicini;     /* II * iterum: indices itinerum */
                    s32  ianuarum;
      OppidumRetisIanua* ianuae;
                    s32  stationum;
     OppidumRetisStatio* stationes;
} OppidumRete;

/* ianua domus in facie: et rete et statua hanc legunt */
nomen structura {
    s32 x;
    s32 z;
    s32 d_x;
    s32 d_z;
    s32 pars;            /* 0 .. FIXUS_UNUM ab angulo sinistro */
    s32 columna;
    s32 columnae;
} OppidumIanuaSitus;

/*
 * oppidum_rete_struere
 *
 * Redde: NIHIL si argumentum NIHIL, rete capacitatem superat aut
 *        memoria deficit
 */
OppidumRete*
oppidum_rete_struere (
             Piscina* piscina,
    constans Oppidum* o);

/*
 * oppidum_ianuam_locare - ubi ianua domus (OPPIDUM_DOMUS) in facie stet;
 * arcus viae vitat si columna alia vacat
 *
 * @superior: facies ad viam superiorem; FALSUM: inferior
 *
 * Redde: FALSUM si facies ianuam non habet, aut si ante nullam columnam
 *        stari potest (domus in angulo portae)
 */
b32
oppidum_ianuam_locare (
              constans Oppidum* o,
    constans OppidumAedificium* a,
                           b32  superior,
             OppidumIanuaSitus* exitus);

/* an apertura parietis (semilatitudo 'semi', altitudines imum ..
 * summum) arcum viae tangat */
b32
oppidum_sub_arcu (
    constans Oppidum* o,
                 s32  x,
                 s32  z,
                 s32  semi,
                 s32  imum,
                 s32  summum);

/* viae solae, sine rebus minoribus (oppidum_apparatus.h): latitudines
 * nondum ab eis minutae */
OppidumRete*
oppidum_rete_nudum_struere (
             Piscina* piscina,
    constans Oppidum* o);

/* puteus in area: circulus OPPIDUM_PUTEI_RADIUS; area adsit */
#define OPPIDUM_PUTEI_RADIUS     LXIV

vacuum
oppidum_puteum_locare (
    constans Oppidum* o,
                 s32* x,
                 s32* z);

/* distantia puncti (x, z) a segmento */
s32
oppidum_a_segmento (
    s32 x,
    s32 z,
    s32 x0,
    s32 z0,
    s32 x1,
    s32 z1);

/* an circulus scalas tangat */
b32
oppidum_in_scalis (
    constans Oppidum* o,
                 s32  x,
                 s32  z,
                 s32  radius);

/* index aedificii quod punctum tenet; -I: nullum */
s32
oppidum_in_aedificio (
    constans Oppidum* o,
                 s32  x,
                 s32  z);

/* altitudo pavimenti viae 'via'; FALSUM si (x, z) extra eam */
b32
oppidum_viam_legere (
    constans Oppidum* o,
                 s32  via,
                 s32  x,
                 s32  z,
                 s32* y);

/* distantia a muro, aedificio aut puteo proximo ambulanti obstante; 0:
 * intra */
s32
oppidum_obstaculum (
    constans Oppidum* o,
                 s32  x,
                 s32  z);

/* vitia retis; omnia 0 esse debent praeter 'angusta' */
nomen structura {
    s32 disiuncta;       /* puncta a via carraria inattingibilia */
    s32 turres_clausae;  /* I si ianua turris non attingitur */
    s32 ianuae_clausae;  /* ianuae sine puncto attingibili */
    s32 in_muro;         /* puncta aut itinera muro propiora corpore */
    s32 stationes_malae; /* circulus non liber aut punctum
                          * inattingibile */
    s32 angusta;         /* itinera angustiora quam 1.3 unitates */
    s32 x;               /* vitium primum */
    s32 z;
    s32 vitia;           /* summa sine angustis */
} OppidumRetisIudicium;

/* Redde: FALSUM si argumentum NIHIL aut memoria deficit */
b32
oppidum_rete_iudicare (
                 Piscina* piscina,
        constans Oppidum* o,
    constans OppidumRete* r,
    OppidumRetisIudicium* exitus);

#endif /* OPPIDUM_RETE_H */
