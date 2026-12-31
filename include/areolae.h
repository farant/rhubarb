/* areolae.h - AREOLAE: locus quivis in partes fere aequas divisus
 *
 * Forma quaelibet (ora recta aut curva, cum foraminibus) punctis aequis
 * spargitur; punctum quodque AREOLAM suam habet. Inter areolas LIMITES
 * currunt, qui in ANGULIS conveniunt: rete unum, cuius partes numeris
 * suis inter se nominant. Puncta GRAVIA areolas maiores habent.
 *
 * NIHIL PINGIT et nescit quid in areolis sit: pampinus.h caules per
 * limites et flores in areolas ponit; vicus idem rete ad vias et hortos
 * adhibere potest.
 *
 * MODUS secundum Lingdong Huang, 'Non-overlapping floral patterns' (MIT
 * Media Lab), ex descriptione auctoris hic de novo scriptus:
 *   I.   puncta per candidatum optimum (Mitchell) sparguntur;
 *   II.  areola = pars formae puncto suo proxima (Voronoi; gravia
 *        potentia maiore), puncta in media areolarum aliquoties moventur;
 *   III. anguli eodem modo inter se laxantur, ne limites breves maneant.
 *
 * EADEM BITA UBIQUE: sola + - * / et radix, sors.h; idem semen idem rete
 * in omni machina dat.
 *
 * MENSURAE vocantis sunt (pixela, passus). Memoria tota ex piscina.
 *
 * USUS:
 *   forma = areolae_formam_creare(piscina);
 *   areolae_ambitum_addere(forma, ora, n, AREOLAE_ADDIT);
 *   areolae_ambitum_addere(forma, foramen, m, AREOLAE_TOLLIT);
 *   mores = areolae_mores_ordinarii(semen, 300);
 *   rete  = areolae_facere(piscina, forma, &mores);
 */
#ifndef AREOLAE_H
#define AREOLAE_H

/* <aedilis corpus="lib/areolae.c"/> */

#include "latina.h"
#include "piscina.h"

#define AREOLAE_EXTRA  (-1)      /* limes orae: ultra eum nihil */

nomen structura {
    f64 x;
    f64 y;
} AreolaePunctum;

nomen structura AreolaeForma AreolaeForma;

/* ADDIT, TOLLIT: quocumque orbe puncta eant. UT_EST, INVERSUS: orbis
 * punctorum ipse dicit utrum addatur an tollatur (contorni litterae,
 * quorum interiores contra exteriores currunt). Punctum intra formam
 * est ubi summa orbium I est. */
nomen enumeratio {
    AREOLAE_ADDIT = ZEPHYRUM,
    AREOLAE_TOLLIT,
    AREOLAE_UT_EST,
    AREOLAE_INVERSUS
} AreolaeAmbitus;

nomen structura {
    i64 semen;
    i32 numerus;             /* areolae petitae */
    f64 graves;              /* 0 .. 1: pars punctorum gravium */
    f64 gravitas;            /* quanto gravia latiora, in spatiis
                              * mediis (0: nihil) */
    i32 candidata;           /* per punctum */
    i32 gradus_punctorum;    /* laxationes */
    i32 gradus_angulorum;
    f64 limes_minimus;       /* limes brevior (pars spatii medii) in
                              * punctum contrahitur */
} AreolaeMores;

nomen structura {
    AreolaePunctum centrum;  /* medium areae */
               f64 area;
               b32 gravis;
               i32 primus;   /* in Areolae.ambitus */
               i32 angulorum;
} Areola;

nomen structura {
    AreolaePunctum locus;
               b32 in_ora;
} AreolaeAngulus;

nomen structura {
    i32 a;                   /* anguli */
    i32 b;
    s32 sinistra;            /* areolae aut AREOLAE_EXTRA */
    s32 dextra;
} AreolaeLimes;

nomen structura {
            Areola* areolae;
               i32  numerus;
    AreolaeAngulus* anguli;
               i32  angulorum;
      AreolaeLimes* limites;
               i32  limitum;
               i32* ambitus; /* indices angulorum, areola post areolam,
                              * omnes orbe eodem */
               f64  spatium; /* radix areae mediae */
} Areolae;

/* NIHIL si memoria deest */
AreolaeForma*
areolae_formam_creare (
    Piscina* piscina);

/* @puncta: x, y alterna; linea ultima ad primum redit. FALSUM: minus
 * quam III puncta aut memoria deest */
b32
areolae_ambitum_addere (
      AreolaeForma* forma,
      constans f64* puncta,
               i32  numerus,
    AreolaeAmbitus  genus);

b32
areolae_intra (
    constans AreolaeForma* forma,
                      f64  x,
                      f64  y);

AreolaeMores
areolae_mores_ordinarii (
    i64 semen,
    i32 numerus);

/* NIHIL: forma vacua, numerus nullus aut memoria deest. Areolae pauciores
 * quam petitae esse possunt */
Areolae*
areolae_facere (
                  Piscina* piscina,
    constans AreolaeForma* forma,
    constans AreolaeMores* mores);

/* punctum anguli @k areolae (k quivis: in orbem) */
AreolaePunctum
areolae_angulus (
    constans Areolae* rete,
                 i32  areola,
                 i32  k);

#endif /* AREOLAE_H */
