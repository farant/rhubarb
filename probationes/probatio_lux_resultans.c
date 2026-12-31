/* probatio_lux_resultans.c - cellae et lux semel computata
 * (lux_cellae.h, lux_memoria.h). Capsa clausa: exitus notus est */
#include "latina.h"
#include "lux_cellae.h"
#include "lux_memoria.h"
#include "statua_structor.h"
#include "credo.h"
#include <math.h>
#include <string.h>

#define LATUS 4.0f

/* parietes sex crassi circa [0, 4]^3, colores octeti; foramen: tectum
 * deest */
interior LuxCellae*
_capsa (
    Piscina* piscina,
        f32  color,
        b32  foramen)
{
          StatuaStructor* s = statua_structor_creare(piscina);
                     s32  m = statua_structor_materia(s, color, color,
                         color, FALSUM);
                     f32  a = LATUS + 1.0f;
                  Statua* statua;
      StereometriaMatrix* matrices;
            StatuaLocata  l;
                 LuxArca  arca;
                     i32  k;

    statua_structor_capsa(s, m, stereometria_vector(2.0f, -0.5f, 2.0f),
        stereometria_vector(a, 0.5f, a));
    si (!foramen)
    {
        statua_structor_capsa(s, m, stereometria_vector(2.0f, LATUS,
            2.0f), stereometria_vector(a, 0.5f, a));
    }
    statua_structor_capsa(s, m, stereometria_vector(-0.25f, 0.0f, 2.0f),
        stereometria_vector(0.5f, LATUS, a));
    statua_structor_capsa(s, m, stereometria_vector(LATUS + 0.25f, 0.0f,
        2.0f), stereometria_vector(0.5f, LATUS, a));
    statua_structor_capsa(s, m, stereometria_vector(2.0f, 0.0f, -0.25f),
        stereometria_vector(a, LATUS, 0.5f));
    statua_structor_capsa(s, m, stereometria_vector(2.0f, 0.0f, LATUS
        + 0.25f), stereometria_vector(a, LATUS, 0.5f));
    statua    = statua_structor_finire(s);
    matrices  = (StereometriaMatrix*)piscina_allocare_ordinatum(piscina,
        statua->nodorum * magnitudo(StereometriaMatrix), VIII);
    statua_positura(statua, -I, 0.0f, matrices);
    memset(&l, ZEPHYRUM, magnitudo(l));
    l.statua    = statua;
    l.matrices  = matrices;
    l.locatio   = stereometria_identitas();
    arca.latus  = 0.25f;
    per (k = ZEPHYRUM; k < III; k++)
    {
        arca.cortex[k]   = 0.0f;
        arca.minimum[k]  = -0.5f;
        arca.maximum[k]  = LATUS + 0.5f;
        arca.intimum[k]  = 2.1f;
    }
    redde lux_cellas_struere(piscina, &l, I, &arca);
}

interior vacuum
_reticulum (
    LuxReticulum* r)
{
    hic_manens constans f32 IMUM[III]    = { 0.0f, 0.0f, 0.0f };
    hic_manens constans f32 SUMMUM[III]  = { LATUS, LATUS, LATUS };

    lux_reticulum_ponere(IMUM, SUMMUM, 0.5f, r);
}

interior vacuum
_sectio_cellae (
    CredoContextus* c)
{
    hic_manens constans f32 MEDIUM[III] = { 2.1f, 2.1f, 2.1f };
    hic_manens constans f32 DEXTER[III] = { 1.0f, 0.0f, 0.0f };
    hic_manens constans f32 SURSUM[III] = { 0.0f, 1.0f, 0.0f };
      LuxCellae* clausae = _capsa(c->piscina, 128.0f, FALSUM);
      LuxCellae* apertae = _capsa(c->piscina, 128.0f, VERUM);
       LuxIctus  ictus;

    CREDO_NON_NIHIL(clausae);
    CREDO_NON_NIHIL(apertae);
    CREDO_GRADUS("radius parietem ferit, via vera, facies contra");
    CREDO_VERUM(lux_cellas_radius(clausae, MEDIUM, DEXTER, 100.0f,
        &ictus) == LUX_RADIUS_ICTUS);
    CREDO_VERUM(ictus.via > 1.85f && ictus.via < 1.95f);
    CREDO_AEQUALIS_I32(ictus.facies, I);
    CREDO_VERUM(lux_cellas_radius(clausae, MEDIUM, DEXTER, 1.0f,
        &ictus) == LUX_RADIUS_LIBER);
    CREDO_GRADUS("foramen: foras");
    CREDO_VERUM(lux_cellas_radius(apertae, MEDIUM, SURSUM, 100.0f,
        &ictus) == LUX_RADIUS_FORAS);
    CREDO_GRADUS("color: medium cinereum linearis");
    CREDO_VERUM(clausae->albedo[ictus.cella * III] > 0.15f
        && clausae->albedo[ictus.cella * III] < 0.6f);
    CREDO_FALSUM(lux_cella_plena(clausae, MEDIUM));
    CREDO_NIHIL(lux_cellas_struere(c->piscina, NIHIL, I, NIHIL));
}

/* lux ad pavimentum medium, normalis sursum */
interior f32
_ad_solum (
    constans LuxReticulum* r,
             constans f32* numeri)
{
    hic_manens constans f32 LOCUS[III]   = { 2.0f, 0.02f, 2.0f };
    hic_manens constans f32 SURSUM[III]  = { 0.0f, 1.0f, 0.0f };
                        f32 color[III];

    lux_reticulum_legere(r, NIHIL, numeri, LOCUS, SURSUM, color);
    redde color[I];
}

interior vacuum
_sectio_memoria (
    CredoContextus* c)
{
       LuxCellae* clausae  = _capsa(c->piscina, 128.0f, FALSUM);
       LuxCellae* apertae  = _capsa(c->piscina, 220.0f, VERUM);
       LuxCellae* nigrae   = _capsa(c->piscina, 0.0f, VERUM);
    LuxReticulum  r;
      LuxPetitio  p;
      LuxColores  colores;
      LuxMemoria* m;
             f32* a;
             f32* b;
             i32  numeri;
             i32  k;
             f32  una;
             b32  bene;

    _reticulum(&r);
    CREDO_AEQUALIS_I32(r.numeri[ZEPHYRUM], VIII);
    numeri  = VIII * VIII * VIII * LUX_MEMORIAE_NUMERI;
    a       = (f32*)piscina_allocare_ordinatum(c->piscina, numeri * IV,
        VIII);
    b       = (f32*)piscina_allocare_ordinatum(c->piscina, numeri * IV,
        VIII);
    memset(&p, ZEPHYRUM, magnitudo(p));
    memset(&colores, ZEPHYRUM, magnitudo(colores));

    CREDO_GRADUS("caelum: nihil intrat si clausum");
    m = lux_memoriam_creare(c->piscina, clausae, &r, &p);
    CREDO_NON_NIHIL(m);
    colores.caelum[I] = 1.0f;
    lux_memoriam_summare(m, &colores, a);
    CREDO_VERUM(_ad_solum(&r, a) == 0.0f);

    /* parietes nigri, tectum apertum: factor figurae quadrati lateris
     * 4 ad distantiam 4 supra medium: 0.2395 */
    CREDO_GRADUS("caelum per tectum: factor figurae notus");
    m = lux_memoriam_creare(c->piscina, nigrae, &r, &p);
    lux_memoriam_summare(m, &colores, a);
    una = _ad_solum(&r, a);
    CREDO_VERUM(una > 0.20f && una < 0.28f);
    CREDO_GRADUS("parietes clari plus reddunt");
    m = lux_memoriam_creare(c->piscina, apertae, &r, &p);
    lux_memoriam_summare(m, &colores, b);
    CREDO_VERUM(_ad_solum(&r, b) > una * 1.1f);

    CREDO_GRADUS("focus: linearis in colore; numquam negativa");
    p.focorum = I;
    p.foci[ZEPHYRUM].locus[ZEPHYRUM] = 1.0f;
    p.foci[ZEPHYRUM].locus[I] = 1.5f;
    p.foci[ZEPHYRUM].locus[II] = 1.0f;
    p.foci[ZEPHYRUM].radius = 8.0f;
    m = lux_memoriam_creare(c->piscina, clausae, &r, &p);
    memset(&colores, ZEPHYRUM, magnitudo(colores));
    colores.foci[ZEPHYRUM][I] = 1.0f;
    lux_memoriam_summare(m, &colores, a);
    colores.foci[ZEPHYRUM][I] = 2.0f;
    lux_memoriam_summare(m, &colores, b);
    una = _ad_solum(&r, a);
    CREDO_VERUM(una > 0.0f);
    CREDO_VERUM(fabs((f64)(_ad_solum(&r, b) - 2.0f * una)) < 1.0e-4);
    bene = VERUM;
    per (k = ZEPHYRUM; k < numeri; k += IV)
    {
        f32 v = (f32)sqrt((f64)(b[k + I] * b[k + I]
            + b[k + II] * b[k + II] + b[k + III] * b[k + III]));

        bene = bene && b[k] >= 0.0f && v <= b[k] * 1.001f + 1.0e-6f;
    }
    CREDO_VERUM(bene);

    CREDO_GRADUS("renovatio eodem loco idem dat");
    CREDO_VERUM(lux_memoriam_focum_renovare(m, ZEPHYRUM, p.foci, III));
    lux_memoriam_summare(m, &colores, a);
    CREDO_VERUM(memcmp(a, b, numeri * IV) == ZEPHYRUM);
    CREDO_FALSUM(lux_memoriam_focum_renovare(m, I, p.foci, III));
}

/* quaesitio brevis idem dat quod plena: proximus, par index minor */
interior vacuum
_sectio_proximi (
    CredoContextus* c)
{
    hic_manens constans f32 IMUM[III]    = { 0.0f, 0.0f, 0.0f };
    hic_manens constans f32 SUMMUM[III]  = { 5.0f, 3.0f, 7.0f };
                  LuxCellae cellae;
               LuxReticulum r;
                        i32 semen = 7u;
                        i32 omnes;
                        i32 gradus;
                        i32 k;
                        i32 i;
                        i32 j;

    memset(&cellae, ZEPHYRUM, magnitudo(cellae));
    cellae.numeri[ZEPHYRUM]  = XX;
    cellae.numeri[I]         = XII;
    cellae.numeri[II]        = 28u;
    cellae.latus             = 0.25f;
    omnes = cellae.numeri[ZEPHYRUM] * cellae.numeri[I]
        * cellae.numeri[II];
    cellae.plenae = (i8*)piscina_allocare(c->piscina, omnes);
    lux_reticulum_ponere(IMUM, SUMMUM, 0.5f, &r);
    per (gradus = ZEPHYRUM; gradus < IV; gradus++)
    {
        /* pars plena: 50, 90, 99, 100 per centum */
        hic_manens constans i32 PARTES[IV] = { 50u, 90u, 99u, 100u };
          i32 numeri = r.numeri[ZEPHYRUM] * r.numeri[I] * r.numeri[II];
          i32* p = (i32*)piscina_allocare_ordinatum(c->piscina,
              numeri * magnitudo(i32), IV);
          i32  validi;
          i32  veri     = ZEPHYRUM;
          i32  errores  = ZEPHYRUM;
           i8* solidi   = (i8*)piscina_allocare(c->piscina, numeri);

        per (k = ZEPHYRUM; k < omnes; k++)
        {
            semen             = semen * 1664525u + 1013904223u;
            cellae.plenae[k]  = (i8)((semen >> XVI) % C
                < PARTES[gradus]);
        }
        validi = lux_reticulum_proximos(&cellae, &r, p);
        per (k = ZEPHYRUM; k < numeri; k++)
        {
            f32 q[III];

            per (j = ZEPHYRUM; j < III; j++)
            {
                i32 u = j == ZEPHYRUM ? k % r.numeri[ZEPHYRUM]
                    : j == I ? k / r.numeri[ZEPHYRUM] % r.numeri[I]
                    : k / (r.numeri[ZEPHYRUM] * r.numeri[I]);

                q[j] = r.origo[j] + r.spatium * (f32)u;
            }
            solidi[k]  = (i8)lux_cella_plena(&cellae, q);
            veri       += solidi[k] ? ZEPHYRUM : I;
        }
        CREDO_AEQUALIS_I32(validi, veri);
        per (k = ZEPHYRUM; k < numeri && veri > ZEPHYRUM; k++)
        {
            i32 optimus  = k;
            i32 minima   = 0xFFFFFFFFu;

            per (i = ZEPHYRUM; i < numeri && solidi[k]; i++)
            {
                s32 x = (s32)(i % r.numeri[ZEPHYRUM])
                    - (s32)(k % r.numeri[ZEPHYRUM]);
                s32 y = (s32)(i / r.numeri[ZEPHYRUM] % r.numeri[I])
                    - (s32)(k / r.numeri[ZEPHYRUM] % r.numeri[I]);
                s32 z = (s32)(i / (r.numeri[ZEPHYRUM] * r.numeri[I]))
                    - (s32)(k / (r.numeri[ZEPHYRUM] * r.numeri[I]));
                i32 d = (i32)(x * x + y * y + z * z);

                si (!solidi[i] && d < minima)
                {
                    minima   = d;
                    optimus  = i;
                }
            }
            errores += p[k] == optimus ? ZEPHYRUM : I;
        }
        CREDO_AEQUALIS_I32(errores, ZEPHYRUM);
    }
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "cellae", _sectio_cellae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "proximi", _sectio_proximi, NIHIL, NIHIL, NIHIL, NIHIL },
    { "memoria", _sectio_memoria, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("lux_resultans", SECTIONES);
}
