/* artes.c - vide artes.h */

#include "artes.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* I: "puncta" una, X gratis, nulla adhuc parta. III: arcum in eadem linea
 * tenebat, quod aedificationes priores legere non poterant; legitur
 * adhuc, non iam scribitur */
#define VERSIO          II
#define VERSIO_CUM_ARCU III
#define VERSIO_ARCUS    I
#define VERSIO_ICTUS    I
#define VERSIO_PRIOR    I
#define NODI_OMNES      (((i32)I << ARTES_NODI) - I)
#define CONCURSUS_OMNES (((i32)I << (i32)ARTES_CONCURSUUM) - I)

hic_manens constans s32 PRETIA[ARTES_ORDINES] = { I, I, II };

/* verba prima septem et altera septem ramis respondent */
hic_manens constans character* constans PRIMA[ARTES_VERBA] = {
    "Crazy", "Bouncy", "Mighty", "Leafy", "Frosty", "Fiery", "Stormy",
    "Golden", "Secret", "Royal", "Wild", "Silly", "Happy", "Sneaky",
    "Super", "Tiny"
};

hic_manens constans character* constans ALTERA[ARTES_VERBA] = {
    "Party", "Pinball", "Giant", "Garden", "Blizzard", "Volcano",
    "Thunder", "Acorn", "Cannon", "Dragon", "Wizard", "Rocket",
    "Squirrel", "Knight", "Comet", "Turtle"
};

hic_manens constans structura {
    constans character* titulus;
    constans character* descriptio;
    constans character* indicium;
} CONCURSUS[ARTES_CONCURSUUM] = {
    { "Steam burst", "Fire on a frozen enemy makes steam",
        "Frost + Fire" },
    { "Firebomb", "Lightning blows up a burning enemy",
        "Fire + Electric" },
    { "Shocking ice", "Lightning hits all on the same ice",
        "Electric + ice on the floor" },
    { "Fire brigade", "Frost puts out a burning enemy",
        "Something is on fire..." },
    { "Smash", "Hit a frozen enemy and it shatters",
        "Frost + any hit" },
    { "Avalanche", "Three shattered within one second",
        "Frost + a crowd" },
    { "Long chain", "Lightning struck four times at once",
        "Electric + a crowd" },
    { "Rainbow acorn", "One acorn hits with all 3 elements",
        "Frost + Fire + Electric" },
    { "Magic garden", "A turret shoots an element",
        "Sprout + an element" },
    { "Grandchildren", "A turret grew another turret",
        "The top of the Sprout branch" },
    { "Snowball fight", "An acorn grew four times, then hit",
        "The Bounce branch" },
    { "Juggling", "Hit an enemy while it is airborne",
        "Launch + a second acorn" },
    { "Good hands", "Caught three acorns in one second",
        "Boomerang + more acorns" },
    { "Steam train", "One acorn left ice and fire behind",
        "Two trails" }
};

/* rami arcus, si glandis nihil impensum est */
hic_manens constans i32 PRIMA_ARCUS[IACTUS_RAMI] = {
    XIII, XI, XIV, I, IV, V, VI
};
hic_manens constans i32 ALTERA_ARCUS[IACTUS_RAMI] = {
    XI, ZEPHYRUM, VIII, I, IV, V, VI
};

/* rami ictuum, si nec glandis nec arcus quidquam impensum est */
hic_manens constans i32 PRIMA_ICTUS[IACTUS_RAMI] = {
    II, ZEPHYRUM, X, XIV, IV, V, VI
};
hic_manens constans i32 ALTERA_ICTUS[IACTUS_RAMI] = {
    XIII, ZEPHYRUM, XI, II, IV, V, VI
};

#define V_(modus)  IACTUS_VEXILLUM(modus)

/* una per arborem, quia puncta communia sunt. Puncta decem non
 * excedunt; quae nondum constant ex parte emuntur */
hic_manens constans i32 EXEMPLA[ARTES_GENERA] = {
    V_(IACTUS_RESILI) | V_(IACTUS_CRESCE) | V_(IACTUS_FRIGIDA)
        | V_(IACTUS_CONGELA) | V_(IACTUS_VIA_GLACIEI),
    V_(ARCUS_GEMINA) | V_(ARCUS_EXPANDE) | V_(ARCUS_IGNEA)
        | V_(ARCUS_VIA_IGNIS),
    V_(ICTUS_ADDE) | V_(ICTUS_CREBER) | V_(ICTUS_FULGENS)
        | V_(ICTUS_FULMEN)
};

vacuum
artes_incipere (
    Artes* a)
{
    i32 k;

    memset(a, ZEPHYRUM, magnitudo(*a));
    a->initium = (s32)ARTES_PUNCTA;
    per (k = ZEPHYRUM; k < ARTES_GENERA; k++)
    {
        a->nodi[k * ARTES_LUSORES] = EXEMPLA[k];
        artes_servare(a, ZEPHYRUM, k);
        a->nodi[k * ARTES_LUSORES] = ZEPHYRUM;
    }
}

s32
artes_puncta (
    constans Artes* a)
{
    s32 summa = a->initium + a->merita;

    redde summa > (s32)ARTES_PUNCTA_SUMMA ? (s32)ARTES_PUNCTA_SUMMA
        : summa;
}

b32
artes_initium_ponere (
    Artes* a,
      s32  initium)
{
    si (initium == a->initium)
    {
        redde FALSUM;
    }
    a->initium = initium;
    redde artes_conciliare(a);
}

interior vacuum
_arbores_vacare (
    Artes* a,
      i32  lusor)
{
    i32 k;

    per (k = lusor % ARTES_LUSORES; k < ARTES_ARBORES; k +=
        ARTES_LUSORES)
    {
        a->nodi[k] = ZEPHYRUM;
    }
}

b32
artes_conciliare (
    Artes* a)
{
    b32 reddita = FALSUM;
    i32 k;

    per (k = ZEPHYRUM; k < ARTES_LUSORES; k++)
    {
        si (artes_residua(a, k) < ZEPHYRUM)
        {
            _arbores_vacare(a, k);
            a->redditae  |= (i32)I << k;
            reddita      = VERUM;
        }
    }
    redde reddita;
}

b32
artes_punctum_addere (
    Artes* a)
{
    si (artes_puncta(a) >= (s32)ARTES_PUNCTA_SUMMA)
    {
        redde FALSUM;
    }
    a->merita++;
    redde VERUM;
}

s32
artes_pretium (
    i32 nodus)
{
    redde nodus < ARTES_NODI ? PRETIA[nodus / IACTUS_RAMI] : ZEPHYRUM;
}

s32
artes_sumptus (
    i32 nodi)
{
    s32 summa = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < ARTES_NODI; k++)
    {
        summa += nodi & IACTUS_VEXILLUM(k) ? artes_pretium(k)
            : ZEPHYRUM;
    }
    redde summa;
}

s32
artes_impensa (
    constans Artes* a,
               i32  lusor)
{
    s32 summa = ZEPHYRUM;
    i32 k;

    per (k = lusor % ARTES_LUSORES; k < ARTES_ARBORES; k +=
        ARTES_LUSORES)
    {
        summa += artes_sumptus(a->nodi[k]);
    }
    redde summa;
}

s32
artes_residua (
    constans Artes* a,
               i32  lusor)
{
    redde artes_puncta(a) - artes_impensa(a, lusor);
}

b32
artes_habet (
    constans Artes* a,
               i32  lusor,
               i32  nodus)
{
    redde (a->nodi[lusor] & IACTUS_VEXILLUM(nodus)) != ZEPHYRUM;
}

ArtesExitus
artes_iudicare (
    constans Artes* a,
               i32  lusor,
               i32  nodus)
{
    si (artes_habet(a, lusor, nodus))
    {
        redde ARTES_ABLATA;
    }
    si (   nodus >= ARTES_NODI || (nodus >= IACTUS_RAMI
        && !artes_habet(a, lusor, nodus - IACTUS_RAMI)))
    {
        redde ARTES_CLAUSA;
    }
    redde artes_residua(a, lusor) < artes_pretium(nodus) ? ARTES_PAUPER
        : ARTES_ADDITA;
}

ArtesExitus
artes_mutare (
    Artes* a,
      i32  lusor,
      i32  nodus)
{
    ArtesExitus exitus = artes_iudicare(a, lusor, nodus);

    si (exitus == ARTES_ADDITA)
    {
        a->nodi[lusor]  |= IACTUS_VEXILLUM(nodus);
        a->redditae     &= ~((i32)I << (lusor % ARTES_LUSORES));
    }
    si (exitus == ARTES_ABLATA)
    {
        per (; nodus < ARTES_NODI; nodus += IACTUS_RAMI)
        {
            a->nodi[lusor] &= ~IACTUS_VEXILLUM(nodus);
        }
    }
    redde exitus;
}

vacuum
artes_reddere_omnes (
    Artes* a,
      i32  lusor)
{
    a->nodi[lusor] = ZEPHYRUM;
}

i32
artes_ponere (
    Artes* a,
      i32  lusor,
      i32  nodi)
{
    i32 k;

    a->nodi[lusor] = ZEPHYRUM;
    per (k = ZEPHYRUM; k < ARTES_NODI; k++)
    {
        si (nodi & IACTUS_VEXILLUM(k))
        {
            (vacuum)artes_mutare(a, lusor, k);
        }
    }
    redde a->nodi[lusor];
}

vacuum
artes_telum_mutare (
    Artes* a,
      i32  lusor,
      b32  retro)
{
    lusor %= ARTES_LUSORES;
    a->tela[lusor] = (a->tela[lusor] + (retro ? (i32)TELA - I : I))
        % (i32)TELA;
}

/* rami duo in quibus plurima impensa sunt */
interior vacuum
_titulum_fingere (
    ArtesServata* s)
{
    i32 nodi    = s->nodi ? s->nodi : (s->arci ? s->arci : s->ictus);
    s32 maxima  = -I;
    s32 altera  = -I;
    i32 ramus;

    s->primum   = ZEPHYRUM;
    s->alterum  = VII;
    per (ramus = ZEPHYRUM; ramus < IACTUS_RAMI; ramus++)
    {
        s32 summa  = ZEPHYRUM;
        i32 nodus;

        per (nodus = ramus; nodus < ARTES_NODI; nodus += IACTUS_RAMI)
        {
            summa += nodi & IACTUS_VEXILLUM(nodus)
                ? artes_pretium(nodus) : ZEPHYRUM;
        }
        si (summa > maxima)
        {
            si (maxima > ZEPHYRUM)
            {
                s->alterum = s->primum;
            }
            altera     = maxima;
            maxima     = summa;
            s->primum  = ramus;
        }
        alioquin si (summa > altera && summa > ZEPHYRUM)
        {
            altera      = summa;
            s->alterum  = ramus;
        }
    }
    si (!s->nodi && nodi)
    {
        s->primum = (s->arci ? PRIMA_ARCUS : PRIMA_ICTUS)[s->primum];
        si (altera > ZEPHYRUM)
        {
            s->alterum = (s->arci ? ALTERA_ARCUS
                : ALTERA_ICTUS)[s->alterum];
        }
    }
}

b32
artes_servata_plena (
    constans ArtesServata* s)
{
    redde s->nodi || s->arci || s->ictus;
}

vacuum
artes_servare (
    Artes* a,
      i32  lusor,
      i32  sedes)
{
    ArtesServata* s     = &a->servatae[sedes % ARTES_SERVATAE];
             b32  nova  = !artes_servata_plena(s);

    lusor     %= ARTES_LUSORES;
    s->nodi   = a->nodi[lusor];
    s->arci   = a->nodi[ARTES_ARCUS(lusor)];
    s->ictus  = a->nodi[ARTES_ICTUS(lusor)];
    si (nova)
    {
        _titulum_fingere(s);
    }
}

b32
artes_revocare (
    Artes* a,
      i32  lusor,
      i32  sedes)
{
    constans ArtesServata* s = &a->servatae[sedes % ARTES_SERVATAE];

    lusor %= ARTES_LUSORES;
    si (!artes_servata_plena(s))
    {
        redde FALSUM;
    }
    _arbores_vacare(a, lusor);
    (vacuum)artes_ponere(a, lusor, s->nodi);
    (vacuum)artes_ponere(a, ARTES_ARCUS(lusor), s->arci);
    (vacuum)artes_ponere(a, ARTES_ICTUS(lusor), s->ictus);
    redde VERUM;
}

interior i32
_circumire (
    i32 verbum,
    s32 gradus)
{
    s32 summa = (s32)ARTES_VERBA;

    redde (i32)((((s32)verbum + gradus) % summa + summa) % summa);
}

vacuum
artes_titulum_mutare (
    Artes* a,
      i32  sedes,
      s32  primum,
      s32  alterum)
{
    ArtesServata* s = &a->servatae[sedes % ARTES_SERVATAE];

    s->primum   = _circumire(s->primum, primum);
    s->alterum  = _circumire(s->alterum, alterum);
}

vacuum
artes_titulus (
    constans Artes* a,
               i32  sedes,
         character* titulus)
{
    constans ArtesServata* s = &a->servatae[sedes % ARTES_SERVATAE];

    titulus[ZEPHYRUM] = '\0';
    si (artes_servata_plena(s))
    {
        sprintf(titulus, "%s %s", PRIMA[s->primum],
            ALTERA[s->alterum]);
    }
}

b32
artes_inventum (
    constans Artes* a,
    ArtesConcursus  concursus)
{
    redde (a->inventa & ((i32)I << (i32)concursus)) != ZEPHYRUM;
}

b32
artes_invenire (
             Artes* a,
    ArtesConcursus  concursus)
{
    si (   (i32)concursus >= ARTES_CONCURSUUM || artes_inventum(a,
        concursus))
    {
        redde FALSUM;
    }
    a->inventa |= (i32)I << (i32)concursus;
    redde VERUM;
}

constans character*
artes_concursus_titulus (
    ArtesConcursus concursus)
{
    redde (i32)concursus < ARTES_CONCURSUUM
        ? CONCURSUS[concursus].titulus : "";
}

constans character*
artes_concursus_descriptio (
    ArtesConcursus concursus)
{
    redde (i32)concursus < ARTES_CONCURSUUM
        ? CONCURSUS[concursus].descriptio : "";
}

constans character*
artes_concursus_indicium (
    ArtesConcursus concursus)
{
    redde (i32)concursus < ARTES_CONCURSUUM
        ? CONCURSUS[concursus].indicium : "";
}

vacuum
artes_scribere (
    constans Artes* a,
         character* linea)
{
    i32 k;

    linea += sprintf(linea, "artes %u %d %d %u", VERSIO, a->initium,
        a->merita, a->inventa);
    per (k = ZEPHYRUM; k < ARTES_LUSORES; k++)
    {
        linea += sprintf(linea, " %u", a->nodi[k]);
    }
    per (k = ZEPHYRUM; k < ARTES_SERVATAE; k++)
    {
        linea += sprintf(linea, " %u %u %u", a->servatae[k].nodi,
            a->servatae[k].primum, a->servatae[k].alterum);
    }
}

vacuum
artes_arcum_scribere (
    constans Artes* a,
         character* linea)
{
    i32 k;

    linea += sprintf(linea, "arcus %u", VERSIO_ARCUS);
    per (k = ZEPHYRUM; k < ARTES_LUSORES; k++)
    {
        linea += sprintf(linea, " %u", a->nodi[ARTES_ARCUS(k)]);
    }
    per (k = ZEPHYRUM; k < ARTES_SERVATAE; k++)
    {
        linea += sprintf(linea, " %u", a->servatae[k].arci);
    }
    per (k = ZEPHYRUM; k < ARTES_LUSORES; k++)
    {
        linea += sprintf(linea, " %u", a->tela[k]);
    }
}

vacuum
artes_ictus_scribere (
    constans Artes* a,
         character* linea)
{
    i32 k;

    linea += sprintf(linea, "ictus %u", VERSIO_ICTUS);
    per (k = ZEPHYRUM; k < ARTES_LUSORES; k++)
    {
        linea += sprintf(linea, " %u", a->nodi[ARTES_ICTUS(k)]);
    }
    per (k = ZEPHYRUM; k < ARTES_SERVATAE; k++)
    {
        linea += sprintf(linea, " %u", a->servatae[k].ictus);
    }
    /* raro: aedificationes priores finem lineae praetereunt */
    si (a->redditae)
    {
        linea += sprintf(linea, " %u", a->redditae);
    }
}

/* sine inferiore nullus; puncta non numerantur */
interior i32
_nodi_ordinati (
    i32 nodi)
{
    i32 k;

    per (k = IACTUS_RAMI; k < ARTES_NODI; k++)
    {
        si (!(nodi & IACTUS_VEXILLUM(k - IACTUS_RAMI)))
        {
            nodi &= ~IACTUS_VEXILLUM(k);
        }
    }
    redde nodi;
}

/* numerus proximus intra @summam; @linea promovetur */
interior b32
_numerum_legere (
     constans character** linea,
                    i32   summa,
                    i32*  valor)
{
            character* finis;
    insignatus longus  lectus;

    si (**linea != ' ' || (*linea)[I] < '0' || (*linea)[I] > '9')
    {
        redde FALSUM;
    }
    lectus = strtoul(*linea, &finis, X);
    si (lectus > summa)
    {
        redde FALSUM;
    }
    *linea = finis;
    *valor = (i32)lectus;
    redde VERUM;
}

/* numeri post titulum et versionem; @a semiplena manere potest */
interior b32
_arcum_legere (
                 Artes* a,
    constans character* linea)
{
    i32 nodi;
    i32 k;

    per (k = ZEPHYRUM; k < ARTES_LUSORES; k++)
    {
        si (!_numerum_legere(&linea, NODI_OMNES, &nodi))
        {
            redde FALSUM;
        }
        a->nodi[ARTES_ARCUS(k)] = _nodi_ordinati(nodi);
    }
    per (k = ZEPHYRUM; k < ARTES_SERVATAE; k++)
    {
        si (!_numerum_legere(&linea, NODI_OMNES, &a->servatae[k].arci))
        {
            redde FALSUM;
        }
    }
    per (k = ZEPHYRUM; k < ARTES_LUSORES; k++)
    {
        si (!_numerum_legere(&linea, (i32)TELA - I, &a->tela[k]))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

b32
artes_arcum_legere (
                 Artes* a,
    constans character* linea)
{
    Artes nova = *a;
      i32 versio;

    si (strncmp(linea, "arcus", V) != ZEPHYRUM)
    {
        redde FALSUM;
    }
    linea += V;
    si (   !_numerum_legere(&linea, VERSIO_ARCUS, &versio)
        || versio == ZEPHYRUM || !_arcum_legere(&nova, linea))
    {
        redde FALSUM;
    }
    *a = nova;
    redde VERUM;
}

b32
artes_ictus_legere (
                 Artes* a,
    constans character* linea)
{
    Artes nova = *a;
      i32 versio;
      i32 nodi;
      i32 k;

    si (strncmp(linea, "ictus", V) != ZEPHYRUM)
    {
        redde FALSUM;
    }
    linea += V;
    si (   !_numerum_legere(&linea, VERSIO_ICTUS, &versio)
        || versio == ZEPHYRUM)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < ARTES_LUSORES; k++)
    {
        si (!_numerum_legere(&linea, NODI_OMNES, &nodi))
        {
            redde FALSUM;
        }
        nova.nodi[ARTES_ICTUS(k)] = _nodi_ordinati(nodi);
    }
    per (k = ZEPHYRUM; k < ARTES_SERVATAE; k++)
    {
        si (!_numerum_legere(&linea, NODI_OMNES,
            &nova.servatae[k].ictus))
        {
            redde FALSUM;
        }
    }
    si (!_numerum_legere(&linea, ((i32)I << ARTES_LUSORES) - I,
        &nova.redditae))
    {
        nova.redditae = ZEPHYRUM;
    }
    *a = nova;
    redde VERUM;
}

b32
artes_legere (
                 Artes* a,
    constans character* linea)
{
    Artes nova;
      i32 versio;
      i32 initium  = ARTES_PUNCTA;
      i32 merita   = ZEPHYRUM;
      i32 nodi[ARTES_LUSORES];
      i32 k;

    artes_incipere(&nova);
    si (strncmp(linea, "artes", V) != ZEPHYRUM)
    {
        redde FALSUM;
    }
    linea += V;
    si (   !_numerum_legere(&linea, VERSIO_CUM_ARCU, &versio)
        || versio < VERSIO_PRIOR
        || !_numerum_legere(&linea, ARTES_PUNCTA_SUMMA, &initium)
        || (versio != VERSIO_PRIOR
        && !_numerum_legere(&linea, ARTES_PUNCTA_SUMMA, &merita))
        || !_numerum_legere(&linea, CONCURSUS_OMNES, &nova.inventa))
    {
        redde FALSUM;
    }
    nova.initium  = (s32)initium;
    nova.merita   = (s32)merita;
    per (k = ZEPHYRUM; k < ARTES_LUSORES; k++)
    {
        si (!_numerum_legere(&linea, NODI_OMNES, &nodi[k]))
        {
            redde FALSUM;
        }
        nova.nodi[k] = _nodi_ordinati(nodi[k]);
    }
    /* puncta omnia gratis erant: pretium emptorum partum fit */
    si (versio == VERSIO_PRIOR)
    {
        nova.initium = (s32)ARTES_PUNCTA;
        per (k = ZEPHYRUM; k < ARTES_LUSORES; k++)
        {
            s32 desunt = artes_sumptus(nova.nodi[k]) - nova.initium;

            si (desunt > nova.merita)
            {
                nova.merita = desunt;
            }
        }
    }
    per (k = ZEPHYRUM; k < ARTES_SERVATAE; k++)
    {
        ArtesServata* s = &nova.servatae[k];

        si (   !_numerum_legere(&linea, NODI_OMNES, &s->nodi)
            || !_numerum_legere(&linea, ARTES_VERBA - I, &s->primum)
            || !_numerum_legere(&linea, ARTES_VERBA - I, &s->alterum))
        {
            redde FALSUM;
        }
        s->arci   = ZEPHYRUM;
        s->ictus  = ZEPHYRUM;
    }
    si (versio == VERSIO_CUM_ARCU && !_arcum_legere(&nova, linea))
    {
        redde FALSUM;
    }
    *a = nova;
    redde VERUM;
}
