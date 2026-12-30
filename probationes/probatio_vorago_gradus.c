/* probatio_vorago_gradus.c - quisque campus infixus solo ductu
 * perficitur, eisdem bitis in omni machina; arbor subruta cadit;
 * quod in ore haeret tandem cadit */

#include "latina.h"
#include "corpora.h"
#include "credo.h"
#include "piscina.h"
#include "stereometria.h"
#include "vorago_acta.h"
#include "vorago_campi.h"
#include "vorago_campus.h"
#include "vorago_dux.h"
#include "vorago_ludus.h"
#include <stdio.h>
#include <string.h>

/* X minuta: dux multo citius finire debet */
#define GRADUS_MAXIMI  36000u
#define GRADUS_INCERTI 14000u

/* status post quietem et in fine; pratum in probatio_vorago.c est */
hic_manens constans structura {
    constans character* titulus;
                   i32  initium;
                   i32  finis;
} CAMPI[] = {
    { "pratum", 0xF7CB721Cu, 0xFE122F9Bu },
    { "pomarium", 0x8AAD01F0u, 0xC63AB3DAu },
    { "ovile", 0xA0433C07u, 0xF26969BEu },
    { "forum", 0x68F4E696u, 0xC61603ABu },
    { "lapicidina", 0x89C51DB8u, 0xC9DA0E69u },
    { "turris", 0xA9D84B35u, 0x53EE0C55u },
    { "castrum", 0xCC123A98u, 0x3204CECAu }
};

hic_manens VoragoCampus campus;
hic_manens  VoragoLudus ludus;

interior vacuum
_sectio_camporum (
    Piscina* piscina)
{
    i32 k;

    imprimere("--- campi ---\n");
    CREDO_AEQUALIS_I32 ((i32)(magnitudo(CAMPI)
        / magnitudo(CAMPI[ZEPHYRUM])), vorago_campi_numerus());
    per (k = ZEPHYRUM; k < vorago_campi_numerus(); k++)
    {
        CorporaNumeri numeri;
            VoragoDux dux;
                  i32 initium;
                  i32 finis;

        CREDO_AEQUALIS_S32 (strcmp(CAMPI[k].titulus,
            vorago_campi_titulus(k)), ZEPHYRUM);
        CREDO_NECESSE (vorago_campus_legere(vorago_campi_textus(k),
            &campus, piscina));
        CREDO_NECESSE (vorago_ludus_creare(&ludus, &campus, NIHIL,
            piscina));
        /* omnia quiescunt: nihil per se ruit aut tremit */
        corpora_numeri(ludus.mundus, &numeri);
        CREDO_AEQUALIS_I32 (numeri.vigilantia, ZEPHYRUM);
        initium = vorago_ludus_sigillum(&ludus);
        memset(&dux, ZEPHYRUM, magnitudo(dux));
        dum (!ludus.vicit && ludus.gradus < GRADUS_MAXIMI)
        {
            VoragoVoluntas v = vorago_acta_rotundare(
                vorago_dux_voluntas(&dux, &ludus));

            (vacuum)vorago_ludus_gradi(&ludus, &v, NIHIL);
        }
        finis = vorago_ludus_sigillum(&ludus);
        imprimere("  %s: gradus %u, reliquae %u, radius %.2f, sigilla"
            " %08x %08x\n", vorago_campi_titulus(k), ludus.gradus,
            ludus.reliquae, (f64)ludus.fauces.radius, initium, finis);
        CREDO_VERUM (ludus.vicit);
        CREDO_AEQUALIS_I32 (initium, CAMPI[k].initium);
        CREDO_AEQUALIS_I32 (finis, CAMPI[k].finis);
    }
}

/* foramen arbore multo angustius sub radicem it: arbor inclinatur et
 * cadit, non devoratur */
interior vacuum
_sectio_arboris (
    Piscina* piscina)
{
        VoragoVoluntas v       = { 0.0f, 0.0f, FALSUM };
    StereometriaVector sursum  = stereometria_vector(0.0f, 1.0f, 0.0f);
                   f32 minima  = 1.0f;
                   i32 k;

    imprimere("--- arbor ---\n");
    CREDO_NECESSE (vorago_campus_legere(chorda_ex_literis(
        "<campus titulus=\"t\" aspectus=\"pomarium\" radius=\"20\">"
        "<foramen x=\"3\" z=\"0\" radius=\"0.5\" incrementum=\"1\"/>"
        "<res forma=\"malus\"/></campus>", piscina), &campus,
        piscina));
    CREDO_NECESSE (vorago_ludus_creare(&ludus, &campus, NIHIL,
        piscina));
    per (k = ZEPHYRUM; k < 600u; k++)
    {
        StereometriaVector axis;

        v.x = ludus.fauces.x > 0.35f ? -0.3f : 0.0f;
        v.z = 0.0f;
        (vacuum)vorago_ludus_gradi(&ludus, &v, NIHIL);
        axis    = stereometria_quaternio_vertere(corpora_situs(
            ludus.mundus, ludus.corpora[ZEPHYRUM]).versio, sursum);
        minima  = axis.y < minima ? axis.y : minima;
    }
    imprimere("  axis y minima %.3f\n", (f64)minima);
    CREDO_VERUM (minima < 0.6f);
    CREDO_AEQUALIS_I32 (ludus.reliquae, I);
}

/* lusor manu incerta: hae viae olim numquam finiebantur, quia res in
 * ore haerebant (arbor in coma; fons cum cistis) */
interior i32
_via_incerta (
    i32 via)
{
    VoragoDux dux;
          f32 error_x  = 0.0f;
          f32 error_z  = 0.0f;
          i32 alea     = via * 7919u + I;

    memset(&dux, ZEPHYRUM, magnitudo(dux));
    dum (!ludus.vicit && ludus.gradus < GRADUS_INCERTI)
    {
        VoragoVoluntas v = vorago_dux_voluntas(&dux, &ludus);

        si (ludus.gradus % XXX == ZEPHYRUM)
        {
            alea     = alea * 1103515245u + 12345u;
            error_x  = ((f32)((alea >> XVI) & 0x7fffu) / 32768.0f
                - 0.5f) * 0.3f;
            alea     = alea * 1103515245u + 12345u;
            error_z  = ((f32)((alea >> XVI) & 0x7fffu) / 32768.0f
                - 0.5f) * 0.3f;
        }
        v.x  += error_x;
        v.z  += error_z;
        v    = vorago_acta_rotundare(v);
        (vacuum)vorago_ludus_gradi(&ludus, &v, NIHIL);
    }
    redde ludus.gradus;
}

interior vacuum
_sectio_haerentium (
    Piscina* piscina)
{
    hic_manens constans i32 VIAE[][II] = {
        { I, 16u }, { I, 154u }, { III, 27u }
    };
    i32 k;

    imprimere("--- haerentia ---\n");
    per (k = ZEPHYRUM; k < (i32)(magnitudo(VIAE)
        / magnitudo(VIAE[ZEPHYRUM])); k++)
    {
        i32 gradus;

        CREDO_NECESSE (vorago_campus_legere(vorago_campi_textus(
            VIAE[k][ZEPHYRUM]), &campus, piscina));
        CREDO_NECESSE (vorago_ludus_creare(&ludus, &campus, NIHIL,
            piscina));
        gradus = _via_incerta(VIAE[k][I]);
        imprimere("  %s via %u: gradus %u, reliquae %u\n",
            vorago_campi_titulus(VIAE[k][ZEPHYRUM]), VIAE[k][I],
            gradus, ludus.reliquae);
        CREDO_VERUM (ludus.vicit);
    }
}

s32
principale (vacuum)
{
    Piscina* piscina;
        b32  praeteritus;

    piscina = piscina_generare_dynamicum("probatio_vorago_gradus",
        M * M);
    credo_aperire(piscina);
    _sectio_camporum(piscina);
    _sectio_arboris(piscina);
    _sectio_haerentium(piscina);
    credo_imprimere_compendium();
    praeteritus = credo_omnia_praeterierunt();
    credo_claudere();
    piscina_destruere(piscina);
    redde praeteritus ? ZEPHYRUM : I;
}
