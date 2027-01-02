/* sonus_qoa.c - Sonus compressus QOA (vide include/sonus_qoa.h)
 *
 * Scriptum ex specificatione 1.1, non ex codice alieno. Nota [1] ..
 * [7] infra ad notas specificationis spectant. Vide
 * lib/sonus_qoa.worklog.md.
 */
#include "sonus_qoa.h"
#include "filum.h"
#include <math.h>
#include <string.h>

#define QUADRI_CAPUT    VIII
#define STATUS_OCTETI   XVI    /* per canalem */
#define SEGMENTI_OCTETI VIII
#define SCALARUM        XVI
#define S16_MAXIMUM     32767
#define S16_MINIMUM     (-32768)

/* Poena ponderum: pondera in quadro XVI bitis scribuntur. Summa
 * quadratorum / 2^18 ultra POENAE_LIMEN ut error computatur, ergo
 * scala quae pondera inflat non eligitur */
#define POENAE_LIMEN    2303

/* [1] [2] [3]: RESIDUA[scala][codex] = scala dequantizata
 * rotundatum((s + 1) ^ 2.75) x { 0.75, 2.5, 4.5, 7 } cum signo,
 * dimidia a zephyro. Probatio tabulam ex formula computat */
hic_manens constans s32 RESIDUA[SCALARUM][VIII] = {
    { 1, -1, 3, -3, 5, -5, 7, -7 },
    { 5, -5, 18, -18, 32, -32, 49, -49 },
    { 16, -16, 53, -53, 95, -95, 147, -147 },
    { 34, -34, 113, -113, 203, -203, 315, -315 },
    { 63, -63, 210, -210, 378, -378, 588, -588 },
    { 104, -104, 345, -345, 621, -621, 966, -966 },
    { 158, -158, 528, -528, 950, -950, 1477, -1477 },
    { 228, -228, 760, -760, 1368, -1368, 2128, -2128 },
    { 316, -316, 1053, -1053, 1895, -1895, 2947, -2947 },
    { 422, -422, 1405, -1405, 2529, -2529, 3934, -3934 },
    { 548, -548, 1828, -1828, 3290, -3290, 5117, -5117 },
    { 696, -696, 2320, -2320, 4176, -4176, 6496, -6496 },
    { 868, -868, 2893, -2893, 5207, -5207, 8099, -8099 },
    { 1064, -1064, 3548, -3548, 6386, -6386, 9933, -9933 },
    { 1286, -1286, 4288, -4288, 7718, -7718, 12005, -12005 },
    { 1536, -1536, 5120, -5120, 9216, -9216, 14336, -14336 }
};


/* ==================================================
 * OCTETI ('big-endian')
 * ================================================== */

interior i32
_xvi_legere (
    constans i8* p)
{
    redde ((i32)p[ZEPHYRUM] << VIII) | (i32)p[I];
}

interior i32
_xxxii_legere (
    constans i8* p)
{
    redde (_xvi_legere(p) << XVI) | _xvi_legere(p + II);
}

interior vacuum
_xvi_scribere (
     i8* p,
    i32  valor)
{
    p[ZEPHYRUM]  = (i8)((valor >> VIII) & 0xFFU);
    p[I]         = (i8)(valor & 0xFFU);
}

interior vacuum
_xxxii_scribere (
     i8* p,
    i32  valor)
{
    _xvi_scribere(p, valor >> XVI);
    _xvi_scribere(p + II, valor & 0xFFFFU);
}

interior s32
_signatum (
    i32 valor)
{
    redde (valor & 0x8000U) ? (s32)valor - 65536 : (s32)valor;
}


/* ==================================================
 * PRAEDICTOR
 * ================================================== */

interior s32
_coercere (
    s32 v)
{
    si (v < S16_MINIMUM)
    {
        redde S16_MINIMUM;
    }
    redde v > S16_MAXIMUM ? S16_MAXIMUM : v;
}

/* [4] s64, non s32: in plagula fracta pondera intra quadrum ultra XVI
 * bita crescunt et summa s32 excederet. Praedictio ipsa deinde ad fines
 * coercetur intra quos [5] idem reddit (residuum infra 2^14) */
interior s32
_praedicere (
    constans SonusQoaStatus* s)
{
    s64 p = (s64)s->historia[ZEPHYRUM] * s->pondera[ZEPHYRUM]
        + (s64)s->historia[I] * s->pondera[I]
        + (s64)s->historia[II] * s->pondera[II]
        + (s64)s->historia[III] * s->pondera[III];

    p >>= XIII;
    si (p > 1000000)
    {
        redde 1000000;
    }
    redde p < -1000000 ? -1000000 : (s32)p;
}

/* [6] [7] */
interior vacuum
_statum_movere (
    SonusQoaStatus* s,
               s32  exemplum,
               s32  residuum)
{
    s32 delta = residuum >> IV;

    s->pondera[ZEPHYRUM] += s->historia[ZEPHYRUM] < 0 ? -delta : delta;
    s->pondera[I]        += s->historia[I] < 0 ? -delta : delta;
    s->pondera[II]       += s->historia[II] < 0 ? -delta : delta;
    s->pondera[III]      += s->historia[III] < 0 ? -delta : delta;
    s->historia[ZEPHYRUM]  = s->historia[I];
    s->historia[I]         = s->historia[II];
    s->historia[II]        = s->historia[III];
    s->historia[III]       = exemplum;
}


/* ==================================================
 * CAPUT ET LOCI
 * ================================================== */

interior b32
_recusare (
     ChordaAedificator* causa,
    constans character* a,
                   s32  numerus,
    constans character* b)
{
    si (causa)
    {
        chorda_aedificator_appendere_literis(causa, "QOA: ");
        chorda_aedificator_appendere_literis(causa, a);
        si (numerus >= ZEPHYRUM)
        {
            chorda_aedificator_appendere_s32(causa, numerus);
        }
        chorda_aedificator_appendere_literis(causa, b);
    }
    redde FALSUM;
}

interior i32
_segmenta (
    i32 quadra)
{
    redde (quadra + SONUS_QOA_SEGMENTI_EXEMPLA - I)
        / SONUS_QOA_SEGMENTI_EXEMPLA;
}

interior i32
_quadri_mensura (
    i32 quadra,
    i32 canales)
{
    redde QUADRI_CAPUT + canales * (STATUS_OCTETI
        + _segmenta(quadra) * SEGMENTI_OCTETI);
}

/* caput quadri: canales VIII, frequentia XXIV, exempla XVI, octeti XVI
 * bitorum. Redde octetos quadri, 0 si quid non congruit */
interior i32
_quadri_caput_legere (
           chorda  octeti,
    SonusQoaCaput* caput)
{
    i32 mensura;

    si (!octeti.datum || octeti.mensura < QUADRI_CAPUT)
    {
        redde ZEPHYRUM;
    }
    caput->canales     = (i32)octeti.datum[ZEPHYRUM];
    caput->frequentia  = _xxxii_legere(octeti.datum) & 0xFFFFFFU;
    caput->exempla     = _xvi_legere(octeti.datum + IV);
    mensura            = _xvi_legere(octeti.datum + VI);
    si (   caput->canales    == ZEPHYRUM
        || caput->canales    > SONUS_QOA_CANALES_MAXIMI
        || caput->frequentia == ZEPHYRUM
        || caput->exempla    == ZEPHYRUM
        || caput->exempla    > SONUS_QOA_QUADRI_EXEMPLA
        || mensura           > octeti.mensura
        || mensura != _quadri_mensura(caput->exempla, caput->canales))
    {
        redde ZEPHYRUM;
    }
    redde mensura;
}

interior chorda
_post (
    chorda octeti,
       i32 locus)
{
    chorda reliqua;

    reliqua.datum    = octeti.datum + locus;
    reliqua.mensura  = octeti.mensura - locus;
    redde reliqua;
}

b32
sonus_qoa_caput_legere (
               chorda  octeti,
        SonusQoaCaput* caput,
    ChordaAedificator* causa)
{
    SonusQoaCaput primum;

    si (   !octeti.datum || octeti.mensura < SONUS_QOA_CAPUT
        || memcmp(octeti.datum, "qoaf", IV) != ZEPHYRUM)
    {
        redde _recusare(causa, "non 'qoaf'", -I, "");
    }
    si (!_quadri_caput_legere(_post(octeti, SONUS_QOA_CAPUT), &primum))
    {
        redde _recusare(causa, "quadrum ", ZEPHYRUM,
            " fractum aut forma non accepta");
    }
    caput->exempla     = _xxxii_legere(octeti.datum + IV);
    caput->canales     = primum.canales;
    caput->frequentia  = primum.frequentia;
    redde VERUM;
}

i32
sonus_qoa_mensura (
    i32 quadra,
    i32 canales)
{
    i64 summa;
    i32 plena;
    i32 reliqua;

    si (   quadra  == ZEPHYRUM || canales == ZEPHYRUM
        || canales > SONUS_QOA_CANALES_MAXIMI)
    {
        redde ZEPHYRUM;
    }
    plena    = quadra / SONUS_QOA_QUADRI_EXEMPLA;
    reliqua  = quadra % SONUS_QOA_QUADRI_EXEMPLA;
    summa    = (i64)SONUS_QOA_CAPUT + (i64)plena
        * (i64)_quadri_mensura(SONUS_QOA_QUADRI_EXEMPLA, canales);
    si (reliqua)
    {
        summa += (i64)_quadri_mensura(reliqua, canales);
    }
    redde summa > (i64)0x7fffffff ? ZEPHYRUM : (i32)summa;
}

i32
sonus_qoa_quadri_locus (
    i32 index,
    i32 canales)
{
    redde SONUS_QOA_CAPUT + index
        * _quadri_mensura(SONUS_QOA_QUADRI_EXEMPLA, canales);
}


/* ==================================================
 * CODIFICARE
 * ================================================== */

b32
sonus_qoa_codificatorem_parare (
    SonusQoaCodificator* codificator,
                    i32  canales,
                    i32  frequentia)
{
    i32 c;

    si (   canales    == ZEPHYRUM || canales > SONUS_QOA_CANALES_MAXIMI
        || frequentia == ZEPHYRUM
        || frequentia > SONUS_QOA_FREQUENTIA_MAXIMA)
    {
        redde FALSUM;
    }
    memset(codificator, ZEPHYRUM, magnitudo(*codificator));
    codificator->canales     = canales;
    codificator->frequentia  = frequentia;
    per (c = ZEPHYRUM; c < canales; c++)
    {
        /* linea recta per duo ultima: 2 x ultimum - paenultimum
         * (pondera / 2^13). Status initialis liber est, in quadro
         * scribitur */
        codificator->status[c].pondera[II]   = -8192;
        codificator->status[c].pondera[III]  = 16384;
    }
    redde VERUM;
}

vacuum
sonus_qoa_caput_scribere (
    i32  exempla,
     i8* exitus)
{
    memcpy(exitus, "qoaf", IV);
    _xxxii_scribere(exitus + IV, exempla);
}

/* codex cuius valor residuo PROXIMUS est: pares positivi, impares
 * negativi, magnitudines crescunt */
interior i32
_codex (
             s32  residuum,
    constans s32* valores)
{
    s32 a         = residuum < 0 ? -residuum : residuum;
    i32 signum    = residuum < 0 ? (i32)I : (i32)ZEPHYRUM;
    s32 duplicia  = a * II;

    si (duplicia < valores[ZEPHYRUM] + valores[II])
    {
        redde signum;
    }
    si (duplicia < valores[II] + valores[IV])
    {
        redde II + signum;
    }
    redde (duplicia < valores[IV] + valores[VI] ? IV : VI) + signum;
}

interior i64
_poena (
    constans SonusQoaStatus* s)
{
    s64 summa = (s64)s->pondera[ZEPHYRUM] * s->pondera[ZEPHYRUM]
        + (s64)s->pondera[I] * s->pondera[I]
        + (s64)s->pondera[II] * s->pondera[II]
        + (s64)s->pondera[III] * s->pondera[III];

    summa = (summa >> XVIII) - POENAE_LIMEN;
    redde summa > 0 ? (i64)summa * (i64)summa : (i64)ZEPHYRUM;
}

/* Segmentum unum: XVI scalae omnes temptantur, minimus error
 * (quadratorum summa) vincit. A scala priore incipitur: fere eadem
 * iterum optima est, ergo ceterae mature relinquuntur. 'passus' =
 * canales (exempla intercalata) */
interior vacuum
_segmentum_codificare (
    SonusQoaStatus* status,
               i32* scala_prior,
      constans s16* exempla,
               i32  numerus,
               i32  passus,
                i8* exitus)
{
    SonusQoaStatus  optimus       = *status;
               i32  altus_opt     = ZEPHYRUM;
               i32  imus_opt      = ZEPHYRUM;
               i32  scala_optima  = *scala_prior;
               i64  error_opt     = (i64)ZEPHYRUM;
               b32  inventum      = FALSUM;
               i32  t;

    per (t = ZEPHYRUM; t < SCALARUM; t++)
    {
               i32  scala    = (*scala_prior + t) % SCALARUM;
      constans s32* valores  = RESIDUA[scala];
    SonusQoaStatus  s        = *status;
               i64  error    = (i64)ZEPHYRUM;
               i32  altus    = ZEPHYRUM;   /* XXXII bita priora */
               i32  imus     = scala;
               i32  k;

        per (k = ZEPHYRUM; k < numerus; k++)
        {
            s32 verum      = (s32)exempla[k * passus];
            s32 praedictum = _praedicere(&s);
            i32 codex      = _codex(verum - praedictum, valores);
            s32 redditum   = _coercere(praedictum + valores[codex]);
            s64 d          = (s64)verum - redditum;

            error += (i64)(d * d) + _poena(&s);
            si (inventum && error >= error_opt)
            {
                frange;
            }
            _statum_movere(&s, redditum, valores[codex]);
            altus  = (altus << III) | (imus >> XXIX);
            imus   = (imus << III) | codex;
        }
        si (k == numerus)
        {
            inventum      = VERUM;
            error_opt     = error;
            optimus       = s;
            scala_optima  = scala;
            altus_opt     = altus;
            imus_opt      = imus;
        }
    }
    /* residua quae desunt: bita 0 */
    per (t = numerus; t < SONUS_QOA_SEGMENTI_EXEMPLA; t++)
    {
        altus_opt  = (altus_opt << III) | (imus_opt >> XXIX);
        imus_opt   = imus_opt << III;
    }
    *status       = optimus;
    *scala_prior  = scala_optima;
    _xxxii_scribere(exitus, altus_opt);
    _xxxii_scribere(exitus + IV, imus_opt);
}

i32
sonus_qoa_quadrum_codificare_xvi (
    SonusQoaCodificator* codificator,
           constans s16* exempla,
                    i32  quadra,
                     i8* exitus)
{
    i32  canales = codificator->canales;
    i32  mensura;
    i32  c;
    i32  k;
     i8* p;

    si (   canales == ZEPHYRUM || quadra == ZEPHYRUM
        || quadra  > SONUS_QOA_QUADRI_EXEMPLA)
    {
        redde ZEPHYRUM;
    }
    mensura = _quadri_mensura(quadra, canales);
    _xxxii_scribere(exitus, (canales << XXIV) | codificator->frequentia);
    _xvi_scribere(exitus + IV, quadra);
    _xvi_scribere(exitus + VI, mensura);
    p = exitus + QUADRI_CAPUT;
    per (c = ZEPHYRUM; c < canales; c++)
    {
        SonusQoaStatus* s = &codificator->status[c];

        per (k = ZEPHYRUM; k < IV; k++)
        {
            /* quod scribitur id codificator ipse tenet: lector idem
             * videt etiam si poena pondera non satis tenuit */
            s->pondera[k] = _coercere(s->pondera[k]);
            _xvi_scribere(p + k * II, (i32)s->historia[k] & 0xFFFFU);
            _xvi_scribere(p + VIII + k * II,
                (i32)s->pondera[k] & 0xFFFFU);
        }
        p += STATUS_OCTETI;
    }
    per (k = ZEPHYRUM; k < quadra; k += SONUS_QOA_SEGMENTI_EXEMPLA)
    {
        i32 numerus = quadra - k < SONUS_QOA_SEGMENTI_EXEMPLA
            ? quadra - k : SONUS_QOA_SEGMENTI_EXEMPLA;

        per (c = ZEPHYRUM; c < canales; c++)
        {
            _segmentum_codificare(&codificator->status[c],
                &codificator->scalae[c], exempla + k * canales + c,
                numerus, canales, p);
            p += SEGMENTI_OCTETI;
        }
    }
    redde mensura;
}

/* ut sonus_wav: rotundatio a zephyro, post coercitionem */
interior s16
_exemplum_xvi (
    f32 x)
{
    f64 v = (f64)x;

    si (!(v >= -1.0))
    {
        v = v < -1.0 ? -1.0 : 0.0;   /* NaN -> 0 */
    }
    si (v > 1.0)
    {
        v = 1.0;
    }
    v *= (f64)S16_MAXIMUM;
    redde (s16)(v >= 0.0 ? floor(v + 0.5) : -floor(-v + 0.5));
}

chorda
sonus_qoa_codificare (
    constans f32* exempla,
             i32  quadra,
             i32  canales,
             i32  frequentia,
         Piscina* piscina)
{
    SonusQoaCodificator  codificator;
                 chorda  fructus;
                    s16* x;
                     i8* p;
                    i32  mensura  = sonus_qoa_mensura(quadra, canales);
                    i32  locus    = SONUS_QOA_CAPUT;
                    i32  initium;
                    i32  k;

    fructus.datum    = NIHIL;
    fructus.mensura  = ZEPHYRUM;
    si (   !exempla || mensura == ZEPHYRUM
        || !sonus_qoa_codificatorem_parare(&codificator, canales,
               frequentia))
    {
        redde fructus;
    }
    p = (i8*)piscina_conari_allocare(piscina, (memoriae_index)mensura);
    x = (s16*)piscina_conari_allocare(piscina,
        (memoriae_index)(SONUS_QOA_QUADRI_EXEMPLA * canales)
            * magnitudo(s16));
    si (!p || !x)
    {
        redde fructus;
    }
    sonus_qoa_caput_scribere(quadra, p);
    per (initium = ZEPHYRUM; initium < quadra;
         initium += SONUS_QOA_QUADRI_EXEMPLA)
    {
                 i32  n = quadra - initium < SONUS_QOA_QUADRI_EXEMPLA
                     ? quadra - initium : SONUS_QOA_QUADRI_EXEMPLA;
        constans f32* fons = exempla
            + (memoriae_index)initium * (memoriae_index)canales;

        per (k = ZEPHYRUM; k < n * canales; k++)
        {
            x[k] = _exemplum_xvi(fons[k]);
        }
        locus += sonus_qoa_quadrum_codificare_xvi(&codificator, x, n,
            p + locus);
    }
    fructus.datum    = p;
    fructus.mensura  = locus;
    redde fructus;
}

b32
sonus_qoa_scribere (
    constans character* via,
          constans f32* exempla,
                   i32  quadra,
                   i32  canales,
                   i32  frequentia,
               Piscina* piscina)
{
    chorda octeti = sonus_qoa_codificare(exempla, quadra, canales,
        frequentia, piscina);

    si (octeti.mensura == ZEPHYRUM)
    {
        redde FALSUM;
    }
    redde filum_scribere(via, octeti);
}


/* ==================================================
 * DECODIFICARE
 * ================================================== */

i32
sonus_qoa_quadrum_decodificare_xvi (
           chorda  octeti,
              s16* exitus,
              i32  capacitas,
    SonusQoaCaput* caput)
{
    SonusQoaStatus  status[SONUS_QOA_CANALES_MAXIMI];
     SonusQoaCaput  hoc;
      constans i8*  p;
               i32  mensura;
               i32  c;
               i32  j;
               i32  k;

    mensura = _quadri_caput_legere(octeti, &hoc);
    si (mensura == ZEPHYRUM || hoc.exempla > capacitas)
    {
        redde ZEPHYRUM;
    }
    p = octeti.datum + QUADRI_CAPUT;
    per (c = ZEPHYRUM; c < hoc.canales; c++)
    {
        per (k = ZEPHYRUM; k < IV; k++)
        {
            status[c].historia[k] = _signatum(_xvi_legere(p + k * II));
            status[c].pondera[k]  = _signatum(
                _xvi_legere(p + VIII + k * II));
        }
        p += STATUS_OCTETI;
    }
    per (k = ZEPHYRUM; k < hoc.exempla; k += SONUS_QOA_SEGMENTI_EXEMPLA)
    {
        i32 numerus = hoc.exempla - k < SONUS_QOA_SEGMENTI_EXEMPLA
            ? hoc.exempla - k : SONUS_QOA_SEGMENTI_EXEMPLA;

        per (c = ZEPHYRUM; c < hoc.canales; c++)
        {
            SonusQoaStatus  s     = status[c];
                       i64  bita  = ((i64)_xxxii_legere(p) << XXXII)
                           | (i64)_xxxii_legere(p + IV);
              constans s32* valores = RESIDUA[bita >> LX];
                       s16* y       = exitus + k * hoc.canales + c;

            bita <<= IV;
            per (j = ZEPHYRUM; j < numerus; j++)
            {
                s32 residuum  = valores[bita >> LXI];
                s32 exemplum  = _coercere(_praedicere(&s) + residuum);

                _statum_movere(&s, exemplum, residuum);
                *y     = (s16)exemplum;
                y     += hoc.canales;
                bita <<= III;
            }
            status[c]  = s;
            p         += SEGMENTI_OCTETI;
        }
    }
    *caput = hoc;
    redde mensura;
}

b32
sonus_qoa_decodificare (
               chorda  octeti,
                  i32  maxima,
              Piscina* piscina,
             SonusQoa* exitus,
    ChordaAedificator* causa)
{
    SonusQoaCaput  caput;
    SonusQoaCaput  hoc;
              s16* x;
              f32* y;
              i32  quadra;
              i32  locus   = SONUS_QOA_CAPUT;
              i32  lecta   = ZEPHYRUM;
              i32  numerus = ZEPHYRUM;

    si (!sonus_qoa_caput_legere(octeti, &caput, causa))
    {
        redde FALSUM;
    }
    si (caput.exempla == ZEPHYRUM)
    {
        redde _recusare(causa, "fluxus (exempla 0) per quadra legendus",
            -I, "");
    }
    /* ante allocationem: caput mendax gigantem non poscit */
    quadra = sonus_qoa_mensura(caput.exempla, caput.canales);
    si (quadra == ZEPHYRUM || quadra > octeti.mensura)
    {
        redde _recusare(causa, "plagula brevior quam caput dicit"
            " (octeti ", (s32)(octeti.mensura & 0x7fffffffU), ")");
    }
    quadra = maxima && maxima < caput.exempla ? maxima : caput.exempla;
    y = (f32*)piscina_conari_allocare(piscina, (memoriae_index)quadra
        * (memoriae_index)caput.canales * magnitudo(f32));
    x = (s16*)piscina_conari_allocare(piscina,
        (memoriae_index)(SONUS_QOA_QUADRI_EXEMPLA * caput.canales)
            * magnitudo(s16));
    si (!x || !y)
    {
        redde _recusare(causa, "memoria deest", -I, "");
    }
    dum (lecta < quadra)
    {
        i32 reliqua  = caput.exempla - lecta;
        i32 debita   = reliqua < SONUS_QOA_QUADRI_EXEMPLA
            ? reliqua : SONUS_QOA_QUADRI_EXEMPLA;
        i32 n        = quadra - lecta < debita ? quadra - lecta : debita;
        f32* z       = y + (memoriae_index)lecta
            * (memoriae_index)caput.canales;
        i32 mensura;
        i32 k;

        /* canales ante lectionem: x pro canalibus capitis mensuratum */
        mensura = _quadri_caput_legere(_post(octeti, locus), &hoc);
        si (   mensura        == ZEPHYRUM
            || hoc.canales    != caput.canales
            || hoc.frequentia != caput.frequentia
            || hoc.exempla    != debita)
        {
            redde _recusare(causa, "quadrum ", (s32)numerus,
                " fractum aut a capite discrepat");
        }
        (vacuum)sonus_qoa_quadrum_decodificare_xvi(_post(octeti, locus),
            x, SONUS_QOA_QUADRI_EXEMPLA, &hoc);
        per (k = ZEPHYRUM; k < n * caput.canales; k++)
        {
            z[k] = (f32)x[k] / (f32)S16_MAXIMUM;
        }
        lecta += n;
        locus += mensura;
        numerus++;
    }
    exitus->exempla     = y;
    exitus->quadra      = quadra;
    exitus->canales     = caput.canales;
    exitus->frequentia  = caput.frequentia;
    redde VERUM;
}

b32
sonus_qoa_legere (
    constans character* via,
                   i32  maxima,
               Piscina* piscina,
              SonusQoa* exitus,
     ChordaAedificator* causa)
{
    chorda octeti = filum_legere_totum(via, piscina);

    si (octeti.mensura == ZEPHYRUM)
    {
        redde _recusare(causa, "legi non potest: ", -I, via);
    }
    redde sonus_qoa_decodificare(octeti, maxima, piscina, exitus, causa);
}
