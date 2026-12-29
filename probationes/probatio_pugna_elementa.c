/* probatio_pugna_elementa.c - frigus tardat, sistit, frangitur; ignis
 * urit et serpit; fulmen catenam facit; elementa inter se agunt;
 * maculae in solo iacent et abeunt */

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
                i32 numeri[PUGNA_ELEMENTA_EVENTUUM_GENERA];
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

interior b32
_tangere (
             Ludus* l,
    PugnaElementum  genus,
               i32  index,
               f32  vis)
{
    redde pugna_elementa_tangere(&l->e, &l->p, genus, index, vis);
}

interior vacuum
_sectio_ignis (
    CredoContextus* c)
{
    constans PugnaElementumForma* f =
        pugna_elementa_forma(PUGNA_ELEMENTUM_IGNIS);
    Ludus l;
      i32 prima;
      i32 vicina;
      i32 procul;
      s32 vita;

    (vacuum)c;
    _incipere(&l);
    prima   = _limacem(&l, 5.0f, 5.0f);
    procul  = _limacem(&l, -8.0f, 5.0f);
    CREDO_GRADUS("onus plenum accendit, per vices laedit, exstinguitur");
    CREDO_VERUM(_tangere(&l, PUGNA_ELEMENTUM_IGNIS, prima, 1.0f));
    _gradus(&l, I);
    CREDO_VERUM(pugna_elementa_ardet(&l.e, &l.p, prima));
    CREDO_AEQUALIS_S32((s32)l.p.creaturae[prima].affectus,
        (s32)PUGNA_AFFECTUS_ARDET);
    CREDO_VERUM(!(l.p.creaturae[prima].tarditas > 0.0f));
    CREDO_AEQUALIS_S32(l.p.creaturae[prima].vita, (s32)C);
    _gradus(&l, (i32)((f->rigor + 0.2f) / PUGNA_DT));
    CREDO_FALSUM(pugna_elementa_ardet(&l.e, &l.p, prima));
    vita = l.p.creaturae[prima].vita;
    CREDO_AEQUALIS_S32(vita, (s32)C - (s32)III * f->ictus_damnum);
    CREDO_FALSUM(_tangere(&l, PUGNA_ELEMENTUM_IGNIS, prima, 1.0f));

    CREDO_GRADUS("ad vicinam serpit, non procul");
    vicina = _limacem(&l, 6.0f, 5.0f);
    _gradus(&l, LX);
    CREDO_VERUM(_tangere(&l, PUGNA_ELEMENTUM_IGNIS, prima, 1.0f));
    _gradus(&l, 120u);
    CREDO_VERUM(pugna_elementa_ardet(&l.e, &l.p, vicina));
    CREDO_FALSUM(pugna_elementa_ardet(&l.e, &l.p, procul));

    CREDO_GRADUS("flamma tandem finitur");
    _gradus(&l, 900u);
    CREDO_FALSUM(pugna_elementa_ardet(&l.e, &l.p, prima));
    CREDO_FALSUM(pugna_elementa_ardet(&l.e, &l.p, vicina));

    CREDO_GRADUS("ubi ardens occidit ignis manet");
    (vacuum)_tangere(&l, PUGNA_ELEMENTUM_IGNIS, procul, 1.0f);
    _gradus(&l, I);
    (vacuum)pugna_creaturam_percutere(&l.p, &l.m, procul, (s32)C, 1.0f,
        0.0f, 0.0f);
    _gradus(&l, I);
    CREDO_VERUM(l.e.maculae[ZEPHYRUM].adest);
    CREDO_AEQUALIS_S32((s32)l.e.maculae[ZEPHYRUM].genus,
        (s32)PUGNA_ELEMENTUM_IGNIS);
}

interior vacuum
_sectio_fulmen (
    CredoContextus* c)
{
    Ludus l;
      i32 series[VI];
      i32 sola;
      i32 k;

    (vacuum)c;
    _incipere(&l);
    per (k = ZEPHYRUM; k < VI; k++)
    {
        series[k] = _limacem(&l, -10.0f + 3.0f * (f32)k, 0.0f);
    }
    sola = _limacem(&l, 0.0f, 10.0f);
    CREDO_GRADUS("ad quattuor proximos salit; tacti stupent");
    (vacuum)_tangere(&l, PUGNA_ELEMENTUM_FULMEN, series[ZEPHYRUM],
        1.0f);
    _gradus(&l, I);
    CREDO_AEQUALIS_I32(l.numeri[PUGNA_ELEMENTA_EVENTUS_FULMEN], V);
    per (k = ZEPHYRUM; k < V; k++)
    {
        CREDO_AEQUALIS_S32(l.p.creaturae[series[k]].vita, (s32)C
            - (s32)I);
        CREDO_AEQUALIS_S32((s32)l.p.creaturae[series[k]].affectus,
            (s32)PUGNA_AFFECTUS_STUPET);
    }
    CREDO_AEQUALIS_S32(l.p.creaturae[series[V]].vita, (s32)C);
    CREDO_AEQUALIS_S32(l.p.creaturae[sola].vita, (s32)C);
    CREDO_FALSUM(_tangere(&l, PUGNA_ELEMENTUM_FULMEN, series[ZEPHYRUM],
        1.0f));
    _gradus(&l, LX);
    CREDO_VERUM(!(l.p.creaturae[series[ZEPHYRUM]].tarditas > 0.0f));
}

interior vacuum
_sectio_reactiones (
    CredoContextus* c)
{
    Ludus l;
      i32 a;
      i32 b;
      i32 d;

    (vacuum)c;
    _incipere(&l);
    a  = _limacem(&l, 5.0f, 5.0f);
    b  = _limacem(&l, 6.5f, 5.0f);
    CREDO_GRADUS("rigens calefacta in vaporem erumpit, non frangitur");
    (vacuum)_tangere(&l, PUGNA_ELEMENTUM_FRIGUS, a, 1.0f);
    _gradus(&l, I);
    CREDO_VERUM(pugna_elementa_riget(&l.e, &l.p, a));
    (vacuum)pugna_creaturam_percutere(&l.p, &l.m, a, I, 1.0f, 0.0f,
        0.0f);
    (vacuum)_tangere(&l, PUGNA_ELEMENTUM_IGNIS, a, 1.0f);
    _gradus(&l, I);
    CREDO_AEQUALIS_I32(l.numeri[PUGNA_ELEMENTA_EVENTUS_VAPOR], I);
    CREDO_AEQUALIS_I32(l.numeri[PUGNA_ELEMENTA_EVENTUS_FRANGITUR],
        ZEPHYRUM);
    CREDO_FALSUM(pugna_elementa_riget(&l.e, &l.p, a));
    CREDO_MINOR_S32(l.p.creaturae[b].vita, (s32)C);

    CREDO_GRADUS("ictus qui frigus et ignem simul fert: vapor");
    _incipere(&l);
    a = _limacem(&l, 5.0f, 5.0f);
    (vacuum)_tangere(&l, PUGNA_ELEMENTUM_FRIGUS, a, 0.6f);
    (vacuum)_tangere(&l, PUGNA_ELEMENTUM_IGNIS, a, 1.0f);
    _gradus(&l, I);
    CREDO_AEQUALIS_I32(l.numeri[PUGNA_ELEMENTA_EVENTUS_VAPOR], I);
    CREDO_FALSUM(pugna_elementa_ardet(&l.e, &l.p, a));

    CREDO_GRADUS("frigus ardentem exstinguit");
    _incipere(&l);
    a = _limacem(&l, 5.0f, 5.0f);
    (vacuum)_tangere(&l, PUGNA_ELEMENTUM_IGNIS, a, 1.0f);
    _gradus(&l, I);
    (vacuum)_tangere(&l, PUGNA_ELEMENTUM_FRIGUS, a, 0.5f);
    CREDO_FALSUM(pugna_elementa_ardet(&l.e, &l.p, a));

    CREDO_GRADUS("ardens fulmine flagrat et vicinam accendit");
    _incipere(&l);
    a = _limacem(&l, 5.0f, 5.0f);
    b = _limacem(&l, 7.0f, 5.0f);
    (vacuum)_tangere(&l, PUGNA_ELEMENTUM_IGNIS, a, 1.0f);
    _gradus(&l, I);
    (vacuum)_tangere(&l, PUGNA_ELEMENTUM_FULMEN, a, 1.0f);
    _gradus(&l, II);
    CREDO_AEQUALIS_I32(l.numeri[PUGNA_ELEMENTA_EVENTUS_FLAGRAT], I);
    CREDO_VERUM(pugna_elementa_ardet(&l.e, &l.p, b));

    CREDO_GRADUS("ictus qui ignem et fulmen simul fert statim flagrat");
    _incipere(&l);
    a = _limacem(&l, 5.0f, 5.0f);
    (vacuum)_tangere(&l, PUGNA_ELEMENTUM_IGNIS, a, 1.0f);
    (vacuum)_tangere(&l, PUGNA_ELEMENTUM_FULMEN, a, 1.0f);
    _gradus(&l, I);
    CREDO_AEQUALIS_I32(l.numeri[PUGNA_ELEMENTA_EVENTUS_FLAGRAT], I);

    CREDO_GRADUS("glacies fulmen omnibus in ea ducit");
    _incipere(&l);
    a = _limacem(&l, -6.0f, 5.0f);
    b = _limacem(&l, 0.0f, 5.0f);
    d = _limacem(&l, 0.0f, -7.0f);
    pugna_elementa_maculam_ponere(&l.e, &l.p, PUGNA_ELEMENTUM_FRIGUS,
        -3.0f, 0.0f, 5.0f, 5.0f);
    pugna_elementa_maculam_ponere(&l.e, &l.p, PUGNA_ELEMENTUM_FULMEN,
        -3.0f, 0.0f, 5.0f, 1.0f);
    _gradus(&l, I);
    CREDO_MINOR_S32(l.p.creaturae[a].vita, (s32)C);
    CREDO_MINOR_S32(l.p.creaturae[b].vita, (s32)C);
    CREDO_AEQUALIS_S32(l.p.creaturae[d].vita, (s32)C);
    CREDO_AEQUALIS_I32(l.numeri[PUGNA_ELEMENTA_EVENTUS_CONDUCIT], I);

    CREDO_GRADUS("ignis glaciem in solo delet");
    pugna_elementa_maculam_ponere(&l.e, &l.p, PUGNA_ELEMENTUM_IGNIS,
        -3.0f, 0.0f, 5.0f, 2.0f);
    _gradus(&l, LXX);
    CREDO_FALSUM(l.e.maculae[ZEPHYRUM].adest);
    CREDO_VERUM(l.e.maculae[I].adest);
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
    { "ignis", _sectio_ignis, NIHIL, NIHIL, NIHIL, NIHIL },
    { "fulmen", _sectio_fulmen, NIHIL, NIHIL, NIHIL, NIHIL },
    { "reactiones", _sectio_reactiones, NIHIL, NIHIL, NIHIL, NIHIL },
    { "cursus", _sectio_cursus, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

integer
principale (vacuum)
{
    redde credo_suitam_currere("pugna_elementa", SECTIONES);
}
