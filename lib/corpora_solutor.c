/*
 * corpora_solutor.c - insulas movere (vide corpora_solutor_interna.h)
 *
 * Tactus ut elastra lenta per subgradus (ratio quam E. Catto "soft
 * step" vocat, ex descriptione publica; codex noster).
 */

#include "corpora_solutor_interna.h"
#include "corpora_articuli_solutor_interna.h"
#include "corpora_mobile_interna.h"
#include "corpora_quaterna_interna.h"
#include "corpora_vector_interna.h"

#include <math.h>
#include <string.h>

/* productum anchorae cum directione, et idem per inertiam inversam */
nomen structura {
    Quadruplex a;
    Quadruplex b;
    Quadruplex a_mota;
    Quadruplex b_mota;
} Ordo;

nomen structura {
    Ordo normalis;
    Ordo tangentes[II];
     f32 normalis_moles;
     f32 tangentium_moles[II];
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
           PunctumSoluti* puncta;           /* contigua, ordine
                                               vinculorum */
              Quadruplex normalis;
              Quadruplex tangentes[II];
                     f32 frictio;
                     f32 resultus;
                     f32 resistentia;
                     i32 punctorum;
                     b32 durum;            /* alterum non MOBILE */
      StereometriaVector volutatio;
    StereometriaTernaria volutationis_moles;
} Vinculum;

/* velocitates vinculi dum solvitur */
nomen structura {
    Quaterna a;
    Quaterna a_angularis;
    Quaterna b;
    Quaterna b_angularis;
} Velocitates;

/* Redde: moles efficax secundum @d */
interior f32
_ordinem_parare (
                  Ordo* o,
       constans Mobile* a,
       constans Mobile* b,
    StereometriaVector  anchora_a,
    StereometriaVector  anchora_b,
    StereometriaVector  d)
{
    StereometriaVector p       = _crux(anchora_a, d);
    StereometriaVector q       = _crux(anchora_b, d);
    StereometriaVector p_mota  = _applicare(&a->inversa, p);
    StereometriaVector q_mota  = _applicare(&b->inversa, q);
                   f32 k;

    o->a       = _quadruplicare(p);
    o->b       = _quadruplicare(q);
    o->a_mota  = _quadruplicare(p_mota);
    o->b_mota  = _quadruplicare(q_mota);
    k          = a->moles_inversa + b->moles_inversa
        + _productum(p, p_mota) + _productum(q, q_mota);
    redde k > 0.0f ? 1.0f / k : 0.0f;
}

interior Velocitates
_velocitates_legere (
    constans Vinculum* u)
{
    Velocitates v;

    v.a            = QUATERNA_LEGERE(u->a->velocitas.e);
    v.a_angularis  = QUATERNA_LEGERE(u->a->angularis.e);
    v.b            = QUATERNA_LEGERE(u->b->velocitas.e);
    v.b_angularis  = QUATERNA_LEGERE(u->b->angularis.e);
    redde v;
}

interior vacuum
_velocitates_scribere (
    constans Velocitates* v,
                Vinculum* u)
{
    QUATERNA_SCRIBERE(u->a->velocitas.e, v->a);
    QUATERNA_SCRIBERE(u->a->angularis.e, v->a_angularis);
    QUATERNA_SCRIBERE(u->b->velocitas.e, v->b);
    QUATERNA_SCRIBERE(u->b->angularis.e, v->b_angularis);
}

/* d . (b - a) + o->b . b_angularis - o->a . a_angularis */
interior f32
_relativa (
    constans Ordo* o,
         Quaterna  d,
         Quaterna  a,
         Quaterna  a_angularis,
         Quaterna  b,
         Quaterna  b_angularis)
{
         f32 s[IV];
    Quaterna p = QUATERNA_MULTIPLICARE(d, QUATERNA_SUBTRAHERE(b, a));

    QUATERNA_SCRIBERE(s, QUATERNA_SUMMAE(p,
        QUATERNA_MULTIPLICARE(QUATERNA_LEGERE(o->b.e), b_angularis),
        QUATERNA_MULTIPLICARE(QUATERNA_LEGERE(o->a.e), a_angularis),
        p));
    redde s[ZEPHYRUM] + s[I] - s[II];
}

interior vacuum
_impellere (
    constans Ordo* o,
      Velocitates* v,
         Quaterna  d,
              f32  moles_a,
              f32  moles_b,
              f32  impulsus)
{
    v->a = QUATERNA_ADDERE(v->a, QUATERNA_MULTIPLICARE(d,
        QUATERNA_OMNIA(-impulsus * moles_a)));
    v->a_angularis = QUATERNA_ADDERE(v->a_angularis,
        QUATERNA_MULTIPLICARE(QUATERNA_LEGERE(o->a_mota.e),
        QUATERNA_OMNIA(-impulsus)));
    v->b = QUATERNA_ADDERE(v->b, QUATERNA_MULTIPLICARE(d,
        QUATERNA_OMNIA(impulsus * moles_b)));
    v->b_angularis = QUATERNA_ADDERE(v->b_angularis,
        QUATERNA_MULTIPLICARE(QUATERNA_LEGERE(o->b_mota.e),
        QUATERNA_OMNIA(impulsus)));
}


/* ==================================================
 * PARARE
 * ================================================== */

interior vacuum
_vinculum_parare (
                   Vinculum* u,
    constans CorporaIunctio* j,
     constans CorporaCorpus* corpus_a,
     constans CorporaCorpus* corpus_b)
{
    StereometriaVector tangentes[II];
           Velocitates v = _velocitates_legere(u);
                   i32 i;
                   i32 k;

    u->normalis     = _quadruplicare(j->normalis);
    u->frictio      = j->frictio;
    u->resultus     = j->resultus;
    u->resistentia  = j->resistentia;
    u->punctorum    = j->punctorum;
    u->durum        = !(u->a->moles_inversa > 0.0f)
        || !(u->b->moles_inversa > 0.0f);
    _tangentes_ponere(j->normalis, tangentes);
    u->tangentes[ZEPHYRUM]  = _quadruplicare(tangentes[ZEPHYRUM]);
    u->tangentes[I]         = _quadruplicare(tangentes[I]);
    per (i = ZEPHYRUM; i < u->punctorum; i++)
    {
        constans CorporaTactusStatus* p = &j->puncta[i];
                       PunctumSoluti* s = &u->puncta[i];
                  StereometriaVector  anchora_a;
                  StereometriaVector  anchora_b;

        anchora_a = _subtrahere(p->locus, corpus_a->centrum);
        anchora_b = _subtrahere(p->locus, corpus_b->centrum);
        s->normalis_moles = _ordinem_parare(&s->normalis, u->a, u->b,
            anchora_a, anchora_b, j->normalis);
        per (k = ZEPHYRUM; k < II; k++)
        {
            s->tangentium_moles[k] = _ordinem_parare(&s->tangentes[k],
                u->a, u->b, anchora_a, anchora_b, tangentes[k]);
            s->frictio[k] = _productum(p->impulsus_frictio,
                tangentes[k]);
        }
        s->spatium   = -p->profunditas;
        s->impulsus  = p->impulsus;
        s->maximus   = 0.0f;
        s->onus      = p->impulsus;
        s->summa     = 0.0f;
        s->accessus  = _relativa(&s->normalis,
            QUATERNA_LEGERE(u->normalis.e), v.a, v.a_angularis, v.b,
            v.b_angularis);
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
        q->versio), _ex_quadruplici(&q->angularis));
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
    q->angularis = _quadruplicare(_vertere(q->versio, w));
}

/* impulsus angularis: -@d in a, @d in b */
interior vacuum
_rotationem_impellere (
              Vinculum* u,
    StereometriaVector  d)
{
    u->a->angularis = _quadruplicare(_subtrahere(
        _ex_quadruplici(&u->a->angularis),
        _applicare(&u->a->inversa, d)));
    u->b->angularis = _quadruplicare(_addere(
        _ex_quadruplici(&u->b->angularis),
        _applicare(&u->b->inversa, d)));
}

interior vacuum
_impulsus_iterare (
    Vinculum* u)
{
    Velocitates v         = _velocitates_legere(u);
       Quaterna normalis  = QUATERNA_LEGERE(u->normalis.e);
       Quaterna prima     = QUATERNA_LEGERE(u->tangentes[ZEPHYRUM].e);
       Quaterna altera    = QUATERNA_LEGERE(u->tangentes[I].e);
            f32 moles_a   = u->a->moles_inversa;
            f32 moles_b   = u->b->moles_inversa;
            i32 i;

    per (i = ZEPHYRUM; i < u->punctorum; i++)
    {
        constans PunctumSoluti* s = &u->puncta[i];

        _impellere(&s->normalis, &v, normalis, moles_a, moles_b,
            s->impulsus);
        _impellere(&s->tangentes[ZEPHYRUM], &v, prima, moles_a, moles_b,
            s->frictio[ZEPHYRUM]);
        _impellere(&s->tangentes[I], &v, altera, moles_a, moles_b,
            s->frictio[I]);
    }
    _velocitates_scribere(&v, u);
    si (u->resistentia > 0.0f)
    {
        _rotationem_impellere(u, u->volutatio);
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
    d = _applicare(&u->volutationis_moles, _subtrahere(
        _ex_quadruplici(&u->b->angularis),
        _ex_quadruplici(&u->a->angularis)));
    u->volutatio  = _subtrahere(vetus, d);
    quadratum     = _productum(u->volutatio, u->volutatio);
    si (quadratum > finis * finis)
    {
        u->volutatio = _scalare(u->volutatio, finis
            / (f32)sqrt((f64)quadratum));
    }
    _rotationem_impellere(u, _subtrahere(u->volutatio, vetus));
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
    Velocitates v;
       Quaterna normalis   = QUATERNA_LEGERE(u->normalis.e);
       Quaterna t_prima    = QUATERNA_LEGERE(u->tangentes[ZEPHYRUM].e);
       Quaterna t_altera   = QUATERNA_LEGERE(u->tangentes[I].e);
       Quaterna a_motus    = QUATERNA_LEGERE(u->a->motus.e);
       Quaterna b_motus    = QUATERNA_LEGERE(u->b->motus.e);
       Quaterna a_rotatio  = QUATERNA_LEGERE(u->a->rotatio.e);
       Quaterna b_rotatio  = QUATERNA_LEGERE(u->b->rotatio.e);
            f32 moles_a    = u->a->moles_inversa;
            f32 moles_b    = u->b->moles_inversa;
            i32 i;

    si (u->resistentia > 0.0f)
    {
        _volutationem_solvere(u);
    }
    v = _velocitates_legere(u);
    per (i = ZEPHYRUM; i < u->punctorum; i++)
    {
        PunctumSoluti* s      = &u->puncta[i];
                  f32  finis  = u->frictio * s->onus;
                  f32  prima;
                  f32  altera;
                  f32  quadratum;

        prima = s->frictio[ZEPHYRUM] - s->tangentium_moles[ZEPHYRUM]
            * _relativa(&s->tangentes[ZEPHYRUM], t_prima, v.a,
            v.a_angularis, v.b, v.b_angularis);
        altera = s->frictio[I] - s->tangentium_moles[I]
            * _relativa(&s->tangentes[I], t_altera, v.a, v.a_angularis,
            v.b, v.b_angularis);
        quadratum = prima * prima + altera * altera;
        si (quadratum > finis * finis)
        {
            f32 pars = finis / (f32)sqrt((f64)quadratum);

            prima   *= pars;
            altera  *= pars;
        }
        _impellere(&s->tangentes[ZEPHYRUM], &v, t_prima, moles_a,
            moles_b, prima - s->frictio[ZEPHYRUM]);
        _impellere(&s->tangentes[I], &v, t_altera, moles_a, moles_b,
            altera - s->frictio[I]);
        s->frictio[ZEPHYRUM]  = prima;
        s->frictio[I]         = altera;
    }
    per (i = ZEPHYRUM; i < u->punctorum; i++)
    {
        PunctumSoluti* s = &u->puncta[i];
                  f32  motus[IV];
                  f32  spatium;
                  f32  impulsus;
                  f32  expellens  = 0.0f;
                  f32  moles      = 1.0f;
                  f32  remissio   = 0.0f;

        QUATERNA_SCRIBERE(motus, QUATERNA_SUMMAE(
            QUATERNA_MULTIPLICARE(normalis,
            QUATERNA_SUBTRAHERE(b_motus, a_motus)),
            QUATERNA_MULTIPLICARE(QUATERNA_LEGERE(s->normalis.b.e),
            b_rotatio),
            QUATERNA_MULTIPLICARE(QUATERNA_LEGERE(s->normalis.a.e),
            a_rotatio), a_rotatio));
        spatium = s->spatium + motus[ZEPHYRUM] + motus[I] - motus[II];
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
        impulsus = s->impulsus - s->normalis_moles * moles
            * (_relativa(&s->normalis, normalis, v.a, v.a_angularis,
            v.b, v.b_angularis) + expellens) - remissio * s->impulsus;
        impulsus    = impulsus > 0.0f ? impulsus : 0.0f;
        s->maximus  = impulsus > s->maximus ? impulsus : s->maximus;
        _impellere(&s->normalis, &v, normalis, moles_a, moles_b,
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
    _velocitates_scribere(&v, u);
}

interior vacuum
_resultum_solvere (
    Vinculum* u,
         f32  limen)
{
    Velocitates v         = _velocitates_legere(u);
       Quaterna normalis  = QUATERNA_LEGERE(u->normalis.e);
            i32 i;

    per (i = ZEPHYRUM; i < u->punctorum; i++)
    {
        PunctumSoluti* s = &u->puncta[i];
                  f32  impulsus;

        si (s->accessus > -limen || !(s->maximus > 0.0f))
        {
            perge;
        }
        impulsus = s->impulsus - s->normalis_moles
            * (_relativa(&s->normalis, normalis, v.a, v.a_angularis,
            v.b, v.b_angularis) + u->resultus * s->accessus);
        impulsus    = impulsus > 0.0f ? impulsus : 0.0f;
        s->maximus  = impulsus > s->maximus ? impulsus : s->maximus;
        _impellere(&s->normalis, &v, normalis, u->a->moles_inversa,
            u->b->moles_inversa, impulsus - s->impulsus);
        s->summa     += impulsus - s->impulsus;
        s->impulsus  = impulsus;
    }
    _velocitates_scribere(&v, u);
}

interior vacuum
_artare (
    Quadruplex* q,
           f32  maxima)
{
    StereometriaVector v          = _ex_quadruplici(q);
                   f32 quadratum  = _productum(v, v);

    si (quadratum > maxima * maxima)
    {
        *q = _quadruplicare(_scalare(v, maxima
            / (f32)sqrt((f64)quadratum)));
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
        + (memoriae_index)iunctionum * (magnitudo(Vinculum)
        + CORPORA_TACTUS_PUNCTA_MAXIMA * magnitudo(PunctumSoluti))
        + XVI;
}

memoriae_index
corpora_solutor_articulorum_magnitudo (
    i32 articulorum)
{
    redde corpora_articuli_magnitudo(articulorum);
}

memoriae_index
corpora_solutor_exactorum_magnitudo (
    i32 exactorum)
{
    redde corpora_exacti_magnitudo(exactorum);
}

/* impulsus tenti in subgradum alterius longitudinis */
interior vacuum
_vinculum_scalare (
    Vinculum* u,
         f32  factor,
         i32  divisio)
{
    i32 k;

    si (divisio == I)
    {
        redde;
    }
    u->volutatio = _scalare(u->volutatio, factor);
    per (k = ZEPHYRUM; k < u->punctorum; k++)
    {
        u->puncta[k].impulsus           *= factor;
        u->puncta[k].onus               *= factor;
        u->puncta[k].frictio[ZEPHYRUM]  *= factor;
        u->puncta[k].frictio[I]         *= factor;
    }
}

/* insulae contiguae quae eandem divisionem habent */
interior vacuum
_cursum_solvere (
      constans CorporaPars* pars,
    constans CorporaExitus* exitus,
                  Vinculum* vincula,
             PunctumSoluti* puncta,
                    Mobile* mobilia)
{
    constans CorporaMores* mores = pars->mores;
                   Mobile* liberum;
                   Lentor  lentor;
                   Lentor  lentor_duri;
             ArticuliOpus  articuli;
                      b32  coniuncta = pars->articulorum > ZEPHYRUM;
                      f32  h;
                      f32  frequentia;
                      i32  numerus_mobilium;
                      i32  gradus;
                      i32  i;
                      i32  passuum = mores->subgradus
                          * pars->divisio;
                      i32 k;

    h           = mores->tempus / (f32)passuum;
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
                liberum->velocitas = _quadruplicare(_scalare(
                    j->normalis, j->celeritas));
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
        vincula[i].a       = m[ZEPHYRUM];
        vincula[i].b       = m[I];
        vincula[i].puncta  = puncta;
        puncta             += j->punctorum;
        _vinculum_parare(&vincula[i], j, c[ZEPHYRUM], c[I]);
        _vinculum_scalare(&vincula[i], 1.0f / (f32)pars->divisio,
            pars->divisio);
    }
    numerus_mobilium  = (i32)(liberum - mobilia) + I;
    si (coniuncta)
    {
        articuli         = corpora_articuli_parare(pars, mobilia, h,
            exitus);
    }

    per (gradus = ZEPHYRUM; gradus < passuum; gradus++)
    {
        per (i = ZEPHYRUM; i < pars->corporum; i++)
        {
            constans CorporaCorpus* c =
                &pars->corpora[pars->ordo_corporum[i]];

            mobilia[i].velocitas = _quadruplicare(_secundum(
                _ex_quadruplici(&mobilia[i].velocitas),
                mores->gravitas, h));
            si ((c->vexilla & CORPUS_GYRANS) != ZEPHYRUM)
            {
                _gyrare(&mobilia[i], c, h);
            }
        }
        si (coniuncta)
        {
            corpora_articuli_iterare(&articuli);
        }
        per (i = ZEPHYRUM; i < pars->iunctionum; i++)
        {
            _impulsus_iterare(&vincula[i]);
        }
        si (coniuncta)
        {
            corpora_articuli_solvere(&articuli, FALSUM);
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
                    _ex_quadruplici(&q->angularis), h);
            }
            QUATERNA_SCRIBERE(q->motus.e, QUATERNA_ADDERE(
                QUATERNA_LEGERE(q->motus.e), QUATERNA_MULTIPLICARE(
                QUATERNA_LEGERE(q->velocitas.e), QUATERNA_OMNIA(h))));
            QUATERNA_SCRIBERE(q->rotatio.e, QUATERNA_ADDERE(
                QUATERNA_LEGERE(q->rotatio.e), QUATERNA_MULTIPLICARE(
                QUATERNA_LEGERE(q->angularis.e), QUATERNA_OMNIA(h))));
        }
        si (coniuncta)
        {
            corpora_articuli_promovere(&articuli);
            corpora_articuli_solvere(&articuli, VERUM);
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
    si (coniuncta)
    {
        corpora_articuli_finire(&articuli);
    }

    per (i = ZEPHYRUM; i < pars->corporum; i++)
    {
        exitus->motus[i].centrum = _addere(
            pars->corpora[pars->ordo_corporum[i]].centrum,
            _ex_quadruplici(&mobilia[i].motus));
        exitus->motus[i].versio     = mobilia[i].versio;
        exitus->motus[i].velocitas  = _ex_quadruplici(
            &mobilia[i].velocitas);
        exitus->motus[i].angularis  = _ex_quadruplici(
            &mobilia[i].angularis);
    }
    per (i = ZEPHYRUM; i < pars->iunctionum; i++)
    {
                 Vinculum* u = &vincula[i];
          CorporaImpulsus* e = &exitus->impulsus[i];

        /* status impulsus subgradus integri tenet */
        _vinculum_scalare(u, (f32)pars->divisio, pars->divisio);
        memset(e, ZEPHYRUM, magnitudo(*e));
        e->volutatio = u->resistentia > 0.0f ? u->volutatio
            : _vector(0.0f, 0.0f, 0.0f);
        per (k = ZEPHYRUM; k < u->punctorum; k++)
        {
            constans PunctumSoluti* s = &u->puncta[k];

            e->impulsus[k]  = s->impulsus;
            e->frictio[k]   = _addere(_scalare(
                _ex_quadruplici(&u->tangentes[ZEPHYRUM]),
                s->frictio[ZEPHYRUM]), _scalare(
                _ex_quadruplici(&u->tangentes[I]), s->frictio[I]));
            e->summa       += s->summa;
            si (s->maximus > 0.0f && -s->accessus > e->velocitas)
            {
                e->velocitas = -s->accessus;
            }
        }
    }
}

/* pars pars->prima usque ad pars->ultra ut pars propria */
interior CorporaPars
_cursum_facere (
    constans CorporaPars* pars,
                     i32  prima,
                     i32  ultra)
{
    CorporaPars c = *pars;
            i32 j = pars->initia_iunctionum[prima];
            i32 a = pars->initia_articulorum[prima];

    c.prima             = prima;
    c.ultra             = ultra;
    c.initium           = pars->initia_corporum[prima];
    c.corporum          = pars->initia_corporum[ultra] - c.initium;
    c.ordo_corporum     += c.initium - pars->initium;
    c.iunctionum        = pars->initia_iunctionum[ultra] - j;
    c.ordo_iunctionum   += j - pars->initia_iunctionum[pars->prima];
    c.articulorum       = pars->initia_articulorum[ultra] - a;
    c.ordo_articulorum  += a - pars->initia_articulorum[pars->prima];
    c.exactorum         = corpora_articuli_exacti(&c);
    redde c;
}

CorporaExitus
corpora_solutor_solvere (
    constans CorporaPars* pars,
                  vacuum* memoria)
{
     CorporaExitus  exitus;
     CorporaExitus  cursus_exitus;
          Vinculum* vincula;
     PunctumSoluti* puncta;
            Mobile* mobilia;
       CorporaPars  cursus;
       CorporaPars  insula;
    memoriae_index  sedes;
               i32  prima;
               i32  k;

    /* vincula prima, quia indices tenent */
    vincula  = (Vinculum*)memoria;
    sedes    = (memoriae_index)pars->iunctionum * magnitudo(Vinculum);
    puncta   = (PunctumSoluti*)(vacuum*)((character*)memoria + sedes);
    sedes += (memoriae_index)pars->iunctionum
        * CORPORA_TACTUS_PUNCTA_MAXIMA * magnitudo(PunctumSoluti);
    mobilia = (Mobile*)(vacuum*)((character*)memoria + sedes);
    sedes += ((memoriae_index)pars->corporum + pars->iunctionum + I)
        * magnitudo(Mobile);
    exitus.motus = (CorporaMotus*)(vacuum*)((character*)memoria
        + sedes);
    sedes += (memoriae_index)pars->corporum * magnitudo(CorporaMotus);
    exitus.impulsus = (CorporaImpulsus*)(vacuum*)((character*)memoria
        + sedes);
    exitus.articuli = NIHIL;
    exitus.regimina = NIHIL;
    si (pars->articulorum > ZEPHYRUM)
    {
        corpora_articuli_exitum_locare(pars, &exitus);
    }
    cursus          = *pars;
    cursus.divisio  = I;
    si (pars->exactorum == ZEPHYRUM)
    {
        _cursum_solvere(&cursus, &exitus, vincula, puncta, mobilia);
        redde exitus;
    }
    /* insula tensa subgradus suos dividit, ceterae non */
    per (prima = pars->prima; prima < pars->ultra; prima = k)
    {
        cursus          = _cursum_facere(pars, prima, prima + I);
        cursus.divisio  = corpora_articuli_divisio(&cursus);
        per (k = prima + I; k < pars->ultra; k++)
        {
            insula = _cursum_facere(pars, k, k + I);
            si (corpora_articuli_divisio(&insula) != cursus.divisio)
            {
                frange;
            }
        }
        insula          = _cursum_facere(pars, prima, k);
        insula.divisio  = cursus.divisio;
        cursus_exitus.motus     = exitus.motus + (insula.initium
            - pars->initium);
        cursus_exitus.impulsus  = exitus.impulsus
            + (insula.ordo_iunctionum - pars->ordo_iunctionum);
        cursus_exitus.articuli  = exitus.articuli
            + (insula.ordo_articulorum - pars->ordo_articulorum);
        cursus_exitus.regimina  = exitus.regimina
            + (insula.ordo_articulorum - pars->ordo_articulorum);
        _cursum_solvere(&insula, &cursus_exitus, vincula, puncta,
            mobilia);
    }
    redde exitus;
}
