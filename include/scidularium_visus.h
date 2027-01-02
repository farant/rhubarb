/* scidularium_visus.h - LIBRI SCIDULARUM SPECTANDI: folia vertenda,
 * scidula una ante oculum, tegumenta, mensa, monita
 *
 * Conspectus totus sine fenestra et sine ansa: vocans eventus et tempus
 * dat, pingere iubet. Idem in bin/scidularium et intra ludum
 * (ambulator_nexus_scidulae.h).
 *
 * QUID IN LOCULIS SIT vocans dicit (scidularium_visum_inventa_ponere);
 * nisi dicit, omnis scidula cuius pictura adest inventa est.
 *
 * PARATIO in partes brevis secta est: scidularium_visum_parare pars una
 * per vocationem, ne ludus haereat.
 *
 * USUS:
 *   scidularium_visum_creare(v, &optiones, piscina);
 *   dum (scidularium_visum_parare(v)) { }
 *   eventum quemque:  scidularium_visum_eventum(v, &e, lat, alt);
 *   quoque quadro:    scidularium_visum_agere(v, secundae, lat, alt);
 *                     scidularium_visum_pingere(v, secundae);
 *   si (v->exeundum) ...
 *   scidularium_visum_solvere(v);      (* ante pictricem clausam *)
 *   scidularium_visum_destruere(v);
 */

#ifndef SCIDULARIUM_VISUS_H
#define SCIDULARIUM_VISUS_H

/* <aedilis corpus="lib/scidularium_visus.c"/> */

#include "latina.h"
#include "bibliotheca_rerum.h"
#include "eventus.h"
#include "imagines_schirmi.h"
#include "ligamina.h"
#include "moderamen.h"
#include "opifices.h"
#include "pictrix.h"
#include "piscina.h"
#include "scidularium_imago.h"
#include "scidularium_index.h"
#include "scidularium_liber.h"
#include "scidularium_pictura.h"
#include "sonitus.h"
#include "tituli_schirmi.h"

#define SCIDULARII_LIBRI      III
#define SCIDULARII_LOCI_LIBRI (SCIDULARII_PAGINAE * SCIDULARII_LOCULI)
#define SCIDULARII_TYPARIA    XII      /* picturae tegumenti unius */
#define SCIDULARII_CHARTAE  VIII    /* intra tabulas */
#define SCIDULARII_OPERA    LXIV     /* simul missa */
#define SCIDULARII_MENSA_NULLA M       /* mensa prima */

/* LIBRI ordine suo. Linguam addere: SCIDULARII_LIBRI, linea in tabula
 * (lib/scidularium_visus.c), scidulae/LINGUA.stml; ludus linguam ex
 * titulo agnoscit (ambulator_nexus_scidulae.c) */
nomen structura {
    constans character* lingua;     /* ut in scidulae/LINGUA.stml */
    constans character* nova;       /* nuntius ludi, Anglice */
} ScidulariumLingua;

externus constans ScidulariumLingua
    SCIDULARII_LINGUAE[SCIDULARII_LIBRI];

nomen enumeratio {
    SCIDULARII_ACTIO_AGE = ZEPHYRUM,
    SCIDULARII_ACTIO_RETRO,
    SCIDULARII_ACTIO_VERTE,
    SCIDULARII_ACTIO_VARIA,
    SCIDULARII_ACTIO_PRIOR,
    SCIDULARII_ACTIO_PROXIMA,
    SCIDULARII_ACTIO_LIBER,
    SCIDULARII_ACTIO_SURSUM,
    SCIDULARII_ACTIO_DEORSUM,
    SCIDULARII_ACTIO_SINISTRORSUM,
    SCIDULARII_ACTIO_DEXTRORSUM,
    SCIDULARII_ACTIO_RELEGE,
    SCIDULARII_ACTIO_MENSA,
    SCIDULARII_ACTIO_CHARTA,
    SCIDULARII_ACTIO_ROTA,                 /* deinde paria: -, + */
    SCIDULARII_ACTIO_ROTA_ULTIMA = SCIDULARII_ACTIO_ROTA + VII,
    SCIDULARII_ACTIO_ROTAS_REDDE,
    SCIDULARII_ACTIO_EXI,
    SCIDULARII_ACTIONES
} ScidulariumActio;

nomen enumeratio {
    SCIDULARII_SONUS_SURGIT = ZEPHYRUM,
    SCIDULARII_SONUS_CADIT,
    SCIDULARII_SONUS_TEGUMENTUM,
    SCIDULARII_SONUS_EXTRAHIT,
    SCIDULARII_SONUS_CONDIT,
    SCIDULARII_SONUS_VERTIT,
    SCIDULARII_SONI
} ScidulariumSonus;

nomen structura {
    constans character* titulus;
                   f32  lucrum;
      SonitusParametra  parametra;
} ScidulariumSonusForma;

/* chartae et pelliculae: strepitus breves */
externus constans ScidulariumSonusForma
    SCIDULARII_SONORUM_FORMAE[SCIDULARII_SONI];

nomen enumeratio {
    SCIDULARII_MONITUM_CLAUSUM = ZEPHYRUM,
    SCIDULARII_MONITUM_CLAUSUM_BACULO,
    SCIDULARII_MONITUM_PAGINAE,
    SCIDULARII_MONITUM_PAGINAE_BACULO,
    SCIDULARII_MONITUM_SCIDULA,
    SCIDULARII_MONITUM_SCIDULA_BACULO,
    SCIDULARII_MONITA
} ScidulariumMonitum;

/* rotae quibus typarium temptatur */
nomen enumeratio {
    SCIDULARII_ROTA_ATRAMENTUM = ZEPHYRUM,
    SCIDULARII_ROTA_GRANA,
    SCIDULARII_ROTA_LINEA,
    SCIDULARII_ROTA_PRESSURA,
    SCIDULARII_ROTAE
} ScidulariumRota;

nomen vacuum (*ScidulariumSonare)(
                vacuum* contextus,
      ScidulariumSonus  sonus,
                   f32  lucrum,
                   f32  positio);

/* estne @scidula libri @liber (SCIDULARII_LINGUAE) lusoris? */
nomen b32 (*ScidulariumInventa)(
              vacuum* contextus,
                 i32  liber,
    constans Scidula* scidula);

/* frons petita (scidularium_visum_frontem_petere) parata est; @frons
 * vocantis fit, ansa 0 si machina aut memoria negat */
nomen vacuum (*ScidulariumFronsParata)(
              vacuum* contextus,
                 i32  liber,
                 i32  locus,
      PictrixTextura  frons);

nomen structura {
                 Pictrix* pictrix;
        BibliothecaRerum* bibliotheca;
       ScidulariumSonare  sonare;           /* NIHIL: tacet */
      ScidulariumInventa  inventa;          /* NIHIL: omnes */
  ScidulariumFronsParata  frons_parata;     /* NIHIL: nullae petuntur */
                  vacuum* contextus;        /* omnium */
                     i32  operarii;         /* fila picturis legendis;
                                            * 0: statim in filo suo */
     constans character* radix;    /* ubi scidulae/ et linguae/ iacent;
                                   * NIHIL: hic */
     constans character* fontes[SCIDULARII_LIBRI]; /* NIHIL: index */
     constans character* picturae[SCIDULARII_TYPARIA]; /* tegumenti */
                    i32  picturarum;
                    i32  mensa;        /* aut SCIDULARII_MENSA_NULLA */
                    i32  tegumentum;
                    i32  charta;       /* I + numerus; 0: sua */
                    f32  gyrus;
                    b32  lineare;
                    b32  tempta;       /* rotae ostenduntur */
                    b32  ipse;         /* axes vocans ponit */
                    b32  in_ludo;      /* sine rotis et relectione;
                                        * ex libro clauso exitur */
} ScidulariumVisusOptiones;

/* liber unus */
nomen structura {
          ScidulariumIndex index;
           ScidulariumTypi typi;
                     Liber liber;
    ScidulariumLiberPictus pictus;
            PictrixTextura typaria[SCIDULARII_TYPARIA];
                       f32 rationes[SCIDULARII_TYPARIA];
                       i32 typariorum;
                       i32 typariorum_fontes[SCIDULARII_TYPARIA + I];
                       i32 typarium;
                       i32 charta;              /* chartarum: nulla */
                       b32 patebat;             /* ante mutationem */
            PictrixTextura frontes[SCIDULARII_LOCI_LIBRI]
                                  [SCIDULARII_PICTURAE];
                       b32 temptatae[SCIDULARII_LOCI_LIBRI]; /* iam
                                                 * lectae */
                       i32 ante[SCIDULARII_LOCI_LIBRI];  /* pictura
                                                 * prior */
                       i32 electus;
                       i32 apertura;            /* reditus */
} ScidulariumVisusLiber;

/* quo exitus operis eat */
nomen enumeratio {
    SCIDULARII_META_LOCI = ZEPHYRUM,
    SCIDULARII_META_UMBRAE,
    SCIDULARII_META_PROPINQUAE,
    SCIDULARII_META_VOCANTIS,
    SCIDULARII_META_CORII,          /* hinc: onerantur */
    SCIDULARII_META_MENSAE,
    SCIDULARII_META_MENSAE_ADDITAE,
    SCIDULARII_META_CHARTAE,
    SCIDULARII_META_TITULI,
    SCIDULARII_META_ORNAMENTORUM,
    SCIDULARII_META_TYPARII
} ScidulariumMeta;

nomen structura {
    OpificisTessera tessera;        /* 0: recusatum */
    ScidulariumMeta meta;
                b32 mortuum;        /* nemo iam exspectat */
                b32 adfuit;         /* fons legi potuit */
                i32 liber;
                i32 locus;
                i32 k;              /* pictura, mensa, typarium */
                i32 latus;
          character via[SCIDULARII_VIA + XXXII];
} ScidulariumOpusMissum;

nomen enumeratio {
    SCIDULARII_TRACTUS_NULLUS = ZEPHYRUM,
    SCIDULARII_TRACTUS_PRESSUS,
    SCIDULARII_TRACTUS_FOLII
} ScidulariumTractus;

nomen structura {
  ScidulariumVisusOptiones  optiones;
                   Piscina* piscina;
                   Piscina* quadri;
                   Piscina* officina;     /* picturae componuntur */
                   Pictrix* pictrix;
          BibliothecaRerum* bibliotheca;
                       i32  paratio;      /* pars proxima */
                  Opifices* opifices;     /* cum primum opus est */
    /* quae missa sunt, ordine; eodem ordine metuntur */
     ScidulariumOpusMissum opera[SCIDULARII_OPERA];
                       i32 operum_primum;
                       i32 operum;
                  Ligamina ligamina;
           ImaginesSchirmi imagines;
             TituliSchirmi tituli;
            TitulusSchirmi monita[SCIDULARII_MONITA];
            TitulusSchirmi titulus_rotarum;
                 character textus_rotarum[CCLVI];
                       i32 mensa_prima;
                       b32 refectum;     /* electa manent */
                       i32 mensa_electa;
            PictrixTextura chartae[SCIDULARII_CHARTAE];
                       f32 chartarum_rationes[SCIDULARII_CHARTAE];
                       i32 chartarum;
                       f32 rotae[SCIDULARII_ROTAE];
                       f32 rotarum_mora; /* > 0: typarium
                                           * exspectatur */
                       b32  tempta;
        ScidulariumPictura  pictura;
         ScidulariumOculus  oculus;
                       f32  gyrus;        /* libri clausi, a manu */
     ScidulariumVisusLiber* libri[SCIDULARII_LIBRI];
                       i32  activus;
                       b32  mutatur;      /* liber alter petitur */
                       f32  lapsus;       /* 0 activus in medio .. I */
    /* scidula ante oculum */
      ScidulariumPropinqua propinqua;
                       i32 locus;
                       b32 redit;
                       f32 prope_celeritas;
                       f32 versio;       /* 0 frons .. I tergum */
                       f32 versionis_celeritas;
                       b32 versa;
                       f32 inclinatio_x;
                       f32 inclinatio_y;
                       b32 prope_petitur;  /* texturae magnae */
    /* manus */
                       f32 mus_x;        /* partes fenestrae 0 .. I */
                       f32 mus_y;
                       b32 mus_adest;
                       b32 baculo;
        ScidulariumTractus tractus;
                       f32 pressus_x;
                       f32 pressus_y;
                       f32 tractus_s;
                       f32 iteratio;
                       i32 iterata;      /* ACTIONES: nulla */
                       f32 axis_x;
                       f32 axis_y;
                       f32 rotula;
                       f32 mundi;
                       f32 moniti_vis;
                       i32 monitum;
                       i32 latitudo;     /* metae, pixela */
                       i32 altitudo;
                       b32 fractum;
                       b32 exeundum;
} ScidulariumVisus;

/* indices et litterae; nihil ad machinam. FALSUM: causa in stderr */
b32
scidularium_visum_creare (
                     ScidulariumVisus* v,
    constans ScidulariumVisusOptiones* optiones,
                              Piscina* piscina);

/* pars proxima paretur. VERUM: plura restant; fractum: machina negat */
b32
scidularium_visum_parare (
    ScidulariumVisus* v);

b32
scidularium_visum_paratum (
    constans ScidulariumVisus* v);

/* imagines et tituli iam ponere licet (pars prima parata); cetera
 * librum ipsum spectant */
b32
scidularium_visum_imagines_licent (
    constans ScidulariumVisus* v);

/* frons scidulae ut in libro est, @latus pixela lata, III : II alta:
 * petitur, et optiones.frons_parata eam postea tradit (numquam in hac
 * functione). Textura a vocante solvenda */
vacuum
scidularium_visum_frontem_petere (
    ScidulariumVisus* v,
                 i32  liber,
                 i32  locus,
                 i32  latus);

/* quoque quadro, etiam libris clausis: opus perfectum, si est, metitur
 * (unum solum, ne quadrum haereat) */
vacuum
scidularium_visum_opera_curare (
    ScidulariumVisus* v);

/* quid lusoris sit iterum rogare (optiones.inventa) */
vacuum
scidularium_visum_inventa_ponere (
    ScidulariumVisus* v);

/* liber @liber statim in mensa, clausus */
vacuum
scidularium_visum_librum_ponere (
    ScidulariumVisus* v,
                 i32  liber);

/* liber activus statim apertus ad @apertura */
vacuum
scidularium_visum_aperturam_ponere (
    ScidulariumVisus* v,
                 i32  apertura);

/* liber @liber statim apertus ubi @locus (pagina * IV + loculus)
 * est, et locus electus */
vacuum
scidularium_visum_locum_ponere (
    ScidulariumVisus* v,
                 i32  liber,
                 i32  locus);

/* @latitudo, @altitudo: fenestra (puncta muris) */
vacuum
scidularium_visum_eventum (
    ScidulariumVisus* v,
    constans Eventus* e,
                 i32  latitudo,
                 i32  altitudo);

vacuum
scidularium_visum_notitiam (
             ScidulariumVisus* v,
    constans ModeramenNotitia* notitia);

/* mus in partibus fenestrae 0 .. I; premere, solvere: bulla eius */
vacuum
scidularium_visum_murem_ponere (
    ScidulariumVisus* v,
                 f32  x,
                 f32  y);

vacuum
scidularium_visum_murem_premere (
    ScidulariumVisus* v);

vacuum
scidularium_visum_murem_solvere (
    ScidulariumVisus* v);

/* quasi clavis: una actio nunc */
vacuum
scidularium_visum_actionem (
    ScidulariumVisus* v,
    ScidulariumActio  actio);

/* locus sub mure; SCIDULARII_LOCI_LIBRI: nullus */
i32
scidularium_visum_locus (
    constans ScidulariumVisus* v);

/* quadrum unum: iussa, texturae, motus. @latitudo, @altitudo: pixela
 * metae */
vacuum
scidularium_visum_agere (
    ScidulariumVisus* v,
                 f32  secundae,
                 i32  latitudo,
                 i32  altitudo);

/* intra quadrum pictricis */
vacuum
scidularium_visum_pingere (
    ScidulariumVisus* v,
                 f32  secundae);

/* texturae scidularum solae: liber clausus non multum tenet; denuo
 * leguntur cum opus est */
vacuum
scidularium_visum_scidulas_solvere (
    ScidulariumVisus* v);

/* post pictrix_restituere: ut initio, sed mensa, tegumenta et chartae
 * electae manent. scidularium_visum_parare iterum vocandum; frontes
 * petitae (frons_parata) non venient, iterum petantur */
vacuum
scidularium_visum_restituere (
    ScidulariumVisus* v);

vacuum
scidularium_visum_solvere (
    ScidulariumVisus* v);

vacuum
scidularium_visum_destruere (
    ScidulariumVisus* v);

#endif /* SCIDULARIUM_VISUS_H */
