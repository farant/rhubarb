/* gigas_pictura.c - vide gigas_pictura.h */

#include "gigas_pictura.h"
#include "statua_mensura.h"
#include "statua_structor.h"
#include "stereometria.h"
#include <math.h>
#include <string.h>

#define PI                3.14159265f
#define NOTAE_LATERA      XXXII        /* circuli signati */
#define UNDAE_SPATIUM     0.85f        /* inter lapides undae */
#define UNDAE_LAPIDES     CLX
#define UNDAE_VARII       III
#define UNDAE_LAPSUS      3.0f         /* solum tam infra: hiatus */
#define MIXTIO            0.12f
#define MIXTIO_DORMIENTIS 1.6f         /* lente in acervum considit */
#define SAXI_ALTITUDO     1.35f
#define HAERET_INITIUM    0.4f         /* post ictum: finis slam */
#define TITUBAT_INITIUM   0.8f
#define STELLAE           IV
#define CLAVAE_CASUS      0.1f         /* post ictum adhuc deprimitur */
#define ROTATUS_ORBIS     0.48f        /* secundae per gyrum */
#define LINEAE_MARGO      0.13f

nomen enumeratio {
    CYCLUS_QUIES = ZEPHYRUM,
    CYCLUS_GRESSUS,
    CYCLUS_SURGIT,
    CYCLUS_RUGIT,
    CYCLUS_IACIT,
    CYCLUS_QUASSAT,
    CYCLUS_FESSUS,
    CYCLUS_EXTRAHIT,
    CYCLUS_VERRIT_DEXTRO,
    CYCLUS_VERRIT_SINISTRO,
    CYCLUS_TITUBAT,
    CYCLUS_MORITUR,
    CYCLUS_FERIT,                      /* hinc trucis solius */
    CYCLUS_SALIT,
    CYCLUS_ROTATUM_PARAT,
    CYCLUS_ROTAT,
    CYCLUS_VERTIGO,
    CYCLUS_CURSUM_PARAT,
    CYCLUS_CURRIT,
    CYCLI
} GigantisCyclus;

nomen structura {
        constans Statua* statua;
     StereometriaMatrix* matrices;
} Forma;

structura GigasPictura {
                Piscina* piscina;
                  Forma  gigas;
        constans Statua* alba;
        constans Statua* rubra;
                    s32  cycli[CYCLI];
                    f32  tollit;           /* momenta in cyclis */
                    f32  iacit;
                    f32  quassat;
                    f32  verrendi_initium;
                    f32  verrendi_finis;
                    b32  trux;
                    f32  ferit;
                    f32  saltus;
                    f32  salit;            /* descendit */
                    s32  pugni[II];        /* nodi */
                    f32  altitudo;         /* statuae */
                    f32  pes;
                  Forma  saxum;
                    f32  saxi_scala;
                  Forma  nota;             /* discus locum implens */
                  Forma  notae_margo;
                  Forma  fascia;           /* linea signata: x -I .. I,
                                            * z 0 .. I */
                  Forma  fasciae_margo;
                  Forma  stella;
                  Forma  unda[UNDAE_VARII];
                  Gigas  nunc;
                  Gigas  prior;
          PugnaCreatura  corpus;
          PugnaCreatura  corpus_prius;
             GigasMores  mores;
                    b32  candor;           /* laesus albet */
                    b32  admonitio;        /* ante ictum rubet */
                    b32  ambulat;
                    b32  paratum;
    constans PugnaTerra* terra;            /* NIHIL: planum in 0 */
                    /* cyclus currens; prior in novum miscetur */
                    s32 cyclus;
                    f32 tempus;
                    s32 cyclus_prior;
                    f32 tempus_prius;
                    f32 mutatus;          /* tempus mundi */
                    f32 mixtio;           /* secundae */
};


/* ==================================================
 * Formae
 * ================================================== */

interior StereometriaVector
_v (
    f32 x,
    f32 y,
    f32 z)
{
    redde stereometria_vector(x, y, z);
}

interior StereometriaMatrix*
_matrices (
             Piscina* piscina,
     constans Statua* statua)
{
    StereometriaMatrix* m = (StereometriaMatrix*)
        piscina_allocare_ordinatum(piscina, statua->nodorum
            * magnitudo(StereometriaMatrix), VIII);

    si (m)
    {
        statua_positura(statua, -I, 0.0f, m);
    }
    redde m;
}

interior b32
_finire (
           Piscina* piscina,
    StatuaStructor* s,
             Forma* forma)
{
    forma->statua = statua_structor_finire(s);
    si (!forma->statua)
    {
        redde FALSUM;
    }
    forma->matrices = _matrices(piscina, forma->statua);
    redde forma->matrices != NIHIL;
}

/* statua eadem, materiis tinctis: pars 0 color suus, I color datus.
 * Vertices communes sunt */
interior constans Statua*
_tingere (
            Piscina* piscina,
    constans Statua* statua,
                f32  rubrum,
                f32  viride,
                f32  caeruleum,
                f32  pars,
                b32  lucet)
{
    Statua* nova = (Statua*)piscina_allocare_ordinatum(piscina,
        magnitudo(*nova), VIII);
       i32 k;

    si (!nova)
    {
        redde NIHIL;
    }
    *nova           = *statua;
    nova->materiae  = (StatuaMateria*)piscina_allocare_ordinatum(
        piscina, (statua->materiarum + I) * magnitudo(StatuaMateria),
        VIII);
    si (!nova->materiae)
    {
        redde NIHIL;
    }
    per (k = ZEPHYRUM; k < statua->materiarum; k++)
    {
        StatuaMateria* m = &nova->materiae[k];

        *m                  = statua->materiae[k];
        m->color[ZEPHYRUM]  += (rubrum - m->color[ZEPHYRUM]) * pars;
        m->color[I]         += (viride - m->color[I]) * pars;
        m->color[II]        += (caeruleum - m->color[II]) * pars;
        si (lucet)
        {
            m->emissiva = VERUM;
            si (m->limen_alpha < 0.0f)
            {
                m->textura = -I;
            }
        }
    }
    redde nova;
}

/* anulus planus radio externo I; @interna 0: discus */
interior b32
_circulum_struere (
          GigasPictura* p,
                 Forma* forma,
                   f32  interna,
                   f32  r,
                   f32  g,
                   f32  b)
{
    StatuaStructor* s = statua_structor_creare(p->piscina);
               s32  color;
               i32  k;

    si (!s)
    {
        redde FALSUM;
    }
    color = statua_structor_materia(s, r, g, b, VERUM);
    per (k = ZEPHYRUM; k < NOTAE_LATERA; k++)
    {
        f32 a    = (f32)k * 2.0f * PI / (f32)NOTAE_LATERA;
        f32 c    = (f32)(k + I) * 2.0f * PI / (f32)NOTAE_LATERA;
        f32 a_x  = (f32)cos((f64)a);
        f32 a_z  = (f32)sin((f64)a);
        f32 c_x  = (f32)cos((f64)c);
        f32 c_z  = (f32)sin((f64)c);

        statua_structor_triangulum(s, color, _v(a_x, 0.0f, a_z),
            _v(c_x, 0.0f, c_z), _v(a_x * interna, 0.0f, a_z * interna),
            _v(0.0f, -5.0f, 0.0f), NIHIL);
        statua_structor_triangulum(s, color, _v(c_x, 0.0f, c_z),
            _v(c_x * interna, 0.0f, c_z * interna), _v(a_x * interna,
            0.0f, a_z * interna), _v(0.0f, -5.0f, 0.0f), NIHIL);
    }
    si (!_finire(p->piscina, s, forma))
    {
        redde FALSUM;
    }
    forma->statua->materiae[color].emissiva    = VERUM;
    forma->statua->materiae[color].sine_umbra  = VERUM;
    redde VERUM;
}

/* quadratum planum lucens */
interior b32
_fasciam_struere (
    GigasPictura* p,
           Forma* forma,
             f32  r,
             f32  g,
             f32  b)
{
    StatuaStructor* s = statua_structor_creare(p->piscina);
               s32  color;

    si (!s)
    {
        redde FALSUM;
    }
    color = statua_structor_materia(s, r, g, b, VERUM);
    statua_structor_triangulum(s, color, _v(-1.0f, 0.0f, 0.0f),
        _v(1.0f, 0.0f, 0.0f), _v(1.0f, 0.0f, 1.0f),
        _v(0.0f, -5.0f, 0.0f), NIHIL);
    statua_structor_triangulum(s, color, _v(-1.0f, 0.0f, 0.0f),
        _v(1.0f, 0.0f, 1.0f), _v(-1.0f, 0.0f, 1.0f),
        _v(0.0f, -5.0f, 0.0f), NIHIL);
    si (!_finire(p->piscina, s, forma))
    {
        redde FALSUM;
    }
    forma->statua->materiae[color].emissiva    = VERUM;
    forma->statua->materiae[color].sine_umbra  = VERUM;
    redde VERUM;
}

interior b32
_minora_struere (
    GigasPictura* p)
{
    StatuaStructor* s;
               s32  a;
               s32  b;
               i32  k;

    /* unda: lapides e solo erumpentes, acies lucens; latus x secundum
     * tangentem */
    per (k = ZEPHYRUM; k < UNDAE_VARII; k++)
    {
        f32 u = (f32)k * 0.09f;

        s = statua_structor_creare(p->piscina);
        a = statua_structor_materia(s, 122.0f, 128.0f, 116.0f, FALSUM);
        b = statua_structor_materia(s, 255.0f, 232.0f, 150.0f, FALSUM);
        statua_structor_capsa(s, a, _v(0.0f, -0.3f, 0.0f),
            _v(0.82f, 0.6f + u, 0.42f));
        statua_structor_capsa(s, a, _v(0.2f - u, -0.3f, 0.1f),
            _v(0.36f, 0.78f - u, 0.34f));
        statua_structor_capsa(s, b, _v(0.0f, -0.02f, 0.26f),
            _v(0.84f, 0.1f, 0.12f));
        si (!_finire(p->piscina, s, &p->unda[k]))
        {
            redde FALSUM;
        }
        p->unda[k].statua->materiae[b].emissiva = VERUM;
    }
    s = statua_structor_creare(p->piscina);
    a = statua_structor_materia(s, 255.0f, 226.0f, 110.0f, FALSUM);
    statua_structor_gleba(s, a, _v(0.0f, 0.0f, 0.0f), _v(0.16f, 0.16f,
        0.16f), 0.0f, I);
    si (!_finire(p->piscina, s, &p->stella))
    {
        redde FALSUM;
    }
    p->stella.statua->materiae[a].emissiva = VERUM;
    redde _circulum_struere(p, &p->nota, 0.0f, 214.0f, 70.0f, 40.0f)
        && _circulum_struere(p, &p->notae_margo, 0.88f, 255.0f, 110.0f,
            60.0f)
        && _fasciam_struere(p, &p->fascia, 214.0f, 70.0f, 40.0f)
        && _fasciam_struere(p, &p->fasciae_margo, 255.0f, 110.0f,
            60.0f);
}

/* sine plagula: acervus cum capite et bracchiis; frons +z, altitudo
 * II */
interior Statua*
_gigas_simplex (
    Piscina* piscina)
{
    StatuaStructor* s      = statua_structor_creare(piscina);
               s32  lapis  = statua_structor_materia(s, 120.0f, 124.0f,
                   116.0f, FALSUM);
               s32 muscus  = statua_structor_materia(s, 88.0f, 132.0f,
                   60.0f, FALSUM);

    statua_structor_gleba(s, lapis, _v(0.0f, 0.95f, 0.0f), _v(0.6f,
        0.75f, 0.45f), 0.15f, I);
    statua_structor_gleba(s, muscus, _v(0.0f, 1.55f, -0.05f), _v(0.5f,
        0.25f, 0.4f), 0.2f, II);
    statua_structor_gleba(s, lapis, _v(0.0f, 1.7f, 0.3f), _v(0.26f,
        0.28f, 0.26f), 0.1f, III);
    statua_structor_capsa(s, lapis, _v(-0.75f, 0.3f, 0.2f), _v(0.36f,
        1.0f, 0.36f));
    statua_structor_capsa(s, lapis, _v(0.75f, 0.3f, 0.2f), _v(0.36f,
        1.0f, 0.36f));
    redde statua_structor_finire(s);
}

interior Statua*
_saxum_simplex (
    Piscina* piscina)
{
    StatuaStructor* s      = statua_structor_creare(piscina);
               s32  lapis  = statua_structor_materia(s, 112.0f, 116.0f,
                   110.0f, FALSUM);

    statua_structor_gleba(s, lapis, _v(0.0f, 0.0f, 0.0f), _v(0.5f,
        0.5f, 0.5f), 0.2f, I);
    redde statua_structor_finire(s);
}

interior f32
_momentum (
    constans StatuaFructus* f,
                       s32  cyclus,
        constans character* titulus,
                       f32  aliter)
{
    i32 k;

    per (k = ZEPHYRUM; k < f->momentorum; k++)
    {
        si (   (s32)f->momenta[k].cyclus == cyclus
            && chorda_aequalis_literis(f->momenta[k].titulus, titulus))
        {
            redde f->momenta[k].tempus;
        }
    }
    redde aliter;
}

interior s32
_nodum_invenire (
    constans StatuaFructus* f,
        constans character* titulus)
{
    i32 k;

    si (!f->statua || !f->tituli)
    {
        redde -I;
    }
    per (k = ZEPHYRUM; k < f->statua->nodorum; k++)
    {
        si (chorda_aequalis_literis(f->tituli[k], titulus))
        {
            redde (s32)k;
        }
    }
    redde -I;
}

interior b32
_gigantem_parare (
              GigasPictura* p,
    constans StatuaFructus* fructus,
    constans StatuaFructus* saxum)
{
    /* NIHIL: hoc genus cyclum non habet */
    hic_manens constans character* constans TITULI[II][CYCLI] = {
        { "idle", "walk", "wake", "roar", "throw", "slam", "tired",
          "rise", "sweep_right", "sweep_left", "stagger", "die",
          NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL },
        { "idle", "walk", "wake", "roar", NIHIL, NIHIL, "tired",
          "rise", NIHIL, NIHIL, "bonk", "die",
          "smash", "leap", "windup", "whirl", "dizzy", "paw", "charge" }
    };
     StatuaMensura m;
               i32 k;

    p->gigas.statua  = fructus->statua ? fructus->statua
        : _gigas_simplex(p->piscina);
    p->saxum.statua  = saxum->statua ? saxum->statua
        : _saxum_simplex(p->piscina);
    si (!p->gigas.statua || !p->saxum.statua)
    {
        redde FALSUM;
    }
    p->gigas.matrices = _matrices(p->piscina, p->gigas.statua);
    p->saxum.matrices = _matrices(p->piscina, p->saxum.statua);
    p->alba   = _tingere(p->piscina, p->gigas.statua,
        1.0f, 1.0f, 1.0f, 1.0f, VERUM);
    p->rubra  = _tingere(p->piscina, p->gigas.statua,
        2.4f, 0.55f, 0.4f, 0.75f, FALSUM);
    si (   !p->gigas.matrices || !p->saxum.matrices || !p->alba
        || !p->rubra)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < CYCLI; k++)
    {
        constans character* titulus = TITULI[p->trux ? I : ZEPHYRUM][k];

        p->cycli[k] = titulus ? statua_cyclum_invenire(p->gigas.statua,
            titulus, NIHIL) : -I;
    }
    p->ferit   = _momentum(fructus, p->cycli[CYCLUS_FERIT], "ictus",
        1.0f);
    p->saltus  = _momentum(fructus, p->cycli[CYCLUS_SALIT], "saltus",
        0.58f);
    p->salit   = _momentum(fructus, p->cycli[CYCLUS_SALIT], "ictus",
        1.1f);
    p->tollit   = _momentum(fructus, p->cycli[CYCLUS_IACIT], "tollit",
        0.36f);
    p->iacit    = _momentum(fructus, p->cycli[CYCLUS_IACIT], "ictus",
        1.15f);
    p->quassat  = _momentum(fructus, p->cycli[CYCLUS_QUASSAT], "ictus",
        1.0f);
    p->verrendi_initium = _momentum(fructus,
        p->cycli[CYCLUS_VERRIT_DEXTRO], "initium", 0.62f);
    p->verrendi_finis = _momentum(fructus,
        p->cycli[CYCLUS_VERRIT_DEXTRO], "finis", 0.86f);
    p->pugni[ZEPHYRUM]  = _nodum_invenire(fructus, "fist_l");
    p->pugni[I]         = _nodum_invenire(fructus, "fist_r");
    statua_positura(p->gigas.statua, p->cycli[CYCLUS_QUIES], 0.0f,
        p->gigas.matrices);
    (vacuum)statua_mensuram_capere(p->gigas.statua, p->gigas.matrices,
        &m);
    p->pes       = m.minimum.y;
    p->altitudo  = m.maximum.y - m.minimum.y;
    (vacuum)statua_mensuram_capere(p->saxum.statua, p->saxum.matrices,
        &m);
    p->saxi_scala = statua_scala_ad_altitudinem(&m, SAXI_ALTITUDO);
    redde p->altitudo > 0.01f;
}

interior GigasPictura*
_picturam_creare (
                   Piscina* piscina,
    constans StatuaFructus* gigas,
    constans StatuaFructus* saxum,
                       b32  trux)
{
    GigasPictura* p = (GigasPictura*)piscina_allocare_ordinatum(
        piscina, magnitudo(*p), VIII);

    si (!p)
    {
        redde NIHIL;
    }
    memset(p, ZEPHYRUM, magnitudo(*p));
    p->piscina  = piscina;
    p->trux     = trux;
    si (!_minora_struere(p) || !_gigantem_parare(p, gigas, saxum))
    {
        redde NIHIL;
    }
    redde p;
}

GigasPictura*
gigas_pictura_creare (
                   Piscina* piscina,
    constans StatuaFructus* gigas,
    constans StatuaFructus* saxum)
{
    redde _picturam_creare(piscina, gigas, saxum, FALSUM);
}

GigasPictura*
trux_pictura_creare (
                   Piscina* piscina,
    constans StatuaFructus* trux)
{
    StatuaFructus nullum;

    memset(&nullum, ZEPHYRUM, magnitudo(nullum));
    redde _picturam_creare(piscina, trux, &nullum, VERUM);
}


/* ==================================================
 * Gradus
 * ================================================== */

vacuum
gigas_picturam_incipere (
      GigasPictura* p,
    constans Gigas* g,
    constans Pugna* pugna)
{
    p->nunc          = *g;
    p->prior         = *g;
    p->corpus        = pugna->creaturae[g->index];
    p->corpus_prius  = p->corpus;
    p->terra         = pugna->terra;
    p->mores         = gigas_mores_ordinarii();
    p->candor        = VERUM;
    p->admonitio     = VERUM;
    p->ambulat       = FALSUM;
    p->paratum       = VERUM;
    p->cyclus        = p->cycli[CYCLUS_SURGIT];
    p->cyclus_prior  = p->cyclus;
    p->tempus        = 0.0f;
    p->tempus_prius  = 0.0f;
    p->mutatus       = -1000.0f;
    p->mixtio        = MIXTIO;
}

vacuum
gigas_picturam_dimittere (
    GigasPictura* p)
{
    p->paratum = FALSUM;
}

b32
gigas_picturae_parata (
    constans GigasPictura* p)
{
    redde p->paratum;
}

vacuum
gigas_picturae_monitus_ponere (
    GigasPictura* p,
             b32  candor,
             b32  admonitio)
{
    p->candor     = candor;
    p->admonitio  = admonitio;
}

vacuum
gigas_picturam_gradui (
           GigasPictura* p,
         constans Gigas* g,
         constans Pugna* pugna,
    constans GigasMores* mores)
{
    p->prior         = p->nunc;
    p->corpus_prius  = p->corpus;
    p->nunc          = *g;
    p->corpus        = pugna->creaturae[g->index];
    p->terra         = pugna->terra;
    p->mores         = *mores;
    p->ambulat       = g->iter > p->prior.iter;
}


/* ==================================================
 * Locatio
 * ================================================== */

interior vacuum
_locare (
                  StatuaLocatae* index,
                constans Statua* statua,
    constans StereometriaMatrix* matrices,
                            f32  x,
                            f32  y,
                            f32  z,
                            f32  angulus,
                            f32  scala)
{
    StatuaLocata l;

    memset(&l, ZEPHYRUM, magnitudo(l));
    l.statua    = statua;
    l.matrices  = matrices;
    l.locatio   = stereometria_multiplicare(stereometria_multiplicare(
        stereometria_translatio(_v(x, y, z)),
        stereometria_rotatio_y(angulus)), stereometria_ex_trs(
        _v(0.0f, 0.0f, 0.0f), stereometria_quaternio_identitas(),
        _v(scala, scala, scala)));
    (vacuum)statua_locatae_addere(index, &l);
}

/* tempus @t in [a, b] ad [c, d] lineariter, coactum */
interior f32
_aptare (
    f32 t,
    f32 a,
    f32 b,
    f32 c,
    f32 d)
{
    f32 u = b > a ? (t - a) / (b - a) : 1.0f;

    u = u < 0.0f ? 0.0f : (u > 1.0f ? 1.0f : u);
    redde c + (d - c) * u;
}

/* paulo ante finem, ne in initium involvatur */
interior f32
_finis (
          constans GigasPictura* p,
                 GigantisCyclus  cyclus)
{
    s32 c = p->cycli[cyclus];

    redde c >= ZEPHYRUM ? p->gigas.statua->cycli[c].duratio * 0.99f
        : 0.0f;
}

/* actus quos trux aliter pingit; FALSUM: ut lapideus */
interior b32
_cyclum_trucis (
          constans GigasPictura* p,
                            f32  t,
                            f32* tempus,
                 GigantisCyclus* cyclus)
{
    constans Gigas* g = &p->nunc;
               f32  a = g->admonitio;

    commutatio (g->actus)
    {
        casus GIGAS_FERIT:
            *cyclus = CYCLUS_FERIT;
            *tempus = t < a ? _aptare(t, 0.0f, a, 0.0f, p->ferit)
                : _aptare(t, a, a + CLAVAE_CASUS, p->ferit,
                    p->ferit + CLAVAE_CASUS);
            redde VERUM;
        casus GIGAS_SALIT:
            *cyclus = CYCLUS_SALIT;
            *tempus = t < a ? _aptare(t, 0.0f, a, 0.0f, p->saltus)
                : _aptare(t, a, a + p->mores.saltus_volatus, p->saltus,
                    p->salit);
            redde VERUM;
        casus GIGAS_ROTAT:
            si (t < a)
            {
                *cyclus = CYCLUS_ROTATUM_PARAT;
                *tempus = _aptare(t, 0.0f, a, 0.0f, _finis(p,
                    CYCLUS_ROTATUM_PARAT));
                redde VERUM;
            }
            *cyclus = CYCLUS_ROTAT;
            t       = (t - a) / ROTATUS_ORBIS;
            *tempus = (t - (f32)floor((f64)t)) * _finis(p,
                CYCLUS_ROTAT);
            redde VERUM;
        casus GIGAS_CURRIT:
            si (t < a)
            {
                *cyclus = CYCLUS_CURSUM_PARAT;
                *tempus = _aptare(t, 0.0f, a, 0.0f, _finis(p,
                    CYCLUS_CURSUM_PARAT));
                redde VERUM;
            }
            *cyclus = CYCLUS_CURRIT;
            *tempus = _finis(p, CYCLUS_CURRIT) * g->iter
                / p->mores.altitudo;
            redde VERUM;
        casus GIGAS_HAERET:
            si (g->prior == GIGAS_ROTAT)
            {
                *cyclus = CYCLUS_VERTIGO;
                *tempus = t;
                redde VERUM;
            }
            si (t >= HAERET_INITIUM)
            {
                redde FALSUM;
            }
            *cyclus = g->prior == GIGAS_SALIT ? CYCLUS_SALIT
                : CYCLUS_FERIT;
            *tempus = _aptare(t, 0.0f, HAERET_INITIUM,
                g->prior == GIGAS_SALIT ? p->salit : p->ferit
                + CLAVAE_CASUS, _finis(p, *cyclus));
            redde VERUM;
        casus GIGAS_TITUBAT:
            si (t < TITUBAT_INITIUM)
            {
                redde FALSUM;
            }
            *cyclus  = CYCLUS_VERTIGO;
            *tempus  = t - TITUBAT_INITIUM;
            redde VERUM;
        casus GIGAS_RESPIRAT:
            *cyclus  = CYCLUS_FESSUS;
            *tempus  = t;
            redde VERUM;
        ordinarius:
            redde FALSUM;
    }
}

interior GigantisCyclus
_cyclum_eligere (
          constans GigasPictura* p,
                            f32  t,
                            f32  mundi,
                            f32* tempus)
{
    constans Gigas* g = &p->nunc;
               f32  a = g->admonitio;
    GigantisCyclus  c;

    si (p->trux && _cyclum_trucis(p, t, tempus, &c))
    {
        redde c;
    }
    commutatio (g->actus)
    {
        casus GIGAS_DORMIT:
            *tempus = 0.0f;
            redde CYCLUS_SURGIT;
        casus GIGAS_SURGIT:
            *tempus = _aptare(t, 0.0f, GIGAS_SURGIT_TEMPUS, 0.0f,
                _finis(p, CYCLUS_SURGIT));
            redde CYCLUS_SURGIT;
        casus GIGAS_RUGIT:
            *tempus = _aptare(t, 0.0f, GIGAS_RUGIT_TEMPUS, 0.0f,
                _finis(p, CYCLUS_RUGIT));
            redde CYCLUS_RUGIT;
        casus GIGAS_IACIT:
            *tempus = t < a ? _aptare(t, 0.0f, a, 0.0f, p->iacit)
                : _aptare(t, a, a + GIGAS_IACTUS_FINIS, p->iacit,
                    _finis(p, CYCLUS_IACIT));
            redde CYCLUS_IACIT;
        casus GIGAS_QUASSAT:
            *tempus = _aptare(t, 0.0f, a, 0.0f, p->quassat);
            redde CYCLUS_QUASSAT;
        casus GIGAS_HAERET:
            si (t < HAERET_INITIUM)
            {
                *tempus = _aptare(t, 0.0f, HAERET_INITIUM, p->quassat,
                    _finis(p, CYCLUS_QUASSAT));
                redde CYCLUS_QUASSAT;
            }
            *tempus = t - HAERET_INITIUM;
            redde CYCLUS_FESSUS;
        casus GIGAS_TITUBAT:
            si (t < TITUBAT_INITIUM)
            {
                *tempus = _aptare(t, 0.0f, TITUBAT_INITIUM, 0.0f,
                    _finis(p, CYCLUS_TITUBAT));
                redde CYCLUS_TITUBAT;
            }
            *tempus = t - TITUBAT_INITIUM;
            redde CYCLUS_FESSUS;
        casus GIGAS_EXTRAHIT:
            *tempus = _aptare(t, 0.0f, GIGAS_EXTRAHIT_TEMPUS, 0.0f,
                _finis(p, CYCLUS_EXTRAHIT));
            redde CYCLUS_EXTRAHIT;
        casus GIGAS_VERRIT:
        casus GIGAS_RESPIRAT:
            c = g->sinistrorsum ? CYCLUS_VERRIT_DEXTRO
                : CYCLUS_VERRIT_SINISTRO;
            si (g->actus == GIGAS_RESPIRAT)
            {
                /* in fine verrendi haeret, deinde redit */
                *tempus = _aptare(t, a * 0.4f, a, p->verrendi_finis,
                    _finis(p, c));
                redde c;
            }
            *tempus = t < a ? _aptare(t, 0.0f, a, 0.0f,
                p->verrendi_initium) : _aptare(t, a,
                a + GIGAS_VERRENDI_TEMPUS, p->verrendi_initium,
                p->verrendi_finis);
            redde c;
        casus GIGAS_MORITUR:
            *tempus = _aptare(t, 0.0f, GIGAS_MORITUR_TEMPUS, 0.0f,
                _finis(p, CYCLUS_MORITUR));
            redde CYCLUS_MORITUR;
        casus GIGAS_AMBULAT:
        ordinarius:
            frange;
    }
    si (p->ambulat && p->cycli[CYCLUS_GRESSUS] >= ZEPHYRUM)
    {
        /* gressus duo per cyclum: iter, non tempus, pedes movet */
        *tempus = _finis(p, CYCLUS_GRESSUS) * g->iter
            / (0.84f * p->mores.altitudo);
        redde CYCLUS_GRESSUS;
    }
    *tempus = mundi;
    redde CYCLUS_QUIES;
}

interior vacuum
_posituram_ponere (
          GigasPictura* p,
                   s32  cyclus,
                   f32  tempus,
                   f32  mundi)
{
    f32 pondus;

    si (p->cyclus != cyclus)
    {
        p->cyclus_prior  = p->cyclus;
        p->tempus_prius  = p->tempus;
        p->cyclus        = cyclus;
        p->mutatus       = mundi;
        p->mixtio        = p->nunc.actus == GIGAS_DORMIT
            ? MIXTIO_DORMIENTIS : MIXTIO;
    }
    p->tempus  = tempus;
    pondus     = (mundi - p->mutatus) / p->mixtio;
    si (pondus >= 1.0f || pondus < 0.0f)
    {
        statua_positura(p->gigas.statua, cyclus, tempus,
            p->gigas.matrices);
        redde;
    }
    statua_positura_mixta(p->gigas.statua, p->cyclus_prior,
        p->tempus_prius, cyclus, tempus, pondus, p->gigas.matrices);
}

/* altitudo soli ubi res iacent */
interior f32
_solum (
          constans GigasPictura* p,
                            f32  x,
                            f32  z)
{
    f32 y = 0.0f;

    si (p->terra && !p->terra->solum(p->terra->contextus, x, z, &y))
    {
        redde p->corpus.y;
    }
    redde y;
}

/* locus signatus: margo, et discus qui crescit donec ictus cadat */
interior vacuum
_notam_locare (
          GigasPictura* p,
         StatuaLocatae* index,
                   f32  x,
                   f32  z,
                   f32  radius,
                   f32  pars)
{
    f32 y = _solum(p, x, z);

    _locare(index, p->notae_margo.statua, p->notae_margo.matrices, x,
        y + 0.035f, z, 0.0f, radius);
    si (pars > 0.02f)
    {
        _locare(index, p->nota.statua, p->nota.matrices, x, y + 0.03f,
            z,
            0.0f, radius * 0.86f * (pars > 1.0f ? 1.0f : pars));
    }
}

interior vacuum
_fasciam_locare (
         StatuaLocatae* index,
        constans Forma* forma,
                   f32  x,
                   f32  y,
                   f32  z,
                   f32  angulus,
                   f32  latitudo,
                   f32  longitudo)
{
    StatuaLocata l;

    memset(&l, ZEPHYRUM, magnitudo(l));
    l.statua    = forma->statua;
    l.matrices  = forma->matrices;
    l.locatio   = stereometria_multiplicare(stereometria_multiplicare(
        stereometria_translatio(_v(x, y, z)),
        stereometria_rotatio_y(angulus)), stereometria_ex_trs(
        _v(0.0f, 0.0f, 0.0f), stereometria_quaternio_identitas(),
        _v(latitudo, 1.0f, longitudo)));
    (vacuum)statua_locatae_addere(index, &l);
}

/* linea signata ab (x, z) secundum (ante_x, ante_z): margo, et fascia
 * quae in longum crescit donec ictus cadat */
interior vacuum
_lineam_notare (
          GigasPictura* p,
         StatuaLocatae* index,
                   f32  x,
                   f32  z,
                   f32  ante_x,
                   f32  ante_z,
                   f32  latitudo,
                   f32  longitudo,
                   f32  pars)
{
    f32 y        = _solum(p, x, z);
    f32 angulus  = (f32)atan2((f64)ante_x, (f64)ante_z);
    f32 m        = LINEAE_MARGO * p->mores.moles;
    f32 intus    = latitudo - 0.5f * m;
    f32 finis    = longitudo - m;

    si (longitudo < 2.0f * m)
    {
        redde;
    }
    _fasciam_locare(index, &p->fasciae_margo, x + ante_z * intus,
        y + 0.035f, z - ante_x * intus, angulus, 0.5f * m, longitudo);
    _fasciam_locare(index, &p->fasciae_margo, x - ante_z * intus,
        y + 0.035f, z + ante_x * intus, angulus, 0.5f * m, longitudo);
    _fasciam_locare(index, &p->fasciae_margo, x + ante_x * finis,
        y + 0.035f, z + ante_z * finis, angulus, latitudo, m);
    pars = pars > 1.0f ? 1.0f : pars;
    si (pars > 0.02f)
    {
        _fasciam_locare(index, &p->fascia, x, y + 0.03f, z, angulus,
            latitudo - 1.6f * m, (longitudo - 1.6f * m) * pars);
    }
}

/* quae trux in solo signat */
interior vacuum
_notas_trucis (
          GigasPictura* p,
         StatuaLocatae* index,
                   f32  x,
                   f32  z,
                   f32  t)
{
            constans Gigas* g = &p->nunc;
    constans PugnaCreatura* c = &p->corpus;
       constans GigasMores* m = &p->mores;
                       f32  a = g->admonitio;

    commutatio (g->actus)
    {
        casus GIGAS_FERIT:
            si (t < a)
            {
                _lineam_notare(p, index, x, z, c->ante_x, c->ante_z,
                    m->clavae_latitudo, m->clavae_longitudo, t / a);
            }
            frange;
        casus GIGAS_SALIT:
            _notam_locare(p, index, g->meta_x, g->meta_z,
                m->saltus_radius, t / (a + m->saltus_volatus));
            frange;
        casus GIGAS_ROTAT:
            _notam_locare(p, index, x, z, m->rotatus_radius, t / a);
            frange;
        casus GIGAS_CURRIT:
            _lineam_notare(p, index, x, z, c->ante_x, c->ante_z,
                m->cursus_latitudo, g->longitudo + m->cursus_latitudo,
                t / a);
            frange;
        ordinarius:
            frange;
    }
}

interior vacuum
_saxa_locare (
          GigasPictura* p,
         StatuaLocatae* index,
                   f32  retro)
{
    i32 k;

    per (k = ZEPHYRUM; k < GIGAS_SAXA; k++)
    {
        GigasSaxum s = p->nunc.saxa[k];
               f32 x;
               f32 y;
               f32 z;
               f32 pars;

        si (!s.adest)
        {
            perge;
        }
        s.tempus  -= retro;
        pars      = gigas_saxi_locus(&s, &x, &y, &z);
        _notam_locare(p, index, s.ad_x, s.ad_z, s.radius, pars);
        si (s.tempus > 0.0f)
        {
            _locare(index, p->saxum.statua, p->saxum.matrices, x,
                y + 0.3f * p->mores.moles, z, s.tempus * 5.0f
                / p->mores.moles, p->saxi_scala * p->mores.moles
                * (s.cadit ? 0.8f : 1.0f));
        }
    }
}

interior vacuum
_undas_locare (
          GigasPictura* p,
         StatuaLocatae* index,
                   f32  retro)
{
    i32 j;
    i32 k;

    per (k = ZEPHYRUM; k < GIGAS_UNDAE; k++)
    {
        constans GigasUnda* u = &p->nunc.undae[k];
                       f32  radius = u->radius - retro
                           * p->mores.undae_celeritas;
                       i32 lapides;

        si (!u->adest || u->tempus <= 0.0f || radius < 0.3f)
        {
            perge;
        }
        lapides = (i32)(2.0f * PI * radius / UNDAE_SPATIUM) + III;
        lapides = lapides > UNDAE_LAPIDES ? UNDAE_LAPIDES : lapides;
        per (j = ZEPHYRUM; j < lapides; j++)
        {
            f32 angulus  = (f32)j * 2.0f * PI / (f32)lapides;
            f32 x        = u->x + radius * (f32)sin((f64)angulus);
            f32 z        = u->z + radius * (f32)cos((f64)angulus);
            f32 y        = _solum(p, x, z);

            /* ultra murum aut in hiatu nihil */
            si (   !gigas_intra_fines(&p->nunc, x, z) || y < u->y
                - UNDAE_LAPSUS)
            {
                perge;
            }
            _locare(index, p->unda[j % UNDAE_VARII].statua,
                p->unda[j % UNDAE_VARII].matrices, x, y, z, angulus,
                1.0f);
        }
    }
}

/* saxum inter pugnos dum tollitur */
interior vacuum
_saxum_tentum_locare (
          GigasPictura* p,
         StatuaLocatae* index,
                   f32  x,
                   f32  y,
                   f32  z,
                   f32  angulus,
                   f32  scala)
{
    constans StereometriaMatrix* a;
    constans StereometriaMatrix* b;
                            f32  m_x;
                            f32  m_y;
                            f32  m_z;
                            f32  s = (f32)sin((f64)angulus);
                            f32  c = (f32)cos((f64)angulus);

    si (p->pugni[ZEPHYRUM] < ZEPHYRUM || p->pugni[I] < ZEPHYRUM)
    {
        redde;
    }
    a    = &p->gigas.matrices[p->pugni[ZEPHYRUM]];
    b    = &p->gigas.matrices[p->pugni[I]];
    m_x  = (a->e[XII] + b->e[XII]) * 0.5f * scala;
    m_y  = ((a->e[XIII] + b->e[XIII]) * 0.5f - p->pes) * scala;
    m_z  = (a->e[XIV] + b->e[XIV]) * 0.5f * scala;
    _locare(index, p->saxum.statua, p->saxum.matrices,
        x + m_x * c + m_z * s, y + m_y, z - m_x * s + m_z * c, angulus,
        p->saxi_scala * p->mores.moles);
}

interior vacuum
_gigantem_locare (
    GigasPictura* p,
         StatuaLocatae* index,
                   f32  pars,
                   f32  mundi)
{
            constans Gigas* g       = &p->nunc;
    constans PugnaCreatura* c       = &p->corpus;
    constans PugnaCreatura* b       = &p->corpus_prius;
           constans Statua* statua  = p->gigas.statua;
    f32 x                           = b->x + (c->x - b->x) * pars;
    f32 y                           = b->y + (c->y - b->y) * pars;
    f32 z                           = b->z + (c->z - b->z) * pars;
    f32 angulus  = (f32)atan2((f64)(b->ante_x + (c->ante_x - b->ante_x)
        * pars), (f64)(b->ante_z + (c->ante_z - b->ante_z) * pars));
    f32 scala     = p->mores.altitudo / p->altitudo;
    f32 retro     = (1.0f - pars) * PUGNA_DT;
    f32 t         = g->tempus > retro ? g->tempus - retro : 0.0f;
    f32 residuum  = g->admonitio - t;
    f32 tempus;
    b32 admonet;
    s32 cyclus;
    i32 k;

    cyclus = p->cycli[_cyclum_eligere(p, t, mundi, &tempus)];
    _posituram_ponere(p, cyclus, tempus, mundi);
    admonet = (g->actus == GIGAS_IACIT || g->actus == GIGAS_QUASSAT
        || g->actus == GIGAS_VERRIT || g->actus >= GIGAS_FERIT)
        && residuum > 0.0f;
    /* parte ultima admonitionis micat, ante ictum rubet */
    si (   p->admonitio && admonet && residuum < 0.45f
        && (residuum < 0.14f || (i32)(residuum * 22.0f) % II == I))
    {
        statua = p->rubra;
    }
    si (p->candor && c->candor > 0.0f)
    {
        statua = p->alba;
    }
    _locare(index, statua, p->gigas.matrices, x, y - p->pes * scala, z,
        angulus, scala);
    si (   g->actus == GIGAS_IACIT && !g->ictum
        && tempus   >= p->tollit)
    {
        _saxum_tentum_locare(p, index, x, y, z, angulus, scala);
    }
    /* occasio: stellae circa caput */
    si (gigas_apertus(g))
    {
        per (k = ZEPHYRUM; k < STELLAE; k++)
        {
            f32 a = mundi * 4.0f + (f32)k * 2.0f * PI / (f32)STELLAE;

            _locare(index, p->stella.statua, p->stella.matrices,
                x + c->ante_x * p->mores.altitudo * 0.3f
                + (f32)sin((f64)a) * 0.8f * p->mores.moles, y
                + p->mores.altitudo
                * (g->actus == GIGAS_RESPIRAT ? 1.0f : 0.78f)
                + 0.1f * (f32)sin((f64)(a * 2.0f)),
                z + c->ante_z * p->mores.altitudo * 0.3f
                + (f32)cos((f64)a) * 0.8f * p->mores.moles, a,
                p->mores.moles);
        }
    }
    si (p->trux)
    {
        _notas_trucis(p, index, x, z, t);
    }
    si (admonet && g->actus == GIGAS_IACIT && !g->ictum)
    {
        _notam_locare(p, index, g->meta_x, g->meta_z,
            p->mores.iactus_radius, 0.0f);
    }
    si (admonet && g->actus == GIGAS_QUASSAT)
    {
        /* pugni hic cadent (gigas.h) */
        _notam_locare(p, index, x + c->ante_x * p->mores.altitudo
            * GIGAS_PUGNI_ANTE, z + c->ante_z * p->mores.altitudo
            * GIGAS_PUGNI_ANTE, p->mores.quassus_radius,
            t / g->admonitio);
    }
}

vacuum
gigas_picturam_locare (
     GigasPictura* p,
    StatuaLocatae* index,
              f32  pars,
              f32  mundi)
{
    si (!p->paratum)
    {
        redde;
    }
    _gigantem_locare(p, index, pars, mundi);
    _saxa_locare(p, index, (1.0f - pars) * PUGNA_DT);
    _undas_locare(p, index, (1.0f - pars) * PUGNA_DT);
}
