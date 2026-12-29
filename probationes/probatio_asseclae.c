/* probatio_asseclae.c - sequuntur, pugnant, mites et dormientes non
 * tangunt, relictae redeunt */

#include "latina.h"
#include "credo.h"
#include "asseclae.h"
#include "pugna_mores.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

nomen structura {
            Pugna p;
       PugnaMores m;
         Asseclae a;
    AsseclaeMores mores;
              i32 ictus;
     AsseclaForma formae[ASSECLAE_MAXIMUS];
              s32 plena;
} Ludus;

interior vacuum
_incipere (
    Ludus* l)
{
    memset(l, ZEPHYRUM, magnitudo(*l));
    l->m      = pugna_mores_ordinarii();
    l->mores  = asseclae_mores_ordinarii();
    pugna_incipere(&l->p, &l->m, 30.0f, 30.0f, I, VII);
    l->p.undae_mora = 1.0e9f;
    asseclae_incipere(&l->a);
}

interior vacuum
_gradus (
    Ludus* l,
      f32  x,
      i32  asseclae,
      i32  numerus)
{
    PugnaVoluntas v;
              i32 k;

    memset(&v, ZEPHYRUM, magnitudo(v));
    v.x = x;
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        pugna_gradi(&l->p, &l->m, &v, PUGNA_DT);
        l->ictus += asseclae_gradi(&l->a, &l->mores, asseclae,
            l->formae, l->plena, &l->p, &l->m, PUGNA_DT);
    }
}

interior f32
_a_duce (
    constans Ludus* l,
               i32  k)
{
    f32 x = l->a.comites[k].x - l->p.athletae[ZEPHYRUM].x;
    f32 z = l->a.comites[k].z - l->p.athletae[ZEPHYRUM].z;

    redde (f32)sqrt((f64)(x * x + z * z));
}

interior vacuum
_sectio_sequuntur (
    CredoContextus* c)
{
    Ludus l;
      i32 remotae = ZEPHYRUM;
      i32 pressae = ZEPHYRUM;
      i32 k;
      i32 j;

    (vacuum)c;
    CREDO_GRADUS("agmen plenum cum duce venit nec in unum coit");
    _incipere(&l);
    l.p.athletae[ZEPHYRUM].x = -10.0f;
    _gradus(&l, 1.0f, ASSECLAE_MAXIMUS, CC);
    _gradus(&l, 0.0f, ASSECLAE_MAXIMUS, CXX);
    per (k = ZEPHYRUM; k < ASSECLAE_MAXIMUS; k++)
    {
        remotae += _a_duce(&l, k) > 5.5f ? I : ZEPHYRUM;
        per (j = k + I; j < ASSECLAE_MAXIMUS; j++)
        {
            pressae += fabs((f64)(l.a.comites[k].x
                - l.a.comites[j].x)) < 0.15
                && fabs((f64)(l.a.comites[k].z
                - l.a.comites[j].z)) < 0.15 ? I : ZEPHYRUM;
        }
    }
    CREDO_AEQUALIS_I32(remotae, ZEPHYRUM);
    CREDO_AEQUALIS_I32(pressae, ZEPHYRUM);

    CREDO_GRADUS("relicta ad ducem salit");
    l.a.comites[ZEPHYRUM].x = 14.0f;
    l.a.comites[ZEPHYRUM].z = 14.0f;
    l.p.athletae[ZEPHYRUM].x = -12.0f;
    l.p.athletae[ZEPHYRUM].z = -12.0f;
    _gradus(&l, 0.0f, ASSECLAE_MAXIMUS, CXX);
    CREDO_VERUM(_a_duce(&l, ZEPHYRUM) < 5.5f);

    CREDO_GRADUS("post arcum duce stante non praetervolat");
    l.p.athletae[ZEPHYRUM].x = 0.0f;
    l.p.athletae[ZEPHYRUM].z = 0.0f;
    _gradus(&l, 0.0f, ASSECLAE_MAXIMUS, CC);
    l.a.comites[ZEPHYRUM].x = -9.5f;
    l.a.comites[ZEPHYRUM].z = 0.0f;
    remotae = ZEPHYRUM;
    _gradus(&l, 0.0f, ASSECLAE_MAXIMUS, XL);
    per (k = ZEPHYRUM; k < CCC; k++)
    {
        _gradus(&l, 0.0f, ASSECLAE_MAXIMUS, I);
        remotae += _a_duce(&l, ZEPHYRUM) > 5.5f ? I : ZEPHYRUM;
    }
    CREDO_AEQUALIS_I32(remotae, ZEPHYRUM);

    CREDO_GRADUS("numerus minor: ceterae absunt");
    _gradus(&l, 0.0f, II, I);
    CREDO_VERUM(l.a.comites[I].adest);
    CREDO_FALSUM(l.a.comites[II].adest);
}

interior vacuum
_sectio_pugnant (
    CredoContextus* c)
{
    Ludus l;
      i32 b;
      i32 s;

    (vacuum)c;
    CREDO_GRADUS("limacem vincunt, athleta stante");
    _incipere(&l);
    b = pugna_creaturam_addere(&l.p, &l.m, PUGNA_LIMAX, 1.0f, 4.0f,
        0.0f);
    CREDO_NECESSE(b != PUGNA_NEMO);
    l.p.creaturae[b].motus    = PUGNA_QUIESCIT;
    l.p.athletae[ZEPHYRUM].tutum = 1.0e6f;
    _gradus(&l, 0.0f, III, 900u);
    imprimere("ictus %u\n", l.ictus);
    /* locus b post victoriam alii limaci dari potest */
    CREDO_VERUM(l.ictus >= (i32)l.m.limax_vita);

    CREDO_GRADUS("dormiens et spora mitis tutae sunt");
    _incipere(&l);
    b = pugna_creaturam_addere(&l.p, &l.m, PUGNA_LIMAX, 1.0f, 3.0f,
        0.0f);
    s = pugna_creaturam_addere(&l.p, &l.m, PUGNA_SPORA,
        PUGNA_SPORAE_SCALA, -3.0f, 0.0f);
    CREDO_NECESSE(b != PUGNA_NEMO && s != PUGNA_NEMO);
    l.p.creaturae[b].motus   = PUGNA_QUIESCIT;
    l.p.creaturae[b].dormit  = VERUM;
    l.p.creaturae[s].motus   = PUGNA_AMBULAT;
    _gradus(&l, 0.0f, VIII, C);
    CREDO_AEQUALIS_I32(l.ictus, ZEPHYRUM);
}

/* vitae a duabus creaturis (petita, vicina) ictu primo amissae */
interior vacuum
_ictum_metiri (
            Ludus* l,
     AsseclaForma  species,
              s32* petitae,
              s32* vicinae)
{
    i32 a;
    i32 b;
    i32 k;

    _incipere(l);
    l->formae[ZEPHYRUM] = species;
    a = pugna_creaturam_addere(&l->p, &l->m, PUGNA_LIMAX, 1.0f, 3.0f,
        0.0f);
    b = pugna_creaturam_addere(&l->p, &l->m, PUGNA_LIMAX, 1.0f, 4.4f,
        0.0f);
    CREDO_NECESSE(a != PUGNA_NEMO && b != PUGNA_NEMO);
    l->p.creaturae[a].vita = C;
    l->p.creaturae[b].vita = C;
    l->p.creaturae[a].motus = PUGNA_QUIESCIT;
    l->p.creaturae[b].motus = PUGNA_QUIESCIT;
    l->p.athletae[ZEPHYRUM].tutum = 1.0e6f;
    per (k = ZEPHYRUM; k < 900u && l->ictus == ZEPHYRUM; k++)
    {
        _gradus(l, 0.0f, I, I);
    }
    *petitae = (s32)C - l->p.creaturae[a].vita;
    *vicinae = (s32)C - l->p.creaturae[b].vita;
}

interior vacuum
_sectio_formae (
    CredoContextus* c)
{
            Ludus l;
     PugnaAthleta* dux = &l.p.athletae[ZEPHYRUM];
              s32 a;
              s32 b;

    (vacuum)c;
    CREDO_GRADUS("simplex unam, spina gravius, boletus duas ferit");
    _ictum_metiri(&l, ASSECLA_SIMPLEX, &a, &b);
    CREDO_AEQUALIS_S32(a + b, l.mores.damnum);
    _ictum_metiri(&l, ASSECLA_SPINA, &a, &b);
    CREDO_AEQUALIS_S32(a + b, l.mores.damnum * l.mores.spinae_damnum);
    _ictum_metiri(&l, ASSECLA_BOLETUS, &a, &b);
    CREDO_AEQUALIS_S32(a, l.mores.damnum);
    CREDO_AEQUALIS_S32(b, l.mores.damnum);

    CREDO_GRADUS("flos laesum sanat, semel per moram, non ultra plenam");
    _incipere(&l);
    l.plena               = V;
    l.formae[ZEPHYRUM]    = ASSECLA_FLOS;
    dux->vita             = II;
    _gradus(&l, 0.0f, I, LX);
    CREDO_AEQUALIS_S32(dux->vita, (s32)III);
    _gradus(&l, 0.0f, I, (i32)(l.mores.floris_mora / PUGNA_DT) + X);
    CREDO_AEQUALIS_S32(dux->vita, (s32)IV);
    dux->vita = V;
    _gradus(&l, 0.0f, I, (i32)(l.mores.floris_mora / PUGNA_DT) + X);
    CREDO_AEQUALIS_S32(dux->vita, (s32)V);

    CREDO_GRADUS("sanatio ut eventus servatur et ducem sequitur");
    _incipere(&l);
    l.plena             = V;
    l.formae[ZEPHYRUM]  = ASSECLA_FLOS;
    dux->vita           = II;
    _gradus(&l, 0.0f, I, I);
    CREDO_AEQUALIS_I32(l.a.eventuum, I);
    CREDO_VERUM(l.a.eventus[ZEPHYRUM].adest);
    CREDO_VERUM(l.a.eventus[ZEPHYRUM].genus == ASSECLAE_SANATIO);
    _gradus(&l, 1.0f, I, XXX);
    CREDO_VERUM(fabs((f64)(l.a.eventus[ZEPHYRUM].x - dux->x)) < 0.2);
    _gradus(&l, 0.0f, I, CXX);
    CREDO_FALSUM(l.a.eventus[ZEPHYRUM].adest);

    CREDO_GRADUS("nubes boleti radium suum et solum planum tenet");
    _ictum_metiri(&l, ASSECLA_BOLETUS, &a, &b);
    CREDO_AEQUALIS_I32(l.a.eventuum, II);
    CREDO_VERUM(l.a.eventus[ZEPHYRUM].genus == ASSECLAE_NUBES);
    CREDO_VERUM(l.a.eventus[ZEPHYRUM].radius == l.mores.boleti_radius);
    CREDO_VERUM(fabs((f64)l.a.eventus[ZEPHYRUM].solum[III]) < 0.1);
    CREDO_VERUM(l.a.eventus[I].genus == ASSECLAE_ICTUS);
    CREDO_VERUM(l.a.eventus[I].forma == ASSECLA_BOLETUS);

    CREDO_GRADUS("iacentem non excitat");
    _incipere(&l);
    l.plena             = V;
    l.formae[ZEPHYRUM]  = ASSECLA_FLOS;
    dux->vita   = ZEPHYRUM;
    dux->actus  = PUGNA_IACET;
    _gradus(&l, 0.0f, I, I);
    CREDO_AEQUALIS_S32(dux->vita, ZEPHYRUM);
}

/* ictus sex comitum in greges limacum duos, inter quos dux ambulat;
 * locis octo */
interior i32
_certamen (
    f32 laxitas)
{
    Ludus l;
      i32 summa = ZEPHYRUM;
      i32 s;
      i32 k;

    per (s = ZEPHYRUM; s < VIII; s++)
    {
        _incipere(&l);
        l.mores.laxitas = laxitas;
        l.p.athletae[ZEPHYRUM].tutum = 1.0e6f;
        per (k = ZEPHYRUM; k < VI; k++)
        {
            f64 a = (f64)(k * II + s) * 0.5235987;
            f64 x = k % II ? 9.0 : -9.0;
            i32 b = pugna_creaturam_addere(&l.p, &l.m, PUGNA_LIMAX,
                1.0f, (f32)(x + cos(a) * 2.5), (f32)(sin(a) * 2.5));

            si (b != PUGNA_NEMO)
            {
                l.p.creaturae[b].vita   = 1000;
                l.p.creaturae[b].motus  = PUGNA_QUIESCIT;
            }
        }
        _gradus(&l, 0.6f, VI, C);
        per (k = ZEPHYRUM; k < X; k++)
        {
            _gradus(&l, k % II ? 0.6f : -0.6f, VI, CC);
        }
        summa += l.ictus;
    }
    redde summa;
}

interior vacuum
_sectio_certamen (
    CredoContextus* c)
{
    i32 stricti;
    i32 laxi;

    (vacuum)c;
    CREDO_GRADUS("agmen laxum non minus ferit quam strictum");
    stricti  = _certamen(0.0f);
    laxi     = _certamen(0.7f);
    imprimere("ictus: stricti %u laxi %u\\n", stricti, laxi);
    CREDO_VERUM(laxi * X >= stricti * IX);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "sequuntur", _sectio_sequuntur, NIHIL, NIHIL, NIHIL, NIHIL },
    { "pugnant", _sectio_pugnant, NIHIL, NIHIL, NIHIL, NIHIL },
    { "formae", _sectio_formae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "certamen", _sectio_certamen, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("asseclae", SECTIONES);
}
