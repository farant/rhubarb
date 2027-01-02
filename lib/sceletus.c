/* sceletus.c - vide sceletus.h */

#include "sceletus.h"
#include "statua_mensura.h"
#include <math.h>
#include <string.h>

#define GRADUS          (180.0f / STEREOMETRIA_PI)
#define MINIMUM         0.00001f
#define FLEXIO_CERTA    15.0f    /* infra: polus nullus */
#define CONVERSIO       -0.80f   /* fere sursum: polus incertus */
#define TITULI          VI
#define DIRECTIONES     XVI
#define PLANTA          0.08f    /* pars altitudinis, pede absente */

nomen structura {
    constans character* tituli[TITULI];   /* primus: domus */
    constans character* anglice;
} OsForma;

hic_manens constans OsForma OSSA[SCELETI_OSSA] = {
    { { "radix", "root", NIHIL, NIHIL, NIHIL, NIHIL }, "pelvis" },
    { { "corpus", "torso", "chest", "body", NIHIL, NIHIL }, "torso" },
    { { "caput", "head", NIHIL, NIHIL, NIHIL, NIHIL }, "head" },
    { { "bracchium_sin", "upper_arm_l", "upperarm_l", "arm_l", NIHIL,
        NIHIL }, "left upper arm" },
    { { "bracchium_dex", "upper_arm_r", "upperarm_r", "arm_r", NIHIL,
        NIHIL }, "right upper arm" },
    { { "antebracchium_sin", "forearm_l", NIHIL, NIHIL, NIHIL, NIHIL },
        "left forearm" },
    { { "antebracchium_dex", "forearm_r", NIHIL, NIHIL, NIHIL, NIHIL },
        "right forearm" },
    { { "manus_sin", "hand_l", "paw_l", "fist_l", NIHIL, NIHIL },
        "left hand" },
    { { "manus_dex", "hand_r", "paw_r", "fist_r", NIHIL, NIHIL },
        "right hand" },
    { { "crus_sin", "thigh_l", "leg_l", NIHIL, NIHIL, NIHIL },
        "left thigh" },
    { { "crus_dex", "thigh_r", "leg_r", NIHIL, NIHIL, NIHIL },
        "right thigh" },
    { { "tibia_sin", "shin_l", NIHIL, NIHIL, NIHIL, NIHIL },
        "left shin" },
    { { "tibia_dex", "shin_r", NIHIL, NIHIL, NIHIL, NIHIL },
        "right shin" },
    { { "pes_sin", "foot_l", "boot_l", NIHIL, NIHIL, NIHIL },
        "left foot" },
    { { "pes_dex", "foot_r", "boot_r", NIHIL, NIHIL, NIHIL },
        "right foot" },
    { { "cauda", "tail", NIHIL, NIHIL, NIHIL, NIHIL }, "tail" }
};

/* Fines corporis agilis, non hominis sedentis: quod extra eos est
 * fractum videtur, non mirum */
hic_manens constans SceletusFines FINES[SCELETI_MENSURAE] = {
    { "elbow bend", 0.0f, 165.0f, VERUM },
    { "elbow direction", -125.0f, 150.0f, VERUM },
    { "hip forward", -75.0f, 155.0f, VERUM },
    { "hip outward", -40.0f, 100.0f, VERUM },
    { "knee bend", 0.0f, 160.0f, VERUM },
    { "knee direction", -60.0f, 110.0f, VERUM },
    { "foot direction", -60.0f, 80.0f, VERUM },
    { "foot pitch", -66.0f, 88.0f, VERUM },
    { "head turn", -100.0f, 100.0f, FALSUM },
    { "head nod", -80.0f, 80.0f, FALSUM },
    { "waist bend", 0.0f, 80.0f, FALSUM }
};

constans character*
sceletus_os_titulus (
    i32 os)
{
    redde os < (i32)SCELETI_OSSA ? OSSA[os].tituli[ZEPHYRUM] : NIHIL;
}

constans character*
sceletus_os_anglice (
    i32 os)
{
    redde os < (i32)SCELETI_OSSA ? OSSA[os].anglice : NIHIL;
}

/* gradus praelationis: 0 optimus; TITULI: nihil */
interior i32
_praelatio (
    chorda titulus,
       i32 os)
{
    i32 k;

    per (k = ZEPHYRUM; k < TITULI && OSSA[os].tituli[k]; k++)
    {
        si (chorda_aequalis_literis(titulus, OSSA[os].tituli[k]))
        {
            redde k;
        }
    }
    redde TITULI;
}

s32
sceletus_os_ex_titulo (
    chorda titulus)
{
    i32 os;

    per (os = ZEPHYRUM; os < (i32)SCELETI_OSSA; os++)
    {
        si (_praelatio(titulus, os) < TITULI)
        {
            redde (s32)os;
        }
    }
    redde -I;
}

constans SceletusFines*
sceletus_fines (
    i32 mensura)
{
    redde mensura < (i32)SCELETI_MENSURAE ? &FINES[mensura] : NIHIL;
}


/* ==================================================
 * Matrices
 * ================================================== */

interior StereometriaVector
_locus (
    constans StereometriaMatrix* m)
{
    redde stereometria_vector(m->e[XII], m->e[XIII], m->e[XIV]);
}

/* directio, longitudinis I */
interior StereometriaVector
_dirigere (
    constans StereometriaMatrix* m,
             StereometriaVector  d)
{
    redde stereometria_normalizare(
        stereometria_directionem_transformare(*m, d));
}

/* punctum in spatium nodi; columnae perpendiculares esse debent, scala
 * libera. Os ad nihilum contractum: origo */
interior StereometriaVector
_in_nodum (
    constans StereometriaMatrix* m,
             StereometriaVector  p)
{
    f32 r[III];
    i32 k;

    p = stereometria_subtrahere(p, _locus(m));
    per (k = ZEPHYRUM; k < III; k++)
    {
        constans f32* c = m->e + (memoriae_index)IV * k;
                 f32  q = c[ZEPHYRUM] * c[ZEPHYRUM] + c[I] * c[I]
                     + c[II] * c[II];

        r[k] = q > 1.0e-12f ? (c[ZEPHYRUM] * p.x + c[I] * p.y + c[II]
            * p.z) / q : 0.0f;
    }
    redde stereometria_vector(r[ZEPHYRUM], r[I], r[II]);
}

interior StereometriaVector
_ex_nodo (
    constans StereometriaMatrix* m,
             StereometriaVector  p)
{
    redde stereometria_punctum_transformare(*m, p, NIHIL);
}

/* @v rotatione brevissima quae @a in @b fert versus (ambo longitudinis
 * I, non oppositi) */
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
            + c)));
}

interior f32
_arcus (
    f32 y,
    f32 x)
{
    redde (f32)atan2((f64)y, (f64)x) * GRADUS;
}

/* angulus inter directiones, 0 .. 180 */
interior f32
_angulus (
    StereometriaVector a,
    StereometriaVector b)
{
    redde _arcus(stereometria_longitudo(stereometria_crux(a, b)),
        stereometria_productum(a, b));
}


/* ==================================================
 * Statuam legere
 * ================================================== */

interior b32
_movetur (
    constans Statua* s,
                s32  nodus)
{
    i32 c;
    i32 k;

    per (c = ZEPHYRUM; c < s->cyclorum; c++)
    {
        per (k = ZEPHYRUM; k < s->cycli[c].canalium; k++)
        {
            si (s->cycli[c].canales[k].nodus == nodus)
            {
                redde VERUM;
            }
        }
    }
    redde FALSUM;
}

/* nodus @radici rigide adhaeret: inter eos nihil per se movetur */
interior b32
_adhaeret (
    constans Sceletus* s,
                  s32  nodus,
                  s32  radix)
{
    dum (nodus >= ZEPHYRUM && nodus != radix)
    {
        i32 os;

        per (os = ZEPHYRUM; os < (i32)SCELETI_OSSA; os++)
        {
            si (s->nodi[os] == nodus)
            {
                redde FALSUM;
            }
        }
        si (_movetur(s->statua, nodus))
        {
            redde FALSUM;
        }
        nodus = s->statua->nodi[nodus].parens;
    }
    redde nodus == radix;
}

nomen vacuum (*TriangulumVisere)(
                    vacuum* datum,
    StereometriaVector      a,
    StereometriaVector      b,
    StereometriaVector      c);

/* triangula nodi, per @m translata */
interior vacuum
_triangula (
                constans Statua* s,
                            i32  nodus,
    constans StereometriaMatrix* m,
               TriangulumVisere  visere,
                         vacuum* datum)
{
    constans StatuaRete* r;
                    i32  j;
                    i32  k;
                    i32  l;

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

            per (l = ZEPHYRUM; l < III; l++)
            {
                constans f32* v = s->positiones + (memoriae_index)III
                    * s->indices[s->partes[j].index_primus + k + l];

                p[l] = _ex_nodo(m, stereometria_vector(v[ZEPHYRUM],
                    v[I], v[II]));
            }
            visere(datum, p[ZEPHYRUM], p[I], p[II]);
        }
    }
}

nomen structura {
    f64 area;
    f64 x;
    f64 y;
    f64 z;
} Pondus;

interior vacuum
_ponderare (
                 vacuum* datum,
     StereometriaVector  a,
     StereometriaVector  b,
     StereometriaVector  c)
{
    Pondus* p = (Pondus*)datum;
       f64  area = 0.5 * (f64)stereometria_longitudo(stereometria_crux(
           stereometria_subtrahere(b, a),
           stereometria_subtrahere(c, a)));

    p->area  += area;
    p->x     += area * (f64)(a.x + b.x + c.x) / 3.0;
    p->y     += area * (f64)(a.y + b.y + c.y) / 3.0;
    p->z     += area * (f64)(a.z + b.z + c.z) / 3.0;
}

nomen structura {
    StereometriaVector directiones[SCELETUS_SOLEAE];
    StereometriaVector puncta[SCELETUS_SOLEAE];
                   f32 summa[SCELETUS_SOLEAE];
                   f32 tectum;     /* supra id nihil planta est */
                   b32 aliquid;
} Extrema;

interior vacuum
_extrema_augere (
                 vacuum* datum,
     StereometriaVector  a,
     StereometriaVector  b,
     StereometriaVector  c)
{
               Extrema* e = (Extrema*)datum;
    StereometriaVector  p[III];
                   i32  j;
                   i32  k;

    p[ZEPHYRUM]  = a;
    p[I]         = b;
    p[II]        = c;
    per (j = ZEPHYRUM; j < III; j++)
    {
        si (p[j].y > e->tectum)
        {
            perge;
        }
        per (k = ZEPHYRUM; k < SCELETUS_SOLEAE; k++)
        {
            f32 v = stereometria_productum(p[j], e->directiones[k]);

            si (!e->aliquid || v > e->summa[k])
            {
                e->summa[k]   = v;
                e->puncta[k]  = p[j];
            }
        }
        e->aliquid = VERUM;
    }
}

/* puncta extrema plantae: XVI directiones, humiles et altiores */
interior vacuum
_plantam_legere (
    Sceletus* s,
         i32  latus)
{
    Extrema e;
        s32 planta = s->nodi[SCELETUS_PES + latus];
        i32 k;
        i32 n = ZEPHYRUM;

    memset(&e, ZEPHYRUM, magnitudo(e));
    e.tectum = 1.0e9f;
    si (planta < ZEPHYRUM)
    {
        planta = s->nodi[SCELETUS_TIBIA + latus];
        planta = planta < ZEPHYRUM ? s->nodi[SCELETUS_CRUS + latus]
            : planta;
        e.tectum = PLANTA * s->altitudo;
    }
    per (k = ZEPHYRUM; k < SCELETUS_SOLEAE; k++)
    {
        f64 g = 2.0 * (f64)STEREOMETRIA_PI * (f64)(k % DIRECTIONES)
            / (f64)DIRECTIONES;

        e.directiones[k] = stereometria_vector((f32)sin(g),
            k < DIRECTIONES ? -2.5f : -0.35f, (f32)cos(g));
    }
    s->plantae[latus] = planta;
    per (k = ZEPHYRUM; k < s->statua->nodorum; k++)
    {
        si (_adhaeret(s, (s32)k, planta))
        {
            _triangula(s->statua, k, &s->quies[k], _extrema_augere, &e);
        }
    }
    per (k = ZEPHYRUM; e.aliquid && k < SCELETUS_SOLEAE; k++)
    {
        b32 prior = FALSUM;
        i32 j;

        per (j = ZEPHYRUM; j < k; j++)
        {
            prior = prior || stereometria_longitudo(
                stereometria_subtrahere(e.puncta[j], e.puncta[k]))
                < MINIMUM;
        }
        si (!prior)
        {
            s->soleae[latus][n++] = _in_nodum(&s->quies[planta],
                e.puncta[k]);
        }
    }
    s->solearum[latus] = n;
    si (e.aliquid)
    {
        f32 talus = s->quies[planta].e[XIV];

        /* k = 0: +z; VIII: -z */
        s->pes_aversus[latus] = talus - e.puncta[VIII].z
            > (e.puncta[ZEPHYRUM].z - talus) * 1.3f + MINIMUM;
    }
}

nomen structura {
         SceletusTonna* t;
    StereometriaVector  directiones[SCELETUS_CUNEI];  /* radii iacent */
                   b32  mensurat;  /* fines solum quaeruntur */
} Radius;

/* radii fasciae  per triangulum: superficies ultima manet */
interior vacuum
_fasciam_ferire (
     constans Radius* r,
                 i32  f,
                 f32  altitudo,
  StereometriaVector  a,
  StereometriaVector  u,
  StereometriaVector  v)
{
    StereometriaVector o = stereometria_subtrahere(stereometria_vector(
        r->t->medium.x, altitudo, r->t->medium.z), a);
    StereometriaVector q = stereometria_crux(o, u);
                   i32 k;

    per (k = ZEPHYRUM; k < SCELETUS_CUNEI; k++)
    {
        StereometriaVector h = stereometria_crux(r->directiones[k], v);
                       f32 d = stereometria_productum(u, h);
                       f32 s;
                       f32 t;

        si (fabs((f64)d) < 1.0e-12)
        {
            perge;
        }
        s = stereometria_productum(o, h) / d;
        t = stereometria_productum(r->directiones[k], q) / d;
        si (s < 0.0f || t < 0.0f || s + t > 1.0f)
        {
            perge;
        }
        d = stereometria_productum(v, q) / d;
        r->t->radii[f][k] = d > r->t->radii[f][k] ? d
            : r->t->radii[f][k];
    }
}

interior f32
_fasciae_altitudo (
    constans SceletusTonna* t,
                       i32  f)
{
    redde t->imum + (t->summum - t->imum) * ((f32)f + 0.5f)
        / (f32)SCELETUS_FASCIAE;
}

interior vacuum
_radio_ferire (
                 vacuum* datum,
     StereometriaVector  a,
     StereometriaVector  b,
     StereometriaVector  c)
{
             Radius* r        = (Radius*)datum;
                f32  minimum  = a.y < b.y ? a.y : b.y;
                f32  maximum  = a.y > b.y ? a.y : b.y;
                f32  margo;
                i32  f;

    minimum = c.y < minimum ? c.y : minimum;
    maximum = c.y > maximum ? c.y : maximum;
    si (r->mensurat)
    {
        r->t->imum    = minimum < r->t->imum ? minimum : r->t->imum;
        r->t->summum  = maximum > r->t->summum ? maximum
            : r->t->summum;
        r->t->adest   = VERUM;
        redde;
    }
    /* radii iacent: fasciae solum quae triangulum secant */
    margo = (r->t->summum - r->t->imum) * 0.001f;
    per (f = ZEPHYRUM; f < SCELETUS_FASCIAE; f++)
    {
        f32 y = _fasciae_altitudo(r->t, f);

        si (y >= minimum - margo && y <= maximum + margo)
        {
            _fasciam_ferire(r, f, y, a, stereometria_subtrahere(b, a),
                stereometria_subtrahere(c, a));
        }
    }
}

interior vacuum
_tonnam_radiare (
    constans Sceletus* s,
                  s32  os_nodus,
               Radius* r)
{
    i32 n;

    per (n = ZEPHYRUM; n < s->statua->nodorum; n++)
    {
        si (_adhaeret(s, (s32)n, os_nodus))
        {
            _triangula(s->statua, n, &s->quies[n], _radio_ferire, r);
        }
    }
}

/* radius cuiusque fasciae et sectoris: superficies ab axe ultima */
interior vacuum
_tonnam_legere (
    constans Sceletus* s,
                  s32  nodus,
        SceletusTonna* t)
{
    Radius r;
    Pondus p;
       i32 k;

    memset(t, ZEPHYRUM, magnitudo(*t));
    memset(&r, ZEPHYRUM, magnitudo(r));
    memset(&p, ZEPHYRUM, magnitudo(p));
    si (nodus < ZEPHYRUM)
    {
        redde;
    }
    t->imum     = 1.0e9f;
    t->summum   = -1.0e9f;
    r.t         = t;
    r.mensurat  = VERUM;
    _tonnam_radiare(s, nodus, &r);
    si (!t->adest || t->summum - t->imum < MINIMUM)
    {
        t->adest = FALSUM;
        redde;
    }
    per (k = ZEPHYRUM; k < s->statua->nodorum; k++)
    {
        si (_adhaeret(s, (s32)k, nodus))
        {
            _triangula(s->statua, k, &s->quies[k], _ponderare, &p);
        }
    }
    t->medium = stereometria_vector((f32)(p.x / (p.area + 1.0e-12)),
        0.0f, (f32)(p.z / (p.area + 1.0e-12)));
    r.mensurat = FALSUM;
    per (k = ZEPHYRUM; k < SCELETUS_CUNEI; k++)
    {
        /* 0.013: ne radius per ipsos vertices eat */
        f64 g = 2.0 * (f64)STEREOMETRIA_PI * ((f64)k + 0.013)
            / (f64)SCELETUS_CUNEI;

        r.directiones[k] = stereometria_vector((f32)sin(g), 0.0f,
            (f32)cos(g));
    }
    _tonnam_radiare(s, nodus, &r);
}

b32
sceletus_ossa_legere (
           Sceletus* s,
    constans Statua* statua,
             chorda* tituli,
            Piscina* piscina)
{
    StatuaMensura mensura;
              i32 n;
              i32 os;

    memset(s, ZEPHYRUM, magnitudo(*s));
    si (!statua || !tituli || statua->nodorum == ZEPHYRUM)
    {
        redde FALSUM;
    }
    s->statua = statua;
    s->tituli = tituli;
    s->quies   = (StereometriaMatrix*)piscina_conari_allocare(piscina,
        (memoriae_index)statua->nodorum
            * magnitudo(StereometriaMatrix));
    s->pondera = (f32*)piscina_conari_allocare(piscina,
        (memoriae_index)statua->nodorum * magnitudo(f32));
    s->media = (StereometriaVector*)piscina_conari_allocare(piscina,
        (memoriae_index)statua->nodorum
            * magnitudo(StereometriaVector));
    si (!s->quies || !s->pondera || !s->media)
    {
        redde FALSUM;
    }
    statua_positura(statua, -I, 0.0f, s->quies);
    per (os = ZEPHYRUM; os < (i32)SCELETI_OSSA; os++)
    {
        i32 optimus = TITULI;

        /* nodus prior vincit: reticula tituli eiusdem sub ossibus
         * stant */
        s->nodi[os] = -I;
        per (n = ZEPHYRUM; n < statua->nodorum; n++)
        {
            i32 p = _praelatio(tituli[n], os);

            si (p < optimus)
            {
                optimus      = p;
                s->nodi[os]  = (s32)n;
            }
        }
        si (s->nodi[os] >= ZEPHYRUM)
        {
            constans StereometriaMatrix* q = &s->quies[s->nodi[os]];

            s->frontes[os] = stereometria_vector(q->e[II], q->e[VI],
                q->e[X]);
            s->sursa[os] = stereometria_vector(q->e[I], q->e[V],
                q->e[IX]);
        }
    }
    si (   s->nodi[SCELETUS_CORPUS] < ZEPHYRUM
        || s->nodi[SCELETUS_CRUS] < ZEPHYRUM
        || s->nodi[SCELETUS_CRUS_DEXTRUM] < ZEPHYRUM)
    {
        redde FALSUM;
    }
    s->altitudo = statua_mensuram_capere(statua, s->quies, &mensura)
        ? mensura.maximum.y - mensura.minimum.y : 0.0f;
    si (s->altitudo < MINIMUM)
    {
        /* statua sine reticulis: a pedibus ad caput */
        os = s->nodi[SCELETUS_CAPUT] >= ZEPHYRUM ? (i32)SCELETUS_CAPUT
            : (i32)SCELETUS_CORPUS;
        s->altitudo = 1.2f * s->quies[s->nodi[os]].e[XIII];
        s->altitudo = s->altitudo < MINIMUM ? 1.0f : s->altitudo;
    }
    per (n = ZEPHYRUM; n < statua->nodorum; n++)
    {
        StereometriaMatrix e = stereometria_identitas();
                    Pondus p;

        memset(&p, ZEPHYRUM, magnitudo(p));
        _triangula(statua, n, &e, _ponderare, &p);
        s->pondera[n]  = (f32)p.area;
        s->media[n]    = p.area > 0.0 ? stereometria_vector((f32)(p.x
            / p.area), (f32)(p.y / p.area), (f32)(p.z / p.area))
            : stereometria_vector(0.0f, 0.0f, 0.0f);
    }
    _plantam_legere(s, ZEPHYRUM);
    _plantam_legere(s, I);
    redde VERUM;
}

b32
sceletus_legere (
           Sceletus* s,
    constans Statua* statua,
             chorda* tituli,
            Piscina* piscina)
{
    si (!sceletus_ossa_legere(s, statua, tituli, piscina))
    {
        redde FALSUM;
    }
    _tonnam_legere(s, s->nodi[SCELETUS_CORPUS], &s->corpus);
    _tonnam_legere(s, s->nodi[SCELETUS_CAPUT], &s->caput);
    redde VERUM;
}


/* ==================================================
 * Posituram metiri
 * ================================================== */

interior vacuum
_ponere (
    SceletusHabitus* h,
                i32  latus,
                i32  mensura,
                f32  valor)
{
    h->mensurae[latus][mensura]  = valor;
    h->valet[latus][mensura]     = VERUM;
}

/* ossis axes nunc: +x (sinistra), +y, +z canonici */
nomen structura {
    StereometriaVector x;
    StereometriaVector y;
    StereometriaVector z;
} Axes;

interior Axes
_axes (
              constans Sceletus* s,
    constans StereometriaMatrix* m,
                            i32  os)
{
    Axes a;

    a.z = _dirigere(&m[s->nodi[os]], s->frontes[os]);
    a.y = _dirigere(&m[s->nodi[os]], s->sursa[os]);
    a.x = stereometria_crux(a.y, a.z);
    redde a;
}

/* quo @spectat (in planum ad @membrum perpendiculare proiectum) iaceat
 * si membrum pendens cum parente suo ad directionem @membrum latum est:
 * 0 = @nullus parentis, + foras. FALSUM: incertum */
interior b32
_polum_metiri (
          constans Axes* parens,
    StereometriaVector   membrum,
    StereometriaVector   nullus,
    StereometriaVector   spectat,
                   i32   latus,
                   f32*  gradus)
{
    StereometriaVector pendens = stereometria_scalare(parens->y, -1.0f);
    StereometriaVector foras   = stereometria_scalare(parens->x, latus
        ? -1.0f : 1.0f);

    si (stereometria_productum(pendens, membrum) < CONVERSIO)
    {
        redde FALSUM;
    }
    nullus  = _conversum(pendens, membrum, nullus);
    foras   = _conversum(pendens, membrum, foras);
    *gradus  = _arcus(stereometria_productum(spectat, foras),
        stereometria_productum(spectat, nullus));
    redde VERUM;
}

/* flexio et polus medii inter tria loca */
interior vacuum
_medium_metiri (
         SceletusHabitus* h,
           constans Axes* parens,
      StereometriaVector  nullus,
                     i32  latus,
                     i32  a,
                     i32  b,
                     i32  c,
                     i32  flexio,
                     i32  polus)
{
    StereometriaVector superius = stereometria_subtrahere(h->loci[b],
        h->loci[a]);
    StereometriaVector inferius = stereometria_subtrahere(h->loci[c],
        h->loci[b]);
    StereometriaVector membrum  = stereometria_normalizare(
        stereometria_subtrahere(h->loci[c], h->loci[a]));
    StereometriaVector p;
                   f32 g;

    si (   stereometria_longitudo(superius) < MINIMUM
        || stereometria_longitudo(inferius) < MINIMUM)
    {
        redde;
    }
    g = _angulus(superius, inferius);
    _ponere(h, latus, flexio, g);
    si (g < FLEXIO_CERTA)
    {
        redde;
    }
    p = stereometria_normalizare(stereometria_subtrahere(superius,
        stereometria_scalare(membrum, stereometria_productum(superius,
            membrum))));
    si (_polum_metiri(parens, membrum, nullus, p, latus, &g))
    {
        _ponere(h, latus, polus, g);
    }
}

interior vacuum
_crus_metiri (
              constans Sceletus* s,
    constans StereometriaMatrix* m,
                  constans Axes* pelvis,
                            i32  latus,
                SceletusHabitus* h)
{
                   i32 crus   = (i32)SCELETUS_CRUS + latus;
                   i32 tibia  = (i32)SCELETUS_TIBIA + latus;
                   i32 pes    = (i32)SCELETUS_PES + latus;
    StereometriaVector d;
    StereometriaVector digiti;
                   f32 g;

    si (s->nodi[pes] < ZEPHYRUM && s->nodi[tibia] < ZEPHYRUM)
    {
        /* crus rigidum: directio ex ipso osse */
        d = stereometria_scalare(_axes(s, m, crus).y, -1.0f);
    }
    alioquin
    {
        d = stereometria_normalizare(stereometria_subtrahere(
            h->loci[s->nodi[tibia] >= ZEPHYRUM ? tibia : pes],
            h->loci[crus]));
    }
    _ponere(h, latus, SCELETUS_COXA_FLEXIO, _arcus(
        stereometria_productum(d, pelvis->z),
        -stereometria_productum(d, pelvis->y)));
    g = stereometria_productum(d, pelvis->x) * (latus ? -1.0f : 1.0f);
    g = g > 1.0f ? 1.0f : g < -1.0f ? -1.0f : g;
    _ponere(h, latus, SCELETUS_COXA_ABDUCTIO, (f32)asin((f64)g)
        * GRADUS);
    /* crure in latus iacente 'ante' nihil dicit */
    h->valet[latus][SCELETUS_COXA_FLEXIO] = fabs((f64)g) < 0.9;
    si (s->nodi[tibia] >= ZEPHYRUM && s->nodi[pes] >= ZEPHYRUM)
    {
        _medium_metiri(h, pelvis, s->formae & SCELETUS_GENU_RETRO
            ? stereometria_scalare(pelvis->z, -1.0f) : pelvis->z, latus,
            crus, tibia, pes, SCELETUS_GENU_FLEXIO,
            SCELETUS_GENU_POLUS);
        d = stereometria_normalizare(stereometria_subtrahere(
            h->loci[pes], h->loci[tibia]));
    }
    si (s->nodi[pes] < ZEPHYRUM)
    {
        redde;
    }
    digiti  = _axes(s, m, pes).z;
    g       = stereometria_productum(digiti, d);
    g       = g > 1.0f ? 1.0f : g < -1.0f ? -1.0f : g;
    _ponere(h, latus, SCELETUS_PES_INCLINATIO, (f32)asin((f64)g)
        * GRADUS);
    /* gyrus contra crus totum: genu flexum pedem non vertit, sed
     * digiti in lineam cruris directi nusquam spectant */
    d = stereometria_normalizare(stereometria_subtrahere(h->loci[pes],
        h->loci[crus]));
    digiti = stereometria_subtrahere(digiti, stereometria_scalare(d,
        stereometria_productum(digiti, d)));
    si (   stereometria_longitudo(digiti) > 0.35f
        && _polum_metiri(pelvis, d, pelvis->z,
            stereometria_normalizare(digiti), latus, &g))
    {
        _ponere(h, latus, SCELETUS_PES_GYRUS, g);
    }
}

vacuum
sceletus_habitum_metiri (
              constans Sceletus* s,
    constans StereometriaMatrix* matrices,
                SceletusHabitus* h)
{
    Axes corpus;
    Axes pelvis;
     i32 k;
     i32 l;
     f64 massa  = 0.0;
     f64 x      = 0.0;
     f64 y      = 0.0;
     f64 z      = 0.0;

    memset(h, ZEPHYRUM, magnitudo(*h));
    per (k = ZEPHYRUM; k < (i32)SCELETI_OSSA; k++)
    {
        si (s->nodi[k] >= ZEPHYRUM)
        {
            h->loci[k] = _locus(&matrices[s->nodi[k]]);
        }
    }
    corpus  = _axes(s, matrices, SCELETUS_CORPUS);
    pelvis  = s->nodi[SCELETUS_PELVIS] >= ZEPHYRUM ? _axes(s, matrices,
        SCELETUS_PELVIS) : corpus;
    _ponere(h, ZEPHYRUM, SCELETUS_TRUNCUS_FLEXIO, _angulus(corpus.y,
        pelvis.y));
    si (s->nodi[SCELETUS_CAPUT] >= ZEPHYRUM)
    {
        Axes c = _axes(s, matrices, SCELETUS_CAPUT);
         f32 n = -stereometria_productum(c.z, corpus.y);

        n = n > 1.0f ? 1.0f : n < -1.0f ? -1.0f : n;
        _ponere(h, ZEPHYRUM, SCELETUS_CAPUT_NUTUS, (f32)asin((f64)n)
            * GRADUS);
        si (fabs((f64)n) < 0.9)
        {
            _ponere(h, ZEPHYRUM, SCELETUS_CAPUT_GYRUS, _arcus(
                stereometria_productum(c.z, corpus.x),
                stereometria_productum(c.z, corpus.z)));
        }
    }
    per (l = ZEPHYRUM; l < SCELETUS_LATERA; l++)
    {
        si (   s->nodi[SCELETUS_BRACCHIUM + l]     >= ZEPHYRUM
            && s->nodi[SCELETUS_ANTEBRACCHIUM + l] >= ZEPHYRUM
            && s->nodi[SCELETUS_MANUS + l]         >= ZEPHYRUM)
        {
            _medium_metiri(h, &corpus, stereometria_scalare(corpus.z,
                -1.0f), l, (i32)SCELETUS_BRACCHIUM + l,
                (i32)SCELETUS_ANTEBRACCHIUM + l,
                (i32)SCELETUS_MANUS + l, SCELETUS_CUBITUS_FLEXIO,
                SCELETUS_CUBITUS_POLUS);
        }
        _crus_metiri(s, matrices, &pelvis, l, h);
        h->imum[l] = 1.0e9f;
        per (k = ZEPHYRUM; k < s->solearum[l]; k++)
        {
            f32 v = sceletus_soleam_locare(s, matrices, l, k).y;

            h->imum[l] = v < h->imum[l] ? v : h->imum[l];
        }
    }
    per (k = ZEPHYRUM; k < s->statua->nodorum; k++)
    {
        constans f32* e = matrices[k].e;
                 f64  p = (f64)s->pondera[k] * (f64)(e[ZEPHYRUM]
                     * e[ZEPHYRUM] + e[I] * e[I] + e[II] * e[II]);
        StereometriaVector v;

        si (p <= 0.0)
        {
            perge;
        }
        v      = _ex_nodo(&matrices[k], s->media[k]);
        massa  += p;
        x      += p * (f64)v.x;
        y      += p * (f64)v.y;
        z      += p * (f64)v.z;
    }
    h->gravitas = massa > 0.0 ? stereometria_vector((f32)(x / massa),
        (f32)(y / massa), (f32)(z / massa)) : h->loci[SCELETUS_CORPUS];
}

StereometriaVector
sceletus_soleam_locare (
              constans Sceletus* s,
    constans StereometriaMatrix* matrices,
                            i32  latus,
                            i32  k)
{
    redde _ex_nodo(&matrices[s->plantae[latus]], s->soleae[latus][k]);
}

f32
sceletus_intra (
              constans Sceletus* s,
    constans StereometriaMatrix* matrices,
                            i32  os,
             StereometriaVector  p)
{
    constans SceletusTonna* t = os == (i32)SCELETUS_CAPUT ? &s->caput
        : &s->corpus;
                       s32 nodus = s->nodi[os == (i32)SCELETUS_CAPUT
                           ? (i32)SCELETUS_CAPUT : (i32)SCELETUS_CORPUS];
                       f32 r;
                       f32 g;
                       f32 d;
                       f32 pars;
                       i32 f;
                       i32 k;

    si (!t->adest || nodus < ZEPHYRUM)
    {
        redde -1.0f;
    }
    p  = _ex_nodo(&s->quies[nodus], _in_nodum(&matrices[nodus], p));
    si (p.y <= t->imum || p.y >= t->summum)
    {
        redde -1.0f;
    }
    p.x  -= t->medium.x;
    p.z  -= t->medium.z;
    r    = (f32)sqrt((f64)(p.x * p.x + p.z * p.z));
    g    = (f32)(atan2((f64)p.x, (f64)p.z) / (2.0
        * (f64)STEREOMETRIA_PI));
    g     = (g < 0.0f ? g + 1.0f : g) * (f32)SCELETUS_CUNEI;
    k     = (i32)g % SCELETUS_CUNEI;
    pars  = g - (f32)(i32)g;
    f    = (i32)((p.y - t->imum) / (t->summum - t->imum)
        * (f32)SCELETUS_FASCIAE);
    f    = f >= SCELETUS_FASCIAE ? SCELETUS_FASCIAE - I : f;
    d    = t->radii[f][k] * (1.0f - pars) + t->radii[f][(k + I)
        % SCELETUS_CUNEI] * pars - r;
    /* prope summum aut imum exitus brevior est */
    d    = d > p.y - t->imum ? p.y - t->imum : d;
    redde d > t->summum - p.y ? t->summum - p.y : d;
}

/* paria articulorum quae linea iunguntur; latus 0 medium, I sinistrum,
 * II dextrum */
hic_manens constans i32 IUNCTURAE[SCELETUS_IUNCTURAE][III] = {
    { SCELETUS_CORPUS, SCELETUS_CAPUT, ZEPHYRUM },
    { SCELETUS_CORPUS, SCELETUS_CAUDA, ZEPHYRUM },
    { SCELETUS_CAPUT, SCELETUS_BRACCHIUM, I },
    { SCELETUS_CAPUT, SCELETUS_BRACCHIUM_DEXTRUM, II },
    { SCELETUS_BRACCHIUM, SCELETUS_ANTEBRACCHIUM, I },
    { SCELETUS_BRACCHIUM_DEXTRUM, SCELETUS_ANTEBRACCHIUM_DEXTRUM, II },
    { SCELETUS_ANTEBRACCHIUM, SCELETUS_MANUS, I },
    { SCELETUS_ANTEBRACCHIUM_DEXTRUM, SCELETUS_MANUS_DEXTRA, II },
    { SCELETUS_CORPUS, SCELETUS_CRUS, I },
    { SCELETUS_CORPUS, SCELETUS_CRUS_DEXTRUM, II },
    { SCELETUS_CRUS, SCELETUS_TIBIA, I },
    { SCELETUS_CRUS_DEXTRUM, SCELETUS_TIBIA_DEXTRA, II },
    { SCELETUS_TIBIA, SCELETUS_PES, I },
    { SCELETUS_TIBIA_DEXTRA, SCELETUS_PES_DEXTER, II }
};

b32
sceletus_iuncturam_dare (
    constans Sceletus* s,
                  i32  index,
                  s32* ab,
                  s32* ad,
                  i32* latus)
{
    i32 p;
    i32 q;

    si (index >= SCELETUS_IUNCTURAE)
    {
        redde FALSUM;
    }
    p       = IUNCTURAE[index][ZEPHYRUM];
    q       = IUNCTURAE[index][I];
    *ab     = s->nodi[p];
    *ad     = s->nodi[q];
    *latus  = IUNCTURAE[index][II];
    /* umeri a corpore si caput deest; membrum sine medio per totum */
    si (p == (i32)SCELETUS_CAPUT && *ab < ZEPHYRUM)
    {
        *ab = s->nodi[SCELETUS_CORPUS];
    }
    si (   *ad < ZEPHYRUM && (   (   q >= (i32)SCELETUS_ANTEBRACCHIUM
        && q < (i32)SCELETUS_MANUS) || (   q >= (i32)SCELETUS_TIBIA
            && q < (i32)SCELETUS_PES)))
    {
        *ad = s->nodi[q + II];
    }
    redde *ab >= ZEPHYRUM && *ad >= ZEPHYRUM;
}

vacuum
sceletus_partem_movere (
        constans Statua* statua,
     StereometriaMatrix* matrices,
                    s32  nodus,
     StereometriaMatrix  m)
{
    i32 k;

    per (k = ZEPHYRUM; k < statua->nodorum; k++)
    {
        s32 n = (s32)k;

        dum (n >= ZEPHYRUM && n != nodus)
        {
            n = statua->nodi[n].parens;
        }
        si (n >= ZEPHYRUM)
        {
            matrices[k] = stereometria_multiplicare(m, matrices[k]);
        }
    }
}
