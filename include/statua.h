/*
 * statua.h - statua: simulacrum trium dimensionum et positura eius
 *
 * Valor unus, a forma plagulae liber (project-specs/statuae-spec.md
 * IV.2): arbor nodorum, retia triangulorum, materiae, texturae,
 * cycli animationis. Lectores formarum (statua_glb.h) eum implent;
 * pictor (statua_pictura.h) eum legit. Nihil de plagulis aut pixelis
 * scit.
 *
 * Omnia in piscina vocatoris, tabulae planae cum indicibus. Statua
 * impleta et finita (statua_finire) non mutatur.
 *
 * Solum nodi moventur (translatio, rotatio, scala per claves);
 * vertices in spatio retis sui manent. Pelles (skins) non sunt.
 */

#ifndef STATUA_H
#define STATUA_H

/* <aedilis corpus="lib/statua.c"/> */

#include "latina.h"
#include "piscina.h"
#include "chorda.h"
#include "imago_typus.h"
#include "stereometria.h"

nomen enumeratio {
    STATUA_TRANSLATIO = ZEPHYRUM,
    STATUA_ROTATIO,
    STATUA_SCALA
} StatuaProprietas;

/* proprietas una nodi unius per tempus */
nomen structura {
                 s32 nodus;
    StatuaProprietas proprietas;
                 b32 gradatim;   /* VERUM: valor clavis prioris
                                   * tenetur (STEP); aliter linearis
                                   * (rotatio: slerp) */
                 i32  clavium;    /* >= I */
                 f32* tempora;    /* clavium, crescentia, secundae */
                 f32* valores;    /* III per clavem; rotatio IV
                                   * (x y z w) */
} StatuaCanalis;

nomen structura {
           chorda  titulus;
              f32  duratio;       /* tempus clavis maximum; >= 0 */
    StatuaCanalis* canales;
              i32  canalium;
} StatuaCyclus;

/* momentum: instans nominatum cycli (ictus impetus, gressus). IUXTA
 * Statuam manet, non in ea: scriptor GLB id fert, lector reddit
 * (statua_glb_scriptor.h, statua_glb.h); statua_positura id nescit */
nomen structura {
       i32 cyclus;     /* index in statua->cycli */
    chorda titulus;
       f32 tempus;     /* secundae */
} StatuaMomentum;

/* signa nodi: quid pars in loco sit (lector ea ex extras.tags
 * plagulae legit; mundus_solum ex eis tabulam gressus struit) */
#define STATUA_SIGNUM_GRESSIBILE  I     /* "walkable" */
#define STATUA_SIGNUM_SOLIDUM     II    /* "collidable" */
#define STATUA_SIGNUM_AQUA        IV    /* "water" */

nomen structura {
                      s32 parens;      /* -1 = radix */
                      s32 rete;        /* -1 = nullum */
                      i32 signa;       /* STATUA_SIGNUM_*; 0 = nullum */
       StereometriaVector translatio;  /* quies */
    StereometriaQuaternio rotatio;
       StereometriaVector scala;
} StatuaNodus;

nomen structura {
    s32 textura;        /* index in texturas; -1 = alba */
    f32 color[IV];      /* factor coloris basis (r g b a) */
    f32 limen_alpha;    /* < 0 = opaca; aliter pixelum cuius alpha
                         * infra limen est exciditur */
    b32 emissiva;       /* lucem neglegit */
    b32 bilateralis;    /* tergum quoque pingitur */
    b32 translucida;    /* tenuis (petalum): facies a sole aversa per
                         * lucem transmissam fere ut adversa lucet
                         * (via lucis sola); emissiva praevalet */
    b32 nivalis;        /* NIVEM accipit: cum scaena nivem habet
                         * (StatuaPictrixLux.nix) facies sursum
                         * spectantes albescunt. Structor omnibus
                         * materiis suis dat; exemplaria lecta
                         * (personae) non habent nisi extras.snow */
    b32 viridis;        /* HERBAM fert (solum): colorem herbae
                         * temporis anni induit
                         * (StatuaPictrixLux.herbae) ubi color eius
                         * viridis est */
    b32 repetit_s;      /* FALSUM = ad marginem coercetur */
    b32 repetit_t;
    b32 speculat_s;     /* repetitio speculata (repetit_ quoque
                         * VERUM) */
    b32 speculat_t;
    /* MATERIA PHYSICA (project-specs/materiae-spec.md). Ambo
     * ZEPHYRUM = materia hebes non metallica: quod materia nullis
     * his campis positis semper fuit. Pictor punctatus (statua_pictura)
     * ea neglegit */
    f32 nitor;          /* 0 .. 1: I minus asperitatem (roughness)
                         * formae GLB; 0 hebes, 1 speculum */
    f32 metallum;       /* 0 .. 1 */
    /* TABULAE (gradus II): index in texturas PLUS I, ut ZEPHYRUM
     * 'nulla' sit (materia vacuata tabulas non habet). Per
     * coordinatas texturae leguntur, leniter et cum gradibus;
     * repetuntur si repetit_s ET repetit_t, aliter ad marginem
     * coercentur (speculatio non servatur) */
    i32 tabula_normalium;   /* relevum: rgb normalis in spatio
                             * tangente, viride SURSUM imaginis (ut
                             * forma GLB) */
    f32 vis_normalium;      /* declinatio per hoc multiplicatur
                             * (scale formae GLB); ZEPHYRUM = plana */
    i32 tabula_physica;     /* viride asperitas (per I minus nitorem
                             * multiplicata), caeruleum metallum (per
                             * metallum), rubrum obscuratio */
    f32 obscuratio;           /* 0 .. 1: quantum rubrum tabulae lucem
                             * ambientem minuit; ZEPHYRUM = nihil */
    /* MATERIA PROIECTA (project-specs/materia-proiecta-spec.md):
     * ZEPHYRUM = non proiecta. Aliter latus tegulae in unitatibus
     * statuae: textura et tabulae per LOCUM verticis in statua
     * leguntur (ter, in planis axium, secundum faciem mixtae) et
     * utrimque repetuntur; coordinatae texturae reticuli
     * neglegantur. Pictor punctatus (statua_pictura) id neglegit */
    f32 proiecta;
    /* COLOR E LONGINQUO LENIS: textura coloris materiae non proiectae
     * prope pixelum proximum dat (ut semper), sed ubi texellum
     * pixelo minus fit leniter et cum gradibus legitur, ne puncta
     * parva (pori lapidum) vacillent dum oculus movetur. In via
     * lucis et simplici; pictor punctatus id neglegit */
    b32 procul_lenis;
    /* MIXTIO MENSURARUM materiae proiectae: ZEPHYRUM = nulla.
     * Aliter ratio (maior uno) lectionis alterius, maioris, eiusdem
     * texturae coloris; strepitu lento in statua cum prima miscetur
     * et tonus late variatur, ne tegula in muro magno repetita aut
     * plana appareat. Sine proiecta nihil valet */
    f32 mixtio;
    /* TEMPESTAS materiae proiectae: ZEPHYRUM = nulla. Aliter vis
     * (0 .. 1) qua PONDERA verticum superficiem mutant: materia
     * proiecta coordinatis texturae non utitur, ergo eae duo
     * pondera in [0, 1] ferunt quae genitor scripsit - s EXPOSITIO
     * (0 tectum .. 1 caelo apertum), t STRIA (aqua desuper
     * defluens). Tecta obscurantur, striae obscurae per faciem
     * arduam descendunt, summa aperta pallescunt. Sine proiecta
     * nihil valet */
    f32 tempestas;
    /* GRAMEN (project-specs/gramen-spec.md): ZEPHYRUM = non herbosa.
     * Aliter latus texturae SOLI in unitatibus: textura materiae
     * per locum in statua (x z) legitur, non per coordinatas; eae
     * altitudinem in lamina (t) et sortem caespitis (s) ferunt.
     * Pictrix lucis umbratore herboso pingit; umbram non iacit */
    f32 herbosa;
    /* VENTUS in rebus (arboribus), in via lucis sola et cum
     * StatuaPictrixLux.ventus: ZEPHYRUM = res stat.
     * ventosa: res TOTA secundum ventum flectitur, per altitudinem
     * in statua (y supra 0) quadratam: I = arbor ordinaria (cacumen
     * X unitatum sub aura leni circa 0.15 it). Omnes materiae rei
     * eandem habeant, ne partes discedant.
     * tremula: insuper parum et cito tremit (folia): I = folium
     * ordinarium. Umbra rei cum ea movetur */
    f32 ventosa;
    f32 tremula;
    /* RES LONGINQUA (project-specs/longinqua-spec.md): pixela eius
     * intra FORAMEN scaenae (StatuaPictrixLux.foramen: quadratum
     * ubi res propinquae vivunt) non pinguntur, et umbram non
     * iacit. Extra pictorem lucis nihil valet */
    b32 longinqua;
    /* UMBRAM NON IACIT (res parvae cadentes: nix, folia): in via
     * lucis sola. Lucem et umbram aliarum rerum accipit ut ceterae */
    b32 sine_umbra;
    /* UMBRA SOLA: non videtur, sed umbram iacit (cortex conclavis:
     * sol per fenestras solas intrat, quamquam visor parietes
     * proximos non videt). In via lucis sola */
    b32 umbra_sola;
    /* RES HORIZONTIS (orbis-spec gradus IV b): terra ultra terram
     * longinquam. Pixela eius intra FORAMEN HORIZONTIS scaenae
     * (StatuaPictrixLux.foramen_horizontis: quadratum ubi terra
     * longinqua vivit) non pinguntur, et umbram non iacit. Extra
     * pictorem lucis nihil valet */
    b32 horizontis;
    /* RES PERFORABILIS (solum): pixela eius intra PUTEUM scaenae
     * (StatuaPictrixLux.puteus: circulus in mundo) non pinguntur
     * neque umbram iaciunt. In via lucis sola */
    b32 perforabilis;
    /* RES UBIQUE (aves procul visae): pixela eius neque intra neque
     * extra FORAMEN scaenae exciduntur, quamquam lucem et umbram
     * accipit ut ceterae; ACIES VISUS eam non hebetat (signum in
     * caelo legibile maneat). Perforabilem vincit; cum longinqua aut
     * horizontis non iungitur. In via lucis sola */
    b32 ubique;
    /* RES CEDENS (domus): pixela eius inter oculum et VELUM scaenae
     * (StatuaPictrixLux.velum: persona) non pinguntur; umbram totam
     * servat. Sine velo pictura eadem. In via lucis sola */
    b32 cedens;
    /* RES PARVA (lucerna, signum, velum tabernae): ubi oculo propior est
     * quam scaena iubet (StatuaPictrixLux.parvis_cedendum), evanescit; umbram
     * servat. Sine iussu pictura eadem */
    b32 parva;
    /* AQUA FLUENS (rivus, lapsus): umbram non iacit; ubi scaena
     * taenias fluminum habet (StatuaPictrixLux.fluminum_*), in via
     * lucis non pingitur: vocans eam ut flumen dat
     * (statua_fluentum.h). Aliter color planus eius manet.
     * Coordinatae verticum UNITATES sunt: s trans cursum, t via
     * secundum cursum */
    b32 fluens;
    /* TEGMEN (tabula gressus operum, terrenum_tesserae.h): lamina
     * tenuis (subgrunda, arcus, corona turris). Corpus cuius pedes
     * supra sunt in ea stat; quod infra est sub ea ambulat. In
     * pictura nihil valet */
    b32 tegmen;
} StatuaMateria;


/* tractus triangulorum materiae unius */
nomen structura {
    i32 index_primus;   /* in indices */
    i32 indicum;        /* multiplum III */
    s32 materia;        /* -1 = ordinaria: alba, opaca, unilateralis */
} StatuaPars;

/* rete: partes contiguae in tabula partium */
nomen structura {
    i32 pars_prima;
    i32 partium;
} StatuaRete;

nomen structura {
           StatuaNodus* nodi;
                   i32  nodorum;
                   i32* ordo;         /* nodorum: parentes ante
                                       * liberos (statua_finire) */
            StatuaRete* retia;
                   i32  retium;
            StatuaPars* partes;
                   i32  partium;
                   f32* positiones;   /* III per verticem */
                   f32* normales;     /* III per verticem */
                   f32* coordinatae;  /* II per verticem (s, t);
                                       * t = 0 ordo summus texturae */
                   i32  verticum;
                   i32* indices;      /* in vertices, absoluti */
                   i32  indicum;
         StatuaMateria* materiae;
                   i32  materiarum;
                 Imago* texturae;
                   i32  texturarum;
          StatuaCyclus* cycli;
                   i32  cyclorum;
    StereometriaVector  centrum;      /* sphaera posituram QUIETIS
                                       * tegens (statua_finire);
                                       * cycli eam excedere possunt */
                   f32 radius;
                   b32 unitates_mundi; /* mensurae statuae unitates
                                       * mundi sunt (plastica: persona
                                       * II alta); FALSUM: mensura
                                       * ignota, mundus statuam ad
                                       * altitudinem suam aptat */
   structura StatuaTextus* textus;     /* geometria pictrici parata
                                       * (statua_texere), NIHIL si
                                       * nondum: pictrix eam ipsa
                                       * parat */
} Statua;

/*
 * statua_finire - post impletionem, semel
 *
 * Probat: parens cuiusque nodi intra fines et sine circulo; rete,
 * partes, indices, materiae, texturae, canales intra fines suos;
 * indicum multiplum III; claves crescentes. Deinde 'ordo' et sphaera
 * ambiens positurae quietis computantur (centrum capsae verticum,
 * distantia maxima). Cycli sphaeram non augent: pictor statuam ad
 * quietem metitur, et pars quae in cyclo longe abit (saxum iactum)
 * picturam relinquit. Statua sine verticibus: centrum 0, radius 0.
 *
 * Redde: FALSUM si quid extra fines aut piscina deficit (statua tunc
 * non adhibenda)
 */
b32
statua_finire (
     Statua* statua,
    Piscina* piscina);

/*
 * statua_positura - matrices mundi nodorum ad tempus datum
 *
 * @cyclus:   index cycli; -1 (aut extra fines) = quies
 * @tempus:   secundae; per durationem involvitur (negativum quoque);
 *            duratio 0 = clavis prima
 * @matrices: nodorum loci a vocatore praebiti; matrices[n] nodum n
 *            in spatium statuae fert
 *
 * Nodus sine canali valorem quietis tenet. Ante clavem primam valor
 * primus, post ultimam ultimus. Statuam finitam exspectat.
 */
vacuum
statua_positura (
       constans Statua* statua,
                   s32  cyclus,
                   f32  tempus,
    StereometriaMatrix* matrices);

/*
 * statua_positura_mixta - positura inter duas posituras mixta
 *
 * @cyclus_a, @tempus_a: positura prima (ut statua_positura)
 * @cyclus_b, @tempus_b: positura altera
 * @pondus:   0 = prima, 1 = altera; extra [0, 1] cogitur; non
 *            numerus = 0
 * @matrices: ut statua_positura
 *
 * Cuiusque nodi locus et scala linealiter miscentur, rotatio per
 * sphaeram (via brevior), ANTE compositionem cum parente: membra
 * vertuntur, non breviantur. Pondus 0 et 1 matrices easdem ac
 * statua_positura dant, octetum pro octeto. Pro transitu inter
 * cyclos (stare -> ambulare).
 */
vacuum
statua_positura_mixta (
       constans Statua* statua,
                   s32  cyclus_a,
                   f32  tempus_a,
                   s32  cyclus_b,
                   f32  tempus_b,
                   f32  pondus,
    StereometriaMatrix* matrices);


#endif /* STATUA_H */
