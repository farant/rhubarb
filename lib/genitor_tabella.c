/* genitor_tabella.c - tabella parametrorum: vide genitor_tabella.h */
#include "genitor_tabella.h"
#include "figura.h"
#include "fons.h"
#include "thema.h"
#include "sors.h"
#include <stdio.h>
#include <string.h>

#define LITTERA_LATITUDO  VI
#define LITTERA_ALTITUDO  VIII
#define LINEA_ALTITUDO    XI
#define LIMBUS            VI
/* XXIV + I + VII + I + VII = GENITOR_TABELLA_COLUMNAE */
#define COLUMNAE_DESCRIPTIONIS  XXIV
#define COLUMNAE_VALORIS        VII
#define COLUMNAE_DISPERSIONIS   VII
#define SCALA_MAXIMA            IV

hic_manens constans character* constans TEMPORA[IV] = {
    "spring", "summer", "autumn", "winter"
};

vacuum
genitor_tabella_initiare (
             GenitorTabella* t,
           constans Genitor* g,
    constans GenitorPetitio* petitio)
{
    si (!t)
    {
        redde;
    }
    memset(t, ZEPHYRUM, magnitudo(*t));
    t->genitor = g;
    si (!g)
    {
        redde;
    }
    si (petitio)
    {
        t->petitio = *petitio;
    }
    alioquin
    {
        genitor_petitio_ordinaria(g, &t->petitio);
    }
    t->petitio.tempus_anni = genitor_tempus_cogere(
        t->petitio.tempus_anni);
}

i32
genitor_tabella_ordines (
    constans GenitorTabella* t)
{
    redde t && t->genitor ? t->genitor->parametrorum + II : ZEPHYRUM;
}

b32
genitor_tabella_commutare (
    GenitorTabella* t)
{
    si (!t || !t->genitor)
    {
        redde FALSUM;
    }
    t->aperta = !t->aperta;
    redde t->aperta;
}

vacuum
genitor_tabella_movere (
    GenitorTabella* t,
               s32  gradus)
{
    s32 n = (s32)genitor_tabella_ordines(t);

    si (n == ZEPHYRUM || !t->aperta)
    {
        redde;
    }
    t->electus = ((t->electus + gradus) % n + n) % n;
}

/* tempus integrum proximum (0 .. III) gradibus motum */
interior b32
_tempus_movere (
    GenitorTabella* t,
               s32  gradus)
{
    s32 nunc = (s32)(t->petitio.tempus_anni + 0.5f) % IV;

    si (gradus == ZEPHYRUM)
    {
        redde FALSUM;
    }
    t->petitio.tempus_anni = (f32)(((nunc + gradus) % IV + IV) % IV);
    t->versio++;
    redde VERUM;
}

b32
genitor_tabella_mutare (
    GenitorTabella* t,
               s32  gradus)
{
    s32 parametra;
    f32 ante;

    si (!t || !t->genitor || !t->aperta || gradus == ZEPHYRUM)
    {
        redde FALSUM;
    }
    parametra = (s32)t->genitor->parametrorum;
    si (t->electus == parametra + I)
    {
        redde _tempus_movere(t, gradus);
    }
    si (t->electus == parametra)
    {
        s32 semen = (s32)t->petitio.semen + gradus;

        semen = (semen % (GENITOR_SEMEN_MAXIMUM + I)
            + GENITOR_SEMEN_MAXIMUM + I) % (GENITOR_SEMEN_MAXIMUM + I);
        t->petitio.semen = (i32)semen;
        t->versio++;
        redde VERUM;
    }
    ante = t->petitio.valores[t->electus];
    (vacuum)genitor_valorem_gradi(t->genitor, &t->petitio, t->electus,
        gradus);
    si (t->petitio.valores[t->electus] == ante)
    {
        redde FALSUM;
    }
    t->versio++;
    redde VERUM;
}

b32
genitor_tabella_dispersionem_mutare (
    GenitorTabella* t,
               s32  gradus)
{
    constans GenitorParametrum* p;
                           f32  nova;
                           f32  summa;

    si (   !t || !t->genitor || !t->aperta || gradus == ZEPHYRUM
        || t->electus >= (s32)t->genitor->parametrorum)
    {
        redde FALSUM;
    }
    p      = &t->genitor->parametra[t->electus];
    summa  = (p->maximum - p->minimum) * 0.5f;
    nova   = t->dispersiones[t->electus] + (f32)gradus * p->gradus;
    nova   = nova < 0.0f ? 0.0f : nova > summa ? summa : nova;
    si (nova == t->dispersiones[t->electus])
    {
        redde FALSUM;
    }
    t->dispersiones[t->electus] = nova;
    t->versio++;
    redde VERUM;
}

b32
genitor_tabella_statum_ponere (
             GenitorTabella* t,
    constans GenitorPetitio* petitio,
               constans f32* dispersiones)
{
    i32 q;

    si (!t || !t->genitor || !petitio)
    {
        redde FALSUM;
    }
    per (q = ZEPHYRUM; q < t->genitor->parametrorum
        && q < GENITOR_PARAMETRA_MAXIMA; q++)
    {
        constans GenitorParametrum* par = &t->genitor->parametra[q];
                               f32  summa = (par->maximum
                                   - par->minimum) * 0.5f;
                               f32 data = dispersiones
                                   ? dispersiones[q] : 0.0f;

        (vacuum)genitor_valorem_ponere(t->genitor, &t->petitio, (s32)q,
            petitio->valores[q]);
        /* NaN: comparationes falsae -> 0 */
        t->dispersiones[q] = data > summa ? summa
            : data > 0.0f ? data : 0.0f;
    }
    t->petitio.semen = petitio->semen > GENITOR_SEMEN_MAXIMUM
        ? GENITOR_SEMEN_MAXIMUM : petitio->semen;
    t->versio++;
    redde VERUM;
}

b32
genitor_tabella_restituere (
    GenitorTabella* t)
{
    s32 parametra;
    f32 initialis;

    si (!t || !t->genitor || !t->aperta)
    {
        redde FALSUM;
    }
    parametra = (s32)t->genitor->parametrorum;
    si (t->electus == parametra + I)
    {
        si (t->petitio.tempus_anni == GENITOR_AESTAS)
        {
            redde FALSUM;
        }
        t->petitio.tempus_anni = GENITOR_AESTAS;
    }
    alioquin si (t->electus == parametra)
    {
        si (t->petitio.semen == ZEPHYRUM)
        {
            redde FALSUM;
        }
        t->petitio.semen = ZEPHYRUM;
    }
    alioquin
    {
        initialis = t->genitor->parametra[t->electus].initialis;
        si (   t->petitio.valores[t->electus] == initialis
            && t->dispersiones[t->electus]    == 0.0f)
        {
            redde FALSUM;
        }
        t->petitio.valores[t->electus]  = initialis;
        t->dispersiones[t->electus]     = 0.0f;
    }
    t->versio++;
    redde VERUM;
}

b32
genitor_tabella_semen_novare (
    GenitorTabella* t)
{
    Sors sors;

    si (!t || !t->genitor || !t->aperta)
    {
        redde FALSUM;
    }
    sors_seminare(&sors, (i64)t->petitio.semen, (i64)XXIX);
    t->petitio.semen = (i32)sors_intra(&sors,
        GENITOR_SEMEN_MAXIMUM + I);
    t->versio++;
    redde VERUM;
}

b32
genitor_tabella_tempus_movere (
    GenitorTabella* t,
               s32  gradus)
{
    si (!t || !t->genitor || !t->aperta)
    {
        redde FALSUM;
    }
    redde _tempus_movere(t, gradus);
}

b32
genitor_tabella_lineam (
    constans GenitorTabella* t,
                        s32  ordo,
                  character* linea)
{
    constans character* descriptio;
             character  valor[XXXII];
             character  dispersio[XXXII];
                   s32  parametra;

    si (linea)
    {
        linea[ZEPHYRUM] = '\0';
    }
    si (   !t || !t->genitor || !linea || ordo < ZEPHYRUM
        || ordo >= (s32)genitor_tabella_ordines(t))
    {
        redde FALSUM;
    }
    parametra            = (s32)t->genitor->parametrorum;
    dispersio[ZEPHYRUM]  = '\0';
    si (ordo == parametra + I)
    {
        descriptio = "season";
        sprintf(valor, "%s", TEMPORA[(i32)(t->petitio.tempus_anni
            + 0.5f) % IV]);
    }
    alioquin si (ordo == parametra)
    {
        descriptio = "seed";
        sprintf(valor, "%u", (insignatus integer)t->petitio.semen);
    }
    alioquin
    {
        constans GenitorParametrum* p = &t->genitor->parametra[ordo];

        descriptio = p->descriptio;
        /* passus integer: sine parte fracta */
        si (p->gradus >= 1.0f)
        {
            sprintf(valor, "%.0f", (duplex)t->petitio.valores[ordo]);
        }
        alioquin
        {
            sprintf(valor, "%.2f", (duplex)t->petitio.valores[ordo]);
        }
        si (t->dispersiones[ordo] > 0.0f)
        {
            sprintf(dispersio, p->gradus >= 1.0f ? "+-%.0f" : "+-%.2f",
                (duplex)t->dispersiones[ordo]);
        }
    }
    sprintf(linea, "%-*.*s %*s %-*s", COLUMNAE_DESCRIPTIONIS,
        COLUMNAE_DESCRIPTIONIS, descriptio, COLUMNAE_VALORIS, valor,
        COLUMNAE_DISPERSIONIS, dispersio);
    redde VERUM;
}

vacuum
genitor_tabella_mensura (
    constans GenitorTabella* t,
                        i32  scala,
                        s32* latitudo,
                        s32* altitudo)
{
    s32 s = scala < I ? I : (s32)scala;

    /* titulus, ordines, lineae auxilii tres */
    si (latitudo)
    {
        *latitudo = (GENITOR_TABELLA_COLUMNAE * LITTERA_LATITUDO
            + II * LIMBUS) * s;
    }
    si (altitudo)
    {
        *altitudo = (((s32)genitor_tabella_ordines(t) + V)
            * LINEA_ALTITUDO + II * LIMBUS) * s;
    }
}

i32
genitor_tabella_scala (
    constans GenitorTabella* t,
                        s32  altitudo_picturae,
                        s32  margo)
{
    s32 una = ZEPHYRUM;
    i32 scala;

    genitor_tabella_mensura(t, I, NIHIL, &una);
    per (scala = SCALA_MAXIMA; scala > I; scala--)
    {
        si (una * (s32)scala + II * margo <= altitudo_picturae)
        {
            frange;
        }
    }
    redde scala;
}

interior Fines
_fines (
    s32 x,
    s32 y,
    s32 latitudo,
    s32 altitudo)
{
    Fines f;

    f.x         = x;
    f.y         = y;
    f.latitudo  = latitudo;
    f.altitudo  = altitudo;
    redde f;
}

interior vacuum
_textum (
               Mandata* md,
                   s32  x,
                   s32  y,
    constans character* textus,
            ColorThema  color)
{
    mandata_textus(md, x, y, chorda_ex_literis(textus, md->piscina),
        FONS_PARVUS, figura_color_thematis(color));
}

vacuum
genitor_tabella_pingere (
    constans GenitorTabella* t,
                    Mandata* md,
                        s32  x,
                        s32  y,
                        i32  scala)
{
    character linea[GENITOR_TABELLA_LINEA_MAXIMA];
          s32 latitudo;
          s32 altitudo;
          s32 ordines;
          s32 k;
          s32 ly;
          i32 coetus;

    si (!t || !t->genitor || !t->aperta || !md)
    {
        redde;
    }
    scala = scala < I ? I : scala;
    genitor_tabella_mensura(t, I, &latitudo, &altitudo);
    /* coetus scalatus: intus coordinatae ab angulo, mensura una */
    coetus = mandata_coetus_incipere(md, _fines(x, y,
        latitudo * (s32)scala, altitudo * (s32)scala), FALSUM,
        ZEPHYRUM, ZEPHYRUM, scala, chorda_ex_literis(
            "genitor:tabella", md->piscina));
    x        = ZEPHYRUM;
    y        = ZEPHYRUM;
    ordines  = (s32)genitor_tabella_ordines(t);
    mandata_rectangulum(md, _fines(x, y, latitudo, altitudo),
        figura_color_thematis(COLOR_BACKGROUND), VERUM);
    mandata_rectangulum(md, _fines(x, y, latitudo, altitudo),
        figura_color_thematis(COLOR_TEXT), FALSUM);
    ly = y + LIMBUS;
    _textum(md, x + LIMBUS, ly, t->genitor->descriptio, COLOR_TEXT);
    ly += LINEA_ALTITUDO + LINEA_ALTITUDO / II;
    per (k = ZEPHYRUM; k < ordines; k++)
    {
        (vacuum)genitor_tabella_lineam(t, k, linea);
        si (k == t->electus)
        {
            /* ordo electus: fascia inversa */
            mandata_rectangulum(md, _fines(x + LIMBUS - II, ly - II,
                latitudo - II * LIMBUS + IV, LINEA_ALTITUDO),
                figura_color_thematis(COLOR_TEXT), VERUM);
            _textum(md, x + LIMBUS, ly, linea, COLOR_BACKGROUND);
        }
        alioquin
        {
            _textum(md, x + LIMBUS, ly, linea, COLOR_TEXT);
        }
        ly += LINEA_ALTITUDO;
    }
    ly += LINEA_ALTITUDO / II;
    _textum(md, x + LIMBUS, ly, "X new seed  Y reset  LB RB season",
        COLOR_TEXT_DIM);
    ly += LINEA_ALTITUDO;
    _textum(md, x + LIMBUS, ly, "hold LT: left right set spread +-",
        COLOR_TEXT_DIM);
    ly += LINEA_ALTITUDO;
    _textum(md, x + LIMBUS, ly, "A save as favourite   B back",
        COLOR_TEXT_DIM);
    mandata_coetus_finire(md, coetus);
}

i32
genitor_tabella_scribere (
    constans GenitorTabella* t,
                  character* textus,
                        i32  capacitas)
{
    i32 n = ZEPHYRUM;
    i32 k;

    /* linea longissima sub CXXVIII; mandatum: XL per parametrum */
    si (   !t || !t->genitor || !textus
        || capacitas < (t->genitor->parametrorum + IV) * CC)
    {
        redde ZEPHYRUM;
    }
    n += (i32)sprintf(textus + n,
        "genitor %.60s\nsemen %u\ntempus %d\n",
        t->genitor->titulus, (insignatus integer)t->petitio.semen,
        (integer)(t->petitio.tempus_anni + 0.5f) % IV);
    per (k = ZEPHYRUM; k < t->genitor->parametrorum; k++)
    {
        n += (i32)sprintf(textus + n, "par %.60s %.4f %.4f\n",
            t->genitor->parametra[k].titulus,
            (duplex)t->petitio.valores[k],
            (duplex)t->dispersiones[k]);
    }
    n += (i32)sprintf(textus + n,
        "mandatum bin/genitor pingere %.60s -o X.png -semen %u"
        " -tempus %d", t->genitor->titulus,
        (insignatus integer)t->petitio.semen,
        (integer)(t->petitio.tempus_anni + 0.5f) % IV);
    per (k = ZEPHYRUM; k < t->genitor->parametrorum; k++)
    {
        n += (i32)sprintf(textus + n, " -par %.60s=%.4f",
            t->genitor->parametra[k].titulus,
            (duplex)t->petitio.valores[k]);
    }
    n += (i32)sprintf(textus + n, "\n");
    redde n;
}

b32
genitor_tabella_legere (
        GenitorTabella* t,
    constans character* textus)
{
     constans character* p = textus;
              character  verbum[LXIV];
     insignatus integer  semen;
                integer  tempus;
                 duplex  valor;
                 duplex  dispersio;

    si (!t || !t->genitor || !textus)
    {
        redde FALSUM;
    }
    dum (*p)
    {
        constans character* finis = strchr(p, '\n');

        si (sscanf(p, "genitor %63s", verbum) == I)
        {
            si (strcmp(verbum, t->genitor->titulus) != ZEPHYRUM)
            {
                redde FALSUM;
            }
        }
        alioquin si (sscanf(p, "semen %u", &semen) == I)
        {
            t->petitio.semen = (i32)(semen > GENITOR_SEMEN_MAXIMUM
                ? GENITOR_SEMEN_MAXIMUM : semen);
        }
        alioquin si (sscanf(p, "tempus %d", &tempus) == I)
        {
            t->petitio.tempus_anni = (f32)(((tempus % IV) + IV) % IV);
        }
        alioquin si (sscanf(p, "par %63s %lf %lf", verbum, &valor,
                     &dispersio) == III)
        {
            s32 index = genitor_parametrum_invenire(t->genitor, verbum);

            si (index >= ZEPHYRUM)
            {
                constans GenitorParametrum* par
                    = &t->genitor->parametra[index];
                                       f32 summa
                                           = (par->maximum
                                               - par->minimum) * 0.5f;
                                       f32 lecta = (f32)dispersio;

                (vacuum)genitor_valorem_ponere(t->genitor, &t->petitio,
                    index, (f32)valor);
                /* NaN: comparationes falsae -> 0 */
                t->dispersiones[index] = lecta > summa ? summa
                    : lecta > 0.0f ? lecta : 0.0f;
            }
        }
        si (!finis)
        {
            frange;
        }
        p = finis + I;
    }
    t->versio++;
    redde VERUM;
}
