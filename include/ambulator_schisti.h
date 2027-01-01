/* ambulator_schisti.h - PINNAE ET IUGA SCHISTI in insula: formae a
 * genitoribus factae, ut opera tesserarum pictae et ambulandae
 *
 * orbis_insulae_loca.h dicit ubi formae sint, genitor_pinnae_schisti.h
 * et genitor_iugum_schisti.h qua figura; hic quaeque in solo suo
 * statuitur et circa personam struitur aut dimittitur.
 *
 * PES: sub solo INFIMO totius vestigii iacet, ne rima pateat; forma
 * tanto altior fit, ut crista tamen altitudinem suam supra solum
 * medium habeat. Ubi genitor tam altam non facit, forma brevior fit,
 * aut locus omittitur. Forma numquam inclinatur: laminae omnes ut in
 * rupibus insulae cadunt.
 *
 * Loca semel ad initium computantur, ergo ab itinere non pendent;
 * NUDUM (terrenum.h) ex iisdem: nec arbor nec saxum per formam exstat.
 * Formae in operariis struuntur, quaeque in piscina sua; texturas
 * omnes easdem legunt.
 *
 * PROCUL: quaeque forma intra radium longinquum etiam figuram
 * SIMPLICEM habet (eadem moles, cellae latae, sine foliis et ruina) in
 * pede eodem, materiis longinquis (StatuaMateria.longinqua): pictor eam
 * ultra foramen solam pingit, intra foramen formam plenam, et in ora
 * alteram in alteram mutat. Terra longinqua rupes suas colore saxi
 * pingit, multo pallidiore quam schistus prope visus est: color ergo
 * figurae paulatim a schisto in saxum terrae transit, ne pinnae in
 * colle remoto ut baculi nigri exstent. Ubi terra HORIZONTIS sub ea
 * est, ipsa quoque res horizontis fit: aliter collis caliginem haberet,
 * figura non.
 *
 * USUS:
 *   ambulator_schisti_incipere(&s, piscina, loca, n, &regio, cadunt,
 *       inclinatio, I, dimissio, ctx);
 *   ambulator_schisti_regioni_dare(&s, &regio);   ante tesseras
 *   ambulator_schisti_omnia(&s, x, z);            ante tesseras primas
 *   quoque quadro: si (ambulator_schisti_curare(&s, x, z, quieta))
 *       opera denuo danda: s.picturae, s.gressus, s.numerus
 *   quoque quadro: ambulator_schisti_procul_curare(&s, x, z, radius,
 *       terra.foramen_horizontis)
 */
#ifndef AMBULATOR_SCHISTI_H
#define AMBULATOR_SCHISTI_H

/* <aedilis corpus="lib/ambulator_schisti.c"/> */

#include "latina.h"
#include "castella_loca.h"
#include "genitor_cataracta_schisti.h"
#include "opifices.h"
#include "orbis_cataractae.h"
#include "orbis_insulae_loca.h"
#include "piscina.h"
#include "statua.h"
#include "statua_pictura.h"
#include "terrenum.h"

/* formae simul praesentes (ex LXIV operibus tesserarum); ceterae
 * numerantur: 'omissae' */
#define AMBULATOR_SCHISTI_VICINAE   XII
#define AMBULATOR_SCHISTI_LOCULI    XXIV
#define AMBULATOR_SCHISTI_INITIO    IV  /* operarii ante ludum */
#define AMBULATOR_SCHISTI_TEXTURAE  VI

/* quanto ultra radium tesserarum forma iam struatur, et quanto
 * ulterius demum dimittatur (unitates) */
#define AMBULATOR_SCHISTI_ANTE      64.0f
#define AMBULATOR_SCHISTI_MORA      64.0f

/* figurae procul simul in opere: pauca, ne terra propinqua esuriat */
#define AMBULATOR_SCHISTI_PROCUL_OPERA  II

/* ubi color figurae in saxum terrae transire incipit et ubi transiit
 * (unitates a vestigio) */
#define AMBULATOR_SCHISTI_COLOR_PROPE   240.0f
#define AMBULATOR_SCHISTI_COLOR_LONGE   640.0f

/* cataracta in partes tam longas secatur (unitates): cellae minutae
 * manent, et quaeque pars in operario suo fit */
#define AMBULATOR_SCHISTI_PARS          32.0f
#define AMBULATOR_SCHISTI_PARTES        VI

/* orae tholi: anguli circum, ab axe dextro versus cursum */
#define AMBULATOR_SCHISTI_ORAE          XLVIII

nomen structura {
    b32 valet;         /* FALSUM: hic nulla forma stat */
    b32 probatus;      /* castella vicina iam nota sunt */
    i32 genus;         /* ORBIS_LOCUS_PINNAE, _IUGUM, _CATARACTA */
    i32 semen;
    f32 x;
    f32 z;
    /* secundum strata; laminae ad DEXTRAM (-cursus_z, cursus_x)
     * cadunt */
    f32 cursus_x;
    f32 cursus_z;
    f32 inclinatio;    /* gradus */
    f32 longitudo;     /* unitates */
    f32 altitudo;      /* TOTA, cum parte sepulta */
    f32 pes;           /* y mundi ubi forma incipit */
    f32 solum;         /* altitudo soli medii */
    i32 pinnae;        /* numerus pinnarum */
    /* vestigium supra solum: a medio, secundum cursum et ad dextram */
    f32 semilonga;
    f32 sinistra;
    f32 dextra;
    /* cataracta sola: statua axes MUNDI habet, origo eius (origo_x, pes,
     * origo_z) communis partibus omnibus */
                          f32  origo_x;
                          f32  origo_z;
                          f32  cadunt;        /* gradus */
    constans CataractaeFlumen* flumen;
    /* granitum: vestigium ellipsis est; "via" latus quo ascenditur
     * (gradus in axibus genitoris), "clivus" dorsi illius */
    b32 ovatus;
    f32 via;
    f32 clivus;
    /* tholus integer: solum ex quo surgit (vivat dum locus), et ora
     * ubi petra ex eo exit, pars semiaxis per angulum; NIHIL: ora
     * ellipsis ipsa */
    constans TerrenumRegio* regio;
              constans f32* ora;
} AmbulatorSchistiLocus;

enumeratio {
    AMBULATOR_SCHISTI_VACUUS = 0,
    AMBULATOR_SCHISTI_LABORAT,
    AMBULATOR_SCHISTI_PARATUS,
    AMBULATOR_SCHISTI_RELICTUS     /* iam non datur; vivit dum opera
                                    * tesserarum pendent */
};

nomen structura {
                    i32  status;
                    i32  locus;     /* index */
        OpificisTessera  tessera;
                Piscina* piscina;
           StatuaLocata  pictura;
          StatuaMateria* materiae;  /* procul: colores integri */
} AmbulatorSchistiLoculus;

/* statua loci in piscinam; pes ad y 0, cursus ad -z. Functio pura (in
 * operariis currit) */
nomen Statua* (*AmbulatorSchistiStructor)(
    constans AmbulatorSchistiLocus* locus,
                    constans Imago* texturae,
                               i32  texturarum,
                               b32  procul,
                           Piscina* piscina);

/* vocatur ante quam statua deletur (res machinae graphicae) */
nomen vacuum (*AmbulatorSchistiDimissio)(
             vacuum* contextus,
    constans Statua* statua);

nomen structura AmbulatorSchisti AmbulatorSchisti;

structura AmbulatorSchisti {
                         b32  valet;
       AmbulatorSchistiLocus* loca;
                         i32  locorum;
                CastellaLoca* sedes;     /* aut NIHIL: castella nulla */
                    Opifices* opifices;
                         f32  radius;    /* tesserarum, unitates */
                       Imago  texturae[AMBULATOR_SCHISTI_TEXTURAE];
                         i32  texturarum;
    /* imagines ab operario fiunt dum ludus cetera parat; ante opus
     * primum accipiuntur (et ante: texturarum ZEPHYRUM) */
             OpificisTessera  texturae_petitae;
            AmbulatorSchisti* texturae_ab;   /* petra eadem, aut NIHIL */
                         b32  texturae_desunt;
       AmbulatorSchistiLocus  minima;
                     Piscina* piscina;
                         f32  saxum[III]; /* color saxi terrae per
                                           * colorem schisti medium */
    AmbulatorSchistiDimissio  dimissio;
                      vacuum* contextus;
    AmbulatorSchistiStructor  structor;
                         i32  vicinae;   /* simul praesentes, summum
                                          * AMBULATOR_SCHISTI_VICINAE */
                         f32 ante;      /* quanto ultra radium forma
                                          * iam struatur */
                         f32 latissima; /* a medio loci ad oram */
    /* ubi cura ultima erat: inde longe saltum est? */
                         b32 locus_notus;
                         f32 locus_x;
                         f32 locus_z;
     AmbulatorSchistiLoculus loculi[AMBULATOR_SCHISTI_LOCULI];
    /* figurae procul, una per locum (index idem) */
     AmbulatorSchistiLoculus* procul;
                         i32  procul_numerus;     /* paratae nunc */
                         i32  procul_pendentes;   /* in opere */
                         i32  procul_triangula;   /* paratarum */
    /* formae paratae, tesseris dandae */
                StatuaLocata  picturae[AMBULATOR_SCHISTI_VICINAE];
             constans Statua* gressus[AMBULATOR_SCHISTI_VICINAE];
                         i32  numerus;
                         i32  omissae;   /* prope, sed loculus deest */
};

/*
 * ambulator_schisti_locum_ponere - locum insulae in solo statuere
 *
 * @cadunt:     quo laminae regionis cadunt, gradus: 0 = +x, 90 = +z
 * @inclinatio: laminarum regionis, gradus
 *
 * Functio pura. Redde: FALSUM si hic nulla forma stare potest
 * (cataracta; solum nimis praeruptum)
 */
b32
ambulator_schisti_locum_ponere (
    constans OrbisInsulaLocus* locus,
       constans TerrenumRegio* regio,
                          f32  cadunt,
                          f32  inclinatio,
        AmbulatorSchistiLocus* exitus);

/*
 * ambulator_schisti_cataractam_ponere - flumen per petram gradatam
 *
 * Petra flumen sequitur, non contra: labra ubi aqua iam cadit, fundus
 * paulum sub aqua, ripae ex solo exstantes. @exitus:
 * AMBULATOR_SCHISTI_PARTES loca; flumina eorum in @piscina.
 *
 * Redde: numerus partium, 0 si memoria deficit
 */
i32
ambulator_schisti_cataractam_ponere (
     constans OrbisCataracta* cataracta,
      constans TerrenumRegio* regio,
                         f32  cadunt,
                         f32  inclinatio,
                     Piscina* piscina,
       AmbulatorSchistiLocus* exitus);

/* statua loci, in piscinam; pes ad y 0, cursus ad -z. @texturae:
 * pixela quibus propria succedunt (NIHIL: propria manent) */
Statua*
ambulator_schisti_struere (
    constans AmbulatorSchistiLocus* locus,
                    constans Imago* texturae,
                               i32  texturarum,
                           Piscina* piscina);

/* idem, simplex et longinqua */
Statua*
ambulator_schisti_procul_struere (
    constans AmbulatorSchistiLocus* locus,
                    constans Imago* texturae,
                               i32  texturarum,
                           Piscina* piscina);

/* statua -> mundus */
StereometriaMatrix
ambulator_schisti_locatio (
    constans AmbulatorSchistiLocus* locus);

/* @cataractae: aut NIHIL. @radius: tesserae pictae a persona, unitates. @operarii: ut
 * opifices_creare. FALSUM: memoria deest aut locus nullus */
b32
ambulator_schisti_incipere (
             AmbulatorSchisti* s,
                      Piscina* piscina,
    constans OrbisInsulaLocus* loca,
                          s32  locorum,
     constans OrbisCataractae* cataractae,
       constans TerrenumRegio* regio,
                          f32  cadunt,
                          f32  inclinatio,
                          f32  radius,
                          s32  operarii,
     AmbulatorSchistiDimissio  dimissio,
                       vacuum* contextus);

/*
 * ambulator_schisti_inchoare - pars communis initii, etiam aliis saxis
 * (ambulator_graniti.h): 's' nullatum, loca et procul (tot loculi quot
 * loca) iam posita
 *
 * @minima: forma parva, unde texturae communes sumuntur
 */
b32
ambulator_schisti_inchoare (
                  AmbulatorSchisti* s,
                           Piscina* piscina,
    constans AmbulatorSchistiLocus* minima,
          AmbulatorSchistiStructor  structor,
            constans TerrenumRegio* regio,
                               f32  radius,
                               s32  operarii,
          AmbulatorSchistiDimissio  dimissio,
                            vacuum* contextus);

/* opera currentia finiuntur; statuae omnes delentur */
vacuum
ambulator_schisti_finire (
    AmbulatorSchisti* s);

/* spatium a vestigio proximo, infra 0 intra (TerrenumRegio.nudum);
 * datum: AmbulatorSchisti */
f32
ambulator_schisti_spatium (
    constans vacuum* datum,
                f32  x,
                f32  z);

/* 's' vivat dum regio et copiae eius vivunt */
vacuum
ambulator_schisti_regioni_dare (
    constans AmbulatorSchisti* s,
                TerrenumRegio* regio);

/* formas omnes circa (x, z) struere et exspectare */
vacuum
ambulator_schisti_omnia (
    AmbulatorSchisti* s,
                 f32  x,
                 f32  z);

/* quoque quadro. @quieta: nullum opus tesserarum pendet (statuae
 * relictae tunc delentur). Exspectat solum formam cuius tesserae iam
 * struuntur. VERUM: copia mutata est, opera denuo danda */
b32
ambulator_schisti_curare (
    AmbulatorSchisti* s,
                 f32  x,
                 f32  z,
                 b32  quieta);

/* quoque quadro: figurae procul intra @radius struuntur, proxima
 * primum, ultra radium et moram dimittuntur; colores earum secundum
 * distantiam ponuntur. @horizon: quadratum terrae longinquae (x0 z0 x1
 * z1, TerrenumVivum.foramen_horizontis); figura tota extra id res
 * horizontis est. NIHIL aut vacuum: horizon nullus */
vacuum
ambulator_schisti_procul_curare (
    AmbulatorSchisti* s,
                 f32  x,
                 f32  z,
                 f32  radius,
        constans f32* horizon);

/* figurae procul paratae, indici scaenae. Ubi forma propinqua
 * tota pingitur (materiae ubique), figura procul omittitur. Redde:
 * numerus scriptarum */
i32
ambulator_schisti_procul_locare (
    constans AmbulatorSchisti* s,
                 StatuaLocata* locatae,
                          i32  capacitas);

#endif /* AMBULATOR_SCHISTI_H */
