#include "orbis_terrenum.h"
#include "mathematica.h"
#include "orbis_insulae_loca.h"

/* unitates a ripa ubi solum subtile solum latum non mutat (ex toto
 * prope aquam, paulatim ultra) */
#define RIPAE_TUTELA 4.0f

/* FUNDAMENTUM ORBIS (orbis-spec gradus IV): altitudo lata insulae */
interior f32
_fundamentum (
    constans vacuum* datum,
                f32  x,
                f32  z)
{
    constans OrbisTerrenum* o = (constans OrbisTerrenum*)datum;
                       f32  solum = orbis_aquae_solum_in(o->aqua, x, z);
                 OrbisRipa  ripa;

    si (o->insula)
    {
        solum = orbis_insulae_solum_in(o->insula, x, z, solum);
    }
    si (!orbis_ripam_quaerere(o->alvei, x, z, &ripa))
    {
        redde solum;
    }
    redde orbis_alvei_solum(&ripa, solum,
        orbis_librae_in(o->libra, x, z))
        - orbis_cataractae_depressio(o->cataractae, x, z, ripa.ripa);
}

/* LIBRA AQUAE LOCI (gradus IV d): lacus libram suam habet */
interior f32
_libra (
    constans vacuum* datum,
                f32  x,
                f32  z)
{
    constans OrbisTerrenum* o      = (constans OrbisTerrenum*)datum;
                       f32  libra  = orbis_librae_in(o->libra, x, z);
                 OrbisRipa  ripa;
                       f32  pondus;
                       f32  d;

    si (!orbis_ripam_quaerere(o->alvei, x, z, &ripa))
    {
        redde libra;
    }
    /* prope flumen libra eius, et in ripa ipsa supra eam: solum
     * subtile ibi evanescit, ne alveum impleat aut ripam sub aquam
     * deprimat */
    d       = ripa.ripa > 0.0f ? ripa.ripa : 0.0f;
    pondus  = 1.0f - d / ORBIS_RIPAE_SPATIUM;
    redde libra + (ripa.libra - libra) * pondus
        + (d < RIPAE_TUTELA ? 2.5f * (1.0f - d / RIPAE_TUTELA) : 0.0f);
}

f32
orbis_terrenum_aqua_in (
    constans OrbisTerrenum* o,
                       f32  x,
                       f32  z)
{
          f32 plana = orbis_aquae_planae_in(o->libra, x, z);
    OrbisRipa ripa;

    si (   orbis_ripam_quaerere(o->alvei, x, z, &ripa)
        && ripa.ripa <= 0.0f && ripa.libra > plana)
    {
        redde ripa.libra;
    }
    redde plana;
}

/* AQUA PLANA loci: libra corporis aquae, aut nulla (-1000) */
interior f32
_aqua_plana (
    constans vacuum* datum,
                f32  x,
                f32  z)
{
    redde orbis_terrenum_aqua_in((constans OrbisTerrenum*)datum, x, z);
}

/* PLAGAE ORBIS (gradus IV c): pondera plagarum insulae in puncto.
 * Series terreni (TERRENUM_LOCI_MAXIMI) plagas orbis eodem indice
 * tenet */
interior vacuum
_loca (
    constans vacuum* datum,
                f32  x,
                f32  z,
                f32* pondera)
{
    orbis_soli_pondera_in((constans OrbisSolum*)datum, x, z, pondera);
}

/* plagae per locum: lacus et mare formulam principalem tenent (sub
 * aqua sunt aut, donec lacus pingantur, cavae silvestres) */
interior vacuum
_loca_dare (
       constans OrbisSolum* solum,
             TerrenumRegio* regio)
{
    regio->loca.pondera  = _loca;
    regio->loca.datum    = solum;
    regio->loca.flexus   = 9.0f;
    (vacuum)terrenum_minorem_loci_addere(regio,
        TERRENUM_LOCUS_PRATUM, ORBIS_PLAGA_PRATUM);
    (vacuum)terrenum_minorem_loci_addere(regio,
        TERRENUM_LOCUS_PALUS, ORBIS_PLAGA_PALUS);
    (vacuum)terrenum_minorem_loci_addere(regio,
        TERRENUM_LOCUS_LITUS, ORBIS_PLAGA_LITUS);
    (vacuum)terrenum_minorem_loci_addere(regio,
        TERRENUM_LOCUS_SILVA_ALTA, ORBIS_PLAGA_SILVA_ALTA);
    (vacuum)terrenum_minorem_loci_addere(regio,
        TERRENUM_LOCUS_ALPINA, ORBIS_PLAGA_ALPINA);
    (vacuum)terrenum_minorem_loci_addere(regio,
        TERRENUM_LOCUS_RUPES, ORBIS_PLAGA_RUPES);
    (vacuum)terrenum_minorem_loci_addere(regio,
        TERRENUM_LOCUS_NIX, ORBIS_PLAGA_NIX);
}

OrbisTerrenum*
orbis_terrenum_parare (
                 Piscina*  piscina,
    constans OrbisMundus*  mundus,
                     s32   latus,
           TerrenumRegio*  regio,
      constans character** vitium)
{
    constans character* causa = NIHIL;
         OrbisTerrenum* o;
             OrbisAqua* aqua;
            OrbisLibra* libra;

    si (vitium)
    {
        *vitium = NIHIL;
    }
    si (!piscina || !mundus || !regio)
    {
        si (vitium)
        {
            *vitium = "argumentum deest";
        }
        redde NIHIL;
    }
    o     = (OrbisTerrenum*)piscina_allocare(piscina,
        magnitudo(OrbisTerrenum));
    aqua  = o ? orbis_aquam_computare(piscina, mundus, -latus / II,
        -latus / II, latus) : NIHIL;
    si (!aqua)
    {
        causa = "orbis computari non potest";
    }
    alioquin
    {
        o->insula      = NIHIL;
        o->loca        = NIHIL;
        o->locorum     = ZEPHYRUM;
        o->cataractae  = NIHIL;
        o->aqua        = aqua;
        o->solum       = orbis_solum_computare(piscina, mundus, aqua);
        /* lacus libram suam habent: libra per locum terreno et
         * pictori */
        libra       = orbis_libram_computare(piscina, aqua, o->solum);
        o->libra    = libra;
        o->flumina  = orbis_flumina_computare(piscina, mundus, aqua);
        o->alvei    = orbis_alveos_parare(piscina, aqua, libra,
            o->flumina);
        si (!libra)
        {
            causa = "libra orbis computari non potest";
        }
        alioquin si (!o->flumina || !o->alvei)
        {
            causa = "flumina orbis computari non possunt";
        }
    }
    si (causa)
    {
        si (vitium)
        {
            *vitium = causa;
        }
        redde NIHIL;
    }
    si (o->solum)
    {
        _loca_dare(o->solum, regio);
    }
    regio->fundamentum.altitudo     = _fundamentum;
    regio->fundamentum.aqua         = _aqua_plana;
    regio->fundamentum.libra_lenis  = _libra;
    regio->fundamentum.datum        = o;
    regio->fundamentum.libra        = regio->aqua;
    regio->aqua                     = 0.0f;
    redde o;
}

/* colores saxi et plagae: confinium leniter transitur */
#define CONFINIUM_COLORIS  6.0f

interior f32
_pars_coloris (
    f32 distantia)
{
    f32 t = 0.5f + 0.5f * distantia / CONFINIUM_COLORIS;

    redde t < 0.0f ? 0.0f : t > 1.0f ? 1.0f : t;
}

/* in tofo tabulae supra fauces planae sunt, etsi cella eorum ardua:
 * pratum siccum ferunt, non saxum nudum (parietes ipsi ex clivo
 * saxum sunt) */
interior vacuum
_loca_insulae (
    constans vacuum* datum,
                f32  x,
                f32  z,
                f32* pondera)
{
    constans OrbisTerrenum* o = (constans OrbisTerrenum*)datum;
                       f32  motum;

    _loca(o->solum, x, z, pondera);
    motum = pondera[ORBIS_PLAGA_RUPES]
        * _pars_coloris(orbis_insulae_tofus_in(o->insula, x, z));
    pondera[ORBIS_PLAGA_RUPES]   -= motum;
    pondera[ORBIS_PLAGA_PRATUM]  += motum;
}

OrbisTerrenum*
orbis_terrenum_insulam_parare (
                 Piscina*  piscina,
    constans OrbisMundus*  mundus,
                     s32   latus,
           TerrenumRegio*  regio,
      constans character** vitium)
{
      OrbisMundus  meus;
      OrbisInsula* insula;
    OrbisTerrenum* o;
        OrbisAqua* aqua;
 OrbisInsulaLocus* loca;
              s32  n;
              s32  s;

    si (vitium)
    {
        *vitium = "insula computari non potest";
    }
    si (!piscina || !mundus || !regio)
    {
        redde NIHIL;
    }
    meus         = *mundus;
    meus.campus  = NIHIL;
    insula       = orbis_insulam_ab_operariis_creare(piscina, &meus,
        latus, -I);
    si (!insula)
    {
        redde NIHIL;
    }
    loca = (OrbisInsulaLocus*)piscina_allocare(piscina,
        magnitudo(OrbisInsulaLocus) * ORBIS_INSULAE_LOCA_MAXIMA * II);
    si (!loca)
    {
        redde NIHIL;
    }
    meus.campus = &insula->campus;
    /* sinus montis: terra cavatur, deinde aqua denuo computatur */
    aqua = orbis_aquam_computare(piscina, &meus, -latus / II,
        -latus / II, latus);
    si (!aqua)
    {
        redde NIHIL;
    }
    n = orbis_insulae_loca_circorum(insula, aqua, loca,
        ORBIS_INSULAE_LOCA_MAXIMA);
    orbis_insulae_circos_fodere(insula, loca, n);
    o = orbis_terrenum_parare(piscina, &meus, latus, regio, vitium);
    si (o)
    {
        /* circi primi manent; schisti post eos */
        n = orbis_insulae_loca_graniti(insula, o->aqua, loca, n,
            ORBIS_INSULAE_LOCA_MAXIMA);
        s = orbis_insulae_loca_schisti(insula, o->aqua, loca + n,
            ORBIS_INSULAE_LOCA_MAXIMA);
        o->insula   = insula;
        o->loca     = loca;
        o->locorum  = n + s;
        o->cataractae        = orbis_cataractas_eligere(piscina,
            o->flumina, loca + n, s);
        regio->loca.pondera  = _loca_insulae;
        regio->loca.datum    = o;
    }
    redde o;
}

interior f32
_schisti_tabula (
    constans vacuum* datum,
                f32  x,
                f32  z)
{
    redde orbis_insulae_schistus_in((constans OrbisInsula*)datum, x, z);
}

interior f32
_tofi_tabula (
    constans vacuum* datum,
                f32  x,
                f32  z)
{
    redde orbis_insulae_tofus_in((constans OrbisInsula*)datum, x, z);
}

/* colores saxi nudi (sRGB): ut rupes vestitae prope videntur */
interior vacuum
_color_saxi (
    constans vacuum* datum,
                f32  x,
                f32  z,
                f32* rgb)
{
    hic_manens constans f32  SCHISTUS[III] = { 118.0f, 122.0f, 117.0f };
    hic_manens constans f32  TOFUS[III] = { 196.0f, 152.0f, 102.0f };
       constans OrbisInsula* insula = (constans OrbisInsula*)datum;
                        f32  t;
                        f32  s;
                        i32  k;

    t = _pars_coloris(orbis_insulae_tofus_in(insula, x, z));
    s = _pars_coloris(orbis_insulae_schistus_in(insula, x, z));
    s = s < 1.0f - t ? s : 1.0f - t;
    per (k = ZEPHYRUM; k < III; k++)
    {
        rgb[k] += (SCHISTUS[k] - rgb[k]) * s
            + (TOFUS[k] - rgb[k]) * t;
    }
}

#define GRADUS_IN_RADIANTE  57.29577951308232

b32
orbis_terrenum_saxa_dare (
    constans OrbisTerrenum* o,
            TerrenumPetrae* petrae,
             TerrenumTofus* tofus,
             TerrenumRegio* regio)
{
    constans OrbisInsula* insula   = o ? o->insula : NIHIL;
                     f32  summa_x  = 0.0f;
                     f32  summa_z  = 0.0f;
                     s32  k;

    si (!insula || !petrae || !tofus || !regio)
    {
        redde FALSUM;
    }
    petrae->tabula           = _schisti_tabula;
    petrae->tabulae_datum    = insula;
    tofus->tabula            = _tofi_tabula;
    tofus->tabulae_datum     = insula;
    petrae->aliena           = _tofi_tabula;
    petrae->alienae_datum    = insula;
    petrae->fontes_obscuri   = VERUM;
    petrae->rupes_lenes      = VERUM;
    regio->color_saxi        = _color_saxi;
    regio->color_saxi_datum  = insula;
    /* parietes tofi angustiores sunt quam pixela procul */
    regio->rupes_procul      = VERUM;
    /* in ipso iugo cursus incertus est (distantia ab axe ibi minima):
     * in utroque latere quaeritur */
    per (k = -III; k <= III; k++)
    {
        constans OrbisInsulaPunctum* p =
            &insula->forma.iugum[ORBIS_INSULAE_NODI / II];
        f32 cella  = (f32)ORBIS_CELLA / (f32)ORBIS_INSULAE_MINUTA;
        f32 c_x;
        f32 c_z;

        si (   k != ZEPHYRUM && orbis_insulae_cursus_in(insula,
            (f32)p->x * cella, (f32)p->z * cella + (f32)k * 0.02f
                * (f32)(insula->campus.latus * ORBIS_CELLA),
            &c_x, &c_z))
        {
            summa_x += c_x;
            summa_z += c_z;
        }
    }
    si (summa_x * summa_x + summa_z * summa_z > 0.01f)
    {
        /* cursus (x, z), semper in orientem; lapsus ad dextram eius:
         * (-z, x), ergo ad meridiem */
        f32 g = (f32)(mathematica_arcus_tangens((f64)summa_x,
            -(f64)summa_z) * GRADUS_IN_RADIANTE);

        petrae->directio = g < 0.0f ? g + 360.0f : g;
    }
    redde VERUM;
}

/* quot cellae viciniae (7 x 7) cellae q eiusdem plagae sint; 0 si
 * vicinia extra fenestram exit */
interior s32
_viciniam_numerare (
    constans OrbisSolum* solum,
                    s32  q,
                    s32  plaga)
{
    s32 latus    = solum->latus;
    s32 c_x      = q % latus;
    s32 c_z      = q / latus;
    s32 numerus  = ZEPHYRUM;
    s32 j;
    s32 k;

    si (   c_x < III || c_z < III || c_x >= latus - III
        || c_z >= latus - III)
    {
        redde ZEPHYRUM;
    }
    per (j = -III; j <= III; j++)
    {
        per (k = -III; k <= III; k++)
        {
            si ((s32)solum->plaga[(c_z + j) * latus + c_x + k]
                == plaga)
            {
                numerus++;
            }
        }
    }
    redde numerus;
}

s32
orbis_terrenum_plagam_quaerere (
    constans OrbisTerrenum* o,
                       s32  plaga,
                       f32* x,
                       f32* z)
{
    constans OrbisSolum* solum   = o ? o->solum : NIHIL;
                    s32  optima  = ZEPHYRUM;
                    s32  ubi     = ZEPHYRUM;
                    s32  q;

    si (!solum || !x || !z)
    {
        redde ZEPHYRUM;
    }
    per (q = ZEPHYRUM; q < solum->latus * solum->latus; q++)
    {
        s32 numerus;

        si ((s32)solum->plaga[q] != plaga)
        {
            perge;
        }
        numerus = _viciniam_numerare(solum, q, plaga);
        si (numerus > optima)
        {
            optima  = numerus;
            ubi     = q;
        }
    }
    si (optima > ZEPHYRUM)
    {
        *x = ((f32)(solum->x0 + ubi % solum->latus) + 0.5f)
            * (f32)ORBIS_CELLA;
        *z = ((f32)(solum->z0 + ubi / solum->latus) + 0.5f)
            * (f32)ORBIS_CELLA;
    }
    redde optima;
}

/* quantum altitudo in clima insulae plus valet quam in orbe: montes
 * insulae humiles sunt, sed frigidi esse debent */
#define CLIMATIS_ALTITUDO  1.6f
/* colles usque ad hoc supra mare aeque calidi sunt ac litus */
#define CLIMATIS_COLLES    30.0f
/* calor crudus inter quos silva frigida in calidam transit */
#define CLIMATIS_IMUM      0.42f
#define CLIMATIS_SUMMUM    0.58f

vacuum
orbis_terrenum_clima_dare (
    constans OrbisTerrenum* o,
      constans OrbisMundus* mundus,
                       f32  quota,
                OrbisClima* clima,
             TerrenumRegio* regio)
{
    si (!o || !mundus || !clima || !regio)
    {
        redde;
    }
    clima->aqua         = o->aqua;
    clima->semilatus    = 0.5f * (f32)ORBIS_CELLA
        * (f32)mundus->formula.insulae_latus;
    clima->quota        = quota;
    clima->altitudinis  = (f32)mundus->formula.altitudinis_unitates
        / CLIMATIS_ALTITUDO;
    regio->clima           = orbis_terrenum_calor;
    regio->climatis_datum  = clima;
}

f32
orbis_terrenum_calor (
    constans vacuum* datum,
                f32  x,
                f32  z)
{
    constans OrbisClima* c = (constans OrbisClima*)datum;
                    f32  solum;
                    f32  t;

    si (!(c->quota > 0.0f) || !(c->semilatus > 0.0f))
    {
        redde 0.0f;
    }
    t      = 2.0f * c->quota - 0.5f + 0.5f * z / c->semilatus;
    t      = t > 1.0f ? 1.0f : t;
    solum  = orbis_aquae_solum_in(c->aqua, x, z) - CLIMATIS_COLLES;
    t      -= (solum > 0.0f ? solum : 0.0f) / c->altitudinis;
    t      = (t - CLIMATIS_IMUM) / (CLIMATIS_SUMMUM - CLIMATIS_IMUM);
    t      = t < 0.0f ? 0.0f : (t > 1.0f ? 1.0f : t);
    redde t * t * (3.0f - 2.0f * t);
}
