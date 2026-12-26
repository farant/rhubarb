/*
 * genitor_saxum.h - saxum: genitor alter familiae graniti
 * (granitum.h; documenti sectio 9)
 *
 * SAXUM est CELLULA UNA campi iuncturarum (granitum_iuncturae.h;
 * 9.1.1): proportiones ex spatiis trium ordinum, anguli ex
 * directione et inclinatione eorum. Semen cellulam eligit - petra
 * ipsa (campus) omnibus seminibus eadem est, ut saxa sparsa partes
 * unius corporis sint.
 *
 * Parametra propria (9.2):
 *
 *     mensura       9.2.1  pars cellulae (cellula modum ponit)
 *     rotunditas    9.2.3  0 recens fractum .. 1 valde attritum
 *     facies        9.2.4  IV .. XIV: V cuneus (cellula per
 *                          diagonalem secta), IV pyramis (angulus
 *                          unus cellulae), supra VI sectiones
 *                          fortuitae - prima alta (facies magna),
 *                          ceterae minores
 *     sepultura     9.2.7  pars altitudinis sub humo
 *     cella_prima   cellula vicina secundum ordinem primum
 *     cella_altera  et secundum alterum
 *     obliquitas    quantum facies cellulae flectuntur (ne cubus
 *                   mundus sit)
 *     fracturae     0 .. II fracturae serae: plana DURA, post
 *                   rotundationem facta - acies acutae manent
 *     fragmenta     0 .. VIII assulae costarum, durae, saepius
 *                   ad imum
 *     nutus         inclinatio in gradibus (saxum non rectum sedet)
 *
 * Rotundatio secundum EXPOSITIONEM: solidum rotundatum est solidum
 * planorum mollium radio contractum et sphaera eiusdem radii auctum
 * - anguli maxime cedunt, costae minus, mediae facies nihil. Radius
 * est rotunditas per radium inscriptum planorum mollium. Plana dura
 * (fracturae, fragmenta) solidum rotundatum deinde secant. Facies
 * planae manent; costae et anguli fasciis curvis teguntur.
 *
 * Superficies: TABULA PROPRIA saxi, ex campo mineralium petrae cocta
 * (granitum_campus.h). Quaeque facies insulam in tabula habet;
 * quodque texellum campum legit IN LOCO SUO PETRAE (centrum cellulae
 * plus locus in superficie rotundata): granum trans costas et in
 * saxum vicinum continuatur. Parametrum tabula latus texturae eligit
 * (0 .. 3 = LXIV .. DXII); grana texello minora ad medium tendunt.
 *
 * Tempus anni neglegitur.
 */

#ifndef GENITOR_SAXUM_H
#define GENITOR_SAXUM_H

/* <aedilis corpus="lib/genitor_saxum.c"/> */

#include "genitor.h"
#include "piscina.h"
#include "statua_structor.h"
#include "stereometria.h"

constans Genitor*
genitor_saxum (vacuum);

/* cellula una petrae ut saxum: quod genitor saxum ex parametris suis
 * colligit, et quod genitor plurium cellularum (scopulus) per
 * cellulam dat */
nomen structura {
    constans f32* valores;     /* familiae: GRANITUM_PARAMETRA */
             s32  indices[III];  /* cellula in rete iuncturarum */
             f32  mensura;     /* pars cellulae, 0 .. 1 */
             f32  rotunditas;
             f32  obliquitas;
             s32  facies;
             s32  fracturae;
             s32  fragmenta;
             s32  tabula;      /* 0 .. 3: latus texturae LXIV .. DXII */
             i32  tecta;       /* bit k: latus k cellulae (ordo
                                * granitum_iuncturae_plana) vicino
                                * tegitur - texella pauciora accipit */
} GenitorSaxumCellula;

/* reticulum cellulae, CIRCA CENTRUM EIUS (locus in petra = centrum
 * plus angulus); series in piscina vocantis manent */
nomen structura {
    StereometriaVector* anguli;       /* III per triangulum */
                   f32* coordinatae;  /* VI per triangulum */
                   i32  numerus;      /* triangulorum */
                   s32  materia;      /* in structore addita */
    StereometriaVector  centrum;      /* cellulae, unitates mundi */
    StereometriaVector  medium;       /* solidi, circa centrum */
    StereometriaVector  axes[II];     /* normales ordinum erectorum */
                   i32  semen;        /* formae, ex indicibus */
} GenitorSaxumRete;

/*
 * genitor_saxum_cellulam - cellulam unam in structorem coquere:
 * materiam cum tribus tabulis addit et triangula reddit (NON addit:
 * vocans ea movet et statua_structor_triangulum vocat)
 *
 * Redde: FALSUM si argumenta NIHIL, memoria deficit, materiae
 * structoris plenae aut solidum vacuum
 */
b32
genitor_saxum_cellulam (
                  StatuaStructor* s,
                         Piscina* piscina,
    constans GenitorSaxumCellula* c,
                GenitorSaxumRete* rete);

#endif /* GENITOR_SAXUM_H */
