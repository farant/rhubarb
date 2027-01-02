/* probatio_vorago_tempora.c - tempora optima in plagula probationis
 * (numquam in domo lusoris) */

#include "latina.h"
#include "constitutio.h"
#include "credo.h"
#include "filum.h"
#include "ludus_servatus.h"
#include "piscina.h"
#include "vorago_campi.h"
#include "vorago_soni.h"
#include "vorago_tempora.h"
#include <stdio.h>
#include <string.h>

hic_manens constans chorda NULLA = { ZEPHYRUM, NIHIL };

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
    CREDO_VERUM(vorago_tempora_addere(&t, I, 6000u, I,
        NULLA, &servatum));
    CREDO_VERUM(servatum);
    CREDO_FALSUM(vorago_tempora_addere(&t, I, 6000u, II,
        NULLA, &servatum));
    CREDO_FALSUM(vorago_tempora_addere(&t, I, 7000u, III,
        NULLA, &servatum));
    CREDO_VERUM(vorago_tempora_addere(&t, I, 5000u, IV,
        NULLA, &servatum));
    CREDO_VERUM(vorago_tempora_addere(&t, IV, 3000u, V,
        NULLA, &servatum));
    CREDO_VERUM(servatum);
    CREDO_AEQUALIS_I32(t.optima[I], 5000u);

    CREDO_GRADUS("ludus alter plagulam occupatam non tangit");
    CREDO_FALSUM(_aperire(c, &altera, via, &n));
    CREDO_VERUM(n.status == LUDUS_SERVATUS_OCCUPATUS);
    CREDO_VERUM(vorago_tempora_addere(&altera, I, 100u, VI,
        NULLA, &servatum));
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
        VI, NULLA, &servatum));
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
    CREDO_VERUM(vorago_tempora_addere(&t, ZEPHYRUM, 10u, I,
        NULLA, NIHIL));
    CREDO_AEQUALIS_I32(filum_legere_totum(via, c->piscina).mensura,
        XIII);
    _claudere(&t);
}

/* plagula truncata: exemplar eam reddit, laesa iuxta manet */
interior vacuum
_sectio_reditus (
    CredoContextus* c)
{
           VoragoTempora t;
    LudusServatusNotitia n;
           LudusExemplar e;
               character via[DXII];
                  chorda tota;
                  chorda laesa;

    sprintf(via, "%.300s/redde.ludus", credo_area(c));
    CREDO_NECESSE(_aperire(c, &t, via, &n));
    CREDO_VERUM(vorago_tempora_addere(&t, I, 5000u, 1000, NULLA,
        NIHIL));
    _claudere(&t);

    CREDO_GRADUS("sana: nihil offertur");
    CREDO_AEQUALIS_I32(vorago_tempora_exemplar_quaerere(via,
        c->piscina, &e), LUDUS_EXEMPLAR_NULLUM);
    CREDO_AEQUALIS_I32(vorago_tempora_exemplar_condere(via),
        LUDUS_EXEMPLAR_CONDITUM);
    tota          = filum_legere_totum(via, c->piscina);
    tota.mensura  = tota.mensura / II;
    CREDO_NECESSE(filum_scribere(via, tota));
    CREDO_FALSUM(_aperire(c, &t, via, &n));
    CREDO_VERUM(n.status == LUDUS_SERVATUS_LAESUS);
    _claudere(&t);

    CREDO_GRADUS("laesa: exemplar tempora eadem reddit");
    CREDO_NECESSE(vorago_tempora_exemplar_quaerere(via, c->piscina, &e)
        == LUDUS_EXEMPLAR_INVENTUM);
    CREDO_VERUM(e.tempus == (s64)1000);
    CREDO_AEQUALIS_I32(vorago_tempora_restituere(via, &e, c->piscina,
        &laesa), LUDUS_RESTITUTUS);
    CREDO_VERUM(chorda_aequalis(filum_legere_totum(chorda_ut_cstr(laesa,
        c->piscina), c->piscina), tota));
    CREDO_NECESSE(_aperire(c, &t, via, &n));
    CREDO_AEQUALIS_I32(t.optima[I], 5000u);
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
    CREDO_VERUM(vorago_tempora_addere(&t, I, 5000u, I, NULLA, NIHIL));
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
    CREDO_VERUM(vorago_tempora_addere(&t, I, 9000u, III, NULLA, NIHIL));
    _claudere(&t);
}

interior chorda
_acta (
    CredoContextus* c,
               i32  gradus,
               i32  linearum)
{
     character* textus = (character*)piscina_allocare(c->piscina,
         CXXVIII + linearum * XII);
           i32 n = (i32)sprintf(textus, "# umbra 1 x %u abc\n",
               gradus);
           i32 k;

    per (k = ZEPHYRUM; k < linearum; k++)
    {
        n += (i32)sprintf(textus + n, "1 %d -%d\n",
            (integer)(k % C), (integer)(k % XC));
    }
    redde chorda_ex_literis(textus, c->piscina);
}

/* acta umbrae cum tempore servantur: cursus brevissimus manet */
interior vacuum
_sectio_actorum (
    CredoContextus* c)
{
           VoragoTempora t;
    LudusServatusNotitia n;
               character via[DXII];
                  chorda magna   = _acta(c, 5000u, 40000u);
                  chorda melior  = _acta(c, 4000u, III);

    sprintf(via, "%.300s/acta.ludus", credo_area(c));
    CREDO_GRADUS("acta longa integra redeunt");
    CREDO_NECESSE(_aperire(c, &t, via, &n));
    CREDO_VERUM(t.umbra);
    CREDO_AEQUALIS_I32(t.acta[I].mensura, ZEPHYRUM);
    CREDO_VERUM(vorago_tempora_addere(&t, I, 5000u, I, magna, NIHIL));
    CREDO_FALSUM(vorago_tempora_addere(&t, I, 6000u, II,
        _acta(c, 6000u, II), NIHIL));
    CREDO_VERUM(vorago_tempora_umbram_ponere(&t, FALSUM, III));
    CREDO_AEQUALIS_I32(t.sonus, II);
    CREDO_VERUM(vorago_tempora_sonum_ponere(&t, ZEPHYRUM, III));
    _claudere(&t);
    CREDO_NECESSE(_aperire(c, &t, via, &n));
    CREDO_VERUM(chorda_aequalis(t.acta[I], magna));
    CREDO_AEQUALIS_I32(t.actorum_gradus[I], 5000u);
    CREDO_FALSUM(t.umbra);
    CREDO_AEQUALIS_I32(t.sonus, ZEPHYRUM);

    CREDO_GRADUS("cursus melior acta mutat; sine actis priora manent");
    CREDO_VERUM(vorago_tempora_addere(&t, I, 4000u, IV, melior,
        NIHIL));
    CREDO_VERUM(vorago_tempora_addere(&t, I, 3000u, V, NULLA, NIHIL));
    CREDO_VERUM(vorago_tempora_umbram_ponere(&t, VERUM, VI));
    CREDO_VERUM(vorago_tempora_sonum_ponere(&t, III, VI));
    _claudere(&t);
    CREDO_NECESSE(_aperire(c, &t, via, &n));
    CREDO_VERUM(chorda_aequalis(t.acta[I], melior));
    CREDO_AEQUALIS_I32(t.optima[I], 3000u);
    CREDO_VERUM(t.umbra);
    CREDO_AEQUALIS_I32(t.sonus, III);

    CREDO_GRADUS("aliena abiecta cursui proximo cedunt, etiam lento");
    vorago_tempora_acta_abicere(&t, I);
    CREDO_FALSUM(vorago_tempora_addere(&t, I, 5000u, VII, magna,
        NIHIL));
    _claudere(&t);
    CREDO_NECESSE(_aperire(c, &t, via, &n));
    CREDO_VERUM(chorda_aequalis(t.acta[I], magna));
    CREDO_AEQUALIS_I32(t.optima[I], 3000u);
    _claudere(&t);

    CREDO_GRADUS("sine plagula: in memoria");
    vorago_tempora_vacare(&t, c->piscina);
    CREDO_VERUM(vorago_tempora_addere(&t, II, 4000u, I, melior,
        NIHIL));
    CREDO_VERUM(chorda_aequalis(t.acta[II], melior));
    CREDO_VERUM(vorago_tempora_umbram_ponere(&t, FALSUM, II));
    CREDO_FALSUM(t.umbra);
    CREDO_AEQUALIS_I32(t.sonus, VORAGO_SONI_ORDINARIUM);
    CREDO_VERUM(vorago_tempora_sonum_ponere(&t, I, II));
    CREDO_AEQUALIS_I32(t.sonus, I);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "circuitus", _sectio_circuitus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "campus mutatus", _sectio_campi_mutati, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "acta umbrae", _sectio_actorum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "damnum", _sectio_damni, NIHIL, NIHIL, NIHIL, NIHIL },
    { "reditus", _sectio_reditus, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("vorago_tempora", SECTIONES);
}
