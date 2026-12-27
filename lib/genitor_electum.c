/* genitor_electum.c - vide genitor_electum.h */
#include "genitor_electum.h"
#include "internamentum.h"
#include "stml.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

hic_manens constans character* constans LICITA_ELECTI[] = {
    "titulus", "genitor", "semen", NIHIL
};

/* titulus in alveum: signa quae attributum frangunt in spatia */
interior vacuum
_titulum_ponere (
        GenitorElectum* e,
    constans character* titulus)
{
    i32 k;

    per (k = ZEPHYRUM; titulus && titulus[k]
        && k < GENITOR_ELECTUM_TITULUS - I; k++)
    {
        character littera = titulus[k];

        e->titulus[k] = (littera == '"' || littera == '<'
            || littera == '>' || littera == '&' || littera < ' ')
            ? ' ' : littera;
    }
    e->titulus[k] = '\0';
}

/* numerum quam brevissime scribere ita ut IDEM relegatur (sex
 * figurae plerumque sufficiunt; aliter novem). Redde: characteres */
interior i32
_numerum_scribere (
    character* textus,
          f32  valor)
{
    i32 n = (i32)sprintf(textus, "%.6g", (duplex)valor);

    si ((f32)strtod(textus, NIHIL) != valor)
    {
        n = (i32)sprintf(textus, "%.9g", (duplex)valor);
    }
    redde n;
}

b32
genitor_electum_componere (
             GenitorElectum* e,
         constans character* titulus,
           constans Genitor* g,
    constans GenitorPetitio* petitio,
               constans f32* dispersiones)
{
    i32 q;

    si (!e)
    {
        redde FALSUM;
    }
    memset(e, ZEPHYRUM, magnitudo(*e));
    si (!g || !petitio)
    {
        redde FALSUM;
    }
    _titulum_ponere(e, titulus);
    e->genitor = g;
    genitor_petitio_ordinaria(g, &e->petitio);
    e->petitio.semen = petitio->semen > GENITOR_SEMEN_MAXIMUM
        ? GENITOR_SEMEN_MAXIMUM : petitio->semen;
    per (q = ZEPHYRUM; q < genitor_parametra_numerus(g)
        && q < GENITOR_PARAMETRA_MAXIMA; q++)
    {
        f32 summa = (genitor_parametrum(g, q)->maximum
            - genitor_parametrum(g, q)->minimum)
            * 0.5f;
        f32 data  = dispersiones ? dispersiones[q] : 0.0f;

        (vacuum)genitor_valorem_ponere(g, &e->petitio, (s32)q,
            petitio->valores[q]);
        /* NaN: comparationes falsae -> 0 */
        e->dispersiones[q] = data > summa ? summa
            : data > 0.0f ? data : 0.0f;
    }
    redde VERUM;
}

b32
genitor_electum_legere (
    constans Genitores* genitores,
                chorda  textus,
               Piscina* piscina,
        GenitorElectum* e,
             character* causa)
{
                 character  propria[GENITOR_LECTIO_CAUSA];
                 character  titulus[LXIV];
              StmlResultus  r;
        constans StmlNodus* radix;
                       f32  semen;

    causa            = causa ? causa : propria;
    causa[ZEPHYRUM]  = '\0';
    si (!e)
    {
        redde FALSUM;
    }
    memset(e, ZEPHYRUM, magnitudo(*e));
    si (!piscina)
    {
        redde genitor_lectio_recusare(causa, NIHIL, "no memory", NIHIL);
    }
    r = stml_legere(textus, piscina, internamentum_creare(piscina));
    si (!r.successus || !r.elementum_radix)
    {
        sprintf(causa, "line %d: not valid STML: %.*s",
            r.successus ? ZEPHYRUM : (integer)r.linea_erroris,
            r.error.mensura > C ? C : (integer)r.error.mensura,
            r.error.mensura
                ? (constans character*)r.error.datum : "");
        redde FALSUM;
    }
    radix = r.elementum_radix;
    si (!genitor_lectio_elementum_est(radix, "electum"))
    {
        redde genitor_lectio_recusare(causa, radix,
            "is the root element; it must be <electum>", NIHIL);
    }
    si (!genitor_lectio_attributa_licita(causa, radix, LICITA_ELECTI))
    {
        redde FALSUM;
    }
    si (!genitor_lectio_textus(radix, "titulus", titulus, LXIV))
    {
        redde genitor_lectio_recusare(causa, radix,
            "needs the attribute", "titulus");
    }
    _titulum_ponere(e, titulus);
    si (!genitor_lectio_textus(radix, "genitor", titulus, LXIV))
    {
        redde genitor_lectio_recusare(causa, radix,
            "needs the attribute", "genitor");
    }
    e->genitor = genitores_invenire(genitores, titulus);
    si (!e->genitor)
    {
        redde genitor_lectio_recusare(causa, radix,
            "names an unknown generator", titulus);
    }
    genitor_petitio_ordinaria(e->genitor, &e->petitio);
    si (!genitor_lectio_numerus(causa, radix, "semen", 0.0f, 0.0f,
        (f32)GENITOR_SEMEN_MAXIMUM, &semen))
    {
        redde FALSUM;
    }
    e->petitio.semen = (i32)semen;
    redde genitor_lectio_parametra(causa, radix, e->genitor,
        &e->petitio, e->dispersiones, NIHIL, VERUM);
}

i32
genitor_electum_scribere (
    constans GenitorElectum* e,
                  character* textus,
                        i32  capacitas)
{
    i32 n = ZEPHYRUM;
    i32 q;

    si (   !e || !e->genitor || !textus
        || capacitas < (genitor_parametra_numerus(e->genitor)
            + II) * CXXVIII)
    {
        redde ZEPHYRUM;
    }
    n += (i32)sprintf(textus + n,
        "<electum titulus=\"%.47s\" genitor=\"%.40s\" semen=\"%u\">\n",
        e->titulus, e->genitor->titulus,
        (insignatus integer)e->petitio.semen);
    per (q = ZEPHYRUM; q < genitor_parametra_numerus(e->genitor)
        && q < GENITOR_PARAMETRA_MAXIMA; q++)
    {
        n += (i32)sprintf(textus + n,
            "  <par titulus=\"%.40s\" valor=\"",
            genitor_parametrum(e->genitor, q)->titulus);
        n += _numerum_scribere(textus + n, e->petitio.valores[q]);
        si (e->dispersiones[q] > 0.0f)
        {
            n += (i32)sprintf(textus + n, "\" dispersio=\"");
            n += _numerum_scribere(textus + n, e->dispersiones[q]);
        }
        n += (i32)sprintf(textus + n, "\"/>\n");
    }
    n += (i32)sprintf(textus + n, "</electum>\n");
    redde n;
}
