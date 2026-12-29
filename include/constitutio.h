/* constitutio.h - CONSTITUTIO: tabula communis valorum declaratorum
 *
 * Moduli et additamenta valores DECLARANT; ludus eos per ansas legit.
 * Nomen non declaratum error est. Valor quisque ex STRATIS solvitur,
 * ab imo:
 *
 *     fundamentum    valor praestitutus declarationis
 *     generator      quod generator ex semine gignit
 *     additamenta    ordine suo (constitutio_ordo_additamentorum)
 *     manus          editiones hominis
 *     progressus     quod lusor effecit (plagula sua, historia sua)
 *
 * Stratum summum quod valorem dicit vincit, CAMPUS PRO CAMPO. Hoc
 * cascata est, et hic consulto licet: superpositio quaeque
 * declarata, nominata et scripta est (constitutio_explicare omnia
 * strata ostendit). docs/visiones/stml.html de documentis STML
 * loquitur, non de hac tabula.
 *
 * RECORDA: genus campos typatos declarat; recordum id stabile habet.
 * Vita recordi ipsa valor est qui per strata solvitur: additamentum
 * recordum ponit, manus tollit, revocatio reddit. Spatia id:
 *
 *     generator:regula:tentamen   genita (constitutio_id_genitum)
 *     additamentum.quidlibet      ex additamento
 *     quidlibet                   manu posita (sine '.' et ':')
 *     progressus:quidlibet        in progressu nata
 *
 * ergo strata diversa idem id numquam cudunt; id semel in strato
 * vivo adhibitum iterum non datur, etiam recordo remoto.
 *
 * QUID HIC NON EST: status simulationis currentis (loca, celeritates)
 * in structuris modulorum manet, numquam scribitur.
 *
 * EDITIO (ConstitutioGrex): operationes una aut plures, omnes aut
 * nullae. Primum omnia iudicantur, deinde scribuntur (si acta adsunt,
 * constitutio_acta.h), deinde applicantur. Recusatio nihil mutat et
 * causam reddit. Tempus, auctor et id a vocante veniunt: horologium
 * hic numquam legitur.
 *
 * LECTIO: ansa index est; constitutio_fractus et sorores tempore
 * constanti legunt, nihil allocant. Ansa ZEPHYRUM valorem neutrum
 * legit. Ansae valent dum tabula vivit.
 *
 * NUNTII: ludus mutationes haurit (constitutio_mutatio_proxima) aut
 * revisiones confert; nulla functio vocantis in media scriptura
 * vocatur.
 *
 * Tabulae plures simul vivunt; plagulis non eget.
 *
 * USUS:
 *   modulum "aura" instituere; valores declarare
 *     tabula = constitutio_creare(piscina);
 *     constitutio_modulum_instituere(tabula, "aura", I, &causa);
 *     constitutio_valores_declarare(tabula, "aura", valores, n,
 *         &causa);
 *   ansam semel quaerere, quoque quadro legere
 *     ansa = constitutio_ansa(tabula, "aura.vis",
 *         CONSTITUTIO_FRACTUS, &causa);
 *     vis = constitutio_fractus(tabula, ansa);
 *   editio hominis
 *     constitutio_ponere(tabula, CONSTITUTIO_MANUS, &auctor,
 *         "aura.vis", constitutio_valor_fractus(0.6f), &causa);
 */

#ifndef CONSTITUTIO_H
#define CONSTITUTIO_H

/* <aedilis corpus="lib/constitutio.c"/> */

#include "latina.h"
#include "piscina.h"
#include "chorda.h"
#include "xar.h"
#include "sigillum.h"
#include "constitutio_valor.h"

nomen structura Constitutio Constitutio;   /* opacum */

/* tabula vacua. Omnia in piscina data; NIHIL si memoria deest */
Constitutio*
constitutio_creare (
    Piscina* piscina);

/* scheda interna solvitur; cetera cum piscina abeunt */
vacuum
constitutio_destruere (
    Constitutio* tabula);


/* ==================================================
 * Declarationes
 * ================================================== */

/* valor aut campus unus. Textus omnes copiantur; NIHIL = absens */
nomen structura {
    constans character* titulus;       /* valor: "aura.vis" (segmentum
                                        * primum possessor est);
                                        * campus: "altitudo" */
      ConstitutioGenus  genus;
    constans character* praestitutum;  /* "0.35"; NIHIL = "" */
    constans character* minimum;
    constans character* maximum;       /* TEXTUS: octeti */
    constans character* gradus;
    constans character* optiones;      /* ELECTIO: "lenis fortis";
                                        * REFERENTIA: genus recordi */
    constans character* descriptio;    /* Anglice, pro visu */
    constans character* veteres;       /* nomina priora, spatiis
                                        * divisa */
                   i32 versio;        /* ZEPHYRUM = I */
                   b32 progreditur;   /* progressus eum mutare potest */
} ConstitutioDeclaratio;

/* modulus: possessor valorum, semper activus */
b32
constitutio_modulum_instituere (
             Constitutio* tabula,
      constans character* titulus,
                     i32  versio,
        ConstitutioCausa* causa);

/* valores possessoris (moduli aut additamenti) declarare: omnes aut
 * nulli */
b32
constitutio_valores_declarare (
                       Constitutio* tabula,
                constans character* possessor,
    constans ConstitutioDeclaratio* valores,
                               i32  numerus,
                  ConstitutioCausa* causa);

/* genus recordorum cum campis suis */
nomen structura {
                constans character* titulus;     /* "castella.turris" */
                constans character* descriptio;
                constans character* veteres;
    constans ConstitutioDeclaratio* campi;
                               i32  camporum;
                               b32  progreditur; /* progressus recorda
                                                 * addit et tollit */
} ConstitutioGenusRecordi;

b32
constitutio_genus_declarare (
                         Constitutio* tabula,
                  constans character* possessor,
    constans ConstitutioGenusRecordi* genus,
                    ConstitutioCausa* causa);


/* ==================================================
 * Additamenta
 * ================================================== */

nomen structura {
    constans character* titulus;   /* modulus aut additamentum */
                   i32  versio;    /* minima */
} ConstitutioPostulatum;

nomen structura {
                constans character* titulus;
                               i32  versio;
                constans character* descriptio;
    constans ConstitutioPostulatum* postulata;
                               i32  postulatorum;
} ConstitutioAdditamentum;

/* institutum nondum activum est: activatio editio hominis est
 * (constitutio_grex_activare) */
b32
constitutio_additamentum_instituere (
                         Constitutio* tabula,
    constans ConstitutioAdditamentum* additamentum,
                    ConstitutioCausa* causa);

/* quod additamentum dicebat tollitur, nomina eius recusantur; ansae
 * manent et quod infra est legunt. Denuo institui potest */
b32
constitutio_additamentum_removere (
             Constitutio* tabula,
      constans character* titulus,
        ConstitutioCausa* causa);

/* additamentum institutum sed malum: quod dicebat tollitur, activari
 * non potest, causa servatur (constitutio_lectio.h) */
vacuum
constitutio_additamentum_vitiare (
                  Constitutio* tabula,
           constans character* titulus,
    constans ConstitutioCausa* causa);

/* additamentum HOC CURSU SOLUM activare aut dimittere (optio lineae
 * mandati, proba). Locum suum inter additamenta tenet ut semper, sed
 * editio non est: acta, revocatio et sigillum strati MANUS id nesciunt,
 * et cum tabula perit. constitutio_grex_activare viam alteram, quae
 * manet, tenet.
 *
 * UTROQUE MODO iussum: semel valet; activum est dum alterutrum manet.
 * Ergo revocatio editionis additamentum hoc cursu iussum non
 * exstinguit, et dimissio hic additamentum per editionem activatum
 * non exstinguit.
 *
 * FALSUM (nihil mutatum): non adest, vitiatum est, postulatum deest,
 * aut (dimissio) aliud activum id postulat. Iterum idem iubere licet.
 * Contra, editio quae additamentum activat cuius postulatum hoc cursu
 * solum activum est recusatur: postea niti non posset */
b32
constitutio_additamentum_hoc_cursu_ponere (
             Constitutio* tabula,
      constans character* titulus,
                     b32  activum,
        ConstitutioCausa* causa);

nomen structura {
    chorda titulus;
    chorda descriptio;
       i32 versio;
       b32 adest;       /* institutum */
       b32 volitum;     /* per editionem activari iussum: manet */
       b32 hoc_cursu;   /* sine editione iussum: cum tabula perit */
       b32 activum;     /* re vera: iussum, sanum, postulata adsunt */
    chorda causa;       /* cur volitum non activum sit; aut vitium */
} ConstitutioStatusAdditamenti;

/* additamenta omnia ordine quo vincunt (ultimum summum); absentia
 * sed volita in fine. Xar de ConstitutioStatusAdditamenti */
Xar*
constitutio_ordo_additamentorum (
    constans Constitutio* tabula,
                 Piscina* piscina);


/* ==================================================
 * Strata inferiora: quod generatores et additamenta dicunt
 * ================================================== */

/* strata editionum; cetera per functiones infra numerantur */
#define CONSTITUTIO_MANUS       I
#define CONSTITUTIO_PROGRESSUS  II

nomen enumeratio {
    CONSTITUTIO_STRATUM_FUNDAMENTUM = ZEPHYRUM,
    CONSTITUTIO_STRATUM_MANUS,
    CONSTITUTIO_STRATUM_PROGRESSUS,
    CONSTITUTIO_STRATUM_GENERATOR,
    CONSTITUTIO_STRATUM_ADDITAMENTUM
} ConstitutioStratumGenus;

/* stratum generatoris possessoris dati (creatur si deest); ZEPHYRUM
 * si possessor ignotus. Generatores duo valorem eundem dicere non
 * possunt: secundus recusatur */
i32
constitutio_stratum_generatoris (
             Constitutio* tabula,
      constans character* possessor,
        ConstitutioCausa* causa);

i32
constitutio_stratum_additamenti (
             Constitutio* tabula,
      constans character* titulus,
        ConstitutioCausa* causa);

b32
constitutio_strato_valorem_ponere (
             Constitutio* tabula,
                     i32  stratum,
      constans character* titulus,
        ConstitutioValor  valor,
        ConstitutioCausa* causa);

/* Redde: recordum, aut ZEPHYRUM si recusatum */
i32
constitutio_strato_recordum_addere (
             Constitutio* tabula,
                     i32  stratum,
      constans character* genus,
                  chorda  id,
        ConstitutioCausa* causa);

/* recordum quodvis, etiam alienum aut nondum natum */
b32
constitutio_strato_campum_ponere (
             Constitutio* tabula,
                     i32  stratum,
      constans character* genus,
                  chorda  id,
      constans character* campus,
        ConstitutioValor  valor,
        ConstitutioCausa* causa);

b32
constitutio_strato_recordum_removere (
             Constitutio* tabula,
                     i32  stratum,
      constans character* genus,
                  chorda  id,
        ConstitutioCausa* causa);

/* quod stratum de recordo uno dicit oblivisci (pars mundi abit);
 * editiones hominis manent et recordo redeunte iterum valent */
vacuum
constitutio_strati_recordum_oblivisci (
    Constitutio* tabula,
            i32  stratum,
         chorda  id);

/* omnia strati generatoris aut additamenti oblivisci */
vacuum
constitutio_stratum_vacare (
    Constitutio* tabula,
            i32  stratum);

/* "generator:regula:tentamen" */
chorda
constitutio_id_genitum (
    constans character* generator,
    constans character* regula,
                   i32  tentamen,
               Piscina* piscina);

/* FASCICULUS: scripturae multae, solutio et nuntii semel in fine.
 * Intra eum lectiones valores priores dant. Nidificari potest */
vacuum
constitutio_fasciculum_incipere (
    Constitutio* tabula);

vacuum
constitutio_fasciculum_finire (
    Constitutio* tabula);


/* ==================================================
 * Lectio
 * ================================================== */

/* ansa valoris (nomen vetus quoque licet). ZEPHYRUM si nomen non
 * declaratum aut genus aliud; genus NULLUM = quodvis */
i32
constitutio_ansa (
    constans Constitutio* tabula,
      constans character* titulus,
        ConstitutioGenus  genus,
        ConstitutioCausa* causa);

b32
constitutio_veritas (
    constans Constitutio* tabula,
                     i32  ansa);

s32
constitutio_numerus (
    constans Constitutio* tabula,
                     i32  ansa);

f32
constitutio_fractus (
    constans Constitutio* tabula,
                     i32  ansa);

s32
constitutio_fixus (
    constans Constitutio* tabula,
                     i32  ansa);

/* index optionis */
s32
constitutio_electio (
    constans Constitutio* tabula,
                     i32  ansa);

/* TEXTUS, REFERENTIA, ELECTIO; vivit dum tabula */
chorda
constitutio_textus (
    constans Constitutio* tabula,
                     i32  ansa);

ConstitutioValor
constitutio_valor_ansae (
    constans Constitutio* tabula,
                     i32  ansa);

/* genus recordorum: index, aut ZEPHYRUM si non declaratum */
i32
constitutio_genus (
    constans Constitutio* tabula,
      constans character* titulus,
        ConstitutioCausa* causa);

/* campus in genere: I ..; ZEPHYRUM si non declaratus aut genus
 * valoris aliud */
i32
constitutio_campus (
    constans Constitutio* tabula,
                     i32  genus,
      constans character* titulus,
        ConstitutioGenus  genus_valoris,
        ConstitutioCausa* causa);

/* recordum per id; ZEPHYRUM si ignotum. Recordum notum vivere non
 * debet */
i32
constitutio_recordum (
    constans Constitutio* tabula,
                  chorda  id);

b32
constitutio_recordum_vivit (
    constans Constitutio* tabula,
                     i32  recordum);

chorda
constitutio_recordi_id (
    constans Constitutio* tabula,
                     i32  recordum);

i32
constitutio_recordi_genus (
    constans Constitutio* tabula,
                     i32  recordum);

/* recordum cuius ansa vita aut campus est; ZEPHYRUM si valor */
i32
constitutio_ansae_recordum (
    constans Constitutio* tabula,
                     i32  ansa);

/* ansa campi recordi: eadem quam valorum lectiones accipiunt */
i32
constitutio_campi_ansa (
    constans Constitutio* tabula,
                     i32  recordum,
                     i32  campus);

/* recorda viva generis, ordine id (non ordine insertionis). Xar de
 * i32 */
Xar*
constitutio_recorda (
    constans Constitutio* tabula,
                     i32  genus,
                 Piscina* piscina);


/* ==================================================
 * Editiones: manus et progressus
 * ================================================== */

nomen structura {
                chorda auctor;        /* quis; non vacuus */
                chorda additamentum;  /* cuius nomine; vacua = hominis
                                       * aut ludi ipsius */
                   s64 tempus;        /* millisecunda ab epocha, a
                                       * vocante */
} ConstitutioAuctor;

nomen enumeratio {
    CONSTITUTIO_PONERE = I,
    CONSTITUTIO_TOLLERE,               /* editio valoris tollitur */
    CONSTITUTIO_RECORDUM_ADDERE,
    CONSTITUTIO_RECORDUM_REMOVERE,
    CONSTITUTIO_RECORDUM_RESTITUERE,   /* remotum redit */
    CONSTITUTIO_CAMPUM_PONERE,
    CONSTITUTIO_CAMPUM_TOLLERE,
    CONSTITUTIO_ACTIVARE,
    CONSTITUTIO_DEACTIVARE,
    CONSTITUTIO_ORDINARE
} ConstitutioOperatioGenus;

nomen structura {
    ConstitutioOperatioGenus genus;
                      chorda titulus;  /* valor, genus recordi, aut
                                        * additamentum; ORDINARE:
                                        * tituli spatiis divisi */
                      chorda id;
                      chorda campus;
            ConstitutioValor valor;
                         i32 versio;   /* declarationis cum valor
                                        * scriptus est; ZEPHYRUM =
                                        * praesens */
            ConstitutioValor prius;    /* quod ante videbatur */
            ConstitutioValor infra;    /* quod strata inferiora
                                        * dicebant */
                         b32 habet_prius;  /* utrumque adest */
} ConstitutioOperatio;

nomen structura ConstitutioGrex ConstitutioGrex;   /* opacum */

/* stratum: CONSTITUTIO_MANUS aut CONSTITUTIO_PROGRESSUS. Textus in
 * piscinam copiantur. NIHIL si argumenta mala */
ConstitutioGrex*
constitutio_gregem_incipere (
                   Constitutio* tabula,
                           i32  stratum,
    constans ConstitutioAuctor* auctor,
                       Piscina* piscina);

vacuum
constitutio_grex_ponere (
         ConstitutioGrex* grex,
      constans character* titulus,
        ConstitutioValor  valor);

vacuum
constitutio_grex_tollere (
         ConstitutioGrex* grex,
      constans character* titulus);

/* campi per constitutio_grex_campum_ponere in eodem grege */
vacuum
constitutio_grex_recordum_addere (
         ConstitutioGrex* grex,
      constans character* genus,
                  chorda  id);

vacuum
constitutio_grex_recordum_removere (
         ConstitutioGrex* grex,
                  chorda  id);

vacuum
constitutio_grex_recordum_restituere (
         ConstitutioGrex* grex,
                  chorda  id);

vacuum
constitutio_grex_campum_ponere (
         ConstitutioGrex* grex,
                  chorda  id,
      constans character* campus,
        ConstitutioValor  valor);

vacuum
constitutio_grex_campum_tollere (
         ConstitutioGrex* grex,
                  chorda  id,
      constans character* campus);

vacuum
constitutio_grex_activare (
         ConstitutioGrex* grex,
      constans character* additamentum);

vacuum
constitutio_grex_deactivare (
         ConstitutioGrex* grex,
      constans character* additamentum);

/* additamenta non nominata post nominata veniunt, ordine
 * alphabetico; postulatum semper ante postulantem */
vacuum
constitutio_grex_ordinare (
         ConstitutioGrex* grex,
      constans character* tituli);

/* iudicare, scribere, applicare: totum aut nihil. Grex semel
 * committitur */
b32
constitutio_gregem_committere (
     ConstitutioGrex* grex,
    ConstitutioCausa* causa);

nomen structura {
              chorda locus;     /* "aura.vis", "genus/id/campus",
                                 * "genus/id" (vita) */
                 i32 ansa;
    ConstitutioValor ante;
    ConstitutioValor post;
} ConstitutioDifferentia;

/* PRAEVISIO: quid grex mutaret, nihil mutato. Xar de
 * ConstitutioDifferentia ordine loci; NIHIL si grex recusaretur */
Xar*
constitutio_gregem_praevidere (
     ConstitutioGrex* grex,
             Piscina* piscina,
    ConstitutioCausa* causa);

/* grex operationis unius */
b32
constitutio_ponere (
                   Constitutio* tabula,
                           i32  stratum,
    constans ConstitutioAuctor* auctor,
            constans character* titulus,
              ConstitutioValor  valor,
              ConstitutioCausa* causa);


/* ==================================================
 * Nuntii
 * ================================================== */

nomen enumeratio {
    CONSTITUTIO_VALOR_MUTATUS = I,
    CONSTITUTIO_CAMPUS_MUTATUS,
    CONSTITUTIO_RECORDUM_NATUM,
    CONSTITUTIO_RECORDUM_MORTUUM
} ConstitutioMutatioGenus;

nomen structura {
    ConstitutioMutatioGenus genus;
                        i32 ansa;
                        i32 recordum;   /* ZEPHYRUM si valor */
                        i32 campus;     /* ZEPHYRUM si valor aut vita */
} ConstitutioMutatio;

/* mutationem proximam haurire; FALSUM si nulla. Locus idem inter duos
 * haustus semel nuntiatur */
b32
constitutio_mutatio_proxima (
           Constitutio* tabula,
    ConstitutioMutatio* mutatio);

/* augetur cum quidquid solutum mutatur: observatores plures eam
 * conferunt */
i32
constitutio_revisio (
    constans Constitutio* tabula);


/* ==================================================
 * Relationes
 * ================================================== */

nomen structura {
    ConstitutioStratumGenus genus;
                     chorda titulus;   /* generator, additamentum,
                                        * possessor (fundamentum) */
           ConstitutioValor valor;
                        b32 activum;
                        b32 vincit;
} ConstitutioExplicatio;

/* strata omnia quae de ansa loquuntur, ab imo. Xar de
 * ConstitutioExplicatio */
Xar*
constitutio_explicare (
    constans Constitutio* tabula,
                     i32  ansa,
                 Piscina* piscina);

/* eadem ut textus legibilis, linea per stratum, '*' ante victorem */
chorda
constitutio_explicationem_scribere (
    constans Constitutio* tabula,
                     i32  ansa,
                 Piscina* piscina);

nomen structura {
              chorda locus;
                 i32 ansa;
              chorda victor;    /* additamentum summum */
              chorda victus;
    ConstitutioValor valor_victoris;
    ConstitutioValor valor_victi;
} ConstitutioConflictus;

/* loci ubi additamenta activa diversa dicunt; ordo per loco. Xar de
 * ConstitutioConflictus, linea per victum */
Xar*
constitutio_conflictus (
    constans Constitutio* tabula,
                 Piscina* piscina);

nomen structura {
              chorda locus;
                 i32 ansa;
    ConstitutioValor editus;   /* quod homo posuit */
    ConstitutioValor tunc;     /* quod infra erat cum poneret */
    ConstitutioValor nunc;     /* quod infra nunc est */
} ConstitutioDeclinatio;

/* editiones sub quibus fundamentum aut stratum inferius ex eo tempore
 * mutatum est. Valorem iterum ponere monitum tollit */
Xar*
constitutio_declinationes (
    constans Constitutio* tabula,
                     i32  stratum,
                 Piscina* piscina);

/* recorda de quibus strata loquuntur sed quae nemo posuit (generator
 * abest aut aliud gignit). Xar de i32 */
Xar*
constitutio_recorda_orba (
    constans Constitutio* tabula,
                 Piscina* piscina);

/* locus ansae ut textus */
chorda
constitutio_locus (
    constans Constitutio* tabula,
                     i32  ansa,
                 Piscina* piscina);

/* tabula soluta tota: "locus = valor" per lineam, ordine loci;
 * recorda viva sola. Tabulae aequales textum eundem dant */
chorda
constitutio_tabulam_scribere (
    constans Constitutio* tabula,
                 Piscina* piscina);

/* omnia ex nihilo solvere et cum tabula conferre. FALSUM: tabula
 * corrupta est, causa locum nominat */
b32
constitutio_probare (
    constans Constitutio* tabula,
        ConstitutioCausa* causa);

nomen structura {
    i32 valores;
    i32 genera;
    i32 recorda;       /* nota, etiam mortua */
    i32 nexus;         /* dicta stratorum omnium */
    i32 solutiones;    /* loci soluti ab ortu */
} ConstitutioCensus;

ConstitutioCensus
constitutio_census (
    constans Constitutio* tabula);

/* declaratio valoris aut campi ansae datae, pro tabella; NIHIL si
 * ansa mala */
nomen structura {
              chorda titulus;
              chorda descriptio;
              chorda possessor;
    ConstitutioForma forma;
    ConstitutioValor praestitutum;
                 i32 versio;
                 b32 progreditur;
} ConstitutioDescriptio;

b32
constitutio_describere (
    constans Constitutio* tabula,
                     i32  ansa,
   ConstitutioDescriptio* exitus);


/* ==================================================
 * Ligamina: valores in structuris modulorum vivi
 * ================================================== */

/* locus valoris in memoria moduli: b32*, s32* (NUMERUS, FIXUS,
 * ELECTIO), f32* aut chorda* secundum genus. mensura = magnitudo loci,
 * ut genus falsum recusetur. Memoria non tangitur */
b32
constitutio_ligare (
         Constitutio* tabula,
                 i32  ansa,
              vacuum* locus,
      memoriae_index  mensura,
    ConstitutioCausa* causa);

vacuum
constitutio_ligamen_solvere (
    Constitutio* tabula,
            i32  ansa);

/* quod modulus nunc tenet (tabula non mutatur); FALSUM si non
 * ligata */
b32
constitutio_ligatum_legere (
    constans Constitutio* tabula,
                     i32  ansa,
        ConstitutioValor* exitus);

/* valores solutos ex ultima scriptione mutatos (omnia: cunctos) in
 * memoriam modulorum scribere. SOLUM hic scribitur: ludus inter
 * passus vocat.
 * Redde: numerum locorum scriptorum. SCRIPTIO PRIMA post ligationem
 * locum semper scribit et numerat, etiam si idem ibi iam erat (tabula
 * memoriam moduli non legit); ergo ludus semel VERUM vocat cum omnia
 * ligata sunt, et inde numerus FALSUM vocati mutata sola dicit */
i32
constitutio_ligata_scribere (
    Constitutio* tabula,
            b32  omnia);


/* ==================================================
 * Pro actis (constitutio_acta.h)
 * ================================================== */

/* vocatur grege iam iudicato, tabula nondum mutata: scribit ET per
 * constitutio_proicere applicat. FALSUM: nihil fit */
nomen b32 (*ConstitutioScriptor) (
                      vacuum* ctx,
    constans ConstitutioGrex* grex,
            ConstitutioCausa* causa);

/* scriptor unus per stratum: FALSUM si alius iam sedet. functio NIHIL
 * tollit */
b32
constitutio_scriptorem_ponere (
            Constitutio* tabula,
                    i32  stratum,
    ConstitutioScriptor  scriptor,
                 vacuum* ctx);

constans ConstitutioAuctor*
constitutio_grex_auctor (
    constans ConstitutioGrex* grex);

i32
constitutio_grex_numerus (
    constans ConstitutioGrex* grex);

constans ConstitutioOperatio*
constitutio_grex_operatio (
    constans ConstitutioGrex* grex,
                         i32  index);

/* operationem actam in stratum MANUS aut PROGRESSUS applicare: leges
 * status (vivitne recordum, adestne iam) praetermittuntur, declaratio
 * et valor iudicantur */
b32
constitutio_proicere (
                     Constitutio* tabula,
                             i32  stratum,
    constans ConstitutioOperatio* operatio,
                ConstitutioCausa* causa);

/* stratum MANUS (cum electionibus additamentorum) aut PROGRESSUS
 * vacare */
vacuum
constitutio_proiectionem_vacare (
    Constitutio* tabula,
            i32  stratum);

/* status strati ut operationes quae eum ex vacuo reddunt. Xar de
 * ConstitutioOperatio */
Xar*
constitutio_stratum_enumerare (
    constans Constitutio* tabula,
                     i32  stratum,
                 Piscina* piscina);

/* sigillum strati, per operationem renovatum (non ex toto) */
Sigillum
constitutio_sigillum_strati (
    constans Constitutio* tabula,
                     i32  stratum);

/* sigillum declarationum omnium et versionum: mutatum = acta denuo
 * legenda sunt */
Sigillum
constitutio_sigillum_declarationum (
    constans Constitutio* tabula);

/* textum valoris versionis veteris in proximam vertere; FALSUM =
 * verti non potest */
nomen b32 (*ConstitutioRenovatio) (
     chorda  vetus,
    Piscina* piscina,
     chorda* novus);

/* renovatio valoris aut campi ("genus.campus" per ansam non datur:
 * titulus valoris, aut genus et campus) ex versione data in proximam */
b32
constitutio_renovationem_ponere (
             Constitutio* tabula,
      constans character* titulus,
      constans character* campus,
                     i32  versio,
    ConstitutioRenovatio  renovatio,
        ConstitutioCausa* causa);

b32
constitutio_adest_additamentum (
    constans Constitutio* tabula,
                  chorda  titulus);

#endif /* CONSTITUTIO_H */
