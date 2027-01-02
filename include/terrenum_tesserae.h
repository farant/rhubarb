/* terrenum_tesserae.h - solum generatum SINE FINE: tesserae circa
 * punctum struuntur et procul dimittuntur (project-specs/
 * terrenum-spec.md VI; pictura-gpu-spec.md regula IX, gradus VIII)
 *
 * TESSERA quadratum soli est, TERRENUM_TESSERAE_LATUS unitatum,
 * indicibus integris (tx, t_z) nominatum: angulus eius in mundo
 * (tx * latus, t_z * latus). Tessera ex SEMINE et LOCO solis pendet,
 * numquam ex vicinis: quovis ordine structa eadem est.
 *
 * Quaeque tessera viva tenet:
 *   - statuam suam (terrenum_statua.h: solum, aqua, res quarum pes
 *     in ea stat), cum matricibus et sphaeris partium;
 *   - partem suam tabulae gressus (genus et altitudo per cellam):
 *     altitudo FACIEI PICTAE in medio cellae (generator in angulis
 *     facierum solis rogatur), aqua ubi facies sub aqua est, solidum
 *     ubi truncus aut saxum stat; SCANDIBILIS ubi facies picta
 *     praerupta est (clivus saltem TERRENUM_RUPIS_CLIVUS): rupes.
 *
 * CURARE (quoque quadro): tesserae ultra radium picturae plus I
 * dimittuntur; deinde usque ad N tesserae absentes intra radium
 * picturae struuntur, proximae primum. Vocans N eligit: sumptus
 * quadri in manu eius est.
 *
 * FENESTRA GRESSUS: tabula una (MundusSolum) tesseras intra radium
 * gressus circa tesseram mediam tegit. Cum punctum in tesseram aliam
 * transit ET omnes tesserae fenestrae novae vivunt, tabula IN LOCO
 * rescribitur (index idem manet: Mundus eam tenere potest). Donec
 * vivunt fenestra vetus manet.
 *
 * Machinam graphicam nescit. Vocans qui statuas in machinam tulit
 * dimissionem audit (terrenum_tesserae_dimissionem_ponere): vocatur
 * ANTE quam memoria tesserae solvitur.
 *
 * NONDUM: versiones tesserarum et editio (res posita aut remota);
 * iudicium tesserarum extra visum; f32 procul ab origine tremit.
 */
/* <aedilis corpus="lib/terrenum_tesserae.c"/> */
#ifndef TERRENUM_TESSERAE_H
#define TERRENUM_TESSERAE_H

#include "latina.h"
#include "piscina.h"
#include "statua.h"
#include "statua_pictura.h"
#include "mundus_solum.h"
#include "terrenum_petra.h"
#include "terrenum_tofus.h"
#include "terrenum.h"
#include "gramen.h"
#include "opifices.h"
#include "terrenum_statua.h"

#define TERRENUM_TESSERAE_LATUS            32.0f
/* cellae tabulae gressus in latere tesserae */
#define TERRENUM_TESSERAE_CELLAE           CXXVIII
#define TERRENUM_TESSERAE_RADIUS_MAXIMUS   V
/* (2 * (radius maximus + 1) + 1) quadratum */
#define TERRENUM_TESSERAE_MAXIMAE          CLXIX

nomen structura TerrenumTesserae TerrenumTesserae;

nomen vacuum (*TerrenumTesseraeDimissio)(
             vacuum* ctx,
    constans Statua* statua);

nomen structura {
    i32 vivae;       /* nunc */
    i32 structae;    /* ab initio */
    i32 dimissae;    /* ab initio */
    i32 fenestrae;   /* quotiens fenestra gressus scripta est */
    i32 vestitae;    /* tesserae vivae quae molem rupis habent */
    i32 pendentes;   /* moles in ordine operum, nondum receptae */
    i32 saxa_omissa; /* ab initio: saxa quae tessera plena non cepit
                      * (in tabula gressus sunt, NON pinguntur) */
    i32 herbosae;    /* tesserae vivae quae gramen habent */
    i32 graminis_triangula;  /* in tesseris herbosis, nunc */
    i32 soli_pendentes;      /* tesserae in ordine operum, nondum
                              * vivae */
    i32 graminis_pendentes;  /* gramina in ordine operum */
    i32 relicta;             /* opera tesserarum dimissarum quae adhuc
                              * currunt: formas regionis legunt */
    i32 arbores_omissae;     /* ab initio: ut saxa_omissa */
    i32 arborum;     /* tesserarum vivarum, nunc: quot pingendae */
    i32 saxorum;     /* idem */
    i32 lacunae;     /* idem: fontium in molibus receptis */
    i32 graminis_renovata;   /* ab initio: gramina denuo petita quia
                              * lacuna post ea advenit; gramen vetus
                              * manet dum novum paratum est */
} TerrenumTesseraeNumeri;

/*
 * terrenum_tesserae_creare
 *
 * @regio:           transcribitur
 * @radius_picturae: tesserae in quamque partem a media (I ..
 *                   TERRENUM_TESSERAE_RADIUS_MAXIMUS); latus quadrati
 *                   picti 2 * radius + 1 tesserae
 * @radius_gressus:  fenestra gressus (0 .. radius_picturae)
 * @piscina:         copia ipsa et fenestra; tesserae piscinas suas
 *                   habent
 *
 * Redde: NIHIL si argumenta prava aut memoria deficit
 */
TerrenumTesserae*
terrenum_tesserae_creare (
    constans TerrenumRegio* regio,
                       i32  radius_picturae,
                       i32  radius_gressus,
                   Piscina* piscina);

/* omnes tesserae dimittuntur (dimissio vocatur) */
vacuum
terrenum_tesserae_destruere (
    TerrenumTesserae* t);

/*
 * terrenum_tesserae_rupem_ponere - materia rupis tesserarum POSTHAC
 * structarum (terrenum_statua.h; structura copiatur, imagines non:
 * vivant quamdiu copia). NIHIL: color petrae unus, ut initio.
 */
vacuum
terrenum_tesserae_rupem_ponere (
                 TerrenumTesserae* t,
    constans TerrenumRupesMateria* rupes);

/*
 * terrenum_tesserae_petras_ponere - SCHISTUM in rupibus vestitis
 * tesserarum POSTHAC structarum admittere (terrenum_petra.h)
 *
 * @petrae: copiatur; NIHIL: granitum ubique, ut initio
 * @lamina, @fractura: superficies schisti (schistus_superficies.h);
 *         structurae copiantur, imagines non. NIHIL: colores plani
 *
 * SAXA quae in schisto iacent (terrenum_tesserae_saxa_ponere) tabulae
 * planae fiunt, singulae aut in acervulis: petra soluta eadem est ac
 * rupes vicina.
 *
 * Solum praeruptum nudum tesserae cuius medium in schisto iacet
 * fracturam induit, ne inter tabulas granitum appareat.
 */
vacuum
terrenum_tesserae_petras_ponere (
                 TerrenumTesserae* t,
          constans TerrenumPetrae* petrae,
    constans TerrenumRupesMateria* lamina,
    constans TerrenumRupesMateria* fractura);

/*
 * terrenum_tesserae_tofum_ponere - TOFUM in rupibus vestitis
 * tesserarum POSTHAC structarum admittere (terrenum_tofus.h)
 *
 * @tofus: copiatur; NIHIL: nusquam, ut initio
 * @dura, @mollis: superficies tofi (tofus_superficies.h), coloribus
 *         strati hic tinctae; tabulas tres habeant, aliter colores
 *         plani
 * @nuda: quod solum praeruptum nudum in tofo induit (iam tincta);
 *         NIHIL: ut alibi
 */
vacuum
terrenum_tesserae_tofum_ponere (
                 TerrenumTesserae* t,
           constans TerrenumTofus* tofus,
    constans TerrenumRupesMateria* dura,
    constans TerrenumRupesMateria* mollis,
    constans TerrenumRupesMateria* nuda);

/*
 * terrenum_tesserae_vestitum_ponere - rupes VESTITAE (terrenum_moles.h)
 *
 * Cum VERUM, terrenum_tesserae_curare quoque vocatu UNI tesserae
 * vivae molem rupis struit: statuam alteram, materia rupis
 * (terrenum_tesserae_rupem_ponere) si data est. Tesserae FENESTRAE
 * GRESSUS primum et quovis vocatu; ceterae (proxima primum) solum
 * vocatu quo nulla tessera soli structa est. Structio lenta est
 * (centena millisecunda): una per quadrum. Tessera sine rupe molem
 * non habet. Dimissio pro statua molis quoque vocatur.
 *
 * TABULA GRESSUS molem novit: cella super quam moles solum superat
 * altitudinem summam molis accipit et scandibilis fit (summa
 * cellularum ambulantur, latera scanduntur). Una altitudo per
 * cellam: sub tecto ambulari non potest. FENESTRA GRESSUS ergo non
 * scribitur donec moles cuiusque tesserae suae temptata est:
 * terrenum_tesserae_solum NIHIL reddit per vocatus primos (vocans
 * curare iteret).
 */
vacuum
terrenum_tesserae_vestitum_ponere (
    TerrenumTesserae* t,
                 b32  vestita);

/*
 * terrenum_tesserae_aperturas_mutare - viae ostiorum quas rupes
 * vestitae vacuas servant (TerrenumApertura). Copiantur; prioribus
 * succedunt. Vocetur, ut terrenum_tesserae_opera_mutare, antequam
 * tesserae quas tangunt struantur; tessera quam apertura NOVA sero
 * tangit dimittitur et denuo struitur. Apertura sublata tesseras
 * non mutat (longe a persona fit).
 *
 * Redde: numerus acceptarum
 */
#define TERRENUM_TESSERAE_APERTURAE_MAXIMAE LXIV

i32
terrenum_tesserae_aperturas_mutare (
             TerrenumTesserae* t,
    constans TerrenumApertura* aperturae,
                          i32  numerus);

/*
 * terrenum_tesserae_opifices_ponere - SOLUM, GRAMEN et moles rupium
 * PER ORDINEM OPERUM (opifices.h) struere, non in vocatu ipso
 *
 * SOLUM (tessera ipsa: statua soli, tabula gressus, saxa et arbores
 * posita): terrenum_tesserae_curare opera MITTIT (tot simul quot
 * operarii, proxima mediae primum) et finita METIT (summum
 * @struendae per vocatum); tessera VIVIT (pingitur, in fenestra
 * gressus est) solum postquam messa est. Tesserae FENESTRAE GRESSUS
 * quae nec vivunt nec struuntur in vocatu ipso struuntur (summum
 * @struendae): initium et saltus longus statim solum habent.
 * terrenum_tesserae_curare reddit quot hoc vocatu vivere coeperunt.
 * Opus cuius tessera interim extra radium picturae abiit destruitur.
 * GRAMEN: opera mittuntur (tot simul quot operarii), unum finitum
 * per vocatum metitur. Exitus IDEM ac sine ordine (octeti statuarum
 * et tabulae gressus idem; opifices.h R8).
 *
 * OPERA PENDENTIA EXSPECTANTUR (vocatus dormit donec finita sint) in:
 * destruere, rupem_ponere, saxa_ponere, arbores_ponere,
 * arborum_gradus_ponere, gramen_ponere, opifices_ponere - opus enim
 * statuas formarum saxorum, imagines rupis et solum tesserae legit.
 * Vocans ergo ea non solvat nisi post unum horum vocatuum.
 *
 * MOLES:
 * Cum ordine: terrenum_tesserae_curare opera molium MITTIT (tot simul
 * quot operarii, saltem unum; proxima primum, tesserae fenestrae
 * gressus ante ceteras) et finita METIT (summum duo per vocatum:
 * quaeque statuam novam fert). Reticulum in filo operarii struitur;
 * statua, tabula gressus et cetera in filo vocantis, in messe.
 * Exitus idem ac sine ordine (octeti reticuli idem). Ordo sine filis
 * (0 operarii): idem ac sine ordine, una moles per vocatum.
 *
 * Tessera dimissa opus suum abicit. Opera pendentia cum ordo mutatur
 * abiciuntur et iterum temptabuntur.
 *
 * @opifices: vivat quamdiu copia aut donec NIHIL ponitur; eiusdem
 *            fili sit quod copiam curat (opifices.h R5). NIHIL: moles
 *            in vocatu ipso, ut initio.
 */
vacuum
terrenum_tesserae_opifices_ponere (
    TerrenumTesserae* t,
            Opifices* opifices);

/*
 * terrenum_tesserae_molium_limitem_ponere - quot moles rupium SIMUL
 * in ordine operum sint: quaeque memoriam operis sui tenet dum
 * struitur. Mundus idem est, solum tardius vestitur.
 *
 * @limes: ZEPHYRUM: quot operarii (ordinarie)
 */
vacuum
terrenum_tesserae_molium_limitem_ponere (
    TerrenumTesserae* t,
                 i32  limes);

/*
 * terrenum_tesserae_saxa_ponere - FORMAE SAXORUM: statuae (saxa
 * graniti generata) quae pro saxis terreni ponuntur
 *
 * Quodque saxum terreni (terrenum_res_cellae) formam unam, gyrum et
 * magnitudinem ex cella sua et semine regionis accipit: eadem semper
 * eodem loco. Forma ad radium saxi scalatur (radius formae in plano
 * x z a medio suo), paulum in humum mersa. Statua soli tesserarum
 * POSTHAC structarum saxa sua non fert; tesserae iam vivae non
 * mutantur - ante curare primum vocetur.
 *
 * TABULA GRESSUS: superficies saxi positi in cellas scribitur ut
 * moles rupis (summum ambulatur, latera scanduntur), non discus
 * solidus.
 *
 * @saxa: statuae finitae; vivant quamdiu copia. Statua NIHIL, sine
 *        triangulis aut sine latitudine omittitur. Non plus
 *        TERRENUM_TESSERAE_SAXA_MAXIMA accipiuntur.
 * @numerus: 0 (aut saxa NIHIL): saxa terreni ut initio (in statua
 *        soli, discus solidus)
 *
 * Redde: numerus formarum acceptarum
 */
#define TERRENUM_TESSERAE_SAXA_MAXIMA XVI
i32
terrenum_tesserae_saxa_ponere (
             TerrenumTesserae* t,
    constans Statua* constans* saxa,
                          i32  numerus);

/*
 * terrenum_tesserae_opera_ponere - OPERA POSITA hospitis: statuae in
 * locis fixis mundi (muri castelli), non per tesseram
 *
 * 'pictura' pingitur (terrenum_tesserae_opera_locatas) dum copia
 * vivit, ubicumque media est. 'gressus' in TABULAM GRESSUS scribitur
 * ut saxum positum: cella altitudinem summam triangulorum super
 * centrum suum accipit, si solum superat, et scandibilis fit. Alterum
 * NIHIL esse licet (opus solum pictum, aut solum ambulatum).
 *
 * Ante tesseras structas vocetur: tessera iam structa tabulam suam
 * non rescribit. Statuae vivant quamdiu copia NEC MUTENTUR.
 *
 * DUAE PARTES: haec FIXA est (oppidum, coni, castellum unum);
 * terrenum_tesserae_opera_mutare partem MOBILEM ponit (antra, castra,
 * lapides scripti, castella situum). Quaeque suam solam substituit;
 * fixa prior stat, ordo ergo semper idem est, utra prius posita sit.
 * Ambae simul TERRENUM_TESSERAE_OPERA_MAXIMA locos habent: fixa locos
 * suos primum capit.
 *
 * @numerus: 0 (aut opera NIHIL): opera fixa tolluntur
 * Redde: numerus acceptorum huius partis
 */
#define TERRENUM_TESSERAE_OPERA_MAXIMA LXIV

nomen structura {
       constans Statua* pictura;
       constans Statua* gressus;
    StereometriaMatrix  locatio;    /* statua -> mundus */
} TerrenumTesseraeOpus;

i32
terrenum_tesserae_opera_ponere (
                 TerrenumTesserae* t,
    constans TerrenumTesseraeOpus* opera,
                              i32  numerus);

/* opera posita ut locatae, ut terrenum_tesserae_saxa_locatas; Redde:
 * numerus scriptarum */
i32
terrenum_tesserae_opera_locatas (
    constans TerrenumTesserae* t,
                 StatuaLocata* locatae,
                          i32  capacitas);

/* eadem, sed solum opera quae GRESSUM habent (muri, tecta): plantae
 * et ornatus picti solum omittuntur */
i32
terrenum_tesserae_opera_solida_locatas (
    constans TerrenumTesserae* t,
                 StatuaLocata* locatae,
                          i32  capacitas);

/*
 * terrenum_tesserae_opera_mutare - opera posita DUM AMBULATUR mutare
 * (castella terrae infinitae). Non exspectat nec memoriam sumit:
 * positura et sphaerae cuiusque picturae a vocante dantur
 * (StatuaLocata; statua NIHIL = sine pictura), @gressus[k]
 * superficies ambulanda eiusdem (aut NIHIL; index totus NIHIL licet).
 *
 * Tesserae IAM structae tabulam gressus non rescribunt: vocans curet
 * ut opus ante tesseras quas tangit adsit. Opera soli pendentia
 * copiam PRIOREM tenent: statuae sublatae vivant dum
 * terrenum_tesserae_numeri pendentia dicit.
 *
 * Redde: numerus acceptorum (summum TERRENUM_TESSERAE_OPERA_MAXIMA)
 */
i32
terrenum_tesserae_opera_mutare (
             TerrenumTesserae* t,
        constans StatuaLocata* picturae,
    constans Statua* constans* gressus,
                          i32  numerus);

/*
 * terrenum_tesserae_formas_ponere - FORMAS POSITAS regionis mutare
 * (castella-spec C16: situs prope tesseras, dum ambulatur). Formae
 * ex @regio transcribuntur; tesserae IAM structae non mutantur
 * (vocans curet ut forma quae tesseram tangit ante eam structam
 * adsit et eadem maneat). Opera pendentia copiam priorem tenent:
 * data ad quae formae monstrant vivant dum
 * terrenum_tesserae_numeri pendentia dicit.
 */
vacuum
terrenum_tesserae_formas_ponere (
          TerrenumTesserae* t,
    constans TerrenumRegio* regio);

/* dimissio NIHIL: nemo audit */
vacuum
terrenum_tesserae_dimissionem_ponere (
            TerrenumTesserae* t,
    TerrenumTesseraeDimissio  dimissio,
                      vacuum* ctx);

/*
 * terrenum_tesserae_curare - copiam ad punctum (x, z) aptare
 *
 * @struendae: tesserae summum hoc vocatu struendae
 *
 * Redde: numerus structarum hoc vocatu
 */
i32
terrenum_tesserae_curare (
    TerrenumTesserae* t,
                 f32  x,
                 f32  z,
                 i32  struendae);

/*
 * terrenum_tesserae_curare_circa - ut terrenum_tesserae_curare, sed
 * media PICTURAE (x, z) et media GRESSUS (gressus_x, gressus_z)
 * seiunctae: tesserae circa (x, z) struuntur et dimittuntur, fenestra
 * gressus circa (gressus_x, gressus_z) scribitur (tormentum dirigens:
 * pictura circa medium iactus, gressus circa personam). Fenestra non
 * scribitur dum tessera eius deest (prior manet).
 */
i32
terrenum_tesserae_curare_circa (
    TerrenumTesserae* t,
                 f32  x,
                 f32  z,
                 f32  gressus_x,
                 f32  gressus_z,
                 i32  struendae);

/* VERUM si tessera (tx, t_z) vivit */
b32
terrenum_tesserae_vivit (
    constans TerrenumTesserae* t,
                          s32  tx,
                          s32  t_z);

/*
 * terrenum_tesserae_quadratum_vivum - quadratum MAXIMUM tesserarum
 * circa tesseram puncti (x, z) cuius OMNES tesserae vivunt (latus 2
 * r + 1 tesserae, r summum radius picturae), in unitatibus mundi:
 * (x0, z0) angulus minimus, (x1, z1) maximus. Hospes inde FORAMEN
 * rerum longinquarum ponit (terrenum_longinqua.h).
 *
 * Redde: FALSUM si tessera media non vivit (exitus non scribuntur)
 */
b32
terrenum_tesserae_quadratum_vivum (
    constans TerrenumTesserae* t,
                          f32  x,
                          f32  z,
                          f32* x0,
                          f32* z0,
                          f32* x1,
                          f32* z1);

/* index tesserae quae punctum tenet (pavimentum, etiam negativum) */
s32
terrenum_tesserae_index (
    f32 v);

/*
 * terrenum_tesserae_descensus - licetne in (x, z) ex alto descendere
 * (tormentum), et qua altitudine? Ex GENERATORE respondet, ergo
 * ubivis, etiam ubi nulla tessera structa est.
 *
 * *y: superficies aquae ubi aqua alta est (natatur), aliter solum.
 * Redde: FALSUM si t aut y NIHIL, aut truncus arboris aut saxum
 * propius quam TERRENUM_TESSERAE_DESCENSUS_SPATIUM a margine suo est
 */
#define TERRENUM_TESSERAE_DESCENSUS_SPATIUM 0.5f
b32
terrenum_tesserae_descensus (
    constans TerrenumTesserae* t,
                          f32  x,
                          f32  z,
                          f32* y);

/* tabula gressus; NIHIL donec fenestra prima scripta est. Index
 * idem manet dum copia vivit. */
MundusSolum*
terrenum_tesserae_solum (
    TerrenumTesserae* t);

/*
 * terrenum_tesserae_locatas - tesserae vivae ut locatae (statua,
 * matrices, sphaerae, locatio identitas), pro pictore
 *
 * Redde: numerus scriptarum (non plus capacitate)
 */
i32
terrenum_tesserae_locatas (
    constans TerrenumTesserae* t,
                 StatuaLocata* locatae,
                          i32  capacitas);

/* moles rupium tesserarum vivarum ut locatae, ut
 * terrenum_tesserae_locatas; Redde: numerus scriptarum */
i32
terrenum_tesserae_moles_locatas (
    constans TerrenumTesserae* t,
                 StatuaLocata* locatae,
                          i32  capacitas);

/*
 * terrenum_tesserae_gramen_ponere - GRAMEN (gramen.h) circa mediam
 *
 * @mores:  transcribuntur; NIHIL gramen tollit
 * @radius: tesserae in quamque partem a media quae gramen ferunt
 *          (0 tollit; ultra radium picturae ad eum cogitur)
 *
 * Gramen tesserae statua TERTIA est, in piscina sua: una per vocatum
 * curare struitur (proxima mediae prima), et dimittitur cum tessera
 * plus radio + I a media abest (dimissio de ea quoque vocatur). Solum
 * et tabula gressus non mutantur. Vocatus omne gramen structum
 * dimittit (mores novi).
 *
 * Redde: FALSUM si copia NIHIL aut mores pravi (nihil mutatur)
 */
b32
terrenum_tesserae_gramen_ponere (
         TerrenumTesserae* t,
     constans GramenMores* mores,
                      i32  radius);

/* RADIUS PICTURAE vivo mutatur (I .. TERRENUM_TESSERAE_RADIUS_MAXIMUS,
 * nec infra radium gressus): tesserae nimis remotae proximo curare
 * abeunt, novae per vocatus struuntur. Gressus idem manet. Gramen ad
 * radium novum coercetur; radio aucto terrenum_tesserae_gramen_ponere
 * denuo vocandum. FALSUM: extra fines, nihil mutatur */
b32
terrenum_tesserae_radium_ponere (
    TerrenumTesserae* t,
                 i32  radius_picturae);

/* gramina tesserarum vivarum ut locatae, ut
 * terrenum_tesserae_locatas; Redde: numerus scriptarum */
i32
terrenum_tesserae_gramen_locatas (
    constans TerrenumTesserae* t,
                 StatuaLocata* locatae,
                          i32  capacitas);

/* forma arboris: statua (pes in origine, unitates mundi) et radius
 * trunci ad pedem (corpus in tabula gressus) */
nomen structura {
    constans Statua* statua;
                f32  truncus;    /* 0: corpus transit (gramen,
                                  * frutex); negativus recusatur */
                b32 ventosa;    /* vento figurata: latus tutum (+x)
                                  * ubique fere eodem spectat.
                                  * FALSUM: gyrus quilibet */
} TerrenumArborisForma;

#define TERRENUM_TESSERAE_ARBORES_MAXIMAE  XVI

/*
 * terrenum_tesserae_arbores_ponere - FORMAE ARBORUM generis dati
 *
 * Cum formis: statua soli arbores huius generis NON fert
 * (TerrenumRegio.arbores_omissae); quaeque arbor cellae rerum forma
 * una fit, ex AETATE sua electa (TerrenumRes.aetas: formae ordine
 * aetatis dantur, iuvenes primum), gyro et magnitudine ex cella et
 * semine regionis - eadem semper eodem loco. Truncus in tabula
 * gressus solidus, radio formae.
 *
 * Ante tesseras structas vocetur. 0 aut NIHIL: genus ad statuam soli
 * redit.
 *
 * @genus:   numerus speciei in regione; ignotus recusatur
 * @formae:  statuae vivant quamdiu copia NEC MUTENTUR: copia
 *           quod de statua computat (matrices, sphaeras) per
 *           indicem statuae servat, ut eadem forma iterum data
 *           (tempus anni rediens) nihil allocet
 * Redde: numerus formarum acceptarum (summum
 *        TERRENUM_TESSERAE_ARBORES_MAXIMAE)
 */
i32
terrenum_tesserae_arbores_ponere (
                 TerrenumTesserae* t,
                              i32  genus,
    constans TerrenumArborisForma* formae,
                              i32  numerus);

/*
 * terrenum_tesserae_arborum_gradus_ponere - formae generis in GRADUS
 * APERTURAE dividuntur
 *
 * Formae iam positae (terrenum_tesserae_arbores_ponere) in @gradus
 * partes aequales leguntur: pars prima arboribus silvae densae
 * (TerrenumRes.apertura 0), ultima arboribus in aperto (1); in quaque
 * parte ordo aetatis ut antea. Arbor silvae alta et angusta, arbor
 * campi lata et humilis: genitor utramque dat, terra eligit.
 *
 * Post arbores_ponere vocetur (quae gradus ad I reducit), ante
 * tesseras structas.
 *
 * Redde: FALSUM si genus pravum, nullae formae, gradus 0 aut numerus
 *        formarum per gradus non dividitur (nihil mutatum)
 */
b32
terrenum_tesserae_arborum_gradus_ponere (
    TerrenumTesserae* t,
                 i32  genus,
                 i32  gradus);

/* arbores positae tesserarum vivarum ut locatae, ut
 * terrenum_tesserae_saxa_locatas; Redde: numerus scriptarum */
i32
terrenum_tesserae_arbores_locatas (
    constans TerrenumTesserae* t,
                 StatuaLocata* locatae,
                          i32  capacitas);

/* saxa posita tesserarum vivarum ut locatae (statua formae, locatio
 * saxi); eadem statua pluries. Redde: numerus scriptarum */
i32
terrenum_tesserae_saxa_locatas (
    constans TerrenumTesserae* t,
                 StatuaLocata* locatae,
                          i32  capacitas);

/* statua VACUA (nodus unus sine reti), finita: locus pro hospite qui
 * statuam loci postulat dum tesserae solum ferunt */
Statua*
terrenum_tesserae_locus_vacuus (
    TerrenumTesserae* t);

vacuum
terrenum_tesserae_numeri (
    constans TerrenumTesserae* t,
       TerrenumTesseraeNumeri* numeri);

#endif /* TERRENUM_TESSERAE_H */
