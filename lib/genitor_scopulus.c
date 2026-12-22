/* genitor_scopulus.c - vide genitor_scopulus.h */
#include "genitor_scopulus.h"
#include "genitor_saxum.h"
#include "granitum.h"
#include "granitum_iuncturae.h"
#include "polyhedrum.h"
#include "statua_structor.h"
#include "fixus.h"

#define PAR_LATITUDO    (GRANITUM_PARAMETRA)
#define PAR_LONGITUDO   (GRANITUM_PARAMETRA + I)
#define PAR_ALTITUDO    (GRANITUM_PARAMETRA + II)
#define PAR_EROSIO      (GRANITUM_PARAMETRA + III)
#define PAR_ROTUNDITAS  (GRANITUM_PARAMETRA + IV)
#define PAR_FRACTA      (GRANITUM_PARAMETRA + V)
#define PAR_OBLIQUITAS  (GRANITUM_PARAMETRA + VI)
#define PAR_FRAGMENTA   (GRANITUM_PARAMETRA + VII)
#define PAR_SEPULTURA   (GRANITUM_PARAMETRA + VIII)
#define PAR_TABULA      (GRANITUM_PARAMETRA + IX)
#define PROPRIA         X

#define MAXIMUM  GENITOR_SCOPULUS_LATUS_MAXIMUM

#define RIVUS_LOCI      311u
#define RIVUS_COLUMNAE  313u
#define RIVUS_FRACTI    317u

/* quantum columna deprimitur: pars ex distantia a medio, pars
 * fortuita (summa ultra I: erosio plena oras ad humum deterit) */
#define PONDUS_ORAE     0.6f
#define PONDUS_FORTUNAE 0.7f

/* memoria temporaria cellulae unius (reticulum et tabulae) */
#define PISCINA_CELLULAE  ((memoriae_index)IV * MXXIV * MXXIV)

hic_manens constans GenitorParametrum PARAMETRA_SCOPULI[PROPRIA] = {
    { "latitudo", "blocks along joint set A", 1.0f, 5.0f, 3.0f, 1.0f },
    { "longitudo", "blocks along joint set B", 1.0f, 5.0f, 3.0f, 1.0f },
    { "altitudo", "blocks high (sheets)", 1.0f, 5.0f, 3.0f, 1.0f },
    { "erosio", "how far the columns are worn down",
        0.0f, 1.0f, 0.5f, 0.05f },
    { "rotunditas", "roundness of each block (joint grooves)",
        0.0f, 1.0f, 0.15f, 0.05f },
    { "fracta", "share of blocks with a broken corner",
        0.0f, 1.0f, 0.3f, 0.05f },
    { "obliquitas", "skew of block faces", 0.0f, 1.0f, 0.2f, 0.05f },
    { "fragmenta", "edge chips per block", 0.0f, 8.0f, 2.0f, 1.0f },
    { "sepultura", "share of the bottom sheet below ground",
        0.0f, 0.9f, 0.2f, 0.05f },
    { "tabula", "texture per block: 0 = 64 px .. 3 = 512 px",
        0.0f, 3.0f, 1.0f, 1.0f }
};

interior s32
_numerus (
    f32 valor,
    s32 imus,
    s32 summus)
{
    s32 n = valor < 0.0f ? ZEPHYRUM : (s32)(valor + 0.5f);

    redde fixus_coge(n, imus, summus);
}

interior f32
_absolutum (
    f32 v)
{
    redde v < 0.0f ? -v : v;
}

s32
genitor_scopulus_columna (
    constans f32* valores,
             i32  semen,
             s32  a,
             s32  b)
{
    s32 lata;
    s32 longa;
    s32 alta;
    f32 erosio;
    f32 ora_a;
    f32 ora_b;
    f32 ora;
    f32 fortuna;
    f32 damnum;
    s32 h;

    si (!valores)
    {
        redde ZEPHYRUM;
    }
    lata   = _numerus(valores[PAR_LATITUDO], I, MAXIMUM);
    longa  = _numerus(valores[PAR_LONGITUDO], I, MAXIMUM);
    alta   = _numerus(valores[PAR_ALTITUDO], I, MAXIMUM);
    si (a < ZEPHYRUM || b < ZEPHYRUM || a >= lata || b >= longa)
    {
        redde ZEPHYRUM;
    }
    erosio = valores[PAR_EROSIO];
    erosio = !(erosio > 0.0f) ? 0.0f : erosio > 1.0f ? 1.0f : erosio;
    /* distantia a medio, 0 in medio .. I in ora (columna una: 0) */
    ora_a = lata > I ? _absolutum((f32)a - (f32)(lata - I) * 0.5f)
        / ((f32)(lata - I) * 0.5f) : 0.0f;
    ora_b = longa > I ? _absolutum((f32)b - (f32)(longa - I) * 0.5f)
        / ((f32)(longa - I) * 0.5f) : 0.0f;
    ora      = ora_a > ora_b ? ora_a : ora_b;
    fortuna  = (f32)fixus_fortuitum((i32)(a * VII + b), RIVUS_COLUMNAE,
        semen) / (f32)FIXUS_UNUM;
    damnum = erosio * (f32)alta * (PONDUS_ORAE * ora
        + PONDUS_FORTUNAE * fortuna);
    h = alta - (s32)(damnum + 0.5f);
    /* columna media numquam tota perit: scopulus aliquid est */
    si (h < I && a == (lata - I) / II && b == (longa - I) / II)
    {
        h = I;
    }
    redde h < ZEPHYRUM ? ZEPHYRUM : h;
}

interior Statua*
_gignere (
    constans GenitorPetitio* petitio,
                    Piscina* piscina)
{
           constans f32* v = petitio->valores;
         StatuaStructor* s = statua_structor_creare(piscina);
                Piscina* temporaria;
      GranitumIuncturae  iuncturae;
       PolyhedrumPlanum  plana[VI];
    GenitorSaxumCellula  c;
       GenitorSaxumRete  rete;
     StereometriaVector  primum;
     StereometriaVector  ultimum;
     StereometriaVector  origo;
                    s32  columnae[MAXIMUM][MAXIMUM];
                    s32  initium[GRANITUM_IUNCTURAE_ORDINES];
                    s32  indices[GRANITUM_IUNCTURAE_ORDINES];
                    s32  lata;
                    s32  longa;
                    s32  a;
                    s32  b;
                    s32  l;
                    f32  sepultura;
                    i32  semen     = petitio->semen;
                    i32  structae  = ZEPHYRUM;
                    i32  aperta;
                    s32  fortuna;
                    i32  k;

    si (!s || !granitum_iuncturae_parare(v, ZEPHYRUM, &iuncturae))
    {
        redde NIHIL;
    }
    lata   = _numerus(v[PAR_LATITUDO], I, MAXIMUM);
    longa  = _numerus(v[PAR_LONGITUDO], I, MAXIMUM);
    per (a = ZEPHYRUM; a < MAXIMUM; a++)
    {
        per (b = ZEPHYRUM; b < MAXIMUM; b++)
        {
            columnae[a][b] = genitor_scopulus_columna(v, semen, a, b);
        }
    }
    /* semen locum acervi in petra eligit */
    initium[ZEPHYRUM] = (s32)(fixus_dispersio(semen, I, RIVUS_LOCI)
        & 63u) - XXXII;
    initium[I] = (s32)(fixus_dispersio(semen, II, RIVUS_LOCI) & 63u)
        - XXXII;
    initium[II] = (s32)(fixus_dispersio(semen, III, RIVUS_LOCI) & 7u);
    /* origo: medium vestigii, et humus intra crustam imam */
    primum = granitum_iuncturae_centrum(&iuncturae, initium);
    indices[ZEPHYRUM] = initium[ZEPHYRUM] + lata - I;
    indices[I] = initium[I] + longa - I;
    indices[II] = initium[II];
    ultimum = granitum_iuncturae_centrum(&iuncturae, indices);
    granitum_iuncturae_plana(&iuncturae, initium, plana);
    sepultura = v[PAR_SEPULTURA];
    sepultura = !(sepultura > 0.0f) ? 0.0f
        : sepultura > 0.9f ? 0.9f : sepultura;
    origo.x = (primum.x + ultimum.x) * 0.5f;
    origo.z = (primum.z + ultimum.z) * 0.5f;
    /* planum inferius crustae: normalis deorsum, ergo y = -distantia;
     * superius y = distantia */
    origo.y = -plana[IV].distantia + sepultura
        * (plana[V].distantia + plana[IV].distantia);

    temporaria = piscina_generare_dynamicum("genitor_scopulus",
        PISCINA_CELLULAE);
    si (!temporaria)
    {
        redde NIHIL;
    }
    c.valores     = v;
    c.mensura     = 1.0f;
    c.obliquitas  = v[PAR_OBLIQUITAS];
    c.fracturae   = ZEPHYRUM;
    c.fragmenta   = _numerus(v[PAR_FRAGMENTA], ZEPHYRUM, VIII);
    c.tabula      = _numerus(v[PAR_TABULA], ZEPHYRUM, III);
    per (a = ZEPHYRUM; a < lata; a++)
    {
        per (b = ZEPHYRUM; b < longa; b++)
        {
            per (l = ZEPHYRUM; l < columnae[a][b]; l++)
            {
                    PiscinaNotatio nota;
                StereometriaVector motus;
                StereometriaVector intus;

                /* latera vicinis tecta; latus imum humo tegitur */
                c.tecta = ZEPHYRUM;
                si (a > ZEPHYRUM && columnae[a - I][b] > l)
                {
                    c.tecta |= I;
                }
                si (a + I < lata && columnae[a + I][b] > l)
                {
                    c.tecta |= II;
                }
                si (b > ZEPHYRUM && columnae[a][b - I] > l)
                {
                    c.tecta |= IV;
                }
                si (b + I < longa && columnae[a][b + I] > l)
                {
                    c.tecta |= VIII;
                }
                c.tecta |= XVI;
                si (columnae[a][b] > l + I)
                {
                    c.tecta |= XXXII;
                }
                si (c.tecta == LXIII)
                {
                    perge;
                }
                c.indices[ZEPHYRUM]  = initium[ZEPHYRUM] + a;
                c.indices[I]         = initium[I] + b;
                c.indices[II]        = initium[II] + l;
                /* cellula apertior magis attrita: latera aperta
                 * (0 .. V) rotunditatem a 0.6 ad 1.4 ducunt */
                aperta = ZEPHYRUM;
                per (k = ZEPHYRUM; k < VI; k++)
                {
                    si (!(c.tecta & ((i32)I << k)))
                    {
                        aperta++;
                    }
                }
                c.rotunditas = v[PAR_ROTUNDITAS]
                    * (0.6f + 0.16f * (f32)aperta);
                /* pars cellularum angulum fractum habet (sectio una
                 * aut duae) */
                fortuna = fixus_fortuitum(fixus_dispersio(
                    (i32)c.indices[ZEPHYRUM], (i32)c.indices[I],
                    (i32)c.indices[II]), RIVUS_FRACTI, semen);
                c.facies = (f32)fortuna < v[PAR_FRACTA] * 65536.0f
                    ? VII + (s32)(fortuna & I) : VI;
                nota = piscina_notare(temporaria);
                si (!genitor_saxum_cellulam(s, temporaria, &c, &rete))
                {
                    /* materiae structoris plenae: quod structum est
                     * manet */
                    piscina_reficere(temporaria, nota);
                    perge;
                }
                motus = stereometria_subtrahere(rete.centrum, origo);
                intus = stereometria_addere(rete.medium, motus);
                per (k = ZEPHYRUM; k < rete.numerus; k++)
                {
                    statua_structor_triangulum(s, rete.materia,
                        stereometria_addere(rete.anguli[k * III],
                            motus),
                        stereometria_addere(rete.anguli[k * III + I],
                            motus),
                        stereometria_addere(rete.anguli[k * III + II],
                            motus), intus, &rete.coordinatae[k * VI]);
                }
                structae++;
                piscina_reficere(temporaria, nota);
            }
        }
    }
    piscina_destruere(temporaria);
    redde structae ? statua_structor_finire(s) : NIHIL;
}

constans Genitor*
genitor_scopulus (vacuum)
{
    hic_manens constans Genitor SCOPULUS = {
        "scopulus", "granite outcrop (a pile of joint-grid cells)",
        PARAMETRA_SCOPULI, PROPRIA, _gignere, &GRANITUM_FAMILIA,
        "9.1 outcrop", VERUM
    };

    redde &SCOPULUS;
}
