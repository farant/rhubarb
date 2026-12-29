/*
 * corpora_solutor.c - insulas movere (vide corpora_solutor_interna.h)
 *
 * Tactus ut elastra lenta per subgradus (ratio quam E. Catto "soft
 * step" vocat, ex descriptione publica; codex noster).
 */

#include "corpora_solutor_interna.h"
#include "corpora_vector_interna.h"

#include <math.h>
#include <string.h>

#define BIS_PI              6.28318531f

/* corpus dum movetur. Fixa unum commune habent, ducta suum cuique
 * iunctioni: impulsus ea non mutant */
nomen structura {
        StereometriaVector velocitas;
        StereometriaVector angularis;
        StereometriaVector motus;           /* ab initio gradus */
        StereometriaVector rotatio;
                       f32 moles_inversa;
      StereometriaTernaria inversa;         /* in mundo */
     StereometriaQuaternio versio;
} Mobile;

/* productum anchorae cum directione, et idem per inertiam inversam */
nomen structura {
    StereometriaVector a;
    StereometriaVector b;
    StereometriaVector a_mota;
    StereometriaVector b_mota;
                   f32 moles;
} Ordo;

nomen structura {
    Ordo normalis;
    Ordo tangentes[II];
     f32 spatium;           /* initio gradus */
     f32 impulsus;
     f32 frictio[II];
     f32 maximus;
     f32 onus;              /* impulsus finiens frictionem */
     f32 summa;             /* impulsus per subgradus */
     f32 accessus;          /* velocitas relativa initio */
} PunctumSoluti;

nomen structura {
                Mobile* a;
                Mobile* b;
    StereometriaVector  normalis;
    StereometriaVector  tangentes[II];
                   f32  frictio;
                   f32  resultus;
                   f32  resistentia;
                   i32  punctorum;
                   b32  durum;            /* alterum non MOBILE */
         PunctumSoluti  puncta[CORPORA_TACTUS_PUNCTA_MAXIMA];
    StereometriaVector  volutatio;
  StereometriaTernaria  volutationis_moles;
} Vinculum;

/* elastrum lentum pro subgradu */
nomen structura {
    f32 celeritas;
    f32 moles;
    f32 impulsus;
} Lentor;

interior StereometriaVector
_applicare (
    constans StereometriaTernaria* m,
               StereometriaVector  v)
{
    redde _vector(m->e[ZEPHYRUM] * v.x + m->e[III] * v.y
        + m->e[VI] * v.z,
        m->e[I] * v.x + m->e[IV] * v.y + m->e[VII] * v.z,
        m->e[II] * v.x + m->e[V] * v.y + m->e[VIII] * v.z);
}

interior Lentor
_lentor (
    f32 frequentia,
    f32 lentor,
    f32 h)
{
    Lentor l;
       f32 omega  = BIS_PI * frequentia;
       f32 a      = 2.0f * lentor + h * omega;
       f32 b      = h * omega * a;
       f32 c      = 1.0f / (1.0f + b);

    l.celeritas  = omega / a;
    l.moles      = b * c;
    l.impulsus   = c;
    redde l;
}

/* directiones duae ad normalem rectae, certae */
interior vacuum
_tangentes_ponere (
    StereometriaVector  n,
    StereometriaVector* t)
{
    StereometriaVector u;

    si (fabs((f64)n.x) < 0.57735)
    {
        u = _vector(0.0f, n.z, -n.y);
    }
    alioquin
    {
        u = _vector(n.y, -n.x, 0.0f);
    }
    t[ZEPHYRUM] = _scalare(u, 1.0f
        / (f32)sqrt((f64)_productum(u, u)));
    t[I] = _crux(n, t[ZEPHYRUM]);
}

interior vacuum
_ordinem_parare (
               Ordo* o,
    constans Mobile* a,
    constans Mobile* b,
 StereometriaVector  anchora_a,
 StereometriaVector  anchora_b,
 StereometriaVector  d)
{
    f32 k;

    o->a       = _crux(anchora_a, d);
    o->b       = _crux(anchora_b, d);
    o->a_mota  = _applicare(&a->inversa, o->a);
    o->b_mota  = _applicare(&b->inversa, o->b);
    k          = a->moles_inversa + b->moles_inversa
        + _productum(o->a, o->a_mota) + _productum(o->b, o->b_mota);
    o->moles   = k > 0.0f ? 1.0f / k : 0.0f;
}

interior f32
_velocitas_relativa (
         constans Ordo* o,
       constans Mobile* a,
       constans Mobile* b,
    StereometriaVector  d)
{
    redde _productum(d, _subtrahere(b->velocitas, a->velocitas))
        + _productum(o->b, b->angularis)
        - _productum(o->a, a->angularis);
}

interior vacuum
_impellere (
         constans Ordo* o,
                Mobile* a,
                Mobile* b,
    StereometriaVector  d,
                   f32  impulsus)
{
    a->velocitas = _secundum(a->velocitas, d, -impulsus
        * a->moles_inversa);
    a->angularis = _secundum(a->angularis, o->a_mota, -impulsus);
    b->velocitas = _secundum(b->velocitas, d, impulsus
        * b->moles_inversa);
    b->angularis = _secundum(b->angularis, o->b_mota, impulsus);
}


/* ==================================================
 * PARARE
 * ================================================== */

interior vacuum
_mobile_parare (
                    Mobile* q,
    constans CorporaCorpus* c)
{
    StereometriaTernaria r;

    memset(q, ZEPHYRUM, magnitudo(*q));
    q->velocitas  = c->velocitas;
    q->angularis  = c->angularis;
    q->versio     = c->versio;
    si (c->genus != (i32)CORPORA_MOBILE)
    {
        redde;
    }
    q->moles_inversa  = c->moles_inversa;
    r                 = stereometria_ternaria_ex_quaternione(c->versio);
    q->inversa        = stereometria_ternaria_multiplicare(
        stereometria_ternaria_multiplicare(r, c->inversa),
        stereometria_ternaria_transponere(r));
}

interior vacuum
_vinculum_parare (
                   Vinculum* u,
    constans CorporaIunctio* j,
     constans CorporaCorpus* corpus_a,
     constans CorporaCorpus* corpus_b)
{
    i32 i;
    i32 k;

    u->normalis     = j->normalis;
    u->frictio      = j->frictio;
    u->resultus     = j->resultus;
    u->resistentia  = j->resistentia;
    u->punctorum    = j->punctorum;
    u->durum        = !(u->a->moles_inversa > 0.0f)
        || !(u->b->moles_inversa > 0.0f);
    _tangentes_ponere(u->normalis, u->tangentes);
    per (i = ZEPHYRUM; i < u->punctorum; i++)
    {
        constans CorporaTactusStatus* p = &j->puncta[i];
                       PunctumSoluti* s = &u->puncta[i];
                  StereometriaVector  anchora_a;
                  StereometriaVector  anchora_b;

        anchora_a = _subtrahere(p->locus, corpus_a->centrum);
        anchora_b = _subtrahere(p->locus, corpus_b->centrum);
        _ordinem_parare(&s->normalis, u->a, u->b, anchora_a, anchora_b,
            u->normalis);
        per (k = ZEPHYRUM; k < II; k++)
        {
            _ordinem_parare(&s->tangentes[k], u->a, u->b, anchora_a,
                anchora_b, u->tangentes[k]);
            s->frictio[k] = _productum(p->impulsus_frictio,
                u->tangentes[k]);
        }
        s->spatium   = -p->profunditas;
        s->impulsus  = p->impulsus;
        s->maximus   = 0.0f;
        s->onus      = p->impulsus;
        s->summa     = 0.0f;
        s->accessus  = _velocitas_relativa(&s->normalis, u->a, u->b,
            u->normalis);
    }
    u->volutatio = j->volutatio;
    si (u->resistentia > 0.0f)
    {
        StereometriaTernaria summa;

        per (i = ZEPHYRUM; i < IX; i++)
        {
            summa.e[i] = u->a->inversa.e[i] + u->b->inversa.e[i];
        }
        si (!stereometria_ternaria_symmetrica_inversa(summa,
            &u->volutationis_moles))
        {
            u->resistentia = 0.0f;
        }
    }
}


/* ==================================================
 * SUBGRADUS
 * ================================================== */

/* rotatio libera implicite computata (gradus unus Newtonianus in
 * axibus corporis): numquam energiam addit, quantumvis celeris */
interior vacuum
_gyrare (
                    Mobile* q,
    constans CorporaCorpus* c,
                       f32  h)
{
          constans f32* e = c->inertia.e;
    StereometriaVector  w = _vertere(stereometria_quaternio_coniugare(
        q->versio), q->angularis);
    StereometriaVector l = _applicare(&c->inertia, w);
    StereometriaVector f = _scalare(_crux(w, l), h);
    StereometriaVector x;
    StereometriaVector y;
    StereometriaVector z;
                   f32 d;

    /* columnae: I + h (w x I - l x) */
    x = _vector(e[ZEPHYRUM], e[I], e[II]);
    y = _vector(e[III], e[IV], e[V]);
    z = _vector(e[VI], e[VII], e[VIII]);
    x = _addere(x, _scalare(_subtrahere(_crux(w, x),
        _vector(0.0f, l.z, -l.y)), h));
    y = _addere(y, _scalare(_subtrahere(_crux(w, y),
        _vector(-l.z, 0.0f, l.x)), h));
    z = _addere(z, _scalare(_subtrahere(_crux(w, z),
        _vector(l.y, -l.x, 0.0f)), h));
    d = _productum(x, _crux(y, z));
    si (!(fabs((f64)d) > 1.0e-30))
    {
        redde;
    }
    d  = 1.0f / d;
    w  = _subtrahere(w, _vector(_productum(f, _crux(y, z)) * d,
        _productum(x, _crux(f, z)) * d,
        _productum(x, _crux(y, f)) * d));
    q->angularis = _vertere(q->versio, w);
}

interior vacuum
_impulsus_iterare (
    Vinculum* u)
{
    i32 i;

    per (i = ZEPHYRUM; i < u->punctorum; i++)
    {
        PunctumSoluti* s = &u->puncta[i];

        _impellere(&s->normalis, u->a, u->b, u->normalis, s->impulsus);
        _impellere(&s->tangentes[ZEPHYRUM], u->a, u->b,
            u->tangentes[ZEPHYRUM], s->frictio[ZEPHYRUM]);
        _impellere(&s->tangentes[I], u->a, u->b, u->tangentes[I],
            s->frictio[I]);
    }
    si (u->resistentia > 0.0f)
    {
        u->a->angularis = _subtrahere(u->a->angularis,
            _applicare(&u->a->inversa, u->volutatio));
        u->b->angularis = _addere(u->b->angularis,
            _applicare(&u->b->inversa, u->volutatio));
    }
}

/* resistentia volutationis: momentum quod rotationem relativam sistit,
 * vi normali et longitudine finitum */
interior vacuum
_volutationem_solvere (
    Vinculum* u)
{
    StereometriaVector vetus = u->volutatio;
    StereometriaVector d;
                   f32 finis = 0.0f;
                   f32 quadratum;
                   i32 i;

    per (i = ZEPHYRUM; i < u->punctorum; i++)
    {
        finis += u->puncta[i].onus;
    }
    finis *= u->resistentia;
    d = _applicare(&u->volutationis_moles, _subtrahere(u->b->angularis,
        u->a->angularis));
    u->volutatio  = _subtrahere(vetus, d);
    quadratum     = _productum(u->volutatio, u->volutatio);
    si (quadratum > finis * finis)
    {
        u->volutatio = _scalare(u->volutatio, finis
            / (f32)sqrt((f64)quadratum));
    }
    d                = _subtrahere(u->volutatio, vetus);
    u->a->angularis  = _subtrahere(u->a->angularis,
        _applicare(&u->a->inversa, d));
    u->b->angularis  = _addere(u->b->angularis,
        _applicare(&u->b->inversa, d));
}

/* @lentor NIHIL: remissio, sine vi expellendi */
interior vacuum
_vinculum_solvere (
              Vinculum* u,
       constans Lentor* lentor,
                   f32  h_inversum,
                   f32  laxitas,
                   f32  expulsio)
{
                Mobile* a      = u->a;
                Mobile* b      = u->b;
    StereometriaVector  motus  = _subtrahere(b->motus, a->motus);
                   i32  i;

    si (u->resistentia > 0.0f)
    {
        _volutationem_solvere(u);
    }
    per (i = ZEPHYRUM; i < u->punctorum; i++)
    {
        PunctumSoluti* s      = &u->puncta[i];
                  f32  finis  = u->frictio * s->onus;
                  f32  prima;
                  f32  altera;
                  f32  quadratum;

        prima = s->frictio[ZEPHYRUM] - s->tangentes[ZEPHYRUM].moles
            * _velocitas_relativa(&s->tangentes[ZEPHYRUM], a, b,
            u->tangentes[ZEPHYRUM]);
        altera = s->frictio[I] - s->tangentes[I].moles
            * _velocitas_relativa(&s->tangentes[I], a, b,
            u->tangentes[I]);
        quadratum = prima * prima + altera * altera;
        si (quadratum > finis * finis)
        {
            f32 pars = finis / (f32)sqrt((f64)quadratum);

            prima   *= pars;
            altera  *= pars;
        }
        _impellere(&s->tangentes[ZEPHYRUM], a, b,
            u->tangentes[ZEPHYRUM], prima - s->frictio[ZEPHYRUM]);
        _impellere(&s->tangentes[I], a, b, u->tangentes[I],
            altera - s->frictio[I]);
        s->frictio[ZEPHYRUM]  = prima;
        s->frictio[I]         = altera;
    }
    per (i = ZEPHYRUM; i < u->punctorum; i++)
    {
        PunctumSoluti* s = &u->puncta[i];
                  f32  spatium;
                  f32  impulsus;
                  f32  expellens  = 0.0f;
                  f32  moles      = 1.0f;
                  f32  remissio   = 0.0f;

        spatium = s->spatium + _productum(u->normalis, motus)
            + _productum(s->normalis.b, b->rotatio)
            - _productum(s->normalis.a, a->rotatio);
        si (spatium > 0.0f)
        {
            /* nondum tangunt: tantum accedere licet */
            expellens = spatium * h_inversum;
        }
        alioquin si (lentor)
        {
            expellens = spatium + laxitas < 0.0f
                ? lentor->celeritas * (spatium + laxitas) : 0.0f;
            expellens  = expellens < -expulsio ? -expulsio : expellens;
            moles      = lentor->moles;
            remissio   = lentor->impulsus;
        }
        impulsus = s->impulsus - s->normalis.moles * moles
            * (_velocitas_relativa(&s->normalis, a, b, u->normalis)
            + expellens) - remissio * s->impulsus;
        impulsus    = impulsus > 0.0f ? impulsus : 0.0f;
        s->maximus  = impulsus > s->maximus ? impulsus : s->maximus;
        _impellere(&s->normalis, a, b, u->normalis,
            impulsus - s->impulsus);
        /* elastrum lentum partem impulsus remittit: frictioni
         * redditur, aliter corpora in clivo celerius laberentur */
        s->onus = impulsus > 0.0f
            ? impulsus + remissio * s->impulsus : 0.0f;
        s->impulsus = impulsus;
        si (!lentor)
        {
            s->summa += impulsus;
        }
    }
}

interior vacuum
_resultum_solvere (
    Vinculum* u,
         f32  limen)
{
    i32 i;

    per (i = ZEPHYRUM; i < u->punctorum; i++)
    {
        PunctumSoluti* s = &u->puncta[i];
                  f32  impulsus;

        si (s->accessus > -limen || !(s->maximus > 0.0f))
        {
            perge;
        }
        impulsus = s->impulsus - s->normalis.moles
            * (_velocitas_relativa(&s->normalis, u->a, u->b,
            u->normalis) + u->resultus * s->accessus);
        impulsus    = impulsus > 0.0f ? impulsus : 0.0f;
        s->maximus  = impulsus > s->maximus ? impulsus : s->maximus;
        _impellere(&s->normalis, u->a, u->b, u->normalis,
            impulsus - s->impulsus);
        s->summa     += impulsus - s->impulsus;
        s->impulsus  = impulsus;
    }
}

interior vacuum
_artare (
    StereometriaVector* v,
                   f32  maxima)
{
    f32 quadratum = _productum(*v, *v);

    si (quadratum > maxima * maxima)
    {
        *v = _scalare(*v, maxima / (f32)sqrt((f64)quadratum));
    }
}


/* ==================================================
 * INTERFACIES
 * ================================================== */

memoriae_index
corpora_solutor_magnitudo (
    i32 corporum,
    i32 iunctionum)
{
    /* indices VIII octetorum in Vinculo: initium eius ordinatur */
    redde (memoriae_index)corporum * magnitudo(CorporaMotus)
        + (memoriae_index)iunctionum * magnitudo(CorporaImpulsus)
        + ((memoriae_index)corporum + (memoriae_index)iunctionum + I)
        * magnitudo(Mobile)
        + (memoriae_index)iunctionum * magnitudo(Vinculum) + XVI;
}

CorporaExitus
corpora_solutor_solvere (
    constans CorporaPars* pars,
                  vacuum* memoria)
{
    constans CorporaMores* mores = pars->mores;
            CorporaExitus  exitus;
                   Mobile* mobilia;
                   Mobile* liberum;
                 Vinculum* vincula;
           memoriae_index  sedes;
                   Lentor  lentor;
                   Lentor  lentor_duri;
                      f32  h;
                      f32  frequentia;
                      i32  numerus_mobilium;
                      i32  gradus;
                      i32  i;
                      i32  k;

    /* vincula prima, quia indices tenent */
    vincula = (Vinculum*)memoria;
    sedes = (memoriae_index)pars->iunctionum * magnitudo(Vinculum);
    mobilia = (Mobile*)(vacuum*)((character*)memoria + sedes);
    numerus_mobilium = pars->corporum + pars->iunctionum + I;
    sedes += (memoriae_index)numerus_mobilium * magnitudo(Mobile);
    exitus.motus = (CorporaMotus*)(vacuum*)((character*)memoria
        + sedes);
    sedes   += (memoriae_index)pars->corporum * magnitudo(CorporaMotus);
    exitus.impulsus = (CorporaImpulsus*)(vacuum*)((character*)memoria
        + sedes);

    h           = mores->tempus / (f32)mores->subgradus;
    frequentia  = 0.25f / h;
    frequentia  = mores->tactus_frequentia < frequentia
        ? mores->tactus_frequentia : frequentia;
    lentor       = _lentor(frequentia, mores->tactus_lentor, h);
    lentor_duri  = _lentor(2.0f * frequentia, mores->tactus_lentor, h);

    per (i = ZEPHYRUM; i < pars->corporum; i++)
    {
        _mobile_parare(&mobilia[i],
            &pars->corpora[pars->ordo_corporum[i]]);
    }
    /* unum commune omnium fixorum; ducta deinceps */
    liberum = &mobilia[pars->corporum];
    memset(liberum, ZEPHYRUM, magnitudo(*liberum));
    per (i = ZEPHYRUM; i < pars->iunctionum; i++)
    {
        constans CorporaIunctio* j =
            &pars->iunctiones[pars->ordo_iunctionum[i]];
          constans CorporaCorpus* c[II];
                          Mobile* m[II];

        c[ZEPHYRUM]  = &pars->corpora[j->corpus_a];
        c[I]         = &pars->corpora[j->corpus_b];
        k            = ZEPHYRUM;
        si (j->forma_b == FORMA_SOLI)
        {
            /* solum: in normali sola movetur, frictioni stat */
            k            = I;
            m[ZEPHYRUM]  = &mobilia[pars->corporum];
            si (j->celeritas != 0.0f)
            {
                liberum++;
                memset(liberum, ZEPHYRUM, magnitudo(*liberum));
                liberum->velocitas = _scalare(j->normalis,
                    j->celeritas);
                m[ZEPHYRUM] = liberum;
            }
        }
        per (; k < II; k++)
        {
            i32 corpus = k == ZEPHYRUM ? j->corpus_a : j->corpus_b;

            si (c[k]->genus == (i32)CORPORA_MOBILE)
            {
                m[k] = &mobilia[pars->sedes[corpus] - pars->initium];
            }
            alioquin si (c[k]->genus == (i32)CORPORA_FIXUM)
            {
                m[k] = &mobilia[pars->corporum];
            }
            alioquin
            {
                liberum++;
                _mobile_parare(liberum, c[k]);
                m[k] = liberum;
            }
        }
        vincula[i].a = m[ZEPHYRUM];
        vincula[i].b = m[I];
        _vinculum_parare(&vincula[i], j, c[ZEPHYRUM], c[I]);
    }
    numerus_mobilium = (i32)(liberum - mobilia) + I;

    per (gradus = ZEPHYRUM; gradus < mores->subgradus; gradus++)
    {
        per (i = ZEPHYRUM; i < pars->corporum; i++)
        {
            constans CorporaCorpus* c =
                &pars->corpora[pars->ordo_corporum[i]];

            mobilia[i].velocitas = _secundum(mobilia[i].velocitas,
                mores->gravitas, h);
            si ((c->vexilla & CORPUS_GYRANS) != ZEPHYRUM)
            {
                _gyrare(&mobilia[i], c, h);
            }
        }
        per (i = ZEPHYRUM; i < pars->iunctionum; i++)
        {
            _impulsus_iterare(&vincula[i]);
        }
        per (i = ZEPHYRUM; i < pars->iunctionum; i++)
        {
            _vinculum_solvere(&vincula[i], vincula[i].durum
                ? &lentor_duri : &lentor, 1.0f / h, mores->laxitas,
                mores->velocitas_expellendi);
        }
        per (i = ZEPHYRUM; i < numerus_mobilium; i++)
        {
            Mobile* q = &mobilia[i];

            si (i < pars->corporum)
            {
                _artare(&q->velocitas, mores->velocitas_maxima);
                /* octava pars circuli per subgradum satis est */
                _artare(&q->angularis, 0.125f * BIS_PI / h);
                q->versio = stereometria_quaternio_provehere(q->versio,
                    q->angularis, h);
            }
            q->motus    = _secundum(q->motus, q->velocitas, h);
            q->rotatio  = _secundum(q->rotatio, q->angularis, h);
        }
        per (i = ZEPHYRUM; i < pars->iunctionum; i++)
        {
            _vinculum_solvere(&vincula[i], NIHIL, 1.0f / h,
                mores->laxitas, mores->velocitas_expellendi);
        }
    }
    per (i = ZEPHYRUM; i < pars->iunctionum; i++)
    {
        si (vincula[i].resultus > 0.0f)
        {
            _resultum_solvere(&vincula[i], mores->limen_resultus);
        }
    }

    per (i = ZEPHYRUM; i < pars->corporum; i++)
    {
        exitus.motus[i].centrum = _addere(
            pars->corpora[pars->ordo_corporum[i]].centrum,
            mobilia[i].motus);
        exitus.motus[i].versio     = mobilia[i].versio;
        exitus.motus[i].velocitas  = mobilia[i].velocitas;
        exitus.motus[i].angularis  = mobilia[i].angularis;
    }
    per (i = ZEPHYRUM; i < pars->iunctionum; i++)
    {
        constans Vinculum* u = &vincula[i];
          CorporaImpulsus* e = &exitus.impulsus[i];

        memset(e, ZEPHYRUM, magnitudo(*e));
        e->volutatio = u->resistentia > 0.0f ? u->volutatio
            : _vector(0.0f, 0.0f, 0.0f);
        per (k = ZEPHYRUM; k < u->punctorum; k++)
        {
            constans PunctumSoluti* s = &u->puncta[k];

            e->impulsus[k]  = s->impulsus;
            e->frictio[k]   = _addere(_scalare(u->tangentes[ZEPHYRUM],
                s->frictio[ZEPHYRUM]), _scalare(u->tangentes[I],
                s->frictio[I]));
            e->summa       += s->summa;
            si (s->maximus > 0.0f && -s->accessus > e->velocitas)
            {
                e->velocitas = -s->accessus;
            }
        }
    }
    redde exitus;
}
