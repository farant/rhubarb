/* probatio_nidi.c - Probationes nidorum (nidi.h): sedes ex semine,
 * anulus et ordo, iudicium loci, vastatio et reditus */
#include "latina.h"
#include "credo.h"
#include "nidi.h"
#include <math.h>

#define COPIA CXXVIII

interior b32
_solum_ad_dextram (
    vacuum* contextus,
       f32  x,
       f32  z)
{
    (vacuum)contextus;
    (vacuum)z;
    redde x > 0.0f;
}

interior b32
_nusquam (
    vacuum* contextus,
       f32  x,
       f32  z)
{
    (vacuum)contextus;
    (vacuum)x;
    (vacuum)z;
    redde FALSUM;
}

interior constans Nidus*
_invenire (
    constans Nidus* nidi,
               i32  numerus,
    constans Nidus* quem)
{
    i32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        si (   nidi[k].cella_x == quem->cella_x
            && nidi[k].cella_z == quem->cella_z)
        {
            redde &nidi[k];
        }
    }
    redde NIHIL;
}

interior vacuum
_sectio_sedes (
    CredoContextus* c)
{
     Nidi n;
     Nidi alter;
    Nidus a[COPIA];
    Nidus b[COPIA];
      i32 numerus;
      i32 alii;
      i32 communes = ZEPHYRUM;
      i32 k;

    (vacuum)c;
    nidi_incipere(&n, (i64)XLII, NIHIL);
    numerus = nidi_quaerere(&n, 0.0f, 0.0f, 0.0f, 200.0f, NIHIL, NIHIL,
        a, COPIA);

    CREDO_GRADUS("pars cellarum circa dimidiam nidum habet");
    /* pi * 200^2 / 48^2 = 54 cellae; pars 0.55 */
    CREDO_VERUM (numerus > XV && numerus < XLV);
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        CREDO_VERUM (a[k].numerus >= I && a[k].numerus <= III);
        CREDO_VERUM (a[k].distantia <= 200.0f);
        CREDO_VERUM (k == ZEPHYRUM
            || a[k - I].distantia <= a[k].distantia);
        CREDO_VERUM ((s32)floor((f64)(a[k].x / 48.0f)) == a[k].cella_x);
        CREDO_VERUM ((s32)floor((f64)(a[k].z / 48.0f)) == a[k].cella_z);
    }

    CREDO_GRADUS("ex alio loco rogati iidem eisdem locis sunt");
    alii = nidi_quaerere(&n, 90.0f, -40.0f, 0.0f, 200.0f, NIHIL, NIHIL,
        b, COPIA);
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        constans Nidus* idem = _invenire(b, alii, &a[k]);

        si (idem)
        {
            communes++;
            CREDO_VERUM (idem->x == a[k].x && idem->z == a[k].z);
            CREDO_AEQUALIS_I32 (idem->numerus, a[k].numerus);
        }
    }
    CREDO_VERUM (communes > V);

    CREDO_GRADUS("semen aliud: loca alia");
    nidi_incipere(&alter, (i64)XLIII, NIHIL);
    alii = nidi_quaerere(&alter, 0.0f, 0.0f, 0.0f, 200.0f, NIHIL, NIHIL,
        b, COPIA);
    CREDO_VERUM (alii > ZEPHYRUM);
    CREDO_VERUM (b[ZEPHYRUM].x != a[ZEPHYRUM].x);
}

interior vacuum
_sectio_anulus (
    CredoContextus* c)
{
     Nidi n;
    Nidus omnes[COPIA];
    Nidus a[COPIA];
      i32 numerus;
      i32 pauci;
      i32 k;

    (vacuum)c;
    nidi_incipere(&n, (i64)VII, NIHIL);
    numerus = nidi_quaerere(&n, 10.0f, 10.0f, 0.0f, 150.0f, NIHIL,
        NIHIL, omnes, COPIA);
    CREDO_NECESSE (numerus > VI);

    CREDO_GRADUS("capacitas parva: proximi manent, ordine eodem");
    pauci = nidi_quaerere(&n, 10.0f, 10.0f, 0.0f, 150.0f, NIHIL, NIHIL,
        a, V);
    CREDO_AEQUALIS_I32 (pauci, V);
    per (k = ZEPHYRUM; k < V; k++)
    {
        CREDO_VERUM (a[k].cella_x == omnes[k].cella_x
            && a[k].cella_z == omnes[k].cella_z);
    }

    CREDO_GRADUS("propiores omittuntur");
    pauci = nidi_quaerere(&n, 10.0f, 10.0f,
        omnes[II].distantia + 0.01f, 150.0f, NIHIL, NIHIL, a, COPIA);
    CREDO_AEQUALIS_I32 (pauci, numerus - III);

    CREDO_GRADUS("iudicium loci");
    pauci = nidi_quaerere(&n, 0.0f, 0.0f, 0.0f, 150.0f,
        _solum_ad_dextram, NIHIL, a, COPIA);
    CREDO_VERUM (pauci > ZEPHYRUM);
    per (k = ZEPHYRUM; k < pauci; k++)
    {
        CREDO_VERUM (a[k].x > 0.0f);
    }
    CREDO_AEQUALIS_I32 (nidi_quaerere(&n, 0.0f, 0.0f, 0.0f, 150.0f,
        _nusquam, NIHIL, a, COPIA), ZEPHYRUM);

    CREDO_GRADUS("argumenta inania");
    CREDO_AEQUALIS_I32 (nidi_quaerere(&n, 0.0f, 0.0f, 0.0f, 0.0f,
        NIHIL, NIHIL, a, COPIA), ZEPHYRUM);
    CREDO_AEQUALIS_I32 (nidi_quaerere(NIHIL, 0.0f, 0.0f, 0.0f, 9.0f,
        NIHIL, NIHIL, a, COPIA), ZEPHYRUM);
}

interior vacuum
_sectio_vastatio (
    CredoContextus* c)
{
         Nidi n;
    NidiMores mores = nidi_mores_limacum();
        Nidus a[COPIA];
        Nidus b[COPIA];
          i32 numerus;
          i32 k;

    (vacuum)c;
    mores.mora = 10.0f;
    nidi_incipere(&n, (i64)III, &mores);
    numerus = nidi_quaerere(&n, 0.0f, 0.0f, 0.0f, 150.0f, NIHIL, NIHIL,
        a, COPIA);
    CREDO_NECESSE (numerus > II);

    CREDO_GRADUS("vastatus abest, ceteri manent");
    nidi_vastare(&n, a[I].cella_x, a[I].cella_z);
    CREDO_VERUM (nidi_vastatus(&n, a[I].cella_x, a[I].cella_z));
    CREDO_AEQUALIS_I32 (nidi_quaerere(&n, 0.0f, 0.0f, 0.0f, 150.0f,
        NIHIL, NIHIL, b, COPIA), numerus - I);
    CREDO_VERUM (_invenire(b, numerus - I, &a[I]) == NIHIL);

    CREDO_GRADUS("iterum vastatus moram renovat, locum unum tenet");
    nidi_gradi(&n, 6.0f);
    nidi_vastare(&n, a[I].cella_x, a[I].cella_z);
    nidi_gradi(&n, 6.0f);
    CREDO_VERUM (nidi_vastatus(&n, a[I].cella_x, a[I].cella_z));

    CREDO_GRADUS("post moram eodem loco redit");
    nidi_gradi(&n, 5.0f);
    CREDO_FALSUM (nidi_vastatus(&n, a[I].cella_x, a[I].cella_z));
    CREDO_AEQUALIS_I32 (nidi_quaerere(&n, 0.0f, 0.0f, 0.0f, 150.0f,
        NIHIL, NIHIL, b, COPIA), numerus);
    CREDO_VERUM (b[I].x == a[I].x && b[I].z == a[I].z);

    CREDO_GRADUS("memoria plena: vetustissimus redit");
    per (k = ZEPHYRUM; k <= NIDI_VASTATI; k++)
    {
        nidi_vastare(&n, (s32)k, M);
        nidi_gradi(&n, 0.01f);
    }
    CREDO_FALSUM (nidi_vastatus(&n, ZEPHYRUM, M));
    CREDO_VERUM (nidi_vastatus(&n, I, M));
    CREDO_VERUM (nidi_vastatus(&n, (s32)NIDI_VASTATI, M));
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "sedes", _sectio_sedes, NIHIL, NIHIL, NIHIL, NIHIL },
    { "anulum", _sectio_anulus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "vastationem", _sectio_vastatio, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("nidi", SECTIONES);
}
