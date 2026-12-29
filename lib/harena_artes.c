/* harena_artes.c - vide harena_artes.h */

#include "harena_artes.h"
#include <string.h>

#define SECUNDA       LX             /* gradus */
#define CATENA        IV
#define CREVIT        IV

vacuum
harena_artes_incipere (
    HarenaArtes* h)
{
    memset(h, ZEPHYRUM, magnitudo(*h));
    /* ne initium ludi pro re recenti habeatur */
    h->passus = II * SECUNDA;
}

interior vacuum
_notare (
       HarenaArtes* h,
             Artes* artes,
    ArtesConcursus  concursus)
{
    si (artes_invenire(artes, concursus))
    {
        h->novus         = concursus;
        h->novus_restat  = HARENA_ARTES_NUNTIUS;
    }
}

/* VERUM si haec tertia intra secundam est */
interior b32
_tertia (
    i32* priores,
    i32  passus)
{
    b32 tertia = passus - priores[ZEPHYRUM] < SECUNDA;

    priores[ZEPHYRUM]  = priores[I];
    priores[I]         = passus;
    redde tertia;
}

interior vacuum
_missilia_legere (
          HarenaArtes* h,
                Artes* artes,
    constans Missilia* m)
{
    i32 k;

    per (k = ZEPHYRUM; k < m->tactorum; k++)
    {
        constans MissiliaTactus* t  = &m->tacti[k];
                   constans f32* c  = t->forma.campi;
                            b32  frigus = c[IACTUS_ONUS_FRIGORIS]
                                > 0.0f;
                            b32  ignis = c[IACTUS_ONUS_IGNIS] > 0.0f;
                            b32  fulmen = c[IACTUS_ONUS_FULMINIS]
                                > 0.0f;

        si (frigus && ignis && fulmen)
        {
            _notare(h, artes, ARTES_CONCURSUS_TRIAS);
        }
        si (t->ex_turri && (frigus || ignis || fulmen))
        {
            _notare(h, artes, ARTES_CONCURSUS_HORTUS);
        }
        si (t->crevit >= CREVIT)
        {
            _notare(h, artes, ARTES_CONCURSUS_PILA);
        }
        si (t->in_aere)
        {
            _notare(h, artes, ARTES_CONCURSUS_IN_AERE);
        }
    }
    per (k = ZEPHYRUM; k < m->eventuum; k++)
    {
        constans MissiliaEventus* v = &m->eventus[k];

        si (v->genus == MISSILIA_EVENTUS_GERMINAT && v->ex_turri)
        {
            _notare(h, artes, ARTES_CONCURSUS_PROGENIES);
        }
        si (   v->genus == MISSILIA_EVENTUS_RECIPITUR
            && _tertia(h->receptae[v->lusor], h->passus))
        {
            _notare(h, artes, ARTES_CONCURSUS_RECEPTAE);
        }
        si (   v->genus == MISSILIA_EVENTUS_RUMPITUR
            && v->forma.campi[IACTUS_VESTIGIUM_FRIGORIS] > 0.0f
            && v->forma.campi[IACTUS_VESTIGIUM_IGNIS] > 0.0f)
        {
            _notare(h, artes, ARTES_CONCURSUS_AMBAE_VIAE);
        }
    }
}

interior vacuum
_elementa_legere (
               HarenaArtes* h,
                     Artes* artes,
    constans PugnaElementa* e)
{
    i32 fulmina = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < e->eventuum; k++)
    {
        commutatio (e->eventus[k].genus)
        {
            casus PUGNA_ELEMENTA_EVENTUS_VAPOR:
                _notare(h, artes, ARTES_CONCURSUS_VAPOR);
                frange;
            casus PUGNA_ELEMENTA_EVENTUS_FLAGRAT:
                _notare(h, artes, ARTES_CONCURSUS_FLAGRAT);
                frange;
            casus PUGNA_ELEMENTA_EVENTUS_CONDUCIT:
                _notare(h, artes, ARTES_CONCURSUS_CONDUCIT);
                frange;
            casus PUGNA_ELEMENTA_EVENTUS_EXSTINGUITUR:
                _notare(h, artes, ARTES_CONCURSUS_EXSTINGUIT);
                frange;
            casus PUGNA_ELEMENTA_EVENTUS_FRANGITUR:
                _notare(h, artes, ARTES_CONCURSUS_FRANGIT);
                si (_tertia(h->fractae, h->passus))
                {
                    _notare(h, artes, ARTES_CONCURSUS_RUINA);
                }
                frange;
            casus PUGNA_ELEMENTA_EVENTUS_FULMEN:
                fulmina++;
                frange;
            ordinarius:
                frange;
        }
    }
    si (fulmina >= CATENA)
    {
        _notare(h, artes, ARTES_CONCURSUS_CATENA);
    }
}

vacuum
harena_artes_gradi (
               HarenaArtes* h,
                     Artes* artes,
         constans Missilia* m,
    constans PugnaElementa* e)
{
    h->passus++;
    h->novus_restat = h->novus_restat ? h->novus_restat - I : ZEPHYRUM;
    _missilia_legere(h, artes, m);
    _elementa_legere(h, artes, e);
}
