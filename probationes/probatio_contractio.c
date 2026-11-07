/* probatio_contractio.c - Probationes structurae, ordinis avidi et
 * tabulae
 *
 * Retia manu facta (catena, anulus, rete toroidale 2x2, stella,
 * disiuncta, scalares) cum ordinibus, sumptibus et tabulis manu
 * computatis. Retia fortuita cum computatione INDEPENDENTI in
 * probatione (indices ut mascae bitorum): quisque gradus clavem
 * avidam minimam habet, sumptus recomputantur, tabula per vitas
 * disiuncta est et primo apto posita. Renumeratio indicum ordinem non
 * mutat; idem rete bis aedificatum idem dat. Saturatio ultra 2^64 et
 * latitudo exacta. Vide lib/contractio.worklog.md.
 */
#include "latina.h"
#include "piscina.h"
#include "credo.h"
#include "sors.h"
#include "magnus.h"
#include "polynomium.h"
#include "congruentia.h"
#include "contractio.h"


/* ==================================================
 * Auxilia
 * ================================================== */

/* rete ex dimensionibus et tensoribus: tensor k = plani[initium_k ..
 * initium_k + longitudines[k]) */
interior ContractioRete*
_rete (
         Piscina* piscina,
    constans i32* dimensiones,
             i32  numerus_indicum,
    constans i32* plani,
    constans i32* longitudines,
             i32  numerus_tensorum)
{
    ContractioRete* rete     = contractio_rete_creare(piscina);
               i32  initium  = ZEPHYRUM;
               i32  j;
               i32  id;

    CREDO_NECESSE_NON_NIHIL(rete);
    per (j = ZEPHYRUM; j < numerus_indicum; j++)
    {
        CREDO_NECESSE(contractio_index_addere(rete, dimensiones[j],
            &id));
        CREDO_NECESSE(id == j);
    }
    per (j = ZEPHYRUM; j < numerus_tensorum; j++)
    {
        CREDO_NECESSE(contractio_tensor_addere(rete, plani + initium,
            longitudines[j], &id));
        CREDO_NECESSE(id == j);
        initium += longitudines[j];
    }
    redde rete;
}

interior ContractioOrdo*
_ordinare (
    ContractioRete* rete,
          Piscina* piscina)
{
    ContractioOptiones  o = contractio_optiones_ordinariae();
        ContractioOrdo* ordo = contractio_ordinare(rete, &o,
            piscina);

    CREDO_NECESSE_NON_NIHIL(ordo);
    redde ordo;
}

/* gradus exspectati: terni (sinister, dexter, effectus) */
interior vacuum
_gradus_probare (
    constans ContractioOrdo* ordo,
              constans i32* exspectati,
                       i32  numerus)
{
    i32 k;
    i32 a;
    i32 b;
    i32 e;

    CREDO_AEQUALIS_I32(contractio_ordo_gradus_numerus(ordo), numerus);
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        CREDO_NECESSE(contractio_ordo_gradus(ordo, k, &a, &b, &e));
        CREDO_AEQUALIS_I32(a, exspectati[III * k]);
        CREDO_AEQUALIS_I32(b, exspectati[III * k + I]);
        CREDO_AEQUALIS_I32(e, exspectati[III * k + II]);
    }
    CREDO_FALSUM(contractio_ordo_gradus(ordo, numerus, &a, &b, &e));
}

interior vacuum
_sumptus_probare (
    constans ContractioOrdo* ordo,
                       i64  apex,
                       i64  octeti,
                       i64  multiplicationes,
                       i32  latitudo)
{
    ContractioSumptus s = contractio_sumptus(ordo);

    CREDO_AEQUALIS_I64(s.apex, apex);
    CREDO_AEQUALIS_I64(s.octeti_officinae, octeti);
    CREDO_AEQUALIS_I64(s.multiplicationes, multiplicationes);
    CREDO_AEQUALIS_I32(s.latitudo, latitudo);
}

/* sedes exspectatae intermediorum primus, primus + 1, ...: bini
 * (offset, elementa); initiales et ultra finem refutantur */
interior vacuum
_sedes_probare (
    constans ContractioOrdo* ordo,
                       i32  primus,
              constans i64* exspectatae,
                       i32  numerus)
{
    i64 offset;
    i64 elementa;
    i32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        CREDO_NECESSE(contractio_ordo_sedes(ordo, primus + k, &offset,
            &elementa));
        CREDO_AEQUALIS_I64(offset, exspectatae[II * k]);
        CREDO_AEQUALIS_I64(elementa, exspectatae[II * k + I]);
    }
    CREDO_FALSUM(contractio_ordo_sedes(ordo, primus + numerus, &offset,
        &elementa));
    si (primus > ZEPHYRUM)
    {
        CREDO_FALSUM(contractio_ordo_sedes(ordo, primus - I, &offset,
            &elementa));
        CREDO_FALSUM(contractio_ordo_sedes(ordo, ZEPHYRUM, &offset,
            &elementa));
    }
}


/* ==================================================
 * Retia manu computata
 * ================================================== */

interior vacuum
_probare_optiones (
    CredoContextus* c)
{
    ContractioOptiones o = contractio_optiones_ordinariae();

    (vacuum)c;
    CREDO_AEQUALIS_I32(o.methodus, CONTRACTIO_AVIDUS);
    CREDO_AEQUALIS_I32(o.conatus, XVI);
    CREDO_AEQUALIS_I64(o.semen, CONTRACTIO_SEMEN_ORDINARIUM);
    CREDO_AEQUALIS_I64(o.octeti_maximi, CONTRACTIO_SATURATUM);
    CREDO_AEQUALIS_I32(o.candidatus, CONTRACTIO_CANDIDATUS_OMNES);
    CREDO_AEQUALIS_I64(o.limen, CONTRACTIO_LIMEN_ORDINARIUM);
}

/* v0(a) M1(a,b) M2(b,c) v3(c), dimensiones 2, 3, 4: paria (0,1) et
 * (2,3) ambo 3 elementa - id minor vincit. Catena quinque (omnia 2):
 * (0,1) et (3,4) aequales; deinde (2,5) ante (3,4) per id minorem;
 * deinde (3,4) ante (3,6) per id maiorem. Tabula: 7 in offset 0
 * (spatium a 5 liberatum) reutitur. */
interior vacuum
_probare_catenam (
    CredoContextus* c)
{
         Piscina* piscina  = c->piscina;
    constans i32  d3[]     = { II, III, IV };
    constans i32  p3[]     = { 0, 0, I, I, II, II };
    constans i32  l3[]     = { I, II, II, I };
    constans i32  g3[]     = { 0, I, IV, II, III, V, IV, V, VI };
    constans i64  s3[]     = { 0, III, III, III, VI, I };
    constans i32  d5[]     = { II, II, II, II };
    constans i32  p5[]     = { 0, 0, I, I, II, II, III, III };
    constans i32  l5[]     = { I, II, II, II, I };
    constans i32  g5[] = { 0, I, V, II, V, VI, III, IV, VII, VI, VII,
        VIII };
      constans i64  s5[] = { 0, II, II, II, 0, II, IV, I };
    ContractioOrdo* ordo;

    ordo = _ordinare(_rete(piscina, d3, III, p3, l3, IV), piscina);
    _gradus_probare(ordo, g3, III);
    _sumptus_probare(ordo, III, XXVIII, XXI, II);
    _sedes_probare(ordo, IV, s3, III);

    ordo = _ordinare(_rete(piscina, d5, IV, p5, l5, V), piscina);
    _gradus_probare(ordo, g5, IV);
    _sumptus_probare(ordo, II, XX, XIV, I);
    _sedes_probare(ordo, V, s5, IV);
}

/* T0(a,b) T1(b,c) T2(c,d) T3(d,a), dimensiones 2, 3, 5, 7 */
interior vacuum
_probare_anulum (
    CredoContextus* c)
{
           Piscina* piscina  = c->piscina;
      constans i32  d[]      = { II, III, V, VII };
      constans i32  p[]      = { 0, I, I, II, II, III, III, 0 };
      constans i32  l[]      = { II, II, II, II };
      constans i32  g[]      = { 0, I, IV, II, III, V, IV, V, VI };
      constans i64  s[]      = { 0, X, X, X, XX, I };
    ContractioOrdo* ordo;

    ordo = _ordinare(_rete(piscina, d, IV, p, l, IV), piscina);
    _gradus_probare(ordo, g, III);
    _sumptus_probare(ordo, X, LXXXIV, CX, IV);
    _sedes_probare(ordo, IV, s, III);
}

/* rete toroidale 2x2: inter vicinos DUO indices (h, h' dimensionis 2;
 * v, v' dimensionis 3) - paria plures indices communes habent */
interior vacuum
_probare_torum (
    CredoContextus* c)
{
         Piscina* piscina  = c->piscina;
    constans i32  d[]      = { II, II, II, II, III, III, III, III };
    constans i32  p[] = { 0, I, IV, V, 0, I, VI, VII, II, III, IV, V,
        II,
        III, VI, VII };
      constans i32  l[] = { IV, IV, IV, IV };
      constans i32  g[] = { 0, II, IV, I, III, V, IV, V, VI };
      constans i64  s[] = { 0, XVI, XVI, XVI, XXXII, I };
    ContractioOrdo* ordo;

    ordo = _ordinare(_rete(piscina, d, VIII, p, l, IV), piscina);
    _gradus_probare(ordo, g, III);
    _sumptus_probare(ordo, XVI, CXXXII, CCCIV, IV);
    _sedes_probare(ordo, IV, s, III);
}

/* centrum C(a,b,c,d) cum quattuor foliis, dimensiones 2, 3, 4, 5:
 * folium maximum primum; 7 in offset 0 reutitur, 8 in 2 */
interior vacuum
_probare_stellam (
    CredoContextus* c)
{
         Piscina* piscina  = c->piscina;
    constans i32  d[]      = { II, III, IV, V };
    constans i32  p[]      = { 0, I, II, III, 0, I, II, III };
    constans i32  l[]      = { IV, I, I, I, I };
    constans i32  g[] = { 0, IV, V, III, V, VI, II, VI, VII, I, VII,
        VIII };
      constans i64  s[] = { 0, XXIV, XXIV, VI, 0, II, II, I };
    ContractioOrdo* ordo;

    ordo = _ordinare(_rete(piscina, d, IV, p, l, V), piscina);
    _gradus_probare(ordo, g, IV);
    _sumptus_probare(ordo, XXIV, CXX, CLII, V);
    _sedes_probare(ordo, V, s, IV);
}

/* componentes disiunctae (productum externum in fine) et tensores
 * sine indicibus */
interior vacuum
_probare_disiunctas (
    CredoContextus* c)
{
         Piscina* piscina  = c->piscina;
    constans i32  d1[]     = { II, III, V };
    constans i32  p1[]     = { 0, I, 0, I, II, II };
    constans i32  l1[]     = { II, II, I, I };
    constans i32  g1[]     = { 0, I, IV, II, III, V, IV, V, VI };
    constans i64  s1[]     = { 0, I, I, I, II, I };
    constans i32  d2[]     = { VII };
    constans i32  p2[]     = { 0, 0 };
    constans i32  l2[]     = { 0, 0, I, I, 0 };
    constans i32  g2[] = { II, III, V, 0, I, VI, IV, V, VII, VI, VII,
        VIII };
      constans i64  s2[] = { 0, I, I, I, II, I, 0, I };
    ContractioOrdo* ordo;

    ordo = _ordinare(_rete(piscina, d1, III, p1, l1, IV), piscina);
    _gradus_probare(ordo, g1, III);
    _sumptus_probare(ordo, I, XII, XII, 0);
    _sedes_probare(ordo, IV, s1, III);

    ordo = _ordinare(_rete(piscina, d2, I, p2, l2, V), piscina);
    _gradus_probare(ordo, g2, IV);
    _sumptus_probare(ordo, I, XII, X, 0);
    _sedes_probare(ordo, V, s2, IV);
}

/* rete vacuum, scalaris solus, duo scalares */
interior vacuum
_probare_vacuum (
    CredoContextus* c)
{
           Piscina* piscina  = c->piscina;
      constans i32  nulli[]  = { 0 };
      constans i32  l1[]     = { 0 };
      constans i32  l2[]     = { 0, 0 };
      constans i32  g2[]     = { 0, I, II };
      constans i64  s2[]     = { 0, I };
    ContractioRete* rete;
    ContractioOrdo* ordo;
               i64  offset;
               i64  elementa;

    rete = contractio_rete_creare(piscina);
    CREDO_VERUM(contractio_rete_clausum(rete));
    ordo = _ordinare(rete, piscina);
    _gradus_probare(ordo, NIHIL, 0);
    _sumptus_probare(ordo, 0, 0, 0, 0);
    CREDO_FALSUM(contractio_ordo_sedes(ordo, 0, &offset, &elementa));
    CREDO_NON_NIHIL(contractio_officina_creare(ordo, 0, piscina));

    ordo = _ordinare(_rete(piscina, nulli, 0, nulli, l1, I), piscina);
    _gradus_probare(ordo, NIHIL, 0);
    _sumptus_probare(ordo, 0, 0, 0, 0);
    CREDO_FALSUM(contractio_ordo_sedes(ordo, 0, &offset, &elementa));
    CREDO_NON_NIHIL(contractio_officina_creare(ordo, 0, piscina));

    ordo = _ordinare(_rete(piscina, nulli, 0, nulli, l2, II), piscina);
    _gradus_probare(ordo, g2, I);
    _sumptus_probare(ordo, I, IV, I, 0);
    _sedes_probare(ordo, II, s2, I);

    _sumptus_probare(NIHIL, 0, 0, 0, 0);
    CREDO_AEQUALIS_I32(contractio_ordo_gradus_numerus(NIHIL), 0);
}


/* ==================================================
 * Saturatio et latitudo exacta
 * ================================================== */

interior vacuum
_probare_saturata (
    CredoContextus* c)
{
         Piscina* piscina  = c->piscina;
    constans i32  t        = (i32)3486784401UL;              /* 3^20 */
    constans i32  vicies   = (i32)0x100000UL;           /* 2^20 */
    constans i32  tricies  = (i32)0x40000000UL;        /* 2^30 */
    constans i32  tres[]   = { t, t, t, t };
    constans i32  ps[]     = { 0, I, II, III, 0, I, II, III };
    constans i32  ls[]     = { IV, I, I, I, I };
    constans i32  gs[] = { 0, I, V, II, V, VI, III, VI, VII, IV, VII,
        VIII };
    constans i32 dv[] = { vicies, vicies, vicies, vicies, vicies,
        vicies };
    constans i32 pv[] = { 0, I, II, III, II, III, IV, V, IV, V, 0, I };
    constans i32 lv[] = { IV, IV, IV };
    constans i32 pt[] = { 0, I, I, II, II, 0 };
    constans i32 lt[] = { II, II, II };
    constans i32 ge[] = { 0, I, III, II, III, IV };
    constans i32 de[] = { (i32)42007935UL, (i32)0xFFFFFFFFUL,
        (i32)0xFFFFFFFFUL, (i32)65537UL, (i32)6700417UL };
    constans i32  pe[]  = { 0, I, II, I, II, III, IV, III, IV, 0 };
    constans i32  le[]  = { III, IV, III };
    constans i32  dn[]  = { tricies, tricies, tricies };
    constans i32  pn[]  = { 0, I, II, 0, I, II };
    constans i32  ln[]  = { III, III };
    constans i32  gn[]  = { 0, I, II };
    constans i64  tt    = (i64)t * (i64)t;               /* 3^40 < 2^64 */
             i64  sedes_t[IV];
    ContractioOrdo* ordo;
               i64  offset;
               i64  elementa;

    /* stella 3^20: primus effectus 3^60 (saturatus), latitudo
     * ceil(60 log2 3) = 96; omnes claves saturatae -> id minimi */
    ordo = _ordinare(_rete(piscina, tres, IV, ps, ls, V), piscina);
    _gradus_probare(ordo, gs, IV);
    _sumptus_probare(ordo, CONTRACTIO_SATURATUM, CONTRACTIO_SATURATUM,
        CONTRACTIO_SATURATUM, XCVI);
    CREDO_FALSUM(contractio_ordo_sedes(ordo, V, &offset, &elementa));
    CREDO_NIHIL(contractio_officina_creare(ordo, CONTRACTIO_SATURATUM,
        piscina));

    /* trigonum indicum binorum 2^20: intermedius 2^80, latitudo 80 */
    ordo = _ordinare(_rete(piscina, dv, VI, pv, lv, III), piscina);
    _gradus_probare(ordo, ge, II);
    _sumptus_probare(ordo, CONTRACTIO_SATURATUM, CONTRACTIO_SATURATUM,
        CONTRACTIO_SATURATUM, LXXX);

    /* trigonum 3^20: intermedius 3^40 CAPIT (latitudo 64), sed tabula
     * 3^40 + 1 elementorum in octetis saturatur; sedes tamen notae */
    ordo = _ordinare(_rete(piscina, tres, III, pt, lt, III), piscina);
    _gradus_probare(ordo, ge, II);
    _sumptus_probare(ordo, tt, CONTRACTIO_SATURATUM,
        CONTRACTIO_SATURATUM,
        LXIV);
    sedes_t[0]    = 0;
    sedes_t[I]    = tt;
    sedes_t[II]   = tt;
    sedes_t[III]  = I;
    _sedes_probare(ordo, III, sedes_t, II);

    /* intermedius EXACTE 2^64 - 1 = 42007935 * 65537 * 6700417:
     * valor saturato aequalis, latitudo 64 per magnum */
    ordo = _ordinare(_rete(piscina, de, V, pe, le, III), piscina);
    _gradus_probare(ordo, ge, II);
    _sumptus_probare(ordo, CONTRACTIO_SATURATUM, CONTRACTIO_SATURATUM,
        CONTRACTIO_SATURATUM, LXIV);

    /* multiplicationes 2^90 saturatae, tabula unius elementi:
     * officina tamen refutatur */
    ordo = _ordinare(_rete(piscina, dn, III, pn, ln, II), piscina);
    _gradus_probare(ordo, gn, I);
    _sumptus_probare(ordo, I, IV, CONTRACTIO_SATURATUM, 0);
    CREDO_NIHIL(contractio_officina_creare(ordo, CONTRACTIO_SATURATUM,
        piscina));
}


/* ==================================================
 * Retia fortuita: computatio independens
 * ================================================== */

#define FORTUITI_TENSORES XII
#define FORTUITI_INDICES  XX

nomen structura {
    i32 numerus_indicum;
    i32 numerus_tensorum;
    i32 dimensiones[FORTUITI_INDICES];
    i32 plani[II * FORTUITI_INDICES];
    i32 longitudines[FORTUITI_TENSORES];
} Fortuitum;

/* n tensores (2..12), m indices (0..20) dimensionis 1..4 inter duos
 * tensores distinctos fortuitos; ordo indicum in tensore permixtus */
interior vacuum
_fortuitum (
         Sors* s,
    Fortuitum* f)
{
    i32 tabula[FORTUITI_TENSORES][II * FORTUITI_INDICES];
    i32 numeri[FORTUITI_TENSORES];
    i32 j;
    i32 k;
    i32 initium = ZEPHYRUM;

    f->numerus_tensorum  = II + sors_intra(s, XI);
    f->numerus_indicum   = sors_intra(s, XXI);
    per (k = ZEPHYRUM; k < f->numerus_tensorum; k++)
    {
        numeri[k] = ZEPHYRUM;
    }
    per (j = ZEPHYRUM; j < f->numerus_indicum; j++)
    {
        i32 a = sors_intra(s, f->numerus_tensorum);
        i32 b = sors_intra(s, f->numerus_tensorum - I);

        si (b >= a)
        {
            b++;
        }
        f->dimensiones[j]       = I + sors_intra(s, IV);
        tabula[a][numeri[a]++]  = j;
        tabula[b][numeri[b]++]  = j;
    }
    per (k = ZEPHYRUM; k < f->numerus_tensorum; k++)
    {
        per (j = numeri[k]; j > I; j--)
        {
            i32 r = sors_intra(s, j);
            i32 x = tabula[k][j - I];

            tabula[k][j - I]  = tabula[k][r];
            tabula[k][r]      = x;
        }
        f->longitudines[k] = numeri[k];
        per (j = ZEPHYRUM; j < numeri[k]; j++)
        {
            f->plani[initium++] = tabula[k][j];
        }
    }
}

interior ContractioRete*
_rete_fortuitum (
               Piscina* piscina,
    constans Fortuitum* f)
{
    redde _rete(piscina, f->dimensiones, f->numerus_indicum, f->plani,
        f->longitudines, f->numerus_tensorum);
}

interior i64
_productum (
    constans Fortuitum* f,
                   i32  masca)
{
    i64 p = I;
    i32 j;

    per (j = ZEPHYRUM; j < f->numerus_indicum; j++)
    {
        si ((masca >> j) & I)
        {
            p *= f->dimensiones[j];
        }
    }
    redde p;
}

interior i32
_bita (
    i64 x)
{
    i32 n = ZEPHYRUM;

    dum (x != ZEPHYRUM)
    {
        n++;
        x >>= I;
    }
    redde n;
}

/* ordo et tabula contra computationem independentem */
interior vacuum
_independens_probare (
    constans ContractioOrdo* ordo,
          constans Fortuitum* f,
                         b32  clavis_avida)
{
                  i32 masca[II * FORTUITI_TENSORES];
                  b32 vivus[II * FORTUITI_TENSORES];
                  i32 natus[II * FORTUITI_TENSORES];
                  i32 mortuus[II * FORTUITI_TENSORES];
                  i64 offsets[II * FORTUITI_TENSORES];
                  i64 magnitudines[II * FORTUITI_TENSORES];
                  i32 n                 = f->numerus_tensorum;
                  i32 gradus            = n - I;
                  i64 multiplicationes  = ZEPHYRUM;
                  i64 apex              = ZEPHYRUM;
                  i64 summum            = ZEPHYRUM;
                  i32 latitudo          = ZEPHYRUM;
                  i32 initium           = ZEPHYRUM;
                  i32 s;
                  i32 j;
                  i32 k;
                  i32 x;
                  i32 y;
    ContractioSumptus sumptus = contractio_sumptus(ordo);

    per (k = ZEPHYRUM; k < n; k++)
    {
        constans i32* lista;
                 i32  longitudo;

        /* initiales: indices ordine vocantis */
        CREDO_NECESSE(contractio_ordo_indices(ordo, k, &lista,
            &longitudo));
        CREDO_AEQUALIS_I32(longitudo, f->longitudines[k]);
        masca[k] = ZEPHYRUM;
        per (j = ZEPHYRUM; j < f->longitudines[k]; j++)
        {
            masca[k] |= (i32)I << f->plani[initium + j];
            CREDO_AEQUALIS_I32(lista[j], f->plani[initium + j]);
        }
        initium   += f->longitudines[k];
        vivus[k]  = VERUM;
    }
    CREDO_AEQUALIS_I32(contractio_ordo_gradus_numerus(ordo), gradus);
    per (s = ZEPHYRUM; s < gradus; s++)
    {
        i32 a;
        i32 b;
        i32 e;
        i64 clavis;
        b32 vicini = FALSUM;

        CREDO_NECESSE(contractio_ordo_gradus(ordo, s, &a, &b, &e));
        CREDO_NECESSE(e == n + s && a < b && b < e);
        CREDO_NECESSE(vivus[a] && vivus[b]);

        /* clavis avida: nullum par candidatum minus */
        clavis = _productum(f, masca[a] ^ masca[b]);
        si (!clavis_avida)
        {
            /* ordo non avidus (T5b): solum pars et sumptus probantur */
            vicini = FALSUM;
        }
        alioquin
        {
        per (x = ZEPHYRUM; x < e; x++)
        {
            per (y = x + I; y < e; y++)
            {
                si (vivus[x] && vivus[y] && (masca[x] & masca[y]) != 0)
                {
                    vicini = VERUM;
                }
            }
        }
        si (vicini)
        {
            CREDO_VERUM((masca[a] & masca[b]) != 0);
        }
        per (x = ZEPHYRUM; x < e; x++)
        {
            per (y = x + I; y < e; y++)
            {
                i64 k2;

                si (   !vivus[x] || !vivus[y]
                    || (vicini && (masca[x] & masca[y]) == 0))
                {
                    perge;
                }
                k2 = _productum(f, masca[x] ^ masca[y]);
                CREDO_VERUM(k2 > clavis
                    || (k2 == clavis && (x > a || (x == a && y >= b))));
            }
        }
        }

        masca[e]          = masca[a] ^ masca[b];
        multiplicationes  += _productum(f, masca[a] | masca[b]);
        si (clavis > apex)
        {
            apex = clavis;
        }
        si (_bita(clavis - I) > latitudo)
        {
            latitudo = _bita(clavis - I);
        }
        vivus[a]    = FALSUM;
        vivus[b]    = FALSUM;
        vivus[e]    = VERUM;
        natus[e]    = s;
        mortuus[e]  = gradus;
        si (a >= n)
        {
            mortuus[a] = s;
        }
        si (b >= n)
        {
            mortuus[b] = s;
        }
        CREDO_NECESSE(contractio_ordo_sedes(ordo, e, &offsets[e],
            &magnitudines[e]));
        CREDO_AEQUALIS_I64(magnitudines[e], clavis);
        si (offsets[e] + magnitudines[e] > summum)
        {
            summum = offsets[e] + magnitudines[e];
        }

        /* intermedius: differentia symmetrica, ordine id ascendente */
        {
            constans i32* lista;
                     i32  longitudo;
                     i32  masca_listae = ZEPHYRUM;

            CREDO_NECESSE(contractio_ordo_indices(ordo, e, &lista,
                &longitudo));
            per (j = ZEPHYRUM; j < longitudo; j++)
            {
                masca_listae |= (i32)I << lista[j];
                si (j > ZEPHYRUM)
                {
                    CREDO_VERUM(lista[j - I] < lista[j]);
                }
            }
            CREDO_AEQUALIS_I32(masca_listae, masca[e]);
        }
    }
    {
        constans i32* lista      = NIHIL;
                 i32  longitudo  = (i32)0xDEADUL;

        CREDO_FALSUM(contractio_ordo_indices(ordo, n + gradus, &lista,
            &longitudo));
        CREDO_AEQUALIS_I32(longitudo, (i32)0xDEADUL);
    }
    CREDO_AEQUALIS_I64(sumptus.apex, apex);
    CREDO_AEQUALIS_I64(sumptus.multiplicationes, multiplicationes);
    CREDO_AEQUALIS_I32(sumptus.latitudo, latitudo);
    CREDO_AEQUALIS_I64(sumptus.octeti_officinae, summum * IV);

    /* tabula: vitae superpositae -> intervalla disiuncta; offset
     * primum aptum inter vivos ad natum */
    per (x = n; x < n + gradus; x++)
    {
        per (y = n; y < n + gradus; y++)
        {
            si (   x == y || natus[x] > mortuus[y]
                || natus[y] > mortuus[x])
            {
                perge;
            }
            CREDO_VERUM(offsets[x] + magnitudines[x] <= offsets[y]
                || offsets[y] + magnitudines[y] <= offsets[x]);
        }
        per (y = n - I; y < n + gradus; y++)
        {
            i64 locus;
            b32 aptus = VERUM;

            si (y == n - I)
            {
                locus = ZEPHYRUM;
            }
            alioquin
            {
                si (natus[y] >= natus[x] || mortuus[y] < natus[x])
                {
                    perge;
                }
                locus = offsets[y] + magnitudines[y];
            }
            si (locus >= offsets[x])
            {
                perge;
            }
            per (k = n; k < n + gradus; k++)
            {
                si (   natus[k] < natus[x] && mortuus[k] >= natus[x]
                    && locus < offsets[k] + magnitudines[k]
                    && offsets[k] < locus + magnitudines[x])
                {
                    aptus = FALSUM;
                }
            }
            CREDO_FALSUM(aptus);
        }
    }
}

interior vacuum
_independens_probare_avide (
     constans ContractioOrdo* ordo,
          constans Fortuitum* f)
{
    _independens_probare(ordo, f, VERUM);
}

interior vacuum
_probare_fortuita (
    CredoContextus* c)
{
    Piscina* piscina = c->piscina;
       Sors  s;
        i32  t;

    sors_seminare(&s, (i64)MMXXVI, ZEPHYRUM);
    per (t = ZEPHYRUM; t < CCC; t++)
    {
        Fortuitum f;

        _fortuitum(&s, &f);
        _independens_probare_avide(_ordinare(_rete_fortuitum(piscina,
            &f),
            piscina), &f);
    }
}

/* idem rete bis; deinde indices renumerati: gradus, sumptus, sedes
 * aequales */
interior vacuum
_ordines_aequales (
    constans ContractioOrdo* o1,
    constans ContractioOrdo* o2)
{
    ContractioSumptus s1 = contractio_sumptus(o1);
    ContractioSumptus s2 = contractio_sumptus(o2);
                  i32 numerus  =
                      contractio_ordo_gradus_numerus(o1);
                  i32 k;

    CREDO_AEQUALIS_I32(contractio_ordo_gradus_numerus(o2), numerus);
    CREDO_AEQUALIS_I64(s1.apex, s2.apex);
    CREDO_AEQUALIS_I64(s1.octeti_officinae, s2.octeti_officinae);
    CREDO_AEQUALIS_I64(s1.multiplicationes, s2.multiplicationes);
    CREDO_AEQUALIS_I32(s1.latitudo, s2.latitudo);
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        i32 a1;
        i32 b1;
        i32 e1;
        i32 a2;
        i32 b2;
        i32 e2;
        i64 f1;
        i64 m1;
        i64 f2;
        i64 m2;

        CREDO_NECESSE(contractio_ordo_gradus(o1, k, &a1, &b1, &e1));
        CREDO_NECESSE(contractio_ordo_gradus(o2, k, &a2, &b2, &e2));
        CREDO_AEQUALIS_I32(a1, a2);
        CREDO_AEQUALIS_I32(b1, b2);
        CREDO_AEQUALIS_I32(e1, e2);
        CREDO_NECESSE(contractio_ordo_sedes(o1, e1, &f1, &m1));
        CREDO_NECESSE(contractio_ordo_sedes(o2, e2, &f2, &m2));
        CREDO_AEQUALIS_I64(f1, f2);
        CREDO_AEQUALIS_I64(m1, m2);
    }
}

interior vacuum
_probare_permutationem (
    CredoContextus* c)
{
    Piscina* piscina = c->piscina;
       Sors  s;
        i32  t;

    sors_seminare(&s, (i64)MMXXVII, ZEPHYRUM);
    per (t = ZEPHYRUM; t < CC; t++)
    {
             Fortuitum  f;
             Fortuitum  g;
                   i32  permutatio[FORTUITI_INDICES];
                   i32  j;
                   i32  initium = ZEPHYRUM;
        ContractioOrdo* o1;
        ContractioOrdo* o2;
        ContractioOrdo* o3;

        _fortuitum(&s, &f);
        per (j = ZEPHYRUM; j < f.numerus_indicum; j++)
        {
            permutatio[j] = j;
        }
        per (j = f.numerus_indicum; j > I; j--)
        {
            i32 r = sors_intra(&s, j);
            i32 x = permutatio[j - I];

            permutatio[j - I]  = permutatio[r];
            permutatio[r]      = x;
        }
        g = f;
        per (j = ZEPHYRUM; j < f.numerus_indicum; j++)
        {
            g.dimensiones[permutatio[j]] = f.dimensiones[j];
        }
        per (j = ZEPHYRUM; j < f.numerus_tensorum; j++)
        {
            initium += f.longitudines[j];
        }
        per (j = ZEPHYRUM; j < initium; j++)
        {
            g.plani[j] = permutatio[f.plani[j]];
        }
        o1 = _ordinare(_rete_fortuitum(piscina, &f), piscina);
        o2 = _ordinare(_rete_fortuitum(piscina, &f), piscina);
        o3 = _ordinare(_rete_fortuitum(piscina, &g), piscina);
        _ordines_aequales(o1, o2);
        _ordines_aequales(o1, o3);
    }
}


/* ==================================================
 * Refutationes et officina
 * ================================================== */

interior vacuum
_probare_refutationes (
    CredoContextus* c)
{
               Piscina* piscina = c->piscina;
        ContractioRete* rete;
    ContractioOptiones  o = contractio_optiones_ordinariae();
                   i32  a;
                   i32  b;
                   i32  d;
                   i32  id = (i32)0xDEADUL;
                   i32  indices[III];

    CREDO_NIHIL(contractio_rete_creare(NIHIL));
    rete = contractio_rete_creare(piscina);
    CREDO_FALSUM(contractio_index_addere(rete, 0, &id));
    CREDO_AEQUALIS_I32(id, (i32)0xDEADUL);
    CREDO_FALSUM(contractio_index_addere(rete, II, NIHIL));
    CREDO_FALSUM(contractio_index_addere(NIHIL, II, &id));
    CREDO_VERUM(contractio_index_addere(rete, II, &a));
    CREDO_VERUM(contractio_index_addere(rete, (i32)0xFFFFFFFFUL, &b));
    CREDO_AEQUALIS_I32(a, 0);
    CREDO_AEQUALIS_I32(b, I);

    /* index bis, index ignotus, indices NIHIL: rete non mutatur */
    indices[0]   = a;
    indices[I]   = b;
    indices[II]  = b;
    CREDO_FALSUM(contractio_tensor_addere(rete, indices, III, &id));
    indices[II] = a;
    CREDO_FALSUM(contractio_tensor_addere(rete, indices, III, &id));
    indices[I] = VII;
    CREDO_FALSUM(contractio_tensor_addere(rete, indices, II, &id));
    CREDO_FALSUM(contractio_tensor_addere(rete, NIHIL, I, &id));
    CREDO_AEQUALIS_I32(id, (i32)0xDEADUL);

    /* apertum: ordinare refutat, rete mutabile manet */
    indices[I] = b;
    CREDO_VERUM(contractio_tensor_addere(rete, indices, II, &id));
    CREDO_AEQUALIS_I32(id, 0);
    CREDO_FALSUM(contractio_rete_clausum(rete));
    CREDO_NIHIL(contractio_ordinare(rete, &o, piscina));
    CREDO_VERUM(contractio_tensor_addere(rete, indices, II, &id));
    CREDO_AEQUALIS_I32(id, I);
    CREDO_VERUM(contractio_rete_clausum(rete));

    /* usus tertius */
    CREDO_FALSUM(contractio_tensor_addere(rete, indices, I, &id));
    CREDO_AEQUALIS_I32(id, I);

    /* index sine usu: non clausum */
    CREDO_VERUM(contractio_index_addere(rete, III, &d));
    CREDO_FALSUM(contractio_rete_clausum(rete));
    indices[0] = d;
    CREDO_VERUM(contractio_tensor_addere(rete, indices, I, &id));
    CREDO_VERUM(contractio_tensor_addere(rete, indices, I, &id));
    CREDO_VERUM(contractio_rete_clausum(rete));

    /* optiones invalidae: refutatae ante congelationem */
    o.methodus = 0;
    CREDO_NIHIL(contractio_ordinare(rete, &o, piscina));
    o.methodus = III;
    CREDO_NIHIL(contractio_ordinare(rete, &o, piscina));
    CREDO_NIHIL(contractio_ordinare(rete, NIHIL, piscina));
    o = contractio_optiones_ordinariae();
    CREDO_NIHIL(contractio_ordinare(rete, &o, NIHIL));
    CREDO_NIHIL(contractio_ordinare(NIHIL, &o, piscina));
    CREDO_VERUM(contractio_index_addere(rete, II, &id));
    indices[0] = id;
    CREDO_VERUM(contractio_tensor_addere(rete, indices, I, &id));
    CREDO_VERUM(contractio_tensor_addere(rete, indices, I, &id));

    /* post ordinare: immutabile; ordinare iterum licet */
    CREDO_NON_NIHIL(contractio_ordinare(rete, &o, piscina));
    CREDO_FALSUM(contractio_index_addere(rete, II, &id));
    CREDO_FALSUM(contractio_tensor_addere(rete, NIHIL, 0, &id));
    CREDO_NON_NIHIL(contractio_ordinare(rete, &o, piscina));
}

interior vacuum
_probare_officinam (
    CredoContextus* c)
{
               Piscina* piscina  = c->piscina;
          constans i32  d[]      = { II, III, IV };
          constans i32  p[]      = { 0, 0, I, I, II, II };
          constans i32  l[]      = { I, II, II, I };
        ContractioRete* rete     = _rete(piscina, d, III, p, l, IV);
        ContractioOrdo* ordo     = _ordinare(rete, piscina);
    ContractioOfficina* officina;

    CREDO_NIHIL(contractio_officina_creare(ordo, XXVII, piscina));
    CREDO_NIHIL(contractio_officina_creare(NIHIL, C, piscina));
    CREDO_NIHIL(contractio_officina_creare(ordo, C, NIHIL));
    officina = contractio_officina_creare(ordo, XXVIII, piscina);
    CREDO_NON_NIHIL(officina);
}

/* cauda scalarium: ordo septem (paria id minimorum) et 4000 scalares
 * sine scansione O(L^2) per gradum (ante: ~14 s) */
interior vacuum
_ordinare_multos_vacuos (
    Piscina* piscina)
{
    ContractioRete* rete = contractio_rete_creare(piscina);
               i32  id;
               i32  k;

    per (k = ZEPHYRUM; k < (i32)4000UL; k++)
    {
        (vacuum)contractio_tensor_addere(rete, NIHIL, ZEPHYRUM, &id);
    }
    (vacuum)_ordinare(rete, piscina);
}

interior vacuum
_probare_vacuos_multos (
    CredoContextus* c)
{
         Piscina* piscina  = c->piscina;
    constans i32  nulli[]  = { 0 };
    constans i32  l[]      = { 0, 0, 0, 0, 0, 0, 0 };
    constans i32  g[]     = { 0, I, VII, II, III, VIII, IV, V, IX, VI,
        VII,
        X, VIII, IX, XI, X, XI, XII };
    ContractioOrdo* ordo;

    ordo = _ordinare(_rete(piscina, nulli, 0, nulli, l, VII), piscina);
    _gradus_probare(ordo, g, VI);
    _sumptus_probare(ordo, I, XVI, VI, 0);
    CREDO_NON_PENDET(_ordinare_multos_vacuos(piscina), MM);
}


/* ==================================================
 * Exsecutio (T3)
 * ================================================== */

#define PARVI_TENSORES VII
#define PARVI_INDICES  IX

/* rete parvum pro vi bruta: n tensores (1..7), m indices (0..9; n ==
 * 1 -> 0) dimensionis 1..3 */
interior vacuum
_fortuitum_parvum (
         Sors* s,
    Fortuitum* f)
{
    i32 tabula[PARVI_TENSORES][II * PARVI_INDICES];
    i32 numeri[PARVI_TENSORES];
    i32 j;
    i32 k;
    i32 initium = ZEPHYRUM;

    f->numerus_tensorum = I + sors_intra(s, PARVI_TENSORES);
    f->numerus_indicum  = f->numerus_tensorum == I ? ZEPHYRUM
        : sors_intra(s, PARVI_INDICES + I);
    per (k = ZEPHYRUM; k < f->numerus_tensorum; k++)
    {
        numeri[k] = ZEPHYRUM;
    }
    per (j = ZEPHYRUM; j < f->numerus_indicum; j++)
    {
        i32 a = sors_intra(s, f->numerus_tensorum);
        i32 b = sors_intra(s, f->numerus_tensorum - I);

        si (b >= a)
        {
            b++;
        }
        f->dimensiones[j]       = I + sors_intra(s, V);
        tabula[a][numeri[a]++]  = j;
        tabula[b][numeri[b]++]  = j;
    }

    /* dimensiones 1..5, sed assignationes vis brutae <= 2^16:
     * dimensio maxima minuitur donec productum capit */
    per (;;)
    {
        i64 productum  = I;
        i32 maxima     = ZEPHYRUM;

        per (j = ZEPHYRUM; j < f->numerus_indicum; j++)
        {
            productum *= f->dimensiones[j];
            si (f->dimensiones[j] > f->dimensiones[maxima])
            {
                maxima = j;
            }
        }
        si (productum <= (i64)0x10000UL)
        {
            frange;
        }
        f->dimensiones[maxima]--;
    }
    per (k = ZEPHYRUM; k < f->numerus_tensorum; k++)
    {
        per (j = numeri[k]; j > I; j--)
        {
            i32 r = sors_intra(s, j);
            i32 x = tabula[k][j - I];

            tabula[k][j - I]  = tabula[k][r];
            tabula[k][r]      = x;
        }
        f->longitudines[k] = numeri[k];
        per (j = ZEPHYRUM; j < numeri[k]; j++)
        {
            f->plani[initium++] = tabula[k][j];
        }
    }
}

/* elementa tensoris k */
interior i64
_elementa_tensoris (
    constans Fortuitum* f,
                   i32  k)
{
    i64 e        = I;
    i32 initium  = ZEPHYRUM;
    i32 j;

    per (j = ZEPHYRUM; j < k; j++)
    {
        initium += f->longitudines[j];
    }
    per (j = ZEPHYRUM; j < f->longitudines[k]; j++)
    {
        e *= f->dimensiones[f->plani[initium + j]];
    }
    redde e;
}

/* tabulae valorum (vacuae) pro omnibus tensoribus, elementa i32 */
interior i32**
_valores_parare (
    constans Fortuitum* f,
               Piscina* piscina)
{
    i32** v = (i32**)piscina_allocare(piscina,
        (memoriae_index)(f->numerus_tensorum + I) * magnitudo(i32*));
    i32 k;

    per (k = ZEPHYRUM; k < f->numerus_tensorum; k++)
    {
        v[k] = (i32*)piscina_allocare(piscina,
            (memoriae_index)_elementa_tensoris(f, k) * magnitudo(i32));
    }
    redde v;
}

interior vacuum
_valores_implere (
                  Sors*  s,
    constans Fortuitum*  f,
                   i32** valores,
                   i32   modulus)
{
    i32 k;
    i64 j;

    per (k = ZEPHYRUM; k < f->numerus_tensorum; k++)
    {
        per (j = ZEPHYRUM; j < _elementa_tensoris(f, k); j++)
        {
            valores[k][j] = sors_intra(s, modulus);
        }
    }
}

/* vis bruta: summa super OMNES assignationes indicum producti
 * elementorum, modulo p (oraculum sine ordine et sine tabula) */
interior i32
_vis_bruta (
    constans Fortuitum* f,
           i32* constans* valores,
                    i32  modulus)
{
    i32 assignatio[FORTUITI_INDICES];
    i64 summa     = ZEPHYRUM;
    b32 reliquum  = VERUM;
    i32 j;

    per (j = ZEPHYRUM; j < f->numerus_indicum; j++)
    {
        assignatio[j] = ZEPHYRUM;
    }
    dum (reliquum)
    {
        i64 productum  = I % (i64)modulus;
        i32 initium    = ZEPHYRUM;
        i32 k;

        per (k = ZEPHYRUM; k < f->numerus_tensorum; k++)
        {
            i64 offset = ZEPHYRUM;

            per (j = ZEPHYRUM; j < f->longitudines[k]; j++)
            {
                i32 index = f->plani[initium + j];

                offset = offset * f->dimensiones[index]
                    + assignatio[index];
            }
            productum  = productum * valores[k][offset] % modulus;
            initium    += f->longitudines[k];
        }
        summa = (summa + productum) % modulus;

        reliquum  = FALSUM;
        j         = f->numerus_indicum;
        dum (j > ZEPHYRUM)
        {
            j--;
            assignatio[j]++;
            si (assignatio[j] < f->dimensiones[j])
            {
                reliquum = VERUM;
                frange;
            }
            assignatio[j] = ZEPHYRUM;
        }
    }
    redde (i32)summa;
}

/* CC retia parva: gradus calidus = vis bruta = gradus referentiae
 * super Z/n, n a 2 usque ad 2^32 - 1 (non primus quoque) */
interior vacuum
_probare_vim_brutam (
    CredoContextus* c)
{
         Piscina* piscina = c->piscina;
    constans i32  moduli[] = { II, XVII, (i32)998244353UL,
        (i32)4294967291UL, (i32)0xFFFFFFFFUL };
    Sors s;
     i32 t;

    sors_seminare(&s, (i64)MMXXVIII, ZEPHYRUM);
    per (t = ZEPHYRUM; t < CC; t++)
    {
                 Fortuitum  f;
                       i32  p = moduli[t % V];
           constans Anulus* anulus_modulo = anulus_residuorum(p,
               piscina);
            ContractioRete*  rete;
            ContractioOrdo*  ordo;
        ContractioOfficina*  officina;
                       i32** valores;
                       i32   calidum     = (i32)0xDEADUL;
                       i32   referentia  = (i32)0xDEADUL;

        _fortuitum_parvum(&s, &f);
        rete = _rete_fortuitum(piscina, &f);
        ordo = _ordinare(rete, piscina);
        officina = contractio_officina_creare(ordo,
            CONTRACTIO_SATURATUM,
            piscina);
        CREDO_NECESSE_NON_NIHIL(officina);
        valores = _valores_parare(&f, piscina);
        _valores_implere(&s, &f, valores, p);
        si (t % III == ZEPHYRUM)
        {
            /* tertium quodque rete: omnia n - 1 (portatio maxima) */
            i32 k;
            i64 j;

            per (k = ZEPHYRUM; k < f.numerus_tensorum; k++)
            {
                per (j = ZEPHYRUM; j < _elementa_tensoris(&f, k); j++)
                {
                    valores[k][j] = p - I;
                }
            }
        }
        CREDO_NECESSE(contractio_exsequi_modulo(rete, ordo, officina,
            (constans i32* constans*)valores, p, &calidum));
        CREDO_AEQUALIS_I32(calidum, _vis_bruta(&f, valores, p));
        CREDO_NECESSE(contractio_exsequi_anulo(rete, ordo,
            (constans vacuum* constans*)valores, anulus_modulo, piscina,
            &referentia));
        CREDO_AEQUALIS_I32(referentia, calidum);
    }
}

/* polynomium Laurentianum modulo p in x (x invertibilis) */
interior i32
_aestimare_modulo (
    Polynomium q,
           i32 x,
           i32 p)
{
    i32 summa = ZEPHYRUM;
    i32 inversa;
    s32 e;

    si (polynomium_est_nullum(q))
    {
        redde ZEPHYRUM;
    }
    CREDO_NECESSE(congruentia_inversa(x, p, &inversa));
    per (e = polynomium_gradus_imus(q); e
        <= polynomium_gradus_summus(q);
         e++)
    {
        i32 coefficiens =
            magnus_residuum_parvum(polynomium_coefficiens(q,
            e), p);
        i32 potentia = e >= ZEPHYRUM
            ? congruentia_potentia(x, (i64)e, p)
            : congruentia_potentia(inversa, (i64)(-e), p);

        summa = congruentia_adde(summa,
            congruentia_multiplica(coefficiens,
            potentia, p), p);
    }
    redde summa;
}

/* gradus referentiae super Z et Z[t, t^-1]: effectus exactus
 * reductus (aut aestimatus in x) modulo p = gradus calidus super
 * valores reductos */
interior vacuum
_probare_anulos (
    CredoContextus* c)
{
    Piscina* piscina  = c->piscina;
        i32  p        = (i32)998244353UL;
        i32  x        = (i32)12345UL;
       Sors  s;
        i32  t;

    sors_seminare(&s, (i64)MMXXIX, ZEPHYRUM);
    per (t = ZEPHYRUM; t < LX; t++)
    {
                 Fortuitum   f;
            ContractioRete*  rete;
            ContractioOrdo*  ordo;
        ContractioOfficina*  officina;
                    Magnus** integri;
                Polynomium** polynomia;
                       i32** residua;
                    Magnus   effectus_z;
                Polynomium   effectus_t;
                       i32   calidum;
                       i32   k;
                       i64   j;

        _fortuitum_parvum(&s, &f);
        rete = _rete_fortuitum(piscina, &f);
        ordo = _ordinare(rete, piscina);
        officina = contractio_officina_creare(ordo,
            CONTRACTIO_SATURATUM,
            piscina);
        CREDO_NECESSE_NON_NIHIL(officina);
        residua   = _valores_parare(&f, piscina);
        integri   = (Magnus**)piscina_allocare(piscina,
            (memoriae_index)f.numerus_tensorum * magnitudo(Magnus*));
        polynomia = (Polynomium**)piscina_allocare(piscina,
            (memoriae_index)f.numerus_tensorum * magnitudo(Polynomium*));

        /* Z: valores in [-50, 50] */
        per (k = ZEPHYRUM; k < f.numerus_tensorum; k++)
        {
            i64 e = _elementa_tensoris(&f, k);

            integri[k] = (Magnus*)piscina_allocare(piscina,
                (memoriae_index)e * magnitudo(Magnus));
            per (j = ZEPHYRUM; j < e; j++)
            {
                s64 v = (s64)sors_intra(&s, CI) - (s64)L;

                integri[k][j] = magnus_ex_s64(v);
                residua[k][j] = (i32)(v < ZEPHYRUM ? (s64)p + v : v);
            }
        }
        CREDO_NECESSE(contractio_exsequi_anulo(rete, ordo,
            (constans vacuum* constans*)integri, &ANULUS_INTEGRORUM,
            piscina, &effectus_z));
        CREDO_NECESSE(contractio_exsequi_modulo(rete, ordo, officina,
            (constans i32* constans*)residua, p, &calidum));
        CREDO_AEQUALIS_I32(magnus_residuum_parvum(effectus_z, p),
            calidum);

        /* Z[t, t^-1]: coefficientes in [-3, 3] ad t^-2 .. t^2 */
        per (k = ZEPHYRUM; k < f.numerus_tensorum; k++)
        {
            i64 e = _elementa_tensoris(&f, k);

            polynomia[k] = (Polynomium*)piscina_allocare(piscina,
                (memoriae_index)e * magnitudo(Polynomium));
            per (j = ZEPHYRUM; j < e; j++)
            {
                Magnus coefficientes[V];
                   i32 i;

                per (i = ZEPHYRUM; i < V; i++)
                {
                    coefficientes[i] = magnus_ex_s64(
                        (s64)sors_intra(&s, VII) - (s64)III);
                }
                CREDO_NECESSE(polynomium_ex_coefficientibus(coefficientes,
                    V, -(s32)II, piscina, &polynomia[k][j]));
                residua[k][j] = _aestimare_modulo(polynomia[k][j], x,
                    p);
            }
        }
        CREDO_NECESSE(contractio_exsequi_anulo(rete, ordo,
            (constans vacuum* constans*)polynomia, &ANULUS_POLYNOMIORUM,
            piscina, &effectus_t));
        CREDO_NECESSE(contractio_exsequi_modulo(rete, ordo, officina,
            (constans i32* constans*)residua, p, &calidum));
        CREDO_AEQUALIS_I32(_aestimare_modulo(effectus_t, x, p),
            calidum);
    }
}

/* omnia valores n - 1 ((n-1)^2 = 2^64 - 2^33 + 1 ad n = 2^32 - 1):
 * portatio in omni fere addito. v(a) w(a), a = 4096: 4096; v(a)
 * M(a,b) N(b,c) u(c), 3 x 2048 x 5: 30720 */
interior vacuum
_probare_modulos_magnos (
    CredoContextus* c)
{
         Piscina* piscina   = c->piscina;
    constans i32  moduli[]  = { (i32)4294967291UL, (i32)0xFFFFFFFFUL };
    constans i32  d1[]      = { (i32)4096UL };
    constans i32  p1[]      = { 0, 0 };
    constans i32  l1[]      = { I, I };
    constans i32  d2[]      = { III, (i32)2048UL, V };
    constans i32  p2[]      = { 0, 0, I, I, II, II };
    constans i32  l2[]      = { I, II, II, I };
    constans i32  e2[]      = { III, (i32)6144UL, (i32)10240UL, V };
             i32  t;

    per (t = ZEPHYRUM; t < II; t++)
    {
                       i32  n = moduli[t];
           constans Anulus* anulus_modulo = anulus_residuorum(n,
               piscina);
            ContractioRete* rete;
            ContractioOrdo* ordo;
        ContractioOfficina* officina;
                       i32* valores[IV];
                       i32  calidum;
                       i32  referentia;
                       i32  k;
                       i32  j;

        rete      = _rete(piscina, d1, I, p1, l1, II);
        ordo      = _ordinare(rete, piscina);
        officina  = contractio_officina_creare(ordo, C, piscina);
        CREDO_NECESSE_NON_NIHIL(officina);
        per (k = ZEPHYRUM; k < II; k++)
        {
            valores[k] = (i32*)piscina_allocare(piscina,
                (memoriae_index)4096UL * magnitudo(i32));
            per (j = ZEPHYRUM; j < (i32)4096UL; j++)
            {
                valores[k][j] = n - I;
            }
        }
        CREDO_NECESSE(contractio_exsequi_modulo(rete, ordo, officina,
            (constans i32* constans*)valores, n, &calidum));
        CREDO_AEQUALIS_I32(calidum, (i32)4096UL);
        CREDO_NECESSE(contractio_exsequi_anulo(rete, ordo,
            (constans vacuum* constans*)valores, anulus_modulo, piscina,
            &referentia));
        CREDO_AEQUALIS_I32(referentia, (i32)4096UL);

        rete = _rete(piscina, d2, III, p2, l2, IV);
        ordo = _ordinare(rete, piscina);
        officina = contractio_officina_creare(ordo,
            CONTRACTIO_SATURATUM,
            piscina);
        CREDO_NECESSE_NON_NIHIL(officina);
        per (k = ZEPHYRUM; k < IV; k++)
        {
            valores[k] = (i32*)piscina_allocare(piscina,
                (memoriae_index)e2[k] * magnitudo(i32));
            per (j = ZEPHYRUM; j < e2[k]; j++)
            {
                valores[k][j] = n - I;
            }
        }
        CREDO_NECESSE(contractio_exsequi_modulo(rete, ordo, officina,
            (constans i32* constans*)valores, n, &calidum));
        CREDO_AEQUALIS_I32(calidum, (i32)30720UL);
        CREDO_NECESSE(contractio_exsequi_anulo(rete, ordo,
            (constans vacuum* constans*)valores, anulus_modulo, piscina,
            &referentia));
        CREDO_AEQUALIS_I32(referentia, (i32)30720UL);
    }
}

/* reductio prope 2^64: n = 3 * 2^30 (2^64 mod n = 2^30), v . w cum
 * w[3] = 1789569713: summa = 2^65 - 715827886, portatio 1, humile
 * intra 2^30 sub 2^64 - humile ante additionem reducendum est
 * (exspectatum 1431655762, Python exacte) */
interior vacuum
_probare_marginem_verbi (
    CredoContextus* c)
{
               Piscina* piscina  = c->piscina;
          constans i32  n        = (i32)3221225472UL;
          constans i32  d[]      = { IV };
          constans i32  p[]      = { 0, 0 };
          constans i32  l[]      = { I, I };
                   i32  v[IV];
                   i32  w[IV];
                   i32* valores[II];
                   i32  calidum;
                   i32  referentia;
                   i32  k;
        ContractioRete* rete = _rete(piscina, d, I, p, l, II);
        ContractioOrdo* ordo = _ordinare(rete, piscina);
    ContractioOfficina* officina = contractio_officina_creare(ordo, C,
        piscina);

    CREDO_NECESSE_NON_NIHIL(officina);
    per (k = ZEPHYRUM; k < IV; k++)
    {
        v[k] = n - I;
        w[k] = n - I;
    }
    w[III]      = (i32)1789569713UL;
    valores[0]  = v;
    valores[I]  = w;
    CREDO_NECESSE(contractio_exsequi_modulo(rete, ordo, officina,
        (constans i32* constans*)valores, n, &calidum));
    CREDO_AEQUALIS_I32(calidum, (i32)1431655762UL);
    CREDO_NECESSE(contractio_exsequi_anulo(rete, ordo,
        (constans vacuum* constans*)valores, anulus_residuorum(n,
        piscina),
        piscina, &referentia));
    CREDO_AEQUALIS_I32(referentia, (i32)1431655762UL);
}

/* officina reutilis: C exsecutiones, piscina vocantis non crescit;
 * refutationes (ordo alieni retis, officina alieni ordinis, modulus,
 * valores, exitus) exitum non tangunt */
interior vacuum
_probare_iterationem (
    CredoContextus* c)
{
               Piscina*  piscina = c->piscina;
             Fortuitum   f;
                  Sors   s;
        ContractioRete*  rete;
        ContractioRete*  rete_alterum;
        ContractioOrdo*  ordo;
        ContractioOrdo*  ordo_alter;
    ContractioOfficina*  officina;
    ContractioOfficina*  officina_altera;
                   i32** valores;
                   i32*  servatum;
                   i32   calidum  = ZEPHYRUM;
                   i32   exitus   = (i32)0xDEADUL;
        memoriae_index   usus;
                   i32   t;

    /* catena v0(a) M1(a,b) M2(b,c) v3(c), dimensiones 2, 3, 4 */
    f.numerus_indicum    = III;
    f.numerus_tensorum   = IV;
    f.dimensiones[0]     = II;
    f.dimensiones[I]     = III;
    f.dimensiones[II]    = IV;
    f.plani[0]           = 0;
    f.plani[I]           = 0;
    f.plani[II]          = I;
    f.plani[III]         = I;
    f.plani[IV]          = II;
    f.plani[V]           = II;
    f.longitudines[0]    = I;
    f.longitudines[I]    = II;
    f.longitudines[II]   = II;
    f.longitudines[III]  = I;

    rete      = _rete_fortuitum(piscina, &f);
    ordo      = _ordinare(rete, piscina);
    officina  = contractio_officina_creare(ordo, XXVIII, piscina);
    CREDO_NECESSE_NON_NIHIL(officina);
    valores = _valores_parare(&f, piscina);
    sors_seminare(&s, (i64)MMXXX, ZEPHYRUM);

    usus = piscina_summa_usus(piscina);
    per (t = ZEPHYRUM; t < C; t++)
    {
        _valores_implere(&s, &f, valores, XVII);
        CREDO_NECESSE(contractio_exsequi_modulo(rete, ordo, officina,
            (constans i32* constans*)valores, XVII, &calidum));
        CREDO_AEQUALIS_I32(calidum, _vis_bruta(&f, valores, XVII));
    }
    CREDO_AEQUALIS_I64((i64)piscina_summa_usus(piscina), (i64)usus);

    rete_alterum  = _rete_fortuitum(piscina, &f);
    ordo_alter    = _ordinare(rete_alterum, piscina);
    officina_altera = contractio_officina_creare(ordo_alter, XXVIII,
        piscina);
    CREDO_NECESSE_NON_NIHIL(officina_altera);
    CREDO_FALSUM(contractio_exsequi_modulo(rete_alterum, ordo, officina,
        (constans i32* constans*)valores, XVII, &exitus));
    CREDO_FALSUM(contractio_exsequi_modulo(rete, ordo, officina_altera,
        (constans i32* constans*)valores, XVII, &exitus));
    CREDO_FALSUM(contractio_exsequi_modulo(rete, ordo, officina,
        (constans i32* constans*)valores, I, &exitus));
    CREDO_FALSUM(contractio_exsequi_modulo(rete, ordo, officina,
        (constans i32* constans*)valores, ZEPHYRUM, &exitus));
    CREDO_FALSUM(contractio_exsequi_modulo(rete, ordo, officina, NIHIL,
        XVII, &exitus));
    CREDO_FALSUM(contractio_exsequi_modulo(rete, ordo, officina,
        (constans i32* constans*)valores, XVII, NIHIL));
    CREDO_FALSUM(contractio_exsequi_modulo(rete, ordo, NIHIL,
        (constans i32* constans*)valores, XVII, &exitus));
    servatum     = valores[II];
    valores[II]  = NIHIL;
    CREDO_FALSUM(contractio_exsequi_modulo(rete, ordo, officina,
        (constans i32* constans*)valores, XVII, &exitus));
    CREDO_FALSUM(contractio_exsequi_anulo(rete, ordo,
        (constans vacuum* constans*)valores,
        anulus_residuorum(XVII, piscina), piscina, &exitus));
    valores[II] = servatum;
    CREDO_AEQUALIS_I32(exitus, (i32)0xDEADUL);

    CREDO_FALSUM(contractio_exsequi_anulo(rete_alterum, ordo,
        (constans vacuum* constans*)valores,
        anulus_residuorum(XVII, piscina), piscina, &exitus));
    CREDO_FALSUM(contractio_exsequi_anulo(rete, ordo,
        (constans vacuum* constans*)valores, NIHIL, piscina, &exitus));
    CREDO_FALSUM(contractio_exsequi_anulo(rete, ordo,
        (constans vacuum* constans*)valores,
        anulus_residuorum(XVII, piscina), NIHIL, &exitus));
    CREDO_FALSUM(contractio_exsequi_anulo(rete, ordo, NIHIL,
        anulus_residuorum(XVII, piscina), piscina, &exitus));
    CREDO_AEQUALIS_I32(exitus, (i32)0xDEADUL);
}

/* C indices dimensionis 1 communes et unus dimensionis 3: odometrum
 * solum super indicem dimensionis 3 (1*4 + 2*5 + 3*6 = 32) */
interior vacuum
_probare_dimensiones_unas (
    CredoContextus* c)
{
               Piscina* piscina  = c->piscina;
        ContractioRete* rete     = contractio_rete_creare(piscina);
        ContractioOrdo* ordo;
    ContractioOfficina* officina;
                   i32  sinister[CI];
                   i32  dexter[CI];
                   i32  v0[] = { I, II, III };
                   i32  v1[] = { IV, V, VI };
                   i32* valores[II];
                   i32  calidum;
                   i32  referentia;
                   i32  id;
                   i32  j;

    per (j = ZEPHYRUM; j < CI; j++)
    {
        CREDO_NECESSE(contractio_index_addere(rete, j == L ? III : I,
            &id));
        sinister[j]    = j;
        dexter[C - j]  = j;
    }
    CREDO_NECESSE(contractio_tensor_addere(rete, sinister, CI, &id));
    CREDO_NECESSE(contractio_tensor_addere(rete, dexter, CI, &id));
    ordo      = _ordinare(rete, piscina);
    officina  = contractio_officina_creare(ordo, C, piscina);
    CREDO_NECESSE_NON_NIHIL(officina);
    valores[0] = v0;
    valores[I] = v1;
    CREDO_NECESSE(contractio_exsequi_modulo(rete, ordo, officina,
        (constans i32* constans*)valores, XCVII, &calidum));
    CREDO_AEQUALIS_I32(calidum, XXXII);
    CREDO_NECESSE(contractio_exsequi_anulo(rete, ordo,
        (constans vacuum* constans*)valores,
        anulus_residuorum(XCVII, piscina), piscina, &referentia));
    CREDO_AEQUALIS_I32(referentia, XXXII);
}

/* rete vacuum: 1; tensor solus: valor eius */
interior vacuum
_probare_retia_minima (
    CredoContextus* c)
{
               Piscina* piscina  = c->piscina;
          constans i32  nulli[]  = { 0 };
          constans i32  l1[]     = { 0 };
        ContractioRete* rete;
        ContractioOrdo* ordo;
    ContractioOfficina* officina;
                   i32  septem   = VII;
                   i32* valores[I];
                Magnus  septem_z = magnus_ex_s64((s64)VII);
                Magnus* valores_z[I];
                Magnus  effectus_z;
                   i32  calidum;

    rete      = contractio_rete_creare(piscina);
    ordo      = _ordinare(rete, piscina);
    officina  = contractio_officina_creare(ordo, 0, piscina);
    CREDO_NECESSE(contractio_exsequi_modulo(rete, ordo, officina, NIHIL,
        XVII, &calidum));
    CREDO_AEQUALIS_I32(calidum, I);
    CREDO_NECESSE(contractio_exsequi_anulo(rete, ordo, NIHIL,
        &ANULUS_INTEGRORUM, piscina, &effectus_z));
    CREDO_VERUM(magnus_aequalis(effectus_z, magnus_ex_s64((s64)I)));

    rete        = _rete(piscina, nulli, 0, nulli, l1, I);
    ordo        = _ordinare(rete, piscina);
    officina    = contractio_officina_creare(ordo, 0, piscina);
    valores[0]  = &septem;
    CREDO_NECESSE(contractio_exsequi_modulo(rete, ordo, officina,
        (constans i32* constans*)valores, XVII, &calidum));
    CREDO_AEQUALIS_I32(calidum, VII);
    CREDO_NECESSE(contractio_exsequi_modulo(rete, ordo, officina,
        (constans i32* constans*)valores, V, &calidum));
    CREDO_AEQUALIS_I32(calidum, II);
    valores_z[0] = &septem_z;
    CREDO_NECESSE(contractio_exsequi_anulo(rete, ordo,
        (constans vacuum* constans*)valores_z, &ANULUS_INTEGRORUM,
        piscina, &effectus_z));
    CREDO_VERUM(magnus_aequalis(effectus_z, septem_z));
}

/* gradus referentiae sine officina: sumptus saturati refutantur ante
 * omnem lectionem valorum (tabulae hic unius elementi tantum) */
interior vacuum
_probare_anulum_saturatum (
    CredoContextus* c)
{
           Piscina* piscina  = c->piscina;
      constans i32  t        = (i32)3486784401UL;
      constans i32  tricies  = (i32)0x40000000UL;
      constans i32  tres[]   = { t, t, t, t };
      constans i32  ps[]     = { 0, I, II, III, 0, I, II, III };
      constans i32  ls[]     = { IV, I, I, I, I };
      constans i32  dn[]     = { tricies, tricies, tricies };
      constans i32  pn[]     = { 0, I, II, 0, I, II };
      constans i32  ln[]     = { III, III };
               i32  unum     = I;
               i32* valores[V];
               i32  exitus = (i32)0xDEADUL;
               i32  k;
    ContractioRete* rete;

    per (k = ZEPHYRUM; k < V; k++)
    {
        valores[k] = &unum;
    }
    /* multiplicationes 2^90, apex 1 */
    rete = _rete(piscina, dn, III, pn, ln, II);
    CREDO_FALSUM(contractio_exsequi_anulo(rete, _ordinare(rete,
        piscina),
        (constans vacuum* constans*)valores,
        anulus_residuorum(XVII, piscina), piscina, &exitus));
    /* apex 3^60 */
    rete = _rete(piscina, tres, IV, ps, ls, V);
    CREDO_FALSUM(contractio_exsequi_anulo(rete, _ordinare(rete,
        piscina),
        (constans vacuum* constans*)valores,
        anulus_residuorum(XVII, piscina), piscina, &exitus));
    CREDO_AEQUALIS_I32(exitus, (i32)0xDEADUL);
}


/* ==================================================
 * Ordo optimus (contractio-plan T5b)
 * ================================================== */

/* rete tricae: n fila, verbum in +-1..+-(n-1); indices 0..n-1
 * initiales, deinde bini per transitum (ordine p = i, i+1) nisi
 * transitus ultimus in positione p - tunc index initialis p
 * (clausura). Tensor transitus: [ingressus i, ingressus i+1, exitus
 * i, exitus i+1], dimensiones omnes 'dimensio' (_rete_tricae: 2).
 * Idem ac portus Pythonicus (scratchpad ordo_t5/portus.py,
 * braid_net). */
interior ContractioRete*
_rete_tricae_dimensione (
         Piscina* piscina,
             i32  n,
    constans s32* verbum,
             i32  longitudo,
             i32  dimensio)
{
    ContractioRete* rete = contractio_rete_creare(piscina);
               i32  ultimus[XVI];
               i32  currens[XVI];
               i32  k;
               i32  j;
               i32  id;

    per (j = ZEPHYRUM; j < n; j++)
    {
        CREDO_NECESSE(contractio_index_addere(rete, dimensio, &id));
        currens[j] = j;
        ultimus[j] = longitudo;
    }
    per (k = ZEPHYRUM; k < longitudo; k++)
    {
        i32 i = (i32)(verbum[k] > ZEPHYRUM ? verbum[k] : -verbum[k])
            - I;

        ultimus[i]      = k;
        ultimus[i + I]  = k;
    }
    per (k = ZEPHYRUM; k < longitudo; k++)
    {
        i32 i = (i32)(verbum[k] > ZEPHYRUM ? verbum[k] : -verbum[k])
            - I;
        i32 exitus[II];
        i32 indices[IV];
        i32 q;

        per (q = ZEPHYRUM; q < II; q++)
        {
            si (ultimus[i + q] == k)
            {
                exitus[q] = i + q;
            }
            alioquin
            {
                CREDO_NECESSE(contractio_index_addere(rete, dimensio,
                    &exitus[q]));
            }
        }
        indices[0]    = currens[i];
        indices[I]    = currens[i + I];
        indices[II]   = exitus[0];
        indices[III]  = exitus[I];
        CREDO_NECESSE(contractio_tensor_addere(rete, indices, IV, &id));
        currens[i]      = exitus[0];
        currens[i + I]  = exitus[I];
    }
    redde rete;
}

interior ContractioRete*
_rete_tricae (
         Piscina* piscina,
             i32  n,
    constans s32* verbum,
             i32  longitudo)
{
    redde _rete_tricae_dimensione(piscina, n, verbum, longitudo, II);
}

interior ContractioOrdo*
_ordinare_optime (
    ContractioRete* rete,
               i32  conatus,
               i64  octeti_maximi,
               i32  candidatus,
          Piscina* piscina)
{
    ContractioOptiones  o    = contractio_optiones_ordinariae();
        ContractioOrdo* ordo;

    o.methodus       = CONTRACTIO_OPTIMUS;
    o.conatus        = conatus;
    o.octeti_maximi  = octeti_maximi;
    o.candidatus     = candidatus;
    o.limen          = ZEPHYRUM;
    ordo             = contractio_ordinare(rete, &o, piscina);
    CREDO_NECESSE_NON_NIHIL(ordo);
    redde ordo;
}

interior vacuum
_sumptus_aequales (
    ContractioSumptus a,
    ContractioSumptus b)
{
    CREDO_AEQUALIS_I64(a.multiplicationes, b.multiplicationes);
    CREDO_AEQUALIS_I64(a.octeti_officinae, b.octeti_officinae);
    CREDO_AEQUALIS_I64(a.apex, b.apex);
    CREDO_AEQUALIS_I32(a.latitudo, b.latitudo);
}

nomen structura {
    i32 fila;
    i32 longitudo;
    s32 verbum[XC];
    i64 valores[III][IV];   /* per candidatum: mult, octeti, apex, lat */
    i32 victor;
} CasusTricae;

/* valores ex portu Pythonico independenti (conatus 0) */
interior constans CasusTricae CASUS_TRICARUM[] = {
    { V, XXX, { -1, -1, 2, 2, 2, 2, 1, -2, 4, 1, -1, 3, -2, -4, 2, -2,
        1,
        -2, 2, -2, 1, 4, -2, 3, 3, 4, -3, -3, -4, 3 },
      { { 4928, 2688, 64, 6 }, { 4496, 1408, 64, 6 },
        { 5056, 2560, 64, 6 } }, II },
    { VI, XL, { -1, -2, 1, 2, -5, -1, -3, 2, 4, -3, 4, 5, 3, 1, -2, 2,
        4,
        -4, -3, 5, -1, -2, -1, -4, 3, 1, -4, 4, 1, 1, 5, -2, -2, -5, 2,
            -5,
        -3, 3, 3, -5 },
      { { 72064, 18048, 1024, 10 }, { 14016, 4480, 256, 8 },
        { 15936, 5888, 256, 8 } }, II },
    { VIII, LX, { 6, -3, 5, 1, -6, 2, -2, 3, -4, 5, -7, 6, -1, -5, 3,
        -4,
        -2, -1, 4, 2, -3, -3, 1, 1, -5, -4, -6, 6, 4, -1, -2, -7, 7, -1,
        -4, -7, 3, -5, 4, 2, -7, 7, 6, -1, -5, -3, -5, -3, 4, 5, -7, 1,
            6,
        -1, -6, 3, 7, 3, -6, -7 },
      { { 213760, 46272, 4096, 12 }, { 84416, 16576, 1024, 10 },
        { 88704, 18496, 1024, 10 } }, II },
    { VIII, XC, { 2, -3, 7, 4, -5, 5, 1, -4, -4, -4, 6, -6, 2, -1, -7,
        -1,
        -7, -5, -2, 2, -6, -1, -4, -2, 4, -5, 7, 4, -2, 7, -2, 4, -3,
            -3,
        -7, -7, -5, -7, 3, 2, 3, 1, -6, -3, 4, 1, -3, -4, -2, 4, -1, -5,
        -3, 5, -7, 1, 5, 3, -5, -7, -5, -5, -7, 6, 6, 2, 4, -4, 2, 4,
            -6,
        -7, 4, -7, 3, -4, 6, 6, -4, 2, 6, -6, -5, 3, 7, -7, 7, 1, 1,
            -7 },
      { { 72896, 18496, 1024, 10 }, { 37632, 10816, 1024, 10 },
        { 46912, 11904, 1024, 10 } }, II },
    { VI, XXIV, { -3, 2, -2, 2, -5, -1, -5, -2, -2, 2, -2, 2, -5, 3, -1,
        -4, -2, -4, 3, 2, -2, -2, -2, 5 },
      { { 2000, 1088, 64, 6 }, { 1824, 768, 64, 6 },
        { 1808, 976, 64, 6 } }, III },
};

/* candidati 1..3 (conatus 0) = portus Pythonicus exacte; victor;
 * ordo materializatus = simulatus victoris; candidatus coactus =
 * simulatus; limes octetorum 768 in casu ultimo victorem mutat */
interior vacuum
_probare_optimum_exactum (
    CredoContextus* c)
{
    Piscina* piscina = c->piscina;
        i32  t;

    per (t = ZEPHYRUM; t < V; t++)
    {
        constans CasusTricae* exemplum = &CASUS_TRICARUM[t];
        ContractioOrdo* ordo = _ordinare_optime(_rete_tricae(piscina,
            exemplum->fila, exemplum->verbum, exemplum->longitudo),
            ZEPHYRUM,
            CONTRACTIO_SATURATUM, CONTRACTIO_CANDIDATUS_OMNES, piscina);
        ContractioSumptus simulatus;
                      i32 k;

        CREDO_AEQUALIS_I32(contractio_ordo_candidatus(ordo),
            exemplum->victor);
        per (k = I; k <= III; k++)
        {
            /* coactus: nulla abiectio, sumptus plenus = portus */
            ContractioOrdo* coactus = _ordinare_optime(_rete_tricae(
                piscina, exemplum->fila, exemplum->verbum,
                exemplum->longitudo), ZEPHYRUM, CONTRACTIO_SATURATUM, k,
                piscina);
            ContractioSumptus plenus = contractio_sumptus(coactus);

            CREDO_AEQUALIS_I32(contractio_ordo_candidatus(coactus), k);
            CREDO_AEQUALIS_I64(plenus.multiplicationes,
                (i64)exemplum->valores[k - I][0]);
            CREDO_AEQUALIS_I64(plenus.octeti_officinae,
                (i64)exemplum->valores[k - I][I]);
            CREDO_AEQUALIS_I64(plenus.apex, (i64)exemplum->valores[k
                - I][II]);
            CREDO_AEQUALIS_I32(plenus.latitudo,
                (i32)exemplum->valores[k - I][III]);
            CREDO_NECESSE(contractio_ordo_candidati(coactus, k,
                &simulatus));
            _sumptus_aequales(plenus, simulatus);
            /* in cursu omnium: aestimatus -> idem; abiectus -> victore
             * carior */
            si (contractio_ordo_candidati(ordo, k, &simulatus))
            {
                _sumptus_aequales(plenus, simulatus);
            }
            alioquin
            {
                CREDO_VERUM(plenus.multiplicationes
                    > (i64)exemplum->valores[
                    exemplum->victor - I][0]);
            }
        }
        CREDO_FALSUM(contractio_ordo_candidati(ordo, IV, &simulatus));
        CREDO_NECESSE(contractio_ordo_candidati(ordo, exemplum->victor,
            &simulatus));
        _sumptus_aequales(contractio_sumptus(ordo), simulatus);
    }
    {
        constans CasusTricae* exemplum = &CASUS_TRICARUM[IV];
        ContractioOrdo* ordo = _ordinare_optime(_rete_tricae(piscina,
            exemplum->fila, exemplum->verbum, exemplum->longitudo),
            ZEPHYRUM,
            (i64)768UL, CONTRACTIO_CANDIDATUS_OMNES, piscina);

        CREDO_AEQUALIS_I32(contractio_ordo_candidatus(ordo), II);
        CREDO_AEQUALIS_I64(contractio_sumptus(ordo).octeti_officinae,
            (i64)768UL);
    }
}

/* retia fortuita et tricae (conatus IV): omnis candidatus aestimatus =
 * coactus; abiecti coacti victorem superant; victor minimus; OPTIMUS
 * <= AVIDUS; victor 1 -> ordo idem ac AVIDUS; ordo validus (probatio
 * independens sine clave avida); exsecutio idem reddit; semen idem ->
 * ordo idem */
interior vacuum
_probare_optimum_fortuitum (
    CredoContextus* c)
{
    Piscina* piscina = c->piscina;
       Sors  s;
        i32  t;

    sors_seminare(&s, (i64)MMXXXII, ZEPHYRUM);
    per (t = ZEPHYRUM; t < LX; t++)
    {
           PiscinaNotatio  nota = piscina_notare(piscina);
                Fortuitum  f;
           ContractioOrdo* avidus;
           ContractioOrdo* optimus;
           ContractioOrdo* iterum;
        ContractioSumptus  victoris;
                      i32  victor;
                      i32  k;
                      i32  g;

        _fortuitum(&s, &f);
        avidus  = _ordinare(_rete_fortuitum(piscina, &f), piscina);
        optimus = _ordinare_optime(_rete_fortuitum(piscina, &f), IV,
            CONTRACTIO_SATURATUM, CONTRACTIO_CANDIDATUS_OMNES, piscina);
        iterum  = _ordinare_optime(_rete_fortuitum(piscina, &f), IV,
            CONTRACTIO_SATURATUM, CONTRACTIO_CANDIDATUS_OMNES, piscina);
        victor  = contractio_ordo_candidatus(optimus);
        CREDO_NECESSE(contractio_ordo_candidati(optimus, victor,
            &victoris));
        _sumptus_aequales(contractio_sumptus(optimus), victoris);
        CREDO_VERUM(contractio_sumptus(optimus).multiplicationes
            <= contractio_sumptus(avidus).multiplicationes);
        _independens_probare(optimus, &f, FALSUM);
        per (k = I; k <= VII; k++)
        {
            ContractioSumptus  simulatus;
               ContractioOrdo* coactus =
                   _ordinare_optime(_rete_fortuitum(
                   piscina, &f), IV, CONTRACTIO_SATURATUM, k, piscina);

            si (contractio_ordo_candidati(optimus, k, &simulatus))
            {
                _sumptus_aequales(contractio_sumptus(coactus),
                    simulatus);
                CREDO_VERUM(simulatus.multiplicationes
                    >= victoris.multiplicationes);
            }
            alioquin
            {
                CREDO_VERUM(contractio_sumptus(coactus).multiplicationes
                    > victoris.multiplicationes);
            }
        }
        per (g = ZEPHYRUM; g
            < contractio_ordo_gradus_numerus(optimus); g++)
        {
            i32 a1;
            i32 b1;
            i32 e1;
            i32 a2;
            i32 b2;
            i32 e2;

            CREDO_NECESSE(contractio_ordo_gradus(optimus, g, &a1, &b1,
                &e1));
            CREDO_NECESSE(contractio_ordo_gradus(iterum, g, &a2, &b2,
                &e2));
            CREDO_AEQUALIS_I32(a1, a2);
            CREDO_AEQUALIS_I32(b1, b2);
            si (victor == CONTRACTIO_CANDIDATUS_AVIDUS)
            {
                CREDO_NECESSE(contractio_ordo_gradus(avidus, g, &a2,
                    &b2,
                    &e2));
                CREDO_AEQUALIS_I32(a1, a2);
                CREDO_AEQUALIS_I32(b1, b2);
            }
        }
        piscina_reficere(piscina, nota);
    }
}

/* gradus duorum ordinum aequales? */
interior b32
_gradus_aequales (
    constans ContractioOrdo* o1,
    constans ContractioOrdo* o2)
{
    i32 g;

    si (contractio_ordo_gradus_numerus(o1)
        != contractio_ordo_gradus_numerus(o2))
    {
        redde FALSUM;
    }
    per (g = ZEPHYRUM; g < contractio_ordo_gradus_numerus(o1); g++)
    {
        i32 a1;
        i32 b1;
        i32 e1;
        i32 a2;
        i32 b2;
        i32 e2;

        (vacuum)contractio_ordo_gradus(o1, g, &a1, &b1, &e1);
        (vacuum)contractio_ordo_gradus(o2, g, &a2, &b2, &e2);
        si (a1 != a2 || b1 != b2)
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

/* candidatus fortuitus forcatus ad semen datum */
interior ContractioOrdo*
_ordinare_fortuite (
    constans CasusTricae* exemplum,
                     i32  k,
                     i64  semen,
                 Piscina* piscina)
{
    ContractioOptiones  o = contractio_optiones_ordinariae();
        ContractioOrdo* ordo;

    o.methodus    = CONTRACTIO_OPTIMUS;
    o.conatus     = IV;
    o.semen       = semen;
    o.candidatus  = k;
    o.limen       = ZEPHYRUM;
    ordo = contractio_ordinare(_rete_tricae(piscina, exemplum->fila,
        exemplum->verbum, exemplum->longitudo), &o, piscina);
    CREDO_NECESSE_NON_NIHIL(ordo);
    redde ordo;
}

/* cursus fortuiti (k >= 4) VERE fortuiti (recensio T5b M1): in tricis
 * nexus abundant, ergo aliquis cursus a min-fill deterministico
 * differt, et semen aliud aliquem cursum mutat. Sine sorte (sors
 * NIHIL) omnes cursus = candidatus 3: haec sectio rubescit. */
interior vacuum
_probare_cursus_fortuitos (
    CredoContextus* c)
{
    Piscina* piscina = c->piscina;
        i32  t;

    per (t = I; t < IV; t++)
    {
        constans CasusTricae* exemplum = &CASUS_TRICARUM[t];
              ContractioOrdo* sine_sorte = _ordinare_fortuite(exemplum,
                  CONTRACTIO_CANDIDATUS_IMPLETIO,
                  CONTRACTIO_SEMEN_ORDINARIUM,
                  piscina);
        i32 differentes_a_tertio  = ZEPHYRUM;
        i32 differentes_semine    = ZEPHYRUM;
        i32 k;

        per (k = CONTRACTIO_CANDIDATUS_FORTUITUS;
             k < CONTRACTIO_CANDIDATUS_FORTUITUS + IV; k++)
        {
            ContractioOrdo* primus = _ordinare_fortuite(exemplum, k,
                CONTRACTIO_SEMEN_ORDINARIUM, piscina);
            ContractioOrdo* alius  = _ordinare_fortuite(exemplum, k,
                (i64)VII, piscina);
            ContractioOrdo* idem   = _ordinare_fortuite(exemplum, k,
                CONTRACTIO_SEMEN_ORDINARIUM, piscina);

            CREDO_VERUM(_gradus_aequales(primus, idem));
            si (!_gradus_aequales(primus, sine_sorte))
            {
                differentes_a_tertio++;
            }
            si (!_gradus_aequales(primus, alius))
            {
                differentes_semine++;
            }
        }
        CREDO_VERUM(differentes_a_tertio > ZEPHYRUM);
        CREDO_VERUM(differentes_semine > ZEPHYRUM);
    }
}

/* exsecutio sub ordine optimo = vis bruta (retia parva) */
interior vacuum
_probare_optimum_exsecutionem (
    CredoContextus* c)
{
    Piscina* piscina = c->piscina;
       Sors  s;
        i32  t;

    sors_seminare(&s, (i64)MMXXXIII, ZEPHYRUM);
    per (t = ZEPHYRUM; t < C; t++)
    {
            PiscinaNotatio   nota = piscina_notare(piscina);
                 Fortuitum   f;
                       i32   p    = (i32)998244353UL;
            ContractioRete*  rete;
            ContractioOrdo*  ordo;
        ContractioOfficina*  officina;
                       i32** valores;
                       i32   calidum = (i32)0xDEADUL;

        _fortuitum_parvum(&s, &f);
        rete     = _rete_fortuitum(piscina, &f);
        ordo     = _ordinare_optime(rete, IV, CONTRACTIO_SATURATUM,
            CONTRACTIO_CANDIDATUS_OMNES, piscina);
        officina = contractio_officina_creare(ordo,
            CONTRACTIO_SATURATUM,
            piscina);
        CREDO_NECESSE_NON_NIHIL(officina);
        valores = _valores_parare(&f, piscina);
        _valores_implere(&s, &f, valores, p);
        CREDO_NECESSE(contractio_exsequi_modulo(rete, ordo, officina,
            (constans i32* constans*)valores, p, &calidum));
        CREDO_AEQUALIS_I32(calidum, _vis_bruta(&f, valores, p));
        piscina_reficere(piscina, nota);
    }
}

/* anulus numerans: multiplica per anulum residuorum, vocationes
 * numerantur; per gradum referentiae numerus = multiplicationes
 * relatae EXACTE (sub ordine avido et optimo) */
interior i64              numerus_multiplicationum;
interior constans Anulus* anulus_subiectus;

interior b32
_multiplica_numerans (
    constans Anulus* anulus,
    constans vacuum* a,
    constans vacuum* b,
            Piscina* piscina,
             vacuum* exitus)
{
    (vacuum)anulus;
    numerus_multiplicationum++;
    redde anulus_subiectus->multiplica(anulus_subiectus, a, b, piscina,
        exitus);
}

interior vacuum
_purgare_anulum_numerantem (
    CredoContextus* c)
{
    (vacuum)c;
    numerus_multiplicationum  = ZEPHYRUM;
    anulus_subiectus          = NIHIL;
}

interior vacuum
_probare_anulum_numerantem (
    CredoContextus* c)
{
    Piscina* piscina  = c->piscina;
        i32  p        = (i32)998244353UL;
     Anulus  numerans;
       Sors  s;
        i32  t;

    anulus_subiectus     = anulus_residuorum(p, piscina);
    numerans             = *anulus_subiectus;
    numerans.multiplica  = _multiplica_numerans;
    sors_seminare(&s, (i64)MMXXXIV, ZEPHYRUM);
    per (t = ZEPHYRUM; t < II * IV; t++)
    {
        constans CasusTricae* exemplum = &CASUS_TRICARUM[t % V];
        ContractioRete* rete = _rete_tricae(piscina, exemplum->fila,
            exemplum->verbum, exemplum->longitudo);
        ContractioOrdo* ordo = t < V ? _ordinare(rete, piscina)
            : _ordinare_optime(rete, IV, CONTRACTIO_SATURATUM,
                CONTRACTIO_CANDIDATUS_OMNES, piscina);
        ContractioOfficina* officina = contractio_officina_creare(ordo,
            CONTRACTIO_SATURATUM, piscina);
        i32** valores = (i32**)piscina_allocare(piscina,
            (memoriae_index)exemplum->longitudo * magnitudo(i32*));
        i32 referentia  = ZEPHYRUM;
        i32 calidum     = ZEPHYRUM;
        i32 k;
        i32 j;

        CREDO_NECESSE_NON_NIHIL(officina);
        per (k = ZEPHYRUM; k < exemplum->longitudo; k++)
        {
            valores[k] = (i32*)piscina_allocare(piscina,
                (memoriae_index)XVI * magnitudo(i32));
            per (j = ZEPHYRUM; j < XVI; j++)
            {
                valores[k][j] = sors_intra(&s, p);
            }
        }
        numerus_multiplicationum = ZEPHYRUM;
        CREDO_NECESSE(contractio_exsequi_anulo(rete, ordo,
            (constans vacuum* constans*)valores, &numerans, piscina,
            &referentia));
        CREDO_AEQUALIS_I64(numerus_multiplicationum,
            contractio_sumptus(ordo).multiplicationes);
        CREDO_NECESSE(contractio_exsequi_modulo(rete, ordo, officina,
            (constans i32* constans*)valores, p, &calidum));
        CREDO_AEQUALIS_I32(calidum, referentia);
    }
}

/* optiones OPTIMUS invalidae; limen: AVIDUS vilis -> ceteri non
 * aestimantur */
interior vacuum
_probare_optimum_optiones (
    CredoContextus* c)
{
                 Piscina* piscina   = c->piscina;
    constans CasusTricae* exemplum  = &CASUS_TRICARUM[0];
      ContractioOptiones  o          =
          contractio_optiones_ordinariae();
          ContractioOrdo* ordo;
       ContractioSumptus  simulatus;

    o.methodus  = CONTRACTIO_OPTIMUS;
    o.conatus   = CONTRACTIO_CONATUS_MAXIMI + I;
    CREDO_NIHIL(contractio_ordinare(_rete_tricae(piscina,
        exemplum->fila,
        exemplum->verbum, exemplum->longitudo), &o, piscina));
    o.conatus     = II;
    o.candidatus  = VI;
    CREDO_NIHIL(contractio_ordinare(_rete_tricae(piscina,
        exemplum->fila,
        exemplum->verbum, exemplum->longitudo), &o, piscina));
    o.candidatus  = V;
    CREDO_NON_NIHIL(contractio_ordinare(_rete_tricae(piscina,
        exemplum->fila,
        exemplum->verbum, exemplum->longitudo), &o, piscina));

    /* limen ordinarium (2^20) > 4928: solus AVIDUS aestimatur */
    o           = contractio_optiones_ordinariae();
    o.methodus  = CONTRACTIO_OPTIMUS;
    ordo = contractio_ordinare(_rete_tricae(piscina, exemplum->fila,
        exemplum->verbum, exemplum->longitudo), &o, piscina);
    CREDO_NECESSE_NON_NIHIL(ordo);
    CREDO_AEQUALIS_I32(contractio_ordo_candidatus(ordo),
        CONTRACTIO_CANDIDATUS_AVIDUS);
    CREDO_VERUM(contractio_ordo_candidati(ordo, I, &simulatus));
    CREDO_FALSUM(contractio_ordo_candidati(ordo, II, &simulatus));
    o.limen = ZEPHYRUM;
    ordo = contractio_ordinare(_rete_tricae(piscina, exemplum->fila,
        exemplum->verbum, exemplum->longitudo), &o, piscina);
    CREDO_AEQUALIS_I32(contractio_ordo_candidatus(ordo), II);

    /* limen non praebet ordinem avidum qui tabulam non capit (recensio
     * T5b L3): exemplum ultimum, AVIDUS 2000 < limen sed octeti 1088 >
     * 768 - candidatus 2 (768) vincit */
    {
        constans CasusTricae* ultimum = &CASUS_TRICARUM[IV];

        o                = contractio_optiones_ordinariae();
        o.methodus       = CONTRACTIO_OPTIMUS;
        o.octeti_maximi  = (i64)768UL;
        ordo = contractio_ordinare(_rete_tricae(piscina, ultimum->fila,
            ultimum->verbum, ultimum->longitudo), &o, piscina);
        CREDO_NECESSE_NON_NIHIL(ordo);
        CREDO_AEQUALIS_I32(contractio_ordo_candidatus(ordo), II);
    }

    /* incumbens saturatus (recensio T5b L2; T5c): stella 3^20 - omnis
     * ordo saturat. Olim candidati post primum abiciebantur; nunc
     * summa exacta limes est: candidatus abicitur solum si EXACTE
     * carior. Hic omnes aestimantur (non abiecti = exacte non cariores;
     * victore I manente = exacte aequales), victor I per numerum. */
    {
        constans i32 t3      = (i32)3486784401UL;
        constans i32 tres[]  = { t3, t3, t3, t3 };
        constans i32 ps[]    = { 0, I, II, III, 0, I, II, III };
        constans i32 ls[]    = { IV, I, I, I, I };
                 i32 k;

        ordo = _ordinare_optime(_rete(piscina, tres, IV, ps, ls, V), IV,
            CONTRACTIO_SATURATUM, CONTRACTIO_CANDIDATUS_OMNES, piscina);
        CREDO_AEQUALIS_I32(contractio_ordo_candidatus(ordo), I);
        CREDO_VERUM(contractio_ordo_candidati(ordo, I, &simulatus));
        per (k = II; k <= VII; k++)
        {
            CREDO_VERUM(contractio_ordo_candidati(ordo, k, &simulatus));
            CREDO_AEQUALIS_I64(simulatus.multiplicationes,
                CONTRACTIO_SATURATUM);
        }
    }
}


/* ==================================================
 * Electio exacta supra 2^64 (contractio-plan T5c)
 * ================================================== */

/* retia probanda: 0 .. CCC - 1 fortuita (f a vocante paratum), CCC ..
 * CCC + IV tricae CASUS_TRICARUM cum dimensione data */
#define RETIA_PROBANDA       (CCC + V)
#define CANDIDATI_LATI       (CONTRACTIO_CANDIDATUS_IMPLETIO + XVI)
/* dimensio omnis 2^20: gradus unionis u indicum 2^(20 u) constat */
#define EXPONENS_LATUS       XX
/* uniones 0 .. L: summa < 2^1007, intra 2^1024 bibliothecae */
#define UNIONES_LATAE        LI

interior ContractioRete*
_rete_probandum (
               Piscina* piscina,
                   i32  t,
    constans Fortuitum* f,
                   i32  dimensio_tricae)
{
    constans CasusTricae* exemplum;

    si (t < CCC)
    {
        redde _rete_fortuitum(piscina, f);
    }
    exemplum = &CASUS_TRICARUM[t - CCC];
    redde _rete_tricae_dimensione(piscina, exemplum->fila,
        exemplum->verbum, exemplum->longitudo, dimensio_tricae);
}

/* sumptus exactus ordinis cuius dimensiones omnes 2^20: numeri[u] =
 * gradus quorum unio u indices habet. Valor = summa numeri[u] *
 * 2^(20 u); numeri < 2^20 (gradus pauci), ergo numeri SUNT cifrae
 * valoris in basi 2^20 - comparatio lexicographica a summo exacta,
 * sine summa bibliothecae. */
nomen structura {
    i32 numeri[UNIONES_LATAE];
} SumptusLatus;

interior i32
_unionem_numerare (
    constans ContractioOrdo* ordo,
                        i32  sinister,
                        i32  dexter)
{
    constans i32* a;
    constans i32* b;
             i32  na;
             i32  nb;
             i32  communes = ZEPHYRUM;
             i32  x;
             i32  y;

    CREDO_NECESSE(contractio_ordo_indices(ordo, sinister, &a, &na));
    CREDO_NECESSE(contractio_ordo_indices(ordo, dexter, &b, &nb));
    per (x = ZEPHYRUM; x < na; x++)
    {
        per (y = ZEPHYRUM; y < nb; y++)
        {
            si (a[x] == b[y])
            {
                communes++;
            }
        }
    }
    redde na + nb - communes;
}

interior vacuum
_sumptum_latum_computare (
    constans ContractioOrdo* ordo,
             SumptusLatus* latus)
{
    i32 g;
    i32 u;

    per (u = ZEPHYRUM; u < UNIONES_LATAE; u++)
    {
        latus->numeri[u] = ZEPHYRUM;
    }
    per (g = ZEPHYRUM; g < contractio_ordo_gradus_numerus(ordo); g++)
    {
        i32 a;
        i32 b;
        i32 e;

        CREDO_NECESSE(contractio_ordo_gradus(ordo, g, &a, &b, &e));
        u = _unionem_numerare(ordo, a, b);
        CREDO_NECESSE(u < UNIONES_LATAE);
        latus->numeri[u]++;
    }
}

/* -1, 0, 1 ut x <, =, > y */
interior s32
_lata_comparare (
    constans SumptusLatus* x,
    constans SumptusLatus* y)
{
    i32 u;

    per (u = UNIONES_LATAE; u > ZEPHYRUM; u--)
    {
        si (x->numeri[u - I] != y->numeri[u - I])
        {
            redde x->numeri[u - I] < y->numeri[u - I] ? -I : I;
        }
    }
    redde ZEPHYRUM;
}

/* >= 2^64? cifra ulla in 2^80 aut supra, aut numeri[3] >= 16; aliter
 * valor < 15 * 2^60 + 2^60 = 2^64 */
interior b32
_latum_saturat (
    constans SumptusLatus* x)
{
    i32 u;

    per (u = IV; u < UNIONES_LATAE; u++)
    {
        si (x->numeri[u] != ZEPHYRUM)
        {
            redde VERUM;
        }
    }
    redde x->numeri[III] >= XVI;
}

interior i64
_latum_valor (
    constans SumptusLatus* x)
{
    redde ((i64)x->numeri[III] << LX) + ((i64)x->numeri[II] << XL)
        + ((i64)x->numeri[I] << XX) + (i64)x->numeri[0];
}

/* regula T5b (ante T5c) ex sumptibus coactis: abicitur candidatus cuius
 * multiplicationes saturatae limitem superant (limes = incumbentis,
 * aut 2^64 - 2 si incumbens saturatus); deinde (multiplicationes,
 * octeti, k). Summae partiales crescunt, ergo abiectio in cursu =
 * summa finalis > limes. */
interior i32
_victorem_veterem (
    constans ContractioSumptus* coacti)
{
    i32 victor = ZEPHYRUM;
    i32 k;

    per (k = I; k <= CANDIDATI_LATI; k++)
    {
        constans ContractioSumptus* s      = &coacti[k - I];
                               i64  limes  = CONTRACTIO_SATURATUM;

        si (victor != ZEPHYRUM)
        {
            limes = coacti[victor - I].multiplicationes;
            si (limes == CONTRACTIO_SATURATUM)
            {
                limes = CONTRACTIO_SATURATUM - I;
            }
        }
        si (s->multiplicationes > limes)
        {
            perge;
        }
        si (   victor == ZEPHYRUM
            || s->multiplicationes < coacti[victor - I].multiplicationes
            || (   s->multiplicationes
                   == coacti[victor - I].multiplicationes
                && s->octeti_officinae
                   < coacti[victor - I].octeti_officinae))
        {
            victor = k;
        }
    }
    redde victor;
}

/* rete t cum dimensionibus 2^20: candidati coacti a probatione
 * aestimati exacte; OPTIMUS (OMNES) argmin (exactus, octeti, k)
 * reddere debet; aestimati = coacti; abiecti victore exacte cariores.
 * saturata: retia quorum omnes candidati >= 2^64; mutata: retia ubi
 * regula vetus alium eligit ac exactus. */
interior vacuum
_optimum_latum_probare (
             Piscina* piscina,
                 i32  t,
    constans Fortuitum* f,
                 i32* saturata,
                 i32* mutata)
{
         constans i32  vicies   = (i32)0x100000UL;           /* 2^20 */
         SumptusLatus  lati[CANDIDATI_LATI];
    ContractioSumptus  coacti[CANDIDATI_LATI];
       ContractioOrdo* optimus;
                  b32  omnes_saturati  = VERUM;
                  i32  victor          = ZEPHYRUM;
                  i32  k;

    per (k = I; k <= CANDIDATI_LATI; k++)
    {
        ContractioOrdo* coactus = _ordinare_optime(_rete_probandum(
            piscina, t, f, vicies), XVI, CONTRACTIO_SATURATUM, k,
            piscina);

        CREDO_AEQUALIS_I32(contractio_ordo_candidatus(coactus), k);
        coacti[k - I] = contractio_sumptus(coactus);
        _sumptum_latum_computare(coactus, &lati[k - I]);
        /* aestimatio nostra contra summam saturatam contractionis */
        si (_latum_saturat(&lati[k - I]))
        {
            CREDO_AEQUALIS_I64(coacti[k - I].multiplicationes,
                CONTRACTIO_SATURATUM);
        }
        alioquin
        {
            omnes_saturati = FALSUM;
            CREDO_AEQUALIS_I64(coacti[k - I].multiplicationes,
                _latum_valor(&lati[k - I]));
        }
        si (victor == ZEPHYRUM)
        {
            victor = k;
        }
        alioquin
        {
            s32 r = _lata_comparare(&lati[k - I], &lati[victor - I]);

            si (   r < ZEPHYRUM
                || (   r == ZEPHYRUM
                    && coacti[k - I].octeti_officinae
                       < coacti[victor - I].octeti_officinae))
            {
                victor = k;
            }
        }
    }
    si (omnes_saturati)
    {
        (*saturata)++;
    }
    si (_victorem_veterem(coacti) != victor)
    {
        (*mutata)++;
    }

    optimus = _ordinare_optime(_rete_probandum(piscina, t, f, vicies),
        XVI, CONTRACTIO_SATURATUM, CONTRACTIO_CANDIDATUS_OMNES,
        piscina);
    CREDO_AEQUALIS_I32(contractio_ordo_candidatus(optimus), victor);
    per (k = I; k <= CANDIDATI_LATI; k++)
    {
        ContractioSumptus simulatus;

        si (contractio_ordo_candidati(optimus, k, &simulatus))
        {
            _sumptus_aequales(coacti[k - I], simulatus);
        }
        alioquin
        {
            CREDO_VERUM(_lata_comparare(&lati[k - I], &lati[victor - I])
                > ZEPHYRUM);
        }
    }
}

/* retia fortuita CCC (semen MMXXVI, ut "fortuita independenter") et
 * tricae V, dimensiones omnes 2^20. Numeri saturatorum et mutatorum
 * fixi: mutata > 0 probationem non vacuam facit. Ante T5c FRACTA in
 * CXXXV retibus mutatis (victor = candidatus I, regula vetus) et in
 * MMLXVI candidatis abiectis victore vilioribus. */
interior vacuum
_probare_optimum_latum (
    CredoContextus* c)
{
    Piscina* piscina   = c->piscina;
       Sors  s;
        i32  saturata  = ZEPHYRUM;
        i32  mutata    = ZEPHYRUM;
        i32  t;

    sors_seminare(&s, (i64)MMXXVI, ZEPHYRUM);
    per (t = ZEPHYRUM; t < RETIA_PROBANDA; t++)
    {
        PiscinaNotatio nota = piscina_notare(piscina);
             Fortuitum f;
                   i32 j;

        si (t < CCC)
        {
            _fortuitum(&s, &f);
            per (j = ZEPHYRUM; j < f.numerus_indicum; j++)
            {
                f.dimensiones[j] = (i32)0x100000UL;
            }
        }
        _optimum_latum_probare(piscina, t, &f, &saturata, &mutata);
        piscina_reficere(piscina, nota);
    }
    /* proprietates candidatorum coactorum, non electionis: T5c eas non
     * mutat */
    CREDO_AEQUALIS_I32(saturata, CCXII);
    CREDO_AEQUALIS_I32(mutata, CXXXV);
}


/* ==================================================
 * Electio exacta, dimensiones quaelibet (recensio T5c M1, M2, L4)
 * ================================================== */

/* "optimus latus" dimensiones 2^20 solas habet: summae potentiae duorum,
 * portatio inter cifras vix fit, et summae infra 2^1007 manent. Hic
 * dimensiones non potentiae (3^20, 2^32 - 1, 2^32 - 5, fortuitae) et
 * retia crassa supra 2^1024; probatio sumptum per magnus aestimat. */
#define MAGNI_TENSORES  XIV
#define MAGNI_INDICES   CC
#define RETIA_MAGNA     C      /* per modum */

nomen structura {
    i32 numerus_indicum;
    i32 numerus_tensorum;
    i32 dimensiones[MAGNI_INDICES];
    i32 tensor_a[MAGNI_INDICES];
    i32 tensor_b[MAGNI_INDICES];
    i32 plani[II * MAGNI_INDICES];
    i32 longitudines[MAGNI_TENSORES];
} FortuitumMagnum;

/* potentia 2^20..2^31, 2^32 - 1, 2^31, 2^32 - 5 (primus), 3^20, aut
 * fortuita in [2^20, 2^32) */
interior i32
_dimensio_magna (
    Sors* s)
{
    i32 r = sors_intra(s, VI);

    si (r == ZEPHYRUM)
    {
        redde (i32)I << (XX + sors_intra(s, XII));
    }
    si (r == I)
    {
        redde (i32)0xFFFFFFFFUL;
    }
    si (r == II)
    {
        redde (i32)0x80000000UL;
    }
    si (r == III)
    {
        redde (i32)0xFFFFFFFBUL;
    }
    si (r == IV)
    {
        redde (i32)0xCFD41B91UL;                     /* 3^20 */
    }
    redde (i32)0x100000UL + sors_proximum(s) % (i32)0xFFF00000UL;
}

/* 1 (3/10), 2 (2/10), 3, 4..7, magna (3/10) */
interior i32
_dimensio_mixta (
    Sors* s)
{
    i32 r = sors_intra(s, X);

    si (r < III)
    {
        redde I;
    }
    si (r < V)
    {
        redde II;
    }
    si (r == V)
    {
        redde III;
    }
    si (r == VI)
    {
        redde IV + sors_intra(s, IV);
    }
    redde _dimensio_magna(s);
}

interior vacuum
_indicem_magnum_addere (
    FortuitumMagnum* f,
                i32  a,
                i32  b,
                i32  dimensio)
{
    f->tensor_a[f->numerus_indicum]     = a;
    f->tensor_b[f->numerus_indicum]     = b;
    f->dimensiones[f->numerus_indicum]  = dimensio;
    f->numerus_indicum++;
}

/* modus 0 (mixtus): 2..14 tensores, 0..28 indices dimensionis mixtae
 * inter duos tensores distinctos. Modus 1 (crassus): 3..8 tensores,
 * n .. 2n - 1 paria, quodque 1..14 indicibus parallelis (magna ter de
 * quattuor) - ordines alii supra 2^1024, alii infra. */
interior vacuum
_fortuitum_magnum (
               Sors* s,
                i32  modus,
    FortuitumMagnum* f)
{
    i32 initia[MAGNI_TENSORES];
    i32 j;
    i32 k;

    f->numerus_indicum = ZEPHYRUM;
    si (modus == ZEPHYRUM)
    {
        i32 m;

        f->numerus_tensorum  = II + sors_intra(s, XIII);
        m                    = sors_intra(s, XXIX);
        per (j = ZEPHYRUM; j < m; j++)
        {
            i32 a = sors_intra(s, f->numerus_tensorum);
            i32 b = sors_intra(s, f->numerus_tensorum - I);

            si (b >= a)
            {
                b++;
            }
            _indicem_magnum_addere(f, a, b, _dimensio_mixta(s));
        }
    }
    alioquin
    {
        i32 paria;
        i32 p;

        f->numerus_tensorum  = III + sors_intra(s, VI);
        paria                = f->numerus_tensorum
                               + sors_intra(s, f->numerus_tensorum);
        per (p = ZEPHYRUM; p < paria; p++)
        {
            i32 a          = sors_intra(s, f->numerus_tensorum);
            i32 b          = sors_intra(s, f->numerus_tensorum - I);
            i32 multiplex  = I + sors_intra(s, XIV);
            i32 q;

            si (b >= a)
            {
                b++;
            }
            per (q = ZEPHYRUM;
                 q < multiplex && f->numerus_indicum < MAGNI_INDICES;
                 q++)
            {
                _indicem_magnum_addere(f, a, b,
                    sors_intra(s, IV) == ZEPHYRUM ? _dimensio_mixta(s)
                    : _dimensio_magna(s));
            }
        }
    }
    per (k = ZEPHYRUM; k < f->numerus_tensorum; k++)
    {
        f->longitudines[k] = ZEPHYRUM;
    }
    per (j = ZEPHYRUM; j < f->numerus_indicum; j++)
    {
        f->longitudines[f->tensor_a[j]]++;
        f->longitudines[f->tensor_b[j]]++;
    }
    initia[ZEPHYRUM] = ZEPHYRUM;
    per (k = I; k < f->numerus_tensorum; k++)
    {
        initia[k] = initia[k - I] + f->longitudines[k - I];
    }
    per (j = ZEPHYRUM; j < f->numerus_indicum; j++)
    {
        f->plani[initia[f->tensor_a[j]]++] = j;
        f->plani[initia[f->tensor_b[j]]++] = j;
    }
}

interior ContractioRete*
_rete_magnum (
                     Piscina* piscina,
    constans FortuitumMagnum* f)
{
    redde _rete(piscina, f->dimensiones, f->numerus_indicum, f->plani,
        f->longitudines, f->numerus_tensorum);
}

/* x, aut tectum si x maius: supra 2^1024 regula valores aequat, ergo
 * nihil perditur, et numeri parvi manent (sine tecto membra producti
 * retium crassorum memoriam sectionis supra CCLVI MiB tollebant) */
interior Magnus
_magnum_tegere (
    Magnus x,
    Magnus tectum)
{
    redde magnus_compara(x, tectum) > ZEPHYRUM ? tectum : x;
}

/* sumptus exactus (tectus ad 2^1024): summa per gradus producti
 * dimensionum unionis indicum operandorum - magnus, sine summa
 * bibliothecae */
interior Magnus
_sumptum_magnum_computare (
       constans ContractioOrdo* ordo,
    constans FortuitumMagnum* f,
                      Magnus  tectum,
                     Piscina* piscina)
{
    Magnus summa = magnus_ex_s64((s64)ZEPHYRUM);
       i32 g;

    per (g = ZEPHYRUM; g < contractio_ordo_gradus_numerus(ordo); g++)
    {
        constans i32* ia;
        constans i32* ib;
                 i32  na;
                 i32  nb;
                 i32  a;
                 i32  b;
                 i32  e;
                 i32  x;
                 i32  y;
              Magnus  productum = magnus_ex_s64((s64)I);

        CREDO_NECESSE(contractio_ordo_gradus(ordo, g, &a, &b, &e));
        CREDO_NECESSE(contractio_ordo_indices(ordo, a, &ia, &na));
        CREDO_NECESSE(contractio_ordo_indices(ordo, b, &ib, &nb));
        per (x = ZEPHYRUM; x < na; x++)
        {
            productum = _magnum_tegere(magnus_multiplica(productum,
                magnus_ex_s64((s64)f->dimensiones[ia[x]]), piscina),
                tectum);
        }
        per (y = ZEPHYRUM; y < nb; y++)
        {
            b32 communis = FALSUM;

            per (x = ZEPHYRUM; x < na; x++)
            {
                si (ia[x] == ib[y])
                {
                    communis = VERUM;
                }
            }
            si (!communis)
            {
                productum = _magnum_tegere(magnus_multiplica(productum,
                    magnus_ex_s64((s64)f->dimensiones[ib[y]]), piscina),
                    tectum);
            }
        }
        summa = _magnum_tegere(magnus_adde(summa, productum, piscina),
            tectum);
    }
    redde summa;
}

/* -1, 0, 1 ut x <, =, > y, valoribus >= tectum (2^1024) aequalibus -
 * regula documentata (contractio.h, OPTIMUS) */
interior s32
_magnos_comparare (
    Magnus x,
    Magnus y,
    Magnus tectum)
{
    b32 x_supra = magnus_compara(x, tectum) >= ZEPHYRUM;
    b32 y_supra = magnus_compara(y, tectum) >= ZEPHYRUM;

    si (x_supra && y_supra)
    {
        redde ZEPHYRUM;
    }
    si (x_supra != y_supra)
    {
        redde x_supra ? I : -I;
    }
    redde magnus_compara(x, y);
}

/* multiplicationes publicae = min(exactus, 2^64 - 1) */
interior vacuum
_publicum_magnum_probare (
       i64  multiplicationes,
    Magnus  exactus,
    Magnus  saturatum,
   Piscina* piscina)
{
    Magnus publicum;

    si (magnus_compara(exactus, saturatum) >= ZEPHYRUM)
    {
        CREDO_AEQUALIS_I64(multiplicationes, CONTRACTIO_SATURATUM);
        redde;
    }
    publicum = magnus_adde(magnus_multiplica(
        magnus_ex_s64((s64)(multiplicationes >> XXXII)),
        magnus_ex_s64((s64)0x100000000UL), piscina),
        magnus_ex_s64((s64)(multiplicationes & (i64)0xFFFFFFFFUL)),
        piscina);
    CREDO_VERUM(magnus_aequalis(publicum, exactus));
}

/* _melior documentatus: aptus prius; inter aptos summa tecta; deinde
 * octeti; deinde k */
interior b32
_melior_magnus (
                           i32  k,
                           i32  j,
               constans Magnus* exacti,
    constans ContractioSumptus* coacti,
                           i64  octeti_maximi,
                        Magnus  tectum)
{
    b32 aptus_k = coacti[k - I].octeti_officinae <= octeti_maximi;
    b32 aptus_j = coacti[j - I].octeti_officinae <= octeti_maximi;

    si (aptus_k != aptus_j)
    {
        redde aptus_k;
    }
    si (aptus_k)
    {
        s32 r = _magnos_comparare(exacti[k - I], exacti[j - I], tectum);

        si (r != ZEPHYRUM)
        {
            redde r < ZEPHYRUM;
        }
    }
    si (coacti[k - I].octeti_officinae != coacti[j
        - I].octeti_officinae)
    {
        redde coacti[k - I].octeti_officinae
            < coacti[j - I].octeti_officinae;
    }
    redde k < j;
}

/* OPTIMUS (OMNES) contra regulam ex sumptibus coactis simulatam:
 * incumbente apto candidatus abicitur sse summa eius tecta incumbentis
 * superat (summae partiales crescunt: abiectio in cursu = summa finalis
 * maior). Victor et ipsa copia aestimatorum congruere debent. */
interior i32
_electionem_magnam_probare (
                     Piscina* piscina,
    constans FortuitumMagnum* f,
              constans Magnus* exacti,
    constans ContractioSumptus* coacti,
                         i64  octeti_maximi,
                      Magnus  tectum)
{
    ContractioOrdo* optimus;
               b32  aestimandi[CANDIDATI_LATI];
               i32  incumbens = ZEPHYRUM;
               i32  k;

    per (k = I; k <= CANDIDATI_LATI; k++)
    {
        si (   incumbens                              != ZEPHYRUM
            && coacti[incumbens - I].octeti_officinae <= octeti_maximi
            && _magnos_comparare(exacti[k - I], exacti[incumbens - I],
                   tectum) > ZEPHYRUM)
        {
            aestimandi[k - I] = FALSUM;
            perge;
        }
        aestimandi[k - I] = VERUM;
        si (   incumbens == ZEPHYRUM
            || _melior_magnus(k, incumbens, exacti, coacti,
                   octeti_maximi, tectum))
        {
            incumbens = k;
        }
    }
    optimus = _ordinare_optime(_rete_magnum(piscina, f), XVI,
        octeti_maximi, CONTRACTIO_CANDIDATUS_OMNES, piscina);
    CREDO_AEQUALIS_I32(contractio_ordo_candidatus(optimus), incumbens);
    per (k = I; k <= CANDIDATI_LATI; k++)
    {
        ContractioSumptus simulatus;
                      b32 aestimatus =
                          contractio_ordo_candidati(optimus,
                              k, &simulatus);

        CREDO_AEQUALIS_I32((i32)aestimatus, (i32)aestimandi[k - I]);
        si (aestimatus)
        {
            _sumptus_aequales(coacti[k - I], simulatus);
        }
    }
    redde incumbens;
}

nomen structura {
    i32 saturata;       /* omnes candidati >= 2^64 - 1 */
    i32 transeuntia;    /* candidati alii >= 2^1024, alii infra */
    i32 supra;          /* omnes >= 2^1024 */
    i32 mutata;         /* victor alius sub octeti_maximi */
} NumeriMagni;

interior vacuum
_optimum_magnum_probare (
                     Piscina* piscina,
    constans FortuitumMagnum* f,
                      Magnus  tectum,
                      Magnus  saturatum,
                 NumeriMagni* numeri)
{
               Magnus exacti[CANDIDATI_LATI];
    ContractioSumptus coacti[CANDIDATI_LATI];
                  i32 supra     = ZEPHYRUM;
                  i32 saturati  = ZEPHYRUM;
                  i32 victor;
                  i32 k;

    per (k = I; k <= CANDIDATI_LATI; k++)
    {
        ContractioOrdo* coactus = _ordinare_optime(_rete_magnum(piscina,
            f), XVI, CONTRACTIO_SATURATUM, k, piscina);

        CREDO_AEQUALIS_I32(contractio_ordo_candidatus(coactus), k);
        coacti[k - I] = contractio_sumptus(coactus);
        exacti[k - I] = _sumptum_magnum_computare(coactus, f, tectum,
            piscina);
        _publicum_magnum_probare(coacti[k - I].multiplicationes,
            exacti[k - I], saturatum, piscina);
        si (magnus_compara(exacti[k - I], tectum) >= ZEPHYRUM)
        {
            supra++;
        }
        si (magnus_compara(exacti[k - I], saturatum) >= ZEPHYRUM)
        {
            saturati++;
        }
    }
    si (saturati == CANDIDATI_LATI)
    {
        numeri->saturata++;
    }
    si (supra == CANDIDATI_LATI)
    {
        numeri->supra++;
    }
    alioquin si (supra > ZEPHYRUM)
    {
        numeri->transeuntia++;
    }
    victor = _electionem_magnam_probare(piscina, f, exacti, coacti,
        CONTRACTIO_SATURATUM, tectum);
    /* L4: tabula victoris uno octeto supra limitem - apti et non apti
     * miscentur */
    si (   coacti[victor - I].octeti_officinae > ZEPHYRUM
        && _electionem_magnam_probare(piscina, f, exacti, coacti,
               coacti[victor - I].octeti_officinae - I, tectum)
           != victor)
    {
        numeri->mutata++;
    }
}

/* C retia mixta et C crassa (semen MMXXVI, series I). Numeri fixi
 * (proprietates candidatorum coactorum, non electionis): transeuntia
 * et supra > 0 regulam 2^1024 probant, mutata > 0 limitem octetorum.
 * Plantae recensionis T5c rubrae: F1 summa sine saturatione, F2
 * saturata = non saturata, F3 portatio additionis omissa (quas
 * "optimus latus" non videbat). */
interior vacuum
_probare_optimum_magnum (
    CredoContextus* c)
{
          Piscina* piscina = c->piscina;
           Magnus  tectum = magnus_potentia(magnus_ex_s64((s64)II),
               MXXIV,
               piscina);
           Magnus saturatum = magnus_subtrahe(magnus_potentia(
               magnus_ex_s64((s64)II), LXIV, piscina),
               magnus_ex_s64((s64)I), piscina);
             Sors s;
      NumeriMagni numeri;
              i32 t;

    numeri.saturata     = ZEPHYRUM;
    numeri.transeuntia  = ZEPHYRUM;
    numeri.supra        = ZEPHYRUM;
    numeri.mutata       = ZEPHYRUM;
    sors_seminare(&s, (i64)MMXXVI, (i64)I);
    per (t = ZEPHYRUM; t < II * RETIA_MAGNA; t++)
    {
        PiscinaNotatio nota = piscina_notare(piscina);
       FortuitumMagnum f;

        _fortuitum_magnum(&s, t < RETIA_MAGNA ? ZEPHYRUM : I, &f);
        _optimum_magnum_probare(piscina, &f, tectum, saturatum,
            &numeri);
        piscina_reficere(piscina, nota);
    }
    CREDO_AEQUALIS_I32(numeri.saturata, CLI);
    CREDO_AEQUALIS_I32(numeri.transeuntia, XI);
    CREDO_AEQUALIS_I32(numeri.supra, XLII);
    CREDO_AEQUALIS_I32(numeri.mutata, LXXIV);
}

/* FNV-1a, octeti viii valoris */
interior i64
_digestum_addere (
    i64 h,
    i64 v)
{
    i32 b;

    per (b = ZEPHYRUM; b < VIII; b++)
    {
        h ^= (v >> (VIII * b)) & (i64)0xFFUL;
        h *= (i64)0x100000001B3UL;
    }
    redde h;
}

interior i64
_digestum_ordinis (
                     i64  h,
    constans ContractioOrdo* ordo)
{
    ContractioSumptus s = contractio_sumptus(ordo);
                  i32 g;

    h = _digestum_addere(h, (i64)contractio_ordo_candidatus(ordo));
    h = _digestum_addere(h, s.multiplicationes);
    h = _digestum_addere(h, s.octeti_officinae);
    h = _digestum_addere(h, s.apex);
    h = _digestum_addere(h, (i64)s.latitudo);
    per (g = ZEPHYRUM; g < contractio_ordo_gradus_numerus(ordo); g++)
    {
        i32 a;
        i32 b;
        i32 e;

        CREDO_NECESSE(contractio_ordo_gradus(ordo, g, &a, &b, &e));
        h = _digestum_addere(h, (i64)a);
        h = _digestum_addere(h, (i64)b);
        h = _digestum_addere(h, (i64)e);
    }
    redde h;
}

/* victores retium t = 0 .. CCC + IV dimensionibus suis (OPTIMUS,
 * conatus XVI, limen 0), notati 2026-11-06 ante T5c */
interior constans i32 VICTORES_INFRA[RETIA_PROBANDA] = {
    1, 1, 1, 2, 5, 3, 1, 1, 1, 1, 2, 2, 1, 2, 1, 1, 1, 1, 1, 2, 5, 1, 1,
        1,
    1, 1, 1, 1, 1, 2, 1, 1, 1, 1, 1, 1, 2, 1, 4, 2, 1, 1, 1, 9, 1, 1, 2,
        1,
    2, 1, 1, 1, 2, 1, 1, 1, 1, 1, 1, 1, 2, 1, 9, 6, 1, 1, 2, 1, 3, 1, 1,
        1,
    1, 1, 1, 2, 2, 2, 1, 1, 2, 2, 1, 1, 1, 2, 1, 1, 1, 7, 2, 2, 1, 1, 2,
        1,
    1, 2, 1, 5, 1, 1, 1, 2, 7, 1, 4, 1, 1, 1, 1, 1, 2, 3, 3, 1, 1, 1, 1,
        2,
    1, 2, 1, 2, 1, 1, 2, 1, 2, 2, 2, 1, 1, 3, 1, 1, 1, 1, 1, 2, 6, 2, 2,
        1,
    1, 2, 1, 1, 2, 1, 6, 2, 1, 2, 1, 1, 1, 1, 1, 1, 1, 1, 2, 1, 4, 2, 1,
        2,
    1, 1, 3, 1, 1, 1, 1, 1, 1, 1, 4, 1, 1, 1, 1, 1, 1, 1, 1, 11, 2, 1,
        2, 1,
    1, 1, 2, 3, 1, 1, 1, 1, 1, 1, 1, 1, 1, 4, 1, 2, 2, 2, 1, 1, 2, 1, 1,
        1,
    3, 1, 1, 1, 4, 1, 2, 1, 2, 1, 1, 1, 1, 2, 1, 2, 1, 1, 1, 1, 1, 1, 1,
        1,
    3, 1, 2, 2, 1, 2, 1, 1, 1, 1, 1, 1, 1, 2, 1, 2, 1, 1, 7, 1, 8, 1, 1,
        4,
    2, 1, 1, 1, 1, 2, 2, 1, 1, 1, 4, 1, 1, 2, 1, 2, 1, 2, 1, 3, 1, 5, 2,
        2,
    1, 1, 1, 1, 1, 1, 3, 2, 1, 1, 2, 2, 2, 2, 19, 2, 3
};

/* infra 2^64 nihil mutatur: retia eadem dimensionibus suis (CCC
 * fortuita, tricae V), OPTIMUS conatus XVI limen 0 - victores et
 * digestum (victor, sumptus, gradus) ante T5c notata */
interior vacuum
_probare_optimum_infra (
    CredoContextus* c)
{
    Piscina* piscina   = c->piscina;
       Sors  s;
        i64  digestum  = (i64)0xCBF29CE484222325UL;
        i32  t;

    sors_seminare(&s, (i64)MMXXVI, ZEPHYRUM);
    per (t = ZEPHYRUM; t < RETIA_PROBANDA; t++)
    {
        PiscinaNotatio  nota = piscina_notare(piscina);
             Fortuitum  f;
        ContractioOrdo* ordo;

        si (t < CCC)
        {
            _fortuitum(&s, &f);
        }
        ordo = _ordinare_optime(_rete_probandum(piscina, t, &f, II),
            XVI,
            CONTRACTIO_SATURATUM, CONTRACTIO_CANDIDATUS_OMNES, piscina);
        CREDO_AEQUALIS_I32(contractio_ordo_candidatus(ordo),
            VICTORES_INFRA[t]);
        digestum = _digestum_ordinis(digestum, ordo);
        piscina_reficere(piscina, nota);
    }
    CREDO_AEQUALIS_I64(digestum, (i64)0x27D8F165F3E33D99UL);
}


/* ==================================================
 * Suita
 * ================================================== */

interior constans CredoSectio SECTIONES[] = {
    { "optiones ordinariae", _probare_optiones, NIHIL, NIHIL, NIHIL,
      NIHIL },
    { "catena", _probare_catenam, NIHIL, NIHIL, NIHIL, NIHIL },
    { "anulus", _probare_anulum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "torus", _probare_torum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "stella", _probare_stellam, NIHIL, NIHIL, NIHIL, NIHIL },
    { "disiuncta et scalares", _probare_disiunctas, NIHIL, NIHIL, NIHIL,
      NIHIL },
    { "vacuum", _probare_vacuum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "saturatio", _probare_saturata, NIHIL, NIHIL, NIHIL, NIHIL },
    { "fortuita independenter", _probare_fortuita, NIHIL, NIHIL, NIHIL,
      NIHIL },
    { "renumeratio et determinatio", _probare_permutationem, NIHIL,
      NIHIL, NIHIL, NIHIL },
    { "refutationes", _probare_refutationes, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "officina", _probare_officinam, NIHIL, NIHIL, NIHIL, NIHIL },
    { "scalares multi", _probare_vacuos_multos, NIHIL, NIHIL, NIHIL,
      NIHIL },
    { "vis bruta", _probare_vim_brutam, NIHIL, NIHIL, NIHIL, NIHIL },
    { "anuli Z et Z[t]", _probare_anulos, NIHIL, NIHIL, NIHIL, NIHIL },
    { "moduli magni", _probare_modulos_magnos, NIHIL, NIHIL, NIHIL,
      NIHIL },
    { "reductio prope 2^64", _probare_marginem_verbi, NIHIL, NIHIL,
        NIHIL,
      NIHIL },
    { "reusus et refutationes", _probare_iterationem, NIHIL, NIHIL,
        NIHIL,
      NIHIL },
    { "dimensiones unae", _probare_dimensiones_unas, NIHIL, NIHIL,
        NIHIL,
      NIHIL },
    { "retia minima", _probare_retia_minima, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "anulus saturatus", _probare_anulum_saturatum, NIHIL, NIHIL,
        NIHIL,
      NIHIL },
    { "optimus exactus", _probare_optimum_exactum, NIHIL, NIHIL, NIHIL,
      NIHIL },
    { "optimus fortuitus", _probare_optimum_fortuitum, NIHIL, NIHIL,
        NIHIL,
      NIHIL },
    { "cursus fortuiti", _probare_cursus_fortuitos, NIHIL, NIHIL, NIHIL,
      NIHIL },
    { "optimus exsecutio", _probare_optimum_exsecutionem, NIHIL, NIHIL,
      NIHIL, NIHIL },
    { "anulus numerans", _probare_anulum_numerantem, NIHIL,
      _purgare_anulum_numerantem, NIHIL, NIHIL },
    { "optimus optiones", _probare_optimum_optiones, NIHIL, NIHIL,
        NIHIL,
      NIHIL },
    { "optimus latus", _probare_optimum_latum, NIHIL, NIHIL, NIHIL,
      NIHIL },
    { "optimus infra 2^64", _probare_optimum_infra, NIHIL, NIHIL, NIHIL,
      NIHIL },
    { "optimus magnus", _probare_optimum_magnum, NIHIL, NIHIL, NIHIL,
      NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("contractio", SECTIONES);
}
