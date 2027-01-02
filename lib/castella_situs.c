/* castella_situs.c - ubi castella in terra infinita stent; vide caput */

#include "castella_situs.h"
#include "statua_copia.h"
#include "statua_textus.h"
#include "castella_herbae.h"
#include "muri_statua.h"
#include "castella_terra.h"
#include "fixus.h"
#include "muri.h"
#include "opifices.h"
#include <math.h>
#include <string.h>

/* craticula altitudinum nudarum cellae */
#define CRATIS_PASSUS   16.0f
#define CRATIS_LATUS    XXXIII
/* loci temptati: VIII per VIII, inter oras */
#define LOCI_LATUS      VIII
#define LOCI_PASSUS     36.0f
/* semina temptata per genus */
#define SEMINA          VI
/* puncta mensurae: centrum et tres circuli octonorum */
#define PUNCTA          XXV
#define GENERA          V
#define PISCINA_SITUS   ((memoriae_index)MXXIV * MXXIV)
/* alveus primus piscinae operis statuarum */
#define PISCINA_LABORIS   ((memoriae_index)IV * MXXIV * MXXIV)
#define PISCINA_STATUARUM ((memoriae_index)XVI * MXXIV)

nomen structura {
    f32 altitudines[CRATIS_LATUS * CRATIS_LATUS];
    f32 origo_x;
    f32 origo_z;
} Cratis;

nomen structura {
                   b32  occupatus;
                   b32  vivus;
                   s32  cella_x;
                   s32  cella_z;
               Piscina* piscina;
    CastellaSitusLocus  locus;
    /* statuae: opus pendens (0 = nullum), piscina operis messi */
       OpificisTessera  opus;
                   b32  defecit;
               Piscina* piscina_statuarum;
} Locus;

structura CastellaSitusIndex {
             TerrenumRegio regio;
    CastellaSitusPraecepta praecepta;
                     Locus loci[CASTELLA_SITUS_LOCI];
                       s32 absentes;
    /* statuae (castella_situs_index_statuas_parare) */
                         Opifices* opifices;
                              b32  statuae;
    CastellaSitusStatuaePraecepta  statuarum;
            CastellaSitusDimissio  dimissio;
                           vacuum* dimissionis_contextus;
};

/* murus longissime a centro per genus (castella-spec, tabula
 * sumptuum), et circulus mensurae ultra eum */
interior f32
_extremum_generis (
    s32 genus)
{
    commutatio (genus)
    {
        casus CASTELLA_ANULUS:
            redde 65.0f;
        casus CASTELLA_PROMUNTURIUM:
            redde 62.0f;
        casus CASTELLA_RUPES:
            redde 40.0f;
        casus CASTELLA_LITUS:
            redde 54.0f;
        ordinarius:
            redde 29.0f;
    }
}

interior f32
_unitas (
    i32 a,
    i32 b,
    i32 clavis)
{
    redde (f32)(fixus_dispersio(a, b, clavis) >> XVI) / 65536.0f;
}

interior i32
_cellae_semen (
    constans TerrenumRegio* regio,
                       s32  cella_x,
                       s32  cella_z)
{
    redde fixus_dispersio((i32)cella_x, (i32)cella_z,
        regio->semen ^ 0x5ca57e11U);
}

CastellaSitusPraecepta
castella_situs_praecepta_ordinaria (
    vacuum)
{
    CastellaSitusPraecepta p;

    memset(&p, ZEPHYRUM, magnitudo(p));
    p.pars          = 1.0f;
    p.limen         = 0.58f;
    p.aetas_minima  = VI;
    p.aetas_maxima  = XVI;
    p.fenestra      = 200.0f;
    redde p;
}

vacuum
castella_situs_cellam (
    f32  x,
    f32  z,
    s32* cella_x,
    s32* cella_z)
{
    si (cella_x)
    {
        *cella_x = (s32)floor((f64)(x / CASTELLA_SITUS_CELLA));
    }
    si (cella_z)
    {
        *cella_z = (s32)floor((f64)(z / CASTELLA_SITUS_CELLA));
    }
}

/* altitudo nuda ex craticula (interpolatio bilinearis) */
interior f32
_cratis_altitudo (
    constans Cratis* c,
                f32  x,
                f32  z)
{
    f32 u = (x - c->origo_x) / CRATIS_PASSUS;
    f32 v = (z - c->origo_z) / CRATIS_PASSUS;
    s32 i = (s32)u;
    s32 k = (s32)v;
    f32 a;
    f32 b;

    i  = i < ZEPHYRUM ? ZEPHYRUM
        : (i > CRATIS_LATUS - II ? CRATIS_LATUS - II : i);
    k  = k < ZEPHYRUM ? ZEPHYRUM
        : (k > CRATIS_LATUS - II ? CRATIS_LATUS - II : k);
    u -= (f32)i;
    v -= (f32)k;
    a  = c->altitudines[k * CRATIS_LATUS + i] * (1.0f - u)
        + c->altitudines[k * CRATIS_LATUS + i + I] * u;
    b  = c->altitudines[(k + I) * CRATIS_LATUS + i] * (1.0f - u)
        + c->altitudines[(k + I) * CRATIS_LATUS + i + I] * u;
    redde a * (1.0f - v) + b * v;
}

/* puncta mensurae circa centrum (in spatio situs) */
interior vacuum
_puncta (
    f32  radius,
    f32* p_x,
    f32* p_z)
{
    /* cosinus et sinus octo angulorum */
    hic_manens constans f32 cosinus[VIII] = {
        1.0f, 0.70710678f, 0.0f, -0.70710678f,
        -1.0f, -0.70710678f, 0.0f, 0.70710678f
    };
    hic_manens constans f32 sinus[VIII] = {
        0.0f, 0.70710678f, 1.0f, 0.70710678f,
        0.0f, -0.70710678f, -1.0f, -0.70710678f
    };
    s32 circulus;
    s32 k;

    p_x[ZEPHYRUM] = 0.0f;
    p_z[ZEPHYRUM] = 0.0f;
    per (circulus = ZEPHYRUM; circulus < III; circulus++)
    {
        f32 r = radius * (f32)(circulus + I) / 3.0f;

        per (k = ZEPHYRUM; k < VIII; k++)
        {
            p_x[I + circulus * VIII + k] = r * cosinus[k];
            p_z[I + circulus * VIII + k] = r * sinus[k];
        }
    }
}

/* discrepantia formae humi in loco; basis scribitur. Negativa: locus
 * generi non licet (aqua) */
interior f32
_discrepantia (
    constans CastellaSolum* solum,
                       s32  genus,
              constans f32* nuda,     /* PUNCTA */
              constans f32* formae,   /* PUNCTA */
                       f32  aqua,
                       f32* basis)
{
    f32 summa    = 0.0f;
    f32 fundamentum;
    f32 media    = 0.0f;
    f32 divisor  = 0.0f;
    s32 mersa    = ZEPHYRUM;
    s32 k;

    /* divisor: quantum forma ipsa a plano differat (in campo plano
     * discrepantia ergo I est, cuiusvis generis) */
    per (k = ZEPHYRUM; k < PUNCTA; k++)
    {
        media += formae[k];
    }
    media /= (f32)PUNCTA;
    per (k = ZEPHYRUM; k < PUNCTA; k++)
    {
        f32 d = formae[k] - media;

        divisor += d < 0.0f ? -d : d;
    }
    divisor /= (f32)PUNCTA;
    divisor = divisor < 1.5f ? 1.5f : divisor;

    per (k = ZEPHYRUM; k < PUNCTA; k++)
    {
        si (nuda[k] < aqua + 0.5f)
        {
            mersa++;
        }
        summa += nuda[k] - formae[k];
    }
    si (genus == CASTELLA_LITUS)
    {
        /* castrum litoris: aqua formae = aqua regionis; pars
         * punctorum mersa sit, centrum siccum */
        si (mersa < III || mersa > XIV || nuda[ZEPHYRUM] < aqua + 0.5f)
        {
            redde -1.0f;
        }
        fundamentum = aqua - (f32)solum->aqua;
    }
    alioquin
    {
        si (mersa > ZEPHYRUM)
        {
            redde -1.0f;
        }
        fundamentum = summa / (f32)PUNCTA;
    }
    summa = 0.0f;
    per (k = ZEPHYRUM; k < PUNCTA; k++)
    {
        f32 d = nuda[k] - (fundamentum + formae[k]);

        summa += d < 0.0f ? -d : d;
    }
    *basis = fundamentum;
    redde summa / (f32)PUNCTA / divisor;
}

b32
castella_situs_quaerere (
             constans TerrenumRegio* regio,
    constans CastellaSitusPraecepta* praecepta,
                                s32  cella_x,
                                s32  cella_z,
                      CastellaSitus* exitus)
{
    CastellaSitusPraecepta p;
         CastellaPraecepta castelli = castella_praecepta_ordinaria();
             TerrenumRegio nuda;
                    Cratis cratis;
                       i32 semen;
                       f32 optima = 1.0e9f;
                       s32 genus;
                       s32 i;
                       s32 k;

    si (exitus)
    {
        memset(exitus, ZEPHYRUM, magnitudo(*exitus));
        exitus->cella_x = cella_x;
        exitus->cella_z = cella_z;
    }
    si (!regio || !exitus)
    {
        redde FALSUM;
    }
    p =
        praecepta ? *praecepta : castella_situs_praecepta_ordinaria();
    semen = _cellae_semen(regio, cella_x, cella_z);
    si (   !(_unitas(semen, I, 9001) < p.pars)
        || !terrenum_sedes_licet(regio, TERRENUM_SEDES_CASTELLUM,
               cella_x, cella_z))
    {
        redde FALSUM;
    }
    nuda = *regio;
    memset(nuda.formae, ZEPHYRUM, magnitudo(nuda.formae));
    cratis.origo_x = (f32)cella_x * CASTELLA_SITUS_CELLA;
    cratis.origo_z = (f32)cella_z * CASTELLA_SITUS_CELLA;
    per (k = ZEPHYRUM; k < CRATIS_LATUS; k++)
    {
        per (i = ZEPHYRUM; i < CRATIS_LATUS; i++)
        {
            cratis.altitudines[k * CRATIS_LATUS + i]
                = terrenum_altitudo_nuda(&nuda,
                    cratis.origo_x + (f32)i * CRATIS_PASSUS,
                    cratis.origo_z + (f32)k * CRATIS_PASSUS);
        }
    }
    per (genus = ZEPHYRUM; genus < GENERA; genus++)
    {
        f32 radius = _extremum_generis(genus) + CASTELLA_SITUS_ULTRA;
        /* favor generis (litus rarum invenitur, promunturium
         * saepe) et sors cellae */
        f32 favor  = (genus == CASTELLA_LITUS ? 0.56f
            : (genus == CASTELLA_PROMUNTURIUM ? 1.1f : 1.0f))
            * (0.85f + 0.3f * _unitas(semen, (i32)genus, 9002));
                  f32 p_x[PUNCTA];
                  f32 p_z[PUNCTA];
                  f32 formae[SEMINA][PUNCTA];
        CastellaSolum sola[SEMINA];
                  i32 semina[SEMINA];
                  s32 j;
                  s32 a;
                  s32 b;

        _puncta(radius, p_x, p_z);
        per (j = ZEPHYRUM; j < SEMINA; j++)
        {
            semina[j]       = fixus_dispersio(semen,
                (i32)(genus * XVI + j), 9003);
            castelli.semen = semina[j];
            castelli.genus = genus;
            castella_solum_parare(&sola[j], &castelli, genus);
            per (k = ZEPHYRUM; k < PUNCTA; k++)
            {
                formae[j][k] = (f32)castella_altitudo(&sola[j],
                    (f64)p_x[k], (f64)p_z[k]);
            }
        }
        per (b = ZEPHYRUM; b < LOCI_LATUS; b++)
        {
            per (a = ZEPHYRUM; a < LOCI_LATUS; a++)
            {
                f32 c_x = cratis.origo_x + CASTELLA_SITUS_ORA
                    + (f32)a * LOCI_PASSUS;
                f32 c_z = cratis.origo_z + CASTELLA_SITUS_ORA
                    + (f32)b * LOCI_PASSUS;
                f32 terra[PUNCTA];

                si (!terrenum_sedes_vacat(regio, c_x, c_z, radius))
                {
                    perge;
                }
                per (k = ZEPHYRUM; k < PUNCTA; k++)
                {
                    terra[k] = _cratis_altitudo(&cratis, c_x + p_x[k],
                        c_z + p_z[k]);
                }
                per (j = ZEPHYRUM; j < SEMINA; j++)
                {
                    f32 basis = 0.0f;
                    f32 d = _discrepantia(&sola[j], genus, terra,
                        formae[j], regio->aqua, &basis);

                    si (d >= 0.0f && d * favor < optima)
                    {
                        optima                = d * favor;
                        exitus->x             = c_x;
                        exitus->z             = c_z;
                        exitus->basis         = basis;
                        exitus->genus         = genus;
                        exitus->semen         = semina[j];
                        exitus->discrepantia  = d;
                    }
                }
            }
        }
    }
    si (!(optima < p.limen))
    {
        redde FALSUM;
    }
    si (exitus->basis < regio->aqua + CASTELLA_TERRA_SUPRA_AQUAM)
    {
        exitus->basis = regio->aqua + CASTELLA_TERRA_SUPRA_AQUAM;
    }
    /* aetas: plurimae circa medium (summa duorum fortuitorum) */
    {
        f32 u = (_unitas(semen, II, 9004) + _unitas(semen, III, 9004))
            * 0.5f;
        s32 aetas = p.aetas_minima + (s32)(u
            * (f32)(p.aetas_maxima - p.aetas_minima + I));

        exitus->aetas = aetas > p.aetas_maxima ? p.aetas_maxima : aetas;
    }
    exitus->adest = VERUM;
    redde VERUM;
}

CastellaSitusIndex*
castella_situs_index_creare (
                            Piscina* piscina,
             constans TerrenumRegio* regio,
    constans CastellaSitusPraecepta* praecepta)
{
    CastellaSitusIndex* index;

    si (!piscina || !regio)
    {
        redde NIHIL;
    }
    index = (CastellaSitusIndex*)piscina_conari_allocare(piscina,
        magnitudo(CastellaSitusIndex));
    si (!index)
    {
        redde NIHIL;
    }
    memset(index, ZEPHYRUM, magnitudo(*index));
    index->regio = *regio;
    memset(index->regio.formae, ZEPHYRUM,
        magnitudo(index->regio.formae));
    index->praecepta = praecepta ? *praecepta
        : castella_situs_praecepta_ordinaria();
    si (   !(index->praecepta.fenestra > 0.0f)
        || index->praecepta.fenestra > CASTELLA_SITUS_FENESTRA_MAXIMA)
    {
        index->praecepta.fenestra = 200.0f;
    }
    si (index->praecepta.novae_maximae < ZEPHYRUM)
    {
        index->praecepta.novae_maximae = ZEPHYRUM;
    }
    redde index;
}

interior vacuum
_locum_delere (
    CastellaSitusIndex* index,
                 Locus* l)
{
    si (l->opus)
    {
        /* opus pendens: numquam metetur */
        opifices_abicere(index->opifices, l->opus);
    }
    si (l->locus.statuae && index->dimissio)
    {
        s32 i;

        per (i = ZEPHYRUM; i < l->locus.statuae->numerus; i++)
        {
            si (l->locus.statuae->picturae[i])
            {
                index->dimissio(index->dimissionis_contextus,
                    l->locus.statuae->picturae[i]);
            }
        }
    }
    si (l->piscina_statuarum)
    {
        piscina_destruere(l->piscina_statuarum);
    }
    si (l->piscina)
    {
        piscina_destruere(l->piscina);
    }
    memset(l, ZEPHYRUM, magnitudo(*l));
}

vacuum
castella_situs_index_destruere (
    CastellaSitusIndex* index)
{
    s32 k;

    per (k = ZEPHYRUM; index && k < CASTELLA_SITUS_LOCI; k++)
    {
        _locum_delere(index, &index->loci[k]);
    }
    si (index && index->opifices)
    {
        opifices_destruere(index->opifices);
        index->opifices  = NIHIL;
        index->statuae   = FALSUM;
    }
}

/* corpus castella_situs_statuas_struere: omnia in @piscina, et
 * intermedia (castellum, reticula structorum) */
interior CastellaSitusStatuae*
_statuas_gignere (
                                   Piscina* piscina,
                    constans CastellaSitus* situs,
    constans CastellaSitusStatuaePraecepta* praecepta)
{
    CastellaTerraPraecepta  p = castella_terra_praecepta_ordinaria();
      CastellaSitusStatuae* s;
             CastellaTerra* t;
                       s32  i;
                       s32  genus;

    si (!piscina || !situs || !praecepta || !situs->adest)
    {
        redde NIHIL;
    }
    p.praecepta.genus  = situs->genus;
    p.praecepta.semen  = situs->semen;
    p.aetas            = situs->aetas;
    p.colores          = praecepta->colores;
    p.rudera           = praecepta->rudera;
    p.texturae         = praecepta->texturae;
    p.longinqua        = praecepta->longinqua;
    t = castella_terra_struere(piscina, &p, situs->x, situs->z,
        situs->basis);
    s = (CastellaSitusStatuae*)piscina_conari_allocare(piscina,
        magnitudo(CastellaSitusStatuae));
    si (!t || !s)
    {
        redde NIHIL;
    }
    memset(s, ZEPHYRUM, magnitudo(*s));
    s->numerus  = t->numerus;
    s->muri     = t->numerus;
    s->locatio  = t->locatio;
    per (i = ZEPHYRUM; i < t->numerus; i++)
    {
        Statua* pictura = t->picturae[i];

        s->gressus[i] = t->gressus[i];
        si (!pictura)
        {
            perge;
        }
        s->matrices[i] = (StereometriaMatrix*)piscina_conari_allocare(
            piscina, ((memoriae_index)pictura->nodorum + I)
                * magnitudo(StereometriaMatrix));
        s->sphaerae[i] = statua_sphaerae_partium(pictura, piscina);
        si (!s->matrices[i] || !s->sphaerae[i])
        {
            redde NIHIL;
        }
        statua_positura(pictura, -I, 0.0f, s->matrices[i]);
        s->picturae[i] = pictura;
    }
    si (praecepta->longinqua)
    {
        redde s;
    }
    /* plantae: herbae summorum fractorum, deinde scandentes; pictura
     * una quaeque post muros */
    per (genus = CASTELLA_SITUS_GENUS_HERBAE;
        genus <= CASTELLA_SITUS_GENUS_DUMI; genus++)
    {
        Statua* planta;

        si (genus == CASTELLA_SITUS_GENUS_HERBAE)
        {
            planta = castella_herbae_struere(piscina, t->castellum,
                situs->aetas, situs->semen, NIHIL);
        }
        alioquin si (genus == CASTELLA_SITUS_GENUS_SCANDENTES)
        {
            planta = castella_herbae_scandentes_struere(piscina,
                t->castellum, situs->aetas, situs->semen, NIHIL);
        }
        alioquin
        {
            planta = castella_herbae_dumi_struere(piscina,
                t->castellum, situs->aetas, p.rudera, situs->semen,
                NIHIL);
        }

        si (!planta)
        {
            perge;
        }
        i = s->numerus;
        s->matrices[i] = (StereometriaMatrix*)
            piscina_conari_allocare(piscina,
                ((memoriae_index)planta->nodorum + I)
                    * magnitudo(StereometriaMatrix));
        s->sphaerae[i] = statua_sphaerae_partium(planta, piscina);
        si (!s->matrices[i] || !s->sphaerae[i])
        {
            redde NIHIL;
        }
        statua_positura(planta, -I, 0.0f, s->matrices[i]);
        s->picturae[i]  = planta;
        s->genera[i]    = genus;
        s->numerus++;
    }
    s->arborum_numerus = castella_herbae_arbores(piscina, t->castellum,
        situs->aetas, p.rudera, situs->semen, s->arbores,
        CASTELLA_HERBAE_ARBORES_MAXIMAE);
    redde s;
}

CastellaSitusStatuae*
castella_situs_statuas_struere (
                                   Piscina* piscina,
                    constans CastellaSitus* situs,
    constans CastellaSitusStatuaePraecepta* praecepta)
{
    constans CastellaSitusStatuae* g;
             CastellaSitusStatuae* s;
                      constans i8* communia[IX];
                          Piscina* labor;
                              i32  communium = ZEPHYRUM;
                              s32  i;

    si (!piscina || !situs || !praecepta || !situs->adest)
    {
        redde NIHIL;
    }
    /* structura multum allocat quod statuae non egent: in piscina
     * laboris fit, statuae compactae copiantur (statua_copia.h) */
    labor = piscina_generare_dynamicum("castella: labor",
        PISCINA_LABORIS);
    si (!labor)
    {
        redde NIHIL;
    }
    g  = _statuas_gignere(labor, situs, praecepta);
    s  = g ? (CastellaSitusStatuae*)piscina_conari_allocare(piscina,
        magnitudo(CastellaSitusStatuae)) : NIHIL;
    si (!s)
    {
        piscina_destruere(labor);
        redde NIHIL;
    }
    *s = *g;
    /* tegulae muris omnibus communes: pictor eas per pixela agnoscit */
    si (praecepta->texturae)
    {
        constans TexturaGenita* tegulae[III];

        tegulae[ZEPHYRUM]  = &praecepta->texturae->strata;
        tegulae[I]         = &praecepta->texturae->rudis;
        tegulae[II]        = &praecepta->texturae->lapis;
        per (i = ZEPHYRUM; i < III; i++)
        {
            communia[communium++] = tegulae[i]->color.pixela;
            communia[communium++] = tegulae[i]->normales.pixela;
            communia[communium++] = tegulae[i]->physica.pixela;
        }
    }
    per (i = ZEPHYRUM; i < g->numerus; i++)
    {
        s->gressus[i]  = statua_copiare(g->gressus[i], communia,
            communium, piscina);
        si (g->gressus[i] && !s->gressus[i])
        {
            piscina_destruere(labor);
            redde NIHIL;
        }
        si (!g->picturae[i])
        {
            perge;
        }
        s->picturae[i] = statua_copiare(g->picturae[i], communia,
            communium, piscina);
        s->matrices[i] = (StereometriaMatrix*)piscina_conari_allocare(
            piscina, ((memoriae_index)g->picturae[i]->nodorum + I)
                * magnitudo(StereometriaMatrix));
        s->sphaerae[i] = s->picturae[i]
            ? statua_sphaerae_partium(s->picturae[i], piscina) : NIHIL;
        si (!s->picturae[i] || !s->matrices[i] || !s->sphaerae[i])
        {
            piscina_destruere(labor);
            redde NIHIL;
        }
        statua_positura(s->picturae[i], -I, 0.0f, s->matrices[i]);
        (vacuum)statua_texere(s->picturae[i], piscina);
    }
    piscina_destruere(labor);
    redde s;
}

/* OPUS operarii: ingressus copia situs et praeceptorum (opifices.h
 * R1); texturae in praeceptis solum leguntur */
nomen structura {
                    CastellaSitus situs;
    CastellaSitusStatuaePraecepta praecepta;
} StatuarumIngressus;

interior vacuum*
_statuarum_opus (
               constans vacuum* ingressus,
                       Piscina* piscina,
    constans OpificisContextus* contextus)
{
    constans StatuarumIngressus* i
        = (constans StatuarumIngressus*)ingressus;

    (vacuum)contextus;
    redde castella_situs_statuas_struere(piscina, &i->situs,
        &i->praecepta);
}

/* opus statuarum loci mittere, si statuae petuntur et situs adest */
interior vacuum
_statuas_mittere (
    CastellaSitusIndex* index,
                 Locus* l)
{
    StatuarumIngressus ingressus;

    si (   !index->statuae || !l->occupatus || !l->locus.situs.adest
        || l->opus || l->locus.statuae || l->defecit)
    {
        redde;
    }
    /* octeti inter campos quoque definiti: copia tota transit */
    memset(&ingressus, ZEPHYRUM, magnitudo(ingressus));
    ingressus.situs      = l->locus.situs;
    ingressus.praecepta  = index->statuarum;
    l->opus = opifices_mittere(index->opifices, _statuarum_opus,
        &ingressus, magnitudo(ingressus), PISCINA_STATUARUM);
}

/* opus loci finitum recipere. Redde: VERUM si statuae acceptae */
interior b32
_statuas_metere (
    CastellaSitusIndex* index,
                 Locus* l)
{
    OpificisStatus  status;
            vacuum* exitus   = NIHIL;
           Piscina* piscina  = NIHIL;

    si (!l->opus)
    {
        redde FALSUM;
    }
    status = opifices_status(index->opifices, l->opus);
    si (status != OPIFICIS_PARATUM && status != OPIFICIS_DEFECIT)
    {
        si (status == OPIFICIS_IGNOTUM)
        {
            l->opus = ZEPHYRUM;
        }
        redde FALSUM;
    }
    si (!opifices_metere(index->opifices, l->opus, &exitus, &piscina))
    {
        redde FALSUM;
    }
    l->opus = ZEPHYRUM;
    si (!exitus)
    {
        l->defecit = VERUM;
        si (piscina)
        {
            piscina_destruere(piscina);
        }
        redde FALSUM;
    }
    l->piscina_statuarum  = piscina;
    l->locus.statuae      = (constans CastellaSitusStatuae*)exitus;
    redde VERUM;
}

b32
castella_situs_index_statuas_parare (
                        CastellaSitusIndex* index,
    constans CastellaSitusStatuaePraecepta* praecepta,
                                       s32  operarii,
                                   Piscina* piscina)
{
    si (   !index || !praecepta || !piscina || index->statuae
        || !muri_statua_colores_valent(&praecepta->colores)
        || praecepta->rudera < ZEPHYRUM || praecepta->rudera > C)
    {
        redde FALSUM;
    }
    index->opifices = opifices_creare(operarii, piscina);
    si (!index->opifices)
    {
        redde FALSUM;
    }
    index->statuarum  = *praecepta;
    index->statuae    = VERUM;
    redde VERUM;
}

vacuum
castella_situs_index_commentarium_ponere (
     CastellaSitusIndex* index,
           Commentarius* commentarius,
     constans character* titulus)
{
    si (index && index->opifices)
    {
        opifices_opus_nominare(index->opifices, _statuarum_opus,
            "muros struere");
        opifices_commentarium_ponere(index->opifices, commentarius,
            titulus);
    }
}

Opifices*
castella_situs_index_opifices (
    constans CastellaSitusIndex* index)
{
    redde index ? index->opifices : NIHIL;
}

b32
castella_situs_index_metere (
    CastellaSitusIndex* index)
{
    b32 nova = FALSUM;
    s32 k;

    per (k = ZEPHYRUM; index && index->statuae
        && k < CASTELLA_SITUS_LOCI; k++)
    {
        Locus* l = &index->loci[k];

        si (_statuas_metere(index, l) && l->vivus)
        {
            nova = VERUM;
        }
        /* quod mitti non potuit (ordo plenus) denuo */
        si (l->vivus)
        {
            _statuas_mittere(index, l);
        }
    }
    redde nova;
}

b32
castella_situs_index_exspectare (
    CastellaSitusIndex* index,
                   f32  x,
                   f32  z,
                   f32  spatium)
{
    s32 k;

    per (k = ZEPHYRUM; index && index->statuae
        && k < CASTELLA_SITUS_LOCI; k++)
    {
        Locus* l = &index->loci[k];
          f32  d_x;
          f32  d_z;
          f32  limes;

        si (   !l->occupatus || !l->vivus || !l->locus.situs.adest
            || l->locus.statuae || l->defecit)
        {
            perge;
        }
        d_x    = (f32)fabs((f64)(l->locus.situs.x - x));
        d_z    = (f32)fabs((f64)(l->locus.situs.z - z));
        limes  = spatium + l->locus.forma.radius;
        si (d_x >= limes || d_z >= limes)
        {
            perge;
        }
        _statuas_mittere(index, l);
        si (l->opus)
        {
            (vacuum)opifices_exspectare(index->opifices, l->opus,
                ZEPHYRUM);
        }
    }
    redde castella_situs_index_metere(index);
}

s32
castella_situs_index_pendentia (
    constans CastellaSitusIndex* index)
{
    s32 numerus = ZEPHYRUM;
    s32 k;

    per (k = ZEPHYRUM; index && k < CASTELLA_SITUS_LOCI; k++)
    {
        numerus += index->loci[k].opus ? I : ZEPHYRUM;
    }
    redde numerus;
}

vacuum
castella_situs_index_dimissionem_ponere (
       CastellaSitusIndex* index,
    CastellaSitusDimissio  dimissio,
                   vacuum* contextus)
{
    si (index)
    {
        index->dimissio               = dimissio;
        index->dimissionis_contextus  = contextus;
    }
}

b32
castella_situs_struere (
                            Piscina* piscina,
             constans TerrenumRegio* regio,
    constans CastellaSitusPraecepta* praecepta,
                                s32  cella_x,
                                s32  cella_z,
                 CastellaSitusLocus* exitus)
{
    CastellaPraecepta  p = castella_praecepta_ordinaria();
        CastellaSitus* s;
                  f32  ambitus;
                  f32  intra_x;
                  f32  intra_z;

    si (!exitus)
    {
        redde FALSUM;
    }
    memset(exitus, ZEPHYRUM, magnitudo(*exitus));
    s = &exitus->situs;
    si (   !piscina
        || !castella_situs_quaerere(regio, praecepta, cella_x, cella_z,
            s))
    {
        s->adest = FALSUM;
        redde FALSUM;
    }
    p.genus            = s->genus;
    p.semen            = s->semen;
    exitus->castellum  = castella_struere(piscina, &p);
    si (!exitus->castellum)
    {
        s->adest = FALSUM;
        redde FALSUM;
    }
    castella_terra_formam_parare(exitus->castellum, s->x, s->z,
        s->basis, &exitus->forma);
    exitus->forma.aetas_areae = (f32)s->aetas;
    /* forma angustior quam castelli singularis: terra circa quam
     * minime mutetur */
    exitus->forma.radius  = castella_terra_extremum(exitus->castellum)
        + CASTELLA_SITUS_ULTRA;
    exitus->forma.margo   = CASTELLA_SITUS_MARGO;
    /* situs cuius forma cellam excederet abicitur */
    ambitus = exitus->forma.radius + exitus->forma.margo;
    intra_x = s->x - (f32)cella_x * CASTELLA_SITUS_CELLA;
    intra_z = s->z - (f32)cella_z * CASTELLA_SITUS_CELLA;
    si (   intra_x < ambitus || intra_z < ambitus
        || intra_x > CASTELLA_SITUS_CELLA - ambitus
        || intra_z > CASTELLA_SITUS_CELLA - ambitus)
    {
        memset(exitus, ZEPHYRUM, magnitudo(*exitus));
        s->cella_x = cella_x;
        s->cella_z = cella_z;
        redde FALSUM;
    }
    redde VERUM;
}

/* cellam in locum vacuum onerare */
interior vacuum
_locum_onerare (
    CastellaSitusIndex* index,
                 Locus* l,
                   s32  cella_x,
                   s32  cella_z)
{
    memset(l, ZEPHYRUM, magnitudo(*l));
    l->occupatus  = VERUM;
    l->vivus      = VERUM;
    l->cella_x    = cella_x;
    l->cella_z    = cella_z;
    l->piscina    = piscina_generare_dynamicum("castella_situs",
        PISCINA_SITUS);
    si (   !castella_situs_struere(l->piscina, &index->regio,
            &index->praecepta, cella_x, cella_z, &l->locus)
        && l->piscina)
    {
        piscina_destruere(l->piscina);
        l->piscina = NIHIL;
    }
    _statuas_mittere(index, l);
}

b32
castella_situs_index_curare (
    CastellaSitusIndex* index,
                   f32  x,
                   f32  z,
                   f32  alter_x,
                   f32  alter_z)
{
    b32 mutatum  = FALSUM;
    s32 novae    = ZEPHYRUM;
    b32 ante[CASTELLA_SITUS_LOCI];
    f32 puncta[II][II];
    s32 q;
    s32 k;

    si (!index)
    {
        redde FALSUM;
    }
    puncta[ZEPHYRUM][ZEPHYRUM]  = x;
    puncta[ZEPHYRUM][I]         = z;
    puncta[I][ZEPHYRUM]         = alter_x;
    puncta[I][I]                = alter_z;
    per (k = ZEPHYRUM; k < CASTELLA_SITUS_LOCI; k++)
    {
        ante[k]               = index->loci[k].vivus;
        index->loci[k].vivus  = FALSUM;
    }
    index->absentes = ZEPHYRUM;
    per (q = ZEPHYRUM; q < II; q++)
    {
        s32 a0;
        s32 a1;
        s32 b0;
        s32 b1;
        s32 a;
        s32 b;

        castella_situs_cellam(puncta[q][ZEPHYRUM]
            - index->praecepta.fenestra, puncta[q][I]
            - index->praecepta.fenestra, &a0, &b0);
        castella_situs_cellam(puncta[q][ZEPHYRUM]
            + index->praecepta.fenestra, puncta[q][I]
            + index->praecepta.fenestra, &a1, &b1);
        per (b = b0; b <= b1; b++)
        {
            per (a = a0; a <= a1; a++)
            {
                Locus* vacuus  = NIHIL;
                Locus* notus   = NIHIL;

                per (k = ZEPHYRUM; k < CASTELLA_SITUS_LOCI; k++)
                {
                    Locus* l = &index->loci[k];

                    si (   l->occupatus && l->cella_x == a
                        && l->cella_z == b)
                    {
                        notus = l;
                    }
                    alioquin si (!l->occupatus && !vacuus)
                    {
                        vacuus = l;
                    }
                }
                si (notus)
                {
                    notus->vivus = VERUM;
                    /* dimissus cuius opus abiectum non est redit */
                    _statuas_mittere(index, notus);
                }
                alioquin si (   vacuus
                             && (   !index->praecepta.novae_maximae
                                 || novae
                                 < index->praecepta.novae_maximae))
                {
                    _locum_onerare(index, vacuus, a, b);
                    novae++;
                }
                alioquin
                {
                    index->absentes++;
                }
            }
        }
    }
    per (k = ZEPHYRUM; k < CASTELLA_SITUS_LOCI; k++)
    {
        constans Locus* l = &index->loci[k];

        si (l->occupatus && l->locus.situs.adest && l->vivus != ante[k])
        {
            mutatum = VERUM;
        }
    }
    redde mutatum;
}

s32
castella_situs_index_absentes (
    constans CastellaSitusIndex* index)
{
    redde index ? index->absentes : ZEPHYRUM;
}

s32
castella_situs_index_formas_omnes (
    constans CastellaSitusIndex* index,
                  TerrenumForma* formae,
                            s32  capacitas)
{
    s32 numerus = ZEPHYRUM;
    s32 k;

    per (k = ZEPHYRUM; index && formae && k < CASTELLA_SITUS_LOCI
        && numerus < capacitas; k++)
    {
        constans Locus* l = &index->loci[k];

        si (l->occupatus && l->vivus && l->locus.situs.adest)
        {
            formae[numerus++] = l->locus.forma;
        }
    }
    redde numerus;
}

s32
castella_situs_index_formas (
    constans CastellaSitusIndex* index,
                  TerrenumRegio* regio)
{
    s32 numerus = ZEPHYRUM;
    s32 k;

    si (!regio)
    {
        redde ZEPHYRUM;
    }
    numerus = (s32)terrenum_formas_perpetuas_tenere(regio->formae,
        TERRENUM_FORMAE_MAXIMAE);
    per (k = ZEPHYRUM; index && k < CASTELLA_SITUS_LOCI
        && numerus < TERRENUM_FORMAE_MAXIMAE; k++)
    {
        constans Locus* l = &index->loci[k];

        si (l->occupatus && l->vivus && l->locus.situs.adest)
        {
            regio->formae[numerus++] = l->locus.forma;
        }
    }
    redde numerus;
}

s32
castella_situs_index_numerus (
    constans CastellaSitusIndex* index)
{
    s32 numerus = ZEPHYRUM;
    s32 k;

    per (k = ZEPHYRUM; index && k < CASTELLA_SITUS_LOCI; k++)
    {
        constans Locus* l = &index->loci[k];

        si (l->occupatus && l->vivus && l->locus.situs.adest)
        {
            numerus++;
        }
    }
    redde numerus;
}

constans CastellaSitusLocus*
castella_situs_index_locus (
    constans CastellaSitusIndex* index,
                            s32  k)
{
    s32 numerus = ZEPHYRUM;
    s32 i;

    per (i = ZEPHYRUM; index && k >= ZEPHYRUM
        && i < CASTELLA_SITUS_LOCI; i++)
    {
        constans Locus* l = &index->loci[i];

        si (l->occupatus && l->vivus && l->locus.situs.adest)
        {
            si (numerus == k)
            {
                redde &l->locus;
            }
            numerus++;
        }
    }
    redde NIHIL;
}

s32
castella_situs_index_purgare (
    CastellaSitusIndex* index)
{
    s32 numerus = ZEPHYRUM;
    s32 k;

    per (k = ZEPHYRUM; index && k < CASTELLA_SITUS_LOCI; k++)
    {
        si (index->loci[k].occupatus && !index->loci[k].vivus)
        {
            _locum_delere(index, &index->loci[k]);
            numerus++;
        }
    }
    redde numerus;
}
