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
/* Vis magna corpus leve quod trahit ut pendulum celerrimum vertit:
 * (h omega)^2 = h * impulsus * brachium / inertia. Gradus explicitus
 * summa duorum articulorum infra IV stabilis est; mensura: infra 1.7 */
#define RIGOR_SECURUS        0.5f
#define ERROR_NEGLECTUS      1.0e-4f    /* m, exacte solutis */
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
                                 f32  moles;      /* ordinis: exactis
                                                     totius complexus */
                                 f32 moles_coni;
                                 b32 mensum;     /* sic hoc situ */
                                 b32 mensum_coni;
                                 f32 cursus;
                                 f32 angulus;
                                 s32 gyri;
                                 f32 conus;
                                 f32 elastrum;   /* impulsus */
                                 f32 impulsor;
                                 f32 imus;
                                 f32 summus;
                                 f32 impulsus_coni;
                                 f32 summa;      /* impulsoris */
                                 f32 excessus;   /* extra fines, initio
                                                     gradus */
                                 b32 linearis;   /* metra */
                                 b32 laxum;      /* INTERVALLUM non
                                                     iam rigidum */
               StereometriaVector reactiones[III];     /* frictionis
                                                          GLOBI */
             StereometriaTernaria moles_frictionis;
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
             ExactusNodus* nodus;          /* NIHIL: iteratur */
                      i32  omissus;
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

/* frictio GLOBI: responsum trium axium, ancora tenta */
interior vacuum
_frictionem_parare (
    ArticulusSolutus* u)
{
          RegimenSolutum* w = u->regimen;
    StereometriaTernaria  m;
      StereometriaVector  v;
                    Ordo  q;
                     i32  i;

    memset(&q, ZEPHYRUM, magnitudo(q));
    per (i = ZEPHYRUM; i < III; i++)
    {
        q.momentum = _vector(i == ZEPHYRUM ? 1.0f : 0.0f,
            i == I ? 1.0f : 0.0f, i == II ? 1.0f : 0.0f);
        _ordinem_parare(u, &q);
        w->reactiones[i] = q.reactio;
        v = _addere(_applicare(&u->a->inversa, _addere(q.momentum,
            _crux(u->brachium_a, q.reactio))), _applicare(
            &u->b->inversa, _addere(q.momentum, _crux(u->brachium_b,
            q.reactio))));
        m.e[III * i]       = v.x;
        m.e[III * i + I]   = v.y;
        m.e[III * i + II]  = v.z;
    }
    w->moles_frictionis = _inversa_aut_nulla(m);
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

    w->mensum       = FALSUM;
    w->mensum_coni  = FALSUM;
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
        w->moles = w->ordo.moles;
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
            w->moles_coni = w->ordo_coni.moles;
        }
    }
    _ordinem_parare(u, &w->ordo);
    w->moles = w->ordo.moles;
    si (   u->genus == (i32)CORPORA_ARTICULUS_GLOBUS
        && w->mores->vis_impulsoris > 0.0f)
    {
        _frictionem_parare(u);
    }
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

/* vis qua ancora tenetur dum @m frictionis agit */
interior StereometriaVector
_vis_ancorae (
    constans RegimenSolutum* w,
         StereometriaVector  m)
{
    redde _secundum(_secundum(_scalare(w->reactiones[ZEPHYRUM], m.x),
        w->reactiones[I], m.y), w->reactiones[II], m.z);
}

/* GLOBUS: frictio omnem rotationem relativam sistit, momento non maiore
 * quam dato. Impulsus eius est u->momentum, quod GLOBUS aliter non
 * habet: ita servatur et iterum datur */
interior vacuum
_frictionem_solvere (
    ArticulusSolutus* u,
                 f32  maximus)
{
    constans RegimenSolutum* w      = u->regimen;
         StereometriaVector  v;
         StereometriaVector  novus;
         StereometriaVector  d;
                        f32  longitudo;

    v          = _subtrahere(_ex_quadruplici(&u->b->angularis),
        _ex_quadruplici(&u->a->angularis));
    novus      = _subtrahere(u->momentum,
        _applicare(&w->moles_frictionis,
        v));
    longitudo  = (f32)sqrt((f64)_productum(novus, novus));
    si (longitudo > maximus)
    {
        novus = _scalare(novus, maximus / longitudo);
    }
    d            = _subtrahere(novus, u->momentum);
    u->momentum  = novus;
    _impellere(u, _vis_ancorae(w, d), d);
}

/* complexu exacte soluto: quam grave est quod ordo movet. Moles duorum
 * corporum solorum fallit ubi axis levis onus ferruminatum vertit: vis
 * tum gradibus multis colligitur et metam transit */
interior f32
_molem_exactam (
             ArticuliOpus* o,
constans ArticulusSolutus* u,
            constans Ordo* q)
{
    StereometriaVector p = _addere(q->vis, q->reactio);
    StereometriaVector m = _addere(q->momentum, q->reactio_momenti);
    StereometriaVector v[II];
    StereometriaVector w[II];
                   f64 responsum;
                   f64 terminus;
                   i32 i;
                   i32 k;
                   i32 l;

    v[ZEPHYRUM]  = _scalare(p, -u->a->moles_inversa);
    v[I]         = _scalare(p, u->b->moles_inversa);
    w[ZEPHYRUM]  = _scalare(_applicare(&u->a->inversa, _addere(m,
        _crux(u->brachium_a, p))), -1.0f);
    w[I]         = _applicare(&u->b->inversa, _addere(m,
        _crux(u->brachium_b, p)));
    responsum    = (f64)_productum(p, _subtrahere(_addere(v[I],
        _crux(w[I], u->brachium_b)), _addere(v[ZEPHYRUM],
        _crux(w[ZEPHYRUM], u->brachium_a)))) + (f64)_productum(m,
        _subtrahere(w[I], w[ZEPHYRUM]));
    /* summa f32 ultra hoc nihil dicit */
    terminus = 1.0e-6 * responsum;
    per (i = u->nodus->initium; i < u->nodus->finis; i++)
    {
          ExactusNodus* n = &o->exacti.nodi[o->exacti.sedes[i]];
    StereometriaVector  a = _vector(0.0f, 0.0f, 0.0f);
    StereometriaVector  b = a;

        per (l = ZEPHYRUM; l < II; l++)
        {
            constans Mobile* c = l == ZEPHYRUM ? u->a : u->b;

            si (c == n->a)
            {
                a = _subtrahere(a, _addere(v[l], _crux(w[l],
                    n->brachium_a)));
                b = _subtrahere(b, w[l]);
            }
            si (c == n->b)
            {
                a = _addere(a, _addere(v[l], _crux(w[l],
                    n->brachium_b)));
                b = _addere(b, w[l]);
            }
        }
        per (k = ZEPHYRUM; k < n->ordines; k++)
        {
            n->dextra[k] = (f64)_productum(n->vis[k], a)
                + (f64)_productum(n->momentum[k], b);
            n->summa[k]     = 0.0;
            n->responsa[k]  = n->dextra[k];
        }
    }
    corpora_exacti_solvere(&o->exacti, u->nodus->initium,
        u->nodus->finis);
    per (i = u->nodus->initium; i < u->nodus->finis; i++)
    {
        constans ExactusNodus* n =
            &o->exacti.nodi[o->exacti.sedes[i]];

        per (k = ZEPHYRUM; k < n->ordines; k++)
        {
            responsum += n->responsa[k] * n->dextra[k];
        }
    }
    redde !(terminus > 0.0) ? 0.0f
        : (f32)(1.0 / (responsum > terminus ? responsum : terminus));
}

/* regimen articuli exacti: moles vera ubi quid agit */
interior vacuum
_regimen_metiri (
    ArticuliOpus* o,
ArticulusSolutus* u)
{
                      RegimenSolutum* w = u->regimen;
    constans CorporaArticulusRegimen* s = w->mores;
                                 f32  v;

    v = w->cursus + o->h * _velocitas_ordinis(u, &w->ordo);
    si (!w->mensum && (s->frequentia > 0.0f || (s->vis_impulsoris > 0.0f
        && u->genus != (i32)CORPORA_ARTICULUS_GLOBUS)
        || (s->cum_finibus && (v < s->imum || v > s->summum
        || w->imus != 0.0f || w->summus != 0.0f))))
    {
        w->moles   = _molem_exactam(o, u, &w->ordo);
        w->mensum  = VERUM;
    }
    si (   !w->mensum_coni && s->conus > 0.0f
        && (w->impulsus_coni != 0.0f || w->conus + o->h
        * _velocitas_ordinis(u, &w->ordo_coni) > s->conus))
    {
        w->moles_coni   = _molem_exactam(o, u, &w->ordo_coni);
        w->mensum_coni  = VERUM;
    }
}

interior vacuum
_exactos_solvere (
    ArticuliOpus* o,
             f32  correctio,
             i32  initium,
             i32  finis);

/* in complexu exacto ceteri articuli statim respondent: ordo sequens,
 * ut finis oppositus, aliter celeritatem legit quam axis levis solus
 * habet, et contra eam pugnat */
interior vacuum
_ordinem_dare (
        ArticuliOpus* o,
    ArticulusSolutus* u,
       constans Ordo* q,
                 f32  d,
                 f32  correctio)
{
    _ordinem_impellere(u, q, d);
    si (u->nodus && d != 0.0f)
    {
        _exactos_solvere(o, correctio, u->nodus->initium,
            u->nodus->finis);
        o->exacti.nodi[o->exacti.sedes[u->nodus->initium]].turbatus =
            ZEPHYRUM;
    }
}

interior vacuum
_regimen_solvere (
             ArticuliOpus* o,
         ArticulusSolutus* u,
                      b32  remissio,
                      f32  correctio)
{
                      RegimenSolutum* w = u->regimen;
    constans CorporaArticulusRegimen* s = w->mores;
                                 f32  reditus = w->linearis
                                     ? o->velocitas_expellendi
                                     : REDITUS_ANGULI;
                                 f32 saltus = w->linearis
                                     ? o->saltus_loci
                                     : o->saltus_anguli;
                                 f32 terminus = w->moles * saltus;
                                 f32 d;
                                 f32 v;

    /* elastrum impulsum suum in remissione retinet: situs prior eum
     * definivit, itaque lentum et stabile est quaevis frequentia */
    si (s->frequentia > 0.0f && !remissio)
    {
        v = _velocitas_ordinis(u, &w->ordo);
        si (w->moles != w->ordo.moles && w->ordo.moles > 0.0f)
        {
            /* rigor ex molibus duorum corporum, ut semper; sed
             * complexus totus ei cedit */
            f32 cessio  = w->lentor.impulsus / (w->lentor.moles
                * w->ordo.moles);
            f32 moles   = w->moles / (1.0f + w->moles * cessio);

            d = -moles * (v + w->lentor.celeritas * (w->cursus
                - s->petitum) + cessio * w->elastrum);
        }
        alioquin
        {
            d = -w->ordo.moles * w->lentor.moles * (v
                + w->lentor.celeritas * (w->cursus - s->petitum))
                - w->lentor.impulsus * w->elastrum;
        }
        si (!(fabs((f64)(w->elastrum + d)) <= (f64)terminus))
        {
            d = (w->elastrum + d > 0.0f ? terminus : -terminus)
                - w->elastrum;
        }
        w->elastrum += d;
        _ordinem_dare(o, u, &w->ordo, d, correctio);
    }
    si (   s->vis_impulsoris > 0.0f
        && u->genus == (i32)CORPORA_ARTICULUS_GLOBUS)
    {
        _frictionem_solvere(u, s->vis_impulsoris * o->h);
    }
    alioquin si (s->vis_impulsoris > 0.0f)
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
        novus  = w->impulsor - w->moles * (v - petita);
        novus  = novus > maximus ? maximus : novus < -maximus ? -maximus
            : novus;
        d            = novus - w->impulsor;
        w->impulsor  = novus;
        _ordinem_dare(o, u, &w->ordo, d, correctio);
    }
    si (s->cum_finibus)
    {
        /* distantia infra ZEPHYRUM esse non potest */
        si (   u->genus != (i32)CORPORA_ARTICULUS_INTERVALLUM
            || s->imum > 0.0f)
        {
            v = _velocitas_ordinis(u, &w->ordo);
            d = _finem_solvere(o, w->cursus - s->imum, v, w->moles,
                reditus, FINIS_FORTIOR * terminus, remissio, &w->imus);
            _ordinem_dare(o, u, &w->ordo, d, correctio);
        }
        v = -_velocitas_ordinis(u, &w->ordo);
        d = -_finem_solvere(o, s->summum - w->cursus, v, w->moles,
            reditus, FINIS_FORTIOR * terminus, remissio, &w->summus);
        _ordinem_dare(o, u, &w->ordo, d, correctio);
    }
    si (s->conus > 0.0f)
    {
        v = -_velocitas_ordinis(u, &w->ordo_coni);
        d = -_finem_solvere(o, s->conus - w->conus, v,
            w->moles_coni,
            reditus, FINIS_FORTIOR * w->moles_coni * saltus,
            remissio,
            &w->impulsus_coni);
        _ordinem_dare(o, u, &w->ordo_coni, d, correctio);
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

/* impulsus ordinum omnium simul, reactionibus additis; frictionis GLOBI
 * reactio sola, momentum eius in @u est */
interior vacuum
_impulsus_regiminis (
    constans ArticulusSolutus* u,
           StereometriaVector* vis,
           StereometriaVector* momentum)
{
    constans RegimenSolutum* w      = u->regimen;
                        f32  cursus = w->elastrum + w->impulsor
                            + w->imus - w->summus;

    *vis       = _secundum(_scalare(_addere(w->ordo.vis,
        w->ordo.reactio), cursus), w->ordo_coni.reactio,
        -w->impulsus_coni);
    *momentum  = _secundum(_scalare(_addere(w->ordo.momentum,
        w->ordo.reactio_momenti), cursus), _addere(
        w->ordo_coni.momentum, w->ordo_coni.reactio_momenti),
        -w->impulsus_coni);
    si (   u->genus == (i32)CORPORA_ARTICULUS_GLOBUS
        && w->mores->vis_impulsoris > 0.0f)
    {
        *vis = _addere(*vis, _vis_ancorae(w, u->momentum));
    }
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
    r->activum     = REGIMEN_DATUM;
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
 * EXACTI
 * ================================================== */

interior i32
_ordines_generis (
    i32 genus)
{
    commutatio (genus)
    {
        casus CORPORA_ARTICULUS_INTERVALLUM:
            redde I;
        casus CORPORA_ARTICULUS_FERRUMEN:
            redde VI;
        casus CORPORA_ARTICULUS_CARDO:
        casus CORPORA_ARTICULUS_SULCUS:
            redde V;
        ordinarius:
            redde III;
    }
}

/* post _geometria: eaedem aequationes, ut ordines */
interior vacuum
_nodum_implere (
    constans ArticulusSolutus* u)
{
          ExactusNodus* n       = u->nodus;
    StereometriaVector  nullus  = _vector(0.0f, 0.0f, 0.0f);
    StereometriaVector  axis   = _vertere(
        stereometria_quaternio_multiplicare(u->a->versio,
        u->bases[ZEPHYRUM]), _vector(0.0f, 0.0f, 1.0f));
    StereometriaVector t[III];
    StereometriaVector e[III];
                   i32 virium      = III;
                   i32 momentorum  = n->ordines - III;
                   i32 i;
                   f32 longitudo;

    e[ZEPHYRUM]  = _vector(1.0f, 0.0f, 0.0f);
    e[I]         = _vector(0.0f, 1.0f, 0.0f);
    e[II]        = _vector(0.0f, 0.0f, 1.0f);
    _tangentes_ponere(axis, t);
    n->a           = u->a;
    n->b           = u->b;
    n->brachium_a  = u->brachium_a;
    n->brachium_b  = u->brachium_b;
    si (u->genus == (i32)CORPORA_ARTICULUS_INTERVALLUM)
    {
        virium      = I;
        momentorum  = ZEPHYRUM;
        e[ZEPHYRUM]  = _addere(u->initium, _subtrahere(_ex_quadruplici(
            &u->b->motus), _ex_quadruplici(&u->a->motus)));
        e[ZEPHYRUM]  = _addere(e[ZEPHYRUM], _subtrahere(u->brachium_b,
            u->brachium_a));
        longitudo    = (f32)sqrt((f64)_productum(e[ZEPHYRUM],
            e[ZEPHYRUM]));
        e[ZEPHYRUM]  = longitudo > LONGITUDO_MINIMA ? _scalare(
            e[ZEPHYRUM], 1.0f / longitudo) : _vector(0.0f, 1.0f, 0.0f);
    }
    alioquin si (u->genus == (i32)CORPORA_ARTICULUS_SULCUS)
    {
        virium      = II;
        momentorum  = III;
    }
    per (i = ZEPHYRUM; i < virium; i++)
    {
        n->vis[i] = u->genus == (i32)CORPORA_ARTICULUS_SULCUS ? t[i]
            : e[i];
        n->momentum[i] = nullus;
    }
    per (i = ZEPHYRUM; i < momentorum; i++)
    {
        n->vis[virium + i] = nullus;
        n->momentum[virium + i] = u->genus
            == (i32)CORPORA_ARTICULUS_CARDO ? t[i] : e[i];
    }
}

/* impulsus qui omnes simul exacte tollunt: complexus in sedibus ab
 * @initio usque ad @finem. Complexus alieni numquam tanguntur: qui eadem
 * parte solvuntur a filis pendet */
interior vacuum
_exactos_solvere (
    ArticuliOpus* o,
             f32  correctio,
             i32  initium,
             i32  finis)
{
    i32 i;
    i32 k;

    per (i = initium; i < finis; i++)
    {
                     ExactusNodus* n =
                         &o->exacti.nodi[o->exacti.sedes[i]];
        constans ArticulusSolutus* u = &o->articuli[n->articulus];
               StereometriaVector  v;
               StereometriaVector  w;
                              f32  error;

        w = _subtrahere(_ex_quadruplici(&u->b->angularis),
            _ex_quadruplici(&u->a->angularis));
        v = _subtrahere(_addere(_ex_quadruplici(&u->b->velocitas),
            _crux(_ex_quadruplici(&u->b->angularis), u->brachium_b)),
            _addere(_ex_quadruplici(&u->a->velocitas),
            _crux(_ex_quadruplici(&u->a->angularis), u->brachium_a)));
        error = (f32)sqrt((f64)_productum(u->error, u->error));
        /* catena inter duo puncta tenta error nullo stare nequit: vis
         * infinita esset, et correctio eam semper moveret */
        v  = _secundum(v, u->error, error > ERROR_NEGLECTUS ? correctio
            * (1.0f - ERROR_NEGLECTUS / error) : 0.0f);
        w  = _secundum(w, u->error_anguli, correctio);
        per (k = ZEPHYRUM; k < n->ordines; k++)
        {
            n->dextra[k] = (f64)_productum(n->vis[k], v)
                + (f64)_productum(n->momentum[k], w);
            n->summa[k] = (f64)_productum(n->vis[k], u->impulsus)
                + (f64)_productum(n->momentum[k], u->momentum);
        }
    }
    corpora_exacti_solvere(&o->exacti, initium, finis);
    per (i = initium; i < finis; i++)
    {
        constans ExactusNodus* n =
            &o->exacti.nodi[o->exacti.sedes[i]];
             ArticulusSolutus* u = &o->articuli[n->articulus];
           StereometriaVector  p = _vector(0.0f, 0.0f, 0.0f);
           StereometriaVector  m = p;

        per (k = ZEPHYRUM; k < n->ordines; k++)
        {
            p = _secundum(p, n->vis[k], (f32)n->dextra[k]);
            m = _secundum(m, n->momentum[k], (f32)n->dextra[k]);
        }
        u->impulsus = _addere(u->impulsus, p);
        u->momentum = _addere(u->momentum, m);
        _impellere(u, p, m);
    }
}

/* complexus semel per gradum; qui nimis densi sunt iterantur */
interior vacuum
_exactos_parare (
    constans CorporaPars* pars,
            ArticuliOpus* o)
{
    i32 numerus = ZEPHYRUM;
    i32 i;

    o->exacti.numerus  = ZEPHYRUM;
    o->exacti.soluti   = ZEPHYRUM;
    si (pars->exactorum == ZEPHYRUM)
    {
        redde;
    }
    o->exacti = corpora_exacti_creare(pars->memoria_exactorum,
        pars->exactorum);
    per (i = ZEPHYRUM; i < o->numerus; i++)
    {
        ArticulusSolutus* u = &o->articuli[i];

        si (   (pars->regimina[pars->ordo_articulorum[i]].activum
            & REGIMEN_EXACTUM) == ZEPHYRUM
            || (u->regimen && u->regimen->laxum))
        {
            perge;
        }
        u->nodus             = &o->exacti.nodi[numerus++];
        u->nodus->articulus  = i;
        u->nodus->turbatus   = ZEPHYRUM;
        u->nodus->ordines    = _ordines_generis(u->genus);
        _nodum_implere(u);
    }
    o->exacti.numerus = numerus;
    corpora_exacti_ordinare(&o->exacti);
    per (i = ZEPHYRUM; i < o->numerus; i++)
    {
        ArticulusSolutus* u = &o->articuli[i];

        si (u->nodus && u->nodus->exclusus != ZEPHYRUM)
        {
            u->nodus    = NIHIL;
            u->omissus  = I;
        }
    }
    corpora_exacti_resolvere(&o->exacti);
}


/* ==================================================
 * INTERFACIES
 * ================================================== */

i32
corpora_articuli_exacti (
    constans CorporaPars* pars)
{
    i32 numerus = ZEPHYRUM;
    i32 i;

    per (i = ZEPHYRUM; pars->regimina && i < pars->articulorum; i++)
    {
        numerus += (pars->regimina[pars->ordo_articulorum[i]].activum
            & REGIMEN_EXACTUM) != ZEPHYRUM ? I : ZEPHYRUM;
    }
    redde numerus;
}

vacuum
corpora_articuli_exitum_locare (
    constans CorporaPars* pars,
           CorporaExitus* exitus)
{
    character* p = (character*)pars->memoria_articulorum
        + (memoriae_index)pars->articulorum
        * (magnitudo(ArticulusSolutus) + magnitudo(RegimenSolutum));

    exitus->articuli = (CorporaArticulusImpulsus*)(vacuum*)p;
    exitus->regimina = (CorporaRegimen*)(vacuum*)(exitus->articuli
        + pars->articulorum);
}

i32
corpora_articuli_divisio (
    constans CorporaPars* pars)
{
    f32 h       = pars->mores->tempus / (f32)pars->mores->subgradus;
    f32 maxima  = 0.0f;
    f32 divisio;
    i32 i;
    i32 k;

    per (i = ZEPHYRUM; i < pars->articulorum; i++)
    {
                              i32  index  = pars->ordo_articulorum[i];
        constans CorporaArticulus* a      = &pars->articuli[index];
                              f32  vis;

        si ((pars->regimina[index].activum & REGIMEN_EXACTUM)
            == ZEPHYRUM)
        {
            perge;
        }
        vis = (f32)sqrt((f64)_productum(a->impulsus, a->impulsus));
        /* et quod regimen per articulum tenet */
        vis = a->vis_gradus * h > vis ? a->vis_gradus * h : vis;
        per (k = ZEPHYRUM; k < II; k++)
        {
            constans CorporaCorpus* c;
                StereometriaVector  r;
                StereometriaVector  t[II];
                StereometriaVector  w;
                               f32  longitudo;
                               i32  j;

            si (a->corpora[k] == CORPUS_MUNDI)
            {
                perge;
            }
            c          = &pars->corpora[a->corpora[k]];
            r          = _subtrahere(a->ancorae[k], c->centrum_intus);
            longitudo  = (f32)sqrt((f64)_productum(r, r));
            si (   c->genus != (i32)CORPORA_MOBILE
                || !(longitudo > LONGITUDO_MINIMA))
            {
                perge;
            }
            _tangentes_ponere(_scalare(r, 1.0f / longitudo), t);
            per (j = ZEPHYRUM; j < II; j++)
            {
                f32 rigor;

                w = _applicare(&c->inversa, t[j]);
                rigor = h * vis * longitudo * (f32)sqrt(
                    (f64)_productum(w, w));
                maxima = rigor > maxima ? rigor : maxima;
            }
        }
    }
    divisio = (f32)sqrt((f64)(maxima / RIGOR_SECURUS));
    redde !(divisio > 1.0f) ? I
        : divisio >= (f32)CORPORA_ARTICULI_DIVISIO_MAXIMA
        ? CORPORA_ARTICULI_DIVISIO_MAXIMA : (i32)divisio + I;
}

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
                       f32  h,
    constans CorporaExitus* exitus)
{
      ArticuliOpus  o;
    RegimenSolutum* regimina;
               f32  frequentia = 0.25f / h;
               i32  i;
               i32  k;

    frequentia  = 2.0f * pars->mores->tactus_frequentia < frequentia
        ? 2.0f * pars->mores->tactus_frequentia : frequentia;
    o.lentor = _lentor(frequentia, LENTOR_ARTICULI, h);
    o.numerus = pars->articulorum;
    o.h = h;
    o.tempus = pars->mores->tempus;
    o.articuli = (ArticulusSolutus*)pars->memoria_articulorum;
    regimina = (RegimenSolutum*)(vacuum*)(o.articuli + o.numerus);
    o.exitus = exitus->articuli;
    o.regimina_exitus = exitus->regimina;
    o.divisio = (f32)pars->divisio;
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
        si (pars->divisio > I)
        {
            u->impulsus = _scalare(u->impulsus, 1.0f / o.divisio);
            u->momentum = _scalare(u->momentum, 1.0f / o.divisio);
        }
        _geometria(u);
        si (   pars->regimina
            && (pars->regimina[pars->ordo_articulorum[i]].activum
            & REGIMEN_DATUM) != ZEPHYRUM)
        {
            _regimen_parare(u, &regimina[i],
                &pars->regimina[pars->ordo_articulorum[i]], h);
            si (pars->divisio > I)
            {
                RegimenSolutum* w = u->regimen;
                           f32  c = 1.0f / o.divisio;

                w->elastrum       *= c;
                w->impulsor       *= c;
                w->imus           *= c;
                w->summus         *= c;
                w->impulsus_coni  *= c;
            }
        }
        /* frictio remota nihil relinquit */
        si (   u->genus == (i32)CORPORA_ARTICULUS_GLOBUS
            && !(u->regimen && u->regimen->mores->vis_impulsoris
            > 0.0f))
        {
            u->momentum = _vector(0.0f, 0.0f, 0.0f);
        }
    }
    _exactos_parare(pars, &o);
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

            _impulsus_regiminis(&o->articuli[i], &vis,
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

    si (o->exacti.numerus > ZEPHYRUM)
    {
        _exactos_solvere(o, correctio, ZEPHYRUM, o->exacti.soluti);
    }
    per (i = ZEPHYRUM; i < o->numerus; i++)
    {
          ArticulusSolutus* u = &o->articuli[i];

        si (!u->nodus)
        {
            _rigida_solvere(u, correctio, moles, lenitas);
        }
        /* post duras: reactione sua illas non turbant, itaque utraeque
         * tenentur */
        si (u->regimen && u->nodus)
        {
            _regimen_metiri(o, u);
            _regimen_solvere(o, u, remissio, correctio);
            si (   u->genus == (i32)CORPORA_ARTICULUS_GLOBUS
                && u->regimen->mores->vis_impulsoris > 0.0f)
            {
                /* semel pro omnibus infra */
                o->exacti.nodi[o->exacti.sedes[u->nodus->initium]]
                    .turbatus = I;
            }
        }
        alioquin si (u->regimen)
        {
            _regimen_solvere(o, u, remissio, correctio);
        }
    }
    per (i = ZEPHYRUM; i < o->exacti.soluti; i++)
    {
        ExactusNodus* n = &o->exacti.nodi[o->exacti.sedes[i]];

        si (n->turbatus != ZEPHYRUM)
        {
            n->turbatus = ZEPHYRUM;
            _exactos_solvere(o, correctio, n->initium, n->finis);
        }
    }
    per (i = ZEPHYRUM; remissio && i < o->numerus; i++)
    {
          ArticulusSolutus* u = &o->articuli[i];

        u->summa          = _addere(u->summa, u->impulsus);
        u->summa_momenti  = _addere(u->summa_momenti, u->momentum);
        si (u->regimen)
        {
            StereometriaVector vis;
            StereometriaVector momentum;

            _impulsus_regiminis(u, &vis, &momentum);
            u->summa           = _addere(u->summa, vis);
            u->summa_momenti   = _addere(u->summa_momenti,
                momentum);
            u->regimen->summa  += u->regimen->impulsor;
            si (u->genus == (i32)CORPORA_ARTICULUS_GLOBUS)
            {
                u->regimen->summa += (f32)sqrt((f64)_productum(
                    u->momentum, u->momentum));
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
        si (u->nodus)
        {
            _nodum_implere(u);
        }
    }
    si (o->exacti.numerus > ZEPHYRUM)
    {
        corpora_exacti_resolvere(&o->exacti);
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

        e->omissus   = u->omissus;
        e->impulsus  = u->impulsus;
        e->momentum  = u->momentum;
        si (o->divisio > 1.0f)
        {
            /* status impulsus subgradus integri tenet */
            e->impulsus = _scalare(e->impulsus, o->divisio);
            e->momentum = _scalare(e->momentum, o->divisio);
        }
        e->vis       = (f32)sqrt((f64)_productum(u->summa, u->summa))
            / o->tempus;
        e->vis_momenti = (f32)sqrt((f64)_productum(u->summa_momenti,
            u->summa_momenti)) / o->tempus;
        e->vigil = u->regimen && _regimen_finire(u, o->tempus,
            &o->regimina_exitus[i]) ? I : ZEPHYRUM;
        si (u->regimen && o->divisio > 1.0f)
        {
            CorporaRegimen* r = &o->regimina_exitus[i];

            r->elastrum  *= o->divisio;
            r->impulsor  *= o->divisio;
            r->imus      *= o->divisio;
            r->summus    *= o->divisio;
            r->conus     *= o->divisio;
        }
    }
}
