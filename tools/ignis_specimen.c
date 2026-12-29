/* tools/ignis_specimen.c - AREA IGNIUM in fenestra: dolia quae
 * explodunt (ignis.h, corpora_vis.h)
 *
 * Usus:
 *   bin/ignis_specimen [-magnitudo LxA] [-dux] [-occulta] [-quadra N]
 *                      [-capturae A,B,C] [-basis VIA]
 *   bin/ignis_specimen -mensura    cursus scriptus sine fenestra
 *
 * Claves: W A S D aut sagittae ambulant; F dolium proximum accendit;
 * E tollit et iacit; R iterum; Q aut Esc exit. Moderamen: baculus,
 * bulla sinistra accendit, infera tollit, selectio iterum.
 *
 * -dux: cursus scriptus, quadrum quodque gradus unus.
 * Exitus: 0 | 1 fractum | 2 usus pravus.
 */

/* <aedilis obiectum="build/fabrica/provenientia/ignis_specimen.c"/> */

#include "latina.h"
#include "captura.h"
#include "chorda.h"
#include "delineare_mandata.h"
#include "eventus.h"
#include "fenestra.h"
#include "horologium_ludi.h"
#include "ignis_area.h"
#include "ligamina.h"
#include "passus_fixus.h"
#include "piscina.h"
#include "proscaenium.h"
#include "provenientia.h"
#include "statua_locatae.h"
#include "statua_pictrix.h"
#include "statua_structor.h"
#include "tabula_pixelorum.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

externus constans ProvenientiaRelatio provenientia_ignis_specimen;

#define PI                 3.14159265f
#define TABULAE_LATITUDO   320u
#define TABULAE_ALTITUDO   180u
#define GRADUS_MENSURAE    1100u
#define FULGORES           XXXII
#define FULGORIS_GRADUS    XL
#define VAPORES_FULGORIS   X
#define LUSOR              (IGNIS_AREAE_METAE - I)

nomen enumeratio {
    ACTIO_DEXTRORSUM = ZEPHYRUM,
    ACTIO_SINISTRORSUM,
    ACTIO_SURSUM,
    ACTIO_DEORSUM,
    ACTIO_ACCENDE,
    ACTIO_MANUS,
    ACTIO_ITERUM,
    ACTIO_EXI,
    ACTIONES
} Actio;

hic_manens constans Ligamen LIGAMINA[] = {
    { ACTIO_DEXTRORSUM, LIGAMEN_CLAVIS, CLAVIS_DEXTER },
    { ACTIO_DEXTRORSUM, LIGAMEN_RUNA, 'd' },
    { ACTIO_SINISTRORSUM, LIGAMEN_CLAVIS, CLAVIS_SINISTER },
    { ACTIO_SINISTRORSUM, LIGAMEN_RUNA, 'a' },
    { ACTIO_SURSUM, LIGAMEN_CLAVIS, CLAVIS_SURSUM },
    { ACTIO_SURSUM, LIGAMEN_RUNA, 'w' },
    { ACTIO_DEORSUM, LIGAMEN_CLAVIS, CLAVIS_DEORSUM },
    { ACTIO_DEORSUM, LIGAMEN_RUNA, 's' },
    { ACTIO_ACCENDE, LIGAMEN_RUNA, 'f' },
    { ACTIO_ACCENDE, LIGAMEN_BULLA, MODERAMEN_BULLA_SINISTRA },
    { ACTIO_MANUS, LIGAMEN_RUNA, 'e' },
    { ACTIO_MANUS, LIGAMEN_BULLA, MODERAMEN_BULLA_INFERA },
    { ACTIO_ITERUM, LIGAMEN_RUNA, 'r' },
    { ACTIO_ITERUM, LIGAMEN_BULLA, MODERAMEN_BULLA_SELECTIO },
    { ACTIO_EXI, LIGAMEN_RUNA, 'q' },
    { ACTIO_EXI, LIGAMEN_CLAVIS, CLAVIS_EFFUGIUM }
};

nomen structura {
    constans character* capturae;
    constans character* basis;
                   i32  latitudo;
                   i32  altitudo;
                   i32  quadra;
                   b32  dux;
                   b32  occulta;
                   b32  mensura;
} Optiones;

nomen structura {
        constans Statua* statua;
     StereometriaMatrix* matrices;
} Figura;

nomen structura {
    StereometriaVector locus;
                   i32 gradus;     /* ZEPHYRUM: nullus */
} Fulgor;

nomen structura {
            Piscina* piscina;
        Proscaenium  pro;
           Ligamina  ligamina;
          IgnisArea  area;
             Fulgor  fulgores[FULGORES];
                i32  fulgor;
        StatuaVapor  vapores[FULGORES * VAPORES_FULGORIS];
             Figura  solum;
             Figura  dolium;
             Figura  dolium_ardens;
             Figura  cista;
             Figura  lusor;
             Figura  straminea;
             Figura  straminea_icta;
             Figura  flamma;
        PassusFixus  passus;
            Captura  captura;
    TabulaPixelorum* scriptura;
                b32  fractum;
} Cursus;


/* ==================================================
 * Optiones
 * ================================================== */

interior integer
_usus (vacuum)
{
    fprintf(stderr,
        "usage: ignis_specimen [-magnitudo WxH] [-dux] [-occulta]\n"
        "                      [-quadra N] [-capturae A,B,C]"
        " [-basis PATH]\n"
        "       ignis_specimen -mensura\n");
    redde II;
}

interior b32
_optiones_legere (
       Optiones*  o,
        integer   argc,
      character** argv)
{
    integer latitudo;
    integer altitudo;
    integer k;

    memset(o, ZEPHYRUM, magnitudo(*o));
    o->basis     = "build/ignis";
    o->latitudo  = 1280u;
    o->altitudo  = 720u;
    per (k = I; k < argc; k++)
    {
        constans character* t = argv[k];
        constans character* v = k + I < argc ? argv[k + I] : NIHIL;

        si (strcmp(t, "-dux") == ZEPHYRUM)
        {
            o->dux = VERUM;
        }
        alioquin si (strcmp(t, "-occulta") == ZEPHYRUM)
        {
            o->occulta = VERUM;
        }
        alioquin si (strcmp(t, "-mensura") == ZEPHYRUM)
        {
            o->mensura = VERUM;
        }
        alioquin si (v && strcmp(t, "-basis") == ZEPHYRUM)
        {
            o->basis = v;
            k++;
        }
        alioquin si (v && strcmp(t, "-capturae") == ZEPHYRUM)
        {
            o->capturae = v;
            k++;
        }
        alioquin si (   v && strcmp(t, "-quadra") == ZEPHYRUM
                     && atoi(v) > ZEPHYRUM)
        {
            o->quadra = (i32)atoi(v);
            k++;
        }
        alioquin si (   v && strcmp(t, "-magnitudo") == ZEPHYRUM
                     && sscanf(v, "%dx%d", &latitudo, &altitudo) == II
                     && latitudo >= 160 && altitudo >= 90
                     && latitudo <= 7680
                     && altitudo <= 4320)
        {
            o->latitudo = (i32)latitudo;
            o->altitudo = (i32)altitudo;
            k++;
        }
        alioquin
        {
            fprintf(stderr, "ignis_specimen: %s ?\n", t);
            redde FALSUM;
        }
    }
    redde VERUM;
}


/* ==================================================
 * Figurae
 * ================================================== */

interior StereometriaVector
_v (
    f32 x,
    f32 y,
    f32 z)
{
    redde stereometria_vector(x, y, z);
}

interior b32
_figuram_finire (
           Piscina* piscina,
    StatuaStructor* s,
               b32  emissiva,
            Figura* f)
{
    Statua* statua = statua_structor_finire(s);
       i32  k;

    si (!statua)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < statua->materiarum; k++)
    {
        statua->materiae[k].emissiva    = emissiva;
        statua->materiae[k].sine_umbra  = emissiva;
    }
    f->statua    = statua;
    f->matrices  = (StereometriaMatrix*)piscina_allocare_ordinatum(
        piscina, statua->nodorum * magnitudo(StereometriaMatrix), VIII);
    si (!f->matrices)
    {
        redde FALSUM;
    }
    statua_positura(statua, -I, 0.0f, f->matrices);
    redde VERUM;
}

/* pavimentum tessellatum, muri */
interior b32
_solum_struere (
    Cursus* c)
{
    StatuaStructor* s = statua_structor_creare(c->piscina);
               s32  terra = statua_structor_materia(s, 126.0f, 134.0f,
                   98.0f, FALSUM);
               s32 clarum = statua_structor_materia(s, 172.0f, 160.0f,
                   136.0f, FALSUM);
               s32 fuscum = statua_structor_materia(s, 160.0f, 148.0f,
                   126.0f, FALSUM);
               s32 lapis = statua_structor_materia(s, 128.0f, 122.0f,
                   120.0f, FALSUM);
               s32 tectum = statua_structor_materia(s, 156.0f, 150.0f,
                   146.0f, FALSUM);
               i32 k;

    statua_structor_capsa(s, terra, _v(0.0f, -1.06f, 0.0f), _v(80.0f,
        1.0f, 80.0f));
    per (k = ZEPHYRUM; k < 108u; k++)
    {
        i32 i = k % XVIII;
        i32 j = k / XVIII;

        statua_structor_capsa(s, (i + j) % II ? clarum : fuscum,
            _v((f32)i - 8.5f, -0.2f, (f32)j * 2.0f - 5.0f), _v(1.0f,
            0.2f, 2.0f));
    }
    per (k = ZEPHYRUM; k < IGNIS_AREAE_MURI; k++)
    {
        constans IgnisMurus* m = &c->area.muri[k];

        statua_structor_capsa(s, lapis, _v(m->medium.x, m->medium.y
            - m->dimidium.y, m->medium.z), _v(m->dimidium.x * 2.0f,
            m->dimidium.y * 2.0f - 0.1f, m->dimidium.z * 2.0f));
        statua_structor_capsa(s, tectum, _v(m->medium.x, m->medium.y
            + m->dimidium.y - 0.1f, m->medium.z), _v(m->dimidium.x
            * 2.0f + 0.06f, 0.1f, m->dimidium.z * 2.0f + 0.06f));
    }
    redde _figuram_finire(c->piscina, s, FALSUM, &c->solum);
}

interior b32
_dolium_struere (
    Cursus* c,
       b32  ardens,
    Figura* f)
{
    StatuaStructor* s = statua_structor_creare(c->piscina);
               s32  latus = ardens ? statua_structor_materia(s, 255.0f,
                   150.0f, 60.0f, FALSUM) : statua_structor_materia(s,
                   176.0f, 46.0f, 36.0f, FALSUM);
               s32 circulus = statua_structor_materia(s, 70.0f, 66.0f,
                   70.0f, FALSUM);
               f32 h = IGNIS_DOLII_ALTITUDO * 0.5f;
               f32 r = IGNIS_DOLII_RADIUS;
               i32 k;

    statua_structor_tubus(s, latus, _v(0.0f, -h, 0.0f), r * 0.94f,
        _v(0.0f, h, 0.0f), r * 0.94f, XVI, 0.0f, 1.0f, VERUM);
    statua_structor_tubus(s, latus, _v(0.0f, h, 0.0f), r * 0.94f,
        _v(0.0f, -h, 0.0f), r * 0.94f, XVI, 0.0f, 1.0f, VERUM);
    per (k = ZEPHYRUM; k < III; k++)
    {
        f32 y = ((f32)k - 1.0f) * h * 0.86f;

        statua_structor_tubus(s, circulus, _v(0.0f, y - 0.035f, 0.0f),
            r, _v(0.0f, y + 0.035f, 0.0f), r, XVI, 0.0f, 1.0f, VERUM);
    }
    /* fomes */
    statua_structor_tubus(s, circulus, _v(0.0f, h, 0.0f), 0.02f,
        _v(0.05f, h + 0.14f, 0.0f), 0.015f, VI, 0.0f, 1.0f, VERUM);
    redde _figuram_finire(c->piscina, s, FALSUM, f);
}

interior b32
_cistam_struere (
    Cursus* c)
{
    StatuaStructor* s = statua_structor_creare(c->piscina);
               s32  tabula = statua_structor_materia(s, 188.0f, 144.0f,
                   88.0f, FALSUM);
               s32 margo = statua_structor_materia(s, 138.0f, 98.0f,
                   58.0f, FALSUM);
               f32 d = IGNIS_CISTAE_DIMIDIUM;
               i32 k;

    statua_structor_capsa(s, tabula, _v(0.0f, 0.02f - d, 0.0f),
        _v(d * 2.0f - 0.04f, d * 2.0f - 0.04f, d * 2.0f - 0.04f));
    per (k = ZEPHYRUM; k < IV; k++)
    {
        f32 x = (k & I) ? d - 0.04f : 0.04f - d;
        f32 z = (k & II) ? d - 0.04f : 0.04f - d;

        statua_structor_capsa(s, margo, _v(x, -d, z), _v(0.08f, d
            * 2.0f, 0.08f));
        statua_structor_capsa(s, margo, _v(0.0f, (k & I) ? d - 0.08f
            : -d, z), _v(d * 2.0f, 0.08f, 0.08f));
        statua_structor_capsa(s, margo, _v(x, (k & II) ? d - 0.08f : -d,
            0.0f), _v(0.08f, 0.08f, d * 2.0f));
    }
    redde _figuram_finire(c->piscina, s, FALSUM, &c->cista);
}

/* persona simplex: corpus, caput, brachia; nasus quo spectat (+x) */
interior b32
_personam_struere (
    Cursus* c,
       f32  rubrum,
       f32  viride,
       f32  caeruleum,
       b32  spectat,
    Figura* f)
{
    StatuaStructor* s = statua_structor_creare(c->piscina);
               s32  vestis = statua_structor_materia(s, rubrum, viride,
                   caeruleum, FALSUM);
               s32 cutis = statua_structor_materia(s, 232.0f, 196.0f,
                   150.0f, FALSUM);

    statua_structor_tubus(s, vestis, _v(0.0f, 0.0f, 0.0f), 0.24f,
        _v(0.0f, 1.25f, 0.0f), 0.17f, X, 0.0f, 1.0f, VERUM);
    statua_structor_gleba(s, cutis, _v(0.0f, 1.52f, 0.0f), _v(0.24f,
        0.27f, 0.24f), 0.0f, I);
    statua_structor_tubus(s, vestis, _v(0.0f, 1.1f, -0.45f), 0.06f,
        _v(0.0f, 1.1f, 0.45f), 0.06f, VI, 0.0f, 1.0f, VERUM);
    si (spectat)
    {
        statua_structor_tubus(s, vestis, _v(0.1f, 1.55f, 0.0f), 0.2f,
            _v(0.42f, 1.5f, 0.0f), 0.0f, VI, 0.0f, 1.0f, VERUM);
    }
    redde _figuram_finire(c->piscina, s, FALSUM, f);
}

interior b32
_figuras_struere (
    Cursus* c)
{
    StatuaStructor* s = statua_structor_creare(c->piscina);

    statua_structor_gleba(s, statua_structor_materia(s, 255.0f, 190.0f,
        80.0f, FALSUM), _v(0.0f, 0.0f, 0.0f), _v(1.0f, 1.0f, 1.0f),
        0.35f, III);
    redde _figuram_finire(c->piscina, s, VERUM, &c->flamma)
        && _solum_struere(c) && _cistam_struere(c)
        && _dolium_struere(c, FALSUM, &c->dolium)
        && _dolium_struere(c, VERUM, &c->dolium_ardens)
        && _personam_struere(c, 56.0f, 104.0f, 176.0f, VERUM, &c->lusor)
        && _personam_struere(c, 206.0f, 176.0f, 96.0f, FALSUM,
            &c->straminea)
        && _personam_struere(c, 240.0f, 90.0f, 70.0f, FALSUM,
            &c->straminea_icta);
}


/* ==================================================
 * Quadrum
 * ================================================== */

interior vacuum
_locare (
                Cursus* c,
       constans Figura* f,
    StereometriaMatrix  m)
{
    StatuaLocata l;

    memset(&l, ZEPHYRUM, magnitudo(l));
    l.statua    = f->statua;
    l.matrices  = f->matrices;
    l.locatio   = m;
    (vacuum)statua_locatae_addere(c->pro.index, &l);
}

interior vacuum
_corpus_locare (
              Cursus* c,
     constans Figura* f,
    CorporaManubrium  corpus)
{
    CorporaSitus s = corpora_situs(c->area.mundus, corpus);

    _locare(c, f, stereometria_ex_trs(s.positio, s.versio, _v(1.0f,
        1.0f, 1.0f)));
}

interior vacuum
_personas_locare (
    Cursus* c)
{
    i32 k;

    per (k = ZEPHYRUM; k < IGNIS_AREAE_METAE; k++)
    {
        constans IgnisPersona* p = &c->area.personae[k];
        StereometriaQuaternio  q;
              constans Figura* f;

        f = k == LUSOR ? &c->lusor : &c->straminea;
        q = stereometria_quaternio_identitas();
        si (k == LUSOR)
        {
            q = stereometria_quaternio_ex_axe(_v(0.0f, 1.0f, 0.0f),
                (f32)atan2((f64)-c->area.visus_z,
                (f64)c->area.visus_x));
        }
        alioquin si (   p->ictus && (p->vita <= ZEPHYRUM
                     || c->area.gradus < p->ictus + XII))
        {
            f = &c->straminea_icta;
        }
        si (p->vita <= ZEPHYRUM)
        {
            f32 t = (f32)(c->area.gradus - p->ictus) / 18.0f;

            q = stereometria_quaternio_ex_axe(_v(0.0f, 0.0f, 1.0f),
                PI * 0.47f * (t < 1.0f ? t : 1.0f));
        }
        _locare(c, f, stereometria_ex_trs(_v(p->x, p->vita <= ZEPHYRUM
            ? 0.2f : 0.0f, p->z), q, _v(1.0f, 1.0f, 1.0f)));
    }
}

/* flamma crescit et evanescit; fumus sursum it */
interior i32
_fulgores_locare (
    Cursus* c)
{
    i32 vaporum = ZEPHYRUM;
    i32 k;
    i32 j;

    per (k = ZEPHYRUM; k < FULGORES; k++)
    {
         constans Fulgor* f = &c->fulgores[k];
                     f32  t = (f32)(c->area.gradus - f->gradus)
                         / (f32)FULGORIS_GRADUS;

        si (f->gradus == ZEPHYRUM || t >= 1.0f)
        {
            perge;
        }
        si (t < 0.3f)
        {
            f32 r = 0.5f + 1.5f * (f32)sin((f64)(PI * t / 0.3f));

            _locare(c, &c->flamma, stereometria_ex_trs(f->locus,
                stereometria_quaternio_identitas(), _v(r, r, r)));
        }
        per (j = ZEPHYRUM; j < VAPORES_FULGORIS; j++)
        {
                    f64 a   = (f64)j * 2.4;
                    f32 d   = 0.4f + 1.7f * t * (0.5f
                        + 0.05f * (f32)j);
            StatuaVapor* v  = &c->vapores[vaporum++];

            v->x       = f->locus.x + d * (f32)cos(a);
            v->y       = f->locus.y + 0.2f * (f32)(j % IV) + 2.0f * t;
            v->z       = f->locus.z + d * (f32)sin(a);
            v->radius  = 0.5f + 0.8f * t;
            v->candor  = 0.5f * (1.0f - t);
        }
    }
    redde vaporum;
}

interior vacuum
_scribere (
                Cursus* c,
                   i32  y,
    constans character* textus)
{
    chorda t = chorda_ex_literis(textus, c->piscina);

    tabula_pixelorum_pingere_chordam(c->scriptura, VII, y + I, t,
        RGB(XX, XXV, XXXV));
    tabula_pixelorum_pingere_chordam(c->scriptura, VI, y, t,
        RGB(CCL, CCL, CCXL));
}

interior StatuaOculus
_oculus (vacuum)
{
    StatuaOculus o;

    memset(&o, ZEPHYRUM, magnitudo(o));
    o.locus        = _v(0.0f, 14.5f, 14.5f);
    o.inclinatio   = 47.0f;
    o.campus       = 42.0f;
    o.prope        = 0.1f;
    o.illuminatum  = VERUM;
    o.lux          = _v(-0.55f, 1.0f, 0.35f);
    redde o;
}

interior b32
_capere (
                vacuum* ctx,
    constans character* via)
{
    Cursus* c = (Cursus*)ctx;

    redde captura_quadrum_scribere(&c->captura, c->pro.pictrix,
        c->piscina, via);
}

interior b32
_scaenam_pingere (
    Cursus* c,
       i32  latitudo,
       i32  altitudo)
{
        StatuaOculus oculus  = _oculus();
    StatuaPictrixLux lux     = statua_pictrix_lux_ordinaria();
                 i32 k;

    statua_locatae_vacare(c->pro.index);
    _locare(c, &c->solum, stereometria_identitas());
    per (k = ZEPHYRUM; k < IGNIS_AREAE_DOLIA; k++)
    {
        constans Ignis* d     = &c->area.dolia[k];
                   f32  pars  = ignis_pars(d);

        si (d->status != IGNIS_ABEST)
        {
            /* micat, celerius in fine */
            _corpus_locare(c, d->status == IGNIS_ARDET && sin((f64)(pars
                * (12.0f + 30.0f * pars))) >= 0.0 ? &c->dolium_ardens
                : &c->dolium, d->corpus);
        }
    }
    per (k = ZEPHYRUM; k < IGNIS_AREAE_CISTAE; k++)
    {
        _corpus_locare(c, &c->cista, c->area.cistae[k]);
    }
    _personas_locare(c);
    lux.umbrarum_distantia  = 30.0f;
    lux.marginum_umbra      = 0.18f;
    lux.vaporum             = _fulgores_locare(c);
    lux.vapores             = c->vapores;
    redde statua_locatae_parare(c->pro.index, c->pro.sp) == ZEPHYRUM
        && statua_locatae_scaenam_pingere(c->pro.index, c->pro.sp,
            &oculus, ZEPHYRUM, ZEPHYRUM, latitudo, altitudo, &lux,
            NIHIL);
}

interior vacuum
_pingere (
    Cursus* c)
{
    PiscinaNotatio nota = piscina_notare(c->piscina);
         character textus[C];
               i32 latitudo;
               i32 altitudo;
               i32 stant = ZEPHYRUM;
               i32 k;

    si (!pictrix_quadrum_incipere(c->pro.pictrix, RGB(CXXX, CLXX, CCX)))
    {
        redde;
    }
    pictrix_magnitudo(c->pro.pictrix, &latitudo, &altitudo);
    si (!_scaenam_pingere(c, latitudo, altitudo))
    {
        fprintf(stderr, "ignis_specimen: drawing failed\n");
        c->fractum = VERUM;
    }
    per (k = ZEPHYRUM; k < IGNIS_AREAE_STRAMINEAE; k++)
    {
        stant += c->area.personae[k].vita > ZEPHYRUM ? I : ZEPHYRUM;
    }
    tabula_pixelorum_vacare(c->scriptura, ZEPHYRUM);
    sprintf(textus, "Barrels %u   Dummies %u", IGNIS_AREAE_DOLIA
        - c->area.explosionum, stant);
    _scribere(c, V, textus);
    _scribere(c, TABULAE_ALTITUDO - XIII,
        "WASD walk  F light  E lift, throw  R again  Q quit");
    (vacuum)pictrix_tabulam_pingere(c->pro.pictrix, c->scriptura,
        VERUM);
    /* ante capturam: relectum eius in piscina manere debet */
    piscina_reficere(c->piscina, nota);
    si (captura_indicis_curare(&c->captura, &c->passus, _capere, c)
        == CAPTURA_FRACTA)
    {
        c->fractum = VERUM;
    }
    (vacuum)pictrix_praesentare(c->pro.pictrix);
}


/* ==================================================
 * Ansa
 * ================================================== */

interior vacuum
_iterum (
    Cursus* c)
{
    memset(c->fulgores, ZEPHYRUM, magnitudo(c->fulgores));
    c->fractum = !ignis_aream_incipere(&c->area) || c->fractum;
}

interior vacuum
_gradum_agere (
                    Cursus* c,
    constans IgnisVoluntas* v)
{
    i32 k;

    ignis_aream_gradi(&c->area, v);
    per (k = ZEPHYRUM; k < c->area.fulgores; k++)
    {
        Fulgor* f = &c->fulgores[c->fulgor++ % FULGORES];

        f->locus   = c->area.explosiones[k].locus;
        f->gradus  = c->area.gradus;
    }
}

/* FALSUM: exeundum */
interior b32
_eventus_curare (
    Cursus* c)
{
             Eventus e;
    ModeramenNotitia notitia;
                 b32 manet = VERUM;

    fenestra_perscrutari_eventus(c->pro.fenestra);
    dum (fenestra_obtinere_eventus(c->pro.fenestra, &e))
    {
        manet = manet && e.genus != EVENTUS_CLAUDERE;
        (vacuum)ligamina_eventum_accipere(&c->ligamina, &e);
    }
    proscaenium_moderamen_colligere(&c->pro);
    dum (proscaenium_notitiam_haurire(&c->pro, &notitia))
    {
        ligamina_notitiam_accipere(&c->ligamina, &notitia);
    }
    si (ligamina_ictum(&c->ligamina, ACTIO_ITERUM))
    {
        _iterum(c);
    }
    redde manet && !ligamina_ictum(&c->ligamina, ACTIO_EXI)
        && !fenestra_debet_claudere(c->pro.fenestra);
}

interior IgnisVoluntas
_voluntas (
    Cursus* c)
{
    ModeramenIntentum baculus = ligamina_baculus(&c->ligamina);
        IgnisVoluntas v;

    v.x = ligamina_axis(&c->ligamina, ACTIO_SINISTRORSUM,
        ACTIO_DEXTRORSUM, baculus.dextrorsum);
    v.z = ligamina_axis(&c->ligamina, ACTIO_SURSUM, ACTIO_DEORSUM,
        -baculus.sursum);
    v.accende  = ligamina_ictum(&c->ligamina, ACTIO_ACCENDE);
    v.manus    = ligamina_ictum(&c->ligamina, ACTIO_MANUS);
    redde v;
}

interior vacuum
_ansa (
               Cursus* c,
    constans Optiones* o)
{
       GradusAequi aequi;
    HorologiumLudi tempus;
               s64 ms;
               i32 quadra = ZEPHYRUM;
               i32 gradus;

    gradus_aequi_initiare(&aequi, LX, V);
    horologium_ludi_initiare(&tempus, NIHIL, IV, NIHIL);
    horologium_ludi_incipere(&tempus, ZEPHYRUM);
    dum (   _eventus_curare(c) && !c->fractum
         && (o->quadra == ZEPHYRUM || quadra < o->quadra))
    {
        IgnisVoluntas v;

        si (o->dux)
        {
            v = ignis_areae_dux(&c->area);
            _gradum_agere(c, &v);
            (vacuum)passus_fixus_promovere(&c->passus);
        }
        alioquin
        {
            si (!horologium_ludi_quadrum(&tempus, &ms))
            {
                fenestra_expectare_eventus(c->pro.fenestra,
                    (Mora)horologium_ludi_mora(&tempus));
                perge;
            }
            per (gradus = gradus_aequi_quot(&aequi, ms); gradus
                > ZEPHYRUM; gradus--)
            {
                v = _voluntas(c);
                _gradum_agere(c, &v);
            }
        }
        _pingere(c);
        quadra++;
    }
}

interior integer
_metiri (
    Cursus* c)
{
    s64 initium = fenestra_tempus_ms();
    i32 k;

    per (k = ZEPHYRUM; k < GRADUS_MENSURAE; k++)
    {
        IgnisVoluntas v = ignis_areae_dux(&c->area);

        _gradum_agere(c, &v);
    }
    initium = fenestra_tempus_ms() - initium;
    imprimere("ignis_specimen: gradus %u, explosiones %u, medium %.4f"
        " ms, sigillum %08x\n", c->area.gradus, c->area.explosionum,
        (f64)initium / (f64)GRADUS_MENSURAE,
        ignis_areae_digestum(&c->area));
    redde ZEPHYRUM;
}

interior integer
_ludere (
               Cursus* c,
    constans Optiones* o)
{
    FenestraConfiguratio configuratio;
     ProscaeniumOptiones optiones;

    si (   !passus_fixus_initiare(&c->passus, XVI)
        || (o->capturae && !passus_fixus_capturas_legere(&c->passus,
            o->capturae)))
    {
        redde _usus();
    }
    c->captura.basis = o->basis;
    memset(&configuratio, ZEPHYRUM, magnitudo(configuratio));
    memset(&optiones, ZEPHYRUM, magnitudo(optiones));
    configuratio.titulus   = "Ignis";
    configuratio.latitudo  = o->latitudo;
    configuratio.altitudo  = o->altitudo;
    configuratio.vexilla   = o->occulta ? FENESTRA_OCCULTA
        : (FENESTRA_ORDINARIA | FENESTRA_CENTRATA);
    optiones.pictrix.umbratorum_sedes  = PROSCAENII_UMBRATORES;
    optiones.pictiones                 = 1024u;
    optiones.locatae                   = CCLVI;
    si (o->occulta)
    {
        optiones.pictrix.latitudo = o->latitudo;
        optiones.pictrix.altitudo = o->altitudo;
    }
    c->scriptura = tabula_pixelorum_creare_nuda(c->piscina,
        TABULAE_LATITUDO, TABULAE_ALTITUDO);
    si (   !c->scriptura || !_figuras_struere(c)
        || !ligamina_initiare(&c->ligamina, LIGAMINA,
            (i32)(magnitudo(LIGAMINA) / magnitudo(LIGAMINA[ZEPHYRUM])),
            ACTIONES)
        || !proscaenium_fenestram_aperire(&c->pro, c->piscina,
            &configuratio)
        || !proscaenium_pictricem_aperire(&c->pro, c->piscina,
            &optiones))
    {
        fprintf(stderr, "ignis_specimen: cannot open a window with the"
            " graphics card\n");
        (vacuum)proscaenium_claudere(&c->pro);
        redde I;
    }
    si (!o->occulta)
    {
        (vacuum)proscaenium_moderamen_aperire(&c->pro, c->piscina);
        fenestra_monstrare(c->pro.fenestra);
        fenestra_focus(c->pro.fenestra);
    }
    _ansa(c, o);
    (vacuum)proscaenium_claudere(&c->pro);
    redde c->fractum ? I : ZEPHYRUM;
}

s32
principale (
      integer   argc,
    character** argv)
{
    Optiones  o;
     Piscina* piscina;
      Cursus* c;
     integer  exitus = I;

    si (provenientia_respondere((s32)argc, argv,
        &provenientia_ignis_specimen))
    {
        redde ZEPHYRUM;
    }
    si (!_optiones_legere(&o, argc, argv))
    {
        redde _usus();
    }
    piscina  = piscina_generare_dynamicum("ignis_specimen", M * M);
    c        = (Cursus*)piscina_allocare_ordinatum(piscina,
        magnitudo(*c), VIII);
    memset(c, ZEPHYRUM, magnitudo(*c));
    c->piscina = piscina;
    si (ignis_aream_creare(&c->area, piscina))
    {
        exitus = o.mensura ? _metiri(c) : _ludere(c, &o);
    }
    alioquin
    {
        fprintf(stderr,
            "ignis_specimen: the yard could not be built\n");
    }
    piscina_destruere(piscina);
    redde exitus;
}
