/*
 * genitor_electum.h - configuratio ELECTA genitoris: parametra, semen
 * et dispersiones sub titulo servata, ut plagula STML
 *
 *   <electum titulus="tall pale birch" genitor="betula" semen="12">
 *     <par titulus="altitudo" valor="16" dispersio="2"/>
 *     <par titulus="crassitudo" valor="0.22"/>
 *   </electum>
 *
 * Electum sine dispersionibus REM UNAM exactam nominat (parametra et
 * semen: statua eadem semper). Cum dispersionibus POPULUM nominat:
 * sparsio inde res inter se differentes gignit. Tempus anni electum
 * NON tenet (genitor.h): mundus id dat.
 *
 * Parametrum in plagula absens valorem ordinarium habet (genitor
 * parametrum novum accipere potest sine electis veteribus fractis).
 * Lectio stricta (genitor_lectio.h): ignotum quodque recusatur.
 *
 * Purum: nihil de filis scit (vide genitor_electa.h).
 */
#ifndef GENITOR_ELECTUM_H
#define GENITOR_ELECTUM_H

/* <aedilis corpus="lib/genitor_electum.c"/> */

#include "latina.h"
#include "chorda.h"
#include "piscina.h"
#include "genitor.h"
#include "genitores.h"
#include "genitor_lectio.h"

#define GENITOR_ELECTUM_TITULUS  XLVIII

nomen structura {
           character  titulus[GENITOR_ELECTUM_TITULUS];
    constans Genitor* genitor;
      GenitorPetitio  petitio;   /* tempus anni: aestas semper */
                 f32  dispersiones[GENITOR_PARAMETRA_MAXIMA];
} GenitorElectum;

/* electum ex statu dato componere (titulus truncatur; signa quae
 * attributum STML frangunt in spatia mutantur). @dispersiones NIHIL:
 * nullae. FALSUM si genitor aut petitio NIHIL */
b32
genitor_electum_componere (
             GenitorElectum* e,
         constans character* titulus,
           constans Genitor* g,
    constans GenitorPetitio* petitio,
               constans f32* dispersiones);

/*
 * genitor_electum_legere - plagulam electi legere
 *
 * @genitores: ubi titulus genitoris quaeritur
 * @piscina: pro arbore STML (electum lectum nihil in ea tenet)
 * @causa: GENITOR_LECTIO_CAUSA characteres, aut NIHIL
 *
 * Redde: FALSUM si recusata (causa plena; electum non adhibendum)
 */
b32
genitor_electum_legere (
    constans Genitores* genitores,
                chorda  textus,
               Piscina* piscina,
        GenitorElectum* e,
             character* causa);

/*
 * genitor_electum_scribere - electum ut plagulam scribere (omnia
 * parametra; quod genitor_electum_legere idem reddit)
 *
 * Redde: characteres scripti (sine NUL); 0 si capacitas non sufficit
 * (minus quam (parametra + II) * CXXVIII) aut argumenta NIHIL
 */
i32
genitor_electum_scribere (
    constans GenitorElectum* e,
                  character* textus,
                        i32  capacitas);

#endif /* GENITOR_ELECTUM_H */
