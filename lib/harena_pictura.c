/* harena_pictura.c - vide harena_pictura.h */

#include "harena_pictura.h"
#include "fauces_pictura.h"
#include "harena_conclave.h"
#include "particulae.h"
#include "heros_pannus.h"
#include "pannus_lusoris.h"
#include "plastica_motus.h"
#include "sors.h"
#include "statua_mensura.h"
#include "statua_structor.h"
#include "stereometria.h"
#include <math.h>
#include <string.h>

#define PI                 3.14159265f
#define PERSONAE_ALTITUDO  1.6f
#define OCULI_GYRUS        45.0f
/* longius uno gradu: locus novus, non motus - non interpolatur */
#define SALTUS_VISUS       2.0f
#define ARCUS_GRADUS       VII             /* formae per arcum */
#define ARCUS_ANTE         0.07f           /* secundae circa ictum */
#define ARCUS_POST         0.10f
#define ARCUS_ALTITUDO     0.75f
#define LATIOR             0.45f           /* tangens versionis */
#define PARTICULAE         DXII
#define VAPORES            CXXVIII
#define MIXTIO             0.07f           /* secundae inter cyclos */
/* textura iratae fusca est: rubor ultra I ut videatur */
#define RUBOR              3.0f
#define PILEI              VIII
#define PILEI_TEMPUS       9.0f
#define FRUSTA             X               /* formae particularum */
#define VOLUTIO            0.5f            /* ut MUNDUS_VOLUTIO */
#define ELASTICA_VIS       300.0f
#define ELASTICA_FRENUM    20.0f
#define DEMISSI_ELASTICA   (-0.45f)
#define TENEBRARUM_DENSITAS 0.022f

/* effigies: quantum videatur (in altitudinibus capitis), spatium supra */
#define EFFIGIEI_VISUM       1.55f
#define EFFIGIEI_LATUM       1.15f
#define EFFIGIEI_MARGO       0.06f
#define EFFIGIEI_CAMPUS      24.0f
#define EFFIGIEI_INCLINATIO  4.0f
#define EFFIGIEI_GYRUS       0.42f     /* ad textum spectat */

nomen enumeratio {
    CYCLUS_QUIES = ZEPHYRUM,
    CYCLUS_CURSUS,
    CYCLUS_ASCENSUS,
    CYCLUS_LAPSUS,
    CYCLUS_DESCENSUS,
    CYCLUS_FUGA,
    CYCLUS_ICTUS_I,                        /* tres continui */
    CYCLUS_ICTUS_II,
    CYCLUS_ICTUS_III,
    CYCLUS_PENDET,
    CYCLUS_CADIT,
    CYCLUS_IMPRESSIT,
    CYCLUS_LAESUS,
    CYCLUS_IACET,
    CYCLUS_VOLUTIO,
    CYCLUS_NATAT,
    CYCLUS_FLUITAT,
    CYCLI
} PersonaeCyclus;

nomen enumeratio {
    LIMACIS_QUIES = ZEPHYRUM,
    LIMACIS_SALTUS,
    LIMACIS_IMPETUS,
    LIMACIS_DOLOR,
    LIMACIS_MORS,
    LIMACIS_CYCLI
} LimacisCyclus;

nomen structura {
        constans Statua* statua;
     StereometriaMatrix* matrices;
} Forma;

nomen structura {
    constans Statua* statua;
    constans Statua* alba;
    constans Statua* spectrum;            /* invisi */
                f32  scala;
                f32  pes;
                s32  caput;                /* nodus; -1 ignotus */
  StereometriaVector  capitis_medium;      /* a nodo capitis (sine eo ab
                                            * origine), sine scala */
                f32  capitis_altum;
                f32  capitis_latum;
                s32  cycli[CYCLI];
                f32  ictus[III];           /* momenta in cyclis */
    constans chorda* tituli;               /* nodorum */
} Persona;

nomen enumeratio {
    SPORAE_QUIES = ZEPHYRUM,
    SPORAE_GRESSUS,
    SPORAE_FUGA,
    SPORAE_MUTATIO,
    SPORAE_IRATAE_QUIES,
    SPORAE_IRATAE_GRESSUS,
    SPORAE_IMPETUS,
    SPORAE_DOLOR,
    SPORAE_MORS,
    SPORAE_REVERSIO,
    SPORAE_CYCLI
} SporaeCyclus;

/* creaturae genus unum: figura plastica cum cyclis TITULI */
nomen structura {
    constans Statua* statua;
    constans Statua* alba;
    constans Statua* rubra;
    constans Statua* frigida;            /* tardata */
    constans Statua* rigida;
    constans Statua* ardens;
    constans Statua* stupens;
                s32  cycli[SPORAE_CYCLI];
                f32  ictus;              /* momentum in cyclo impetus */
                f32  altitudo;
                f32  pes;
} Bestia;

/* pileus sporae mortuae in solo manet */
nomen structura {
                    b32  adest;
                    f32  x;
                    f32  z;
                    f32  ante_x;
                    f32  ante_z;
                    f32  natus;
     StereometriaMatrix* matrices;
} Pileus;

/* positura currens corporis unius: cyclus novus ex priore miscetur */
nomen structura {
                    i32  id;                /* cuius; 0: nullius */
                    s32  cyclus;
                    f32  tempus;
                    s32  prior;
                    f32  prioris_tempus;
                    f32  mutatus;           /* tempus mundi */
     StereometriaMatrix* matrices;
} Positura;

structura HarenaPictura {
  StatuaPictrixNumeri  numeri;       /* quadri ultimi */
              Piscina* piscina;
                Forma  conclave;
                Forma  arcus[III][ARCUS_GRADUS];
                Forma  frusta[FRUSTA];
              Persona  personae[PERSONAE_LUDI];
             Positura  athletae[PUGNA_ATHLETAE];
             Positura  creaturae[PUGNA_CREATURAE];
               Bestia  bestiae[PUGNA_GENERA];
               Pileus  pilei[PILEI];
                Forma  cor;
           Particulae* particulae;
          StatuaVapor  vapores[VAPORES];
                  f32  oculus_x;
                  f32  oculus_z;
                  f32  oculus_prior_x;
                  f32  oculus_prior_z;
                  f32  quassatio;
                  f32  descensus[PUGNA_ATHLETAE];     /* tempus mundi */
                  f32  elastica[PUGNA_ATHLETAE];      /* altitudo
                                                       * addita */
                  f32  elastica_prior[PUGNA_ATHLETAE];
                  f32  elastica_v[PUGNA_ATHLETAE];
                  b32  demissi[PUGNA_ATHLETAE];
                  f32  focus_x;
                  f32  focus_z;
                  f32  focus_pars;         /* 0: nullus */
                  b32  primum_sequitur;
        HarenaLocator  locator;            /* NIHIL: conclave */
               vacuum* locatoris_datum;
    HarenaIlluminator  illuminator;
               vacuum* illuminatoris_datum;
                  b32  a_latere;
HarenaOculusLateralis  oculus_lateralis;
                  i32  liberi;
    HarenaOculusLiber  oculi_liberi[HARENA_PICTURAE_OCULI];
             Positura  sedentes[HARENA_PICTURAE_SEDENTES];
             Positura  effigies;
                  i32  electae[PUGNA_ATHLETAE];
                  b32  athletae_celantur;
                  b32  celati[PUGNA_ATHLETAE];
                  b32  spectra[PUGNA_ATHLETAE];
           HerosArcus  arcus_athletarum[PUGNA_ATHLETAE];
     HerosSagittarius  sagittarii[PUGNA_ATHLETAE];
        PannusLusoris* panni[PUGNA_ATHLETAE];   /* NIHIL: rigidae */
                  f32  fauces[III];          /* x, z, radius */
         StatuaOculus  oculus_pictus;        /* quadri ultimi */
                  b32  oculus_notus;
};


/* ==================================================
 * Structura rerum
 * ================================================== */

interior StereometriaVector
_v (
    f32 x,
    f32 y,
    f32 z)
{
    redde stereometria_vector(x, y, z);
}

/* color longinquorum in cavea */
hic_manens constans f32 TENEBRAE[III] = { 0.012f, 0.016f, 0.026f };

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
_formam_finire (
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
constans Statua*
harena_statuam_tingere (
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

interior s32
_tessera_materia (
    StatuaStructor* s,
              Sors* sors,
               f32  r,
               f32  g,
               f32  b)
{
    f32 k = 0.86f + sors_f32(sors) * 0.28f;

    redde statua_structor_materia(s, r * k, g * k, b * k, FALSUM);
}

/* murus ex lapidibus, secundum axem x aut z */
interior vacuum
_murum_struere (
    StatuaStructor* s,
              Sors* sors,
      constans s32* materiae,
               f32  medium_x,
               f32  medium_z,
               f32  longitudo,
               f32  altitudo,
               b32  secundum_x)
{
    f32 ordo;
    i32 linea = ZEPHYRUM;

    per (ordo = 0.0f; ordo < altitudo - 0.01f; ordo += 0.5f)
    {
        f32 u = -longitudo * 0.5f;
        f32 h = altitudo - ordo < 0.5f ? altitudo - ordo : 0.5f;

        dum (u < longitudo * 0.5f - 0.01f)
        {
            f32 l     = linea % II && u < -longitudo * 0.5f + 0.01f
                ? 0.6f : 1.0f + sors_f32(sors) * 0.5f;
            f32 recessus = sors_f32(sors) * 0.06f;
            f32 medium;

            si (u + l > longitudo * 0.5f - 0.4f)
            {
                l = longitudo * 0.5f - u;
            }
            medium = u + l * 0.5f;
            statua_structor_capsa(s, materiae[sors_intra(sors, IV)],
                secundum_x ? _v(medium_x + medium, ordo, medium_z)
                    : _v(medium_x, ordo, medium_z + medium),
                secundum_x ? _v(l - 0.05f, h - 0.04f, 1.0f - recessus)
                    : _v(1.0f - recessus, h - 0.04f, l - 0.05f));
            u += l;
        }
        linea++;
    }
}

interior b32
_conclave_struere (
    HarenaPictura* p)
{
            StatuaStructor* s = statua_structor_creare(p->piscina);
                      Sors  sors;
                       s32  solum[VI];
                       s32  murus[IV];
                       s32  fundus = statua_structor_materia(s, 22.0f,
                           34.0f, 42.0f, FALSUM);
                       s32 lux    = statua_structor_materia(s, 255.0f,
                           196.0f, 110.0f, FALSUM);
                       f32  lx = HARENAE_LATITUDO * 0.5f;
                       f32  lz = HARENAE_PROFUNDITAS * 0.5f;
                       f32  x;
                       f32  z;
                       i32  numerus;
                       i32  k;
    constans HarenaColumna* c = harena_conclavis_columnae(&numerus);

    sors_seminare(&sors, XXIII, ZEPHYRUM);
    per (k = ZEPHYRUM; k < VI; k++)
    {
        solum[k] = _tessera_materia(s, &sors, 52.0f, 92.0f, 100.0f);
    }
    per (k = ZEPHYRUM; k < IV; k++)
    {
        murus[k] = _tessera_materia(s, &sors, 92.0f, 104.0f, 122.0f);
    }
    /* fundus late: conclave in obscuro stat */
    statua_structor_capsa(s, fundus, _v(0.0f, -1.2f, 0.0f),
        _v(90.0f, 1.0f, 90.0f));
    per (z = -lz; z < lz - 0.01f; z += 1.0f)
    {
        per (x = -lx; x < lx - 0.01f; x += 1.0f)
        {
            f32 h = sors_f32(&sors) * 0.03f;

            statua_structor_capsa(s, solum[sors_intra(&sors, VI)],
                _v(x + 0.5f, -0.2f, z + 0.5f),
                _v(0.95f, 0.17f + h, 0.95f));
        }
    }
    /* oculus a +x +z spectat? vide _oculus: muri propinqui humiles */
    {
        StereometriaVector axis = statua_oculi_axis(OCULI_GYRUS, 0.0f);
                       f32 axis_x = axis.x > 0.0f ? 1.0f : -1.0f;
                       f32 axis_z = axis.z > 0.0f ? 1.0f : -1.0f;

        _murum_struere(s, &sors, murus, 0.0f, axis_z * (lz + 0.5f),
            HARENAE_LATITUDO + 2.0f, 2.0f, VERUM);
        _murum_struere(s, &sors, murus, axis_x * (lx + 0.5f), 0.0f,
            HARENAE_PROFUNDITAS, 2.0f, FALSUM);
        _murum_struere(s, &sors, murus, 0.0f, -axis_z * (lz + 0.5f),
            HARENAE_LATITUDO + 2.0f, 0.35f, VERUM);
        _murum_struere(s, &sors, murus, -axis_x * (lx + 0.5f), 0.0f,
            HARENAE_PROFUNDITAS, 0.35f, FALSUM);
        /* lucernae in muris longinquis */
        (vacuum)statua_structor_materiam_polire(s, lux, 0.0f, 0.0f);
        per (k = ZEPHYRUM; k < III; k++)
        {
            f32 u = ((f32)k - 1.0f) * 5.0f;

            statua_structor_capsa(s, murus[k], _v(u, 0.95f,
                axis_z * (lz - 0.12f)), _v(0.3f, 0.12f, 0.3f));
            statua_structor_gleba(s, lux, _v(u, 1.25f,
                axis_z * (lz - 0.12f)), _v(0.13f, 0.2f, 0.13f), 0.15f,
                k + I);
            statua_structor_capsa(s, murus[k], _v(axis_x * (lx - 0.12f),
                0.95f, u * 0.9f), _v(0.3f, 0.12f, 0.3f));
            statua_structor_gleba(s, lux, _v(axis_x * (lx - 0.12f),
                1.25f,
                u * 0.9f), _v(0.13f, 0.2f, 0.13f), 0.15f, k + IV);
        }
    }
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        f32 l = c[k].latus;

        statua_structor_capsa(s, murus[ZEPHYRUM], _v(c[k].x, -0.05f,
            c[k].z), _v(l, 0.3f, l));
        statua_structor_capsa(s, murus[I], _v(c[k].x, 0.25f, c[k].z),
            _v(l * 0.78f, 1.35f, l * 0.78f));
        statua_structor_capsa(s, murus[II], _v(c[k].x, 1.6f, c[k].z),
            _v(l * 0.95f, 0.25f, l * 0.95f));
    }
    si (!_formam_finire(p->piscina, s, &p->conclave))
    {
        redde FALSUM;
    }
    /* lucernae lucent */
    p->conclave.statua->materiae[lux].emissiva = VERUM;
    redde VERUM;
}

/* falcula arcus: a cauda tenui ad caput latum; frons +z, planum
 * iacens (ictus tertius: erectum) */
interior b32
_arcum_struere (
    HarenaPictura* p,
              i32  ordo,
              i32  gradus)
{
    StatuaStructor* s      = statua_structor_creare(p->piscina);
               s32  color  = statua_structor_materia(s, 255.0f, 246.0f,
                   214.0f, VERUM);
               f32 totum   = ordo == II ? 2.9f : 2.5f;
               f32 signum  = ordo == I ? -1.0f : 1.0f;
               f32 t       = (f32)(gradus + I) / (f32)ARCUS_GRADUS;
               f32 caput   = t * 1.25f > 1.0f ? 1.0f : t * 1.25f;
               f32 cauda   = t * 1.35f - 0.45f;
               f32 vis    = t > 0.7f ? (1.0f - t) / 0.3f * 0.8f + 0.2f
                   : 1.0f;
               f32 radius = ordo == II ? 1.75f : 1.6f;
               i32 k;

    cauda = cauda < 0.0f ? 0.0f : cauda;
    per (k = ZEPHYRUM; k < XIV; k++)
    {
        StereometriaVector a[IV];
                       i32 j;

        per (j = ZEPHYRUM; j < II; j++)
        {
            f32 u        = (f32)(k + j) / 14.0f;
            f32 pars     = cauda + (caput - cauda) * u;
            f32 angulus  = signum * (pars - 0.5f) * totum;
            f32 crassus = 0.6f * vis * u * (u > 0.85f ? (1.0f - u)
                / 0.15f : 1.0f);
            f32 externa  = radius;
            f32 interna  = radius - crassus;
            f32 sinus    = (f32)sin((f64)angulus);
            f32 cosinus  = (f32)cos((f64)angulus);

            si (ordo == II)
            {
                /* desuper ante corpus: angulus - ad tergum */
                a[j * II]     = _v(0.0f, -sinus * externa * 0.8f + 0.3f,
                    cosinus * externa);
                a[j * II + I] = _v(0.18f, -sinus * interna * 0.8f
                    + 0.3f, cosinus * interna);
            }
            alioquin
            {
                a[j * II]     = _v(sinus * externa,
                    sinus * 0.25f * signum, cosinus * externa);
                a[j * II + I] = _v(sinus * interna,
                    sinus * 0.25f * signum + 0.05f, cosinus * interna);
            }
        }
        statua_structor_triangulum(s, color, a[ZEPHYRUM], a[I], a[II],
            _v(0.0f, -5.0f, 0.0f), NIHIL);
        statua_structor_triangulum(s, color, a[I], a[III], a[II],
            _v(0.0f, -5.0f, 0.0f), NIHIL);
    }
    si (!_formam_finire(p->piscina, s, &p->arcus[ordo][gradus]))
    {
        redde FALSUM;
    }
    p->arcus[ordo][gradus].statua->materiae[color].emissiva
        = VERUM;
    p->arcus[ordo][gradus].statua->materiae[color].sine_umbra
        = VERUM;
    redde VERUM;
}

interior b32
_frusta_struere (
    HarenaPictura* p)
{
    hic_manens constans f32 COLORES[FRUSTA][III] = {
        { 70.0f, 170.0f, 235.0f },
        { 255.0f, 214.0f, 110.0f },
        { 255.0f, 255.0f, 255.0f },
        { 112.0f, 140.0f, 170.0f },
        { 126.0f, 132.0f, 126.0f },
        { 190.0f, 236.0f, 255.0f },
        { 255.0f, 132.0f, 30.0f },
        { 196.0f, 176.0f, 255.0f },
        { 232.0f, 240.0f, 246.0f },
        { 255.0f, 150.0f, 44.0f }
    };
    i32 k;

    per (k = ZEPHYRUM; k < FRUSTA; k++)
    {
                   b32 lucet = k == HARENA_FRUSTUM_SCINTILLAE
                       || k == HARENA_FRUSTUM_STELLAE
                       || k == HARENA_FRUSTUM_FULGORIS
                       || k == HARENA_FRUSTUM_FAVILLAE;
        StatuaStructor* s     = statua_structor_creare(p->piscina);
                   s32  color = statua_structor_materia(s,
                       COLORES[k][ZEPHYRUM], COLORES[k][I],
                       COLORES[k][II], FALSUM);

        si (!lucet)
        {
            statua_structor_gleba(s, color, _v(0.0f, 0.0f, 0.0f),
                _v(0.5f, 0.5f, 0.5f), 0.1f, I);
        }
        alioquin
        {
            statua_structor_capsa(s, color, _v(0.0f, -0.5f, 0.0f),
                k == HARENA_FRUSTUM_FAVILLAE ? _v(1.0f, 0.3f, 0.3f)
                    : _v(0.35f, 1.0f, 0.35f));
        }
        si (!_formam_finire(p->piscina, s, &p->frusta[k]))
        {
            redde FALSUM;
        }
        p->frusta[k].statua->materiae[color].emissiva = lucet
            || k == HARENA_FRUSTUM_FLAMMAE;
    }
    redde VERUM;
}

/* persona sine plagula: corpus et caput; frons +z */
interior Statua*
_formam_primam (
    Piscina* piscina)
{
    StatuaStructor* s      = statua_structor_creare(piscina);
               s32  vestis = statua_structor_materia(s, 206.0f, 92.0f,
                   60.0f, FALSUM);
               s32 cutis  = statua_structor_materia(s, 236.0f, 226.0f,
                   210.0f, FALSUM);

    statua_structor_gleba(s, vestis, _v(0.0f, 0.5f, 0.0f),
        _v(0.36f, 0.5f, 0.3f), 0.0f, I);
    statua_structor_gleba(s, cutis, _v(0.0f, 1.2f, 0.05f),
        _v(0.34f, 0.36f, 0.34f), 0.0f, II);
    statua_structor_capsa(s, cutis, _v(0.35f, 0.6f, 0.45f),
        _v(0.08f, 0.08f, 0.7f));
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

/* ubi cervix et summum caput in quiete sint, imaginis causa */
interior vacuum
_caput_metiri (
               Persona* q,
    StereometriaMatrix* matrices)
{
    StatuaMensura m;
              i32 k;

    statua_positura(q->statua, q->cycli[CYCLUS_QUIES], 0.0f, matrices);
    q->caput = -1;
    per (k = ZEPHYRUM; q->tituli && k < q->statua->nodorum; k++)
    {
        si (chorda_aequalis_literis(q->tituli[k], "head"))
        {
            q->caput = (s32)k;
            frange;
        }
    }
    si (   q->caput < ZEPHYRUM || !statua_mensuram_rami_capere(q->statua,
        matrices, q->caput, &m))
    {
        /* sine nodo: pars summa corporis */
        q->caput = -1;
        (vacuum)statua_mensuram_capere(q->statua, matrices, &m);
        m.minimum.y += (m.maximum.y - m.minimum.y) * 0.6f;
    }
    q->capitis_medium = stereometria_scalare(stereometria_addere(
        m.minimum, m.maximum), 0.5f);
    si (q->caput >= ZEPHYRUM)
    {
        q->capitis_medium.x  -= matrices[q->caput].e[XII];
        q->capitis_medium.y  -= matrices[q->caput].e[XIII];
        q->capitis_medium.z  -= matrices[q->caput].e[XIV];
    }
    q->capitis_altum = m.maximum.y - m.minimum.y;
    q->capitis_latum = m.maximum.x - m.minimum.x > m.maximum.z
        - m.minimum.z ? m.maximum.x - m.minimum.x : m.maximum.z
        - m.minimum.z;
}

interior b32
_personam_parare (
             HarenaPictura* p,
    constans StatuaFructus* fructus,
                   Persona* persona)
{
    hic_manens constans character* constans TITULI[CYCLI] = {
        "idle", "run", "jump_takeoff", "fall", "jump_land",
        "air_dash", "attack_1", "attack_2", "attack_3", "stomp_windup",
        "stomp_drop", "stomp_hit", "hurt", "down", "somersault",
        "breaststroke", "tread"
    };
            StatuaMensura  m;
       StereometriaMatrix* matrices;
                      i32  k;

    persona->tituli = fructus->statua ? fructus->tituli : NIHIL;
    persona->statua = fructus->statua ? fructus->statua
        : _formam_primam(p->piscina);
    si (!persona->statua)
    {
        redde FALSUM;
    }
    matrices = _matrices(p->piscina, persona->statua);
    persona->alba = harena_statuam_tingere(p->piscina, persona->statua,
        1.0f, 1.0f,
        1.0f, 1.0f, VERUM);
    persona->spectrum = harena_statuam_tingere(p->piscina,
        persona->statua, 0.12f, 0.38f, 0.85f, 0.9f, VERUM);
    si (!matrices || !persona->alba || !persona->spectrum)
    {
        redde FALSUM;
    }
    (vacuum)statua_mensuram_capere(persona->statua, matrices, &m);
    persona->pes    = m.minimum.y;
    persona->scala  = statua_scala_ad_altitudinem(&m,
        PERSONAE_ALTITUDO);
    per (k = ZEPHYRUM; k < CYCLI; k++)
    {
        persona->cycli[k] = statua_cyclum_invenire(persona->statua,
            TITULI[k], NIHIL);
    }
    _caput_metiri(persona, matrices);
    per (k = ZEPHYRUM; k < III; k++)
    {
        s32 c = persona->cycli[CYCLUS_ICTUS_I + k];

        persona->ictus[k] = _momentum(fructus, c, "ictus",
            c >= ZEPHYRUM ? persona->statua->cycli[c].duratio * 0.4f
            : 0.0f);
    }
    redde VERUM;
}

/* cor ex capsis parvis, medium in origine */
interior b32
_cor_struere (
    HarenaPictura* p)
{
    hic_manens constans character* constans FORMA[] = {
        ".##.##.", "#######", "#######", ".#####.", "..###..", "...#..."
    };
    StatuaStructor* s      = statua_structor_creare(p->piscina);
               s32  color  = statua_structor_materia(s, 236.0f, 48.0f,
                   66.0f, FALSUM);
               i32 j;
               i32 k;

    per (j = ZEPHYRUM; j < VI; j++)
    {
        per (k = ZEPHYRUM; k < VII; k++)
        {
            si (FORMA[j][k] == '#')
            {
                statua_structor_capsa(s, color, _v(((f32)k - 3.0f)
                    * 0.085f, (2.0f - (f32)j) * 0.085f, 0.0f),
                    _v(0.085f, 0.085f, 0.17f));
            }
        }
    }
    redde _formam_finire(p->piscina, s, &p->cor);
}

interior f32
_cycli_duratio (
    constans Bestia* b,
                i32  cyclus)
{
    s32 c = b->cycli[cyclus];

    redde c >= ZEPHYRUM ? b->statua->cycli[c].duratio : 0.0f;
}

/* @fructus sine statua: figura simplex ex @textus. Cyclus qui deest
 * per vicarium figurae simplicis */
interior b32
_frigidas_parare (
    HarenaPictura* p,
           Bestia* bestia);

interior b32
_sporam_parare (
             HarenaPictura* p,
                    Bestia* bestia,
    constans StatuaFructus* fructus,
                    chorda  textus)
{
    hic_manens constans character* constans TITULI[SPORAE_CYCLI][II] = {
        { "idle", "idle" }, { "walk", "walk" }, { "flee", "walk" },
        { "turn", "idle" }, { "turned_idle", "idle" },
        { "turned_walk", "walk" }, { "attack", "attack" },
        { "hurt", "hurt" }, { "down", "die" },
        { "turn_back", "idle" }
    };
      constans Statua* forma = fructus->statua;
        StatuaMensura  m;
   StereometriaMatrix* matrices;
                  f32  duratio;
                  i32  k;

    si (!forma)
    {
        PlasticaFiguraFructus figura = plastica_figura_legere(textus,
            ZEPHYRUM, p->piscina);

        forma = figura.successus ? figura.statua : NIHIL;
    }
    si (!forma)
    {
        redde FALSUM;
    }
    bestia->statua  = forma;
    bestia->alba    = harena_statuam_tingere(p->piscina, forma, 1.0f,
        1.0f, 1.0f,
        1.0f, VERUM);
    bestia->rubra   = harena_statuam_tingere(p->piscina, forma, RUBOR,
        RUBOR * 0.1f,
        RUBOR * 0.05f, 0.92f, FALSUM);
    matrices        = _matrices(p->piscina, forma);
    si (   !bestia->alba || !bestia->rubra || !matrices
        || !_frigidas_parare(p, bestia))
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < SPORAE_CYCLI; k++)
    {
        s32 c = statua_cyclum_invenire(forma, TITULI[k][ZEPHYRUM],
            NIHIL);

        bestia->cycli[k] = c >= ZEPHYRUM ? c
            : statua_cyclum_invenire(forma, TITULI[k][I], NIHIL);
    }
    statua_positura(forma, bestia->cycli[SPORAE_QUIES], 0.0f, matrices);
    (vacuum)statua_mensuram_capere(forma, matrices, &m);
    bestia->pes       = m.minimum.y;
    bestia->altitudo  = m.maximum.y - m.minimum.y;
    duratio           = _cycli_duratio(bestia, SPORAE_IMPETUS);
    bestia->ictus     = _momentum(fructus,
        bestia->cycli[SPORAE_IMPETUS], "ictus", duratio * 0.46f);
    redde bestia->altitudo > 0.01f;
}

/* post 'statua': eadem caerulescens, glacie obducta, ardens, fulmine
 * tacta */
interior b32
_frigidas_parare (
    HarenaPictura* p,
           Bestia* bestia)
{
    i32 k;

    bestia->frigida  = harena_statuam_tingere(p->piscina,
        bestia->statua, 0.16f, 0.55f, 0.95f, 0.5f, FALSUM);
    bestia->rigida   = harena_statuam_tingere(p->piscina,
        bestia->statua, 0.42f, 0.78f, 0.98f, 0.88f, FALSUM);
    bestia->ardens   = harena_statuam_tingere(p->piscina,
        bestia->statua, 1.0f, 0.36f, 0.04f, 0.55f, FALSUM);
    bestia->stupens  = harena_statuam_tingere(p->piscina,
        bestia->statua, 0.86f, 0.80f, 1.0f, 0.6f, FALSUM);
    si (   !bestia->frigida || !bestia->rigida || !bestia->ardens
        || !bestia->stupens)
    {
        redde FALSUM;
    }
    /* textura pilei caerulea glaciem celaret: rigens glacies est */
    per (k = ZEPHYRUM; k < bestia->rigida->materiarum; k++)
    {
        si (bestia->rigida->materiae[k].limen_alpha < 0.0f)
        {
            bestia->rigida->materiae[k].textura = -I;
        }
    }
    redde VERUM;
}

/* @color: tinctura statuae ipsius, parte @pars */
interior b32
_bestiam_parare (
     HarenaPictura* p,
            Bestia* bestia,
            chorda  textus,
      constans f32* color,
               f32  pars)
{
    hic_manens constans character* constans TITULI[LIMACIS_CYCLI] = {
        "idle", "walk", "attack", "hurt", "die"
    };
    PlasticaFiguraFructus figura = plastica_figura_legere(textus,
        ZEPHYRUM, p->piscina);
                      i32 k;

    si (!figura.successus)
    {
        redde FALSUM;
    }
    bestia->altitudo  = 1.0f;
    bestia->statua    = harena_statuam_tingere(p->piscina,
        figura.statua,
        color[ZEPHYRUM], color[I], color[II], pars, FALSUM);
    bestia->alba    = harena_statuam_tingere(p->piscina, figura.statua,
        1.0f, 1.0f,
        1.0f, 1.0f, VERUM);
    bestia->rubra   = harena_statuam_tingere(p->piscina, figura.statua,
        1.0f, 0.05f,
        0.02f, 0.92f, FALSUM);
    per (k = ZEPHYRUM; k < LIMACIS_CYCLI; k++)
    {
        bestia->cycli[k] = statua_cyclum_invenire(figura.statua,
            TITULI[k], NIHIL);
    }
    redde bestia->statua && bestia->alba && bestia->rubra
        && _frigidas_parare(p, bestia);
}

HarenaPictura*
harena_pictura_creare (
                   Piscina* piscina,
    constans StatuaFructus* personae,
           constans chorda* bestiae,
    constans StatuaFructus* spora)
{
    /* limax caeruleus plenior, ut albus et ruber ab eo distent */
    hic_manens constans f32  COLORES[III] = { 0.02f, 0.22f, 0.62f };
              HarenaPictura* p;
                        i32  nodi = ZEPHYRUM;
                        i32  k;
                        i32  j;

    p = (HarenaPictura*)piscina_allocare_ordinatum(piscina,
        magnitudo(*p), VIII);
    si (!p)
    {
        redde NIHIL;
    }
    memset(p, ZEPHYRUM, magnitudo(*p));
    p->piscina  = piscina;
    si (   !_bestiam_parare(p, &p->bestiae[PUGNA_LIMAX],
            bestiae[PUGNA_LIMAX], COLORES, 0.6f)
        || !_sporam_parare(p, &p->bestiae[PUGNA_SPORA], spora,
            bestiae[PUGNA_SPORA])
        || !_cor_struere(p) || !_conclave_struere(p)
        || !_frusta_struere(p))
    {
        redde NIHIL;
    }
    p->particulae   = particulae_creare(piscina, PARTICULAE, XI);
    si (!p->particulae)
    {
        redde NIHIL;
    }
    per (k = ZEPHYRUM; k < III; k++)
    {
        per (j = ZEPHYRUM; j < ARCUS_GRADUS; j++)
        {
            si (!_arcum_struere(p, k, j))
            {
                redde NIHIL;
            }
        }
    }
    per (k = ZEPHYRUM; k < PERSONAE_LUDI; k++)
    {
        si (!_personam_parare(p, &personae[k], &p->personae[k]))
        {
            redde NIHIL;
        }
        si (p->personae[k].statua->nodorum > nodi)
        {
            nodi = p->personae[k].statua->nodorum;
        }
    }
    per (k = ZEPHYRUM; k < PUGNA_ATHLETAE; k++)
    {
        p->athletae[k].matrices = (StereometriaMatrix*)
            piscina_allocare_ordinatum(piscina, nodi
                * magnitudo(StereometriaMatrix), VIII);
        si (!p->athletae[k].matrices)
        {
            redde NIHIL;
        }
    }
    per (k = ZEPHYRUM; k < HARENA_PICTURAE_SEDENTES; k++)
    {
        p->sedentes[k].matrices = (StereometriaMatrix*)
            piscina_allocare_ordinatum(piscina, nodi
                * magnitudo(StereometriaMatrix), VIII);
        si (!p->sedentes[k].matrices)
        {
            redde NIHIL;
        }
    }
    p->effigies.matrices = (StereometriaMatrix*)
        piscina_allocare_ordinatum(piscina, nodi
            * magnitudo(StereometriaMatrix), VIII);
    si (!p->effigies.matrices)
    {
        redde NIHIL;
    }
    nodi = p->bestiae[PUGNA_LIMAX].statua->nodorum;
    si (p->bestiae[PUGNA_SPORA].statua->nodorum > nodi)
    {
        nodi = p->bestiae[PUGNA_SPORA].statua->nodorum;
    }
    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
        p->creaturae[k].matrices = (StereometriaMatrix*)
            piscina_allocare_ordinatum(piscina, nodi
                * magnitudo(StereometriaMatrix), VIII);
        si (!p->creaturae[k].matrices)
        {
            redde NIHIL;
        }
    }
    per (k = ZEPHYRUM; k < PILEI; k++)
    {
        p->pilei[k].matrices = _matrices(piscina,
            p->bestiae[PUGNA_SPORA].statua);
        si (!p->pilei[k].matrices)
        {
            redde NIHIL;
        }
    }
    redde p;
}

b32
harena_picturam_praeparare (
    constans HarenaPictura* p,
             StatuaPictrix* sp)
{
    b32 paratae = VERUM;
    i32 k;

    per (k = ZEPHYRUM; k < PUGNA_GENERA; k++)
    {
        constans Bestia* b = &p->bestiae[k];

        paratae = statua_pictrix_parare(sp, b->statua) && paratae;
        paratae = statua_pictrix_parare(sp, b->alba) && paratae;
        paratae = statua_pictrix_parare(sp, b->rubra) && paratae;
        paratae = statua_pictrix_parare(sp, b->frigida) && paratae;
        paratae = statua_pictrix_parare(sp, b->rigida) && paratae;
        paratae = statua_pictrix_parare(sp, b->ardens) && paratae;
        paratae = statua_pictrix_parare(sp, b->stupens) && paratae;
    }
    redde paratae;
}


/* ==================================================
 * Ornatus per gradus
 * ================================================== */

vacuum
harena_picturam_locum_ponere (
    HarenaPictura* p,
    HarenaLocator  locator,
           vacuum* datum)
{
    p->locator          = locator;
    p->locatoris_datum  = datum;
}

vacuum
harena_picturam_lucem_ponere (
        HarenaPictura* p,
    HarenaIlluminator  illuminator,
               vacuum* datum)
{
    p->illuminator          = illuminator;
    p->illuminatoris_datum  = datum;
}

vacuum
harena_picturam_arcum_ponere (
          HarenaPictura* p,
                    i32  athleta,
    constans HerosArcus* arcus)
{
    si (athleta < PUGNA_ATHLETAE)
    {
        p->arcus_athletarum[athleta] = *arcus;
    }
}

constans Statua*
harena_picturae_statua (
    constans HarenaPictura* p,
                       i32  athleta,
                       f32* scala)
{
    constans Persona* persona;

    si (athleta >= PUGNA_ATHLETAE)
    {
        redde NIHIL;
    }
    persona  = &p->personae[p->electae[athleta] % PERSONAE_LUDI];
    *scala   = persona->scala;
    redde persona->statua;
}

vacuum
harena_picturam_a_latere (
                     HarenaPictura* p,
    constans HarenaOculusLateralis* oculus)
{
    p->a_latere = oculus != NIHIL;
    si (oculus)
    {
        p->oculus_lateralis = *oculus;
    }
}

vacuum
harena_picturam_libere (
                 HarenaPictura* p,
    constans HarenaOculusLiber* oculi,
                           i32  numerus)
{
    p->liberi = numerus < HARENA_PICTURAE_OCULI ? numerus
        : HARENA_PICTURAE_OCULI;
    si (p->liberi > ZEPHYRUM)
    {
        memcpy(p->oculi_liberi, oculi, magnitudo(*oculi) * p->liberi);
    }
}

i32
harena_picturae_persona (
    constans HarenaPictura* p,
                       i32  athleta)
{
    redde p->electae[athleta] % PERSONAE_LUDI;
}

vacuum
harena_picturam_athletas_celare (
    HarenaPictura* p,
              b32  celantur)
{
    p->athletae_celantur = celantur;
}

vacuum
harena_picturam_athletam_celare (
    HarenaPictura* p,
              i32  athleta,
              b32  celatur)
{
    p->celati[athleta] = celatur;
}

vacuum
harena_picturam_spectrum_ponere (
    HarenaPictura* p,
              i32  athleta,
              b32  spectrum)
{
    p->spectra[athleta] = spectrum;
}

vacuum
harena_picturam_fauces_ponere (
    HarenaPictura* p,
              f32  x,
              f32  z,
              f32  radius)
{
    p->fauces[ZEPHYRUM]  = x;
    p->fauces[I]         = z;
    p->fauces[II]        = radius;
}

vacuum
harena_directio_mundi (
     f32  dextrorsum,
     f32  sursum,
     f32* x,
     f32* z)
{
    StereometriaVector a = statua_oculi_axis(OCULI_GYRUS, 0.0f);

    *x = a.x * sursum - a.z * dextrorsum;
    *z = a.z * sursum + a.x * dextrorsum;
}

/* supra saltum solitum: oculus iter horizontale addit quo lusor altus in
 * medio maneat */
#define ALTITUDO_SPECTATA  4.0f

/* medium quod oculus spectet */
interior vacuum
_metam_oculi (
    constans HarenaPictura* p,
            constans Pugna* pugna,
      constans HarenaMores* mores,
                       f32* x,
                       f32* z)
{
    f32 medium_x  = 0.0f;
    f32 medium_z  = 0.0f;
    f32 altum     = 0.0f;
    i32 numerus   = p->primum_sequitur ? I : pugna->athletarum;
    i32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        medium_x  += pugna->athletae[k].x / (f32)numerus;
        medium_z  += pugna->athletae[k].z / (f32)numerus;
        altum     += pugna->athletae[k].y / (f32)numerus;
    }
    si (altum > ALTITUDO_SPECTATA)
    {
        StereometriaVector a = statua_oculi_axis(OCULI_GYRUS, 0.0f);
                       f64 gradus = (f64)mores->oculi_inclinatio
                           * 3.14159265358979 / 180.0;
                      f32 iter = (altum - ALTITUDO_SPECTATA)
                          * (f32)(cos(gradus) / sin(gradus));

        medium_x += a.x * iter;
        medium_z += a.z * iter;
    }
    *x = medium_x * mores->oculi_sequela;
    *z = medium_z * mores->oculi_sequela;
    *x += (p->focus_x - *x) * p->focus_pars;
    *z += (p->focus_z - *z) * p->focus_pars;
}

vacuum
harena_picturam_primum_sequi (
    HarenaPictura* p,
              b32  solum)
{
    p->primum_sequitur = solum;
}

vacuum
harena_picturae_focum_ponere (
    HarenaPictura* p,
              f32  x,
              f32  z,
              f32  pars)
{
    p->focus_x     = x;
    p->focus_z     = z;
    p->focus_pars  = pars;
}

vacuum
harena_picturam_incipere (
       HarenaPictura* p,
      constans Pugna* pugna,
constans HarenaMores* mores)
{
    i32 k;

    _metam_oculi(p, pugna, mores, &p->oculus_x, &p->oculus_z);
    p->oculus_prior_x  = p->oculus_x;
    p->oculus_prior_z  = p->oculus_z;
    p->quassatio       = 0.0f;
    particulae_purgare(p->particulae);
    per (k = ZEPHYRUM; k < PILEI; k++)
    {
        p->pilei[k].adest = FALSUM;
    }
    per (k = ZEPHYRUM; k < PUGNA_ATHLETAE; k++)
    {
        p->athletae[k].id  = ZEPHYRUM;
        p->descensus[k]    = -10.0f;
    }
    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
        p->creaturae[k].id = ZEPHYRUM;
    }
}

interior vacuum
_spargere (
             HarenaPictura* p,
             HarenaFrustum  genus,
     constans PugnaEventus* e,
                       i32  numerus,
                       f32  celeritas,
                       f32  mensura,
                       f32  vita)
{
    ParticulaeRecepta r = particulae_recepta_ordinaria();
                  f32 y = e->y;

    r.genus              = (s32)genus;
    r.vita_minima        = vita * 0.6f;
    r.vita_maxima        = vita;
    r.celeritas_minima   = celeritas * 0.4f;
    r.celeritas_maxima   = celeritas;
    r.radius             = 0.15f;
    r.gyrus              = 360.0f;
    r.mensura_initio     = mensura;
    r.mensura_summa      = mensura;
    r.mensura_fine       = 0.0f;
    r.summum             = 0.3f;
    r.mensurae_varietas  = 0.4f;
    r.humus              = PARTICULAE_HUMUS_NULLA;
    commutatio (genus)
    {
        casus HARENA_FRUSTUM_LIMACIS:
        casus HARENA_FRUSTUM_SPORAE:
        casus HARENA_FRUSTUM_LAPIDIS:
        casus HARENA_FRUSTUM_GLACIEI:
            r.directio[ZEPHYRUM]  = e->ante_x;
            r.directio[I]         = 1.0f;
            r.directio[II]        = e->ante_z;
            r.dispersio           = 0.9f;
            r.gravitas            = 16.0f;
            y                    += 0.2f;
            frange;
        casus HARENA_FRUSTUM_NEBULAE:
            r.directio[I]     = 0.3f;
            r.dispersio       = 4.0f;
            r.gravitas        = -2.0f;
            r.resistentia     = 5.0f;
            r.mensura_initio  = mensura * 0.3f;
            frange;
        casus HARENA_FRUSTUM_FLAMMAE:
            r.directio[I]  = 1.0f;
            r.dispersio    = 1.4f;
            r.gravitas     = -4.0f;
            r.resistentia  = 3.0f;
            frange;
        casus HARENA_FRUSTUM_SCINTILLAE:
        casus HARENA_FRUSTUM_STELLAE:
        casus HARENA_FRUSTUM_FULGORIS:
            r.directio[ZEPHYRUM]  = e->ante_x;
            r.directio[I]         = 0.5f;
            r.directio[II]        = e->ante_z;
            r.dispersio           = 1.2f;
            r.gravitas            = 4.0f;
            r.resistentia         = 4.0f;
            frange;
        casus HARENA_FRUSTUM_PULVERIS:
        ordinarius:
            r.directio[I]         = 0.25f;
            r.dispersio           = 4.0f;
            r.gravitas            = -0.6f;
            r.resistentia         = 4.0f;
            r.mensura_initio      = mensura * 0.4f;
            y                    += 0.12f;
            frange;
    }
    (vacuum)particulae_emittere(p->particulae, &r, e->x, y, e->z,
        numerus, NIHIL);
}

vacuum
harena_picturam_spargere (
    HarenaPictura* p,
    HarenaFrustum  genus,
              f32  x,
              f32  y,
              f32  z,
              i32  numerus,
              f32  celeritas,
              f32  mensura,
              f32  vita)
{
    PugnaEventus e;

    memset(&e, ZEPHYRUM, magnitudo(e));
    e.x = x;
    e.y = y;
    e.z = z;
    _spargere(p, genus, &e, numerus, celeritas, mensura, vita);
}

/* receptum semper idem (recepta diversa numerantur): motus rotae per
 * impetum intrat */
vacuum
harena_picturam_favillas_iacere (
    HarenaPictura* p,
              f32  x,
              f32  y,
              f32  z,
              i32  numerus,
     constans f32* impetus)
{
    ParticulaeRecepta r = particulae_recepta_ordinaria();

    r.genus               = (s32)HARENA_FRUSTUM_FAVILLAE;
    r.vita_minima         = 0.2f;
    r.vita_maxima         = 0.6f;
    r.directio[ZEPHYRUM]  = -1.0f;
    r.directio[I]         = 0.75f;
    r.directio[II]        = 0.15f;
    r.dispersio           = 0.55f;
    r.celeritas_minima    = 2.0f;
    r.celeritas_maxima    = 7.0f;
    r.radius              = 0.05f;
    r.gravitas            = 15.0f;
    r.resistentia         = 1.0f;
    r.mensura_initio      = 0.3f;
    r.mensura_summa       = 0.3f;
    r.mensura_fine        = 0.03f;
    r.summum              = 0.2f;
    r.mensurae_varietas   = 0.45f;
    r.gyrus               = 0.0f;
    r.humus               = PARTICULAE_HUMUS_NULLA;
    (vacuum)particulae_emittere(p->particulae, &r, x, y, z, numerus,
        impetus);
}

vacuum
harena_picturam_quatere (
    HarenaPictura* p,
              f32  vis)
{
    si (vis > p->quassatio)
    {
        p->quassatio = vis;
    }
}

/* sedes vacua aut vetustissima */
interior vacuum
_pileum_relinquere (
            HarenaPictura* p,
           constans Pugna* pugna,
    constans PugnaEventus* e)
{
    constans PugnaCreatura* c      = &pugna->creaturae[e->index];
                    Pileus* sedes  = &p->pilei[ZEPHYRUM];
                       i32  k;

    per (k = ZEPHYRUM; k < PILEI; k++)
    {
        si (!p->pilei[k].adest)
        {
            sedes = &p->pilei[k];
            frange;
        }
        si (p->pilei[k].natus < sedes->natus)
        {
            sedes = &p->pilei[k];
        }
    }
    sedes->adest   = VERUM;
    sedes->x       = c->x;
    sedes->z       = c->z;
    sedes->ante_x  = c->ante_x;
    sedes->ante_z  = c->ante_z;
    sedes->natus   = (f32)pugna->passus * PUGNA_DT;
}

interior vacuum
_eventum_ornare (
            HarenaPictura* p,
           constans Pugna* pugna,
    constans PugnaEventus* e)
{
             f32 quassatio  = 0.0f;
    /* mortuae quoque genus in serie manet */
    HarenaFrustum massa      = HARENA_FRUSTUM_LIMACIS;

    si (   e->index < PUGNA_CREATURAE
        && pugna->creaturae[e->index].genus == PUGNA_SPORA)
    {
        massa = HARENA_FRUSTUM_SPORAE;
    }
    si (   e->index < PUGNA_CREATURAE
        && pugna->creaturae[e->index].aliena)
    {
        massa = HARENA_FRUSTUM_LAPIDIS;
    }
    commutatio (e->genus)
    {
        casus PUGNA_EVENTUS_PERCUTIT:
            _spargere(p, HARENA_FRUSTUM_SCINTILLAE, e, e->vis
                > 1.5f ? XIV : VII,
                9.0f, 0.22f, 0.28f);
            _spargere(p, massa, e, e->vis > 1.5f ? X : V,
                6.0f,
                0.16f, 0.5f);
            quassatio = e->vis > 1.5f ? 0.16f : 0.05f;
            frange;
        casus PUGNA_EVENTUS_PARTITUR:
            _spargere(p, massa, e, XVIII, 7.0f, 0.22f, 0.7f);
            _spargere(p, HARENA_FRUSTUM_STELLAE, e, VI, 8.0f, 0.25f,
                0.3f);
            frange;
        casus PUGNA_EVENTUS_MORITUR:
            _spargere(p, massa, e, XVI, 7.0f, 0.2f, 0.7f);
            si (massa == HARENA_FRUSTUM_SPORAE)
            {
                _pileum_relinquere(p, pugna, e);
            }
            _spargere(p, HARENA_FRUSTUM_PULVERIS, e, VIII, 2.5f, 0.35f,
                0.5f);
            frange;
        casus PUGNA_EVENTUS_NASCITUR:
            _spargere(p, HARENA_FRUSTUM_PULVERIS, e, X, 4.0f, 0.35f,
                0.5f);
            quassatio = 0.06f;
            frange;
        casus PUGNA_EVENTUS_MUTATUR:
            quassatio = 0.07f;
            frange;
        casus PUGNA_EVENTUS_SANAT:
            _spargere(p, HARENA_FRUSTUM_STELLAE, e, VIII, 4.0f, 0.18f,
                0.5f);
            frange;
        casus PUGNA_EVENTUS_SALIT:
        casus PUGNA_EVENTUS_DESCENDIT:
            /* vis 0: ignota */
            si (e->genus == PUGNA_EVENTUS_DESCENDIT && e->vis > 0.0f)
            {
                f32 vis = e->vis < 20.0f ? e->vis : 20.0f;

                si (vis > 3.0f)
                {
                    _spargere(p, HARENA_FRUSTUM_PULVERIS, e,
                        (i32)(vis * 0.6f), 1.5f + vis * 0.15f,
                        0.16f + vis * 0.01f, 0.35f);
                }
                quassatio = vis > 16.0f ? 0.06f : 0.0f;
                frange;
            }
            _spargere(p, HARENA_FRUSTUM_PULVERIS, e, V, 2.5f, 0.25f,
                0.35f);
            frange;
        casus PUGNA_EVENTUS_FUGIT:
            _spargere(p, HARENA_FRUSTUM_PULVERIS, e, VIII, 3.0f, 0.32f,
                0.4f);
            frange;
        casus PUGNA_EVENTUS_IMPRIMIT:
            _spargere(p, HARENA_FRUSTUM_PULVERIS, e, XXII, 8.0f, 0.5f,
                0.6f);
            quassatio = e->vis > 0.0f ? 0.24f : 0.13f;
            frange;
        casus PUGNA_EVENTUS_EXPLODIT:
            _spargere(p, HARENA_FRUSTUM_SCINTILLAE, e, XXX, 16.0f,
                0.45f,
                0.4f);
            _spargere(p, HARENA_FRUSTUM_STELLAE, e, XX, 11.0f, 0.6f,
                0.45f);
            _spargere(p, HARENA_FRUSTUM_PULVERIS, e, XXXVI, 9.0f, 1.1f,
                0.9f);
            quassatio = 0.3f;
            frange;
        casus PUGNA_EVENTUS_LAEDITUR:
            _spargere(p, HARENA_FRUSTUM_STELLAE, e, X, 8.0f, 0.25f,
                0.3f);
            quassatio = 0.2f;
            frange;
        ordinarius:
            frange;
    }
    si (quassatio > p->quassatio)
    {
        p->quassatio = quassatio;
    }
}

vacuum
harena_picturam_demittere (
    HarenaPictura* p,
              i32  lusor,
              b32  demissus)
{
    p->demissi[lusor] = demissus;
}

/* fibra elastica: saltus tendit, descensus premit, deinde quiescit */
interior vacuum
_elasticam_agere (
    HarenaPictura* p,
    constans Pugna* pugna)
{
    i32 k;

    per (k = ZEPHYRUM; k < PUGNA_ATHLETAE; k++)
    {
        p->elastica_prior[k]  = p->elastica[k];
        p->elastica_v[k]      -= ((p->elastica[k]
            - (p->demissi[k] ? DEMISSI_ELASTICA : 0.0f)) * ELASTICA_VIS
            + p->elastica_v[k] * ELASTICA_FRENUM) * PUGNA_DT;
        p->elastica[k]        += p->elastica_v[k] * PUGNA_DT;
    }
    per (k = ZEPHYRUM; k < pugna->eventuum; k++)
    {
        constans PugnaEventus* e = &pugna->eventus[k];

        si (   e->vis <= 0.0f || (e->genus != PUGNA_EVENTUS_SALIT
            && e->genus != PUGNA_EVENTUS_DESCENDIT
            && e->genus != PUGNA_EVENTUS_FUGIT))
        {
            perge;
        }
        p->elastica[e->index] = e->genus == PUGNA_EVENTUS_SALIT
            ? 0.24f : e->genus == PUGNA_EVENTUS_FUGIT ? -0.22f
            : -0.022f * (e->vis < 20.0f ? e->vis : 20.0f);
        p->elastica_v[e->index] = 0.0f;
    }
}

vacuum
harena_picturam_gradui (
          HarenaPictura* p,
         constans Pugna* pugna,
    constans PugnaMores* pugnae,
   constans HarenaMores* mores)
{
    f32 medium_x;
    f32 medium_z;
    f32 k = mores->oculi_celeritas * PUGNA_DT;
    i32 j;

    k = k > 1.0f ? 1.0f : k;
    _metam_oculi(p, pugna, mores, &medium_x, &medium_z);
    p->oculus_prior_x  = p->oculus_x;
    p->oculus_prior_z  = p->oculus_z;
    p->oculus_x        += (medium_x - p->oculus_x) * k;
    p->oculus_z        += (medium_z - p->oculus_z) * k;
    p->quassatio       *= 0.88f;
    si (p->quassatio < 0.002f)
    {
        p->quassatio = 0.0f;
    }
    per (j = ZEPHYRUM; j < pugna->eventuum; j++)
    {
        constans PugnaEventus* e = &pugna->eventus[j];

        _eventum_ornare(p, pugna, e);
        si (e->genus == PUGNA_EVENTUS_DESCENDIT)
        {
            p->descensus[e->index] = (f32)pugna->passus * PUGNA_DT;
        }
    }
    _elasticam_agere(p, pugna);
    /* vestigium fugae */
    per (j = ZEPHYRUM; j < pugna->athletarum; j++)
    {
        constans PugnaAthleta* a = &pugna->athletae[j];

        si (a->actus == PUGNA_FUGIT && pugna->passus % III == ZEPHYRUM)
        {
            PugnaEventus e;

            memset(&e, ZEPHYRUM, magnitudo(e));
            e.x = a->x;
            e.y = a->y + 0.3f;
            e.z = a->z;
            _spargere(p, HARENA_FRUSTUM_PULVERIS, &e, II, 0.6f, 0.3f,
                0.3f);
        }
    }
    (vacuum)pugnae;
    particulae_gradi(p->particulae, PUGNA_DT, NIHIL, NIHIL, NIHIL);
}


/* ==================================================
 * Positurae
 * ================================================== */

interior f32
_inter (
    f32 prior,
    f32 nunc,
    f32 pars)
{
    f32 d = nunc - prior;

    redde d > SALTUS_VISUS || d < -SALTUS_VISUS ? nunc
        : prior + d * pars;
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

interior f32
_duratio (
    constans Statua* statua,
                s32  cyclus)
{
    /* ne finis cycli in initium involvatur */
    redde cyclus >= ZEPHYRUM ? statua->cycli[cyclus].duratio * 0.985f
        : 0.0f;
}

interior vacuum
_posituram_ponere (
           Positura* p,
    constans Statua* statua,
                i32  id,
                s32  cyclus,
                f32  tempus,
                f32  mundi,
                f32  mixtio)
{
    f32 pondus;

    si (p->id != id)
    {
        p->id              = id;
        p->cyclus          = cyclus;
        p->prior           = cyclus;
        p->prioris_tempus  = tempus;
        p->mutatus         = mundi - 1.0f;
    }
    si (p->cyclus != cyclus)
    {
        p->prior           = p->cyclus;
        p->prioris_tempus  = p->tempus;
        p->cyclus          = cyclus;
        p->mutatus         = mundi;
    }
    p->tempus  = tempus;
    pondus     = mixtio > 0.0f ? (mundi - p->mutatus) / mixtio : 1.0f;
    si (pondus >= 1.0f || pondus < 0.0f)
    {
        statua_positura(statua, cyclus, tempus, p->matrices);
        redde;
    }
    statua_positura_mixta(statua, p->prior, p->prioris_tempus, cyclus,
        tempus, pondus, p->matrices);
}

/* res moventur, dum gelu haerent tempus actus stat */
interior vacuum
_athletae_cyclum (
           HarenaPictura* p,
        constans Persona* persona,
   constans PugnaAthleta* a,
     constans PugnaMores* m,
                     i32  index,
                     f32  t,
                     f32  mundi,
          PersonaeCyclus* cyclus,
                     f32* tempus)
{
    constans Statua* s = persona->statua;
                f32  v = (f32)sqrt((f64)(a->vx * a->vx
                    + a->vz * a->vz));
                f32 d;

    commutatio (a->actus)
    {
        casus PUGNA_FERIT:
            *cyclus  = (PersonaeCyclus)((i32)CYCLUS_ICTUS_I + a->ictus);
            d        = _duratio(s, persona->cycli[*cyclus]);
            *tempus  = t < m->ictus[a->ictus].tempus
                ? _aptare(t, 0.0f, m->ictus[a->ictus].tempus, 0.0f,
                    persona->ictus[a->ictus])
                : _aptare(t, m->ictus[a->ictus].tempus,
                    m->ictus[a->ictus].finis,
                    persona->ictus[a->ictus], d);
            redde;
        casus PUGNA_FUGIT:
            *cyclus  = CYCLUS_FUGA;
            *tempus  = _aptare(t, 0.0f, m->fuga_tempus, 0.0f,
                _duratio(s, persona->cycli[CYCLUS_FUGA]));
            redde;
        casus PUGNA_PENDET:
            *cyclus  = CYCLUS_PENDET;
            *tempus  = _aptare(t, 0.0f, m->impressio_mora, 0.0f,
                _duratio(s, persona->cycli[CYCLUS_PENDET]));
            redde;
        casus PUGNA_CADIT:
            *cyclus  = CYCLUS_CADIT;
            *tempus  = t;
            redde;
        casus PUGNA_IMPRESSIT:
            *cyclus  = CYCLUS_IMPRESSIT;
            *tempus  = _aptare(t, 0.0f, m->impressio_quies, 0.0f,
                _duratio(s, persona->cycli[CYCLUS_IMPRESSIT]));
            redde;
        casus PUGNA_LAESUS:
            *cyclus  = CYCLUS_LAESUS;
            *tempus  = _aptare(t, 0.0f, m->laesus_tempus, 0.0f,
                _duratio(s, persona->cycli[CYCLUS_LAESUS]));
            redde;
        casus PUGNA_IACET:
            d        = _duratio(s, persona->cycli[CYCLUS_IACET]);
            *cyclus  = CYCLUS_IACET;
            *tempus  = t < d ? t : d;
            redde;
        casus PUGNA_LIBER:
        ordinarius:
            frange;
    }
    si (a->natat && a->in_solo)
    {
        /* figura sine cyclis natandi currit aut stat */
        *cyclus = v > 0.4f ? CYCLUS_NATAT : CYCLUS_FLUITAT;
        si (persona->cycli[*cyclus] < ZEPHYRUM)
        {
            *cyclus = v > 0.4f ? CYCLUS_CURSUS : CYCLUS_QUIES;
        }
        *tempus = mundi;
        redde;
    }
    si (!a->in_solo)
    {
        /* saltus in aere: ut in mundo ambulatoris */
        si (   a->saltus_usi > ZEPHYRUM && t < VOLUTIO
            && persona->cycli[CYCLUS_VOLUTIO] >= ZEPHYRUM)
        {
            *cyclus  = CYCLUS_VOLUTIO;
            *tempus  = _aptare(t, 0.0f, VOLUTIO, 0.0f,
                _duratio(s, persona->cycli[CYCLUS_VOLUTIO]));
            redde;
        }
        si (a->vy > 0.0f)
        {
            d        = _duratio(s, persona->cycli[CYCLUS_ASCENSUS]);
            *cyclus  = CYCLUS_ASCENSUS;
            *tempus  = t < d ? t : d;
            redde;
        }
        *cyclus = CYCLUS_LAPSUS;
        *tempus = mundi;
        redde;
    }
    si (v > 0.8f)
    {
        *cyclus = CYCLUS_CURSUS;
        *tempus = mundi;
        redde;
    }
    d = _duratio(s, persona->cycli[CYCLUS_DESCENSUS]);
    si (mundi - p->descensus[index] < d)
    {
        *cyclus = CYCLUS_DESCENSUS;
        *tempus = mundi - p->descensus[index];
        redde;
    }
    *cyclus = CYCLUS_QUIES;
    *tempus = mundi;
}

interior StereometriaMatrix
_locatio (
    f32 x,
    f32 y,
    f32 z,
    f32 ante_x,
    f32 ante_z,
    f32 scala,
    f32 pes)
{
    StereometriaMatrix m = stereometria_multiplicare(
        stereometria_translatio(_v(x, y, z)),
        stereometria_rotatio_y((f32)atan2((f64)ante_x, (f64)ante_z)));

    redde stereometria_multiplicare(m, stereometria_ex_trs(
        _v(0.0f, -pes * scala, 0.0f),
        stereometria_quaternio_identitas(),
        _v(scala, scala, scala)));
}

/* figura tanto altior quanto angustior: moles manet, pes stat */
interior StereometriaMatrix
_locatio_elastica (
    StereometriaMatrix locatio,
                   f32 y,
                   f32 elastica)
{
    f32 l = (f32)sqrt((f64)(1.0f / (1.0f + elastica)));

    StereometriaMatrix m = locatio;

    /* columnae: x et z locales, y mundi (figura recta stat) */
    m.e[ZEPHYRUM]  *= l;
    m.e[I]         *= 1.0f + elastica;
    m.e[II]        *= l;
    m.e[VIII]      *= l;
    m.e[IX]        *= 1.0f + elastica;
    m.e[X]         *= l;
    m.e[IV]        *= l;
    m.e[V]         *= 1.0f + elastica;
    m.e[VI]        *= l;
    m.e[XIII]      = y + (m.e[XIII] - y) * (1.0f + elastica);
    redde m;
}

interior vacuum
_locare (
                  StatuaLocatae* index,
                constans Statua* statua,
    constans StereometriaMatrix* matrices,
             StereometriaMatrix  locatio)
{
    StatuaLocata l;

    memset(&l, ZEPHYRUM, magnitudo(l));
    l.statua    = statua;
    l.matrices  = matrices;
    l.locatio   = locatio;
    (vacuum)statua_locatae_addere(index, &l);
}

vacuum
harena_picturam_personam_locare (
                  HarenaPictura* p,
                  StatuaLocatae* index,
                            i32  sedes,
                            i32  persona,
    constans StereometriaMatrix* locus,
                            f32  tempus)
{
    constans Persona* q = &p->personae[persona % PERSONAE_LUDI];
            Positura* s = &p->sedentes[sedes];

    _posituram_ponere(s, q->statua, persona + I, q->cycli[CYCLUS_QUIES],
        tempus, tempus, 0.0f);
    _locare(index, q->statua, s->matrices, stereometria_multiplicare(
        *locus, stereometria_ex_trs(_v(0.0f, -q->pes * q->scala, 0.0f),
        stereometria_quaternio_identitas(), _v(q->scala, q->scala,
        q->scala))));
}

b32
harena_picturam_effigiem_pingere (
    HarenaPictura* p,
    StatuaPictrix* sp,
          Pictrix* pictrix,
              i32  persona,
              f32  tempus,
              b32  loquitur,
              i32  x,
              i32  y,
              i32  latitudo,
              i32  altitudo)
{
      constans Persona* q      = &p->personae[persona % PERSONAE_LUDI];
              Positura* s      = &p->effigies;
                   f32  altum  = q->capitis_altum * q->scala;
                   f32  latum  = q->capitis_latum * q->scala
                       * EFFIGIEI_LATUM * (f32)altitudo / (f32)latitudo;
                   f32  visum  = altum * EFFIGIEI_VISUM > latum
                       ? altum * EFFIGIEI_VISUM : latum;
                   f32  medium = altum * 0.5f + visum * (EFFIGIEI_MARGO
                       - 0.5f);           /* a medio capitis */
    StereometriaVector  centrum = q->capitis_medium;
  StereometriaQuaternio versio;
                   f32  nutus  = loquitur ? (f32)sin((f64)(tempus
                       * 19.0f)) : 0.0f;
          StatuaOculus  oculus;
          StatuaLocata  l;
    StereometriaVector  axis   = statua_oculi_axis(0.0f,
        EFFIGIEI_INCLINATIO);
                   f32  distantia = visum * 0.5f
                       / (f32)tan((f64)(EFFIGIEI_CAMPUS * 0.5f * PI
                       / 180.0f));
                   b32 bene;

    _posituram_ponere(s, q->statua, persona + I, q->cycli[CYCLUS_QUIES],
        tempus, tempus, 0.0f);
    memset(&l, ZEPHYRUM, magnitudo(l));
    l.statua    = q->statua;
    l.matrices  = s->matrices;
    si (q->caput >= ZEPHYRUM)
    {
        centrum.x += s->matrices[q->caput].e[XII];
        centrum.y += s->matrices[q->caput].e[XIII];
        centrum.z += s->matrices[q->caput].e[XIV];
    }
    versio    = stereometria_quaternio_ex_axe(_v(0.0f, 1.0f, 0.0f),
        EFFIGIEI_GYRUS + nutus * 0.03f);
    centrum   = stereometria_quaternio_vertere(versio,
        stereometria_scalare(centrum, -q->scala));
    centrum.y += nutus * altum * 0.02f;
    l.locatio = stereometria_ex_trs(centrum, versio, _v(q->scala,
        q->scala, q->scala));
    memset(&oculus, ZEPHYRUM, magnitudo(oculus));
    oculus.locus        = _v(-axis.x * distantia, medium - axis.y
        * distantia, -axis.z * distantia);
    oculus.inclinatio   = EFFIGIEI_INCLINATIO;
    oculus.campus       = EFFIGIEI_CAMPUS;
    oculus.prope        = 0.05f;
    oculus.illuminatum  = VERUM;
    si (!statua_pictrix_parare(sp, q->statua))
    {
        redde FALSUM;
    }
    pictrix_visum_ponere(pictrix, x, y, latitudo, altitudo);
    bene = statua_pictrix_pingere(sp, &l, I, &oculus, latitudo,
        altitudo, NIHIL);
    pictrix_visum_ponere(pictrix, ZEPHYRUM, ZEPHYRUM, ZEPHYRUM,
        ZEPHYRUM);
    redde bene;
}

/* tempus actus inter gradus; gelu: stat */
interior f32
_tempus_inter (
    f32 prius,
    f32 nunc,
    f32 pars)
{
    redde nunc >= prius && nunc - prius < 0.1f
        ? prius + (nunc - prius) * pars : nunc;
}

interior vacuum
_arcum_locare (
           HarenaPictura* p,
           StatuaLocatae* index,
   constans PugnaAthleta* a,
     constans PugnaMores* m,
                     f32  t,
                     f32  x,
                     f32  y,
                     f32  z)
{
    f32 u = (t - m->ictus[a->ictus].tempus + ARCUS_ANTE)
        / (ARCUS_ANTE + ARCUS_POST);
    i32 gradus;
    i32 k;

    si (u < 0.0f || u >= 1.0f)
    {
        redde;
    }
    gradus = (i32)(u * (f32)ARCUS_GRADUS);
    /* ictus latior bis pingitur, utrimque versus */
    per (k = ZEPHYRUM; k <= (i32)(a->ictus_latior > 0.0f); k++)
    {
        f32 v = a->ictus_latior > 0.0f ? (k ? LATIOR : -LATIOR) : 0.0f;

        _locare(index, p->arcus[a->ictus][gradus].statua,
            p->arcus[a->ictus][gradus].matrices, _locatio(x,
            y + ARCUS_ALTITUDO, z, a->ante_x + a->ante_z * v,
            a->ante_z - a->ante_x * v,
            pugna_ictus_distantia(m, a) / 1.9f, 0.0f));
    }
}

interior vacuum
_athletas_locare (
          HarenaPictura* p,
          StatuaLocatae* index,
          StatuaPictrix* sp,
         constans Pugna* pugna,
         constans Pugna* prior,
    constans PugnaMores* m,
   constans HarenaMores* mores,
           constans i32* personae_index,
                    f32  pars,
                    f32  mundi)
{
    i32 k;

    per (k = ZEPHYRUM; k < pugna->athletarum; k++)
    {
        constans PugnaAthleta* a = &pugna->athletae[k];
        constans PugnaAthleta* b = &prior->athletae[k];
             constans Persona* persona = &p->personae[personae_index[k]
                 % PERSONAE_LUDI];
                          f32 x = _inter(b->x, a->x, pars);
                          f32 y = _inter(b->y, a->y, pars);
                          f32 z = _inter(b->z, a->z, pars);
                          f32 t = a->actus == b->actus
                              ? _tempus_inter(b->tempus, a->tempus,
                              pars)
                              : a->tempus;
               PersonaeCyclus cyclus;
                          f32 tempus;
                          b32 alba;
                 StatuaLocata locata;
                 StatuaLocata velum;

        memset(&locata, ZEPHYRUM, magnitudo(locata));
        _athletae_cyclum(p, persona, a, m, k, t, mundi, &cyclus,
            &tempus);
        _posituram_ponere(&p->athletae[k], persona->statua,
            personae_index[k] + I, persona->cycli[cyclus], tempus,
            mundi,
            a->actus == PUGNA_FERIT ? 0.03f : MIXTIO);
        /* tutus: micat (natans non); percussus: albus */
        alba = mores->candor && a->actus == PUGNA_LAESUS
            && (a->gelu > 0.0f || a->tempus < 0.05f);
        si (   p->celati[k] || (a->tutum > 0.0f && !a->natat
            && a->actus != PUGNA_LAESUS && a->actus != PUGNA_IACET
            && pugna->passus % VIII < III))
        {
            perge;
        }
        locata.statua    = persona->statua;
        locata.matrices  = p->athletae[k].matrices;
        locata.locatio   = _locatio_elastica(_locatio(x, y, z,
            _inter(b->ante_x, a->ante_x, pars), _inter(b->ante_z,
            a->ante_z, pars), persona->scala, persona->pes), y,
            mores->elastica * (p->elastica_prior[k] + (p->elastica[k]
            - p->elastica_prior[k]) * pars));
        si (a->actus != PUGNA_LIBER)
        {
            p->arcus_athletarum[k].intentus  = FALSUM;
            p->arcus_athletarum[k].tendit    = FALSUM;
        }
        heros_sagittarium_locare(&p->sagittarii[k],
            &p->arcus_athletarum[k], mundi, &locata);
        pannus_lusoris_suspendere(p->panni[k], heros_pannus_sine_solo(
            persona->statua, persona->cycli[cyclus]));
        /* post omnes flexus; vestis colores tinctae (alba, spectrum)
         * sumit */
        locata.statua = alba ? persona->alba : p->spectra[k]
            ? persona->spectrum : persona->statua;
        si (   p->panni[k] && persona->tituli
            && pannus_lusoris_vestire(p->panni[k], sp, persona->tituli,
                (s64)((f64)mundi * 1000.0), &locata, &velum))
        {
            (vacuum)statua_locatae_addere(index, &velum);
        }
        _locare(index, locata.statua, locata.matrices, locata.locatio);
        si (mores->vestigium && a->actus == PUGNA_FERIT)
        {
            _arcum_locare(p, index, a, m, t, x, y, z);
        }
    }
}

interior vacuum
_limacis_cyclum (
   constans PugnaCreatura* c,
      constans PugnaMores* m,
                      f32  t,
                      f32  mundi,
            LimacisCyclus* cyclus,
                      f32* tempus,
                      f32* scala)
{
    f32 tremor;
    f32 admonitio = m->limax_admonitio;

    commutatio (c->motus)
    {
        casus PUGNA_COMPRIMITUR:
            *cyclus  = LIMACIS_SALTUS;
            *tempus  = _aptare(t, 0.0f, m->limax_compressio, 0.68f,
                0.8f + 0.02f);
            redde;
        casus PUGNA_SALIT:
            *cyclus  = LIMACIS_SALTUS;
            *tempus  = _aptare(t, 0.0f, m->limax_saltus, 0.03f, 0.66f);
            redde;
        casus PUGNA_ADMONET:
            *cyclus  = LIMACIS_IMPETUS;
            tremor   = (f32)sin((f64)(t * 60.0f)) * 0.018f;
            *tempus  = _aptare(t, 0.0f, admonitio * 0.5f, 0.0f,
                0.2f);
            *scala  *= 1.0f + 0.12f * _aptare(t, 0.0f,
                admonitio, 0.0f, 1.0f) + tremor;
            redde;
        casus PUGNA_IRRUIT:
            *cyclus  = LIMACIS_IMPETUS;
            *tempus  = _aptare(t, 0.0f, m->limax_impetus, 0.2f, 0.45f);
            redde;
        casus PUGNA_RESPIRAT:
            *cyclus  = LIMACIS_IMPETUS;
            *tempus  = _aptare(t, 0.0f, m->limax_quies, 0.45f, 0.69f);
            redde;
        casus PUGNA_DOLET:
        casus PUGNA_PARTITUR:
            *cyclus  = LIMACIS_DOLOR;
            *tempus  = _aptare(t, 0.0f, m->limax_laesa, 0.05f, 0.44f);
            redde;
        casus PUGNA_MORITUR:
            *cyclus  = LIMACIS_MORS;
            *tempus  = _aptare(t, 0.0f, 0.28f, 0.1f, 0.9f);
            redde;
        casus PUGNA_NASCITUR:
            *cyclus  = LIMACIS_SALTUS;
            *tempus  = 0.58f;
            redde;
        casus PUGNA_QUIESCIT:
        ordinarius:
            *cyclus  = LIMACIS_QUIES;
            *tempus  = mundi + (f32)(c->id % VII) * 0.31f;
            redde;
    }
}

interior SporaeCyclus
_sporae_cyclum (
   constans PugnaCreatura* c,
      constans PugnaMores* m,
          constans Bestia* b,
                      f32  t,
                      f32  mundi,
                      f32* tempus,
                      f32* scala)
{
    f32 impar = mundi + (f32)(c->id % VII) * 0.17f;

    commutatio (c->motus)
    {
        casus PUGNA_ADMONET:
            /* in summo haeret donec irruit */
            *tempus = _aptare(t, 0.0f, m->spora_admonitio * 0.8f, 0.0f,
                b->ictus * 0.86f);
            redde SPORAE_IMPETUS;
        casus PUGNA_IRRUIT:
            *tempus = _aptare(t, 0.0f, m->spora_impetus,
                b->ictus * 0.86f, b->ictus * 1.2f);
            redde SPORAE_IMPETUS;
        casus PUGNA_RESPIRAT:
            *tempus = _aptare(t, 0.0f, m->spora_quies, b->ictus * 1.2f,
                _cycli_duratio(b, SPORAE_IMPETUS));
            redde SPORAE_IMPETUS;
        casus PUGNA_MUTATUR:
            *tempus = _aptare(t, 0.0f, m->spora_mutatio, 0.0f,
                _cycli_duratio(b, SPORAE_MUTATIO));
            redde SPORAE_MUTATIO;
        casus PUGNA_REVERTITUR:
            *tempus = _aptare(t, 0.0f, m->spora_reversio, 0.0f,
                _cycli_duratio(b, SPORAE_REVERSIO));
            redde SPORAE_REVERSIO;
        casus PUGNA_DOLET:
            si (!c->irata)
            {
                /* cyclus doloris formam iratam ostendit */
                *tempus  = 0.0f;
                *scala   *= 0.9f;
                redde SPORAE_QUIES;
            }
            *tempus = _aptare(t, 0.0f, m->spora_laesa, 0.0f,
                _cycli_duratio(b, SPORAE_DOLOR));
            redde SPORAE_DOLOR;
        casus PUGNA_TIMET:
            *tempus = impar;
            redde SPORAE_FUGA;
        casus PUGNA_AMBULAT:
            *tempus = impar;
            redde c->irata ? SPORAE_IRATAE_GRESSUS : SPORAE_GRESSUS;
        ordinarius:
            *tempus = impar;
            redde c->irata ? SPORAE_IRATAE_QUIES : SPORAE_QUIES;
    }
}

/* pilei: cyclus casus semel, deinde in solo manent et decrescunt */
interior vacuum
_pileos_locare (
           HarenaPictura* p,
           StatuaLocatae* index,
    constans HarenaMores* mores,
                     f32  mundi)
{
    constans Bestia* b = &p->bestiae[PUGNA_SPORA];
                i32  k;

    per (k = ZEPHYRUM; k < PILEI; k++)
    {
        Pileus* pileus  = &p->pilei[k];
           f32  t       = mundi - pileus->natus;
           f32  scala   = mores->spora_altitudo / b->altitudo;
           f32  finis   = _cycli_duratio(b, SPORAE_MORS) - 0.001f;

        si (!pileus->adest)
        {
            perge;
        }
        si (t > PILEI_TEMPUS)
        {
            pileus->adest = FALSUM;
            perge;
        }
        si (t > PILEI_TEMPUS - 1.0f)
        {
            scala *= PILEI_TEMPUS - t;
        }
        t = t < 0.0f ? 0.0f : (t > finis ? finis : t);
        statua_positura(b->statua, b->cycli[SPORAE_MORS], t,
            pileus->matrices);
        _locare(index, t < 0.07f && mores->candor ? b->alba : b->statua,
            pileus->matrices, _locatio(pileus->x, 0.0f, pileus->z,
            pileus->ante_x, pileus->ante_z, scala, b->pes));
    }
}

interior vacuum
_creaturas_locare (
          HarenaPictura* p,
          StatuaLocatae* index,
         constans Pugna* pugna,
         constans Pugna* prior,
    constans PugnaMores* m,
   constans HarenaMores* mores,
                    f32  pars,
                    f32  mundi)
{
    i32 k;

    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
        constans PugnaCreatura* c       = &pugna->creaturae[k];
        constans PugnaCreatura* b       = &prior->creaturae[k];
               constans Bestia* bestia  = &p->bestiae[c->genus];
               constans Statua* statua  = bestia->statua;
                 LimacisCyclus  cyclus;
                           s32  verus;
                           f32  mixtio;
                           f32  pes = 0.0f;
                           f32  tempus;
                           f32  scala = c->scala;
                           f32  t;

        si (   !c->adest || c->aliena || (c->genus == PUGNA_SPORA
            && c->motus == PUGNA_MORITUR))
        {
            p->creaturae[k].id = ZEPHYRUM;
            perge;
        }
        si (!b->adest || b->id != c->id)
        {
            b = c;
        }
        t = b->motus == c->motus ? _tempus_inter(b->tempus, c->tempus,
            pars) : c->tempus;
        si (c->genus == PUGNA_SPORA)
        {
            SporaeCyclus sporae;

            scala   = c->scala / PUGNA_SPORAE_SCALA
                * mores->spora_altitudo / bestia->altitudo;
            sporae  = _sporae_cyclum(c, m, bestia, t, mundi, &tempus,
                &scala);
            verus   = bestia->cycli[sporae];
            mixtio  = sporae == SPORAE_DOLOR ? 0.03f : 0.08f;
            pes     = bestia->pes;
        }
        alioquin
        {
            _limacis_cyclum(c, m, t, mundi, &cyclus, &tempus, &scala);
            verus   = bestia->cycli[cyclus];
            mixtio  = cyclus == LIMACIS_DOLOR ? 0.02f : 0.09f;
        }
        /* rigens habitum quo deprehensa est tenet */
        si (c->tarditas < 1.0f || p->creaturae[k].id != c->id)
        {
            _posituram_ponere(&p->creaturae[k], bestia->statua, c->id,
                verus, tempus, mundi, mixtio);
        }
        commutatio (c->affectus)
        {
            casus PUGNA_AFFECTUS_FRIGET:
                statua = bestia->frigida;
                frange;
            casus PUGNA_AFFECTUS_RIGET:
                statua = bestia->rigida;
                frange;
            casus PUGNA_AFFECTUS_ARDET:
                statua = bestia->ardens;
                frange;
            casus PUGNA_AFFECTUS_STUPET:
                statua = bestia->stupens;
                frange;
            casus PUGNA_AFFECTUS_NULLUS:
            ordinarius:
                frange;
        }
        si (   mores->admonitio && c->tarditas < 1.0f
            && (c->motus == PUGNA_IRRUIT
            || (c->motus == PUGNA_ADMONET
                && (t > (c->genus == PUGNA_SPORA
                    ? m->spora_admonitio : m->limax_admonitio) * 0.6f
                    || (i32)(t * 20.0f) % II == I))))
        {
            statua = bestia->rubra;
        }
        si (mores->candor && c->candor > 0.0f)
        {
            statua = bestia->alba;
        }
        _locare(index, statua, p->creaturae[k].matrices, _locatio(
            _inter(b->x, c->x, pars), _inter(b->y, c->y, pars),
            _inter(b->z, c->z, pars), _inter(b->ante_x, c->ante_x,
            pars),
            _inter(b->ante_z, c->ante_z, pars), scala, pes));
    }
}

/* corda natant et gyrant; ante finem micant */
interior vacuum
_dona_locare (
    HarenaPictura* p,
    StatuaLocatae* index,
   constans Pugna* pugna,
              f32  mundi)
{
    i32 k;

    per (k = ZEPHYRUM; k < PUGNA_DONA; k++)
    {
        constans PugnaDonum* d = &pugna->dona[k];
                        f32  t = mundi * 2.2f + (f32)k;

        si (   !d->adest || (d->tempus < 2.0f
            && (i32)(d->tempus * 10.0f) % II == I))
        {
            perge;
        }
        _locare(index, p->cor.statua, p->cor.matrices, _locatio(d->x,
            d->y + 0.55f + 0.08f * (f32)sin((f64)(t * 1.7f)), d->z,
            (f32)sin((f64)t), (f32)cos((f64)t), 1.0f, 0.0f));
    }
}

/* Redde: quot vapores */
interior i32
_particulas_locare (
    HarenaPictura* p,
    StatuaLocatae* index)
{
    i32 numerus    = particulae_numerus(p->particulae);
    i32 vapores    = ZEPHYRUM;
    b32 sine_solo  = p->a_latere && p->oculus_lateralis.sine_solo;
    i32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
             ParticulaVisa  v;
        StereometriaMatrix  m;
                     Forma* forma;

        si (   !particulae_legere(p->particulae, k, &v)
            || v.mensura <= 0.001f)
        {
            perge;
        }
        si (v.genus == (s32)HARENA_FRUSTUM_PULVERIS)
        {
            si (vapores < VAPORES)
            {
                p->vapores[vapores].x       = v.x;
                p->vapores[vapores].y       = v.y;
                p->vapores[vapores].z       = v.z;
                p->vapores[vapores].radius  = v.mensura;
                p->vapores[vapores].candor  = 0.45f * (1.0f - v.aetas);
                vapores++;
            }
            perge;
        }
        forma  = &p->frusta[v.genus];
        m      = stereometria_multiplicare(stereometria_translatio(
            _v(v.x, v.y < 0.03f && !sine_solo ? 0.03f : v.y, v.z)),
            stereometria_rotatio_x(v.angulus * PI / 180.0f));
        m      = stereometria_multiplicare(m, stereometria_ex_trs(
            _v(0.0f, 0.0f, 0.0f), stereometria_quaternio_identitas(),
            _v(v.mensura, v.mensura, v.mensura)));
        _locare(index, forma->statua, forma->matrices, m);
    }
    redde vapores;
}

interior StatuaPictrixLux
_lux (vacuum)
{
    StatuaPictrixLux lux = statua_pictrix_lux_ordinaria();

    lux.sol[ZEPHYRUM]     = 2.7f;
    lux.sol[I]            = 2.35f;
    lux.sol[II]           = 1.85f;
    lux.caelum[ZEPHYRUM]  = 0.42f;
    lux.caelum[I]         = 0.55f;
    lux.caelum[II]        = 0.85f;
    lux.nebulae_densitas  = 0.0f;
    lux.marginum_umbra    = 0.4f;
    redde lux;
}

/* oculus ante planum z, paulo desuper; medium picturae @l est */
interior vacuum
_oculum_lateralem (
    constans HarenaOculusLateralis* l,
                               f32  qx,
                               f32  qy,
                      StatuaOculus* oculus,
                  StatuaPictrixLux* lux)
{
    f32 c = (f32)cos((f64)(l->gyrus * PI / 180.0f));
    f32 s = (f32)sin((f64)(l->gyrus * PI / 180.0f));
    i32 k;

    oculus->locus = _v(l->x + qx * c - l->distantia * s, l->y + qy
        + l->distantia * (f32)tan((f64)(l->inclinatio * PI / 180.0f)),
        l->z + qx * s + l->distantia * c);
    oculus->gyrus       = l->gyrus;
    oculus->inclinatio  = l->inclinatio;
    oculus->campus      = l->campus;
    /* frontes ad spectantem lucere debent */
    /* a tergo per longum ipsum: muri laterales nihil obumbrent */
    oculus->lux              = _v(-0.35f * c - 0.75f * s, 1.0f,
        0.75f * c);
    lux->umbrarum_distantia  = l->distantia * (2.0f + 2.0f * l
        ->tenebrae);
    si (l->tenebrae > 0.0f)
    {
        lux->nebulae_densitas  = TENEBRARUM_DENSITAS * l->tenebrae;
        lux->nebulae_casus     = 0.0f;
        per (k = ZEPHYRUM; k < III; k++)
        {
            lux->nebula[k] = TENEBRAE[k];
        }
    }
}

/* tremor dextrorsum et sursum */
interior vacuum
_oculum_liberum (
    constans HarenaOculusLiber* l,
                           f32  qx,
                           f32  qy,
                  StatuaOculus* oculus,
              StatuaPictrixLux* lux)
{
    i32 k;

    oculus->locus = _v(l->locus.x - qx * (f32)cos((f64)l->gyrus),
        l->locus.y + qy, l->locus.z + qx * (f32)sin((f64)l->gyrus));
    /* oculi gyrus: gradus, a -z */
    oculus->gyrus            = 180.0f - l->gyrus * 180.0f / PI;
    oculus->inclinatio       = l->inclinatio;
    oculus->campus           = l->campus;
    oculus->prope            = 0.15f;
    oculus->lux              = _v(-0.45f, 1.0f, 0.3f);
    lux->umbrarum_distantia  = l->umbrarum_distantia;
    lux->nebulae_densitas    = l->nebulae_densitas;
    lux->nebulae_casus       = 0.0f;
    per (k = ZEPHYRUM; k < III; k++)
    {
        lux->nebula[k]   = l->nebula[k];
        lux->zenith[k]   = l->nebula[k] * 0.35f;
        lux->horizon[k]  = l->nebula[k];
    }
}

b32
harena_picturae_punctum (
    constans HarenaPictura* pictura,
      constans HarenaMores* mores,
                       f32  dextrorsum,
                       f32  sursum,
                       f32  aspectus,
                       f32  y,
                       f32* x,
                       f32* z)
{
    StereometriaVector axis = statua_oculi_axis(OCULI_GYRUS,
        mores->oculi_inclinatio);
    StereometriaVector dextra;
    StereometriaVector radius;
                   f32 tangens = (f32)tan((f64)(mores->oculi_campus
                       * 0.5f * PI / 180.0f));
                   f32 distantia = mores->oculi_altitudo * 0.5f
                       / tangens;
                   f32 longitudo;
                   f32 u;
                   f32 w = sursum * tangens;

    si (pictura->a_latere || pictura->liberi > ZEPHYRUM)
    {
        redde FALSUM;
    }
    u = dextrorsum * tangens * aspectus;
    harena_directio_mundi(1.0f, 0.0f, &dextra.x, &dextra.z);
    dextra.y = 0.0f;
    /* sursum = dextra x axis */
    radius.x = axis.x + dextra.x * u - dextra.z * axis.y * w;
    radius.y = axis.y + (dextra.z * axis.x - dextra.x * axis.z) * w;
    radius.z = axis.z + dextra.z * u + dextra.x * axis.y * w;
    si (radius.y > -0.05f)
    {
        redde FALSUM;
    }
    longitudo  = (y - (0.6f - axis.y * distantia)) / radius.y;
    *x         = pictura->oculus_x - axis.x * distantia + radius.x
        * longitudo;
    *z         = pictura->oculus_z - axis.z * distantia + radius.z
        * longitudo;
    redde VERUM;
}

b32
harena_picturae_proiectum (
    constans HarenaPictura* pictura,
      constans HarenaMores* mores,
                       f32  x,
                       f32  y,
                       f32  z,
                       f32  aspectus,
                       f32* pars_x,
                       f32* pars_y)
{
    StereometriaVector axis = statua_oculi_axis(OCULI_GYRUS,
        mores->oculi_inclinatio);
    StereometriaVector dextra;
                   f32 tangens = (f32)tan((f64)(mores->oculi_campus
                       * 0.5f * PI / 180.0f));
                   f32 distantia = mores->oculi_altitudo * 0.5f
                       / tangens;
                   f32 ante;
                   f32 latus;
                   f32 sursum;

    si (pictura->a_latere || pictura->liberi > ZEPHYRUM)
    {
        redde FALSUM;
    }
    harena_directio_mundi(1.0f, 0.0f, &dextra.x, &dextra.z);
    x     -= pictura->oculus_x - axis.x * distantia;
    y     -= 0.6f - axis.y * distantia;
    z     -= pictura->oculus_z - axis.z * distantia;
    ante  = x * axis.x + y * axis.y + z * axis.z;
    si (ante < 0.5f)
    {
        redde FALSUM;
    }
    latus   = x * dextra.x + z * dextra.z;
    sursum  = -x * dextra.z * axis.y + y * (dextra.z * axis.x - dextra.x
        * axis.z) + z * dextra.x * axis.y;
    *pars_x = 0.5f + 0.5f * latus / (ante * tangens * aspectus);
    *pars_y = 0.5f - 0.5f * sursum / (ante * tangens);
    redde VERUM;
}

vacuum
harena_picturam_vestire (
    HarenaPictura* p)
{
    i32 k;

    per (k = ZEPHYRUM; k < PUGNA_ATHLETAE; k++)
    {
        si (!p->panni[k])
        {
            p->panni[k] = pannus_lusoris_creare(p->piscina);
        }
    }
}

vacuum
harena_picturam_exuere (
    HarenaPictura* p,
    StatuaPictrix* sp)
{
    i32 k;

    per (k = ZEPHYRUM; p && k < PUGNA_ATHLETAE; k++)
    {
        pannus_lusoris_destruere(p->panni[k], sp);
        p->panni[k] = NIHIL;
    }
}

b32
harena_pictura_pingere (
          HarenaPictura* p,
          StatuaLocatae* index,
          StatuaPictrix* sp,
         constans Pugna* pugna,
         constans Pugna* prior,
    constans PugnaMores* pugnae,
   constans HarenaMores* mores,
           constans i32* personae_index,
                    f32  pars,
                    i32  latitudo,
                    i32  altitudo)
{
          StatuaOculus oculus;
      StatuaPictrixLux lux;
    StereometriaVector axis = statua_oculi_axis(OCULI_GYRUS,
        mores->oculi_inclinatio);
                   f32 mundi = ((f32)pugna->passus - 1.0f + pars)
                       * PUGNA_DT;
                   f32 distantia = mores->oculi_altitudo * 0.5f
                       / (f32)tan((f64)(mores->oculi_campus * 0.5f * PI
                           / 180.0f));
                   f32 quassatio = p->quassatio * mores->quassatio;
                   f32 qx = quassatio * (f32)sin((f64)(mundi * 71.0f));
                   f32 qy = quassatio * (f32)sin((f64)(mundi * 93.0f)
                       + 1.0);
                   f32 medium_x;
                   f32 medium_z;

    statua_locatae_vacare(index);
    memcpy(p->electae, personae_index, magnitudo(p->electae));
    memset(p->arcus_athletarum, ZEPHYRUM,
        magnitudo(p->arcus_athletarum));
    si (p->locator)
    {
        p->locator(p->locatoris_datum, index, mundi);
    }
    alioquin
    {
        _locare(index, p->conclave.statua, p->conclave.matrices,
            stereometria_identitas());
    }
    si (!p->athletae_celantur)
    {
        _athletas_locare(p, index, sp, pugna, prior, pugnae, mores,
            personae_index, pars, mundi);
    }
    _creaturas_locare(p, index, pugna, prior, pugnae, mores, pars,
        mundi);
    _pileos_locare(p, index, mores, mundi);
    _dona_locare(p, index, pugna, mundi);
    lux          = _lux();
    lux.vaporum  = _particulas_locare(p, index);
    lux.vapores  = p->vapores;
    lux.tempus   = mundi;

    harena_directio_mundi(qx, 0.0f, &medium_x, &medium_z);
    medium_x += p->oculus_prior_x + (p->oculus_x
        - p->oculus_prior_x) * pars;
    medium_z += p->oculus_prior_z + (p->oculus_z
        - p->oculus_prior_z) * pars;
    memset(&oculus, ZEPHYRUM, magnitudo(oculus));
    oculus.locus = _v(medium_x - axis.x * distantia,
        0.6f + qy - axis.y * distantia, medium_z - axis.z * distantia);
    oculus.gyrus            = OCULI_GYRUS;
    oculus.inclinatio       = mores->oculi_inclinatio;
    oculus.campus           = mores->oculi_campus;
    oculus.prope            = 0.5f;
    oculus.illuminatum      = VERUM;
    oculus.lux              = _v(-0.55f, 1.0f, 0.15f);
    lux.umbrarum_distantia  = mores->oculi_altitudo * 1.6f + distantia;
    si (p->a_latere)
    {
        _oculum_lateralem(&p->oculus_lateralis, qx, qy, &oculus, &lux);
    }
    si (p->liberi > ZEPHYRUM)
    {
        _oculum_liberum(&p->oculi_liberi[ZEPHYRUM], qx, qy, &oculus,
            &lux);
    }
    p->oculus_pictus  = oculus;
    p->oculus_notus   = p->liberi <= I;
    fauces_lucem_ponere(&lux, p->fauces[ZEPHYRUM], p->fauces[I],
        p->fauces[II]);
    si (statua_locatae_parare(index, sp) != ZEPHYRUM)
    {
        redde FALSUM;
    }
    si (p->illuminator)
    {
        p->illuminator(p->illuminatoris_datum, index, mundi, &lux);
    }
    statua_locatae_sphaeras_supplere(index, sp);
    si (p->liberi > I)
    {
        altitudo /= II;
        si (!statua_locatae_scaenam_pingere(index, sp, &oculus,
            ZEPHYRUM,
                ZEPHYRUM, latitudo, altitudo, &lux, &p->numeri))
        {
            redde FALSUM;
        }
        _oculum_liberum(&p->oculi_liberi[I], qx, qy, &oculus, &lux);
        redde statua_locatae_scaenam_pingere(index, sp, &oculus,
            ZEPHYRUM, altitudo, latitudo, altitudo, &lux, &p->numeri);
    }
    redde statua_locatae_scaenam_pingere(index, sp, &oculus, ZEPHYRUM,
        ZEPHYRUM, latitudo, altitudo, &lux, &p->numeri);
}

constans StatuaPictrixNumeri*
harena_picturae_numeri (
    constans HarenaPictura* pictura)
{
    redde pictura ? &pictura->numeri : NIHIL;
}

constans StatuaOculus*
harena_picturae_oculus (
    constans HarenaPictura* pictura)
{
    redde pictura && pictura->oculus_notus ? &pictura->oculus_pictus
        : NIHIL;
}
