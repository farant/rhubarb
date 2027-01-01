/* scansio_iudicare.c - parietes sine via ascensus in formis genitis
 * quaerere (scansio.h) et sumptum metiri
 *
 * Usus: scansio_iudicare [-libera] [-solum] [-spatium U] [-parietes N]
 *                        [-vestigium X Z]
 *                        FORMA.glb ...
 *
 * Formae omnes locum unum faciunt (ut partes oppidi). Ante parietem
 * quemque qui a humo surgit scansor ponitur et SURSUM tantum tendit;
 * numeratur quantum parietis ascenderit.
 *
 *   -libera    saxum: ubique prehendi potest
 *   -spatium   inter loca probata (ordinarium II unitates)
 *   -parietes  quot pessimi nominentur (ordinarium XII)
 *   -solum       forma proxima sola ubique prehensibilis est
 *   -optimi N   N ascensus altissimi qui summum attigerunt, ut scansor
 *              -initium eos legit
 *   -vestigium X Z  ascensus ab hoc loco (ut supra nominato) per
 *              tempora describitur
 *
 * Exitus: 0 bene; 1 forma illegibilis; 2 usus.
 */

/* <aedilis obiectum="build/fabrica/provenientia/scansio_iudicare.c"/> */

#include "postulata_posix.h"
#include "latina.h"
#include "filum.h"
#include "piscina.h"
#include "provenientia.h"
#include "scansio.h"
#include "scansio_ansae.h"
#include "statua_glb.h"
#include "statua_mensura.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

externus constans ProvenientiaRelatio provenientia_scansio_iudicare;

#define FORMAE_MAXIMAE   64
#define LOCI_MAXIMI      20000
#define GRADUS           (1.0f / 60.0f)
#define GRADUS_MAXIMI    3600
#define SINE_PROFECTU    300       /* gradus: haeret */
#define ALTITUDO_MINIMA  2.4f      /* humiliora manu superantur */
#define ALTITUDO_FINIS   40.0f

#define ADDERE(a, b)  stereometria_addere((a), (b))
#define PER(a, k)     stereometria_scalare((a), (k))

nomen structura {
    StereometriaVector humus;
    StereometriaVector foras;
                   f32 altitudo;    /* parietis */
                   f32 ascensus;    /* pedum supra humum */
                   b32 stetit;      /* in summo aut in gradu lato */
                   f32 proxima;     /* ansa proxima supra manus */
                   i32 forma;
} Locus;

nomen structura {
    f64 summa_us;
    f64 maximus_us;
    f64 lentissimi_us;     /* scansor unus, medium */
    i32 gradus;
} Sumptus;

interior f64
_microsecunda (
    clock_t ab)
{
    redde (f64)(clock() - ab) * 1000000.0 / (f64)CLOCKS_PER_SEC;
}

interior f32
_altitudo_parietis (
    constans ScansioFacies* f,
        StereometriaVector  humus,
        StereometriaVector  foras)
{
    f32 h;
    f32 summa = 0.0f;

    per (h = 0.5f; h < ALTITUDO_FINIS; h += 0.5f)
    {
        ScansioTactus t;

        si (scansio_radium_mittere(f, ADDERE(humus, ADDERE(PER(foras,
            0.5f), stereometria_vector(0.0f, h, 0.0f))), PER(foras,
            -1.0f), 1.8f, &t))
        {
            summa = h;
        }
        alioquin si (h - summa > 1.2f)
        {
            frange;
        }
    }
    redde summa;
}

/* punctum in solido? facies prima, quocumque spectetur, a tergo est */
interior b32
_intra_solidum (
    constans ScansioFacies* f,
        StereometriaVector  locus)
{
    hic_manens constans f32 VIAE[V][III] = {
        { 0.0f, 1.0f, 0.0f }, { 0.71f, 0.0f, 0.71f },
        { -0.71f, 0.0f, 0.71f }, { 0.71f, 0.0f, -0.71f },
        { -0.71f, 0.0f, -0.71f }
    };
    i32 terga = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < V; k++)
    {
        ScansioTactus t;

        si (   scansio_radium_mittere(f, locus, stereometria_vector(
                VIAE[k][ZEPHYRUM], VIAE[k][I], VIAE[k][II]), 60.0f, &t)
            && !t.adversa)
        {
            terga++;
        }
    }
    redde terga >= II;
}

/* loca ante parietes ubi stari potest, in craticula ne repetantur */
interior i32
_loca_quaerere (
    constans ScansioFacies* f,
            constans f32*   fines,
                       f32  spatium,
                     Locus* loca)
{
    i32 n = ZEPHYRUM;
    f32 x;
    f32 z;

    per (x = fines[ZEPHYRUM]; x <= fines[I]; x += spatium)
    {
        per (z = fines[II]; z <= fines[III]; z += spatium)
        {
            f32 y = fines[V] + 1.0f;
            i32 strata;

            /* per strata deorsum: sub ponte quoque statur */
            per (strata = ZEPHYRUM; strata < VIII; strata++)
            {
                 ScansioTactus t;
                 ScansioTactus r;
                           i32 d;

                si (!scansio_radium_mittere(f, stereometria_vector(x, y,
                    z), stereometria_vector(0.0f, -1.0f, 0.0f), 400.0f,
                    &t))
                {
                    frange;
                }
                y = t.locus.y - 0.05f;
                si (   !t.adversa || t.normalis.y < 0.75f
                    || scansio_radium_mittere(f, ADDERE(t.locus,
                        stereometria_vector(0.0f, 0.1f, 0.0f)),
                        stereometria_vector(0.0f, 1.0f, 0.0f), 2.1f,
                        &r))
                {
                    perge;
                }
                per (d = ZEPHYRUM; d < VIII && n < LOCI_MAXIMI; d++)
                {
                    f32 a = (f32)d * STEREOMETRIA_PI / 4.0f;
                    StereometriaVector ad = stereometria_vector(
                        (f32)sin((f64)a), 0.0f, (f32)cos((f64)a));
                    StereometriaVector foras;
                         ScansioTactus m;
                         ScansioTactus h;
                                   f32 altitudo;

                    si (   !scansio_radium_mittere(f, ADDERE(t.locus,
                               stereometria_vector(0.0f, 1.24f, 0.0f)),
                               ad, spatium * 0.75f, &m)
                        || !m.adversa || m.normalis.y > 0.5f
                        || m.normalis.y < -0.5f)
                    {
                        perge;
                    }
                    foras = stereometria_normalizare(
                        stereometria_vector(m.normalis.x, 0.0f,
                        m.normalis.z));
                    /* radius unus per parietem: is qui eum fere recte
                     * petit */
                    si (stereometria_productum(foras, ad) > -0.92f)
                    {
                        perge;
                    }
                    si (   !scansio_radium_mittere(f, ADDERE(m.locus,
                            PER(foras, 0.45f)), stereometria_vector(
                            0.0f, -1.0f, 0.0f), 2.2f, &h)
                        || h.normalis.y < 0.75f)
                    {
                        perge;
                    }
                    si (_intra_solidum(f, ADDERE(h.locus,
                        stereometria_vector(0.0f, 1.3f, 0.0f))))
                    {
                        perge;
                    }
                    altitudo = _altitudo_parietis(f, h.locus, foras);
                    si (altitudo < ALTITUDO_MINIMA)
                    {
                        perge;
                    }
                    loca[n].humus     = h.locus;
                    loca[n].foras     = foras;
                    loca[n].altitudo  = altitudo;
                    loca[n].forma     = m.forma;
                    n++;
                }
            }
        }
    }
    redde n;
}

/* quam alte supra manus ansa proxima muri sit; -I: nulla */
interior f32
_ansa_proxima (
    constans ScansioFacies* f,
            constans Locus* l,
                       f32  manus)
{
    constans ScansioAnsa* ansae;
      StereometriaVector  dextra = stereometria_crux(
          stereometria_vector(0.0f, 1.0f, 0.0f), l->foras);
                     i32 indices[1024];
                     f32 proxima = -1.0f;
                     f32 h;

    ansae = scansio_ansae(f, NIHIL);
    per (h = 0.0f; h < l->altitudo + 1.0f && proxima < 0.0f; h += 1.0f)
    {
        StereometriaVector centrum = l->humus;
                       i32 n;
                       i32 k;

        centrum.y = manus + h;
        n = scansio_ansas_quaerere(f, centrum, 2.2f, indices,
            1024u);
        per (k = ZEPHYRUM; k < n; k++)
        {
            constans ScansioAnsa* q = &ansae[indices[k]];
              StereometriaVector  d = stereometria_subtrahere(q->locus,
                  l->humus);
                             f32 y = q->locus.y - manus;

            si (   y > 0.3f
                && fabs((f64)stereometria_productum(d, dextra)) < 1.5
                && stereometria_productum(q->foras, l->foras) > 0.3f
                && (proxima < 0.0f || y < proxima))
            {
                proxima = y;
            }
        }
    }
    redde proxima;
}

interior vacuum
_ascendere (
    constans ScansioFacies* f,
                     Locus* l,
                   Sumptus* sumptus,
                       b32  vestigium)
{
         Scansor s;
    ScansorIussa iussa;
             f64 summa = 0.0;
             i32 g;
             i32 profectus  = ZEPHYRUM;
             f32 ab;

    memset(&iussa, ZEPHYRUM, magnitudo(iussa));
    iussa.sursum = 1.0f;
    scansor_initiare(&s, f);
    ab = l->humus.y + s.corpus.statura;
    scansor_ponere(&s, ADDERE(l->humus, stereometria_vector(0.0f,
        s.corpus.statura, 0.0f)), l->foras);
    l->ascensus  = 0.0f;
    l->stetit    = FALSUM;
    per (g = ZEPHYRUM; g < GRADUS_MAXIMI; g++)
    {
        clock_t initium = clock();
            f64 us;

        scansor_gradi(&s, &iussa, GRADUS);
        us                   = _microsecunda(initium);
        si (vestigium && g % 15u == ZEPHYRUM)
        {
            printf("    %4u %-20s %.2f %.2f %.2f  facing %.2f %.2f  "
                "hands %.2f %.2f\n", (insignatus)g,
                scansor_status_titulus(s.status), (f64)s.pectus.x,
                (f64)s.pectus.y, (f64)s.pectus.z, (f64)s.foras.x,
                (f64)s.foras.z, (f64)s.membra[ZEPHYRUM].locus.y,
                (f64)s.membra[I].locus.y);
        }
        summa               += us;
        sumptus->maximus_us  = us > sumptus->maximus_us ? us
            : sumptus->maximus_us;
        si (   s.status != SCANSOR_CADIT && s.status != SCANSOR_SALIT
            && s.pectus.y - ab > l->ascensus + 0.1f)
        {
            l->ascensus  = s.pectus.y - ab;
            profectus    = g;
        }
        si (g - profectus > SINE_PROFECTU)
        {
            frange;
        }
    }
    l->stetit          = s.status == SCANSOR_STAT;
    l->proxima = _ansa_proxima(f, l, s.status == SCANSOR_STAT
        ? s.pectus.y + 0.4f : s.membra[ZEPHYRUM].locus.y
        > s.membra[I].locus.y ? s.membra[ZEPHYRUM].locus.y
        : s.membra[I].locus.y);
    sumptus->summa_us  += summa;
    sumptus->gradus    += g;
    summa              /= (f64)(g ? g : I);
    sumptus->lentissimi_us = summa > sumptus->lentissimi_us ? summa
        : sumptus->lentissimi_us;
}

interior integer
_locos_comparare (
    constans vacuum* a,
    constans vacuum* b)
{
    constans Locus* p = (constans Locus*)a;
    constans Locus* q = (constans Locus*)b;
               f32  d = (p->altitudo - p->ascensus) - (q->altitudo
                   - q->ascensus);

    redde d > 0.0f ? -I : d < 0.0f ? I : ZEPHYRUM;
}

interior vacuum
_fines_addere (
    constans Statua* statua,
                f32* fines,
            Piscina* piscina)
{
    StereometriaMatrix* matrices = (StereometriaMatrix*)
        piscina_allocare_ordinatum(piscina,
            (memoriae_index)(statua->nodorum + I)
            * magnitudo(StereometriaMatrix), VIII);
    StatuaMensura c;

    statua_positura(statua, -I, 0.0f, matrices);
    si (!statua_mensuram_capere(statua, matrices, &c))
    {
        redde;
    }

    fines[ZEPHYRUM]  = c.minimum.x < fines[ZEPHYRUM] ? c.minimum.x
        : fines[ZEPHYRUM];
    fines[I]    = c.maximum.x > fines[I] ? c.maximum.x : fines[I];
    fines[II]   = c.minimum.z < fines[II] ? c.minimum.z : fines[II];
    fines[III]  = c.maximum.z > fines[III] ? c.maximum.z : fines[III];
    fines[IV]   = c.minimum.y < fines[IV] ? c.minimum.y : fines[IV];
    fines[V]    = c.maximum.y > fines[V] ? c.maximum.y : fines[V];
}

interior b32
_in_summo (
    constans Locus* l)
{
    redde l->ascensus > l->altitudo - 1.3f;
}

interior vacuum
_per_formas (
     constans Locus* loca,
                i32  n)
{
    i32 f;
    i32 k;

    per (f = ZEPHYRUM; f < FORMAE_MAXIMAE; f++)
    {
        i32 totum = ZEPHYRUM;
        i32 summo = ZEPHYRUM;

        per (k = ZEPHYRUM; k < n; k++)
        {
            si (loca[k].forma == f)
            {
                totum++;
                summo += _in_summo(&loca[k]) ? I : ZEPHYRUM;
            }
        }
        si (totum > ZEPHYRUM)
        {
            printf("  model %2u: %4u walls, %5.1f%% to the top\n",
                (insignatus)(f + I), (insignatus)totum, 100.0
                * (f64)summo / (f64)totum);
        }
    }
}

interior vacuum
_referre (
               Locus* loca,
                 i32  n,
    constans Sumptus* sumptus,
                 i32  parietes)
{
    i32 summo  = ZEPHYRUM;
    i32 medio  = ZEPHYRUM;
    i32 imo    = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < n; k++)
    {
        si (_in_summo(&loca[k]))
        {
            summo++;
        }
        alioquin si (loca[k].ascensus > 1.5f)
        {
            medio++;
        }
        alioquin
        {
            imo++;
        }
    }
    printf("walls tried %u: to the top %u (%.1f%%), part of the way %u,"
        " not off the ground %u\n", (insignatus)n, (insignatus)summo,
        n ? 100.0 * (f64)summo / (f64)n : 0.0, (insignatus)medio,
        (insignatus)imo);
    _per_formas(loca, n);
    printf("one climber, one step: %.1f us on average, %.1f us for the "
        "slowest climb, %.0f us at worst (%u steps)\n",
        sumptus->gradus ? sumptus->summa_us / (f64)sumptus->gradus
        : 0.0, sumptus->lentissimi_us, sumptus->maximus_us,
        (insignatus)sumptus->gradus);
    qsort(loca, (size_t)n, magnitudo(Locus), _locos_comparare);
    per (k = ZEPHYRUM; k < n && k < parietes; k++)
    {
        si (_in_summo(&loca[k]))
        {
            frange;
        }
        printf("  %8.2f %7.2f %8.2f  facing %5.2f %5.2f  wall %5.1f  "
            "climbed %5.1f  next edge +%.1f%s\n", (f64)loca[k].humus.x,
            (f64)loca[k].humus.y, (f64)loca[k].humus.z,
            (f64)loca[k].foras.x, (f64)loca[k].foras.z,
            (f64)loca[k].altitudo, (f64)loca[k].ascensus,
            (f64)loca[k].proxima,
            loca[k].stetit ? "  (stands on a ledge)" : "");
    }
}

interior vacuum
_optimos_referre (
    Locus* loca,
      i32  n,
      i32  optimi)
{
    ScansorCorpus corpus;
              i32 i;
              i32 k;

    scansor_corpus_ordinarium(&corpus);
    per (i = ZEPHYRUM; i < optimi; i++)
    {
        Locus* l = NIHIL;

        per (k = ZEPHYRUM; k < n; k++)
        {
            si (   loca[k].stetit
                && (!l || loca[k].ascensus > l->ascensus))
            {
                l = &loca[k];
            }
        }
        si (!l)
        {
            redde;
        }
        printf("  -initium %.2f,%.2f,%.2f,%.2f,%.2f  climbed %.1f\n",
            (f64)l->humus.x, (f64)(l->humus.y + corpus.statura),
            (f64)l->humus.z, (f64)l->foras.x, (f64)l->foras.z,
            (f64)l->ascensus);
        l->stetit = FALSUM;
    }
}

s32
principale (
      integer   argc,
    character** argv)
{
              Piscina* piscina = piscina_generare_dynamicum(
                  "scansio_iudicare", M * M * XVI);
      constans Statua* statuae[FORMAE_MAXIMAE];
         constans b32* liberae[FORMAE_MAXIMAE];
                  f32  fines[VI];
                  i32  formae     = ZEPHYRUM;
                  i32  parietes   = XII;
                  f32  spatium    = 2.0f;
                  b32  libera     = FALSUM;
                  b32  vestigium  = FALSUM;
                  b32  solum      = FALSUM;
                  i32  optimi     = ZEPHYRUM;
                  f32  v_x        = 0.0f;
                  f32  v_z        = 0.0f;
              Sumptus  sumptus;
        ScansioFacies* f;
                Locus* loca;
              clock_t  initium;
                  f64  ms;
                  i32  ansarum;
                  i32  n;
                  i32  k;
              integer  a;

    si (provenientia_respondere((s32)argc, argv,
        &provenientia_scansio_iudicare))
    {
        piscina_destruere(piscina);
        redde ZEPHYRUM;
    }
    memset(&sumptus, ZEPHYRUM, magnitudo(sumptus));
    fines[ZEPHYRUM]  = fines[II] = fines[IV] = 1.0e9f;
    fines[I]         = fines[III] = fines[V] = -1.0e9f;
    per (a = I; a < argc; a++)
    {
        si (strcmp(argv[a], "-libera") == ZEPHYRUM)
        {
            libera = VERUM;
        }
        alioquin si (   strcmp(argv[a], "-spatium") == ZEPHYRUM && a + I
                     < argc)
        {
            spatium = (f32)atof(argv[++a]);
        }
        alioquin si (strcmp(argv[a], "-vestigium") == ZEPHYRUM && a + II
                     < argc)
        {
            vestigium  = VERUM;
            v_x        = (f32)atof(argv[++a]);
            v_z        = (f32)atof(argv[++a]);
        }
        alioquin si (strcmp(argv[a], "-solum") == ZEPHYRUM)
        {
            solum = VERUM;
        }
        alioquin si (   strcmp(argv[a], "-optimi") == ZEPHYRUM && a + I
                     < argc)
        {
            optimi = (i32)atoi(argv[++a]);
        }
        alioquin si (strcmp(argv[a], "-parietes") == ZEPHYRUM && a + I
                     < argc)
        {
            parietes = (i32)atoi(argv[++a]);
        }
        alioquin si (   argv[a][ZEPHYRUM] == '-' || formae
                     == FORMAE_MAXIMAE)
        {
            formae = ZEPHYRUM;
            frange;
        }
        alioquin
        {
            StatuaFructus fructus = statua_glb_legere(
                filum_legere_totum(argv[a], piscina), piscina);
                      b32* l;

            si (!fructus.successus)
            {
                fprintf(stderr, "scansio_iudicare: %s: %.*s\n", argv[a],
                    (integer)fructus.error.mensura,
                    (constans character*)fructus.error.datum);
                redde I;
            }
            l = (b32*)piscina_allocare(piscina, (memoriae_index)(
                fructus.statua->materiarum + I) * magnitudo(b32));
            per (k = ZEPHYRUM; k <= fructus.statua->materiarum; k++)
            {
                l[k] = libera || solum;
            }
            statuae[formae]  = fructus.statua;
            liberae[formae]  = l;
            solum            = FALSUM;
            formae++;
            _fines_addere(fructus.statua, fines, piscina);
        }
    }
    si (formae == ZEPHYRUM || !(spatium > 0.2f))
    {
        fprintf(stderr, "usus: scansio_iudicare [-libera] [-spatium U] "
            "[-parietes N] FORMA.glb ...\n");
        redde II;
    }
    initium  = clock();
    f        = scansio_facies_ex_statuis(statuae, liberae, formae,
        piscina);
    ms       = _microsecunda(initium) / 1000.0;
    si (!f)
    {
        fprintf(stderr, "scansio_iudicare: formae sine triangulis\n");
        redde I;
    }
    (vacuum)scansio_ansae(f, &ansarum);
    n = ZEPHYRUM;
    per (k = ZEPHYRUM; k < formae; k++)
    {
        n += statuae[k]->indicum / III;
    }
    printf("triangles %u, holds %u, found in %.0f ms\n", (insignatus)n,
        (insignatus)ansarum, ms);
    loca = (Locus*)piscina_allocare(piscina, (memoriae_index)LOCI_MAXIMI
        * magnitudo(Locus));
    n = _loca_quaerere(f, fines, spatium, loca);
    per (k = ZEPHYRUM; k < n; k++)
    {
        _ascendere(f, &loca[k], &sumptus, vestigium && fabs((f64)(
            loca[k].humus.x - v_x)) < 0.02 && fabs((f64)(
            loca[k].humus.z - v_z)) < 0.02);
    }
    _referre(loca, n, &sumptus, parietes);
    _optimos_referre(loca, n, optimi);
    piscina_destruere(piscina);
    redde ZEPHYRUM;
}
