/* probatio_terrenum_graniti_locus.c - vallis graniti: solum sub molibus
 * planum, formae licitae, moles non se tegunt, lacus. */

#include "latina.h"
#include "credo.h"
#include "genitores.h"
#include "genitores_ordinarii.h"
#include "terrenum.h"
#include "terrenum_graniti_locus.h"
#include <math.h>
#include <string.h>

interior vacuum
_sectio_formae (
    CredoContextus* c)
{
    Genitores index;
          i32 k;
          i32 i;

    (vacuum)c;
    genitores_initiare(&index);
    CREDO_VERUM (genitores_ordinarios_addere(&index));
    per (k = ZEPHYRUM; k < TERRENUM_GRANITI_FORMAE; k++)
    {
        constans TerrenumGranitiForma* f = terrenum_graniti_forma(k);
                     constans Genitor* g;
                       GenitorPetitio  p;

        CREDO_NECESSE (f != NIHIL);
        g = genitores_invenire(&index, f->genitor);
        CREDO_NECESSE (g != NIHIL);
        genitor_petitio_ordinaria(g, &p);
        per (i = ZEPHYRUM; i < TERRENUM_GRANITI_PARAMETRA
            && f->valores[i].titulus; i++)
        {
            s32 q = genitor_parametrum_invenire(g,
                f->valores[i].titulus);

            CREDO_NECESSE (q >= ZEPHYRUM);
            CREDO_VERUM (genitor_valorem_ponere(g, &p, q,
                f->valores[i].valor));
            /* valor intra fines: non mutatus */
            CREDO_VERUM (fabs((f64)(p.valores[q]
                - f->valores[i].valor)) < 0.01);
        }
        CREDO_VERUM (i < TERRENUM_GRANITI_PARAMETRA);
    }
    CREDO_VERUM (terrenum_graniti_forma(TERRENUM_GRANITI_FORMAE)
        == NIHIL);
    CREDO_VERUM (terrenum_graniti_moles(TERRENUM_GRANITI_MOLES)
        == NIHIL);
}

interior vacuum
_sectio_moles (
    CredoContextus* c)
{
    i32 k;
    i32 i;

    (vacuum)c;
    per (k = ZEPHYRUM; k < TERRENUM_GRANITI_MOLES; k++)
    {
        constans TerrenumGranitiMoles* a = terrenum_graniti_moles(k);

        CREDO_NECESSE (a->forma < TERRENUM_GRANITI_FORMAE);
        per (i = k + I; i < TERRENUM_GRANITI_MOLES; i++)
        {
            constans TerrenumGranitiMoles* b =
                terrenum_graniti_moles(i);
                                      f64 u = (f64)(a->x - b->x);
                                      f64 w = (f64)(a->z - b->z);

            CREDO_VERUM (sqrt(u * u + w * w)
                >= (f64)(terrenum_graniti_forma(a->forma)->radius
                    + terrenum_graniti_forma(b->forma)->radius));
        }
    }
    /* initium loci liberum */
    CREDO_VERUM (terrenum_graniti_a_mole(0.0f, 60.0f) > 5.0f);
}

interior vacuum
_sectio_solum (
    CredoContextus* c)
{
           TerrenumRegio regio = terrenum_regio(VII,
               TERRENUM_PLAGA_PINETUM);
    TerrenumGranitiLocus locus;
                     i32 k;

    (vacuum)c;
    CREDO_FALSUM (terrenum_graniti_locum_ponere(NIHIL, &locus));
    CREDO_FALSUM (terrenum_graniti_locum_ponere(&regio, NIHIL));
    CREDO_NECESSE (terrenum_graniti_locum_ponere(&regio, &locus));
    CREDO_VERUM (locus.humus > regio.aqua);
    per (k = ZEPHYRUM; k < TERRENUM_GRANITI_MOLES; k++)
    {
        constans TerrenumGranitiMoles* m = terrenum_graniti_moles(k);
                                  f32  r = terrenum_graniti_forma(
                                      m->forma)->radius * 0.7f;

        CREDO_VERUM (terrenum_graniti_altitudo(&locus, m->x, m->z)
            == locus.humus);
        CREDO_VERUM (terrenum_graniti_altitudo(&locus, m->x + r, m->z)
            == locus.humus);
        CREDO_VERUM (fabs((f64)(terrenum_altitudo(&regio, m->x, m->z)
            - locus.humus)) < 0.01);
    }
    /* sine lacu mare; cum lacu libra eius intra radium solum */
    CREDO_VERUM (regio.fundamentum.aqua(&locus, 0.0f, 0.0f)
        == regio.aqua);
    locus.lacus_x       = 10.0f;
    locus.lacus_radius  = 5.0f;
    locus.lacus_libra   = 40.0f;
    CREDO_VERUM (regio.fundamentum.aqua(&locus, 12.0f, 1.0f) == 40.0f);
    CREDO_VERUM (regio.fundamentum.aqua(&locus, 16.0f, 0.0f)
        == regio.aqua);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "formae", _sectio_formae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "moles", _sectio_moles, NIHIL, NIHIL, NIHIL, NIHIL },
    { "solum", _sectio_solum, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("terrenum_graniti_locus", SECTIONES);
}
