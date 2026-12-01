/* probatio_moderamen_introitus.c - via captorum (moderamen_introitus.h)
 *
 * via: conexio, mutatio, seiunctio in anulum cum sede. duo: duo
 * moderamina, unum cadit et redit manubrio novo. quintum: sine sede
 * neglectum. recusat. manubrium: numerus iterum datus. plenus:
 * anulus plenus captum non recusat.
 */
#include "latina.h"
#include "piscina.h"
#include "moderamen.h"
#include "moderamen_sedes.h"
#include "moderamen_introitus.h"
#include "credo.h"
#include <string.h>

interior b32
_capere (
                Moderamen* m,
                      i32  manubrium,
    ModeramenNotitiaGenus  genus,
       constans character* titulus,
                      i32  bullae,
                      s64  tempus)
{
    ModeramenCaptum c;
                i32 longitudo = (i32)strlen(titulus);

    memset(&c, ZEPHYRUM, magnitudo(c));
    c.tempus_ms                   = tempus;
    c.manubrium                   = manubrium;
    c.genus                       = genus;
    c.lectio.bullae               = bullae;
    c.lectio.dexter_y             = (s16)-321;
    c.identitas.familia           = MODERAMEN_FAMILIA_XBOX;
    c.identitas.tituli_longitudo  = longitudo;
    memcpy(c.identitas.titulus, titulus, (size_t)longitudo);
    redde moderamen_accipere(m, &c);
}

interior Moderamen*
_novum (
    CredoContextus* c)
{
    Moderamen* m = (Moderamen*)piscina_allocare(c->piscina,
        magnitudo(Moderamen));

    memset(m, 0x5A, magnitudo(*m));
    moderamen_initiare(m);
    redde m;
}

interior vacuum
_sectio_via (
    CredoContextus* c)
{
                      Moderamen* m = _novum(c);
               ModeramenNotitia  n;
       constans ModeramenLectio* l;
    constans ModeramenIdentitas* q;

    CREDO_AEQUALIS_I32 (moderamen_anulus_numerus(&m->anulus),
        ZEPHYRUM);
    CREDO_FALSUM (moderamen_sedilia_occupata(&m->sedilia, ZEPHYRUM));
    CREDO_VERUM (_capere(m, VII, MODERAMEN_NOTITIA_CONEXA, "pad",
        ZEPHYRUM, C));
    CREDO_VERUM (moderamen_sedilia_occupata(&m->sedilia, ZEPHYRUM));
    q = moderamen_sedilia_identitas(&m->sedilia, ZEPHYRUM);
    CREDO_VERUM (q != NIHIL && q->tituli_longitudo == III
        && q->titulus[ZEPHYRUM] == 'p');
    CREDO_VERUM (_capere(m, VII, MODERAMEN_NOTITIA_MUTATA, "", V,
        CX));
    l = moderamen_anulus_lectio(&m->anulus, ZEPHYRUM);
    CREDO_VERUM (l != NIHIL && l->bullae == V
        && l->dexter_y == (s16)-321);
    CREDO_VERUM (_capere(m, VII, MODERAMEN_NOTITIA_SEIUNCTA, "", V,
        CXX));
    CREDO_FALSUM (moderamen_sedilia_occupata(&m->sedilia, ZEPHYRUM));
    CREDO_VERUM (moderamen_anulus_lectio(&m->anulus, ZEPHYRUM)
        == NIHIL);
    /* tres notitiae, ordine, cum sede et tempore */
    CREDO_AEQUALIS_I32 (moderamen_anulus_numerus(&m->anulus), III);
    CREDO_VERUM (moderamen_anulus_haurire(&m->anulus, &n));
    CREDO_AEQUALIS_I32 ((i32)n.genus, (i32)MODERAMEN_NOTITIA_CONEXA);
    CREDO_AEQUALIS_I32 (n.sedes, ZEPHYRUM);
    CREDO_VERUM (n.tempus_ms == (s64)C);
    CREDO_VERUM (moderamen_anulus_haurire(&m->anulus, &n));
    CREDO_AEQUALIS_I32 ((i32)n.genus, (i32)MODERAMEN_NOTITIA_MUTATA);
    CREDO_AEQUALIS_I32 (n.lectio.bullae, V);
    CREDO_AEQUALIS_S32 ((s32)n.lectio.dexter_y, -321);
    CREDO_VERUM (n.tempus_ms == (s64)CX);
    CREDO_VERUM (moderamen_anulus_haurire(&m->anulus, &n));
    CREDO_AEQUALIS_I32 ((i32)n.genus,
        (i32)MODERAMEN_NOTITIA_SEIUNCTA);
    CREDO_VERUM (n.tempus_ms == (s64)CXX);
    /* conexio lectionem suam fert */
    CREDO_VERUM (_capere(m, VII, MODERAMEN_NOTITIA_CONEXA, "pad", IX,
        CXXX));
    l = moderamen_anulus_lectio(&m->anulus, ZEPHYRUM);
    CREDO_VERUM (l != NIHIL && l->bullae == IX);
}

interior vacuum
_sectio_duo (
    CredoContextus* c)
{
           Moderamen* m = _novum(c);
    ModeramenNotitia  n;

    CREDO_VERUM (_capere(m, III, MODERAMEN_NOTITIA_CONEXA, "pad",
        ZEPHYRUM, I));
    CREDO_VERUM (_capere(m, IX, MODERAMEN_NOTITIA_CONEXA, "pad",
        ZEPHYRUM, II));
    CREDO_VERUM (_capere(m, III, MODERAMEN_NOTITIA_SEIUNCTA, "",
        ZEPHYRUM, III));
    CREDO_VERUM (_capere(m, IX, MODERAMEN_NOTITIA_MUTATA, "", II,
        IV));
    /* redit manubrio NOVO: sedem 0 recipit */
    CREDO_VERUM (_capere(m, V, MODERAMEN_NOTITIA_CONEXA, "pad",
        ZEPHYRUM, V));
    CREDO_VERUM (_capere(m, V, MODERAMEN_NOTITIA_MUTATA, "", IV,
        VI));
    CREDO_VERUM (moderamen_anulus_lectio(&m->anulus, ZEPHYRUM)
        != NIHIL);
    CREDO_AEQUALIS_I32 (moderamen_anulus_lectio(&m->anulus,
        ZEPHYRUM)->bullae, IV);
    CREDO_AEQUALIS_I32 (moderamen_anulus_lectio(&m->anulus, I)
        ->bullae, II);
    /* sedes notitiarum: 0 I 0 I 0 0 */
    CREDO_VERUM (moderamen_anulus_haurire(&m->anulus, &n));
    CREDO_AEQUALIS_I32 (n.sedes, ZEPHYRUM);
    CREDO_VERUM (moderamen_anulus_haurire(&m->anulus, &n));
    CREDO_AEQUALIS_I32 (n.sedes, I);
    CREDO_VERUM (moderamen_anulus_haurire(&m->anulus, &n));
    CREDO_AEQUALIS_I32 (n.sedes, ZEPHYRUM);
    CREDO_AEQUALIS_I32 ((i32)n.genus,
        (i32)MODERAMEN_NOTITIA_SEIUNCTA);
    CREDO_VERUM (moderamen_anulus_haurire(&m->anulus, &n));
    CREDO_AEQUALIS_I32 (n.sedes, I);
    CREDO_VERUM (moderamen_anulus_haurire(&m->anulus, &n));
    CREDO_AEQUALIS_I32 (n.sedes, ZEPHYRUM);
    CREDO_AEQUALIS_I32 ((i32)n.genus, (i32)MODERAMEN_NOTITIA_CONEXA);
    CREDO_VERUM (moderamen_anulus_haurire(&m->anulus, &n));
    CREDO_AEQUALIS_I32 (n.sedes, ZEPHYRUM);
    CREDO_FALSUM (moderamen_anulus_haurire(&m->anulus, &n));
    /* ambo cadunt (0, deinde I): primum rediens sedem I capit */
    CREDO_VERUM (_capere(m, V, MODERAMEN_NOTITIA_SEIUNCTA, "",
        ZEPHYRUM, VII));
    CREDO_VERUM (_capere(m, IX, MODERAMEN_NOTITIA_SEIUNCTA, "",
        ZEPHYRUM, VIII));
    CREDO_VERUM (_capere(m, XI, MODERAMEN_NOTITIA_CONEXA, "pad",
        ZEPHYRUM, IX));
    CREDO_VERUM (moderamen_sedilia_occupata(&m->sedilia, I));
    CREDO_FALSUM (moderamen_sedilia_occupata(&m->sedilia, ZEPHYRUM));
}

interior vacuum
_sectio_quintum (
    CredoContextus* c)
{
    Moderamen* m = _novum(c);

    CREDO_VERUM (_capere(m, X, MODERAMEN_NOTITIA_CONEXA, "a",
        ZEPHYRUM, I));
    CREDO_VERUM (_capere(m, XI, MODERAMEN_NOTITIA_CONEXA, "b",
        ZEPHYRUM, I));
    CREDO_VERUM (_capere(m, XII, MODERAMEN_NOTITIA_CONEXA, "c",
        ZEPHYRUM, I));
    CREDO_VERUM (_capere(m, XIII, MODERAMEN_NOTITIA_CONEXA, "d",
        ZEPHYRUM, I));
    CREDO_FALSUM (_capere(m, XIV, MODERAMEN_NOTITIA_CONEXA, "e",
        ZEPHYRUM, II));
    CREDO_AEQUALIS_I32 (m->sedilia.neglecta, I);
    CREDO_AEQUALIS_I32 (moderamen_anulus_numerus(&m->anulus), IV);
    CREDO_FALSUM (_capere(m, XIV, MODERAMEN_NOTITIA_MUTATA, "", I,
        III));
    CREDO_FALSUM (_capere(m, XIV, MODERAMEN_NOTITIA_SEIUNCTA, "",
        ZEPHYRUM, IV));
    CREDO_AEQUALIS_I32 (moderamen_anulus_numerus(&m->anulus), IV);
    CREDO_VERUM (moderamen_sedilia_occupata(&m->sedilia, III));
    /* sedes ultima vere ligata */
    CREDO_VERUM (_capere(m, XIII, MODERAMEN_NOTITIA_MUTATA, "", VIII,
        V));
    CREDO_AEQUALIS_I32 (moderamen_anulus_lectio(&m->anulus, III)
        ->bullae, VIII);
}

interior vacuum
_sectio_recusat (
    CredoContextus* c)
{
          Moderamen* m = _novum(c);
    ModeramenCaptum  captum;

    memset(&captum, ZEPHYRUM, magnitudo(captum));
    captum.genus = MODERAMEN_NOTITIA_CONEXA;
    moderamen_initiare(NIHIL);
    CREDO_FALSUM (moderamen_accipere(NIHIL, &captum));
    CREDO_FALSUM (moderamen_accipere(m, NIHIL));
    /* manubrium ignotum: 0 quoque, quod sedes vacuae tenent */
    CREDO_FALSUM (_capere(m, ZEPHYRUM, MODERAMEN_NOTITIA_MUTATA, "",
        I, I));
    CREDO_FALSUM (_capere(m, ZEPHYRUM, MODERAMEN_NOTITIA_SEIUNCTA,
        "", I, I));
    CREDO_AEQUALIS_I32 (moderamen_anulus_numerus(&m->anulus),
        ZEPHYRUM);
    CREDO_VERUM (_capere(m, ZEPHYRUM, MODERAMEN_NOTITIA_CONEXA, "a",
        ZEPHYRUM, II));
    /* conexio manubrii iam ligati */
    CREDO_FALSUM (_capere(m, ZEPHYRUM, MODERAMEN_NOTITIA_CONEXA, "a",
        ZEPHYRUM, III));
    CREDO_AEQUALIS_I32 (moderamen_anulus_numerus(&m->anulus), I);
    CREDO_FALSUM (moderamen_sedilia_occupata(&m->sedilia, I));
    CREDO_AEQUALIS_I32 (m->sedilia.neglecta, ZEPHYRUM);
    /* genus ignotum */
    CREDO_FALSUM (_capere(m, ZEPHYRUM, (ModeramenNotitiaGenus)IX, "",
        I, IV));
    CREDO_FALSUM (_capere(m, ZEPHYRUM,
        (ModeramenNotitiaGenus)ZEPHYRUM, "", I, IV));
    CREDO_AEQUALIS_I32 (moderamen_anulus_numerus(&m->anulus), I);
    /* post seiunctionem manubrium vetus nihil valet */
    CREDO_VERUM (_capere(m, ZEPHYRUM, MODERAMEN_NOTITIA_SEIUNCTA, "",
        ZEPHYRUM, V));
    CREDO_FALSUM (_capere(m, ZEPHYRUM, MODERAMEN_NOTITIA_MUTATA, "",
        I, VI));
    CREDO_FALSUM (_capere(m, ZEPHYRUM, MODERAMEN_NOTITIA_SEIUNCTA,
        "", ZEPHYRUM, VII));
    CREDO_AEQUALIS_I32 (moderamen_anulus_numerus(&m->anulus), II);
    CREDO_AEQUALIS_I32 (m->sedilia.vacationes, I);
}

interior vacuum
_sectio_manubrium (
    CredoContextus* c)
{
    Moderamen* m = _novum(c);

    CREDO_VERUM (_capere(m, III, MODERAMEN_NOTITIA_CONEXA, "a",
        ZEPHYRUM, I));
    CREDO_VERUM (_capere(m, III, MODERAMEN_NOTITIA_SEIUNCTA, "",
        ZEPHYRUM, II));
    /* fons manubrium III alii dat: sedes I, et capta eius illuc */
    CREDO_VERUM (_capere(m, III, MODERAMEN_NOTITIA_CONEXA, "b",
        ZEPHYRUM, III));
    CREDO_VERUM (moderamen_sedilia_occupata(&m->sedilia, I));
    CREDO_FALSUM (moderamen_sedilia_occupata(&m->sedilia, ZEPHYRUM));
    CREDO_VERUM (_capere(m, III, MODERAMEN_NOTITIA_MUTATA, "", VI,
        IV));
    CREDO_VERUM (moderamen_anulus_lectio(&m->anulus, ZEPHYRUM)
        == NIHIL);
    CREDO_AEQUALIS_I32 (moderamen_anulus_lectio(&m->anulus, I)
        ->bullae, VI);
    /* "a" redit manubrio alio: sedes 0 */
    CREDO_VERUM (_capere(m, IV, MODERAMEN_NOTITIA_CONEXA, "a",
        ZEPHYRUM, V));
    CREDO_VERUM (_capere(m, IV, MODERAMEN_NOTITIA_MUTATA, "", VII,
        VI));
    CREDO_AEQUALIS_I32 (moderamen_anulus_lectio(&m->anulus,
        ZEPHYRUM)->bullae, VII);
    CREDO_AEQUALIS_I32 (moderamen_anulus_lectio(&m->anulus, I)
        ->bullae, VI);
}

interior vacuum
_sectio_plenus (
    CredoContextus* c)
{
    Moderamen* m = _novum(c);
          i32  k;

    CREDO_VERUM (_capere(m, I, MODERAMEN_NOTITIA_CONEXA, "a",
        ZEPHYRUM, ZEPHYRUM));
    per (k = I; k < CCC; k++)
    {
        /* bullae alternae: nulla axium sola */
        CREDO_VERUM (_capere(m, I, MODERAMEN_NOTITIA_MUTATA, "",
            k & I, (s64)k));
    }
    CREDO_AEQUALIS_I32 (moderamen_anulus_numerus(&m->anulus), CCLVI);
    CREDO_AEQUALIS_I32 (m->anulus.amissae, XLIV);
    CREDO_AEQUALIS_I32 (moderamen_anulus_lectio(&m->anulus,
        ZEPHYRUM)->bullae, I);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "via", _sectio_via, NIHIL, NIHIL, NIHIL, NIHIL },
    { "duo", _sectio_duo, NIHIL, NIHIL, NIHIL, NIHIL },
    { "quintum", _sectio_quintum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "recusat", _sectio_recusat, NIHIL, NIHIL, NIHIL, NIHIL },
    { "manubrium", _sectio_manubrium, NIHIL, NIHIL, NIHIL, NIHIL },
    { "plenus", _sectio_plenus, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("moderamen_introitus", SECTIONES);
}
