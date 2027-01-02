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

/* SPECIES ARBORUM: terrenum nullam nominat. Ludus species suas regioni
 * addit (terrenum_speciem_addere); numerus speciei (TerrenumRes.arbor)
 * locus eius in ordine additionis est. Sine speciebus nulla arbor
 * nascitur. Maximum e bitis TerrenumRegio.arbores_omissae */
#define TERRENUM_ARBORES_MAXIMAE XXXII

/* formula sine arbore dominante */
#define TERRENUM_ARBOR_NULLA TERRENUM_ARBORES_MAXIMAE

/* FORMULAE quas terrenum habet: ubi species crescat (TerrenumSedes).
 * Plaga loci eandem formulam habet quam plaga cuius nomen gerit */
enumeratio {
    TERRENUM_FORMULA_PINETUM = 0,
    TERRENUM_FORMULA_LUCUS,         /* silva vetus in pineto */
    TERRENUM_FORMULA_PRATUM,        /* apertum, floribus */
    TERRENUM_FORMULA_SAXETUM,       /* campus saxorum */
    TERRENUM_FORMULA_ULIGO,         /* locus udus in pineto */
    TERRENUM_FORMULA_PALUS,
    TERRENUM_FORMULA_TUMULUS,       /* terra sicca in palude */
    TERRENUM_FORMULA_STAGNUM,       /* aqua aperta in palude */
    TERRENUM_FORMULA_HARUNDINETUM,
    TERRENUM_FORMULA_LITUS,         /* harena; silva nulla */
    TERRENUM_FORMULA_SILVA_ALTA,    /* silva montana */
    TERRENUM_FORMULA_ALPINA,        /* supra silvam */
    TERRENUM_FORMULA_RUPES,         /* saxum nudum */
    TERRENUM_FORMULA_NIX,
    TERRENUM_FORMULAE_NUMERUS
};

/* quomodo species in formula crescat */
enumeratio {
    TERRENUM_CRESCIT_NUSQUAM = 0,
    /* arbor DOMINANS silvae formulae; numerus neglegitur. Species
     * posterior priorem pellit */
    TERRENUM_CRESCIT_DOMINANS,
    /* numerus: quota pars arborum speciei 'ex' haec fiat (0 .. 1) */
    TERRENUM_CRESCIT_PARS,
    /* numerus: quota pars cellarum quas silva non tenet hanc plantam
     * ferat (0 .. 1; frutices, gramina alta, arbores ubi formula
     * silvam non habet). Inter 'aqua_supra' et 'aqua_infra' crescit;
     * ante saxa et flores locum occupat, numquam in pariete rupis */
    TERRENUM_CRESCIT_COPIA
};

nomen structura {
    i32 formula;    /* TERRENUM_FORMULA_* */
    i32 modus;      /* TERRENUM_CRESCIT_* */
    f32 numerus;
} TerrenumSedes;

#define TERRENUM_SEDES_MAXIMAE XII

/* quam regulam species poscat */
#define TERRENUM_POSCIT_NIHIL   ZEPHYRUM
#define TERRENUM_POSCIT_PETRAM  I     /* schistus aut tofus notus sit */
#define TERRENUM_POSCIT_TOFUM   II    /* in tofo ipso solum crescit */
#define TERRENUM_POSCIT_CALOREM III   /* in regione calida solum */

/* SPECIES una arborum. Series ludi viva maneat quamdiu regio (et
 * copiae ex ea factae) vivit.
 *
 * PARS in loco (modi PARS et COPIA): numerus sedis * favor * turma, ubi
 *     favor = basis + densitas * D + altum * A + humidum * H
 * D densitas silvae in loco (0 .. 1), A altitudo supra aquam (0 ad I
 * unitatem, 1 ad IX), H prope aquam (1 ad I unitatem, 0 ad VII).
 * TURMA (0 .. 2, media I): campus lentus speciei proprius, ut arbores
 * eiusdem speciei una stent. 'ora' in ora silvae (1 - D) additur.
 * Denique petra loci numerum mutat (in_schisto, in_granito). */
nomen structura {
    constans character* titulus;    /* unicus: "acer" */
    /* species cuius arbores pro parte haec fiunt; ANTE hanc addita.
     * NIHIL: species nullas PARTES habet */
    constans character* ex;

    /* facies */
    b32 lata;           /* folia lata (sonus frondium, forma
                         * simplex); FALSUM: conifera */
    b32 nuda_hieme;     /* folia hieme amittit: procul non pingitur,
                         * nivem non gerit */
    b32 procul;         /* e longinquo pingitur; FALSUM: frutex */
    i32 folium;         /* forma folii autumno cadentis, quam hospes
                         * legit */
    b32 folium_varium;  /* folia coloris varii */

    /* turma: semen campi et sortis (0: ambo ex titulo), longitudo
     * undae, limites campi inter quos turma a 0 ad 2 crescit */
    i32 turmae_semen;
    i32 turmae_sors;
    f32 turmae_unda;
    f32 turmae_infra;
    f32 turmae_supra;

    /* favor loci */
    f32 basis;
    f32 densitas;
    f32 altum;
    f32 humidum;
    f32 ora;

    /* PETRA sub solo (TerrenumRegio.petra): quanto plures in schisto,
     * quanto in granito. 0: idem numerus; I: duplo plures; -0.5:
     * dimidia pars; -I: nulla. In confinio miscentur. Regio sine
     * petra ea neglegit */
    f32 in_schisto;
    f32 in_granito;
    /* TERRENUM_POSCIT_*: sine regula sua non crescit, ergo mundi
     * priores immutati manent */
    i32 petram_poscit;
    /* TOFUS (TerrenumRegio.tofus): quanto plures in imo vallis clausae
     * et umbrosae, quanto in tabula sicca supra eam; ut in_schisto */
    f32 in_valle;
    f32 in_tabula;
    /* REGIO CALIDA (TerrenumRegio.calor): idem; -I: calore evanescit */
    f32 in_calido;
    /* parens alter in regione calida, ubi 'ex' ipse evanuit; NIHIL:
     * nullus */
    constans character* ex_calido;

    /* modus COPIA: altitudo soli supra aquam unde et quousque
     * crescat; negativa: in vado. Ambo 0: a 0.2 sursum sine fine */
    f32 aqua_supra;
    f32 aqua_infra;

    /* AREA DESERTA (TerrenumForma.aetas_areae): pondus inter species
     * quae primo redeunt, et inter eas quae postea */
    f32 area_nova;
    f32 area_vetus;

    TerrenumSedes sedes[TERRENUM_SEDES_MAXIMAE];
} TerrenumSpecies;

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
    i32 genus;             /* TERRENUM_FORMULA_* */
    f32 scala_arborum;     /* 1 ordinaria */
    f32 aetas_arborum;     /* 0 iuvenes .. 1 veteres: aetas media */
    /* ex speciebus regionis (terrenum_speciem_addere): species
     * dominans aut TERRENUM_ARBOR_NULLA, et numerus PARTIS cuiusque */
    i32 arbor;
    f32 partes[TERRENUM_ARBORES_MAXIMAE];
    f32 copiae[TERRENUM_ARBORES_MAXIMAE];   /* modus COPIA */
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
    /* VERUM: forma semper stat (oppidum): index situum, qui formas suas
     * mutat dum ambulatur, eam non tollit */
                      b32 perpetua;
    /* VERUM: intra spatium_rupis tofus quoque non vestitur (murus in
     * rupe stat). FALSUM: tofus formam ignorat */
                      b32 tofus_vetatur;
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

/* PETRA SUB SOLO: quae petra in puncto superficiei iaceat, 0 granitum
 * .. 1 schistus, in confinio leniter (terrenum_petrae_quota,
 * terrenum_petra.h). Solum ex schisto divitius et altius est: arbores
 * maiores, species aliae (TerrenumSpecies.in_schisto).
 * Granitum silvam ordinariam fert.
 *
 * Vocatio PURA sit et datum non mutetur dum regio vivit (ut formae
 * positae). */
nomen f32 (*TerrenumPetraQuota)(
    constans vacuum* datum,
                f32  x,
                f32  y,
                f32  z);

nomen structura {
    TerrenumPetraQuota  quota;    /* NIHIL: petra nihil mutat */
       constans vacuum* datum;
                   f32  copia;    /* quanto densior silva in schisto
                                   * (0.2: quinta parte plures;
                                   * negativum: pauciores) */
                   f32 aetas;    /* aetati arborum in schisto
                                   * additur */
} TerrenumPetraSoli;

/* TOFUS SUB SOLO: petra porosa aquam bibit. Tabula supra ergo sicca
 * est, imum vallis clausae frigidum, umbrosum, udum (terrenum_situs).
 * 'quota' 0 .. 1 ut TerrenumPetraSoli (terrenum_tofi_solum.h) */
nomen structura {
    TerrenumPetraQuota  quota;    /* NIHIL: tofus nihil mutat */
       constans vacuum* datum;
    /* locus udus iuxta fontes et rivos eorum, 0 .. 1; NIHIL: nullus */
    TerrenumPetraQuota  udum;
       constans vacuum* udi_datum;
} TerrenumTofiSoli;

/* COLOR SAXI NUDI per locum (petra alia, color alius): 'rgb' colorem
 * saxi regionis (sRGB 0 .. 255) tenet, vocatio eum mutat aut relinquit.
 * PURA sit, datum non mutetur dum regio vivit */
nomen vacuum (*TerrenumColorSaxi)(
    constans vacuum* datum,
                f32  x,
                f32  z,
                f32* rgb);

/* SEDES operum hominum (castella, castra, antra) et gigantum ex insula
 * tota electae, ne quaeque cella suum sine vicinis poscat, et spatia
 * aliis servata (ambulator_sedes.h). Vocationes PURAE sint, datum non
 * mutetur dum regio vivit. NIHIL: cella quaeque licet, terra tota vacat */
enumeratio {
    TERRENUM_SEDES_CASTELLUM = 0,
    TERRENUM_SEDES_CASTRA,
    TERRENUM_SEDES_ANTRUM,
    TERRENUM_SEDES_GIGAS,
    TERRENUM_SEDIUM_GENERA
};

/* cella secundum latus generis sui (CASTELLA_SITUS_CELLA,
 * CASTRA_CELLA, ANTRUM_CELLA, AMBULATOR_GIGANTIS_CELLA) */
nomen b32 (*TerrenumSedesLicet)(
    constans vacuum* datum,
                i32  genus,
                s32  cella_x,
                s32  cella_z);

nomen structura {
       TerrenumSedesLicet licet;
    /* spatium a proximo loco servato, infra 0 intra eum */
    TerrenumFormaAltitudo  servatum;
          constans vacuum* datum;
} TerrenumOpera;

/* VIA TRITA (terrenum_viae.h): solum ad libram viae trans viam planum
 * est, in latere superiore fossum, in inferiore aggeratum; color et
 * plantae eam sequuntur. Vocatio PURA sit, datum non mutetur dum regio
 * vivit */
#define TERRENUM_VIAE_SPATIUM  12.0f

enumeratio {
    TERRENUM_VIAE_SEMITA = 0,     /* trita tantum: solum manet */
    TERRENUM_VIAE_CALLIS,
    TERRENUM_VIAE_HERBOSA,        /* sulci rotarum, medium herbosum */
    TERRENUM_VIAE_TRITA,          /* sulci in terra nuda */
    TERRENUM_VIAE_PONS            /* solum nec formatur nec pingitur
                                   * (pondus 0); saxa et plantae absunt */
};

nomen structura {
    f32 spatium;        /* a margine viae; infra 0: in via */
    f32 a_media;        /* a media via */
    f32 dimidium;
    f32 altitudo;       /* libra viae ibi */
    f32 pondus;         /* 0 .. 1: quantum solum formetur */
    i32 genus;          /* TERRENUM_VIAE_* */
    f32 laxamentum;     /* saxa et plantae tanto longius absunt */
} TerrenumViaeLocus;

/* via proxima; FALSUM (locus intactus) si nulla intra
 * TERRENUM_VIAE_SPATIUM */
nomen b32 (*TerrenumViamQuaerere)(
       constans vacuum* datum,
                   f32  x,
                   f32  z,
     TerrenumViaeLocus* locus);

nomen structura {
    TerrenumViamQuaerere  quaerere;      /* NIHIL: viae nullae */
         constans vacuum* datum;
} TerrenumVia;

/* species regioni addita, seminibus et parente iam inventis */
nomen structura {
    constans TerrenumSpecies* species;
                         i32  ex;     /* aut TERRENUM_ARBOR_NULLA */
                         i32  ex_calido;    /* idem */
                         i32  semen;
                         i32  sors;
} TerrenumArbor;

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
     * numerus speciei): qui regionem pingit eas ipse ponit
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
      TerrenumPetraSoli petra;
       TerrenumTofiSoli tofus;
                    /* 0 frigida (ut semper) .. 1 circa mare
                     * medium: arbores semper virides pro betulis */
                    f32 calor;
    /* CLIMA: calor per locum (0 .. 1); ubi datur, pro calore valet.
     * Vocatio PURA sit, datum non mutetur dum regio vivit */
    TerrenumFormaAltitudo  clima;
          constans vacuum* climatis_datum;
    /* species arborum: terrenum_speciem_addere sola scribit */
                   i32 specierum;
         TerrenumArbor species[TERRENUM_ARBORES_MAXIMAE];
    /* VERUM: in terra longinqua facies praerupta tota saxum est
     * (rupes recta angustior est quam pixelum eius) */
                   b32 rupes_procul;
    /* locus (TerrenumLoca) ubi gramen non crescit, ut in via trita:
     * index eius + I; 0: nullus */
                   i32 locus_nudus;
    /* prope, procul, in horizonte idem; NIHIL: color formularum */
        TerrenumColorSaxi  color_saxi;
          constans vacuum* color_saxi_datum;
            TerrenumOpera  opera;
              TerrenumVia  via;
    /* NUDUM: spatium a proxima re quam hospes posuit et terra ipsa
     * nescit (formae schisti insulae), infra 0 intra vestigium eius.
     * Arbores, saxa, herbae: non propius TERRENUM_NUDUM_RERUM; gramen:
     * TERRENUM_NUDUM_GRAMINIS; rupes vestita: TERRENUM_NUDUM_RUPIS
     * (res ipsa clivum ibi tegit). In forma posita neglegitur.
     * Vocatio PURA sit, datum non mutetur dum regio vivit. NIHIL:
     * nulla res talis */
    TerrenumFormaAltitudo  nudum;
          constans vacuum* nudi_datum;
} TerrenumRegio;

#define TERRENUM_NUDUM_RERUM     1.5f
#define TERRENUM_NUDUM_GRAMINIS  0.3f
#define TERRENUM_NUDUM_RUPIS    -1.0f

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
    i32 arbor;       /* numerus speciei, si genus ARBOR */
    f32 aetas;       /* si genus ARBOR: 0 iuvenis .. 1 vetus; arbores
                      * vicinae aetate similes (cohortes) */
    f32 apertura;    /* si genus ARBOR: 0 in silva densa .. 1 in
                      * aperto (forma arboris: silvae aut campi) */
} TerrenumRes;

/* APERTURA: via libera ab ostio foras (os antri), a rupibus vestitis
 * (terrenum_moles.h) vacua servanda usque ad caelum - tabula gressus
 * unam altitudinem per cellam habet, ergo et saxum supra ostium viam
 * clauderet */
nomen structura {
    f32 x;          /* medium limen */
    f32 z;
    f32 foras_x;    /* unitas: a rupe foras */
    f32 foras_z;
    f32 retro;      /* quantum post limen quoque vacuum est */
    f32 longitudo;  /* quam longe foras */
    f32 dimidium;   /* dimidia latitudo in limine */
    f32 expansio;   /* quantum dimidium per unitatem foras crescit */
} TerrenumApertura;

/* quam alte (x, z) intra aperturam iacet, in unitatibus: positivum
 * intus, negativum extra */
f32
terrenum_aperturae_altitudo (
    constans TerrenumApertura* a,
                          f32  x,
                          f32  z);

/* tofus et schistus tanto post marginem viae praeciduntur: anguli
 * acuti reticuli tenebras portae aliter transirent */
#define TERRENUM_APERTURAE_LAXITAS  0.25f

/* idem in apertura proxima tabulae; longe negativum: extra omnes, aut
 * nullae (NIHIL et 0) */
f32
terrenum_aperturarum_altitudo (
    constans TerrenumApertura* aperturae,
                          i32  numerus,
                          f32  x,
                          f32  z);

/* apertura quadratum (x0, z0, latus) tangit aut paene tangit? */
b32
terrenum_apertura_tangit (
    constans TerrenumApertura* a,
                          f32  x0,
                          f32  z0,
                          f32  latus);

/* regio plagae datae cum formula sua et plagis minoribus suis; sine
 * speciebus arborum (terrenum_speciem_addere) */
TerrenumRegio
terrenum_regio (
    i32 semen,
    i32 plaga);

/*
 * terrenum_speciem_addere - species in regione crescere incipit
 *
 * Minores iam additos et postea addendos aeque tenet. Numerus speciei
 * numerus earum quae antea additae sunt est.
 *
 * Redde: FALSUM (nihil mutatum) si argumentum NIHIL, titulus deest aut
 * iam adest, 'ex' nondum addita est, sedes prava est, aut
 * TERRENUM_ARBORES_MAXIMAE iam adsunt
 */
b32
terrenum_speciem_addere (
               TerrenumRegio* regio,
    constans TerrenumSpecies* species);

/* species numeri dati; NIHIL si ignota */
constans TerrenumSpecies*
terrenum_species (
    constans TerrenumRegio* regio,
                       i32  arbor);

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

/* opus generis (TERRENUM_SEDES_*) in cella stare licet? */
b32
terrenum_sedes_licet (
    constans TerrenumRegio* regio,
                       i32  genus,
                       s32  cella_x,
                       s32  cella_z);

/* circulus nulli loco servato incidit? */
b32
terrenum_sedes_vacat (
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z,
                       f32  radius);

/* spatium a margine viae proximae, infra 0 in ea; numerus magnus si
 * nulla prope est */
f32
terrenum_viae_spatium (
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z);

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

/* formas perpetuas in initium seriei colligere, ceteras delere. Redde:
 * numerus manentium */
i32
terrenum_formas_perpetuas_tenere (
    TerrenumForma* formae,
              i32  capacitas);

/* forma posita opera alia (antra, gigantes) a puncto arcet: ubi pondus
 * habet. Forma PERPETUA (oppidum) circulum latiorem tenet quam terra eius:
 * ubi sedes servantur (opera.servatum), terra servata sola arcet */
b32
terrenum_formae_arcent (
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

/* pondus LOCI NUDI (viae tritae; TerrenumRegio.locus_nudus): 0 .. I;
 * 0 si regio talem locum non habet */
f32
terrenum_nuditas (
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

/* SITUS: quam clausus locus sit. I imum vallis angustae, -0.5
 * planities aperta, -I ora aut vertex. Ex altitudine orbis circa
 * punctum */
f32
terrenum_situs (
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z);

/* calor loci: clima hospitis, fine strepitu flexo, aut calor regionis */
f32
terrenum_calor_in (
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

/* radius in plano saxi quod in cella (cx, c_z) iacet; @scala: rei
 * (TerrenumRes.scala). Parva saepius quam magna */
f32
terrenum_saxi_radius (
    constans TerrenumRegio* regio,
                       s32  cx,
                       s32  c_z,
                       f32  scala);

/* res cellae (cx, c_z): cella quadratum TERRENUM_CELLA unitatum est,
 * angulo in (cx * CELLA, c_z * CELLA). VERUM si res ibi nascitur. */
b32
terrenum_res_cellae (
    constans TerrenumRegio* regio,
                       s32  cx,
                       s32  c_z,
               TerrenumRes* res);

#endif /* TERRENUM_H */
