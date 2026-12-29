/* probatio_statua_locatae.c - index scaenae (statua_locatae.h)
 *
 * Sectio 'pictura' exemplum MINIMUM est ludi sine terreno: statuae
 * duae structae, index unus, oculus, lux. Ubi pictrix corpus non
 * habet, index solus probatur. */

#include "latina.h"
#include "piscina.h"
#include "fenestra.h"
#include "pictrix.h"
#include "stereometria.h"
#include "statua.h"
#include "statua_structor.h"
#include "statua_pictrix.h"
#include "statua_locatae.h"
#include "credo.h"
#include <string.h>

#define LATA       160u
#define ALTA       96u
#define CAPACITAS  (3840u * 2160u)

interior StatuaLocata
_locata (
    constans Statua* statua,
                f32  x)
{
    StatuaLocata l;

    memset(&l, ZEPHYRUM, magnitudo(l));
    l.statua   = statua;
    l.locatio  = stereometria_translatio(stereometria_vector(x, 0.0f,
        0.0f));
    redde l;
}

interior vacuum
_sectio_index (
    CredoContextus* c)
{
     constans StatuaLocata* omnes;
     StatuaLocatarumNumeri  n;
             StatuaLocatae* l;
              StatuaLocata* spatium;
              StatuaLocata  series[III];
                       i32  concessae;
                       i32  numerus;
                       i32  k;

    CREDO_GRADUS("argumenta prava");
    CREDO_NIHIL(statua_locatae_creare(NIHIL, X));
    CREDO_NIHIL(statua_locatae_creare(c->piscina, ZEPHYRUM));
    CREDO_NIHIL(statua_locatae_spatium(NIHIL, I, &concessae));
    CREDO_AEQUALIS_I32(concessae, ZEPHYRUM);
    CREDO_NIHIL(statua_locatae_omnes(NIHIL, &numerus));
    CREDO_AEQUALIS_I32(numerus, ZEPHYRUM);
    CREDO_AEQUALIS_I32(statua_locatae_parare(NIHIL, NIHIL), ZEPHYRUM);
    statua_locatae_vacare(NIHIL);

    l = statua_locatae_creare(c->piscina, V);
    CREDO_NECESSE(l != NIHIL);
    per (k = ZEPHYRUM; k < III; k++)
    {
        series[k] = _locata(NIHIL, (f32)k);
    }

    CREDO_GRADUS("ordo additionis servatur");
    CREDO_VERUM(statua_locatae_addere(l, &series[II]));
    CREDO_AEQUALIS_I32(statua_locatae_seriem_addere(l, series, II), II);
    omnes = statua_locatae_omnes(l, &numerus);
    CREDO_AEQUALIS_I32(numerus, III);
    CREDO_VERUM(omnes[ZEPHYRUM].locatio.e[XII] == 2.0f);
    CREDO_VERUM(omnes[I].locatio.e[XII] == 0.0f);
    CREDO_VERUM(omnes[II].locatio.e[XII] == 1.0f);

    CREDO_GRADUS("spatium: sine captura nihil additum");
    spatium = statua_locatae_spatium(l, X, &concessae);
    CREDO_AEQUALIS_I32(concessae, II);
    CREDO_NECESSE(spatium != NIHIL);
    spatium[ZEPHYRUM] = _locata(NIHIL, 7.0f);
    (vacuum)statua_locatae_omnes(l, &numerus);
    CREDO_AEQUALIS_I32(numerus, III);
    CREDO_AEQUALIS_I32(statua_locatae_capere(l, I), I);
    omnes = statua_locatae_omnes(l, &numerus);
    CREDO_AEQUALIS_I32(numerus, IV);
    CREDO_VERUM(omnes[III].locatio.e[XII] == 7.0f);

    CREDO_GRADUS("index plenus: omissae numerantur");
    CREDO_AEQUALIS_I32(statua_locatae_seriem_addere(l, series, III), I);
    CREDO_FALSUM(statua_locatae_addere(l, series));
    CREDO_NIHIL(statua_locatae_spatium(l, I, &concessae));
    CREDO_AEQUALIS_I32(concessae, ZEPHYRUM);
    CREDO_AEQUALIS_I32(statua_locatae_capere(l, X), ZEPHYRUM);
    statua_locatae_numeri(l, &n);
    CREDO_AEQUALIS_I32(n.capacitas, V);
    CREDO_AEQUALIS_I32(n.numerus, V);
    CREDO_AEQUALIS_I32(n.omissae, III);

    CREDO_GRADUS("quadrum novum: vacuus, summae manent");
    statua_locatae_vacare(l);
    CREDO_VERUM(statua_locatae_addere(l, series));
    statua_locatae_numeri(l, &n);
    CREDO_AEQUALIS_I32(n.numerus, I);
    CREDO_AEQUALIS_I32(n.maximus, V);
    CREDO_AEQUALIS_I32(n.omissae, III);
}

interior StereometriaMatrix*
_matrices (
     CredoContextus* c,
    constans Statua* statua)
{
    StereometriaMatrix* m
        = (StereometriaMatrix*)piscina_allocare_ordinatum(c->piscina,
              statua->nodorum * magnitudo(StereometriaMatrix), VIII);

    statua_positura(statua, -I, 0.0f, m);
    redde m;
}

/* solum quadratum lateris XVI in y nulla */
interior Statua*
_solum_struere (
    CredoContextus* c)
{
        StatuaStructor* s = statua_structor_creare(c->piscina);
                   s32  m = statua_structor_materia(s, 200.0f, 200.0f,
                       200.0f, FALSUM);
    StereometriaVector a      = stereometria_vector(-8.0f, 0.0f, -8.0f);
    StereometriaVector b      = stereometria_vector(8.0f, 0.0f, -8.0f);
    StereometriaVector d      = stereometria_vector(8.0f, 0.0f, 8.0f);
    StereometriaVector e      = stereometria_vector(-8.0f, 0.0f, 8.0f);
    StereometriaVector intus  = stereometria_vector(0.0f, -1.0f, 0.0f);

    statua_structor_triangulum(s, m, a, b, d, intus, NIHIL);
    statua_structor_triangulum(s, m, a, d, e, intus, NIHIL);
    redde statua_structor_finire(s);
}

interior Statua*
_glebam_struere (
    CredoContextus* c)
{
    StatuaStructor* s = statua_structor_creare(c->piscina);
               s32  m = statua_structor_materia(s, 220.0f, 60.0f,
                   40.0f, FALSUM);

    statua_structor_gleba(s, m, stereometria_vector(0.0f, 1.5f, 0.0f),
        stereometria_vector(1.0f, 1.0f, 1.0f), 0.0f, I);
    redde statua_structor_finire(s);
}

/* quadrum unum pingit et in 'pixela' relegit */
interior b32
_quadrum (
                Pictrix* pictrix,
          StatuaPictrix* sp,
          StatuaLocatae* l,
    StatuaPictrixNumeri* numeri,
                    i32* pixela)
{
    StatuaPictrixLux lux = statua_pictrix_lux_ordinaria();
        StatuaOculus o;
                 i32 latitudo;
                 i32 altitudo;
                 b32 bene;

    memset(&o, ZEPHYRUM, magnitudo(o));
    o.locus                 = stereometria_vector(0.0f, 5.0f, 8.0f);
    o.inclinatio            = 30.0f;
    o.campus                = 60.0f;
    o.prope                 = 0.1f;
    o.illuminatum           = VERUM;
    o.lux                   = stereometria_vector(1.0f, 1.0f, 0.2f);
    lux.umbrarum_distantia  = 20.0f;
    si (!pictrix_quadrum_incipere(pictrix, 0xFFFFFFFFu))
    {
        redde FALSUM;
    }
    bene = statua_locatae_parare(l, sp) == ZEPHYRUM
        && statua_locatae_scaenam_pingere(l, sp, &o, ZEPHYRUM,
               ZEPHYRUM, LATA, ALTA, &lux, numeri);
    bene = pictrix_quadrum_legere(pictrix, pixela, CAPACITAS,
        &latitudo, &altitudo) && bene;
    redde pictrix_praesentare(pictrix) && bene
        && latitudo >= LATA && altitudo >= ALTA;
}

interior vacuum
_sectio_pictura (
    CredoContextus* c)
{
    FenestraConfiguratio  configuratio;
         PictrixOptiones  optiones;
     StatuaPictrixNumeri  sola;
     StatuaPictrixNumeri  ambae;
                Fenestra* fenestra;
                 Pictrix* pictrix = NIHIL;
           StatuaPictrix* sp;
           StatuaLocatae* l;
                  Statua* solum;
                  Statua* gleba;
            StatuaLocata  locata;
                     i32* prius;
                     i32* postea;
                     i32  mutata = ZEPHYRUM;
                     i32  k;

    memset(&configuratio, ZEPHYRUM, magnitudo(configuratio));
    memset(&optiones, ZEPHYRUM, magnitudo(optiones));
    configuratio.titulus   = "probatio_statua_locatae";
    configuratio.latitudo  = LATA;
    configuratio.altitudo  = ALTA;
    configuratio.vexilla   = FENESTRA_RETRO;
    optiones.mollis        = VERUM;
    optiones.sine_mora     = VERUM;
    fenestra               = fenestra_creare(c->piscina, &configuratio);
    si (fenestra)
    {
        pictrix = pictrix_creare(c->piscina, fenestra, &optiones);
    }
    si (!pictrix)
    {
        CREDO_GRADUS("pictrix hic corpus non habet");
#if defined(_WIN32) || defined(__APPLE__)
        CREDO_CULPA("pictrix in Windows et macOS creari debet");
#endif
        si (fenestra)
        {
            fenestra_destruere(fenestra);
        }
        redde;
    }
    sp     = statua_pictrix_creare(c->piscina, pictrix, C);
    l      = statua_locatae_creare(c->piscina, X);
    solum  = _solum_struere(c);
    gleba  = _glebam_struere(c);
    prius   = (i32*)piscina_allocare_ordinatum(c->piscina,
        (memoriae_index)CAPACITAS * magnitudo(i32), VIII);
    postea  = (i32*)piscina_allocare_ordinatum(c->piscina,
        (memoriae_index)CAPACITAS * magnitudo(i32), VIII);
    CREDO_NECESSE(sp && l && solum && gleba && prius && postea);

    CREDO_GRADUS("quadrum primum: solum");
    locata           = _locata(solum, 0.0f);
    locata.matrices  = _matrices(c, solum);
    CREDO_VERUM(statua_locatae_addere(l, &locata));
    CREDO_VERUM(_quadrum(pictrix, sp, l, &sola, prius));
    CREDO_AEQUALIS_I32(sola.imparatae, ZEPHYRUM);
    CREDO_VERUM(sola.pictae > ZEPHYRUM);

    CREDO_GRADUS("quadrum alterum: gleba quoque, cum umbra");
    statua_locatae_vacare(l);
    CREDO_VERUM(statua_locatae_addere(l, &locata));
    locata           = _locata(gleba, 0.0f);
    locata.matrices  = _matrices(c, gleba);
    CREDO_VERUM(statua_locatae_addere(l, &locata));
    CREDO_VERUM(_quadrum(pictrix, sp, l, &ambae, postea));
    CREDO_AEQUALIS_I32(ambae.imparatae, ZEPHYRUM);
    CREDO_VERUM(ambae.pictiones > sola.pictiones);
    /* index idem umbras fert: ludus nihil aliud dedit */
    CREDO_VERUM(ambae.umbrantes > sola.umbrantes);
    per (k = ZEPHYRUM; k < LATA * ALTA; k++)
    {
        si (prius[k] != postea[k])
        {
            mutata++;
        }
    }
    CREDO_VERUM(mutata > C);

    CREDO_GRADUS("sphaerae suppletae: extra visum omittitur, data"
        " manet");
    {
              StatuaSphaera sua[I];
        StatuaPictrixNumeri n;

        sua[ZEPHYRUM].x       = 0.0f;
        sua[ZEPHYRUM].y       = 0.0f;
        sua[ZEPHYRUM].z       = 0.0f;
        sua[ZEPHYRUM].radius  = 1000.0f;
        locata.locatio = stereometria_translatio(
            stereometria_vector(500.0f, 0.0f, 0.0f));
        CREDO_VERUM(statua_locatae_addere(l, &locata));
        CREDO_VERUM(_quadrum(pictrix, sp, l, &n, prius));
        CREDO_VERUM(n.pictiones > ambae.pictiones);
        statua_locatae_sphaeras_supplere(l, sp);
        CREDO_VERUM(_quadrum(pictrix, sp, l, &n, prius));
        CREDO_AEQUALIS_I32(n.pictiones, ambae.pictiones);
        CREDO_VERUM(n.praeteritae > ZEPHYRUM);
        mutata = ZEPHYRUM;
        per (k = ZEPHYRUM; k < LATA * ALTA; k++)
        {
            mutata += prius[k] != postea[k] ? I : ZEPHYRUM;
        }
        CREDO_AEQUALIS_I32(mutata, ZEPHYRUM);
        statua_locatae_vacare(l);
        locata.sphaerae = sua;
        CREDO_VERUM(statua_locatae_addere(l, &locata));
        statua_locatae_sphaeras_supplere(l, sp);
        CREDO_VERUM(statua_locatae_omnes(l, NIHIL)->sphaerae == sua);
        statua_locatae_sphaeras_supplere(NIHIL, sp);
    }

    CREDO_GRADUS("index vacuus: caelum solum, sine errore");
    statua_locatae_vacare(l);
    CREDO_VERUM(_quadrum(pictrix, sp, l, &sola, postea));
    CREDO_AEQUALIS_I32(sola.pictiones, ZEPHYRUM);

    statua_pictrix_destruere(sp);
    CREDO_AEQUALIS_I32(pictrix_errores(pictrix), ZEPHYRUM);
    CREDO_AEQUALIS_I32(pictrix_destruere(pictrix), ZEPHYRUM);
    fenestra_destruere(fenestra);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "index", _sectio_index, NIHIL, NIHIL, NIHIL, NIHIL },
    { "pictura", _sectio_pictura, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("statua_locatae", SECTIONES);
}
