/* probatio_oppidum_specula.c - hiatus ad vallem in serie extima: ubi sit,
 * quid ceteris domibus fiat, quomodo in ea stetur */

#include "latina.h"
#include "credo.h"
#include "mundus.h"
#include "mundus_solum.h"
#include "oppidum.h"
#include "oppidum_iudicium.h"
#include "oppidum_rete.h"
#include "oppidum_specula.h"
#include "oppidum_statua.h"
#include "piscina.h"
#include "statua.h"
#include <math.h>
#include <string.h>

#define U        OPPIDUM_UNITAS
#define ORA      (U * 104)      /* hic rupes cadit */
#define FUNDUS   (U * 24)
#define LIBRA    (U * 27)
#define SICCA    (-U * 1000)
#define SEMINA   CC
#define TABULAE_LATUS  200
#define CELLA          0.25f

/* clivus lenis, rupes, flumen; @datum: s32, latus fluminis (0: ubique) */
interior s32
_altitudo (
    constans vacuum* datum,
                s32  x,
                s32  z)
{
    s32 lateris  = (x < ZEPHYRUM ? -x : x) - U * XL;
    s32 y        = U * CIV - z * III / X;

    (vacuum)datum;
    y -= lateris > ZEPHYRUM ? lateris / V : ZEPHYRUM;
    si (z > ORA)
    {
        y -= (z - ORA) * III;
        y = y < FUNDUS ? FUNDUS : y;
    }
    redde y;
}

interior s32
_aqua (
    constans vacuum* datum,
                s32  x,
                s32  z)
{
    s32 latus = *(constans s32*)datum;

    redde z > ORA && (s64)x * latus >= ZEPHYRUM ? LIBRA : SICCA;
}

interior Oppidum*
_oppidum (
         Piscina* p,
             i32  semen,
             b32  specula,
    constans s32* latus)
{
    OppidumPraecepta q = oppidum_praecepta_ordinaria();

    q.semen    = semen;
    q.specula  = specula;
    q.aqua     = _aqua;
    redde oppidum_struere(p, &q, _altitudo, latus);
}

/* consilium domus idem? pedes ad solum mutatum pertinent */
interior b32
_eadem (
    constans OppidumAedificium* a,
    constans OppidumAedificium* b)
{
    OppidumAedificium q = *a;

    memcpy(q.pes, b->pes, magnitudo(q.pes));
    redde memcmp(&q, b, magnitudo(q)) == ZEPHYRUM;
}

interior vacuum
_sectio_semina (
    CredoContextus* c)
{
        s32 latus       = ZEPHYRUM;
        s32 inventae    = ZEPHYRUM;
        s32 aquosae     = ZEPHYRUM;
        s32 stantes     = ZEPHYRUM;
        s32 mutatae     = ZEPHYRUM;
        s32 vitia       = ZEPHYRUM;
        s32 disiunctae  = ZEPHYRUM;
        i32 semen;

    per (semen = I; semen <= SEMINA; semen++)
    {
                Piscina* p = piscina_generare_dynamicum("specula",
                    1048576);
                Oppidum* a = _oppidum(p, semen, FALSUM, &latus);
                Oppidum* b = _oppidum(p, semen, VERUM, &latus);
        OppidumIudicium  i_a;
        OppidumIudicium  i_b;
            OppidumRete* r;
                    s32  k;
                    s32  n = ZEPHYRUM;

        CREDO_NECESSE(a && b);
        CREDO_VERUM(!a->specula.adest);
        si (b->specula.adest)
        {
            inventae++;
            aquosae += b->specula.aqua_visa ? I : ZEPHYRUM;
            CREDO_NECESSE(a->aedificiorum == b->aedificiorum);
            per (k = ZEPHYRUM; k < a->aedificiorum; k++)
            {
                mutatae += k != b->specula.aedificium
                    && !_eadem(&a->aedificia[k], &b->aedificia[k]);
            }
            CREDO_NECESSE(oppidum_iudicare(p, a, &i_a)
                && oppidum_iudicare(p, b, &i_b));
            vitia += oppidum_iudicii_vitia(&i_b)
                > oppidum_iudicii_vitia(&i_a);
            CREDO_NECESSE_NON_NIHIL(r = oppidum_rete_nudum_struere(p,
                    b));
            per (k = ZEPHYRUM; k < r->stationum; k++)
            {
                constans OppidumRetisStatio* s = &r->stationes[k];

                si (oppidum_in_aedificio(b, s->x, s->z)
                    == b->specula.aedificium)
                {
                    n++;
                    disiunctae += r->puncta[s->punctum].numerus
                        == ZEPHYRUM;
                }
            }
            stantes += n >= II;
        }
        piscina_destruere(p);
    }
    (vacuum)c;
    CREDO_MAIOR_S32(inventae, SEMINA * IX / X);
    CREDO_MAIOR_S32(aquosae, inventae * IX / X);
    CREDO_AEQUALIS_S32(mutatae, ZEPHYRUM);
    CREDO_AEQUALIS_S32(vitia, ZEPHYRUM);
    CREDO_AEQUALIS_S32(stantes, inventae);
    CREDO_AEQUALIS_S32(disiunctae, ZEPHYRUM);
}

/* flumen in latere uno: specula illuc it */
interior vacuum
_sectio_prospectus (
    CredoContextus* c)
{
    s32 summa[II];
    s32 k;
    i32 semen;

    per (k = ZEPHYRUM; k < II; k++)
    {
        s32 latus = k ? I : -I;

        summa[k] = ZEPHYRUM;
        per (semen = I; semen <= XX; semen++)
        {
            Oppidum* o = _oppidum(c->piscina, semen, VERUM, &latus);

            CREDO_NECESSE_NON_NIHIL(o);
            summa[k] += o->specula.adest ? o->specula.x / U : ZEPHYRUM;
        }
    }
    CREDO_MAIOR_S32(summa[I], summa[ZEPHYRUM] + C);
}

interior vacuum
_statuam_calcare (
        MundusSolum* s,
    constans Statua* statua)
{
    i32 k;

    per (k = ZEPHYRUM; k + II < statua->indicum; k += III)
    {
        constans f32* a = &statua->positiones[statua->indices[k] * III];
        constans f32* b = &statua->positiones[statua->indices[k + I]
            * III];
        constans f32* e = &statua->positiones[statua->indices[k + II]
            * III];
        f32 area = (b[ZEPHYRUM] - a[ZEPHYRUM]) * (e[II] - a[II])
            - (e[ZEPHYRUM] - a[ZEPHYRUM]) * (b[II] - a[II]);
        f32 x0 = (f32)fmin(fmin(a[ZEPHYRUM], b[ZEPHYRUM]), e[ZEPHYRUM]);
        f32 x1 = (f32)fmax(fmax(a[ZEPHYRUM], b[ZEPHYRUM]), e[ZEPHYRUM]);
        f32 z0 = (f32)fmin(fmin(a[II], b[II]), e[II]);
        f32 z1 = (f32)fmax(fmax(a[II], b[II]), e[II]);
        s32 i;
        s32 j;

        si (area > -1.0e-6f && area < 1.0e-6f)
        {
            perge;
        }
        per (j = (s32)((z0 - s->origo_z) / CELLA); j <= (s32)((z1
            - s->origo_z) / CELLA); j++)
        {
            per (i = (s32)((x0 - s->origo_x) / CELLA); i <= (s32)((x1
                - s->origo_x) / CELLA); i++)
            {
                f32 x = s->origo_x + ((f32)i + 0.5f) * CELLA;
                f32 z = s->origo_z + ((f32)j + 0.5f) * CELLA;
                f32 u = ((b[ZEPHYRUM] - x) * (e[II] - z) - (e[ZEPHYRUM]
                    - x) * (b[II] - z)) / area;
                f32 v = ((e[ZEPHYRUM] - x) * (a[II] - z) - (a[ZEPHYRUM]
                    - x) * (e[II] - z)) / area;
                f32 y;
                s32 q = j * TABULAE_LATUS + i;

                si (   i < ZEPHYRUM || j < ZEPHYRUM
                    || i >= TABULAE_LATUS
                    || j >= TABULAE_LATUS || u < -0.001f || v < -0.001f
                    || u + v > 1.001f)
                {
                    perge;
                }
                y = u * a[I] + v * b[I] + (1.0f - u - v) * e[I];
                si (y > s->altitudines[q])
                {
                    s->altitudines[q] = y;
                }
            }
        }
    }
}

/* a via ad murum itur; ultra eum ambulando non caditur, saltu licet */
interior vacuum
_sectio_murus (
    CredoContextus* c)
{
                    s32  latus = ZEPHYRUM;
                Oppidum* o;
            OppidumPars* partes;
            MundusSolum  solum;
           MundusCorpus  corpus;
                 Mundus  mundus;
constans OppidumSpecula* q;
                    f32  f_x;
                    f32  f_z;
                    f32  secus;
                    s32  numerus;
                    s32  k;

    memset(&solum, ZEPHYRUM, magnitudo(solum));
    memset(&corpus, ZEPHYRUM, magnitudo(corpus));
    memset(&mundus, ZEPHYRUM, magnitudo(mundus));
    CREDO_NECESSE_NON_NIHIL(o = _oppidum(c->piscina, II, VERUM,
            &latus));
    CREDO_NECESSE(o->specula.adest);
    CREDO_NECESSE_NON_NIHIL(partes = (OppidumPars*)piscina_allocare(
        c->piscina, OPPIDUM_PARTES_MAXIMAE * magnitudo(OppidumPars)));
    numerus = (s32)oppidum_statuas_struere(c->piscina, o, NIHIL,
        NIHIL, OPPIDUM_GRADUS_MOENIA, partes);
    CREDO_NECESSE(numerus > ZEPHYRUM);
    q               = &o->specula;
    f_x             = (f32)q->d_x / 1024.0f;
    f_z             = (f32)q->d_z / 1024.0f;
    solum.latitudo  = TABULAE_LATUS;
    solum.altitudo  = TABULAE_LATUS;
    solum.origo_x      = (f32)(q->x / U) - (f32)TABULAE_LATUS * CELLA
        * 0.5f;
    solum.origo_z      = (f32)(q->z / U) - (f32)TABULAE_LATUS * CELLA
        * 0.5f;
    solum.genera       = (i8*)piscina_allocare(c->piscina, TABULAE_LATUS
        * TABULAE_LATUS);
    solum.altitudines  = (f32*)piscina_allocare(c->piscina,
        TABULAE_LATUS * TABULAE_LATUS * magnitudo(f32));
    CREDO_NECESSE(solum.genera && solum.altitudines);
    per (k = ZEPHYRUM; k < TABULAE_LATUS * TABULAE_LATUS; k++)
    {
        f32 x = solum.origo_x + ((f32)(k % TABULAE_LATUS) + 0.5f)
            * CELLA;
        f32 z = solum.origo_z + ((f32)(k / TABULAE_LATUS) + 0.5f)
            * CELLA;

        solum.genera[k]       = (i8)MUNDUS_SOLUM_GRESSIBILE;
        solum.altitudines[k]  = (f32)oppidum_solum(o, (s32)(x * (f32)U),
            (s32)(z * (f32)U)) / (f32)U;
    }
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        si (partes[k].gressus)
        {
            _statuam_calcare(&solum, partes[k].gressus);
        }
    }
    corpus.radius    = MUNDUS_CORPORIS_RADIUS;
    mundus.solum     = &solum;
    mundus.corpora   = &corpus;
    mundus.corporum  = I;
    {
        constans OppidumAedificium* a = &o->aedificia[q->aedificium];
                               f32  profunda = (f32)(a->z[III]
                                   - a->z[ZEPHYRUM]) / (f32)U;

        secus = (f32)(a->x[II] - a->x[III]) / (f32)U * 0.25f;
        /* in via */
        CREDO_NECESSE(mundus_corpus_ponere(&mundus, &corpus,
            (f32)q->x / (f32)U + f_z * secus - f_x * (profunda + 0.8f),
            (f32)q->z / (f32)U - f_x * secus - f_z * (profunda
                + 0.8f)));
    }
    per (k = ZEPHYRUM; k < 600; k++)
    {
        corpus.intendit    = VERUM;
        corpus.intentum_x  = f_x;
        corpus.intentum_z  = f_z;
        mundus_gradi(&mundus, 1.0f / 60.0f);
    }
    CREDO_GRADUS("stat in pavimento ad murum");
    CREDO_VERUM(fabs((f64)(corpus.y - (f32)o->aedificia[
        q->aedificium].cornix / (f32)U)) < 0.1);
    {
        f32 ante = (corpus.x - (f32)q->x / (f32)U) * f_x + (corpus.z
            - (f32)q->z / (f32)U) * f_z;

        CREDO_VERUM(ante > -0.6f && ante < 1.0f);
    }
    CREDO_GRADUS("saltu murus transitur");
    corpus.salire_vult = VERUM;
    per (k = ZEPHYRUM; k < 180; k++)
    {
        corpus.intendit    = VERUM;
        corpus.intentum_x  = f_x;
        corpus.intentum_z  = f_z;
        mundus_gradi(&mundus, 1.0f / 60.0f);
    }
    CREDO_VERUM(corpus.y < (f32)o->aedificia[q->aedificium].cornix
        / (f32)U - 3.0f);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "semina", _sectio_semina, NIHIL, NIHIL, NIHIL, NIHIL },
    { "prospectus", _sectio_prospectus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "murus", _sectio_murus, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("oppidum_specula", SECTIONES);
}
