/* heros_gestus.c - vide heros_gestus.h */

#include "heros_gestus.h"
#include "chorda_aedificator.h"
#include <stdio.h>
#include <string.h>

/* locus in textu; n ubique mensura textus */
nomen structura {
    constans character* t;
                   i32  n;
} Textus;

interior b32
_hic (
     constans Textus* x,
                 i32  k,
  constans character* quid)
{
    i32 l = (i32)strlen(quid);

    redde k + l <= x->n && memcmp(x->t + k, quid, (memoriae_index)l)
        == ZEPHYRUM;
}

/* post elementi caput quod in @k incipit ('>' intra "" non valet) */
interior i32
_post_caput (
    constans Textus* x,
                i32  k)
{
    b32 intra = FALSUM;

    per (; k < x->n; k++)
    {
        si (x->t[k] == '"')
        {
            intra = !intra;
        }
        alioquin si (x->t[k] == '>' && !intra)
        {
            redde k + I;
        }
    }
    redde x->n;
}

/* ubi @quid primum extra notas hominis stet; x->n: nusquam */
interior i32
_quaerere (
       constans Textus* x,
                   i32  k,
    constans character* quid)
{
    dum (k < x->n)
    {
        si (_hic(x, k, "<!--"))
        {
            dum (k < x->n && !_hic(x, k, "-->"))
            {
                k++;
            }
            perge;
        }
        si (_hic(x, k, quid))
        {
            redde k;
        }
        k++;
    }
    redde x->n;
}

interior b32
_albus (
    character c)
{
    redde c == ' ' || c == '\t' || c == '\n' || c == '\r';
}

/* caput [@ab, @ad) titulum habet? */
interior b32
_titulum_habet (
       constans Textus* x,
                   i32  ab,
                   i32  ad,
    constans character* titulus)
{
    i32 l = (i32)strlen(titulus);
    i32 k;

    per (k = ab; k < ad; k++)
    {
        si (_albus(x->t[k]) && _hic(x, k + I, "titulus=\""))
        {
            k += X;
            redde _hic(x, k, titulus) && k + l < ad
                && x->t[k + l] == '"';
        }
    }
    redde FALSUM;
}

interior vacuum
_notas_scribere (
     ChordaAedificator* a,
    constans character* elementum,
    constans character* titulus,
                   f32  duratio,
    constans HerosNota* notae,
                   i32  numerus,
    constans character* finis)
{
    character linea[CCLVI];
          i32 k;

    sprintf(linea, "  <%.16s titulus=\"%.64s\"", elementum, titulus);
    (vacuum)chorda_aedificator_appendere_literis(a, linea);
    si (duratio > 0.0f)
    {
        sprintf(linea, " duratio=\"%.4g\"", (f64)duratio);
        (vacuum)chorda_aedificator_appendere_literis(a, linea);
    }
    (vacuum)chorda_aedificator_appendere_literis(a, ">");
    (vacuum)chorda_aedificator_appendere_literis(a, finis);
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        constans HerosNota* n = &notae[k];

        sprintf(linea, "    <nota pars=\"%s\" tempus=\"%.4g\""
            " v=\"%.4g %.4g %.4g %.4g\"/>%s",
            heros_mores_partis_titulus(n->pars), (f64)n->tempus,
            (f64)n->v[ZEPHYRUM], (f64)n->v[I], (f64)n->v[II],
            (f64)n->v[III], finis);
        (vacuum)chorda_aedificator_appendere_literis(a, linea);
    }
    sprintf(linea, "  </%.16s>%s", elementum, finis);
    (vacuum)chorda_aedificator_appendere_literis(a, linea);
}

interior chorda
_elementum_scribere (
                chorda  textus,
    constans character* elementum,
    constans character* titulus,
                   f32  duratio,
    constans HerosNota* notae,
                   i32  numerus,
               Piscina* piscina)
{
                Textus  x;
                chorda  nulla;
                chorda  pars;
     ChordaAedificator* a;
    constans character* finis;
             character  caput[XXXII];
             character  clausum[XXXII];
                   i32  ab;
                   i32  ad;
                   i32  k;
                   b32  clausa = FALSUM;   /* "<figura .../>" */

    memset(&nulla, ZEPHYRUM, magnitudo(nulla));
    sprintf(caput, "<%.16s", elementum);
    sprintf(clausum, "</%.16s>", elementum);
    x.t = (constans character*)textus.datum;
    x.n = textus.mensura;
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        si (!heros_mores_partis_titulus(notae[k].pars))
        {
            redde nulla;
        }
    }
    finis  = _quaerere(&x, ZEPHYRUM, "\r\n") < x.n ? "\r\n" : "\n";
    /* elementum eiusdem tituli, cum linea sua tota */
    ab = _quaerere(&x, ZEPHYRUM, caput);
    dum (   ab < x.n && !_titulum_habet(&x, ab, _post_caput(&x, ab),
        titulus))
    {
        ab = _quaerere(&x, ab + I, caput);
    }
    si (ab < x.n)
    {
        ad = _post_caput(&x, ab);
        si (x.t[ad - II] != '/')
        {
            ad = _quaerere(&x, ad, clausum);
            si (ad == x.n)
            {
                redde nulla;
            }
            ad += (i32)strlen(clausum);
        }
        dum (ab && (x.t[ab - I] == ' ' || x.t[ab - I] == '\t'))
        {
            ab--;
        }
        si (!ab || x.t[ab - I] == '\n')
        {
            dum (   ad < x.n && (x.t[ad] == ' ' || x.t[ad] == '\t'
                || x.t[ad] == '\r'))
            {
                ad++;
            }
            ad += ad < x.n && x.t[ad] == '\n' ? I : ZEPHYRUM;
        }
    }
    alioquin
    {
        ab = _quaerere(&x, ZEPHYRUM, "</figura>");
        si (ab == x.n)
        {
            ab = _quaerere(&x, ZEPHYRUM, "<figura");
            ab = ab < x.n ? _post_caput(&x, ab) : ab;
            si (ab < II || x.t[ab - I] != '>' || x.t[ab - II] != '/')
            {
                redde nulla;
            }
            clausa = VERUM;
        }
        ad = ab;
        si (!numerus)
        {
            redde textus;
        }
    }
    a = chorda_aedificator_creare(piscina, (memoriae_index)x.n
        + (memoriae_index)(numerus + II) * CXXVIII);
    si (!a)
    {
        redde nulla;
    }
    pars          = textus;
    pars.mensura  = clausa ? ab - II : ab;
    (vacuum)chorda_aedificator_appendere_chorda(a, pars);
    si (clausa)
    {
        (vacuum)chorda_aedificator_appendere_literis(a, ">");
    }
    si (   numerus && pars.mensura && (clausa || x.t[ab - I] != '\n'))
    {
        (vacuum)chorda_aedificator_appendere_literis(a, finis);
    }
    si (numerus)
    {
        _notas_scribere(a, elementum, titulus, duratio, notae,
            numerus, finis);
    }
    si (clausa)
    {
        (vacuum)chorda_aedificator_appendere_literis(a, "</figura>");
    }
    pars.datum    = textus.datum + ad;
    pars.mensura  = textus.mensura - ad;
    si (!chorda_aedificator_appendere_chorda(a, pars))
    {
        redde nulla;
    }
    redde chorda_aedificator_finire(a);
}

chorda
heros_gestum_scribere (
                chorda  textus,
    constans character* titulus,
    constans HerosNota* notae,
                   i32  numerus,
               Piscina* piscina)
{
    redde _elementum_scribere(textus, "gestus", titulus, 0.0f, notae,
        numerus, piscina);
}

chorda
heros_otium_scribere (
                chorda  textus,
    constans character* titulus,
                   f32  duratio,
    constans HerosNota* notae,
                   i32  numerus,
               Piscina* piscina)
{
    redde _elementum_scribere(textus, "otium", titulus, duratio, notae,
        numerus, piscina);
}
