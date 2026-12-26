/* probatio_constitutio.c - tabula communis in memoria sola:
 * declarationes, strata, greges, additamenta, nuntii, relationes,
 * ligamina, tabulae duae */
#include "latina.h"
#include "piscina.h"
#include "constitutio.h"
#include "credo.h"
#include <stdio.h>
#include <string.h>

hic_manens constans ConstitutioDeclaratio VALORES_AURAE[] = {
    { "aura.vis", CONSTITUTIO_FRACTUS, "0.35", "0", "1", "0.05",
      NIHIL, "Wind strength", "ventus.vis", I, FALSUM },
    { "aura.nubes", CONSTITUTIO_VERITAS, "verum", NIHIL, NIHIL, NIHIL,
      NIHIL, "Clouds on or off", NIHIL, I, FALSUM },
    { "aura.gradus", CONSTITUTIO_NUMERUS, "-2", "-10", "10", "1",
      NIHIL, "Temperature offset", NIHIL, I, FALSUM },
    { "aura.altitudo", CONSTITUTIO_FIXUS, "1.5", "0", "100", NIHIL,
      NIHIL, "Cloud base", NIHIL, I, FALSUM },
    { "aura.titulus", CONSTITUTIO_TEXTUS, "Mane", NIHIL, "20", NIHIL,
      NIHIL, "Name of the day", NIHIL, I, FALSUM },
    { "aura.genus", CONSTITUTIO_ELECTIO, "lenis", NIHIL, NIHIL, NIHIL,
      "lenis fortis turbo", "Kind of wind", NIHIL, I, FALSUM },
    { "aura.dies", CONSTITUTIO_NUMERUS, "0", "0", NIHIL, NIHIL,
      NIHIL, "Days played", NIHIL, I, VERUM }
};

hic_manens constans ConstitutioDeclaratio CAMPI_TURRIS[] = {
    { "altitudo", CONSTITUTIO_FIXUS, "8", "1", "40", "0.5", NIHIL,
      "Height", "proceritas", I, FALSUM },
    { "color", CONSTITUTIO_ELECTIO, "canus", NIHIL, NIHIL, NIHIL,
      "canus ruber", "Colour", NIHIL, I, FALSUM },
    { "patens", CONSTITUTIO_VERITAS, "falsum", NIHIL, NIHIL, NIHIL,
      NIHIL, "Door open", NIHIL, I, VERUM },
    { "vicina", CONSTITUTIO_REFERENTIA, NIHIL, NIHIL, NIHIL, NIHIL,
      "castella.turris", "Next tower", NIHIL, I, FALSUM }
};

hic_manens constans ConstitutioGenusRecordi TURRIS = {
    "castella.turris", "A tower", "castella.arx", CAMPI_TURRIS, IV,
    FALSUM
};

interior chorda
_c (
    constans character* s)
{
    chorda c;

    c.datum    = (i8*)(memoriae_index)s;
    c.mensura  = (i32)strlen(s);
    redde c;
}

interior ConstitutioValor
_f (
    f32 v)
{
    redde constitutio_valor_fractus(v);
}

interior Constitutio*
_tabula (
    Piscina* piscina)
{
    Constitutio* t;
            b32  sanum;

    t = constitutio_creare(piscina);
    sanum = t && constitutio_modulum_instituere(t, "aura", I, NIHIL)
        && constitutio_modulum_instituere(t, "castella", I, NIHIL)
        && constitutio_valores_declarare(t, "aura", VALORES_AURAE,
            (i32)(magnitudo(VALORES_AURAE)
                / magnitudo(VALORES_AURAE[ZEPHYRUM])), NIHIL)
        && constitutio_genus_declarare(t, "castella", &TURRIS, NIHIL);
    redde sanum ? t : NIHIL;
}

interior vacuum
_parare (
    CredoContextus* c)
{
    c->datum = _tabula(c->piscina);
}

interior vacuum
_purgare (
    CredoContextus* c)
{
    constitutio_destruere((Constitutio*)c->datum);
}

interior ConstitutioAuctor
_auctor (
    vacuum)
{
    ConstitutioAuctor a;

    a.auctor        = _c("Fran");
    a.additamentum  = _c("");
    a.tempus        = 1000;
    redde a;
}

interior ConstitutioGrex*
_grex (
    CredoContextus* c,
       Constitutio* t,
               i32  stratum)
{
    ConstitutioAuctor a;

    a = _auctor();
    redde constitutio_gregem_incipere(t, stratum, &a, c->piscina);
}

interior b32
_edere (
           Constitutio* t,
    constans character* titulus,
    constans character* valor,
      ConstitutioCausa* causa)
{
    ConstitutioAuctor a;

    a = _auctor();
    redde constitutio_ponere(t, CONSTITUTIO_MANUS, &a, titulus,
        constitutio_valor_crudus(_c(valor)), causa);
}

interior b32
_electio_additamenti (
        CredoContextus* c,
           Constitutio* t,
    constans character* titulus,
                   b32  activum,
      ConstitutioCausa* causa)
{
    ConstitutioGrex* g;

    g = _grex(c, t, CONSTITUTIO_MANUS);
    si (activum)
    {
        constitutio_grex_activare(g, titulus);
    }
    alioquin
    {
        constitutio_grex_deactivare(g, titulus);
    }
    redde constitutio_gregem_committere(g, causa);
}

interior b32
_additamentum (
           Constitutio* t,
    constans character* titulus,
    constans character* postulat,
                   i32  versio_postulata)
{
    ConstitutioAdditamentum a;
      ConstitutioPostulatum p;

    memset(&a, ZEPHYRUM, magnitudo(a));
    a.titulus       = titulus;
    a.versio        = I;
    p.titulus       = postulat;
    p.versio        = versio_postulata;
    a.postulata     = &p;
    a.postulatorum  = postulat ? I : ZEPHYRUM;
    redde constitutio_additamentum_instituere(t, &a, NIHIL);
}

interior b32
_strato (
           Constitutio* t,
    constans character* additamentum,
    constans character* titulus,
    constans character* valor)
{
    redde constitutio_strato_valorem_ponere(t,
        constitutio_stratum_additamenti(t, additamentum, NIHIL),
        titulus, constitutio_valor_crudus(_c(valor)), NIHIL);
}

/* status totus: tabula, digesta, census. Aequalis = nihil mutatum */
interior chorda
_imago_status (
    CredoContextus* c,
       Constitutio* t)
{
    ConstitutioCensus  census;
             Sigillum  s;
               chorda  tabula;
               chorda  l;
            character* p;
                  i32  i;

    tabula  = constitutio_tabulam_scribere(t, c->piscina);
    census  = constitutio_census(t);
    s       = constitutio_sigillum_strati(t, CONSTITUTIO_MANUS);
    p       = (character*)piscina_allocare(c->piscina,
        tabula.mensura + CCLVI);
    memcpy(p, tabula.datum, (size_t)tabula.mensura);
    l.datum    = (i8*)p;
    l.mensura  = tabula.mensura + (i32)sprintf(p + tabula.mensura,
        "%u %u %u %u|", census.valores, census.recorda, census.nexus,
        constitutio_revisio(t));
    per (i = ZEPHYRUM; i < XXXII; i++)
    {
        p[l.mensura + i] = (character)s.octeti[i];
    }
    l.mensura += XXXII;
    redde l;
}

interior vacuum
_sectio_lectio (
    CredoContextus* c)
{
         Constitutio* t;
    ConstitutioCausa  causa;
                 i32  ansa;

    t = (Constitutio*)c->datum;
    CREDO_NECESSE_NON_NIHIL(t);

    CREDO_GRADUS("praestituta per ansas typatas");
    ansa = constitutio_ansa(t, "aura.vis", CONSTITUTIO_FRACTUS, NIHIL);
    CREDO_INAEQUALITAS_I32(ansa, ZEPHYRUM);
    CREDO_F32_PROXIMUS(constitutio_fractus(t, ansa), 0.35f, 0.0001f);
    CREDO_VERUM(constitutio_veritas(t, constitutio_ansa(t,
        "aura.nubes", CONSTITUTIO_VERITAS, NIHIL)));
    CREDO_AEQUALIS_S32(constitutio_numerus(t, constitutio_ansa(t,
        "aura.gradus", CONSTITUTIO_NUMERUS, NIHIL)), -2);
    CREDO_AEQUALIS_S32(constitutio_fixus(t, constitutio_ansa(t,
        "aura.altitudo", CONSTITUTIO_FIXUS, NIHIL)), 98304);
    CREDO_CHORDA_AEQUALIS_LITERIS(constitutio_textus(t,
        constitutio_ansa(t, "aura.titulus", CONSTITUTIO_TEXTUS,
        NIHIL)), "Mane");
    CREDO_AEQUALIS_S32(constitutio_electio(t, constitutio_ansa(t,
        "aura.genus", CONSTITUTIO_ELECTIO, NIHIL)), ZEPHYRUM);

    CREDO_GRADUS("nomen vetus eandem ansam dat");
    CREDO_AEQUALIS_I32(constitutio_ansa(t, "ventus.vis",
        CONSTITUTIO_NULLUM, NIHIL), ansa);

    CREDO_GRADUS("nomen ignotum et genus falsum recusantur");
    CREDO_AEQUALIS_I32(constitutio_ansa(t, "aura.vsi",
        CONSTITUTIO_FRACTUS, &causa), ZEPHYRUM);
    CREDO_LITERAE_AEQUALES(causa.textus,
        "valor non declaratus: 'aura.vsi'");
    CREDO_AEQUALIS_I32(constitutio_ansa(t, "aura.vis",
        CONSTITUTIO_NUMERUS, &causa), ZEPHYRUM);

    CREDO_GRADUS("ansa nulla aut fera valorem neutrum dat");
    CREDO_AEQUALIS_S32(constitutio_numerus(t, ZEPHYRUM), ZEPHYRUM);
    CREDO_AEQUALIS_S32(constitutio_numerus(t, 0xFFFFFFFFu), ZEPHYRUM);
    CREDO_CHORDA_VACUA(constitutio_textus(t, 999999u));
}

interior vacuum
_sectio_declarationes (
    CredoContextus* c)
{
    ConstitutioDeclaratio  d[II];
              Constitutio* t;
         ConstitutioCausa  causa;
                   chorda  ante;

    t = (Constitutio*)c->datum;
    CREDO_NECESSE_NON_NIHIL(t);
    ante                 = _imago_status(c, t);
    d[ZEPHYRUM]          = VALORES_AURAE[ZEPHYRUM];
    d[ZEPHYRUM].titulus  = "aura.nova";
    d[ZEPHYRUM].veteres  = NIHIL;
    d[I]                 = d[ZEPHYRUM];

    CREDO_GRADUS("nomen bis in tabula eadem");
    CREDO_FALSUM(constitutio_valores_declarare(t, "aura", d, II,
        &causa));
    CREDO_LITERAE_AEQUALES(causa.textus,
        "nomen iam declaratum: aura.nova");
    CREDO_GRADUS("nomen iam in tabula, etiam vetus");
    d[I].titulus = "aura.vis";
    CREDO_FALSUM(constitutio_valores_declarare(t, "aura", d, II,
        &causa));
    d[I].titulus = "aura.alia";
    d[I].veteres = "ventus.vis";
    CREDO_FALSUM(constitutio_valores_declarare(t, "aura", d, II,
        &causa));
    CREDO_GRADUS("nomen alieni possessoris");
    d[I].veteres = NIHIL;
    d[I].titulus = "castella.vis";
    CREDO_FALSUM(constitutio_valores_declarare(t, "aura", d, II,
        &causa));
    CREDO_GRADUS("praestitutum extra fines suos");
    d[I].titulus       = "aura.alia";
    d[I].praestitutum  = "7";
    CREDO_FALSUM(constitutio_valores_declarare(t, "aura", d, II,
        &causa));
    CREDO_GRADUS("fines inversi, gradus nullus, electio vacua");
    d[I].praestitutum  = "0.5";
    d[I].minimum       = "2";
    CREDO_FALSUM(constitutio_valores_declarare(t, "aura", d, II,
        &causa));
    d[I].minimum  = "0";
    d[I].gradus   = "0";
    CREDO_FALSUM(constitutio_valores_declarare(t, "aura", d, II,
        &causa));
    d[I].gradus   = NIHIL;
    d[I].minimum  = NIHIL;
    d[I].maximum  = NIHIL;
    d[I].genus    = CONSTITUTIO_ELECTIO;
    CREDO_FALSUM(constitutio_valores_declarare(t, "aura", d, II,
        &causa));
    CREDO_GRADUS("possessor ignotus, genus bis");
    CREDO_FALSUM(constitutio_valores_declarare(t, "nemo", d, I,
        &causa));
    CREDO_FALSUM(constitutio_genus_declarare(t, "castella", &TURRIS,
        &causa));
    CREDO_FALSUM(constitutio_modulum_instituere(t, "aura", I, &causa));
    CREDO_FALSUM(constitutio_modulum_instituere(t, "Au ra", I,
        &causa));

    CREDO_GRADUS("recusationes nihil mutaverunt");
    CREDO_CHORDA_AEQUALIS(_imago_status(c, t), ante);
    CREDO_VERUM(constitutio_valores_declarare(t, "aura", d, I,
        &causa));
}

interior vacuum
_sectio_editiones (
    CredoContextus* c)
{
         Constitutio* t;
     ConstitutioGrex* g;
    ConstitutioCausa  causa;
              chorda  ante;
                 i32  ansa;

    t = (Constitutio*)c->datum;
    CREDO_NECESSE_NON_NIHIL(t);
    ansa = constitutio_ansa(t, "aura.vis", CONSTITUTIO_FRACTUS, NIHIL);

    CREDO_GRADUS("editio valet et tollitur");
    CREDO_VERUM(_edere(t, "aura.vis", "0.6", &causa));
    CREDO_F32_PROXIMUS(constitutio_fractus(t, ansa), 0.6f, 0.0001f);
    g = _grex(c, t, CONSTITUTIO_MANUS);
    constitutio_grex_tollere(g, "aura.vis");
    CREDO_VERUM(constitutio_gregem_committere(g, &causa));
    CREDO_F32_PROXIMUS(constitutio_fractus(t, ansa), 0.35f, 0.0001f);
    CREDO_FALSUM(constitutio_gregem_committere(g, &causa));

    CREDO_GRADUS("recusationes: causa legibilis, nihil mutatum");
    ante = _imago_status(c, t);
    CREDO_FALSUM(_edere(t, "aura.vis", "1.5", &causa));
    CREDO_VERUM(strstr(causa.textus, "aura.vis") != NIHIL);
    CREDO_FALSUM(_edere(t, "aura.vis", "nan", &causa));
    CREDO_FALSUM(_edere(t, "aura.vis", "inf", &causa));
    CREDO_FALSUM(_edere(t, "aura.gradus", "1.5", &causa));
    CREDO_FALSUM(_edere(t, "aura.gradus", "99999999999", &causa));
    CREDO_FALSUM(_edere(t, "aura.genus", "mollis", &causa));
    CREDO_FALSUM(_edere(t, "aura.nubes", "forsan", &causa));
    CREDO_FALSUM(_edere(t, "aura.titulus",
        "multo longior quam licet hic", &causa));
    CREDO_FALSUM(_edere(t, "aura.ignota", "1", &causa));
    g = _grex(c, t, CONSTITUTIO_MANUS);
    constitutio_grex_ponere(g, "aura.vis",
        constitutio_valor_numerus(I));
    CREDO_FALSUM(constitutio_gregem_committere(g, &causa));
    g = _grex(c, t, CONSTITUTIO_MANUS);
    CREDO_FALSUM(constitutio_gregem_committere(g, &causa));
    constitutio_grex_tollere(g, "aura.vis");
    CREDO_FALSUM(constitutio_gregem_committere(g, &causa));
    CREDO_CHORDA_AEQUALIS(_imago_status(c, t), ante);

    CREDO_GRADUS("grex: totus aut nihil");
    g = _grex(c, t, CONSTITUTIO_MANUS);
    constitutio_grex_ponere(g, "aura.vis", _f(0.9f));
    constitutio_grex_recordum_addere(g, "castella.turris", _c("t1"));
    constitutio_grex_campum_ponere(g, _c("t1"), "altitudo",
        constitutio_valor_crudus(_c("12")));
    constitutio_grex_ponere(g, "aura.genus",
        constitutio_valor_crudus(_c("nullus")));
    CREDO_FALSUM(constitutio_gregem_committere(g, &causa));
    CREDO_VERUM(strncmp(causa.textus, "operatio 4", X) == ZEPHYRUM);
    CREDO_CHORDA_AEQUALIS(_imago_status(c, t), ante);
    CREDO_AEQUALIS_I32(constitutio_recordum(t, _c("t1")), ZEPHYRUM);
    CREDO_VERUM(constitutio_probare(t, &causa));

    CREDO_GRADUS("fasciculus apertus greges recusat");
    constitutio_fasciculum_incipere(t);
    CREDO_FALSUM(_edere(t, "aura.vis", "0.6", &causa));
    constitutio_fasciculum_finire(t);
}

interior vacuum
_sectio_recorda (
    CredoContextus* c)
{
         Constitutio* t;
     ConstitutioGrex* g;
    ConstitutioCausa  causa;
              chorda  id;
              chorda  ante;
                 i32  gen;
                 i32  genus;
                 i32  altitudo;
                 i32  color;
                 i32  r;

    t = (Constitutio*)c->datum;
    CREDO_NECESSE_NON_NIHIL(t);
    gen    = constitutio_stratum_generatoris(t, "castella", &causa);
    genus  = constitutio_genus(t, "castella.turris", &causa);
    altitudo  = constitutio_campus(t, genus, "proceritas",
        CONSTITUTIO_FIXUS, &causa);
    color     = constitutio_campus(t, genus, "color",
        CONSTITUTIO_ELECTIO, &causa);
    CREDO_NECESSE(gen && genus && altitudo && color);

    CREDO_GRADUS("recordum genitum: id ex generatore, regula, numero");
    id = constitutio_id_genitum("castella", "porta", III, c->piscina);
    CREDO_CHORDA_AEQUALIS_LITERIS(id, "castella:porta:3");
    r = constitutio_strato_recordum_addere(t, gen, "castella.turris",
        id, &causa);
    CREDO_INAEQUALITAS_I32(r, ZEPHYRUM);
    CREDO_VERUM(constitutio_recordum_vivit(t, r));
    CREDO_VERUM(constitutio_strato_campum_ponere(t, gen,
        "castella.turris", id, "altitudo",
        constitutio_valor_fixus(20 * 65536), &causa));
    CREDO_AEQUALIS_I32(constitutio_strato_recordum_addere(t, gen,
        "castella.turris", _c("libera"), &causa), ZEPHYRUM);

    CREDO_GRADUS("fusio per campos: homo colorem, generator altum");
    g = _grex(c, t, CONSTITUTIO_MANUS);
    constitutio_grex_campum_ponere(g, id, "color",
        constitutio_valor_crudus(_c("ruber")));
    CREDO_VERUM(constitutio_gregem_committere(g, &causa));
    CREDO_VERUM(constitutio_strato_campum_ponere(t, gen,
        "castella.turris", id, "altitudo",
        constitutio_valor_fixus(25 * 65536), &causa));
    CREDO_AEQUALIS_S32(constitutio_fixus(t, constitutio_campi_ansa(t,
        r, altitudo)), 25 * 65536);
    CREDO_AEQUALIS_S32(constitutio_electio(t,
        constitutio_campi_ansa(t, r, color)), I);

    CREDO_GRADUS("remotio, restitutio");
    g = _grex(c, t, CONSTITUTIO_MANUS);
    constitutio_grex_recordum_removere(g, id);
    CREDO_VERUM(constitutio_gregem_committere(g, &causa));
    CREDO_FALSUM(constitutio_recordum_vivit(t, r));
    CREDO_AEQUALIS_I32(xar_numerus(constitutio_recorda(t, genus,
        c->piscina)), ZEPHYRUM);
    ante  = _imago_status(c, t);
    g     = _grex(c, t, CONSTITUTIO_MANUS);
    constitutio_grex_campum_ponere(g, id, "color",
        constitutio_valor_crudus(_c("canus")));
    CREDO_FALSUM(constitutio_gregem_committere(g, &causa));
    g = _grex(c, t, CONSTITUTIO_MANUS);
    constitutio_grex_recordum_addere(g, "castella.turris", id);
    CREDO_FALSUM(constitutio_gregem_committere(g, &causa));
    CREDO_CHORDA_AEQUALIS(_imago_status(c, t), ante);
    g = _grex(c, t, CONSTITUTIO_MANUS);
    constitutio_grex_recordum_restituere(g, id);
    CREDO_VERUM(constitutio_gregem_committere(g, &causa));
    CREDO_VERUM(constitutio_recordum_vivit(t, r));

    CREDO_GRADUS("pars mundi abit: editio hominis orba manet, redit");
    constitutio_strati_recordum_oblivisci(t, gen, id);
    CREDO_FALSUM(constitutio_recordum_vivit(t, r));
    CREDO_AEQUALIS_I32(xar_numerus(constitutio_recorda_orba(t,
        c->piscina)), I);
    CREDO_AEQUALIS_I32(constitutio_strato_recordum_addere(t, gen,
        "castella.turris", id, &causa), r);
    CREDO_AEQUALIS_S32(constitutio_electio(t,
        constitutio_campi_ansa(t, r, color)), I);
    CREDO_AEQUALIS_I32(xar_numerus(constitutio_recorda_orba(t,
        c->piscina)), ZEPHYRUM);

    CREDO_GRADUS("recordum manu factum; id numquam iterum");
    g = _grex(c, t, CONSTITUTIO_MANUS);
    constitutio_grex_recordum_addere(g, "castella.arx", _c("t1"));
    constitutio_grex_campum_ponere(g, _c("t1"), "vicina",
        constitutio_valor_crudus(id));
    CREDO_VERUM(constitutio_gregem_committere(g, &causa));
    g = _grex(c, t, CONSTITUTIO_MANUS);
    constitutio_grex_recordum_removere(g, _c("t1"));
    CREDO_VERUM(constitutio_gregem_committere(g, &causa));
    g = _grex(c, t, CONSTITUTIO_MANUS);
    constitutio_grex_recordum_addere(g, "castella.turris", _c("t1"));
    CREDO_FALSUM(constitutio_gregem_committere(g, &causa));
    CREDO_LITERAE_AEQUALES(causa.textus, "id iam adhibitum: 't1'");
    CREDO_VERUM(constitutio_probare(t, &causa));
}

interior vacuum
_sectio_additamenta (
    CredoContextus* c)
{
    ConstitutioStatusAdditamenti* s;
                     Constitutio* t;
                 ConstitutioGrex* g;
                ConstitutioCausa  causa;
                          chorda  relatio;
                          chorda  ante;
                             Xar* l;
                             i32  vis;

    t = (Constitutio*)c->datum;
    CREDO_NECESSE_NON_NIHIL(t);
    vis = constitutio_ansa(t, "aura.vis", CONSTITUTIO_FRACTUS, NIHIL);
    CREDO_NECESSE(_additamentum(t, "zephyrus", NIHIL, ZEPHYRUM));
    CREDO_NECESSE(_additamentum(t, "boreas", NIHIL, ZEPHYRUM));
    CREDO_VERUM(_strato(t, "zephyrus", "aura.vis", "0.1"));
    CREDO_VERUM(_strato(t, "boreas", "aura.vis", "0.9"));
    CREDO_VERUM(_strato(t, "boreas", "aura.titulus", "Hiems"));

    CREDO_GRADUS("institutum nondum activum");
    CREDO_F32_PROXIMUS(constitutio_fractus(t, vis), 0.35f, 0.0001f);
    CREDO_VERUM(_electio_additamenti(c, t, "zephyrus", VERUM, &causa));
    CREDO_F32_PROXIMUS(constitutio_fractus(t, vis), 0.1f, 0.0001f);

    CREDO_GRADUS("sine ordine iusso: alphabetice, ultimus vincit");
    CREDO_VERUM(_electio_additamenti(c, t, "boreas", VERUM, &causa));
    CREDO_F32_PROXIMUS(constitutio_fractus(t, vis), 0.1f, 0.0001f);
    g = _grex(c, t, CONSTITUTIO_MANUS);
    constitutio_grex_ordinare(g, "zephyrus boreas");
    CREDO_VERUM(constitutio_gregem_committere(g, &causa));
    CREDO_F32_PROXIMUS(constitutio_fractus(t, vis), 0.9f, 0.0001f);

    CREDO_GRADUS("conflictus nominatur, explicatio strata narrat");
    l = constitutio_conflictus(t, c->piscina);
    CREDO_NECESSE(xar_numerus(l) == I);
    CREDO_CHORDA_AEQUALIS_LITERIS(((ConstitutioConflictus*)
        xar_obtinere(l, ZEPHYRUM))->victor, "boreas");
    CREDO_CHORDA_AEQUALIS_LITERIS(((ConstitutioConflictus*)
        xar_obtinere(l, ZEPHYRUM))->victus, "zephyrus");
    CREDO_VERUM(_edere(t, "aura.vis", "0.5", &causa));
    relatio = constitutio_explicationem_scribere(t, vis, c->piscina);
    CREDO_CHORDA_AEQUALIS_LITERIS(relatio,
        "aura.vis\n"
        "  fundamentum aura = 0.35\n"
        "  additamentum zephyrus = 0.1\n"
        "  additamentum boreas = 0.9\n"
        "* manus = 0.5\n");

    CREDO_GRADUS("remotum: quod infra erat apparet");
    CREDO_VERUM(constitutio_additamentum_removere(t, "boreas",
        &causa));
    CREDO_CHORDA_AEQUALIS_LITERIS(constitutio_textus(t,
        constitutio_ansa(t, "aura.titulus", CONSTITUTIO_TEXTUS,
        NIHIL)), "Mane");
    l = constitutio_ordo_additamentorum(t, c->piscina);
    CREDO_NECESSE(xar_numerus(l) == II);
    s = (ConstitutioStatusAdditamenti*)xar_obtinere(l, I);
    CREDO_CHORDA_AEQUALIS_LITERIS(s->titulus, "boreas");
    CREDO_VERUM(s->volitum && !s->adest && !s->activum);

    CREDO_GRADUS("reversum: electio hominis adhuc valet");
    CREDO_VERUM(_additamentum(t, "boreas", NIHIL, ZEPHYRUM));
    CREDO_VERUM(_strato(t, "boreas", "aura.titulus", "Hiems"));
    CREDO_CHORDA_AEQUALIS_LITERIS(constitutio_textus(t,
        constitutio_ansa(t, "aura.titulus", CONSTITUTIO_TEXTUS,
        NIHIL)), "Hiems");

    CREDO_GRADUS("postulata: absentia, versio, dependentes, circulus");
    CREDO_VERUM(_additamentum(t, "nix", "boreas", I));
    CREDO_VERUM(_additamentum(t, "grando", "nix", II));
    CREDO_VERUM(_additamentum(t, "ouroboros", "ouroboros", I));
    ante = _imago_status(c, t);
    CREDO_FALSUM(_electio_additamenti(c, t, "grando", VERUM, &causa));
    CREDO_VERUM(strstr(causa.textus, "versionis") != NIHIL);
    CREDO_FALSUM(_electio_additamenti(c, t, "ouroboros", VERUM,
        &causa));
    CREDO_FALSUM(_electio_additamenti(c, t, "nemo", VERUM, &causa));
    CREDO_FALSUM(_electio_additamenti(c, t, "aura", FALSUM, &causa));
    CREDO_CHORDA_AEQUALIS(_imago_status(c, t), ante);
    CREDO_VERUM(_electio_additamenti(c, t, "nix", VERUM, &causa));
    CREDO_FALSUM(_electio_additamenti(c, t, "boreas", FALSUM,
        &causa));
    CREDO_LITERAE_AEQUALES(causa.textus,
        "nix postulat boreas: illud prius");
    g = _grex(c, t, CONSTITUTIO_MANUS);
    constitutio_grex_ordinare(g, "nix boreas");
    CREDO_FALSUM(constitutio_gregem_committere(g, &causa));

    CREDO_GRADUS("vitiatum: non activum, causa servata");
    (vacuum)constitutio_recusare(&causa, "malum", _c(""), _c(""),
        _c(""));
    constitutio_additamentum_vitiare(t, "boreas", &causa);
    CREDO_CHORDA_AEQUALIS_LITERIS(constitutio_textus(t,
        constitutio_ansa(t, "aura.titulus", CONSTITUTIO_TEXTUS,
        NIHIL)), "Mane");
    CREDO_VERUM(constitutio_probare(t, &causa));
}

interior vacuum
_sectio_ordo_institutionis (
    CredoContextus* c)
{
    hic_manens constans character* constans TITULI[] = {
        "a", "b", "d", "e"
    };
    Constitutio* t;
         chorda  prima;
         chorda  relatio;
            i32  vicis;
            i32  i;
            i32  k;

    CREDO_GRADUS("tabula eadem quocumque ordine additamenta veniunt");
    prima = _c("");
    per (vicis = ZEPHYRUM; vicis < IV; vicis++)
    {
        t = _tabula(c->piscina);
        CREDO_NECESSE_NON_NIHIL(t);
        per (i = ZEPHYRUM; i < IV; i++)
        {
            k = (i * III + vicis) % IV;
            CREDO_VERUM(_additamentum(t, TITULI[k], NIHIL, ZEPHYRUM));
            CREDO_VERUM(_strato(t, TITULI[k], "aura.titulus",
                TITULI[k]));
            CREDO_VERUM(_electio_additamenti(c, t, TITULI[k], VERUM,
                NIHIL));
        }
        relatio = constitutio_explicationem_scribere(t,
            constitutio_ansa(t, "aura.titulus", CONSTITUTIO_NULLUM,
            NIHIL), c->piscina);
        si (vicis == ZEPHYRUM)
        {
            prima = relatio;
        }
        CREDO_CHORDA_AEQUALIS(relatio, prima);
        constitutio_destruere(t);
    }
    CREDO_CHORDA_CONTINET(prima, _c("* additamentum e = e"));
}

interior vacuum
_sectio_nuntii (
    CredoContextus* c)
{
     ConstitutioCensus  ante;
     ConstitutioCensus  post;
           Constitutio* t;
       ConstitutioGrex* g;
      ConstitutioCausa  causa;
    ConstitutioMutatio  m;
                   i32  n;

    t = (Constitutio*)c->datum;
    CREDO_NECESSE_NON_NIHIL(t);
    dum (constitutio_mutatio_proxima(t, &m))
    {
        ;
    }

    CREDO_GRADUS("mutatio semel nuntiatur, idem valor numquam");
    CREDO_VERUM(_edere(t, "aura.vis", "0.6", &causa));
    CREDO_VERUM(_edere(t, "aura.vis", "0.7", &causa));
    CREDO_VERUM(constitutio_mutatio_proxima(t, &m));
    CREDO_AEQUALIS_I32(m.ansa, constitutio_ansa(t, "aura.vis",
        CONSTITUTIO_NULLUM, NIHIL));
    CREDO_AEQUALIS_I32((i32)m.genus, (i32)CONSTITUTIO_VALOR_MUTATUS);
    CREDO_FALSUM(constitutio_mutatio_proxima(t, &m));
    CREDO_VERUM(_edere(t, "aura.vis", "0.7", &causa));
    CREDO_FALSUM(constitutio_mutatio_proxima(t, &m));

    CREDO_GRADUS("recordum natum et campus");
    g = _grex(c, t, CONSTITUTIO_MANUS);
    constitutio_grex_recordum_addere(g, "castella.turris", _c("t1"));
    constitutio_grex_campum_ponere(g, _c("t1"), "altitudo",
        constitutio_valor_crudus(_c("9")));
    CREDO_VERUM(constitutio_gregem_committere(g, &causa));
    n = ZEPHYRUM;
    dum (constitutio_mutatio_proxima(t, &m))
    {
        CREDO_AEQUALIS_I32(m.recordum, constitutio_recordum(t,
            _c("t1")));
        n += m.genus == CONSTITUTIO_RECORDUM_NATUM ? X : I;
    }
    CREDO_AEQUALIS_I32(n, XI);

    CREDO_GRADUS("additamentum serum cellas suas solas solvit");
    CREDO_VERUM(_additamentum(t, "boreas", NIHIL, ZEPHYRUM));
    CREDO_VERUM(_strato(t, "boreas", "aura.titulus", "Hiems"));
    CREDO_VERUM(_strato(t, "boreas", "aura.gradus", "3"));
    ante = constitutio_census(t);
    CREDO_VERUM(_electio_additamenti(c, t, "boreas", VERUM, &causa));
    post = constitutio_census(t);
    CREDO_AEQUALIS_I32(post.solutiones - ante.solutiones, II);
    CREDO_VERUM(constitutio_additamentum_removere(t, "boreas",
        &causa));
    CREDO_AEQUALIS_I32(constitutio_census(t).solutiones
        - post.solutiones, II);
}

interior vacuum
_sectio_praevisio (
    CredoContextus* c)
{
    ConstitutioDifferentia* d;
               Constitutio* t;
           ConstitutioGrex* g;
          ConstitutioCausa  causa;
                    chorda  ante;
                       Xar* l;

    t = (Constitutio*)c->datum;
    CREDO_NECESSE_NON_NIHIL(t);
    CREDO_VERUM(_additamentum(t, "boreas", NIHIL, ZEPHYRUM));
    CREDO_VERUM(_strato(t, "boreas", "aura.titulus", "Hiems"));
    ante = _imago_status(c, t);

    CREDO_GRADUS("praevisio activationis et recordi novi");
    g = _grex(c, t, CONSTITUTIO_MANUS);
    constitutio_grex_activare(g, "boreas");
    constitutio_grex_ponere(g, "aura.vis", _f(0.35f));
    constitutio_grex_recordum_addere(g, "castella.turris", _c("t1"));
    l = constitutio_gregem_praevidere(g, c->piscina, &causa);
    CREDO_NECESSE_NON_NIHIL(l);
    CREDO_NECESSE(xar_numerus(l) == II);
    d = (ConstitutioDifferentia*)xar_obtinere(l, ZEPHYRUM);
    CREDO_CHORDA_AEQUALIS_LITERIS(d->locus, "aura.titulus");
    CREDO_CHORDA_AEQUALIS_LITERIS(d->ante.textus, "Mane");
    CREDO_CHORDA_AEQUALIS_LITERIS(d->post.textus, "Hiems");
    d = (ConstitutioDifferentia*)xar_obtinere(l, I);
    CREDO_CHORDA_AEQUALIS_LITERIS(d->locus, "castella.turris/t1");
    CREDO_CHORDA_AEQUALIS(_imago_status(c, t), ante);

    CREDO_GRADUS("grex praevisus deinde committi potest");
    CREDO_VERUM(constitutio_gregem_committere(g, &causa));
    CREDO_VERUM(constitutio_recordum_vivit(t, constitutio_recordum(t,
        _c("t1"))));
}

interior vacuum
_sectio_progressus (
    CredoContextus* c)
{
          Constitutio* t;
      ConstitutioGrex* g;
    ConstitutioAuctor  a;
     ConstitutioCausa  causa;
                  i32  dies;

    t = (Constitutio*)c->datum;
    CREDO_NECESSE_NON_NIHIL(t);
    a     = _auctor();
    dies  = constitutio_ansa(t, "aura.dies", CONSTITUTIO_NUMERUS,
        NIHIL);

    CREDO_GRADUS("progressus supra manum, sed ubi licet solum");
    CREDO_VERUM(constitutio_ponere(t, CONSTITUTIO_PROGRESSUS, &a,
        "aura.dies", constitutio_valor_numerus(V), &causa));
    CREDO_VERUM(_edere(t, "aura.dies", "2", &causa));
    CREDO_AEQUALIS_S32(constitutio_numerus(t, dies), V);
    CREDO_FALSUM(constitutio_ponere(t, CONSTITUTIO_PROGRESSUS, &a,
        "aura.vis", _f(0.5f), &causa));
    CREDO_LITERAE_AEQUALES(causa.textus,
        "aura.vis progressu mutari non licet");
    g = _grex(c, t, CONSTITUTIO_PROGRESSUS);
    constitutio_grex_recordum_addere(g, "castella.turris",
        _c("progressus:1"));
    CREDO_FALSUM(constitutio_gregem_committere(g, &causa));
}

interior vacuum
_sectio_declinatio (
    CredoContextus* c)
{
    ConstitutioDeclinatio* d;
              Constitutio* t;
         ConstitutioCausa  causa;
                      Xar* l;

    t = (Constitutio*)c->datum;
    CREDO_NECESSE_NON_NIHIL(t);

    CREDO_GRADUS("sub editione valor mutatus monetur");
    CREDO_VERUM(_edere(t, "aura.gradus", "4", &causa));
    CREDO_AEQUALIS_I32(xar_numerus(constitutio_declinationes(t,
        CONSTITUTIO_MANUS, c->piscina)), ZEPHYRUM);
    CREDO_VERUM(constitutio_strato_valorem_ponere(t,
        constitutio_stratum_generatoris(t, "aura", NIHIL),
        "aura.gradus", constitutio_valor_numerus(7), &causa));
    l = constitutio_declinationes(t, CONSTITUTIO_MANUS, c->piscina);
    CREDO_NECESSE(xar_numerus(l) == I);
    d = (ConstitutioDeclinatio*)xar_obtinere(l, ZEPHYRUM);
    CREDO_AEQUALIS_S32(d->tunc.numerus, -2);
    CREDO_AEQUALIS_S32(d->nunc.numerus, VII);
    CREDO_AEQUALIS_S32(d->editus.numerus, IV);

    CREDO_GRADUS("iterum positus monitum tollit");
    CREDO_VERUM(_edere(t, "aura.gradus", "4", &causa));
    CREDO_AEQUALIS_I32(xar_numerus(constitutio_declinationes(t,
        CONSTITUTIO_MANUS, c->piscina)), ZEPHYRUM);
}

nomen structura {
       f32 vis;
       b32 nubes;
       s32 genus;
    chorda titulus;
} Aura;

interior vacuum
_sectio_ligamina (
    CredoContextus* c)
{
         Constitutio* t;
    ConstitutioCausa  causa;
    ConstitutioValor  v;
                Aura  aura;
                 i32  vis;
                 i32  titulus;

    t = (Constitutio*)c->datum;
    CREDO_NECESSE_NON_NIHIL(t);
    memset(&aura, ZEPHYRUM, magnitudo(aura));
    vis      = constitutio_ansa(t, "aura.vis", CONSTITUTIO_NULLUM,
        NIHIL);
    titulus  = constitutio_ansa(t, "aura.titulus", CONSTITUTIO_NULLUM,
        NIHIL);

    CREDO_GRADUS("ligare memoriam non tangit; mensura iudicatur");
    CREDO_VERUM(constitutio_ligare(t, vis, &aura.vis,
        magnitudo(aura.vis), &causa));
    CREDO_VERUM(constitutio_ligare(t, titulus, &aura.titulus,
        magnitudo(aura.titulus), &causa));
    CREDO_VERUM(constitutio_ligare(t, constitutio_ansa(t,
        "aura.genus", CONSTITUTIO_NULLUM, NIHIL), &aura.genus,
        magnitudo(aura.genus), &causa));
    CREDO_FALSUM(constitutio_ligare(t, vis, &aura.titulus,
        magnitudo(aura.titulus), &causa));
    CREDO_VERUM(aura.vis == 0.0f);
    CREDO_AEQUALIS_I32(constitutio_ligata_scribere(t, FALSUM), III);
    CREDO_F32_PROXIMUS(aura.vis, 0.35f, 0.0001f);

    CREDO_GRADUS("simulatio suum mutat; editio solum cum rogatur");
    aura.vis = 0.2f;
    CREDO_VERUM(constitutio_ligatum_legere(t, vis, &v));
    CREDO_F32_PROXIMUS(v.fractus, 0.2f, 0.0001f);
    CREDO_VERUM(_edere(t, "aura.titulus", "Vesper", &causa));
    CREDO_CHORDA_AEQUALIS_LITERIS(aura.titulus, "Mane");
    CREDO_AEQUALIS_I32(constitutio_ligata_scribere(t, FALSUM), I);
    CREDO_CHORDA_AEQUALIS_LITERIS(aura.titulus, "Vesper");
    CREDO_F32_PROXIMUS(aura.vis, 0.2f, 0.0001f);
    constitutio_ligamen_solvere(t, titulus);
    CREDO_AEQUALIS_I32(constitutio_ligata_scribere(t, VERUM), II);
    CREDO_F32_PROXIMUS(aura.vis, 0.35f, 0.0001f);
}

interior vacuum
_sectio_duae (
    CredoContextus* c)
{
         Constitutio* t;
         Constitutio* u;
    ConstitutioCausa  causa;

    CREDO_GRADUS("tabulae duae se invicem non tangunt");
    t = (Constitutio*)c->datum;
    u = _tabula(c->piscina);
    CREDO_NECESSE(t && u);
    CREDO_VERUM(_edere(t, "aura.titulus", "Prima", &causa));
    CREDO_VERUM(_edere(u, "aura.titulus", "Altera", &causa));
    CREDO_CHORDA_AEQUALIS_LITERIS(constitutio_textus(t,
        constitutio_ansa(t, "aura.titulus", CONSTITUTIO_NULLUM,
        NIHIL)), "Prima");
    CREDO_CHORDA_AEQUALIS_LITERIS(constitutio_textus(u,
        constitutio_ansa(u, "aura.titulus", CONSTITUTIO_NULLUM,
        NIHIL)), "Altera");
    constitutio_destruere(u);
}

interior vacuum
_sectio_mutatio_declarationis (
    CredoContextus* c)
{
    ConstitutioDeclaratio  d;
              Constitutio* t;
         ConstitutioCausa  causa;
                      i32  ansa;

    t = (Constitutio*)c->datum;
    CREDO_NECESSE_NON_NIHIL(t);
    memset(&d, ZEPHYRUM, magnitudo(d));
    d.titulus       = "boreas.vis";
    d.genus         = CONSTITUTIO_NUMERUS;
    d.praestitutum  = "1";
    CREDO_GRADUS("additamentum valores suos declarat, abit, redit");
    CREDO_VERUM(_additamentum(t, "boreas", NIHIL, ZEPHYRUM));
    CREDO_VERUM(constitutio_valores_declarare(t, "boreas", &d, I,
        &causa));
    ansa = constitutio_ansa(t, "boreas.vis", CONSTITUTIO_NUMERUS,
        &causa);
    CREDO_VERUM(_edere(t, "boreas.vis", "5", &causa));
    CREDO_VERUM(constitutio_additamentum_removere(t, "boreas",
        &causa));
    CREDO_AEQUALIS_I32(constitutio_ansa(t, "boreas.vis",
        CONSTITUTIO_NUMERUS, &causa), ZEPHYRUM);
    CREDO_FALSUM(_edere(t, "boreas.vis", "6", &causa));
    CREDO_VERUM(_additamentum(t, "boreas", NIHIL, ZEPHYRUM));
    d.praestitutum = "2";
    CREDO_VERUM(constitutio_valores_declarare(t, "boreas", &d, I,
        &causa));
    CREDO_AEQUALIS_I32(constitutio_ansa(t, "boreas.vis",
        CONSTITUTIO_NUMERUS, &causa), ansa);
    CREDO_AEQUALIS_S32(constitutio_numerus(t, ansa), V);
    CREDO_AEQUALIS_I32(xar_numerus(constitutio_declinationes(t,
        CONSTITUTIO_MANUS, c->piscina)), I);
    CREDO_VERUM(constitutio_probare(t, &causa));
}

#define SECTIO(titulus, functio) \
    { titulus, functio, _parare, _purgare, NIHIL, NIHIL }

hic_manens constans CredoSectio SECTIONES[] = {
    SECTIO("lectio", _sectio_lectio),
    SECTIO("declarationes", _sectio_declarationes),
    SECTIO("editiones", _sectio_editiones),
    SECTIO("recorda", _sectio_recorda),
    SECTIO("additamenta", _sectio_additamenta),
    { "ordo_institutionis", _sectio_ordo_institutionis, NIHIL, NIHIL,
      NIHIL, NIHIL },
    SECTIO("nuntii", _sectio_nuntii),
    SECTIO("praevisio", _sectio_praevisio),
    SECTIO("progressus", _sectio_progressus),
    SECTIO("declinatio", _sectio_declinatio),
    SECTIO("ligamina", _sectio_ligamina),
    SECTIO("duae", _sectio_duae),
    SECTIO("mutatio_declarationis", _sectio_mutatio_declarationis),
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("constitutio", SECTIONES);
}
