/* lapis_scaena.c - vide lapis_scaena.h */

#include "lapis_scaena.h"
#include "chorda.h"
#include "ductus.h"
#include "lapis_natura.h"
#include "scalprum.h"
#include <math.h>
#include <string.h>

#define PI             3.14159265f
#define PARTICULARUM   CD
#define HALONIS_LATUS  LXIV


/* ==================================================
 * Soni
 * ================================================== */

hic_manens constans structura {
    constans character* titulus;
      SonitusParametra  p;
} SONITUS[LAPIDIS_SONI] = {
    { "lapis_tergit", { 4.0f, 0.03f, 0.03f, 0.0f, 0.13f, 2100.0f, -1.0f,
        0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.5f, 0.0f, 3400.0f, 700.0f, 0.0f,
        0.0f, 0.42f, 0.25f } },
    { "lapis_nudus", { 3.0f, 0.06f, 0.20f, 0.0f, 0.90f, 392.0f, 0.0f,
        0.0f, 0.15f, 5.0f, 1.5f, 0.12f, 0.5f, 0.0f, 5000.0f, 90.0f,
        0.0f, 0.0f, 0.34f, 0.0f } },
    { "lapis_coepit", { 4.0f, 0.001f, 0.01f, 0.6f, 0.06f, 1250.0f,
        -6.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.5f, 0.0f, 3600.0f,
        240.0f, 0.0f, 0.0f, 0.60f, 0.08f } },
    { "lapis_incidit", { 4.0f, 0.004f, 0.03f, 0.1f, 0.06f, 900.0f, 0.0f,
        0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.5f, 0.0f, 2600.0f, 420.0f, 0.0f,
        0.0f, 0.46f, 0.30f } },
    { "lapis_longe", { 3.0f, 0.003f, 0.03f, 0.3f, 0.12f, 311.0f, 0.0f,
        0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.5f, 0.0f, 2400.0f, 60.0f, 0.0f,
        0.0f, 0.40f, 0.0f } },
    /* mollis, sine opprobrio: duo gradus deorsum */
    { "lapis_erravit", { 3.0f, 0.01f, 0.10f, 0.0f, 0.26f, 349.0f, 0.0f,
        0.0f, 0.0f, 0.0f, 0.841f, 0.10f, 0.5f, 0.0f, 1900.0f, 60.0f,
        0.0f, 0.0f, 0.36f, 0.0f } },
    { "lapis_colligit", { 3.0f, 0.003f, 0.05f, 0.2f, 0.40f, 1046.0f,
        0.0f, 0.0f, 0.0f, 0.0f, 1.5f, 0.07f, 0.5f, 0.0f, 7000.0f,
        200.0f, 0.0f, 0.0f, 0.30f, 0.0f } }
};

hic_manens constans f32 LUCRA[LAPIDIS_SONI] = { 0.30f, 0.60f, 0.55f,
    0.26f, 0.45f, 0.50f, 0.55f };

/* campana lapidea: tractus quisque gradum ascendit */
hic_manens constans SonitusParametra CAMPANA = { 3.0f, 0.002f, 0.04f,
    0.35f, 0.85f, 523.3f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.5f,
    0.0f, 6000.0f, 90.0f, 0.0f, 0.0f, 0.42f, 0.0f };

vacuum
lapis_scaenae_sonos_parare (
     LapisScaena* s,
    SonusAmbiens* sonus)
{
    /* pentatonica: nullae duae inter se discordant */
    hic_manens constans f32 INTERVALLA[V] = { 1.0f, 1.125f, 1.25f, 1.5f,
        1.6667f };
    i32 k;
    i32 j;

    s->sonus = sonus;
    per (k = ZEPHYRUM; sonus && k < LAPIDIS_SONI; k++)
    {
        per (j = ZEPHYRUM; j < LAPIDIS_SONI_VARII; j++)
        {
            (vacuum)sonus_brevis_parare(sonus, j == ZEPHYRUM
                ? SONITUS[k].titulus : NIHIL, &SONITUS[k].p, (i64)(k
                * LAPIDIS_SONI_VARII + j + I), &s->soni[k][j]);
        }
    }
    per (k = ZEPHYRUM; sonus && k < LAPIDIS_NOTAE_SCALAE; k++)
    {
        SonitusParametra p = CAMPANA;

        p.frequentia *= INTERVALLA[k % V] * (f32)((i32)I << (k / V));
        (vacuum)sonus_brevis_parare(sonus, NIHIL, &p, (i64)(k + C),
            &s->scala[k]);
    }
}

vacuum
lapis_scaenae_sonare (
     LapisScaena* s,
    LapidisSonus  sonus,
             f32  lucrum,
             f32  latus)
{
    i32 k;

    si (!s->sonus)
    {
        redde;
    }
    k = (i32)(natura_fors(&s->sors) * 2.99f);
    (vacuum)sonus_brevis_sonare(s->sonus, &s->soni[sonus][k],
        LUCRA[sonus] * lucrum, latus * 0.35f);
}

/* @x: unitates ductus, ad positionem */
interior vacuum
_sonare (
     LapisScaena* s,
    LapidisSonus  sonus,
             f32  lucrum,
             f32  x)
{
    lapis_scaenae_sonare(s, sonus, lucrum, (x - 54.0f) / 54.0f);
}

vacuum
lapis_scaenae_notam_morari (
    LapisScaena* s,
            i32  gradus,
            f32  lucrum,
            f32  mora)
{
    i32 k;

    per (k = ZEPHYRUM; k < LAPIDIS_SONI_MORATI; k++)
    {
        si (s->morati[k].mora < 0.0f)
        {
            s->morati[k].sonus   = s->scala[gradus
                % LAPIDIS_NOTAE_SCALAE];
            s->morati[k].lucrum  = lucrum;
            s->morati[k].mora    = mora;
            redde;
        }
    }
}


/* ==================================================
 * Eventus ludi: particulae, soni, lux
 * ================================================== */

interior vacuum
_emittere (
    LapisScaena* s,
            s32  genus,
            f32  x,
            f32  y,
            i32  numerus,
            f32  mensura,
            f32  celeritas)
{
     ParticulaeRecepta r = particulae_recepta_ordinaria();
    StereometriaVector p = lapis_statuae_punctum(x, y, 0.02f);

    r.genus              = genus;
    r.vita_minima        = genus == III ? 0.5f : 1.2f;
    r.vita_maxima        = genus == III ? 1.3f : 2.6f;
    r.directio[I]        = genus == III ? 0.7f : 0.25f;
    r.directio[II]       = 1.0f;
    r.dispersio          = 0.9f;
    r.celeritas_minima   = celeritas * 0.4f;
    r.celeritas_maxima   = celeritas;
    r.gravitas           = genus == III ? -0.25f : 5.0f;
    r.resistentia        = genus == III ? 1.4f : 0.6f;
    r.mensura_initio     = mensura;
    r.mensura_summa      = mensura;
    r.mensura_fine       = 0.0f;
    r.summum             = 0.6f;
    r.mensurae_varietas  = 0.5f;
    r.gyrus              = 240.0f;
    r.humus              = genus == III ? PARTICULAE_HUMUS_NULLA
        : PARTICULAE_HUMUS_SISTIT;
    (vacuum)particulae_emittere(s->particulae, &r, p.x, p.y, p.z,
        numerus, NIHIL);
}

interior f32
_humus (
    vacuum* datum,
       f32  x,
       f32  z)
{
    (vacuum)datum;
    (vacuum)x;
    (vacuum)z;
    redde 0.02f;
}

/* scintillae per tractum totum */
interior vacuum
_tractum_celebrare (
    LapisScaena* s,
            i32  tractus,
            i32  numerus)
{
    constans DuctusLittera* l         = s->ludus.littera;
                       f32  longitudo = scalprum_tractus_longitudo(l,
                           tractus);
                       i32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        f32 x;
        f32 y;

        scalprum_viae_punctum(l, tractus, longitudo * ((f32)k + 0.5f)
            / (f32)numerus, &x, &y);
        _emittere(s, III, x, y, I, 0.0085f, 0.55f);
    }
}

interior vacuum
_eventum_curare (
                   LapisScaena* s,
         constans LapisEventus* e)
{
    LapisLudus* l = &s->ludus;
           i32  k;

    commutatio (e->genus)
    {
        casus LAPIS_EVENTUS_TERSIT:
        {
            _emittere(s, (s32)(natura_fors(&s->sors) * 1.99f), e->x,
                e->y, I + (i32)(e->vis * 1.6f), 0.022f, 1.1f);
            si (s->tergendi_mora <= 0.0f)
            {
                _sonare(s, LAPIDIS_SONUS_TERGIT, e->vis > 1.0f ? 1.0f
                    : 0.5f + 0.5f * e->vis, e->x);
                s->tergendi_mora = 0.085f;
            }
            frange;
        }
        casus LAPIS_EVENTUS_CADIT:
        {
            _emittere(s, (s32)(natura_fors(&s->sors) * 1.99f), e->x,
                e->y, II, 0.026f, 0.6f);
            si (s->tergendi_mora <= 0.0f)
            {
                _sonare(s, LAPIDIS_SONUS_TERGIT, 0.6f, e->x);
                s->tergendi_mora = 0.07f;
            }
            frange;
        }
        casus LAPIS_EVENTUS_NUDUS:
        {
            _sonare(s, LAPIDIS_SONUS_NUDUS, 1.0f, 54.0f);
            frange;
        }
        casus LAPIS_EVENTUS_MONSTRAT:
        {
            lapis_scaenae_notam_morari(s, e->index, 0.16f, 0.0f);
            frange;
        }
        casus LAPIS_EVENTUS_COEPIT:
        {
            _sonare(s, LAPIDIS_SONUS_COEPIT, 1.0f, e->x);
            _emittere(s, II, e->x, e->y, III, 0.011f, 0.9f);
            frange;
        }
        casus LAPIS_EVENTUS_INCIDIT:
        {
            si (s->incidendi_mora <= 0.0f)
            {
                _sonare(s, LAPIDIS_SONUS_INCIDIT, 0.6f + 0.4f
                    * natura_fors(&s->sors), e->x);
                _emittere(s, II, e->x, e->y, II, 0.009f, 0.8f);
                s->incidendi_mora = 0.055f;
            }
            frange;
        }
        casus LAPIS_EVENTUS_LONGE:
        {
            _sonare(s, LAPIDIS_SONUS_LONGE, 1.0f, e->x);
            frange;
        }
        casus LAPIS_EVENTUS_ERRAVIT:
        {
            _sonare(s, LAPIDIS_SONUS_ERRAVIT, 1.0f, e->x);
            frange;
        }
        casus LAPIS_EVENTUS_TRACTUS:
        {
            s->fulgor = 1.0f;
            lapis_scaenae_notam_morari(s, e->index, 0.55f, 0.0f);
            _tractum_celebrare(s, e->index, XIV);
            frange;
        }
        casus LAPIS_EVENTUS_LITTERA:
        {
            s->fulgor = 1.6f;
            lapis_scaenae_notam_morari(s, II, 0.42f, 0.28f);
            lapis_scaenae_notam_morari(s, III, 0.42f, 0.40f);
            lapis_scaenae_notam_morari(s, V, 0.42f, 0.52f);
            lapis_scaenae_notam_morari(s, VII, 0.50f, 0.64f);
            per (k = ZEPHYRUM; k < l->littera->numerus; k++)
            {
                _tractum_celebrare(s, k, XVIII);
            }
            frange;
        }
        ordinarius:
        {
            frange;
        }
    }
}


/* ==================================================
 * Vita
 * ================================================== */

b32
lapis_runam_scribere (
          i32 runa,
    character littera[IV],
    character vox[KANA_SONUS_MAXIMUS])
{
    KanaUnitas u;
        chorda c;

    littera[ZEPHYRUM]  = (character)(i8)(0xE0u | runa >> XII);
    littera[I]         = (character)(i8)(0x80u | (runa >> VI & 0x3Fu));
    littera[II]        = (character)(i8)(0x80u | (runa & 0x3Fu));
    littera[III]       = '\0';
    c.datum            = (i8*)littera;
    c.mensura          = III;
    si (!kana_unitas(c, ZEPHYRUM, NIHIL, &u))
    {
        redde FALSUM;
    }
    strcpy(vox, u.sonus);
    redde VERUM;
}

b32
lapis_scaenam_creare (
    LapisScaena* s,
        Piscina* piscina,
        Piscina* quadri,
            i32  semen)
{
    FormaLocanda* f = s->particulae_formae;
             i32  k;

    memset(s, ZEPHYRUM, magnitudo(*s));
    s->quadri      = quadri;
    s->sors        = XIX;
    s->facies      = lapis_faciem_creare(piscina, semen);
    s->particulae  = particulae_creare(piscina, PARTICULARUM, XVII);
    per (k = ZEPHYRUM; k < LAPIDIS_SONI_MORATI; k++)
    {
        s->morati[k].mora = -1.0f;
    }
    /* volantia umbram non iaciunt: maculae turbidae in facie essent */
    redde s->facies && s->particulae
        && lapis_statuam_creare(&s->lapis, piscina, s->facies, III)
        && natura_glebam_struere(piscina, 86.0f, 120.0f, 46.0f, 0.6f,
            II, FALSUM, VERUM, &f[ZEPHYRUM])
        && natura_glebam_struere(piscina, 60.0f, 88.0f, 36.0f, 0.6f,
            III, FALSUM, VERUM, &f[I])
        && natura_glebam_struere(piscina, 168.0f, 160.0f, 146.0f, 0.7f,
            IV, FALSUM, VERUM, &f[II])
        && natura_glebam_struere(piscina, 255.0f, 214.0f, 120.0f, 1.0f,
            V, VERUM, VERUM, &f[III]);
}

interior b32
_halonem_creare (
    LapisScaena* s)
{
    i32 pixela[HALONIS_LATUS * HALONIS_LATUS];
    i32 x;
    i32 y;

    per (y = ZEPHYRUM; y < HALONIS_LATUS; y++)
    {
        per (x = ZEPHYRUM; x < HALONIS_LATUS; x++)
        {
            f32 dx = ((f32)x + 0.5f) / (f32)HALONIS_LATUS * 2.0f - 1.0f;
            f32 dy = ((f32)y + 0.5f) / (f32)HALONIS_LATUS * 2.0f - 1.0f;
            f32 d = 1.0f - (dx * dx + dy * dy);
            i32 v = d > 0.0f ? (i32)(d * d * d * 255.0f) : ZEPHYRUM;

            pixela[y * HALONIS_LATUS + x] = v * 0x01010101u;
        }
    }
    s->halo = imagines_schirmi_imaginem(s->imagines, "halo",
        HALONIS_LATUS, HALONIS_LATUS, pixela);
    redde s->halo.ansa != ZEPHYRUM;
}

b32
lapis_scaenam_ligare (
        LapisScaena* s,
    ImaginesSchirmi* imagines,
      TituliSchirmi* tituli)
{
    s->imagines  = imagines;
    s->tituli    = tituli;
    redde _halonem_creare(s);
}

vacuum
lapis_scaenam_solvere (
    LapisScaena* s)
{
    si (!s->imagines)
    {
        redde;
    }
    titulum_schirmi_solvere(s->tituli, &s->sonus_magnus);
    si (s->halo.ansa != ZEPHYRUM)
    {
        pictrix_texturam_solvere(s->imagines->pictrix, s->halo);
    }
    si (s->lux.ansa != ZEPHYRUM)
    {
        pictrix_texturam_solvere(s->imagines->pictrix, s->lux);
    }
    s->halo.ansa  = ZEPHYRUM;
    s->lux.ansa   = ZEPHYRUM;
}

b32
lapis_scaenam_restituere (
    LapisScaena* s)
{
    si (!s->imagines)
    {
        redde FALSUM;
    }
    titulum_schirmi_oblivisci(&s->sonus_magnus);
    s->lux.ansa = ZEPHYRUM;        /* quadro proximo denuo fit */
    redde _halonem_creare(s);
}

b32
lapis_scaenam_incipere (
           LapisScaena* s,
                   i32  runa,
                   b32  exercitium,
    StereometriaVector  origo)
{
    character littera[IV];

    s->origo   = origo;
    s->fulgor  = 0.0f;
    particulae_purgare(s->particulae);
    /* textus titulo priori idem locus est: iterum pingatur */
    si (s->tituli)
    {
        titulum_schirmi_solvere(s->tituli, &s->sonus_magnus);
    }
    redde lapis_runam_scribere(runa, littera, s->vox)
        && (exercitium ? lapis_ludum_exercere(&s->ludus, s->facies,
        runa) : lapis_ludum_incipere(&s->ludus, s->facies, runa));
}

b32
lapis_scaenam_ostendere (
           LapisScaena* s,
                   i32  runa,
    StereometriaVector  origo)
{
    si (!lapis_scaenam_incipere(s, runa, VERUM, origo))
    {
        redde FALSUM;
    }
    lapis_faciei_perficere(s->facies, s->ludus.littera);
    s->ludus.gradus = LAPIS_DISCITUR;
    redde VERUM;
}

vacuum
lapis_scaenam_celebrare (
    LapisScaena* s,
            i32  numerus)
{
    i32 k;

    per (k = ZEPHYRUM; k < s->ludus.littera->numerus; k++)
    {
        _tractum_celebrare(s, k, numerus);
    }
}

vacuum
lapis_scaenam_gradi (
    LapisScaena* s,
            f32  secundae)
{
    LapisLudus* l = &s->ludus;
           i32  k;

    s->mundi           += secundae;
    s->fulgor          *= (f32)exp((f64)(secundae * -2.4f));
    s->tergendi_mora   -= secundae;
    s->incidendi_mora  -= secundae;
    si (l->littera)                    /* lapis nullus: volantia sola */
    {
        lapis_ludum_gradi(l, secundae);
    }
    per (k = ZEPHYRUM; k < l->eventuum; k++)
    {
        _eventum_curare(s, &l->eventus[k]);
    }
    l->eventuum = ZEPHYRUM;
    particulae_gradi(s->particulae, secundae, NIHIL, _humus, NIHIL);
    per (k = ZEPHYRUM; k < LAPIDIS_SONI_MORATI; k++)
    {
        LapidisSonusMoratus* m = &s->morati[k];

        si (m->mora >= 0.0f)
        {
            m->mora -= secundae;
            si (m->mora < 0.0f && s->sonus)
            {
                (vacuum)sonus_brevis_sonare(s->sonus, &m->sonus,
                    m->lucrum, 0.0f);
            }
        }
    }
}

i32
lapis_scaenam_ferre (
      LapisScaena* s,
    StatuaPictrix* sp,
              i32  maxima)
{
    redde lapis_statuae_tegulas_ferre(&s->lapis, sp, maxima);
}

vacuum
lapis_scaenae_particulas_locare (
     constans LapisScaena* s,
            StatuaLocatae* index)
{
    ParticulaVisa v;
              i32 k;

    per (k = ZEPHYRUM; particulae_legere(s->particulae, k, &v);
        k++)
    {
        si (   v.genus >= ZEPHYRUM && v.genus
            < (s32)LAPIDIS_PARTICULARUM_GENERA)
        {
            natura_locare(index, &s->particulae_formae[v.genus],
                s->origo.x + v.x, s->origo.y + v.y, s->origo.z + v.z,
                v.angulus * PI / 180.0f, v.mensura);
        }
    }
}


/* ==================================================
 * Oculus et manus
 * ================================================== */

/* oculus mundi in spatium lapidis */
interior StatuaOculus
_oculus_suus (
     constans LapisScaena* s,
    constans StatuaOculus* oculus)
{
    StatuaOculus o = *oculus;

    o.locus = stereometria_subtrahere(o.locus, s->origo);
    redde o;
}

vacuum
lapis_scaenae_indicator (
              LapisScaena* s,
    constans StatuaOculus* oculus,
                      i32  latitudo,
                      i32  altitudo,
                      f32  px,
                      f32  py,
                      b32  pressus,
                      b32  solutus)
{
    StatuaOculus suus = _oculus_suus(s, oculus);
             f32 x;
             f32 y;

    si (!lapis_statuae_unitates(&suus, latitudo, altitudo, px + 0.5f, py
        + 0.5f, &x, &y))
    {
        lapis_ludi_indicator_abest(&s->ludus);
        redde;
    }
    lapis_ludi_indicator(&s->ludus, x, y, pressus, solutus);
}

f32
lapis_scaenae_distantia (
    f32 campus,
    f32 ratio,
    f32 pars)
{
    redde LAPIS_FACIEI_Z + 0.5f * LAPIS_FACIEI_LATUS / pars
        / (f32)tan((f64)(campus * 0.5f * PI / 180.0f)) / (ratio < 1.0f
        ? ratio : 1.0f);
}


/* ==================================================
 * Lux et vox
 * ================================================== */

interior vacuum
_colorem (
    f32* c,
    f32  r,
    f32  g,
    f32  b,
    f32  a)
{
    c[ZEPHYRUM]  = r;
    c[I]         = g;
    c[II]        = b;
    c[III]       = a;
}

interior f32
_lenis (
    f32 t)
{
    t = t < 0.0f ? 0.0f : t > 1.0f ? 1.0f : t;
    redde t * t * (3.0f - 2.0f * t);
}

/* discus lucis mollis in facie, (x, y) et radius in unitatibus */
interior vacuum
_halonem_pingere (
              LapisScaena* s,
    constans StatuaOculus* oculus,
                      f32  x,
                      f32  y,
                      f32  radius,
                      f32  r,
                      f32  g,
                      f32  b,
                      f32  vis)
{
    f32 c[IV];
    f32 k = LAPIS_FACIEI_LATUS * LAPIS_SCALA / (f32)LAPIS_LATUS;
    f32 l = radius * 2.0f * k;
    StereometriaVector p = lapis_statuae_punctum(x - radius, y - radius,
        0.004f);

    _colorem(c, r, g, b, vis);
    imagines_schirmi_in_mundo(s->imagines, s->halo,
        oculus, p, stereometria_vector(l, 0.0f, 0.0f),
        stereometria_vector(0.0f, -l, 0.0f), c, VERUM);
}

/* lux sulcorum: alpha in rgb, quia additur */
interior vacuum
_lucem_renovare (
    LapisScaena* s)
{
             b32  mutata;
    constans i32* fons = lapis_faciei_lux(s->facies, &mutata);
             i32* pixela;
             i32  k;

    si (!mutata && s->lux.ansa != ZEPHYRUM)
    {
        redde;
    }
    pixela = (i32*)piscina_allocare_ordinatum(s->quadri,
        (memoriae_index)LAPIS_LUCIS_LATUS * LAPIS_LUCIS_LATUS
        * magnitudo(i32), VIII);
    si (!pixela)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < LAPIS_LUCIS_LATUS * LAPIS_LUCIS_LATUS; k++)
    {
        pixela[k] = (fons[k] >> XXIV) * 0x01010101u;
    }
    si (s->lux.ansa != ZEPHYRUM)
    {
        pictrix_texturam_solvere(s->imagines->pictrix, s->lux);
    }
    s->lux = imagines_schirmi_imaginem(s->imagines, "lux",
        LAPIS_LUCIS_LATUS, LAPIS_LUCIS_LATUS, pixela);
}

vacuum
lapis_scaenam_illustrare (
              LapisScaena* s,
    constans StatuaOculus* oculus)
{
    constans LapisLudus* l     = &s->ludus;
                    f32  pulsus = 0.5f + 0.5f * (f32)sin(
                        (f64)s->mundi * 3.4);
                    f32 c[IV];
                    f32 vis   = 0.10f + s->fulgor * 0.30f;
                    f32 x;
                    f32 y;
                    i32 k;
           StatuaOculus suus;

    _lucem_renovare(s);
    suus = _oculus_suus(s, oculus);
    si (l->gradus == LAPIS_DISCITUR)
    {
        vis += 0.06f + 0.08f * pulsus;
    }
    si (s->lux.ansa != ZEPHYRUM)
    {
        _colorem(c, 1.0f, 0.80f, 0.42f, vis);
        imagines_schirmi_in_mundo(s->imagines, s->lux,
            &suus, stereometria_vector(-0.5f
            * LAPIS_FACIEI_LATUS, LAPIS_FACIEI_Y + 0.5f
            * LAPIS_FACIEI_LATUS, LAPIS_FACIEI_Z + 0.003f),
            stereometria_vector(LAPIS_FACIEI_LATUS, 0.0f, 0.0f),
            stereometria_vector(0.0f, -LAPIS_FACIEI_LATUS, 0.0f), c,
            VERUM);
    }
    si (l->gradus == LAPIS_MUSCUS && l->baculo)
    {
        _halonem_pingere(s, &suus, l->baculi_x, l->baculi_y,
            LAPIS_LUDI_RADIUS * 1.6f, 0.9f, 1.0f, 0.7f, 0.30f);
    }
    /* scintilla cum cauda */
    per (k = ZEPHYRUM; l->scintilla && k < XII; k++)
    {
        f32 via  = l->scintillae_via - (f32)k * 2.6f;
        f32 finis = scalprum_tractus_longitudo(l->littera,
            l->scintillae_tractus);

        si (via < 0.0f || via > finis)
        {
            perge;
        }
        scalprum_viae_punctum(l->littera, l->scintillae_tractus, via,
            &x, &y);
        _halonem_pingere(s, &suus, x, y, 6.5f - 0.36f * (f32)k, 1.0f,
            0.74f, 0.34f, 0.36f - 0.028f * (f32)k);
    }
    si (l->gradus == LAPIS_DUCITUR && !l->scalprum.incidit)
    {
        /* initium pulsat; mica exigua quo eundum sit monstrat */
        f32 via   = (f32)fmod((f64)s->mundi * 15.0, 24.0);
        f32 a     = l->admonitio;
        f32 mica  = via < 17.0f ? (1.0f - via / 17.0f) : 0.0f;

        scalprum_viae_punctum(l->littera, l->scalprum.tractus, 0.0f, &x,
            &y);
        _halonem_pingere(s, &suus, x, y, 8.0f + 2.5f * pulsus + 9.0f
            * a, 1.0f, 0.74f, 0.34f, 0.50f + 0.25f * pulsus + 0.3f * a);
        _halonem_pingere(s, &suus, x, y, 3.2f, 1.0f, 0.95f, 0.8f, 1.0f);
        scalprum_viae_punctum(l->littera, l->scalprum.tractus, via, &x,
            &y);
        _halonem_pingere(s, &suus, x, y, 3.6f, 1.0f, 0.85f, 0.5f, mica
            * 0.8f);
    }
    si (lapis_ludi_mucro(l, &x, &y))
    {
        _halonem_pingere(s, &suus, x, y, 6.5f, 1.0f, 0.86f, 0.55f,
            0.55f);
    }
}

vacuum
lapis_scaenae_vocem_pingere (
              LapisScaena* s,
    constans StatuaOculus* oculus,
                      i32  latitudo,
                      i32  altitudo)
{
    constans LapisLudus* l = &s->ludus;
                    f32  t = _lenis((l->tempus - 0.55f) / 0.9f);
                    f32  c[IV];
                    f32  x;
                    f32  y;
                    f32  longe;
                    f32  r;
           StatuaOculus  suus = _oculus_suus(s, oculus);

    si (   l->gradus != LAPIS_DISCITUR || t <= 0.0f
        || !titulum_schirmi_parare(s->tituli, &s->sonus_magnus,
            s->vox, altitudo / VI)
        || !statua_oculus_proicere(&suus, latitudo, altitudo,
            stereometria_vector(0.0f, 1.9f + 0.56f * t, 0.1f), &x, &y,
            &longe))
    {
        redde;
    }
    r = (f32)altitudo * 0.26f;
    _colorem(c, 1.0f, 0.72f, 0.32f, 0.34f * t);
    imagines_schirmi_rectangulum(s->imagines, s->halo, x - r
        * 1.5f, y - r, r * 3.0f, r * 2.0f, c, VERUM);
    _colorem(c, 1.0f, 0.95f, 0.80f, t);
    titulum_schirmi_pingere(s->tituli, &s->sonus_magnus, x, y, 0.8f
        + 0.2f * t, c);
}
