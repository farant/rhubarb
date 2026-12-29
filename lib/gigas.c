/* gigas.c - vide gigas.h
 *
 * Arithmetica: sola + - * / et radix quadrata, ut cursus idem ubique
 * eundem finem habeat (sicut pugna.c).
 */

#include "gigas.h"
#include <math.h>
#include <string.h>

/* scala creaturae per altitudinem: corporis latitudo, sine bracchiis */
#define SCALA            0.58f
/* saxum e manibus: ante et supra, per altitudinem */
#define MANUS_ANTE       0.35f
#define MANUS_SUPRA      0.95f
#define SEDES            5.0f         /* ab origine secundum x et z */
#define MARGO            0.6f         /* inter corpus et murum */
#define PROPE            2.6f         /* a latere: verrit aut quassat */
#define LONGE            6.5f
#define ACCESSUS         1.0f         /* hinc non propius ambulat */
#define SAXI_SAGITTA     2.2f         /* quantum iter supra rectam */
#define SAXI_SUPRA       1.6f         /* saxum hanc altitudinem tenet */
#define CADENTIS_SUPRA   14.0f
#define CADENTIS_TEMPUS  1.2f
#define CADENTIS_RADIUS  1.1f
#define UNDAE_LATITUDO   0.35f
#define VERRENDI_SUPRA   1.7f         /* pedes supra hanc tuti */
#define VERRENDI_COSINUS (-0.15f)
#define SPATIUM_PASSUS   0.42f        /* per altitudinem */
#define TACTUS_IACENTIS  1.8f
#define TUTUM_SURGENTIS  1.0f
#define VITA_LEVATI      II
#define TITUBATIO_MINIMA 0.3f
#define CORPUS_AMBULANTIS 1.0f        /* radius: clivos non timet */
#define SCANSIO          2.0f         /* undae ultra gradum non currunt */


/* ==================================================
 * Adiutoria
 * ================================================== */

interior f32
_radix (
    f32 x)
{
    redde x > 0.0f ? (f32)sqrt((duplex)x) : 0.0f;
}

/* directio et longitudo; FALSUM si nulla */
interior b32
_normare (
    f32* x,
    f32* z,
    f32* l)
{
    *l = _radix(*x * *x + *z * *z);
    si (*l < 0.0001f)
    {
        redde FALSUM;
    }
    *x /= *l;
    *z /= *l;
    redde VERUM;
}

interior f32
_cogere (
    f32 x,
    f32 minimum,
    f32 maximum)
{
    redde x < minimum ? minimum : (x > maximum ? maximum : x);
}

interior vacuum
_nuntiare (
                Gigas* g,
    GigasEventusGenus  genus,
                  f32  x,
                  f32  y,
                  f32  z,
                  f32  vis)
{
    GigasEventus* e;

    si (g->eventuum >= GIGAS_EVENTUS)
    {
        redde;
    }
    e         = &g->eventus[g->eventuum++];
    e->genus  = genus;
    e->x      = x;
    e->y      = y;
    e->z      = z;
    e->vis    = vis;
}

interior vacuum
_de_corpore_nuntiare (
                     Gigas* g,
    constans PugnaCreatura* c,
         GigasEventusGenus  genus,
                       f32  vis)
{
    _nuntiare(g, genus, c->x, c->y, c->z, vis);
}

interior vacuum
_actum_ponere (
         Gigas* g,
    GigasActus  actus)
{
    g->actus   = actus;
    g->tempus  = 0.0f;
    g->ictum   = FALSUM;
    memset(g->laesit, ZEPHYRUM, magnitudo(g->laesit));
}

/* mora per gradum brevior */
interior f32
_festinata (
         constans Gigas* g,
    constans GigasMores* m,
                    f32  mora)
{
    i32 k;

    per (k = I; k < g->gradus; k++)
    {
        mora *= m->festinatio;
    }
    redde mora;
}

interior b32
_stat (
    constans Pugna* p,
               i32  athleta)
{
    redde athleta < p->athletarum
        && p->athletae[athleta].actus != PUGNA_IACET;
}

/* altitudo soli; in conclavi 0 */
interior f32
_solum (
    constans Pugna* p,
               f32  x,
               f32  z,
               f32  alioqui)
{
    f32 y = 0.0f;

    si (p->terra && !p->terra->solum(p->terra->contextus, x, z, &y))
    {
        redde alioqui;
    }
    redde y;
}

/* athleta in eodem fere plano est, non in rupe supra infrave */
interior b32
_eodem_plano (
    constans PugnaAthleta* a,
                      f32  y)
{
    redde a->solum - y < SCANSIO && y - a->solum < SCANSIO;
}

/* intra conclave, @margo a muris; in terra aperta nihil */
interior vacuum
_intra (
    constans Pugna* p,
               f32  margo,
               f32* x,
               f32* z)
{
    f32 lx = p->latitudo * 0.5f - margo;
    f32 lz = p->profunditas * 0.5f - margo;

    si (p->terra)
    {
        redde;
    }
    *x = _cogere(*x, -lx, lx);
    *z = _cogere(*z, -lz, lz);
}

/* aspectus ad (x, z) vertitur, @angulus summum hoc gradu */
interior vacuum
_convertere (
    PugnaCreatura* c,
              f32  x,
              f32  z,
              f32  angulus)
{
    f32 l;
    f32 cosinus;
    f32 sinus;

    si (!_normare(&x, &z, &l))
    {
        redde;
    }
    cosinus  = c->ante_x * x + c->ante_z * z;
    sinus    = c->ante_x * z - c->ante_z * x;
    si (cosinus > 0.0f && (sinus < 0.0f ? -sinus : sinus) <= angulus)
    {
        c->ante_x = x;
        c->ante_z = z;
        redde;
    }
    si (sinus < 0.0f)
    {
        angulus = -angulus;
    }
    x = c->ante_x - c->ante_z * angulus;
    z = c->ante_z + c->ante_x * angulus;
    (vacuum)_normare(&x, &z, &l);
    c->ante_x = x;
    c->ante_z = z;
}

/* iacens non petitur, si alter stat */
interior vacuum
_petitum_curare (
             Gigas* g,
    constans Pugna* p)
{
    i32 alter = g->petitus ? ZEPHYRUM : I;

    si (!_stat(p, g->petitus) && _stat(p, alter))
    {
        g->petitus = alter;
    }
}

/* nocet; quisque semel per @laesit. @x, @z: unde vis venit */
interior b32
_athletam_petere (
                  Pugna* p,
    constans PugnaMores* pugnae,
    constans GigasMores* m,
                    i32  k,
                    f32  x,
                    f32  z)
{
    f32 ad_x = p->athletae[k].x - x;
    f32 ad_z = p->athletae[k].z - z;
    f32 l;

    si (!_normare(&ad_x, &ad_z, &l))
    {
        ad_x = 0.0f;
        ad_z = 1.0f;
    }
    redde m->damnum > ZEPHYRUM && pugna_athletam_ferire(p, pugnae, k,
        m->damnum, ad_x, ad_z);
}

/* omnes in circulo humiles */
interior vacuum
_circulum_ferire (
                  Pugna* p,
    constans PugnaMores* pugnae,
    constans GigasMores* m,
                    f32  x,
                    f32  y,
                    f32  z,
                    f32  radius,
                    f32  altitudo)
{
    i32 k;

    per (k = ZEPHYRUM; k < p->athletarum; k++)
    {
        constans PugnaAthleta* a    = &p->athletae[k];
                          f32  l_x  = a->x - x;
                          f32  l_z  = a->z - z;

        si (   a->y - a->solum < altitudo && _eodem_plano(a, y)
            && l_x * l_x + l_z * l_z < radius * radius)
        {
            (vacuum)_athletam_petere(p, pugnae, m, k, x, z);
        }
    }
}


/* ==================================================
 * Saxa et undae
 * ================================================== */

interior GigasSaxum*
_saxum_novum (
    Gigas* g)
{
    i32 k;

    per (k = ZEPHYRUM; k < GIGAS_SAXA; k++)
    {
        si (!g->saxa[k].adest)
        {
            memset(&g->saxa[k], ZEPHYRUM, magnitudo(g->saxa[k]));
            g->saxa[k].adest = VERUM;
            redde &g->saxa[k];
        }
    }
    redde NIHIL;
}

f32
gigas_saxi_locus (
    constans GigasSaxum* s,
                    f32* x,
                    f32* y,
                    f32* z)
{
    f32 t = s->volatus > 0.0f ? _cogere(s->tempus / s->volatus, 0.0f,
        1.0f) : 1.0f;

    *x = s->ab_x + (s->ad_x - s->ab_x) * t;
    *z = s->ab_z + (s->ad_z - s->ab_z) * t;
    *y = s->ad_y + (s->cadit ? (s->ab_y - s->ad_y) * (1.0f - t * t)
        : (s->ab_y - s->ad_y) * (1.0f - t) + 4.0f * SAXI_SAGITTA * t
        * (1.0f - t));
    redde t;
}

interior vacuum
_saxa_curare (
                  Gigas* g,
                  Pugna* p,
    constans PugnaMores* pugnae,
    constans GigasMores* m,
                    f32  dt)
{
    i32 k;

    per (k = ZEPHYRUM; k < GIGAS_SAXA; k++)
    {
        GigasSaxum* s = &g->saxa[k];

        si (!s->adest)
        {
            perge;
        }
        s->tempus += dt;
        si (s->tempus < s->volatus)
        {
            perge;
        }
        s->adest = FALSUM;
        _nuntiare(g, GIGAS_EVENTUS_FRANGITUR, s->ad_x, s->ad_y, s->ad_z,
            s->radius);
        _circulum_ferire(p, pugnae, m, s->ad_x, s->ad_y, s->ad_z,
            s->radius, SAXI_SUPRA * m->moles);
    }
}

interior vacuum
_undam_addere (
    Gigas* g,
      f32  x,
      f32  y,
      f32  z,
      f32  mora)
{
    i32 k;

    per (k = ZEPHYRUM; k < GIGAS_UNDAE; k++)
    {
        GigasUnda* u = &g->undae[k];

        si (!u->adest)
        {
            memset(u, ZEPHYRUM, magnitudo(*u));
            u->adest   = VERUM;
            u->x       = x;
            u->y       = y;
            u->z       = z;
            u->tempus  = -mora;
            redde;
        }
    }
}

interior vacuum
_undas_curare (
                  Gigas* g,
                  Pugna* p,
    constans PugnaMores* pugnae,
    constans GigasMores* m,
                    f32  dt)
{
    i32 j;
    i32 k;

    per (k = ZEPHYRUM; k < GIGAS_UNDAE; k++)
    {
        GigasUnda* u = &g->undae[k];
              b32  prius;

        si (!u->adest)
        {
            perge;
        }
        prius      = u->tempus > 0.0f;
        u->tempus  += dt;
        si (u->tempus <= 0.0f)
        {
            perge;
        }
        si (!prius)
        {
            _nuntiare(g, GIGAS_EVENTUS_UNDA, u->x, u->y, u->z, 1.0f);
        }
        u->radius += m->undae_celeritas * dt;
        si (u->radius > GIGAS_UNDAE_FINIS)
        {
            u->adest = FALSUM;
            perge;
        }
        per (j = ZEPHYRUM; j < p->athletarum; j++)
        {
            constans PugnaAthleta* a = &p->athletae[j];
                              f32  x = a->x - u->x;
                              f32  z = a->z - u->z;
                              f32  l = _radix(x * x + z * z)
                                  - u->radius;

            si (   u->laesit[j] || l > UNDAE_LATITUDO
                || !gigas_intra_fines(g, a->x, a->z)
                || l < -UNDAE_LATITUDO || !_eodem_plano(a, u->y)
                || a->y - a->solum >= m->undae_altitudo)
            {
                perge;
            }
            u->laesit[j] = _athletam_petere(p, pugnae, m, j, u->x,
                u->z);
        }
    }
}


/* ==================================================
 * Oppugnationes
 * ================================================== */

/* locus quem petitus, si pergit, medio volatu tenebit */
interior vacuum
_metam_saxi (
                  Gigas* g,
         constans Pugna* p,
    constans GigasMores* m)
{
    constans PugnaAthleta* a = &p->athletae[g->petitus];

    g->meta_x = a->x + a->vx * m->iactus_volatus * 0.4f;
    g->meta_z = a->z + a->vz * m->iactus_volatus * 0.4f;
    _intra(p, 0.5f, &g->meta_x, &g->meta_z);
}

interior vacuum
_oppugnare (
                  Gigas* g,
         constans Pugna* p,
    constans GigasMores* m,
             GigasActus  actus)
{
    constans PugnaCreatura* c = &p->creaturae[g->index];
     constans PugnaAthleta* a = &p->athletae[g->petitus];

    g->continuae    = actus == g->prior ? g->continuae + I : I;
    g->prior        = actus;
    g->iterationes  = ZEPHYRUM;
    _actum_ponere(g, actus);
    commutatio (actus)
    {
        casus GIGAS_IACIT:
            g->admonitio    = _festinata(g, m, m->iactus_admonitio);
            g->iterationes  = g->gradus - I;
            _metam_saxi(g, p, m);
            frange;
        casus GIGAS_QUASSAT:
            g->admonitio = _festinata(g, m, m->quassus_admonitio);
            frange;
        casus GIGAS_VERRIT:
        ordinarius:
            g->admonitio     = _festinata(g, m, m->verrendi_admonitio);
            g->iterationes   = g->gradus >= III ? I : ZEPHYRUM;
            /* ab latere ubi petitus est */
            g->sinistrorsum  = c->ante_x * (a->z - c->z) - c->ante_z
                * (a->x - c->x) > 0.0f;
            frange;
    }
    _nuntiare(g, GIGAS_EVENTUS_ADMONET, c->x, c->y + m->altitudo,
        c->z, (f32)actus);
}

/* quid proxime: ex distantia et sorte; eadem ter continuo numquam */
interior GigasActus
_eligere (
         constans Gigas* g,
                  Pugna* p,
    constans GigasMores* m,
                    f32  distantia)
{
    f32 pondera[III];                 /* iacit, quassat, verrit */
    f32 summa = 0.0f;
    f32 sors;
    i32 k;

    si (distantia < PROPE * m->moles)
    {
        pondera[ZEPHYRUM]  = 0.25f;
        pondera[I]         = 0.35f;
        pondera[II]        = 0.4f;
    }
    alioquin si (distantia < LONGE * m->moles)
    {
        pondera[ZEPHYRUM]  = 0.55f;
        pondera[I]         = 0.45f;
        pondera[II]        = 0.0f;
    }
    alioquin
    {
        pondera[ZEPHYRUM]  = 0.7f;
        pondera[I]         = 0.3f;
        pondera[II]        = 0.0f;
    }
    si (g->continuae >= II)
    {
        pondera[(i32)g->prior - (i32)GIGAS_IACIT
            > I ? II : (i32)g->prior - (i32)GIGAS_IACIT] = 0.0f;
    }
    per (k = ZEPHYRUM; k < III; k++)
    {
        summa += pondera[k];
    }
    sors = sors_f32(&p->sors) * summa;
    si (sors < pondera[ZEPHYRUM])
    {
        redde GIGAS_IACIT;
    }
    redde sors < pondera[ZEPHYRUM] + pondera[I] ? GIGAS_QUASSAT
        : GIGAS_VERRIT;
}

interior vacuum
_iacere (
                  Gigas* g,
         constans Pugna* p,
    constans GigasMores* m)
{
    constans PugnaCreatura* c = &p->creaturae[g->index];
                GigasSaxum* s = _saxum_novum(g);

    si (!s)
    {
        redde;
    }
    s->ab_x     = c->x + c->ante_x * m->altitudo * MANUS_ANTE;
    s->ab_y     = c->y + m->altitudo * MANUS_SUPRA;
    s->ab_z     = c->z + c->ante_z * m->altitudo * MANUS_ANTE;
    s->ad_x     = g->meta_x;
    s->ad_z     = g->meta_z;
    s->ad_y     = _solum(p, s->ad_x, s->ad_z, c->y);
    s->volatus  = m->iactus_volatus;
    s->radius   = m->iactus_radius;
    _nuntiare(g, GIGAS_EVENTUS_IACIT, s->ab_x, s->ab_y, s->ab_z, 1.0f);
}

/* saxa e fornice circa athletas */
interior vacuum
_saxa_demittere (
                  Gigas* g,
                  Pugna* p,
    constans GigasMores* m)
{
    s32 k;

    per (k = ZEPHYRUM; k < m->saxa_cadentia; k++)
    {
        GigasSaxum* s = _saxum_novum(g);
               i32  j = (i32)k % p->athletarum;
               f32  varietas = k < (s32)p->athletarum ? 1.0f
                   : 9.0f * m->moles;

        si (!s)
        {
            redde;
        }
        j        = _stat(p, j) ? j : g->petitus;
        s->ad_x  = p->athletae[j].x + (sors_f32(&p->sors) - 0.5f)
            * varietas;
        s->ad_z = p->athletae[j].z + (sors_f32(&p->sors) - 0.5f)
            * varietas;
        _intra(p, 0.8f, &s->ad_x, &s->ad_z);
        s->cadit    = VERUM;
        s->ab_x     = s->ad_x;
        s->ad_y     = _solum(p, s->ad_x, s->ad_z, p->athletae[j].solum);
        s->ab_y     = s->ad_y + CADENTIS_SUPRA;
        s->ab_z     = s->ad_z;
        s->tempus   = -0.5f - (f32)k * 0.22f;
        s->volatus  = CADENTIS_TEMPUS;
        s->radius   = CADENTIS_RADIUS * m->moles;
    }
}

interior vacuum
_quatere_solum (
                  Gigas* g,
                  Pugna* p,
    constans PugnaMores* pugnae,
    constans GigasMores* m)
{
    constans PugnaCreatura* c = &p->creaturae[g->index];
                       f32  x = c->x + c->ante_x * m->altitudo
                           * GIGAS_PUGNI_ANTE;
                       f32 z = c->z + c->ante_z * m->altitudo
                           * GIGAS_PUGNI_ANTE;
                       i32 k;

    _nuntiare(g, GIGAS_EVENTUS_QUATIT, x, c->y, z, 1.0f);
    _circulum_ferire(p, pugnae, m, x, c->y, z, m->quassus_radius,
        m->altitudo * 0.5f);
    per (k = ZEPHYRUM; k < g->gradus; k++)
    {
        _undam_addere(g, x, c->y, z, (f32)k * m->undae_mora);
    }
    si (g->gradus >= III)
    {
        _saxa_demittere(g, p, m);
    }
}

interior vacuum
_verrere (
                  Gigas* g,
                  Pugna* p,
    constans PugnaMores* pugnae,
    constans GigasMores* m)
{
    constans PugnaCreatura* c = &p->creaturae[g->index];
                       i32  k;

    per (k = ZEPHYRUM; k < p->athletarum; k++)
    {
        constans PugnaAthleta* a = &p->athletae[k];
                          f32  x = a->x - c->x;
                          f32  z = a->z - c->z;
                          f32  l;

        si (   g->laesit[k] || a->y - a->solum > VERRENDI_SUPRA
            || !_eodem_plano(a, c->y))
        {
            perge;
        }
        si (   _normare(&x, &z, &l) && (l > m->verrendi_radius
            || x * c->ante_x + z * c->ante_z < VERRENDI_COSINUS))
        {
            perge;
        }
        g->laesit[k] = _athletam_petere(p, pugnae, m, k, c->x, c->z);
    }
}


/* ==================================================
 * Vita
 * ================================================== */

b32
gigas_apertus (
    constans Gigas* g)
{
    redde g->actus == GIGAS_HAERET || g->actus == GIGAS_RESPIRAT
        || g->actus == GIGAS_TITUBAT;
}

interior b32
_laedi_potest (
    constans Gigas* g)
{
    redde g->actus != GIGAS_DORMIT && g->actus != GIGAS_SURGIT
        && g->actus != GIGAS_RUGIT && g->actus != GIGAS_MORITUR;
}

/* corda circum gigantem cadunt */
interior vacuum
_corda_relinquere (
                  Pugna* p,
    constans PugnaMores* pugnae,
    constans GigasMores* m,
                    i32  index)
{
    constans PugnaCreatura* c        = &p->creaturae[index];
                       s32  residua  = m->corda;
                       i32  k;

    per (k = ZEPHYRUM; k < PUGNA_DONA && residua > ZEPHYRUM; k++)
    {
        PugnaDonum* d = &p->dona[k];
               f32  latus;

        si (d->adest)
        {
            perge;
        }
        latus     = (residua % II ? 1.6f : -1.6f) * m->moles;
        d->adest  = VERUM;
        d->x = c->x + c->ante_x * 3.2f * m->moles
            - c->ante_z * latus;
        d->z = c->z + c->ante_z * 3.2f * m->moles
            + c->ante_x * latus;
        d->tempus = pugnae->doni_tempus;
        _intra(p, 0.8f, &d->x, &d->z);
        d->y = _solum(p, d->x, d->z, c->y);
        residua--;
    }
}

/* post vulnus: moritur, gradum mutat, aut nihil */
interior vacuum
_vitam_curare (
                  Gigas* g,
                  Pugna* p,
    constans PugnaMores* pugnae,
    constans GigasMores* m)
{
    PugnaCreatura* c     = &p->creaturae[g->index];
              f32  pars  = (f32)g->vita / (f32)g->vita_summa;
              i32  gradus = pars <= m->gradus_iii ? III
                  : (pars <= m->gradus_ii ? II : I);

    si (g->actus == GIGAS_MORITUR)
    {
        redde;
    }
    si (g->vita <= ZEPHYRUM)
    {
        g->vita   = ZEPHYRUM;
        c->motus  = PUGNA_MORITUR;
        _actum_ponere(g, GIGAS_MORITUR);
        memset(g->undae, ZEPHYRUM, magnitudo(g->undae));
        memset(g->saxa, ZEPHYRUM, magnitudo(g->saxa));
        redde;
    }
    si (gradus > g->gradus)
    {
        g->gradus = gradus;
        _actum_ponere(g, GIGAS_RUGIT);
        _corda_relinquere(p, pugnae, m, g->index);
    }
}

interior vacuum
_ictus_colligere (
                  Gigas* g,
                  Pugna* p,
    constans PugnaMores* pugnae,
    constans GigasMores* m)
{
    PugnaCreatura* c       = &p->creaturae[g->index];
              s32  damnum  = c->acceptum;
              s32  summum  = (s32)c->accepti * m->damnum_clausi;

    si (c->accepti == ZEPHYRUM)
    {
        redde;
    }
    c->accepti   = ZEPHYRUM;
    c->acceptum  = ZEPHYRUM;
    si (!_laedi_potest(g))
    {
        c->candor = 0.0f;
        _de_corpore_nuntiare(g, c, GIGAS_EVENTUS_RESISTIT, 0.0f);
        redde;
    }
    si (gigas_apertus(g))
    {
        damnum = (s32)((f32)damnum * m->damnum_aperti + 0.5f);
        _de_corpore_nuntiare(g, c, GIGAS_EVENTUS_DOLET, (f32)damnum);
    }
    alioquin
    {
        damnum     = damnum > summum ? summum : damnum;
        c->candor  = 0.0f;
        _de_corpore_nuntiare(g, c, GIGAS_EVENTUS_RESISTIT,
            (f32)damnum);
    }
    g->vita -= damnum;
    _vitam_curare(g, p, pugnae, m);
}

b32
gigas_quatere (
    Gigas* g,
    Pugna* pugna,
      s32  damnum,
      f32  tempus)
{
    PugnaCreatura* c = &pugna->creaturae[g->index];

    si (!g->adest || !_laedi_potest(g))
    {
        redde FALSUM;
    }
    g->vita    -= damnum;
    c->candor  = 0.12f;
    _de_corpore_nuntiare(g, c, GIGAS_EVENTUS_DOLET, (f32)damnum);
    si (tempus > 0.0f)
    {
        _actum_ponere(g, GIGAS_TITUBAT);
        g->admonitio = tempus < TITUBATIO_MINIMA ? TITUBATIO_MINIMA
            : tempus;
        _de_corpore_nuntiare(g, c, GIGAS_EVENTUS_TITUBAT, tempus);
    }
    redde VERUM;
}


/* ==================================================
 * Actus
 * ================================================== */

interior vacuum
_ambulare (
                  Gigas* g,
                  Pugna* p,
    constans GigasMores* m,
                    f32  dt)
{
    PugnaCreatura* c = &p->creaturae[g->index];
              f32  x = p->athletae[g->petitus].x - c->x;
              f32  z = p->athletae[g->petitus].z - c->z;
              f32  distantia;
              f32  passus;

    _convertere(c, x, z, m->gyrus * dt);
    (vacuum)_normare(&x, &z, &distantia);
    si (g->visus_finis > 0.0f && distantia > g->visus_finis)
    {
        _actum_ponere(g, GIGAS_DORMIT);
        redde;
    }
    distantia  -= 0.5f * c->scala;
    g->mora    -= dt;
    si (   distantia > ACCESSUS * m->moles
        && x * c->ante_x + z * c->ante_z > 0.5f)
    {
        passus = m->celeritas * dt;
        (vacuum)pugna_corpus_movere(p, &c->x, &c->y, &c->z,
            CORPUS_AMBULANTIS, m->altitudo * 0.9f, c->ante_x * passus,
            0.0f, c->ante_z * passus);
        g->iter     += passus;
        _intra(p, 0.5f * c->scala + MARGO, &c->x, &c->z);
        si (   g->iter >= (f32)(g->passuum + I) * SPATIUM_PASSUS
            * m->altitudo)
        {
            g->passuum++;
            _de_corpore_nuntiare(g, c, GIGAS_EVENTUS_PASSUS,
                (f32)(g->passuum % II));
        }
    }
    si (   g->mora <= 0.0f && p->exitus == PUGNA_PUGNATUR
        && x * c->ante_x + z * c->ante_z > 0.8f)
    {
        _oppugnare(g, p, m, _eligere(g, p, m, distantia));
    }
}

interior vacuum
_quiescere (
                  Gigas* g,
                  Pugna* p,
    constans GigasMores* m)
{
    i32 alter = g->petitus ? ZEPHYRUM : I;

    _actum_ponere(g, GIGAS_AMBULAT);
    g->mora = _festinata(g, m, m->quies);
    /* duo: interdum alterum petit */
    si (_stat(p, alter) && sors_f32(&p->sors) < 0.5f)
    {
        g->petitus = alter;
    }
}

interior b32
_excitatur (
    constans Gigas* g,
    constans Pugna* p)
{
    constans PugnaCreatura* c = &p->creaturae[g->index];
                       i32  k;

    per (k = ZEPHYRUM; k < p->athletarum; k++)
    {
        f32 x = p->athletae[k].x - c->x;
        f32 z = p->athletae[k].z - c->z;

        si (_stat(p, k) && x * x + z * z < g->visus * g->visus)
        {
            redde VERUM;
        }
    }
    redde g->visus <= 0.0f;
}

interior vacuum
_agere (
                  Gigas* g,
                  Pugna* p,
    constans PugnaMores* pugnae,
    constans GigasMores* m,
                    f32  dt)
{
             PugnaCreatura* c = &p->creaturae[g->index];
     constans PugnaAthleta* a = &p->athletae[g->petitus];

    g->tempus += dt;
    commutatio (g->actus)
    {
        casus GIGAS_DORMIT:
            si (   g->tempus >= GIGAS_DORMIT_TEMPUS
                && _excitatur(g, p))
            {
                _actum_ponere(g, GIGAS_SURGIT);
                _de_corpore_nuntiare(g, c, GIGAS_EVENTUS_SURGIT, 1.0f);
            }
            frange;
        casus GIGAS_SURGIT:
            si (!g->ictum && g->tempus >= GIGAS_SURGIT_TEMPUS * 0.56f)
            {
                g->ictum = VERUM;
                _de_corpore_nuntiare(g, c, GIGAS_EVENTUS_RUGIT, 1.0f);
            }
            si (g->tempus >= GIGAS_SURGIT_TEMPUS)
            {
                _quiescere(g, p, m);
            }
            frange;
        casus GIGAS_RUGIT:
            si (!g->ictum && g->tempus >= GIGAS_RUGIT_TEMPUS * 0.33f)
            {
                g->ictum = VERUM;
                _de_corpore_nuntiare(g, c, GIGAS_EVENTUS_RUGIT, 1.0f);
            }
            si (g->tempus >= GIGAS_RUGIT_TEMPUS)
            {
                _quiescere(g, p, m);
                g->mora = 0.0f;
            }
            frange;
        casus GIGAS_IACIT:
            si (!g->ictum)
            {
                _convertere(c, g->meta_x - c->x, g->meta_z - c->z,
                    m->gyrus * dt);
                /* locus ante emissionem figitur, ut vitari possit */
                si (g->tempus < g->admonitio * 0.8f)
                {
                    _metam_saxi(g, p, m);
                }
                si (g->tempus >= g->admonitio)
                {
                    g->ictum = VERUM;
                    _iacere(g, p, m);
                }
            }
            si (g->tempus >= g->admonitio + GIGAS_IACTUS_FINIS)
            {
                si (g->iterationes > ZEPHYRUM)
                {
                    g->iterationes--;
                    _actum_ponere(g, GIGAS_IACIT);
                    _petitum_curare(g, p);
                    g->admonitio = _festinata(g, m,
                        m->iactus_admonitio) * 0.75f;
                    _metam_saxi(g, p, m);
                    frange;
                }
                _quiescere(g, p, m);
            }
            frange;
        casus GIGAS_QUASSAT:
            si (g->tempus < g->admonitio * 0.7f)
            {
                _convertere(c, a->x - c->x, a->z - c->z, m->gyrus
                    * dt);
            }
            si (g->tempus >= g->admonitio)
            {
                _quatere_solum(g, p, pugnae, m);
                _actum_ponere(g, GIGAS_HAERET);
                g->admonitio = m->haeret;
            }
            frange;
        casus GIGAS_HAERET:
        casus GIGAS_TITUBAT:
            si (g->tempus >= g->admonitio)
            {
                _actum_ponere(g, GIGAS_EXTRAHIT);
            }
            frange;
        casus GIGAS_EXTRAHIT:
            si (g->tempus >= GIGAS_EXTRAHIT_TEMPUS)
            {
                _quiescere(g, p, m);
            }
            frange;
        casus GIGAS_VERRIT:
            si (g->tempus < g->admonitio * 0.6f)
            {
                _convertere(c, a->x - c->x, a->z - c->z, m->gyrus
                    * dt);
            }
            si (g->tempus >= g->admonitio)
            {
                si (!g->ictum)
                {
                    g->ictum = VERUM;
                    _de_corpore_nuntiare(g, c, GIGAS_EVENTUS_VERRIT,
                        1.0f);
                }
                _verrere(g, p, pugnae, m);
            }
            si (g->tempus >= g->admonitio + GIGAS_VERRENDI_TEMPUS)
            {
                si (g->iterationes > ZEPHYRUM)
                {
                    g->iterationes--;
                    g->sinistrorsum = !g->sinistrorsum;
                    _actum_ponere(g, GIGAS_VERRIT);
                    g->admonitio = _festinata(g, m,
                        m->verrendi_admonitio);
                    _de_corpore_nuntiare(g, c, GIGAS_EVENTUS_ADMONET,
                        (f32)GIGAS_VERRIT);
                    frange;
                }
                _actum_ponere(g, GIGAS_RESPIRAT);
                g->admonitio = m->verrendi_quies;
            }
            frange;
        casus GIGAS_RESPIRAT:
            si (g->tempus >= g->admonitio)
            {
                _quiescere(g, p, m);
            }
            frange;
        casus GIGAS_MORITUR:
            si (!g->ictum && g->tempus >= GIGAS_MORITUR_TEMPUS * 0.44f)
            {
                g->ictum = VERUM;
                _de_corpore_nuntiare(g, c, GIGAS_EVENTUS_GENUA, 1.0f);
            }
            si (   !g->cecidit
                && g->tempus >= GIGAS_MORITUR_TEMPUS * 0.83f)
            {
                _de_corpore_nuntiare(g, c, GIGAS_EVENTUS_CADIT, 1.0f);
                g->cecidit = VERUM;
            }
            frange;
        casus GIGAS_AMBULAT:
        ordinarius:
            _ambulare(g, p, m, dt);
            frange;
    }
}

/* qui iuxta iacentem stat eum levat, ut in solis */
interior vacuum
_levare (
                  Gigas* g,
                  Pugna* p,
    constans PugnaMores* pugnae,
                    f32  dt)
{
    i32 iacens  = _stat(p, ZEPHYRUM) ? I : ZEPHYRUM;
    f32 x       = p->athletae[I].x - p->athletae[ZEPHYRUM].x;
    f32 z       = p->athletae[I].z - p->athletae[ZEPHYRUM].z;

    si (   p->athletarum < II || p->exitus != PUGNA_PUGNATUR
        || _stat(p, iacens) || !_stat(p, I - iacens)
        || x * x + z * z > TACTUS_IACENTIS * TACTUS_IACENTIS)
    {
        g->levatio = 0.0f;
        redde;
    }
    g->levatio += dt;
    si (g->levatio >= GIGAS_LEVATIO)
    {
        g->levatio = 0.0f;
        pugna_athletam_erigere(p, pugnae, iacens, TUTUM_SURGENTIS);
        p->athletae[iacens].vita = VITA_LEVATI;
    }
}


/* ==================================================
 * Publica
 * ================================================== */

interior s32
_vita_summa (
         constans Pugna* p,
    constans GigasMores* m)
{
    s32 vita = p->athletarum > I ? (s32)((f32)m->vita * m->vita_duorum)
        : m->vita;

    redde vita > ZEPHYRUM ? vita : I;
}

b32
gigas_ponere (
                  Gigas* g,
                  Pugna* pugna,
    constans PugnaMores* pugnae,
    constans GigasMores* mores,
                    f32  x,
                    f32  z,
                    f32  ante_x,
                    f32  ante_z)
{
    PugnaCreatura* c;
              i32  index;

    memset(g, ZEPHYRUM, magnitudo(*g));
    index = pugna_creaturam_addere(pugna, pugnae, PUGNA_LIMAX,
        SCALA * mores->altitudo, x, z);
    si (index == PUGNA_NEMO)
    {
        redde FALSUM;
    }
    c              = &pugna->creaturae[index];
    c->aliena      = VERUM;
    c->ante_x      = ante_x;
    c->ante_z      = ante_z;
    c->y           = _solum(pugna, x, z, 0.0f);
    c->solum       = c->y;
    g->adest       = VERUM;
    g->index       = index;
    g->gradus      = I;
    g->vita_summa  = _vita_summa(pugna, mores);
    g->vita        = g->vita_summa;
    redde VERUM;
}

vacuum
gigas_fines_ponere (
    Gigas* g,
      f32  minimum_x,
      f32  maximum_x,
      f32  minimum_z,
      f32  maximum_z)
{
    g->finitus    = VERUM;
    g->minimum_x  = minimum_x;
    g->maximum_x  = maximum_x;
    g->minimum_z  = minimum_z;
    g->maximum_z  = maximum_z;
}

b32
gigas_intra_fines (
    constans Gigas* g,
               f32  x,
               f32  z)
{
    redde !g->finitus || (x >= g->minimum_x && x <= g->maximum_x
        && z >= g->minimum_z && z <= g->maximum_z);
}

vacuum
gigas_tollere (
    Gigas* g,
    Pugna* pugna)
{
    si (g->adest)
    {
        pugna->creaturae[g->index].adest = FALSUM;
    }
    memset(g, ZEPHYRUM, magnitudo(*g));
}

vacuum
gigas_incipere (
                  Gigas* g,
                  Pugna* pugna,
    constans PugnaMores* pugnae,
    constans GigasMores* mores,
                    i32  athletarum,
                    i64  semen)
{
    f32 r = 0.70710678f;
    i32 k;

    pugna_incipere(pugna, pugnae, GIGAS_LATITUDO, GIGAS_PROFUNDITAS,
        athletarum, semen);
    pugna->sine_undis = VERUM;
    per (k = ZEPHYRUM; k < pugna->athletarum; k++)
    {
        PugnaAthleta* a      = &pugna->athletae[k];
                 f32  latus  = pugna->athletarum > I
                     ? (k ? 1.0f : -1.0f) : 0.0f;

        a->x       = -SEDES * GIGAS_SEDES_X + latus * r * GIGAS_SEDES_Z;
        a->z       = -SEDES * GIGAS_SEDES_Z - latus * r * GIGAS_SEDES_X;
        a->ante_x  = r * GIGAS_SEDES_X;
        a->ante_z  = r * GIGAS_SEDES_Z;
    }
    /* series vacua est: locus semper datur */
    (vacuum)gigas_ponere(g, pugna, pugnae, mores, SEDES * GIGAS_SEDES_X,
        SEDES * GIGAS_SEDES_Z, -r * GIGAS_SEDES_X, -r * GIGAS_SEDES_Z);
    gigas_fines_ponere(g, -GIGAS_LATITUDO * 0.5f, GIGAS_LATITUDO * 0.5f,
        -GIGAS_PROFUNDITAS * 0.5f, GIGAS_PROFUNDITAS * 0.5f);
}

vacuum
gigas_socium_ponere (
                  Gigas* g,
                  Pugna* pugna,
    constans PugnaMores* pugnae,
    constans GigasMores* mores,
                    b32  adest)
{
    PugnaAthleta* a     = &pugna->athletae[I];
             f32  pars  = (f32)g->vita / (f32)g->vita_summa;

    si (adest == (pugna->athletarum > I))
    {
        redde;
    }
    pugna->athletarum = adest ? II : I;
    si (adest)
    {
        memset(a, ZEPHYRUM, magnitudo(*a));
        *a    = pugna->athletae[ZEPHYRUM];
        a->x  += 1.0f;
        _intra(pugna, 0.6f, &a->x, &a->z);
        pugna_athletam_erigere(pugna, pugnae, I, TUTUM_SURGENTIS);
    }
    alioquin
    {
        g->petitus = ZEPHYRUM;
    }
    g->vita_summa  = _vita_summa(pugna, mores);
    si (g->vita > ZEPHYRUM)
    {
        g->vita = (s32)(pars * (f32)g->vita_summa + 0.5f);
        g->vita = g->vita > ZEPHYRUM ? g->vita : I;
    }
}

vacuum
gigas_curare (
                  Gigas* g,
                  Pugna* pugna,
    constans PugnaMores* pugnae,
    constans GigasMores* mores,
                    f32  dt)
{
    PugnaCreatura* c = &pugna->creaturae[g->index];

    g->eventuum = ZEPHYRUM;
    si (!g->adest)
    {
        redde;
    }
    c->scala = SCALA * mores->altitudo;
    /* pugna mortuam post tempus tollit: cadaver gigantis manet */
    c->adest  = VERUM;
    c->y      = _solum(pugna, c->x, c->z, c->y);
    c->solum  = c->y;
    _ictus_colligere(g, pugna, pugnae, mores);
    /* vis aliena vitam extra gradum minuere potuit */
    _vitam_curare(g, pugna, pugnae, mores);
    _petitum_curare(g, pugna);
    _agere(g, pugna, pugnae, mores, dt);
    _saxa_curare(g, pugna, pugnae, mores, dt);
    _undas_curare(g, pugna, pugnae, mores, dt);
}

vacuum
gigas_gradi (
                    Gigas* g,
                    Pugna* pugna,
      constans PugnaMores* pugnae,
      constans GigasMores* mores,
   constans PugnaVoluntas* voluntates,
                      f32  dt)
{
    i32 k;
    i32 stantes = ZEPHYRUM;

    pugna_gradi(pugna, pugnae, voluntates, dt);
    gigas_curare(g, pugna, pugnae, mores, dt);
    si (g->cecidit && pugna->exitus == PUGNA_PUGNATUR)
    {
        pugna->exitus = PUGNA_VICTA;
    }
    _levare(g, pugna, pugnae, dt);
    per (k = ZEPHYRUM; k < pugna->athletarum; k++)
    {
        stantes += _stat(pugna, k) ? I : ZEPHYRUM;
    }
    si (stantes == ZEPHYRUM && pugna->exitus == PUGNA_PUGNATUR)
    {
        pugna->exitus = PUGNA_PERDITA;
    }
}

interior vacuum
_miscere (
    i32* summa,
    f32  valor)
{
    insignatus character octeti[magnitudo(f32)];
                     i32 k;

    memcpy(octeti, &valor, magnitudo(octeti));
    per (k = ZEPHYRUM; k < magnitudo(octeti); k++)
    {
        *summa = (*summa ^ octeti[k]) * 16777619u;
    }
}

i32
gigas_signatura (
    constans Gigas* g)
{
    i32 summa = 2166136261u;
    i32 k;

    _miscere(&summa, (f32)g->actus);
    _miscere(&summa, g->tempus);
    _miscere(&summa, (f32)g->vita);
    _miscere(&summa, (f32)g->gradus);
    _miscere(&summa, g->mora);
    _miscere(&summa, g->iter);
    per (k = ZEPHYRUM; k < GIGAS_SAXA; k++)
    {
        si (g->saxa[k].adest)
        {
            _miscere(&summa, g->saxa[k].tempus);
            _miscere(&summa, g->saxa[k].ad_x);
            _miscere(&summa, g->saxa[k].ad_z);
        }
    }
    per (k = ZEPHYRUM; k < GIGAS_UNDAE; k++)
    {
        si (g->undae[k].adest)
        {
            _miscere(&summa, g->undae[k].radius);
        }
    }
    redde summa;
}


/* ==================================================
 * Automaton
 * ================================================== */

/* periculum proximum vitat; VERUM si vitandum est */
interior b32
_vitare (
          constans Gigas* g,
          constans Pugna* p,
     constans GigasMores* m,
   constans PugnaAthleta* a,
           PugnaVoluntas* v)
{
    constans PugnaCreatura* c = &p->creaturae[g->index];
                       f32  x;
                       f32  z;
                       f32  l;
                       i32  k;

    per (k = ZEPHYRUM; k < GIGAS_UNDAE; k++)
    {
        constans GigasUnda* u = &g->undae[k];

        si (!u->adest || u->tempus <= 0.0f)
        {
            perge;
        }
        x = a->x - u->x;
        z = a->z - u->z;
        l = _radix(x * x + z * z) - u->radius;
        si (l > -0.5f && l < 0.16f * m->undae_celeritas + 0.35f)
        {
            v->saltus = VERUM;
            redde VERUM;
        }
    }
    per (k = ZEPHYRUM; k < GIGAS_SAXA; k++)
    {
        constans GigasSaxum* s = &g->saxa[k];

        x = a->x - s->ad_x;
        z = a->z - s->ad_z;
        si (   !s->adest || x * x + z * z > (s->radius + 0.4f)
            * (s->radius + 0.4f))
        {
            perge;
        }
        si (!_normare(&x, &z, &l))
        {
            x = 1.0f;
        }
        v->x = x;
        v->z = z;
        v->fuga  = s->volatus - s->tempus < 0.35f
            && p->passus % II == ZEPHYRUM;
        redde VERUM;
    }
    x = a->x - c->x;
    z = a->z - c->z;
    (vacuum)_normare(&x, &z, &l);
    si (   (g->actus == GIGAS_VERRIT && l < m->verrendi_radius + 0.5f)
        || (g->actus == GIGAS_QUASSAT && l < m->altitudo))
    {
        v->x = x;
        v->z = z;
        v->fuga  = g->admonitio - g->tempus < 0.3f
            && p->passus % II == ZEPHYRUM;
        redde VERUM;
    }
    redde FALSUM;
}

PugnaVoluntas
gigas_automaton (
         constans Gigas* g,
         constans Pugna* pugna,
    constans GigasMores* mores,
                    i32  athleta)
{
     constans PugnaAthleta* a = &pugna->athletae[athleta];
    constans PugnaCreatura* c = &pugna->creaturae[g->index];
             PugnaVoluntas  v;
                       f32  x = c->x - a->x;
                       f32  z = c->z - a->z;
                       f32  l;
                       f32  meta = gigas_apertus(g) ? 0.9f : 4.5f;

    memset(&v, ZEPHYRUM, magnitudo(v));
    si (_vitare(g, pugna, mores, a, &v) || !_normare(&x, &z, &l))
    {
        redde v;
    }
    l -= 0.5f * c->scala;
    si (l > meta)
    {
        v.x = x;
        v.z = z;
    }
    v.ictus = l < 2.0f && pugna->passus % VIII < IV;
    redde v;
}
