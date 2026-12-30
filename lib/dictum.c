/* dictum.c - vide dictum.h */

#include "dictum.h"
#include "runae_linea.h"
#include "utf8.h"
#include <string.h>

#define P  ((s32)ATRAMENTUM_PIXELUM)

/* res una lineae: graphema simplex aut verbum notatum totum */
nomen structura {
       i32 initium;          /* in textu nudo */
       i32 finis;
       s32 latitudo;
       s32 glossa;           /* latitudo glossae, notae an non */
       b32 spatium;
       b32 numerus;          /* cifra */
       b32 interpunctum;     /* post quod spiritus trahitur */
       s32 locus;            /* index verbi notati; -I simplex */
    chorda lectio;           /* sine kana communibus */
       i32 ante;             /* octeti scripturae ante lectionem */
       i32 sub;              /* octeti scripturae sub lectione */
} Res;

nomen structura {
                   Dictum* d;
                  Piscina* piscina;
    constans DictumVerbum* verba;
                      i32  verborum;
                      Res* res;
                      i32  rerum;
                       i8* rupturae;
                      s32  basis;      /* a summo lineae */
                      s32  gradus;     /* inter lineas basis */
} Opus;

interior constans Fusura*
_fons (
    constans DictumForma* forma,
                     i32  genus)
{
    redde genus == DICTUM_GLOSSA ? forma->fons_glossae : forma->fons;
}

interior i32
_mensura (
    constans DictumForma* forma,
                     i32  genus)
{
    redde (genus == DICTUM_SCRIPTURA ? forma->pixela
        : genus == DICTUM_LECTIO ? forma->pixela_lectionis
        : forma->pixela_glossae) * ATRAMENTUM_PIXELUM;
}

interior s32
_scalare (
    s64 unitates,
    i32 mensura,
    i32 per_quadratum)
{
    /* progressus numquam negativi */
    si (unitates < ZEPHYRUM)
    {
        unitates = ZEPHYRUM;
    }
    redde (s32)((unitates * mensura + per_quadratum / II)
        / per_quadratum);
}

interior s32
_latitudo (
    constans DictumForma* forma,
                     i32  genus,
                  chorda  textus)
{
    constans Fusura* f     = _fons(forma, genus);
        constans i8* q     = textus.datum;
        constans i8* finis = textus.datum + textus.mensura;
                s64  summa = ZEPHYRUM;

    dum (q < finis)
    {
        summa += fusura_progressus(f, fusura_glypha(f,
            utf8_decodere(&q, finis)));
    }
    redde _scalare(summa, _mensura(forma, genus), f->unitates);
}

interior chorda
_pars (
    chorda c,
       i32 initium,
       i32 finis)
{
    chorda p = c;

    p.datum   += initium;
    p.mensura  = finis - initium;
    redde p;
}


/* ==================================================
 * Notae in res
 * ================================================== */

/* octeti communes in fine, ad limites runarum */
interior i32
_finis_communis (
    chorda a,
    chorda b)
{
    i32 n      = ZEPHYRUM;
    i32 bonum  = ZEPHYRUM;

    dum (   n < a.mensura && n < b.mensura
         && a.datum[a.mensura - I - n] == b.datum[b.mensura - I - n])
    {
        n++;
        si (!utf8_est_continuatio(a.datum[a.mensura - n]))
        {
            bonum = n;
        }
    }
    redde bonum;
}

interior i32
_initium_commune (
    chorda a,
    chorda b)
{
    i32 n = ZEPHYRUM;

    dum (n < a.mensura && n < b.mensura && a.datum[n] == b.datum[n])
    {
        n++;
    }
    dum (n > ZEPHYRUM && n < a.mensura
        && utf8_est_continuatio(a.datum[n]))
    {
        n--;
    }
    redde n;
}

interior s32
_verbum_quaerere (
    constans Opus* o,
           chorda  id)
{
    i32 k;

    per (k = ZEPHYRUM; k < o->verborum; k++)
    {
        si (chorda_aequalis(o->verba[k].id, id))
        {
            redde (s32)k;
        }
    }
    redde -I;
}

interior vacuum
_nudum_addere (
      Opus* o,
    chorda  c)
{
    memcpy(o->d->nudus.datum + o->d->nudus.mensura, c.datum,
        (memoriae_index)c.mensura);
    o->d->nudus.mensura += c.mensura;
}

/* id|scriptura|lectio */
interior vacuum
_verbum_addere (
      Opus* o,
    chorda  nota)
{
      Dictum* d = o->d;
         Res* r = &o->res[o->rerum];
 DictumLocus* l = &d->loci[d->locorum];
      chorda  campi[III];
         i32  campus  = ZEPHYRUM;
         i32  initium = ZEPHYRUM;
         i32  k;
         s32  sub;
         s32  supra;

    memset(campi, ZEPHYRUM, magnitudo(campi));
    per (k = ZEPHYRUM; k <= nota.mensura; k++)
    {
        si (k == nota.mensura || nota.datum[k] == '|')
        {
            si (campus < III)
            {
                campi[campus] = _pars(nota, initium, k);
            }
            campus++;
            initium = k + I;
        }
    }
    si (campus < II)
    {
        campi[I] = campi[ZEPHYRUM];     /* [verbum]: id = scriptura */
    }
    memset(r, ZEPHYRUM, magnitudo(*r));
    r->initium  = d->nudus.mensura;
    r->locus    = (s32)d->locorum;
    _nudum_addere(o, campi[I]);
    r->finis    = d->nudus.mensura;
    r->sub      = campi[I].mensura;
    si (campi[II].mensura > ZEPHYRUM)
    {
        i32 post = _finis_communis(campi[I], campi[II]);

        campi[I].mensura  -= post;
        campi[II].mensura -= post;
        r->ante    = _initium_commune(campi[I], campi[II]);
        r->sub     = campi[I].mensura - r->ante;
        r->lectio  = _pars(campi[II], r->ante, campi[II].mensura);
    }
    l->id      = campi[ZEPHYRUM];
    l->verbum  = _verbum_quaerere(o, l->id);
    si (l->verbum >= ZEPHYRUM)
    {
        l->inventum  = o->verba[l->verbum].inventum;
        r->glossa    = _latitudo(&d->forma, DICTUM_GLOSSA,
            o->verba[l->verbum].sensus);
    }
    d->totum_notum = d->totum_notum
        && (l->inventum || l->id.mensura == ZEPHYRUM);
    d->locorum++;
    o->rerum++;
    sub          = _latitudo(&d->forma, DICTUM_SCRIPTURA,
        _pars(d->nudus, r->initium + r->ante, r->initium + r->ante
            + r->sub));
    supra        = _latitudo(&d->forma, DICTUM_LECTIO, r->lectio);
    r->latitudo  = _latitudo(&d->forma, DICTUM_SCRIPTURA,
        _pars(d->nudus, r->initium, r->finis));
    r->latitudo += supra > sub ? supra - sub : ZEPHYRUM;
}

interior vacuum
_simplicia_addere (
      Opus* o,
    chorda  c)
{
    constans i8* q     = c.datum;
    constans i8* finis = c.datum + c.mensura;

    dum (q < finis)
    {
        constans i8* prius = q;
                Res* r     = &o->res[o->rerum];
                s32  runa  = utf8_decodere(&q, finis);
             chorda  pars  = _pars(c, (i32)(prius - c.datum),
                 (i32)(q - c.datum));

        memset(r, ZEPHYRUM, magnitudo(*r));
        r->initium   = o->d->nudus.mensura;
        r->locus     = -I;
        _nudum_addere(o, pars);
        r->finis     = o->d->nudus.mensura;
        r->spatium   = runa == ' ' || runa == '\n' || runa == 0x3000;
        r->numerus   = runa >= '0' && runa <= '9';
        r->interpunctum = r->spatium || runa == 0x3001
            || runa == 0x3002 || runa == 0xFF01 || runa == 0xFF1F;
        r->latitudo  = runa == '\n' ? ZEPHYRUM
            : _latitudo(&o->d->forma, DICTUM_SCRIPTURA, pars);
        o->rerum++;
    }
}

interior b32
_notas_legere (
      Opus* o,
    chorda  textus)
{
    i32 k = ZEPHYRUM;

    dum (k < textus.mensura)
    {
        i32 j = k;

        si (textus.datum[k] == '[')
        {
            dum (j < textus.mensura && textus.datum[j] != ']')
            {
                j++;
            }
            si (j == textus.mensura)
            {
                redde FALSUM;
            }
            _verbum_addere(o, _pars(textus, k + I, j));
            k = j + I;
            perge;
        }
        dum (j < textus.mensura && textus.datum[j] != '[')
        {
            j++;
        }
        _simplicia_addere(o, _pars(textus, k, j));
        k = j;
    }
    redde VERUM;
}


/* ==================================================
 * Res in lineas
 * ================================================== */

interior vacuum
_glyphas_ponere (
      Opus* o,
       i32  genus,
    chorda  textus,
       s32  x,
       s32  y,
       i32  finis)      /* ZEPHYRUM: quaeque post octetos suos */
{
             Dictum* d       = o->d;
    constans Fusura* f       = _fons(&d->forma, genus);
                i32  mensura = _mensura(&d->forma, genus);
        constans i8* q       = textus.datum;
        constans i8* ultimum = textus.datum + textus.mensura;
                s64  summa   = ZEPHYRUM;
                b32  verte   = d->forma.sinistrorsum
        && genus != DICTUM_GLOSSA;
                s32  tota    = verte ? _latitudo(&d->forma, genus,
                    textus) : ZEPHYRUM;

    dum (q < ultimum)
    {
        DictumGlypha* g = &d->glyphae[d->glypharum];

        g->genus   = genus;
        g->glypha  = fusura_glypha(f, utf8_decodere(&q, ultimum));
        g->y       = y;
        g->finis   = finis > ZEPHYRUM ? finis
            : (i32)(q - d->nudus.datum);
        g->x       = x + _scalare(summa, mensura, f->unitates);
        summa     += fusura_progressus(f, g->glypha);
        si (verte)
        {
            g->x = x + tota - _scalare(summa, mensura, f->unitates);
        }
        d->glypharum++;
    }
}

/* STATUS LINEAE dum res adduntur. Glossa verbo latior super vicina
 * sine glossa pendere potest; duae glossae se non tangunt: verbum
 * posterius dextrorsum cedit. In initio lineae glossa, non verbum,
 * cedit. Glossa ignota eundem locum tenet, ne linea moveatur. */
nomen structura {
    s32 x;               /* finis textus */
    s32 glossa;          /* finis glossae ultimae; -I nulla */
} Status;

interior vacuum
_rem_addere (
    constans Opus* o,
     constans Res* r,
           Status* status,
              s32* x,
              s32* glossa)
{
    s32 spatium = (s32)o->d->forma.pixela_glossae * P / II;
    s32 minimum = status->glossa < ZEPHYRUM ? ZEPHYRUM
        : status->glossa + spatium;

    *x       = status->x;
    *glossa  = ZEPHYRUM;
    si (r->glossa > ZEPHYRUM)
    {
        *glossa = *x + (r->latitudo - r->glossa) / II;
        si (*glossa < minimum)
        {
            *x      += status->glossa < ZEPHYRUM ? ZEPHYRUM
                : minimum - *glossa;
            *glossa  = minimum;
        }
        status->glossa = *glossa + r->glossa;
    }
    status->x = *x + r->latitudo;
}

interior s32
_extensio (
    constans Status* status)
{
    redde status->glossa > status->x ? status->glossa : status->x;
}

/* res una in positione x (LXIV partes), linea basis y */
interior vacuum
_rem_ponere (
            Opus* o,
    constans Res* r,
             s32  x,
             s32  glossa,
             s32  y,
             i32  linea)
{
          Dictum* d       = o->d;
          chorda  tota    = _pars(d->nudus, r->initium, r->finis);
          chorda  partes[III];
     DictumLocus* l;
             s32  latitudines[III];
             s32  supra;
             s32  scriptura;
             i32  k;

    si (r->locus < ZEPHYRUM)
    {
        si (!r->spatium)
        {
            _glyphas_ponere(o, DICTUM_SCRIPTURA, tota, x, y, ZEPHYRUM);
        }
        redde;
    }
    l           = &d->loci[r->locus];
    partes[ZEPHYRUM]  = _pars(tota, ZEPHYRUM, r->ante);
    partes[I]         = _pars(tota, r->ante, r->ante + r->sub);
    partes[II]        = _pars(tota, r->ante + r->sub, tota.mensura);
    supra             = _latitudo(&d->forma, DICTUM_LECTIO, r->lectio);
    scriptura         = ZEPHYRUM;
    per (k = ZEPHYRUM; k < III; k++)
    {
        latitudines[k] = _latitudo(&d->forma, DICTUM_SCRIPTURA,
            partes[k]);
        si (k == I && supra > latitudines[k])
        {
            latitudines[k] = supra;
        }
        scriptura += latitudines[k];
    }
    l->linea     = linea;
    l->x         = (x + (r->latitudo - scriptura) / II) / P;
    l->y         = y - o->basis;
    l->latitudo  = (i32)((scriptura + P - I) / P);
    l->altitudo  = (i32)o->basis + d->forma.pixela / V;
    si (l->inventum)
    {
        chorda sensus = o->verba[l->verbum].sensus;

        _glyphas_ponere(o, DICTUM_GLOSSA, sensus, glossa,
            y + (s32)(d->forma.pixela / V + d->forma.pixela_glossae),
            r->finis);
    }
    x += (r->latitudo - scriptura) / II;
    per (k = ZEPHYRUM; k < III; k++)
    {
        /* sinistrorsum: pars prima dextra stat */
        i32 j = d->forma.sinistrorsum ? II - k : k;

        _glyphas_ponere(o, DICTUM_SCRIPTURA, partes[j], x
            + (latitudines[j] - _latitudo(&d->forma, DICTUM_SCRIPTURA,
                partes[j])) / II, y, ZEPHYRUM);
        si (j == I)
        {
            _glyphas_ponere(o, DICTUM_LECTIO, r->lectio, x
                + (latitudines[j] - supra) / II,
                y - (s32)(d->forma.pixela * XXIII / XXV),
                r->finis);
        }
        x += latitudines[j];
    }
}

/* res [prima, finis) in linea una */
interior vacuum
_lineam_ponere (
    Opus* o,
     i32  prima,
     i32  finis)
{
    Dictum* d    = o->d;
       s32  tota = (s32)d->forma.latitudo * P;
       s32  y    = o->basis + (s32)d->linearum * o->gradus;
    Status  status;
       i32  k;

    status.x       = ZEPHYRUM;
    status.glossa  = -I;
    /* spatia in fine lineae nihil valent */
    dum (finis > prima && o->res[finis - I].spatium)
    {
        finis--;
    }
    per (k = prima; k < finis; k++)
    {
        constans Res* r = &o->res[k];
                 s32  x;
                 s32  glossa;

        _rem_addere(o, r, &status, &x, &glossa);
        si (d->forma.sinistrorsum)
        {
            x       = tota - x - r->latitudo;
            glossa  = tota - glossa - r->glossa;
        }
        _rem_ponere(o, r, x, glossa, y, d->linearum);
    }
    k            = (i32)((_extensio(&status) + P - I) / P);
    d->latitudo  = k > d->latitudo ? k : d->latitudo;
    d->linearum++;
}

/* Finis locutionis: post interpunctum, ante verbum notatum, ante
 * numerum. Particulae et terminationes verbo priori haerent, numerale
 * et quod sequitur cohaerent. */
interior b32
_locutio_finitur (
    constans Opus* o,
              i32  k)
{
    constans Res* prior = &o->res[k - I];
    constans Res* r     = &o->res[k];

    redde prior->interpunctum || (!prior->numerus
        && (r->locus >= ZEPHYRUM || r->numerus));
}

interior vacuum
_lineas_facere (
    Opus* o)
{
       s32 maxima  = (s32)o->d->forma.latitudo * P;
       i32 prima   = ZEPHYRUM;
       i32 licita  = ZEPHYRUM;    /* rupturae ultimae post primam */
       i32 bona    = ZEPHYRUM;
       i32 k       = ZEPHYRUM;
    Status status;

    status.x       = ZEPHYRUM;
    status.glossa  = -I;
    dum (k < o->rerum)
    {
        constans Res* r       = &o->res[k];
                 i32  ruptura = (i32)o->rupturae[r->initium];
                 b32  rumpe   = FALSUM;
                 s32  x;
                 s32  glossa;

        si (k > prima)
        {
            rumpe = ruptura == RUNAE_LINEA_DEBET;
            si (ruptura != RUNAE_LINEA_NON)
            {
                licita  = k;
                bona    = rumpe || _locutio_finitur(o, k) ? k : bona;
            }
        }
        si (!rumpe)
        {
            _rem_addere(o, r, &status, &x, &glossa);
            rumpe = !r->spatium && k > prima
                && _extensio(&status) > maxima;
        }
        si (rumpe)
        {
            /* nulla ruptura licita: ante hanc rem, vi */
            k = bona > prima ? bona : licita > prima ? licita : k;
            _lineam_ponere(o, prima, k);
            prima          = k;
            licita         = k;
            bona           = k;
            status.x       = ZEPHYRUM;
            status.glossa  = -I;
            perge;
        }
        k++;
    }
    si (prima < o->rerum)
    {
        _lineam_ponere(o, prima, o->rerum);
    }
}

b32
dictum_componere (
                   Dictum* d,
                   chorda  textus,
    constans DictumVerbum* verba,
                      i32  verborum,
     constans DictumForma* forma,
                  Piscina* piscina)
{
              Opus o;
    memoriae_index capax = (memoriae_index)textus.mensura + I;
    memoriae_index glyphae = capax;
               i32 k;

    memset(d, ZEPHYRUM, magnitudo(*d));
    memset(&o, ZEPHYRUM, magnitudo(o));
    d->forma        = *forma;
    d->totum_notum  = VERUM;
    d->nudus.datum  = (i8*)piscina_allocare(piscina, capax);
    d->loci         = (DictumLocus*)piscina_allocare(piscina,
        capax * magnitudo(DictumLocus));
    o.d             = d;
    o.piscina       = piscina;
    o.verba         = verba;
    o.verborum      = verborum;
    o.res           = (Res*)piscina_allocare(piscina,
        capax * magnitudo(Res));
    o.rupturae      = (i8*)piscina_allocare(piscina, capax);
    o.basis         = (s32)(forma->pixela_lectionis * VI / V
        + forma->pixela * XXII / XXV);
    o.gradus        = o.basis + (s32)(forma->pixela / V
        + forma->pixela_glossae * VII / V);
    memset(d->loci, ZEPHYRUM, capax * magnitudo(DictumLocus));
    si (!_notas_legere(&o, textus))
    {
        redde FALSUM;
    }
    /* glossae in textu non sunt: seorsum numerantur */
    per (k = ZEPHYRUM; k < d->locorum; k++)
    {
        glyphae += d->loci[k].inventum
            ? (memoriae_index)verba[d->loci[k].verbum].sensus.mensura
            : ZEPHYRUM;
    }
    d->glyphae = (DictumGlypha*)piscina_allocare(piscina,
        glyphae * magnitudo(DictumGlypha));
    runae_linea_rupturae(d->nudus.datum, d->nudus.mensura,
        RUNAE_LINEA_STRICTA, o.rupturae);
    _lineas_facere(&o);
    d->altitudo = d->linearum * (i32)o.gradus;
    redde VERUM;
}

vacuum
dictum_pingere (
    constans Dictum* d,
        Glyphotheca* g,
                 i8* pixela,
                i32  latitudo,
                i32  altitudo,
                s32  x,
                s32  y,
       constans i32* colores,
                i32  usque)
{
    i32 k;

    per (k = ZEPHYRUM; k < d->glypharum; k++)
    {
        constans DictumGlypha* q = &d->glyphae[k];
          constans Atramentum* a;
                          s32  px;

        si (q->finis > usque)
        {
            perge;
        }
        a = glyphotheca_petere(g, _fons(&d->forma, q->genus), q->glypha,
            _mensura(&d->forma, q->genus), q->x, &px);
        si (a)
        {
            atramentum_miscere(a, pixela, latitudo, altitudo, x + px,
                y + q->y, colores[q->genus], CCLV);
        }
    }
}
