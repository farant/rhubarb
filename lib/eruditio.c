/* eruditio.c - vide eruditio.h */

#include "eruditio.h"
#include <stdio.h>
#include <string.h>

vacuum
eruditio_incipere (
    Eruditio* e)
{
    memset(e, ZEPHYRUM, magnitudo(*e));
}

b32
eruditio_signum_notum (
    constans Eruditio* e,
               Lingua  lingua,
                  i32  signum)
{
    constans EruditioLinguae* l = &e->linguae[lingua];

    redde signum < ERUDITIO_SIGNA && memchr(l->ordo, (integer)signum,
        l->signorum) != NIHIL;
}

b32
eruditio_signum_discere (
    Eruditio* e,
      Lingua  lingua,
         i32  signum)
{
    EruditioLinguae* l = &e->linguae[lingua];

    si (   signum >= ERUDITIO_SIGNA
        || eruditio_signum_notum(e, lingua, signum))
    {
        redde FALSUM;
    }
    l->ordo[l->signorum++] = (i8)signum;
    redde VERUM;
}

i32
eruditio_signa_numerare (
    constans Eruditio* e,
               Lingua  lingua)
{
    redde e->linguae[lingua].signorum;
}

i32
eruditio_signum_ordine (
    constans Eruditio* e,
               Lingua  lingua,
                  i32  k)
{
    redde k < e->linguae[lingua].signorum
        ? (i32)e->linguae[lingua].ordo[k] : ERUDITIO_NULLUM;
}

b32
eruditio_signum_exercere (
    Eruditio* e,
      Lingua  lingua,
         i32  signum)
{
    i8* n;

    si (!eruditio_signum_notum(e, lingua, signum))
    {
        redde FALSUM;
    }
    n = &e->linguae[lingua].exercitia[signum];
    si (*n < ERUDITIO_EXERCITIA_MAXIMA)
    {
        (*n)++;
    }
    redde VERUM;
}

i32
eruditio_signi_exercitia (
    constans Eruditio* e,
               Lingua  lingua,
                  i32  signum)
{
    redde signum < ERUDITIO_SIGNA
        ? (i32)e->linguae[lingua].exercitia[signum] : ZEPHYRUM;
}


/* ==================================================
 * Verba
 * ================================================== */

interior b32
_id_bonum (
    chorda id)
{
    i32 k;

    per (k = ZEPHYRUM; k < id.mensura; k++)
    {
        character c = (character)id.datum[k];

        si (   !(c >= 'a' && c <= 'z') && !(c >= '0' && c <= '9')
            && c != '-' && c != '_')
        {
            redde FALSUM;
        }
    }
    redde id.mensura > ZEPHYRUM && id.mensura <= ERUDITIO_ID;
}

/* ordo octetorum; brevius prius */
interior integer
_conferre (
    constans character* a,
                   i32  a_mensura,
    constans character* b,
                   i32  b_mensura)
{
        i32 minor  = a_mensura < b_mensura ? a_mensura : b_mensura;
    integer d      = memcmp(a, b, minor);

    redde d != ZEPHYRUM ? d : a_mensura < b_mensura ? -1
        : a_mensura > b_mensura ? 1 : ZEPHYRUM;
}

/* VERUM: adest; aliter *locus est ubi inserendum sit */
interior b32
_quaerere (
    constans character* verba,
                chorda  id,
                   i32* locus)
{
    constans character* q = verba;

    dum (*q)
    {
            i32 mensura = (i32)strcspn(q, ",");
        integer d       = _conferre(q, mensura,
            (constans character*)id.datum, id.mensura);

        si (d >= ZEPHYRUM)
        {
            *locus = (i32)(q - verba);
            redde d == ZEPHYRUM;
        }
        q += mensura;
        q += *q == ',' ? I : ZEPHYRUM;
    }
    *locus = (i32)(q - verba);
    redde FALSUM;
}

b32
eruditio_verbum_notum (
    constans Eruditio* e,
               Lingua  lingua,
               chorda  id)
{
    i32 locus;

    redde _quaerere(e->linguae[lingua].verba, id, &locus);
}

b32
eruditio_verbum_discere (
    Eruditio* e,
      Lingua  lingua,
      chorda  id)
{
    character* verba      = e->linguae[lingua].verba;
          i32  longitudo  = (i32)strlen(verba);
          i32  locus;

    si (   !_id_bonum(id) || _quaerere(verba, id, &locus)
        || longitudo + id.mensura + II > ERUDITIO_VERBA)
    {
        redde FALSUM;
    }
    si (locus == longitudo)
    {
        si (longitudo > ZEPHYRUM)
        {
            verba[locus++] = ',';
        }
        memcpy(verba + locus, id.datum, id.mensura);
        redde VERUM;
    }
    memmove(verba + locus + id.mensura + I, verba + locus,
        longitudo - locus);
    memcpy(verba + locus, id.datum, id.mensura);
    verba[locus + id.mensura] = ',';
    redde VERUM;
}

i32
eruditio_verba_numerare (
    constans Eruditio* e,
               Lingua  lingua)
{
    constans character* q = e->linguae[lingua].verba;
                   i32  n = *q ? I : ZEPHYRUM;

    per (; *q; q++)
    {
        n += *q == ',' ? I : ZEPHYRUM;
    }
    redde n;
}

vacuum
eruditio_verba_legere (
    Eruditio* e,
      Lingua  lingua,
      chorda  textus)
{
    i32 k = ZEPHYRUM;

    memset(e->linguae[lingua].verba, ZEPHYRUM, ERUDITIO_VERBA);
    dum (k < textus.mensura)
    {
        chorda id;

        id.datum    = textus.datum + k;
        id.mensura  = ZEPHYRUM;
        dum (k < textus.mensura && textus.datum[k] != ',')
        {
            id.mensura++;
            k++;
        }
        k++;
        (vacuum)eruditio_verbum_discere(e, lingua, id);
    }
}


/* ==================================================
 * Omnia
 * ================================================== */

vacuum
eruditio_unire (
             Eruditio* e,
    constans Eruditio* alia)
{
    i32 lingua;
    i32 k;

    per (lingua = ZEPHYRUM; lingua < (i32)LINGUAE; lingua++)
    {
        constans character* q = alia->linguae[lingua].verba;

        per (k = ZEPHYRUM; k < alia->linguae[lingua].signorum; k++)
        {
            i32  signum  = (i32)alia->linguae[lingua].ordo[k];
             i8* n       = &e->linguae[lingua].exercitia[signum];
             i8  m       = alia->linguae[lingua].exercitia[signum];

            (vacuum)eruditio_signum_discere(e, (Lingua)lingua, signum);
            *n = m > *n ? m : *n;
        }
        dum (*q)
        {
            chorda id;

            id.datum    = (i8*)(memoriae_index)q;
            id.mensura  = (i32)strcspn(q, ",");
            (vacuum)eruditio_verbum_discere(e, (Lingua)lingua, id);
            q += id.mensura;
            q += *q == ',' ? I : ZEPHYRUM;
        }
    }
}

KanaScita
eruditio_kana (
    constans Eruditio* e)
{
    KanaScita s;
          i32 k;

    memset(&s, ZEPHYRUM, magnitudo(s));
    per (k = ZEPHYRUM; k < KANA_SIGNA; k++)
    {
        si (eruditio_signum_notum(e, LINGUA_IAPONICA, k))
        {
            kana_discere(&s, k);
        }
    }
    redde s;
}

vacuum
eruditio_signa_scribere (
    constans Eruditio* e,
               Lingua  lingua,
            character  textus[ERUDITIO_LITTERAE])
{
    constans EruditioLinguae* l = &e->linguae[lingua];
                         i32  n = ZEPHYRUM;
                         i32  k;

    textus[ZEPHYRUM] = '\0';
    per (k = ZEPHYRUM; k < l->signorum; k++)
    {
        n += (i32)sprintf(textus + n, "%s%u", k > ZEPHYRUM ? "," : "",
            (insignatus integer)l->ordo[k]);
        si (l->exercitia[l->ordo[k]] > ZEPHYRUM)
        {
            n += (i32)sprintf(textus + n, ":%u",
                (insignatus integer)l->exercitia[l->ordo[k]]);
        }
    }
}

/* numerus ad *k; FALSUM: nulla cifra aut maior quam CCLV */
interior b32
_numerum_legere (
    chorda  textus,
       i32* k,
       i32* numerus)
{
    i32 primus = *k;

    *numerus = ZEPHYRUM;
    dum (   *k < textus.mensura && textus.datum[*k] >= (i8)'0'
         && textus.datum[*k] <= (i8)'9' && *k < primus + IV)
    {
        *numerus = *numerus * X + textus.datum[(*k)++] - (i32)'0';
    }
    redde *k > primus && *numerus < ERUDITIO_SIGNA;
}

vacuum
eruditio_signa_legere (
    Eruditio* e,
      Lingua  lingua,
      chorda  textus)
{
    EruditioLinguae* l = &e->linguae[lingua];
                i32  k = ZEPHYRUM;

    l->signorum = ZEPHYRUM;
    memset(l->ordo, ZEPHYRUM, magnitudo(l->ordo));
    memset(l->exercitia, ZEPHYRUM, magnitudo(l->exercitia));
    dum (k < textus.mensura)
    {
        i32 signum;
        i32 exercitia  = ZEPHYRUM;
        b32 bonum      = _numerum_legere(textus, &k, &signum);

        si (bonum && k < textus.mensura && textus.datum[k] == (i8)':')
        {
            k++;
            bonum = _numerum_legere(textus, &k, &exercitia);
        }
        bonum = bonum && (k == textus.mensura
            || textus.datum[k] == (i8)',');
        si (bonum && eruditio_signum_discere(e, lingua, signum))
        {
            l->exercitia[signum] = (i8)exercitia;
        }
        dum (k < textus.mensura && textus.datum[k] != (i8)',')
        {
            k++;
        }
        k++;
    }
}
