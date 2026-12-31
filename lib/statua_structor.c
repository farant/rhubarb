/* statua_structor.c - statuam ex triangulis struere: vide
 * statua_structor.h */
#include "statua_structor.h"
#include "sors.h"
#include <math.h>
#include <string.h>

#define CAPACITAS_INITIALIS CCLVI
#define DUO_PI              6.2831853f

nomen structura {
    s32 materia;
    f32 positiones[IX];
    f32 coordinatae[VI];
    f32 normalis[III];
} Triangulum;

structura StatuaStructor {
          Piscina* piscina;
       Triangulum* triangula;
              i32  numerus;
              i32  capacitas;
    StatuaMateria  materiae[STATUA_STRUCTOR_MATERIAE_MAXIMAE];
            Imago  texturae[STATUA_STRUCTOR_MATERIAE_MAXIMAE * III];
              i32  materiarum;
              i32  texturarum;
              b32  alienae;    /* imagines non transcribuntur */
};

StatuaStructor*
statua_structor_creare (
    Piscina* piscina)
{
    StatuaStructor* s;

    si (!piscina)
    {
        redde NIHIL;
    }
    s = (StatuaStructor*)piscina_allocare(piscina,
        magnitudo(StatuaStructor));
    si (!s)
    {
        redde NIHIL;
    }
    memset(s, ZEPHYRUM, magnitudo(*s));
    s->piscina = piscina;
    redde s;
}

/* sRGB 0 .. 255 in lineare 0 .. 1 (circa) */
interior f32
_lineare (
    f32 v)
{
    si (v < 0.0f)
    {
        v = 0.0f;
    }
    si (v > 255.0f)
    {
        v = 255.0f;
    }
    redde (f32)pow((f64)(v / 255.0f), 2.2);
}

interior StatuaMateria*
_materiam_novam (
    StatuaStructor* s)
{
    StatuaMateria* m;

    si (!s || s->materiarum >= STATUA_STRUCTOR_MATERIAE_MAXIMAE)
    {
        redde NIHIL;
    }
    m = &s->materiae[s->materiarum];
    memset(m, ZEPHYRUM, magnitudo(*m));
    m->textura          = -I;
    m->limen_alpha      = -1.0f;
    m->color[ZEPHYRUM]  = 1.0f;
    m->color[I]         = 1.0f;
    m->color[II]        = 1.0f;
    m->color[III]       = 1.0f;
    redde m;
}

s32
statua_structor_materia (
    StatuaStructor* s,
               f32  rubrum,
               f32  viride,
               f32  caeruleum,
               b32  bilateralis)
{
    StatuaMateria* m = _materiam_novam(s);

    si (!m)
    {
        redde -I;
    }
    m->color[ZEPHYRUM]  = _lineare(rubrum);
    m->color[I]         = _lineare(viride);
    m->color[II]        = _lineare(caeruleum);
    m->bilateralis      = bilateralis;
    m->nivalis          = VERUM;
    redde (s32)s->materiarum++;
}

s32
statua_structor_materia_texturae (
    StatuaStructor* s,
    constans Imago* imago)
{
     StatuaMateria* m;
    memoriae_index  octeti;
                i8* pixela;

    si (   !s || !imago || !imago->pixela || imago->latitudo < I
        || imago->altitudo < I
        || s->materiarum >= STATUA_STRUCTOR_MATERIAE_MAXIMAE)
    {
        redde -I;
    }
    si (s->alienae)
    {
        pixela = imago->pixela;
    }
    alioquin
    {
        octeti = (memoriae_index)imago->latitudo * imago->altitudo
            * IV;
        pixela = (i8*)piscina_allocare(s->piscina, octeti);
        si (!pixela)
        {
            redde -I;
        }
        memcpy(pixela, imago->pixela, octeti);
    }
    m                                    = _materiam_novam(s);
    s->texturae[s->texturarum].pixela    = pixela;
    s->texturae[s->texturarum].latitudo  = imago->latitudo;
    s->texturae[s->texturarum].altitudo  = imago->altitudo;
    m->textura                           = (s32)s->texturarum++;
    m->repetit_s                         = VERUM;
    m->repetit_t                         = VERUM;
    m->nivalis                           = VERUM;
    redde (s32)s->materiarum++;
}

vacuum
statua_structor_texturas_alienas (
    StatuaStructor* s,
               b32  alienae)
{
    si (s)
    {
        s->alienae = alienae;
    }
}

s32
statua_structor_materia_similis (
    StatuaStructor* s,
               s32  materia,
               f32  rubrum,
               f32  viride,
               f32  caeruleum)
{
    StatuaMateria* m;

    si (   !s || materia < ZEPHYRUM || materia >= (s32)s->materiarum
        || s->materiarum >= STATUA_STRUCTOR_MATERIAE_MAXIMAE)
    {
        redde -I;
    }
    m                   = &s->materiae[s->materiarum];
    *m                  = s->materiae[materia];
    m->color[ZEPHYRUM]  = _lineare(rubrum);
    m->color[I]         = _lineare(viride);
    m->color[II]        = _lineare(caeruleum);
    redde (s32)s->materiarum++;
}

/* imaginem in texturas structoris copiare: index, aut -I */
interior s32
_tabulam_addere (
    StatuaStructor* s,
               s32  materia,
    constans Imago* imago)
{
    memoriae_index  octeti;
                i8* pixela;

    si (   !s || materia < ZEPHYRUM || materia >= (s32)s->materiarum
        || !imago || !imago->pixela || imago->latitudo < I
        || imago->altitudo < I
        || s->texturarum >= STATUA_STRUCTOR_MATERIAE_MAXIMAE * III)
    {
        redde -I;
    }
    si (s->alienae)
    {
        pixela = imago->pixela;
    }
    alioquin
    {
        octeti = (memoriae_index)imago->latitudo * imago->altitudo
            * IV;
        pixela = (i8*)piscina_allocare(s->piscina, octeti);
        si (!pixela)
        {
            redde -I;
        }
        memcpy(pixela, imago->pixela, octeti);
    }
    s->texturae[s->texturarum].pixela    = pixela;
    s->texturae[s->texturarum].latitudo  = imago->latitudo;
    s->texturae[s->texturarum].altitudo  = imago->altitudo;
    si (   s->materiae[materia].textura < ZEPHYRUM
        && !s->materiae[materia].tabula_normalium
        && !s->materiae[materia].tabula_physica)
    {
        s->materiae[materia].repetit_s = VERUM;
        s->materiae[materia].repetit_t = VERUM;
    }
    redde (s32)s->texturarum++;
}

b32
statua_structor_tabulam_normalium (
    StatuaStructor* s,
               s32  materia,
    constans Imago* imago,
               f32  vis)
{
    s32 locus = _tabulam_addere(s, materia, imago);

    si (locus < ZEPHYRUM)
    {
        redde FALSUM;
    }
    s->materiae[materia].tabula_normalium  = (i32)locus + I;
    s->materiae[materia].vis_normalium     = vis;
    redde VERUM;
}

b32
statua_structor_tabulam_physicam (
    StatuaStructor* s,
               s32  materia,
    constans Imago* imago,
               f32  obscuratio)
{
    s32 locus = _tabulam_addere(s, materia, imago);

    si (locus < ZEPHYRUM)
    {
        redde FALSUM;
    }
    s->materiae[materia].tabula_physica  = (i32)locus + I;
    s->materiae[materia].obscuratio        = obscuratio < 0.0f ? 0.0f
        : (obscuratio > 1.0f ? 1.0f : obscuratio);
    redde VERUM;
}

b32
statua_structor_materiam_polire (
    StatuaStructor* s,
               s32  materia,
               f32  nitor,
               f32  metallum)
{
    si (!s || materia < ZEPHYRUM || materia >= (s32)s->materiarum)
    {
        redde FALSUM;
    }
    s->materiae[materia].nitor = nitor < 0.0f ? 0.0f
        : (nitor > 1.0f ? 1.0f : nitor);
    s->materiae[materia].metallum = metallum < 0.0f ? 0.0f
        : (metallum > 1.0f ? 1.0f : metallum);
    redde VERUM;
}

b32
statua_structor_materiam_proicere (
    StatuaStructor* s,
               s32  materia,
               f32  tegula)
{
    si (   !s || materia < ZEPHYRUM || materia >= (s32)s->materiarum
        || !(tegula > 0.0f) || tegula > 1.0e9f)
    {
        redde FALSUM;
    }
    s->materiae[materia].proiecta    = tegula;
    s->materiae[materia].repetit_s   = VERUM;
    s->materiae[materia].repetit_t   = VERUM;
    s->materiae[materia].speculat_s  = FALSUM;
    s->materiae[materia].speculat_t  = FALSUM;
    redde VERUM;
}

b32
statua_structor_materiam_miscere (
    StatuaStructor* s,
               s32  materia,
               f32  ratio)
{
    si (   !s || materia < ZEPHYRUM || materia >= (s32)s->materiarum
        || !(s->materiae[materia].proiecta > 0.0f)
        || !(ratio > 1.0f) || ratio > 1000.0f)
    {
        redde FALSUM;
    }
    s->materiae[materia].mixtio = ratio;
    redde VERUM;
}

b32
statua_structor_materia_nivalis (
    StatuaStructor* s,
               s32  materia,
               b32  nivalis)
{
    si (!s || materia < ZEPHYRUM || materia >= (s32)s->materiarum)
    {
        redde FALSUM;
    }
    s->materiae[materia].nivalis = nivalis ? VERUM : FALSUM;
    redde VERUM;
}

b32
statua_structor_materia_procul_lenis (
    StatuaStructor* s,
               s32  materia,
               b32  lenis)
{
    si (!s || materia < ZEPHYRUM || materia >= (s32)s->materiarum)
    {
        redde FALSUM;
    }
    s->materiae[materia].procul_lenis = lenis ? VERUM : FALSUM;
    redde VERUM;
}

b32
statua_structor_materia_parva (
    StatuaStructor* s,
               s32  materia,
               b32  parva)
{
    si (!s || materia < ZEPHYRUM || materia >= (s32)s->materiarum)
    {
        redde FALSUM;
    }
    s->materiae[materia].parva = parva ? VERUM : FALSUM;
    redde VERUM;
}

b32
statua_structor_materia_cedens (
    StatuaStructor* s,
               s32  materia,
               b32  cedens)
{
    si (!s || materia < ZEPHYRUM || materia >= (s32)s->materiarum)
    {
        redde FALSUM;
    }
    s->materiae[materia].cedens = cedens ? VERUM : FALSUM;
    redde VERUM;
}

b32
statua_structor_materia_ubique (
    StatuaStructor* s,
               s32  materia,
               b32  ubique)
{
    si (!s || materia < ZEPHYRUM || materia >= (s32)s->materiarum)
    {
        redde FALSUM;
    }
    s->materiae[materia].ubique = ubique ? VERUM : FALSUM;
    redde VERUM;
}

b32
statua_structor_materia_fluens (
    StatuaStructor* s,
               s32  materia,
               b32  fluens)
{
    si (!s || materia < ZEPHYRUM || materia >= (s32)s->materiarum)
    {
        redde FALSUM;
    }
    s->materiae[materia].fluens = fluens ? VERUM : FALSUM;
    redde VERUM;
}

b32
statua_structor_materiam_ventilare (
    StatuaStructor* s,
               s32  materia,
               f32  ventosa,
               f32  tremula)
{
    si (!s || materia < ZEPHYRUM || materia >= (s32)s->materiarum)
    {
        redde FALSUM;
    }
    s->materiae[materia].ventosa = ventosa > 0.0f ? ventosa : 0.0f;
    s->materiae[materia].tremula = tremula > 0.0f ? tremula : 0.0f;
    redde VERUM;
}

b32
statua_structor_materiae_tempestatem (
    StatuaStructor* s,
               s32  materia,
               f32  vis)
{
    si (   !s || materia < ZEPHYRUM || materia >= (s32)s->materiarum
        || !(s->materiae[materia].proiecta > 0.0f)
        || !(vis > 0.0f) || vis > 1.0f)
    {
        redde FALSUM;
    }
    s->materiae[materia].tempestas = vis;
    redde VERUM;
}

interior b32
_locum_parare (
    StatuaStructor* s)
{
    Triangulum* nova;
           i32  capacitas;

    si (s->numerus < s->capacitas)
    {
        redde VERUM;
    }
    capacitas  = s->capacitas > ZEPHYRUM ? s->capacitas * II
        : CAPACITAS_INITIALIS;
    nova       = (Triangulum*)piscina_allocare(s->piscina,
        (memoriae_index)capacitas * magnitudo(Triangulum));
    si (!nova)
    {
        redde FALSUM;
    }
    si (s->numerus > ZEPHYRUM)
    {
        memcpy(nova, s->triangula,
            (memoriae_index)s->numerus * magnitudo(Triangulum));
    }
    s->triangula = nova;
    s->capacitas = capacitas;
    redde VERUM;
}

vacuum
statua_structor_triangulum (
        StatuaStructor* s,
                   s32  materia,
    StereometriaVector  a,
    StereometriaVector  b,
    StereometriaVector  c,
    StereometriaVector  intus,
          constans f32* coordinatae)
{
    Triangulum* t;
           f32  nx;
           f32  ny;
           f32  n_z;
           f32  l;
           b32  inversum;

    si (!s || materia < ZEPHYRUM || materia >= (s32)s->materiarum)
    {
        redde;
    }
    nx   = (b.y - a.y) * (c.z - a.z) - (b.z - a.z) * (c.y - a.y);
    ny   = (b.z - a.z) * (c.x - a.x) - (b.x - a.x) * (c.z - a.z);
    n_z  = (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
    l    = (f32)sqrt((f64)(nx * nx + ny * ny + n_z * n_z));
    si (l < 1.0e-9f || !_locum_parare(s))
    {
        redde;
    }
    inversum = nx * (a.x - intus.x) + ny * (a.y - intus.y)
        + n_z * (a.z - intus.z) < 0.0f;
    si (inversum)
    {
        StereometriaVector q = b;

        b = c;
        c = q;
        l = -l;
    }
    t                        = &s->triangula[s->numerus++];
    t->materia               = materia;
    t->positiones[ZEPHYRUM]  = a.x;
    t->positiones[I]         = a.y;
    t->positiones[II]        = a.z;
    t->positiones[III]       = b.x;
    t->positiones[IV]        = b.y;
    t->positiones[V]         = b.z;
    t->positiones[VI]        = c.x;
    t->positiones[VII]       = c.y;
    t->positiones[VIII]      = c.z;
    t->normalis[ZEPHYRUM]    = nx / l;
    t->normalis[I]           = ny / l;
    t->normalis[II]          = n_z / l;
    si (coordinatae)
    {
        t->coordinatae[ZEPHYRUM]  = coordinatae[ZEPHYRUM];
        t->coordinatae[I]         = coordinatae[I];
        t->coordinatae[II]        = coordinatae[inversum ? IV : II];
        t->coordinatae[III]       = coordinatae[inversum ? V : III];
        t->coordinatae[IV]        = coordinatae[inversum ? II : IV];
        t->coordinatae[V]         = coordinatae[inversum ? III : V];
    }
    alioquin
    {
        i32 k;

        per (k = ZEPHYRUM; k < VI; k++)
        {
            t->coordinatae[k] = 0.5f;
        }
    }
}

/* duo vectores unitatis ad axem et inter se perpendiculares */
interior vacuum
_basis (
    StereometriaVector  axis,
    StereometriaVector* u,
    StereometriaVector* v)
{
    StereometriaVector auxilium = stereometria_vector(0.0f, 1.0f, 0.0f);

    si (axis.y > 0.9f || axis.y < -0.9f)
    {
        auxilium = stereometria_vector(1.0f, 0.0f, 0.0f);
    }
    *u = stereometria_normalizare(stereometria_crux(axis, auxilium));
    *v = stereometria_crux(axis, *u);
}

interior StereometriaVector
_in_circulo (
    StereometriaVector centrum,
    StereometriaVector u,
    StereometriaVector v,
                   f32 radius,
                   f32 angulus)
{
    f32 c = radius * (f32)cos((f64)angulus);
    f32 d = radius * (f32)sin((f64)angulus);

    redde stereometria_vector(centrum.x + u.x * c + v.x * d,
        centrum.y + u.y * c + v.y * d, centrum.z + u.z * c + v.z * d);
}

vacuum
statua_structor_tubus (
        StatuaStructor* s,
                   s32  materia,
    StereometriaVector  a,
                   f32  radius_a,
    StereometriaVector  b,
                   f32  radius_b,
                   i32  latera,
                   f32  t_a,
                   f32  t_b,
                   b32  clausus)
{
    StereometriaVector axis = stereometria_subtrahere(b, a);
    StereometriaVector medium;
    StereometriaVector u;
    StereometriaVector v;
                   f32 longitudo = stereometria_longitudo(axis);
                   i32 k;

    si (   !s || longitudo < 1.0e-6f || latera < III || latera > XXXII
        || radius_a < 0.0f || radius_b < 0.0f
        || (radius_a <= 0.0f && radius_b <= 0.0f))
    {
        redde;
    }
    axis    = stereometria_scalare(axis, 1.0f / longitudo);
    medium  = stereometria_miscere(a, b, 0.5f);
    _basis(axis, &u, &v);
    per (k = ZEPHYRUM; k < latera; k++)
    {
                       f32 s0 = (f32)k / (f32)latera;
                       f32 s1 = (f32)(k + I) / (f32)latera;
        StereometriaVector a0  = _in_circulo(a, u, v, radius_a,
            s0 * DUO_PI);
        StereometriaVector a1  = _in_circulo(a, u, v, radius_a,
            s1 * DUO_PI);
        StereometriaVector b0  = _in_circulo(b, u, v, radius_b,
            s0 * DUO_PI);
        StereometriaVector b1  = _in_circulo(b, u, v, radius_b,
            s1 * DUO_PI);
                       f32 coordinatae[VI];

        coordinatae[ZEPHYRUM]  = s0;
        coordinatae[I]         = t_a;
        coordinatae[II]        = s1;
        coordinatae[III]       = t_a;
        coordinatae[IV]        = s1;
        coordinatae[V]         = t_b;
        statua_structor_triangulum(s, materia, a0, a1, b1, medium,
            coordinatae);
        coordinatae[II]   = s1;
        coordinatae[III]  = t_b;
        coordinatae[IV]   = s0;
        coordinatae[V]    = t_b;
        statua_structor_triangulum(s, materia, a0, b1, b0, medium,
            coordinatae);
        si (clausus && radius_b > 0.0f)
        {
            coordinatae[ZEPHYRUM]  = 0.5f;
            coordinatae[I]         = t_b;
            coordinatae[II]        = s0;
            coordinatae[III]       = t_b;
            coordinatae[IV]        = s1;
            coordinatae[V]         = t_b;
            statua_structor_triangulum(s, materia, b, b0, b1, medium,
                coordinatae);
        }
    }
}

vacuum
statua_structor_gleba (
        StatuaStructor* s,
                   s32  materia,
    StereometriaVector  centrum,
    StereometriaVector  radii,
                   f32  asperitas,
                   i32  semen)
{
    /* icosaedron: vertices (0, +-1, +-phi) et permutationes */
    hic_manens constans f32 VERTICES[XII][III] = {
        { -1.0f, 1.618034f, 0.0f },  { 1.0f, 1.618034f, 0.0f },
        { -1.0f, -1.618034f, 0.0f }, { 1.0f, -1.618034f, 0.0f },
        { 0.0f, -1.0f, 1.618034f },  { 0.0f, 1.0f, 1.618034f },
        { 0.0f, -1.0f, -1.618034f }, { 0.0f, 1.0f, -1.618034f },
        { 1.618034f, 0.0f, -1.0f },  { 1.618034f, 0.0f, 1.0f },
        { -1.618034f, 0.0f, -1.0f }, { -1.618034f, 0.0f, 1.0f }
    };
    hic_manens constans i8 FACIES[XX][III] = {
        { 0, 11, 5 }, { 0, 5, 1 },  { 0, 1, 7 },   { 0, 7, 10 },
        { 0, 10, 11 }, { 1, 5, 9 }, { 5, 11, 4 },  { 11, 10, 2 },
        { 10, 7, 6 }, { 7, 1, 8 },  { 3, 9, 4 },   { 3, 4, 2 },
        { 3, 2, 6 },  { 3, 6, 8 },  { 3, 8, 9 },   { 4, 9, 5 },
        { 2, 4, 11 }, { 6, 2, 10 }, { 8, 6, 7 },   { 9, 8, 1 }
    };
    StereometriaVector p[XII];
                  Sors sors;
                   i32 k;

    si (   !s || !(radii.x > 0.0f) || !(radii.y > 0.0f)
        || !(radii.z > 0.0f))
    {
        redde;
    }
    si (asperitas < 0.0f)
    {
        asperitas = 0.0f;
    }
    si (asperitas > 1.0f)
    {
        asperitas = 1.0f;
    }
    sors_seminare(&sors, (i64)semen, (i64)VII);
    per (k = ZEPHYRUM; k < XII; k++)
    {
        /* longitudo verticis icosaedri: sqrt(1 + phi^2) */
        f32 m = (1.0f + asperitas * (sors_f32(&sors) - 0.5f))
            / 1.9021130f;

        p[k] = stereometria_vector(
            centrum.x + VERTICES[k][ZEPHYRUM] * m * radii.x,
            centrum.y + VERTICES[k][I] * m * radii.y,
            centrum.z + VERTICES[k][II] * m * radii.z);
    }
    per (k = ZEPHYRUM; k < XX; k++)
    {
        statua_structor_triangulum(s, materia, p[FACIES[k][ZEPHYRUM]],
            p[FACIES[k][I]], p[FACIES[k][II]], centrum, NIHIL);
    }
}

vacuum
statua_structor_capsa (
        StatuaStructor* s,
                   s32  materia,
    StereometriaVector  imum,
    StereometriaVector  mensura)
{
    hic_manens constans i8 FACIES[VI][IV] = {
        { 0, 1, 3, 2 }, { 4, 5, 7, 6 }, { 0, 1, 5, 4 }, { 2, 3, 7, 6 },
        { 0, 2, 6, 4 }, { 1, 3, 7, 5 }
    };
    StereometriaVector p[VIII];
    StereometriaVector medium = stereometria_vector(imum.x,
        imum.y + mensura.y * 0.5f, imum.z);
                   i32 k;

    si (!s)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < VIII; k++)
    {
        p[k] = stereometria_vector(
            imum.x + (k & I ? 0.5f : -0.5f) * mensura.x,
            imum.y + (k & II ? mensura.y : 0.0f),
            imum.z + (k & IV ? 0.5f : -0.5f) * mensura.z);
    }
    per (k = ZEPHYRUM; k < VI; k++)
    {
        constans i8* f = FACIES[k];

        statua_structor_triangulum(s, materia, p[f[ZEPHYRUM]], p[f[I]],
            p[f[II]], medium, NIHIL);
        statua_structor_triangulum(s, materia, p[f[ZEPHYRUM]],
            p[f[II]], p[f[III]], medium, NIHIL);
    }
}

i32
statua_structor_triangula (
    constans StatuaStructor* s)
{
    redde s ? s->numerus : ZEPHYRUM;
}

Statua*
statua_structor_finire (
    StatuaStructor* s)
{
         Statua* statua;
    StatuaNodus* nodus;
            i32  vertices;
            i32  cursor = ZEPHYRUM;
            i32  partes = ZEPHYRUM;
            i32  m;
            i32  k;

    si (!s || s->numerus == ZEPHYRUM)
    {
        redde NIHIL;
    }
    vertices  = s->numerus * III;
    statua    = (Statua*)piscina_allocare(s->piscina,
        magnitudo(Statua));
    si (!statua)
    {
        redde NIHIL;
    }
    memset(statua, ZEPHYRUM, magnitudo(*statua));
    statua->verticum  = vertices;
    statua->indicum   = vertices;
    statua->positiones   = (f32*)piscina_allocare(s->piscina,
        (memoriae_index)vertices * III * magnitudo(f32));
    statua->normales     = (f32*)piscina_allocare(s->piscina,
        (memoriae_index)vertices * III * magnitudo(f32));
    statua->coordinatae  = (f32*)piscina_allocare(s->piscina,
        (memoriae_index)vertices * II * magnitudo(f32));
    statua->indices      = (i32*)piscina_allocare(s->piscina,
        (memoriae_index)vertices * magnitudo(i32));
    statua->nodi         = (StatuaNodus*)piscina_allocare(s->piscina,
        magnitudo(StatuaNodus));
    statua->retia        = (StatuaRete*)piscina_allocare(s->piscina,
        magnitudo(StatuaRete));
    statua->partes       = (StatuaPars*)piscina_allocare(s->piscina,
        (memoriae_index)s->materiarum * magnitudo(StatuaPars));
    statua->materiae     = (StatuaMateria*)piscina_allocare(s->piscina,
        (memoriae_index)s->materiarum * magnitudo(StatuaMateria));
    statua->texturae     = (Imago*)piscina_allocare(s->piscina,
        (memoriae_index)(s->texturarum + I) * magnitudo(Imago));
    si (   !statua->positiones || !statua->normales
        || !statua->coordinatae || !statua->indices || !statua->nodi
        || !statua->retia || !statua->partes || !statua->materiae
        || !statua->texturae)
    {
        redde NIHIL;
    }
    statua->materiarum = s->materiarum;
    statua->texturarum = s->texturarum;
    memcpy(statua->materiae, s->materiae,
        (memoriae_index)s->materiarum * magnitudo(StatuaMateria));
    si (s->texturarum > ZEPHYRUM)
    {
        memcpy(statua->texturae, s->texturae,
            (memoriae_index)s->texturarum * magnitudo(Imago));
    }

    /* triangula ordine materiarum: pars una per materiam adhibitam */
    per (m = ZEPHYRUM; m < s->materiarum; m++)
    {
        i32 initium = cursor;

        per (k = ZEPHYRUM; k < s->numerus; k++)
        {
            constans Triangulum* t = &s->triangula[k];
                            i32  v;

            si (t->materia != (s32)m)
            {
                perge;
            }
            per (v = ZEPHYRUM; v < III; v++)
            {
                memoriae_index q = (memoriae_index)cursor;

                statua->positiones[q * III]
                    = t->positiones[v * III];
                statua->positiones[q * III + I]
                    = t->positiones[v * III + I];
                statua->positiones[q * III + II]
                    = t->positiones[v * III + II];
                statua->normales[q * III] = t->normalis[ZEPHYRUM];
                statua->normales[q * III + I] = t->normalis[I];
                statua->normales[q * III + II] = t->normalis[II];
                statua->coordinatae[q * II] = t->coordinatae[v * II];
                statua->coordinatae[q * II + I] = t->coordinatae[v * II
                    + I];
                statua->indices[q] = cursor;
                cursor++;
            }
        }
        si (cursor > initium)
        {
            statua->partes[partes].index_primus  = initium;
            statua->partes[partes].indicum       = cursor - initium;
            statua->partes[partes].materia       = (s32)m;
            partes++;
        }
    }
    statua->partium                     = partes;
    statua->retium                      = I;
    statua->retia[ZEPHYRUM].pars_prima  = ZEPHYRUM;
    statua->retia[ZEPHYRUM].partium     = partes;
    statua->nodorum                     = I;
    nodus                               = &statua->nodi[ZEPHYRUM];
    memset(nodus, ZEPHYRUM, magnitudo(*nodus));
    nodus->parens           = -I;
    nodus->rete             = ZEPHYRUM;
    nodus->rotatio.w        = 1.0f;
    nodus->scala.x          = 1.0f;
    nodus->scala.y          = 1.0f;
    nodus->scala.z          = 1.0f;
    statua->unitates_mundi  = VERUM;
    si (!statua_finire(statua, s->piscina))
    {
        redde NIHIL;
    }
    redde statua;
}
