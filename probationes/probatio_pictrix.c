/* probatio_pictrix.c - machina graphica in fenestra: purgatio,
 * tabula superposita, mixtio, magnitudo mutata, nihil effluit.
 *
 * Machina MOLLIS (programmata) petitur: pixela eadem cum et sine
 * charta graphica. Ubi pictrix corpus non habet (creare NIHIL),
 * pactum corporis vacui solum probatur. */
#include "latina.h"
#include "piscina.h"
#include "fenestra.h"
#include "tabula_pixelorum.h"
#include "filum.h"
#include "pictrix.h"
#include "pictrix_probatio_umbratores.h"
#include "credo.h"
#include <stdio.h>
#include <string.h>

#define SORDES_OCTETUS  0xBE
#define SORDES_MENSURA  ((memoriae_index)8388608)
#define FENESTRA_LATA   320u
#define FENESTRA_ALTA   200u
#define COLOR_FUNDI     RGBA(10u, 20u, 30u, 255u)
#define CAPACITAS       (3840u * 2160u)

nomen structura {
    Fenestra* fenestra;
     Pictrix* pictrix;
         i32* quadrum;      /* relectum */
         i32  latitudo;
         i32  altitudo;
} Scaena;

interior Fenestra*
_fenestram (
    CredoContextus* c,
               i32  latitudo,
               i32  altitudo)
{
    FenestraConfiguratio configuratio;

    memset(&configuratio, ZEPHYRUM, magnitudo(configuratio));
    configuratio.titulus   = "probatio_pictrix";
    configuratio.x         = C;
    configuratio.y         = C;
    configuratio.latitudo  = latitudo;
    configuratio.altitudo  = altitudo;
    configuratio.vexilla   = FENESTRA_RETRO;
    redde fenestra_creare(c->piscina, &configuratio);
}

/* piscina memoriam non purgat: ruinae priorum hic simulantur, ut
 * tabula quam pictrix purgare oblita est in OMNI cursu cadat (olim
 * in Windows semel ex multis: textura per indicem alienum soluta) */
interior vacuum
_piscinam_foedare (
    Piscina* piscina)
{
    PiscinaNotatio nota    = piscina_notare(piscina);
    memoriae_index residua =
        piscina_reliqua_antequam_cresca_alvei(piscina);
            vacuum* sordes;

    si (residua > ZEPHYRUM)
    {
        sordes = piscina_allocare_ordinatum(piscina, residua, I);
        memset(sordes, SORDES_OCTETUS, residua);
    }
    sordes = piscina_allocare_ordinatum(piscina, SORDES_MENSURA, I);
    memset(sordes, SORDES_OCTETUS, SORDES_MENSURA);
    piscina_reficere(piscina, nota);
}

/* FALSUM = pictrix hic corpus non habet */
interior b32
_scaenam_cum (
        CredoContextus* c,
                Scaena* s,
    constans character* sedes)
{
    PictrixOptiones optiones;

    memset(s, ZEPHYRUM, magnitudo(*s));
    memset(&optiones, ZEPHYRUM, magnitudo(optiones));
    optiones.mollis            = VERUM;
    optiones.vigil             = VERUM;
    optiones.sine_mora         = VERUM;
    optiones.umbratorum_sedes  = sedes;
    _piscinam_foedare(c->piscina);
    s->fenestra = _fenestram(c, FENESTRA_LATA, FENESTRA_ALTA);
    si (!s->fenestra)
    {
        redde FALSUM;
    }
    s->pictrix = pictrix_creare(c->piscina, s->fenestra, &optiones);
    si (!s->pictrix)
    {
        fenestra_destruere(s->fenestra);
        s->fenestra = NIHIL;
        redde FALSUM;
    }
    s->quadrum = (i32*)piscina_allocare_ordinatum(c->piscina,
        (memoriae_index)CAPACITAS * magnitudo(i32), VIII);
    redde s->quadrum ? VERUM : FALSUM;
}

interior b32
_scaenam (
    CredoContextus* c,
            Scaena* s)
{
    redde _scaenam_cum(c, s, NIHIL);
}

/* scaena creari non potuit: in Windows et macOS culpa (corpus ibi
 * est: Direct3D, Metal), alibi pactum corporis vacui (sectio sine
 * assertione VACUA et fracta numeratur) */
interior vacuum
_sine_corpore (
    CredoContextus* c)
{
    (vacuum)c;
    CREDO_GRADUS("pictrix hic corpus non habet");
#if defined(_WIN32) || defined(__APPLE__)
    CREDO_CULPA("pictrix in Windows et macOS creari debet");
#else
    CREDO_NIHIL(pictrix_creare(c->piscina, NIHIL, NIHIL));
#endif
}

interior vacuum
_scaenam_claudere (
    Scaena* s)
{
    character textus[CCLVI];

    si (pictrix_monitum_legere(s->pictrix, ZEPHYRUM, textus,
        (i32)magnitudo(textus)) > ZEPHYRUM)
    {
        imprimere("monitum vigilis: %s\n", textus);
    }
    CREDO_AEQUALIS_I32(pictrix_monita(s->pictrix), ZEPHYRUM);
    CREDO_AEQUALIS_I32(pictrix_destruere(s->pictrix), ZEPHYRUM);
    fenestra_destruere(s->fenestra);
}

interior b32
_relegere (
    Scaena* s)
{
    redde pictrix_quadrum_legere(s->pictrix, s->quadrum, CAPACITAS,
        &s->latitudo, &s->altitudo);
}

interior i32
_pixelum (
    constans Scaena* s,
                i32  x,
                i32  y)
{
    redde s->quadrum[y * s->latitudo + x];
}

/* numerus pixelorum quadri qui a colore differunt */
interior i32
_alieni (
    constans Scaena* s,
                i32  color)
{
    i32 k;
    i32 numerus = ZEPHYRUM;

    per (k = ZEPHYRUM; k < s->latitudo * s->altitudo; k++)
    {
        si (s->quadrum[k] != color)
        {
            numerus++;
        }
    }
    redde numerus;
}

interior TabulaPixelorum
_tabulam (
    CredoContextus* c,
               i32  latitudo,
               i32  altitudo)
{
    TabulaPixelorum t;

    memset(&t, ZEPHYRUM, magnitudo(t));
    t.latitudo   = latitudo;
    t.altitudo   = altitudo;
    t.capacitas  = latitudo * altitudo;
    t.scala      = 1.0f;
    t.pixela     = (i32*)piscina_allocare_ordinatum(c->piscina,
        (memoriae_index)t.capacitas * magnitudo(i32), VIII);
    redde t;
}

/* color pixeli (x, y): omnes inter se differunt */
interior i32
_signum (
    i32 x,
    i32 y)
{
    redde RGBA(x & 0xFFu, y & 0xFFu, (x * 7u + y * 13u) & 0xFFu,
        255u);
}

interior s32
_differentia (
    i32 primus,
    i32 secundus,
    i32 motus)
{
    s32 d = (s32)((primus >> motus) & 0xFFu)
          - (s32)((secundus >> motus) & 0xFFu);

    redde d < 0 ? -d : d;
}

interior vacuum
_sectio_vacua (
    CredoContextus* c)
{
    i32 latitudo = 7u;
    i32 altitudo = 7u;

    CREDO_GRADUS("sine pictrice omnia quiete negant");
    CREDO_NIHIL(pictrix_creare(NIHIL, NIHIL, NIHIL));
    CREDO_NIHIL(pictrix_creare(c->piscina, NIHIL, NIHIL));
    CREDO_AEQUALIS_I32(pictrix_destruere(NIHIL), ZEPHYRUM);
    CREDO_FALSUM(pictrix_vigilat(NIHIL));
    CREDO_AEQUALIS_I32(pictrix_monita(NIHIL), ZEPHYRUM);
    CREDO_FALSUM(pictrix_quadrum_incipere(NIHIL, COLOR_FUNDI));
    CREDO_FALSUM(pictrix_tabulam_pingere(NIHIL, NIHIL, FALSUM));
    CREDO_FALSUM(pictrix_praesentare(NIHIL));
    CREDO_FALSUM(pictrix_quadrum_legere(NIHIL, NIHIL, ZEPHYRUM,
        &latitudo, &altitudo));
    pictrix_magnitudo(NIHIL, &latitudo, &altitudo);
    CREDO_AEQUALIS_I32(latitudo, ZEPHYRUM);
    CREDO_AEQUALIS_I32(altitudo, ZEPHYRUM);
}

interior vacuum
_sectio_purgatio (
    CredoContextus* c)
{
    Scaena s;
       i32 latitudo;
       i32 altitudo;

    si (!_scaenam(c, &s))
    {
        _sine_corpore(c);
        redde;
    }
    CREDO_GRADUS(pictrix_vigilat(s.pictrix)
        ? "vigil systematis adest" : "vigil systematis DEEST");
    CREDO_GRADUS("quadrum colore purgatur et relegitur");
    CREDO_VERUM(pictrix_quadrum_incipere(s.pictrix, COLOR_FUNDI));
    pictrix_magnitudo(s.pictrix, &latitudo, &altitudo);
    CREDO_MAIOR_AUT_AEQUALIS_I32(latitudo, FENESTRA_LATA);
    CREDO_MAIOR_AUT_AEQUALIS_I32(altitudo, FENESTRA_ALTA);
    CREDO_NECESSE(_relegere(&s));
    CREDO_AEQUALIS_I32(s.latitudo, latitudo);
    CREDO_AEQUALIS_I32(s.altitudo, altitudo);
    CREDO_AEQUALIS_I32(_alieni(&s, COLOR_FUNDI), ZEPHYRUM);
    CREDO_VERUM(pictrix_praesentare(s.pictrix));

    CREDO_GRADUS("quadrum sequens colorem novum accipit");
    CREDO_VERUM(pictrix_quadrum_incipere(s.pictrix,
        RGBA(200u, 100u, 50u, 255u)));
    CREDO_NECESSE(_relegere(&s));
    CREDO_AEQUALIS_I32(_alieni(&s, RGBA(200u, 100u, 50u, 255u)),
        ZEPHYRUM);
    CREDO_VERUM(pictrix_praesentare(s.pictrix));

    CREDO_GRADUS("capacitas parva relectionem negat");
    CREDO_VERUM(pictrix_quadrum_incipere(s.pictrix, COLOR_FUNDI));
    CREDO_FALSUM(pictrix_quadrum_legere(s.pictrix, s.quadrum,
        latitudo * altitudo - I, &s.latitudo, &s.altitudo));
    _scaenam_claudere(&s);
}

interior vacuum
_sectio_tabula (
    CredoContextus* c)
{
             Scaena s;
    TabulaPixelorum t;
                i32 scala;
                i32 x;
                i32 y;
                i32 errores = ZEPHYRUM;

    si (!_scaenam(c, &s))
    {
        _sine_corpore(c);
        redde;
    }
    t = _tabulam(c, FENESTRA_LATA, FENESTRA_ALTA);
    CREDO_NECESSE_NON_NIHIL(t.pixela);
    per (y = ZEPHYRUM; y < t.altitudo; y++)
    {
        per (x = ZEPHYRUM; x < t.latitudo; x++)
        {
            t.pixela[y * t.latitudo + x] = _signum(x, y);
        }
    }

    CREDO_GRADUS("tabula opaca octetus pro octeto, multiplo integro");
    CREDO_VERUM(pictrix_quadrum_incipere(s.pictrix, COLOR_FUNDI));
    CREDO_VERUM(pictrix_tabulam_pingere(s.pictrix, &t, FALSUM));
    CREDO_NECESSE(_relegere(&s));
    scala = s.latitudo / t.latitudo;
    CREDO_MAIOR_AUT_AEQUALIS_I32(scala, I);
    CREDO_AEQUALIS_I32(s.latitudo, t.latitudo * scala);
    CREDO_AEQUALIS_I32(s.altitudo, t.altitudo * scala);
    per (y = ZEPHYRUM; y < s.altitudo; y++)
    {
        per (x = ZEPHYRUM; x < s.latitudo; x++)
        {
            si (_pixelum(&s, x, y) != _signum(x / scala, y / scala))
            {
                errores++;
            }
        }
    }
    CREDO_AEQUALIS_I32(errores, ZEPHYRUM);
    CREDO_VERUM(pictrix_praesentare(s.pictrix));

    CREDO_GRADUS("tabula alterius magnitudinis texturam renovat");
    t = _tabulam(c, FENESTRA_LATA / II, FENESTRA_ALTA / II);
    CREDO_NECESSE_NON_NIHIL(t.pixela);
    per (x = ZEPHYRUM; x < t.capacitas; x++)
    {
        t.pixela[x] = RGBA(1u, 2u, 3u, 255u);
    }
    t.pixela[t.capacitas - I] = RGBA(250u, 251u, 252u, 255u);
    CREDO_VERUM(pictrix_quadrum_incipere(s.pictrix, COLOR_FUNDI));
    CREDO_VERUM(pictrix_tabulam_pingere(s.pictrix, &t, FALSUM));
    CREDO_NECESSE(_relegere(&s));
    CREDO_AEQUALIS_I32(_pixelum(&s, ZEPHYRUM, ZEPHYRUM),
        RGBA(1u, 2u, 3u, 255u));
    CREDO_AEQUALIS_I32(_pixelum(&s, s.latitudo - I, s.altitudo - I),
        RGBA(250u, 251u, 252u, 255u));

    CREDO_GRADUS("tabula vacua negatur");
    t.pixela = NIHIL;
    CREDO_FALSUM(pictrix_tabulam_pingere(s.pictrix, &t, FALSUM));
    _scaenam_claudere(&s);
}

interior vacuum
_sectio_mixtio (
    CredoContextus* c)
{
             Scaena s;
    TabulaPixelorum t;
                i32 scala;
                i32 medium;
                i32 k;

    si (!_scaenam(c, &s))
    {
        _sine_corpore(c);
        redde;
    }
    t = _tabulam(c, FENESTRA_LATA, FENESTRA_ALTA);
    CREDO_NECESSE_NON_NIHIL(t.pixela);
    per (k = ZEPHYRUM; k < t.capacitas; k++)
    {
        t.pixela[k] = RGBA(255u, 255u, 255u, 0u);   /* perlucidum */
    }
    t.pixela[1] = RGBA(200u, 0u, 0u, 255u);         /* opacum */
    t.pixela[2] = RGBA(210u, 220u, 230u, 128u);     /* dimidium */

    CREDO_GRADUS("alpha nullum fundum ostendit, plenum tegit");
    CREDO_VERUM(pictrix_quadrum_incipere(s.pictrix, COLOR_FUNDI));
    CREDO_VERUM(pictrix_tabulam_pingere(s.pictrix, &t, VERUM));
    CREDO_NECESSE(_relegere(&s));
    scala = s.latitudo / t.latitudo;
    CREDO_AEQUALIS_I32(_pixelum(&s, ZEPHYRUM, ZEPHYRUM), COLOR_FUNDI);
    CREDO_AEQUALIS_I32(_pixelum(&s, scala, ZEPHYRUM) & 0xFFFFFFu,
        RGBA(200u, 0u, 0u, 0u));
    CREDO_AEQUALIS_I32(_alieni(&s, COLOR_FUNDI), II * scala * scala);

    CREDO_GRADUS("alpha dimidium miscet");
    medium = _pixelum(&s, II * scala, ZEPHYRUM);
    /* 210 * 128/255 + 10 * 127/255 = 110.4; 220 -> 120.4;
     * 230 -> 130.4 */
    CREDO_MINOR_AUT_AEQUALIS_S32(
        _differentia(medium, RGBA(110u, 0u, 0u, 0u), ZEPHYRUM), II);
    CREDO_MINOR_AUT_AEQUALIS_S32(
        _differentia(medium, RGBA(0u, 120u, 0u, 0u), VIII), II);
    CREDO_MINOR_AUT_AEQUALIS_S32(
        _differentia(medium, RGBA(0u, 0u, 130u, 0u), XVI), II);

    CREDO_GRADUS("sine mixtione eadem tabula fundum tegit");
    CREDO_VERUM(pictrix_quadrum_incipere(s.pictrix, COLOR_FUNDI));
    CREDO_VERUM(pictrix_tabulam_pingere(s.pictrix, &t, FALSUM));
    CREDO_NECESSE(_relegere(&s));
    CREDO_AEQUALIS_I32(_pixelum(&s, ZEPHYRUM, ZEPHYRUM),
        RGBA(255u, 255u, 255u, 0u));
    CREDO_VERUM(pictrix_praesentare(s.pictrix));

    /* machina mandata post exsequitur (Metal): tabula secunda
     * texturam primae mutare non debet antequam prima picta est.
     * Relectio in fine tantum, ne mandata interim mittantur */
    CREDO_GRADUS("duae tabulae uno quadro: prior picturam suam"
        " servat");
    per (k = ZEPHYRUM; k < t.capacitas; k++)
    {
        t.pixela[k] = RGBA(200u, 0u, 0u, 255u);
    }
    CREDO_VERUM(pictrix_quadrum_incipere(s.pictrix, COLOR_FUNDI));
    CREDO_VERUM(pictrix_tabulam_pingere(s.pictrix, &t, FALSUM));
    per (k = ZEPHYRUM; k < t.capacitas; k++)
    {
        t.pixela[k] = RGBA(255u, 255u, 255u, 0u);
    }
    t.pixela[1] = RGBA(0u, 0u, 200u, 255u);
    CREDO_VERUM(pictrix_tabulam_pingere(s.pictrix, &t, VERUM));
    CREDO_NECESSE(_relegere(&s));
    CREDO_AEQUALIS_I32(_pixelum(&s, ZEPHYRUM, ZEPHYRUM),
        RGBA(200u, 0u, 0u, 255u));
    CREDO_AEQUALIS_I32(_pixelum(&s, scala, ZEPHYRUM) & 0xFFFFFFu,
        RGBA(0u, 0u, 200u, 0u));
    _scaenam_claudere(&s);
}

interior vacuum
_sectio_magnitudo (
    CredoContextus* c)
{
    Scaena s;
       i32 prior_lata;
       i32 prior_alta;
       i32 latitudo;
       i32 altitudo;

    si (!_scaenam(c, &s))
    {
        _sine_corpore(c);
        redde;
    }
    CREDO_GRADUS("fenestra mutata: meta quadro sequenti sequitur");
    CREDO_VERUM(pictrix_quadrum_incipere(s.pictrix, COLOR_FUNDI));
    pictrix_magnitudo(s.pictrix, &prior_lata, &prior_alta);
    CREDO_VERUM(pictrix_praesentare(s.pictrix));
    fenestra_ponere_magnitudinem(s.fenestra, FENESTRA_LATA * II,
        FENESTRA_ALTA + L);
    fenestra_perscrutari_eventus(s.fenestra);
    pictrix_magnitudo(s.pictrix, &latitudo, &altitudo);
    CREDO_AEQUALIS_I32(latitudo, prior_lata);
    CREDO_VERUM(pictrix_quadrum_incipere(s.pictrix,
        RGBA(1u, 2u, 3u, 255u)));
    pictrix_magnitudo(s.pictrix, &latitudo, &altitudo);
    CREDO_AEQUALIS_I32(latitudo, prior_lata * II);
    CREDO_MAIOR_I32(altitudo, prior_alta);
    CREDO_NECESSE(_relegere(&s));
    CREDO_AEQUALIS_I32(s.latitudo, latitudo);
    CREDO_AEQUALIS_I32(s.altitudo, altitudo);
    CREDO_AEQUALIS_I32(_alieni(&s, RGBA(1u, 2u, 3u, 255u)), ZEPHYRUM);
    CREDO_VERUM(pictrix_praesentare(s.pictrix));
    _scaenam_claudere(&s);
}

interior vacuum
_sectio_cyclus (
    CredoContextus* c)
{
    Scaena s;
       i32 k;

    CREDO_GRADUS("creare et destruere quinquies: nihil effluit");
    per (k = ZEPHYRUM; k < V; k++)
    {
        si (!_scaenam(c, &s))
        {
            _sine_corpore(c);
            redde;
        }
        CREDO_VERUM(pictrix_quadrum_incipere(s.pictrix, COLOR_FUNDI));
        CREDO_VERUM(pictrix_praesentare(s.pictrix));
        _scaenam_claudere(&s);
    }
}


/* ==================================================
 * Gradus II: res, apparatus, pictiones
 * ================================================== */

#define ALBUS    RGBA(255u, 255u, 255u, 255u)
#define RUBER    RGBA(200u, 0u, 0u, 255u)
#define VIRIDIS  RGBA(0u, 180u, 0u, 255u)
#define CAERULUS RGBA(0u, 0u, 220u, 255u)

nomen structura {
    f32 x;
    f32 y;
    f32 z;
    i32 color;
    f32 u;
    f32 v;
} Vertex;

/* umbratores probationis ex lingua umbratorum generati
 * (directorium probationes/fixa/pictrix): idem in Direct3D et
 * in Metal */
nomen UmbratorBasisPropria Propria;

/* pixelum loci nominalis (fenestra CCCXX x CC): schirmus scalatus
 * fenestram maiorem facit, ergo locus ad quadrum verum aptatur */
interior i32
_locus (
    constans Scaena* s,
                i32  x,
                i32  y)
{
    redde _pixelum(s, x * s->latitudo / FENESTRA_LATA,
        y * s->altitudo / FENESTRA_ALTA);
}

interior vacuum
_describere (
    PictrixApparatusDescriptio* d,
            constans character* titulus,
                           i32  mixtio,
                           i32  profunditas,
                           i32  facies)
{
    memset(d, ZEPHYRUM, magnitudo(*d));
    d->titulus              = titulus;
    d->fons_hlsl            = UMBRATOR_BASIS_HLSL;
    d->fons_metal           = UMBRATOR_BASIS_METAL;
    d->attributa[0].forma   = PICTRIX_FORMA_F32_III;
    d->attributa[0].offset  = ZEPHYRUM;
    d->attributa[1].forma   = PICTRIX_FORMA_I8_IV_NORMA;
    d->attributa[1].offset  = XII;
    d->attributa[2].forma   = PICTRIX_FORMA_F32_II;
    d->attributa[2].offset  = XVI;
    d->attributorum         = III;
    d->gressus              = (i32)magnitudo(Vertex);
    d->mixtio               = mixtio;
    d->profunditas          = profunditas;
    d->facies               = facies;
}

interior PictrixApparatus
_apparatum (
                Scaena* s,
    constans character* titulus,
                   i32  mixtio,
                   i32  profunditas,
                   i32  facies)
{
    PictrixApparatusDescriptio d;

    _describere(&d, titulus, mixtio, profunditas, facies);
    redde pictrix_apparatum_creare(s->pictrix, &d);
}

/* praevius: profunditas sola; aliter pictor qui eam sequitur */
interior PictrixApparatus
_apparatum_praevium (
                Scaena* s,
    constans character* titulus,
                   b32  praevius)
{
    PictrixApparatusDescriptio d;

    _describere(&d, titulus, PICTRIX_MIXTIO_NULLA,
        praevius ? PICTRIX_PROFUNDITAS_PROBAT_SCRIBIT
            : PICTRIX_PROFUNDITAS_PROBAT_AEQUAM,
        PICTRIX_FACIES_AMBAE);
    d.sola_profunditas = praevius;
    redde pictrix_apparatum_creare(s->pictrix, &d);
}

/* rectangulum in spatio machinae (y sursum), contra horas; u, v a
 * summo sinistro */
interior vacuum
_rectangulum (
    Vertex* v,
       f32  sinister,
       f32  imus_margo,
       f32  dexter,
       f32  summus,
       f32  z,
       i32  color)
{
    hic_manens constans i32 ANGULI[VI][II] = {
        { 0, 0 }, { 1, 0 }, { 1, 1 }, { 0, 0 }, { 1, 1 }, { 0, 1 }
    };
    i32 k;

    per (k = ZEPHYRUM; k < VI; k++)
    {
        v[k].x      = ANGULI[k][0] ? dexter : sinister;
        v[k].y      = ANGULI[k][1] ? summus : imus_margo;
        v[k].z      = z;
        v[k].color  = color;
        v[k].u      = ANGULI[k][0] ? 1.0f : 0.0f;
        v[k].v      = ANGULI[k][1] ? 0.0f : 1.0f;
    }
}

interior PictrixPictio
_pictio (
    PictrixApparatus  apparatus,
        PictrixCopia  vertices,
                 i32  primus,
                 i32  numerus,
    constans Propria* propria)
{
    PictrixPictio p;

    memset(&p, ZEPHYRUM, magnitudo(p));
    p.apparatus        = apparatus;
    p.vertices         = vertices;
    p.primus           = primus;
    p.numerus          = numerus;
    p.propria          = propria;
    p.propria_mensura  = (i32)magnitudo(Propria);
    redde p;
}

interior Propria
_propria (vacuum)
{
    Propria p;

    memset(&p, ZEPHYRUM, magnitudo(p));
    p.tinctura[0] = p.tinctura[1] = 1.0f;
    p.tinctura[2] = p.tinctura[3] = 1.0f;
    redde p;
}

interior vacuum
_sectio_res (
    CredoContextus* c)
{
              Scaena s;
              Vertex vertices[VI];
        PictrixCopia copia;
        PictrixCopia vacua;
      PictrixTextura textura;
    PictrixApparatus apparatus;
           character textus[LXIV];
                 i32 pixela[IV];

    si (!_scaenam(c, &s))
    {
        _sine_corpore(c);
        redde;
    }
    memset(pixela, 0xFF, magnitudo(pixela));
    _rectangulum(vertices, -1.0f, -1.0f, 1.0f, 1.0f, 0.5f, ALBUS);

    CREDO_GRADUS("res creatae vivunt et nominantur");
    CREDO_AEQUALIS_I32(pictrix_res_vivae(s.pictrix), ZEPHYRUM);
    copia = pictrix_copiam_creare(s.pictrix, "vertices probae",
        PICTRIX_COPIA_VERTICUM, vertices, (i32)magnitudo(vertices),
        FALSUM);
    textura = pictrix_texturam_creare(s.pictrix, "textura probae",
        II, II, PICTRIX_TEXTURA_RGBA8, FALSUM, pixela);
    apparatus = _apparatum(&s, "apparatus probae",
        PICTRIX_MIXTIO_NULLA, PICTRIX_PROFUNDITAS_NULLA,
        PICTRIX_FACIES_AMBAE);
    CREDO_INAEQUALITAS_I32(copia.ansa, ZEPHYRUM);
    CREDO_INAEQUALITAS_I32(textura.ansa, ZEPHYRUM);
    CREDO_INAEQUALITAS_I32(apparatus.ansa, ZEPHYRUM);
    CREDO_AEQUALIS_I32(pictrix_res_vivae(s.pictrix), III);
    CREDO_MAIOR_I32(pictrix_rem_vivam_legere(s.pictrix, ZEPHYRUM,
        textus, (i32)magnitudo(textus)), ZEPHYRUM);
    CREDO_LITERAE_AEQUALES(textus, "copia: vertices probae");
    (vacuum)pictrix_rem_vivam_legere(s.pictrix, I, textus,
        (i32)magnitudo(textus));
    CREDO_LITERAE_AEQUALES(textus, "textura: textura probae");
    (vacuum)pictrix_rem_vivam_legere(s.pictrix, II, textus,
        (i32)magnitudo(textus));
    CREDO_LITERAE_AEQUALES(textus, "apparatus: apparatus probae");
    CREDO_AEQUALIS_I32(pictrix_rem_vivam_legere(s.pictrix, III, textus,
        (i32)magnitudo(textus)), ZEPHYRUM);
    CREDO_AEQUALIS_I32(pictrix_errores(s.pictrix), ZEPHYRUM);
    CREDO_LITERAE_AEQUALES(pictrix_error_ultimus(s.pictrix), "");

    CREDO_GRADUS("res prava negatur et error numeratur");
    vacua = pictrix_copiam_creare(s.pictrix, "nulla",
        PICTRIX_COPIA_VERTICUM, NIHIL, XVI, FALSUM);
    CREDO_AEQUALIS_I32(vacua.ansa, ZEPHYRUM);
    vacua = pictrix_copiam_creare(s.pictrix, "truncus impar",
        PICTRIX_COPIA_PARAMETRORUM, vertices, XX, FALSUM);
    CREDO_AEQUALIS_I32(vacua.ansa, ZEPHYRUM);
    CREDO_AEQUALIS_I32(pictrix_texturam_creare(s.pictrix, "nulla",
        ZEPHYRUM, II, PICTRIX_TEXTURA_RGBA8, FALSUM, pixela).ansa,
        ZEPHYRUM);
    CREDO_AEQUALIS_I32(pictrix_errores(s.pictrix), III);
    CREDO_AEQUALIS_I32(pictrix_res_vivae(s.pictrix), III);

    CREDO_GRADUS("copia fixa non renovatur; mutabilis intra mensuram");
    CREDO_FALSUM(pictrix_copiam_renovare(s.pictrix, copia, vertices,
        (i32)magnitudo(vertices)));
    vacua = pictrix_copiam_creare(s.pictrix, "mutabilis",
        PICTRIX_COPIA_VERTICUM, NIHIL, (i32)magnitudo(vertices),
        VERUM);
    CREDO_INAEQUALITAS_I32(vacua.ansa, ZEPHYRUM);
    CREDO_VERUM(pictrix_copiam_renovare(s.pictrix, vacua, vertices,
        (i32)magnitudo(vertices)));
    CREDO_FALSUM(pictrix_copiam_renovare(s.pictrix, vacua, vertices,
        (i32)magnitudo(vertices) + I));
    pictrix_copiam_solvere(s.pictrix, vacua);
    CREDO_AEQUALIS_I32(pictrix_errores(s.pictrix), V);

    CREDO_GRADUS("res soluta: ansa vetus negatur, non bis solvitur");
    pictrix_copiam_solvere(s.pictrix, copia);
    pictrix_texturam_solvere(s.pictrix, textura);
    pictrix_apparatum_solvere(s.pictrix, apparatus);
    CREDO_AEQUALIS_I32(pictrix_res_vivae(s.pictrix), ZEPHYRUM);
    CREDO_AEQUALIS_I32(pictrix_errores(s.pictrix), V);
    pictrix_copiam_solvere(s.pictrix, copia);
    pictrix_texturam_solvere(s.pictrix, textura);
    pictrix_apparatum_solvere(s.pictrix, apparatus);
    CREDO_AEQUALIS_I32(pictrix_errores(s.pictrix), VIII);
    CREDO_FALSUM(pictrix_copiam_renovare(s.pictrix, vacua, vertices,
        (i32)magnitudo(vertices)));
    _scaenam_claudere(&s);
}

interior vacuum
_sectio_relictae (
    CredoContextus* c)
{
            Scaena s;
            Vertex vertices[VI];
    PictrixTextura textura;
               i32 pixela[IV];

    si (!_scaenam(c, &s))
    {
        _sine_corpore(c);
        redde;
    }
    memset(pixela, 0xFF, magnitudo(pixela));
    _rectangulum(vertices, -1.0f, -1.0f, 1.0f, 1.0f, 0.5f, ALBUS);

    CREDO_GRADUS("res relictae in fine numerantur et solvuntur");
    (vacuum)pictrix_copiam_creare(s.pictrix, "relicta",
        PICTRIX_COPIA_VERTICUM, vertices, (i32)magnitudo(vertices),
        FALSUM);
    textura = pictrix_texturam_creare(s.pictrix, "soluta", II, II,
        PICTRIX_TEXTURA_RGBA8, VERUM, pixela);
    (vacuum)pictrix_texturam_creare(s.pictrix, "relicta", II, II,
        PICTRIX_TEXTURA_RGBA8_SRGB, FALSUM, pixela);
    (vacuum)_apparatum(&s, "relictus", PICTRIX_MIXTIO_ALPHA,
        PICTRIX_PROFUNDITAS_PROBAT, PICTRIX_FACIES_ANTERIOR);
    pictrix_texturam_solvere(s.pictrix, textura);
    CREDO_AEQUALIS_I32(pictrix_res_vivae(s.pictrix), III);
    CREDO_AEQUALIS_I32(pictrix_monita(s.pictrix), ZEPHYRUM);
    CREDO_AEQUALIS_I32(pictrix_destruere(s.pictrix), III);
    fenestra_destruere(s.fenestra);
}

interior vacuum
_sectio_pictio (
    CredoContextus* c)
{
              Scaena s;
              Vertex vertices[XII];
             Propria propria  = _propria();
             Propria mota     = _propria();
        PictrixCopia copia;
    PictrixApparatus apparatus;
       PictrixPictio pictiones[II];

    si (!_scaenam(c, &s))
    {
        _sine_corpore(c);
        redde;
    }
    /* dimidium sinistrum rubrum; quadrans dexter superior viridis */
    _rectangulum(vertices, -1.0f, -1.0f, 0.0f, 1.0f, 0.5f, RUBER);
    _rectangulum(vertices + VI, 0.0f, 0.0f, 1.0f, 1.0f, 0.5f,
        VIRIDIS);
    copia = pictrix_copiam_creare(s.pictrix, "rectangula",
        PICTRIX_COPIA_VERTICUM, vertices, (i32)magnitudo(vertices),
        FALSUM);
    apparatus = _apparatum(&s, "planus", PICTRIX_MIXTIO_NULLA,
        PICTRIX_PROFUNDITAS_NULLA, PICTRIX_FACIES_ANTERIOR);
    CREDO_NECESSE(copia.ansa != ZEPHYRUM && apparatus.ansa != ZEPHYRUM);

    CREDO_GRADUS("rectangula in locis suis, colore exacto");
    pictiones[0] = _pictio(apparatus, copia, ZEPHYRUM, VI, &propria);
    pictiones[1] = _pictio(apparatus, copia, VI, VI, &propria);
    CREDO_VERUM(pictrix_quadrum_incipere(s.pictrix, COLOR_FUNDI));
    CREDO_AEQUALIS_I32(pictrix_pingere(s.pictrix, pictiones, II), II);
    CREDO_NECESSE(_relegere(&s));
    CREDO_AEQUALIS_I32(_locus(&s, ZEPHYRUM, ZEPHYRUM), RUBER);
    CREDO_AEQUALIS_I32(_locus(&s, 159u, 199u), RUBER);
    CREDO_AEQUALIS_I32(_locus(&s, 160u, ZEPHYRUM), VIRIDIS);
    CREDO_AEQUALIS_I32(_locus(&s, 319u, 99u), VIRIDIS);
    CREDO_AEQUALIS_I32(_locus(&s, 160u, 100u), COLOR_FUNDI);
    CREDO_AEQUALIS_I32(_locus(&s, 319u, 199u), COLOR_FUNDI);
    CREDO_VERUM(pictrix_praesentare(s.pictrix));

    CREDO_GRADUS("propria pictionis: quaeque suum motum et colorem");
    mota.motus[0]     = 1.0f;      /* dimidium sinistrum dextrorsum */
    mota.tinctura[0]  = 0.0f;      /* rubrum exstinctum */
    pictiones[0]      = _pictio(apparatus, copia, ZEPHYRUM, VI, &mota);
    pictiones[1]      = _pictio(apparatus, copia, VI, VI, &propria);
    CREDO_VERUM(pictrix_quadrum_incipere(s.pictrix, COLOR_FUNDI));
    CREDO_AEQUALIS_I32(pictrix_pingere(s.pictrix, pictiones, II), II);
    CREDO_NECESSE(_relegere(&s));
    CREDO_AEQUALIS_I32(_locus(&s, X, X), COLOR_FUNDI);
    CREDO_AEQUALIS_I32(_locus(&s, 300u, 150u),
        RGBA(0u, 0u, 0u, 255u));
    CREDO_AEQUALIS_I32(_locus(&s, 300u, L), VIRIDIS);
    CREDO_VERUM(pictrix_praesentare(s.pictrix));

    CREDO_GRADUS("facies anterior: tergum (ordo horarius) exciditur");
    {
        Vertex tergum = vertices[I];

        vertices[I]   = vertices[II];
        vertices[II]  = tergum;
        tergum        = vertices[IV];
        vertices[IV]  = vertices[V];
        vertices[V]   = tergum;
    }
    pictrix_copiam_solvere(s.pictrix, copia);
    copia = pictrix_copiam_creare(s.pictrix, "rectangula versa",
        PICTRIX_COPIA_VERTICUM, vertices, (i32)magnitudo(vertices),
        FALSUM);
    pictiones[0] = _pictio(apparatus, copia, ZEPHYRUM, VI, &propria);
    pictiones[1] = _pictio(apparatus, copia, VI, VI, &propria);
    CREDO_VERUM(pictrix_quadrum_incipere(s.pictrix, COLOR_FUNDI));
    CREDO_AEQUALIS_I32(pictrix_pingere(s.pictrix, pictiones, II), II);
    CREDO_NECESSE(_relegere(&s));
    CREDO_AEQUALIS_I32(_locus(&s, X, X), COLOR_FUNDI);
    CREDO_AEQUALIS_I32(_locus(&s, 300u, L), VIRIDIS);
    CREDO_VERUM(pictrix_praesentare(s.pictrix));

    CREDO_GRADUS("facies posterior: frons exciditur, tergum manet");
    pictrix_apparatum_solvere(s.pictrix, apparatus);
    apparatus = _apparatum(&s, "versus", PICTRIX_MIXTIO_NULLA,
        PICTRIX_PROFUNDITAS_NULLA, PICTRIX_FACIES_POSTERIOR);
    pictiones[0] = _pictio(apparatus, copia, ZEPHYRUM, VI, &propria);
    pictiones[1] = _pictio(apparatus, copia, VI, VI, &propria);
    CREDO_VERUM(pictrix_quadrum_incipere(s.pictrix, COLOR_FUNDI));
    CREDO_AEQUALIS_I32(pictrix_pingere(s.pictrix, pictiones, II), II);
    CREDO_NECESSE(_relegere(&s));
    CREDO_AEQUALIS_I32(_locus(&s, X, X), RUBER);
    CREDO_AEQUALIS_I32(_locus(&s, 300u, L), COLOR_FUNDI);
    CREDO_VERUM(pictrix_praesentare(s.pictrix));

    pictrix_copiam_solvere(s.pictrix, copia);
    pictrix_apparatum_solvere(s.pictrix, apparatus);
    CREDO_AEQUALIS_I32(pictrix_errores(s.pictrix), ZEPHYRUM);
    _scaenam_claudere(&s);
}

interior vacuum
_sectio_textura (
    CredoContextus* c)
{
              Scaena s;
              Vertex vertices[XII];
             Propria propria = _propria();
        PictrixCopia copia;
        PictrixCopia indices;
      PictrixTextura textura;
    PictrixApparatus apparatus;
       PictrixPictio pictiones[II];
                 i32 pixela[IV];
                 i32 ordo[VI];
                 i32 k;

    si (!_scaenam(c, &s))
    {
        _sine_corpore(c);
        redde;
    }
    /* II x II: linea summa rubra viridis, ima caerula alba */
    pixela[0] = RUBER;
    pixela[1] = VIRIDIS;
    pixela[2] = CAERULUS;
    pixela[3] = ALBUS;
    /* rectangulum primum rubrum: si basis indicum neglegitur, patet */
    _rectangulum(vertices, -1.0f, -1.0f, 1.0f, 1.0f, 0.5f, RUBER);
    _rectangulum(vertices + VI, -1.0f, -1.0f, 1.0f, 1.0f, 0.5f,
        ALBUS);
    per (k = ZEPHYRUM; k < VI; k++)
    {
        ordo[k] = k;
    }
    copia = pictrix_copiam_creare(s.pictrix, "rectangulum",
        PICTRIX_COPIA_VERTICUM, vertices, (i32)magnitudo(vertices),
        FALSUM);
    indices = pictrix_copiam_creare(s.pictrix, "ordo",
        PICTRIX_COPIA_INDICUM, ordo, (i32)magnitudo(ordo), FALSUM);
    textura = pictrix_texturam_creare(s.pictrix, "quattuor colores",
        II, II, PICTRIX_TEXTURA_RGBA8, FALSUM, pixela);
    apparatus = _apparatum(&s, "texturatus", PICTRIX_MIXTIO_NULLA,
        PICTRIX_PROFUNDITAS_NULLA, PICTRIX_FACIES_AMBAE);
    CREDO_NECESSE(copia.ansa != ZEPHYRUM && indices.ansa != ZEPHYRUM
        && textura.ansa != ZEPHYRUM && apparatus.ansa != ZEPHYRUM);

    CREDO_GRADUS("textura per indices: linea summa sursum, exacta");
    pictiones[0] = _pictio(apparatus, copia, ZEPHYRUM, VI, &propria);
    pictiones[0].indices = indices;
    pictiones[0].basis = VI;     /* rectangulum alterum */
    pictiones[0].texturae[0] = textura;
    CREDO_VERUM(pictrix_quadrum_incipere(s.pictrix, COLOR_FUNDI));
    CREDO_AEQUALIS_I32(pictrix_pingere(s.pictrix, pictiones, I), I);
    CREDO_NECESSE(_relegere(&s));
    CREDO_AEQUALIS_I32(_locus(&s, X, X), RUBER);
    CREDO_AEQUALIS_I32(_locus(&s, 310u, X), VIRIDIS);
    CREDO_AEQUALIS_I32(_locus(&s, X, 190u), CAERULUS);
    CREDO_AEQUALIS_I32(_locus(&s, 310u, 190u), ALBUS);
    CREDO_AEQUALIS_I32(_locus(&s, 159u, 99u), RUBER);
    CREDO_AEQUALIS_I32(_locus(&s, 160u, 100u), ALBUS);
    CREDO_VERUM(pictrix_praesentare(s.pictrix));

    CREDO_GRADUS("nihil hereditatur: pictio sine textura alba est");
    pictiones[1] = _pictio(apparatus, copia, VI, VI, &propria);
    CREDO_VERUM(pictrix_quadrum_incipere(s.pictrix, COLOR_FUNDI));
    CREDO_AEQUALIS_I32(pictrix_pingere(s.pictrix, pictiones, II), II);
    CREDO_NECESSE(_relegere(&s));
    CREDO_AEQUALIS_I32(_alieni(&s, ALBUS), ZEPHYRUM);
    CREDO_VERUM(pictrix_praesentare(s.pictrix));

    CREDO_GRADUS("captor linearis colores miscet, punctum non");
    pictiones[0].captores[0] = PICTRIX_CAPTOR_LINEARIS;
    CREDO_VERUM(pictrix_quadrum_incipere(s.pictrix, COLOR_FUNDI));
    CREDO_AEQUALIS_I32(pictrix_pingere(s.pictrix, pictiones, I), I);
    CREDO_NECESSE(_relegere(&s));
    CREDO_INAEQUALITAS_I32(_locus(&s, 159u, 99u), RUBER);
    CREDO_AEQUALIS_I32(_locus(&s, ZEPHYRUM, ZEPHYRUM), RUBER);
    CREDO_VERUM(pictrix_praesentare(s.pictrix));

    CREDO_GRADUS("pictio cum ansa vetere omittitur, ceterae pinguntur");
    pictrix_texturam_solvere(s.pictrix, textura);
    CREDO_VERUM(pictrix_quadrum_incipere(s.pictrix, COLOR_FUNDI));
    CREDO_AEQUALIS_I32(pictrix_pingere(s.pictrix, pictiones, I),
        ZEPHYRUM);
    CREDO_AEQUALIS_I32(pictrix_errores(s.pictrix), I);
    CREDO_VERUM(strstr(pictrix_error_ultimus(s.pictrix), "textura")
        != NIHIL);
    CREDO_NECESSE(_relegere(&s));
    CREDO_AEQUALIS_I32(_alieni(&s, COLOR_FUNDI), ZEPHYRUM);
    pictiones[0].texturae[0].ansa  = ZEPHYRUM;
    pictiones[0].indices           = copia;      /* genus alienum */
    CREDO_AEQUALIS_I32(pictrix_pingere(s.pictrix, pictiones, II), I);
    CREDO_AEQUALIS_I32(pictrix_errores(s.pictrix), II);
    CREDO_VERUM(pictrix_praesentare(s.pictrix));
    CREDO_AEQUALIS_I32(pictrix_pingere(s.pictrix, pictiones + I, I),
        ZEPHYRUM);      /* extra quadrum */
    CREDO_AEQUALIS_I32(pictrix_errores(s.pictrix), III);

    pictrix_copiam_solvere(s.pictrix, copia);
    pictrix_copiam_solvere(s.pictrix, indices);
    pictrix_apparatum_solvere(s.pictrix, apparatus);
    _scaenam_claudere(&s);
}

interior vacuum
_sectio_profunditas (
    CredoContextus* c)
{
              Scaena s;
              Vertex vertices[XXIV];
             Propria propria = _propria();
        PictrixCopia copia;
        PictrixCopia lux;
    PictrixApparatus solidus;
    PictrixApparatus vitreus;
    PictrixApparatus praevius;
    PictrixApparatus aequalis;
       PictrixPictio pictiones[III];
                 f32 lumen[IV];

    si (!_scaenam(c, &s))
    {
        _sine_corpore(c);
        redde;
    }
    /* PROFUNDITAS INVERSA: z maius propius. Rubrum propius (0.8),
     * viride remotius (0.3), caerulum semiperlucidum medium (0.5) */
    _rectangulum(vertices, -1.0f, -1.0f, 0.0f, 1.0f, 0.8f, RUBER);
    _rectangulum(vertices + VI, -1.0f, -1.0f, 1.0f, 1.0f, 0.3f,
        VIRIDIS);
    _rectangulum(vertices + XII, -1.0f, -1.0f, 1.0f, 1.0f, 0.5f,
        RGBA(0u, 0u, 255u, 128u));
    /* album inter viride et vitreum (0.4), in quadrante imo dextro */
    _rectangulum(vertices + XVIII, 0.0f, -1.0f, 1.0f, 0.0f, 0.4f,
        ALBUS);
    memset(lumen, ZEPHYRUM, magnitudo(lumen));
    copia = pictrix_copiam_creare(s.pictrix, "strata",
        PICTRIX_COPIA_VERTICUM, vertices, (i32)magnitudo(vertices),
        FALSUM);
    lux = pictrix_copiam_creare(s.pictrix, "truncus quadri",
        PICTRIX_COPIA_PARAMETRORUM, lumen, (i32)magnitudo(lumen),
        VERUM);
    solidus = _apparatum(&s, "solidus", PICTRIX_MIXTIO_NULLA,
        PICTRIX_PROFUNDITAS_PROBAT_SCRIBIT, PICTRIX_FACIES_AMBAE);
    vitreus = _apparatum(&s, "vitreus", PICTRIX_MIXTIO_ALPHA,
        PICTRIX_PROFUNDITAS_PROBAT, PICTRIX_FACIES_AMBAE);
    CREDO_NECESSE(copia.ansa != ZEPHYRUM && lux.ansa != ZEPHYRUM
        && solidus.ansa != ZEPHYRUM && vitreus.ansa != ZEPHYRUM);

    CREDO_GRADUS("propius vincit, quocumque ordine pingitur");
    pictiones[0] = _pictio(solidus, copia, ZEPHYRUM, VI, &propria);
    pictiones[1] = _pictio(solidus, copia, VI, VI, &propria);
    pictiones[0].trunci[0] = lux;
    pictiones[1].trunci[0] = lux;
    CREDO_VERUM(pictrix_quadrum_incipere(s.pictrix, COLOR_FUNDI));
    CREDO_AEQUALIS_I32(pictrix_pingere(s.pictrix, pictiones, II), II);
    CREDO_NECESSE(_relegere(&s));
    CREDO_AEQUALIS_I32(_locus(&s, L, L), RUBER);
    CREDO_AEQUALIS_I32(_locus(&s, 250u, L), VIRIDIS);
    CREDO_VERUM(pictrix_praesentare(s.pictrix));
    pictiones[2] = pictiones[0];
    pictiones[0] = pictiones[1];
    pictiones[1] = pictiones[2];
    CREDO_VERUM(pictrix_quadrum_incipere(s.pictrix, COLOR_FUNDI));
    CREDO_AEQUALIS_I32(pictrix_pingere(s.pictrix, pictiones, II), II);
    CREDO_NECESSE(_relegere(&s));
    CREDO_AEQUALIS_I32(_locus(&s, L, L), RUBER);
    CREDO_AEQUALIS_I32(_locus(&s, 250u, L), VIRIDIS);

    CREDO_GRADUS("vitreum: a propiore tegitur, remotius miscet,"
        " ipsum non tegit");
    pictiones[2] = _pictio(vitreus, copia, XII, VI, &propria);
    pictiones[2].trunci[0] = lux;
    CREDO_AEQUALIS_I32(pictrix_pingere(s.pictrix, pictiones + II, I),
        I);
    CREDO_NECESSE(_relegere(&s));
    CREDO_AEQUALIS_I32(_locus(&s, L, L), RUBER);
    CREDO_MINOR_AUT_AEQUALIS_S32(_differentia(_locus(&s, 250u, L),
        RGBA(0u, 90u, 128u, 255u), VIII), II);
    CREDO_MINOR_AUT_AEQUALIS_S32(_differentia(_locus(&s, 250u, L),
        RGBA(0u, 90u, 128u, 255u), XVI), II);
    /* profunditatem non scripsit: album post id (0.4) tamen
     * pingitur. Aequa non vincit: viride iterum pictum nihil mutat */
    CREDO_AEQUALIS_I32(pictrix_pingere(s.pictrix, pictiones, II), II);
    CREDO_NECESSE(_relegere(&s));
    CREDO_MINOR_AUT_AEQUALIS_S32(_differentia(_locus(&s, 250u, L),
        RGBA(0u, 90u, 128u, 255u), VIII), II);
    pictiones[2] = _pictio(solidus, copia, XVIII, VI, &propria);
    pictiones[2].trunci[0] = lux;
    CREDO_AEQUALIS_I32(pictrix_pingere(s.pictrix, pictiones + II, I),
        I);
    CREDO_NECESSE(_relegere(&s));
    CREDO_AEQUALIS_I32(_locus(&s, 250u, 150u), ALBUS);
    CREDO_MINOR_AUT_AEQUALIS_S32(_differentia(_locus(&s, 250u, L),
        RGBA(0u, 90u, 128u, 255u), VIII), II);
    CREDO_VERUM(pictrix_praesentare(s.pictrix));

    CREDO_GRADUS("profunditas praevia: colorem non mutat; deinde"
        " aequa vincit et tecta manent tecta");
    praevius = _apparatum_praevium(&s, "praevius", VERUM);
    aequalis = _apparatum_praevium(&s, "aequalis", FALSUM);
    CREDO_NECESSE(praevius.ansa != ZEPHYRUM
        && aequalis.ansa != ZEPHYRUM);
    pictiones[0] = _pictio(praevius, copia, VI, VI, &propria);
    pictiones[1] = _pictio(praevius, copia, ZEPHYRUM, VI, &propria);
    pictiones[0].trunci[0] = lux;
    pictiones[1].trunci[0] = lux;
    CREDO_VERUM(pictrix_quadrum_incipere(s.pictrix, COLOR_FUNDI));
    CREDO_AEQUALIS_I32(pictrix_pingere(s.pictrix, pictiones, II), II);
    CREDO_NECESSE(_relegere(&s));
    CREDO_AEQUALIS_I32(_locus(&s, L, L), COLOR_FUNDI);
    CREDO_AEQUALIS_I32(_locus(&s, 250u, L), COLOR_FUNDI);
    pictiones[0].apparatus = aequalis;
    pictiones[1].apparatus = aequalis;
    CREDO_AEQUALIS_I32(pictrix_pingere(s.pictrix, pictiones, II), II);
    CREDO_NECESSE(_relegere(&s));
    CREDO_AEQUALIS_I32(_locus(&s, L, L), RUBER);
    CREDO_AEQUALIS_I32(_locus(&s, 250u, L), VIRIDIS);
    CREDO_VERUM(pictrix_praesentare(s.pictrix));
    pictiones[0].apparatus = solidus;
    pictiones[1].apparatus = solidus;
    pictrix_apparatum_solvere(s.pictrix, praevius);
    pictrix_apparatum_solvere(s.pictrix, aequalis);

    CREDO_GRADUS("truncus quadri renovatus omnes pictiones attingit");
    lumen[2] = 0.2f;
    CREDO_VERUM(pictrix_copiam_renovare(s.pictrix, lux, lumen,
        (i32)magnitudo(lumen)));
    CREDO_VERUM(pictrix_quadrum_incipere(s.pictrix, COLOR_FUNDI));
    CREDO_AEQUALIS_I32(pictrix_pingere(s.pictrix, pictiones, II), II);
    CREDO_NECESSE(_relegere(&s));
    CREDO_AEQUALIS_I32(_locus(&s, L, L), RGBA(200u, 0u, 51u, 255u));
    CREDO_AEQUALIS_I32(_locus(&s, 250u, L),
        RGBA(0u, 180u, 51u, 255u));
    CREDO_VERUM(pictrix_praesentare(s.pictrix));

    /* machina mandata post exsequitur (Metal): copia renovata
     * pictionem iam datam mutare non debet. Relectio in fine
     * tantum, ne mandata interim mittantur. pictiones[1] rubrum
     * (sinistrum, propius), pictiones[0] viride */
    CREDO_GRADUS("truncus intra quadrum renovatus: pictio prior"
        " valorem suum servat");
    lumen[2] = 0.0f;
    CREDO_VERUM(pictrix_copiam_renovare(s.pictrix, lux, lumen,
        (i32)magnitudo(lumen)));
    CREDO_VERUM(pictrix_quadrum_incipere(s.pictrix, COLOR_FUNDI));
    CREDO_AEQUALIS_I32(pictrix_pingere(s.pictrix, pictiones + I, I),
        I);
    lumen[2] = 0.2f;
    CREDO_VERUM(pictrix_copiam_renovare(s.pictrix, lux, lumen,
        (i32)magnitudo(lumen)));
    CREDO_AEQUALIS_I32(pictrix_pingere(s.pictrix, pictiones, I), I);
    CREDO_NECESSE(_relegere(&s));
    CREDO_AEQUALIS_I32(_locus(&s, L, L), RUBER);
    CREDO_AEQUALIS_I32(_locus(&s, 250u, L),
        RGBA(0u, 180u, 51u, 255u));
    CREDO_VERUM(pictrix_praesentare(s.pictrix));

    CREDO_GRADUS("tabula post pictiones: profunditas eam non tegit");
    {
        TabulaPixelorum t = _tabulam(c, FENESTRA_LATA, FENESTRA_ALTA);
                    i32 k;

        per (k = ZEPHYRUM; k < t.capacitas; k++)
        {
            t.pixela[k] = ALBUS;
        }
        CREDO_VERUM(pictrix_quadrum_incipere(s.pictrix, COLOR_FUNDI));
        CREDO_AEQUALIS_I32(pictrix_pingere(s.pictrix, pictiones, II),
            II);
        CREDO_VERUM(pictrix_tabulam_pingere(s.pictrix, &t, FALSUM));
        CREDO_NECESSE(_relegere(&s));
        CREDO_AEQUALIS_I32(_alieni(&s, ALBUS), ZEPHYRUM);
        CREDO_VERUM(pictrix_praesentare(s.pictrix));
    }

    pictrix_copiam_solvere(s.pictrix, copia);
    pictrix_copiam_solvere(s.pictrix, lux);
    pictrix_apparatum_solvere(s.pictrix, solidus);
    pictrix_apparatum_solvere(s.pictrix, vitreus);
    CREDO_AEQUALIS_I32(pictrix_errores(s.pictrix), ZEPHYRUM);
    _scaenam_claudere(&s);
}

interior vacuum
_sectio_umbrator (
    CredoContextus* c)
{
                        Scaena s;
    PictrixApparatusDescriptio d;
              PictrixApparatus apparatus;

    si (!_scaenam(c, &s))
    {
        _sine_corpore(c);
        redde;
    }
    CREDO_GRADUS("umbrator pravus: ansa nulla, causa in textu");
    memset(&d, ZEPHYRUM, magnitudo(d));
    d.titulus = "fractus";
    d.fons_hlsl  = "float4 vertices() : SV_Position { return nihil; }\n"
                   "float4 pixela() : SV_Target { return 1; }\n";
    d.fons_metal = "#include <metal_stdlib>\n"
                   "using namespace metal;\n"
                   "struct V { float4 locus [[position]]; };\n"
                   "vertex V vertices() { V v; v.locus = nihil;\n"
                   "    return v; }\n"
                   "fragment float4 pixela() { return float4(1.0); }\n";
    apparatus = pictrix_apparatum_creare(s.pictrix, &d);
    CREDO_AEQUALIS_I32(apparatus.ansa, ZEPHYRUM);
    CREDO_AEQUALIS_I32(pictrix_errores(s.pictrix), I);
    CREDO_VERUM(strstr(pictrix_error_ultimus(s.pictrix), "nihil")
        != NIHIL);
    CREDO_VERUM(strstr(pictrix_error_ultimus(s.pictrix), "fractus")
        != NIHIL);

    CREDO_GRADUS("descriptio prava negatur");
    d.fons_hlsl   = NIHIL;
    d.fons_metal  = NIHIL;
    CREDO_AEQUALIS_I32(pictrix_apparatum_creare(s.pictrix, &d).ansa,
        ZEPHYRUM);
    d.fons_hlsl   = UMBRATOR_BASIS_HLSL;
    d.fons_metal  = UMBRATOR_BASIS_METAL;
    d.mixtio      = PICTRIX_MIXTIONES;
    CREDO_AEQUALIS_I32(pictrix_apparatum_creare(s.pictrix, &d).ansa,
        ZEPHYRUM);
    /* attributum extra verticem: sola haec causa negat */
    d.mixtio               = PICTRIX_MIXTIO_NULLA;
    d.attributorum         = III;
    d.attributa[0].forma   = PICTRIX_FORMA_F32_III;
    d.attributa[1].forma   = PICTRIX_FORMA_I8_IV_NORMA;
    d.attributa[1].offset  = XII;
    d.attributa[2].forma   = PICTRIX_FORMA_F32_II;
    d.attributa[2].offset  = XL;
    d.gressus              = XXIV;
    CREDO_AEQUALIS_I32(pictrix_apparatum_creare(s.pictrix, &d).ansa,
        ZEPHYRUM);
    /* attributa umbratori non sufficiunt */
    d.attributa[2].offset  = XVI;
    d.attributorum         = I;
    CREDO_AEQUALIS_I32(pictrix_apparatum_creare(s.pictrix, &d).ansa,
        ZEPHYRUM);
    CREDO_AEQUALIS_I32(pictrix_errores(s.pictrix), V);
    CREDO_AEQUALIS_I32(pictrix_res_vivae(s.pictrix), ZEPHYRUM);
    CREDO_AEQUALIS_I32(pictrix_destruere(s.pictrix), ZEPHYRUM);
    fenestra_destruere(s.fenestra);
}

interior vacuum
_sectio_horologia (
    CredoContextus* c)
{
              Scaena s;
              Vertex vertices[VI];
             Propria propria = _propria();
        PictrixCopia copia;
    PictrixApparatus apparatus;
       PictrixPictio pictio;
                 i32 k;

    si (!_scaenam(c, &s))
    {
        _sine_corpore(c);
        redde;
    }
    _rectangulum(vertices, -1.0f, -1.0f, 1.0f, 1.0f, 0.5f, RUBER);
    copia = pictrix_copiam_creare(s.pictrix, "rectangulum",
        PICTRIX_COPIA_VERTICUM, vertices, (i32)magnitudo(vertices),
        FALSUM);
    apparatus = _apparatum(&s, "planus", PICTRIX_MIXTIO_NULLA,
        PICTRIX_PROFUNDITAS_NULLA, PICTRIX_FACIES_AMBAE);
    pictio = _pictio(apparatus, copia, ZEPHYRUM, VI, &propria);

    CREDO_GRADUS("ante responsum negativum; post aliquot quadra"
        " tempus");
    CREDO_VERUM(pictrix_horologium_ms(s.pictrix, ZEPHYRUM) < 0.0);
    pictrix_horologium_incipere(s.pictrix, ZEPHYRUM);  /* extra
                                                        * quadrum */
    per (k = ZEPHYRUM; k < XII; k++)
    {
        CREDO_NECESSE(pictrix_quadrum_incipere(s.pictrix,
            COLOR_FUNDI));
        pictrix_horologium_incipere(s.pictrix, ZEPHYRUM);
        pictrix_horologium_incipere(s.pictrix, I);   /* nidus negatur */
        (vacuum)pictrix_pingere(s.pictrix, &pictio, I);
        pictrix_horologium_finire(s.pictrix, I);
        pictrix_horologium_finire(s.pictrix, ZEPHYRUM);
        pictrix_horologium_incipere(s.pictrix, PICTRIX_HOROLOGIA);
        pictrix_horologium_incipere(s.pictrix, II);  /* apertum
                                                      * relictum */
        CREDO_NECESSE(pictrix_praesentare(s.pictrix));
    }
    CREDO_VERUM(pictrix_horologium_ms(s.pictrix, ZEPHYRUM) >= 0.0);
    CREDO_VERUM(pictrix_horologium_ms(s.pictrix, ZEPHYRUM) < 1000.0);
    CREDO_VERUM(pictrix_horologium_ms(s.pictrix, I) < 0.0);
    CREDO_VERUM(pictrix_horologium_ms(s.pictrix, II) >= 0.0);
    CREDO_VERUM(pictrix_horologium_ms(s.pictrix, PICTRIX_HOROLOGIA)
        < 0.0);

    pictrix_copiam_solvere(s.pictrix, copia);
    pictrix_apparatum_solvere(s.pictrix, apparatus);
    CREDO_AEQUALIS_I32(pictrix_errores(s.pictrix), ZEPHYRUM);
    _scaenam_claudere(&s);
}

interior vacuum
_sectio_visus (
    CredoContextus* c)
{
              Scaena s;
              Vertex vertices[VI];
             Propria propria = _propria();
     TabulaPixelorum tabula;
        PictrixCopia copia;
        PictrixCopia dimidium;
    PictrixApparatus apparatus;
       PictrixPictio pictio;
                 i32 x     = ZEPHYRUM;
                 i32 y     = ZEPHYRUM;
                 i32 lata  = ZEPHYRUM;
                 i32 alta  = ZEPHYRUM;

    si (!_scaenam(c, &s))
    {
        _sine_corpore(c);
        redde;
    }
    _rectangulum(vertices, -1.0f, -1.0f, 1.0f, 1.0f, 0.5f, RUBER);
    copia = pictrix_copiam_creare(s.pictrix, "rectangulum",
        PICTRIX_COPIA_VERTICUM, vertices, (i32)magnitudo(vertices),
        FALSUM);
    apparatus = _apparatum(&s, "planus", PICTRIX_MIXTIO_NULLA,
        PICTRIX_PROFUNDITAS_NULLA, PICTRIX_FACIES_AMBAE);
    pictio = _pictio(apparatus, copia, ZEPHYRUM, VI, &propria);
    tabula = _tabulam(c, FENESTRA_LATA, FENESTRA_ALTA);

    CREDO_GRADUS("rectangulum tabulae in metam fertur");
    CREDO_NECESSE(pictrix_quadrum_incipere(s.pictrix, COLOR_FUNDI));
    CREDO_NECESSE(_relegere(&s));
    CREDO_VERUM(pictrix_tabulae_locus(s.pictrix, &tabula, LXXX, L,
        CLX, C, &x, &y, &lata, &alta));
    CREDO_AEQUALIS_I32(x, LXXX * s.latitudo / FENESTRA_LATA);
    CREDO_AEQUALIS_I32(y, L * s.altitudo / FENESTRA_ALTA);
    CREDO_AEQUALIS_I32(lata, CLX * s.latitudo / FENESTRA_LATA);
    CREDO_AEQUALIS_I32(alta, C * s.altitudo / FENESTRA_ALTA);
    CREDO_FALSUM(pictrix_tabulae_locus(s.pictrix, NIHIL, LXXX, L, CLX,
        C, &x, &y, &lata, &alta));

    CREDO_GRADUS("visus: spatium machinae id implet, extra nihil");
    pictrix_visum_ponere(s.pictrix, x, y, lata, alta);
    CREDO_AEQUALIS_I32(pictrix_pingere(s.pictrix, &pictio, I), I);
    CREDO_NECESSE(_relegere(&s));
    CREDO_AEQUALIS_I32(_locus(&s, LXXX, L), RUBER);
    CREDO_AEQUALIS_I32(_locus(&s, 239u, 149u), RUBER);
    CREDO_AEQUALIS_I32(_locus(&s, LXXIX, L), COLOR_FUNDI);
    CREDO_AEQUALIS_I32(_locus(&s, LXXX, XLIX), COLOR_FUNDI);
    CREDO_AEQUALIS_I32(_locus(&s, 240u, 149u), COLOR_FUNDI);
    CREDO_AEQUALIS_I32(_locus(&s, 239u, 150u), COLOR_FUNDI);
    CREDO_AEQUALIS_I32(_alieni(&s, COLOR_FUNDI), lata * alta);
    CREDO_VERUM(pictrix_praesentare(s.pictrix));

    CREDO_GRADUS("quadrum novum ad metam totam redit; visus nimius"
        " coercetur");
    CREDO_NECESSE(pictrix_quadrum_incipere(s.pictrix, COLOR_FUNDI));
    CREDO_AEQUALIS_I32(pictrix_pingere(s.pictrix, &pictio, I), I);
    CREDO_NECESSE(_relegere(&s));
    CREDO_AEQUALIS_I32(_alieni(&s, RUBER), ZEPHYRUM);
    CREDO_VERUM(pictrix_praesentare(s.pictrix));
    CREDO_NECESSE(pictrix_quadrum_incipere(s.pictrix, COLOR_FUNDI));
    pictrix_visum_ponere(s.pictrix, s.latitudo / II, ZEPHYRUM,
        s.latitudo * IV, s.altitudo * IV);
    CREDO_AEQUALIS_I32(pictrix_pingere(s.pictrix, &pictio, I), I);
    CREDO_NECESSE(_relegere(&s));
    CREDO_AEQUALIS_I32(_alieni(&s, RUBER),
        s.latitudo / II * s.altitudo);
    CREDO_AEQUALIS_I32(_locus(&s, X, X), COLOR_FUNDI);
    /* visus COERCITUS spatium machinae accipit: dimidium sinistrum
     * spatii quartam tertiam metae tegit, non dimidium dextrum totum */
    CREDO_VERUM(pictrix_praesentare(s.pictrix));
    _rectangulum(vertices, -1.0f, -1.0f, 0.0f, 1.0f, 0.5f, RUBER);
    dimidium = pictrix_copiam_creare(s.pictrix, "dimidium",
        PICTRIX_COPIA_VERTICUM, vertices, (i32)magnitudo(vertices),
        FALSUM);
    pictio.vertices = dimidium;
    CREDO_NECESSE(pictrix_quadrum_incipere(s.pictrix, COLOR_FUNDI));
    pictrix_visum_ponere(s.pictrix, s.latitudo / II, ZEPHYRUM,
        s.latitudo * IV, s.altitudo * IV);
    CREDO_AEQUALIS_I32(pictrix_pingere(s.pictrix, &pictio, I), I);
    CREDO_NECESSE(_relegere(&s));
    CREDO_AEQUALIS_I32(_alieni(&s, COLOR_FUNDI),
        s.latitudo / IV * s.altitudo);
    CREDO_AEQUALIS_I32(_pixelum(&s, s.latitudo * V / VIII, X), RUBER);
    CREDO_AEQUALIS_I32(_pixelum(&s, s.latitudo * VII / VIII, X),
        COLOR_FUNDI);
    pictio.vertices = copia;
    pictrix_copiam_solvere(s.pictrix, dimidium);
    pictrix_visum_ponere(s.pictrix, ZEPHYRUM, ZEPHYRUM, ZEPHYRUM, X);
    CREDO_AEQUALIS_I32(pictrix_pingere(s.pictrix, &pictio, I), I);
    CREDO_NECESSE(_relegere(&s));
    CREDO_AEQUALIS_I32(_alieni(&s, RUBER), ZEPHYRUM);
    CREDO_VERUM(pictrix_praesentare(s.pictrix));

    pictrix_copiam_solvere(s.pictrix, copia);
    pictrix_apparatum_solvere(s.pictrix, apparatus);
    CREDO_AEQUALIS_I32(pictrix_errores(s.pictrix), ZEPHYRUM);
    _scaenam_claudere(&s);
}


/* ==================================================
 * Gradus IV: metae, instantiae, solutio dilata
 * ================================================== */

#define META_LATA  LXIV
#define META_ALTA  XXXII
#define NIGER      RGBA(0u, 0u, 0u, 255u)

/* rectangulum totum album (vertices VI..XII copiae) cum textura in
 * fenestram */
interior vacuum
_texturam_monstrare (
              Scaena* s,
    PictrixApparatus  apparatus,
        PictrixCopia  totum,
      PictrixTextura  textura,
                 f32  tinctura)
{
          Propria propria = _propria();
    PictrixPictio pictio;

    propria.tinctura[0] = tinctura;
    propria.tinctura[1] = tinctura;
    propria.tinctura[2] = tinctura;
    pictio               = _pictio(apparatus, totum, VI, VI,
        &propria);
    pictio.texturae[0]   = textura;
    CREDO_VERUM(pictrix_metam_ponere(s->pictrix, pictio.texturae[1],
        pictio.texturae[1], NIHIL, FALSUM));
    CREDO_AEQUALIS_I32(pictrix_pingere(s->pictrix, &pictio, I), I);
}

interior vacuum
_sectio_meta (
    CredoContextus* c)
{
    hic_manens constans f32 NIGRUM[IV] = { 0.0f, 0.0f, 0.0f, 1.0f };
                     Scaena s;
                     Vertex vertices[XII];
                    Propria propria = _propria();
               PictrixCopia copia;
             PictrixTextura lux;
             PictrixTextura octeti;
             PictrixTextura profunditas;
             PictrixTextura parva;
             PictrixTextura vulgaris;
             PictrixTextura nulla;
           PictrixApparatus planus;
           PictrixApparatus profundus;
              PictrixPictio pictio;
                        i32 album = ALBUS;
                        i32 errores;

    si (!_scaenam(c, &s))
    {
        _sine_corpore(c);
        redde;
    }
    nulla.ansa = ZEPHYRUM;
    /* [0..VI): dimidium sinistrum, z 0.5; [VI..XII): totum */
    _rectangulum(vertices, -1.0f, -1.0f, 0.0f, 1.0f, 0.5f, ALBUS);
    _rectangulum(vertices + VI, -1.0f, -1.0f, 1.0f, 1.0f, 0.25f,
        ALBUS);
    copia = pictrix_copiam_creare(s.pictrix, "rectangula",
        PICTRIX_COPIA_VERTICUM, vertices, (i32)magnitudo(vertices),
        FALSUM);
    planus = _apparatum(&s, "planus", PICTRIX_MIXTIO_NULLA,
        PICTRIX_PROFUNDITAS_NULLA, PICTRIX_FACIES_AMBAE);
    profundus = _apparatum(&s, "profundus", PICTRIX_MIXTIO_NULLA,
        PICTRIX_PROFUNDITAS_PROBAT_SCRIBIT, PICTRIX_FACIES_AMBAE);
    lux = pictrix_metam_creare(s.pictrix, "lux", META_LATA, META_ALTA,
        PICTRIX_META_RGBA16F);
    octeti = pictrix_metam_creare(s.pictrix, "octeti", META_LATA,
        META_ALTA, PICTRIX_META_RGBA8);
    profunditas = pictrix_metam_creare(s.pictrix, "profunditas",
        META_LATA, META_ALTA, PICTRIX_META_PROFUNDITAS);
    parva = pictrix_metam_creare(s.pictrix, "parva", XVI, XVI,
        PICTRIX_META_PROFUNDITAS);
    vulgaris = pictrix_texturam_creare(s.pictrix, "vulgaris", I, I,
        PICTRIX_TEXTURA_RGBA8, FALSUM, &album);
    CREDO_NECESSE(copia.ansa != ZEPHYRUM && planus.ansa != ZEPHYRUM
        && profundus.ansa != ZEPHYRUM && lux.ansa != ZEPHYRUM
        && octeti.ansa != ZEPHYRUM && profunditas.ansa != ZEPHYRUM
        && parva.ansa != ZEPHYRUM && vulgaris.ansa != ZEPHYRUM);
    CREDO_AEQUALIS_I32(pictrix_res_vivae(s.pictrix), VIII);

    CREDO_GRADUS("in metam pingitur, meta ut textura legitur");
    propria.tinctura[1] = 0.0f;
    propria.tinctura[2] = 0.0f;
    pictio = _pictio(planus, copia, ZEPHYRUM, VI, &propria);
    CREDO_VERUM(pictrix_quadrum_incipere(s.pictrix, COLOR_FUNDI));
    CREDO_VERUM(pictrix_metam_ponere(s.pictrix, lux, nulla, NIGRUM,
        FALSUM));
    CREDO_AEQUALIS_I32(pictrix_pingere(s.pictrix, &pictio, I), I);
    /* fenestra adhuc intacta */
    CREDO_NECESSE(_relegere(&s));
    CREDO_AEQUALIS_I32(_alieni(&s, COLOR_FUNDI), ZEPHYRUM);
    _texturam_monstrare(&s, planus, copia, lux, 1.0f);
    CREDO_NECESSE(_relegere(&s));
    CREDO_AEQUALIS_I32(_locus(&s, X, X), RGBA(255u, 0u, 0u, 255u));
    CREDO_AEQUALIS_I32(_locus(&s, 150u, 190u),
        RGBA(255u, 0u, 0u, 255u));
    CREDO_AEQUALIS_I32(_locus(&s, 170u, X), NIGER);
    CREDO_AEQUALIS_I32(_locus(&s, 310u, 190u), NIGER);
    CREDO_VERUM(pictrix_praesentare(s.pictrix));

    CREDO_GRADUS("RGBA16F lucem supra I servat, RGBA8 eam coercet");
    propria              = _propria();
    propria.tinctura[0]  = 4.0f;
    propria.tinctura[1]  = 4.0f;
    propria.tinctura[2]  = 4.0f;
    pictio               = _pictio(planus, copia, VI, VI, &propria);
    CREDO_VERUM(pictrix_quadrum_incipere(s.pictrix, COLOR_FUNDI));
    CREDO_VERUM(pictrix_metam_ponere(s.pictrix, lux, nulla, NIGRUM,
        FALSUM));
    CREDO_AEQUALIS_I32(pictrix_pingere(s.pictrix, &pictio, I), I);
    CREDO_VERUM(pictrix_metam_ponere(s.pictrix, octeti, nulla, NIGRUM,
        FALSUM));
    CREDO_AEQUALIS_I32(pictrix_pingere(s.pictrix, &pictio, I), I);
    _texturam_monstrare(&s, planus, copia, lux, 0.25f);
    CREDO_NECESSE(_relegere(&s));
    CREDO_AEQUALIS_I32(_alieni(&s, ALBUS), ZEPHYRUM);
    _texturam_monstrare(&s, planus, copia, octeti, 0.25f);
    CREDO_NECESSE(_relegere(&s));
    CREDO_AEQUALIS_I32(_alieni(&s, RGBA(64u, 64u, 64u, 255u)),
        ZEPHYRUM);
    CREDO_VERUM(pictrix_praesentare(s.pictrix));

    CREDO_GRADUS("meta profunditatis: probat, et ut textura legitur");
    propria = _propria();
    CREDO_VERUM(pictrix_quadrum_incipere(s.pictrix, COLOR_FUNDI));
    CREDO_VERUM(pictrix_metam_ponere(s.pictrix, lux, profunditas,
        NIGRUM, VERUM));
    /* dimidium sinistrum z 0.5 primum; totum z 0.25 post id iacet */
    pictio = _pictio(profundus, copia, ZEPHYRUM, VI, &propria);
    CREDO_AEQUALIS_I32(pictrix_pingere(s.pictrix, &pictio, I), I);
    propria.tinctura[1]  = 0.0f;
    propria.tinctura[2]  = 0.0f;
    pictio               = _pictio(profundus, copia, VI, VI, &propria);
    CREDO_AEQUALIS_I32(pictrix_pingere(s.pictrix, &pictio, I), I);
    _texturam_monstrare(&s, planus, copia, lux, 1.0f);
    CREDO_NECESSE(_relegere(&s));
    CREDO_AEQUALIS_I32(_locus(&s, X, X), ALBUS);
    CREDO_AEQUALIS_I32(_locus(&s, 310u, X),
        RGBA(255u, 0u, 0u, 255u));
    _texturam_monstrare(&s, planus, copia, profunditas, 1.0f);
    CREDO_NECESSE(_relegere(&s));
    CREDO_MINOR_AUT_AEQUALIS_S32(_differentia(_locus(&s, X, X),
        RGBA(128u, 0u, 0u, 255u), ZEPHYRUM), I);
    CREDO_MINOR_AUT_AEQUALIS_S32(_differentia(_locus(&s, 310u, X),
        RGBA(64u, 0u, 0u, 255u), ZEPHYRUM), I);
    CREDO_VERUM(pictrix_praesentare(s.pictrix));

    CREDO_GRADUS("profunditas sola; sine purgatione manet");
    propria  = _propria();
    pictio   = _pictio(profundus, copia, ZEPHYRUM, VI, &propria);
    CREDO_VERUM(pictrix_quadrum_incipere(s.pictrix, COLOR_FUNDI));
    CREDO_VERUM(pictrix_metam_ponere(s.pictrix, nulla, profunditas,
        NIHIL, VERUM));
    CREDO_AEQUALIS_I32(pictrix_pingere(s.pictrix, &pictio, I), I);
    /* iterum sine purgatione: profunditas prior adhuc ibi */
    CREDO_VERUM(pictrix_metam_ponere(s.pictrix, nulla, profunditas,
        NIHIL, FALSUM));
    _texturam_monstrare(&s, planus, copia, profunditas, 1.0f);
    CREDO_NECESSE(_relegere(&s));
    CREDO_MINOR_AUT_AEQUALIS_S32(_differentia(_locus(&s, X, X),
        RGBA(128u, 0u, 0u, 255u), ZEPHYRUM), I);
    CREDO_AEQUALIS_I32(_locus(&s, 310u, X), NIGER);
    CREDO_VERUM(pictrix_praesentare(s.pictrix));

    CREDO_GRADUS("visus ad METAM coercetur, non ad fenestram");
    propria  = _propria();
    pictio   = _pictio(planus, copia, VI, VI, &propria);
    CREDO_VERUM(pictrix_quadrum_incipere(s.pictrix, COLOR_FUNDI));
    CREDO_VERUM(pictrix_metam_ponere(s.pictrix, lux, nulla, NIGRUM,
        FALSUM));
    pictrix_visum_ponere(s.pictrix, META_LATA / II, ZEPHYRUM, 4096u,
        4096u);
    CREDO_AEQUALIS_I32(pictrix_pingere(s.pictrix, &pictio, I), I);
    _texturam_monstrare(&s, planus, copia, lux, 1.0f);
    CREDO_NECESSE(_relegere(&s));
    CREDO_AEQUALIS_I32(_locus(&s, 150u, 100u), NIGER);
    CREDO_AEQUALIS_I32(_locus(&s, 170u, 100u), ALBUS);
    CREDO_AEQUALIS_I32(_locus(&s, 310u, 190u), ALBUS);
    CREDO_VERUM(pictrix_praesentare(s.pictrix));

    CREDO_GRADUS("pictio metam currentem legens omittitur");
    errores = pictrix_errores(s.pictrix);
    CREDO_AEQUALIS_I32(errores, ZEPHYRUM);
    CREDO_VERUM(pictrix_quadrum_incipere(s.pictrix, COLOR_FUNDI));
    CREDO_VERUM(pictrix_metam_ponere(s.pictrix, lux, profunditas,
        NIGRUM, VERUM));
    pictio.texturae[0] = lux;
    CREDO_AEQUALIS_I32(pictrix_pingere(s.pictrix, &pictio, I),
        ZEPHYRUM);
    CREDO_AEQUALIS_I32(pictrix_errores(s.pictrix), I);
    CREDO_VERUM(strstr(pictrix_error_ultimus(s.pictrix), "metam")
        != NIHIL);
    pictio.texturae[0] = profunditas;
    CREDO_AEQUALIS_I32(pictrix_pingere(s.pictrix, &pictio, I),
        ZEPHYRUM);
    CREDO_AEQUALIS_I32(pictrix_errores(s.pictrix), II);
    /* meta ALIA legi licet */
    pictio.texturae[0] = octeti;
    CREDO_AEQUALIS_I32(pictrix_pingere(s.pictrix, &pictio, I), I);

    CREDO_GRADUS("meta prava: nulla posita, pictiones omittuntur");
    pictio.texturae[0].ansa = ZEPHYRUM;
    CREDO_FALSUM(pictrix_metam_ponere(s.pictrix, vulgaris, nulla,
        NIGRUM, FALSUM));
    CREDO_AEQUALIS_I32(pictrix_errores(s.pictrix), III);
    CREDO_AEQUALIS_I32(pictrix_pingere(s.pictrix, &pictio, I),
        ZEPHYRUM);
    CREDO_AEQUALIS_I32(pictrix_errores(s.pictrix), IV);
    CREDO_FALSUM(pictrix_metam_ponere(s.pictrix, profunditas, nulla,
        NIGRUM, FALSUM));       /* profunditas ut color */
    CREDO_FALSUM(pictrix_metam_ponere(s.pictrix, nulla, lux, NIHIL,
        FALSUM));               /* color ut profunditas */
    CREDO_FALSUM(pictrix_metam_ponere(s.pictrix, lux, parva, NIGRUM,
        FALSUM));               /* magnitudo alia */
    CREDO_AEQUALIS_I32(pictrix_errores(s.pictrix), VII);
    /* fenestra iterum: valet */
    CREDO_VERUM(pictrix_metam_ponere(s.pictrix, nulla, nulla, NIHIL,
        FALSUM));
    CREDO_AEQUALIS_I32(pictrix_pingere(s.pictrix, &pictio, I), I);
    CREDO_NECESSE(_relegere(&s));
    CREDO_AEQUALIS_I32(_alieni(&s, ALBUS), ZEPHYRUM);
    CREDO_VERUM(pictrix_praesentare(s.pictrix));
    CREDO_FALSUM(pictrix_metam_ponere(s.pictrix, lux, nulla, NIGRUM,
        FALSUM));               /* extra quadrum */
    CREDO_AEQUALIS_I32(pictrix_errores(s.pictrix), VIII);
    CREDO_FALSUM(pictrix_metam_ponere(NIHIL, lux, nulla, NIGRUM,
        FALSUM));

    CREDO_GRADUS("meta soluta negatur; creatio prava negatur");
    pictrix_texturam_solvere(s.pictrix, parva);
    CREDO_VERUM(pictrix_quadrum_incipere(s.pictrix, COLOR_FUNDI));
    CREDO_FALSUM(pictrix_metam_ponere(s.pictrix, nulla, parva, NIHIL,
        VERUM));
    CREDO_VERUM(pictrix_praesentare(s.pictrix));
    CREDO_AEQUALIS_I32(pictrix_errores(s.pictrix), IX);
    CREDO_AEQUALIS_I32(pictrix_metam_creare(s.pictrix, "nulla",
        ZEPHYRUM, VIII, PICTRIX_META_RGBA8).ansa, ZEPHYRUM);
    CREDO_AEQUALIS_I32(pictrix_metam_creare(s.pictrix, "ignota", VIII,
        VIII, XCIX).ansa, ZEPHYRUM);
    CREDO_AEQUALIS_I32(pictrix_metam_creare(NIHIL, "sine", VIII, VIII,
        PICTRIX_META_RGBA8).ansa, ZEPHYRUM);
    CREDO_AEQUALIS_I32(pictrix_errores(s.pictrix), XI);

    pictrix_texturam_solvere(s.pictrix, lux);
    pictrix_texturam_solvere(s.pictrix, octeti);
    pictrix_texturam_solvere(s.pictrix, profunditas);
    pictrix_texturam_solvere(s.pictrix, vulgaris);
    pictrix_copiam_solvere(s.pictrix, copia);
    pictrix_apparatum_solvere(s.pictrix, planus);
    pictrix_apparatum_solvere(s.pictrix, profundus);
    CREDO_AEQUALIS_I32(pictrix_res_vivae(s.pictrix), ZEPHYRUM);
    _scaenam_claudere(&s);
}

nomen structura {
    f32 motus[IV];
    f32 color[IV];
} Instantia;

/* umbrator pixelorum qui nihil reddit: dimidium sinistrum excidit */
/* excisor.umbrator */

interior PictrixApparatus
_excisorem (
    Scaena* s,
       b32  sine_colore)
{
    PictrixApparatusDescriptio d;

    memset(&d, ZEPHYRUM, magnitudo(d));
    d.titulus              = "excisor";
    d.fons_hlsl            = UMBRATOR_EXCISOR_HLSL;
    d.fons_metal           = UMBRATOR_EXCISOR_METAL;
    d.attributa[0].forma   = PICTRIX_FORMA_F32_III;
    d.attributa[1].forma   = PICTRIX_FORMA_I8_IV_NORMA;
    d.attributa[1].offset  = XII;
    d.attributa[2].forma   = PICTRIX_FORMA_F32_II;
    d.attributa[2].offset  = XVI;
    d.attributorum         = III;
    d.gressus              = (i32)magnitudo(Vertex);
    d.profunditas          = PICTRIX_PROFUNDITAS_PROBAT_SCRIBIT;
    d.facies               = PICTRIX_FACIES_AMBAE;
    d.sine_colore          = sine_colore;
    redde pictrix_apparatum_creare(s->pictrix, &d);
}

/* apparatus sine colore: umbrator pixelorum etiam in transitu
 * profunditatis solius currit et excidit */
interior vacuum
_sectio_sine_colore (
    CredoContextus* c)
{
              Scaena s;
              Vertex vertices[XII];
             Propria propria = _propria();
        PictrixCopia copia;
      PictrixTextura profunditas;
      PictrixTextura nulla;
    PictrixApparatus planus;
    PictrixApparatus excisor;
    PictrixApparatus mutus;
       PictrixPictio pictio;

    si (!_scaenam(c, &s))
    {
        _sine_corpore(c);
        redde;
    }
    nulla.ansa = ZEPHYRUM;
    _rectangulum(vertices, -1.0f, -1.0f, 0.0f, 1.0f, 0.5f, ALBUS);
    _rectangulum(vertices + VI, -1.0f, -1.0f, 1.0f, 1.0f, 0.25f,
        ALBUS);
    copia = pictrix_copiam_creare(s.pictrix, "rectangula",
        PICTRIX_COPIA_VERTICUM, vertices, (i32)magnitudo(vertices),
        FALSUM);
    planus = _apparatum(&s, "planus", PICTRIX_MIXTIO_NULLA,
        PICTRIX_PROFUNDITAS_NULLA, PICTRIX_FACIES_AMBAE);
    excisor  = _excisorem(&s, VERUM);
    mutus    = _excisorem(&s, FALSUM);
    profunditas = pictrix_metam_creare(s.pictrix, "profunditas",
        META_LATA, META_ALTA, PICTRIX_META_PROFUNDITAS);
    CREDO_NECESSE(copia.ansa != ZEPHYRUM && planus.ansa != ZEPHYRUM
        && excisor.ansa != ZEPHYRUM && mutus.ansa != ZEPHYRUM
        && profunditas.ansa != ZEPHYRUM);

    CREDO_GRADUS("sine colore: pixela excisa profunditatem non"
        " scribunt");
    pictio = _pictio(excisor, copia, VI, VI, &propria);
    CREDO_VERUM(pictrix_quadrum_incipere(s.pictrix, COLOR_FUNDI));
    CREDO_VERUM(pictrix_metam_ponere(s.pictrix, nulla, profunditas,
        NIHIL, VERUM));
    CREDO_AEQUALIS_I32(pictrix_pingere(s.pictrix, &pictio, I), I);
    _texturam_monstrare(&s, planus, copia, profunditas, 1.0f);
    CREDO_NECESSE(_relegere(&s));
    CREDO_AEQUALIS_I32(_locus(&s, X, X), NIGER);
    CREDO_AEQUALIS_I32(_locus(&s, 150u, 190u), NIGER);
    CREDO_MINOR_AUT_AEQUALIS_S32(_differentia(_locus(&s, 170u, X),
        RGBA(64u, 0u, 0u, 255u), ZEPHYRUM), I);
    CREDO_MINOR_AUT_AEQUALIS_S32(_differentia(_locus(&s, 310u, 190u),
        RGBA(64u, 0u, 0u, 255u), ZEPHYRUM), I);
    CREDO_VERUM(pictrix_praesentare(s.pictrix));

    CREDO_GRADUS("idem umbrator sine signo: non currit, nihil"
        " exciditur");
    pictio = _pictio(mutus, copia, VI, VI, &propria);
    CREDO_VERUM(pictrix_quadrum_incipere(s.pictrix, COLOR_FUNDI));
    CREDO_VERUM(pictrix_metam_ponere(s.pictrix, nulla, profunditas,
        NIHIL, VERUM));
    CREDO_AEQUALIS_I32(pictrix_pingere(s.pictrix, &pictio, I), I);
    _texturam_monstrare(&s, planus, copia, profunditas, 1.0f);
    CREDO_NECESSE(_relegere(&s));
    CREDO_MINOR_AUT_AEQUALIS_S32(_differentia(_locus(&s, X, X),
        RGBA(64u, 0u, 0u, 255u), ZEPHYRUM), I);
    CREDO_MINOR_AUT_AEQUALIS_S32(_differentia(_locus(&s, 310u, 190u),
        RGBA(64u, 0u, 0u, 255u), ZEPHYRUM), I);
    CREDO_VERUM(pictrix_praesentare(s.pictrix));
    CREDO_AEQUALIS_I32(pictrix_errores(s.pictrix), ZEPHYRUM);

    pictrix_texturam_solvere(s.pictrix, profunditas);
    pictrix_copiam_solvere(s.pictrix, copia);
    pictrix_apparatum_solvere(s.pictrix, planus);
    pictrix_apparatum_solvere(s.pictrix, excisor);
    pictrix_apparatum_solvere(s.pictrix, mutus);
    CREDO_AEQUALIS_I32(pictrix_res_vivae(s.pictrix), ZEPHYRUM);
    _scaenam_claudere(&s);
}

/* instantiae.umbrator */

interior PictrixApparatusDescriptio
_descriptio_instantiarum (vacuum)
{
    PictrixApparatusDescriptio d;

    memset(&d, ZEPHYRUM, magnitudo(d));
    d.titulus                  = "instantiae";
    d.fons_hlsl                = UMBRATOR_INSTANTIAE_HLSL;
    d.fons_metal               = UMBRATOR_INSTANTIAE_METAL;
    d.attributa[0].forma       = PICTRIX_FORMA_F32_III;
    d.attributa[1].forma       = PICTRIX_FORMA_I8_IV_NORMA;
    d.attributa[1].offset      = XII;
    d.attributa[2].forma       = PICTRIX_FORMA_F32_II;
    d.attributa[2].offset      = XVI;
    d.attributa[3].forma       = PICTRIX_FORMA_F32_IV;
    d.attributa[3].instantiae  = VERUM;
    d.attributa[4].forma       = PICTRIX_FORMA_F32_IV;
    d.attributa[4].offset      = XVI;
    d.attributa[4].instantiae  = VERUM;
    d.attributorum             = V;
    d.gressus                  = (i32)magnitudo(Vertex);
    d.gressus_instantiae       = (i32)magnitudo(Instantia);
    d.facies                   = PICTRIX_FACIES_AMBAE;
    redde d;
}

interior vacuum
_sectio_instantiae (
    CredoContextus* c)
{
                        Scaena s;
                        Vertex vertices[VI];
                     Instantia instantiae[III];
    PictrixApparatusDescriptio d = _descriptio_instantiarum();
                  PictrixCopia copia;
                  PictrixCopia data;
              PictrixApparatus apparatus;
                 PictrixPictio pictio;
                           i32 k;

    si (!_scaenam(c, &s))
    {
        _sine_corpore(c);
        redde;
    }
    /* quarta sinistra; instantiae eam 0, 0.5, 1.5 dextrorsum movent:
     * rubra, viridis, caerula */
    _rectangulum(vertices, -1.0f, -1.0f, -0.5f, 1.0f, 0.5f, ALBUS);
    memset(instantiae, ZEPHYRUM, magnitudo(instantiae));
    per (k = ZEPHYRUM; k < III; k++)
    {
        instantiae[k].color[k] = 1.0f;
        instantiae[k].color[3] = 1.0f;
    }
    instantiae[1].motus[0] = 0.5f;
    instantiae[2].motus[0] = 1.5f;
    copia = pictrix_copiam_creare(s.pictrix, "quarta",
        PICTRIX_COPIA_VERTICUM, vertices, (i32)magnitudo(vertices),
        FALSUM);
    data = pictrix_copiam_creare(s.pictrix, "instantiae",
        PICTRIX_COPIA_VERTICUM, instantiae, (i32)magnitudo(instantiae),
        VERUM);
    apparatus = pictrix_apparatum_creare(s.pictrix, &d);
    CREDO_NECESSE(copia.ansa != ZEPHYRUM && data.ansa != ZEPHYRUM
        && apparatus.ansa != ZEPHYRUM);

    CREDO_GRADUS("tres instantiae una pictione");
    memset(&pictio, ZEPHYRUM, magnitudo(pictio));
    pictio.apparatus     = apparatus;
    pictio.vertices      = copia;
    pictio.numerus       = VI;
    pictio.instantiae    = data;
    pictio.instantiarum  = III;
    CREDO_VERUM(pictrix_quadrum_incipere(s.pictrix, COLOR_FUNDI));
    CREDO_AEQUALIS_I32(pictrix_pingere(s.pictrix, &pictio, I), I);
    CREDO_NECESSE(_relegere(&s));
    CREDO_AEQUALIS_I32(_locus(&s, 40u, 100u),
        RGBA(255u, 0u, 0u, 255u));
    CREDO_AEQUALIS_I32(_locus(&s, 120u, 100u),
        RGBA(0u, 255u, 0u, 255u));
    CREDO_AEQUALIS_I32(_locus(&s, 200u, 100u), COLOR_FUNDI);
    CREDO_AEQUALIS_I32(_locus(&s, 280u, 100u),
        RGBA(0u, 0u, 255u, 255u));
    CREDO_VERUM(pictrix_praesentare(s.pictrix));

    CREDO_GRADUS("instantia prima et numerus: secunda sola");
    pictio.instantia_prima  = I;
    pictio.instantiarum     = I;
    CREDO_VERUM(pictrix_quadrum_incipere(s.pictrix, COLOR_FUNDI));
    CREDO_AEQUALIS_I32(pictrix_pingere(s.pictrix, &pictio, I), I);
    CREDO_NECESSE(_relegere(&s));
    CREDO_AEQUALIS_I32(_locus(&s, 40u, 100u), COLOR_FUNDI);
    CREDO_AEQUALIS_I32(_locus(&s, 120u, 100u),
        RGBA(0u, 255u, 0u, 255u));
    CREDO_AEQUALIS_I32(_locus(&s, 280u, 100u), COLOR_FUNDI);
    CREDO_VERUM(pictrix_praesentare(s.pictrix));

    CREDO_GRADUS("numerus ZEPHYRUS instantia una; data renovantur");
    instantiae[0].motus[0]   = 1.0f;
    CREDO_VERUM(pictrix_copiam_renovare(s.pictrix, data, instantiae,
        (i32)magnitudo(instantiae)));
    pictio.instantia_prima  = ZEPHYRUM;
    pictio.instantiarum     = ZEPHYRUM;
    CREDO_VERUM(pictrix_quadrum_incipere(s.pictrix, COLOR_FUNDI));
    CREDO_AEQUALIS_I32(pictrix_pingere(s.pictrix, &pictio, I), I);
    CREDO_NECESSE(_relegere(&s));
    CREDO_AEQUALIS_I32(_locus(&s, 40u, 100u), COLOR_FUNDI);
    CREDO_AEQUALIS_I32(_locus(&s, 200u, 100u),
        RGBA(255u, 0u, 0u, 255u));
    CREDO_AEQUALIS_I32(_locus(&s, 280u, 100u), COLOR_FUNDI);

    CREDO_GRADUS("sine copia instantiarum pictio omittitur");
    pictio.instantiae.ansa = ZEPHYRUM;
    CREDO_AEQUALIS_I32(pictrix_pingere(s.pictrix, &pictio, I),
        ZEPHYRUM);
    CREDO_AEQUALIS_I32(pictrix_errores(s.pictrix), I);
    CREDO_VERUM(pictrix_praesentare(s.pictrix));

    CREDO_GRADUS("attributum instantiae extra instantiam negatur");
    d.attributa[4].offset = (i32)magnitudo(Instantia);
    CREDO_AEQUALIS_I32(pictrix_apparatum_creare(s.pictrix, &d).ansa,
        ZEPHYRUM);
    d.attributa[4].offset  = XVI;
    d.gressus_instantiae   = ZEPHYRUM;
    CREDO_AEQUALIS_I32(pictrix_apparatum_creare(s.pictrix, &d).ansa,
        ZEPHYRUM);
    CREDO_AEQUALIS_I32(pictrix_errores(s.pictrix), III);

    pictrix_copiam_solvere(s.pictrix, copia);
    pictrix_copiam_solvere(s.pictrix, data);
    pictrix_apparatum_solvere(s.pictrix, apparatus);
    _scaenam_claudere(&s);
}

interior vacuum
_sectio_dilata (
    CredoContextus* c)
{
              Scaena s;
              Vertex vertices[VI];
             Propria propria = _propria();
        PictrixCopia copia;
      PictrixTextura textura;
    PictrixApparatus apparatus;
       PictrixPictio pictio;
                 i32 ruber = RUBER;

    si (!_scaenam(c, &s))
    {
        _sine_corpore(c);
        redde;
    }
    _rectangulum(vertices, -1.0f, -1.0f, 1.0f, 1.0f, 0.5f, ALBUS);
    copia = pictrix_copiam_creare(s.pictrix, "totum",
        PICTRIX_COPIA_VERTICUM, vertices, (i32)magnitudo(vertices),
        FALSUM);
    textura = pictrix_texturam_creare(s.pictrix, "rubra", I, I,
        PICTRIX_TEXTURA_RGBA8, FALSUM, &ruber);
    apparatus = _apparatum(&s, "planus", PICTRIX_MIXTIO_NULLA,
        PICTRIX_PROFUNDITAS_NULLA, PICTRIX_FACIES_AMBAE);
    CREDO_NECESSE(copia.ansa != ZEPHYRUM && textura.ansa != ZEPHYRUM
        && apparatus.ansa != ZEPHYRUM);
    CREDO_AEQUALIS_I32(pictrix_solvendae(s.pictrix), ZEPHYRUM);
    CREDO_AEQUALIS_I32(pictrix_solvendae(NIHIL), ZEPHYRUM);

    CREDO_GRADUS("res intra quadrum soluta: ansa negatur, res manet");
    pictio              = _pictio(apparatus, copia, ZEPHYRUM, VI,
        &propria);
    pictio.texturae[0]  = textura;
    CREDO_VERUM(pictrix_quadrum_incipere(s.pictrix, COLOR_FUNDI));
    CREDO_AEQUALIS_I32(pictrix_pingere(s.pictrix, &pictio, I), I);
    pictrix_texturam_solvere(s.pictrix, textura);
    pictrix_copiam_solvere(s.pictrix, copia);
    pictrix_apparatum_solvere(s.pictrix, apparatus);
    CREDO_AEQUALIS_I32(pictrix_res_vivae(s.pictrix), ZEPHYRUM);
    CREDO_MAIOR_AUT_AEQUALIS_I32(pictrix_solvendae(s.pictrix), III);
    CREDO_AEQUALIS_I32(pictrix_pingere(s.pictrix, &pictio, I),
        ZEPHYRUM);
    CREDO_AEQUALIS_I32(pictrix_errores(s.pictrix), I);
    /* pictio ante solutionem data picta manet */
    CREDO_NECESSE(_relegere(&s));
    CREDO_AEQUALIS_I32(_alieni(&s, RUBER), ZEPHYRUM);
    CREDO_VERUM(pictrix_praesentare(s.pictrix));
    CREDO_AEQUALIS_I32(pictrix_solvendae(s.pictrix), ZEPHYRUM);

    CREDO_GRADUS("extra quadrum statim solvitur");
    textura = pictrix_texturam_creare(s.pictrix, "rubra", I, I,
        PICTRIX_TEXTURA_RGBA8, FALSUM, &ruber);
    CREDO_NECESSE(textura.ansa != ZEPHYRUM);
    pictrix_texturam_solvere(s.pictrix, textura);
    CREDO_AEQUALIS_I32(pictrix_solvendae(s.pictrix), ZEPHYRUM);

    CREDO_GRADUS("destructio intra quadrum dilatas quoque solvit");
    textura = pictrix_texturam_creare(s.pictrix, "rubra", I, I,
        PICTRIX_TEXTURA_RGBA8, FALSUM, &ruber);
    CREDO_VERUM(pictrix_quadrum_incipere(s.pictrix, COLOR_FUNDI));
    pictrix_texturam_solvere(s.pictrix, textura);
    /* quot res machinae textura una sit substrati est (Direct3D
     * duas, Metal unam) */
    CREDO_MAIOR_AUT_AEQUALIS_I32(pictrix_solvendae(s.pictrix), I);
    _scaenam_claudere(&s);
}

/* META FIXA in fenestra OCCULTA: imagines sine fenestra visa */
#define FIXA_LATA   2561u
#define FIXA_ALTA   1441u

interior vacuum
_sectio_meta_fixa (
    CredoContextus* c)
{
    FenestraConfiguratio configuratio;
         PictrixOptiones optiones;
                  Scaena s;
                     i32 latitudo = ZEPHYRUM;
                     i32 altitudo = ZEPHYRUM;

    memset(&s, ZEPHYRUM, magnitudo(s));
    memset(&configuratio, ZEPHYRUM, magnitudo(configuratio));
    configuratio.titulus   = "probatio_pictrix occulta";
    configuratio.x         = C;
    configuratio.y         = C;
    configuratio.latitudo  = FENESTRA_LATA;
    configuratio.altitudo  = FENESTRA_ALTA;
    configuratio.vexilla   = FENESTRA_RETRO | FENESTRA_OCCULTA;
    memset(&optiones, ZEPHYRUM, magnitudo(optiones));
    optiones.mollis     = VERUM;
    optiones.vigil      = VERUM;
    optiones.sine_mora  = VERUM;
    optiones.latitudo   = FIXA_LATA;
    optiones.altitudo   = FIXA_ALTA;
    s.fenestra          = fenestra_creare(c->piscina, &configuratio);
    s.pictrix  = s.fenestra ? pictrix_creare(c->piscina, s.fenestra,
        &optiones) : NIHIL;
    si (!s.pictrix)
    {
        si (s.fenestra)
        {
            fenestra_destruere(s.fenestra);
        }
        _sine_corpore(c);
        redde;
    }
    s.quadrum = (i32*)piscina_allocare_ordinatum(c->piscina,
        (memoriae_index)CAPACITAS * magnitudo(i32), VIII);
    CREDO_NECESSE(s.quadrum != NIHIL);

    CREDO_GRADUS("fenestra occulta non monstratur");
    CREDO_FALSUM(fenestra_est_visibilis(s.fenestra));

    CREDO_GRADUS("meta magnitudinem petitam habet, non fenestrae");
    CREDO_VERUM(pictrix_quadrum_incipere(s.pictrix, COLOR_FUNDI));
    pictrix_magnitudo(s.pictrix, &latitudo, &altitudo);
    CREDO_AEQUALIS_I32(latitudo, FIXA_LATA);
    CREDO_AEQUALIS_I32(altitudo, FIXA_ALTA);
    CREDO_NECESSE(_relegere(&s));
    CREDO_AEQUALIS_I32(s.latitudo, FIXA_LATA);
    CREDO_AEQUALIS_I32(s.altitudo, FIXA_ALTA);
    CREDO_AEQUALIS_I32(_alieni(&s, COLOR_FUNDI), ZEPHYRUM);

    CREDO_GRADUS("praesentare bene reddit; quadrum sequens novum est");
    CREDO_VERUM(pictrix_praesentare(s.pictrix));
    CREDO_VERUM(pictrix_quadrum_incipere(s.pictrix,
        RGBA(200u, 100u, 50u, 255u)));
    pictrix_magnitudo(s.pictrix, &latitudo, &altitudo);
    CREDO_AEQUALIS_I32(latitudo, FIXA_LATA);
    CREDO_AEQUALIS_I32(altitudo, FIXA_ALTA);
    CREDO_NECESSE(_relegere(&s));
    CREDO_AEQUALIS_I32(_alieni(&s, RGBA(200u, 100u, 50u, 255u)),
        ZEPHYRUM);
    CREDO_VERUM(pictrix_praesentare(s.pictrix));
    CREDO_FALSUM(fenestra_est_visibilis(s.fenestra));

    CREDO_GRADUS("magnitudo non valida recusatur");
    optiones.latitudo = ZEPHYRUM;
    optiones.altitudo = C;
    CREDO_NIHIL(pictrix_creare(c->piscina, s.fenestra, &optiones));
    optiones.latitudo = C;
    optiones.altitudo = ZEPHYRUM;
    CREDO_NIHIL(pictrix_creare(c->piscina, s.fenestra, &optiones));
    optiones.latitudo = PICTRIX_META_FIXA_MAXIMA + I;
    optiones.altitudo = C;
    CREDO_NIHIL(pictrix_creare(c->piscina, s.fenestra, &optiones));
    optiones.latitudo = C;
    optiones.altitudo = PICTRIX_META_FIXA_MAXIMA + I;
    CREDO_NIHIL(pictrix_creare(c->piscina, s.fenestra, &optiones));
    _scaenam_claudere(&s);
}

interior vacuum
_sectio_conditi (
    CredoContextus* c)
{
    hic_manens constans character* constans SEDES
        = "build/probatio_pictrix_umbratores";
                        Scaena  s;
    PictrixApparatusDescriptio  d;
               TabulaPixelorum  t        = _tabulam(c, XXXII, XVI);
                           i32* primum   = NIHIL;
                           i32  frigidi  = ZEPHYRUM;
                           i32  k;
                           i32  cursus;

    per (k = ZEPHYRUM; k < t.capacitas; k++)
    {
        t.pixela[k] = _signum(k % t.latitudo, k / t.latitudo);
    }
    (vacuum)filum_arborem_delere(SEDES);
    /* 0 sine condito, I frigidus, II calidus */
    per (cursus = ZEPHYRUM; cursus < III; cursus++)
    {
        si (!_scaenam_cum(c, &s, cursus == ZEPHYRUM ? NIHIL : SEDES))
        {
            _sine_corpore(c);
            redde;
        }
        CREDO_GRADUS("apparatus sanus et fractus");
        CREDO_VERUM(_apparatum(&s, "conditus", PICTRIX_MIXTIO_NULLA,
            ZEPHYRUM, ZEPHYRUM).ansa != ZEPHYRUM);
        memset(&d, ZEPHYRUM, magnitudo(d));
        d.titulus       = "fractus";
        d.fons_hlsl     = "nihil";
        d.fons_metal    = "nihil";
        d.attributorum  = ZEPHYRUM;
        CREDO_AEQUALIS_I32(pictrix_apparatum_creare(s.pictrix,
            &d).ansa, ZEPHYRUM);
        CREDO_AEQUALIS_I32(pictrix_errores(s.pictrix), I);

        CREDO_GRADUS("quadrum idem");
        CREDO_VERUM(pictrix_quadrum_incipere(s.pictrix, COLOR_FUNDI));
        CREDO_VERUM(pictrix_tabulam_pingere(s.pictrix, &t,
            FALSUM));
        CREDO_NECESSE(_relegere(&s));
        si (!primum)
        {
            primum   = s.quadrum;
            frigidi  = pictrix_umbratores_versi(s.pictrix);
        }
        alioquin
        {
            CREDO_VERUM(memcmp(primum, s.quadrum,
                (memoriae_index)(s.latitudo * s.altitudo)
                * magnitudo(i32)) == ZEPHYRUM);
        }
        CREDO_GRADUS("calidus solum fractum iterum vertit");
#ifdef _WIN32
        CREDO_AEQUALIS_I32(pictrix_umbratores_versi(s.pictrix),
            cursus == II ? I : V);
#else
        CREDO_AEQUALIS_I32(pictrix_umbratores_versi(s.pictrix),
            frigidi);
#endif
        CREDO_VERUM(frigidi > ZEPHYRUM);
        (vacuum)pictrix_destruere(s.pictrix);
        fenestra_destruere(s.fenestra);
    }
    (vacuum)filum_arborem_delere(SEDES);
}

/* machina ficte amissa (charta vera non tangitur): nihil iam pingitur
 * nec creatur, sed solvere et destruere licet et nihil effluit */
interior vacuum
_sectio_amissa (
    CredoContextus* c)
{
    FenestraConfiguratio configuratio;
         PictrixOptiones optiones;
                  Scaena s;
         TabulaPixelorum tabula;
            PictrixCopia copia;
            PictrixCopia nova;
                     i32 pixela[IV];
                     i32 octeti[IV];
                     i32 errores;
                     i32 k;

    memset(&s, ZEPHYRUM, magnitudo(s));
    memset(pixela, ZEPHYRUM, magnitudo(pixela));
    memset(octeti, ZEPHYRUM, magnitudo(octeti));
    memset(&configuratio, ZEPHYRUM, magnitudo(configuratio));
    memset(&optiones, ZEPHYRUM, magnitudo(optiones));
    configuratio.titulus        = "probatio_pictrix amissa";
    configuratio.latitudo       = FENESTRA_LATA;
    configuratio.altitudo       = FENESTRA_ALTA;
    configuratio.vexilla        = FENESTRA_RETRO | FENESTRA_OCCULTA;
    optiones.mollis             = VERUM;
    optiones.vigil              = VERUM;
    optiones.sine_mora          = VERUM;
    optiones.latitudo           = FENESTRA_LATA;
    optiones.altitudo           = FENESTRA_ALTA;
    optiones.amissio_ficta      = II;
    optiones.amissiones_fictae  = II;
    s.fenestra = fenestra_creare(c->piscina,
        &configuratio);
    s.pictrix  = s.fenestra ? pictrix_creare(c->piscina, s.fenestra,
        &optiones) : NIHIL;
    CREDO_AEQUALIS_I32(pictrix_amissa(NIHIL), PICTRIX_AMISSIO_NULLA);
    si (!s.pictrix)
    {
        si (s.fenestra)
        {
            fenestra_destruere(s.fenestra);
        }
        _sine_corpore(c);
        redde;
    }
    s.quadrum = (i32*)piscina_allocare_ordinatum(c->piscina,
        (memoriae_index)CAPACITAS * magnitudo(i32), VIII);
    CREDO_NECESSE(s.quadrum != NIHIL);
    tabula = _tabulam(c, IV, IV);

    CREDO_GRADUS("quadrum primum integrum, post alterum amissa");
    copia = pictrix_copiam_creare(s.pictrix, "trunci",
        PICTRIX_COPIA_PARAMETRORUM, octeti, magnitudo(octeti), VERUM);
    CREDO_INAEQUALITAS_I32(copia.ansa, ZEPHYRUM);
    CREDO_VERUM(pictrix_quadrum_incipere(s.pictrix, COLOR_FUNDI));
    CREDO_VERUM(pictrix_praesentare(s.pictrix));
    CREDO_AEQUALIS_I32(pictrix_amissa(s.pictrix),
        PICTRIX_AMISSIO_NULLA);
    CREDO_VERUM(pictrix_quadrum_incipere(s.pictrix, COLOR_FUNDI));
    CREDO_FALSUM(pictrix_praesentare(s.pictrix));
    CREDO_AEQUALIS_I32(pictrix_amissa(s.pictrix),
        PICTRIX_AMISSIO_FICTA);

    CREDO_GRADUS("amissa manet: nihil pingitur, relegitur, renovatur");
    CREDO_FALSUM(pictrix_quadrum_incipere(s.pictrix, COLOR_FUNDI));
    CREDO_FALSUM(pictrix_tabulam_pingere(s.pictrix, &tabula, VERUM));
    CREDO_FALSUM(_relegere(&s));
    CREDO_FALSUM(pictrix_copiam_renovare(s.pictrix, copia, octeti,
        magnitudo(octeti)));
    CREDO_FALSUM(pictrix_praesentare(s.pictrix));
    CREDO_AEQUALIS_I32(pictrix_amissa(s.pictrix),
        PICTRIX_AMISSIO_FICTA);

    CREDO_GRADUS("nihil creatur, error numeratur");
    errores = pictrix_errores(s.pictrix);
    CREDO_AEQUALIS_I32(pictrix_copiam_creare(s.pictrix, "nova",
        PICTRIX_COPIA_VERTICUM, octeti, magnitudo(octeti),
        FALSUM).ansa, ZEPHYRUM);
    CREDO_AEQUALIS_I32(pictrix_texturam_creare(s.pictrix, "nova", II,
        II, PICTRIX_TEXTURA_RGBA8, FALSUM, pixela).ansa, ZEPHYRUM);
    CREDO_AEQUALIS_I32(pictrix_metam_creare(s.pictrix, "nova", II, II,
        PICTRIX_META_RGBA8).ansa, ZEPHYRUM);
    CREDO_AEQUALIS_I32(pictrix_apparatum_creare(s.pictrix, NIHIL).ansa,
        ZEPHYRUM);
    CREDO_AEQUALIS_I32(pictrix_errores(s.pictrix), errores + IV);

    CREDO_GRADUS("solvere licet; nihil effluit");
    CREDO_AEQUALIS_I32(pictrix_res_vivae(s.pictrix), I);
    pictrix_copiam_solvere(s.pictrix, copia);
    CREDO_AEQUALIS_I32(pictrix_res_vivae(s.pictrix), ZEPHYRUM);

    CREDO_GRADUS("in loco refecta: ansa vetus negatur, nova valet");
    CREDO_FALSUM(pictrix_restituere(NIHIL));
    CREDO_VERUM(pictrix_restituere(s.pictrix));
    CREDO_AEQUALIS_I32(pictrix_amissa(s.pictrix),
        PICTRIX_AMISSIO_NULLA);
    CREDO_VERUM(pictrix_restituere(s.pictrix));
    nova = pictrix_copiam_creare(s.pictrix, "nova",
        PICTRIX_COPIA_PARAMETRORUM, octeti, magnitudo(octeti), VERUM);
    CREDO_INAEQUALITAS_I32(nova.ansa, ZEPHYRUM);
    CREDO_INAEQUALITAS_I32(nova.ansa, copia.ansa);
    CREDO_FALSUM(pictrix_copiam_renovare(s.pictrix, copia, octeti,
        magnitudo(octeti)));
    CREDO_VERUM(pictrix_copiam_renovare(s.pictrix, nova, octeti,
        magnitudo(octeti)));
    CREDO_VERUM(pictrix_quadrum_incipere(s.pictrix, COLOR_FUNDI));
    CREDO_VERUM(pictrix_tabulam_pingere(s.pictrix, &tabula, FALSUM));
    CREDO_VERUM(_relegere(&s));
    CREDO_VERUM(pictrix_praesentare(s.pictrix));

    CREDO_GRADUS("iterum amissa rebus vivis; refecta, res solutae");
    CREDO_VERUM(pictrix_quadrum_incipere(s.pictrix, COLOR_FUNDI));
    CREDO_FALSUM(pictrix_praesentare(s.pictrix));
    CREDO_VERUM(pictrix_restituere(s.pictrix));
    CREDO_AEQUALIS_I32(pictrix_res_vivae(s.pictrix), ZEPHYRUM);
    per (k = ZEPHYRUM; k < V; k++)
    {
        CREDO_VERUM(pictrix_quadrum_incipere(s.pictrix, COLOR_FUNDI));
        CREDO_VERUM(_relegere(&s));
        CREDO_VERUM(pictrix_praesentare(s.pictrix));
    }
    _scaenam_claudere(&s);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "conditi", _sectio_conditi, NIHIL, NIHIL, NIHIL, NIHIL },
    { "vacua", _sectio_vacua, NIHIL, NIHIL, NIHIL, NIHIL },
    { "purgatio", _sectio_purgatio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "tabula", _sectio_tabula, NIHIL, NIHIL, NIHIL, NIHIL },
    { "mixtio", _sectio_mixtio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "magnitudo", _sectio_magnitudo, NIHIL, NIHIL, NIHIL, NIHIL },
    { "cyclus", _sectio_cyclus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "res", _sectio_res, NIHIL, NIHIL, NIHIL, NIHIL },
    { "relictae", _sectio_relictae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "pictio", _sectio_pictio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "textura", _sectio_textura, NIHIL, NIHIL, NIHIL, NIHIL },
    { "profunditas", _sectio_profunditas, NIHIL, NIHIL, NIHIL, NIHIL },
    { "umbrator", _sectio_umbrator, NIHIL, NIHIL, NIHIL, NIHIL },
    { "horologia", _sectio_horologia, NIHIL, NIHIL, NIHIL, NIHIL },
    { "visus", _sectio_visus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "meta", _sectio_meta, NIHIL, NIHIL, NIHIL, NIHIL },
    { "sine_colore", _sectio_sine_colore, NIHIL, NIHIL, NIHIL,
      NIHIL },
    { "instantiae", _sectio_instantiae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "dilata", _sectio_dilata, NIHIL, NIHIL, NIHIL, NIHIL },
    { "meta_fixa", _sectio_meta_fixa, NIHIL, NIHIL, NIHIL, NIHIL },
    { "amissa", _sectio_amissa, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("pictrix", SECTIONES);
}
