/* probatio_ambulator_constitutio.c - tabula communis ambulatoris:
 * additamenta, acta editionum, applicatio inter passus, rogationes */
#include "latina.h"
#include "piscina.h"
#include "filum.h"
#include "ambulator_constitutio.h"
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
    CREDO_AEQUALIS_I32(ambulator_constitutionem_applicare(&a), I);
    CREDO_F32_PROXIMUS(a.aura.metae[AURA_IMBER].ventus, 3.0f, 0.0f);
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
               character  r[4096];
               character  breve[CCLVI];
                     Xar* vitia;

    CREDO_NECESSE(_creare(c, &a, VIA_PROCELLAE, NIHIL, &vitia));
    CREDO_VERUM(_ponere(c, &a, "aura.imber.ventus", 1.5f));

    CREDO_GRADUS("verbum alienum non tangitur");
    strcpy(r, "intactum");
    CREDO_FALSUM(ambulator_constitutionem_rogare(&a, "status", r,
        magnitudo(r)));
    CREDO_FALSUM(ambulator_constitutionem_rogare(&a, "valoresque", r,
        magnitudo(r)));
    CREDO_LITERAE_AEQUALES(r, "intactum");

    CREDO_GRADUS("valores: omnes, aut sub praefixo");
    CREDO_VERUM(ambulator_constitutionem_rogare(&a, "valores", r,
        magnitudo(r)));
    CREDO_VERUM(_continet(r, "aura.ver.serena = 0.4\n"));
    CREDO_FALSUM(_continet(r, "desunt"));
    CREDO_VERUM(ambulator_constitutionem_rogare(&a,
        "valores aura.imber", r, magnitudo(r)));
    CREDO_LITERAE_AEQUALES(r, "aura.imber.nubes = 1\n"
        "aura.imber.praecipitatio = 1\naura.imber.ventus = 1.5\n");
    CREDO_VERUM(ambulator_constitutionem_rogare(&a, "valores nihil",
        r, magnitudo(r)));
    CREDO_VERUM(_continet(r, "error"));

    CREDO_GRADUS("responsum breve: lineae integrae et quot desint");
    CREDO_VERUM(ambulator_constitutionem_rogare(&a, "valores", breve,
        magnitudo(breve)));
    CREDO_VERUM(strlen(breve) < magnitudo(breve));
    CREDO_VERUM(_continet(breve, " desunt: praefixum da\n"));

    CREDO_GRADUS("valor unus et explicatio");
    CREDO_VERUM(ambulator_constitutionem_rogare(&a,
        "valor aura.imber.ventus", r, magnitudo(r)));
    CREDO_LITERAE_AEQUALES(r, "aura.imber.ventus = 1.5\n"
        "genus fractus\npraestitutum 2.6\nfines 0 4\n"
        "Wind factor in heavy rain, 1 is the usual wind\n");
    CREDO_VERUM(ambulator_constitutionem_rogare(&a,
        "explica aura.imber.ventus", r, magnitudo(r)));
    CREDO_LITERAE_AEQUALES(r, "aura.imber.ventus\n"
        "  fundamentum aura = 2.6\n"
        "  additamentum procella = 4\n* manus = 1.5\n");

    CREDO_GRADUS("nomen ignotum: error, nihil mutatum");
    CREDO_VERUM(ambulator_constitutionem_rogare(&a,
        "valor aura.nusquam", r, magnitudo(r)));
    CREDO_VERUM(strncmp(r, "error: ", VII) == ZEPHYRUM);
    ambulator_constitutionem_destruere(&a);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "creare", _sectio_creare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "postulata", _sectio_postulata, NIHIL, NIHIL, NIHIL, NIHIL },
    { "acta", _sectio_acta, NIHIL, NIHIL, NIHIL, NIHIL },
    { "rogare", _sectio_rogare, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("ambulator_constitutio", SECTIONES);
}
