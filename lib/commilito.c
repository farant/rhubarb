/* commilito.c - vide commilito.h */

#include "commilito.h"
#include "arcus.h"
#include "artes.h"
#include "ictus.h"
#include "sors.h"
#include "telum.h"
#include <math.h>
#include <string.h>

#define SERIES          91u
#define EMPTIONES       CC        /* sortes summae: finis certus */
#define PRINCIPALIS     0.6f      /* sors arboris principalis */
#define VIDET           9.5f      /* hostem petit */
#define CATENA          6.5f      /* ultra: ad ducem redit */
#define COMITATUR       2.6f      /* iuxta ducem quiescit */
#define ICTUS_PROPE     1.5f      /* praeter dimidiam scalam hostis */
#define E_SPATIO        5.0f      /* unde iacit */
#define NIMIS_PROPE     3.0f
#define LEVAT_PROPE     0.9f
#define TENTI_GRADUS    XLIV      /* arcus plenus, deinde solvitur */
#define SOLUTI_GRADUS   IV
#define HAERET_GRADUS   XVIII
#define VITAT_GRADUS    XXX
#define LENTUS          0.6f      /* celeritas: haeret */
#define TUTUM_REDITUS   2.0f


/* ==================================================
 * Artes
 * ================================================== */

interior i32
_arbor (
    CommilitoGenus genus)
{
    redde genus == COMMILITO_ARCUS ? ARTES_ARCUS(ZEPHYRUM)
        : genus == COMMILITO_ICTUS ? ARTES_ICTUS(ZEPHYRUM) : ZEPHYRUM;
}

/* nodus proximus rami, si licet */
interior b32
_ascendere (
    Artes* a,
      i32  arbor,
      i32  ramus)
{
    i32 nodus = ramus;

    dum (nodus < ARTES_NODI && artes_habet(a, arbor, nodus))
    {
        nodus += IACTUS_RAMI;
    }
    redde nodus < ARTES_NODI
        && artes_iudicare(a, arbor, nodus) == ARTES_ADDITA
        && artes_mutare(a, arbor, nodus) == ARTES_ADDITA;
}

vacuum
commilito_incipere (
    Commilito* c,
          i64  semen,
          i32  personarum,
          i32  vetita,
          i32  puncta)
{
             Artes  a;
              Sors  sors;
    CommilitoGenus  altera;
               i32  k;

    memset(c, ZEPHYRUM, magnitudo(*c));
    sors_seminare(&sors, semen, SERIES);
    c->adest    = VERUM;
    c->latus    = 1.0f;
    c->persona  = sors_intra(&sors, personarum > I ? personarum - I
        : I);
    c->persona  += c->persona >= vetita && personarum > I ? I
        : ZEPHYRUM;
    c->genus    = (CommilitoGenus)sors_intra(&sors, COMMILITO_GENERA);
    /* arma duo: e spatio alterum, comminus alterum */
    altera = c->genus != COMMILITO_ICTUS ? COMMILITO_ICTUS
        : sors_f32(&sors) < 0.5f ? COMMILITO_GLANS : COMMILITO_ARCUS;
    c->telum = (i32)(c->genus == COMMILITO_ARCUS
        || altera == COMMILITO_ARCUS ? TELUM_ARCUS : TELUM_GLANS);
    artes_incipere(&a);
    (vacuum)artes_initium_ponere(&a, (s32)puncta);
    k = sors_intra(&sors, IACTUS_RAMI);
    dum (_ascendere(&a, _arbor(c->genus), k))
    {
        ;
    }
    per (k = ZEPHYRUM; k < EMPTIONES && artes_residua(&a, ZEPHYRUM)
        > ZEPHYRUM; k++)
    {
        CommilitoGenus g = sors_f32(&sors) < PRINCIPALIS ? c->genus
            : altera;

        (vacuum)_ascendere(&a, _arbor(g), sors_intra(&sors,
            IACTUS_RAMI));
    }
    per (k = ZEPHYRUM; k < COMMILITO_GENERA; k++)
    {
        c->artes[k] = a.nodi[_arbor((CommilitoGenus)k)];
    }
}

vacuum
commilito_personam_vitare (
    Commilito* c,
          i32  personarum,
          i32  vetita)
{
    si (c->persona == vetita && personarum > I)
    {
        c->persona = (c->persona + I) % personarum;
    }
}

constans character*
commilito_generis_titulus (
    CommilitoGenus genus)
{
    redde genus == COMMILITO_ICTUS ? "Melee"
        : telum_titulus(genus == COMMILITO_ARCUS ? TELUM_ARCUS
        : TELUM_GLANS);
}

i32
commilito_artes_enumerare (
        constans Commilito*  c,
    constans character*      tituli[COMMILITO_TITULI],
        CommilitoGenus       genera[COMMILITO_TITULI])
{
    i32 numerus = ZEPHYRUM;
    i32 g;
    i32 ramus;

    per (g = ZEPHYRUM; g < COMMILITO_GENERA; g++)
    {
        i32 genus = ((i32)c->genus + g) % COMMILITO_GENERA;

        per (ramus = ZEPHYRUM; ramus < IACTUS_RAMI; ramus++)
        {
            i32 nodus = ramus;

            si (   !(c->artes[genus] & IACTUS_VEXILLUM(ramus))
                || numerus >= COMMILITO_TITULI)
            {
                perge;
            }
            dum (   nodus + IACTUS_RAMI < ARTES_NODI
                 && (c->artes[genus] & IACTUS_VEXILLUM(nodus
                 + IACTUS_RAMI)))
            {
                nodus += IACTUS_RAMI;
            }
            genera[numerus] = (CommilitoGenus)genus;
            tituli[numerus++] = genus == (i32)COMMILITO_ICTUS
                ? ictus_modi_titulus((IctusModus)nodus)
                : telum_modi_titulus(genus == (i32)COMMILITO_ARCUS
                ? TELUM_ARCUS : TELUM_GLANS, nodus);
        }
    }
    redde numerus;
}


/* ==================================================
 * Voluntas
 * ================================================== */

interior f32
_distantia (
    f32 x,
    f32 z)
{
    redde (f32)sqrt((f64)(x * x + z * z));
}

/* hostis proximus, qui nec nimis longe a duce est; ingens prior */
interior i32
_hostis (
           constans Pugna* p,
    constans PugnaAthleta* a,
    constans PugnaAthleta* dux,
                      f32* distantia)
{
    i32 electa  = PUGNA_NEMO;
    f32 minima  = VIDET;
    i32 k;

    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
        constans PugnaCreatura* c = &p->creaturae[k];
                           f32  d;

        si (   !c->adest || c->dormit || c->motus == PUGNA_MORITUR
            || c->motus == PUGNA_PARTITUR
            || _distantia(c->x - dux->x, c->z - dux->z) > CATENA
            + 0.5f * E_SPATIO)
        {
            perge;
        }
        d = _distantia(c->x - a->x, c->z - a->z) - 0.5f * c->scala;
        si (d < (c->aliena ? minima + 2.0f : minima))
        {
            minima      = d;
            electa      = k;
            *distantia  = d;
        }
    }
    redde electa;
}

interior vacuum
_ire (
    PugnaVoluntas* v,
              f32  x,
              f32  z)
{
    f32 l = _distantia(x, z);

    si (l > 0.05f)
    {
        v->x = x / l;
        v->z = z / l;
    }
}

/* in rupe haerens paulisper a latere it, deinde altero */
interior vacuum
_obstacula_vitare (
                Commilito* c,
    constans PugnaAthleta* a,
            PugnaVoluntas* v)
{
    b32 vult = v->x * v->x + v->z * v->z > 0.25f;

    c->haeret = vult && a->actus == PUGNA_LIBER
        && _distantia(a->vx, a->vz) < LENTUS ? c->haeret + I
        : ZEPHYRUM;
    si (c->haeret > HAERET_GRADUS && c->vitat == ZEPHYRUM)
    {
        c->vitat   = VITAT_GRADUS;
        c->latus   = -c->latus;
        c->haeret  = ZEPHYRUM;
    }
    si (c->vitat > ZEPHYRUM)
    {
        f32 x = v->x;

        c->vitat--;
        v->x  = 0.35f * x + 0.94f * c->latus * v->z;
        v->z  = 0.35f * v->z - 0.94f * c->latus * x;
    }
}

interior vacuum
_telum_agere (
         Commilito* c,
               b32  petit,
    IactusVoluntas* iactus)
{
    iactus->telum = c->telum;
    si (c->telum != (i32)TELUM_ARCUS)
    {
        iactus->iacit = petit;
        redde;
    }
    /* sine hoste arcus tentus manet: soluta sagitta in vacuum iret */
    c->tendit = petit || (c->tendit > ZEPHYRUM && c->tendit
        < TENTI_GRADUS) ? c->tendit + I : c->tendit;
    si (c->tendit >= TENTI_GRADUS + SOLUTI_GRADUS)
    {
        c->tendit = ZEPHYRUM;
    }
    iactus->iacit = c->tendit > ZEPHYRUM && (c->tendit < TENTI_GRADUS
        || (c->tendit == TENTI_GRADUS && !petit));
}

vacuum
commilito_velle (
           Commilito* c,
      constans Pugna* pugna,
                 i32  index,
                 i32  dux,
       PugnaVoluntas* voluntas,
      IactusVoluntas* iactus)
{
     constans PugnaAthleta* a  = &pugna->athletae[index];
     constans PugnaAthleta* d  = &pugna->athletae[dux];
    constans PugnaCreatura* h  = NIHIL;
                       f32  ad_x      = d->x - a->x;
                       f32  ad_z      = d->z - a->z;
                       f32  a_duce    = _distantia(ad_x, ad_z);
                       f32  distantia = 0.0f;
                       i32  hostis;

    memset(voluntas, ZEPHYRUM, magnitudo(*voluntas));
    memset(iactus, ZEPHYRUM, magnitudo(*iactus));
    iactus->telum = c->telum;
    si (a->actus == PUGNA_IACET || pugna->exitus != PUGNA_PUGNATUR)
    {
        c->tendit = ZEPHYRUM;
        redde;
    }
    hostis = _hostis(pugna, a, d, &distantia);
    si (hostis != PUGNA_NEMO)
    {
        h = &pugna->creaturae[hostis];
    }
    si (d->actus == PUGNA_IACET)
    {
        si (a_duce > LEVAT_PROPE)
        {
            _ire(voluntas, ad_x, ad_z);
        }
    }
    alioquin si (a_duce > CATENA)
    {
        _ire(voluntas, ad_x, ad_z);
    }
    alioquin si (h && c->genus == COMMILITO_ICTUS)
    {
        si (distantia > ICTUS_PROPE * 0.7f)
        {
            _ire(voluntas, h->x - a->x, h->z - a->z);
        }
    }
    alioquin si (h && distantia > E_SPATIO)
    {
        _ire(voluntas, h->x - a->x, h->z - a->z);
    }
    alioquin si (h && distantia < NIMIS_PROPE && a->vita < III)
    {
        /* vulneratus recedit */
        _ire(voluntas, a->x - h->x, a->z - h->z);
    }
    alioquin si (!h && a_duce > COMITATUR)
    {
        _ire(voluntas, ad_x, ad_z);
    }
    _obstacula_vitare(c, a, voluntas);
    /* catena trium ictuum: bulla iterum atque iterum premitur */
    voluntas->ictus = h && distantia < ICTUS_PROPE
        && pugna->passus % XII < VI;
    _telum_agere(c, h && (c->genus != COMMILITO_ICTUS
        || distantia > ICTUS_PROPE), iactus);
}


/* ==================================================
 * Gradus
 * ================================================== */

vacuum
commilito_gradi (
              Commilito* c,
                  Pugna* pugna,
    constans PugnaMores* mores,
                    i32  index,
                    f32  dt)
{
    c->tempus    += dt;
    c->surrexit  = FALSUM;
    si (pugna->athletae[index].actus != PUGNA_IACET)
    {
        c->iacet = 0.0f;
        redde;
    }
    c->iacet += dt;
    si (c->iacet >= COMMILITO_SURGIT && pugna->exitus
        == PUGNA_PUGNATUR)
    {
        pugna_athletam_erigere(pugna, mores, index, TUTUM_REDITUS);
        c->iacet     = 0.0f;
        c->surrexit  = VERUM;
    }
}

i32
commilito_signatura (
    constans Commilito* c)
{
    i32 summa = 2166136261u;
    i32 k;

    summa  = (summa ^ (c->adest ? I : ZEPHYRUM)) * 16777619u;
    summa  = (summa ^ c->persona) * 16777619u;
    summa  = (summa ^ c->telum) * 16777619u;
    summa  = (summa ^ c->tendit) * 16777619u;
    summa  = (summa ^ c->vitat) * 16777619u;
    per (k = ZEPHYRUM; k < COMMILITO_GENERA; k++)
    {
        summa = (summa ^ c->artes[k]) * 16777619u;
    }
    redde summa;
}
