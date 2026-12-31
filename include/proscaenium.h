/*
 * proscaenium.h - fenestra, pictrix, moderamen ludi: aperire, claudere
 *
 * Quod ludus quisque eodem ordine facere debet: fenestra, deinde
 * pictrix et pictor statuarum et index scaenae, deinde moderamen; et
 * contrario ordine solvere. NON COMPAGES: ansam, eventus, pictionem et
 * praesentationem ludus ipse tenet, et partes nudae sunt
 * (p.fenestra, p.pictrix ...).
 *
 * TRES GRADUS, separati quia ludus inter eos aliquid facere potest
 * (limen pingere dum mundus paratur). Gradus omissus licet:
 * sine pictrice, sine moderamine.
 *
 * USUS:
 *   Proscaenium p;
 *   memset(&p, 0, sizeof p);
 *   proscaenium_fenestram_aperire(&p, piscina, &configuratio);
 *   proscaenium_pictricem_aperire(&p, piscina, &optiones);
 *   proscaenium_moderamen_aperire(&p, piscina);
 *   ... ansa ludi:
 *       proscaenium_moderamen_colligere(&p);
 *       dum (proscaenium_notitiam_haurire(&p, &notitia)) { ... }
 *   relictae = proscaenium_claudere(&p);
 */

#ifndef PROSCAENIUM_H
#define PROSCAENIUM_H

/* <aedilis corpus="lib/proscaenium.c"/> */

#include "latina.h"
#include "fenestra.h"
#include "moderamen.h"
#include "moderamen_fons.h"
#include "moderamen_frons.h"
#include "moderamen_introitus.h"
#include "pictrix.h"
#include "piscina.h"
#include "statua_locatae.h"
#include "statua_pictrix.h"

/* ubi umbratores versi manent; per arborem, a git neglectum */
#define PROSCAENII_UMBRATORES  "build/umbratores"

/* memset ZEPHYRUM = nihil apertum */
nomen structura {
          Fenestra* fenestra;
           Pictrix* pictrix;     /* NIHIL: machina deest */
     StatuaPictrix* sp;
     StatuaLocatae* index;
         Moderamen  moderamen;
     ModeramenFons* fons;        /* NIHIL: moderamen non auditur */
    ModeramenFrons  frons;
               b32  occulta;     /* fenestra occulta: nemo adest */
               i32  amissio;     /* PictrixAmissio, etiam postquam
                                  * pictrix soluta est */
               s64 fronte;      /* quando ultimum in fronte, ms */
} Proscaenium;

/* quid de progressu ludi homini dicendum sit */
nomen enumeratio {
    PROSCAENIUM_SERVATA_NULLA = ZEPHYRUM,    /* ludus nihil servat */
    PROSCAENIUM_SERVATA_BENE,
    PROSCAENIUM_SERVATA_FRACTA
} ProscaeniumServata;

/* AD PROBATIONES SOLUM, ex ambitu: machina programmata (I); amissio
 * machinae ficta post quadrum N-tum (PictrixOptiones.amissio_ficta).
 * Sic ludus quisque sine optione sua probatur */
#define PROSCAENIUM_AMBITUS_MOLLIS   "PROSCAENIUM_MOLLIS"
#define PROSCAENIUM_AMBITUS_AMISSIO  "PROSCAENIUM_AMISSIO"

nomen structura {
    PictrixOptiones pictrix;
                i32 pictiones;   /* statua_pictrix_creare */
                i32 locatae;     /* statua_locatae_creare */
} ProscaeniumOptiones;

/* FALSUM si fenestra creari non potest */
b32
proscaenium_fenestram_aperire (
                      Proscaenium* p,
                          Piscina* piscina,
    constans FenestraConfiguratio* configuratio);

/* Pictrix, pictor statuarum, index. FALSUM si quid deest; quod
 * creatum est tamen manet (pictrix sine statuis licet) et
 * proscaenium_claudere id solvit */
b32
proscaenium_pictricem_aperire (
                     Proscaenium* p,
                         Piscina* piscina,
    constans ProscaeniumOptiones* optiones);

/* FALSUM: platforma sine fonte aut fons iam apertus (claves manent) */
b32
proscaenium_moderamen_aperire (
    Proscaenium* p,
        Piscina* piscina);

/* moderamina vera legere, semel per gradum; sine fonte nihil */
vacuum
proscaenium_moderamen_colligere (
    Proscaenium* p);

/* notitiam proximam; dum fenestra in fronte non est, tacet
 * (moderamen_frons.h) */
b32
proscaenium_notitiam_haurire (
         Proscaenium* p,
    ModeramenNotitia* notitia);

/* VIGILIA (insomnia.h), per quadrum quodque. Cursus occultus ab
 * apertura ad finem vigilat, ut mensura vera sit. Fenestra visa: dum
 * luditur nec in quiete est, schirmo accenso; minuta statim, a tergo
 * post PROSCAENII_TERGUM dimittitur. @nunc: fenestra_tempus_ms().
 * Redde: gradum (INSOMNIA_*) */
#define PROSCAENII_TERGUM            60000

/* AD COMPARATIONEM, ex ambitu: I - systema ludum sopire potest */
#define PROSCAENIUM_AMBITUS_SOPOR    "PROSCAENIUM_SOPOR"

i32
proscaenium_vigilare (
           Proscaenium* p,
    constans character* ludus,
                   b32  luditur,
                   s64  nunc);

/* regula sola; @tergum: ms ex quo in fronte non est */
i32
proscaenii_vigilia (
    b32 occulta,
    b32 luditur,
    b32 visibilis,
    s64 tergum);

/* fontem solum claudere; notitiae ultimae (omnia soluta) adhuc
 * hauriri possunt */
vacuum
proscaenium_moderamen_claudere (
    Proscaenium* p);

/* pictorem et pictricem solvere, fenestra manente. Redde: res machinae
 * a ludo relictae (0 si omnia soluta) */
i32
proscaenium_pictricem_claudere (
    Proscaenium* p);

/* AMISSIO MACHINAE (pictrix_amissa). Ordo ludi cuiusque:
 *   in ansa, post quadrum:  si (proscaenium_machina_amissa(&p)) frange;
 *   post ansam:             servare UT IN EXITU ORDINARIO, solvere,
 *                           proscaenium_claudere(&p);
 *   in fine:                proscaenium_amissionem_nuntiare(...)
 * Servatur ANTE nuntium: qui programma dum nuntius patet occidit
 * nihil perdit.
 *
 * VERUM si machina amissa est; manet VERUM */
b32
proscaenium_machina_amissa (
    Proscaenium* p);

/* Textus nuntii in metam (NUL terminatus). Redde: longitudinem */
i32
proscaenium_amissionis_textus (
          i32  amissio,
          i32  servata,
    character* meta,
          i32  capacitas);

/* Si machina amissa est: in stderr; si fenestra visa erat, etiam ad
 * PROSCAENIUM_AMISSIONES (sub domo hominis) linea cum tempore et causa
 * additur et nuntius systematis monstratur. Aliter nihil. Redde:
 * VERUM si amissa erat */
#define PROSCAENIUM_AMISSIONES  ".rhubarb/machina_amissa.txt"

b32
proscaenium_amissionem_nuntiare (
    constans Proscaenium* p,
      constans character* ludus,
                     i32  servata);

/* omnia ordine contrario; iterum vocare licet. Redde ut supra */
i32
proscaenium_claudere (
    Proscaenium* p);

#endif /* PROSCAENIUM_H */
