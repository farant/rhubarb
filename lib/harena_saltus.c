/* harena_saltus.c - vide harena_saltus.h */

#include "harena_saltus.h"
#include <math.h>
#include <string.h>

#define PRIMUM           II         /* solum a latere primum */
#define GIGANTIS         III        /* sola per hoc divisa eius sunt */
#define VARIETATES       VIII
#define TUTUM_REDITUS    1.2f       /* secundae: micat */
#define QUIES_REDITUS    XX         /* gradus */
#define TACTUS_IACENTIS  1.8f
#define LEVATIO          2.0f       /* secundae */
#define VITA_LEVATI      II
#define INERTIA          0.3f       /* baculus minus: nihil */
#define BACULI_PLENUM    0.75f      /* ultra: celeritas tota */
#define BACULI_MINIMUM   0.25f
#define VOLUTIO_PERACTA  1.0f       /* secundae: post fugam in aere
                                     * figura non iterum volvitur */
#define DEORSUM          0.5f
#define RESIDUI_CASUS    0.86f      /* per gradum: oculus ad lucernam
                                     * labitur, non salit */
#define GYRI_CELERITAS   9.0f       /* per secundam */
#define RECESSUS_AB      9.0f       /* duo propiores: nihil */
#define RECESSUS_PER     0.045f

interior vacuum
_nuntiare (
                Pugna* p,
    PugnaEventusGenus  genus,
                  i32  index,
                  f32  vis)
{
    PugnaEventus* e;

    si (p->eventuum >= PUGNA_EVENTUS)
    {
        redde;
    }
    e = &p->eventus[p->eventuum++];
    memset(e, ZEPHYRUM, magnitudo(*e));
    e->genus   = genus;
    e->index   = index;
    e->x       = p->athletae[index].x;
    e->y       = p->athletae[index].y;
    e->z       = p->athletae[index].z;
    e->ante_x  = p->athletae[index].ante_x;
    e->ante_z  = p->athletae[index].ante_z;
    e->vis     = vis;
}

interior b32
_iacet (
    constans PugnaAthleta* a)
{
    redde a->vita <= ZEPHYRUM;
}

/* corpus athletae: solitum, auctibus eius mutatum */
interior SaltatorMores
_corpus (
      constans PugnaMores* mores,
    constans PugnaAthleta* a)
{
    SaltatorMores m       = harena_saltus_mores_corporis();
              f32 cursus  = 1.0f + a->cursus_auctus;
              f32 saltus  = 1.0f + a->saltus_auctus;

    m.celeritas          *= cursus;
    m.acceleratio        *= cursus;
    m.frictio            *= cursus;
    m.acceleratio_aeris  *= cursus;
    m.frictio_aeris      *= cursus;
    /* gravitas eadem manet: tempus radicem altitudinis sequitur */
    m.saltus_altitudo  *= saltus;
    m.saltus_tempus    *= (f32)sqrt((f64)saltus);
    m.saltus_aeris     = mores->saltus_aeris + (s32)a->saltus_additi;
    redde m;
}

/* locus et aspectus lusoris in athletam */
interior vacuum
_athletam_scribere (
    constans HarenaSaltus* s,
                    Pugna* p,
                      i32  k)
{
    constans SaltatorLusor* l = &s->ludi[k].lusor;
              PugnaAthleta* a = &p->athletae[k];
                       f32  g = s->gyrus[k];

    a->x           = saltator_lusor_x(l);
    a->y           = saltator_lusor_pes(l);
    a->z           = 0.0f;
    a->vx          = l->vx;
    a->vy          = l->vy;
    a->vz          = 0.0f;
    a->in_solo     = l->in_solo;
    a->solum       = a->y;
    a->saltus_usi  = l->saltus_usi;
    a->ante_x      = g;
    /* per faciem ad spectantem versus vertitur */
    a->ante_z   = (f32)sqrt((f64)(1.0f - g * g));
}

interior vacuum
_actum (
    PugnaAthleta* a,
      PugnaActus  actus)
{
    a->actus   = actus;
    a->tempus  = 0.0f;
}

/* baculus obliquus aut non omnino pulsus currentem non tardat */
interior f32
_baculus (
    f32 x)
{
    f32 a = x < 0.0f ? -x : x;

    si (a <= INERTIA)
    {
        redde 0.0f;
    }
    a = a >= BACULI_PLENUM ? 1.0f : BACULI_MINIMUM + (1.0f
        - BACULI_MINIMUM) * (a - INERTIA) / (BACULI_PLENUM - INERTIA);
    redde x < 0.0f ? -a : a;
}

/* lusor ad lucernam communem, motu nullo */
interior vacuum
_ad_lucernam (
    HarenaSaltus* s,
           Pugna* p,
             i32  k)
{
    constans SaltatorRes* res = &s->campus.res[s->statio];

    saltator_lusor_ponere(&s->ludi[k].lusor, res->x, res->y);
    s->quies[k] = QUIES_REDITUS;
    _athletam_scribere(s, p, k);
}

interior vacuum
_oculum_metiri (
    constans HarenaSaltus* s,
           constans Pugna* p,
                      f32* x,
                      f32* y,
                      f32* recessus)
{
    constans SaltatorOculus* a = &s->ludi[ZEPHYRUM].oculus;
    constans SaltatorOculus* b = &s->ludi[I].oculus;
                        f32  d;
                        f32  h;

    *x         = a->x;
    *y         = a->y;
    *recessus  = 0.0f;
    si (p->athletarum < II)
    {
        redde;
    }
    *x  = (a->x + b->x) * 0.5f;
    *y  = (a->y + b->y) * 0.5f;
    d   = p->athletae[ZEPHYRUM].x - p->athletae[I].x;
    d   = d < 0.0f ? -d : d;
    /* fenestra latior quam alta est */
    h = (p->athletae[ZEPHYRUM].y - p->athletae[I].y) * 1.8f;
    h = h < 0.0f ? -h : h;
    d = d > h ? d : h;
    *recessus = d > RECESSUS_AB ? (d - RECESSUS_AB) * RECESSUS_PER
        : 0.0f;
}

b32
harena_saltus_solum_est (
    s32 per_sola,
    s32 profunditas)
{
    redde per_sola > ZEPHYRUM && profunditas >= PRIMUM
        && (profunditas - PRIMUM) % per_sola == ZEPHYRUM
        && profunditas % GIGANTIS != ZEPHYRUM;
}

b32
harena_saltus_incipere (
            HarenaSaltus* s,
                   Pugna* p,
     constans PugnaMores* mores,
                     i64  semen,
                     s32  profunditas,
                 Piscina* piscina)
{
     SaltatorMores corporis  = harena_saltus_mores_corporis();
     SaltatorMores aucti     = _corpus(mores,
         &p->athletae[ZEPHYRUM]);
    PiscinaNotatio nota      = piscina_notare(piscina);
               b32 probatum  = FALSUM;
               i32 k;

    /* saltus in aere solitus omnibus est: cum eo probatur. Sine eo
     * quaesitio saepe secundas integras capit */
    corporis.saltus_aeris = mores->saltus_aeris;
    memset(s, ZEPHYRUM, magnitudo(*s));
    per (k = ZEPHYRUM; k < VARIETATES && !probatum; k++)
    {
        harena_saltus_campum_generare(semen, profunditas, k,
            &s->campus);
        probatum = harena_saltus_campum_probare(&s->campus, &corporis,
            piscina, &s->via);
        piscina_reficere(piscina, nota);
    }
    si (!probatum)
    {
        redde FALSUM;
    }
    si (memcmp(&aucti, &corporis, magnitudo(aucti)) != ZEPHYRUM)
    {
        /* machina corpore vero currit: via eius denuo quaeritur */
        (vacuum)harena_saltus_campum_probare(&s->campus, &aucti,
            piscina, &s->via);
        piscina_reficere(piscina, nota);
    }
    s->profunditas  = profunditas;
    s->statio       = s->campus.initium;
    memset(p->creaturae, ZEPHYRUM, magnitudo(p->creaturae));
    memset(p->dona, ZEPHYRUM, magnitudo(p->dona));
    p->eventuum  = ZEPHYRUM;
    p->exitus    = PUGNA_PUGNATUR;
    per (k = ZEPHYRUM; k < PUGNA_ATHLETAE; k++)
    {
        PugnaAthleta* a = &p->athletae[k];

        corporis = _corpus(mores, a);
        saltator_ludus_incipere(&s->ludi[k], &s->campus, &corporis);
        s->gyrus[k]  = 1.0f;
        a->vita      = a->vita < I ? I : a->vita;
        a->vita      = a->vita > mores->vita ? mores->vita : a->vita;
        a->meta      = PUGNA_NEMO;
        a->tutum     = 0.0f;
        a->gelu      = 0.0f;
        a->series    = ZEPHYRUM;
        _actum(a, PUGNA_LIBER);
        _athletam_scribere(s, p, k);
    }
    s->oculus_x    = s->ludi[ZEPHYRUM].oculus.x;
    s->oculus_y    = s->ludi[ZEPHYRUM].oculus.y;
    s->residuum_x  = 0.0f;
    s->residuum_y  = 0.0f;
    redde VERUM;
}

/* lucerna ulterior ambobus valet */
interior vacuum
_lucernam_communem (
    HarenaSaltus* s,
             i32  statio)
{
    i32 k;

    si (s->campus.res[statio].x > s->campus.res[s->statio].x)
    {
        s->statio = statio;
    }
    per (k = ZEPHYRUM; k < PUGNA_ATHLETAE; k++)
    {
        s->ludi[k].statio = s->statio;
    }
}

interior vacuum
_corda_communia (
    HarenaSaltus* s)
{
    i32 k;

    per (k = ZEPHYRUM; k < s->campus.numerus; k++)
    {
        b32 capta = s->ludi[ZEPHYRUM].captae[k] || s->ludi[I].captae[k];

        s->ludi[ZEPHYRUM].captae[k]  = capta;
        s->ludi[I].captae[k]         = capta;
    }
}

interior vacuum
_laedere (
           HarenaSaltus* s,
                  Pugna* p,
                    i32  k)
{
    PugnaAthleta* a = &p->athletae[k];

    /* ubi laesus est; locus novus post hoc scribitur */
    _nuntiare(p, PUGNA_EVENTUS_LAEDITUR, k, 1.0f);
    a->vita--;
    s->quies[k] = QUIES_REDITUS;
    si (_iacet(a))
    {
        a->vita = ZEPHYRUM;
        _actum(a, PUGNA_IACET);
        _athletam_scribere(s, p, k);
        _nuntiare(p, PUGNA_EVENTUS_CECIDIT, k, 0.0f);
        redde;
    }
    a->tutum = TUTUM_REDITUS;
    _actum(a, PUGNA_LIBER);
}

/* bulla fugae, eadem quae in pugna: in solo solita, in aere semel;
 * iterum in aere ex additis solis. Spinas et foveas non vitat */
interior vacuum
_fugam_agere (
              HarenaSaltus* s,
                     Pugna* p,
       constans PugnaMores* mores,
    constans PugnaVoluntas* petita,
                       i32  k,
                       b32  licet)
{
     PugnaAthleta* a = &p->athletae[k];
    SaltatorLusor* l = &s->ludi[k].lusor;

    a->petit_fugam  -= PUGNA_DT;
    si (petita->fuga && !a->prior_fuga)
    {
        a->petit_fugam = mores->memoria > PUGNA_DT ? mores->memoria
            : PUGNA_DT;
    }
    pugna_fugas_reficere(mores, a, PUGNA_DT);
    si (l->in_solo)
    {
        s->fugae_aeris[k] = ZEPHYRUM;
    }
    si (   !licet || a->petit_fugam <= 0.0f || l->fuga > 0.0f
        || !pugna_fugam_sumere(mores, a, s->fugae_aeris[k] > ZEPHYRUM))
    {
        redde;
    }
    s->fugae_aeris[k]  += l->in_solo ? ZEPHYRUM : I;
    a->petit_fugam     = 0.0f;
    saltator_lusor_fugere(l, _baculus(petita->x),
        pugna_fugae_celeritas(mores, a), mores->fuga_tempus);
    s->gyrus[k] = l->facies;
    _actum(a, PUGNA_FUGIT);
    _athletam_scribere(s, p, k);
    _nuntiare(p, PUGNA_EVENTUS_FUGIT, k, 1.0f);
}

interior vacuum
_lusorem_agere (
              HarenaSaltus* s,
                     Pugna* p,
       constans PugnaMores* mores,
    constans PugnaVoluntas* petita,
                       i32  k,
                       f32  dimidium)
{
        PugnaAthleta* a         = &p->athletae[k];
       SaltatorLudus* l         = &s->ludi[k];
                 b32  steterat  = l->lusor.in_solo;
                 f32  lapsus    = -l->lusor.vy;
    SaltatorVoluntas  v;
                 f32  gyri   = GYRI_CELERITAS * PUGNA_DT;
                 b32  licet  = FALSUM;
                 i32  vexilla;

    memset(&v, ZEPHYRUM, magnitudo(v));
    l->mores = _corpus(mores, a);
    si (_iacet(a) || s->quies[k] > ZEPHYRUM || s->finis > ZEPHYRUM)
    {
        s->quies[k] -= s->quies[k] > ZEPHYRUM ? I : ZEPHYRUM;
        /* bulla tenta post quietem non salit */
        v.saltus = petita->saltus && l->lusor.saltus_prior;
    }
    alioquin
    {
        v.x        = _baculus(petita->x);
        v.deorsum  = petita->z > DEORSUM;
        v.saltus   = petita->saltus;
        licet      = VERUM;
    }
    _fugam_agere(s, p, mores, petita, k, licet);
    vexilla    = saltator_ludus_gradi(l, &v, dimidium);
    a->tempus  += PUGNA_DT;
    a->tutum   = a->tutum > PUGNA_DT ? a->tutum - PUGNA_DT : 0.0f;
    si (l->lusor.facies > 0.0f)
    {
        s->gyrus[k] = s->gyrus[k] + gyri > 1.0f ? 1.0f
            : s->gyrus[k] + gyri;
    }
    alioquin
    {
        s->gyrus[k] = s->gyrus[k] - gyri < -1.0f ? -1.0f
            : s->gyrus[k] - gyri;
    }
    si (vexilla & SALTATOR_MORTUUS)
    {
        _laedere(s, p, k);
        _athletam_scribere(s, p, k);
        redde;
    }
    si (a->actus == PUGNA_FUGIT && l->lusor.fuga <= 0.0f)
    {
        _actum(a, PUGNA_LIBER);
        a->tempus      = VOLUTIO_PERACTA;
        a->fugae_mora  = mores->fuga_mora;
    }
    _athletam_scribere(s, p, k);
    si (vexilla & SALTATOR_SALUIT)
    {
        a->tempus = 0.0f;
        /* I a solo, II in aere */
        _nuntiare(p, PUGNA_EVENTUS_SALIT, k, l->lusor.saltus_usi
            > ZEPHYRUM ? 2.0f : 1.0f);
    }
    alioquin si (!steterat && l->lusor.in_solo)
    {
        a->tempus = 0.0f;
        /* celeritas cadentis; 0 apud alios: ignota */
        _nuntiare(p, PUGNA_EVENTUS_DESCENDIT, k, lapsus > 0.1f ? lapsus
            : 0.1f);
    }
    si (vexilla & SALTATOR_CEPIT)
    {
        a->vita += a->vita < mores->vita ? I : ZEPHYRUM;
        _nuntiare(p, PUGNA_EVENTUS_SANAT, k, (f32)a->vita);
    }
    si (vexilla & SALTATOR_STETIT)
    {
        _lucernam_communem(s, l->statio);
    }
    si ((vexilla & SALTATOR_VICIT) && s->finis == ZEPHYRUM)
    {
        s->finis = I;
        _nuntiare(p, PUGNA_EVENTUS_VICTORIA, k, 0.0f);
    }
}

/* unus iacet: alter prope stans eum levat */
interior vacuum
_levare (
           HarenaSaltus* s,
                  Pugna* p,
    constans PugnaMores* mores)
{
    i32 iacens  = _iacet(&p->athletae[ZEPHYRUM]) ? ZEPHYRUM : I;
    f32 x       = p->athletae[I].x - p->athletae[ZEPHYRUM].x;
    f32 y       = p->athletae[I].y - p->athletae[ZEPHYRUM].y;

    si (   !_iacet(&p->athletae[iacens])
        || _iacet(&p->athletae[I - iacens])
        || x * x + y * y > TACTUS_IACENTIS * TACTUS_IACENTIS)
    {
        s->levatio = 0.0f;
        redde;
    }
    s->levatio += PUGNA_DT;
    si (s->levatio < LEVATIO)
    {
        redde;
    }
    s->levatio = 0.0f;
    pugna_athletam_erigere(p, mores, iacens, TUTUM_REDITUS);
    p->athletae[iacens].vita = VITA_LEVATI;
    _nuntiare(p, PUGNA_EVENTUS_SANAT, iacens, (f32)VITA_LEVATI);
}

/* qui longe post alterum manet ad lucernam fertur, si haec propius
 * alterum est */
interior vacuum
_coniungere (
    HarenaSaltus* s,
           Pugna* p)
{
    f32 d       = p->athletae[I].x - p->athletae[ZEPHYRUM].x;
    i32 tardus  = d > 0.0f ? ZEPHYRUM : I;

    d = d < 0.0f ? -d : d;
    si (   d > HARENA_SALTUS_DISTANTIA
        && s->campus.res[s->statio].x > p->athletae[tardus].x)
    {
        _ad_lucernam(s, p, tardus);
        p->athletae[tardus].tutum = TUTUM_REDITUS;
    }
}

vacuum
harena_saltus_gradi (
              HarenaSaltus* s,
                     Pugna* p,
       constans PugnaMores* mores,
    constans PugnaVoluntas* voluntates,
                       f32  dimidium)
{
    f32 x;
    f32 y;
    f32 recessus;
    b32 stat = FALSUM;
    i32 k;

    p->eventuum = ZEPHYRUM;
    p->passus++;
    s->finis += s->finis > ZEPHYRUM ? I : ZEPHYRUM;
    per (k = ZEPHYRUM; k < PUGNA_ATHLETAE; k++)
    {
        si (k < p->athletarum)
        {
            _lusorem_agere(s, p, mores, &voluntates[k], k, dimidium);
            stat = stat || !_iacet(&p->athletae[k]);
        }
        p->athletae[k].prior_ictus   = voluntates[k].ictus;
        p->athletae[k].prior_saltus  = voluntates[k].saltus;
        p->athletae[k].prior_fuga    = voluntates[k].fuga;
    }
    _corda_communia(s);
    si (p->athletarum > I)
    {
        _levare(s, p, mores);
        _coniungere(s, p);
    }
    si (!stat)
    {
        p->exitus = PUGNA_PERDITA;
    }
    _oculum_metiri(s, p, &x, &y, &recessus);
    /* unus: oculus saltatoris ipse, sed post casum a loco casus
     * labitur; duo: idem lente */
    si (p->athletarum < II)
    {
        si (s->quies[ZEPHYRUM] == QUIES_REDITUS)
        {
            s->residuum_x = s->oculus_x - x;
            s->residuum_y = s->oculus_y - y;
        }
        s->oculus_x    = x + s->residuum_x;
        s->oculus_y    = y + s->residuum_y;
        s->residuum_x  *= RESIDUI_CASUS;
        s->residuum_y  *= RESIDUI_CASUS;
    }
    alioquin
    {
        s->oculus_x += (x - s->oculus_x) * 0.15f;
        s->oculus_y += (y - s->oculus_y) * 0.15f;
    }
    s->recessus += (recessus - s->recessus) * 0.08f;
}

b32
harena_saltus_peractum (
    constans HarenaSaltus* s)
{
    redde s->finis > HARENA_SALTUS_FINIS;
}

vacuum
harena_saltus_resurgere (
           HarenaSaltus* s,
                  Pugna* p,
    constans PugnaMores* mores)
{
    i32 k;

    p->exitus    = PUGNA_PUGNATUR;
    p->eventuum  = ZEPHYRUM;
    s->levatio   = 0.0f;
    per (k = ZEPHYRUM; k < p->athletarum; k++)
    {
        pugna_athletam_erigere(p, mores, k, TUTUM_REDITUS);
        _ad_lucernam(s, p, k);
    }
}

vacuum
harena_saltus_socium_ponere (
           HarenaSaltus* s,
                  Pugna* p,
    constans PugnaMores* mores,
                    b32  adest)
{
    s->levatio = 0.0f;
    si (!adest)
    {
        /* abeunte altero, qui restat iacere non potest */
        p->athletarum = I;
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
    s->ludi[I]             = s->ludi[ZEPHYRUM];
    s->gyrus[I]            = s->gyrus[ZEPHYRUM];
    p->athletae[I].meta    = PUGNA_NEMO;
    p->athletae[I].series  = ZEPHYRUM;
    pugna_athletam_erigere(p, mores, I, TUTUM_REDITUS);
    /* primus fortasse in aere est: a lucerna si iacet, aliter iuxta */
    _athletam_scribere(s, p, I);
}

PugnaVoluntas
harena_saltus_automaton (
    constans HarenaSaltus* s)
{
    PugnaVoluntas v;
              i32 k = s->ludi[ZEPHYRUM].gradus;
              i32 g = k < s->via.numerus ? s->via.gradus[k] : ZEPHYRUM;

    memset(&v, ZEPHYRUM, magnitudo(v));
    v.x       = (g & HARENA_VIA_DEXTRORSUM) ? 1.0f
        : (g & HARENA_VIA_SINISTRORSUM) ? -1.0f : 0.0f;
    v.z       = (g & HARENA_VIA_DEORSUM) ? 1.0f : 0.0f;
    v.saltus  = (g & HARENA_VIA_SALTUS) != ZEPHYRUM;
    redde v;
}
