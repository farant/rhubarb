/* pictrix.h - machina graphica in fenestra: gradus I consilii
 * project-specs/pictura-gpu-spec.md
 *
 * Pictrix machinam graphicam systematis fenestrae iungit: quadrum
 * incipit (colore purgat), tabulam pixelorum II dimensionum super
 * picturam ponit, praesentat. Quadrum relegi potest (probationes).
 *
 * Corpora, variantes aedilis:
 *   - Windows (lib/pictrix_windows.c): Direct3D XI.
 *   - macOS et iOS (lib/pictrix_macos.m): Metal. In iOS tabula II
 *     dimensionum formam suam servat (margines, non distorta).
 *   - ceteri (lib/pictrix_posix.c): creare NIHIL reddit - vocans
 *     pictore vetere (fenestra_praesentare_pixela) pergit.
 *
 * COLORES hic octeti schirmi sunt, non lux linearis: tabula ut est
 * transit, octetus pro octeto. Pictura lucis (gradus IV) in metam
 * propriam pinget et huc versa veniet.
 *
 * Ex uno filo tantum, eodem quo fenestra creata est.
 */
#ifndef PICTRIX_H
#define PICTRIX_H

#include "latina.h"
#include "piscina.h"
#include "fenestra.h"
#include "tabula_pixelorum.h"
#include "commentarius.h"

nomen structura Pictrix Pictrix;

nomen structura {
    b32 mollis;      /* machina programmata (sine charta graphica):
                      * probationes ubique eadem pixela legunt */
    b32 vigil;       /* stratum vigilis systematis petitur; si deest,
                      * pictrix sine eo creatur (pictrix_vigilat) */
    b32 sine_mora;   /* praesentare schirmum non expectat */
    /* META FIXA (ambo supra 0, summum PICTRIX_META_FIXA_MAXIMA):
     * quadrum hanc magnitudinem in pixelis veris habet, quantacumque
     * fenestra est, et pictrix_praesentare NIHIL in fenestram
     * mittit: quadrum relegendum est (pictrix_quadrum_legere). Cum
     * fenestra occulta (FENESTRA_OCCULTA) imagines dat sine fenestra
     * visa et magnitudine quam schirmus non capit. Ambo 0: meta
     * aream fenestrae sequitur. Alterum solum 0 aut nimium: creare
     * NIHIL reddit */
    i32 latitudo;
    i32 altitudo;
    /* UMBRATORES CONDITI: directorium ubi codex umbratorum versus
     * inter cursus manet (umbratores_conditi.h); NIHIL: semper
     * vertuntur. Pictura eadem est. Direct3D solum utitur: Metal
     * bibliothecam e fonte versam servari non sinit */
    constans character* umbratorum_sedes;
    /* CHARTA GRAPHICA: ZEPHYRUM quam systema dat; N charta N-ta
     * systematis (a I). Ad mensuram in charta debili. Direct3D solum;
     * charta quae deest: creare NIHIL reddit */
    i32 charta;
    /* AMISSIO FICTA, ad probationes solum: post praesentationem N-tam
     * pictrix se gerit quasi machina amissa sit (pictrix_amissa =
     * PICTRIX_AMISSIO_FICTA); charta vera non tangitur. ZEPHYRUM:
     * numquam */
    i32 amissio_ficta;
    /* quotiens ficte amittatur, si pictrix_restituere interim eam
     * reficit: post N praesentationes semper iterum. ZEPHYRUM ut I */
    i32 amissiones_fictae;
} PictrixOptiones;

#define PICTRIX_META_FIXA_MAXIMA  8192

/* Creare pictricem in fenestra. optiones NIHIL = omnia FALSUM.
 *
 * Reddit: pictricem, aut NIHIL si machina aut suggestus deest */
Pictrix*
pictrix_creare (
                     Piscina* piscina,
                    Fenestra* fenestra,
    constans PictrixOptiones* optiones);

/* Omnia solvere, res a vocante relictas quoque.
 *
 * Reddit: res a vocante non solutas PLUS res machinae adhuc vivas -
 * ZEPHYRUM si nihil effluxit */
i32
pictrix_destruere (
    Pictrix* pictrix);

/* VERUM si stratum vigilis systematis adest et auscultat */
/* OCTETI rerum machinae nunc vivarum, ex mensuris petitis computati
 * (machina ipsa plus tenere potest). Copiae mutabiles semel
 * numerantur. */
nomen structura {
    i32 vertices;       /* copiae verticum fixae */
    i32 indices;
    i32 mutabiles;      /* instantiae, trunci parametrorum */
    i32 texturae;       /* cum gradibus minoribus */
    i32 metae;          /* in quas pingitur, tabula umbrarum inclusa */
    i32 fenestrae;      /* catena duplex et profunditas eius */
} PictrixMemoria;

vacuum
pictrix_memoria (
    constans Pictrix* pictrix,
      PictrixMemoria* memoria);

b32
pictrix_vigilat (
    constans Pictrix* pictrix);

/* Monita et errores quos vigil hactenus collegit (ZEPHYRUM sine
 * vigile) */
i32
pictrix_monita (
    Pictrix* pictrix);

/* Textus moniti (index a ZEPHYRO) in metam, NUL terminatus.
 *
 * Reddit: longitudinem scriptam, ZEPHYRUM si nullum */
i32
pictrix_monitum_legere (
      Pictrix* pictrix,
          i32  index,
    character* meta,
          i32  capacitas);

/* MACHINA AMISSA: rector chartae restitutus, charta sublata aut
 * suspensa. Pictrix amissa sponte numquam redit (pictrix_restituere
 * vocanda): quadrum_incipere FALSUM reddit, nihil pingitur, nihil
 * creatur; solvere et destruere licet.
 * Res quas ansae nominant numerantur ut vivae donec solvuntur.
 * Corpus Metal amissionem veram non novit (fictam solum). */
nomen enumeratio {
    PICTRIX_AMISSIO_NULLA = ZEPHYRUM,
    PICTRIX_AMISSIO_SUSPENSA,    /* mandata HUIUS programmatis chartam
                                  * suspenderunt */
    PICTRIX_AMISSIO_SUBLATA,     /* charta remota aut rector
                                  * renovatus vel restitutus */
    PICTRIX_AMISSIO_RESTITUTA,   /* charta restituta, plerumque culpa
                                  * programmatis alterius */
    PICTRIX_AMISSIO_RECTORIS,    /* rector ipse defecit */
    PICTRIX_AMISSIO_IGNOTA,      /* codex in pictrix_error_ultimus */
    PICTRIX_AMISSIO_FICTA,       /* PictrixOptiones.amissio_ficta */
    PICTRIX_AMISSIONES
} PictrixAmissio;

/* Reddit: causam (PictrixAmissio); ZEPHYRUM dum machina adest */
i32
pictrix_amissa (
    constans Pictrix* pictrix);

/* Machinam amissam IN LOCO reficere: machina et catena novae, eadem
 * pictrix (indices ad eam valent). Ansae OMNES priores irritae fiunt;
 * vocans res suas denuo creat; priores solvere licet, nihil agit. Rectore nondum parato fractum est et
 * iterum temptari potest; amissa interim manet.
 *
 * Reddit: VERUM si machina adest (non amissa: nihil fit) */
b32
pictrix_restituere (
    Pictrix* pictrix);

/* Quadrum incipere: meta ad aream fenestrae aptatur et colore
 * (RGBA, ut tabula_pixelorum.h) purgatur.
 *
 * Reddit: FALSUM si fenestra aream non habet (minuta) aut machina
 * amissa est - quadrum tunc omittendum */
b32
pictrix_quadrum_incipere (
    Pictrix* pictrix,
        i32  color);

/* Tabulam super quadrum pingere, ab angulo sinistro superiore,
 * aucta ut fenestra_praesentare_pixela eiusdem suggestus: in
 * Windows multiplo integro (windows_metam_computare), in macOS in
 * metam totam extensa. Ubi rectangulum tabulae cadat
 * pictrix_tabulae_locus dicit. miscere: alpha tabulae picturam
 * subiectam ostendit; aliter tabula opaca. */
b32
pictrix_tabulam_pingere (
                     Pictrix* pictrix,
    constans TabulaPixelorum* tabula,
                         b32  miscere);

/* Quadrum in schirmum mittere. FALSUM: non missum est; an machina
 * amissa sit pictrix_amissa dicit */
b32
pictrix_praesentare (
    Pictrix* pictrix);

/* Magnitudo metae in pixelis veris (post quadrum_incipere) */
vacuum
pictrix_magnitudo (
    constans Pictrix* pictrix,
                 i32* latitudo,
                 i32* altitudo);

/* Quadrum currens relegere (ANTE praesentare): pixela RGBA, linea
 * summa prima.
 *
 * Reddit: FALSUM si capacitas (in pixelis) non sufficit */
b32
pictrix_quadrum_legere (
    Pictrix* pictrix,
        i32* pixela,
        i32  capacitas,
        i32* latitudo,
        i32* altitudo);


/* ==================================================
 * Res machinae (gradus II consilii): ansae, non monstratores
 * ==================================================
 *
 * Omnis res per ansam cum generatione tenetur (ansae.h) et titulum
 * fert. Ansa ZEPHYRUM = nulla. Ansa rei solutae negatur: pictio quae
 * eam nominat omittitur et error numeratur (pictrix_errores).
 * Locus texturae vacuus ALBUS legitur. Truncus quem umbrator legit
 * et pictio non dat a vigile monetur (pictrix_monita).
 * pictrix_destruere res a vocante non solutas solvit et NUMERAT.
 */

nomen structura { i32 ansa; } PictrixCopia;      /* octeti in machina */
nomen structura { i32 ansa; } PictrixTextura;
nomen structura { i32 ansa; } PictrixApparatus;   /* umbratores, forma
                                                   * verticum, status */

nomen enumeratio {
    PICTRIX_COPIA_VERTICUM = I,
    PICTRIX_COPIA_INDICUM,          /* i32 per indicem */
    PICTRIX_COPIA_PARAMETRORUM      /* truncus parametrorum */
} PictrixCopiaGenus;

nomen enumeratio {
    PICTRIX_TEXTURA_RGBA8 = I,      /* octeti ut sunt */
    PICTRIX_TEXTURA_RGBA8_SRGB      /* color: machina in lucem
                                     * linearem vertit cum legit */
} PictrixTexturaForma;

nomen enumeratio {
    PICTRIX_CAPTOR_PUNCTUM = ZEPHYRUM,   /* proximus, ad marginem */
    PICTRIX_CAPTOR_PUNCTUM_REPETENS,
    PICTRIX_CAPTOR_LINEARIS,             /* cum gradibus texturae */
    PICTRIX_CAPTOR_LINEARIS_REPETENS,
    PICTRIX_CAPTORES
} PictrixCaptor;

nomen enumeratio {
    PICTRIX_FORMA_F32_II = I,
    PICTRIX_FORMA_F32_III,
    PICTRIX_FORMA_F32_IV,
    PICTRIX_FORMA_I8_IV_NORMA       /* IV octeti -> 0..1 (color) */
} PictrixAttributiForma;

nomen enumeratio {
    PICTRIX_MIXTIO_NULLA = ZEPHYRUM,
    PICTRIX_MIXTIO_ALPHA,           /* fons * a + subiectum * (1 - a) */
    PICTRIX_MIXTIO_ADDITA,          /* fons + subiectum */
    PICTRIX_MIXTIONES
} PictrixMixtio;

/* PROFUNDITAS INVERSA (regula VII): propius = maius. Quadrum ad
 * ZEPHYRUM purgatur; z umbratoris I = proximum. Profunditas AEQUA
 * non vincit: ex duabus pictionibus in eodem plano prior manet. */
nomen enumeratio {
    PICTRIX_PROFUNDITAS_NULLA = ZEPHYRUM,
    PICTRIX_PROFUNDITAS_PROBAT_SCRIBIT,
    PICTRIX_PROFUNDITAS_PROBAT,     /* tegitur sed ipsa non tegit */
    PICTRIX_PROFUNDITAS_SCRIBIT,    /* SEMPER vincit et tegit: partem
                                     * metae purgat */
    PICTRIX_PROFUNDITAS_PROBAT_AEQUAM,  /* aequa quoque vincit, non
                                     * scribitur: res quarum
                                     * profunditas praevia iam picta
                                     * est (sola_profunditas) */
    PICTRIX_PROFUNDITATES
} PictrixProfunditas;

nomen enumeratio {
    PICTRIX_FACIES_AMBAE = ZEPHYRUM,
    PICTRIX_FACIES_ANTERIOR,        /* tergum (ordo horarius)
                                     * exciditur */
    PICTRIX_FACIES_POSTERIOR,       /* frons exciditur (matrix
                                     * speculans ordinem vertit) */
    PICTRIX_FACIERUM
} PictrixFacies;

#define PICTRIX_ATTRIBUTA_MAXIMA  VIII
#define PICTRIX_TEXTURAE_MAXIMAE  VIII
#define PICTRIX_TRUNCI            III     /* quadrum, transitus,
                                           * materia (regula IV) */
#define PICTRIX_PROPRIA_MAXIMA    4096    /* octeti pictionis */
#define PICTRIX_HOROLOGIA         XVI

nomen structura {
    i32 forma;      /* PictrixAttributiForma */
    i32 offset;     /* intra verticem (aut intra instantiam) */
    b32 instantiae; /* VERUM: semel per INSTANTIAM, ex copia
                     * instantiarum pictionis legitur */
} PictrixAttributum;

/* FONTES: textus umbratoris in lingua CUIUSQUE machinae, cum
 * functionibus 'vertices' et 'pixela'; corpus suum tantum legit
 * (Direct3D fons_hlsl, Metal fons_metal) et sine eo negat. Ambo ex
 * lingua umbratorum nostra generantur (umbrator/,
 * UMBRATOR_<T>_HLSL et _METAL), ergo ambo simul dantur.
 * Attributum n-tum: HLSL semantica ATTRn, Metal [[attribute(n)]].
 * Trunci parametrorum: b0 quadrum, b1 transitus, b2 materia, b3
 * propria pictionis (Metal: sedes buffer 0..III utriusque gradus;
 * data verticum corpus Metal in sede IV et V ligat). Texturae
 * t0..t7, captores s0..s7. */
nomen structura {
     constans character* titulus;
     constans character* fons_hlsl;
     constans character* fons_metal;
      PictrixAttributum  attributa[PICTRIX_ATTRIBUTA_MAXIMA];
                    i32  attributorum;
                    i32  gressus;        /* octeti per verticem */
                    i32  gressus_instantiae;  /* octeti per
                                          * instantiam; ZEPHYRUM si
                                          * nullum attributum
                                          * instantiae */
                    i32 mixtio;         /* PictrixMixtio */
                    i32 profunditas;    /* PictrixProfunditas */
                    i32 facies;         /* PictrixFacies */
                    b32 sine_colore;    /* 'pixela' nihil reddit
                                         * (vacuum): umbrator etiam
                                         * in transitu profunditatis
                                         * solius currit, ut per
                                         * alpha excidat */
                    b32 sola_profunditas;  /* umbrator pixelorum
                                         * NUMQUAM currit et color
                                         * non mutatur: profunditas
                                         * praevia in transitu qui
                                         * colorem habet */
} PictrixApparatusDescriptio;

/* PICTIO (regula III): res una, in se plena. Nihil a pictione priore
 * hereditatur: locus texturae aut trunci ZEPHYRUS vacuus pingitur. */
nomen structura {
    PictrixApparatus  apparatus;
        PictrixCopia  vertices;
        PictrixCopia  indices;       /* ZEPHYRUM: sine indicibus */
                 i32  primus;        /* index aut vertex primus */
                 i32  numerus;       /* indicum aut verticum */
                 s32  basis;         /* indicibus additur */
      PictrixTextura  texturae[PICTRIX_TEXTURAE_MAXIMAE];
                 i32  captores[PICTRIX_TEXTURAE_MAXIMAE];
        PictrixCopia  trunci[PICTRIX_TRUNCI];
     constans vacuum* propria;       /* truncus b3: octeti huius
                                     * pictionis, copiantur */
                 i32 propria_mensura;
        PictrixCopia instantiae;    /* copia verticum cum datis per
                                     * instantiam (si apparatus ea
                                     * legit) */
                 i32 instantia_prima;
                 i32 instantiarum;  /* ZEPHYRUM = I */
} PictrixPictio;

/* mutabilis: pictrix_copiam_renovare licet. octeti NIHIL licet si
 * mutabilis (vacua creatur). */
PictrixCopia
pictrix_copiam_creare (
               Pictrix* pictrix,
    constans character* titulus,
                   i32  genus,
       constans vacuum* octeti,
                   i32  mensura,
                   b32  mutabilis);

/* Totam copiam mutabilem rescribere; mensura creationem non
 * excedat */
b32
pictrix_copiam_renovare (
            Pictrix* pictrix,
       PictrixCopia  copia,
    constans vacuum* octeti,
                i32  mensura);

vacuum
pictrix_copiam_solvere (
         Pictrix* pictrix,
    PictrixCopia  copia);

/* pixela RGBA (ut tabula_pixelorum.h), linea summa prima. gradus:
 * gradus minores (mip) machina facit */
PictrixTextura
pictrix_texturam_creare (
               Pictrix* pictrix,
    constans character* titulus,
                   i32  latitudo,
                   i32  altitudo,
                   i32  forma,
                   b32  gradus,
          constans i32* pixela);

vacuum
pictrix_texturam_solvere (
           Pictrix* pictrix,
    PictrixTextura  textura);


/* ==================================================
 * Metae (gradus IV consilii): texturae in quas pingitur
 * ==================================================
 *
 * Meta TEXTURA est: ansam PictrixTextura habet, in pictione legi
 * potest, per pictrix_texturam_solvere solvitur. Pictio quae metam
 * CURRENTEM legit omittitur et error numeratur.
 *
 * COLORES (regula VII): meta RGBA16F lucem LINEAREM sine fine
 * superiore tenet; meta profunditatis F32 inversa est (propius =
 * maius, vacuum = ZEPHYRUM). */

nomen enumeratio {
    PICTRIX_META_RGBA8 = I,
    PICTRIX_META_RGBA16F,
    PICTRIX_META_PROFUNDITAS        /* legitur ut textura canalis
                                     * unius (r) */
} PictrixMetaForma;

PictrixTextura
pictrix_metam_creare (
               Pictrix* pictrix,
    constans character* titulus,
                   i32  latitudo,
                   i32  altitudo,
                   i32  forma);

/* Quo pictrix_pingere deinde pingit (intra quadrum). Ambae ansae
 * ZEPHYRAE: fenestra cum profunditate sua (ut post
 * pictrix_quadrum_incipere). color ZEPHYRUS cum profunditate:
 * profunditas sola, et umbrator pixelorum tunc NON currit (nulla
 * excisio per alpha). Si ambae dantur, magnitudo eadem esse debet.
 * purgatio NIHIL: color non purgatur; aliter IV f32 (r g b a).
 * Visus ad metam totam redit.
 *
 * Reddit: FALSUM si ansa non vivit, forma non congruit aut extra
 * quadrum; tunc NULLA meta posita est et pictiones omittuntur donec
 * meta valida ponatur */
b32
pictrix_metam_ponere (
           Pictrix* pictrix,
    PictrixTextura  color,
    PictrixTextura  profunditas,
      constans f32* purgatio,
               b32  profunditatem_purgare);

/* SOLUTIO DILATA (regula II): res intra quadrum soluta statim
 * nominari desinit (ansa negatur), sed machina eam tenet donec
 * quadrum praesentatum est - pictiones iam datae ea adhuc utuntur.
 *
 * Reddit: quot res solutae praesentationem expectant */
i32
pictrix_solvendae (
    constans Pictrix* pictrix);

/* Reddit ansam ZEPHYRAM si descriptio prava aut umbrator non
 * vertitur (pictrix_error_ultimus causam et lineam dicit) */
PictrixApparatus
pictrix_apparatum_creare (
                                Pictrix* pictrix,
    constans PictrixApparatusDescriptio* descriptio);

vacuum
pictrix_apparatum_solvere (
             Pictrix* pictrix,
    PictrixApparatus  apparatus);

/* Pictiones ordine dato in quadrum currens pingere (post
 * pictrix_quadrum_incipere).
 *
 * Reddit: numerum pictarum; prava omittitur et error numeratur */
i32
pictrix_pingere (
                   Pictrix* pictrix,
    constans PictrixPictio* pictiones,
                       i32  numerus);

/* VISUS: rectangulum metae (pixela, a summo sinistro) in quod
 * pictrix_pingere pingit; spatium machinae [-1, 1] id implet et
 * extra id nihil pingitur. Ad metam coercetur. latitudo aut altitudo
 * ZEPHYRUM: meta tota. pictrix_quadrum_incipere ad metam totam
 * redit, pictrix_metam_ponere ad metam suam totam. Tabulam
 * (pictrix_tabulam_pingere) non tangit. */
vacuum
pictrix_visum_ponere (
    Pictrix* pictrix,
        i32  x,
        i32  y,
        i32  latitudo,
        i32  altitudo);

/* Ubi rectangulum TABULAE (pixela tabulae) in meta iacet cum
 * pictrix_tabulam_pingere eam pingit: sic visus sub fenestella
 * tabulae poni potest.
 *
 * Reddit: FALSUM (nihil scribitur) si meta aut tabula vacua */
b32
pictrix_tabulae_locus (
            constans Pictrix* pictrix,
    constans TabulaPixelorum* tabula,
                         i32  x,
                         i32  y,
                         i32  latitudo,
                         i32  altitudo,
                         i32* metae_x,
                         i32* metae_y,
                         i32* metae_latitudo,
                         i32* metae_altitudo);

/* Errores usus hactenus (ansa vetus, pictio prava, umbrator non
 * versus) et textus ultimi ("" si nullus) */
i32
pictrix_errores (
    constans Pictrix* pictrix);

constans character*
pictrix_error_ultimus (
    constans Pictrix* pictrix);

/* Res a vocante creatae et nondum solutae */
i32
pictrix_res_vivae (
    constans Pictrix* pictrix);

/* Res viva n-ta ut "genus: titulus" in metam.
 *
 * Reddit: longitudinem, ZEPHYRUM si pauciores vivunt */
i32
pictrix_rem_vivam_legere (
    constans Pictrix* pictrix,
                 i32  numerus,
           character* meta,
                 i32  capacitas);

/* HOROLOGIA machinae: tempus quod machina ipsa inter incipere et
 * finire consumpsit, per locum (0 .. PICTRIX_HOROLOGIA - 1). Intra
 * quadrum; loci non nidificantur. Responsum aliquot quadra post
 * venit. */
vacuum
pictrix_horologium_incipere (
    Pictrix* pictrix,
        i32  locus);

vacuum
pictrix_horologium_finire (
    Pictrix* pictrix,
        i32  locus);

/* Millisecundae ultimae notae; negativum si nondum aut numquam */
f64
pictrix_horologium_ms (
    constans Pictrix* pictrix,
                 i32  locus);

/* quo titulo locus in commentario notetur (copiatur) */
vacuum
pictrix_horologium_nominare (
               Pictrix* pictrix,
                   i32  locus,
    constans character* titulus);

/* COMMENTARIUS (commentarius.h): missa, umbratores versi, exspectatio
 * schirmi et tempora transituum ibi notantur. Ponatur ante quadrum
 * primum; commentarius pictricem superet. */
vacuum
pictrix_commentarium_ponere (
         Pictrix* pictrix,
    Commentarius* commentarius);

/* linea fili domini, ut quod super pictricem stat (statua_pictrix.h)
 * partes suas notet. NIHIL sine commentario */
CommentariiLinea*
pictrix_commentarii_linea (
    constans Pictrix* pictrix);

/* Umbratores quos compilator re vera vertit (non ex condito lecti);
 * ad initium lentum explicandum et probandum */
i32
pictrix_umbratores_versi (
    constans Pictrix* pictrix);

#endif /* PICTRIX_H */
