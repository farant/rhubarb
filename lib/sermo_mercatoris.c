/* sermo_mercatoris.c - vide sermo_mercatoris.h */

#include "sermo_mercatoris.h"
#include "delineare_mandata.h"
#include "filum.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define PI            3.14159265f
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

interior chorda
_plagulam_legere (
    constans character* sarcina,
    constans character* titulus,
               Piscina* piscina)
{
    character via[DXII];
       chorda nulla;

    nulla.datum    = NIHIL;
    nulla.mensura  = ZEPHYRUM;
    si (strlen(sarcina) + strlen(titulus) + II > magnitudo(via))
    {
        redde nulla;
    }
    sprintf(via, "%s/%s", sarcina, titulus);
    redde filum_existit(via) ? filum_legere_totum(via, piscina) : nulla;
}

b32
sermo_mercatoris_incipere (
       SermoMercatoris* s,
    constans character* sarcina,
               Piscina* piscina)
{
    chorda verba  = _plagulam_legere(sarcina, "verba.tsv", piscina);
    chorda dicta  = _plagulam_legere(sarcina, "mercator.tsv", piscina);
    chorda fons   = _plagulam_legere(sarcina, "iaponica.otf", piscina);
       i32 mala;

    memset(s, ZEPHYRUM, magnitudo(*s));
    s->linea = SERMO_NULLA;
    si (   !verba.datum || !dicta.datum || !fons.datum
        || !dicta_tabulam_legere(&s->dicta, verba, dicta, &mala,
            piscina)
        || s->dicta.linearum != SERMO_LINEAE
        || !loquela_initiare(&s->loquela, fons, piscina))
    {
        redde FALSUM;
    }
    s->loquela.kana  = &s->kana;
    s->tabulae       = piscina_generare_dynamicum(
        "sermo_mercatoris.tabulae", LXIV * M);
    s->officina      = piscina_generare_dynamicum(
        "sermo_mercatoris.officina", LXIV * M);
    s->valet         = VERUM;
    redde VERUM;
}

b32
sermo_machinam_ligare (
    SermoMercatoris* s,
            Pictrix* pictrix)
{
    s->machina = s->valet && lamina_initiare(&s->lamina, pictrix);
    redde s->machina;
}

vacuum
sermo_mercatoris_claudere (
    SermoMercatoris* s)
{
    si (!s->valet)
    {
        redde;
    }
    si (s->machina)
    {
        lamina_solvere(&s->lamina);
    }
    loquela_destruere(&s->loquela);
    piscina_destruere(s->tabulae);
    piscina_destruere(s->officina);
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
    s->componenda = VERUM;
}


/* ==================================================
 * Quid dicat
 * ================================================== */

/* '@' in pretium. Memoriae duae alternant: loquela textum priorem cum
 * novo confert */
interior vacuum
_textum_scribere (
    SermoMercatoris* s)
{
        chorda  fons  = s->dicta.lineae[s->linea].textus;
     character* t;
           i32  n = ZEPHYRUM;
           i32  k;

    s->textus_currens  ^= I;
    t                  = s->textus[s->textus_currens];
    per (k = ZEPHYRUM; k < fons.mensura
        && n + XVI < SERMONIS_LITTERAE; k++)
    {
        si (fons.datum[k] == '@')
        {
            n += (i32)sprintf(t + n, "%d", (integer)s->pretium);
        }
        alioquin
        {
            t[n++] = (character)fons.datum[k];
        }
    }
    t[n] = '\0';
}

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
    loquela_claudere(&s->loquela);
    si (linea != SERMO_NULLA)
    {
        _textum_scribere(s);
    }
    s->componenda = VERUM;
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

/* pluviae consilium semel, deinde corvi; alternant dum pluit */
interior SermoLinea
_consilium (
    SermoMercatoris* s)
{
    b32 pluviae = s->status.pluit && s->consilia % II == ZEPHYRUM;

    s->consilia++;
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
    loquela_gradui(&s->loquela, ms);
    si (   s->linea == SERMO_NULLA
        || (!s->componenda && loquela_finita(&s->loquela)))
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

b32
sermo_in_schirmum (
    constans StatuaOculus* oculus,
       StereometriaVector  punctum,
                      i32  latitudo,
                      i32  altitudo,
                      s32* x,
                      s32* y)
{
    StereometriaVector p = stereometria_punctum_transformare(
        statua_oculi_matrix(oculus), punctum, NIHIL);
                   f32 scala;

    si (-p.z <= oculus->prope || -p.z <= 0.01f)
    {
        redde FALSUM;
    }
    scala  = 0.5f * (f32)altitudo / ((f32)tan((f64)(oculus->campus
        * 0.5f * PI / 180.0f)) * -p.z);
    *x = (s32)floor((f64)(0.5f * (f32)latitudo + p.x * scala));
    *y = (s32)floor((f64)(0.5f * (f32)altitudo - p.y * scala));
    redde VERUM;
}

interior s32
_coercere (
    s32 v,
    s32 maximum)
{
    v = v > maximum ? maximum : v;
    redde v < ZEPHYRUM ? ZEPHYRUM : v;
}

vacuum
sermo_bullam_locare (
    s32  caput_x,
    s32  caput_y,
    s32  os_x,
    s32  os_y,
    i32  lata,
    i32  alta,
    i32  latitudo,
    i32  altitudo,
    s32* x,
    s32* y)
{
    *x = _coercere(caput_x - os_x, (s32)latitudo - (s32)lata);
    *y = _coercere(caput_y - os_y, (s32)altitudo - (s32)alta);
}

/* linea in tabulam suam componitur: litterae spatium suum circa se
 * habent, caput sub medio stat */
interior b32
_componere (
    SermoMercatoris* s,
                i32  latitudo,
                i32  altitudo)
{
    chorda textus;
       i32 em;
       i32 lata;
       i32 alta;

    textus.datum    = (i8*)s->textus[s->textus_currens];
    textus.mensura  = (i32)strlen(s->textus[s->textus_currens]);
    s->componenda   = FALSUM;
    s->latitudo     = latitudo;
    s->altitudo     = altitudo;
    si (!loquela_dicere(&s->loquela, textus, s->dicta.verba,
        s->dicta.verborum, latitudo, altitudo))
    {
        redde FALSUM;
    }
    em    = s->loquela.dictum.forma.pixela;
    lata  = s->loquela.dictum.latitudo + em * IV;
    alta  = s->loquela.dictum.altitudo + em * III;
    piscina_vacare(s->tabulae);
    s->tabula  = tabula_pixelorum_creare_nuda(s->tabulae, lata, alta);
    s->os_x    = (s32)lata / II;
    s->os_y    = (s32)alta - II;
    redde s->tabula != NIHIL;
}

interior b32
_bullam_renovare (
    SermoMercatoris* s)
{
    i32 lata;
    i32 alta;

    tabula_pixelorum_vacare(s->tabula, ZEPHYRUM);
    loquela_pingere(&s->loquela, s->tabula, s->os_x, s->os_y);
    piscina_vacare(s->officina);
    redde loquela_area(&s->loquela, &s->area_x, &s->area_y, &lata,
            &alta)
        && lamina_renovare(&s->lamina, s->tabula, s->area_x, s->area_y,
            lata, alta, s->officina);
}

b32
sermo_machinam_restituere (
    SermoMercatoris* s)
{
    si (!s->machina)
    {
        redde VERUM;
    }
    s->machina = lamina_restituere(&s->lamina);
    redde s->machina && (s->linea == SERMO_NULLA || !s->tabula
        || s->componenda || _bullam_renovare(s));
}

vacuum
sermo_mercatoris_pingere (
          SermoMercatoris* s,
    constans StatuaOculus* oculus,
                      i32  x,
                      i32  y,
                      i32  latitudo,
                      i32  altitudo)
{
    s32 caput_x;
    s32 caput_y;
    s32 b_x;
    s32 b_y;

    si (   !s->machina || s->linea == SERMO_NULLA
        || !sermo_in_schirmum(oculus, s->status.caput, latitudo,
            altitudo, &caput_x, &caput_y)
        || caput_x < ZEPHYRUM || caput_x >= (s32)latitudo
        || caput_y >= (s32)altitudo)
    {
        redde;
    }
    si (   s->componenda || s->latitudo != latitudo
        || s->altitudo != altitudo)
    {
        si (!_componere(s, latitudo, altitudo))
        {
            s->linea = SERMO_NULLA;
            redde;
        }
    }
    si (   loquela_mutata(&s->loquela, s->os_x, s->os_y)
        && !_bullam_renovare(s))
    {
        s->linea = SERMO_NULLA;
        redde;
    }
    si (   s->lamina.latitudo > latitudo
        || s->lamina.altitudo > altitudo)
    {
        redde;                         /* fenestra nimis parva */
    }
    sermo_bullam_locare(caput_x, caput_y, s->os_x - s->area_x,
        s->os_y - s->area_y, s->lamina.latitudo, s->lamina.altitudo,
        latitudo, altitudo, &b_x, &b_y);
    lamina_locare(&s->lamina, x + (i32)b_x, y + (i32)b_y);
    lamina_pingere(&s->lamina);
}


/* ==================================================
 * Sarcina linguae
 * ================================================== */

constans character*
sermo_sarcinam_invenire (
    constans character* sarcina,
    constans character* programma,
               Piscina* piscina)
{
    hic_manens constans character* constans MEDIA[]  = { "", "../" };
    memoriae_index  directorium                      = ZEPHYRUM;
    memoriae_index  mensura;
         character* via;
               i32  k;

    per (k = ZEPHYRUM; programma && programma[k]; k++)
    {
        si (programma[k] == '/' || programma[k] == '\\')
        {
            directorium = (memoriae_index)k + I;
        }
    }
    mensura  = directorium + strlen(sarcina) + XXXII;
    via      = (character*)piscina_allocare(piscina, mensura);
    si (!via)
    {
        redde NIHIL;
    }
    per (k = ZEPHYRUM; k <= II; k++)
    {
        memoriae_index finis;

        si (k > ZEPHYRUM && directorium == ZEPHYRUM)
        {
            frange;
        }
        via[ZEPHYRUM] = '\0';
        si (k > ZEPHYRUM)
        {
            memcpy(via, programma, directorium);
            strcpy(via + directorium, MEDIA[k - I]);
        }
        strcat(via, sarcina);
        finis = strlen(via);
        strcat(via, "/iaponica.otf");
        si (filum_existit(via))
        {
            via[finis] = '\0';
            redde via;
        }
    }
    redde NIHIL;
}
