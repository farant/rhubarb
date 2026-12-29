/* fila_domus.c - scriptum paris (officina M6 2b.3): scriptum quod
 * PLAGULAS per bibliothecas domus tangit (filum, iter_directoria):
 * creare, scribere, legere, metiri, movere, enumerare, delere.
 * Effusio nativa et interpretata OCTETIM eadem esse debet in omni
 * hospite. Via sub officina/build/ (CWD = radix repositorii).
 * Ordo enumerationis hospitis est: tituli ante impressionem
 * ordinantur. */

#include "latina.h"
#include "piscina.h"
#include "chorda.h"
#include "filum.h"
#include "iter_directoria.h"

#include <stdio.h>
#include <string.h>

#define RADIX_FILORUM  "officina/build/scripta_paria_fila"
#define VIA_ALPHA      RADIX_FILORUM "/alpha.txt"
#define VIA_BETA       RADIX_FILORUM "/beta.txt"
#define VIA_GAMMA      RADIX_FILORUM "/gamma.txt"
#define VIA_DELTA      RADIX_FILORUM "/delta.txt"
#define VIA_INTERNA    RADIX_FILORUM "/interna"
#define VIA_PROFUNDA   VIA_INTERNA "/profunda.txt"

#define TITULI_MAXIMI  XVI
#define TITULUS_LONGUS LXIV

interior vacuum
enumerare (
    Piscina* piscina)
{
      DirectoriumIterator* iterator;
     DirectoriumIntroitus* introitus;
                character  tituli[TITULI_MAXIMI][TITULUS_LONGUS];
                character  alveus[TITULUS_LONGUS];
                      i32  numerus = ZEPHYRUM;
                      i32  a;
                      i32  b;

    iterator = directorium_iterator_aperire(RADIX_FILORUM, piscina);
    si (iterator == NIHIL)
    {
        printf("iterator deest\n");
        redde;
    }
    dum ((introitus = directorium_iterator_proximum(iterator)) != NIHIL)
    {
        si (   numerus < TITULI_MAXIMI
            && introitus->titulus.mensura < TITULUS_LONGUS - XVI)
        {
            sprintf(tituli[numerus], "%.*s genus %d mensura %u",
                (int)introitus->titulus.mensura,
                (constans character*)introitus->titulus.datum,
                (int)introitus->genus,
                (introitus->genus == INTROITUS_FILUM)
                    ? (unsigned)introitus->mensura : 0u);
            numerus++;
        }
    }
    directorium_iterator_claudere(iterator);
    per (a = I; a < numerus; a++)
    {
        memcpy(alveus, tituli[a], TITULUS_LONGUS);
        b = a;
        dum (b > ZEPHYRUM && strcmp(tituli[b - I], alveus) > ZEPHYRUM)
        {
            memcpy(tituli[b], tituli[b - I], TITULUS_LONGUS);
            b--;
        }
        memcpy(tituli[b], alveus, TITULUS_LONGUS);
    }
    printf("introitus: %u\n", (unsigned)numerus);
    per (a = ZEPHYRUM; a < numerus; a++)
    {
        printf("  %s\n", tituli[a]);
    }
}

integer
principale (vacuum)
{
    Piscina* piscina;
     chorda  lecta;

    piscina = piscina_generare_dynamicum("fila_domus",
        (memoriae_index)XVI * MXXIV);
    si (piscina == NIHIL)
    {
        printf("piscina deest\n");
        redde I;
    }
    si (directorium_existit(RADIX_FILORUM))
    {
        (vacuum)filum_arborem_delere(RADIX_FILORUM);
    }
    printf("radix ante: %d\n", (int)directorium_existit(RADIX_FILORUM));
    printf("creare: %d\n",
        (int)filum_directorium_creare_si_necesse(RADIX_FILORUM));
    printf("creare iterum: %d\n",
        (int)filum_directorium_creare(RADIX_FILORUM));
    printf("interna: %d\n",
        (int)filum_directorium_creare_cum_parentibus(VIA_INTERNA));
    printf("scribere alpha: %d\n",
        (int)filum_scribere_literis(VIA_ALPHA, "salve, plagula\n"));
    printf("scribere beta: %d\n",
        (int)filum_scribere_literis(VIA_BETA, "beta"));
    printf("scribere gamma: %d\n",
        (int)filum_scribere_literis(VIA_GAMMA, ""));
    printf("scribere profunda: %d\n",
        (int)filum_scribere_literis(VIA_PROFUNDA, "in profundo\n"));
    printf("existit alpha: %d  delta: %d\n",
        (int)filum_existit(VIA_ALPHA), (int)filum_existit(VIA_DELTA));
    printf("mensura alpha: %u  beta: %u  gamma: %u  delta: %u\n",
        (unsigned)filum_mensura(VIA_ALPHA),
        (unsigned)filum_mensura(VIA_BETA),
        (unsigned)filum_mensura(VIA_GAMMA),
        (unsigned)filum_mensura(VIA_DELTA));
    lecta = filum_legere_totum(VIA_ALPHA, piscina);
    printf("lecta alpha (%u): %.*s", (unsigned)lecta.mensura,
        (int)lecta.mensura, (constans character*)lecta.datum);
    lecta = filum_legere_totum(VIA_DELTA, piscina);
    printf("lecta delta (%u)\n", (unsigned)lecta.mensura);
    enumerare(piscina);
    printf("movere beta in delta: %d\n",
        (int)filum_movere(VIA_BETA, VIA_DELTA));
    printf("superscribere alpha: %d\n",
        (int)filum_scribere_literis(VIA_ALPHA, "brevis"));
    printf("movere delta super alpha: %d\n",
        (int)filum_movere(VIA_DELTA, VIA_ALPHA));
    lecta = filum_legere_totum(VIA_ALPHA, piscina);
    printf("lecta alpha (%u): %.*s\n", (unsigned)lecta.mensura,
        (int)lecta.mensura, (constans character*)lecta.datum);
    /* duae vocationes in duabus sententiis: ordo argumentorum
     * aestimandorum in C non definitur (cl a dextra aestimat) */
    printf("delere gamma: %d\n", (int)filum_delere(VIA_GAMMA));
    printf("delere iterum: %d\n", (int)filum_delere(VIA_GAMMA));
    enumerare(piscina);
    printf("arborem delere: %d\n",
        (int)filum_arborem_delere(RADIX_FILORUM));
    printf("radix post: %d\n", (int)directorium_existit(RADIX_FILORUM));
    piscina_destruere(piscina);
    redde ZEPHYRUM;
}
