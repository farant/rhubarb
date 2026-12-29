/* probatio_pugna_ictus.c - artes ictuum: longius, latius, plures, falces,
 * turbo, elementa, tremor; modis nullis pugna eadem manet */

#include "latina.h"
#include "credo.h"
#include "iactus.h"
#include "ictus.h"
#include "pugna.h"
#include "pugna_elementa.h"
#include "pugna_ictus.h"
#include "pugna_mores.h"
#include <string.h>

#define V_(modus)  IACTUS_VEXILLUM(modus)
#define VITA       M
#define EVENTUUM_GENERA  (PUGNA_ICTUS_EVENTUS_TONITRUS + I)

nomen structura {
            Pugna p;
       PugnaMores m;
    PugnaElementa e;
       PugnaIctus i;
              b32 figitur;       /* lusor et limaces loco stant */
              f32 locus_x[PUGNA_CREATURAE];
              f32 locus_z[PUGNA_CREATURAE];
              i32 eventa[EVENTUUM_GENERA];
              i32 vibrationes;
              i32 impressiones;
              i32 ordo_maximus;
              i32 maculae;       /* plurimae simul */
              f32 altissime;
} Ludus;

interior vacuum
_incipere (
    Ludus* l,
      i32  modi)
{
    memset(l, ZEPHYRUM, magnitudo(*l));
    l->m = pugna_mores_ordinarii();
    pugna_incipere(&l->p, &l->m, 40.0f, 40.0f, I, VII);
    l->p.undae_mora = 1.0e9f;
    pugna_elementa_incipere(&l->e);
    pugna_ictus_incipere(&l->i);
    l->i.lusores[ZEPHYRUM].modi  = modi;
    l->figitur                   = VERUM;
}

interior i32
_limacem (
    Ludus* l,
      f32  x,
      f32  z)
{
    i32 k = pugna_creaturam_addere(&l->p, &l->m, PUGNA_LIMAX, 1.0f, x,
        z);

    l->p.creaturae[k].vita  = VITA;
    l->locus_x[k]           = x;
    l->locus_z[k]           = z;
    redde k;
}

interior s32
_vulnera (
    constans Ludus* l,
               i32  k)
{
    redde (s32)VITA - l->p.creaturae[k].vita;
}

/* lusor in origine versus +x stat */
interior vacuum
_figere (
    Ludus* l)
{
    PugnaAthleta* a = &l->p.athletae[ZEPHYRUM];
             i32  k;

    a->x      = 0.0f;
    a->z      = 0.0f;
    a->tutum  = 1.0f;
    si (a->actus != PUGNA_FUGIT)
    {
        a->ante_x = 1.0f;
        a->ante_z = 0.0f;
    }
    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
        si (l->p.creaturae[k].adest)
        {
            l->p.creaturae[k].x = l->locus_x[k];
            l->p.creaturae[k].z = l->locus_z[k];
        }
    }
}

interior vacuum
_gradum (
                    Ludus* l,
    constans PugnaVoluntas* v)
{
    i32 maculae = ZEPHYRUM;
    i32 k;

    si (l->figitur)
    {
        _figere(l);
    }
    pugna_ictus_ante(&l->i, &l->p);
    pugna_gradi(&l->p, &l->m, v, PUGNA_DT);
    si (l->figitur)
    {
        _figere(l);
    }
    pugna_elementa_eventus_vacare(&l->e);
    pugna_ictus_gradi(&l->i, &l->p, &l->m, &l->e, PUGNA_DT);
    pugna_elementa_gradi(&l->e, &l->p, &l->m, PUGNA_DT);
    per (k = ZEPHYRUM; k < l->i.eventuum; k++)
    {
        l->eventa[l->i.eventus[k].genus]++;
    }
    per (k = ZEPHYRUM; k < l->p.eventuum; k++)
    {
        l->vibrationes += l->p.eventus[k].genus == PUGNA_EVENTUS_VIBRAT
            ? I : ZEPHYRUM;
        l->impressiones += l->p.eventus[k].genus
            == PUGNA_EVENTUS_IMPRIMIT ? I : ZEPHYRUM;
    }
    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
        si (   l->p.creaturae[k].adest
            && l->p.creaturae[k].y > l->altissime)
        {
            l->altissime = l->p.creaturae[k].y;
        }
    }
    per (k = ZEPHYRUM; k < PUGNA_ELEMENTA_MACULAE; k++)
    {
        maculae += l->e.maculae[k].adest ? I : ZEPHYRUM;
    }
    l->maculae = maculae > l->maculae ? maculae : l->maculae;
    si (l->p.athletae[ZEPHYRUM].ictus_ordo > l->ordo_maximus)
    {
        l->ordo_maximus = l->p.athletae[ZEPHYRUM].ictus_ordo;
    }
}

interior vacuum
_quiescere (
    Ludus* l,
      i32  numerus)
{
    PugnaVoluntas v[PUGNA_ATHLETAE];

    memset(v, ZEPHYRUM, magnitudo(v));
    per (; numerus > ZEPHYRUM; numerus--)
    {
        _gradum(l, v);
    }
}

/* bulla iterum iterumque pressa donec ictus @numerus coeperit; deinde
 * paulum exspectatur ut ille feriat */
interior vacuum
_ferire (
    Ludus* l,
      i32  numerus)
{
    PugnaVoluntas v[PUGNA_ATHLETAE];
              i32 k;

    memset(v, ZEPHYRUM, magnitudo(v));
    per (k = ZEPHYRUM; k < M && l->vibrationes < numerus; k++)
    {
        v[ZEPHYRUM].ictus = k % IV < II;
        _gradum(l, v);
    }
    _quiescere(l, XX);
}

interior vacuum
_sectio_spatium (
    CredoContextus* c)
{
    Ludus l;
      i32 k;
      i32 j;

    (vacuum)c;
    CREDO_GRADUS("numeri modorum cum arbore congruunt, tituli adsunt");
    CREDO_AEQUALIS_I32((i32)ICTUS_MODI, XXI);
    per (k = ZEPHYRUM; k < (i32)ICTUS_MODI; k++)
    {
        constans character* t = ictus_modi_titulus((IctusModus)k);
        constans character* d = ictus_modi_descriptio((IctusModus)k);

        CREDO_VERUM(t[ZEPHYRUM] != '\0');
        CREDO_AEQUALIS_I32((i32)strncmp(d, t, strlen(t)), ZEPHYRUM);
    }

    CREDO_GRADUS("longior ictus longius ferit");
    per (j = ZEPHYRUM; j < II; j++)
    {
        _incipere(&l, j ? V_(ICTUS_PORRIGE) : ZEPHYRUM);
        k = _limacem(&l, 2.9f, 0.0f);
        _ferire(&l, I);
        CREDO_AEQUALIS_S32(_vulnera(&l, k), j ? (s32)I : ZEPHYRUM);
    }

    CREDO_GRADUS("latior a latere ferit, circuitus a tergo quoque");
    per (j = ZEPHYRUM; j < II; j++)
    {
        _incipere(&l, j ? V_(ICTUS_PANDE) : ZEPHYRUM);
        k = _limacem(&l, 0.0f, 1.6f);
        _ferire(&l, I);
        CREDO_AEQUALIS_S32(_vulnera(&l, k), j ? (s32)I : ZEPHYRUM);
        _incipere(&l, j ? V_(ICTUS_ORBIS) : ZEPHYRUM);
        k = _limacem(&l, -1.6f, 0.0f);
        _ferire(&l, III);
        CREDO_VERUM((_vulnera(&l, k) > ZEPHYRUM) == (j == I));
    }
}

interior vacuum
_sectio_catena (
    CredoContextus* c)
{
    Ludus l;
      i32 modi[IV];
      i32 ultimi[IV];
      i32 numeri[II];
      i32 k;

    (vacuum)c;
    modi[ZEPHYRUM]    = ZEPHYRUM;
    modi[I]           = V_(ICTUS_ADDE);
    modi[II]          = V_(ICTUS_CREBER);
    modi[III]         = V_(ICTUS_ADDE) | V_(ICTUS_CREBER);
    ultimi[ZEPHYRUM]  = II;
    ultimi[I]         = III;
    ultimi[II]        = IV;
    ultimi[III]       = V;
    CREDO_GRADUS("catena tres, quattuor, quinque, sex ictus habet");
    per (k = ZEPHYRUM; k < IV; k++)
    {
        _incipere(&l, modi[k]);
        (vacuum)_limacem(&l, 1.4f, 0.0f);
        _ferire(&l, XIII);
        CREDO_AEQUALIS_I32(l.ordo_maximus, ultimi[k]);
    }

    CREDO_GRADUS("catena perpetua eodem tempore saepius ferit");
    per (k = ZEPHYRUM; k < II; k++)
    {
        PugnaVoluntas v[PUGNA_ATHLETAE];
                  i32 j;

        _incipere(&l, k ? V_(ICTUS_PERPETUUS) : ZEPHYRUM);
        memset(v, ZEPHYRUM, magnitudo(v));
        per (j = ZEPHYRUM; j < DC; j++)
        {
            v[ZEPHYRUM].ictus = j % IV < II;
            _gradum(&l, v);
        }
        numeri[k] = l.vibrationes;
    }
    CREDO_MAIOR_I32(numeri[I], numeri[ZEPHYRUM]);
}

interior vacuum
_sectio_finis (
    CredoContextus* c)
{
    Ludus l;
      f32 altum[II];
      i32 k;
      i32 j;

    (vacuum)c;
    CREDO_GRADUS("ultimus ictus alte tollit");
    per (j = ZEPHYRUM; j < II; j++)
    {
        _incipere(&l, j ? V_(ICTUS_TOLLE) : ZEPHYRUM);
        (vacuum)_limacem(&l, 1.4f, 0.0f);
        _ferire(&l, III);
        _quiescere(&l, XL);
        altum[j] = l.altissime;
    }
    CREDO_VERUM(altum[I] > altum[ZEPHYRUM] + 0.3f);

    CREDO_GRADUS("tremor solum quatit et eos quos ictus non attigit");
    per (j = ZEPHYRUM; j < II; j++)
    {
        _incipere(&l, j ? V_(ICTUS_TREMOR) : ZEPHYRUM);
        k = _limacem(&l, -1.8f, 0.0f);
        _ferire(&l, III);
        CREDO_AEQUALIS_I32(l.impressiones, j);
        CREDO_VERUM((_vulnera(&l, k) > ZEPHYRUM) == (j == I));
    }

    CREDO_GRADUS("impressio aucta latius quatit");
    per (j = ZEPHYRUM; j < II; j++)
    {
        _incipere(&l, V_(ICTUS_TREMOR) | (j ? V_(ICTUS_QUATE)
            : ZEPHYRUM));
        k = _limacem(&l, -(l.m.impressio_distantia + 1.0f), 0.0f);
        _ferire(&l, III);
        CREDO_VERUM((_vulnera(&l, k) > ZEPHYRUM) == (j == I));
    }

    CREDO_GRADUS("turbo ter gyrat et ad lusorem trahit");
    _incipere(&l, V_(ICTUS_TURBO));
    k = _limacem(&l, -2.4f, 0.0f);
    _ferire(&l, III);
    _quiescere(&l, XL);
    CREDO_AEQUALIS_I32(l.eventa[PUGNA_ICTUS_EVENTUS_GYRUS], III);
    CREDO_AEQUALIS_S32(_vulnera(&l, k), (s32)III);
    CREDO_VERUM(l.p.creaturae[k].vx > 0.0f || _vulnera(&l, k) > I);
}

interior vacuum
_sectio_falces (
    CredoContextus* c)
{
    Ludus l;
      i32 k;
      i32 j;

    (vacuum)c;
    CREDO_GRADUS("falx ultima remotum secat, semel");
    per (j = ZEPHYRUM; j < II; j++)
    {
        _incipere(&l, j ? V_(ICTUS_FALX) : ZEPHYRUM);
        k = _limacem(&l, 5.0f, 0.0f);
        _ferire(&l, III);
        _quiescere(&l, LX);
        CREDO_AEQUALIS_S32(_vulnera(&l, k), (s32)j);
        CREDO_AEQUALIS_I32(l.eventa[PUGNA_ICTUS_EVENTUS_FALX], j);
        CREDO_FALSUM(pugna_ictus_vivit(&l.i));
    }

    CREDO_GRADUS("ictus quisque falcem mittit; circuitus octo simul");
    _incipere(&l, V_(ICTUS_FALCES));
    _ferire(&l, II);
    CREDO_AEQUALIS_I32(l.eventa[PUGNA_ICTUS_EVENTUS_FALX], II);
    _incipere(&l, V_(ICTUS_FALX) | V_(ICTUS_ORBIS));
    _ferire(&l, III);
    CREDO_AEQUALIS_I32(l.eventa[PUGNA_ICTUS_EVENTUS_FALX], VIII);

    CREDO_GRADUS("falx elementa fert");
    _incipere(&l, V_(ICTUS_FALCES) | V_(ICTUS_FRIGIDUS));
    k = _limacem(&l, 5.0f, 0.0f);
    _ferire(&l, I);
    _quiescere(&l, VI);
    CREDO_VERUM(pugna_elementa_onus(&l.e, &l.p, PUGNA_ELEMENTUM_FRIGUS,
        k) > 0.0f);

    CREDO_GRADUS("in muro frangitur");
    _incipere(&l, V_(ICTUS_FALCES));
    pugna_incipere(&l.p, &l.m, 8.0f, 8.0f, I, VII);
    l.p.undae_mora = 1.0e9f;
    _ferire(&l, I);
    _quiescere(&l, LX);
    CREDO_AEQUALIS_I32(l.eventa[PUGNA_ICTUS_EVENTUS_FALX_FRANGITUR], I);
}

interior vacuum
_sectio_elementa (
    CredoContextus* c)
{
    PugnaVoluntas v[PUGNA_ATHLETAE];
            Ludus l;
              i32 k;
              i32 j;
              b32 riguit = FALSUM;

    (vacuum)c;
    CREDO_GRADUS("ictus quisque onus addit, tertius implet");
    _incipere(&l, V_(ICTUS_FRIGIDUS));
    k = _limacem(&l, 1.4f, 0.0f);
    _ferire(&l, I);
    CREDO_VERUM(pugna_elementa_onus(&l.e, &l.p, PUGNA_ELEMENTUM_FRIGUS,
        k) > 0.0f);
    CREDO_FALSUM(pugna_elementa_riget(&l.e, &l.p, k));
    l.vibrationes = ZEPHYRUM;
    _ferire(&l, II);
    CREDO_VERUM(pugna_elementa_riget(&l.e, &l.p, k));
    _incipere(&l, V_(ICTUS_IGNEUS));
    k = _limacem(&l, 1.4f, 0.0f);
    _ferire(&l, III);
    CREDO_VERUM(pugna_elementa_ardet(&l.e, &l.p, k));

    CREDO_GRADUS("anulus omnes circum rigore implet");
    _incipere(&l, V_(ICTUS_ANULUS));
    k = _limacem(&l, -4.0f, 0.0f);
    _ferire(&l, III);
    per (j = ZEPHYRUM; j < XL; j++)
    {
        _quiescere(&l, I);
        riguit = riguit || pugna_elementa_riget(&l.e, &l.p, k);
    }
    CREDO_VERUM(riguit);
    CREDO_AEQUALIS_I32(l.eventa[PUGNA_ICTUS_EVENTUS_ANULUS], I);

    CREDO_GRADUS("glacies macula una, linea ignis plures");
    _incipere(&l, V_(ICTUS_GLACIES));
    _ferire(&l, III);
    CREDO_AEQUALIS_I32(l.maculae, I);
    _incipere(&l, V_(ICTUS_VIA_IGNIS));
    _ferire(&l, III);
    _quiescere(&l, XXX);
    CREDO_MAIOR_I32(l.maculae, III);

    CREDO_GRADUS("fulmen ultimum percussum tangit");
    per (j = ZEPHYRUM; j < II; j++)
    {
        s32 prius;

        _incipere(&l, ZEPHYRUM);
        k = _limacem(&l, 1.4f, 0.0f);
        _ferire(&l, III);
        prius = _vulnera(&l, k);
        _incipere(&l, V_(ICTUS_FULMEN));
        k = _limacem(&l, 1.4f, 0.0f);
        _ferire(&l, III);
        CREDO_VERUM(_vulnera(&l, k) > prius);
    }

    CREDO_GRADUS("tonitrus cum tremore omnes propinquos tangit");
    _incipere(&l, V_(ICTUS_TREMOR) | V_(ICTUS_TONITRUS));
    k = _limacem(&l, -(l.m.impressio_distantia + 1.2f), 0.0f);
    _ferire(&l, III);
    CREDO_AEQUALIS_I32(l.eventa[PUGNA_ICTUS_EVENTUS_TONITRUS], I);
    CREDO_VERUM(_vulnera(&l, k) > ZEPHYRUM);

    CREDO_GRADUS("fuga ignem relinquit");
    _incipere(&l, V_(ICTUS_FUGA_IGNEA));
    l.figitur = FALSUM;
    memset(v, ZEPHYRUM, magnitudo(v));
    v[ZEPHYRUM].x     = 1.0f;
    v[ZEPHYRUM].fuga  = VERUM;
    _gradum(&l, v);
    _quiescere(&l, XXX);
    CREDO_MAIOR_I32(l.maculae, I);
}

/* limaces vivae, lusor currit: cursus communis */
interior i32
_cursus (
    Ludus* l,
      i32  modi,
      b32  cum_ictu)
{
    PugnaVoluntas v[PUGNA_ATHLETAE];
              i32 signum = ZEPHYRUM;
              i32 k;

    _incipere(l, modi);
    l->figitur = FALSUM;
    per (k = ZEPHYRUM; k < X; k++)
    {
        (vacuum)_limacem(l, (f32)k * 0.9f - 4.0f, (f32)(k % III) * 1.7f
            - 2.0f);
    }
    memset(v, ZEPHYRUM, magnitudo(v));
    per (k = ZEPHYRUM; k < MM; k++)
    {
        v[ZEPHYRUM].x       = k % CC < C ? 1.0f : -1.0f;
        v[ZEPHYRUM].ictus   = k % VI < III;
        v[ZEPHYRUM].fuga    = k % CXX == L;
        v[ZEPHYRUM].saltus  = k % XC == XX;
        si (cum_ictu)
        {
            _gradum(l, v);
        }
        alioquin
        {
            pugna_gradi(&l->p, &l->m, v, PUGNA_DT);
        }
        signum = signum * XXXI + pugna_signatura(&l->p);
    }
    redde signum;
}

interior vacuum
_sectio_cursus (
    CredoContextus* c)
{
    Ludus l;
      i32 signum;

    (vacuum)c;
    CREDO_GRADUS("modis nullis pugna ad bitum eadem est");
    signum = _cursus(&l, ZEPHYRUM, FALSUM);
    CREDO_AEQUALIS_I32(_cursus(&l, ZEPHYRUM, VERUM), signum);

    CREDO_GRADUS("omnibus modis iteratur, deinde omnia finiuntur");
    signum = _cursus(&l, V_(ICTUS_MODI) - I, VERUM);
    CREDO_AEQUALIS_I32(_cursus(&l, V_(ICTUS_MODI) - I, VERUM), signum);
    _quiescere(&l, CC);
    CREDO_FALSUM(pugna_ictus_vivit(&l.i));
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "spatium", _sectio_spatium, NIHIL, NIHIL, NIHIL, NIHIL },
    { "catena", _sectio_catena, NIHIL, NIHIL, NIHIL, NIHIL },
    { "finis", _sectio_finis, NIHIL, NIHIL, NIHIL, NIHIL },
    { "falces", _sectio_falces, NIHIL, NIHIL, NIHIL, NIHIL },
    { "elementa", _sectio_elementa, NIHIL, NIHIL, NIHIL, NIHIL },
    { "cursus", _sectio_cursus, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

integer
principale (vacuum)
{
    redde credo_suitam_currere("pugna_ictus", SECTIONES);
}
