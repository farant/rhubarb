/* probatio_harena_tactus.c - bullae in vitro: nulla aliam tegit, omnes in
 * telephono cernuntur, monita versa adhuc in fontibus stant */
#include "latina.h"
#include "chorda.h"
#include "credo.h"
#include "filum.h"
#include "harena_fenestra.h"
#include "harena_tactus.h"
#include "harena_tactus_descensus.h"
#include "piscina.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

/* telephona transversa: 15 Pro Max, 13 Pro Max, SE */
hic_manens constans i32 SCHIRMI[][II] = {
    { 932, 430 }, { 926, 428 }, { 667, 375 }
};

interior vacuum
_sectio_loci (
    CredoContextus* c)
{
    i32 s;
    i32 modus;

    (vacuum)c;
    per (s = ZEPHYRUM; s < III; s++)
    {
        per (modus = ZEPHYRUM; modus < HARENA_TACTUS_MODI; modus++)
        {
            i32 numerus;
            i32 k;
            i32 j;
            constans ModeramenTactileBulla* b = harena_tactus_bullae(
                (HarenaTactusModus)modus, &numerus);
            b32 intra     = VERUM;
            b32 separatae = VERUM;

            CREDO_VERUM(numerus <= MODERAMEN_TACTILE_BULLAE);
            per (k = ZEPHYRUM; k < numerus; k++)
            {
                f32 x;
                f32 y;

                moderamen_tactile_locus(&b[k], SCHIRMI[s][ZEPHYRUM],
                    SCHIRMI[s][I], &x, &y);
                intra = intra && x - b[k].radius - b[k].latus > 0.0f
                    && x + b[k].radius + b[k].latus
                    < (f32)SCHIRMI[s][ZEPHYRUM]
                    && y - b[k].radius > 0.0f
                    && y + b[k].radius < (f32)SCHIRMI[s][I];
                per (j = k + I; j < numerus; j++)
                {
                    f32 jx;
                    f32 jy;
                    f32 dx;

                    moderamen_tactile_locus(&b[j],
                        SCHIRMI[s][ZEPHYRUM], SCHIRMI[s][I], &jx, &jy);
                    dx = (f32)fabs((f64)(x - jx)) - b[k].latus
                        - b[j].latus;
                    dx         = dx > 0.0f ? dx : 0.0f;
                    separatae  = separatae && sqrt((f64)(dx * dx
                        + (y - jy) * (y - jy)))
                        >= (f64)(b[k].radius + b[j].radius);
                }
            }
            CREDO_VERUM(intra);
            CREDO_VERUM(separatae);
        }
    }
}

interior vacuum
_sectio_ligamina (
    CredoContextus* c)
{
    hic_manens Ligamina l;
                    i32 modus;

    (vacuum)c;
    CREDO_VERUM(harena_ligamina_initiare(&l));
    per (modus = ZEPHYRUM; modus < HARENA_TACTUS_MODI; modus++)
    {
        i32 numerus;
        i32 k;
        constans ModeramenTactileBulla* b = harena_tactus_bullae(
            (HarenaTactusModus)modus, &numerus);

        per (k = ZEPHYRUM; k < numerus; k++)
        {
            i32 j;
            b32 ligata = FALSUM;

            per (j = ZEPHYRUM; j < l.numerus; j++)
            {
                ligata = ligata || (l.tabula[j].genus == LIGAMEN_BULLA
                    && l.tabula[j].codex == b[k].bulla);
            }
            CREDO_VERUM(ligata);
        }
    }
}

/* monitum in fonte mutatum versionem suam tacite perderet */
interior vacuum
_sectio_monita (
    CredoContextus* c)
{
    hic_manens constans character* constans FONTES[] = {
        "tools/harena.c", "lib/harena_scriptura.c",
        "lib/artes_tabella.c", "lib/ambulator_hypogeum.c"
    };
      Piscina* piscina = piscina_generare_dynamicum("tactus", M * M);
    character* fontes[IV];
          i32 k;
          i32 j;

    (vacuum)c;
    per (k = ZEPHYRUM; k < IV; k++)
    {
        fontes[k] = chorda_ut_cstr(filum_legere_totum(FONTES[k],
            piscina), piscina);
    }
    per (j = ZEPHYRUM; harena_tactus_monitum(j); j++)
    {
        constans character* m = harena_tactus_monitum(j);
                       b32  adest = FALSUM;

        per (k = ZEPHYRUM; k < IV; k++)
        {
            adest = adest || strstr(fontes[k], m) != NIHIL;
        }
        si (!adest)
        {
            imprimere("monitum abest: %s\n", m);
        }
        CREDO_VERUM(adest);
        CREDO_VERUM(harena_tactus_textus(m) != m);
    }
    CREDO_MAIOR_I32(j, XX);
    CREDO_VERUM(strcmp(harena_tactus_textus("Floor 1"), "Floor 1")
        == ZEPHYRUM);
    piscina_destruere(piscina);
}

/* descensus regula communis: harena et antrum ambulatoris */
interior vacuum
_sectio_descensus (
    CredoContextus* c)
{
    hic_manens HarenaDescensus d;
    hic_manens           Pugna p;
                           i32 numerus;
                           i32 k;
    constans ModeramenTactileBulla* b;

    (vacuum)c;
    memset(&d, ZEPHYRUM, magnitudo(d));
    memset(&p, ZEPHYRUM, magnitudo(p));
    p.exitus = PUGNA_PUGNATUR;
    CREDO_AEQUALIS_I32(harena_tactus_descensus(&d, &p),
        HARENA_TACTUS_LUDUS);
    d.ad_exitum = VERUM;
    CREDO_AEQUALIS_I32(harena_tactus_descensus(&d, &p),
        HARENA_TACTUS_EXITUS);
    d.in_carro = VERUM;
    CREDO_AEQUALIS_I32(harena_tactus_descensus(&d, &p),
        HARENA_TACTUS_VIA);
    d.in_carro = FALSUM;
    d.in_circo = VERUM;
    CREDO_AEQUALIS_I32(harena_tactus_descensus(&d, &p),
        HARENA_TACTUS_CIRCUS);
    p.exitus = PUGNA_PERDITA;
    CREDO_AEQUALIS_I32(harena_tactus_descensus(&d, &p),
        HARENA_TACTUS_CASUS);

    /* in antro figura non mutatur, et pausa foras ducit */
    b = harena_tactus_bullae(HARENA_TACTUS_ANTRUM, &numerus);
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        CREDO_VERUM(strcmp(b[k].titulus, "Figure") != ZEPHYRUM);
    }
    /* "Picture" ultima est, et ubi antrum picturam suam non habet latet */
    CREDO_VERUM(strcmp(b[numerus - I].titulus, "Picture") == ZEPHYRUM);
    CREDO_AEQUALIS_I32(harena_tactus_latentes(HARENA_TACTUS_ANTRUM,
        VERUM, VERUM, FALSUM, VERUM), ZEPHYRUM);
    CREDO_AEQUALIS_I32(harena_tactus_latentes(HARENA_TACTUS_ANTRUM,
        VERUM, VERUM, FALSUM, FALSUM), (i32)I << (numerus - I));
    CREDO_AEQUALIS_I32(harena_tactus_latentes(HARENA_TACTUS_LUDUS,
        VERUM, VERUM, FALSUM, FALSUM), ZEPHYRUM);
    b = harena_tactus_bullae(HARENA_TACTUS_EXITUS, &numerus);
    CREDO_VERUM(strcmp(b[numerus - I].titulus, "Picture") == ZEPHYRUM);
    CREDO_AEQUALIS_I32(harena_tactus_latentes(HARENA_TACTUS_EXITUS,
        VERUM, VERUM, FALSUM, FALSUM), (i32)I << (numerus - I));
    b = harena_tactus_bullae(HARENA_TACTUS_PAUSA_ANTRI, &numerus);
    CREDO_VERUM(strcmp(b[numerus - I].titulus, "Leave") == ZEPHYRUM);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "loci", _sectio_loci, NIHIL, NIHIL, NIHIL, NIHIL },
    { "ligamina", _sectio_ligamina, NIHIL, NIHIL, NIHIL, NIHIL },
    { "monita", _sectio_monita, NIHIL, NIHIL, NIHIL, NIHIL },
    { "descensus", _sectio_descensus, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("harena_tactus", SECTIONES);
}
