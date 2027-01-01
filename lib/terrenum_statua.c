/* terrenum_statua.c - regio generata ut statua: vide
 * terrenum_statua.h. ADUMBRATIO. */
#include "terrenum_statua.h"
#include <math.h>
#include <string.h>

/* acervi triangulorum: quisque materiam suam et nodum suum habet */
enumeratio {
    ACERVUS_SOLUM = 0,
    ACERVUS_AQUA,
    ACERVUS_TRUNCI,
    ACERVUS_SAXA,
    ACERVUS_PINUS_INFRA,
    ACERVUS_PINUS_SUMMA,
    ACERVUS_LATA_INFRA,
    ACERVUS_LATA_SUMMA,
    ACERVUS_HARUNDO,
    ACERVUS_FLOS_ALBUS,
    ACERVUS_FLOS_FLAVUS,
    ACERVUS_FLOS_ROSEUS,
    ACERVUS_FLOS_CAULIS, /* caules et folia florum */
    ACERVUS_RUPES,      /* facies soli praeruptae */
    /* arbores longinquae: plus numerus speciei */
    ACERVUS_LONGE,
    ACERVI = ACERVUS_LONGE + TERRENUM_ARBORES_MAXIMAE
};

/* materia in capite promissa */
nomen character _materia_longinqua_congruit[
    ACERVUS_LONGE == TERRENUM_STATUAE_MATERIA_LONGINQUA ? I : -I];

/* nodus cuiusque acervi; arborum longinquarum NODUS_LONGE */
hic_manens constans i32 NODUS_ACERVI[ACERVUS_LONGE] = {
    0, 1, 2, 3, 4, 4, 4, 4, 4, 4, 4, 4, 4, 0
};
#define NODUS_LONGE IV

/* signa nodorum */
hic_manens constans i32 SIGNA_NODI[TERRENUM_STATUAE_NODI] = {
    STATUA_SIGNUM_GRESSIBILE, STATUA_SIGNUM_AQUA,
    STATUA_SIGNUM_SOLIDUM, STATUA_SIGNUM_SOLIDUM, 0
};

/* colores acervorum (sRGB 0 .. 255); solum, aqua et arbores
 * longinquae aliunde */
hic_manens constans f32 COLOR_ACERVI[ACERVUS_LONGE][III] = {
    { 255.0f, 255.0f, 255.0f }, { 100.0f, 170.0f, 190.0f },
    { 104.0f, 80.0f, 58.0f },   { 168.0f, 164.0f, 158.0f },
    { 58.0f, 118.0f, 64.0f },   { 70.0f, 134.0f, 72.0f },
    { 84.0f, 132.0f, 56.0f },   { 110.0f, 160.0f, 66.0f },
    { 170.0f, 166.0f, 84.0f },  { 246.0f, 242.0f, 232.0f },
    { 242.0f, 208.0f, 70.0f },  { 230.0f, 122.0f, 164.0f },
    { 92.0f, 142.0f, 58.0f },   { 150.0f, 146.0f, 140.0f }
};

nomen structura {
    b32  scribit;            /* FALSUM: numerat tantum */
    i32  numerus[ACERVI];    /* vertices cuiusque acervi */
    i32  initium[ACERVI];    /* vertex primus acervi */
    i32  cursor[ACERVI];
    f32* positiones;
    f32* normales;
    f32* coordinatae;
    f32  x0;
    f32  z0;
    f32  latus;
    b32  longinqua;          /* solum unum sine rebus */
    /* arbores longinquae servatae (aut NIHIL) */
    constans structura ArborLonge* longe;
                              i32 longe_numerus;
} Structor;

/* arbor longinqua servata */
nomen structura ArborLonge {
    f32 x;
    f32 y;          /* pes (solum demissum) */
    f32 z;
    f32 altitudo;
    f32 radius;
    f32 gyrus;
    i32 genus;
    b32 conica;
    i32 ordo;       /* 0 .. 255: maior prius servatur */
} ArborLonge;

constans character*
terrenum_statuae_nodi_titulus (
    i32 nodus)
{
    hic_manens constans character* constans TITULI[] = {
        "solum", "aqua", "trunci", "saxa", "ornatus"
    };

    redde nodus < TERRENUM_STATUAE_NODI ? TITULI[nodus] : NIHIL;
}

interior StereometriaVector
_punctum (
    f32 x,
    f32 y,
    f32 z)
{
    StereometriaVector p;

    p.x = x;
    p.y = y;
    p.z = z;
    redde p;
}

#define LONGE_NORMALIS_SURSUM  1.2f

/* triangulum facie plana in acervum; 'intus' punctum est a quo
 * facies AVERSA esse debet (ordo verticum inde corrigitur) */
interior vacuum
_triangulum (
              Structor* s,
                   i32  acervus,
    StereometriaVector  a,
    StereometriaVector  b,
    StereometriaVector  c,
    StereometriaVector  intus)
{
    f32 nx   = (b.y - a.y) * (c.z - a.z) - (b.z - a.z) * (c.y - a.y);
    f32 ny   = (b.z - a.z) * (c.x - a.x) - (b.x - a.x) * (c.z - a.z);
    f32 n_z  = (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
    f32 l    = (f32)sqrt((f64)(nx * nx + ny * ny + n_z * n_z));
    i32 k;

    StereometriaVector v[III];

    si (l < 1.0e-9f)
    {
        redde;
    }
    si (!s->scribit)
    {
        s->numerus[acervus] += III;
        redde;
    }
    v[ZEPHYRUM]  = a;
    v[I]         = b;
    v[II]        = c;
    si (  nx * (a.x - intus.x) + ny * (a.y - intus.y)
        + n_z * (a.z - intus.z) < 0.0f)
    {
        v[I]   = c;
        v[II]  = b;
        l      = -l;
    }
    si (acervus >= ACERVUS_LONGE)
    {
        /* arbor longinqua: normalis faciei sursum inclinata, ut coma
         * lucem caeli accipiat sicut coma vera (latus a sole aversum
         * ne nigrescat) */
        nx   /= l;
        ny   = ny / l + LONGE_NORMALIS_SURSUM;
        n_z  /= l;
        l    = (f32)sqrt((f64)(nx * nx + ny * ny + n_z * n_z));
    }
    per (k = ZEPHYRUM; k < III; k++)
    {
        memoriae_index q = (memoriae_index)s->initium[acervus]
            + s->cursor[acervus];

        s->positiones[q * III]       = v[k].x;
        s->positiones[q * III + I]   = v[k].y;
        s->positiones[q * III + II]  = v[k].z;
        s->normales[q * III]         = nx / l;
        s->normales[q * III + I]     = ny / l;
        s->normales[q * III + II]    = n_z / l;
        s->coordinatae[q * II]       = acervus == ACERVUS_SOLUM
            ? (v[k].x - s->x0) / s->latus : 0.5f;
        s->coordinatae[q * II + I]   = acervus == ACERVUS_SOLUM
            ? (v[k].z - s->z0) / s->latus : 0.5f;
        s->cursor[acervus]++;
    }
}

/* conus sine fundo */
interior vacuum
_conus (
    Structor* s,
         i32  acervus,
         i32  latera,
         f32  x,
         f32  y0,
         f32  z,
         f32  radius,
         f32  y1)
{
    StereometriaVector intus   = _punctum(x, (y0 + y1) * 0.5f, z);
                   f32 passus  = 6.2831853f / (f32)latera;
                   i32 k;

    per (k = ZEPHYRUM; k < latera; k++)
    {
        f32 a0 = (f32)k * passus;
        f32 a1 = (f32)(k + I) * passus;

        _triangulum(s, acervus,
            _punctum(x + radius * (f32)cos((f64)a0), y0,
                z + radius * (f32)sin((f64)a0)),
            _punctum(x + radius * (f32)cos((f64)a1), y0,
                z + radius * (f32)sin((f64)a1)),
            _punctum(x, y1, z), intus);
    }
}

/* arca: latera quattuor et tectum */
interior vacuum
_arca (
    Structor* s,
         i32  acervus,
         f32  x,
         f32  y0,
         f32  z,
         f32  dx,
         f32  y1,
         f32  d_z)
{
    StereometriaVector intus  = _punctum(x, (y0 + y1) * 0.5f, z);
    StereometriaVector a      = _punctum(x - dx, y0, z - d_z);
    StereometriaVector b      = _punctum(x + dx, y0, z - d_z);
    StereometriaVector c      = _punctum(x + dx, y0, z + d_z);
    StereometriaVector d      = _punctum(x - dx, y0, z + d_z);
    StereometriaVector e      = _punctum(x - dx, y1, z - d_z);
    StereometriaVector f      = _punctum(x + dx, y1, z - d_z);
    StereometriaVector g      = _punctum(x + dx, y1, z + d_z);
    StereometriaVector h      = _punctum(x - dx, y1, z + d_z);

    _triangulum(s, acervus, a, b, f, intus);
    _triangulum(s, acervus, a, f, e, intus);
    _triangulum(s, acervus, b, c, g, intus);
    _triangulum(s, acervus, b, g, f, intus);
    _triangulum(s, acervus, c, d, h, intus);
    _triangulum(s, acervus, c, h, g, intus);
    _triangulum(s, acervus, d, a, e, intus);
    _triangulum(s, acervus, d, e, h, intus);
    _triangulum(s, acervus, e, f, g, intus);
    _triangulum(s, acervus, e, g, h, intus);
}

interior vacuum
_saxum (
    Structor* s,
         f32  x,
         f32  y,
         f32  z,
         f32  scala)
{
                   f32 r      = 0.8f * scala;
    StereometriaVector intus  = _punctum(x, y + 0.2f * r, z);
    StereometriaVector summum = _punctum(x + 0.2f * r, y + 0.85f * r,
        z);
    StereometriaVector imum   = _punctum(x, y - 0.3f * r, z);
    StereometriaVector latera[IV];
                   i32 k;

    latera[ZEPHYRUM]  = _punctum(x + r, y + 0.2f * r, z + 0.1f * r);
    latera[I]         = _punctum(x - 0.1f * r, y + 0.3f * r, z + r);
    latera[II]        = _punctum(x - r, y + 0.15f * r, z - 0.2f * r);
    latera[III]       = _punctum(x + 0.2f * r, y + 0.25f * r, z - r);
    per (k = ZEPHYRUM; k < IV; k++)
    {
        _triangulum(s, ACERVUS_SAXA, latera[k], latera[(k + I) % IV],
            summum, intus);
        _triangulum(s, ACERVUS_SAXA, latera[k], latera[(k + I) % IV],
            imum, intus);
    }
}

interior b32
_lata (
    constans TerrenumRegio* regio,
                       i32  arbor)
{
    constans TerrenumSpecies* s = terrenum_species(regio, arbor);

    redde s && s->lata;
}

/* FLOS: caulis e duobus triangulis decussatis (acumen in solo, ne
 * sub corolla procul evanescat), folia duo ad pedem,
 * corolla petalorum singulorum triangulorum, umbilicus. Altitudo eadem
 * quae coni prioris (dimidium scalae). Color florem ipsum eligit */
nomen structura {
    i32 petala;
    f32 radius;        /* corollae, in scala I */
    f32 semilatus;     /* petali, radianes */
    f32 cavitas;       /* margo petalorum supra medium */
    f32 inclinatio;    /* corollae a verticali, radianes */
    i32 umbilicus;     /* acervus; ACERVUS_SOLUM: nullus */
} FlosForma;

hic_manens constans FlosForma FLORES[III] = {
    /* bellis: alba, plana, medio flavo */
    { VI, 0.21f, 0.41f, 0.02f, 0.50f, ACERVUS_FLOS_FLAVUS },
    /* ranunculus: calix flavus, petala contigua */
    { V, 0.16f, 0.63f, 0.10f, 0.25f, ACERVUS_SOLUM },
    /* lychnis: rosea, petala quinque divisa */
    { V, 0.20f, 0.46f, 0.05f, 0.40f, ACERVUS_FLOS_ALBUS }
};

#define FLORIS_COLLUM      0.44f   /* medium corollae supra solum */
#define FLORIS_UMBILICUS   0.07f

/* punctum corollae: angulus et radius in plano eius, @supra per axem */
interior StereometriaVector
_punctum_corollae (
     StereometriaVector medium,
           constans f32 axis[III],
                    f32 cos_g,
                    f32 sin_g,
                    f32 angulus,
                    f32 radius,
                    f32 supra)
{
    f32 a = radius * (f32)cos((f64)angulus);
    f32 b = radius * (f32)sin((f64)angulus);
    /* axis (sin t cos g, cos t, sin t sin g): sin t ex eo */
    f32 st = axis[ZEPHYRUM] * cos_g + axis[II] * sin_g;

    redde _punctum(
        medium.x + a * axis[I] * cos_g - b * sin_g
            + supra * axis[ZEPHYRUM],
        medium.y - a * st + supra * axis[I],
        medium.z + a * axis[I] * sin_g + b * cos_g
            + supra * axis[II]);
}

interior vacuum
_flos (
    Structor* s,
         i32  color,
         f32  x,
         f32  y,
         f32  z,
         f32  m)
{
    constans FlosForma* f = &FLORES[color];
    /* gyrus ex loco: flores vicini non eodem spectant */
                   f64 sors    = (f64)x * 0.737 + (f64)z * 1.319;
                   f32 gyrus   = 6.2831853f * (f32)(sors - floor(sors));
                   f32 cos_g   = (f32)cos((f64)gyrus);
                   f32 sin_g   = (f32)sin((f64)gyrus);
                   f32 sin_t   = (f32)sin((f64)f->inclinatio);
                   f32 passus  = 6.2831853f / (f32)f->petala;
                   f32 axis[III];
    StereometriaVector medium;
    StereometriaVector infra;
                   i32 k;

    axis[ZEPHYRUM]  = sin_t * cos_g;
    axis[I]         = (f32)cos((f64)f->inclinatio);
    axis[II]        = sin_t * sin_g;
    medium = _punctum(x + 0.05f * m * cos_g, y + FLORIS_COLLUM * m,
        z + 0.05f * m * sin_g);
    infra  = _punctum(medium.x - axis[ZEPHYRUM], medium.y - axis[I],
        medium.z - axis[II]);

    per (k = ZEPHYRUM; k < II; k++)
    {
        /* k = 0: secundum inclinationem; k = 1: transversum */
        f32 dx   = k == ZEPHYRUM ? cos_g : -sin_g;
        f32 d_z  = k == ZEPHYRUM ? sin_g : cos_g;
        f32 l    = 0.026f * m;
        f32 q    = k == ZEPHYRUM ? 1.0f : -1.0f;

        _triangulum(s, ACERVUS_FLOS_CAULIS,
            _punctum(medium.x - l * dx, medium.y, medium.z - l * d_z),
            _punctum(medium.x + l * dx, medium.y, medium.z + l * d_z),
            _punctum(x, y - 0.12f, z),
            _punctum(x + d_z, y, z - dx));
        /* folium: a pede foras et sursum */
        _triangulum(s, ACERVUS_FLOS_CAULIS,
            _punctum(x - 0.05f * m * sin_g, y,
                z + 0.05f * m * cos_g),
            _punctum(x + 0.05f * m * sin_g, y,
                z - 0.05f * m * cos_g),
            _punctum(x + q * 0.17f * m * cos_g, y + 0.13f * m,
                z + q * 0.17f * m * sin_g),
            _punctum(x, y - 1.0f, z));
    }
    per (k = ZEPHYRUM; k < f->petala; k++)
    {
        f32 a = (f32)k * passus;

        _triangulum(s, ACERVUS_FLOS_ALBUS + color, medium,
            _punctum_corollae(medium, axis, cos_g, sin_g,
                a - f->semilatus, f->radius * m, f->cavitas * m),
            _punctum_corollae(medium, axis, cos_g, sin_g,
                a + f->semilatus, f->radius * m, f->cavitas * m),
            infra);
    }
    si (f->umbilicus != ACERVUS_SOLUM)
    {
        per (k = ZEPHYRUM; k < III; k++)
        {
            f32 a = (f32)k * 2.0943951f;

            _triangulum(s, f->umbilicus,
                _punctum_corollae(medium, axis, cos_g, sin_g, a,
                    FLORIS_UMBILICUS * m, 0.02f * m),
                _punctum_corollae(medium, axis, cos_g, sin_g,
                    a + 2.0943951f, FLORIS_UMBILICUS * m, 0.02f * m),
                _punctum_corollae(medium, axis, cos_g, sin_g, a, 0.0f,
                    0.07f * m), infra);
        }
    }
}

interior vacuum
_res (
                   Structor* s,
     constans TerrenumRegio* regio,
       constans TerrenumRes* res)
{
    f32 x = res->x;
    f32 z = res->z;
    f32 y = terrenum_altitudo(regio, x, z);
    f32 m = res->scala;

    si (   res->genus == TERRENUM_RES_ARBOR
        && (regio->arbores_omissae >> res->arbor & I))
    {
        /* qui regionem pingit arborem ipse ponit */
    }
    alioquin si (   res->genus == TERRENUM_RES_ARBOR
                 && _lata(regio, res->arbor))
    {
        _arca(s, ACERVUS_TRUNCI, x, y - 0.3f, z, 0.20f * m,
            y + 1.8f * m, 0.20f * m);
        _conus(s, ACERVUS_LATA_INFRA, VI, x, y + 2.5f * m, z, 1.7f * m,
            y + 1.2f * m);
        _conus(s, ACERVUS_LATA_SUMMA, VI, x, y + 2.5f * m, z,
            1.7f * m, y + 4.3f * m);
    }
    alioquin si (res->genus == TERRENUM_RES_ARBOR)
    {
        _arca(s, ACERVUS_TRUNCI, x, y - 0.3f, z, 0.18f * m,
            y + 1.3f * m, 0.18f * m);
        _conus(s, ACERVUS_PINUS_INFRA, VI, x, y + 1.0f * m, z,
            1.45f * m, y + 3.2f * m);
        _conus(s, ACERVUS_PINUS_SUMMA, VI, x, y + 2.3f * m, z,
            1.05f * m, y + 4.6f * m);
    }
    alioquin si (res->genus == TERRENUM_RES_SAXUM)
    {
        si (!regio->sine_saxis)
        {
            _saxum(s, x, y, z, m);
        }
    }
    alioquin si (res->genus == TERRENUM_RES_HARUNDO)
    {
        _conus(s, ACERVUS_HARUNDO, III, x, y, z, 0.13f, y + 2.0f * m);
        _conus(s, ACERVUS_HARUNDO, III, x + 0.35f, y, z + 0.2f, 0.11f,
            y + 1.6f * m);
        _conus(s, ACERVUS_HARUNDO, III, x - 0.25f, y, z + 0.3f, 0.11f,
            y + 1.8f * m);
    }
    alioquin si (res->genus == TERRENUM_RES_FLOS)
    {
        _flos(s, res->arbor % III, x, y, z, m);
    }
}

/* sors cellae (cx, c_z) et sali: 0 .. 0xFFFFFFFF */
interior i32
_sors_cellae (
    s32 cx,
    s32 c_z,
    i32 sal)
{
    i32 h = (i32)cx * 0x9E3779B1u ^ (i32)c_z * 0x85EBCA6Bu
        ^ sal * 0xC2B2AE35u;

    h ^= h >> XV;
    h *= 0x2C1B3C6Du;
    h ^= h >> XII;
    h *= 0x297A2D39u;
    h ^= h >> XV;
    redde h;
}

#define LONGE_AMPLIFICATIO_MAXIMA  2.0f
/* gleba: altitudines (pars altitudinis arboris) et radius cinguli
 * minoris (pars radii) */
#define GLEBA_PES       0.26f
#define GLEBA_CINGULUM  0.50f
#define GLEBA_MINUS     0.84f
#define GLEBA_MINOR     0.62f
#define CONI_PES        0.10f

/* arbores longinquas quadrati legere et ad @arbores->maximae
 * rarefacere: maiores (aetate) prius, sorte mixta; comae servatarum
 * latiores (radix rationis, summum LONGE_AMPLIFICATIO_MAXIMA) ne
 * silva rarescat. Redde: numerus servatarum (@exitus in piscina) */
interior i32
_arbores_longinquas_legere (
                constans TerrenumRegio*  regio,
    constans TerrenumArboresLonginquae*  arbores,
                                   f32   x0,
                                   f32   z0,
                                   f32   latus,
                                   f32   demissio,
                               Piscina*  piscina,
                            ArborLonge** exitus)
{
           s32  cella_x0  = (s32)floor((f64)(x0 / TERRENUM_CELLA));
           s32  cella_z0  = (s32)floor((f64)(z0 / TERRENUM_CELLA));
           s32  cellae    = (s32)(latus / TERRENUM_CELLA) + II;
    ArborLonge* series;
           i32  numeri[CCLVI];
           i32  lectae        = ZEPHYRUM;
           i32  servatae      = ZEPHYRUM;
           i32  limen         = ZEPHYRUM;
           i32  in_limine     = ZEPHYRUM;
           i32  supra         = ZEPHYRUM;
           f32  amplificatio  = 1.0f;
           s32  cx;
           s32  c_z;
           i32  k;

    *exitus = NIHIL;
    series = (ArborLonge*)piscina_allocare(piscina,
        (memoriae_index)cellae * (memoriae_index)cellae
            * magnitudo(ArborLonge));
    si (!series)
    {
        redde ZEPHYRUM;
    }
    memset(numeri, ZEPHYRUM, magnitudo(numeri));
    per (c_z = cella_z0; c_z < cella_z0 + cellae; c_z++)
    {
        per (cx = cella_x0; cx < cella_x0 + cellae; cx++)
        {
            TerrenumRes  res;
             ArborLonge* a;
                    f32  aetas;
                    f32  ordo;

            si (   !terrenum_res_cellae(regio, cx, c_z, &res)
                || res.genus != TERRENUM_RES_ARBOR
                || res.arbor >= regio->specierum
                || !arbores->genera[res.arbor].adest
                || res.x < x0 || res.x >= x0 + latus
                || res.z < z0 || res.z >= z0 + latus)
            {
                perge;
            }
            aetas = res.aetas < 0.0f ? 0.0f
                : res.aetas > 1.0f ? 1.0f : res.aetas;
            ordo = 0.6f * aetas + 0.4f
                * (f32)(_sors_cellae(cx, c_z, I) >> XXIV) / 255.0f;
            a         = &series[lectae++];
            a->x      = res.x;
            a->z      = res.z;
            a->genus  = res.arbor;
            a->ordo   = (i32)(ordo * 255.0f);
            /* interim: aetas et sors cellae (mensurae post
             * rarefactionem) */
            a->altitudo  = aetas;
            a->gyrus     = (f32)(_sors_cellae(cx, c_z, II) >> VIII)
                / 16777216.0f;
            a->radius    = (f32)(_sors_cellae(cx, c_z, III) >> VIII)
                / 16777216.0f;
            numeri[a->ordo]++;
        }
    }
    si (lectae > arbores->maximae)
    {
        /* limen: ordo supra quem omnes servantur */
        per (limen = CCLV; limen > ZEPHYRUM; limen--)
        {
            si (supra + numeri[limen] > arbores->maximae)
            {
                frange;
            }
            supra += numeri[limen];
        }
        in_limine = arbores->maximae - supra;
    }
    per (k = ZEPHYRUM; k < lectae; k++)
    {
        ArborLonge a = series[k];

        si (lectae > arbores->maximae)
        {
            si (a.ordo < limen)
            {
                perge;
            }
            /* in limine ipso: sorte, non ordine loci */
            si (a.ordo == limen)
            {
                si (   in_limine == ZEPHYRUM
                    || a.radius * (f32)numeri[limen]
                        >= (f32)in_limine)
                {
                    perge;
                }
            }
        }
        si (servatae >= arbores->maximae)
        {
            frange;
        }
        series[servatae++] = a;
    }
    si (servatae > ZEPHYRUM && lectae > servatae)
    {
        amplificatio = (f32)sqrt((f64)lectae / (f64)servatae);
        si (amplificatio > LONGE_AMPLIFICATIO_MAXIMA)
        {
            amplificatio = LONGE_AMPLIFICATIO_MAXIMA;
        }
    }
    per (k = ZEPHYRUM; k < servatae; k++)
    {
                               ArborLonge* a = &series[k];
          constans TerrenumArborLonginqua* g
              = &arbores->genera[a->genus];
                                      f32 aetas  = a->altitudo;
                                      f32 scala  = 0.88f
                                          + 0.24f * a->radius;

        a->y         = terrenum_altitudo(regio, a->x, a->z) - demissio;
        a->altitudo  = (g->altitudo[ZEPHYRUM] + (g->altitudo[I]
            - g->altitudo[ZEPHYRUM]) * aetas) * scala;
        a->radius    = (g->latitudo[ZEPHYRUM] + (g->latitudo[I]
            - g->latitudo[ZEPHYRUM]) * aetas) * scala * amplificatio;
        a->gyrus   *= 6.2831853f;
        a->conica  = g->conica;
    }
    *exitus = series;
    redde servatae;
}

/* arbor longinqua sine trunco: genus conicum conus quattuor
 * laterum; cetera gleba (apex imus, cingulum latum, cingulum minus
 * superius, apex summus) */
interior vacuum
_arbor_longinqua (
               Structor* s,
    constans ArborLonge* a)
{
                   i32 acervus  = ACERVUS_LONGE + a->genus;
                   b32 gleba    = !a->conica;
                   f32 y_pedis  = a->y + GLEBA_PES * a->altitudo;
                   f32 y_cinguli = a->y + (gleba ? GLEBA_CINGULUM
                       : CONI_PES) * a->altitudo;
                   f32 y_minoris  = a->y + GLEBA_MINUS * a->altitudo;
                   f32 y_summa    = a->y + a->altitudo;
    StereometriaVector intus    = _punctum(a->x,
        (y_cinguli + y_minoris) * 0.5f, a->z);
    StereometriaVector cingulum[IV];
    StereometriaVector minus[IV];
                   i32 k;

    si (!(a->altitudo > 0.0f) || !(a->radius > 0.0f))
    {
        redde;
    }
    per (k = ZEPHYRUM; k < IV; k++)
    {
        f32 angulus = a->gyrus + (f32)k * 1.5707963f;

        cingulum[k] = _punctum(
            a->x + a->radius * (f32)cos((f64)angulus), y_cinguli,
            a->z + a->radius * (f32)sin((f64)angulus));
        minus[k] = _punctum(
            a->x + GLEBA_MINOR * a->radius * (f32)cos((f64)angulus),
            y_minoris,
            a->z + GLEBA_MINOR * a->radius * (f32)sin((f64)angulus));
    }
    per (k = ZEPHYRUM; k < IV; k++)
    {
        i32 j = (k + I) % IV;

        si (!gleba)
        {
            _triangulum(s, acervus, cingulum[k], cingulum[j],
                _punctum(a->x, y_summa, a->z), intus);
            perge;
        }
        _triangulum(s, acervus, cingulum[k], cingulum[j],
            _punctum(a->x, y_pedis, a->z), intus);
        _triangulum(s, acervus, cingulum[k], cingulum[j], minus[j],
            intus);
        _triangulum(s, acervus, cingulum[k], minus[j], minus[k],
            intus);
        _triangulum(s, acervus, minus[k], minus[j],
            _punctum(a->x, y_summa, a->z), intus);
    }
}

/* CLIVI LENES: per quadratum duo (triangulum prius, alterum), ordine
 * quo _generare ea secat. Medium inter clivum faciei ipsius et medium
 * quadratorum quae angulos eius tangunt */
interior vacuum
_clivos_quadrati (
    constans f32* h,
             i32  ordo,
             f32  passus,
             f32* clivi)
{
    f32 ha   = h[ZEPHYRUM];
    f32 h_b  = h[I];
    f32 h_d  = h[ordo];
    f32 h_c  = h[ordo + I];
    f32 g_x;
    f32 g_z;
    b32 secat = terrenum_faciei_diagonalis(ha, h_b, h_c, h_d);

    g_x              = h_b - ha;
    g_z              = secat ? h_c - h_b : h_d - ha;
    clivi[ZEPHYRUM]  = (f32)sqrt((f64)(g_x * g_x + g_z * g_z)) / passus;
    g_x              = h_c - h_d;
    g_z              = secat ? h_d - ha : h_c - h_b;
    clivi[I]         = (f32)sqrt((f64)(g_x * g_x + g_z * g_z)) / passus;
}

/* @clivi: n * n * II. Altitudines uno quadrato ultra marginem rogantur:
 * tesserae vicinae ergo sine sutura consentiunt */
interior b32
_clivos_lenes (
    constans TerrenumRegio* regio,
                       f32  x0,
                       f32  z0,
                       f32  passus,
              constans f32* altitudines,
                       i32  n,
                       f32* clivi,
                   Piscina* piscina)
{
    i32  m     = n + II;             /* quadrata cum margine */
    f32* h     = (f32*)piscina_allocare(piscina,
        (memoriae_index)(m + I) * (m + I) * magnitudo(f32));
    f32* asper = (f32*)piscina_allocare(piscina,
        (memoriae_index)m * m * II * magnitudo(f32));
    i32 x;
    i32 y;
    i32 k;

    si (!h || !asper)
    {
        redde FALSUM;
    }
    per (y = ZEPHYRUM; y <= m; y++)
    {
        per (x = ZEPHYRUM; x <= m; x++)
        {
            b32 intus = x > ZEPHYRUM && y > ZEPHYRUM && x < m && y < m;

            h[(memoriae_index)y * (m + I) + x] = intus
                ? altitudines[(memoriae_index)(y - I) * (n + I) + x - I]
                : terrenum_altitudo(regio,
                    x0 + ((f32)x - 1.0f) * passus,
                    z0 + ((f32)y - 1.0f) * passus);
        }
    }
    per (y = ZEPHYRUM; y < m; y++)
    {
        per (x = ZEPHYRUM; x < m; x++)
        {
            _clivos_quadrati(&h[(memoriae_index)y * (m + I) + x], m + I,
                passus, &asper[((memoriae_index)y * m + x) * II]);
        }
    }
    per (y = ZEPHYRUM; y < n; y++)
    {
        per (x = ZEPHYRUM; x < n; x++)
        {
            f32  summa  = 0.0f;
            f32* c      = &clivi[((memoriae_index)y * n + x) * II];

            per (k = ZEPHYRUM; k < IX; k++)
            {
                constans f32* q = &asper[((memoriae_index)(y + k / III)
                    * m + x + k % III) * II];

                summa += q[ZEPHYRUM] + q[I];
            }
            per (k = ZEPHYRUM; k < II; k++)
            {
                c[k] = 0.5f * asper[((memoriae_index)(y + I) * m + x
                    + I)
                    * II + k] + summa / 36.0f;
            }
        }
    }
    redde VERUM;
}

/* acervus trianguli soli: praeruptum petra est */
interior i32
_acervus_faciei (
    f32 g_x,
    f32 g_z,
    f32 passus)
{
    f32 limen = TERRENUM_RUPIS_CLIVUS * passus;

    redde g_x * g_x + g_z * g_z >= limen * limen
        ? ACERVUS_RUPES : ACERVUS_SOLUM;
}

interior i32
_acervus_lenis (
    constans f32* clivi,
             i32  n,
             i32  x,
             i32  z,
             i32  pars)
{
    redde clivi[((memoriae_index)z * n + x) * II + pars]
        >= TERRENUM_LENIS_SUMMUS ? ACERVUS_RUPES : ACERVUS_SOLUM;
}

/* omnia triangula regionis, in structorem (numerans aut scribens);
 * @clivi: clivi lenes, aut NIHIL (clivus faciei ipsius) */
interior vacuum
_generare (
                  Structor* s,
    constans TerrenumRegio* regio,
              constans f32* altitudines,
              constans f32* clivi,
                       i32  n,
                       f32  passus)
{
                   f32 x1 = s->x0 + s->latus;
                   f32 z1 = s->z0 + s->latus;
    StereometriaVector infra;
                   i32 ix;
                   i32 i_z;
                   s32 cx;
                   s32 c_z;
                   s32 cella_x0 = (s32)floor((f64)(s->x0
                       / TERRENUM_CELLA));
                   s32 cella_z0 = (s32)floor((f64)(s->z0
                       / TERRENUM_CELLA));
                   s32 cellae = (s32)(s->latus / TERRENUM_CELLA) + II;
                   i32 prior;
                   i32 alter;

    per (i_z = ZEPHYRUM; i_z < n; i_z++)
    {
        per (ix = ZEPHYRUM; ix < n; ix++)
        {
                memoriae_index q   = (memoriae_index)i_z * (n + I)
                    + ix;
                           f32 xa  = s->x0
                               + (f32)ix * passus;
                           f32 z_a  = s->z0
                               + (f32)i_z * passus;
            StereometriaVector a   = _punctum(xa, altitudines[q], z_a);
            StereometriaVector b = _punctum(xa + passus,
                altitudines[q + I], z_a);
            StereometriaVector c = _punctum(xa + passus,
                altitudines[q + (n + I) + I], z_a + passus);
            StereometriaVector d = _punctum(xa,
                altitudines[q + (n + I)], z_a + passus);

            infra = _punctum(xa, -10000.0f, z_a);
            si (terrenum_faciei_diagonalis(a.y, b.y, c.y, d.y))
            {
                prior = _acervus_faciei(b.y - a.y, c.y - b.y, passus);
                alter = _acervus_faciei(c.y - d.y, d.y - a.y, passus);
                si (clivi)
                {
                    prior = _acervus_lenis(clivi, n, ix, i_z, ZEPHYRUM);
                    alter = _acervus_lenis(clivi, n, ix, i_z, I);
                }
                si (s->longinqua)
                {
                    prior = ACERVUS_SOLUM;
                    alter = ACERVUS_SOLUM;
                }
                _triangulum(s, prior, a, b, c, infra);
                _triangulum(s, alter, a, c, d, infra);
            }
            alioquin
            {
                prior = _acervus_faciei(b.y - a.y, d.y - a.y, passus);
                alter = _acervus_faciei(c.y - d.y, c.y - b.y, passus);
                si (clivi)
                {
                    prior = _acervus_lenis(clivi, n, ix, i_z, ZEPHYRUM);
                    alter = _acervus_lenis(clivi, n, ix, i_z, I);
                }
                si (s->longinqua)
                {
                    prior = ACERVUS_SOLUM;
                    alter = ACERVUS_SOLUM;
                }
                _triangulum(s, prior, a, b, d, infra);
                _triangulum(s, alter, b, c, d, infra);
            }
        }
    }

    /* aqua: planum unum; ubi solum altius est, solum vincit */
    si (!regio->sine_plano_aquae)
    {
        infra = _punctum(s->x0, -10000.0f, s->z0);
        _triangulum(s, ACERVUS_AQUA,
            _punctum(s->x0, regio->aqua, s->z0),
            _punctum(x1, regio->aqua, s->z0),
            _punctum(x1, regio->aqua, z1), infra);
        _triangulum(s, ACERVUS_AQUA,
            _punctum(s->x0, regio->aqua, s->z0),
            _punctum(x1, regio->aqua, z1),
            _punctum(s->x0, regio->aqua, z1), infra);
    }

    si (s->longinqua)
    {
        i32 k;

        per (k = ZEPHYRUM; k < s->longe_numerus; k++)
        {
            _arbor_longinqua(s, &s->longe[k]);
        }
        redde;
    }
    per (c_z = cella_z0; c_z < cella_z0 + cellae; c_z++)
    {
        per (cx = cella_x0; cx < cella_x0 + cellae; cx++)
        {
            TerrenumRes res;

            si (!terrenum_res_cellae(regio, cx, c_z, &res))
            {
                perge;
            }
            /* res quadrati est in quo PES eius stat (semiapertum:
             * quadrata vicina rem nec bis nec numquam habent); coma
             * marginem excedere potest */
            si (   res.x < s->x0 || res.x >= x1 || res.z < s->z0
                || res.z >= z1)
            {
                perge;
            }
            _res(s, regio, &res);
        }
    }
}

/* textura soli: colores desuper, II pixela per unitatem. Altitudo
 * et clivus texeli ex FACIE PICTA sumuntur (altitudines angulorum
 * facierum, n facies in latere), non ex generatore: generator semel
 * per texelum rogatur (colores formularum), non septies */
interior b32
_texturam_pingere (
    constans TerrenumRegio* regio,
              constans f32* clivi,
              constans f32* medius,
                       f32  x0,
                       f32  z0,
                       f32  latus,
              constans f32* anguli,
                       i32  facies,
                       i32  pixela,
                     Imago* imago,
                   Piscina* piscina)
{
    f32 passus  = latus / (f32)facies;
    i32 n       = (i32)(latus * 2.0f);
    i32 x;
    i32 y;

    /* pixela data (res longinqua): tot in latere, et color EXACTUS
     * ex generatore (rupes in facie lata non evanescat) */
    si (pixela > ZEPHYRUM)
    {
        n = pixela;
    }
    si (n > MXXIV)
    {
        n = MXXIV;
    }
    si (n < XVI)
    {
        n = XVI;
    }
    imago->latitudo = n;
    imago->altitudo = n;
    imago->pixela   = (i8*)piscina_allocare(piscina,
        (memoriae_index)n * n * IV);
    si (!imago->pixela)
    {
        redde FALSUM;
    }
    per (y = ZEPHYRUM; y < n; y++)
    {
        per (x = ZEPHYRUM; x < n; x++)
        {
            f32  rgb[III];
             i8* p = imago->pixela + ((memoriae_index)y * n + x) * IV;

                     f32  u   = ((f32)x + 0.5f) * (f32)facies / (f32)n;
                     f32  v   = ((f32)y + 0.5f) * (f32)facies / (f32)n;
                     i32  fi  = (i32)u < facies ? (i32)u : facies - I;
                     i32  fj  = (i32)v < facies ? (i32)v : facies - I;
            constans f32* a = &anguli[(memoriae_index)fj
                * (facies + I) + fi];
            f32 ha   = a[ZEPHYRUM];
            f32 h_b  = a[I];
            f32 h_c  = a[facies + II];
            f32 h_d  = a[facies + I];
            f32 g_x;
            f32 g_z;
            f32 h;

            si (pixela > ZEPHYRUM)
            {
                f32 m_x     = x0 + ((f32)x + 0.5f) * latus / (f32)n;
                f32 m_z     = z0 + ((f32)y + 0.5f) * latus / (f32)n;
                f32 clivus  = terrenum_clivus(regio, m_x, m_z);

                si (regio->rupes_procul)
                {
                    f32 c;

                    (vacuum)terrenum_faciei_altitudo(ha, h_b, h_c, h_d,
                        u - (f32)fi, v - (f32)fj, &g_x, &g_z);
                    c = (f32)sqrt((f64)(g_x * g_x + g_z * g_z))
                        / passus;
                    clivus = c > clivus ? c : clivus;
                }
                terrenum_color_altitudinis(regio, m_x, m_z,
                    terrenum_altitudo(regio, m_x, m_z), clivus, rgb);
                p[ZEPHYRUM]  = (i8)(rgb[ZEPHYRUM] + 0.5f);
                p[I]         = (i8)(rgb[I] + 0.5f);
                p[II]        = (i8)(rgb[II] + 0.5f);
                p[III]       = (i8)255;
                perge;
            }
            u -= (f32)fi;
            v -= (f32)fj;
            /* facies ut _generare eam secat */
            h = terrenum_faciei_altitudo(ha, h_b, h_c, h_d, u, v, &g_x,
                &g_z);
            terrenum_color_altitudinis(regio,
                x0 + ((f32)x + 0.5f) * latus / (f32)n,
                z0 + ((f32)y + 0.5f) * latus / (f32)n, h,
                (f32)sqrt((f64)(g_x * g_x + g_z * g_z)) / passus, rgb);
            si (clivi && medius)
            {
                b32 prior = terrenum_faciei_diagonalis(ha, h_b, h_c,
                    h_d) ? u >= v : u + v <= 1.0f;
                f32 w = (clivi[((memoriae_index)fj * facies + fi) * II
                    + (prior ? ZEPHYRUM : I)] - TERRENUM_LENIS_IMUS)
                    / (TERRENUM_LENIS_SUMMUS - TERRENUM_LENIS_IMUS);
                i32 k;

                w = w < 0.0f ? 0.0f : w > 1.0f ? 1.0f : w;
                per (k = ZEPHYRUM; k < III; k++)
                {
                    rgb[k] += (medius[k] - rgb[k]) * w;
                }
            }
            p[ZEPHYRUM]  = (i8)(rgb[ZEPHYRUM] + 0.5f);
            p[I]         = (i8)(rgb[I] + 0.5f);
            p[II]        = (i8)(rgb[II] + 0.5f);
            p[III]       = (i8)255;
        }
    }
    redde VERUM;
}

/* sRGB 0 .. 255 in lineare 0 .. 1 (circa) */
interior f32
_lineare (
    f32 v)
{
    redde (f32)pow((f64)(v / 255.0f), 2.2);
}

Statua*
terrenum_statuam_struere (
    constans TerrenumRegio* regio,
                       f32  x0,
                       f32  z0,
                       f32  latus,
                       f32  passus,
                   Piscina* piscina)
{
    redde terrenum_statuam_rupis_struere(regio, x0, z0, latus, passus,
        NIHIL, piscina);
}

interior b32
_tegula_adest (
    constans TerrenumRupesMateria* rupes)
{
    redde rupes && rupes->color && rupes->color->pixela
        && rupes->tegula > 0.0f;
}

/* corpus commune: @pixela supra 0 statuam LONGINQUAM facit (solum
 * unum sine rebus et aqua, tot pixela in latere, altitudines
 * @demissio demissae, materiae longinquae) */
interior Statua*
_statuam_struere (
                constans TerrenumRegio* regio,
                                   f32  x0,
                                   f32  z0,
                                   f32  latus,
                                   f32  passus,
         constans TerrenumRupesMateria* rupes,
                          constans f32* medius,
                                   i32  pixela,
                                   f32  demissio,
    constans TerrenumArboresLonginquae* arbores,
                               Piscina* piscina)
{
    Structor  s;
      Statua* statua;
  ArborLonge* longe = NIHIL;
         b32  arborea;
         f32* altitudines;
         f32* clivi = NIHIL;
         i32  n;
         i32  ix;
         i32  i_z;
         i32  k;
         i32  summa   = ZEPHYRUM;
         i32  partes  = ZEPHYRUM;
         i32  nodus;
         i32  acervi;

    si (   !regio || !piscina || !(latus > 0.0f) || !(passus > 0.0f)
        || latus / passus > 2048.0f)
    {
        redde NIHIL;
    }
    n = (i32)(latus / passus + 0.5f);
    si (n < I)
    {
        redde NIHIL;
    }
    passus = latus / (f32)n;
    altitudines = (f32*)piscina_allocare(piscina,
        (memoriae_index)(n + I) * (n + I) * magnitudo(f32));
    statua = (Statua*)piscina_allocare(piscina, magnitudo(Statua));
    si (!altitudines || !statua)
    {
        redde NIHIL;
    }
    per (i_z = ZEPHYRUM; i_z <= n; i_z++)
    {
        per (ix = ZEPHYRUM; ix <= n; ix++)
        {
            altitudines[(memoriae_index)i_z * (n + I) + ix]
                = terrenum_altitudo(regio, x0 + (f32)ix * passus,
                    z0 + (f32)i_z * passus) - demissio;
        }
    }

    si (medius && pixela == ZEPHYRUM && _tegula_adest(rupes))
    {
        clivi = (f32*)piscina_allocare(piscina,
            (memoriae_index)n * n * II * magnitudo(f32));
        si (!clivi || !_clivos_lenes(regio, x0, z0, passus, altitudines,
                n, clivi, piscina))
        {
            redde NIHIL;
        }
    }

    memset(&s, ZEPHYRUM, magnitudo(s));
    s.x0 = x0;
    s.z0 = z0;
    s.latus = latus;
    s.longinqua = pixela > ZEPHYRUM;
    arborea = s.longinqua && arbores && arbores->maximae > ZEPHYRUM;
    si (arborea)
    {
        s.longe_numerus  = _arbores_longinquas_legere(regio, arbores,
            x0, z0, latus, demissio, piscina, &longe);
        s.longe          = longe;
    }
    _generare(&s, regio, altitudines, clivi, n, passus);
    acervi = ACERVUS_LONGE + (arborea ? regio->specierum : ZEPHYRUM);
    per (k = ZEPHYRUM; k < acervi; k++)
    {
        s.initium[k]  = summa;
        summa         += s.numerus[k];
        si (s.numerus[k] > ZEPHYRUM)
        {
            partes++;
        }
    }

    memset(statua, ZEPHYRUM, magnitudo(*statua));
    statua->verticum  = summa;
    statua->indicum   = summa;
    statua->positiones  = (f32*)piscina_allocare(piscina,
        (memoriae_index)summa * III * magnitudo(f32));
    statua->normales    = (f32*)piscina_allocare(piscina,
        (memoriae_index)summa * III * magnitudo(f32));
    statua->coordinatae = (f32*)piscina_allocare(piscina,
        (memoriae_index)summa * II * magnitudo(f32));
    statua->indices     = (i32*)piscina_allocare(piscina,
        (memoriae_index)summa * magnitudo(i32));
    statua->nodorum     = TERRENUM_STATUAE_NODI;
    statua->nodi        = (StatuaNodus*)piscina_allocare(piscina,
        TERRENUM_STATUAE_NODI * magnitudo(StatuaNodus));
    statua->retia       = (StatuaRete*)piscina_allocare(piscina,
        TERRENUM_STATUAE_NODI * magnitudo(StatuaRete));
    statua->partes      = (StatuaPars*)piscina_allocare(piscina,
        acervi * magnitudo(StatuaPars));
    /* materiae arborum longinquarum solum in statua arborea */
    statua->materiarum  = acervi;
    statua->materiae    = (StatuaMateria*)piscina_allocare(piscina,
        acervi * magnitudo(StatuaMateria));
    statua->texturarum  = I;
    statua->texturae    = (Imago*)piscina_allocare(piscina,
        IV * magnitudo(Imago));
    si (   !statua->positiones || !statua->normales
        || !statua->coordinatae || !statua->indices || !statua->nodi
        || !statua->retia || !statua->partes || !statua->materiae
        || !statua->texturae)
    {
        redde NIHIL;
    }

    s.scribit      = VERUM;
    s.positiones   = statua->positiones;
    s.normales     = statua->normales;
    s.coordinatae  = statua->coordinatae;
    _generare(&s, regio, altitudines, clivi, n, passus);
    per (k = ZEPHYRUM; k < summa; k++)
    {
        statua->indices[k] = k;
    }

    /* materiae: una per acervum */
    per (k = ZEPHYRUM; k < statua->materiarum; k++)
    {
        StatuaMateria* m = &statua->materiae[k];

        memset(m, ZEPHYRUM, magnitudo(*m));
        m->textura      = k == ACERVUS_SOLUM ? ZEPHYRUM : -I;
        m->limen_alpha  = -1.0f;
        m->longinqua    = pixela > ZEPHYRUM;
        m->color[III]   = 1.0f;
        si (k == ACERVUS_SOLUM)
        {
            /* solum nivem accipit (StatuaPictrixLux.nix): hiems;
             * et colorem herbae temporis anni (.herbae) */
            m->nivalis          = VERUM;
            m->viridis          = VERUM;
            m->color[ZEPHYRUM]  = 1.0f;
            m->color[I]         = 1.0f;
            m->color[II]        = 1.0f;
        }
        alioquin si (k == ACERVUS_AQUA)
        {
            constans TerrenumColores* c = &regio->formula.colores;

            m->color[ZEPHYRUM] = _lineare((c->aqua_vadosa[ZEPHYRUM]
                + c->aqua_alta[ZEPHYRUM]) * 0.5f);
            m->color[I]        = _lineare((c->aqua_vadosa[I]
                + c->aqua_alta[I]) * 0.5f);
            m->color[II]       = _lineare((c->aqua_vadosa[II]
                + c->aqua_alta[II]) * 0.5f);
        }
        alioquin si (k < ACERVUS_LONGE)
        {
            m->color[ZEPHYRUM]  = _lineare(COLOR_ACERVI[k][ZEPHYRUM]);
            m->color[I]         = _lineare(COLOR_ACERVI[k][I]);
            m->color[II]        = _lineare(COLOR_ACERVI[k][II]);
        }
        /* rupes praerupta: nix in gradibus eius sedet (facies
         * sursum spectantes solae albescunt) */
        si (k == ACERVUS_RUPES)
        {
            m->nivalis = VERUM;
        }
        /* comae, harundines, flores: tergum quoque (coni aperti) */
        m->bilateralis = k >= ACERVUS_PINUS_INFRA
            && k != ACERVUS_RUPES;
        m->translucida = k >= ACERVUS_FLOS_ALBUS
            && k <= ACERVUS_FLOS_CAULIS;
        /* flores ex puteo cum solo et ex foco castrorum exciduntur */
        m->perforabilis = m->translucida;
        si (k >= ACERVUS_LONGE)
        {
            constans TerrenumArborLonginqua* g
                = &arbores->genera[k - ACERVUS_LONGE];

            m->bilateralis      = FALSUM;
            m->nivalis          = g->nivalis;
            m->color[ZEPHYRUM]  = g->color[ZEPHYRUM];
            m->color[I]         = g->color[I];
            m->color[II]        = g->color[II];
            /* nuda: omne pixelum exciditur */
            m->color[III]   = g->nuda ? 0.0f : 1.0f;
            m->limen_alpha  = g->nuda ? 0.5f : -1.0f;
        }
    }
    /* rupes: tegula proiecta, si data est et facies praeruptae sunt */
    si (_tegula_adest(rupes) && s.numerus[ACERVUS_RUPES] > ZEPHYRUM)
    {
        StatuaMateria* m = &statua->materiae[ACERVUS_RUPES];

        m->color[ZEPHYRUM] = 1.0f;
        m->color[I] = 1.0f;
        m->color[II] = 1.0f;
        m->textura = (s32)statua->texturarum;
        statua->texturae[statua->texturarum++] = *rupes->color;
        si (rupes->normales && rupes->normales->pixela)
        {
            statua->texturae[statua->texturarum++] = *rupes->normales;
            m->tabula_normalium = (i32)statua->texturarum;
            m->vis_normalium = 1.0f;
        }
        si (rupes->physica && rupes->physica->pixela)
        {
            statua->texturae[statua->texturarum++] = *rupes->physica;
            m->tabula_physica = (i32)statua->texturarum;
            m->obscuratio = 1.0f;
        }
        m->repetit_s  = VERUM;
        m->repetit_t  = VERUM;
        m->proiecta   = rupes->tegula;
        m->mixtio     = rupes->mixtio > 1.0f ? rupes->mixtio : 0.0f;
    }

    /* nodi, retia, partes: acervi vacui partem non habent */
    partes = ZEPHYRUM;
    per (nodus = ZEPHYRUM; nodus < TERRENUM_STATUAE_NODI; nodus++)
    {
        StatuaNodus* nd    = &statua->nodi[nodus];
         StatuaRete* rete  = &statua->retia[nodus];

        memset(nd, ZEPHYRUM, magnitudo(*nd));
        nd->parens        = -I;
        nd->signa         = SIGNA_NODI[nodus];
        nd->rotatio.w     = 1.0f;
        nd->scala.x       = 1.0f;
        nd->scala.y       = 1.0f;
        nd->scala.z       = 1.0f;
        rete->pars_prima  = partes;
        rete->partium     = ZEPHYRUM;
        per (k = ZEPHYRUM; k < acervi; k++)
        {
            i32 nodus_acervi = k < ACERVUS_LONGE
                ? NODUS_ACERVI[k] : NODUS_LONGE;

            si (nodus_acervi != nodus || s.numerus[k] == ZEPHYRUM)
            {
                perge;
            }
            statua->partes[partes].index_primus  = s.initium[k];
            statua->partes[partes].indicum       = s.numerus[k];
            statua->partes[partes].materia       = (s32)k;
            partes++;
            rete->partium++;
        }
        nd->rete = rete->partium > ZEPHYRUM ? (s32)nodus : -I;
    }
    statua->retium   = TERRENUM_STATUAE_NODI;
    statua->partium  = partes;

    si (!_texturam_pingere(regio, clivi, medius, x0, z0, latus,
        altitudines, n, pixela, &statua->texturae[0], piscina))
    {
        redde NIHIL;
    }
    statua->unitates_mundi = VERUM;
    si (!statua_finire(statua, piscina))
    {
        redde NIHIL;
    }
    redde statua;
}

Statua*
terrenum_statuam_rupis_struere (
           constans TerrenumRegio* regio,
                              f32  x0,
                              f32  z0,
                              f32  latus,
                              f32  passus,
    constans TerrenumRupesMateria* rupes,
                          Piscina* piscina)
{
    redde _statuam_struere(regio, x0, z0, latus, passus, rupes, NIHIL,
        ZEPHYRUM, 0.0f, NIHIL, piscina);
}

Statua*
terrenum_statuam_lenis_struere (
           constans TerrenumRegio* regio,
                              f32  x0,
                              f32  z0,
                              f32  latus,
                              f32  passus,
    constans TerrenumRupesMateria* rupes,
                     constans f32* medius,
                          Piscina* piscina)
{
    redde _statuam_struere(regio, x0, z0, latus, passus, rupes, medius,
        ZEPHYRUM, 0.0f, NIHIL, piscina);
}

b32
terrenum_rupis_color_medius (
    constans TerrenumRupesMateria* rupes,
                              f32* rgb)
{
               f64 summa[III];
    memoriae_index n;
    memoriae_index j;
               i32 k;

    si (!_tegula_adest(rupes) || !rgb)
    {
        redde FALSUM;
    }
    n = (memoriae_index)rupes->color->latitudo * rupes->color->altitudo;
    si (n == ZEPHYRUM)
    {
        redde FALSUM;
    }
    memset(summa, ZEPHYRUM, magnitudo(summa));
    per (j = ZEPHYRUM; j < n; j++)
    {
        per (k = ZEPHYRUM; k < III; k++)
        {
            summa[k] += (f64)_lineare(
                (f32)rupes->color->pixela[j * IV + k]);
        }
    }
    per (k = ZEPHYRUM; k < III; k++)
    {
        rgb[k] = 255.0f * (f32)pow(summa[k] / (f64)n, 1.0 / 2.2);
    }
    redde VERUM;
}

Statua*
terrenum_statuam_longinquam_arboream_struere (
                constans TerrenumRegio* regio,
                                   f32  x0,
                                   f32  z0,
                                   f32  latus,
                                   i32  facies,
                                   i32  pixela,
                                   f32  demissio,
    constans TerrenumArboresLonginquae* arbores,
                               Piscina* piscina)
{
    TerrenumRegio nuda;

    si (!regio || facies < I || pixela < I || !(latus > 0.0f))
    {
        redde NIHIL;
    }
    nuda                   = *regio;
    nuda.sine_plano_aquae  = VERUM;
    redde _statuam_struere(&nuda, x0, z0, latus, latus / (f32)facies,
        NIHIL, NIHIL, pixela, demissio, arbores, piscina);
}

Statua*
terrenum_statuam_longinquam_struere (
    constans TerrenumRegio* regio,
                       f32  x0,
                       f32  z0,
                       f32  latus,
                       i32  facies,
                       i32  pixela,
                       f32  demissio,
                   Piscina* piscina)
{
    redde terrenum_statuam_longinquam_arboream_struere(regio, x0, z0,
        latus, facies, pixela, demissio, NIHIL, piscina);
}
