/* probatio_vorago_mensurae.c - foramen minimum et certum, et num campus
 * semper perfici possit */

#include "latina.h"
#include "corpora.h"
#include "credo.h"
#include "piscina.h"
#include "vorago_campi.h"
#include "vorago_campus.h"
#include "vorago_ludus.h"
#include "vorago_mensurae.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

hic_manens   VoragoCampus campus;
hic_manens    VoragoLudus ludus;
hic_manens VoragoIudicium iudicium;

/* textus campi minimi, @res intus */
interior b32
_campum (
    constans character* res,
               Piscina* piscina)
{
    character textus[M];

    sprintf(textus, "<campus titulus=\"t\" aspectus=\"pratum\""
        " radius=\"20\"><foramen radius=\"0.5\" incrementum=\"0.5\"/>"
        "%s</campus>", res);
    redde vorago_campus_legere(chorda_ex_literis(textus, piscina),
        &campus, piscina)
        && vorago_ludus_creare(&ludus, &campus, NIHIL, piscina);
}

interior vacuum
_sectio_formarum (
    Piscina* piscina)
{
      VoragoForma f;
    VoragoMensura m;
              i32 k;

    imprimere("--- foramina ---\n");
    /* palus 0.15 latus: diagonalis dimidia; iacens longitudo dimidia */
    CREDO_NECESSE (vorago_formam_struere("palus", &f, piscina));
    vorago_formam_metiri(&f, &m);
    CREDO_VERUM (m.minimum >= f.latitudo && m.minimum
        < f.latitudo * 1.02f);
    CREDO_VERUM (m.directio.y < -0.999f);
    CREDO_VERUM (m.certum > 0.5f && m.certum < 0.52f);
    per (k = ZEPHYRUM; vorago_formae_titulus(k); k++)
    {
        CREDO_NECESSE (vorago_formam_struere(vorago_formae_titulus(k),
            &f, piscina));
        vorago_formam_metiri(&f, &m);
        CREDO_VERUM (m.minimum > 0.0f && m.minimum <= m.certum);
        CREDO_VERUM (m.minimum <= f.latitudo * 1.02f);
        CREDO_VERUM (m.certum <= f.extensio * 1.02f);
    }
}

interior vacuum
_sectio_iudicii (
    Piscina* piscina)
{
    imprimere("--- iudicium ---\n");
    CREDO_NECESSE (_campum("<res forma=\"palus\" mensura=\"0.6\"/>"
        "<res forma=\"palus\" x=\"3\" mensura=\"0.7\"/>", piscina));
    vorago_campum_iudicare(&ludus, &iudicium);
    CREDO_VERUM (iudicium.semper);
    CREDO_AEQUALIS_I32 (iudicium.ordo[ZEPHYRUM], ZEPHYRUM);
    CREDO_AEQUALIS_I32 (iudicium.ordo[I], I);
    /* saxum maius quam foramen umquam fit */
    CREDO_NECESSE (_campum("<res forma=\"palus\" mensura=\"0.6\"/>"
        "<res forma=\"saxum_1\" x=\"6\" mensura=\"3\"/>", piscina));
    vorago_campum_iudicare(&ludus, &iudicium);
    CREDO_FALSUM (iudicium.semper);
    CREDO_AEQUALIS_I32 (iudicium.numerus, I);
    CREDO_AEQUALIS_I32 (iudicium.artissima_res, I);
    /* palus in saxo stat quod non intrat: nec ipse numeratur */
    CREDO_NECESSE (_campum("<res forma=\"palus\" mensura=\"0.6\""
        " y=\"1.2\"/><res forma=\"truncus_medius\" mensura=\"1.7\"/>",
        piscina));
    CREDO_VERUM (vorago_res_insistit(&campus, ZEPHYRUM, I));
    CREDO_FALSUM (vorago_res_insistit(&campus, I, ZEPHYRUM));
    vorago_campum_iudicare(&ludus, &iudicium);
    CREDO_FALSUM (iudicium.semper);
    CREDO_AEQUALIS_I32 (iudicium.numerus, ZEPHYRUM);
}

/* campi infixi omnes semper perfici possunt; res in ordine semel */
interior vacuum
_sectio_camporum (
    Piscina* piscina)
{
    b32 visae[VORAGO_RES_MAXIMAE];
    i32 k;
    i32 j;

    imprimere("--- campi ---\n");
    per (k = ZEPHYRUM; k < vorago_campi_numerus(); k++)
    {
        memset(visae, ZEPHYRUM, magnitudo(visae));
        CREDO_NECESSE (vorago_campus_legere(vorago_campi_textus(k),
            &campus, piscina));
        CREDO_NECESSE (vorago_ludus_creare(&ludus, &campus, NIHIL,
            piscina));
        vorago_campum_iudicare(&ludus, &iudicium);
        imprimere("  %s: %u / %u, artissima %.3f (res %u)\n",
            vorago_campi_titulus(k), iudicium.numerus, campus.numerus,
            (f64)iudicium.artissima, iudicium.artissima_res);
        CREDO_VERUM (iudicium.semper);
        CREDO_VERUM (iudicium.artissima >= VORAGO_LAXITAS);
        per (j = ZEPHYRUM; j < iudicium.numerus; j++)
        {
            visae[iudicium.ordo[j]] = VERUM;
        }
        per (j = ZEPHYRUM; j < campus.numerus && visae[j]; j++)
        {
            perge;
        }
        CREDO_AEQUALIS_I32 (j, campus.numerus);
    }
}

s32
principale (vacuum)
{
    Piscina* piscina;
        b32  praeteritus;

    piscina = piscina_generare_dynamicum("probatio_vorago_mensurae",
        M * M);
    credo_aperire(piscina);
    _sectio_formarum(piscina);
    _sectio_iudicii(piscina);
    _sectio_camporum(piscina);
    credo_imprimere_compendium();
    praeteritus = credo_omnia_praeterierunt();
    credo_claudere();
    piscina_destruere(piscina);
    redde praeteritus ? ZEPHYRUM : I;
}
