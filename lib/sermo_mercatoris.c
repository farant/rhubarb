/* sermo_mercatoris.c - vide sermo_mercatoris.h */

#include "sermo_mercatoris.h"
#include <string.h>

#define SALUTANDI     7.0f         /* unitates; accedentem salutat */
#define AUDITUR       10.0f        /* ultra tacet */
#define OBLIVISCENDI  14.0f        /* abeuntem iterum salutabit */
/* ms postquam linea tota dicta est */
#define MANET         4500
#define PERGIT        2200         /* de eadem merce */
#define SILENTIUM     6000         /* inter consilia */


/* ==================================================
 * Initium et finis
 * ================================================== */

b32
sermo_mercatoris_incipere (
       SermoMercatoris* s,
    constans character* sarcina,
               Piscina* piscina)
{
    chorda verba = sermo_plagulam_legere(sarcina, "verba.tsv",
        piscina);
    chorda dicta = sermo_plagulam_legere(sarcina, "mercator.tsv",
        piscina);
    chorda fons = sermo_plagulam_legere(sarcina, "iaponica.otf",
        piscina);
       i32 mala;

    memset(s, ZEPHYRUM, magnitudo(*s));
    s->linea = SERMO_NULLA;
    si (   !verba.datum || !dicta.datum || !fons.datum
        || !dicta_tabulam_legere(&s->dicta, verba, dicta, &mala,
            piscina)
        || s->dicta.linearum != SERMO_LINEAE
        || !sermo_bullam_incipere(&s->bulla, fons, piscina))
    {
        redde FALSUM;
    }
    s->bulla.loquela.kana  = &s->kana;
    s->valet               = VERUM;
    redde VERUM;
}

b32
sermo_machinam_ligare (
    SermoMercatoris* s,
            Pictrix* pictrix)
{
    redde s->valet && sermo_bullam_ligare(&s->bulla, pictrix);
}

b32
sermo_machinam_restituere (
    SermoMercatoris* s)
{
    redde !s->valet || sermo_bullam_restituere(&s->bulla);
}

vacuum
sermo_mercatoris_claudere (
    SermoMercatoris* s)
{
    si (!s->valet)
    {
        redde;
    }
    sermo_bullam_claudere(&s->bulla);
    memset(s, ZEPHYRUM, magnitudo(*s));
    s->linea = SERMO_NULLA;
}

vacuum
sermo_eruditionem_ponere (
      SermoMercatoris* s,
    constans Eruditio* eruditio)
{
    i32 k;

    si (   !s->valet
        || memcmp(eruditio, &s->eruditio, magnitudo(*eruditio))
            == ZEPHYRUM)
    {
        redde;
    }
    s->eruditio  = *eruditio;
    s->kana      = eruditio_kana(eruditio);
    per (k = ZEPHYRUM; k < s->dicta.verborum; k++)
    {
        s->dicta.verba[k].inventum = eruditio_verbum_notum(eruditio,
            LINGUA_IAPONICA, s->dicta.verba[k].id);
    }
    s->bulla.componenda = s->bulla.patet;
}


/* ==================================================
 * Quid dicat
 * ================================================== */

interior vacuum
_dicere (
    SermoMercatoris* s,
         SermoLinea  linea)
{
    si (   linea == s->linea && (linea != SERMO_PRETIUM
        || s->status.pretium == s->pretium))
    {
        redde;
    }
    s->linea    = linea;
    s->pretium  = s->status.pretium;
    s->tempus   = ZEPHYRUM;
    si (linea == SERMO_NULLA)
    {
        sermo_bullam_solvere(&s->bulla);
        redde;
    }
    sermo_bullam_dicere(&s->bulla, s->dicta.lineae[linea].textus,
        s->pretium);
}

interior SermoLinea
_de_merce (
    constans SermoMercatoris* s)
{
    constans SermoStatus* q       = &s->status;
                     b32  pauper  = q->nummi < q->pretium;

    /* calcei laudantur, deinde pretium, deinde pauperi consilium */
    commutatio (s->linea)
    {
        casus SERMO_CALCEI:
            redde s->tempus < PERGIT ? SERMO_CALCEI : SERMO_PRETIUM;
        casus SERMO_PRETIUM:
            redde pauper && s->tempus >= PERGIT ? SERMO_PAUPER
                : SERMO_PRETIUM;
        casus SERMO_PAUPER:
            redde pauper ? SERMO_PAUPER : SERMO_PRETIUM;
        casus SERMO_AVE:
        casus SERMO_CORVI:
        casus SERMO_PLUVIA:
        casus SERMO_GRATIAS:
        casus SERMO_FORAMEN:
        casus SERMO_TENEBRAE:
        casus SERMO_GIGAS:
        casus SERMO_NULLA:
        ordinarius:
            redde q->merx == PECULIUM_CALCEI ? SERMO_CALCEI
                : SERMO_PRETIUM;
    }
}

interior b32
_de_merce_dicit (
    constans SermoMercatoris* s)
{
    redde s->linea == SERMO_PRETIUM || s->linea == SERMO_PAUPER
        || s->linea == SERMO_CALCEI;
}

/* foris: pluviae consilium semel, deinde corvi; alternant dum pluit.
 * In hypogeo de loco ipso, ordine */
interior SermoLinea
_consilium (
    SermoMercatoris* s)
{
    hic_manens constans SermoLinea INTUS[] = { SERMO_TENEBRAE,
        SERMO_FORAMEN, SERMO_GIGAS };
    b32 pluviae  = s->status.pluit && s->consilia % II == ZEPHYRUM;
    i32 k        = s->consilia++;

    si (s->status.in_hypogeo)
    {
        redde INTUS[k % III];
    }
    redde pluviae ? SERMO_PLUVIA : SERMO_CORVI;
}

vacuum
sermo_mercatoris_gradui (
          SermoMercatoris* s,
     constans SermoStatus* status,
                      i32  ms)
{
    b32 idem      = status->locus == s->status.locus;
    b32 vendidit  = idem && status->venditae > s->status.venditae;
    b32 mutata   = !idem || status->ad_mercem != s->status.ad_mercem
        || (status->ad_mercem && status->merx != s->status.merx);

    si (!s->valet)
    {
        redde;
    }
    s->status = *status;
    si (status->locus != ZEPHYRUM)
    {
        s->caput = status->caput;      /* pallescens loco suo manet */
    }
    sermo_bullam_gradui(&s->bulla, ms);
    si (s->linea == SERMO_NULLA || sermo_bulla_finita(&s->bulla))
    {
        s->tempus += ms;
    }
    si (   !idem || status->locus == ZEPHYRUM
        || status->distantia > OBLIVISCENDI)
    {
        s->salutatum = FALSUM;
    }
    si (status->locus == ZEPHYRUM || status->distantia > AUDITUR)
    {
        _dicere(s, SERMO_NULLA);
        redde;
    }
    si (vendidit)
    {
        _dicere(s, SERMO_GRATIAS);
        redde;
    }
    si (s->linea == SERMO_GRATIAS && s->tempus < MANET && !mutata)
    {
        redde;
    }
    si (status->ad_mercem)
    {
        s->salutatum = VERUM;
        si (mutata)
        {
            _dicere(s, SERMO_NULLA);
        }
        _dicere(s, _de_merce(s));
        redde;
    }
    si (_de_merce_dicit(s))
    {
        _dicere(s, SERMO_NULLA);       /* a merce abiit */
        redde;
    }
    si (s->linea != SERMO_NULLA)
    {
        si (s->tempus >= MANET)
        {
            _dicere(s, SERMO_NULLA);
        }
        redde;
    }
    si (!s->salutatum && status->distantia < SALUTANDI)
    {
        s->salutatum = VERUM;
        _dicere(s, SERMO_AVE);
    }
    alioquin si (s->salutatum && s->tempus >= SILENTIUM)
    {
        _dicere(s, _consilium(s));
    }
}


/* ==================================================
 * Pictura
 * ================================================== */

vacuum
sermo_mercatoris_pingere (
          SermoMercatoris* s,
    constans StatuaOculus* oculus,
                      i32  x,
                      i32  y,
                      i32  latitudo,
                      i32  altitudo,
               SermoAreae* areae)
{
    si (   s->valet && !sermo_bullam_pingere(&s->bulla, s->dicta.verba,
        s->dicta.verborum, oculus, s->caput, x, y, latitudo, altitudo,
        areae))
    {
        s->linea = SERMO_NULLA;
    }
}
