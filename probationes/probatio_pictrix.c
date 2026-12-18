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
#include "pictrix.h"
#include "credo.h"
#include <stdio.h>
#include <string.h>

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

/* FALSUM = pictrix hic corpus non habet */
interior b32
_scaenam (
    CredoContextus* c,
            Scaena* s)
{
    PictrixOptiones optiones;

    memset(s, ZEPHYRUM, magnitudo(*s));
    memset(&optiones, ZEPHYRUM, magnitudo(optiones));
    optiones.mollis     = VERUM;
    optiones.vigil      = VERUM;
    optiones.sine_mora  = VERUM;
    s->fenestra         = _fenestram(c, FENESTRA_LATA, FENESTRA_ALTA);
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

/* scaena creari non potuit: in Windows culpa, alibi pactum corporis
 * vacui (sectio sine assertione VACUA et fracta numeratur) */
interior vacuum
_sine_corpore (
    CredoContextus* c)
{
    (vacuum)c;
    CREDO_GRADUS("pictrix hic corpus non habet");
#ifdef _WIN32
    CREDO_CULPA("pictrix in Windows creari debet");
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

hic_manens constans CredoSectio SECTIONES[] = {
    { "vacua", _sectio_vacua, NIHIL, NIHIL, NIHIL, NIHIL },
    { "purgatio", _sectio_purgatio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "tabula", _sectio_tabula, NIHIL, NIHIL, NIHIL, NIHIL },
    { "mixtio", _sectio_mixtio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "magnitudo", _sectio_magnitudo, NIHIL, NIHIL, NIHIL, NIHIL },
    { "cyclus", _sectio_cyclus, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("pictrix", SECTIONES);
}
