/* heros_plagula.c - vide heros_plagula.h */

#include "heros_plagula.h"
#include "heros.h"
#include "heroes_infixi.h"
#include "heros_cunicula.h"
#include "heros_descriptio.h"
#include "heros_fungus.h"
#include "heros_motus.h"
#include "heros_otia.h"
#include "heros_procyon.h"
#include "heros_vulpes.h"
#include "statua_glb_scriptor.h"
#include <string.h>

#define MOMENTA_MAXIMA  XVI

nomen structura {
    constans character* titulus;
    constans character* via;
    constans character* vetus;           /* empta cui successit */
                Statua* (*struere)(Piscina*);   /* NIHIL: ex plagula
                                          * heroes_infixi.h */
                   f32  latus_vestis;    /* heros_motus.h */
    constans character* genus;          /* heros_otia.h */
} FiguraDomestica;

hic_manens constans FiguraDomestica FIGURAE[] = {
    { "fox-remade", "statuae/fox-remade.glb", "fox-tinkerer",
      heros_vulpes, 0.0f, "vulpes" },
    { "raccoon-remade", "statuae/raccoon-remade.glb",
      "raccoon-wizard", heros_procyon, HEROIS_PROCYONIS_VESTIS,
      "procyon" },
    { "mushroom-remade", "statuae/mushroom-remade.glb",
      "mushroom", heros_fungus, HEROIS_FUNGI_VESTIS, "fungus" },
    { "rabbit-remade", "statuae/rabbit-remade.glb",
      "rabbit-seamstress", heros_cunicula, HEROIS_CUNICULAE_VESTIS,
      "cunicula" },
    { "meerkat", "statuae/meerkat.glb", NIHIL, NIHIL, 0.0f, NIHIL },
    { "salamander", "statuae/salamander.glb", NIHIL, NIHIL, 0.0f,
      NIHIL },
    { "arctic_fox", "statuae/arctic_fox.glb", NIHIL, NIHIL, 0.0f,
      NIHIL },
    { "dragon_wizard", "statuae/dragon_wizard.glb", NIHIL, NIHIL, 0.0f,
      NIHIL },
    { "unicorn", "statuae/unicorn.glb", NIHIL, NIHIL, 0.0f, NIHIL }
};

#define FIGURARUM  ((i32)(magnitudo(FIGURAE) / magnitudo(FIGURAE[0])))

/* articuli vacui (mandibula vulpis) rete nullum in plagula habent:
 * scriptor rete sine triangulis recusat. Copia nodos, retia, partes
 * suas habet, cetera communicat */
interior b32
_sine_vacuis (
    constans Statua* fons,
             Statua* copia,
            Piscina* piscina)
{
    i32 retium   = ZEPHYRUM;
    i32 partium  = ZEPHYRUM;
    i32 k;
    i32 j;

    *copia         = *fons;
    copia->nodi    = (StatuaNodus*)piscina_allocare(piscina,
        (memoriae_index)fons->nodorum * magnitudo(StatuaNodus));
    copia->retia   = (StatuaRete*)piscina_allocare(piscina,
        (memoriae_index)fons->nodorum * magnitudo(StatuaRete));
    copia->partes  = (StatuaPars*)piscina_allocare(piscina,
        (memoriae_index)fons->partium * magnitudo(StatuaPars));
    si (!copia->nodi || !copia->retia || !copia->partes)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < fons->nodorum; k++)
    {
        constans StatuaRete* r;
                        i32  prima = partium;

        copia->nodi[k] = fons->nodi[k];
        si (fons->nodi[k].rete < ZEPHYRUM)
        {
            perge;
        }
        r = &fons->retia[fons->nodi[k].rete];
        per (j = ZEPHYRUM; j < r->partium; j++)
        {
            si (fons->partes[r->pars_prima + j].indicum > ZEPHYRUM)
            {
                copia->partes[partium++] = fons->partes[r->pars_prima
                    + j];
            }
        }
        copia->nodi[k].rete = -I;
        si (partium > prima)
        {
            copia->nodi[k].rete              = (s32)retium;
            copia->retia[retium].pars_prima  = prima;
            copia->retia[retium].partium     = partium - prima;
            retium++;
        }
    }
    copia->retium   = retium;
    copia->partium  = partium;
    redde VERUM;
}

/* textus plagulae infixae; heros_descriptio hoc et pro "ex" vocat */
interior chorda
_fons_infixus (
      vacuum* ctx,
      chorda  titulus,
     Piscina* piscina)
{
    constans HerosInfixus* h = heroes_infixi();
                   chorda  textus;
                      i32  n = ZEPHYRUM;
                      i32  k;

    (vacuum)ctx;
    memset(&textus, ZEPHYRUM, magnitudo(textus));
    dum (h->titulus && !chorda_aequalis_literis(titulus, h->titulus))
    {
        h++;
    }
    si (!h->titulus)
    {
        redde textus;
    }
    per (k = ZEPHYRUM; h->versus[k]; k++)
    {
        n += (i32)strlen(h->versus[k]);
    }
    textus.datum = (i8*)piscina_allocare(piscina, (memoriae_index)n);
    si (!textus.datum)
    {
        redde textus;
    }
    per (k = ZEPHYRUM; h->versus[k]; k++)
    {
        i32 m = (i32)strlen(h->versus[k]);

        memcpy(textus.datum + textus.mensura, h->versus[k], (size_t)m);
        textus.mensura += m;
    }
    redde textus;
}

Statua*
heros_infixam_struere (
    constans character* titulus,
               Piscina* piscina)
{
    redde heros_descriptionem_legere(_fons_infixus(NIHIL,
        chorda_ex_literis(titulus, piscina), piscina), _fons_infixus,
        NIHIL, piscina).statua;
}

/* statua cum cyclis; NIHIL: struere non potuit */
interior Statua*
_figuram_struere (
    constans FiguraDomestica* figura,
                     Piscina* piscina)
{
                 Statua* statua;
    constans HerosOtium* otia;
                    i32  otiorum;

    si (!figura->struere)
    {
        redde heros_infixam_struere(figura->titulus, piscina);
    }
    statua  = figura->struere(piscina);
    otia    = heros_otia_generis(figura->genus, &otiorum);
    redde statua && heros_motus_otiosi_addere(statua,
        figura->latus_vestis, NIHIL, NIHIL, ZEPHYRUM, otia, otiorum,
        piscina) ? statua : NIHIL;
}

constans character*
heros_plagulae_titulus (
    i32 index)
{
    redde index < FIGURARUM ? FIGURAE[index].titulus : NIHIL;
}

constans character*
heros_plagulae_vetus (
    i32 index)
{
    redde index < FIGURARUM ? FIGURAE[index].vetus : NIHIL;
}

chorda
heros_plagulam_scribere (
    constans Statua* statua,
            Piscina* piscina)
{
            Statua  plena;
    StatuaMomentum  momenta[MOMENTA_MAXIMA];
            chorda  octeti;
            chorda* tituli;
               i32  n = ZEPHYRUM;
               i32  k;

    memset(&octeti, ZEPHYRUM, magnitudo(octeti));
    tituli = (chorda*)piscina_allocare(piscina,
        (memoriae_index)HEROIS_ARTICULI * magnitudo(chorda));
    si (   !statua || !tituli
        || statua->nodorum != (i32)HEROIS_ARTICULI
        || !_sine_vacuis(statua, &plena, piscina))
    {
        redde octeti;
    }
    per (k = ZEPHYRUM; k < (i32)HEROIS_ARTICULI; k++)
    {
        tituli[k] = chorda_ex_literis(heros_articuli_titulus(k),
            piscina);
    }
    per (k = ZEPHYRUM; k < statua->cyclorum && n < MOMENTA_MAXIMA; k++)
    {
        f32 t = heros_motus_ictus(statua, (s32)k);

        si (t >= 0.0f)
        {
            momenta[n].cyclus   = k;
            momenta[n].tempus   = t;
            momenta[n].titulus  = chorda_ex_literis("ictus", piscina);
            n++;
        }
    }
    redde statua_glb_scribere_cum_momentis(&plena, tituli, momenta, n,
        piscina);
}

chorda
heros_plagula (
    constans character* via,
               Piscina* piscina)
{
                 chorda  octeti;
                Piscina* opus;
                 Statua* statua;
                    i32  k;

    memset(&octeti, ZEPHYRUM, magnitudo(octeti));
    per (k = ZEPHYRUM; k < FIGURARUM; k++)
    {
        si (strcmp(FIGURAE[k].via, via) != ZEPHYRUM)
        {
            perge;
        }
        opus = piscina_generare_dynamicum("heros_plagula", M * M);
        si (!opus)
        {
            redde octeti;
        }
        statua = _figuram_struere(&FIGURAE[k], opus);
        si (statua)
        {
            octeti = chorda_transcribere(heros_plagulam_scribere(statua,
                opus), piscina);
        }
        piscina_destruere(opus);
        redde octeti;
    }
    redde octeti;
}
