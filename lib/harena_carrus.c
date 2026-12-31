/* harena_carrus.c - vide harena_carrus.h */

#include "harena_carrus.h"
#include "harena_saltus.h"
#include "sors.h"
#include <math.h>
#include <string.h>

#define PRIMUM         II           /* ut harena_saltus_solum_est */
#define VARIETATES     XVI
#define TUTUM_REDITUS  1.5f         /* secundae: micat */
#define QUIES_INITII   XLV          /* gradus: lusor viam aspicit */
#define QUIES_REDITUS  L
#define VITA_LEVATI    II
#define GLANDIS_X      0.95f
#define GLANDIS_Y      1.15f
#define SPATIUM_REDITUS 5.0f        /* ferrum ante reducem */
#define OCULUS_ANTE    5.0f
#define OCULUS_SUPRA   1.6f
/* amplitudo ex via ipsa: quantum ferrum circa carrum surgit et cadit */
#define PROSPECTUS_POST  5.0f
#define PROSPECTUS_ANTE  19.0f
#define VISUS_ALTUM      10.3f      /* unitates in quadro, amplitudine I */
#define VISUS_MARGO      4.5f       /* supra ferrum et infra */
#define AMPLITUDO_MORA   0.03f
#define VOLATUS_ALTUS    5.0f       /* supra ferrum: planum non attingit */
#define AMPLITUDO_VOLATUS 2.4f
#define MORA_VOLATUS     0.05f
#define LIBRA_MORA       0.09f
#define CARRUS_IN_QUADRO 2.8f       /* a margine quadri saltem */
#define PROFUNDUM_ABSENTIS 60.0f
#define GLANDIS_Z        1.0f
#define OCULUS_ANTE_TERGO 1.5f      /* a tergo carrus prope medium est */
#define CONVERSIO_GRADUS 0.04f      /* post reditum: non subito */
#define OCULI_SEQUELA    0.6f       /* pars lateris quam oculus sequitur */
#define CORDIS_X         0.95f
#define CORDIS_Y         1.25f
#define CORDIS_GLANDES   V
#define CORDIS_PARS      22u       /* ex C: omnibus integris */
#define CORDIS_LAESO     18u       /* per cor amissum */
#define CORDIS_SUMMA     76u
#define CORDIS_CONSPECTUS 120.0f
#define SERIES_CORDIUM   0x434fu
#define LAPSUS_GRAVITAS  30.0f
#define LAPSUS_PROFUNDUM 9.0f
#define LAPSUS_TARDAT    0.985f     /* per gradum */
#define BACULI_LIMEN     0.5f
#define BACULI_REDITUS   0.35f

interior b32
_iacet (
    constans PugnaAthleta* a)
{
    redde a->vita <= ZEPHYRUM;
}

interior vacuum
_nuntiare (
                Pugna* p,
    PugnaEventusGenus  genus,
                  i32  index,
                  f32  vis)
{
    constans PugnaAthleta* a = &p->athletae[index];
             PugnaEventus* e;

    si (p->eventuum >= PUGNA_EVENTUS)
    {
        redde;
    }
    e = &p->eventus[p->eventuum++];
    memset(e, ZEPHYRUM, magnitudo(*e));
    e->genus   = genus;
    e->index   = index;
    e->x       = a->x;
    e->y       = a->y;
    e->z       = a->z;
    e->ante_x  = a->ante_x;
    e->ante_z  = a->ante_z;
    e->vis     = vis;
}

/* in carro stat: vx nulla, ne currere videatur */
interior vacuum
_athletam_scribere (
    constans HarenaCarrus* c,
                    Pugna* p,
                      i32  k)
{
     constans HarenaCarrusCorpus* corpus  = &c->corpora[k];
                    PugnaAthleta* a       = &p->athletae[k];
              HarenaSemitaeLocus  l       = harena_semitarum_locus(
                  harena_carrus_semitae(&c->campus, corpus->x),
                  corpus->x, c->latera[k].z);

    a->x = l.x;
    a->y = corpus->y + l.y + HARENA_CARRUS_SEDES - (c->abest[k]
        ? PROFUNDUM_ABSENTIS : 0.0f);
    a->z           = l.z;
    a->vx          = 0.0f;
    a->vy          = corpus->in_ferro ? 0.0f : corpus->vy;
    a->vz          = 0.0f;
    a->in_solo     = corpus->in_ferro;
    a->saltus_usi  = ZEPHYRUM;
    a->solum       = a->y;
    a->ante_x      = (f32)cos((f64)l.directio);
    a->ante_z      = (f32)sin((f64)l.directio);
}

interior f32
_locus_in_ordine (
    i32 k)
{
    redde -(f32)k * HARENA_CARRUS_INTERVALLUM;
}

interior vacuum
_ad_lucernam (
    HarenaCarrus* c,
           Pugna* p,
             i32  k,
             i32  quies)
{
    (vacuum)harena_carrus_corpus_ponere(&c->campus,
        (c->reditus > 0.0f ? c->reditus
        : c->campus.stationes[c->statio].x) + _locus_in_ordine(k),
        &c->corpora[k]);
    c->labitur[k] = FALSUM;
    memset(&c->latera[k], ZEPHYRUM, magnitudo(c->latera[k]));
    c->quies[k] = quies;
    c->abest[k] = FALSUM;
    _athletam_scribere(c, p, k);
}

/* volvitur nunc? */
interior b32
_volvitur (
    constans HarenaCarrus* c,
           constans Pugna* p,
                      i32  k)
{
    redde k < p->athletarum && !_iacet(&p->athletae[k])
        && !c->abest[k] && c->quies[k] == ZEPHYRUM;
}

b32
harena_carrus_solum_est (
    s32 per_sola,
    s32 per_carros,
    s32 profunditas)
{
    redde per_carros > ZEPHYRUM
        && harena_saltus_solum_est(per_sola, profunditas)
        && ((profunditas - PRIMUM) / per_sola + I) % per_carros
        == ZEPHYRUM;
}

b32
harena_carrus_incipere (
            HarenaCarrus* c,
                   Pugna* p,
     constans PugnaMores* mores,
                     i64  semen,
                     s32  profunditas,
                 Piscina* piscina)
{
    Sors sors;
     b32 probatum = FALSUM;
     i32 k;

    memset(c, ZEPHYRUM, magnitudo(*c));
    per (k = ZEPHYRUM; k < VARIETATES && !probatum; k++)
    {
        harena_carrus_campum_generare(semen, profunditas, k,
            &c->campus);
        probatum = harena_carrus_campum_probare(&c->campus, piscina);
    }
    si (!probatum)
    {
        redde FALSUM;
    }
    c->profunditas = profunditas;
    sors_seminare(&sors, semen, ((i64)SERIES_CORDIUM << XXXII)
        ^ (i64)(i32)profunditas);
    per (k = ZEPHYRUM; k < HARENA_CARRUS_CORDA; k++)
    {
        c->sortes[k] = sors_intra(&sors, C);
    }
    memset(p->creaturae, ZEPHYRUM, magnitudo(p->creaturae));
    memset(p->dona, ZEPHYRUM, magnitudo(p->dona));
    p->eventuum  = ZEPHYRUM;
    p->exitus    = PUGNA_PUGNATUR;
    per (k = ZEPHYRUM; k < PUGNA_ATHLETAE; k++)
    {
        PugnaAthleta* a = &p->athletae[k];

        a->vita    = a->vita < I ? I : a->vita;
        a->vita    = a->vita > mores->vita ? mores->vita : a->vita;
        a->meta    = PUGNA_NEMO;
        a->tutum   = 0.0f;
        a->gelu    = 0.0f;
        a->series  = ZEPHYRUM;
        a->actus   = PUGNA_LIBER;
        a->tempus  = 0.0f;
        _ad_lucernam(c, p, k, QUIES_INITII);
        c->abest[k]  = k >= p->athletarum;
    }
    c->oculus_x          = c->corpora[ZEPHYRUM].x + OCULUS_ANTE;
    c->oculus_y          = c->corpora[ZEPHYRUM].y + OCULUS_SUPRA;
    c->oculus_amplitudo  = 1.0f;
    redde VERUM;
}

b32
harena_carrus_ad_semitas (
            HarenaCarrus* c,
                   Pugna* p,
    HarenaSemitarumGenus  genus)
{
    constans HarenaSemitae* s = &c->campus.semitae[ZEPHYRUM];
                       i32  j;
                       i32  k;

    si (c->campus.semitarum == ZEPHYRUM)
    {
        redde FALSUM;
    }
    c->reditus = 0.0f;
    per (k = ZEPHYRUM; k < s->partium && c->reditus <= 0.0f; k++)
    {
        si (s->partes[k].genus == genus)
        {
            c->reditus    = s->partes[k].x_initii;
            c->conversio  = 1.0f;
        }
    }
    si (genus != HARENA_SEMITAE_RECTAE && c->reditus <= 0.0f)
    {
        redde FALSUM;
    }
    per (j = ZEPHYRUM; j + I < c->campus.stationum
        && c->campus.stationes[j + I].x < c->campus.semitae[ZEPHYRUM]
        .x_initii; j++)
    {
    }
    c->statio = j;
    per (k = ZEPHYRUM; k < p->athletarum; k++)
    {
        _ad_lucernam(c, p, k, QUIES_INITII);
    }
    c->oculus_x = c->corpora[ZEPHYRUM].x + OCULUS_ANTE;
    c->oculus_y = c->corpora[ZEPHYRUM].y + OCULUS_SUPRA;
    redde VERUM;
}

/* vita una perit. VERUM: nulla restat */
interior b32
_laedere (
    Pugna* p,
      i32  k)
{
    PugnaAthleta* a = &p->athletae[k];

    _nuntiare(p, PUGNA_EVENTUS_LAEDITUR, k, 1.0f);
    a->vita--;
    a->tutum = TUTUM_REDITUS;
    si (_iacet(a))
    {
        a->vita    = ZEPHYRUM;
        a->tutum   = 0.0f;
        a->actus   = PUGNA_IACET;
        a->tempus  = 0.0f;
        _nuntiare(p, PUGNA_EVENTUS_CECIDIT, k, 0.0f);
        redde VERUM;
    }
    redde FALSUM;
}

interior vacuum
_glandes_capere (
    HarenaCarrus* c,
             i32  lusor)
{
    constans HarenaCarrusCorpus* corpus = &c->corpora[lusor];
                            i32  k;

    per (k = ZEPHYRUM; k < c->campus.glandium; k++)
    {
        f32 x = c->campus.glandes[k].x - corpus->x;
        f32 y = c->campus.glandes[k].y - corpus->y - 1.0f;
        f32 z = c->campus.glandes[k].z - c->latera[lusor].z;

        si (   !c->captae[k] && x < GLANDIS_X && x > -GLANDIS_X
            && y < GLANDIS_Y && y > -GLANDIS_Y
            && z < GLANDIS_Z && z > -GLANDIS_Z)
        {
            c->captae[k] = VERUM;
            c->capti++;
            c->summa++;
        }
    }
}

interior i32
_desunt (
         constans Pugna* p,
    constans PugnaMores* mores,
                    i32  k)
{
    s32 d = mores->vita - p->athletae[k].vita;

    redde k < p->athletarum && !_iacet(&p->athletae[k]) && d > ZEPHYRUM
        ? (i32)d : ZEPHYRUM;
}

/* eum sanat qui cepit, aut socium; si nemo laesus est, glandes */
interior vacuum
_corda_capere (
           HarenaCarrus* c,
                  Pugna* p,
    constans PugnaMores* mores,
                    i32  lusor)
{
    constans HarenaCarrusCorpus* corpus = &c->corpora[lusor];
                            i32  k;

    per (k = ZEPHYRUM; k < c->campus.cordium; k++)
    {
        f32 x         = c->campus.corda[k].x - corpus->x;
        f32 y         = c->campus.corda[k].y - corpus->y - 1.0f;
        f32 z         = c->campus.corda[k].z - c->latera[lusor].z;
        i32 sanandus  = _desunt(p, mores, lusor) ? lusor : I - lusor;

        si (   c->corda[k] != HARENA_COR_NATAT || x > CORDIS_X
            || x < -CORDIS_X || y > CORDIS_Y || y < -CORDIS_Y
            || z > GLANDIS_Z || z < -GLANDIS_Z)
        {
            perge;
        }
        c->corda[k] = HARENA_COR_CAPTUM;
        si (_desunt(p, mores, sanandus))
        {
            p->athletae[sanandus].vita++;
        }
        alioquin
        {
            c->capti += CORDIS_GLANDES;
        }
        _nuntiare(p, PUGNA_EVENTUS_SANAT, lusor,
            (f32)p->athletae[lusor].vita);
    }
}

/* antequam in conspectum veniat */
interior vacuum
_corda_decernere (
           HarenaCarrus* c,
         constans Pugna* p,
    constans PugnaMores* mores,
                    f32  primus)
{
    i32 a     = _desunt(p, mores, ZEPHYRUM);
    i32 b     = _desunt(p, mores, I);
    i32 pars  = CORDIS_PARS + CORDIS_LAESO * (a > b ? a : b);
    i32 k;

    pars = pars > CORDIS_SUMMA ? CORDIS_SUMMA : pars;
    per (k = ZEPHYRUM; k < c->campus.cordium; k++)
    {
        si (   c->corda[k] == HARENA_COR_IGNOTUM && c->campus.corda[k].x
            < primus + CORDIS_CONSPECTUS)
        {
            c->corda[k] = c->sortes[k] < pars ? HARENA_COR_NATAT
                : HARENA_COR_ABEST;
        }
    }
}

/* in via triplici baculus quoque salit et demittit */
interior HarenaSemitaeMotus
_motus (
      constans HarenaSemitae* s,
constans HarenaSemitaeCorpus* latus,
      constans PugnaVoluntas* v)
{
    HarenaSemitaeMotus m;
                   f32 limen = latus->latus_prior ? BACULI_REDITUS
                       : BACULI_LIMEN;

    m.latus     = v->x > limen ? I : v->x < -limen ? -I : ZEPHYRUM;
    m.saltus    = v->saltus || (s && v->z < -BACULI_LIMEN);
    m.demittit  = v->fuga || v->z > BACULI_LIMEN;
    redde m;
}

/* carrus perit, lusor redit */
interior vacuum
_cadere (
    HarenaCarrus* c,
           Pugna* p,
             i32  k)
{
    si (!_laedere(p, k))
    {
        c->quies[k] = QUIES_REDITUS;
    }
    c->abest[k]    = VERUM;
    c->labitur[k]  = FALSUM;
    _athletam_scribere(c, p, k);
}

/* per hiatum semitae: infra ferra evanescit */
interior vacuum
_labi (
    HarenaCarrus* c,
           Pugna* p,
             i32  k)
{
    HarenaCarrusCorpus* corpus = &c->corpora[k];

    corpus->vy         -= LAPSUS_GRAVITAS * PUGNA_DT;
    corpus->velocitas  *= LAPSUS_TARDAT;
    corpus->x          += corpus->velocitas * PUGNA_DT;
    corpus->y          += corpus->vy * PUGNA_DT;
    si (corpus->y < corpus->libra - LAPSUS_PROFUNDUM)
    {
        _cadere(c, p, k);
        redde;
    }
    _athletam_scribere(c, p, k);
}

interior vacuum
_volvere (
              HarenaCarrus* c,
                     Pugna* p,
    constans PugnaVoluntas* petita,
                       i32  k)
{
    HarenaCarrusCorpus* corpus  = &c->corpora[k];
          PugnaAthleta* a       = &p->athletae[k];
                   f32  impetus = 1.0f - (f32)c->finis
                       / (f32)HARENA_CARRUS_FINIS;
    constans HarenaSemitae* s = harena_carrus_semitae(&c->campus,
        corpus->x);
        HarenaSemitaeMotus m = _motus(s, &c->latera[k], petita);
                       i32 vexilla;

    si (c->labitur[k])
    {
        _labi(c, p, k);
        redde;
    }
    vexilla = harena_carrus_corpus_gradi(&c->campus, corpus,
        m.saltus, FALSUM, impetus < 0.0f ? 0.0f : impetus);
    harena_semitae_corpus_gradi(s, &c->latera[k], corpus->x, &m);
    si (   s && harena_semitas_tangere(s, &c->latera[k], corpus->x,
        corpus->y, FALSUM) != HARENA_SEMITAE_NULLUM)
    {
        vexilla |= HARENA_CARRUS_OFFENDIT;
    }
    si (   s && harena_semitae_corpus_cadere(s, &c->latera[k],
        corpus->x, corpus->in_ferro, FALSUM))
    {
        constans HarenaSemitarumPars* pars = harena_semitarum_pars(s,
            corpus->x);

        c->labitur[k]     = VERUM;
        c->reditus        = pars ? pars->x_initii : 0.0f;
        corpus->in_ferro  = FALSUM;
        corpus->vy        = 0.0f;
    }
    _athletam_scribere(c, p, k);
    si (vexilla & HARENA_CARRUS_CECIDIT)
    {
        c->reditus = 0.0f;
        _cadere(c, p, k);
        redde;
    }
    si (vexilla & HARENA_CARRUS_SALUIT)
    {
        a->tempus = 0.0f;
        _nuntiare(p, PUGNA_EVENTUS_SALIT, k, 0.0f);
    }
    si (vexilla & HARENA_CARRUS_DESCENDIT)
    {
        a->tempus = 0.0f;
        _nuntiare(p, PUGNA_EVENTUS_DESCENDIT, k, 0.0f);
    }
    _glandes_capere(c, k);
    si (   (vexilla & HARENA_CARRUS_OFFENDIT) && !(a->tutum > 0.0f)
        && _laedere(p, k))
    {
        c->abest[k] = VERUM;
        _athletam_scribere(c, p, k);
    }
}

/* a tractu @k usque ad @x sine lacuna */
interior b32
_ferrum_perpetuum (
    constans HarenaCarrusCampus* c,
                            i32  k,
                            f32  x)
{
    dum (k < c->tractuum && c->tractus[k].x_finis < x)
    {
        si (c->tractus[k].liber_fine)
        {
            redde FALSUM;
        }
        k++;
    }
    redde k < c->tractuum;
}

/* iuxta alterum, si uterque in ferro stare potest */
interior vacuum
_iuxta_redire (
    HarenaCarrus* c,
           Pugna* p,
             i32  k)
{
                      i32 alter = I - k;
       HarenaCarrusCorpus novum;
                      f32 x;

    si (   !c->corpora[alter].in_ferro || c->labitur[alter]
        || c->latera[alter].suspensus)
    {
        redde;
    }
    x = c->corpora[alter].x + _locus_in_ordine(k)
        - _locus_in_ordine(alter);
    si (   !harena_carrus_corpus_ponere(&c->campus, x, &novum)
        || !_ferrum_perpetuum(&c->campus, novum.tractus, x
            + SPATIUM_REDITUS))
    {
        redde;
    }
    /* impetus communis, ne statim distent */
    novum.velocitas       = c->corpora[alter].velocitas;
    c->corpora[k]         = novum;
    c->labitur[k]         = FALSUM;
    c->latera[k]          = c->latera[alter];
    c->abest[k]           = FALSUM;
    p->athletae[k].tutum  = TUTUM_REDITUS;
    _athletam_scribere(c, p, k);
}

interior vacuum
_lucernam_curare (
           HarenaCarrus* c,
                  Pugna* p,
    constans PugnaMores* mores,
                    f32  x)
{
    i32 k;

    si (   c->statio + I >= c->campus.stationum
        || x < c->campus.stationes[c->statio + I].x)
    {
        redde;
    }
    c->statio++;
    c->reditus = 0.0f;
    per (k = ZEPHYRUM; k < p->athletarum; k++)
    {
        si (_iacet(&p->athletae[k]))
        {
            pugna_athletam_erigere(p, mores, k, TUTUM_REDITUS);
            p->athletae[k].vita  = VITA_LEVATI;
            c->quies[k]          = I;
            c->abest[k]          = VERUM;
            _athletam_scribere(c, p, k);
            _nuntiare(p, PUGNA_EVENTUS_SANAT, k, (f32)VITA_LEVATI);
        }
    }
}

/* qui extra viam est: iuxta alterum aut a lucerna redit */
interior vacuum
_reducere (
    HarenaCarrus* c,
           Pugna* p,
             i32  k)
{
    i32 alter = I - k;

    si (p->athletarum > I && _volvitur(c, p, alter))
    {
        c->quies[k] -= c->quies[k] > ZEPHYRUM ? I : ZEPHYRUM;
        si (c->quies[k] == ZEPHYRUM)
        {
            _iuxta_redire(c, p, k);
        }
        redde;
    }
    /* alter ad lucernam iam stat: una proficiscuntur */
    _ad_lucernam(c, p, k, p->athletarum > I
        && !_iacet(&p->athletae[alter]) && !c->abest[alter]
        ? c->quies[alter] : QUIES_REDITUS);
    p->athletae[k].tutum = TUTUM_REDITUS;
}

/* libra ima et summa ferri quod mox videtur */
interior vacuum
_prospicere (
    constans HarenaCarrusCampus* c,
                            f32  x,
                            f32* imum,
                            f32* summum)
{
    f32 a       = x - PROSPECTUS_POST;
    f32 b       = x + PROSPECTUS_ANTE;
    b32 primum  = VERUM;
    i32 k;

    per (k = ZEPHYRUM; k < c->tractuum && c->tractus[k].x_initii < b;
        k++)
    {
        constans HarenaCarrusTractus* t = &c->tractus[k];
                                 f32  y[II];
                                 i32  j;

        si (t->x_finis < a)
        {
            perge;
        }
        y[ZEPHYRUM]  = t->y_initii;
        y[I]         = t->y_finis;
        per (j = ZEPHYRUM; j < II; j++)
        {
            *imum    = primum || y[j] < *imum ? y[j] : *imum;
            *summum  = primum || y[j] > *summum ? y[j] : *summum;
            primum   = FALSUM;
        }
    }
}

/* amplitudo quae ferrum totum capit */
interior f32
_amplitudo (
    f32 imum,
    f32 summum,
    f32 maxima)
{
    f32 a = (summum - imum + VISUS_MARGO) / VISUS_ALTUM;

    a = a < 1.0f ? 1.0f : a;
    redde a > maxima ? maxima : a;
}

/* a clivo alte volat: ferrum sub carro et carrus simul videantur */
interior b32
_alte_volat (
    constans HarenaCarrusCampus* c,
    constans HarenaCarrusCorpus* k)
{
    i32 tractus = k->tractus;
    f32 y;

    redde !k->in_ferro
        && harena_carrus_libra(c, k->x, 0.0f, &tractus, &y)
        && k->y - y > VOLATUS_ALTUS;
}

/* semitas tres videt; ubi divisae sunt, electam sequitur, aut medium
 * inter electas */
interior f32
_latus_oculi (
     constans HarenaCarrus* c,
            constans Pugna* p,
                       i32  dux,
    constans HarenaSemitae* s)
{
    f32 discessus = s ? harena_semitarum_discessus(s,
        c->corpora[dux].x) : 0.0f;
    f32 z = c->latera[dux].z;

    si (discessus > 0.0f && p->athletarum > I && !c->abest[I - dux])
    {
        z = (z + c->latera[I - dux].z) * 0.5f;
    }
    redde z * (OCULI_SEQUELA + (1.0f - OCULI_SEQUELA) * discessus);
}

interior vacuum
_oculum_movere (
    HarenaCarrus* c,
  constans Pugna* p)
{
                       i32  dux     = ZEPHYRUM;
                       f32  imum    = 0.0f;
                       f32  summum  = 0.0f;
                       f32  pars;
                       f32  latum;
    constans HarenaSemitae* s;
                       f32  conversio;
                       f32  x;
                       f32  y;
                       b32  alte;

    si (c->abest[ZEPHYRUM] && p->athletarum > I && !c->abest[I])
    {
        dux = I;
    }
    si (c->abest[dux])
    {
        redde;                      /* donec ad lucernam redeat */
    }
    x = c->corpora[dux].x - _locus_in_ordine(dux);
    _prospicere(&c->campus, x, &imum, &summum);
    alte = _alte_volat(&c->campus, &c->corpora[dux]);
    si (alte && c->corpora[dux].y > summum)
    {
        summum = c->corpora[dux].y;
    }
    c->oculus_amplitudo += (_amplitudo(imum, summum,
        alte ? AMPLITUDO_VOLATUS : HARENA_CARRUS_AMPLITUDO)
        - c->oculus_amplitudo) * (alte ? MORA_VOLATUS : AMPLITUDO_MORA);
    /* late: medium viae; prope: carrus */
    pars  = (c->oculus_amplitudo - 1.0f) * 3.0f;
    pars  = pars > 1.0f ? 1.0f : pars;
    y     = c->corpora[dux].libra + OCULUS_SUPRA;
    y     += ((imum + summum) * 0.5f + 1.0f - y) * pars;
    s          = harena_carrus_semitae(&c->campus,
        c->corpora[dux].x);
    conversio  = (s ? harena_semitarum_conversio(s, c->corpora[dux].x)
        : 0.0f) - c->conversio;
    conversio  = conversio > CONVERSIO_GRADUS ? CONVERSIO_GRADUS
        : conversio < -CONVERSIO_GRADUS ? -CONVERSIO_GRADUS : conversio;
    c->conversio  += conversio;
    c->oculus_z   += (_latus_oculi(c, p, dux, s) - c->oculus_z) * 0.12f;
    x             += OCULUS_ANTE * c->oculus_amplitudo
        * (1.0f - c->conversio) + OCULUS_ANTE_TERGO * c->conversio;
    /* cum carro fertur, ergo sine mora; post casum festinat */
    c->oculus_x  += _volvitur(c, p, dux) && c->finis == ZEPHYRUM
        ? c->corpora[dux].velocitas * PUGNA_DT : 0.0f;
    c->oculus_x += (x - c->oculus_x) * 0.16f;
    c->oculus_y += (y - c->oculus_y) * LIBRA_MORA;
    /* carrus numquam extra quadrum */
    latum = VISUS_ALTUM * 0.5f * c->oculus_amplitudo
        - CARRUS_IN_QUADRO;
    y = c->corpora[dux].y + 1.0f;
    si (_volvitur(c, p, dux) && y > c->corpora[dux].libra - 1.0f)
    {
        c->oculus_y = c->oculus_y < y - latum ? y - latum : c->oculus_y;
        c->oculus_y = c->oculus_y > y + latum ? y + latum : c->oculus_y;
    }
}

vacuum
harena_carrus_gradi (
              HarenaCarrus* c,
                     Pugna* p,
       constans PugnaMores* mores,
    constans PugnaVoluntas* voluntates)
{
    f32 primus  = -1.0e9f;
    b32 stat    = FALSUM;
    i32 k;

    p->eventuum = ZEPHYRUM;
    p->passus++;
    c->capti = ZEPHYRUM;
    c->finis += c->finis > ZEPHYRUM ? I : ZEPHYRUM;
    per (k = ZEPHYRUM; k < p->athletarum; k++)
    {
        PugnaAthleta* a = &p->athletae[k];

        a->tempus  += PUGNA_DT;
        a->tutum   = a->tutum > PUGNA_DT ? a->tutum - PUGNA_DT : 0.0f;
        si (_iacet(a))
        {
            perge;
        }
        si (c->abest[k])
        {
            _reducere(c, p, k);
        }
        alioquin si (c->quies[k] > ZEPHYRUM)
        {
            c->quies[k]--;
            /* bulla iam tenta non salit */
            c->corpora[k].saltus_prior = voluntates[k].saltus;
        }
        alioquin
        {
            _volvere(c, p, &voluntates[k], k);
            si (!c->abest[k] && !c->labitur[k])
            {
                _corda_capere(c, p, mores, k);
            }
        }
        si (!_iacet(a))
        {
            stat = VERUM;
            si (!c->abest[k] && c->corpora[k].x > primus)
            {
                primus = c->corpora[k].x;
            }
        }
    }
    per (k = ZEPHYRUM; k < PUGNA_ATHLETAE; k++)
    {
        p->athletae[k].prior_ictus   = voluntates[k].ictus;
        p->athletae[k].prior_saltus  = voluntates[k].saltus;
    }
    si (!stat)
    {
        p->exitus = PUGNA_PERDITA;
    }
    alioquin
    {
        _lucernam_curare(c, p, mores, primus);
        _corda_decernere(c, p, mores, primus);
        si (c->finis == ZEPHYRUM && primus >= c->campus.finis_x)
        {
            c->finis = I;
            _nuntiare(p, PUGNA_EVENTUS_VICTORIA, ZEPHYRUM, 0.0f);
        }
    }
    _oculum_movere(c, p);
}

f32
harena_carrus_rotae (
    constans HarenaCarrus* c,
                      i32  lusor)
{
    f32 vis = c->corpora[lusor].velocitas / (c->campus.celeritas
        * 1.35f) * (1.0f - (f32)c->finis / (f32)HARENA_CARRUS_FINIS);

    si (   c->abest[lusor] || c->quies[lusor] != ZEPHYRUM
        || !c->corpora[lusor].in_ferro || !(vis > 0.0f))
    {
        redde 0.0f;
    }
    redde vis > 1.0f ? 1.0f : vis;
}

b32
harena_carrus_peractum (
    constans HarenaCarrus* c)
{
    redde c->finis > HARENA_CARRUS_FINIS;
}

vacuum
harena_carrus_resurgere (
           HarenaCarrus* c,
                  Pugna* p,
    constans PugnaMores* mores)
{
    i32 k;

    p->exitus    = PUGNA_PUGNATUR;
    p->eventuum  = ZEPHYRUM;
    c->reditus   = 0.0f;
    per (k = ZEPHYRUM; k < p->athletarum; k++)
    {
        pugna_athletam_erigere(p, mores, k, TUTUM_REDITUS);
        _ad_lucernam(c, p, k, QUIES_REDITUS);
    }
}

vacuum
harena_carrus_socium_ponere (
           HarenaCarrus* c,
                  Pugna* p,
    constans PugnaMores* mores,
                    b32  adest)
{
    si (!adest)
    {
        p->athletarum  = I;
        c->abest[I]    = VERUM;
        si (   _iacet(&p->athletae[ZEPHYRUM])
            && p->exitus == PUGNA_PUGNATUR)
        {
            p->exitus = PUGNA_PERDITA;
        }
        redde;
    }
    si (p->athletarum > I)
    {
        redde;
    }
    p->athletarum          = II;
    p->athletae[I].meta    = PUGNA_NEMO;
    p->athletae[I].series  = ZEPHYRUM;
    pugna_athletam_erigere(p, mores, I, TUTUM_REDITUS);
    /* gradu proximo: iuxta primum aut ad lucernam */
    c->corpora[I]  = c->corpora[ZEPHYRUM];
    c->quies[I]    = ZEPHYRUM;
    c->abest[I]    = VERUM;
    _athletam_scribere(c, p, I);
}

PugnaVoluntas
harena_carrus_automaton (
    constans HarenaCarrus* c,
                      i32  athleta)
{
    constans HarenaSemitae* s;
             PugnaVoluntas  v;

    memset(&v, ZEPHYRUM, magnitudo(v));
    s = harena_carrus_semitae(&c->campus, c->corpora[athleta].x);
    si (   s && !c->abest[athleta] && c->quies[athleta] == ZEPHYRUM)
    {
        HarenaSemitaeMotus m = harena_semitarum_automaton(s,
            &c->latera[athleta], c->corpora[athleta].x,
            c->corpora[athleta].velocitas,
            c->corpora[athleta].in_ferro);

        v.x       = (f32)m.latus;
        v.saltus  = m.saltus;
        v.fuga    = m.demittit;
        redde v;
    }
    v.saltus = !c->abest[athleta] && c->quies[athleta] == ZEPHYRUM
        && c->finis == ZEPHYRUM
        && harena_carrus_corporis_automaton(&c->campus,
            &c->corpora[athleta]);
    redde v;
}
