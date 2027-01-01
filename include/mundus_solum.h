/*
 * mundus_solum.h - tabula gressus loci: ubi corpus ambulare potest
 *
 * Locus est statua cuius nodi signati sunt (statua.h: gressibile,
 * solidum, aqua). Hinc tabula desuper struitur: craticula super
 * vestigium loci in plano x z, per cellam GENUS superficiei summae et
 * ALTITUDO eius (project-specs/mundus-spec.md IV.3). Quod summum est
 * decidit: saxum super solum cellam solidam facit, aqua super solum
 * aquam, tectum casae casam totam solidam.
 *
 * Nihil de pixelis, clavibus aut tempore scit. Purum: tabula semel
 * structa non mutatur.
 *
 * REGULAE
 *   - Nodi in positura quietis. Nodus sine signo praeteritur (ornatus).
 *   - Nodus gressibilis GRESSIBILE dat etiam si solidus quoque est;
 *     aqua sine gressibili AQUAM; solidum solum SOLIDUM.
 *   - Per cellam triangulum summum ad centrum cellae vincit; altitudine
 *     pari superficies non gressibilis vincit.
 *   - Triangula verticalia (parietes rupium) nihil tegunt: rupes est
 *     saltus altitudinis inter cellas vicinas.
 *   - Gradus: corpus ab altitudine ad altitudinem transit si
 *     differentia non excedit ASCENSUS_MAXIMUS + CLIVUS_MAXIMUS *
 *     distantia. Scalae (gradus dimidiae unitatis) transeunt, rupes
 *     (IV unitates) non.
 */

#ifndef MUNDUS_SOLUM_H
#define MUNDUS_SOLUM_H

/* <aedilis corpus="lib/mundus_solum.c"/> */

#include "latina.h"
#include "piscina.h"
#include "statua.h"

#define MUNDUS_CELLAE_PER_UNITATEM  IV
/* ascensus per unitatem itineris */
#define MUNDUS_CLIVUS_MAXIMUS       1.5f
/* gradus unus (scalae) quem corpus sine itinere superat */
#define MUNDUS_ASCENSUS_MAXIMUS     0.75f
/* latus tabulae maximum (cellae); locus maior recusatur */
#define MUNDUS_SOLI_LATUS_MAXIMUM   4096

nomen enumeratio {
    MUNDUS_SOLUM_NIHIL = ZEPHYRUM,   /* extra locum aut vacuum */
    MUNDUS_SOLUM_GRESSIBILE,
    MUNDUS_SOLUM_AQUA,
    MUNDUS_SOLUM_SOLIDUM
} MundusSoliGenus;

nomen structura {
    f32  origo_x;       /* angulus cellae (0,0) in mundo */
    f32  origo_z;
    i32  latitudo;      /* cellae secundum x */
    i32  altitudo;      /* cellae secundum z */
     i8* genera;        /* MundusSoliGenus per cellam, ordo z primus */
    f32* altitudines;   /* y superficiei summae per cellam */
    /* AQUA NATABILIS (NIHIL = aqua murus est, ut in locis manu
     * factis): y FUNDI per cellam. Cella AQUA tunc superficiem in
     * 'altitudines' et fundum hic habet; cella gressibilis sub
     * 'aquae_altitudo' vadum est (corpus in fundo ambulat). */
    f32* fundi;
    f32  aquae_altitudo; /* superficies aquae tabulae totius; valet
                          * solum si fundi adsunt */
    /* SCANDIBILIA (NIHIL = nihil scanditur): per cellam non nullum
     * si superficies eius petra est quam corpus scandere potest
     * (mundus_solum_murus). Qui tabulam struit ea implet */
     i8* scandibilia;
    /* TEGMINA (NIHIL = nulla): lamina altera super cellam (subgrunda,
     * arcus): y eius, aut MUNDUS_TEGMEN_NULLUM. Sine corpore noto
     * tabula ut sine tegminibus respondet. mundus_gradi copiam
     * tabulae cum PEDIBUS corporis format: tegmen quod non altius
     * est quam pedes + limen solum eius est, aliud praeteritur */
     f32* tegmina;
     b32  pedes_noti;
     f32  pedes;
     f32  limen;
} MundusSolum;

#define MUNDUS_TEGMEN_NULLUM   -1.0e9f
/* limen corporis cadentis: subgrunda paulo supra pedes non tollit */
#define MUNDUS_TEGMINIS_LIMEN  0.15f

/*
 * mundus_solum_corporis - tabula ut corpus pedibus in altitudine y eam
 * sentit (copia levis: tabulae ipsae communes)
 *
 * @limen: quanto altius quam pedes tegmen adhuc solum est
 *         (in solo MUNDUS_ASCENSUS_MAXIMUS)
 */
MundusSolum
mundus_solum_corporis (
    constans MundusSolum* s,
                     f32  y,
                     f32  limen);

/* aqua minus profunda quam hoc VADUM est: qui tabulam cum fundis
 * implet cellam talem GRESSIBILEM facit, altitudine fundi */
#define MUNDUS_VADUM  0.9f

/*
 * mundus_solum_struere - tabulam ex loco struere
 *
 * @locus: statua finita (statua_finire)
 *
 * Statua sine nodis signatis: tabula vacua (latitudo et altitudo 0),
 * omnia NIHIL.
 *
 * Redde: NIHIL si argumenta NIHIL, locus nimis magnus aut piscina
 * deficit
 */
MundusSolum*
mundus_solum_struere (
    constans Statua* locus,
            Piscina* piscina);

/* tegmen super (x, z), etiam sine corpore noto. FALSUM: nullum */
b32
mundus_solum_lamina (
    constans MundusSolum* s,
                     f32  x,
                     f32  z,
                     f32* y);

/* genus cellae in qua (x, z) iacet; extra tabulam NIHIL */
MundusSoliGenus
mundus_solum_genus (
    constans MundusSolum* s,
                     f32  x,
                     f32  z);

/*
 * mundus_solum_altitudo - altitudo soli sub (x, z)
 *
 * Inter centra cellarum interpolatur, sed solum per cellas quas
 * gradus unus iungit: scalae clivus fiunt, margo rupis non descendit.
 *
 * Redde: FALSUM si (x, z) non gressibile (*y non scribitur)
 */
b32
mundus_solum_altitudo (
    constans MundusSolum* s,
                     f32  x,
                     f32  z,
                     f32* y);

/*
 * mundus_solum_summum - altitudo superficiei summae cellae in (x, z),
 * cuiusvis generis (solum, aqua, solidum), sine interpolatione
 *
 * Redde: FALSUM (*y non scribitur) si s aut y NIHIL, (x, z) extra
 * tabulam, aut cella NIHIL
 */
b32
mundus_solum_summum (
    constans MundusSolum* s,
                     f32  x,
                     f32  z,
                     f32* y);

/*
 * mundus_solum_patet - corpus radii dati IN AERE, pedibus in
 * altitudine y, locum (x, z) occupare potest?
 *
 * Omnis cella vestigii (ut mundus_solum_stare: a centro cellae;
 * cella centri quoque) aut gressibilis est nec altior quam y +
 * MUNDUS_ASCENSUS_MAXIMUS, aut SOLIDA cuius summum non altius quam
 * y + MUNDUS_SOLIDI_MARGO (saxum sub pedibus: transilitur, et in eo
 * stari potest). Cellae humiliores non obstant: corpus super marginem
 * rupis pendere potest. Vacuum obstat; aqua obstat nisi natabilis
 * est (fundi adsunt): tunc corpus in eam et super eam salire potest.
 */
#define MUNDUS_SOLIDI_MARGO 0.1f
b32
mundus_solum_patet (
    constans MundusSolum* s,
                     f32  x,
                     f32  z,
                     f32  radius,
                     f32  y);

/*
 * mundus_solum_aqua - (x, z) in aqua NATABILI iacet?
 *
 * Redde: VERUM si cella AQUA est et fundi adsunt; tunc *superficies
 * et *fundus scribuntur (utrumque NIHIL esse potest). Aliter FALSUM.
 */
b32
mundus_solum_aqua (
    constans MundusSolum* s,
                     f32  x,
                     f32  z,
                     f32* superficies,
                     f32* fundus);

/*
 * mundus_solum_natandi - corpus radii dati in (x, z) NATARE aut per
 * litus ire potest?
 *
 * Fundi adsunt, et omnis cella vestigii (a centro cellae, ut stare)
 * aut AQUA est aut gressibilis nec altior quam superficies aquae +
 * MUNDUS_ASCENSUS_MAXIMUS (litus humile; ripa alta et solida
 * obstant). Regula gradus NON adhibetur: sic corpus ex aqua in litus
 * exit et ex vado in altum intrat, ubi mundus_solum_stare negat quia
 * vestigium aquam tangit.
 *
 * @aquam_tangit: si non NIHIL, VERUM scribitur si ulla cella vestigii
 *                AQUA est
 */
b32
mundus_solum_natandi (
    constans MundusSolum* s,
                     f32  x,
                     f32  z,
                     f32  radius,
                     b32* aquam_tangit);

/*
 * mundus_solum_stare - corpus radii dati in (x, z) stare potest?
 *
 * Cella centri et omnes cellae quarum centrum intra radium a centro
 * CELLAE illius iacet gressibiles sunt et gradu a centro attinguntur
 * (corpus nec in parietem rupis intrat nec super marginem eius
 * pendet). Vestigium a centro cellae metitur, non a puncto ipso:
 * iudicium intra cellam idem est, ergo corpus secundum parietem
 * rectum sine haesitatione labitur.
 */
b32
mundus_solum_stare (
    constans MundusSolum* s,
                     f32  x,
                     f32  z,
                     f32  radius);

/* ab (x0, z0) ad (x1, z1): in fine stare licet et altitudo gradu
 * attingitur. Initium non gressibile: FALSUM. */
b32
mundus_solum_licet (
    constans MundusSolum* s,
                     f32  x0,
                     f32  z0,
                     f32  x1,
                     f32  z1,
                     f32  radius);

/*
 * mundus_solum_initium - locus initii: centrum cellae medio tabulae
 * proximae ubi corpus stare potest
 *
 * Redde: FALSUM si nulla talis cella
 */
b32
mundus_solum_initium (
    constans MundusSolum* s,
                     f32  radius,
                     f32* x,
                     f32* z);

/* quam longe mundus_solum_proximum quaerit */
#define MUNDUS_SOLUM_PROXIMUM  32.0f

/*
 * mundus_solum_proximum - locus proximus ubi corpus stare potest, ubi
 * spatium circum patet ET unde ambulando octo unitates exitur (non
 * rima inter rupes)
 *
 * (x, z) ipse primus temptatur. Si intra MUNDUS_SOLUM_PROXIMUM nullus
 * talis: proximus unde saltem exitur, deinde proximus ubi omnino
 * stari potest (cella clausa).
 *
 * Redde: FALSUM si nusquam stari potest; x et z tunc non mutantur
 */
b32
mundus_solum_proximum (
    constans MundusSolum* s,
                     f32  radius,
                     f32* x,
                     f32* z);

/*
 * mundus_solum_attingere - cellae quas corpus ab (x, z) ambulando
 * attingit
 *
 * Per cellas vicinas (IV directiones) it, quaque transitione inter
 * centra cellarum per mundus_solum_licet probata. visa[cella] = I
 * ubi attingitur, 0 aliter (ordo idem ac genera).
 *
 * @visa:    latitudo * altitudo octeti, a vocante praebiti
 * @piscina: memoria laboris (acervus cellarum)
 *
 * Redde: numerus cellarum attactarum; 0 si corpus in (x, z) stare
 * non potest, argumenta NIHIL aut memoria deficit (visa tunc tota 0,
 * nisi ipsa NIHIL)
 */
i32
mundus_solum_attingere (
    constans MundusSolum* s,
                     f32  x,
                     f32  z,
                     f32  radius,
                      i8* visa,
                 Piscina* piscina);

/* quam longe ultra radium corporis murus attingitur */
#define MUNDUS_MURI_SPATIUM  0.5f

nomen structura {
    f32 summum;       /* altitudo summi muri (crepidinis supra) */
    f32 normalis_x;   /* a muro ad corpus, longitudo I, in plano x z */
    f32 normalis_z;
    f32 distantia;    /* a centro corporis ad cellam muri proximam */
} MundusMurus;

/*
 * mundus_solum_murus - corpus radii dati in (x, z), pedibus in
 * altitudine y, MURUM SCANDIBILEM attingit?
 *
 * Murus sunt cellae scandibiles quarum altitudo y plus quam
 * MUNDUS_ASCENSUS_MAXIMUS superat et quarum centrum intra radium +
 * MUNDUS_MURI_SPATIUM a centro corporis iacet. Normalis: contra
 * summam directionum ad eas cellas (murus rectus: perpendicularis).
 * Summum: altitudo cellae paulo ultra proximam secundum normalem
 * (crepido supra murum), aut proximae ipsius. MURUS INCLINATUS
 * (facies per cellas plures ascendens): summum est finis ascensus
 * secundum normalem, usque ad IV unitates ultra.
 *
 * @directio_x, @directio_z: quo corpus tendit; murus valet solum si
 *     versus eam iacet (angulus inter directionem et murum minor LX
 *     gradibus). Ambo 0: quivis murus valet.
 *
 * Redde: FALSUM (murus non scribitur) si argumenta NIHIL, tabula
 * sine scandibilibus, aut nullus murus
 */
b32
mundus_solum_murus (
    constans MundusSolum* s,
                     f32  x,
                     f32  z,
                     f32  radius,
                     f32  y,
                     f32  directio_x,
                     f32  directio_z,
             MundusMurus* murus);

#endif /* MUNDUS_SOLUM_H */
