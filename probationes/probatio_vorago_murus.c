/* probatio_vorago_murus.c - murus cuius lapis quisque res est: stat
 * dum fundamentum tenet, cadit ubi subruitur et ibi tantum; formae
 * paucae; ludus iteratus idem est; lusor incertus castrum perficit */

#include "latina.h"
#include "corpora.h"
#include "credo.h"
#include "piscina.h"
#include "stereometria.h"
#include "vorago_acta.h"
#include "vorago_campi.h"
#include "vorago_campus.h"
#include "vorago_dux.h"
#include "vorago_ludus.h"
#include "vorago_mensurae.h"
#include "vorago_murus.h"
#include <stdio.h>
#include <string.h>

#define FORMAE_LAPIDUM  48u     /* paucae duodenae */
#define GRADUS_MAXIMI   30000u
#define PROPE           0.0001f

#define TURRIS "<campus titulus=\"t\" aspectus=\"turris\"" \
    " radius=\"20\"><foramen x=\"%s\" z=\"0\" radius=\"%s\"" \
    " incrementum=\"0.01\"/><murus x=\"0\" z=\"0\" radius=\"3\"" \
    " crassitudo=\"1.5\" altitudo=\"0.7\" passus=\"1.4\"" \
    " ordines=\"8\" pinnae=\"1\"/></campus>"

hic_manens   VoragoCampus campus;
hic_manens    VoragoLudus ludus;
hic_manens VoragoIudicium iudicium;

interior b32
_parare (
    constans character* x,
    constans character* radius,
               Piscina* piscina)
{
    character textus[DXII];

    sprintf(textus, TURRIS, x, radius);
    redde vorago_campus_legere(chorda_ex_literis(textus, piscina),
        &campus, piscina)
        && vorago_ludus_creare(&ludus, &campus, NIHIL, piscina);
}

interior i32
_stantes (vacuum)
{
    i32 summa = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < campus.numerus; k++)
    {
        summa += ludus.stantes[k] ? I : ZEPHYRUM;
    }
    redde summa;
}

interior vacuum
_gradi (
    f32 x,
    f32 z,
    i32 gradus)
{
    VoragoVoluntas v;

    v.x      = x;
    v.z      = z;
    v.iacit  = FALSUM;
    per (; gradus > ZEPHYRUM; gradus--)
    {
        (vacuum)vorago_ludus_gradi(&ludus, &v, NIHIL);
    }
}

/* campi infixi: lapides in terra et in gradibus altitudinis, nulli in
 * eodem loco; formae paucae */
interior vacuum
_sectio_lapidum (
    Piscina* piscina)
{
    hic_manens constans character* constans TITULI[] = {
        "turris", "castrum"
    };
    i32 c;

    imprimere("--- lapides ---\n");
    per (c = ZEPHYRUM; c < II; c++)
    {
        i32 lapides  = ZEPHYRUM;
        i32 formae   = ZEPHYRUM;
        i32 prava    = ZEPHYRUM;
        i32 gemini   = ZEPHYRUM;
        i32 k;
        i32 j;

        CREDO_NECESSE (vorago_campus_legere(vorago_campi_textus(
            vorago_campi_quaerere(TITULI[c])), &campus, piscina));
        per (k = ZEPHYRUM; k < campus.formarum; k++)
        {
            formae += strncmp(campus.formae[k].titulus, "lapis_", VI)
                == ZEPHYRUM ? I : ZEPHYRUM;
        }
        per (k = ZEPHYRUM; k < campus.numerus; k++)
        {
            constans VoragoRes* r = &campus.res[k];

            si (!r->murus)
            {
                perge;
            }
            lapides++;
            prava += r->y >= 0.0f && r->murus <= campus.murorum
                ? ZEPHYRUM : I;
            per (j = k + I; j < campus.numerus; j++)
            {
                f32 x = campus.res[j].x - r->x;
                f32 y = campus.res[j].y - r->y;
                f32 z = campus.res[j].z - r->z;

                gemini += x * x + y * y + z * z < PROPE ? I : ZEPHYRUM;
            }
        }
        imprimere("  %s: lapides %u, formae %u, muri %u\n", TITULI[c],
            lapides, formae, campus.murorum);
        CREDO_VERUM (lapides > CD);
        CREDO_VERUM (formae > ZEPHYRUM && formae <= FORMAE_LAPIDUM);
        CREDO_AEQUALIS_I32 (prava, ZEPHYRUM);
        CREDO_AEQUALIS_I32 (gemini, ZEPHYRUM);
        CREDO_NECESSE (vorago_ludus_creare(&ludus, &campus, NIHIL,
            piscina));
        vorago_campum_iudicare(&ludus, &iudicium);
        CREDO_VERUM (iudicium.semper);
        CREDO_AEQUALIS_I32 (iudicium.numerus, campus.numerus);
    }
}

/* intus aut longe ab eo: nihil movetur, nihil constat */
interior vacuum
_sectio_stantis (
    Piscina* piscina)
{
    CorporaNumeri numeri;
              i32 omnes;

    imprimere("--- stat ---\n");
    CREDO_NECESSE (_parare("0", "1", piscina));
    omnes = _stantes();
    CREDO_AEQUALIS_I32 (omnes, campus.numerus);
    _gradi(0.0f, 0.0f, CCC);
    CREDO_AEQUALIS_I32 (_stantes(), omnes);
    corpora_numeri(ludus.mundus, &numeri);
    CREDO_AEQUALIS_I32 (numeri.vigilantia, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (ludus.reliquae, omnes);
}

/* foramen sub latere: ibi cadit, ex adverso stat; iterum incipitur ut
 * erat, et idem fit */
interior vacuum
_sectio_subruti (
    Piscina* piscina)
{
             i32 omnes;
             i32 initium;
             i32 prima;
             i32 prope = ZEPHYRUM;
             i32 longe = ZEPHYRUM;
             i32 k;
    CorporaSitus situs;

    imprimere("--- subruitur ---\n");
    /* foramen angustum: lapides super eo se ipsi tenent */
    CREDO_NECESSE (_parare("2.3", "1", piscina));
    omnes = _stantes();
    _gradi(0.0f, 0.0f, CCC);
    CREDO_VERUM (_stantes() + X > omnes);
    CREDO_NECESSE (_parare("7", "2.4", piscina));
    omnes    = _stantes();
    initium  = vorago_ludus_sigillum(&ludus);
    dum (ludus.fauces.x > 2.3f && ludus.gradus < M)
    {
        _gradi(-1.0f, 0.0f, I);
    }
    _gradi(0.0f, 0.0f, CCC);
    per (k = ZEPHYRUM; k < campus.numerus; k++)
    {
        si (ludus.stantes[k])
        {
            perge;
        }
        prope += campus.res[k].x > 0.0f ? I : ZEPHYRUM;
        longe += campus.res[k].x < -1.5f ? I : ZEPHYRUM;
    }
    prima = vorago_ludus_sigillum(&ludus);
    imprimere("  omnes %u, stant %u, soluti prope %u longe %u,"
        " devorati %u, sigillum %08x\n", omnes, _stantes(), prope,
        longe, omnes - ludus.reliquae, prima);
    CREDO_VERUM (prope > XX);
    CREDO_AEQUALIS_I32 (longe, ZEPHYRUM);
    CREDO_VERUM (_stantes() > omnes / III);
    CREDO_VERUM (ludus.reliquae < omnes);

    /* quod stat non movetur */
    per (k = ZEPHYRUM; k < campus.numerus && !ludus.stantes[k]; k++)
    {
    }
    situs = corpora_situs(ludus.mundus, ludus.corpora[k]);
    CREDO_VERUM (situs.positio.x == campus.res[k].x
        && situs.positio.y == campus.res[k].y);

    vorago_ludus_incipere(&ludus);
    CREDO_AEQUALIS_I32 (_stantes(), omnes);
    CREDO_AEQUALIS_I32 (vorago_ludus_sigillum(&ludus), initium);
    dum (ludus.fauces.x > 2.3f && ludus.gradus < M)
    {
        _gradi(-1.0f, 0.0f, I);
    }
    _gradi(0.0f, 0.0f, CCC);
    CREDO_AEQUALIS_I32 (vorago_ludus_sigillum(&ludus), prima);
}

/* porta rotunda: cunei in terra non iacent, foramen sub pila altera
 * venit et arcus totus cadit, pila altera stat */
interior vacuum
_sectio_arcus (
    Piscina* piscina)
{
    constans character* textus = "<campus titulus=\"t\""
        " aspectus=\"turris\" radius=\"20\"><foramen x=\"3\" z=\"9\""
        " radius=\"2.2\" incrementum=\"0.01\"/><murus x=\"-6\" z=\"0\""
        " x_finis=\"6\" z_finis=\"0\" crassitudo=\"1.5\""
        " altitudo=\"0.6\" passus=\"1.2\" ordines=\"10\" pinnae=\"0\""
        " porta=\"3\" portae_ordines=\"4\" arcus=\"verum\"/></campus>";
    i32 cunei[II];      /* stantes initio et in fine */
    i32 longe   = ZEPHYRUM;
    i32 formae  = ZEPHYRUM;
    i32 omnes;
    i32 k;
    i32 j;
    i32 sigilla[II];

    imprimere("--- arcus ---\n");
    CREDO_NECESSE (vorago_campus_legere(chorda_ex_literis(textus,
        piscina), &campus, piscina));
    per (k = ZEPHYRUM; k < campus.formarum; k++)
    {
        formae += strncmp(campus.formae[k].titulus, "lapis_a", VII)
            == ZEPHYRUM ? I : ZEPHYRUM;
    }
    CREDO_VERUM (formae > X);
    CREDO_NECESSE (vorago_ludus_creare(&ludus, &campus, NIHIL,
        piscina));
    omnes = _stantes();
    _gradi(0.0f, 0.0f, CC);
    CREDO_AEQUALIS_I32 (_stantes(), omnes);
    per (j = ZEPHYRUM; j < II; j++)
    {
        vorago_ludus_incipere(&ludus);
        cunei[ZEPHYRUM]  = cunei[I] = ZEPHYRUM;
        longe            = ZEPHYRUM;
        dum (ludus.fauces.z > 0.1f && ludus.gradus < MM)
        {
            _gradi(0.0f, -1.0f, I);
        }
        _gradi(0.0f, 0.0f, CCC);
        per (k = ZEPHYRUM; k < campus.numerus; k++)
        {
            constans Murus* w = campus.muri[ZEPHYRUM].murus;

            si (campus.res[k].cellula
                >= (i32)(w->ordines * w->loci * MURI_STRATA))
            {
                cunei[ZEPHYRUM]++;
                cunei[I] += ludus.stantes[k] ? I : ZEPHYRUM;
            }
            longe += campus.res[k].x < -3.5f && !ludus.stantes[k] ? I
                : ZEPHYRUM;
        }
        sigilla[j] = vorago_ludus_sigillum(&ludus);
    }
    imprimere("  lapides %u, formae sectorum %u, cunei %u, stant %u,"
        " sigillum %08x\n", omnes, formae, cunei[ZEPHYRUM], cunei[I],
        sigilla[ZEPHYRUM]);
    CREDO_VERUM (cunei[ZEPHYRUM] >= V * III);
    /* imi solius pilae stantis */
    CREDO_VERUM (cunei[I] <= cunei[ZEPHYRUM] / VI);
    CREDO_AEQUALIS_I32 (longe, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (sigilla[ZEPHYRUM], sigilla[I]);
}

/* iudicium vorago_mensurae.h: foramen minimum, per fundamenta omnia
 * ductum, murum quemque totum solvit */
interior vacuum
_sectio_minimi (
    Piscina* piscina)
{
    i32 j;

    imprimere("--- foramen minimum ---\n");
    CREDO_NECESSE (vorago_campus_legere(vorago_campi_textus(
        vorago_campi_quaerere("castrum")), &campus, piscina));
    per (j = ZEPHYRUM; j < campus.murorum; j++)
    {
        constans VoragoMurus* m = &campus.muri[j];
                       Murus* s = vorago_muri_statum_creare(m, piscina);
                         f32  radius = vorago_muri_minimum(m);
                         i32  lapsi = ZEPHYRUM;
                         i32  summa = ZEPHYRUM;
                         i32  loci;
                         i32  k;

        CREDO_NECESSE (s != NIHIL);
        loci = (i32)s->loci;
        per (k = ZEPHYRUM; k <= loci; k++)
        {
            StereometriaVector a = m->fundamenta[k % loci
                * MURI_STRATA + I];
            StereometriaVector b = m->fundamenta[(k + I) % loci
                * MURI_STRATA + I];

            /* murus rectus: fines non cohaerent */
            b = !m->praecepta.rotunda && k + I >= loci ? a : b;
            summa += (i32)vorago_murum_subruere(m, s,
                (a.x + b.x) * 0.5f, (a.z + b.z) * 0.5f, radius);
        }
        per (k = m->prima; k < m->prima + m->numerus; k++)
        {
            lapsi += s->status[campus.res[k].cellula] == MURI_LAPSA
                ? I : ZEPHYRUM;
        }
        imprimere("  murus %u: radius %.2f, lapides %u, lapsi %u\n", j,
            (f64)radius, m->numerus, lapsi);
        CREDO_VERUM (summa > ZEPHYRUM);
        CREDO_AEQUALIS_I32 (lapsi, m->numerus);
    }
}

/* manus incerta: turris quacumque via perficitur */
interior vacuum
_sectio_incerti (
    Piscina* piscina)
{
    i32 via;

    imprimere("--- manus incerta ---\n");
    CREDO_NECESSE (vorago_campus_legere(vorago_campi_textus(
        vorago_campi_quaerere("turris")), &campus, piscina));
    CREDO_NECESSE (vorago_ludus_creare(&ludus, &campus, NIHIL,
        piscina));
    per (via = I; via <= VI; via++)
    {
        VoragoDux dux;
              i32 alea     = via * 7919u;
              f32 error_x  = 0.0f;
              f32 error_z  = 0.0f;

        memset(&dux, ZEPHYRUM, magnitudo(dux));
        vorago_ludus_incipere(&ludus);
        dum (!ludus.vicit && ludus.gradus < GRADUS_MAXIMI)
        {
            VoragoVoluntas v = vorago_dux_voluntas(&dux, &ludus);

            si (ludus.gradus % XXX == ZEPHYRUM)
            {
                alea     = alea * 1103515245u + 12345u;
                error_x  = ((f32)((alea >> XVI) & 0x7fffu) / 32768.0f
                    - 0.5f) * 0.6f;
                alea     = alea * 1103515245u + 12345u;
                error_z  = ((f32)((alea >> XVI) & 0x7fffu) / 32768.0f
                    - 0.5f) * 0.6f;
            }
            v.x  += error_x;
            v.z  += error_z;
            v    = vorago_acta_rotundare(v);
            (vacuum)vorago_ludus_gradi(&ludus, &v, NIHIL);
        }
        imprimere("  via %u: gradus %u, reliquae %u\n", via,
            ludus.gradus, ludus.reliquae);
        CREDO_VERUM (ludus.vicit);
    }
}

interior b32
_recusatur (
    constans character* murus,
    constans character* causa,
               Piscina* piscina)
{
    character textus[DXII];

    sprintf(textus, "<campus titulus=\"t\" aspectus=\"turris\""
        " radius=\"12\"><res forma=\"cista\"/><murus %s/></campus>",
        murus);
    si (vorago_campus_legere(chorda_ex_literis(textus, piscina),
        &campus, piscina))
    {
        redde FALSUM;
    }
    imprimere("  %s\n", campus.causa);
    redde strstr(campus.causa, causa) != NIHIL;
}

interior vacuum
_sectio_recusati (
    Piscina* piscina)
{
    imprimere("--- recusantur ---\n");
    CREDO_VERUM (_recusatur("x=\"1\" radius=\"1.2\"",
        "cannot be built", piscina));
    CREDO_VERUM (_recusatur("x=\"1\"", "cannot be built", piscina));
    CREDO_VERUM (_recusatur("radius=\"3\" lapis=\"caseus\"",
        "unknown lapis", piscina));
    CREDO_VERUM (_recusatur("radius=\"3\" ordines=\"4.5\"",
        "whole number", piscina));
    CREDO_VERUM (_recusatur("radius=\"3\" fenestrae=\"ita\"",
        "verum or falsum", piscina));
    CREDO_VERUM (_recusatur("x=\"10\" radius=\"4\"",
        "outside the radius", piscina));
    CREDO_VERUM (_recusatur("radius=\"8\" passus=\"0.4\""
        " altitudo=\"0.3\" ordines=\"30\"", "too many stones",
        piscina));
}

s32
principale (vacuum)
{
    Piscina* piscina = piscina_generare_dynamicum(
        "probatio_vorago_murus", M * M);

    credo_aperire(piscina);
    _sectio_lapidum(piscina);
    _sectio_stantis(piscina);
    _sectio_subruti(piscina);
    _sectio_arcus(piscina);
    _sectio_minimi(piscina);
    _sectio_incerti(piscina);
    _sectio_recusati(piscina);
    credo_imprimere_compendium();
    {
        b32 praeteritus = credo_omnia_praeterierunt();

        credo_claudere();
        piscina_destruere(piscina);
        redde praeteritus ? ZEPHYRUM : I;
    }
}
