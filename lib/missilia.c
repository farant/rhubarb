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
/* sagittae */
#define LAXUM            0.7f     /* in plano petita: parvas quoque */
#define VOLATUS_ALTUM    0.7f
#define DESCENSUS_CELERITAS  5.0f
#define SALTUS_ITER      6.0f     /* a muro: spatium additum */
#define FRAGMENTI_LATUS  0.45f
#define QUAESITIO        8.0f
#define CAPTARUM_SPATIUM 0.45f
#define PORTANS_CELERITAS    0.6f
#define PLUVIAE_ALTITUDO     7.0f
#define PLUVIAE_CELERITAS    22.0f
#define SCINTILLAE_CELERITAS 14.0f
#define SCINTILLAE_ITER      3.2f

/* ubi guttae cadant, circa finem sagittae */
hic_manens constans f32 PLUVIAE_LOCI[VIII][II] = {
    { 0.0f, 0.0f }, { 1.1f, 0.4f }, { -0.7f, 0.9f }, { -0.9f, -0.8f },
    { 0.6f, -1.2f }, { 1.7f, -0.7f }, { 0.4f, 1.7f }, { -1.8f, 0.1f }
};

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
    e            = &m->eventus[m->eventuum++];
    e->genus     = genus;
    e->x         = x;
    e->y         = y;
    e->z         = z;
    e->vis       = vis;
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

interior b32
_iam_tacta (
    constans Missile* v,
                 i32  id)
{
    i32 k;

    per (k = ZEPHYRUM; k < v->tactarum; k++)
    {
        si (v->tactae[k] == id)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* plena: vetustissima cedit */
interior vacuum
_tactam_notare (
    Missile* v,
        i32  id)
{
    si (v->tactarum >= MISSILIA_TACTAE)
    {
        memmove(v->tactae, v->tactae + I, (MISSILIA_TACTAE - I)
            * magnitudo(v->tactae[ZEPHYRUM]));
        v->tactarum--;
    }
    v->tactae[v->tactarum++] = id;
}

/* omnes in area; @tacta certe */
interior vacuum
_rumpere (
               Missilia* m,
                  Pugna* p,
    constans PugnaMores* mores,
                Missile* v,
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
            || !_via_patet(p, v->x, v->y, v->z, c)
            || _iam_tacta(v, c->id)))
        {
            perge;
        }
        si (v->forma.campi[IACTUS_RECTA] > 0.0f)
        {
            _tactam_notare(v, c->id);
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
 * Sagittae: recta volant (IACTUS_RECTA)
 * ================================================== */

interior f32
_altitudo_soli (
    constans Pugna* p,
               f32  x,
               f32  z,
               f32  y)
{
    f32 solum = 0.0f;

    si (   p->terra
        && !p->terra->solum(p->terra->contextus, x, z, &solum))
    {
        redde y;
    }
    redde solum < PROFUNDUM ? y : solum;
}

/* @ad_x, @ad_y, @ad_z: directio, longitudo I */
interior vacuum
_sagittam_parare (
                 Missile* v,
    constans IactusForma* forma,
                     f32  x,
                     f32  y,
                     f32  z,
                     f32  ad_x,
                     f32  ad_y,
                     f32  ad_z)
{
    f32 celeritas = forma->campi[IACTUS_CELERITAS];

    memset(v, ZEPHYRUM, magnitudo(*v));
    v->adest    = VERUM;
    v->forma    = *forma;
    v->x        = x;
    v->y        = y;
    v->z        = z;
    v->prior_x  = x;
    v->prior_y  = y;
    v->prior_z  = z;
    v->vx       = ad_x * celeritas;
    v->vy       = ad_y * celeritas;
    v->vz       = ad_z * celeritas;
    v->saltus   = iactus_numerus(forma, IACTUS_SALTUS);
    v->transit  = iactus_numerus(forma, IACTUS_PENETRAT);
    v->iter     = forma->campi[IACTUS_PORTATA];
}

/* directio et locus rei @index: vicinae iuxta aut diductae */
interior vacuum
_sagittam_dirigere (
                 Missile* v,
    constans IactusForma* forma,
                     i32  index,
                     f32  x,
                     f32  y,
                     f32  z,
                     f32  ad_x,
                     f32  ad_y,
                     f32  ad_z)
{
    f32 spatium  = forma->campi[IACTUS_PARALLELA];
    f32 l        = _longitudo(ad_x, ad_z);

    si (spatium > 0.0f && l > 0.001f)
    {
        f32 latus = ((f32)index - ((f32)iactus_numerus(forma,
            IACTUS_QUOT) - 1.0f) * 0.5f) * spatium / l;

        x -= ad_z * latus;
        z += ad_x * latus;
    }
    alioquin si (l > 0.001f)
    {
        iactus_directio(forma, index, &ad_x, &ad_z);
    }
    _sagittam_parare(v, forma, x, y, z, ad_x, ad_y, ad_z);
}

/* sedes libera; sagitta quae muro ornatui haeret cedit */
interior b32
_vacat (
    constans Missile* v)
{
    redde !v->adest || (v->fixa > 0.0f && !v->captarum);
}

/* sagitta ex alia nata. NIHIL: nulla sedes */
interior Missile*
_sagittam_gignere (
                Missilia* m,
        constans Missile* mater,
    constans IactusForma* forma,
                     f32  x,
                     f32  y,
                     f32  z,
                     f32  ad_x,
                     f32  ad_y,
                     f32  ad_z)
{
    i32 k;

    per (k = ZEPHYRUM; k < MISSILIA_MAXIMA; k++)
    {
        Missile* v = &m->volantia[k];

        si (v != mater && _vacat(v))
        {
            i32 lusor = mater->lusor;
            f32 laxum = mater->laxum;

            _sagittam_parare(v, forma, x, y, z, ad_x, ad_y, ad_z);
            v->lusor = lusor;
            v->laxum = laxum;
            redde v;
        }
    }
    redde NIHIL;
}

interior IactusForma
_forma_filiae (
    constans IactusForma* forma)
{
    IactusForma f = *forma;

    f.campi[IACTUS_PLUVIA]      = 0.0f;
    f.campi[IACTUS_SCINTILLAE]  = 0.0f;
    f.campi[IACTUS_SALTUS]      = 0.0f;
    f.campi[IACTUS_FRAGMENTA]   = 0.0f;
    f.campi[IACTUS_PENETRAT]    = 0.0f;
    f.campi[IACTUS_TRAHIT]      = 0.0f;
    f.campi[IACTUS_QUAERIT]     = 0.0f;
    f.campi[IACTUS_DAMNUM]      = 1.0f;
    redde f;
}

/* desuper, una post alteram */
interior vacuum
_pluere (
            Missilia* m,
      constans Pugna* p,
    constans Missile* v)
{
    IactusForma f     = _forma_filiae(&v->forma);
            i32 quot  = iactus_numerus(&v->forma, IACTUS_PLUVIA);
            i32 k;

    f.campi[IACTUS_CELERITAS]           = PLUVIAE_CELERITAS;
    f.campi[IACTUS_PORTATA]             = PLUVIAE_ALTITUDO * 2.0f;
    f.campi[IACTUS_VESTIGIUM_FRIGORIS]  = 0.0f;
    f.campi[IACTUS_VESTIGIUM_IGNIS]     = 0.0f;
    per (k = ZEPHYRUM; k < quot; k++)
    {
            f32  x = v->x + PLUVIAE_LOCI[k % VIII][ZEPHYRUM];
            f32  z = v->z + PLUVIAE_LOCI[k % VIII][I];
        Missile* gutta = _sagittam_gignere(m, v, &f, x,
            _altitudo_soli(p, x, z, v->y) + PLUVIAE_ALTITUDO, z, 0.0f,
            -1.0f, 0.0f);

        si (gutta)
        {
            gutta->mora = 0.12f + 0.06f * (f32)k;
        }
    }
}

/* anulus sagittarum brevium */
interior vacuum
_scintillare (
            Missilia* m,
    constans Missile* v)
{
    IactusForma f      = _forma_filiae(&v->forma);
            i32 quot   = iactus_numerus(&v->forma, IACTUS_SCINTILLAE);
            f32 l      = _longitudo(v->vx, v->vz);
            f32 retro  = l > 0.01f ? 0.3f / l : 0.0f;
            i32 k;

    f.campi[IACTUS_CELERITAS]  = SCINTILLAE_CELERITAS;
    f.campi[IACTUS_PORTATA]    = SCINTILLAE_ITER;
    f.campi[IACTUS_QUOT]       = (f32)quot;
    f.campi[IACTUS_ORBIS]      = 1.0f;
    per (k = ZEPHYRUM; k < quot; k++)
    {
        f32 ad_x = 0.92387953f;     /* octava dimidia: nulla recta in
                                   * murum */
            f32  ad_z = 0.38268343f;
        Missile* filia;

        iactus_directio(&f, k, &ad_x, &ad_z);
        filia = _sagittam_gignere(m, v, &f, v->x - v->vx * retro, v->y,
            v->z - v->vz * retro, ad_x, 0.0f, ad_z);
        si (filia)
        {
            /* aliter omnes in creatura modo tacta perirent */
            filia->tactarum = v->tactarum;
            memcpy(filia->tactae, v->tactae, magnitudo(v->tactae));
        }
    }
}

/* ad hostem propinquum ante se */
interior vacuum
_flectere (
    constans Pugna* p,
           Missile* v,
               f32  dt)
{
    f32 celeritas = (f32)sqrt((f64)(v->vx * v->vx + v->vy * v->vy
        + v->vz * v->vz));
    f32 minima   = QUAESITIO;
    f32 pars     = v->forma.campi[IACTUS_QUAERIT] * dt;
    i32 proxima  = PUGNA_NEMO;
    f32 d[III];
    f32 l;
    i32 k;

    si (celeritas < 0.01f)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
        constans PugnaCreatura* c     = &p->creaturae[k];
                           f32  ad_x  = c->x - v->x;
                           f32  ad_z  = c->z - v->z;

        l = _longitudo(ad_x, ad_z);
        si (   l < minima && l > 0.01f && _viva(c) && !c->dormit
            && (c->genus == PUGNA_LIMAX || c->irata || c->aliena)
            && !_iam_tacta(v, c->id)
            && ad_x * v->vx + ad_z * v->vz > 0.0f
            && _via_patet(p, v->x, v->y, v->z, c))
        {
            minima   = l;
            proxima  = k;
        }
    }
    si (proxima == PUGNA_NEMO)
    {
        redde;
    }
    {
        constans PugnaCreatura* c = &p->creaturae[proxima];

        d[ZEPHYRUM]  = c->x - v->x;
        d[I]         = v->laxum > 0.0f ? 0.0f
            : c->y + 0.5f * c->scala - v->y;
        d[II]        = c->z - v->z;
    }
    l = (f32)sqrt((f64)(d[ZEPHYRUM] * d[ZEPHYRUM] + d[I] * d[I]
        + d[II] * d[II]));
    d[ZEPHYRUM]  = v->vx / celeritas + d[ZEPHYRUM] / l * pars;
    d[I]         = v->vy / celeritas + d[I] / l * pars;
    d[II]        = v->vz / celeritas + d[II] / l * pars;
    l = (f32)sqrt((f64)(d[ZEPHYRUM] * d[ZEPHYRUM] + d[I] * d[I]
        + d[II] * d[II]));
    si (l > 0.01f)
    {
        v->vx = d[ZEPHYRUM] / l * celeritas;
        v->vy = d[I] / l * celeritas;
        v->vz = d[II] / l * celeritas;
    }
}

/* gradus sine hostibus; ut _volare */
interior b32
_recta_volare (
    constans Pugna* p,
           Missile* v,
               f32  dt,
               b32* murus_x,
               b32* murus_z)
{
    f32 celeritas = (f32)sqrt((f64)(v->vx * v->vx + v->vy * v->vy
        + v->vz * v->vz));
    f32 radius   = _minor(v->forma.campi[IACTUS_CORPUS],
        CORPUS_SOLIDUM);
    f32 pars     = celeritas * dt > v->iter ? v->iter / celeritas : dt;
    f32 motus_x  = v->vx * pars;
    f32 motus_y  = v->vy * pars;
    f32 motus_z  = v->vz * pars;
    f32 d_x;
    f32 d_z;
    b32 solum;

    v->prior_x  = v->x;
    v->prior_y  = v->y;
    v->prior_z  = v->z;
    v->tempus   += dt;
    v->iter     -= celeritas * pars;
    si (v->laxum > 0.0f && v->vy == 0.0f)
    {
        /* e loco alto ad pectora hostium descendit */
        f32 altum = v->y - _altitudo_soli(p, v->x, v->z, v->y
            - VOLATUS_ALTUM) - VOLATUS_ALTUM;

        motus_y = altum > 0.0f ? -_minor(altum, DESCENSUS_CELERITAS
            * dt) : 0.0f;
    }
    solum = _movere(p, &v->x, &v->y, &v->z, radius, radius * 2.0f,
        motus_x, motus_y, motus_z);
    d_x       = v->x - v->prior_x - motus_x;
    d_z       = v->z - v->prior_z - motus_z;
    *murus_x  = d_x > TOLERANTIA || d_x < -TOLERANTIA;
    *murus_z  = d_z > TOLERANTIA || d_z < -TOLERANTIA;
    redde solum && motus_y < 0.0f;
}

/* prima in via huius gradus; semel quaeque */
interior i32
_in_via_tangere (
      constans Pugna* p,
    constans Missile* v)
{
    f32 iter_x  = v->x - v->prior_x;
    f32 iter_z  = v->z - v->prior_z;
    f32 iter_2  = iter_x * iter_x + iter_z * iter_z;
    f32 corpus  = v->forma.campi[IACTUS_CORPUS];
    f32 imum    = _minor(v->y, v->prior_y) - v->laxum;
    f32 summum   = (v->y > v->prior_y ? v->y : v->prior_y)
        + corpus * 2.0f;
    f32 minima  = 2.0f;
    i32 prima   = PUGNA_NEMO;
    i32 k;

    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
        constans PugnaCreatura* c     = &p->creaturae[k];
                           f32  altum = c->scala * (c->aliena
                               ? INGENTIS : 1.0f);
                           f32 t     = 0.0f;

        si (   !_viva(c) || _iam_tacta(v, c->id)
            || imum > c->y + altum || summum < c->y)
        {
            perge;
        }
        si (iter_2 > 0.000001f)
        {
            t = ((c->x - v->prior_x) * iter_x
                + (c->z - v->prior_z) * iter_z) / iter_2;
            t = t < 0.0f ? 0.0f : _minor(t, 1.0f);
        }
        si (   t < minima && _longitudo(v->prior_x + iter_x * t - c->x,
            v->prior_z + iter_z * t - c->z) < corpus + 0.5f * c->scala)
        {
            minima  = t;
            prima   = k;
        }
    }
    redde prima;
}

interior PugnaCreatura*
_creaturam_invenire (
    Pugna* p,
      i32  id)
{
    i32 k;

    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
        si (p->creaturae[k].id == id && _viva(&p->creaturae[k]))
        {
            redde &p->creaturae[k];
        }
    }
    redde NIHIL;
}

/* portatae sagittam sequuntur et nihil agunt; mortuae cadunt */
interior vacuum
_captas_tenere (
      Pugna* p,
    Missile* v)
{
    f32 l       = _longitudo(v->vx, v->vz);
    i32 manent  = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < v->captarum; k++)
    {
        PugnaCreatura* c      = _creaturam_invenire(p, v->captae[k]);
                  f32  retro  = CAPTARUM_SPATIUM * (f32)k;

        si (!c)
        {
            perge;
        }
        retro = l > 0.01f ? retro / l : 0.0f;
        (vacuum)pugna_corpus_movere(p, &c->x, &c->y, &c->z,
            0.4f * c->scala, 0.8f * c->scala, v->x - v->vx * retro
            - c->x, 0.0f, v->z - v->vz * retro - c->z);
        c->vx                = 0.0f;
        c->vz                = 0.0f;
        c->motus             = PUGNA_DOLET;
        c->tempus            = 0.0f;
        v->captae[manent++]  = v->captae[k];
    }
    v->captarum = manent;
}

/* @haeret: in muro aut solo manet */
interior vacuum
_sagittam_finire (
               Missilia* m,
                  Pugna* p,
    constans PugnaMores* mores,
                Missile* v,
                    b32  haeret)
{
    f32 figit  = v->forma.campi[IACTUS_FIGIT];
    f32 l      = _longitudo(v->vx, v->vz);
    i32 k;

    _scintillare(m, v);
    _pluere(m, p, v);
    v->iter = 0.0f;
    si (!haeret)
    {
        v->adest = FALSUM;
        redde;
    }
    si (figit <= 0.0f || !v->captarum)
    {
        v->captarum  = ZEPHYRUM;
        v->fixa      = MISSILIA_HAERET;
        redde;
    }
    v->fixa  = figit;
    l        = l > 0.01f ? l : 1.0f;
    per (k = ZEPHYRUM; k < v->captarum; k++)
    {
        PugnaCreatura* c = _creaturam_invenire(p, v->captae[k]);

        si (c)
        {
            (vacuum)pugna_creaturam_percutere(p, mores, (i32)(c
                - p->creaturae), I, v->vx / l, v->vz / l, 0.0f);
        }
    }
    _nuntiare(m, MISSILIA_EVENTUS_FIGITUR, v->x, v->y, v->z,
        (f32)v->captarum);
}

/* iter novum @vx, @vy, @vz; fragmenta utrimque nascuntur. @tacta: id
 * creaturae quae eam repulit (iterum non feritur) aut 0 */
interior vacuum
_sagittam_repellere (
    Missilia* m,
     Missile* v,
         f32  vx,
         f32  vy,
         f32  vz,
         i32  tacta)
{
            i32 quot = iactus_numerus(&v->forma, IACTUS_FRAGMENTA);
            f32 l;
    IactusForma f;
            i32 k;

    v->saltus--;
    v->captarum  = ZEPHYRUM;
    v->tactarum  = ZEPHYRUM;
    v->transit   = iactus_numerus(&v->forma, IACTUS_PENETRAT);
    v->iter      += SALTUS_ITER;
    v->vx        = vx;
    v->vy        = vy;
    v->vz        = vz;
    si (tacta)
    {
        _tactam_notare(v, tacta);
    }
    _nuntiare(m, MISSILIA_EVENTUS_RESILIT, v->x, v->y, v->z, 0.0f);
    f = v->forma;
    f.campi[IACTUS_DAMNUM] = 1.0f;
    f.campi[IACTUS_PORTATA] = v->iter;
    f.campi[IACTUS_SALTUS] = (f32)v->saltus;
    l = (f32)sqrt((f64)(v->vx * v->vx + v->vy * v->vy + v->vz * v->vz));
    per (k = ZEPHYRUM; k < quot && l > 0.01f; k++)
    {
        f32 latus = FRAGMENTI_LATUS * (f32)(k / II + I) * (k % II
            ? -1.0f : 1.0f);
        f32 ratio  = 1.0f / (f32)sqrt((f64)(1.0f + latus * latus));

        Missile* filia = _sagittam_gignere(m, v, &f, v->x, v->y, v->z,
            (v->vx - v->vz * latus) * ratio / l, v->vy / l,
            (v->vz + v->vx * latus) * ratio / l);

        si (filia && tacta)
        {
            _tactam_notare(filia, tacta);
        }
    }
}

/* ab hoste ad proximum alium; si nullus est, retro */
interior vacuum
_ab_hoste_repellere (
          Missilia* m,
    constans Pugna* p,
           Missile* v,
               i32  id)
{
    f32 celeritas = (f32)sqrt((f64)(v->vx * v->vx + v->vy * v->vy
        + v->vz * v->vz));
    f32 ad_x = -v->vx;
    f32 ad_y = 0.0f;
    f32 ad_z = -v->vz;
    i32 meta  = missilia_hostem_quaerere(p, v->x, v->y, v->z, v->iter
        + SALTUS_ITER, id);
    f32 l;

    si (meta != PUGNA_NEMO)
    {
        constans PugnaCreatura* c = &p->creaturae[meta];

        ad_x = c->x - v->x;
        ad_y = c->y + 0.5f * c->scala - v->y;
        ad_z = c->z - v->z;
    }
    l = (f32)sqrt((f64)(ad_x * ad_x + ad_y * ad_y + ad_z * ad_z));
    l = l > 0.01f ? celeritas / l : 0.0f;
    _sagittam_repellere(m, v, ad_x * l, ad_y * l, ad_z * l, id);
    /* iter huius gradus in hoste finitur */
    v->prior_x = v->x;
    v->prior_y = v->y;
    v->prior_z = v->z;
}

/* VERUM: sagitta pergit */
interior b32
_sagitta_percutit (
               Missilia* m,
                  Pugna* p,
    constans PugnaMores* mores,
                Missile* v,
                    i32  tacta)
{
    b32 aliena  = p->creaturae[tacta].aliena;
    i32 id      = p->creaturae[tacta].id;

    _rumpere(m, p, mores, v, tacta);
    si (!v->transit && v->saltus && !v->captarum)
    {
        _ab_hoste_repellere(m, p, v, id);
        redde VERUM;
    }
    si (!v->transit)
    {
        redde v->captarum > ZEPHYRUM;
    }
    v->transit--;
    si (   v->forma.campi[IACTUS_TRAHIT] > 0.0f && !aliena
        && v->captarum < MISSILIA_CAPTAE
        && _viva(&p->creaturae[tacta]))
    {
        si (!v->captarum)
        {
            v->vx *= PORTANS_CELERITAS;
            v->vy *= PORTANS_CELERITAS;
            v->vz *= PORTANS_CELERITAS;
        }
        v->captae[v->captarum++] = p->creaturae[tacta].id;
    }
    redde VERUM;
}

interior vacuum
_sagittam_gradi (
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

    si (v->mora > 0.0f)
    {
        v->mora -= dt;
        redde;
    }
    si (v->fixa > 0.0f)
    {
        v->fixa     -= dt;
        v->prior_x  = v->x;
        v->prior_y  = v->y;
        v->prior_z  = v->z;
        _captas_tenere(p, v);
        v->adest = v->fixa > 0.0f;
        redde;
    }
    si (v->forma.campi[IACTUS_QUAERIT] > 0.0f)
    {
        _flectere(p, v, dt);
    }
    solum = _recta_volare(p, v, dt, &murus_x, &murus_z);
    dum ((tacta = _in_via_tangere(p, v)) != PUGNA_NEMO)
    {
        si (!_sagitta_percutit(m, p, mores, v, tacta))
        {
            _sagittam_finire(m, p, mores, v, FALSUM);
            redde;
        }
    }
    _captas_tenere(p, v);
    si (v->y < PROFUNDUM)
    {
        v->adest = FALSUM;
        redde;
    }
    si (   (murus_x || murus_z) && v->saltus && !(v->captarum
        && v->forma.campi[IACTUS_FIGIT] > 0.0f))
    {
        _sagittam_repellere(m, v, murus_x ? -v->vx : v->vx, v->vy,
            murus_z ? -v->vz : v->vz, ZEPHYRUM);
        redde;
    }
    si (   murus_x || murus_z || solum || v->iter <= 0.001f
        || v->tempus > TEMPUS_SUMMUM)
    {
        _rumpere(m, p, mores, v, PUGNA_NEMO);
        _sagittam_finire(m, p, mores, v, murus_x || murus_z || solum);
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
    sedes->adest   = VERUM;
    sedes->lusor   = v->lusor;
    sedes->forma   = _forma_turris(&v->forma);
    sedes->x       = v->x;
    sedes->y       = y;
    sedes->z       = v->z;
    sedes->ante_z  = 1.0f;
    sedes->iecit   = 10.0f;
    k              = m->eventuum;
    _nuntiare(m, MISSILIA_EVENTUS_GERMINAT, sedes->x, sedes->y,
        sedes->z, 0.0f);
    si (m->eventuum > k)
    {
        m->eventus[k].lusor     = v->lusor;
        m->eventus[k].ex_turri  = v->ex_turri;
    }
}

/* sagitta in plano: directio sola valet */
interior vacuum
_in_plano_parare (
                 Missile* v,
    constans IactusForma* forma,
                     i32  index,
                     f32  x,
                     f32  y,
                     f32  z,
                     f32  ad_x,
                     f32  ad_z)
{
    f32 l = _longitudo(ad_x, ad_z);

    si (l > 0.001f)
    {
        ad_x /= l;
        ad_z /= l;
    }
    alioquin
    {
        ad_x = 1.0f;
        ad_z = 0.0f;
    }
    _sagittam_dirigere(v, forma, index, x, y, z, ad_x, 0.0f, ad_z);
    v->laxum = LAXUM;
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

        si (_vacat(v))
        {
            si (forma->campi[IACTUS_RECTA] > 0.0f)
            {
                _in_plano_parare(v, forma, iacta, x, y, z, ad_x,
                    ad_z);
            }
            alioquin
            {
                _missile_parare(v, forma, iacta, x, y, z, y_solum, ad_x,
                    ad_z);
            }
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

b32
missilia_dirigere (
                Missilia* m,
    constans IactusForma* forma,
                     i32  lusor,
                     f32  x,
                     f32  y,
                     f32  z,
                     f32  ad_x,
                     f32  ad_y,
                     f32  ad_z)
{
    i32 quot   = iactus_numerus(forma, IACTUS_QUOT);
    i32 iacta  = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < MISSILIA_MAXIMA && iacta < quot; k++)
    {
        Missile* v = &m->volantia[k];

        si (_vacat(v))
        {
            _sagittam_dirigere(v, forma, iacta, x, y, z, ad_x, ad_y,
                ad_z);
            v->lusor = lusor;
            iacta++;
        }
    }
    si (iacta)
    {
        _nuntiare(m, MISSILIA_EVENTUS_IACTUM, x, y, z, 1.0f);
    }
    redde iacta > ZEPHYRUM;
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

    si (v->forma.campi[IACTUS_RECTA] > 0.0f)
    {
        _sagittam_gradi(m, p, mores, v, dt);
        redde;
    }
    si (v->redit)
    {
        _redire(m, p, mores, v, dt);
        redde;
    }
    solum = _volare(p, v, dt, &murus_x, &murus_z);
    tacta = _tangere(p, v);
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
    si (forma->campi[IACTUS_RECTA] > 0.0f)
    {
        _in_plano_parare(&v, forma, index, x, y, z, ad_x, ad_z);
        dum (!finis && numerus < capacitas)
        {
            b32 murus_x;
            b32 murus_z;
            b32 solum = _recta_volare(pugna, &v, PUGNA_DT, &murus_x,
                &murus_z);

            finis = murus_x || murus_z || solum || v.iter <= 0.001f;
            puncta[numerus].x = v.x;
            puncta[numerus].y = v.y;
            puncta[numerus].z = v.z;
            numerus++;
        }
        *cadit = VERUM;
        redde numerus;
    }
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
