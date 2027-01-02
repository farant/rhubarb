/* lumen_campi.h - IGNES ET LUCERNAE SUB CAELO: nocte lucem dant, umbras
 * iaciunt, et lux a solo et muris redit (cascadae radiantiae)
 *
 * Eadem machina ac lux hypogei (harena_lumen.h): foci densi
 * (statua_pictrix.h), cellae (lux_cellae.h), cascadae
 * (lux_resultans.h). Quod hic additur: locus SINE FINE. Cellae arcam
 * circa personam tegunt quae cum ea per gressus integros migrat.
 *
 * NIHIL SALIT dum persona ambulat:
 *   - lucernae omnes in ordine fixo stant; nulla cum alia certat.
 *     Procul (CONSPECTUS) leniter exstinguuntur.
 *   - arca nova in machina ALTERA paratur et per quadra pauca
 *     calescit, deinde ambae vices mutant. Explorantes gressu integro
 *     distant, ergo ubi arcae communes sunt iidem sunt.
 *   - quod lucerna per arcam reddit cum distantia a persona crescit.
 *
 * INTERDIU nihil fit: lux scaenae non tangitur, cellae non struuntur.
 *
 * USUS:
 *   l = lumen_campi_creare(piscina, pictrix, opifices);
 *   lumen_campi_fontes_ponere(l, fontes, numerus);
 *   lumen_campi_gradum_ponere(l, LUMEN_CAMPI_RESULTANS);
 *   intra quadrum, ante scaenam:
 *     lumen_campi_accendere(l, series, III, persona,
 *         lumen_campi_nox(dies.elevatio), secundae, &lux);
 *   ante statuam delendam:
 *     lumen_campi_statuam_dimittere(l, statua);
 */
#ifndef LUMEN_CAMPI_H
#define LUMEN_CAMPI_H

/* <aedilis corpus="lib/lumen_campi.c"/> */

#include "latina.h"
#include "opifices.h"
#include "pictrix.h"
#include "piscina.h"
#include "statua_pictrix.h"
#include "statua_pictura.h"

/* quot capiantur. Simul ardent non plures quam
 * STATUA_PICTRIX_FOCI_MAXIMI, personae proximi: ubi densi sunt,
 * conspectus tam brevis fit ut qui excluditur iam ante evanuerit */
#define LUMEN_CAMPI_FONTES  CXXVIII

/* quid pingatur: quisque gradus priorem includit */
enumeratio {
    LUMEN_CAMPI_NULLUM = 0,  /* foci scaenae non tanguntur */
    LUMEN_CAMPI_DIRECTUM,    /* lux et umbrae */
    LUMEN_CAMPI_RESULTANS    /* et lux a rebus reddita */
};

nomen structura {
    f32 locus[III];
    f32 lux[III];         /* linearis, nocte plena */
    f32 radius;
    f32 semidiametrum;    /* flammae; ZEPHYRUM: sine umbris */
    s32 genus;            /* FOCUS_* (focus_electio.h) */
    /* locus cum flamma tremit: umbrae currunt, sed facies VI quoque
     * quadro iterum pinguntur */
    b32 mobilis;
    f32 mora;             /* crepusculo: ZEPHYRUM primus, I ultimus */
} LumenFons;

/* pars indicis scaenae quae STAT (solum, saxa, domus) */
nomen structura {
    constans StatuaLocata* locatae;
                      i32  numerus;
} LumenSeries;

nomen structura {
    i32 foci;            /* qui hoc quadro lucent */
    i32 locatae;         /* in arca ultima */
    i32 omissae;         /* locatae ultra capacitatem */
    i32 plenarum;        /* cellae plenae */
    i32 structurae;      /* arcae ab initio */
    i32 deficientes;     /* arcae quae strui non potuerunt */
} LumenCampiNumeri;

nomen structura LumenCampi LumenCampi;

/* @opifices: vivant quamdiu lumen. Redde: NIHIL si argumentum deest aut
 * machina negat */
LumenCampi*
lumen_campi_creare (
     Piscina* piscina,
     Pictrix* pictrix,
    Opifices* opifices);

/* post pictrix_restituere: fontes et gradus manent, arca denuo
 * petitur */
vacuum
lumen_campi_restituere (
    LumenCampi* l);

/* ante pictricem et opifices */
vacuum
lumen_campi_destruere (
    LumenCampi* l);

/* transcribuntur; ultra LUMEN_CAMPI_FONTES omittuntur. Redde: quot
 * captae sint */
i32
lumen_campi_fontes_ponere (
             LumenCampi* l,
     constans LumenFons* fontes,
                    i32  numerus);

/* quantum fons ardeat (ignis officinae): 0 .. I. Initio I, etiam post
 * lumen_campi_fontes_ponere */
vacuum
lumen_campi_vim_ponere (
    LumenCampi* l,
           i32  fons,
           f32  vis);

vacuum
lumen_campi_gradum_ponere (
    LumenCampi* l,
           i32  gradus);

/* quantum lucernae ardeant ex sinu altitudinis solis (diurnum.h):
 * ZEPHYRUM interdiu .. I nocte */
f32
lumen_campi_nox (
    f32 elevatio);

/* eadem fontis unius: serius accenditur, mane prius exstinguitur */
f32
lumen_campi_fontis_nox (
    f32 nox,
    f32 mora);

/* @series: tantum quod stat et a lumen_campi_statuam_dimittere
 * nuntiatur antequam moritur. @locus: persona, caput (xyz).
 * Redde: FALSUM si lux scaenae intacta manet */
b32
lumen_campi_accendere (
              LumenCampi* l,
    constans LumenSeries* series,
                     i32  serierum,
            constans f32* locus,
                     f32  nox,
                     f64  tempus,
        StatuaPictrixLux* lux);

/* aliquid quod stat venit aut abiit (tessera terrae structa): arca
 * iterum struitur, sed solum si res in ipsa mutatae sunt */
vacuum
lumen_campi_mutatum (
    LumenCampi* l);

/* statua mox delebitur: si opus eam legit, finis eius exspectatur */
vacuum
lumen_campi_statuam_dimittere (
         LumenCampi* l,
    constans Statua* statua);

/* arcam quae struitur exspectare: instrumentis imaginum, ne pictura a
 * celeritate fili pendeat */
vacuum
lumen_campi_exspectare (
    LumenCampi* l);

constans LumenCampiNumeri*
lumen_campi_numeri (
    constans LumenCampi* l);

#endif /* LUMEN_CAMPI_H */
