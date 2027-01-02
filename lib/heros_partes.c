/* heros_partes.c - vide heros_partes.h */

#include "heros_partes.h"
#include "heros_alopex.h"
#include "heros_cunicula.h"
#include "heros_draco.h"
#include "heros_fungus.h"
#include "heros_procyon.h"
#include "heros_salamandra.h"
#include "heros_suricata.h"
#include "heros_unicornis.h"
#include "heros_vulpes.h"
#include <string.h>

constans HerosGenus*
heros_genus (
    i32 index)
{
    commutatio (index)
    {
        casus ZEPHYRUM: redde heros_vulpis_genus();
        casus I:        redde heros_procyonis_genus();
        casus II:       redde heros_fungi_genus();
        casus III:      redde heros_cuniculae_genus();
        casus IV:       redde heros_salamandrae_genus();
        casus V:        redde heros_suricatae_genus();
        casus VI:       redde heros_alopecis_genus();
        casus VII:      redde heros_draconis_genus();
        casus VIII:     redde heros_unicornis_genus();
        ordinarius:     redde NIHIL;
    }
}

interior b32
_aequalis (
    constans character* titulus,
    constans character* pars,
                   i32  longitudo)
{
    redde strlen(titulus) == (memoriae_index)longitudo
        && memcmp(titulus, pars, (memoriae_index)longitudo)
            == ZEPHYRUM;
}

constans HerosPars*
heros_partem_invenire (
    constans character*  nomina,
                   i32   longitudo,
   constans HerosGenus** genus)
{
    constans HerosGenus* g;
                    i32  punctum = ZEPHYRUM;
                    i32  k;
                    i32  j;

    dum (punctum < longitudo && nomina[punctum] != '.')
    {
        punctum++;
    }
    per (k = ZEPHYRUM; punctum + I < longitudo; k++)
    {
        g = heros_genus(k);
        si (!g)
        {
            frange;
        }
        si (!_aequalis(g->titulus, nomina, punctum))
        {
            perge;
        }
        per (j = ZEPHYRUM; j < g->partium; j++)
        {
            si (_aequalis(g->partes[j].titulus, nomina + punctum + I,
                longitudo - punctum - I))
            {
                si (genus)
                {
                    *genus = g;
                }
                redde &g->partes[j];
            }
        }
    }
    redde NIHIL;
}
