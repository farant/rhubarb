/* ambulator_pugna_pictura.c - vide ambulator_pugna_pictura.h */

#include "ambulator_pugna_pictura.h"
#include "particulae.h"
#include "plastica_motus.h"
#include "statua_mensura.h"
#include "statua_structor.h"
#include "stereometria.h"
#include <math.h>
#include <string.h>

/* particula oculo tam propinqua quadrum implet: intra PROPE nulla est,
 * ultra LONGE integra */
#define TENUITATIS_PROPE  1.2f
#define TENUITATIS_LONGE  3.6f

#define PI                 3.14159265f
/* longius uno gradu: locus novus, non motus - non interpolatur */
#define SALTUS_VISUS       2.0f
#define ARCUS_GRADUS       VII             /* formae per arcum */
#define ARCUS_ANTE         0.07f           /* secundae circa ictum */
#define ARCUS_POST         0.10f
#define ARCUS_ALTITUDO     0.95f
#define LATIOR             0.45f           /* tangens versionis */
#define PARTICULAE         DXII
#define MIXTIO             0.09f           /* secundae inter gestus */
#define MIXTIO_ICTUS       0.03f
#define FRUSTA             VIII            /* formae, sine vapore */
#define SURGENDI_INITIUM   2.0f            /* postquam iacuit */
/* persona sine cyclis: gradus versionis corporis */
#define VERSIO_ICTUS       55.0f
#define INCLINATIO_ICTUS   28.0f
#define INCLINATIO_LAESI   -18.0f
#define INCLINATIO_CASUS   -84.0f

/* cycli personae in pugna; titulus deinde vicarius (fragmentum) */
nomen enumeratio {
    CYCLUS_ICTUS_I = ZEPHYRUM,
    CYCLUS_ICTUS_II,
    CYCLUS_ICTUS_III,
    CYCLUS_FUGA,
    CYCLUS_PENDET,
    CYCLUS_CADIT,
    CYCLUS_IMPRESSIT,
    CYCLUS_LAESUS,
    CYCLUS_IACET,
    CYCLUS_SURGIT,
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

nomen AmbulatorFrustum FrustumGenus;

#define FRUSTUM_LIMACIS     AMBULATOR_FRUSTUM_LIMACIS
#define FRUSTUM_SCINTILLAE  AMBULATOR_FRUSTUM_SCINTILLAE
#define FRUSTUM_STELLAE     AMBULATOR_FRUSTUM_STELLAE
#define FRUSTUM_LAPIDIS     AMBULATOR_FRUSTUM_LAPIDIS
#define FRUSTUM_PULVERIS    AMBULATOR_FRUSTUM_PULVERIS

nomen structura {
        constans Statua* statua;
     StereometriaMatrix* matrices;
} Forma;

/* cyclus novus ex priore miscetur */
nomen structura {
                    i32  id;                /* cuius; 0: nullius */
                    s32  cyclus;
                    f32  tempus;
                    s32  prior;
                    f32  prioris_tempus;
                    f32  mutatus;           /* tempus mundi */
     StereometriaMatrix* matrices;
} Positura;

nomen structura {
         constans Statua* statua;           /* NIHIL: nulla */
         constans Statua* alba;
                     s32  cycli[CYCLI];
                     b32  proprius[CYCLI];  /* cyclus ipse, non
                                             * vicarius */
                     f32  ictus[III];       /* momenta in cyclis */
      StereometriaMatrix* matrices;         /* nunc pictae */
      StereometriaMatrix* ultimae;          /* quadri prioris */
      StereometriaMatrix* mixtae;           /* cum gestus mutatus est */
                     s32  gestus;           /* -1: mundus corpus movet */
                     f32  mutatus;
                     b32  picta;
} Persona;

structura AmbulatorPugnaPictura {
                Piscina* piscina;
                Piscina* piscina_personae;
                  Forma  arcus[III][ARCUS_GRADUS];
                  Forma  frusta[FRUSTA];
                  Forma  cor;
        constans Statua* limax;
        constans Statua* alba;
        constans Statua* rubra;
                    s32  cycli[LIMACIS_CYCLI];
               Positura  creaturae[PUGNA_CREATURAE];
                Persona  persona;
             Particulae* particulae;
                    f32  oculus[III];
                    f32  tenuitas;     /* 0: oculus nihil mutat */
            StatuaVapor  vapores[AMBULATOR_PUGNAE_VAPORES];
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

/* falcula arcus: a cauda tenui ad caput latum; frons +z, planum
 * iacens (ictus tertius: erectum) */
interior b32
_arcum_struere (
    AmbulatorPugnaPictura* p,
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

/* cor ex capsis parvis, medium in origine */
interior b32
_cor_struere (
    AmbulatorPugnaPictura* p)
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

interior b32
_frusta_struere (
    AmbulatorPugnaPictura* p)
{
    hic_manens constans f32 COLORES[FRUSTA][III] = {
        { 70.0f, 170.0f, 235.0f },
        { 255.0f, 214.0f, 110.0f },
        { 255.0f, 255.0f, 255.0f },
        { 118.0f, 124.0f, 112.0f },
        { 176.0f, 226.0f, 255.0f },
        { 255.0f, 128.0f, 32.0f },
        { 196.0f, 176.0f, 255.0f },
        { 122.0f, 196.0f, 84.0f }
    };
    i32 k;

    per (k = ZEPHYRUM; k < FRUSTA; k++)
    {
        StatuaStructor* s     = statua_structor_creare(p->piscina);
                   s32  color = statua_structor_materia(s,
                       COLORES[k][ZEPHYRUM], COLORES[k][I],
                       COLORES[k][II], FALSUM);

        si (k == FRUSTUM_LIMACIS || k == FRUSTUM_LAPIDIS)
        {
            statua_structor_gleba(s, color, _v(0.0f, 0.0f, 0.0f),
                _v(0.5f, 0.5f, 0.5f), 0.1f, I);
        }
        alioquin
        {
            statua_structor_capsa(s, color, _v(0.0f, -0.5f, 0.0f),
                _v(0.35f, 1.0f, 0.35f));
        }
        si (!_formam_finire(p->piscina, s, &p->frusta[k]))
        {
            redde FALSUM;
        }
        p->frusta[k].statua->materiae[color].emissiva
            = k != FRUSTUM_LIMACIS && k != FRUSTUM_LAPIDIS
            && k != AMBULATOR_FRUSTUM_FOLII;
    }
    redde VERUM;
}

interior b32
_limacem_parare (
    AmbulatorPugnaPictura* p,
                   chorda  textus)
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
    /* caeruleus plenior, ut albus et ruber ab eo distent */
    p->limax  = _tingere(p->piscina, figura.statua, 0.02f, 0.22f,
        0.62f, 0.6f, FALSUM);
    p->alba   = _tingere(p->piscina, figura.statua, 1.0f, 1.0f, 1.0f,
        1.0f, VERUM);
    p->rubra  = _tingere(p->piscina, figura.statua, 1.0f, 0.05f, 0.02f,
        0.92f, FALSUM);
    si (!p->limax || !p->alba || !p->rubra)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < LIMACIS_CYCLI; k++)
    {
        p->cycli[k] = statua_cyclum_invenire(figura.statua, TITULI[k],
            NIHIL);
    }
    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
        p->creaturae[k].matrices = _matrices(p->piscina, p->limax);
        si (!p->creaturae[k].matrices)
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

AmbulatorPugnaPictura*
ambulator_pugna_pictura_creare (
    Piscina* piscina,
     chorda  limax)
{
    AmbulatorPugnaPictura* p = (AmbulatorPugnaPictura*)
        piscina_allocare_ordinatum(piscina, magnitudo(*p), VIII);
                      i32 k;
                      i32 j;

    si (!p)
    {
        redde NIHIL;
    }
    memset(p, ZEPHYRUM, magnitudo(*p));
    p->piscina           = piscina;
    p->piscina_personae  = piscina_generare_dynamicum(
        "ambulator_pugna_persona", 65536);
    p->particulae        = particulae_creare(piscina, PARTICULAE, XI);
    si (   !p->piscina_personae || !p->particulae
        || !_limacem_parare(p, limax) || !_cor_struere(p)
        || !_frusta_struere(p))
    {
        ambulator_pugna_pictura_destruere(p);
        redde NIHIL;
    }
    per (k = ZEPHYRUM; k < III; k++)
    {
        per (j = ZEPHYRUM; j < ARCUS_GRADUS; j++)
        {
            si (!_arcum_struere(p, k, j))
            {
                ambulator_pugna_pictura_destruere(p);
                redde NIHIL;
            }
        }
    }
    redde p;
}

vacuum
ambulator_pugna_pictura_destruere (
    AmbulatorPugnaPictura* p)
{
    si (p && p->piscina_personae)
    {
        piscina_destruere(p->piscina_personae);
        p->piscina_personae  = NIHIL;
        p->persona.statua    = NIHIL;
    }
}

vacuum
ambulator_pugna_pictura_personam_ponere (
      AmbulatorPugnaPictura* p,
            constans Statua* statua,
    constans StatuaMomentum* momenta,
                        i32  momentorum)
{
    hic_manens constans character* constans TITULI[CYCLI][II] = {
        { "attack_1", "idle" }, { "attack_2", "idle" },
        { "attack_3", "idle" }, { "dash", "run" },
        { "stomp_windup", "fall" }, { "stomp_drop", "fall" },
        { "stomp_hit", "land" }, { "hurt", "idle" },
        { "down", "idle" }, { "get_up", "idle" }
    };
    Persona* q = &p->persona;
        i32  k;
        i32  j;

    memset(q, ZEPHYRUM, magnitudo(*q));
    piscina_vacare(p->piscina_personae);
    q->gestus   = -I;
    q->mutatus  = -1000.0f;    /* nihil miscendum */
    si (!statua)
    {
        redde;
    }
    q->alba      = _tingere(p->piscina_personae, statua, 1.0f, 1.0f,
        1.0f, 1.0f, VERUM);
    q->matrices  = _matrices(p->piscina_personae, statua);
    q->ultimae   = _matrices(p->piscina_personae, statua);
    q->mixtae    = _matrices(p->piscina_personae, statua);
    si (!q->alba || !q->matrices || !q->ultimae || !q->mixtae)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < CYCLI; k++)
    {
        q->cycli[k]     = statua_cyclum_invenire(statua,
            TITULI[k][ZEPHYRUM], NIHIL);
        q->proprius[k]  = q->cycli[k] >= ZEPHYRUM;
        si (!q->proprius[k])
        {
            q->cycli[k] = statua_cyclum_invenire(statua, TITULI[k][I],
                NIHIL);
        }
        si (q->cycli[k] < ZEPHYRUM)
        {
            q->cycli[k] = statua_cyclum_invenire(statua, "idle", NIHIL);
        }
    }
    per (k = ZEPHYRUM; k < III; k++)
    {
        s32 c = q->cycli[k];

        q->ictus[k] = c >= ZEPHYRUM ? statua->cycli[c].duratio * 0.4f
            : 0.0f;
        per (j = ZEPHYRUM; j < momentorum; j++)
        {
            si (   (s32)momenta[j].cyclus == c
                && chorda_aequalis_literis(momenta[j].titulus, "ictus"))
            {
                q->ictus[k] = momenta[j].tempus;
            }
        }
    }
    q->statua = statua;
}


/* ==================================================
 * Ornatus per gradus
 * ================================================== */

interior vacuum
_spargere (
    AmbulatorPugnaPictura* p,
             FrustumGenus  genus,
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
        casus FRUSTUM_LIMACIS:
            r.directio[ZEPHYRUM]  = e->ante_x;
            r.directio[I]         = 1.0f;
            r.directio[II]        = e->ante_z;
            r.dispersio           = 0.9f;
            r.gravitas            = 16.0f;
            y                    += 0.2f;
            frange;
        casus FRUSTUM_LAPIDIS:
            r.directio[I]         = 1.0f;
            r.dispersio           = 1.4f;
            r.gravitas            = 16.0f;
            frange;
        casus AMBULATOR_FRUSTUM_GLACIEI:
        casus AMBULATOR_FRUSTUM_FOLII:
            r.directio[I]         = 1.0f;
            r.dispersio           = 1.3f;
            r.gravitas            = 9.0f;
            r.resistentia         = 1.0f;
            frange;
        casus AMBULATOR_FRUSTUM_FLAMMAE:
            r.directio[I]         = 1.0f;
            r.dispersio           = 1.1f;
            r.gravitas            = -3.0f;
            r.resistentia         = 3.0f;
            frange;
        casus AMBULATOR_FRUSTUM_FULGORIS:
        casus FRUSTUM_SCINTILLAE:
        casus FRUSTUM_STELLAE:
            r.directio[ZEPHYRUM]  = e->ante_x;
            r.directio[I]         = 0.5f;
            r.directio[II]        = e->ante_z;
            r.dispersio           = 1.2f;
            r.gravitas            = 4.0f;
            r.resistentia         = 4.0f;
            frange;
        casus FRUSTUM_PULVERIS:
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
ambulator_pugna_picturam_spargere (
    AmbulatorPugnaPictura* p,
         AmbulatorFrustum  genus,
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

interior vacuum
_eventum_ornare (
    AmbulatorPugnaPictura* p,
    constans PugnaEventus* e)
{
    b32 gravis = e->vis > 1.5f;

    commutatio (e->genus)
    {
        casus PUGNA_EVENTUS_PERCUTIT:
            _spargere(p, FRUSTUM_SCINTILLAE, e, gravis ? XIV : VII,
                9.0f, 0.22f, 0.28f);
            _spargere(p, FRUSTUM_LIMACIS, e, gravis ? X : V, 6.0f,
                0.16f, 0.5f);
            frange;
        casus PUGNA_EVENTUS_PARTITUR:
            _spargere(p, FRUSTUM_LIMACIS, e, XVIII, 7.0f, 0.22f, 0.7f);
            _spargere(p, FRUSTUM_STELLAE, e, VI, 8.0f, 0.25f, 0.3f);
            frange;
        casus PUGNA_EVENTUS_MORITUR:
            _spargere(p, FRUSTUM_LIMACIS, e, XVI, 7.0f, 0.2f, 0.7f);
            _spargere(p, FRUSTUM_PULVERIS, e, VIII, 2.5f, 0.35f, 0.5f);
            frange;
        casus PUGNA_EVENTUS_SANAT:
            _spargere(p, FRUSTUM_STELLAE, e, VIII, 4.0f, 0.18f, 0.5f);
            frange;
        casus PUGNA_EVENTUS_FUGIT:
            _spargere(p, FRUSTUM_PULVERIS, e, VIII, 3.0f, 0.32f, 0.4f);
            frange;
        casus PUGNA_EVENTUS_IMPRIMIT:
            _spargere(p, FRUSTUM_PULVERIS, e, XXII, 8.0f, 0.5f, 0.6f);
            frange;
        casus PUGNA_EVENTUS_LAEDITUR:
            _spargere(p, FRUSTUM_STELLAE, e, X, 8.0f, 0.25f, 0.3f);
            frange;
        ordinarius:
            frange;
    }
}

vacuum
ambulator_pugna_picturam_gradui (
    AmbulatorPugnaPictura* p,
           constans Pugna* pugna)
{
    constans PugnaAthleta* a = &pugna->athletae[ZEPHYRUM];
                      i32  j;

    per (j = ZEPHYRUM; j < pugna->eventuum; j++)
    {
        _eventum_ornare(p, &pugna->eventus[j]);
    }
    /* vestigium fugae */
    si (a->actus == PUGNA_FUGIT && pugna->passus % III == ZEPHYRUM)
    {
        PugnaEventus e;

        memset(&e, ZEPHYRUM, magnitudo(e));
        e.x = a->x;
        e.y = a->y + 0.3f;
        e.z = a->z;
        _spargere(p, FRUSTUM_PULVERIS, &e, II, 0.6f, 0.3f, 0.3f);
    }
    particulae_gradi(p->particulae, PUGNA_DT, NIHIL, NIHIL, NIHIL);
}


/* quid eventus gigantis spargat: lapides, pulvis */
hic_manens constans structura {
    GigasEventusGenus genus;
                  f32 supra;         /* lapides supra locum */
                  i32 lapides;
                  f32 lapidum_celeritas;
                  f32 lapidum_mensura;
                  i32 pulvis;
                  f32 pulveris_celeritas;
                  f32 pulveris_mensura;
} GIGANTIS[] = {
    { GIGAS_EVENTUS_SURGIT,    1.2f, XVIII, 5.0f, 0.25f, XVI, 4.0f,
      0.7f },
    { GIGAS_EVENTUS_RUGIT,     0.0f, ZEPHYRUM, 0.0f, 0.0f, XX, 9.0f,
      0.6f },
    { GIGAS_EVENTUS_PASSUS,    0.0f, ZEPHYRUM, 0.0f, 0.0f, VI, 3.0f,
      0.45f },
    { GIGAS_EVENTUS_FRANGITUR, 0.3f, XXII, 9.0f, 0.36f, XVI, 6.0f,
      0.6f },
    { GIGAS_EVENTUS_QUATIT,    0.2f, XVIII, 8.0f, 0.3f, XXII, 8.0f,
      0.8f },
    { GIGAS_EVENTUS_VERRIT,    0.0f, ZEPHYRUM, 0.0f, 0.0f, XIV, 8.0f,
      0.55f },
    { GIGAS_EVENTUS_TITUBAT,   2.0f, XVI, 7.0f, 0.3f, ZEPHYRUM, 0.0f,
      0.0f },
    { GIGAS_EVENTUS_GENUA,     0.0f, ZEPHYRUM, 0.0f, 0.0f, XVI, 6.0f,
      0.7f },
    { GIGAS_EVENTUS_CADIT,     0.8f, XXX, 9.0f, 0.36f, XXX, 9.0f,
      1.0f }
};

interior i32
_multiplicare (
    i32 numerus,
    f32 moles)
{
    redde (i32)((f32)numerus * moles + 0.5f);
}

vacuum
ambulator_pugna_picturam_gigantis (
    AmbulatorPugnaPictura* p,
           constans Gigas* g,
                      f32  moles)
{
    /* maioris frusta longius et maiora volant */
    f32 impetus = (f32)sqrt((f64)moles);
    i32 k;
    i32 j;

    per (k = ZEPHYRUM; k < g->eventuum; k++)
    {
        PugnaEventus e;

        memset(&e, ZEPHYRUM, magnitudo(e));
        e.x = g->eventus[k].x;
        e.z = g->eventus[k].z;
        per (j = ZEPHYRUM; j < (i32)(magnitudo(GIGANTIS)
            / magnitudo(GIGANTIS[ZEPHYRUM])); j++)
        {
            si (GIGANTIS[j].genus != g->eventus[k].genus)
            {
                perge;
            }
            e.y = g->eventus[k].y + GIGANTIS[j].supra * moles;
            _spargere(p, FRUSTUM_LAPIDIS, &e, _multiplicare(
                GIGANTIS[j].lapides, moles),
                GIGANTIS[j].lapidum_celeritas * impetus,
                GIGANTIS[j].lapidum_mensura * impetus, 0.9f * impetus);
            e.y = g->eventus[k].y;
            _spargere(p, FRUSTUM_PULVERIS, &e, _multiplicare(
                GIGANTIS[j].pulvis, moles),
                GIGANTIS[j].pulveris_celeritas * impetus,
                GIGANTIS[j].pulveris_mensura * impetus,
                0.8f * impetus);
        }
    }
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
    pondus     = (mundi - p->mutatus) / mixtio;
    si (pondus >= 1.0f || pondus < 0.0f)
    {
        statua_positura(statua, cyclus, tempus, p->matrices);
        redde;
    }
    statua_positura_mixta(statua, p->prior, p->prioris_tempus, cyclus,
        tempus, pondus, p->matrices);
}

interior vacuum
_creaturas_locare (
    AmbulatorPugnaPictura* p,
            StatuaLocatae* index,
           constans Pugna* pugna,
           constans Pugna* prior,
      constans PugnaMores* m,
                      f32  pars,
                      f32  mundi)
{
    i32 k;

    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
        constans PugnaCreatura* c       = &pugna->creaturae[k];
        constans PugnaCreatura* b       = &prior->creaturae[k];
               constans Statua* statua  = p->limax;
                 LimacisCyclus  cyclus;
                           f32  tempus;
                           f32  scala   = c->scala;
                           f32  t;

        si (!c->adest || c->aliena)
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
        _limacis_cyclum(c, m, t, mundi, &cyclus, &tempus, &scala);
        _posituram_ponere(&p->creaturae[k], statua, c->id,
            p->cycli[cyclus], tempus, mundi,
            cyclus == LIMACIS_DOLOR ? 0.02f : 0.09f);
        si (   c->motus == PUGNA_IRRUIT
            || (c->motus == PUGNA_ADMONET
                && (t > m->limax_admonitio * 0.6f
                    || (i32)(t * 20.0f) % II == I)))
        {
            statua = p->rubra;
        }
        si (c->candor > 0.0f)
        {
            statua = p->alba;
        }
        _locare(index, statua, p->creaturae[k].matrices, _locatio(
            _inter(b->x, c->x, pars), _inter(b->y, c->y, pars),
            _inter(b->z, c->z, pars),
            _inter(b->ante_x, c->ante_x, pars),
            _inter(b->ante_z, c->ante_z, pars), scala, 0.0f));
    }
}

/* corda natant et gyrant; ante finem micant */
interior vacuum
_dona_locare (
    AmbulatorPugnaPictura* p,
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
/* pars mensurae quae prope oculum manet, 0 .. 1 */
interior f32
_ab_oculo (
      constans AmbulatorPugnaPictura* p,
              constans ParticulaVisa* v)
{
    f32 x = v->x - p->oculus[ZEPHYRUM];
    f32 y = v->y - p->oculus[I];
    f32 z = v->z - p->oculus[II];
    f32 pars;

    si (!(p->tenuitas > 0.0f))
    {
        redde 1.0f;
    }
    pars = ((f32)sqrt((f64)(x * x + y * y + z * z)) - TENUITATIS_PROPE)
        / (TENUITATIS_LONGE - TENUITATIS_PROPE);
    pars = pars < 0.0f ? 0.0f : (pars > 1.0f ? 1.0f : pars);
    redde 1.0f - p->tenuitas * (1.0f - pars);
}

interior i32
_particulas_locare (
    AmbulatorPugnaPictura* p,
            StatuaLocatae* index)
{
    i32 numerus = particulae_numerus(p->particulae);
    i32 vapores = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
             ParticulaVisa  v;
        StereometriaMatrix  m;
                     Forma* forma;
                       f32  pars;

        si (   !particulae_legere(p->particulae, k, &v)
            || v.mensura <= 0.001f)
        {
            perge;
        }
        pars = _ab_oculo(p, &v);
        si (pars <= 0.01f)
        {
            perge;
        }
        si (v.genus == (s32)FRUSTUM_PULVERIS)
        {
            si (vapores < AMBULATOR_PUGNAE_VAPORES)
            {
                p->vapores[vapores].x       = v.x;
                p->vapores[vapores].y       = v.y;
                p->vapores[vapores].z       = v.z;
                p->vapores[vapores].radius  = v.mensura;
                p->vapores[vapores].candor  = 0.45f * (1.0f - v.aetas)
                    * pars;
                vapores++;
            }
            perge;
        }
        forma  = &p->frusta[v.genus];
        m      = stereometria_multiplicare(stereometria_translatio(
            _v(v.x, v.y, v.z)),
            stereometria_rotatio_x(v.angulus * PI / 180.0f));
        m      = stereometria_multiplicare(m, stereometria_ex_trs(
            _v(0.0f, 0.0f, 0.0f), stereometria_quaternio_identitas(),
            _v(v.mensura * pars, v.mensura * pars, v.mensura * pars)));
        _locare(index, forma->statua, forma->matrices, m);
    }
    redde vapores;
}

interior f32
_athletae_tempus (
    constans PugnaAthleta* a,
    constans PugnaAthleta* b,
                      f32  pars)
{
    redde a->actus == b->actus ? _tempus_inter(b->tempus, a->tempus,
        pars) : a->tempus;
}

interior vacuum
_arcum_locare (
    AmbulatorPugnaPictura* p,
            StatuaLocatae* index,
           constans Pugna* pugna,
           constans Pugna* prior,
      constans PugnaMores* m,
                      f32  pars)
{
    constans PugnaAthleta* a = &pugna->athletae[ZEPHYRUM];
    constans PugnaAthleta* b = &prior->athletae[ZEPHYRUM];
                      f32  u;
                      i32  gradus;
                      i32  k;

    si (a->actus != PUGNA_FERIT)
    {
        redde;
    }
    u = (_athletae_tempus(a, b, pars) - m->ictus[a->ictus].tempus
        + ARCUS_ANTE) / (ARCUS_ANTE + ARCUS_POST);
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
            p->arcus[a->ictus][gradus].matrices, _locatio(
            _inter(b->x, a->x, pars),
            _inter(b->y, a->y, pars) + ARCUS_ALTITUDO,
            _inter(b->z, a->z, pars), a->ante_x + a->ante_z * v,
            a->ante_z - a->ante_x * v,
            (m->ictus[a->ictus].distantia + a->ictus_longior) / 1.9f,
            0.0f));
    }
}

vacuum
ambulator_pugna_picturam_tenuare (
    AmbulatorPugnaPictura* p,
                      f32  x,
                      f32  y,
                      f32  z,
                      f32  vis)
{
    p->oculus[ZEPHYRUM]  = x;
    p->oculus[I]         = y;
    p->oculus[II]        = z;
    p->tenuitas          = vis;
}

i32
ambulator_pugna_pictura_locare (
    AmbulatorPugnaPictura* p,
            StatuaLocatae* index,
           constans Pugna* pugna,
           constans Pugna* prior,
      constans PugnaMores* mores,
                      f32  pars)
{
    f32 mundi = ((f32)pugna->passus - 1.0f + pars) * PUGNA_DT;

    _creaturas_locare(p, index, pugna, prior, mores, pars, mundi);
    _dona_locare(p, index, pugna, mundi);
    _arcum_locare(p, index, pugna, prior, mores, pars);
    redde _particulas_locare(p, index);
}

constans StatuaVapor*
ambulator_pugna_pictura_vapores (
    constans AmbulatorPugnaPictura* p)
{
    redde p->vapores;
}


/* ==================================================
 * Persona
 * ================================================== */

/* cyclus et tempus eius ex actu; @versio, @inclinatio: gradus
 * corporis totius cui cyclus proprius deest */
interior PersonaeCyclus
_gestum_legere (
          constans Persona* q,
     constans PugnaAthleta* a,
       constans PugnaMores* m,
                       f32  t,
                       f32* tempus,
                       f32* versio,
                       f32* inclinatio)
{
    constans PugnaMosIctus* i = &m->ictus[a->ictus];
            PersonaeCyclus  c = CYCLUS_IACET;
                       f32  d;

    commutatio (a->actus)
    {
        casus PUGNA_FERIT:
            c = (PersonaeCyclus)((i32)CYCLUS_ICTUS_I + a->ictus);
            d = _duratio(q->statua, q->cycli[c]);
            si (q->proprius[c])
            {
                *tempus = t < i->tempus
                    ? _aptare(t, 0.0f, i->tempus, 0.0f,
                        q->ictus[a->ictus])
                    : _aptare(t, i->tempus, i->finis,
                        q->ictus[a->ictus], d);
                redde c;
            }
            *tempus = 0.0f;
            d       = t < i->tempus
                ? _aptare(t, 0.0f, i->tempus, 0.0f, 1.0f)
                : 1.0f;
            /* paratur contra, per ictum transit, redit */
            d = d < 0.5f ? -d * 2.0f : (d - 0.5f) * 4.0f - 1.0f;
            si (t > i->tempus)
            {
                d = _aptare(t, i->tempus, i->finis, 1.0f, 0.0f);
            }
            si (a->ictus == II)
            {
                *inclinatio = d * INCLINATIO_ICTUS;
            }
            alioquin
            {
                *versio = d * VERSIO_ICTUS
                    * (a->ictus == I ? -1.0f : 1.0f);
            }
            redde c;
        casus PUGNA_FUGIT:
            c        = CYCLUS_FUGA;
            *tempus  = _aptare(t, 0.0f, m->fuga_tempus, 0.0f,
                _duratio(q->statua, q->cycli[c]));
            redde c;
        casus PUGNA_PENDET:
            c        = CYCLUS_PENDET;
            *tempus  = _aptare(t, 0.0f, m->impressio_mora, 0.0f,
                _duratio(q->statua, q->cycli[c]));
            redde c;
        casus PUGNA_CADIT:
            *tempus = t;
            redde CYCLUS_CADIT;
        casus PUGNA_IMPRESSIT:
            c        = CYCLUS_IMPRESSIT;
            *tempus  = _aptare(t, 0.0f, m->impressio_quies, 0.0f,
                _duratio(q->statua, q->cycli[c]));
            redde c;
        casus PUGNA_LAESUS:
            c        = CYCLUS_LAESUS;
            *tempus  = _aptare(t, 0.0f, m->laesus_tempus, 0.0f,
                _duratio(q->statua, q->cycli[c]));
            si (!q->proprius[c])
            {
                *tempus      = 0.0f;
                *inclinatio  = INCLINATIO_LAESI
                    * _aptare(t, 0.0f, m->laesus_tempus, 1.0f, 0.0f);
            }
            redde c;
        casus PUGNA_IACET:
        casus PUGNA_LIBER:
        ordinarius:
            frange;
    }
    si (t >= SURGENDI_INITIUM)
    {
        c = CYCLUS_SURGIT;
        t -= SURGENDI_INITIUM;
    }
    d        = _duratio(q->statua, q->cycli[c]);
    *tempus  = t < d ? t : d;
    si (!q->proprius[c])
    {
        *tempus      = 0.0f;
        *inclinatio  = INCLINATIO_CASUS * (c == CYCLUS_SURGIT
            ? _aptare(t, 0.0f, 0.7f, 1.0f, 0.0f)
            : _aptare(t, 0.0f, 0.45f, 0.0f, 1.0f));
    }
    redde c;
}

/* corpus totum circa pedes vertere */
interior vacuum
_corpus_inclinare (
             StatuaLocata* l,
    constans PugnaAthleta* a,
                      f32  x,
                      f32  y,
                      f32  z,
                      f32  versio,
                      f32  inclinatio)
{
    StereometriaMatrix ad = _locatio(x, y, z, a->ante_x, a->ante_z,
        1.0f, 0.0f);
    StereometriaMatrix ab = stereometria_multiplicare(
        stereometria_rotatio_y(-(f32)atan2((f64)a->ante_x,
            (f64)a->ante_z)),
        stereometria_translatio(_v(-x, -y, -z)));
    StereometriaMatrix r = stereometria_multiplicare(
        stereometria_rotatio_y(versio * PI / 180.0f),
        stereometria_rotatio_x(inclinatio * PI / 180.0f));

    l->locatio = stereometria_multiplicare(ad,
        stereometria_multiplicare(
        r, stereometria_multiplicare(ab, l->locatio)));
}

b32
ambulator_pugna_pictura_personam (
    AmbulatorPugnaPictura* p,
           constans Pugna* pugna,
           constans Pugna* prior,
      constans PugnaMores* mores,
                      f32  pars,
             StatuaLocata* locata)
{
                  Persona* q = &p->persona;
    constans PugnaAthleta* a = &pugna->athletae[ZEPHYRUM];
    constans PugnaAthleta* b = &prior->athletae[ZEPHYRUM];
                      f32  mundi = ((f32)pugna->passus - 1.0f + pars)
                          * PUGNA_DT;
                      b32 tenet       = a->actus != PUGNA_LIBER;
                      s32 gestus      = -I;
                      f32 versio      = 0.0f;
                      f32 inclinatio  = 0.0f;
                      f32 tempus      = 0.0f;
                      f32 pondus;
           memoriae_index octeti;

    si (!q->statua || locata->statua != q->statua)
    {
        redde VERUM;
    }
    octeti = (memoriae_index)q->statua->nodorum
        * magnitudo(StereometriaMatrix);
    si (tenet)
    {
        gestus = (s32)_gestum_legere(q, a, mores, _athletae_tempus(a, b,
            pars), &tempus, &versio, &inclinatio);
        statua_positura(q->statua, q->cycli[gestus], tempus,
            q->matrices);
    }
    alioquin
    {
        memcpy(q->matrices, locata->matrices, octeti);
    }
    si (gestus != q->gestus)
    {
        q->gestus   = gestus;
        q->mutatus  = q->picta ? mundi : mundi - 1.0f;
        memcpy(q->mixtae, q->ultimae, octeti);
    }
    pondus = (mundi - q->mutatus) / (a->actus == PUGNA_FERIT
        ? MIXTIO_ICTUS : MIXTIO);
    si (pondus >= 0.0f && pondus < 1.0f)
    {
        i32 n;
        i32 k;

        /* gestus breviter miscentur: lineae satis sunt */
        per (n = ZEPHYRUM; n < q->statua->nodorum; n++)
        {
            per (k = ZEPHYRUM; k < XVI; k++)
            {
                q->matrices[n].e[k] = q->mixtae[n].e[k]
                    + (q->matrices[n].e[k] - q->mixtae[n].e[k])
                        * pondus;
            }
        }
    }
    memcpy(q->ultimae, q->matrices, octeti);
    q->picta = VERUM;
    si (tenet || pondus < 1.0f)
    {
        locata->matrices = q->matrices;
        locata->sphaerae = NIHIL;
    }
    si (versio != 0.0f || inclinatio != 0.0f)
    {
        _corpus_inclinare(locata, a, _inter(b->x, a->x, pars),
            _inter(b->y, a->y, pars), _inter(b->z, a->z, pars), versio,
            inclinatio);
    }
    si (   a->actus == PUGNA_LAESUS && (a->gelu > 0.0f
        || a->tempus < 0.05f))
    {
        locata->statua = q->alba;
    }
    /* tutus post vulnus: micat (II gradus: scandens aut natans) */
    redde !(a->tutum > III * PUGNA_DT && a->actus != PUGNA_LAESUS
        && a->actus != PUGNA_IACET && pugna->passus % VIII < III);
}


/* ==================================================
 * Corda super picturam
 * ================================================== */

#define CORDIS_LATUS     VII
#define CORDIS_ALTITUDO  VI
#define CORDIS_PIXELUM   III
#define CORDIS_SPATIUM   VI
/* pixela tabulae: a, b, g, r */
#define COR_LIMBUS       0xFF181014
#define COR_PLENUM       0xFF3E30E0
#define COR_VACUUM       0xFF5C5058

interior vacuum
_cor_pingere (
    Mandata* md,
        s32  x,
        s32  y,
        i32  color)
{
    /* ordines: initium et finis partium plenarum */
    hic_manens constans character* constans FORMA[CORDIS_ALTITUDO] = {
        ".##.##.", "#######", "#######", ".#####.", "..###..",
        "...#..."
    };
    s32 j;
    s32 k;
    s32 a;

    per (j = ZEPHYRUM; j < CORDIS_ALTITUDO; j++)
    {
        per (k = ZEPHYRUM; k < CORDIS_LATUS; k = a + I)
        {
            ColorMandati c;
                   Fines f;

            per (a = k; a < CORDIS_LATUS && FORMA[j][a] == '#'; a++)
            {
            }
            si (a == k)
            {
                perge;
            }
            f.x         = x + k * CORDIS_PIXELUM;
            f.y         = y + j * CORDIS_PIXELUM;
            f.latitudo  = (a - k) * CORDIS_PIXELUM;
            f.altitudo  = CORDIS_PIXELUM;
            c.genus     = COLOR_MANDATI_RGBA;
            c.valor     = color;
            mandata_rectangulum(md, f, c, VERUM);
        }
    }
}

vacuum
ambulator_pugna_corda_pingere (
    Mandata* md,
        s32  x,
        s32  y,
        s32  plena,
        s32  summa)
{
    s32 k;

    per (k = ZEPHYRUM; k < summa; k++)
    {
        s32 locus = x + k * (CORDIS_LATUS * CORDIS_PIXELUM
            + CORDIS_SPATIUM);

        _cor_pingere(md, locus + II, y + II, COR_LIMBUS);
        _cor_pingere(md, locus, y, k < plena
            ? COR_PLENUM : COR_VACUUM);
    }
}


/* ==================================================
 * Vita gigantis
 * ================================================== */

#define LINEAE_ALTITUDO  X
#define GIGAS_VIVUS      0xFF3C46D2
#define GIGAS_FESSUS     0xFF64DCFF
#define GIGAS_NOTA       0xFFE0F0F0

interior vacuum
_partem_pingere (
    Mandata* md,
        s32  x,
        s32  y,
        s32  latitudo,
        s32  altitudo,
        i32  color)
{
    ColorMandati c;
           Fines f;

    si (latitudo <= ZEPHYRUM)
    {
        redde;
    }
    f.x         = x;
    f.y         = y;
    f.latitudo  = latitudo;
    f.altitudo  = altitudo;
    c.genus     = COLOR_MANDATI_RGBA;
    c.valor     = color;
    mandata_rectangulum(md, f, c, VERUM);
}

vacuum
ambulator_pugna_gigantem_pingere (
    Mandata* md,
        s32  x,
        s32  y,
        s32  latitudo,
        f32  pars,
        f32  gradus_ii,
        f32  gradus_iii,
        b32  apertus)
{
    f32 l = (f32)latitudo;

    pars = pars < 0.0f ? 0.0f : (pars > 1.0f ? 1.0f : pars);
    _partem_pingere(md, x - II, y - II, latitudo + IV,
        LINEAE_ALTITUDO + IV, COR_LIMBUS);
    _partem_pingere(md, x, y, latitudo, LINEAE_ALTITUDO, COR_VACUUM);
    _partem_pingere(md, x, y, (s32)(pars * l), LINEAE_ALTITUDO,
        apertus ? GIGAS_FESSUS : GIGAS_VIVUS);
    _partem_pingere(md, x + (s32)(gradus_ii * l), y, II,
        LINEAE_ALTITUDO, GIGAS_NOTA);
    _partem_pingere(md, x + (s32)(gradus_iii * l), y, II,
        LINEAE_ALTITUDO, GIGAS_NOTA);
}
