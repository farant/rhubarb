/* oppidum_situs.c - ubi oppida in insula nova stare possint: quaerere,
 * enumerare, in charta signare (oppidum_situs.h)
 *
 * Usus: oppidum_situs [-numerus N] [-spatium U] [-tantum N,N]
 *                     [-charta VIA -imago VIA]
 *
 *   -numerus  quot loca (ordinarie XII, summum XXVI)
 *   -spatium  unitates inter ea (ordinarie moribus)
 *   -tantum   numeri tabulae qui soli in charta signantur ("1,4,8"),
 *             denuo ab I numerati
 *   -charta   imago insulae totius (tools/charta.c, prospectus ordinarius)
 *             in qua loca numeris signantur; -imago exitus eius
 *
 * Insula, castella, castra, antra iidem sunt quos ambulator facit.
 * Codex exitus: 0 bene; 1 fractum; 2 usus. */
#include "postulata_posix.h"
#include "latina.h"
#include "ambulator_mundi.h"
#include "ambulator_sedes.h"
#include "ambulator_silva.h"
#include "antrum.h"
#include "castella_loca.h"
#include "castella_situs.h"
#include "castra.h"
#include "imago.h"
#include "imago_png.h"
#include "oppidum_situs.h"
#include "orbis.h"
#include "orbis_insulae_loca.h"
#include "orbis_terrenum.h"
#include "piscina.h"
#include "terrenum.h"
#include "terrenum_petra.h"
#include "terrenum_tofi_solum.h"
#include "terrenum_tofus.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define TENTORUM_MAXIMUM   MM
#define SITUUM_MAXIMUM     XXVI
/* radii operum, unitates: ipsa et terra ab eis mutata */
#define CASTELLI_RADIUS    150
#define CASTRORUM_RADIUS   XXX
#define ANTRI_RADIUS       XX
/* pars imaginis circa insulam (tools/charta.c) */
#define MARGO_MARIS        0.085f

nomen structura {
    constans character* charta;
    constans character* imago;
    constans character* tantum;
                   s32  numerus;
                   s32  spatium;
} Optiones;

nomen structura {
                        Piscina* piscina;
                       Optiones  o;
  constans AmbulatorMundusDatum* datum;
                    OrbisMundus  mundus;
                  TerrenumRegio  regio;
                  OrbisTerrenum* orbis;
                 TerrenumPetrae  petrae;
                  TerrenumTofus  tofus;
                     OrbisClima  clima;
                 AmbulatorSedes  sedes;
             OppidumSitusTentus  tenentur[TENTORUM_MAXIMUM];
                            s32  tentorum;
                   OppidumSitus  loca[SITUUM_MAXIMUM];
                            s32  locorum;
} Opus;

interior b32
_insulam_parare (
    Opus* t)
{
      constans character* vitium = NIHIL;
                     s32  latus;
     AmbulatorSedesMores  mores;

    t->datum   = ambulator_mundus_datum(ambulator_mundus_petitus(
        I));
    latus                            = t->datum->latus;
    t->mundus                        = orbis_mundus(t->datum->semen);
    t->mundus.formula.insulae_latus  = latus;
    t->regio   = ambulator_regio((i32)t->datum->semen,
        TERRENUM_PLAGA_PINETUM);
    t->orbis   = t->datum->ex_saxis
        ? orbis_terrenum_insulam_parare(t->piscina, &t->mundus,
              latus + latus / XVI * II, &t->regio, &vitium)
        : orbis_terrenum_parare(t->piscina, &t->mundus, latus,
              &t->regio, &vitium);
    si (!t->orbis)
    {
        fprintf(stderr, "oppidum_situs: %s\n",
            vitium ? vitium : "orbis deest");
        redde FALSUM;
    }
    t->regio.calor = (f32)t->datum->calor * 0.01f;
    si (t->datum->calor > ZEPHYRUM)
    {
        orbis_terrenum_clima_dare(t->orbis, &t->mundus, t->regio.calor,
            &t->clima, &t->regio);
    }
    si (t->datum->ex_saxis)
    {
        t->petrae           = terrenum_petrae_ordinariae(
            (i32)t->datum->semen);
        t->petrae.schistus  = 1.0f;
        t->tofus            = terrenum_tofus_ordinarius(
            (i32)t->datum->semen);
        (vacuum)orbis_terrenum_saxa_dare(t->orbis, &t->petrae,
            &t->tofus, &t->regio);
        terrenum_petrae_regioni_dare(&t->petrae, &t->regio);
        t->tofus.pars = 1.0f;
        terrenum_tofi_regioni_dare(&t->tofus, &t->regio);
    }
    mores = ambulator_sedes_mores_ordinarii(t->datum->semen, latus);
    (vacuum)ambulator_sedes_parare(&t->sedes, t->piscina, t->orbis,
        &mores, &t->regio);
    redde VERUM;
}

interior vacuum
_tentum_addere (
    Opus* t,
     f32  x,
     f32  z,
     s32  radius)
{
    si (t->tentorum < TENTORUM_MAXIMUM)
    {
        t->tenentur[t->tentorum].x       = (s32)floor((f64)x + 0.5);
        t->tenentur[t->tentorum].z       = (s32)floor((f64)z + 0.5);
        t->tenentur[t->tentorum].radius  = radius;
        t->tentorum++;
    }
}

/* castella, castra, antra totius insulae, deinde formae petrae */
interior vacuum
_opera_quaerere (
    Opus* t)
{
    CastellaLoca* loca   = castella_loca_creare(t->piscina, &t->regio);
     CastraMores  mores  = castra_mores_ordinarii();
             f32  semis  = (f32)(t->datum->latus * ORBIS_CELLA) * 0.5f;
             s32  numeri[III];
             s32  genus;
             s32  j;
             s32  k;

    per (genus = ZEPHYRUM; genus < III; genus++)
    {
        f32 latus = genus == ZEPHYRUM ? CASTELLA_SITUS_CELLA
            : genus == I ? CASTRA_CELLA : ANTRUM_CELLA;
        i32 sedes = genus == ZEPHYRUM ? (i32)TERRENUM_SEDES_CASTELLUM
            : genus == I ? (i32)TERRENUM_SEDES_CASTRA
            : (i32)TERRENUM_SEDES_ANTRUM;
        s32 n = (s32)ceil((f64)(semis / latus));

        numeri[genus] = -t->tentorum;
        per (j = -n; j < n; j++)
        {
            per (k = -n; k < n; k++)
            {
                constans TerrenumRegio* r = NIHIL;
                         CastellaSitus  situs;
                                Castra  castra;
                                Antrum  os;
                                   s32  c;

                si (!terrenum_sedes_licet(&t->regio, sedes, k, j))
                {
                    perge;
                }
                si (genus == ZEPHYRUM)
                {
                    si (castella_situs_quaerere(&t->regio, NIHIL, k, j,
                        &situs))
                    {
                        _tentum_addere(t, situs.x, situs.z,
                            CASTELLI_RADIUS);
                    }
                    perge;
                }
                /* castellum unum per vocatum struitur */
                per (c = ZEPHYRUM; c < XXXII && !r; c++)
                {
                    r = castella_loca_cellae(loca, &t->regio, latus, k,
                        j);
                }
                si (!r)
                {
                    perge;
                }
                si (   genus == I && castra_cellae((i64)t->datum->semen,
                    mores, r, k, j, &castra))
                {
                    _tentum_addere(t, castra.x, castra.z,
                        CASTRORUM_RADIUS);
                }
                si (   genus == II && antrum_cellae(
                    (i64)t->datum->semen, 1.0f, r, k, j, &os))
                {
                    _tentum_addere(t, os.x, os.z, ANTRI_RADIUS);
                }
            }
        }
        numeri[genus] += t->tentorum;
    }
    castella_loca_destruere(loca);
    per (k = ZEPHYRUM; k < t->orbis->locorum; k++)
    {
        constans OrbisInsulaLocus* l = &t->orbis->loca[k];
        f32 r = l->longitudo > l->latitudo ? l->longitudo : l->latitudo;

        _tentum_addere(t, l->x, l->z, (s32)(r * 0.5f) + XVI);
    }
    printf("castella %d, castra %d, antra %d, formae petrae %d\n",
        numeri[ZEPHYRUM], numeri[I], numeri[II], t->orbis->locorum);
}

interior s32
_altitudo (
    constans vacuum* datum,
                s32  x,
                s32  z)
{
    redde (s32)floor((f64)terrenum_altitudo_nuda(
        (constans TerrenumRegio*)datum, (f32)x, (f32)z)
        * (f64)OPPIDUM_SITUS_UNITAS + 0.5);
}

interior vacuum
_enumerare (
    constans Opus* t)
{
    s32 k;
    s32 v;

    printf(" n      x      z  dir pretium descen rupes fossio  aqua mare");
    per (v = ZEPHYRUM; v < (s32)OPPIDUM_VIRTUTES; v++)
    {
        printf(" %6s", oppidum_situs_virtutis_titulus(v));
    }
    printf("\n");
    per (k = ZEPHYRUM; k < t->locorum; k++)
    {
        constans OppidumSitus* l = &t->loca[k];

        printf("%2d %6d %6d  %3d  %4d   %5.1f %5.1f  %4.1f  %4d  %s ",
            k + I, l->x, l->z, l->directio, l->pretium,
            (f64)l->descensus / 64.0, (f64)l->rupes / 64.0,
            (f64)l->fossio / 64.0, l->aqua, l->mare ? "mare" : "   -");
        per (v = ZEPHYRUM; v < (s32)OPPIDUM_VIRTUTES; v++)
        {
            printf(" %6d", l->virtutes[v]);
        }
        printf("\n");
    }
}


/* ==================================================
 * Charta signata
 * ================================================== */

interior vacuum
_pixelum (
    Imago* m,
      s32  x,
      s32  y,
       i8  r,
       i8  g,
       i8  b)
{
    si (   x >= ZEPHYRUM && y >= ZEPHYRUM && x < (s32)m->latitudo
        && y < (s32)m->altitudo)
    {
        i8* p = m->pixela + ((memoriae_index)y * m->latitudo
            + (memoriae_index)x) * IV;

        p[ZEPHYRUM]  = r;
        p[I]         = g;
        p[II]        = b;
        p[III]       = 255;
    }
}

interior vacuum
_discum (
    Imago* m,
      s32  x,
      s32  y,
      s32  radius,
       i8  r,
       i8  g,
       i8  b)
{
    s32 i;
    s32 j;

    per (j = -radius; j <= radius; j++)
    {
        per (i = -radius; i <= radius; i++)
        {
            si (i * i + j * j <= radius * radius)
            {
                _pixelum(m, x + i, y + j, r, g, b);
            }
        }
    }
}

/* numerus albus, medius in puncto; cifrae III x V */
interior vacuum
_numerum (
    Imago* m,
      s32  x,
      s32  y,
      s32  numerus,
      s32  scala)
{
    hic_manens constans character* constans CIFRAE[X] = {
        "111101101101111", "010110010010111", "111001111100111",
        "111001111001111", "101101111001001", "111100111001111",
        "111100111101111", "111001010010010", "111101111101111",
        "111101111001111"
    };
    character textus[XVI];
          s32 n;
          s32 k;
          s32 i;

    sprintf(textus, "%d", numerus);
    n = (s32)strlen(textus);
    x -= (n * IV - I) * scala / II;
    y -= V * scala / II;
    per (k = ZEPHYRUM; k < n; k++)
    {
        per (i = ZEPHYRUM; i < XV * scala * scala; i++)
        {
            s32 a = i % (III * scala);
            s32 b = i / (III * scala);

            si (CIFRAE[textus[k] - '0'][b / scala * III + a / scala]
                == '1')
            {
                _pixelum(m, x + k * IV * scala + a, y + b, 255, 255,
                    255);
            }
        }
    }
}

interior b32
_chartam_signare (
    Opus* t)
{
    constans OrbisAqua* a   = t->orbis->aqua;
                   s32  x0  = a->latus;
                   s32  x1  = ZEPHYRUM;
                   s32  z0  = a->latus;
                   s32  z1  = ZEPHYRUM;
          ImagoFructus  lecta;
                 Imago  m;
                   f32  latus;
                   f32  scala;
                   f32  origo_x;
                   f32  origo_z;
                   s32  k;

    per (k = ZEPHYRUM; k < a->latus * a->latus; k++)
    {
        si (a->lacus[k] != ORBIS_MARE)
        {
            s32 c_x = k % a->latus;
            s32 c_z = k / a->latus;

            x0 = c_x < x0 ? c_x : x0;
            x1 = c_x > x1 ? c_x : x1;
            z0 = c_z < z0 ? c_z : z0;
            z1 = c_z > z1 ? c_z : z1;
        }
    }
    lecta = imago_caricare_ex_file(t->o.charta, t->piscina);
    si (!lecta.successus)
    {
        fprintf(stderr, "oppidum_situs: %s legi non potest\n",
            t->o.charta);
        redde FALSUM;
    }
    m        = lecta.imago;
    latus    = (f32)((x1 - x0 > z1 - z0 ? x1 - x0 : z1 - z0) + I)
        * (f32)ORBIS_CELLA / (1.0f - 2.0f * MARGO_MARIS);
    scala    = (f32)m.latitudo / latus;
    origo_x  = ((f32)(x0 + x1 + I) * 0.5f + (f32)a->x0)
        * (f32)ORBIS_CELLA - latus * 0.5f;
    origo_z  = ((f32)(z0 + z1 + I) * 0.5f + (f32)a->z0)
        * (f32)ORBIS_CELLA - latus * 0.5f;
    per (k = t->locorum - I; k >= ZEPHYRUM; k--)
    {
        constans OppidumSitus* l  = &t->loca[k];
        s32 u                     = (s32)m.latitudo / D;     /* VI ubi MMM pixela */
        s32 d_x;
        s32 d_z;
        s32 x;
        s32 y;
        s32 i;

        (vacuum)oppidum_situs_directio(l->directio, &d_x, &d_z);
        x = (s32)(((f32)l->x - origo_x) * scala);
        y = (s32)(((f32)l->z - origo_z) * scala);
        /* cauda: quo oppidum descendit */
        per (i = ZEPHYRUM; i <= XIII * u; i++)
        {
            s32 r = u * II - i / VII;

            _discum(&m, x + d_x * i / 1024, y + d_z * i / 1024,
                r < II ? II : r, 20, 40, 120);
        }
        _discum(&m, x, y, VIII * u, 255, 250, 235);
        _discum(&m, x, y, VII * u, 20, 40, 120);
        _numerum(&m, x, y, k + I, k + I > IX ? u * III / II : II * u);
    }
    redde imago_png_scribere_rgb(&m, t->o.imago, t->piscina).successus;
}

/* ex locis solum ea quorum numeri in indice sunt; FALSUM si index
 * pravus */
interior b32
_seligere (
    Opus* t)
{
    constans character* c        = t->o.tantum;
                   s32  servata  = ZEPHYRUM;
          OppidumSitus  electa[SITUUM_MAXIMUM];

    dum (*c)
    {
        character* finis;
           longus  n = strtol(c, &finis, X);

        si (   finis   == c || n < I || n > (longus)t->locorum
            || servata == SITUUM_MAXIMUM)
        {
            redde FALSUM;
        }
        electa[servata++]  = t->loca[n - I];
        c                  = *finis == ',' ? finis + I : finis;
    }
    memcpy(t->loca, electa, (memoriae_index)servata
        * magnitudo(OppidumSitus));
    t->locorum = servata;
    redde servata > ZEPHYRUM;
}

interior b32
_optiones_legere (
      integer   argc,
    character** argv,
     Optiones*  o)
{
    integer k;

    memset(o, ZEPHYRUM, magnitudo(*o));
    o->numerus = XII;
    per (k = I; k + I < argc; k += II)
    {
        si (strcmp(argv[k], "-numerus") == ZEPHYRUM)
        {
            o->numerus = (s32)atoi(argv[k + I]);
        }
        alioquin si (strcmp(argv[k], "-spatium") == ZEPHYRUM)
        {
            o->spatium = (s32)atoi(argv[k + I]);
        }
        alioquin si (strcmp(argv[k], "-tantum") == ZEPHYRUM)
        {
            o->tantum = argv[k + I];
        }
        alioquin si (strcmp(argv[k], "-charta") == ZEPHYRUM)
        {
            o->charta = argv[k + I];
        }
        alioquin si (strcmp(argv[k], "-imago") == ZEPHYRUM)
        {
            o->imago = argv[k + I];
        }
        alioquin
        {
            redde FALSUM;
        }
    }
    redde k == argc && o->numerus > ZEPHYRUM && o->numerus
        <= SITUUM_MAXIMUM && o->spatium >= ZEPHYRUM
        && !o->charta == !o->imago;
}

integer
principale (
      integer   argc,
    character** argv)
{
     hic_manens Opus t;
   OppidumSitusTerra terra;
   OppidumSitusMores mores = oppidum_situs_mores_ordinarii();
             clock_t hora;

    si (!_optiones_legere(argc, argv, &t.o))
    {
        fprintf(stderr, "usus: oppidum_situs [-numerus N] [-spatium U]"
            " [-tantum N,N] [-charta VIA -imago VIA]\n");
        redde II;
    }
    t.piscina = piscina_generare_dynamicum("oppidum_situs",
        (memoriae_index)64 * MXXIV * MXXIV);
    si (!t.piscina || !_insulam_parare(&t))
    {
        redde I;
    }
    _opera_quaerere(&t);
    terra.orbis     = t.orbis;
    terra.altitudo  = _altitudo;
    terra.datum     = &t.regio;
    si (t.o.spatium > ZEPHYRUM)
    {
        mores.spatium = t.o.spatium;
    }
    hora       = clock();
    t.locorum  = oppidum_situs_quaerere(t.piscina, &terra, &mores,
        t.tenentur, t.tentorum, t.loca, t.o.numerus);
    fprintf(stderr, "quaestio: %ld ms\n", (longus)((f64)(clock() - hora)
        * 1000.0 / (f64)CLOCKS_PER_SEC));
    _enumerare(&t);
    si (t.o.tantum && !_seligere(&t))
    {
        fprintf(stderr, "oppidum_situs: -tantum pravum\n");
        redde II;
    }
    si (t.o.charta && !_chartam_signare(&t))
    {
        redde I;
    }
    piscina_destruere(t.piscina);
    redde ZEPHYRUM;
}
