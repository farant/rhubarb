/* ludus_exemplaria_index.c - vide ludus_exemplaria_index.h */

#include "ludus_exemplaria_index.h"
#include "chorda.h"
#include "filum.h"
#include "iter_directoria.h"
#include <stdio.h>
#include <string.h>

#define NUMERI_CIFRAE  18u    /* in s64 semper capitur */

/* numerus post praefixum, solis cifris; FALSUM: nomen alienum est */
interior b32
_numerum_legere (
                chorda  titulus,
    constans character* praefixum,
                   s64* numerus)
{
    i32 n = (i32)strlen(praefixum);
    i32 k;

    si (   titulus.mensura <= n || titulus.mensura > n + NUMERI_CIFRAE
        || memcmp(titulus.datum, praefixum, n) != ZEPHYRUM)
    {
        redde FALSUM;
    }
    *numerus = ZEPHYRUM;
    per (k = n; k < titulus.mensura; k++)
    {
        i8 c = titulus.datum[k];

        si (c < '0' || c > '9')
        {
            redde FALSUM;
        }
        *numerus = *numerus * X + (s64)(c - '0');
    }
    /* "007" aliud nomen est ac "7" */
    redde titulus.mensura == n + I || titulus.datum[n] != '0';
}

/* locus nominis post directorium ultimum */
interior i32
_finis_directorii (
    constans character* via)
{
    i32 finis = (i32)strlen(via);

    dum (   finis > ZEPHYRUM && via[finis - I] != '/'
         && via[finis - I] != '\\')
    {
        finis--;
    }
    redde finis;
}

interior vacuum
_ordinatim_addere (
                       Xar* x,
    LudusExemplarIntroitus  novus)
{
    LudusExemplarIntroitus* locus = (LudusExemplarIntroitus*)
        xar_addere(x);
                       i32 k      = xar_numerus(x);

    si (!locus)
    {
        redde;
    }
    *locus = novus;
    per (k = k - I; k > ZEPHYRUM; k--)
    {
        LudusExemplarIntroitus* a = (LudusExemplarIntroitus*)
            xar_obtinere(x, k - I);
        LudusExemplarIntroitus* b = (LudusExemplarIntroitus*)
            xar_obtinere(x, k);
         LudusExemplarIntroitus t;

        si (a->numerus >= b->numerus)
        {
            frange;
        }
        t   = *a;
        *a  = *b;
        *b  = t;
    }
}

Xar*
ludus_exemplaria_enumerare (
    constans character* via,
    constans character* genus,
               Piscina* piscina)
{
                     Xar* x = xar_creare(piscina,
                         magnitudo(LudusExemplarIntroitus));
                     i32  finis      = _finis_directorii(via);
               character* sedes;
               character* praefixum;
     DirectoriumIterator* iterator;
    DirectoriumIntroitus* introitus;

    sedes      = (character*)piscina_allocare(piscina, finis + II);
    praefixum  = (character*)piscina_allocare(piscina,
        (i32)(strlen(via) + strlen(genus)) + IV);
    si (!x || !sedes || !praefixum)
    {
        redde NIHIL;
    }
    sprintf(sedes, "%.*s", (integer)finis, finis ? via : ".");
    si (!finis)
    {
        strcpy(sedes, ".");
    }
    sprintf(praefixum, "%s.%s-", via + finis, genus);
    iterator = directorium_iterator_aperire(sedes, piscina);
    si (!iterator)
    {
        redde x;
    }
    dum ((introitus = directorium_iterator_proximum(iterator)) != NIHIL)
    {
        LudusExemplarIntroitus novus;

        si (   introitus->genus != INTROITUS_FILUM
            || !_numerum_legere(introitus->titulus, praefixum,
                &novus.numerus))
        {
            perge;
        }
        novus.via = (character*)piscina_allocare(piscina, finis
            + introitus->titulus.mensura + I);
        si (!novus.via)
        {
            frange;
        }
        sprintf(novus.via, "%.*s%.*s", (integer)finis, via,
            (integer)introitus->titulus.mensura,
            (constans character*)introitus->titulus.datum);
        _ordinatim_addere(x, novus);
    }
    directorium_iterator_claudere(iterator);
    redde x;
}

vacuum
ludus_exemplaria_sequi (
    constans character* via,
    constans character* nova,
               Piscina* piscina)
{
    hic_manens constans character* constans GENERA[] = {
        "tuta", "ante"
    };
    i32 g;
    i32 k;

    per (g = ZEPHYRUM; g < (i32)(magnitudo(GENERA)
        / magnitudo(GENERA[ZEPHYRUM])); g++)
    {
        Xar* x = ludus_exemplaria_enumerare(via, GENERA[g], piscina);

        per (k = ZEPHYRUM; x && k < xar_numerus(x); k++)
        {
            constans LudusExemplarIntroitus* e = (constans
                LudusExemplarIntroitus*)xar_obtinere(x, k);
                     character* meta = (character*)piscina_allocare(
                         piscina, (i32)(strlen(e->via) + strlen(nova))
                         + II);

            si (meta)
            {
                sprintf(meta, "%s%s", nova, e->via + strlen(via));
                (vacuum)(!filum_existit(meta)
                    && filum_movere(e->via, meta));
            }
        }
    }
}
