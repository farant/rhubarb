/* probatio_genitor_conus_tofi.c - conus tofi: pileus in strato suo,
 * nudus humilior, collum sub pileo, plagulae mundorum. */

#include "latina.h"
#include "chorda.h"
#include "credo.h"
#include "filum.h"
#include "piscina.h"
#include "genitor_conus_tofi.h"
#include "genitor_scaena_plagula.h"
#include "genitores.h"
#include "genitores_ordinarii.h"
#include "tofus.h"
#include <math.h>
#include <string.h>

interior Piscina*
_piscina (vacuum)
{
    redde piscina_generare_dynamicum("probatio_conus_tofi",
        (memoriae_index)XVI * MXXIV * MXXIV);
}

interior vacuum
_ponere (
        GenitorPetitio* p,
    constans character* titulus,
                   f32  valor)
{
    s32 k = genitor_parametrum_invenire(genitor_conus_tofi(), titulus);

    CREDO_NECESSE (k >= ZEPHYRUM);
    CREDO_VERUM (genitor_valorem_ponere(genitor_conus_tofi(), p, k,
        valor));
}

/* craticula crassa, sine colore: probatio celeris */
interior vacuum
_petere (
    GenitorPetitio* p,
               i32  semen,
               f32  pileus)
{
    genitor_petitio_ordinaria(genitor_conus_tofi(), p);
    p->semen = semen;
    _ponere(p, "cella", 0.0f);
    _ponere(p, "nutus", 0.0f);
    _ponere(p, "pileus", pileus);
    _ponere(p, "color", (f32)TOFUS_COLOR_CANUS);
}

interior Statua*
_gignere (
    constans GenitorPetitio* p,
                    Piscina* piscina)
{
    Statua* s = genitor_gignere(genitor_conus_tofi(), p, piscina);

    CREDO_NECESSE (s != NIHIL);
    redde s;
}

/* summum statuae, et radius maximus verticum inter altitudines */
interior f32
_radius_inter (
    constans Statua* s,
                f32  imum,
                f32  summum,
                f32* cacumen)
{
    f32 radius = 0.0f;
    i32 k;

    *cacumen = 0.0f;
    per (k = ZEPHYRUM; k < s->verticum; k++)
    {
        constans f32* v = s->positiones + k * III;
                 f32  r = (f32)sqrt((f64)(v[ZEPHYRUM] * v[ZEPHYRUM]
                     + v[II] * v[II]));

        *cacumen = v[I] > *cacumen ? v[I] : *cacumen;
        si (v[I] >= imum && v[I] <= summum && r > radius)
        {
            radius = r;
        }
    }
    redde radius;
}

interior vacuum
_sectio_pileus (
    CredoContextus* c)
{
    i32 semen;

    (vacuum)c;
    per (semen = I; semen <= V; semen++)
    {
        GenitorPetitio  p;
                Statua* s;
                   f32  cacumen;
                   f32  pileus;
                   f32  collum;
                   f32  pes;
               Piscina* piscina = _piscina();

        CREDO_NECESSE (piscina != NIHIL);
        /* LIV pedes = XXVII unitates: stratum pileorum */
        _petere(&p, semen, 14.0f);
        s       = _gignere(&p, piscina);
        pileus  = _radius_inter(s, 25.0f, 26.5f, &cacumen);
        CREDO_VERUM (cacumen > 26.3f && cacumen < 28.6f);
        collum  = _radius_inter(s, 21.2f, 22.0f, &cacumen);
        pes     = _radius_inter(s, 0.0f, 1.0f, &cacumen);
        CREDO_VERUM (pileus > collum);
        CREDO_VERUM (pes > collum * 1.8f);
        CREDO_VERUM (pes < 11.5f);
        /* nudus: humilior et acutus (6.1.9) */
        _petere(&p, semen, 0.0f);
        s = _gignere(&p, piscina);
        (vacuum)_radius_inter(s, 0.0f, 1.0f, &cacumen);
        CREDO_VERUM (cacumen > 18.0f && cacumen < 24.5f);
        CREDO_VERUM (_radius_inter(s, cacumen - 1.0f, cacumen, &pes)
            < 2.0f);
        piscina_destruere(piscina);
    }
}

interior vacuum
_sectio_eadem (
    CredoContextus* c)
{
     GenitorPetitio  p;
    constans Statua* a;
    constans Statua* b;
    constans Statua* d;
            Piscina* piscina = _piscina();

    (vacuum)c;
    CREDO_NECESSE (piscina != NIHIL);
    _petere(&p, III, 12.0f);
    _ponere(&p, "cacumina", 3.0f);
    a = _gignere(&p, piscina);
    b = _gignere(&p, piscina);
    CREDO_VERUM (a->verticum == b->verticum
        && memcmp(a->positiones, b->positiones,
            (memoriae_index)a->verticum * III * magnitudo(f32))
            == ZEPHYRUM);
    /* color formam non mutat; pondera in [0, 1] */
    _ponere(&p, "color", (f32)TOFUS_COLOR_LACTEUS);
    d = _gignere(&p, piscina);
    CREDO_AEQUALIS_I32 (a->materiarum, I);
    /* texturae II, colores IV */
    CREDO_AEQUALIS_I32 (d->materiarum, VI);
    CREDO_AEQUALIS_I32 (d->indicum, a->indicum);
    CREDO_NECESSE (d->coordinatae != NIHIL);
    {
        b32 bene = VERUM;
        i32 k;

        per (k = ZEPHYRUM; k < d->verticum * II; k++)
        {
            bene = bene && d->coordinatae[k] >= 0.0f
                && d->coordinatae[k] <= 1.0f;
        }
        CREDO_VERUM (bene);
    }
    piscina_destruere(piscina);
}

/* fines parametrorum: res semper nascitur */
interior vacuum
_sectio_fines (
    CredoContextus* c)
{
    constans Genitor* g        = genitor_conus_tofi();
                 i32  numerus  = genitor_parametra_numerus(g);
      GenitorPetitio  p;
                 i32  finis;
                 i32  k;

    (vacuum)c;
    per (finis = ZEPHYRUM; finis < II; finis++)
    {
        Piscina* piscina = _piscina();

        CREDO_NECESSE (piscina != NIHIL);
        genitor_petitio_ordinaria(g, &p);
        per (k = ZEPHYRUM; k < numerus; k++)
        {
            constans GenitorParametrum* q = genitor_parametrum(g, k);

            p.valores[k] = finis ? q->maximum : q->minimum;
        }
        _ponere(&p, "cella", 0.0f);
        (vacuum)_gignere(&p, piscina);
        piscina_destruere(piscina);
    }
}

interior vacuum
_sectio_mundi (
    CredoContextus* c)
{
    hic_manens constans character* constans VIAE[II] = {
        "genitores/conus_tofi/mundi/conus_tofi.stml",
        "genitores/conus_tofi/mundi/quattuor_coni.stml"
    };
    hic_manens constans i32  RES[II] = { I, IV };
       GenitorScaenaPlagula  plagula;
                  Genitores  index;
                        i32  k;
                    Piscina* piscina = _piscina();

    (vacuum)c;
    CREDO_NECESSE (piscina != NIHIL);
    genitores_initiare(&index);
    CREDO_VERUM (genitores_ordinarios_addere(&index));
    CREDO_VERUM (genitores_invenire(&index, "conus_tofi")
        == genitor_conus_tofi());
    per (k = ZEPHYRUM; k < II; k++)
    {
        chorda textus = filum_legere_totum(VIAE[k], piscina);

        CREDO_NECESSE (textus.mensura > ZEPHYRUM);
        CREDO_VERUM (genitor_scaena_plagula_legere(&index, textus,
            piscina, NIHIL, NIHIL, &plagula));
        CREDO_AEQUALIS_I32 (plagula.descriptio.regularum, RES[k]);
    }
    piscina_destruere(piscina);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "pileus", _sectio_pileus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "eadem", _sectio_eadem, NIHIL, NIHIL, NIHIL, NIHIL },
    { "fines", _sectio_fines, NIHIL, NIHIL, NIHIL, NIHIL },
    { "mundi", _sectio_mundi, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("genitor_conus_tofi", SECTIONES);
}
