/* tools/heros_specimen.c - bin/heros_specimen: heroes (heros.h) iuxta
 * exemplar GLB, in plagulam PNG
 *
 * Usus: bin/heros_specimen [-exemplar GLB] [-caput] [-tabula VIA]
 *       [-cyclus TITULUS] [-tempus S] [-quadra N] [-gyrus G]
 *       [-magnitudo LxA] [-basis VIA]
 *   ordines: exemplar (si datum), heros, heros sine sarcina et baculo
 *   columnae: frons, obliquus, latus, tergum
 *   -cyclus: positura cycli (pars tituli) ad -tempus
 *   -quadra N: pellicula: exemplar et heros iuxta, gyro uno, VIA_0000
 *       .png ... (ffmpeg -framerate 30)
 *   -pannus: in pellicula figura rigida (sinistra) et eadem cum tunica
 *       laxa (heros_pannus.h, dextra); figurae vere currunt (-cursus
 *       UNITATES per secundam), oculus sequitur. -cyclus saltus: cursus,
 *       saltus, descensus. Cum -habitus unda aut sella: in unda, in sella
 * Fenestra semper occulta est.
 */

/* <aedilis obiectum="build/fabrica/provenientia/heros_specimen.c"/> */

#include "latina.h"
#include "captura.h"
#include "delineare_mandata.h"
#include "filum.h"
#include "forma_locanda.h"
#include "harena_iactus_pictura.h"
#include "heros_cunicula.h"
#include "heros_descriptio.h"
#include "heros_fungus.h"
#include "heros_procyon.h"
#include "heros_sagittarius.h"
#include "heros_salamandra.h"
#include "heros_vulpes.h"
#include "mundus_oculi_situs.h"
#include "tempus.h"
#include "sessor_positura.h"
#include "unda_positura.h"
#include "heros.h"
#include "heros_motus.h"
#include "imago_png.h"
#include "piscina.h"
#include "proscaenium.h"
#include "provenientia.h"
#include "statua_glb.h"
#include "heros_pannus.h"
#include "heros_plagula.h"
#include "statua_structor.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

externus constans ProvenientiaRelatio provenientia_heros_specimen;

#define PI            3.14159265f
#define DIRECTORIUM   "build/heros"
#define LOCATAE       CXXVIII
#define CAMPUS        14.0f
#define ORDINES       III
#define COLUMNAE      V
#define FREQUENTIA    30.0f
/* mundus_oculi_situs.h: oculus ambulatoris ordinarius */
#define LUDI_DISTANTIA  MUNDUS_OCULI_DISTANTIA
#define LUDI_INCLINATIO MUNDUS_OCULI_INCLINATIO
#define LUDI_CAMPUS     MUNDUS_OCULI_CAMPUS
#define TURBA           XXXVI   /* figurae in mensura */

nomen structura {
    constans character* exemplar;
    constans character* basis;
    constans character* tabula;
    constans character* cyclus;
    constans character* figura;       /* vulpes, procyon, fungus */
    constans character* scribendum;   /* plagula GLB */
    constans character* habitus;  /* unda, sella, arcus; NIHIL: cyclus */
                   f32  tempus;
                   f32  gyrus;
                   i32  quadra;
                   i32  latitudo;
                   i32  altitudo;
                   i32  mensura;
                   b32  cucullus;    /* ordines: deiectus, sursum */
                   b32  ludus;       /* oculus ludi: a tergo */
                   b32  caput;
                   b32  pannus;
                   f32  cursus;      /* unitates per secundam */
} Optiones;

nomen structura {
         Piscina* piscina;
     Proscaenium  pro;
         Captura  captura;
    FormaLocanda  formae[ORDINES];
             s32  cycli[ORDINES];
          chorda* tituli[ORDINES];
             i32  formarum;
             i32  heros;       /* index primi heroi */
    FormaLocanda  humus;
    PannusStatua* pannus;
} Cursus;

interior integer
_usus (vacuum)
{
    fprintf(stderr,
        "usage: heros_specimen [-exemplar GLB] [-caput] [-cyclus NAME]"
        " [-tempus S]\n"
        "                      [-quadra N] [-gyrus DEG] [-tabula PATH]\n"
        "                      [-ludus] [-cucullus] [-mensura FRAMES] [-habitus unda|sella|arcus]\n"
        "                      [-scribe GLB]"
        " [-figura vulpes|procyon|fungus|cunicula|salamandra|FILE.stml]\n"
        "                      [-magnitudo WxH] [-basis PATH]"
        " [-pannus] [-cursus SPEED]\n"
        "Draws the player figure from four sides to PATH.png, below the"
        " model in GLB.\n"
        "-quadra N writes N film frames instead. The window stays"
        " hidden.\n"
        "-pannus (raccoon film): stiff jacket left, cloth right;"
        " -cyclus saltus jumps.\n");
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
    o->figura    = "vulpes";
    o->basis     = DIRECTORIUM "/heros";
    o->latitudo  = 2000u;
    o->altitudo  = 1300u;
    per (k = I; k < argc; k++)
    {
        constans character* valor = k + I < argc ? argv[k + I] : NIHIL;

        si (strcmp(argv[k], "-caput") == ZEPHYRUM)
        {
            o->caput = VERUM;
            perge;
        }
        si (strcmp(argv[k], "-pannus") == ZEPHYRUM)
        {
            o->pannus = VERUM;
            perge;
        }
        si (strcmp(argv[k], "-cucullus") == ZEPHYRUM)
        {
            o->cucullus = VERUM;
            perge;
        }
        si (strcmp(argv[k], "-ludus") == ZEPHYRUM)
        {
            o->ludus = VERUM;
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
        alioquin si (strcmp(argv[k], "-cyclus") == ZEPHYRUM)
        {
            o->cyclus = valor;
        }
        alioquin si (strcmp(argv[k], "-figura") == ZEPHYRUM)
        {
            o->figura = valor;
        }
        alioquin si (strcmp(argv[k], "-scribe") == ZEPHYRUM)
        {
            o->scribendum = valor;
        }
        alioquin si (strcmp(argv[k], "-habitus") == ZEPHYRUM)
        {
            o->habitus = valor;
        }
        alioquin si (strcmp(argv[k], "-tempus") == ZEPHYRUM)
        {
            o->tempus = (f32)atof(valor);
        }
        alioquin si (strcmp(argv[k], "-cursus") == ZEPHYRUM)
        {
            o->cursus = (f32)atof(valor);
        }
        alioquin si (strcmp(argv[k], "-gyrus") == ZEPHYRUM)
        {
            o->gyrus = (f32)atof(valor);
        }
        alioquin si (strcmp(argv[k], "-quadra") == ZEPHYRUM)
        {
            o->quadra = (i32)atoi(valor);
        }
        alioquin si (strcmp(argv[k], "-mensura") == ZEPHYRUM)
        {
            o->mensura = (i32)atoi(valor);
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

/* cyclus cuius titulus @partem continet; -1 = quies */
interior s32
_cyclum_quaerere (
       constans Statua* statua,
    constans character* partem)
{
    i32 k;
    i32 j;
    i32 l = partem ? (i32)strlen(partem) : ZEPHYRUM;

    per (k = ZEPHYRUM; l && k < statua->cyclorum; k++)
    {
        chorda t = statua->cycli[k].titulus;

        per (j = ZEPHYRUM; j + l <= t.mensura; j++)
        {
            si (memcmp(t.datum + j, partem, l) == ZEPHYRUM)
            {
                redde (s32)k;
            }
        }
    }
    redde -1;
}

interior vacuum
_referre (
     constans character* titulus,
        constans Statua* s)
{
    i32 texella    = ZEPHYRUM;
    i32 pictiones  = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < s->texturarum; k++)
    {
        texella += s->texturae[k].latitudo * s->texturae[k].altitudo;
    }
    per (k = ZEPHYRUM; k < s->partium; k++)
    {
        pictiones += s->partes[k].indicum ? I : ZEPHYRUM;
    }
    imprimere("%s: triangula %u, pictiones %u, materiae %u, texturae %u"
        " (%u texella), nodi %u, cycli %u\n", titulus,
        (insignatus integer)(s->indicum / III),
        (insignatus integer)pictiones,
        (insignatus integer)s->materiarum,
        (insignatus integer)s->texturarum,
        (insignatus integer)texella, (insignatus integer)s->nodorum,
        (insignatus integer)s->cyclorum);
}

/* tituli ossium heroicorum ut StatuaFructus eos daret */
interior chorda*
_tituli_heroici (
    Piscina* piscina)
{
    chorda* t = (chorda*)piscina_allocare(piscina, HEROIS_ARTICULI
        * magnitudo(chorda));
       i32 k;

    per (k = ZEPHYRUM; t && k < (i32)HEROIS_ARTICULI; k++)
    {
        t[k] = chorda_ex_literis(heros_articuli_titulus(k), piscina);
    }
    redde t;
}

/* statua cum titulis et momentis ictuum: plagula quam ludi legunt */
interior b32
_glb_scribere (
                 Cursus* cursus,
        constans Statua* statua,
     constans character* via)
{
    chorda octeti = heros_plagulam_scribere(statua, cursus->piscina);

    imprimere("heros_specimen: %s: %u octeti\n", via,
        (insignatus integer)octeti.mensura);
    redde octeti.mensura > ZEPHYRUM && filum_scribere(via, octeti);
}

/* figura ex plagula heroes/X.stml, "ex" iuxta eam quaesita */
interior Statua*
_ex_plagula (
                 Cursus* cursus,
     constans character* via)
{
    character directorium[CCLVI];
  HerosFigura f;
          i32 n      = ZEPHYRUM;
          i32 k;

    per (k = ZEPHYRUM; via[k] && k + I < CCLVI; k++)
    {
        directorium[k] = via[k];
        si (via[k] == '/')
        {
            n = k;
        }
    }
    directorium[n] = '\0';
    f = heros_descriptionem_legere(filum_legere_totum(via,
        cursus->piscina), heros_fons_directorii, directorium,
        cursus->piscina);
    si (!f.statua)
    {
        fprintf(stderr, "%s:%u: %.*s\n", via,
            (insignatus integer)f.linea, (integer)f.causa.mensura,
            (constans character*)f.causa.datum);
    }
    redde f.statua;
}

interior b32
_formas_parare (
               Cursus* cursus,
    constans Optiones* o)
{
    Statua* statua;
       i32  k;

    si (o->exemplar)
    {
        StatuaFructus fructus = statua_glb_legere(filum_legere_totum(
            o->exemplar, cursus->piscina), cursus->piscina);

        si (   !fructus.successus || !forma_locanda_vestire(
            cursus->piscina, fructus.statua, 2.0f, &cursus->formae[
                ZEPHYRUM]))
        {
            fprintf(stderr, "heros_specimen: cannot read %s\n",
                o->exemplar);
            redde FALSUM;
        }
        _referre("exemplar", fructus.statua);
        cursus->tituli[ZEPHYRUM]  = fructus.tituli;
        cursus->formarum          = I;
    }
    cursus->heros  = cursus->formarum;
    statua         = strstr(o->figura, ".stml")
        ? _ex_plagula(cursus, o->figura)
        : strcmp(o->figura, "procyon") == ZEPHYRUM
        ? heros_procyon(cursus->piscina)
        : strcmp(o->figura, "fungus") == ZEPHYRUM
        ? heros_fungus(cursus->piscina)
        : strcmp(o->figura, "salamandra") == ZEPHYRUM
        ? heros_salamandra(cursus->piscina)
        : strcmp(o->figura, "cunicula") == ZEPHYRUM
        ? heros_cunicula(cursus->piscina) : heros_vulpes(cursus->piscina);
    si (   !statua || (!strstr(o->figura, ".stml")
        && !heros_motus_vestiti_addere(statua,
        strcmp(o->figura, "procyon") == ZEPHYRUM
        ? HEROIS_PROCYONIS_VESTIS
        : strcmp(o->figura, "fungus") == ZEPHYRUM ? HEROIS_FUNGI_VESTIS
        : strcmp(o->figura, "cunicula") == ZEPHYRUM
        ? HEROIS_CUNICULAE_VESTIS
        : strcmp(o->figura, "salamandra") == ZEPHYRUM
        ? HEROIS_SALAMANDRAE_VESTIS
        : 0.0f, cursus->piscina)))
    {
        fprintf(stderr, "heros_specimen: cannot build the figure\n");
        redde FALSUM;
    }
    _referre(o->figura, statua);
    si (o->scribendum && !_glb_scribere(cursus, statua, o->scribendum))
    {
        fprintf(stderr, "heros_specimen: cannot write %s\n",
            o->scribendum);
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < II; k++)
    {
        si (!forma_locanda_facere(cursus->piscina, statua,
            &cursus->formae[cursus->formarum]))
        {
            redde FALSUM;
        }
        cursus->tituli[cursus->formarum] = _tituli_heroici(
            cursus->piscina);
        cursus->formarum++;
    }
    per (k = ZEPHYRUM; k < cursus->formarum; k++)
    {
        FormaLocanda* f = &cursus->formae[k];

        cursus->cycli[k] = _cyclum_quaerere(f->statua, o->cyclus);
        statua_positura(f->statua, cursus->cycli[k], o->tempus,
            f->matrices);
    }
    si (o->cucullus)
    {
        heros_cucullum_ponere(cursus->formae[cursus->heros + I]
            .matrices, VERUM);
    }
    alioquin
    {
        heros_partes_celare(cursus->formae[cursus->heros + I].matrices,
            HEROS_PARS_SARCINA | HEROS_PARS_BACULUM);
    }
    si (o->tabula)
    {
        (vacuum)imago_png_scribere(statua->texturae, o->tabula,
            cursus->piscina);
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

/* scaena iam locata, ex @distantia sub @inclinatione visa */
interior b32
_spectare (
    Cursus* cursus,
       f32  medium,
       f32  distantia,
       f32  inclinatio,
       i32  y,
       i32  latum,
       i32  altum)
{
      StatuaPictrixLux lux   = statua_pictrix_lux_ordinaria();
    StereometriaVector axis  = statua_oculi_axis(0.0f, inclinatio);
          StatuaOculus oculus;

    memset(&oculus, ZEPHYRUM, magnitudo(oculus));
    oculus.locus = stereometria_vector(-axis.x * distantia,
        medium - axis.y * distantia, -axis.z * distantia);
    oculus.inclinatio = inclinatio;
    oculus.campus = distantia == LUDI_DISTANTIA ? LUDI_CAMPUS : CAMPUS;
    oculus.prope = 0.2f;
    oculus.illuminatum = VERUM;
    oculus.lux = stereometria_vector(-0.45f, 0.9f, 0.85f);
    lux.nebulae_densitas = 0.0f;
    lux.umbrarum_distantia = distantia + 6.0f;
    redde statua_locatae_parare(cursus->pro.index, cursus->pro.sp)
        == ZEPHYRUM && statua_locatae_scaenam_pingere(cursus->pro.index,
            cursus->pro.sp, &oculus, ZEPHYRUM, y, latum, altum, &lux,
            NIHIL);
}

interior f32
_distantia (
    f32 visa)
{
    redde visa * 0.5f / (f32)tan((f64)(CAMPUS * 0.5f * PI / 180.0f));
}

/* sella ficta: numeri aligeri circiter */
interior vacuum
_sedes_ponere (
    SessorSedes* s,
            f32  x,
            f32  angulus)
{
    StereometriaMatrix r = stereometria_rotatio_y(angulus);
                   i32 k;

    memset(s, ZEPHYRUM, magnitudo(*s));
    s->vehiculum = stereometria_multiplicare(stereometria_translatio(
        stereometria_vector(x, 0.0f, 0.0f)), r);
    s->pronum    = 12.0f;
    s->sella     = stereometria_punctum_transformare(s->vehiculum,
        stereometria_vector(0.0f, 0.75f, -0.10f), NIHIL);
    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 l = k ? -1.0f : 1.0f;

        s->pedes[k] = stereometria_punctum_transformare(s->vehiculum,
            stereometria_vector(l * 0.17f, k ? 0.42f : 0.22f, 0.30f),
            NIHIL);
        s->manus[k] = stereometria_punctum_transformare(s->vehiculum,
            stereometria_vector(l * 0.24f, 1.15f, 0.45f), NIHIL);
    }
}

/* semel cuique figurae: quid ex corpore mensum sit, et quam diu */
interior vacuum
_tractum_nuntiare (
    constans Statua* statua,
                f32  x)
{
    HerosTractus t;
             f64 ante;

    si (x < -0.1f || x > 0.1f)
    {
        redde;
    }
    tempus_initiare();
    ante = tempus_nunc();
    si (!heros_tractum_metiri(&t, statua, 1.0f))
    {
        redde;
    }
    imprimere("tractus: dextra %.2f altum %.2f ante %.2f-%.2f via %.2f "
        "versio %.0f inclinatio %.0f-%.0f arcus %.1f polus %.1f %.1f %.1f "
        "vitium %.3f, %.1f ms\n", (f64)t.dextra, (f64)t.altum,
        (f64)t.ante[ZEPHYRUM], (f64)t.ante[I], (f64)t.via,
        (f64)t.versio[I] * 57.3, (f64)t.inclinatio[ZEPHYRUM] * 57.3,
        (f64)t.inclinatio[I] * 57.3, (f64)t.arcus,
        (f64)t.poli[I].x, (f64)t.poli[I].y, (f64)t.poli[I].z,
        (f64)t.vitium, (tempus_nunc() - ante) * 1000.0);
}

/* -tempus T: 0 .. 1 quantum arcus tensus sit; ultra: T - 1 secundae ab
 * emissione arcus pleni */
interior vacuum
_arcum_addere (
          Cursus* cursus,
             f32  t,
             f32  x,
             f32  angulus,
    StatuaLocata* l)
{
    HarenaIactusPictura* p = harena_iactus_pictura_creare(
        cursus->piscina);
    HerosSagittarius* s = (HerosSagittarius*)piscina_allocare(
        cursus->piscina, magnitudo(HerosSagittarius));
    HarenaIactus* i = (HarenaIactus*)piscina_allocare(cursus->piscina,
        magnitudo(HarenaIactus));
    HarenaIactusLusor* q;
    i32 k;
    i32 finis = XL + (t > 1.0f ? (i32)((t - 1.0f) * 60.0f) : ZEPHYRUM);

    si (!p || !s || !i)
    {
        redde;
    }
    memset(s, ZEPHYRUM, magnitudo(*s));
    memset(i, ZEPHYRUM, magnitudo(*i));
    q                             = &i->lusores[ZEPHYRUM];
    i->agitur                     = VERUM;
    q->gerit                      = VERUM;
    q->manus.telum                = TELUM_ARCUS;
    q->spectat_x                  = (f32)sin((f64)angulus);
    q->spectat_z                  = (f32)cos((f64)angulus);
    q->locus[ZEPHYRUM][ZEPHYRUM]  = x;
    q->locus[I][ZEPHYRUM]         = x;
    harena_iactus_picturam_figurae(p, ZEPHYRUM, l->statua, (f32)sqrt(
        (f64)(l->locatio.e[IV] * l->locatio.e[IV] + l->locatio.e[V]
        * l->locatio.e[V] + l->locatio.e[VI] * l->locatio.e[VI])));
    _tractum_nuntiare(l->statua, x);
    per (k = ZEPHYRUM; k <= finis; k++)
    {
        StatuaLocata m = *l;
          HerosArcus a;

        q->manus.tendit  = k <= XL;
        q->vultus        = 1.0f;
        q->manus.tensio  = k <= XL ? (t < 1.0f ? t : 1.0f) * (f32)k
            / 40.0f : 0.0f;
        a = harena_iactus_arcum_invenire(p, i, ZEPHYRUM,
            (f32)k / 60.0f);
        heros_sagittarium_locare(s, &a, (f32)k / 60.0f, &m);
        si (k == finis)
        {
            *l = m;
        }
    }
    harena_iactus_locare(p, i, cursus->pro.index, 1.0f);
}

/* persona quam heros_sagittarius, unda_positura aut sessor_positura
 * flectit */
interior vacuum
_habitum_addere (
               Cursus* cursus,
    constans Optiones* o,
                  i32  ordo,
                  f32  x,
                  f32  angulus)
{
    constans FormaLocanda* f = &cursus->formae[ordo];
             StatuaLocata  l;
                      i32  k;

    memset(&l, ZEPHYRUM, magnitudo(l));
    l.statua    = f->statua;
    l.matrices  = f->matrices;
    l.locatio   = forma_locanda_locatio(f, x, 0.0f, 0.0f, angulus);
    si (strcmp(o->habitus, "unda") == ZEPHYRUM)
    {
        UndaPositura* p = unda_positura_creare(cursus->piscina);
           UndaLusor  u;

        memset(&u, ZEPHYRUM, magnitudo(u));
        u.vehitur    = VERUM;
        u.celeritas  = 12.0f;
        (vacuum)unda_posituram_personae(p, f->statua,
            cursus->tituli[ordo]);
        per (k = ZEPHYRUM; k < 120u; k++)
        {
            u.tempus += 1.0f / 60.0f;
            (vacuum)unda_posituram_gradui(p, &u, 1.0f / 60.0f);
        }
        unda_posituram_locare(p, &u, &l);
    }
    alioquin si (strcmp(o->habitus, "arcus") == ZEPHYRUM)
    {
        _arcum_addere(cursus, o->tempus, x, angulus, &l);
    }
    alioquin
    {
        SessorPositura* p = sessor_posituram_creare(cursus->piscina);
           SessorSedes  s;

        _sedes_ponere(&s, x, angulus);
        (vacuum)sessor_posituram_personae(p, f->statua,
            cursus->tituli[ordo]);
        sessor_posituram_locare(p, &s, angulus * 180.0f / PI, 1.0f, &l);
    }
    (vacuum)statua_locatae_addere(cursus->pro.index, &l);
}

interior b32
_ordinem_pingere (
               Cursus* cursus,
    constans Optiones* o,
                  i32  ordo)
{
    hic_manens constans f32 GYRI[COLUMNAE] = { 0.0f, 40.0f, 90.0f,
        180.0f, 270.0f };
    i32 altum = o->altitudo / cursus->formarum;
    f32 visa = o->caput ? 1.05f : 2.45f;
    f32 distantia = _distantia(visa);
    f32 passus = visa * (f32)o->latitudo / (f32)altum / (f32)COLUMNAE;
    i32 k;

    statua_locatae_vacare(cursus->pro.index);
    forma_locanda_addere(cursus->pro.index, &cursus->humus, 0.0f, 0.0f,
        0.0f, 0.0f);
    per (k = ZEPHYRUM; k < COLUMNAE; k++)
    {
        f32 x = ((f32)k - 2.0f) * passus;
        /* perspectiva: oculus ex medio, figura contra gyratur */
        f32 g = (f32)atan2((f64)-x, (f64)distantia);

        g += (GYRI[k] + o->gyrus) * PI / 180.0f;
        si (o->habitus)
        {
            _habitum_addere(cursus, o, ordo, x, g);
        }
        alioquin
        {
            forma_locanda_addere(cursus->pro.index,
                &cursus->formae[ordo], x, 0.0f, 0.0f, g);
        }
    }
    redde _spectare(cursus, o->caput ? 1.58f : 1.02f, distantia, 5.0f,
        ordo * altum, o->latitudo, altum);
}

interior b32
_scribere (
                Cursus* cursus,
               Piscina* piscina,
    constans character* via)
{
    b32 bene = captura_quadrum_scribere(&cursus->captura,
        cursus->pro.pictrix, piscina, via);

    (vacuum)pictrix_praesentare(cursus->pro.pictrix);
    redde bene;
}

interior b32
_plagulam_pingere (
               Cursus* cursus,
    constans Optiones* o)
{
    character via[CCLVI];
          b32 bene = VERUM;
          i32 k;

    si (!pictrix_quadrum_incipere(cursus->pro.pictrix, RGB(CXX, CL,
        CLXXX)))
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < cursus->formarum; k++)
    {
        bene = _ordinem_pingere(cursus, o, k) && bene;
    }
    sprintf(via, "%.240s.png", o->basis);
    bene = bene && _scribere(cursus, cursus->piscina, via);
    imprimere("heros_specimen: %s\n", bene ? via : "fractum");
    redde bene;
}

/* exemplar et heros iuxta */
interior b32
_pelliculam_pingere (
               Cursus* cursus,
    constans Optiones* o)
{
    Piscina* piscina = piscina_generare_dynamicum("heros_quadra",
        XVI << XX);
        b32 bene     = piscina != NIHIL;
        i32 figurae  = cursus->heros + I;
        i32 q;
        i32 k;

    per (q = ZEPHYRUM; bene && q < o->quadra; q++)
    {
        character via[CCLVI];

        si (!pictrix_quadrum_incipere(cursus->pro.pictrix, RGB(CXX, CL,
            CLXXX)))
        {
            bene = FALSUM;
            frange;
        }
        statua_locatae_vacare(cursus->pro.index);
        forma_locanda_addere(cursus->pro.index, &cursus->humus, 0.0f,
            0.0f, 0.0f, 0.0f);
        per (k = ZEPHYRUM; k < figurae; k++)
        {
            FormaLocanda* f = &cursus->formae[k];

            statua_positura(f->statua, cursus->cycli[k], (f32)q
                / FREQUENTIA, f->matrices);
            forma_locanda_addere(cursus->pro.index, f, ((f32)k
                - (f32)(figurae - I) * 0.5f) * 2.1f, 0.0f, 0.0f,
                o->gyrus * PI / 180.0f);
        }
        sprintf(via, "%.230s_%04u.png", o->basis, (insignatus integer)
            q);
        bene = _spectare(cursus, o->ludus ? 1.5f : 1.05f,
            o->ludus ? LUDI_DISTANTIA : _distantia(2.9f),
            o->ludus ? LUDI_INCLINATIO : 8.0f,
            ZEPHYRUM, o->latitudo, o->altitudo) && _scribere(cursus,
            piscina, via);
        piscina_vacare(piscina);
        cursus->captura.relectum           = NIHIL;
        cursus->captura.relecti_capacitas  = ZEPHYRUM;
    }
    si (piscina)
    {
        piscina_destruere(piscina);
    }
    imprimere("heros_specimen: %u quadra\n", (insignatus integer)q);
    redde bene;
}

#define SALTUS_INITIUM   0.75f   /* secundae */
#define SALTUS_MORA      0.80f   /* in aere */
#define SALTUS_GRAVITAS  20.0f
#define SALTUS_MIXTIO    0.10f
#define MINUTAE          II      /* gradus per quadrum pelliculae */

/* cursus, saltus, descensus, cursus; redde altitudinem */
interior f32
_saltum_ponere (
           constans Statua* s,
                       f32  tempus,
        StereometriaMatrix* matrices)
{
    hic_manens constans character* constans TITULI[V] = { "run",
        "jump_takeoff", "fall", "jump_land", "run" };
    f32 initia[V];
    f32 t = tempus - SALTUS_INITIUM;
    f32 u;
    i32 k = ZEPHYRUM;

    initia[ZEPHYRUM]  = 0.0f;
    initia[I]         = SALTUS_INITIUM;
    initia[II]        = SALTUS_INITIUM + 0.36f;
    initia[III]       = SALTUS_INITIUM + SALTUS_MORA;
    initia[IV]        = SALTUS_INITIUM + SALTUS_MORA + 0.22f;
    dum (k < IV && tempus >= initia[k + I])
    {
        k++;
    }
    u = k ? (tempus - initia[k]) / SALTUS_MIXTIO : 1.0f;
    statua_positura_mixta(s, _cyclum_quaerere(s, TITULI[k ? k
        - I : k]), k ? tempus - initia[k - I] : tempus,
        _cyclum_quaerere(s, TITULI[k]), tempus - initia[k], u > 1.0f
        ? 1.0f : u, matrices);
    redde t > 0.0f && t < SALTUS_MORA ? t * (SALTUS_MORA - t)
        * SALTUS_GRAVITAS * 0.5f : 0.0f;
}

/* figura rigida et eadem cum panno, currentes; oculus sequitur */
interior b32
_pelliculam_panni (
               Cursus* cursus,
    constans Optiones* o)
{
    Piscina* piscina = piscina_generare_dynamicum("heros_quadra",
        XVI << XX);
      UndaPositura* unda    = NIHIL;
    SessorPositura* sessor  = NIHIL;
       SessorSedes  sedes;
         UndaLusor  u;
               f32  angulus    = o->gyrus * PI / 180.0f;
               f32  dt         = 1.0f / (FREQUENTIA * (f32)MINUTAE);
               f32  celeritas  = o->cursus;
               f64  opus       = 0.0;
               b32  bene;
               b32  saltat  = o->cyclus && strcmp(o->cyclus, "saltus")
                   == ZEPHYRUM;
               i32 q;
               i32 k;

    cursus->pannus = heros_pannus_creare(cursus->piscina,
        cursus->formae[cursus->heros].statua, NIHIL);
    bene = piscina && cursus->pannus;
    si (!cursus->pannus)
    {
        fprintf(stderr, "heros_specimen: this figure has no loose"
            " jacket\n");
    }
    memset(&u, ZEPHYRUM, magnitudo(u));
    si (bene && o->habitus && strcmp(o->habitus, "sella") == ZEPHYRUM)
    {
        sessor = sessor_posituram_creare(cursus->piscina);
        _sedes_ponere(&sedes, -1.05f, angulus);
        (vacuum)sessor_posituram_personae(sessor, cursus->formae[
            cursus->heros].statua, cursus->tituli[cursus->heros]);
        celeritas = celeritas > 0.0f ? celeritas : 12.0f;
    }
    alioquin si (bene && o->habitus)
    {
        unda = unda_positura_creare(cursus->piscina);
        (vacuum)unda_posituram_personae(unda, cursus->formae[
            cursus->heros].statua, cursus->tituli[cursus->heros]);
        celeritas = celeritas > 0.0f ? celeritas : 12.0f;
    }
    tempus_initiare();
    per (q = ZEPHYRUM; bene && q < o->quadra * MINUTAE; q++)
    {
              FormaLocanda* f = &cursus->formae[cursus->heros];
                       f32  t = o->tempus + (f32)q * dt;
                       f32  y = 0.0f;
              StatuaLocata  l;
              StatuaLocata  velum;
        StereometriaMatrix  verum;
                 character  via[CCLVI];

        si (saltat)
        {
            y = _saltum_ponere(f->statua, t, f->matrices);
        }
        alioquin
        {
            statua_positura(f->statua, cursus->cycli[cursus->heros], t,
                f->matrices);
            /* cucullus medio motu mutatur (ornatus_lusoris.h) */
            si (strstr(o->cyclus, "iussu_cucullum_"))
            {
                heros_cucullum_ponere(f->matrices, (strstr(o->cyclus,
                    "tollit") != NIHIL) == (t >= 0.5f * f->statua
                        ->cycli[cursus->cycli[cursus->heros]].duratio));
            }
        }
        memset(&l, ZEPHYRUM, magnitudo(l));
        l.statua    = f->statua;
        l.matrices  = f->matrices;
        l.locatio   = forma_locanda_locatio(f, -1.05f, y, 0.0f,
            angulus);
        si (unda)
        {
            u.vehitur    = VERUM;
            u.celeritas  = celeritas;
            u.tempus     += dt;
            (vacuum)unda_posituram_gradui(unda, &u, dt);
            unda_posituram_locare(unda, &u, &l);
        }
        si (sessor)
        {
            sessor_posituram_locare(sessor, &sedes, angulus * 180.0f
                / PI, 1.0f, &l);
        }
        /* via vera: in ea pannus sentit quod oculus sequens celat */
        verum         = l.locatio;
        verum.e[XII]  += (f32)sin((f64)angulus) * celeritas * t;
        verum.e[XIV]  += (f32)cos((f64)angulus) * celeritas * t;
        {
            f64 ante = tempus_nunc();

            pannus_statua_suspendere(cursus->pannus, !saltat
                && heros_pannus_sine_solo(f->statua, cursus->cycli[
                    cursus->heros]));
            pannus_statua_gradi(cursus->pannus, l.matrices, &verum,
                stereometria_vector(0.0f, 0.0f, 0.0f), dt);
            opus += tempus_nunc() - ante;
        }
        si (q % MINUTAE)
        {
            perge;
        }
        si (!pictrix_quadrum_incipere(cursus->pro.pictrix, RGB(CXX, CL,
            CLXXX)))
        {
            bene = FALSUM;
            frange;
        }
        statua_locatae_vacare(cursus->pro.index);
        forma_locanda_addere(cursus->pro.index, &cursus->humus, 0.0f,
            0.0f, 0.0f, 0.0f);
        (vacuum)statua_locatae_addere(cursus->pro.index, &l);
        /* figura altera matrices proprias habet, ut laciniae rigidae
         * in ea sola celentur */
        memcpy(cursus->formae[cursus->heros + I].matrices, l.matrices,
            (memoriae_index)f->statua->nodorum
                * magnitudo(StereometriaMatrix));
        l.matrices        = cursus->formae[cursus->heros + I].matrices;
        pannus_statua_innixum_ponere(cursus->pannus,
            cursus->formae[cursus->heros + I].matrices, &verum);
        l.locatio.e[XII]  += 2.1f;
        pannus_statua_celare(cursus->pannus,
            cursus->formae[cursus->heros + I].matrices);
        (vacuum)statua_locatae_addere(cursus->pro.index, &l);
        pannus_statua_locare(cursus->pannus, &velum);
        per (k = XII; k <= XIV; k++)
        {
            velum.locatio.e[k] += l.locatio.e[k] - verum.e[k];
        }
        (vacuum)statua_locatae_addere(cursus->pro.index, &velum);
        bene = statua_pictrix_renovare(cursus->pro.sp, velum.statua);
        sprintf(via, "%.230s_%04u.png", o->basis, (insignatus integer)
            (q / MINUTAE));
        bene = bene && _spectare(cursus, o->ludus ? 1.5f : saltat
            ? 1.7f : 1.05f, o->ludus ? LUDI_DISTANTIA : _distantia(
            saltat ? 4.0f : 2.6f), o->ludus ? LUDI_INCLINATIO : 8.0f,
            ZEPHYRUM, o->latitudo, o->altitudo) && _scribere(cursus,
            piscina, via);
        piscina_vacare(piscina);
        cursus->captura.relectum           = NIHIL;
        cursus->captura.relecti_capacitas  = ZEPHYRUM;
    }
    si (piscina)
    {
        piscina_destruere(piscina);
    }
    imprimere("heros_specimen: %u quadra, pannus %.1f us per gradum"
        " quadri\n", (insignatus integer)(q / MINUTAE), q
        ? opus * 1000000.0 / (f64)q : 0.0);
    redde bene;
}

/* TURBA figurarum eiusdem formae, quadro relecto ne machina post
 * mensuram laboret. Scribit millisecundas quadri: sine figuris, cum
 * exemplari, cum heroe */
interior b32
_mensurare (
               Cursus* cursus,
    constans Optiones* o)
{
    i32* pixela = (i32*)piscina_allocare_ordinatum(cursus->piscina,
        (memoriae_index)o->latitudo * o->altitudo * magnitudo(i32), IV);
    s32 k;
    i32 n;
    i32 q;

    si (!pixela)
    {
        redde FALSUM;
    }
    tempus_initiare();
    per (k = -I; k <= (s32)cursus->heros; k++)
    {
        f64 ante = 0.0;

        per (q = ZEPHYRUM; q < o->mensura + XXX; q++)
        {
            i32 l;
            i32 a;

            si (q == XXX)
            {
                ante = tempus_nunc();
            }
            si (!pictrix_quadrum_incipere(cursus->pro.pictrix, RGB(CXX,
                CL, CLXXX)))
            {
                redde FALSUM;
            }
            statua_locatae_vacare(cursus->pro.index);
            forma_locanda_addere(cursus->pro.index, &cursus->humus,
                0.0f, 0.0f, 0.0f, 0.0f);
            per (n = ZEPHYRUM; k >= ZEPHYRUM && n < TURBA; n++)
            {
                FormaLocanda* f = &cursus->formae[k];

                statua_positura(f->statua, cursus->cycli[k], (f32)q
                    / 60.0f, f->matrices);
                forma_locanda_addere(cursus->pro.index, f, ((f32)(n
                    % VI) - 2.5f) * 1.5f, 0.0f, ((f32)(n / VI) - 2.5f)
                        * -1.5f, 0.0f);
            }
            si (   !_spectare(cursus, 1.0f, 12.0f, 20.0f, ZEPHYRUM,
                    o->latitudo, o->altitudo)
                || !pictrix_quadrum_legere(cursus->pro.pictrix, pixela,
                    o->latitudo * o->altitudo, &l, &a))
            {
                redde FALSUM;
            }
            (vacuum)pictrix_praesentare(cursus->pro.pictrix);
        }
        imprimere("mensura %s: %.3f ms per quadrum, figurae %u\n", k
            < ZEPHYRUM ? "vacua" : k == (s32)cursus->heros ? "heros"
            : "exemplar", (tempus_nunc() - ante) * 1000.0
            / (f64)o->mensura, (insignatus integer)(k < ZEPHYRUM
            ? ZEPHYRUM : TURBA));
    }
    redde VERUM;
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
    configuratio.titulus               = "Heros";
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
        &provenientia_heros_specimen))
    {
        redde ZEPHYRUM;
    }
    si (!_optiones_legere(&o, argc, argv))
    {
        redde _usus();
    }
    piscina  = piscina_generare_dynamicum("heros_specimen", M * M);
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
        fprintf(stderr, "heros_specimen: cannot open graphics\n");
    }
    alioquin si (_formas_parare(cursus, &o) && _humum_struere(cursus))
    {
        bene = o.mensura ? _mensurare(cursus,
            &o) : o.quadra && o.pannus ? _pelliculam_panni(cursus, &o)
            : o.quadra ? _pelliculam_pingere(cursus, &o)
            : _plagulam_pingere(cursus, &o);
    }
    (vacuum)proscaenium_claudere(&cursus->pro);
    piscina_destruere(piscina);
    redde bene ? ZEPHYRUM : I;
}
