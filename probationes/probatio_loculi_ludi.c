/* probatio_loculi_ludi.c - loculi: lineae, vacatio bis petita */
#include "latina.h"
#include "chorda.h"
#include "constitutio.h"
#include "credo.h"
#include "filum.h"
#include "loculi_ludi.h"
#include "piscina.h"
#include <stdio.h>
#include <string.h>

hic_manens constans LudusServatusForma FORMA = { "proba", I, NIHIL };

hic_manens constans ConstitutioDeclaratio VALORES[] = {
    { "ludus.nummi", CONSTITUTIO_NUMERUS, "0", NIHIL, NIHIL, NIHIL,
      NIHIL, NIHIL, NIHIL, I, VERUM }
};

interior LudusServatus*
_aperire (
        LoculiLudi* l,
               i32  k,
    CredoContextus* c)
{
             Constitutio* t = constitutio_creare(c->piscina);
    LudusServatusNotitia  n;
               character  via[LOCULI_LUDI_VIA];

    CREDO_VERUM(constitutio_modulum_instituere(t, "ludus", I, NIHIL));
    CREDO_VERUM(constitutio_valores_declarare(t, "ludus", VALORES, I,
        NIHIL));
    redde ludus_servatus_aperire(loculi_ludi_via(l, k, via), &FORMA, t,
        c->piscina, &n);
}

interior vacuum
_servare (
         LudusServatus* s,
    constans character* summa,
               Piscina* piscina)
{
    LudusServatusIndex index;

    memset(&index, ZEPHYRUM, magnitudo(index));
    index.campus    = chorda_ex_literis("", piscina);
    index.sigillum  = index.campus;
    index.summa     = chorda_ex_literis(summa, piscina);
    index.tempus    = 1000;
    CREDO_VERUM(ludus_servatus_committere(s,
        ludus_servatus_gregem_incipere(s, "", 1000, piscina), &index,
        NIHIL));
}

interior constans character*
_linea (
    LoculiLudi* l,
     IndexLudi* p,
           i32  k)
{
    index_ludi_incipere(p, "", ZEPHYRUM);
    loculi_ludi_lineas_addere(l, p, X);
    CREDO_AEQUALIS_I32(p->numerus, l->numerus);
    CREDO_AEQUALIS_I32(p->lineae[k].iussum, X + k);
    redde p->lineae[k].textus;
}

interior vacuum
_sectio_loculi (
    CredoContextus* c)
{
        LoculiLudi  l;
         IndexLudi  p;
     LudusServatus* s;
         character  sedes[DXII];
         character  via[LOCULI_LUDI_VIA + XX];

    sprintf(sedes, "%.300s/servata", credo_area(c));
    CREDO_FALSUM(loculi_ludi_initiare(&l, sedes, &FORMA, ZEPHYRUM));
    CREDO_FALSUM(loculi_ludi_initiare(&l, sedes, &FORMA, X));
    loculi_ludi_claudere(&l);
    CREDO_VERUM(loculi_ludi_initiare(&l, sedes, &FORMA, III));
    CREDO_GRADUS("inspectio nihil creat");
    CREDO_FALSUM(filum_directorium_existit(sedes));
    CREDO_VERUM(strcmp(_linea(&l, &p, II), "3  New game") == ZEPHYRUM);
    CREDO_VERUM(loculi_ludi_licet(&l, II));
    CREDO_FALSUM(loculi_ludi_licet(&l, III));

    s = _aperire(&l, I, c);
    CREDO_NECESSE_NON_NIHIL(s);
    _servare(s, "Round 4", c->piscina);
    loculi_ludi_inspicere(&l);
    CREDO_GRADUS("apertus: occupatus, vacari non potest");
    CREDO_AEQUALIS_I32(l.notitiae[I].status, LUDUS_SERVATUS_OCCUPATUS);
    CREDO_FALSUM(loculi_ludi_licet(&l, I));
    CREDO_FALSUM(loculi_ludi_vacare(&l, I));
    CREDO_FALSUM(loculi_ludi_vacare(&l, I));
    ludus_servatus_claudere(s);
    loculi_ludi_inspicere(&l);
    CREDO_VERUM(strcmp(_linea(&l, &p, I), "2  Round 4") == ZEPHYRUM);

    CREDO_GRADUS("vacatio bis petenda, alius loculus eam tollit");
    CREDO_FALSUM(loculi_ludi_vacare(&l, I));
    CREDO_VERUM(strstr(_linea(&l, &p, I), "Empty") != NIHIL);
    CREDO_FALSUM(loculi_ludi_vacare(&l, ZEPHYRUM));
    CREDO_FALSUM(loculi_ludi_vacare(&l, I));
    CREDO_VERUM(loculi_ludi_vacare(&l, I));
    CREDO_AEQUALIS_I32(l.notitiae[I].status, LUDUS_SERVATUS_VACUUS);
    CREDO_GRADUS("plagula vetus manet");
    (vacuum)loculi_ludi_via(&l, I, via);
    strcat(via, ".prior-1");
    CREDO_VERUM(filum_existit(via));

    CREDO_GRADUS("plagula laesa dicitur, aperiri non licet");
    CREDO_VERUM(filum_scribere_literis(loculi_ludi_via(&l, ZEPHYRUM,
        via), "non volumen"));
    loculi_ludi_inspicere(&l);
    CREDO_FALSUM(loculi_ludi_licet(&l, ZEPHYRUM));
    loculi_ludi_claudere(&l);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "loculi", _sectio_loculi, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("loculi_ludi", SECTIONES);
}
