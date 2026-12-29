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
     StereometriaVector  p;
     StereometriaVector  q;
                    f32  ss  = _productum(s, rs);
                    f32  st  = _productum(s, rt);
                    f32  tt  = _productum(t, rt);
                    f32  d   = ss * tt - st * st;

    memset(&m, ZEPHYRUM, magnitudo(m));
    si (!(d > 0.0f))
    {
        redde m;
    }
    d  = 1.0f / d;
    p  = _scalare(_subtrahere(_scalare(s, tt), _scalare(t, st)), d);
    q  = _scalare(_subtrahere(_scalare(t, ss), _scalare(s, st)), d);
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
     StereometriaVector  x = _responsum(u, _vector(1.0f, 0.0f, 0.0f));
     StereometriaVector  y = _responsum(u, _vector(0.0f, 1.0f, 0.0f));
     StereometriaVector  z = _responsum(u, _vector(0.0f, 0.0f, 1.0f));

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
        u->moles_vis.e[ZEPHYRUM]  = d.x * d.x * longitudo;
        u->moles_vis.e[I]         = d.y * d.x * longitudo;
        u->moles_vis.e[II]        = d.z * d.x * longitudo;
        u->moles_vis.e[III]       = d.x * d.y * longitudo;
        u->moles_vis.e[IV]        = d.y * d.y * longitudo;
        u->moles_vis.e[V]         = d.z * d.y * longitudo;
        u->moles_vis.e[VI]        = d.x * d.z * longitudo;
        u->moles_vis.e[VII]       = d.y * d.z * longitudo;
        u->moles_vis.e[VIII]      = d.z * d.z * longitudo;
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
    alioquin si (u->genus == (i32)CORPORA_ARTICULUS_FERRUMEN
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


/* ==================================================
 * INTERFACIES
 * ================================================== */

memoriae_index
corpora_articuli_magnitudo (
    i32 articulorum)
{
    redde (memoriae_index)articulorum * (magnitudo(ArticulusSolutus)
        + magnitudo(CorporaArticulusImpulsus)) + XVI;
}

ArticuliOpus
corpora_articuli_parare (
    constans CorporaPars* pars,
                  Mobile* mobilia,
                     f32  h)
{
    ArticuliOpus o;
             f32 frequentia = 0.25f / h;
             i32 i;
             i32 k;

    frequentia  = 2.0f * pars->mores->tactus_frequentia < frequentia
        ? 2.0f * pars->mores->tactus_frequentia : frequentia;
    o.lentor    = _lentor(frequentia, LENTOR_ARTICULI, h);
    o.numerus   = pars->articulorum;
    o.h         = h;
    o.tempus    = pars->mores->tempus;
    o.articuli  = (ArticulusSolutus*)pars->memoria_articulorum;
    o.exitus    = (CorporaArticulusImpulsus*)(vacuum*)(o.articuli
        + o.numerus);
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
                centra[k]          = a->ancorae[k];
                m[k]->versio.w     = 1.0f;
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
    }
    redde o;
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

vacuum
corpora_articuli_iterare (
    ArticuliOpus* o)
{
    i32 i;

    per (i = ZEPHYRUM; i < o->numerus; i++)
    {
        _impellere(&o->articuli[i], o->articuli[i].impulsus,
            o->articuli[i].momentum);
    }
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
                   i32 k;

    per (i = ZEPHYRUM; i < o->numerus; i++)
    {
          ArticulusSolutus* u = &o->articuli[i];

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
        si (remissio)
        {
            u->summa          = _addere(u->summa, u->impulsus);
            u->summa_momenti  = _addere(u->summa_momenti, u->momentum);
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

        e->impulsus  = u->impulsus;
        e->momentum  = u->momentum;
        e->vis       = (f32)sqrt((f64)_productum(u->summa, u->summa))
            / o->tempus;
        e->vis_momenti = (f32)sqrt((f64)_productum(u->summa_momenti,
            u->summa_momenti)) / o->tempus;
    }
}
