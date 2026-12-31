/* pugna.c - vide pugna.h */

#include "pugna.h"
#include <math.h>
#include <string.h>

#define CRASSITUDO      1.0f           /* murorum */
#define MURI_ALTITUDO   8.0f
#define UNDAE_MAXIMA      XII       /* creaturae in unda una */
#define ATHLETAE_RADIUS 0.35f
#define ATHLETAE_ALTITUDO 1.6f
#define VOLUNTAS_MINIMA 0.3f           /* baculus infra hanc quiescit */
#define CANDOR          0.09f
#define MORS            0.28f
#define NATALIS_ALTITUDO 7.0f
#define SERIEI_MORA     1.4f
#define GELU_VULNERIS   0.08f
#define PARS_SEQUENS    0.6f           /* admonitionis: se vertit */
#define MITIS_CELERITAS 0.6f           /* pars celeritatis iratae */
#define DONI_TACTUS     0.64f          /* quadratum distantiae */
#define NIHIL_FERE      0.0001f
/* in terra vera: qui altius distant se non tangunt */
#define GRADUS_CORPORUM 1.6f
#define DISTANTIA_DUCIS 1000.0f
/* vagans rarius salit quam petens */
#define VAGATIONIS_MORA 2.2f
#define TOLLIT          3.5f           /* ictus ultimus sursum pellit */
#define ANGULUS_TOTUS   180.0f
#define PARS_ULTIMI     0.55f          /* catenae perpetuae: denuo */
#define PROCUL          1.001f    /* margo rotundationis */


/* ==================================================
 * Arithmetica determinata
 * ================================================== */

interior f32
_radix (
    f32 x)
{
    redde x > 0.0f ? (f32)sqrt((duplex)x) : 0.0f;
}

interior f32
_minimum (
    f32 a,
    f32 b)
{
    redde a < b ? a : b;
}

interior f32
_maximum (
    f32 a,
    f32 b)
{
    redde a > b ? a : b;
}

/* cosinus anguli 0 .. 180 graduum, serie potentiarum: idem ubique */
interior f32
_cosinus_graduum (
    f32 gradus)
{
    f32 x = _minimum(_maximum(gradus, 0.0f), 180.0f)
        * 0.01745329252f;
    f32 q = x * x;

    redde 1.0f - q / 2.0f * (1.0f - q / 12.0f * (1.0f - q / 30.0f
        * (1.0f - q / 56.0f * (1.0f - q / 90.0f * (1.0f - q / 132.0f
        * (1.0f - q / 182.0f))))));
}

/* vectorem ad unitatem; FALSUM si paene nullus */
interior b32
_normare (
    f32* x,
    f32* z,
    f32* longitudo)
{
    f32 l = _radix(*x * *x + *z * *z);

    si (longitudo)
    {
        *longitudo = l;
    }
    si (l < NIHIL_FERE)
    {
        redde FALSUM;
    }
    *x /= l;
    *z /= l;
    redde VERUM;
}

/* aspectum versus (ad_x, ad_z) convertere, @k per secundam */
interior vacuum
_convertere (
    f32* ante_x,
    f32* ante_z,
    f32  ad_x,
    f32  ad_z,
    f32  k,
    f32  dt)
{
    f32 pars = _minimum(k * dt, 1.0f);
    f32 x;
    f32 z;

    si (*ante_x * ad_x + *ante_z * ad_z < -0.98f)
    {
        /* paene adversi: medium nullum est; per latus eatur */
        x        = *ante_x - *ante_z * 0.3f;
        z        = *ante_z + *ante_x * 0.3f;
        *ante_x  = x;
        *ante_z  = z;
    }
    x = *ante_x + (ad_x - *ante_x) * pars;
    z = *ante_z + (ad_z - *ante_z) * pars;
    si (_normare(&x, &z, NIHIL))
    {
        *ante_x = x;
        *ante_z = z;
    }
    alioquin
    {
        *ante_x = ad_x;
        *ante_z = ad_z;
    }
}

/* iter ictus: lente incipit, ad ictum ipsum finitur; 0 .. I */
interior f32
_lenis (
    f32 t)
{
    f32 u = _minimum(_maximum(t, 0.0f), 1.0f);

    redde u * u * (3.0f - 2.0f * u);
}


/* ==================================================
 * Communia
 * ================================================== */

interior vacuum
_nuntiare (
                Pugna* p,
    PugnaEventusGenus  genus,
                  i32  index,
                  f32  x,
                  f32  y,
                  f32  z,
                  f32  ante_x,
                  f32  ante_z,
                  f32  vis)
{
    PugnaEventus* e;

    si (p->eventuum >= PUGNA_EVENTUS)
    {
        redde;
    }
    e          = &p->eventus[p->eventuum++];
    e->genus   = genus;
    e->index   = index;
    e->x       = x;
    e->y       = y;
    e->z       = z;
    e->ante_x  = ante_x;
    e->ante_z  = ante_z;
    e->vis     = vis;
}

interior vacuum
_athleta_nuntiat (
                Pugna* p,
    PugnaEventusGenus  genus,
                  i32  index,
                  f32  vis)
{
    constans PugnaAthleta* a = &p->athletae[index];

    _nuntiare(p, genus, index, a->x, a->y, a->z, a->ante_x, a->ante_z,
        vis);
}

interior vacuum
_creatura_nuntiat (
                Pugna* p,
    PugnaEventusGenus  genus,
                  i32  index,
                  f32  vis)
{
    constans PugnaCreatura* c = &p->creaturae[index];

    _nuntiare(p, genus, index, c->x, c->y, c->z, c->ante_x, c->ante_z,
        vis);
}

/* corpus quadratum, pedibus in (x, y, z), per capsas movere. Redde: in
 * solo stat */
interior b32
_movere (
    constans Pugna* p,
               b32  athleta,
               f32* x,
               f32* y,
               f32* z,
               f32  radius,
               f32  altitudo,
               f32  medium_x,
               f32  my,
               f32  medium_z)
{
      CollisioCorpus corpus;
    CollisioEffectus effectus;
                 f32 motus[COLLISIO_AXES];

    si (p->terra)
    {
        redde p->terra->movere(p->terra->contextus, athleta, x, y, z,
            radius, altitudo, medium_x, my, medium_z);
    }
    corpus.minimum[COLLISIO_X]  = *x - radius;
    corpus.minimum[COLLISIO_Y]  = *y;
    corpus.minimum[COLLISIO_Z]  = *z - radius;
    corpus.mensura[COLLISIO_X]  = radius * 2.0f;
    corpus.mensura[COLLISIO_Y]  = altitudo;
    corpus.mensura[COLLISIO_Z]  = radius * 2.0f;
    corpus.compressum           = FALSUM;
    motus[COLLISIO_X]           = medium_x;
    motus[COLLISIO_Y]           = my;
    motus[COLLISIO_Z]           = medium_z;
    collisio_movere(&corpus, p->capsae, p->capsarum, motus, FALSUM,
        &effectus);
    *x = corpus.minimum[COLLISIO_X] + radius;
    *y = corpus.minimum[COLLISIO_Y];
    *z = corpus.minimum[COLLISIO_Z] + radius;
    redde effectus.retro[COLLISIO_Y] != COLLISIO_NULLA;
}

/* altitudo soli in (x, z); conclave: 0 */
interior vacuum
_solum_legere (
    constans Pugna* p,
               f32  x,
               f32  z,
               f32* solum)
{
    si (p->terra)
    {
        (vacuum)p->terra->solum(p->terra->contextus, x, z, solum);
    }
}

/* altitudines nimis distant ut corpora se tangant? */
interior b32
_dirempti (
    constans Pugna* p,
               f32  a,
               f32  b)
{
    f32 d = a - b;

    redde p->terra && (d > GRADUS_CORPORUM || d < -GRADUS_CORPORUM);
}

interior f32
_creaturae_radius (
    constans PugnaCreatura* c)
{
    redde 0.5f * c->scala;
}

/* quantum corpus alienum ultra unitatem eminet: distantiae ad ingentem
 * a latere eius numerantur; ceteris 0 */
interior f32
_eminentia (
    constans PugnaCreatura* c)
{
    redde c->aliena ? _maximum(0.5f * c->scala - 0.5f, 0.0f) : 0.0f;
}

/* ferri potest? */
interior b32
_viva (
    constans PugnaCreatura* c)
{
    redde c->adest && c->motus != PUGNA_MORITUR
        && c->motus != PUGNA_PARTITUR;
}

interior vacuum
_creaturae_motum_ponere (
    PugnaCreatura* c,
       PugnaMotus  motus)
{
    c->motus   = motus;
    c->tempus  = 0.0f;
}

interior vacuum
_actum_ponere (
    PugnaAthleta* a,
      PugnaActus  actus)
{
    a->actus      = actus;
    a->tempus     = 0.0f;
    a->percussit  = FALSUM;
}


/* ==================================================
 * Vulnera
 * ================================================== */

/* cor interdum relinquitur */
interior vacuum
_donum_relinquere (
                     Pugna* p,
       constans PugnaMores* m,
    constans PugnaCreatura* c)
{
    i32 k;

    si (sors_f32(&p->sors) >= m->doni_sors)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < PUGNA_DONA; k++)
    {
        PugnaDonum* d = &p->dona[k];

        si (d->adest)
        {
            perge;
        }
        d->adest   = VERUM;
        d->x       = c->x;
        d->y       = c->solum;
        d->z       = c->z;
        d->tempus  = m->doni_tempus;
        _nuntiare(p, PUGNA_EVENTUS_DONUM, k, d->x, d->y, d->z, 0.0f,
            1.0f, 0.0f);
        redde;
    }
}

/* corda senescunt; vulneratus tangens sanatur */
interior vacuum
_dona_curare (
                  Pugna* p,
    constans PugnaMores* m,
                    f32  dt)
{
    i32 j;
    i32 k;

    per (k = ZEPHYRUM; k < PUGNA_DONA; k++)
    {
        PugnaDonum* d = &p->dona[k];

        si (!d->adest)
        {
            perge;
        }
        d->tempus -= dt;
        per (j = ZEPHYRUM; j < p->athletarum && d->adest; j++)
        {
            PugnaAthleta* a = &p->athletae[j];
                     f32  x = a->x - d->x;
                     f32  z = a->z - d->z;

            si (   a->actus == PUGNA_IACET || a->vita >= m->vita
                || a->y - d->y > 1.0f || _dirempti(p, a->y, d->y)
                || x * x + z * z > DONI_TACTUS)
            {
                perge;
            }
            a->vita   += m->doni_vita;
            a->vita   = a->vita > m->vita ? m->vita : a->vita;
            d->adest  = FALSUM;
            _athleta_nuntiat(p, PUGNA_EVENTUS_SANAT, j,
                (f32)m->doni_vita);
        }
        si (d->tempus <= 0.0f)
        {
            d->adest = FALSUM;
        }
    }
}

interior vacuum
_creaturam_ferire (
                  Pugna* p,
    constans PugnaMores* m,
                    i32  index,
                    s32  damnum,
                    f32  ad_x,
                    f32  ad_z,
                    f32  impulsus,
                    f32  tollit,
                    f32  gelu)
{
    PugnaCreatura* c = &p->creaturae[index];

    si (c->aliena)
    {
        c->accepti++;
        c->acceptum  += damnum;
        c->candor    = CANDOR;
        _nuntiare(p, PUGNA_EVENTUS_PERCUTIT, index,
            c->x - ad_x * _creaturae_radius(c), c->y + 0.9f,
            c->z - ad_z * _creaturae_radius(c), ad_x, ad_z,
            (f32)damnum);
        redde;
    }
    c->vita    -= damnum;
    /* mitis percussa statim irascitur; fugiens non */
    si (   c->genus == PUGNA_SPORA && c->motus != PUGNA_TIMET
        && c->motus != PUGNA_REVERTITUR
        /* mitis dolet solum si fugiebat */
        && c->motus != PUGNA_DOLET)
    {
        c->irata = VERUM;
    }
    c->candor  = CANDOR;
    c->vx      = ad_x * impulsus;
    c->vz      = ad_z * impulsus;
    c->gelu    = gelu;
    _nuntiare(p, PUGNA_EVENTUS_PERCUTIT, index, c->x,
        c->y + 0.45f * c->scala, c->z, ad_x, ad_z, (f32)damnum);
    si (c->vita > ZEPHYRUM)
    {
        si (tollit > 0.0f)
        {
            c->vy = tollit;
        }
        _creaturae_motum_ponere(c, PUGNA_DOLET);
        redde;
    }
    si (c->genus == PUGNA_LIMAX && m->limax_partitur && c->scala > 0.9f)
    {
        _creaturae_motum_ponere(c, PUGNA_PARTITUR);
        redde;
    }
    _creaturae_motum_ponere(c, PUGNA_MORITUR);
    _creatura_nuntiat(p, PUGNA_EVENTUS_MORITUR, index, c->scala);
    _donum_relinquere(p, m, c);
}

interior vacuum
_athletam_laedere (
                  Pugna* p,
    constans PugnaMores* m,
                    i32  index,
                    s32  damnum,
                    f32  ad_x,
                    f32  ad_z)
{
    PugnaAthleta* a = &p->athletae[index];

    a->vita         -= damnum;
    a->tutum        = m->tutum_tempus;
    a->vx           = ad_x * m->laesus_impulsus;
    a->vz           = ad_z * m->laesus_impulsus;
    a->gelu         = GELU_VULNERIS;
    a->petit_ictum  = 0.0f;
    a->series       = ZEPHYRUM;
    _athleta_nuntiat(p, PUGNA_EVENTUS_LAEDITUR, index, (f32)damnum);
    si (a->vita > ZEPHYRUM)
    {
        _actum_ponere(a, PUGNA_LAESUS);
        redde;
    }
    a->vita = ZEPHYRUM;
    _actum_ponere(a, PUGNA_IACET);
    _athleta_nuntiat(p, PUGNA_EVENTUS_CECIDIT, index, 0.0f);
}

/* tangi potest? */
interior b32
_feriri_potest (
    constans PugnaAthleta* a,
      constans PugnaMores* m)
{
    redde a->actus != PUGNA_IACET && a->tutum <= 0.0f
        && !(a->actus == PUGNA_FUGIT && m->fuga_tuta);
}

b32
pugna_corpus_movere (
    constans Pugna* pugna,
               f32* x,
               f32* y,
               f32* z,
               f32  radius,
               f32  altitudo,
               f32  motus_x,
               f32  motus_y,
               f32  motus_z)
{
    redde _movere(pugna, FALSUM, x, y, z, radius, altitudo, motus_x,
        motus_y, motus_z);
}

b32
pugna_athletam_ferire (
                  Pugna* pugna,
    constans PugnaMores* mores,
                    i32  index,
                    s32  damnum,
                    f32  ad_x,
                    f32  ad_z)
{
    si (   index >= pugna->athletarum
        || !_feriri_potest(&pugna->athletae[index], mores))
    {
        redde FALSUM;
    }
    _athletam_laedere(pugna, mores, index, damnum, ad_x, ad_z);
    redde VERUM;
}

b32
pugna_creaturam_percutere (
                  Pugna* pugna,
    constans PugnaMores* mores,
                    i32  index,
                    s32  damnum,
                    f32  ad_x,
                    f32  ad_z,
                    f32  impulsus)
{
    si (index >= PUGNA_CREATURAE || !_viva(&pugna->creaturae[index]))
    {
        redde FALSUM;
    }
    _creaturam_ferire(pugna, mores, index, damnum, ad_x, ad_z, impulsus,
        0.0f, 0.0f);
    redde VERUM;
}


/* ==================================================
 * Athleta
 * ================================================== */

/* creatura viva proxima intra @distantiam et angulum */
interior i32
_proxima (
           constans Pugna* p,
    constans PugnaAthleta* a,
                      f32  ad_x,
                      f32  ad_z,
                      f32  distantia,
                      f32  angulus)
{
    i32 optima   = PUGNA_NEMO;
    f32 minima   = distantia;
    f32 cosinus  = _cosinus_graduum(angulus);
    i32 k;

    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
        constans PugnaCreatura* c = &p->creaturae[k];
                           f32  x = c->x - a->x;
                           f32  z = c->z - a->z;
                           f32  l;

        /* desuper solum metae refert, non altitudo salientis */
        si (   !_viva(c) || c->motus == PUGNA_NASCITUR
            || _dirempti(p, a->solum, c->solum))
        {
            perge;
        }
        si (!_normare(&x, &z, &l))
        {
            redde k;
        }
        l -= _eminentia(c);
        si (l < minima && x * ad_x + z * ad_z >= cosinus)
        {
            minima = l;
            optima = k;
        }
    }
    redde optima;
}

f32
pugna_ictus_distantia (
      constans PugnaMores* mores,
    constans PugnaAthleta* athleta)
{
    redde mores->ictus[athleta->ictus].distantia + athleta->portata
        + athleta->ictus_longior;
}

b32
pugna_ictus_ultimus (
    constans PugnaAthleta* athleta)
{
    redde athleta->ictus == PUGNA_ICTUUM - I;
}

f32
pugna_ictus_angulus (
      constans PugnaMores* mores,
    constans PugnaAthleta* athleta)
{
    si (athleta->finis_circumit && pugna_ictus_ultimus(athleta))
    {
        redde ANGULUS_TOTUS;
    }
    redde _minimum(mores->ictus[athleta->ictus].angulus
        + athleta->ictus_latior, ANGULUS_TOTUS);
}

f32
pugna_impressionis_distantia (
      constans PugnaMores* mores,
    constans PugnaAthleta* athleta)
{
    redde mores->impressio_distantia
        * (1.0f + athleta->impressio_aucta);
}

/* duo primi alternant, ultimus semper idem: catena longior eosdem
 * gestus repetit */
interior i32
_ictus_ordinis (
    constans PugnaAthleta* a,
                      i32  ordo)
{
    si (ordo + I >= PUGNA_ICTUUM + a->ictus_additi)
    {
        redde PUGNA_ICTUUM - I;
    }
    redde ordo % (PUGNA_ICTUUM - I);
}

/* licetne nunc ictum proximum catenae incipere? */
interior b32
_catena_licet (
      constans PugnaMores* m,
    constans PugnaAthleta* a)
{
    constans PugnaMosIctus* i = &m->ictus[a->ictus];

    si (pugna_ictus_ultimus(a))
    {
        redde a->catena_perpetua && a->tempus >= i->finis * PARS_ULTIMI;
    }
    redde i->catena > 0.0f && a->tempus >= i->catena;
}

b32
pugna_ulla_percussa (
    constans PugnaAthleta* athleta)
{
    i32 summa = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < PUGNA_VEXILLA; k++)
    {
        summa |= athleta->percussae[k];
    }
    redde summa != ZEPHYRUM;
}

interior vacuum
_percussam_notare (
    PugnaAthleta* a,
             i32  index)
{
    a->percussae[index / XXXII] |= (i32)I << (index % XXXII);
}

interior b32
_percussa_est (
    constans PugnaAthleta* a,
                      i32  index)
{
    redde (a->percussae[index / XXXII] >> (index % XXXII)) & I;
}

interior vacuum
_ictum_incipere (
                     Pugna* p,
       constans PugnaMores* m,
                       i32  index,
    constans PugnaVoluntas* v,
                       i32  ordo)
{
    PugnaAthleta* a = &p->athletae[index];
             f32  x = v->x;
             f32  z = v->z;
             f32  l;

    /* baculus primum dicit quo */
    si (_normare(&x, &z, &l) && l > VOLUNTAS_MINIMA)
    {
        a->ante_x = x;
        a->ante_z = z;
    }
    _actum_ponere(a, PUGNA_FERIT);
    a->ictus_ordo   = ordo;
    a->ictus        = _ictus_ordinis(a, ordo);
    a->iter         = 0.0f;
    a->petit_ictum  = 0.0f;
    a->meta         = _proxima(p, a, a->ante_x, a->ante_z,
        m->auxilium_distantia, m->auxilium_angulus);
    _athleta_nuntiat(p, PUGNA_EVENTUS_VIBRAT, index, (f32)a->ictus);
}

/* fuga solita aut, dum ea reficitur, una ex additis */
interior b32
_fugam_sumere (
    constans PugnaMores* m,
           PugnaAthleta* a)
{
    si (a->fugae_mora <= 0.0f)
    {
        redde VERUM;
    }
    si (a->fugae_paratae == ZEPHYRUM)
    {
        redde FALSUM;
    }
    a->fugae_paratae--;
    si (a->fugae_refectio <= 0.0f)
    {
        a->fugae_refectio = m->fugae_refectio;
    }
    redde VERUM;
}

/* additae singulae redeunt */
interior vacuum
_fugas_reficere (
    constans PugnaMores* m,
           PugnaAthleta* a,
                    f32  dt)
{
    si (a->fugae_paratae >= a->fugae_additae)
    {
        a->fugae_paratae   = a->fugae_additae;
        a->fugae_refectio  = 0.0f;
        redde;
    }
    a->fugae_refectio -= dt;
    si (a->fugae_refectio <= 0.0f)
    {
        a->fugae_paratae++;
        a->fugae_refectio = a->fugae_paratae < a->fugae_additae
            ? m->fugae_refectio : 0.0f;
    }
}

/* celeritas currentis: @gradus 1 celeritati, 2 accelerationi, ut iter
 * sistendi idem maneat */
interior f32
_cursus_auctus (
    constans PugnaAthleta* a,
                      i32  gradus)
{
    f32 k = 1.0f + a->cursus_auctus;

    si (a->cursus_auctus <= 0.0f)
    {
        redde 1.0f;
    }
    redde gradus > I ? k * k : k;
}

/* fuga currente semper celerior est */
interior f32
_fugae_celeritas (
      constans PugnaMores* m,
    constans PugnaAthleta* a)
{
    f32 cursus = m->celeritas * _cursus_auctus(a, I) * 1.25f;

    si (a->cursus_auctus <= 0.0f)
    {
        redde m->fuga_celeritas;
    }
    redde _maximum(m->fuga_celeritas, cursus);
}

b32
pugna_fugam_sumere (
    constans PugnaMores* mores,
           PugnaAthleta* athleta,
                    b32  additam)
{
    si (additam && athleta->fugae_mora < PUGNA_DT)
    {
        si (athleta->fugae_paratae == ZEPHYRUM)
        {
            redde FALSUM;
        }
        athleta->fugae_mora = PUGNA_DT;
    }
    redde _fugam_sumere(mores, athleta);
}

vacuum
pugna_fugas_reficere (
    constans PugnaMores* mores,
           PugnaAthleta* athleta,
                    f32  dt)
{
    athleta->fugae_mora = _maximum(athleta->fugae_mora - dt, 0.0f);
    _fugas_reficere(mores, athleta, dt);
}

f32
pugna_fugae_celeritas (
      constans PugnaMores* mores,
    constans PugnaAthleta* athleta)
{
    redde _fugae_celeritas(mores, athleta);
}

/* bullae memoratae quae in hoc actu licent. Redde: actus novus */
interior b32
_petita_facere (
                     Pugna* p,
       constans PugnaMores* m,
                       i32  index,
    constans PugnaVoluntas* v,
                       b32  fuga,
                       b32  saltus,
                       b32  ictus,
                       i32  ordo)
{
    PugnaAthleta* a = &p->athletae[index];
             f32  x = v->x;
             f32  z = v->z;
             f32  l;

    si (fuga && a->petit_fugam > 0.0f && _fugam_sumere(m, a))
    {
        si (_normare(&x, &z, &l) && l > VOLUNTAS_MINIMA)
        {
            a->ante_x = x;
            a->ante_z = z;
        }
        _actum_ponere(a, PUGNA_FUGIT);
        a->petit_fugam  = 0.0f;
        a->vy           = 0.0f;
        _athleta_nuntiat(p, PUGNA_EVENTUS_FUGIT, index, 0.0f);
        redde VERUM;
    }
    si (   saltus && a->petit_saltum > 0.0f
        && (a->in_solo
            || a->saltus_usi < (i32)m->saltus_aeris + a->saltus_additi))
    {
        _actum_ponere(a, PUGNA_LIBER);
        a->saltus_usi    = a->in_solo ? ZEPHYRUM : a->saltus_usi + I;
        a->petit_saltum  = 0.0f;
        a->vy            = m->saltus_vis;
        si (a->saltus_auctus > 0.0f)
        {
            /* altitudo quadratum celeritatis sequitur */
            a->vy *= (f32)sqrt((f64)(1.0f + a->saltus_auctus));
        }
        a->in_solo       = FALSUM;
        _athleta_nuntiat(p, PUGNA_EVENTUS_SALIT, index, 0.0f);
        redde VERUM;
    }
    si (ictus && a->petit_ictum > 0.0f)
    {
        si (a->in_solo)
        {
            _ictum_incipere(p, m, index, v, ordo);
            redde VERUM;
        }
        si (m->impressio && a->y - a->solum > m->impressio_altitudo)
        {
            _actum_ponere(a, PUGNA_PENDET);
            a->petit_ictum  = 0.0f;
            a->vx           = 0.0f;
            a->vy           = 0.0f;
            a->vz           = 0.0f;
            a->meta         = _proxima(p, a, a->ante_x, a->ante_z, 2.6f,
                180.0f);
            _athleta_nuntiat(p, PUGNA_EVENTUS_PENDET, index, 0.0f);
            redde VERUM;
        }
    }
    redde FALSUM;
}

interior vacuum
_seriem_augere (
    PugnaAthleta* a,
             i32  numerus)
{
    a->series         += numerus;
    a->seriei_tempus  = SERIEI_MORA;
}

interior vacuum
_ictum_ferre (
                  Pugna* p,
    constans PugnaMores* m,
                    i32  index)
{
              PugnaAthleta* a        = &p->athletae[index];
    constans PugnaMosIctus* i        = &m->ictus[a->ictus];
                       f32  longe    = pugna_ictus_distantia(m, a);
                       f32  angulus  = pugna_ictus_angulus(m, a);
                       f32  cosinus  = _cosinus_graduum(angulus);
                       b32  undique  = angulus >= ANGULUS_TOTUS;
                       f32  tollit   = !pugna_ictus_ultimus(a) ? 0.0f
                           : (a->finis_tollit > 0.0f ? a->finis_tollit
                           : TOLLIT);
                       i32 numerus  = ZEPHYRUM;
                       i32 k;

    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
        constans PugnaCreatura* c = &p->creaturae[k];
                           f32  x = c->x - a->x;
                           f32  z = c->z - a->z;
                           f32  l;

        si (   !_viva(c) || c->y - c->solum > 1.5f
            || _dirempti(p, a->y, c->y))
        {
            perge;
        }
        si (!_normare(&x, &z, &l))
        {
            x = a->ante_x;
            z = a->ante_z;
        }
        si (   l >= longe + 0.45f * c->scala
            || (!undique && l >= 0.6f
            && x * a->ante_x + z * a->ante_z < cosinus))
        {
            perge;
        }
        _creaturam_ferire(p, m, k, i->damnum, x, z, i->impulsus,
            tollit, i->gelu);
        _percussam_notare(a, k);
        numerus++;
    }
    si (numerus > ZEPHYRUM)
    {
        a->gelu = i->gelu;
        _seriem_augere(a, numerus);
    }
}

/* @levis: ictus ultimus solum quatit; quos ipse percussit praeterit */
interior vacuum
_imprimere_solum (
                  Pugna* p,
    constans PugnaMores* m,
                    i32  index,
                    b32  levis)
{
    PugnaAthleta* a        = &p->athletae[index];
             i32  numerus  = ZEPHYRUM;
             i32  k;

    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
        constans PugnaCreatura* c = &p->creaturae[k];
                           f32  x = c->x - a->x;
                           f32  z = c->z - a->z;
                           f32  l;
                           b32  prope;

        si (   !_viva(c) || c->y - c->solum > 1.5f
            || _dirempti(p, a->y, c->y))
        {
            perge;
        }
        si (!_normare(&x, &z, &l))
        {
            x = a->ante_x;
            z = a->ante_z;
        }
        si (   l >= pugna_impressionis_distantia(m, a) + 0.4f * c->scala
            || (levis && _percussa_est(a, k)))
        {
            perge;
        }
        prope = !levis && l - _eminentia(c) < m->impressio_prope;
        _creaturam_ferire(p, m, k, prope ? m->impressio_damnum
            : m->impressio_damnum_procul, x, z,
            prope ? 2.0f : m->impressio_impulsus, prope ? 0.0f : TOLLIT,
            m->impressio_gelu);
        _percussam_notare(a, k);
        numerus++;
    }
    si (numerus > ZEPHYRUM)
    {
        a->gelu = m->impressio_gelu;
        _seriem_augere(a, numerus);
    }
    _athleta_nuntiat(p, PUGNA_EVENTUS_IMPRIMIT, index, (f32)numerus);
}

/* bullae novae in memoriam; memoria senescit nisi gelu */
interior vacuum
_bullas_legere (
              PugnaAthleta* a,
       constans PugnaMores* m,
    constans PugnaVoluntas* v,
                       f32  dt)
{
    /* memoria 0: bulla hoc gradu solo valet */
    f32 memoria = _maximum(m->memoria, dt);

    si (a->gelu <= 0.0f)
    {
        a->petit_ictum   -= dt;
        a->petit_saltum  -= dt;
        a->petit_fugam   -= dt;
    }
    si (v->ictus && !a->prior_ictus)
    {
        a->petit_ictum = memoria;
    }
    si (v->saltus && !a->prior_saltus)
    {
        a->petit_saltum = memoria;
    }
    si (v->fuga && !a->prior_fuga)
    {
        a->petit_fugam = memoria;
    }
    a->prior_ictus   = v->ictus;
    a->prior_saltus  = v->saltus;
    a->prior_fuga    = v->fuga;
}

/* motus huius gradus dum ferit: ad metam si est, aliter prorsum */
interior f32
_ictus_iter (
       constans Pugna* p,
  constans PugnaMores* m,
         PugnaAthleta* a,
                  f32  dt)
{
    constans PugnaMosIctus* i      = &m->ictus[a->ictus];
                       f32  prius  = _lenis((a->tempus - dt)
                           / _maximum(i->tempus, dt));
                       f32 nunc   = _lenis(a->tempus
                           / _maximum(i->tempus, dt));
                       f32 iter;

    si (nunc <= prius)
    {
        redde 0.0f;
    }
    si (a->meta < PUGNA_CREATURAE && _viva(&p->creaturae[a->meta]))
    {
        constans PugnaCreatura* c = &p->creaturae[a->meta];
                           f32  x = c->x - a->x;
                           f32  z = c->z - a->z;
                           f32  l;

        si (_normare(&x, &z, &l))
        {
            _convertere(&a->ante_x, &a->ante_z, x, z, m->gyrus * 2.0f,
                dt);
        }
        l        -= _eminentia(c);
        iter     = (l - m->appulsus) * (nunc - prius) / (1.0f - prius);
        iter     = _minimum(iter, m->appulsus_maximus - a->iter);
        iter     = _maximum(iter, 0.0f);
        a->iter  += iter;
        redde iter;
    }
    redde i->gressus * (nunc - prius);
}

interior vacuum
_athletam_gradi (
                     Pugna* p,
       constans PugnaMores* m,
                       i32  index,
    constans PugnaVoluntas* v,
                       f32  dt)
{
    PugnaAthleta* a = &p->athletae[index];
             f32  x = v->x;
             f32  z = v->z;
             f32  l;
             f32  iter    = 0.0f;
             b32  gravis  = VERUM;
             b32  solum;

    memset(a->percussae, ZEPHYRUM, magnitudo(a->percussae));
    _bullas_legere(a, m, v, dt);
    si (a->gelu > 0.0f)
    {
        a->gelu -= dt;
        redde;
    }
    a->tutum       = _maximum(a->tutum - dt, 0.0f);
    a->fugae_mora  = _maximum(a->fugae_mora - dt, 0.0f);
    _fugas_reficere(m, a, dt);
    a->seriei_tempus  = _maximum(a->seriei_tempus - dt, 0.0f);
    si (a->seriei_tempus <= 0.0f)
    {
        a->series = ZEPHYRUM;
    }
    si (!_normare(&x, &z, &l))
    {
        x = 0.0f;
        z = 0.0f;
    }
    l          = _minimum(l, 1.0f);
    a->tempus  += dt;

    commutatio (a->actus)
    {
        casus PUGNA_LIBER:
            /* alienus sua vi salit */
            (vacuum)_petita_facere(p, m, index, v, VERUM, !a->alienus,
                VERUM, ZEPHYRUM);
            frange;
        casus PUGNA_FERIT:
        {
            constans PugnaMosIctus* i = &m->ictus[a->ictus];

            si (!a->percussit && a->tempus >= i->tempus)
            {
                a->percussit  = VERUM;
                iter          = _ictus_iter(p, m, a, dt);
                (vacuum)_movere(p, VERUM, &a->x, &a->y, &a->z,
                    ATHLETAE_RADIUS,
                    ATHLETAE_ALTITUDO, a->ante_x * iter, 0.0f,
                    a->ante_z * iter);
                _ictum_ferre(p, m, index);
                si (a->finis_quatit && pugna_ictus_ultimus(a))
                {
                    _imprimere_solum(p, m, index, VERUM);
                }
                si (a->gelu > 0.0f)
                {
                    redde;
                }
            }
            si (a->percussit)
            {
                b32 catena  = _catena_licet(m, a);
                i32 ordo    = pugna_ictus_ultimus(a) ? ZEPHYRUM
                    : a->ictus_ordo + I;

                si (_petita_facere(p, m, index, v, VERUM, VERUM, catena,
                    ordo))
                {
                    frange;
                }
                si (   a->tempus >= i->finis
                    || (a->tempus > i->finis * m->exitus
                        && l > VOLUNTAS_MINIMA
                        && a->petit_ictum <= 0.0f))
                {
                    _actum_ponere(a, PUGNA_LIBER);
                }
            }
            frange;
        }
        casus PUGNA_FUGIT:
            si (a->tempus >= m->fuga_tempus)
            {
                _actum_ponere(a, PUGNA_LIBER);
                a->fugae_mora  = m->fuga_mora;
                a->vx          = a->ante_x * m->celeritas
                    * _cursus_auctus(a, I) * l;
                a->vz          = a->ante_z * m->celeritas
                    * _cursus_auctus(a, I) * l;
                (vacuum)_petita_facere(p, m, index, v, FALSUM, VERUM,
                    VERUM, ZEPHYRUM);
            }
            frange;
        casus PUGNA_PENDET:
            si (a->tempus >= m->impressio_mora)
            {
                _actum_ponere(a, PUGNA_CADIT);
            }
            frange;
        casus PUGNA_IMPRESSIT:
            si (_petita_facere(p, m, index, v, a->tempus >= 0.16f,
                a->tempus >= 0.16f, a->tempus >= 0.24f, ZEPHYRUM))
            {
                frange;
            }
            si (   a->tempus >= m->impressio_quies
                || (a->tempus > 0.3f && l > VOLUNTAS_MINIMA))
            {
                _actum_ponere(a, PUGNA_LIBER);
            }
            frange;
        casus PUGNA_LAESUS:
            si (a->tempus >= m->laesus_tempus)
            {
                _actum_ponere(a, PUGNA_LIBER);
            }
            frange;
        casus PUGNA_CADIT:
        casus PUGNA_IACET:
        ordinarius:
            frange;
    }

    si (a->alienus && a->actus == PUGNA_LIBER)
    {
        /* hinc vocans eum movet; saltu ictum abrumpens vy iam habet */
        redde;
    }

    /* motus secundum actum (fortasse modo mutatum) */
    commutatio (a->actus)
    {
        casus PUGNA_LIBER:
        {
            f32 summa = (a->in_solo ? m->celeritas : m->aer_celeritas)
                * _cursus_auctus(a, I);
            f32 acer  = (a->in_solo ? m->acceleratio
                : m->aer_acceleratio) * _cursus_auctus(a, II) * dt;
            f32 mutat_x = x * l * summa - a->vx;
            f32 mutat_z = z * l * summa - a->vz;
            f32 mutatio;

            si (l > 0.05f)
            {
                _convertere(&a->ante_x, &a->ante_z, x, z, m->gyrus, dt);
            }
            si (_normare(&mutat_x, &mutat_z, &mutatio))
            {
                mutatio  = _minimum(mutatio, acer);
                a->vx    += mutat_x * mutatio;
                a->vz    += mutat_z * mutatio;
            }
            frange;
        }
        casus PUGNA_FERIT:
            /* gradus ictus ipsius iter iam fecit */
            si (!a->percussit)
            {
                iter = _ictus_iter(p, m, a, dt);
            }
            alioquin
            {
                iter = 0.0f;
            }
            a->vx  = 0.0f;
            a->vz  = 0.0f;
            frange;
        casus PUGNA_FUGIT:
            a->vx   = a->ante_x * _fugae_celeritas(m, a);
            a->vz   = a->ante_z * _fugae_celeritas(m, a);
            gravis  = FALSUM;
            frange;
        casus PUGNA_PENDET:
            gravis = FALSUM;
            si (   a->meta < PUGNA_CREATURAE && _viva(
                &p->creaturae[a->meta]))
            {
                constans PugnaCreatura* c = &p->creaturae[a->meta];
                                   f32  k = _minimum(9.0f * dt, 1.0f)
                                       / dt;

                si (c->aliena)
                {
                    /* ad latus ingentis, non in medium */
                    f32 l_x  = c->x - a->x;
                    f32 l_z  = c->z - a->z;
                    f32 d    = _radix(l_x * l_x + l_z * l_z);

                    k *= d > _creaturae_radius(c)
                        ? (d - _creaturae_radius(c)) / d : 0.0f;
                }
                a->vx = (c->x - a->x) * k;
                a->vz = (c->z - a->z) * k;
            }
            frange;
        casus PUGNA_CADIT:
            gravis  = FALSUM;
            a->vx   = 0.0f;
            a->vz   = 0.0f;
            a->vy   = -m->impressio_celeritas;
            frange;
        casus PUGNA_IMPRESSIT:
        casus PUGNA_LAESUS:
        casus PUGNA_IACET:
        ordinarius:
        {
            f32 k = 1.0f / (1.0f + 8.0f * dt);

            a->vx *= k;
            a->vz *= k;
            frange;
        }
    }
    si (gravis)
    {
        a->vy -= m->gravitas * dt;
    }
    solum = _movere(p, VERUM, &a->x, &a->y, &a->z, ATHLETAE_RADIUS,
        ATHLETAE_ALTITUDO, a->vx * dt + a->ante_x * iter, a->vy * dt,
        a->vz * dt + a->ante_z * iter);
    _solum_legere(p, a->x, a->z, &a->solum);
    si (solum)
    {
        a->vy = 0.0f;
        si (a->actus == PUGNA_CADIT)
        {
            _actum_ponere(a, PUGNA_IMPRESSIT);
            _imprimere_solum(p, m, index, FALSUM);
        }
        alioquin si (!a->in_solo)
        {
            _athleta_nuntiat(p, PUGNA_EVENTUS_DESCENDIT, index, 0.0f);
        }
    }
    si (a->actus != PUGNA_FUGIT)
    {
        a->in_solo = solum;
    }
    si (a->in_solo)
    {
        a->saltus_usi = ZEPHYRUM;
    }
}


/* ==================================================
 * Creaturae
 * ================================================== */

/* motus solitus inter impetus, mora nova */
interior vacuum
_quiescere (
                  Pugna* p,
    constans PugnaMores* m,
          PugnaCreatura* c)
{
    f32 sors = sors_f32(&p->sors);

    si (c->genus == PUGNA_SPORA)
    {
        _creaturae_motum_ponere(c, PUGNA_AMBULAT);
        c->mora = m->spora_mora + sors * m->spora_mora_varia;
        redde;
    }
    _creaturae_motum_ponere(c, PUGNA_QUIESCIT);
    c->mora = m->limax_mora + sors * m->limax_mora_varia;
}

i32
pugna_creaturam_addere (
                  Pugna* pugna,
    constans PugnaMores* mores,
             PugnaGenus  genus,
                    f32  scala,
                    f32  x,
                    f32  z)
{
    i32 k;

    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
        PugnaCreatura* c = &pugna->creaturae[k];

        si (c->adest)
        {
            perge;
        }
        memset(c, ZEPHYRUM, magnitudo(*c));
        c->adest   = VERUM;
        c->id      = ++pugna->id_proximum;
        c->genus   = genus;
        c->scala   = scala;
        c->x       = x;
        c->z       = z;
        c->ante_z  = 1.0f;
        _solum_legere(pugna, x, z, &c->solum);
        c->y = c->solum;
        c->vita   = genus == PUGNA_SPORA ? mores->spora_vita
            : (scala > 0.9f ? mores->limax_vita
                : mores->limax_vita_parva);
        _quiescere(pugna, mores, c);
        redde k;
    }
    redde PUGNA_NEMO;
}

/* athleta stans proximus, directio et distantia; FALSUM si nullus */
interior b32
_athleta_proximus (
            constans Pugna* p,
    constans PugnaCreatura* c,
                       f32* ad_x,
                       f32* ad_z,
                       f32* distantia)
{
    b32 adest = FALSUM;
    i32 k;

    per (k = ZEPHYRUM; k < p->athletarum; k++)
    {
        constans PugnaAthleta* a = &p->athletae[k];
                          f32  x = a->x - c->x;
                          f32  z = a->z - c->z;
                          f32  l;

        si (a->actus == PUGNA_IACET)
        {
            perge;
        }
        si (   c->visus > 0.0f
            && _dirempti(p, a->solum * 0.4f, c->solum * 0.4f))
        {
            /* in rupe aut sub ea: non videt */
            perge;
        }
        si (!_normare(&x, &z, &l))
        {
            x = c->ante_x;
            z = c->ante_z;
        }
        si (!adest || l < *distantia)
        {
            adest       = VERUM;
            *ad_x       = x;
            *ad_z       = z;
            *distantia  = l;
        }
    }
    redde adest;
}

/* quem creatura petat. FALSUM: neminem; directio aspectus sui */
interior b32
_hostis (
     constans Pugna* p,
      PugnaCreatura* c,
                f32* ad_x,
                f32* ad_z,
                f32* distantia)
{
    f32 x = c->ante_x;
    f32 z = c->ante_z;
    f32 l = 0.0f;

    si (c->dormit)
    {
        c->vidit = FALSUM;
        redde FALSUM;
    }
    si (c->ducitur)
    {
        x = c->dux_x - c->x;
        z = c->dux_z - c->z;
        si (!_normare(&x, &z, NIHIL))
        {
            redde FALSUM;
        }
        *ad_x       = x;
        *ad_z       = z;
        *distantia  = DISTANTIA_DUCIS;
        redde VERUM;
    }
    si (p->pax > 0.0f || !_athleta_proximus(p, c, &x, &z, &l))
    {
        c->vidit = FALSUM;
        redde FALSUM;
    }
    si (c->visus > 0.0f)
    {
        c->vidit = l < (c->vidit ? _maximum(c->visus, c->visus_finis)
            : c->visus);
        si (!c->vidit)
        {
            redde FALSUM;
        }
    }
    c->vidit    = VERUM;
    *ad_x       = x;
    *ad_z       = z;
    *distantia  = l;
    redde VERUM;
}

interior i32
_oppugnantes (
    constans Pugna* p)
{
    i32 numerus = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
        constans PugnaCreatura* c = &p->creaturae[k];

        si (   c->adest && (c->motus == PUGNA_ADMONET
            || c->motus == PUGNA_IRRUIT))
        {
            numerus++;
        }
    }
    redde numerus;
}

interior vacuum
_partiri (
                  Pugna* p,
    constans PugnaMores* m,
                    i32  index)
{
    PugnaCreatura mater  = p->creaturae[index];
              f32 lx     = 0.0f;
              f32 lz     = 1.0f;
              f32 l     = _radix(mater.vx * mater.vx
                  + mater.vz * mater.vz);
              i32 k;

    si (l > NIHIL_FERE)
    {
        lx = -mater.vz / l;
        lz = mater.vx / l;
    }
    _creatura_nuntiat(p, PUGNA_EVENTUS_PARTITUR, index, mater.scala);
    p->creaturae[index].adest = FALSUM;
    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 signum = k ? 1.0f : -1.0f;
        i32 filia  = pugna_creaturam_addere(p, m, mater.genus,
            m->limax_scala_parva, mater.x, mater.z);

        si (filia != PUGNA_NEMO)
        {
            PugnaCreatura* c = &p->creaturae[filia];

            c->y = mater.y;
            c->solum = mater.solum;
            c->visus = mater.visus;
            c->visus_finis = mater.visus_finis;
            c->vagatio = mater.vagatio;
            c->sedes_x = mater.sedes_x;
            c->sedes_z = mater.sedes_z;
            c->vidit = mater.vidit;
            c->ante_x = mater.ante_x;
            c->ante_z = mater.ante_z;
            c->vx = lx * 4.0f * signum + mater.vx * 0.35f;
            c->vz = lz * 4.0f * signum + mater.vz * 0.35f;
            c->vy = 4.0f;
            c->mora = 1.2f + sors_f32(&p->sors) * m->limax_mora_varia;
            /* gelu matris: ictus idem eas non tangit */
            _creaturae_motum_ponere(c, PUGNA_DOLET);
        }
    }
}

interior vacuum
_impetu_tangere (
                  Pugna* p,
    constans PugnaMores* m,
          PugnaCreatura* c)
{
    f32 tactus = _creaturae_radius(c) + ATHLETAE_RADIUS + 0.1f;
    i32 k;

    per (k = ZEPHYRUM; k < p->athletarum && !c->tetigit; k++)
    {
        constans PugnaAthleta* a = &p->athletae[k];
                          f32  x = a->x - c->x;
                          f32  z = a->z - c->z;
                          f32  l;

        si (   !_feriri_potest(a, m)
            || a->y - (p->terra ? c->y : 0.0f) > 0.75f * c->scala
            || _dirempti(p, a->y, c->y))
        {
            perge;
        }
        si (!_normare(&x, &z, &l))
        {
            x = c->ante_x;
            z = c->ante_z;
        }
        si (l < tactus)
        {
            c->tetigit = VERUM;
            _athletam_laedere(p, m, k, c->genus == PUGNA_SPORA
                ? m->spora_damnum : m->limax_damnum, x, z);
        }
    }
}

/* numeri impetus secundum genus */
nomen structura {
    f32 admonitio;
    f32 tempus;
    f32 iter;
    f32 quies;
    f32 laesa;
} Impetus;

interior Impetus
_impetus (
    constans PugnaMores* m,
             PugnaGenus  genus)
{
    Impetus i;
        b32 spora = genus == PUGNA_SPORA;

    i.admonitio  = spora ? m->spora_admonitio : m->limax_admonitio;
    i.tempus     = spora ? m->spora_impetus : m->limax_impetus;
    i.iter =
        spora ? m->spora_impetus_iter : m->limax_impetus_iter;
    i.quies = spora ? m->spora_quies : m->limax_quies;
    i.laesa = spora ? m->spora_laesa : m->limax_laesa;
    redde i;
}

interior b32
_oppugnare_licet (
         constans Pugna* p,
    constans PugnaMores* m)
{
    redde m->oppugnantes > ZEPHYRUM
        && _oppugnantes(p) < (i32)m->oppugnantes;
}

/* vivae quae non dormiunt */
interior i32
_vigilantes (
    constans Pugna* p)
{
    i32 numerus = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
        si (   p->creaturae[k].adest && !p->creaturae[k].dormit
            && p->creaturae[k].motus != PUGNA_MORITUR)
        {
            numerus++;
        }
    }
    redde numerus;
}

/* sine hoste: locus proximus quo salit, in disco circa sedem */
interior vacuum
_vagari (
            Pugna* p,
    PugnaCreatura* c)
{
    f32 x;
    f32 z;

    /* punctum quadrati; angulos circulus non poscit */
    x = c->sedes_x + (sors_f32(&p->sors) * 2.0f - 1.0f) * c->vagatio
        - c->x;
    z = c->sedes_z + (sors_f32(&p->sors) * 2.0f - 1.0f) * c->vagatio
        - c->z;
    si (_normare(&x, &z, NIHIL))
    {
        c->via_x = x;
        c->via_z = z;
        _creaturae_motum_ponere(c, PUGNA_COMPRIMITUR);
        redde;
    }
    c->mora = 1.0f;
}

/* mites omnes simul vertuntur */
interior vacuum
_sporas_mutare (
    Pugna* p,
      i32  index)
{
    i32 k;

    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
        PugnaCreatura* c = &p->creaturae[k];

        si (   c->adest && !c->irata && c->genus == PUGNA_SPORA
            && c->motus == PUGNA_AMBULAT)
        {
            c->vx = 0.0f;
            c->vz = 0.0f;
            _creaturae_motum_ponere(c, PUGNA_MUTATUR);
        }
    }
    _creatura_nuntiat(p, PUGNA_EVENTUS_MUTATUR, index, 0.0f);
}

/* spora in anulo circumit donec oppugnare liceat; sola fugit. (ad_x,
 * ad_z) ad hostem,  distantia */
interior vacuum
_sporam_ambulare (
                  Pugna* p,
    constans PugnaMores* m,
                    i32  index,
                    f32  ad_x,
                    f32  ad_z,
                    f32  l,
                    f32  dt)
{
    PugnaCreatura* c      = &p->creaturae[index];
              f32  gyrus  = c->id % II ? 1.0f : -1.0f;
              f32  ante   = 0.0f;
              f32  latus  = 0.45f;
              f32  x;
              f32  z;

    si (   m->spora_timida && _vigilantes(p) == I
        && p->id_proximum > I)
    {
        /* a muro ad medium flectit, ne in angulo haereat */
        x = -ad_x - (p->latitudo > 0.0f
                ? 0.9f * c->x / (p->latitudo * 0.5f) : 0.0f)
            - ad_z * gyrus * 0.4f;
        z = -ad_z - (p->profunditas > 0.0f
                ? 0.9f * c->z / (p->profunditas * 0.5f) : 0.0f)
            + ad_x * gyrus * 0.4f;
        si (c->irata)
        {
            c->irata  = FALSUM;
            c->vx     = 0.0f;
            c->vz     = 0.0f;
            _creaturae_motum_ponere(c, PUGNA_REVERTITUR);
            _creatura_nuntiat(p, PUGNA_EVENTUS_REVERTITUR, index,
                0.0f);
            redde;
        }
        si (c->motus != PUGNA_TIMET)
        {
            _creaturae_motum_ponere(c, PUGNA_TIMET);
        }
        si (_normare(&x, &z, NIHIL))
        {
            _convertere(&c->ante_x, &c->ante_z, x, z, 9.0f, dt);
        }
        c->vx = c->ante_x * m->spora_timoris_celeritas;
        c->vz = c->ante_z * m->spora_timoris_celeritas;
        redde;
    }
    _convertere(&c->ante_x, &c->ante_z, ad_x, ad_z, 7.0f, dt);
    si (!c->irata)
    {
        si (l < m->spora_conspectus)
        {
            _sporas_mutare(p, index);
            redde;
        }
        c->vx = ad_x * m->spora_celeritas * MITIS_CELERITAS;
        c->vz = ad_z * m->spora_celeritas * MITIS_CELERITAS;
        redde;
    }
    c->mora -= dt;
    si (   l < m->spora_ulterior + 0.2f && c->mora <= 0.0f
        && _oppugnare_licet(p, m))
    {
        c->vx = 0.0f;
        c->vz = 0.0f;
        _creaturae_motum_ponere(c, PUGNA_ADMONET);
        _creatura_nuntiat(p, PUGNA_EVENTUS_ADMONET, index, 0.0f);
        redde;
    }
    si (l > m->spora_ulterior)
    {
        ante   = 1.0f;
        latus  = 0.35f;
    }
    alioquin si (l < m->spora_propior)
    {
        ante = -0.7f;
    }
    x      = ad_x * ante - ad_z * gyrus * latus;
    z      = ad_z * ante + ad_x * gyrus * latus;
    c->vx  = x * m->spora_celeritas;
    c->vz  = z * m->spora_celeritas;
}

interior vacuum
_creaturam_gradi (
                  Pugna* p,
    constans PugnaMores* m,
                    i32  index,
                    f32  dt)
{
    PugnaCreatura* c        = &p->creaturae[index];
              f32  ad_x     = c->ante_x;
              f32  ad_z     = c->ante_z;
              f32  l        = 0.0f;
              b32  hostis   = _hostis(p, c, &ad_x, &ad_z, &l);
              b32  agit     = FALSUM;     /* motum ipsa regit */
          Impetus  impetus  = _impetus(m, c->genus);
              b32  solum;

    c->candor = _maximum(c->candor - dt, 0.0f);
    si (c->aliena)
    {
        c->gelu = 0.0f;
        redde;
    }
    si (c->gelu > 0.0f)
    {
        c->gelu -= dt;
        redde;
    }
    si (c->tarditas > 0.0f)
    {
        si (c->tarditas >= 1.0f)
        {
            redde;
        }
        dt *= 1.0f - c->tarditas;
    }
    c->tempus += dt;
    commutatio (c->motus)
    {
        casus PUGNA_NASCITUR:
            frange;
        casus PUGNA_QUIESCIT:
            c->mora -= dt;
            si (!hostis)
            {
                si (   c->vagatio > 0.0f && !c->dormit
                    && c->mora <= 0.0f)
                {
                    _vagari(p, c);
                }
                frange;
            }
            _convertere(&c->ante_x, &c->ante_z, ad_x, ad_z, 5.0f, dt);
            si (   l < m->limax_conspectus
                && c->mora < m->limax_mora * 0.6f
                && _oppugnare_licet(p, m))
            {
                _creaturae_motum_ponere(c, PUGNA_ADMONET);
                _creatura_nuntiat(p, PUGNA_EVENTUS_ADMONET, index,
                    0.0f);
            }
            alioquin si (c->mora <= 0.0f)
            {
                _creaturae_motum_ponere(c, PUGNA_COMPRIMITUR);
            }
            frange;
        casus PUGNA_AMBULAT:
        casus PUGNA_TIMET:
            si (hostis)
            {
                _sporam_ambulare(p, m, index, ad_x, ad_z, l, dt);
                agit = c->motus == PUGNA_AMBULAT
                    || c->motus == PUGNA_TIMET;
            }
            frange;
        casus PUGNA_MUTATUR:
            si (c->tempus >= m->spora_mutatio)
            {
                c->irata = VERUM;
                _quiescere(p, m, c);
            }
            frange;
        casus PUGNA_REVERTITUR:
            si (c->tempus >= m->spora_reversio)
            {
                _quiescere(p, m, c);
            }
            frange;
        casus PUGNA_COMPRIMITUR:
            si (!hostis && c->vagatio > 0.0f)
            {
                ad_x = c->via_x;
                ad_z = c->via_z;
            }
            _convertere(&c->ante_x, &c->ante_z, ad_x, ad_z, 8.0f, dt);
            si (c->tempus >= m->limax_compressio)
            {
                _creaturae_motum_ponere(c, PUGNA_SALIT);
                _creatura_nuntiat(p, PUGNA_EVENTUS_LIMAX_SALIT, index,
                    c->scala);
            }
            frange;
        casus PUGNA_SALIT:
            agit   = VERUM;
            c->vx  = c->ante_x * m->limax_celeritas;
            c->vz  = c->ante_z * m->limax_celeritas;
            /* in ipsum hostem non salit */
            si (hostis && l < 1.2f)
            {
                c->vx = 0.0f;
                c->vz = 0.0f;
            }
            si (c->tempus >= m->limax_saltus)
            {
                _quiescere(p, m, c);
                si (!hostis && c->vagatio > 0.0f)
                {
                    c->mora *= VAGATIONIS_MORA;
                }
            }
            frange;
        casus PUGNA_ADMONET:
            si (hostis && c->tempus < impetus.admonitio * PARS_SEQUENS)
            {
                _convertere(&c->ante_x, &c->ante_z, ad_x, ad_z, 10.0f,
                    dt);
            }
            si (c->tempus >= impetus.admonitio)
            {
                _creaturae_motum_ponere(c, PUGNA_IRRUIT);
                c->tetigit = FALSUM;
                _creatura_nuntiat(p, PUGNA_EVENTUS_IRRUIT, index,
                    c->scala);
            }
            frange;
        casus PUGNA_IRRUIT:
        {
            f32 celeritas = impetus.iter / _maximum(impetus.tempus, dt);

            agit   = VERUM;
            c->vx  = c->ante_x * celeritas;
            c->vz  = c->ante_z * celeritas;
            si (c->tempus >= impetus.tempus)
            {
                c->vx = 0.0f;
                c->vz = 0.0f;
                _creaturae_motum_ponere(c, PUGNA_RESPIRAT);
            }
            frange;
        }
        casus PUGNA_RESPIRAT:
            si (c->tempus >= impetus.quies)
            {
                _quiescere(p, m, c);
            }
            frange;
        casus PUGNA_DOLET:
            si (   c->tempus       >= impetus.laesa
                && c->y - c->solum <= 0.001f)
            {
                _creaturae_motum_ponere(c, c->genus == PUGNA_SPORA
                    ? PUGNA_AMBULAT : PUGNA_QUIESCIT);
                c->mora = _maximum(c->mora, 0.3f);
            }
            frange;
        casus PUGNA_PARTITUR:
            _partiri(p, m, index);
            redde;
        casus PUGNA_MORITUR:
            si (c->tempus >= MORS)
            {
                c->adest = FALSUM;
                redde;
            }
            frange;
        ordinarius:
            frange;
    }
    si (!agit)
    {
        f32 k = c->y - c->solum > 0.001f ? 1.0f
            : 1.0f / (1.0f + m->limax_frictio * dt);

        c->vx *= k;
        c->vz *= k;
    }
    c->vy -= 20.0f * dt;
    solum  = _movere(p, FALSUM, &c->x, &c->y, &c->z,
        _creaturae_radius(c) * 0.9f,
        0.8f * c->scala, c->vx * dt, c->vy * dt, c->vz * dt);
    _solum_legere(p, c->x, c->z, &c->solum);
    si (solum)
    {
        c->vy = 0.0f;
        si (c->motus == PUGNA_NASCITUR)
        {
            _creatura_nuntiat(p, PUGNA_EVENTUS_NASCITUR, index,
                c->scala);
            _quiescere(p, m, c);
            c->mora *= 0.5f;
        }
    }
    si (c->motus == PUGNA_IRRUIT)
    {
        _impetu_tangere(p, m, c);
    }
}

/* corpora se cedunt: creaturae inter se, athleta creaturis */
interior vacuum
_corpora_separare (
                  Pugna* p,
    constans PugnaMores* m)
{
    i32 mobiles[PUGNA_CREATURAE];    /* quae cedere possunt, ordine */
    i32 mobilium = ZEPHYRUM;
    i32 j;
    i32 k;

    per (j = ZEPHYRUM; j < PUGNA_CREATURAE; j++)
    {
        si (_viva(&p->creaturae[j]) && !(p->creaturae[j].gelu > 0.0f))
        {
            mobiles[mobilium++] = j;
        }
    }
    per (j = ZEPHYRUM; j < mobilium; j++)
    {
        PugnaCreatura* a = &p->creaturae[mobiles[j]];

        per (k = j + I; k < mobilium; k++)
        {
            PugnaCreatura* b = &p->creaturae[mobiles[k]];
                      f32  x = b->x - a->x;
                      f32  z = b->z - a->z;
                      f32  l;
                      f32  spatium;

            spatium = 0.55f * (a->scala + b->scala);
            /* longe distantes ante radicem omittuntur; margo rotundationi
             * cedit, ergo idem exit */
            si (   x > spatium * PROCUL || x < -spatium * PROCUL
                || z > spatium * PROCUL || z < -spatium * PROCUL
                || _dirempti(p, a->y, b->y))
            {
                perge;
            }
            si (!_normare(&x, &z, &l))
            {
                x = 1.0f;
                z = 0.0f;
            }
            si (l < spatium)
            {
                f32 d = (spatium - l) * 0.25f;

                si (!a->aliena)
                {
                    (vacuum)_movere(p, FALSUM, &a->x, &a->y, &a->z,
                        _creaturae_radius(a) * 0.9f, 0.8f * a->scala,
                        -x * d, 0.0f, -z * d);
                }
                si (!b->aliena)
                {
                    (vacuum)_movere(p, FALSUM, &b->x, &b->y, &b->z,
                        _creaturae_radius(b) * 0.9f, 0.8f * b->scala,
                        x * d, 0.0f, z * d);
                }
            }
        }
    }
    per (j = ZEPHYRUM; j < p->athletarum; j++)
    {
        PugnaAthleta* a = &p->athletae[j];

        si (   a->actus == PUGNA_IACET || a->gelu > 0.0f
            || (a->actus == PUGNA_FUGIT && m->fuga_transit))
        {
            perge;
        }
        per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
        {
            constans PugnaCreatura* c = &p->creaturae[k];
                               f32  x = a->x - c->x;
                               f32  z = a->z - c->z;
                               f32  l;
                               f32  spatium;

            si (   !_viva(c) || c->motus == PUGNA_NASCITUR
                || a->y - (p->terra ? c->y : 0.0f)
                    > (c->aliena ? 2.0f : 0.8f) * c->scala
                || c->y - c->solum > ATHLETAE_ALTITUDO
                || _dirempti(p, a->y, c->y))
            {
                perge;
            }
            spatium = _creaturae_radius(c) + ATHLETAE_RADIUS;
            si (!_normare(&x, &z, &l))
            {
                x = -a->ante_x;
                z = -a->ante_z;
            }
            si (l < spatium)
            {
                f32 d = (spatium - l) * 0.5f;

                (vacuum)_movere(p, VERUM, &a->x, &a->y, &a->z,
                    ATHLETAE_RADIUS,
                    ATHLETAE_ALTITUDO, x * d, 0.0f, z * d);
            }
        }
    }
}


/* ==================================================
 * Undae
 * ================================================== */

i32
pugna_vivae (
    constans Pugna* pugna)
{
    i32 numerus = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
        si (   pugna->creaturae[k].adest
            && pugna->creaturae[k].motus != PUGNA_MORITUR)
        {
            numerus++;
        }
    }
    redde numerus;
}

interior b32
_locus_liber (
    constans Pugna* p,
               f32  x,
               f32  z)
{
    CollisioCorpus corpus;
               i32 k;

    corpus.minimum[COLLISIO_X]  = x - 0.7f;
    corpus.minimum[COLLISIO_Y]  = 0.1f;
    corpus.minimum[COLLISIO_Z]  = z - 0.7f;
    corpus.mensura[COLLISIO_X]  = 1.4f;
    corpus.mensura[COLLISIO_Y]  = 1.0f;
    corpus.mensura[COLLISIO_Z]  = 1.4f;
    corpus.compressum           = FALSUM;
    si (collisio_tactum_quaerere(&corpus, p->capsae, p->capsarum,
        COLLISIO_SOLIDA, ZEPHYRUM) != COLLISIO_NULLA)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < p->athletarum; k++)
    {
        f32 ad_x = p->athletae[k].x - x;
        f32 ad_z = p->athletae[k].z - z;

        si (ad_x * ad_x + ad_z * ad_z < 9.0f)
        {
            redde FALSUM;
        }
    }
    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
        f32 ad_x = p->creaturae[k].x - x;
        f32 ad_z = p->creaturae[k].z - z;

        si (p->creaturae[k].adest && ad_x * ad_x + ad_z * ad_z < 2.5f)
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

/* unda impar limaces, par sporas (et inde a quarta limaces quoque)
 * fert; sine sporis unda n habet n limaces */
interior vacuum
_undam_mittere (
                  Pugna* p,
    constans PugnaMores* m)
{
    i32 limaces;
    i32 sporae = ZEPHYRUM;
    i32 k;

    p->unda++;
    limaces = p->unda;
    si (m->sporarum > ZEPHYRUM)
    {
        sporae   = p->unda % II ? ZEPHYRUM : (i32)m->sporarum;
        limaces  = p->unda % II ? (p->unda + I) / II : p->unda / II - I;
    }
    _nuntiare(p, PUGNA_EVENTUS_UNDA, ZEPHYRUM, 0.0f, 0.0f, 0.0f, 0.0f,
        1.0f, (f32)p->unda);
    per (k = ZEPHYRUM; k < limaces + sporae
        && k < UNDAE_MAXIMA; k++)
    {
        i32 conatus;
        i32 nova;
        f32 x = 0.0f;
        f32 z = 0.0f;

        per (conatus = ZEPHYRUM; conatus < XL; conatus++)
        {
            x = (sors_f32(&p->sors) - 0.5f) * (p->latitudo - 3.0f);
            z = (sors_f32(&p->sors) - 0.5f) * (p->profunditas - 3.0f);
            si (_locus_liber(p, x, z))
            {
                frange;
            }
        }
        nova = pugna_creaturam_addere(p, m, k < limaces ? PUGNA_LIMAX
            : PUGNA_SPORA, k < limaces ? 1.0f
            : PUGNA_SPORAE_SCALA, x, z);
        si (nova != PUGNA_NEMO)
        {
            p->creaturae[nova].y = NATALIS_ALTITUDO + (f32)k;
            _creaturae_motum_ponere(&p->creaturae[nova],
                PUGNA_NASCITUR);
        }
    }
}

interior vacuum
_undas_curare (
                  Pugna* p,
    constans PugnaMores* m,
                    f32  dt)
{
    i32 stantes = ZEPHYRUM;
    i32 k;

    si (p->sine_undis || p->exitus != PUGNA_PUGNATUR)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < p->athletarum; k++)
    {
        si (p->athletae[k].actus != PUGNA_IACET)
        {
            stantes++;
        }
    }
    si (!stantes)
    {
        p->exitus = PUGNA_PERDITA;
        redde;
    }
    si (pugna_vivae(p))
    {
        p->undae_mora = m->undarum_mora;
        redde;
    }
    p->undae_mora -= dt;
    si (p->undae_mora > 0.0f)
    {
        redde;
    }
    si ((s32)p->unda >= m->undae)
    {
        p->exitus = PUGNA_VICTA;
        _nuntiare(p, PUGNA_EVENTUS_VICTORIA, ZEPHYRUM, 0.0f, 0.0f, 0.0f,
            0.0f, 1.0f, 0.0f);
        redde;
    }
    _undam_mittere(p, m);
}


/* ==================================================
 * Totum
 * ================================================== */

vacuum
pugna_incipere (
                  Pugna* pugna,
    constans PugnaMores* mores,
                    f32  latitudo,
                    f32  profunditas,
                    i32  athletarum,
                    i64  semen)
{
    f32 lx  = latitudo * 0.5f;
    f32 lz  = profunditas * 0.5f;
    f32 t   = CRASSITUDO;
    i32 k;

    memset(pugna, ZEPHYRUM, magnitudo(*pugna));
    pugna->latitudo     = latitudo;
    pugna->profunditas  = profunditas;
    pugna->athletarum   = athletarum > PUGNA_ATHLETAE ? PUGNA_ATHLETAE
        : (athletarum ? athletarum : I);
    pugna->undae_mora   = mores->undarum_mora;
    sors_seminare(&pugna->sors, semen, ZEPHYRUM);
    pugna->capsae[pugna->capsarum++] = collisio_capsa(ZEPHYRUM,
        COLLISIO_SOLIDA, 0.0f, -1.0f, 0.0f, latitudo + 4.0f, 2.0f,
        profunditas + 4.0f);
    pugna->capsae[pugna->capsarum++] = collisio_capsa(I,
        COLLISIO_SOLIDA, -lx - t * 0.5f, MURI_ALTITUDO, 0.0f, t,
        MURI_ALTITUDO * 2.0f, profunditas + t * 2.0f);
    pugna->capsae[pugna->capsarum++] = collisio_capsa(II,
        COLLISIO_SOLIDA, lx + t * 0.5f, MURI_ALTITUDO, 0.0f, t,
        MURI_ALTITUDO * 2.0f, profunditas + t * 2.0f);
    pugna->capsae[pugna->capsarum++] = collisio_capsa(III,
        COLLISIO_SOLIDA, 0.0f, MURI_ALTITUDO, -lz - t * 0.5f,
        latitudo + t * 2.0f, MURI_ALTITUDO * 2.0f, t);
    pugna->capsae[pugna->capsarum++] = collisio_capsa(IV,
        COLLISIO_SOLIDA, 0.0f, MURI_ALTITUDO, lz + t * 0.5f,
        latitudo + t * 2.0f, MURI_ALTITUDO * 2.0f, t);
    per (k = ZEPHYRUM; k < pugna->athletarum; k++)
    {
        PugnaAthleta* a = &pugna->athletae[k];

        a->x        = pugna->athletarum > I ? (k ? 1.0f : -1.0f) : 0.0f;
        a->ante_z   = 1.0f;
        a->in_solo  = VERUM;
        a->meta     = PUGNA_NEMO;
        a->vita     = mores->vita;
    }
}

vacuum
pugna_in_terra_incipere (
                  Pugna* pugna,
    constans PugnaMores* mores,
    constans PugnaTerra* terra,
                    i32  athletarum,
                    i64  semen)
{
    pugna_incipere(pugna, mores, 0.0f, 0.0f, athletarum, semen);
    pugna->capsarum    = ZEPHYRUM;
    pugna->sine_undis  = VERUM;
    pugna->terra       = terra;
}

vacuum
pugna_athletam_erigere (
                  Pugna* pugna,
    constans PugnaMores* mores,
                    i32  index,
                    f32  tutum)
{
    PugnaAthleta* a = &pugna->athletae[index];

    _actum_ponere(a, PUGNA_LIBER);
    a->vita   = mores->vita;
    a->tutum  = tutum;
    a->gelu   = 0.0f;
    a->vx     = 0.0f;
    a->vy     = 0.0f;
    a->vz     = 0.0f;
}

b32
pugna_capsam_addere (
    Pugna* pugna,
      f32  x,
      f32  z,
      f32  latitudo,
      f32  profunditas)
{
    si (pugna->capsarum >= PUGNA_CAPSAE)
    {
        redde FALSUM;
    }
    pugna->capsae[pugna->capsarum] = collisio_capsa(pugna->capsarum,
        COLLISIO_SOLIDA, x, MURI_ALTITUDO, z, latitudo,
        MURI_ALTITUDO * 2.0f, profunditas);
    pugna->capsarum++;
    redde VERUM;
}

vacuum
pugna_gradi (
                     Pugna* pugna,
       constans PugnaMores* mores,
    constans PugnaVoluntas* voluntates,
                       f32  dt)
{
    i32 k;

    pugna->eventuum  = ZEPHYRUM;
    pugna->pax       = _maximum(pugna->pax - dt, 0.0f);
    pugna->passus++;
    per (k = ZEPHYRUM; k < pugna->athletarum; k++)
    {
        si (pugna->athletae[k].alienus)
        {
            _solum_legere(pugna, pugna->athletae[k].x,
                pugna->athletae[k].z, &pugna->athletae[k].solum);
        }
        _athletam_gradi(pugna, mores, k, &voluntates[k], dt);
    }
    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
        si (pugna->creaturae[k].adest)
        {
            _creaturam_gradi(pugna, mores, k, dt);
        }
    }
    _corpora_separare(pugna, mores);
    _dona_curare(pugna, mores, dt);
    _undas_curare(pugna, mores, dt);
}

interior vacuum
_miscere_numerum (
    i32* summa,
    i32  numerus)
{
    i32 k;

    per (k = ZEPHYRUM; k < IV; k++)
    {
        *summa = (*summa ^ ((numerus >> (k * VIII)) & 0xFFu))
            * 16777619u;
    }
}

interior vacuum
_miscere_fractum (
    i32* summa,
    f32  numerus)
{
    i32 bita;
    f32 purus = numerus + 0.0f;      /* -0 fit +0 */

    memcpy(&bita, &purus, magnitudo(bita));
    _miscere_numerum(summa, bita);
}

i32
pugna_signatura (
    constans Pugna* pugna)
{
    i32 summa = 2166136261u;
    i32 k;

    _miscere_numerum(&summa, pugna->passus);
    _miscere_numerum(&summa, pugna->unda);
    _miscere_numerum(&summa, (i32)pugna->exitus);
    per (k = ZEPHYRUM; k < pugna->athletarum; k++)
    {
        constans PugnaAthleta* a = &pugna->athletae[k];

        _miscere_fractum(&summa, a->x);
        _miscere_fractum(&summa, a->y);
        _miscere_fractum(&summa, a->z);
        _miscere_fractum(&summa, a->ante_x);
        _miscere_fractum(&summa, a->ante_z);
        _miscere_fractum(&summa, a->tempus);
        _miscere_numerum(&summa, (i32)a->actus);
        _miscere_numerum(&summa, (i32)a->vita);
    }
    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
        constans PugnaCreatura* c = &pugna->creaturae[k];

        si (!c->adest)
        {
            perge;
        }
        _miscere_numerum(&summa, c->id);
        _miscere_fractum(&summa, c->x);
        _miscere_fractum(&summa, c->y);
        _miscere_fractum(&summa, c->z);
        _miscere_fractum(&summa, c->tempus);
        _miscere_numerum(&summa, (i32)c->motus);
        _miscere_numerum(&summa, (i32)c->irata);
        _miscere_numerum(&summa, (i32)c->vita);
    }
    per (k = ZEPHYRUM; k < PUGNA_DONA; k++)
    {
        si (pugna->dona[k].adest)
        {
            _miscere_numerum(&summa, k);
            _miscere_fractum(&summa, pugna->dona[k].x);
            _miscere_fractum(&summa, pugna->dona[k].z);
            _miscere_fractum(&summa, pugna->dona[k].tempus);
        }
    }
    redde summa;
}
