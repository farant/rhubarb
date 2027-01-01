/* terrenum.c - Solum generatum mundi: vide terrenum.h et
 * project-specs/terrenum-spec.md. ADUMBRATIO gradus I. */
#include "terrenum.h"
#include <math.h>
#include <string.h>


/* ==================================================
 * Strepitus
 * ================================================== */

/* integri mixti: (a, b, semen) -> XXXII bits */
interior i32
_miscere (
    i32 a,
    i32 b,
    i32 semen)
{
    i32 h;

    h = a * 0x9E3779B1U + b * 0x85EBCA77U + semen * 0xC2B2AE3DU;
    h ^= h >> XV;
    h *= 0x2C1B3C6DU;
    h ^= h >> XII;
    h *= 0x297A2D39U;
    h ^= h >> XV;
    redde h;
}

/* [0, 1) */
interior f32
_unitas (
    i32 h)
{
    redde (f32)(h >> VIII) * (1.0f / 16777216.0f);
}

/* integer maximus non supra v */
interior s32
_infra (
    f32 v)
{
    s32 k = (s32)v;

    redde (f32)k > v ? k - I : k;
}

interior f32
_miscere_inter (
    f32 a,
    f32 b,
    f32 t)
{
    redde a + (b - a) * t;
}

/* 0 sub a, 1 supra b, lenis inter */
interior f32
_gradus_lenis (
    f32 a,
    f32 b,
    f32 v)
{
    f32 t = (v - a) / (b - a);

    si (t <= 0.0f)
    {
        redde 0.0f;
    }
    si (t >= 1.0f)
    {
        redde 1.0f;
    }
    redde t * t * (3.0f - 2.0f * t);
}

/* productum gradientis anguli (ix, i_z) cum distantia (dx, d_z) */
interior f32
_gradiens (
    s32 ix,
    s32 i_z,
    i32 semen,
    f32 dx,
    f32 d_z)
{
    hic_manens constans f32 DIRECTIONES[XVI][II] = {
        {  1.0000f,  0.0000f }, {  0.9239f,  0.3827f },
        {  0.7071f,  0.7071f }, {  0.3827f,  0.9239f },
        {  0.0000f,  1.0000f }, { -0.3827f,  0.9239f },
        { -0.7071f,  0.7071f }, { -0.9239f,  0.3827f },
        { -1.0000f,  0.0000f }, { -0.9239f, -0.3827f },
        { -0.7071f, -0.7071f }, { -0.3827f, -0.9239f },
        {  0.0000f, -1.0000f }, {  0.3827f, -0.9239f },
        {  0.7071f, -0.7071f }, {  0.9239f, -0.3827f }
    };
    i32 k = _miscere((i32)ix, (i32)i_z, semen) >> XXVIII;

    redde DIRECTIONES[k][ZEPHYRUM] * dx + DIRECTIONES[k][I] * d_z;
}

/* strepitus gradientium, circa -1 .. 1 */
interior f32
_strepitus (
    f32 x,
    f32 z,
    i32 semen)
{
    s32 ix   = _infra(x);
    s32 i_z  = _infra(z);
    f32 fx   = x - (f32)ix;
    f32 f_z  = z - (f32)i_z;
    f32 u_x  = fx * fx * fx * (fx * (fx * 6.0f - 15.0f) + 10.0f);
    f32 u_z  = f_z * f_z * f_z * (f_z * (f_z * 6.0f - 15.0f) + 10.0f);
    f32 a    = _gradiens(ix, i_z, semen, fx, f_z);
    f32 b    = _gradiens(ix + I, i_z, semen, fx - 1.0f, f_z);
    f32 c    = _gradiens(ix, i_z + I, semen, fx, f_z - 1.0f);
    f32 d    = _gradiens(ix + I, i_z + I, semen, fx - 1.0f, f_z - 1.0f);

    redde 1.4142f * _miscere_inter(
        _miscere_inter(a, b, u_x),
        _miscere_inter(c, d, u_x), u_z);
}

/* undae: octavae strepitus summatae, circa -1 .. 1 */
interior f32
_undae (
    f32 x,
    f32 z,
    i32 semen,
    i32 octavae)
{
    f32 summa  = 0.0f;
    f32 norma  = 0.0f;
    f32 vis    = 1.0f;
    i32 k;

    per (k = ZEPHYRUM; k < octavae; k++)
    {
        summa  += vis * _strepitus(x, z, semen + k * CI);
        norma  += vis;
        vis    *= 0.5f;
        /* gyrus parvus inter octavas, ne reticulum appareat */
        {
            f32 nx   = x * 1.6180f - z * 1.1756f;
            f32 n_z  = x * 1.1756f + z * 1.6180f;

            x = nx;
            z = n_z;
        }
    }
    redde summa / norma;
}


/* ==================================================
 * Formulae
 * ================================================== */

interior vacuum
_colorem_ponere (
    f32* c,
    f32  r,
    f32  g,
    f32  b)
{
    c[ZEPHYRUM]  = r;
    c[I]         = g;
    c[II]        = b;
}

/* omnis formula hinc incipit: campus oblitus 0 est, numquam quod in
 * memoria forte iacet */
interior TerrenumFormula
_formula_vacua (vacuum)
{
    TerrenumFormula f;

    memset(&f, ZEPHYRUM, magnitudo(f));
    f.arbor = TERRENUM_ARBOR_NULLA;
    redde f;
}

/* pinetum: terra alta, colles, iuga, gradus, lacus */
interior TerrenumFormula
_formula_pineti (vacuum)
{
    TerrenumFormula f = _formula_vacua();

    f.genus                        = TERRENUM_FORMULA_PINETUM;
    f.unda_formae                  = 150.0f;
    f.altitudo_formae              = 16.0f;
    f.inclinatio_formae            = 0.0f;
    f.unda_collium                 = 44.0f;
    f.altitudo_collium             = 5.0f;
    f.unda_iugi                    = 85.0f;
    f.altitudo_iugi                = 14.0f;
    f.gradus                       = 3.0f;
    f.vis_graduum                  = 0.8f;
    f.rupes[ZEPHYRUM].unda         = 120.0f;
    f.rupes[ZEPHYRUM].altitudo     = 6.0f;
    f.rupes[ZEPHYRUM].limen        = 0.12f;
    f.rupes[ZEPHYRUM].ordines      = II;
    f.rupes[ZEPHYRUM].intervallum  = 0.22f;
    /* altae: tres gradus novenarum unitatum, crepidinibus angustis */
    f.rupes[I].unda         = 200.0f;
    f.rupes[I].altitudo     = 9.0f;
    f.rupes[I].limen        = 0.15f;
    f.rupes[I].ordines      = III;
    f.rupes[I].intervallum  = 0.02f;
    f.elevatio              = 0.0f;
    f.unda_silvae           = 60.0f;
    f.limen_silvae          = 0.05f;
    f.copia_silvae          = 0.75f;
    f.limes_arborum         = 15.0f;
    f.scala_arborum         = 1.0f;
    f.aetas_arborum         = 0.5f;
    f.copia_saxorum         = 0.3f;
    f.scala_saxorum         = 1.0f;
    f.copia_harundinum      = 0.0f;
    f.fascia_harundinum     = 0.35f;
    f.copia_florum          = 0.0f;
    _colorem_ponere(f.colores.harena, 206.0f, 194.0f, 146.0f);
    _colorem_ponere(f.colores.gramen, 108.0f, 156.0f, 82.0f);
    _colorem_ponere(f.colores.pratum, 146.0f, 166.0f, 92.0f);
    _colorem_ponere(f.colores.siccum, 170.0f, 158.0f, 108.0f);
    _colorem_ponere(f.colores.saxum, 142.0f, 136.0f, 128.0f);
    _colorem_ponere(f.colores.aqua_vadosa, 100.0f, 170.0f, 190.0f);
    _colorem_ponere(f.colores.aqua_alta, 46.0f, 100.0f, 142.0f);
    redde f;
}

/* pratum: lene, apertum, floribus sparsum, sine gradibus */
interior TerrenumFormula
_formula_prati (vacuum)
{
    TerrenumFormula f = _formula_pineti();

    f.genus             = TERRENUM_FORMULA_PRATUM;
    f.altitudo_collium  = 1.5f;
    f.altitudo_iugi     = 3.0f;
    f.vis_graduum       = 0.0f;
    f.copia_silvae      = 0.015f;
    f.limen_silvae      = -1.0f;
    /* terra aperta: arbores sparsae et iuvenes */
    f.aetas_arborum  = 0.3f;
    f.copia_saxorum  = 0.03f;
    f.copia_florum   = 0.45f;
    _colorem_ponere(f.colores.gramen, 150.0f, 186.0f, 88.0f);
    _colorem_ponere(f.colores.pratum, 176.0f, 192.0f, 96.0f);
    _colorem_ponere(f.colores.siccum, 190.0f, 186.0f, 112.0f);
    redde f;
}

/* lucus: silva vetus, arbores magnae et densae, solum obscurum */
interior TerrenumFormula
_formula_luci (vacuum)
{
    TerrenumFormula f = _formula_pineti();

    f.genus          = TERRENUM_FORMULA_LUCUS;
    f.vis_graduum    = 0.2f;
    f.copia_silvae   = 0.60f;
    f.limen_silvae   = -1.0f;
    f.scala_arborum  = 1.7f;
    f.aetas_arborum  = 0.85f;
    f.copia_saxorum  = 0.10f;
    _colorem_ponere(f.colores.gramen, 78.0f, 118.0f, 66.0f);
    _colorem_ponere(f.colores.pratum, 92.0f, 124.0f, 70.0f);
    redde f;
}

/* saxetum: campus saxorum magnorum in terra alta, asper, nudus */
interior TerrenumFormula
_formula_saxeti (vacuum)
{
    TerrenumFormula f = _formula_pineti();

    f.genus             = TERRENUM_FORMULA_SAXETUM;
    f.unda_collium      = 14.0f;
    f.altitudo_collium  = 2.6f;
    f.vis_graduum       = 0.0f;
    f.copia_silvae      = 0.04f;
    f.copia_saxorum     = 1.6f;
    f.scala_saxorum     = 1.8f;
    _colorem_ponere(f.colores.gramen, 136.0f, 140.0f, 112.0f);
    _colorem_ponere(f.colores.pratum, 148.0f, 146.0f, 124.0f);
    _colorem_ponere(f.colores.siccum, 156.0f, 150.0f, 134.0f);
    redde f;
}

/* uligo: locus depressus et udus in terra humili pineti - stagnum
 * parvum harundinibus cinctum */
interior TerrenumFormula
_formula_uliginis (vacuum)
{
    TerrenumFormula f = _formula_pineti();

    f.genus              = TERRENUM_FORMULA_ULIGO;
    f.elevatio           = -2.6f;
    f.altitudo_collium   = 1.0f;
    f.vis_graduum        = 0.0f;
    f.copia_silvae       = 0.10f;
    f.copia_saxorum      = 0.0f;
    f.copia_harundinum   = 0.75f;
    f.fascia_harundinum  = 0.8f;
    _colorem_ponere(f.colores.harena, 120.0f, 108.0f, 78.0f);
    _colorem_ponere(f.colores.gramen, 100.0f, 136.0f, 72.0f);
    _colorem_ponere(f.colores.aqua_vadosa, 92.0f, 134.0f, 120.0f);
    _colorem_ponere(f.colores.aqua_alta, 56.0f, 92.0f, 96.0f);
    redde f;
}

/* palus: plana, humilis, stagnis plena; arbores latae rarae,
 * harundines sparsae in oris */
interior TerrenumFormula
_formula_paludis (vacuum)
{
    TerrenumFormula f = _formula_vacua();

    f.genus              = TERRENUM_FORMULA_PALUS;
    f.unda_formae        = 120.0f;
    f.altitudo_formae    = 2.4f;
    f.inclinatio_formae  = -0.06f;
    f.unda_collium       = 20.0f;
    f.altitudo_collium   = 1.3f;
    f.unda_iugi          = 85.0f;
    f.altitudo_iugi      = 0.0f;
    f.gradus             = 0.0f;
    f.vis_graduum        = 0.0f;
    f.elevatio           = 0.0f;
    f.unda_silvae        = 45.0f;
    f.limen_silvae       = 0.15f;
    f.copia_silvae       = 0.22f;
    f.limes_arborum      = 50.0f;
    f.scala_arborum      = 1.0f;
    f.aetas_arborum      = 0.5f;
    f.copia_saxorum      = 0.0f;
    f.scala_saxorum      = 1.0f;
    f.copia_harundinum   = 0.22f;
    f.fascia_harundinum  = 0.35f;
    f.copia_florum       = 0.0f;
    _colorem_ponere(f.colores.harena, 112.0f, 100.0f, 74.0f);
    _colorem_ponere(f.colores.gramen, 104.0f, 128.0f, 70.0f);
    _colorem_ponere(f.colores.pratum, 126.0f, 142.0f, 78.0f);
    _colorem_ponere(f.colores.siccum, 150.0f, 150.0f, 96.0f);
    _colorem_ponere(f.colores.saxum, 120.0f, 116.0f, 106.0f);
    _colorem_ponere(f.colores.aqua_vadosa, 96.0f, 124.0f, 104.0f);
    _colorem_ponere(f.colores.aqua_alta, 52.0f, 78.0f, 76.0f);
    redde f;
}

/* tumulus: terra sicca elevata, arboribus densa */
interior TerrenumFormula
_formula_tumuli (vacuum)
{
    TerrenumFormula f = _formula_paludis();

    f.genus             = TERRENUM_FORMULA_TUMULUS;
    f.elevatio          = 2.4f;
    f.altitudo_collium  = 1.8f;
    f.copia_silvae      = 0.70f;
    f.limen_silvae      = -1.0f;
    f.copia_harundinum  = 0.0f;
    f.copia_saxorum     = 0.04f;
    _colorem_ponere(f.colores.gramen, 112.0f, 150.0f, 74.0f);
    _colorem_ponere(f.colores.pratum, 132.0f, 160.0f, 82.0f);
    redde f;
}

/* stagnum: aqua aperta et altior, sine harundinibus */
interior TerrenumFormula
_formula_stagni (vacuum)
{
    TerrenumFormula f = _formula_paludis();

    f.genus             = TERRENUM_FORMULA_STAGNUM;
    f.elevatio          = -2.2f;
    f.altitudo_collium  = 0.5f;
    f.copia_silvae      = 0.0f;
    f.copia_harundinum  = 0.0f;
    _colorem_ponere(f.colores.aqua_vadosa, 88.0f, 132.0f, 128.0f);
    _colorem_ponere(f.colores.aqua_alta, 44.0f, 84.0f, 100.0f);
    redde f;
}

/* harundinetum: vadum latum harundinibus densum */
interior TerrenumFormula
_formula_harundineti (vacuum)
{
    TerrenumFormula f = _formula_paludis();

    f.genus              = TERRENUM_FORMULA_HARUNDINETUM;
    f.altitudo_formae    = 0.5f;
    f.altitudo_collium   = 0.4f;
    f.elevatio           = -0.25f;
    f.copia_silvae       = 0.0f;
    f.copia_harundinum   = 0.95f;
    f.fascia_harundinum  = 0.6f;
    _colorem_ponere(f.colores.harena, 128.0f, 122.0f, 78.0f);
    _colorem_ponere(f.colores.gramen, 138.0f, 140.0f, 76.0f);
    redde f;
}


/* ==================================================
 * Species arborum
 * ================================================== */

/* sedes speciei numeri k in formulam transcribere */
interior vacuum
_speciem_in_formulam (
    constans TerrenumSpecies* s,
                         i32  k,
             TerrenumFormula* f)
{
    i32 j;

    per (j = ZEPHYRUM; j < TERRENUM_SEDES_MAXIMAE; j++)
    {
        constans TerrenumSedes* sedes = &s->sedes[j];

        si (sedes->formula != f->genus)
        {
            perge;
        }
        si (sedes->modus == TERRENUM_CRESCIT_DOMINANS)
        {
            f->arbor = k;
        }
        alioquin si (sedes->modus == TERRENUM_CRESCIT_PARS)
        {
            f->partes[k] = sedes->numerus;
        }
        alioquin si (sedes->modus == TERRENUM_CRESCIT_COPIA)
        {
            f->copiae[k] = sedes->numerus;
        }
    }
}

/* titulus -> semen, idem in omni machina */
interior i32
_semen_tituli (
    constans character* titulus)
{
    i32 h = 2166136261U;

    per (; *titulus; titulus++)
    {
        h = (h ^ (i32)(insignatus character)*titulus) * 16777619U;
    }
    redde h;
}

b32
terrenum_speciem_addere (
               TerrenumRegio* regio,
    constans TerrenumSpecies* species)
{
    TerrenumArbor* a;
              i32  ex         = TERRENUM_ARBOR_NULLA;
              i32  ex_calido  = TERRENUM_ARBOR_NULLA;
              i32  k;

    si (   !regio || !species || !species->titulus
        || regio->specierum >= TERRENUM_ARBORES_MAXIMAE)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < regio->specierum; k++)
    {
        constans character* t = regio->species[k].species->titulus;

        si (strcmp(t, species->titulus) == ZEPHYRUM)
        {
            redde FALSUM;
        }
        si (species->ex && strcmp(t, species->ex) == ZEPHYRUM)
        {
            ex = k;
        }
        si (   species->ex_calido
            && strcmp(t, species->ex_calido) == ZEPHYRUM)
        {
            ex_calido = k;
        }
    }
    si (species->ex && ex == TERRENUM_ARBOR_NULLA)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < TERRENUM_SEDES_MAXIMAE; k++)
    {
        constans TerrenumSedes* sedes = &species->sedes[k];

        /* pars sine parente nihil valeret: error scribentis */
        si (   sedes->formula >= TERRENUM_FORMULAE_NUMERUS
            || sedes->modus > TERRENUM_CRESCIT_COPIA
            || (   sedes->modus == TERRENUM_CRESCIT_PARS
                && !species->ex))
        {
            redde FALSUM;
        }
    }
    k             = regio->specierum++;
    a             = &regio->species[k];
    a->species    = species;
    a->ex         = ex;
    a->ex_calido  = ex_calido;
    a->semen    = species->turmae_semen
        ? species->turmae_semen : _semen_tituli(species->titulus);
    a->sors     = species->turmae_sors
        ? species->turmae_sors : _semen_tituli(species->titulus);
    _speciem_in_formulam(species, k, &regio->formula);
    per (ex = ZEPHYRUM; ex < regio->minorum_numerus; ex++)
    {
        _speciem_in_formulam(species, k, &regio->minores[ex].formula);
    }
    redde VERUM;
}

constans TerrenumSpecies*
terrenum_species (
    constans TerrenumRegio* regio,
                       i32  arbor)
{
    redde regio && arbor < regio->specierum
        ? regio->species[arbor].species : NIHIL;
}


/* ==================================================
 * Regio
 * ================================================== */

interior vacuum
_minorem_addere (
              TerrenumRegio* r,
         constans character* titulus,
            TerrenumFormula  formula,
                        f32  unda,
                        f32  limen,
                        f32  supra,
                        f32  infra)
{
    TerrenumMinor* m;
              i32  k;

    si (r->minorum_numerus >= TERRENUM_MINORES_MAXIMAE)
    {
        redde;
    }
    m           = &r->minores[r->minorum_numerus++];
    m->titulus  = titulus;
    m->formula  = formula;
    m->unda     = unda;
    m->limen    = limen;
    m->supra    = supra;
    m->infra    = infra;
    per (k = ZEPHYRUM; k < r->specierum; k++)
    {
        _speciem_in_formulam(r->species[k].species, k, &m->formula);
    }
}


/* ==================================================
 * Plagae locorum (orbis-spec gradus IV c)
 * ================================================== */

interior TerrenumFormula
_formula_litoris (vacuum)
{
    TerrenumFormula f = _formula_pineti();

    f.genus                     = TERRENUM_FORMULA_LITUS;
    f.altitudo_formae           = 1.2f;
    f.altitudo_collium          = 0.7f;
    f.unda_collium              = 26.0f;
    f.altitudo_iugi             = 0.0f;
    f.vis_graduum               = 0.0f;
    f.rupes[ZEPHYRUM].altitudo  = 0.0f;
    f.rupes[I].altitudo         = 0.0f;
    f.copia_silvae              = 0.0f;
    f.limen_silvae              = 2.0f;
    f.copia_saxorum             = 0.06f;
    f.copia_florum              = 0.0f;
    _colorem_ponere(f.colores.gramen, 214.0f, 202.0f, 156.0f);
    _colorem_ponere(f.colores.pratum, 206.0f, 196.0f, 148.0f);
    _colorem_ponere(f.colores.siccum, 196.0f, 190.0f, 140.0f);
    redde f;
}

interior TerrenumFormula
_formula_silvae_altae (vacuum)
{
    TerrenumFormula f = _formula_pineti();

    f.genus = TERRENUM_FORMULA_SILVA_ALTA;
    /* silva montana: rarior, saxa plura */
    f.copia_silvae   = 0.5f;
    f.limen_silvae   = 0.12f;
    f.scala_arborum  = 0.85f;
    f.copia_saxorum  = 0.6f;
    _colorem_ponere(f.colores.gramen, 104.0f, 140.0f, 84.0f);
    _colorem_ponere(f.colores.pratum, 128.0f, 148.0f, 92.0f);
    _colorem_ponere(f.colores.siccum, 150.0f, 148.0f, 110.0f);
    redde f;
}

interior TerrenumFormula
_formula_alpina (vacuum)
{
    TerrenumFormula f = _formula_pineti();

    f.genus = TERRENUM_FORMULA_ALPINA;
    /* supra arbores: herba brevis pallida, saxa; arbores nullae */
    f.unda_collium      = 20.0f;
    f.altitudo_collium  = 2.2f;
    f.vis_graduum       = 0.0f;
    f.copia_silvae      = 0.0f;
    f.limen_silvae      = 2.0f;
    f.copia_saxorum     = 0.9f;
    f.scala_saxorum     = 1.2f;
    f.copia_florum      = 0.12f;
    _colorem_ponere(f.colores.gramen, 150.0f, 160.0f, 104.0f);
    _colorem_ponere(f.colores.pratum, 162.0f, 164.0f, 112.0f);
    _colorem_ponere(f.colores.siccum, 168.0f, 162.0f, 124.0f);
    redde f;
}

interior TerrenumFormula
_formula_rupis_nudae (vacuum)
{
    TerrenumFormula f = _formula_saxeti();

    f.genus          = TERRENUM_FORMULA_RUPES;
    f.copia_silvae   = 0.0f;
    f.limen_silvae   = 2.0f;
    f.copia_saxorum  = 1.2f;
    _colorem_ponere(f.colores.gramen, 140.0f, 136.0f, 126.0f);
    _colorem_ponere(f.colores.pratum, 146.0f, 140.0f, 130.0f);
    _colorem_ponere(f.colores.siccum, 150.0f, 144.0f, 134.0f);
    redde f;
}

interior TerrenumFormula
_formula_nivis (vacuum)
{
    TerrenumFormula f = _formula_saxeti();

    f.genus          = TERRENUM_FORMULA_NIX;
    f.copia_silvae   = 0.0f;
    f.limen_silvae   = 2.0f;
    f.copia_saxorum  = 0.5f;
    _colorem_ponere(f.colores.gramen, 236.0f, 240.0f, 244.0f);
    _colorem_ponere(f.colores.pratum, 240.0f, 243.0f, 246.0f);
    _colorem_ponere(f.colores.siccum, 244.0f, 246.0f, 248.0f);
    _colorem_ponere(f.colores.harena, 232.0f, 236.0f, 240.0f);
    redde f;
}

b32
terrenum_minorem_loci_addere (
    TerrenumRegio* regio,
              i32  genus,
              i32  locus)
{
    hic_manens constans character* constans
        TITULI[TERRENUM_LOCI_NUMERUS] = { "litus", "palus lata",
            "pratum latum", "silva alta",
            "alpina", "rupes nuda", "nix" };
    TerrenumFormula f;

    si (   !regio || genus >= TERRENUM_LOCI_NUMERUS
        || locus                  >= TERRENUM_LOCI_MAXIMI
        || regio->minorum_numerus >= TERRENUM_MINORES_MAXIMAE)
    {
        redde FALSUM;
    }
    commutatio (genus)
    {
        casus TERRENUM_LOCUS_LITUS:
            f = _formula_litoris();
            frange;
        casus TERRENUM_LOCUS_PALUS:
            f = _formula_paludis();
            frange;
        casus TERRENUM_LOCUS_PRATUM:
            /* pratum LATUM: campus sine rupibus (pratum minus in
             * pineto rupes pineti servat) */
            f = _formula_prati();
            f.rupes[ZEPHYRUM].altitudo  = 0.0f;
            f.rupes[I].altitudo         = 0.0f;
            frange;
        casus TERRENUM_LOCUS_SILVA_ALTA:
            f = _formula_silvae_altae();
            frange;
        casus TERRENUM_LOCUS_ALPINA:
            f = _formula_alpina();
            frange;
        casus TERRENUM_LOCUS_RUPES:
            f = _formula_rupis_nudae();
            frange;
        ordinarius:
            f = _formula_nivis();
            frange;
    }
    _minorem_addere(regio, TITULI[genus], f, 0.0f, 0.0f, -100.0f,
        100.0f);
    regio->minores[regio->minorum_numerus - I].locus = (i32)locus + I;
    redde VERUM;
}

TerrenumRegio
terrenum_regio (
    i32 semen,
    i32 plaga)
{
    TerrenumRegio r;

    memset(&r, ZEPHYRUM, magnitudo(r));
    r.semen             = semen;
    r.plaga             = plaga;
    r.minorum_numerus   = ZEPHYRUM;
    r.sine_plano_aquae  = FALSUM;
    r.sine_saxis        = FALSUM;
    r.arbores_omissae   = ZEPHYRUM;
    si (plaga == TERRENUM_PLAGA_PALUS)
    {
        r.aqua     = -0.3f;
        r.formula  = _formula_paludis();
        _minorem_addere(&r, "harundinetum", _formula_harundineti(),
            42.0f, 0.06f, -100.0f, 100.0f);
        _minorem_addere(&r, "stagnum", _formula_stagni(), 55.0f,
            0.08f, -100.0f, 0.4f);
        _minorem_addere(&r, "tumulus", _formula_tumuli(), 50.0f,
            0.14f, -100.0f, 100.0f);
    }
    alioquin
    {
        r.plaga    = TERRENUM_PLAGA_PINETUM;
        r.aqua     = -2.0f;
        r.formula  = _formula_pineti();
        _minorem_addere(&r, "lucus", _formula_luci(), 52.0f, 0.02f,
            1.0f, 9.0f);
        _minorem_addere(&r, "pratum", _formula_prati(), 60.0f, 0.06f,
            0.8f, 10.0f);
        _minorem_addere(&r, "saxetum", _formula_saxeti(), 40.0f,
            -0.02f, 7.0f, 100.0f);
        _minorem_addere(&r, "uligo", _formula_uliginis(), 34.0f,
            0.02f, 0.3f, 3.5f);
    }
    redde r;
}

constans character*
terrenum_plagae_titulus (
    i32 plaga)
{
    si (plaga == TERRENUM_PLAGA_PINETUM)
    {
        redde "pinetum";
    }
    si (plaga == TERRENUM_PLAGA_PALUS)
    {
        redde "palus";
    }
    redde NIHIL;
}


/* ==================================================
 * Altitudo
 * ================================================== */

/* aculeus: tanto supra vicina eminet; ultra marginem ab ora gradus
 * locus semper satis latus est */
#define ACULEUS_ALTUS  1.0f
#define ACULEI_MARGO   1.5f

/* RUPES: altitudo quam fasciae praeruptae in puncto addunt.
 * Distantia a linea liminis = (campus - limen) / declivitas campi
 * (in unitatibus mundi), ut paries ubique eandem latitudinem habeat
 * quantumvis campus lente aut cito mutetur. margo: minuitur ad
 * distantiam ab ora gradus proximi super quem punctum stat */
interior f32
_rupes (
    constans TerrenumRupes* f,
                       i32  s,
                       f32  x,
                       f32  z,
                       f32* margo)
{
    constans f32 e      = 0.5f;
             f32 u      = f->unda;
             f32 prior  = 0.0f;
             f32 vis;
             f32 c;
             f32 dx;
             f32 d_z;
             f32 g;
             f32 summa = 0.0f;
             i32 k;

    si (f->altitudo <= 0.0f || u <= 0.0f || f->ordines < I)
    {
        redde 0.0f;
    }
    /* fascia per longitudinem suam oritur et evanescit */
    vis = _gradus_lenis(-0.25f, 0.15f,
        _undae(x / (u * 2.3f), z / (u * 2.3f), s + 7100U, II));
    si (vis <= 0.0f)
    {
        redde 0.0f;
    }
    c    = _undae(x / u, z / u, s + 7000U, IV);
    dx   = (_undae((x + e) / u, z / u, s + 7000U, IV) - c) / e;
    d_z  = (_undae(x / u, (z + e) / u, s + 7000U, IV) - c) / e;
    g    = (f32)sqrt((f64)(dx * dx + d_z * d_z));
    /* campus fere planus: paries in clivum lenem laxatur */
    si (g < 0.25f / u)
    {
        g = 0.25f / u;
    }
    per (k = ZEPHYRUM; k < f->ordines; k++)
    {
        f32 d = (c - (f->limen
            + (f32)k * f->intervallum)) / g;

        /* crepido inter gradus numquam angustior quam corpus stans
         * poscit: gradus sequens saltem tot unitates ultra priorem */
        si (k > ZEPHYRUM && d > prior - TERRENUM_RUPIS_CREPIDO)
        {
            d = prior - TERRENUM_RUPIS_CREPIDO;
        }
        prior = d;
        si (d > -0.5f * TERRENUM_RUPIS_LATITUDO && d < *margo)
        {
            *margo = d;
        }
        summa += _gradus_lenis(-0.5f * TERRENUM_RUPIS_LATITUDO,
            0.5f * TERRENUM_RUPIS_LATITUDO, d);
    }
    redde f->altitudo * vis * summa;
}

/* altitudo ex una formula */
interior f32
_altitudo_formulae (
    constans TerrenumFormula* f,
                         i32  s,
                         f32  aqua,
                         f32  x,
                         f32  z,
                         f32* margo)
{
    f32 forma;
    f32 alta;
    f32 colles;
    f32 iugum;
    f32 h;
    f32 vis;
    i32 k;

    /* forma lata */
    forma = _undae(x / f->unda_formae, z / f->unda_formae, s, III)
        + f->inclinatio_formae;
    /* 0 in terra humili, 1 in alta */
    alta  = _gradus_lenis(-0.10f, 0.45f, forma);

    colles = _undae(x / f->unda_collium, z / f->unda_collium,
        s + 1000U, IV);

    iugum = _undae(x / f->unda_iugi, z / f->unda_iugi, s + 2000U, III);
    iugum = 1.0f - (iugum < 0.0f ? -iugum : iugum);
    iugum = iugum * iugum * iugum;

    h =   f->altitudo_formae * forma
        + f->altitudo_collium * colles * (0.35f + 0.65f * alta)
        + f->altitudo_iugi * iugum * alta
        + f->elevatio;

    /* gradus: terra supra aquam in tabulata secatur, ubi larva vult */
    si (f->vis_graduum > 0.0f && f->gradus > 0.0f)
    {
        vis = _undae(x / 70.0f, z / 70.0f, s + 3000U, II);
        vis = _gradus_lenis(-0.10f, 0.30f, vis) * f->vis_graduum;
        si (vis > 0.0f)
        {
            f32 g = (h - aqua) / f->gradus;
            s32 k = _infra(g);
            f32 t = g - (f32)k;
            f32 secta;

            secta = aqua
                + ((f32)k + _gradus_lenis(0.30f, 0.70f, t)) * f->gradus;
            si (g > 0.0f)
            {
                h = _miscere_inter(h, secta, vis);
            }
        }
    }
    per (k = ZEPHYRUM; k < TERRENUM_RUPIUM_GENERA; k++)
    {
        h += _rupes(&f->rupes[k], s + (i32)k * 400U, x, z, margo);
    }
    redde h;
}

/* pondus crudum minoris k: larva sua intra fines altitudinis terrae
 * principalis (h_formulae) */
/* libra aquae ad quam formulae scriptae sunt */
interior f32
_libra_formulae (
    constans TerrenumRegio* regio)
{
    redde regio->fundamentum.altitudo ? regio->fundamentum.libra
        : regio->aqua;
}

interior f32
_pondus_minoris (
    constans TerrenumRegio* regio,
                       i32  k,
                       f32  x,
                       f32  z,
                       f32  h_formulae)
{
    constans TerrenumMinor* m  = &regio->minores[k];
                       f32  a   = h_formulae
                           - _libra_formulae(regio);
                       f32 v;
                       f32 fines;

    fines = _gradus_lenis(m->supra - 0.6f, m->supra + 0.6f, a)
        * (1.0f - _gradus_lenis(m->infra - 0.6f, m->infra + 0.6f, a));
    si (fines <= 0.0f)
    {
        redde 0.0f;
    }
    v = _undae(x / m->unda, z / m->unda,
        regio->semen + 6000U + k * 137U, II);
    redde fines * _gradus_lenis(m->limen, m->limen + 0.30f, v);
}

/* pondera CRUDA minorum in puncto (quisque suum, ante mixtionem):
 * minor loci pondus loci sui ab hospite accipit, ceteri larvam suam.
 * Altitudo et terrenum_pondera EADEM legunt */
interior vacuum
_pondera_minorum (
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z,
                       f32  princeps,
                       f32* cruda)
{
    f32 loca[TERRENUM_LOCI_MAXIMI];
    i32 k;

    si (regio->loca.pondera)
    {
        f32 l_x = x;
        f32 l_z = z;

        si (regio->loca.flexus > 0.0f)
        {
            l_x += regio->loca.flexus * _undae(x / 37.0f, z / 37.0f,
                regio->semen + 7100U, II);
            l_z += regio->loca.flexus * _undae(x / 37.0f, z / 37.0f,
                regio->semen + 7200U, II);
        }
        per (k = ZEPHYRUM; k < TERRENUM_LOCI_MAXIMI; k++)
        {
            loca[k] = 0.0f;
        }
        regio->loca.pondera(regio->loca.datum, l_x, l_z, loca);
    }
    per (k = ZEPHYRUM; k < regio->minorum_numerus; k++)
    {
        f32 w;

        si (regio->minores[k].locus > ZEPHYRUM)
        {
            w = regio->loca.pondera
                ? loca[regio->minores[k].locus - I] : 0.0f;
            w = w < 0.0f ? 0.0f : w > 1.0f ? 1.0f : w;
        }
        alioquin
        {
            w = _pondus_minoris(regio, k, x, z, princeps);
        }
        cruda[k] = w;
    }
}

/* terra supra fundamentum saltem tantum "supra aquam" legibus
 * videtur, et formulae tantum supra libram suam mediae sunt */
#define FUNDAMENTI_MEDIUM  3.0f
#define FUNDAMENTI_IMUM    1.5f

b32
terrenum_sedes_licet (
    constans TerrenumRegio* regio,
                       i32  genus,
                       s32  cella_x,
                       s32  cella_z)
{
    redde !regio->opera.licet || regio->opera.licet(regio->opera.datum,
        genus, cella_x, cella_z);
}

b32
terrenum_sedes_vacat (
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z,
                       f32  radius)
{
    redde !regio->opera.servatum || regio->opera.servatum(
        regio->opera.datum, x, z) >= radius;
}

f32
terrenum_aqua_loci (
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z)
{
    si (regio->fundamentum.altitudo && regio->fundamentum.aqua)
    {
        redde regio->fundamentum.aqua(regio->fundamentum.datum, x, z);
    }
    redde regio->aqua;
}

f32
terrenum_altitudo_regulae (
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z,
                       f32  altitudo)
{
    f32 supra_fundamentum;
    f32 supra_mare;

    si (!regio->fundamentum.altitudo)
    {
        redde altitudo;
    }
    supra_fundamentum = altitudo
        - regio->fundamentum.altitudo(regio->fundamentum.datum, x, z)
        + FUNDAMENTI_MEDIUM;
    si (supra_fundamentum < FUNDAMENTI_IMUM)
    {
        supra_fundamentum = FUNDAMENTI_IMUM;
    }
    supra_mare = altitudo - terrenum_aqua_loci(regio, x, z);
    redde regio->aqua + (supra_mare < supra_fundamentum ? supra_mare
        : supra_fundamentum);
}

f32
terrenum_viae_spatium (
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z)
{
    TerrenumViaeLocus via;

    si (   !regio->via.quaerere
        || !regio->via.quaerere(regio->via.datum, x, z, &via))
    {
        redde 1.0e9f;
    }
    redde via.spatium - via.laxamentum;
}

/* VIA: trans viam planum; extra eam solum nec citius surgit nec citius
 * cadit quam margo sinit, qui a via crescit, ut in
 * TERRENUM_VIAE_SPATIUM solum integrum attingatur. 'libra': aqua
 * vicina, quam nec agger implet nec fossa subit */
interior f32
_solum_viae (
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z,
                       f32  solum,
                       f32  libra,
                       f32* margo)
{
    TerrenumViaeLocus via;
                  f32 formatum;
                  f32 d;

    si (   !regio->via.quaerere
        || !regio->via.quaerere(regio->via.datum, x, z, &via)
        || via.pondus <= 0.0f)
    {
        redde solum;
    }
    d         = via.spatium;
    formatum  = via.altitudo;
    si (d > 0.0f)
    {
        f32 summum  = via.altitudo + 0.8f * d + 0.12f * d * d;
        f32 imum    = via.altitudo - 0.5f * d - 0.12f * d * d;

        formatum = solum > summum ? summum : solum < imum ? imum
            : solum;
    }
    si (formatum > solum)
    {
        formatum = solum + (formatum - solum)
            * _gradus_lenis(libra, libra + 1.5f, solum);
    }
    alioquin si (formatum < libra + 0.4f)
    {
        formatum = solum < libra + 0.4f ? solum : libra + 0.4f;
    }
    si (formatum < solum)
    {
        *margo = 0.0f;
    }
    redde solum + (formatum - solum) * via.pondus;
}

interior f32
_altitudo_formularum (
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z,
                       f32* margo);

i32
terrenum_formas_perpetuas_tenere (
    TerrenumForma* formae,
              i32  capacitas)
{
    i32 manent = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; formae && k < capacitas; k++)
    {
        TerrenumForma f = formae[k];

        memset(&formae[k], ZEPHYRUM, magnitudo(TerrenumForma));
        si (f.altitudo && f.perpetua)
        {
            formae[manent++] = f;
        }
    }
    redde manent;
}

/* terra sine formis; margo ut in _rupes, 0 ubi via solum mutat */
interior f32
_terra_cruda (
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z,
                       f32* margo)
{
    f32 fundamentum;
    f32 libra;
    f32 pondus;

    si (!regio->fundamentum.altitudo)
    {
        redde _solum_viae(regio, x, z,
            _altitudo_formularum(regio, x, z, margo), regio->aqua,
            margo);
    }
    fundamentum = regio->fundamentum.altitudo(regio->fundamentum.datum,
        x, z);
    /* sub mari fundus levis; subtilitas in litore crescit */
    libra  = regio->fundamentum.libra_lenis
        ? regio->fundamentum.libra_lenis(regio->fundamentum.datum, x, z)
        : terrenum_aqua_loci(regio, x, z);
    pondus = _gradus_lenis(libra - 1.0f, libra + 6.0f, fundamentum);
    si (pondus <= 0.0f)
    {
        redde fundamentum;
    }
    si (pondus < 1.0f)
    {
        /* fundamentum arduum gradus in ripa secat */
        *margo = 0.0f;
    }
    redde _solum_viae(regio, x, z, fundamentum + pondus
        * (_altitudo_formularum(regio, x, z, margo)
            - regio->fundamentum.libra), libra, margo);
}

/* punctum reticuli parti altae additur, nisi iam in ea est aut
 * humilius quam limen; humilium summum in ora servatur */
interior i32
_parti_addere (
    constans TerrenumRegio* regio,
                       s32  x,
                       s32  z,
                       f32  limen,
                       s32 (*pars)[II],
                       i32  numerus,
                       f32* ora)
{
    f32 margo = 0.0f;
    f32 h;
    i32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        si (pars[k][ZEPHYRUM] == x && pars[k][I] == z)
        {
            redde numerus;
        }
    }
    h = _terra_cruda(regio, (f32)x, (f32)z, &margo);
    si (h <= limen)
    {
        *ora = h > *ora ? h : *ora;
        redde numerus;
    }
    pars[numerus][ZEPHYRUM]  = x;
    pars[numerus][I]         = z;
    redde numerus + I;
}

/* ACULEI: reticulum terrae unam unitatem distat, ergo locus altus
 * paucorum punctorum acus fit, non planities. Fere ubi duae fasciae
 * vix se tangunt et altitudines earum in uno puncto adduntur. Talis
 * locus ad oram suam deprimitur; planities iustae, cristae longae,
 * parietes intacti manent: h ipsum redditur */
interior f32
_aculeum_deprimere (
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z,
                       f32  h)
{
    i32 minima  = regio->rupis_pars_minima < TERRENUM_RUPIS_PARS_SUMMA
        ? regio->rupis_pars_minima : TERRENUM_RUPIS_PARS_SUMMA;
    s32 x_0      = _infra(x);
    s32 z_0      = _infra(z);
    b32 x_media  = x > (f32)x_0;
    b32 z_media  = z > (f32)z_0;
    i32 vices;

    /* ora ipsa in loco parvo stare potest: iterum */
    per (vices = ZEPHYRUM; vices < IV; vices++)
    {
        s32 pars[TERRENUM_RUPIS_PARS_SUMMA + I][II];
        f32 limen    = h - ACULEUS_ALTUS;
        f32 ora      = -1.0e9f;
        i32 numerus  = ZEPHYRUM;
        i32 k;
        i32 n;

        per (k = ZEPHYRUM; k < IV && numerus < minima; k++)
        {
            si ((!(k & I) || x_media) && (!(k & II) || z_media))
            {
                numerus = _parti_addere(regio, x_0 + (s32)(k & I),
                    z_0 + (s32)(k >> I), limen, pars, numerus, &ora);
            }
        }
        per (n = ZEPHYRUM; n < numerus && numerus < minima; n++)
        {
            per (k = ZEPHYRUM; k < IX && numerus < minima; k++)
            {
                si (k != IV)
                {
                    numerus = _parti_addere(regio, pars[n][ZEPHYRUM]
                        + (s32)(k % III) - I, pars[n][I]
                        + (s32)(k / III) - I, limen, pars, numerus,
                        &ora);
                }
            }
        }
        si (numerus >= minima)
        {
            redde h;
        }
        h = ora;
    }
    redde h;
}

f32
terrenum_altitudo_nuda (
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z)
{
    f32 margo  = 1000.0f;
    f32 h      = _terra_cruda(regio, x, z, &margo);

    redde regio->rupis_pars_minima > ZEPHYRUM && margo < ACULEI_MARGO
        ? _aculeum_deprimere(regio, x, z, h) : h;
}

interior f32
_altitudo_formularum (
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z,
                       f32* margo)
{
    f32 princeps = _altitudo_formulae(&regio->formula, regio->semen,
        _libra_formulae(regio), x, z, margo);
    f32 h = princeps;
    f32 cruda[TERRENUM_MINORES_MAXIMAE];
    i32 k;

    _pondera_minorum(regio, x, z, princeps, cruda);
    per (k = ZEPHYRUM; k < regio->minorum_numerus; k++)
    {
        f32 w = cruda[k];

        si (w > 0.0f)
        {
            h = _miscere_inter(h, _altitudo_formulae(
                &regio->minores[k].formula, regio->semen,
                _libra_formulae(regio),
                x, z, margo), w);
        }
    }
    redde h;
}

/* pondus formae unius in puncto */
interior f32
_formae_pondus (
    constans TerrenumForma* f,
                       f32  x,
                       f32  z)
{
    f32 d_x;
    f32 d_z;
    f32 d;

    si (!f->altitudo)
    {
        redde 0.0f;
    }
    d_x  = x - f->x;
    d_z  = z - f->z;
    d    = (f32)sqrt((f64)(d_x * d_x + d_z * d_z));
    si (d <= f->radius)
    {
        redde 1.0f;
    }
    si (f->margo <= 0.0f || d >= f->radius + f->margo)
    {
        redde 0.0f;
    }
    redde 1.0f - _gradus_lenis(0.0f, 1.0f, (d - f->radius) / f->margo);
}

constans TerrenumForma*
terrenum_forma_loci (
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z,
                       f32* pondus)
{
    s32 k;

    per (k = ZEPHYRUM; k < TERRENUM_FORMAE_MAXIMAE; k++)
    {
        f32 w = _formae_pondus(&regio->formae[k], x, z);

        si (w > 0.0f)
        {
            si (pondus)
            {
                *pondus = w;
            }
            redde &regio->formae[k];
        }
    }
    si (pondus)
    {
        *pondus = 0.0f;
    }
    redde NIHIL;
}

f32
terrenum_formae_pondus (
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z)
{
    f32 w;

    (vacuum)terrenum_forma_loci(regio, x, z, &w);
    redde w;
}

f32
terrenum_formae_spatium (
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z)
{
    constans TerrenumForma* f = terrenum_forma_loci(regio, x, z, NIHIL);

    si (!f || !f->spatium)
    {
        redde 1.0e9f;
    }
    redde f->spatium(f->datum, x - f->x, z - f->z);
}

f32
terrenum_formae_luxuria (
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z)
{
    constans TerrenumForma* f = terrenum_forma_loci(regio, x, z, NIHIL);
                       f32  d;

    si (!f || !f->spatium || !(f->luxuria > 0.0f))
    {
        redde 0.0f;
    }
    d = f->spatium(f->datum, x - f->x, z - f->z);
    si (d < 0.0f || d >= f->luxuria)
    {
        redde 0.0f;
    }
    redde 1.0f - _gradus_lenis(0.0f, 1.0f, d / f->luxuria);
}

f32
terrenum_altitudo (
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z)
{
                       f32  w;
    constans TerrenumForma* f = terrenum_forma_loci(regio, x, z, &w);
                       f32  forma;

    si (!f)
    {
        redde terrenum_altitudo_nuda(regio, x, z);
    }
    forma = f->basis + f->altitudo(f->datum, x - f->x, z - f->z);
    si (w >= 1.0f)
    {
        redde forma;
    }
    redde _miscere_inter(terrenum_altitudo_nuda(regio, x, z), forma, w);
}

vacuum
terrenum_pondera (
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z,
                       f32* pondera)
{
    f32 margo    = 1000.0f;
    f32 princeps = _altitudo_formulae(&regio->formula, regio->semen,
        _libra_formulae(regio), x, z, &margo);
    f32 cruda[TERRENUM_MINORES_MAXIMAE];
    i32 k;
    i32 j;

    per (k = ZEPHYRUM; k <= TERRENUM_MINORES_MAXIMAE; k++)
    {
        pondera[k] = 0.0f;
    }
    pondera[ZEPHYRUM] = 1.0f;
    _pondera_minorum(regio, x, z, princeps, cruda);
    per (k = ZEPHYRUM; k < regio->minorum_numerus; k++)
    {
        f32 w = cruda[k];

        per (j = ZEPHYRUM; j <= k; j++)
        {
            pondera[j] *= 1.0f - w;
        }
        pondera[k + I] = w;
    }
}

/* formula cuius pondus effectivum in puncto maximum est */
interior constans TerrenumFormula*
_formula_loci (
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z)
{
    f32 pondera[TERRENUM_MINORES_MAXIMAE + I];
    i32 optima = ZEPHYRUM;
    i32 k;

    terrenum_pondera(regio, x, z, pondera);
    per (k = I; k <= regio->minorum_numerus; k++)
    {
        si (pondera[k] > pondera[optima])
        {
            optima = k;
        }
    }
    redde optima == ZEPHYRUM ? &regio->formula
        : &regio->minores[optima - I].formula;
}

f32
terrenum_clivus (
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z)
{
    constans f32 e  = 0.5f;
             f32 dx = (terrenum_altitudo(regio, x + e, z)
                 - terrenum_altitudo(regio, x - e, z)) / (2.0f * e);
    f32 d_z = (terrenum_altitudo(regio, x, z + e)
        - terrenum_altitudo(regio, x, z - e)) / (2.0f * e);

    redde (f32)sqrt((f64)(dx * dx + d_z * d_z));
}

/* c += pondus * a, color unus */
interior vacuum
_colorem_addere (
             f32* c,
    constans f32* a,
             f32  pondus)
{
    i32 j;

    per (j = ZEPHYRUM; j < III; j++)
    {
        c[j] += pondus * a[j];
    }
}

/* summa += pondus * a, quisque color per nomen suum: una ansa per
 * harena[0..20] fines seriei excederet, etsi colores contigui sunt */
interior vacuum
_colores_addere (
             TerrenumColores* summa,
    constans TerrenumColores* a,
                         f32  pondus)
{
    _colorem_addere(summa->harena, a->harena, pondus);
    _colorem_addere(summa->gramen, a->gramen, pondus);
    _colorem_addere(summa->pratum, a->pratum, pondus);
    _colorem_addere(summa->siccum, a->siccum, pondus);
    _colorem_addere(summa->saxum, a->saxum, pondus);
    _colorem_addere(summa->aqua_vadosa, a->aqua_vadosa, pondus);
    _colorem_addere(summa->aqua_alta, a->aqua_alta, pondus);
}

vacuum
terrenum_colores (
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z,
           TerrenumColores* colores)
{
    f32 pondera[TERRENUM_MINORES_MAXIMAE + I];
    i32 k;

    terrenum_pondera(regio, x, z, pondera);
    memset(colores, ZEPHYRUM, magnitudo(*colores));
    _colores_addere(colores, &regio->formula.colores,
        pondera[ZEPHYRUM]);
    per (k = ZEPHYRUM; k < regio->minorum_numerus; k++)
    {
        si (pondera[k + I] <= 0.0f)
        {
            perge;
        }
        _colores_addere(colores, &regio->minores[k].formula.colores,
            pondera[k + I]);
    }
    si (regio->color_saxi)
    {
        regio->color_saxi(regio->color_saxi_datum, x, z,
            colores->saxum);
    }
}


/* ==================================================
 * Larvae
 * ================================================== */

interior f32
_silva_formulae (
      constans TerrenumRegio* regio,
    constans TerrenumFormula* f,
                         f32  x,
                         f32  z)
{
    f32 h = terrenum_altitudo_regulae(regio, x, z,
        terrenum_altitudo(regio, x, z));
    f32 c;
    f32 v;

    si (h < regio->aqua + 0.3f || h > f->limes_arborum + 2.0f)
    {
        redde 0.0f;
    }
    c = terrenum_clivus(regio, x, z);
    v = _undae(x / f->unda_silvae, z / f->unda_silvae,
        regio->semen + 4000U, III);
    v = _gradus_lenis(f->limen_silvae - 0.10f, f->limen_silvae + 0.15f,
        v);
    v *= 1.0f - _gradus_lenis(0.45f, 0.85f, c);
    v *= _gradus_lenis(regio->aqua + 0.3f, regio->aqua + 1.5f, h);
    v *= 1.0f - _gradus_lenis(f->limes_arborum - 3.0f,
        f->limes_arborum + 2.0f, h);
    redde v;
}

/* SITUS: altitudo loci contra mediam orbis circa eum. Duo orbes, ut
 * vallis angusta et latior sentiantur */
#define SITUS_ALTITUDO  5.0f

f32
terrenum_situs (
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z)
{
    hic_manens constans f32 ORBIS[VIII][II] = {
        { 1.0f, 0.0f }, { 0.707f, 0.707f }, { 0.0f, 1.0f },
        { -0.707f, 0.707f }, { -1.0f, 0.0f }, { -0.707f, -0.707f },
        { 0.0f, -1.0f }, { 0.707f, -0.707f }
    };
    f32 y      = terrenum_altitudo(regio, x, z);
    f32 supra  = 0.0f;
    f32 situs;
    i32 k;

    per (k = ZEPHYRUM; k < VIII; k++)
    {
        f32 r = (k & I) ? 10.0f : 20.0f;
        f32 d = (terrenum_altitudo(regio, x + r * ORBIS[k][ZEPHYRUM],
            z + r * ORBIS[k][I]) - y) / SITUS_ALTITUDO;

        /* paries unus altus vallem non facit */
        supra += d < -1.5f ? -1.5f : (d > 1.5f ? 1.5f : d);
    }
    situs = -0.5f + 1.7f * supra / (f32)VIII;
    redde situs < -1.0f ? -1.0f : (situs > 1.0f ? 1.0f : situs);
}

f32
terrenum_silva (
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z)
{
    redde _silva_formulae(regio, _formula_loci(regio, x, z), x, z);
}

f32
terrenum_nuditas (
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z)
{
    f32 loca[TERRENUM_LOCI_MAXIMI];
    i32 k;

    si (   regio->locus_nudus == ZEPHYRUM || !regio->loca.pondera
        || regio->locus_nudus > TERRENUM_LOCI_MAXIMI)
    {
        redde 0.0f;
    }
    per (k = ZEPHYRUM; k < TERRENUM_LOCI_MAXIMI; k++)
    {
        loca[k] = 0.0f;
    }
    regio->loca.pondera(regio->loca.datum, x, z, loca);
    redde loca[regio->locus_nudus - I];
}

f32
terrenum_saxetum (
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z)
{
    f32 h = terrenum_altitudo_regulae(regio, x, z,
        terrenum_altitudo(regio, x, z));
    f32 c;
    f32 v;

    si (h < regio->aqua - 0.5f)
    {
        redde 0.0f;
    }
    c = terrenum_clivus(regio, x, z);
    /* in clivis, et sparsim in terra alta */
    v = _gradus_lenis(0.50f, 1.00f, c);
    v += 0.35f * _gradus_lenis(8.0f, 16.0f, h);
    v += terrenum_nuditas(regio, x, z);
    redde v > 1.0f ? 1.0f : v;
}


/* ==================================================
 * Res
 * ================================================== */

b32
terrenum_faciei_diagonalis (
    f32 ha,
    f32 h_b,
    f32 h_c,
    f32 h_d)
{
    f32 ac = ha - h_c;
    f32 bd = h_b - h_d;

    redde (ac < 0.0f ? -ac : ac) <= (bd < 0.0f ? -bd : bd);
}

f32
terrenum_faciei_altitudo (
    f32  ha,
    f32  h_b,
    f32  h_c,
    f32  h_d,
    f32  u,
    f32  v,
    f32* g_x,
    f32* g_z)
{
    f32 dx;
    f32 d_z;
    f32 h;

    si (terrenum_faciei_diagonalis(ha, h_b, h_c, h_d))
    {
        si (u >= v)
        {
            dx   = h_b - ha;
            d_z  = h_c - h_b;
        }
        alioquin
        {
            dx   = h_c - h_d;
            d_z  = h_d - ha;
        }
        h = ha + u * dx + v * d_z;
    }
    alioquin si (u + v <= 1.0f)
    {
        dx   = h_b - ha;
        d_z  = h_d - ha;
        h    = ha + u * dx + v * d_z;
    }
    alioquin
    {
        dx   = h_c - h_d;
        d_z  = h_c - h_b;
        h    = h_c - (1.0f - u) * dx - (1.0f - v) * d_z;
    }
    si (g_x)
    {
        *g_x = dx;
    }
    si (g_z)
    {
        *g_z = d_z;
    }
    redde h;
}

/* in pariete rupis (aut clivo aeque arduo) nihil nascitur */
interior b32
_praeruptum (
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z)
{
    redde terrenum_clivus(regio, x, z) >= 0.75f * TERRENUM_RUPIS_CLIVUS;
}

/* arbor areae desertae (castella-spec C24): quaeque cella annum ortus
 * sui habet (aetas III .. XVI operis); arbor adest si opus vetustius
 * est. Species: ante aetatem VIII ortae ex area_nova, postea ex
 * area_vetus eliguntur. */
#define AREAE_COPIA 0.045f

/* speciem areae sorte eligere: ponderis maximi prima (pares: ordine
 * suo). TERRENUM_ARBOR_NULLA si nulla pondus habet */
interior i32
_speciem_areae_eligere (
    constans TerrenumRegio* regio,
                       b32  nova,
                       f32  sors)
{
    b32 lectae[TERRENUM_ARBORES_MAXIMAE];
    f32 pondera[TERRENUM_ARBORES_MAXIMAE];
    f32 summa   = 0.0f;
    f32 limen   = 0.0f;
    i32 ultima  = TERRENUM_ARBOR_NULLA;
    i32 n;
    i32 k;

    per (k = ZEPHYRUM; k < regio->specierum; k++)
    {
        constans TerrenumSpecies* s = regio->species[k].species;

        pondera[k]  = nova ? s->area_nova : s->area_vetus;
        lectae[k]   = !(pondera[k] > 0.0f);
        summa       += lectae[k] ? 0.0f : pondera[k];
    }
    sors *= summa;
    per (n = ZEPHYRUM; n < regio->specierum; n++)
    {
        i32 optima = TERRENUM_ARBOR_NULLA;

        per (k = ZEPHYRUM; k < regio->specierum; k++)
        {
            si (   !lectae[k]
                && (   optima == TERRENUM_ARBOR_NULLA
                    || pondera[k] > pondera[optima]))
            {
                optima = k;
            }
        }
        si (optima == TERRENUM_ARBOR_NULLA)
        {
            frange;
        }
        lectae[optima]  = VERUM;
        ultima          = optima;
        limen           += pondera[optima];
        si (sors < limen)
        {
            frange;
        }
    }
    redde ultima;
}

interior b32
_arbor_areae (
      constans TerrenumRegio* regio,
      constans TerrenumForma* posita,
    constans TerrenumFormula* f,
                         i32  h,
                         f32  x,
                         f32  z,
                         f32  y,
                         f32  d,
                 TerrenumRes* res)
{
    f32 ortus;
    f32 vita;
    f32 sors;
    f32 v_x;
    f32 v_z;
    i32 arbor;

    si (   !(posita->aetas_areae > 0.0f)
        || d < posita->spatium_areae
        || y < regio->aqua + 0.5f)
    {
        redde FALSUM;
    }
    v_x = x - posita->x - posita->via_x;
    v_z = z - posita->z - posita->via_z;
    si (v_x * v_x + v_z * v_z
        < posita->via_radius * posita->via_radius)
    {
        redde FALSUM;
    }
    si (_unitas(_miscere(h, XIV, XV)) >= AREAE_COPIA)
    {
        redde FALSUM;
    }
    ortus  = 3.0f + 13.0f * _unitas(_miscere(h, XV, XVI));
    vita   = posita->aetas_areae - ortus;
    si (vita <= 0.0f || _praeruptum(regio, x, z))
    {
        redde FALSUM;
    }
    sors   = _unitas(_miscere(h, XVI, XVII));
    arbor  = _speciem_areae_eligere(regio, ortus < 8.0f, sors);
    si (arbor == TERRENUM_ARBOR_NULLA)
    {
        redde FALSUM;
    }
    res->genus = TERRENUM_RES_ARBOR;
    res->arbor = arbor;
    /* iuvenes: parvae, et formae iuvenum generatoris */
    res->aetas     = vita >= 13.0f ? 0.45f : 0.45f * vita / 13.0f;
    res->apertura  = 1.0f;
    res->scala     = (0.40f + 0.60f * (vita >= 8.0f ? 1.0f
        : vita / 8.0f))
        * (0.8f + 0.4f * _unitas(_miscere(h, XVII, XVIII)))
        * f->scala_arborum;
    redde VERUM;
}

/* silva in tofo: quanto densior in valle, quanto rarior in tabula */
#define TOFI_SILVA_VALLIS    0.10f
#define TOFI_SILVA_TABULAE  -0.45f
/* quotiens plures plantae vallium in ipso fonte */
#define UDUM_COPIA           6.0f
/* finis climatis: unitates quas flectitur, et latitudo flexuum */
#define CLIMATIS_FLEXUS     70.0f
#define CLIMATIS_LATITUDO  190.0f

/* locus arboris: quod speciebus de eo sciendum est */
nomen structura {
    f32 x;
    f32 z;
    f32 densitas;   /* silvae: 0 ora aut apertum .. 1 */
    f32 altum;      /* altitudo supra aquam */
    f32 humidum;
    f32 schistus;   /* petra: 0 granitum .. 1 schistus */
    b32 petra_nota; /* FALSUM: regio petram non dat */
    f32 tofus;      /* 0 .. 1 */
    f32 situs;      /* terrenum_situs, ubi tofus est */
    f32 udum;       /* iuxta fontem aut rivum eius, 0 .. 1 */
    f32 calor;
    i32 h;          /* sors cellae */
} LocusArboris;

/* 0 in clivo aut valle .. 1 in planitie aperta et supra eam */
interior f32
_siccitas (
    f32 situs)
{
    f32 s = situs * -2.0f;

    redde s < 0.0f ? 0.0f : (s > 1.0f ? 1.0f : s);
}

/* quotiens plures species in petra loci crescat; I si petra ignota */
interior f32
_favor_petrae (
    constans TerrenumSpecies* s,
       constans LocusArboris* q)
{
    f32 favor = 1.0f;
    f32 tofi;

    si (   s->petram_poscit == TERRENUM_POSCIT_TOFUM
        || (!q->petra_nota
            && s->petram_poscit == TERRENUM_POSCIT_PETRAM))
    {
        favor = 0.0f;
    }
    alioquin si (q->petra_nota)
    {
        favor  = 1.0f + s->in_granito
            + (s->in_schisto - s->in_granito) * q->schistus;
        favor  = favor > 0.0f ? favor : 0.0f;
    }
    si (q->tofus > 0.0f)
    {
        tofi   = 1.0f + (q->situs > 0.0f ? s->in_valle * q->situs
            : s->in_tabula * _siccitas(q->situs));
        tofi   = tofi > 0.0f ? tofi : 0.0f;
        /* plantae vallium circa fontem etiam in prato abundant */
        si (s->in_valle > 0.0f)
        {
            tofi *= 1.0f + UDUM_COPIA * q->udum;
        }
        favor += (tofi - favor) * q->tofus;
    }
    tofi   = 1.0f + s->in_calido * q->calor;
    favor  *= tofi > 0.0f ? tofi : 0.0f;
    si (s->petram_poscit == TERRENUM_POSCIT_CALOREM)
    {
        favor *= q->calor;
    }
    redde favor;
}

f32
terrenum_calor_in (
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z)
{
    si (!regio->clima)
    {
        redde regio->calor;
    }
    redde regio->clima(regio->climatis_datum, x, z + CLIMATIS_FLEXUS
        * _undae(x / CLIMATIS_LATITUDO, z / CLIMATIS_LATITUDO,
            regio->semen + 9100U, II));
}

/* an species a in loco nascatur, si pars eius 'pars' est
 * (TerrenumSpecies: favor, turma, ora) */
interior b32
_species_nascitur (
    constans TerrenumRegio* regio,
    constans TerrenumArbor* a,
     constans LocusArboris* q,
                       f32  pars)
{
    constans TerrenumSpecies* s = a->species;
                         f32  favor;
                         f32  turma;

    si (!(pars > 0.0f))
    {
        redde FALSUM;
    }
    favor = s->basis + s->densitas * q->densitas + s->altum * q->altum
        + s->humidum * q->humidum;
    turma = _gradus_lenis(s->turmae_infra, s->turmae_supra,
        _undae(q->x / s->turmae_unda, q->z / s->turmae_unda,
            regio->semen + a->semen, II));
    si (s->ora > 0.0f)
    {
        pars = pars * (2.0f * turma * favor
            + s->ora * (1.0f - q->densitas));
    }
    alioquin
    {
        pars = pars * favor * 2.0f * turma;
    }
    pars *= _favor_petrae(s, q);
    redde _unitas(_miscere(q->h, a->sors, a->sors + I)) < pars;
}

/* species arboris: dominans formulae, deinde ordine specierum quaeque
 * partem suam parentis occupat (parens semper prior est) */
interior i32
_speciem_eligere (
      constans TerrenumRegio* regio,
    constans TerrenumFormula* f,
       constans LocusArboris* q)
{
    i32 arbor = f->arbor;
    i32 k;

    per (k = ZEPHYRUM; k < regio->specierum; k++)
    {
        si (   (regio->species[k].ex == arbor
                || (q->calor > 0.0f && arbor < regio->specierum
                    && regio->species[k].ex_calido == arbor))
            && _species_nascitur(regio, &regio->species[k], q,
                f->partes[k]))
        {
            arbor = k;
        }
    }
    redde arbor;
}

/* locum arboris describere */
interior LocusArboris
_locus_arboris (
    f32 x,
    f32 z,
    f32 silva,
    f32 supra_aquam,
    i32 h)
{
    LocusArboris q;

    q.x           = x;
    q.z           = z;
    q.densitas    = _gradus_lenis(0.15f, 0.6f, silva);
    q.altum       = _gradus_lenis(1.0f, 9.0f, supra_aquam);
    q.humidum     = 1.0f - _gradus_lenis(1.0f, 7.0f, supra_aquam);
    q.schistus    = 0.0f;
    q.petra_nota  = FALSUM;
    q.tofus       = 0.0f;
    q.situs       = 0.0f;
    q.udum        = 0.0f;
    q.calor       = 0.0f;
    q.h           = h;
    redde q;
}

/* pars schisti sub puncto superficiei; 0 si petra ignota est */
interior f32
_schistus_loci (
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  y,
                       f32  z)
{
    redde regio->petra.quota
        ? regio->petra.quota(regio->petra.datum, x, y, z) : 0.0f;
}

/* tofus sub loco, et quod inde sequitur: imum vallis udum, tabula
 * sicca */
interior vacuum
_tofum_loci_ponere (
    constans TerrenumRegio* regio,
                       f32  tofus,
                       f32  situs,
                       f32  fons,
              LocusArboris* q)
{
    f32 udum;

    q->calor = terrenum_calor_in(regio, q->x, q->z);
    si (!regio->tofus.quota || !(tofus > 0.0f))
    {
        redde;
    }
    q->tofus    = tofus;
    q->situs    = situs;
    q->udum     = fons;
    udum        = situs > 0.0f ? situs : 0.0f;
    q->humidum  += (udum - q->humidum) * tofus;
}

/* aetas arboris: cohors loci (campus lentus) et sors sua */
interior f32
_aetas_arboris (
      constans TerrenumRegio* regio,
    constans TerrenumFormula* f,
                         f32  x,
                         f32  z,
                         f32  schistus,
                         i32  h)
{
    f32 cohors = _undae(x / 45.0f, z / 45.0f, regio->semen + 7000U, II);
    f32 aetas  = f->aetas_arborum + 0.30f * cohors
        + 0.5f * (_unitas(_miscere(h, IX, X)) - 0.5f);

    aetas += regio->petra.aetas * schistus;

    redde aetas < 0.0f ? 0.0f : (aetas > 1.0f ? 1.0f : aetas);
}

/* species quae extra silvam sua copia crescunt: prima ordine suo quae
 * hic nascitur */
interior b32
_copiam_nasci (
      constans TerrenumRegio* regio,
    constans TerrenumFormula* f,
       constans LocusArboris* q,
                         f32  supra_aquam,
                         f32  scala,
                 TerrenumRes* res)
{
    i32 k;

    per (k = ZEPHYRUM; k < regio->specierum; k++)
    {
        constans TerrenumSpecies* s = regio->species[k].species;
                             b32  sine_finibus;

        si (!(f->copiae[k] > 0.0f))
        {
            perge;
        }
        sine_finibus = s->aqua_supra == 0.0f && s->aqua_infra == 0.0f;
        si (   supra_aquam < (sine_finibus ? 0.2f : s->aqua_supra)
            || (!sine_finibus && supra_aquam > s->aqua_infra)
            || !_species_nascitur(regio, &regio->species[k], q,
                   f->copiae[k]))
        {
            perge;
        }
        si (_praeruptum(regio, q->x, q->z))
        {
            redde FALSUM;
        }
        res->genus     = TERRENUM_RES_ARBOR;
        res->arbor     = k;
        res->scala     = scala;
        res->apertura  = 1.0f - q->densitas;
        res->aetas     = _aetas_arboris(regio, f, q->x, q->z,
            q->schistus, q->h);
        redde VERUM;
    }
    redde FALSUM;
}

/* a margine viae: flores proximi, trunci et saxa longius */
#define VIAE_SPATIUM_FLORUM   0.2f
#define VIAE_SPATIUM_RERUM    1.5f

b32
terrenum_res_cellae (
    constans TerrenumRegio* regio,
                       s32  cx,
                       s32  c_z,
               TerrenumRes* res)
{
    i32 h    = _miscere((i32)cx, (i32)c_z, regio->semen + 5000U);
    f32 jx   = _unitas(h);
    f32 j_z  = _unitas(_miscere(h, I, II));
    f32 u    = _unitas(_miscere(h, II, III));
    f32 m    = _unitas(_miscere(h, III, IV));
    f32 x    = ((f32)cx + 0.15f + 0.70f * jx) * TERRENUM_CELLA;
    f32 z    = ((f32)c_z + 0.15f + 0.70f * j_z) * TERRENUM_CELLA;
    f32 y;
    f32 summum;
    f32 schistus;
    f32 tofus  = 0.0f;
    f32 situs  = 0.0f;
    f32 fons   = 0.0f;
    f32 silva;
    f32 saxa;
    f32 scala;
    f32 in_via;

    constans TerrenumFormula* f;
      constans TerrenumForma* posita;
                LocusArboris  q;

    res->genus     = TERRENUM_RES_NULLA;
    res->x         = x;
    res->z         = z;
    res->scala     = 1.0f;
    res->arbor     = ZEPHYRUM;
    res->aetas     = 0.5f;
    res->apertura  = 0.5f;

    f       = _formula_loci(regio, x, z);
    scala   = (0.75f + 0.6f * m) * f->scala_arborum;
    summum  = terrenum_altitudo(regio, x, z);
    y       = terrenum_altitudo_regulae(regio, x, z, summum);

    /* forma posita: nihil in opere nec iuxta; in area eius solae
     * arbores areae desertae */
    posita = terrenum_forma_loci(regio, x, z, NIHIL);
    si (posita)
    {
        f32 a_x = x - posita->x;
        f32 a_z = z - posita->z;
        b32 intra  = posita->area_rerum > 0.0f
            && a_x * a_x + a_z * a_z < posita->area_rerum
                * posita->area_rerum;
        f32 d      = posita->spatium
            ? posita->spatium(posita->datum, a_x, a_z) : 1.0e9f;

        si (intra)
        {
            redde _arbor_areae(regio, posita, f, h, x, z, y, d, res);
        }
        si (d < posita->spatium_rerum)
        {
            redde FALSUM;
        }
    }

    /* via trita: nihil in ea; arbores comam supra eam extendunt, sed
     * truncus et saxa a margine absunt */
    in_via = terrenum_viae_spatium(regio, x, z);
    si (in_via < VIAE_SPATIUM_FLORUM)
    {
        redde FALSUM;
    }

    /* harundines: in ora, paulum sub aqua aut supra */
    si (   f->copia_harundinum > 0.0f && y > regio->aqua - 0.45f
        && y < regio->aqua + f->fascia_harundinum)
    {
        si (_unitas(_miscere(h, V, VI)) < f->copia_harundinum)
        {
            res->genus = TERRENUM_RES_HARUNDO;
            res->scala = 0.7f + 0.6f * m;
            redde VERUM;
        }
    }
    si (y < regio->aqua + 0.2f)
    {
        /* in vado: solae species quae id poscunt */
        q = _locus_arboris(x, z, 0.0f, y - regio->aqua, h);
        redde _copiam_nasci(regio, f, &q, y - regio->aqua, scala,
            res);
    }
    silva = f->arbor == TERRENUM_ARBOR_NULLA ? 0.0f
        : _silva_formulae(regio, f, x, z);
    schistus = _schistus_loci(regio, x, summum, z);
    si (regio->tofus.quota)
    {
        tofus = regio->tofus.quota(regio->tofus.datum, x, summum, z);
        situs = tofus > 0.0f ? terrenum_situs(regio, x, z) : 0.0f;
        si (tofus > 0.0f && regio->tofus.udum)
        {
            fons   = regio->tofus.udum(regio->tofus.udi_datum, x,
                summum, z);
            situs  = fons > 0.0f && fons > situs ? fons : situs;
        }
    }
    si (u < silva * f->copia_silvae
        * (1.0f + regio->petra.copia * schistus)
        * (1.0f + tofus * (situs > 0.0f ? TOFI_SILVA_VALLIS * situs
            : TOFI_SILVA_TABULAE * _siccitas(situs))))
    {
        si (   in_via < VIAE_SPATIUM_RERUM
            || _praeruptum(regio, x, z))
        {
            redde FALSUM;
        }
        res->genus    = TERRENUM_RES_ARBOR;
        res->scala    = scala;
        q             = _locus_arboris(x, z, silva, y - regio->aqua, h);
        q.schistus    = schistus;
        q.petra_nota  = regio->petra.quota != NIHIL;
        _tofum_loci_ponere(regio, tofus, situs, fons, &q);
        /* apertura: densitas silvae loci inversa */
        res->apertura  = 1.0f - q.densitas;
        res->arbor     = _speciem_eligere(regio, f, &q);
        res->aetas     = _aetas_arboris(regio, f, x, z,
            schistus, h);
        redde VERUM;
    }
    q             = _locus_arboris(x, z, silva, y - regio->aqua, h);
    q.schistus    = schistus;
    q.petra_nota  = regio->petra.quota != NIHIL;
    _tofum_loci_ponere(regio, tofus, situs, fons, &q);
    si (   in_via >= VIAE_SPATIUM_RERUM
        && _copiam_nasci(regio, f, &q, y - regio->aqua, scala, res))
    {
        redde VERUM;
    }
    u    = _unitas(_miscere(h, IV, V));
    saxa = terrenum_saxetum(regio, x, z) * f->copia_saxorum
        + (f->copia_saxorum > 0.0f ? 0.006f : 0.0f);
    /* campus saxorum: etiam in plano */
    si (f->copia_saxorum > 1.0f)
    {
        saxa += 0.11f;
    }
    si (u < saxa)
    {
        si (   in_via < VIAE_SPATIUM_RERUM
            || _praeruptum(regio, x, z))
        {
            redde FALSUM;
        }
        res->genus = TERRENUM_RES_SAXUM;
        res->scala = (0.5f + 1.2f * m * m) * f->scala_saxorum;
        redde VERUM;
    }
    si (   f->copia_florum > 0.0f
        && _unitas(_miscere(h, VI, VII)) < f->copia_florum
        && !_praeruptum(regio, x, z))
    {
        res->genus = TERRENUM_RES_FLOS;
        res->scala = 0.7f + 0.6f * m;
        /* color floris: 0, 1 aut 2 */
        res->arbor = _miscere(h, VII, VIII) % III;
        redde VERUM;
    }
    redde FALSUM;
}


/* ==================================================
 * Color soli
 * ================================================== */

interior vacuum
_colorem_miscere (
             f32* c,
    constans f32* b,
             f32  t)
{
    i32 k;

    si (t <= 0.0f)
    {
        redde;
    }
    si (t > 1.0f)
    {
        t = 1.0f;
    }
    per (k = ZEPHYRUM; k < III; k++)
    {
        c[k] += (b[k] - c[k]) * t;
    }
}

/* terra trita: color inter humum et saxum loci; sulci rotarum obscuri
 * et leviter vagantes, medium viae minoris herbosum, margines laceri */
#define SULCUS_A_MEDIA   1.2f
#define SULCI_DIMIDIUM   0.5f

interior vacuum
_viam_pingere (
      constans TerrenumRegio* regio,
    constans TerrenumColores* col,
                         f32  x,
                         f32  z,
                         f32  supra_aquam,
                         f32* rgb)
{
    hic_manens constans f32 HUMUS[III] = { 150.0f, 122.0f, 88.0f };
          TerrenumViaeLocus via;
                        f32 humus[III];
                        f32 w;
                        f32 s;
                        f32 g;
                        i32 k;

    si (   !regio->via.quaerere
        || !regio->via.quaerere(regio->via.datum, x, z, &via)
        || via.genus == TERRENUM_VIAE_PONS || via.spatium > 1.2f)
    {
        redde;
    }
    w = (1.0f - _gradus_lenis(-0.5f, 0.5f, via.spatium + 0.55f
            * _strepitus(x / 1.9f, z / 1.9f, regio->semen + 7001U)))
        * _gradus_lenis(0.0f, 0.5f, supra_aquam);
    si (via.genus == TERRENUM_VIAE_SEMITA)
    {
        w *= 0.7f;
    }
    si (w <= 0.0f)
    {
        redde;
    }
    /* maculae latae et grana parva */
    g = 1.0f + 0.10f * _strepitus(x / 6.0f, z / 6.0f,
            regio->semen + 7002U)
        + 0.10f * _strepitus(x / 0.7f, z / 0.7f, regio->semen + 7003U);
    per (k = ZEPHYRUM; k < III; k++)
    {
        humus[k] = (HUMUS[k] * 0.65f + col->saxum[k] * 0.35f) * g;
    }
    si (   via.genus == TERRENUM_VIAE_HERBOSA
        || via.genus == TERRENUM_VIAE_TRITA)
    {
        f32 m = via.a_media + 0.35f * _strepitus(x / 11.0f, z / 11.0f,
            regio->semen + 7004U);

        s = (f32)fabs((f64)(m - SULCUS_A_MEDIA)) / SULCI_DIMIDIUM;
        s = 1.0f - 0.30f * (1.0f - _gradus_lenis(0.2f, 1.0f, s));
        per (k = ZEPHYRUM; k < III; k++)
        {
            humus[k] *= s;
        }
        si (via.genus == TERRENUM_VIAE_HERBOSA)
        {
            _colorem_miscere(humus, col->gramen, 0.75f
                * (1.0f - _gradus_lenis(0.35f, 0.80f, m + 0.35f
                    * _strepitus(x / 1.3f, z / 1.3f,
                        regio->semen + 7005U))));
        }
    }
    _colorem_miscere(rgb, humus, w);
}

vacuum
terrenum_color_soli (
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z,
                       f32* rgb)
{
    terrenum_color_altitudinis(regio, x, z,
        terrenum_altitudo(regio, x, z), terrenum_clivus(regio, x, z),
        rgb);
}

vacuum
terrenum_color_altitudinis (
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z,
                       f32  altitudo,
                       f32  clivus,
                       f32* rgb)
{
                       f32 a = terrenum_altitudo_regulae(regio,
                                x, z, altitudo) - regio->aqua;
                       f32  w;
    constans TerrenumForma* posita = terrenum_forma_loci(regio, x, z,
        &w);
           TerrenumColores col;

    /* in forma posita color altitudinem terrae NUDAE sequitur: collis
     * castelli herbam regionis suae gerit, non fasciam altiorem
     * (clivus formae manet: latera praerupta saxum sunt) */
    si (posita)
    {
        f32 nuda = terrenum_altitudo_regulae(regio, x, z,
            terrenum_altitudo_nuda(regio, x, z)) - regio->aqua;

        a = w >= 1.0f ? nuda : a + (nuda - a) * w;
    }
    terrenum_colores(regio, x, z, &col);
    rgb[ZEPHYRUM]  = col.harena[ZEPHYRUM];
    rgb[I]         = col.harena[I];
    rgb[II]        = col.harena[II];
    _colorem_miscere(rgb, col.gramen, (a - 0.3f) / 0.7f);
    _colorem_miscere(rgb, col.pratum, (a - 4.0f) / 6.0f);
    _colorem_miscere(rgb, col.siccum, (a - 11.0f) / 5.0f);
    _colorem_miscere(rgb, col.saxum, (a - 17.0f) / 4.0f);
    _colorem_miscere(rgb, col.saxum, (clivus - 0.65f) / 0.35f);
    /* fascia laeta ad pedem operis: viridior et saturior */
    si (posita && posita->luxuria > 0.0f)
    {
        f32 l = terrenum_formae_luxuria(regio, x, z);

        si (l > 0.0f)
        {
            f32 laeta[III];

            laeta[ZEPHYRUM]  = col.gramen[ZEPHYRUM] * 0.62f;
            laeta[I]         = col.gramen[I] * 0.92f;
            laeta[II]        = col.gramen[II] * 0.55f;
            _colorem_miscere(rgb, laeta, 0.75f * l);
        }
    }
    _viam_pingere(regio, &col, x, z, a, rgb);
}


/* ==================================================
 * Aperturae
 * ================================================== */

f32
terrenum_aperturae_altitudo (
    constans TerrenumApertura* a,
                          f32  x,
                          f32  z)
{
    f32 d_x    = x - a->x;
    f32 d_z    = z - a->z;
    f32 ante   = d_x * a->foras_x + d_z * a->foras_z;
    f32 latus  = (f32)fabs((f64)(d_x * a->foras_z - d_z * a->foras_x));
    f32 intus  = ante + a->retro;
    f32 finis  = a->longitudo - ante;
    f32 margo  = a->dimidium
        + a->expansio * (ante > 0.0f ? ante : 0.0f) - latus;

    intus = finis < intus ? finis : intus;
    redde margo < intus ? margo : intus;
}

f32
terrenum_aperturarum_altitudo (
    constans TerrenumApertura* aperturae,
                          i32  numerus,
                          f32  x,
                          f32  z)
{
    f32 altissimum = -1.0e9f;
    i32 k;

    per (k = ZEPHYRUM; aperturae && k < numerus; k++)
    {
        f32 d = terrenum_aperturae_altitudo(&aperturae[k], x, z);

        altissimum = d > altissimum ? d : altissimum;
    }
    redde altissimum;
}

b32
terrenum_apertura_tangit (
    constans TerrenumApertura* a,
                          f32  x0,
                          f32  z0,
                          f32  latus)
{
    /* circulus qui aperturam totam et molem (duas unitates) tegit */
    f32 radius = a->longitudo + a->dimidium
        + a->expansio * a->longitudo + 2.0f;

    redde a->x + radius > x0 && a->x - radius < x0 + latus
        && a->z + radius > z0 && a->z - radius < z0 + latus;
}


/* ==================================================
 * Saxa
 * ================================================== */

#define SAXI_RADIUS_MINIMUS  0.45f
#define SAXI_RADIUS_AUCTUS   1.6f

/* sors eadem ac formae et gyri saxi (terrenum_tesserae.c) */
f32
terrenum_saxi_radius (
    constans TerrenumRegio* regio,
                       s32  cx,
                       s32  c_z,
                       f32  scala)
{
    i32 h = (i32)cx * 73856093u ^ (i32)c_z * 19349663u
        ^ regio->semen * 83492791u;
    f32 pars;

    h     ^= h >> XIII;
    h     *= 0x5bd1e995u;
    h     ^= h >> XV;
    pars  = (f32)((h >> XXIV) & 0xFFu) / 255.0f;
    redde (SAXI_RADIUS_MINIMUS + SAXI_RADIUS_AUCTUS * pars * pars)
        * scala;
}
