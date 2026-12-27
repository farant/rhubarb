/* tools/iactator.c - bin/iactator: persona, claves, oculus et iactus
 * SINE AMBULATORE
 *
 * Demonstratio supellectilis personae (Ginger Ale):
 *   mundus_solum       tabula gressus ex statua signata
 *   mundus_forma       quis cyclus statuae cui motui serviat
 *   mundus_lusor       persona ducta, oculus tertiae personae
 *   tormentum_lusor    meta dirigitur, persona per arcum volat
 *   ligamina           claves et bullae ut actiones titulatae
 * Mundus hic planities est cum scalis, arcis, turribus tribus.
 *
 * Quod ludus ipse facit hic totum videtur:
 *   _solum_struere     una statua et pingitur et calcatur
 *   _voluntatem_exsequi  voluntas gradus in iussa personae
 *   _gradi             ordo gradus: oculus, tormentum, mundus
 *   _iactum_addere     arcus et signum metae
 *
 * Usus: bin/iactator (-usus). Claves in fenestra scriptae sunt.
 */

/* <aedilis obiectum="build/fabrica/provenientia/iactator.c"/> */

#include "latina.h"
#include "acta_ludi.h"
#include "bibliotheca_rerum.h"
#include "captura.h"
#include "chorda.h"
#include "delineare_mandata.h"
#include "filum.h"
#include "friatio.h"
#include "horologium_ludi.h"
#include "lectiones.h"
#include "ligamina.h"
#include "mundus_forma.h"
#include "mundus_lusor.h"
#include "mundus_solum.h"
#include "piscina.h"
#include "proscaenium.h"
#include "provenientia.h"
#include "statua_glb.h"
#include "statua_structor.h"
#include "tormentum_lusor.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

externus constans ProvenientiaRelatio provenientia_iactator;

#define DIRECTORIUM           "build/iactator"
#define PERSONA_ORDINARIA     "fox-tinkerer"
#define TABULAE_LATITUDO      320u
#define TABULAE_ALTITUDO      180u
#define PICTIONES_MAXIMAE     8192u
#define LOCATAE_MAXIMAE       256u
/* arcus iactus ut series globulorum */
#define GLOBULI               XXIV
#define GRADUS_PER_SECUNDAM   C
#define GRADUS_SECUNDAE       (1.0f / (f32)GRADUS_PER_SECUNDAM)
#define GRADUS_PER_QUADRUM    X
#define ACTA_MAXIMA           8192u
#define PLANITIEI_TEGULAE     X       /* a medio, quoque versus */
#define TEGULA                8.0f

nomen enumeratio {
    ACTIO_CURRIT = ZEPHYRUM,          /* tenta */
    ACTIO_TENET,                      /* bulla saltus tenta */
    ACTIO_SALIT,                      /* cetera: ictus */
    ACTIO_ICIT,
    ACTIO_DIRIGIT,
    ACTIO_SINISTRORSUM,
    ACTIO_DEXTRORSUM,
    ACTIO_SURSUM,
    ACTIO_DEORSUM,
    ACTIO_OCULUS_SINISTRORSUM,
    ACTIO_OCULUS_DEXTRORSUM,
    ACTIO_OCULUS_SURSUM,
    ACTIO_OCULUS_DEORSUM,
    ACTIO_EXI,
    ACTIONES
} Actio;

hic_manens constans Ligamen LIGAMINA[] = {
    { ACTIO_CURRIT, LIGAMEN_BULLA, MODERAMEN_BULLA_TRAHENS_DEXTER },
    { ACTIO_TENET, LIGAMEN_CLAVIS, CLAVIS_SPATIUM },
    { ACTIO_TENET, LIGAMEN_BULLA, MODERAMEN_BULLA_INFERA },
    { ACTIO_SALIT, LIGAMEN_CLAVIS, CLAVIS_SPATIUM },
    { ACTIO_SALIT, LIGAMEN_BULLA, MODERAMEN_BULLA_INFERA },
    { ACTIO_ICIT, LIGAMEN_RUNA, 'f' },
    { ACTIO_ICIT, LIGAMEN_BULLA, MODERAMEN_BULLA_DEXTRA },
    { ACTIO_DIRIGIT, LIGAMEN_RUNA, 'c' },
    { ACTIO_DIRIGIT, LIGAMEN_BULLA, MODERAMEN_BULLA_SUPERA },
    { ACTIO_SINISTRORSUM, LIGAMEN_RUNA, 'a' },
    { ACTIO_DEXTRORSUM, LIGAMEN_RUNA, 'd' },
    { ACTIO_SURSUM, LIGAMEN_RUNA, 'w' },
    { ACTIO_DEORSUM, LIGAMEN_RUNA, 's' },
    { ACTIO_OCULUS_SINISTRORSUM, LIGAMEN_CLAVIS, CLAVIS_SINISTER },
    { ACTIO_OCULUS_DEXTRORSUM, LIGAMEN_CLAVIS, CLAVIS_DEXTER },
    { ACTIO_OCULUS_SURSUM, LIGAMEN_CLAVIS, CLAVIS_SURSUM },
    { ACTIO_OCULUS_DEORSUM, LIGAMEN_CLAVIS, CLAVIS_DEORSUM },
    { ACTIO_EXI, LIGAMEN_RUNA, 'q' }
};

#define LIGAMINUM \
    ((i32)(magnitudo(LIGAMINA) / magnitudo(LIGAMINA[ZEPHYRUM])))

/* quod in actis stat: axes (ambulatio, oculus), actiones ordine Actio */
nomen enumeratio {
    AXIS_DEXTRORSUM = ZEPHYRUM,
    AXIS_SURSUM,
    AXIS_OCULI_DEXTRORSUM,
    AXIS_OCULI_SURSUM,
    AXES
} Axis;

hic_manens constans character* constans ACTIONUM_TITULI[] = {
    "currit", "tenet", "salit", "icit", "dirigit", NIHIL
};
hic_manens constans ActaLudiForma ACTORUM_FORMA = {
    AXES, ACTIONUM_TITULI
};

nomen structura {
    f32 x;
    f32 z;
    f32 latus;
    f32 altitudo;
} Moles;

/* arcae (saltu attinguntur) et turres (iactu solo) */
hic_manens constans Moles ARCAE[] = {
    { -6.0f, -6.0f, 2.0f, 1.6f }, { -9.0f, -8.0f, 3.0f, 3.2f },
    { 5.0f, 7.0f, 2.0f, 1.6f }
};
hic_manens constans Moles TURRES[] = {
    { -36.0f, -42.0f, 11.0f, 7.0f }, { 40.0f, -48.0f, 13.0f, 12.0f },
    { 8.0f, -66.0f, 9.0f, 4.0f }
};
/* scalae ad suggestum: gradus dimidiae unitatis ambulando
 * ascenduntur */
#define SCALARUM_GRADUS   VI
#define SUGGESTUS_X       14.0f
#define SUGGESTUS_Z       -14.0f

#define NUMERUS_MOLIUM(t) \
    ((i32)(magnitudo(t) / magnitudo((t)[ZEPHYRUM])))

nomen structura {
     constans character* res;
     constans character* persona;
     constans character* capturae;
     constans character* basis;
     constans character* acta;          /* iteranda */
     constans character* inscribe;
                    i32  latitudo;
                    i32  altitudo;
                    i32  quadra;        /* 0: sine fine */
                    b32  occulta;
                    b32  fixus;
} Optiones;

nomen structura {
        constans Statua* statua;
     StereometriaMatrix* matrices;
} Forma;

nomen structura {
             Piscina* piscina;
             Piscina* quadri;          /* matrices quadri unius */
         Proscaenium  pro;
            Ligamina  ligamina;
                 b32  maiuscula;       /* Shift: cursus */
      HorologiumLudi  tempus;
         GradusAequi  gradus;
            ActaLudi  iterata;         /* capacitas 0: nulla */
            ActaLudi  inscripta;
             Captura  captura;
     TabulaPixelorum* scriptura;
               Forma  solum;
               Forma  globulus[II];    /* iactus non valet; valet */
               Forma  signum[II];
         MundusLusor  lusor;
      TormentumLusor  iactor;
        MundusCorpus  corpus_prius;    /* ante gradum ultimum */
        StatuaOculus  oculus;
        StatuaOculus  oculus_prior;
                 i32  quadra;
                 i32  graduum;
                 i32  iactus_facti;
                 i32  sigillum;        /* loci omnium graduum */
                 b32  finitum;         /* acta exhausta */
                 b32  fractum;
} Cursus;


/* ==================================================
 * Optiones
 * ================================================== */

interior integer
_usus (vacuum)
{
    fprintf(stderr,
        "usage: iactator [-persona NAME] [-res DIR]\n"
        "                [-magnitudo WxH] [-occulta] [-fixus]\n"
        "                [-quadra N] [-capturae A,B] [-basis PATH]\n"
        "                [-inscribe FILE] [-acta FILE]\n"
        "A figure, its controls, camera and long throws without\n"
        "the walker. -persona none draws a simple built-in figure.\n"
        "-fixus gives the same frames twice. -inscribe records\n"
        "the controls, -acta plays them back.\n");
    redde II;
}

interior b32
_optionem_legere (
              Optiones* o,
    constans character* titulus,
    constans character* valor)
{
    structura {
        constans character*  titulus;
        constans character** locus;
    } textus[VI];
    integer latitudo;
    integer altitudo;
        i32 k;

    textus[ZEPHYRUM].titulus  = "-res";
    textus[ZEPHYRUM].locus    = &o->res;
    textus[I].titulus         = "-persona";
    textus[I].locus           = &o->persona;
    textus[II].titulus        = "-capturae";
    textus[II].locus          = &o->capturae;
    textus[III].titulus       = "-basis";
    textus[III].locus         = &o->basis;
    textus[IV].titulus        = "-acta";
    textus[IV].locus          = &o->acta;
    textus[V].titulus         = "-inscribe";
    textus[V].locus           = &o->inscribe;
    per (k = ZEPHYRUM; k < VI; k++)
    {
        si (strcmp(titulus, textus[k].titulus) == ZEPHYRUM)
        {
            *textus[k].locus = valor;
            redde VERUM;
        }
    }
    si (strcmp(titulus, "-quadra") == ZEPHYRUM)
    {
        o->quadra = (i32)atoi(valor);
        redde o->quadra > ZEPHYRUM && o->quadra < 1000000u;
    }
    si (   strcmp(titulus, "-magnitudo") == ZEPHYRUM
        && sscanf(valor, "%dx%d", &latitudo, &altitudo) == II
        && latitudo >= 160 && altitudo >= 90 && latitudo <= 7680
        && altitudo <= 4320)
    {
        o->latitudo = (i32)latitudo;
        o->altitudo = (i32)altitudo;
        redde VERUM;
    }
    redde FALSUM;
}

interior b32
_optiones_legere (
       Optiones*  o,
        integer   argc,
      character** argv)
{
    integer k;

    memset(o, ZEPHYRUM, magnitudo(*o));
    o->basis     = DIRECTORIUM "/quadrum";
    o->persona   = PERSONA_ORDINARIA;
    o->latitudo  = 1280u;
    o->altitudo  = 720u;
    per (k = I; k < argc; k++)
    {
        si (strcmp(argv[k], "-occulta") == ZEPHYRUM)
        {
            o->occulta = VERUM;
        }
        alioquin si (strcmp(argv[k], "-fixus") == ZEPHYRUM)
        {
            o->fixus = VERUM;
        }
        alioquin si (   k + I < argc
                     && _optionem_legere(o, argv[k], argv[k + I]))
        {
            k++;
        }
        alioquin
        {
            fprintf(stderr, "iactator: %s ?\n", argv[k]);
            redde FALSUM;
        }
    }
    redde VERUM;
}


/* ==================================================
 * Statuae
 * ================================================== */

interior b32
_formam_finire (
           Piscina* piscina,
    StatuaStructor* s,
               i32  signa,
             Forma* forma)
{
    Statua* statua = statua_structor_finire(s);

    si (!statua)
    {
        redde FALSUM;
    }
    statua->nodi[ZEPHYRUM].signa  = signa;
    forma->statua                 = statua;
    forma->matrices = (StereometriaMatrix*)piscina_allocare_ordinatum(
        piscina, (memoriae_index)statua->nodorum
        * magnitudo(StereometriaMatrix), VIII);
    si (!forma->matrices)
    {
        redde FALSUM;
    }
    statua_positura(statua, -I, 0.0f, forma->matrices);
    redde VERUM;
}

interior vacuum
_molem_struere (
    StatuaStructor* s,
               s32  materia,
    constans Moles* m)
{
    statua_structor_capsa(s, materia, stereometria_vector(m->x, 0.0f,
        m->z), stereometria_vector(m->latus, m->altitudo, m->latus));
}

/* planities, scalae, arcae, turres: statua una tota GRESSIBILIS.
 * Parietes nihil tegunt (mundus_solum.h): quod gradu altius est
 * ambulanti obstat, salienti aut volanti patet */
interior b32
_solum_struere (
    Cursus* cursus)
{
        StatuaStructor* s = statua_structor_creare(cursus->piscina);
                   s32  herbae[II];
                   s32  lignum;
                   s32  saxum;
    StereometriaVector  infra = stereometria_vector(0.0f, -10.0f, 0.0f);
                   s32  a;
                   s32  b;
                   i32  k;

    herbae[ZEPHYRUM]  = statua_structor_materia(s, 118.0f, 160.0f,
        82.0f, FALSUM);
    herbae[I]         = statua_structor_materia(s, 108.0f, 150.0f,
        74.0f, FALSUM);
    lignum  = statua_structor_materia(s, 172.0f, 126.0f, 78.0f, FALSUM);
    saxum   = statua_structor_materia(s, 164.0f, 160.0f, 150.0f,
        FALSUM);
    per (a = -PLANITIEI_TEGULAE; a < PLANITIEI_TEGULAE; a++)
    {
        per (b = -PLANITIEI_TEGULAE; b < PLANITIEI_TEGULAE; b++)
        {
                           f32 x    = (f32)a * TEGULA;
                           f32 z    = (f32)b * TEGULA;
                           s32 m    = herbae[(a + b) & I];
            StereometriaVector p00  = stereometria_vector(x, 0.0f, z);
            StereometriaVector p10  = stereometria_vector(x + TEGULA,
                0.0f, z);
            StereometriaVector p01 = stereometria_vector(x, 0.0f,
                z + TEGULA);
            StereometriaVector p11 = stereometria_vector(x + TEGULA,
                0.0f, z + TEGULA);

            statua_structor_triangulum(s, m, p00, p10, p11, infra,
                NIHIL);
            statua_structor_triangulum(s, m, p00, p11, p01, infra,
                NIHIL);
        }
    }
    per (k = I; k <= SCALARUM_GRADUS; k++)
    {
        /* gradus ultimus suggestus ipse est */
        f32 profunditas = k == SCALARUM_GRADUS ? 6.0f : 1.0f;

        statua_structor_capsa(s, saxum, stereometria_vector(SUGGESTUS_X,
            0.0f, SUGGESTUS_Z + (f32)(SCALARUM_GRADUS - k)
            - (k == SCALARUM_GRADUS ? 2.5f : 0.0f)),
            stereometria_vector(6.0f, 0.5f * (f32)k, profunditas));
    }
    per (k = ZEPHYRUM; k < NUMERUS_MOLIUM(ARCAE); k++)
    {
        _molem_struere(s, lignum, &ARCAE[k]);
    }
    per (k = ZEPHYRUM; k < NUMERUS_MOLIUM(TURRES); k++)
    {
        _molem_struere(s, saxum, &TURRES[k]);
    }
    redde _formam_finire(cursus->piscina, s, STATUA_SIGNUM_GRESSIBILE,
        &cursus->solum);
}

/* globulus arcus et discus metae: rubra si iactus non valet */
interior b32
_signa_struere (
    Cursus* cursus)
{
    i32 k;

    per (k = ZEPHYRUM; k < II; k++)
    {
        StatuaStructor* globulus = statua_structor_creare(
            cursus->piscina);
        StatuaStructor* discus   = statua_structor_creare(
            cursus->piscina);
        f32 rubrum = k == I ? 250.0f : 214.0f;
        f32 viride = k == I ? 226.0f : 60.0f;

        statua_structor_gleba(globulus, statua_structor_materia(
            globulus, rubrum, viride, 70.0f, FALSUM),
            stereometria_vector(0.0f, 0.0f, 0.0f),
            stereometria_vector(0.35f, 0.35f, 0.35f), 0.0f, I);
        statua_structor_tubus(discus, statua_structor_materia(discus,
            rubrum, viride, 70.0f, VERUM), stereometria_vector(0.0f,
            0.05f, 0.0f), 2.2f, stereometria_vector(0.0f, 0.2f, 0.0f),
            1.8f, XXIV, 0.0f, 1.0f, VERUM);
        si (   !_formam_finire(cursus->piscina, globulus, ZEPHYRUM,
                   &cursus->globulus[k])
            || !_formam_finire(cursus->piscina, discus, ZEPHYRUM,
                   &cursus->signum[k]))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

/* persona sine plagula: corpus, caput, nasus (facies +z); sine
 * cyclis, ergo membra non movet */
interior constans Statua*
_personam_struere (
    Piscina* piscina)
{
    StatuaStructor* s = statua_structor_creare(piscina);

    statua_structor_gleba(s, statua_structor_materia(s, 70.0f, 110.0f,
        190.0f, FALSUM), stereometria_vector(0.0f, 0.65f, 0.0f),
        stereometria_vector(0.42f, 0.65f, 0.36f), 0.0f, I);
    statua_structor_gleba(s, statua_structor_materia(s, 236.0f, 214.0f,
        190.0f, FALSUM), stereometria_vector(0.0f, 1.55f, 0.0f),
        stereometria_vector(0.4f, 0.4f, 0.38f), 0.0f, II);
    statua_structor_gleba(s, statua_structor_materia(s, 214.0f, 90.0f,
        70.0f, FALSUM), stereometria_vector(0.0f, 1.5f, 0.42f),
        stereometria_vector(0.1f, 0.1f, 0.14f), 0.0f, III);
    redde statua_structor_finire(s);
}

/* ex bibliotheca rerum; NIHIL si deest aut "none" petitur */
interior constans Statua*
_personam_legere (
               Cursus* cursus,
    constans Optiones* o)
{
    BibliothecaRerum bibliotheca;
       StatuaFructus fructus;
           character titulus[CXXVIII];
           character via[BIBLIOTHECA_RERUM_VIA_MAXIMA];

    si (   strcmp(o->persona, "none") == ZEPHYRUM
        || strlen(o->persona) > C)
    {
        redde NIHIL;
    }
    (vacuum)bibliotheca_rerum_aperire(&bibliotheca, o->res,
        lectiones_ambitus(BIBLIOTHECA_RERUM_AMBITUS), NIHIL);
    sprintf(titulus, "statuae/%s.glb", o->persona);
    si (!bibliotheca_rerum_invenire(&bibliotheca,
        BIBLIOTHECA_RERUM_COMMUNIA, titulus, NIHIL, via,
        BIBLIOTHECA_RERUM_VIA_MAXIMA))
    {
        imprimere("iactator: no model %s, drawing a simple figure\n",
            titulus);
        redde NIHIL;
    }
    fructus = statua_glb_legere(filum_legere_totum(via,
        cursus->piscina), cursus->piscina);
    si (!fructus.successus)
    {
        fprintf(stderr, "iactator: %s: %.*s\n", via,
            (integer)fructus.error.mensura,
            (constans character*)fructus.error.datum);
        redde NIHIL;
    }
    redde fructus.statua;
}

/* statuae, tabula gressus, persona in medio stans */
interior b32
_mundum_struere (
               Cursus* cursus,
    constans Optiones* o)
{
    constans Statua* persona = _personam_legere(cursus, o);
        MundusSolum* solum;

    si (!persona)
    {
        persona = _personam_struere(cursus->piscina);
    }
    si (!persona || !_solum_struere(cursus) || !_signa_struere(cursus))
    {
        redde FALSUM;
    }
    solum = mundus_solum_struere(cursus->solum.statua, cursus->piscina);
    mundus_lusor_initiare(&cursus->lusor, NIHIL);
    mundus_lusor_solum_ponere(&cursus->lusor, solum);
    cursus->lusor.forma            = mundus_forma(persona,
        cursus->piscina);
    cursus->lusor.oculus_liber   = VERUM;
    cursus->lusor.oculi_gyrus    = 0.0f;
    cursus->lusor.corpus.facies  = 180.0f;
    tormentum_lusor_initiare(&cursus->iactor, NIHIL);
    si (   !solum
        || !mundus_lusor_ponere(&cursus->lusor, 0.0f, 0.0f)
        || !tormentum_lusor_oculum_ponere(&cursus->iactor,
               &cursus->lusor, &cursus->oculus))
    {
        redde FALSUM;
    }
    cursus->corpus_prius = cursus->lusor.corpus;
    cursus->oculus_prior = cursus->oculus;
    redde VERUM;
}


/* ==================================================
 * Voluntas
 * ================================================== */

/* FALSUM: exeundum */
interior b32
_iussa_curare (
    Cursus* cursus)
{
            Ligamina* l = &cursus->ligamina;
             Eventus  e;
    ModeramenNotitia  notitia;

    fenestra_perscrutari_eventus(cursus->pro.fenestra);
    dum (fenestra_obtinere_eventus(cursus->pro.fenestra, &e))
    {
        si (e.genus == EVENTUS_CLAUDERE)
        {
            redde FALSUM;
        }
        (vacuum)ligamina_eventum_accipere(l, &e);
        /* Shift sola non ubique nuntiatur: ex clave quavis legitur */
        si (e.genus == EVENTUS_CLAVIS_DEPRESSUS)
        {
            cursus->maiuscula = (e.datum.clavis.modificantes
                & MOD_SHIFT) != ZEPHYRUM;
        }
        si (e.genus == EVENTUS_DEFOCUS)
        {
            cursus->maiuscula = FALSUM;
        }
    }
    proscaenium_moderamen_colligere(&cursus->pro);
    dum (proscaenium_notitiam_haurire(&cursus->pro, &notitia))
    {
        ligamina_notitiam_accipere(l, &notitia);
    }
    redde !ligamina_ictum(l, ACTIO_EXI)
        && !fenestra_debet_claudere(cursus->pro.fenestra);
}

/* claves et baculi in voluntatem gradus unius */
interior vacuum
_voluntatem_legere (
              Cursus* cursus,
    ActaLudiVoluntas* v)
{
             Ligamina* l        = &cursus->ligamina;
    ModeramenIntentum  ambulat  = ligamina_baculus(l);
    ModeramenIntentum  spectat = moderamen_lusor_intentum_dexter(
        &l->lusor);
                  i32 k;

    v->axes[AXIS_DEXTRORSUM] = acta_ludi_centesimae(ligamina_axis(l,
        ACTIO_SINISTRORSUM, ACTIO_DEXTRORSUM, ambulat.dextrorsum));
    v->axes[AXIS_SURSUM] = acta_ludi_centesimae(ligamina_axis(l,
        ACTIO_DEORSUM, ACTIO_SURSUM, ambulat.sursum));
    v->axes[AXIS_OCULI_DEXTRORSUM] = acta_ludi_centesimae(
        ligamina_axis(l, ACTIO_OCULUS_SINISTRORSUM,
        ACTIO_OCULUS_DEXTRORSUM, spectat.dextrorsum));
    v->axes[AXIS_OCULI_SURSUM] = acta_ludi_centesimae(ligamina_axis(l,
        ACTIO_OCULUS_DEORSUM, ACTIO_OCULUS_SURSUM, spectat.sursum));
    si (cursus->maiuscula || ligamina_tenta(l, ACTIO_CURRIT))
    {
        v->actiones |= (i32)I << ACTIO_CURRIT;
    }
    si (ligamina_tenta(l, ACTIO_TENET))
    {
        v->actiones |= (i32)I << ACTIO_TENET;
    }
    per (k = ACTIO_SALIT; k <= ACTIO_DIRIGIT; k++)
    {
        si (ligamina_ictum(l, k))
        {
            v->actiones |= (i32)I << k;
        }
    }
}

/* ex actis aut ex lusore; inscribitur si petitum est */
interior vacuum
_voluntatem_capere (
              Cursus* cursus,
    ActaLudiVoluntas* v)
{
    memset(v, ZEPHYRUM, magnitudo(*v));
    si (cursus->iterata.capacitas > ZEPHYRUM)
    {
        cursus->finitum = !acta_ludi_proxima(&cursus->iterata, v);
        si (cursus->finitum)
        {
            redde;
        }
    }
    alioquin
    {
        _voluntatem_legere(cursus, v);
    }
    si (   cursus->inscripta.capacitas > ZEPHYRUM
        && !acta_ludi_addere(&cursus->inscripta, v))
    {
        fprintf(stderr, "iactator: recording is full\n");
        cursus->fractum = VERUM;
    }
}

interior vacuum
_voluntatem_exsequi (
                       Cursus* cursus,
    constans ActaLudiVoluntas* v)
{
    MundusLusor* l = &cursus->lusor;

    l->manus_dextrorsum  = (f32)v->axes[AXIS_DEXTRORSUM] / 100.0f;
    l->manus_sursum      = (f32)v->axes[AXIS_SURSUM] / 100.0f;
    l->versio_dextrorsum  = (f32)v->axes[AXIS_OCULI_DEXTRORSUM]
        / 100.0f;
    l->versio_sursum  = (f32)v->axes[AXIS_OCULI_SURSUM] / 100.0f;
    l->cursus_manus   = (v->actiones & (I << ACTIO_CURRIT)) != ZEPHYRUM;
    l->saltus_manus   = (v->actiones & (I << ACTIO_TENET)) != ZEPHYRUM;
    si (v->actiones & (I << ACTIO_SALIT))
    {
        tormentum_lusor_salire(&cursus->iactor, l);
    }
    si (v->actiones & (I << ACTIO_ICIT))
    {
        tormentum_lusor_icere(&cursus->iactor, l);
    }
    si (   (v->actiones & (I << ACTIO_DIRIGIT))
        && !tormentum_desinere(&cursus->iactor.tormentum))
    {
        (vacuum)tormentum_lusor_incipere(&cursus->iactor, l);
    }
}


/* ==================================================
 * Gradus
 * ================================================== */

interior vacuum
_gradi (
    Cursus* cursus)
{
         MundusLusor* l = &cursus->lusor;
    ActaLudiVoluntas  voluntas;
    structura {
        f32 locus[IV];
        i32 prius;
    } vestigium;
              chorda octeti;
                 s32 status_prior = cursus->iactor.tormentum.status;

    _voluntatem_capere(cursus, &voluntas);
    si (cursus->finitum)
    {
        redde;
    }
    cursus->corpus_prius = l->corpus;
    cursus->oculus_prior = cursus->oculus;
    _voluntatem_exsequi(cursus, &voluntas);

    /* ordo in tormentum_lusor.h datus */
    mundus_lusor_oculum_curare(l, GRADUS_SECUNDAE);
    tormentum_lusor_curare(&cursus->iactor, l, GRADUS_SECUNDAE);
    l->statur = cursus->iactor.tormentum.status != TORMENTUM_QUIES;
    mundus_lusor_gradi(l, GRADUS_SECUNDAE);
    (vacuum)tormentum_lusor_oculum_ponere(&cursus->iactor, l,
        &cursus->oculus);

    si (   status_prior                    == TORMENTUM_VOLAT
        && cursus->iactor.tormentum.status == TORMENTUM_QUIES)
    {
        cursus->iactus_facti++;
    }
    vestigium.locus[ZEPHYRUM]  = l->corpus.x;
    vestigium.locus[I]         = l->corpus.y;
    vestigium.locus[II]        = l->corpus.z;
    vestigium.locus[III]       = l->corpus.facies;
    vestigium.prius            = cursus->sigillum;
    octeti.datum               = (i8*)&vestigium;
    octeti.mensura             = (i32)magnitudo(vestigium);
    cursus->sigillum           = friatio_fnv1a(octeti);
    cursus->graduum++;
}


/* ==================================================
 * Pictura
 * ================================================== */

interior f32
_inter (
    f32 a,
    f32 b,
    f32 pars)
{
    redde a + (b - a) * pars;
}

/* via breviore: 350 -> 10 per 0 it */
interior f32
_gyrus_inter (
    f32 a,
    f32 b,
    f32 pars)
{
    f32 d = b - a;

    d = d > 180.0f ? d - 360.0f : d < -180.0f ? d + 360.0f : d;
    redde a + d * pars;
}

interior StatuaOculus
_oculus_quadri (
    constans Cursus* cursus,
                f32  pars)
{
     constans StatuaOculus* a = &cursus->oculus_prior;
              StatuaOculus  o = cursus->oculus;

    o.locus.x     = _inter(a->locus.x, o.locus.x, pars);
    o.locus.y     = _inter(a->locus.y, o.locus.y, pars);
    o.locus.z     = _inter(a->locus.z, o.locus.z, pars);
    o.gyrus       = _gyrus_inter(a->gyrus, o.gyrus, pars);
    o.inclinatio  = _inter(a->inclinatio, o.inclinatio, pars);
    redde o;
}

interior vacuum
_formam_addere (
             Cursus* cursus,
    constans  Forma* forma,
                f32  x,
                f32  y,
                f32  z)
{
    StatuaLocata locata;

    memset(&locata, ZEPHYRUM, magnitudo(locata));
    locata.statua    = forma->statua;
    locata.matrices  = forma->matrices;
    locata.locatio   = stereometria_ex_trs(
        stereometria_vector(x, y, z),
        stereometria_quaternio_identitas(),
        stereometria_vector(1.0f, 1.0f, 1.0f));
    (vacuum)statua_locatae_addere(cursus->pro.index, &locata);
}

/* dum dirigitur aut numeratur: arcus et discus sub meta */
interior vacuum
_iactum_addere (
    Cursus* cursus)
{
    constans Tormentum* t = &cursus->iactor.tormentum;
                   i32  k;

    si (   t->status != TORMENTUM_DIRIGIT
        && t->status != TORMENTUM_NUMERAT)
    {
        redde;
    }
    _formam_addere(cursus, &cursus->signum[t->iactus_valet ? I
        : ZEPHYRUM], t->meta_x, t->meta_y, t->meta_z);
    per (k = I; k < GLOBULI && t->iactus_valet; k++)
    {
        f32 x;
        f32 y;
        f32 z;

        tormentum_iactus_locus(&t->iactus, t->iactus.tempus * (f32)k
            / (f32)GLOBULI, &x, &y, &z);
        _formam_addere(cursus, &cursus->globulus[I], x, y, z);
    }
}

interior vacuum
_scaenam_implere (
    Cursus* cursus,
       f32  pars)
{
    MundusCorpus corpus = cursus->lusor.corpus;
    StatuaLocata locata;

    corpus.x = _inter(cursus->corpus_prius.x, corpus.x, pars);
    corpus.y = _inter(cursus->corpus_prius.y, corpus.y, pars);
    corpus.z = _inter(cursus->corpus_prius.z, corpus.z, pars);
    statua_locatae_vacare(cursus->pro.index);
    _formam_addere(cursus, &cursus->solum, 0.0f, 0.0f, 0.0f);
    si (mundus_corpus_locare(&corpus, &cursus->lusor.forma, &locata,
        cursus->quadri))
    {
        (vacuum)statua_locatae_addere(cursus->pro.index, &locata);
    }
    _iactum_addere(cursus);
}

interior vacuum
_scribere (
                Cursus* cursus,
                   i32  y,
    constans character* textus)
{
    chorda c = chorda_ex_literis(textus, cursus->quadri);

    tabula_pixelorum_pingere_chordam(cursus->scriptura, VII, y + I, c,
        RGB(XX, XXV, XXXV));
    tabula_pixelorum_pingere_chordam(cursus->scriptura, VI, y, c,
        RGB(CCL, CCL, CCXL));
}

interior vacuum
_statum_scribere (
    constans Cursus* cursus,
          character* textus)
{
    constans Tormentum* t = &cursus->iactor.tormentum;

    commutatio (t->status)
    {
        casus TORMENTUM_DIRIGIT:
            sprintf(textus, "Aiming, %.0f away%s",
                (f64)t->iactus.distantia, t->iactus_valet ? ""
                : ": cannot land there");
            frange;
        casus TORMENTUM_NUMERAT:
            sprintf(textus, "Throw in %d", (integer)tormentum_numerus(
                t));
            frange;
        casus TORMENTUM_VOLAT:
            sprintf(textus, "Flying");
            frange;
        ordinarius:
            sprintf(textus, "Throws %u   Dashes %u%s",
                cursus->iactus_facti, (i32)cursus->lusor.corpus
                .ictus_copia, t->refectio_restat > 0.0f
                ? "   next throw loading" : "");
            frange;
    }
}

interior vacuum
_scripturam_pingere (
    Cursus* cursus)
{
    b32 dirigit = cursus->iactor.tormentum.status == TORMENTUM_DIRIGIT
        || cursus->iactor.tormentum.status == TORMENTUM_NUMERAT;
    character textus[C];

    tabula_pixelorum_vacare(cursus->scriptura, ZEPHYRUM);
    _statum_scribere(cursus, textus);
    _scribere(cursus, V, textus);
    _scribere(cursus, TABULAE_ALTITUDO - XXII, dirigit
        ? "WASD move target  Space throw  C cancel"
        : "WASD walk  Shift run  Space jump  F dash");
    _scribere(cursus, TABULAE_ALTITUDO - XII,
        dirigit ? "Arrows look  Q quit"
        : "Arrows look  C aim a throw  Q quit");
    (vacuum)pictrix_tabulam_pingere(cursus->pro.pictrix,
        cursus->scriptura, VERUM);
}

interior b32
_capere (
                vacuum* ctx,
    constans character* via)
{
    Cursus* cursus = (Cursus*)ctx;

    redde captura_quadrum_scribere(&cursus->captura,
        cursus->pro.pictrix, cursus->piscina, via);
}

interior vacuum
_pingere (
    Cursus* cursus)
{
    StatuaPictrixLux lux     = statua_pictrix_lux_ordinaria();
                 f32 pars    = gradus_aequi_pars(&cursus->gradus);
        StatuaOculus oculus  = _oculus_quadri(cursus, pars);
                 i32 latitudo;
                 i32 altitudo;

    si (!pictrix_quadrum_incipere(cursus->pro.pictrix, RGB(CXXX, CLXX,
        CCX)))
    {
        redde;       /* fenestra minuta */
    }
    /* non piscina ludi: pictor in ea quoque quadro sua condit */
    piscina_vacare(cursus->quadri);
    pictrix_magnitudo(cursus->pro.pictrix, &latitudo, &altitudo);
    lux.umbrarum_distantia = 60.0f;
    _scaenam_implere(cursus, pars);
    si (   statua_locatae_parare(cursus->pro.index, cursus->pro.sp)
           > ZEPHYRUM
        || !statua_locatae_scaenam_pingere(cursus->pro.index,
            cursus->pro.sp, &oculus, ZEPHYRUM, ZEPHYRUM, latitudo,
            altitudo, &lux, NIHIL))
    {
        cursus->fractum = VERUM;
    }
    _scripturam_pingere(cursus);
    si (captura_indicis_curare(&cursus->captura, &cursus->tempus.passus,
        _capere, cursus) == CAPTURA_FRACTA)
    {
        cursus->fractum = VERUM;
    }
    (vacuum)pictrix_praesentare(cursus->pro.pictrix);
}


/* ==================================================
 * Principale
 * ================================================== */

interior b32
_fenestram_parare (
               Cursus* cursus,
    constans Optiones* o)
{
    FenestraConfiguratio configuratio;
     ProscaeniumOptiones optiones;

    memset(&configuratio, ZEPHYRUM, magnitudo(configuratio));
    memset(&optiones, ZEPHYRUM, magnitudo(optiones));
    configuratio.titulus   = "Iactator";
    configuratio.latitudo  = o->latitudo;
    configuratio.altitudo  = o->altitudo;
    configuratio.vexilla   = o->occulta ? FENESTRA_OCCULTA
        : (FENESTRA_ORDINARIA | FENESTRA_CENTRATA);
    optiones.pictrix.umbratorum_sedes  = PROSCAENII_UMBRATORES;
    optiones.pictiones                 = PICTIONES_MAXIMAE;
    optiones.locatae                   = LOCATAE_MAXIMAE;
    si (o->occulta)
    {
        optiones.pictrix.latitudo = o->latitudo;
        optiones.pictrix.altitudo = o->altitudo;
    }
    si (   !ligamina_initiare(&cursus->ligamina, LIGAMINA, LIGAMINUM,
            ACTIONES)
        || !proscaenium_fenestram_aperire(&cursus->pro, cursus->piscina,
            &configuratio)
        || !proscaenium_pictricem_aperire(&cursus->pro, cursus->piscina,
            &optiones))
    {
        redde FALSUM;
    }
    /* sine moderamine claves manent */
    (vacuum)proscaenium_moderamen_aperire(&cursus->pro,
        cursus->piscina);
    si (!o->occulta)
    {
        fenestra_monstrare(cursus->pro.fenestra);
        fenestra_focus(cursus->pro.fenestra);
    }
    redde VERUM;
}

interior vacuum
_ansa (
               Cursus* cursus,
    constans Optiones* o)
{
    s64 ms;
    i32 gradus;

    horologium_ludi_incipere(&cursus->tempus, ZEPHYRUM);
    dum (   _iussa_curare(cursus) && !cursus->fractum
         && !horologium_ludi_finitum(&cursus->tempus)
         && !cursus->finitum)
    {
        si (!horologium_ludi_quadrum(&cursus->tempus, &ms))
        {
            fenestra_expectare_eventus(cursus->pro.fenestra,
                (Mora)horologium_ludi_mora(&cursus->tempus));
            perge;
        }
        per (gradus = gradus_aequi_quot(&cursus->gradus, ms);
            gradus > ZEPHYRUM && !cursus->finitum; gradus--)
        {
            _gradi(cursus);
        }
        _pingere(cursus);
        cursus->quadra++;
        si (o->quadra > ZEPHYRUM && cursus->quadra >= o->quadra)
        {
            frange;
        }
    }
}

interior b32
_acta_parare (
               Cursus* cursus,
    constans Optiones* o)
{
    i32 linea = ZEPHYRUM;

    si (o->acta)
    {
        chorda textus = filum_legere_totum(o->acta, cursus->piscina);

        si (   textus.mensura == ZEPHYRUM
            || !acta_ludi_creare(&cursus->iterata, &ACTORUM_FORMA,
                ACTA_MAXIMA, cursus->piscina)
            || !acta_ludi_legere(&cursus->iterata, textus, &linea))
        {
            fprintf(stderr, "iactator: %s: cannot read, line %u\n",
                o->acta, linea);
            redde FALSUM;
        }
    }
    redde !o->inscribe || acta_ludi_creare(&cursus->inscripta,
        &ACTORUM_FORMA, ACTA_MAXIMA, cursus->piscina);
}

interior integer
_ludere (
               Cursus* cursus,
    constans Optiones* o)
{
    constans MundusCorpus* c = &cursus->lusor.corpus;
              PassusFixus  passus;
                      i32  relictae;

    memset(&passus, ZEPHYRUM, magnitudo(passus));
    si (   o->fixus && (!passus_fixus_initiare(&passus,
        PASSUS_FIXUS_ORDINARIUS) || (o->capturae
        && !passus_fixus_capturas_legere(&passus, o->capturae))))
    {
        redde _usus();
    }
    horologium_ludi_initiare(&cursus->tempus, &passus, XVI, NIHIL);
    cursus->captura.basis = o->basis;
    gradus_aequi_initiare(&cursus->gradus, GRADUS_PER_SECUNDAM,
        GRADUS_PER_QUADRUM);
    si (!_acta_parare(cursus, o))
    {
        redde I;
    }
    cursus->scriptura = tabula_pixelorum_creare_nuda(cursus->piscina,
        TABULAE_LATITUDO, TABULAE_ALTITUDO);
    si (   !cursus->scriptura || !_mundum_struere(cursus, o)
        || !filum_directorium_creare_cum_parentibus(DIRECTORIUM)
        || !_fenestram_parare(cursus, o))
    {
        (vacuum)proscaenium_claudere(&cursus->pro);
        fprintf(stderr, "iactator: cannot start (window, graphics"
            " card or memory)\n");
        redde I;
    }
    _ansa(cursus, o);
    si (o->inscribe && !filum_scribere(o->inscribe, acta_ludi_scribere(
        &cursus->inscripta, cursus->piscina)))
    {
        fprintf(stderr, "iactator: %s: cannot write\n", o->inscribe);
        cursus->fractum = VERUM;
    }
    imprimere("iactator: finis: quadra %u gradus %u iactus %u"
        " locus %.3f %.3f %.3f sigillum %08x\n", cursus->quadra,
        cursus->graduum, cursus->iactus_facti, (f64)c->x, (f64)c->y,
        (f64)c->z, cursus->sigillum);
    relictae = proscaenium_claudere(&cursus->pro);
    si (relictae > ZEPHYRUM)
    {
        fprintf(stderr, "iactator: res machinae relictae: %u\n",
            relictae);
        redde I;
    }
    redde cursus->fractum ? I : ZEPHYRUM;
}

integer
principale (
      integer   argc,
    character** argv)
{
    Optiones  o;
     Piscina* piscina;
      Cursus* cursus;
     integer  exitus;

    si (provenientia_respondere((s32)argc, argv,
        &provenientia_iactator))
    {
        redde ZEPHYRUM;
    }
    si (!_optiones_legere(&o, argc, argv))
    {
        redde _usus();
    }
    piscina  = piscina_generare_dynamicum("iactator", M * M);
    cursus   = (Cursus*)piscina_allocare_ordinatum(piscina,
        magnitudo(*cursus), VIII);
    si (!cursus)
    {
        redde I;
    }
    memset(cursus, ZEPHYRUM, magnitudo(*cursus));
    cursus->piscina  = piscina;
    cursus->quadri   = piscina_generare_dynamicum("iactator.quadri",
        LXIV * M);
    exitus           = _ludere(cursus, &o);
    piscina_destruere(cursus->quadri);
    piscina_destruere(piscina);
    redde exitus;
}
