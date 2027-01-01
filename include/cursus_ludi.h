/* cursus_ludi.h - CURSUS LUDI: optiones fenestrae et probationis quae
 * omni ludo communes sunt, et quod ex eis sequitur
 *
 * HOMONE LUDIT? Cursus occultus, fixus, numeratus aut ex actis
 * iteratus probatio est: servata, mores et sonum hominis non tangit
 * (cursus_ludi_homo). Ludus quisque hanc regulam solam rogat.
 *
 * NON COMPAGES: ansam et picturam ludus ipse tenet; hic solum quod
 * ludus quisque eisdem verbis scriberet.
 *
 * USUS:
 *   cursus_ludi_initiare(&c, "tiro");
 *   partes[0] = cursus_ludi_pars(&c);
 *   optiones_ludi_legere(partes, n, argc, argv, &causa);
 *   cursus_ludi_horologium(&c, XVI, &tempus, &captura);
 *   cursus_ludi_fenestram_aperire(&c, "Tiro", 8192, 256, piscina,
 *       &proscaenium);
 */

#ifndef CURSUS_LUDI_H
#define CURSUS_LUDI_H

/* <aedilis corpus="lib/cursus_ludi.c"/> */

#include "latina.h"
#include "captura.h"
#include "horologium_ludi.h"
#include "optiones_ludi.h"
#include "piscina.h"
#include "proscaenium.h"
#include "tabula_pixelorum.h"

#define CURSUS_LUDI_VIA  1024u

nomen structura {
     constans character* ludus;         /* "tiro": litterae staticae */
                    b32  occulta;       /* nemo spectat */
                    b32  fixus;         /* eadem quadra bis */
                    s32  quadra;        /* 0: sine fine */
     constans character* capturae;      /* "30,60"; fixum solum */
     constans character* basis;         /* "": build/<ludus>/quadrum */
     constans character* acta;          /* iteranda; "": nulla */
     constans character* inscribe;
     constans character* domus;         /* "": domus hominis */
         OptionumSeries  electiones;    /* lineae indicum premendae */
                    i32  latera[II];    /* fenestrae */
              character  via_basis[CURSUS_LUDI_VIA];
} CursusLudi;

vacuum
cursus_ludi_initiare (
            CursusLudi* c,
    constans character* ludus);

/* pars optionum "Window and tests" */
OptionesPars
cursus_ludi_pars (
    CursusLudi* c);

/* FALSUM: probatio. Servata, mores, sonus hominis tunc non tanguntur */
b32
cursus_ludi_homo (
    constans CursusLudi* c);

/* ubi servata et mores iaceant: "<domus>/.rhubarb/@pars" cum homo
 * ludit, "<-domus>/@pars" si data est (probatio quoque). FALSUM et
 * "": nihil servandum est */
b32
cursus_ludi_domus (
     constans CursusLudi* c,
      constans character* pars,
               character  via[CURSUS_LUDI_VIA]);

/* horologium verum (@mora ms inter quadra) aut fixum, et capturae cum
 * directorio earum. FALSUM: -capturae prava aut sine -fixus */
b32
cursus_ludi_horologium (
    CursusLudi* c,
           s64  mora,
HorologiumLudi* tempus,
       Captura* captura);

/* fenestra (visa nisi occulta), pictrix, moderamen. @pictiones,
 * @locatae: vide ProscaeniumOptiones. FALSUM: quod apertum est
 * proscaenium_claudere solvit. Moderamen deesse licet */
b32
cursus_ludi_fenestram_aperire (
     constans CursusLudi* c,
      constans character* titulus,
                     i32  pictiones,
                     i32  locatae,
                 Piscina* piscina,
             Proscaenium* p);

/* punctum muris (ex eventu) in pixela @tabulae quam
 * pictrix_tabulam_pingere pingit; extra eam negativa aut nimia. FALSUM:
 * fenestra minuta */
b32
cursus_ludi_punctum_tabulae (
                 Proscaenium* p,
    constans TabulaPixelorum* tabula,
                         s32  x,
                         s32  y,
                         s32* tabulae_x,
                         s32* tabulae_y);

#endif /* CURSUS_LUDI_H */
