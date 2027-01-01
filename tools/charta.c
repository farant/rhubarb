/* charta.c - insula ludi in CHARTAM MANU DUCTAM (charta_insulae.h):
 * imago ex tesseris composita, aut mensura tesserarum
 *
 * Usus: charta -imago VIA [-insula 0|1] [-gradus G] [-iter X,Z,X,Z,...]
 *              [-partes X0,Y0,X1,Y1] [-operarii N]
 *
 *   -insula    1 nova (ordinaria), 0 vetus (sine saxis suis)
 *   -gradus    1 charta in 3584 pixelis, 3 in 10752 (ordinarie 1)
 *   -iter      charta ex parte nota: via ambulata, unitates. Prope viam
 *              atramentum plenum; quod inde conspicitur tenue; cetera
 *              papyrus
 *   -partes    tesserae X0 .. X1 - 1, Y0 .. Y1 - 1 solae
 *   -operarii  0 sine filis; ordinarie nuclei minus unus. Exitus idem
 *
 * Codex exitus: 0 bene; 1 fractum; 2 usus.
 * Aedificatio in Windows: ./tools/windows/instrumentum_struere.sh
 * charta */
/* <aedilis obiectum="build/fabrica/provenientia/charta.c"/> */
#include "postulata_posix.h"
#include "latina.h"
#include "ambulator_mundi.h"
#include "ambulator_sedes.h"
#include "ambulator_silva.h"
#include "ambulator_viae.h"
#include "charta_insulae.h"
#include "charta_stilus.h"
#include "imago_opus.h"
#include "imago_png.h"
#include "opifices.h"
#include "orbis.h"
#include "orbis_insula.h"
#include "orbis_terrenum.h"
#include "piscina.h"
#include "provenientia.h"
#include "terrenum.h"
#include "terrenum_petra.h"
#include "terrenum_tofi_solum.h"
#include "terrenum_tofus.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

externus constans ProvenientiaRelatio provenientia_charta;

#define VIAE_PASSUS    40.0f
#define VIAE_MAXIMA    MM
#define LATUS_MAXIMUM  (CHARTA_GRADUS_MAXIMUS * CHARTA_TESSERAE_LATUS)

nomen structura {
    constans character* via;
                   s64  insula;
                   s32  gradus;
    constans character* iter;
                   s32  partes[IV];
                   s32  operarii;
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
                AmbulatorViae  viae;
                ChartaNotitia  notitia;
} Tabula;

/* ingressus operum */
nomen structura {
    constans ChartaConsilium* consilium;
      constans ChartaNotitia* notitia;
        constans ChartaSilva* silvae[CHARTA_VICINIA];
                         s32  tx;
                         s32  ty;
} Pensum;

interior vacuum
_horam (
    constans character* quid,
               clock_t* ante)
{
    clock_t nunc = clock();

    printf("charta: %s %ld ms\n", quid, (longus)((f64)(nunc - *ante)
        * 1000.0 / (f64)CLOCKS_PER_SEC));
    fflush(stdout);
    *ante = nunc;
}


/* ==================================================
 * Insula: ut ambulator eam facit
 * ================================================== */

interior b32
_insulam_parare (
    Tabula* t)
{
      constans character* vitium = NIHIL;
                     s32  latus;
     AmbulatorSedesMores  mores;

    t->datum   = ambulator_mundus_datum(ambulator_mundus_petitus(
        t->o.insula));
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
        fprintf(stderr, "charta: %s\n",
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
    /* insula sine viis adhuc charta est */
    si (   t->datum->ex_saxis
        && ambulator_vias_parare(&t->viae, t->piscina, t->orbis,
               &t->regio, latus, VERUM, "build/viae/insula.viae"))
    {
        (vacuum)ambulator_vias_regioni_dare(&t->viae, &t->regio);
    }
    redde VERUM;
}

/* iter in puncta aequalia, paulum errans ut pes hominis */
interior s32
_iter_legere (
           Tabula* t,
     ChartaFundus* fundus)
{
    constans character* p = t->o.iter;
             character* finis;
                   f32  prior[II];
                   s32  n     = ZEPHYRUM;
                   s32  viae  = ZEPHYRUM;

    dum (*p)
    {
        f32 x = (f32)strtod(p, &finis);
        f32 z;

        si (finis == p || *finis != ',')
        {
            frange;
        }
        p = finis + I;
        z = (f32)strtod(p, &finis);
        si (n++ > ZEPHYRUM)
        {
            f32 d_x = x - prior[ZEPHYRUM];
            f32 d_z = z - prior[I];
            f32 longa = (f32)sqrt((f64)(d_x * d_x + d_z * d_z)) + 0.01f;
            s32 m = (s32)(longa / VIAE_PASSUS) + I;
            s32 k;

            per (k = ZEPHYRUM; k < m && viae < VIAE_MAXIMA; k++)
            {
                f32 u = (f32)k / (f32)m;
                f32 e = (charta_strepitus(83, (f32)viae / 7.0f, 0.5f)
                    - 0.5f) * 240.0f * (f32)sin((f64)u * 3.14159265);

                (vacuum)charta_notitia_videre(fundus, &t->notitia,
                    prior[ZEPHYRUM] + d_x * u - d_z / longa * e,
                    prior[I] + d_z * u + d_x / longa * e);
                viae++;
            }
        }
        prior[ZEPHYRUM]  = x;
        prior[I]         = z;
        p                = *finis == ',' ? finis + I : finis;
    }
    redde viae;
}


/* ==================================================
 * Opera
 * ================================================== */

interior vacuum*
_silvam (
               constans vacuum* ingressus,
                       Piscina* piscina,
    constans OpificisContextus* contextus)
{
    constans Pensum* p = (constans Pensum*)ingressus;

    (vacuum)contextus;
    redde charta_silvam_facere(piscina, p->consilium, p->tx, p->ty);
}

interior vacuum*
_tesseram (
               constans vacuum* ingressus,
                       Piscina* piscina,
    constans OpificisContextus* contextus)
{
    constans Pensum* p = (constans Pensum*)ingressus;
              Imago* i = (Imago*)piscina_allocare(piscina,
                  magnitudo(Imago));

    (vacuum)contextus;
    si (i)
    {
        *i = charta_tesseram_facere(piscina, p->consilium, p->notitia,
            p->silvae, p->tx, p->ty);
    }
    redde i && i->pixela ? i : NIHIL;
}

interior vacuum
_imponere (
              Imago* tota,
     constans Imago* pars,
                s32  x,
                s32  y)
{
    i32 k;

    per (k = ZEPHYRUM; k < CHARTA_TESSERA; k++)
    {
        memcpy(tota->pixela + (((memoriae_index)y * CHARTA_TESSERA + k)
            * tota->latitudo + (memoriae_index)x * CHARTA_TESSERA) * IV,
            pars->pixela + (memoriae_index)k * CHARTA_TESSERA * IV,
            CHARTA_TESSERA * IV);
    }
}

/* silvae (aliquanto latius) deinde tesserae, per ordinem operum */
interior b32
_componere (
              Tabula* t,
            Opifices* o,
     ChartaConsilium* consilium,
               Imago* tota)
{
    hic_manens constans ChartaSilva* silvae[LATUS_MAXIMUM]
        [LATUS_MAXIMUM];
    hic_manens OpificisTessera  tesserae[LATUS_MAXIMUM * LATUS_MAXIMUM];
                           s32  n = charta_consilii_latus(consilium);
                           s32* q = t->o.partes;
                           s32  gyrus;
                           s32  k;
                           s32  arbores = ZEPHYRUM;

    per (gyrus = ZEPHYRUM; gyrus < II; gyrus++)
    {
        s32 missa = ZEPHYRUM;

        per (k = ZEPHYRUM; k < n * n; k++)
        {
            s32 metenda;

            per (; missa < n * n && missa < k + C; missa++)
            {
                   s32 x      = missa % n;
                   s32 y      = missa / n;
                   s32 margo  = gyrus == ZEPHYRUM ? I : ZEPHYRUM;
                Pensum p;
                   s32 j;

                tesserae[missa] = ZEPHYRUM;
                si (   x < q[ZEPHYRUM] - margo || x >= q[II] + margo
                    || y < q[I] - margo || y >= q[III] + margo)
                {
                    perge;
                }
                p.consilium  = consilium;
                p.notitia    = t->o.iter ? &t->notitia : NIHIL;
                p.tx         = x;
                p.ty         = y;
                per (j = ZEPHYRUM; j < (s32)CHARTA_VICINIA; j++)
                {
                    s32 a = x + j % III - I;
                    s32 b = y + j / III - I;

                    p.silvae[j] = a < ZEPHYRUM || b < ZEPHYRUM || a >= n
                        || b >= n ? NIHIL : silvae[b][a];
                }
                tesserae[missa] = opifices_mittere(o, gyrus == ZEPHYRUM
                    ? _silvam : _tesseram, &p, magnitudo(p), M * M);
                si (!tesserae[missa])
                {
                    redde FALSUM;
                }
            }
            metenda = k;
            si (tesserae[metenda])
            {
                 vacuum* exitus;
                Piscina* piscina;

                (vacuum)opifices_exspectare(o, tesserae[metenda],
                    ZEPHYRUM);
                si (   !opifices_metere(o, tesserae[metenda], &exitus,
                           &piscina)
                    || !exitus)
                {
                    redde FALSUM;
                }
                si (gyrus == ZEPHYRUM)
                {
                    /* piscina cum programmate vivit */
                    silvae[k / n][k % n] =
                        (constans ChartaSilva*)exitus;
                    arbores += charta_silvae_numerus(silvae[k / n][k
                        % n]);
                    perge;
                }
                _imponere(tota, (constans Imago*)exitus,
                    k % n - q[ZEPHYRUM], k / n - q[I]);
                piscina_destruere(piscina);
            }
        }
    }
    printf("charta: signa silvae %d\n", arbores);
    redde VERUM;
}

interior b32
_optiones_legere (
      integer   argc,
    character** argv,
     Optiones*  o)
{
    integer k;

    memset(o, ZEPHYRUM, magnitudo(*o));
    o->insula    = I;
    o->gradus    = I;
    o->operarii  = -I;
    per (k = I; k + I < argc; k += II)
    {
        constans character* valor = argv[k + I];

        si (strcmp(argv[k], "-imago") == ZEPHYRUM)
        {
            o->via = valor;
        }
        alioquin si (strcmp(argv[k], "-iter") == ZEPHYRUM)
        {
            o->iter = valor;
        }
        alioquin si (strcmp(argv[k], "-insula") == ZEPHYRUM)
        {
            o->insula = (s64)atoi(valor);
        }
        alioquin si (strcmp(argv[k], "-gradus") == ZEPHYRUM)
        {
            o->gradus = (s32)atoi(valor);
        }
        alioquin si (strcmp(argv[k], "-operarii") == ZEPHYRUM)
        {
            o->operarii = (s32)atoi(valor);
        }
        alioquin si (strcmp(argv[k], "-partes") == ZEPHYRUM)
        {
            integer p[IV];

            si (sscanf(valor, "%d,%d,%d,%d", &p[ZEPHYRUM], &p[I],
                &p[II],
                &p[III]) != IV)
            {
                redde FALSUM;
            }
            o->partes[ZEPHYRUM]  = (s32)p[ZEPHYRUM];
            o->partes[I]         = (s32)p[I];
            o->partes[II]        = (s32)p[II];
            o->partes[III]       = (s32)p[III];
        }
        alioquin
        {
            redde FALSUM;
        }
    }
    si (o->gradus < I || o->gradus > (s32)CHARTA_GRADUS_MAXIMUS)
    {
        redde FALSUM;
    }
    si (o->partes[II] == ZEPHYRUM)
    {
        o->partes[II] = o->partes[III] = o->gradus
            * CHARTA_TESSERAE_LATUS;
    }
    redde k == argc && o->via
        && (o->insula == ZEPHYRUM || o->insula == I)
        && o->partes[ZEPHYRUM] >= ZEPHYRUM && o->partes[I] >= ZEPHYRUM
        && o->partes[II] > o->partes[ZEPHYRUM]
        && o->partes[III] > o->partes[I]
        && o->partes[II] <= o->gradus * CHARTA_TESSERAE_LATUS
        && o->partes[III] <= o->gradus * CHARTA_TESSERAE_LATUS;
}

integer
principale (
      integer   argc,
    character** argv)
{
    hic_manens  Tabula  t;
               Piscina* p;
               clock_t  hora = clock();
            PngFructus  png;
                 Imago  imago;
            ChartaFons  fons;
          ChartaFundus* fundus;
       ChartaConsilium* consilium;
              Opifices* o;

    si (!_optiones_legere(argc, argv, &t.o))
    {
        fprintf(stderr, "usus: charta -imago VIA [-insula 0|1] [-gradus"
            " G] [-iter X,Z,...] [-partes X0,Y0,X1,Y1] [-operarii N]\n");
        redde II;
    }
    printf("charta: %s\n", provenientia_charta.commissum);
    p = piscina_generare_dynamicum("charta", (memoriae_index)64 * MXXIV
        * MXXIV);
    o = p ? opifices_creare(t.o.operarii, p) : NIHIL;
    si (!o)
    {
        redde I;
    }
    t.piscina = p;
    si (!_insulam_parare(&t))
    {
        redde I;
    }
    _horam("insula", &hora);
    fons.regio     = &t.regio;
    fons.orbis     = t.orbis;
    fons.semen     = t.datum->semen;
    fons.latus     = t.datum->latus;
    fons.abruptum  = NIHIL;
    fons.datum     = NIHIL;
    fundus         = charta_fundum_facere(p, &fons);
    _horam("fundus", &hora);
    consilium = charta_consilium_facere(p, fundus, t.o.gradus);
    _horam("consilium", &hora);
    si (!consilium)
    {
        fprintf(stderr, "charta: memoria deest\n");
        redde I;
    }
    charta_notitiam_vacare(&t.notitia);
    si (t.o.iter)
    {
        s32 n = _iter_legere(&t, fundus);

        printf("charta: via %d puncta\n", n);
        _horam("notitia", &hora);
    }
    imago = imago_creare((i32)((t.o.partes[II] - t.o.partes[ZEPHYRUM])
        * CHARTA_TESSERA), (i32)((t.o.partes[III] - t.o.partes[I])
        * CHARTA_TESSERA), 255, 255, 255, 255, p);
    si (!imago.pixela || !_componere(&t, o, consilium, &imago))
    {
        fprintf(stderr, "charta: tesserae defecerunt\n");
        redde I;
    }
    opifices_destruere(o);
    _horam("tesserae (tempus omnium operariorum)", &hora);
    png = imago_png_scribere_rgb(&imago, t.o.via, p);
    _horam("png", &hora);
    si (!png.successus)
    {
        fprintf(stderr, "charta: %s scribi non potest\n", t.o.via);
        redde I;
    }
    piscina_destruere(p);
    redde ZEPHYRUM;
}
