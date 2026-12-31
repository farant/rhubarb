/* oppidum_lumina.c - vide oppidum_lumina.h */

#include "oppidum_lumina.h"
#include "fixus.h"
#include "oppidum_facies.h"
#include "oppidum_rete.h"
#include <string.h>

#define U               OPPIDUM_UNITAS
#define PLENUM               OPPIDUM_LUMINIS_DIRECTIO

/* lucerna a pariete et supra limen */
#define FORAS           OPPIDUM_LUCERNAE_FORAS
#define SURSUM          (U * LVII / XX)     /* 2.85: capita vitat */
#define A_IANUA         U                   /* ad latus eius */
#define SEMI            (U / V)             /* lucernae ipsius */
#define A_FENESTRA      U                   /* medium a medio: et
                                             * valvas vitat */
#define INTER_PUBLICAS  (U * IX)
#define INTER_IANUAS    (U * XIV)           /* viae partim obscurae
                                             * manent */
#define PROPE           (U * V)             /* paries a loco publico */
#define LIBRA           (U * II)            /* limen a loco publico */
#define PASSUS          (U * III / V)       /* secundum parietem */
#define PARIES_MINIMUS  (U * XVII / V)      /* limen ad cornicem */

#define RIVUS_VITRORUM  211u
#define RIVUS_GREGUM    223u

/* facies domus: ab angulo sinistro, foras directa */
nomen structura {
                s32 x;
                s32 z;
                s32 t_x;         /* secundum parietem, PLENUM */
                s32 t_z;
                s32 d_x;
                s32 d_z;
                s32 longitudo;
                s32 limen;
                b32 superior;
    OppidumFenestra fenestrae[OPPIDUM_FENESTRAE_MAXIMAE];
                s32 fenestrarum;
} Facies;

nomen structura {
    constans Oppidum* o;
        OppidumLumen* lumina;
                 s32  numerus;
                 s32  maxima;
} Opus;

interior s32
_radix (
    s32 x,
    s32 z)
{
    redde (s32)fixus_radix((i64)((s64)x * x + (s64)z * z));
}

interior b32
_faciem_legere (
              constans Oppidum* o,
    constans OppidumAedificium* a,
                           b32  superior,
                        Facies* f)
{
    s32 i = superior ? ZEPHYRUM : III;
    s32 j = superior ? I : II;
    s32 m_x;
    s32 m_z;

    f->x          = a->x[i];
    f->z          = a->z[i];
    f->superior   = superior;
    f->limen      = superior ? a->limen_superum : a->limen_inferum;
    f->longitudo  = _radix(a->x[j] - a->x[i], a->z[j] - a->z[i]);
    si (f->longitudo < U)
    {
        redde FALSUM;
    }
    f->t_x  = (a->x[j] - a->x[i]) * PLENUM / f->longitudo;
    f->t_z  = (a->z[j] - a->z[i]) * PLENUM / f->longitudo;
    f->d_x  = f->t_z;
    f->d_z  = -f->t_x;
    m_x     = (a->x[ZEPHYRUM] + a->x[I] + a->x[II] + a->x[III]) / IV;
    m_z     = (a->z[ZEPHYRUM] + a->z[I] + a->z[II] + a->z[III]) / IV;
    si ((s64)(m_x - f->x) * f->d_x + (s64)(m_z - f->z) * f->d_z > 0)
    {
        f->d_x = -f->d_x;
        f->d_z = -f->d_z;
    }
    f->fenestrarum = oppidum_fenestras_legere(o, a, superior,
        f->fenestrae);
    redde VERUM;
}

/* punctum intra vestigium, aut intra 'margo' extra id */
interior b32
_in_vestigio (
    constans s32* x,
    constans s32* z,
             s32  p_x,
             s32  p_z,
             s32  margo)
{
    s32 plus   = ZEPHYRUM;
    s32 minus  = ZEPHYRUM;
    s32 k;

    per (k = ZEPHYRUM; k < IV; k++)
    {
        s32 j    = (k + I) & III;
        s32 e_x  = x[j] - x[k];
        s32 e_z  = z[j] - z[k];
        s32 via  = _radix(e_x, e_z);
        s64 s    = (s64)e_x * (p_z - z[k]) - (s64)e_z * (p_x - x[k]);

        plus   += s >= -(s64)margo * via ? I : ZEPHYRUM;
        minus  += s <= (s64)margo * via ? I : ZEPHYRUM;
    }
    redde plus == IV || minus == IV;
}

interior b32
_in_aedificio (
    constans Oppidum* o,
                 s32  x,
                 s32  z,
                 s32  margo)
{
    s32 k;

    per (k = ZEPHYRUM; k < o->aedificiorum; k++)
    {
        si (   o->aedificia[k].genus != OPPIDUM_SPECULA
            && _in_vestigio(o->aedificia[k].x, o->aedificia[k].z, x, z,
            margo))
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* lucernam ad 't' partes ab angulo sinistro ponere, si locus vacat */
interior b32
_lucernam_ponere (
                         Opus* w,
    constans OppidumAedificium* a,
               constans Facies* f,
                           s32  t,
                           s32  inter)
{
    OppidumLumen l;
             s32 k;

    l.genus  = OPPIDUM_LUMEN_LUCERNA;
    l.locus  = -I;
    l.x      = f->x + (t * f->t_x + FORAS * f->d_x) / PLENUM;
    l.y      = f->limen + SURSUM;
    l.z      = f->z + (t * f->t_z + FORAS * f->d_z) / PLENUM;
    l.d_x    = f->d_x;
    l.d_z    = f->d_z;
    si (   w->numerus >= w->maxima || t < SEMI
        || t > f->longitudo - SEMI
        || a->cornix - f->limen < PARIES_MINIMUS
        || _in_aedificio(w->o, l.x, l.z, SEMI)
        || oppidum_sub_arcu(w->o, l.x, l.z, SEMI, l.y - U / II, l.y
               + U / II))
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < w->numerus; k++)
    {
        constans OppidumLumen* q = &w->lumina[k];
                          s64  x = q->x - l.x;
                          s64  y = q->y - l.y;
                          s64  z = q->z - l.z;

        si (x * x + y * y + z * z < (s64)inter * inter)
        {
            redde FALSUM;
        }
    }
    per (k = ZEPHYRUM; k < f->fenestrarum; k++)
    {
        constans OppidumFenestra* q = &f->fenestrae[k];
                             s32  s = fixus_duc(f->longitudo, q->pars);

        si (   t > s - A_FENESTRA && t < s + A_FENESTRA && q->imum < l.y
                + U / II
            && q->imum + q->altitudo > l.y - U / II)
        {
            redde FALSUM;
        }
    }
    per (k = ZEPHYRUM; k < w->o->occupatorum; k++)
    {
        constans OppidumOccupatum* q = &w->o->occupata[k];

        si (   q->aedificium >= ZEPHYRUM
            && &w->o->aedificia[q->aedificium] == a
            && !q->superior == !f->superior && t > q->t0 - SEMI
            && t < q->t1 + SEMI && SURSUM - U / II < q->altitudo)
        {
            redde FALSUM;
        }
    }
    w->lumina[w->numerus++] = l;
    redde VERUM;
}

/* ignes et lucerna tabernae: partes locorum iam positae */
interior vacuum
_munia_legere (
                     Opus* w,
    constans OppidumMunia* m)
{
    s32 k;

    per (k = ZEPHYRUM; m && k < m->rerum && w->numerus < w->maxima; k++)
    {
        constans OppidumMuniaRes* r = &m->res[k];
                    OppidumLumen* l = &w->lumina[w->numerus];
                             s32  ante;
                             s32  supra;

        commutatio (r->positura.genus)
        {
            casus MUNIA_PARS_LUCERNA:
                l->genus  = OPPIDUM_LUMEN_TABERNAE;
                ante      = U / V;
                supra     = U * IX / IV;
                frange;
            casus MUNIA_PARS_FURNUS:
                /* ante os, ne latera lucem claudant */
                l->genus  = OPPIDUM_LUMEN_FURNUS;
                ante      = U * XI / XX;
                supra     = U * XIII / X;
                frange;
            casus MUNIA_PARS_FORNAX:
                l->genus  = OPPIDUM_LUMEN_FORNAX;
                ante      = U * XI / XX;
                supra     = U * XIII / X;
                frange;
            ordinarius:
                perge;
        }
        ante      -= r->positura.d;
        l->locus  = r->locus;
        l->d_x    = r->d_x * PLENUM / MUNIA_DIRECTIO;
        l->d_z    = r->d_z * PLENUM / MUNIA_DIRECTIO;
        l->x      = r->x + ante * l->d_x / PLENUM;
        l->y      = r->y + supra;
        l->z      = r->z + ante * l->d_z / PLENUM;
        w->numerus++;
    }
}

/* in pariete domus loco publico proximo qui vacat */
interior b32
_prope_ponere (
    Opus* w,
     s32  x,
     s32  y,
     s32  z)
{
    b32 tentata[OPPIDUM_AEDIFICIA_MAXIMA][II];
    s32 vices;
    s32 k;
    s32 j;

    memset(tentata, ZEPHYRUM, magnitudo(tentata));
    per (vices = ZEPHYRUM; vices < IV; vices++)
    {
        Facies optima;
           s32 domus    = -I;
           s32 latus    = ZEPHYRUM;
           s32 proxima  = PROPE;
           s32 medium   = ZEPHYRUM;

        per (k = ZEPHYRUM; k < w->o->aedificiorum; k++)
        {
            constans OppidumAedificium* a = &w->o->aedificia[k];

            per (j = ZEPHYRUM; j < II && a->genus == OPPIDUM_DOMUS; j++)
            {
                Facies f;
                   s32 t;
                   s32 ante;
                   s32 via;

                si (   tentata[k][j]
                    || !_faciem_legere(w->o, a, j == ZEPHYRUM, &f)
                    || f.limen - y > LIBRA || y - f.limen > LIBRA)
                {
                    perge;
                }
                t = ((x - f.x) * f.t_x + (z - f.z) * f.t_z)
                    / PLENUM;
                ante = ((x - f.x) * f.d_x + (z - f.z) * f.d_z)
                    / PLENUM;
                t     = t < U / II ? U / II : t > f.longitudo - U / II
                    ? f.longitudo - U / II : t;
                via   = _radix(x - f.x - t * f.t_x / PLENUM, z - f.z - t
                    * f.t_z / PLENUM);
                /* locus ante faciem, non post eam */
                si (ante < ZEPHYRUM || via >= proxima)
                {
                    perge;
                }
                optima   = f;
                domus    = k;
                latus    = j;
                proxima  = via;
                medium   = t;
            }
        }
        si (domus < ZEPHYRUM)
        {
            redde FALSUM;
        }
        tentata[domus][latus] = VERUM;
        per (k = ZEPHYRUM; k < X; k++)
        {
            s32 via = ((k + I) / II) * PASSUS;

            si (_lucernam_ponere(w, &w->o->aedificia[domus], &optima,
                medium + (k & I ? via : -via), INTER_PUBLICAS))
            {
                redde VERUM;
            }
        }
    }
    redde FALSUM;
}

/* in latere domus vicinae quod in speculam spectat, prope viam: et
 * viam et scamnum illuminat */
interior vacuum
_speculam_legere (
    Opus* w)
{
    constans OppidumSpecula* q = &w->o->specula;
                        s32  j;

    per (j = ZEPHYRUM; q->adest && j < II; j++)
    {
        constans OppidumAedificium* a = &w->o->aedificia[q->aedificium];
                               s32  i = j ? I : ZEPHYRUM;
                               s32  n = j ? II : III;
                            Facies  f;

        memset(&f, ZEPHYRUM, magnitudo(f));
        f.x          = a->x[i];
        f.z          = a->z[i];
        f.superior   = VERUM;
        f.limen      = a->cornix;
        f.longitudo  = _radix(a->x[n] - a->x[i], a->z[n] - a->z[i]);
        si (f.longitudo < U)
        {
            perge;
        }
        f.t_x  = (a->x[n] - a->x[i]) * PLENUM / f.longitudo;
        f.t_z  = (a->z[n] - a->z[i]) * PLENUM / f.longitudo;
        /* in speculam */
        f.d_x  = j ? -f.t_z : f.t_z;
        f.d_z  = j ? f.t_x : -f.t_x;
        si (_lucernam_ponere(w, &w->o->aedificia[q->vicina[j]], &f,
                f.longitudo / III, INTER_PUBLICAS))
        {
            redde;
        }
    }
}

/* loca quae omnium sunt: portae, puteus, ecclesia, scalarum capita,
 * arcus */
interior vacuum
_publica_legere (
                     Opus* w,
    constans OppidumMunia* m)
{
    constans Oppidum* o = w->o;
                 s32  k;
                 s32  j;

    per (k = ZEPHYRUM; k < o->aedificiorum; k++)
    {
        constans OppidumAedificium* a = &o->aedificia[k];

        si (a->genus != OPPIDUM_PORTA)
        {
            perge;
        }
        per (j = ZEPHYRUM; j < II; j++)
        {
            (vacuum)_prope_ponere(w,
                (a->x[j * II] + a->x[j * II + I]) / II, j == ZEPHYRUM
                    ? a->limen_superum : a->limen_inferum,
                (a->z[j * II] + a->z[j * II + I]) / II);
        }
    }
    per (k = ZEPHYRUM; m && k < m->rerum; k++)
    {
        si (m->res[k].positura.genus == MUNIA_PARS_CAPUT_PUTEI)
        {
            (vacuum)_prope_ponere(w, m->res[k].x, m->res[k].y,
                m->res[k].z);
        }
    }
    per (k = ZEPHYRUM; k < o->taeniarum; k++)
    {
        constans OppidumTaenia* t = &o->taeniae[k];

        per (j = ZEPHYRUM; j < II && t->genus == OPPIDUM_SCALAE
            && t->puncta > ZEPHYRUM; j++)
        {
            s32 i = j == ZEPHYRUM ? ZEPHYRUM : t->puncta - I;

            (vacuum)_prope_ponere(w, (t->a_x[i] + t->b_x[i]) / II,
                t->y[i], (t->a_z[i] + t->b_z[i]) / II);
        }
    }
    per (k = ZEPHYRUM; k < o->arcuum; k++)
    {
        constans OppidumArcus* q = &o->arcus[k];

        (vacuum)_prope_ponere(w,
            (q->x[ZEPHYRUM] + q->x[I] + q->x[II] + q->x[III]) / IV,
            q->via,
            (q->z[ZEPHYRUM] + q->z[I] + q->z[II] + q->z[III]) / IV);
    }
    si (o->area.adest)
    {
        per (k = ZEPHYRUM; k < IV; k++)
        {
            (vacuum)_prope_ponere(w, o->area.x[k], o->area.y,
                o->area.z[k]);
        }
    }
}

s32
oppidum_lumina_legere (
         constans Oppidum* o,
    constans OppidumMunia* m,
             OppidumLumen* lumina,
                      s32  maxima)
{
      Opus w;
    Facies f;
       s32 k;
       s32 j;

    si (!o || !lumina || maxima <= ZEPHYRUM)
    {
        redde ZEPHYRUM;
    }
    w.o        = o;
    w.lumina   = lumina;
    w.numerus  = ZEPHYRUM;
    w.maxima   = maxima;
    _munia_legere(&w, m);
    _publica_legere(&w, m);
    _speculam_legere(&w);
    /* ianuae domuum: solum ubi via longe obscura manet */
    per (k = ZEPHYRUM; k < o->aedificiorum; k++)
    {
        constans OppidumAedificium* a = &o->aedificia[k];

        per (j = ZEPHYRUM; j < II && a->genus == OPPIDUM_DOMUS; j++)
        {
            OppidumIanuaSitus situs;
                          s32 t;

            si (   !_faciem_legere(o, a, j == ZEPHYRUM, &f)
                || !oppidum_ianuam_locare(o, a, f.superior, &situs))
            {
                perge;
            }
            t = fixus_duc(f.longitudo, situs.pars);
            si (!_lucernam_ponere(&w, a, &f, t + A_IANUA, INTER_IANUAS))
            {
                (vacuum)_lucernam_ponere(&w, a, &f, t - A_IANUA,
                    INTER_IANUAS);
            }
        }
    }
    redde w.numerus;
}

s32
oppidum_vitra_legere (
    constans Oppidum* o,
       OppidumVitrum* vitra,
                 s32  maxima)
{
    Facies f;
       s32 numerus = ZEPHYRUM;
       s32 k;
       s32 j;
       s32 i;

    si (!o || !vitra)
    {
        redde ZEPHYRUM;
    }
    per (k = ZEPHYRUM; k < o->aedificiorum; k++)
    {
        constans OppidumAedificium* a = &o->aedificia[k];

        per (j = ZEPHYRUM; j < II && a->genus == OPPIDUM_DOMUS; j++)
        {
            si (!a->caminus || !_faciem_legere(o, a, j == ZEPHYRUM, &f))
            {
                perge;
            }
            per (i = ZEPHYRUM; i < f.fenestrarum && numerus < maxima;
                 i++)
            {
                constans OppidumFenestra* q = &f.fenestrae[i];
                           OppidumVitrum* v = &vitra[numerus];
                                     i32  n = (i32)(j * C + i);

                /* ceterae camerae vacant */
                si (fixus_fortuitum(n, RIVUS_VITRORUM, a->semen)
                    >= FIXUS_UNUM * XIII / XX)
                {
                    perge;
                }
                v->x         = q->x;
                v->z         = q->z;
                v->imum      = q->imum;
                v->altitudo  = q->altitudo;
                v->d_x       = f.d_x;
                v->d_z       = f.d_z;
                v->grex      = fixus_duc(OPPIDUM_VITRORUM_GREGES,
                    fixus_fortuitum(n, RIVUS_GREGUM, a->semen));
                numerus++;
            }
        }
    }
    redde numerus;
}

b32
oppidum_vitrum_lucet (
    s32 grex,
    s32 minuta)
{
    /* cubitum itur inter 20:30 et 23:30; grex primus lucubrat */
    s32 finis = 1230 + grex * XII;

    minuta %= 1440;
    minuta += minuta < ZEPHYRUM ? 1440 : ZEPHYRUM;
    si (grex == ZEPHYRUM)
    {
        redde minuta >= 720 || minuta < 90;
    }
    /* quartus quisque ante lucem surgit */
    redde (minuta >= 720 && minuta < finis)
        || (grex % IV == I && minuta >= 270 + grex * III && minuta
               < 720);
}

s32
oppidum_vitrorum_mora (
    s32 grex)
{
    /* ordo alius ac cubitus: * VII per XVI omnes attingit */
    redde (grex * VII % OPPIDUM_VITRORUM_GREGES) * FIXUS_UNUM
        / OPPIDUM_VITRORUM_GREGES;
}
