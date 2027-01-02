/*
 * statua_pictrix.h - statuae locatae per machinam graphicam: eadem
 * pictura quam statua_scaenam_pingere_oculo programmate facit
 * (project-specs/pictura-gpu-spec.md, gradus III)
 *
 * INTROITUS idem est ac pictoris programmati: tabula StatuaLocata et
 * StatuaOculus. Ex eis quoque quadro tabula pictionum fit (data
 * plana) quae pictrici datur.
 *
 * PICTURA EADEM: claritas plana per triangulum ex normali faciei
 * (STATUA_LUX_FUNDI, lux oculi), pixelum texturae proximum, involutio
 * materiae, limen alpha, tergum excisum nisi materia bilateralis,
 * matrix speculans. Margines triangulorum pixelo uno differre possunt
 * (machina aliter rotundat); fundus non pingitur - vocans metam
 * purgat.
 *
 * PRAEPARATIO (regula VIII): statua ante picturam paratur
 * (statua_pictrix_parare): vertices et indices in machinam eunt,
 * texturae quoque. Res per CONTENTUM agnoscuntur (friatio): duae
 * statuae cum eisdem verticibus copias communes habent, duae cum
 * eadem textura texturam unam. Locata cuius statua parata non est
 * NON pingitur et numeratur (imparatae) - error non est: sic statua
 * dum paratur abesse potest.
 *
 * Statua parata vivere et immutata manere debet donec dimittitur:
 * materiae, nodi et partes eius quoque quadro leguntur.
 *
 * COACERVATIO: partes visae per faciem, statuam et partem ordinantur;
 * partes eiusdem clavis UNA pictio fiunt cum instantiis (arbor
 * centies posita: pictio una per partem eius, non centum).
 *
 * VIA LUCIS (gradus IV; statua_pictrix_scaenam_pingere): eadem
 * scaena per ordinem transituum (pictrix_ordo.h) in lucem LINEAREM
 * sine fine pingitur et in fine in colores schirmi vertitur.
 * Transitus: "caelum" (gradus caeli et sol in metam "lux"), "scaena"
 * (partes illuminatae in "lux" et "profunditas"), "tonus" ("lux" in
 * fenestram). Quisque per statua_pictrix_ordo exstingui, monstrari
 * et metiri potest. Lux: sol secundum cosinum, caelum desuper et
 * humus desubter secundum normalem faciei. Materia emissiva non
 * illuminatur sed lucet.
 *
 * UMBRAE ET NEBULA (gradus V): transitus "umbrae" scaenam ex sole
 * in tabulam umbrarum (meta "tabula_umbrarum", mensurae fixae) pingit;
 * "scaena" eam legit et lucem solis ubi tegitur tollit (lux caeli et
 * humi manet). Una tabula circa punctum ante oculum
 * (StatuaPictrixLux.umbrarum_distantia); extra eam nulla umbra, cum
 * transitu molli. Quod extra visum oculi stat umbram intra visum
 * iacit. Materia emissiva umbram non iacit; limen alpha excidit.
 * Transitus "nebula" post scaenam colorem nebulae super lucem miscet
 * secundum distantiam et altitudinem; caelum non tangit. Uterque
 * exstinctus picturam sine eo relinquit.
 *
 * Ubi pictrix corpus non habet (pictrix_creare NIHIL),
 * statua_pictrix_creare NIHIL reddit.
 */

#ifndef STATUA_PICTRIX_H
#define STATUA_PICTRIX_H

/* <aedilis corpus="lib/statua_pictrix.c"/> */

#include "latina.h"
#include "piscina.h"
#include "statua.h"
#include "statua_pictura.h"
#include "pictrix.h"
#include "pictrix_ordo.h"

/* Insula vestita una sola tempestate anni ad mille statuas venit;
 * formae arborum temporum priorum manent. Si augentur: bita clavis
 * (statua_pictrix.c) et tabulae pictricis (pictrix_*: II copiae per
 * statuam) sequantur */
#define STATUA_PICTRIX_STATUAE_MAXIMAE   4096
#define STATUA_PICTRIX_TEXTURAE_MAXIMAE  4096
#define STATUA_PICTRIX_FIDAE_MAXIMAE     32
#define STATUA_PICTRIX_HOROLOGIUM        XV    /* locus horologii
                                                * pictricis quem
                                                * pingere occupat */
/* Ordo viae lucis locos horologii I .. XIII occupat; ZEPHYRUS et XIV
 * vocanti manent. */

#define STATUA_PICTRIX_META_LUCIS          "lux"
#define STATUA_PICTRIX_META_PROFUNDITATIS  "profunditas"
#define STATUA_PICTRIX_TRANSITUS_CAELI     "caelum"
#define STATUA_PICTRIX_TRANSITUS_SCAENAE   "scaena"
#define STATUA_PICTRIX_TRANSITUS_TONI      "tonus"
#define STATUA_PICTRIX_META_UMBRARUM       "tabula_umbrarum"
#define STATUA_PICTRIX_TRANSITUS_UMBRARUM  "umbrae"
#define STATUA_PICTRIX_TRANSITUS_NEBULAE   "nebula"
#define STATUA_PICTRIX_TRANSITUS_AQUAE     "aqua"
#define STATUA_PICTRIX_META_ACIEI          "lux_hebes"
#define STATUA_PICTRIX_TRANSITUS_ACIEI     "acies"
#define STATUA_PICTRIX_UMBRARUM_MENSURA    4096u  /* latus tabulae */
#define STATUA_PICTRIX_META_FOCORUM        "umbrae_focorum"
#define STATUA_PICTRIX_TRANSITUS_FOCORUM   "umbrae focorum"
#define STATUA_PICTRIX_FOCI_UMBRAE         IV    /* foci umbrosi
                                                  * plurimi */
#define STATUA_PICTRIX_FOCI_FACIES         512u  /* latus faciei cubi,
                                                  * pixela */
/* foci densi (StatuaPictrixLux.foci_densi): omnes umbrosi */
#define STATUA_PICTRIX_FOCI_FACIES_DENSAE  384u

nomen structura StatuaPictrix StatuaPictrix;

nomen structura {
    i32 pictiones;      /* partes visae machinae datae */
    i32 coacervatae;    /* pictiones post coacervationem (una per
                         * faciem, statuam et partem) */
    i32 pictae;         /* quot ex coacervatis pictrix pinxit (minus:
                         * error usus aut transitus exstinctus) */
    i32 praeteritae;    /* partes extra visum (sphaerae locatae) */
    i32 imparatae;      /* locatae quarum statua parata non est */
    i32 nimiae;         /* partes ultra pictionum maximum omissae
                         * (visae et umbrantes simul) */
    i32 umbrantes;      /* partes in tabulam umbrarum pictae */
    i32 trianguli;      /* partium visarum */
    i32 trianguli_umbrarum;
    i32 parvae;         /* statuae per qualitatem omissae (res_minima,
                         * umbra_minima) */
    i32 focorum;        /* foci qui umbras iecerunt */
    i32 trianguli_focorum;  /* in facies omnes pictorum */
    i32 facies_focorum;     /* facies hoc quadro iterum pictae: ubi
                             * nihil mutatum est umbra manet */
    i32 trianguli_observati;    /* ex 'trianguli': statuarum quas
                         * statua_pictrix_observare notavit */
} StatuaPictrixNumeri;

/* QUALITAS picturae: quantum operae et memoriae pictura poscat. Mundus
 * idem manet; sola pictura simplicior fit. Ordinaria
 * (statua_pictrix_qualitas_ordinaria): pictura plena. */
nomen structura {
    f32 scala;              /* latus picturae ante amplificationem;
                             * 1 plena */
    i32 umbrarum_latus;     /* tabulae umbrarum, pixela; ZEPHYRUM:
                             * nullae umbrae, nulla tabula */
    f32 umbrarum_ratio;     /* distantia umbrarum per hanc
                             * multiplicatur */
    i32 texturae_latus;     /* textura maior per dimidia minuitur;
                             * ZEPHYRUM: numquam. Mutata: texturae
                             * statuarum paratarum denuo fiunt */
    f32 res_minima;         /* statua tota omittitur si radius eius
                             * in pictura hac parte dimidiae
                             * altitudinis minor est; 0: nulla. Quae
                             * cyclos habent semper pinguntur */
    f32 umbra_minima;       /* item, umbra eius sola */
    b32 sine_acie;          /* acies visus numquam; meta eius abest */
    b32 sine_tabulis;       /* relevum et asperitas numquam */
    b32 umbrator_simplex;   /* simplex.umbrator pro lucido */
    i32 focorum_umbrae;     /* quot foci umbras iaciant, usque ad
                             * STATUA_PICTRIX_FOCI_UMBRAE; ZEPHYRUM:
                             * nulli */
} StatuaPictrixQualitas;

/* quam plenae tabulae statuarum paratarum sint */
nomen structura {
    i32 statuae;            /* nunc paratae */
    i32 statuae_maximae;    /* STATUA_PICTRIX_STATUAE_MAXIMAE */
    i32 geometriae;         /* idem limes ac statuarum */
    i32 texturae;
    i32 texturae_maximae;   /* STATUA_PICTRIX_TEXTURAE_MAXIMAE */
} StatuaPictrixOnus;

/*
 * statua_pictrix_creare - apparatus et truncos semel creare
 *
 * @pictionum_maximum: partes per quadrum summum; ultra id omittuntur
 *                     et numerantur
 *
 * @piscina: tenetur, et in pictione quoque allocat (statua primum
 *           visa): ne eam per piscina_reficere intra quadrum reficias;
 *           quod quadri unius est piscinam suam habeat
 *
 * Redde: NIHIL si pictrix aut piscina NIHIL, maximum ZEPHYRUM, memoria
 * deficit aut machina res negat
 */
StatuaPictrix*
statua_pictrix_creare (
    Piscina* piscina,
    Pictrix* pictrix,
        i32  pictionum_maximum);

StatuaPictrixQualitas
statua_pictrix_qualitas_ordinaria (
    vacuum);

/* Ex quadro proximo valet. NIHIL: ordinaria */
vacuum
statua_pictrix_qualitatem_ponere (
                     StatuaPictrix* sp,
    constans StatuaPictrixQualitas* qualitas);

/* Omnes res suas in machina solvit (statuas paratas quoque). Ante
 * pictrix_destruere vocanda. */
vacuum
statua_pictrix_destruere (
    StatuaPictrix* sp);

/* Post pictrix_restituere: omnia quae in machina erant denuo, statuae
 * paratae quoque (ex memoria: ideo statua parata vivere debet) et
 * qualitas. Idem 'sp' manet, sphaerae datae valent. Ansae in lucem a
 * vocante datae (aquae_librae, flumina) irritae sunt: vocans eas
 * denuo creat.
 *
 * Reddit: FALSUM si machina adhuc deest aut negat */
b32
statua_pictrix_restituere (
    StatuaPictrix* sp);

/*
 * statua_pictrix_parare - statuam finitam in machinam ferre
 *
 * Iam parata: nihil fit, VERUM. Statua sine verticibus aut sine
 * indicibus paratur sine copiis (nihil pinget).
 *
 * Redde: FALSUM si argumenta NIHIL, tabulae plenae aut machina negat
 * (tunc nihil huius statuae manet)
 */
b32
statua_pictrix_parare (
      StatuaPictrix* sp,
    constans Statua* statua);

/* UNAM texturam statuae, quae in machina nondum est, ante statuam
 * tradere et tenere: qui multas texturas simul accipit quadrum tardat.
 * Quoque quadro semel vocetur; deinde statua_pictrix_parare solam
 * geometriam fert. Redde: VERUM si aliquid traditum est; FALSUM si nihil
 * restat (aut machina negat: tum parare ipsum iudicat).
 *
 * Pixela vivant donec praesumptae dimittuntur */
#define STATUA_PICTRIX_PRAESUMPTAE_MAXIMAE LXIV

b32
statua_pictrix_texturam_praesumere (
      StatuaPictrix* sp,
    constans Statua* statua);

/* praesumptas omnes relinquere: manent quas statuae paratae tenent */
vacuum
statua_pictrix_praesumptas_dimittere (
    StatuaPictrix* sp);

/* Loca verticum mutata (pannus.h) in machinam ferre: positiones et
 * coordinatae statuae iterum leguntur; numerus verticum et indices
 * iidem maneant. Semel per quadrum, ante pictionem. Statua non parata
 * paratur; geometria eius tum propria fit (cum nulla alia communis).
 * FALSUM: machina negat (statua ut fuit pingitur, aut non parata) */
b32
statua_pictrix_renovare (
      StatuaPictrix* sp,
    constans Statua* statua);

/* imaginem notare quae, dum pictrix vivit, nec mutatur nec solvitur:
 * statuae quae ea utuntur eam denuo non legunt (aliter quaeque
 * paratio imagines totas legit, ut pares agnoscat). Redde: FALSUM si
 * argumenta NIHIL aut notae plenae (STATUA_PICTRIX_FIDAE_MAXIMAE); tunc
 * omnia ut ante, tardius */
b32
statua_pictrix_imagini_fidere (
    StatuaPictrix* sp,
   constans Imago* imago);

/* statuam observare: trianguli eius oculo visi et machinae dati quoque
 * quadro seorsum numerantur (trianguli_observati), ut probatio sciat
 * rem vere PINGI, non solum positam esse. Redde: FALSUM si argumenta
 * NIHIL aut loci pleni (STATUA_PICTRIX_OBSERVATAE_MAXIMAE) */
#define STATUA_PICTRIX_OBSERVATAE_MAXIMAE LXIV

b32
statua_pictrix_observare (
      StatuaPictrix* sp,
    constans Statua* statua);

/* non iam observare (statua mox moritur) */
vacuum
statua_pictrix_neglegere (
      StatuaPictrix* sp,
    constans Statua* statua);

/* Statuam dimittere: res quas nulla alia statua parata tenet
 * solvuntur. Non parata: nihil fit. */
vacuum
statua_pictrix_dimittere (
      StatuaPictrix* sp,
    constans Statua* statua);

/* Omnes statuas paratas dimittere, statuis ipsis NON lectis: pro
 * vocante cuius statuae iam mortuae sunt (piscina earum vacata) */
vacuum
statua_pictrix_omnes_dimittere (
    StatuaPictrix* sp);

b32
statua_pictrix_parata (
    constans StatuaPictrix* sp,
           constans Statua* statua);

/* Sphaerae partium statuae PARATAE (statua_sphaerae_partium), semel
 * computatae cum primum petuntur; vivunt donec statua dimittitur.
 *
 * Redde: NIHIL si statua parata non est, partibus caret aut memoria
 * deficit */
constans StatuaSphaera*
statua_pictrix_sphaerae (
      StatuaPictrix* sp,
    constans Statua* statua);

/* Res in machina vivae post communionem: paria copiarum (vertices et
 * indices) et texturae */
i32
statua_pictrix_geometriae (
    constans StatuaPictrix* sp);

i32
statua_pictrix_texturae (
    constans StatuaPictrix* sp);

/* Tabulae plenae statuam novam recusant (statua_pictrix_parare FALSUM
 * reddit) et locata eius non pingitur: hic videtur quam prope limes
 * sit */
vacuum
statua_pictrix_onus (
    constans StatuaPictrix* sp,
         StatuaPictrixOnus* onus);

/*
 * statua_pictrix_pingere - locatas oculo dato in visum currentem
 * pictricis pingere (inter pictrix_quadrum_incipere et
 * pictrix_praesentare; visus per pictrix_visum_ponere)
 *
 * @latitudo, @altitudo: mensura visus in pixelis - ratio proiectionis
 *                       et iudicium partium extra visum
 * @numeri: NIHIL licet
 *
 * Redde: FALSUM (nihil pingitur) si argumenta NIHIL, oculus
 * invalidus, mensura ZEPHYRUM, aut locata sine statua aut sine
 * matricibus
 */
b32
statua_pictrix_pingere (
            StatuaPictrix* sp,
    constans StatuaLocata* locatae,
                      i32  numerus,
    constans StatuaOculus* oculus,
                      i32  latitudo,
                      i32  altitudo,
      StatuaPictrixNumeri* numeri);

/* globulus mollis translucidus (nebula lapsus, gutta): semper ad
 * oculum versus, albus sub luce scaenae */
nomen structura {
    f32 x;              /* mundus */
    f32 y;
    f32 z;
    f32 radius;
    f32 candor;         /* 0 .. 1: quantum tegat */
} StatuaVapor;

/* quot foci pictura solita habeat, et quot omnino capiantur (series
 * foci et foci_lux in communis.umbrator) */
#define STATUA_PICTRIX_FOCI                VIII
#define STATUA_PICTRIX_FOCI_MAXIMI         XXXII
#define STATUA_PICTRIX_CEDENTES            III

/* FOCUS: ignis aut lucerna in mundo */
nomen structura {
    f32 locus[III];
    f32 radius;     /* ultra eum nihil illuminat */
    f32 lux[III];   /* rgb linearis ad unitatem fere unam */
    f32 semidiametrum;  /* dimidia latitudo flammae: UMBRAS iacit, eo
                         * molliores quo latior. ZEPHYRUM (ordinarium):
                         * sine umbra. Primi soli usque ad
                         * StatuaPictrixQualitas.focorum_umbrae
                         * (focus_electio.h eligit) */
} StatuaPictrixFocus;

/* punctum lucens parvum (cicindela, favilla): lucem scaenae ADDIT,
 * semper ad oculum versum */
nomen structura {
    f32 x;              /* mundus */
    f32 y;
    f32 z;
    f32 radius;         /* corporis lucentis; nimbus sexies latior */
    f32 lux[III];       /* color linearis, vis inclusa */
    f32 ambitus;        /* res hinc propiores leniter illuminat, sine
                         * umbra; 0: nullas (vilius procul) */
} StatuaScintilla;

/* Lux viae lucis: omnes colores LINEARES (non colores schirmi), vis
 * in eis inclusa; supra I licet. Directio solis ex oculo venit
 * (StatuaOculus.lux), ut in via plana. */
nomen structura {
    f32 sol[III];       /* lux solis in faciem ei adversam */
    f32 caelum[III];    /* lux caeli in faciem sursum spectantem */
    f32 humus[III];     /* lux ab humo in faciem deorsum spectantem */
    f32 zenith[III];    /* color caeli picti in summo */
    f32 horizon[III];   /* et in horizonte */
    f32 expositio;      /* lux ante tonum multiplicatur */
    f32 emissio;        /* vis materiae emissivae */
    f32 umbrarum_distantia; /* radius circa punctum ante oculum
                             * intra quem sol umbras iacit; ZEPHYRUM:
                             * nullae umbrae */
    f32 nebula[III];    /* color nebulae */
    f32 nebulae_densitas;   /* per unitatem viae in altitudine
                             * nebulae; ZEPHYRUM: nulla nebula */
    f32 nebulae_casus;  /* quam cito densitas cum altitudine cadit;
                         * ZEPHYRUM: ubique eadem */
    f32 nebulae_altitudo;   /* y mundi ubi densitas plena est */
    f32 astrum[III];    /* directio AD discum caeli pictum (sol aut
                         * luna), in mundo; nulla: directio lucis */
    f32 discus[III];    /* color disci; adhibetur si astrum datum,
                         * aliter 'sol' */
    f32 stellae;        /* vis stellarum in caelo picto; ZEPHYRUM:
                         * nullae */
    f32 stellarum_axis[III];    /* axis caeli in mundo circa quem
                                 * stellae gyrant; nullus: stellae
                                 * mundo affixae */
    f32 stellarum_gyrus;        /* angulus gyri circa axem, radiani
                                 * (regula manus dextrae) */
    /* AQUA: planum in altitudine una super scaenam pictum (nulla
     * geometria; oculus supra aquam). Fundus sub aqua videtur, ergo
     * scaena planum aquae suum NON pingat */
    f32 aqua;           /* ZEPHYRUM: nulla aqua */
    f32 aquae_altitudo; /* y mundi superficiei */
    f32 aquae_vadum[III];   /* color aquae vadosae */
    f32 aquae_altum[III];   /* color aquae altae */
    f32 tempus;         /* secundae: undas movet */
    f32 nitor;          /* vis lucis SPECULARIS (nitor et metallum
                         * materiae): I plena; ZEPHYRUM: nulla, et
                         * pictura eadem est ac ante materias
                         * physicas */
    b32 sine_tabulis;   /* VERUM: tabulae materiarum (relevum,
                         * asperitas, metallum, occlusio) non
                         * leguntur; numeri materiae soli valent */
    f32 nix;            /* NIX scaenae, 0 (nulla) .. 1 (plena):
                         * materiae nivales (StatuaMateria.nivalis)
                         * in faciebus sursum spectantibus
                         * albescunt; quo maior, eo arduiores
                         * facies tegit */
    /* ACIES VISUS: res extra zonam acutam hebetantur (transitus
     * "acies" inter nebulam et tonum). Radius ZEPHYRUS: nulla
     * hebetudo, et pictura eadem est ac sine transitu */
    f32 acies_radius;       /* radius hebetudinis maximus, pars
                             * altitudinis picturae (0.012 modicus);
                             * ZEPHYRUM: nulla */
    f32 acies_distantia;    /* distantia ante oculum quae acuta est */
    f32 acies_zona;         /* ante et post eam tantum acutum manet */
    f32 acies_transitus;    /* spatium per quod hebetudo ad plenam
                             * crescit; non positivum: I */
    f32 acies_fascia;       /* 0: hebetudo ex profunditate .. 1: ex
                             * loco in pictura (fascia horizontalis
                             * acuta, "tilt-shift") */
    f32 acies_fasciae_centrum;      /* 0 summum picturae .. 1 imum */
    f32 acies_fasciae_latitudo;     /* dimidia latitudo acuta, pars
                                     * altitudinis */
    f32 acies_fasciae_transitus;    /* non positivus: 0.25 */
    f32 marginum_umbra;     /* 0 (nulla) .. 1: pictura ad margines
                             * obscuratur (in tono, ante curvam);
                             * medium picturae non mutatur */
    /* VENTUS: materiae herbosae (StatuaMateria.herbosa) apices
     * laminarum secundum ventum flectunt; vis per flatus variat qui
     * cum 'tempus' per mundum currunt. Ventus nullus (ordinarius):
     * nihil movetur, et pictura eadem est quidquid cetera dicunt */
    f32 ventus[II];         /* ventus in mundo (x, z); longitudo =
                             * vis: flexio apicis in unitatibus sub
                             * flatu pleno (0.15 aura lenis) */
    f32 venti_unda;         /* longitudo undae flatuum in unitatibus;
                             * non positiva: 14 */
    f32 venti_celeritas;    /* celeritas flatuum, unitates per
                             * secundam; non positiva: 5 */
    /* TEMPUS ANNI: materiae VIRIDES (StatuaMateria.viridis: solum)
     * et gramen colorem herbae temporis induunt - quod in colore
     * earum viride est ad 'herbae' it, claritate servata; harena,
     * saxum, nix manent. Vis ZEPHYRA (ordinaria): pictura eadem */
    f32 herbae[III];        /* color herbae (linearis; I I I =
                             * grisea eiusdem claritatis) */
    f32 herbae_vis;         /* 0 .. 1 */
    f32 via_lactea;         /* vis VIAE LACTEAE in caelo picto (fascia
                             * lucis tenuis et stellae parvae, cum
                             * stellis gyrans; per 'stellae'
                             * multiplicatur): I ordinaria;
                             * ZEPHYRUM: nulla, pictura eadem */
    /* FORAMEN: quadratum mundi (x minimum, z minimum, x maximum, z
     * maximum) intra quod materiae LONGINQUAE
     * (StatuaMateria.longinqua) non pinguntur: ibi res propinquae
     * stant. Vacuum (maximum non supra minimum): omnia pinguntur */
    f32 foramen[IV];
    /* ORA FORAMINIS in unitatibus mundi. ZEPHYRUM: margo durus, res
     * ceterae ubique pinguntur. Supra: per oram intra marginem res
     * longinquae tremore pixelorum evanescunt et res ceterae (non
     * emissivae) apparent; EXTRA foramen res ceterae non pinguntur
     * (transitus mollis inter terram propinquam et longinquam) */
    f32 foraminis_ora;
    /* UMOR scaenae, 0 (sicca) .. 1 (madida): res illuminatae
     * obscuriores fiunt (facies sursum spectantes maxime) et
     * leviores, ut caelum in eis niteat. Gramen quoque obscuratur.
     * Materiae emissivae non mutantur */
    f32 umor;
    /* NUBES in caelo picto: stratum planum supra oculum, mundo
     * affixum. 'nubes' 0 (nullae; pictura eadem ac sine eis) .. 1
     * (caelum tectum). Solem, stellas, viam lacteam tegunt; luce
     * solis et caeli illuminantur; ad horizontem evanescunt */
    f32 nubes;
    /* motus strati in unitatibus mundi (x z): ventus nubes fert */
    f32 nubium_locus[II];
    /* phasis formae: crescens formas lente mutat */
    f32 nubium_phasis;
    /* obscuritas basis nubium, 0 .. 1 (nubes pluviae) */
    f32 nubium_obscuritas;
    /* UMBRAE NUBIUM in terra, 0 .. 1 (0: nullae): ubi nubes inter
     * locum et solem stat lux solis directa tantum minuitur. Campus
     * idem ac caelum pictum; caelo fere toto tecto et sole humili
     * evanescunt (lux iam aequaliter minuta est) */
    f32 nubium_umbrae;
    /* FORAMEN HORIZONTIS: quadratum mundi (ut 'foramen') intra quod
     * materiae HORIZONTIS (StatuaMateria.horizontis) non pinguntur:
     * ibi terra longinqua stat. Vacuum: omnia pinguntur */
    f32 foramen_horizontis[IV];
    /* ora eius in unitatibus: per eam intus res horizontis tremore
     * pixelorum evanescunt. Non positiva: margo durus */
    f32 foraminis_horizontis_ora;
    /* CALIGO HORIZONTIS: res horizontis cum distantia ad colorem
     * 'horizon' caeli eunt; haec distantia (unitates) LXIII
     * centesimas tollit. Non positiva: nulla */
    f32 horizontis_caligo;
    /* TABULA LIBRARUM (ansa 0: nulla; tum aquae_altitudo ubique):
     * textura RGBA8 sine gradibus, latus x latus cellarum, linea
     * prima z minima; libra cellae = (r * 256 + g) / 64 - 64
     * (statua_pictrix_libram_scribere); b = 1: aqua quieta, sine
     * spuma. Intra tabulam pixelum libram PLANAM cellae sub puncto
     * scaenae sumit (cella proxima, non mixta; libra infima: nulla
     * aqua); extra tabulam aquae_altitudo valet */
    PictrixTextura aquae_librae;
    f32 aquae_tabula[IV];   /* x, z anguli mundi; latus cellae;
                             * cellae per latus */
    /* TAENIAE FLUMINUM (indicum 0: nullae): superficies aquae quae
     * declivis est et cadit, triangula in mundo. Vertex f32 VII: x y
     * z; trans cursum (-1 .. 1), via secundum cursum, dimidium,
     * ruina (0 .. 1: lapsus albus); vide orbis_taenia.h. Coloribus
     * aquae pinguntur, si aqua adest. Copiae vocantis sunt */
    PictrixCopia fluminum_vertices;
    PictrixCopia fluminum_indices;
             i32 fluminum_indicum;
    /* VAPORES (vaporum 0: nulli): globuli molles translucidi, post
     * aquam picti (etiam sine aqua); ultra STATUA_PICTRIX_VAPORES_MAXIMI
     * omittuntur. Series vocantis usque ad picturam vivat */
    constans StatuaVapor* vapores;
                     i32  vaporum;
    /* PUTEUS: foramen rotundum in solo (centrum x, centrum z,
     * radius; mundus). Materiae PERFORABILES
     * (StatuaMateria.perforabilis) intra circulum neque pinguntur
     * neque umbram iaciunt; item, dum puteus apertus est, omnis herba
     * (herbosa) et planta quam ventus flectit (ventosa); parietes putei statua ordinaria sunt.
     * Radius ZEPHYRUS (ordinarius): nullus, pictura eadem */
    f32 puteus[III];
    /* VELUM: xyz scopus personae in mundo, vis 0 .. 1. Materiae
     * CEDENTES (StatuaMateria.cedens) inter oculum et eum, in cono ad
     * personam lato, non pinguntur. Vis ZEPHYRUS (ordinarius): nullum,
     * pictura eadem */
    f32 velum[IV];
    /* FRONDES: xyz scopus personae in mundo, vis 0 .. 1. Quod arborum
     * et fruticum (StatuaMateria.ventosa, non herbosa) inter oculum et
     * eum aut iuxta ipsum oculum est tremore pixelorum evanescit;
     * umbram servat. Oculo celeri, qui per comas ferri potest. Vis
     * ZEPHYRUS (ordinarius): pictura eadem */
    f32 frondes[IV];
    /* DOMUS CEDENTES: quod CEDENTIUM in quadrangulo (x z angulorum,
     * circuitu positivo) supra planum (y = p[0] x + p[1] z + p[2])
     * stat evanescit, vi 0 .. 1; umbram servat. Scopus veli semper
     * ponendus est. Vis ZEPHYRUS (ordinarius): pictura eadem */
    structura {
        f32 anguli[VIII];
        f32 planum[III];
        f32 vis;
    } cedentes[STATUA_PICTRIX_CEDENTES];
    /* RES PARVAE (StatuaMateria.parva) intra II unitates fere ab oculo
     * evanescunt. FALSUM (ordinarius): pictura eadem */
    b32 parvis_cedendum;
    /* FOCI: ignes et lucernae prope locum. Cum quadrato
     * distantiae cadunt et ad radium suum evanescunt. In via lucis
     * sola. Numerus ZEPHYRUS (ordinarius): nulli, pictura eadem;
     * supra STATUA_PICTRIX_FOCI_MAXIMI ceteri praetereuntur */
    StatuaPictrixFocus foci[STATUA_PICTRIX_FOCI_MAXIMI];
                   i32 foci_numerus;
    /* FOCI DENSI: focus quisque cum semidiametro umbram iacit, non
     * primi IV soli: nemo umbram suam perdit quia ordo mutatur. Atlas
     * maior est (circa CVIII MB): locis clausis, ubi lucernae multae
     * sunt. Si qualitas umbras focorum negat, nullus umbram iacit */
    b32 foci_densi;
    /* quod foco propius est (secundum axem faciei) umbram non iacit:
     * lucerna caveam suam non videt. ZEPHYRUM (ordinarius): 0.04 */
    f32 foci_prope;
    /* LUX RESULTANS (vis ZEPHYRA, ordinaria: nulla, pictura eadem):
     * quod parietes et res reddunt, in reticulo explorantium intra
     * locum clausum. Luci caeli additur; qui eam dat caelum et humum
     * minuat. Textura vocantis est; forma in resultus.umbrator.
     * umbrator_simplex eam non legit */
    PictrixTextura resultus;
               f32 resultus_origo[III];     /* explorans primus */
               f32 resultus_spatium;        /* inter explorantes */
               i32 resultus_numeri[III];    /* x y z, quisque II + */
               f32 resultus_vis;
    /* SCINTILLAE (scintillarum 0: nullae): puncta lucentia, post
     * nebulam addita, pictio una; ultra
     * STATUA_PICTRIX_SCINTILLAE_MAXIMAE omittuntur. Series vocantis
     * usque ad picturam vivat */
    constans StatuaScintilla* scintillae;
                         i32  scintillarum;
} StatuaPictrixLux;

#define STATUA_PICTRIX_VAPORES_MAXIMI      2048
#define STATUA_PICTRIX_SCINTILLAE_MAXIMAE  1024

/* octeti verticis taeniae */
#define STATUA_PICTRIX_FLUMINUM_GRESSUS    XXVIII

/* dies serenus */
StatuaPictrixLux
statua_pictrix_lux_ordinaria (vacuum);

/* quae foci densi (StatuaPictrixLux.foci_densi) cum primum lucent
 * poscunt - apparatus et atlas - nunc creare, ne ludus tum haereat
 * (partes secundae). Extra quadrum; iterum vocare nihil constat. Redde:
 * FALSUM si machina aliquid negat */
b32
statua_pictrix_focos_praeparare (
    StatuaPictrix* sp);

/*
 * statua_pictrix_scaenam_pingere - locatas per VIAM LUCIS in
 * rectangulum fenestrae pingere (inter pictrix_quadrum_incipere et
 * pictrix_praesentare). Caelum ipsa pingit: fundus rectanguli totus
 * tegitur.
 *
 * @x, @y, @latitudo, @altitudo: rectangulum in fenestra, pixela
 * @lux: NIHIL = statua_pictrix_lux_ordinaria
 * @numeri: NIHIL licet
 *
 * Redde: FALSUM (nihil pingitur) iisdem causis ac
 * statua_pictrix_pingere, aut si metae creari non possunt
 */
b32
statua_pictrix_scaenam_pingere (
                StatuaPictrix* sp,
        constans StatuaLocata* locatae,
                          i32  numerus,
        constans StatuaOculus* oculus,
                          i32  x,
                          i32  y,
                          i32  latitudo,
                          i32  altitudo,
    constans StatuaPictrixLux* lux,
          StatuaPictrixNumeri* numeri);

/* Ordo transituum viae lucis: pro pictrix_ordo_transitum_ponere,
 * pictrix_ordo_monstrare, pictrix_ordo_transitus_ms. Vocans
 * transitus et metas NON addat. NIHIL si sp NIHIL. */
PictrixOrdo*
statua_pictrix_ordo (
    StatuaPictrix* sp);

/* libram (unitates mundi) in pixelum tabulae librarum vertere.
 * Libra -64 aut inferior: NULLA aqua in cella. quieta: aqua stagni,
 * sine spuma litoris */
i32
statua_pictrix_libram_scribere (
    f32 libra,
    b32 quieta);

#endif /* STATUA_PICTRIX_H */
