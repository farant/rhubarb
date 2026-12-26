/* genitor_cautes.c - vide genitor_cautes.h */
#include "genitor_cautes.h"
#include "genitor_scopulus.h"
#include "granitum.h"
#include "granitum_iuncturae.h"
#include "granitum_superficies.h"
#include "polyhedrum.h"
#include "solidum.h"
#include "statua_structor.h"
#include "fixus.h"
#include <math.h>

/* quattuor prima eadem ac scopuli: genitor_scopulus_columna ea
 * legit */
#define PAR_LATITUDO    (GRANITUM_PARAMETRA)
#define PAR_LONGITUDO   (GRANITUM_PARAMETRA + I)
#define PAR_ALTITUDO    (GRANITUM_PARAMETRA + II)
#define PAR_EROSIO      (GRANITUM_PARAMETRA + III)
#define PAR_IUNCTURAE   (GRANITUM_PARAMETRA + IV)
#define PAR_HIATUS      (GRANITUM_PARAMETRA + V)
#define PAR_ROTUNDITAS  (GRANITUM_PARAMETRA + VI)
#define PAR_SUMMUM      (GRANITUM_PARAMETRA + VII)
#define PAR_CAVA        (GRANITUM_PARAMETRA + VIII)
#define PAR_FRACTA      (GRANITUM_PARAMETRA + IX)
#define PAR_RUINA       (GRANITUM_PARAMETRA + X)
#define PAR_SEPULTURA   (GRANITUM_PARAMETRA + XI)
#define PAR_CELLA       (GRANITUM_PARAMETRA + XII)
#define PROPRIA         XIII

#define MAXIMUM  GENITOR_SCOPULUS_LATUS_MAXIMUM

/* ratio lectionis maioris tegulae (non integra, ne congruant) */
#define MIXTIO_MENSURARUM  5.3f

/* PONDERA verticum (materia-proiecta-spec P7). Expositio: quota
 * pars IX radiorum sursum missorum per EXPOSITIO_LONGE unitates
 * petram non tangit. Stria: in facie ardua, quam prope supra
 * verticem (intra STRIA_ALTE) facies desinit - ora summa aut os
 * rimae, unde aqua defluit */
#define TEMPESTAS_VIS     1.0f
#define EXPOSITIO_LONGE   3.0f
#define EXPOSITIO_GRADUS  X
#define STRIA_ALTE        3.0f
#define STRIA_ARDUA       0.4f

#define RIVUS_LOCI       311u
#define RIVUS_CAVI       331u
#define RIVUS_IUNCTURAE  337u
#define RIVUS_HIATUS     347u
#define RIVUS_FRACTI     349u
#define RIVUS_RUINAE     353u

/* quantum cellula in vicinam servatam producitur */
#define EXTENSIO        0.75f
/* rima: profunditas in latitudinibus suis; variatio et periodus
 * secundum longum */
#define RIMAE_PROFUNDUM  2.5f
/* crustae minus: moles summa in collo tenui non stet */
#define RIMAE_CRUSTAE    1.0f
#define RIMAE_VARIATIO   0.85f
#define RIMAE_PERIODUS   2.5f

#define PISCINA_LABORIS  ((memoriae_index)XVI * MXXIV * MXXIV)

hic_manens constans GenitorParametrum PARAMETRA_CAUTIS[PROPRIA] = {
    { "latitudo", "blocks along joint set A", 1.0f, 5.0f, 3.0f, 1.0f },
    { "longitudo", "blocks along joint set B", 1.0f, 5.0f, 3.0f, 1.0f },
    { "altitudo", "blocks high (sheets)", 1.0f, 5.0f, 3.0f, 1.0f },
    { "erosio", "how far the columns are worn down",
        0.0f, 1.0f, 0.5f, 0.05f },
    { "iuncturae", "share of joints that stand open",
        0.0f, 1.0f, 0.6f, 0.05f },
    { "hiatus", "width of an open joint at its mouth",
        0.2f, 1.2f, 0.5f, 0.05f },
    { "rotunditas", "weathering reach at the foot",
        0.0f, 1.5f, 0.1f, 0.05f },
    { "summum", "extra weathering reach at the top",
        0.0f, 2.0f, 0.25f, 0.05f },
    { "cava", "share of face blocks fallen out",
        0.0f, 0.6f, 0.15f, 0.05f },
    { "fracta", "fresh hard breaks", 0.0f, 4.0f, 1.0f, 1.0f },
    { "ruina", "fallen blocks at the foot", 0.0f, 6.0f, 2.0f, 1.0f },
    { "sepultura", "share of the bottom sheet below ground",
        0.0f, 0.9f, 0.2f, 0.05f },
    { "cella", "mesh cell: 0 = 0.5 .. 3 = 0.18 units",
        0.0f, 3.0f, 2.0f, 1.0f }
};

interior s32
_numerus (
    f32 valor,
    s32 infimus,
    s32 summus)
{
    s32 n = valor < 0.0f ? ZEPHYRUM : (s32)(valor + 0.5f);

    redde fixus_coge(n, infimus, summus);
}

interior f32
_coge (
    f32 v,
    f32 infimus,
    f32 summus)
{
    redde !(v > infimus) ? infimus : v > summus ? summus : v;
}

/* fortuitum [0, 1) ex tribus indicibus et rivo */
interior f32
_fortuna (
    s32 a,
    s32 b,
    s32 l,
    i32 rivus,
    i32 semen)
{
    redde (f32)fixus_fortuitum(fixus_dispersio((i32)a, (i32)b,
        (i32)l), rivus, semen) / (f32)FIXUS_UNUM;
}

/* quod generatio per gradus fert */
nomen structura {
          constans f32* v;
     GranitumIuncturae  iuncturae;
    StereometriaVector  origo;
                   s32  columnae[MAXIMUM][MAXIMUM];
                   b32  excisae[MAXIMUM][MAXIMUM][MAXIMUM];
                   s32  initium[GRANITUM_IUNCTURAE_ORDINES];
                   s32  lata;
                   s32  longa;
                   s32  alta;
                   i32  semen;
} Cautes;

/* cellula (a, b, l) in columna sua est? */
interior b32
_in_columna (
    constans Cautes* c,
                s32  a,
                s32  b,
                s32  l)
{
    redde a >= ZEPHYRUM && b >= ZEPHYRUM && l >= ZEPHYRUM
        && a < c->lata && b < c->longa && l < c->columnae[a][b];
}

/* cellula in facie quam fortuna excidere vult (columna media
 * numquam) */
interior b32
_excidere_vult (
    constans Cautes* c,
                s32  a,
                s32  b,
                s32  l)
{
    si (   !_in_columna(c, a, b, l)
        || (a == (c->lata - I) / II && b == (c->longa - I) / II))
    {
        redde FALSUM;
    }
    si (   _in_columna(c, a - I, b, l) && _in_columna(c, a + I, b, l)
        && _in_columna(c, a, b - I, l) && _in_columna(c, a, b + I, l))
    {
        redde FALSUM;
    }
    redde _fortuna(a, b, l, RIVUS_CAVI, c->semen) < c->v[PAR_CAVA];
}

/* GRADUS II: quae cellulae excidunt. Cellula super quam alia iacet
 * excidit solum si superior a latere tenetur: a columna vicina quae
 * ad eam pertingit et in his duabus crustis nihil perdit. Aliter
 * moles in aere penderet */
interior vacuum
_excisas_computare (
    Cautes* c)
{
    hic_manens constans s32 VICINAE[IV][II] = {
        { -1, 0 }, { 1, 0 }, { 0, -1 }, { 0, 1 }
    };
    s32 a;
    s32 b;
    s32 l;
    s32 k;

    per (a = ZEPHYRUM; a < MAXIMUM; a++)
    {
        per (b = ZEPHYRUM; b < MAXIMUM; b++)
        {
            per (l = ZEPHYRUM; l < MAXIMUM; l++)
            {
                b32 tenetur = !_in_columna(c, a, b, l + I);

                per (k = ZEPHYRUM; k < IV && !tenetur; k++)
                {
                    s32 va = a + VICINAE[k][ZEPHYRUM];
                    s32 vb = b + VICINAE[k][I];

                    tenetur = _in_columna(c, va, vb, l + I)
                        && !_excidere_vult(c, va, vb, l)
                        && !_excidere_vult(c, va, vb, l + I);
                }
                c->excisae[a][b][l] = tenetur
                    && _excidere_vult(c, a, b, l);
            }
        }
    }
}

/* cellula (a, b, l) servatur? (in columna, nec excisa) */
interior b32
_tenet (
    constans Cautes* c,
                s32  a,
                s32  b,
                s32  l)
{
    redde _in_columna(c, a, b, l) && !c->excisae[a][b][l];
}

/* planum petrae in spatium reticuli (origine demota) */
interior PolyhedrumPlanum
_planum_movere (
      PolyhedrumPlanum p,
    StereometriaVector origo)
{
    p.distantia -= stereometria_productum(p.normalis, origo);
    redde p;
}

/* GRADUS I et II: corpus ex cellulis servatis */
interior vacuum
_corpus (
    constans Cautes* c,
            Solidum* s)
{
    PolyhedrumPlanum plana[VI];
                 s32 indices[GRANITUM_IUNCTURAE_ORDINES];
                 s32 a;
                 s32 b;
                 s32 l;
                 i32 k;

    per (a = ZEPHYRUM; a < c->lata; a++)
    {
        per (b = ZEPHYRUM; b < c->longa; b++)
        {
            per (l = ZEPHYRUM; l < c->columnae[a][b]; l++)
            {
                b32 vicinae[VI];

                si (!_tenet(c, a, b, l))
                {
                    perge;
                }
                indices[ZEPHYRUM]  = c->initium[ZEPHYRUM] + a;
                indices[I]         = c->initium[I] + b;
                indices[II]        = c->initium[II] + l;
                granitum_iuncturae_plana(&c->iuncturae, indices,
                    plana);
                vicinae[ZEPHYRUM]  = _tenet(c, a - I, b, l);
                vicinae[I]         = _tenet(c, a + I, b, l);
                vicinae[II]        = _tenet(c, a, b - I, l);
                vicinae[III]       = _tenet(c, a, b + I, l);
                /* infra crustam imam petra continuatur */
                vicinae[IV]        = l == ZEPHYRUM
                    || _tenet(c, a, b, l - I);
                vicinae[V]         = _tenet(c, a, b, l + I);
                per (k = ZEPHYRUM; k < VI; k++)
                {
                    plana[k] = _planum_movere(plana[k], c->origo);
                    si (vicinae[k])
                    {
                        plana[k].distantia += EXTENSIO;
                    }
                }
                solidum_addere(s, plana, VI, stereometria_vector(
                    0.0f, 0.0f, 0.0f), 0.0f);
            }
        }
    }
}

/* GRADUS III: moles parvae ad pedem. Forma cellulae petrae minuta;
 * locus: a margine craticulae versus medium donec petra prope est */
interior vacuum
_ruina (
    constans Cautes* c,
            Solidum* s)
{
    PolyhedrumPlanum plana[VI];
    PolyhedrumPlanum moles[VI];
                 s32 numerus = _numerus(c->v[PAR_RUINA], ZEPHYRUM, VI);
                 f32 medium_x = s->origo.x
                     + (f32)(s->lata - I) * s->gradus * 0.5f;
                 f32 medium_z = s->origo.z
                     + (f32)(s->longa - I) * s->gradus * 0.5f;
                 f32 longe = (f32)(s->lata > s->longa ? s->lata
                     : s->longa) * s->gradus * 0.5f;
                 s32 n;
                 i32 k;

    si (numerus < I)
    {
        redde;
    }
    granitum_iuncturae_plana(&c->iuncturae, c->initium, plana);
    per (n = ZEPHYRUM; n < numerus; n++)
    {
        StereometriaVector centrum = granitum_iuncturae_centrum(
            &c->iuncturae, c->initium);
        StereometriaVector locus;
                       f32 angulus = 6.2831853f
                           * _fortuna(n, I, ZEPHYRUM, RIVUS_RUINAE,
                           c->semen);
                       f32 mensura = 0.25f + 0.25f
                           * _fortuna(n, II, ZEPHYRUM, RIVUS_RUINAE,
                           c->semen);
                       f32 spatium = 0.3f + 0.9f
                           * _fortuna(n, III, ZEPHYRUM, RIVUS_RUINAE,
                           c->semen);
                       f32 versus_x = (f32)cos((f64)angulus);
                       f32 versus_z = (f32)sin((f64)angulus);
                       f32 t;
                       f32 radius = 0.0f;

        /* a longinquo intro: ubi petra primum prope est */
        per (t = longe; t > 0.0f; t -= s->gradus)
        {
            locus = stereometria_vector(medium_x + versus_x * t, 0.1f,
                medium_z + versus_z * t);
            si (solidum_legere(s, locus) < spatium)
            {
                frange;
            }
        }
        si (!(t > 0.0f))
        {
            perge;
        }
        per (k = ZEPHYRUM; k < VI; k++)
        {
            /* planum circa centrum cellulae minutum et ad locum
             * motum */
            f32 ad_centrum = plana[k].distantia
                - stereometria_productum(plana[k].normalis, centrum);

            moles[k].normalis   = plana[k].normalis;
            moles[k].distantia  = stereometria_productum(
                plana[k].normalis, locus) + ad_centrum * mensura;
            si (ad_centrum * mensura > radius)
            {
                radius = ad_centrum * mensura;
            }
        }
        /* intra craticulam solum (ne facies in margine secetur) */
        radius *= 2.0f;
        si (   locus.x - radius < s->origo.x + s->gradus
            || locus.z - radius < s->origo.z + s->gradus
            || locus.x + radius > s->origo.x
                + (f32)(s->lata - II) * s->gradus
            || locus.z + radius > s->origo.z
                + (f32)(s->longa - II) * s->gradus)
        {
            perge;
        }
        solidum_addere(s, moles, VI, locus, radius + s->gradus * 2.0f);
    }
}

/* GRADUS IV: pars iuncturarum interiorum rima fit */
interior vacuum
_iuncturas_aperire (
     constans Cautes* c,
             Solidum* s,
    constans Solidum* corpus)
{
                 s32 numeri[GRANITUM_IUNCTURAE_ORDINES];
                 f32 pars    = _coge(c->v[PAR_IUNCTURAE], 0.0f, 1.0f);
                 f32 hiatus  = _coge(c->v[PAR_HIATUS], 0.2f, 1.2f);
                 s32 ordo;
                 s32 n;

    numeri[ZEPHYRUM]  = c->lata;
    numeri[I]         = c->longa;
    numeri[II]        = c->alta;
    per (ordo = ZEPHYRUM; ordo < GRANITUM_IUNCTURAE_ORDINES; ordo++)
    {
        per (n = I; n < numeri[ordo]; n++)
        {
            s32 index = c->initium[ordo] + n;
            f32 locus;
            f32 latitudo;

            /* crustae rarius aperiuntur quam iuncturae erectae */
            si (!(_fortuna(ordo, index, ZEPHYRUM, RIVUS_IUNCTURAE,
                c->semen) < (ordo == II ? pars * 0.5f : pars)))
            {
                perge;
            }
            latitudo = hiatus * (0.6f + 0.8f * _fortuna(ordo, index,
                ZEPHYRUM, RIVUS_HIATUS, c->semen));
            /* rima cella tenuior in reticulo non apparet */
            si (latitudo < s->gradus * 1.5f)
            {
                latitudo = s->gradus * 1.5f;
            }
            locus = granitum_iuncturae_locus(&c->iuncturae, (i32)ordo,
                index) - stereometria_productum(
                c->iuncturae.normales[ordo], c->origo);
            solidum_sulcare(s, corpus, c->iuncturae.normales[ordo],
                locus,
                latitudo, latitudo * (ordo == II ? RIMAE_CRUSTAE
                    : RIMAE_PROFUNDUM), RIMAE_VARIATIO,
                RIMAE_PERIODUS, fixus_dispersio((i32)ordo, (i32)index,
                    c->semen));
        }
    }
}

/* GRADUS VI: plana dura angulos superiores abscindunt */
interior vacuum
_frangere (
    constans Cautes* c,
            Solidum* s)
{
    PolyhedrumPlanum planum;
                 s32 numerus = _numerus(c->v[PAR_FRACTA], ZEPHYRUM,
                     IV);
                 s32 n;

    per (n = ZEPHYRUM; n < numerus; n++)
    {
        f32 angulus = 6.2831853f * _fortuna(n, I, ZEPHYRUM,
            RIVUS_FRACTI, c->semen);
        /* sursum XX .. LX gradus */
        f32 elevatio = 0.35f + 0.7f * _fortuna(n, II, ZEPHYRUM,
            RIVUS_FRACTI, c->semen);
        f32 quantum = 0.5f + 1.3f * _fortuna(n, III, ZEPHYRUM,
            RIVUS_FRACTI, c->semen);
                       f32 fulcrum;
        StereometriaVector directio = stereometria_vector(
            (f32)(cos((f64)angulus) * cos((f64)elevatio)),
            (f32)sin((f64)elevatio),
            (f32)(sin((f64)angulus) * cos((f64)elevatio)));

        si (!solidum_fulcrum(s, directio, &fulcrum))
        {
            redde;
        }
        /* aufertur quod ultra (fulcrum - quantum) secundum
         * directionem iacet */
        planum.normalis   = stereometria_scalare(directio, -1.0f);
        planum.distantia  = -(fulcrum - quantum);
        solidum_demere(s, &planum, I, stereometria_vector(0.0f, 0.0f,
            0.0f), 0.0f, 0.0f);
    }
}

/* normalis superficiei in loco: declivitas campi (extra spectat) */
interior StereometriaVector
_normalis_campi (
      constans Solidum* s,
    StereometriaVector  p)
{
                   f32 h = s->gradus * 0.5f;
    StereometriaVector n = stereometria_vector(
        solidum_legere(s, stereometria_vector(p.x + h, p.y, p.z))
            - solidum_legere(s, stereometria_vector(p.x - h, p.y,
                p.z)),
        solidum_legere(s, stereometria_vector(p.x, p.y + h, p.z))
            - solidum_legere(s, stereometria_vector(p.x, p.y - h,
                p.z)),
        solidum_legere(s, stereometria_vector(p.x, p.y, p.z + h))
            - solidum_legere(s, stereometria_vector(p.x, p.y,
                p.z - h)));

    si (stereometria_longitudo(n) < 0.000001f)
    {
        redde stereometria_vector(0.0f, 1.0f, 0.0f);
    }
    redde stereometria_normalizare(n);
}

/* pondera verticis: pondera[0] expositio, pondera[1] stria */
interior vacuum
_pondera (
      constans Solidum* s,
    StereometriaVector  p,
                   f32  pondera[II])
{
    hic_manens constans f32 RADII[IX][III] = {
        { 0.0f, 1.0f, 0.0f },
        { 0.707f, 0.707f, 0.0f }, { -0.707f, 0.707f, 0.0f },
        { 0.0f, 0.707f, 0.707f }, { 0.0f, 0.707f, -0.707f },
        { 0.66f, 0.34f, 0.66f }, { -0.66f, 0.34f, 0.66f },
        { 0.66f, 0.34f, -0.66f }, { -0.66f, 0.34f, -0.66f }
    };
    StereometriaVector n = _normalis_campi(s, p);
    StereometriaVector initium = stereometria_addere(p,
        stereometria_scalare(n, s->gradus * 0.8f));
                   s32 aperti = ZEPHYRUM;
                   s32 r;
                   s32 k;

    per (r = ZEPHYRUM; r < IX; r++)
    {
        b32 apertus = VERUM;

        per (k = I; k <= EXPOSITIO_GRADUS && apertus; k++)
        {
            f32 t = EXPOSITIO_LONGE * (f32)k / (f32)EXPOSITIO_GRADUS;

            si (solidum_legere(s, stereometria_vector(
                initium.x + RADII[r][ZEPHYRUM] * t,
                initium.y + RADII[r][I] * t,
                initium.z + RADII[r][II] * t)) < 0.0f)
            {
                apertus = FALSUM;
            }
        }
        aperti += apertus ? I : ZEPHYRUM;
    }
    pondera[ZEPHYRUM]  = (f32)aperti / 9.0f;
    pondera[I]         = 0.0f;
    si (n.y < STRIA_ARDUA && n.y > -STRIA_ARDUA)
    {
        f32 h;

        /* sursum secundum faciem: ubi punctum paulo INTRA faciem
         * iam aer est, facies ibi desinit */
        per (h = s->gradus; h <= STRIA_ALTE; h += s->gradus)
        {
            si (solidum_legere(s, stereometria_vector(
                    p.x - n.x * s->gradus * 1.5f, p.y + h,
                    p.z - n.z * s->gradus * 1.5f)) > 0.0f)
            {
                pondera[I] = 1.0f - h / STRIA_ALTE;
                frange;
            }
        }
    }
}

interior Statua*
_gignere (
    constans GenitorPetitio* petitio,
                    Piscina* piscina)
{
    hic_manens constans f32  GRADUS[IV] = { 0.5f, 0.35f, 0.25f, 0.18f };
               constans f32* v = petitio->valores;
             StatuaStructor* structor = statua_structor_creare(piscina);
                    Piscina* labor;
                    Solidum* solidum;
                     Cautes  c;
           PolyhedrumPlanum  plana[VI];
         StereometriaVector  primum;
         StereometriaVector  ultimum;
         StereometriaVector  imum;
         StereometriaVector  summum;
         StereometriaVector* anguli;
                        s32  indices[GRANITUM_IUNCTURAE_ORDINES];
                        f32  sepultura;
                        f32  gradus;
                        f32  rotunditas;
                        s32  materia;
                        i32  triangula;
                        s32  a;
                        s32  b;
                        i32  k;

    si (   !structor || !granitum_iuncturae_parare(v, ZEPHYRUM,
        &c.iuncturae))
    {
        redde NIHIL;
    }
    c.v      = v;
    c.semen  = petitio->semen;
    c.lata   = _numerus(v[PAR_LATITUDO], I, MAXIMUM);
    c.longa  = _numerus(v[PAR_LONGITUDO], I, MAXIMUM);
    c.alta   = _numerus(v[PAR_ALTITUDO], I, MAXIMUM);
    per (a = ZEPHYRUM; a < MAXIMUM; a++)
    {
        per (b = ZEPHYRUM; b < MAXIMUM; b++)
        {
            c.columnae[a][b] = genitor_scopulus_columna(v, c.semen,
                a, b);
        }
    }
    _excisas_computare(&c);
    /* locus et origo ut in scopulo */
    c.initium[ZEPHYRUM] = (s32)(fixus_dispersio(c.semen, I,
        RIVUS_LOCI) & 63u) - XXXII;
    c.initium[I] = (s32)(fixus_dispersio(c.semen, II, RIVUS_LOCI)
        & 63u) - XXXII;
    c.initium[II] = (s32)(fixus_dispersio(c.semen, III, RIVUS_LOCI)
        & 7u);
    primum = granitum_iuncturae_centrum(&c.iuncturae, c.initium);
    indices[ZEPHYRUM] = c.initium[ZEPHYRUM] + c.lata - I;
    indices[I] = c.initium[I] + c.longa - I;
    indices[II] = c.initium[II];
    ultimum = granitum_iuncturae_centrum(&c.iuncturae, indices);
    granitum_iuncturae_plana(&c.iuncturae, c.initium, plana);
    sepultura = _coge(v[PAR_SEPULTURA], 0.0f, 0.9f);
    c.origo.x = (primum.x + ultimum.x) * 0.5f;
    c.origo.z = (primum.z + ultimum.z) * 0.5f;
    c.origo.y  = -plana[IV].distantia + sepultura
        * (plana[V].distantia + plana[IV].distantia);

    /* fines craticulae: centra cellularum proximarum EXTRA acervum
     * (octo anguli) omnia continent */
    imum    = stereometria_vector(1.0e9f, 0.0f, 1.0e9f);
    summum  = stereometria_vector(-1.0e9f, 0.0f, -1.0e9f);
    per (k = ZEPHYRUM; k < VIII; k++)
    {
        StereometriaVector p;

        indices[ZEPHYRUM] = (k & I) ? c.initium[ZEPHYRUM] + c.lata
            : c.initium[ZEPHYRUM] - I;
        indices[I] = (k & II) ? c.initium[I] + c.longa
            : c.initium[I] - I;
        indices[II] = (k & IV) ? c.initium[II] + c.alta
            : c.initium[II] - I;
        p = stereometria_subtrahere(granitum_iuncturae_centrum(
            &c.iuncturae, indices), c.origo);
        imum.x    = p.x < imum.x ? p.x : imum.x;
        imum.z    = p.z < imum.z ? p.z : imum.z;
        summum.x  = p.x > summum.x ? p.x : summum.x;
        summum.y  = p.y > summum.y ? p.y : summum.y;
        summum.z  = p.z > summum.z ? p.z : summum.z;
    }
    gradus  = GRADUS[_numerus(v[PAR_CELLA], ZEPHYRUM, III)];
    /* reticulum infra humum apertum: duae cellae sub ea */
    imum.y  = -2.0f * gradus;
    labor   = piscina_generare_dynamicum("genitor_cautes",
        PISCINA_LABORIS);
    si (!labor)
    {
        redde NIHIL;
    }
    solidum = solidum_creare(labor,
        (s32)((summum.x - imum.x) / gradus) + II,
        (s32)((summum.y - imum.y) / gradus) + II,
        (s32)((summum.z - imum.z) / gradus) + II, gradus, imum);
    si (!solidum)
    {
        piscina_destruere(labor);
        redde NIHIL;
    }
    _corpus(&c, solidum);
    _ruina(&c, solidum);
    /* rimae a superficie corporis integri mensurantur */
    _iuncturas_aperire(&c, solidum, solidum_duplicare(solidum,
        labor));
    rotunditas = _coge(v[PAR_ROTUNDITAS], 0.0f, 1.5f);
    si (!solidum_atterere(solidum, rotunditas, rotunditas
        + _coge(v[PAR_SUMMUM], 0.0f, 2.0f)))
    {
        piscina_destruere(labor);
        redde NIHIL;
    }
    _frangere(&c, solidum);
    /* micae et quod fractura a corpore separavit */
    (vacuum)solidum_purgare(solidum, 0.0f);
    si (   !solidum_reticulum_acutum(solidum, labor, 1.0f, &anguli,
               &triangula)
        || triangula < I)
    {
        piscina_destruere(labor);
        redde NIHIL;
    }
    /* superficies: tegula graniti (eadem ac molis) PROIECTA - per
     * locum in statua lecta, quia reticulum coordinatas non habet.
     * Tegula in unitatibus: pollices per XXIV */
    {
        GranitumSuperficiesPetitio superficies;
                     TexturaGenita tabulae;

        granitum_superficies_ordinaria(v, &superficies);
        superficies.semen = petitio->semen;
        si (!granitum_superficies_generare(&superficies, labor,
            &tabulae))
        {
            piscina_destruere(labor);
            redde NIHIL;
        }
        materia = statua_structor_materia_texturae(structor,
            &tabulae.color);
        si (   materia < ZEPHYRUM
            || !statua_structor_tabulam_normalium(structor, materia,
                &tabulae.normales, 1.0f)
            || !statua_structor_tabulam_physicam(structor, materia,
                &tabulae.physica, 1.0f)
            || !statua_structor_materiam_proicere(structor, materia,
                superficies.tegula / 24.0f)
            || !statua_structor_materiam_miscere(structor, materia,
                MIXTIO_MENSURARUM)
            || !statua_structor_materiae_tempestatem(structor,
                materia, TEMPESTAS_VIS))
        {
            piscina_destruere(labor);
            redde NIHIL;
        }
    }
    per (k = ZEPHYRUM; k < triangula; k++)
    {
        StereometriaVector n = stereometria_normalizare(
            stereometria_crux(
                stereometria_subtrahere(anguli[k * III + I],
                    anguli[k * III]),
                stereometria_subtrahere(anguli[k * III + II],
                    anguli[k * III])));

        f32 pondera[VI];

        _pondera(solidum, anguli[k * III], &pondera[ZEPHYRUM]);
        _pondera(solidum, anguli[k * III + I], &pondera[II]);
        _pondera(solidum, anguli[k * III + II], &pondera[IV]);
        statua_structor_triangulum(structor, materia, anguli[k * III],
            anguli[k * III + I], anguli[k * III + II],
            stereometria_subtrahere(anguli[k * III], n), pondera);
    }
    piscina_destruere(labor);
    redde statua_structor_triangula(structor) > ZEPHYRUM
        ? statua_structor_finire(structor) : NIHIL;
}

constans Genitor*
genitor_cautes (vacuum)
{
    hic_manens constans Genitor CAUTES = {
        "cautes", "granite outcrop (one mesh carved from a volume)",
        PARAMETRA_CAUTIS, PROPRIA, _gignere, &GRANITUM_FAMILIA,
        "9.1 outcrop (volume)", VERUM
    };

    redde &CAUTES;
}
