/* probatio_genitor_rupes_tofi.c - rupes tofi: iuncturae petrae, tres
 * vultus ex strue, strata semine immota, plagulae mundorum. */

#include "latina.h"
#include "chorda.h"
#include "credo.h"
#include "filum.h"
#include "piscina.h"
#include "genitor_rupes_tofi.h"
#include "genitor_scaena_plagula.h"
#include "genitores.h"
#include "genitores_ordinarii.h"
#include "stereometria.h"
#include "tofus.h"
#include <string.h>

interior Piscina*
_piscina (vacuum)
{
    redde piscina_generare_dynamicum("probatio_rupes_tofi",
        (memoriae_index)XVI * MXXIV * MXXIV);
}

interior vacuum
_ponere (
        GenitorPetitio* p,
    constans character* titulus,
                   f32  valor)
{
    s32 k = genitor_parametrum_invenire(genitor_rupes_tofi(), titulus);

    CREDO_NECESSE (k >= ZEPHYRUM);
    CREDO_VERUM (genitor_valorem_ponere(genitor_rupes_tofi(), p, k,
        valor));
}

/* rupes parva, craticula crassa: probatio celeris */
interior vacuum
_parvam_petere (
    GenitorPetitio* p,
               f32  strues)
{
    genitor_petitio_ordinaria(genitor_rupes_tofi(), p);
    _ponere(p, "longitudo", 48.0f);
    _ponere(p, "cella", 1.0f);
    _ponere(p, "strues", strues);
    _ponere(p, "color", (f32)TOFUS_COLOR_CANUS);
}

interior Statua*
_gignere (
    constans GenitorPetitio* p,
                    Piscina* piscina)
{
    Statua* s = genitor_gignere(genitor_rupes_tofi(), p, piscina);

    CREDO_NECESSE (s != NIHIL);
    redde s;
}

/* areae supra humum: tectorum (deorsum versa) et clivorum frontis */
interior vacuum
_areas_metiri (
    constans Statua* s,
                f32* tecta,
                f32* clivi)
{
    i32 k;
    i32 a;

    *tecta = 0.0f;
    *clivi = 0.0f;
    per (k = ZEPHYRUM; k + II < s->indicum; k += III)
    {
        StereometriaVector p[III];
        StereometriaVector n;
                       f32 area;

        per (a = ZEPHYRUM; a < III; a++)
        {
            constans f32* v = s->positiones + s->indices[k + a] * III;

            p[a] = stereometria_vector(v[ZEPHYRUM], v[I], v[II]);
        }
        n = stereometria_crux(stereometria_subtrahere(p[I],
            p[ZEPHYRUM]), stereometria_subtrahere(p[II], p[ZEPHYRUM]));
        area = stereometria_longitudo(n);
        si (p[ZEPHYRUM].y < 0.5f)
        {
            perge;
        }
        si (n.y < -0.8f * area)
        {
            *tecta += area * 0.5f;
        }
        si (   n.y > 0.35f * area && n.y < 0.85f * area
            && n.z > 0.3f * area)
        {
            *clivi += area * 0.5f;
        }
    }
}

interior vacuum
_sectio_iuncturae (
    CredoContextus* c)
{
    GenitorPetitio p;
     TofusIunctura prior;
     TofusIunctura j;
               f32 spatium;
               f32 variatio;
               f32 minimum = 1000.0f;
               f32 maximum = 0.0f;
               s32 k;

    (vacuum)c;
    genitor_petitio_ordinaria(genitor_rupes_tofi(), &p);
    per (spatium = 1.0f; spatium <= 40.0f; spatium += 13.0f)
    {
        per (variatio = 0.0f; variatio <= 1.0f; variatio += 0.5f)
        {
            _ponere(&p, "spatium", spatium);
            _ponere(&p, "variatio", variatio);
            CREDO_NECESSE (tofus_iuncturam_quaerere(p.valores, ZEPHYRUM,
                -CC, &prior));
            per (k = -CC + I; k <= CC; k++)
            {
                CREDO_NECESSE (tofus_iuncturam_quaerere(p.valores,
                    ZEPHYRUM, k, &j));
                si (!(j.locus > prior.locus))
                {
                    CREDO_VERUM (j.locus > prior.locus);
                }
                prior = j;
            }
            /* spatium medium est quod petitur */
            CREDO_VERUM (j.locus > (CC - I) * tofus_unitates(spatium)
                && j.locus < (CC + II) * tofus_unitates(spatium));
        }
    }

    /* inaequales: duae prope, alibi spatium latum (10.2.3) */
    _ponere(&p, "spatium", 14.0f);
    _ponere(&p, "variatio", 0.8f);
    (vacuum)tofus_iuncturam_quaerere(p.valores, ZEPHYRUM, ZEPHYRUM,
        &prior);
    per (k = I; k <= XL; k++)
    {
        (vacuum)tofus_iuncturam_quaerere(p.valores, ZEPHYRUM, k, &j);
        minimum = j.locus - prior.locus < minimum
            ? j.locus - prior.locus : minimum;
        maximum = j.locus - prior.locus > maximum
            ? j.locus - prior.locus : maximum;
        CREDO_VERUM (j.hiatus >= 0.0f
            && j.hiatus <= tofus_unitates(2.0f));
        prior = j;
    }
    CREDO_VERUM (maximum > minimum * 2.5f);
    CREDO_FALSUM (tofus_iuncturam_quaerere(NIHIL, ZEPHYRUM, I, &j));
    CREDO_FALSUM (tofus_iuncturam_quaerere(p.valores, ZEPHYRUM, I,
        NIHIL));
}

interior vacuum
_sectio_vultus (
    CredoContextus* c)
{
    GenitorPetitio  p;
            Statua* s;
            Statua* t;
               f32  tecta[III];
               f32  clivi[III];
               i32  k;
           Piscina* piscina;

    (vacuum)c;
    per (k = ZEPHYRUM; k < III; k++)
    {
        piscina = _piscina();
        CREDO_NECESSE (piscina != NIHIL);
        _parvam_petere(&p, (f32)k);
        s = _gignere(&p, piscina);
        CREDO_AEQUALIS_I32 (s->materiarum, I);
        _areas_metiri(s, &tecta[k], &clivi[k]);
        si (k == TOFUS_PILEUS)
        {
            t = _gignere(&p, piscina);
            CREDO_VERUM (s->verticum == t->verticum
                && memcmp(s->positiones, t->positiones,
                    (memoriae_index)s->verticum * III * magnitudo(f32))
                    == ZEPHYRUM);
        }
        piscina_destruere(piscina);
    }
    /* cavum tectum verum habet, murus nullum fere; clivi in
     * stratis mollibus soli */
    CREDO_VERUM (tecta[TOFUS_PILEUS] > 15.0f);
    CREDO_VERUM (tecta[TOFUS_PILEUS] > 5.0f * tecta[TOFUS_MURUS]);
    CREDO_VERUM (tecta[TOFUS_GRADUS] > 5.0f * tecta[TOFUS_MURUS]);
    CREDO_VERUM (clivi[TOFUS_PILEUS] > 3.0f * clivi[TOFUS_MURUS]);
    CREDO_VERUM (clivi[TOFUS_GRADUS] > 3.0f * clivi[TOFUS_MURUS]);
}

/* altitudo media tecti cavi, per aream */
interior f32
_altitudo_tecti (
    constans Statua* s)
{
    f32 summa  = 0.0f;
    f32 tota   = 0.0f;
    i32 k;

    per (k = ZEPHYRUM; k + II < s->indicum; k += III)
    {
        constans f32* a = s->positiones + s->indices[k] * III;
        constans f32* b = s->positiones + s->indices[k + I] * III;
        constans f32* d = s->positiones + s->indices[k + II] * III;
        StereometriaVector n = stereometria_crux(
            stereometria_vector(b[ZEPHYRUM] - a[ZEPHYRUM], b[I] - a[I],
                b[II] - a[II]),
            stereometria_vector(d[ZEPHYRUM] - a[ZEPHYRUM], d[I] - a[I],
                d[II] - a[II]));
        f32 area = stereometria_longitudo(n);

        si (a[I] > 0.5f && n.y < -0.95f * area)
        {
            summa  += a[I] * area;
            tota   += area;
        }
    }
    redde tota > 0.0f ? summa / tota : 0.0f;
}

/* 1.3: strata altitudinem suam tenent, quodcumque semen est */
interior vacuum
_sectio_strata_immota (
    CredoContextus* c)
{
    GenitorPetitio  p;
            Strues  strues;
               f32  altitudo;
               i32  k;
           Piscina* piscina = _piscina();

    (vacuum)c;
    CREDO_NECESSE (piscina != NIHIL);
    _parvam_petere(&p, (f32)TOFUS_PILEUS);
    CREDO_NECESSE (tofus_struem_parare(p.valores, 18.0f, &strues));
    per (k = I; k <= III; k++)
    {
        p.semen   = k * VII;
        altitudo  = _altitudo_tecti(_gignere(&p, piscina));
        CREDO_VERUM (altitudo > strues.strata[I].imum - 0.6f
            && altitudo < strues.strata[I].imum + 0.2f);
    }
    CREDO_FALSUM (tofus_struem_parare(NIHIL, 18.0f, &strues));
    CREDO_FALSUM (tofus_struem_parare(p.valores, 18.0f, NIHIL));
    piscina_destruere(piscina);
}

/* fines parametrorum: res semper nascitur */
interior vacuum
_sectio_fines (
    CredoContextus* c)
{
    constans Genitor* g        = genitor_rupes_tofi();
                 i32  numerus  = genitor_parametra_numerus(g);
      GenitorPetitio  p;
                 i32  finis;
                 i32  k;

    (vacuum)c;
    per (finis = ZEPHYRUM; finis < II; finis++)
    {
        Piscina* piscina = _piscina();

        CREDO_NECESSE (piscina != NIHIL);
        genitor_petitio_ordinaria(g, &p);
        per (k = ZEPHYRUM; k < numerus; k++)
        {
            constans GenitorParametrum* q = genitor_parametrum(g, k);

            p.valores[k] = finis ? q->maximum : q->minimum;
        }
        _ponere(&p, "cella", 0.0f);
        (vacuum)_gignere(&p, piscina);
        piscina_destruere(piscina);
    }
}

interior vacuum
_sectio_mundi (
    CredoContextus* c)
{
    hic_manens constans character* constans VIAE[II] = {
        "genitores/rupes_tofi/mundi/rupes_tofi.stml",
        "genitores/rupes_tofi/mundi/tres_strues.stml"
    };
    hic_manens constans i32  RES[II] = { I, III };
       GenitorScaenaPlagula  plagula;
                  Genitores  index;
                        i32  k;
                    Piscina* piscina = _piscina();

    (vacuum)c;
    CREDO_NECESSE (piscina != NIHIL);
    genitores_initiare(&index);
    CREDO_VERUM (genitores_ordinarios_addere(&index));
    CREDO_VERUM (genitores_invenire(&index, "rupes_tofi")
        == genitor_rupes_tofi());
    per (k = ZEPHYRUM; k < II; k++)
    {
        chorda textus = filum_legere_totum(VIAE[k], piscina);

        CREDO_NECESSE (textus.mensura > ZEPHYRUM);
        CREDO_VERUM (genitor_scaena_plagula_legere(&index, textus,
            piscina, NIHIL, NIHIL, &plagula));
        CREDO_AEQUALIS_I32 (plagula.descriptio.regularum, RES[k]);
    }
    piscina_destruere(piscina);
}

/* 2.3: stratum quodque colorem suum habet; forma eadem ac cana */
interior vacuum
_sectio_colores (
    CredoContextus* c)
{
      GenitorPetitio  p;
     constans Statua* cana;
     constans Statua* picta;
                 i32  k;
             Piscina* piscina = _piscina();

    (vacuum)c;
    CREDO_NECESSE (piscina != NIHIL);
    _parvam_petere(&p, (f32)TOFUS_GRADUS);
    _ponere(&p, "cella", 0.0f);
    cana = _gignere(&p, piscina);
    _ponere(&p, "color", (f32)TOFUS_COLOR_AUREUS);
    picta = _gignere(&p, piscina);
    CREDO_AEQUALIS_I32 (cana->materiarum, I);
    CREDO_VERUM (picta->materiarum > V);
    CREDO_AEQUALIS_I32 (picta->indicum, cana->indicum);
    /* pondera, non coordinatae: omnia in [0, 1] */
    CREDO_NECESSE (picta->coordinatae != NIHIL);
    per (k = ZEPHYRUM; k < picta->verticum * II; k++)
    {
        si (!(picta->coordinatae[k] >= 0.0f
            && picta->coordinatae[k] <= 1.0f))
        {
            CREDO_VERUM (picta->coordinatae[k] <= 1.0f);
            CREDO_VERUM (picta->coordinatae[k] >= 0.0f);
        }
    }
    piscina_destruere(piscina);
}

/* strata dura iuncturas suas habent: non congruunt (3.3.3) */
interior vacuum
_sectio_iuncturae_stratorum (
    CredoContextus* c)
{
    GenitorPetitio p;
     TofusIunctura a;
     TofusIunctura b;
               s32 congruae = ZEPHYRUM;
               s32 k;
               s32 j;

    (vacuum)c;
    genitor_petitio_ordinaria(genitor_rupes_tofi(), &p);
    per (k = ZEPHYRUM; k < XL; k++)
    {
        (vacuum)tofus_iuncturam_quaerere(p.valores, II, k, &a);
        per (j = k - II; j <= k + II; j++)
        {
            (vacuum)tofus_iuncturam_quaerere(p.valores, IV, j, &b);
            congruae += a.locus - b.locus < 0.25f
                && b.locus - a.locus < 0.25f ? I : ZEPHYRUM;
        }
    }
    CREDO_VERUM (congruae < X);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "iuncturae", _sectio_iuncturae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "vultus", _sectio_vultus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "iuncturae_stratorum", _sectio_iuncturae_stratorum, NIHIL, NIHIL,
      NIHIL, NIHIL },
    { "colores", _sectio_colores, NIHIL, NIHIL, NIHIL, NIHIL },
    { "strata_immota", _sectio_strata_immota, NIHIL, NIHIL, NIHIL,
      NIHIL },
    { "fines", _sectio_fines, NIHIL, NIHIL, NIHIL, NIHIL },
    { "mundi", _sectio_mundi, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("genitor_rupes_tofi", SECTIONES);
}
