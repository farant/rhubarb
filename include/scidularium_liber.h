/* scidularium_liber.h - LIBER SCIDULARUM: folia in anulis, quomodo
 * vertantur et flectantur
 *
 * Folium unum IV loculos in fronte et IV in tergo habet (II x II).
 * Folium k: pagina frontis 2k, pagina tergi 2k + I. Liber ad
 * APERTURAM a patet: folia 0 .. a - I a sinistra iacent, cetera a
 * dextra; videntur paginae 2a - I (sinistra) et 2a (dextra).
 *
 * Folium quodque positionem suam habet: 0 a dextra iacet, I a sinistra.
 * Plura simul verti possunt; folium posterius prius numquam
 * transgreditur. Folium digito aut mure tractum (liber_trahere) manum
 * sequitur, demissum (liber_demittere) secundum celeritatem suam cadit.
 *
 * FORMA: folium flectitur praecipue in margine et inter loculos;
 * scidulae ipsae paene rigidae sunt. Curva (liber_curva) est ordo
 * punctorum per latitudinem folii.
 *
 * SPATIUM: x dextrorsum, y sursum, z ad lectorem; centimetra. Dorsum
 * in x = 0, mensa in y = 0. Fenestram, picturam, sonum non novit: quod
 * audiendum est in EVENTIBUS dicit.
 */

#ifndef SCIDULARIUM_LIBER_H
#define SCIDULARIUM_LIBER_H

/* <aedilis nexus="purus"/> - clausura sine regula nexus */
/* <aedilis corpus="lib/scidularium_liber.c"/> */

#include "latina.h"

#define LIBRI_FOLIA_MAXIMA      XVI
#define LIBRI_LOCULI            IV        /* per paginam */
#define LIBRI_CURVAE_PUNCTA     XXXIII
#define LIBRI_EVENTUS_MAXIMI    XXXII

/* mensurae folii, a foraminibus; centimetra */
#define LIBRI_FOLII_MARGO       0.9f      /* intra foramina */
#define LIBRI_FOLII_LATITUDO    16.5f     /* ultra foramina */
#define LIBRI_FOLII_DIMIDIUM    10.8f     /* altitudinis */
#define LIBRI_SCIDULAE_LATITUDO 6.5f
#define LIBRI_SCIDULAE_ALTITUDO 9.75f
#define LIBRI_TABULAE_CRASSITUDO 0.35f    /* tegumenti */
#define LIBRI_DORSI_DIMIDIUM    1.9f

nomen enumeratio {
    LIBRI_EVENTUS_VERTITUR = ZEPHYRUM,    /* folium surgit */
    LIBRI_EVENTUS_CADIT,                  /* folium iacet */
    LIBRI_EVENTUS_TEGUMENTUM              /* tegumentum iacet */
} LiberEventusGenus;

nomen structura {
    LiberEventusGenus genus;
                  f32 vis;                /* 0 .. I */
                  f32 positio;            /* -I sinistra .. I dextra */
} LiberEventus;

nomen structura {
    f32 positio;        /* 0 a dextra .. I a sinistra */
    f32 celeritas;      /* per secundam */
    f32 flexus;         /* ora ante radicem (+) aut post eam */
    f32 angulus;        /* quantum angulus tractus oram praecedat */
    f32 mora;           /* secundae antequam surgat */
    b32 iacet;
} LiberFolium;

nomen structura {
     LiberFolium folia[LIBRI_FOLIA_MAXIMA];
             i32 foliorum;
             i32 apertura;                /* 0 .. foliorum */
             f32 tegumentum;              /* 0 clausum .. I apertum */
             f32 tegumenti_celeritas;
             b32 apertus;                 /* quo tegumentum eat */
             i32 tractum;                 /* folium; foliorum: nullum */
             f32 tractus;                 /* quo manus ducat */
             f32 anguli_latus;            /* I: ora ima trahitur, -I:
                                           * summa */
    LiberEventus eventus[LIBRI_EVENTUS_MAXIMI];
             i32 eventuum;
} Liber;

nomen structura {
    f32 x;
    f32 y;
    f32 dx;             /* directio a radice ad oram, longitudo I */
    f32 dy;
} LiberPunctum;

/* clausus. FALSUM si folia 0 aut nimis multa */
b32
liber_initiare (
    Liber* l,
      i32  foliorum);

/* statim, sine motu: ad picturas et initium */
vacuum
liber_ponere (
    Liber* l,
      i32  apertura,
      b32  apertus);

/* Aperturam petere: folia interiecta ordine surgunt. Extra fines:
 * proxima. Liber clausus aperitur */
vacuum
liber_petere (
    Liber* l,
      i32  apertura);

vacuum
liber_claudere (
    Liber* l);

/* Folium manu prehendere: VERUM si est quod verti possit. @dextrum:
 * ex pagina dextra (antrorsum), aliter ex sinistra. @imum: ad oram
 * imam prehensum */
b32
liber_prehendere (
    Liber* l,
      b32  dextrum,
      b32  imum);

/* manus folium prehensum ad @positionem ducit (0 .. I) */
vacuum
liber_trahere (
    Liber* l,
      f32  positio);

/* demittere: celeritas aut positio dicit quo cadat */
vacuum
liber_demittere (
    Liber* l);

b32
liber_trahitur (
    constans Liber* l);

/* omnia quiescunt */
b32
liber_quiescit (
    constans Liber* l);

/* @secundae: quaelibet; gradus interni breves */
vacuum
liber_gradi (
    Liber* l,
      f32  secundae);

/* centrum anulorum in sectione (pendet a tegumento) */
vacuum
liber_anulus (
    constans Liber* l,
               f32* x,
               f32* y,
               f32* radius);

/* Curva folii in ora @v (-I summa .. I ima): LIBRI_CURVAE_PUNCTA
 * puncta a s = -LIBRI_FOLII_MARGO ad s = LIBRI_FOLII_LATITUDO, aequis
 * intervallis */
vacuum
liber_curva (
    constans Liber* l,
               i32  folium,
               f32  v,
      LiberPunctum* puncta);

/* intervallum inter puncta curvae */
f32
liber_curvae_gradus (vacuum);

/* punctum folii in (s, z) */
LiberPunctum
liber_punctum (
    constans Liber* l,
               i32  folium,
               f32  s,
               f32  z);

/* Ubi loculus (0, I summi; II, III imi) in folio iaceat: fines
 * SCIDULAE. In tergo ordo a sinistra a s maximo incipit */
vacuum
liber_loculus (
    b32  tergum,
    i32  loculus,
    f32* s_initium,
    f32* s_finis,
    f32* z_initium,
    f32* z_finis);

/* ELECTIO: locus = pagina * IV + loculus. Motus in apertura praesenti;
 * trans marginem apertura petenda mutatur. Redde: locum novum */
i32
liber_locum_movere (
    Liber* l,
      i32  locus,
      s32  dextrorsum,
      s32  deorsum);

/* paginae aperturae: sinistra, dextra; paginarum numerus = 2 *
 * foliorum. Redde VERUM si locus in apertura petita est */
b32
liber_locus_patet (
    constans Liber* l,
               i32  locus);

/* locus proximus in apertura petita (cum pagina versa est) */
i32
liber_locum_accommodare (
    constans Liber* l,
               i32  locus);

#endif /* SCIDULARIUM_LIBER_H */
