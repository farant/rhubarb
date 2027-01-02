/* hortus_pictura.c - vide hortus_pictura.h */

#include "hortus_pictura.h"
#include "chorda.h"
#include "ductus.h"
#include "filum.h"
#include "heros_plagula.h"
#include "forma_locanda.h"
#include "imagines_schirmi.h"
#include "lapis_natura.h"
#include "lapis_scaena.h"
#include "ligamina.h"
#include "personae_ludi.h"
#include "statua_glb.h"
#include "statua_mensura.h"
#include "statua_structor.h"
#include "stereometria.h"
#include "tituli_schirmi.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define PI                 3.14159265f
#define COLLECTIO          "assets__harena"
#define PERSONAE_ALTITUDO  1.5f

#define SAXORUM_FORMAE     VI
#define PARVAE_LATUS       256u        /* pixela faciei longinquae */
#define PARVAE_PER_QUADRUM II          /* sub velo */
#define PERSONA_IUXTA      1.52f       /* a medio lapidis */
#define PERSONA_EXTRA      0.85f       /* a margine imaginis */
#define FLORUM_COLORES     V

/* solum: reticulum circa hortum */
#define SOLI_LATUS         XXX         /* cellae */
#define SOLI_CELLA         5.0f
#define SOLI_MEDIUM_Z      (-23.0f)
#define PLANI_X            21.0f
#define PLANI_Z            37.0f

#define ARBORUM            46u
#define SAXORUM            26u
#define SEMITAE_LAPIDUM    104u
#define FRUTICUM           56u
#define FRUTICUM_FORMAE    III
#define HERBARUM_LATUS     26          /* cellae circa oculum */
#define HERBARUM_CELLA     1.0f

#define OCULI_CAMPUS       40.0f
#define PARS_FACIEI        0.80f
#define VELI_CELERITAS     2.4f
#define PASSUS_MAXIMUS     0.1f
#define ACCESSUS           0.45f       /* hic tractus evolant */
#define FLOS_MORA          0.55f       /* post reditum */
#define FLOS_TEMPUS        0.9f
#define FLORES_LONGE       24.0f
#define FINIS_MORA         3.6f        /* deinde sponte recedit */

nomen enumeratio {
    ACTIO_AGE = ZEPHYRUM,
    ACTIO_ITERUM,
    ACTIO_REDI,
    ACTIO_SURSUM,
    ACTIO_DEORSUM,
    ACTIO_SINISTRORSUM,
    ACTIO_DEXTRORSUM,
    ACTIONES
} Actio;

hic_manens constans Ligamen LIGAMINA[] = {
    { ACTIO_AGE, LIGAMEN_CLAVIS, CLAVIS_SPATIUM },
    { ACTIO_AGE, LIGAMEN_CLAVIS, CLAVIS_REDITUS },
    { ACTIO_AGE, LIGAMEN_BULLA, MODERAMEN_BULLA_INFERA },
    { ACTIO_ITERUM, LIGAMEN_RUNA, 'r' },
    { ACTIO_ITERUM, LIGAMEN_BULLA, MODERAMEN_BULLA_SINISTRA },
    { ACTIO_REDI, LIGAMEN_CLAVIS, CLAVIS_EFFUGIUM },
    { ACTIO_REDI, LIGAMEN_RUNA, 'b' },
    { ACTIO_REDI, LIGAMEN_BULLA, MODERAMEN_BULLA_DEXTRA },
    { ACTIO_SURSUM, LIGAMEN_CLAVIS, CLAVIS_SURSUM },
    { ACTIO_SURSUM, LIGAMEN_RUNA, 'w' },
    { ACTIO_SURSUM, LIGAMEN_BULLA, MODERAMEN_BULLA_CRUX_SURSUM },
    { ACTIO_DEORSUM, LIGAMEN_CLAVIS, CLAVIS_DEORSUM },
    { ACTIO_DEORSUM, LIGAMEN_RUNA, 's' },
    { ACTIO_DEORSUM, LIGAMEN_BULLA, MODERAMEN_BULLA_CRUX_DEORSUM },
    { ACTIO_SINISTRORSUM, LIGAMEN_CLAVIS, CLAVIS_SINISTER },
    { ACTIO_SINISTRORSUM, LIGAMEN_RUNA, 'a' },
    { ACTIO_SINISTRORSUM, LIGAMEN_BULLA,
        MODERAMEN_BULLA_CRUX_SINISTRA },
    { ACTIO_DEXTRORSUM, LIGAMEN_CLAVIS, CLAVIS_DEXTER },
    { ACTIO_DEXTRORSUM, LIGAMEN_RUNA, 'd' },
    { ACTIO_DEXTRORSUM, LIGAMEN_BULLA, MODERAMEN_BULLA_CRUX_DEXTRA }
};

#define LIGAMINUM \
    ((i32)(magnitudo(LIGAMINA) / magnitudo(LIGAMINA[ZEPHYRUM])))

nomen enumeratio {
    MONITUM_VACUUS = ZEPHYRUM,
    MONITUM_SALVE,
    MONITUM_AGE,
    MONITUM_AGE_BACULO,
    MONITUM_DUC,
    MONITUM_DUC_BACULO,
    MONITUM_PERGE,
    MONITUM_PERGE_BACULO,
    MONITA
} Monitum;

hic_manens constans character* constans TEXTUS_MONITORUM[MONITA] = {
    "No stones yet. Each character you learn will stand here",
    "The stones you have found",
    "Click the stone to trace it again",
    "Press A to trace it again",
    "Draw from the glowing dot",
    "Hold A and follow the stroke with the left stick",
    "Click to step back",
    "Press A to step back"
};

nomen enumeratio {
    CLAVES_AMBULANTIS = ZEPHYRUM,
    CLAVES_AMBULANTIS_BACULO,
    CLAVES_VACUI,
    CLAVES_VACUI_BACULO,
    CLAVES_DUCENTIS,
    CLAVES_DUCENTIS_BACULO,
    CLAVIUM
} Claves;

hic_manens constans character* constans TEXTUS_CLAVIUM[CLAVIUM] = {
    "W A S D  walk      Space  trace      Esc  leave",
    "Stick  walk      A  trace      B  leave",
    "W A S D  walk      Esc  leave",
    "Stick  walk      B  leave",
    "R  again      Esc  step back",
    "X  again      B  step back"
};

nomen structura {
             b32 temptata;
    FormaLocanda forma;
             s32 quies;                /* cycli */
             s32 cursus;
} FiguraLusoris;

/* facies longinqua lapidis noti */
nomen structura {
             b32 parata;
           Imago imago;
    FormaLocanda forma;
  TitulusSchirmi vox;
       character littera[IV];
       character sonus[KANA_SONUS_MAXIMUS];
} FaciesLonginqua;

nomen structura {
    f32 x;
    f32 z;
    f32 angulus;
    f32 scala;
    i32 forma;
} Res;

structura HortusPictura {
             Piscina* piscina;
             Piscina* quadri;
       StatuaPictrix* sp;
    BibliothecaRerum  bibliotheca;
                 b32  cum_figuris;
              Hortus  hortus;
            Eruditio* eruditio;
            Ligamina  ligamina;
     ImaginesSchirmi  imagines;
       TituliSchirmi  tituli;
         LapisNatura  natura;
         LapisScaena  lapis;
          LapisManus  manus;
        FormaLocanda  solum;
        FormaLocanda  saxa[SAXORUM_FORMAE];
        FormaLocanda  lamina;          /* semitae */
        FormaLocanda  sedes[II];       /* lapidis nondum inventi */
        FormaLocanda  flores[FLORUM_COLORES];
        FormaLocanda  frutices[FRUTICUM_FORMAE];
     FaciesLonginqua  facies[HORTUS_LAPIDUM];
       FiguraLusoris  figurae[PERSONAE_LUDI];
                 Res  arbores[ARBORUM];
                 Res  rupes[SAXORUM];
                 Res  lapilli[SEMITAE_LAPIDUM];
                 Res  virgulta[FRUTICUM];
                 i32  persona;
                 i32  parandae;        /* facies nondum paratae */
      TitulusSchirmi  monita[MONITA];
      TitulusSchirmi  claves[CLAVIUM];
      TitulusSchirmi  numerus;
           character  textus_numeri[XXXII];
    /* oculus */
        StatuaOculus oculus;
                 b32 oculus_notus;
  StereometriaVector visus;           /* lusor, mollitus */
                 f32 prope;           /* 0 ambulat .. 1 ante faciem */
                 f32 prope_celeritas;
                 f32 retro;           /* 1: littera perfecta */
                 f32 retro_celeritas;
                 i32 spectatus;       /* lapis oculi prope */
    /* exercitium */
                 b32 ductus;          /* tractus evolaverunt */
                 b32 perfectum;
                 b32 mutatum;
                 i32 flos_lapis;      /* flos novus; NULLUS */
                 f32 flos_tempus;     /* negativum: nondum */
    /* tempus */
                 f32 mundi;
                 f32 cursus;          /* cycli figurae */
                 f32 gradus_soni;
                 f32 velum;
                 b32 exit;
                 b32 intrat;          /* monitum primum */
    /* manus */
                 i32 latitudo;        /* fenestrae */
                 i32 altitudo;
                 s32 mus_x;
                 s32 mus_y;
                 b32 baculo;
                 b32 automaton;
                 f32 automati_mora;
                 i32 automati_lapis;
                 i32 monitum;
                 f32 moniti_vis;
};

interior StereometriaVector
_v (
    f32 x,
    f32 y,
    f32 z)
{
    redde stereometria_vector(x, y, z);
}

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

/* fors constans cellae */
interior f32
_sors (
    s32 x,
    s32 z,
    i32 semen)
{
    i32 h = (i32)(x + 4096) * 0x9E3779B1u ^ (i32)(z + 4096)
        * 0x85EBCA77u ^ semen * 0xC2B2AE3Du;

    h = (h ^ h >> XV) * 0x2C1B3C6Du;
    redde (f32)((h ^ h >> XII) & 0xFFFFu) / 65536.0f;
}


/* ==================================================
 * Struere
 * ================================================== */

/* hortus planus, circa eum colles lenes */
interior f32
_altitudo_soli (
    f32 x,
    f32 z)
{
    f32 dx  = (f32)fabs((f64)x) - PLANI_X;
    f32 dz  = (f32)fabs((f64)(z - SOLI_MEDIUM_Z)) - PLANI_Z;
    f32 d   = dx > dz ? dx : dz;

    si (d <= 0.0f)
    {
        redde 0.0f;
    }
    redde d * 0.09f * (1.0f + 0.7f * (f32)sin((f64)(x * 0.13f + z
        * 0.07f)));
}

interior StereometriaVector
_soli_punctum (
    i32 x,
    i32 z)
{
    f32 semi = SOLI_CELLA * (f32)SOLI_LATUS * 0.5f;
    f32 px   = SOLI_CELLA * ((f32)x + 0.6f * _sors((s32)x, (s32)z, I))
        - semi;
    f32 pz   = SOLI_CELLA * ((f32)z + 0.6f * _sors((s32)x, (s32)z, II))
        - semi + SOLI_MEDIUM_Z;

    redde _v(px, _altitudo_soli(px, pz), pz);
}

interior b32
_solum_struere (
    HortusPictura* p)
{
        StatuaStructor* s      = statua_structor_creare(p->piscina);
    StereometriaVector  infra  = _v(0.0f, -1000.0f, 0.0f);
                   s32  herbae[III];
                   i32  x;
                   i32  z;

    herbae[ZEPHYRUM]  = statua_structor_materia(s, 88.0f, 108.0f, 52.0f,
        FALSUM);
    herbae[I]         = statua_structor_materia(s, 84.0f, 104.0f, 50.0f,
        FALSUM);
    herbae[II]        = statua_structor_materia(s, 93.0f, 110.0f, 54.0f,
        FALSUM);
    per (z = ZEPHYRUM; z < SOLI_LATUS; z++)
    {
        per (x = ZEPHYRUM; x < SOLI_LATUS; x++)
        {
            StereometriaVector a = _soli_punctum(x, z);
            StereometriaVector b = _soli_punctum(x + I, z);
            StereometriaVector c = _soli_punctum(x + I, z + I);
            StereometriaVector d = _soli_punctum(x, z + I);

            statua_structor_triangulum(s, herbae[(i32)(_sors((s32)x,
                (s32)z, III) * 2.99f)], a, b, c, infra, NIHIL);
            statua_structor_triangulum(s, herbae[(i32)(_sors((s32)x,
                (s32)z, IV) * 2.99f)], a, c, d, infra, NIHIL);
        }
    }
    redde forma_locanda_finire(p->piscina, s, &p->solum);
}

/* flos altitudinis 0.3: caulis, folia duo, petala quinque */
interior b32
_florem_struere (
    HortusPictura* p,
              i32  k)
{
    hic_manens constans f32 COLORES[FLORUM_COLORES][III] = {
        { 236.0f, 226.0f, 204.0f }, { 222.0f, 92.0f, 74.0f },
        { 238.0f, 180.0f, 62.0f }, { 116.0f, 120.0f, 206.0f },
        { 214.0f, 124.0f, 172.0f } };
        StatuaStructor* s = statua_structor_creare(p->piscina);
                   s32  viride = statua_structor_materia(s, 88.0f,
                       124.0f, 50.0f, VERUM);
                   s32 petalum = statua_structor_materia(s,
                       COLORES[k][ZEPHYRUM], COLORES[k][I],
                       COLORES[k][II], VERUM);
                   s32 medium = statua_structor_materia(s, 244.0f,
                       206.0f, 96.0f, FALSUM);
    StereometriaVector o = _v(0.0f, 0.0f, 0.0f);
                   f32 y = 0.30f;
                   i32 j;

    (vacuum)statua_structor_materiam_ventilare(s, viride, 1.0f, 0.5f);
    (vacuum)statua_structor_materiam_ventilare(s, petalum, 1.0f, 0.5f);
    (vacuum)statua_structor_materiam_ventilare(s, medium, 1.0f, 0.5f);
    per (j = ZEPHYRUM; j < III; j++)
    {
        f32 a = (f32)j * 2.0f * PI / 3.0f;
        f32 b = a + 2.0f * PI / 3.0f;

        statua_structor_triangulum(s, viride, _v(0.009f
            * (f32)cos((f64)a), -0.02f, 0.009f * (f32)sin((f64)a)),
            _v(0.009f * (f32)cos((f64)b), -0.02f, 0.009f
            * (f32)sin((f64)b)), _v(0.0f, y, 0.0f), o, NIHIL);
    }
    per (j = ZEPHYRUM; j < II; j++)
    {
        f32 l = j == ZEPHYRUM ? 1.0f : -1.0f;

        statua_structor_triangulum(s, viride, _v(0.0f, 0.03f, 0.0f),
            _v(l * 0.07f, 0.13f, 0.03f), _v(l * 0.10f, 0.10f, -0.02f),
            o, NIHIL);
    }
    /* corolla ad oculum (+z) et sursum spectat */
    per (j = ZEPHYRUM; j < V; j++)
    {
                       f32 a = (f32)j * 2.0f * PI / 5.0f + 0.3f;
                       f32 b = 0.42f;
                       f32 r = 0.082f;
        StereometriaVector q[III];
                       i32 n;

        q[ZEPHYRUM]  = _v(r * (f32)cos((f64)(a - b)), r
            * (f32)sin((f64)(a - b)), 0.0f);
        q[I]         = _v(r * 1.32f * (f32)cos((f64)a), r * 1.32f
            * (f32)sin((f64)a), 0.0f);
        q[II]        = _v(r * (f32)cos((f64)(a + b)), r
            * (f32)sin((f64)(a + b)), 0.0f);
        per (n = ZEPHYRUM; n < III; n++)
        {
            q[n] = _v(q[n].x, y + q[n].y * 0.72f, -q[n].y * 0.69f
                + 0.025f);
        }
        statua_structor_triangulum(s, petalum, _v(0.0f, y, 0.0f),
            q[ZEPHYRUM], q[I], o, NIHIL);
        statua_structor_triangulum(s, petalum, _v(0.0f, y, 0.0f), q[I],
            q[II], o, NIHIL);
    }
    statua_structor_gleba(s, medium, _v(0.0f, y + 0.012f, 0.014f),
        _v(0.027f, 0.024f, 0.024f), 0.1f, III);
    redde forma_locanda_finire(p->piscina, s, &p->flores[k]);
}

/* frutex altitudinis unitatis: glebae frondium IX, folia autumni
 * quaedam. Horti est, ne ordo lapidum solus appareat */
interior b32
_fruticem_struere (
    HortusPictura* p,
              i32  k)
{
    hic_manens constans f32 COLORES[FRUTICUM_FORMAE][II][III] = {
        { { 78.0f, 108.0f, 48.0f }, { 98.0f, 126.0f, 54.0f } },
        { { 176.0f, 84.0f, 38.0f }, { 206.0f, 122.0f, 44.0f } },
        { { 150.0f, 134.0f, 52.0f }, { 112.0f, 124.0f, 50.0f } } };
    StatuaStructor* s = statua_structor_creare(p->piscina);
               s32  m[II];
               i32  status = k * 7919u + XXIX;
               i32  j;

    per (j = ZEPHYRUM; j < II; j++)
    {
        m[j] = statua_structor_materia(s, COLORES[k][j][ZEPHYRUM],
            COLORES[k][j][I], COLORES[k][j][II], FALSUM);
        (vacuum)statua_structor_materiam_ventilare(s, m[j], 1.0f, 0.4f);
    }
    per (j = ZEPHYRUM; j < IX; j++)
    {
        f32 a = (f32)j * 2.4f;
        f32 d = 0.13f * (f32)sqrt((f64)j);
        f32 l = natura_inter(&status, 0.20f, 0.30f);

        statua_structor_gleba(s, m[j % III == II ? I : ZEPHYRUM],
            _v(d * (f32)cos((f64)a), 0.62f - 1.1f * d * natura_inter(
            &status, 0.6f, 1.3f), d * (f32)sin((f64)a)), _v(l, l
            * 0.85f, l), 0.4f, status);
    }
    redde forma_locanda_finire(p->piscina, s, &p->frutices[k]);
}

/* loci arborum extra hortum, saxorum, lapillorum semitae */
interior vacuum
_res_disponere (
    HortusPictura* p)
{
    i32 status = 7349u;
    i32 k;

    per (k = ZEPHYRUM; k < ARBORUM; k++)
    {
        Res* r = &p->arbores[k];
        f32  t = ((f32)k + 0.6f * natura_fors(&status))
            / (f32)ARBORUM;

        /* a sinistra, a tergo, a dextra; ab oculo nihil. Sol humilis
         * a sinistra: arbores ibi longius, ne litterae in umbra sint */
        si (t < 0.36f)
        {
            r->x = -31.0f - 6.0f * natura_fors(&status);
            r->z = 6.0f - 66.0f * t / 0.36f;
        }
        alioquin si (t < 0.64f)
        {
            r->x = -24.0f + 48.0f * (t - 0.36f) / 0.28f;
            r->z = -61.0f - 7.0f * natura_fors(&status);
        }
        alioquin
        {
            r->x = 21.0f + 6.0f * natura_fors(&status);
            r->z = -60.0f + 66.0f * (t - 0.64f) / 0.36f;
        }
        r->angulus  = natura_inter(&status, 0.0f, 6.0f);
        r->forma    = (i32)(natura_fors(&status)
            * ((f32)NATURAE_ARBORUM - 0.01f));
    }
    per (k = ZEPHYRUM; k < SAXORUM; k++)
    {
        Res* r = &p->rupes[k];

        r->x        = natura_inter(&status, 17.4f, 20.5f)
            * (k % II == ZEPHYRUM ? 1.0f : -1.0f);
        r->z        = natura_inter(&status, -58.0f, 10.0f);
        r->angulus  = natura_inter(&status, 0.0f, 6.0f);
        r->scala    = natura_inter(&status, 0.22f, 0.8f);
    }
    per (k = ZEPHYRUM; k < FRUTICUM; k++)
    {
        /* bini utrimque semitae in ordinibus; ceteri per oram */
        Res* r = &p->virgulta[k];
        f32  l = k % II == ZEPHYRUM ? 1.0f : -1.0f;

        si (k < FRUTICUM / II)
        {
            r->x = l * natura_inter(&status, 1.75f, 2.15f);
            r->z = -HORTUS_GRADUS_Z * (f32)(k / IV) * 1.6f + 1.4f
                + natura_inter(&status, -1.2f, 1.2f);
        }
        alioquin
        {
            r->x = l * natura_inter(&status, 17.6f, 19.6f);
            r->z = natura_inter(&status, -58.0f, 9.0f);
        }
        r->angulus  = natura_inter(&status, 0.0f, 6.0f);
        r->scala    = k < FRUTICUM / II ? natura_inter(&status, 0.55f,
            0.95f) : natura_inter(&status, 1.0f, 1.9f);
        r->forma    = (i32)(natura_fors(&status) * 2.99f);
    }
    per (k = ZEPHYRUM; k < SEMITAE_LAPIDUM; k++)
    {
        Res* r = &p->lapilli[k];

        r->x        = (k % II == ZEPHYRUM ? -0.52f : 0.52f)
            + natura_inter(&status, -0.16f, 0.16f);
        r->z        = HORTUS_INITIUM_Z + 1.0f - 0.6f * (f32)k
            + natura_inter(&status, -0.12f, 0.12f);
        r->angulus  = natura_inter(&status, 0.0f, 6.0f);
        r->scala    = natura_inter(&status, 0.40f, 0.56f);
    }
}

HortusPictura*
hortus_picturam_creare (
                      Piscina* piscina,
                      Pictrix* pictrix,
                StatuaPictrix* sp,
    constans BibliothecaRerum* bibliotheca,
                 SonusAmbiens* sonus,
           constans character* fons)
{
    HortusPictura* p = (HortusPictura*)piscina_allocare_ordinatum(
        piscina, magnitudo(*p), VIII);
              i32 k;
              b32 bona;

    si (!p)
    {
        redde NIHIL;
    }
    memset(p, ZEPHYRUM, magnitudo(*p));
    p->piscina  = piscina;
    p->quadri   = piscina_generare_dynamicum("hortus.quadri", CCLVI
        * M);
    p->sp       = sp;
    si (bibliotheca)
    {
        p->bibliotheca = *bibliotheca;
        p->cum_figuris = VERUM;
    }
    bona = p->quadri != NIHIL
        && ligamina_initiare(&p->ligamina, LIGAMINA, LIGAMINUM,
            ACTIONES)
        && tituli_schirmi_initiare(&p->tituli, piscina, p->quadri, fons)
        && lapis_naturam_struere(&p->natura, piscina)
        && lapis_scaenam_creare(&p->lapis, piscina, p->quadri, XI)
        && _solum_struere(p)
        && natura_glebam_struere(piscina, 146.0f, 140.0f, 126.0f, 0.13f,
            VII, FALSUM, FALSUM, &p->lamina)
        && natura_glebam_struere(piscina, 126.0f, 121.0f, 111.0f, 0.12f,
            XIX, FALSUM, FALSUM, &p->sedes[ZEPHYRUM])
        && natura_glebam_struere(piscina, 80.0f, 108.0f, 48.0f, 0.16f,
            XXIII, FALSUM, FALSUM, &p->sedes[I]);
    per (k = ZEPHYRUM; bona && k < SAXORUM_FORMAE; k++)
    {
        bona = lapis_saxum_struere(piscina, k * V + III, &p->saxa[k]);
    }
    per (k = ZEPHYRUM; bona && k < FRUTICUM_FORMAE; k++)
    {
        bona = _fruticem_struere(p, k);
    }
    per (k = ZEPHYRUM; bona && k < FLORUM_COLORES; k++)
    {
        bona = _florem_struere(p, k);
    }
    si (bona && pictrix)
    {
        bona = imagines_schirmi_initiare(&p->imagines, pictrix);
        tituli_schirmi_ligare(&p->tituli, &p->imagines);
        bona = bona && lapis_scaenam_ligare(&p->lapis, &p->imagines,
            &p->tituli);
    }
    si (!bona)
    {
        hortus_picturam_solvere(p);
        redde NIHIL;
    }
    lapis_scaenae_sonos_parare(&p->lapis, sonus);
    _res_disponere(p);
    redde p;
}

b32
hortus_picturam_restituere (
    HortusPictura* p)
{
    i32 k;

    si (!p || !p->quadri || !p->imagines.pictrix)
    {
        redde VERUM;
    }
    per (k = ZEPHYRUM; k < MONITA; k++)
    {
        titulum_schirmi_oblivisci(&p->monita[k]);
    }
    per (k = ZEPHYRUM; k < CLAVIUM; k++)
    {
        titulum_schirmi_oblivisci(&p->claves[k]);
    }
    titulum_schirmi_oblivisci(&p->numerus);
    per (k = ZEPHYRUM; k < HORTUS_LAPIDUM; k++)
    {
        titulum_schirmi_oblivisci(&p->facies[k].vox);
    }
    redde imagines_schirmi_restituere(&p->imagines)
        && lapis_scaenam_restituere(&p->lapis);
}

vacuum
hortus_picturam_solvere (
    HortusPictura* p)
{
    i32 k;

    si (!p || !p->quadri)
    {
        redde;
    }
    lapis_scaenam_solvere(&p->lapis);
    per (k = ZEPHYRUM; k < MONITA; k++)
    {
        titulum_schirmi_solvere(&p->tituli, &p->monita[k]);
    }
    per (k = ZEPHYRUM; k < CLAVIUM; k++)
    {
        titulum_schirmi_solvere(&p->tituli, &p->claves[k]);
    }
    titulum_schirmi_solvere(&p->tituli, &p->numerus);
    per (k = ZEPHYRUM; k < HORTUS_LAPIDUM; k++)
    {
        titulum_schirmi_solvere(&p->tituli, &p->facies[k].vox);
    }
    si (p->imagines.pictrix)
    {
        imagines_schirmi_solvere(&p->imagines);
    }
    tituli_schirmi_destruere(&p->tituli);
    piscina_destruere(p->quadri);
    p->quadri = NIHIL;
}

interior FiguraLusoris*
_figura (
    HortusPictura* p)
{
    FiguraLusoris* g;
    StatuaFructus  fructus;
        character  via[BIBLIOTHECA_RERUM_VIA_MAXIMA];

    si (p->persona >= PERSONAE_LUDI)
    {
        redde NIHIL;
    }
    g = &p->figurae[p->persona];
    si (!g->temptata)
    {
        chorda octeti = heros_plagula(persona_ludi(p->persona)->via,
            p->piscina);

        g->temptata = VERUM;
        si (   octeti.mensura == ZEPHYRUM && p->cum_figuris
            && bibliotheca_rerum_invenire(&p->bibliotheca, COLLECTIO,
            persona_ludi(p->persona)->via, NIHIL, via,
            (i32)magnitudo(via)))
        {
            octeti = filum_legere_totum(via, p->piscina);
        }
        si (octeti.mensura > ZEPHYRUM)
        {
            fructus = statua_glb_legere(octeti, p->piscina);
            si (   !fructus.successus
                || !forma_locanda_vestire(p->piscina, fructus.statua,
                PERSONAE_ALTITUDO, &g->forma))
            {
                g->forma.statua = NIHIL;
            }
        }
        si (g->forma.statua)
        {
            g->quies   = statua_cyclum_invenire(g->forma.statua, "idle",
                NIHIL);
            g->cursus  = statua_cyclum_invenire(g->forma.statua, "run",
                NIHIL);
        }
    }
    redde g->forma.statua ? g : NIHIL;
}

/* facies longinqua lapidis: semel, ex facie lapidis qui exercetur */
interior vacuum
_faciem_parare (
    HortusPictura* p,
              i32  k)
{
    FaciesLonginqua* f = &p->facies[k];
                i32  mutatae[II];

    f->parata          = VERUM;
    f->imago.latitudo  = PARVAE_LATUS;
    f->imago.altitudo  = PARVAE_LATUS;
    f->imago.pixela    = (i8*)piscina_allocare_ordinatum(p->piscina,
        PARVAE_LATUS * PARVAE_LATUS * IV, VIII);
    si (   !f->imago.pixela
        || !lapis_runam_scribere(p->hortus.lapides[k].runa, f->littera,
            f->sonus))
    {
        redde;
    }
    lapis_faciei_perficere(p->lapis.facies, ductus_invenire(
        p->hortus.lapides[k].runa));
    (vacuum)lapis_faciem_renovare(p->lapis.facies, LAPIS_TEGULARUM,
        mutatae);
    lapis_faciem_minuere(p->lapis.facies, PARVAE_LATUS,
        f->imago.pixela);
    (vacuum)lapis_faciem_parvam_struere(p->piscina, &f->imago,
        &f->forma);
}

interior vacuum
_facies_parare (
    HortusPictura* p,
              i32  summum)
{
    i32 k;

    p->parandae = ZEPHYRUM;
    per (k = ZEPHYRUM; k < HORTUS_LAPIDUM; k++)
    {
        si (!p->hortus.lapides[k].notus || p->facies[k].parata)
        {
            perge;
        }
        si (summum > ZEPHYRUM)
        {
            _faciem_parare(p, k);
            summum--;
        }
        alioquin
        {
            p->parandae++;
        }
    }
}


/* ==================================================
 * Intrare et manus
 * ================================================== */

vacuum
hortum_intrare (
    HortusPictura* p,
         Eruditio* eruditio,
              i32  persona)
{
    p->eruditio  = eruditio;
    p->persona   = persona;
    hortus_incipere(&p->hortus, eruditio);
    ligamina_liberare(&p->ligamina);
    p->visus            = _v(p->hortus.x, 0.0f, p->hortus.z);
    p->prope            = 0.0f;
    p->prope_celeritas  = 0.0f;
    p->retro            = 0.0f;
    p->retro_celeritas  = 0.0f;
    p->spectatus        = HORTUS_NULLUS;
    p->flos_lapis       = HORTUS_NULLUS;
    p->velum            = 1.0f;
    p->exit             = FALSUM;
    p->intrat           = VERUM;
    p->ductus           = FALSUM;
    p->perfectum        = FALSUM;
    p->oculus_notus     = FALSUM;
    p->monitum          = MONITUM_SALVE;
    p->moniti_vis       = 0.0f;
    p->automati_mora    = 0.0f;
    p->automati_lapis   = ZEPHYRUM;
    p->parandae         = I;
    titulum_schirmi_solvere(&p->tituli, &p->numerus);
    sprintf(p->textus_numeri, "%u of %u", p->hortus.notorum,
        HORTUS_LAPIDUM);
}

interior StereometriaVector
_locus_lapidis (
    constans HortusPictura* p,
                       i32  k)
{
    redde _v(p->hortus.lapides[k].x, 0.0f, p->hortus.lapides[k].z);
}

/* ad lapidem ante quem stat: primum ut est ostenditur, deinde tractus
 * evolant (_exercitium_gradi) */
interior vacuum
_lapidem_adire (
    HortusPictura* p)
{
    si (!hortus_exercere(&p->hortus))
    {
        redde;
    }
    p->spectatus  = p->hortus.exercitus;
    p->ductus     = FALSUM;
    p->perfectum  = FALSUM;
    p->intrat     = FALSUM;
    (vacuum)lapis_scaenam_ostendere(&p->lapis,
        p->hortus.lapides[p->spectatus].runa, _locus_lapidis(p,
        p->spectatus));
    p->lapis.fulgor = 0.8f;
    lapis_scaenae_notam_morari(&p->lapis, ZEPHYRUM, 0.3f, 0.0f);
}

interior vacuum
_ducere (
    HortusPictura* p,
              b32  cum_scintillis)
{
    si (cum_scintillis)
    {
        lapis_scaenam_celebrare(&p->lapis, XVI);
    }
    /* ludus solus renovatur: scintillae evolantes manent */
    (vacuum)lapis_ludum_exercere(&p->lapis.ludus, p->lapis.facies,
        p->hortus.lapides[p->spectatus].runa);
    memset(&p->manus, ZEPHYRUM, magnitudo(p->manus));
    p->ductus     = VERUM;
    p->perfectum  = FALSUM;
}

/* a lapide recedere. Facies semiducta non manet: longinqua littera
 * tota est */
interior vacuum
_recedere (
    HortusPictura* p)
{
    si (p->perfectum)
    {
        p->flos_lapis   = p->hortus.exercitus;
        p->flos_tempus  = -FLOS_MORA;
    }
    p->ductus = FALSUM;
    hortus_desinere(&p->hortus);
}

interior vacuum
_agere_aut_tangere (
    HortusPictura* p,
              b32  tactus)
{
    constans LapisLudus* l = &p->lapis.ludus;

    si (p->hortus.modus == HORTUS_AMBULAT)
    {
        si (!tactus)
        {
            _lapidem_adire(p);
        }
        redde;
    }
    si (p->perfectum && l->tempus > 1.2f)
    {
        _recedere(p);
    }
}

interior vacuum
_solum_tangere (
    HortusPictura* p)
{
    StereometriaVector d;
    StereometriaMatrix m;
                   f32 t;
                   f32 ex;
                   f32 ey;
                   i32 lapis;

    si (!p->oculus_notus || p->altitudo == ZEPHYRUM)
    {
        redde;
    }
    m = statua_oculi_matrix(&p->oculus);
    t = (f32)tan((f64)(p->oculus.campus * 0.5f * PI / 180.0f));
    ex  = ((f32)p->mus_x * 2.0f - (f32)p->latitudo) / (f32)p->altitudo
        * t;
    ey  = (1.0f - (f32)p->mus_y * 2.0f / (f32)p->altitudo) * t;
    d   = _v(m.e[ZEPHYRUM] * ex + m.e[I] * ey - m.e[II],
        m.e[IV] * ex + m.e[V] * ey - m.e[VI],
        m.e[VIII] * ex + m.e[IX] * ey - m.e[X]);
    lapis = hortus_lapidem_tangere(&p->hortus, p->oculus.locus.x,
        p->oculus.locus.y, p->oculus.locus.z, d.x, d.y, d.z);
    si (lapis != HORTUS_NULLUS && lapis == p->hortus.proximus)
    {
        _lapidem_adire(p);
        redde;
    }
    si (lapis != HORTUS_NULLUS || d.y < -0.02f)
    {
        t = d.y < -0.02f ? -p->oculus.locus.y / d.y : 0.0f;
        hortus_petere(&p->hortus, lapis, p->oculus.locus.x + d.x * t,
            p->oculus.locus.z + d.z * t);
    }
}

vacuum
hortus_eventum (
       HortusPictura* p,
    constans Eventus* e)
{
    b32 pressus;
    b32 solutus;

    (vacuum)ligamina_eventum_accipere(&p->ligamina, e);
    si (   p->automaton || (e->genus != EVENTUS_MUS_MOTUS
        && e->genus != EVENTUS_MUS_DEPRESSUS
        && e->genus != EVENTUS_MUS_LIBERATUS))
    {
        redde;
    }
    pressus    = e->genus == EVENTUS_MUS_DEPRESSUS
        && e->datum.mus.botton == MUS_SINISTER;
    solutus    = e->genus == EVENTUS_MUS_LIBERATUS
        && e->datum.mus.botton == MUS_SINISTER;
    p->mus_x   = e->datum.mus.x;
    p->mus_y   = e->datum.mus.y;
    p->baculo  = FALSUM;
    si (p->exit || p->velum > 0.5f)
    {
        redde;
    }
    si (p->hortus.modus == HORTUS_AMBULAT)
    {
        si (pressus && p->prope < 0.5f)
        {
            _solum_tangere(p);
        }
        redde;
    }
    si (pressus)
    {
        _agere_aut_tangere(p, VERUM);
    }
    si (   p->hortus.modus == HORTUS_EXERCET && p->ductus
        && !p->perfectum && p->oculus_notus)
    {
        lapis_scaenae_indicator(&p->lapis, &p->oculus, p->latitudo,
            p->altitudo, (f32)p->mus_x, (f32)p->mus_y, pressus,
            solutus);
    }
}

vacuum
hortus_notitia (
                HortusPictura* p,
    constans ModeramenNotitia* notitia)
{
    ligamina_notitiam_accipere(&p->ligamina, notitia);
}

vacuum
hortus_automaton_ponere (
    HortusPictura* p,
              b32  automaton)
{
    p->automaton = automaton;
}


/* ==================================================
 * Tempus
 * ================================================== */

/* elastrum sine oscillatione */
interior vacuum
_ad_metam (
    f32* valor,
    f32* celeritas,
    f32  meta,
    f32  vis,
    f32  secundae)
{
    f32 a = (meta - *valor) * vis * vis - *celeritas * 2.0f * vis;

    *celeritas  += a * secundae;
    *valor      += *celeritas * secundae;
}

/* lapides notos ordine adit et ducit */
interior vacuum
_automatum_agere (
    HortusPictura* p,
              f32  secundae)
{
    Hortus* h = &p->hortus;
       i32  k;

    si (h->modus == HORTUS_EXERCET)
    {
        si (p->ductus && !p->perfectum && p->prope > 0.8f)
        {
            lapis_manum_gradi(&p->manus, &p->lapis.ludus, secundae);
        }
        redde;
    }
    p->automati_mora += secundae;
    si (h->petit || p->automati_mora < 2.2f || h->notorum == ZEPHYRUM)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < HORTUS_LAPIDUM; k++)
    {
        i32 n = (p->automati_lapis + k) % HORTUS_LAPIDUM;

        si (h->lapides[n].notus)
        {
            p->automati_lapis  = n + I;
            p->automati_mora   = 0.0f;
            hortus_petere(h, n, 0.0f, 0.0f);
            redde;
        }
    }
}

interior vacuum
_exercitium_gradi (
    HortusPictura* p)
{
    LapisLudus* l = &p->lapis.ludus;

    si (p->hortus.modus != HORTUS_EXERCET)
    {
        redde;
    }
    si (!p->ductus)
    {
        si (p->prope > ACCESSUS)
        {
            _ducere(p, VERUM);
        }
        redde;
    }
    si (l->gradus == LAPIS_DISCITUR && !p->perfectum)
    {
        p->perfectum = VERUM;
        (vacuum)hortus_perficere(&p->hortus, p->eruditio);
        p->mutatum = VERUM;
    }
    si (p->perfectum && l->tempus > FINIS_MORA)
    {
        _recedere(p);
    }
}

interior vacuum
_iussa_curare (
    HortusPictura* p,
              f32  secundae)
{
             Ligamina* l = &p->ligamina;
               Hortus* h = &p->hortus;
    ModeramenIntentum  b = ligamina_baculus(l);
                  f32  x = ligamina_axis(l, ACTIO_SINISTRORSUM,
                      ACTIO_DEXTRORSUM, b.dextrorsum);
                  f32 y = ligamina_axis(l, ACTIO_SURSUM, ACTIO_DEORSUM,
                      -b.sursum);
                  b32 age     = ligamina_ictum(l, ACTIO_AGE);
                  b32 iterum  = ligamina_ictum(l, ACTIO_ITERUM);
                  b32 redi    = ligamina_ictum(l, ACTIO_REDI);

    si (b.dextrorsum * b.dextrorsum + b.sursum * b.sursum > 0.0625f)
    {
        p->baculo = VERUM;
    }
    si (h->modus == HORTUS_AMBULAT)
    {
        si (redi)
        {
            p->exit = VERUM;
            redde;
        }
        si (hortus_gradi(h, x, y, secundae))
        {
            _lapidem_adire(p);
        }
        alioquin si (age)
        {
            _agere_aut_tangere(p, FALSUM);
        }
        redde;
    }
    si (redi)
    {
        _recedere(p);
        redde;
    }
    si (iterum && p->ductus)
    {
        _ducere(p, p->perfectum);
        redde;
    }
    si (age && p->perfectum)
    {
        _agere_aut_tangere(p, FALSUM);
        redde;
    }
    si (p->ductus && !p->perfectum && !p->automaton)
    {
        lapis_ludi_baculus(&p->lapis.ludus, x, y, ligamina_tenta(l,
            ACTIO_AGE), secundae);
    }
}

vacuum
hortus_per_moderamen_ponere (
    HortusPictura* p,
              b32  per_moderamen)
{
    p->baculo = per_moderamen;
}

b32
hortum_agere (
    HortusPictura* p,
              s64  ms,
              i32  latitudo,
              i32  altitudo)
{
    f32 secundae = (f32)ms / 1000.0f;
    i32 gradus;
    i32 k;

    secundae     = secundae > PASSUS_MAXIMUS ? PASSUS_MAXIMUS
        : secundae;
    p->latitudo  = latitudo;
    p->altitudo  = altitudo;
    p->mundi     += secundae;
    piscina_vacare(p->quadri);
    si (p->parandae > ZEPHYRUM)
    {
        /* sub velo: facies lapidum novorum pinguntur */
        _facies_parare(p, PARVAE_PER_QUADRUM);
        redde VERUM;
    }
    p->velum = p->exit ? p->velum + secundae * VELI_CELERITAS
        : p->velum - secundae * VELI_CELERITAS * 0.6f;
    p->velum = p->velum < 0.0f ? 0.0f : p->velum;
    si (p->exit)
    {
        redde p->velum < 1.0f;
    }
    si (p->automaton)
    {
        _automatum_agere(p, secundae);
    }
    _iussa_curare(p, secundae);
    _exercitium_gradi(p);
    lapis_scaenam_gradi(&p->lapis, secundae);
    gradus = (i32)(secundae / 0.02f) + I;
    per (k = ZEPHYRUM; k < gradus; k++)
    {
        f32 t = secundae / (f32)gradus;

        _ad_metam(&p->prope, &p->prope_celeritas, p->hortus.modus
            == HORTUS_EXERCET ? 1.0f : 0.0f, 3.4f, t);
        _ad_metam(&p->retro, &p->retro_celeritas, p->hortus.modus
            == HORTUS_EXERCET && p->perfectum
            && p->lapis.ludus.tempus > 0.35f ? 1.0f : 0.0f, 2.6f, t);
    }
    {
        f32 v = 1.0f - (f32)exp((f64)(secundae * -6.0f));
        f32 c = (f32)sqrt((f64)(p->hortus.vx * p->hortus.vx
            + p->hortus.vz * p->hortus.vz));

        p->visus.x  += (p->hortus.x - p->visus.x) * v;
        p->visus.z  += (p->hortus.z - p->visus.z) * v;
        p->cursus   += secundae * (c > 0.6f ? 0.35f + c / 8.0f : 1.0f);
    }
    si (p->flos_lapis != HORTUS_NULLUS)
    {
        f32 ante = p->flos_tempus;

        p->flos_tempus += secundae;
        si (ante < 0.0f && p->flos_tempus >= 0.0f)
        {
            lapis_scaenae_sonare(&p->lapis, LAPIDIS_SONUS_COLLIGIT,
                1.0f, 0.0f);
        }
        si (p->flos_tempus > FLOS_TEMPUS)
        {
            p->flos_lapis = HORTUS_NULLUS;
        }
    }
    redde VERUM;
}

b32
hortum_mutatum (
    HortusPictura* p)
{
    b32 mutatum = p->mutatum;

    p->mutatum = FALSUM;
    redde mutatum;
}

constans Hortus*
hortus_status (
    constans HortusPictura* p)
{
    redde &p->hortus;
}


/* ==================================================
 * Oculus
 * ================================================== */

interior StatuaOculus
_oculus (
    constans HortusPictura* p,
                       i32  latitudo,
                       i32  altitudo)
{
                   f32 ratio = altitudo > ZEPHYRUM ? (f32)latitudo
                       / (f32)altitudo : 1.0f;
    StereometriaVector locus = _v(p->visus.x * 0.94f, 4.7f, p->visus.z
        + 7.6f);
    StereometriaVector meta  = _v(p->visus.x, 1.15f, p->visus.z - 1.6f);
    StereometriaVector d;
          StatuaOculus o;

    si (p->spectatus != HORTUS_NULLUS)
    {
        StereometriaVector l = _locus_lapidis(p, p->spectatus);
        f32 longe = lapis_scaenae_distantia(OCULI_CAMPUS, ratio,
            PARS_FACIEI);
        f32 r     = ratio < 1.0f ? ratio : 1.0f;

        locus = stereometria_miscere(locus, stereometria_miscere(
            _v(l.x, LAPIS_FACIEI_Y, l.z + longe), _v(l.x - 0.55f, 1.55f,
            l.z + 4.55f / r), p->retro), p->prope);
        meta  = stereometria_miscere(meta, stereometria_miscere(_v(l.x,
            LAPIS_FACIEI_Y, l.z), _v(l.x, 1.42f, l.z), p->retro),
            p->prope);
    }
    memset(&o, ZEPHYRUM, magnitudo(o));
    o.locus  = locus;
    d        = stereometria_subtrahere(meta, locus);
    o.gyrus  = (f32)atan2((f64)d.x, (f64)-d.z) * 180.0f / PI;
    o.inclinatio   = (f32)atan2((f64)-d.y, sqrt((f64)(d.x * d.x + d.z
        * d.z))) * 180.0f / PI;
    o.campus       = OCULI_CAMPUS;
    o.prope        = 0.05f;
    o.illuminatum  = VERUM;
    o.lux          = _v(-0.62f, 0.60f, 0.72f);
    redde o;
}


/* ==================================================
 * Locare
 * ================================================== */

interior vacuum
_lapides_locare (
    HortusPictura* p,
    StatuaLocatae* index)
{
    b32 katakana = FALSUM;
    i32 k;
    i32 j;

    per (k = HORTUS_LAPIDUM / II; k < HORTUS_LAPIDUM; k++)
    {
        katakana = katakana || p->hortus.lapides[k].notus;
    }
    per (k = ZEPHYRUM; k < HORTUS_LAPIDUM; k++)
    {
        constans HortusLapis* l = &p->hortus.lapides[k];
                         i32  florum = l->exercitia < HORTUS_FLORUM
                             ? l->exercitia : HORTUS_FLORUM;

        si (!l->notus)
        {
            /* sedes vacua; scriptura nondum coepta latet */
            si (k < HORTUS_LAPIDUM / II || katakana)
            {
                f32 a = (f32)k * 1.7f;

                natura_locare(index, &p->sedes[ZEPHYRUM], l->x, 0.0f,
                    l->z, a, 0.62f);
                natura_locare(index, &p->sedes[I], l->x + 0.2f
                    * (f32)cos((f64)a), 0.035f, l->z + 0.16f
                    * (f32)sin((f64)a), a + 1.0f, 0.40f);
            }
            perge;
        }
        forma_locanda_addere(index, &p->saxa[l->runa % SAXORUM_FORMAE],
            l->x, 0.0f, l->z, 0.0f);
        si (k == p->spectatus && p->hortus.modus == HORTUS_EXERCET)
        {
            lapis_statuae_tegulas_locare(&p->lapis.lapis, index, l->x,
                0.0f, l->z, 0.0f);
        }
        alioquin si (p->facies[k].forma.statua)
        {
            forma_locanda_addere(index, &p->facies[k].forma, l->x, 0.0f,
                l->z, 0.0f);
        }
        si (   l->z < p->visus.z - FLORES_LONGE
            || l->z > p->visus.z + X)
        {
            florum = ZEPHYRUM;
        }
        per (j = ZEPHYRUM; j < florum; j++)
        {
            f32 x;
            f32 z;
            f32 s;
            i32 color;

            hortus_florem(l, j, &x, &z, &color, &s);
            si (   j + I        == florum && k == p->flos_lapis
                && l->exercitia <= HORTUS_FLORUM)
            {
                /* flos novus: paulum ultra magnitudinem, deinde ad
                 * eam */
                f32 t = p->flos_tempus / FLOS_TEMPUS;

                si (t <= 0.0f)
                {
                    perge;
                }
                s *= t < 0.6f ? 1.18f * _lenis(t / 0.6f) : 1.18f - 0.18f
                    * _lenis((t - 0.6f) / 0.4f);
            }
            alioquin si (   j + I == florum && k == p->spectatus
                         && p->hortus.modus == HORTUS_EXERCET
                         && p->perfectum)
            {
                perge;               /* post reditum crescet */
            }
            natura_locare(index, &p->flores[color], l->x + x, 0.0f, l->z
                + z, (f32)j * 1.3f, s);
        }
    }
}

interior vacuum
_naturam_locare (
    HortusPictura* p,
    StatuaLocatae* index)
{
    s32 cx = (s32)floor((f64)(p->visus.x / HERBARUM_CELLA));
    s32 cz = (s32)floor((f64)((p->visus.z - 3.0f) / HERBARUM_CELLA));
    s32 x;
    s32 z;
    i32 k;

    forma_locanda_addere(index, &p->solum, 0.0f, 0.0f, 0.0f, 0.0f);
    per (k = ZEPHYRUM; k < ARBORUM; k++)
    {
        constans Res* r = &p->arbores[k];

        forma_locanda_addere(index, &p->natura.arbores[r->forma], r->x,
            _altitudo_soli(r->x, r->z) - 0.1f, r->z, r->angulus);
    }
    per (k = ZEPHYRUM; k < SAXORUM; k++)
    {
        constans Res* r = &p->rupes[k];

        natura_saxum_locare(&p->natura, index, r->x, r->z, r->angulus,
            r->scala);
    }
    per (k = ZEPHYRUM; k < FRUTICUM; k++)
    {
        constans Res* r = &p->virgulta[k];

        natura_locare(index, &p->frutices[r->forma], r->x, 0.0f, r->z,
            r->angulus, r->scala);
    }
    per (k = ZEPHYRUM; k < SEMITAE_LAPIDUM; k++)
    {
        constans Res* r = &p->lapilli[k];

        natura_locare(index, &p->lamina, r->x, 0.0f, r->z, r->angulus,
            r->scala);
    }
    per (z = -HERBARUM_LATUS / II; z <= HERBARUM_LATUS / II; z++)
    {
        per (x = -HERBARUM_LATUS / II; x <= HERBARUM_LATUS / II; x++)
        {
            s32 i   = cx + x;
            s32 j   = cz + z;
            f32 px  = ((f32)i + _sors(i, j, I)) * HERBARUM_CELLA;
            f32 pz  = ((f32)j + _sors(i, j, II)) * HERBARUM_CELLA;
            f32 dx  = px - p->visus.x;
            f32 dz  = pz - p->visus.z + 3.0f;
            f32 d  = (f32)sqrt((f64)(dx * dx + dz * dz))
                / (HERBARUM_CELLA * (f32)HERBARUM_LATUS * 0.5f);
            f32 s  = 0.6f + 0.7f * _sors(i, j, III);

            /* in ora parva fit, ne subito appareat; semita nuda */
            si (   d >= 1.0f || (px > -1.25f && px < 1.25f)
                || _sors(i, j, IV) < 0.12f || px < -21.0f
                || px > 21.0f || pz > 14.0f)
            {
                perge;
            }
            s *= d > 0.8f ? (1.0f - d) * 5.0f : 1.0f;
            natura_locare(index, &p->natura.herbae[(i32)(_sors(i, j, V)
                * ((f32)NATURAE_HERBARUM - 0.01f))], px, 0.0f, pz,
                _sors(i, j, VI) * 6.0f, s);
        }
    }
}

/* dum lapis ducitur, persona iuxta eum stat et spectat */
interior vacuum
_personam_locare (
    HortusPictura* p,
    StatuaLocatae* index)
{
       FiguraLusoris* g = _figura(p);
     constans Hortus* h = &p->hortus;
                 f32  c = (f32)sqrt((f64)(h->vx * h->vx + h->vz
                     * h->vz)) / 3.0f;
                 f32 x = h->x;
                 f32 z = h->z;
                 f32 a = h->angulus;

    si (!g)
    {
        redde;
    }
    si (p->spectatus != HORTUS_NULLUS && p->prope > 0.002f)
    {
        StereometriaVector l = _locus_lapidis(p, p->spectatus);
                       f32 t = _lenis(p->prope * 1.6f);

        f32 ratio  = p->altitudo > ZEPHYRUM ? (f32)p->latitudo
            / (f32)p->altitudo : 1.6f;
        f32 foris  = PERSONA_EXTRA + ratio
            * (f32)tan((f64)(OCULI_CAMPUS * 0.5f * PI / 180.0f))
            * (lapis_scaenae_distantia(OCULI_CAMPUS, ratio,
                PARS_FACIEI) + 0.05f);
        f32 latus  = foris + (PERSONA_IUXTA - foris) * p->retro;

        /* dum ducitur extra imaginem tota, ne margo eam secet; littera
         * perfecta ad saxum accedit, paulum retro: umbra faciem non
         * tangit */
        x += (l.x - latus - x) * t;
        z += (l.z - 0.05f - z) * t;
        a += (1.3f - a) * t;
    }
    c = c > 1.0f ? 1.0f : c;
    statua_positura_mixta(g->forma.statua, g->quies, p->cursus,
        g->cursus, p->cursus, c, g->forma.matrices);
    forma_locanda_addere(index, &g->forma, x, 0.0f, z, a);
}


/* ==================================================
 * Pingere
 * ================================================== */

/* sonus super lapidem proximum: hic scitur, ergo videtur */
interior vacuum
_vocem_proximi_pingere (
    HortusPictura* p,
              i32  latitudo,
              i32  altitudo)
{
                   i32 k = p->hortus.proximus;
                   f32 c[IV];
                   f32 x;
                   f32 y;
                   f32 longe;
                   f32 vis = 1.0f - _lenis(p->prope * 3.0f);
    StereometriaVector l;

    si (k == HORTUS_NULLUS || vis <= 0.01f)
    {
        redde;
    }
    l = _locus_lapidis(p, k);
    si (   !statua_oculus_proicere(&p->oculus, latitudo, altitudo,
            _v(l.x, 2.55f + 0.03f * (f32)sin((f64)(p->mundi * 2.0f)),
            l.z), &x, &y, &longe)
        || !titulum_schirmi_parare(&p->tituli, &p->facies[k].vox,
            p->facies[k].sonus, altitudo / XVIII))
    {
        redde;
    }
    titulum_schirmi_taenia(&p->tituli, &p->facies[k].vox, x, y, 1.0f,
        0.42f * vis);
    _colorem(c, 1.0f, 0.93f, 0.74f, vis);
    titulum_schirmi_pingere(&p->tituli, &p->facies[k].vox, x, y, 1.0f,
        c);
}

/* pro persona sine figura: lumen quod ambulat */
interior vacuum
_lumen_pingere (
    HortusPictura* p,
              i32  latitudo,
              i32  altitudo)
{
    f32 c[IV];
    f32 x;
    f32 y;
    f32 longe;
    f32 r;

    si (   _figura(p) || !statua_oculus_proicere(&p->oculus, latitudo,
        altitudo, _v(p->hortus.x, 1.0f + 0.08f * (f32)sin((f64)(p->mundi
        * 2.6f)), p->hortus.z), &x, &y, &longe))
    {
        redde;
    }
    r = (f32)altitudo * 0.5f / longe;
    _colorem(c, 1.0f, 0.76f, 0.40f, 0.8f * (1.0f - _lenis(p->prope
        * 2.0f)));
    imagines_schirmi_rectangulum(&p->imagines, p->lapis.halo, x - r, y
        - r, r * 2.0f, r * 2.0f, c, VERUM);
}

interior vacuum
_monita_pingere (
    HortusPictura* p,
              i32  latitudo,
              i32  altitudo)
{
    constans LapisLudus* l        = &p->lapis.ludus;
                    b32  exercet  = p->hortus.modus == HORTUS_EXERCET;
                    i32  petitum  = (i32)p->monitum;
                    f32  meta     = 0.0f;
                    f32  c[IV];
         TitulusSchirmi* t;
                    i32  claves;

    si (p->hortus.notorum == ZEPHYRUM)
    {
        petitum  = MONITUM_VACUUS;
        meta     = 1.0f;
    }
    alioquin si (exercet && p->perfectum)
    {
        petitum  = p->baculo ? MONITUM_PERGE_BACULO : MONITUM_PERGE;
        meta     = l->tempus > 1.6f ? 1.0f : 0.0f;
    }
    alioquin si (exercet)
    {
        petitum  = p->baculo ? MONITUM_DUC_BACULO : MONITUM_DUC;
        meta     = p->ductus && !l->scalprum.incidit
            && l->scalprum.tractus == ZEPHYRUM ? 1.0f : 0.0f;
    }
    alioquin si (p->hortus.proximus != HORTUS_NULLUS)
    {
        petitum  = p->baculo ? MONITUM_AGE_BACULO : MONITUM_AGE;
        meta     = 1.0f;
    }
    alioquin si (p->intrat)
    {
        petitum  = MONITUM_SALVE;
        meta     = p->hortus.z > 2.0f ? 1.0f : 0.0f;
    }
    si (petitum != p->monitum)
    {
        meta = 0.0f;
        si (p->moniti_vis <= 0.02f)
        {
            p->monitum = petitum;
        }
    }
    p->moniti_vis  += (meta - p->moniti_vis) * 0.16f;
    t              = &p->monita[p->monitum];
    si (titulum_schirmi_parare(&p->tituli, t,
        TEXTUS_MONITORUM[p->monitum], altitudo / XXVI))
    {
        f32 scala = (f32)t->latitudo > 0.94f * (f32)latitudo ? 0.94f
            * (f32)latitudo / (f32)t->latitudo : 1.0f;

        titulum_schirmi_taenia(&p->tituli, t, (f32)latitudo * 0.5f,
            (f32)altitudo * 0.045f, scala, 0.52f * p->moniti_vis);
        _colorem(c, 0.98f, 0.95f, 0.86f, p->moniti_vis);
        titulum_schirmi_pingere(&p->tituli, t, (f32)latitudo * 0.5f,
            (f32)altitudo * 0.045f, scala, c);
    }
    claves = p->hortus.notorum == ZEPHYRUM
        ? (p->baculo ? CLAVES_VACUI_BACULO : CLAVES_VACUI)
        : exercet ? (p->baculo ? CLAVES_DUCENTIS_BACULO
        : CLAVES_DUCENTIS) : (p->baculo ? CLAVES_AMBULANTIS_BACULO
        : CLAVES_AMBULANTIS);
    t = &p->claves[claves];
    si (titulum_schirmi_parare(&p->tituli, t, TEXTUS_CLAVIUM[claves],
        altitudo / XXXVI))
    {
        f32 x = (f32)latitudo - (f32)t->latitudo * 0.5f - (f32)altitudo
            * 0.015f;

        titulum_schirmi_taenia(&p->tituli, t, x, (f32)altitudo * 0.975f,
            1.0f, 0.42f);
        _colorem(c, 0.98f, 0.96f, 0.90f, 0.92f);
        titulum_schirmi_pingere(&p->tituli, t, x, (f32)altitudo
            * 0.975f, 1.0f, c);
    }
    si (   !exercet && titulum_schirmi_parare(&p->tituli, &p->numerus,
        p->textus_numeri, altitudo / XXXVI))
    {
        f32 x = (f32)p->numerus.latitudo * 0.5f + (f32)altitudo
            * 0.015f;

        titulum_schirmi_taenia(&p->tituli, &p->numerus, x, (f32)altitudo
            * 0.975f, 1.0f, 0.42f);
        _colorem(c, 1.0f, 0.90f, 0.66f, 0.95f);
        titulum_schirmi_pingere(&p->tituli, &p->numerus, x,
            (f32)altitudo * 0.975f, 1.0f, c);
    }
}

b32
hortum_pingere (
    HortusPictura* p,
    StatuaLocatae* index,
              i32  latitudo,
              i32  altitudo)
{
    StatuaPictrixLux lux = natura_lux(p->mundi);
                 b32 bene;
                 f32 c[IV];

    p->oculus               = _oculus(p, latitudo, altitudo);
    p->oculus_notus         = VERUM;
    lux.umbrarum_distantia  = 26.0f;
    si (p->hortus.modus == HORTUS_EXERCET)
    {
        /* facies ostensa aut modo renovata tota simul; aliter paucae */
        (vacuum)lapis_scaenam_ferre(&p->lapis, p->sp,
            p->lapis.ludus.tempus < 0.1f ? LAPIS_TEGULARUM : XII);
    }
    statua_locatae_vacare(index);
    _naturam_locare(p, index);
    _lapides_locare(p, index);
    _personam_locare(p, index);
    lapis_scaenae_particulas_locare(&p->lapis, index);
    bene = statua_locatae_parare(index, p->sp) == ZEPHYRUM;
    statua_locatae_sphaeras_supplere(index, p->sp);
    bene = statua_locatae_scaenam_pingere(index, p->sp, &p->oculus,
        ZEPHYRUM, ZEPHYRUM, latitudo, altitudo, &lux, NIHIL) && bene;
    si (imagines_schirmi_incipere(&p->imagines, latitudo, altitudo))
    {
        PictrixTextura nulla;

        nulla.ansa = ZEPHYRUM;
        si (p->hortus.modus == HORTUS_EXERCET)
        {
            lapis_scaenam_illustrare(&p->lapis, &p->oculus);
            si (p->perfectum)
            {
                lapis_scaenae_vocem_pingere(&p->lapis, &p->oculus,
                    latitudo, altitudo);
            }
        }
        _lumen_pingere(p, latitudo, altitudo);
        _vocem_proximi_pingere(p, latitudo, altitudo);
        _monita_pingere(p, latitudo, altitudo);
        si (p->velum > 0.0f)
        {
            _colorem(c, 0.06f, 0.05f, 0.04f, _lenis(p->velum));
            imagines_schirmi_rectangulum(&p->imagines, nulla, 0.0f,
                0.0f, (f32)latitudo, (f32)altitudo, c, FALSUM);
        }
    }
    redde bene;
}
