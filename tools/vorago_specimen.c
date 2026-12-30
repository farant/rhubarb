/* tools/vorago_specimen.c - bin/vorago_specimen: formae et campi
 * voraginis ante ludum probati, sine fenestra
 *
 *   formae [-basis VIA] [TITULUS ...]
 *       tabula formarum: partes, moles, foramina (vorago_mensurae.h).
 *       Cum -basis picturae VIA_1.png ...: quaeque res bis, a laeva
 *       statua cum costis partium, a dextra partes solidae, sua quaeque
 *       colore. In solo circuli: viridis foramen minimum, ruber certum.
 *
 *   campus [TITULUS | VIA]
 *       campus infixus aut plagula: res, partes, triangula; num semper
 *       perfici possit; deinde dux eum ludit et tempora graduum dicit.
 *       Sine nomine: campi infixi omnes.
 *       Ambitus FILA=N: gradus cum N operariis.
 *
 *   soni [-basis VIA]
 *       soni ludi: longitudo, apex, sonoritas. Cum -basis plagulae
 *       VIA_TITULUS_N.wav. Nihil sonatur.
 *
 * Exitus: 0 | 1 campus perfici nequit aut fractum | 2 usus pravus.
 */

/* <aedilis obiectum="build/fabrica/provenientia/vorago_specimen.c"/> */

#include "latina.h"
#include "compages.h"
#include "corpora.h"
#include "filum.h"
#include "imago_png.h"
#include "imago_typus.h"
#include "mathematica.h"
#include "opifices.h"
#include "piscina.h"
#include "provenientia.h"
#include "sonoritas.h"
#include "sonus.h"
#include "sonus_wav.h"
#include "statua.h"
#include "statua_pictura.h"
#include "statua_structor.h"
#include "stereometria.h"
#include "tempus.h"
#include "vorago_acta.h"
#include "vorago_campi.h"
#include "vorago_campus.h"
#include "vorago_caverna.h"
#include "vorago_dux.h"
#include "vorago_formae.h"
#include "vorago_ludus.h"
#include "vorago_mensurae.h"
#include "vorago_soni.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

externus constans ProvenientiaRelatio provenientia_vorago_specimen;

#define LATUS          360u       /* cellae, pixela */
#define COLUMNAE       IV
#define ORDINES        III
#define RES_PAGINAE    (COLUMNAE * ORDINES / II)
#define CIRCULI        XLVIII
#define GRADUS_DUCIS   36000u
#define ACERVI_GRADUS  3600u
#define PARS_COSTAE    0.004f    /* crassitudo per extensionem */
#define VIAE_MAXIMAE   512u

interior integer
_usus (vacuum)
{
    fprintf(stderr,
        "usage: vorago_specimen formae [-basis PATH] [SHAPE ...]\n"
        "       vorago_specimen campus [NAME|FILE]\n"
        "       vorago_specimen soni [-basis PATH]\n");
    redde II;
}


/* ==================================================
 * Pictura
 * ================================================== */

interior vacuum
_filum_addere (
        StatuaStructor* s,
                   s32  materia,
    StereometriaVector  a,
    StereometriaVector  b,
                   f32  radius)
{
    statua_structor_tubus(s, materia, a, radius, b, radius, IV, 0.0f,
        1.0f, FALSUM);
}

interior vacuum
_circulum_addere (
    StatuaStructor* s,
               s32  materia,
               f32  radius,
               f32  crassitudo)
{
    StereometriaVector prior;
    StereometriaVector p = stereometria_vector(radius, 0.0f, 0.0f);
                   i32 k;

    per (k = I; k <= CIRCULI; k++)
    {
        f64 sinus;
        f64 cosinus;

        mathematica_sinus_cosinus(6.283185307 * (f64)k / (f64)CIRCULI,
            &sinus, &cosinus);
        prior = p;
        p = stereometria_vector(radius * (f32)cosinus, 0.0f,
            radius * (f32)sinus);
        _filum_addere(s, materia, prior, p, crassitudo);
    }
}

/* @solida: facies partium; aliter costae earum */
interior b32
_partes_addere (
           StatuaStructor* s,
     constans VoragoForma* f,
                      b32  solida,
                      f32  crassitudo)
{
    hic_manens constans f32 COLORES[VI][III] = {
        { 226.0f, 98.0f, 72.0f },  { 76.0f, 142.0f, 214.0f },
        { 240.0f, 190.0f, 70.0f }, { 110.0f, 184.0f, 104.0f },
        { 176.0f, 112.0f, 198.0f }, { 120.0f, 200.0f, 200.0f }
    };
    s32 materiae[VI];
    s32 fuscus = statua_structor_materia(s, 20.0f, 20.0f, 30.0f,
        VERUM);
    i32 k;
    i32 j;
    i32 i;

    per (k = ZEPHYRUM; k < VI; k++)
    {
        materiae[k] = statua_structor_materia(s, COLORES[k][ZEPHYRUM],
            COLORES[k][I], COLORES[k][II], VERUM);
    }
    per (k = ZEPHYRUM; k < f->partium; k++)
    {
        CorporaConvexum c;
           CorporaForma forma;

        si (compages_pars_forma(&f->partes[k], 1.0f, &c, &forma)
            != CORPORA_CONVEXUM_BONUM)
        {
            redde FALSUM;
        }
        si (forma.genus == CORPORA_SPHAERA)
        {
            statua_structor_gleba(s, solida ? materiae[k % VI] : fuscus,
                forma.a, stereometria_vector(forma.radius, forma.radius,
                forma.radius), 0.0f, ZEPHYRUM);
            perge;
        }
        per (i = ZEPHYRUM; i < c.costarum && !solida; i++)
        {
            _filum_addere(s, fuscus, c.anguli[c.costae[i].a],
                c.anguli[c.costae[i].b], crassitudo);
        }
        per (i = ZEPHYRUM; i < c.facierum && solida; i++)
        {
            constans i8* orae = &c.orae[c.facies[i].initium];

            per (j = I; j + I < (i32)c.facies[i].numerus; j++)
            {
                statua_structor_triangulum(s, materiae[k % VI],
                    c.anguli[orae[ZEPHYRUM]], c.anguli[orae[j]],
                    c.anguli[orae[j + I]], c.medium, NIHIL);
            }
        }
    }
    redde VERUM;
}

interior b32
_locare (
         constans Statua* statua,
      StereometriaMatrix  locatio,
            StatuaLocata* locata,
                 Piscina* piscina)
{
    StereometriaMatrix* matrices;

    si (!statua)
    {
        redde FALSUM;
    }
    matrices = (StereometriaMatrix*)piscina_allocare_ordinatum(piscina,
        statua->nodorum * magnitudo(StereometriaMatrix), VIII);
    si (!matrices)
    {
        redde FALSUM;
    }
    statua_positura(statua, -I, 0.0f, matrices);
    memset(locata, ZEPHYRUM, magnitudo(*locata));
    locata->statua    = statua;
    locata->matrices  = matrices;
    locata->locatio   = locatio;
    redde VERUM;
}

/* cella una in imaginem paginae; @solida ut _partes_addere */
interior b32
_cellam_pingere (
      constans VoragoForma* f,
    constans VoragoMensura* m,
                       b32  solida,
                     Imago* pagina,
                       i32  cella,
                   Piscina* piscina)
{
           StatuaLocata  locatae[II];
           StatuaOculus  oculus;
    StatuaScaenaPictura  pictura;
         StatuaStructor* s       = statua_structor_creare(piscina);
                    f32  latus   = f->extensio > 0.3f ? f->extensio
                        : 0.3f;
    StereometriaVector meta;
    StereometriaMatrix locatio;
                   i32 y;

    si (!s || !_partes_addere(s, f, solida, latus * PARS_COSTAE))
    {
        redde FALSUM;
    }
    _circulum_addere(s, statua_structor_materia(s, 30.0f, 150.0f, 60.0f,
        VERUM), m->minimum, latus * PARS_COSTAE * 2.0f);
    _circulum_addere(s, statua_structor_materia(s, 210.0f, 30.0f, 30.0f,
        VERUM), m->certum, latus * PARS_COSTAE * 2.0f);
    locatio = stereometria_multiplicare(stereometria_ex_trs(
        stereometria_vector(0.0f, 0.0f, 0.0f),
        stereometria_quaternio_identitas(),
        stereometria_vector(f->scala, f->scala, f->scala)),
        stereometria_translatio(stereometria_scalare(f->origo, -1.0f)));
    si (   !_locare(statua_structor_finire(s), stereometria_identitas(),
            &locatae[ZEPHYRUM], piscina)
        || !_locare(f->statua, locatio, &locatae[I], piscina))
    {
        redde FALSUM;
    }
    memset(&oculus, ZEPHYRUM, magnitudo(oculus));
    oculus.gyrus        = 28.0f;
    oculus.inclinatio   = 22.0f;
    oculus.campus       = 34.0f;
    oculus.prope        = 0.02f;
    oculus.illuminatum  = VERUM;
    oculus.lux          = stereometria_vector(-0.55f, 1.0f, 0.35f);
    meta                = stereometria_vector(0.0f, latus * 0.42f,
        0.0f);
    oculus.locus = stereometria_subtrahere(meta, stereometria_scalare(
        statua_oculi_axis(oculus.gyrus, oculus.inclinatio),
        latus * 3.1f));
    si (!statua_scaenam_pingere_oculo(locatae, solida ? I : II, &oculus,
        LATUS, LATUS, &pictura, piscina))
    {
        redde FALSUM;
    }
    per (y = ZEPHYRUM; y < LATUS; y++)
    {
        memcpy(pagina->pixela + ((cella / COLUMNAE * LATUS + y)
            * COLUMNAE + cella % COLUMNAE) * LATUS * IV,
            pictura.rgba + y * LATUS * IV, LATUS * IV);
    }
    redde VERUM;
}


/* ==================================================
 * Formae
 * ================================================== */

interior b32
_petita (
    constans character*  titulus,
               integer   argc,
             character** argv)
{
    integer k;
        b32 nulla = VERUM;

    per (k = II; k < argc; k++)
    {
        si (strcmp(argv[k], "-basis") == ZEPHYRUM)
        {
            k++;
            perge;
        }
        nulla = FALSUM;
        si (strcmp(argv[k], titulus) == ZEPHYRUM)
        {
            redde VERUM;
        }
    }
    redde nulla;
}

interior f32
_moles (
    constans VoragoForma* f)
{
     f32 summa = 0.0f;
     i32 k;

    per (k = ZEPHYRUM; k < f->partium; k++)
    {
        CorporaConvexum c;
           CorporaForma forma;
           CorporaMoles moles;

        (vacuum)compages_pars_forma(&f->partes[k], 1.0f, &c, &forma);
        (vacuum)corpora_moles_formae(&forma,
            f->densitas * f->partes[k].densitas, &moles);
        summa += moles.moles;
    }
    redde summa;
}

interior b32
_paginam_scribere (
                  Imago* pagina,
     constans character* basis,
                    i32  numerus,
                Piscina* piscina)
{
    character via[CCLVI];

    sprintf(via, "%.200s_%u.png", basis, numerus);
    si (!imago_png_scribere(pagina, via, piscina).successus)
    {
        fprintf(stderr, "vorago_specimen: cannot write %s\n", via);
        redde FALSUM;
    }
    imprimere("%s\n", via);
    memset(pagina->pixela, CCXXX, pagina->latitudo * pagina->altitudo
        * IV);
    redde VERUM;
}

interior integer
_formas_monstrare (
       integer   argc,
     character** argv,
       Piscina*  piscina)
{
    constans character* basis = NIHIL;
                 Imago  pagina;
                   i32  pictae = ZEPHYRUM;
                   i32  k;

    per (k = II; k + I < (i32)argc; k++)
    {
        basis = strcmp(argv[k], "-basis") == ZEPHYRUM ? argv[k + I]
            : basis;
    }
    pagina.latitudo = COLUMNAE * LATUS;
    pagina.altitudo = ORDINES * LATUS;
    pagina.pixela    = (i8*)piscina_allocare(piscina,
        pagina.latitudo * pagina.altitudo * IV);
    memset(pagina.pixela, CCXXX, pagina.latitudo * pagina.altitudo
        * IV);
    imprimere("%-18s %6s %7s %8s %9s %8s %8s\n", "shape", "pieces",
        "corners", "reach m", "weight kg", "hole min", "hole any");
    per (k = ZEPHYRUM; vorago_formae_titulus(k); k++)
    {
          VoragoForma f;
        VoragoMensura m;
                  i32 anguli = ZEPHYRUM;
                  i32 j;

        si (!_petita(vorago_formae_titulus(k), argc, argv))
        {
            perge;
        }
        si (!vorago_formam_struere(vorago_formae_titulus(k), &f,
            piscina))
        {
            fprintf(stderr, "vorago_specimen: %s fails\n",
                vorago_formae_titulus(k));
            redde I;
        }
        vorago_formam_metiri(&f, &m);
        per (j = ZEPHYRUM; j < f.partium; j++)
        {
            anguli += f.partes[j].numerus;
        }
        imprimere("%-18s %6u %7u %8.2f %9.1f %8.2f %8.2f\n", f.titulus,
            f.partium, anguli, (f64)f.extensio, (f64)_moles(&f),
            (f64)m.minimum, (f64)m.certum);
        si (!basis)
        {
            perge;
        }
        si (   !_cellam_pingere(&f, &m, FALSUM, &pagina,
                pictae % RES_PAGINAE * II, piscina)
            || !_cellam_pingere(&f, &m, VERUM, &pagina,
                pictae % RES_PAGINAE * II + I, piscina))
        {
            fprintf(stderr, "vorago_specimen: drawing fails\n");
            redde I;
        }
        pictae++;
        si (   pictae % RES_PAGINAE == ZEPHYRUM && !_paginam_scribere(
            &pagina, basis, pictae / RES_PAGINAE, piscina))
        {
            redde I;
        }
    }
    si (pictae % RES_PAGINAE != ZEPHYRUM && !_paginam_scribere(&pagina,
        basis, pictae / RES_PAGINAE + I, piscina))
    {
        redde I;
    }
    redde ZEPHYRUM;
}


/* ==================================================
 * Campi
 * ================================================== */

/* NIHIL: filum unum */
hic_manens Opifices* opifices = NIHIL;

/* lapides soluti nondum devorati */
interior i32
_lapides_soluti (
    constans VoragoLudus* ludus)
{
    i32 summa = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < ludus->campus->numerus; k++)
    {
        summa += ludus->campus->res[k].murus && !ludus->stantes[k]
            && !ludus->cibi[k].devoratus ? I : ZEPHYRUM;
    }
    redde summa;
}

interior b32
_ducem_ludere (
    VoragoLudus* ludus)
{
    VoragoDux dux;
          f64 summa     = 0.0;
          f64 pessimus  = 0.0;
          i32 supra     = ZEPHYRUM;
          i32 vigiles   = ZEPHYRUM;
          i32 soluti    = ZEPHYRUM;

    memset(&dux, ZEPHYRUM, magnitudo(dux));
    dum (!ludus->vicit && ludus->gradus < GRADUS_DUCIS)
    {
        VoragoVoluntas v = vorago_acta_rotundare(vorago_dux_voluntas(
            &dux, ludus));
         CorporaNumeri numeri;
                   i32 laxi     = _lapides_soluti(ludus);
                   f64 initium  = tempus_nunc();

        (vacuum)vorago_ludus_gradi(ludus, &v, opifices);
        initium   = (tempus_nunc() - initium) * 1000.0;
        summa     += initium;
        pessimus  = initium > pessimus ? initium : pessimus;
        supra     += initium > 4.0 ? I : ZEPHYRUM;
        corpora_numeri(ludus->mundus, &numeri);
        vigiles   = numeri.vigilantia > vigiles ? numeri.vigilantia
            : vigiles;
        soluti    = laxi > soluti ? laxi : soluti;
    }
    imprimere("  scripted hole: %s after %.1f s, %u left, hole %.2f m,"
        " end %08x\n", ludus->vicit ? "finished" : "NOT finished",
        (f64)ludus->gradus / 60.0, ludus->reliquae,
        (f64)ludus->fauces.radius, vorago_ludus_sigillum(ludus));
    imprimere("  step: mean %.3f ms, worst %.2f ms, %u over 4 ms\n",
        summa / (f64)ludus->gradus, pessimus, supra);
    imprimere("  at once: at most %u things awake, %u stones loose\n",
        vigiles, soluti);
    redde ludus->vicit;
}

/* acervus rerum devoratarum: quam diu cadat, quanti gradus constent */
interior b32
_acervum_probare (
    constans VoragoLudus* ludus,
                 Piscina* piscina)
{
    VoragoCaverna* c;
    CorporaNumeri  numeri;
              f64  summa     = 0.0;
              f64  pessimus  = 0.0;
              f64  secunda   = 0.0;
              f64  pessima   = 0.0;
              i32  supra     = ZEPHYRUM;
              i32  missae    = ZEPHYRUM;
              i32  vigiles   = ZEPHYRUM;

    c = (VoragoCaverna*)piscina_allocare_ordinatum(piscina,
        magnitudo(*c), VIII);
    si (!vorago_caverna_creare(c, ludus, piscina))
    {
        fprintf(stderr, "  the cavern could not be built\n");
        redde FALSUM;
    }
    dum (!vorago_caverna_quiescit(c) && c->gradus < ACERVI_GRADUS)
    {
        f64 initium = tempus_nunc();

        vorago_caverna_gradi(c, opifices);
        initium   = (tempus_nunc() - initium) * 1000.0;
        summa     += initium;
        pessimus  = initium > pessimus ? initium : pessimus;
        supra     += initium > 4.0 ? I : ZEPHYRUM;
        secunda   += initium;
        si (c->gradus % LX == ZEPHYRUM)
        {
            pessima = secunda > pessima ? secunda : pessima;
            secunda = 0.0;
        }
        corpora_numeri(c->mundus, &numeri);
        vigiles  = numeri.vigilantia > vigiles ? numeri.vigilantia
            : vigiles;
        missae   = c->missa == c->numerus && missae == ZEPHYRUM
            ? c->gradus : missae;
    }
    corpora_numeri(c->mundus, &numeri);
    imprimere("  pile: floor %.1f m, top %.1f m; all in after %.1f s,"
        " at rest after %.1f s, %u awake; at most %u awake\n",
        (f64)c->radius, (f64)c->culmen, (f64)missae / 60.0,
        (f64)c->gradus / 60.0, numeri.vigilantia, vigiles);
    imprimere("  pile step: mean %.3f ms, worst %.2f ms, %u over 4 ms,"
        " worst second %.1f ms; contacts left out %u, end %08x\n",
        summa / (f64)c->gradus, pessimus, supra, pessima,
        numeri.paria_omissa, vorago_caverna_sigillum(c));
    redde c->missa == c->numerus;
}

interior b32
_campum_probare (
    constans character* titulus)
{
                    Piscina* piscina = piscina_generare_dynamicum(
                        "vorago_specimen", M * M);
               VoragoCampus* campus;
                VoragoLudus* ludus;
             VoragoIudicium* v;
              CorporaNumeri  numeri;
                     chorda  textus;
                        i32  k = vorago_campi_quaerere(titulus);
                        i32  partes = ZEPHYRUM;
                        i32  triangula = ZEPHYRUM;
                        i32  j;
                        b32  bene;

    campus  = (VoragoCampus*)piscina_allocare_ordinatum(piscina,
        magnitudo(*campus), VIII);
    ludus   = (VoragoLudus*)piscina_allocare_ordinatum(piscina,
        magnitudo(*ludus), VIII);
    v       = (VoragoIudicium*)piscina_allocare_ordinatum(piscina,
        magnitudo(*v), VIII);
    textus  = k < vorago_campi_numerus() ? vorago_campi_textus(k)
        : filum_legere_totum(titulus, piscina);
    si (!vorago_campus_legere(textus, campus, piscina))
    {
        fprintf(stderr, "%s: %s\n", titulus, campus->causa);
        piscina_destruere(piscina);
        redde FALSUM;
    }
    si (!vorago_ludus_creare(ludus, campus, NIHIL, piscina))
    {
        fprintf(stderr, "%s: the level could not be built\n", titulus);
        piscina_destruere(piscina);
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < campus->numerus; k++)
    {
        constans VoragoForma* f = &campus->formae[campus->res[k].forma];

        partes += f->partium;
        per (j = ZEPHYRUM; j < f->statua->partium; j++)
        {
            triangula += f->statua->partes[j].indicum / III;
        }
    }
    corpora_numeri(ludus->mundus, &numeri);
    vorago_campum_iudicare(ludus, v);
    imprimere("%s \"%s\"\n", titulus, campus->titulus);
    imprimere("  things %u, solid pieces %u, triangles %u\n",
        campus->numerus, partes, triangula);
    imprimere("  at rest after %u steps, %u awake; memory of the game"
        " %.1f MB\n", numeri.gradus, numeri.vigilantia,
        (f64)piscina_summa_apex_usus(piscina) / 1048576.0);
    si (v->semper)
    {
        imprimere("  can always be finished by steering; tightest: %s,"
            " hole %.2f times what it needs\n", campus->formae[
            campus->res[v->artissima_res].forma].titulus,
            (f64)v->artissima);
    }
    alioquin
    {
        imprimere("  CANNOT be shown to finish: %u of %u; stops at a"
            " hole of %.2f m, tightest %s, %.2f\n", v->numerus,
            campus->numerus, (f64)v->radius_finis,
            campus->formae[campus->res[v->artissima_res].forma].titulus,
            (f64)v->artissima);
    }
    bene = _ducem_ludere(ludus) && v->semper
        && _acervum_probare(ludus, piscina);
    piscina_destruere(piscina);
    redde bene;
}

interior integer
_campos_probare (
      integer   argc,
    character** argv)
{
    b32 bene = VERUM;
    i32 k;

    si (getenv("FILA"))
    {
        opifices = opifices_creare((s32)atoi(getenv("FILA")),
            piscina_generare_dynamicum("fila", M * M));
    }
    si (argc > II)
    {
        redde _campum_probare(argv[II]) ? ZEPHYRUM : I;
    }
    per (k = ZEPHYRUM; k < vorago_campi_numerus(); k++)
    {
        bene = _campum_probare(vorago_campi_titulus(k)) && bene;
    }
    redde bene ? ZEPHYRUM : I;
}


/* ==================================================
 * Soni: mensurae, quod nemo aure iudicat
 * ================================================== */

interior vacuum
_sonum_metiri (
    VoragoSonusGenus  genus,
                 i32  varia,
             Piscina* piscina)
{
    SonoritasSummarium  s;
          constans f32* x;
                   f32* cum_silentio;
                   f64  apex = 0.0;
                   i32  longitudo;
                   i32  k;

    x = vorago_soni_exempla(genus, varia, piscina, &longitudo);
    cum_silentio = (f32*)piscina_allocare(piscina, (longitudo
        + SONUS_FREQUENTIA) * magnitudo(f32));
    si (!x || !cum_silentio)
    {
        redde;
    }
    memset(cum_silentio, ZEPHYRUM, (longitudo + SONUS_FREQUENTIA)
        * magnitudo(f32));
    memcpy(cum_silentio, x, longitudo * magnitudo(f32));
    per (k = ZEPHYRUM; k < longitudo; k++)
    {
        apex = fabs((f64)x[k]) > apex ? fabs((f64)x[k]) : apex;
    }
    s.momentanea_maxima = 0.0f;
    (vacuum)sonoritas_metiri(cum_silentio, longitudo + SONUS_FREQUENTIA,
        I, SONUS_FREQUENTIA, ZEPHYRUM, NIHIL, NIHIL, &s, piscina);
    imprimere("%-13s %u  %4.0f ms  peak %.2f  loudest %.1f LUFS  last"
        " sample %.4f\n", vorago_soni_titulus(genus), varia,
        1000.0 * (f64)longitudo / (f64)SONUS_FREQUENTIA, apex,
        (f64)s.momentanea_maxima, fabs((f64)x[longitudo - I]));
}

/* soni omnes; cum @basis etiam in plagulas WAV */
interior integer
_sonos_metiri (
    constans character* basis,
               Piscina* piscina)
{
    b32 bene = VERUM;
    i32 g;
    i32 k;

    per (g = ZEPHYRUM; g < VORAGO_SONI; g++)
    {
        VoragoSonusGenus genus = (VoragoSonusGenus)g;

        per (k = ZEPHYRUM; k < vorago_soni_variae(genus); k++)
        {
            character  via[VIAE_MAXIMAE];
                  i32  longitudo;
         constans f32* x;

            _sonum_metiri(genus, k, piscina);
            si (basis)
            {
                sprintf(via, "%.400s_%s_%u.wav", basis,
                    vorago_soni_titulus(genus), k);
                x = vorago_soni_exempla(genus, k, piscina, &longitudo);
                bene = x && sonus_wav_scribere(via, x, longitudo, I,
                    SONUS_FREQUENTIA, piscina) && bene;
            }
        }
    }
    redde bene ? ZEPHYRUM : I;
}

s32
principale (
      integer   argc,
    character** argv)
{
     Piscina* piscina;
     integer  exitus;

    si (provenientia_respondere((s32)argc, argv,
        &provenientia_vorago_specimen))
    {
        redde ZEPHYRUM;
    }
    si (argc > I && strcmp(argv[I], "campus") == ZEPHYRUM)
    {
        redde _campos_probare(argc, argv);
    }
    si (argc > I && strcmp(argv[I], "soni") == ZEPHYRUM)
    {
        piscina = piscina_generare_dynamicum("vorago_specimen", M * M);
        exitus = _sonos_metiri(argc > III && strcmp(argv[II], "-basis")
            == ZEPHYRUM ? argv[III] : NIHIL, piscina);
        piscina_destruere(piscina);
        redde exitus;
    }
    si (argc < II || strcmp(argv[I], "formae") != ZEPHYRUM)
    {
        redde _usus();
    }
    piscina  = piscina_generare_dynamicum("vorago_specimen", M * M);
    exitus   = _formas_monstrare(argc, argv, piscina);
    piscina_destruere(piscina);
    redde exitus;
}
