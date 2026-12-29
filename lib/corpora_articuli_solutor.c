/*
 * corpora_articuli_solutor.c - articuli per subgradus (vide
 * corpora_articuli_solutor_interna.h)
 */

#include "corpora_articuli_solutor_interna.h"
#include "corpora_mobile_interna.h"
#include "corpora_vector_interna.h"

#include <math.h>
#include <string.h>

/* bis frequentia tactuum, sed hac tarditate: articulus errorem intra
 * paucos subgradus corrigit */
#define LENTOR_ARTICULI      2.0f
#define LONGITUDO_MINIMA     1.0e-6f
/* momentum et vis se invicem turbant, ubi ancora a centro distat: bis
 * solvuntur. Semel: ratio molis M ferrumen solveret */
#define ITERATIONES          II
/* extra fines: sic celeriter redit, radiani per secundam */
#define REDITUS_ANGULI       4.0f
/* torsio prope conum plenum definiri non potest */
#define CONUS_DEGENER        0.01f
/* elastrum hac propius ad metam: pervenit */
#define META_LOCI            0.002f
#define META_ANGULI          0.005f
/* corpus extra fines plus quam hoc per gradum redit */
#define REDITUS_MINIMUS      0.0002f
/* impulsor hac parte velocitatis movet */
#define PARS_MOTUS           0.01f
/* finis elastrum et impulsorem simul et onus sustinet */
#define FINIS_FORTIOR        16.0f
/* metra per secundam: ultra has elastrum et impulsor non iuvant,
 * quamvis mundus celeriora sinat */
#define CELERITAS_MAXIMA     1000.0f
#define PI_DUPLEX            3.14159265358979324

/* directio impulsus et quod aequationes durae ei respondent. Ambo SIMUL
 * applicantur: ordo qui molem totius articuli habet sed reactionem
 * expectat cum corporibus inaequalibus divergit */
nomen structura {
    StereometriaVector vis;
    StereometriaVector momentum;
    StereometriaVector reactio;
    StereometriaVector reactio_momenti;
                   f32 moles;
} Ordo;

/* ordines quos regimen addit */
nomen structura {
    constans CorporaArticulusRegimen* mores;
                              Lentor  lentor;     /* elastri */
                                Ordo  ordo;       /* cursus */
                                Ordo  ordo_coni;
                                 f32  cursus;
                                 f32  angulus;
                                 s32  gyri;
                                 f32  conus;
                                 f32  elastrum;   /* impulsus */
                                 f32  impulsor;
                                 f32  imus;
                                 f32  summus;
                                 f32  impulsus_coni;
                                 f32  summa;      /* impulsoris */
                                 f32  excessus;   /* extra fines, initio
                                                     gradus */
                                 b32 linearis;   /* metra */
                                 b32 laxum;      /* INTERVALLUM non
                                                     iam rigidum */
} RegimenSolutum;

structura ArticulusSolutus {
                   Mobile* a;
                   Mobile* b;
                   Mobile  immota[II];      /* laterum non MOBILIUM */
                      i32  ducta[II];       /* immotum versandum est */
                      i32  genus;
       StereometriaVector  ancorae[II];     /* a centro, in corpore */
    StereometriaQuaternio  bases[II];
       StereometriaVector  initium;         /* centrum b - centrum a */
                      f32  longitudo;
    /* geometria situs praesentis, in mundo */
       StereometriaVector  brachium_a;
       StereometriaVector  brachium_b;
       StereometriaVector  error;
       StereometriaVector  error_anguli;
     StereometriaTernaria  moles_vis;
     StereometriaTernaria  moles_momenti;
       StereometriaVector  impulsus;
       StereometriaVector  momentum;
       StereometriaVector  summa;           /* gradus */
       StereometriaVector  summa_momenti;
           RegimenSolutum* regimen;        /* NIHIL plerumque */
};


/* ==================================================
 * MOLES EFFICAX
 * ================================================== */

interior StereometriaTernaria
_inversa_aut_nulla (
    StereometriaTernaria m)
{
    StereometriaTernaria inversa;

    si (!stereometria_ternaria_symmetrica_inversa(m, &inversa))
    {
        memset(&inversa, ZEPHYRUM, magnitudo(inversa));
    }
    redde inversa;
}

/* quantum velocitas loci communis per impulsum @p mutatur */
interior StereometriaVector
_responsum (
    constans ArticulusSolutus* u,
           StereometriaVector  p)
{
    StereometriaVector r = _scalare(p, u->a->moles_inversa
        + u->b->moles_inversa);

    r = _addere(r, _crux(_applicare(&u->a->inversa, _crux(u->brachium_a,
        p)), u->brachium_a));
    redde _addere(r, _crux(_applicare(&u->b->inversa, _crux(
        u->brachium_b, p)), u->brachium_b));
}

/* matrix quae in plano directionum @s, @t inversa est, extra ZEPHYRUM.
 * @rs, @rt: responsa directionum */
interior StereometriaTernaria
_inversa_plana (
    StereometriaVector s,
    StereometriaVector t,
    StereometriaVector rs,
    StereometriaVector rt)
{
    StereometriaTernaria m;
      StereometriaVector p;
      StereometriaVector q;
                     f32 ss  = _productum(s, rs);
                     f32 st  = _productum(s, rt);
                     f32 tt  = _productum(t, rt);
                     f32 d   = ss * tt - st * st;

    memset(&m, ZEPHYRUM, magnitudo(m));
    si (!(d > 0.0f))
    {
        redde m;
    }
    d = 1.0f / d;
    p = _scalare(_subtrahere(_scalare(s, tt), _scalare(t, st)), d);
    q = _scalare(_subtrahere(_scalare(t, ss), _scalare(s, st)), d);
    /* s p^T + t q^T */
    m.e[ZEPHYRUM]  = s.x * p.x + t.x * q.x;
    m.e[I]         = s.y * p.x + t.y * q.x;
    m.e[II]        = s.z * p.x + t.z * q.x;
    m.e[III]       = s.x * p.y + t.x * q.y;
    m.e[IV]        = s.y * p.y + t.y * q.y;
    m.e[V]         = s.z * p.y + t.z * q.y;
    m.e[VI]        = s.x * p.z + t.x * q.z;
    m.e[VII]       = s.y * p.z + t.y * q.z;
    m.e[VIII]      = s.z * p.z + t.z * q.z;
    redde m;
}

interior StereometriaTernaria
_moles_loci (
    constans ArticulusSolutus* u)
{
    StereometriaTernaria m;
      StereometriaVector x = _responsum(u, _vector(1.0f, 0.0f, 0.0f));
      StereometriaVector y = _responsum(u, _vector(0.0f, 1.0f, 0.0f));
      StereometriaVector z = _responsum(u, _vector(0.0f, 0.0f, 1.0f));

    m.e[ZEPHYRUM]  = x.x;
    m.e[I]         = x.y;
    m.e[II]        = x.z;
    m.e[III]       = y.x;
    m.e[IV]        = y.y;
    m.e[V]         = y.z;
    m.e[VI]        = z.x;
    m.e[VII]       = z.y;
    m.e[VIII]      = z.z;
    redde _inversa_aut_nulla(m);
}

interior StereometriaVector
_perpendiculum (
    StereometriaVector v,
    StereometriaVector axis)
{
    redde _secundum(v, axis, -_productum(v, axis));
}


/* ==================================================
 * GEOMETRIA
 * ================================================== */

/* errores, brachia, moles efficaces in situ praesenti. Impulsus in
 * directiones quas articulus nunc tenet reducuntur */
interior vacuum
_geometria (
    ArticulusSolutus* u)
{
     StereometriaTernaria inertiae;
    StereometriaQuaternio basis_a = stereometria_quaternio_multiplicare(
        u->a->versio, u->bases[ZEPHYRUM]);
    StereometriaQuaternio basis_b = stereometria_quaternio_multiplicare(
        u->b->versio, u->bases[I]);
    StereometriaQuaternio q;
       StereometriaVector axis = _vertere(basis_a, _vector(0.0f, 0.0f,
           1.0f));
       StereometriaVector t[II];
       StereometriaVector d;
                      f32 longitudo;
                      i32 i;

    u->brachium_a = _vertere(u->a->versio, u->ancorae[ZEPHYRUM]);
    u->brachium_b = _vertere(u->b->versio, u->ancorae[I]);
    d = _addere(u->initium, _subtrahere(_ex_quadruplici(&u->b->motus),
        _ex_quadruplici(&u->a->motus)));
    d = _addere(d, _subtrahere(u->brachium_b, u->brachium_a));
    per (i = ZEPHYRUM; i < IX; i++)
    {
        inertiae.e[i] = u->a->inversa.e[i] + u->b->inversa.e[i];
    }
    _tangentes_ponere(axis, t);

    si (u->genus == (i32)CORPORA_ARTICULUS_INTERVALLUM)
    {
        longitudo  = (f32)sqrt((f64)_productum(d, d));
        d          = longitudo > LONGITUDO_MINIMA
            ? _scalare(d, 1.0f / longitudo) : _vector(0.0f, 1.0f, 0.0f);
        u->error     = _scalare(d, longitudo - u->longitudo);
        u->impulsus  = _scalare(d, _productum(u->impulsus, d));
        /* t: planum degenerans; una directio sola */
        longitudo = _productum(d, _responsum(u, d));
        longitudo = longitudo > 0.0f ? 1.0f / longitudo : 0.0f;
        u->moles_vis.e[ZEPHYRUM] = d.x * d.x * longitudo;
        u->moles_vis.e[I] = d.y * d.x * longitudo;
        u->moles_vis.e[II] = d.z * d.x * longitudo;
        u->moles_vis.e[III] = d.x * d.y * longitudo;
        u->moles_vis.e[IV] = d.y * d.y * longitudo;
        u->moles_vis.e[V] = d.z * d.y * longitudo;
        u->moles_vis.e[VI] = d.x * d.z * longitudo;
        u->moles_vis.e[VII] = d.y * d.z * longitudo;
        u->moles_vis.e[VIII] = d.z * d.z * longitudo;
    }
    alioquin si (u->genus == (i32)CORPORA_ARTICULUS_SULCUS)
    {
        /* vis in loco b agit: brachium a eo usque extenditur */
        u->brachium_a  = _addere(u->brachium_a, d);
        u->error       = _perpendiculum(d, axis);
        u->impulsus    = _perpendiculum(u->impulsus, axis);
        u->moles_vis   = _inversa_plana(t[ZEPHYRUM], t[I],
            _responsum(u, t[ZEPHYRUM]), _responsum(u, t[I]));
    }
    alioquin
    {
        u->error      = d;
        u->moles_vis  = _moles_loci(u);
    }

    si (u->genus == (i32)CORPORA_ARTICULUS_CARDO)
    {
        u->error_anguli = _crux(axis, _vertere(basis_b, _vector(0.0f,
            0.0f, 1.0f)));
        u->momentum       = _perpendiculum(u->momentum, axis);
        u->moles_momenti  = _inversa_plana(t[ZEPHYRUM], t[I],
            _applicare(&inertiae, t[ZEPHYRUM]), _applicare(&inertiae,
            t[I]));
    }
    alioquin si (   u->genus == (i32)CORPORA_ARTICULUS_FERRUMEN
                 || u->genus == (i32)CORPORA_ARTICULUS_SULCUS)
    {
        /* angulus parvus: bis pars vectorialis, via brevior */
        q = stereometria_quaternio_multiplicare(basis_b,
            stereometria_quaternio_coniugare(basis_a));
        u->error_anguli   = _scalare(_vector(q.x, q.y, q.z),
            q.w < 0.0f ? -2.0f : 2.0f);
        u->moles_momenti  = _inversa_aut_nulla(inertiae);
    }
}

/* -@p et -@m in a, @p et @m in b */
interior vacuum
_impellere (
      ArticulusSolutus* u,
    StereometriaVector  p,
    StereometriaVector  m)
{
    u->a->velocitas = _quadruplicare(_secundum(_ex_quadruplici(
        &u->a->velocitas), p, -u->a->moles_inversa));
    u->a->angularis = _quadruplicare(_subtrahere(_ex_quadruplici(
        &u->a->angularis), _applicare(&u->a->inversa, _addere(m,
        _crux(u->brachium_a, p)))));
    u->b->velocitas = _quadruplicare(_secundum(_ex_quadruplici(
        &u->b->velocitas), p, u->b->moles_inversa));
    u->b->angularis = _quadruplicare(_addere(_ex_quadruplici(
        &u->b->angularis), _applicare(&u->b->inversa, _addere(m,
        _crux(u->brachium_b, p)))));
}

interior vacuum
_momentum_solvere (
    ArticulusSolutus* u,
                 f32  correctio,
                 f32  moles,
                 f32  lenitas)
{
    StereometriaVector v;
    StereometriaVector d;

    v = _subtrahere(_ex_quadruplici(&u->b->angularis),
        _ex_quadruplici(&u->a->angularis));
    d = _scalare(_applicare(&u->moles_momenti, _secundum(v,
        u->error_anguli, correctio)), -moles);
    d            = _secundum(d, u->momentum, -lenitas);
    u->momentum  = _addere(u->momentum, d);
    _impellere(u, _vector(0.0f, 0.0f, 0.0f), d);
}

interior vacuum
_vim_solvere (
    ArticulusSolutus* u,
                 f32  correctio,
                 f32  moles,
                 f32  lenitas)
{
    StereometriaVector v;
    StereometriaVector d;

    v = _subtrahere(_addere(_ex_quadruplici(&u->b->velocitas),
        _crux(_ex_quadruplici(&u->b->angularis), u->brachium_b)),
        _addere(_ex_quadruplici(&u->a->velocitas),
        _crux(_ex_quadruplici(&u->a->angularis), u->brachium_a)));
    d = _scalare(_applicare(&u->moles_vis, _secundum(v, u->error,
        correctio)), -moles);
    d            = _secundum(d, u->impulsus, -lenitas);
    u->impulsus  = _addere(u->impulsus, d);
    _impellere(u, d, _vector(0.0f, 0.0f, 0.0f));
}

/* aequationes durae, iteratae cum angulos et locum simul tenent */
interior vacuum
_rigida_solvere (
    ArticulusSolutus* u,
                 f32  correctio,
                 f32  moles,
                 f32  lenitas)
{
    i32 k;

    si (   u->genus != (i32)CORPORA_ARTICULUS_GLOBUS
        && u->genus != (i32)CORPORA_ARTICULUS_INTERVALLUM)
    {
        per (k = I; k < ITERATIONES; k++)
        {
            _momentum_solvere(u, correctio, moles, lenitas);
            _vim_solvere(u, correctio, moles, lenitas);
        }
        _momentum_solvere(u, correctio, moles, lenitas);
    }
    _vim_solvere(u, correctio, moles, lenitas);
}


/* ==================================================
 * REGIMEN
 * ================================================== */

interior f32
_velocitas_ordinis (
    constans ArticulusSolutus* u,
                constans Ordo* q)
{
    StereometriaVector a = _ex_quadruplici(&u->a->angularis);
    StereometriaVector b = _ex_quadruplici(&u->b->angularis);
    StereometriaVector v  = _subtrahere(_addere(_ex_quadruplici(
        &u->b->velocitas), _crux(b, u->brachium_b)), _addere(
        _ex_quadruplici(&u->a->velocitas), _crux(a, u->brachium_a)));

    redde _productum(q->vis, v) + _productum(q->momentum,
        _subtrahere(b, a));
}

/* impulsum @d dare, reactione addita. Reactio cum ordine manet, non in
 * impulsu articuli: aequationes durae lentae impulsum suum partim
 * remittunt, et reactio remissa corpus parvum in brachio longo circa
 * centrum suum torquet, multo fortius quam ordo ipse */
interior vacuum
_ordinem_impellere (
    ArticulusSolutus* u,
       constans Ordo* q,
                 f32  d)
{
    _impellere(u, _scalare(_addere(q->vis, q->reactio), d),
        _scalare(_addere(q->momentum, q->reactio_momenti), d));
}

/* reactio et moles efficax: impulsus unus corporibus stantibus */
interior vacuum
_ordinem_parare (
    ArticulusSolutus* u,
                Ordo* q)
{
    StereometriaVector  impulsus  = u->impulsus;
    StereometriaVector  impetus   = u->momentum;
                Mobile  corpora[II];
                Mobile* a = u->a;
                Mobile* b = u->b;
                   f32  responsum;
                   i32  k;

    corpora[ZEPHYRUM]  = *a;
    corpora[I]         = *b;
    per (k = ZEPHYRUM; k < II; k++)
    {
        memset(&corpora[k].velocitas, ZEPHYRUM, magnitudo(Quadruplex));
        memset(&corpora[k].angularis, ZEPHYRUM, magnitudo(Quadruplex));
    }
    u->a         = &corpora[ZEPHYRUM];
    u->b         = &corpora[I];
    u->impulsus  = _vector(0.0f, 0.0f, 0.0f);
    u->momentum  = u->impulsus;
    _impellere(u, q->vis, q->momentum);
    per (k = ZEPHYRUM; k < ITERATIONES; k++)
    {
        _rigida_solvere(u, 0.0f, 1.0f, 0.0f);
    }
    responsum           = _velocitas_ordinis(u, q);
    q->reactio          = u->impulsus;
    q->reactio_momenti  = u->momentum;
    q->moles            = responsum > 0.0f ? 1.0f / responsum : 0.0f;
    u->a                = a;
    u->b                = b;
    u->impulsus         = impulsus;
    u->momentum         = impetus;
}

/* post _geometria: cursus, directiones, moles */
interior vacuum
_geometria_regiminis (
    ArticulusSolutus* u)
{
           RegimenSolutum* w       = u->regimen;
    StereometriaQuaternio  basis_a =
        stereometria_quaternio_multiplicare(
        u->a->versio, u->bases[ZEPHYRUM]);
    StereometriaQuaternio basis_b =
        stereometria_quaternio_multiplicare(
        u->b->versio, u->bases[I]);
       StereometriaVector z       = _vector(0.0f, 0.0f, 1.0f);
       StereometriaVector axis_a  = _vertere(basis_a, z);
       StereometriaVector axis_b;
       StereometriaVector d;
                      f32 novus;
                      f32 longitudo;

    si (w->linearis)
    {
        d = _addere(u->initium, _subtrahere(_ex_quadruplici(
            &u->b->motus), _ex_quadruplici(&u->a->motus)));
        d = _addere(d, _subtrahere(u->brachium_b, _vertere(
            u->a->versio, u->ancorae[ZEPHYRUM])));
        si (u->genus == (i32)CORPORA_ARTICULUS_SULCUS)
        {
            w->ordo.vis  = axis_a;
            w->cursus    = _productum(d, axis_a);
        }
        alioquin
        {
            longitudo = (f32)sqrt((f64)_productum(d, d));
            w->cursus = longitudo;
            w->ordo.vis     = longitudo > LONGITUDO_MINIMA
                ? _scalare(d, 1.0f / longitudo)
                : _vector(0.0f, 1.0f, 0.0f);
            si (w->laxum)
            {
                u->impulsus = _vector(0.0f, 0.0f, 0.0f);
                memset(&u->moles_vis, ZEPHYRUM,
                    magnitudo(u->moles_vis));
            }
        }
        _ordinem_parare(u, &w->ordo);
        redde;
    }

    novus = corpora_articuli_torsio(basis_a, basis_b, &w->conus);
    w->gyri = corpora_articuli_gyri(w->angulus, novus, w->gyri);
    w->angulus = novus;
    w->cursus = (f32)((f64)novus + 2.0 * PI_DUPLEX * (f64)w->gyri);
    w->ordo.momentum = axis_a;
    si (u->genus == (i32)CORPORA_ARTICULUS_GLOBUS)
    {
        /* derivata torsionis: (axis a + axis b) / (1 + cos coni) */
        axis_b     = _vertere(basis_b, z);
        longitudo  = 1.0f + _productum(axis_a, axis_b);
        w->ordo.momentum = longitudo > CONUS_DEGENER
            ? _scalare(_addere(axis_a, axis_b), 1.0f / longitudo)
            : _vector(0.0f, 0.0f, 0.0f);
        d          = _crux(axis_a, axis_b);
        longitudo  = (f32)sqrt((f64)_productum(d, d));
        si (longitudo > LONGITUDO_MINIMA)
        {
            w->ordo_coni.momentum = _scalare(d, 1.0f / longitudo);
        }
        alioquin
        {
            StereometriaVector t[II];

            _tangentes_ponere(axis_a, t);
            w->ordo_coni.momentum = t[ZEPHYRUM];
        }
        si (w->mores->conus > 0.0f)
        {
            _ordinem_parare(u, &w->ordo_coni);
        }
    }
    _ordinem_parare(u, &w->ordo);
}

/* ordo qui in unam partem tantum premit: @spatium usque ad finem, @v
 * velocitas qua spatium crescit. Redde: incrementum impulsus */
interior f32
_finem_solvere (
    constans ArticuliOpus* o,
                      f32  spatium,
                      f32  v,
                      f32  moles,
                      f32  reditus,
                      f32  maximus,
                      b32  remissio,
                      f32* impulsus)
{
    f32 prior   = *impulsus;
    f32 petita  = 0.0f;
    f32 novus;

    si (spatium > 0.0f)
    {
        /* finis nondum tactus: eo usque ire licet, non ultra */
        novus = prior - moles * (v + spatium / o->h);
    }
    alioquin si (remissio)
    {
        novus = prior - moles * v;
    }
    alioquin
    {
        petita = spatium * o->lentor.celeritas;
        petita = petita < -reditus ? -reditus : petita;
        novus   = prior - moles * o->lentor.moles * (v + petita)
            - o->lentor.impulsus * prior;
    }
    novus      = novus > maximus ? maximus : novus;
    *impulsus  = novus > 0.0f ? novus : 0.0f;
    redde *impulsus - prior;
}

interior vacuum
_regimen_solvere (
    constans ArticuliOpus* o,
         ArticulusSolutus* u,
                      b32  remissio)
{
                      RegimenSolutum* w = u->regimen;
    constans CorporaArticulusRegimen* s = w->mores;
                                 f32  reditus = w->linearis
                                     ? o->velocitas_expellendi
                                     : REDITUS_ANGULI;
                                 f32 saltus = w->linearis
                                     ? o->saltus_loci
                                     : o->saltus_anguli;
                                 f32 terminus = w->ordo.moles * saltus;
                                 f32 d;
                                 f32 v;

    /* elastrum impulsum suum in remissione retinet: situs prior eum
     * definivit, itaque lentum et stabile est quaevis frequentia */
    si (s->frequentia > 0.0f && !remissio)
    {
        v = _velocitas_ordinis(u, &w->ordo);
        d = -w->ordo.moles * w->lentor.moles * (v + w->lentor.celeritas
            * (w->cursus - s->petitum)) - w->lentor.impulsus
            * w->elastrum;
        si (!(fabs((f64)(w->elastrum + d)) <= (f64)terminus))
        {
            d = (w->elastrum + d > 0.0f ? terminus : -terminus)
                - w->elastrum;
        }
        w->elastrum += d;
        _ordinem_impellere(u, &w->ordo, d);
    }
    si (s->vis_impulsoris > 0.0f)
    {
        f32 petita   = s->velocitas;
        f32 maximus  = s->vis_impulsoris * o->h;
        f32 novus;

        maximus  = maximus > terminus ? terminus : maximus;
        v        = _velocitas_ordinis(u, &w->ordo);
        si (s->cum_finibus)
        {
            /* in finem, non contra eum; extra eum reditui non obstat:
             * aliter impulsor et finis alter alterum premerent */
            f32 supra = (s->summum - w->cursus) / o->h;
            f32 infra = (s->imum - w->cursus) / o->h;

            supra = supra > 0.0f ? supra : v < 0.0f ? v : 0.0f;
            infra = infra < 0.0f ? infra : v > 0.0f ? v : 0.0f;
            petita  = petita > supra ? supra : petita < infra ? infra
                : petita;
        }
        novus  = w->impulsor - w->ordo.moles * (v - petita);
        novus  = novus > maximus ? maximus : novus < -maximus ? -maximus
            : novus;
        d            = novus - w->impulsor;
        w->impulsor  = novus;
        _ordinem_impellere(u, &w->ordo, d);
    }
    si (s->cum_finibus)
    {
        /* distantia infra ZEPHYRUM esse non potest */
        si (   u->genus != (i32)CORPORA_ARTICULUS_INTERVALLUM
            || s->imum > 0.0f)
        {
            v = _velocitas_ordinis(u, &w->ordo);
            d = _finem_solvere(o, w->cursus - s->imum, v, w->ordo.moles,
                reditus, FINIS_FORTIOR * terminus, remissio, &w->imus);
            _ordinem_impellere(u, &w->ordo, d);
        }
        v = -_velocitas_ordinis(u, &w->ordo);
        d = -_finem_solvere(o, s->summum - w->cursus, v, w->ordo.moles,
            reditus, FINIS_FORTIOR * terminus, remissio, &w->summus);
        _ordinem_impellere(u, &w->ordo, d);
    }
    si (s->conus > 0.0f)
    {
        v = -_velocitas_ordinis(u, &w->ordo_coni);
        d = -_finem_solvere(o, s->conus - w->conus, v,
            w->ordo_coni.moles,
            reditus, FINIS_FORTIOR * w->ordo_coni.moles * saltus,
            remissio,
            &w->impulsus_coni);
        _ordinem_impellere(u, &w->ordo_coni, d);
    }
}

/* quantum extra fines et conum iacet */
interior f32
_excessus (
    constans RegimenSolutum* w)
{
    constans CorporaArticulusRegimen* s = w->mores;
                                 f32  e = 0.0f;

    si (s->cum_finibus)
    {
        e = s->imum - w->cursus > e ? s->imum - w->cursus : e;
        e = w->cursus - s->summum > e ? w->cursus - s->summum : e;
    }
    si (s->conus > 0.0f)
    {
        e = w->conus - s->conus > e ? w->conus - s->conus : e;
    }
    redde e;
}

/* impulsus ordinum omnium simul, reactionibus additis */
interior vacuum
_impulsus_regiminis (
      constans RegimenSolutum* w,
           StereometriaVector* vis,
           StereometriaVector* momentum)
{
    f32 cursus = w->elastrum + w->impulsor + w->imus - w->summus;

    *vis       = _secundum(_scalare(_addere(w->ordo.vis,
        w->ordo.reactio), cursus), w->ordo_coni.reactio,
        -w->impulsus_coni);
    *momentum  = _secundum(_scalare(_addere(w->ordo.momentum,
        w->ordo.reactio_momenti), cursus), _addere(
        w->ordo_coni.momentum, w->ordo_coni.reactio_momenti),
        -w->impulsus_coni);
}

interior vacuum
_regimen_parare (
            ArticulusSolutus* u,
              RegimenSolutum* w,
     constans CorporaRegimen* r,
                         f32  h)
{
    memset(w, ZEPHYRUM, magnitudo(*w));
    w->mores     = &r->mores;
    w->linearis  = u->genus == (i32)CORPORA_ARTICULUS_SULCUS
        || u->genus == (i32)CORPORA_ARTICULUS_INTERVALLUM;
    w->laxum     = u->genus == (i32)CORPORA_ARTICULUS_INTERVALLUM;
    si (r->mores.frequentia > 0.0f)
    {
        w->lentor = _lentor(r->mores.frequentia, r->mores.tarditas, h);
    }
    w->angulus        = r->angulus;
    w->gyri           = r->gyri;
    w->elastrum       = r->elastrum;
    w->impulsor       = r->impulsor;
    w->imus           = r->imus;
    w->summus         = r->summus;
    w->impulsus_coni  = r->conus;
    u->regimen        = w;
    _geometria_regiminis(u);
    w->excessus       = _excessus(w);
}

/* @r: status priore regimine iam impletus. Redde: dormire vetatur */
interior b32
_regimen_finire (
    constans ArticulusSolutus* u,
                          f32  tempus,
               CorporaRegimen* r)
{
             constans RegimenSolutum* w = u->regimen;
    constans CorporaArticulusRegimen* s = w->mores;
                                 f32  v      = _velocitas_ordinis(u,
                                     &w->ordo);
                                 b32 vigil  = FALSUM;

    r->mores       = *s;
    r->activum     = I;
    r->angulus     = w->angulus;
    r->gyri        = w->gyri;
    r->elastrum    = w->elastrum;
    r->impulsor    = w->impulsor;
    r->imus        = w->imus;
    r->summus      = w->summus;
    r->conus       = w->impulsus_coni;
    r->vis_gradus  = w->summa / tempus;
    si (s->vis_impulsoris > 0.0f && s->velocitas != 0.0f)
    {
        vigil = s->velocitas > 0.0f ? v > PARS_MOTUS * s->velocitas
            : v < PARS_MOTUS * s->velocitas;
    }
    si (s->frequentia > 0.0f)
    {
        /* via quae restat: velocitas per tempus proprium elastri */
        f32 restat = (f32)fabs((f64)v) * (2.0f * s->tarditas + 1.0f)
            / (BIS_PI * s->frequentia);

        vigil = vigil || restat > (w->linearis ? META_LOCI
            : META_ANGULI);
    }
    /* reditus sine velocitate fit: corpus stare videtur. Quod
     * impeditum non redit, dormit */
    redde vigil || w->excessus - _excessus(w) > REDITUS_MINIMUS;
}


/* ==================================================
 * INTERFACIES
 * ================================================== */

memoriae_index
corpora_articuli_magnitudo (
    i32 articulorum)
{
    redde (memoriae_index)articulorum * (magnitudo(ArticulusSolutus)
        + magnitudo(RegimenSolutum) + magnitudo(CorporaRegimen)
        + magnitudo(CorporaArticulusImpulsus)) + XVI;
}

ArticuliOpus
corpora_articuli_parare (
    constans CorporaPars* pars,
                  Mobile* mobilia,
                     f32  h)
{
      ArticuliOpus  o;
    RegimenSolutum* regimina;
               f32  frequentia = 0.25f / h;
               i32  i;
               i32  k;

    frequentia  = 2.0f * pars->mores->tactus_frequentia < frequentia
        ? 2.0f * pars->mores->tactus_frequentia : frequentia;
    o.lentor    = _lentor(frequentia, LENTOR_ARTICULI, h);
    o.numerus   = pars->articulorum;
    o.h         = h;
    o.tempus    = pars->mores->tempus;
    o.articuli  = (ArticulusSolutus*)pars->memoria_articulorum;
    regimina    = (RegimenSolutum*)(vacuum*)(o.articuli + o.numerus);
    o.exitus    = (CorporaArticulusImpulsus*)(vacuum*)(regimina
        + o.numerus);
    o.regimina_exitus = (CorporaRegimen*)(vacuum*)(o.exitus
        + o.numerus);
    o.velocitas_expellendi = pars->mores->velocitas_expellendi;
    /* inter duo corpora quae ambo velocissima sunt */
    o.saltus_loci    = 2.0f * (pars->mores->velocitas_maxima
        < CELERITAS_MAXIMA ? pars->mores->velocitas_maxima
        : CELERITAS_MAXIMA);
    o.saltus_anguli  = 0.25f * BIS_PI / h;
    per (i = ZEPHYRUM; i < o.numerus; i++)
    {
        constans CorporaArticulus* a = &pars->articuli[
            pars->ordo_articulorum[i]];
                 ArticulusSolutus* u = &o.articuli[i];
                           Mobile* m[II];
               StereometriaVector  centra[II];

        memset(u, ZEPHYRUM, magnitudo(*u));
        per (k = ZEPHYRUM; k < II; k++)
        {
            m[k]         = &u->immota[k];
            u->bases[k]  = a->bases[k];
            si (a->corpora[k] == CORPUS_MUNDI)
            {
                centra[k]       = a->ancorae[k];
                m[k]->versio.w  = 1.0f;
            }
            alioquin
            {
                constans CorporaCorpus* c =
                    &pars->corpora[a->corpora[k]];

                centra[k]       = c->centrum;
                u->ancorae[k]   = _subtrahere(a->ancorae[k],
                    c->centrum_intus);
                si (c->genus == (i32)CORPORA_MOBILE)
                {
                    m[k] = &mobilia[pars->sedes[a->corpora[k]]
                        - pars->initium];
                }
                alioquin
                {
                    _mobile_parare(m[k], c);
                    u->ducta[k] = c->genus == (i32)CORPORA_DUCTUM ? I
                        : ZEPHYRUM;
                }
            }
        }
        u->a          = m[ZEPHYRUM];
        u->b          = m[I];
        u->genus      = a->genus;
        u->initium    = _subtrahere(centra[I], centra[ZEPHYRUM]);
        u->longitudo  = a->longitudo;
        u->impulsus   = a->impulsus;
        u->momentum   = a->momentum;
        _geometria(u);
        si (   pars->regimina
            && pars->regimina[pars->ordo_articulorum[i]].activum
            != ZEPHYRUM)
        {
            _regimen_parare(u, &regimina[i],
                &pars->regimina[pars->ordo_articulorum[i]], h);
        }
    }
    redde o;
}

vacuum
corpora_articuli_iterare (
    ArticuliOpus* o)
{
    i32 i;

    per (i = ZEPHYRUM; i < o->numerus; i++)
    {
        _impellere(&o->articuli[i], o->articuli[i].impulsus,
            o->articuli[i].momentum);
        si (o->articuli[i].regimen)
        {
            StereometriaVector vis;
            StereometriaVector momentum;

            _impulsus_regiminis(o->articuli[i].regimen, &vis,
                &momentum);
            _impellere(&o->articuli[i], vis, momentum);
        }
    }
}

vacuum
corpora_articuli_solvere (
    ArticuliOpus* o,
             b32  remissio)
{
                   f32 correctio  = remissio ? 0.0f
                       : o->lentor.celeritas;
                   f32 moles      = remissio ? 1.0f : o->lentor.moles;
                   f32 lenitas    = remissio ? 0.0f
                       : o->lentor.impulsus;
                   i32 i;

    per (i = ZEPHYRUM; i < o->numerus; i++)
    {
          ArticulusSolutus* u = &o->articuli[i];

        _rigida_solvere(u, correctio, moles, lenitas);
        /* post duras: reactione sua illas non turbant, itaque utraeque
         * tenentur */
        si (u->regimen)
        {
            _regimen_solvere(o, u, remissio);
        }
        si (remissio)
        {
            u->summa          = _addere(u->summa, u->impulsus);
            u->summa_momenti  = _addere(u->summa_momenti, u->momentum);
            si (u->regimen)
            {
                StereometriaVector vis;
                StereometriaVector momentum;

                _impulsus_regiminis(u->regimen, &vis, &momentum);
                u->summa           = _addere(u->summa, vis);
                u->summa_momenti   = _addere(u->summa_momenti,
                    momentum);
                u->regimen->summa  += u->regimen->impulsor;
            }
        }
    }
}

vacuum
corpora_articuli_promovere (
    ArticuliOpus* o)
{
    i32 i;
    i32 k;

    per (i = ZEPHYRUM; i < o->numerus; i++)
    {
        ArticulusSolutus* u = &o->articuli[i];

        per (k = ZEPHYRUM; k < II; k++)
        {
            Mobile* q = &u->immota[k];

            si (u->ducta[k] != ZEPHYRUM)
            {
                q->versio  = stereometria_quaternio_provehere(q->versio,
                    _ex_quadruplici(&q->angularis), o->h);
                q->motus   = _quadruplicare(_secundum(_ex_quadruplici(
                    &q->motus), _ex_quadruplici(&q->velocitas), o->h));
            }
        }
        _geometria(u);
        si (u->regimen)
        {
            _geometria_regiminis(u);
        }
    }
}

vacuum
corpora_articuli_finire (
    ArticuliOpus* o)
{
    i32 i;

    per (i = ZEPHYRUM; i < o->numerus; i++)
    {
            constans ArticulusSolutus* u = &o->articuli[i];
             CorporaArticulusImpulsus* e = &o->exitus[i];

        e->impulsus = u->impulsus;
        e->momentum = u->momentum;
        e->vis       = (f32)sqrt((f64)_productum(u->summa, u->summa))
            / o->tempus;
        e->vis_momenti = (f32)sqrt((f64)_productum(u->summa_momenti,
            u->summa_momenti)) / o->tempus;
        e->vigil = u->regimen && _regimen_finire(u, o->tempus,
            &o->regimina_exitus[i]) ? I : ZEPHYRUM;
    }
}
