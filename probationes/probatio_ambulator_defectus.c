/* probatio_ambulator_defectus.c - acta defectuum: quando linea
 * debeatur, quid in plagula scriptum maneat. */

#include "latina.h"
#include "credo.h"
#include "ambulator_defectus.h"
#include "chorda.h"
#include "filum.h"
#include "piscina.h"
#include <string.h>

#define G  AMBULATOR_DEFECTUS_STATUAE

/* via sub area sectionis (credo_area), non in build/ arboris: fabrica
 * scripturam extra aream membri recusat */
interior constans character*
_sub_area (
        CredoContextus* c,
    constans character* suffixum)
{
    constans character* area = credo_area(c);
                chorda  via;

    si (area == NIHIL)
    {
        area = "build";
    }
    via = chorda_concatenare(chorda_ex_literis(area, c->piscina),
        chorda_ex_literis(suffixum, c->piscina), c->piscina);
    redde chorda_ut_cstr(via, c->piscina);
}

interior constans character*
_acta_via (
    CredoContextus* c)
{
    redde _sub_area(c, "/defectus.acta");
}

interior b32
_quadrum (
    AmbulatorDefectus* d,
                  s64  nunc,
                  i32  omissa)
{
    ambulator_defectus_quadrum(d, nunc);
    redde ambulator_defectum_videre(d, G, C + omissa, C, omissa);
}

/* quoties 'quaesitum' in actis legatur */
interior i32
_quoties (
        CredoContextus* c,
    constans character* quaesitum)
{
                chorda  t = filum_legere_totum(_acta_via(c),
                    c->piscina);
             character* textus;
    constans character* p;
                   i32  n = ZEPHYRUM;

    textus = (character*)piscina_allocare(c->piscina,
        (memoriae_index)t.mensura + I);
    memcpy(textus, t.datum, (memoriae_index)t.mensura);
    textus[t.mensura] = '\0';
    per (p = strstr(textus, quaesitum); p;
        p = strstr(p + I, quaesitum))
    {
        n++;
    }
    redde n;
}

interior vacuum
_sectio_eventus (
    CredoContextus* c)
{
    AmbulatorDefectus d;

    (vacuum)filum_delere(_acta_via(c));
    CREDO_VERUM(ambulator_defectus_initiare(&d, _acta_via(c)));

    CREDO_GRADUS("sine defectu nihil debetur, plagula non nascitur");
    CREDO_FALSUM(_quadrum(&d, 0, ZEPHYRUM));
    CREDO_FALSUM(ambulator_defectum_scribere(&d, G, "x"));
    CREDO_FALSUM(filum_existit(_acta_via(c)));

    CREDO_GRADUS("initium statim, deinde silentium dum idem manet");
    CREDO_VERUM(_quadrum(&d, 1000, X));
    CREDO_VERUM(ambulator_defectum_scribere(&d, G, "locus\nhic"));
    CREDO_FALSUM(_quadrum(&d, 1016, X));
    CREDO_FALSUM(_quadrum(&d, 5000, XV));
    CREDO_AEQUALIS_I32(_quoties(c, "INITIUM statuae: petitae 110,"
        " limes 100, omissae 10 | locus hic\n"), I);

    CREDO_GRADUS("duplicata scribuntur, sed non ante moram brevem");
    CREDO_FALSUM(_quadrum(&d, 1500, XX));
    CREDO_VERUM(_quadrum(&d, 5000, XX));
    CREDO_VERUM(ambulator_defectum_scribere(&d, G, NIHIL));
    CREDO_AEQUALIS_I32(_quoties(c, "CRESCIT statuae"), I);

    CREDO_GRADUS("quoque minuto dum manet");
    CREDO_FALSUM(_quadrum(&d, 64999, XX));
    CREDO_VERUM(_quadrum(&d, 65000, XX));
    CREDO_VERUM(ambulator_defectum_scribere(&d, G, NIHIL));
    CREDO_AEQUALIS_I32(_quoties(c, "MANET statuae"), I);

    CREDO_GRADUS("finis post quietem, cum maximo et duratione");
    CREDO_FALSUM(_quadrum(&d, 65016, ZEPHYRUM));
    CREDO_VERUM(_quadrum(&d, 67000, ZEPHYRUM));
    CREDO_VERUM(ambulator_defectum_scribere(&d, G, NIHIL));
    CREDO_AEQUALIS_I32(_quoties(c, "FINIS statuae: omissae maxime 20,"
        " per 64000 ms"), I);
    CREDO_FALSUM(_quadrum(&d, 70000, ZEPHYRUM));
}

interior vacuum
_sectio_silentium (
    CredoContextus* c)
{
    AmbulatorDefectus d;
                  s64 t;
                  i32 linearum = ZEPHYRUM;

    (vacuum)filum_delere(_acta_via(c));
    CREDO_VERUM(ambulator_defectus_initiare(&d, _acta_via(c)));

    CREDO_GRADUS("eventus brevis repetitus tacetur et numeratur");
    CREDO_VERUM(_quadrum(&d, 0, I));
    CREDO_VERUM(ambulator_defectum_scribere(&d, G, NIHIL));
    CREDO_VERUM(_quadrum(&d, 2000, ZEPHYRUM));
    CREDO_VERUM(ambulator_defectum_scribere(&d, G, NIHIL));
    CREDO_FALSUM(_quadrum(&d, 3000, I));
    CREDO_FALSUM(_quadrum(&d, 5000, ZEPHYRUM));
    CREDO_VERUM(_quadrum(&d, 10000, I));
    CREDO_VERUM(ambulator_defectum_scribere(&d, G, NIHIL));
    CREDO_AEQUALIS_I32(_quoties(c, "(eventus taciti 1)"), I);

    CREDO_GRADUS("genera separata sunt");
    CREDO_VERUM(ambulator_defectum_videre(&d,
        AMBULATOR_DEFECTUS_PERSONA, I, I, I));

    CREDO_GRADUS("summa crescens: accessio sola omissa est");
    ambulator_defectus_quadrum(&d, 20000);
    CREDO_FALSUM(ambulator_defectus_summam_videre(&d,
        AMBULATOR_DEFECTUS_MACHINA, ZEPHYRUM, ZEPHYRUM));
    CREDO_VERUM(ambulator_defectus_summam_videre(&d,
        AMBULATOR_DEFECTUS_MACHINA, ZEPHYRUM, III));
    CREDO_VERUM(ambulator_defectum_scribere(&d,
        AMBULATOR_DEFECTUS_MACHINA, NIHIL));
    CREDO_FALSUM(ambulator_defectus_summam_videre(&d,
        AMBULATOR_DEFECTUS_MACHINA, ZEPHYRUM, III));
    CREDO_AEQUALIS_I32(_quoties(c, "machina: petitae 3, limes 0,"
        " omissae 3"), I);

    CREDO_GRADUS("limes linearum per cursum");
    per (t = ZEPHYRUM; t < AMBULATOR_DEFECTUS_LINEAE + X; t++)
    {
        si (ambulator_defectus_notare(&d, "NOTA", "y"))
        {
            linearum++;
        }
    }
    CREDO_VERUM(linearum < AMBULATOR_DEFECTUS_LINEAE);
    CREDO_AEQUALIS_I32(d.linearum, AMBULATOR_DEFECTUS_LINEAE);
    CREDO_AEQUALIS_I32(_quoties(c, "LIMES LINEARUM"), I);
    CREDO_AEQUALIS_I32(d.lineae_fractae, ZEPHYRUM);
}

interior vacuum
_sectio_plagula (
    CredoContextus* c)
{
    AmbulatorDefectus  d;
            character* magna;

    CREDO_GRADUS("sine via nihil scribitur");
    CREDO_FALSUM(ambulator_defectus_initiare(&d, NIHIL));
    CREDO_FALSUM(ambulator_defectus_initiare(&d, ""));
    CREDO_FALSUM(_quadrum(&d, 0, C));
    CREDO_FALSUM(ambulator_defectus_notare(&d, "NOTA", "x"));

    CREDO_GRADUS("cursus alter ad finem addit");
    (vacuum)filum_delere(_acta_via(c));
    CREDO_VERUM(ambulator_defectus_initiare(&d, _acta_via(c)));
    CREDO_VERUM(ambulator_defectus_notare(&d, "PRIMUS", "a"));
    CREDO_VERUM(ambulator_defectus_initiare(&d, _acta_via(c)));
    CREDO_VERUM(ambulator_defectus_notare(&d, "ALTER", NIHIL));
    CREDO_AEQUALIS_I32(_quoties(c, "PRIMUS: a\n"), I);
    CREDO_AEQUALIS_I32(_quoties(c, "ALTER: \n"), I);

    CREDO_GRADUS("plagula nimia in priorem movetur");
    magna = (character*)piscina_allocare(c->piscina,
        (memoriae_index)AMBULATOR_DEFECTUS_OCTETI + II);
    memset(magna, 'z', (memoriae_index)AMBULATOR_DEFECTUS_OCTETI + I);
    magna[AMBULATOR_DEFECTUS_OCTETI + I] = '\0';
    CREDO_VERUM(filum_scribere_literis(_acta_via(c), magna));
    CREDO_VERUM(ambulator_defectus_initiare(&d, _acta_via(c)));
    CREDO_FALSUM(filum_existit(_acta_via(c)));
    CREDO_VERUM(filum_existit(_sub_area(c, "/defectus.acta.prior")));
    CREDO_VERUM(ambulator_defectus_notare(&d, "NOVUS", "a"));
    CREDO_AEQUALIS_I32(_quoties(c, "NOVUS: a\n"), I);
    (vacuum)filum_delere(_sub_area(c, "/defectus.acta.prior"));
    (vacuum)filum_delere(_acta_via(c));
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "eventus", _sectio_eventus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "silentium", _sectio_silentium, NIHIL, NIHIL, NIHIL, NIHIL },
    { "plagula", _sectio_plagula, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("ambulator_defectus", SECTIONES);
}
