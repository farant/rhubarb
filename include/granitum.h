/*
 * granitum.h - familia graniti: copia parametrorum communis
 * (genitor.h: GenitorFamilia; project-specs/granitum-spec.md,
 * granitum-plan.md)
 *
 * Documentum Frani petram describit - corpus petrae, fissuras,
 * historiam - ex qua superficies, saxa, rupes et formae terrae
 * OMNES oriuntur. Haec familia parametra illa semel declarat, sub
 * numeris documenti (2.1.1, 2.3.4), ut omnis genitor graniti eadem
 * legat et configuratio electa petram unam pro omnibus describat.
 *
 * GRADUS I consilii: corpus petrae solum (sectio 2 documenti) -
 * mixtura mineralium (2.1), color (2.2), textura (2.3) - et valores
 * derivati 2.4. Sectiones ceterae gradibus sequentibus accedunt.
 *
 * MIXTURA: documentum partes postulat quarum summa I est. Quinque
 * parametra PONDERA sunt intra fines documenti; partes verae
 * (pondus per summam) derivantur et monstrantur.
 *
 * MENSURAE documenti pedes et pollices sunt. Unitas mundi II pedes
 * (persona quattuor pedum II unitates alta): granitum_unitates.
 */

#ifndef GRANITUM_H
#define GRANITUM_H

/* <aedilis corpus="lib/granitum.c"/> */

#include "latina.h"
#include "genitor.h"

#define GRANITUM_PEDES_PER_UNITATEM  2.0f

/* parametra familiae, ordine tabulae */
#define GRANITUM_QUARZUM             ZEPHYRUM  /* 2.1.1 */
#define GRANITUM_ORTHOCLASIUM        I         /* 2.1.2 */
#define GRANITUM_PLAGIOCLASIUM       II        /* 2.1.3 */
#define GRANITUM_OBSCURA             III       /* 2.1.4 */
#define GRANITUM_MICA                IV        /* 2.1.5 */
#define GRANITUM_MINERALIA           V
#define GRANITUM_COLOR_ORTHOCLASII   V         /* 2.2.1, optio */
#define GRANITUM_TONUS_PLAGIOCLASII  VI        /* 2.2.2 */
#define GRANITUM_TONUS_QUARZI        VII       /* 2.2.3 */
#define GRANITUM_GENUS_OBSCURORUM    VIII      /* 2.2.4, optio */
#define GRANITUM_GRANUM              IX        /* 2.3.1, pollices */
#define GRANITUM_AEQUALITAS          X         /* 2.3.2 */
#define GRANITUM_CRYSTALLI           XI        /* 2.3.3, pars */
#define GRANITUM_CRYSTALLI_MENSURA   XII       /* 2.3.4, pollices */
#define GRANITUM_CRYSTALLI_ORDO      XIII      /* 2.3.5 */
#define GRANITUM_ORAE                XIV       /* 2.3.6, optio */
/* parametra corporis saxi (sectio 2): superficies haec sola legit */
#define GRANITUM_PARAMETRA_CORPORIS  XV
/* 3.1 iuncturae: duo ordines prope verticales (PRIMUS et ALTER) et
 * crustae iacentes (3.2.2), quae cellulam supra et infra claudunt */
#define GRANITUM_DIRECTIO            XV        /* 3.1.1, gradus */
#define GRANITUM_ANGULUS             XVI       /* 3.1.6, gradus */
#define GRANITUM_INCLINATIO_PRIMA    XVII      /* 3.1.2, gradus */
#define GRANITUM_INCLINATIO_ALTERA   XVIII     /* 3.1.2, gradus */
#define GRANITUM_SPATIUM_PRIMUM      XIX       /* 3.1.3, pedes */
#define GRANITUM_SPATIUM_ALTERUM     XX        /* 3.1.3, pedes */
#define GRANITUM_VARIATIO            XXI       /* 3.1.4 */
#define GRANITUM_CRUSTA              XXII      /* 3.2.2, pedes */
#define GRANITUM_PARAMETRA           XXIII

/* derivata: partes verae mineralium (ordine eodem), deinde classis
 * grani et rationes 2.4 */
#define GRANITUM_DERIVATUM_CLASSIS     V     /* 0 subtile, I medium,
                                              * II grossum */
#define GRANITUM_DERIVATUM_ROTUNDATIO  VI    /* 2.4.1 */
#define GRANITUM_DERIVATUM_RUBIGO      VII   /* 2.4.2 */
#define GRANITUM_DERIVATUM_ACIES       VIII  /* 2.4.3 */
#define GRANITUM_DERIVATUM_REGIMEN     IX    /* 3.3: 0 latum, I medium,
                                              * II artum */
#define GRANITUM_DERIVATA              X

/* mineralia quae colorem suum habent (granitum_colores) */
#define GRANITUM_MINERALE_QUARZUM          ZEPHYRUM
#define GRANITUM_MINERALE_ORTHOCLASIUM     I
#define GRANITUM_MINERALE_PLAGIOCLASIUM    II
#define GRANITUM_MINERALE_NIGRUM_FOLIATUM  III  /* biotite */
#define GRANITUM_MINERALE_NIGRUM_VIRIDE    IV   /* hornblende */
#define GRANITUM_MINERALE_MICA             V    /* muscovite */
#define GRANITUM_MINERALIA_COLORATA        VI

/* familia ipsa: res constans, ut genitores eam in initiatore
 * constanti nominent (&GRANITUM_FAMILIA) */
externus constans GenitorFamilia GRANITUM_FAMILIA;

/* pedes documenti in unitates mundi */
f32
granitum_unitates (
    f32 pedes);

/*
 * granitum_color_medius - color petrae ex longinquo: colores
 * mineralium partibus veris ponderati
 *
 * @valores: parametra familiae (coacta). @color: sRGB 0 .. 255,
 * rubrum, viride, caeruleum
 */
vacuum
granitum_color_medius (
    constans f32* valores,
             f32  color[III]);

/* colores mineralium singulorum (sRGB 0 .. 255) ex parametris 2.2:
 * color orthoclasii, toni plagioclasii et quarzi. Ordo
 * GRANITUM_MINERALE_*. Argumentum NIHIL: nihil fit */
vacuum
granitum_colores (
    constans f32* valores,
             f32  colores[GRANITUM_MINERALIA_COLORATA][III]);

#endif /* GRANITUM_H */
