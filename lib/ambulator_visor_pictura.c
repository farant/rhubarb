/* ambulator_visor_pictura.c - vide ambulator_visor_pictura.h */

#include "ambulator_visor_pictura.h"
#include "harena_elementa_pictura.h"
#include "harena_iactus_pictura.h"
#include "heros_sagittarius.h"
#include <math.h>
#include <string.h>

#define MAGNA            1.5f      /* area quae late rumpitur */
/* radius glandis per distantiam ab oculo: aura elementorum quater
 * latior est */
#define CORPORIS_PARS    0.07f

/* color mandati: a<<24 | b<<16 | g<<8 | r */
#define SIGNI_LIMBUS     0xC0100C0A
#define SIGNI_ALBUM      0xFFF4F8FA
#define SIGNI_RUBRUM     0xFF3C40F0
#define SIGNI_FUSCUM     0xFF98A0A4
#define COPIAE_PLENUM    0xFF46B4F0
#define COPIAE_VACUUM    0xB0302824
#define SIGNI_LONGUM     VI        /* pixela */
#define SIGNI_CRASSUM    II
#define SIGNI_HIATUS     V
#define SIGNI_PATENS     VI        /* additur post iactum */
#define COPIAE_LATUM     X
#define COPIAE_ALTUM     IV
#define COPIAE_SPATIUM   III
#define COPIAE_INFRA     XXII      /* sub medio */
#define TELI_PIXELUM     III
#define TELI_LATUS       XI

structura AmbulatorVisorPictura {
      HarenaIactusPictura* iactus;
    HarenaElementaPictura* elementa;
             HarenaIactus  visus;     /* exemplar, corporibus coactis */
         HerosSagittarius  sagittarius;
};

AmbulatorVisorPictura*
ambulator_visor_pictura_creare (
    Piscina* piscina)
{
    AmbulatorVisorPictura* p = (AmbulatorVisorPictura*)
        piscina_allocare_ordinatum(piscina, magnitudo(*p), VIII);

    si (!p)
    {
        redde NIHIL;
    }
    memset(p, ZEPHYRUM, magnitudo(*p));
    p->iactus    = harena_iactus_pictura_creare(piscina);
    p->elementa  = harena_elementa_pictura_creare(piscina);
    redde p->iactus && p->elementa ? p : NIHIL;
}


/* ==================================================
 * Frusta
 * ================================================== */

interior vacuum
_iactum_ornare (
    constans MissiliaEventus* e,
       AmbulatorPugnaPictura* f)
{
    b32 magna = e->vis > MAGNA;

    commutatio (e->genus)
    {
        casus MISSILIA_EVENTUS_RUMPITUR:
            ambulator_pugna_picturam_spargere(f,
                AMBULATOR_FRUSTUM_SCINTILLAE, e->x, e->y + 0.2f, e->z,
                magna ? XVI : VIII, magna ? 8.0f : 5.5f,
                magna ? 0.24f : 0.17f, 0.35f);
            ambulator_pugna_picturam_spargere(f,
                AMBULATOR_FRUSTUM_PULVERIS, e->x, e->y + 0.1f, e->z,
                magna ? X : IV, magna ? 4.0f : 2.0f,
                magna ? 0.6f : 0.4f, 0.45f);
            frange;
        casus MISSILIA_EVENTUS_RESILIT:
        casus MISSILIA_EVENTUS_RECIPITUR:
            ambulator_pugna_picturam_spargere(f,
                AMBULATOR_FRUSTUM_SCINTILLAE, e->x, e->y + 0.2f, e->z,
                IV, 3.5f, 0.12f, 0.25f);
            frange;
        casus MISSILIA_EVENTUS_GERMINAT:
        casus MISSILIA_EVENTUS_MARCESCIT:
            ambulator_pugna_picturam_spargere(f,
                AMBULATOR_FRUSTUM_FOLII, e->x, e->y + 0.3f, e->z, X,
                3.4f, 0.16f, 0.6f);
            frange;
        casus MISSILIA_EVENTUS_IACTUM:
        casus MISSILIA_EVENTUUM_GENERA:
        ordinarius:
            frange;
    }
}

/* quid eventus elementi spargat */
hic_manens constans structura {
    PugnaElementaEventusGenus eventus;
             AmbulatorFrustum genus;
                          i32 numerus;
                          f32 celeritas;
                          f32 mensura;
                          f32 vita;
} ELEMENTORUM[] = {
    { PUGNA_ELEMENTA_EVENTUS_RIGET, AMBULATOR_FRUSTUM_GLACIEI, X, 3.0f,
      0.14f, 0.45f },
    { PUGNA_ELEMENTA_EVENTUS_FRANGITUR, AMBULATOR_FRUSTUM_GLACIEI,
      XXVIII, 8.5f, 0.26f, 0.8f },
    { PUGNA_ELEMENTA_EVENTUS_FRANGITUR, AMBULATOR_FRUSTUM_STELLAE, X,
      7.0f, 0.2f, 0.25f },
    { PUGNA_ELEMENTA_EVENTUS_SOLVITUR, AMBULATOR_FRUSTUM_GLACIEI, VIII,
      2.4f, 0.14f, 0.5f },
    { PUGNA_ELEMENTA_EVENTUS_ACCENDITUR, AMBULATOR_FRUSTUM_FLAMMAE, XII,
      4.0f, 0.26f, 0.5f },
    { PUGNA_ELEMENTA_EVENTUS_EXSTINGUITUR, AMBULATOR_FRUSTUM_PULVERIS,
      VI, 3.0f, 0.4f, 0.7f },
    { PUGNA_ELEMENTA_EVENTUS_VAPOR, AMBULATOR_FRUSTUM_PULVERIS, XXII,
      9.0f, 0.75f, 0.9f },
    { PUGNA_ELEMENTA_EVENTUS_FLAGRAT, AMBULATOR_FRUSTUM_FLAMMAE, XXXII,
      11.0f, 0.42f, 0.6f },
    { PUGNA_ELEMENTA_EVENTUS_FLAGRAT, AMBULATOR_FRUSTUM_PULVERIS, X,
      5.0f, 0.7f, 0.7f },
    { PUGNA_ELEMENTA_EVENTUS_FULMEN, AMBULATOR_FRUSTUM_FULGORIS, VIII,
      6.0f, 0.18f, 0.35f }
};

vacuum
ambulator_visor_picturam_gradui (
      AmbulatorVisorPictura* p,
    constans AmbulatorVisor* v,
      AmbulatorPugnaPictura* frusta)
{
    constans PugnaElementa* e = &v->elementa.leges;
                       i32  k;
                       i32  j;

    (vacuum)p;
    per (k = ZEPHYRUM; k < v->iactus.missilia.eventuum; k++)
    {
        _iactum_ornare(&v->iactus.missilia.eventus[k], frusta);
    }
    per (k = ZEPHYRUM; k < e->eventuum; k++)
    {
        constans PugnaElementaEventus* q = &e->eventus[k];

        per (j = ZEPHYRUM; j < (i32)(magnitudo(ELEMENTORUM)
            / magnitudo(ELEMENTORUM[ZEPHYRUM])); j++)
        {
            si (ELEMENTORUM[j].eventus == q->genus)
            {
                ambulator_pugna_picturam_spargere(frusta,
                    ELEMENTORUM[j].genus, q->x, q->y + 0.3f, q->z,
                    ELEMENTORUM[j].numerus, ELEMENTORUM[j].celeritas,
                    ELEMENTORUM[j].mensura, ELEMENTORUM[j].vita);
            }
        }
    }
}

f32
ambulator_visor_corpus (
    f32 corpus,
    f32 distantia,
    f32 via)
{
    f32 summum = CORPORIS_PARS * distantia;

    redde corpus > summum ? corpus + (summum - corpus) * via : corpus;
}

vacuum
ambulator_visor_personam (
      AmbulatorVisorPictura* p,
    constans AmbulatorVisor* v,
             constans Pugna* pugna,
                        f32  pars,
               StatuaLocata* locata)
{
           f32 mundi = ((f32)pugna->passus - 1.0f + pars) * PUGNA_DT;
    HerosArcus arcus;

    harena_iactus_picturam_figurae(p->iactus, ZEPHYRUM, locata->statua,
        (f32)sqrt((f64)(locata->locatio.e[IV] * locata->locatio.e[IV]
        + locata->locatio.e[V] * locata->locatio.e[V]
        + locata->locatio.e[VI] * locata->locatio.e[VI])));
    arcus = harena_iactus_arcum_invenire(p->iactus, &v->iactus,
        ZEPHYRUM, mundi);
    si (pugna->athletae[ZEPHYRUM].actus != PUGNA_LIBER)
    {
        arcus.intentus  = FALSUM;
        arcus.tendit    = FALSUM;
    }
    heros_sagittarium_locare(&p->sagittarius, &arcus, mundi, locata);
}

vacuum
ambulator_visor_locare (
      AmbulatorVisorPictura* p,
    constans AmbulatorVisor* v,
             constans Pugna* pugna,
              StatuaLocatae* index,
         StereometriaVector  oculus,
                        f32  pars)
{
    f32 mundi = ((f32)pugna->passus - 1.0f + pars) * PUGNA_DT;
    i32 k;

    p->visus = v->iactus;
    per (k = ZEPHYRUM; k < MISSILIA_MAXIMA; k++)
    {
        Missile* m = &p->visus.missilia.volantia[k];

        si (m->adest)
        {
            f32 x = m->x - oculus.x;
            f32 y = m->y - oculus.y;
            f32 z = m->z - oculus.z;

            m->forma.campi[IACTUS_CORPUS] = ambulator_visor_corpus(
                m->forma.campi[IACTUS_CORPUS], (f32)sqrt((f64)(x * x
                    + y * y + z * z)), v->via);
        }
    }
    harena_iactus_locare(p->iactus, &p->visus, index, mundi);
    harena_elementa_locare(p->elementa, &v->elementa, NIHIL,
        &p->visus.missilia, pugna, index, mundi, pars);
}


/* ==================================================
 * Signum
 * ================================================== */

interior vacuum
_capsam (
    Mandata* md,
        s32  x,
        s32  y,
        s32  latitudo,
        s32  altitudo,
        i32  color)
{
    ColorMandati c;
           Fines f;

    si (latitudo <= ZEPHYRUM || altitudo <= ZEPHYRUM)
    {
        redde;
    }
    f.x         = x;
    f.y         = y;
    f.latitudo  = latitudo;
    f.altitudo  = altitudo;
    c.genus     = COLOR_MANDATI_RGBA;
    c.valor     = color;
    mandata_rectangulum(md, f, c, VERUM);
}

interior vacuum
_capsam_limbo (
    Mandata* md,
        s32  x,
        s32  y,
        s32  latitudo,
        s32  altitudo,
        i32  color)
{
    _capsam(md, x - I, y - I, latitudo + II, altitudo + II,
        SIGNI_LIMBUS);
    _capsam(md, x, y, latitudo, altitudo, color);
}

/* figura ex pixelis: '#' primum, '+' secundum colorem habet */
interior vacuum
_telum_pingere (
    Mandata* md,
      Telum  telum,
        s32  x,
        s32  y)
{
    hic_manens constans character* constans FORMAE[II][TELI_LATUS] = {
        { ".....#.....", "....##.....", "..#######..", ".#########.",
          "###########", "###########", ".+++++++++.", ".+++++++++.",
          "..+++++++..", "...+++++...", "....+++...." },
        { "+###.......", "+..##......", "+....##....", "+.....##...",
          "+......##..", "++++++++++#", "+......##..", "+.....##...",
          "+....##....", "+..##......", "+###......." }
    };
    hic_manens constans i32 COLORES[II][II] = {
        { 0xFF2C4E78, 0xFF3C8CD2 }, { 0xFF3C6EAA, 0xFFE6E6E6 }
    };
    i32 genus = telum == TELUM_ARCUS ? I : ZEPHYRUM;
    s32 j;
    s32 k;
    s32 a;

    per (j = ZEPHYRUM; j < TELI_LATUS; j++)
    {
        constans character* linea = FORMAE[genus][j];

        per (k = ZEPHYRUM; k < TELI_LATUS; k = a)
        {
            per (a = k + I; a < TELI_LATUS && linea[a] == linea[k]; a++)
            {
            }
            si (linea[k] != '.')
            {
                _capsam(md, x + k * TELI_PIXELUM, y + j * TELI_PIXELUM,
                    (a - k) * TELI_PIXELUM, TELI_PIXELUM,
                    COLORES[genus][linea[k] == '#' ? ZEPHYRUM : I]);
            }
        }
    }
}

interior vacuum
_copiam_pingere (
    constans AmbulatorVisor* v,
                    Mandata* md,
                        s32  medium,
                        s32  y)
{
    s32 copia  = (s32)v->iactus.copia;
    s32 latum  = copia * (COPIAE_LATUM + COPIAE_SPATIUM)
        - COPIAE_SPATIUM;
    s32 x      = medium - latum / II;
    s32 k;

    si (v->manus.telum == TELUM_ARCUS)
    {
        s32 tensum = (s32)(v->manus.tensio * 36.0f + 0.5f);

        si (tensum > ZEPHYRUM)
        {
            _capsam_limbo(md, medium - XVIII, y, XXXVI, COPIAE_ALTUM,
                COPIAE_VACUUM);
            _capsam(md, medium - XVIII, y, tensum, COPIAE_ALTUM,
                v->manus.tensio >= 1.0f ? COPIAE_PLENUM : SIGNI_ALBUM);
        }
        redde;
    }
    per (k = ZEPHYRUM; k < copia; k++)
    {
        s32 plenum = k < v->manus.glandes ? COPIAE_LATUM
            : (k == v->manus.glandes
            ? (s32)(v->manus.refectio * (f32)COPIAE_LATUM) : ZEPHYRUM);

        _capsam_limbo(md, x, y, COPIAE_LATUM, COPIAE_ALTUM,
            COPIAE_VACUUM);
        _capsam(md, x, y, plenum, COPIAE_ALTUM,
            plenum == COPIAE_LATUM ? COPIAE_PLENUM : SIGNI_FUSCUM);
        x += COPIAE_LATUM + COPIAE_SPATIUM;
    }
}

vacuum
ambulator_visor_signum_pingere (
    constans AmbulatorVisor* v,
                    Mandata* md,
                        s32  x,
                        s32  y,
                        s32  latitudo,
                        s32  altitudo)
{
    s32 medium_x = x + latitudo / II;
    s32 medium_y = y + altitudo / II;
    s32 hiatus;
    i32 color;

    si (!v->promptum)
    {
        redde;
    }
    _telum_pingere(md, v->manus.telum, x + latitudo
        - TELI_LATUS * TELI_PIXELUM - XX, y + altitudo
        - TELI_LATUS * TELI_PIXELUM - XX);
    si (!v->agitur || !v->meta.valet)
    {
        redde;
    }
    color   = !v->meta.attingitur ? SIGNI_FUSCUM
        : (v->meta.creatura != PUGNA_NEMO ? SIGNI_RUBRUM : SIGNI_ALBUM);
    hiatus  = SIGNI_HIATUS + (s32)(v->vultus * (f32)SIGNI_PATENS * 2.0f)
        - (s32)(v->manus.tensio * 3.0f);
    _capsam_limbo(md, medium_x - I, medium_y - I, II, II, color);
    _capsam_limbo(md, medium_x - hiatus - SIGNI_LONGUM, medium_y - I,
        SIGNI_LONGUM, SIGNI_CRASSUM, color);
    _capsam_limbo(md, medium_x + hiatus, medium_y - I, SIGNI_LONGUM,
        SIGNI_CRASSUM, color);
    _capsam_limbo(md, medium_x - I, medium_y - hiatus - SIGNI_LONGUM,
        SIGNI_CRASSUM, SIGNI_LONGUM, color);
    _capsam_limbo(md, medium_x - I, medium_y + hiatus, SIGNI_CRASSUM,
        SIGNI_LONGUM, color);
    _copiam_pingere(v, md, medium_x, medium_y + COPIAE_INFRA);
}
