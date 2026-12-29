/* missilia.c - vide missilia.h */

#include "missilia.h"
#include <math.h>
#include <string.h>

#define CORPUS_SOLIDUM   0.25f    /* muris; maius in muro haereret */
#define TEMPUS_SUMMUM    6.0f
#define PROFUNDUM        (-4.0f)  /* infra hoc in hiatum cecidit */
#define ITER_MINIMUM     0.22f    /* secundae volatus */
#define SALTUS_MINIMUS   0.34f    /* item, resiliens */
#define SALTUS_PORTATA   6.5f     /* hostis quem resiliens petit */
#define SALTUS_CAECUS    2.6f     /* iter si nullus est */
#define ALTITUDO_PAR     1.8f
#define TURRIS_MANUS     0.75f
#define TURRIS_IUXTA     0.8f     /* duae in loco eodem una sunt */
#define TOLERANTIA       0.002f
#define INGENTIS         2.2f     /* altitudo per scalam */
#define REDITUS_SPATIUM  0.9f     /* intra hoc capitur */
#define REDITUS_TEMPUS   2.5f
#define CORPUS_SUMMUM    1.1f     /* crescendo ultra non it */
#define AREA_SUMMA       4.5f
#define SOLUTA           0.15f    /* supra solum: volat */

interior f32
_longitudo (
    f32 x,
    f32 z)
{
    redde (f32)sqrt((f64)(x * x + z * z));
}

interior f32
_minor (
    f32 a,
    f32 b)
{
    redde a < b ? a : b;
}

vacuum
missilia_incipere (
    Missilia* m)
{
    memset(m, ZEPHYRUM, magnitudo(*m));
}

vacuum
missilia_eventus_vacare (
    Missilia* m)
{
    m->eventuum = ZEPHYRUM;
    m->tactorum = ZEPHYRUM;
}

interior vacuum
_nuntiare (
                Missilia* m,
    MissiliaEventusGenus  genus,
                     f32  x,
                     f32  y,
                     f32  z,
                     f32  vis)
{
    MissiliaEventus* e;

    si (m->eventuum >= MISSILIA_EVENTUS)
    {
        redde;
    }
    e         = &m->eventus[m->eventuum++];
    e->genus  = genus;
    e->x      = x;
    e->y      = y;
    e->z      = z;
    e->vis    = vis;
    e->lusor     = ZEPHYRUM;
    e->ex_turri  = FALSUM;
    memset(&e->forma, ZEPHYRUM, magnitudo(e->forma));
}


/* ==================================================
 * Motus
 * ================================================== */

/* ut athletae: hiatus transvolatur */
interior b32
_movere (
    constans Pugna* p,
               f32* x,
               f32* y,
               f32* z,
               f32  radius,
               f32  altitudo,
               f32  motus_x,
               f32  motus_y,
               f32  motus_z)
{
    redde p->terra
        ? p->terra->movere(p->terra->contextus, VERUM, x, y, z, radius,
            altitudo, motus_x, motus_y, motus_z)
        : pugna_corpus_movere(p, x, y, z, radius, altitudo, motus_x,
            motus_y, motus_z);
}

/* arcus qui (ad_x, ad_y, ad_z) hinc attingit */
interior vacuum
_iter_ponere (
    Missile* v,
        f32  ad_x,
        f32  ad_y,
        f32  ad_z,
        f32  minimum)
{
    f32 l       = _longitudo(ad_x, ad_z);
    f32 tempus  = l / v->forma.campi[IACTUS_CELERITAS];

    tempus  = tempus > minimum ? tempus : minimum;
    v->vx   = ad_x / tempus;
    v->vz   = ad_z / tempus;
    v->vy   = ad_y / tempus + 0.5f * v->forma.campi[IACTUS_GRAVITAS]
        * tempus;
}

interior vacuum
_missile_parare (
                 Missile* v,
    constans IactusForma* forma,
                     i32  index,
                     f32  x,
                     f32  y,
                     f32  z,
                     f32  y_solum,
                     f32  ad_x,
                     f32  ad_z)
{
    f32 l        = _longitudo(ad_x, ad_z);
    f32 portata  = forma->campi[IACTUS_PORTATA];

    memset(v, ZEPHYRUM, magnitudo(*v));
    v->adest    = VERUM;
    v->forma    = *forma;
    v->x        = x;
    v->y        = y;
    v->z        = z;
    v->prior_x  = x;
    v->prior_y  = y;
    v->prior_z  = z;
    v->saltus   = iactus_numerus(forma, IACTUS_SALTUS);
    si (l > portata)
    {
        ad_x *= portata / l;
        ad_z *= portata / l;
    }
    iactus_directio(forma, index, &ad_x, &ad_z);
    _iter_ponere(v, ad_x, y_solum - y, ad_z, ITER_MINIMUM);
}

/* gradus unus sine hostibus. @murus_x, @murus_z: iter impeditum.
 * Redde: solum tetigit */
interior b32
_volare (
    constans Pugna* p,
           Missile* v,
               f32  dt,
               b32* murus_x,
               b32* murus_z)
{
    f32 radius = _minor(v->forma.campi[IACTUS_CORPUS], CORPUS_SOLIDUM);
    f32 motus_x = v->vx * dt;
    f32 motus_z = v->vz * dt;
    f32 d_x;
    f32 d_z;
    b32 solum;

    v->prior_x  = v->x;
    v->prior_y  = v->y;
    v->prior_z  = v->z;
    v->tempus   += dt;
    v->vy       -= v->forma.campi[IACTUS_GRAVITAS] * dt;
    solum = _movere(p, &v->x, &v->y, &v->z, radius, radius * 2.0f,
        motus_x, v->vy * dt, motus_z);
    d_x       = v->x - v->prior_x - motus_x;
    d_z       = v->z - v->prior_z - motus_z;
    *murus_x  = d_x > TOLERANTIA || d_x < -TOLERANTIA;
    *murus_z  = d_z > TOLERANTIA || d_z < -TOLERANTIA;
    redde solum;
}


/* ==================================================
 * Hostes
 * ================================================== */

interior b32
_viva (
    constans PugnaCreatura* c)
{
    redde c->adest && c->motus != PUGNA_MORITUR
        && c->motus != PUGNA_PARTITUR && c->motus != PUGNA_NASCITUR;
}

interior b32
_via_patet (
            constans Pugna* p,
                       f32  x,
                       f32  y,
                       f32  z,
    constans PugnaCreatura* c)
{
    f32 altior = (y > c->y ? y : c->y) + 0.3f;

    (vacuum)_movere(p, &x, &altior, &z, 0.1f, 0.1f, c->x - x, 0.0f,
        c->z - z);
    redde _longitudo(c->x - x, c->z - z) < 0.5f * c->scala + 0.15f;
}

i32
missilia_hostem_quaerere (
    constans Pugna* pugna,
               f32  x,
               f32  y,
               f32  z,
               f32  distantia,
               i32  praeter)
{
    i32 proxima  = PUGNA_NEMO;
    f32 minima   = distantia;
    i32 k;

    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
        constans PugnaCreatura* c = &pugna->creaturae[k];
                           f32  d;

        si (   !_viva(c) || c->dormit
            || !(c->genus == PUGNA_LIMAX || c->irata || c->aliena)
            || (praeter && c->id == praeter)
            || c->y - y > ALTITUDO_PAR || y - c->y > ALTITUDO_PAR)
        {
            perge;
        }
        d = _longitudo(c->x - x, c->z - z);
        si (d < minima && _via_patet(pugna, x, y, z, c))
        {
            minima   = d;
            proxima  = k;
        }
    }
    redde proxima;
}

/* creatura quam missile tangit; eadem bis deinceps non tangitur */
interior i32
_tangere (
      constans Pugna* p,
    constans Missile* v)
{
    f32 corpus = v->forma.campi[IACTUS_CORPUS];
    i32 k;

    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
        constans PugnaCreatura* c     = &p->creaturae[k];
                           f32  altum = c->scala * (c->aliena
                               ? INGENTIS : 1.0f);

        si (   _viva(c) && c->id != v->tacta && v->y < c->y + altum
            && v->y + corpus * 2.0f > c->y
            && _longitudo(c->x - v->x, c->z - v->z)
                < corpus + 0.5f * c->scala)
        {
            redde k;
        }
    }
    redde PUGNA_NEMO;
}

/* omnes in area; @tacta certe */
interior vacuum
_rumpere (
               Missilia* m,
                  Pugna* p,
    constans PugnaMores* mores,
       constans Missile* v,
                    i32  tacta)
{
    f32 area    = v->forma.campi[IACTUS_AREA];
    s32 damnum  = (s32)iactus_numerus(&v->forma, IACTUS_DAMNUM);
    i32 k;

    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
        PugnaCreatura* c        = &p->creaturae[k];
                  f32  ad_x     = c->x - v->x;
                  f32  ad_z     = c->z - v->z;
                  f32  l        = _longitudo(ad_x, ad_z);
                  b32  in_aere  = c->y - c->solum > SOLUTA;

        si (   k != tacta && (!_viva(c) || l > area + 0.5f * c->scala
            || c->y - v->y > ALTITUDO_PAR || v->y - c->y > ALTITUDO_PAR
            || !_via_patet(p, v->x, v->y, v->z, c)))
        {
            perge;
        }
        si (l < 0.2f)
        {
            /* medium in medio: quo volabat */
            ad_x  = v->vx;
            ad_z  = v->vz;
            l     = _longitudo(ad_x, ad_z);
        }
        l = l > 0.001f ? l : 1.0f;
        (vacuum)pugna_creaturam_percutere(p, mores, k, damnum, ad_x / l,
            ad_z / l, v->forma.campi[IACTUS_IMPULSUS]);
        si (   v->forma.campi[IACTUS_SUBLATIO] > c->vy && !c->aliena
            && _viva(c))
        {
            c->vy = v->forma.campi[IACTUS_SUBLATIO];
        }
        si (m->tactorum < MISSILIA_EVENTUS)
        {
            MissiliaTactus* t = &m->tacti[m->tactorum++];

            t->index     = k;
            t->lusor     = v->lusor;
            t->ex_turri  = v->ex_turri;
            t->crevit    = v->crevit;
            t->in_aere   = in_aere;
            t->forma     = v->forma;
        }
    }
    k = m->eventuum;
    _nuntiare(m, MISSILIA_EVENTUS_RUMPITUR, v->x, v->y, v->z, area);
    si (m->eventuum > k)
    {
        m->eventus[k].forma     = v->forma;
        m->eventus[k].lusor     = v->lusor;
        m->eventus[k].ex_turri  = v->ex_turri;
    }
}


/* ==================================================
 * Turres
 * ================================================== */

f32
missilia_turris_pars (
    constans MissiliaTurris* t)
{
    f32 residuum = MISSILIA_VITA_TURRIS - t->tempus;

    si (t->tempus < MISSILIA_CRESCIT)
    {
        redde t->tempus / MISSILIA_CRESCIT;
    }
    si (residuum < MISSILIA_MARCET)
    {
        redde residuum > 0.0f ? residuum / MISSILIA_MARCET : 0.0f;
    }
    redde 1.0f;
}

/* turris quam glans turris gignit uno gradu pauperior est */
interior IactusForma
_forma_turris (
    constans IactusForma* forma)
{
    IactusForma f = *forma;

    f.campi[IACTUS_GERMEN] = f.campi[IACTUS_GERMEN] > 1.0f
        ? f.campi[IACTUS_GERMEN] - 1.0f : 0.0f;
    redde f;
}

interior vacuum
_turrim_gignere (
            Missilia* m,
      constans Pugna* p,
    constans Missile* v)
{
    MissiliaTurris* sedes         = NIHIL;
    MissiliaTurris* vetustissima  = NIHIL;
               i32  suae          = ZEPHYRUM;
               f32  y             = 0.0f;
               i32  k;

    si (p->terra)
    {
        (vacuum)p->terra->solum(p->terra->contextus, v->x, v->z, &y);
    }
    si (y < PROFUNDUM)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < MISSILIA_TURRES; k++)
    {
        MissiliaTurris* t = &m->turres[k];

        si (!t->adest)
        {
            sedes = sedes ? sedes : t;
            perge;
        }
        si (_longitudo(t->x - v->x, t->z - v->z) < TURRIS_IUXTA)
        {
            /* eadem iterum viget */
            t->tempus = _minor(t->tempus, MISSILIA_CRESCIT);
            si (!v->ex_turri)
            {
                t->forma = _forma_turris(&v->forma);
            }
            redde;
        }
        si (t->lusor == v->lusor)
        {
            suae++;
            si (!vetustissima || t->tempus > vetustissima->tempus)
            {
                vetustissima = t;
            }
        }
    }
    si (suae >= MISSILIA_TURRES_LUSORIS || !sedes)
    {
        sedes = vetustissima;
    }
    si (!sedes)
    {
        redde;
    }
    memset(sedes, ZEPHYRUM, magnitudo(*sedes));
    sedes->adest                       = VERUM;
    sedes->lusor                       = v->lusor;
    sedes->forma                       = _forma_turris(&v->forma);
    sedes->x                           = v->x;
    sedes->y                           = y;
    sedes->z                           = v->z;
    sedes->ante_z                      = 1.0f;
    sedes->iecit                       = 10.0f;
    k = m->eventuum;
    _nuntiare(m, MISSILIA_EVENTUS_GERMINAT, sedes->x, sedes->y,
        sedes->z, 0.0f);
    si (m->eventuum > k)
    {
        m->eventus[k].lusor     = v->lusor;
        m->eventus[k].ex_turri  = v->ex_turri;
    }
}

interior b32
_iacere (
                Missilia* m,
    constans IactusForma* forma,
                     i32  lusor,
                     b32  ex_turri,
                     f32  x,
                     f32  y,
                     f32  z,
                     f32  y_solum,
                     f32  ad_x,
                     f32  ad_z)
{
    i32 quot   = iactus_numerus(forma, IACTUS_QUOT);
    i32 iacta  = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < MISSILIA_MAXIMA && iacta < quot; k++)
    {
        Missile* v = &m->volantia[k];

        si (!v->adest)
        {
            _missile_parare(v, forma, iacta, x, y, z, y_solum, ad_x,
                ad_z);
            v->lusor     = lusor;
            v->ex_turri  = ex_turri;
            iacta++;
        }
    }
    si (iacta)
    {
        _nuntiare(m, MISSILIA_EVENTUS_IACTUM, x, y, z, ex_turri ? 0.0f
            : 1.0f);
    }
    redde iacta > ZEPHYRUM;
}

b32
missilia_iacere (
                Missilia* m,
    constans IactusForma* forma,
                     i32  lusor,
                     f32  x,
                     f32  y,
                     f32  z,
                     f32  y_solum,
                     f32  ad_x,
                     f32  ad_z)
{
    redde _iacere(m, forma, lusor, FALSUM, x, y, z, y_solum, ad_x,
        ad_z);
}

interior vacuum
_turrim_gradi (
          Missilia* m,
    MissiliaTurris* t,
    constans Pugna* p,
               f32  dt)
{
    i32 meta;
    f32 ad_x;
    f32 ad_z;
    f32 l;

    t->tempus  += dt;
    t->iecit   += dt;
    t->mora    = t->mora > dt ? t->mora - dt : 0.0f;
    si (t->tempus >= MISSILIA_VITA_TURRIS)
    {
        t->adest = FALSUM;
        _nuntiare(m, MISSILIA_EVENTUS_MARCESCIT, t->x, t->y, t->z,
            0.0f);
        redde;
    }
    si (   t->mora > 0.0f || t->tempus < MISSILIA_CRESCIT
        || t->tempus > MISSILIA_VITA_TURRIS - MISSILIA_MARCET)
    {
        redde;
    }
    meta = missilia_hostem_quaerere(p, t->x, t->y, t->z,
        t->forma.campi[IACTUS_PORTATA], ZEPHYRUM);
    si (meta == PUGNA_NEMO)
    {
        redde;
    }
    ad_x  = p->creaturae[meta].x - t->x;
    ad_z  = p->creaturae[meta].z - t->z;
    l     = _longitudo(ad_x, ad_z);
    si (l > 0.01f)
    {
        t->ante_x = ad_x / l;
        t->ante_z = ad_z / l;
    }
    si (_iacere(m, &t->forma, t->lusor, VERUM, t->x, t->y
        + TURRIS_MANUS, t->z, p->creaturae[meta].y, ad_x, ad_z))
    {
        t->mora = MISSILIA_MORA_TURRIS
            / (t->forma.campi[IACTUS_VIGOR] > 0.1f
            ? t->forma.campi[IACTUS_VIGOR] : 1.0f);
        t->iecit  = 0.0f;
    }
}


/* ==================================================
 * Gradus
 * ================================================== */

interior vacuum
_finire (
            Missilia* m,
      constans Pugna* p,
             Missile* v)
{
    v->adest = FALSUM;
    si (v->forma.campi[IACTUS_GERMEN] > 0.0f)
    {
        _turrim_gignere(m, p, v);
    }
    si (   v->forma.campi[IACTUS_REDITUS] > 0.0f && !v->ex_turri
        && v->lusor < p->athletarum)
    {
        v->adest   = VERUM;
        v->redit   = VERUM;
        v->tempus  = 0.0f;
    }
}

/* sine gravitate, ad manum lusoris */
interior vacuum
_redire (
               Missilia* m,
                  Pugna* p,
    constans PugnaMores* mores,
                Missile* v,
                    f32  dt)
{
    constans PugnaAthleta* a     = &p->athletae[v->lusor];
                      f32  ad_x  = a->x - v->x;
                      f32  ad_y  = a->y + MISSILIA_MANUS - v->y;
                      f32  ad_z  = a->z - v->z;
                      f32  l     = _longitudo(ad_x, ad_z);
                      f32  iter  = v->forma.campi[IACTUS_CELERITAS];
                      f32  radius;
                      f32  vult_x;
                      f32  vult_z;
                      i32  tacta;
                      i32  k;

    v->prior_x  = v->x;
    v->prior_y  = v->y;
    v->prior_z  = v->z;
    v->tempus   += dt;
    si (l < REDITUS_SPATIUM)
    {
        v->adest  = FALSUM;
        k         = m->eventuum;
        _nuntiare(m, MISSILIA_EVENTUS_RECIPITUR, v->x, v->y, v->z,
            0.0f);
        si (m->eventuum > k)
        {
            m->eventus[k].lusor = v->lusor;
        }
        redde;
    }
    v->vx   = ad_x / l * iter;
    v->vz   = ad_z / l * iter;
    v->vy   = ad_y / l * iter;
    radius  = _minor(v->forma.campi[IACTUS_CORPUS], CORPUS_SOLIDUM);
    vult_x  = v->x + v->vx * dt;
    vult_z  = v->z + v->vz * dt;
    (vacuum)_movere(p, &v->x, &v->y, &v->z, radius, radius * 2.0f,
        v->vx * dt, v->vy * dt, v->vz * dt);
    tacta = _tangere(p, v);
    si (tacta != PUGNA_NEMO)
    {
        _rumpere(m, p, mores, v, tacta);
        v->tacta = p->creaturae[tacta].id;
    }
    si (   v->tempus > REDITUS_TEMPUS
        || _longitudo(v->x - vult_x, v->z - vult_z) > iter * dt * 0.5f)
    {
        v->adest = FALSUM;
    }
}

/* pila nivea: quoque saltu maior */
interior vacuum
_crescere (
    Missile* v)
{
    f32 pars = 1.0f + v->forma.campi[IACTUS_INCREMENTUM];

    si (v->forma.campi[IACTUS_INCREMENTUM] <= 0.0f)
    {
        redde;
    }
    v->crevit++;
    v->forma.campi[IACTUS_CORPUS] = v->forma.campi[IACTUS_CORPUS]
        > CORPUS_SUMMUM ? v->forma.campi[IACTUS_CORPUS]
        : _minor(v->forma.campi[IACTUS_CORPUS] * pars, CORPUS_SUMMUM);
    v->forma.campi[IACTUS_AREA] = v->forma.campi[IACTUS_AREA]
        > AREA_SUMMA ? v->forma.campi[IACTUS_AREA]
        : _minor(v->forma.campi[IACTUS_AREA] * pars, AREA_SUMMA);
}

/* ad hostem alium, aut recta. Saltus superest */
interior vacuum
_resilire (
    constans Pugna* p,
           Missile* v)
{
    i32 meta = missilia_hostem_quaerere(p, v->x, v->y, v->z,
        SALTUS_PORTATA, v->tacta);

    v->saltus--;
    _crescere(v);
    si (meta != PUGNA_NEMO)
    {
        constans PugnaCreatura* c = &p->creaturae[meta];

        _iter_ponere(v, c->x - v->x, c->y + 0.3f * c->scala - v->y,
            c->z - v->z, SALTUS_MINIMUS);
        redde;
    }
    {
        f32 l = _longitudo(v->vx, v->vz);

        l = l > 0.01f ? SALTUS_CAECUS / l : 0.0f;
        _iter_ponere(v, v->vx * l, 0.0f, v->vz * l, SALTUS_MINIMUS);
    }
}

interior vacuum
_missile_gradi (
               Missilia* m,
                  Pugna* p,
    constans PugnaMores* mores,
                Missile* v,
                    f32  dt)
{
    b32 murus_x;
    b32 murus_z;
    b32 solum;
    i32 tacta;

    si (v->redit)
    {
        _redire(m, p, mores, v, dt);
        redde;
    }
    solum  = _volare(p, v, dt, &murus_x, &murus_z);
    tacta  = _tangere(p, v);
    si (v->y < PROFUNDUM || v->tempus > TEMPUS_SUMMUM)
    {
        v->adest = FALSUM;
        redde;
    }
    si (tacta != PUGNA_NEMO || solum)
    {
        _rumpere(m, p, mores, v, tacta);
        si (tacta != PUGNA_NEMO)
        {
            v->tacta = p->creaturae[tacta].id;
        }
        si (v->saltus)
        {
            _resilire(p, v);
            redde;
        }
        _finire(m, p, v);
        redde;
    }
    si (!murus_x && !murus_z)
    {
        redde;
    }
    si (!v->saltus)
    {
        _rumpere(m, p, mores, v, PUGNA_NEMO);
        _finire(m, p, v);
        redde;
    }
    v->saltus--;
    _crescere(v);
    v->vx = murus_x ? -v->vx : v->vx;
    v->vz = murus_z ? -v->vz : v->vz;
    /* paulum tollitur, ne ad pedem muri statim cadat */
    v->vy = v->vy > 2.0f ? v->vy : 2.0f;
    _nuntiare(m, MISSILIA_EVENTUS_RESILIT, v->x, v->y, v->z, 0.0f);
}

vacuum
missilia_gradi (
               Missilia* m,
                  Pugna* pugna,
    constans PugnaMores* mores,
                    f32  dt)
{
    i32 k;

    per (k = ZEPHYRUM; k < MISSILIA_MAXIMA; k++)
    {
        si (m->volantia[k].adest)
        {
            _missile_gradi(m, pugna, mores, &m->volantia[k], dt);
        }
    }
    per (k = ZEPHYRUM; k < MISSILIA_TURRES; k++)
    {
        si (m->turres[k].adest)
        {
            _turrim_gradi(m, &m->turres[k], pugna, dt);
        }
    }
}

i32
missilia_praevidere (
           constans Pugna* pugna,
     constans IactusForma* forma,
                      i32  index,
                      f32  x,
                      f32  y,
                      f32  z,
                      f32  y_solum,
                      f32  ad_x,
                      f32  ad_z,
          MissiliaPunctum* puncta,
                      i32  capacitas,
                      b32* cadit)
{
    Missile v;
        i32 numerus  = ZEPHYRUM;
        b32 finis    = FALSUM;

    *cadit = FALSUM;
    _missile_parare(&v, forma, index, x, y, z, y_solum, ad_x, ad_z);
    dum (!finis && numerus < capacitas)
    {
        b32 murus_x;
        b32 murus_z;

        *cadit = _volare(pugna, &v, PUGNA_DT, &murus_x, &murus_z);
        *cadit = *cadit || murus_x || murus_z;
        finis = *cadit || v.y < PROFUNDUM;
        puncta[numerus].x = v.x;
        puncta[numerus].y = v.y;
        puncta[numerus].z = v.z;
        numerus++;
    }
    redde numerus;
}

interior vacuum
_miscere (
    i32* summa,
    f32  numerus)
{
    i32 bita;
    f32 purus = numerus + 0.0f;
    i32 k;

    memcpy(&bita, &purus, magnitudo(bita));
    per (k = ZEPHYRUM; k < IV; k++)
    {
        *summa = (*summa ^ ((bita >> (k * VIII)) & 0xFFu)) * 16777619u;
    }
}

i32
missilia_signatura (
    constans Missilia* m)
{
    i32 summa = 2166136261u;
    i32 k;

    per (k = ZEPHYRUM; k < MISSILIA_MAXIMA; k++)
    {
        constans Missile* v = &m->volantia[k];

        si (v->adest)
        {
            _miscere(&summa, (f32)k);
            _miscere(&summa, v->x);
            _miscere(&summa, v->y);
            _miscere(&summa, v->z);
            _miscere(&summa, (f32)v->saltus);
        }
    }
    per (k = ZEPHYRUM; k < MISSILIA_TURRES; k++)
    {
        constans MissiliaTurris* t = &m->turres[k];

        si (t->adest)
        {
            _miscere(&summa, (f32)k);
            _miscere(&summa, t->x);
            _miscere(&summa, t->z);
            _miscere(&summa, t->tempus);
        }
    }
    redde summa;
}
