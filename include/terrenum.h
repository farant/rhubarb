/* terrenum.h - Solum generatum mundi (project-specs/terrenum-spec.md)
 *
 * ADUMBRATIO (gradus I consilii): functio altitudinis, larvae
 * (silva, saxetum) et res sparsae, omnia ex SEMINE et LOCO pura.
 * Nulla memoria, nullus status: quaeque functio idem pro eodem
 * semine et loco reddit, quocumque ordine vocatur (consilium T3).
 *
 * NIHIL STABILE EST: dum imagines cum Frano spectantur, numeri et
 * strata libere mutantur; idem semen cras aliam terram dare potest.
 *
 * Unitates: unitates mundi (stereometria); x ad orientem, z ad
 * meridiem, altitudo sursum.
 *
 * USUS:
 *   TerrenumRegio r = terrenum_regio(VII, TERRENUM_PLAGA_PINETUM);
 *   f32 h = terrenum_altitudo(&r, 100.0f, 40.0f);
 */
/* <aedilis corpus="lib/terrenum.c"/> */
#ifndef TERRENUM_H
#define TERRENUM_H

#include "latina.h"

/* latus cellae in qua una res sparsa nasci potest */
#define TERRENUM_CELLA 2.5f

/* RUPES: facies soli cuius clivus hunc aequat aut superat PETRA est
 * (statua eam materia petrae pingit, tabula gressus eam scandibilem
 * dicit). Latitudo fasciae in qua rupes ascendit DE INDUSTRIA multo
 * minor est quam facies soli (I unitas): paries ergo semper inter
 * duos angulos vicinos stat, et facies eius tabulae planae sunt
 * (latitudine 1.2 paries in cuneos longos et tenues frangebatur) */
#define TERRENUM_RUPIS_CLIVUS    1.6f
#define TERRENUM_RUPIS_LATITUDO  0.1f

/* latitudo minima crepidinis inter duos gradus rupis, in unitatibus:
 * corpus (radius 0.5) in ea stare et ex pariete emergere potest */
#define TERRENUM_RUPIS_CREPIDO 3.0f

/* quot genera rupium una formula habet (humiles, altae) */
#define TERRENUM_RUPIUM_GENERA II

/* quot plagae minores una regio habere potest */
#define TERRENUM_MINORES_MAXIMAE XII
/* loca quae hospes ponderat (TerrenumLoca): numeri in serie */
#define TERRENUM_LOCI_MAXIMI     XVI

/* PLAGAE LOCORUM (orbis-spec gradus IV c): formulae quas terrenum pro
 * plagis mundi lati habet (terrenum_minorem_loci_addere) */
enumeratio {
    TERRENUM_LOCUS_LITUS = 0,     /* harena, arbores nullae */
    TERRENUM_LOCUS_PALUS,         /* palus: arbores latae sparsae */
    TERRENUM_LOCUS_PRATUM,        /* pratum apertum floribus */
    TERRENUM_LOCUS_SILVA_ALTA,    /* silva montana: piceae, rarior */
    TERRENUM_LOCUS_ALPINA,        /* supra arbores: herba, saxa */
    TERRENUM_LOCUS_RUPES,         /* saxum nudum */
    TERRENUM_LOCUS_NIX,           /* nix perpetua */
    TERRENUM_LOCI_NUMERUS
};

/* plagae: quaeque formulam regionis totius eligit (consilium T8) */
enumeratio {
    TERRENUM_PLAGA_PINETUM = 0,   /* terra alta pinorum */
    TERRENUM_PLAGA_PALUS,         /* palus plana */
    TERRENUM_PLAGAE_NUMERUS
};

/* genera arborum */
enumeratio {
    TERRENUM_ARBOR_PINUS = 0,     /* conifera: pinus strobus (solum
                                   * siccum, loca humilia et aperta,
                                   * super silvam eminens) */
    TERRENUM_ARBOR_LATA,          /* arbor foliis latis: betula, locum
                                   * apertum prima occupat */
    TERRENUM_ARBOR_ACER,          /* acer saccharum: folia lata, umbram
                                   * fert, silvam interiorem tenet */
    TERRENUM_ARBOR_PICEA,         /* conifera: picea rubens (loca
                                   * alta, frigida, silva densa) */
    TERRENUM_ARBOR_LUTEA,         /* betula lutea: folia lata, silvam
                                   * densam et loca humida tenet */
    TERRENUM_ARBORES_NUMERUS
};

/* an genus arboris folia lata ferat (betulae, acer) */
#define TERRENUM_ARBOR_EST_LATA(genus)                                 \
    (   (genus) == TERRENUM_ARBOR_LATA                                 \
     || (genus) == TERRENUM_ARBOR_ACER                                 \
     || (genus) == TERRENUM_ARBOR_LUTEA)

/* GENUS RUPIUM: fasciae praeruptae. Campus strepitus proprius; ubi
 * limen transit, terra altitudine rupis ascendit (paries) et supra
 * planities manet. Fascia per longitudinem suam oritur et evanescit:
 * ubi evanescit clivus lenis in planitiem ducit */
nomen structura {
    f32 unda;       /* longitudo undae campi */
    f32 altitudo;   /* altitudo unius fasciae; 0: nullae */
    f32 limen;      /* -1 .. 1: quo altius, eo minus planitiei */
    i32 ordines;    /* quot fasciae aliae super alias */
    f32 intervallum; /* quantum limen inter fascias crescit: magnum
                      * (0.2) planities latas inter eas relinquit,
                      * parvum (0.02) crepidines angustas, numquam
                      * tamen angustiores quam
                      * TERRENUM_RUPIS_CREPIDO */
} TerrenumRupes;

nomen structura {
    f32 harena[III];       /* iuxta aquam */
    f32 gramen[III];       /* terra humilis */
    f32 pratum[III];       /* terra media */
    f32 siccum[III];       /* terra alta */
    f32 saxum[III];        /* clivi et summa */
    f32 aqua_vadosa[III];
    f32 aqua_alta[III];
} TerrenumColores;

/* FORMULA: numeri omnium stratorum, quae res crescant, colores */
nomen structura {
    /* forma lata: ubi terra alta, ubi humilis */
    f32 unda_formae;       /* longitudo undae */
    f32 altitudo_formae;
    f32 inclinatio_formae; /* formae additur: supra 0 minus aquae */
    /* colles */
    f32 unda_collium;
    f32 altitudo_collium;
    /* iuga in terra alta */
    f32 unda_iugi;
    f32 altitudo_iugi;
    /* gradus et planities (terra in tabulata secta) */
    f32 gradus;            /* altitudo unius gradus */
    f32 vis_graduum;       /* 0 nulli .. 1 pleni */
    /* altitudo toti addita (minor: tumulus, fossa) */
    f32 elevatio;
    /* rupes: genus 0 humiles (saltu et scansione brevi superantur),
     * genus I altae (muri magni, rariores) */
    TerrenumRupes rupes[TERRENUM_RUPIUM_GENERA];
    /* silva */
    f32 unda_silvae;
    f32 limen_silvae;      /* -1 .. 1: quo humilius, eo plus silvae */
    f32 copia_silvae;      /* 0 .. 1: quota pars cellarum silvae
                            * arborem fert */
    f32 limes_arborum;     /* supra hanc altitudinem nulla arbor */
    i32 arbor;             /* TERRENUM_ARBOR_* */
    f32 scala_arborum;     /* 1 ordinaria */
    /* ARBORES LATAE INTER PINUS (solum si arbor = PINUS): quota pars
     * arborum lata sit, in turmis (campus strepitus lentus) et magis
     * in ora silvae - betula terram apertam prima occupat */
    f32 pars_latarum;      /* 0 nulla .. 1 omnes */
    f32 unda_latarum;      /* longitudo undae turmarum */
    f32 aetas_arborum;     /* 0 iuvenes .. 1 veteres: aetas media */
    f32 pars_piceae;       /* pars CONIFERARUM quae piceae sunt:
                            * in locis altis et silva densa plures,
                            * in turmis; ceterae pinus */
    f32 pars_acerum;       /* pars arborum LATARUM quae acera sunt:
                            * in silva interiore plures, in ora
                            * pauciores, in turmis */
    f32 pars_luteae;       /* pars BETULARUM (latarum non acerum)
                            * quae luteae sunt: in silva densa et
                            * prope aquam plures, in turmis; ceterae
                            * betulae albae (ora et aperta) */
    /* saxa */
    f32 copia_saxorum;
    f32 scala_saxorum;     /* 1 ordinaria */
    /* harundines in ora aquae */
    f32 copia_harundinum;
    f32 fascia_harundinum; /* quousque supra aquam crescant */
    /* flores in terra aperta */
                f32 copia_florum;
    TerrenumColores colores;
} TerrenumFormula;

/* PLAGA MINOR: area intra regionem quae formulam suam habet (pratum
 * in pineto, tumulus in palude). Larva ex strepitu suo, intra fines
 * altitudinis terrae PRINCIPALIS supra aquam. */
nomen structura {
     constans character* titulus;
        TerrenumFormula  formula;
                    f32  unda;    /* longitudo undae larvae */
                    f32  limen;   /* -1 .. 1: quo altius, eo rarior */
                    f32  supra;   /* terra principalis saltem tot
                                  * unitates supra aquam */
                    f32 infra;   /* et non plus quam tot */
    /* 0: ubique (larva et fines soli). k > 0: pondus minoris est
     * pondus LOCI k - 1 quod hospes dat (TerrenumRegio.loca); sine
     * hospite minor nusquam est. Larva strepitus et fines tum non
     * valent */
                    i32 locus;
} TerrenumMinor;

/* FORMA POSITA (castella-spec C13, C14): forma terrae quam hospes in
 * terram ponit (collis castelli). Altitudo NUDA est quam formulae
 * dant; altitudo FINALIS (terrenum_altitudo) intra 'radius' est
 * basis + altitudo(datum, x - forma.x, z - forma.z), et per 'margo'
 * leniter in nudam redit. 'spatium' (aut NIHIL) distantiam ad opus
 * proximum dicit (negativa intra opus): res propius quam
 * 'spatium_rerum' non ponuntur, gramen propius quam
 * 'spatium_graminis' non crescit. Res nec intra 'area_rerum' a centro
 * ponuntur.
 *
 * Vocationes PURAE sint (idem datum, idem responsum) et datum non
 * mutetur dum regio vivit: regio in operarios TRANSCRIBITUR et
 * datum inter fila communicatur. */
#define TERRENUM_FORMAE_MAXIMAE VIII

nomen f32 (*TerrenumFormaAltitudo) (
    constans vacuum* datum,
                f32  x,
                f32  z);

nomen structura {
    TerrenumFormaAltitudo  altitudo;   /* NIHIL: forma nulla */
    TerrenumFormaAltitudo  spatium;    /* aut NIHIL */
          constans vacuum* datum;
                      f32  x;          /* centrum in mundo */
                      f32  z;
                      f32  radius;
                      f32  margo;
                      f32  basis;      /* y plani formae in mundo */
                      f32  spatium_rerum;
                      f32  spatium_graminis;
    /* rupes vestita (terrenum_moles) non propius operi */
                f32 spatium_rupis;
    /* res terrae nec intra hunc radium a centro (area operis: plantae
     * eius propriae sunt); 0: nulla area */
                      f32 area_rerum;
    /* AREA DESERTA (castella-spec C24): aetas operis relicti, 0 ..
     * XVI. Supra 0 arbores in aream REDEUNT, aetate: primo betula et
     * pinus (lucem et solum nudum amant), ab aetate VIII acer et
     * picea; quo vetustior area, eo plures et maiores. Non propius
     * operi quam 'spatium_areae', nec intra 'via_radius' a puncto
     * (via_x, via_z) formae (porta: via pateat). Saxa et flores in
     * aream non redeunt. */
                      f32 aetas_areae;
                      f32 spatium_areae;
                      f32 via_x;
                      f32 via_z;
                      f32 via_radius;
    /* FASCIA LAETA: intra hoc spatium ab opere gramen altius,
     * densius, viridius (calx ex caemento solum acidum dulcat); 0:
     * nulla */
                      f32 luxuria;
} TerrenumForma;

/* FUNDAMENTUM (orbis-spec, gradus IV): altitudo LATA quam hospes dat
 * (montes, planities, fundus maris). Cum fundamento altitudo nuda est
 *     fundamentum(x, z) + (altitudo formularum - libra) * pondus
 * ubi pondus sub mari 0 est et in terra 1: formulae SUBTILITATEM
 * dant, non formam latam. 'libra' est libra aquae ad quam formulae
 * scriptae sunt; regio.aqua tunc libra MARIS mundi est.
 *
 * Leges formularum (ubi arbores, harundines, colores) altitudinem
 * supra aquam SUAM exspectant: terrenum_altitudo_regulae eam reddit.
 *
 * Vocatio PURA sit et datum non mutetur dum regio vivit (ut formae
 * positae). */
nomen structura {
    TerrenumFormaAltitudo  altitudo;   /* NIHIL: fundamentum nullum */
          constans vacuum* datum;
                      f32  libra;
    /* AQUA LOCI (lacus libram suam habent): superficies aquae quae in
     * puncto STAT, PLANA per corpus aquae; ubi nulla aqua est, longe
     * sub terra (-1000). Leges et gressus eam legunt
     * (terrenum_aqua_loci). NIHIL: regio.aqua ubique */
    TerrenumFormaAltitudo aqua;
    /* LIBRA LENIS: eadem in aqua et iuxta eam, sed CONTINUA (ab aqua
     * leniter cadit): solum terram FORMAT (fundus et litus leves sub
     * ea). NIHIL: aqua loci adhibetur */
    TerrenumFormaAltitudo libra_lenis;
} TerrenumFundamentum;

/* LOCA (orbis-spec gradus IV c): hospes pro puncto pondera
 * TERRENUM_LOCI_MAXIMI locorum dat (0 .. 1 quodque; plaga mundi lati
 * quae ibi est). Minores cum 'locus' ea legunt. Vocatio PURA sit et
 * datum non mutetur dum regio vivit. Punctum ante vocatum strepitu
 * 'flexus' unitatibus movetur, ne fines plagarum cellas hospitis
 * sequantur. */
nomen vacuum (*TerrenumLocaPondera)(
    constans vacuum* datum,
                f32  x,
                f32  z,
                f32* pondera);

nomen structura {
    TerrenumLocaPondera  pondera;   /* NIHIL: loca nulla */
        constans vacuum* datum;
                    f32  flexus;
} TerrenumLoca;

/* Altitudines et colores per minores ORDINE miscentur (posterior
 * priorem tegit, pondere larvae suae); res a formula sumuntur cuius
 * pondus effectivum maximum est. */
nomen structura {
    i32 semen;
    /* TERRENUM_PLAGA_* */
    i32 plaga;
    /* altitudo aquae, regioni toti una */
                f32 aqua;
    /* VERUM: statua planum aquae NON habet (pictor aquam ipse
     * pingit: StatuaPictrixLux.aqua); gressus immutatus */
                b32 sine_plano_aquae;
    /* VERUM: statua saxa NON habet (hospes saxa sua ponit:
     * terrenum_tesserae_saxa_ponere); terrenum_res_cellae immutata */
                b32 sine_saxis;
    /* statua soli arbores horum generum NON fert (bitum I <<
     * TERRENUM_ARBOR_*): qui regionem pingit eas ipse ponit
     * (terrenum_tesserae_arbores_ponere) */
                i32 arbores_omissae;
    TerrenumFormula formula;
                i32 minorum_numerus;
      TerrenumMinor minores[TERRENUM_MINORES_MAXIMAE];
    /* formae positae (castella-spec C16: situs prope tesseram); locus
     * vacuus (altitudo NIHIL) neglegitur. Formae inter se NON
     * tegantur (radius + margo): in puncto prima cuius pondus > 0
     * valet */
          TerrenumForma formae[TERRENUM_FORMAE_MAXIMAE];
    TerrenumFundamentum fundamentum;
           TerrenumLoca loca;
} TerrenumRegio;

enumeratio {
    TERRENUM_RES_NULLA = 0,
    TERRENUM_RES_ARBOR,
    TERRENUM_RES_SAXUM,
    TERRENUM_RES_HARUNDO,
    TERRENUM_RES_FLOS
};

nomen structura {
    i32 genus;       /* TERRENUM_RES_* */
    f32 x;
    f32 z;
    f32 scala;       /* circa 1 */
    i32 arbor;       /* TERRENUM_ARBOR_*, si genus ARBOR */
    f32 aetas;       /* si genus ARBOR: 0 iuvenis .. 1 vetus; arbores
                      * vicinae aetate similes (cohortes) */
    f32 apertura;    /* si genus ARBOR: 0 in silva densa .. 1 in
                      * aperto (forma arboris: silvae aut campi) */
} TerrenumRes;

/* regio plagae datae cum formula sua et plaga minore sua */
TerrenumRegio
terrenum_regio (
    i32 semen,
    i32 plaga);

/* titulus plagae ("pinetum", "palus"); NIHIL si ignota */
constans character*
terrenum_plagae_titulus (
    i32 plaga);

/* minorem PLAGAE LOCI regioni addere: formula generis
 * (TERRENUM_LOCUS_*) ubi pondus loci 'locus' (0 .. TERRENUM_LOCI_MAXIMI
 * - 1 in serie hospitis) positivum est. Post minores priores ponitur:
 * eos tegit. FALSUM: genus aut locus pravus, aut minores pleni */
b32
terrenum_minorem_loci_addere (
    TerrenumRegio* regio,
              i32  genus,
              i32  locus);

/* superficies aquae quae in puncto valet: regio.aqua, aut cum
 * fundamento quod libram loci dat (fundamentum.aqua) libra eius */
f32
terrenum_aqua_loci (
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z);

/* altitudo AD LEGES formularum: sine fundamento 'altitudo' ipsa. Cum
 * fundamento: quantum terra supra fundamentum eminet (ut formula eam
 * dedit), relata ad regio.aqua; prope mare altitudo vera supra mare,
 * ne arbores in aqua stent */
f32
terrenum_altitudo_regulae (
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z,
                       f32  altitudo);

/* pondera effectiva in puncto: pondera[0] formulae principalis,
 * pondera[k + 1] minoris k; summa I. Series TERRENUM_MINORES_MAXIMAE
 * + I numeros capiat. */
vacuum
terrenum_pondera (
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z,
                       f32* pondera);

/* colores soli in puncto (formulae pondere mixtae) */
vacuum
terrenum_colores (
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z,
           TerrenumColores* colores);

/* altitudo soli in puncto (sub aqua quoque: fundus); FINALIS: cum
 * forma posita, si regio eam habet */
f32
terrenum_altitudo (
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z);

/* altitudo NUDA: sine forma posita (qui formam ponit basim eius hinc
 * sumit) */
f32
terrenum_altitudo_nuda (
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z);

/* forma posita quae punctum tenet (pondus > 0), aut NIHIL; pondus
 * (aut NIHIL) scribitur */
constans TerrenumForma*
terrenum_forma_loci (
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z,
                       f32* pondus);

/* pondus formae positae in puncto: 0 extra, I intra radium, leniter
 * per marginem; 0 si forma nulla */
f32
terrenum_formae_pondus (
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z);

/* fascia laeta formae positae in puncto: I ad pedem operis, leniter
 * in 0 ad 'luxuria' ab eo; 0 intra opus, extra fasciam, aut forma
 * sine 'spatium' vel sine 'luxuria' */
f32
terrenum_formae_luxuria (
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z);

/* distantia ad opus proximum formae positae (negativa intra opus);
 * numerus magnus si forma nulla, sine 'spatium', aut punctum extra
 * radium et marginem */
f32
terrenum_formae_spatium (
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z);

/* color soli in puncto ex altitudine, clivo et formulis (sRGB,
 * 0 .. 255), sine umbra; sub aqua: color fundi */
vacuum
terrenum_color_soli (
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z,
                       f32* rgb);

/* idem, altitudine et clivo A VOCANTE datis (qui ea iam habet, ut
 * rete soli: generator tunc semel tantum per punctum rogatur) */
vacuum
terrenum_color_altitudinis (
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z,
                       f32  altitudo,
                       f32  clivus,
                       f32* rgb);

/* clivus: ascensus per unitatem itineris (0 planum, 1 = XLV gradus) */
f32
terrenum_clivus (
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z);

/* larva silvae 0 .. 1 */
f32
terrenum_silva (
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z);

/* larva saxeti 0 .. 1 */
f32
terrenum_saxetum (
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z);

/*
 * FACIES SOLI: quadratum inter quattuor angulos - a (0, 0), b (1, 0),
 * c (1, 1), d (0, 1) - in duo triangula secatur per diagonalem cuius
 * termini altitudine MINUS differunt (pares: a - c). Ora rupis ergo
 * secundum diagonalem currit nec serram facit. Statua, textura et
 * tabula gressus hanc regulam unam sequuntur.
 */

/* VERUM: diagonalis a - c; FALSUM: b - d */
b32
terrenum_faciei_diagonalis (
    f32 ha,
    f32 h_b,
    f32 h_c,
    f32 h_d);

/* altitudo faciei in (u, v), ambo in [0, 1] (u secundum x, v
 * secundum z), et declivitas trianguli sui PER FACIEM (g_x, g_z:
 * ascensus per latus faciei; NIHIL licet) */
f32
terrenum_faciei_altitudo (
    f32  ha,
    f32  h_b,
    f32  h_c,
    f32  h_d,
    f32  u,
    f32  v,
    f32* g_x,
    f32* g_z);

/* res cellae (cx, c_z): cella quadratum TERRENUM_CELLA unitatum est,
 * angulo in (cx * CELLA, c_z * CELLA). VERUM si res ibi nascitur. */
b32
terrenum_res_cellae (
    constans TerrenumRegio* regio,
                       s32  cx,
                       s32  c_z,
               TerrenumRes* res);

#endif /* TERRENUM_H */
