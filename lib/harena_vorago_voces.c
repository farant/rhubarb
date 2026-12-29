/* harena_vorago_voces.c - vide harena_vorago_voces.h */

#include "harena_vorago_voces.h"
#include "harena_vorago_campus.h"
#include "harena_vorago_sermones.h"
#include <math.h>
#include <string.h>

#define VISUS            5.0f    /* ultra oram: foramen notat */
#define VICINIA          3.6f  /* ultra oram: foramen quietum mirans */
#define LONGE            7.0f
#define QUIES_MIRA       100u    /* foramen tamdiu stat */
#define QUIETUM          0.012f  /* motus per gradum */
#define SILENTIUM        320u    /* cuiusque post vocem suam */
#define MORA             65u     /* omnium inter voces leves */
#define DURATIO          80u
#define DURATIO_LITTERAE III
#define CRESCENTIA       1.35f
#define OTII_SORS        500u    /* una ex tot, per gradum */
#define BULLAE_LATA      5.0f    /* tam propinquae se operiunt */
#define BULLAE_ALTA      2.2f
#define AULAE_PARS       1.45f   /* illic oculus longius abest */
#define VOX_ALTA         1.5f    /* supra pedes */
#define MINIMUM          1.2f    /* radius: foramen parvum */
#define INGENS           3.2f
#define AUDITUS          8.0f    /* tam prope: respondet */
#define AUDITUS_GIGANTIS 16.0f
#define INTERVALLUM      XX      /* gradus post colloquii partem */
#define LOQUENTIUM       IV      /* genera: signa HARENA_LOQUITUR_* */
#define NULLA            SERMONES_RES_NULLA
#define NEMO             (HARENA_VOX_GIGANTIS + GIGANTES_MAXIMI)

vacuum
harena_voces_incipere (
    HarenaVoragoVoces* v,
      SermonesMemoria* memoria,
                  i64  semen)
{
    memset(v, ZEPHYRUM, magnitudo(*v));
    v->memoria = memoria;
    sors_seminare(&v->sors, semen, XVII);
}

/* loquens HARENA_VOX_GIGANTIS + k: gigas k */
interior constans Gigas*
_gigas (
    constans HarenaVocesVisa* visa,
                         i32  loquens)
{
    i32 k = loquens - HARENA_VOX_GIGANTIS;

    redde visa->gigantes && k < visa->gigantes->numerus
        && visa->gigantes->singuli[k].adest
        ? &visa->gigantes->singuli[k] : NIHIL;
}

interior constans PugnaCreatura*
_creatura (
    constans HarenaVocesVisa* visa,
                         i32  k)
{
    i32 index;

    si (k >= HARENA_VOX_GIGANTIS)
    {
        constans Gigas* g = _gigas(visa, k);

        redde g ? &visa->pugna->creaturae[g->index] : NIHIL;
    }
    index = visa->scaena->creaturae[k];
    redde index != PUGNA_NEMO && visa->pugna->creaturae[index].adest
        ? &visa->pugna->creaturae[index] : NIHIL;
}

/* os loquentis; cadens supra foramen auditur */
interior vacuum
_locare (
                   HarenaVox* vox,
    constans HarenaVocesVisa* visa)
{
    constans PugnaCreatura* c = _creatura(visa, vox->loquens);
                       f32  altitudo;

    si (!c)
    {
        redde;                         /* ubi ultimum erat */
    }
    altitudo  = vox->loquens >= HARENA_VOX_GIGANTIS
        ? visa->gigas_altus : VOX_ALTA;
    vox->x = c->x;
    vox->y = (c->y > 0.0f ? c->y : 0.0f) + altitudo;
    vox->z = c->z;
}

/* colloquium solis cadentibus cedit */
interior HarenaVoxCausa
_gravitas (
    constans HarenaVoragoVoces* v,
                           i32  sedes)
{
    redde v->colloquium.sermo && v->colloquium.sedes == sedes
        ? HARENA_VOX_AMICUS : v->singulae[sedes].causa;
}

/* locus vocis novae in (@x, @z); HARENA_VOCES: nullus. Bulla vicina
 * levior cedit, gravior obstat */
interior i32
_sedem_quaerere (
    constans HarenaVoragoVoces* v,
      constans HarenaVocesVisa* visa,
                HarenaVoxCausa  causa,
                           i32  loquens,
                           f32  x,
                           f32  z)
{
    i32 sedes   = HARENA_VOCES;
    b32 vicina  = FALSUM;
    f32 pars    = visa->adsunt & HARENA_QUANDO_AULA ? AULAE_PARS
        : 1.0f;
    i32 k;

    per (k = ZEPHYRUM; k < HARENA_VOCES; k++)
    {
        constans HarenaVox* vox = &v->singulae[k];

        si (vox->adest && vox->loquens == loquens)
        {
            redde causa > _gravitas(v, k) ? k : HARENA_VOCES;
        }
        si (   vox->adest
            && (f32)fabs((f64)(vox->x - x)) < BULLAE_LATA * pars
            && (f32)fabs((f64)(vox->z - z)) < BULLAE_ALTA * pars)
        {
            si (causa <= _gravitas(v, k) || vicina)
            {
                redde HARENA_VOCES;
            }
            vicina  = VERUM;
            sedes   = k;
        }
        alioquin si (!vox->adest && !vicina)
        {
            sedes = k;
        }
    }
    per (k = ZEPHYRUM; sedes == HARENA_VOCES && k < HARENA_VOCES; k++)
    {
        si (_gravitas(v, k) < causa)
        {
            sedes = k;
        }
    }
    redde sedes;
}

interior i32
_signum (
    constans HarenaVocesVisa* visa,
                         i32  loquens)
{
    si (loquens >= HARENA_VOX_GIGANTIS)
    {
        redde _gigas(visa, loquens)->genus == GIGAS_TRUX
            ? HARENA_LOQUITUR_TRUX : HARENA_LOQUITUR_LAPIDEUS;
    }
    redde visa->scaena->res[loquens].genus == HARENA_RES_LIMAX
        ? HARENA_LOQUITUR_LIMAX : HARENA_LOQUITUR_SPORA;
}

/* stat, vigilat, loqui potest */
interior b32
_stat (
    constans HarenaVoragoVoces* v,
      constans HarenaVocesVisa* visa,
                           i32  k)
{
    si (k >= HARENA_VOX_GIGANTIS)
    {
        constans Gigas* g = _gigas(visa, k);

        redde g != NIHIL && !visa->cadunt[k - HARENA_VOX_GIGANTIS]
            && g->actus != GIGAS_DORMIT;
    }
    redde k < visa->scaena->numerus
        && visa->scaena->res[k].genus >= HARENA_RES_FORMAE
        && !v->cecidit[k]
        && visa->scaena->corpora[k].generatio == ZEPHYRUM
        && _creatura(visa, k) != NIHIL;
}

/* cuiusque generis proximus qui @loquens audiat. Redde: signa eorum */
interior i32
_socios_quaerere (
    constans HarenaVoragoVoces* v,
      constans HarenaVocesVisa* visa,
                           i32  loquens,
                           i32* socii)
{
    constans PugnaCreatura* c     = _creatura(visa, loquens);
                       i32  signa = ZEPHYRUM;
                       f32  proxima[LOQUENTIUM];
                       i32  k;

    per (k = ZEPHYRUM; k < NEMO; k++)
    {
        constans PugnaCreatura* d;
                           b32  magnus  = k >= HARENA_VOX_GIGANTIS
                               || loquens >= HARENA_VOX_GIGANTIS;
                           i32  signum;
                           i32  j = ZEPHYRUM;
                           f32  x;
                           f32  z;

        si (k == loquens || !_stat(v, visa, k))
        {
            perge;
        }
        d       = _creatura(visa, k);
        signum  = _signum(visa, k);
        x       = d->x - c->x;
        z       = d->z - c->z;
        x       = (f32)sqrt((f64)(x * x + z * z));
        dum (signum >> (j + I))
        {
            j++;
        }
        si (   x < (magnus ? AUDITUS_GIGANTIS : AUDITUS)
            && (!(signa & signum) || x < proxima[j]))
        {
            signa       |= signum;
            proxima[j]  = x;
            socii[j]    = k;
        }
    }
    redde signa;
}

/* signa quae nunc valent */
interior i32
_adsunt (
    constans HarenaVoragoVoces* v,
      constans HarenaVocesVisa* visa,
                           i32  loquens)
{
    i32 signa = visa->adsunt;
    i32 k;

    si (visa->in_solo && visa->radius > 0.0f)
    {
        signa |= visa->radius < MINIMUM ? HARENA_QUANDO_PARVUM
            : visa->radius > INGENS ? HARENA_QUANDO_INGENS : ZEPHYRUM;
    }
    per (k = ZEPHYRUM; k < visa->scaena->numerus; k++)
    {
        si (k != loquens && _stat(v, visa, k))
        {
            redde signa;
        }
    }
    redde signa | HARENA_QUANDO_SOLUS;
}

interior vacuum
_vocem_ponere (
           HarenaVoragoVoces* v,
    constans HarenaVocesVisa* visa,
                         i32  sedes,
                         i32  loquens,
              HarenaVoxCausa  causa,
          constans character* textus)
{
    HarenaVox* vox = &v->singulae[sedes];

    si (v->colloquium.sedes == sedes)
    {
        v->colloquium.sermo = NIHIL;     /* alius interrupit */
    }
    memset(vox, ZEPHYRUM, magnitudo(*vox));
    vox->adest     = VERUM;
    vox->cogitat   = _signum(visa, loquens) == HARENA_LOQUITUR_LIMAX;
    vox->causa     = causa;
    vox->loquens   = loquens;
    vox->textus    = textus;
    vox->duratio   = DURATIO + (i32)strlen(textus) * DURATIO_LITTERAE;
    _locare(vox, visa);
    v->mora = MORA;
    si (loquens < HARENA_VOX_GIGANTIS)
    {
        v->silet[loquens] = SILENTIUM;
    }
}

/* @res: de qua, aut SERMONES_RES_NULLA. FALSUM: tacet */
interior b32
_loqui (
           HarenaVoragoVoces* v,
    constans HarenaVocesVisa* visa,
                         i32  loquens,
              HarenaVoxCausa  causa,
                         i32  res)
{
    constans PugnaCreatura* c      = _creatura(visa, loquens);
                       b32  magnus = loquens >= HARENA_VOX_GIGANTIS;
                       b32  gravis = causa >= HARENA_VOX_TIMET;
            constans Sermo* tabula;
           SermonesPetitum  petitum;
                       i32  socii[LOQUENTIUM];
                       i32  numerus;
                       i32  index;
                       i32  sedes;
                       i32  j = ZEPHYRUM;

    si (   !c || (!gravis && v->mora > ZEPHYRUM)
        || (causa < HARENA_VOX_CADIT && !magnus
        && v->silet[loquens] > ZEPHYRUM))
    {
        redde FALSUM;
    }
    sedes = _sedem_quaerere(v, visa, causa, loquens, c->x, c->z);
    si (sedes == HARENA_VOCES)
    {
        redde FALSUM;
    }
    memset(&petitum, ZEPHYRUM, magnitudo(petitum));
    petitum.quis    = _signum(visa, loquens);
    petitum.causa   = (i32)causa;
    petitum.adsunt  = _adsunt(v, visa, loquens);
    petitum.res     = res;
    petitum.socii   = gravis ? ZEPHYRUM
        : _socios_quaerere(v, visa, loquens, socii);
    tabula  = harena_vorago_sermones(&numerus);
    index   = sermones_eligere(tabula, numerus, v->memoria, &petitum,
        &v->sors);
    si (index == SERMONES_NULLUS)
    {
        redde FALSUM;
    }
    sermones_audire(v->memoria, index);
    _vocem_ponere(v, visa, sedes, loquens, causa,
        tabula[index].partes[ZEPHYRUM]);
    si (tabula[index].respondet)
    {
        dum (!(tabula[index].respondet & petitum.socii & (1u << j)))
        {
            j++;
        }
        v->colloquium.sermo                 = &tabula[index];
        v->colloquium.pars                  = I;
        v->colloquium.sedes                 = sedes;
        v->colloquium.causa                 = causa;
        v->colloquium.loquentes[ZEPHYRUM]   = loquens;
        v->colloquium.loquentes[I]          = socii[j];
        v->mora = v->singulae[sedes].duratio + INTERVALLUM;
    }
    redde VERUM;
}

/* bulla colloquii finita est: alter respondet */
interior vacuum
_respondere (
           HarenaVoragoVoces* v,
    constans HarenaVocesVisa* visa)
{
        HarenaColloquium  colloquium = v->colloquium;
                     i32  loquens;
                     i32  sedes;
      constans character* textus;
    constans PugnaCreatura* c;

    si (!colloquium.sermo || v->singulae[colloquium.sedes].adest)
    {
        redde;
    }
    v->colloquium.sermo  = NIHIL;
    loquens  = colloquium.loquentes[colloquium.pars % II];
    textus   = colloquium.pars < SERMONES_PARTES
        ? colloquium.sermo->partes[colloquium.pars] : NIHIL;
    si (!textus || !_stat(v, visa, loquens))
    {
        redde;
    }
    c      = _creatura(visa, loquens);
    sedes  = _sedem_quaerere(v, visa, HARENA_VOX_AMICUS, loquens,
        c->x, c->z);
    si (sedes == HARENA_VOCES)
    {
        redde;
    }
    _vocem_ponere(v, visa, sedes, loquens, colloquium.causa, textus);
    colloquium.pars++;
    colloquium.sedes  = sedes;
    v->colloquium     = colloquium;
    v->mora = v->singulae[sedes].duratio + INTERVALLUM;
}

/* stans et foramini proxima, sed non ipsa cadens */
interior i32
_testis (
    constans HarenaVoragoVoces* v,
      constans HarenaVocesVisa* visa,
                           f32  limes)
{
    i32 testis = HARENA_VOX_GIGANTIS;
    i32 k;

    per (k = ZEPHYRUM; k < visa->scaena->numerus; k++)
    {
        constans PugnaCreatura* c;
                           f32  x;
                           f32  z;

        si (   visa->scaena->res[k].genus < HARENA_RES_FORMAE
            || v->silet[k] || v->cecidit[k]
            || !(c = _creatura(visa, k)))
        {
            perge;
        }
        x = c->x - visa->x;
        z = c->z - visa->z;
        x = (f32)sqrt((f64)(x * x + z * z)) - visa->radius;
        si (x < limes)
        {
            limes   = x;
            testis  = k;
        }
    }
    redde testis;
}

/* primus qui vigilat et stat; HARENA_VORAGO_RES + GIGANTES_MAXIMI:
 * nemo */
interior i32
_gigas_stans (
    constans HarenaVocesVisa* visa)
{
    i32 k;

    per (k = ZEPHYRUM; k < GIGANTES_MAXIMI; k++)
    {
        constans Gigas* g = _gigas(visa, HARENA_VOX_GIGANTIS + k);

        si (g && !visa->cadunt[k] && g->actus != GIGAS_DORMIT)
        {
            frange;
        }
    }
    redde HARENA_VOX_GIGANTIS + k;
}

interior vacuum
_devorata_dicere (
           HarenaVoragoVoces* v,
    constans HarenaVocesVisa* visa)
{
               i32 maxima  = ZEPHYRUM;
               f32 lata    = -1.0f;
    HarenaResGenus genus;
               i32 testis;
               i32 k;

    si (!visa->devoratio || !visa->devoratio->numerus)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < visa->devoratio->numerus; k++)
    {
        i32 index  = visa->devoratio->indices[k];
        f32 l      = harena_res_latitudo(visa->devoratae[index].genus);

        si (l > lata)
        {
            lata    = l;
            maxima  = index;
        }
    }
    genus   = visa->devoratae[maxima].genus;
    testis  = _gigas_stans(visa);
    /* gigas de saxo suo semper, trux de ceteris interdum */
    si (   _gigas(visa, testis) && (genus == HARENA_RES_SAXUM
        || (_gigas(visa, testis)->genus == GIGAS_TRUX
        && !sors_intra(&v->sors, III)))
        && _loqui(v, visa, testis, HARENA_VOX_RES, (i32)genus))
    {
        redde;
    }
    testis = _testis(v, visa, LONGE * 2.0f);
    si (testis != HARENA_VOX_GIGANTIS)
    {
        (vacuum)_loqui(v, visa, testis, genus >= HARENA_RES_FORMAE
            ? HARENA_VOX_AMICUS : HARENA_VOX_RES, (i32)genus);
    }
}

interior vacuum
_singulam_curare (
           HarenaVoragoVoces* v,
    constans HarenaVocesVisa* visa,
                         i32  k)
{
    constans PugnaCreatura* c = _creatura(visa, k);
                       f32  x;
                       f32  z;

    v->silet[k] -= v->silet[k] > ZEPHYRUM;
    si (!c || v->cecidit[k])
    {
        redde;
    }
    si (visa->scaena->corpora[k].generatio != ZEPHYRUM)
    {
        v->cecidit[k] = VERUM;
        (vacuum)_loqui(v, visa, k, HARENA_VOX_CADIT, NULLA);
        redde;
    }
    x = c->x - visa->x;
    z = c->z - visa->z;
    x = (f32)sqrt((f64)(x * x + z * z)) - visa->radius;
    si (!(visa->radius > 0.0f) || (visa->in_solo && x > LONGE))
    {
        si (!sors_intra(&v->sors, OTII_SORS))
        {
            (vacuum)_loqui(v, visa, k, HARENA_VOX_OTIUM, NULLA);
        }
    }
    alioquin si (c->ducitur)
    {
        (vacuum)_loqui(v, visa, k, HARENA_VOX_TIMET, NULLA);
        v->notavit[k] = VERUM;
    }
    alioquin si (!v->notavit[k] && x < VISUS)
    {
        v->notavit[k] = _loqui(v, visa, k, HARENA_VOX_NOTAT, NULLA);
    }
    alioquin si (v->quies > QUIES_MIRA && x < VICINIA)
    {
        (vacuum)_loqui(v, visa, k, HARENA_VOX_MANET, NULLA);
    }
}

interior vacuum
_gigantem_curare (
           HarenaVoragoVoces* v,
    constans HarenaVocesVisa* visa,
                         i32  k)
{
    constans Gigas* g = _gigas(visa, HARENA_VOX_GIGANTIS + k);

    si (!g)
    {
        redde;
    }
    si (visa->cadunt[k] && !v->gigas_cecidit[k])
    {
        i32 frater = _gigas_stans(visa);

        v->gigas_cecidit[k] = VERUM;
        (vacuum)_loqui(v, visa, HARENA_VOX_GIGANTIS + k,
            HARENA_VOX_CADIT, NULLA);
        (vacuum)_loqui(v, visa, frater, HARENA_VOX_AMICUS, NULLA);
    }
    alioquin si (!v->gigas_notavit[k] && g->actus != GIGAS_DORMIT)
    {
        v->gigas_notavit[k] = _loqui(v, visa, HARENA_VOX_GIGANTIS + k,
            HARENA_VOX_NOTAT, NULLA);
    }
}

vacuum
harena_voces_gradi (
           HarenaVoragoVoces* v,
    constans HarenaVocesVisa* visa)
{
    f32 x = visa->x - v->foramen_x;
    f32 z = visa->z - v->foramen_z;
    b32 finitae = FALSUM;
    i32 k;

    v->mora -= v->mora > ZEPHYRUM;
    v->quies = visa->radius > 0.0f && x * x + z * z < QUIETUM * QUIETUM
        ? v->quies + I : ZEPHYRUM;
    v->foramen_x = visa->x;
    v->foramen_z = visa->z;
    per (k = ZEPHYRUM; k < HARENA_VOCES; k++)
    {
        HarenaVox* vox = &v->singulae[k];

        si (vox->adest)
        {
            vox->adest = ++vox->gradus < vox->duratio;
            _locare(vox, visa);
            finitae |= !vox->adest;
        }
    }
    si (finitae)
    {
        _respondere(v, visa);
    }
    per (k = ZEPHYRUM; k < GIGANTES_MAXIMI; k++)
    {
        _gigantem_curare(v, visa, k);
    }
    _devorata_dicere(v, visa);
    /* foramen novum, minutum aut adhuc ieiunum: mensura nova */
    v->pastum |= visa->devoratio && visa->devoratio->numerus;
    si (visa->radius < v->radius_dictus * 0.5f)
    {
        v->pastum = FALSUM;
    }
    si (   !v->pastum
        || visa->radius < v->radius_dictus * 0.5f)
    {
        v->radius_dictus = visa->radius;
    }
    alioquin si (visa->radius > v->radius_dictus * CRESCENTIA)
    {
        b32 dictum = _loqui(v, visa, _gigas_stans(visa),
            HARENA_VOX_CRESCIT, NULLA);

        k = _testis(v, visa, LONGE);
        si (   dictum || (k != HARENA_VOX_GIGANTIS
            && _loqui(v, visa, k, HARENA_VOX_CRESCIT, NULLA)))
        {
            v->radius_dictus = visa->radius;
        }
    }
    per (k = ZEPHYRUM; k < visa->scaena->numerus; k++)
    {
        si (visa->scaena->res[k].genus >= HARENA_RES_FORMAE)
        {
            _singulam_curare(v, visa, k);
        }
    }
}
