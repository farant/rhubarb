/* probatio_ambulator_constitutio.c - tabula communis ambulatoris:
 * additamenta, acta editionum, applicatio inter passus, rogationes */
#include "latina.h"
#include "piscina.h"
#include "filum.h"
#include "ambulator_constitutio.h"
#include "constitutio_rogatio.h"
#include "rogationes.h"
#include "grex.h"
#include "mundus_solum.h"
#include "credo.h"

#include <string.h>

#define VIA_PROCELLAE "additamenta/procella.stml"

interior b32
_continet (
    constans character* textus,
    constans character* pars)
{
    redde strstr(textus, pars) != NIHIL;
}

interior b32
_creare (
           CredoContextus*  c,
     AmbulatorConstitutio*  a,
       constans character*  via,
       constans character*  via_editionum,
                      Xar** vitia)
{
    AmbulatorConstitutioOptiones  o;
              constans character* viae[I];

    viae[ZEPHYRUM]   = via;
    o.viae           = viae;
    o.viarum         = via ? I : ZEPHYRUM;
    o.via_editionum  = via_editionum;
    redde ambulator_constitutionem_creare(a, &o, c->piscina, vitia);
}

interior b32
_ponere (
           CredoContextus* c,
     AmbulatorConstitutio* a,
       constans character* titulus,
                      f32  valor)
{
    ConstitutioAuctor auctor;

    auctor.auctor        = chorda_ex_literis("probatio", c->piscina);
    auctor.additamentum  = chorda_ex_literis("", c->piscina);
    auctor.tempus        = II;
    redde constitutio_ponere(a->tabula, CONSTITUTIO_MANUS, &auctor,
        titulus, constitutio_valor_fractus(valor), NIHIL);
}

interior vacuum
_sectio_creare (
    CredoContextus* c)
{
    AmbulatorConstitutio  a;
               AuraMores  ordinarii = aura_mores_ordinarii();
                     Xar* vitia;

    CREDO_GRADUS("sine additamento mores ordinarii, bito pro bito");
    CREDO_NECESSE(_creare(c, &a, NIHIL, NIHIL, &vitia));
    CREDO_AEQUALIS_I32(xar_numerus(vitia), ZEPHYRUM);
    CREDO_VERUM(memcmp(&a.aura, &ordinarii, magnitudo(ordinarii))
        == ZEPHYRUM);

    CREDO_GRADUS("editio in morem venit solum cum applicatur");
    CREDO_VERUM(_ponere(c, &a, "aura.imber.ventus", 3.0f));
    CREDO_F32_PROXIMUS(a.aura.metae[AURA_IMBER].ventus, 2.6f, 0.0f);
    CREDO_VERUM(_ponere(c, &a, "cadentia.nix.casus", 0.8f));
    CREDO_F32_PROXIMUS(a.cadentia.nivis_casus, 1.5f, 0.0f);
    CREDO_AEQUALIS_I32(ambulator_constitutionem_applicare(&a), II);
    CREDO_F32_PROXIMUS(a.aura.metae[AURA_IMBER].ventus, 3.0f, 0.0f);
    CREDO_F32_PROXIMUS(a.cadentia.nivis_casus, 0.8f, 0.0f);
    CREDO_AEQUALIS_I32(ambulator_constitutionem_applicare(&a),
        ZEPHYRUM);
    ambulator_constitutionem_destruere(&a);

    CREDO_GRADUS("signa mutationis: modulus solus qui mutatus est");
    CREDO_NECESSE(_creare(c, &a, NIHIL, NIHIL, &vitia));
    {
        GrexMores oves = grex_mores_ovium();

        CREDO_VERUM(memcmp(&a.oves, &oves, magnitudo(oves))
            == ZEPHYRUM);
    }
    CREDO_VERUM(_ponere(c, &a, "grex.oves.metus", 12.0f));
    (vacuum)ambulator_constitutionem_applicare(&a);
    CREDO_VERUM(a.oves_mutatae && !a.aura_mutata);
    CREDO_F32_PROXIMUS(a.oves.metus, 12.0f, 0.0f);
    CREDO_VERUM(_ponere(c, &a, "aura.imber.ventus", 3.0f));
    (vacuum)ambulator_constitutionem_applicare(&a);
    CREDO_VERUM(!a.oves_mutatae && a.aura_mutata);
    (vacuum)ambulator_constitutionem_applicare(&a);
    CREDO_VERUM(!a.oves_mutatae && !a.aura_mutata);
    ambulator_constitutionem_destruere(&a);

    CREDO_GRADUS("additamentum ab initio valet");
    CREDO_NECESSE(_creare(c, &a, VIA_PROCELLAE, NIHIL, &vitia));
    CREDO_F32_PROXIMUS(a.aura.metae[AURA_IMBER].ventus, 4.0f, 0.0f);
    CREDO_F32_PROXIMUS(a.aura.nebula_pluviae, 9.0f, 0.0f);
    ambulator_constitutionem_destruere(&a);

    CREDO_GRADUS("plagula absens nominatur et cursum vetat");
    CREDO_FALSUM(_creare(c, &a, "additamenta/nusquam.stml", NIHIL,
        &vitia));
    CREDO_AEQUALIS_I32(xar_numerus(vitia), I);
    CREDO_CHORDA_AEQUALIS_LITERIS(*(chorda*)xar_obtinere(vitia,
        ZEPHYRUM), "additamenta/nusquam.stml: plagula legi non potest"
        " aut vacua est");
    ambulator_constitutionem_destruere(&a);
}

/* additamentum quod aliud postulat ANTE id datum est; et postulatum
 * quod nemo dat */
interior vacuum
_sectio_postulata (
    CredoContextus* c)
{
            AmbulatorConstitutio  a;
    AmbulatorConstitutioOptiones  o;
              constans character* viae[II];
                         Volumen* sedes;
                             Xar* vitia;

    sedes = volumen_temporarium(c->piscina, "ambulator_postulata");
    CREDO_NECESSE_NON_NIHIL(sedes);
    viae[ZEPHYRUM] = chorda_ut_cstr(chorda_concatenare(
        chorda_ex_literis(volumen_via(sedes), c->piscina),
        chorda_ex_literis(".stml", c->piscina), c->piscina),
        c->piscina);
    viae[I] = VIA_PROCELLAE;
    CREDO_NECESSE(filum_scribere_literis(viae[ZEPHYRUM],
        "<additamentum titulus=\"timidae\" versio=\"1\">"
        "<postulatum titulus=\"procella\" versio=\"1\"/>"
        "<pone titulus=\"aura.discus.initium\" valor=\"0.5\"/>"
        "</additamentum>"));
    o.viae           = viae;
    o.viarum         = II;
    o.via_editionum  = NIHIL;

    CREDO_GRADUS("ordo optionum nihil refert");
    CREDO_VERUM(ambulator_constitutionem_creare(&a, &o, c->piscina,
        &vitia));
    CREDO_F32_PROXIMUS(a.aura.discus_initium, 0.5f, 0.0f);
    CREDO_F32_PROXIMUS(a.aura.nebula_pluviae, 9.0f, 0.0f);
    ambulator_constitutionem_destruere(&a);

    CREDO_GRADUS("postulatum absens nominatur, cursus vetatur");
    o.viarum = I;
    CREDO_FALSUM(ambulator_constitutionem_creare(&a, &o, c->piscina,
        &vitia));
    CREDO_NECESSE(xar_numerus(vitia) == I);
    CREDO_CHORDA_CONTINET(*(chorda*)xar_obtinere(vitia, ZEPHYRUM),
        chorda_ex_literis("timidae postulat procella quod non adest",
            c->piscina));
    ambulator_constitutionem_destruere(&a);
    (vacuum)filum_delere(viae[ZEPHYRUM]);
    volumen_claudere(sedes);
}

interior vacuum
_sectio_acta (

    CredoContextus* c)
{
    AmbulatorConstitutio  a;
      constans character* via;
                 Volumen* sedes;
                     Xar* vitia;

    /* plagula temporaria a volumine suo deletur */
    sedes  = volumen_temporarium(c->piscina, "ambulator_constitutio");
    CREDO_NECESSE_NON_NIHIL(sedes);
    via    = volumen_via(sedes);

    CREDO_GRADUS("editio trans cursum manet");
    CREDO_NECESSE(_creare(c, &a, VIA_PROCELLAE, via, &vitia));
    CREDO_NECESSE_NON_NIHIL(a.acta);
    CREDO_VERUM(_ponere(c, &a, "aura.imber.ventus", 1.5f));
    CREDO_AEQUALIS_I32(constitutio_acta_numerus(a.acta), I);
    ambulator_constitutionem_destruere(&a);

    CREDO_GRADUS("additamentum optionis numquam in acta scribitur");
    CREDO_NECESSE(_creare(c, &a, VIA_PROCELLAE, via, &vitia));
    CREDO_AEQUALIS_I32(constitutio_acta_numerus(a.acta), I);
    CREDO_F32_PROXIMUS(a.aura.metae[AURA_IMBER].ventus, 1.5f, 0.0f);
    CREDO_F32_PROXIMUS(a.aura.nebula_pluviae, 9.0f, 0.0f);
    ambulator_constitutionem_destruere(&a);

    CREDO_GRADUS("sine plagula: editio manet, additamentum abest");
    CREDO_NECESSE(_creare(c, &a, NIHIL, via, &vitia));
    CREDO_AEQUALIS_I32(xar_numerus(vitia), ZEPHYRUM);
    CREDO_F32_PROXIMUS(a.aura.metae[AURA_IMBER].ventus, 1.5f, 0.0f);
    CREDO_F32_PROXIMUS(a.aura.nebula_pluviae, 3.5f, 0.0f);
    ambulator_constitutionem_destruere(&a);

    CREDO_GRADUS("acta quae aperiri nequeunt cursum non vetant");
    CREDO_VERUM(_creare(c, &a, NIHIL,
        "directorium/quod/non/est/acta.volumen", &vitia));
    CREDO_NIHIL(a.acta);
    CREDO_AEQUALIS_I32(xar_numerus(vitia), I);
    ambulator_constitutionem_destruere(&a);
    volumen_claudere(sedes);
}

interior vacuum
_sectio_rogare (
    CredoContextus* c)
{
    AmbulatorConstitutio  a;
               character  r[ROGATIONES_RESPONSUM];
               character  breve[CCLVI];
                     Xar* vitia;

    CREDO_NECESSE(_creare(c, &a, VIA_PROCELLAE, NIHIL, &vitia));
    CREDO_VERUM(_ponere(c, &a, "aura.imber.ventus", 1.5f));

    CREDO_GRADUS("verbum alienum non tangitur");
    strcpy(r, "intactum");
    CREDO_FALSUM(constitutio_rogationi_respondere(a.tabula,
        "status", r, magnitudo(r)));
    CREDO_FALSUM(constitutio_rogationi_respondere(a.tabula,
        "valoresque", r, magnitudo(r)));
    CREDO_LITERAE_AEQUALES(r, "intactum");

    CREDO_GRADUS("valores: omnes, aut sub praefixo");
    CREDO_VERUM(constitutio_rogationi_respondere(a.tabula,
        "valores", r, magnitudo(r)));
    CREDO_VERUM(_continet(r, "aura.ver.serena = 0.4\n"));
    CREDO_FALSUM(_continet(r, "desunt"));
    CREDO_VERUM(constitutio_rogationi_respondere(a.tabula,
        "valores aura.imber", r, magnitudo(r)));
    CREDO_LITERAE_AEQUALES(r, "aura.imber.nubes = 1\n"
        "aura.imber.praecipitatio = 1\naura.imber.ventus = 1.5\n");
    CREDO_VERUM(constitutio_rogationi_respondere(a.tabula,
        "valores nihil", r, magnitudo(r)));
    CREDO_VERUM(_continet(r, "error"));

    CREDO_GRADUS("responsum breve: lineae integrae et quot desint");
    CREDO_VERUM(constitutio_rogationi_respondere(a.tabula,
        "valores", breve, magnitudo(breve)));
    CREDO_VERUM(strlen(breve) < magnitudo(breve));
    CREDO_VERUM(_continet(breve, " desunt: praefixum da\n"));

    CREDO_GRADUS("valor unus et explicatio");
    CREDO_VERUM(constitutio_rogationi_respondere(a.tabula,
        "valor aura.imber.ventus", r, magnitudo(r)));
    CREDO_LITERAE_AEQUALES(r, "aura.imber.ventus = 1.5\n"
        "genus fractus\npraestitutum 2.6\nfines 0 4\n"
        "Wind factor in heavy rain, 1 is the usual wind\n");
    CREDO_VERUM(constitutio_rogationi_respondere(a.tabula,
        "explica aura.imber.ventus", r, magnitudo(r)));
    CREDO_LITERAE_AEQUALES(r, "aura.imber.ventus\n"
        "  fundamentum aura = 2.6\n"
        "  additamentum procella = 4\n* manus = 1.5\n");

    CREDO_GRADUS("nomen ignotum: error, nihil mutatum");
    CREDO_VERUM(constitutio_rogationi_respondere(a.tabula,
        "valor aura.nusquam", r, magnitudo(r)));
    CREDO_VERUM(strncmp(r, "error: ", VII) == ZEPHYRUM);
    ambulator_constitutionem_destruere(&a);
}

#define CAMPI_LATUS   (128 * MUNDUS_CELLAE_PER_UNITATEM)
#define CAMPI_ORIGO   (-64.0f)

/* campus planus, gressibilis totus */
interior MundusSolum*
_campus (
    Piscina* piscina)
{
      memoriae_index cellae =
          (memoriae_index)CAMPI_LATUS * CAMPI_LATUS;
         MundusSolum* s      = (MundusSolum*)piscina_allocare(piscina,
             magnitudo(MundusSolum));

    memset(s, ZEPHYRUM, magnitudo(MundusSolum));
    s->origo_x         = CAMPI_ORIGO;
    s->origo_z         = CAMPI_ORIGO;
    s->latitudo        = CAMPI_LATUS;
    s->altitudo        = CAMPI_LATUS;
    s->aquae_altitudo  = -0.2f;
    s->genera          = (i8*)piscina_allocare(piscina, cellae);
    s->altitudines     = (f32*)piscina_allocare(piscina,
        cellae * magnitudo(f32));
    s->fundi           = (f32*)piscina_allocare(piscina,
        cellae * magnitudo(f32));
    memset(s->genera, MUNDUS_SOLUM_GRESSIBILE, cellae);
    memset(s->altitudines, ZEPHYRUM, cellae * magnitudo(f32));
    memset(s->fundi, ZEPHYRUM, cellae * magnitudo(f32));
    redde s;
}

/* secundam unam currere, persona in (x, z) stante.
 * Redde: quot fugiant */
interior i32
_secundam_currere (
                    Grex* g,
    constans MundusSolum* campus,
                     f32  x,
                     f32  z)
{
    constans GrexAnimal* a;
                    i32  fugientes = ZEPHYRUM;
                    i32  numerus;
                    i32  k;

    per (k = ZEPHYRUM; k < XX; k++)
    {
        grex_gradus(g, campus, 0.05f, VERUM, x, z, 12.0f);
    }
    a = grex_animalia(g, &numerus);
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        si (a[k].status == GREX_FUGIT)
        {
            fugientes++;
        }
    }
    redde fugientes;
}

interior b32
_numerum_ponere (
           CredoContextus* c,
     AmbulatorConstitutio* a,
       constans character* titulus,
                      s32  valor)
{
    ConstitutioAuctor auctor;

    auctor.auctor        = chorda_ex_literis("probatio", c->piscina);
    auctor.additamentum  = chorda_ex_literis("", c->piscina);
    auctor.tempus        = II;
    redde constitutio_ponere(a->tabula, CONSTITUTIO_MANUS, &auctor,
        titulus, constitutio_valor_numerus(valor), NIHIL);
}

/* ut ambulator inter passus: applicare, deinde gregi tradere */
interior vacuum
_tradere (
    AmbulatorConstitutio* a,
                    Grex* g)
{
    (vacuum)ambulator_constitutionem_applicare(a);
    si (a->oves_mutatae)
    {
        grex_mores_ponere(g, &a->oves);
    }
}

interior vacuum
_sectio_greges (
    CredoContextus* c)
{
    AmbulatorConstitutio  a;
             MundusSolum* campus = _campus(c->piscina);
                    Grex* g;
                     Xar* vitia;
                     f32  x;
                     f32  z;
                     i32  greges;
                     i32  numerus;
                     i32  k;
               GrexMores  mores;
                 Piscina* propria;
          memoriae_index  usus;

    propria = piscina_generare_dynamicum("greges",
        (memoriae_index)4096);
    CREDO_NECESSE_NON_NIHIL(propria);
    CREDO_NECESSE(_creare(c, &a, NIHIL, NIHIL, &vitia));
    g = grex_creare(propria, VII, &a.oves);
    CREDO_NECESSE_NON_NIHIL(g);
    greges = grex_curare(g, 0.0f, 0.0f, 60.0f, NIHIL, NIHIL);
    CREDO_NECESSE(greges > ZEPHYRUM);
    CREDO_NECESSE(grex_centrum(g, ZEPHYRUM, &x, &z, NIHIL, NIHIL));

    CREDO_GRADUS("persona prope: oves ordinariae manent");
    CREDO_AEQUALIS_I32(_secundam_currere(g, campus, x - 18.0f, z),
        ZEPHYRUM);

    CREDO_GRADUS("metus editus: greges iidem, oves vivae fugiunt");
    CREDO_VERUM(_ponere(c, &a, "grex.oves.metus", 25.0f));
    CREDO_AEQUALIS_I32(_secundam_currere(g, campus, x - 18.0f, z),
        ZEPHYRUM);
    _tradere(&a, g);
    CREDO_AEQUALIS_I32(grex_greges(g), greges);
    CREDO_VERUM(_secundam_currere(g, campus, x - 18.0f, z)
        > ZEPHYRUM);

    CREDO_GRADUS("numerus editus: greges dimissi, novi pleni");
    CREDO_VERUM(_numerum_ponere(c, &a, "grex.oves.minima", XII));
    CREDO_VERUM(_numerum_ponere(c, &a, "grex.oves.maxima", XII));
    _tradere(&a, g);
    CREDO_AEQUALIS_I32(grex_greges(g), ZEPHYRUM);
    CREDO_AEQUALIS_I32(grex_curare(g, 0.0f, 0.0f, 60.0f, NIHIL, NIHIL),
        greges);
    (vacuum)grex_animalia(g, &numerus);
    CREDO_AEQUALIS_I32(numerus, greges * XII);
    CREDO_VERUM(_secundam_currere(g, campus, x - 18.0f, z)
        > ZEPHYRUM);

    CREDO_GRADUS("bis milies renovati: memoria gregis non crescit");
    mores  = a.oves;
    usus   = piscina_summa_usus(propria);
    per (k = ZEPHYRUM; k < MM; k++)
    {
        mores.minima = I + k % XII;
        grex_mores_ponere(g, &mores);
        (vacuum)grex_curare(g, 0.0f, 0.0f, 60.0f, NIHIL, NIHIL);
        grex_gradus(g, campus, 0.05f, VERUM, x, z, 12.0f);
    }
    CREDO_AEQUALIS_I32(grex_greges(g), greges);
    CREDO_VERUM(piscina_summa_usus(propria) == usus);
    piscina_destruere(propria);
    ambulator_constitutionem_destruere(&a);
}


/* quidquid hypogea legunt in tabula ambulatoris est et statim valet */
interior vacuum
_sectio_hypogea (
    CredoContextus* c)
{
    AmbulatorConstitutio  a;
                    Xar* vitia;

    CREDO_NECESSE(_creare(c, &a, NIHIL, NIHIL, &vitia));
    CREDO_VERUM(_numerum_ponere(c, &a, "pugna.vita", VII));
    CREDO_VERUM(_numerum_ponere(c, &a, "harena.saltus.per", ZEPHYRUM));
    CREDO_VERUM(_numerum_ponere(c, &a, "hypogeum.aula.fungi", VI));
    CREDO_VERUM(_numerum_ponere(c, &a, "trux.vita", XXV));
    CREDO_VERUM(_numerum_ponere(c, &a, "merces.praeda.gigantis", IX));
    (vacuum)ambulator_constitutionem_applicare(&a);
    CREDO_AEQUALIS_S32(a.pugna.vita, VII);
    CREDO_AEQUALIS_S32(a.visus.saltus_per, ZEPHYRUM);
    CREDO_AEQUALIS_S32(a.incolarum.aula.fungi, VI);
    CREDO_AEQUALIS_S32(a.truces.vita, XXV);
    CREDO_AEQUALIS_S32(a.mercium.gigantis, IX);
    ambulator_constitutionem_destruere(&a);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "hypogea", _sectio_hypogea, NIHIL, NIHIL, NIHIL, NIHIL },
    { "creare", _sectio_creare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "postulata", _sectio_postulata, NIHIL, NIHIL, NIHIL, NIHIL },
    { "acta", _sectio_acta, NIHIL, NIHIL, NIHIL, NIHIL },
    { "rogare", _sectio_rogare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "greges", _sectio_greges, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("ambulator_constitutio", SECTIONES);
}
