/* probatio_vorago.c - pratum, foramen, incrementum, ludus totus sine
 * fenestra: dux omnia devorat, acta iterata idem sigillum dant */

#include "latina.h"
#include "acta_ludi.h"
#include "credo.h"
#include "opifices.h"
#include "piscina.h"
#include "vorago_acta.h"
#include "vorago_campi.h"
#include "vorago_campus.h"
#include "vorago_dux.h"
#include "vorago_ludus.h"
#include <stdio.h>
#include <string.h>

/* X minuta: dux multo citius finire debet */
#define GRADUS_MAXIMI  36000u
/* status idem in omni machina */
#define SIGILLUM_INITII  0xEEAA0651u
#define SIGILLUM_FINIS   0x9B4250B6u

hic_manens VoragoCampus campus;
hic_manens  VoragoLudus ludus;
hic_manens  VoragoLudus alter;

interior vacuum
_sectio_campi (
    Piscina* piscina)
{
    CorporaConvexum convexum;
       CorporaForma forma;
                i32 genera[III];
                i32 bona = ZEPHYRUM;
                i32 k;
                i32 j;
                b32 separatae = VERUM;

    imprimere("--- campus ---\n");
    memset(genera, ZEPHYRUM, magnitudo(genera));
    CREDO_NECESSE (vorago_campus_legere(vorago_campi_textus(ZEPHYRUM),
        &campus, piscina));
    CREDO_AEQUALIS_I32 (campus.numerus, C);
    per (k = ZEPHYRUM; k < campus.numerus; k++)
    {
        genera[campus.formae[campus.res[k].forma].genus]++;
        bona += vorago_rei_pars(&campus, k, ZEPHYRUM, &convexum,
            &forma)
            == CORPORA_CONVEXUM_BONUM
            && convexum.angulorum <= CORPORA_ANGULI_MAXIMI;
        per (j = ZEPHYRUM; j < k; j++)
        {
            f32 x = campus.res[k].x - campus.res[j].x;
            f32 z = campus.res[k].z - campus.res[j].z;
            f32 s = vorago_rei_latitudo(&campus, k)
                + vorago_rei_latitudo(&campus, j);

            separatae = separatae && x * x + z * z > s * s;
        }
    }
    CREDO_AEQUALIS_I32 (genera[VORAGO_SAXUM], LX);
    CREDO_AEQUALIS_I32 (genera[VORAGO_TRUNCUS], XVI);
    CREDO_AEQUALIS_I32 (genera[VORAGO_PALUS], XXIV);
    CREDO_AEQUALIS_I32 (bona, campus.numerus);
    CREDO_VERUM (separatae);
    per (k = ZEPHYRUM; k < campus.formarum; k++)
    {
        imprimere("    forma %u: puncta %u latitudo %.4f extensio"
            " %.4f\n", k, campus.formae[k].partes->numerus,
            (f64)campus.formae[k].latitudo,
            (f64)campus.formae[k].extensio);
    }
}

interior vacuum
_sectio_initii (
    Piscina* piscina)
{
     CorporaNumeri numeri;
    VoragoVoluntas quies = { 0.0f, 0.0f, FALSUM };
               f32 motus = 0.0f;
               f32 summa = 0.0f;
               i32 sigillum;
               i32 k;

    imprimere("--- initium ---\n");
    memset(&quies, ZEPHYRUM, magnitudo(quies));
    CREDO_NECESSE (vorago_ludus_creare(&ludus, &campus, NIHIL,
        piscina));
    corpora_numeri(ludus.mundus, &numeri);
    CREDO_AEQUALIS_I32 (numeri.vigilantia, ZEPHYRUM);
    per (k = ZEPHYRUM; k < campus.numerus; k++)
    {
        StereometriaVector p = corpora_situs(ludus.mundus,
            ludus.corpora[k]).positio;
        f32 x = p.x - campus.res[k].x;
        f32 z = p.z - campus.res[k].z;

        motus = x * x + z * z > motus ? x * x + z * z : motus;
        summa += ludus.cibi[k].volumen;
    }
    sigillum = vorago_ludus_sigillum(&ludus);
    imprimere("    gradus quietis %u\n", numeri.gradus);
    imprimere("    motus quadratus maximus %.4f, volumen %.2f,"
        " sigillum 0x%08X\n", (f64)motus, (f64)summa, sigillum);
    CREDO_VERUM (motus < 1.0f);
    CREDO_AEQUALIS_I32 (sigillum, SIGILLUM_INITII);
    /* tempus ante primum motum non currit */
    per (k = ZEPHYRUM; k < LX; k++)
    {
        CREDO_AEQUALIS_I32 (vorago_ludus_gradi(&ludus, &quies, NIHIL),
            ZEPHYRUM);
    }
    CREDO_AEQUALIS_I32 (ludus.gradus_ludi, ZEPHYRUM);
    vorago_ludus_incipere(&ludus);
    CREDO_AEQUALIS_I32 (vorago_ludus_sigillum(&ludus), sigillum);
}

interior vacuum
_sectio_motus (vacuum)
{
    VoragoVoluntas v = { 0.0f, 0.0f, FALSUM };
               i32 k;

    imprimere("--- motus foraminis ---\n");
    v.x = -1.0f;
    v.z = -1.0f;       /* longior quam I: ad I redigitur */
    per (k = ZEPHYRUM; k < XC; k++)
    {
        (vacuum)vorago_ludus_gradi(&ludus, &v, NIHIL);
    }
    CREDO_F32_PROXIMUS (ludus.fauces.vx * ludus.fauces.vx
        + ludus.fauces.vz * ludus.fauces.vz,
        (ludus.mores.fauces.celeritas
            + ludus.mores.fauces.celeritas_radii
        * ludus.fauces.radius) * (ludus.mores.fauces.celeritas
        + ludus.mores.fauces.celeritas_radii * ludus.fauces.radius),
        0.2f);
    per (k = ZEPHYRUM; k < D; k++)
    {
        (vacuum)vorago_ludus_gradi(&ludus, &v, NIHIL);
    }
    CREDO_VERUM (ludus.fauces.x * ludus.fauces.x
        + ludus.fauces.z * ludus.fauces.z
        < (campus.radius + 1.0f) * (campus.radius + 1.0f));
    CREDO_VERUM (ludus.fauces.x < -8.0f);
    CREDO_F32_PROXIMUS (ludus.oculus_x, ludus.fauces.x, 1.5f);
    vorago_ludus_incipere(&ludus);
}

/* res extra campum pulsa: foramen eam sequitur, et post eam devoratam
 * ex loco suo non rapitur, sed ipsum redire potest */
interior vacuum
_sectio_extra_campum (vacuum)
{
      CorporaSitus situs;
    VoragoVoluntas v        = { 0.0f, 0.0f, FALSUM };
               f32 saltus   = 0.0f;
               f32 longius  = 0.0f;
               f32 passus;
               f32 prior;
               i32 minima   = ZEPHYRUM;
               i32 k;

    imprimere("--- extra campum ---\n");
    per (k = I; k < campus.numerus; k++)
    {
        si (vorago_rei_latitudo(&campus, k)
            < vorago_rei_latitudo(&campus, minima))
        {
            minima = k;
        }
    }
    situs = corpora_situs(ludus.mundus, ludus.corpora[minima]);
    situs.positio.x = campus.radius + 9.0f;
    situs.positio.z = 0.0f;
    CREDO_VERUM (corpora_situm_ponere(ludus.mundus,
        ludus.corpora[minima], &situs));
    v.z = 0.0f;
    per (k = ZEPHYRUM; k < M; k++)
    {
        prior = ludus.fauces.x;
        v.x = ludus.cibi[minima].devoratus ? 0.0f
            : corpora_situs(ludus.mundus,
            ludus.corpora[minima]).positio.x - prior;
        (vacuum)vorago_ludus_gradi(&ludus, &v, NIHIL);
        passus   = ludus.fauces.x - prior;
        passus   = passus < 0.0f ? -passus : passus;
        saltus   = passus > saltus ? passus : saltus;
        longius  = ludus.fauces.x > longius ? ludus.fauces.x : longius;
    }
    imprimere("    longissime %.2f, saltus maximus %.3f\n",
        (f64)longius, (f64)saltus);
    CREDO_VERUM (ludus.cibi[minima].devoratus);
    CREDO_VERUM (longius > campus.radius + 7.0f);
    CREDO_VERUM (saltus < 0.2f);
    CREDO_VERUM (ludus.fauces.x > campus.radius + 7.0f);
    prior  = ludus.fauces.x;
    v.x    = 1.0f;
    per (k = ZEPHYRUM; k < LX; k++)
    {
        (vacuum)vorago_ludus_gradi(&ludus, &v, NIHIL);
    }
    CREDO_VERUM (ludus.fauces.x < prior + 0.01f);
    v.x = -1.0f;
    per (k = ZEPHYRUM; k < CL * II; k++)
    {
        (vacuum)vorago_ludus_gradi(&ludus, &v, NIHIL);
    }
    CREDO_VERUM (ludus.fauces.x < campus.radius);
    vorago_ludus_incipere(&ludus);
}

/* si foramen semper minima prima devorat, proxima semper intrat */
interior vacuum
_sectio_perfici_potest (vacuum)
{
    b32 devorata[VORAGO_RES_MAXIMAE];
    f32 volumen = 0.0f;
    f32 pessima = 1.0e9f;
    i32 n;
    i32 k;

    imprimere("--- perfici potest ---\n");
    memset(devorata, ZEPHYRUM, magnitudo(devorata));
    per (n = ZEPHYRUM; n < campus.numerus; n++)
    {
        i32 minima = VORAGO_RES_MAXIMAE;
        f32 ratio;

        per (k = ZEPHYRUM; k < campus.numerus; k++)
        {
            si (   !devorata[k] && (minima == VORAGO_RES_MAXIMAE
                || vorago_rei_latitudo(&campus, k)
                < vorago_rei_latitudo(&campus, minima)))
            {
                minima = k;
            }
        }
        ludus.fauces.volumen = volumen;
        ratio = fauces_radius_petitus(&ludus.fauces)
            / vorago_rei_latitudo(&campus, minima);
        pessima           = ratio < pessima ? ratio : pessima;
        devorata[minima]  = VERUM;
        volumen           += ludus.cibi[minima].volumen;
    }
    ludus.fauces.volumen = volumen;
    imprimere("    radius/latitudo pessima %.3f, radius ultimus"
        " %.2f\n", (f64)pessima,
        (f64)fauces_radius_petitus(&ludus.fauces));
    CREDO_VERUM (pessima > 1.15f);
    vorago_ludus_incipere(&ludus);
}

interior vacuum
_sectio_totius (
    Piscina* piscina)
{
          ActaLudi  acta;
          ActaLudi  lecta;
         VoragoDux  dux;
    VoragoVoluntas  v = { 0.0f, 0.0f, FALSUM };
          Opifices* opifices;
               i32  linea    = ZEPHYRUM;
               i32  cumulus  = ZEPHYRUM;
               i32  maximus  = ZEPHYRUM;
               i32  sigillum;
               i32  mora     = ZEPHYRUM;
               i32  morae    = ZEPHYRUM;
               b32  crescit  = VERUM;
               f32  prior;

    imprimere("--- ludus totus ---\n");
    memset(&dux, ZEPHYRUM, magnitudo(dux));
    CREDO_NECESSE (vorago_acta_creare(&acta, piscina));
    CREDO_NECESSE (vorago_acta_creare(&lecta, piscina));
    dum (!ludus.vicit && ludus.gradus < GRADUS_MAXIMI)
    {
        prior  = ludus.fauces.radius;
        v      = vorago_acta_rotundare(vorago_dux_voluntas(&dux,
            &ludus));
        (vacuum)vorago_acta_addere(&acta, &v);
        cumulus  = vorago_ludus_gradi(&ludus, &v, NIHIL);
        maximus  = cumulus > maximus ? cumulus : maximus;
        mora     = cumulus ? ZEPHYRUM : mora + I;
        morae    = mora > morae ? mora : morae;
        crescit  = crescit && ludus.fauces.radius >= prior - 0.0001f;
        si (cumulus && ludus.reliquae % X == ZEPHYRUM)
        {
            imprimere("    %5.1f s: restant %u, radius %.2f\n",
                (f64)ludus.gradus / 60.0, ludus.reliquae,
                (f64)ludus.fauces.radius);
        }
    }
    sigillum = vorago_ludus_sigillum(&ludus);
    imprimere("    finis: gradus %u, mora longissima %.1f s, plurima"
        " simul %u, sigillum 0x%08X\n", ludus.gradus_ludi,
        (f64)morae / 60.0, maximus, sigillum);
    CREDO_VERUM (ludus.vicit);
    CREDO_VERUM (crescit);
    CREDO_AEQUALIS_I32 (sigillum, SIGILLUM_FINIS);
    CREDO_VERUM (corpora_sani(ludus.mundus));

    /* acta per textum, in ludo novo, cum operariis */
    CREDO_NECESSE (acta_ludi_legere(&lecta, acta_ludi_scribere(&acta,
        piscina), &linea));
    CREDO_NECESSE (vorago_ludus_creare(&alter, &campus, NIHIL,
        piscina));
    opifices = opifices_creare(III, piscina);
    CREDO_NECESSE (opifices != NIHIL);
    dum (vorago_acta_proxima(&lecta, &v))
    {
        (vacuum)vorago_ludus_gradi(&alter, &v, opifices);
    }
    opifices_destruere(opifices);
    CREDO_AEQUALIS_I32 (alter.gradus, ludus.gradus);
    CREDO_AEQUALIS_I32 (vorago_ludus_sigillum(&alter), sigillum);

    /* iterum ab initio: idem ac primum */
    vorago_ludus_incipere(&ludus);
    CREDO_AEQUALIS_I32 (vorago_ludus_sigillum(&ludus),
        SIGILLUM_INITII);
    CREDO_AEQUALIS_I32 (ludus.reliquae, C);
}

s32
principale (vacuum)
{
    Piscina* piscina = piscina_generare_dynamicum("vorago",
        M * M * XVI);
        b32 praeteritus;

    credo_aperire(piscina);
    _sectio_campi(piscina);
    _sectio_initii(piscina);
    _sectio_motus();
    _sectio_extra_campum();
    _sectio_perfici_potest();
    _sectio_totius(piscina);
    credo_imprimere_compendium();
    praeteritus = credo_omnia_praeterierunt();
    credo_claudere();
    piscina_destruere(piscina);
    redde praeteritus ? ZEPHYRUM : I;
}
