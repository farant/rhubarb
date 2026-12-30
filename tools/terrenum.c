/* terrenum.c - imago regionis generatae desuper
 * (project-specs/terrenum-spec.md VII). ADUMBRATIO gradus I.
 *
 * Usus: terrenum -imago VIA [-semen N] [-latus U] [-pixela P]
 *                [-stratum color|altitudo|clivus|silva]
 *                [-sine-rebus] [-sine-lineis]
 *                [-castella]
 *        terrenum -imago VIA -obliquus [-semen N] [-cx X] [-c_z Z]
 *                [-spatium U] [-gyrus G] [-declinatio G]
 *                [-passus U] [-pixela P] [-sine-rebus]
 *                [-vestita] [-schistus P] [-tofus P] [-sine-solo]
 *
 *   -obliquus    prospectus obliquus desuper (oculus sine
 *                perspectiva), solo in facies planas secto, cum
 *                personis (1.7 unitatum) ad mensuram
 *   -cx -c_z      punctum quod spectatur (ordinarium 128 128)
 *   -spatium     latitudo prospectus in unitatibus (ordinarium 96)
 *   -gyrus       quo oculus spectat, gradus a septentrione
 *   -declinatio  gradus deorsum (ordinarium 40)
 *   -passus      latus faciei soli (ordinarium 1)
 *   -vestita     rupes vestitae (terrenum_moles.h): moles cuiusque
 *                tesserae pingitur; tempus structionis et numerus
 *                triangulorum cuiusque imprimuntur
 *   -schistus P  pars P terrae (0 .. 1) schistus est, cetera granitum
 *                (terrenum_petra.h): plantas regit; in tabula solum
 *                caeruleum, arbores per petram numerantur; cum
 *                -vestita rupes quoque
 *   -tofus P     cum -vestita: pars P terrae (0 .. 1) tofus est
 *                (terrenum_tofus.h)
 *   -calor P     0 .. 1: regio calida, arbores circa mare medium
 *   -locus-tofi  mundus probationis: vallis | lingua | mons | cava
 *                (terrenum_tofi_loca.h)
 *   -sine-solo   solum non pingitur (moles sola)
 *
 *        terrenum -condere VOLUMEN [-titulus T] [-semen N]
 *                [-plaga P] [-latus U] [-passus U]
 *
 *   -condere  regionem ut LOCUM in volumen mundi scribit (statua
 *             una: solum, aqua, arbores, saxa), quem bin/ambulator
 *             legit; titulus ordinarius "terrenum"
 *   -semen    semen regionis (ordinarium I)
 *   -plaga    pinetum | palus (ordinarium pinetum); utrique
 *             modo servit
 *   -sine-minore  plaga minor (pratum, tumulus) non adhibetur
 *   -stratum minor  larva plagae minoris
 *   -latus    latus regionis in unitatibus (ordinarium CCLVI)
 *   -pixela   latus imaginis in pixelis (ordinarium MXXIV)
 *   -stratum  quid pingatur (ordinarium color)
 *
 * Septentrio sursum; x ad dextram, z deorsum.
 * Codex exitus: 0 bene; 1 fractum; 2 usus.
 *
 * Aedificatio: in Windows
 * ./tools/windows/instrumentum_struere.sh terrenum */
/* <aedilis obiectum="build/fabrica/provenientia/terrenum.c"/> */
#include "postulata_posix.h"
#include "latina.h"
#include "piscina.h"
#include "imago.h"
#include "imago_png.h"
#include "ambulator_silva.h"
#include "terrenum.h"
#include "castella_situs.h"
#include "muri.h"
#include "terrenum_statua.h"
#include "terrenum_moles.h"
#include "terrenum_tofi_loca.h"
#include "terrenum_tofi_solum.h"
#include "chorda.h"
#include "volumen.h"
#include "statua.h"
#include "statua_glb.h"
#include "statua_glb_scriptor.h"
#include "statuae_repositorium.h"
#include "mundus_solum.h"
#include "mundus.h"
#include "provenientia.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

externus constans ProvenientiaRelatio provenientia_terrenum;

#define LATUS_TESSERAE 32.0f
#define INTERVALLUM_LINEARUM 2.0f

enumeratio {
    STRATUM_COLOR = 0,
    STRATUM_ALTITUDO,
    STRATUM_CLIVUS,
    STRATUM_SILVA,
    STRATUM_MINOR
};

nomen structura {
    constans character* via;
                   i32  semen;
                   f32  latus;
                   i32  pixela;
                   i32  stratum;
                   b32  sine_rebus;
                   b32  sine_lineis;
                   i32  plaga;
                   b32  sine_minore;
                   b32  obliquus;
    constans character* condere;      /* via voluminis */
    constans character* titulus;
                   f32  centrum_x;
                   f32  centrum_z;
                   f32  spatium;      /* latitudo prospectus */
                   f32  gyrus;        /* gradus; 0 = ad septentrionem */
                   f32  declinatio;   /* gradus deorsum */
                   f32  passus;       /* latus faciei soli */
                   b32  vestita;      /* rupes vestitae (moles) */
                   f32  schistus;     /* cum -vestita: pars; < 0:
                                       * granitum solum */
                   f32  calor;        /* 0 frigida .. 1 calida */
                   f32  tofus;        /* idem; < 0: nullus */
     TerrenumTofiLocus* locus;         /* sedes loci tofi */
                   i32  locus_genus;  /* TERRENUM_TOFI_* */
                   b32  sine_solo;    /* cum -vestita: solum omissum */
                   b32  castella;     /* situs castellorum notati */
} Optiones;

/* regio locum monstrat dum programma vivit */
hic_manens TerrenumTofiLocus LOCUS_TOFI;

nomen structura {
    f32 x;
    f32 y;
    f32 z;
} Punctum;

nomen structura {
      Imago* imago;
        f32* profunditas;
    Punctum  centrum;
    Punctum  dexter;
    Punctum  sursum;
    Punctum  prorsus;
    Punctum  lux;
        f32  scala;       /* pixela per unitatem */
} Prospectus;

nomen structura {
    f32 r;
    f32 g;
    f32 b;
} Tinctura;

interior s32
usum_imprimere (vacuum)
{
    fprintf(stderr,
        "usus: terrenum -imago VIA [-semen N] [-latus U]"
        " [-pixela P]\n"
        "                [-stratum color|altitudo|clivus|silva]\n"
        "                [-sine-rebus] [-sine-lineis] [-castella]\n");
    redde II;
}

interior b32
_optiones_legere (
              integer   argc,
            character** argv,
             Optiones*  o)
{
    integer k;

    memset(o, ZEPHYRUM, magnitudo(*o));
    o->semen        = I;
    o->latus        = 256.0f;
    o->pixela       = MXXIV;
    o->centrum_x    = 128.0f;
    o->centrum_z    = 128.0f;
    o->spatium      = 96.0f;
    o->gyrus        = 30.0f;
    o->declinatio   = 40.0f;
    o->passus       = 1.0f;
    o->vestita      = FALSUM;
    o->schistus     = -1.0f;
    o->tofus        = -1.0f;
    o->locus        = &LOCUS_TOFI;
    o->locus_genus  = TERRENUM_TOFI_LOCORUM;
    o->sine_solo    = FALSUM;
    per (k = I; k < argc; k++)
    {
        constans character* valor = k + I < argc ? argv[k + I]
            : NIHIL;

        si (strcmp(argv[k], "-castella") == ZEPHYRUM)
        {
            o->castella = VERUM;
            perge;
        }
        si (strcmp(argv[k], "-sine-rebus") == ZEPHYRUM)
        {
            o->sine_rebus = VERUM;
            perge;
        }
        si (strcmp(argv[k], "-sine-minore") == ZEPHYRUM)
        {
            o->sine_minore = VERUM;
            perge;
        }
        si (   strcmp(argv[k], "-schistus") == ZEPHYRUM
            && k + I < argc)
        {
            k++;
            o->schistus = (f32)atof(argv[k]);
            perge;
        }
        si (strcmp(argv[k], "-locus-tofi") == ZEPHYRUM && k + I < argc)
        {
            k++;
            o->locus_genus = terrenum_tofi_locus_ex_titulo(argv[k]);
            si (o->locus_genus >= TERRENUM_TOFI_LOCORUM)
            {
                redde FALSUM;
            }
            perge;
        }
        si (strcmp(argv[k], "-calor") == ZEPHYRUM && k + I < argc)
        {
            k++;
            o->calor = (f32)atof(argv[k]);
            perge;
        }
        si (strcmp(argv[k], "-tofus") == ZEPHYRUM && k + I < argc)
        {
            k++;
            o->tofus = (f32)atof(argv[k]);
            perge;
        }
        si (strcmp(argv[k], "-vestita") == ZEPHYRUM)
        {
            o->vestita = VERUM;
            perge;
        }
        si (strcmp(argv[k], "-sine-solo") == ZEPHYRUM)
        {
            o->sine_solo = VERUM;
            perge;
        }
        si (strcmp(argv[k], "-obliquus") == ZEPHYRUM)
        {
            o->obliquus = VERUM;
            perge;
        }
        si (strcmp(argv[k], "-sine-lineis") == ZEPHYRUM)
        {
            o->sine_lineis = VERUM;
            perge;
        }
        si (!valor)
        {
            redde FALSUM;
        }
        si (strcmp(argv[k], "-imago") == ZEPHYRUM)
        {
            o->via = valor;
        }
        alioquin si (strcmp(argv[k], "-semen") == ZEPHYRUM)
        {
            o->semen = (i32)strtoul(valor, NIHIL, X);
        }
        alioquin si (strcmp(argv[k], "-latus") == ZEPHYRUM)
        {
            o->latus = (f32)atof(valor);
        }
        alioquin si (strcmp(argv[k], "-pixela") == ZEPHYRUM)
        {
            o->pixela = (i32)strtoul(valor, NIHIL, X);
        }
        alioquin si (strcmp(argv[k], "-plaga") == ZEPHYRUM)
        {
            i32 q;

            per (q = ZEPHYRUM; q < TERRENUM_PLAGAE_NUMERUS; q++)
            {
                si (strcmp(valor, terrenum_plagae_titulus(q))
                    == ZEPHYRUM)
                {
                    frange;
                }
            }
            si (q == TERRENUM_PLAGAE_NUMERUS)
            {
                redde FALSUM;
            }
            o->plaga = q;
        }
        alioquin si (strcmp(argv[k], "-condere") == ZEPHYRUM)
        {
            o->condere = valor;
        }
        alioquin si (strcmp(argv[k], "-titulus") == ZEPHYRUM)
        {
            o->titulus = valor;
        }
        alioquin si (strcmp(argv[k], "-cx") == ZEPHYRUM)
        {
            o->centrum_x = (f32)atof(valor);
        }
        alioquin si (strcmp(argv[k], "-c_z") == ZEPHYRUM)
        {
            o->centrum_z = (f32)atof(valor);
        }
        alioquin si (strcmp(argv[k], "-spatium") == ZEPHYRUM)
        {
            o->spatium = (f32)atof(valor);
        }
        alioquin si (strcmp(argv[k], "-gyrus") == ZEPHYRUM)
        {
            o->gyrus = (f32)atof(valor);
        }
        alioquin si (strcmp(argv[k], "-declinatio") == ZEPHYRUM)
        {
            o->declinatio = (f32)atof(valor);
        }
        alioquin si (strcmp(argv[k], "-passus") == ZEPHYRUM)
        {
            o->passus = (f32)atof(valor);
        }
        alioquin si (strcmp(argv[k], "-stratum") == ZEPHYRUM)
        {
            si (strcmp(valor, "color") == ZEPHYRUM)
            {
                o->stratum = STRATUM_COLOR;
            }
            alioquin si (strcmp(valor, "altitudo") == ZEPHYRUM)
            {
                o->stratum = STRATUM_ALTITUDO;
            }
            alioquin si (strcmp(valor, "clivus") == ZEPHYRUM)
            {
                o->stratum = STRATUM_CLIVUS;
            }
            alioquin si (strcmp(valor, "silva") == ZEPHYRUM)
            {
                o->stratum = STRATUM_SILVA;
            }
            alioquin si (strcmp(valor, "minor") == ZEPHYRUM)
            {
                o->stratum = STRATUM_MINOR;
            }
            alioquin
            {
                redde FALSUM;
            }
        }
        alioquin
        {
            redde FALSUM;
        }
        k++;
    }
    si (o->condere)
    {
        redde o->latus > 1.0f && o->passus >= 0.25f;
    }
    redde o->via != NIHIL && o->latus > 1.0f && o->pixela >= XVI
        && o->pixela <= 8192U && o->spatium > 1.0f
        && o->passus >= 0.25f && o->declinatio > 5.0f
        && o->declinatio < 89.0f;
}

interior Tinctura
_tinctura (
    f32 r,
    f32 g,
    f32 b)
{
    Tinctura t;

    t.r = r;
    t.g = g;
    t.b = b;
    redde t;
}

interior Tinctura
_miscere (
    Tinctura a,
    Tinctura b,
         f32 t)
{
    si (t < 0.0f)
    {
        t = 0.0f;
    }
    si (t > 1.0f)
    {
        t = 1.0f;
    }
    redde _tinctura(a.r + (b.r - a.r) * t, a.g + (b.g - a.g) * t,
        a.b + (b.b - a.b) * t);
}

interior i8
_octetus (
    f32 v)
{
    si (v <= 0.0f)
    {
        redde ZEPHYRUM;
    }
    si (v >= 255.0f)
    {
        redde (i8)255;
    }
    redde (i8)(v + 0.5f);
}

interior vacuum
_pixelum_ponere (
       Imago* imago,
         s32  x,
         s32  y,
    Tinctura  t)
{
    i8* p;

    si (   x < ZEPHYRUM || y < ZEPHYRUM || x >= (s32)imago->latitudo
        || y >= (s32)imago->altitudo)
    {
        redde;
    }
    p = imago->pixela + ((memoriae_index)y * imago->latitudo
        + (memoriae_index)x) * IV;
    p[ZEPHYRUM]  = _octetus(t.r);
    p[I]         = _octetus(t.g);
    p[II]        = _octetus(t.b);
    p[III]       = (i8)255;
}

/* discus plenus cum margine obscuro */
interior vacuum
_discum_pingere (
       Imago* imago,
         f32  cx,
         f32  cy,
         f32  radius,
    Tinctura  intus,
    Tinctura  margo)
{
    s32 x0 = (s32)(cx - radius) - I;
    s32 x1 = (s32)(cx + radius) + I;
    s32 y0 = (s32)(cy - radius) - I;
    s32 y1 = (s32)(cy + radius) + I;
    s32 x;
    s32 y;

    per (y = y0; y <= y1; y++)
    {
        per (x = x0; x <= x1; x++)
        {
            f32 dx  = (f32)x + 0.5f - cx;
            f32 dy  = (f32)y + 0.5f - cy;
            f32 d   = (f32)sqrt((f64)(dx * dx + dy * dy));

            si (d <= radius - 1.0f)
            {
                _pixelum_ponere(imago, x, y, intus);
            }
            alioquin si (d <= radius)
            {
                _pixelum_ponere(imago, x, y, margo);
            }
        }
    }
}

interior Tinctura
_ex_colore (
    constans f32* c)
{
    redde _tinctura(c[ZEPHYRUM], c[I], c[II]);
}

interior b32
_lata (
    constans TerrenumRegio* regio,
                       i32  arbor)
{
    constans TerrenumSpecies* s = terrenum_species(regio, arbor);

    redde s && s->lata;
}

/* species latae colore distinctae, ut petra eas regens appareat */
interior Tinctura
_color_speciei (
    constans TerrenumRegio* regio,
                       i32  arbor)
{
    constans character* t = terrenum_species(regio, arbor)->titulus;

    si (strcmp(t, "betula") == ZEPHYRUM)
    {
        redde _tinctura(240.0f, 240.0f, 226.0f);
    }
    si (strcmp(t, "acer") == ZEPHYRUM)
    {
        redde _tinctura(226.0f, 104.0f, 40.0f);
    }
    si (strcmp(t, "betula_lutea") == ZEPHYRUM)
    {
        redde _tinctura(236.0f, 196.0f, 56.0f);
    }
    redde _tinctura(150.0f, 190.0f, 70.0f);
}

interior TerrenumRegio
_regionem_parare (
    constans Optiones* o)
{
        hic_manens TerrenumPetrae petrae;
         hic_manens TerrenumTofus tofus;
    hic_manens TerrenumTofiFontes fontes;
                    TerrenumRegio regio = ambulator_regio(o->semen,
                        o->plaga);

    si (o->schistus >= 0.0f)
    {
        petrae           = terrenum_petrae_ordinariae(regio.semen);
        petrae.schistus  = o->schistus;
        terrenum_petrae_regioni_dare(&petrae, &regio);
    }
    regio.calor = o->calor;
    si (o->tofus >= 0.0f)
    {
        tofus       = terrenum_tofus_ordinarius(regio.semen);
        tofus.pars  = o->tofus;
        terrenum_tofi_regioni_dare(&tofus, &regio);
    }
    si (o->sine_minore)
    {
        regio.minorum_numerus = ZEPHYRUM;
    }
    si (   o->locus_genus < TERRENUM_TOFI_LOCORUM
        && !terrenum_tofi_locum_ponere(o->locus_genus, &regio,
               o->locus))
    {
        fprintf(stderr, "terrenum: locus tofi poni non potuit\n");
    }
    alioquin si (   o->locus_genus < TERRENUM_TOFI_LOCORUM
                 && regio.tofus.quota)
    {
        terrenum_tofi_fontes_dare(o->locus, &regio, &fontes);
    }
    redde regio;
}

/* color terrae ex altitudine et clivo, sine umbra */
interior Tinctura
_color_terrae (
    constans TerrenumColores* col,
                         f32  aqua,
                         f32  h,
                         f32  clivus)
{
    Tinctura saxum = _ex_colore(col->saxum);
    Tinctura t;
         f32 a = h - aqua;

    t = _miscere(_ex_colore(col->harena), _ex_colore(col->gramen),
        (a - 0.3f) / 0.7f);
    t = _miscere(t, _ex_colore(col->pratum), (a - 4.0f) / 6.0f);
    t = _miscere(t, _ex_colore(col->siccum), (a - 11.0f) / 5.0f);
    t = _miscere(t, saxum, (a - 17.0f) / 4.0f);
    t = _miscere(t, saxum, (clivus - 0.65f) / 0.35f);
    redde t;
}

/* colores florum: albus, flavus, roseus */
interior Tinctura
_color_floris (
    i32 k)
{
    si (k == I)
    {
        redde _tinctura(242.0f, 208.0f, 70.0f);
    }
    si (k == II)
    {
        redde _tinctura(230.0f, 122.0f, 164.0f);
    }
    redde _tinctura(246.0f, 242.0f, 232.0f);
}

/* tabula plagarum minorum: principalis cinerea, quaeque minor colore
 * suo, ponderibus mixta */
interior Tinctura
_pondera_tingere (
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z)
{
    hic_manens constans f32 COLORES[TERRENUM_MINORES_MAXIMAE + I][III]
        = {
        { 70.0f, 70.0f, 70.0f }, { 236.0f, 150.0f, 40.0f },
        { 60.0f, 200.0f, 220.0f }, { 226.0f, 80.0f, 200.0f },
        { 236.0f, 226.0f, 70.0f }
    };
         f32 pondera[TERRENUM_MINORES_MAXIMAE + I];
    Tinctura t = _tinctura(0.0f, 0.0f, 0.0f);
         i32 k;

    terrenum_pondera(regio, x, z, pondera);
    per (k = ZEPHYRUM; k <= TERRENUM_MINORES_MAXIMAE; k++)
    {
        t.r += pondera[k] * COLORES[k][ZEPHYRUM];
        t.g += pondera[k] * COLORES[k][I];
        t.b += pondera[k] * COLORES[k][II];
    }
    redde t;
}

interior b32
_pingere (

    constans Optiones* o,
              Piscina* piscina)
{
      TerrenumRegio  regio = _regionem_parare(o);
    TerrenumColores  col;
              Imago  imago;
                f32* altitudines;
    /* situs castellorum in tabula (-castella): primi formam humi in
     * regionem ponunt, omnes notantur */
 CastellaSitusLocus situs[LXIV];
                s32 situum  = ZEPHYRUM;
                i32 n       = o->pixela;
                f32 passus  = o->latus / (f32)n;
                f32 minima  = 1.0e9f;
                f32 maxima  = -1.0e9f;
    /* arbores per petram (0 granitum, I schistus) et speciem */
                i32 census[II][TERRENUM_ARBORES_MAXIMAE];
                i32 aquae       = ZEPHYRUM;
                i32 arbores     = ZEPHYRUM;
                i32 saxa        = ZEPHYRUM;
                i32 harundines  = ZEPHYRUM;
                i32 flores      = ZEPHYRUM;
                i32 tegmen[TERRENUM_MINORES_MAXIMAE + I];
                i32 specimina = ZEPHYRUM;
                i32 q;
                i32 x;
                i32 y;

    per (q = ZEPHYRUM; q <= TERRENUM_MINORES_MAXIMAE; q++)
    {
        tegmen[q] = ZEPHYRUM;
    }
    memset(census, ZEPHYRUM, magnitudo(census));
    imago.latitudo = n;
    imago.altitudo = n;
    imago.pixela   = (i8*)piscina_allocare(piscina,
        (memoriae_index)n * n * IV);
    /* margo unius pixeli circum, pro clivo in ora */
    altitudines = (f32*)piscina_allocare(piscina,
        (memoriae_index)(n + II) * (n + II) * magnitudo(f32));
    si (!imago.pixela || !altitudines)
    {
        redde FALSUM;
    }
    si (o->castella)
    {
        TerrenumRegio nuda = regio;
                  s32 a;
                  s32 b;
                  s32 a1;
                  s32 b1;

        castella_situs_cellam(o->latus - 1.0f, o->latus - 1.0f, &a1,
            &b1);
        per (b = ZEPHYRUM; b <= b1; b++)
        {
            per (a = ZEPHYRUM; a <= a1 && situum < LXIV; a++)
            {
                si (castella_situs_struere(piscina, &nuda, NIHIL, a, b,
                    &situs[situum]))
                {
                    si (situum < TERRENUM_FORMAE_MAXIMAE)
                    {
                        regio.formae[situum] = situs[situum].forma;
                    }
                    situum++;
                }
            }
        }
    }

    per (y = ZEPHYRUM; y < n + II; y++)
    {
        per (x = ZEPHYRUM; x < n + II; x++)
        {
            f32 w_x = ((f32)x - 0.5f) * passus;
            f32 w_z = ((f32)y - 0.5f) * passus;

            altitudines[(memoriae_index)y * (n + II) + x]
                = terrenum_altitudo(&regio, w_x, w_z);
        }
    }

    per (y = ZEPHYRUM; y < n; y++)
    {
        per (x = ZEPHYRUM; x < n; x++)
        {
            memoriae_index k = (memoriae_index)(y + I) * (n + II)
                + (x + I);
            f32 h  = altitudines[k];
            f32 dx = (altitudines[k + I] - altitudines[k - I])
                / (2.0f * passus);
            f32 d_z = (altitudines[k + (n + II)]
                - altitudines[k - (n + II)]) / (2.0f * passus);
                 f32 clivus  = (f32)sqrt((f64)(dx * dx + d_z * d_z));
                 f32 w_x     = ((f32)x + 0.5f) * passus;
                 f32 w_z     = ((f32)y + 0.5f) * passus;
            Tinctura t;

            si (h < minima)
            {
                minima = h;
            }
            si (h > maxima)
            {
                maxima = h;
            }
            si (h < regio.aqua)
            {
                aquae++;
            }

            /* tegmen plagarum: quartum quodque pixelum sufficit */
            si (x % IV == ZEPHYRUM && y % IV == ZEPHYRUM)
            {
                f32 pondera[TERRENUM_MINORES_MAXIMAE + I];
                i32 optima = ZEPHYRUM;

                terrenum_pondera(&regio, w_x, w_z, pondera);
                per (q = I; q <= regio.minorum_numerus; q++)
                {
                    si (pondera[q] > pondera[optima])
                    {
                        optima = q;
                    }
                }
                tegmen[optima]++;
                specimina++;
            }
            terrenum_colores(&regio, w_x, w_z, &col);
            si (o->stratum == STRATUM_ALTITUDO)
            {
                f32 v = (h + 12.0f) / 40.0f * 255.0f;

                t = _tinctura(v, v, v);
            }
            alioquin si (o->stratum == STRATUM_CLIVUS)
            {
                f32 v = clivus * 255.0f;

                t = _tinctura(v, v, v);
            }
            alioquin si (   o->stratum == STRATUM_SILVA
                         || o->stratum == STRATUM_MINOR)
            {
                f32 v = terrenum_silva(&regio, w_x, w_z) * 255.0f;

                t = _tinctura(v, v, v);
                si (o->stratum == STRATUM_MINOR)
                {
                    t = _pondera_tingere(&regio, w_x, w_z);
                }
            }
            alioquin si (h < regio.aqua)
            {
                t = _miscere(_ex_colore(col.aqua_vadosa),
                    _ex_colore(col.aqua_alta),
                    (regio.aqua - h) / 5.0f);
            }
            alioquin
            {
                /* lux a septentrione et occidente, desuper */
                f32 l      = (f32)sqrt((f64)(dx * dx + 1.0f
                    + d_z * d_z));
                f32 lux    = (0.52f * dx + 0.70f + 0.48f * d_z) / l;
                f32 umbra  = 0.40f + 0.85f * (lux < 0.0f ? 0.0f : lux);

                t = _color_terrae(&col, regio.aqua, h, clivus);
                t = _tinctura(t.r * umbra, t.g * umbra, t.b * umbra);
                si (!o->sine_lineis)
                {
                    f32 h_d  = altitudines[k + I];
                    f32 hi   = altitudines[k + (n + II)];
                    s32 a = (s32)floor((f64)(h
                        / INTERVALLUM_LINEARUM));
                    s32 b = (s32)floor((f64)(h_d
                        / INTERVALLUM_LINEARUM));
                    s32 c = (s32)floor((f64)(hi
                        / INTERVALLUM_LINEARUM));

                    si (a != b || a != c)
                    {
                        t = _tinctura(t.r * 0.80f, t.g * 0.80f,
                            t.b * 0.80f);
                    }
                }
            }
            /* orae tesserarum */
            si (!o->sine_lineis && o->stratum == STRATUM_COLOR)
            {
                f32 px   = ((f32)x + 1.0f) * passus;
                f32 p_z  = ((f32)y + 1.0f) * passus;

                si (   floor((f64)(px / LATUS_TESSERAE))
                       != floor((f64)(((f32)x * passus)
                           / LATUS_TESSERAE))
                    || floor((f64)(p_z / LATUS_TESSERAE))
                       != floor((f64)(((f32)y * passus)
                           / LATUS_TESSERAE)))
                {
                    t = _miscere(t, _tinctura(255.0f, 255.0f,
                        255.0f), 0.28f);
                }
            }
            /* schistus subter: solum caeruleum */
            si (regio.petra.quota)
            {
                t = _miscere(t, _tinctura(96.0f, 120.0f, 190.0f), 0.45f
                    * regio.petra.quota(regio.petra.datum, w_x, h,
                        w_z));
            }
            _pixelum_ponere(&imago, (s32)x, (s32)y, t);
        }
    }

    si (!o->sine_rebus && o->stratum == STRATUM_COLOR)
    {
        s32 cellae = (s32)(o->latus / TERRENUM_CELLA) + I;
        s32 cx;
        s32 c_z;

        per (c_z = ZEPHYRUM; c_z < cellae; c_z++)
        {
            per (cx = ZEPHYRUM; cx < cellae; cx++)
            {
                TerrenumRes res;

                si (!terrenum_res_cellae(&regio, cx, c_z, &res))
                {
                    perge;
                }
                si (res.genus == TERRENUM_RES_ARBOR)
                {
                    b32 in_schisto = regio.petra.quota
                        && regio.petra.quota(regio.petra.datum, res.x,
                            terrenum_altitudo(&regio, res.x, res.z),
                            res.z) >= 0.5f;

                    arbores++;
                    census[in_schisto][res.arbor]++;
                    _discum_pingere(&imago, res.x / passus,
                        res.z / passus,
                        (terrenum_species(&regio, res.arbor)->procul
                            ? 1.25f : 0.45f) * res.scala / passus
                            + 0.5f,
                        regio.petra.quota
                            && _lata(&regio, res.arbor)
                            ? _color_speciei(&regio, res.arbor)
                        : _lata(&regio, res.arbor)
                            ? _tinctura(104.0f, 152.0f, 60.0f)
                            : _tinctura(52.0f, 104.0f, 58.0f),
                        _lata(&regio, res.arbor)
                            ? _tinctura(56.0f, 92.0f, 40.0f)
                            : _tinctura(28.0f, 64.0f, 38.0f));
                }
                alioquin si (res.genus == TERRENUM_RES_FLOS)
                {
                    flores++;
                    _discum_pingere(&imago, res.x / passus,
                        res.z / passus, 0.3f / passus + 0.6f,
                        _color_floris(res.arbor),
                        _color_floris(res.arbor));
                }
                alioquin si (res.genus == TERRENUM_RES_HARUNDO)
                {
                    harundines++;
                    _discum_pingere(&imago, res.x / passus,
                        res.z / passus,
                        0.45f * res.scala / passus + 0.5f,
                        _tinctura(178.0f, 170.0f, 90.0f),
                        _tinctura(112.0f, 106.0f, 54.0f));
                }
                alioquin
                {
                    saxa++;
                    _discum_pingere(&imago, res.x / passus,
                        res.z / passus,
                        0.8f * res.scala / passus + 0.5f,
                        _tinctura(176.0f, 172.0f, 166.0f),
                        _tinctura(84.0f, 80.0f, 78.0f));
                }
            }
        }
    }

    /* castella: via cuiusque muri punctis rubris, centrum disco */
    per (q = ZEPHYRUM; (s32)q < situum; q++)
    {
        constans CastellaSitusLocus* l = &situs[q];
                                s32  opus;
                                s32  k;

        per (opus = ZEPHYRUM; opus < l->castellum->opera_numerus;
            opus++)
        {
            constans Murus* m = l->castellum->opera[opus].murus;

            per (k = ZEPHYRUM; k < m->loci; k++)
            {
                constans MuriLocus* p = &m->locus[ZEPHYRUM][k];

                _discum_pingere(&imago,
                    (l->situs.x + (f32)p->x) / passus,
                    (l->situs.z + (f32)p->z) / passus,
                    0.6f / passus + 0.9f,
                    _tinctura(214.0f, 48.0f, 40.0f),
                    _tinctura(214.0f, 48.0f, 40.0f));
            }
        }
        printf("castellum %s  cella %d,%d  centrum %.0f,%.0f  basis"
            " %.1f  aetas %d  discrepantia %.2f  radius %.0f%s\n",
            castella_genus_titulus(l->situs.genus), l->situs.cella_x,
            l->situs.cella_z, (f64)l->situs.x, (f64)l->situs.z,
            (f64)l->situs.basis, l->situs.aetas,
            (f64)l->situs.discrepantia, (f64)l->forma.radius,
            (s32)q < TERRENUM_FORMAE_MAXIMAE ? "" : "  (sine forma)");
    }

    si (!imago_png_scribere(&imago, o->via, piscina).successus)
    {
        fprintf(stderr, "terrenum: '%s' scribi non potest\n", o->via);
        redde FALSUM;
    }
    printf("semen %u  latus %.0f  altitudo %.1f .. %.1f  aqua %.0f%%"
        "  arbores %u  saxa %u\n", (insignatus)o->semen,
        (f64)o->latus, (f64)minima, (f64)maxima,
        100.0 * (f64)aquae / ((f64)n * (f64)n), (insignatus)arbores,
        (insignatus)saxa);
    per (q = ZEPHYRUM; q < regio.specierum; q++)
    {
        si (census[ZEPHYRUM][q] + census[I][q] > ZEPHYRUM)
        {
            printf(regio.petra.quota
                ? "  %-20s granitum %5u  schistus %5u\n"
                : "  %-20s %5u\n",
                terrenum_species(&regio, q)->titulus,
                (insignatus)census[ZEPHYRUM][q],
                (insignatus)census[I][q]);
        }
    }
    printf("plaga %s  harundines %u  flores %u\n",
        terrenum_plagae_titulus(regio.plaga),
        (insignatus)harundines, (insignatus)flores);
    printf("tegmen: principalis %.0f%%",
        100.0 * (f64)tegmen[ZEPHYRUM] / (f64)specimina);
    per (q = ZEPHYRUM; q < regio.minorum_numerus; q++)
    {
        printf("  %s %.0f%%", regio.minores[q].titulus,
            100.0 * (f64)tegmen[q + I] / (f64)specimina);
    }
    printf("\n");
    redde VERUM;
}


/* ==================================================
 * Prospectus obliquus
 * ================================================== */

interior Punctum
_punctum (
    f32 x,
    f32 y,
    f32 z)
{
    Punctum p;

    p.x = x;
    p.y = y;
    p.z = z;
    redde p;
}

interior f32
_productum (
    Punctum a,
    Punctum b)
{
    redde a.x * b.x + a.y * b.y + a.z * b.z;
}

/* triangulum facie plana, cum tabula profunditatis */
interior vacuum
_triangulum (
    Prospectus* p,
       Punctum  a,
       Punctum  b,
       Punctum  c,
      Tinctura  t)
{
    Punctum v[III];
        f32 sx[III];
        f32 sy[III];
        f32 sd[III];
    Punctum n;
        f32 l;
        f32 lux;
        f32 umbra;
        f32 area;
        s32 x0;
        s32 x1;
        s32 y0;
        s32 y1;
        s32 x;
        s32 y;
        s32 k;
        s32 lat = (s32)p->imago->latitudo;
        s32 alt = (s32)p->imago->altitudo;

    v[ZEPHYRUM] = a;
    v[I] = b;
    v[II] = c;
    n.x = (b.y - a.y) * (c.z - a.z) - (b.z - a.z) * (c.y - a.y);
    n.y = (b.z - a.z) * (c.x - a.x) - (b.x - a.x) * (c.z - a.z);
    n.z = (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
    l = (f32)sqrt((f64)_productum(n, n));
    si (l < 1.0e-9f)
    {
        redde;
    }
    /* normalis ad oculum versa */
    si (_productum(n, p->prorsus) > 0.0f)
    {
        l = -l;
    }
    lux    = _productum(n, p->lux) / l;
    umbra  = 0.42f + 0.75f * (lux < 0.0f ? 0.0f : lux);
    t      = _tinctura(t.r * umbra, t.g * umbra, t.b * umbra);

    per (k = ZEPHYRUM; k < III; k++)
    {
        Punctum d = _punctum(v[k].x - p->centrum.x,
            v[k].y - p->centrum.y, v[k].z - p->centrum.z);

        sx[k] = (f32)lat * 0.5f + p->scala * _productum(d, p->dexter);
        sy[k] = (f32)alt * 0.5f - p->scala * _productum(d, p->sursum);
        sd[k] = _productum(d, p->prorsus);
    }
    area = (sx[I] - sx[ZEPHYRUM]) * (sy[II] - sy[ZEPHYRUM])
        - (sy[I] - sy[ZEPHYRUM]) * (sx[II] - sx[ZEPHYRUM]);
    si (area > -1.0e-6f && area < 1.0e-6f)
    {
        redde;
    }
    x0 = x1 = (s32)sx[ZEPHYRUM];
    y0 = y1 = (s32)sy[ZEPHYRUM];
    per (k = I; k < III; k++)
    {
        si ((s32)sx[k] < x0)
        { x0 = (s32)sx[k];
        }
        si ((s32)sx[k] > x1)
        { x1 = (s32)sx[k];
        }
        si ((s32)sy[k] < y0)
        { y0 = (s32)sy[k];
        }
        si ((s32)sy[k] > y1)
        { y1 = (s32)sy[k];
        }
    }
    x0--;
    y0--;
    x1++;
    y1++;
    si (x0 < ZEPHYRUM)
    { x0 = ZEPHYRUM;
    }
    si (y0 < ZEPHYRUM)
    { y0 = ZEPHYRUM;
    }
    si (x1 >= lat)
    { x1 = lat - I;
    }
    si (y1 >= alt)
    { y1 = alt - I;
    }

    per (y = y0; y <= y1; y++)
    {
        per (x = x0; x <= x1; x++)
        {
            f32 px = (f32)x + 0.5f;
            f32 py = (f32)y + 0.5f;
            f32 w0 = ((sx[I] - px) * (sy[II] - py)
                - (sy[I] - py) * (sx[II] - px)) / area;
            f32 w1 = ((sx[II] - px) * (sy[ZEPHYRUM] - py)
                - (sy[II] - py) * (sx[ZEPHYRUM] - px)) / area;
                       f32 w2 = 1.0f - w0 - w1;
                       f32 d;
            memoriae_index locus;

            si (w0 < 0.0f || w1 < 0.0f || w2 < 0.0f)
            {
                perge;
            }
            d     = w0 * sd[ZEPHYRUM] + w1 * sd[I] + w2 * sd[II];
            locus = (memoriae_index)y * (memoriae_index)lat
                + (memoriae_index)x;
            si (d < p->profunditas[locus])
            {
                p->profunditas[locus] = d;
                _pixelum_ponere(p->imago, x, y, t);
            }
        }
    }
}

/* conus sine fundo: sex latera */
interior vacuum
_conus (
    Prospectus* p,
           f32  x,
           f32  y0,
           f32  z,
           f32  radius,
           f32  y1,
      Tinctura  t)
{
    s32 k;

    per (k = ZEPHYRUM; k < VI; k++)
    {
        f32 a0 = (f32)k * 1.0472f;
        f32 a1 = (f32)(k + I) * 1.0472f;

        _triangulum(p,
            _punctum(x + radius * (f32)cos((f64)a0), y0,
                z + radius * (f32)sin((f64)a0)),
            _punctum(x + radius * (f32)cos((f64)a1), y0,
                z + radius * (f32)sin((f64)a1)),
            _punctum(x, y1, z), t);
    }
}

/* arca: latera quattuor et tectum */
interior vacuum
_arca (
    Prospectus* p,
           f32  x,
           f32  y0,
           f32  z,
           f32  dx,
           f32  y1,
           f32  d_z,
      Tinctura  t)
{
    Punctum a = _punctum(x - dx, y0, z - d_z);
    Punctum b = _punctum(x + dx, y0, z - d_z);
    Punctum c = _punctum(x + dx, y0, z + d_z);
    Punctum d = _punctum(x - dx, y0, z + d_z);
    Punctum e = _punctum(x - dx, y1, z - d_z);
    Punctum f = _punctum(x + dx, y1, z - d_z);
    Punctum g = _punctum(x + dx, y1, z + d_z);
    Punctum h = _punctum(x - dx, y1, z + d_z);

    _triangulum(p, a, b, f, t);
    _triangulum(p, a, f, e, t);
    _triangulum(p, b, c, g, t);
    _triangulum(p, b, g, f, t);
    _triangulum(p, c, d, h, t);
    _triangulum(p, c, h, g, t);
    _triangulum(p, d, a, e, t);
    _triangulum(p, d, e, h, t);
    _triangulum(p, e, f, g, t);
    _triangulum(p, e, g, h, t);
}

interior vacuum
_arborem_pingere (
    Prospectus* p,
           f32  x,
           f32  y,
           f32  z,
           f32  s)
{
    _arca(p, x, y, z, 0.18f * s, y + 1.3f * s, 0.18f * s,
        _tinctura(110.0f, 82.0f, 58.0f));
    _conus(p, x, y + 1.0f * s, z, 1.45f * s, y + 3.2f * s,
        _tinctura(58.0f, 118.0f, 64.0f));
    _conus(p, x, y + 2.3f * s, z, 1.05f * s, y + 4.6f * s,
        _tinctura(70.0f, 134.0f, 72.0f));
}

interior vacuum
_saxum_pingere (
    Prospectus* p,
           f32  x,
           f32  y,
           f32  z,
           f32  s)
{
         f32 r       = 0.8f * s;
    Tinctura t       = _tinctura(168.0f, 164.0f, 158.0f);
     Punctum summum  = _punctum(x + 0.2f * r, y + 0.85f * r, z);
     Punctum imum    = _punctum(x, y - 0.3f * r, z);
     Punctum latera[IV];
         s32 k;

    latera[ZEPHYRUM]  = _punctum(x + r, y + 0.2f * r, z + 0.1f * r);
    latera[I]         = _punctum(x - 0.1f * r, y + 0.3f * r, z + r);
    latera[II]        = _punctum(x - r, y + 0.15f * r, z - 0.2f * r);
    latera[III]       = _punctum(x + 0.2f * r, y + 0.25f * r, z - r);
    per (k = ZEPHYRUM; k < IV; k++)
    {
        _triangulum(p, latera[k], latera[(k + I) % IV], summum, t);
        _triangulum(p, latera[k], latera[(k + I) % IV], imum, t);
    }
}

/* arbor foliis latis: truncus et corona rhombi forma */
interior vacuum
_arborem_latam_pingere (
    Prospectus* p,
           f32  x,
           f32  y,
           f32  z,
           f32  s)
{
    _arca(p, x, y, z, 0.20f * s, y + 1.8f * s, 0.20f * s,
        _tinctura(96.0f, 78.0f, 60.0f));
    _conus(p, x, y + 2.5f * s, z, 1.7f * s, y + 1.2f * s,
        _tinctura(84.0f, 132.0f, 56.0f));
    _conus(p, x, y + 2.5f * s, z, 1.7f * s, y + 4.3f * s,
        _tinctura(110.0f, 160.0f, 66.0f));
}

/* harundines: tres calami tenues */
interior vacuum
_harundinem_pingere (
    Prospectus* p,
           f32  x,
           f32  y,
           f32  z,
           f32  s)
{
    Tinctura t = _tinctura(170.0f, 166.0f, 84.0f);

    _conus(p, x, y, z, 0.13f, y + 2.0f * s, t);
    _conus(p, x + 0.35f, y, z + 0.2f, 0.11f, y + 1.6f * s, t);
    _conus(p, x - 0.25f, y, z + 0.3f, 0.11f, y + 1.8f * s, t);
}

/* persona 1.7 unitatum alta */
interior vacuum
_personam_pingere (
    Prospectus* p,
           f32  x,
           f32  y,
           f32  z)
{
    _arca(p, x, y, z, 0.20f, y + 0.80f, 0.13f,
        _tinctura(52.0f, 60.0f, 110.0f));
    _arca(p, x, y + 0.80f, z, 0.27f, y + 1.40f, 0.16f,
        _tinctura(226.0f, 52.0f, 44.0f));
    _arca(p, x, y + 1.40f, z, 0.15f, y + 1.70f, 0.15f,
        _tinctura(240.0f, 204.0f, 170.0f));
}

interior vacuum
_faciem_soli (
                Prospectus* p,
    constans TerrenumRegio* regio,
                   Punctum  a,
                   Punctum  b,
                   Punctum  c)
{
    f32 nx   = (b.y - a.y) * (c.z - a.z) - (b.z - a.z) * (c.y - a.y);
    f32 ny   = (b.z - a.z) * (c.x - a.x) - (b.x - a.x) * (c.z - a.z);
    f32 n_z  = (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
    f32 clivus;

    TerrenumColores col;

    si (ny < 0.0f)
    {
        ny = -ny;
    }
    clivus = ny > 1.0e-6f
        ? (f32)sqrt((f64)(nx * nx + n_z * n_z)) / ny : 10.0f;
    terrenum_colores(regio, (a.x + b.x + c.x) / 3.0f,
        (a.z + b.z + c.z) / 3.0f, &col);
    _triangulum(p, a, b, c, _color_terrae(&col, regio->aqua,
        (a.y + b.y + c.y) / 3.0f, clivus));
}

/* color trianguli tofi; NIHIL: petra alia */
interior constans Tinctura*
_tofi_tinctus (
    constans TerrenumMolesReticulum* moles,
                                i32  q)
{
    hic_manens constans Tinctura COLORES[TERRENUM_TOFUS_GENERA] = {
        { 214.0f, 160.0f, 98.0f }, { 236.0f, 202.0f, 146.0f },
        { 226.0f, 186.0f, 126.0f }, { 240.0f, 222.0f, 178.0f }
    };

    redde moles->genera && moles->genera[q] >= TERRENUM_MOLES_TOFUS
        ? &COLORES[moles->genera[q] - TERRENUM_MOLES_TOFUS] : NIHIL;
}

interior b32
_obliquum_pingere (
    constans Optiones* o,
              Piscina* piscina)
{
              TerrenumRegio  regio = _regionem_parare(o);
                 Prospectus  p;
                      Imago  imago;
                        f32* altitudines;
                        f32  gyrus  = o->gyrus * 0.0174533f;
                        f32  decl   = o->declinatio * 0.0174533f;
                        f32  sg     = (f32)sin((f64)gyrus);
                        f32  cg     = (f32)cos((f64)gyrus);
                        f32  sd     = (f32)sin((f64)decl);
                        f32  cd     = (f32)cos((f64)decl);
                        f32  semi;
                        f32  x0;
                        f32  z0;
                        i32  n;
                        i32  ix;
                        i32  i_z;
             memoriae_index  k;
             memoriae_index  pixela;
    hic_manens constans f32  PERSONAE[IV][II] = {
        { 0.0f, 0.0f }, { 0.16f, 0.07f }, { -0.20f, -0.10f },
        { 0.05f, -0.22f }
    };

    imago.latitudo  = o->pixela;
    imago.altitudo  = o->pixela * V / VIII;
    pixela          = (memoriae_index)imago.latitudo * imago.altitudo;
    imago.pixela    = (i8*)piscina_allocare(piscina, pixela * IV);
    p.profunditas = (f32*)piscina_allocare(piscina,
        pixela * magnitudo(f32));

    /* area soli: satis ut angulos imaginis impleat */
    semi  = o->spatium * (0.5f + 0.32f / sd) + 4.0f;
    n     = (i32)(2.0f * semi / o->passus) + I;
    x0    = o->centrum_x - semi;
    z0    = o->centrum_z - semi;
    altitudines = (f32*)piscina_allocare(piscina,
        (memoriae_index)(n + I) * (n + I) * magnitudo(f32));
    si (!imago.pixela || !p.profunditas || !altitudines)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < pixela; k++)
    {
        imago.pixela[k * IV]        = (i8)214;
        imago.pixela[k * IV + I]    = (i8)226;
        imago.pixela[k * IV + II]   = (i8)235;
        imago.pixela[k * IV + III]  = (i8)255;
        p.profunditas[k]            = 1.0e30f;
    }

    p.imago = &imago;
    p.scala = (f32)imago.latitudo / o->spatium;
    p.centrum = _punctum(o->centrum_x,
        terrenum_altitudo(&regio, o->centrum_x, o->centrum_z),
        o->centrum_z);
    si (p.centrum.y < regio.aqua)
    {
        p.centrum.y = regio.aqua;
    }
    /* gyrus 0: oculus ad septentrionem (-z) spectat */
    p.dexter   = _punctum(cg, 0.0f, sg);
    p.prorsus  = _punctum(sg * cd, -sd, -cg * cd);
    p.sursum   = _punctum(sg * sd, cd, -cg * sd);
    p.lux      = _punctum(-0.52f, 0.70f, -0.48f);

    per (i_z = ZEPHYRUM; i_z <= n; i_z++)
    {
        per (ix = ZEPHYRUM; ix <= n; ix++)
        {
            altitudines[(memoriae_index)i_z * (n + I) + ix]
                = terrenum_altitudo(&regio, x0 + (f32)ix * o->passus,
                    z0 + (f32)i_z * o->passus);
        }
    }
    per (i_z = ZEPHYRUM; i_z < n; i_z++)
    {
        per (ix = ZEPHYRUM; ix < n; ix++)
        {
            memoriae_index q    = (memoriae_index)i_z * (n + I) + ix;
                       f32 xa   = x0 + (f32)ix * o->passus;
                       f32 z_a  = z0 + (f32)i_z * o->passus;
                       f32 xb   = xa + o->passus;
                       f32 z_b  = z_a + o->passus;
            memoriae_index r    = q + (n + I);
                   Punctum a = _punctum(xa, altitudines[q],
                       z_a);
                   Punctum b = _punctum(xb, altitudines[q + I],
                       z_a);
                   Punctum c = _punctum(xb, altitudines[r + I],
                       z_b);
                   Punctum d = _punctum(xa, altitudines[r],
                       z_b);
                       f32 minima = a.y;

            si (b.y < minima)
            { minima = b.y;
            }
            si (c.y < minima)
            { minima = c.y;
            }
            si (d.y < minima)
            { minima = d.y;
            }

            si (!o->sine_solo)
            {
                _faciem_soli(&p, &regio, a, b, c);
                _faciem_soli(&p, &regio, a, c, d);
            }
            si (minima < regio.aqua)
            {
                TerrenumColores col;
                       Tinctura t;

                terrenum_colores(&regio, xa, z_a, &col);
                t = _miscere(_ex_colore(col.aqua_vadosa),
                    _ex_colore(col.aqua_alta),
                    (regio.aqua - (a.y + b.y + c.y + d.y) * 0.25f)
                        / 5.0f);

                a.y = b.y = c.y = d.y = regio.aqua;
                _triangulum(&p, a, b, c, t);
                _triangulum(&p, a, c, d, t);
            }
        }
    }

    /* rupes vestitae: moles cuiusque tesserae quae aream tangit */
    si (o->vestita)
    {
        s32 t_x0 = (s32)floor((f64)(x0 / LATUS_TESSERAE));
        s32 t_z0 = (s32)floor((f64)(z0 / LATUS_TESSERAE));
        s32 t_x1 = (s32)floor((f64)((x0 + 2.0f * semi)
            / LATUS_TESSERAE));
        s32 t_z1 = (s32)floor((f64)((z0 + 2.0f * semi)
            / LATUS_TESSERAE));
        s32 tx;
        s32 t_z;
        s32 tesserae   = ZEPHYRUM;
        s32 vestitae   = ZEPHYRUM;
        i32 triangula  = ZEPHYRUM;
        f64 summa_ms   = 0.0;
        f64 maxima_ms  = 0.0;
        /* tabula censoria: area secundum clivum faciei (erecta
         * ultra LX gradus, obliqua XX .. LX, plana infra XX; prona
         * deorsum spectat) et cellulae sublatae */
                   f64 areae[IV]       = { 0.0, 0.0, 0.0, 0.0 };
                   f64 erecta_angulus  = 0.0;
                   i32 remotae         = ZEPHYRUM;
                   i32 tenues          = ZEPHYRUM;
                   i32 pendentes       = ZEPHYRUM;
        TerrenumPetrae petrae = terrenum_petrae_ordinariae(
            regio.semen);
        TerrenumMolesForma forma = terrenum_moles_forma_ordinaria();
        TerrenumTofus tofus = terrenum_tofus_ordinarius(regio.semen);

        si (o->tofus >= 0.0f)
        {
            tofus.pars   = o->tofus;
            forma.tofus  = &tofus;
        }
        si (o->schistus >= 0.0f)
        {
            petrae.schistus  = o->schistus;
            forma.petrae     = &petrae;
            printf("schistus: inclinatio %.0f, directio %.0f\n",
                (f64)petrae.inclinatio, (f64)petrae.directio);
        }

        per (t_z = t_z0; t_z <= t_z1; t_z++)
        {
            per (tx = t_x0; tx <= t_x1; tx++)
            {
                TerrenumMolesReticulum moles;
                               clock_t initium = clock();
                                   f64 ms;
                                   i32 q;

                si (!terrenum_molem_struere(&regio,
                    (f32)tx * LATUS_TESSERAE, (f32)t_z * LATUS_TESSERAE,
                    LATUS_TESSERAE, &forma, piscina, &moles))
                {
                    fprintf(stderr, "terrenum: moles tesserae %d %d"
                        " strui non potuit\n", (integer)tx,
                        (integer)t_z);
                    redde FALSUM;
                }
                ms = 1000.0 * (f64)(clock() - initium)
                    / (f64)CLOCKS_PER_SEC;
                tesserae++;
                si (moles.triangula < I)
                {
                    perge;
                }
                vestitae++;
                summa_ms   += ms;
                maxima_ms  = ms > maxima_ms ? ms : maxima_ms;
                triangula  += moles.triangula;
                remotae    += moles.remotae;
                tenues     += moles.tenues;
                pendentes  += moles.pendentes;
                printf("  tessera %d %d: %.0f ms, triangula %u,"
                    " puncta %u, cellulae %u (prominentes %u)\n",
                    (integer)tx, (integer)t_z, ms,
                    (insignatus)moles.triangula,
                    (insignatus)moles.puncta,
                    (insignatus)moles.cellulae,
                    (insignatus)moles.prominentes);
                per (q = ZEPHYRUM; q < moles.triangula; q++)
                {
                    constans StereometriaVector* t = moles.anguli
                        + q * III;
                    StereometriaVector n = stereometria_crux(
                        stereometria_subtrahere(t[I], t[ZEPHYRUM]),
                        stereometria_subtrahere(t[II], t[ZEPHYRUM]));
                    f64 area = 0.5 * (f64)stereometria_longitudo(n);
                    f64 sursum = area > 1.0e-9
                        ? (f64)n.y / (2.0 * area) : 0.0;

                    si (sursum < -0.34)
                    {
                        areae[III] += area;
                    }
                    alioquin si (sursum < 0.5)
                    {
                        areae[ZEPHYRUM] += area;
                        erecta_angulus += area * (90.0
                            - asin(sursum) * 57.29578);
                    }
                    alioquin si (sursum < 0.94)
                    {
                        areae[I] += area;
                    }
                    alioquin
                    {
                        areae[II] += area;
                    }

                    _triangulum(&p,
                        _punctum(t[ZEPHYRUM].x, t[ZEPHYRUM].y,
                            t[ZEPHYRUM].z),
                        _punctum(t[I].x, t[I].y, t[I].z),
                        _punctum(t[II].x, t[II].y, t[II].z),
                        _tofi_tinctus(&moles, q) ? *_tofi_tinctus(
                            &moles, q)
                        : !moles.genera || moles.genera[q]
                                == TERRENUM_MOLES_GRANITUM
                            ? _tinctura(moles.genera ? 196.0f : 150.0f,
                                moles.genera ? 176.0f : 146.0f,
                                moles.genera ? 160.0f : 140.0f)
                            : moles.genera[q] == TERRENUM_MOLES_VENA
                                ? _tinctura(226.0f, 214.0f, 204.0f)
                            : moles.genera[q] == TERRENUM_MOLES_LAMINA
                                ? _tinctura(140.0f, 146.0f, 156.0f)
                                : _tinctura(100.0f, 105.0f, 114.0f));
                }
            }
        }
        printf("moles: tesserae %d, vestitae %d, triangula %u,"
            " media %.0f ms, maxima %.0f ms\n", (integer)tesserae,
            (integer)vestitae, (insignatus)triangula,
            vestitae > ZEPHYRUM ? summa_ms / (f64)vestitae : 0.0,
            maxima_ms);
        {
            f64 tota = areae[ZEPHYRUM] + areae[I] + areae[II]
                + areae[III];

            si (tota > 0.0)
            {
                printf("census: area %.0f; erecta %.0f%% (angulus"
                    " medius %.0f), obliqua %.0f%%, plana %.0f%%,"
                    " prona %.0f%%; sublatae: orae %u, tenues %u,"
                    " pendentes %u\n", tota,
                    100.0 * areae[ZEPHYRUM] / tota,
                    areae[ZEPHYRUM] > 0.0
                        ? erecta_angulus / areae[ZEPHYRUM] : 0.0,
                    100.0 * areae[I] / tota, 100.0 * areae[II] / tota,
                    100.0 * areae[III] / tota, (insignatus)remotae,
                    (insignatus)tenues, (insignatus)pendentes);
            }
        }
    }

    si (!o->sine_rebus)
    {
        s32 cella_x0  = (s32)floor((f64)(x0 / TERRENUM_CELLA));
        s32 cella_z0  = (s32)floor((f64)(z0 / TERRENUM_CELLA));
        s32 cellae    = (s32)(2.0f * semi / TERRENUM_CELLA) + II;
        s32 cx;
        s32 c_z;

        per (c_z = cella_z0; c_z < cella_z0 + cellae; c_z++)
        {
            per (cx = cella_x0; cx < cella_x0 + cellae; cx++)
            {
                TerrenumRes res;
                        f32 y;

                si (!terrenum_res_cellae(&regio, cx, c_z, &res))
                {
                    perge;
                }
                y = terrenum_altitudo(&regio, res.x, res.z);
                si (   res.genus == TERRENUM_RES_ARBOR
                    && _lata(&regio, res.arbor))
                {
                    _arborem_latam_pingere(&p, res.x, y, res.z,
                        res.scala);
                }
                alioquin si (res.genus == TERRENUM_RES_ARBOR)
                {
                    _arborem_pingere(&p, res.x, y, res.z, res.scala);
                }
                alioquin si (res.genus == TERRENUM_RES_FLOS)
                {
                    _conus(&p, res.x, y, res.z, 0.20f,
                        y + 0.5f * res.scala,
                        _color_floris(res.arbor));
                }
                alioquin si (res.genus == TERRENUM_RES_HARUNDO)
                {
                    _harundinem_pingere(&p, res.x, y, res.z,
                        res.scala);
                }
                alioquin
                {
                    _saxum_pingere(&p, res.x, y, res.z, res.scala);
                }
            }
        }
    }

    /* personae ad mensuram */
    per (k = ZEPHYRUM; k < IV; k++)
    {
        f32 dx   = PERSONAE[k][ZEPHYRUM] * o->spatium;
        f32 d_z  = PERSONAE[k][I] * o->spatium;
        f32 x    = o->centrum_x + dx * cg - d_z * sg;
        f32 z    = o->centrum_z + dx * sg + d_z * cg;
        f32 y    = terrenum_altitudo(&regio, x, z);

        si (y >= regio.aqua - 0.4f)
        {
            _personam_pingere(&p, x, y, z);
        }
    }

    si (!imago_png_scribere(&imago, o->via, piscina).successus)
    {
        fprintf(stderr, "terrenum: '%s' scribi non potest\n", o->via);
        redde FALSUM;
    }
    printf("semen %u  centrum %.0f %.0f  spatium %.0f  gyrus %.0f"
        "  declinatio %.0f  passus %.2f\n", (insignatus)o->semen,
        (f64)o->centrum_x, (f64)o->centrum_z, (f64)o->spatium,
        (f64)o->gyrus, (f64)o->declinatio, (f64)o->passus);
    redde VERUM;
}


/* ==================================================
 * Condere: regio ut locus in volumen
 * ================================================== */

interior b32
_condere (
    constans Optiones* o,
              Piscina* piscina)
{
         TerrenumRegio  regio = _regionem_parare(o);
    constans character* titulus = o->titulus ? o->titulus
        : "terrenum";
           chorda  tituli[TERRENUM_STATUAE_NODI];
           Statua* statua;
    StatuaFructus  relecta;
      MundusSolum* solum;
          Volumen* volumen;
           chorda  octeti;
              i32  gressibiles = ZEPHYRUM;
              i32  k;
              f32  x = 0.0f;
              f32  z = 0.0f;
              b32  bene;

    statua = terrenum_statuam_struere(&regio, 0.0f, 0.0f, o->latus,
        o->passus, piscina);
    si (!statua)
    {
        fprintf(stderr, "terrenum: statua strui non potest\n");
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < TERRENUM_STATUAE_NODI; k++)
    {
        tituli[k] = chorda_ex_literis(
            terrenum_statuae_nodi_titulus(k), piscina);
    }
    octeti = statua_glb_scribere(statua, tituli, piscina);
    si (!octeti.datum)
    {
        fprintf(stderr, "terrenum: GLB scribi non potest\n");
        redde FALSUM;
    }
    /* relegitur ut mundus eam leget: tabula gressus inde */
    relecta = statua_glb_legere(octeti, piscina);
    si (!relecta.successus)
    {
        fprintf(stderr, "terrenum: GLB scriptum relegi non potest\n");
        redde FALSUM;
    }
    solum = mundus_solum_struere(relecta.statua, piscina);
    si (!solum)
    {
        fprintf(stderr, "terrenum: tabula gressus strui non potest\n");
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < solum->latitudo * solum->altitudo; k++)
    {
        si (solum->genera[k] == MUNDUS_SOLUM_GRESSIBILE)
        {
            gressibiles++;
        }
    }
    bene = mundus_solum_initium(solum, MUNDUS_CORPORIS_RADIUS, &x, &z);

    volumen = volumen_aperire_aut_creare(piscina, o->condere);
    si (!volumen)
    {
        fprintf(stderr, "terrenum: volumen '%s' aperiri non potest\n",
            o->condere);
        redde FALSUM;
    }
    si (!statuae_addere_generis(volumen,
        chorda_ex_literis(titulus, piscina), octeti,
        STATUAE_GENUS_LOCUS))
    {
        fprintf(stderr, "terrenum: volumen locum recusavit\n");
        volumen_claudere(volumen);
        redde FALSUM;
    }
    volumen_claudere(volumen);
    printf("locus '%s' in %s: plaga %s  semen %u  latus %.0f\n",
        titulus, o->condere, terrenum_plagae_titulus(regio.plaga),
        (insignatus)o->semen, (f64)o->latus);
    printf("  triangula %u  octeti GLB %u  tabula %u x %u"
        "  gressibiles %u (%.0f%%)\n",
        (insignatus)(statua->indicum / III),
        (insignatus)octeti.mensura, (insignatus)solum->latitudo,
        (insignatus)solum->altitudo, (insignatus)gressibiles,
        100.0 * (f64)gressibiles
            / ((f64)solum->latitudo * (f64)solum->altitudo));
    si (bene)
    {
        printf("  initium %.1f %.1f\n", (f64)x, (f64)z);
    }
    alioquin
    {
        printf("  INITIUM NULLUM: persona nusquam stare potest\n");
    }
    redde VERUM;
}

s32
principale (

      integer   argc,
    character** argv)
{
    Optiones  optiones;
     Piscina* piscina;
         b32  bene;

    si (provenientia_respondere((s32)argc, argv,
        &provenientia_terrenum))
    {
        redde ZEPHYRUM;
    }
    si (!_optiones_legere(argc, argv, &optiones))
    {
        redde usum_imprimere();
    }
    piscina = piscina_generare_dynamicum("terrenum",
        (memoriae_index)256 * MXXIV * MXXIV);
    si (!piscina)
    {
        fprintf(stderr, "terrenum: memoria deest\n");
        redde I;
    }
    bene = optiones.condere ? _condere(&optiones, piscina)
        : optiones.obliquus ? _obliquum_pingere(&optiones, piscina)
        : _pingere(&optiones, piscina);
    piscina_destruere(piscina);
    redde bene ? ZEPHYRUM : I;
}
