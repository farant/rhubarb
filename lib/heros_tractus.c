/* heros_tractus.c - vide heros_tractus.h */

#include "heros_tractus.h"
#include "artus.h"
#include "chorda.h"
#include "heros.h"
#include "heros_sagittarius.h"
#include "membrum_flexum.h"
#include "piscina.h"
#include "sceletus.h"
#include "statua_mensura.h"
#include <math.h>
#include <string.h>

#define GRADUS       (STEREOMETRIA_PI / 180.0f)
#define STADIA       IV        /* tensiones quae probantur */
#define VERSIONES    IV        /* arcu pleno */
#define PRIORES      III       /* arcu laxo, partes eius */
#define POLI         IX
#define POLUS_MINIMUS  (-1.95f)   /* radiantes; angustius quam
                                  * sceletus_fines */
#define POLUS_MAXIMUS  2.50f
#define EMISSIO_MANET  0.24f     /* secundae */
#define EMISSIO_REDIT  0.30f
#define EXTENSUM     0.96f     /* pars bracchii quae tendi potest */
#define FLEXUM       0.30f     /* minus: cubitus nimis plicatur */
#define SPATIUM      0.05f     /* bracchium crassum est */
#define FILUM_LIBER  0.02f     /* nervus et cornua */
#define TANGIT       50.0f     /* poena, per unitatem altitudinis */
#define PROPE        8.0f      /* intra spatium tantum */
#define CUNEI        XXIV      /* petasus: per circuitum et radium */
#define ANULI        XII
#define SECTIO       X         /* triangula in puncta secantur */
#define NIMIUM       1.0e9f

/* PETASUS: inter superficiem imam et summam cuiusque cellae. Sub ala
 * liberum est (tonna sceleti id non novit, et petasum qui per se
 * movetur praeterit) */
nomen structura {
                b32 adest;
                f32 radius;
                f32 ora[CUNEI];               /* radius extremus */
                f32 imum[CUNEI][ANULI];
                f32 summum[CUNEI][ANULI];     /* < imum: vacua */
} Petasus;

/* totum corpus eius partis continet: quod extra est non tangit */
nomen structura {
    StereometriaVector medium;      /* unitates statuae */
                   f32 radius;      /* < 0: pars deest */
} Ambitus;

#define AMBITUS  III       /* truncus, caput, petasus */

nomen structura {
               Petasus  petasus;
              Sceletus  sceletus;
         HerosMensurae  mensurae;
                   f32  scala;
                   f32  solum;             /* imum statuae */
                   f32  a;                 /* bracchium, mundi */
                   f32  b;
                   f32  palma;
    StereometriaMatrix* matrices[STADIA];  /* truncus iam versus */
    StereometriaVector  umeri[STADIA][II];
               Ambitus  ambitus[STADIA][AMBITUS];
} Metiens;

/* cubitus dexter: foras, sursum, retro */
hic_manens constans f32 POLI_DEXTRI[POLI][III] = {
    { -1.0f,  0.6f, -0.3f }, { -1.0f, 0.3f, -0.3f },
    { -0.8f,  1.0f, -0.4f }, { -1.0f, 0.0f, -0.4f },
    { -0.5f,  0.6f, -1.0f }, { -0.5f, 0.0f, -1.0f },
    { -1.0f, -0.3f, -0.2f }, { -0.7f, -0.6f, -0.4f },
    {  0.0f,  0.3f, -1.0f }
};

interior StereometriaVector
_v (
    f32 x,
    f32 y,
    f32 z)
{
    redde stereometria_vector(x, y, z);
}

interior f32
_inter (
    f32 a,
    f32 b,
    f32 t)
{
    redde a + (b - a) * t;
}

interior StereometriaVector
_in_matrice (
    constans StereometriaMatrix* m,
             StereometriaVector  p)
{
    f32 r[III];
    i32 k;

    p = stereometria_subtrahere(p, _v(m->e[XII], m->e[XIII],
        m->e[XIV]));
    per (k = ZEPHYRUM; k < III; k++)
    {
        constans f32* c = m->e + (memoriae_index)IV * k;
                 f32  q = c[ZEPHYRUM] * c[ZEPHYRUM] + c[I] * c[I]
                     + c[II] * c[II];

        r[k] = q > 1.0e-12f ? (c[ZEPHYRUM] * p.x + c[I] * p.y + c[II]
            * p.z) / q : 0.0f;
    }
    redde _v(r[ZEPHYRUM], r[I], r[II]);
}

interior i32
_cuneus (
    StereometriaVector p)
{
    f32 g = (f32)atan2((f64)p.x, (f64)p.z) / (2.0f
        * STEREOMETRIA_PI);

    redde (i32)((g < 0.0f ? g + 1.0f : g) * (f32)CUNEI) % CUNEI;
}

/* puncta omnium triangulorum petasi; @scribit FALSUM: solum radius */
interior vacuum
_petasum_percurrere (
     constans Metiens* m,
      constans Statua* s,
              Petasus* petasus,
                  i32  nodus,
                  b32  scribit)
{
    constans StatuaRete* r;
                    i32  j;
                    i32  k;
                    i32  q;

    si (s->nodi[nodus].rete < ZEPHYRUM)
    {
        redde;
    }
    r = &s->retia[s->nodi[nodus].rete];
    per (j = r->pars_prima; j < r->pars_prima + r->partium; j++)
    {
        per (k = ZEPHYRUM; k + II < s->partes[j].indicum; k += III)
        {
            StereometriaVector p[III];
                           i32 l;

            per (l = ZEPHYRUM; l < III; l++)
            {
                constans f32* v = s->positiones + (memoriae_index)III
                    * s->indices[s->partes[j].index_primus + k + l];

                p[l] = _in_matrice(&m->sceletus.quies[HEROIS_PILLEUS],
                    stereometria_punctum_transformare(
                        m->sceletus.quies[nodus], _v(v[ZEPHYRUM], v[I],
                            v[II]), NIHIL));
            }
            per (q = ZEPHYRUM; q < (SECTIO + I) * (SECTIO + I); q++)
            {
                               f32 a = (f32)(q % (SECTIO + I))
                                   / (f32)SECTIO;
                               f32 b = (f32)(q / (SECTIO + I))
                                   / (f32)SECTIO;
                StereometriaVector t;
                               f32 l_r;
                               i32 c;
                               i32 n;

                si (a + b > 1.0001f)
                {
                    perge;
                }
                t = stereometria_addere(p[ZEPHYRUM],
                    stereometria_addere(stereometria_scalare(
                        stereometria_subtrahere(p[I], p[ZEPHYRUM]), a),
                        stereometria_scalare(stereometria_subtrahere(
                            p[II], p[ZEPHYRUM]), b)));
                l_r = (f32)sqrt((f64)(t.x * t.x + t.z * t.z));
                si (!scribit)
                {
                    petasus->radius = l_r > petasus->radius ? l_r
                        : petasus->radius;
                    perge;
                }
                c = _cuneus(t);
                n = (i32)(l_r / petasus->radius * (f32)ANULI);
                n = n >= ANULI ? ANULI - I : n;
                petasus->ora[c] = l_r > petasus->ora[c] ? l_r
                    : petasus->ora[c];
                petasus->imum[c][n] = t.y < petasus->imum[c][n] ? t.y
                    : petasus->imum[c][n];
                petasus->summum[c][n] = t.y > petasus->summum[c][n]
                    ? t.y : petasus->summum[c][n];
            }
        }
    }
}

interior vacuum
_petasum_legere (
             Metiens* m,
     constans Statua* s)
{
    Petasus* p = &m->petasus;
        i32  c;
        i32  n;

    memset(p, ZEPHYRUM, magnitudo(*p));
    _petasum_percurrere(m, s, p, HEROIS_PILLEUS, FALSUM);
    _petasum_percurrere(m, s, p, HEROIS_PETASI_APEX, FALSUM);
    si (p->radius < 0.0001f)
    {
        redde;
    }
    p->adest = VERUM;
    per (c = ZEPHYRUM; c < CUNEI; c++)
    {
        per (n = ZEPHYRUM; n < ANULI; n++)
        {
            p->imum[c][n]    = NIMIUM;
            p->summum[c][n]  = -NIMIUM;
        }
    }
    _petasum_percurrere(m, s, p, HEROIS_PILLEUS, VERUM);
    _petasum_percurrere(m, s, p, HEROIS_PETASI_APEX, VERUM);
}

/* unitates mundi; 0: extra petasum */
interior f32
_intra_petasum (
               constans Metiens* m,
    constans StereometriaMatrix* matrices,
             StereometriaVector  p,
                            f32  spatium)
{
               constans Petasus* t = &m->petasus;
    constans StereometriaMatrix* q = &matrices[HEROIS_PILLEUS];
                            f32  u;
                            f32  r;
                            f32  d;
                            f32  e;
                            i32  c;
                            i32  n;

    si (!t->adest)
    {
        redde 0.0f;
    }
    /* unitas nodi in mundo */
    u  = m->scala * (f32)sqrt((f64)(q->e[IV] * q->e[IV] + q->e[V]
        * q->e[V] + q->e[VI] * q->e[VI]));
    p = _in_matrice(q, p);
    r = (f32)sqrt((f64)(p.x * p.x + p.z * p.z));
    c = _cuneus(p);
    n = (i32)(r / t->radius * (f32)ANULI);
    n = n >= ANULI ? ANULI - I : n;
    si (t->summum[c][n] < t->imum[c][n])
    {
        redde 0.0f;
    }
    d = (t->ora[c] - r) * u + spatium;
    e = (t->summum[c][n] - p.y) * u + spatium;
    d = e < d ? e : d;
    e = (p.y - t->imum[c][n]) * u + spatium;
    d = e < d ? e : d;
    redde d > 0.0f ? d : 0.0f;
}

/* @p, @spatium: unitates statuae. Spatium ad latera et sursum additur,
 * ergo in angulo longius quam ipsum */
interior b32
_extra (
         constans Ambitus* a,
       StereometriaVector  p,
                      f32  spatium)
{
    StereometriaVector v = stereometria_subtrahere(p, a->medium);
                   f32 r = a->radius + spatium * 1.5f;

    redde a->radius < 0.0f || v.x * v.x + v.y * v.y + v.z * v.z > r * r;
}

/* ambitus cylindri in nodo  stantis; ,  in nodo */
interior vacuum
_ambitum_ponere (
                        Ambitus* a,
    constans StereometriaMatrix* q,
             StereometriaVector  medium,
                            f32  radius,
                            f32  semis)
{
    f32 u = (f32)sqrt((f64)(q->e[IV] * q->e[IV] + q->e[V] * q->e[V]
        + q->e[VI] * q->e[VI]));

    a->medium = stereometria_punctum_transformare(*q, medium, NIHIL);
    a->radius = (f32)sqrt((f64)(radius * radius + semis * semis)) * u
        * 1.001f + 0.0001f;
}

interior vacuum
_ambitus_tonnae (
                        Ambitus* a,
               constans Metiens* m,
    constans StereometriaMatrix* matrices,
         constans SceletusTonna* t,
                            s32  nodus)
{
    f32 radius = 0.0f;
    f32 u;
    i32 f;
    i32 k;

    a->radius = -1.0f;
    si (!t->adest || nodus < ZEPHYRUM)
    {
        redde;
    }
    per (f = ZEPHYRUM; f < SCELETUS_FASCIAE; f++)
    {
        per (k = ZEPHYRUM; k < SCELETUS_CUNEI; k++)
        {
            radius = t->radii[f][k] > radius ? t->radii[f][k] : radius;
        }
    }
    /* tonna in statua quiescente mensa est, non in nodo */
    {
        constans StereometriaMatrix* q = &m->sceletus.quies[nodus];

        u = (f32)sqrt((f64)(q->e[IV] * q->e[IV] + q->e[V] * q->e[V]
            + q->e[VI] * q->e[VI]));
        si (u < 0.000001f)
        {
            redde;
        }
        _ambitum_ponere(a, &matrices[nodus], _in_matrice(q, _v(
            t->medium.x, (t->imum + t->summum) * 0.5f, t->medium.z)),
            radius / u, (t->summum - t->imum) * 0.5f / u);
    }
}

/* matrices huius stadii iam positae sunt */
interior vacuum
_ambitus_ponere (
    Metiens* m,
        i32  stadium)
{
    constans StereometriaMatrix* q       = m->matrices[stadium];
                        Ambitus* a       = m->ambitus[stadium];
               constans Petasus* p       = &m->petasus;
                            f32  imum    = NIMIUM;
                            f32  summum  = -NIMIUM;
                            i32  c;
                            i32  n;

    _ambitus_tonnae(&a[ZEPHYRUM], m, q, &m->sceletus.corpus,
        m->sceletus.nodi[SCELETUS_CORPUS]);
    _ambitus_tonnae(&a[I], m, q, &m->sceletus.caput,
        m->sceletus.nodi[SCELETUS_CAPUT]);
    a[II].radius = -1.0f;
    si (!p->adest)
    {
        redde;
    }
    per (c = ZEPHYRUM; c < CUNEI; c++)
    {
        per (n = ZEPHYRUM; n < ANULI; n++)
        {
            si (p->summum[c][n] >= p->imum[c][n])
            {
                imum    = p->imum[c][n] < imum ? p->imum[c][n] : imum;
                summum  = p->summum[c][n] > summum ? p->summum[c][n]
                    : summum;
            }
        }
    }
    _ambitum_ponere(&a[II], &q[HEROIS_PILLEUS], _v(0.0f, (imum + summum)
        * 0.5f, 0.0f), p->radius, (summum - imum) * 0.5f);
}

/* quam alte punctum mundi intra truncum aut caput sit, @spatium
 * additum; 0: libere */
interior f32
_intra (
    constans Metiens* m,
                 i32  stadium,
  StereometriaVector  p,
                 f32  spatium)
{
    constans Ambitus* a      = m->ambitus[stadium];
                 f32  extra  = spatium / m->scala;
                 f32  summa  = 0.0f;
                 i32  k;

    p = _v(p.x / m->scala, p.y / m->scala + m->solum, p.z / m->scala);
    si (!_extra(&a[II], p, extra))
    {
        summa = _intra_petasum(m, m->matrices[stadium], p, spatium);
    }
    per (k = (i32)SCELETUS_CORPUS; k <= (i32)SCELETUS_CAPUT; k++)
    {
        f32 d;

        si (_extra(&a[k == (i32)SCELETUS_CAPUT ? I : ZEPHYRUM], p,
            extra))
        {
            perge;
        }
        d = sceletus_intra(&m->sceletus, m->matrices[stadium], k, p)
            * m->scala + spatium;

        /* extra fasciam altitudinis: -1, ergo libere */
        summa = d > summa ? d : summa;
    }
    redde summa;
}

/* @tactus solum crescit cum ipsum corpus intratur, non spatium */
interior f32
_poena_loci (
    constans Metiens* m,
                 i32  stadium,
  StereometriaVector  p,
                 f32  spatium,
                 f32* tactus)
{
    f32 d      = _intra(m, stadium, p, spatium);
    f32 intus  = d > spatium ? d - spatium : 0.0f;

    *tactus += intus;
    redde d * PROPE + intus * TANGIT;
}

/* rotatio minima ab @a ad @b vectori @v applicata */
interior StereometriaVector
_conversum (
    StereometriaVector a,
    StereometriaVector b,
    StereometriaVector v)
{
                   f32 c = stereometria_productum(a, b);
    StereometriaVector w = stereometria_crux(a, b);

    redde stereometria_addere(stereometria_addere(
        stereometria_scalare(v, c), stereometria_crux(w, v)),
        stereometria_scalare(w, stereometria_productum(w, v) / (1.0f
            + c + 0.0001f)));
}

/* quot radiantes cubitus extra id spectet quod umerus sinit (0 retro
 * bracchio pendente, + foras: SCELETUS_CUBITUS_POLUS) */
interior f32
_cubitus_tortus (
          constans Metiens* m,
                       i32  stadium,
                       i32  latus,
    constans MembrumFlexum* f)
{
          constans f32* e = m->matrices[stadium][HEROIS_CORPUS].e;
    StereometriaVector  pendens  = stereometria_normalizare(_v(-e[IV],
        -e[V], -e[VI]));
    StereometriaVector retro    = stereometria_normalizare(_v(
        -e[VIII], -e[IX], -e[X]));
    StereometriaVector foras    = stereometria_scalare(
        stereometria_normalizare(_v(e[ZEPHYRUM], e[I], e[II])), latus
            ? -1.0f : 1.0f);
    StereometriaVector membrum  = stereometria_normalizare(
        stereometria_subtrahere(f->finis, f->radix));
    StereometriaVector spectat  = stereometria_subtrahere(f->medium,
        f->radix);
    f32 g;

    spectat = stereometria_subtrahere(spectat, stereometria_scalare(
        membrum, stereometria_productum(spectat, membrum)));
    g = (f32)atan2((f64)stereometria_productum(spectat, _conversum(
        pendens, membrum, foras)), (f64)stereometria_productum(spectat,
            _conversum(pendens, membrum, retro)));
    redde g > POLUS_MAXIMUS ? g - POLUS_MAXIMUS : g < POLUS_MINIMUS
        ? POLUS_MINIMUS - g : 0.0f;
}

/* poena bracchii cuius pugnus in @pugno est. Poenae solum crescunt:
 * cum @ante et haec @finem attingunt, electio iam reiecta est et
 * cetera puncta non quaeruntur */
interior f32
_bracchium (
    constans Metiens* m,
                 i32  stadium,
                 i32  latus,
  StereometriaVector  pugnus,
  StereometriaVector  polus,
                 f32  ante,
                 f32  finis,
                 f32* tactus)
{
    StereometriaVector umerus = m->umeri[stadium][latus];
    StereometriaVector carpus = pugnus;
    StereometriaVector via;
         MembrumFlexum f;
                   f32 l;
                   f32 poena   = 0.0f;
                   i32 k;

    carpus.z  -= m->palma;
    via       = stereometria_subtrahere(carpus, umerus);
    l         = stereometria_longitudo(via) / (m->a + m->b);
    si (l > EXTENSUM + 0.02f)
    {
        poena += (l - EXTENSUM) * 30.0f;
    }
    si (l < FLEXUM)
    {
        poena += (FLEXUM - l) * 10.0f;
    }
    f      = membrum_flectere(umerus, carpus, m->a, m->b, polus);
    poena  += _cubitus_tortus(m, stadium, latus, &f) * 4.0f;
    per (k = ZEPHYRUM; k <= IV && ante + poena < finis; k++)
    {
        f32 t = (f32)k / 4.0f;

        poena += _poena_loci(m, stadium, stereometria_addere(f.medium,
            stereometria_scalare(stereometria_subtrahere(f.finis,
                f.medium), t)), SPATIUM, tactus);
    }
    si (ante + poena >= finis)
    {
        redde poena;
    }
    redde poena + _poena_loci(m, stadium, pugnus, SPATIUM, tactus);
}

interior f32
_tensio (
    i32 stadium)
{
    redde (f32)stadium / (f32)(STADIA - I);
}

/* nervus, sagitta, cornua; @ante et @finis ut in _bracchium */
interior f32
_arcus (
         constans Metiens* m,
    constans HerosTractus* t,
                      f32  ante,
                      f32  finis,
                      f32* tactus)
{
    f32 summa  = 0.0f;
    i32 stadium;
    i32 u;
    i32 k;

    per (stadium = ZEPHYRUM; stadium < STADIA; stadium++)
    {
        HerosTractusGradus g;
                       f32 s;
                       f32 c;

        heros_tractus_gradum(t, _tensio(stadium), &g);
        s = (f32)sin((f64)g.inclinatio);
        c = (f32)cos((f64)g.inclinatio);
        per (u = ZEPHYRUM; u < II; u++)
        {
            f32 h = (u ? HEROS_ARCUS_CORNU : -HEROS_ARCUS_CORNU)
                * t->arcus;
            StereometriaVector cornu = _v(-t->dextra - h * s, t->altum
                + h * c, g.ante + HEROS_ARCUS_NERVUS * t->arcus);
            StereometriaVector nodus = _v(-t->dextra, t->altum, g.ante
                + g.nervus);

            per (k = ZEPHYRUM; k <= V && ante + summa < finis; k++)
            {
                summa += _poena_loci(m, stadium,
                    stereometria_addere(nodus,
                    stereometria_scalare(stereometria_subtrahere(cornu,
                        nodus), (f32)k / 5.0f)), FILUM_LIBER, tactus);
            }
        }
        per (k = I; k <= III && ante + summa < finis; k++)
        {
            summa += _poena_loci(m, stadium, _v(-t->dextra, t->altum,
                g.ante + g.nervus * (f32)k / 4.0f), FILUM_LIBER,
                tactus);
        }
    }
    redde summa;
}

vacuum
heros_tractus_gradum (
    constans HerosTractus* t,
                      f32  tensio,
      HerosTractusGradus*  gradus)
{
    tensio          = tensio < 0.0f ? 0.0f : tensio > 1.0f ? 1.0f
        : tensio;
    gradus->ante    = _inter(t->ante[ZEPHYRUM], t->ante[I],
        tensio);
    gradus->nervus  = HEROS_ARCUS_NERVUS * t->arcus - t->via * tensio;
    gradus->versio  = _inter(t->versio[ZEPHYRUM], t->versio[I],
        tensio);
    gradus->inclinatio = _inter(t->inclinatio[ZEPHYRUM],
        t->inclinatio[I], tensio);
}

/* quam longe ante umerum pugnus in linea esse possit */
interior f32
_ante_umerum (
    constans Metiens* m,
                 i32  stadium,
                 i32  latus,
                 f32  x,
                 f32  y)
{
    f32 l   = (m->a + m->b) * EXTENSUM;
    f32 dx  = x - m->umeri[stadium][latus].x;
    f32 dy  = y - m->umeri[stadium][latus].y;
    f32 q   = l * l - dx * dx - dy * dy;

    redde m->umeri[stadium][latus].z + m->palma + (q > 0.0f
        ? (f32)sqrt((f64)q) : 0.0f);
}

/* habitus corporis: truncus vertitur, caput metam spectat */
interior vacuum
_stadia_ponere (
         Metiens* m,
 constans Statua* statua,
    HerosTractus* t)
{
    s32 quies = statua_cyclum_invenire(statua, "idle", NIHIL);
    i32 k;
    i32 l;

    per (k = ZEPHYRUM; k < STADIA; k++)
    {
        HerosTractusGradus g;

        heros_tractus_gradum(t, _tensio(k), &g);
        statua_positura(statua, quies, 0.0f, m->matrices[k]);
        artus_os_vertere(&m->sceletus, m->matrices[k], SCELETUS_CORPUS,
            stereometria_quaternio_ex_axe(_v(0.0f, 1.0f, 0.0f),
                -g.versio));
        artus_os_vertere(&m->sceletus, m->matrices[k], SCELETUS_CAPUT,
            stereometria_quaternio_ex_axe(_v(0.0f, 1.0f, 0.0f),
                g.versio));
        per (l = ZEPHYRUM; l < II; l++)
        {
            constans StereometriaMatrix* u = &m->matrices[k][
                (i32)HEROIS_BRACCHIUM_SINISTRUM + II * l];

            m->umeri[k][l] = _v(u->e[XII] * m->scala, (u->e[XIII]
                - m->solum) * m->scala, u->e[XIV] * m->scala);
        }
        _ambitus_ponere(m, k);
    }
}

/* bracchium sinistrum per totum tractum: a via nervi non pendet */
interior f32
_sinistrum (
    constans Metiens* m,
        HerosTractus* t,
                 f32  finis,
                 f32* tactus)
{
    f32 poena = 0.0f;
    i32 k;

    t->poli[ZEPHYRUM] = _v(0.7f, -0.7f, -0.2f);
    per (k = ZEPHYRUM; k < STADIA && poena < finis; k++)
    {
        HerosTractusGradus g;

        heros_tractus_gradum(t, _tensio(k), &g);
        poena += _bracchium(m, k, ZEPHYRUM, _v(-t->dextra, t->altum,
            g.ante), t->poli[ZEPHYRUM], poena, finis, tactus);
    }
    redde poena;
}

/* cubitus dexter eo spectat ubi minime tangit; redde poenam, aut
 * plus quam @finis si melior non est */
interior f32
_dextrum (
    constans Metiens* m,
        HerosTractus* t,
                 f32  finis,
                 f32* tactus)
{
    f32 optimus   = finis;
    f32 tactus_d  = 0.0f;
    i32 k;
    i32 p;

    per (p = ZEPHYRUM; p < POLI; p++)
    {
        StereometriaVector polus = _v(POLI_DEXTRI[p][ZEPHYRUM],
            POLI_DEXTRI[p][I], POLI_DEXTRI[p][II]);
        f32 poena  = 0.03f * (f32)p;
        f32 hic    = 0.0f;

        per (k = ZEPHYRUM; k < STADIA && poena < optimus; k++)
        {
            HerosTractusGradus g;

            heros_tractus_gradum(t, _tensio(k), &g);
            poena += _bracchium(m, k, I, _v(-t->dextra, t->altum, g.ante
                + g.nervus), polus, poena, optimus, &hic);
        }
        si (poena < optimus)
        {
            optimus     = poena;
            tactus_d    = hic;
            t->poli[I]  = polus;
        }
    }
    *tactus += tactus_d;
    redde optimus;
}

/* omnes arcus inclinationes et magnitudines; @t mutatur in optimam;
 * plus quam @finis redditur si nulla sub eo est */
interior f32
_arcum_eligere (
    constans Metiens* m,
        HerosTractus* t,
                 f32  finis,
                 f32* tactus)
{
    HerosTractus optimus  = *t;
             f32 minima   = finis;
             f32 tangit   = 0.0f;
             i32 s;
             i32 k;

    per (s = ZEPHYRUM; s < V; s++)
    {
        per (k = ZEPHYRUM; k < XXXVI; k++)
        {
            HerosTractus u    = *t;
                     f32 hic  = 0.0f;
                     f32 poena;

            u.arcus                 = 1.0f - 0.1f * (f32)s;
            u.inclinatio[ZEPHYRUM]  = 0.2f + 0.2f * (f32)(k % VI);
            u.inclinatio[I]         = 0.2f + 0.2f * (f32)(k / VI);
            /* arcus inclinatus circa 0.4 a tergo pulcherrimus */
            poena = 0.4f * (f32)s + (f32)fabs((f64)u.inclinatio[
                ZEPHYRUM] - 0.4) * 0.2f + (f32)fabs((f64)u.inclinatio[I]
                - 0.4) * 0.6f;
            si (poena >= minima)
            {
                perge;
            }
            poena += _arcus(m, &u, poena, minima, &hic);
            si (poena < minima)
            {
                minima   = poena;
                optimus  = u;
                tangit   = hic;
            }
        }
    }
    *t       = optimus;
    *tactus  += tangit;
    redde minima;
}

/* omnes lineae et viae huius versionis */
interior vacuum
_lineas_probare (
         constans Metiens* m,
    constans HerosTractus* origo,
             HerosTractus* optimus,
                      f32* minima)
{
    f32 umerus = m->umeri[ZEPHYRUM][ZEPHYRUM].y;
    i32 x;
    i32 y;
    i32 v;

    per (x = ZEPHYRUM; x < X; x++)
    {
        per (y = ZEPHYRUM; y < V; y++)
        {
            HerosTractus t = *origo;
                     f32 sinister;
                     f32 tactus_s;
                     f32 a;
                     f32 b;

            t.dextra = 0.08f + 0.04f * (f32)x;
            t.altum = umerus - 0.14f + 0.06f * (f32)y;
            t.arcus = 1.0f;
            a = _ante_umerum(m, ZEPHYRUM, ZEPHYRUM, -t.dextra, t.altum);
            b = _ante_umerum(m, ZEPHYRUM, I, -t.dextra, t.altum)
                - HEROS_ARCUS_NERVUS;
            t.ante[ZEPHYRUM] = a < b ? a : b;
            t.ante[I] = _ante_umerum(m, STADIA - I, ZEPHYRUM, -t.dextra,
                t.altum);
            tactus_s = 0.0f;
            /* tractus longissimus et versio minima II unitatibus
             * poenam minuunt, non plus */
            sinister = _sinistrum(m, &t, *minima + 2.0f, &tactus_s);
            per (v = ZEPHYRUM; v < VII; v++)
            {
                HerosTractus u       = t;
                         f32 tactus  = tactus_s;
                         f32 poena;

                u.via = 0.60f - 0.06f * (f32)v;
                /* longus tractus, prope corpus, prope umerum */
                poena = sinister - 3.0f * u.via + 1.6f * u.dextra + 1.5f
                    * (f32)fabs((f64)(u.altum - umerus - 0.02f))
                    + 0.25f * (u.versio[I] - 0.7f);
                si (poena >= *minima)
                {
                    perge;
                }
                poena += _dextrum(m, &u, *minima - poena, &tactus);
                si (poena >= *minima)
                {
                    perge;
                }
                poena += _arcum_eligere(m, &u, *minima - poena,
                    &tactus);
                si (poena < *minima)
                {
                    *minima          = poena;
                    *optimus         = u;
                    optimus->vitium  = tactus;
                }
            }
        }
    }
}

interior b32
_metientem_parare (
            Metiens* m,
    constans Statua* statua,
                f32  scala,
            Piscina* piscina)
{
     chorda* tituli = (chorda*)piscina_conari_allocare(piscina,
         (memoriae_index)statua->nodorum * magnitudo(chorda));
        i32 k;

    si (!tituli)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < statua->nodorum; k++)
    {
        tituli[k] = chorda_ex_literis(heros_articuli_titulus(k),
            piscina);
    }
    per (k = ZEPHYRUM; k < STADIA; k++)
    {
        m->matrices[k] = (StereometriaMatrix*)piscina_conari_allocare(
            piscina, (memoriae_index)statua->nodorum
                * magnitudo(StereometriaMatrix));
        si (!m->matrices[k])
        {
            redde FALSUM;
        }
    }
    si (!sceletus_legere(&m->sceletus, statua, tituli, piscina))
    {
        redde FALSUM;
    }
    heros_mensurae(&m->mensurae);
    m->scala = scala;
    m->solum = m->sceletus.quies[HEROIS_PES_SINISTER].e[XIII]
        - m->mensurae.talus.y * m->mensurae.scala;
    m->a = scala * stereometria_longitudo(stereometria_subtrahere(_v(
        m->sceletus.quies[HEROIS_BRACCHIUM_SINISTRUM].e[XII],
        m->sceletus.quies[HEROIS_BRACCHIUM_SINISTRUM].e[XIII],
        m->sceletus.quies[HEROIS_BRACCHIUM_SINISTRUM].e[XIV]), _v(
            m->sceletus.quies[HEROIS_ANTEBRACCHIUM_SINISTRUM].e[XII],
            m->sceletus.quies[HEROIS_ANTEBRACCHIUM_SINISTRUM].e[XIII],
            m->sceletus.quies[HEROIS_ANTEBRACCHIUM_SINISTRUM].e[XIV])));
    m->b = scala * stereometria_longitudo(stereometria_subtrahere(_v(
        m->sceletus.quies[HEROIS_MANUS_SINISTRA].e[XII],
        m->sceletus.quies[HEROIS_MANUS_SINISTRA].e[XIII],
        m->sceletus.quies[HEROIS_MANUS_SINISTRA].e[XIV]), _v(
            m->sceletus.quies[HEROIS_ANTEBRACCHIUM_SINISTRUM].e[XII],
            m->sceletus.quies[HEROIS_ANTEBRACCHIUM_SINISTRUM].e[XIII],
            m->sceletus.quies[HEROIS_ANTEBRACCHIUM_SINISTRUM].e[XIV])));
    m->palma = m->mensurae.pugnus * m->mensurae.scala * scala;
    _petasum_legere(m, statua);
    redde m->a > 0.001f && m->b > 0.001f;
}

b32
heros_tractum_metiri (
        HerosTractus* t,
     constans Statua* statua,
                 f32  scala)
{
    Piscina* piscina;
    Metiens* m;
        f32  minima = NIMIUM;
        i32  k;

    memset(t, ZEPHYRUM, magnitudo(*t));
    si (scala <= 0.0f || !heros_figura_est(statua))
    {
        redde FALSUM;
    }
    piscina = piscina_generare_dynamicum("heros_tractus", I << XVIII);
    si (!piscina)
    {
        redde FALSUM;
    }
    m = (Metiens*)piscina_conari_allocare(piscina, magnitudo(Metiens));
    si (m && _metientem_parare(m, statua, scala, piscina))
    {
        per (k = ZEPHYRUM; k < VERSIONES * PRIORES; k++)
        {
            HerosTractus origo;

            memset(&origo, ZEPHYRUM, magnitudo(origo));
            origo.valet = VERUM;
            origo.arcus = 1.0f;
            origo.versio[I]         = (85.0f - 13.0f
                * (f32)(k / PRIORES)) * GRADUS;
            origo.versio[ZEPHYRUM]  = origo.versio[I] * (0.55f
                - 0.25f * (f32)(k % PRIORES));
            _stadia_ponere(m, statua, &origo);
            _lineas_probare(m, &origo, t, &minima);
        }
    }
    si (t->valet)
    {
        statua_positura(statua, statua_cyclum_invenire(statua, "idle",
            NIHIL), 0.0f, m->matrices[ZEPHYRUM]);
        per (k = ZEPHYRUM; k < II; k++)
        {
            constans f32* e = m->matrices[ZEPHYRUM][k ? HEROIS_CAPUT
                : HEROIS_CORPUS].e;

            t->sursum[k]  = stereometria_normalizare(_v(e[IV], e[V],
                e[VI]));
            t->frons[k]   = stereometria_normalizare(_v(e[VIII], e[IX],
                e[X]));
        }
    }
    piscina_destruere(piscina);
    redde t->valet;
}

f32
heros_tractus_emissio (
    f32 ultima,
    f32 secundae)
{
    f32 t = (secundae - EMISSIO_MANET) / EMISSIO_REDIT;

    redde t <= 0.0f ? ultima : t >= 1.0f ? 0.0f : ultima * (1.0f - t);
}
