/* terrenum_umor.c - vide terrenum_umor.h */
#include "terrenum_umor.h"
#include "fixus.h"
#include "granitum_iuncturae.h"
#include <math.h>
#include <string.h>

#define RIVUS_MUSCI     641u
#define RIVUS_TAPETIS   643u
#define RIVUS_FONTIS    647u
#define RIVUS_LOCI      653u
#define RIVUS_FORMAE    659u
#define RIVUS_COLORIS   661u

/* quantum ante faciem, in unitatibus: ne superficies certent */
#define MUSCUS_ANTE     0.045f
#define MADOR_ANTE      0.020f
#define AQUA_ANTE       0.035f

/* exitus aquae: columnae secundum directionem, quota pars rimarum in
 * columna stillet, quota pars earum fons sit; casus longissimus */
#define COLUMNA         6.5f
#define PARS_STILLANS   0.10f
#define PARS_FONTIUM    0.40f
#define CASUS_MAXIMUS   7.0f

/* angulus tabulae iacentis: ibi tapes, non linea */
#define IACENS          0.72f

/* facies laminis parallela: cosinus; et quam prope rimam iaceat ut in
 * ipsa rima esse censeatur (reticulum tantum tremit) */
#define PARALLELA       0.97f
#define RIMAE_TREMOR    0.15f

#define ANGULI_MAXIMI   X
#define LACUNAE_MAXIMAE TERRENUM_LACUNAE_MAXIMAE
#define LACUNA_CLARA_LATERA  IX
#define LACUNA_LATERA   TERRENUM_LACUNAE_LATERA
#define LACUNAE_ALTUM   0.02f   /* aqua supra solum summum sub ea */
#define LIMI_AGGER      0.05f   /* agger supra aquam */
#define LIMI_LATITUDO   1.45f   /* radius limi per radium lacunae */
#define LIMI_CLIVUS     4.0f    /* latitudo aggeris per altitudinem */
#define LIMI_ANTE       0.03f
/* ora altius surgens: clivus est, aqua ibi non stat */
#define LACUNAE_CLIVUS  0.22f
#define LACUNAE_MINORES III
/* ora limi in solum abiens: latitudo per radium limi */
#define ORAE_VARIA      0.30f
/* limus ipse aquam proxime cingit: pars aggeris, cetera solum udum */
#define LIMI_MINIMUS    0.16f
#define LIMI_VARIUS     0.34f
/* gramen: aqua paulum trans marginem nuda */
/* filum: latitudo per madorem; facies cuius normalis secundum
 * directionem spectat vittam latam faceret, non filum */
#define FILI_CLARI      0.14f
#define FILI_OBSCURI    0.11f
#define FILI_OBLIQUA    0.75f
/* agger latior: iuxta lacunam praecipitium est, ergo clivus */
#define LIMI_SUMMUS     2.0f
#define GRAMINIS_MARGO  0.08f
/* solum madidum: quantum ex limo, quantum soli obscuretur */
#define MADIDI_LIMUS    0.20f
#define MADIDI_UMBRA    0.80f

nomen structura {
     Piscina* piscina;
TerrenumUmor* exitus;
         i32  capacitas;
         b32  fracta;
} Collector;

nomen structura {
    f32 medium;       /* secundum directionem */
    f32 semilatus;
    f32 summum;       /* locus rimae secundum normalem */
    f32 descensus;        /* secundum normalem */
    b32 fons;
} Exitus;

interior f32
_fortuna (
    s32 a,
    s32 b,
    i32 rivus,
    i32 semen)
{
    redde (f32)fixus_fortuitum(fixus_dispersio((i32)a, (i32)b, 0u),
        rivus, semen) / (f32)FIXUS_UNUM;
}

/* strepitus lenis, 0 .. 1 */
interior f32
_strepitus (
    f32 x,
    f32 z,
    i32 rivus,
    i32 semen)
{
    s32 ix   = (s32)floor((f64)x);
    s32 i_z  = (s32)floor((f64)z);
    f32 u    = x - (f32)ix;
    f32 v    = z - (f32)i_z;
    f32 a    = _fortuna(ix, i_z, rivus, semen);
    f32 b    = _fortuna(ix + I, i_z, rivus, semen);
    f32 d    = _fortuna(ix, i_z + I, rivus, semen);
    f32 e    = _fortuna(ix + I, i_z + I, rivus, semen);

    u = u * u * (3.0f - 2.0f * u);
    v = v * v * (3.0f - 2.0f * v);
    a += (b - a) * u;
    d += (e - d) * u;
    redde a + (d - a) * v;
}

interior f32
_fascia (
    f32 v)
{
    redde v < 0.0f ? 0.0f : (v > 1.0f ? 1.0f : v);
}

/* quo laminae cadunt, libratum et unitarium */
interior StereometriaVector
_lapsus (
    constans GranitumIuncturae* iuncturae)
{
    redde stereometria_normalizare(stereometria_vector(
        iuncturae->normales[II].x, 0.0f, iuncturae->normales[II].z));
}

f32
terrenum_umoris_faciei (
    constans TerrenumPetrae* petrae,
         StereometriaVector  normalis)
{
    GranitumIuncturae iuncturae;

    si (!petrae)
    {
        redde 0.0f;
    }
    terrenum_petrae_iuncturae(petrae, &iuncturae);
    redde _fascia((stereometria_productum(normalis,
        _lapsus(&iuncturae)) + 0.25f) / 0.95f);
}

/* spatium pro triangulo uno facere */
interior b32
_spatium (
    Collector* c)
{
          TerrenumUmor* e = c->exitus;
                   i32  nova;
    StereometriaVector* anguli;
                    i8* genera;

    si (c->fracta)
    {
        redde FALSUM;
    }
    si (e->triangula < c->capacitas)
    {
        redde VERUM;
    }
    nova    = c->capacitas ? c->capacitas * II : CCLVI;
    anguli  = (StereometriaVector*)piscina_allocare(c->piscina,
        (memoriae_index)nova * III * magnitudo(StereometriaVector));
    genera  = (i8*)piscina_allocare(c->piscina, (memoriae_index)nova);
    si (!anguli || !genera)
    {
        c->fracta = VERUM;
        redde FALSUM;
    }
    si (e->triangula > ZEPHYRUM)
    {
        memcpy(anguli, e->anguli, (memoriae_index)e->triangula * III
            * magnitudo(StereometriaVector));
        memcpy(genera, e->genera, (memoriae_index)e->triangula);
    }
    e->anguli     = anguli;
    e->genera     = genera;
    c->capacitas  = nova;
    redde VERUM;
}

/* polygonum convexum in triangula, paulum ante faciem */
interior vacuum
_polygonum_addere (
                      Collector* c,
    constans StereometriaVector* p,
                            i32  numerus,
             StereometriaVector  ante,
                             i8  genus)
{
    i32 k;

    per (k = I; k + I < numerus && _spatium(c); k++)
    {
        StereometriaVector* t = c->exitus->anguli
            + c->exitus->triangula * III;

        t[ZEPHYRUM] = stereometria_addere(p[ZEPHYRUM], ante);
        t[I] = stereometria_addere(p[k], ante);
        t[II] = stereometria_addere(p[k + I], ante);
        c->exitus->genera[c->exitus->triangula++] = genus;
    }
}

/* partem polygoni servare ubi p . axis >= limes. Redde: anguli */
interior i32
_secare (
    StereometriaVector* p,
                   i32  numerus,
    StereometriaVector  axis,
                   f32  limes)
{
    StereometriaVector q[ANGULI_MAXIMI];
                   i32 n = ZEPHYRUM;
                   i32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        StereometriaVector a  = p[k];
        StereometriaVector b  = p[(k + I) % numerus];
        f32 da                = stereometria_productum(a, axis) - limes;
        f32 d_b               = stereometria_productum(b, axis) - limes;

        si (da >= 0.0f && n < ANGULI_MAXIMI)
        {
            q[n++] = a;
        }
        si ((da >= 0.0f) != (d_b >= 0.0f) && n < ANGULI_MAXIMI)
        {
            q[n++] = stereometria_miscere(a, b, da / (da - d_b));
        }
    }
    memcpy(p, q, (memoriae_index)n * magnitudo(StereometriaVector));
    redde n;
}

/* rima 'iunctura' in columna: stillatne? */
interior b32
_exitum_legere (
    constans GranitumIuncturae* iuncturae,
                           s32  columna,
                           s32  iunctura,
                           i32  semen,
                        Exitus* e)
{
    f32 fatum = _fortuna(columna, iunctura, RIVUS_FONTIS, semen);
    f32 forma;

    si (fatum >= PARS_STILLANS)
    {
        redde FALSUM;
    }
    forma         = _fortuna(columna, iunctura, RIVUS_FORMAE, semen);
    e->medium     = ((f32)columna + 0.2f + 0.6f * _fortuna(columna,
        iunctura, RIVUS_LOCI, semen)) * COLUMNA;
    e->semilatus  = 0.35f + 0.55f * forma;
    e->summum     = granitum_iuncturae_locus(iuncturae, II, iunctura);
    e->fons       = fatum < PARS_STILLANS * PARS_FONTIUM;
    e->descensus      = (e->fons ? 1.0f : 0.35f + 0.5f * forma)
        * CASUS_MAXIMUS;
    redde VERUM;
}

/* planum quod in RIMA ipsa iacet (tabulae summum) sectioni rimae
 * parallelum est: secatio secundum locum eius maculas ex tremore
 * reticuli faceret. Tota ergo facies intra vittam est aut extra; aqua
 * SUB rima exit, ergo summum tabulae rimae suae siccum manet.
 * Redde: -I facies in nulla rima, 0 extra vittam, I intra */
interior s32
_in_rima (
    constans GranitumIuncturae* iuncturae,
               constans Exitus* e,
            StereometriaVector  normalis,
                           f32  locus)
{
    f32 c = stereometria_productum(normalis, iuncturae->normales[II]);
    s32 j = (s32)floor((f64)(locus / iuncturae->spatia[II]));
    s32 k;

    si (c < PARALLELA && c > -PARALLELA)
    {
        redde -I;
    }
    per (k = j - I; k <= j + II; k++)
    {
        f32 rima  = granitum_iuncturae_locus(iuncturae, II, k);
        f32 d     = locus - rima;

        si (d < RIMAE_TREMOR && d > -RIMAE_TREMOR)
        {
            redde rima < e->summum - RIMAE_TREMOR
                && rima > e->summum - e->descensus ? I : ZEPHYRUM;
        }
    }
    redde -I;
}

/* vitta: sub rima, versus imum angustior, marginibus undosis.
 * @tota: facies in rima iacet, secundum locum non secatur */
interior vacuum
_vittam_struere (
                      Collector* c,
     constans GranitumIuncturae* iuncturae,
                constans Exitus* e,
    constans StereometriaVector* t,
             StereometriaVector  normalis,
                            f32  semilatus,
                            f32  ante,
                            b32  tota,
                             i8  genus)
{
    StereometriaVector p[ANGULI_MAXIMI];
    StereometriaVector n        = iuncturae->normales[II];
    StereometriaVector d        = iuncturae->normales[ZEPHYRUM];
                   f32 k        = 0.45f * semilatus / e->descensus;
                   i32 numerus  = III;

    memcpy(p, t, III * magnitudo(StereometriaVector));
    si (!tota)
    {
        numerus  = _secare(p, numerus, n, e->summum - e->descensus);
        numerus  = _secare(p, numerus, stereometria_scalare(n, -1.0f),
            -e->summum);
    }
    /* dimidia latitudo: semilatus + k * (locus - summum) */
    numerus  = _secare(p, numerus, stereometria_addere(d,
        stereometria_scalare(n, k)), e->medium - semilatus
        + k * e->summum);
    numerus  = _secare(p, numerus, stereometria_addere(
        stereometria_scalare(d, -1.0f), stereometria_scalare(n, k)),
        -e->medium - semilatus + k * e->summum);
    _polygonum_addere(c, p, numerus, stereometria_scalare(normalis,
        ante), genus);
}

/* lacuna: orbis inaequalis super solum, aqua solum sequitur (mundi
 * probationis; insula lacunam obscuram habet) */
interior vacuum
_lacunam_claram_struere (
                 Collector* c,
    constans TerrenumRegio* regio,
        StereometriaVector  centrum,
                       s32  columna,
                       i32  semen)
{
    StereometriaVector p[LACUNA_CLARA_LATERA];
    StereometriaVector medium;
                   i32 k;

    per (k = ZEPHYRUM; k < LACUNA_CLARA_LATERA; k++)
    {
        f64 a = -6.28318530718 * (f64)k / (f64)LACUNA_CLARA_LATERA;
        f32 r = 0.75f + 0.7f * _fortuna(columna, (s32)k, RIVUS_LOCI,
            semen);

        p[k].x = centrum.x + r * (f32)cos(a);
        p[k].z = centrum.z + r * (f32)sin(a);
        p[k].y = terrenum_altitudo(regio, p[k].x, p[k].z) + 0.05f;
    }
    medium    = centrum;
    medium.y  = terrenum_altitudo(regio, centrum.x, centrum.z) + 0.05f;
    per (k = ZEPHYRUM; k < LACUNA_CLARA_LATERA; k++)
    {
        StereometriaVector t[III];

        t[ZEPHYRUM]  = medium;
        t[I]         = p[k];
        t[II]        = p[(k + I) % LACUNA_CLARA_LATERA];
        _polygonum_addere(c, t, III, stereometria_vector(0.0f, 0.0f,
            0.0f), TERRENUM_UMOR_AQUA);
    }
    c->exitus->lacunae++;
}

/* color MADIDI: solum loci udum, limo mixtum. Primus fons tesserae
 * eum dat */
interior vacuum
_madidum_colorare (
                 Collector* c,
    constans TerrenumRegio* regio,
        StereometriaVector  centrum)
{
    hic_manens constans f32 LIMI[III] = { 84.0f, 79.0f, 68.0f };
                        f32 solum[III];
                        i32 k;

    si (c->exitus->madidum[ZEPHYRUM] > 0.0f)
    {
        redde;
    }
    /* clivus 0: iuxta rupem solum ipsum saxum est, circa gramen */
    terrenum_color_altitudinis(regio, centrum.x, centrum.z,
        terrenum_altitudo(regio, centrum.x, centrum.z), 0.0f, solum);
    per (k = ZEPHYRUM; k < III; k++)
    {
        c->exitus->madidum[k] = MADIDI_LIMUS * LIMI[k]
            + (1.0f - MADIDI_LIMUS) * MADIDI_UMBRA * solum[k];
    }
}

/* punctum in solo, radio 'r' a centro */
interior StereometriaVector
_in_solo (
    constans TerrenumRegio* regio,
        StereometriaVector  centrum,
                       f64  angulus,
                       f32  r)
{
    StereometriaVector p;

    p.x = centrum.x + r * (f32)cos(angulus);
    p.z = centrum.z + r * (f32)sin(angulus);
    p.y = terrenum_altitudo(regio, p.x, p.z);
    redde p;
}

/* clivus ubi aqua non stat: solum udum sub filo, ora inaequalis */
interior vacuum
_madidum_struere (
                 Collector* c,
    constans TerrenumRegio* regio,
        StereometriaVector  centrum,
                       s32  columna,
                       i32  semen)
{
    StereometriaVector supra = stereometria_vector(0.0f, LIMI_ANTE,
        0.0f);
    i32 k;

    _madidum_colorare(c, regio, centrum);
    centrum.y = terrenum_altitudo(regio, centrum.x, centrum.z);
    per (k = ZEPHYRUM; k < LACUNA_LATERA; k++)
    {
        StereometriaVector p[II][II];
        StereometriaVector t[III];
                       i32 j;

        per (j = ZEPHYRUM; j < II; j++)
        {
            i32 l = (k + j) % LACUNA_LATERA;
            f64 a = -6.28318530718 * (f64)l / (f64)LACUNA_LATERA;
            f32 r = 0.45f + 0.75f * _fortuna(columna, (s32)l,
                RIVUS_LOCI, semen);

            p[j][ZEPHYRUM]  = _in_solo(regio, centrum, a, 0.5f * r);
            p[j][I]         = _in_solo(regio, centrum, a, r);
        }
        t[ZEPHYRUM]  = centrum;
        t[I]         = p[ZEPHYRUM][ZEPHYRUM];
        t[II]        = p[I][ZEPHYRUM];
        _polygonum_addere(c, t, III, supra, TERRENUM_UMOR_MADIDUM);
        t[ZEPHYRUM]  = p[ZEPHYRUM][ZEPHYRUM];
        t[I]         = p[ZEPHYRUM][I];
        t[II]        = p[I][I];
        _polygonum_addere(c, t, III, supra, TERRENUM_UMOR_MADIDUM);
        t[I]   = p[I][I];
        t[II]  = p[I][ZEPHYRUM];
        _polygonum_addere(c, t, III, supra, TERRENUM_UMOR_MADIDUM);
    }
}

/* lacuna: aqua LIBRATA est et solum totum sub se tegit, ne herba intra
 * marginem exstet. Qua solum cadit, agger limi humilis et latus eam
 * tenet. FALSUM si in clivo est: aqua ibi non stat, et agger ut dolium
 * exstaret */
interior b32
_lacunam_struere (
                 Collector* c,
    constans TerrenumRegio* regio,
        StereometriaVector  centrum,
                       f32  magnitudo_eius,
                       s32  columna,
                       i32  semen)
{
    StereometriaVector p[LACUNA_LATERA];
    StereometriaVector limus[LACUNA_LATERA];
    StereometriaVector ora[LACUNA_LATERA];
        TerrenumLacuna locus;
                   f32 libra = 1.0e9f;
                   f32 summa = -1.0e9f;
                   i32 k;

    per (k = ZEPHYRUM; k < LACUNA_LATERA; k++)
    {
        f64 a = -6.28318530718 * (f64)k / (f64)LACUNA_LATERA;
        f32 r = magnitudo_eius * (0.65f + 0.45f * _fortuna(columna,
            (s32)k, RIVUS_LOCI, semen));

        locus.aqua[k]  = r;
        p[k].x         = centrum.x + r * (f32)cos(a);
        p[k].z         = centrum.z + r * (f32)sin(a);
        p[k].y         = terrenum_altitudo(regio, p[k].x, p[k].z);
        libra          = p[k].y < libra ? p[k].y : libra;
        summa          = p[k].y > summa ? p[k].y : summa;

        r           *= LIMI_LATITUDO;
        limus[k].x  = centrum.x + r * (f32)cos(a);
        limus[k].z  = centrum.z + r * (f32)sin(a);
        limus[k].y  = terrenum_altitudo(regio, limus[k].x, limus[k].z);
    }
    per (k = ZEPHYRUM; k <= LACUNA_LATERA; k++)
    {
        f32 y = k < LACUNA_LATERA
            ? terrenum_altitudo(regio, (centrum.x + p[k].x) * 0.5f,
                (centrum.z + p[k].z) * 0.5f)
            : terrenum_altitudo(regio, centrum.x, centrum.z);

        summa = y > summa ? y : summa;
    }
    si (summa - libra > LACUNAE_CLIVUS)
    {
        redde FALSUM;
    }
    libra      = summa + LACUNAE_ALTUM;
    centrum.y  = libra;
    per (k = ZEPHYRUM; k < LACUNA_LATERA; k++)
    {
        si ((libra + LIMI_AGGER - limus[k].y) * LIMI_CLIVUS
            > LIMI_SUMMUS)
        {
            redde FALSUM;
        }
    }
    per (k = ZEPHYRUM; k < LACUNA_LATERA; k++)
    {
        f32 lapsus  = libra + LIMI_AGGER - limus[k].y;
        f32 dx      = limus[k].x - p[k].x;
        f32 dz      = limus[k].z - p[k].z;
        f32 latus   = (f32)sqrt((f64)(dx * dx + dz * dz));

        si (lapsus * LIMI_CLIVUS > latus && latus > 0.0f)
        {
            limus[k].x = p[k].x + dx * lapsus * LIMI_CLIVUS / latus;
            limus[k].z = p[k].z + dz * lapsus * LIMI_CLIVUS / latus;
            limus[k].y  = terrenum_altitudo(regio, limus[k].x,
                limus[k].z);
        }
        p[k].y = libra + LIMI_AGGER;
    }
    _madidum_colorare(c, regio, centrum);
    per (k = ZEPHYRUM; k < LACUNA_LATERA; k++)
    {
        f64 a   = -6.28318530718 * (f64)k / (f64)LACUNA_LATERA;
        f32 dx  = limus[k].x - centrum.x;
        f32 dz  = limus[k].z - centrum.z;
        f32 r   = (f32)sqrt((f64)(dx * dx + dz * dz))
            * (1.0f + ORAE_VARIA * _fortuna(columna, (s32)k,
                RIVUS_COLORIS, semen));

        ora[k]          = _in_solo(regio, centrum, a, r);
        locus.limus[k]  = r;
        limus[k]        = stereometria_miscere(p[k], ora[k],
            LIMI_MINIMUS + LIMI_VARIUS * _fortuna(columna, (s32)k,
                RIVUS_FORMAE, semen));
    }
    locus.x = centrum.x;
    locus.z = centrum.z;
    si (c->exitus->locorum < TERRENUM_LACUNAE_MAXIMAE)
    {
        c->exitus->loca[c->exitus->locorum++] = locus;
    }
    per (k = ZEPHYRUM; k < LACUNA_LATERA; k++)
    {
                       i32 l = (k + I) % LACUNA_LATERA;
        StereometriaVector t[III];
        StereometriaVector supra = stereometria_vector(0.0f, LIMI_ANTE,
            0.0f);

        t[ZEPHYRUM]  = p[k];
        t[I]         = limus[k];
        t[II]        = limus[l];
        _polygonum_addere(c, t, III, supra, TERRENUM_UMOR_LIMUS);
        t[I]   = limus[l];
        t[II]  = p[l];
        _polygonum_addere(c, t, III, supra, TERRENUM_UMOR_LIMUS);
        t[ZEPHYRUM]  = limus[k];
        t[I]         = ora[k];
        t[II]        = ora[l];
        _polygonum_addere(c, t, III, supra, TERRENUM_UMOR_MADIDUM);
        t[I]   = ora[l];
        t[II]  = limus[l];
        _polygonum_addere(c, t, III, supra, TERRENUM_UMOR_MADIDUM);
        t[ZEPHYRUM]  = centrum;
        t[I]         = p[k];
        t[II]        = p[l];
        t[I].y       = libra;
        t[II].y      = libra;
        _polygonum_addere(c, t, III, stereometria_vector(0.0f, 0.0f,
            0.0f), TERRENUM_UMOR_AQUA_OBSCURA);
    }
    c->exitus->lacunae++;
    redde VERUM;
}

/* radius in directione (dx, dz) inter latera: linealiter */
interior f32
_radius_lacunae (
    constans f32* radii,
             f32  dx,
             f32  dz)
{
    f64 a = -atan2((f64)dz, (f64)dx) / 6.28318530718;
    f32 u;
    i32 k;

    si (a < 0.0)
    {
        a += 1.0;
    }
    u = (f32)a * (f32)LACUNA_LATERA;
    k = (i32)u % LACUNA_LATERA;
    u -= (f32)floor((f64)u);
    redde radii[k] + (radii[(k + I) % LACUNA_LATERA] - radii[k]) * u;
}

f32
terrenum_lacunae_gramen (
    constans TerrenumLacuna* lacuna,
                        f32  x,
                        f32  z)
{
    f32 dx;
    f32 dz;
    f32 r;
    f32 aqua;
    f32 limus;
    f32 t;

    si (!lacuna)
    {
        redde 1.0f;
    }
    dx     = x - lacuna->x;
    dz     = z - lacuna->z;
    r      = (f32)sqrt((f64)(dx * dx + dz * dz));
    aqua   = _radius_lacunae(lacuna->aqua, dx, dz) + GRAMINIS_MARGO;
    limus  = _radius_lacunae(lacuna->limus, dx, dz);
    si (r >= limus)
    {
        redde 1.0f;
    }
    t = r <= aqua ? 0.0f : (r - aqua) / (limus - aqua);
    redde t * t;
}

f32
terrenum_lacunae_radius (
    constans TerrenumLacuna* lacuna)
{
    f32 r = 0.0f;
    i32 k;

    per (k = ZEPHYRUM; lacuna && k < LACUNA_LATERA; k++)
    {
        r = lacuna->limus[k] > r ? lacuna->limus[k] : r;
    }
    redde r;
}

/* lineae musci: fascia angusta ad quamque rimam */
interior vacuum
_rimas_vestire (
                      Collector* c,
     constans GranitumIuncturae* iuncturae,
    constans StereometriaVector* t,
             StereometriaVector  medium,
             StereometriaVector  normalis,
                            f32  humor,
                            i32  semen)
{
    StereometriaVector n       = iuncturae->normales[II];
                   f32 imum    = 1.0e9f;
                   f32 summum  = -1.0e9f;
                   f32 s = stereometria_productum(medium,
                       iuncturae->normales[ZEPHYRUM])
                       + stereometria_productum(medium,
                       iuncturae->normales[I]);
                   s32 j;
                   s32 ultima;
                   i32 k;

    per (k = ZEPHYRUM; k < III; k++)
    {
        f32 v = stereometria_productum(t[k], n);

        imum    = v < imum ? v : imum;
        summum  = v > summum ? v : summum;
    }
    ultima = (s32)floor((f64)(summum / iuncturae->spatia[II])) + I;
    per (j = (s32)floor((f64)(imum / iuncturae->spatia[II])) - I;
        j <= ultima; j++)
    {
        f32 locus     = granitum_iuncturae_locus(iuncturae, II, j);
        f32 copia     = _strepitus(s * 0.55f, (f32)j * 7.31f,
            RIVUS_MUSCI, semen) - (1.0f - 0.62f * humor);
                       f32 latitudo  = 0.04f + 0.30f * copia;
        StereometriaVector p[ANGULI_MAXIMI];
                       i32 numerus = III;

        si (   copia <= 0.0f || locus - latitudo > summum
            || locus + 0.04f < imum)
        {
            perge;
        }
        memcpy(p, t, III * magnitudo(StereometriaVector));
        numerus = _secare(p, numerus, n, locus - latitudo);
        numerus = _secare(p, numerus, stereometria_scalare(n, -1.0f),
            -(locus + 0.04f));
        _polygonum_addere(c, p, numerus, stereometria_scalare(
            normalis, MUSCUS_ANTE), (i8)(_fortuna(j,
            (s32)floor((f64)(s * 0.4f)), RIVUS_COLORIS, semen) < 0.5f
            ? TERRENUM_UMOR_MUSCUS : TERRENUM_UMOR_MUSCUS_OBSCURUS));
    }
}

b32
terrenum_umorem_struere (
             constans TerrenumRegio* regio,
            constans TerrenumPetrae* petrae,
    constans TerrenumMolesReticulum* moles,
                            Piscina* piscina,
                       TerrenumUmor* exitus)
{
     GranitumIuncturae iuncturae;
    StereometriaVector lapsus;
             Collector c;
                   s32 lacunae[LACUNAE_MAXIMAE][II];
                   i32 lacunarum = ZEPHYRUM;
                   i32 semen;
                   i32 k;

    si (!exitus)
    {
        redde FALSUM;
    }
    memset(exitus, ZEPHYRUM, magnitudo(*exitus));
    si (!regio || !petrae || !moles || !piscina)
    {
        redde FALSUM;
    }
    memset(&c, ZEPHYRUM, magnitudo(c));
    c.piscina  = piscina;
    c.exitus   = exitus;
    semen      = petrae->semen;
    terrenum_petrae_iuncturae(petrae, &iuncturae);
    lapsus = _lapsus(&iuncturae);
    per (k = ZEPHYRUM; moles->genera && k < moles->triangula; k++)
    {
        constans StereometriaVector* t      = moles->anguli + k * III;
                                 i8  genus  = moles->genera[k];
                 StereometriaVector  n;
                 StereometriaVector  medium;
                                f32  spectat;
                                f32  humor;
                                f32  s;
                                f32  locus;
                                s32  columna;
                                s32  prima;
                                s32  j;

        si (   genus != TERRENUM_MOLES_LAMINA
            && genus != TERRENUM_MOLES_FRACTURA)
        {
            perge;
        }
        n = stereometria_crux(stereometria_subtrahere(t[I],
            t[ZEPHYRUM]), stereometria_subtrahere(t[II], t[ZEPHYRUM]));
        si (stereometria_productum(n, n) < 1.0e-8f)
        {
            perge;
        }
        n       = stereometria_normalizare(n);
        medium  = stereometria_scalare(stereometria_addere(t[ZEPHYRUM],
            stereometria_addere(t[I], t[II])), 1.0f / 3.0f);
        spectat  = stereometria_productum(n, lapsus);
        s        = stereometria_productum(medium,
            iuncturae.normales[ZEPHYRUM]);
        locus    = stereometria_productum(medium,
            iuncturae.normales[II]);
        /* locus latior siccior aut humidior; umbra non spectatur */
        humor = (0.30f + 0.70f * _fascia((spectat + 0.25f) / 0.95f))
            * (0.55f + 0.75f * _strepitus(medium.x / 9.0f,
                medium.z / 9.0f, RIVUS_TAPETIS, semen));

        columna  = (s32)floor((f64)(s / COLUMNA));
        prima    = (s32)floor((f64)(locus / iuncturae.spatia[II])) - I;
        per (j = prima; spectat > 0.05f
            && j <= prima + (s32)(CASUS_MAXIMUS / iuncturae.spatia[II])
                + II; j++)
        {
            Exitus e;
               f32 distantia;
               s32 rima;

            si (!_exitum_legere(&iuncturae, columna, j, semen, &e))
            {
                perge;
            }
            distantia = (f32)fabs((f64)(s - e.medium));
            si (   distantia > e.semilatus + 1.8f
                || locus > e.summum + 0.8f
                || locus < e.summum - e.descensus - 0.8f)
            {
                perge;
            }
            /* iuxta aquam muscus densior */
            humor += 0.45f * _fascia(1.0f - (distantia - e.semilatus)
                / 1.8f);
            rima = _in_rima(&iuncturae, &e, n, locus);
            si (rima == ZEPHYRUM)
            {
                perge;
            }
            _vittam_struere(&c, &iuncturae, &e, t, n, e.semilatus,
                MADOR_ANTE, rima > ZEPHYRUM,
                (i8)(genus == TERRENUM_MOLES_LAMINA
                    ? TERRENUM_UMOR_MADOR_LAMINAE
                    : TERRENUM_UMOR_MADOR_FRACTURAE));
            si (!e.fons)
            {
                perge;
            }
            /* filum in facie praerupta sola: supra tabulas iacentes
             * oblique curreret et totum serratum videretur */
            si (   n.y < 0.5f && (!petrae->fontes_obscuri
                || fabs((f64)stereometria_productum(n,
                    iuncturae.normales[ZEPHYRUM])) < FILI_OBLIQUA))
            {
                _vittam_struere(&c, &iuncturae, &e, t, n,
                    (petrae->fontes_obscuri ? FILI_OBSCURI
                        : FILI_CLARI) * e.semilatus, AQUA_ANTE, rima
                            > ZEPHYRUM,
                    (i8)(!petrae->fontes_obscuri
                        ? TERRENUM_UMOR_AQUA
                        : genus == TERRENUM_MOLES_LAMINA
                        ? TERRENUM_UMOR_FILUM_LAMINAE
                        : TERRENUM_UMOR_FILUM_FRACTURAE));
            }
            /* pes: infimum filum prope solum lacunam facit, semel */
            si (   distantia < e.semilatus
                && lacunarum < LACUNAE_MAXIMAE)
            {
                StereometriaVector pes = stereometria_addere(medium,
                    stereometria_scalare(lapsus, 0.8f));
                i32 l;

                per (l = ZEPHYRUM; l < lacunarum
                    && (lacunae[l][ZEPHYRUM] != columna
                        || lacunae[l][I] != j); l++)
                {
                }
                si (   l == lacunarum && locus < e.summum - 0.6f
                    && medium.y - terrenum_altitudo(regio, pes.x,
                        pes.z) < 0.7f)
                {
                    lacunae[lacunarum][ZEPHYRUM]  = columna;
                    lacunae[lacunarum++][I]       = j;
                    si (petrae->fontes_obscuri)
                    {
                        /* clivus: minor adhuc convenire potest */
                        per (l = ZEPHYRUM; l < LACUNAE_MINORES
                            && !_lacunam_struere(&c, regio, pes,
                                1.0f - 0.25f * (f32)l, columna,
                                semen); l++)
                        {
                        }
                        si (l == LACUNAE_MINORES)
                        {
                            _madidum_struere(&c, regio, pes, columna,
                                semen);
                        }
                    }
                    alioquin
                    {
                        _lacunam_claram_struere(&c, regio, pes,
                            columna, semen);
                    }
                }
            }
        }
        humor = _fascia(humor);
        /* planum laminae rimis parallelum est: tapes solus */
        si (n.y > IACENS || genus == TERRENUM_MOLES_LAMINA)
        {
            /* tapes supra tabulam eminentem */
            si (   n.y > IACENS && _strepitus(medium.x * 0.8f,
                medium.z * 0.8f, RIVUS_MUSCI, semen)
                > 1.0f - 0.42f * humor)
            {
                _polygonum_addere(&c, t, III, stereometria_scalare(n,
                    MUSCUS_ANTE), (i8)(_fortuna((s32)floor(
                    (f64)medium.x), (s32)floor((f64)medium.z),
                    RIVUS_COLORIS, semen) < 0.5f ? TERRENUM_UMOR_MUSCUS
                    : TERRENUM_UMOR_MUSCUS_OBSCURUS));
            }
        }
        alioquin
        {
            _rimas_vestire(&c, &iuncturae, t, medium, n, humor, semen);
        }
    }
    si (c.fracta)
    {
        memset(exitus, ZEPHYRUM, magnitudo(*exitus));
        redde FALSUM;
    }
    redde VERUM;
}
