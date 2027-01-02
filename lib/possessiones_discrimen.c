/* possessiones_discrimen.c - vide possessiones_discrimen.h */
#include "possessiones_discrimen.h"
#include <stdio.h>
#include <string.h>

#define CLAVIS_MENSURA  LXIV
#define VALOR_MENSURA   LXXX

nomen structura {
    PossessionesDiscrimenFunctio  functio;
                          vacuum* contextus;
                             i32  numerus;
} Collectio;

interior vacuum
_textus (
             Collectio* c,
    constans character* clavis,
    constans character* a,
    constans character* b)
{
    si (strcmp(a, b) == ZEPHYRUM)
    {
        redde;
    }
    c->numerus++;
    si (c->functio)
    {
        c->functio(c->contextus, clavis, a, b);
    }
}

interior vacuum
_numerus (
             Collectio* c,
    constans character* clavis,
                   s64  a,
                   s64  b)
{
    character va[VALOR_MENSURA];
    character vb[VALOR_MENSURA];

    si (a == b)
    {
        redde;
    }
    sprintf(va, "%.0f", (duplex)a);
    sprintf(vb, "%.0f", (duplex)b);
    _textus(c, clavis, va, vb);
}

/* "titulus.index" */
interior vacuum
_membrum (
             Collectio* c,
    constans character* titulus,
                   i32  index,
                   s64  a,
                   s64  b)
{
    character clavis[CLAVIS_MENSURA];

    si (a != b)
    {
        sprintf(clavis, "%.40s.%lu", titulus, (insignatus longus)index);
        _numerus(c, clavis, a, b);
    }
}

/* "titulus.index.campus" */
interior vacuum
_campus (
             Collectio* c,
    constans character* titulus,
                   i32  index,
    constans character* campus,
                   s64  a,
                   s64  b)
{
    character clavis[CLAVIS_MENSURA];

    si (a != b)
    {
        sprintf(clavis, "%.20s.%lu.%.20s", titulus,
            (insignatus longus)index, campus);
        _numerus(c, clavis, a, b);
    }
}

interior vacuum
_peculium (
             Collectio* c,
     constans Peculium* a,
     constans Peculium* b)
{
    i32 k;

    _numerus(c, "peculium.nummi", (s64)a->nummi, (s64)b->nummi);
    per (k = ZEPHYRUM; k < (i32)PECULIUM_RES; k++)
    {
        _membrum(c, "peculium.res", k, (s64)a->res[k],
            (s64)b->res[k]);
    }
    per (k = ZEPHYRUM; k < ASSECLAE_MAXIMUS; k++)
    {
        _membrum(c, "peculium.formae", k, (s64)a->formae[k],
            (s64)b->formae[k]);
    }
}

interior vacuum
_artes (
          Collectio* c,
     constans Artes* a,
     constans Artes* b)
{
    i32 k;

    _numerus(c, "artes.initium", (s64)a->initium, (s64)b->initium);
    _numerus(c, "artes.merita", (s64)a->merita, (s64)b->merita);
    _numerus(c, "artes.experientia", (s64)a->experientia,
        (s64)b->experientia);
    _numerus(c, "artes.inventa", (s64)a->inventa, (s64)b->inventa);
    _numerus(c, "artes.redditae", (s64)a->redditae, (s64)b->redditae);
    per (k = ZEPHYRUM; k < (i32)ARTES_ARBORES; k++)
    {
        _membrum(c, "artes.nodi", k, (s64)a->nodi[k], (s64)b->nodi[k]);
    }
    per (k = ZEPHYRUM; k < ARTES_LUSORES; k++)
    {
        _membrum(c, "artes.tela", k, (s64)a->tela[k], (s64)b->tela[k]);
    }
    per (k = ZEPHYRUM; k < ARTES_SERVATAE; k++)
    {
        constans ArtesServata* sa = &a->servatae[k];
        constans ArtesServata* sb = &b->servatae[k];

        _campus(c, "artes.servatae", k, "nodi", (s64)sa->nodi,
            (s64)sb->nodi);
        _campus(c, "artes.servatae", k, "arci", (s64)sa->arci,
            (s64)sb->arci);
        _campus(c, "artes.servatae", k, "ictus", (s64)sa->ictus,
            (s64)sb->ictus);
        _campus(c, "artes.servatae", k, "primum", (s64)sa->primum,
            (s64)sb->primum);
        _campus(c, "artes.servatae", k, "alterum", (s64)sa->alterum,
            (s64)sb->alterum);
    }
}

interior vacuum
_locus (
                      Collectio* c,
             constans character* titulus,
     constans PossessionesLocus* a,
     constans PossessionesLocus* b)
{
    character clavis[CLAVIS_MENSURA];

    sprintf(clavis, "%.30s.notus", titulus);
    _numerus(c, clavis, (s64)a->notus, (s64)b->notus);
    sprintf(clavis, "%.30s.terrenum", titulus);
    _numerus(c, clavis, (s64)a->terrenum, (s64)b->terrenum);
    sprintf(clavis, "%.30s.orbis", titulus);
    _numerus(c, clavis, (s64)a->orbis, (s64)b->orbis);
    sprintf(clavis, "%.30s.x", titulus);
    _numerus(c, clavis, (s64)a->x, (s64)b->x);
    sprintf(clavis, "%.30s.z", titulus);
    _numerus(c, clavis, (s64)a->z, (s64)b->z);
    sprintf(clavis, "%.30s.gyrus", titulus);
    _numerus(c, clavis, (s64)a->gyrus, (s64)b->gyrus);
    sprintf(clavis, "%.30s.oppidum", titulus);
    _numerus(c, clavis, (s64)a->oppidum, (s64)b->oppidum);
}

interior vacuum
_eruditio (
             Collectio* c,
     constans Eruditio* a,
     constans Eruditio* b)
{
    i32 k;
    i32 j;

    per (k = ZEPHYRUM; k < (i32)LINGUAE; k++)
    {
        constans EruditioLinguae* la         = &a->linguae[k];
        constans EruditioLinguae* lb         = &b->linguae[k];
                             i32  ordo       = ZEPHYRUM;
                             i32  exercitia  = ZEPHYRUM;

        _campus(c, "eruditio", k, "signorum", (s64)la->signorum,
            (s64)lb->signorum);
        per (j = ZEPHYRUM; j < ERUDITIO_SIGNA; j++)
        {
            ordo       += la->ordo[j] != lb->ordo[j];
            exercitia  += la->exercitia[j] != lb->exercitia[j];
        }
        _campus(c, "eruditio", k, "ordo.mutata", ZEPHYRUM, (s64)ordo);
        _campus(c, "eruditio", k, "exercitia.mutata", ZEPHYRUM,
            (s64)exercitia);
        si (memcmp(la->verba, lb->verba, ERUDITIO_VERBA) != ZEPHYRUM)
        {
            character clavis[CLAVIS_MENSURA];
            character va[VALOR_MENSURA];
            character vb[VALOR_MENSURA];

            /* finis verborum: ubi primum discrepent */
            per (j = ZEPHYRUM; j < ERUDITIO_VERBA - I
                && la->verba[j] == lb->verba[j]; j++)
            {
            }
            sprintf(clavis, "eruditio.%lu.verba", (insignatus longus)k);
            sprintf(va, "ab octeto %lu: %.40s", (insignatus longus)j,
                la->verba + j);
            sprintf(vb, "ab octeto %lu: %.40s", (insignatus longus)j,
                lb->verba + j);
            _textus(c, clavis, va, vb);
        }
    }
}

interior vacuum
_stelae (
                Collectio* c,
     constans StelaeNotae* a,
     constans StelaeNotae* b)
{
    i32 mutatae = ZEPHYRUM;
    i32 k;

    _numerus(c, "stelae.numerus", (s64)a->numerus, (s64)b->numerus);
    per (k = ZEPHYRUM; k < STELAE_NOTARUM; k++)
    {
        mutatae += memcmp(&a->notae[k], &b->notae[k],
            magnitudo(StelaeNota)) != ZEPHYRUM;
    }
    _numerus(c, "stelae.notae.mutatae", ZEPHYRUM, (s64)mutatae);
}

interior vacuum
_charta (
                  Collectio* c,
         constans character* titulus,
     constans ChartaMemoria* a,
     constans ChartaMemoria* b)
{
    character clavis[CLAVIS_MENSURA];
          i32 mutata = ZEPHYRUM;
          i32 k;

    sprintf(clavis, "%.30s.notus", titulus);
    _numerus(c, clavis, (s64)a->notus, (s64)b->notus);
    sprintf(clavis, "%.30s.terrenum", titulus);
    _numerus(c, clavis, (s64)a->terrenum, (s64)b->terrenum);
    sprintf(clavis, "%.30s.orbis", titulus);
    _numerus(c, clavis, (s64)a->orbis, (s64)b->orbis);
    /* bina bita per quadratum */
    per (k = ZEPHYRUM; k < CHARTA_NOTITIAE_QUADRATA; k++)
    {
        i32 loco = (k % IV) * II;

        mutata += ((a->bini[k / IV] >> loco) & III)
            != ((b->bini[k / IV] >> loco) & III);
    }
    sprintf(clavis, "%.30s.quadrata.mutata", titulus);
    _numerus(c, clavis, ZEPHYRUM, (s64)mutata);
}

i32
possessiones_discernere (
            constans Possessiones* a,
            constans Possessiones* b,
     PossessionesDiscrimenFunctio  functio,
                           vacuum* contextus)
{
    Collectio c;

    c.functio    = functio;
    c.contextus  = contextus;
    c.numerus    = ZEPHYRUM;
    _textus(&c, "persona", a->persona, b->persona);
    _textus(&c, "titulus", a->titulus, b->titulus);
    _peculium(&c, &a->peculium, &b->peculium);
    _artes(&c, &a->artes, &b->artes);
    _locus(&c, "locus", &a->locus, &b->locus);
    _locus(&c, "locus_insulae", &a->locus_insulae, &b->locus_insulae);
    _numerus(&c, "tempus.notus", (s64)a->tempus.notus,
        (s64)b->tempus.notus);
    _numerus(&c, "tempus.minuta", (s64)a->tempus.minuta,
        (s64)b->tempus.minuta);
    _numerus(&c, "tempus.anni", (s64)a->tempus.anni,
        (s64)b->tempus.anni);
    _numerus(&c, "tempus.dies", (s64)a->tempus.dies,
        (s64)b->tempus.dies);
    _eruditio(&c, &a->eruditio, &b->eruditio);
    _stelae(&c, &a->stelae, &b->stelae);
    _charta(&c, "charta", &a->charta, &b->charta);
    _charta(&c, "charta_insulae", &a->charta_insulae,
        &b->charta_insulae);
    si (   c.numerus                   == ZEPHYRUM
        && memcmp(a, b, magnitudo(*a)) != ZEPHYRUM)
    {
        _textus(&c, "aliud", "", "differt (campus hic ignotus)");
    }
    redde c.numerus;
}
