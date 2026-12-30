/* scalprum.h - SCALPRUM: lusor litteram per ductus eius sequitur
 *
 * Iudicat solum: ubi mucro sit, quid incisum sit, quis tractus
 * sequatur. Nihil pingit, nihil sonat, tempus non novit nisi datum.
 * Mensurae ut in ductus.h: 0 .. DUCTUS_LATUS, y deorsum.
 *
 * NEMO CADIT. Tractus male ductus evanescit et iterum temptatur; post
 * SCALPRUM_EXPERIMENTA lenis attractio fortior fit. Littera finita
 * semper didicitur; elegantia I .. III notas dat.
 *
 * DUO MODI:
 *   LIBER    indicator (mus, digitus, stilus) ipse ducit: premere,
 *            movere, solvere. Linea incisa inter manum et viam veram
 *            iacet.
 *   DIRECTUS baculus directionem solam dat: mucro per viam it dum
 *            directio fere recta est, aliter exspectat.
 *
 * Arithmetica: + - * / et radix quadrata sola, ergo iudicium in omni
 * machina idem (vexilla: -ffp-contract=off).
 *
 * USUS:
 *   scalprum_litteram(&s, ductus_invenire(0x304B), NIHIL);
 *   scalprum_premere(&s, x, y); scalprum_movere(&s, x, y); ...
 *   s.incisa[0 .. s.incisorum) tractus currentis pingantur
 */

#ifndef SCALPRUM_H
#define SCALPRUM_H

/* <aedilis corpus="lib/scalprum.c"/> */

#include "latina.h"
#include "ductus.h"

#define SCALPRUM_INCISA_MAXIMA  1024
#define SCALPRUM_TRACTUS_MAXIMI VIII
#define SCALPRUM_EXPERIMENTA    III

nomen structura {
    f32 initium;            /* quam prope puncto primo premendum */
    f32 finis;              /* quantum in fine deesse possit */
    f32 sequela;            /* ultra hoc mucro exspectat */
    f32 erratio;            /* ultra hoc tractus evanescit */
    f32 fenestra;           /* quantum viae simul prospicitur */
    f32 attractio;          /* 0 manus sola .. 1 via vera sola */
    f32 attractio_auxilii;  /* post SCALPRUM_EXPERIMENTA */
    f32 celeritas;          /* DIRECTUS: unitates per secundam */
    f32 cosinus;            /* DIRECTUS: directio adhuc recta */
    f32 elegans_liber[II];      /* distantia media: II notae, III */
    f32 elegans_directus[II];   /* angulus medius (gradus) */
} ScalprumMores;

nomen enumeratio {
    SCALPRUM_NIHIL = ZEPHYRUM,
    SCALPRUM_COEPIT,        /* tractus inceptus */
    SCALPRUM_LONGE,         /* pressum procul ab initio */
    SCALPRUM_ERRAVIT,       /* tractus evanescat; incisa adhuc
                             * legi possunt usque ad premere */
    SCALPRUM_TRACTUS,       /* tractus perfectus (s->tractus iam
                             * proximus) */
    SCALPRUM_LITTERA        /* tractus ultimus perfectus */
} ScalprumEventus;

nomen structura {
    f32 x;
    f32 y;
    f32 via;                /* unitates ab initio tractus */
} ScalprumPunctum;

nomen structura {
             ScalprumMores  mores;
    constans DuctusLittera* littera;    /* NIHIL: nulla */
                       i32  tractus;    /* currens; = numerus: finita */
                       b32  incidit;
                       b32  directus;
                       f32  longitudo;  /* tractus currentis */
                       f32  passus;     /* inter puncta ductus */
                       f32  via;        /* mucro in via */
                       f32  aberratio_x;    /* manus a via, lente
                                             * discitur */
                       f32  aberratio_y;
                       f32  manus_x;    /* indicator ultimus */
                       f32  manus_y;
                       f32  summa;      /* distantiae aut anguli */
                       f32  pondus;
                       i32  experimenta;    /* tractus currentis */
           ScalprumPunctum  incisa[SCALPRUM_INCISA_MAXIMA];
                       i32  incisorum;
                       i32  notae[SCALPRUM_TRACTUS_MAXIMI];
} Scalprum;

ScalprumMores
scalprum_mores_ordinarii (vacuum);

/* @mores NIHIL: ordinarii */
vacuum
scalprum_litteram (
                  Scalprum* s,
    constans DuctusLittera* littera,
    constans ScalprumMores* mores);

b32
scalprum_finitum (
    constans Scalprum* s);

/* punctum viae tractus currentis (aut @tractus cuiusvis) */
vacuum
scalprum_viae_punctum (
    constans DuctusLittera* littera,
                       i32  tractus,
                       f32  via,
                       f32* x,
                       f32* y);

f32
scalprum_tractus_longitudo (
    constans DuctusLittera* littera,
                       i32  tractus);

/* LIBER */
ScalprumEventus
scalprum_premere (
    Scalprum* s,
         f32  x,
         f32  y);

ScalprumEventus
scalprum_movere (
    Scalprum* s,
         f32  x,
         f32  y);

ScalprumEventus
scalprum_solvere (
    Scalprum* s);

/* DIRECTUS: quoque gradu dum bulla tenetur. (dx, dy) baculus, y
 * DEORSUM, longitudo 0 .. 1; incipit ipse */
ScalprumEventus
scalprum_dirigere (
    Scalprum* s,
         f32  dx,
         f32  dy,
         f32  secundae);

/* tractum inceptum sine culpa relinquere (exitus, fenestra perdita) */
vacuum
scalprum_deserere (
    Scalprum* s);

/* I .. III, ex tractibus omnibus; ZEPHYRUM nondum finita */
i32
scalprum_notae (
    constans Scalprum* s);

#endif /* SCALPRUM_H */
