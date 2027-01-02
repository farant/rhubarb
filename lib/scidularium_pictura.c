/* scidularium_pictura.c - vide scidularium_pictura.h */

#include "scidularium_pictura.h"
#include "scidularium_umbratores.h"
#include <math.h>
#include <string.h>

#define PI                  3.14159265f
#define UMBRAE_LATUS        2048
#define UMBRAE_DIMIDIUM     36.0f       /* cm a medio */
#define UMBRAE_PROFUNDITAS  60.0f
#define TABULAE_LATITUDO    19.8f
#define PANNI_RECESSUS      0.85f   /* corium circa chartam */
#define TABULAE_DIMIDIUM    12.2f
/* latus dorsi intro recedit: libro clauso aliter in eodem plano ac
 * facies tabulae iaceret, et colores inter se certarent */
#define DORSI_RECESSUS      0.42f
#define ANULI_TUBUS         0.13f
#define RETICULI_COLUMNAE   XXXII
#define RETICULI_ORDINES    VI
#define MENSAE_DIMIDIUM     260.0f
#define HEBETUDINIS_PARS    V           /* meta hebes / fenestra */
#define ALTITUDO_SCIDULAE   0.034f      /* super medium folii */
#define ALTITUDO_POSTERIOR  0.022f
#define ALTITUDO_VACUAE     0.010f
#define ALTITUDO_PELLICULAE 0.060f
#define POSTERIOR_X         0.30f
#define POSTERIOR_Z         0.24f
#define CRASSITUDO_SCIDULAE 0.05f
#define STRATA_ORAE         X

#define GENUS_SCIDULA       0.0f
#define GENUS_ELECTIO       1.0f
#define GENUS_PELLICULA     2.0f
#define GENUS_ORA           4.0f
#define GENUS_MENSA         5.0f

/* res solidae */
#define CORPUS_CORIUM       0.0f
#define CORPUS_FERRUM       1.0f
#define CORPUS_PANNUS       2.0f
#define CORPUS_PANNUS_VERSUS 2.2f   /* charta per speculum */
#define CORPUS_TEGUMENTUM   3.0f    /* frons cum typario */
#define CORPUS_DORSUM       4.0f

/* dorsum: tumor, nervi (ut in umbratore: z = 0, +-4, +-8) */
#define DORSI_TUMOR         0.55f
#define DORSI_NERVUS        0.20f
#define DORSI_NERVI_LATUS   0.42f
#define DORSI_COLUMNAE      XXVIII
#define DORSI_ORDINES       CCXLIV  /* millimetra */

/* typarium et titulus in tegumento, centimetra a medio tabulae */
#define TYPARII_DIMIDIUM    8.70f
#define TYPARII_LATUS       6.60f   /* latitudo dimidia maxima */
#define TYPARII_Z           0.85f
#define TITULI_Z            (-9.45f)
#define TITULI_DIMIDIUM     1.40f

nomen UmbratorScidulariumluxQuadrum    Quadrum;
nomen UmbratorScidulariumfoliumPropria FoliumPropria;
nomen UmbratorScidulariumcorpusPropria CorpusPropria;

nomen structura {
    f32 locus[III];
    f32 normalis[III];
} Vertex;

nomen structura {
      Vertex* vertices;
         i32* indices;
         i32  verticum;
         i32  indicum;
} Structura;

hic_manens constans PictrixTextura NULLA = { ZEPHYRUM };


/* ==================================================
 * Formae solidae
 * ================================================== */

interior b32
_structuram_parare (
    Structura* s,
          i32  verticum,
          i32  indicum,
      Piscina* piscina)
{
    s->vertices  = (Vertex*)piscina_conari_allocare(piscina,
        (memoriae_index)verticum * magnitudo(Vertex));
    s->indices   = (i32*)piscina_conari_allocare(piscina,
        (memoriae_index)indicum * magnitudo(i32));
    s->verticum  = ZEPHYRUM;
    s->indicum   = ZEPHYRUM;
    redde s->vertices && s->indices;
}

interior vacuum
_cellas_iungere (
    Structura* s,
          i32  basis,
          i32  ordines,
          i32  columnae)
{
    i32 j;
    i32 i;

    per (j = ZEPHYRUM; j < ordines; j++)
    {
        per (i = ZEPHYRUM; i < columnae; i++)
        {
            i32  a = basis + j * (columnae + I) + i;
            i32* p = s->indices + s->indicum;

            p[ZEPHYRUM]  = a;
            p[I]         = a + I;
            p[II]        = a + columnae + I;
            p[III]       = a + I;
            p[IV]        = a + columnae + II;
            p[V]         = a + columnae + I;
            s->indicum   += VI;
        }
    }
}

/* cista angulis rotundis, media in origine */
interior b32
_cistam_struere (
    Structura* s,
          f32  dimidium_x,
          f32  dimidium_y,
          f32  dimidium_z,
          f32  radius,
      Piscina* piscina)
{
    constans i32 n = VII;       /* IV gradus per angulum */
             i32 facies;
             i32 i;
             i32 j;

    si (!_structuram_parare(s, VI * (n + I) * (n + I), VI * n * n * VI,
        piscina))
    {
        redde FALSUM;
    }
    per (facies = ZEPHYRUM; facies < VI; facies++)
    {
        i32 basis  = s->verticum;
        i32 axis   = facies >> I;
        f32 latus  = facies & I ? 1.0f : -1.0f;

        per (j = ZEPHYRUM; j <= n; j++)
        {
            per (i = ZEPHYRUM; i <= n; i++)
            {
                hic_manens constans f32 GRADUS[VIII] = { -1.0f,
                    -0.577f, -0.268f, 0.0f, 0.0f, 0.268f, 0.577f,
                    1.0f };
                Vertex* v = &s->vertices[s->verticum++];
                   f32  d[III];
                   f32  h[III];
                   f32  m;
                   i32  k;
                   b32  pos[III];

                d[axis]                 = latus;
                d[(axis + I) % III]     = GRADUS[i];
                d[(axis + II) % III]    = GRADUS[j];
                pos[axis]               = latus > 0.0f;
                pos[(axis + I) % III]   = i >= IV;
                pos[(axis + II) % III]  = j >= IV;
                h[ZEPHYRUM]             = dimidium_x;
                h[I]                    = dimidium_y;
                h[II]                   = dimidium_z;
                m = (f32)sqrt((f64)(d[ZEPHYRUM] * d[ZEPHYRUM] + d[I]
                    * d[I] + d[II] * d[II]));
                per (k = ZEPHYRUM; k < III; k++)
                {
                    v->normalis[k]  = d[k] / m;
                    v->locus[k]     = (pos[k] ? h[k] - radius : radius
                        - h[k]) + radius * v->normalis[k];
                }
            }
        }
        _cellas_iungere(s, basis, n, n);
    }
    redde VERUM;
}

/* altitudo corii in dorso super tabulam; x, z centimetra */
interior f32
_tumor_dorsi (
    f32 x,
    f32 z)
{
    f32 u = x / LIBRI_DORSI_DIMIDIUM;
    f32 k = (f32)floor((f64)(z / 4.0f + 0.5f));
    f32 d;
    f32 y;

    k = k > 2.0f ? 2.0f : k < -2.0f ? -2.0f : k;
    d = (z - k * 4.0f) / DORSI_NERVI_LATUS;
    u = u * u > 1.0f ? 1.0f : u * u;
    y = DORSI_TUMOR * (f32)sqrt((f64)(1.0f - u));
    d = d * d;
    si (d < 1.0f)
    {
        y += DORSI_NERVUS * (1.0f - d * d) * (1.0f - u * u);
    }
    /* capita rotunda */
    d = (f32)fabs((f64)z) - (TABULAE_DIMIDIUM - 0.35f);
    si (d > 0.0f)
    {
        d /= 0.35f;
        d = d > 1.0f ? 1.0f : d;
        y  = (y + LIBRI_TABULAE_CRASSITUDO) * (f32)sqrt((f64)(1.0f - d
            * d)) - LIBRI_TABULAE_CRASSITUDO;
    }
    redde y;
}

/* dorsum tumidum cum nervis; pars interior plana */
interior b32
_dorsum_struere (
    Structura* s,
      Piscina* piscina)
{
    constans i32 n = DORSI_COLUMNAE;
    constans i32 m = DORSI_ORDINES;
             f32 c = LIBRI_TABULAE_CRASSITUDO * 0.5f;
             i32 basis;
             i32 i;
             i32 j;

    si (!_structuram_parare(s, (n + I) * (m + I) + IV, (n * m + I) * VI,
        piscina))
    {
        redde FALSUM;
    }
    per (j = ZEPHYRUM; j <= m; j++)
    {
        f32 z = ((f32)j / (f32)m * 2.0f - 1.0f) * TABULAE_DIMIDIUM;

        per (i = ZEPHYRUM; i <= n; i++)
        {
            /* densius ad oras; columnae extremae latera faciunt */
               f32  a = ((f32)i - 1.0f) / (f32)(n - II);
               f32  e = 0.01f;
            Vertex* v = &s->vertices[s->verticum++];
               f32  x;
               f32  dx;
               f32  dz;

            a = a < 0.0f ? 0.0f : a > 1.0f ? 1.0f : a;
            x = -LIBRI_DORSI_DIMIDIUM * (f32)cos((f64)(a * PI));
            dx = (_tumor_dorsi(x + e, z) - _tumor_dorsi(x - e, z))
                / (2.0f * e);
            dz = (_tumor_dorsi(x, z + e) - _tumor_dorsi(x, z - e))
                / (2.0f * e);
            dx = dx > 8.0f ? 8.0f : dx < -8.0f ? -8.0f : dx;
            dz = dz > 8.0f ? 8.0f : dz < -8.0f ? -8.0f : dz;
            si (i == ZEPHYRUM || i == n)
            {
                x   += i == ZEPHYRUM ? DORSI_RECESSUS : -DORSI_RECESSUS;
                dx  = i == ZEPHYRUM ? 8.0f : -8.0f;
            }
            a = (f32)sqrt((f64)(1.0f + dx * dx + dz * dz));
            v->locus[ZEPHYRUM] = x;
            v->locus[I]            = i == ZEPHYRUM || i == n ? -c : c
                + _tumor_dorsi(x, z);
            v->locus[II]           = z;
            v->normalis[ZEPHYRUM]  = -dx / a;
            v->normalis[I]         = 1.0f / a;
            v->normalis[II]        = -dz / a;
            si (i == ZEPHYRUM || i == n)
            {
                /* latus obliquum: foras et introrsus */
                v->normalis[ZEPHYRUM]  = i == ZEPHYRUM ? -0.64f : 0.64f;
                v->normalis[I]         = -0.77f;
                v->normalis[II]        = 0.0f;
            }
        }
    }
    _cellas_iungere(s, ZEPHYRUM, m, n);
    basis = s->verticum;
    per (i = ZEPHYRUM; i < IV; i++)
    {
        Vertex* v = &s->vertices[s->verticum++];

        memset(v, ZEPHYRUM, magnitudo(*v));
        v->locus[ZEPHYRUM] = (LIBRI_DORSI_DIMIDIUM - DORSI_RECESSUS)
            * (i & I ? -1.0f : 1.0f);
        v->locus[I]         = -c;
        v->locus[II]        = i & II ? TABULAE_DIMIDIUM
            : -TABULAE_DIMIDIUM;
        v->normalis[I]      = -1.0f;
    }
    _cellas_iungere(s, basis, I, I);
    redde VERUM;
}

/* anulus in plano xy */
interior b32
_anulum_struere (
    Structura* s,
          f32  radius,
          f32  tubus,
      Piscina* piscina)
{
    constans i32 n = LXIV;
    constans i32 m = XVI;
             i32 i;
             i32 j;

    si (!_structuram_parare(s, (n + I) * (m + I), n * m * VI, piscina))
    {
        redde FALSUM;
    }
    per (j = ZEPHYRUM; j <= n; j++)
    {
        f64 a = (f64)j * 2.0 * 3.14159265358979 / (f64)n;

        per (i = ZEPHYRUM; i <= m; i++)
        {
               f64  b = (f64)i * 2.0 * 3.14159265358979 / (f64)m;
            Vertex* v = &s->vertices[s->verticum++];

            v->normalis[ZEPHYRUM]  = (f32)(cos(a) * cos(b));
            v->normalis[I]         = (f32)(sin(a) * cos(b));
            v->normalis[II]        = (f32)sin(b);
            v->locus[ZEPHYRUM]     = (f32)cos(a) * radius + tubus
                * v->normalis[ZEPHYRUM];
            v->locus[I]            = (f32)sin(a) * radius + tubus
                * v->normalis[I];
            v->locus[II]           = tubus * v->normalis[II];
        }
    }
    _cellas_iungere(s, ZEPHYRUM, n, m);
    redde VERUM;
}

interior b32
_formam_mittere (
    ScidulariumPictura* p,
      ScidulariumForma* f,
    constans Structura* s)
{
    f->vertices  = pictrix_copiam_creare(p->pictrix,
        "scidularium.vertices", PICTRIX_COPIA_VERTICUM, s->vertices,
        s->verticum * (i32)magnitudo(Vertex), FALSUM);
    f->indices   = pictrix_copiam_creare(p->pictrix,
        "scidularium.indices", PICTRIX_COPIA_INDICUM, s->indices,
        s->indicum * (i32)magnitudo(i32), FALSUM);
    f->numerus   = s->indicum;
    redde f->vertices.ansa != ZEPHYRUM && f->indices.ansa != ZEPHYRUM;
}

interior b32
_solidum_struere (
    ScidulariumPictura* p,
                   i32  solidum,
             Structura* s)
{
    f32 crassitudo = LIBRI_TABULAE_CRASSITUDO * 0.5f;

    commutatio (solidum)
    {
        casus SCIDULARII_SOLIDUM_TABULA:
        {
            redde _cistam_struere(s, TABULAE_LATITUDO * 0.5f,
                crassitudo, TABULAE_DIMIDIUM, 0.14f, p->piscina);
        }
        casus SCIDULARII_SOLIDUM_DORSUM:
        {
            redde _dorsum_struere(s, p->piscina);
        }
        casus SCIDULARII_SOLIDUM_PANNUS:
        {
            redde _cistam_struere(s, TABULAE_LATITUDO * 0.5f
                - PANNI_RECESSUS, 0.03f, TABULAE_DIMIDIUM
                - PANNI_RECESSUS, 0.03f, p->piscina);
        }
        casus SCIDULARII_SOLIDUM_PANNUS_DORSI:
        {
            redde _cistam_struere(s, LIBRI_DORSI_DIMIDIUM
                - DORSI_RECESSUS - 0.02f,
                0.03f, TABULAE_DIMIDIUM - PANNI_RECESSUS, 0.03f,
                p->piscina);
        }
        casus SCIDULARII_SOLIDUM_REGULA:
        {
            redde _cistam_struere(s, 0.95f, 0.14f, 9.4f, 0.12f,
                p->piscina);
        }
        ordinarius:
        {
            redde _anulum_struere(s, 1.75f, ANULI_TUBUS, p->piscina);
        }
    }
}

/* reticulum [0, I] x [0, I] foliorum */
interior b32
_reticulum_struere (
    ScidulariumPictura* p)
{
    Structura s;
          f32 v[(RETICULI_COLUMNAE + I) * (RETICULI_ORDINES + I)][II];
          i32 i;
          i32 j;
          i32 n = ZEPHYRUM;

    si (!_structuram_parare(&s, I, RETICULI_COLUMNAE * RETICULI_ORDINES
        * VI, p->piscina))
    {
        redde FALSUM;
    }
    per (j = ZEPHYRUM; j <= RETICULI_ORDINES; j++)
    {
        per (i = ZEPHYRUM; i <= RETICULI_COLUMNAE; i++)
        {
            v[n][ZEPHYRUM]  = (f32)i / (f32)RETICULI_COLUMNAE;
            v[n][I]         = (f32)j / (f32)RETICULI_ORDINES;
            n++;
        }
    }
    _cellas_iungere(&s, ZEPHYRUM, RETICULI_ORDINES, RETICULI_COLUMNAE);
    p->reticulum.vertices  = pictrix_copiam_creare(p->pictrix,
        "scidularium.reticulum", PICTRIX_COPIA_VERTICUM, v,
        (i32)magnitudo(v), FALSUM);
    p->reticulum.indices   = pictrix_copiam_creare(p->pictrix,
        "scidularium.reticuli_indices", PICTRIX_COPIA_INDICUM,
        s.indices, s.indicum * (i32)magnitudo(i32), FALSUM);
    p->reticulum.numerus   = s.indicum;
    redde p->reticulum.vertices.ansa != ZEPHYRUM
        && p->reticulum.indices.ansa != ZEPHYRUM;
}


/* ==================================================
 * Creatio
 * ================================================== */

interior PictrixApparatus
_apparatum_folii (
     ScidulariumPictura* p,
     constans character* titulus,
                    i32  mixtio,
                    i32  profunditas)
{
    PictrixApparatusDescriptio d;

    memset(&d, ZEPHYRUM, magnitudo(d));
    d.titulus                    = titulus;
    d.fons_hlsl                  = UMBRATOR_SCIDULARII_FOLIUM_HLSL;
    d.fons_metal                 = UMBRATOR_SCIDULARII_FOLIUM_METAL;
    d.attributa[ZEPHYRUM].forma  = PICTRIX_FORMA_F32_II;
    d.attributorum               = I;
    d.gressus                    = (i32)(II * magnitudo(f32));
    d.mixtio                     = mixtio;
    d.profunditas                = profunditas;
    d.facies                     = PICTRIX_FACIES_AMBAE;
    redde pictrix_apparatum_creare(p->pictrix, &d);
}

interior b32
_apparatus_creare (
    ScidulariumPictura* p)
{
    PictrixApparatusDescriptio d;

    p->folia      = _apparatum_folii(p, "scidularium.folia",
        PICTRIX_MIXTIO_NULLA, PICTRIX_PROFUNDITAS_PROBAT_SCRIBIT);
    p->perspicua  = _apparatum_folii(p, "scidularium.perspicua",
        PICTRIX_MIXTIO_ALPHA, PICTRIX_PROFUNDITAS_PROBAT);
    p->propinqua  = _apparatum_folii(p, "scidularium.propinqua",
        PICTRIX_MIXTIO_ALPHA, PICTRIX_PROFUNDITAS_NULLA);
    memset(&d, ZEPHYRUM, magnitudo(d));
    d.titulus                    = "scidularium.solida";
    d.fons_hlsl                  = UMBRATOR_SCIDULARII_CORPUS_HLSL;
    d.fons_metal                 = UMBRATOR_SCIDULARII_CORPUS_METAL;
    d.attributa[ZEPHYRUM].forma  = PICTRIX_FORMA_F32_III;
    d.attributa[I].forma         = PICTRIX_FORMA_F32_III;
    d.attributa[I].offset        = (i32)(III * magnitudo(f32));
    d.attributorum               = II;
    d.gressus                    = (i32)magnitudo(Vertex);
    d.profunditas                = PICTRIX_PROFUNDITAS_PROBAT_SCRIBIT;
    p->solida                     = pictrix_apparatum_creare(p->pictrix,
        &d);
    memset(&d, ZEPHYRUM, magnitudo(d));
    d.titulus     = "scidularium.foci";
    d.fons_hlsl   = UMBRATOR_SCIDULARII_FOCI_HLSL;
    d.fons_metal  = UMBRATOR_SCIDULARII_FOCI_METAL;
    p->foci       = pictrix_apparatum_creare(p->pictrix, &d);
    redde p->folia.ansa != ZEPHYRUM
        && p->perspicua.ansa != ZEPHYRUM
        && p->propinqua.ansa != ZEPHYRUM
        && p->solida.ansa != ZEPHYRUM
        && p->foci.ansa != ZEPHYRUM;
}

interior PictrixCopia
_quadrum_creare (
     ScidulariumPictura* p,
     constans character* titulus)
{
    redde pictrix_copiam_creare(p->pictrix, titulus,
        PICTRIX_COPIA_PARAMETRORUM, NIHIL, (i32)magnitudo(Quadrum),
        VERUM);
}

b32
scidularium_picturam_creare (
    ScidulariumPictura* p,
               Pictrix* pictrix,
               Piscina* piscina)
{
    Structura s;
          i32 k;

    memset(p, ZEPHYRUM, magnitudo(*p));
    p->pictrix = pictrix;
    p->piscina = piscina;
    per (k = ZEPHYRUM; k < SCIDULARII_SOLIDA; k++)
    {
        si (   !_solidum_struere(p, k, &s)
            || !_formam_mittere(p, &p->formae[k], &s))
        {
            redde FALSUM;
        }
    }
    p->quadrum            = _quadrum_creare(p, "scidularium.quadrum");
    p->quadrum_umbrae     = _quadrum_creare(p, "scidularium.umbrae");
    p->quadrum_fenestrae  = _quadrum_creare(p, "scidularium.fenestra");
    p->umbra = pictrix_metam_creare(pictrix, "scidularium.umbra",
        UMBRAE_LATUS, UMBRAE_LATUS, PICTRIX_META_PROFUNDITAS);
    redde p->umbra.ansa != ZEPHYRUM
        && p->quadrum.ansa != ZEPHYRUM
        && p->quadrum_umbrae.ansa != ZEPHYRUM
        && p->quadrum_fenestrae.ansa != ZEPHYRUM
        && _reticulum_struere(p)
        && _apparatus_creare(p);
}

interior PictrixTextura
_materiam_mittere (
    ScidulariumPictura* p,
        constans Imago* imago,
                   i32  forma)
{
    redde pictrix_texturam_creare(p->pictrix, "scidularium.materia",
        imago->latitudo, imago->altitudo, forma, VERUM,
        (constans i32*)(constans vacuum*)imago->pixela);
}

b32
scidularium_materias_creare (
    ScidulariumPictura* p,
               Piscina* officina)
{
    ScidulariumMateria m;
                 Imago corium;
                   i32 k;

    piscina_vacare(officina);
    si (!scidularium_corium_generare(officina, &corium))
    {
        redde FALSUM;
    }
    p->corium = _materiam_mittere(p, &corium, PICTRIX_TEXTURA_RGBA8);
    per (k = ZEPHYRUM; k < SCIDULARII_MENSAE; k++)
    {
        piscina_vacare(officina);
        si (!(k == SCIDULARII_MENSA_LIGNUM
            ? scidularium_lignum_generare(officina, &m)
            : scidularium_tofum_generare(officina, &m)))
        {
            redde FALSUM;
        }
        p->mensae[k][ZEPHYRUM] = _materiam_mittere(p, &m.color,
            PICTRIX_TEXTURA_RGBA8_SRGB);
        p->mensae[k][I] = _materiam_mittere(p, &m.normales,
            PICTRIX_TEXTURA_RGBA8);
    }
    p->mensarum = SCIDULARII_MENSAE;
    redde VERUM;
}

b32
scidularium_mensam_addere (
             ScidulariumPictura* p,
    constans ScidulariumMateria* m,
                            b32  mixta)
{
    PictrixTextura* mensa;

    si (p->mensarum >= SCIDULARII_MENSAE + SCIDULARII_MENSAE_ADDITAE)
    {
        redde FALSUM;
    }
    p->mensae_mixtae[p->mensarum - SCIDULARII_MENSAE] = mixta;
    mensa = p->mensae[p->mensarum];
    mensa[ZEPHYRUM]  = _materiam_mittere(p, &m->color,
        PICTRIX_TEXTURA_RGBA8_SRGB);
    mensa[I] = _materiam_mittere(p, &m->normales,
        PICTRIX_TEXTURA_RGBA8);
    p->mensarum++;
    redde mensa[ZEPHYRUM].ansa != ZEPHYRUM && mensa[I].ansa != ZEPHYRUM;
}

interior vacuum
_texturam_solvere (
    ScidulariumPictura* p,
        PictrixTextura* t)
{
    si (t->ansa != ZEPHYRUM)
    {
        pictrix_texturam_solvere(p->pictrix, *t);
    }
    t->ansa = ZEPHYRUM;
}

interior vacuum
_copiam_solvere (
    ScidulariumPictura* p,
          PictrixCopia  copia)
{
    si (copia.ansa != ZEPHYRUM)
    {
        pictrix_copiam_solvere(p->pictrix, copia);
    }
}

interior vacuum
_apparatum_solvere (
    ScidulariumPictura* p,
      PictrixApparatus  apparatus)
{
    si (apparatus.ansa != ZEPHYRUM)
    {
        pictrix_apparatum_solvere(p->pictrix, apparatus);
    }
}

interior vacuum
_metas_solvere (
    ScidulariumPictura* p)
{
    _texturam_solvere(p, &p->color);
    _texturam_solvere(p, &p->profunditas);
    _texturam_solvere(p, &p->hebetes[ZEPHYRUM]);
    _texturam_solvere(p, &p->hebetes[I]);
}

vacuum
scidularium_mensas_additas_solvere (
    ScidulariumPictura* p)
{
    i32 k;

    per (k = SCIDULARII_MENSAE; k < p->mensarum; k++)
    {
        _texturam_solvere(p, &p->mensae[k][ZEPHYRUM]);
        _texturam_solvere(p, &p->mensae[k][I]);
    }
    p->mensarum = SCIDULARII_MENSAE;
}

vacuum
scidularium_picturam_solvere (
    ScidulariumPictura* p)
{
    i32 k;

    si (!p->pictrix)
    {
        redde;
    }
    _metas_solvere(p);
    _texturam_solvere(p, &p->umbra);
    _texturam_solvere(p, &p->corium);
    scidularium_mensas_additas_solvere(p);
    per (k = ZEPHYRUM; k < SCIDULARII_MENSAE; k++)
    {
        _texturam_solvere(p, &p->mensae[k][ZEPHYRUM]);
        _texturam_solvere(p, &p->mensae[k][I]);
    }
    per (k = ZEPHYRUM; k < SCIDULARII_SOLIDA; k++)
    {
        _copiam_solvere(p, p->formae[k].vertices);
        _copiam_solvere(p, p->formae[k].indices);
    }
    _copiam_solvere(p, p->reticulum.vertices);
    _copiam_solvere(p, p->reticulum.indices);
    _copiam_solvere(p, p->quadrum);
    _copiam_solvere(p, p->quadrum_umbrae);
    _copiam_solvere(p, p->quadrum_fenestrae);
    _apparatum_solvere(p, p->folia);
    _apparatum_solvere(p, p->perspicua);
    _apparatum_solvere(p, p->propinqua);
    _apparatum_solvere(p, p->solida);
    _apparatum_solvere(p, p->foci);
    memset(p, ZEPHYRUM, magnitudo(*p));
}

interior b32
_metas_aptare (
    ScidulariumPictura* p,
                   i32  latitudo,
                   i32  altitudo)
{
    f32 scala = (f32)sqrt((f64)(SCIDULARII_PIXELA_MAXIMA
        / ((f32)latitudo * (f32)altitudo)));
    i32 l;
    i32 a;
    i32 k;

    scala  = scala > 2.0f ? 2.0f : scala < 1.0f ? 1.0f : scala;
    l      = (i32)((f32)latitudo * scala + 0.5f);
    a      = (i32)((f32)altitudo * scala + 0.5f);
    si (   p->color.ansa != ZEPHYRUM && p->latitudo == l
        && p->altitudo   == a)
    {
        redde VERUM;
    }
    _metas_solvere(p);
    p->latitudo = l;
    p->altitudo = a;
    p->color        = pictrix_metam_creare(p->pictrix,
        "scidularium.color", l, a, PICTRIX_META_RGBA16F);
    p->profunditas  = pictrix_metam_creare(p->pictrix,
        "scidularium.profunditas", l, a, PICTRIX_META_PROFUNDITAS);
    per (k = ZEPHYRUM; k < II; k++)
    {
        p->hebetes[k] = pictrix_metam_creare(p->pictrix,
            "scidularium.hebes", latitudo / HEBETUDINIS_PARS + I,
            altitudo / HEBETUDINIS_PARS + I, PICTRIX_META_RGBA16F);
    }
    redde p->color.ansa != ZEPHYRUM && p->profunditas.ansa != ZEPHYRUM
        && p->hebetes[ZEPHYRUM].ansa != ZEPHYRUM
        && p->hebetes[I].ansa != ZEPHYRUM;
}


/* ==================================================
 * Oculus
 * ================================================== */

interior StereometriaMatrix
_visus (
    StereometriaVector locus,
    StereometriaVector dexter,
    StereometriaVector sursum,
    StereometriaVector retro)
{
    StereometriaMatrix m = stereometria_identitas();

    m.e[ZEPHYRUM]  = dexter.x;
    m.e[IV]        = dexter.y;
    m.e[VIII]      = dexter.z;
    m.e[XII]       = -stereometria_productum(dexter, locus);
    m.e[I]         = sursum.x;
    m.e[V]         = sursum.y;
    m.e[IX]        = sursum.z;
    m.e[XIII]      = -stereometria_productum(sursum, locus);
    m.e[II]        = retro.x;
    m.e[VI]        = retro.y;
    m.e[X]         = retro.z;
    m.e[XIV]       = -stereometria_productum(retro, locus);
    redde m;
}

ScidulariumOculus
scidularium_oculum_ponere (
    StereometriaVector medium,
                   f32 gyrus,
                   f32 devexitas,
                   i32 latitudo,
                   i32 altitudo)
{
    ScidulariumOculus o;
                  f32 ratio  = altitudo > ZEPHYRUM ? (f32)latitudo
                      / (f32)altitudo : 1.0f;
                  f32 tangens = (f32)tan((f64)SCIDULARII_CAMPUS * 0.5);
                  f32 longe;
                  f32 late;

    o.retro   = stereometria_normalizare(stereometria_vector(
        devexitas * (f32)sin((f64)gyrus), 1.0f, devexitas
        * (f32)cos((f64)gyrus)));
    o.dexter = stereometria_vector((f32)cos((f64)gyrus), 0.0f,
        -(f32)sin((f64)gyrus));
    o.sursum = stereometria_crux(o.retro, o.dexter);
    /* liber apertus (XLIV x XXV) totus intra schirmum */
    longe  = 13.9f / tangens;
    late   = 22.8f / (tangens * ratio);
    longe  = late > longe ? late : longe;
    longe  *= 1.0f + 0.35f * (devexitas - 0.36f);
    o.locus   = stereometria_addere(medium, stereometria_scalare(
        o.retro, longe));
    o.proiectio = stereometria_multiplicare(
        stereometria_perspectiva_inversa(SCIDULARII_CAMPUS, ratio,
            1.0f), _visus(o.locus, o.dexter, o.sursum, o.retro));
    redde o;
}

b32
scidularium_proicere (
    constans ScidulariumOculus* oculus,
            StereometriaVector  punctum,
                           i32  latitudo,
                           i32  altitudo,
                           f32* x,
                           f32* y)
{
                   f32 w;
    StereometriaVector v = stereometria_punctum_transformare(
        oculus->proiectio, punctum, &w);

    si (!(w > 0.01f))
    {
        redde FALSUM;
    }
    *x = (v.x / w * 0.5f + 0.5f) * (f32)latitudo;
    *y = (0.5f - v.y / w * 0.5f) * (f32)altitudo;
    redde VERUM;
}

interior StereometriaMatrix
_ex_axibus (
    StereometriaVector x,
    StereometriaVector y,
    StereometriaVector z,
    StereometriaVector locus)
{
    StereometriaMatrix m = stereometria_identitas();

    m.e[ZEPHYRUM]  = x.x;
    m.e[I]         = x.y;
    m.e[II]        = x.z;
    m.e[IV]        = y.x;
    m.e[V]         = y.y;
    m.e[VI]        = y.z;
    m.e[VIII]      = z.x;
    m.e[IX]        = z.y;
    m.e[X]         = z.z;
    m.e[XII]       = locus.x;
    m.e[XIII]      = locus.y;
    m.e[XIV]       = locus.z;
    redde m;
}

StereometriaMatrix
scidularium_scidulae_mundus (
    constans Liber* liber,
               f32  latus,
               i32  locus)
{
             b32 tergum  = (locus / LIBRI_LOCULI & I) != ZEPHYRUM;
             f32 f       = tergum ? -1.0f : 1.0f;
             f32 s0;
             f32 s1;
             f32 z0;
             f32 z1;
    LiberPunctum p;

    liber_loculus(tergum, locus % LIBRI_LOCULI, &s0, &s1, &z0, &z1);
    p = liber_punctum(liber, locus / (LIBRI_LOCULI * II), (s0 + s1)
        * 0.5f, (z0 + z1) * 0.5f);
    redde _ex_axibus(stereometria_vector(p.dx * f, p.dy * f, 0.0f),
        stereometria_vector(-p.dy * f, p.dx * f, 0.0f),
        stereometria_vector(0.0f, 0.0f, 1.0f), stereometria_vector(p.x
        - p.dy * f * ALTITUDO_SCIDULAE + latus, p.y + p.dx * f
        * ALTITUDO_SCIDULAE, (z0 + z1) * 0.5f));
}


/* ==================================================
 * Pictiones
 * ================================================== */

nomen structura {
          ScidulariumPictura* p;
                PictrixCopia  quadrum;
            PictrixApparatus  folia;
                         b32  umbra;     /* transitus umbrae */
} Transitus;

interior vacuum
_quattuor (
    f32* meta,
    f32  a,
    f32  b,
    f32  c,
    f32  d)
{
    meta[ZEPHYRUM]  = a;
    meta[I]         = b;
    meta[II]        = c;
    meta[III]       = d;
}

/* @l: liber cuius typarium premitur; NIHIL: corpus planum */
interior vacuum
_solidum_pingere (
             constans Transitus* t,
                            i32  solidum,
    constans StereometriaMatrix* mundus,
                   constans f32* color,
                            f32  genus,
    constans ScidulariumLiberPictus* l)
{
    constans ScidulariumForma* f = &t->p->formae[solidum];
                CorpusPropria  propria;
                PictrixPictio  pictio;

    memset(&pictio, ZEPHYRUM, magnitudo(pictio));
    memset(&propria, ZEPHYRUM, magnitudo(propria));
    memcpy(propria.mundus, mundus->e, magnitudo(propria.mundus));
    memcpy(propria.color, color, III * magnitudo(f32));
    propria.varia[ZEPHYRUM]    = genus;
    pictio.apparatus           = t->p->solida;
    pictio.vertices            = f->vertices;
    pictio.indices             = f->indices;
    pictio.numerus             = f->numerus;
    pictio.trunci[ZEPHYRUM]    = t->quadrum;
    pictio.texturae[I]         = t->umbra ? NULLA : t->p->umbra;
    pictio.texturae[III]       = t->umbra ? NULLA : t->p->corium;
    pictio.captores[ZEPHYRUM]  = PICTRIX_CAPTOR_LINEARIS;
    pictio.captores[I]         = PICTRIX_CAPTOR_LINEARIS_REPETENS;
    si (l && genus < CORPUS_TEGUMENTUM)
    {
        /* folium unum: tota tabula tegitur, quod superat secatur */
        f32 h = TABULAE_DIMIDIUM - PANNI_RECESSUS;
        f32 x = TABULAE_LATITUDO * 0.5f - PANNI_RECESSUS;

        h = h * l->chartae_ratio < x ? x / l->chartae_ratio : h;
        _quattuor(propria.typus, h * l->chartae_ratio, h, 0.0f, 0.0f);
        propria.varia[I]           = 1.0f;
        pictio.texturae[ZEPHYRUM]  = l->charta;
    }
    alioquin si (l)
    {
        f32 h = TYPARII_DIMIDIUM;

        h = h * l->typarii_ratio > TYPARII_LATUS ? TYPARII_LATUS
            / l->typarii_ratio : h;
        _quattuor(propria.typus, h * l->typarii_ratio, h, TYPARII_Z,
            l->lineare ? 1.0f : 0.0f);
        _quattuor(propria.titulus, TITULI_DIMIDIUM * 4.0f,
            TITULI_DIMIDIUM, TITULI_Z, 0.0f);
        _quattuor(propria.modus, l->typarii_altitudo > ZEPHYRUM
            ? (f32)l->typarii_altitudo : 1.0f, l->pressura, 0.0f, 0.0f);
        propria.varia[I]              = l->typarium.ansa != ZEPHYRUM
            ? 1.0f : 0.0f;
        propria.varia[II]             = l->titulus.ansa != ZEPHYRUM
            ? 1.0f : 0.0f;
        pictio.texturae[ZEPHYRUM]     = l->typarium;
        propria.varia[III]            = l->ornamenta.ansa != ZEPHYRUM
            ? 1.0f : 0.0f;
        pictio.texturae[II] = l->titulus;
        pictio.texturae[IV] = l->ornamenta;
    }
    pictio.propria          = &propria;
    pictio.propria_mensura  = (i32)magnitudo(propria);
    (vacuum)pictrix_pingere(t->p->pictrix, &pictio, I);
}

interior vacuum
_folium_pingere (
          constans Transitus* t,
            PictrixApparatus  apparatus,
      constans FoliumPropria* propria,
              PictrixTextura  imago,
              PictrixTextura  relevum)
{
    PictrixPictio pictio;

    memset(&pictio, ZEPHYRUM, magnitudo(pictio));
    pictio.apparatus           = apparatus;
    pictio.vertices            = t->p->reticulum.vertices;
    pictio.indices             = t->p->reticulum.indices;
    pictio.numerus             = t->p->reticulum.numerus;
    pictio.trunci[ZEPHYRUM]    = t->quadrum;
    pictio.texturae[ZEPHYRUM]  = imago;
    pictio.texturae[I]         = t->umbra ? NULLA : t->p->umbra;
    pictio.texturae[II]        = relevum;
    pictio.captores[ZEPHYRUM]  = PICTRIX_CAPTOR_LINEARIS;
    pictio.captores[I]         = PICTRIX_CAPTOR_LINEARIS_REPETENS;
    pictio.propria             = propria;
    pictio.propria_mensura     = (i32)magnitudo(*propria);
    (vacuum)pictrix_pingere(t->p->pictrix, &pictio, I);
}

/* curva recta a (x, y) versus (dx, dy); s ab @initio, @latitudo */
interior vacuum
_rectam_ponere (
    FoliumPropria* f,
              f32  x,
              f32  y,
              f32  dx,
              f32  dy,
              f32  initium,
              f32  latitudo,
              f32  dimidium)
{
    i32 k;

    memset(f, ZEPHYRUM, magnitudo(*f));
    per (k = ZEPHYRUM; k < II * LIBRI_CURVAE_PUNCTA; k++)
    {
        f32 s = initium + latitudo * (f32)(k % LIBRI_CURVAE_PUNCTA)
            / (f32)(LIBRI_CURVAE_PUNCTA - I);

        _quattuor(f->curva[k], x + dx * s, y + dy * s, dx, dy);
    }
    f->mundus[ZEPHYRUM]    = 1.0f;
    f->mundus[V]           = 1.0f;
    f->mundus[X]           = 1.0f;
    f->mundus[XV]          = 1.0f;
    f->forma[III]          = initium;
    f->mensurae[ZEPHYRUM]  = latitudo / (f32)(LIBRI_CURVAE_PUNCTA - I);
    f->mensurae[I]         = dimidium;
    _quattuor(f->locus, initium, initium + latitudo, -dimidium,
        dimidium);
    f->forma[I]            = 1.0f;
}

/* folium libri: curva eius, sine loco */
interior vacuum
_curvam_ponere (
                      FoliumPropria* f,
    constans ScidulariumLiberPictus* l,
                                i32  folium)
{
    LiberPunctum puncta[LIBRI_CURVAE_PUNCTA];
             i32 k;
             i32 ora;

    memset(f, ZEPHYRUM, magnitudo(*f));
    per (ora = ZEPHYRUM; ora < II; ora++)
    {
        liber_curva(l->liber, folium, ora == ZEPHYRUM ? -1.0f : 1.0f,
            puncta);
        per (k = ZEPHYRUM; k < LIBRI_CURVAE_PUNCTA; k++)
        {
            _quattuor(f->curva[ora * LIBRI_CURVAE_PUNCTA + k],
                puncta[k].x, puncta[k].y, puncta[k].dx, puncta[k].dy);
        }
    }
    f->mundus[ZEPHYRUM]    = 1.0f;
    f->mundus[V]           = 1.0f;
    f->mundus[X]           = 1.0f;
    f->mundus[XV]          = 1.0f;
    f->mundus[XII]         = l->latus;
    f->forma[III]          = -LIBRI_FOLII_MARGO;
    f->mensurae[ZEPHYRUM]  = liber_curvae_gradus();
    f->mensurae[I]         = LIBRI_FOLII_DIMIDIUM;
    f->mensurae[III]       = (f32)folium * 3.7f;
}

interior vacuum
_scidulam_ponere (
    FoliumPropria* f,
              b32  tergum,
              i32  loculus,
              f32  altitudo,
              f32  ds,
              f32  dz,
              b32  lamina)
{
    f32 latus = tergum ? -1.0f : 1.0f;

    liber_loculus(tergum, loculus, &f->locus[ZEPHYRUM], &f->locus[I],
        &f->locus[II], &f->locus[III]);
    f->locus[ZEPHYRUM]  += ds * latus;
    f->locus[I]         += ds * latus;
    f->locus[II]        += dz;
    f->locus[III]       += dz;
    f->forma[ZEPHYRUM]  = altitudo * latus;
    f->forma[I]         = latus;
    f->forma[II]        = 0.30f;
    f->mensurae[II]     = GENUS_SCIDULA;
    _quattuor(f->color, 1.0f, 1.0f, 1.0f, lamina ? 1.0f : 0.0f);
}

interior vacuum
_scidulas_pingere (
                 constans Transitus* t,
    constans ScidulariumLiberPictus* l,
                                i32  folium)
{
    FoliumPropria f;
              i32 pagina;
              i32 k;

    _curvam_ponere(&f, l, folium);
    per (pagina = ZEPHYRUM; pagina < II; pagina++)
    {
        per (k = ZEPHYRUM; k < LIBRI_LOCULI; k++)
        {
            i32 locus = (folium * II + pagina) * LIBRI_LOCULI + k;
            i32 aliud = (folium * II + I - pagina) * LIBRI_LOCULI
                + (k ^ I);
            b32 extracta = l->absens == locus
                || l->frontes[locus].ansa == ZEPHYRUM;
            f32 u = l->permutatus == locus ? l->permutatio : 0.0f;

            si (extracta)
            {
                /* loculus vacuus: charta cinerea, si quid in eo aut
                 * post eum est */
                si (   l->vacuae[locus].ansa  != ZEPHYRUM
                    || l->frontes[aliud].ansa != ZEPHYRUM)
                {
                    _scidulam_ponere(&f, pagina == I, k,
                        ALTITUDO_VACUAE, 0.0f, 0.0f, FALSUM);
                    _folium_pingere(t, t->folia, &f,
                        l->vacuae[locus].ansa != ZEPHYRUM
                        ? l->vacuae[locus] : l->vacuae[aliud], NULLA);
                }
                si (l->posteriores[locus].ansa == ZEPHYRUM)
                {
                    perge;
                }
            }
            si (l->posteriores[locus].ansa != ZEPHYRUM)
            {
                _scidulam_ponere(&f, pagina == I, k, ALTITUDO_POSTERIOR,
                    POSTERIOR_X * (1.0f - u), -POSTERIOR_Z * (1.0f - u),
                    l->laminae[locus]);
                _folium_pingere(t, t->folia, &f, l->posteriores[locus],
                    NULLA);
            }
            si (!extracta)
            {
                _scidulam_ponere(&f, pagina == I, k, ALTITUDO_SCIDULAE,
                    POSTERIOR_X * u, -POSTERIOR_Z * u - 1.5f
                    * (f32)sin((f64)(u * PI)), l->laminae[locus]);
                _folium_pingere(t, t->folia, &f, l->frontes[locus],
                    NULLA);
            }
        }
    }
}

/* tabula tegumenti cum panno: a cardine (x, y) versus angulum */
interior vacuum
_tabulam_pingere (
                 constans Transitus* t,
    constans ScidulariumLiberPictus* l,
                                f32  x,
                                f32  y,
                                f32  angulus,
                                b32  dorsum,
                                b32  frons)
{
    hic_manens constans f32 PANNUS[III] = {
        0.060f, 0.052f, 0.046f
    };
    hic_manens constans f32 FERRUM[III] = {
        0.800f, 0.810f, 0.840f
    };
     StereometriaVector d = stereometria_vector((f32)cos((f64)angulus),
         (f32)sin((f64)angulus), 0.0f);
     StereometriaVector n = stereometria_vector(-d.y, d.x, 0.0f);
     StereometriaVector c;
     StereometriaMatrix m;
                    f32 h = dorsum ? LIBRI_DORSI_DIMIDIUM
                        : TABULAE_LATITUDO * 0.5f + 0.06f;

    c = stereometria_addere(stereometria_vector(x + l->latus, y, 0.0f),
        stereometria_scalare(d, h));
    m = _ex_axibus(d, n, stereometria_vector(0.0f, 0.0f, 1.0f),
        stereometria_subtrahere(c, stereometria_scalare(n,
        LIBRI_TABULAE_CRASSITUDO * 0.5f)));
    _solidum_pingere(t, dorsum ? SCIDULARII_SOLIDUM_DORSUM
        : SCIDULARII_SOLIDUM_TABULA, &m, l->corium,
        dorsum ? CORPUS_DORSUM : frons ? CORPUS_TEGUMENTUM
        : CORPUS_CORIUM, dorsum || frons ? l : NIHIL);
    m = _ex_axibus(d, n, stereometria_vector(0.0f, 0.0f, 1.0f),
        stereometria_subtrahere(c, stereometria_scalare(n,
        LIBRI_TABULAE_CRASSITUDO + 0.005f)));
    /* ubi charta est, dorsum intus corium ostendit */
    si (!dorsum || l->charta.ansa == ZEPHYRUM)
    {
        _solidum_pingere(t, dorsum ? SCIDULARII_SOLIDUM_PANNUS_DORSI
            : SCIDULARII_SOLIDUM_PANNUS, &m, PANNUS, dorsum || frons
            ? CORPUS_PANNUS : CORPUS_PANNUS_VERSUS, !dorsum
            && l->charta.ansa != ZEPHYRUM ? l : NIHIL);
    }
    si (dorsum)
    {
        m = _ex_axibus(d, n, stereometria_vector(0.0f, 0.0f, 1.0f),
            stereometria_subtrahere(c, stereometria_scalare(n,
            LIBRI_TABULAE_CRASSITUDO + 0.13f)));
        _solidum_pingere(t, SCIDULARII_SOLIDUM_REGULA, &m, FERRUM,
            CORPUS_FERRUM, NIHIL);
    }
}

interior f32
_angulus_tabulae (
    constans Liber* l)
{
    redde PI * l->tegumentum;
}

interior vacuum
_solida_libri_pingere (
                 constans Transitus* t,
    constans ScidulariumLiberPictus* l)
{
    hic_manens constans f32 FERRUM[III] = { 0.88f, 0.89f, 0.92f };
         StereometriaMatrix m;
                        f32 dorsum = PI * 0.5f * (1.0f
                            + l->liber->tegumentum);
                    f32 x;
                    f32 y;
                    f32 radius;
                    i32 k;

    /* tabula posterior: interior pars sursum spectat, ergo angulus a
     * PI inversus: ex cardine exteriore retro */
    _tabulam_pingere(t, l, LIBRI_DORSI_DIMIDIUM + TABULAE_LATITUDO
        + 0.12f, 0.0f, PI, FALSUM, FALSUM);
    _tabulam_pingere(t, l, LIBRI_DORSI_DIMIDIUM, 0.0f, dorsum, VERUM,
        FALSUM);
    _tabulam_pingere(t, l, LIBRI_DORSI_DIMIDIUM + 2.0f
        * LIBRI_DORSI_DIMIDIUM * (f32)cos((f64)dorsum), 2.0f
        * LIBRI_DORSI_DIMIDIUM * (f32)sin((f64)dorsum),
        _angulus_tabulae(l->liber), FALSUM, VERUM);
    liber_anulus(l->liber, &x, &y, &radius);
    per (k = ZEPHYRUM; k < III; k++)
    {
        m = stereometria_translatio(stereometria_vector(x + l->latus, y,
            ((f32)k - 1.0f) * 7.0f));
        _solidum_pingere(t, SCIDULARII_SOLIDUM_ANULUS, &m, FERRUM,
            CORPUS_FERRUM, NIHIL);
    }
}

interior vacuum
_pelliculam_pingere (
                 constans Transitus* t,
    constans ScidulariumLiberPictus* l,
                                i32  folium,
                                f32  latus)
{
    FoliumPropria f;

    _curvam_ponere(&f, l, folium);
    _quattuor(f.locus, -LIBRI_FOLII_MARGO, LIBRI_FOLII_LATITUDO,
        -LIBRI_FOLII_DIMIDIUM, LIBRI_FOLII_DIMIDIUM);
    f.forma[ZEPHYRUM]  = ALTITUDO_PELLICULAE * latus;
    f.forma[I]         = latus;
    f.mensurae[II]     = GENUS_PELLICULA;
    _folium_pingere(t, t->p->perspicua, &f, NULLA, NULLA);
}

/* pelliculae a remotissima ad proximam */
interior vacuum
_pelliculas_pingere (
                 constans Transitus* t,
    constans ScidulariumLiberPictus* l)
{
    constans Liber* b = l->liber;
               f32  limes;
               i32  k;

    si (b->tegumentum < 0.02f)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < b->foliorum; k++)
    {
        si (b->folia[k].positio >= 1.0f)
        {
            _pelliculam_pingere(t, l, k, -1.0f);
        }
    }
    per (k = b->foliorum; k > ZEPHYRUM; k--)
    {
        si (b->folia[k - I].positio <= 0.0f)
        {
            _pelliculam_pingere(t, l, k - I, 1.0f);
        }
    }
    /* quae in aere sunt: a mensa ad verticem, gradibus parvis */
    per (limes = 0.5f; limes > 0.0f; limes -= 0.02f)
    {
        per (k = ZEPHYRUM; k < b->foliorum; k++)
        {
            f32 q = b->folia[k].positio;
            f32 d = q < 0.5f ? 0.5f - q : q - 0.5f;

            si (   q > 0.0f && q < 1.0f && d <= limes
                && d > limes - 0.02f)
            {
                _pelliculam_pingere(t, l, k, q < 0.5f ? -1.0f : 1.0f);
                _pelliculam_pingere(t, l, k, q < 0.5f ? 1.0f : -1.0f);
            }
        }
    }
}

interior vacuum
_electionem_pingere (
                 constans Transitus* t,
    constans ScidulariumLiberPictus* l)
{
    FoliumPropria f;
              i32 locus = l->electus;
              b32 tergum;

    si (   l->electi_vis <= 0.01f
        || locus         >= l->liber->foliorum * II * LIBRI_LOCULI)
    {
        redde;
    }
    tergum = (locus / LIBRI_LOCULI & I) != ZEPHYRUM;
    _curvam_ponere(&f, l, locus / (II * LIBRI_LOCULI));
    _scidulam_ponere(&f, tergum, locus % LIBRI_LOCULI, 0.08f, 0.0f,
        0.0f, FALSUM);
    f.locus[ZEPHYRUM]  -= 0.36f;
    f.locus[I]         += 0.36f;
    f.locus[II]        -= 0.36f;
    f.locus[III]       += 0.36f;
    f.mensurae[II]     = GENUS_ELECTIO;
    _quattuor(f.color, 1.9f, 1.35f, 0.55f, l->electi_vis);
    _folium_pingere(t, t->p->perspicua, &f, NULLA, NULLA);
}

interior vacuum
_mensam_pingere (
    constans Transitus* t)
{
    FoliumPropria f;

    _rectam_ponere(&f, 0.0f, 0.0f, 1.0f, 0.0f, -MENSAE_DIMIDIUM, 2.0f
        * MENSAE_DIMIDIUM, MENSAE_DIMIDIUM);
    f.mensurae[II]     = GENUS_MENSA;
    f.color[ZEPHYRUM]  = t->p->mensa
        < SCIDULARII_MENSAE ? (f32)t->p->mensa
        : t->p->mensae_mixtae[t->p->mensa - SCIDULARII_MENSAE] ? 3.0f
        : 2.0f;
    _folium_pingere(t, t->folia, &f, t->p->mensae[t->p->mensa]
        [ZEPHYRUM], t->p->mensae[t->p->mensa][I]);
}

interior vacuum
_opaca_pingere (
                 constans Transitus* t,
    constans ScidulariumLiberPictus* libri,
                                i32  librorum)
{
    i32 b;
    i32 k;

    per (b = ZEPHYRUM; b < librorum; b++)
    {
        _solida_libri_pingere(t, &libri[b]);
        per (k = ZEPHYRUM; k < libri[b].liber->foliorum; k++)
        {
            /* clausus: folia sub tegumento latent */
            _scidulas_pingere(t, &libri[b], k);
        }
    }
}


/* ==================================================
 * Quadrum
 * ================================================== */

interior vacuum
_quadra_ponere (
           ScidulariumPictura* p,
   constans ScidulariumOculus* oculus,
           StereometriaVector  medium,
                          f32  clausum)
{
    /* fenestra magna a sinistra, post librum */
    StereometriaVector lux      = stereometria_normalizare(
        stereometria_vector(-0.46f, 0.84f, -0.30f));
    StereometriaVector fenestra = stereometria_normalizare(
        stereometria_vector(-0.66f, 0.62f, -0.44f));
    /* libro clauso fenestra contra nos est: lux in auro currit cum
     * liber gyratur */
    StereometriaVector contra   = stereometria_normalizare(
        stereometria_vector(-0.16f, 0.86f, -0.52f));
    StereometriaVector dexter   = stereometria_normalizare(
        stereometria_crux(stereometria_vector(0.0f, 0.0f, 1.0f), lux));
    StereometriaVector sursum   = stereometria_crux(lux, dexter);
               Quadrum q;
    StereometriaMatrix m;
                   i32 k;

    fenestra = stereometria_normalizare(stereometria_addere(
        stereometria_scalare(fenestra, 1.0f - clausum),
        stereometria_scalare(contra, clausum)));
    m = _visus(medium, dexter, sursum, lux);
    per (k = ZEPHYRUM; k < IV; k++)
    {
        m.e[k * IV]       /= UMBRAE_DIMIDIUM;
        m.e[k * IV + I]   /= UMBRAE_DIMIDIUM;
        m.e[k * IV + II]  /= 2.0f * UMBRAE_PROFUNDITAS;
    }
    m.e[XIV] += 0.5f;
    memset(&q, ZEPHYRUM, magnitudo(q));
    memcpy(q.proiectio, m.e, magnitudo(q.proiectio));
    memcpy(q.umbrae, m.e, magnitudo(q.umbrae));
    _quattuor(q.oculus, oculus->locus.x, oculus->locus.y,
        oculus->locus.z, 0.0f);
    _quattuor(q.lux, lux.x, lux.y, lux.z, 0.0f);
    _quattuor(q.umbrae_modus, 0.0f, 0.05f, 0.0006f, 4.0f);
    _quattuor(q.fenestra, fenestra.x, fenestra.y, fenestra.z, 1.5f);
    (vacuum)pictrix_copiam_renovare(p->pictrix, p->quadrum_umbrae, &q,
        (i32)magnitudo(q));
    memcpy(q.proiectio, oculus->proiectio.e, magnitudo(q.proiectio));
    q.umbrae_modus[ZEPHYRUM] = (f32)UMBRAE_LATUS;
    (vacuum)pictrix_copiam_renovare(p->pictrix, p->quadrum, &q,
        (i32)magnitudo(q));
    q.umbrae_modus[ZEPHYRUM]  = 0.0f;
    q.oculus[III]             = 1.0f;
    /* ante oculum scidula ad nos versa est: fenestra a tergo nostro,
     * ut in inclinatione lux transeat */
    fenestra = stereometria_normalizare(stereometria_addere(
        oculus->retro, stereometria_addere(stereometria_scalare(
        oculus->dexter, -0.62f), stereometria_scalare(oculus->sursum,
        0.55f))));
    _quattuor(q.fenestra, fenestra.x, fenestra.y, fenestra.z, 1.3f);
    (vacuum)pictrix_copiam_renovare(p->pictrix, p->quadrum_fenestrae,
        &q, (i32)magnitudo(q));
}

interior vacuum
_focos_pingere (
    ScidulariumPictura* p,
        PictrixTextura  imago,
        PictrixTextura  hebes,
                   f32  modus,
                   f32  dx,
                   f32  dy,
                   f32  prope)
{
    UmbratorScidulariumfociPropria propria;
                     PictrixPictio pictio;

    _quattuor(propria.modus, modus, dx, dy, prope);
    memset(&pictio, ZEPHYRUM, magnitudo(pictio));
    pictio.apparatus           = p->foci;
    pictio.numerus             = III;
    pictio.texturae[ZEPHYRUM]  = imago;
    pictio.texturae[I]         = hebes;
    pictio.captores[ZEPHYRUM]  = PICTRIX_CAPTOR_LINEARIS;
    pictio.propria             = &propria;
    pictio.propria_mensura     = (i32)magnitudo(propria);
    (vacuum)pictrix_pingere(p->pictrix, &pictio, I);
}

interior vacuum
_propinquam_pingere (
                    ScidulariumPictura* p,
    constans      ScidulariumPropinqua* s,
    constans         ScidulariumOculus* oculus)
{
             Transitus t;
         FoliumPropria f;
    StereometriaVector ad;
                   f32 facies;
                   i32 k;

    t.p        = p;
    t.quadrum  = p->quadrum_fenestrae;
    t.folia    = p->propinqua;
    t.umbra    = VERUM;
    ad         = stereometria_subtrahere(oculus->locus,
        stereometria_vector(s->mundus.e[XII], s->mundus.e[XIII],
        s->mundus.e[XIV]));
    facies     = ad.x * s->mundus.e[IV] + ad.y * s->mundus.e[V] + ad.z
        * s->mundus.e[VI] >= 0.0f ? 1.0f : -1.0f;
    _rectam_ponere(&f, 0.0f, 0.0f, 1.0f, 0.0f, -LIBRI_SCIDULAE_LATITUDO
        * 0.5f, LIBRI_SCIDULAE_LATITUDO, LIBRI_SCIDULAE_ALTITUDO
        * 0.5f);
    memcpy(f.mundus, s->mundus.e, magnitudo(f.mundus));
    f.forma[I]      = facies;
    f.forma[II]     = 0.30f;
    f.mensurae[II]  = GENUS_ORA;
    per (k = ZEPHYRUM; k < STRATA_ORAE; k++)
    {
        f32 u = (f32)k / (f32)(STRATA_ORAE - I) - 0.5f;
        f32 c = 0.48f + 0.22f * (u + 0.5f);

        f.forma[ZEPHYRUM] = facies * u * CRASSITUDO_SCIDULAE;
        _quattuor(f.color, c, c * 0.93f, c * 0.80f, 1.0f);
        _folium_pingere(&t, t.folia, &f, NULLA, NULLA);
    }
    f.forma[ZEPHYRUM]  = facies * CRASSITUDO_SCIDULAE * 0.52f;
    f.mensurae[II]     = GENUS_SCIDULA;
    _quattuor(f.color, 1.0f, 1.0f, 1.0f, s->lamina && facies > 0.0f
        ? 1.0f : 0.0f);
    _folium_pingere(&t, t.folia, &f, facies > 0.0f ? s->frons
        : s->tergum, NULLA);
}

b32
scidularium_pingere (
                     ScidulariumPictura* p,
        constans ScidulariumLiberPictus* libri,
                                    i32  librorum,
          constans ScidulariumPropinqua* propinqua,
             constans ScidulariumOculus* oculus,
                                    i32  latitudo,
                                    i32  altitudo)
{
    hic_manens constans f32 NIGRUM[IV] = { 0.02f, 0.015f, 0.012f,
        1.0f };
                  Transitus t;
         StereometriaVector medium;
                        f32 prope = propinqua->adest ? propinqua->prope
                            : 0.0f;
                        i32 b;

    si (!_metas_aptare(p, latitudo, altitudo))
    {
        redde FALSUM;
    }
    medium = stereometria_vector(libri[ZEPHYRUM].latus + 9.0f * (1.0f
        - libri[ZEPHYRUM].liber->tegumentum), 2.0f, 0.0f);
    _quadra_ponere(p, oculus, medium, 1.0f - libri[ZEPHYRUM].liber
        ->tegumentum);
    t.p        = p;
    t.quadrum  = p->quadrum_umbrae;
    t.folia    = p->folia;
    t.umbra    = VERUM;
    si (!pictrix_metam_ponere(p->pictrix, NULLA, p->umbra, NIHIL,
        VERUM))
    {
        redde FALSUM;
    }
    _opaca_pingere(&t, libri, librorum);

    si (!pictrix_metam_ponere(p->pictrix, p->color, p->profunditas,
        NIGRUM, VERUM))
    {
        redde FALSUM;
    }
    t.quadrum  = p->quadrum;
    t.umbra    = FALSUM;
    _opaca_pingere(&t, libri, librorum);
    _mensam_pingere(&t);
    per (b = ZEPHYRUM; b < librorum; b++)
    {
        _pelliculas_pingere(&t, &libri[b]);
        _electionem_pingere(&t, &libri[b]);
    }

    si (prope > 0.001f)
    {
        /* primum passibus parvis, ne color magnus per intervalla
         * legatur; deinde latius. Radius cum scidula crescit */
        hic_manens constans f32 PASSUS[II] = { 0.35f, 1.5f };

        per (b = ZEPHYRUM; b < II; b++)
        {
            f32 r = PASSUS[b] * (0.2f + 0.8f * (prope < 1.0f ? prope
                : 1.0f)) * (f32)HEBETUDINIS_PARS;

            (vacuum)pictrix_metam_ponere(p->pictrix,
                p->hebetes[ZEPHYRUM], NULLA, NIGRUM, FALSUM);
            _focos_pingere(p, b == ZEPHYRUM ? p->color : p->hebetes[I],
                NULLA, 0.0f, r / (f32)latitudo, 0.0f, 0.0f);
            (vacuum)pictrix_metam_ponere(p->pictrix, p->hebetes[I],
                NULLA, NIGRUM, FALSUM);
            _focos_pingere(p, p->hebetes[ZEPHYRUM], NULLA, 0.0f, 0.0f,
                r / (f32)altitudo, 0.0f);
        }
    }
    si (!pictrix_metam_ponere(p->pictrix, NULLA, NULLA, NIHIL, FALSUM))
    {
        redde FALSUM;
    }
    _focos_pingere(p, p->color, p->hebetes[I], 1.0f, 0.0f, 0.0f, prope);
    si (propinqua->adest)
    {
        _propinquam_pingere(p, propinqua, oculus);
    }
    redde VERUM;
}
