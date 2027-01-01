/* probatio_ambulator_graniti.c - tholi graniti in insula vera: pes sub
 * solo, crista ad altitudinem suam, vestigium nudum, latere leni usque
 * ad cacumen itur, operarii quotlibet eadem faciunt */

#include "latina.h"
#include "ambulator_graniti.h"
#include "credo.h"
#include "genitor.h"
#include "genitor_tholus_graniti.h"
#include "mundus.h"
#include "mundus_solum.h"
#include "orbis.h"
#include "orbis_terrenum.h"
#include "piscina.h"
#include "terrenum.h"
#include "terrenum_tesserae.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define LATUS_INSULAE  DXII
#define PLAGAE_VIAE    VIII

nomen structura {
             Piscina* piscina;
       TerrenumRegio  regio;
       OrbisTerrenum* orbis;
} Insula;

interior vacuum
_insulam_parare (
            Insula* insula,
    CredoContextus* c)
{
           OrbisMundus  mundus = orbis_mundus(I);
    constans character* vitium;

    (vacuum)c;
    insula->piscina = piscina_generare_dynamicum(
        "probatio_ambulator_graniti", (memoriae_index)M * M);
    CREDO_NECESSE (insula->piscina != NIHIL);
    insula->regio = terrenum_regio(I, TERRENUM_PLAGA_PINETUM);
    mundus.formula.insulae_latus = LATUS_INSULAE;
    insula->orbis = orbis_terrenum_insulam_parare(insula->piscina,
        &mundus, LATUS_INSULAE + LXIV, &insula->regio, &vitium);
    CREDO_NECESSE (insula->orbis != NIHIL
        && insula->orbis->loca != NIHIL);
}

/* corpus ab ora recta ad medium currit; pars viae confecta */
interior f32
_ascendere (
                  TerrenumTesserae* t,
    constans AmbulatorSchistiLocus* q,
                               f32  radianes,
                               f32  extra,
                               f32* summum,
                               f32* pars_altitudinis)
{
             f32 a      = (f32)cos((f64)radianes);
             f32 b      = (f32)sin((f64)radianes);
             f32 u      = a * q->semilonga;
             f32 v      = b * q->dextra;
             f32 longa  = (f32)sqrt((f64)(u * u + v * v));
             f32 ultra;
             f32 x     = q->x;
             f32 z     = q->z;
             b32 stat  = FALSUM;
    MundusCorpus c;
          Mundus m;
             i32 k;
             f32 initium;
             f32 proximum;

    memset(&m, ZEPHYRUM, magnitudo(m));
    memset(&c, ZEPHYRUM, magnitudo(c));
    c.radius    = MUNDUS_CORPORIS_RADIUS;
    m.corpora   = &c;
    m.corporum  = I;
    /* primus locus extra oram ubi stari potest */
    per (ultra = extra; ultra < 40.0f && !stat; ultra += 1.5f)
    {
        f32 l = 1.0f + ultra / longa;

        x = q->x + (q->cursus_x * u - q->cursus_z * v) * l;
        z = q->z + (q->cursus_z * u + q->cursus_x * v) * l;
        per (k = ZEPHYRUM; k < XXXII; k++)
        {
            (vacuum)terrenum_tesserae_curare(t, x, z, IX);
        }
        m.solum  = terrenum_tesserae_solum(t);
        stat     = m.solum && mundus_corpus_ponere(&m, &c, x, z);
    }
    *summum            = -1000.0f;
    *pars_altitudinis  = 0.0f;
    si (!stat)
    {
        redde -1.0f;
    }
    initium = (f32)sqrt((f64)((c.x - q->x) * (c.x - q->x)
        + (c.z - q->z) * (c.z - q->z)));
    proximum = initium;
    per (k = ZEPHYRUM; k < 60 * XL; k++)
    {
        f32 d;

        c.intendit      = VERUM;
        c.currere_vult  = VERUM;
        c.intentum_x    = q->x - c.x;
        c.intentum_z    = q->z - c.z;
        d = (f32)sqrt((f64)(c.intentum_x * c.intentum_x
            + c.intentum_z * c.intentum_z));
        proximum  = d < proximum ? d : proximum;
        *summum   = c.y > *summum ? c.y : *summum;
        si (d < 1.5f)
        {
            frange;
        }
        si (k % XV == ZEPHYRUM)
        {
            (vacuum)terrenum_tesserae_curare(t, c.x, c.z, IX);
            m.solum = terrenum_tesserae_solum(t);
        }
        mundus_gradi(&m, 1.0f / 60.0f);
    }
    *pars_altitudinis = (*summum - q->pes) / q->altitudo;
    redde 1.0f - proximum / initium;
}

/* summum statuae (in axibus mundi) et rima sub ora */
interior vacuum
_formam_scrutari (
                   CredoContextus* c,
            constans TerrenumRegio* regio,
    constans AmbulatorSchistiLocus* q,
                  constans Statua* s,
                               b32 procul)
{
    StereometriaMatrix m       = ambulator_schisti_locatio(q);
                   f32 summum  = -1000.0f;
                   f32 imum    = 1000.0f;
                   i32 extra   = ZEPHYRUM;
                   i32 rimae   = ZEPHYRUM;
                   i32 k;

    (vacuum)c;
    per (k = ZEPHYRUM; k < s->verticum; k++)
    {
              constans f32* v = s->positiones + k * III;
        StereometriaVector  p = stereometria_punctum_transformare(m,
            stereometria_vector(v[ZEPHYRUM], v[I], v[II]), NIHIL);
                      f32 a = p.x - q->x;
                      f32 b = p.z - q->z;
                      f32 u = (a * q->cursus_x + b * q->cursus_z)
                          / q->semilonga;
                      f32 w = (-a * q->cursus_z + b * q->cursus_x)
                          / q->dextra;
                      f32 h = terrenum_altitudo(regio, p.x, p.z);

        summum  = p.y > summum ? p.y : summum;
        imum    = p.y < imum ? p.y : imum;
        /* saxa lapsa ultra pedem iacent, moles ipsa non */
        si (p.y > h + 6.0f && u * u + w * w > 1.1f)
        {
            extra++;
        }
        /* fundus formae supra solum pendet */
        si (p.y < q->pes + 0.2f && p.y > h)
        {
            rimae++;
        }
    }
    imprimere("   %s: %u triangula, crista %.1f (petita %.1f), fundus"
        " %.1f (pes %.1f), extra %u, rimae %u\n",
        procul ? "procul" : "prope", (insignatus integer)(s->indicum
        / III), (f64)summum, (f64)(q->pes + q->altitudo), (f64)imum,
        (f64)q->pes, (insignatus integer)extra,
        (insignatus integer)rimae);
    imprimere("     summum %.1f ex %.1f\n", (f64)(summum - q->pes),
        (f64)q->altitudo);
    CREDO_VERUM (fabs((f64)(summum - q->pes - q->altitudo))
        < (f64)(q->altitudo * (q->genus == ORBIS_LOCUS_STRUES ? 0.3f
            : q->genus == ORBIS_LOCUS_CIRCUS ? 0.2f : 0.12f)));
    CREDO_VERUM (imum < q->pes + 0.2f);
    /* circus: angulus solus ubi solum pedem fere tangit */
    CREDO_VERUM (rimae <= (q->genus == ORBIS_LOCUS_CIRCUS ? L
        : ZEPHYRUM));
    CREDO_VERUM (extra * L < s->verticum);
}

/* strues in collo non stat: facies quae deorsum spectant prope terram
 * (supra eam COLLI_IMUM .. COLLI_SUMMUM) parvae sint; unitates
 * quadratae.
 * Iuncturae rotundae inter saxa et saxa lapsa semper aliquid dant */
#define COLLI_IMUM    0.6f
#define COLLI_SUMMUM  5.0f
#define COLLUM_LICET  12.0f

/* iunctura tenuis inter duo saxa non est collum: infra faciem spatium
 * COLLI_IMUM sine saxo pateat */
interior b32
_apertum_infra (
       constans Statua* s,
    StereometriaMatrix  m,
                   f32  x,
                   f32  y,
                   f32  z)
{
    i32 k;

    per (k = ZEPHYRUM; k < s->verticum; k++)
    {
              constans f32* o = s->positiones + k * III;
        StereometriaVector  p = stereometria_punctum_transformare(m,
            stereometria_vector(o[ZEPHYRUM], o[I], o[II]), NIHIL);
        f32 a = p.x - x;
        f32 b = p.z - z;

        si (   a * a + b * b < 0.5f && p.y > y - COLLI_IMUM * II
            && p.y < y - 0.05f && s->normales[k * III + I] > 0.3f)
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

interior vacuum
_collum_scrutari (
            constans TerrenumRegio* regio,
    constans AmbulatorSchistiLocus* q,
                  constans Statua* s)
{
    StereometriaMatrix m      = ambulator_schisti_locatio(q);
                   f32 summa  = 0.0f;
                   i32 k;

    per (k = ZEPHYRUM; k + II < s->indicum; k += III)
    {
        StereometriaVector p[III];
        StereometriaVector a;
        StereometriaVector b;
                       f32 n_y;
                       f32 n;
                       f32 supra;
                       i32 i;

        per (i = ZEPHYRUM; i < III; i++)
        {
            constans f32* o = s->positiones + s->indices[k + i] * III;

            p[i] = stereometria_punctum_transformare(m,
                stereometria_vector(o[ZEPHYRUM], o[I], o[II]), NIHIL);
        }
        a      = stereometria_vector(p[I].x - p[ZEPHYRUM].x, p[I].y
            - p[ZEPHYRUM].y, p[I].z - p[ZEPHYRUM].z);
        b      = stereometria_vector(p[II].x - p[ZEPHYRUM].x, p[II].y
            - p[ZEPHYRUM].y, p[II].z - p[ZEPHYRUM].z);
        n_y    = a.z * b.x - a.x * b.z;
        /* area facierum, signum ex normalibus */
        n_y    = s->normales[s->indices[k] * III + I]
            < 0.0f ? -(f32)fabs((f64)n_y)
            : (f32)fabs((f64)n_y);
        n      = (a.y * b.z - a.z * b.y) * (a.y * b.z - a.z * b.y)
            + n_y * n_y + (a.x * b.y - a.y * b.x) * (a.x * b.y - a.y
                * b.x);
        supra  = (p[ZEPHYRUM].y + p[I].y + p[II].y) / 3.0f
            - terrenum_altitudo(regio, (p[ZEPHYRUM].x + p[I].x
                + p[II].x) / 3.0f, (p[ZEPHYRUM].z + p[I].z + p[II].z)
                / 3.0f);
        si (   n_y < 0.0f && n_y * n_y > 0.5f * n && supra > COLLI_IMUM
            && supra < COLLI_SUMMUM
            && _apertum_infra(s, m, (p[ZEPHYRUM].x + p[I].x + p[II].x)
                / 3.0f, (p[ZEPHYRUM].y + p[I].y + p[II].y) / 3.0f,
                (p[ZEPHYRUM].z + p[I].z + p[II].z) / 3.0f))
        {
            summa -= n_y * 0.5f;
        }
    }
    imprimere("   collum: facies inferae %.1f\n", (f64)summa);
    CREDO_VERUM (summa < COLLUM_LICET);
}

/* CIRCUS: petra solum excavatum tegit, lacum non tegit */
#define CIRCI_CELLULAE  100
#define CIRCI_CELLULA   4.0f

interior vacuum
_circum_scrutari (
            constans TerrenumRegio* regio,
    constans AmbulatorSchistiLocus* q,
                  constans Statua* s)
{
        hic_manens f32 summa[CIRCI_CELLULAE][CIRCI_CELLULAE];
    StereometriaMatrix m        = ambulator_schisti_locatio(q);
                   f32 radius   = q->longitudo * 0.42f;
                   i32 puncta   = ZEPHYRUM;
                   i32 eminent  = ZEPHYRUM;
                   i32 madida   = ZEPHYRUM;
                   i32 k;
                   s32 i;
                   s32 j;

    per (i = ZEPHYRUM; i < CIRCI_CELLULAE; i++)
    {
        per (j = ZEPHYRUM; j < CIRCI_CELLULAE; j++)
        {
            summa[i][j] = -1.0e6f;
        }
    }
    per (k = ZEPHYRUM; k < s->verticum; k++)
    {
              constans f32* o = s->positiones + k * III;
        StereometriaVector  p = stereometria_punctum_transformare(m,
            stereometria_vector(o[ZEPHYRUM], o[I], o[II]), NIHIL);

        i = (s32)floor((f64)((p.x - q->x) / CIRCI_CELLULA))
            + CIRCI_CELLULAE / II;
        j = (s32)floor((f64)((p.z - q->z) / CIRCI_CELLULA))
            + CIRCI_CELLULAE / II;
        si (   i >= 0 && j >= 0 && i < CIRCI_CELLULAE
            && j < CIRCI_CELLULAE && p.y > summa[i][j])
        {
            summa[i][j] = p.y;
        }
    }
    per (i = ZEPHYRUM; i < CIRCI_CELLULAE; i++)
    {
        per (j = ZEPHYRUM; j < CIRCI_CELLULAE; j++)
        {
            f32 x = ((f32)(i - CIRCI_CELLULAE / II) + 0.5f)
                * CIRCI_CELLULA;
            f32 z = ((f32)(j - CIRCI_CELLULAE / II) + 0.5f)
                * CIRCI_CELLULA;

            si (   x * x + z * z > radius * radius
                || summa[i][j] < -1.0e5f)
            {
                perge;
            }
            puncta++;
            eminent += terrenum_altitudo(regio, q->x + x, q->z + z)
                > summa[i][j] + 1.0f ? I : ZEPHYRUM;
            madida += summa[i][j] < q->solum ? I : ZEPHYRUM;
        }
    }
    imprimere("   circus: terra supra petram %u, lacus %u, ex %u\n",
        (insignatus integer)eminent, (insignatus integer)madida,
        (insignatus integer)puncta);
    CREDO_VERUM (puncta > C);
    CREDO_VERUM (eminent * L < puncta);
    CREDO_VERUM (madida * X > puncta);
}

/* tabulis paratis forma eadem fit, et pixela non copiantur */
interior vacuum
_tabulas_scrutari (
            CredoContextus* c,
    constans AmbulatorSchistiLocus* q,
           constans Statua* s,
           constans Statua* prima,
                   Piscina* piscina)
{
    Statua* alia = ambulator_graniti_struere(q, prima->texturae,
        prima->texturarum, VERUM, piscina);
       i32 k;

    (vacuum)c;
    CREDO_NECESSE (alia != NIHIL);
    CREDO_NECESSE (alia->verticum == s->verticum);
    CREDO_NECESSE (alia->indicum == s->indicum);
    CREDO_NECESSE (alia->texturarum == s->texturarum);
    CREDO_NECESSE (alia->materiarum == s->materiarum);
    CREDO_VERUM (memcmp(alia->positiones, s->positiones,
        (memoriae_index)s->verticum * III * magnitudo(f32))
        == ZEPHYRUM);
    CREDO_VERUM (memcmp(alia->normales, s->normales,
        (memoriae_index)s->verticum * III * magnitudo(f32))
        == ZEPHYRUM);
    CREDO_VERUM (memcmp(alia->indices, s->indices,
        (memoriae_index)s->indicum * magnitudo(i32)) == ZEPHYRUM);
    CREDO_VERUM (memcmp(alia->materiae, s->materiae,
        (memoriae_index)s->materiarum * magnitudo(StatuaMateria))
        == ZEPHYRUM);
    per (k = ZEPHYRUM; k < s->texturarum; k++)
    {
        /* pixela propria semen sequuntur, communia non */
        CREDO_VERUM (alia->texturae[k].pixela
            == prima->texturae[k].pixela);
    }
}

/* tholi et strues tabulas easdem habent (semen I): sic una copia
 * utrisque sufficit */
interior vacuum
_tabulas_conferre (
    constans Insula* insula)
{
    Statua* formae[II];
       i32  k;
       s32  i;

    formae[ZEPHYRUM] = formae[I] = NIHIL;
    per (i = ZEPHYRUM; i < insula->orbis->locorum; i++)
    {
        constans OrbisInsulaLocus* l = &insula->orbis->loca[i];
            AmbulatorSchistiLocus  q;
                              i32  f = l->genus == ORBIS_LOCUS_STRUES
                                  ? I : ZEPHYRUM;

        si (   (l->genus != ORBIS_LOCUS_STRUES
                && l->genus != ORBIS_LOCUS_THOLUS)
            || formae[f]
            || !ambulator_graniti_locum_ponere(l, &insula->regio, &q))
        {
            perge;
        }
        q.semen    = I;
        formae[f]  = ambulator_graniti_struere(&q, NIHIL, ZEPHYRUM,
            VERUM, insula->piscina);
    }
    CREDO_NECESSE (formae[ZEPHYRUM] != NIHIL && formae[I] != NIHIL);
    CREDO_VERUM (formae[ZEPHYRUM]->texturarum == III);
    CREDO_VERUM (formae[I]->texturarum == III);
    per (k = ZEPHYRUM; k < III; k++)
    {
        constans Imago* a = &formae[ZEPHYRUM]->texturae[k];
        constans Imago* b = &formae[I]->texturae[k];

        CREDO_NECESSE (a->latitudo == b->latitudo
            && a->altitudo == b->altitudo);
        CREDO_VERUM (memcmp(a->pixela, b->pixela, (memoriae_index)(
            a->latitudo * a->altitudo * IV)) == ZEPHYRUM);
    }
}

interior vacuum
_sectio_loca (
    CredoContextus* c)
{
                   Insula  insula;
    AmbulatorSchistiLocus  q;
    AmbulatorSchistiLocus  altera;
                      i32  stant   = ZEPHYRUM;
                      i32  petita  = ZEPHYRUM;
                   Statua* prima   = NIHIL;
                      s32  k;

    _insulam_parare(&insula, c);
    per (k = ZEPHYRUM; k < insula.orbis->locorum; k++)
    {
        constans OrbisInsulaLocus* l = &insula.orbis->loca[k];
                           Statua* s;
                              f32  u;
                              f32  v;
                              f32  imum = 1000.0f;

        si (   l->genus != ORBIS_LOCUS_THOLUS
            && l->genus != ORBIS_LOCUS_DIMIDIUS
            && l->genus != ORBIS_LOCUS_ACUS
            && l->genus != ORBIS_LOCUS_STRUES
            && l->genus != ORBIS_LOCUS_CIRCUS)
        {
            CREDO_FALSUM (ambulator_graniti_locum_ponere(l,
                &insula.regio, &q));
            perge;
        }
        petita++;
        si (!ambulator_graniti_locum_ponere(l, &insula.regio, &q))
        {
            imprimere("  genus %u (%.0f %.0f): mons superat\n",
                (insignatus integer)l->genus, (f64)l->x, (f64)l->z);
            perge;
        }
        stant++;
        CREDO_VERUM (ambulator_graniti_locum_ponere(l, &insula.regio,
            &altera));
        CREDO_VERUM (memcmp(&q, &altera, magnitudo(q)) == ZEPHYRUM);
        /* circus: pes intra oram suam iudicatur, in _circum_scrutari */
        per (u = q.genus == ORBIS_LOCUS_CIRCUS ? 2.0f : -1.0f;
            u <= 1.0f; u += 0.05f)
        {
            per (v = -1.0f; v <= 1.0f; v += 0.05f)
            {
                f32 a = u * q.semilonga;
                f32 b = v * q.dextra;
                f32 h;

                si (u * u + v * v > 1.0f)
                {
                    perge;
                }
                h = terrenum_altitudo(&insula.regio, q.x
                    + q.cursus_x * a - q.cursus_z * b, q.z
                    + q.cursus_z * a + q.cursus_x * b);
                imum = h < imum ? h : imum;
            }
        }
        CREDO_VERUM (q.pes < imum);
        imprimere("  genus %u (%.0f %.0f): %.0f x %.0f, alta %.0f,"
            " supra solum medium %.0f, cursus %.2f %.2f\n",
            (insignatus integer)q.genus, (f64)q.x, (f64)q.z,
            (f64)(q.semilonga * 2.0f), (f64)(q.dextra * 2.0f),
            (f64)q.altitudo, (f64)(q.pes + q.altitudo - q.solum),
            (f64)l->cursus_x, (f64)l->cursus_z);
        /* solum oppidi liberum */
        CREDO_VERUM (q.x < 40.0f || q.x > 420.0f || q.z < 1180.0f
            || q.z > 1692.0f);
        CREDO_VERUM (ambulator_graniti_solum_dare(&q, &insula.regio,
            insula.piscina));
        s = ambulator_graniti_struere(&q, NIHIL, ZEPHYRUM, VERUM,
            insula.piscina);
        CREDO_NECESSE (s != NIHIL);
        CREDO_VERUM (s->materiae[ZEPHYRUM].longinqua);
        prima = prima ? prima : s;
        _tabulas_scrutari(c, &q, s, prima, insula.piscina);
        _formam_scrutari(c, &insula.regio, &q, s, VERUM);
        si (q.genus == ORBIS_LOCUS_STRUES)
        {
            _collum_scrutari(&insula.regio, &q, s);
        }
        si (q.genus == ORBIS_LOCUS_CIRCUS)
        {
            _circum_scrutari(&insula.regio, &q, s);
        }
    }
    _tabulas_conferre(&insula);
    imprimere("tholi: %u stant ex %u\n", (insignatus integer)stant,
        (insignatus integer)petita);
    CREDO_VERUM (stant * IV >= petita * III);
    piscina_destruere(insula.piscina);
}

interior vacuum
_sectio_ascensus (
    CredoContextus* c)
{
              Insula insula;
    AmbulatorGraniti g;
                 i32 dorsa       = ZEPHYRUM;
                 i32 scandendae  = ZEPHYRUM;
                 i32 circi       = ZEPHYRUM;
                 s32 k;

    _insulam_parare(&insula, c);
    /* vestigia nuda, ut in ludo */
    CREDO_NECESSE (ambulator_graniti_incipere(&g, insula.piscina,
        insula.orbis->loca, insula.orbis->locorum, &insula.regio,
        100.0f, I, NIHIL, NIHIL));
    ambulator_graniti_regioni_dare(&g, NIHIL, &insula.regio);
    per (k = ZEPHYRUM; k < insula.orbis->locorum; k++)
    {
        AmbulatorSchistiLocus  q;
         TerrenumTesseraeOpus  opus;
             TerrenumTesserae* t;
                       Statua* s;
                      Piscina* labor;
                          i32  ad_cacumen = ZEPHYRUM;
                          i32  i;
                          b32  acus;

        si (!ambulator_graniti_locum_ponere(&insula.orbis->loca[k],
                &insula.regio, &q))
        {
            perge;
        }
        labor = piscina_generare_dynamicum("forma graniti",
            (memoriae_index)XVI * MXXIV * MXXIV);
        CREDO_NECESSE (labor != NIHIL);
        CREDO_VERUM (ambulator_graniti_solum_dare(&q, &insula.regio,
            labor));
        s = ambulator_graniti_struere(&q, NIHIL, ZEPHYRUM, FALSUM,
            labor);
        CREDO_NECESSE (s != NIHIL);
        imprimere("  genus %u (%.0f %.0f):\n",
            (insignatus integer)q.genus, (f64)q.x, (f64)q.z);
        _formam_scrutari(c, &insula.regio, &q, s, FALSUM);
        acus = q.genus == ORBIS_LOCUS_ACUS
            || q.genus == ORBIS_LOCUS_STRUES;
        si (acus)
        {
            piscina_destruere(labor);
            perge;
        }
        scandendae += q.genus != ORBIS_LOCUS_CIRCUS ? I : ZEPHYRUM;
        t = terrenum_tesserae_creare(&insula.regio, I, I, labor);
        CREDO_NECESSE (t != NIHIL);
        opus.pictura = s;
        opus.gressus = s;
        opus.locatio = ambulator_schisti_locatio(&q);
        CREDO_AEQUALIS_I32 (terrenum_tesserae_opera_ponere(t, &opus, I),
            I);
        si (q.genus == ORBIS_LOCUS_CIRCUS)
        {
            /* ab aperta parte ad lacum itur; murus non scanditur */
            per (i = ZEPHYRUM; i < XVI; i++)
            {
                f32 summum;
                f32 alta;
                f32 optimum = 1000.0f;
                f32 extra;

                /* ora aperta intra circulum est: a locis pluribus,
                 * semper extra cristam */
                per (extra = 2.0f; q.semilonga + extra > q.longitudo
                    * 0.6f; extra -= 8.0f)
                {
                    f32 via = _ascendere(t, &q, (f32)i * 6.2831853f
                        / 16.0f, extra, &summum, &alta);
                    f32 d = (1.0f - via) * (q.semilonga + extra);

                    optimum = via >= 0.0f && d < optimum ? d : optimum;
                }
                imprimere(" %.0f", (f64)optimum);
                ad_cacumen += optimum < q.longitudo * 0.32f ? I
                    : ZEPHYRUM;
            }
            imprimere(" : ad lacum %u ex 16\n",
                (insignatus integer)ad_cacumen);
            CREDO_VERUM (ad_cacumen > ZEPHYRUM);
            CREDO_VERUM (ad_cacumen < XII);
            circi++;
            terrenum_tesserae_destruere(t);
            piscina_destruere(labor);
            perge;
        }
        {
            /* axes genitoris: x = dextra, z = contra cursum */
            f64 a = (f64)q.via * 0.017453292519943295;
            f32 summum;
            f32 alta;
            f32 radianes = (f32)atan2(cos(a) / (f64)q.dextra,
                -sin(a) / (f64)q.semilonga);
            f32 via;

            /* pes dorsi intra vestigium nudum: extra silva est */
            via = _ascendere(t, &q, radianes, -2.0f, &summum, &alta);
            imprimere("     DORSUM %.0f clivus %.2f: %.0f %%,"
                " altitudinis %.0f %%\n",
                (f64)q.via, (f64)q.clivus,
                (f64)via * 100.0, (f64)alta * 100.0);
            dorsa += via > 0.85f && alta > 0.7f ? I : ZEPHYRUM;
        }
        per (i = ZEPHYRUM; i < PLAGAE_VIAE; i++)
        {
            f32 summum;
            f32 alta;
            f32 via = _ascendere(t, &q, (f32)i * 6.2831853f
                / (f32)PLAGAE_VIAE, 4.0f, &summum, &alta);

            ad_cacumen += via > 0.85f && alta > 0.7f ? I : ZEPHYRUM;
            imprimere("     via %u: %.0f %%, altitudinis %.0f %%\n",
                (insignatus integer)(i * XLV), (f64)via * 100.0,
                (f64)alta * 100.0);
        }
        imprimere("   ad cacumen: %u ex %u\n",
            (insignatus integer)ad_cacumen,
            (insignatus integer)PLAGAE_VIAE);
        terrenum_tesserae_destruere(t);
        piscina_destruere(labor);
    }
    /* semper latus patet, nisi mons ipse praeceps viam claudit */
    imprimere("  dorsa ad cacumen: %u ex %u\n",
        (insignatus integer)dorsa,
        (insignatus integer)scandendae);
    CREDO_VERUM (dorsa * X >= scandendae * IX);
    CREDO_AEQUALIS_I32 (circi, IV);
    CREDO_VERUM (g.formae.locorum > X);
    imprimere("  strues: %u\n", (insignatus integer)g.strues.locorum);
    CREDO_VERUM (g.strues.locorum > X);
    ambulator_schisti_finire(&g.formae);
    ambulator_schisti_finire(&g.strues);
    piscina_destruere(insula.piscina);
}

/* eaedem formae in operario et sine eo; loculi numquam superantur */
interior vacuum
_sectio_opera (
    CredoContextus* c)
{
     OrbisInsulaLocus loca[IV];
        TerrenumRegio regio = terrenum_regio(I,
            TERRENUM_PLAGA_PINETUM);
              Piscina* piscina = piscina_generare_dynamicum(
                  "probatio_ambulator_graniti",
                  (memoriae_index)XVI * MXXIV * MXXIV);
                  i32 notae[II];
                  i32 k;

    (vacuum)c;
    CREDO_NECESSE (piscina != NIHIL);
    memset(loca, ZEPHYRUM, magnitudo(loca));
    per (k = ZEPHYRUM; k < IV; k++)
    {
        loca[k].genus      = k == I ? ORBIS_LOCUS_DIMIDIUS
            : k == II ? ORBIS_LOCUS_ACUS : k == III
            ? ORBIS_LOCUS_STRUES : ORBIS_LOCUS_THOLUS;
        loca[k].x          = (f32)k * 150.0f;
        loca[k].cursus_x   = 1.0f;
        loca[k].longitudo  = 60.0f;
        loca[k].latitudo   = 50.0f;
        loca[k].imum       = terrenum_altitudo(&regio, loca[k].x, 0.0f);
        loca[k].altitudo   = 45.0f;
        loca[k].semen      = k + IX;
    }
    loca[III].x          = 150.0f;
    loca[III].z          = 90.0f;
    loca[III].longitudo  = 40.0f;
    loca[III].latitudo   = 15.0f;
    loca[III].altitudo   = 20.0f;
    loca[III].imum       = terrenum_altitudo(&regio, 150.0f, 90.0f);
    per (k = ZEPHYRUM; k < II; k++)
    {
        AmbulatorGraniti g;
           TerrenumRegio periens = regio;
                     i32 i;
                     i32 n;

        CREDO_NECESSE (ambulator_graniti_incipere(&g, piscina, loca,
            IV, &periens, 60.0f, (s32)k, NIHIL, NIHIL));
        CREDO_AEQUALIS_I32 (g.formae.locorum, III);
        CREDO_AEQUALIS_I32 (g.strues.locorum, I);
        /* regio vocantis perit antequam forma struitur, ut in ludo */
        memset(&periens, 0x5A, magnitudo(periens));
        ambulator_schisti_omnia(&g.formae, 150.0f, 0.0f);
        ambulator_schisti_omnia(&g.strues, 150.0f, 0.0f);
        CREDO_AEQUALIS_I32 (g.formae.numerus, III);
        CREDO_AEQUALIS_I32 (g.strues.numerus, I);
        notae[k] = 2166136261U;
        per (n = ZEPHYRUM; n < IV; n++)
        {
            constans AmbulatorSchisti* f = n < III ? &g.formae
                : &g.strues;
            constans Statua* s = f->picturae[n % III].statua;
            constans     i8* o = (constans i8*)s->positiones;

            CREDO_VERUM (s->texturae[ZEPHYRUM].pixela
                == f->texturae[ZEPHYRUM].pixela);
            per (i = ZEPHYRUM; i < s->verticum * XII; i++)
            {
                notae[k] = (notae[k] ^ (i32)o[i]) * 16777619U;
            }
        }
        per (n = ZEPHYRUM; n < III; n++)
        {
            constans AmbulatorSchistiLocus* q = &g.formae.loca[n];

            CREDO_VERUM (q->x == (f32)n * 150.0f);
            CREDO_AEQUALIS_I32 (q->ora ? I : ZEPHYRUM,
                q->genus == ORBIS_LOCUS_THOLUS ? I : ZEPHYRUM);
            per (i = ZEPHYRUM; q->ora && i < AMBULATOR_SCHISTI_ORAE;
                i++)
            {
                notae[k] = (notae[k] ^ (i32)(q->ora[i] * 1.0e6f))
                    * 16777619U;
            }
            notae[k] = (notae[k] ^ (i32)(q->via * 100.0f)
                ^ (i32)(q->clivus * 1.0e6f)) * 16777619U;
        }
        CREDO_VERUM (g.formae.vicinae <= AMBULATOR_SCHISTI_VICINAE);
        ambulator_schisti_finire(&g.formae);
        ambulator_schisti_finire(&g.strues);
    }
    CREDO_AEQUALIS_I32 (notae[ZEPHYRUM], notae[I]);
    piscina_destruere(piscina);
}

/* omnis fractura ad pedem patet: rima clausa oculum refert */
interior vacuum
_sectio_fracturarum (
    CredoContextus* c)
{
    constans Genitor* g = genitor_tholus_graniti();
      GenitorPetitio  petitio;
                 i32  numerus;
                 i32  semen;

    (vacuum)c;
    per (semen = I; semen <= XL; semen++)
    {
        genitor_petitio_ordinaria(g, &petitio);
        petitio.semen = semen;
        (vacuum)genitor_valorem_ponere(g, &petitio,
            genitor_parametrum_invenire(g, "cicatrices"), 0.85f);
        (vacuum)genitor_valorem_ponere(g, &petitio,
            genitor_parametrum_invenire(g, "via"),
            (f32)(semen * 9u));
        numerus = ZEPHYRUM;
        CREDO_VERUM (genitor_tholi_fracturae_apertae(&petitio,
            &numerus));
        CREDO_VERUM (numerus > ZEPHYRUM);
    }
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "opera", _sectio_opera, NIHIL, NIHIL, "gravis", NIHIL },
    { "loca", _sectio_loca, NIHIL, NIHIL, "gravis", NIHIL },
    { "ascensus", _sectio_ascensus, NIHIL, NIHIL, "gravis", NIHIL },
    { "fracturae", _sectio_fracturarum, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("ambulator_graniti", SECTIONES);
}
