/* probatio_vorago_tempora.c - tempora optima in plagula probationis
 * (numquam in domo lusoris) */

#include "latina.h"
#include "constitutio.h"
#include "credo.h"
#include "filum.h"
#include "ludus_servatus.h"
#include "piscina.h"
#include "vorago_campi.h"
#include "vorago_tempora.h"
#include <stdio.h>
#include <string.h>

interior b32
_aperire (
          CredoContextus* c,
           VoragoTempora* t,
      constans character* via,
    LudusServatusNotitia* notitia)
{
    Constitutio* tabula = constitutio_creare(c->piscina);

    CREDO_NECESSE(tabula && vorago_tempora_declarare(tabula, NIHIL));
    redde vorago_tempora_aperire(t, via, tabula, c->piscina, notitia);
}

interior vacuum
_claudere (
    VoragoTempora* t)
{
    vorago_tempora_claudere(t);
    si (t->tabula)
    {
        constitutio_destruere(t->tabula);
        t->tabula = NIHIL;
    }
}

interior vacuum
_sectio_circuitus (
    CredoContextus* c)
{
           VoragoTempora t;
           VoragoTempora altera;
    LudusServatusNotitia n;
               character via[DXII];
                     b32 servatum;

    sprintf(via, "%.300s/tempora.ludus", credo_area(c));
    CREDO_GRADUS("plagula nova: nullum tempus");
    CREDO_NECESSE(_aperire(c, &t, via, &n));
    CREDO_VERUM(n.status == LUDUS_SERVATUS_VACUUS);
    CREDO_AEQUALIS_I32(t.optima[ZEPHYRUM], ZEPHYRUM);

    CREDO_GRADUS("solum melius optimum mutat");
    CREDO_VERUM(vorago_tempora_addere(&t, I, 6000u, I, &servatum));
    CREDO_VERUM(servatum);
    CREDO_FALSUM(vorago_tempora_addere(&t, I, 6000u, II, &servatum));
    CREDO_FALSUM(vorago_tempora_addere(&t, I, 7000u, III, &servatum));
    CREDO_VERUM(vorago_tempora_addere(&t, I, 5000u, IV, &servatum));
    CREDO_VERUM(vorago_tempora_addere(&t, IV, 3000u, V, &servatum));
    CREDO_VERUM(servatum);
    CREDO_AEQUALIS_I32(t.optima[I], 5000u);

    CREDO_GRADUS("ludus alter plagulam occupatam non tangit");
    CREDO_FALSUM(_aperire(c, &altera, via, &n));
    CREDO_VERUM(n.status == LUDUS_SERVATUS_OCCUPATUS);
    CREDO_VERUM(vorago_tempora_addere(&altera, I, 100u, VI, &servatum));
    CREDO_VERUM(servatum);
    CREDO_AEQUALIS_I32(altera.optima[I], 100u);
    _claudere(&altera);
    _claudere(&t);

    CREDO_GRADUS("iterum aperta eadem tenet");
    CREDO_NECESSE(_aperire(c, &t, via, &n));
    CREDO_VERUM(n.status == LUDUS_SERVATUS_BONUS);
    CREDO_AEQUALIS_I32(t.optima[ZEPHYRUM], ZEPHYRUM);
    CREDO_AEQUALIS_I32(t.optima[I], 5000u);
    CREDO_AEQUALIS_I32(t.victoriae[I], IV);
    CREDO_AEQUALIS_I32(t.optima[IV], 3000u);

    CREDO_GRADUS("campus extra seriem ignoratur");
    CREDO_FALSUM(vorago_tempora_addere(&t, vorago_campi_numerus(), I,
        VI, &servatum));
    _claudere(&t);
    _claudere(&t);
}

interior vacuum
_sectio_damni (
    CredoContextus* c)
{
           VoragoTempora t;
    LudusServatusNotitia n;
               character via[DXII];

    CREDO_GRADUS("plagula laesa manet ut est; luditur sine ea");
    sprintf(via, "%.300s/laesa.ludus", credo_area(c));
    CREDO_NECESSE(filum_scribere_literis(via, "non est ludus"));
    CREDO_FALSUM(_aperire(c, &t, via, &n));
    CREDO_VERUM(vorago_tempora_addere(&t, ZEPHYRUM, 10u, I, NIHIL));
    CREDO_AEQUALIS_I32(filum_legere_totum(via, c->piscina).mensura,
        XIII);
    _claudere(&t);
}

/* tempus sub campo alio factum optimum non est, victoriae manent */
interior vacuum
_sectio_campi_mutati (
    CredoContextus* c)
{
           VoragoTempora  t;
    LudusServatusNotitia  n;
      LudusServatusIndex  index;
         ConstitutioGrex* grex;
               character  via[DXII];
                  chorda  id = chorda_ex_literis("progressus:pomarium",
                      c->piscina);

    sprintf(via, "%.300s/mutatus.ludus", credo_area(c));
    CREDO_NECESSE(_aperire(c, &t, via, &n));
    CREDO_VERUM(vorago_tempora_addere(&t, I, 5000u, I, NIHIL));
    grex = ludus_servatus_gregem_incipere(t.s, "", II, c->piscina);
    constitutio_grex_campum_ponere(grex, id, "sigillum",
        constitutio_valor_crudus(chorda_ex_literis("aliud",
        c->piscina)));
    index.campus    = id;
    index.sigillum  = id;
    index.summa     = id;
    index.tempus    = II;
    CREDO_VERUM(ludus_servatus_committere(t.s, grex, &index, NIHIL));
    _claudere(&t);
    CREDO_NECESSE(_aperire(c, &t, via, &n));
    CREDO_AEQUALIS_I32(t.optima[I], ZEPHYRUM);
    CREDO_AEQUALIS_I32(t.victoriae[I], I);
    CREDO_VERUM(vorago_tempora_addere(&t, I, 9000u, III, NIHIL));
    _claudere(&t);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "circuitus", _sectio_circuitus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "campus mutatus", _sectio_campi_mutati, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "damnum", _sectio_damni, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("vorago_tempora", SECTIONES);
}
