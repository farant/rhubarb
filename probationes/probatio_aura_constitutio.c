/* probatio_aura_constitutio.c - mores aurae: ordinarii, proprii; nexus
 * ad tabulam communem; additamentum exemplare; valor recusatus */
#include "latina.h"
#include "piscina.h"
#include "filum.h"
#include "aura.h"
#include "aura_constitutio.h"
#include "constitutio.h"
#include "constitutio_lectio.h"
#include "constitutio_mores.h"
#include "credo.h"

#include <stddef.h>
#include <string.h>

#define VIA_PROCELLAE "additamenta/procella.stml"

interior ConstitutioAuctor
_auctor (
    Piscina* piscina)
{
    ConstitutioAuctor a;

    a.auctor        = chorda_ex_literis("probatio", piscina);
    a.additamentum  = chorda_ex_literis("", piscina);
    a.tempus        = I;
    redde a;
}

interior b32
_ponere (
    CredoContextus* c,
       Constitutio* tabula,
constans character* titulus,
               f32  valor,
  ConstitutioCausa* causa)
{
    ConstitutioAuctor auctor = _auctor(c->piscina);

    redde constitutio_ponere(tabula, CONSTITUTIO_MANUS, &auctor,
        titulus, constitutio_valor_fractus(valor), causa);
}

/* aura per secundas acta: effectus finis */
interior AuraEffectus
_agere (
    constans AuraMores* mores,
                   s32  ex,
                   s32  ad,
                   i32  secundae)
{
    Aura a;
     i32 k;

    aura_initiare_morum(&a, mores, ex);
    aura_metam_ponere(&a, ad);
    per (k = ZEPHYRUM; k < secundae; k++)
    {
        aura_gradi(&a, 1.0f);
    }
    redde aura_effectus(&a);
}

interior vacuum
_sectio_mores (
    CredoContextus* c)
{
       AuraMores m = aura_mores_ordinarii();
      AuraNumeri a;
      AuraNumeri b;
    AuraEffectus e;
    AuraEffectus f;
            Aura aura;
             s32 genus;
             s32 alterum;
             i32 k;

    (vacuum)c;
    CREDO_GRADUS("ordinarii idem dant ac sine moribus, bito pro bito");
    per (k = ZEPHYRUM; k < CC; k++)
    {
        a = aura_meta_partis(k * XXXI, (s32)(k % IV),
            (f32)k / 200.0f, k, k % III, &genus);
        b = aura_meta_partis_morum(&m, k * XXXI, (s32)(k % IV),
            (f32)k / 200.0f, k, k % III, &alterum);
        si (   genus                        != alterum
            || memcmp(&a, &b, magnitudo(a)) != ZEPHYRUM)
        {
            CREDO_VERUM(FALSUM);
            redde;
        }
    }
    per (genus = ZEPHYRUM; genus < AURA_GENERA; genus++)
    {
        e = _agere(NIHIL, AURA_SERENA, genus, XC);
        f = _agere(&m, AURA_SERENA, genus, XC);
        CREDO_VERUM(memcmp(&e, &f, magnitudo(e)) == ZEPHYRUM);
    }

    CREDO_GRADUS("mos mutatus effectum mutat, statim in aura viva");
    aura_initiare_morum(&aura, &m, AURA_IMBER);
    e                 = aura_effectus(&aura);
    m.nebula_pluviae  = 9.0f;
    f                 = aura_effectus(&aura);
    CREDO_F32_PROXIMUS(f.nebula - e.nebula, 5.5f, 0.0001f);

    CREDO_GRADUS("tempus brevius celerius mutat");
    m               = aura_mores_ordinarii();
    e               = _agere(&m, AURA_SERENA, AURA_IMBER, X);
    m.tempus_venti  = 2.0f;
    f               = _agere(&m, AURA_SERENA, AURA_IMBER, X);
    CREDO_VERUM(f.ventus > e.ventus + 0.3f);

    CREDO_GRADUS("pondus nullum genus tollit; omnia nulla: serena");
    memset(m.pondera, ZEPHYRUM, magnitudo(m.pondera));
    CREDO_AEQUALIS_S32(aura_genus_partis_morum(&m, VII, I, 0.5f, II,
        I), AURA_SERENA);
    m.pondera[I][AURA_IMBER] = 1.0f;
    per (k = ZEPHYRUM; k < XX; k++)
    {
        CREDO_AEQUALIS_S32(aura_genus_partis_morum(&m, k, I, 0.5f, k,
            I), AURA_IMBER);
    }

    CREDO_GRADUS("spatium nullum: gradus subitus, non numerus pravus");
    m                 = aura_mores_ordinarii();
    m.tectum_initium  = 0.85f;
    m.tectum_spatium  = 0.0f;
    aura_initiare_morum(&aura, &m, AURA_NUBILA);
    CREDO_F32_PROXIMUS(aura_effectus(&aura).griseum, 0.0f, 0.0f);
    aura.status.nubes = 0.9f;
    CREDO_F32_PROXIMUS(aura_effectus(&aura).griseum, 1.0f, 0.0f);

    CREDO_GRADUS("aura_initiare mores vocantis non retinet");
    aura_initiare(&aura, AURA_NUBILA);
    CREDO_NIHIL(aura.mores);
}

interior vacuum
_sectio_nexus (
    CredoContextus* c)
{
                AuraMores  mores = aura_mores_ordinarii();
                AuraMores  prius = mores;
    ConstitutioDescriptio  d;
         ConstitutioCausa  causa;
              Constitutio* tabula;
                      i32  ansa;

    CREDO_GRADUS("instituere: praestituti sunt ordinarii ipsi");
    tabula = constitutio_creare(c->piscina);
    CREDO_NECESSE(aura_constitutio_instituere(tabula, &mores, &causa));
    CREDO_AEQUALIS_I32(constitutio_census(tabula).valores, L);
    CREDO_VERUM(memcmp(&mores, &prius, magnitudo(mores)) == ZEPHYRUM);
    CREDO_AEQUALIS_I32(constitutio_ligata_scribere(tabula, VERUM), L);
    CREDO_VERUM(memcmp(&mores, &prius, magnitudo(mores)) == ZEPHYRUM);

    CREDO_GRADUS("nomen quodque locum suum tangit");
    CREDO_VERUM(_ponere(c, tabula, "aura.nix.ventus", 3.5f, &causa));
    CREDO_VERUM(_ponere(c, tabula, "aura.hiems.imber", 0.75f,
        &causa));
    CREDO_VERUM(_ponere(c, tabula, "aura.tempus.siccandi", 90.0f,
        &causa));
    CREDO_VERUM(_ponere(c, tabula, "aura.discus.spatium", 0.2f,
        &causa));
    CREDO_F32_PROXIMUS(mores.metae[AURA_NIX].ventus, 1.3f, 0.0f);
    CREDO_AEQUALIS_I32(constitutio_ligata_scribere(tabula, FALSUM),
        IV);
    prius.metae[AURA_NIX].ventus    = 3.5f;
    prius.pondera[III][AURA_IMBER]  = 0.75f;
    prius.tempus_siccandi           = 90.0f;
    prius.discus_spatium            = 0.2f;
    CREDO_VERUM(memcmp(&mores, &prius, magnitudo(mores)) == ZEPHYRUM);
    CREDO_AEQUALIS_I32(constitutio_ligata_scribere(tabula, FALSUM),
        ZEPHYRUM);

    CREDO_GRADUS("valor extra fines recusatur, mores intacti");
    CREDO_FALSUM(_ponere(c, tabula, "aura.tempus.nubium", 0.0f,
        &causa));
    CREDO_LITERAE_AEQUALES(causa.textus,
        "aura.tempus.nubium: valor 0 extra fines [1, 3600]");
    CREDO_AEQUALIS_I32(constitutio_ligata_scribere(tabula, FALSUM),
        ZEPHYRUM);
    CREDO_VERUM(memcmp(&mores, &prius, magnitudo(mores)) == ZEPHYRUM);

    CREDO_GRADUS("descriptio et gradus tabellae adsunt");
    ansa = constitutio_ansa(tabula, "aura.nebula.pluviae",
        CONSTITUTIO_FRACTUS, &causa);
    CREDO_NECESSE(constitutio_describere(tabula, ansa, &d));
    CREDO_VERUM(d.forma.habet_gradum && d.descriptio.mensura > X);
    CREDO_F32_PROXIMUS(d.praestitutum.fractus, 3.5f, 0.0f);
    constitutio_destruere(tabula);
}

/* ordo quisque tabellae numerum unum movet, nullus numerum bis: ordo
 * ad campum alienum ligatus hic apparet */
interior vacuum
_sectio_ordines (
    CredoContextus* c)
{
    ConstitutioCausa  causa;
           AuraMores  mores = aura_mores_ordinarii();
           AuraMores  prius;
                 f32  vetus[magnitudo(AuraMores) / magnitudo(f32)];
                 f32  novus[magnitudo(AuraMores) / magnitudo(f32)];
                 i32  tacti[magnitudo(AuraMores) / magnitudo(f32)];
           character* linea;
           character* finis;
           character* textus;
         Constitutio* tabula;
                 f32  valor;
                 i32  mutati;
                 i32  pravi    = ZEPHYRUM;
                 i32  ordines  = ZEPHYRUM;
                 i32  semel    = ZEPHYRUM;
                 i32  k;

    CREDO_GRADUS("ordo quisque campum unum et proprium movet");
    memset(tacti, ZEPHYRUM, magnitudo(tacti));
    tabula = constitutio_creare(c->piscina);
    CREDO_NECESSE(aura_constitutio_instituere(tabula, &mores, &causa));
    (vacuum)constitutio_ligata_scribere(tabula, VERUM);
    textus = chorda_ut_cstr(constitutio_tabulam_scribere(tabula,
        c->piscina), c->piscina);
    per (linea = textus; *linea; linea = finis + I)
    {
        finis = strchr(linea, '\n');
        CREDO_NECESSE(finis != NIHIL);
        *finis                 = '\0';
        *strstr(linea, " = ")  = '\0';
        prius                  = mores;
        valor                  = 0.5f;
        si (strncmp(linea, "aura.tempus.", XII) == ZEPHYRUM)
        {
            valor = 1234.0f;
        }
        si (!_ponere(c, tabula, linea, valor + (f32)ordines * 0.001f,
                &causa))
        {
            pravi++;
        }
        (vacuum)constitutio_ligata_scribere(tabula, FALSUM);
        memcpy(vetus, &prius, magnitudo(vetus));
        memcpy(novus, &mores, magnitudo(novus));
        mutati = ZEPHYRUM;
        per (k = ZEPHYRUM; k < (i32)(magnitudo(tacti)
            / magnitudo(tacti[ZEPHYRUM])); k++)
        {
            si (memcmp(&vetus[k], &novus[k], magnitudo(f32))
                != ZEPHYRUM)
            {
                mutati++;
                tacti[k]++;
            }
        }
        si (mutati != I)
        {
            pravi++;
        }
        ordines++;
    }
    per (k = ZEPHYRUM; k < (i32)(magnitudo(tacti)
        / magnitudo(tacti[ZEPHYRUM])); k++)
    {
        semel += tacti[k] == I ? I : ZEPHYRUM;
    }
    CREDO_AEQUALIS_I32(ordines, L);
    CREDO_AEQUALIS_I32(pravi, ZEPHYRUM);
    CREDO_AEQUALIS_I32(semel, L);
    constitutio_destruere(tabula);
}

nomen structura {
    b32 apertum;
    s32 numerus;
    f32 vis;
} Exemplum;

interior vacuum
_sectio_instituere (
    CredoContextus* c)
{
    hic_manens constans ConstitutioMos BONI[] = {
        { "m.apertum", CONSTITUTIO_VERITAS,
          offsetof(Exemplum, apertum), NIHIL, NIHIL, NIHIL, "Open" },
        { "m.numerus", CONSTITUTIO_NUMERUS,
          offsetof(Exemplum, numerus), "-5", "5", "1", "Count" },
        { "m.vis", CONSTITUTIO_FRACTUS,
          offsetof(Exemplum, vis), "0", "1", NIHIL, "Strength" }
    };
    hic_manens constans ConstitutioMos ALIENUM[] = {
        { "n.titulus", CONSTITUTIO_TEXTUS, ZEPHYRUM, NIHIL, NIHIL,
          NIHIL, "Name" }
    };
    ConstitutioCausa  causa;
            Exemplum  e;
         Constitutio* tabula;

    CREDO_GRADUS("genera tria ligantur");
    e.apertum  = VERUM;
    e.numerus  = -III;
    e.vis      = 0.25f;
    tabula     = constitutio_creare(c->piscina);
    CREDO_NECESSE(constitutio_mores_instituere(tabula, "m", I, BONI,
        III, &e, &causa));
    CREDO_CHORDA_AEQUALIS_LITERIS(constitutio_tabulam_scribere(tabula,
        c->piscina), "m.apertum = verum\nm.numerus = -3\n"
        "m.vis = 0.25\n");

    CREDO_GRADUS("genus quod mos esse non potest nominatur");
    CREDO_FALSUM(constitutio_mores_instituere(tabula, "n", I, ALIENUM,
        I, &e, &causa));
    CREDO_LITERAE_AEQUALES(causa.textus,
        "n.titulus: genus textus moris esse non potest");

    CREDO_GRADUS("ordinarius extra fines suos recusatur");
    constitutio_destruere(tabula);
    tabula  = constitutio_creare(c->piscina);
    e.vis   = 2.0f;
    CREDO_FALSUM(constitutio_mores_instituere(tabula, "m", I, BONI,
        III, &e, &causa));
    CREDO_VERUM(strstr(causa.textus, "m.vis") != NIHIL);
    constitutio_destruere(tabula);
}

interior vacuum
_sectio_procella (
    CredoContextus* c)
{
    ConstitutioPlagula  plagula;
     ConstitutioAuctor  auctor = _auctor(c->piscina);
      ConstitutioCausa  causa;
       ConstitutioGrex* grex;
             AuraMores  mores = aura_mores_ordinarii();
             AuraMores  prius = mores;
          AuraEffectus  e;
          AuraEffectus  f;
           Constitutio* tabula;
                   Xar* vitia;
                   s32  genus;

    CREDO_GRADUS("procella lecta et activata");
    tabula = constitutio_creare(c->piscina);
    CREDO_NECESSE(aura_constitutio_instituere(tabula, &mores, &causa));
    (vacuum)constitutio_ligata_scribere(tabula, VERUM);
    plagula.via     = VIA_PROCELLAE;
    plagula.textus  = filum_legere_totum(VIA_PROCELLAE, c->piscina);
    CREDO_NECESSE(constitutio_plagulas_instituere(tabula, &plagula, I,
        c->piscina, &vitia, NIHIL));
    grex = constitutio_gregem_incipere(tabula, CONSTITUTIO_MANUS,
        &auctor, c->piscina);
    constitutio_grex_activare(grex, "procella");
    CREDO_NECESSE(constitutio_gregem_committere(grex, &causa));
    CREDO_AEQUALIS_I32(constitutio_ligata_scribere(tabula, FALSUM),
        VII);

    CREDO_GRADUS("sine pluvia nihil mutatur, imber et nix graviores");
    per (genus = ZEPHYRUM; genus < AURA_GENERA; genus++)
    {
        e = _agere(&prius, genus, genus, I);
        f = _agere(&mores, genus, genus, I);
        si (genus == AURA_SERENA || genus == AURA_NUBILA)
        {
            CREDO_VERUM(memcmp(&e, &f, magnitudo(e)) == ZEPHYRUM);
            perge;
        }
        CREDO_VERUM(f.sol < e.sol && f.nebula > e.nebula);
    }
    constitutio_destruere(tabula);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "mores", _sectio_mores, NIHIL, NIHIL, NIHIL, NIHIL },
    { "nexus", _sectio_nexus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "ordines", _sectio_ordines, NIHIL, NIHIL, NIHIL, NIHIL },
    { "instituere", _sectio_instituere, NIHIL, NIHIL, NIHIL, NIHIL },
    { "procella", _sectio_procella, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("aura_constitutio", SECTIONES);
}
