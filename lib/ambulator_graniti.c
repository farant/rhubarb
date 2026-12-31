/* ambulator_graniti.c - vide ambulator_graniti.h */

#include "ambulator_graniti.h"
#include "genitor.h"
#include "genitor_tholus_graniti.h"
#include "mathematica.h"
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
#define PISCINA_LABORIS ((memoriae_index)VIII * MXXIV * MXXIV)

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

/* latus quo ascendatur: ubi dorsum a crista ad montem lenissime cadit et
 * solum extra oram lene est; tholo dimidio numquam per planum sectum.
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

b32
ambulator_graniti_locum_ponere (
    constans OrbisInsulaLocus* locus,
       constans TerrenumRegio* regio,
        AmbulatorSchistiLocus* exitus)
{
    AmbulatorSchistiLocus q;
                      f32 imum;
                      f32 summum;

    si (   !locus || !regio || !exitus
        || (locus->genus != ORBIS_LOCUS_THOLUS
            && locus->genus != ORBIS_LOCUS_DIMIDIUS))
    {
        redde FALSUM;
    }
    memset(&q, ZEPHYRUM, magnitudo(q));
    q.genus   = locus->genus;
    q.semen   = locus->semen;
    q.x       = locus->x;
    q.z       = locus->z;
    q.ovatus  = VERUM;
    /* genitor: longior secundum x (dextra), planum sectum ad +z, id est
     * contra cursum */
    si (q.genus == ORBIS_LOCUS_DIMIDIUS)
    {
        q.cursus_x = -locus->cursus_x;
        q.cursus_z = -locus->cursus_z;
    }
    alioquin
    {
        q.cursus_x = locus->cursus_z;
        q.cursus_z = -locus->cursus_x;
    }
    q.longitudo  = locus->latitudo;
    q.semilonga  = locus->latitudo * 0.5f * VENTER + ORA_VESTIGII;
    q.dextra     = locus->longitudo * 0.5f * VENTER + ORA_VESTIGII;
    q.sinistra   = -q.dextra;
    q.solum      = terrenum_altitudo(regio, q.x, q.z);
    _solum_explorare(&q, regio, &imum, &summum);
    q.pes       = imum - SEPULTUM;
    q.altitudo  = locus->imum + locus->altitudo - q.pes;
    si (locus->imum + locus->altitudo < summum + EMINENTIA)
    {
        redde FALSUM;
    }
    _viam_eligere(&q, regio);
    q.valet = VERUM;
    *exitus = q;
    redde VERUM;
}

interior vacuum
_valorem_ponere (
        GenitorPetitio* petitio,
    constans character* titulus,
                   f32  valor)
{
    constans Genitor* g = genitor_tholus_graniti();

    (vacuum)genitor_valorem_ponere(g, petitio,
        genitor_parametrum_invenire(g, titulus), valor);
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
           Piscina* labor;
            Statua* statua;
               i32  communium = ZEPHYRUM;
               i32  k;

    si (!locus || !piscina || !(locus->longitudo > 0.0f))
    {
        redde NIHIL;
    }
    genitor_petitio_ordinaria(genitor_tholus_graniti(), &petitio);
    petitio.semen = locus->semen;
    _valorem_ponere(&petitio, "latitudo", locus->longitudo
        * PEDES_PER_UNITATEM);
    _valorem_ponere(&petitio, "altitudo", locus->altitudo
        * PEDES_PER_UNITATEM);
    _valorem_ponere(&petitio, "elongatio", (locus->dextra
        - ORA_VESTIGII) * 2.0f / (VENTER * locus->longitudo));
    si (locus->genus == ORBIS_LOCUS_DIMIDIUS)
    {
        _valorem_ponere(&petitio, "abscissa", PARS_ABSCISSA);
    }
    _valorem_ponere(&petitio, "directio", 0.0f);
    _valorem_ponere(&petitio, "via", locus->via);
    _valorem_ponere(&petitio, "clivus", locus->clivus);
    /* saxa genitoris in plano iacent: in clivo penderent */
    _valorem_ponere(&petitio, "ruina", 0.0f);
    si (procul)
    {
        _valorem_ponere(&petitio, "rimae", 0.0f);
        _valorem_ponere(&petitio, "cella", 4.0f);
    }
    labor = piscina_generare_dynamicum("ambulator_graniti labor",
        PISCINA_LABORIS);
    si (!labor)
    {
        redde NIHIL;
    }
    statua = genitor_gignere(genitor_tholus_graniti(), &petitio, labor);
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
    redde statua;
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
    AmbulatorSchistiLocus  minima;
         AmbulatorSchisti* s;
                      s32  k;

    si (!g)
    {
        redde FALSUM;
    }
    memset(g, ZEPHYRUM, magnitudo(*g));
    si (!piscina || !loca || !regio || locorum < I)
    {
        redde FALSUM;
    }
    s        = &g->formae;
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
    per (k = ZEPHYRUM; k < locorum; k++)
    {
        si (ambulator_graniti_locum_ponere(&loca[k], regio,
                &s->loca[s->locorum]))
        {
            s->locorum++;
        }
    }
    memset(&minima, ZEPHYRUM, magnitudo(minima));
    minima.genus      = ORBIS_LOCUS_THOLUS;
    minima.semen      = I;
    minima.longitudo  = 40.0f;
    minima.dextra     = 20.0f * VENTER + ORA_VESTIGII;
    minima.altitudo   = 10.0f;
    s->vicinae        = AMBULATOR_GRANITI_VICINAE;
    s->ante           = AMBULATOR_GRANITI_ANTE;
    redde ambulator_schisti_inchoare(s, piscina, &minima,
        ambulator_graniti_struere, regio, radius, operarii, dimissio,
        contextus);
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
                          f32 b = g->schisti
                              ? ambulator_schisti_spatium(g->schisti, x,
                              z) : a;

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
