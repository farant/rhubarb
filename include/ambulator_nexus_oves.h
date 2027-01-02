/* ambulator_nexus_oves.h - OVES: greges in terra infinita
 *
 * (project-specs/ambulator-divisio.md: pars ludi ambulatoris). Mores
 * gregum in grex.h; hic solum quae statum ludi tangunt.
 */
#ifndef AMBULATOR_NEXUS_OVES_H
#define AMBULATOR_NEXUS_OVES_H

/* <aedilis corpus="lib/ambulator_nexus_oves.c"/> */

#include "latina.h"
#include "grex.h"
#include "mundus_forma.h"
#include "optiones_ludi.h"
#include "statua.h"
#include "statua_pictura.h"
#include "stereometria.h"
#include "terrenum.h"

structura Cursus;
structura Optiones;

nomen structura {
    s64 oves;  /* I greges ordinarii, II densi (mensura) */
} OptionesOvium;

/* status ovium in ludo; greges NIHIL = nullae */
nomen structura {
                   Grex* greges;
          TerrenumRegio  regio;
        constans Statua* statua;
            MundusForma  forma;
     StereometriaMatrix* matrices;
                    s32  cycli[VI];   /* per GrexStatus */
                    s64  mora;        /* ms ad curam proximam */
                    i32  pictae;      /* quadro ultimo */
                    i32  maximae;
                    b32  plenae;      /* -oves 2: mensura */
} AmbulatorOves;

/* pars optionum; @o nullatur, et quod homo tacet ponitur */
OptionesPars
ambulator_nexus_oves_optiones (
    OptionesOvium* o);

/* statua "sheep" ex volumine et copia gregum. Sine statua: nullae
 * oves (nihil monetur praeter lineam unam) */
vacuum
ambulator_nexus_oves_parare (
                   structura Cursus* cursus,
        constans structura Optiones* optiones,
    constans TerrenumRegio* regio);

/* quoque quadro: greges circa personam, tempus promotum. VERUM si
 * animalia adsunt (quadrum denuo pingendum) */
b32
ambulator_nexus_oves_curare (
    structura Cursus* cursus,
       s64  ms);

/* oves visae ut locatae. Redde: numerus scriptarum */
i32
ambulator_nexus_oves_locare (
          structura Cursus* cursus,
    StatuaLocata* locatae,
             i32  capacitas);

/* mores ex tabula communi mutati: gregibus dantur */
vacuum
ambulator_nexus_oves_mores_ponere (
    structura Cursus* cursus);

/* in fine cursus: quot greges, quot pictae */
vacuum
ambulator_nexus_oves_notare (
    constans structura Cursus* cursus);

#endif /* AMBULATOR_NEXUS_OVES_H */
