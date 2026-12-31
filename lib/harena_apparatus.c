/* harena_apparatus.c - vide harena_apparatus.h */

#include "harena_apparatus.h"
#include "chorda.h"
#include "filum.h"
#include "harena_merces_pictura.h"
#include "heros_plagula.h"
#include "personae_ludi.h"
#include "statua_glb.h"
#include <stdio.h>
#include <string.h>

#define COLLECTIO           "assets__harena"
/* post personas: spora, gigas, saxum eius, trux, comites, mercator */
#define SPORAE_STATUA       PERSONAE_LUDI
#define GIGANTIS_STATUA     (PERSONAE_LUDI + I)
#define SAXI_STATUA         (PERSONAE_LUDI + II)
#define TRUCIS_STATUA       (PERSONAE_LUDI + III)
#define COMITUM_STATUAE     (PERSONAE_LUDI + IV)
#define MERCATORIS_STATUA   (COMITUM_STATUAE + ASSECLAE_FORMAE)
#define STATUAE             (MERCATORIS_STATUA + I)

interior constans character*
_statuae_via (
    i32 k)
{
    /* ordine: SPORAE_STATUA, GIGANTIS_STATUA, SAXI_STATUA,
     * TRUCIS_STATUA */
    hic_manens constans character* constans ALIAE[] = {
        "statuae/sporeling.glb", "statuae/mossy-golem.glb",
        "statuae/golem-boulder.glb", "statuae/troll.glb"
    };

    si (k < PERSONAE_LUDI)
    {
        redde persona_ludi(k)->via;
    }
    si (k < COMITUM_STATUAE)
    {
        redde ALIAE[k - PERSONAE_LUDI];
    }
    redde k < MERCATORIS_STATUA ? harena_merces_comitis_via(
        (AsseclaForma)(k - COMITUM_STATUAE))
        : harena_merces_mercatoris_via();
}

interior vacuum
_statuas_legere (
                StatuaFructus* fructus,
                      Piscina* piscina,
    constans BibliothecaRerum* bibliotheca,
             HarenaLocusGenus  locus)
{
    character via[BIBLIOTHECA_RERUM_VIA_MAXIMA];
       chorda octeti;
          i32 k;

    per (k = ZEPHYRUM; k < STATUAE; k++)
    {
        constans character* petita = _statuae_via(k);

        memset(&fructus[k], ZEPHYRUM, magnitudo(fructus[k]));
        si (k > SPORAE_STATUA && locus == HARENA_LOCUS_CONCLAVE)
        {
            perge;
        }
        octeti = heros_plagula(petita, piscina);
        si (octeti.mensura > ZEPHYRUM)
        {
            fructus[k] = statua_glb_legere(octeti, piscina);
            si (!fructus[k].successus)
            {
                fructus[k].statua = NIHIL;
            }
            perge;
        }
        si (!bibliotheca_rerum_invenire(bibliotheca, COLLECTIO,
            petita, NIHIL, via, BIBLIOTHECA_RERUM_VIA_MAXIMA))
        {
            si (k < COMITUM_STATUAE)       /* comites: ex codice */
            {
                imprimere("harena: no model %s, drawing a simple"
                    " figure\n", petita);
            }
            perge;
        }
        fructus[k] = statua_glb_legere(filum_legere_totum(via,
            piscina), piscina);
        si (!fructus[k].successus)
        {
            fprintf(stderr, "harena: %s: %.*s\n", via,
                (integer)fructus[k].error.mensura,
                (constans character*)fructus[k].error.datum);
            fructus[k].statua = NIHIL;
        }
    }
}

b32
harena_apparatum_struere (
              HarenaApparatus* a,
                      Piscina* piscina,
    constans BibliothecaRerum* bibliotheca,
                StatuaPictrix* sp,
             HarenaLocusGenus  locus)
{
    StatuaFructus statuae[STATUAE];
           chorda bestiae[PUGNA_GENERA];
              i32 k;

    memset(a, ZEPHYRUM, magnitudo(*a));
    _statuas_legere(statuae, piscina, bibliotheca, locus);
    bestiae[PUGNA_LIMAX] = filum_legere_totum(HARENA_FIGURAE
        "/limax.stml", piscina);
    bestiae[PUGNA_SPORA] = filum_legere_totum(HARENA_FIGURAE
        "/spora.stml", piscina);
    a->pictura = harena_pictura_creare(piscina, statuae, bestiae,
        &statuae[SPORAE_STATUA]);
    si (a->pictura)
    {
        (vacuum)harena_picturam_praeparare(a->pictura, sp);
    }
    si (!a->pictura || locus == HARENA_LOCUS_CONCLAVE)
    {
        redde a->pictura != NIHIL;
    }
    a->gigantis = harena_gigas_pictura_creare(piscina,
        &statuae[GIGANTIS_STATUA], &statuae[SAXI_STATUA],
        &statuae[TRUCIS_STATUA]);
    si (!a->gigantis)
    {
        redde FALSUM;
    }
    si (locus == HARENA_LOCUS_GIGANTIS)
    {
        harena_picturam_locum_ponere(a->pictura, harena_gigas_locare,
            a->gigantis);
        redde VERUM;
    }
    harena_gigas_picturam_sine_conclavi(a->gigantis, VERUM);
    si (!harena_descensus_picturam_creare(&a->descensus, piscina,
        a->pictura, sp, a->gigantis))
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < ASSECLAE_FORMAE; k++)
    {
        (vacuum)harena_merces_comitem_vestire(a->descensus.mercium,
            piscina, (AsseclaForma)k,
            statuae[COMITUM_STATUAE + k].statua);
        (vacuum)harena_furti_picturam_vestire(a->descensus.furtum,
            piscina, (AsseclaForma)k,
            statuae[COMITUM_STATUAE + k].statua);
    }
    (vacuum)harena_merces_mercatorem_vestire(a->descensus.mercium,
        piscina, statuae[MERCATORIS_STATUA].statua);
    redde VERUM;
}
