/* lapis_facies.c - vide lapis_facies.h */

#include "lapis_facies.h"
#include <math.h>
#include <string.h>

#define LATUS            LAPIS_LATUS
#define AREA             (LATUS * LATUS)
#define TEGULA           LAPIS_TEGULAE_LATUS
#define CELLA            (LATUS / LAPIS_CELLAE)
#define MARGO            4        /* vicini quos umbratio legit */

#define SULCI_RADIUS     27.0f    /* pixela */
#define UMBRAE_RADIUS    15.0f    /* adumbratio */
#define NOTAE_RADIUS     13.0f
#define NOTAE_Y          962.0f
#define NOTAE_SPATIUM    46.0f
#define LUCIS_RADIUS     17.0f    /* pixela imaginis lucis */
#define LUCIS_SCALA      ((f32)LAPIS_LUCIS_LATUS / (f32)LATUS)

/* infra hoc sulcus firmus pallido non impletur (_tegulam_pingere) */
#define CAELATI_SUMMUM   95.0f

#define MUSCI_LIMEN      64       /* infra: saxum nudum */
#define ANGULI_RADIUS    90
#define ORAE_LATITUDO    16       /* recessus faciei */

structura LapisFacies {
           s16* saxum;            /* claritas cum relevo, 0 .. 255 */
            i8* calor;            /* macula calida aut frigida */
            i8* ora;              /* 0 extra faciem .. 255 */
            i8* musci_origo;
            i8* muscus;
            i8* adumbratio;
            i8* currens;
            i8* firmus;
           i32* lux;
           b32  lux_mutata;
         Imago  tegulae[LAPIS_TEGULARUM];
           i32  sordidae[II];
           i32  cellae[LAPIS_CELLARUM / XXXII];   /* tectae */
    /* fines sulci currentis, pixela */
           s32 fines[IV];
        vacuum (*ornare)(vacuum* datum,
                     LapisFacies* f,
          constans DuctusLittera* littera);
        vacuum* ornandi_datum;
};

interior f32
_radix (
    f32 x)
{
    redde (f32)sqrt((f64)x);
}

interior s32
_cogere (
    s32 v,
    s32 minimum,
    s32 maximum)
{
    redde v < minimum ? minimum : v > maximum ? maximum : v;
}

vacuum
lapis_unitates_in_faciem (
    f32  x,
    f32  y,
    f32* u,
    f32* v)
{
    *u = (x * LAPIS_SCALA + LAPIS_ORIGO_X) / (f32)LATUS;
    *v = (y * LAPIS_SCALA + LAPIS_ORIGO_Y) / (f32)LATUS;
}

vacuum
lapis_faciem_in_unitates (
    f32  u,
    f32  v,
    f32* x,
    f32* y)
{
    *x = (u * (f32)LATUS - LAPIS_ORIGO_X) / LAPIS_SCALA;
    *y = (v * (f32)LATUS - LAPIS_ORIGO_Y) / LAPIS_SCALA;
}


/* ==================================================
 * Strepitus
 * ================================================== */

interior i32
_sors (
    i32 x,
    i32 y,
    i32 semen)
{
    i32 h = x * 0x9E3779B1u ^ y * 0x85EBCA77u ^ semen * 0xC2B2AE3Du;

    h ^= h >> XV;
    h *= 0x2C1B3C6Du;
    h ^= h >> XII;
    h *= 0x297A2D39u;
    redde h ^ (h >> XV);
}

/* strepitus levis, integer, 0 .. 255. passus: pixela potentia
 * II per 'gradus' (log) */
interior i32
_strepitus (
    i32 x,
    i32 y,
    i32 gradus,
    i32 semen)
{
    i32 cx     = x >> gradus;
    i32 cy     = y >> gradus;
    i32 larva  = (I << gradus) - I;
    i32 fx     = ((x & larva) << VIII) >> gradus;
    i32 fy     = ((y & larva) << VIII) >> gradus;
    i32 a      = _sors(cx, cy, semen) & 0xFFu;
    i32 b      = _sors(cx + I, cy, semen) & 0xFFu;
    i32 c      = _sors(cx, cy + I, semen) & 0xFFu;
    i32 d      = _sors(cx + I, cy + I, semen) & 0xFFu;

    fx  = (fx * fx * (768u - II * fx)) >> XVI;
    fy  = (fy * fy * (768u - II * fy)) >> XVI;
    a   = a * (256u - fx) + b * fx;
    c   = c * (256u - fx) + d * fx;
    redde (a * (256u - fy) + c * fy) >> XVI;
}


/* ==================================================
 * Sordes
 * ================================================== */

interior vacuum
_sordidare (
    LapisFacies* f,
            s32  x0,
            s32  y0,
            s32  x1,
            s32  y1)
{
    s32 cx;
    s32 cy;

    x0 = _cogere(x0 - MARGO, ZEPHYRUM, LATUS - I) / TEGULA;
    y0 = _cogere(y0 - MARGO, ZEPHYRUM, LATUS - I) / TEGULA;
    x1 = _cogere(x1 + MARGO, ZEPHYRUM, LATUS - I) / TEGULA;
    y1 = _cogere(y1 + MARGO, ZEPHYRUM, LATUS - I) / TEGULA;
    per (cy = y0; cy <= y1; cy++)
    {
        per (cx = x0; cx <= x1; cx++)
        {
            i32 k = (i32)(cy * LAPIS_TEGULAE + cx);

            f->sordidae[k / XXXII] |= (i32)I << (k % XXXII);
        }
    }
}


/* ==================================================
 * Strata scribere
 * ================================================== */

/* capsa segmenti cum radio, intra faciem; FALSUM: vacua */
interior b32
_capsa (
    f32  ax,
    f32  ay,
    f32  bx,
    f32  by,
    f32  radius,
    s32  latus,
    s32* c)
{
    c[0] = (s32)floor((f64)((ax < bx ? ax : bx) - radius));
    c[1] = (s32)floor((f64)((ay < by ? ay : by) - radius));
    c[2] = (s32)floor((f64)((ax > bx ? ax : bx) + radius)) + I;
    c[3] = (s32)floor((f64)((ay > by ? ay : by) + radius)) + I;
    c[0] = c[0] < 0 ? 0 : c[0];
    c[1] = c[1] < 0 ? 0 : c[1];
    c[2] = c[2] > latus - I ? latus - I : c[2];
    c[3] = c[3] > latus - I ? latus - I : c[3];
    redde c[0] <= c[2] && c[1] <= c[3];
}

/* quadratum distantiae puncti a segmento */
interior f32
_quadratum (
    f32 x,
    f32 y,
    f32 ax,
    f32 ay,
    f32 dx,
    f32 dy,
    f32 inversum)
{
    f32 u = ((x - ax) * dx + (y - ay) * dy) * inversum;

    u = u < 0.0f ? 0.0f : u > 1.0f ? 1.0f : u;
    x -= ax + dx * u;
    y -= ay + dy * u;
    redde x * x + y * y;
}

interior f32
_inversum (
    f32 dx,
    f32 dy)
{
    f32 qq = dx * dx + dy * dy;

    redde qq > 0.0001f ? 1.0f / qq : 0.0f;
}

/* sulcum (sectio trianguli, fundo rotundo) in stratum, maximo.
 * pixela */
interior vacuum
_sulcare (
     i8* stratum,
    f32  ax,
    f32  ay,
    f32  bx,
    f32  by,
    f32  radius,
    f32  summum)
{
    f32 dx        = bx - ax;
    f32 dy        = by - ay;
    f32 inversum  = _inversum(dx, dy);
    f32 rr        = radius * radius;
    s32 c[IV];
    s32 x;
    s32 y;
    s32 imum      = (s32)summum;

    si (!_capsa(ax, ay, bx, by, radius, LATUS, c))
    {
        redde;
    }
    per (y = c[1]; y <= c[3]; y++)
    {
        i8* linea = stratum + y * LATUS;

        per (x = c[0]; x <= c[2]; x++)
        {
            f32 qq;
            f32 h;
            s32 v;

            /* iam ad fundum: segmenta vicina se tegunt */
            si ((s32)linea[x] >= imum)
            {
                perge;
            }
            qq = _quadratum((f32)x + 0.5f, (f32)y + 0.5f, ax, ay,
                dx, dy, inversum);
            si (qq >= rr)
            {
                perge;
            }
            h = (1.0f - _radix(qq) / radius) * 1.35f;
            h = h > 1.0f ? 1.0f : h;
            v = (s32)(h * (2.0f - h) * summum);
            si (v > (s32)linea[x])
            {
                linea[x] = (i8)v;
            }
        }
    }
}

vacuum
lapis_faciem_incidere (
    LapisFacies* f,
            f32  ax,
            f32  ay,
            f32  bx,
            f32  by)
{
    s32 c[IV];

    ax = ax * LAPIS_SCALA + LAPIS_ORIGO_X;
    ay = ay * LAPIS_SCALA + LAPIS_ORIGO_Y;
    bx = bx * LAPIS_SCALA + LAPIS_ORIGO_X;
    by = by * LAPIS_SCALA + LAPIS_ORIGO_Y;
    si (!_capsa(ax, ay, bx, by, SULCI_RADIUS, LATUS, c))
    {
        redde;
    }
    _sulcare(f->currens, ax, ay, bx, by, SULCI_RADIUS, 255.0f);
    _sordidare(f, c[0], c[1], c[2], c[3]);
    f->fines[0] = c[0] < f->fines[0] ? c[0] : f->fines[0];
    f->fines[1] = c[1] < f->fines[1] ? c[1] : f->fines[1];
    f->fines[2] = c[2] > f->fines[2] ? c[2] : f->fines[2];
    f->fines[3] = c[3] > f->fines[3] ? c[3] : f->fines[3];
}

vacuum
lapis_faciem_caelare (
    LapisFacies* f,
            f32  ax,
            f32  ay,
            f32  bx,
            f32  by,
            f32  radius,
            f32  profunditas)
{
    s32 c[IV];

    ax      = ax * LAPIS_SCALA + LAPIS_ORIGO_X;
    ay      = ay * LAPIS_SCALA + LAPIS_ORIGO_Y;
    bx      = bx * LAPIS_SCALA + LAPIS_ORIGO_X;
    by      = by * LAPIS_SCALA + LAPIS_ORIGO_Y;
    radius  *= LAPIS_SCALA;
    si (!_capsa(ax, ay, bx, by, radius, LATUS, c))
    {
        redde;
    }
    _sulcare(f->firmus, ax, ay, bx, by, radius, profunditas
        * CAELATI_SUMMUM);
    _sordidare(f, c[0], c[1], c[2], c[3]);
}

interior vacuum
_fines_vacare (
    LapisFacies* f)
{
    f->fines[0] = f->fines[1] = LATUS;
    f->fines[2] = f->fines[3] = -I;
}

vacuum
lapis_faciei_sulcum_minuere (
    LapisFacies* f,
            i32  pars)
{
    s32 x;
    s32 y;

    si (f->fines[2] < 0)
    {
        redde;
    }
    per (y = f->fines[1]; y <= f->fines[3]; y++)
    {
        i8* linea = f->currens + y * LATUS;

        per (x = f->fines[0]; x <= f->fines[2]; x++)
        {
            linea[x] = (i8)(((i32)linea[x] * pars) >> VIII);
        }
    }
    _sordidare(f, f->fines[0], f->fines[1], f->fines[2], f->fines[3]);
    si (pars == ZEPHYRUM)
    {
        _fines_vacare(f);
    }
}

/* lux circa sulcum: ex ipso strato currente, mollita per distantiam.
 * Fons: pixela strati minuti; vis per LUCIS_RADIUM cadit */
interior vacuum
_lucem_addere (
    LapisFacies* f)
{
    integer partes  = LATUS / LAPIS_LUCIS_LATUS;
        s32 radius  = (s32)LUCIS_RADIUS;
        s32 x0      = f->fines[0] / partes;
        s32 y0      = f->fines[1] / partes;
        s32 x1      = f->fines[2] / partes;
        s32 y1      = f->fines[3] / partes;
        s32 x;
        s32 y;

    per (y = y0; y <= y1 && y < LAPIS_LUCIS_LATUS; y++)
    {
        per (x = x0; x <= x1 && x < LAPIS_LUCIS_LATUS; x++)
        {
            s32 i;
            s32 j;

            /* medium sulci solum lucet: pauca puncta */
            si (   f->currens[(y * partes + I) * LATUS + x * partes + I]
                < CCXL || ((x + y) & I) != 0)
            {
                perge;
            }
            per (j = -radius; j <= radius; j++)
            {
                per (i = -radius; i <= radius; i++)
                {
                    s32  px = x + i;
                    s32  py = y + j;
                    f32  h;
                    i32  v;
                    i32* p;

                    si (   px < 0 || py < 0 || px >= LAPIS_LUCIS_LATUS
                        || py            >= LAPIS_LUCIS_LATUS
                        || i * i + j * j >= radius * radius)
                    {
                        perge;
                    }
                    h = 1.0f - _radix((f32)(i * i + j * j))
                        / LUCIS_RADIUS;
                    v = (i32)(h * h * 255.0f);
                    p = &f->lux[py * LAPIS_LUCIS_LATUS + px];
                    si (v > *p >> XXIV)
                    {
                        *p = 0x00FFFFFFu | (v << XXIV);
                    }
                }
            }
        }
    }
    f->lux_mutata = VERUM;
}

vacuum
lapis_faciei_sulcum_firmare (
    LapisFacies* f)
{
    s32 x;
    s32 y;

    si (f->fines[2] < 0)
    {
        redde;
    }
    _lucem_addere(f);
    per (y = f->fines[1]; y <= f->fines[3]; y++)
    {
        i8* a = f->currens + y * LATUS;
        i8* b = f->firmus + y * LATUS;

        per (x = f->fines[0]; x <= f->fines[2]; x++)
        {
            b[x] = a[x] > b[x] ? a[x] : b[x];
            a[x] = ZEPHYRUM;
        }
    }
    _sordidare(f, f->fines[0], f->fines[1], f->fines[2], f->fines[3]);
    _fines_vacare(f);
}

vacuum
lapis_faciei_notas (
    LapisFacies* f,
            i32  notae)
{
    i32 k;
    f32 x = (f32)LATUS * 0.5f - NOTAE_SPATIUM * (f32)(notae - I) * 0.5f;

    per (k = ZEPHYRUM; k < notae; k++)
    {
        f32 cx = x + NOTAE_SPATIUM * (f32)k;

        _sulcare(f->firmus, cx, NOTAE_Y - 6.0f, cx, NOTAE_Y + 6.0f,
            NOTAE_RADIUS, 255.0f);
    }
    si (notae > ZEPHYRUM)
    {
        _sordidare(f, (s32)(x - NOTAE_RADIUS),
            (s32)(NOTAE_Y - 6.0f - NOTAE_RADIUS),
            (s32)(x + NOTAE_SPATIUM * (f32)(notae - I) + NOTAE_RADIUS),
            (s32)(NOTAE_Y + 6.0f + NOTAE_RADIUS));
    }
}


/* ==================================================
 * Muscus
 * ================================================== */

interior vacuum
_cellas_numerare (
    LapisFacies* f,
            s32  x0,
            s32  y0,
            s32  x1,
            s32  y1)
{
    s32 cx;
    s32 cy;

    per (cy = y0 / CELLA; cy <= y1 / CELLA; cy++)
    {
        per (cx = x0 / CELLA; cx <= x1 / CELLA; cx++)
        {
            i32 k       = (i32)(cy * LAPIS_CELLAE + cx);
            i32 tectae  = ZEPHYRUM;
            s32 i;
            s32 j;

            per (j = IV; j < CELLA; j += VIII)
            {
                per (i = IV; i < CELLA; i += VIII)
                {
                    memoriae_index p = (memoriae_index)((cy * CELLA + j)
                        * LATUS + cx * CELLA + i);

                    tectae += f->muscus[p] >= MUSCI_LIMEN
                        && f->ora[p] > ZEPHYRUM ? I : ZEPHYRUM;
                }
            }
            si (tectae > VI)
            {
                f->cellae[k / XXXII] |= (i32)I << (k % XXXII);
            }
            alioquin
            {
                f->cellae[k / XXXII] &= ~((i32)I << (k % XXXII));
            }
        }
    }
}

f32
lapis_faciem_tergere (
    LapisFacies* f,
            f32  ax,
            f32  ay,
            f32  bx,
            f32  by,
            f32  radius)
{
    f32 dx;
    f32 dy;
    f32 inversum;
    f32 rr;
    i32 ablata = ZEPHYRUM;
    s32 c[IV];
    s32 x;
    s32 y;

    ax        = ax * LAPIS_SCALA + LAPIS_ORIGO_X;
    ay        = ay * LAPIS_SCALA + LAPIS_ORIGO_Y;
    dx        = bx * LAPIS_SCALA + LAPIS_ORIGO_X - ax;
    dy        = by * LAPIS_SCALA + LAPIS_ORIGO_Y - ay;
    radius    *= LAPIS_SCALA;
    rr        = radius * radius;
    inversum  = _inversum(dx, dy);
    si (!_capsa(ax, ay, ax + dx, ay + dy, radius, LATUS, c))
    {
        redde 0.0f;
    }
    per (y = c[1]; y <= c[3]; y++)
    {
        i8* linea = f->muscus + y * LATUS;
        i8* origo = f->musci_origo + y * LATUS;

        per (x = c[0]; x <= c[2]; x++)
        {
            f32 qq;
            s32 v;

            si (linea[x] == ZEPHYRUM)
            {
                perge;
            }
            qq = _quadratum((f32)x + 0.5f, (f32)y + 0.5f, ax, ay, dx,
                dy, inversum);
            si (qq >= rr)
            {
                perge;
            }
            /* medium nudum; ad oram ubi muscus altus est haeret, ergo
             * ora lacera */
            v = (s32)((f32)origo[x] * (qq / rr * 1.5f - 0.5f));
            v = v < 0 ? 0 : v;
            si (v < (s32)linea[x])
            {
                ablata   += linea[x] >= MUSCI_LIMEN && v < MUSCI_LIMEN
                    ? I : ZEPHYRUM;
                linea[x]  = (i8)v;
            }
        }
    }
    si (ablata > ZEPHYRUM)
    {
        _sordidare(f, c[0], c[1], c[2], c[3]);
        _cellas_numerare(f, c[0], c[1], c[2], c[3]);
    }
    redde (f32)ablata / (f32)(CELLA * CELLA);
}

interior b32
_cella_tecta (
    constans LapisFacies* f,
                     i32  k)
{
    redde (f->cellae[k / XXXII] >> (k % XXXII)) & I;
}

f32
lapis_faciei_nudum (
    constans LapisFacies* f)
{
    i32 nudae = ZEPHYRUM;
    i32 omnes = ZEPHYRUM;
    i32 cx;
    i32 cy;

    per (cy = II; cy < LAPIS_CELLAE - II; cy++)
    {
        per (cx = II; cx < LAPIS_CELLAE - II; cx++)
        {
            omnes++;
            nudae += _cella_tecta(f, cy * LAPIS_CELLAE + cx) ? ZEPHYRUM
                : I;
        }
    }
    redde (f32)nudae / (f32)omnes;
}

b32
lapis_faciei_tectum (
    constans LapisFacies* f,
                     i32  sors,
                     f32* x,
                     f32* y)
{
    i32 k;

    per (k = ZEPHYRUM; k < LAPIS_CELLARUM; k++)
    {
        i32 c = (sors + k * 97u) % LAPIS_CELLARUM;

        si (_cella_tecta(f, c))
        {
            lapis_faciem_in_unitates(((f32)(c % LAPIS_CELLAE) + 0.5f)
                / (f32)LAPIS_CELLAE, ((f32)(c / LAPIS_CELLAE) + 0.5f)
                / (f32)LAPIS_CELLAE, x, y);
            redde VERUM;
        }
    }
    redde FALSUM;
}


/* ==================================================
 * Creatio
 * ================================================== */

/* distantia ab ora faciei (angulis rotundis), paulum lacera */
interior s32
_ab_ora (
    s32 x,
    s32 y,
    i32 semen)
{
    s32 a = x < LATUS - I - x ? x : LATUS - I - x;
    s32 b = y < LATUS - I - y ? y : LATUS - I - y;
    s32 d = a < b ? a : b;

    si (a < ANGULI_RADIUS && b < ANGULI_RADIUS)
    {
        f32 i = (f32)(ANGULI_RADIUS - a);
        f32 j = (f32)(ANGULI_RADIUS - b);

        d = ANGULI_RADIUS - (s32)_radix(i * i + j * j);
    }
    redde d - (s32)(_strepitus((i32)x, (i32)y, V, semen + 77u) >> V)
        - (s32)(_strepitus((i32)x, (i32)y, III, semen + 78u) >> VI);
}

interior vacuum
_saxum_facere (
    LapisFacies* f,
            i32  semen)
{
    s32 x;
    s32 y;

    per (y = 0; y < LATUS; y++)
    {
        per (x = 0; x < LATUS; x++)
        {
            memoriae_index p = (memoriae_index)(y * LATUS + x);
                       i32 u = (i32)x;
                       i32 v = (i32)y;
                       s32 h;
                       s32 grana;
                       s32 d = _ab_ora(x, y, semen);

            /* undae latae, asperitas, grana singula */
            h = (s32)(_strepitus(u, v, VII, semen) >> III)
                + (s32)(_strepitus(u, v, V, semen + I) >> IV)
                + (s32)(_strepitus(u, v, III, semen + II) >> IV)
                + (s32)(_strepitus(u, v, I, semen + III) >> IV);
            grana  = (s32)(_sors(u >> I, v >> I, semen + IV) & 0xFFu);
            h      += 116 + (grana > 246 ? 22 : grana < 12 ? -26 : 0);
            /* recessus: umbra a sinistra superiore, lux contra */
            si (d < ORAE_LATITUDO)
            {
                s32 k = ORAE_LATITUDO - (d < 0 ? 0 : d);

                h += x + y < LATUS ? -k * 5 : k * 3;
            }
            f->saxum[p]  = (s16)h;
            f->calor[p]  = (i8)_strepitus(u, v, VI, semen + V);
            f->ora[p]    = (i8)_cogere(d * 90, 0, 255);
            /* muscus: tumuli duarum mensurarum et villi */
            h = 16 + (s32)(_strepitus(u, v, VI, semen + VI) >> II)
                + (s32)_strepitus(u, v, IV, semen + VII) * 100 / 256
                + (s32)(_strepitus(u, v, III, semen + IX) >> II)
                + (s32)(_strepitus(u, v, I, semen + VIII) >> III);
            h = h < MUSCI_LIMEN + VI ? MUSCI_LIMEN + VI : h;
            f->musci_origo[p] = (i8)_cogere(h, 0, 255);
        }
    }
}

LapisFacies*
lapis_faciem_creare (
    Piscina* piscina,
        i32  semen)
{
    LapisFacies* f = (LapisFacies*)piscina_allocare_ordinatum(piscina,
        magnitudo(*f), VIII);
              i8* octeti;
             i32* pixela;
             i32  k;

    octeti = (i8*)piscina_allocare_ordinatum(piscina,
        (memoriae_index)AREA * (VII + II), VIII);
    pixela = (i32*)piscina_allocare_ordinatum(piscina,
        ((memoriae_index)AREA + LAPIS_LUCIS_LATUS * LAPIS_LUCIS_LATUS)
        * magnitudo(i32), VIII);
    si (!f || !octeti || !pixela)
    {
        redde NIHIL;
    }
    memset(f, ZEPHYRUM, magnitudo(*f));
    f->saxum        = (s16*)(vacuum*)octeti;
    f->calor        = octeti + II * AREA;
    f->ora          = octeti + III * AREA;
    f->musci_origo  = octeti + IV * AREA;
    f->muscus       = octeti + V * AREA;
    f->adumbratio   = octeti + VI * AREA;
    f->currens      = octeti + VII * AREA;
    f->firmus       = octeti + VIII * AREA;
    f->lux          = pixela + AREA;
    per (k = ZEPHYRUM; k < LAPIS_TEGULARUM; k++)
    {
        f->tegulae[k].pixela    = (i8*)(pixela + k * TEGULA * TEGULA);
        f->tegulae[k].latitudo  = TEGULA;
        f->tegulae[k].altitudo  = TEGULA;
    }
    _saxum_facere(f, semen);
    lapis_faciei_litteram(f, NIHIL);
    redde f;
}

vacuum
lapis_faciei_litteram (
               LapisFacies* f,
    constans DuctusLittera* littera)
{
    i32 k;
    i32 j;

    memcpy(f->muscus, f->musci_origo, AREA);
    memset(f->adumbratio, ZEPHYRUM, AREA);
    memset(f->currens, ZEPHYRUM, AREA);
    memset(f->firmus, ZEPHYRUM, AREA);
    memset(f->lux, ZEPHYRUM, LAPIS_LUCIS_LATUS * LAPIS_LUCIS_LATUS
        * magnitudo(i32));
    f->lux_mutata = VERUM;
    _fines_vacare(f);
    per (k = ZEPHYRUM; littera && k < littera->numerus; k++)
    {
        constans DuctusTractus* t
            = &ductus_tractus[littera->primus + k];
                           f32 ax;
                           f32 ay;
                           f32 bx;
                           f32 by;

        ductus_punctum(t, ZEPHYRUM, &ax, &ay);
        per (j = I; j < t->numerus; j++)
        {
            ductus_punctum(t, j, &bx, &by);
            _sulcare(f->adumbratio, ax * LAPIS_SCALA + LAPIS_ORIGO_X,
                ay * LAPIS_SCALA + LAPIS_ORIGO_Y,
                bx * LAPIS_SCALA + LAPIS_ORIGO_X,
                by * LAPIS_SCALA + LAPIS_ORIGO_Y, UMBRAE_RADIUS,
                255.0f);
            ax = bx;
            ay = by;
        }
    }
    si (littera && f->ornare)
    {
        f->ornare(f->ornandi_datum, f, littera);
    }
    f->sordidae[ZEPHYRUM] = f->sordidae[I] = 0xFFFFFFFFu;
    _cellas_numerare(f, ZEPHYRUM, ZEPHYRUM, LATUS - I, LATUS - I);
}

vacuum
lapis_faciei_ornamentum_ponere (
    LapisFacies* f,
         vacuum (*ornare)(vacuum* datum,
                     LapisFacies* f,
          constans DuctusLittera* littera),
         vacuum* datum)
{
    f->ornare         = ornare;
    f->ornandi_datum  = datum;
}

vacuum
lapis_faciei_muscum_tollere (
    LapisFacies* f)
{
    memset(f->muscus, ZEPHYRUM, AREA);
    f->sordidae[ZEPHYRUM] = f->sordidae[I] = 0xFFFFFFFFu;
    _cellas_numerare(f, ZEPHYRUM, ZEPHYRUM, LATUS - I, LATUS - I);
}

vacuum
lapis_faciei_perficere (
               LapisFacies* f,
    constans DuctusLittera* littera)
{
    i32 k;
    i32 j;

    lapis_faciei_litteram(f, littera);
    lapis_faciei_muscum_tollere(f);
    per (k = ZEPHYRUM; littera && k < littera->numerus; k++)
    {
        constans DuctusTractus* t
            = &ductus_tractus[littera->primus + k];
                           f32 ax;
                           f32 ay;
                           f32 bx;
                           f32 by;

        ductus_punctum(t, ZEPHYRUM, &ax, &ay);
        per (j = I; j < t->numerus; j++)
        {
            ductus_punctum(t, j, &bx, &by);
            lapis_faciem_incidere(f, ax, ay, bx, by);
            ax = bx;
            ay = by;
        }
        lapis_faciei_sulcum_firmare(f);
    }
}


/* ==================================================
 * Pictura
 * ================================================== */

interior vacuum
_tegulam_pingere (
    LapisFacies* f,
            i32  index)
{
    s32  tx      = (s32)(index % LAPIS_TEGULAE) * TEGULA;
    s32  ty      = (s32)(index / LAPIS_TEGULAE) * TEGULA;
     i8* exitus  = f->tegulae[index].pixela;
    s32  x;
    s32  y;

    per (y = ty; y < ty + TEGULA; y++)
    {
        s32 sursum   = (y < II ? 0 : y - II) * LATUS;
        s32 deorsum  = (y > LATUS - III ? LATUS - I : y + II) * LATUS;
        s32 umbra    = (y < VI ? 0 : y - VI) * LATUS;
        s32 linea    = y * LATUS;

        per (x = tx; x < tx + TEGULA; x++, exitus += IV)
        {
            s32 p = linea + x;
            s32 s = x < II ? 0 : II;                 /* sinistrorsum */
            s32 d = x > LATUS - III ? 0 : II;
            s32 m = (s32)f->muscus[p];
            s32 r;
            s32 g;
            s32 b;

            exitus[III] = f->ora[p];
            si (m >= MUSCI_LIMEN)
            {
                /* tumuli lucem a sinistra superiore accipiunt */
                s32 lux = (s32)f->muscus[p + d] - (s32)f->muscus[p - s]
                    + (s32)f->muscus[deorsum + x]
                    - (s32)f->muscus[sursum + x];
                s32 alt = m - MUSCI_LIMEN;
                s32 cal = (s32)f->calor[p] - 128;

                lux = _cogere(lux, -110, 110);
                r = 30 + (alt * 108 >> VIII) + (cal >> III)
                    + (lux * 3 >> III);
                g = 50 + (alt * 140 >> VIII) + (cal >> V) + (lux >> I);
                b = 20 + (alt * 40 >> VIII) + (lux >> III);
            }
            alioquin
            {
                s32 firmum      = (s32)f->firmus[p];
                s32 cur         = (s32)f->currens[p];
                s32 adumbratum  = (s32)f->adumbratio[p];
                s32 v           = (s32)f->saxum[p];
                s32 cal         = (s32)f->calor[p] - 128;

                si (firmum + cur > 0)
                {
                    constans i8* q = firmum > cur ? f->firmus
                                : f->currens;
                            s32 h = firmum > cur ? firmum : cur;
                            s32 clivus = (s32)q[p + d] - (s32)q[p - s]
                                + (s32)q[deorsum + x]
                                - (s32)q[sursum + x];

                    /* paries luci propior in umbra est */
                    v += -(clivus * 5 >> III) - (h * 74 >> VIII);
                }
                alioquin si (adumbratum > 0)
                {
                    s32 vis = adumbratum > 150 ? 150 : adumbratum;

                    v += vis * 44 >> VIII;
                }
                v = _cogere(v, 10, 240);
                r = v + 6 + (cal >> V);
                g = v + 1;
                b = v - 9 - (cal >> V);
                si (firmum > 0)
                {
                    /* pallidum calidum in fundo */
                    s32 vis = _cogere(firmum * 2 - 190, 0, 235);

                    r += (254 - r) * vis >> VIII;
                    g += (232 - g) * vis >> VIII;
                    b += (176 - b) * vis >> VIII;
                }
                /* muscus proximus umbram iacit; reliquiae virides */
                si ((s32)f->muscus[umbra + (x < VI ? 0 : x - VI)]
                    >= MUSCI_LIMEN)
                {
                    r = r * 150 >> VIII;
                    g = g * 156 >> VIII;
                    b = b * 156 >> VIII;
                }
                alioquin si (m > 0)
                {
                    r -= (r - 70) * m >> VII;
                    g -= (g - 92) * m >> VIII;
                    b -= (b - 46) * m >> VII;
                }
            }
            exitus[ZEPHYRUM]  = (i8)_cogere(r, 0, 255);
            exitus[I]         = (i8)_cogere(g, 0, 255);
            exitus[II]        = (i8)_cogere(b, 0, 255);
        }
    }
}

i32
lapis_faciem_renovare (
    LapisFacies* f,
            i32  maxima,
            i32* mutatae)
{
    i32 numerus = ZEPHYRUM;
    i32 k;

    mutatae[ZEPHYRUM]  = ZEPHYRUM;
    mutatae[I]         = ZEPHYRUM;
    per (k = ZEPHYRUM; k < LAPIS_TEGULARUM && numerus < maxima; k++)
    {
        i32 bitus = (i32)I << (k % XXXII);

        si (f->sordidae[k / XXXII] & bitus)
        {
            _tegulam_pingere(f, k);
            f->sordidae[k / XXXII]  &= ~bitus;
            mutatae[k / XXXII]      |= bitus;
            numerus++;
        }
    }
    redde numerus;
}

constans Imago*
lapis_faciei_tegula (
    constans LapisFacies* f,
                     i32  index)
{
    redde index < LAPIS_TEGULARUM ? &f->tegulae[index] : NIHIL;
}

vacuum
lapis_faciem_minuere (
    constans LapisFacies* f,
                     i32  latus,
                      i8* pixela)
{
    i32 partes = (i32)LATUS / latus;
    i32 x;
    i32 y;
    i32 c;

    per (y = ZEPHYRUM; y < latus; y++)
    {
        per (x = ZEPHYRUM; x < latus; x++, pixela += IV)
        {
            i32 summae[IV] = { ZEPHYRUM, ZEPHYRUM, ZEPHYRUM, ZEPHYRUM };
            i32 i;
            i32 j;

            per (j = y * partes; j < (y + I) * partes; j++)
            {
                per (i = x * partes; i < (x + I) * partes; i++)
                {
                    constans i8* p = f->tegulae[j / TEGULA
                        * LAPIS_TEGULAE + i / TEGULA].pixela
                        + (j % TEGULA * TEGULA + i % TEGULA) * IV;

                    per (c = ZEPHYRUM; c < IV; c++)
                    {
                        summae[c] += p[c];
                    }
                }
            }
            per (c = ZEPHYRUM; c < IV; c++)
            {
                pixela[c] = (i8)(summae[c] / (partes * partes));
            }
        }
    }
}

vacuum
lapis_faciei_signum_lucens (
    constans LapisFacies* f,
                     i32  limen,
                      i8* pixela)
{
    i32 k;

    per (k = ZEPHYRUM; k < LAPIS_LUCIS_LATUS * LAPIS_LUCIS_LATUS; k++,
        pixela += IV)
    {
        pixela[ZEPHYRUM]  = (i8)255;
        pixela[I]         = (i8)196;
        pixela[II]        = (i8)92;
        pixela[III]       = (i8)(f->lux[k] >> XXIV > limen ? 255 : 0);
    }
}

constans i32*
lapis_faciei_lux (
    LapisFacies* f,
            b32* mutata)
{
    si (mutata)
    {
        *mutata        = f->lux_mutata;
        f->lux_mutata  = FALSUM;
    }
    redde f->lux;
}
