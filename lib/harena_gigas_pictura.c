/* harena_gigas_pictura.c - vide harena_gigas_pictura.h */

#include "harena_gigas_pictura.h"
#include "sors.h"
#include "statua_mensura.h"
#include "statua_structor.h"
#include "stereometria.h"
#include <math.h>
#include <string.h>

#define PI                3.14159265f
#define MURI_ALTI         3.4f
#define MURI_HUMILES      0.35f
#define SOLI_VARII        VIII
#define NOTAE_LATERA      XXXII        /* circuli signati */
#define UNDAE_SPATIUM     0.85f        /* inter lapides undae */
#define UNDAE_LAPIDES     CLX
#define UNDAE_VARII       III
#define UNDAE_LAPSUS      3.0f         /* solum tam infra: hiatus */
#define MIXTIO            0.12f
#define SAXI_ALTITUDO     1.35f
#define HAERET_INITIUM    0.4f         /* post ictum: finis slam */
#define TITUBAT_INITIUM   0.8f
#define FOCUS             0.35f
#define FOCUS_SURGENTIS   0.48f         /* dum surgit rugitve */
#define STELLAE           IV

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
    CYCLI
} GigantisCyclus;

nomen structura {
        constans Statua* statua;
     StereometriaMatrix* matrices;
} Forma;

structura HarenaGigasPictura {
                Piscina* piscina;
                  Forma  conclave;
                  Forma  gigas;
        constans Statua* alba;
        constans Statua* rubra;
                    s32  cycli[CYCLI];
                    f32  tollit;           /* momenta in cyclis */
                    f32  iacit;
                    f32  quassat;
                    f32  verrendi_initium;
                    f32  verrendi_finis;
                    s32  pugni[II];        /* nodi */
                    f32  altitudo;         /* statuae */
                    f32  pes;
                  Forma  saxum;
                    f32  saxi_scala;
                  Forma  nota;             /* discus locum implens */
                  Forma  notae_margo;
                  Forma  stella;
                  Forma  unda[UNDAE_VARII];
                  Gigas  nunc;
                  Gigas  prior;
          PugnaCreatura  corpus;
          PugnaCreatura  corpus_prius;
                    i32  passus;
             GigasMores  mores;
            HarenaMores  visus;
                    b32  ambulat;
                    b32  paratum;
                    b32  sine_conclavi;
    constans PugnaTerra* terra;            /* NIHIL: planum in 0 */
                    /* cyclus currens; prior in novum miscetur */
                    s32 cyclus;
                    f32 tempus;
                    s32 cyclus_prior;
                    f32 tempus_prius;
                    f32 mutatus;          /* tempus mundi */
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

interior vacuum
_colores (
    StatuaStructor* s,
              Sors* sors,
               s32* materiae,
               i32  numerus,
               f32  r,
               f32  g,
               f32  b)
{
    i32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        f32 u = 0.84f + sors_f32(sors) * 0.32f;

        materiae[k] = statua_structor_materia(s, r * u, g * u, b * u,
            FALSUM);
    }
}

/* lapides magni, secundum axem x aut z; muscus in summo */
interior vacuum
_murum_struere (
    StatuaStructor* s,
              Sors* sors,
      constans s32* lapides,
      constans s32* musci,
               f32  medium_x,
               f32  medium_z,
               f32  longitudo,
               f32  altitudo,
               b32  secundum_x)
{
    f32 ordo;
    i32 linea = ZEPHYRUM;

    per (ordo = 0.0f; ordo < altitudo - 0.01f; ordo += 0.85f)
    {
        f32 u = -longitudo * 0.5f;
        f32 h = altitudo - ordo < 0.85f ? altitudo - ordo : 0.85f;

        dum (u < longitudo * 0.5f - 0.01f)
        {
            f32 l        = linea % II && u < -longitudo * 0.5f + 0.01f
                ? 0.9f : 1.5f + sors_f32(sors) * 0.8f;
            f32 recessus  = sors_f32(sors) * 0.14f;
            f32 medium;
            /* summus ordo hic illic deest: ruina */
            b32 deest  = ordo > 1.5f && ordo + 0.9f > altitudo
                && sors_f32(sors) < 0.3f;

            si (u + l > longitudo * 0.5f - 0.6f)
            {
                l = longitudo * 0.5f - u;
            }
            medium = u + l * 0.5f;
            si (!deest)
            {
                statua_structor_capsa(s, lapides[sors_intra(sors, IV)],
                    secundum_x ? _v(medium_x + medium, ordo, medium_z)
                        : _v(medium_x, ordo, medium_z + medium),
                    secundum_x ? _v(l - 0.06f, h - 0.05f,
                        1.2f - recessus) : _v(1.2f - recessus,
                        h - 0.05f, l - 0.06f));
            }
            si (!deest && sors_f32(sors) < 0.4f)
            {
                f32 y = ordo + h - 0.05f;

                statua_structor_gleba(s, musci[sors_intra(sors, III)],
                    secundum_x ? _v(medium_x + medium, y, medium_z)
                        : _v(medium_x, y, medium_z + medium),
                    secundum_x ? _v(l * 0.4f, 0.14f, 0.66f)
                        : _v(0.66f, 0.14f, l * 0.4f), 0.25f,
                    (i32)(medium * 10.0f + 900.0f) + linea);
            }
            u += l;
        }
        linea++;
    }
}

interior vacuum
_lucernam_struere (
    StatuaStructor* s,
               s32  ferrum,
               s32  lux,
               f32  x,
               f32  z,
               i32  semen)
{
    statua_structor_capsa(s, ferrum, _v(x, 1.3f, z), _v(0.4f, 0.16f,
        0.4f));
    statua_structor_gleba(s, lux, _v(x, 1.7f, z), _v(0.18f, 0.28f,
        0.18f), 0.15f, semen);
}

interior b32
_conclave_struere (
    HarenaGigasPictura* p)
{
     StatuaStructor* s = statua_structor_creare(p->piscina);
               Sors  sors;
                s32  solum[SOLI_VARII];
                s32  musci[III];
                s32  lapides[IV];
                s32  fundus;
                s32  lux;
                s32  ferrum;
                f32  lx = GIGAS_LATITUDO * 0.5f;
                f32  lz = GIGAS_PROFUNDITAS * 0.5f;
                f32  x;
                f32  z;
                i32  k;

    si (!s)
    {
        redde FALSUM;
    }
    sors_seminare(&sors, XXXI, ZEPHYRUM);
    _colores(s, &sors, solum, V, 86.0f, 96.0f, 92.0f);
    _colores(s, &sors, solum + V, III, 74.0f, 104.0f, 66.0f);
    _colores(s, &sors, musci, III, 82.0f, 128.0f, 54.0f);
    _colores(s, &sors, lapides, IV, 104.0f, 112.0f, 112.0f);
    fundus = statua_structor_materia(s, 20.0f, 32.0f, 30.0f, FALSUM);
    lux = statua_structor_materia(s, 255.0f, 204.0f, 120.0f,
        FALSUM);
    ferrum = statua_structor_materia(s, 66.0f, 70.0f, 74.0f, FALSUM);
    statua_structor_capsa(s, fundus, _v(0.0f, -1.2f, 0.0f),
        _v(120.0f, 1.0f, 120.0f));
    /* tesserae duplices; circa medium circulus lapidum pallidior */
    per (z = -lz; z < lz - 0.01f; z += 2.0f)
    {
        per (x = -lx; x < lx - 0.01f; x += 2.0f)
        {
            f32 m_x    = x + 1.0f;
            f32 m_z    = z + 1.0f;
            f32 l      = (f32)sqrt((f64)(m_x * m_x + m_z * m_z));
            b32 musco  = sors_f32(&sors) < (l > 7.0f ? 0.55f : 0.14f);
            f32 h      = sors_f32(&sors) * 0.03f;

            statua_structor_capsa(s, solum[musco ? V
                + sors_intra(&sors, III) : sors_intra(&sors, V)],
                _v(m_x, -0.2f, m_z), _v(1.94f, 0.17f + h, 1.94f));
        }
    }
    /* musci in angulis soli: humiles, nihil celant */
    per (k = ZEPHYRUM; k < XXVI; k++)
    {
        f32 u = (sors_f32(&sors) - 0.5f) * 2.0f;
        f32 w = 0.3f + sors_f32(&sors) * 0.4f;

        si (k % II)
        {
            x = u * (lx - 0.6f);
            z = (k % IV == I ? -1.0f : 1.0f) * (lz - 0.35f);
        }
        alioquin
        {
            x = (k % IV ? -1.0f : 1.0f) * (lx - 0.35f);
            z = u * (lz - 0.6f);
        }
        statua_structor_gleba(s, musci[k % III], _v(x, 0.0f, z),
            _v(w * 1.3f, 0.14f, w * 1.3f), 0.25f, k + I);
    }
    /* muri longinqui alti (GIGAS_SEDES), propinqui humiles */
    _murum_struere(s, &sors, lapides, musci, 0.0f, GIGAS_SEDES_Z
        * (lz + 0.6f), GIGAS_LATITUDO + 2.4f, MURI_ALTI, VERUM);
    _murum_struere(s, &sors, lapides, musci, GIGAS_SEDES_X
        * (lx + 0.6f), 0.0f, GIGAS_PROFUNDITAS, MURI_ALTI, FALSUM);
    _murum_struere(s, &sors, lapides, musci, 0.0f, -GIGAS_SEDES_Z
        * (lz + 0.6f), GIGAS_LATITUDO + 2.4f, MURI_HUMILES, VERUM);
    _murum_struere(s, &sors, lapides, musci, -GIGAS_SEDES_X
        * (lx + 0.6f), 0.0f, GIGAS_PROFUNDITAS, MURI_HUMILES, FALSUM);
    per (k = ZEPHYRUM; k < III; k++)
    {
        f32 u = ((f32)k - 1.0f) * 6.2f;

        _lucernam_struere(s, ferrum, lux, u, GIGAS_SEDES_Z
            * (lz - 0.16f), k + I);
        _lucernam_struere(s, ferrum, lux, GIGAS_SEDES_X
            * (lx - 0.16f), u * 0.9f, k + IV);
    }
    si (!_finire(p->piscina, s, &p->conclave))
    {
        redde FALSUM;
    }
    p->conclave.statua->materiae[lux].emissiva = VERUM;
    redde VERUM;
}

/* anulus planus radio externo I; @interna 0: discus */
interior b32
_circulum_struere (
    HarenaGigasPictura* p,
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

interior b32
_minora_struere (
    HarenaGigasPictura* p)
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
        HarenaGigasPictura* p,
    constans StatuaFructus* fructus,
    constans StatuaFructus* saxum)
{
    hic_manens constans character* constans TITULI[CYCLI] = {
        "idle", "walk", "wake", "roar", "throw", "slam", "tired",
        "rise", "sweep_right", "sweep_left", "stagger", "die"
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
    p->alba   = harena_statuam_tingere(p->piscina, p->gigas.statua,
        1.0f, 1.0f, 1.0f, 1.0f, VERUM);
    p->rubra  = harena_statuam_tingere(p->piscina, p->gigas.statua,
        2.4f, 0.55f, 0.4f, 0.75f, FALSUM);
    si (   !p->gigas.matrices || !p->saxum.matrices || !p->alba
        || !p->rubra)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < CYCLI; k++)
    {
        p->cycli[k] = statua_cyclum_invenire(p->gigas.statua, TITULI[k],
            NIHIL);
    }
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

HarenaGigasPictura*
harena_gigas_pictura_creare (
                   Piscina* piscina,
    constans StatuaFructus* gigas,
    constans StatuaFructus* saxum)
{
    HarenaGigasPictura* p = (HarenaGigasPictura*)
        piscina_allocare_ordinatum(piscina, magnitudo(*p), VIII);

    si (!p)
    {
        redde NIHIL;
    }
    memset(p, ZEPHYRUM, magnitudo(*p));
    p->piscina = piscina;
    si (   !_conclave_struere(p) || !_minora_struere(p)
        || !_gigantem_parare(p, gigas, saxum))
    {
        redde NIHIL;
    }
    redde p;
}


/* ==================================================
 * Gradus
 * ================================================== */

/* oculus surgentem totum tenet, deinde lusorem sequitur */
interior f32
_focus (
    constans HarenaGigasPictura* p)
{
    constans Gigas* g = &p->nunc;

    redde g->actus == GIGAS_DORMIT || g->actus == GIGAS_SURGIT
        || g->actus == GIGAS_RUGIT || g->actus == GIGAS_MORITUR
        ? FOCUS_SURGENTIS : FOCUS;
}

vacuum
harena_gigas_picturam_incipere (
    HarenaGigasPictura* p,
         HarenaPictura* pictura,
        constans Gigas* g,
        constans Pugna* pugna)
{
    p->nunc          = *g;
    p->prior         = *g;
    p->corpus        = pugna->creaturae[g->index];
    p->corpus_prius  = p->corpus;
    p->terra         = pugna->terra;
    p->passus        = pugna->passus;
    p->mores         = gigas_mores_ordinarii();
    p->visus         = harena_mores_ordinarii();
    p->ambulat       = FALSUM;
    p->paratum       = VERUM;
    p->cyclus        = p->cycli[CYCLUS_SURGIT];
    p->cyclus_prior  = p->cyclus;
    p->tempus        = 0.0f;
    p->tempus_prius  = 0.0f;
    p->mutatus       = -1.0f;
    harena_picturae_focum_ponere(pictura, p->corpus.x, p->corpus.z,
        _focus(p));
}

interior vacuum
_eventum_ornare (
           HarenaPictura* h,
     constans GigasMores* m,
   constans GigasEventus* e)
{
    commutatio (e->genus)
    {
        casus GIGAS_EVENTUS_SURGIT:
            harena_picturam_spargere(h, HARENA_FRUSTUM_LAPIDIS, e->x,
                e->y + 1.2f, e->z, XVIII, 5.0f, 0.25f, 0.9f);
            harena_picturam_spargere(h, HARENA_FRUSTUM_PULVERIS, e->x,
                e->y, e->z, XVI, 4.0f, 0.7f, 0.9f);
            harena_picturam_quatere(h, 0.08f);
            frange;
        casus GIGAS_EVENTUS_RUGIT:
            harena_picturam_spargere(h, HARENA_FRUSTUM_PULVERIS, e->x,
                e->y, e->z, XX, 9.0f, 0.6f, 0.7f);
            harena_picturam_quatere(h, 0.22f);
            frange;
        casus GIGAS_EVENTUS_PASSUS:
            harena_picturam_spargere(h, HARENA_FRUSTUM_PULVERIS, e->x,
                e->y, e->z, VI, 3.0f, 0.45f, 0.5f);
            harena_picturam_quatere(h, 0.05f);
            frange;
        casus GIGAS_EVENTUS_FRANGITUR:
            harena_picturam_spargere(h, HARENA_FRUSTUM_LAPIDIS, e->x,
                e->y + 0.3f, e->z, XXII, 9.0f, 0.36f, 0.9f);
            harena_picturam_spargere(h, HARENA_FRUSTUM_PULVERIS, e->x,
                e->y, e->z, XVI, 6.0f, 0.6f, 0.7f);
            harena_picturam_quatere(h, 0.18f);
            frange;
        casus GIGAS_EVENTUS_QUATIT:
            harena_picturam_spargere(h, HARENA_FRUSTUM_LAPIDIS, e->x,
                e->y + 0.2f, e->z, XVIII, 8.0f, 0.3f, 0.8f);
            harena_picturam_spargere(h, HARENA_FRUSTUM_PULVERIS, e->x,
                e->y, e->z, XXII, 8.0f, 0.8f, 0.8f);
            harena_picturam_quatere(h, 0.34f);
            frange;
        casus GIGAS_EVENTUS_UNDA:
            harena_picturam_quatere(h, 0.1f);
            frange;
        casus GIGAS_EVENTUS_VERRIT:
            harena_picturam_spargere(h, HARENA_FRUSTUM_PULVERIS, e->x,
                e->y, e->z, XIV, 8.0f, 0.55f, 0.5f);
            harena_picturam_quatere(h, 0.1f);
            frange;
        casus GIGAS_EVENTUS_TITUBAT:
            harena_picturam_spargere(h, HARENA_FRUSTUM_LAPIDIS, e->x,
                e->y + m->altitudo * 0.5f, e->z, XVI, 7.0f, 0.3f, 0.8f);
            harena_picturam_quatere(h, 0.2f);
            frange;
        casus GIGAS_EVENTUS_GENUA:
            harena_picturam_spargere(h, HARENA_FRUSTUM_PULVERIS, e->x,
                e->y, e->z, XVI, 6.0f, 0.7f, 0.7f);
            harena_picturam_quatere(h, 0.2f);
            frange;
        casus GIGAS_EVENTUS_CADIT:
            harena_picturam_spargere(h, HARENA_FRUSTUM_LAPIDIS, e->x,
                e->y + 0.8f, e->z, XXX, 9.0f, 0.36f, 1.2f);
            harena_picturam_spargere(h, HARENA_FRUSTUM_PULVERIS, e->x,
                e->y, e->z, XXX, 9.0f, 1.0f, 1.0f);
            harena_picturam_quatere(h, 0.4f);
            frange;
        ordinarius:
            frange;
    }
}

vacuum
harena_gigas_picturam_sine_conclavi (
    HarenaGigasPictura* p,
                   b32  sine)
{
    p->sine_conclavi = sine;
}

vacuum
harena_gigas_picturam_dimittere (
    HarenaGigasPictura* p,
         HarenaPictura* pictura)
{
    p->paratum = FALSUM;
    harena_picturae_focum_ponere(pictura, 0.0f, 0.0f, 0.0f);
}

vacuum
harena_gigas_picturam_gradui (
      HarenaGigasPictura* p,
           HarenaPictura* pictura,
          constans Gigas* g,
          constans Pugna* pugna,
     constans GigasMores* mores,
    constans HarenaMores* visus)
{
    i32 k;

    p->prior         = p->nunc;
    p->corpus_prius  = p->corpus;
    p->nunc          = *g;
    p->corpus        = pugna->creaturae[g->index];
    p->terra         = pugna->terra;
    p->passus        = pugna->passus;
    p->mores         = *mores;
    p->visus         = *visus;
    p->ambulat       = g->iter > p->prior.iter;
    per (k = ZEPHYRUM; k < g->eventuum; k++)
    {
        _eventum_ornare(pictura, mores, &g->eventus[k]);
    }
    harena_picturae_focum_ponere(pictura, p->corpus.x, p->corpus.z,
        _focus(p));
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
    constans HarenaGigasPictura* p,
                 GigantisCyclus  cyclus)
{
    s32 c = p->cycli[cyclus];

    redde c >= ZEPHYRUM ? p->gigas.statua->cycli[c].duratio * 0.99f
        : 0.0f;
}

interior GigantisCyclus
_cyclum_eligere (
    constans HarenaGigasPictura* p,
                            f32  t,
                            f32  mundi,
                            f32* tempus)
{
    constans Gigas* g = &p->nunc;
               f32  a = g->admonitio;
    GigantisCyclus  c;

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
    HarenaGigasPictura* p,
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
    }
    p->tempus  = tempus;
    pondus     = (mundi - p->mutatus) / MIXTIO;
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
    constans HarenaGigasPictura* p,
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
    HarenaGigasPictura* p,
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
_saxa_locare (
    HarenaGigasPictura* p,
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
                y + 0.3f, z, s.tempus * 5.0f, p->saxi_scala
                * (s.cadit ? 0.8f : 1.0f));
        }
    }
}

interior vacuum
_undas_locare (
    HarenaGigasPictura* p,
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
    HarenaGigasPictura* p,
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
        p->saxi_scala);
}

interior vacuum
_gigantem_locare (
    HarenaGigasPictura* p,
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
        || g->actus == GIGAS_VERRIT) && residuum > 0.0f;
    /* parte ultima admonitionis micat, ante ictum rubet */
    si (   p->visus.admonitio && admonet && residuum < 0.45f
        && (residuum < 0.14f || (i32)(residuum * 22.0f) % II == I))
    {
        statua = p->rubra;
    }
    si (p->visus.candor && c->candor > 0.0f)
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
                + (f32)sin((f64)a) * 0.8f, y + p->mores.altitudo
                * (g->actus == GIGAS_RESPIRAT ? 1.0f : 0.78f)
                + 0.1f * (f32)sin((f64)(a * 2.0f)),
                z + c->ante_z * p->mores.altitudo * 0.3f
                + (f32)cos((f64)a) * 0.8f, a, 1.0f);
        }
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
harena_gigas_locare (
           vacuum* datum,
    StatuaLocatae* index,
              f32  mundi)
{
    HarenaGigasPictura* p = (HarenaGigasPictura*)datum;
                   f32  pars;

    si (!p->sine_conclavi)
    {
        _locare(index, p->conclave.statua, p->conclave.matrices, 0.0f,
            0.0f, 0.0f, 0.0f, 1.0f);
    }
    si (!p->paratum)
    {
        redde;
    }
    pars = mundi / PUGNA_DT - (f32)p->passus + 1.0f;
    pars = pars < 0.0f ? 0.0f : (pars > 1.0f ? 1.0f : pars);
    _gigantem_locare(p, index, pars, mundi);
    _saxa_locare(p, index, (1.0f - pars) * PUGNA_DT);
    _undas_locare(p, index, (1.0f - pars) * PUGNA_DT);
}
