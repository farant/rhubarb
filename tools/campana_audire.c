/* tools/campana_audire.c - bin/campana_audire: campanas textu scriptas
 * (campana_liber.h) in plagulam WAV reddere
 *
 * Usus: bin/campana_audire LIBER.stml [-via X.wav] [-spatium SECUNDAE]
 *       [-finis SECUNDAE] [-metire] [NUMERUS...]
 *   NUMERUS = TITULUS[:ICTUS[:PASSUS[:DISTANTIA[:ECHO]]]]
 *     ICTUS      quot ictus (ordinarie I); 'angelus': ter tres et novem
 *     PASSUS     secundae inter ictus (2.4)
 *     DISTANTIA  metra (0); lucrum quoque cadit, ut in ludo
 *     ECHO       vis redeuntis, 0 .. 0.8 (0)
 *   sine NUMERO:  campanae omnes, ictus unus
 *   -finis:       quisque numerus post has secundas ab ultimo ictu
 *                 lenitur (ordinarie donec tacet)
 *   -metire:      quid in EXEMPLIS ipsis inveniatur: quaeque pars per
 *                 correlationem quaeritur, morae ex cadentia vera
 * Indicem scribit: quid qua secunda audiatur.
 */
/* <aedilis obiectum="build/fabrica/provenientia/campana_audire.c"/> */
#include "latina.h"
#include "campana.h"
#include "campana_liber.h"
#include "filum.h"
#include "internamentum.h"
#include "piscina.h"
#include "provenientia.h"
#include "sonus_wav.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

externus constans ProvenientiaRelatio provenientia_campana_audire;

#define SECUNDAE_MAXIMAE  600
#define NUMERI_MAXIMI     XXXII
#define ECHO_MORA         0.31f
#define PROPE             30.0      /* metra: intra haec lucrum I */

nomen structura {
     constans character* liber;
     constans character* via;
     constans character* numeri[NUMERI_MAXIMI];
                    i32  numerorum;
                 duplex  spatium;
                 duplex  finis;
                    b32  metitur;
} Optiones;

nomen structura {
    character titulus[LXIV];
          i32 ictus;
          b32 angelus;
       duplex passus;
       duplex distantia;
       duplex echo;
} Numerus;

interior b32
_optiones_legere (
     Optiones* o,
      integer  argc,
    character* argv[])
{
    integer k;

    memset(o, ZEPHYRUM, magnitudo(*o));
    o->spatium = 0.4;
    per (k = I; k < argc; k++)
    {
        si (strcmp(argv[k], "-metire") == ZEPHYRUM)
        {
            o->metitur = VERUM;
        }
        alioquin si (   strcmp(argv[k], "-via") == ZEPHYRUM
                     && k + I < argc)
        {
            k++;
            o->via = argv[k];
        }
        alioquin si (   strcmp(argv[k], "-spatium") == ZEPHYRUM
                     && k + I < argc)
        {
            k++;
            o->spatium = atof(argv[k]);
        }
        alioquin si (   strcmp(argv[k], "-finis") == ZEPHYRUM
                     && k + I < argc)
        {
            k++;
            o->finis = atof(argv[k]);
        }
        alioquin si (argv[k][ZEPHYRUM] == '-')
        {
            redde FALSUM;
        }
        alioquin si (!o->liber)
        {
            o->liber = argv[k];
        }
        alioquin si (o->numerorum < NUMERI_MAXIMI)
        {
            o->numeri[o->numerorum] = argv[k];
            o->numerorum++;
        }
        alioquin
        {
            redde FALSUM;
        }
    }
    redde o->liber && o->spatium >= 0.0 && o->spatium <= 10.0;
}

interior b32
_numerum_legere (
    constans character* textus,
               Numerus* n)
{
    character partes[V][LXIV];
          i32 pars  = ZEPHYRUM;
          i32 j     = ZEPHYRUM;

    memset(partes, ZEPHYRUM, magnitudo(partes));
    per (; *textus; textus++)
    {
        si (*textus == ':')
        {
            pars++;
            j = ZEPHYRUM;
            si (pars >= V)
            {
                redde FALSUM;
            }
        }
        alioquin si (j + I < LXIV)
        {
            partes[pars][j] = *textus;
            j++;
        }
    }
    strcpy(n->titulus, partes[ZEPHYRUM]);
    n->angelus    = strcmp(partes[I], "angelus") == ZEPHYRUM;
    n->ictus      = n->angelus ? XVIII
        : partes[I][ZEPHYRUM] ? (i32)atoi(partes[I]) : I;
    n->passus     = partes[II][ZEPHYRUM] ? atof(partes[II]) : 2.4;
    n->distantia  = partes[III][ZEPHYRUM] ? atof(partes[III]) : 0.0;
    n->echo       = partes[IV][ZEPHYRUM] ? atof(partes[IV]) : 0.0;
    redde n->ictus >= I && n->ictus <= C && n->passus >= 0.1
        && n->passus <= 60.0 && n->distantia >= 0.0;
}

/* vis sinus frequentiae @f in fenestra (Hann) @n exemplorum */
interior duplex
_correlatio (
    constans f32* x,
             i32  n,
          duplex  f)
{
    duplex a = 0.0;
    duplex b = 0.0;
    duplex w = 6.283185307179586 * f / (duplex)SONUS_FREQUENTIA;
       i32 k;

    per (k = ZEPHYRUM; k < n; k++)
    {
        duplex h = 0.5 - 0.5 * cos(6.283185307179586 * (duplex)k
            / (duplex)n);

        a += (duplex)x[k] * h * cos(w * (duplex)k);
        b += (duplex)x[k] * h * sin(w * (duplex)k);
    }
    redde sqrt(a * a + b * b) * 4.0 / (duplex)n;
}

/* pars @f: apex vis intra III centesimas, et mora ex duabus fenestris.
 * Fenestra dimidiae secundae pulsationem fere aequat */
interior vacuum
_partem_metiri (
    constans f32* x,
             i32  n,
          duplex  exspectata,
          duplex  mora,
          duplex  tonus)
{
       i32 fenestra    = SONUS_FREQUENTIA / II;
    duplex optima      = 0.0;
    duplex frequentia  = exspectata;
    duplex vis_i;
    duplex vis_ii;
    duplex spatium   = mora * 0.35;
       i32 passus;
       i32 k;

    fenestra  = mora < 1.5 ? SONUS_FREQUENTIA / VIII : fenestra;
    passus    = (i32)(spatium * (duplex)SONUS_FREQUENTIA);
    si (passus + fenestra > n)
    {
        redde;
    }
    per (k = ZEPHYRUM; k <= CXX; k++)
    {
        duplex f = exspectata * (0.97 + 0.0005 * (duplex)k);
        duplex v = _correlatio(x, fenestra, f);

        si (v > optima)
        {
            optima      = v;
            frequentia  = f;
        }
    }
    vis_i   = optima;
    vis_ii  = _correlatio(x + passus, fenestra, frequentia);
    printf("            %8.1f Hz  %6.3f x note  %6.1f dB  -60 dB in"
        " %5.1f s (set %.1f)\n", frequentia, frequentia / tonus,
        20.0 * log10(vis_i + 1.0e-9),
        vis_ii > 0.0 && vis_i > vis_ii
            ? 60.0 * spatium / (20.0 * log10(vis_i / vis_ii)) : 0.0,
        mora);
}

interior i32
_numerum_reddere (
           constans Optiones* o,
        constans CampanaLiber* liber,
            constans Numerus* n,
                         f32* exempla,
                         i32  locus,
                         i32  capacitas)
{
    constans CampanaLibriCampana* c = campana_libri_invenire(liber,
        n->titulus);
    CampanaIctus ictus;
          duplex t       = 0.0;
          duplex summum  = 0.0;
          duplex lucrum;
          duplex mora;
             f32 lenitas = 0.6f;
             i32 longa;
             i32 k;

    si (!c)
    {
        fprintf(stderr, "campana_audire: no bell named %s\n",
            n->titulus);
        redde ZEPHYRUM;
    }
    campana_ictum_parare(&ictus);
    ictus.distantia  = (f32)n->distantia;
    mora             = (duplex)campana_mora(&c->campana, &ictus, -58.0f)
        + 0.3;
    si (o->finis > 0.0 && mora > o->finis)
    {
        mora     = o->finis;
        lenitas  = (f32)(o->finis * 0.4);
    }
    longa = (i32)((mora + n->passus * (duplex)(n->ictus - I)
        + (n->angelus ? n->passus * 6.0 : 0.0) + 0.05)
        * (duplex)SONUS_FREQUENTIA);
    si (locus + longa >= capacitas)
    {
        fprintf(stderr, "campana_audire: more than %d seconds\n",
            SECUNDAE_MAXIMAE);
        redde ZEPHYRUM;
    }
    per (k = ZEPHYRUM; k < n->ictus; k++)
    {
        ictus.initium  = (f32)t;
        ictus.ordo     = k;
        ictus.vis      = 1.0f - 0.025f * (f32)((k * III) % V);
        campana_ictum_addere(&c->campana, &ictus, exempla + locus,
            longa);
        t += n->passus;
        si (n->angelus && k < IX && k % III == II)
        {
            t += n->passus * 2.0;
        }
    }
    si (n->echo > 0.0)
    {
        campanae_echo_addere(exempla + locus, longa, ECHO_MORA,
            (f32)n->echo);
    }
    campanae_finem_lenire(exempla + locus, longa, lenitas);
    si (o->metitur && n->ictus == I)
    {
        printf("  %s: note %.1f Hz, %.2f m, %.1f kg, clapper to %.0f"
            " Hz\n", n->titulus, (duplex)c->campana.mores.tonus,
            (duplex)c->campana.mores.diametrum,
            (duplex)c->campana.pondus, (duplex)c->campana.malleus);
        per (k = ZEPHYRUM; k + I < c->campana.numerus && k < XXIV;
             k += II)
        {
            _partem_metiri(exempla + locus, longa,
                0.5 * (duplex)(c->campana.modi[k].frequentia
                    + c->campana.modi[k + I].frequentia),
                (duplex)c->campana.modi[k].mora,
                (duplex)c->campana.mores.tonus);
        }
    }
    lucrum = (duplex)c->amplitudo;
    lucrum *= n->distantia > PROPE ? PROPE / n->distantia : 1.0;
    per (k = ZEPHYRUM; k < longa; k++)
    {
        duplex v = (duplex)exempla[locus + k] * lucrum;

        summum              = fabs(v) > summum ? fabs(v) : summum;
        v                   = v > 1.0 ? 1.0 : v < -1.0 ? -1.0 : v;
        exempla[locus + k]  = (f32)v;
    }
    printf("%7.2f s  %-14s %2u strokes  %5.1f m  note %6.1f Hz  %5.2f s"
        "  peak %.3f%s\n", (duplex)locus / (duplex)SONUS_FREQUENTIA,
        n->titulus, (insignatus integer)n->ictus, n->distantia,
        (duplex)c->campana.mores.tonus, (duplex)longa
        / (duplex)SONUS_FREQUENTIA, summum, summum > 1.0 ? " CLIPPED"
        : "");
    redde locus + longa
        + (i32)(o->spatium * (duplex)SONUS_FREQUENTIA);
}

integer
principale (
      integer   argc,
    character** argv)
{
              Optiones  o;
    CampanaLibriVitium  vitium;
          CampanaLiber* liber;
               Piscina* piscina;
               Numerus  n;
                   f32* exempla;
                   i32  capacitas  = SECUNDAE_MAXIMAE
                       * SONUS_FREQUENTIA;
                   i32 locus     = SONUS_FREQUENTIA / IV;
                   i32 k;
                   i32 omnes;
               integer exitus    = ZEPHYRUM;

    si (provenientia_respondere((s32)argc, argv,
        &provenientia_campana_audire))
    {
        redde ZEPHYRUM;
    }
    si (!_optiones_legere(&o, argc, argv))
    {
        fprintf(stderr,
            "usage: campana_audire SHEET.stml [-via X.wav]"
            " [-spatium SECONDS] [-finis SECONDS] [-metire]\n"
            "       [NAME[:STROKES[:INTERVAL[:METRES[:ECHO]]]]...]\n");
        redde II;
    }
    piscina = piscina_generare_dynamicum("campana_audire",
        (memoriae_index)MXXIV * MXXIV);
    si (!piscina)
    {
        redde I;
    }
    memset(&vitium, ZEPHYRUM, magnitudo(vitium));
    liber = campana_librum_legere(filum_legere_totum(o.liber, piscina),
        piscina, internamentum_creare(piscina), &vitium);
    exempla = (f32*)piscina_allocare(piscina,
        (memoriae_index)capacitas * magnitudo(f32));
    si (!liber || !exempla)
    {
        fprintf(stderr, "campana_audire: %s:%u: %s\n", o.liber,
            (insignatus integer)vitium.linea, vitium.causa);
        piscina_destruere(piscina);
        redde I;
    }
    memset(exempla, ZEPHYRUM,
        (memoriae_index)capacitas * magnitudo(f32));
    omnes = o.numerorum ? o.numerorum : liber->campanarum;
    per (k = ZEPHYRUM; k < omnes && locus; k++)
    {
        si (!_numerum_legere(o.numerorum ? o.numeri[k]
            : liber->campanae[k].titulus, &n))
        {
            fprintf(stderr, "campana_audire: not understood: %s\n",
                o.numeri[k]);
            locus = ZEPHYRUM;
            frange;
        }
        locus = _numerum_reddere(&o, liber, &n, exempla, locus,
            capacitas);
    }
    si (!locus)
    {
        exitus = I;
    }
    alioquin si (o.via)
    {
        locus = locus > capacitas ? capacitas : locus;
        exitus = sonus_wav_scribere(o.via, exempla, locus, I,
            SONUS_FREQUENTIA, piscina) ? ZEPHYRUM : I;
        printf("%s %s, %.2f s\n", exitus ? "NOT written:" : "written:",
            o.via, (duplex)locus / (duplex)SONUS_FREQUENTIA);
    }
    piscina_destruere(piscina);
    redde exitus;
}
