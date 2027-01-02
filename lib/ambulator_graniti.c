/* ambulator_graniti.c - vide ambulator_graniti.h */

#include "ambulator_graniti.h"
#include "genitor.h"
#include "genitor_acus_graniti.h"
#include "genitor_circus_graniti.h"
#include "genitor_strues_graniti.h"
#include "genitor_tholus_graniti.h"
#include "mathematica.h"
#include "opifices.h"
#include "statua_copia.h"
#include <math.h>
#include <string.h>

#define PEDES_PER_UNITATEM  2.0f

#define SEPULTUM       3.0f    /* pes sub solo infimo */
#define VENTER         1.08f   /* ora inaequalis ultra semiaxem */
#define ORA_VESTIGII   1.0f
#define PUNCTA         XVI     /* dimidium lateris exploratum */
#define EMINENTIA      12.0f   /* crista saltem tanto supra montem */
#define PARS_ABSCISSA  0.5f
#define VIAE_LATERA    XXIV    /* latera explorata */
#define ACCESSUS       VIII    /* gradus extra oram, binae unitates */
#define ACCESSUS_PRETIUM 0.5f
/* dorsum tholum linquit in hac parte radii, hac parte altitudinis
 * (genitor_tholus_graniti.c, profilum ordinarium) */
#define DORSI_INITIUM  0.45f
#define DORSI_SUMMUM   0.913f
#define DORSI_ORA      3.0f    /* tanto ante oram terram tangit */
#define CLIVUS_MINIMUS 0.5f
#define CLIVUS_SUMMUS  3.0f
#define TABULAE_LATUS  CXXIX
/* profilum ordinarium genitoris (convexitas 0.45, planities 0.15) */
#define PROFILI_POTENTIA  2.79
#define PROFILI_ALTERA    1.2625
#define PLANTAE_AB_ORA    2.0f
#define VIAE_ANGULUS      0.4     /* radiantes, utrimque */

#define ACUUM_ORA      11.0f   /* vestigium ultra columnas */
#define COLUMNA        30.0f   /* pedes */

/* STRUES */
#define STRUIS_ORA        5.0f    /* saxa iacentia */
#define STRUIS_EMINENTIA  9.0f    /* supra solum summum */
#define STRUIS_CLIVUS     16.0f   /* solum sub ea: ne ultra cadat */
#define STRUIS_PILA       26.0f   /* pedes: longitudo per pilam */
#define STRUIS_ALTA       50.0f   /* genitor altiorem non facit */
#define RUINA_STRUIS      0.7f

/* CIRCI: lacus est lacus insulae; labrum supra eum, quod foris ad solum
 * descendit */
#define CIRCI_AQUA        0.7f    /* genitor: aqua tanto sub labro */
#define CIRCI_LIMEN       9.0f    /* unitates: pelvim terrae tegit */
#define CIRCI_LIMEN_SUMMUM  30.0f
#define CIRCI_CRISTA_PARS 0.88f   /* crista vera, pars altitudinis */
#define CIRCI_ANGULI      LXXII
#define CIRCI_GRADUS      2.0f
#define CIRCI_ULTRA       2.1f    /* radii cristae: longius numquam */
#define CIRCI_LACUS       1.0f

#define CRUSTAE        2.0f    /* paucae et crassae */
#define CRASSITUDO     9.0f    /* pedes: crustae a longe legendae */
#define CICATRICES     0.85f
#define RUINA_THOLI    0.6f
#define PISCINA_LABORIS ((memoriae_index)VIII * MXXIV * MXXIV)
#define PISCINA_LOCI    ((memoriae_index)XVI * MXXIV)

/* solum sub ellipsi: infimum et summum */
interior vacuum
_solum_explorare (
    constans AmbulatorSchistiLocus* q,
            constans TerrenumRegio* regio,
                               f32* imum,
                               f32* summum)
{
    s32 i;
    s32 k;

    *imum    = q->solum;
    *summum  = q->solum;
    per (k = -PUNCTA; k <= PUNCTA; k++)
    {
        per (i = -PUNCTA; i <= PUNCTA; i++)
        {
            f32 u = (f32)k / (f32)PUNCTA * q->semilonga;
            f32 v = (f32)i / (f32)PUNCTA * q->dextra;
            f32 h;

            si (k * k + i * i > PUNCTA * PUNCTA)
            {
                perge;
            }
            h = terrenum_altitudo(regio,
                q->x + q->cursus_x * u - q->cursus_z * v,
                q->z + q->cursus_z * u + q->cursus_x * v);
            *imum    = h < *imum ? h : *imum;
            *summum  = h > *summum ? h : *summum;
        }
    }
}

/* latus quo ascendatur: ubi dorsum a crista ad montem lenissime cadit
 * et solum extra oram lene est; tholo dimidio numquam per planum
 * sectum.
 * Gradus in axibus genitoris (x = dextra, z = contra cursum) */
interior vacuum
_viam_eligere (
             AmbulatorSchistiLocus* q,
            constans TerrenumRegio* regio)
{
    f32 pretium = 1.0e9f;
    s32 k;

    q->via     = 360.0f;
    q->clivus  = CLIVUS_SUMMUS;

    per (k = I; k <= VIAE_LATERA; k++)
    {
        f32 gradus  = (f32)k * 360.0f / (f32)VIAE_LATERA;
        f64 a       = (f64)gradus * 0.017453292519943295;
        f32 x       = (f32)mathematica_cosinus(a);
        f32 z       = (f32)mathematica_sinus(a);
        f32 r;
        f32 prior     = 0.0f;
        f32 accessus  = 0.0f;
        f32 clivus    = 0.0f;
        s32 i;

        si (q->genus == ORBIS_LOCUS_DIMIDIUS && z > -0.3f)
        {
            perge;
        }
        r = 1.0f / (f32)sqrt((f64)(x * x / (q->dextra * q->dextra)
            + z * z / (q->semilonga * q->semilonga)));
        per (i = ZEPHYRUM; i <= ACCESSUS; i++)
        {
            f32 v = x * (r + (f32)i * 2.0f);
            f32 u = -z * (r + (f32)i * 2.0f);
            f32 h = terrenum_altitudo(regio,
                q->x + q->cursus_x * u - q->cursus_z * v,
                q->z + q->cursus_z * u + q->cursus_x * v);

            si (i == ZEPHYRUM)
            {
                f32 v_r = (r - ORA_VESTIGII) / VENTER;

                clivus = (q->pes + q->altitudo * DORSI_SUMMUM - h)
                    / (v_r * (1.0f - DORSI_INITIUM) - DORSI_ORA);
            }
            alioquin
            {
                f32 d = (h > prior ? h - prior : prior - h) * 0.5f;

                accessus = d > accessus ? d : accessus;
            }
            prior = h;
        }
        clivus = clivus < CLIVUS_MINIMUS ? CLIVUS_MINIMUS : clivus;
        clivus = clivus > CLIVUS_SUMMUS ? CLIVUS_SUMMUS : clivus;
        si (clivus + accessus * ACCESSUS_PRETIUM < pretium)
        {
            pretium    = clivus + accessus * ACCESSUS_PRETIUM;
            q->via     = gradus;
            q->clivus  = clivus;
        }
    }
}

/* CIRCUS: locus -> parametra. 'solum' lacum tenet, 'pes' humum
 * genitoris */
interior vacuum
_valorem_ponere (
      constans Genitor* g,
        GenitorPetitio* petitio,
    constans character* titulus,
                   f32  valor);

interior vacuum
_circum_petere (
    constans AmbulatorSchistiLocus* q,
                    GenitorPetitio* petitio)
{
    constans Genitor* genitor  = genitor_circus_graniti();
                 f32  limen    = q->solum - q->pes + CIRCI_AQUA;

    genitor_petitio_ordinaria(genitor, petitio);
    petitio->semen = q->semen;
    _valorem_ponere(genitor, petitio, "latitudo", q->longitudo
        * PEDES_PER_UNITATEM);
    _valorem_ponere(genitor, petitio, "limen", limen
        * PEDES_PER_UNITATEM);
    _valorem_ponere(genitor, petitio, "murus", (q->altitudo
        / CIRCI_CRISTA_PARS - limen) * PEDES_PER_UNITATEM);
    _valorem_ponere(genitor, petitio, "lacus", CIRCI_LACUS);
}

/* ubi latus exterius in solum intrat, per angulum (ut 'ora', sed
 * unitates). Redde: solum infimum sub petra */
interior f32
_circum_explorare (
    constans AmbulatorSchistiLocus* q,
            constans TerrenumRegio* regio,
                               s32  angulorum,
                               f32* radii)
{
    GenitorPetitio petitio;
               f32 imum = q->solum;
               s32 k;

    _circum_petere(q, &petitio);
    per (k = ZEPHYRUM; k < angulorum; k++)
    {
        f64 a      = (f64)k * 6.283185307179586 / (f64)angulorum;
        f32 v      = (f32)mathematica_cosinus(a);
        f32 u      = (f32)mathematica_sinus(a);
        b32 foris  = VERUM;
        f32 r;

        radii[k] = 0.0f;
        per (r = q->longitudo * 0.5f * CIRCI_ULTRA;
            r > q->longitudo * 0.35f; r -= CIRCI_GRADUS)
        {
            f32 h = terrenum_altitudo(regio,
                q->x + (q->cursus_x * u - q->cursus_z * v) * r,
                q->z + (q->cursus_z * u + q->cursus_x * v) * r);

            /* fundus petrae: ubi est, solum altius sit */
            si (genitor_circus_graniti_extra(&petitio,
                    stereometria_vector(v * r, 0.1f, -u * r)) < 0.0f)
            {
                imum = h < imum ? h : imum;
            }
            si (   foris && genitor_circus_graniti_extra(&petitio,
                    stereometria_vector(v * r, h > q->pes ? h
                        - q->pes : 0.1f, -u * r)) < 0.0f)
            {
                radii[k]  = r + CIRCI_GRADUS;
                foris     = FALSUM;
            }
        }
    }
    redde imum;
}

/* labrum descendat donec solum undique supra pedem sit */
interior b32
_circum_ponere (
             AmbulatorSchistiLocus* q,
         constans OrbisInsulaLocus* locus,
            constans TerrenumRegio* regio)
{
    f32 radii[CIRCI_ANGULI];
    f32 limen = CIRCI_LIMEN;
    s32 k;

    q->longitudo  = locus->longitudo;
    q->solum      = locus->imum;
    per (;;)
    {
        f32 imum;

        q->pes       = q->solum + CIRCI_AQUA - limen;
        q->altitudo  = q->solum + locus->altitudo - q->pes;
        imum         = _circum_explorare(q, regio, CIRCI_ANGULI, radii);
        si (imum >= q->pes)
        {
            frange;
        }
        si (limen >= CIRCI_LIMEN_SUMMUM)
        {
            redde FALSUM;
        }
        limen += q->pes - imum + 0.5f;
        limen = limen > CIRCI_LIMEN_SUMMUM ? CIRCI_LIMEN_SUMMUM : limen;
    }
    q->semilonga = 0.0f;
    per (k = ZEPHYRUM; k < CIRCI_ANGULI; k++)
    {
        q->semilonga = radii[k] > q->semilonga ? radii[k]
            : q->semilonga;
    }
    q->semilonga  += ORA_VESTIGII;
    q->dextra     = q->semilonga;
    q->sinistra   = -q->semilonga;
    q->valet      = VERUM;
    redde q->semilonga > locus->longitudo * 0.4f;
}

b32
ambulator_graniti_locum_ponere (
    constans OrbisInsulaLocus* locus,
       constans TerrenumRegio* regio,
        AmbulatorSchistiLocus* exitus)
{
    AmbulatorSchistiLocus q;
                      f32 imum;
                      f32 summum;
                      f32 crista;

    si (   !locus || !regio || !exitus
        || (locus->genus != ORBIS_LOCUS_THOLUS
            && locus->genus != ORBIS_LOCUS_DIMIDIUS
            && locus->genus != ORBIS_LOCUS_ACUS
            && locus->genus != ORBIS_LOCUS_STRUES
            && locus->genus != ORBIS_LOCUS_CIRCUS))
    {
        redde FALSUM;
    }
    memset(&q, ZEPHYRUM, magnitudo(q));
    q.genus   = locus->genus;
    q.semen   = locus->semen;
    q.x       = locus->x;
    q.z       = locus->z;
    q.ovatus  = VERUM;
    /* genitor: longior secundum x (dextra), planum sectum aut apertura
     * ad +z, id est contra cursum */
    si (   q.genus == ORBIS_LOCUS_DIMIDIUS
        || q.genus == ORBIS_LOCUS_CIRCUS)
    {
        q.cursus_x = -locus->cursus_x;
        q.cursus_z = -locus->cursus_z;
    }
    alioquin
    {
        q.cursus_x = locus->cursus_z;
        q.cursus_z = -locus->cursus_x;
    }
    si (q.genus == ORBIS_LOCUS_CIRCUS)
    {
        si (!_circum_ponere(&q, locus, regio))
        {
            redde FALSUM;
        }
        *exitus = q;
        redde VERUM;
    }
    q.longitudo  = locus->latitudo;
    q.semilonga  = locus->latitudo * 0.5f * VENTER + ORA_VESTIGII;
    q.dextra     = locus->longitudo * 0.5f * VENTER + ORA_VESTIGII;
    si (q.genus == ORBIS_LOCUS_ACUS)
    {
        q.semilonga  = locus->latitudo * 0.5f + ACUUM_ORA;
        q.dextra     = locus->longitudo * 0.5f + ACUUM_ORA;
    }
    si (q.genus == ORBIS_LOCUS_STRUES)
    {
        q.semilonga  = locus->latitudo * 0.5f + STRUIS_ORA;
        q.dextra     = locus->longitudo * 0.5f + STRUIS_ORA;
    }
    q.sinistra  = -q.dextra;
    q.solum     = terrenum_altitudo(regio, q.x, q.z);
    _solum_explorare(&q, regio, &imum, &summum);
    q.pes   = imum - SEPULTUM;
    crista  = locus->imum + locus->altitudo;
    si (   q.genus == ORBIS_LOCUS_STRUES
        && crista < summum + STRUIS_EMINENTIA)
    {
        /* strues parva cum colle suo surgit */
        crista = summum + STRUIS_EMINENTIA;
    }
    q.altitudo  = crista - q.pes;
    si (q.genus == ORBIS_LOCUS_STRUES ? summum - imum > STRUIS_CLIVUS
            || q.altitudo > STRUIS_ALTA : crista < summum + EMINENTIA)
    {
        redde FALSUM;
    }
    si (q.genus != ORBIS_LOCUS_ACUS && q.genus != ORBIS_LOCUS_STRUES)
    {
        _viam_eligere(&q, regio);
    }
    q.valet = VERUM;
    *exitus = q;
    redde VERUM;
}

b32
ambulator_graniti_solum_dare (
    AmbulatorSchistiLocus* locus,
   constans TerrenumRegio* regio,
                  Piscina* piscina)
{
    f32* ora;
    s32  k;

    si (!locus || !regio || !piscina)
    {
        redde FALSUM;
    }
    si (   locus->genus == ORBIS_LOCUS_ACUS
        || locus->genus == ORBIS_LOCUS_STRUES)
    {
        /* vestigium totum nudum: fragmenta ubique iacent */
        locus->regio = regio;
        redde VERUM;
    }
    si (   locus->genus != ORBIS_LOCUS_THOLUS
        && locus->genus != ORBIS_LOCUS_CIRCUS)
    {
        redde VERUM;
    }
    ora     = (f32*)piscina_allocare(piscina,
        (memoriae_index)AMBULATOR_SCHISTI_ORAE * magnitudo(f32));
    si (!ora)
    {
        redde FALSUM;
    }
    si (locus->genus == ORBIS_LOCUS_CIRCUS)
    {
        (vacuum)_circum_explorare(locus, regio, AMBULATOR_SCHISTI_ORAE,
            ora);
        per (k = ZEPHYRUM; k < AMBULATOR_SCHISTI_ORAE; k++)
        {
            ora[k] = (ora[k] + PLANTAE_AB_ORA) / locus->semilonga;
            ora[k] = ora[k] > 1.0f ? 1.0f : ora[k];
        }
        locus->ora = ora;
        redde VERUM;
    }
    per (k = ZEPHYRUM; k < AMBULATOR_SCHISTI_ORAE; k++)
    {
        f64 a = (f64)k * 6.283185307179586
            / (f64)AMBULATOR_SCHISTI_ORAE;
        f32 r = (f32)mathematica_cosinus(a) * locus->dextra;
        f32 p = (f32)mathematica_sinus(a) * locus->semilonga;
        f32 pars;

        per (pars = 1.0f; pars > 0.35f; pars -= 0.02f)
        {
            f32 h = locus->altitudo * (f32)mathematica_potentia(1.0
                - mathematica_potentia((f64)pars, PROFILI_POTENTIA),
                1.0 / PROFILI_ALTERA);

            si (h > terrenum_altitudo(regio, locus->x + (locus->cursus_x
                    * p - locus->cursus_z * r) * pars, locus->z
                    + (locus->cursus_z * p + locus->cursus_x * r)
                    * pars) - locus->pes)
            {
                frange;
            }
        }
        pars    += PLANTAE_AB_ORA / (f32)sqrt((f64)(r * r + p * p));
        {
            /* ad pedem viae nihil crescit: cursus = -z genitoris */
            f64 v = (f64)locus->via * 0.017453292519943295;
            f64 d = a - mathematica_arcus_tangens(
                -mathematica_sinus(v) / (f64)locus->semilonga,
                mathematica_cosinus(v) / (f64)locus->dextra);

            d     = d - 6.283185307179586
                * floor(d / 6.283185307179586 + 0.5);
            pars  = d < VIAE_ANGULUS && d > -VIAE_ANGULUS ? 1.0f : pars;
        }
        ora[k]  = pars > 1.0f ? 1.0f : pars;
    }
    locus->regio  = regio;
    locus->ora    = ora;
    redde VERUM;
}

/* in operario: solum sub tholo in tabulam, axibus genitoris */
interior b32
_solum_legere (
       constans AmbulatorSchistiLocus* locus,
                                  s32  latus,
                              Piscina* labor,
                        GranitumSolum* solum)
{
    f32* tabula = (f32*)piscina_allocare(labor, (memoriae_index)(
        latus * latus) * magnitudo(f32));
    f32 dimidium;
    s32 i;
    s32 k;

    si (!tabula)
    {
        redde FALSUM;
    }
    dimidium = (locus->dextra > locus->semilonga ? locus->dextra
        : locus->semilonga) * 1.15f + locus->altitudo * 0.13f + 16.0f;
    /* axes genitoris: x = dextra, z = contra cursum */
    per (k = ZEPHYRUM; k < latus; k++)
    {
        per (i = ZEPHYRUM; i < latus; i++)
        {
            f32 v = dimidium * (2.0f * (f32)i / (f32)(latus - I)
                - 1.0f);
            f32 u = -dimidium * (2.0f * (f32)k / (f32)(latus
                - I) - 1.0f);

            tabula[k * latus + i] = terrenum_altitudo(locus->regio,
                locus->x + locus->cursus_x * u - locus->cursus_z * v,
                locus->z + locus->cursus_z * u + locus->cursus_x * v)
                - locus->pes;
        }
    }
    solum->altitudines  = tabula;
    solum->latus        = latus;
    solum->dimidium     = dimidium;
    redde VERUM;
}

interior vacuum
_valorem_ponere (
      constans Genitor* g,
        GenitorPetitio* petitio,
    constans character* titulus,
                   f32  valor)
{
    (vacuum)genitor_valorem_ponere(g, petitio,
        genitor_parametrum_invenire(g, titulus), valor);
}

/* petitio et statua struis; saxa procul nulla */
interior Statua*
_struem_struere (
    constans AmbulatorSchistiLocus* locus,
            constans GranitumSolum* solum,
                    constans Imago* texturae,
                               b32  procul,
                           Piscina* labor)
{
    constans Genitor* genitor = genitor_strues_graniti();
      GenitorPetitio  petitio;

    genitor_petitio_ordinaria(genitor, &petitio);
    petitio.semen     = locus->semen;
    petitio.texturae  = texturae;
    _valorem_ponere(genitor, &petitio, "longitudo", (locus->dextra
        - STRUIS_ORA) * 2.0f * PEDES_PER_UNITATEM);
    _valorem_ponere(genitor, &petitio, "latitudo", locus->longitudo
        * PEDES_PER_UNITATEM);
    _valorem_ponere(genitor, &petitio, "altitudo", locus->altitudo
        * PEDES_PER_UNITATEM);
    _valorem_ponere(genitor, &petitio, "pilae",
        (f32)(s32)((locus->dextra - STRUIS_ORA) * 2.0f
            * PEDES_PER_UNITATEM / STRUIS_PILA + 0.5f));
    _valorem_ponere(genitor, &petitio, "directio", 0.0f);
    _valorem_ponere(genitor, &petitio, "ruina", procul ? 0.0f
        : RUINA_STRUIS);
    si (procul)
    {
        _valorem_ponere(genitor, &petitio, "cella", 4.0f);
    }
    redde genitor_struem_in_solo(&petitio, solum, labor);
}

Statua*
ambulator_graniti_struere (
    constans AmbulatorSchistiLocus* locus,
                    constans Imago* texturae,
                               i32  texturarum,
                               b32  procul,
                           Piscina* piscina)
{
          constans i8* communia[AMBULATOR_SCHISTI_TEXTURAE];
       GenitorPetitio  petitio;
        GranitumSolum  solum;
              Piscina* labor;
               Statua* statua;
                  i32  communium = ZEPHYRUM;
                  b32  acus;
                  b32  circus;
     constans Genitor* genitor;
                  i32  k;

    si (!locus || !piscina || !(locus->longitudo > 0.0f))
    {
        redde NIHIL;
    }
    circus   = locus->genus == ORBIS_LOCUS_CIRCUS;
    acus     = locus->genus == ORBIS_LOCUS_ACUS;
    genitor  = acus ? genitor_acus_graniti() : genitor_tholus_graniti();
    genitor_petitio_ordinaria(genitor, &petitio);
    petitio.semen = locus->semen;
    _valorem_ponere(genitor, &petitio, "latitudo", locus->longitudo
        * PEDES_PER_UNITATEM);
    _valorem_ponere(genitor, &petitio, "altitudo", locus->altitudo
        * PEDES_PER_UNITATEM);
    _valorem_ponere(genitor, &petitio, "elongatio", acus
        ? (locus->dextra - ACUUM_ORA) * 2.0f / locus->longitudo
        : (locus->dextra - ORA_VESTIGII) * 2.0f / (VENTER
            * locus->longitudo));
    si (locus->genus == ORBIS_LOCUS_DIMIDIUS)
    {
        _valorem_ponere(genitor, &petitio, "abscissa", PARS_ABSCISSA);
    }
    _valorem_ponere(genitor, &petitio, "directio", 0.0f);
    si (acus)
    {
        _valorem_ponere(genitor, &petitio, "columna", COLUMNA);
    }
    alioquin
    {
        _valorem_ponere(genitor, &petitio, "via", locus->via);
        _valorem_ponere(genitor, &petitio, "clivus", locus->clivus);
    }
    /* saxa genitoris in plano iacent: in clivo penderent */
    _valorem_ponere(genitor, &petitio, "ruina", 0.0f);
    si (acus && !procul)
    {
        _valorem_ponere(genitor, &petitio, "ruina", RUINA_THOLI);
    }
    si (locus->regio && !acus)
    {
        _valorem_ponere(genitor, &petitio, "crustae", CRUSTAE);
        _valorem_ponere(genitor, &petitio, "crassitudo", CRASSITUDO);
        _valorem_ponere(genitor, &petitio, "cicatrices", CICATRICES);
        _valorem_ponere(genitor, &petitio, "ruina", procul ? 0.0f
            : RUINA_THOLI);
    }
    si (procul)
    {
        si (!acus)
        {
            _valorem_ponere(genitor, &petitio, "rimae", 0.0f);
        }
        _valorem_ponere(genitor, &petitio, "cella", 4.0f);
    }
    si (circus)
    {
        _circum_petere(locus, &petitio);
        si (procul)
        {
            _valorem_ponere(genitor_circus_graniti(), &petitio, "cella",
                0.0f);
            _valorem_ponere(genitor_circus_graniti(), &petitio, "ruina",
                0.0f);
        }
    }
    /* post _circum_petere, quod petitionem ab initio format */
    petitio.texturae = texturae && texturarum >= III ? texturae : NIHIL;
    labor = piscina_generare_dynamicum("ambulator_graniti labor",
        PISCINA_LABORIS);
    si (!labor)
    {
        redde NIHIL;
    }
    si (   locus->regio && !_solum_legere(locus, procul
            && locus->genus != ORBIS_LOCUS_STRUES
            ? TABULAE_LATUS / II : TABULAE_LATUS, labor, &solum))
    {
        piscina_destruere(labor);
        redde NIHIL;
    }
    statua = circus ? genitor_circum_in_solo(&petitio, labor)
        : locus->genus == ORBIS_LOCUS_STRUES
        ? _struem_struere(locus, locus->regio ? &solum : NIHIL,
        petitio.texturae, procul, labor)
        : acus ? genitor_acus_in_solo(&petitio, locus->regio
        ? &solum : NIHIL, labor)
        : locus->regio ? genitor_tholum_in_solo(&petitio, &solum, labor)
        : genitor_gignere(genitor, &petitio, labor);
    /* pixela communia: figura propria, imago semel in memoria */
    per (k = ZEPHYRUM; statua && texturae && k < texturarum
        && k < statua->texturarum && k < AMBULATOR_SCHISTI_TEXTURAE;
        k++)
    {
        si (   statua->texturae[k].latitudo == texturae[k].latitudo
            && statua->texturae[k].altitudo == texturae[k].altitudo)
        {
            statua->texturae[k].pixela  = texturae[k].pixela;
            communia[communium++]       = texturae[k].pixela;
        }
    }
    statua = statua ? statua_copiare(statua, communia, communium,
        piscina) : NIHIL;
    piscina_destruere(labor);
    per (k = ZEPHYRUM; procul && statua && k < statua->materiarum; k++)
    {
        statua->materiae[k].longinqua = VERUM;
    }
    /* circus multo latior est quam ora terrae propinquae: duae figurae
     * in muro uno non misceantur; figura procul interim non pingitur */
    per (k = ZEPHYRUM; circus && !procul && statua
        && k < statua->materiarum; k++)
    {
        statua->materiae[k].ubique = VERUM;
    }
    redde statua;
}

/* genera quae in copia tali sunt */
interior b32
_generis_est (
    i32 genus,
    b32 strues)
{
    redde (genus == ORBIS_LOCUS_STRUES) == strues;
}

nomen structura {
      constans OrbisInsulaLocus* locus;
         constans TerrenumRegio* regio;
} IngressusLoci;

nomen structura {
                      b32 valet;
    AmbulatorSchistiLocus locus;
                      f32 ora[AMBULATOR_SCHISTI_ORAE];
} ExitusLoci;

/* locus unus positus et ora eius; regio LEGITUR solum */
interior vacuum*
_opus_loci (
               constans vacuum* ingressus,
                       Piscina* piscina,
    constans OpificisContextus* contextus)
{
    constans IngressusLoci* i = (constans IngressusLoci*)ingressus;
                ExitusLoci* e = (ExitusLoci*)piscina_allocare(piscina,
                    magnitudo(ExitusLoci));

    (vacuum)contextus;
    si (!e)
    {
        redde NIHIL;
    }
    memset(e, ZEPHYRUM, magnitudo(*e));
    si (ambulator_graniti_locum_ponere(i->locus, i->regio, &e->locus))
    {
        si (!ambulator_graniti_solum_dare(&e->locus, i->regio, piscina))
        {
            redde NIHIL;
        }
        si (e->locus.ora)
        {
            memcpy(e->ora, e->locus.ora, magnitudo(e->ora));
        }
        e->valet = VERUM;
    }
    redde e;
}

/* loci ordine suo positi, quotcumque operarii computant. FALSUM:
 * memoria deest */
interior b32
_locos_ponere (
    constans AmbulatorGraniti* g,
             AmbulatorSchisti* s,
                          b32  strues,
                      Piscina* piscina,
    constans OrbisInsulaLocus* loca,
                          s32  locorum,
                          s32  operarii)
{
            Piscina* laboris;
           Opifices* ordo;
    OpificisTessera* tesserae;
                b32  bene = VERUM;
                s32  k;

    laboris = piscina_generare_dynamicum("ambulator_graniti_loci",
        PISCINA_LOCI);
    si (!laboris)
    {
        redde FALSUM;
    }
    ordo      = opifices_creare(operarii ? AMBULATOR_SCHISTI_INITIO
        : ZEPHYRUM, laboris);
    tesserae  = (OpificisTessera*)piscina_allocare(laboris,
        (memoriae_index)locorum * magnitudo(OpificisTessera));
    bene      = ordo && tesserae && locorum <= OPIFICES_OPERA_MAXIMA;
    per (k = ZEPHYRUM; bene && k < locorum; k++)
    {
        IngressusLoci i;

        tesserae[k] = ZEPHYRUM;
        si (!_generis_est(loca[k].genus, strues))
        {
            perge;
        }
        memset(&i, ZEPHYRUM, magnitudo(i));
        i.locus = &loca[k];
        i.regio = &g->solum;
        tesserae[k]  = opifices_mittere(ordo, _opus_loci, &i,
            magnitudo(i), PISCINA_LOCI);
        bene         = tesserae[k] != ZEPHYRUM;
    }
    per (k = ZEPHYRUM; bene && k < locorum; k++)
    {
                     vacuum* exitus  = NIHIL;
                    Piscina* eius    = NIHIL;
        constans ExitusLoci* e;

        si (!tesserae[k])
        {
            perge;
        }
        (vacuum)opifices_exspectare(ordo, tesserae[k], ZEPHYRUM);
        bene  = opifices_metere(ordo, tesserae[k], &exitus, &eius);
        e     = (constans ExitusLoci*)exitus;
        bene  = bene && e;
        si (bene && e->valet)
        {
            AmbulatorSchistiLocus* q = &s->loca[s->locorum];

            *q = e->locus;
            si (q->ora)
            {
                f32* ora = (f32*)piscina_allocare(piscina,
                    magnitudo(e->ora));

                si (ora)
                {
                    memcpy(ora, e->ora, magnitudo(e->ora));
                }
                bene    = ora != NIHIL;
                q->ora  = ora;
            }
            s->locorum++;
        }
        si (eius)
        {
            piscina_destruere(eius);
        }
    }
    si (ordo)
    {
        opifices_destruere(ordo);
    }
    piscina_destruere(laboris);
    redde bene;
}

interior b32
_copiam_incipere (
             AmbulatorGraniti* g,
             AmbulatorSchisti* s,
                          b32  strues,
                      Piscina* piscina,
    constans OrbisInsulaLocus* loca,
                          s32  locorum,
                          f32  radius,
                          s32  operarii,
     AmbulatorSchistiDimissio  dimissio,
                       vacuum* contextus)
{
    AmbulatorSchistiLocus minima;

    s->loca  = (AmbulatorSchistiLocus*)piscina_allocare(piscina,
        (memoriae_index)locorum * magnitudo(AmbulatorSchistiLocus));
    s->procul = (AmbulatorSchistiLoculus*)piscina_allocare(piscina,
        (memoriae_index)locorum * magnitudo(AmbulatorSchistiLoculus));
    si (!s->loca || !s->procul)
    {
        redde FALSUM;
    }
    memset(s->procul, ZEPHYRUM,
        (memoriae_index)locorum * magnitudo(AmbulatorSchistiLoculus));
    si (!_locos_ponere(g, s, strues, piscina, loca, locorum, operarii))
    {
        redde FALSUM;
    }
    memset(&minima, ZEPHYRUM, magnitudo(minima));
    minima.genus      = strues ? ORBIS_LOCUS_STRUES
        : ORBIS_LOCUS_THOLUS;
    minima.semen      = I;
    minima.longitudo  = strues ? 8.0f : 40.0f;
    minima.dextra     = strues ? 6.0f + STRUIS_ORA : 20.0f * VENTER
        + ORA_VESTIGII;
    minima.altitudo   = 10.0f;
    s->vicinae        = strues ? AMBULATOR_GRANITI_STRUES
        : AMBULATOR_GRANITI_VICINAE;
    s->ante           = strues ? 0.0f : AMBULATOR_GRANITI_ANTE;
    redde ambulator_schisti_inchoare(s, piscina, &minima,
        ambulator_graniti_struere, &g->solum, radius, operarii,
        dimissio, contextus);
}

b32
ambulator_graniti_incipere (
             AmbulatorGraniti* g,
                      Piscina* piscina,
    constans OrbisInsulaLocus* loca,
                          s32  locorum,
       constans TerrenumRegio* regio,
                          f32  radius,
                          s32  operarii,
     AmbulatorSchistiDimissio  dimissio,
                       vacuum* contextus)
{
    b32 formae;
    b32 strues;

    si (!g)
    {
        redde FALSUM;
    }
    memset(g, ZEPHYRUM, magnitudo(*g));
    si (!piscina || !loca || !regio || locorum < I)
    {
        redde FALSUM;
    }
    g->solum  = *regio;
    formae = _copiam_incipere(g, &g->formae, FALSUM, piscina, loca,
        locorum, radius, operarii, dimissio, contextus);
    /* petra eadem: tabulae semel in memoria */
    g->strues.texturae_ab = formae ? &g->formae : NIHIL;
    strues = _copiam_incipere(g, &g->strues, VERUM, piscina, loca,
        locorum, radius, operarii, dimissio, contextus);
    redde formae || strues;
}

/* STRUES: herbae anulum totum vitant, rupes vestita solum pilas: aliter
 * gradus terrae iuxta eas nudus et planus staret */
interior f32
_spatium_struum (
    constans AmbulatorGraniti* g,
                          f32  x,
                          f32  z)
{
    f32 d = ambulator_schisti_spatium(&g->strues, x, z);
    s32 k;

    si (d >= TERRENUM_NUDUM_RUPIS)
    {
        redde d;
    }
    per (k = ZEPHYRUM; k < (s32)g->strues.locorum; k++)
    {
        constans AmbulatorSchistiLocus* q = &g->strues.loca[k];
                                   f32  a = x - q->x;
                                   f32  b = z - q->z;
                                   f32  u  = a * q->cursus_x + b
                                       * q->cursus_z;
                                   f32 v  = b * q->cursus_x - a
                                       * q->cursus_z;

        si (   fabs((f64)u) < (f64)(q->semilonga - STRUIS_ORA)
            && fabs((f64)v) < (f64)(q->dextra - STRUIS_ORA))
        {
            redde d;
        }
    }
    redde TERRENUM_NUDUM_RUPIS;
}

/* datum: AmbulatorGraniti */
interior f32
_spatium (
    constans vacuum* datum,
                f32  x,
                f32  z)
{
    constans AmbulatorGraniti* g = (constans AmbulatorGraniti*)datum;
                          f32  a = ambulator_schisti_spatium(&g->formae,
                              x, z);
                          f32 c = _spatium_struum(g, x, z);
                          f32 b = g->schisti
                              ? ambulator_schisti_spatium(g->schisti, x,
                              z) : a;

    a = c < a ? c : a;
    redde a < b ? a : b;
}

vacuum
ambulator_graniti_regioni_dare (
             AmbulatorGraniti* g,
    constans AmbulatorSchisti* schisti,
                TerrenumRegio* regio)
{
    g->schisti         = schisti;
    regio->nudum       = _spatium;
    regio->nudi_datum  = g;
}
