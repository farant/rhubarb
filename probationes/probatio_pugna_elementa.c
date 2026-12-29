/* probatio_pugna_elementa.c - frigus tardat, sistit, frangitur,
 * vicinos tangit; maculae in solo iacent et abeunt */

#include "latina.h"
#include "credo.h"
#include "pugna_elementa.h"
#include "pugna_mores.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

nomen structura {
              Pugna p;
         PugnaMores m;
      PugnaElementa e;
                i32 numeri[PUGNA_ELEMENTA_EVENTUS_MACULA + I];
} Ludus;

interior vacuum
_incipere (
    Ludus* l)
{
    memset(l, ZEPHYRUM, magnitudo(*l));
    l->m = pugna_mores_ordinarii();
    pugna_incipere(&l->p, &l->m, 30.0f, 30.0f, I, VII);
    l->p.sine_undis = VERUM;
    pugna_elementa_incipere(&l->e);
}

interior i32
_limacem (
    Ludus* l,
      f32  x,
      f32  z)
{
    i32 k = pugna_creaturam_addere(&l->p, &l->m, PUGNA_LIMAX, 1.0f, x,
        z);

    l->p.creaturae[k].vita    = C;
    l->p.creaturae[k].dormit  = VERUM;
    redde k;
}

interior vacuum
_gradus (
    Ludus* l,
      i32  numerus)
{
    PugnaVoluntas quies[PUGNA_ATHLETAE];
              i32 k;
              i32 j;

    memset(quies, ZEPHYRUM, magnitudo(quies));
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        pugna_gradi(&l->p, &l->m, quies, PUGNA_DT);
        pugna_elementa_gradi(&l->e, &l->p, &l->m, PUGNA_DT);
        per (j = ZEPHYRUM; j < l->e.eventuum; j++)
        {
            l->numeri[l->e.eventus[j].genus]++;
        }
        pugna_elementa_eventus_vacare(&l->e);
    }
}

interior vacuum
_sectio_onus (
    CredoContextus* c)
{
    Ludus l;
      i32 k;
      f32 tempus;

    (vacuum)c;
    _incipere(&l);
    k = _limacem(&l, 5.0f, 5.0f);
    CREDO_GRADUS("onus tardat et abit");
    CREDO_VERUM(pugna_elementa_tangere(&l.e, &l.p,
        PUGNA_ELEMENTUM_FRIGUS, k, 0.5f));
    _gradus(&l, I);
    CREDO_VERUM(l.p.creaturae[k].tarditas > 0.3f);
    CREDO_VERUM(l.p.creaturae[k].tarditas < 0.4f);
    tempus = l.p.creaturae[k].tempus;
    _gradus(&l, X);
    CREDO_VERUM(l.p.creaturae[k].tempus - tempus
        < 7.5f * PUGNA_DT);
    _gradus(&l, 200u);
    CREDO_VERUM(!(l.p.creaturae[k].tarditas > 0.0f));
    CREDO_AEQUALIS_I32(l.numeri[PUGNA_ELEMENTA_EVENTUS_RIGET],
        ZEPHYRUM);

    CREDO_GRADUS("quod non adest non tangitur");
    CREDO_FALSUM(pugna_elementa_tangere(&l.e, &l.p,
        PUGNA_ELEMENTUM_FRIGUS, k + I,
        1.0f));
    CREDO_FALSUM(pugna_elementa_tangere(&l.e, &l.p,
        PUGNA_ELEMENTUM_FRIGUS,
        PUGNA_CREATURAE, 1.0f));
}

interior vacuum
_sectio_rigor (
    CredoContextus* c)
{
    Ludus l;
      i32 k;
      f32 tempus;
      i32 pleni =
          (i32)(pugna_elementa_forma(PUGNA_ELEMENTUM_FRIGUS)->rigor
          / PUGNA_DT);

    (vacuum)c;
    _incipere(&l);
    k = _limacem(&l, 5.0f, 5.0f);
    (vacuum)pugna_elementa_tangere(&l.e, &l.p, PUGNA_ELEMENTUM_FRIGUS,
        k, 0.6f);
    (vacuum)pugna_elementa_tangere(&l.e, &l.p, PUGNA_ELEMENTUM_FRIGUS,
        k, 0.6f);
    _gradus(&l, I);
    CREDO_GRADUS("onus plenum sistit");
    CREDO_VERUM(pugna_elementa_riget(&l.e, &l.p, k));
    CREDO_AEQUALIS_I32(l.numeri[PUGNA_ELEMENTA_EVENTUS_RIGET], I);
    tempus = l.p.creaturae[k].tempus;
    _gradus(&l, XXX);
    CREDO_VERUM(!(l.p.creaturae[k].tempus > tempus));

    CREDO_GRADUS("sponte solvitur, tum paulisper immunis");
    _gradus(&l, pleni - XXV);
    CREDO_FALSUM(pugna_elementa_riget(&l.e, &l.p, k));
    CREDO_AEQUALIS_I32(l.numeri[PUGNA_ELEMENTA_EVENTUS_SOLVITUR], I);
    CREDO_AEQUALIS_I32(l.numeri[PUGNA_ELEMENTA_EVENTUS_FRANGITUR],
        ZEPHYRUM);
    CREDO_FALSUM(pugna_elementa_tangere(&l.e, &l.p,
        PUGNA_ELEMENTUM_FRIGUS, k,
        1.0f));
    _gradus(&l, LXX);
    CREDO_VERUM(pugna_elementa_tangere(&l.e, &l.p,
        PUGNA_ELEMENTUM_FRIGUS, k,
        1.0f));

    CREDO_GRADUS("in aere non riget, in solo demum");
    l.p.creaturae[k].y = 3.0f;
    _gradus(&l, I);
    CREDO_FALSUM(pugna_elementa_riget(&l.e, &l.p, k));
    _gradus(&l, 120u);
    CREDO_AEQUALIS_I32(l.numeri[PUGNA_ELEMENTA_EVENTUS_RIGET], II);
}

interior vacuum
_sectio_fractura (
    CredoContextus* c)
{
    constans PugnaElementumForma* f =
        pugna_elementa_forma(PUGNA_ELEMENTUM_FRIGUS);
                           Ludus l;
                             i32 prima;
                             i32 vicina;
                             i32 procul;
                             i32 k;

    (vacuum)c;
    _incipere(&l);
    prima   = _limacem(&l, 5.0f, 5.0f);
    vicina  = _limacem(&l, 6.5f, 5.0f);
    procul  = _limacem(&l, -8.0f, 5.0f);
    (vacuum)pugna_elementa_tangere(&l.e, &l.p, PUGNA_ELEMENTUM_FRIGUS,
        prima, 1.0f);
    _gradus(&l, I);
    CREDO_GRADUS("ictus rigentem frangit: damnum, onus vicinis");
    CREDO_VERUM(pugna_creaturam_percutere(&l.p, &l.m, prima, I, 1.0f,
        0.0f, 2.0f));
    _gradus(&l, I);
    CREDO_AEQUALIS_I32(l.numeri[PUGNA_ELEMENTA_EVENTUS_FRANGITUR], I);
    CREDO_AEQUALIS_S32(l.p.creaturae[prima].vita, (s32)C - (s32)I
        - f->fracturae_damnum);
    CREDO_FALSUM(pugna_elementa_riget(&l.e, &l.p, prima));
    CREDO_VERUM(pugna_elementa_onus(&l.e, &l.p, PUGNA_ELEMENTUM_FRIGUS,
        vicina)
        > f->contagii_vis - 0.05f);
    CREDO_VERUM(!(pugna_elementa_onus(&l.e, &l.p,
        PUGNA_ELEMENTUM_FRIGUS, procul)
        > 0.0f));

    CREDO_GRADUS("ictus mortifer quoque frangit, semel");
    (vacuum)pugna_elementa_tangere(&l.e, &l.p, PUGNA_ELEMENTUM_FRIGUS,
        vicina, 1.0f);
    _gradus(&l, I);
    CREDO_VERUM(pugna_elementa_riget(&l.e, &l.p, vicina));
    (vacuum)pugna_creaturam_percutere(&l.p, &l.m, vicina, (s32)C, 1.0f,
        0.0f, 2.0f);
    _gradus(&l, III);
    CREDO_AEQUALIS_I32(l.numeri[PUGNA_ELEMENTA_EVENTUS_FRANGITUR], II);

    CREDO_GRADUS("mortua mori pergit");
    per (k = ZEPHYRUM; k < 120u; k++)
    {
        _gradus(&l, I);
    }
    CREDO_VERUM(!l.p.creaturae[vicina].adest
        || l.p.creaturae[vicina].vita > ZEPHYRUM);

    CREDO_GRADUS("aliena onus fert, non riget");
    l.p.creaturae[procul].aliena = VERUM;
    (vacuum)pugna_elementa_tangere(&l.e, &l.p, PUGNA_ELEMENTUM_FRIGUS,
        procul, 1.0f);
    _gradus(&l, II);
    CREDO_FALSUM(pugna_elementa_riget(&l.e, &l.p, procul));
    CREDO_VERUM(pugna_elementa_onus(&l.e, &l.p, PUGNA_ELEMENTUM_FRIGUS,
        procul)
        > 0.9f);
    CREDO_VERUM(!(l.p.creaturae[procul].tarditas > 0.0f));
}

/* terra ubi x negativum hiatus est */
interior b32
_dimidium_solum (
    vacuum* contextus,
       f32  x,
       f32  z,
       f32* y)
{
    (vacuum)contextus;
    (vacuum)z;
    si (x < 0.0f)
    {
        redde FALSUM;
    }
    *y = 0.0f;
    redde VERUM;
}

/* murus ad x nullum */
interior b32
_dimidium_movere (
    vacuum* contextus,
       b32  athleta,
       f32* x,
       f32* y,
       f32* z,
       f32  radius,
       f32  altitudo,
       f32  motus_x,
       f32  motus_y,
       f32  motus_z)
{
    (vacuum)contextus;
    (vacuum)athleta;
    (vacuum)radius;
    (vacuum)altitudo;
    *x = *x > 0.0f && *x + motus_x < 0.0f ? 0.0f : *x + motus_x;
    *y += motus_y;
    *z += motus_z;
    redde VERUM;
}

interior vacuum
_sectio_macula (
    CredoContextus* c)
{
         Ludus l;
    PugnaTerra terra;
           i32 k;
           i32 j;

    (vacuum)c;
    _incipere(&l);
    k = _limacem(&l, 5.0f, 5.0f);
    pugna_elementa_maculam_ponere(&l.e, &l.p, PUGNA_ELEMENTUM_FRIGUS,
        5.0f, 0.0f,
        5.0f, 2.0f);
    CREDO_GRADUS("macula lente onerat, denique sistit");
    CREDO_AEQUALIS_I32(l.e.maculae[ZEPHYRUM].laminae, 0xFFFFFFu);
    _gradus(&l, LX);
    CREDO_VERUM(pugna_elementa_onus(&l.e, &l.p, PUGNA_ELEMENTUM_FRIGUS,
        k) > 0.2f);
    CREDO_FALSUM(pugna_elementa_riget(&l.e, &l.p, k));
    _gradus(&l, 200u);
    CREDO_AEQUALIS_I32(l.numeri[PUGNA_ELEMENTA_EVENTUS_RIGET], I);
    _gradus(&l, 120u);
    CREDO_FALSUM(l.e.maculae[ZEPHYRUM].adest);

    CREDO_GRADUS("prope eandem renovatur; plena vetustissimam dat");
    per (j = ZEPHYRUM; j < II; j++)
    {
        pugna_elementa_maculam_ponere(&l.e, &l.p,
            PUGNA_ELEMENTUM_FRIGUS, 0.0f,
            0.0f, 0.0f, 1.0f);
    }
    CREDO_VERUM(l.e.maculae[ZEPHYRUM].adest);
    CREDO_FALSUM(l.e.maculae[I].adest);
    _gradus(&l, I);
    per (j = ZEPHYRUM; j < PUGNA_ELEMENTA_MACULAE; j++)
    {
        pugna_elementa_maculam_ponere(&l.e, &l.p,
            PUGNA_ELEMENTUM_FRIGUS,
            -10.0f + (f32)j, 0.0f, 9.0f, 1.0f);
    }
    CREDO_VERUM(l.e.maculae[ZEPHYRUM].z > 8.0f);

    CREDO_GRADUS("laminae supra hiatum non iacent");
    memset(&terra, ZEPHYRUM, magnitudo(terra));
    terra.solum   = _dimidium_solum;
    terra.movere  = _dimidium_movere;
    l.p.terra     = &terra;
    pugna_elementa_incipere(&l.e);
    pugna_elementa_maculam_ponere(&l.e, &l.p, PUGNA_ELEMENTUM_FRIGUS,
        0.0f, 0.0f,
        0.0f, 1.0f);
    CREDO_VERUM(l.e.maculae[ZEPHYRUM].adest);
    CREDO_VERUM(l.e.maculae[ZEPHYRUM].laminae != 0xFFFFFFu);
    pugna_elementa_maculam_ponere(&l.e, &l.p, PUGNA_ELEMENTUM_FRIGUS,
        -5.0f, 0.0f,
        0.0f, 1.0f);
    CREDO_FALSUM(l.e.maculae[I].adest);

    CREDO_GRADUS("post murum frigus non transit");
    _incipere(&l);
    k          = _limacem(&l, -0.7f, 0.0f);
    j          = _limacem(&l, 1.0f, 0.0f);
    l.p.terra  = &terra;
    pugna_elementa_maculam_ponere(&l.e, &l.p, PUGNA_ELEMENTUM_FRIGUS,
        1.0f, 0.0f, 0.0f, 2.0f);
    l.p.terra = NIHIL;
    _gradus(&l, XXX);
    CREDO_VERUM(!(pugna_elementa_onus(&l.e, &l.p,
        PUGNA_ELEMENTUM_FRIGUS, k) > 0.0f));
    CREDO_VERUM(pugna_elementa_onus(&l.e, &l.p, PUGNA_ELEMENTUM_FRIGUS,
        j) > 0.2f);
}

interior vacuum
_sectio_cursus (
    CredoContextus* c)
{
    Ludus l[II];
      i32 j;

    (vacuum)c;
    per (j = ZEPHYRUM; j < II; j++)
    {
        _incipere(&l[j]);
        (vacuum)_limacem(&l[j], 5.0f, 5.0f);
        (vacuum)_limacem(&l[j], 6.0f, 5.5f);
        pugna_elementa_maculam_ponere(&l[j].e, &l[j].p,
            PUGNA_ELEMENTUM_FRIGUS,
            5.0f, 0.0f, 5.0f, 2.0f);
        _gradus(&l[j], 90u);
    }
    CREDO_GRADUS("cursus idem statum eundem dat");
    CREDO_AEQUALIS_I32(pugna_elementa_signatura(&l[ZEPHYRUM].e),
        pugna_elementa_signatura(&l[I].e));
    _gradus(&l[I], I);
    CREDO_VERUM(pugna_elementa_signatura(&l[ZEPHYRUM].e)
        != pugna_elementa_signatura(&l[I].e));
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "onus", _sectio_onus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "rigor", _sectio_rigor, NIHIL, NIHIL, NIHIL, NIHIL },
    { "fractura", _sectio_fractura, NIHIL, NIHIL, NIHIL, NIHIL },
    { "macula", _sectio_macula, NIHIL, NIHIL, NIHIL, NIHIL },
    { "cursus", _sectio_cursus, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

integer
principale (vacuum)
{
    redde credo_suitam_currere("pugna_elementa", SECTIONES);
}
