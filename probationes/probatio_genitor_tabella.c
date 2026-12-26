/* probatio_genitor_tabella.c - tabella parametrorum genitoris.
 *
 * Ordines (parametra, semen, tempus); electio circumit; mutatio
 * intra fines et versio; restitutio; semen novum determinatum;
 * tempus circumit; linea picta; pictura per mandata. Item scaenae
 * tabula gressus stabilis et locus vacuus. */

#include "latina.h"
#include "credo.h"
#include "piscina.h"
#include "internamentum.h"
#include "mandatum.h"
#include "statua.h"
#include "mundus_solum.h"
#include "genitor.h"
#include "genitor_betula.h"
#include "genitor_scaena.h"
#include "genitor_tabella.h"
#include "genitor_granitum.h"
#include "granitum.h"
#include <string.h>

interior Piscina*
_piscina (vacuum)
{
    redde piscina_generare_dynamicum("probatio_genitor_tabella",
        (memoriae_index)XVI * MXXIV * MXXIV);
}

interior vacuum
_sectio_ordines (
    CredoContextus* c)
{
    constans Genitor* g = genitor_betula();
      GenitorTabella  t;
      GenitorPetitio  p;

    (vacuum)c;
    genitor_tabella_initiare(&t, g, NIHIL);
    CREDO_AEQUALIS_S32 ((s32)genitor_tabella_ordines(&t),
        (s32)genitor_parametra_numerus(g) + II);
    CREDO_FALSUM (t.aperta);
    CREDO_AEQUALIS_S32 (t.electus, ZEPHYRUM);
    CREDO_AEQUALIS_S32 ((s32)t.versio, ZEPHYRUM);
    CREDO_VERUM (t.petitio.valores[ZEPHYRUM]
        == genitor_parametrum(g, ZEPHYRUM)->initialis);
    /* clausa: nec movetur nec mutatur */
    genitor_tabella_movere(&t, I);
    CREDO_AEQUALIS_S32 (t.electus, ZEPHYRUM);
    CREDO_FALSUM (genitor_tabella_mutare(&t, I));
    CREDO_FALSUM (genitor_tabella_semen_novare(&t));
    CREDO_FALSUM (genitor_tabella_tempus_movere(&t, I));
    CREDO_FALSUM (genitor_tabella_restituere(&t));
    CREDO_AEQUALIS_S32 ((s32)t.versio, ZEPHYRUM);
    /* aperta: electio circumit */
    CREDO_VERUM (genitor_tabella_commutare(&t));
    genitor_tabella_movere(&t, -I);
    CREDO_AEQUALIS_S32 (t.electus, (s32)genitor_parametra_numerus(g)
        + I);
    genitor_tabella_movere(&t, I);
    CREDO_AEQUALIS_S32 (t.electus, ZEPHYRUM);
    genitor_tabella_movere(&t, II);
    CREDO_AEQUALIS_S32 (t.electus, II);
    /* electio sola versionem non mutat */
    CREDO_AEQUALIS_S32 ((s32)t.versio, ZEPHYRUM);
    CREDO_FALSUM (genitor_tabella_commutare(&t));
    /* petitio data servatur; tempus cogitur */
    genitor_petitio_ordinaria(g, &p);
    p.valores[ZEPHYRUM]  = 12.0f;
    p.semen              = XLII;
    p.tempus_anni        = 7.0f;
    genitor_tabella_initiare(&t, g, &p);
    CREDO_VERUM (t.petitio.valores[ZEPHYRUM] == 12.0f);
    CREDO_AEQUALIS_S32 ((s32)t.petitio.semen, XLII);
    CREDO_VERUM (t.petitio.tempus_anni == 3.0f);
    /* sine genitore: vacua, nihil agit */
    genitor_tabella_initiare(&t, NIHIL, NIHIL);
    CREDO_AEQUALIS_S32 ((s32)genitor_tabella_ordines(&t), ZEPHYRUM);
    CREDO_FALSUM (genitor_tabella_commutare(&t));
    CREDO_FALSUM (t.aperta);
}

interior vacuum
_sectio_mutatio (
    CredoContextus* c)
{
    constans Genitor* g = genitor_betula();
      GenitorTabella  t;
                 s32  k;

    (vacuum)c;
    genitor_tabella_initiare(&t, g, NIHIL);
    (vacuum)genitor_tabella_commutare(&t);
    /* altitudo: 9.5, passus 0.5, fines 5 .. 16 */
    CREDO_VERUM (genitor_tabella_mutare(&t, I));
    CREDO_VERUM (t.petitio.valores[ZEPHYRUM] == 10.0f);
    CREDO_AEQUALIS_S32 ((s32)t.versio, I);
    CREDO_VERUM (genitor_tabella_mutare(&t, -III));
    CREDO_VERUM (t.petitio.valores[ZEPHYRUM] == 8.5f);
    CREDO_AEQUALIS_S32 ((s32)t.versio, II);
    /* gradus nullus: nihil */
    CREDO_FALSUM (genitor_tabella_mutare(&t, ZEPHYRUM));
    CREDO_AEQUALIS_S32 ((s32)t.versio, II);
    /* in fine sistit et versio non crescit */
    per (k = ZEPHYRUM; k < XL; k++)
    {
        (vacuum)genitor_tabella_mutare(&t, I);
    }
    CREDO_VERUM (t.petitio.valores[ZEPHYRUM] == 16.0f);
    k = (s32)t.versio;
    CREDO_FALSUM (genitor_tabella_mutare(&t, I));
    CREDO_AEQUALIS_S32 ((s32)t.versio, k);
    /* alii ordines non tanguntur */
    CREDO_VERUM (t.petitio.valores[I] == genitor_parametrum(g,
        I)->initialis);
    /* restitutio */
    CREDO_VERUM (genitor_tabella_restituere(&t));
    CREDO_VERUM (t.petitio.valores[ZEPHYRUM] == 9.5f);
    CREDO_AEQUALIS_S32 ((s32)t.versio, k + I);
    CREDO_FALSUM (genitor_tabella_restituere(&t));
    CREDO_AEQUALIS_S32 ((s32)t.versio, k + I);
}

interior vacuum
_sectio_semen_tempus (
    CredoContextus* c)
{
    constans Genitor* g = genitor_betula();
      GenitorTabella  t;
      GenitorTabella  u;
                 i32  primum;

    (vacuum)c;
    genitor_tabella_initiare(&t, g, NIHIL);
    (vacuum)genitor_tabella_commutare(&t);
    /* ordo seminis: I addit, circumit */
    genitor_tabella_movere(&t, (s32)genitor_parametra_numerus(g));
    CREDO_VERUM (genitor_tabella_mutare(&t, III));
    CREDO_AEQUALIS_S32 ((s32)t.petitio.semen, III);
    CREDO_VERUM (genitor_tabella_mutare(&t, -IV));
    CREDO_AEQUALIS_S32 ((s32)t.petitio.semen,
        (s32)GENITOR_SEMEN_MAXIMUM);
    CREDO_VERUM (genitor_tabella_mutare(&t, I));
    CREDO_AEQUALIS_S32 ((s32)t.petitio.semen, ZEPHYRUM);
    CREDO_FALSUM (genitor_tabella_restituere(&t));
    /* semen novum: aliud, intra fines, determinatum, quisquis ordo */
    genitor_tabella_movere(&t, -(s32)genitor_parametra_numerus(g));
    CREDO_AEQUALIS_S32 ((s32)t.versio, III);
    CREDO_VERUM (genitor_tabella_semen_novare(&t));
    primum = t.petitio.semen;
    CREDO_VERUM (primum != ZEPHYRUM);
    CREDO_VERUM (primum <= GENITOR_SEMEN_MAXIMUM);
    CREDO_AEQUALIS_S32 ((s32)t.versio, IV);
    CREDO_VERUM (genitor_tabella_semen_novare(&t));
    CREDO_VERUM (t.petitio.semen != primum);
    genitor_tabella_initiare(&u, g, NIHIL);
    (vacuum)genitor_tabella_commutare(&u);
    (vacuum)genitor_tabella_semen_novare(&u);
    CREDO_AEQUALIS_S32 ((s32)u.petitio.semen, (s32)primum);
    /* valores parametrorum integri */
    CREDO_VERUM (t.petitio.valores[ZEPHYRUM] == 9.5f);
    /* tempus: aestas initio; circumit utroque */
    CREDO_VERUM (u.petitio.tempus_anni == (f32)GENITOR_AESTAS);
    CREDO_VERUM (genitor_tabella_tempus_movere(&u, I));
    CREDO_VERUM (u.petitio.tempus_anni == (f32)GENITOR_AUTUMNUS);
    CREDO_VERUM (genitor_tabella_tempus_movere(&u, II));
    CREDO_VERUM (u.petitio.tempus_anni == (f32)GENITOR_VER);
    CREDO_VERUM (genitor_tabella_tempus_movere(&u, -I));
    CREDO_VERUM (u.petitio.tempus_anni == (f32)GENITOR_HIEMS);
    CREDO_FALSUM (genitor_tabella_tempus_movere(&u, ZEPHYRUM));
    /* ordo temporis: mutare idem agit; restitutio aestatem dat */
    genitor_tabella_movere(&u, -I);
    CREDO_AEQUALIS_S32 (u.electus, (s32)genitor_parametra_numerus(g)
        + I);
    CREDO_VERUM (genitor_tabella_mutare(&u, I));
    CREDO_VERUM (u.petitio.tempus_anni == (f32)GENITOR_VER);
    CREDO_VERUM (genitor_tabella_restituere(&u));
    CREDO_VERUM (u.petitio.tempus_anni == (f32)GENITOR_AESTAS);
    CREDO_FALSUM (genitor_tabella_restituere(&u));
    /* ordo seminis restitutus: 0 */
    genitor_tabella_movere(&u, -I);
    CREDO_VERUM (genitor_tabella_restituere(&u));
    CREDO_AEQUALIS_S32 ((s32)u.petitio.semen, ZEPHYRUM);
}

interior vacuum
_sectio_pictura (
    CredoContextus* c)
{
       constans Genitor* g        = genitor_betula();
                Piscina* piscina  = _piscina();
    InternamentumChorda* intern   = internamentum_creare(piscina);
                Mandata* md       = mandata_creare(piscina, intern);
         GenitorTabella  t;
              character  linea[GENITOR_TABELLA_LINEA_MAXIMA];
                    s32  latitudo = ZEPHYRUM;
                    s32  altitudo = ZEPHYRUM;
                    i32  n;
                    i32  k;
                    i32  textus   = ZEPHYRUM;
                    i32  impleta  = ZEPHYRUM;

    (vacuum)c;
    genitor_tabella_initiare(&t, g, NIHIL);
    /* lineae: latitudo fixa, descriptio initio, valor in fine */
    CREDO_VERUM (genitor_tabella_lineam(&t, ZEPHYRUM, linea));
    CREDO_AEQUALIS_S32 ((s32)strlen(linea),
        (s32)GENITOR_TABELLA_COLUMNAE);
    CREDO_VERUM (strncmp(linea, genitor_parametrum(g,
        ZEPHYRUM)->descriptio,
        strlen(genitor_parametrum(g, ZEPHYRUM)->descriptio))
            == ZEPHYRUM);
    CREDO_VERUM (strncmp(linea + XXVIII, "9.50 ", V) == ZEPHYRUM);
    /* sine dispersione: spatia in fine */
    CREDO_VERUM (strcmp(linea + XXXIII, "       ") == ZEPHYRUM);
    /* passus integer sine parte fracta (trunci: 1) */
    CREDO_VERUM (genitor_tabella_lineam(&t, I, linea));
    CREDO_VERUM (strncmp(linea + XXX, " 1 ", III) == ZEPHYRUM);
    CREDO_VERUM (genitor_tabella_lineam(&t,
        (s32)genitor_parametra_numerus(g),
        linea));
    CREDO_VERUM (strncmp(linea, "seed ", V) == ZEPHYRUM);
    CREDO_VERUM (strncmp(linea + XXX, " 0 ", III) == ZEPHYRUM);
    CREDO_VERUM (genitor_tabella_lineam(&t,
        (s32)genitor_parametra_numerus(g) + I,
        linea));
    CREDO_VERUM (strncmp(linea, "season ", VII) == ZEPHYRUM);
    CREDO_VERUM (strncmp(linea + XXVI, "summer ", VII) == ZEPHYRUM);
    /* extra fines: vacua */
    CREDO_FALSUM (genitor_tabella_lineam(&t,
        (s32)genitor_parametra_numerus(g) + II,
        linea));
    CREDO_AEQUALIS_S32 ((s32)linea[ZEPHYRUM], ZEPHYRUM);
    CREDO_FALSUM (genitor_tabella_lineam(&t, -I, linea));
    /* clausa nihil pingit */
    genitor_tabella_pingere(&t, md, C, L, II);
    CREDO_AEQUALIS_S32 ((s32)mandata_numerus(md), ZEPHYRUM);
    /* aperta: fundus, limbus, fascia electi; titulus, ordines,
     * auxilium */
    (vacuum)genitor_tabella_commutare(&t);
    genitor_tabella_movere(&t, II);
    genitor_tabella_pingere(&t, md, C, L, II);
    genitor_tabella_mensura(&t, I, &latitudo, &altitudo);
    n = mandata_numerus(md);
    per (k = ZEPHYRUM; k < n; k++)
    {
        Mandatum* m = mandata_obtinere(md, k);

        si (m->genus == MANDATUM_TEXTUS)
        {
            textus++;
        }
        si (m->genus == MANDATUM_RECTANGULUM && m->impletum)
        {
            impleta++;
        }
    }
    CREDO_AEQUALIS_S32 ((s32)textus, (s32)genitor_parametra_numerus(g)
        + VI);
    CREDO_AEQUALIS_S32 ((s32)impleta, II);
    /* linea ultima (auxilium tertium) intra tabellam est, et
     * tabella linea plena longior non est */
    {
        s32 infimus = ZEPHYRUM;

        per (k = ZEPHYRUM; k < n; k++)
        {
            Mandatum* m = mandata_obtinere(md, k);

            si (m->genus == MANDATUM_TEXTUS && m->fines.y > infimus)
            {
                infimus = m->fines.y;
            }
        }
        CREDO_VERUM (infimus + XI <= altitudo);
        CREDO_VERUM (infimus + XI + XI > altitudo);
    }
    {
        Mandatum* coetus = mandata_obtinere(md, ZEPHYRUM);
        Mandatum* fundus = mandata_obtinere(md, I);
        Mandatum* fascia = NIHIL;

        /* coetus scalatus in angulo dato; intus ab origine, mensura
         * una */
        CREDO_AEQUALIS_S32 ((s32)coetus->genus, (s32)MANDATUM_COETUS);
        CREDO_AEQUALIS_S32 (coetus->fines.x, C);
        CREDO_AEQUALIS_S32 (coetus->fines.y, L);
        CREDO_AEQUALIS_S32 (coetus->fines.latitudo, latitudo * II);
        CREDO_AEQUALIS_S32 (coetus->fines.altitudo, altitudo * II);
        CREDO_AEQUALIS_S32 ((s32)coetus->scala, II);
        CREDO_AEQUALIS_S32 ((s32)coetus->magnitudo_arboris, (s32)n);
        CREDO_AEQUALIS_S32 (fundus->fines.x, ZEPHYRUM);
        CREDO_AEQUALIS_S32 (fundus->fines.y, ZEPHYRUM);
        CREDO_AEQUALIS_S32 (fundus->fines.latitudo, latitudo);
        CREDO_AEQUALIS_S32 (fundus->fines.altitudo, altitudo);
        per (k = II; k < n; k++)
        {
            Mandatum* m = mandata_obtinere(md, k);

            si (m->genus == MANDATUM_RECTANGULUM && m->impletum)
            {
                fascia = m;
            }
        }
        CREDO_NON_NIHIL (fascia);
        si (fascia)
        {
             Mandatum* tertius  = NIHIL;
                  i32  visi     = ZEPHYRUM;

            /* fascia in linea ordinis electi (tertii) iacet */
            per (k = ZEPHYRUM; k < n; k++)
            {
                Mandatum* m = mandata_obtinere(md, k);

                si (m->genus == MANDATUM_TEXTUS && visi++ == III)
                {
                    tertius = m;
                }
            }
            CREDO_NON_NIHIL (tertius);
            CREDO_VERUM (tertius && fascia->fines.y <= tertius->fines.y
                && fascia->fines.y + fascia->fines.altitudo
                    > tertius->fines.y);
            CREDO_VERUM (fascia->fines.x >= ZEPHYRUM
                && fascia->fines.x + fascia->fines.latitudo
                    <= latitudo);
        }
    }
    CREDO_VERUM (latitudo > GENITOR_TABELLA_COLUMNAE * VI);
    /* mensura scalata; scala ex altitudine picturae */
    {
        s32 lata = ZEPHYRUM;
        s32 alta = ZEPHYRUM;

        genitor_tabella_mensura(&t, III, &lata, &alta);
        CREDO_AEQUALIS_S32 (lata, latitudo * III);
        CREDO_AEQUALIS_S32 (alta, altitudo * III);
        genitor_tabella_mensura(&t, ZEPHYRUM, &lata, NIHIL);
        CREDO_AEQUALIS_S32 (lata, latitudo);
        CREDO_AEQUALIS_S32 ((s32)genitor_tabella_scala(&t,
            altitudo * II + XVI, VIII), II);
        CREDO_AEQUALIS_S32 ((s32)genitor_tabella_scala(&t,
            altitudo * II + XV, VIII), I);
        CREDO_AEQUALIS_S32 ((s32)genitor_tabella_scala(&t,
            altitudo * III + XVI, VIII), III);
        CREDO_AEQUALIS_S32 ((s32)genitor_tabella_scala(&t, X, VIII),
            I);
        CREDO_AEQUALIS_S32 ((s32)genitor_tabella_scala(&t, 100000,
            VIII), IV);
    }
    piscina_destruere(piscina);
}

interior vacuum
_sectio_dispersio (
    CredoContextus* c)
{
    constans Genitor* g = genitor_betula();
      GenitorTabella  t;
      GenitorTabella  u;
           character  linea[GENITOR_TABELLA_LINEA_MAXIMA];
           character  textus[XVI * MXXIV];
                 s32  k;
                 i32  n;

    (vacuum)c;
    genitor_tabella_initiare(&t, g, NIHIL);
    /* clausa: nihil */
    CREDO_FALSUM (genitor_tabella_dispersionem_mutare(&t, I));
    (vacuum)genitor_tabella_commutare(&t);
    /* altitudo: passus 0.5, fines 5 .. 16: dispersio 0 .. 5.5 */
    CREDO_FALSUM (genitor_tabella_dispersionem_mutare(&t, -I));
    CREDO_FALSUM (genitor_tabella_dispersionem_mutare(&t, ZEPHYRUM));
    CREDO_AEQUALIS_S32 ((s32)t.versio, ZEPHYRUM);
    CREDO_VERUM (genitor_tabella_dispersionem_mutare(&t, III));
    CREDO_VERUM (t.dispersiones[ZEPHYRUM] == 1.5f);
    CREDO_AEQUALIS_S32 ((s32)t.versio, I);
    /* valor ipse non mutatur; alii ordines integri */
    CREDO_VERUM (t.petitio.valores[ZEPHYRUM] == 9.5f);
    CREDO_VERUM (t.dispersiones[I] == 0.0f);
    CREDO_VERUM (genitor_tabella_lineam(&t, ZEPHYRUM, linea));
    CREDO_VERUM (strcmp(linea + XXXIII, "+-1.50 ") == ZEPHYRUM);
    per (k = ZEPHYRUM; k < XL; k++)
    {
        (vacuum)genitor_tabella_dispersionem_mutare(&t, I);
    }
    CREDO_VERUM (t.dispersiones[ZEPHYRUM] == 5.5f);
    CREDO_FALSUM (genitor_tabella_dispersionem_mutare(&t, I));
    /* passus integer: sine parte fracta */
    genitor_tabella_movere(&t, I);
    CREDO_VERUM (genitor_tabella_dispersionem_mutare(&t, I));
    CREDO_VERUM (genitor_tabella_lineam(&t, I, linea));
    CREDO_VERUM (strcmp(linea + XXXIII, "+-1    ") == ZEPHYRUM);
    /* restitutio dispersionem quoque tollit, etiam valore initiali */
    CREDO_VERUM (genitor_tabella_restituere(&t));
    CREDO_VERUM (t.dispersiones[I] == 0.0f);
    CREDO_FALSUM (genitor_tabella_restituere(&t));
    /* semen et tempus dispersionem non habent */
    genitor_tabella_movere(&t, (s32)genitor_parametra_numerus(g) - I);
    CREDO_FALSUM (genitor_tabella_dispersionem_mutare(&t, I));
    genitor_tabella_movere(&t, I);
    CREDO_FALSUM (genitor_tabella_dispersionem_mutare(&t, I));

    /* status scriptus et relectus */
    genitor_tabella_movere(&t, I);
    (vacuum)genitor_tabella_mutare(&t, V);
    (vacuum)genitor_tabella_semen_novare(&t);
    (vacuum)genitor_tabella_tempus_movere(&t, II);
    CREDO_AEQUALIS_S32 ((s32)genitor_tabella_scribere(&t, textus, C),
        ZEPHYRUM);
    CREDO_AEQUALIS_S32 ((s32)genitor_tabella_scribere(NIHIL, textus,
        XVI * MXXIV), ZEPHYRUM);
    n = genitor_tabella_scribere(&t, textus, XVI * MXXIV);
    CREDO_VERUM (n > ZEPHYRUM);
    CREDO_AEQUALIS_S32 ((s32)strlen(textus), (s32)n);
    CREDO_VERUM (strncmp(textus, "genitor betula\nsemen ", XXI)
        == ZEPHYRUM);
    CREDO_VERUM (strstr(textus, "\ntempus 3\n") != NIHIL);
    CREDO_VERUM (strstr(textus, "\npar altitudo 12.0000 5.5000\n")
        != NIHIL);
    CREDO_VERUM (strstr(textus,
        "\nmandatum bin/genitor pingere betula -o X.png -semen ")
        != NIHIL);
    CREDO_VERUM (strstr(textus, " -tempus 3 -par altitudo=12.0000 ")
        != NIHIL);
    genitor_tabella_initiare(&u, g, NIHIL);
    CREDO_VERUM (genitor_tabella_legere(&u, textus));
    CREDO_AEQUALIS_S32 ((s32)u.versio, I);
    CREDO_FALSUM (u.aperta);
    CREDO_AEQUALIS_S32 ((s32)u.petitio.semen, (s32)t.petitio.semen);
    CREDO_VERUM (u.petitio.tempus_anni == 3.0f);
    CREDO_VERUM (memcmp(u.petitio.valores, t.petitio.valores,
        (memoriae_index)genitor_parametra_numerus(g) * magnitudo(f32))
            == ZEPHYRUM);
    CREDO_VERUM (memcmp(u.dispersiones, t.dispersiones,
        (memoriae_index)genitor_parametra_numerus(g) * magnitudo(f32))
            == ZEPHYRUM);
    /* fines coguntur; ignota et lineae aliae neglegenda; sine linea
     * ultima nova */
    genitor_tabella_initiare(&u, g, NIHIL);
    CREDO_VERUM (genitor_tabella_legere(&u,
        "nugae\npar altitudo 99 99\npar ignotum 3 3\nsemen 9999999\n"
        "tempus 6\npar trunci 2 -4"));
    CREDO_VERUM (u.petitio.valores[ZEPHYRUM] == 16.0f);
    CREDO_VERUM (u.dispersiones[ZEPHYRUM] == 5.5f);
    CREDO_VERUM (u.petitio.valores[I] == 2.0f);
    CREDO_VERUM (u.dispersiones[I] == 0.0f);
    CREDO_AEQUALIS_S32 ((s32)u.petitio.semen,
        (s32)GENITOR_SEMEN_MAXIMUM);
    CREDO_VERUM (u.petitio.tempus_anni == 2.0f);
    /* genitor alius: nihil legitur */
    genitor_tabella_initiare(&u, g, NIHIL);
    CREDO_FALSUM (genitor_tabella_legere(&u,
        "genitor quercus\npar altitudo 12 1\n"));
    CREDO_VERUM (u.petitio.valores[ZEPHYRUM] == 9.5f);
    CREDO_AEQUALIS_S32 ((s32)u.versio, ZEPHYRUM);
    CREDO_FALSUM (genitor_tabella_legere(&u, NIHIL));
    CREDO_FALSUM (genitor_tabella_legere(NIHIL, textus));
}

interior vacuum
_sectio_scaena_stabilis (
    CredoContextus* c)
{
           constans Genitor* g        = genitor_betula();
                    Piscina* piscina  = _piscina();
    GenitorScaenaDescriptio  d;
              GenitorScaena* s;
              GenitorScaena* altera;
                MundusSolum  tabula;
                MundusSolum  parva;
                     Statua* vacuus;
                         i8* genera;
             memoriae_index  n;

    (vacuum)c;
    memset(&tabula, ZEPHYRUM, magnitudo(tabula));
    genitor_scaena_descriptio_ordinaria(g, NIHIL, &d);
    s = genitor_scaena_struere(&d, piscina);
    CREDO_NON_NIHIL (s);
    CREDO_FALSUM (genitor_scaena_solum_transcribere(NIHIL, &tabula,
        piscina));
    CREDO_FALSUM (genitor_scaena_solum_transcribere(s, NIHIL, piscina));
    /* vacua sine piscina: non potest */
    CREDO_FALSUM (genitor_scaena_solum_transcribere(s, &tabula, NIHIL));
    CREDO_NIHIL (tabula.genera);
    CREDO_VERUM (genitor_scaena_solum_transcribere(s, &tabula,
        piscina));
    n = (memoriae_index)tabula.latitudo * tabula.altitudo;
    CREDO_AEQUALIS_S32 ((s32)tabula.latitudo,
        (s32)genitor_scaena_solum(s)->latitudo);
    CREDO_VERUM (tabula.genera != genitor_scaena_solum(s)->genera);
    CREDO_VERUM (memcmp(tabula.genera, genitor_scaena_solum(s)->genera,
        n) == ZEPHYRUM);
    CREDO_VERUM (memcmp(tabula.altitudines,
        genitor_scaena_solum(s)->altitudines, n * magnitudo(f32))
        == ZEPHYRUM);
    CREDO_VERUM (tabula.origo_x == genitor_scaena_solum(s)->origo_x);
    /* scaena altera (truncus crassior, semen aliud): eadem memoria,
     * contenta nova */
    genera = tabula.genera;
    d.regulae[ZEPHYRUM].obstaculum = 2.0f;
    d.regulae[I].semen = d.regulae[I].semen + I;
    altera = genitor_scaena_struere(&d, piscina);
    CREDO_VERUM (genitor_scaena_solum_transcribere(altera, &tabula,
        NIHIL));
    CREDO_VERUM (tabula.genera == genera);
    CREDO_VERUM (memcmp(tabula.genera,
        genitor_scaena_solum(altera)->genera, n) == ZEPHYRUM);
    CREDO_VERUM (memcmp(tabula.genera, genitor_scaena_solum(s)->genera,
        n) != ZEPHYRUM);
    /* mensurae aliae: negatur, nihil mutatur */
    parva           = tabula;
    parva.latitudo  = tabula.latitudo - I;
    CREDO_FALSUM (genitor_scaena_solum_transcribere(altera, &parva,
        piscina));
    /* locus vacuus: finitus, sine triangulis */
    vacuus = genitor_scaena_locus_vacuus(piscina);
    CREDO_NON_NIHIL (vacuus);
    CREDO_AEQUALIS_S32 ((s32)vacuus->nodorum, I);
    CREDO_AEQUALIS_S32 ((s32)vacuus->retium, ZEPHYRUM);
    CREDO_VERUM (vacuus->unitates_mundi);
    CREDO_NIHIL (genitor_scaena_locus_vacuus(NIHIL));
    piscina_destruere(piscina);
}

/* status datus (configuratio electa) in tabellam */
interior vacuum
_sectio_status_positus (
    CredoContextus* c)
{
    constans Genitor* g = genitor_betula();
      GenitorTabella  t;
      GenitorPetitio  petitio;
                 f32  dispersiones[GENITOR_PARAMETRA_MAXIMA];
                 s32  crassa = genitor_parametrum_invenire(g,
                     "crassitudo");
                 f32 summa;

    (vacuum)c;
    genitor_tabella_initiare(&t, g, NIHIL);
    (vacuum)genitor_tabella_commutare(&t);
    (vacuum)genitor_tabella_tempus_movere(&t, II);
    CREDO_VERUM (t.petitio.tempus_anni == (f32)GENITOR_HIEMS);
    t.electus = III;
    genitor_petitio_ordinaria(g, &petitio);
    memset(dispersiones, ZEPHYRUM, magnitudo(dispersiones));
    petitio.valores[ZEPHYRUM]  = 14.0f;
    petitio.valores[crassa]    = 1000.0f;
    petitio.semen              = XLII;
    petitio.tempus_anni        = (f32)GENITOR_VER;
    dispersiones[ZEPHYRUM]     = 1.5f;
    dispersiones[crassa]       = 1000.0f;
    summa = (genitor_parametrum(g, (i32)crassa)->maximum
        - genitor_parametrum(g, (i32)crassa)->minimum) * 0.5f;
    CREDO_VERUM (genitor_tabella_statum_ponere(&t, &petitio,
        dispersiones));
    CREDO_AEQUALIS_S32 ((s32)t.versio, II);
    CREDO_VERUM (t.petitio.valores[ZEPHYRUM] == 14.0f);
    CREDO_VERUM (t.petitio.valores[crassa]
        == genitor_parametrum(g, (i32)crassa)->maximum);
    CREDO_VERUM (t.dispersiones[ZEPHYRUM] == 1.5f);
    CREDO_VERUM (t.dispersiones[crassa] == summa);
    CREDO_AEQUALIS_S32 ((s32)t.petitio.semen, XLII);
    /* tempus anni, ordo electus et status apertionis manent */
    CREDO_VERUM (t.petitio.tempus_anni == (f32)GENITOR_HIEMS);
    CREDO_AEQUALIS_S32 (t.electus, III);
    CREDO_VERUM (t.aperta);
    /* sine dispersionibus: nullae */
    CREDO_VERUM (genitor_tabella_statum_ponere(&t, &petitio, NIHIL));
    CREDO_VERUM (t.dispersiones[ZEPHYRUM] == 0.0f);
    CREDO_AEQUALIS_S32 ((s32)t.versio, III);
    /* semen supra finem cogitur; dispersio negativa nulla */
    petitio.semen           = GENITOR_SEMEN_MAXIMUM + V;
    dispersiones[ZEPHYRUM]  = -3.0f;
    CREDO_VERUM (genitor_tabella_statum_ponere(&t, &petitio,
        dispersiones));
    CREDO_AEQUALIS_S32 ((s32)t.petitio.semen,
        (s32)GENITOR_SEMEN_MAXIMUM);
    CREDO_VERUM (t.dispersiones[ZEPHYRUM] == 0.0f);
    /* argumenta NIHIL, tabella sine genitore */
    CREDO_FALSUM (genitor_tabella_statum_ponere(NIHIL, &petitio,
        NIHIL));
    CREDO_FALSUM (genitor_tabella_statum_ponere(&t, NIHIL, NIHIL));
    CREDO_AEQUALIS_S32 ((s32)t.versio, IV);
    genitor_tabella_initiare(&t, NIHIL, NIHIL);
    CREDO_FALSUM (genitor_tabella_statum_ponere(&t, &petitio, NIHIL));
}

/* coetus: tabella genitoris familiae coetum unum monstrat */
interior vacuum
_sectio_coetus (
    CredoContextus* c)
{
    constans Genitor* g       = genitor_granitum();
    constans Genitor* betula  = genitor_betula();
      GenitorTabella  t;
      GenitorTabella  u;
           character  linea[GENITOR_TABELLA_LINEA_MAXIMA];
           character  textus[XVI * MXXIV];
                 s32  visi[GENITOR_PARAMETRA_MAXIMA + II];
                 s32  semen   = GRANITUM_PARAMETRA + III;
                 s32  tempus  = GRANITUM_PARAMETRA + IV;
                 s32  alta;
                 s32  prima;
                 i32  versio;
                 i32  k;

    (vacuum)c;
    /* genitor sine familia: coetus nulli, ordines omnes visi */
    genitor_tabella_initiare(&t, betula, NIHIL);
    (vacuum)genitor_tabella_commutare(&t);
    CREDO_AEQUALIS_S32 ((s32)genitor_tabella_coetus(&t), ZEPHYRUM);
    CREDO_FALSUM (genitor_tabella_coetum_movere(&t, I));
    CREDO_AEQUALIS_S32 (t.electus, ZEPHYRUM);
    CREDO_AEQUALIS_S32 ((s32)genitor_tabella_visi(&t, visi),
        (s32)genitor_tabella_ordines(&t));
    CREDO_AEQUALIS_S32 (visi[III], III);
    CREDO_FALSUM (genitor_tabella_lineam_coetus(&t, linea));
    CREDO_AEQUALIS_S32 ((s32)linea[ZEPHYRUM], ZEPHYRUM);
    CREDO_FALSUM (genitor_tabella_lineam_derivati(&t, ZEPHYRUM,
        linea));
    CREDO_VERUM (genitor_tabella_scribere(&t, textus, XVI * MXXIV)
        > ZEPHYRUM);
    CREDO_NIHIL (strstr(textus, "derivatum"));
    /* granitum: quattuor coetus familiae, unus proprius, unus
     * derivatorum */
    genitor_tabella_initiare(&t, g, NIHIL);
    CREDO_FALSUM (genitor_tabella_coetum_movere(&t, I));  /* clausa */
    (vacuum)genitor_tabella_commutare(&t);
    CREDO_AEQUALIS_S32 ((s32)genitor_tabella_coetus(&t), VI);
    CREDO_AEQUALIS_S32 (t.coetus, ZEPHYRUM);
    /* coetus primus: quinque mineralia, semen, tempus */
    CREDO_AEQUALIS_S32 ((s32)genitor_tabella_visi(&t, visi), VII);
    CREDO_AEQUALIS_S32 (visi[ZEPHYRUM], GRANITUM_QUARZUM);
    CREDO_AEQUALIS_S32 (visi[IV], GRANITUM_MICA);
    CREDO_AEQUALIS_S32 (visi[V], semen);
    CREDO_AEQUALIS_S32 (visi[VI], tempus);
    CREDO_AEQUALIS_S32 ((s32)genitor_tabella_visi(&t, NIHIL), VII);
    CREDO_VERUM (genitor_tabella_lineam_coetus(&t, linea));
    CREDO_VERUM (strcmp(linea, "< 1/6 2.1 mineral mix >")
        == ZEPHYRUM);
    /* motus inter visos solos, circumiens */
    genitor_tabella_movere(&t, IV);
    CREDO_AEQUALIS_S32 (t.electus, GRANITUM_MICA);
    genitor_tabella_movere(&t, I);
    CREDO_AEQUALIS_S32 (t.electus, semen);
    genitor_tabella_movere(&t, I);
    CREDO_AEQUALIS_S32 (t.electus, tempus);
    genitor_tabella_movere(&t, I);
    CREDO_AEQUALIS_S32 (t.electus, GRANITUM_QUARZUM);
    genitor_tabella_movere(&t, -I);
    CREDO_AEQUALIS_S32 (t.electus, tempus);
    genitor_tabella_movere(&t, -II);
    CREDO_AEQUALIS_S32 (t.electus, GRANITUM_MICA);
    /* coetus motus: ordo electus primus coetus novi; petitio non
     * mutatur */
    versio = t.versio;
    CREDO_VERUM (genitor_tabella_coetum_movere(&t, I));
    CREDO_AEQUALIS_S32 (t.coetus, I);
    CREDO_AEQUALIS_S32 (t.electus, GRANITUM_COLOR_ORTHOCLASII);
    CREDO_AEQUALIS_S32 ((s32)t.versio, (s32)versio);
    CREDO_AEQUALIS_S32 ((s32)genitor_tabella_visi(&t, visi), VI);
    CREDO_AEQUALIS_S32 (visi[III], GRANITUM_GENUS_OBSCURORUM);
    CREDO_AEQUALIS_S32 (visi[IV], semen);
    CREDO_VERUM (genitor_tabella_lineam_coetus(&t, linea));
    CREDO_VERUM (strcmp(linea, "< 2/6 2.2 colour >") == ZEPHYRUM);
    /* parametrum enumeratum: nomen pro numero */
    CREDO_VERUM (genitor_tabella_lineam(&t,
        GRANITUM_COLOR_ORTHOCLASII, linea));
    CREDO_AEQUALIS_S32 ((s32)strlen(linea), GENITOR_TABELLA_COLUMNAE);
    CREDO_VERUM (strncmp(linea, "2.2.1 K-feldspar hue", XX)
        == ZEPHYRUM);
    CREDO_NON_NIHIL (strstr(linea, "  white "));
    CREDO_VERUM (genitor_tabella_mutare(&t, III));
    CREDO_VERUM (genitor_tabella_lineam(&t,
        GRANITUM_COLOR_ORTHOCLASII, linea));
    CREDO_NON_NIHIL (strstr(linea, "   pink "));
    /* nomen breve sub valoribus stat: finis in columna XXXII */
    CREDO_AEQUALIS_S32 ((s32)(strstr(linea, "pink") - linea),
        XXVIII);
    /* nomen longum columnas dispersionis quoque tenet */
    CREDO_VERUM (genitor_tabella_mutare(&t, I));
    CREDO_VERUM (genitor_tabella_lineam(&t,
        GRANITUM_COLOR_ORTHOCLASII, linea));
    CREDO_AEQUALIS_S32 ((s32)strlen(linea), GENITOR_TABELLA_COLUMNAE);
    CREDO_VERUM (strcmp(linea + XXXI, "brick red") == ZEPHYRUM);
    /* cum dispersione: nomen truncatum et dispersio */
    CREDO_VERUM (genitor_tabella_dispersionem_mutare(&t, I));
    CREDO_VERUM (genitor_tabella_lineam(&t,
        GRANITUM_COLOR_ORTHOCLASII, linea));
    CREDO_NON_NIHIL (strstr(linea, "brick r +-1"));
    CREDO_AEQUALIS_S32 ((s32)strlen(linea), GENITOR_TABELLA_COLUMNAE);
    /* parametrum non enumeratum: numerus ut antea */
    CREDO_VERUM (genitor_tabella_lineam(&t,
        GRANITUM_TONUS_PLAGIOCLASII, linea));
    CREDO_NON_NIHIL (strstr(linea, "   0.30 "));
    /* coetus derivatorum: ultimus; semen et tempus soli visi */
    CREDO_VERUM (genitor_tabella_coetum_movere(&t, IV));
    CREDO_AEQUALIS_S32 (t.coetus, V);
    CREDO_AEQUALIS_S32 ((s32)genitor_tabella_visi(&t, visi), II);
    CREDO_AEQUALIS_S32 (visi[ZEPHYRUM], semen);
    CREDO_AEQUALIS_S32 (t.electus, semen);
    CREDO_VERUM (genitor_tabella_lineam_coetus(&t, linea));
    CREDO_VERUM (strcmp(linea, "< 6/6 derived (read only) >")
        == ZEPHYRUM);
    CREDO_VERUM (genitor_tabella_lineam_derivati(&t, GRANITUM_QUARZUM,
        linea));
    CREDO_VERUM (strncmp(linea, "quartz share", XII) == ZEPHYRUM);
    CREDO_NON_NIHIL (strstr(linea, "   0.28 "));
    CREDO_AEQUALIS_S32 ((s32)strlen(linea), GENITOR_TABELLA_COLUMNAE);
    CREDO_VERUM (genitor_tabella_lineam_derivati(&t,
        GRANITUM_DERIVATUM_CLASSIS, linea));
    CREDO_NON_NIHIL (strstr(linea, " medium "));
    CREDO_VERUM (genitor_tabella_lineam_derivati(&t,
        GRANITUM_DERIVATUM_ACIES, linea));
    CREDO_NON_NIHIL (strstr(linea, "2.4.3 edge sharpness"));
    CREDO_FALSUM (genitor_tabella_lineam_derivati(&t,
        GRANITUM_DERIVATA, linea));
    CREDO_AEQUALIS_S32 ((s32)linea[ZEPHYRUM], ZEPHYRUM);
    /* derivata petitionem sequuntur */
    CREDO_VERUM (genitor_tabella_coetum_movere(&t, -III));
    CREDO_AEQUALIS_S32 (t.coetus, II);
    CREDO_AEQUALIS_S32 (t.electus, GRANITUM_GRANUM);
    CREDO_VERUM (genitor_tabella_mutare(&t, XX));   /* 0.08 -> 0.48 */
    CREDO_VERUM (genitor_tabella_lineam_derivati(&t,
        GRANITUM_DERIVATUM_CLASSIS, linea));
    CREDO_NON_NIHIL (strstr(linea, " coarse "));
    /* circumit utrimque */
    CREDO_VERUM (genitor_tabella_coetum_movere(&t, IV));
    CREDO_AEQUALIS_S32 (t.coetus, ZEPHYRUM);
    CREDO_VERUM (genitor_tabella_coetum_movere(&t, -I));
    CREDO_AEQUALIS_S32 (t.coetus, V);
    /* coetus propriorum */
    CREDO_VERUM (genitor_tabella_coetum_movere(&t, -I));
    CREDO_VERUM (genitor_tabella_lineam_coetus(&t, linea));
    CREDO_VERUM (strcmp(linea, "< 5/6 preview block >") == ZEPHYRUM);
    CREDO_AEQUALIS_S32 (t.electus, GRANITUM_PARAMETRA);
    CREDO_AEQUALIS_S32 ((s32)genitor_tabella_visi(&t, visi), V);
    /* mensura eadem in omni coetu, et coetum maximum capit: titulus,
     * linea coetus, decem derivata + semen + tempus, tres auxilii */
    genitor_tabella_mensura(&t, I, NIHIL, &prima);
    /* XIII ordines et V lineae aliae, XI pixela quaeque, et limbi */
    CREDO_AEQUALIS_S32 (prima, CCX);
    per (k = ZEPHYRUM; k < VI; k++)
    {
        t.coetus = (s32)k;
        genitor_tabella_mensura(&t, I, NIHIL, &alta);
        CREDO_AEQUALIS_S32 (alta, prima);
    }
    genitor_tabella_initiare(&u, betula, NIHIL);
    genitor_tabella_mensura(&u, I, NIHIL, &alta);
    /* betula: XIII + II ordines; granitum: XI + I linea coetus */
    CREDO_VERUM (prima < alta);
    genitor_tabella_mensura(&t, II, NIHIL, &alta);
    CREDO_AEQUALIS_S32 (alta, prima * II);
    /* status scriptus derivata fert; lectus in tabellam novam
     * valores eosdem reddit */
    CREDO_VERUM (genitor_tabella_scribere(&t, textus, XVI * MXXIV)
        > ZEPHYRUM);
    CREDO_NON_NIHIL (strstr(textus, "par color_orthoclasii 4.0000"));
    CREDO_NON_NIHIL (strstr(textus, "derivatum classis_grani 2.0000"));
    CREDO_NON_NIHIL (strstr(textus, "derivatum pars_quarzi 0.2800"));
    CREDO_NON_NIHIL (strstr(textus, "par altitudo 8.0000"));
    genitor_tabella_initiare(&u, g, NIHIL);
    CREDO_VERUM (genitor_tabella_legere(&u, textus));
    /* textus quattuor figuras post punctum tenet */
    per (k = ZEPHYRUM; k < genitor_parametra_numerus(g); k++)
    {
        CREDO_F32_PROXIMUS (u.petitio.valores[k],
            t.petitio.valores[k], 0.0001f);
    }
    CREDO_VERUM (u.dispersiones[GRANITUM_COLOR_ORTHOCLASII] == 1.0f);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "coetus", _sectio_coetus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "ordines", _sectio_ordines, NIHIL, NIHIL, NIHIL, NIHIL },
    { "mutatio", _sectio_mutatio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "semen_tempus", _sectio_semen_tempus, NIHIL, NIHIL, NIHIL,
      NIHIL },
    { "pictura", _sectio_pictura, NIHIL, NIHIL, NIHIL, NIHIL },
    { "dispersio", _sectio_dispersio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "status_positus", _sectio_status_positus, NIHIL, NIHIL, NIHIL,
      NIHIL },
    { "scaena_stabilis", _sectio_scaena_stabilis, NIHIL, NIHIL, NIHIL,
      NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("genitor_tabella", SECTIONES);
}
