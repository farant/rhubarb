/* probatio_harena_machinae.c - valvae et lucernae in solis veris: quid
 * eas moveat, quid quiescat, quid frangatur */

#include "latina.h"
#include "credo.h"
#include "harena_dolia.h"
#include "harena_hypogeum.h"
#include "harena_machinae.h"
#include "piscina.h"
#include "pugna.h"
#include "pugna_elementa.h"
#include "pugna_mores.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define SOLA        CC
#define OMNIA       C            /* valvae in ostio quoque */
#define SEMEN       VII
#define SEDES       V            /* creaturae probatae */
#define GRADUS_MAXIMI 1800u

nomen structura {
    HarenaHypogeum  h;
             Pugna  p;
        PugnaMores  m;
     HypogeumMores  incolarum;
    HarenaMachinae* machinae;
     PugnaElementa  elementa;
      PugnaAthleta  priores[PUGNA_ATHLETAE];
} Ludus;

hic_manens Piscina* _piscina;
hic_manens   Ludus  _ludus;
hic_manens   Ludus  _alter;

interior vacuum
_parare (
    CredoContextus* c)
{
    (vacuum)c;
    _piscina = piscina_generare_dynamicum("harena machinae", M * M);
}

interior vacuum
_purgare (
    CredoContextus* c)
{
    (vacuum)c;
    piscina_destruere(_piscina);
}

interior b32
_incipere (
    Ludus* l,
      i64  semen,
      s32  partes)
{
    HarenaDolia* dolia = harena_dolia_creare(_piscina);

    memset(l, ZEPHYRUM, magnitudo(*l));
    l->m          = pugna_mores_ordinarii();
    l->incolarum  = hypogeum_mores_ordinarii();
    l->machinae   = harena_machinae_creare(_piscina);
    pugna_elementa_incipere(&l->elementa);
    si (   !dolia || !l->machinae
        || !harena_hypogeum_incipere(&l->h, &l->p, &l->m, &l->incolarum,
            I, semen)
        || !harena_hypogeum_dolia_dare(&l->h, dolia))
    {
        redde FALSUM;
    }
    harena_machinae_ante(l->machinae, partes, &l->h, &l->p);
    redde VERUM;
}

/* sine pugna: athletam et creaturas probatio ipsa movet */
interior vacuum
_gradus (
    Ludus* l,
      i32  numerus)
{
    i32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        harena_machinae_ante(l->machinae, OMNIA, &l->h, &l->p);
        (vacuum)harena_dolia_gradi(l->h.corpora_doliorum, l->h.dolia,
            l->h.doliorum, l->h.capsae, 3.5f, XII, &l->p);
        harena_machinae_post(l->machinae, OMNIA, &l->h, &l->p, &l->m,
            &l->incolarum, l->priores, NIHIL, &l->elementa);
        memcpy(l->priores, l->p.athletae, magnitudo(l->priores));
        l->p.eventuum = ZEPHYRUM;
    }
}

interior vacuum
_creaturas_tollere (
    Ludus* l)
{
    i32 k;

    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
        l->p.creaturae[k].adest = FALSUM;
    }
}

interior PugnaCreatura*
_creaturam_ponere (
    Ludus* l,
      f32  x,
      f32  z)
{
    PugnaCreatura* c = &l->p.creaturae[SEDES];

    memset(c, ZEPHYRUM, magnitudo(*c));
    c->adest  = VERUM;
    c->id     = C;
    c->scala  = 1.0f;
    c->vita   = X;
    c->x      = x;
    c->z      = z;
    redde c;
}

/* eventus generis in gradibus @numerus */
interior i32
_eventus_gradibus (
                         Ludus* l,
                           i32  numerus,
    HarenaMachinaeEventusGenus  genus)
{
    i32 quot = ZEPHYRUM;
    i32 j;
    i32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        _gradus(l, I);
        per (j = ZEPHYRUM; j < l->machinae->eventuum; j++)
        {
            quot += l->machinae->eventus[j].genus == genus ? I
                : ZEPHYRUM;
        }
    }
    redde quot;
}

interior f32
_cosinus (
    constans HarenaValva* v)
{
    StereometriaVector d = stereometria_quaternio_vertere(
        v->situs.versio, stereometria_vector(1.0f, 0.0f, 0.0f));

    redde d.x * v->ad_x + d.z * v->ad_z;
}

/* athleta per medium valvae transit et ultra stat */
interior vacuum
_transire (
                   Ludus* l,
    constans HarenaValva* v,
                     f32* minimus)
{
    f32 n_x  = -v->ad_z;
    f32 n_z  = v->ad_x;
    f32 x    = v->cardo_x + v->ad_x * 0.9f;
    f32 z    = v->cardo_z + v->ad_z * 0.9f;
    i32 k;

    *minimus = 1.0f;
    per (k = ZEPHYRUM; k <= LX; k++)
    {
        f32 via = -3.0f + (f32)k * 0.1f;
        f32 c;

        l->p.athletae[ZEPHYRUM].x = x + n_x * via;
        l->p.athletae[ZEPHYRUM].z = z + n_z * via;
        _gradus(l, I);
        c         = _cosinus(v);
        *minimus  = c < *minimus ? c : *minimus;
    }
}

interior vacuum
_athletam_removere (
    Ludus* l)
{
    l->p.athletae[ZEPHYRUM].x      = 300.0f;
    l->p.athletae[ZEPHYRUM].actus  = PUGNA_LIBER;
}

/* athleta ante locum stat, hoc gradu ferit */
interior vacuum
_ferire (
    Ludus* l,
      f32  x,
      f32  z,
      f32  ante_x,
      f32  ante_z,
      i32  ictus)
{
    PugnaAthleta* a = &l->p.athletae[ZEPHYRUM];

    a->x          = x - ante_x;
    a->z          = z - ante_z;
    a->ante_x     = ante_x;
    a->ante_z     = ante_z;
    a->actus      = PUGNA_LIBER;
    a->percussit  = FALSUM;
    _gradus(l, I);
    a->actus      = PUGNA_FERIT;
    a->ictus      = ictus;
    a->percussit  = VERUM;
    _gradus(l, I);
}

interior vacuum
_sectio_struere (
    CredoContextus* c)
{
    i64 semen;
    i32 prava       = ZEPHYRUM;
    i32 valvarum    = ZEPHYRUM;
    i32 lucernarum  = ZEPHYRUM;
    i32 plurimae    = ZEPHYRUM;
    i32 k;

    (vacuum)c;
    CREDO_GRADUS("sola multa: valvae binae, portae et aulis nullae");
    per (semen = I; semen <= SOLA; semen++)
    {
        Piscina* communis  = _piscina;
            i32  ostia     = ZEPHYRUM;

        /* solum quodque memoriam suam reddit */
        _piscina = piscina_generare_dynamicum("solum", M * M);
        si (!_incipere(&_ludus, semen, OMNIA))
        {
            prava++;
        }
        alioquin
        {
            per (k = ZEPHYRUM; k < HARENA_HYPOGEUM_MURI; k++)
            {
                HarenaMurus m = harena_hypogeum_murus(&_ludus.h, k);

                ostia += m.adest && m.ostium && !m.porta && !m.amplum
                    ? I : ZEPHYRUM;
            }
            ostia = ostia * II > HARENA_MACHINAE_VALVAE
                ? HARENA_MACHINAE_VALVAE / II : ostia;
            prava += _ludus.machinae->valvarum != ostia * II ? I
                : ZEPHYRUM;
            prava += corpora_sani(harena_dolia_mundus(
                _ludus.h.corpora_doliorum)) ? ZEPHYRUM : I;
            valvarum    += _ludus.machinae->valvarum;
            lucernarum  += _ludus.machinae->lucernarum;
            plurimae    = _ludus.machinae->valvarum > plurimae
                ? _ludus.machinae->valvarum : plurimae;
        }
        piscina_destruere(_piscina);
        _piscina = communis;
    }
    CREDO_AEQUALIS_I32(prava, ZEPHYRUM);
    CREDO_MAIOR_I32(lucernarum, C);
    imprimere("valvae %u (plurimae %u), lucernae %u in solis %u\n",
        valvarum, plurimae, lucernarum, (i32)SOLA);

    CREDO_GRADUS("partes 0: nihil; idem semen: eadem");
    CREDO_VERUM(_incipere(&_ludus, SEMEN, ZEPHYRUM));
    CREDO_AEQUALIS_I32(_ludus.machinae->valvarum, ZEPHYRUM);
    CREDO_AEQUALIS_I32(_ludus.machinae->lucernarum, ZEPHYRUM);
    CREDO_VERUM(_incipere(&_ludus, SEMEN, L));
    CREDO_VERUM(_incipere(&_alter, SEMEN, L));
    CREDO_AEQUALIS_I32(_ludus.machinae->valvarum,
        _alter.machinae->valvarum);
}

interior vacuum
_sectio_valvae (
    CredoContextus* c)
{
          HarenaValva* v;
    HarenaDoliiStatus  dolium;
                  f32  minimus;
                  i32  k;

    (vacuum)c;
    CREDO_NECESSE(_incipere(&_ludus, SEMEN, OMNIA));
    _creaturas_tollere(&_ludus);
    _athletam_removere(&_ludus);
    CREDO_NECESSE(_ludus.machinae->valvarum > ZEPHYRUM);
    v = &_ludus.machinae->valvae[ZEPHYRUM];

    CREDO_GRADUS("nemo prope: clausa ad unguem manet");
    _gradus(&_ludus, C);
    CREDO_VERUM(v->clausa);
    CREDO_VERUM(_cosinus(v) > 0.9999f);

    CREDO_GRADUS("transeunti cedit, se claudit, mundus dormit");
    _transire(&_ludus, v, &minimus);
    CREDO_VERUM(minimus < 0.7f);
    CREDO_AEQUALIS_I32((i32)v->status, (i32)HARENA_MACHINA_PENDET);
    _athletam_removere(&_ludus);
    per (k = ZEPHYRUM; k < GRADUS_MAXIMI && !v->clausa; k++)
    {
        _gradus(&_ludus, I);
    }
    imprimere("aperta ad cosinum %.2f, clausa post gradus %u\n",
        (f64)minimus, k);
    CREDO_VERUM(k < 600u);
    _gradus(&_ludus, C);
    {
        CorporaNumeri n;

        corpora_numeri(harena_dolia_mundus(_ludus.h.corpora_doliorum),
            &n);
        CREDO_AEQUALIS_I32(n.vigilantia, ZEPHYRUM);
    }

    CREDO_GRADUS("cardo tenet: axis loco suo manet");
    CREDO_VERUM(fabs((f64)(v->situs.positio.x - v->cardo_x
        - v->ad_x * HARENA_VALVAE_LATITUDO * 0.5f)) < 0.01);
    CREDO_VERUM(fabs((f64)(v->situs.positio.z - v->cardo_z
        - v->ad_z * HARENA_VALVAE_LATITUDO * 0.5f)) < 0.01);

    CREDO_GRADUS("ictus eam iactat, creaturam post eam semel ferit");
    {
                  f32  x = v->cardo_x + v->ad_x;
                  f32  z = v->cardo_z + v->ad_z;
        PugnaCreatura* b = _creaturam_ponere(&_ludus, x
            - v->ad_z * 0.9f,
            z + v->ad_x * 0.9f);
        i32 quot;

        _ferire(&_ludus, x, z, -v->ad_z, v->ad_x, ZEPHYRUM);
        quot = _eventus_gradibus(&_ludus, XXX,
            HARENA_MACHINAE_VALVA_FERIT);
        CREDO_VERUM(quot >= I && quot <= II);
        CREDO_VERUM(b->vita < X && b->vita >= X - II);
        _creaturas_tollere(&_ludus);
    }

    CREDO_GRADUS("vis dolii avellit; procul nihil");
    {
        PugnaEventus* e = &_ludus.p.eventus[ZEPHYRUM];

        _athletam_removere(&_ludus);
        _gradus(&_ludus, C);
        memset(e, ZEPHYRUM, magnitudo(*e));
        e->genus           = PUGNA_EVENTUS_EXPLODIT;
        e->x               = v->situs.positio.x + v->ad_z * 4.0f;
        e->z               = v->situs.positio.z - v->ad_x * 4.0f;
        e->vis             = 3.5f;
        _ludus.p.eventuum  = I;
        _gradus(&_ludus, I);
        CREDO_AEQUALIS_I32((i32)v->status, (i32)HARENA_MACHINA_PENDET);
        e->x               = v->situs.positio.x + v->ad_z * 1.5f;
        e->z               = v->situs.positio.z - v->ad_x * 1.5f;
        _ludus.p.eventuum  = I;
        _gradus(&_ludus, I);
        CREDO_AEQUALIS_I32((i32)v->status, (i32)HARENA_MACHINA_SOLUTA);
        _gradus(&_ludus, CC);
        CREDO_VERUM(v->situs.positio.y < 0.75f);
        CREDO_VERUM(corpora_sani(harena_dolia_mundus(
            _ludus.h.corpora_doliorum)));
    }
    dolium = HARENA_DOLIUM_STAT;
    per (k = ZEPHYRUM; k < _ludus.h.doliorum; k++)
    {
        dolium = _ludus.h.dolia[k].status != HARENA_DOLIUM_STAT
            ? _ludus.h.dolia[k].status : dolium;
    }
    CREDO_AEQUALIS_I32((i32)dolium, (i32)HARENA_DOLIUM_STAT);
}

/* solum primum cum lucernis; pulpita et hiatus ibi non sunt */
interior b32
_cum_lucernis (
    Ludus* l)
{
    i64 semen;

    per (semen = I; semen <= C; semen++)
    {
        si (   _incipere(l, semen, OMNIA)
            && l->machinae->lucernarum > ZEPHYRUM)
        {
            _creaturas_tollere(l);
            _athletam_removere(l);
            redde VERUM;
        }
    }
    redde FALSUM;
}

interior vacuum
_sectio_lucernae (
    CredoContextus* c)
{
    HarenaLucerna* l;
    PugnaCreatura* b;
              f32  via = 0.0f;
              i32  k;

    (vacuum)c;
    CREDO_NECESSE(_cum_lucernis(&_ludus));
    l = &_ludus.machinae->lucernae[ZEPHYRUM];

    CREDO_GRADUS("ictus primus iactat; pendet et lenitur");
    _ferire(&_ludus, l->uncus_x, l->uncus_z, 0.0f, 1.0f, ZEPHYRUM);
    _athletam_removere(&_ludus);
    per (k = ZEPHYRUM; k < XC; k++)
    {
        f32 z = (f32)fabs((f64)(l->situs.positio.z - l->uncus_z));

        _gradus(&_ludus, I);
        via = z > via ? z : via;
    }
    CREDO_AEQUALIS_I32((i32)l->status, (i32)HARENA_MACHINA_PENDET);
    CREDO_VERUM(via > 0.3f && via < HARENA_LUCERNAE_CATENA + 0.02f);
    per (k = ZEPHYRUM; k < GRADUS_MAXIMI && !l->quieta; k++)
    {
        _gradus(&_ludus, I);
    }
    imprimere("lucerna ad %.2f iactata, quieta post gradus %u\n",
        (f64)via, k);
    CREDO_VERUM(l->quieta);

    CREDO_GRADUS("ictus secundus: volat, creaturam ferit, ignis manet");
    b = _creaturam_ponere(&_ludus, l->uncus_x, l->uncus_z + 2.2f);
    _ferire(&_ludus, l->uncus_x, l->uncus_z, 0.0f, 1.0f, ZEPHYRUM);
    CREDO_AEQUALIS_I32((i32)l->status, (i32)HARENA_MACHINA_SOLUTA);
    CREDO_AEQUALIS_I32(_eventus_gradibus(&_ludus, C,
        HARENA_MACHINAE_LUCERNA_FRANGITUR), I);
    CREDO_AEQUALIS_I32((i32)l->status, (i32)HARENA_MACHINA_ABEST);
    CREDO_VERUM(b->vita == VIII);
    {
        i32 maculae = ZEPHYRUM;

        per (k = ZEPHYRUM; k < PUGNA_ELEMENTA_MACULAE; k++)
        {
            maculae += _ludus.elementa.maculae[k].adest ? I : ZEPHYRUM;
        }
        CREDO_AEQUALIS_I32(maculae, I);
    }

    CREDO_GRADUS("ictus catenae ultimus statim solvit");
    l = &_ludus.machinae->lucernae[I];
    _creaturas_tollere(&_ludus);
    _ferire(&_ludus, l->uncus_x, l->uncus_z, 0.0f, 1.0f, II);
    CREDO_AEQUALIS_I32((i32)l->status, (i32)HARENA_MACHINA_SOLUTA);
}

/* ludus totus ab automato actus, cum machinis et sine */
interior i32
_cursus (
    Ludus* l,
      i64  semen,
      s32  partes,
     b32*  sani)
{
    i32 k;

    CREDO_NECESSE(_incipere(l, semen, partes));
    *sani = VERUM;
    per (k = ZEPHYRUM; k < 3600u; k++)
    {
        PugnaVoluntas v[PUGNA_ATHLETAE];

        memset(v, ZEPHYRUM, magnitudo(v));
        v[ZEPHYRUM] = harena_hypogeum_automaton(&l->h, &l->p, ZEPHYRUM);
        memcpy(l->priores, l->p.athletae, magnitudo(l->priores));
        harena_machinae_ante(l->machinae, partes, &l->h, &l->p);
        harena_hypogeum_gradi(&l->h, &l->p, &l->m, &l->incolarum, v,
            PUGNA_DT);
        harena_machinae_post(l->machinae, partes, &l->h, &l->p, &l->m,
            &l->incolarum, l->priores, NIHIL, &l->elementa);
        *sani = *sani && l->h.corpora_doliorum != NIHIL
            && (k % LX || corpora_sani(harena_dolia_mundus(
                l->h.corpora_doliorum)));
    }
    redde corpora_digestum(harena_dolia_mundus(l->h.corpora_doliorum));
}

interior vacuum
_sectio_cursus (
    CredoContextus* c)
{
    i64 semen;
    b32 sani;
    b32 alter_sani;

    (vacuum)c;
    CREDO_GRADUS("minuta tota: sana, bis eadem, nullus cardo fugit");
    per (semen = XX; semen < XXIV; semen++)
    {
        i32 a = _cursus(&_ludus, semen, OMNIA, &sani);
        i32 b = _cursus(&_alter, semen, OMNIA, &alter_sani);
        i32 k;

        CREDO_VERUM(sani && alter_sani);
        CREDO_AEQUALIS_I32(a, b);
        CREDO_VERUM(_ludus.p.athletae[ZEPHYRUM].x
            == _alter.p.athletae[ZEPHYRUM].x);
        per (k = ZEPHYRUM; k < _ludus.machinae->valvarum; k++)
        {
            constans HarenaValva* v = &_ludus.machinae->valvae[k];
                             f32  x = v->situs.positio.x - v->cardo_x;
                             f32  z = v->situs.positio.z - v->cardo_z;
                             f64  l = sqrt((f64)(x * x + z * z));

            CREDO_VERUM(v->status != HARENA_MACHINA_PENDET
                || fabs(l - HARENA_VALVAE_LATITUDO * 0.5) < 0.05);
        }
    }
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "struere",  _sectio_struere,  _parare, _purgare, NIHIL, NIHIL },
    { "valvae",   _sectio_valvae,   _parare, _purgare, NIHIL, NIHIL },
    { "lucernae", _sectio_lucernae, _parare, _purgare, NIHIL, NIHIL },
    { "cursus",   _sectio_cursus,   _parare, _purgare, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

integer
principale (vacuum)
{
    redde credo_suitam_currere("harena_machinae", SECTIONES);
}
