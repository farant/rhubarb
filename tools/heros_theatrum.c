/* tools/heros_theatrum.c - bin/heros_theatrum: heros in scaenis omnibus
 * (heros_scaenae.h), vitiis notatis, in pagina una
 *
 * Usus: bin/heros_theatrum FIGURA.stml -in DIRECTORIUM
 *       [-scaena TITULUS] [-ars IMAGO]... [-tace]
 *   DIRECTORIUM/index.html, et pellicula PNG cuique scaenae
 *   -scaena: solum scaenae quarum titulus hoc continet
 *   -ars: pictura exemplaris, iam in DIRECTORIO iacens (titulus solus)
 *   -tsv: scaena, genus, pars, modus (ad tools/heros_theatrum.sh)
 *   -tace: nihil pingitur, vitia sola scribuntur (fenestra nulla)
 * Vitia quae et heroes probati habent (NOTA) nota dicuntur neque
 * numerantur.
 * Exitus: 0 sine vitiis, 1 cum vitiis, 2 fractum.
 */

/* <aedilis obiectum="build/fabrica/provenientia/heros_theatrum.c"/> */

#include "latina.h"
#include "captura.h"
#include "chorda_aedificator.h"
#include "filum.h"
#include "forma_locanda.h"
#include "harena_iactus_pictura.h"
#include "heros.h"
#include "heros_descriptio.h"
#include "heros_scaenae.h"
#include "piscina.h"
#include "proscaenium.h"
#include "provenientia.h"
#include "statua_structor.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

externus constans ProvenientiaRelatio provenientia_heros_theatrum;

#define PI            3.14159265f
#define CAMPUS        14.0f
#define EXEMPLAR      "tools/heros_theatrum.html"
/* vitia heroum probatorum: tools/heros_theatrum.sh -probati */
#define NOTA          "probationes/fixa/heros_theatrum.tsv"
/* quanto peius notum sit ut novum habeatur */
#define NOTI_RATIO    1.25f
#define LOCUS         "/*DATA*/"
/* cella: duo aspectus iuxta */
#define CELLAE_LATITUDO   CCCXX
#define CELLAE_ALTITUDO   CD
#define COLUMNAE          VI
#define QUADRA_MINIMA     XII
#define QUADRA_MAXIMA     XXIV
#define ARTES_MAXIMAE     VIII
#define OCULI_INCLINATIO  8.0f

nomen structura {
    constans character* figura;
    constans character* directorium;
    constans character* scaena;
    constans character* artes[ARTES_MAXIMAE];
                   i32  artium;
                   b32  tacet;
                   b32  tsv;
} Optiones;

nomen structura {
              Piscina* piscina;
          Proscaenium  pro;
              Captura  captura;
         HerosScaenae* scaenae;
         FormaLocanda  humus;
         FormaLocanda  clivus;
         FormaLocanda  scalae;
         FormaLocanda  murus;
    ChordaAedificator* a;
                  i32  vitiorum;
               chorda  nota;
} Cursus;

interior integer
_usus (vacuum)
{
    fprintf(stderr,
        "usage: heros_theatrum FILE.stml -in DIR [-scaena NAME]\n"
        "                      [-ars PICTURE]... [-tace]\n"
        "Runs the character through every situation in the games and\n"
        "writes DIR/index.html, with problems marked.\n"
        "  -scaena NAME  only situations whose name contains NAME\n"
        "  -ars PICTURE  concept art to show, a file already in DIR\n"
        "  -tace         no pictures, only the list of problems\n");
    redde II;
}

interior b32
_optiones_legere (
       Optiones*  o,
        integer   argc,
      character** argv)
{
    integer k;

    memset(o, ZEPHYRUM, magnitudo(*o));
    per (k = I; k < argc; k++)
    {
        si (strcmp(argv[k], "-tsv") == ZEPHYRUM)
        {
            o->tsv    = VERUM;
            o->tacet  = VERUM;
        }
        alioquin si (strcmp(argv[k], "-tace") == ZEPHYRUM)
        {
            o->tacet = VERUM;
        }
        alioquin si (   k + I < argc && strcmp(argv[k], "-in")
                     == ZEPHYRUM)
        {
            o->directorium = argv[++k];
        }
        alioquin si (   k + I < argc && strcmp(argv[k], "-scaena")
                     == ZEPHYRUM)
        {
            o->scaena = argv[++k];
        }
        alioquin si (   k + I < argc && strcmp(argv[k], "-ars")
                     == ZEPHYRUM && o->artium < ARTES_MAXIMAE)
        {
            o->artes[o->artium++] = argv[++k];
        }
        alioquin si (argv[k][ZEPHYRUM] != '-' && !o->figura)
        {
            o->figura = argv[k];
        }
        alioquin
        {
            redde FALSUM;
        }
    }
    redde o->figura && (o->directorium || o->tacet);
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

interior s32
_color (
    StatuaStructor* s)
{
    redde statua_structor_materia(s, 176.0f, 170.0f, 156.0f, FALSUM);
}

interior b32
_sola_struere (
    Cursus* cursus)
{
    StatuaStructor* s = statua_structor_creare(cursus->piscina);
               s32  m = _color(s);
               i32  k;
               b32  bene;

    statua_structor_capsa(s, m, stereometria_vector(0.0f, -1.0f,
        0.0f), stereometria_vector(40.0f, 1.0f, 40.0f));
    bene  = forma_locanda_finire(cursus->piscina, s, &cursus->humus);
    s     = statua_structor_creare(cursus->piscina);
    m     = _color(s);
    /* clivus: gradus minutissimi, ut nulla figura obliqua desit */
    per (k = ZEPHYRUM; k < CC; k++)
    {
        f32 z = ((f32)k - 100.0f) * 0.05f;

        statua_structor_capsa(s, m, stereometria_vector(0.0f, z
            * HEROS_CLIVUS - 0.5f, z), stereometria_vector(2.4f, 0.5f,
                0.05f));
    }
    bene  = forma_locanda_finire(cursus->piscina, s, &cursus->clivus)
        && bene;
    s = statua_structor_creare(cursus->piscina);
    m = _color(s);
    per (k = ZEPHYRUM; k < XXIV; k++)
    {
        f32 n = (f32)k - 12.0f;

        statua_structor_capsa(s, m, stereometria_vector(0.0f, n
            * HEROS_GRADUS_ALTUM - 0.5f, (n + 0.5f)
                * HEROS_GRADUS_LONGUM),
            stereometria_vector(2.4f, 0.5f, HEROS_GRADUS_LONGUM));
    }
    bene  = forma_locanda_finire(cursus->piscina, s, &cursus->scalae)
        && bene;
    s = statua_structor_creare(cursus->piscina);
    m = _color(s);
    /* quo manus scandentium pertinent (heros_motus.c: MURI_Z) */
    statua_structor_capsa(s, m, stereometria_vector(0.0f, 0.0f,
        0.03f + 0.50f * heros_scaenarum_altitudo(cursus->scaenae)
            / 3.3f),
        stereometria_vector(1.8f, 2.6f, 0.06f));
    redde forma_locanda_finire(cursus->piscina, s, &cursus->murus)
        && bene;
}

/* forma ad mundum relata ubi figura in origine manet; pes formae ne
 * attollatur, matrix ipsa datur */
interior vacuum
_formam_ponere (
                  Cursus* cursus,
   constans FormaLocanda* f,
                     f32  y,
                     f32  z)
{
    StatuaLocata l;

    memset(&l, ZEPHYRUM, magnitudo(l));
    l.statua    = f->statua;
    l.matrices  = f->matrices;
    l.locatio   = stereometria_translatio(stereometria_vector(0.0f, y,
        z));
    (vacuum)statua_locatae_addere(cursus->pro.index, &l);
}

interior f32
_distantia (
    f32 visa)
{
    redde visa * 0.5f / (f32)tan((f64)(CAMPUS * 0.5f * PI / 180.0f));
}

/* gyrus aspectus : 0 obliquus (ad murum a tergo), 1 latus */
interior f32
_gyrus (
    constans HerosScaena* x,
                     i32  latus)
{
    redde latus ? 90.0f : x->murus ? 215.0f : 35.0f;
}

interior vacuum
_oculum_ponere (
    constans HerosScaena* x,
                     i32  latus,
                     f32  altitudo,
            StatuaOculus* oculus)
{
    f32 distantia = _distantia(altitudo * (x->genus
        == (i32)HEROS_SCAENA_SALTUS ? 1.9f : 1.45f));
    f32 medium = altitudo * (x->genus == (i32)HEROS_SCAENA_SALTUS
        ? 0.85f : x->murus ? 0.55f : 0.50f);
    StereometriaVector axis;

    memset(oculus, ZEPHYRUM, magnitudo(*oculus));
    /* oculus ab eo latere ad quod  spectat */
    oculus->gyrus = -_gyrus(x, latus);
    oculus->inclinatio = OCULI_INCLINATIO;
    axis = statua_oculi_axis(oculus->gyrus, oculus->inclinatio);
    oculus->locus = stereometria_vector(-axis.x * distantia, medium
        - axis.y * distantia, -axis.z * distantia);
    oculus->campus       = CAMPUS;
    oculus->prope        = 0.2f;
    oculus->illuminatum  = VERUM;
    oculus->lux          = stereometria_vector(0.35f, 0.9f, 0.85f);
}

/* ubi  in cella appareat, 0 .. 1 */
interior vacuum
_proicere (
    constans StatuaOculus* o,
       StereometriaVector  p,
                      f32* u,
                      f32* v)
{
    StereometriaVector ante = statua_oculi_axis(o->gyrus,
        o->inclinatio);
    StereometriaVector dextra = stereometria_normalizare(
        stereometria_crux(ante, stereometria_vector(0.0f, 1.0f, 0.0f)));
    StereometriaVector sursum  = stereometria_crux(dextra, ante);
    StereometriaVector d       = stereometria_subtrahere(p, o->locus);
                   f32 altum = stereometria_productum(d, ante)
                       * (f32)tan((f64)(CAMPUS * 0.5f * PI / 180.0f));

    *u = 0.5f + 0.5f * stereometria_productum(d, dextra) / altum
        * (f32)CELLAE_ALTITUDO / (f32)CELLAE_LATITUDO;
    *v = 0.5f - 0.5f * stereometria_productum(d, sursum) / altum;
}

interior b32
_cellam_pingere (
                  Cursus* cursus,
    constans HerosScaena* x,
                     i32  cella,
            StatuaLocata  l,
            StatuaLocata  velum)
{
         StatuaPictrixLux  lux = statua_pictrix_lux_ordinaria();
    constans HarenaIactus* iactus;
      HarenaIactusPictura* arcus = heros_scaenae_arcus(cursus->scaenae,
          &iactus);
                      f32 altitudo = heros_scaenarum_altitudo(
                          cursus->scaenae);
                      f32 z = l.locatio.e[XIV];
                      f32 y;
                      i32 latus;
                      b32 bene = VERUM;

    lux.nebulae_densitas = 0.0f;
    si (   velum.statua && !statua_pictrix_renovare(cursus->pro.sp,
        velum.statua))
    {
        redde FALSUM;
    }
    si (   x->genus == (i32)HEROS_SCAENA_SELLA
        || x->genus == (i32)HEROS_SCAENA_UNDA)
    {
        z = x->celeritas * (f32)floor((f64)(z / x->celeritas * 60.0f
            + 0.5f)) / 60.0f;
    }
    (vacuum)heros_scaenae_solum(x, z, FALSUM, &y);
    l.locatio.e[XIV]       -= z;
    l.locatio.e[XIII]      -= y;
    velum.locatio.e[XIV]   -= z;
    velum.locatio.e[XIII]  -= y;
    per (latus = ZEPHYRUM; bene && latus < II; latus++)
    {
        StatuaOculus oculus;

        statua_locatae_vacare(cursus->pro.index);
        si (x->genus == (i32)HEROS_SCAENA_CLIVUS)
        {
            _formam_ponere(cursus, &cursus->clivus, 0.0f, 0.0f);
        }
        alioquin si (x->genus == (i32)HEROS_SCAENA_SCALAE)
        {
            f32 n = (f32)floor((f64)(z / HEROS_GRADUS_LONGUM));

            _formam_ponere(cursus, &cursus->scalae, n
                * HEROS_GRADUS_ALTUM - y, n * HEROS_GRADUS_LONGUM - z);
        }
        alioquin
        {
            _formam_ponere(cursus, &cursus->humus, 0.0f, 0.0f);
        }
        si (x->murus && latus)
        {
            _formam_ponere(cursus, &cursus->murus, 0.0f, 0.0f);
        }
        (vacuum)statua_locatae_addere(cursus->pro.index, &l);
        si (velum.statua)
        {
            (vacuum)statua_locatae_addere(cursus->pro.index, &velum);
        }
        si (arcus)
        {
            harena_iactus_locare(arcus, iactus, cursus->pro.index,
                1.0f);
        }
        _oculum_ponere(x, latus, altitudo, &oculus);
        lux.umbrarum_distantia = _distantia(altitudo * 2.0f) + 6.0f;
        bene = statua_locatae_parare(cursus->pro.index, cursus->pro.sp)
            == ZEPHYRUM && statua_locatae_scaenam_pingere(
                cursus->pro.index, cursus->pro.sp, &oculus, (cella
                    % COLUMNAE * II + latus) * CELLAE_LATITUDO, cella
                    / COLUMNAE * CELLAE_ALTITUDO, CELLAE_LATITUDO,
                CELLAE_ALTITUDO, &lux, NIHIL);
    }
    redde bene;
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

interior vacuum
_textus (
                 Cursus* cursus,
     constans character* t)
{
    (vacuum)chorda_aedificator_appendere_literis(cursus->a, t);
}

interior vacuum
_literae (
                 Cursus* cursus,
     constans character* t)
{
    _textus(cursus, "\"");
    (vacuum)chorda_aedificator_appendere_literis_evasus_json(cursus->a,
        t);
    _textus(cursus, "\"");
}

/* an heros probatus idem fere habeat: versus "scaena TAB genus TAB pars
 * TAB modus" */
interior b32
_notum (
                       Cursus* cursus,
         constans HerosScaena* x,
  constans HerosScaenaeVitium* v)
{
    character clavis[CXXVIII];
          i32 n;
          i32 k;

    sprintf(clavis, "%.31s\t%.15s\t%.31s\t", x->titulus, v->genus,
        v->pars);
    n = (i32)strlen(clavis);
    per (k = ZEPHYRUM; k + n < cursus->nota.mensura; k++)
    {
        si (   (!k || cursus->nota.datum[k - I] == '\n')
            && memcmp(cursus->nota.datum + k, clavis, n) == ZEPHYRUM)
        {
            character numerus[XVI];
                  i32 j;

            per (j = ZEPHYRUM; j + I < XVI && k + n + j
                < cursus->nota.mensura && cursus->nota.datum[k + n + j]
                    > ' '; j++)
            {
                numerus[j] = (character)cursus->nota.datum[k + n + j];
            }
            numerus[j] = '\0';
            redde v->modus <= (f32)atof(numerus) * NOTI_RATIO + 0.5f;
        }
    }
    redde FALSUM;
}

interior vacuum
_vitia_scribere (
                       Cursus* cursus,
         constans HerosScaena* x,
  constans HerosScaenaeVitium* vitia,
                          i32  numerus,
                          i32  quadra)
{
    character alveus[CCLVI];
          i32 k;
          i32 latus;

    sprintf(alveus, "{\"frames\":%u,\"seconds\":%.3f,\"name\":",
        (insignatus integer)quadra, (f64)x->duratio);
    _textus(cursus, alveus);
    _literae(cursus, x->titulus);
    _textus(cursus, ",\"problems\":[");
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        StereometriaVector p = vitia[k].locus;
                       f32 y;
                       f32 z = x->celeritas * vitia[k].tempus;

        (vacuum)heros_scaenae_solum(x, z, FALSUM, &y);
        p.y -= y;
        p.z -= z;
        _textus(cursus, k ? ",{\"kind\":" : "{\"kind\":");
        _literae(cursus, vitia[k].genus);
        _textus(cursus, ",\"text\":");
        _literae(cursus, vitia[k].sententia);
        _textus(cursus, _notum(cursus, x, &vitia[k])
            ? ",\"known\":1" : "");
        sprintf(alveus, ",\"frame\":%u,\"at\":[", (insignatus integer)(
            (i32)(vitia[k].tempus / x->duratio * (f32)quadra + 0.5f)
            % quadra));
        _textus(cursus, alveus);
        per (latus = ZEPHYRUM; latus < II; latus++)
        {
            StatuaOculus oculus;
                     f32 u;
                     f32 v;

            _oculum_ponere(x, latus, heros_scaenarum_altitudo(
                cursus->scaenae), &oculus);
            _proicere(&oculus, p, &u, &v);
            sprintf(alveus, "%s%.3f,%.3f", latus ? "," : "", (f64)u,
                (f64)v);
            _textus(cursus, alveus);
        }
        _textus(cursus, "]}");
    }
    _textus(cursus, "]}");
}

interior b32
_scaenam_agere (
               Cursus* cursus,
    constans Optiones* o,
                  i32  index,
                  b32  prima,
              Piscina* piscina)
{
    constans HerosScaena* x = heros_scaena(cursus->scaenae, index);
      HerosScaenaeVitium  vitia[HEROS_SCAENAE_VITIA];
            StatuaLocata  l;
            StatuaLocata  velum;
                     i32  quadra  = (i32)(x->duratio * 20.0f);
                     i32  cella   = ZEPHYRUM;
                     s32  gradus;
                     i32  n;
                     i32  k;
               character  via[CCLVI];

    quadra = quadra < QUADRA_MINIMA ? QUADRA_MINIMA : quadra
        > QUADRA_MAXIMA ? QUADRA_MAXIMA : quadra;
    si (   !heros_scaenam_incipere(cursus->scaenae, index)
        || (!o->tacet && !pictrix_quadrum_incipere(cursus->pro.pictrix,
            RGB(CXX, CL, CLXXX))))
    {
        redde FALSUM;
    }
    dum (heros_scaenam_gradi(cursus->scaenae, &l, &velum))
    {
        gradus = heros_scaenae_gradus(cursus->scaenae);
        si (   o->tacet || cella >= quadra || gradus < (s32)(x->duratio
            * 60.0f * (f32)cella / (f32)quadra))
        {
            perge;
        }
        si (!_cellam_pingere(cursus, x, cella, l, velum))
        {
            redde FALSUM;
        }
        cella++;
    }
    si (!o->tacet)
    {
        sprintf(via, "%.180s/%.31s.png", o->directorium, x->titulus);
        si (!_scribere(cursus, piscina, via))
        {
            redde FALSUM;
        }
        cursus->captura.relectum           = NIHIL;
        cursus->captura.relecti_capacitas  = ZEPHYRUM;
    }
    n                 = heros_scaenam_iudicare(cursus->scaenae, vitia,
        HEROS_SCAENAE_VITIA);
    per (k = ZEPHYRUM; k < n; k++)
    {
        si (o->tsv)
        {
            printf("%s\t%s\t%s\t%.1f\n", x->titulus, vitia[k].genus,
                vitia[k].pars, (f64)vitia[k].modus);
        }
        alioquin si (!_notum(cursus, x, &vitia[k]))
        {
            printf("%s\t%s\t%.2f s\t%s\n", x->titulus,
                vitia[k].genus, (f64)vitia[k].tempus,
                vitia[k].sententia);
            cursus->vitiorum++;
        }
    }
    _textus(cursus, prima ? "" : ",\n");
    _vitia_scribere(cursus, x, vitia, n, quadra);
    redde VERUM;
}

interior b32
_paginam_scribere (
               Cursus* cursus,
    constans Optiones* o)
{
               chorda e = filum_legere_totum(EXEMPLAR,
                   cursus->piscina);
    ChordaAedificator* a = chorda_aedificator_creare(cursus->piscina,
        M * LXIV);
               chorda pars = e;
            character via[CCLVI];
                  i32 n = (i32)strlen(LOCUS);
                  i32 k;

    per (k = ZEPHYRUM; k + n <= e.mensura && memcmp(e.datum + k, LOCUS,
        n) != ZEPHYRUM; k++)
    {
    }
    si (k + n > e.mensura || !a)
    {
        fprintf(stderr, "heros_theatrum: cannot read %s\n", EXEMPLAR);
        redde FALSUM;
    }
    pars.mensura = k;
    (vacuum)chorda_aedificator_appendere_chorda(a, pars);
    (vacuum)chorda_aedificator_appendere_chorda(a,
        chorda_aedificator_finire(cursus->a));
    pars.datum    = e.datum + k + n;
    pars.mensura  = e.mensura - k - n;
    (vacuum)chorda_aedificator_appendere_chorda(a, pars);
    sprintf(via, "%.200s/index.html", o->directorium);
    redde filum_scribere(via, chorda_aedificator_finire(a));
}

interior b32
_aperire (
    Cursus* cursus)
{
    FenestraConfiguratio configuratio;
     ProscaeniumOptiones optiones;

    memset(&configuratio, ZEPHYRUM, magnitudo(configuratio));
    memset(&optiones, ZEPHYRUM, magnitudo(optiones));
    configuratio.titulus   = "Theatrum";
    configuratio.latitudo  = CELLAE_LATITUDO * II * COLUMNAE;
    configuratio.altitudo  = CELLAE_ALTITUDO * (QUADRA_MAXIMA
        / COLUMNAE);
    configuratio.vexilla               = FENESTRA_OCCULTA;
    optiones.pictrix.umbratorum_sedes  = PROSCAENII_UMBRATORES;
    optiones.pictrix.latitudo          = configuratio.latitudo;
    optiones.pictrix.altitudo          = configuratio.altitudo;
    optiones.pictiones                 = 16384u;
    optiones.locatae                   = CXXVIII;
    redde proscaenium_fenestram_aperire(&cursus->pro, cursus->piscina,
        &configuratio) && proscaenium_pictricem_aperire(&cursus->pro,
            cursus->piscina, &optiones);
}

interior b32
_agere (
               Cursus* cursus,
    constans Optiones* o,
               Statua* statua)
{
    b32 bene   = VERUM;
    b32 prima  = VERUM;
    i32 k;

    cursus->scaenae = heros_scaenas_creare(statua, _tituli_heroici(
        cursus->piscina), cursus->piscina);
    cursus->a = chorda_aedificator_creare(cursus->piscina, M * LXIV);
    si (!cursus->scaenae || !cursus->a)
    {
        fprintf(stderr, "heros_theatrum: this is not one of our"
            " characters\n");
        redde FALSUM;
    }
    si (   !o->tacet && (!filum_directorium_creare_cum_parentibus(
        o->directorium) || !_aperire(cursus) || !_sola_struere(
            cursus)))
    {
        fprintf(stderr, "heros_theatrum: cannot open graphics\n");
        redde FALSUM;
    }
    _textus(cursus, "{\"character\":");
    _literae(cursus, o->figura);
    _textus(cursus, ",\"art\":[");
    per (k = ZEPHYRUM; k < o->artium; k++)
    {
        _textus(cursus, k ? "," : "");
        _literae(cursus, o->artes[k]);
    }
    _textus(cursus, "],\"scenes\":[");
    per (k = ZEPHYRUM; bene && k < heros_scaenarum_numerus(
        cursus->scaenae); k++)
    {
        Piscina* opus;

        si (   o->scaena && !strstr(heros_scaena(cursus->scaenae,
            k)->titulus, o->scaena))
        {
            perge;
        }
        opus   = piscina_generare_dynamicum("theatrum", M * M);
        bene   = opus && _scaenam_agere(cursus, o, k, prima, opus);
        prima  = FALSUM;
        si (opus)
        {
            piscina_destruere(opus);
        }
    }
    _textus(cursus, "]}");
    heros_scaenas_claudere(cursus->scaenae);
    redde bene && (o->tacet || _paginam_scribere(cursus, o));
}

integer
principale (
      integer   argc,
    character** argv)
{
    Optiones  o;
      Cursus* cursus;
     Piscina* piscina;
      Statua* statua;
         b32  bene;
         i32  vitiorum;

    si (provenientia_respondere((s32)argc, argv,
        &provenientia_heros_theatrum))
    {
        redde ZEPHYRUM;
    }
    si (!_optiones_legere(&o, argc, argv))
    {
        redde _usus();
    }
    piscina  = piscina_generare_dynamicum("heros_theatrum", M * M);
    cursus   = (Cursus*)piscina_allocare_ordinatum(piscina,
        magnitudo(*cursus), VIII);
    si (!cursus)
    {
        redde II;
    }
    memset(cursus, ZEPHYRUM, magnitudo(*cursus));
    cursus->piscina  = piscina;
    statua           = _ex_plagula(cursus, o.figura);
    si (!o.tsv && filum_existit(NOTA))
    {
        cursus->nota = filum_legere_totum(NOTA, piscina);
    }
    bene      = statua && _agere(cursus, &o, statua);
    vitiorum  = cursus->vitiorum;
    si (!o.tacet)
    {
        (vacuum)proscaenium_claudere(&cursus->pro);
    }
    si (bene && !o.tsv)
    {
        printf("%s: %u problems\n", o.figura,
            (insignatus integer)vitiorum);
    }
    piscina_destruere(piscina);
    redde !bene ? II : vitiorum ? I : ZEPHYRUM;
}
