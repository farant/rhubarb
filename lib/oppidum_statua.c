/* oppidum_statua.c - vide oppidum_statua.h */
#include "oppidum_statua.h"
#include "oppidum_rete.h"
#include "oppidum_supellex.h"
#include "oppidum_supellex_statua.h"
#include "fixus.h"
#include "muri.h"
#include "muri_statua.h"
#include "statua_structor.h"
#include "stereometria.h"
#include <math.h>
#include <string.h>

#define PROCEDENTIA      0.6f     /* subgrunda */
#define TEGULAE          0.22f    /* crassitudo tecti */
#define MARGO_ANTE       0.04f    /* tabulae pictae, ne cum pariete
                                   * pugnent */
#define ANTE_PARIETEM    0.07f
#define VALVAE_ANTE      0.10f
#define TABULATUM        4.2f
#define ARCUS_PARTES     VIII

#define RIVUS_COLORUM    61u
#define RIVUS_FENESTRAE  67u
#define RIVUS_CAMINI     71u
#define RIVUS_TONI       73u
#define RIVUS_VALVAE     79u
#define RIVUS_RUPIS      83u

enumeratio {
    COLOR_PARIES    = 0,      /* opus nudum: VI gradus, a fusco ad
                               * pallidum */
    COLOR_TECTORIUM = 6,      /* III colores */
    COLOR_TECTUM    = 9,      /* V gradus */
    COLOR_VIA       = 14,     /* s: 0 .. I trans viam */
    COLOR_SCALAE,
    COLOR_MOENIA,
    COLOR_FORAMEN,
    COLOR_LAPIS,              /* margines foraminum */
    COLOR_RUPES,              /* pes domuum in rupe */
    COLOR_LIGNUM,             /* viride, caeruleum, fuscum */
    COLOR_AREA = 23,
    COLORUM
};

/* FONTES texturarum: materiae primae structoris cuiusque, quas colores
 * tingunt. Ergo index coloris in structore est FONTIUM + COLOR_* */
enumeratio {
    FONS_OPUS = 0,
    FONS_MOENIA,
    FONS_TECTORIUM,           /* III */
    FONS_TEGULAE = 5,
    FONS_VIA,
    FONS_LIGNUM,
    FONS_RUPES,
    FONTIUM                   /* OPPIDUM_STATUA_FONTES */
};

#define FONS_NULLUS        (-I)
#define RUPIS_TEGULA       4.0f
#define OPERIS_VIS         1.5f     /* relevum operis et tectorii */

#define PARIETUM_GRADUS    VI
#define TECTORUM_GRADUS    V

/* unitates mundi per tegulam texturae cuiusque: s, t */
hic_manens constans f32 MENSURAE[COLORUM][II] = {
    { OPPIDUM_OPERIS_TEGULA_S, OPPIDUM_OPERIS_TEGULA_T },
    { OPPIDUM_OPERIS_TEGULA_S, OPPIDUM_OPERIS_TEGULA_T },
    { OPPIDUM_OPERIS_TEGULA_S, OPPIDUM_OPERIS_TEGULA_T },
    { OPPIDUM_OPERIS_TEGULA_S, OPPIDUM_OPERIS_TEGULA_T },
    { OPPIDUM_OPERIS_TEGULA_S, OPPIDUM_OPERIS_TEGULA_T },
    { OPPIDUM_OPERIS_TEGULA_S, OPPIDUM_OPERIS_TEGULA_T },
    { OPPIDUM_TECTORII_TEGULA_S, OPPIDUM_TECTORII_TEGULA_T },
    { OPPIDUM_TECTORII_TEGULA_S, OPPIDUM_TECTORII_TEGULA_T },
    { OPPIDUM_TECTORII_TEGULA_S, OPPIDUM_TECTORII_TEGULA_T },
    { OPPIDUM_TEGULARUM_TEGULA_S, OPPIDUM_TEGULARUM_TEGULA_T },
    { OPPIDUM_TEGULARUM_TEGULA_S, OPPIDUM_TEGULARUM_TEGULA_T },
    { OPPIDUM_TEGULARUM_TEGULA_S, OPPIDUM_TEGULARUM_TEGULA_T },
    { OPPIDUM_TEGULARUM_TEGULA_S, OPPIDUM_TEGULARUM_TEGULA_T },
    { OPPIDUM_TEGULARUM_TEGULA_S, OPPIDUM_TEGULARUM_TEGULA_T },
    { 5.0f, 5.0f },     /* via: latera sola; summum per latitudinem */
    { 5.0f, 5.0f },
    { 8.0f, 5.6f },     /* moenia: lapides maiores */
    { 1.0f, 1.0f },
    { 1.0f, 1.0f },
    { 4.0f, 4.0f },
    { OPPIDUM_LIGNI_TEGULA, OPPIDUM_LIGNI_TEGULA },
    { OPPIDUM_LIGNI_TEGULA, OPPIDUM_LIGNI_TEGULA },
    { OPPIDUM_LIGNI_TEGULA, OPPIDUM_LIGNI_TEGULA },
    { 9.0f, 9.0f }
};

/* PAVIMENTUM: triangulum summi plani (via, gradus, area, murus). Omnia
 * colliguntur, deinde ubi duo fere coplanaria sunt inferius secatur
 * (_pavimenta_finire): facies duae eodem loco pixela vacillantia
 * darent */
nomen structura {
               f32  x[III];
               f32  y[III];
               f32  z[III];
               f32  st[III][II];
               s32  materia;
    StatuaStructor* pictura;
} Pavimentum;

#define PAVIMENTORUM_MAXIMUM  12000
#define PAVIMENTI_LIMEN       0.12f
#define FRAGMENTORUM_MAXIMUM  CC
#define ANGULI_FRAGMENTI      XII

nomen structura {
    Pavimentum* tabula;
           i32  numerus;
           b32  plena;
} Pavimenta;

nomen structura {
    StatuaStructor* pictura;
    StatuaStructor* gressus;
  constans Oppidum* oppidum;
           Piscina* piscina;
    /* CUNEI: materiae muri.h, cum primum arcus poscitur paratae */
    constans OppidumMateria* materia;
         MuriStatuaMateriae* cunei;
                        i32  arcus_simplices;
    /* omnibus partibus communia */
                 Pavimenta* pavimenta;
} Opus;

nomen structura {
    f32 x;
    f32 z;
} Locus;

interior f32
_f (
    s32 v)
{
    redde (f32)v / (f32)OPPIDUM_UNITAS;
}

interior f32
_fors (
    i32 semen,
    i32 rivus,
    i32 k)
{
    redde (f32)fixus_fortuitum(k, rivus, semen) / (f32)FIXUS_UNUM;
}

interior Locus
_locus (
    f32 x,
    f32 z)
{
    Locus l;

    l.x = x;
    l.z = z;
    redde l;
}

interior Locus
_inter (
    Locus a,
    Locus b,
      f32 t)
{
    redde _locus(a.x + (b.x - a.x) * t, a.z + (b.z - a.z) * t);
}

interior f32
_longitudo (
    Locus a,
    Locus b)
{
    redde (f32)sqrt((f64)((b.x - a.x) * (b.x - a.x) + (b.z - a.z)
        * (b.z - a.z)));
}

interior StereometriaVector
_v (
    Locus l,
      f32 y)
{
    redde stereometria_vector(l.x, y, l.z);
}

/* coordinatae texturae ex facie ipsa: s secus (linea aequa), t deorsum
 * per clivum. Facies in plano uno per duo triangula sine sutura
 * continuatur */
interior vacuum
_coordinatas_ponere (
                   s32 materia,
    StereometriaVector a,
    StereometriaVector b,
    StereometriaVector c,
    StereometriaVector d,
    StereometriaVector intus,
                   f32 st[IV][II])
{
    StereometriaVector p[IV];
    f32 u_x    = c.x - a.x;
    f32 u_y    = c.y - a.y;
    f32 u_z    = c.z - a.z;
    f32 v_x    = d.x - b.x;
    f32 v_y    = d.y - b.y;
    f32 v_z    = d.z - b.z;
    f32 n_x    = u_y * v_z - u_z * v_y;
    f32 n_y    = u_z * v_x - u_x * v_z;
    f32 n_z    = u_x * v_y - u_y * v_x;
    f32 longa  = (f32)sqrt((f64)(n_x * n_x + n_y * n_y + n_z * n_z));
    f32 h_x    = 1.0f;
    f32 h_z    = 0.0f;
    f32 plana;
    s32 k;

    longa = longa > 1.0e-6f ? longa : 1.0f;
    si (n_x * (a.x - intus.x) + n_y * (a.y - intus.y) + n_z * (a.z
        - intus.z) < 0.0f)
    {
        longa = -longa;
    }
    n_x    /= longa;
    n_y    /= longa;
    n_z    /= longa;
    plana  = (f32)sqrt((f64)(n_x * n_x + n_z * n_z));
    si (plana > 0.02f)
    {
        h_x = n_z / plana;
        h_z = -n_x / plana;
    }
    p[ZEPHYRUM]  = a;
    p[I]         = b;
    p[II]        = c;
    p[III]       = d;
    per (k = ZEPHYRUM; k < IV; k++)
    {
        st[k][ZEPHYRUM] = (p[k].x * h_x + p[k].z * h_z)
            / MENSURAE[materia][ZEPHYRUM];
        st[k][I]        = -(p[k].x * n_y * h_z + p[k].y * (n_z * h_x
            - n_x * h_z) - p[k].z * n_y * h_x) / MENSURAE[materia][I];
    }
}

/* : coordinatae datae, aut NIHIL (e_x facie) */
interior vacuum
_quadrangulum_textum (
        StatuaStructor* s,
                   s32  materia,
    StereometriaVector  a,
    StereometriaVector  b,
    StereometriaVector  c,
    StereometriaVector  d,
    StereometriaVector  intus,
                   f32  st[IV][II])
{
    f32 c_i[VI];
    f32 c_ii[VI];
    s32 k;

    per (k = ZEPHYRUM; k < II; k++)
    {
        c_i[k]        = st[ZEPHYRUM][k];
        c_i[II + k]   = st[I][k];
        c_i[IV + k]   = st[II][k];
        c_ii[k]       = st[ZEPHYRUM][k];
        c_ii[II + k]  = st[II][k];
        c_ii[IV + k]  = st[III][k];
    }
    statua_structor_triangulum(s, FONTIUM + materia, a, b, c, intus,
        c_i);
    statua_structor_triangulum(s, FONTIUM + materia, a, c, d, intus,
        c_ii);
}

interior vacuum
_quadrangulum (
        StatuaStructor* s,
                   s32  materia,
    StereometriaVector  a,
    StereometriaVector  b,
    StereometriaVector  c,
    StereometriaVector  d,
    StereometriaVector  intus)
{
    f32 st[IV][II];

    _coordinatas_ponere(materia, a, b, c, d, intus, st);
    _quadrangulum_textum(s, materia, a, b, c, d, intus, st);
}

/* prisma super quadrangulum: imum et summum cuiusque anguli; tectum
 * eius opertum */
interior vacuum
_latera (
    StatuaStructor* s,
               s32  materia,
    constans Locus* l,
      constans f32* imum,
      constans f32* summum)
{
    StereometriaVector medium = stereometria_vector(0.0f, 0.0f, 0.0f);
                   s32 k;

    per (k = ZEPHYRUM; k < IV; k++)
    {
        medium.x += l[k].x * 0.25f;
        medium.z += l[k].z * 0.25f;
        medium.y += (imum[k] + summum[k]) * 0.125f;
    }
    per (k = ZEPHYRUM; k < IV; k++)
    {
        s32 n = (k + I) & III;

        _quadrangulum(s, materia, _v(l[k], imum[k]), _v(l[n], imum[n]),
            _v(l[n], summum[n]), _v(l[k], summum[k]), medium);
    }
}

interior vacuum
_prisma (
    StatuaStructor* s,
               s32  materia,
    constans Locus* l,
      constans f32* imum,
      constans f32* summum)
{
    _latera(s, materia, l, imum, summum);
    _quadrangulum(s, materia, _v(l[ZEPHYRUM], summum[ZEPHYRUM]),
        _v(l[I], summum[I]), _v(l[II], summum[II]), _v(l[III],
        summum[III]), _v(_inter(l[ZEPHYRUM], l[II], 0.5f),
        imum[ZEPHYRUM] - 9.0f));
}

interior vacuum
_prisma_planum (
    StatuaStructor* s,
               s32  materia,
    constans Locus* l,
               f32  imum,
               f32  summum)
{
    f32 a[IV];
    f32 b[IV];
    s32 k;

    per (k = ZEPHYRUM; k < IV; k++)
    {
        a[k] = imum;
        b[k] = summum;
    }
    _prisma(s, materia, l, a, b);
}

/* trabs inter puncta duo: crassitudo dimidia utrimque */
interior vacuum
_trabs_loca (
    Locus  a,
    Locus  b,
      f32  semi,
    Locus* l)
{
    f32 d  = _longitudo(a, b);
    f32 nx;
    f32 n_z;

    d            = d > 0.001f ? d : 1.0f;
    nx           = -(b.z - a.z) / d * semi;
    n_z          = (b.x - a.x) / d * semi;
    l[ZEPHYRUM]  = _locus(a.x + nx, a.z + n_z);
    l[I]         = _locus(b.x + nx, b.z + n_z);
    l[II]        = _locus(b.x - nx, b.z - n_z);
    l[III]       = _locus(a.x - nx, a.z - n_z);
}


/* ==================================================
 * Pavimenta
 * ================================================== */

interior vacuum
_pavire_textum (
                  Opus* p,
                   s32  materia,
    StereometriaVector  a,
    StereometriaVector  b,
    StereometriaVector  c,
    StereometriaVector  d,
                   f32  st[IV][II])
{
     Pavimenta* v = p->pavimenta;
           s32  i;
           s32  k;

    per (i = I; i < III; i++)
    {
        StereometriaVector  q[III];
                       s32  origo[III];
                Pavimentum* t;

        si (v->numerus >= PAVIMENTORUM_MAXIMUM)
        {
            v->plena = VERUM;
            redde;
        }
        q[ZEPHYRUM]      = a;
        q[I]             = i == I ? b : c;
        q[II]            = i == I ? c : d;
        origo[ZEPHYRUM]  = ZEPHYRUM;
        origo[I]         = i;
        origo[II]        = i + I;
        t                = &v->tabula[v->numerus++];
        t->materia       = materia;
        t->pictura       = p->pictura;
        per (k = ZEPHYRUM; k < III; k++)
        {
            t->x[k]             = q[k].x;
            t->y[k]             = q[k].y;
            t->z[k]             = q[k].z;
            t->st[k][ZEPHYRUM]  = st[origo[k]][ZEPHYRUM];
            t->st[k][I]         = st[origo[k]][I];
        }
    }
}

/* ut _prisma, sed summum pavimentum fit */
interior vacuum
_prisma_pavitum (
              Opus* p,
               s32  materia,
    constans Locus* l,
               f32  imum,
               f32  summum)
{
    StereometriaVector v[IV];
    StereometriaVector medium;
                   f32 st[IV][II];
                   f32 a[IV];
                   f32 b[IV];
                   s32 k;

    per (k = ZEPHYRUM; k < IV; k++)
    {
        a[k] = imum;
        b[k] = summum;
        v[k] = _v(l[k], summum);
    }
    _latera(p->pictura, materia, l, a, b);
    medium = _v(_inter(l[ZEPHYRUM], l[II], 0.5f), imum - 9.0f);
    _coordinatas_ponere(materia, v[ZEPHYRUM], v[I], v[II], v[III],
        medium, st);
    _pavire_textum(p, materia, v[ZEPHYRUM], v[I], v[II], v[III], st);
}

nomen structura {
    Locus l[ANGULI_FRAGMENTI];
      s32 n;
} Fragmentum;

/* pars fragmenti ubi signum * (latus a b) >= 0 */
interior vacuum
_fragmentum_secare (
    constans Fragmentum* f,
                  Locus  a,
                  Locus  b,
                    f32  signum,
             Fragmentum* exitus)
{
    s32 k;

    exitus->n = ZEPHYRUM;
    per (k = ZEPHYRUM; k < f->n && exitus->n + II <= ANGULI_FRAGMENTI;
         k++)
    {
        Locus e = f->l[k];
        Locus g = f->l[(k + I) % f->n];
          f32 h = signum * ((b.x - a.x) * (e.z - a.z) - (b.z - a.z)
              * (e.x - a.x));
          f32 i = signum * ((b.x - a.x) * (g.z - a.z) - (b.z - a.z)
              * (g.x - a.x));

        si (h >= 0.0f)
        {
            exitus->l[exitus->n++] = e;
        }
        si ((h >= 0.0f) != (i >= 0.0f))
        {
            exitus->l[exitus->n++] = _inter(e, g, h / (h - i));
        }
    }
}

interior f32
_fragmenti_area (
    constans Fragmentum* f)
{
    f32 area = 0.0f;
    s32 k;

    per (k = I; k + I < f->n; k++)
    {
        area += (f->l[k].x - f->l[ZEPHYRUM].x) * (f->l[k + I].z
            - f->l[ZEPHYRUM].z) - (f->l[k].z - f->l[ZEPHYRUM].z)
            * (f->l[k + I].x - f->l[ZEPHYRUM].x);
    }
    redde (area < 0.0f ? -area : area) * 0.5f;
}

interior Locus
_pavimenti_angulus (
    constans Pavimentum* t,
                    s32  k)
{
    redde _locus(t->x[k % III], t->z[k % III]);
}

interior f32
_pavimenti_signum (
    constans Pavimentum* t)
{
    redde (t->x[I] - t->x[ZEPHYRUM]) * (t->z[II] - t->z[ZEPHYRUM])
        - (t->z[I] - t->z[ZEPHYRUM]) * (t->x[II] - t->x[ZEPHYRUM])
        > 0.0f ? 1.0f : -1.0f;
}

/* pondera barycentrica loci */
interior vacuum
_pondera (
    constans Pavimentum* t,
                  Locus  l,
                    f32* w)
{
    f32 a = t->x[I] - t->x[ZEPHYRUM];
    f32 b = t->z[I] - t->z[ZEPHYRUM];
    f32 c = t->x[II] - t->x[ZEPHYRUM];
    f32 d = t->z[II] - t->z[ZEPHYRUM];
    f32 m = a * d - b * c;
    f32 u = l.x - t->x[ZEPHYRUM];
    f32 v = l.z - t->z[ZEPHYRUM];

    w[I]         = (u * d - v * c) / m;
    w[II]        = (a * v - b * u) / m;
    w[ZEPHYRUM]  = 1.0f - w[I] - w[II];
}

interior f32
_pavimenti_altitudo (
    constans Pavimentum* t,
                  Locus  l)
{
    f32 w[III];

    _pondera(t, l, w);
    redde w[ZEPHYRUM] * t->y[ZEPHYRUM] + w[I] * t->y[I] + w[II]
        * t->y[II];
}

interior vacuum
_fragmentum_ex_pavimento (
    constans Pavimentum* t,
             Fragmentum* f)
{
    s32 k;

    f->n = III;
    per (k = ZEPHYRUM; k < III; k++)
    {
        f->l[k] = _pavimenti_angulus(t, k);
    }
}

/* num t sub q secandum sit: communis area et altitudo fere eadem */
interior b32
_cedit (
    constans Pavimenta* v,
                   i32  t,
                   i32  q)
{
    /* semper ordine eodem computatur, ne ambo aut neutrum cedat */
                    i32  prior      = t < q ? t : q;
                    i32  posterior  = t < q ? q : t;
    constans Pavimentum* a          = &v->tabula[prior];
    constans Pavimentum* b          = &v->tabula[posterior];
             Fragmentum  f;
                  Locus  medium = _locus(0.0f, 0.0f);
                    f32  d;
                    s32  k;

    per (k = ZEPHYRUM; k < II; k++)
    {
        constans f32* e = k ? a->z : a->x;
        constans f32* g = k ? b->z : b->x;

        si (   (e[ZEPHYRUM] >= g[ZEPHYRUM] && e[ZEPHYRUM] >= g[I]
                && e[ZEPHYRUM] >= g[II] && e[I] >= g[ZEPHYRUM]
                && e[I] >= g[I] && e[I] >= g[II] && e[II] >= g[ZEPHYRUM]
                && e[II] >= g[I] && e[II] >= g[II])
            || (e[ZEPHYRUM] <= g[ZEPHYRUM] && e[ZEPHYRUM] <= g[I]
                && e[ZEPHYRUM] <= g[II] && e[I] <= g[ZEPHYRUM]
                && e[I] <= g[I] && e[I] <= g[II] && e[II] <= g[ZEPHYRUM]
                && e[II] <= g[I] && e[II] <= g[II]))
        {
            redde FALSUM;
        }
    }
    _fragmentum_ex_pavimento(a, &f);
    per (k = ZEPHYRUM; k < III; k++)
    {
        Fragmentum g;

        _fragmentum_secare(&f, _pavimenti_angulus(b, k),
            _pavimenti_angulus(b, k + I), _pavimenti_signum(b), &g);
        f = g;
    }
    si (f.n < III || _fragmenti_area(&f) < 1.0e-4f)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < f.n; k++)
    {
        medium.x += f.l[k].x / (f32)f.n;
        medium.z += f.l[k].z / (f32)f.n;
    }
    d = _pavimenti_altitudo(b, medium) - _pavimenti_altitudo(a, medium);
    si (d > PAVIMENTI_LIMEN || d < -PAVIMENTI_LIMEN)
    {
        redde FALSUM;
    }
    /* aequalia: prius cedit */
    redde (d > -1.0e-4f) == (t == prior);
}

/* pavimenta omnia secta structoribus suis dare */
interior b32
_pavimenta_finire (
      Piscina* piscina,
    Pavimenta* v)
{
    Fragmentum* f = (Fragmentum*)piscina_allocare(piscina,
        II * FRAGMENTORUM_MAXIMUM * magnitudo(Fragmentum));
    i32 t;
    i32 q;
    s32 k;

    si (!f || v->plena)
    {
        redde FALSUM;
    }
    per (t = ZEPHYRUM; t < v->numerus; t++)
    {
        constans Pavimentum* a   = &v->tabula[t];
                 Fragmentum* ex  = f;
                 Fragmentum* ad  = f + FRAGMENTORUM_MAXIMUM;
                        s32  n   = I;
                        s32  i;

        si (_longitudo(_pavimenti_angulus(a, ZEPHYRUM),
            _pavimenti_angulus(a, I)) < 1.0e-4f)
        {
            perge;
        }
        _fragmentum_ex_pavimento(a, &ex[ZEPHYRUM]);
        per (q = ZEPHYRUM; q < v->numerus && n > ZEPHYRUM; q++)
        {
            constans Pavimentum* b = &v->tabula[q];
                     Fragmentum* alia;
                            f32  signum;
                            s32  m = ZEPHYRUM;

            si (q == t || !_cedit(v, t, q))
            {
                perge;
            }
            signum = _pavimenti_signum(b);
            per (i = ZEPHYRUM; i < n; i++)
            {
                Fragmentum restat = ex[i];

                /* per latera: quod extra est manet, reliquum pergit */
                per (k = ZEPHYRUM; k < III && restat.n > II; k++)
                {
                    Fragmentum intra;
                         Locus c = _pavimenti_angulus(b, k);
                         Locus d = _pavimenti_angulus(b, k + I);

                    si (m >= FRAGMENTORUM_MAXIMUM)
                    {
                        redde FALSUM;
                    }
                    _fragmentum_secare(&restat, c, d, -signum, &ad[m]);
                    _fragmentum_secare(&restat, c, d, signum, &intra);
                    si (   ad[m].n > II
                        && _fragmenti_area(&ad[m]) > 1.0e-4f)
                    {
                        m++;
                    }
                    restat = intra;
                }
            }
            alia  = ex;
            ex    = ad;
            ad    = alia;
            n     = m;
        }
        per (i = ZEPHYRUM; i < n; i++)
        {
            per (k = I; k + I < ex[i].n; k++)
            {
                StereometriaVector p[III];
                               f32 c[VI];
                               s32 j;

                per (j = ZEPHYRUM; j < III; j++)
                {
                    Locus l = ex[i].l[j == ZEPHYRUM ? ZEPHYRUM
                        : k + j - I];
                      f32 w[III];

                    _pondera(a, l, w);
                    p[j] = _v(l, w[ZEPHYRUM] * a->y[ZEPHYRUM] + w[I]
                        * a->y[I] + w[II] * a->y[II]);
                    c[j * II] = w[ZEPHYRUM]
                        * a->st[ZEPHYRUM][ZEPHYRUM] + w[I]
                        * a->st[I][ZEPHYRUM] + w[II]
                        * a->st[II][ZEPHYRUM];
                    c[j * II + I] = w[ZEPHYRUM] * a->st[ZEPHYRUM][I]
                        + w[I] * a->st[I][I] + w[II] * a->st[II][I];
                }
                (vacuum)statua_structor_triangulum(a->pictura,
                    FONTIUM + a->materia, p[ZEPHYRUM], p[I], p[II],
                    stereometria_vector(p[ZEPHYRUM].x, -1.0e4f,
                    p[ZEPHYRUM].z), c);
            }
        }
    }
    redde VERUM;
}

/* pinnae super trabem a ad b */
interior vacuum
_pinnae (
    StatuaStructor* s,
             Locus  a,
             Locus  b,
               f32  semi,
               f32  y,
               f32  altitudo)
{
    s32 n = (s32)(_longitudo(a, b) / 2.0f + 0.5f);
    s32 k;

    per (k = ZEPHYRUM; k < n; k++)
    {
        Locus l[IV];

        _trabs_loca(_inter(a, b, ((f32)k + 0.22f) / (f32)n), _inter(a,
            b, ((f32)k + 0.78f) / (f32)n), semi, l);
        _prisma_planum(s, COLOR_MOENIA, l, y - 0.1f, y + altitudo);
    }
}

/* tabula plana ante parietem a ad b, ab 'intus' aversa; medium et
 * latitudo secundum parietem */
interior vacuum
_tabulam (
    StatuaStructor* s,
               s32  materia,
             Locus  a,
             Locus  b,
             Locus  intus,
               f32  medium,
               f32  latitudo,
               f32  y0,
               f32  y1,
               f32  ante)
{
      f32 d    = _longitudo(a, b);
      f32 nx   = -(b.z - a.z) / d;
      f32 n_z  = (b.x - a.x) / d;
    Locus p;
    Locus q;

    si ((intus.x - a.x) * nx + (intus.z - a.z) * n_z > 0.0f)
    {
        nx   = -nx;
        n_z  = -n_z;
    }
    p    = _inter(a, b, medium - latitudo * 0.5f / d);
    q    = _inter(a, b, medium + latitudo * 0.5f / d);
    p.x  += nx * ante;
    p.z  += n_z * ante;
    q.x  += nx * ante;
    q.z  += n_z * ante;
    _quadrangulum(s, materia, _v(p, y0), _v(q, y0), _v(q, y1), _v(p,
        y1), _v(intus, (y0 + y1) * 0.5f));
}

/* foramen: margo lapideus, in eo obscurum */
interior vacuum
_foramen (
    StatuaStructor* s,
             Locus  a,
             Locus  b,
             Locus  intus,
               f32  medium,
               f32  latitudo,
               f32  y0,
               f32  y1)
{
    _tabulam(s, COLOR_LAPIS, a, b, intus, medium, latitudo + 0.36f, y0
        - 0.16f, y1 + 0.26f, MARGO_ANTE);
    _tabulam(s, COLOR_FORAMEN, a, b, intus, medium, latitudo, y0, y1,
        ANTE_PARIETEM);
}

/* foramen valvis ligneis clausum */
interior vacuum
_ostium (
    StatuaStructor* s,
               s32  lignum,
             Locus  a,
             Locus  b,
             Locus  intus,
               f32  medium,
               f32  latitudo,
               f32  y0,
               f32  y1)
{
    _tabulam(s, COLOR_LAPIS, a, b, intus, medium, latitudo + 0.5f, y0,
        y1 + 0.32f, MARGO_ANTE);
    _tabulam(s, lignum, a, b, intus, medium, latitudo, y0, y1,
        ANTE_PARIETEM);
}

/* fenestrae et ianua faciei a ad b, a limine ad cornicem */
/* an apertura in situ q arcum viae tangat (oppidum_rete.h) */
interior b32
_sub_arcu (
    constans Oppidum* o,
               Locus  q,
                 f32  semi,
                 f32  imum,
                 f32  summum)
{
    f32 u = (f32)OPPIDUM_UNITAS;

    redde oppidum_sub_arcu(o, (s32)(q.x * u), (s32)(q.z * u),
        (s32)(semi * u), (s32)(imum * u), (s32)(summum * u));
}

/* an apertura faciei ab alio modulo occupata sit (Oppidum.occupata) */
interior b32
_occupatur (
              constans Oppidum* o,
    constans OppidumAedificium* a,
                           b32  superior,
                           f32  medium,
                           f32  semi,
                           f32  imum)
{
    s32 k;

    per (k = ZEPHYRUM; k < o->occupatorum; k++)
    {
        constans OppidumOccupatum* e = &o->occupata[k];

        si (   e->aedificium >= ZEPHYRUM
            && &o->aedificia[e->aedificium] == a
            && !e->superior == !superior && imum < _f(e->altitudo)
            && medium + semi > _f(e->t0) && medium - semi < _f(e->t1))
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

interior vacuum
_faciem_pingere (
           constans Oppidum* o,
 constans OppidumAedificium* a_domus,
             StatuaStructor* s,
                      Locus  a,
                      Locus  b,
                      Locus  intus,
                        f32  limen,
                        f32  cornix,
                        b32  ianua,
                        i32  semen,
                        i32  facies)
{
    f32 lata      = _longitudo(a, b);
    s32 columnae  = (s32)(lata / 2.9f);
    s32 tabulata  = (s32)((cornix - limen + 0.8f) / TABULATUM);
    s32 locus_ianuae;
    OppidumIanuaSitus situs;
    /* alia domus multas fenestras habet, alia paucas */
    f32 copia   = 0.42f + 0.4f * _fors(semen, RIVUS_FENESTRAE, 9000);
    /* valvae: dimidia fere pars domuum, color unus cuique */
    b32 habet_valvas = _fors(semen, RIVUS_VALVAE, ZEPHYRUM) < 0.55f;
    s32 lignum  = COLOR_LIGNUM + (_fors(semen, RIVUS_VALVAE, I) < 0.55f
        ? ZEPHYRUM : I);
    f32 d       = lata > 0.01f ? lata : 0.01f;
    s32 k;
    s32 i;

    si (columnae < I)
    {
        columnae = I;
    }
    si (tabulata < I)
    {
        tabulata = I;
    }
    /* ianua ex consilio: eadem quam incolae petunt */
    ianua = ianua && oppidum_ianuam_locare(o, a_domus, facies == II,
        &situs);
    si (ianua)
    {
        columnae = situs.columnae;
    }
    locus_ianuae = ianua ? situs.columna : -I;
    per (k = ZEPHYRUM; k < tabulata; k++)
    {
        /* tabulata sursum dividuntur: summum sub cornice */
        f32 y = limen + (cornix - limen) * (f32)k / (f32)tabulata;

        per (i = ZEPHYRUM; i < columnae; i++)
        {
            i32 n  = facies * C + (i32)(k * X + i) + I;
            f32 t  = ((f32)i + 0.5f + 0.42f * (_fors(semen,
                RIVUS_FENESTRAE, n + 1000) - 0.5f)) / (f32)columnae;

            si (k == ZEPHYRUM && ianua && i == locus_ianuae)
            {
                _ostium(s, _fors(semen, RIVUS_VALVAE, II) < 0.6f
                    ? COLOR_LIGNUM + II : lignum, a, b, intus,
                    (f32)situs.pars / (f32)FIXUS_UNUM, 1.5f,
                    limen - 0.3f, limen + 3.0f);
            }
            alioquin si (_fors(semen, RIVUS_FENESTRAE, n)
                         < (k == ZEPHYRUM ? copia * 0.4f : copia))
            {
                f32 alta = k == tabulata - I && tabulata > I ? 0.9f
                    : 1.45f;
                f32 imum = y + 1.5f + 0.5f * _fors(semen,
                    RIVUS_FENESTRAE, n + 2000);

                si (   _sub_arcu(o, _inter(a, b, t), habet_valvas ? 1.2f
                    : 0.7f, imum, imum + alta)
                    || _occupatur(o, a_domus, facies == II, t * d,
                           habet_valvas ? 0.95f : 0.65f, imum - limen))
                {
                    perge;
                }

                _foramen(s, a, b, intus, t, 0.85f, imum, imum + alta);
                si (   habet_valvas && alta > 1.0f
                    && _fors(semen, RIVUS_VALVAE, n + C) < 0.7f)
                {
                    _tabulam(s, lignum, a, b, intus, t - 0.66f / d,
                        0.44f, imum - 0.04f, imum + alta + 0.04f,
                        VALVAE_ANTE);
                    _tabulam(s, lignum, a, b, intus, t + 0.66f / d,
                        0.44f, imum - 0.04f, imum + alta + 0.04f,
                        VALVAE_ANTE);
                }
            }
        }
    }
}


/* ==================================================
 * Tecta
 * ================================================== */

/* planum tecti: a, b culmen; c, d subgrunda (c sub b). 'foras' ultra
 * parietem subgrundae, 'latera' ultra fines */
interior vacuum
_planum_tecti (
    StatuaStructor* s,
               s32  materia,
             Locus  a,
             Locus  b,
             Locus  c,
             Locus  d,
               f32  culmen,
               f32  cornix,
               f32  foras,
               f32  latera)
{
    Locus l[IV];
      f32 imum[IV];
      f32 summum[IV];
      f32 u = foras / (_longitudo(b, c) + 0.01f);
      f32 v = foras / (_longitudo(a, d) + 0.01f);
      f32 w = latera / (_longitudo(a, b) + 0.01f);
      f32 q = latera / (_longitudo(d, c) + 0.01f);
      s32 k;

    l[II]           = _inter(b, c, 1.0f + u);
    l[III]          = _inter(a, d, 1.0f + v);
    imum[II]        = culmen + (cornix - culmen) * (1.0f + u);
    imum[III]       = culmen + (cornix - culmen) * (1.0f + v);
    c               = l[II];
    d               = l[III];
    l[ZEPHYRUM]     = _inter(a, b, -w);
    l[I]            = _inter(a, b, 1.0f + w);
    l[II]           = _inter(d, c, 1.0f + q);
    l[III]          = _inter(d, c, -q);
    imum[ZEPHYRUM]  = culmen;
    imum[I]         = culmen;
    per (k = ZEPHYRUM; k < IV; k++)
    {
        summum[k] = imum[k] + TEGULAE;
    }
    _prisma(s, materia, l, imum, summum);
    /* infra quoque: subgrunda a valle videtur */
    _quadrangulum(s, materia, _v(l[ZEPHYRUM], imum[ZEPHYRUM]), _v(l[I],
        imum[I]), _v(l[II], imum[II]), _v(l[III], imum[III]),
        _v(l[ZEPHYRUM], summum[ZEPHYRUM] + 9.0f));
}

interior vacuum
_fastigium (
    StatuaStructor* s,
               s32  materia,
             Locus  a,
             Locus  b,
             Locus  c,
               f32  cornix,
               f32  culmen,
             Locus  intus)
{
    StereometriaVector p = _v(a, cornix);
    StereometriaVector q = _v(b, cornix);
    StereometriaVector r = _v(c, culmen);
                   f32 st[IV][II];

    _coordinatas_ponere(materia, p, q, r, p, _v(intus, cornix), st);
    statua_structor_triangulum(s, FONTIUM + materia, p, q, r, _v(intus,
        cornix),
        &st[ZEPHYRUM][ZEPHYRUM]);
}

interior vacuum
_tectum (
              StatuaStructor* s,
                         s32  tegulae,
                         s32  paries,
              constans Locus* l,
                         f32  cornix,
                         f32  altum,
                         i32  genus,
                         f32  latera)
{
    Locus intus = _inter(_inter(l[ZEPHYRUM], l[I], 0.5f), _inter(l[III],
        l[II], 0.5f), 0.5f);
      f32 culmen  = cornix + altum;
    Locus a;
    Locus b;

    si (genus == OPPIDUM_TECTUM_SECUNDUM)
    {
        a = _inter(l[ZEPHYRUM], l[III], 0.5f);
        b = _inter(l[I], l[II], 0.5f);
        _planum_tecti(s, tegulae, a, b, l[II], l[III], culmen, cornix,
            PROCEDENTIA, latera);
        _planum_tecti(s, tegulae, b, a, l[ZEPHYRUM], l[I], culmen,
            cornix, PROCEDENTIA, latera);
        _fastigium(s, paries, l[ZEPHYRUM], l[III], a, cornix, culmen,
            intus);
        _fastigium(s, paries, l[I], l[II], b, cornix, culmen, intus);
    }
    alioquin si (genus == OPPIDUM_TECTUM_TRANSVERSUM)
    {
        a = _inter(l[ZEPHYRUM], l[I], 0.5f);
        b = _inter(l[III], l[II], 0.5f);
        _planum_tecti(s, tegulae, a, b, l[III], l[ZEPHYRUM], culmen,
            cornix, latera, PROCEDENTIA);
        _planum_tecti(s, tegulae, b, a, l[I], l[II], culmen, cornix,
            latera, PROCEDENTIA);
        _fastigium(s, paries, l[ZEPHYRUM], l[I], a, cornix, culmen,
            intus);
        _fastigium(s, paries, l[III], l[II], b, cornix, culmen, intus);
    }
    alioquin
    {
        _planum_tecti(s, tegulae, l[ZEPHYRUM], l[I], l[II], l[III],
            culmen, cornix, PROCEDENTIA, latera);
        _quadrangulum(s, paries, _v(l[ZEPHYRUM], cornix), _v(l[I],
            cornix),
            _v(l[I], culmen), _v(l[ZEPHYRUM], culmen), _v(intus,
                cornix));
        _fastigium(s, paries, l[ZEPHYRUM], l[III], l[ZEPHYRUM], cornix,
            culmen, intus);
        _fastigium(s, paries, l[I], l[II], l[I], cornix, culmen,
            intus);
    }
}


/* ==================================================
 * Fornix
 * ================================================== */

/* murus supra apertum: apertum ab a ad b (in fronte), crassitudo per
 * vectorem 'per_x, per_z'; ortus arcus, summum eius, summum muri */
interior vacuum
_fornicem (
    StatuaStructor* s,
               s32  materia,
             Locus  a,
             Locus  b,
             Locus  trans,
               f32  ortus,
               f32  apex,
               f32  summum)
{
    f32 semi = 0.5f;
    s32 k;

    per (k = ZEPHYRUM; k < ARCUS_PARTES; k++)
    {
          f64 alpha  = STEREOMETRIA_PI * (f64)k / ARCUS_PARTES;
          f64 beta   = STEREOMETRIA_PI * (f64)(k + I) / ARCUS_PARTES;
        Locus p      = _inter(a, b, semi - semi * (f32)cos(alpha));
        Locus q      = _inter(a, b, semi - semi * (f32)cos(beta));
        Locus l[IV];
          f32 imum[IV];
          f32 caput[IV];
          s32 i;

        l[ZEPHYRUM]     = p;
        l[I]            = q;
        l[II]           = _locus(q.x + trans.x, q.z + trans.z);
        l[III]          = _locus(p.x + trans.x, p.z + trans.z);
        imum[ZEPHYRUM]  = ortus + (apex - ortus) * (f32)sin(alpha);
        imum[I]         = ortus + (apex - ortus) * (f32)sin(beta);
        imum[II]        = imum[I];
        imum[III]       = imum[ZEPHYRUM];
        per (i = ZEPHYRUM; i < IV; i++)
        {
            caput[i] = summum;
        }
        _prisma(s, materia, l, imum, caput);
        /* fornix infra */
        _quadrangulum(s, materia, _v(l[ZEPHYRUM], imum[ZEPHYRUM]),
            _v(l[I],
            imum[I]), _v(l[II], imum[II]), _v(l[III], imum[III]),
            _v(l[ZEPHYRUM], summum + 9.0f));
    }
}


/* ==================================================
 * Arcus e cuneis (muri_arcus.h)
 * ================================================== */

#define ORDO_ARCUUM      0.5
#define ANULUS_VIAE      0.6      /* altitudo cuneorum */
#define ANULUS_PORTAE    0.8
#define IUNCTURA_ARCUUM  0.05
#define EMINENTIA_ANULI  0.1f
#define LAXAMENTUM_ANULI 0.001

/* arcus unus: frons a medio "m" secundum "d" (unitas) patet, murus
 * inde crassitudinem per n = (-d.z, d.x) habet */
nomen structura {
    Locus m;
    Locus d;
      f32 radius;
      f32 anulus;
      f32 crassitudo;
      f32 ortus;       /* altitudines ordinum: multiplices ORDINIS */
      f32 summum;
} ArcusForma;

interior f32
_ad_ordinem (
    f32 y)
{
    redde (f32)(floor((f64)y / ORDO_ARCUUM + 0.5) * ORDO_ARCUUM);
}

interior f64
_humus_arcus (
    vacuum* datum,
       f64  x,
       f64  z)
{
    (vacuum)x;
    (vacuum)z;
    redde *(constans f64*)datum;
}

interior b32
_cuneos_parare (
    Opus* p)
{
    /* murus tofi, cunei lapidis durioris et pallidioris */
                 MuriColores  colores;
    constans     MuriMateria* t       = p->materia ? &p->materia->arcuum
        : NIHIL;
          MuriStatuaMateriae* m;

    si (p->cunei)
    {
        redde VERUM;
    }
    m = (MuriStatuaMateriae*)piscina_allocare(p->piscina,
        magnitudo(MuriStatuaMateriae));
    si (!m || !muri_statua_colores(MURI_LAPIS_ARENARIUS, &colores))
    {
        redde FALSUM;
    }
    colores.petra              = FALSUM;
    colores.facies[ZEPHYRUM]   = 0.76;
    colores.facies[I]          = 0.58;
    colores.facies[II]         = 0.36;
    colores.nucleus[ZEPHYRUM]  = 0.70;
    colores.nucleus[I]         = 0.53;
    colores.nucleus[II]        = 0.33;
    colores.angulus[ZEPHYRUM]  = 0.84;
    colores.angulus[I]         = 0.69;
    colores.angulus[II]        = 0.48;
    si (   !muri_statua_materias_parare(p->pictura, &colores, FALSUM, t,
               m)
        || !muri_statua_cuneos_parare(p->pictura, &colores, t,
               IUNCTURA_ARCUUM, m))
    {
        redde FALSUM;
    }
    p->cunei = m;
    redde VERUM;
}

/* Anulus cuneorum solus e muri.h: murus circa eum noster est, ne duo
 * genera lapidum in eodem muro iaceant. Anulus paulum eminet.
 *
 * Redde: FALSUM si muri.h arcum recusat (nihil additum) */
interior b32
_arcum_cuneatum (
                    Opus* p,
     constans ArcusForma* f)
{
    MuriConsilium* c;
    MuriPraecepta  q     = muri_praecepta_ordinaria();
            Murus* m;
        MuriArcus* a;
              f64  humus  = (f64)f->ortus - II * ORDO_ARCUUM;
              f64  semi   = (f64)f->radius + (f64)f->anulus;
              f64  nx     = -(f64)f->d.z * (f64)EMINENTIA_ANULI;
              f64  n_z    = (f64)f->d.x * (f64)EMINENTIA_ANULI;
              s32  k;

    si (!_cuneos_parare(p))
    {
        redde FALSUM;
    }
    c = (MuriConsilium*)piscina_allocare(p->piscina, magnitudo(*c));
    si (!c)
    {
        redde FALSUM;
    }
    memset(c, ZEPHYRUM, magnitudo(*c));
    c->vertices_numerus      = II;
    c->vertices[ZEPHYRUM].x  = (f64)f->m.x - (f64)f->d.x * semi - nx;
    c->vertices[ZEPHYRUM].z  = (f64)f->m.z - (f64)f->d.z * semi - n_z;
    c->vertices[I].x         = (f64)f->m.x + (f64)f->d.x * semi - nx;
    c->vertices[I].z         = (f64)f->m.z + (f64)f->d.z * semi - n_z;
    c->arcus_numerus         = I;
    a                        = c->arcus;
    a->s                     = semi;
    /* "d" in f32 unitas fere est: paries unguem brevior esse potest, et
     * muri_arcus.c finem 1e-9 solum fert */
    a->latitudo          = (f64)f->radius - LAXAMENTUM_ANULI;
    a->imum              = -II;
    a->ortus             = II;
    a->crassitudo        = (f64)f->anulus;
    a->fultus[ZEPHYRUM]  = a->fultus[I] = VERUM;
    q.lapis              = muri_lapis_arenarius();
    q.lapis.cellula      = 1.0;
    q.ordo_altitudo      = ORDO_ARCUUM;
    q.ordines                = (s32)(((f64)f->summum - humus)
        / ORDO_ARCUUM + 0.5);
    q.fines_recti  = VERUM;
    q.crassitudo   = (f64)f->crassitudo + (f64)EMINENTIA_ANULI * 2.0;
    q.pinnae       = ZEPHYRUM;
    q.fasciae      = FALSUM;
    q.lateres      = FALSUM;
    q.semen        = p->oppidum->praecepta.semen;
    m              = muri_struere(p->piscina, c, &q, _humus_arcus,
        &humus);
    si (!m || !muri_incipere(m) || m->cunei_numerus < III)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < muri_cuneus(m, ZEPHYRUM, ZEPHYRUM); k++)
    {
        m->status[k] = MURI_NULLA;
    }
    redde muri_statua_murum_addere(p->piscina, p->pictura, p->cunei, m,
            ZEPHYRUM, 0.0, _humus_arcus, &humus, NIHIL);
}


/* ==================================================
 * Aedificia
 * ================================================== */

interior vacuum
_loca_legere (
    constans s32* x,
    constans s32* z,
           Locus* l)
{
    s32 k;

    per (k = ZEPHYRUM; k < IV; k++)
    {
        l[k] = _locus(_f(x[k]), _f(z[k]));
    }
}

/* color parietis: vicini tono propinqui (lente per x mutatur), quarta
 * pars fere tectorio tincta */
interior s32
_parietem_eligere (
              constans Oppidum* o,
    constans OppidumAedificium* a)
{
    f32 locus  = _f(a->x[ZEPHYRUM] + a->x[II]) / 44.0f + 64.0f;
    i32 cella  = (i32)locus;
    f32 pars   = locus - (f32)cella;
    i32 rivus  = RIVUS_TONI + (i32)(a->series + I) * C;
    f32 tonus  = _fors(o->praecepta.semen, rivus, cella) * (1.0f - pars)
        + _fors(o->praecepta.semen, rivus, cella + I) * pars;
    s32 gradus;

    si (_fors(a->semen, RIVUS_COLORUM, III) < 0.3f)
    {
        redde COLOR_TECTORIUM + (s32)(_fors(a->semen, RIVUS_COLORUM,
            IV) * ((f32)OPPIDUM_TECTORII_COLORES - 0.01f));
    }
    tonus   += (_fors(a->semen, RIVUS_COLORUM, I) - 0.5f) * 0.45f;
    gradus  = (s32)(tonus * (f32)PARIETUM_GRADUS);
    gradus  = gradus < ZEPHYRUM ? ZEPHYRUM : gradus;
    gradus  = gradus >= PARIETUM_GRADUS ? PARIETUM_GRADUS - I : gradus;
    redde COLOR_PARIES + gradus;
}

/* pes domus in ora rupis: petra ipsa parietem paulum ascendit, ne linea
 * inter murum et rupem appareat */
interior vacuum
_pedem_rupis (
                           Opus* p,
     constans OppidumAedificium* a,
                 constans Locus* l,
                          Locus  intus)
{
    s32 k;

    per (k = I; k < IV; k++)
    {
        Locus u       = l[k];
        Locus v       = l[(k + I) & III];
          f32 longa   = _longitudo(u, v);
          f32 n_x     = (v.z - u.z) / longa;
          f32 n_z     = -(v.x - u.x) / longa;
          f32 imum_u  = _f(a->pes[k]);
          f32 imum_v  = _f(a->pes[(k + I) & III]);
          s32 n       = (s32)(longa / 1.2f) + I;
          f32 priora[II];
          s32 i;

        si ((intus.x - u.x) * n_x + (intus.z - u.z) * n_z > 0.0f)
        {
            n_x = -n_x;
            n_z = -n_z;
        }
        priora[ZEPHYRUM] = priora[I] = 0.0f;
        per (i = ZEPHYRUM; i <= n; i++)
        {
              f32 t = (f32)i / (f32)n;
            Locus q = _inter(u, v, t);
              f32 y    = _f(oppidum_solum(p->oppidum, (s32)((q.x + n_x
                  * 0.5f) * (f32)OPPIDUM_UNITAS), (s32)((q.z
                      + n_z * 0.5f)
                  * (f32)OPPIDUM_UNITAS)));
            f32 imum = imum_u + (imum_v - imum_u) * t;
            f32 extra = _f(oppidum_solum(p->oppidum, (s32)((q.x + n_x
                * 1.1f) * (f32)OPPIDUM_UNITAS), (s32)((q.z + n_z * 1.1f)
                * (f32)OPPIDUM_UNITAS))) - 0.8f;

            y = (y > imum ? y : imum) + 0.3f + 1.5f * _fors(a->semen,
                RIVUS_RUPIS, (i32)(k * C + i));
            /* ultra oram solum cadit: petra id sequitur */
            extra  = extra < imum - 4.0f ? imum - 4.0f : extra;
            imum   = extra < imum ? extra : imum;
            si (i > ZEPHYRUM)
            {
                Locus r = _inter(u, v, (f32)(i - I) / (f32)n);

                _quadrangulum(p->pictura, COLOR_RUPES,
                    _v(_locus(r.x + n_x * 0.45f, r.z + n_z * 0.45f),
                    priora[I]), _v(_locus(q.x + n_x * 0.45f, q.z + n_z
                    * 0.45f), imum), _v(_locus(q.x + n_x * 0.03f, q.z
                    + n_z * 0.03f), y), _v(_locus(r.x + n_x * 0.03f, r.z
                    + n_z * 0.03f), priora[ZEPHYRUM]), _v(intus,
                    imum));
            }
            priora[ZEPHYRUM]  = y;
            priora[I]         = imum;
        }
    }
}

interior vacuum
_domum (
                           Opus* p,
     constans OppidumAedificium* a)
{
    Locus l[IV];
      f32 imum[IV];
      f32 summum[IV];
      f32 cornix = _f(a->cornix);
      s32 paries = _parietem_eligere(p->oppidum, a);
      s32 tegulae = COLOR_TECTUM + (s32)(_fors(a->semen, RIVUS_COLORUM,
          II) * ((f32)TECTORUM_GRADUS - 0.01f));
    Locus intus;
      s32 k;

    _loca_legere(a->x, a->z, l);
    per (k = ZEPHYRUM; k < IV; k++)
    {
        imum[k]    = _f(a->pes[k]);
        summum[k]  = cornix;
    }
    intus = _inter(_inter(l[ZEPHYRUM], l[I], 0.5f), _inter(l[III],
        l[II], 0.5f), 0.5f);
    si (a->series == p->oppidum->praecepta.viae)
    {
        f32 medium[IV];

        /* infra summam rupem paries petra est: sub labro rupis apparet */
        per (k = ZEPHYRUM; k < IV; k++)
        {
            f32 rupes = imum[k];
            s32 i;

            per (i = ZEPHYRUM; i < III; i++)
            {
                Locus q  = _inter(l[k], intus, 0.12f * (f32)i);
                  f32 y    = _f(oppidum_solum(p->oppidum, (s32)(q.x
                      * (f32)OPPIDUM_UNITAS), (s32)(q.z
                      * (f32)OPPIDUM_UNITAS))) - 0.7f;

                rupes = y > rupes ? y : rupes;
            }
            medium[k] = rupes < cornix - 1.0f ? rupes : cornix - 1.0f;
        }
        _latera(p->pictura, COLOR_RUPES, l, imum, medium);
        _prisma(p->pictura, paries, l, medium, summum);
    }
    alioquin
    {
        _prisma(p->pictura, paries, l, imum, summum);
    }
    _prisma(p->gressus, ZEPHYRUM, l, imum, summum);
    _tectum(p->pictura, tegulae, paries, l, cornix, _f(a->fastigium),
        a->tectum, 0.12f);
    _faciem_pingere(p->oppidum, a, p->pictura, l[III], l[II], intus,
        _f(a->limen_inferum), cornix, a->ianua_inferior, a->semen, I);
    _faciem_pingere(p->oppidum, a, p->pictura, l[ZEPHYRUM], l[I], intus,
        _f(a->limen_superum), cornix, a->ianua_superior, a->semen, II);
    si (a->series == p->oppidum->praecepta.viae)
    {
        _pedem_rupis(p, a, l, intus);
    }
    si (_fors(a->semen, RIVUS_CAMINI, ZEPHYRUM) < 0.75f)
    {
        /* caminus in declivi superiore */
        Locus c = _inter(_inter(l[ZEPHYRUM], l[I], 0.25f + 0.5f
            * _fors(a->semen, RIVUS_CAMINI, I)), intus, 0.45f);

          f32 caput = cornix + _f(a->fastigium) + 1.5f;
        Locus q[IV];

        _trabs_loca(_locus(c.x - 0.45f, c.z), _locus(c.x + 0.45f, c.z),
            0.45f, q);
        _prisma_planum(p->pictura, paries, q, cornix, caput);
        _trabs_loca(_locus(c.x - 0.6f, c.z), _locus(c.x + 0.6f, c.z),
            0.6f, q);
        _prisma_planum(p->pictura, tegulae, q, caput, caput + 0.2f);
    }
}

interior vacuum
_sacellum (
                           Opus* p,
     constans OppidumAedificium* a)
{
    Locus l[IV];
      f32 imum[IV];
      f32 summum[IV];
      f32 limen = _f(a->limen_inferum);
      s32 k;

    _loca_legere(a->x, a->z, l);
    per (k = ZEPHYRUM; k < IV; k++)
    {
        imum[k]    = _f(a->pes[k]);
        summum[k]  = _f(a->cornix);
    }
    _prisma(p->pictura, COLOR_TECTORIUM, l, imum, summum);
    _prisma(p->gressus, ZEPHYRUM, l, imum, summum);
    _tectum(p->pictura, COLOR_TECTUM + I, COLOR_TECTORIUM, l,
        _f(a->cornix), _f(a->fastigium), a->tectum, 0.35f);
    _ostium(p->pictura, COLOR_LIGNUM + II, l[III], l[II],
        _inter(l[ZEPHYRUM], l[II],
        0.5f), 0.5f, 1.5f, limen - 0.4f, limen + 3.2f);
}

interior vacuum
_ecclesiam (
                           Opus* p,
     constans OppidumAedificium* a)
{
    Locus l[IV];
    Locus f0;
    Locus f1;
    Locus medium;
    Locus intus;
    Locus trans;
      f32 imum[IV];
      f32 summum[IV];
      f32 cornix  = _f(a->cornix);
      f32 culmen  = cornix + _f(a->fastigium);
      f32 limen   = _f(a->limen_superum);
      f32 d;
      s32 k;

    _loca_legere(a->x, a->z, l);
    per (k = ZEPHYRUM; k < IV; k++)
    {
        imum[k]    = _f(a->pes[k]);
        summum[k]  = cornix;
    }
    intus = _inter(_inter(l[ZEPHYRUM], l[I], 0.5f), _inter(l[III],
        l[II], 0.5f), 0.5f);
    _prisma(p->pictura, COLOR_TECTORIUM, l, imum, summum);
    _prisma(p->gressus, ZEPHYRUM, l, imum, summum);
    _tectum(p->pictura, COLOR_TECTUM + I, COLOR_TECTORIUM, l, cornix,
        _f(a->fastigium), a->tectum, 0.1f);

    /* frons ad aream: ianua, oculus, campanile planum */
    f0      = a->frons < ZEPHYRUM ? l[ZEPHYRUM] : l[I];
    f1      = a->frons < ZEPHYRUM ? l[III] : l[II];
    medium  = _inter(f0, f1, 0.5f);
    _ostium(p->pictura, COLOR_LIGNUM + II, f0, f1, intus, 0.5f, 2.2f,
        limen - 0.2f, limen
        + 4.2f);
    _foramen(p->pictura, f0, f1, intus, 0.5f, 1.5f, limen + 7.2f, limen
        + 8.7f);
    d        = _longitudo(f0, f1);
    trans.x  = (intus.x - medium.x) / _longitudo(intus, medium) * 0.9f;
    trans.z  = (intus.z - medium.z) / _longitudo(intus, medium) * 0.9f;
    {
        /* pilae III, arcus II, fastigiolum */
        hic_manens constans f32 PILAE[III][II] = { { -2.4f, -1.7f },
            { -0.35f, 0.35f }, { 1.7f, 2.4f } };
        f32 basis = culmen - 1.0f;

        Locus b[IV];

        b[ZEPHYRUM]  = _inter(f0, f1, 0.5f - 2.4f / d);
        b[I]         = _inter(f0, f1, 0.5f + 2.4f / d);
        b[II]        = _locus(b[I].x + trans.x, b[I].z + trans.z);
        b[III]       = _locus(b[ZEPHYRUM].x + trans.x, b[ZEPHYRUM].z
            + trans.z);
        _prisma_planum(p->pictura, COLOR_TECTORIUM, b, cornix, basis
            + 1.6f);
        per (k = ZEPHYRUM; k < III; k++)
        {
            Locus c[IV];

            c[ZEPHYRUM] = _inter(f0, f1, 0.5f + PILAE[k][ZEPHYRUM] / d);
            c[I] = _inter(f0, f1, 0.5f + PILAE[k][I] / d);
            c[II] = _locus(c[I].x + trans.x, c[I].z + trans.z);
            c[III]      = _locus(c[ZEPHYRUM].x + trans.x, c[ZEPHYRUM].z
                + trans.z);
            _prisma_planum(p->pictura, COLOR_TECTORIUM, c, basis,
                basis + 5.6f);
            si (k < II)
            {
                _fornicem(p->pictura, COLOR_TECTORIUM, c[I],
                    _inter(f0, f1, 0.5f + PILAE[k + I][ZEPHYRUM] / d),
                    trans, basis + 3.9f, basis + 4.6f, basis + 5.6f);
            }
        }
        _tectum(p->pictura, COLOR_TECTUM + I, COLOR_TECTORIUM, b,
            basis + 5.6f, 1.1f, OPPIDUM_TECTUM_TRANSVERSUM, 0.3f);
    }
    /* fenestrae longae in latere valli verso */
    per (k = ZEPHYRUM; k < III; k++)
    {
        _foramen(p->pictura, l[III], l[II], intus, 0.2f + 0.3f
            * (f32)k, 1.0f, cornix - 5.0f, cornix - 1.6f);
    }
}

interior vacuum
_turrim (
                           Opus* p,
     constans OppidumAedificium* a,
                            b32  magna)
{
    Locus l[IV];
    Locus m[IV];
      f32 imum[IV];
      f32 summum[IV];
      f32 cornix   = _f(a->cornix);
      f32 foras    = magna ? 0.7f : 0.25f;
      f32 cinctus  = magna ? 3.4f : 1.6f;
    Locus intus;
      s32 k;

    _loca_legere(a->x, a->z, l);
    intus = _inter(l[ZEPHYRUM], l[II], 0.5f);
    per (k = ZEPHYRUM; k < IV; k++)
    {
        f32 d      = _longitudo(intus, l[k]);

        imum[k]    = _f(a->pes[k]);
        summum[k]  = cornix;
        m[k]       = _inter(intus, l[k], 1.0f + foras * 1.41f / d);
    }
    /* corpus sine summo: corona id tegit */
    _latera(p->pictura, COLOR_MOENIA, l, imum, summum);
    _prisma(p->gressus, ZEPHYRUM, l, imum, summum);
    /* corona prominens, a corpore oblique orta */
    per (k = ZEPHYRUM; k < IV; k++)
    {
        s32 n = (k + I) & III;

        _quadrangulum(p->pictura, COLOR_MOENIA, _v(l[k], cornix
            - cinctus
            - foras * 1.6f), _v(l[n], cornix - cinctus - foras * 1.6f),
            _v(m[n], cornix - cinctus), _v(m[k], cornix - cinctus),
            _v(intus, cornix));
    }
    _prisma_pavitum(p, COLOR_MOENIA, m, cornix - cinctus, cornix);
    per (k = ZEPHYRUM; k < IV; k++)
    {
        s32 n = (k + I) & III;

        _pinnae(p->pictura, _inter(m[k], intus, 0.07f), _inter(m[n],
            intus, 0.07f), 0.3f, cornix, magna ? 1.5f : 1.0f);
    }
    si (magna)
    {
        f32 limen = _f(a->limen_inferum);

        _ostium(p->pictura, COLOR_LIGNUM + II, l[III], l[II], intus,
            0.5f, 1.6f, limen
            - 0.5f, limen + 3.2f);
        per (k = I; k < IV; k++)
        {
            f32 y = limen + (cornix - limen) * (f32)k * 0.21f;

            _foramen(p->pictura, l[III], l[II], intus, k & I ? 0.62f
                : 0.4f, 0.7f, y, y + 1.9f);
            _foramen(p->pictura, l[k & I ? ZEPHYRUM : I], l[k & I
                ? III : II], intus, 0.45f, 0.7f, y, y + 1.9f);
        }
    }
}

interior vacuum
_portam (
                           Opus* p,
     constans OppidumAedificium* a)
{
    f32 x0      = _f(a->x[ZEPHYRUM]);
    f32 x1      = _f(a->x[I]);
    f32 z0      = _f(a->z[ZEPHYRUM]);
    f32 z1      = _f(a->z[II]);
    f32 medium  = (z0 + z1) * 0.5f;
    f32 semi    = _f(a->hiatus) * 0.5f;
    f32 limen   = _f(a->limen_superum);
    f32 cornix  = _f(a->cornix);
    f32 apex    = limen + _f(a->fornix);
    ArcusForma f;
    b32 cuneatus;
    f32 imum    = _f(a->pes[ZEPHYRUM] < a->pes[II] ? a->pes[ZEPHYRUM]
        : a->pes[II]);
      s32 k;
    Locus m[IV];

    f.d           = _locus(0.0f, -1.0f);
    f.m           = _locus(x0 < x1 ? x0 : x1, medium);
    f.radius      = semi;
    f.anulus      = (f32)ANULUS_PORTAE;
    f.crassitudo  = x0 < x1 ? x1 - x0 : x0 - x1;
    f.ortus       = _ad_ordinem(apex - semi);
    f.summum      = _ad_ordinem(cornix);
    cuneatus      = _arcum_cuneatum(p, &f);
    per (k = ZEPHYRUM; k < II; k++)
    {
        Locus l[IV];
          f32 a_z = k == ZEPHYRUM ? z0 : medium + semi;
          f32 b_z = k == ZEPHYRUM ? medium - semi : z1;

        l[ZEPHYRUM]  = _locus(x0, a_z);
        l[I]         = _locus(x1, a_z);
        l[II]        = _locus(x1, b_z);
        l[III]       = _locus(x0, b_z);
        _prisma_planum(p->pictura, COLOR_MOENIA, l, imum, cuneatus
            ? f.ortus : cornix);
        _prisma_planum(p->gressus, ZEPHYRUM, l, imum, cornix);
    }
    si (cuneatus)
    {
        /* pilae super ortum angustiores: anulus in eas intrat */
        f32 patens = semi + f.anulus;

        per (k = ZEPHYRUM; k < II; k++)
        {
              f32 a_z = k == ZEPHYRUM ? z0 : medium + patens;
              f32 b_z = k == ZEPHYRUM ? medium - patens : z1;
            Locus l[IV];

            l[ZEPHYRUM]  = _locus(x0, a_z);
            l[I]         = _locus(x1, a_z);
            l[II]        = _locus(x1, b_z);
            l[III]       = _locus(x0, b_z);
            _prisma_planum(p->pictura, COLOR_MOENIA, l, f.ortus,
                cornix);
        }
        _fornicem(p->pictura, COLOR_MOENIA, _locus(x0, medium - patens),
            _locus(x0, medium + patens), _locus(x1 - x0, 0.0f), f.ortus,
            f.ortus + patens, cornix);
    }
    alioquin
    {
        p->arcus_simplices++;
        _fornicem(p->pictura, COLOR_MOENIA, _locus(x0, medium - semi),
            _locus(x0, medium + semi), _locus(x1 - x0, 0.0f), apex
                - semi
            * 0.9f, apex, cornix);
    }
    m[ZEPHYRUM]  = _locus(x0, z0);
    m[I]         = _locus(x1, z0);
    m[II]        = _locus(x1, z1);
    m[III]       = _locus(x0, z1);
    per (k = ZEPHYRUM; k < IV; k++)
    {
        s32 n = (k + I) & III;

        _pinnae(p->pictura, _inter(m[k], _locus((x0 + x1) * 0.5f,
            medium), 0.08f), _inter(m[n], _locus((x0 + x1) * 0.5f,
                medium), 0.08f), 0.3f, cornix, 1.1f);
    }
}


/* ==================================================
 * Viae, muri, arcus
 * ================================================== */

#define LATERIS_RECESSUS  0.08f

/* a versus b, longitudine d */
interior Locus
_versus (
    Locus a,
    Locus b,
      f32 d)
{
    f32 longa = _longitudo(a, b);

    redde longa > d ? _inter(a, b, d / longa) : a;
}

interior vacuum
_taeniam (
                       Opus* p,
     constans OppidumTaenia* t)
{
    b32 gradus   = t->genus == OPPIDUM_SCALAE;
    f32 limbus   = gradus ? 1.6f : 1.3f;
    s32 materia  = gradus ? COLOR_SCALAE : COLOR_VIA;
    f32 t_via    = 0.0f;
    s32 k;

    per (k = ZEPHYRUM; k + I < t->strata; k++)
    {
        Locus l[IV];
          f32 imum[IV];
          f32 summum[IV];
          s32 i;

        l[ZEPHYRUM] = _locus(_f(t->a_x[k]), _f(t->a_z[k]));
        l[I] = _locus(_f(t->b_x[k]), _f(t->b_z[k]));
        l[II] = _locus(_f(t->b_x[k + I]), _f(t->b_z[k + I]));
        l[III] = _locus(_f(t->a_x[k + I]), _f(t->a_z[k + I]));
        summum[ZEPHYRUM] = _f(t->y[gradus ? k + I : k]);
        summum[I] = summum[ZEPHYRUM];
        summum[II] = _f(t->y[k + I]);
        summum[III] = summum[II];
        per (i = ZEPHYRUM; i < IV; i++)
        {
            imum[i] = summum[i] - limbus;
        }
        {
            /* s trans viam, t secundum eam: medium tritum */
            f32 lata  = _longitudo(l[ZEPHYRUM], l[I]);
            f32 longa = _longitudo(_inter(l[ZEPHYRUM], l[I], 0.5f),
                _inter(l[III], l[II], 0.5f)) / (lata > 0.5f ? lata
                : 0.5f);
            f32 st[IV][II];

            st[ZEPHYRUM][ZEPHYRUM]  = st[III][ZEPHYRUM] = 0.0f;
            st[I][ZEPHYRUM]         = st[II][ZEPHYRUM] = 1.0f;
            st[ZEPHYRUM][I]         = st[I][I] = t_via;
            t_via                   += longa;
            st[II][I]               = st[III][I] = t_via;
            /* latera: gradus omnia habent, via margines solos et fines
             * (iuncturae inter partes eius intus latent) */
            per (i = ZEPHYRUM; i < IV; i++)
            {
                s32 n = (i + I) & III;

                si (   gradus || (i & I)
                    || (i == ZEPHYRUM && k == ZEPHYRUM)
                    || (i == II && k + II == t->strata))
                {
                    /* via: latera paulum intus, ne in plano muri
                     * adiacentis iaceant */
                      f32 pars = gradus ? 0.0f : LATERIS_RECESSUS;
                    Locus e = _versus(l[i], l[(i + III) & III], pars);
                    Locus f = _versus(l[n], l[(n + I) & III], pars);

                    _quadrangulum(p->pictura, materia, _v(e, imum[i]),
                        _v(f, imum[n]), _v(f, summum[n]),
                        _v(e, summum[i]),
                        _v(_inter(l[ZEPHYRUM], l[II], 0.5f),
                        (imum[ZEPHYRUM] + summum[II]) * 0.5f));
                }
            }
            _pavire_textum(p, materia, _v(l[ZEPHYRUM],
                summum[ZEPHYRUM]), _v(l[I], summum[I]), _v(l[II],
                summum[II]), _v(l[III], summum[III]), st);
        }
        _prisma(p->gressus, ZEPHYRUM, l, imum, summum);
    }
}

interior vacuum
_murum (
                      Opus* p,
     constans OppidumMurus* m)
{
    Locus a = _locus(_f(m->x[ZEPHYRUM]), _f(m->z[ZEPHYRUM]));
    Locus b = _locus(_f(m->x[I]), _f(m->z[I]));
    Locus l[IV];
      f32 imum = _f(m->imum[ZEPHYRUM] < m->imum[I] ? m->imum[ZEPHYRUM]
          : m->imum[I]);
    f32 summum  = _f(m->summum[ZEPHYRUM]);
    f32 semi    = _f(m->crassitudo) * 0.5f;

    _trabs_loca(a, b, semi, l);
    _prisma_pavitum(p, COLOR_MOENIA, l, imum, summum);
    _prisma_planum(p->gressus, ZEPHYRUM, l, imum, summum);
    si (m->genus == OPPIDUM_MOENIA)
    {
        _pinnae(p->pictura, a, b, semi * 0.6f, summum, 1.0f);
    }
}

interior vacuum
_arcum (
                      Opus* p,
     constans OppidumArcus* a)
{
         Locus l[IV];
           f32 apex    = _f(a->imum);
           f32 summum  = _f(a->summum);
         Locus intus;
         Locus prior;
         Locus posterior;
           f32 longa;
           f32 semi;
    ArcusForma f;

    _loca_legere(a->x, a->z, l);
    /* frontes ad axem viae normales: via obliqua esse potest */
    prior      = _inter(l[ZEPHYRUM], l[III], 0.5f);
    posterior  = _inter(l[I], l[II], 0.5f);
    longa      = _longitudo(prior, posterior);
    f.m        = prior;
    f.d           = _locus((posterior.z - prior.z) / longa,
        -(posterior.x - prior.x) / longa);
    semi = ((l[ZEPHYRUM].x - l[III].x) * f.d.x + (l[ZEPHYRUM].z
        - l[III].z) * f.d.z) * 0.5f;
    f.radius      = semi - 0.5f;
    f.anulus      = (f32)ANULUS_VIAE;
    f.crassitudo  = longa;
    f.ortus       = _ad_ordinem(apex - f.radius);
    f.summum      = _ad_ordinem(summum);
    si (f.radius > 0.6f && _arcum_cuneatum(p, &f))
    {
        semi         = f.radius + f.anulus;
        l[ZEPHYRUM]  = _locus(prior.x + f.d.x * semi, prior.z + f.d.z
            * semi);
        l[III]       = _locus(prior.x - f.d.x * semi, prior.z - f.d.z
            * semi);
        l[I]         = _locus(posterior.x + f.d.x * semi, posterior.z
            + f.d.z * semi);
        l[II]        = _locus(posterior.x - f.d.x * semi, posterior.z
            - f.d.z * semi);
        _fornicem(p->pictura, COLOR_PARIES + (a->camera ? II : I),
            l[ZEPHYRUM], l[III], _locus(l[I].x - l[ZEPHYRUM].x, l[I].z
                - l[ZEPHYRUM].z), f.ortus, f.ortus + semi, summum);
    }
    alioquin
    {
        p->arcus_simplices++;
        _fornicem(p->pictura, COLOR_PARIES + (a->camera ? II : I),
            l[ZEPHYRUM], l[III], _locus(l[I].x - l[ZEPHYRUM].x, l[I].z
            - l[ZEPHYRUM].z), apex - 1.3f, apex, summum);
    }
    intus = _inter(l[ZEPHYRUM], l[II], 0.5f);
    si (a->camera)
    {
        _tectum(p->pictura, COLOR_TECTUM + I, COLOR_PARIES + II, l,
            summum, 0.8f, OPPIDUM_TECTUM_TRANSVERSUM, 0.35f);
        _foramen(p->pictura, l[ZEPHYRUM], l[III], intus, 0.5f, 0.95f,
            summum - 2.3f, summum - 0.8f);
        _foramen(p->pictura, l[I], l[II], intus, 0.5f, 0.95f, summum
            - 2.3f, summum - 0.8f);
    }
}

interior vacuum
_aream (
                     Opus* p,
     constans OppidumArea* a)
{
    Locus l[IV];
    Locus m[IV];
      f32 y     = _f(a->y);
      f32 imum  = _f(a->imum) - 1.5f;

    _loca_legere(a->x, a->z, l);
    {
        /* latera tria muris infra tecta: summum et latus superius */
        StereometriaVector v[IV];
        StereometriaVector medium = _v(_inter(l[ZEPHYRUM], l[II],
            0.5f), y - 9.0f);
                       f32 st[IV][II];
                       s32 k;

        per (k = ZEPHYRUM; k < IV; k++)
        {
            v[k] = _v(l[k], y);
        }
        _coordinatas_ponere(COLOR_AREA, v[ZEPHYRUM], v[I], v[II],
            v[III], medium, st);
        _pavire_textum(p, COLOR_AREA, v[ZEPHYRUM], v[I], v[II], v[III],
            st);
        _quadrangulum(p->pictura, COLOR_AREA, _v(l[ZEPHYRUM], y - 0.6f),
            _v(l[I], y - 0.6f), v[I], v[ZEPHYRUM], medium);
    }
    _prisma_planum(p->gressus, ZEPHYRUM, l, y - 0.6f, y);
    /* murus retinens cum pluteo ad vallem */
    _trabs_loca(_locus(l[III].x, l[III].z - 0.35f), _locus(l[II].x,
        l[II].z - 0.35f), 0.35f, m);
    _prisma_pavitum(p, COLOR_MOENIA, m, imum, y + 1.2f);
    _prisma_planum(p->gressus, ZEPHYRUM, m, imum, y + 1.2f);
    _trabs_loca(_locus(l[ZEPHYRUM].x + 0.25f, l[ZEPHYRUM].z),
        _locus(l[III].x + 0.25f, l[III].z), 0.25f, m);
    _prisma_pavitum(p, COLOR_MOENIA, m, imum, y + 0.02f);
    _trabs_loca(_locus(l[I].x - 0.25f, l[I].z), _locus(l[II].x - 0.25f,
        l[II].z), 0.25f, m);
    _prisma_pavitum(p, COLOR_MOENIA, m, imum, y + 0.02f);
}

interior vacuum
_cellam (
                      Opus* p,
     constans OppidumCella* c)
{
    Locus l[IV];
      f32 x = _f(c->x);
      f32 z = _f(c->z);
      f32 y = _f(c->y);

    l[ZEPHYRUM]  = _locus(x - 1.9f, z - 3.0f);
    l[I]         = _locus(x + 1.9f, z - 3.0f);
    l[II]        = _locus(x + 1.9f, z + 1.6f);
    l[III]       = _locus(x - 1.9f, z + 1.6f);
    _prisma_planum(p->pictura, COLOR_MOENIA, l, y - 2.0f, y + 4.4f);
    _prisma_planum(p->gressus, ZEPHYRUM, l, y - 2.0f, y + 4.4f);
    _ostium(p->pictura, COLOR_LIGNUM + II, l[III], l[II], _locus(x, z),
        0.5f, 2.2f, y
        - 0.6f, y + 3.3f);
}


/* ==================================================
 * Totum
 * ================================================== */

nomen structura {
    constans Imago* color;      /* NIHIL: planus */
    constans Imago* normales;
    constans Imago* physica;
               f32  vis;
} Fons;

nomen structura {
    s32 fons;
    f32 color[III];
} Tinctura;

interior vacuum
_fontem_ponere (
                      Fons* f,
    constans TexturaGenita* t)
{
    f->color     = &t->color;
    f->normales  = &t->normales;
    f->physica   = &t->physica;
    f->vis       = 1.0f;
}

/* materia texturae cum relevo; -I si deficit */
interior s32
_texturam_ponere (
    StatuaStructor* s,
     constans Fons* f)
{
    s32 m = statua_structor_materia_texturae(s, f->color);

    si (   m < ZEPHYRUM
        || !statua_structor_tabulam_normalium(s, m, f->normales, f->vis)
        || !statua_structor_tabulam_physicam(s, m, f->physica, 1.0f))
    {
        redde -I;
    }
    redde m;
}

/* Materiae ordine COLOR_*. Quisque fons primum additur
 * (sine textura: color planus, ne indices moveantur) et per materiam
 * similem tingitur; fontes ipsi nihil pingunt */
interior b32
_colores (
             StatuaStructor* s,
    constans OppidumMateria* t,
     constans TexturaGenita* rupes)
{
    hic_manens constans Tinctura TINCTURAE[COLORUM] = {
        { FONS_OPUS, { 208.0f, 146.0f, 92.0f } },
        { FONS_OPUS, { 216.0f, 157.0f, 101.0f } },
        { FONS_OPUS, { 224.0f, 169.0f, 111.0f } },
        { FONS_OPUS, { 232.0f, 181.0f, 121.0f } },
        { FONS_OPUS, { 240.0f, 194.0f, 132.0f } },
        { FONS_OPUS, { 248.0f, 206.0f, 144.0f } },
        { FONS_TECTORIUM, { 255.0f, 255.0f, 255.0f } },
        { FONS_TECTORIUM + I, { 255.0f, 255.0f, 255.0f } },
        { FONS_TECTORIUM + II, { 255.0f, 255.0f, 255.0f } },
        { FONS_TEGULAE, { 255.0f, 255.0f, 255.0f } },
        { FONS_TEGULAE, { 238.0f, 224.0f, 214.0f } },
        { FONS_TEGULAE, { 255.0f, 238.0f, 214.0f } },
        { FONS_TEGULAE, { 224.0f, 214.0f, 206.0f } },
        { FONS_TEGULAE, { 246.0f, 246.0f, 232.0f } },
        { FONS_VIA, { 204.0f, 170.0f, 128.0f } },
        { FONS_VIA, { 212.0f, 178.0f, 134.0f } },
        { FONS_MOENIA, { 210.0f, 154.0f, 94.0f } },
        { FONS_NULLUS, { 34.0f, 26.0f, 20.0f } },
        { FONS_NULLUS, { 206.0f, 176.0f, 132.0f } },
        { FONS_RUPES, { 214.0f, 158.0f, 96.0f } },
        { FONS_LIGNUM, { 84.0f, 112.0f, 78.0f } },
        { FONS_LIGNUM, { 116.0f, 138.0f, 142.0f } },
        { FONS_LIGNUM, { 142.0f, 104.0f, 70.0f } },
        { FONS_OPUS, { 196.0f, 164.0f, 124.0f } }
    };
    Fons petitiones[FONTIUM];
     s32 k;

    memset(petitiones, ZEPHYRUM, magnitudo(petitiones));
    si (t)
    {
        per (k = ZEPHYRUM; k < FONS_RUPES; k++)
        {
            petitiones[k].normales  = &t->opus.normales;
            petitiones[k].physica   = &t->opus.physica;
            petitiones[k].vis       = OPERIS_VIS;
        }
        petitiones[FONS_OPUS].color    = &t->opus.color;
        petitiones[FONS_MOENIA].color  = &t->opus.color;
        /* moenia asperiora, via trita */
        petitiones[FONS_MOENIA].vis  = 2.0f;
        petitiones[FONS_VIA].color   = &t->via;
        petitiones[FONS_VIA].vis     = 0.7f;
        per (k = ZEPHYRUM; k < OPPIDUM_TECTORII_COLORES; k++)
        {
            Fons* f = &petitiones[FONS_TECTORIUM + k];

            f->color     = &t->tectorium[k];
            f->normales  = &t->tectorium_normales;
            f->physica   = &t->tectorium_physica;
            f->vis       = OPERIS_VIS;
        }
        _fontem_ponere(&petitiones[FONS_TEGULAE], &t->tegulae);
        _fontem_ponere(&petitiones[FONS_LIGNUM], &t->lignum);
    }
    si (rupes)
    {
        _fontem_ponere(&petitiones[FONS_RUPES], rupes);
    }
    statua_structor_texturas_alienas(s, VERUM);
    per (k = ZEPHYRUM; k < FONTIUM; k++)
    {
        si ((petitiones[k].color ? _texturam_ponere(s, &petitiones[k])
            : statua_structor_materia(s, 200.0f, 200.0f, 200.0f,
            FALSUM)) != k)
        {
            redde FALSUM;
        }
    }
    si (rupes)
    {
        (vacuum)statua_structor_materiam_proicere(s, FONS_RUPES,
            RUPIS_TEGULA);
    }
    per (k = ZEPHYRUM; k < COLORUM; k++)
    {
        constans f32* c  = TINCTURAE[k].color;
        s32 fons         = TINCTURAE[k].fons;
        s32 m    = fons != FONS_NULLUS && petitiones[fons].color
            ? statua_structor_materia_similis(s, fons, c[ZEPHYRUM],
                c[I], c[II])
            : statua_structor_materia(s, c[ZEPHYRUM], c[I], c[II],
                FALSUM);

        si (m != FONTIUM + k)
        {
            redde FALSUM;
        }
        /* oppidum e longinquo quoque videtur */
        (vacuum)statua_structor_materia_ubique(s, m, VERUM);
    }
    redde VERUM;
}

/* pars rei: series et dimidium */
interior Opus*
_opus (
    Opus* opera,
     s32  series,
     s32  x)
{
    redde &opera[II * (series + I) + (x < ZEPHYRUM ? ZEPHYRUM : I)];
}

constans character*
oppidum_statua_coloris_titulus (
    s32 color)
{
    si (color < ZEPHYRUM || color >= COLORUM)
    {
        redde "ground";
    }
    si (color < COLOR_TECTORIUM)
    {
        redde "stone";
    }
    si (color < COLOR_TECTUM)
    {
        redde "plaster";
    }
    si (color < COLOR_VIA)
    {
        redde "roof";
    }
    commutatio (color)
    {
        casus COLOR_VIA:
            redde "lane";
        casus COLOR_SCALAE:
            redde "stairs";
        casus COLOR_MOENIA:
            redde "townwall";
        casus COLOR_FORAMEN:
            redde "opening";
        casus COLOR_LAPIS:
            redde "frame";
        casus COLOR_RUPES:
            redde "rock";
        casus COLOR_AREA:
            redde "square";
        ordinarius:
            redde "wood";
    }
}

Statua*
oppidum_solum_statua (
             Piscina* piscina,
    constans Oppidum* o)
{
    StatuaStructor* s = statua_structor_creare(piscina);
               s32  m = s ? statua_structor_materia(s, 90.0f, 120.0f,
                   70.0f, FALSUM) : -I;
               s32 i;
               s32 k;

    si (m < ZEPHYRUM)
    {
        redde NIHIL;
    }
    per (k = ZEPHYRUM; k + I < OPPIDUM_SOLI_LONGITUDO; k++)
    {
        per (i = ZEPHYRUM; i + I < OPPIDUM_SOLI_LATITUDO; i++)
        {
            StereometriaVector p[IV];
                           s32 x = (i
                               + OPPIDUM_SOLI_SINISTRA) * OPPIDUM_UNITAS;
                           s32 z = (k
                               + OPPIDUM_SOLI_SUMMUM) * OPPIDUM_UNITAS;
                           s32 j;

            si (oppidum_spatium(o, x, z) > IV * OPPIDUM_UNITAS)
            {
                perge;
            }
            per (j = ZEPHYRUM; j < IV; j++)
            {
                s32 a = x + (j == I
                    || j == II ? OPPIDUM_UNITAS : ZEPHYRUM);
                s32 b = z + (j > I ? OPPIDUM_UNITAS : ZEPHYRUM);

                p[j] = stereometria_vector((f32)a / (f32)OPPIDUM_UNITAS,
                    (f32)oppidum_solum(o, a, b) / (f32)OPPIDUM_UNITAS,
                    (f32)b
                    / (f32)OPPIDUM_UNITAS);
            }
            per (j = I; j < III; j++)
            {
                (vacuum)statua_structor_triangulum(s, m, p[ZEPHYRUM],
                    p[j], p[j + I], stereometria_vector((f32)x
                        / (f32)OPPIDUM_UNITAS, -1.0e4f,
                    (f32)z / (f32)OPPIDUM_UNITAS), NIHIL);
            }
        }
    }
    redde statua_structor_finire(s);
}

/* an res loco cedat quem alius modulus occupavit (Oppidum.occupata):
 * puteus alienus, aut quod ante partem occupatam faciei staret */
interior b32
_res_cedit (
       constans Oppidum* o,
    constans OppidumRes* e)
{
    s32 k;

    per (k = ZEPHYRUM; k < o->occupatorum; k++)
    {
         constans OppidumOccupatum* q = &o->occupata[k];
        constans OppidumAedificium* a;
                               f32  a_x;
                               f32  a_z;
                               f32  d_x;
                               f32  d_z;
                               f32  l;
                               f32  t;
                               f32  d;

        si (q->aedificium < ZEPHYRUM)
        {
            si (e->genus == OPPIDUM_RES_PUTEUS)
            {
                redde VERUM;
            }
            perge;
        }
        si (e->genus == OPPIDUM_RES_LINTEA || q->superior)
        {
            perge;
        }
        a    = &o->aedificia[q->aedificium];
        a_x  = _f(a->x[III]);
        a_z  = _f(a->z[III]);
        d_x  = _f(a->x[II]) - a_x;
        d_z  = _f(a->z[II]) - a_z;
        l    = (f32)sqrt((f64)(d_x * d_x + d_z * d_z));
        t    = ((_f(e->x) - a_x) * d_x + (_f(e->z) - a_z) * d_z) / l;
        d    = ((_f(e->x) - a_x) * d_z - (_f(e->z) - a_z) * d_x) / l;
        si (   fabs((f64)d) < (f64)(_f(q->profunditas) + _f(e->radius))
            && fabs((f64)(_f(e->y) - _f(a->limen_inferum))) < 2.0
            && t + _f(e->semi) > _f(q->t0)
            && t - _f(e->semi) < _f(q->t1))
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* res minores: partes duae (sinistra, dextra) post opera; FALSUM si
 * memoria deficit */
interior b32
_supellectilem_addere (
             Piscina* piscina,
    constans Oppidum* o,
         OppidumPars* partes,
                 i32* numerus)
{
        OppidumRete* rete = oppidum_rete_nudum_struere(piscina, o);
    OppidumSupellex* t = oppidum_supellectilem_struere(piscina, o,
        rete);
    s32 latus;
    s32 k;

    si (!t)
    {
        redde FALSUM;
    }
    per (latus = ZEPHYRUM; latus < II; latus++)
    {
        StatuaStructor* pictura  = statua_structor_creare(piscina);
        StatuaStructor* gressus  = statua_structor_creare(piscina);
           OppidumPars* p        = &partes[*numerus];
                   s32  materia              = pictura
                       ? oppidum_supellectilis_colores(pictura) : -I;

        si (   materia < ZEPHYRUM || !gressus
            || statua_structor_materia(gressus, 200.0f, 200.0f, 200.0f,
                   FALSUM) != ZEPHYRUM)
        {
            redde FALSUM;
        }
        per (k = ZEPHYRUM; k < t->rerum; k++)
        {
            si (   (t->res[k].x >= ZEPHYRUM) == latus
                && !_res_cedit(o, &t->res[k]))
            {
                oppidum_rem_pingere(pictura, materia, gressus,
                    &t->res[k]);
            }
        }
        p->triangula        = statua_structor_triangula(pictura);
        p->arcus_simplices  = ZEPHYRUM;
        si (p->triangula == ZEPHYRUM)
        {
            perge;
        }
        p->pictura = statua_structor_finire(pictura);
        p->gressus = statua_structor_finire(gressus);
        si (!p->pictura)
        {
            redde FALSUM;
        }
        (*numerus)++;
    }
    redde VERUM;
}

i32
oppidum_statuas_struere (
                    Piscina* piscina,
           constans Oppidum* o,
    constans OppidumMateria* materia,
     constans TexturaGenita* rupes,
                        i32  gradus,
                OppidumPars* partes)
{
         Opus opera[II * (OPPIDUM_VIARUM_MAXIMUM + II)];
    Pavimenta pavimenta;
          i32 numerus = ZEPHYRUM;
          s32 n;
          s32 k;

    si (!piscina || !o || !partes)
    {
        redde ZEPHYRUM;
    }
    pavimenta.tabula = (Pavimentum*)piscina_allocare(piscina,
        PAVIMENTORUM_MAXIMUM * magnitudo(Pavimentum));
    pavimenta.numerus  = ZEPHYRUM;
    pavimenta.plena    = FALSUM;
    si (!pavimenta.tabula)
    {
        redde ZEPHYRUM;
    }
    n = II * (o->praecepta.viae + II);
    per (k = ZEPHYRUM; k < n; k++)
    {
        opera[k].pictura = statua_structor_creare(piscina);
        opera[k].gressus = statua_structor_creare(piscina);
        si (!opera[k].pictura || !opera[k].gressus)
        {
            redde ZEPHYRUM;
        }
        si (   !_colores(opera[k].pictura, materia, rupes)
            || !_colores(opera[k].gressus, NIHIL, NIHIL))
        {
            redde ZEPHYRUM;
        }
        opera[k].oppidum          = o;
        opera[k].piscina          = piscina;
        opera[k].materia          = materia;
        opera[k].cunei            = NIHIL;
        opera[k].pavimenta        = &pavimenta;
        opera[k].arcus_simplices  = ZEPHYRUM;
    }
    per (k = ZEPHYRUM; k < o->aedificiorum; k++)
    {
        constans OppidumAedificium* a = &o->aedificia[k];
        Opus* p = _opus(opera, a->series, (a->x[ZEPHYRUM] + a->x[II])
            / II);

        si (a->gradus > gradus)
        {
            perge;
        }
        commutatio (a->genus)
        {
            casus OPPIDUM_DOMUS:
                _domum(p, a);
                frange;
            casus OPPIDUM_ECCLESIA:
                _ecclesiam(p, a);
                frange;
            casus OPPIDUM_SACELLUM:
                _sacellum(p, a);
                frange;
            casus OPPIDUM_PORTA:
                _portam(p, a);
                frange;
            ordinarius:
                _turrim(p, a, a->genus == OPPIDUM_TURRIS);
                frange;
        }
    }
    per (k = ZEPHYRUM; k < o->taeniarum; k++)
    {
        constans OppidumTaenia* t = &o->taeniae[k];

        si (t->gradus <= gradus && t->puncta > I)
        {
            _taeniam(_opus(opera, t->series, t->a_x[t->puncta / II]),
                t);
        }
    }
    per (k = ZEPHYRUM; k < o->murorum; k++)
    {
        si (o->muri[k].gradus <= gradus)
        {
            _murum(_opus(opera, -I, o->muri[k].x[ZEPHYRUM]),
                &o->muri[k]);
        }
    }
    per (k = ZEPHYRUM; k < o->arcuum; k++)
    {
        si (o->arcus[k].gradus <= gradus)
        {
            _arcum(_opus(opera, -I, o->arcus[k].x[ZEPHYRUM]),
                &o->arcus[k]);
        }
    }
    si (o->area.adest && gradus >= OPPIDUM_GRADUS_SUPERIOR)
    {
        _aream(_opus(opera, o->praecepta.viae / II,
            o->area.x[ZEPHYRUM]), &o->area);
    }
    per (k = ZEPHYRUM; k < o->cellarum; k++)
    {
        si (gradus >= OPPIDUM_GRADUS_MOENIA)
        {
            _cellam(_opus(opera, o->praecepta.viae, o->cellae[k].x),
                &o->cellae[k]);
        }
    }
    si (!_pavimenta_finire(piscina, &pavimenta))
    {
        redde ZEPHYRUM;
    }
    per (k = ZEPHYRUM; k < n; k++)
    {
        i32 t = statua_structor_triangula(opera[k].pictura);

        si (t == ZEPHYRUM)
        {
            perge;
        }
        partes[numerus].triangula        = t;
        partes[numerus].arcus_simplices  = opera[k].arcus_simplices;
        partes[numerus].pictura    = statua_structor_finire(
            opera[k].pictura);
        partes[numerus].gressus    = statua_structor_finire(
            opera[k].gressus);
        si (!partes[numerus].pictura)
        {
            redde ZEPHYRUM;
        }
        numerus++;
    }
    si (   gradus >= OPPIDUM_GRADUS_SUBURBIUM
        && !_supellectilem_addere(piscina, o, partes, &numerus))
    {
        redde ZEPHYRUM;
    }
    redde numerus;
}
