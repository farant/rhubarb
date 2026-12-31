/* probatio_motus_figurae.c - omnes motus omnium figurarum in codice
 * factarum iudici subiciuntur
 *
 * Vitia nota in probationes/fixa/motus_debita.tsv manent (figura,
 * motus, genus, pars, valor). Vitium NOVUM aut debito maius hanc
 * probationem frangit; debitum solutum solum nuntiatur. Quid sit et
 * quando: bin/motus_inspector FIGURA -cyclus MOTUS. Tabula nova:
 * tools/motus_debita_scribere.sh */

#include "credo.h"
#include "filum.h"
#include "motus_acta.h"
#include "motus_figurae.h"
#include "motus_iudex.h"
#include "sceletus.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DEBITA_VIA    "probationes/fixa/motus_debita.tsv"
#define DEBITA_MAX    MMXLVIII
#define VITIA         CXXVIII
#define LAXAMENTUM    0.6f   /* machinae in ultimis digitis differunt */

nomen structura {
    character clavis[CLX];   /* columnae quattuor primae */
          f32 valor;
          b32 visum;
} Debitum;

hic_manens Piscina* piscina_suitae;
hic_manens Debitum* debita;
hic_manens     i32  debitorum;

interior Debitum*
_debitum (
    constans character* clavis)
{
    Debitum* summum = NIHIL;
        i32  k;

    per (k = ZEPHYRUM; k < debitorum; k++)
    {
        si (strcmp(debita[k].clavis, clavis) == ZEPHYRUM)
        {
            debita[k].visum = VERUM;
            si (!summum || debita[k].valor > summum->valor)
            {
                summum = &debita[k];
            }
        }
    }
    redde summum;
}

interior vacuum
_debita_legere (vacuum)
{
       chorda  c = filum_legere_totum(DEBITA_VIA, piscina_suitae);
    character* t = chorda_ut_cstr(c, piscina_suitae);

    debita = (Debitum*)piscina_allocare(piscina_suitae,
        (memoriae_index)DEBITA_MAX * magnitudo(Debitum));
    dum (t && *t && debitorum < DEBITA_MAX)
    {
         character* finis = strchr(t, '\n');
         character* tabula;
    memoriae_index  l;

        si (finis)
        {
            *finis = '\0';
        }
        tabula  = strrchr(t, '\t');
        l       = tabula ? (memoriae_index)(tabula - t) : ZEPHYRUM;
        si (l > ZEPHYRUM && l < magnitudo(debita[ZEPHYRUM].clavis))
        {
            Debitum* d = &debita[debitorum++];

            memcpy(d->clavis, t, l);
            d->clavis[l]  = '\0';
            d->valor      = (f32)fabs(atof(tabula + I));
            d->visum      = FALSUM;
        }
        t = finis ? finis + I : NIHIL;
    }
    CREDO_VERUM(debitorum < DEBITA_MAX);
}

interior vacuum
_figuram_probare (
    i32 index)
{
        Piscina* p = piscina_generare_dynamicum("motus_figura", I
            << XXII);
    MotusFigura figura;
       Sceletus s;
            i32 nova = ZEPHYRUM;
            i32 c;

    CREDO_VERUM(motus_figuram_struere(index, &figura, p));
    CREDO_VERUM(sceletus_legere(&s, figura.statua, figura.tituli, p));
    CREDO_VERUM(figura.statua->cyclorum > ZEPHYRUM);
    per (c = ZEPHYRUM; c < figura.statua->cyclorum; c++)
    {
             chorda  t = figura.statua->cycli[c].titulus;
            Piscina* opus = piscina_generare_dynamicum("motus", I
                << XX);
          MotusActa  a;
        MotusVitium  vitia[VITIA];
          character* titulus = chorda_ut_cstr(t, opus);
                i32  n;
                i32  k;

        CREDO_VERUM(motus_acta_ex_cyclo(&a, &s, (s32)c, titulus,
            motus_naturam_coniicere(t), opus));
        n = motus_iudicare(&a, vitia, VITIA);
        per (k = ZEPHYRUM; k < n; k++)
        {
            character  clavis[CLX];
            character  alveus[CCLVI];
              Debitum* d;

            snprintf(clavis, magnitudo(clavis), "%s\t%s\t%s\t%s",
                motus_figurae_titulus(index), titulus,
                motus_vitii_genus(vitia[k].genus), motus_vitii_quid(
                    &vitia[k], alveus, CCLVI));
            d = _debitum(clavis);
            si (   !d || (f32)fabs((f64)vitia[k].valor) > d->valor
                + LAXAMENTUM)
            {
                nova++;
                imprimere("  %s %s: %s\n", motus_figurae_titulus(index),
                    titulus, motus_vitium_describere(&a, &vitia[k],
                        alveus, CCLVI));
            }
        }
        piscina_destruere(opus);
    }
    CREDO_AEQUALIS_I32(nova, ZEPHYRUM);
    piscina_destruere(p);
}

interior vacuum
_sectio_figurae (
    CredoContextus* ctx)
{
    i32 k;
    i32 soluta = ZEPHYRUM;

    (vacuum)ctx;
    _debita_legere();
    per (k = ZEPHYRUM; motus_figurae_titulus(k) != NIHIL; k++)
    {
        _figuram_probare(k);
    }
    CREDO_VERUM(k > ZEPHYRUM);
    per (k = ZEPHYRUM; k < debitorum; k++)
    {
        soluta += debita[k].visum ? ZEPHYRUM : I;
    }
    si (soluta)
    {
        imprimere("  debita soluta: %u - tools/motus_debita_scribere.sh"
            " tabulam minuit\n", soluta);
    }
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "figurae", _sectio_figurae, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    s32 exitus;

    piscina_suitae  = piscina_generare_dynamicum("probatio_figurae",
        I << XXII);
    exitus          = credo_suitam_currere("motus_figurae", SECTIONES);
    piscina_destruere(piscina_suitae);
    redde exitus;
}
