/* imago_photographica_recordum.c - recordum, receptiones, exemplaria
 * derivata (imago_photographica T7, spec V.3, D6, D7, D9, D10, D13)
 *
 * FORMA STML (fixa in plano T7):
 *   <photographia friatio="hex" octeti="" forma="JPEG" latitudo=""
 *       altitudo="" profilum="Display P3" notae="0" recepta="1">
 *     <orientatio valor="6" absens="non" mala="non"/>
 *     <captio dies="2026-12-02" hora="01:33:32" millesimae="281"
 *         offset="-05:00" fons="exif"/>     (aut zona="ignota";
 *                                            fons="subsidium" si ex
 *                                            DateTime)
 *     <instrumentum fabricator="Apple" exemplar="iPhone 15 Pro Max"/>
 *     <gps praesens="ita"/>                 (NUMQUAM valores, D6)
 *     <dimensiones latitudo="" altitudo=""/> (si EXIF eas dicit)
 *     <identitas captionis="Apple|iPhone 15 Pro Max|2026:12:02
 *         01:33:32|281|-05:00"/>           (si DateTimeOriginal)
 *     <exemplar latus="1600" latitudo="1200" altitudo="1600"
 *         forma="PNG" friatio="hex"/>...
 *   </photographia>
 *   <receptio originalis="hex" mittens="" nota="">
 *     <tempus fons="mittens" millesimae="..."/>    (si notum)
 *     <tempus fons="receptio" millesimae="..."/>
 *   </receptio>
 *
 * TEXTUS LIBER (fabricator, exemplar, identitas, mittens, nota):
 * stml_attributum_addere valorem cum '"' in forma elementi attributi
 * ponit (<@exemplar=>x "q" &amp; ...</>, par. 6.3), et
 * stml_attributum_capere utramque formam legit. Duo tamen STML non
 * reddit, ergo recordum ante scriptionem NORMALIZAT (_textum_addere;
 * recensio finalis 2026-12-03): fines linearum "\r\n" et "\r" ->
 * "\n" ('\r' in textu STML repraesentari non potest), et cursus
 * spatiorum in margine qui lineam novam continet removetur (trivia in
 * forma elementi). Valor vacuus attributum ABSENS est (a="" ut NIHIL
 * internatur et nudum "true" legeretur). Spatia et tabulae in
 * margine sine linea nova, lineae interiores, octeti ceteri servantur.
 *
 * IDENTITAS (D13 emendata): fabricator|exemplar|DateTimeOriginal|
 * millesimae (III cifrae)|offset (vacuum si ignotum). Sine
 * DateTimeOriginal (absens aut ex subsidio DateTime) vacua - numquam
 * coniecta.
 */
#include "imago_photographica.h"
#include "chorda.h"
#include "internamentum.h"
#include "stml.h"
#include "friatio.h"
#include "imago_png.h"
#include <string.h>

#define CIFRAE_HEX "0123456789abcdef"


/* ==================================================
 * Scriptio: numeri, hex, effugium
 * ================================================== */

/* numerus decimalis in 'buf' (saltem 'minimae' cifrae); redde
 * longitudinem; buf XXIV octetos capit */
interior i32
_numerum_ponere (
    character* buf,
          i64  valor,
          i32  minimae)
{
    character tmp[XXIV];
          i32 n;
          i32 k;

    n = 0;
    fac
    {
        tmp[n++]  = (character)('0' + (integer)(valor % X));
        valor     /= X;
    }
    dum (valor > 0 || n < minimae);
    per (k = 0; k < n; k++)
    {
        buf[k] = tmp[n - I - k];
    }
    buf[n] = '\0';
    redde n;
}

interior vacuum
_numerum_addere (
               StmlNodus* nodus,
                 Piscina* piscina,
     InternamentumChorda* intern,
      constans character* titulus,
                     i64  valor)
{
    character buf[XXIV];

    _numerum_ponere(buf, valor, I);
    stml_attributum_addere(nodus, piscina, intern, titulus, buf);
}

/* TEXTUS LIBER in formam quam STML reddit (lex in capite): "\r\n" et
 * "\r" -> "\n" (STML '\r' repraesentare non potest); cursus spatiorum
 * (' ', '\t', '\n') in margine qui '\n' continet removetur (trivia in
 * forma elementi attributi). Recensio finalis 2026-12-03. */
interior b32
_spatium (
    i8 c)
{
    redde c == ' ' || c == '\t' || c == '\n';
}

interior chorda
_textum_normalizare (
    constans i8* datum,
            i32  n,
        Piscina* piscina)
{
    chorda  ex;
        i8* p;
       i32  k;
       i32  m        = 0;
       i32  initium  = 0;
       i32  finis;
       b32  nova    = FALSUM;

    ex.datum    = NIHIL;
    ex.mensura  = 0;
    si (datum == NIHIL || n == 0)
    {
        redde ex;
    }
    p = (i8*)piscina_allocare(piscina, (memoriae_index)n);
    per (k = 0; k < n; k++)
    {
        si (datum[k] == '\r')
        {
            p[m++] = '\n';
            si (k + I < n && datum[k + I] == '\n')
            {
                k++;
            }
        }
        alioquin
        {
            p[m++] = datum[k];
        }
    }
    dum (initium < m && _spatium(p[initium]))
    {
        nova = nova || p[initium] == '\n';
        initium++;
    }
    si (!nova)
    {
        initium = 0;
    }
    finis  = m;
    nova   = FALSUM;
    dum (finis > initium && _spatium(p[finis - I]))
    {
        nova = nova || p[finis - I] == '\n';
        finis--;
    }
    si (!nova)
    {
        finis = m;
    }
    ex.datum    = p + initium;
    ex.mensura  = finis > initium ? finis - initium : 0;
    redde ex;
}

/* textus liber normalizatus; vacuum = attributum ABSENS (STML a=""
 * ut NIHIL internat, scriptor pulcher nudum scribit, lector "true"
 * legit) */
interior vacuum
_textum_addere (
              StmlNodus* nodus,
                Piscina* piscina,
    InternamentumChorda* intern,
     constans character* titulus,
            constans i8* datum,
                    i32  n)
{
    chorda t = _textum_normalizare(datum, n, piscina);

    si (t.mensura > 0)
    {
        stml_attributum_addere_chorda(nodus, piscina, intern, titulus,
            t);
    }
}

interior vacuum
_hex_addere (
              StmlNodus* nodus,
                Piscina* piscina,
    InternamentumChorda* intern,
     constans character* titulus,
            constans i8* friatio)
{
    character buf[LXV];
          i32 k;

    per (k = 0; k < XXXII; k++)
    {
        buf[k * II]      = CIFRAE_HEX[friatio[k] >> IV];
        buf[k * II + I]  = CIFRAE_HEX[friatio[k] & 0x0F];
    }
    buf[LXIV] = '\0';
    stml_attributum_addere(nodus, piscina, intern, titulus, buf);
}

interior constans character*
_ita (
    b32 valor)
{
    redde valor ? "ita" : "non";
}

/* "+HH:MM" / "-HH:MM" in buf (VII octeti) */
interior vacuum
_offset_ponere (
    character* buf,
          s32  minuta)
{
    i32 a;

    buf[0]  = minuta < 0 ? '-' : '+';
    a       = (i32)(minuta < 0 ? -minuta : minuta);
    _numerum_ponere(buf + I, a / LX, II);
    buf[III] = ':';
    _numerum_ponere(buf + IV, a % LX, II);
}


/* ==================================================
 * Identitas captionis
 * ================================================== */

interior chorda
_identitatem_facere (
    constans ImagoExif* e,
               Piscina* piscina)
{
               chorda  ex;
            character* p;
    constans DiesHora* t;
                  i32  n;

    ex.datum    = NIHIL;
    ex.mensura  = 0;
    si (!e->captio.praesens || e->captio_ex_subsidio)
    {
        redde ex;
    }
    t = &e->captio.dies_hora;
    p = (character*)piscina_conari_allocare(piscina,
        (memoriae_index)(LXIV * II + LX));
    si (p == NIHIL)
    {
        redde ex;
    }
    n = (i32)strlen(e->fabricator);
    memcpy(p, e->fabricator, (size_t)n);
    p[n++] = '|';
    memcpy(p + n, e->exemplar, strlen(e->exemplar));
    n       += (i32)strlen(e->exemplar);
    p[n++]  = '|';
    n       += _numerum_ponere(p + n, (i64)t->dies.annus, IV);
    p[n++]  = ':';
    n       += _numerum_ponere(p + n, (i64)t->dies.mensis, II);
    p[n++]  = ':';
    n       += _numerum_ponere(p + n, (i64)t->dies.dies, II);
    p[n++]  = ' ';
    n       += _numerum_ponere(p + n, (i64)t->hora.hora, II);
    p[n++]  = ':';
    n       += _numerum_ponere(p + n, (i64)t->hora.minutum, II);
    p[n++]  = ':';
    n       += _numerum_ponere(p + n, (i64)t->hora.secundum, II);
    p[n++]  = '|';
    n       += _numerum_ponere(p + n, (i64)e->captio.millesimae, III);
    p[n++]  = '|';
    si (e->captio.zona_nota)
    {
        _offset_ponere(p + n, e->captio.offset_minuta);
        n += VI;
    }
    ex.datum    = (i8*)p;
    ex.mensura  = n;
    redde ex;
}


/* ==================================================
 * Recordum facere
 * ================================================== */

ImagoPhotographicaStatus
imago_recordum_facere (
                            constans i8* datum,
                                    i32  mensura,
                           constans i32* latera,
                                    i32  numerus,
    constans ImagoPhotographicaOptiones* optiones,
                                Piscina* piscina,
                          ImagoRecordum* recordum,
                                 chorda* exemplaria)
{
          ImagoPhotographiae  de;
    ImagoPhotographicaStatus  status;
                       Imago  ex;
                  PngFructus  png;
               ImagoExemplar* x;
                         i32  k;

    memset(recordum, 0, magnitudo(*recordum));
    si (datum != NIHIL)
    {
        sha256_friare(datum, mensura, recordum->friatio);
    }
    recordum->octeti          = mensura;
    recordum->recepta_versio  = IMAGO_PHOTOGRAPHICA_RECEPTA_VERSIO;
    si (numerus > IMAGO_PHOTOGRAPHICA_EXEMPLARIA_MAXIMA)
    {
        numerus = IMAGO_PHOTOGRAPHICA_EXEMPLARIA_MAXIMA;
    }

    si (numerus == 0)
    {
        status = imago_photographiam_inspicere(datum, mensura, optiones,
            piscina, &de);
    }
    alioquin
    {
        status = IMAGO_PHOTOGRAPHICA_BENE;
    }
    per (k = 0; k < numerus && status == IMAGO_PHOTOGRAPHICA_BENE; k++)
    {
        status = imago_photographiam_erigere(datum, mensura, latera[k],
            optiones, piscina, &ex, &de);
        si (status != IMAGO_PHOTOGRAPHICA_BENE)
        {
            frange;
        }
        png = imago_png_codificare(&ex, piscina);
        si (!png.successus)
        {
            status = IMAGO_PHOTOGRAPHICA_MEMORIA;
            frange;
        }
        x                = &recordum->exemplaria[k];
        x->latus_longum  = latera[k];
        x->latitudo      = ex.latitudo;
        x->altitudo      = ex.altitudo;
        memcpy(x->forma, "PNG", (size_t)IV);
        sha256_friare(png.datum, png.mensura, x->friatio);
        si (exemplaria != NIHIL)
        {
            exemplaria[k].datum    = png.datum;
            exemplaria[k].mensura  = png.mensura;
        }
        recordum->exemplaria_numerus = k + I;
    }

    recordum->forma     = de.forma;
    recordum->latitudo  = de.latitudo;
    recordum->altitudo  = de.altitudo;
    recordum->exif      = de.exif;
    recordum->profilum  = de.profilum;
    recordum->notae     = de.notae;
    recordum->identitas_captionis = _identitatem_facere(&de.exif,
        piscina);
    redde status;
}


/* ==================================================
 * Recordum scribere
 * ================================================== */

interior StmlNodus*
_liberum (
              StmlNodus* parens,
                Piscina* piscina,
    InternamentumChorda* intern,
     constans character* titulus)
{
    StmlNodus* n;

    n = stml_elementum_creare(piscina, intern, titulus);
    stml_liberum_addere(parens, n);
    redde n;
}

chorda
imago_recordum_scribere (
    constans ImagoRecordum* recordum,
                   Piscina* piscina)
{
    InternamentumChorda* in;
              StmlNodus* radix;
              StmlNodus* n;
     constans ImagoExif* e;
      constans DiesHora* t;
              character  buf[XXIV];
                    i32  k;
                    i32  m;

    in     = internamentum_creare(piscina);
    e      = &recordum->exif;
    radix  = stml_elementum_creare(piscina, in, "photographia");
    _hex_addere(radix, piscina, in, "friatio", recordum->friatio);
    _numerum_addere(radix, piscina, in, "octeti", recordum->octeti);
    stml_attributum_addere(radix, piscina, in, "forma",
        imago_forma_titulus(recordum->forma));
    _numerum_addere(radix, piscina, in, "latitudo", recordum->latitudo);
    _numerum_addere(radix, piscina, in, "altitudo", recordum->altitudo);
    stml_attributum_addere(radix, piscina, in, "profilum",
        imago_profilum_titulus(recordum->profilum));
    _numerum_addere(radix, piscina, in, "notae", recordum->notae);
    _numerum_addere(radix, piscina, in, "recepta",
        recordum->recepta_versio);

    n = _liberum(radix, piscina, in, "orientatio");
    _numerum_addere(n, piscina, in, "valor", e->orientatio);
    stml_attributum_addere(n, piscina, in, "absens",
        _ita(e->orientatio_absens));
    stml_attributum_addere(n, piscina, in, "mala",
        _ita(e->orientatio_mala));

    si (e->captio.praesens)
    {
        t         = &e->captio.dies_hora;
        n         = _liberum(radix, piscina, in, "captio");
        m         = _numerum_ponere(buf, (i64)t->dies.annus, IV);
        buf[m++]  = '-';
        m         += _numerum_ponere(buf + m, (i64)t->dies.mensis, II);
        buf[m++]  = '-';
        _numerum_ponere(buf + m, (i64)t->dies.dies, II);
        stml_attributum_addere(n, piscina, in, "dies", buf);
        m         = _numerum_ponere(buf, (i64)t->hora.hora, II);
        buf[m++]  = ':';
        m         += _numerum_ponere(buf + m, (i64)t->hora.minutum, II);
        buf[m++]  = ':';
        _numerum_ponere(buf + m, (i64)t->hora.secundum, II);
        stml_attributum_addere(n, piscina, in, "hora", buf);
        _numerum_ponere(buf, (i64)e->captio.millesimae, III);
        stml_attributum_addere(n, piscina, in, "millesimae", buf);
        si (e->captio.zona_nota)
        {
            _offset_ponere(buf, e->captio.offset_minuta);
            buf[VI] = '\0';
            stml_attributum_addere(n, piscina, in, "offset", buf);
        }
        alioquin
        {
            stml_attributum_addere(n, piscina, in, "zona", "ignota");
        }
        stml_attributum_addere(n, piscina, in, "fons",
            e->captio_ex_subsidio ? "subsidium" : "exif");
    }

    n = _liberum(radix, piscina, in, "instrumentum");
    /* textus liber normalizatus; valor cum '"' -> <@titulus=> */
    _textum_addere(n, piscina, in, "fabricator",
        (constans i8*)e->fabricator, (i32)strlen(e->fabricator));
    _textum_addere(n, piscina, in, "exemplar",
        (constans i8*)e->exemplar, (i32)strlen(e->exemplar));

    n = _liberum(radix, piscina, in, "gps");
    stml_attributum_addere(n, piscina, in, "praesens",
        _ita(e->gps_praesens));

    si (e->latitudo_exif != 0 || e->altitudo_exif != 0)
    {
        n = _liberum(radix, piscina, in, "dimensiones");
        _numerum_addere(n, piscina, in, "latitudo", e->latitudo_exif);
        _numerum_addere(n, piscina, in, "altitudo", e->altitudo_exif);
    }

    si (recordum->identitas_captionis.mensura > 0)
    {
        n = _liberum(radix, piscina, in, "identitas");
        _textum_addere(n, piscina, in, "captionis",
            recordum->identitas_captionis.datum,
            (i32)recordum->identitas_captionis.mensura);
    }

    per (k = 0; k < recordum->exemplaria_numerus
        && k < IMAGO_PHOTOGRAPHICA_EXEMPLARIA_MAXIMA; k++)
    {
        constans ImagoExemplar* x = &recordum->exemplaria[k];

        n = _liberum(radix, piscina, in, "exemplar");
        _numerum_addere(n, piscina, in, "latus", x->latus_longum);
        _numerum_addere(n, piscina, in, "latitudo", x->latitudo);
        _numerum_addere(n, piscina, in, "altitudo", x->altitudo);
        stml_attributum_addere(n, piscina, in, "forma", x->forma);
        _hex_addere(n, piscina, in, "friatio", x->friatio);
    }
    redde stml_scribere(radix, piscina, VERUM);
}


/* ==================================================
 * Lectio
 * ================================================== */

interior b32
_aequat (
                chorda* valor,
    constans character* literae)
{
    redde valor != NIHIL && (i32)valor->mensura == (i32)strlen(literae)
        && memcmp(valor->datum, literae, (size_t)valor->mensura) == 0;
}

/* decimalis sine signo, I..XVIII cifrae */
interior b32
_numerum_legere (
    chorda* valor,
       i64* ex)
{
    i32 k;

    si (valor == NIHIL || valor->mensura == 0 || valor->mensura > XVIII)
    {
        redde FALSUM;
    }
    *ex = 0;
    per (k = 0; k < (i32)valor->mensura; k++)
    {
        si (valor->datum[k] < '0' || valor->datum[k] > '9')
        {
            redde FALSUM;
        }
        *ex = *ex * X + (i64)(valor->datum[k] - '0');
    }
    redde VERUM;
}

interior b32
_i32_legere (
             StmlNodus* nodus,
    constans character* titulus,
                   i32* ex)
{
    i64 v;

    /* i32 sine signo: totum spatium (caput recusatum latitudinem
     * 0xFF00003C dicere potest, et recordum eam ut dicta est fert) */
    si (   !_numerum_legere(stml_attributum_capere(nodus, titulus), &v)
        || v > 0xFFFFFFFFUL)
    {
        redde FALSUM;
    }
    *ex = (i32)v;
    redde VERUM;
}

interior s32
_cifra_hex (
    i8 c)
{
    si (c >= '0' && c <= '9')
    {
        redde (s32)(c - '0');
    }
    si (c >= 'a' && c <= 'f')
    {
        redde (s32)(c - 'a' + X);
    }
    si (c >= 'A' && c <= 'F')
    {
        redde (s32)(c - 'A' + X);
    }
    redde -I;
}

interior b32
_hex_legere (
    chorda* valor,
        i8* friatio)
{
    i32 k;
    s32 a;
    s32 b;

    si (valor == NIHIL || valor->mensura != LXIV)
    {
        redde FALSUM;
    }
    per (k = 0; k < XXXII; k++)
    {
        a = _cifra_hex(valor->datum[k * II]);
        b = _cifra_hex(valor->datum[k * II + I]);
        si (a < 0 || b < 0)
        {
            redde FALSUM;
        }
        friatio[k] = (i8)(a * XVI + b);
    }
    redde VERUM;
}

/* textus liber ut est (capere utramque formam legit); NIHIL ->
 * vacua */
interior b32
_textum_legere (
     chorda* valor,
    Piscina* piscina,
     chorda* ex)
{
    (vacuum)piscina;
    ex->datum    = NIHIL;
    ex->mensura  = 0;
    si (valor != NIHIL)
    {
        *ex = *valor;
    }
    redde VERUM;
}

/* in buffer C terminatum (LXIV) */
interior b32
_textum_in_buffer (
         chorda* valor,
        Piscina* piscina,
      character* buf)
{
    chorda t;

    si (!_textum_legere(valor, piscina, &t) || t.mensura >= LXIV)
    {
        redde FALSUM;
    }
    si (t.mensura > 0)
    {
        memcpy(buf, t.datum, (size_t)t.mensura);
    }
    buf[t.mensura] = '\0';
    redde VERUM;
}

interior b32
_ita_legere (
              StmlNodus* nodus,
     constans character* titulus,
                    b32* ex)
{
    chorda* v;

    v = stml_attributum_capere(nodus, titulus);
    si (_aequat(v, "ita"))
    {
        *ex = VERUM;
        redde VERUM;
    }
    si (_aequat(v, "non"))
    {
        *ex = FALSUM;
        redde VERUM;
    }
    redde FALSUM;
}

/* "NN" ad positum in chorda; FALSUM si non cifrae */
interior b32
_cifrae (
    chorda* v,
       i32  positus,
       i32  numerus,
       s32* ex)
{
    i32 k;

    *ex = 0;
    si (v == NIHIL || positus + numerus > (i32)v->mensura)
    {
        redde FALSUM;
    }
    per (k = 0; k < numerus; k++)
    {
        si (v->datum[positus + k] < '0' || v->datum[positus + k] > '9')
        {
            redde FALSUM;
        }
        *ex = *ex * X + (s32)(v->datum[positus + k] - '0');
    }
    redde VERUM;
}

interior b32
_captionem_legere (
    StmlNodus* n,
    ImagoExif* e)
{
      chorda* v;
    DiesHora* t;
         s32  horae;
         s32  minuta;
         i32  millesimae;

    t = &e->captio.dies_hora;
    v = stml_attributum_capere(n, "dies");
    si (   v == NIHIL || v->mensura != X || v->datum[IV] != '-'
        || v->datum[VII] != '-' || !_cifrae(v, 0, IV, &t->dies.annus)
        || !_cifrae(v, V, II, &t->dies.mensis)
        || !_cifrae(v, VIII, II, &t->dies.dies))
    {
        redde FALSUM;
    }
    v = stml_attributum_capere(n, "hora");
    si (   v == NIHIL || v->mensura != VIII || v->datum[II] != ':'
        || v->datum[V] != ':' || !_cifrae(v, 0, II, &t->hora.hora)
        || !_cifrae(v, III, II, &t->hora.minutum)
        || !_cifrae(v, VI, II, &t->hora.secundum))
    {
        redde FALSUM;
    }
    si (   !_i32_legere(n, "millesimae", &millesimae)
        || millesimae > CMXCIX)
    {
        redde FALSUM;
    }
    e->captio.millesimae  = millesimae;
    v                     = stml_attributum_capere(n, "offset");
    si (v != NIHIL)
    {
        si (   v->mensura    != VI
            || (v->datum[0] != '+' && v->datum[0] != '-')
            || v->datum[III] != ':' || !_cifrae(v, I, II, &horae)
            || !_cifrae(v, IV, II, &minuta))
        {
            redde FALSUM;
        }
        e->captio.offset_minuta = (horae * LX + minuta) *
            (v->datum[0] == '-' ? -I : I);
        e->captio.zona_nota = VERUM;
    }
    alioquin si (!_aequat(stml_attributum_capere(n, "zona"), "ignota"))
    {
        redde FALSUM;
    }
    v = stml_attributum_capere(n, "fons");
    si (_aequat(v, "subsidium"))
    {
        e->captio_ex_subsidio = VERUM;
    }
    alioquin si (!_aequat(v, "exif"))
    {
        redde FALSUM;
    }
    e->captio.praesens = VERUM;
    redde VERUM;
}

interior b32
_formam_legere (
        chorda* v,
    ImagoForma* forma)
{
    i32 k;

    per (k = (i32)IMAGO_FORMA_IGNOTA; k <= (i32)IMAGO_FORMA_TIFF; k++)
    {
        si (_aequat(v, imago_forma_titulus((ImagoForma)k)))
        {
            *forma = (ImagoForma)k;
            redde VERUM;
        }
    }
    redde FALSUM;
}

interior b32
_profilum_legere (
           chorda* v,
    ImagoProfilum* profilum)
{
    i32 k;

    per (k = (i32)IMAGO_PROFILUM_NULLUM; k <= (i32)IMAGO_PROFILUM_MALUM;
         k++)
    {
        si (_aequat(v, imago_profilum_titulus((ImagoProfilum)k)))
        {
            *profilum = (ImagoProfilum)k;
            redde VERUM;
        }
    }
    redde FALSUM;
}

interior StmlNodus*
_radix (
                 chorda  textus,
                Piscina* piscina,
     constans character* titulus)
{
    StmlResultus r;

    si (textus.datum == NIHIL || textus.mensura == 0)
    {
        redde NIHIL;
    }
    r = stml_legere(textus, piscina, internamentum_creare(piscina));
    si (   r.status != STML_SUCCESSUS || r.elementum_radix == NIHIL
        || !_aequat(r.elementum_radix->titulus, titulus))
    {
        redde NIHIL;
    }
    redde r.elementum_radix;
}

b32
imago_recordum_legere (
            chorda  textus,
           Piscina* piscina,
     ImagoRecordum* recordum)
{
    StmlNodus* radix;
    StmlNodus* n;
    ImagoExif* e;
          i64  octeti;
          i32  k;
          i32  numerus;

    memset(recordum, 0, magnitudo(*recordum));
    radix = _radix(textus, piscina, "photographia");
    si (radix == NIHIL)
    {
        redde FALSUM;
    }
    e = &recordum->exif;
    si (   !_hex_legere(stml_attributum_capere(radix, "friatio"),
        recordum->friatio)
        || !_numerum_legere(stml_attributum_capere(radix, "octeti"),
        &octeti)
        || !_formam_legere(stml_attributum_capere(radix, "forma"),
        &recordum->forma)
        || !_i32_legere(radix, "latitudo", &recordum->latitudo)
        || !_i32_legere(radix, "altitudo", &recordum->altitudo)
        || !_profilum_legere(stml_attributum_capere(radix, "profilum"),
        &recordum->profilum)
        || !_i32_legere(radix, "notae", &recordum->notae)
        || !_i32_legere(radix, "recepta", &recordum->recepta_versio))
    {
        redde FALSUM;
    }
    recordum->octeti = octeti;

    n = stml_invenire_liberum(radix, "orientatio");
    si (   n == NIHIL || !_i32_legere(n, "valor", &e->orientatio)
        || !_ita_legere(n, "absens", &e->orientatio_absens)
        || !_ita_legere(n, "mala", &e->orientatio_mala))
    {
        redde FALSUM;
    }
    n = stml_invenire_liberum(radix, "captio");
    si (n != NIHIL && !_captionem_legere(n, e))
    {
        redde FALSUM;
    }
    n = stml_invenire_liberum(radix, "instrumentum");
    si (   n == NIHIL
        || !_textum_in_buffer(stml_attributum_capere(n, "fabricator"),
        piscina, e->fabricator)
        || !_textum_in_buffer(stml_attributum_capere(n, "exemplar"),
        piscina, e->exemplar))
    {
        redde FALSUM;
    }
    n = stml_invenire_liberum(radix, "gps");
    si (n == NIHIL || !_ita_legere(n, "praesens", &e->gps_praesens))
    {
        redde FALSUM;
    }
    n = stml_invenire_liberum(radix, "dimensiones");
    si (   n != NIHIL && (!_i32_legere(n, "latitudo", &e->latitudo_exif)
        || !_i32_legere(n, "altitudo", &e->altitudo_exif)))
    {
        redde FALSUM;
    }
    n = stml_invenire_liberum(radix, "identitas");
    si (   n != NIHIL && !_textum_legere(stml_attributum_capere(n,
        "captionis"), piscina, &recordum->identitas_captionis))
    {
        redde FALSUM;
    }

    numerus = (i32)stml_numerus_liberorum(radix);
    per (k = 0; k < numerus; k++)
    {
        ImagoExemplar* x;
               chorda* forma;

        n = stml_liberum_ad_indicem(radix, k);
        si (   n == NIHIL || n->genus != STML_NODUS_ELEMENTUM
            || !_aequat(n->titulus, "exemplar"))
        {
            perge;
        }
        si (recordum->exemplaria_numerus
            >= IMAGO_PHOTOGRAPHICA_EXEMPLARIA_MAXIMA)
        {
            redde FALSUM;
        }
        x      = &recordum->exemplaria[recordum->exemplaria_numerus];
        forma  = stml_attributum_capere(n, "forma");
        si (   !_i32_legere(n, "latus", &x->latus_longum)
            || !_i32_legere(n, "latitudo", &x->latitudo)
            || !_i32_legere(n, "altitudo", &x->altitudo)
            || forma          == NIHIL
            || forma->mensura == 0 || forma->mensura >= VIII
            || !_hex_legere(stml_attributum_capere(n, "friatio"),
            x->friatio))
        {
            redde FALSUM;
        }
        memcpy(x->forma, forma->datum, (size_t)forma->mensura);
        recordum->exemplaria_numerus++;
    }
    redde VERUM;
}


/* ==================================================
 * Receptio
 * ================================================== */

interior vacuum
_tempus_addere (
                StmlNodus* radix,
                  Piscina* piscina,
      InternamentumChorda* intern,
       constans character* fons,
    constans ImagoInstans* tempus)
{
    StmlNodus* n;

    si (!tempus->praesens)
    {
        redde;
    }
    n = _liberum(radix, piscina, intern, "tempus");
    stml_attributum_addere(n, piscina, intern, "fons", fons);
    _numerum_addere(n, piscina, intern, "millesimae",
        (i64)tempus->millesimae_unix);
}

chorda
imago_receptionem_scribere (
    constans ImagoReceptio* receptio,
                   Piscina* piscina)
{
    InternamentumChorda* in;
              StmlNodus* radix;

    in     = internamentum_creare(piscina);
    radix  = stml_elementum_creare(piscina, in, "receptio");
    _hex_addere(radix, piscina, in, "originalis",
        receptio->friatio_originalis);
    _textum_addere(radix, piscina, in, "mittens",
        receptio->mittens.datum, (i32)receptio->mittens.mensura);
    _textum_addere(radix, piscina, in, "nota", receptio->nota.datum,
        (i32)receptio->nota.mensura);
    _tempus_addere(radix, piscina, in, "mittens",
        &receptio->tempus_mittentis);
    _tempus_addere(radix, piscina, in, "receptio",
        &receptio->tempus_receptionis);
    redde stml_scribere(radix, piscina, VERUM);
}

b32
imago_receptionem_legere (
            chorda  textus,
           Piscina* piscina,
     ImagoReceptio* receptio)
{
       StmlNodus* radix;
       StmlNodus* n;
          chorda* fons;
    ImagoInstans* tempus;
             i64  v;
             i32  k;
             i32  numerus;

    memset(receptio, 0, magnitudo(*receptio));
    radix = _radix(textus, piscina, "receptio");
    si (   radix == NIHIL
        || !_hex_legere(stml_attributum_capere(radix, "originalis"),
        receptio->friatio_originalis)
        || !_textum_legere(stml_attributum_capere(radix, "mittens"),
        piscina,
        &receptio->mittens)
        || !_textum_legere(stml_attributum_capere(radix, "nota"),
        piscina,
        &receptio->nota))
    {
        redde FALSUM;
    }
    numerus = (i32)stml_numerus_liberorum(radix);
    per (k = 0; k < numerus; k++)
    {
        n = stml_liberum_ad_indicem(radix, k);
        si (   n == NIHIL || n->genus != STML_NODUS_ELEMENTUM
            || !_aequat(n->titulus, "tempus"))
        {
            perge;
        }
        fons = stml_attributum_capere(n, "fons");
        tempus = _aequat(fons, "mittens") ? &receptio->tempus_mittentis
            : _aequat(fons, "receptio") ? &receptio->tempus_receptionis
            : NIHIL;
        si (   tempus == NIHIL || tempus->praesens
            || !_numerum_legere(stml_attributum_capere(n, "millesimae"),
            &v))
        {
            redde FALSUM;
        }
        tempus->millesimae_unix  = (s64)v;
        tempus->praesens         = VERUM;
    }
    redde VERUM;
}
