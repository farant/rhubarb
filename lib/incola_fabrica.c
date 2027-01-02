/* incola_fabrica.c - vide incola_fabrica.h */

#include "incola_fabrica.h"
#include <math.h>
#include <string.h>

#define TABULAE_LATUS        DXII
#define TABULAE_ALTITUDO     MMXLVIII   /* summa; quod opus servatur */
#define TRIANGULA_MAXIMA     16384u
#define PARVAE_ALTITUDO      MXXIV      /* incolae et instrumenta */
#define PARVAE_TRIANGULA     12288u
#define MARGO                II
#define GENUS_NULLUM         0xFFFFFFFFu
#define GRADUS               (STEREOMETRIA_PI / 180.0f)

nomen structura {
     constans character* titulus;
                    s32  parens;
     StereometriaVector  locus;
  StereometriaQuaternio  rotatio;
} Articulus;

nomen structura {
    StereometriaVector p[III];
    StereometriaVector normalis;
                   f32 st[VI];
                   s32 articulus;
                   b32 lucet;
} Triangulum;

structura IncolaFabrica {
             Piscina* piscina;
        IncolaPictor  pictor;
     constans vacuum* ctx;
    IncolaDeformator  deformator;
     constans vacuum* deformatoris;
     constans vacuum* notae;           /* partis quae nunc fit */
           Articulus  articuli[INCOLA_ARTICULI_MAXIMI];
                 i32  articulorum;
          Triangulum* triangula;
                 i32  triangula_maxima;
                 i32  altitudo_maxima;
                 i32  triangulorum;
                  i8* pixela;
                 i32  pluteus_x;
                 i32  pluteus_y;
                 i32  pluteus_altitudo;
                 f32  densitas;        /* texella per unitatem */
                 b32  fracta;
                 b32  lucentia;        /* genera lucentia data sunt */
                 i32  genus_lucens;    /* primum eorum */
                 b32  lucet;           /* cancellus qui nunc fit */
};

interior IncolaFabrica*
_creare (
             Piscina* piscina,
        IncolaPictor  pictor,
     constans vacuum* ctx,
                 i32  triangula,
                 i32  altitudo)
{
    IncolaFabrica* f = (IncolaFabrica*)piscina_allocare_ordinatum(
        piscina, magnitudo(IncolaFabrica), VIII);

    si (!f)
    {
        redde NIHIL;
    }
    memset(f, ZEPHYRUM, magnitudo(*f));
    f->piscina  = piscina;
    f->pictor   = pictor;
    f->ctx      = ctx;
    f->densitas = INCOLA_DENSITAS;
    f->triangula_maxima  = triangula;
    f->altitudo_maxima   = altitudo;
    f->triangula         = (Triangulum*)piscina_allocare_ordinatum(
        piscina, (memoriae_index)triangula * magnitudo(Triangulum),
        VIII);
    f->pixela            = (i8*)piscina_allocare(piscina,
        (memoriae_index)TABULAE_LATUS * altitudo * IV);
    si (!f->triangula || !f->pixela)
    {
        redde NIHIL;
    }
    memset(f->pixela, CCLV, (memoriae_index)TABULAE_LATUS * altitudo
        * IV);
    redde f;
}

IncolaFabrica*
incola_fabrica_creare (
             Piscina* piscina,
        IncolaPictor  pictor,
     constans vacuum* ctx)
{
    redde _creare(piscina, pictor, ctx, TRIANGULA_MAXIMA,
        TABULAE_ALTITUDO);
}

IncolaFabrica*
incola_fabrica_parvam_creare (
             Piscina* piscina,
        IncolaPictor  pictor,
     constans vacuum* ctx)
{
    redde _creare(piscina, pictor, ctx, PARVAE_TRIANGULA,
        PARVAE_ALTITUDO);
}

vacuum
incola_fabrica_lucere (
    IncolaFabrica* f,
              i32  genus)
{
    f->lucentia      = VERUM;
    f->genus_lucens  = genus;
}

vacuum
incola_fabrica_notare (
       IncolaFabrica* f,
     constans vacuum* notae)
{
    f->notae = notae;
}

vacuum
incola_fabrica_densare (
    IncolaFabrica* f,
              f32  densitas)
{
    si (!(densitas > 0.0f))
    {
        f->fracta = VERUM;
        redde;
    }
    f->densitas = densitas;
}

vacuum
incola_fabrica_cardinem_ponere (
         IncolaFabrica* f,
                   s32  articulus,
    StereometriaVector  locus)
{
    si (articulus < ZEPHYRUM || articulus >= (s32)f->articulorum)
    {
        redde;
    }
    f->articuli[articulus].locus = f->deformator ? f->deformator(
        f->deformatoris, articulus, locus) : locus;
}

vacuum
incola_fabrica_deformare (
           IncolaFabrica* f,
        IncolaDeformator  deformator,
         constans vacuum* ctx)
{
    f->deformator    = deformator;
    f->deformatoris  = ctx;
}

vacuum
incola_fabrica_pictorem_ponere (
       IncolaFabrica* f,
        IncolaPictor  pictor,
     constans vacuum* ctx)
{
    f->pictor        = pictor;
    f->ctx           = ctx;
    f->notae         = NIHIL;
    f->genus_lucens  = GENUS_NULLUM;
}

s32
incola_fabrica_articulus (
             IncolaFabrica* f,
        constans character* titulus,
                       s32  parens,
        StereometriaVector  locus,
     StereometriaQuaternio  rotatio)
{
    Articulus* a;

    si (   f->articulorum >= INCOLA_ARTICULI_MAXIMI
        || parens         >= (s32)INCOLA_ARTICULI_MAXIMI)
    {
        f->fracta = VERUM;
        redde ZEPHYRUM;
    }
    a           = &f->articuli[f->articulorum];
    a->titulus  = titulus;
    a->parens   = parens;
    a->locus    = f->deformator ? f->deformator(f->deformatoris,
        (s32)f->articulorum, locus) : locus;
    a->rotatio  = rotatio;
    redde (s32)f->articulorum++;
}


/* ==================================================
 * Tabula: plutei
 * ================================================== */

interior b32
_regionem_petere (
    IncolaFabrica* f,
              i32  latitudo,
              i32  altitudo,
      IncolaRegio* regio)
{
    i32 l = latitudo + II * MARGO;
    i32 a = altitudo + II * MARGO;

    si (f->pluteus_x + l > TABULAE_LATUS)
    {
        f->pluteus_y         += f->pluteus_altitudo;
        f->pluteus_x         = ZEPHYRUM;
        f->pluteus_altitudo  = ZEPHYRUM;
    }
    si (l > TABULAE_LATUS || f->pluteus_y + a
        > f->altitudo_maxima)
    {
        f->fracta = VERUM;
        redde FALSUM;
    }
    regio->x         = f->pluteus_x + MARGO;
    regio->y         = f->pluteus_y + MARGO;
    regio->latitudo  = latitudo;
    regio->altitudo  = altitudo;
    f->pluteus_x     += l;
    si (a > f->pluteus_altitudo)
    {
        f->pluteus_altitudo = a;
    }
    redde VERUM;
}

/* explicatio cancelli: u[ordo][columna] a medio, t[ordo] a summo, in
 * unitatibus */
nomen structura {
    f32 u[INCOLA_ORDINES_MAXIMI][INCOLA_COLUMNAE_MAXIMAE];
    f32 t[INCOLA_ORDINES_MAXIMI];
    f32 dimidia;
} Explicatio;

interior f32
_distantia (
    StereometriaVector a,
    StereometriaVector b)
{
    redde stereometria_longitudo(stereometria_subtrahere(a, b));
}

interior vacuum
_explicare (
    constans IncolaCancellus* c,
                  Explicatio* e)
{
    i32 o;
    i32 k;

    e->dimidia = 0.0f;
    per (o = ZEPHYRUM; o < c->ordines; o++)
    {
        f32 longitudo  = 0.0f;
        f32 gradus     = 0.0f;

        e->u[o][ZEPHYRUM] = 0.0f;
        per (k = I; k < c->columnae; k++)
        {
            longitudo += _distantia(c->puncta[o][k],
                c->puncta[o][k - I]);
            e->u[o][k] = longitudo;
        }
        per (k = ZEPHYRUM; k < c->columnae; k++)
        {
            e->u[o][k] -= longitudo * 0.5f;
            si (o)
            {
                gradus += _distantia(c->puncta[o][k],
                    c->puncta[o - I][k]);
            }
        }
        e->t[o] = o ? e->t[o - I] + gradus / (f32)c->columnae : 0.0f;
        si (longitudo * 0.5f > e->dimidia)
        {
            e->dimidia = longitudo * 0.5f;
        }
    }
}

interior vacuum
_regionem_pingere (
                IncolaFabrica* f,
                          i32  genus,
     constans IncolaCancellus* c,
          constans Explicatio* e,
         constans IncolaRegio* r)
{
    s32 x;
    s32 y;

    per (y = -(s32)MARGO; y < (s32)(r->altitudo + MARGO); y++)
    {
        f32 t = ((f32)y + 0.5f) / (f32)r->altitudo
            * e->t[c->ordines - I];
        f32 m;
        i32 o = ZEPHYRUM;

        dum (o + II < c->ordines && t > e->t[o + I])
        {
            o++;
        }
        m = e->t[o + I] > e->t[o] ? (t - e->t[o]) / (e->t[o + I]
            - e->t[o]) : 0.0f;
        m = m < 0.0f ? 0.0f : m > 1.0f ? 1.0f : m;
        per (x = -(s32)MARGO; x < (s32)(r->latitudo + MARGO); x++)
        {
            IncolaTexellum texellum;
                       f32 u = ((f32)x + 0.5f - (f32)r->latitudo * 0.5f)
                           / f->densitas;
                       f32  a = 0.0f;
                       f32  b = 0.0f;
                       f32  n;
                       i32  k;
                        i8* pixelum = f->pixela
                            + ((memoriae_index)(((s32)r->y + y)
                               * (s32)TABULAE_LATUS + (s32)r->x + x))
                            * IV;

            per (k = ZEPHYRUM; k + I < c->columnae; k++)
            {
                a = e->u[o][k] + (e->u[o + I][k] - e->u[o][k]) * m;
                b = e->u[o][k + I] + (e->u[o + I][k + I]
                    - e->u[o][k + I]) * m;
                si (u < b || k + II == c->columnae)
                {
                    frange;
                }
            }
            n = b > a ? (u - a) / (b - a) : 0.0f;
            n = n < 0.0f ? 0.0f : n > 1.0f ? 1.0f : n;
            texellum.locus = stereometria_miscere(stereometria_miscere(
                c->puncta[o][k], c->puncta[o][k + I], n),
                stereometria_miscere(c->puncta[o + I][k],
                    c->puncta[o + I][k + I], n), m);
            texellum.x = x - (s32)(r->latitudo / II);
            texellum.y = y;
            texellum.latitudo  = (s32)((e->u[o][c->columnae - I]
                + (e->u[o + I][c->columnae - I]
                    - e->u[o][c->columnae - I]) * m) * 2.0f
                * f->densitas);
            texellum.altitudo  = (s32)r->altitudo;
            texellum.notae     = f->notae;
            f->pictor(f->ctx, genus, &texellum, pixelum);
        }
    }
}


/* ==================================================
 * Superficies
 * ================================================== */

interior vacuum
_triangulum (
          IncolaFabrica* f,
                    s32  articulus,
     StereometriaVector  a,
     StereometriaVector  b,
     StereometriaVector  c,
                    f32  st[VI],
                    b32  inversa)
{
             Triangulum* t;
     StereometriaVector  n = stereometria_crux(stereometria_subtrahere(
         b, a), stereometria_subtrahere(c, a));

    si (stereometria_longitudo(n) < 0.0000001f)
    {
        redde;
    }
    si (f->triangulorum >= f->triangula_maxima)
    {
        f->fracta = VERUM;
        redde;
    }
    t             = &f->triangula[f->triangulorum++];
    t->articulus  = articulus;
    t->lucet      = f->lucet;
    memcpy(t->st, st, magnitudo(t->st));
    t->p[ZEPHYRUM]  = a;
    t->p[I]         = b;
    t->p[II]        = c;
    si (inversa)
    {
        t->p[I]     = c;
        t->p[II]    = b;
        t->st[II]   = st[IV];
        t->st[III]  = st[V];
        t->st[IV]   = st[II];
        t->st[V]    = st[III];
        n           = stereometria_scalare(n, -1.0f);
    }
    t->normalis = stereometria_normalizare(n);
}

/* Quo spectet cancellus TOTUS: suffragium omnium facierum pro area. Una
 * facies sola (operculum planum, ala) saepe anceps est. */
interior b32
_inversus (
    constans IncolaCancellus* c)
{
    f32 summa = 0.0f;
    i32 o;
    i32 k;

    per (o = ZEPHYRUM; o + I < c->ordines; o++)
    {
        StereometriaVector intus = stereometria_miscere(c->centra[o],
            c->centra[o + I], 0.5f);

        per (k = ZEPHYRUM; k + I < c->columnae; k++)
        {
            StereometriaVector a = c->puncta[o][k];
            StereometriaVector b = c->puncta[o + I][k + I];
            StereometriaVector n = stereometria_crux(
                stereometria_subtrahere(b, a), stereometria_subtrahere(
                    c->puncta[o][k + I], c->puncta[o + I][k]));

            summa += stereometria_productum(n, stereometria_subtrahere(
                stereometria_miscere(a, b, 0.5f), intus));
        }
    }
    redde summa < 0.0f;
}

/* cancellus communis ad corpus figurae tractus */
interior vacuum
_deformare (
       constans IncolaFabrica* f,
                          s32  articulus,
     constans IncolaCancellus* c,
              IncolaCancellus* d)
{
    i32 o;
    i32 k;

    d->ordines   = c->ordines;
    d->columnae  = c->columnae;
    per (o = ZEPHYRUM; o < c->ordines; o++)
    {
        d->centra[o] = f->deformator(f->deformatoris, articulus,
            c->centra[o]);
        per (k = ZEPHYRUM; k < c->columnae; k++)
        {
            d->puncta[o][k] = f->deformator(f->deformatoris, articulus,
                c->puncta[o][k]);
        }
    }
}

vacuum
incola_fabrica_cancellum (
                 IncolaFabrica* f,
                           s32  articulus,
                           i32  genus,
      constans IncolaCancellus* communis,
                   IncolaRegio* regio)
{
 constans IncolaCancellus* c = communis;
          IncolaCancellus  tractus;
               Explicatio  e;
              IncolaRegio  propria;
              IncolaRegio* r        = regio ? regio : &propria;
                      b32  inversa;
                      i32  o;
                      i32  k;

    f->lucet = f->lucentia && genus >= f->genus_lucens;
    si (f->deformator)
    {
        _deformare(f, articulus, communis, &tractus);
        c = &tractus;
    }
    inversa = _inversus(c);
    memset(&e, ZEPHYRUM, magnitudo(e));
    _explicare(c, &e);
    si (!regio || !regio->latitudo)
    {
        i32 l = (i32)(e.dimidia * 2.0f * f->densitas + 0.99f);
        i32 a = (i32)(e.t[c->ordines - I] * f->densitas + 0.5f);

        si (!_regionem_petere(f, l ? l : I, a ? a : I, r))
        {
            redde;
        }
        _regionem_pingere(f, genus, communis, &e, r);
    }
    per (o = ZEPHYRUM; o + I < c->ordines; o++)
    {
        per (k = ZEPHYRUM; k + I < c->columnae; k++)
        {
            f32 u[IV];
            f32 t[II];
            f32 st[VI];
            i32 j;

            u[ZEPHYRUM]  = e.u[o][k];
            u[I]         = e.u[o][k + I];
            u[II]        = e.u[o + I][k];
            u[III]       = e.u[o + I][k + I];
            t[ZEPHYRUM]  = e.t[o];
            t[I]         = e.t[o + I];
            per (j = ZEPHYRUM; j < IV; j++)
            {
                u[j] = ((f32)r->x + (f32)r->latitudo * 0.5f + u[j]
                    * f->densitas) / (f32)TABULAE_LATUS;
            }
            per (j = ZEPHYRUM; j < II; j++)
            {
                t[j] = ((f32)r->y + t[j] / e.t[c->ordines - I]
                    * (f32)r->altitudo) / (f32)TABULAE_LATUS;
            }
            st[ZEPHYRUM]  = u[ZEPHYRUM];
            st[I]         = t[ZEPHYRUM];
            st[II]        = u[II];
            st[III]       = t[I];
            st[IV]        = u[III];
            st[V]         = t[I];
            _triangulum(f, articulus, c->puncta[o][k],
                c->puncta[o + I][k], c->puncta[o + I][k + I], st,
                inversa);
            st[II]   = u[III];
            st[III]  = t[I];
            st[IV]   = u[I];
            st[V]    = t[ZEPHYRUM];
            _triangulum(f, articulus, c->puncta[o][k],
                c->puncta[o + I][k + I], c->puncta[o][k + I], st,
                inversa);
        }
    }
}

vacuum
incola_fabrica_anulos (
                 IncolaFabrica* f,
                           s32  articulus,
                           i32  genus,
         constans IncolaAnulus* anuli,
                           i32  numerus,
                           i32  latera,
                           f32  angulus_a,
                           f32  angulus_b,
                   IncolaRegio* regio)
{
       IncolaCancellus c;
    StereometriaVector medium = stereometria_vector(0.0f, 0.0f, 0.0f);
                   i32 o;
                   i32 k;

    si (   numerus > INCOLA_ORDINES_MAXIMI
        || latera + I > INCOLA_COLUMNAE_MAXIMAE)
    {
        f->fracta = VERUM;
        redde;
    }
    c.ordines   = numerus;
    c.columnae  = latera + I;
    per (o = ZEPHYRUM; o < numerus; o++)
    {
        medium = stereometria_addere(medium, stereometria_scalare(
            anuli[o].centrum, 1.0f / (f32)numerus));
    }
    per (o = ZEPHYRUM; o < numerus; o++)
    {
        c.centra[o] = medium;
        per (k = ZEPHYRUM; k <= latera; k++)
        {
            f32 a = (angulus_a + (angulus_b - angulus_a) * (f32)k
                / (f32)latera) * GRADUS;
            f32 d = k % II ? 1.0f + anuli[o].dentes : 1.0f;

            c.puncta[o][k] = stereometria_addere(anuli[o].centrum,
                stereometria_addere(stereometria_scalare(anuli[o].u,
                    d * (f32)sin((f64)a)), stereometria_scalare(
                        anuli[o].v, d * (f32)cos((f64)a))));
        }
    }
    incola_fabrica_cancellum(f, articulus, genus, &c, regio);
}

vacuum
incola_fabrica_capsam (
            IncolaFabrica* f,
                      s32  articulus,
                      i32  genus,
                      i32  genus_frontis,
       StereometriaVector  centrum,
       StereometriaVector  u,
       StereometriaVector  v,
       StereometriaVector  w)
{
    i32 k;

    per (k = ZEPHYRUM; k < VI; k++)
    {
           IncolaCancellus c;
                       f32 signum  = k % II ? -1.0f : 1.0f;
        StereometriaVector n       = k < II ? w : k < IV ? u : v;
        StereometriaVector a       = k < II ? u : k < IV ? w : u;
        StereometriaVector b       = k < II ? v : k < IV ? v : w;
        StereometriaVector m = stereometria_addere(centrum,
            stereometria_scalare(n, signum));

        c.ordines           = II;
        c.columnae          = II;
        c.centra[ZEPHYRUM]  = centrum;
        c.centra[I]         = centrum;
        c.puncta[ZEPHYRUM][ZEPHYRUM] = stereometria_addere(m,
            stereometria_subtrahere(b, a));
        c.puncta[ZEPHYRUM][I]      = stereometria_addere(m,
            stereometria_addere(b, a));
        c.puncta[I][ZEPHYRUM]      = stereometria_subtrahere(m,
            stereometria_addere(b, a));
        c.puncta[I][I]             = stereometria_addere(m,
            stereometria_subtrahere(a, b));
        incola_fabrica_cancellum(f, articulus, k ? genus
            : genus_frontis, &c, NIHIL);
    }
}

vacuum
incola_fabrica_globum (
            IncolaFabrica* f,
                      s32  articulus,
                      i32  genus,
       StereometriaVector  centrum,
       StereometriaVector  u,
       StereometriaVector  v,
       StereometriaVector  w,
                      i32  latera,
              IncolaRegio* regio)
{
    IncolaAnulus anuli[INCOLA_ORDINES_MAXIMI];
             i32 zonae = latera / II < IV ? IV : latera / II;
             i32 o;

    per (o = ZEPHYRUM; o <= zonae; o++)
    {
        f32 a = STEREOMETRIA_PI * (f32)o / (f32)zonae;
        f32 r = o == ZEPHYRUM || o == zonae ? 0.0f : (f32)sin((f64)a);

        anuli[o].centrum  = stereometria_addere(centrum,
            stereometria_scalare(v, (f32)cos((f64)a)));
        anuli[o].u       = stereometria_scalare(u, r);
        anuli[o].v       = stereometria_scalare(w, r);
        anuli[o].dentes  = 0.0f;
    }
    incola_fabrica_anulos(f, articulus, genus, anuli, zonae + I, latera,
        -180.0f, 180.0f, regio);
}


/* ==================================================
 * Statua
 * ================================================== */

interior i32
_altitudo_tabulae (
    constans IncolaFabrica* f)
{
    i32 a = LXIV;

    dum (a < f->pluteus_y + f->pluteus_altitudo)
    {
        a *= II;
    }
    redde a;
}

interior vacuum
_nodum_ponere (
     constans IncolaFabrica* f,
                     Statua* statua,
                        i32  k,
                        f32  scala)
{
     constans Articulus* a      = &f->articuli[k];
            StatuaNodus* nodus  = &statua->nodi[k];
     StereometriaVector  locus  = a->locus;

    si (a->parens >= ZEPHYRUM)
    {
        locus = stereometria_subtrahere(locus,
            f->articuli[a->parens].locus);
    }
    memset(nodus, ZEPHYRUM, magnitudo(*nodus));
    nodus->parens      = a->parens;
    nodus->rete        = (s32)k;
    nodus->translatio  = stereometria_scalare(locus, scala);
    nodus->rotatio     = a->rotatio;
    nodus->scala       = stereometria_vector(1.0f, 1.0f, 1.0f);
}

interior vacuum
_articulum_implere (
     constans IncolaFabrica* f,
                     Statua* statua,
                        i32  k,
                        f32  scala,
                        f32  plicatio,
                        b32  lucet)
{
    StatuaPars* pars = &statua->partes[statua->partium++];
           i32  t;
           i32  j;

    statua->retia[k].partium++;
    pars->index_primus  = statua->verticum;
    pars->materia       = lucet ? I : ZEPHYRUM;
    per (t = ZEPHYRUM; t < f->triangulorum; t++)
    {
        constans Triangulum* o = &f->triangula[t];

        si (o->articulus != (s32)k || o->lucet != lucet)
        {
            perge;
        }
        per (j = ZEPHYRUM; j < III; j++)
        {
                           i32 n = statua->verticum++;
            StereometriaVector p = stereometria_scalare(
                stereometria_subtrahere(o->p[j], f->articuli[k].locus),
                scala);
                           f32* v = statua->positiones + n * III;

            v[ZEPHYRUM]  = p.x;
            v[I]         = p.y;
            v[II]        = p.z;
            v                                   = statua->normales
                + n * III;
            v[ZEPHYRUM]                  = o->normalis.x;
            v[I]                         = o->normalis.y;
            v[II]                        = o->normalis.z;
            statua->coordinatae[n * II]  = o->st[j * II];
            statua->coordinatae[n * II + I]     = o->st[j * II + I]
                * plicatio;
            statua->indices[n]                  = n;
        }
    }
    pars->indicum = statua->verticum - pars->index_primus;
}

interior b32
_articulus_lucet (
    constans IncolaFabrica* f,
                       i32  k)
{
    i32 t;

    per (t = ZEPHYRUM; f->lucentia && t < f->triangulorum; t++)
    {
        si (   f->triangula[t].lucet
            && f->triangula[t].articulus == (s32)k)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

interior vacuum*
_vacuatum (
           Piscina* piscina,
    memoriae_index  mensura)
{
    vacuum* p = piscina_allocare_ordinatum(piscina, mensura, VIII);

    si (p)
    {
        memset(p, ZEPHYRUM, mensura);
    }
    redde p;
}

Statua*
incola_fabrica_finire (
    IncolaFabrica* f,
              f32  scala)
{
           Statua* s;
          Piscina* p = f->piscina;
    StatuaMateria* materia;
   memoriae_index  n = (memoriae_index)f->articulorum;
   memoriae_index  v = (memoriae_index)f->triangulorum * III;
              i32  k;

    si (f->fracta || !f->triangulorum)
    {
        redde NIHIL;
    }
    per (k = ZEPHYRUM; k < f->articulorum; k++)
    {
        si (f->articuli[k].parens >= (s32)f->articulorum)
        {
            redde NIHIL;
        }
    }
    s = (Statua*)_vacuatum(p, magnitudo(*s));
    si (!s)
    {
        redde NIHIL;
    }
    s->nodi         = (StatuaNodus*)_vacuatum(p, n
        * magnitudo(StatuaNodus));
    s->retia        = (StatuaRete*)_vacuatum(p, n
        * magnitudo(StatuaRete));
    s->partes       = (StatuaPars*)_vacuatum(p, II * n
        * magnitudo(StatuaPars));
    s->positiones   = (f32*)_vacuatum(p, v * III * magnitudo(f32));
    s->normales     = (f32*)_vacuatum(p, v * III * magnitudo(f32));
    s->coordinatae  = (f32*)_vacuatum(p, v * II * magnitudo(f32));
    s->indices      = (i32*)_vacuatum(p, v * magnitudo(i32));
    s->materiae     = (StatuaMateria*)_vacuatum(p,
        II * magnitudo(StatuaMateria));
    s->texturae     = (Imago*)_vacuatum(p, magnitudo(Imago));
    si (   !s->nodi || !s->retia || !s->partes || !s->positiones
        || !s->normales || !s->coordinatae || !s->indices
        || !s->materiae || !s->texturae)
    {
        redde NIHIL;
    }
    s->nodorum             = f->articulorum;
    s->retium              = f->articulorum;
    s->materiarum          = f->lucentia ? II : I;
    s->texturarum          = I;
    s->unitates_mundi      = VERUM;
    s->texturae->pixela    = f->pixela;
    s->texturae->latitudo  = TABULAE_LATUS;
    s->texturae->altitudo  = _altitudo_tabulae(f);
    materia                = s->materiae;
    materia->limen_alpha   = -1.0f;
    per (k = ZEPHYRUM; k < IV; k++)
    {
        materia->color[k] = 1.0f;
    }
    s->materiae[I]           = *materia;
    s->materiae[I].emissiva  = VERUM;
    per (k = ZEPHYRUM; k < f->articulorum; k++)
    {
        _nodum_ponere(f, s, k, scala);
        s->retia[k].pars_prima = s->partium;
        _articulum_implere(f, s, k, scala, (f32)TABULAE_LATUS
            / (f32)s->texturae->altitudo, FALSUM);
        si (_articulus_lucet(f, k))
        {
            _articulum_implere(f, s, k, scala, (f32)TABULAE_LATUS
                / (f32)s->texturae->altitudo, VERUM);
        }
    }
    s->indicum = s->verticum;
    redde statua_finire(s, p) ? s : NIHIL;
}
