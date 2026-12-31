/* probatio_harena_carrus.c - solum in carro: viae omnes perfici
 * possunt; casus, saxa, glandes, lusores duo */

#include "latina.h"
#include "credo.h"
#include "harena_carrus.h"
#include "harena_carrus_campus.h"
#include "harena_saltus.h"
#include "piscina.h"
#include "pugna.h"
#include <string.h>

#define SEMINA    XX
#define PROFUNDUM XVI
#define GRADUS_MAXIMI 14000u

/* quot gradus bulla teneatur */
hic_manens constans i32 TENTI[V] = { III, XX, XXXIII,
    HARENA_CARRUS_TENENDI_SUMMUM, HARENA_CARRUS_TENENDI_SUMMUM + XX };

nomen structura {
     HarenaCarrus carrus;
            Pugna pugna;
       PugnaMores mores;
    PugnaVoluntas v[PUGNA_ATHLETAE];
              b32 automaton[PUGNA_ATHLETAE];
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
    CREDO_VERUM(harena_carrus_incipere(&r->carrus, &r->pugna,
        &r->mores, semen, profunditas, c->piscina));
    redde r;
}

interior vacuum
_gradus (
    Res* r)
{
    i32 k;

    per (k = ZEPHYRUM; k < PUGNA_ATHLETAE; k++)
    {
        si (r->automaton[k])
        {
            r->v[k] = harena_carrus_automaton(&r->carrus, k);
        }
    }
    harena_carrus_gradi(&r->carrus, &r->pugna, &r->mores, r->v);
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

/* donec @genus eveniat; redde gradus aut GRADUS_MAXIMI */
interior i32
_usque (
                  Res* r,
    PugnaEventusGenus  genus)
{
    i32 n;

    per (n = ZEPHYRUM; n < GRADUS_MAXIMI; n++)
    {
        _gradus(r);
        si (_eventus_adest(&r->pugna, genus))
        {
            frange;
        }
    }
    redde n;
}

/* extra vias divisas, ubi una sola eligitur, omnes capiuntur */
interior i32
_glandes_relictae (
    constans HarenaCarrus* carrus)
{
    i32 r = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < carrus->campus.glandium; k++)
    {
                           f32  x = carrus->campus.glandes[k].x;
        constans HarenaSemitae* s = harena_carrus_semitae(
            &carrus->campus, x);

        r += !carrus->captae[k] && !(s && harena_semitae_divisae(s, x));
    }
    redde r;
}

/* ludus ipse, lusoribus duobus, a primo ad finem sine damno */
interior vacuum
_sectio_viae_perficiuntur (
    CredoContextus* c)
{
    s32 p;
    i32 s;

    per (p = I; p <= PROFUNDUM; p++)
    {
        per (s = I; s <= SEMINA; s++)
        {
            Res* r = _parare(c, (i64)s * XCVII, p, II);
            i32  n;

            r->automaton[ZEPHYRUM]  = VERUM;
            r->automaton[I]         = VERUM;
            per (n = ZEPHYRUM; n < GRADUS_MAXIMI
                && !harena_carrus_peractum(&r->carrus); n++)
            {
                _gradus(r);
            }
            CREDO_VERUM(harena_carrus_peractum(&r->carrus));
            CREDO_AEQUALIS_S32(r->pugna.athletae[ZEPHYRUM].vita,
                r->mores.vita);
            CREDO_AEQUALIS_S32(r->pugna.athletae[I].vita,
                r->mores.vita);
            CREDO_AEQUALIS_I32(_glandes_relictae(&r->carrus),
                ZEPHYRUM);
            CREDO_VERUM(r->carrus.campus.glandium
                < HARENA_CARRUS_GLANDES);
            CREDO_VERUM(r->carrus.campus.fenestra
                >= HARENA_CARRUS_FENESTRA);
        }
    }
}

interior vacuum
_sectio_semen_idem (
    CredoContextus* c)
{
    Res* a = _parare(c, VII, V, I);
    Res* b = _parare(c, VII, V, I);
    Res* d = _parare(c, VIII, V, I);

    CREDO_VERUM(memcmp(&a->carrus.campus, &b->carrus.campus,
        magnitudo(a->carrus.campus)) == ZEPHYRUM);
    CREDO_FALSUM(memcmp(&a->carrus.campus, &d->carrus.campus,
        magnitudo(a->carrus.campus)) == ZEPHYRUM);
}

/* lacuna quae transiliri non potest reicitur */
interior vacuum
_sectio_via_fracta (
    CredoContextus* c)
{
    HarenaCarrusCampus* campus = (HarenaCarrusCampus*)
        piscina_allocare_ordinatum(c->piscina, magnitudo(*campus),
        VIII);
                   i32 k;

    harena_carrus_campum_generare(III, II, ZEPHYRUM, campus);
    CREDO_VERUM(harena_carrus_campum_probare(campus, c->piscina));
    per (k = campus->tractuum / II; k < campus->tractuum; k++)
    {
        campus->tractus[k].x_initii  += 9.0f;
        campus->tractus[k].x_finis   += 9.0f;
    }
    campus->finis_x += 9.0f;
    CREDO_FALSUM(harena_carrus_campum_probare(campus, c->piscina));
}

interior vacuum
_sectio_altitudo_saltus (
    CredoContextus* c)
{
    HarenaCarrusCampus campus;
                   f32 summa[V];
                   i32 k;
                   i32 n;

    (vacuum)c;
    memset(&campus, ZEPHYRUM, magnitudo(campus));
    campus.tractuum            = I;
    campus.tractus[0].x_finis  = 100.0f;
    campus.celeritas           = 9.0f;
    per (k = ZEPHYRUM; k < V; k++)
    {
        HarenaCarrusCorpus corpus;

        summa[k] = 0.0f;
        CREDO_VERUM(harena_carrus_corpus_ponere(&campus, 2.0f,
            &corpus));
        per (n = ZEPHYRUM; n < C; n++)
        {
            (vacuum)harena_carrus_corpus_gradi(&campus, &corpus,
                n < TENTI[k], FALSUM, 1.0f);
            summa[k] = corpus.y > summa[k] ? corpus.y : summa[k];
        }
        CREDO_VERUM(corpus.in_ferro);
    }
    /* quo diutius tenta, eo altius; ultra summum nihil additur */
    CREDO_VERUM(summa[ZEPHYRUM] > 1.2f);
    CREDO_VERUM(summa[ZEPHYRUM] < 1.9f);
    CREDO_VERUM(summa[I] > summa[ZEPHYRUM] + 0.7f);
    CREDO_VERUM(summa[II] > summa[I] + 0.7f);
    CREDO_VERUM(summa[III] > summa[II] + 0.7f);
    CREDO_VERUM(summa[III] > 4.2f);
    CREDO_VERUM(summa[IV] == summa[III]);
}

/* post finem ferri saltus paulum adhuc licet, sed semel solum */
interior vacuum
_sectio_mora (
    CredoContextus* c)
{
    HarenaCarrusCampus campus;
                   i32 post;

    (vacuum)c;
    memset(&campus, ZEPHYRUM, magnitudo(campus));
    campus.tractuum            = I;
    campus.tractus[0].x_finis  = 10.0f;
    campus.celeritas           = 9.0f;
    per (post = I; post < XV; post++)
    {
        HarenaCarrusCorpus corpus;
                       i32 extra   = ZEPHYRUM;
                       i32 saltus  = ZEPHYRUM;
                       i32 n;

        CREDO_VERUM(harena_carrus_corpus_ponere(&campus, 2.0f,
            &corpus));
        per (n = ZEPHYRUM; n < CC && extra < XXX; n++)
        {
            /* bulla bis pressa: alter saltus numquam datur */
            i32 vexilla = harena_carrus_corpus_gradi(&campus, &corpus,
                extra == post || extra == post + III, FALSUM, 1.0f);

            saltus  += vexilla & HARENA_CARRUS_SALUIT ? I : ZEPHYRUM;
            extra   += corpus.in_ferro ? ZEPHYRUM : I;
        }
        CREDO_AEQUALIS_I32(extra, XXX);
        /* VIII gradus post discessum: 0.13 s */
        CREDO_AEQUALIS_I32(saltus, post <= VIII ? I : ZEPHYRUM);
    }
}

/* clivus: sursum tardius, deorsum citius. Deorsum saltus super locum
 * suum tam altus est quam in plano, sursum super ferrum */
interior vacuum
_sectio_clivus (
    CredoContextus* c)
{
    HarenaCarrusCampus campus;
                   f32 via[II];
                   i32 k;
                   i32 n;

    (vacuum)c;
    per (k = ZEPHYRUM; k < II; k++)
    {
        HarenaCarrusCorpus corpus;
                       f32 clivus   = k ? -1.0f : 1.0f;
                       f32 distans  = 0.0f;
                       f32 altum    = 0.0f;
                       f32 y_saltus;
                       f32 altitudo;
                       i32 descensus = ZEPHYRUM;

        memset(&campus, ZEPHYRUM, magnitudo(campus));
        campus.tractuum            = I;
        campus.tractus[0].x_finis  = 100.0f;
        campus.tractus[0].y_finis  = 100.0f * clivus;
        campus.celeritas           = 9.0f;
        CREDO_VERUM(harena_carrus_corpus_ponere(&campus, 2.0f,
            &corpus));
        y_saltus = corpus.y;
        per (n = ZEPHYRUM; n < C; n++)
        {
            f32 supra;
            i32 vexilla = harena_carrus_corpus_gradi(&campus, &corpus,
                n < III, FALSUM, 1.0f);

            CREDO_FALSUM(vexilla & HARENA_CARRUS_CECIDIT);
            supra    = corpus.y - corpus.x * clivus;
            distans  = supra > distans ? supra : distans;
            altum    = corpus.y - y_saltus > altum
                && descensus == ZEPHYRUM
                ? corpus.y - y_saltus : altum;
            descensus += vexilla & HARENA_CARRUS_DESCENDIT ? I
                : ZEPHYRUM;
        }
        via[k]    = corpus.x - 2.0f;
        altitudo  = k ? altum : distans;
        CREDO_VERUM(altitudo > 1.4f);
        CREDO_VERUM(altitudo < 1.7f);
        CREDO_AEQUALIS_I32(descensus, I);
        CREDO_VERUM(corpus.in_ferro);
    }
    CREDO_VERUM(via[ZEPHYRUM] < 0.8f * 15.0f);
    CREDO_VERUM(via[I] > 1.2f * 15.0f);
}

/* impetus clivi in saltu manet; post descensum paulatim evanescit */
interior vacuum
_sectio_impetus (
    CredoContextus* c)
{
    HarenaCarrusCampus campus;
    HarenaCarrusCorpus corpus;
                   f32 in_saltu  = 0.0f;
                   f32 prior;
                   f32 casus_max  = 0.0f;
                   i32 volans     = ZEPHYRUM;
                   i32 mutata     = ZEPHYRUM;
                   i32 n;

    (vacuum)c;
    memset(&campus, ZEPHYRUM, magnitudo(campus));
    campus.tractuum             = II;
    campus.tractus[0].y_initii  = 30.0f;
    campus.tractus[0].x_finis   = 30.0f;
    campus.tractus[1].x_initii  = 30.0f;
    campus.tractus[1].x_finis   = 200.0f;
    campus.celeritas            = 9.0f;
    CREDO_VERUM(harena_carrus_corpus_ponere(&campus, 2.0f, &corpus));
    dum (corpus.x < 28.0f)
    {
        harena_carrus_corpus_gradi(&campus, &corpus, FALSUM, FALSUM,
            1.0f);
    }
    prior = corpus.velocitas;
    CREDO_VERUM(prior > 1.2f * campus.celeritas);
    per (n = ZEPHYRUM; n < CC; n++)
    {
        i32 vexilla = harena_carrus_corpus_gradi(&campus, &corpus,
            n < XX, FALSUM, 1.0f);

        CREDO_FALSUM(vexilla & HARENA_CARRUS_CECIDIT);
        si (!corpus.in_ferro)
        {
            volans++;
            in_saltu = corpus.velocitas;
            mutata += corpus.velocitas < prior
                - 0.001f ? I : ZEPHYRUM;
        }
        casus_max = prior - corpus.velocitas > casus_max
            ? prior - corpus.velocitas : casus_max;
        prior = corpus.velocitas;
    }
    CREDO_VERUM(volans > XX);
    CREDO_AEQUALIS_I32(mutata, ZEPHYRUM);
    CREDO_VERUM(in_saltu > 1.2f * campus.celeritas);
    CREDO_VERUM(casus_max < 0.2f);          /* numquam subito */
    CREDO_VERUM(corpus.in_ferro);
    CREDO_VERUM(corpus.velocitas < campus.celeritas + 0.01f);
}

/* in montibus oculus recedit, in fine redit; carrus semper videtur */
interior vacuum
_sectio_oculus (
    CredoContextus* c)
{
    i32 s;

    per (s = I; s <= VI; s++)
    {
        Res* r      = _parare(c, (i64)s, V, I);
        f32  summa  = 1.0f;
        i32  extra  = ZEPHYRUM;
        i32  n;

        r->automaton[ZEPHYRUM] = VERUM;
        per (n = ZEPHYRUM; n < GRADUS_MAXIMI
            && !harena_carrus_peractum(&r->carrus); n++)
        {
            f32 a;
            f32 x;
            f32 y;

            _gradus(r);
            a      = r->carrus.oculus_amplitudo;
            x      = r->carrus.oculus_x - r->carrus.corpora[ZEPHYRUM].x;
            y      = r->carrus.oculus_y - r->carrus.corpora[ZEPHYRUM].y;
            summa  = a > summa ? a : summa;
            extra  += x > 9.0f * a || x < 0.0f || y > 5.0f * a
                || y < -4.0f * a ? I : ZEPHYRUM;
        }
        CREDO_VERUM(harena_carrus_peractum(&r->carrus));
        CREDO_AEQUALIS_I32(extra, ZEPHYRUM);
        CREDO_VERUM(summa > 1.4f);
        CREDO_VERUM(summa <= HARENA_CARRUS_AMPLITUDO);
        CREDO_VERUM(r->carrus.oculus_amplitudo < 1.1f);
    }
}

/* saltus longissimi e clivo praecipiti: ferrum sub carro videtur */
interior vacuum
_sectio_volatus (
    CredoContextus* c)
{
    i32 volat = ZEPHYRUM;
    i32 extra = ZEPHYRUM;
    i32 s;

    per (s = I; s <= VI; s++)
    {
        Res* r        = _parare(c, (i64)s, XI, I);
        i32  tenendi  = ZEPHYRUM;
        i32  n;

        r->automaton[ZEPHYRUM] = VERUM;
        per (n = ZEPHYRUM; n < GRADUS_MAXIMI
            && !harena_carrus_peractum(&r->carrus); n++)
        {
               constans HarenaCarrus* carrus = &r->carrus;
            constans HarenaCarrusCorpus* k = &carrus->corpora[ZEPHYRUM];
            constans HarenaCarrusTractus* t
                = &carrus->campus.tractus[k->tractus];
            i32 tractus = k->tractus;
            f32 y;

            r->pugna.athletae[ZEPHYRUM].vita = V;
            si (   k->in_ferro && tenendi == ZEPHYRUM && t->y_finis
                - t->y_initii < -0.7f * (t->x_finis - t->x_initii))
            {
                tenendi = HARENA_CARRUS_TENENDI_SUMMUM;
            }
            r->automaton[ZEPHYRUM] = tenendi == ZEPHYRUM;
            r->v[ZEPHYRUM].saltus = tenendi > ZEPHYRUM;
            tenendi -= tenendi > ZEPHYRUM ? I : ZEPHYRUM;
            _gradus(r);
            si (   !k->in_ferro && !carrus->abest[ZEPHYRUM]
                && harena_carrus_libra(&carrus->campus, k->x, 0.0f,
                &tractus, &y) && k->y - y > 5.0f)
            {
                volat++;
                extra += carrus->oculus_y - y
                    > 5.6f * carrus->oculus_amplitudo ? I : ZEPHYRUM;
            }
        }
    }
    CREDO_VERUM(volat > CC);
    CREDO_VERUM(extra * XX < volat);
}

/* sine saltu: cadit, cor amittit, ad lucernam redit; tandem perit */
interior vacuum
_sectio_casus (
    CredoContextus* c)
{
    Res* r     = _parare(c, III, II, I);
    s32  vita  = r->pugna.athletae[ZEPHYRUM].vita;

    CREDO_VERUM(_usque(r, PUGNA_EVENTUS_LAEDITUR) < GRADUS_MAXIMI);
    CREDO_AEQUALIS_S32(r->pugna.athletae[ZEPHYRUM].vita, vita - I);
    _gradus(r);
    CREDO_FALSUM(r->carrus.abest[ZEPHYRUM]);
    CREDO_VERUM(r->carrus.corpora[ZEPHYRUM].x
        == r->carrus.campus.stationes[ZEPHYRUM].x);
    dum (r->pugna.exitus == PUGNA_PUGNATUR)
    {
        _gradus(r);
    }
    CREDO_AEQUALIS_S32(r->pugna.athletae[ZEPHYRUM].vita, ZEPHYRUM);
    harena_carrus_resurgere(&r->carrus, &r->pugna, &r->mores);
    CREDO_AEQUALIS_S32(r->pugna.athletae[ZEPHYRUM].vita, vita);
    r->automaton[ZEPHYRUM] = VERUM;
    CREDO_VERUM(_usque(r, PUGNA_EVENTUS_VICTORIA) < GRADUS_MAXIMI);
}

/* saxum cor unum capit et carrus pergit */
interior vacuum
_sectio_saxum (
    CredoContextus* c)
{
    Res* r     = _parare(c, III, II, I);
    s32  vita  = r->pugna.athletae[ZEPHYRUM].vita;
    f32  x;
    i32  k;

    r->carrus.campus.obices[ZEPHYRUM].x
        = r->carrus.campus.stationes[ZEPHYRUM].x + 4.0f;
    r->carrus.campus.obices[ZEPHYRUM].y
        = r->carrus.campus.stationes[ZEPHYRUM].y;
    CREDO_VERUM(_usque(r, PUGNA_EVENTUS_LAEDITUR) < GRADUS_MAXIMI);
    x = r->carrus.corpora[ZEPHYRUM].x;
    per (k = ZEPHYRUM; k < X; k++)
    {
        _gradus(r);
    }
    CREDO_AEQUALIS_S32(r->pugna.athletae[ZEPHYRUM].vita, vita - I);
    CREDO_VERUM(r->carrus.corpora[ZEPHYRUM].x > x + 1.0f);
}

/* secundus cadit: iuxta primum redit, primus non impeditur */
interior vacuum
_sectio_duo (
    CredoContextus* c)
{
    Res* r     = _parare(c, III, II, II);
    s32  vita  = r->mores.vita;
    i32  n;
    i32  statio;

    r->automaton[ZEPHYRUM] = VERUM;
    CREDO_VERUM(_usque(r, PUGNA_EVENTUS_LAEDITUR) < GRADUS_MAXIMI);
    CREDO_AEQUALIS_S32(r->pugna.athletae[I].vita, vita - I);
    CREDO_VERUM(r->carrus.abest[I]);
    per (n = ZEPHYRUM; n < DC && r->carrus.abest[I]; n++)
    {
        _gradus(r);
    }
    CREDO_FALSUM(r->carrus.abest[I]);
    CREDO_VERUM(r->carrus.corpora[I].x
        < r->carrus.corpora[ZEPHYRUM].x - 2.4f);
    CREDO_VERUM(r->carrus.corpora[I].x
        > r->carrus.corpora[ZEPHYRUM].x - 2.6f);
    CREDO_AEQUALIS_S32(r->pugna.athletae[ZEPHYRUM].vita, vita);
    /* sine vita: usque ad lucernam proximam abest */
    r->pugna.athletae[I].vita = I;
    CREDO_VERUM(_usque(r, PUGNA_EVENTUS_CECIDIT) < GRADUS_MAXIMI);
    CREDO_VERUM(r->pugna.exitus == PUGNA_PUGNATUR);
    statio = r->carrus.statio;
    CREDO_VERUM(_usque(r, PUGNA_EVENTUS_SANAT) < GRADUS_MAXIMI);
    CREDO_AEQUALIS_I32(r->carrus.statio, statio + I);
    CREDO_AEQUALIS_S32(r->pugna.athletae[I].vita, II);
    harena_carrus_socium_ponere(&r->carrus, &r->pugna, &r->mores,
        FALSUM);
    CREDO_VERUM(_usque(r, PUGNA_EVENTUS_VICTORIA) < GRADUS_MAXIMI);
    CREDO_AEQUALIS_S32(r->pugna.athletae[ZEPHYRUM].vita, vita);
}

interior vacuum
_sectio_accedit (
    CredoContextus* c)
{
    Res* r = _parare(c, IV, V, I);
    i32  k;

    r->automaton[ZEPHYRUM] = VERUM;
    per (k = ZEPHYRUM; k < CCC; k++)
    {
        _gradus(r);
    }
    harena_carrus_socium_ponere(&r->carrus, &r->pugna, &r->mores,
        VERUM);
    per (k = ZEPHYRUM; k < DC && r->carrus.abest[I]; k++)
    {
        _gradus(r);
    }
    CREDO_FALSUM(r->carrus.abest[I]);
    CREDO_AEQUALIS_I32(r->pugna.athletarum, II);
}

interior vacuum
_sectio_frequentia (
    CredoContextus* c)
{
    s32 p;

    (vacuum)c;
    CREDO_FALSUM(harena_carrus_solum_est(III, II, II));
    CREDO_VERUM(harena_carrus_solum_est(III, II, V));
    CREDO_FALSUM(harena_carrus_solum_est(III, II, VIII));
    CREDO_VERUM(harena_carrus_solum_est(III, II, XI));
    per (p = I; p <= XXX; p++)
    {
        CREDO_FALSUM(harena_carrus_solum_est(III, ZEPHYRUM, p));
        CREDO_VERUM(harena_carrus_solum_est(III, I, p)
            == harena_saltus_solum_est(III, p));
        CREDO_FALSUM(harena_carrus_solum_est(ZEPHYRUM, I, p));
    }
}

/* rotae: signum quod sonum et favillas movet */
interior vacuum
_sectio_rotae (
    CredoContextus* c)
{
    Res* r         = _parare(c, I, I, XI);
    i32  in_ferro  = ZEPHYRUM;
    i32  in_aere   = ZEPHYRUM;
    i32  prava     = ZEPHYRUM;
    i32  n;

    CREDO_GRADUS("in ferro currente positivum, in aere nihil");
    r->automaton[ZEPHYRUM] = VERUM;
    per (n = ZEPHYRUM; n < GRADUS_MAXIMI && !harena_carrus_peractum(
        &r->carrus); n++)
    {
        f32 vis;

        _gradus(r);
        vis    = harena_carrus_rotae(&r->carrus, ZEPHYRUM);
        prava  += vis < 0.0f || vis > 1.0f;
        si (!r->carrus.corpora[ZEPHYRUM].in_ferro)
        {
            in_aere++;
            prava += vis != 0.0f;
        }
        alioquin si (vis > 0.0f)
        {
            in_ferro++;
        }
    }
    CREDO_AEQUALIS_I32(prava, ZEPHYRUM);
    CREDO_VERUM(in_ferro > C && in_aere > X);

    CREDO_GRADUS("cursu peracto rotae stant; carrus absens tacet");
    CREDO_VERUM(harena_carrus_rotae(&r->carrus, ZEPHYRUM) == 0.0f);
    CREDO_VERUM(harena_carrus_rotae(&r->carrus, I) == 0.0f);
}

/* via triplex: oculus a tergo venit et redit; sine actione damna, cum
 * automate nulla */
interior vacuum
_sectio_semitae (
    CredoContextus* c)
{
    i32 s;

    per (s = I; s <= VI; s++)
    {
        Res* r        = _parare(c, (i64)s, V, I);
        b32  a_tergo  = FALSUM;
        f32  subito   = 0.0f;
        i32  extra    = ZEPHYRUM;
        i32  demissi  = ZEPHYRUM;
        i32  n;

        CREDO_AEQUALIS_I32(r->carrus.campus.semitarum, I);
        CREDO_VERUM(harena_carrus_ad_semitas(&r->carrus, &r->pugna,
            HARENA_SEMITAE_RECTAE));
        CREDO_VERUM(r->carrus.corpora[ZEPHYRUM].x
            < r->carrus.campus.semitae[ZEPHYRUM].x_initii);
        r->automaton[ZEPHYRUM] = VERUM;
        per (n = ZEPHYRUM; n < GRADUS_MAXIMI
            && !harena_carrus_peractum(&r->carrus); n++)
        {
            f32 prior = r->carrus.conversio;
            f32 d;

            _gradus(r);
            d        = r->carrus.conversio - prior;
            d        = d < 0.0f ? -d : d;
            subito   = d > subito ? d : subito;
            a_tergo  = a_tergo || r->carrus.conversio >= 1.0f;
            extra    += r->carrus.conversio == 0.0f
                && r->pugna.athletae[ZEPHYRUM].z != 0.0f;
            demissi  += r->carrus.latera[ZEPHYRUM].demissus
                > ZEPHYRUM;
        }
        CREDO_VERUM(harena_carrus_peractum(&r->carrus));
        CREDO_VERUM(a_tergo);
        CREDO_VERUM(subito < 0.05f);
        CREDO_AEQUALIS_I32(extra, ZEPHYRUM);
        CREDO_VERUM(demissi > XX);
        CREDO_VERUM(r->carrus.conversio == 0.0f);
        CREDO_AEQUALIS_S32(r->pugna.athletae[ZEPHYRUM].vita,
            r->mores.vita);
    }

    CREDO_GRADUS("qui nihil agit laeditur, et a lucerna eadem redit");
    {
        Res* r = _parare(c, I, V, I);
        i32  statio;

        CREDO_VERUM(harena_carrus_ad_semitas(&r->carrus, &r->pugna,
            HARENA_SEMITAE_RECTAE));
        statio = r->carrus.statio;
        CREDO_VERUM(_usque(r, PUGNA_EVENTUS_CECIDIT) < GRADUS_MAXIMI);
        CREDO_VERUM(r->pugna.exitus == PUGNA_PERDITA);
        harena_carrus_resurgere(&r->carrus, &r->pugna, &r->mores);
        CREDO_AEQUALIS_I32(r->carrus.statio, statio);
        CREDO_VERUM(r->pugna.athletae[ZEPHYRUM].z == 0.0f);
    }
}

/* a quaque parte statim luditur; per vias divisas omnes transitur; qui
 * in hiatum cadit, cor unum perdit et ante partem eandem redit */
interior vacuum
_sectio_partes (
    CredoContextus* c)
{
    i32 s;
    i32 casus_viarum = ZEPHYRUM;

    per (s = I; s <= VI; s++)
    {
        s32 optio;

        per (optio = -I; optio <= I; optio++)
        {
                       Res* r = _parare(c, (i64)s, V, I);
             HarenaSemitae* via = &r->carrus.campus.semitae[ZEPHYRUM];
                       b32  electa = FALSUM;
                       i32  n;

            CREDO_VERUM(harena_carrus_ad_semitas(&r->carrus, &r->pugna,
                HARENA_SEMITAE_DIVISAE));
            via->optio              = optio;
            r->automaton[ZEPHYRUM]  = VERUM;
            per (n = ZEPHYRUM; n < GRADUS_MAXIMI
                && r->carrus.corpora[ZEPHYRUM].x < via->x_finis; n++)
            {
                _gradus(r);
                electa = electa || (harena_semitarum_discessus(via,
                    r->carrus.corpora[ZEPHYRUM].x) >= 0.9f
                    && r->carrus.latera[ZEPHYRUM].semita == optio);
            }
            CREDO_VERUM(electa);
            CREDO_AEQUALIS_S32(r->pugna.athletae[ZEPHYRUM].vita,
                r->mores.vita);
        }
    }

    CREDO_GRADUS("per hiatum");
    per (s = I; s <= VI; s++)
    {
                                  Res* r   = _parare(c, (i64)s, V, I);
         constans HarenaSemitarumPars* pars;
                                  i32  n;

        CREDO_VERUM(harena_carrus_ad_semitas(&r->carrus, &r->pugna,
            HARENA_SEMITAE_FRACTAE));
        pars = harena_semitarum_pars(
            &r->carrus.campus.semitae[ZEPHYRUM],
            r->carrus.corpora[ZEPHYRUM].x);
        CREDO_NON_NIHIL(pars);
        CREDO_VERUM(pars->genus == HARENA_SEMITAE_FRACTAE);
        per (n = ZEPHYRUM; n < GRADUS_MAXIMI
            && r->pugna.athletae[ZEPHYRUM].vita == r->mores.vita; n++)
        {
            _gradus(r);
        }
        CREDO_VERUM(n < GRADUS_MAXIMI);
        CREDO_VERUM(r->pugna.athletae[ZEPHYRUM].vita < r->mores.vita);
        casus_viarum += r->carrus.reditus == pars->x_initii;
    }
    CREDO_VERUM(casus_viarum > ZEPHYRUM);
}

/* corda: raro, laesis saepius; sanant; per saltum ipsum capiuntur */
interior vacuum
_sectio_corda (
    CredoContextus* c)
{
    i32 natant[II];
    i32 loca   = ZEPHYRUM;
    i32 capta  = ZEPHYRUM;
    i32 laesi;
    i32 s;

    memset(natant, ZEPHYRUM, magnitudo(natant));
    per (laesi = ZEPHYRUM; laesi < II; laesi++)
    {
        per (s = I; s <= XX; s++)
        {
            Res* r = _parare(c, (i64)s, (s32)(I + s % XII), I);
            i32  k;
            i32  n;

            r->automaton[ZEPHYRUM]          = VERUM;
            r->pugna.athletae[ZEPHYRUM].vita = laesi ? I
                : r->mores.vita;
            CREDO_VERUM(r->carrus.campus.cordium > ZEPHYRUM);
            CREDO_VERUM(r->carrus.campus.cordium
                <= HARENA_CARRUS_CORDA);
            loca += laesi ? ZEPHYRUM : r->carrus.campus.cordium;
            per (n = ZEPHYRUM; n < GRADUS_MAXIMI
                && !harena_carrus_peractum(&r->carrus); n++)
            {
                s32 vita = r->pugna.athletae[ZEPHYRUM].vita;

                _gradus(r);
                si (r->pugna.athletae[ZEPHYRUM].vita > vita)
                {
                    CREDO_VERUM(_eventus_adest(&r->pugna,
                        PUGNA_EVENTUS_SANAT));
                    capta++;
                }
            }
            per (k = ZEPHYRUM; k < r->carrus.campus.cordium; k++)
            {
                CREDO_VERUM(r->carrus.corda[k] != HARENA_COR_IGNOTUM);
                natant[laesi] += r->carrus.corda[k]
                    != HARENA_COR_ABEST;
                /* saltus viae probatae ea semper attingit */
                si (   r->carrus.campus.corda[k].z == 0.0f
                    && !harena_carrus_semitae(&r->carrus.campus,
                    r->carrus.campus.corda[k].x))
                {
                    CREDO_VERUM(r->carrus.corda[k]
                        != HARENA_COR_NATAT);
                }
            }
            CREDO_VERUM(r->pugna.athletae[ZEPHYRUM].vita
                <= r->mores.vita);
        }
    }
    CREDO_VERUM(capta > VI);
    CREDO_VERUM(natant[ZEPHYRUM] > ZEPHYRUM);
    CREDO_VERUM(natant[ZEPHYRUM] * III < loca);
    CREDO_VERUM(natant[I] > natant[ZEPHYRUM] * II);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "viae", _sectio_viae_perficiuntur, NIHIL, NIHIL, NIHIL, NIHIL },
    { "semen", _sectio_semen_idem, NIHIL, NIHIL, NIHIL, NIHIL },
    { "fracta", _sectio_via_fracta, NIHIL, NIHIL, NIHIL, NIHIL },
    { "altitudo", _sectio_altitudo_saltus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "mora", _sectio_mora, NIHIL, NIHIL, NIHIL, NIHIL },
    { "clivus", _sectio_clivus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "impetus", _sectio_impetus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "oculus", _sectio_oculus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "volatus", _sectio_volatus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "casus", _sectio_casus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "saxum", _sectio_saxum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "duo", _sectio_duo, NIHIL, NIHIL, NIHIL, NIHIL },
    { "accedit", _sectio_accedit, NIHIL, NIHIL, NIHIL, NIHIL },
    { "frequentia", _sectio_frequentia, NIHIL, NIHIL, NIHIL, NIHIL },
    { "rotae", _sectio_rotae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "semitae", _sectio_semitae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "partes", _sectio_partes, NIHIL, NIHIL, NIHIL, NIHIL },
    { "corda", _sectio_corda, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("harena_carrus", SECTIONES);
}
