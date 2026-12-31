/* probatio_harena_dolia.c - dolia ut corpora in solo parvo: quid vis
 * tangat, quid moveat, quid maneat */

#include "latina.h"
#include "credo.h"
#include "harena_dolia.h"
#include "piscina.h"
#include "pugna.h"
#include "pugna_mores.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

/* spatia omnia sectionis 'volvitur', bita */
#define BITORUM_DIGESTUM  0x2558C588u

#define CAPSAE    XVI
#define DOLIA     IV
#define CATENA    XII

nomen structura {
      HarenaDolia* dolia;
    CollisioCapsa  capsae[CAPSAE];
              i32  capsarum;
     HarenaDolium  series[DOLIA];
              i32  numerus;
            Pugna  pugna;
} Area;

hic_manens Piscina* _piscina;

interior vacuum
_parare (
    CredoContextus* c)
{
    (vacuum)c;
    _piscina = piscina_generare_dynamicum("harena dolia", M * CCLVI);
}

interior vacuum
_purgare (
    CredoContextus* c)
{
    (vacuum)c;
    piscina_destruere(_piscina);
}

interior i32
_capsa (
    Area* a,
     f32  x,
     f32  z,
     f32  latitudo,
     f32  profunditas,
     f32  imum,
     f32  summum)
{
    CollisioCapsa* c = &a->capsae[a->capsarum];

    memset(c, ZEPHYRUM, magnitudo(*c));
    c->minimum[COLLISIO_X] = x - latitudo * 0.5f;
    c->maximum[COLLISIO_X] = x + latitudo * 0.5f;
    c->minimum[COLLISIO_Y] = imum;
    c->maximum[COLLISIO_Y] = summum;
    c->minimum[COLLISIO_Z] = z - profunditas * 0.5f;
    c->maximum[COLLISIO_Z] = z + profunditas * 0.5f;
    redde a->capsarum++;
}

interior vacuum
_dolium (
    Area* a,
     f32  x,
     f32  z)
{
    HarenaDolium* d = &a->series[a->numerus++];

    memset(d, ZEPHYRUM, magnitudo(*d));
    d->x      = x;
    d->z      = z;
    d->capsa  = _capsa(a, x, z, 1.0f, 1.0f, 0.0f, 1.0f);
}

/* solum ab x = -X ad x = @finis; ultra: hiatus */
interior vacuum
_aream_parare (
    Area* a,
     f32  finis)
{
    PugnaMores m = pugna_mores_ordinarii();

    memset(a, ZEPHYRUM, magnitudo(*a));
    a->dolia = harena_dolia_creare(_piscina);
    CREDO_NECESSE(a->dolia != NIHIL);
    pugna_incipere(&a->pugna, &m, 40.0f, 40.0f, I, I);
    a->pugna.athletae[ZEPHYRUM].x = -9.0f;
    a->pugna.athletae[ZEPHYRUM].z = 9.0f;
    (vacuum)_capsa(a, (finis - 10.0f) * 0.5f, 0.0f, finis + 10.0f,
        20.0f, -2.0f, 0.0f);
}

interior b32
_struere (
    Area* a)
{
    redde harena_dolia_struere(a->dolia, a->capsae, a->capsarum,
        a->series, a->numerus);
}

interior i32
_gradus (
    Area* a,
     f32  radius,
     i32  numerus)
{
    i32 summa = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        summa += harena_dolia_gradi(a->dolia, a->series, a->numerus,
            a->capsae, radius, CATENA, &a->pugna);
    }
    redde summa;
}

interior vacuum
_accendere (
    HarenaDolium* d)
{
    d->status  = HARENA_DOLIUM_ARDET;
    d->mora    = I;
}

/* primum explodit, secundum in tertium volat, quod vis ipsa non
 * attingit: tertium movetur, sed non ardet */
interior vacuum
_sectio_pulsum (
    CredoContextus* c)
{
             Area  a;
     HarenaDolium* t = &a.series[II];
    CollisioCapsa* q;

    (vacuum)c;
    CREDO_GRADUS("sine vi nihil movetur, ne minimum quidem");
    _aream_parare(&a, 10.0f);
    _dolium(&a, -4.0f, 0.0f);
    _dolium(&a, -2.75f, 0.0f);
    _dolium(&a, -1.6f, 0.0f);
    CREDO_VERUM(_struere(&a));
    CREDO_AEQUALIS_I32(_gradus(&a, 1.6f, C), ZEPHYRUM);
    CREDO_VERUM(t->x == -1.6f && !t->motum);

    CREDO_GRADUS("bis explodit; tertium pulsum manet");
    _accendere(&a.series[ZEPHYRUM]);
    CREDO_AEQUALIS_I32(_gradus(&a, 1.6f, X), I);
    CREDO_VERUM(a.series[I].status == HARENA_DOLIUM_ARDET);
    CREDO_VERUM(a.series[I].x > -2.75f);
    CREDO_VERUM(t->status == HARENA_DOLIUM_STAT);
    a.series[I].mora = (s32)M;
    CREDO_AEQUALIS_I32(_gradus(&a, 1.6f, D), ZEPHYRUM);
    CREDO_VERUM(t->status == HARENA_DOLIUM_STAT && t->motum);
    CREDO_VERUM(t->x > -1.55f && t->x < 1.0f);

    CREDO_GRADUS("capsa eius sequitur, et iterum explodere potest");
    q = &a.capsae[t->capsa];
    CREDO_VERUM(q->minimum[COLLISIO_X] == t->x - 0.5f);
    CREDO_VERUM(q->maximum[COLLISIO_X] == t->x + 0.5f);
    CREDO_VERUM(q->minimum[COLLISIO_Z] == t->z - 0.5f);
    CREDO_VERUM(q->maximum[COLLISIO_Z] == t->z + 0.5f);
    CREDO_VERUM(q->maximum[COLLISIO_Y] > 0.9f);
    _accendere(t);
    CREDO_AEQUALIS_I32(_gradus(&a, 1.6f, I), I);
    CREDO_VERUM(t->status == HARENA_DOLIUM_ABEST);
}

interior vacuum
_sectio_hiatus (
    CredoContextus* c)
{
    Area a;

    (vacuum)c;
    CREDO_GRADUS("in hiatum pulsum abest, sine explosione");
    _aream_parare(&a, 0.0f);
    _dolium(&a, -1.9f, 0.0f);
    _dolium(&a, -0.65f, 0.0f);
    CREDO_VERUM(_struere(&a));
    _accendere(&a.series[ZEPHYRUM]);
    CREDO_AEQUALIS_I32(_gradus(&a, 3.5f, I), I);
    a.series[I].status = HARENA_DOLIUM_STAT;
    CREDO_AEQUALIS_I32(_gradus(&a, 3.5f, CCC), ZEPHYRUM);
    CREDO_VERUM(a.series[I].status == HARENA_DOLIUM_ABEST);
}

interior vacuum
_sectio_murus (
    CredoContextus* c)
{
    Area a;
     i32 porta;

    (vacuum)c;
    CREDO_GRADUS("murus vim et catenam sistit; sublatus non iam");
    _aream_parare(&a, 10.0f);
    _dolium(&a, -4.0f, 0.0f);
    _dolium(&a, -2.0f, 0.0f);
    _dolium(&a, 0.0f, 0.0f);
    porta = _capsa(&a, -3.0f, 0.0f, 0.4f, 6.0f, 0.0f, 80.0f);
    CREDO_VERUM(_struere(&a));
    _accendere(&a.series[ZEPHYRUM]);
    CREDO_AEQUALIS_I32(_gradus(&a, 3.5f, C), I);
    CREDO_VERUM(a.series[I].status == HARENA_DOLIUM_STAT);
    a.series[ZEPHYRUM].status = HARENA_DOLIUM_STAT;
    CREDO_VERUM(_struere(&a));
    harena_dolia_capsam_tollere(a.dolia, porta);
    _accendere(&a.series[ZEPHYRUM]);
    CREDO_AEQUALIS_I32(_gradus(&a, 3.5f, C), III);
}

/* altitudo vera: qui supra stat longius abest; morientes et iacentes
 * non tanguntur; athletae primi */
interior vacuum
_sectio_metae (
    CredoContextus* c)
{
    Area a;
     f32 infra;
     i32 k;

    (vacuum)c;
    CREDO_GRADUS("athletae primi, mortui numquam");
    _aream_parare(&a, 10.0f);
    _dolium(&a, 0.0f, 0.0f);
    per (k = ZEPHYRUM; k < III; k++)
    {
        a.pugna.creaturae[k].adest  = VERUM;
        a.pugna.creaturae[k].scala  = 1.0f;
        a.pugna.creaturae[k].x      = 2.0f;
        a.pugna.creaturae[k].z      = (f32)k - 1.0f;
    }
    a.pugna.creaturae[II].motus   = PUGNA_MORITUR;
    a.pugna.athletae[ZEPHYRUM].x  = -2.0f;
    a.pugna.athletae[ZEPHYRUM].z  = 0.0f;
    CREDO_VERUM(_struere(&a));
    _accendere(&a.series[ZEPHYRUM]);
    CREDO_AEQUALIS_I32(_gradus(&a, 3.5f, I), I);
    CREDO_AEQUALIS_I32(harena_dolia_explosio(a.dolia, ZEPHYRUM)
        ->tactorum, III);
    CREDO_VERUM(harena_dolia_tactus(a.dolia, ZEPHYRUM)->athleta);
    CREDO_VERUM(harena_dolia_tactus(a.dolia, ZEPHYRUM)->ad_x == -1.0f);
    CREDO_FALSUM(harena_dolia_tactus(a.dolia, II)->athleta);
    CREDO_AEQUALIS_I32(harena_dolia_tactus(a.dolia, II)->index, I);
    infra = harena_dolia_tactus(a.dolia, ZEPHYRUM)->vis;

    CREDO_GRADUS("saliens minus patitur, alte saliens nihil");
    a.series[ZEPHYRUM].status     = HARENA_DOLIUM_STAT;
    a.pugna.athletae[ZEPHYRUM].y  = 2.0f;
    CREDO_VERUM(_struere(&a));
    _accendere(&a.series[ZEPHYRUM]);
    CREDO_AEQUALIS_I32(_gradus(&a, 3.5f, I), I);
    CREDO_VERUM(harena_dolia_tactus(a.dolia, ZEPHYRUM)->athleta);
    CREDO_VERUM(harena_dolia_tactus(a.dolia, ZEPHYRUM)->vis < infra);
    a.series[ZEPHYRUM].status     = HARENA_DOLIUM_STAT;
    a.pugna.athletae[ZEPHYRUM].y  = 5.0f;
    CREDO_VERUM(_struere(&a));
    _accendere(&a.series[ZEPHYRUM]);
    CREDO_AEQUALIS_I32(_gradus(&a, 3.5f, I), I);
    CREDO_FALSUM(harena_dolia_tactus(a.dolia, ZEPHYRUM)->athleta);
}

/* spatium quod dolium a vi remotum percurrit; @iacet: axis z */
interior f32
_volutum (
    Area* a,
     f32  distantia,
     b32  iacet,
    s32*  status,
    s32*  mora,
    i32*  gradus)
{
    HarenaDolium* d = &a->series[I];
             f32  x;
             f32  z;

    _aream_parare(a, 60.0f);
    _dolium(a, -4.0f, 0.0f);
    _dolium(a, -4.0f + distantia, 0.0f);
    CREDO_VERUM(_struere(a));
    si (iacet)
    {
        CorporaSitus s = corpora_situs_identitas();

        /* quarta pars circuli circa x */
        s.versio.x  = 0.70710678f;
        s.versio.w  = 0.70710678f;
        s.positio   = stereometria_vector(d->x, 0.501f, 0.0f);
        harena_dolia_demittere(a->dolia, a->series, I);
        CREDO_VERUM(harena_dolia_reponere(a->dolia, a->series, I,
            a->capsae, &s));
        (vacuum)_gradus(a, 3.5f, CC);
    }
    x = d->x;
    z = d->z;
    _accendere(&a->series[ZEPHYRUM]);
    CREDO_AEQUALIS_I32(_gradus(a, 3.5f, I), I);
    *status  = (s32)d->status;
    *mora    = d->mora;
    /* exstinguitur, ut volvatur donec quiescat */
    d->status  = HARENA_DOLIUM_STAT;
    d->mora    = ZEPHYRUM;
    *gradus    = ZEPHYRUM;
    per (; *gradus < M; )
    {
        f32 ante_x = d->x;
        f32 ante_z = d->z;

        (vacuum)_gradus(a, 3.5f, X);
        *gradus += X;
        si (   fabs((f64)(d->x - ante_x)) < 0.001
            && fabs((f64)(d->z - ante_z)) < 0.001)
        {
            frange;
        }
    }
    redde (f32)sqrt((f64)((d->x - x) * (d->x - x)
        + (d->z - z) * (d->z - z)));
}

/* 'prius': eadem vis, dolium octo laterum et CVI chiliogrammatum */
interior vacuum
_sectio_volvitur (
    CredoContextus* c)
{
    hic_manens constans f32 DISTANTIAE[III]  = { 2.0f, 2.8f, 3.5f };
    hic_manens constans f32 STANS[III]       = { 2.11f, 1.41f, 1.22f };
    hic_manens constans f32 IACENS[III]      = { 3.87f, 2.49f, 1.97f };
                       Area a;
                        i32 digestum = 2166136261u;
                        i32 j;
                        i32 k;

    (vacuum)c;
    CREDO_GRADUS("iacens bis et ultra longius quam prius volvitur, "
        "stans longius; intra VI secundas quiescit");
    per (j = ZEPHYRUM; j < II; j++)
    {
        per (k = ZEPHYRUM; k < III; k++)
        {
            f32 prius = j ? IACENS[k] : STANS[k];
            f32 spatium;
            i32 bita;
            i32 gradus;
            s32 status;
            s32 mora;

            spatium = _volutum(&a, DISTANTIAE[k], (b32)j, &status,
                &mora, &gradus);
            imprimere("%s ad %.1f m: prius %.2f m, nunc %.2f m, %.1f"
                " s\n", j ? "iacens" : "stans", (f64)DISTANTIAE[k],
                (f64)prius, (f64)spatium, (f64)gradus / 60.0);
            CREDO_VERUM(spatium > prius * (j ? 2.0f : 1.1f));
            CREDO_VERUM(gradus <= CCCLX);
            memcpy(&bita, &spatium, magnitudo(bita));
            digestum = (digestum ^ bita) * 16777619u;
        }
    }
    si (digestum != BITORUM_DIGESTUM)
    {
        imprimere("bita: digestum 0x%08Xu\n", digestum);
    }
    CREDO_AEQUALIS_I32(digestum, BITORUM_DIGESTUM);

    CREDO_GRADUS("contiguum cito explodit, longius tardius (interim"
        " volvitur), remotum integrum manet");
    {
        s32 prope;
        s32 longe;
        s32 status;
        i32 gradus;

        (vacuum)_volutum(&a, 1.25f, FALSUM, &status, &prope, &gradus);
        CREDO_AEQUALIS_S32(status, (s32)HARENA_DOLIUM_ARDET);
        (vacuum)_volutum(&a, 2.1f, FALSUM, &status, &longe, &gradus);
        CREDO_AEQUALIS_S32(status, (s32)HARENA_DOLIUM_ARDET);
        imprimere("mora vicini: ad 1.25 m %d, ad 2.1 m %d gradus\n",
            prope, longe);
        CREDO_VERUM(prope >= XII && prope <= XXX);
        CREDO_VERUM(longe >= XL && longe <= LXXX);
        (vacuum)_volutum(&a, 3.9f, FALSUM, &status, &longe, &gradus);
        CREDO_AEQUALIS_S32(status, (s32)HARENA_DOLIUM_STAT);
    }
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "pulsum", _sectio_pulsum, _parare, _purgare, NIHIL, NIHIL },
    { "hiatus", _sectio_hiatus, _parare, _purgare, NIHIL, NIHIL },
    { "murus", _sectio_murus, _parare, _purgare, NIHIL, NIHIL },
    { "volvitur", _sectio_volvitur, _parare, _purgare, NIHIL, NIHIL },
    { "metae", _sectio_metae, _parare, _purgare, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

integer
principale (vacuum)
{
    redde credo_suitam_currere("harena_dolia", SECTIONES);
}
