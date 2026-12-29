/* probatio_arcus.c - arcus tenditur et mittit; sagittae recta volant,
 * transeunt, trahunt, affigunt, resiliunt, finduntur, pluunt */

#include "latina.h"
#include "arcus.h"
#include "credo.h"
#include "iactus.h"
#include "missilia.h"
#include "pugna_mores.h"
#include "telum.h"
#include <stdio.h>
#include <string.h>

#define V_(modus)  IACTUS_VEXILLUM(modus)
#define VITA       M

nomen structura {
         Pugna p;
    PugnaMores m;
      Missilia s;
           i32 eventa[MISSILIA_EVENTUUM_GENERA];
           i32 plurimae;
} Ludus;

interior vacuum
_incipere (
    Ludus* l)
{
    memset(l, ZEPHYRUM, magnitudo(*l));
    l->m = pugna_mores_ordinarii();
    pugna_incipere(&l->p, &l->m, 30.0f, 30.0f, I, VII);
    l->p.undae_mora = 1.0e9f;
    missilia_incipere(&l->s);
}

interior i32
_limacem (
    Ludus* l,
      f32  x,
      f32  z)
{
    i32 k = pugna_creaturam_addere(&l->p, &l->m, PUGNA_LIMAX, 1.0f, x,
        z);

    l->p.creaturae[k].vita   = VITA;
    l->p.creaturae[k].motus  = PUGNA_DOLET;
    redde k;
}

interior s32
_vulnera (
    constans Ludus* l,
               i32  k)
{
    redde (s32)VITA - l->p.creaturae[k].vita;
}

interior vacuum
_gradus (
    Ludus* l,
      i32  numerus)
{
    i32 k;
    i32 j;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        i32 volantia = ZEPHYRUM;

        missilia_gradi(&l->s, &l->p, &l->m, PUGNA_DT);
        per (j = ZEPHYRUM; j < l->s.eventuum; j++)
        {
            l->eventa[l->s.eventus[j].genus]++;
        }
        missilia_eventus_vacare(&l->s);
        per (j = ZEPHYRUM; j < MISSILIA_MAXIMA; j++)
        {
            volantia += l->s.volantia[j].adest ? I : ZEPHYRUM;
        }
        l->plurimae = volantia > l->plurimae ? volantia : l->plurimae;
    }
}

/* ex origine versus +x, arcu pleno */
interior vacuum
_mittere (
    Ludus* l,
      i32  modi)
{
    IactusForma f = telum_forma(TELUM_ARCUS, modi);

    (vacuum)missilia_iacere(&l->s, &f, ZEPHYRUM, 0.0f, MISSILIA_MANUS,
        0.0f, 0.0f, 1.0f, 0.0f);
}

interior vacuum
_sectio_manus (
    CredoContextus* c)
{
     TelumMores m = telum_mores_ordinarii();
     TelumManus h;
    IactusForma f = telum_forma(TELUM_ARCUS, ZEPHYRUM);
    IactusForma e;
            i32 k;
            i32 iacta;

    (vacuum)c;
    memset(&h, ZEPHYRUM, magnitudo(h));
    telum_manum_implere(&h, &m);
    telum_mutare(&h, TELUM_ARCUS);
    CREDO_GRADUS("arcus tentus non mittit, solutus semel mittit");
    per (k = ZEPHYRUM; k < LX; k++)
    {
        CREDO_FALSUM(telum_manum_gradi(&h, &m, &f, VERUM, PUGNA_DT,
            &e));
    }
    CREDO_VERUM(h.tensio >= 1.0f);
    CREDO_VERUM(telum_manum_gradi(&h, &m, &f, FALSUM, PUGNA_DT, &e));
    CREDO_VERUM(e.campi[IACTUS_PORTATA] == f.campi[IACTUS_PORTATA]);
    CREDO_AEQUALIS_I32(iactus_numerus(&e, IACTUS_DAMNUM), II);
    CREDO_FALSUM(telum_manum_gradi(&h, &m, &f, FALSUM, PUGNA_DT, &e));

    CREDO_GRADUS("ictus brevis debilem mittit");
    per (k = ZEPHYRUM; k < XX; k++)
    {
        (vacuum)telum_manum_gradi(&h, &m, &f, FALSUM, PUGNA_DT, &e);
    }
    CREDO_FALSUM(telum_manum_gradi(&h, &m, &f, VERUM, PUGNA_DT, &e));
    CREDO_VERUM(telum_manum_gradi(&h, &m, &f, FALSUM, PUGNA_DT, &e));
    CREDO_VERUM(e.campi[IACTUS_PORTATA] < f.campi[IACTUS_PORTATA]
        * 0.6f);
    CREDO_AEQUALIS_I32(iactus_numerus(&e, IACTUS_DAMNUM), I);

    CREDO_GRADUS("telum mutatum quod tendebatur remittit");
    per (k = ZEPHYRUM; k < XX; k++)
    {
        (vacuum)telum_manum_gradi(&h, &m, &f, k > X, PUGNA_DT, &e);
    }
    CREDO_VERUM(h.tensio > 0.0f);
    telum_mutare(&h, TELUM_GLANS);
    telum_mutare(&h, TELUM_ARCUS);
    CREDO_FALSUM(telum_manum_gradi(&h, &m, &f, FALSUM, PUGNA_DT, &e));

    CREDO_GRADUS("Triple shot: tres deinceps; Quick draw: citius");
    f = telum_forma(TELUM_ARCUS, V_(ARCUS_TENDE)
        | V_(ARCUS_TERNA));
    iacta = ZEPHYRUM;
    per (k = ZEPHYRUM; k < XX; k++)
    {
        (vacuum)telum_manum_gradi(&h, &m, &f, VERUM, PUGNA_DT, &e);
    }
    CREDO_VERUM(h.tensio >= 1.0f);
    per (k = ZEPHYRUM; k < XL; k++)
    {
        iacta += telum_manum_gradi(&h, &m, &f, FALSUM, PUGNA_DT, &e) ? I
            : ZEPHYRUM;
    }
    CREDO_AEQUALIS_I32(iacta, III);

    CREDO_GRADUS("Ballista arcu pleno solo ingens est");
    f = telum_forma(TELUM_ARCUS, V_(ARCUS_TRABS));
    e = telum_tensa(&f, 0.9f);
    CREDO_VERUM(e.campi[IACTUS_CORPUS] == f.campi[IACTUS_CORPUS]);
    e = telum_tensa(&f, 1.0f);
    CREDO_VERUM(e.campi[IACTUS_CORPUS] > f.campi[IACTUS_CORPUS] * 3.0f);

    CREDO_GRADUS("glans ut antea: tenta iacitur, copia finitur");
    memset(&h, ZEPHYRUM, magnitudo(h));
    telum_manum_implere(&h, &m);
    f      = telum_forma(TELUM_GLANS, ZEPHYRUM);
    iacta  = ZEPHYRUM;
    per (k = ZEPHYRUM; k < LX; k++)
    {
        iacta += telum_manum_gradi(&h, &m, &f, VERUM, PUGNA_DT, &e) ? I
            : ZEPHYRUM;
    }
    CREDO_AEQUALIS_I32(iacta, III);
}

interior vacuum
_sectio_volatus (
    CredoContextus* c)
{
    Ludus l;
      i32 prima;
      i32 altera;
      i32 tertia;

    (vacuum)c;
    CREDO_GRADUS("sagitta simplex primam ferit, alteram non attingit");
    _incipere(&l);
    prima   = _limacem(&l, 5.0f, 0.0f);
    altera  = _limacem(&l, 8.0f, 0.0f);
    _mittere(&l, ZEPHYRUM);
    _gradus(&l, LX);
    CREDO_AEQUALIS_S32(_vulnera(&l, prima), II);
    CREDO_AEQUALIS_S32(_vulnera(&l, altera), ZEPHYRUM);

    CREDO_GRADUS("Pierce: omnes in linea, semel quamque");
    _incipere(&l);
    prima   = _limacem(&l, 4.0f, 0.0f);
    altera  = _limacem(&l, 6.0f, 0.2f);
    tertia  = _limacem(&l, 6.0f, 3.0f);
    _mittere(&l, V_(ARCUS_TRANSI));
    _gradus(&l, LX);
    CREDO_AEQUALIS_S32(_vulnera(&l, prima), II);
    CREDO_AEQUALIS_S32(_vulnera(&l, altera), II);
    CREDO_AEQUALIS_S32(_vulnera(&l, tertia), ZEPHYRUM);

    CREDO_GRADUS("portata finem facit");
    _incipere(&l);
    prima                   = _limacem(&l, 14.9f, 0.0f);
    l.p.creaturae[prima].x  = 16.5f;
    _mittere(&l, ZEPHYRUM);
    _gradus(&l, LX);
    CREDO_AEQUALIS_S32(_vulnera(&l, prima), ZEPHYRUM);

    CREDO_GRADUS("missilia_dirigere: sursum supra caput volat");
    _incipere(&l);
    prima = _limacem(&l, 6.0f, 0.0f);
    {
        IactusForma f = telum_forma(TELUM_ARCUS, ZEPHYRUM);

        CREDO_VERUM(missilia_dirigere(&l.s, &f, ZEPHYRUM, 0.0f,
            MISSILIA_MANUS, 0.0f, 0.8f, 0.6f, 0.0f));
        _gradus(&l, LX);
        CREDO_AEQUALIS_S32(_vulnera(&l, prima), ZEPHYRUM);
        /* deorsum in eam */
        CREDO_VERUM(missilia_dirigere(&l.s, &f, ZEPHYRUM, 0.0f, 5.1f,
            0.0f, 0.8f, -0.6f, 0.0f));
        _gradus(&l, LX);
        CREDO_AEQUALIS_S32(_vulnera(&l, prima), II);
    }
}

interior vacuum
_sectio_modi (
    CredoContextus* c)
{
    Ludus l;
      i32 prima;
      i32 altera;
      i32 k;
      f32 locus;

    (vacuum)c;
    CREDO_GRADUS("Skewer: omnes secum ad murum fert");
    _incipere(&l);
    prima   = _limacem(&l, 4.0f, 0.0f);
    altera  = _limacem(&l, 6.0f, 0.0f);
    _mittere(&l, V_(ARCUS_TRANSI) | V_(ARCUS_TRAHE));
    _gradus(&l, LX);
    CREDO_VERUM(l.p.creaturae[prima].x > 12.0f);
    CREDO_VERUM(l.p.creaturae[altera].x > 12.0f);
    CREDO_AEQUALIS_I32(l.eventa[MISSILIA_EVENTUS_FIGITUR], ZEPHYRUM);

    CREDO_GRADUS("Nail: muro affixa tres secundas haeret");
    _incipere(&l);
    prima = _limacem(&l, 6.0f, 0.0f);
    _mittere(&l, V_(ARCUS_TRANSI) | V_(ARCUS_TRAHE) | V_(ARCUS_FIGE));
    _gradus(&l, LX);
    CREDO_AEQUALIS_I32(l.eventa[MISSILIA_EVENTUS_FIGITUR], I);
    CREDO_AEQUALIS_S32(_vulnera(&l, prima), III);
    locus                   = l.p.creaturae[prima].x;
    l.p.creaturae[prima].x  -= 0.4f;
    _gradus(&l, I);
    CREDO_VERUM(l.p.creaturae[prima].x > locus - 0.1f);
    _gradus(&l, CC);
    l.p.creaturae[prima].x = 5.0f;
    _gradus(&l, I);
    CREDO_VERUM(l.p.creaturae[prima].x < 5.1f);

    CREDO_GRADUS("Twin et Fan");
    _incipere(&l);
    prima   = _limacem(&l, 5.0f, 0.0f);
    _mittere(&l, V_(ARCUS_GEMINA));
    _gradus(&l, LX);
    CREDO_AEQUALIS_S32(_vulnera(&l, prima), IV);
    _incipere(&l);
    _mittere(&l, V_(ARCUS_GEMINA) | V_(ARCUS_EXPANDE));
    _gradus(&l, I);
    CREDO_AEQUALIS_I32(l.plurimae, V);

    CREDO_GRADUS("Ricochet redit; Splinter numerum auget");
    _incipere(&l);
    prima = _limacem(&l, 4.0f, 0.0f);
    {
        IactusForma f = telum_forma(TELUM_ARCUS, V_(ARCUS_RESULTA));

        (vacuum)missilia_iacere(&l.s, &f, ZEPHYRUM, 8.0f,
            MISSILIA_MANUS, 0.0f, 0.0f, 1.0f, 0.0f);
    }
    _gradus(&l, LX);
    CREDO_AEQUALIS_I32(l.eventa[MISSILIA_EVENTUS_RESILIT], II);
    CREDO_AEQUALIS_S32(_vulnera(&l, prima), II);
    _incipere(&l);
    prima   = _limacem(&l, 5.0f, 0.0f);
    altera  = _limacem(&l, 4.0f, 4.0f);
    _mittere(&l, V_(ARCUS_RESULTA));
    _gradus(&l, XX);
    CREDO_AEQUALIS_S32(_vulnera(&l, prima), II);
    CREDO_AEQUALIS_S32(_vulnera(&l, altera), II);
    _incipere(&l);
    {
        IactusForma f = telum_forma(TELUM_ARCUS, V_(ARCUS_RESULTA)
            | V_(ARCUS_FINDE));

        (vacuum)missilia_iacere(&l.s, &f, ZEPHYRUM, 8.0f,
            MISSILIA_MANUS, 0.0f, 0.0f, 1.0f, 0.0f);
    }
    _gradus(&l, CXX);
    CREDO_VERUM(l.plurimae >= III);

    CREDO_GRADUS("Seeker: hostem a latere invenit, simplex non");
    per (k = ZEPHYRUM; k < II; k++)
    {
        _incipere(&l);
        prima = _limacem(&l, 7.0f, 1.8f);
        _mittere(&l, k ? V_(ARCUS_RESULTA) | V_(ARCUS_FINDE)
            | V_(ARCUS_QUAERE) : ZEPHYRUM);
        _gradus(&l, XXX);
        CREDO_VERUM(k ? _vulnera(&l, prima) >= (s32)II
            : _vulnera(&l, prima) == ZEPHYRUM);
    }

    CREDO_GRADUS("Arrow rain: ubi finitur octo cadunt");
    _incipere(&l);
    prima   = _limacem(&l, 5.0f, 0.0f);
    altera  = _limacem(&l, 6.1f, 0.6f);
    _mittere(&l, V_(ARCUS_GEMINA) | V_(ARCUS_EXPANDE)
        | V_(ARCUS_PLUVIA));
    _gradus(&l, CXX);
    CREDO_VERUM(l.plurimae > VIII);
    CREDO_VERUM(_vulnera(&l, altera) > ZEPHYRUM);

    CREDO_GRADUS("Firework: anulus circa finem");
    _incipere(&l);
    prima   = _limacem(&l, 5.0f, 0.0f);
    altera  = _limacem(&l, 5.0f, 2.6f);
    _mittere(&l, V_(ARCUS_IGNEA) | V_(ARCUS_VIA_IGNIS)
        | V_(ARCUS_SCINTILLAE));
    _gradus(&l, LX);
    CREDO_VERUM(l.plurimae >= VIII);
    CREDO_AEQUALIS_S32(_vulnera(&l, prima), II);
    CREDO_VERUM(_vulnera(&l, altera) > ZEPHYRUM);
}

/* modi omnes simul, hostes multi: finitur et iterum idem est */
interior vacuum
_sectio_cursus (
    CredoContextus* c)
{
    i32 signa[II];
    i32 k;
    i32 j;

    (vacuum)c;
    CREDO_GRADUS("cursus idem ad bitum; omnia tandem quiescunt");
    per (k = ZEPHYRUM; k < II; k++)
    {
        Ludus l;

        _incipere(&l);
        per (j = ZEPHYRUM; j < X; j++)
        {
            (vacuum)_limacem(&l, 3.0f + (f32)(j % V) * 2.0f, (f32)(j
                / V) * 2.0f - 1.0f);
        }
        signa[k] = ZEPHYRUM;
        per (j = ZEPHYRUM; j < XXX; j++)
        {
            _mittere(&l, V_(ARCUS_MODI) - I);
            _gradus(&l, X);
            signa[k] = signa[k] * XXXI + missilia_signatura(&l.s);
        }
        signa[k] = signa[k] * XXXI + pugna_signatura(&l.p);
        CREDO_MAIOR_I32(l.plurimae, XXX);
        _gradus(&l, DC);
        l.plurimae = ZEPHYRUM;
        _gradus(&l, I);
        CREDO_AEQUALIS_I32(l.plurimae, ZEPHYRUM);
    }
    CREDO_AEQUALIS_I32(signa[ZEPHYRUM], signa[I]);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "manus", _sectio_manus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "volatus", _sectio_volatus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "modi", _sectio_modi, NIHIL, NIHIL, NIHIL, NIHIL },
    { "cursus", _sectio_cursus, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

integer
principale (vacuum)
{
    redde credo_suitam_currere("arcus", SECTIONES);
}
