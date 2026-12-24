/* probatio_castella_materia.c - texturae operis lapidei castellorum
 * (castella_materia.h): tegulae strata, rudis, lapis; lapis loci ex
 * imagine petrae.
 *
 * Octeti bis iidem exiguntur; iuncturae obscuriores lapidibus;
 * petra colorata medium suum dat et tegulam paene albam relinquit. */

#include "latina.h"
#include "credo.h"
#include "castella_materia.h"
#include "imago.h"
#include "piscina.h"
#include "textura_genita.h"
#include <string.h>

#define PETRAE_LATUS  LXIV

/* medium canalis in ordine pixelorum y tegulae */
interior f64
_medium_ordinis (
    constans Imago* imago,
               i32  y,
               i32  canalis)
{
    f64 summa = 0.0;
    i32 x;

    per (x = ZEPHYRUM; x < imago->latitudo; x++)
    {
        summa += (f64)imago->pixela[((memoriae_index)y * imago->latitudo
            + x) * IV + canalis];
    }
    redde summa / (f64)imago->latitudo;
}

interior b32
_eadem (
    constans Imago* a,
    constans Imago* b)
{
    redde a->latitudo == b->latitudo && a->altitudo == b->altitudo
        && memcmp(a->pixela, b->pixela, (memoriae_index)a->latitudo
            * a->altitudo * IV) == ZEPHYRUM;
}

/* quot pixela a normali plana (128 128 255) plus quam IV distent */
interior i32
_relevata (
    constans Imago* normales)
{
    memoriae_index n = (memoriae_index)normales->latitudo
        * normales->altitudo;
    memoriae_index i;
               i32 numerus = ZEPHYRUM;

    per (i = ZEPHYRUM; i < n; i++)
    {
        s32 r = (s32)normales->pixela[i * IV] - CXXVIII;
        s32 g = (s32)normales->pixela[i * IV + I] - CXXVIII;

        si (r > IV || r < -IV || g > IV || g < -IV)
        {
            numerus++;
        }
    }
    redde numerus;
}

/* petra probationis: rufa, cum tessellis clarioribus */
interior vacuum
_petram_pingere (
    Imago* petra,
       i8* pixela)
{
    i32 x;
    i32 y;

    petra->pixela    = pixela;
    petra->latitudo  = PETRAE_LATUS;
    petra->altitudo  = PETRAE_LATUS;
    per (y = ZEPHYRUM; y < PETRAE_LATUS; y++)
    {
        per (x = ZEPHYRUM; x < PETRAE_LATUS; x++)
        {
            i8* p = pixela + ((memoriae_index)y * PETRAE_LATUS
                + x) * IV;
            i32 clarum = ((x >> III) + (y >> III)) & I;

            p[ZEPHYRUM]  = (i8)(clarum ? CCX : CXC);
            p[I]         = (i8)(clarum ? CX : XC);
            p[II]        = (i8)(clarum ? LX : XL);
            p[III]       = (i8)CCLV;
        }
    }
}

interior vacuum
_sectio_argumenta (
    CredoContextus* c)
{
            Piscina* p = piscina_generare_dynamicum("materia",
                XXXII * MCXXIV * MCXXIV);
    CastellaMateria m;
              Imago vacua;

    (vacuum)c;
    CREDO_NECESSE_NON_NIHIL(p);
    memset(&vacua, ZEPHYRUM, magnitudo(vacua));
    CREDO_FALSUM(castella_materia_generare(NIHIL, NIHIL, 0.0f, I, &m));
    CREDO_FALSUM(castella_materia_generare(p, NIHIL, 0.0f, I, NIHIL));
    CREDO_GRADUS("petra sine pixelis, tegula prava");
    CREDO_FALSUM(castella_materia_generare(p, &vacua, 2.0f, I, &m));
    vacua.latitudo = IV;
    vacua.altitudo = IV;
    CREDO_FALSUM(castella_materia_generare(p, &vacua, 2.0f, I, &m));
    {
        i8 pixela[IV * IV * IV];

        memset(pixela, CC, magnitudo(pixela));
        vacua.pixela = pixela;
        CREDO_FALSUM(castella_materia_generare(p, &vacua, 0.0f, I, &m));
        CREDO_FALSUM(castella_materia_generare(p, &vacua, -1.0f, I,
            &m));
        CREDO_VERUM(castella_materia_generare(p, &vacua, 2.0f, I, &m));
    }
    piscina_destruere(p);
}

interior vacuum
_sectio_tegulae (
    CredoContextus* c)
{
            Piscina* p = piscina_generare_dynamicum("materia",
                XXXII * MCXXIV * MCXXIV);
    CastellaMateria a;
    CastellaMateria b;
    CastellaMateria alia;
                f64 iunctura;
                f64 lapis;

    (vacuum)c;
    CREDO_NECESSE_NON_NIHIL(p);
    CREDO_NECESSE(castella_materia_generare(p, NIHIL, 0.0f, VII, &a));
    CREDO_NECESSE(castella_materia_generare(p, NIHIL, 0.0f, VII, &b));
    CREDO_NECESSE(castella_materia_generare(p, NIHIL, 0.0f, VIII,
        &alia));

    CREDO_GRADUS("mensurae et tres imagines cuiusque tegulae");
    CREDO_AEQUALIS_I32(a.strata.color.latitudo, CASTELLA_MATERIA_LATUS);
    CREDO_AEQUALIS_I32(a.strata.color.altitudo, CASTELLA_MATERIA_LATUS);
    CREDO_AEQUALIS_I32(a.rudis.color.latitudo, CASTELLA_MATERIA_LATUS);
    CREDO_AEQUALIS_I32(a.lapis.color.latitudo,
        CASTELLA_MATERIA_LAPIDIS_LATUS);
    CREDO_VERUM(a.strata.normales.pixela != NIHIL);
    CREDO_VERUM(a.strata.physica.pixela != NIHIL);
    CREDO_VERUM(a.rudis.normales.pixela != NIHIL);
    CREDO_VERUM(a.lapis.physica.pixela != NIHIL);

    CREDO_GRADUS("sine petra: medius cinereus");
    CREDO_FALSUM(a.petra);
    CREDO_VERUM(a.medius[ZEPHYRUM] == 200.0f);
    CREDO_VERUM(a.medius[II] == 200.0f);

    CREDO_GRADUS("idem semen octetos eosdem dat; aliud alios");
    CREDO_VERUM(_eadem(&a.strata.color, &b.strata.color));
    CREDO_VERUM(_eadem(&a.strata.normales, &b.strata.normales));
    CREDO_VERUM(_eadem(&a.rudis.color, &b.rudis.color));
    CREDO_VERUM(_eadem(&a.lapis.color, &b.lapis.color));
    CREDO_FALSUM(_eadem(&a.strata.color, &alia.strata.color));
    CREDO_FALSUM(_eadem(&a.rudis.color, &alia.rudis.color));

    CREDO_GRADUS("strata: iunctura inter ordines obscurior lapide");
    {
        i32 r;
        i32 altus = CASTELLA_MATERIA_LATUS / CASTELLA_MATERIA_ORDINES;

        per (r = ZEPHYRUM; r < CASTELLA_MATERIA_ORDINES; r++)
        {
            iunctura  = _medium_ordinis(&a.strata.color, r * altus, I);
            lapis     = _medium_ordinis(&a.strata.color,
                r * altus + altus / II, I);
            CREDO_VERUM(iunctura < 160.0);
            CREDO_VERUM(lapis > 190.0);
        }
    }

    CREDO_GRADUS("relevum: strata et rudis non planae");
    CREDO_MAIOR_I32(_relevata(&a.strata.normales), M);
    CREDO_MAIOR_I32(_relevata(&a.rudis.normales), M);

    CREDO_GRADUS("rudis: calx et caementa (clara et obscura)");
    {
        memoriae_index n = (memoriae_index)CASTELLA_MATERIA_LATUS
            * CASTELLA_MATERIA_LATUS;
        memoriae_index i;
                   i32 clara    = ZEPHYRUM;
                   i32 obscura  = ZEPHYRUM;

        per (i = ZEPHYRUM; i < n; i++)
        {
            i32 v = (i32)a.rudis.color.pixela[i * IV + I];

            si (v > CCX)
            {
                clara++;
            }
            si (v < CLXX)
            {
                obscura++;
            }
        }
        CREDO_MAIOR_I32(clara, (i32)(n / X));
        CREDO_MAIOR_I32(obscura, (i32)(n / XX));
    }
    piscina_destruere(p);
}

interior vacuum
_sectio_petra (
    CredoContextus* c)
{
            Piscina* p = piscina_generare_dynamicum("materia",
                XXXII * MCXXIV * MCXXIV);
                 i8* pixela;
              Imago  petra;
    CastellaMateria  m;
    CastellaMateria  sine;
                i32  medius_ordo = CASTELLA_MATERIA_LATUS
                    / CASTELLA_MATERIA_ORDINES / II;
                f64 rubrum;
                f64 viride;
                f64 caeruleum;

    (vacuum)c;
    CREDO_NECESSE_NON_NIHIL(p);
    pixela = (i8*)piscina_allocare(p,
        (memoriae_index)PETRAE_LATUS * PETRAE_LATUS * IV);
    CREDO_NECESSE_NON_NIHIL(pixela);
    _petram_pingere(&petra, pixela);
    CREDO_NECESSE(castella_materia_generare(p, &petra, 2.0f, VII, &m));
    CREDO_NECESSE(castella_materia_generare(p, NIHIL, 0.0f, VII,
        &sine));

    CREDO_GRADUS("medius color petrae redditur");
    CREDO_VERUM(m.petra);
    CREDO_VERUM(m.medius[ZEPHYRUM] > 195.0f
        && m.medius[ZEPHYRUM] < 205.0f);
    CREDO_VERUM(m.medius[I] > 95.0f && m.medius[I] < 105.0f);
    CREDO_VERUM(m.medius[II] > 45.0f && m.medius[II] < 55.0f);

    CREDO_GRADUS("tegula normalizata: lapis paene albus, non rufus");
    rubrum     = _medium_ordinis(&m.strata.color, medius_ordo,
        ZEPHYRUM);
    viride     = _medium_ordinis(&m.strata.color, medius_ordo, I);
    caeruleum  = _medium_ordinis(&m.strata.color, medius_ordo, II);
    CREDO_VERUM(viride > 185.0);
    CREDO_VERUM(rubrum - viride < 12.0 && viride - rubrum < 12.0);
    CREDO_VERUM(caeruleum - viride < 16.0
        && viride - caeruleum < 16.0);

    CREDO_GRADUS("grana petrae in lapide: tegula alia quam sine petra");
    CREDO_FALSUM(_eadem(&m.strata.color, &sine.strata.color));
    CREDO_FALSUM(_eadem(&m.lapis.color, &sine.lapis.color));
    piscina_destruere(p);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "argumenta", _sectio_argumenta, NIHIL, NIHIL, NIHIL, NIHIL },
    { "tegulae", _sectio_tegulae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "petra", _sectio_petra, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("castella_materia", SECTIONES);
}
