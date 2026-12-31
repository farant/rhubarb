/* tools/incolae_specimen.c - bin/incolae_specimen: incolae
 * (incola.h) iuxta exemplar GLB, in plagulam PNG
 *
 * Usus: bin/incolae_specimen [-exemplar GLB] [-caput] [-decem] [-femina] [-corvus]
 *       [-magnitudo LxA] [-basis VIA] [-tabula VIA]
 *   ordines: exemplar (si datum), subuculatus, mercator, agricola
 *   columnae: frons, obliquus, latus, tergum
 *   -decem: decem oppidani, quini in ordine (sine -exemplar)
 *   -femina: olitrix stans, deinde gradiens
 *   -corvus: corvus vestitus, deinde nudus
 *   -motus: quinque incolae stantes, loquentes, ambulantes; quadra
 *       VIA_0000.png ... ad pelliculam (ffmpeg -framerate 30)
 *   -scriba, -vidua, -diarius, -raedarius, -sarcinatrix: corvus, deinde meles eisdem vestibus
 *   -motus -corvus: item, corvi (et meles vidua)
 *   -opera: novem opera cum rebus suis, quina per actum
 *   -caput: capita sola, prope
 *   -tabula: tabulae colorum quoque VIA_mercator.png, VIA_agricola.png
 * Fenestra semper occulta est; exitus VIA.png.
 */

/* <aedilis obiectum="build/fabrica/provenientia/incolae_specimen.c"/> */

#include "latina.h"
#include "captura.h"
#include "delineare_mandata.h"
#include "filum.h"
#include "forma_locanda.h"
#include "imago_png.h"
#include "incola.h"
#include "incola_instrumenta.h"
#include "incola_motus.h"
#include "incola_vita.h"
#include "incola_vita_pictura.h"
#include "piscina.h"
#include "proscaenium.h"
#include "provenientia.h"
#include "statua_glb.h"
#include "statua_structor.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

externus constans ProvenientiaRelatio provenientia_incolae_specimen;

#define PI            3.14159265f
#define DIRECTORIUM   "build/incolae"
#define LOCATAE       CXXVIII
#define CAMPUS        14.0f
#define ALTITUDO_EXEMPLARIS  1.85f
#define ORDINES       X
#define COLUMNAE      IV
#define MOVENTES      V
#define FREQUENTIA    30.0f     /* quadra per secundam */
#define RADIUS_ORBIS  0.62f
#define ACTUS_QUADRA  CC        /* quadra per actum */

nomen structura {
    constans character* exemplar;
    constans character* basis;
    constans character* tabula;
                   i32  latitudo;
                   i32  altitudo;
                   b32  caput;
                   b32  decem;
                   b32  femina;
                   b32  corvus;
                   b32  vicus;    /* vita in vico ficto */
                   b32  motus;
                   b32  scriba;
                   b32  vidua;
                   b32  diarius;
                   b32  raedarius;
                   b32  sarcinatrix;
                   b32  opera;
} Optiones;

nomen structura {
         Piscina* piscina;
     Proscaenium  pro;
         Captura  captura;
    FormaLocanda  formae[ORDINES];
             i32  formarum;
             f32  celeritates[ORDINES];
    FormaLocanda  humus;
} Cursus;

interior integer
_usus (vacuum)
{
    fprintf(stderr,
        "usage: incolae_specimen [-exemplar GLB] [-caput] [-decem] [-femina] [-corvus] [-scriba] [-vidua] [-diarius] [-raedarius] [-sarcinatrix] [-motus] [-opera] [-vicus]"
        " [-magnitudo WxH]\n"
        "                        [-basis PATH] [-tabula PATH]\n"
        "Draws the townsfolk from four sides to PATH.png, below the"
        " model in GLB.\n"
        "-caput shows the heads alone. The window stays hidden.\n");
    redde II;
}

interior b32
_optiones_legere (
       Optiones*  o,
        integer   argc,
      character** argv)
{
    integer k;
    integer l;
    integer a;

    memset(o, ZEPHYRUM, magnitudo(*o));
    o->basis     = DIRECTORIUM "/incolae";
    o->latitudo  = 1600u;
    o->altitudo  = 1500u;
    per (k = I; k < argc; k++)
    {
        constans character* valor = k + I < argc ? argv[k + I] : NIHIL;

        si (strcmp(argv[k], "-caput") == ZEPHYRUM)
        {
            o->caput = VERUM;
            perge;
        }
        si (strcmp(argv[k], "-femina") == ZEPHYRUM)
        {
            o->femina = VERUM;
            perge;
        }
        si (strcmp(argv[k], "-opera") == ZEPHYRUM)
        {
            o->opera = VERUM;
            perge;
        }
        si (strcmp(argv[k], "-vicus") == ZEPHYRUM)
        {
            o->vicus = VERUM;
            perge;
        }
        si (strcmp(argv[k], "-motus") == ZEPHYRUM)
        {
            o->motus = VERUM;
            perge;
        }
        si (strcmp(argv[k], "-scriba") == ZEPHYRUM)
        {
            o->scriba = VERUM;
            o->corvus = VERUM;
            perge;
        }
        si (strcmp(argv[k], "-raedarius") == ZEPHYRUM)
        {
            o->raedarius  = VERUM;
            o->corvus     = VERUM;
            perge;
        }
        si (strcmp(argv[k], "-sarcinatrix") == ZEPHYRUM)
        {
            o->sarcinatrix  = VERUM;
            o->corvus       = VERUM;
            perge;
        }
        si (strcmp(argv[k], "-diarius") == ZEPHYRUM)
        {
            o->diarius  = VERUM;
            o->corvus   = VERUM;
            perge;
        }
        si (strcmp(argv[k], "-vidua") == ZEPHYRUM)
        {
            o->vidua   = VERUM;
            o->corvus  = VERUM;
            perge;
        }
        si (strcmp(argv[k], "-corvus") == ZEPHYRUM)
        {
            o->corvus = VERUM;
            perge;
        }
        si (strcmp(argv[k], "-decem") == ZEPHYRUM)
        {
            o->decem = VERUM;
            perge;
        }
        si (!valor)
        {
            redde FALSUM;
        }
        si (strcmp(argv[k], "-exemplar") == ZEPHYRUM)
        {
            o->exemplar = valor;
        }
        alioquin si (strcmp(argv[k], "-basis") == ZEPHYRUM)
        {
            o->basis = valor;
        }
        alioquin si (strcmp(argv[k], "-tabula") == ZEPHYRUM)
        {
            o->tabula = valor;
        }
        alioquin si (   strcmp(argv[k], "-magnitudo") == ZEPHYRUM
                     && sscanf(valor, "%dx%d", &l, &a) == II && l >= 160
                     && a >= 90 && l <= 7680 && a <= 4320)
        {
            o->latitudo = (i32)l;
            o->altitudo = (i32)a;
        }
        alioquin
        {
            redde FALSUM;
        }
        k++;
    }
    redde VERUM;
}

/* passus medius: articuli stolae cum cruribus eunt */
interior vacuum
_gradum_ponere (
    Statua* statua)
{
    hic_manens constans i32 QUI[VIII] = { INCOLAE_CRUS_SINISTRUM,
        INCOLAE_CRUS_DEXTRUM, INCOLAE_STOLA_ANTERIOR,
        INCOLAE_STOLA_POSTERIOR, INCOLAE_BRACCHIUM_SINISTRUM,
        INCOLAE_BRACCHIUM_DEXTRUM, INCOLAE_MANUS_SINISTRA,
        INCOLAE_MANUS_DEXTRA };
    hic_manens constans f32 GRADUS_X[VIII] = { -24.0f, 24.0f, -11.0f,
        11.0f, 9.0f, -9.0f, -7.0f, 7.0f };
    i32 k;

    per (k = ZEPHYRUM; k < VIII; k++)
    {
        StatuaNodus* nodus = &statua->nodi[QUI[k]];

        nodus->rotatio = stereometria_quaternio_multiplicare(
            stereometria_quaternio_ex_axe(stereometria_vector(1.0f,
                0.0f, 0.0f), GRADUS_X[k] * PI / 180.0f),
            nodus->rotatio);
    }
}

/* qui in pellicula moventur */
interior vacuum
_moventem_eligere (
    IncolaePraescriptum* p,
                    i32  index)
{
    hic_manens constans i32 QUI[MOVENTES] = { I, ZEPHYRUM, ZEPHYRUM, II,
        ZEPHYRUM };

    si (index == II)
    {
        incola_olitrix(p);
    }
    alioquin si (index == IV)
    {
        incola_corvus(p, VERUM);
    }
    alioquin
    {
        incola_oppidanus(p, QUI[index]);
    }
}

/* capsa staturae quietis: quantum spatii incola in ludo petat */
interior vacuum
_mensuras_scribere (
    constans Statua* statua)
{
    StereometriaMatrix matrices[INCOLAE_ARTICULI];
                   f32 minima[III];
                   f32 maxima[III];
                   i32 n;
                   i32 k;
                   i32 j;

    per (j = ZEPHYRUM; j < III; j++)
    {
        minima[j] = 1000.0f;
        maxima[j] = -1000.0f;
    }
    statua_positura(statua, -1, 0.0f, matrices);
    per (n = ZEPHYRUM; n < statua->nodorum; n++)
    {
        constans StatuaRete* rete;
                        i32  p;

        si (statua->nodi[n].rete < ZEPHYRUM)
        {
            perge;
        }
        rete = &statua->retia[statua->nodi[n].rete];
        per (p = ZEPHYRUM; p < rete->partium; p++)
        {
            constans StatuaPars* pars = &statua->partes[rete->pars_prima
                + p];

            per (k = ZEPHYRUM; k < pars->indicum; k++)
            {
                constans f32* v = statua->positiones + III
                    * statua->indices[pars->index_primus + k];
                constans f32* e = matrices[n].e;

                per (j = ZEPHYRUM; j < III; j++)
                {
                    f32 q = e[j] * v[ZEPHYRUM] + e[IV + j] * v[I]
                        + e[VIII + j] * v[II] + e[XII + j];

                    minima[j] = q < minima[j] ? q : minima[j];
                    maxima[j] = q > maxima[j] ? q : maxima[j];
                }
            }
        }
    }
    imprimere("  latus %.2f altum %.2f profundum %.2f\n",
        (duplex)(maxima[ZEPHYRUM] - minima[ZEPHYRUM]),
        (duplex)maxima[I], (duplex)(maxima[II] - minima[II]));
}

interior vacuum
_corvum_eligere (
    IncolaePraescriptum* p,
                    i32  index)
{
    commutatio (index)
    {
        casus ZEPHYRUM:
            incola_scriba(p);
            redde;
        casus I:
            incola_vidua(p);
            redde;
        casus III:
            incola_raedarius(p);
            redde;
        casus II:
            incola_diarius(p);
            redde;
        ordinarius:
            incola_sarcinatrix(p);
            redde;
    }
}

interior b32
_formas_parare (
               Cursus* cursus,
    constans Optiones* o)
{
    i32 k;

    si (o->exemplar)
    {
        StatuaFructus fructus = statua_glb_legere(filum_legere_totum(
            o->exemplar, cursus->piscina), cursus->piscina);

        si (   !fructus.successus || !forma_locanda_vestire(
            cursus->piscina, fructus.statua, ALTITUDO_EXEMPLARIS,
            &cursus->formae[cursus->formarum]))
        {
            fprintf(stderr, "incolae_specimen: cannot read %s\n",
                o->exemplar);
            redde FALSUM;
        }
        cursus->formarum++;
    }
    per (k = ZEPHYRUM; k
        < (o->motus ? (i32)MOVENTES : o->decem ? (i32)INCOLAE_OPPIDANI
        : o->femina || o->corvus ? (i32)II : (i32)III); k++)
    {
         constans character* titulus;
        IncolaePraescriptum  p;
                     Statua* statua;
                  character  via[CCLVI];

        si (o->motus)
        {
            titulus = "movens";
            si (o->corvus)
            {
                _corvum_eligere(&p, k);
            }
            alioquin
            {
                _moventem_eligere(&p, k);
            }
        }
        alioquin si (o->decem)
        {
            titulus = incola_oppidanus(&p, k);
        }
        alioquin si (   o->scriba || o->vidua || o->diarius
                     || o->raedarius || o->sarcinatrix)
        {
            titulus = o->scriba ? "scriba" : o->vidua ? "vidua"
                : o->diarius ? "diarius" : o->sarcinatrix
                ? "sarcinatrix" : "raedarius";
            si (o->scriba)
            {
                incola_scriba(&p);
            }
            alioquin si (o->vidua)
            {
                incola_vidua(&p);
            }
            alioquin si (o->sarcinatrix)
            {
                incola_sarcinatrix(&p);
            }
            alioquin si (o->diarius)
            {
                incola_diarius(&p);
            }
            alioquin
            {
                incola_raedarius(&p);
            }
            si (k)
            {
                /* eaedem vestes in mele */
                p.genus    = INCOLAE_GENUS_MELES;
                p.rostrum  = 1.0f;
            }
        }
        alioquin si (o->corvus)
        {
            titulus = k ? "corvus_nudus" : "corvus";
            incola_corvus(&p, k == ZEPHYRUM);
        }
        alioquin si (o->femina)
        {
            titulus = k ? "olitrix_gradiens" : "olitrix";
            incola_olitrix(&p);
        }
        alioquin si (k == ZEPHYRUM)
        {
            titulus = "subuculatus";
            incola_subuculatus(&p);
        }
        alioquin si (k == I)
        {
            titulus = "mercator";
            incola_ordinarius(&p);
        }
        alioquin
        {
            titulus = "agricola";
            incola_agricola(&p);
        }
        statua = incola_struere(&p, cursus->piscina);
        si (statua && o->femina && k)
        {
            _gradum_ponere(statua);
        }
        si (   statua && !incola_motus_addere(statua, &p,
            cursus->piscina))
        {
            statua = NIHIL;
        }
        cursus->celeritates[cursus->formarum] =
            incola_motus_celeritas(&p);
        si (   !statua || !forma_locanda_facere(cursus->piscina, statua,
            &cursus->formae[cursus->formarum]))
        {
            fprintf(stderr, "incolae_specimen: cannot build figure\n");
            redde FALSUM;
        }
        imprimere("%s: triangula %u, articuli %u, tabula %ux%u\n",
            titulus,
            (insignatus integer)(statua->indicum / III),
            (insignatus integer)statua->nodorum,
            (insignatus integer)statua->texturae->latitudo,
            (insignatus integer)statua->texturae->altitudo);
        _mensuras_scribere(statua);
        si (o->tabula)
        {
            sprintf(via, "%.200s_%s.png", o->tabula, titulus);
            (vacuum)imago_png_scribere(statua->texturae, via,
                cursus->piscina);
        }
        cursus->formarum++;
    }
    redde VERUM;
}

interior b32
_humum_struere (
    Cursus* cursus)
{
    StatuaStructor* s = statua_structor_creare(cursus->piscina);
               s32  m = statua_structor_materia(s, 176.0f, 170.0f,
                   156.0f, FALSUM);

    statua_structor_capsa(s, m, stereometria_vector(0.0f, -1.0f, 0.0f),
        stereometria_vector(60.0f, 1.0f, 60.0f));
    redde forma_locanda_finire(cursus->piscina, s, &cursus->humus);
}

/* ordo quisque scaena sua: lux et umbra eaedem */
interior b32
_ordinem_pingere (
               Cursus* cursus,
    constans Optiones* o,
                  i32  ordo)
{
    hic_manens constans f32 GYRI[COLUMNAE] = { 0.0f, 40.0f, 90.0f,
        180.0f };
      StatuaPictrixLux lux       = statua_pictrix_lux_ordinaria();
    StereometriaVector axis      = statua_oculi_axis(0.0f, 5.0f);
                   i32 columnae  = o->decem ? V : COLUMNAE;
                   i32 altum  = o->altitudo / (o->decem ? II
                       : cursus->formarum);
                   f32 visa    = o->caput ? 0.98f : 2.25f;
                   f32 medium  = o->caput ? 1.45f : 0.98f;
                   f32 passus = visa * (f32)o->latitudo / (f32)altum
                       / (f32)columnae;
                   f32 distantia = visa * 0.5f / (f32)tan((f64)(CAMPUS
                       * 0.5f * PI / 180.0f));
          StatuaOculus oculus;
                   i32 k;

    statua_locatae_vacare(cursus->pro.index);
    forma_locanda_addere(cursus->pro.index, &cursus->humus, 0.0f, 0.0f,
        0.0f, 0.0f);
    per (k = ZEPHYRUM; k < columnae; k++)
    {
        f32 x = ((f32)k - (f32)(columnae - I) * 0.5f) * passus;
        /* perspectiva: oculus ex medio spectat, figura contra gyratur */
        f32 g = (f32)atan2((f64)-x, (f64)distantia);

        forma_locanda_addere(cursus->pro.index, &cursus->formae[
            o->decem ? ordo * V + k : ordo], x, 0.0f, 0.0f, (o->decem
                ? 25.0f : GYRI[k]) * (o->corvus ? -1.0f : 1.0f) * PI
                    / 180.0f + g);
    }
    memset(&oculus, ZEPHYRUM, magnitudo(oculus));
    oculus.locus = stereometria_vector(-axis.x * distantia,
        medium - axis.y * distantia, -axis.z * distantia);
    oculus.gyrus            = 0.0f;
    oculus.inclinatio       = 5.0f;
    oculus.campus           = CAMPUS;
    oculus.prope            = 0.2f;
    oculus.illuminatum      = VERUM;
    oculus.lux              = stereometria_vector(-0.45f, 0.9f, 0.85f);
    lux.nebulae_densitas    = 0.0f;
    lux.umbrarum_distantia  = distantia + 6.0f;
    redde statua_locatae_parare(cursus->pro.index, cursus->pro.sp)
        == ZEPHYRUM && statua_locatae_scaenam_pingere(cursus->pro.index,
        cursus->pro.sp, &oculus, ZEPHYRUM, ordo * altum, o->latitudo,
        altum, &lux, NIHIL);
}

interior b32
_pingere (
               Cursus* cursus,
    constans Optiones* o)
{
    character via[CCLVI];
          b32 bene;
          i32 k;

    si (!pictrix_quadrum_incipere(cursus->pro.pictrix, RGB(CXX, CL,
        CLXXX)))
    {
        redde FALSUM;
    }
    bene = VERUM;
    per (k = ZEPHYRUM; k < (o->decem ? II : cursus->formarum); k++)
    {
        bene = _ordinem_pingere(cursus, o, k) && bene;
    }
    sprintf(via, "%.240s.png", o->basis);
    bene = bene && captura_quadrum_scribere(&cursus->captura,
        cursus->pro.pictrix, cursus->piscina, via);
    (vacuum)pictrix_praesentare(cursus->pro.pictrix);
    imprimere("incolae_specimen: %s\n", bene ? via : "fractum");
    redde bene;
}

/* actus tres: stare, loqui, in orbem ambulare; quadrum quodque
 * plagula propria */
interior b32
_quadrum_movere (
               Cursus* cursus,
    constans Optiones* o,
              Piscina* piscina,
                  i32  quadrum)
{
                StatuaOculus oculus;
            StatuaPictrixLux lux  = statua_pictrix_lux_ordinaria();
                   character via[CCLVI];
          StereometriaVector axis   = statua_oculi_axis(0.0f, 8.0f);
                         i32 actus  = quadrum / ACTUS_QUADRA;
                         f32 t = (f32)(quadrum % ACTUS_QUADRA)
                             / FREQUENTIA;
                         f32 distantia = 14.3f;
                         i32 k;

    si (!pictrix_quadrum_incipere(cursus->pro.pictrix, RGB(CXX, CL,
        CLXXX)))
    {
        redde FALSUM;
    }
    memset(&oculus, ZEPHYRUM, magnitudo(oculus));
    statua_locatae_vacare(cursus->pro.index);
    forma_locanda_addere(cursus->pro.index, &cursus->humus, 0.0f, 0.0f,
        0.0f, 0.0f);
    per (k = ZEPHYRUM; k < MOVENTES; k++)
    {
        FormaLocanda* f = &cursus->formae[k];
                 f32  x = ((f32)k - 2.0f) * 1.72f;
                 f32  z = 0.0f;
                 f32  g = (k < II ? 18.0f : k > II ? -18.0f : 0.0f) * PI
                     / 180.0f;

        si (actus == (i32)INCOLAE_CYCLUS_GRESSUS)
        {
            /* in orbem, pes stans non labatur */
            g  = t * cursus->celeritates[k] / RADIUS_ORBIS + (f32)k
                * 1.3f;
            x += RADIUS_ORBIS * (f32)sin((f64)g);
            z = RADIUS_ORBIS * (f32)cos((f64)g);
            g += PI * 0.5f;
        }
        /* actus quartus: qui bucinam non habet, stat */
        statua_positura(f->statua, actus < f->statua->cyclorum
            ? (s32)actus : (s32)INCOLAE_CYCLUS_QUIES, actus
                < (i32)INCOLAE_CYCLI ? t + (f32)k * 1.37f : t,
            f->matrices);
        forma_locanda_addere(cursus->pro.index, f, x, 0.0f, z, g);
    }
    oculus.locus = stereometria_vector(0.0f, 0.88f - axis.y
        * distantia, -axis.z * distantia);
    oculus.inclinatio       = 8.0f;
    oculus.campus           = CAMPUS;
    oculus.prope            = 0.2f;
    oculus.illuminatum      = VERUM;
    oculus.lux              = stereometria_vector(-0.45f, 0.9f, 0.85f);
    lux.nebulae_densitas    = 0.0f;
    lux.umbrarum_distantia  = distantia + 6.0f;
    si (   statua_locatae_parare(cursus->pro.index, cursus->pro.sp)
        != ZEPHYRUM
        || !statua_locatae_scaenam_pingere(cursus->pro.index,
            cursus->pro.sp, &oculus, ZEPHYRUM, ZEPHYRUM, o->latitudo,
            o->altitudo, &lux, NIHIL))
    {
        redde FALSUM;
    }
    sprintf(via, "%.230s_%04u.png", o->basis, (insignatus integer)
        quadrum);
    si (!captura_quadrum_scribere(&cursus->captura, cursus->pro.pictrix,
        piscina, via))
    {
        redde FALSUM;
    }
    (vacuum)pictrix_praesentare(cursus->pro.pictrix);
    redde VERUM;
}

interior b32
_motus_pingere (
               Cursus* cursus,
    constans Optiones* o)
{
    /* imagines captae hic, non in piscina pictricis: illa inter quadra
     * res suas tarde allocat */
    Piscina* piscina = piscina_generare_dynamicum("incolae_quadra",
        XVI << XX);
        b32 bene = piscina != NIHIL;
        i32 k;

    per (k = ZEPHYRUM; bene && k < ((i32)INCOLAE_CYCLI
        + (o->corvus ? (i32)I : (i32)ZEPHYRUM)) * ACTUS_QUADRA;
        k++)
    {
        bene = _quadrum_movere(cursus, o, piscina, k);
        piscina_vacare(piscina);
        /* quadrum relectum in eadem piscina iacebat */
        cursus->captura.relectum           = NIHIL;
        cursus->captura.relecti_capacitas  = ZEPHYRUM;
    }
    si (piscina)
    {
        piscina_destruere(piscina);
    }
    imprimere("incolae_specimen: %u quadra\n", (insignatus integer)k);
    redde bene;
}

/* capsae pro rebus loci: @medium et dimidia, in unitatibus mundi */
interior vacuum
_rem_loci (
          StatuaStructor* s,
                     s32  m,
                     f32  x,
                     f32  y,
                     f32  z,
                     f32  semi_x,
                     f32  semi_y,
                     f32  semi_z)
{
    statua_structor_capsa(s, m, stereometria_vector(x, y, z),
        stereometria_vector(semi_x, semi_y, semi_z));
}

/* actus duo: haurit subigit coquit vendit emit; portat tenet gerit
 * sustinet et iterum emit. Quisque X secundas */
interior b32
_opera_pingere (
               Cursus* cursus,
    constans Optiones* o)
{
    hic_manens constans s32 OPERA[X][II] = {
        { INCOLAE_OPUS_HAURIT, INCOLAE_INSTRUMENTUM_SITULA },
        { INCOLAE_OPUS_SUBIGIT, INCOLAE_INSTRUMENTUM_NULLUM },
        { INCOLAE_OPUS_COQUIT, INCOLAE_INSTRUMENTUM_NULLUM },
        { INCOLAE_OPUS_VENDIT, INCOLAE_INSTRUMENTUM_NULLUM },
        { INCOLAE_OPUS_EMIT, INCOLAE_INSTRUMENTUM_CORBIS },
        { INCOLAE_OPUS_PORTAT, INCOLAE_INSTRUMENTUM_SITULA_PLENA },
        { INCOLAE_OPUS_TENET, INCOLAE_INSTRUMENTUM_CORBIS_PLENA },
        { INCOLAE_OPUS_GERIT, INCOLAE_INSTRUMENTUM_SACCUS },
        { INCOLAE_OPUS_SUSTINET, INCOLAE_INSTRUMENTUM_SACCUS },
        { INCOLAE_OPUS_GERIT, INCOLAE_INSTRUMENTUM_FASCIS }
    };
                 Statua* statuae[X];
           FormaLocanda  res[V];
      IncolaInstrumenta* instrumenta;
     StereometriaMatrix  matrices[X][INCOLAE_ARTICULI];
                Piscina* piscina;
           StatuaOculus  oculus;
       StatuaPictrixLux  lux        = statua_pictrix_lux_ordinaria();
     StereometriaVector  axis       = statua_oculi_axis(0.0f, 12.0f);
                    f32  distantia  = 17.0f;
                    f32  cita[X];
              character  via[CCLVI];
                    b32  bene = VERUM;
                    i32  k;
                    i32  q;

    instrumenta = incola_instrumenta_creare(cursus->piscina);
    si (!instrumenta)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < X; k++)
    {
        IncolaePraescriptum p;

        si (k == I || k == II)
        {
            incola_pistor(&p);
        }
        alioquin si (k == III || k == VI)
        {
            incola_sarcinatrix(&p);
        }
        alioquin
        {
            (vacuum)incola_oppidanus(&p, k);
            si (k % IV == I)
            {
                p.genus    = INCOLAE_GENUS_CORVUS;
                p.rostrum  = 1.18f;
            }
        }
        statuae[k] = incola_struere(&p, cursus->piscina);
        si (   !statuae[k]
            || !incola_motus_addere(statuae[k], &p, cursus->piscina)
            || !incola_opera_addere(statuae[k], &p, cursus->piscina))
        {
            redde FALSUM;
        }
        cita[k] = incola_motus_celeritas(&p);
    }
    per (k = ZEPHYRUM; k < V; k++)
    {
        StatuaStructor* s = statua_structor_creare(cursus->piscina);
                   s32  m = statua_structor_materia(s, 170.0f, 150.0f,
                       124.0f, FALSUM);

        si (k == ZEPHYRUM)
        {
            /* os putei cum trabe */
            _rem_loci(s, m, 0.0f, 0.51f, 1.53f, 0.84f, 0.51f, 0.90f);
            _rem_loci(s, m, 0.0f, 2.62f, 1.36f, 0.80f, 0.05f, 0.05f);
            _rem_loci(s, m, 0.8f, 1.8f, 1.36f, 0.05f, 0.87f, 0.05f);
            _rem_loci(s, m, -0.8f, 1.8f, 1.36f, 0.05f, 0.87f, 0.05f);
        }
        alioquin si (k == II)
        {
            _rem_loci(s, m, 0.0f, 0.48f, 1.0f, 0.6f, 0.48f, 0.30f);
            _rem_loci(s, m, 0.0f, 1.75f, 1.0f, 0.6f, 0.12f, 0.30f);
            _rem_loci(s, m, 0.55f, 1.3f, 1.0f, 0.05f, 0.35f, 0.30f);
            _rem_loci(s, m, -0.55f, 1.3f, 1.0f, 0.05f, 0.35f, 0.30f);
        }
        alioquin si (k == III)
        {
            /* venditor ante mensam stat */
            _rem_loci(s, m, 0.0f, 0.51f, -0.75f, 0.6f, 0.51f, 0.22f);
        }
        alioquin
        {
            _rem_loci(s, m, 0.0f, 0.99f, 0.58f, 0.6f, 0.03f, 0.26f);
            _rem_loci(s, m, 0.0f, 0.48f, 0.75f, 0.5f, 0.48f, 0.04f);
        }
        si (!forma_locanda_finire(cursus->piscina, s, &res[k]))
        {
            redde FALSUM;
        }
    }
    piscina = piscina_generare_dynamicum("incolae_opera", XVI << XX);
    si (!piscina)
    {
        redde FALSUM;
    }
    memset(&oculus, ZEPHYRUM, magnitudo(oculus));
    oculus.locus = stereometria_vector(0.0f, 1.05f - axis.y
        * distantia, -axis.z * distantia);
    oculus.inclinatio       = 12.0f;
    oculus.campus           = CAMPUS;
    oculus.prope            = 0.2f;
    oculus.illuminatum      = VERUM;
    oculus.lux              = stereometria_vector(-0.45f, 0.9f, 0.85f);
    lux.nebulae_densitas    = 0.0f;
    lux.umbrarum_distantia  = distantia + 6.0f;
    per (q = ZEPHYRUM; bene && q < II * CCC; q++)
    {
        i32 actus  = q / CCC;
        f32 t      = (f32)(q % CCC) / FREQUENTIA;

        si (!pictrix_quadrum_incipere(cursus->pro.pictrix, RGB(CXX, CL,
            CLXXX)))
        {
            bene = FALSUM;
            frange;
        }
        statua_locatae_vacare(cursus->pro.index);
        forma_locanda_addere(cursus->pro.index, &cursus->humus, 0.0f,
            0.0f, 0.0f, 0.0f);
        per (k = ZEPHYRUM; k < V; k++)
        {
                     i32  j     = actus * V + k;
            StatuaLocata  l;
                     s32  opus  = OPERA[j][ZEPHYRUM];
                     f32  x     = ((f32)k - 2.0f) * 1.8f;
                     f32  z     = 0.0f;
                     f32  g     = actus ? 0.5f : k == III ? 0.5f
                         : 1.0f;

            si (!actus)
            {
                x *= 1.05f;
                forma_locanda_addere(cursus->pro.index, &res[k], x,
                    0.0f, z, g);
            }

            si (   opus == (s32)INCOLAE_OPUS_PORTAT
                || opus == (s32)INCOLAE_OPUS_GERIT)
            {
                g  = t * cita[j] / RADIUS_ORBIS + (f32)k;
                x  += RADIUS_ORBIS * (f32)sin((f64)g);
                z  = RADIUS_ORBIS * (f32)cos((f64)g);
                g  += PI * 0.5f;
            }
            statua_positura(statuae[j], incola_opus_cyclus(opus), t,
                matrices[j]);
            memset(&l, ZEPHYRUM, magnitudo(l));
            l.statua    = statuae[j];
            l.matrices  = matrices[j];
            l.locatio   = stereometria_multiplicare(
                stereometria_translatio(stereometria_vector(x, 0.0f,
                    z)), stereometria_rotatio_y(g));
            (vacuum)statua_locatae_addere(cursus->pro.index, &l);
            (vacuum)incola_instrumenta_locare(instrumenta,
                cursus->pro.index, matrices[j], &l.locatio, opus,
                OPERA[j][I], t);
        }
        bene = statua_locatae_parare(cursus->pro.index, cursus->pro.sp)
            == ZEPHYRUM && statua_locatae_scaenam_pingere(
                cursus->pro.index, cursus->pro.sp, &oculus, ZEPHYRUM,
                ZEPHYRUM, o->latitudo, o->altitudo, &lux, NIHIL);
        sprintf(via, "%.230s_%04u.png", o->basis, (insignatus integer)
            q);
        bene = bene && captura_quadrum_scribere(&cursus->captura,
            cursus->pro.pictrix, piscina, via);
        (vacuum)pictrix_praesentare(cursus->pro.pictrix);
        piscina_vacare(piscina);
        cursus->captura.relectum           = NIHIL;
        cursus->captura.relecti_capacitas  = ZEPHYRUM;
    }
    piscina_destruere(piscina);
    redde bene;
}

/* vicus fictus, supra spectatus: XX incolae, M CC quadra */
interior b32
_vicum_pingere (
               Cursus* cursus,
    constans Optiones* o)
{
              VitaRete  rete;
            IncolaVita* vita;
     IncolaVitaPictura* pictura;
          StatuaOculus  oculus;
      StatuaPictrixLux  lux   = statua_pictrix_lux_ordinaria();
    StereometriaVector  axis  = statua_oculi_axis(0.0f, 38.0f);
         VitaSpectator  spectator;
             character  via[CCLVI];
               Piscina* piscina;
                   s64  ante;
                   b32  bene  = VERUM;
                   i32  k;

    ante = fenestra_tempus_ms();
    si (   !incola_vitae_exemplar(cursus->piscina, &rete)
        || !(vita = incola_vitam_creare(cursus->piscina, &rete, VII,
               XX))
        || !(pictura = incola_vitae_picturam_creare(cursus->piscina,
               vita)))
    {
        redde FALSUM;
    }
    imprimere("vicus: %d incolae, %ld ms\n", vita->incolarum,
        (longus)(fenestra_tempus_ms() - ante));
    piscina = piscina_generare_dynamicum("incolae_vicus", XVI << XX);
    si (!piscina)
    {
        redde FALSUM;
    }
    memset(&spectator, ZEPHYRUM, magnitudo(spectator));
    memset(&oculus, ZEPHYRUM, magnitudo(oculus));
    oculus.locus = stereometria_vector(0.0f, 0.5f - axis.y * 21.0f,
        -axis.z * 21.0f);
    oculus.inclinatio       = 38.0f;
    oculus.campus           = 40.0f;
    oculus.prope            = 0.2f;
    oculus.illuminatum      = VERUM;
    oculus.lux              = stereometria_vector(-0.45f, 0.9f, 0.85f);
    lux.nebulae_densitas    = 0.0f;
    lux.umbrarum_distantia  = 40.0f;
    per (k = ZEPHYRUM; bene && k < CM; k++)
    {
        incola_vitam_agere(vita, 1.0f / 15.0f, &spectator);
        si (!pictrix_quadrum_incipere(cursus->pro.pictrix, RGB(CXX, CL,
            CLXXX)))
        {
            bene = FALSUM;
            frange;
        }
        statua_locatae_vacare(cursus->pro.index);
        forma_locanda_addere(cursus->pro.index, &cursus->humus, 0.0f,
            0.0f, 0.0f, 0.0f);
        incola_vitam_locare(pictura, cursus->pro.index, 0.0f, 0.0f);
        bene = statua_locatae_parare(cursus->pro.index, cursus->pro.sp)
            == ZEPHYRUM && statua_locatae_scaenam_pingere(
                cursus->pro.index, cursus->pro.sp, &oculus, ZEPHYRUM,
                ZEPHYRUM, o->latitudo, o->altitudo, &lux, NIHIL);
        sprintf(via, "%.230s_%04u.png", o->basis, (insignatus integer)
            k);
        bene = bene && captura_quadrum_scribere(&cursus->captura,
            cursus->pro.pictrix, piscina, via);
        (vacuum)pictrix_praesentare(cursus->pro.pictrix);
        piscina_vacare(piscina);
        cursus->captura.relectum           = NIHIL;
        cursus->captura.relecti_capacitas  = ZEPHYRUM;
    }
    piscina_destruere(piscina);
    redde bene;
}

interior b32
_aperire (
               Cursus* cursus,
    constans Optiones* o)
{
    FenestraConfiguratio configuratio;
     ProscaeniumOptiones optiones;

    memset(&configuratio, ZEPHYRUM, magnitudo(configuratio));
    memset(&optiones, ZEPHYRUM, magnitudo(optiones));
    configuratio.titulus               = "Incolae";
    configuratio.latitudo              = o->latitudo;
    configuratio.altitudo              = o->altitudo;
    configuratio.vexilla               = FENESTRA_OCCULTA;
    optiones.pictrix.umbratorum_sedes  = PROSCAENII_UMBRATORES;
    optiones.pictrix.latitudo          = o->latitudo;
    optiones.pictrix.altitudo          = o->altitudo;
    optiones.pictiones                 = 4096u;
    optiones.locatae                   = LOCATAE;
    redde filum_directorium_creare_cum_parentibus(DIRECTORIUM)
        && proscaenium_fenestram_aperire(&cursus->pro, cursus->piscina,
            &configuratio)
        && proscaenium_pictricem_aperire(&cursus->pro, cursus->piscina,
            &optiones);
}

integer
principale (
      integer   argc,
    character** argv)
{
    Optiones  o;
      Cursus* cursus;
     Piscina* piscina;
         b32  bene = FALSUM;

    si (provenientia_respondere((s32)argc, argv,
        &provenientia_incolae_specimen))
    {
        redde ZEPHYRUM;
    }
    si (!_optiones_legere(&o, argc, argv))
    {
        redde _usus();
    }
    piscina  = piscina_generare_dynamicum("incolae_specimen", M * M);
    cursus   = (Cursus*)piscina_allocare_ordinatum(piscina,
        magnitudo(*cursus), VIII);
    si (!cursus)
    {
        redde I;
    }
    memset(cursus, ZEPHYRUM, magnitudo(*cursus));
    cursus->piscina = piscina;
    si (!_aperire(cursus, &o))
    {
        fprintf(stderr, "incolae_specimen: cannot open graphics\n");
    }
    alioquin si (o.vicus)
    {
        bene = _humum_struere(cursus) && _vicum_pingere(cursus, &o);
    }
    alioquin si (o.opera)
    {
        bene = _humum_struere(cursus) && _opera_pingere(cursus, &o);
    }
    alioquin si (_formas_parare(cursus, &o) && _humum_struere(cursus))
    {
        bene = o.motus ? _motus_pingere(cursus, &o) : _pingere(cursus,
            &o);
    }
    (vacuum)proscaenium_claudere(&cursus->pro);
    piscina_destruere(piscina);
    redde bene ? ZEPHYRUM : I;
}
