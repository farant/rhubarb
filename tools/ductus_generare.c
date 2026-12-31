/* tools/ductus_generare.c - lib/ductus_tabula.c ex KanjiVG
 *
 * Usus: ductus_generare DIRECTORIUM_KANJI EXITUS
 * (./tools/ductus_generare.sh). Plagulae KanjiVG kana sola iussa M et c
 * habent; aliud iussum errorem dat. Curva quaeque in particulas minutas
 * frangitur, deinde tractus totus aequis passibus relegitur.
 */

#include "latina.h"
#include "ductus.h"
#include "filum.h"
#include "piscina.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PASSUS            1.5       /* unitates inter puncta */
#define PARTES_CURVAE     64
#define MINUTA_MAXIMA     4096
#define PUNCTA_MAXIMA     16384
#define TRACTUS_MAXIMI    512
#define KATAKANA          0x60u     /* a hiragana */

hic_manens constans i32 HIRAGANA[] = {
    0x3042u, 0x3044u, 0x3046u, 0x3048u, 0x304Au, 0x304Bu, 0x304Du,
    0x304Fu, 0x3051u, 0x3053u, 0x3055u, 0x3057u, 0x3059u, 0x305Bu,
    0x305Du, 0x305Fu, 0x3061u, 0x3064u, 0x3066u, 0x3068u, 0x306Au,
    0x306Bu, 0x306Cu, 0x306Du, 0x306Eu, 0x306Fu, 0x3072u, 0x3075u,
    0x3078u, 0x307Bu, 0x307Eu, 0x307Fu, 0x3080u, 0x3081u, 0x3082u,
    0x3084u, 0x3086u, 0x3088u, 0x3089u, 0x308Au, 0x308Bu, 0x308Cu,
    0x308Du, 0x308Fu, 0x3092u, 0x3093u
};

#define HIRAGANARUM \
    ((i32)(magnitudo(HIRAGANA) / magnitudo(HIRAGANA[ZEPHYRUM])))

nomen structura {
              f64 minuta[MINUTA_MAXIMA][II];
              i32 minutorum;
              s32 puncta[PUNCTA_MAXIMA][II];
              i32 punctorum;
    DuctusTractus tractus[TRACTUS_MAXIMI];
              i32 tractuum;
} Officina;

hic_manens Officina o;

interior b32
_minutum (
    f64 x,
    f64 y)
{
    si (o.minutorum >= MINUTA_MAXIMA)
    {
        redde FALSUM;
    }
    o.minuta[o.minutorum][ZEPHYRUM]  = x;
    o.minuta[o.minutorum][I]         = y;
    o.minutorum++;
    redde VERUM;
}

interior b32
_curvam (
    constans f64* c)        /* VIII numeri */
{
    integer k;

    per (k = I; k <= PARTES_CURVAE; k++)
    {
        f64 t = (f64)k / PARTES_CURVAE;
        f64 u = 1.0 - t;
        f64 a = u * u * u;
        f64 b = 3.0 * u * u * t;
        f64 d = 3.0 * u * t * t;
        f64 e = t * t * t;

        si (!_minutum(a * c[0] + b * c[2] + d * c[4] + e * c[6],
            a * c[1] + b * c[3] + d * c[5] + e * c[7]))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

/* numeros @n legere; loco promoto */
interior b32
_numeros (
    character** p,
          f64*  v,
          i32   n)
{
    i32 k;

    per (k = ZEPHYRUM; k < n; k++)
    {
        character* finis;

        dum (**p == ' ' || **p == ',')
        {
            (*p)++;
        }
        v[k] = strtod(*p, &finis);
        si (finis == *p)
        {
            redde FALSUM;
        }
        *p = finis;
    }
    redde VERUM;
}

interior b32
_viam_legere (
    character* p)
{
          f64 v[VI];
          f64 c[VIII];
          f64 x       = 0.0;
          f64 y       = 0.0;
    character iussum  = '\0';

    o.minutorum = ZEPHYRUM;
    per (;;)
    {
        dum (*p == ' ' || *p == ',')
        {
            p++;
        }
        si (*p == '\0')
        {
            redde o.minutorum >= II;
        }
        si (*p == 'M' || *p == 'c')
        {
            iussum = *p++;
        }
        si (iussum == 'M' && o.minutorum == ZEPHYRUM)
        {
            si (!_numeros(&p, v, II) || !_minutum(v[0], v[1]))
            {
                redde FALSUM;
            }
            x = v[0];
            y = v[1];
        }
        alioquin si (iussum == 'c' && o.minutorum > ZEPHYRUM)
        {
            i32 k;

            si (!_numeros(&p, v, VI))
            {
                redde FALSUM;
            }
            c[0] = x;
            c[1] = y;
            per (k = ZEPHYRUM; k < III; k++)
            {
                c[k * II + II]   = x + v[k * II];
                c[k * II + III]  = y + v[k * II + I];
            }
            si (!_curvam(c))
            {
                redde FALSUM;
            }
            x = c[6];
            y = c[7];
        }
        alioquin
        {
            redde FALSUM;
        }
    }
}

interior f64
_hypotenusa (
    f64 x,
    f64 y)
{
    redde sqrt(x * x + y * y);
}

interior s32
_centesimae (
    f64 v)
{
    redde (s32)floor(v * DUCTUS_CENTESIMAE + 0.5);
}

/* minuta aequis passibus relegere: tractus novus */
interior b32
_tractum_addere (vacuum)
{
    DuctusTractus* t          = &o.tractus[o.tractuum];
              f64  longitudo  = 0.0;
              f64  acta       = 0.0;
              i32  partes;
              i32  k;
              i32  j         = I;

    si (o.tractuum >= TRACTUS_MAXIMI)
    {
        redde FALSUM;
    }
    per (k = I; k < o.minutorum; k++)
    {
        longitudo += _hypotenusa(o.minuta[k][0] - o.minuta[k - I][0],
            o.minuta[k][1] - o.minuta[k - I][1]);
    }
    partes = (i32)floor(longitudo / PASSUS + 0.5);
    partes = partes < I ? I : partes;
    si (o.punctorum + partes + I > PUNCTA_MAXIMA)
    {
        redde FALSUM;
    }
    t->primum   = o.punctorum;
    t->numerus  = partes + I;
    per (k = ZEPHYRUM; k <= partes; k++)
    {
        f64 meta = longitudo * (f64)k / (f64)partes;
        f64 pars = 0.0;
        f64 dx;
        f64 dy;
        f64 l    = 0.0;

        per (; j < o.minutorum; j++)
        {
            dx  = o.minuta[j][0] - o.minuta[j - I][0];
            dy  = o.minuta[j][1] - o.minuta[j - I][1];
            l   = _hypotenusa(dx, dy);
            si (acta + l >= meta || j + I == o.minutorum)
            {
                frange;
            }
            acta += l;
        }
        pars  = l > 0.0 ? (meta - acta) / l : 0.0;
        pars  = pars < 0.0 ? 0.0 : pars > 1.0 ? 1.0 : pars;
        dx    = o.minuta[j][0] - o.minuta[j - I][0];
        dy    = o.minuta[j][1] - o.minuta[j - I][1];
        o.puncta[o.punctorum][0] = _centesimae(o.minuta[j - I][0]
            + dx * pars);
        o.puncta[o.punctorum][1] = _centesimae(o.minuta[j - I][1]
            + dy * pars);
        o.punctorum++;
    }
    o.tractuum++;
    redde VERUM;
}

interior b32
_litteram_legere (
    constans character* directorium,
                   i32  runa,
         DuctusLittera* littera,
               Piscina* piscina)
{
     character  via[M];
     character* textus;
     character* p;
        chorda  c;

    si (strlen(directorium) > D)
    {
        redde FALSUM;
    }
    sprintf(via, "%s/%05x.svg", directorium, runa);
    c = filum_legere_totum(via, piscina);
    si (!c.datum || c.mensura == ZEPHYRUM)
    {
        redde FALSUM;
    }
    textus = (character*)piscina_allocare(piscina,
        (memoriae_index)c.mensura + I);
    memcpy(textus, c.datum, (memoriae_index)c.mensura);
    textus[c.mensura]  = '\0';
    littera->runa      = runa;
    littera->primus    = o.tractuum;
    p                  = textus;
    dum ((p = strstr(p, "<path id=")) != NIHIL)
    {
        character* finis;

        p = strstr(p, " d=\"");
        si (!p)
        {
            redde FALSUM;
        }
        p      += IV;
        finis  = strchr(p, '"');
        si (!finis)
        {
            redde FALSUM;
        }
        *finis = '\0';
        si (!_viam_legere(p) || !_tractum_addere())
        {
            redde FALSUM;
        }
        p = finis + I;
    }
    littera->numerus = o.tractuum - littera->primus;
    redde littera->numerus > ZEPHYRUM;
}

interior vacuum
_scribere (
                      FILE* f,
    constans DuctusLittera* litterae,
                       i32  numerus)
{
    i32 k;

    fputs("/* ductus_tabula.c - GENERATUM, NE MANU EDITES\n *\n"
        " * Ab ./tools/ductus_generare.sh ex KanjiVG:\n"
        " * Copyright (C) 2009/2010/2011 Ulrich Apel,\n"
        " * http://kanjivg.tagaini.net\n"
        " * This file is an adaptation (curves turned into evenly"
        " spaced\n"
        " * points) and is distributed under the Creative Commons\n"
        " * Attribution-Share Alike 3.0 Licence,\n"
        " * http://creativecommons.org/licenses/by-sa/3.0/\n */\n\n"
        "#include \"ductus.h\"\n\n", f);
    fputs("constans s16 ductus_puncta[] = {", f);
    per (k = ZEPHYRUM; k < o.punctorum; k++)
    {
        fprintf(f, "%s%d, %d%s", k % V == ZEPHYRUM ? "\n    " : " ",
            (integer)o.puncta[k][0], (integer)o.puncta[k][1],
            k + I < o.punctorum ? "," : "");
    }
    fputs("\n};\n\nconstans DuctusTractus ductus_tractus[] = {", f);
    per (k = ZEPHYRUM; k < o.tractuum; k++)
    {
        fprintf(f, "%s{ %uu, %uu }%s", k % IV == ZEPHYRUM ? "\n    "
            : " ", o.tractus[k].primum, o.tractus[k].numerus,
            k + I < o.tractuum ? "," : "");
    }
    fputs("\n};\n\nconstans DuctusLittera ductus_litterae[] = {", f);
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        fprintf(f, "%s{ 0x%04Xu, %uu, %uu }%s", k % III == ZEPHYRUM
            ? "\n    " : " ", litterae[k].runa, litterae[k].primus,
            litterae[k].numerus, k + I < numerus ? "," : "");
    }
    fprintf(f, "\n};\n\nconstans i32 ductus_litterarum = %uu;\n",
        numerus);
}

integer
principale (
      integer   argc,
    character** argv)
{
    DuctusLittera  litterae[II * HIRAGANARUM];
          Piscina* piscina;
             FILE* f;
              i32  k;

    si (argc != III)
    {
        fprintf(stderr, "usage: ductus_generare KANJIVG_KANJI_DIR"
            " OUT.c\n");
        redde II;
    }
    piscina = piscina_generare_dynamicum("ductus_generare", M * M);
    per (k = ZEPHYRUM; k < II * HIRAGANARUM; k++)
    {
        i32 runa = HIRAGANA[k % HIRAGANARUM]
            + (k >= HIRAGANARUM ? KATAKANA : ZEPHYRUM);

        si (!_litteram_legere(argv[I], runa, &litterae[k], piscina))
        {
            fprintf(stderr, "ductus_generare: U+%04X fracta\n", runa);
            redde I;
        }
    }
    f = fopen(argv[II], "wb");
    si (!f)
    {
        fprintf(stderr, "ductus_generare: %s: non scribitur\n",
            argv[II]);
        redde I;
    }
    _scribere(f, litterae, II * HIRAGANARUM);
    fclose(f);
    imprimere("ductus_generare: litterae %u, tractus %u, puncta %u\n",
        II * HIRAGANARUM, o.tractuum, o.punctorum);
    piscina_destruere(piscina);
    redde ZEPHYRUM;
}
