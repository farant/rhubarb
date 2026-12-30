/* probatio_vorago_campus.c - campi voraginis: plagula infixa eadem est
 * ac commissa, canon et lector consentiunt, prava recusantur, copiae et
 * ordines */

#include "latina.h"
#include "canon.h"
#include "chorda.h"
#include "credo.h"
#include "filum.h"
#include "internamentum.h"
#include "piscina.h"
#include "stml.h"
#include "vorago_campi.h"
#include "vorago_campus.h"
#include "xar.h"
#include <stdio.h>
#include <string.h>

hic_manens VoragoCampus campus;

#define CAPUT \
    "<campus titulus=\"p\" aspectus=\"pratum\" radius=\"20\">\n"
#define CAUDA  "\n</campus>"

interior b32
_legere (
    constans character* textus,
               Piscina* piscina)
{
    redde vorago_campus_legere(chorda_ex_literis(textus, piscina),
        &campus, piscina);
}

interior b32
_recusatur (
    constans character* medium,
    constans character* verba,
               Piscina* piscina)
{
    character textus[M];

    sprintf(textus, "%s%s%s", CAPUT, medium, CAUDA);
    si (_legere(textus, piscina) || !strstr(campus.causa, verba))
    {
        imprimere("  causa: %s\n", campus.causa);
        redde FALSUM;
    }
    redde VERUM;
}

interior vacuum
_sectio_infixorum (
    Piscina* piscina)
{
     Canon* canon;
    chorda  causa;
       i32  k;

    imprimere("--- campi infixi ---\n");
    canon = canon_legere(filum_legere_totum("vorago.canon", piscina),
        piscina, internamentum_creare(piscina), &causa);
    CREDO_NECESSE (canon != NIHIL);
    CREDO_VERUM (vorago_campi_numerus() > ZEPHYRUM);
    CREDO_VERUM (vorago_campi_titulus(vorago_campi_numerus()) == NIHIL);
    CREDO_AEQUALIS_I32 (vorago_campi_quaerere("nemo"),
        vorago_campi_numerus());
    per (k = ZEPHYRUM; k < vorago_campi_numerus(); k++)
    {
           character  via[C];
              chorda  textus = vorago_campi_textus(k);
              chorda  plagula;
        StmlResultus  documentum;
                 Xar* vitia;

        CREDO_AEQUALIS_I32 (vorago_campi_quaerere(
            vorago_campi_titulus(k)), k);
        sprintf(via, "campi/vorago/%s.stml", vorago_campi_titulus(k));
        plagula = filum_legere_totum(via, piscina);
        CREDO_VERUM (chorda_aequalis(textus, plagula));
        documentum = stml_legere(textus, piscina,
            internamentum_creare(piscina));
        CREDO_NECESSE (documentum.successus);
        vitia = canon_iudicare(canon, documentum.radix, piscina);
        CREDO_AEQUALIS_I32 (vitia ? xar_numerus(vitia) : ZEPHYRUM,
            ZEPHYRUM);
        CREDO_NECESSE (vorago_campus_legere(textus, &campus, piscina));
        imprimere("    %s: \"%s\", res %u, formae %u\n",
            vorago_campi_titulus(k), campus.titulus, campus.numerus,
            campus.formarum);
    }
}

interior b32
_prope (
    f32 a,
    f32 b)
{
    redde a - b < 0.00001f && b - a < 0.00001f;
}

interior vacuum
_sectio_locorum (
    Piscina* piscina)
{
    constans VoragoRes* r = campus.res;

    imprimere("--- copiae et ordines ---\n");
    CREDO_NECESSE (_legere(CAPUT
        "<foramen x=\"1\" z=\"-2\" radius=\"0.4\""
        " incrementum=\"0.7\"/>"
        "<oculus distantia=\"11\" recessus=\"3\" inclinatio=\"60\""
        " angulus=\"40\"/>"
        "<copia id=\"par\"><res forma=\"palus\" x=\"1\"/>"
        "<res forma=\"truncus_altus\" z=\"2\" y=\"1.5\""
        " gradus=\"90\"/></copia>"
        "<pone copia=\"par\" x=\"5\" z=\"6\" gradus=\"90\"/>"
        "<res forma=\"palus\" x=\"-3\" z=\"1\" mensura=\"0.8\""
        " numerus=\"3\" passus_x=\"0.5\" passus_y=\"2\"/>"
        CAUDA, piscina));
    CREDO_AEQUALIS_I32 (campus.numerus, V);
    CREDO_AEQUALIS_I32 (campus.formarum, II);
    CREDO_VERUM (campus.foramen_x == 1.0f);
    CREDO_VERUM (campus.foramen_z == -2.0f);
    CREDO_VERUM (campus.mores.fauces.radius_initialis == 0.4f);
    CREDO_VERUM (campus.mores.fauces.incrementum == 0.7f);
    CREDO_VERUM (campus.mores.oculi_distantia == 11.0f);
    CREDO_VERUM (campus.mores.oculi_distantia_radii == 3.0f);
    CREDO_VERUM (campus.mores.oculi_inclinatio == 60.0f);
    CREDO_VERUM (campus.mores.oculi_campus == 40.0f);
    /* cetera ordinaria */
    CREDO_VERUM (campus.mores.fauces.celeritas == 4.0f);

    /* copia XC gradus versa: x in -z, z in x */
    CREDO_VERUM (_prope(r[ZEPHYRUM].x, 5.0f));
    CREDO_VERUM (_prope(r[ZEPHYRUM].z, 5.0f));
    CREDO_VERUM (_prope(r[I].x, 7.0f));
    CREDO_VERUM (_prope(r[I].y, 1.5f));
    CREDO_VERUM (_prope(r[I].z, 6.0f));
    CREDO_VERUM (_prope(r[I].versio.y, 1.0f));
    CREDO_VERUM (r[IV].x == -2.0f);
    CREDO_VERUM (r[IV].y == 4.0f);
    CREDO_VERUM (r[IV].mensura == 0.8f);
    CREDO_NECESSE (_legere(CAPUT "<res forma=\"palus\""
        " versio_y=\"0.6\" versio_w=\"0.8\"/>" CAUDA, piscina));
    CREDO_VERUM (r[ZEPHYRUM].versio.y == 0.6f);
    CREDO_VERUM (r[ZEPHYRUM].versio.w == 0.8f);
}

interior vacuum
_sectio_pravorum (
    Piscina* piscina)
{
    character textus[MM];
          i32 k;

    imprimere("--- prava ---\n");
    CREDO_VERUM (_recusatur("<res forma=\"nubes\"/>",
        "line 2: <res> unknown or missing forma 'nubes'", piscina));
    CREDO_VERUM (_recusatur("<res x=\"1\"/>", "missing forma",
        piscina));
    CREDO_VERUM (_recusatur("<res forma=\"palus\" x=\"15\" z=\"15\"/>",
        "outside the radius", piscina));
    CREDO_VERUM (_recusatur("<res forma=\"palus\" x=\"q\"/>",
        "attribute 'x'", piscina));
    CREDO_VERUM (_recusatur("<res forma=\"palus\" color=\"q\"/>",
        "unknown attribute", piscina));
    CREDO_VERUM (_recusatur("<res forma=\"palus\" mensura=\"0\"/>",
        "attribute 'mensura'", piscina));
    CREDO_VERUM (_recusatur("<res forma=\"palus\" numerus=\"1.5\"/>",
        "whole number", piscina));
    CREDO_VERUM (_recusatur("<res forma=\"palus\" numerus=\"2048\"/>"
        "<res forma=\"palus\"/>", "one thing too many", piscina));
    CREDO_VERUM (_recusatur("<res forma=\"palus\" versio_y=\"0.5\"/>",
        "unit rotation", piscina));
    CREDO_VERUM (_recusatur("<pone copia=\"nulla\"/>",
        "missing copia 'nulla'", piscina));
    CREDO_VERUM (_recusatur("<copia id=\"a\"/><copia id=\"a\"/>",
        "id used twice", piscina));
    CREDO_VERUM (_recusatur("<copia id=\"a\"><pone copia=\"a\"/>"
        "</copia>", "only <res>", piscina));
    CREDO_VERUM (_recusatur("<nubes/>", "unknown element", piscina));
    CREDO_VERUM (_recusatur("", "at least one <res>", piscina));
    CREDO_FALSUM (_legere("<campus", piscina));
    CREDO_FALSUM (_legere("<hortus/>", piscina));
    CREDO_FALSUM (_legere("<campus aspectus=\"pratum\" radius=\"9\"/>",
        piscina));
    CREDO_VERUM (strstr(campus.causa, "titulus") != NIHIL);
    CREDO_FALSUM (_legere("<campus titulus=\"p\" radius=\"9\"/>",
        piscina));
    CREDO_VERUM (strstr(campus.causa, "aspectus") != NIHIL);
    CREDO_FALSUM (_legere("<campus titulus=\"p\" aspectus=\"pratum\""
        "/>", piscina));
    CREDO_VERUM (strstr(campus.causa, "radius") != NIHIL);

    /* textus ubique truncatus: numquam ruit, nec plus una re dat */
    sprintf(textus, "%s<copia id=\"a\"><res forma=\"palus\"/></copia>"
        "<pone copia=\"a\" x=\"3\"/>%s", CAPUT, CAUDA);
    CREDO_VERUM (_legere(textus, piscina));
    per (k = (i32)strlen(textus) - I; k > ZEPHYRUM; k--)
    {
        textus[k] = '\0';
        (vacuum)_legere(textus, piscina);
        CREDO_VERUM (campus.numerus <= I);
    }
}

s32
principale (vacuum)
{
    Piscina* piscina = piscina_generare_dynamicum("vorago_campus",
        M * M * XVI);
        b32 praeteritus;

    credo_aperire(piscina);
    _sectio_infixorum(piscina);
    _sectio_locorum(piscina);
    _sectio_pravorum(piscina);
    credo_imprimere_compendium();
    praeteritus = credo_omnia_praeterierunt();
    credo_claudere();
    piscina_destruere(piscina);
    redde praeteritus ? ZEPHYRUM : I;
}
