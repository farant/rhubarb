/* probatio_fauces.c - fauces in solo alto: aperire, claudere, muri
 * stantes, persona cadens, incrementum */

#include "latina.h"
#include "corpora.h"
#include "credo.h"
#include "fauces.h"
#include "opifices.h"
#include "piscina.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define ALTITUDO          3.5f
#define DT                (1.0f / 60.0f)
#define CIBI_MAXIMI       XVI
#define BITORUM_DIGESTUM  0xE0592F6Eu

nomen structura {
    CorporaMundus* mundus;
         Opifices* opifices;
           Fauces  fauces;
      FaucesCibus  cibi[CIBI_MAXIMI];
              i32  numerus;
              i32  devorati[CIBI_MAXIMI];
              i32  quot;       /* omnes huius scaenae */
              b32  bene;
} Scaena;

interior CorporaManubrium
_capsam_addere (
                Scaena* s,
  CorporaCorporisGenus  genus,
                   f32  x,
                   f32  y,
                   f32  z,
    StereometriaVector  dimidia)
{
    StereometriaVector puncta[VIII];
       CorporaConvexum convexum;
      CorporaManubrium c;
          CorporaForma forma;
          CorporaSitus situs;
                   i32 k;

    per (k = ZEPHYRUM; k < VIII; k++)
    {
        puncta[k] = stereometria_vector(
            k & I ? dimidia.x : -dimidia.x,
            k & II ? 2.0f * dimidia.y : 0.0f,
            k & IV ? dimidia.z : -dimidia.z);
    }
    CREDO_NECESSE (corpora_convexum_struere(puncta, VIII, &convexum)
        == CORPORA_CONVEXUM_BONUM);
    forma          = corpora_forma_convexum(&convexum);
    situs.positio  = stereometria_vector(x, y, z);
    situs.versio   = stereometria_quaternio_identitas();
    c              = corpora_addere(s->mundus, genus, &situs);
    CREDO_NECESSE (corpora_formam_addere(s->mundus, c, &forma, NIHIL,
        NIHIL));
    redde c;
}

interior vacuum
_cibum_addere (
    Scaena* s,
       f32  x,
       f32  y,
       f32  z,
       f32  dimidium)
{
    FaucesCibus* c = &s->cibi[s->numerus++];

    c->corpus = _capsam_addere(s, CORPORA_MOBILE, x, y, z,
        stereometria_vector(dimidium, dimidium, dimidium));
    c->extensio   = 2.5f * dimidium;
    c->volumen    = 8.0f * dimidium * dimidium * dimidium;
    c->devoratus  = FALSUM;
}

interior vacuum
_initiare (
     Scaena* s,
    Piscina* piscina,
        f32  x,
        f32  z)
{
    CorporaSoliMores  solum     = fauces_solum(ALTITUDO);
            Opifices* opifices  = s->opifices;

    memset(s, ZEPHYRUM, magnitudo(*s));
    s->opifices  = opifices;
    s->mundus    = corpora_creare(piscina, NIHIL, NIHIL);
    CREDO_NECESSE (s->mundus != NIHIL);
    CREDO_NECESSE (corpora_solum_ponere(s->mundus, &solum));
    s->bene = VERUM;
    fauces_incipere(&s->fauces, NIHIL, ALTITUDO, x, z);
}

interior vacuum
_gradi (
    Scaena* s,
       f32  x,
       f32  z,
       i32  gradus)
{
    per (; gradus > ZEPHYRUM; gradus--)
    {
        fauces_ducere(&s->fauces, x, z, DT);
        s->bene = fauces_petere(&s->fauces, s->mundus, DT) && s->bene;
        corpora_gradi(s->mundus, s->opifices);
        s->quot += fauces_devorare(&s->fauces, s->mundus, s->cibi,
            s->numerus, s->devorati);
    }
}

interior f32
_altum (
    constans Scaena* s,
                i32  k)
{
    redde corpora_situs(s->mundus, s->cibi[k].corpus).positio.y;
}

/* sub re quiescente aperitur, clauditur, nova res ibi stat */
interior i32
_sectio_aperire (
     Scaena* s,
    Piscina* piscina)
{
    CorporaNumeri n;
              f32 r;

    imprimere("--- aperire et claudere ---\n");
    _initiare(s, piscina, 0.0f, 0.0f);
    s->fauces.mores.incrementum       = 4.0f;
    s->fauces.mores.radius_initialis  = 1.0f;
    _cibum_addere(s, 0.0f, ALTITUDO, 0.0f, 0.4f);
    _cibum_addere(s, 5.0f, ALTITUDO, 0.0f, 0.4f);
    _gradi(s, 0.0f, 0.0f, LX);
    CREDO_VERUM (fauces_clausae(&s->fauces));
    CREDO_F32_PROXIMUS (_altum(s, ZEPHYRUM), ALTITUDO, 0.01f);
    CREDO_VERUM (corpora_quiescit(s->mundus, s->cibi[I].corpus));

    fauces_aperire(&s->fauces);
    _gradi(s, 0.0f, 0.0f, LX);
    _gradi(s, 0.0f, 0.0f, LX);
    CREDO_AEQUALIS_I32 (s->quot, I);
    CREDO_AEQUALIS_I32 (s->devorati[ZEPHYRUM], ZEPHYRUM);
    CREDO_VERUM (s->cibi[ZEPHYRUM].devoratus);
    CREDO_FALSUM (s->cibi[I].devoratus);
    CREDO_F32_PROXIMUS (s->fauces.volumen, 0.512f, 0.001f);
    r = (f32)sqrt(1.0 + 0.512 * 4.0 / 3.14159265);
    CREDO_F32_PROXIMUS (fauces_radius_petitus(&s->fauces), r, 0.001f);
    _gradi(s, 0.0f, 0.0f, CXX);
    CREDO_F32_PROXIMUS (s->fauces.radius, r, 0.01f);

    /* semel nuntiatum, e mundo sublatum cum clauditur */
    fauces_claudere(&s->fauces);
    _gradi(s, 0.0f, 0.0f, CXX);
    CREDO_AEQUALIS_I32 (s->quot, I);
    CREDO_VERUM (fauces_clausae(&s->fauces));
    CREDO_FALSUM (corpora_vivit(s->mundus, s->cibi[ZEPHYRUM].corpus));

    /* ibidem res nova stat; clausae fauces sub ea transeunt nec
     * excitant */
    _cibum_addere(s, 0.0f, ALTITUDO + 0.2f, 0.0f, 0.4f);
    _gradi(s, 0.0f, 0.0f, CLXXX);
    CREDO_F32_PROXIMUS (_altum(s, II), ALTITUDO, 0.01f);
    corpora_numeri(s->mundus, &n);
    CREDO_AEQUALIS_I32 (n.vigilantia, ZEPHYRUM);
    _gradi(s, 1.0f, 0.0f, CXX);
    CREDO_VERUM (s->fauces.x > 5.0f);
    corpora_numeri(s->mundus, &n);
    CREDO_AEQUALIS_I32 (n.vigilantia, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (s->quot, I);
    redde corpora_digestum(s->mundus);
}

/* clauduntur dum res in ora iacet aut per os cadit */
interior i32
_sectio_claudere (
     Scaena* s,
    Piscina* piscina)
{
    i32 mora;
    i32 k;
    i32 pessima  = ZEPHYRUM;
    i32 intus    = ZEPHYRUM;
    f32 imum     = 100.0f;
    i32 summa    = ZEPHYRUM;

    imprimere("--- claudere sub rebus ---\n");
    /* quovis momento claude: nihil haeret, nihil infra manet */
    per (mora = I; mora <= LXX; mora += III)
    {
        _initiare(s, piscina, 0.0f, 0.0f);
        s->fauces.mores.radius_initialis = 1.2f;
        _cibum_addere(s, 0.1f, ALTITUDO, 0.0f, 0.4f);
        _cibum_addere(s, 1.1f, ALTITUDO, 0.2f, 0.4f);
        _cibum_addere(s, -1.0f, ALTITUDO, -0.9f, 0.4f);
        _cibum_addere(s, 0.2f, ALTITUDO, 1.5f, 0.6f);
        _gradi(s, 0.0f, 0.0f, XXX);
        fauces_aperire(&s->fauces);
        _gradi(s, 0.0f, 0.0f, mora);
        fauces_claudere(&s->fauces);
        per (k = ZEPHYRUM; k < CD && !fauces_clausae(&s->fauces);
            k++)
        {
            _gradi(s, 0.0f, 0.0f, I);
        }
        pessima = k > pessima ? k : pessima;
        _gradi(s, 0.0f, 0.0f, CCC);
        per (k = ZEPHYRUM; k < s->numerus; k++)
        {
            si (s->cibi[k].devoratus)
            {
                intus++;
                CREDO_FALSUM (corpora_vivit(s->mundus,
                    s->cibi[k].corpus));
            }
            alioquin
            {
                f32 y = _altum(s, k);

                imum = y < imum ? y : imum;
                CREDO_VERUM (corpora_quiescit(s->mundus,
                    s->cibi[k].corpus));
            }
        }
        CREDO_VERUM (corpora_sani(s->mundus));
        summa ^= corpora_digestum(s->mundus) + mora;
    }
    imprimere("    clausura longissima %u gradus, devorati %u, imum"
        " %.4f\n", pessima, intus, (f64)(imum - ALTITUDO));
    CREDO_VERUM (intus > X);
    CREDO_VERUM (imum > ALTITUDO - 0.01f);
    CREDO_VERUM (pessima < CCC);
    redde summa;
}

/* ora dum clauditur rem iam devoratam sursum pellebat: in his duobus
 * casibus devorata rursus in solo stetit */
interior vacuum
_sectio_redeuntium (
     Scaena* s,
    Piscina* piscina)
{
    hic_manens constans i32 LOCI[II]   = { XIX, XXIV };
    hic_manens constans i32 MORAE[II]  = { XXXII, XXVIII };
                        i32 exemplum;
                        i32 k;

    imprimere("--- devoratum non redit ---\n");
    per (exemplum = ZEPHYRUM; exemplum < II; exemplum++)
    {
        _initiare(s, piscina, 0.0f, 0.0f);
        s->fauces.mores.radius_initialis = 1.2f;
        _cibum_addere(s, 0.1f + 0.004f * (f32)LOCI[exemplum], ALTITUDO,
            0.0f, 0.4f);
        _cibum_addere(s, 1.1f, ALTITUDO, 0.2f, 0.4f);
        _cibum_addere(s, -1.0f, ALTITUDO, -0.9f, 0.4f);
        _cibum_addere(s, 0.2f, ALTITUDO, 1.5f, 0.6f);
        _gradi(s, 0.0f, 0.0f, XXX);
        fauces_aperire(&s->fauces);
        _gradi(s, 0.0f, 0.0f, MORAE[exemplum]);
        fauces_claudere(&s->fauces);
        _gradi(s, 0.0f, 0.0f, DC);
        CREDO_VERUM (fauces_clausae(&s->fauces));
        CREDO_VERUM (s->cibi[ZEPHYRUM].devoratus);
        per (k = ZEPHYRUM; k < s->numerus; k++)
        {
            CREDO_VERUM (s->cibi[k].devoratus
                != corpora_vivit(s->mundus, s->cibi[k].corpus));
        }
    }
}

/* murus fixus, in eo capsa; foramen sub muro transit */
interior i32
_sectio_muri (
     Scaena* s,
    Piscina* piscina)
{
    CorporaManubrium murus;
    CorporaManubrium columna;
        CorporaSitus prior;
        CorporaSitus nunc;
        CorporaSitus columnae;

    imprimere("--- muri ---\n");
    _initiare(s, piscina, -6.0f, 0.0f);
    s->fauces.mores.radius_initialis = 1.5f;
    murus = _capsam_addere(s, CORPORA_FIXUM, 0.0f, ALTITUDO, 0.0f,
        stereometria_vector(0.2f, 1.0f, 4.0f));
    columna = _capsam_addere(s, CORPORA_FIXUM, 3.0f, ALTITUDO, 0.0f,
        stereometria_vector(0.4f, 1.0f, 0.4f));
    _cibum_addere(s, 0.0f, ALTITUDO + 2.0f, 0.0f, 0.15f);
    _cibum_addere(s, -2.0f, ALTITUDO, 0.0f, 0.3f);
    prior     = corpora_situs(s->mundus, murus);
    columnae  = corpora_situs(s->mundus, columna);
    _gradi(s, 0.0f, 0.0f, XC);
    fauces_aperire(&s->fauces);
    _gradi(s, 0.5f, 0.0f, CD);
    CREDO_VERUM (s->fauces.x > 5.0f);
    nunc = corpora_situs(s->mundus, murus);
    CREDO_AEQUALIS_I32 ((i32)memcmp(&prior, &nunc, magnitudo(nunc)),
        ZEPHYRUM);
    nunc = corpora_situs(s->mundus, columna);
    CREDO_AEQUALIS_I32 ((i32)memcmp(&columnae, &nunc,
        magnitudo(nunc)), ZEPHYRUM);
    CREDO_VERUM (corpora_vivit(s->mundus, murus));
    CREDO_FALSUM (s->cibi[ZEPHYRUM].devoratus);
    CREDO_F32_PROXIMUS (_altum(s, ZEPHYRUM), ALTITUDO + 2.0f, 0.01f);
    CREDO_VERUM (s->cibi[I].devoratus);
    redde corpora_digestum(s->mundus);
}

/* persona stat donec foramen sub ea est; deinde capsula cadit */
interior i32
_sectio_personae (
     Scaena* s,
    Piscina* piscina)
{
    StereometriaVector pedes = stereometria_vector(1.0f, ALTITUDO,
        0.3f);
    StereometriaVector motus = stereometria_vector(1.0f, 0.0f,
        0.0f);
    StereometriaVector  alta = pedes;
           FaucesCibus* cibus;
                   f32  y;
                   f32  altissima = 0.0f;
                   i32  k;

    imprimere("--- persona ---\n");
    _initiare(s, piscina, -4.0f, 0.0f);
    CREDO_FALSUM (fauces_solum_deest(&s->fauces, pedes, 0.3f));
    s->fauces.mores.radius_initialis = 1.5f;
    fauces_aperire(&s->fauces);
    per (k = ZEPHYRUM; k < CCC && !fauces_solum_deest(&s->fauces,
        pedes, 0.3f); k++)
    {
        _gradi(s, 0.6f, 0.0f, I);
    }
    CREDO_VERUM (k > XXX && k < CCC);
    /* adhuc procul ab ora: distantia radio par */
    CREDO_F32_PROXIMUS (s->fauces.x + s->fauces.radius, pedes.x, 0.2f);
    /* saliens non cadit; foramen corpore angustius neminem capit */
    alta.y = ALTITUDO + 1.0f;
    CREDO_FALSUM (fauces_solum_deest(&s->fauces, alta, 0.3f));
    CREDO_FALSUM (fauces_solum_deest(&s->fauces, pedes, 5.0f));

    cibus = &s->cibi[s->numerus++];
    cibus->corpus = fauces_personam_tradere(s->mundus, pedes,
        motus, 0.3f, 1.7f, cibus);
    CREDO_VERUM (corpora_vivit(s->mundus, cibus->corpus));
    CREDO_F32_PROXIMUS (cibus->volumen, 0.424f, 0.01f);
    CREDO_F32_PROXIMUS (corpora_velocitas(s->mundus, cibus->corpus).x,
        1.0f, 0.0001f);
    per (k = ZEPHYRUM; k < CCC && !cibus->devoratus; k++)
    {
        _gradi(s, 0.3f, 0.0f, I);
        y          = _altum(s, ZEPHYRUM) - ALTITUDO;
        altissima  = y > altissima ? y : altissima;
    }
    imprimere("    cadit per %u gradus, summum %.3f\n", k,
        (f64)altissima);
    CREDO_VERUM (cibus->devoratus);
    CREDO_VERUM (k < CL);
    CREDO_VERUM (altissima < 0.3f);
    CREDO_AEQUALIS_I32 (s->quot, I);
    CREDO_VERUM (s->bene);
    redde corpora_digestum(s->mundus);
}

s32
principale (vacuum)
{
    Piscina* piscina = piscina_generare_dynamicum("fauces",
        M * M * XVI);
         Scaena* s = (Scaena*)piscina_allocare_ordinatum(piscina,
             magnitudo(*s), VIII);
            i32 digesta[II];
            i32 k;
            b32 praeteritus;

    credo_aperire(piscina);
    memset(s, ZEPHYRUM, magnitudo(*s));
    per (k = ZEPHYRUM; k < II; k++)
    {
        s->opifices  = k ? opifices_creare(III, piscina) : NIHIL;
        digesta[k]   = _sectio_aperire(s, piscina);
        digesta[k]   = digesta[k] * XXXI + _sectio_claudere(s, piscina);
        digesta[k]   = digesta[k] * XXXI + _sectio_muri(s, piscina);
        digesta[k]   = digesta[k] * XXXI + _sectio_personae(s, piscina);
    }
    _sectio_redeuntium(s, piscina);
    opifices_destruere(s->opifices);
    imprimere("    digestum 0x%08X\n", digesta[ZEPHYRUM]);
    CREDO_AEQUALIS_I32 (digesta[I], digesta[ZEPHYRUM]);
    CREDO_AEQUALIS_I32 (digesta[ZEPHYRUM], BITORUM_DIGESTUM);
    credo_imprimere_compendium();
    praeteritus = credo_omnia_praeterierunt();
    credo_claudere();
    piscina_destruere(piscina);
    redde praeteritus ? ZEPHYRUM : I;
}
