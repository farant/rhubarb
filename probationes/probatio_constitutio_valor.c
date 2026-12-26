/* probatio_constitutio_valor.c - valores typati: iudicium, lectio et
 * scriptura sine damno */
#include "latina.h"
#include "piscina.h"
#include "sors.h"
#include "constitutio_valor.h"
#include "credo.h"
#include <string.h>

interior chorda
_c (
    constans character* s)
{
    chorda c;

    c.datum    = (i8*)(memoriae_index)s;
    c.mensura  = (i32)strlen(s);
    redde c;
}

interior ConstitutioForma
_forma (
    ConstitutioGenus genus)
{
    ConstitutioForma f;

    memset(&f, ZEPHYRUM, magnitudo(f));
    f.genus = genus;
    redde f;
}

interior b32
_legitur (
    ConstitutioGenus  genus,
  constans character* textus)
{
    ConstitutioForma f;
    ConstitutioValor v;

    f = _forma(genus);
    redde constitutio_valorem_legere(&f, _c(textus), &v, NIHIL);
}

interior vacuum
_sectio_circuitus (
    CredoContextus* c)
{
    ConstitutioForma f;
    ConstitutioValor v;
    ConstitutioValor w;
                Sors s;
                 i32 bita;
                 i32 k;
                 i32 mali;

    sors_seminare(&s, 77, I);
    CREDO_GRADUS("fractus: bita eadem post scripturam et lectionem");
    f     = _forma(CONSTITUTIO_FRACTUS);
    mali  = ZEPHYRUM;
    per (k = ZEPHYRUM; k < 20000; k++)
    {
        f32 x;

        bita = (i32)sors_proximum(&s);
        memcpy(&x, &bita, magnitudo(x));
        v = constitutio_valor_fractus(x);
        si (!constitutio_valorem_iudicare(&f, &v, NIHIL))
        {
            perge;   /* NaN, infinitum */
        }
        si (   !constitutio_valorem_legere(&f,
            constitutio_valorem_scribere(
                &v, c->piscina), &w, NIHIL)
            || memcmp(&v.fractus, &w.fractus, magnitudo(f32)))
        {
            mali++;
        }
    }
    CREDO_AEQUALIS_I32(mali, ZEPHYRUM);

    CREDO_GRADUS("fixus et numerus: omnis valor redit");
    f = _forma(CONSTITUTIO_FIXUS);
    per (k = ZEPHYRUM; k < 20000; k++)
    {
        f.genus  = k & I ? CONSTITUTIO_FIXUS : CONSTITUTIO_NUMERUS;
        bita     = (i32)sors_proximum(&s);
        si (k < IV)
        {
            bita = k < II ? 0x80000000u : 0x7FFFFFFFu;
        }
        v = k & I ? constitutio_valor_fixus((s32)bita)
                  : constitutio_valor_numerus((s32)bita);
        si (   !constitutio_valorem_legere(&f,
            constitutio_valorem_scribere(
                &v, c->piscina), &w, NIHIL)
            || !constitutio_valores_aequales(&v, &w))
        {
            mali++;
        }
    }
    CREDO_AEQUALIS_I32(mali, ZEPHYRUM);
}

interior vacuum
_sectio_iudicium (
    CredoContextus* c)
{
    ConstitutioForma f;
    ConstitutioValor v;
    ConstitutioCausa causa;

    CREDO_GRADUS("NaN et infinita semper recusantur");
    f = _forma(CONSTITUTIO_FRACTUS);
    CREDO_FALSUM(_legitur(CONSTITUTIO_FRACTUS, "nan"));
    CREDO_FALSUM(_legitur(CONSTITUTIO_FRACTUS, "inf"));
    CREDO_FALSUM(_legitur(CONSTITUTIO_FRACTUS, "1e39"));
    CREDO_FALSUM(_legitur(CONSTITUTIO_FRACTUS, "0x10"));
    v          = constitutio_valor_fractus(0.0f);
    v.fractus  = v.fractus / v.fractus;
    CREDO_FALSUM(constitutio_valorem_iudicare(&f, &v, &causa));

    CREDO_GRADUS("zephyrum negativum fit positivum");
    v = constitutio_valor_fractus(-0.0f);
    CREDO_VERUM(constitutio_valorem_iudicare(&f, &v, &causa));
    CREDO_CHORDA_AEQUALIS_LITERIS(constitutio_valorem_scribere(&v,
        c->piscina), "0");

    CREDO_GRADUS("fines: extra recusatur, non detruncatur");
    f                = _forma(CONSTITUTIO_NUMERUS);
    f.habet_maximum  = VERUM;
    f.maximum        = constitutio_valor_numerus(X);
    v                = constitutio_valor_numerus(XI);
    CREDO_FALSUM(constitutio_valorem_iudicare(&f, &v, &causa));
    CREDO_AEQUALIS_S32(v.numerus, XI);
    v = constitutio_valor_numerus(X);
    CREDO_VERUM(constitutio_valorem_iudicare(&f, &v, &causa));

    CREDO_GRADUS("numeri mali");
    CREDO_FALSUM(_legitur(CONSTITUTIO_NUMERUS, ""));
    CREDO_FALSUM(_legitur(CONSTITUTIO_NUMERUS, "12a"));
    CREDO_FALSUM(_legitur(CONSTITUTIO_NUMERUS, "2147483648"));
    CREDO_VERUM(_legitur(CONSTITUTIO_NUMERUS, "-2147483648"));
    CREDO_FALSUM(_legitur(CONSTITUTIO_FIXUS, "32768"));
    CREDO_FALSUM(_legitur(CONSTITUTIO_FIXUS, "1.2.3"));

    CREDO_GRADUS("textus: UTF-8 validus sine signis occultis");
    CREDO_VERUM(_legitur(CONSTITUTIO_TEXTUS, ""));
    CREDO_VERUM(_legitur(CONSTITUTIO_TEXTUS, "\n\tc\xC3\xA6lum\n"));
    CREDO_FALSUM(_legitur(CONSTITUTIO_TEXTUS, "\xC3"));
    CREDO_FALSUM(_legitur(CONSTITUTIO_TEXTUS, "a\x01"));
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "circuitus", _sectio_circuitus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "iudicium", _sectio_iudicium, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("constitutio_valor", SECTIONES);
}
