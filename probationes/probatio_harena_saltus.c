/* probatio_harena_saltus.c - solum a latere: campi ex semine omnes
 * perfici possunt; casus, lucernae, corda, lusores duo */

#include "latina.h"
#include "credo.h"
#include "harena_saltus.h"
#include "harena_saltus_campus.h"
#include "piscina.h"
#include "pugna.h"
#include <string.h>

#define DIMIDIUM   10.0f
#define SEMINA     VI
#define PROFUNDUM  XII

nomen structura {
     HarenaSaltus saltus;
            Pugna pugna;
       PugnaMores mores;
    PugnaVoluntas v[PUGNA_ATHLETAE];
} Res;

interior Res*
_parare (
    CredoContextus* c,
               i64  semen,
               s32  profunditas,
               i32  athletarum)
{
    Res* r = (Res*)piscina_allocare_ordinatum(c->piscina, magnitudo(*r),
        VIII);

    memset(r, ZEPHYRUM, magnitudo(*r));
    r->mores = pugna_mores_ordinarii();
    pugna_incipere(&r->pugna, &r->mores, 16.0f, 12.0f, athletarum, XI);
    CREDO_VERUM(harena_saltus_incipere(&r->saltus, &r->pugna,
        &r->mores, semen, profunditas, c->piscina));
    redde r;
}

interior vacuum
_gradi (
    Res* r,
    i32  numerus)
{
    i32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        harena_saltus_gradi(&r->saltus, &r->pugna, &r->mores, r->v,
            DIMIDIUM);
    }
}

interior b32
_eventus_adest (
          constans Pugna* p,
       PugnaEventusGenus  genus)
{
    i32 k;

    per (k = ZEPHYRUM; k < p->eventuum; k++)
    {
        si (p->eventus[k].genus == genus)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* lusorem in spinas primas ponit */
interior vacuum
_in_spinas (
    Res* r,
    i32  lusor)
{
    i32 k;

    per (k = ZEPHYRUM; k < r->saltus.campus.numerus; k++)
    {
        constans SaltatorRes* res = &r->saltus.campus.res[k];

        si (res->genus == SALTATOR_PERICULUM)
        {
            saltator_lusor_ponere(&r->saltus.ludi[lusor].lusor, res->x,
                res->y + 0.2f);
            redde;
        }
    }
}

/* lucerna @quota ab I; index rei */
interior i32
_lucerna (
    constans Res* r,
             i32  quota)
{
    i32 k;

    per (k = ZEPHYRUM; k < r->saltus.campus.numerus; k++)
    {
        si (   r->saltus.campus.res[k].genus == SALTATOR_STATIO
            && --quota                       == ZEPHYRUM)
        {
            redde k;
        }
    }
    redde ZEPHYRUM;
}

interior vacuum
_ad_rem (
    Res* r,
    i32  lusor,
    i32  index)
{
    constans SaltatorRes* res = &r->saltus.campus.res[index];

    saltator_lusor_ponere(&r->saltus.ludi[lusor].lusor, res->x, res->y);
}

/* via inventa in LUDO IPSO iteratur: sine casu ad scalam pervenit */
interior vacuum
_sectio_campi_perficiuntur (
    CredoContextus* c)
{
    i32 semen;
    s32 profunditas;

    per (semen = I; semen <= SEMINA; semen++)
    {
        per (profunditas = II; profunditas <= PROFUNDUM;
            profunditas += V)
        {
            Res* r = _parare(c, (i64)semen, profunditas, I);
            i32  k;

            per (k = ZEPHYRUM; k < HARENA_SALTUS_VIA_MAXIMA
                && r->saltus.finis == ZEPHYRUM; k++)
            {
                r->v[ZEPHYRUM] = harena_saltus_automaton(&r->saltus);
                _gradi(r, I);
            }
            CREDO_VERUM(r->saltus.finis > ZEPHYRUM);
            CREDO_AEQUALIS_I32(r->saltus.ludi[ZEPHYRUM].mortes,
                ZEPHYRUM);
            CREDO_AEQUALIS_S32(r->pugna.athletae[ZEPHYRUM].vita,
                r->mores.vita);
            CREDO_FALSUM(harena_saltus_peractum(&r->saltus));
            _gradi(r, HARENA_SALTUS_FINIS);
            CREDO_VERUM(harena_saltus_peractum(&r->saltus));
        }
    }
}

interior vacuum
_sectio_semen_idem (
    CredoContextus* c)
{
    SaltatorCampus* a = (SaltatorCampus*)piscina_allocare_ordinatum(
        c->piscina, magnitudo(*a), VIII);
    SaltatorCampus* b = (SaltatorCampus*)piscina_allocare_ordinatum(
        c->piscina, magnitudo(*b), VIII);

    harena_saltus_campum_generare(VII, III, ZEPHYRUM, a);
    harena_saltus_campum_generare(VII, III, ZEPHYRUM, b);
    CREDO_VERUM(memcmp(a, b, magnitudo(*a)) == ZEPHYRUM);
    harena_saltus_campum_generare(VIII, III, ZEPHYRUM, b);
    CREDO_FALSUM(memcmp(a, b, magnitudo(*a)) == ZEPHYRUM);
    harena_saltus_campum_generare(VII, IV, ZEPHYRUM, b);
    CREDO_FALSUM(memcmp(a, b, magnitudo(*a)) == ZEPHYRUM);
}

/* campus fractus agnoscitur: iudex non semper VERUM dicit */
interior vacuum
_sectio_campus_fractus (
    CredoContextus* c)
{
    SaltatorCampus* campus = (SaltatorCampus*)
        piscina_allocare_ordinatum(c->piscina, magnitudo(*campus),
            VIII);
    SaltatorMores corporis = harena_saltus_mores_corporis();
              i32 k;

    corporis.saltus_aeris = I;
    harena_saltus_campum_generare(VII, III, ZEPHYRUM, campus);
    per (k = ZEPHYRUM; k < campus->numerus; k++)
    {
        si (campus->res[k].genus == SALTATOR_META)
        {
            campus->res[k].y += 30.0f;
        }
    }
    CREDO_FALSUM(harena_saltus_campum_probare(campus, &corporis,
        c->piscina, NIHIL));
}

/* altitudo summa cum clavis in summo quoque denuo premitur */
interior f32
_altitudo (
    Res* r,
    i32  pressurae)
{
    constans PugnaAthleta* a     = &r->pugna.athletae[ZEPHYRUM];
                      f32  imum;
                      f32  summa;
                      i32  k;

    memset(r->v, ZEPHYRUM, magnitudo(r->v));
    _gradi(r, XL);
    imum   = a->y;
    summa  = a->y;
    CREDO_VERUM(a->in_solo);
    per (k = ZEPHYRUM; k < CCC; k++)
    {
        si (r->v[ZEPHYRUM].saltus && a->vy < 0.0f)
        {
            r->v[ZEPHYRUM].saltus = FALSUM;
        }
        alioquin si (   pressurae > ZEPHYRUM
                     && (a->in_solo || a->vy < 0.0f))
        {
            pressurae--;
            r->v[ZEPHYRUM].saltus = VERUM;
        }
        _gradi(r, I);
        summa = a->y > summa ? a->y : summa;
        si (a->in_solo && k > V)
        {
            frange;
        }
    }
    CREDO_AEQUALIS_I32(a->saltus_usi, ZEPHYRUM);
    redde summa - imum;
}

/* res emptae a latere quoque valent */
interior vacuum
_sectio_auctus (
    CredoContextus* c)
{
             Res* r = _parare(c, III, II, I);
    PugnaAthleta* a = &r->pugna.athletae[ZEPHYRUM];
             f32  solita;
             f32  alta;

    CREDO_GRADUS("saltus in aere unus solitus, pinna alterum addit");
    solita  = _altitudo(r, I);
    alta    = _altitudo(r, IV);
    CREDO_VERUM(alta > solita * 1.8f && alta < solita * 2.05f);
    a->saltus_additi  = I;
    alta              = _altitudo(r, IV);
    CREDO_VERUM(alta > solita * 2.6f && alta < solita * 3.05f);

    CREDO_GRADUS("caligae altitudinem augent");
    a->saltus_additi  = ZEPHYRUM;
    a->saltus_auctus  = 0.5f;
    alta              = _altitudo(r, I);
    CREDO_VERUM(alta > solita * 1.45f && alta < solita * 1.55f);

    CREDO_GRADUS("calcei celeritatem augent");
    a->saltus_auctus = 0.0f;
    a->cursus_auctus = 0.6f;
    r->v[ZEPHYRUM].x = 1.0f;
    _gradi(r, XII);
    CREDO_VERUM(a->vx > 12.7f && a->vx < 12.9f);
}

/* omnibus emptis machina campos etiam perficit */
interior vacuum
_sectio_aucti_perficiunt (
    CredoContextus* c)
{
    i32 semen;
    i32 k;

    per (semen = I; semen <= SEMINA; semen++)
    {
                 Res* r = _parare(c, (i64)semen, (s32)semen + I, I);
        PugnaAthleta* a = &r->pugna.athletae[ZEPHYRUM];

        a->saltus_additi = III;
        a->saltus_auctus = 0.5f;
        a->cursus_auctus = 0.9f;
        CREDO_VERUM(harena_saltus_incipere(&r->saltus, &r->pugna,
            &r->mores, (i64)semen, (s32)semen + I, c->piscina));
        per (k = ZEPHYRUM; k < HARENA_SALTUS_VIA_MAXIMA
            && r->saltus.finis == ZEPHYRUM; k++)
        {
            r->v[ZEPHYRUM] = harena_saltus_automaton(&r->saltus);
            _gradi(r, I);
        }
        CREDO_VERUM(r->saltus.finis > ZEPHYRUM);
        CREDO_AEQUALIS_I32(r->saltus.ludi[ZEPHYRUM].mortes, ZEPHYRUM);
    }
}

interior vacuum
_sectio_casus (
    CredoContextus* c)
{
    Res* r        = _parare(c, III, II, I);
    i32  lucerna  = _lucerna(r, I);
    s32  vita     = r->pugna.athletae[ZEPHYRUM].vita;

    _ad_rem(r, ZEPHYRUM, lucerna);
    _gradi(r, I);
    CREDO_AEQUALIS_I32(r->saltus.statio, lucerna);
    _in_spinas(r, ZEPHYRUM);
    _gradi(r, I);
    CREDO_AEQUALIS_S32(r->pugna.athletae[ZEPHYRUM].vita, vita - I);
    CREDO_VERUM(_eventus_adest(&r->pugna, PUGNA_EVENTUS_LAEDITUR));
    CREDO_VERUM(r->pugna.athletae[ZEPHYRUM].tutum > 0.0f);
    CREDO_VERUM(r->pugna.athletae[ZEPHYRUM].x
        == r->saltus.campus.res[lucerna].x);
    CREDO_AEQUALIS_S32((s32)r->pugna.exitus, (s32)PUGNA_PUGNATUR);
    /* vitae omnes: iacet, deinde ab eadem lucerna plenus */
    dum (r->pugna.athletae[ZEPHYRUM].vita > ZEPHYRUM)
    {
        _in_spinas(r, ZEPHYRUM);
        _gradi(r, I);
    }
    CREDO_AEQUALIS_S32((s32)r->pugna.exitus, (s32)PUGNA_PERDITA);
    CREDO_AEQUALIS_S32((s32)r->pugna.athletae[ZEPHYRUM].actus,
        (s32)PUGNA_IACET);
    harena_saltus_resurgere(&r->saltus, &r->pugna, &r->mores);
    CREDO_AEQUALIS_S32(r->pugna.athletae[ZEPHYRUM].vita,
        r->mores.vita);
    CREDO_AEQUALIS_S32((s32)r->pugna.exitus, (s32)PUGNA_PUGNATUR);
    CREDO_VERUM(r->pugna.athletae[ZEPHYRUM].x
        == r->saltus.campus.res[lucerna].x);
}

/* oculus post casum labitur; baculus oblique pulsus non tardat; vis
 * descensus celeritatem dicit */
interior vacuum
_sectio_sensus (
    CredoContextus* c)
{
    Res* r = _parare(c, III, II, I);
    f32  prior;
    f32  vis = 0.0f;
    i32  k;
    i32  j;

    CREDO_GRADUS("baculus oblique pulsus celeritatem totam dat");
    _gradi(r, V);
    r->v[ZEPHYRUM].x = 0.75f;
    _gradi(r, X);
    CREDO_VERUM(r->saltus.ludi[ZEPHYRUM].lusor.vx > 7.9f);
    r->v[ZEPHYRUM].x = 0.0f;
    _gradi(r, X);
    r->v[ZEPHYRUM].x = 0.35f;
    _gradi(r, X);
    CREDO_VERUM(r->saltus.ludi[ZEPHYRUM].lusor.vx > 1.5f
        && r->saltus.ludi[ZEPHYRUM].lusor.vx < 4.0f);

    CREDO_GRADUS("saltus et descensus vim suam nuntiant");
    memset(r->v, ZEPHYRUM, magnitudo(r->v));
    _gradi(r, XX);
    r->v[ZEPHYRUM].saltus = VERUM;
    _gradi(r, I);
    CREDO_VERUM(_eventus_adest(&r->pugna, PUGNA_EVENTUS_SALIT));
    CREDO_VERUM(r->pugna.eventus[ZEPHYRUM].vis == 1.0f);
    per (k = ZEPHYRUM; k < C && vis == 0.0f; k++)
    {
        _gradi(r, I);
        per (j = ZEPHYRUM; j < r->pugna.eventuum; j++)
        {
            vis = r->pugna.eventus[j].genus == PUGNA_EVENTUS_DESCENDIT
                ? r->pugna.eventus[j].vis : vis;
        }
    }
    CREDO_VERUM(vis > 12.0f && vis <= 20.0f);

    CREDO_GRADUS("post casum oculus ad lucernam labitur");
    memset(r->v, ZEPHYRUM, magnitudo(r->v));
    _in_spinas(r, ZEPHYRUM);
    r->saltus.ludi[ZEPHYRUM].oculus.x += 9.0f;
    r->saltus.oculus_x = r->saltus.ludi[ZEPHYRUM].oculus.x;
    prior = r->saltus.oculus_x;
    _gradi(r, I);
    CREDO_VERUM(r->saltus.ludi[ZEPHYRUM].mortes == I);
    CREDO_VERUM(r->saltus.oculus_x - prior < 1.0f
        && prior - r->saltus.oculus_x < 1.0f);
    _gradi(r, LX);
    CREDO_VERUM(r->saltus.oculus_x
        - r->saltus.ludi[ZEPHYRUM].oculus.x < 0.05f);
}

/* bullam fugae semel premere et @gradus agere */
interior vacuum
_fugere (
    Res* r,
    i32  gradus)
{
    r->v[ZEPHYRUM].fuga = VERUM;
    _gradi(r, I);
    r->v[ZEPHYRUM].fuga = FALSUM;
    _gradi(r, gradus);
}

interior vacuum
_sectio_fuga (
    CredoContextus* c)
{
              Res* r = _parare(c, III, II, I);
     PugnaAthleta* a = &r->pugna.athletae[ZEPHYRUM];
    SaltatorLusor* l = &r->saltus.ludi[ZEPHYRUM].lusor;
              f32  x;
              f32  y;
              s32  vita = a->vita;
              i32  k;

    CREDO_GRADUS("in aere recta it, altitudine servata");
    saltator_lusor_ponere(l, 2.0f, 30.0f);
    _gradi(r, XX);
    x = a->x;
    y = a->y;
    _fugere(r, ZEPHYRUM);
    CREDO_VERUM(_eventus_adest(&r->pugna, PUGNA_EVENTUS_FUGIT));
    CREDO_AEQUALIS_S32((s32)a->actus, (s32)PUGNA_FUGIT);
    _gradi(r, X);
    CREDO_VERUM(a->y == y);
    CREDO_VERUM(a->x - x > r->mores.fuga_celeritas * PUGNA_DT * 10.5f);
    _gradi(r, X);
    CREDO_AEQUALIS_S32((s32)a->actus, (s32)PUGNA_LIBER);
    CREDO_VERUM(a->y < y);
    CREDO_VERUM(a->vx <= r->saltus.ludi[ZEPHYRUM].mores.celeritas);

    CREDO_GRADUS("semel in aere, etiam mora finita");
    saltator_lusor_ponere(l, 2.0f, 60.0f);
    _gradi(r, XX);
    CREDO_VERUM(a->fugae_mora == 0.0f);
    _fugere(r, XXX);
    CREDO_VERUM(a->fugae_mora < 0.01f);
    _fugere(r, ZEPHYRUM);
    CREDO_FALSUM(a->actus == PUGNA_FUGIT);

    CREDO_GRADUS("fuga addita iterum in aere, et consumitur");
    _gradi(r, XX);
    a->fugae_additae = I;
    a->fugae_paratae = I;
    _fugere(r, ZEPHYRUM);
    CREDO_AEQUALIS_S32((s32)a->actus, (s32)PUGNA_FUGIT);
    CREDO_AEQUALIS_I32(a->fugae_paratae, ZEPHYRUM);
    _gradi(r, XX);
    _fugere(r, ZEPHYRUM);
    CREDO_FALSUM(a->actus == PUGNA_FUGIT);
    a->fugae_additae = ZEPHYRUM;

    CREDO_GRADUS("saltus fugam abrumpit, impetus non manet");
    r = _parare(c, III, II, I);
    a = &r->pugna.athletae[ZEPHYRUM];
    l = &r->saltus.ludi[ZEPHYRUM].lusor;
    _gradi(r, XX);
    CREDO_VERUM(a->in_solo);
    _fugere(r, II);
    CREDO_AEQUALIS_S32((s32)a->actus, (s32)PUGNA_FUGIT);
    CREDO_VERUM(a->in_solo);
    r->v[ZEPHYRUM].saltus = VERUM;
    _gradi(r, II);
    CREDO_VERUM(a->vy > 5.0f);
    CREDO_AEQUALIS_S32((s32)a->actus, (s32)PUGNA_LIBER);
    CREDO_VERUM(a->vx <= r->saltus.ludi[ZEPHYRUM].mores.celeritas);

    CREDO_GRADUS("spinae fugientem laedunt");
    memset(r->v, ZEPHYRUM, magnitudo(r->v));
    _gradi(r, C);
    vita                 = a->vita;
    r->v[ZEPHYRUM].fuga  = VERUM;
    _in_spinas(r, ZEPHYRUM);
    _gradi(r, I);
    CREDO_AEQUALIS_S32(a->vita, vita - I);
    CREDO_AEQUALIS_S32((s32)a->actus, (s32)PUGNA_LIBER);
    CREDO_VERUM(l->fuga == 0.0f);

    CREDO_GRADUS("fuga petita in quiete non fit");
    r->v[ZEPHYRUM].fuga = FALSUM;
    _gradi(r, I);
    r->v[ZEPHYRUM].fuga = VERUM;
    per (k = ZEPHYRUM; k < III; k++)
    {
        _gradi(r, I);
        CREDO_FALSUM(a->actus == PUGNA_FUGIT);
    }
}

interior vacuum
_sectio_cor (
    CredoContextus* c)
{
    Res* r = _parare(c, III, II, II);
    i32  k;

    per (k = ZEPHYRUM; r->saltus.campus.res[k].genus != SALTATOR_NUMMUS;
        k++)
    {
        CREDO_VERUM(k + I < r->saltus.campus.numerus);
    }
    r->pugna.athletae[I].vita = I;
    _ad_rem(r, I, k);
    _gradi(r, I);
    CREDO_AEQUALIS_S32(r->pugna.athletae[I].vita, II);
    CREDO_VERUM(_eventus_adest(&r->pugna, PUGNA_EVENTUS_SANAT));
    /* semel: nec primus idem cor capit */
    r->pugna.athletae[ZEPHYRUM].vita = I;
    _ad_rem(r, ZEPHYRUM, k);
    _gradi(r, I);
    CREDO_AEQUALIS_S32(r->pugna.athletae[ZEPHYRUM].vita, I);
}

interior vacuum
_sectio_duo (
    CredoContextus* c)
{
    Res* r = _parare(c, V, II, I);
    i32  k;

    harena_saltus_socium_ponere(&r->saltus, &r->pugna, &r->mores,
        VERUM);
    CREDO_AEQUALIS_I32(r->pugna.athletarum, II);
    CREDO_VERUM(r->pugna.athletae[I].x
        == r->pugna.athletae[ZEPHYRUM].x);
    _gradi(r, X);
    /* vectores ambobus iidem */
    CREDO_VERUM(memcmp(r->saltus.ludi[ZEPHYRUM].capsae,
        r->saltus.ludi[I].capsae, magnitudo(r->saltus.ludi[I].capsae))
        == ZEPHYRUM);
    /* secundus iacet, primus prope stans levat */
    r->pugna.athletae[I].vita = I;
    _in_spinas(r, I);
    _gradi(r, I);
    CREDO_AEQUALIS_S32((s32)r->pugna.athletae[I].actus,
        (s32)PUGNA_IACET);
    CREDO_AEQUALIS_S32((s32)r->pugna.exitus, (s32)PUGNA_PUGNATUR);
    _gradi(r, CXXV);
    CREDO_AEQUALIS_S32(r->pugna.athletae[I].vita, II);
    CREDO_AEQUALIS_S32((s32)r->pugna.athletae[I].actus,
        (s32)PUGNA_LIBER);
    /* primus longe praecedit: secundus sine damno sequitur */
    _ad_rem(r, ZEPHYRUM, _lucerna(r, III));
    k = r->saltus.ludi[I].mortes;
    _gradi(r, II);
    CREDO_AEQUALIS_I32(r->saltus.statio, _lucerna(r, III));
    CREDO_VERUM(r->pugna.athletae[ZEPHYRUM].x
        - r->pugna.athletae[I].x < HARENA_SALTUS_DISTANTIA);
    CREDO_AEQUALIS_S32(r->pugna.athletae[I].vita, II);
    CREDO_AEQUALIS_I32(r->saltus.ludi[I].mortes, k);
    /* abit: solus pergit */
    harena_saltus_socium_ponere(&r->saltus, &r->pugna, &r->mores,
        FALSUM);
    CREDO_AEQUALIS_I32(r->pugna.athletarum, I);
}

interior vacuum
_sectio_frequentia (
    CredoContextus* c)
{
    s32 per_sola;
    s32 p;

    (vacuum)c;
    CREDO_FALSUM(harena_saltus_solum_est(III, I));
    CREDO_VERUM(harena_saltus_solum_est(III, II));
    CREDO_FALSUM(harena_saltus_solum_est(III, IV));
    CREDO_VERUM(harena_saltus_solum_est(III, V));
    CREDO_VERUM(harena_saltus_solum_est(III, VIII));
    per (p = I; p <= XX; p++)
    {
        CREDO_FALSUM(harena_saltus_solum_est(ZEPHYRUM, p));
        per (per_sola = I; per_sola <= IX; per_sola++)
        {
            CREDO_FALSUM(harena_saltus_solum_est(per_sola, p * III));
        }
    }
}

/* vitae ex solo priore manent */
interior vacuum
_sectio_vitae_manent (
    CredoContextus* c)
{
    Res* r = _parare(c, III, II, II);

    r->pugna.athletae[ZEPHYRUM].vita  = II;
    r->pugna.athletae[I].vita         = III;
    CREDO_VERUM(harena_saltus_incipere(&r->saltus, &r->pugna,
        &r->mores, IV, V, c->piscina));
    CREDO_AEQUALIS_S32(r->pugna.athletae[ZEPHYRUM].vita, II);
    CREDO_AEQUALIS_S32(r->pugna.athletae[I].vita, III);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "campi", _sectio_campi_perficiuntur, NIHIL, NIHIL, NIHIL, NIHIL },
    { "semen", _sectio_semen_idem, NIHIL, NIHIL, NIHIL, NIHIL },
    { "fractus", _sectio_campus_fractus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "auctus", _sectio_auctus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "aucti", _sectio_aucti_perficiunt, NIHIL, NIHIL, NIHIL, NIHIL },
    { "casus", _sectio_casus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "sensus", _sectio_sensus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "fuga", _sectio_fuga, NIHIL, NIHIL, NIHIL, NIHIL },
    { "cor", _sectio_cor, NIHIL, NIHIL, NIHIL, NIHIL },
    { "duo", _sectio_duo, NIHIL, NIHIL, NIHIL, NIHIL },
    { "vitae", _sectio_vitae_manent, NIHIL, NIHIL, NIHIL, NIHIL },
    { "frequentia", _sectio_frequentia, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("harena_saltus", SECTIONES);
}
