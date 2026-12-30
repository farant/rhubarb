/* probatio_vorago_iactus.c - quod ultimum devoratum est sursum redit:
 * aliena deicit, foramen non auget, numquam necesse est */

#include "latina.h"
#include "chorda.h"
#include "corpora.h"
#include "credo.h"
#include "piscina.h"
#include "vorago_acta.h"
#include "vorago_campi.h"
#include "vorago_campus.h"
#include "vorago_dux.h"
#include "vorago_ludus.h"
#include <stdio.h>
#include <string.h>

/* saxum in foramine ipso, ante id pila cum quadra super eam */
#define CAMPUS_PARVUS(iactus) \
    "<campus titulus=\"t\" aspectus=\"lapicidina\" radius=\"20\">" \
    "<foramen x=\"0\" z=\"0\" radius=\"0.6\" incrementum=\"1\"" iactus \
    "/><res forma=\"quadra\"/>" \
    "<res forma=\"pila\" z=\"-4\"/>" \
    "<res forma=\"quadra\" y=\"1.01\" z=\"-4\"/></campus>"

#define SIGILLUM_IACTUUM  0xD8ADBD82u
#define GRADUS_MAXIMI     36000u

hic_manens VoragoCampus campus;
hic_manens  VoragoLudus ludus;

interior vacuum
_parare (
    constans character* textus,
               Piscina* piscina)
{
    CREDO_NECESSE (vorago_campus_legere(chorda_ex_literis(textus,
        piscina), &campus, piscina));
    CREDO_NECESSE (vorago_ludus_creare(&ludus, &campus, NIHIL,
        piscina));
}

interior vacuum
_gradi (
    f32 x,
    f32 z,
    b32 iacit,
    i32 gradus)
{
    VoragoVoluntas v;

    v.x      = x;
    v.z      = z;
    v.iacit  = iacit;
    per (; gradus > ZEPHYRUM; gradus--)
    {
        (vacuum)vorago_ludus_gradi(&ludus, &v, NIHIL);
        v.iacit = FALSUM;
    }
}

interior vacuum
_sectio_iactus (
    Piscina* piscina)
{
    f32 radius;
    f32 summum = 0.0f;
    i32 k;

    imprimere("--- iactus ---\n");
    _parare(CAMPUS_PARVUS(" iactus=\"10.5\""), piscina);
    /* nihil devoratum: nihil fit */
    CREDO_AEQUALIS_I32 (ludus.ultima, ZEPHYRUM);
    dum (!ludus.cibi[ZEPHYRUM].devoratus && ludus.gradus < CCC)
    {
        _gradi(0.0f, 0.0f, FALSUM, I);
    }
    CREDO_VERUM (ludus.cibi[ZEPHYRUM].devoratus);
    CREDO_AEQUALIS_I32 (ludus.ultima, I);
    CREDO_AEQUALIS_I32 (ludus.reliquae, II);
    CREDO_AEQUALIS_I32 (ludus.ordinis, I);
    CREDO_AEQUALIS_I32 (ludus.ordo[ZEPHYRUM], ZEPHYRUM);
    _gradi(0.0f, 0.0f, FALSUM, LX);
    radius = ludus.fauces.radius;
    CREDO_VERUM (radius > 0.6f);

    _gradi(0.0f, 0.0f, VERUM, I);
    CREDO_FALSUM (ludus.cibi[ZEPHYRUM].devoratus);
    CREDO_AEQUALIS_I32 (ludus.ultima, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (ludus.reliquae, III);
    /* eiectum ex ordine exit */
    CREDO_AEQUALIS_I32 (ludus.ordinis, ZEPHYRUM);
    per (k = ZEPHYRUM; k < CLXXX; k++)
    {
        f32 y = vorago_ludus_rei_locus(&ludus, ZEPHYRUM).y;

        summum = y > summum ? y : summum;
        _gradi(0.0f, 0.0f, FALSUM, I);
    }
    imprimere("  summum %.2f, quadra altera nunc y %.2f\n", (f64)summum,
        (f64)vorago_ludus_rei_locus(&ludus, II).y);
    CREDO_VERUM (summum > 1.5f);
    /* quadra e pila deiecta est */
    CREDO_VERUM (vorago_ludus_rei_locus(&ludus, II).y < 0.8f);
    /* foramen nec minuitur nec crescit */
    CREDO_VERUM (ludus.fauces.radius >= radius);
    CREDO_VERUM (ludus.fauces.radius < radius + 0.02f);
}

/* iterum devorata foramen non auget; victoria manet possibilis */
interior vacuum
_sectio_reditus (
    Piscina* piscina)
{
    f32 volumen;
    i32 k;

    imprimere("--- reditus ---\n");
    _parare("<campus titulus=\"t\" aspectus=\"lapicidina\""
        " radius=\"20\"><foramen x=\"0\" z=\"0\" radius=\"0.6\""
        " incrementum=\"1\" iactus=\"5\"/><res forma=\"cuneus\"/>"
        "<res forma=\"cuneus\" x=\"12\"/></campus>", piscina);
    _gradi(0.0f, 0.0f, FALSUM, CXX);
    CREDO_AEQUALIS_I32 (ludus.reliquae, I);
    volumen = ludus.fauces.volumen;
    per (k = ZEPHYRUM; k < V; k++)
    {
        VoragoDux dux;

        _gradi(0.0f, 0.0f, VERUM, I);
        CREDO_AEQUALIS_I32 (ludus.reliquae, II);
        memset(&dux, ZEPHYRUM, magnitudo(dux));
        dum (!ludus.cibi[ZEPHYRUM].devoratus && ludus.gradus < 4500u)
        {
            VoragoVoluntas v = vorago_acta_rotundare(
                vorago_dux_voluntas(&dux, &ludus));

            si (ludus.cibi[I].devoratus)
            {
                frange;
            }
            (vacuum)vorago_ludus_gradi(&ludus, &v, NIHIL);
        }
        si (ludus.cibi[I].devoratus)
        {
            frange;
        }
        _gradi(0.0f, 0.0f, FALSUM, LX);
        CREDO_VERUM (ludus.fauces.volumen == volumen);
    }
    CREDO_VERUM (k > ZEPHYRUM);
}

/* campus sine iactu: petitio nihil mutat */
interior vacuum
_sectio_absentis (
    Piscina* piscina)
{
    i32 sine;

    imprimere("--- absens ---\n");
    _parare(CAMPUS_PARVUS(""), piscina);
    _gradi(0.0f, 0.0f, FALSUM, CXX);
    sine = vorago_ludus_sigillum(&ludus);
    _parare(CAMPUS_PARVUS(""), piscina);
    _gradi(0.0f, 0.0f, FALSUM, C);
    _gradi(0.0f, 0.0f, VERUM, XX);
    CREDO_AEQUALIS_I32 (ludus.reliquae, II);
    CREDO_AEQUALIS_I32 (vorago_ludus_sigillum(&ludus), sine);
}

/* lapicidina tota: quinquagies iacitur, deinde solo ductu perficitur;
 * ludus iterum inceptus ut novus est */
interior vacuum
_sectio_lapicidinae (
    Piscina* piscina)
{
    VoragoDux dux;
          i32 initium;
          i32 finis;
          i32 iactus = ZEPHYRUM;

    imprimere("--- lapicidina ---\n");
    CREDO_NECESSE (vorago_campus_legere(vorago_campi_textus(
        vorago_campi_quaerere("lapicidina")), &campus, piscina));
    CREDO_NECESSE (vorago_ludus_creare(&ludus, &campus, NIHIL,
        piscina));
    initium = vorago_ludus_sigillum(&ludus);
    memset(&dux, ZEPHYRUM, magnitudo(dux));
    dum (!ludus.vicit && ludus.gradus < GRADUS_MAXIMI)
    {
        VoragoVoluntas v = vorago_acta_rotundare(vorago_dux_voluntas(
            &dux, &ludus));

        v.iacit  = ludus.gradus % XL == ZEPHYRUM && iactus < L;
        iactus   += v.iacit && ludus.ultima != ZEPHYRUM
            && ludus.iactus_morae <= I;
        (vacuum)vorago_ludus_gradi(&ludus, &v, NIHIL);
    }
    finis = vorago_ludus_sigillum(&ludus);
    imprimere("  iactus %u, gradus %u, reliquae %u, sigillum %08x\n",
        iactus, ludus.gradus, ludus.reliquae, finis);
    CREDO_VERUM (ludus.vicit);
    CREDO_VERUM (iactus > XX);
    CREDO_AEQUALIS_I32 (finis, SIGILLUM_IACTUUM);
    vorago_ludus_incipere(&ludus);
    CREDO_AEQUALIS_I32 (vorago_ludus_sigillum(&ludus), initium);
}

/* actio in actis scribitur et legitur */
interior vacuum
_sectio_actorum (
    Piscina* piscina)
{
          ActaLudi acta;
          ActaLudi lecta;
    VoragoVoluntas v = { 0.5f, -1.0f, VERUM };
    VoragoVoluntas r;
               i32 linea;

    imprimere("--- acta ---\n");
    CREDO_NECESSE (vorago_acta_creare(&acta, piscina));
    CREDO_NECESSE (vorago_acta_creare(&lecta, piscina));
    CREDO_VERUM (vorago_acta_addere(&acta, &v));
    v.iacit = FALSUM;
    CREDO_VERUM (vorago_acta_addere(&acta, &v));
    CREDO_NECESSE (acta_ludi_legere(&lecta, acta_ludi_scribere(&acta,
        piscina), &linea));
    CREDO_VERUM (vorago_acta_proxima(&lecta, &r));
    CREDO_VERUM (r.iacit && r.x == 0.5f && r.z == -1.0f);
    CREDO_VERUM (vorago_acta_proxima(&lecta, &r));
    CREDO_FALSUM (r.iacit);
}

s32
principale (vacuum)
{
    Piscina* piscina;
        b32  praeteritus;

    piscina = piscina_generare_dynamicum("probatio_vorago_iactus",
        M * M);
    credo_aperire(piscina);
    _sectio_iactus(piscina);
    _sectio_reditus(piscina);
    _sectio_absentis(piscina);
    _sectio_lapicidinae(piscina);
    _sectio_actorum(piscina);
    credo_imprimere_compendium();
    praeteritus = credo_omnia_praeterierunt();
    credo_claudere();
    piscina_destruere(piscina);
    redde praeteritus ? ZEPHYRUM : I;
}
