/* ambulator_nexus_oppidum.c - vide ambulator_nexus_oppidum.h */

#include "ambulator_nexus_oppidum.h"
#include "ambulator_cursus.h"
#include "ambulator_optiones.h"
#include "diurnum.h"
#include "oppidum_campana.h"
#include <math.h>
#include <stdio.h>
#include "ambulator_nexus_terrenum.h"
#include "ambulator_nexus_conclavia.h"
#include <stddef.h>
#include <string.h>

/* oculus vicorum: intra oppidum et paulo extra moenia */
#define VICI_SEMI        92.0f
#define VICI_SUPRA       (-45.0f)
#define VICI_INFRA       130.0f

#define OPPIDI_VIA_CADIT  LXV

hic_manens constans OptioLudi OPTIONES[] = {
    { "-oppidum", OPTIO_LONGUS,
      offsetof(OptionesOppidi, semen),
      "0", "9999", NIHIL, "SEED",
      "the town; 0: none" },
    { "-oppidi-sedes", OPTIO_LONGUS,
      offsetof(OptionesOppidi, sedes),
      "0", "1", NIHIL, "0/1",
      "on the river cliff of the new island" },
    { "-oppidi-directio", OPTIO_LONGUS,
      offsetof(OptionesOppidi, directio),
      "0", "15", "0", "N",
      "which way the town goes down" },
    { "-oppidi-lapides", OPTIO_LONGUS,
      offsetof(OptionesOppidi, lapides),
      "0", "200", "40", "N",
      "houses this near get real stones; 0: none" },
    { "-munia", OPTIO_LONGUS,
      offsetof(OptionesOppidi, munia),
      "0", "1", "1", "0/1",
      "places where people work" },
    { "-vicani", OPTIO_LONGUS,
      offsetof(OptionesOppidi, vicani),
      "0", "40", "20", "N",
      "how many villagers" },
    { "-fumaria", OPTIO_LONGUS,
      offsetof(OptionesOppidi, fumaria),
      "0", "1", "1", "0/1",
      "smoke from the chimneys" },
    { "-oculus-vici", OPTIO_LONGUS,
      offsetof(OptionesOppidi, oculus),
      "0", "1", "1", "0/1",
      "the camera keeps clear of walls" },
    { "-lumina-foris", OPTIO_LONGUS,
      offsetof(OptionesOppidi, lumina),
      "0", "3", NIHIL, "N",
      "outdoor lights at night" },
    { "-foculus", OPTIO_LONGUS,
      offsetof(OptionesOppidi, foculus),
      "0", "1", "0", "0/1",
      "a camp fire burns before the start" }
};

OptionesPars
ambulator_nexus_oppidum_optiones (
    OptionesOppidi* o)
{
    OptionesPars pars;

    memset(o, ZEPHYRUM, magnitudo(*o));
    o->semen      = -I;
    o->sedes      = -I;
    o->lumina     = -I;
    pars.titulus  = "Town";
    pars.tabula   = OPTIONES;
    pars.numerus  = OPTIONES_NUMERUS(OPTIONES);
    pars.sedes    = o;
    redde pars;
}

OppidumMunia*
ambulator_nexus_oppidum_munia_parare (
    Cursus* cursus)
{
         Oppidum* oppidum = cursus->oppidum.oppidum;
     OppidumRete* rete    = oppidum_rete_nudum_struere(cursus->piscina,
         oppidum);
    OppidumMunia* munia;
             s32  k;

    si (!rete)
    {
        redde NIHIL;
    }
    munia = oppidum_munia_struere(cursus->piscina, oppidum, rete,
        oppidum_munia_formae());
    si (!munia)
    {
        redde NIHIL;
    }
    oppidum_munia_occupare(oppidum, munia);
    per (k = ZEPHYRUM; k < munia->stationum; k++)
    {
        constans MuniaStatio* s = &munia->stationes[k].statio;
                         f32  p[III];
                         s32  d_x = s->d_x;
                         s32  d_z = s->d_z;

        oppidum_retis_locus(&cursus->oppidum, s->x, s->y, s->z, p);
        oppidum_loci_directionem(&cursus->oppidum, &d_x, &d_z);
        imprimere("ambulator: munia: genus %d, statio %d: actio %d, "
            "%.2f %.2f %.2f, directio %.2f %.2f\n",
            (integer)munia->munia->loci[munia->stationes[k].locus].genus,
            (integer)k, (integer)s->actio,
            (duplex)p[ZEPHYRUM], (duplex)p[I], (duplex)p[II],
            (duplex)d_x / (duplex)MUNIA_DIRECTIO,
            (duplex)d_z / (duplex)MUNIA_DIRECTIO);
    }
    redde munia;
}

/* OPPIDUM in clivo (-oppidum): statuae eius opera fixa sunt, ut coni */
interior vacuum
_oppidi_statua_dimissa (
             vacuum* ctx,
    constans Statua* statua)
{
    Cursus* cursus = (Cursus*)ctx;

    si (cursus->pro.sp)
    {
        statua_pictrix_neglegere(cursus->pro.sp, statua);
    }
    ambulator_nexus_terrenum_tessera_dimissa(ctx, statua);
}

/* partes oppidi longe adhuc visi machinae tradere: textura aut statua
 * una per quadrum (omnes simul 88 MB sunt et quadrum tardant) */
interior b32
_oppidi_partes_parare (
                             vacuum* ctx,
    constans AmbulatorOppidumPartes* partes)
{
    StatuaPictrix* sp = ((Cursus*)ctx)->pro.sp;
              i32  k;

    per (k = ZEPHYRUM; sp && k < partes->numerus; k++)
    {
        constans Statua* s = partes->picturae[k].statua;

        si (!s || statua_pictrix_parata(sp, s))
        {
            perge;
        }
        si (   statua_pictrix_texturam_praesumere(sp, s)
            || statua_pictrix_parare(sp, s))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

/* campanae in campanili ecclesiae: horas ad horologium ludi pulsant */
interior vacuum
_campanas_suspendere (
    Cursus* cursus)
{
    i32 k;

    si (!ambulator_campanam_incipere(&cursus->campana, cursus->piscina))
    {
        redde;
    }
    per (k = ZEPHYRUM; k < OPPIDI_CAMPANAE; k++)
    {
        OppidumCampana s;

        si (oppidum_campanam_locare(cursus->oppidum.oppidum, k, &s))
        {
            StereometriaVector p = oppidum_loci_in_mundum(
                &cursus->oppidum, stereometria_vector(s.x, s.y, s.z));
            StereometriaVector d =
                stereometria_directionem_transformare(
                oppidum_loci_matrix(&cursus->oppidum),
                stereometria_vector(s.d_x, 0.0f, s.d_z));

            (vacuum)ambulator_campanam_suspendere(&cursus->campana, k,
                p.x, p.y, p.z, d.x, d.z, s.latitudo);
            imprimere("ambulator: campana %u: %.1f %.1f %.1f, axis %.2f "
                "%.2f\n", (insignatus integer)k, (duplex)p.x,
                (duplex)p.y, (duplex)p.z, (duplex)d.x, (duplex)d.z);
        }
    }
}

vacuum
ambulator_nexus_oppidum_parare (
               Cursus* cursus,
    constans Optiones* optiones)
{
            OppidumMunia* munia  = cursus->oppidi_munia;
  constans TexturaGenita* rupes  = NIHIL;
                     s64  ante   = fenestra_tempus_ms();

    si (!cursus->oppidum_valet)
    {
        redde;
    }
    si (cursus->tofi_tabulae[TOFUS_FACIES_DURA].color.pixela)
    {
        rupes = &cursus->tofi_tabulae[TOFUS_FACIES_DURA];
    }
    si (!ambulator_oppidum_initiare(&cursus->oppidi_onus,
        cursus->piscina, &cursus->oppidum, munia, rupes,
        _oppidi_statua_dimissa, cursus))
    {
        redde;
    }
    cursus->oppidi_onus.praeparatio = _oppidi_partes_parare;
    si (!ambulator_lapides_initiare(&cursus->oppidi_lapides,
        cursus->piscina, &cursus->oppidi_onus,
        (f32)optiones->oppidum.lapides))
    {
        fprintf(stderr, "ambulator: oppidum: lapides desunt\n");
    }
    ambulator_nexus_conclavia_parare(cursus, optiones, munia,
        cursus->oppidi_onus.materia);
    si (   cursus->fumaria_accensa
        && ambulator_fumaria_parare(&cursus->fumaria, cursus->piscina,
               &cursus->oppidum, munia))
    {
        imprimere("ambulator: fumaria: %u\n",
            (insignatus integer)cursus->fumaria.numerus);
    }
    _campanas_suspendere(cursus);
    imprimere("ambulator: oppidum: consilium et longinquum %ld ms, "
        "distantia %.0f\n", (longus)(fenestra_tempus_ms() - ante),
        (duplex)ambulator_oppidum_distantia(&cursus->oppidi_onus,
            (f32)optiones->terrenum.initium_x,
            (f32)optiones->terrenum.initium_z));
}

vacuum
ambulator_nexus_oppidum_vicanos_parare (
               Cursus* cursus,
    constans Optiones* optiones)
{
    s64 ante   = fenestra_tempus_ms();
    s32 genus  = -1;
    s32 k;

    si (!cursus->oppidum_valet || optiones->oppidum.vicani <= ZEPHYRUM)
    {
        redde;
    }
    si (!ambulator_vicanos_parare(&cursus->vicani, cursus->piscina,
        &cursus->oppidum, cursus->oppidi_munia,
        (i32)optiones->oppidum.semen,
        (s32)optiones->oppidum.vicani))
    {
        imprimere("ambulator: vicani: nulli\n");
        redde;
    }
    ambulator_vicanos_curare(&cursus->vicani, cursus->terra.opifices,
        cursus->oppidi_onus.locus ? ambulator_oppidum_distantia(
            &cursus->oppidi_onus, (f32)optiones->terrenum.initium_x,
            (f32)optiones->terrenum.initium_z) : 0.0f);
    imprimere("ambulator: vicani: %ld, puncta %ld, stationes %ld, %ld "
        "ms\n", (longus)cursus->vicani.vita->incolarum,
        (longus)cursus->vicani.vita->rete.punctorum,
        (longus)cursus->vicani.vita->rete.stationum,
        (longus)(fenestra_tempus_ms() - ante));
    /* ubi eos quaeras: -initium-x, -initium-z */
    per (k = 0; k < cursus->vicani.vita->rete.stationum; k++)
    {
        constans VitaStatio* s
            = &cursus->vicani.vita->rete.stationes[k];

        si (   s->genus != genus && (s->genus == VITA_STATIO_AREA
            || s->genus == VITA_STATIO_PORTA))
        {
            imprimere("ambulator: vicani: %s %.0f %.0f\n", s->genus
                == VITA_STATIO_AREA ? "area" : "porta",
                (duplex)s->x, (duplex)s->z);
        }
        genus = s->genus;
    }
}

/* qui ad murum speculae stat flumen videt, non parietem */
interior vacuum
_prospectum_ponere (
    Cursus* cursus)
{
      constans OppidumLocus* locus  = &cursus->oppidum;
    constans OppidumSpecula* q      = &locus->oppidum->specula;
                MundusLusor* lusor  = &cursus->ambulator.latus.lusor;
                        s32  x;
                        s32  z;
                        s32  f_x;
                        s32  f_z;
                        f64  g;

    si (!q->adest)
    {
        redde;
    }
    oppidum_locatio_in_mundum(&locus->locatio, q->x, q->z, &x, &z);
    oppidum_locatio_in_mundum(&locus->locatio, q->x + q->despectus_x,
        q->z + q->despectus_z, &f_x, &f_z);
    g = atan2((f64)(f_x - x), (f64)(z - f_z)) * 180.0 / 3.14159265;
    lusor->prospectus_x = (f32)x / (f32)OPPIDUM_UNITAS;
    lusor->prospectus_z = (f32)z / (f32)OPPIDUM_UNITAS;
    lusor->prospectus_radius = 2.6f;
    lusor->prospectus_inclinatio = q->aqua_visa ? 28.0f : 10.0f;
    lusor->prospectus_gyrus = (f32)(g < 0.0 ? g + 360.0 : g);
    imprimere("ambulator: specula: %.1f %.1f, gyrus %.0f, visus %d\n",
        (duplex)lusor->prospectus_x, (duplex)lusor->prospectus_z, g,
        (integer)q->visus);
}

b32
ambulator_nexus_oppidum_locare (
               Cursus* cursus,
    constans Optiones* optiones,
        TerrenumRegio* regio)
{
    OppidumPraecepta praecepta = oppidum_praecepta_ordinaria();

    praecepta.semen = (i32)optiones->oppidum.semen;
    si (optiones->oppidum.sedes)
    {
        /* via carraria in planum eminens exit, non in rupem */
        constans AmbulatorSedesOppidum* sedes  = cursus->sedes.oppida;
                                   s64  ante   = fenestra_tempus_ms();

        praecepta.via_cadit  = OPPIDI_VIA_CADIT;
        praecepta.specula    = VERUM;
        si (   cursus->sedes.oppidorum == ZEPHYRUM
            || !oppidum_in_terra_ponere(cursus->piscina, &praecepta,
                   sedes->x, sedes->z, sedes->directio, regio,
                   &cursus->oppidum))
        {
            fprintf(stderr, "ambulator: -oppidi-sedes: hic mundus"
                " locum oppidi non habet\n");
            redde FALSUM;
        }
        imprimere("ambulator: oppidum in insula: turris %d %d, "
            "directio %d; campi muri %d, scalae ad ripam %s, %ld ms\n",
            (integer)sedes->x, (integer)sedes->z,
            (integer)sedes->directio,
            (integer)cursus->oppidum.substructio->camporum,
            cursus->oppidum.ripa->adest ? "adsunt" : "desunt",
            (longus)(fenestra_tempus_ms() - ante));
        _prospectum_ponere(cursus);
    }
    alioquin si (!oppidum_locum_ponere(cursus->piscina, &praecepta,
                 praecepta.semen, (s32)optiones->oppidum.directio,
                 regio,
                 &cursus->oppidum))
    {
        redde FALSUM;
    }
    cursus->fumaria_accensa = optiones->oppidum.fumaria != ZEPHYRUM;
    redde VERUM;
}

vacuum
ambulator_nexus_oppidum_domus_numerare (
    Cursus* cursus)
{
    si (!cursus->oppidi_onus.locus)
    {
        redde;
    }
    cursus->domus_ultimae = cursus->numeri.trianguli_observati;
    cursus->domus_quadra++;
    cursus->domus_nullae += cursus->domus_ultimae == ZEPHYRUM ? I
        : ZEPHYRUM;
}

vacuum
ambulator_nexus_oppidum_observare (
    Cursus* cursus)
{
       StatuaLocata  picturae[AMBULATOR_OPPIDUM_PARTES];
    constans Statua* gressus[AMBULATOR_OPPIDUM_PARTES];
                i32  n;
                i32  k;

    si (!cursus->pro.sp || !cursus->oppidi_onus.locus)
    {
        redde;
    }
    statua_pictrix_neglegere(cursus->pro.sp,
        cursus->oppidi_onus.longinqua.statua);
    n = ambulator_oppidum_opera(&cursus->oppidi_onus, picturae, gressus,
        AMBULATOR_OPPIDUM_PARTES);
    per (k = ZEPHYRUM; k < n; k++)
    {
        statua_pictrix_neglegere(cursus->pro.sp, picturae[k].statua);
        (vacuum)statua_pictrix_observare(cursus->pro.sp,
            picturae[k].statua);
    }
}

b32
ambulator_nexus_oppidum_curare (
    Cursus* cursus,
       f32  x,
       f32  z,
       f32  gressus_x,
       f32  gressus_z)
{
    AmbulatorOppidum* a     = &cursus->oppidi_onus;
                 s64  ante  = fenestra_tempus_ms();

    si (!a->locus)
    {
        redde FALSUM;
    }
    si (ambulator_oppidum_distantia(a, gressus_x, gressus_z)
        < ambulator_oppidum_distantia(a, x, z))
    {
        x = gressus_x;
        z = gressus_z;
    }
    ambulator_vicanos_curare(&cursus->vicani, cursus->terra.opifices,
        ambulator_oppidum_distantia(a, x, z));
    si (!ambulator_oppidum_curare(a, cursus->terra.opifices, x, z))
    {
        redde FALSUM;
    }
    si (a->materia_parata && !cursus->oppidi_texturae)
    {
        cursus->conclavis_tectorium.color
            = a->materia->tectorium[ZEPHYRUM];
        cursus->conclavis_tectorium.normales
            = a->materia->tectorium_normales;
        cursus->conclavis_tectorium.physica
            = a->materia->tectorium_physica;
        cursus->oppidi_texturae = VERUM;
    }
    ambulator_nexus_oppidum_observare(cursus);
    imprimere("ambulator: oppidum: %s, distantia %.0f, accessus %u, "
        "triangula %u, arcus sine cuneis %u, %ld ms\n",
        ambulator_oppidum_adest(a) ? "adest" : "longinquum",
        (duplex)ambulator_oppidum_distantia(a, x, z),
        (insignatus integer)a->accessus,
        (insignatus integer)(a->partes ? a->partes->triangula
            : ZEPHYRUM),
        (insignatus integer)(a->partes ? a->partes->simplices
            : ZEPHYRUM),
        (longus)(fenestra_tempus_ms() - ante));
    redde VERUM;
}

vacuum
ambulator_nexus_oppidum_purgare (
    Cursus* cursus)
{
    TerrenumTesseraeNumeri numeri;

    si (!cursus->oppidi_onus.relictum)
    {
        redde;
    }
    terrenum_tesserae_numeri(cursus->terra.tesserae, &numeri);
    si (   numeri.pendentes          == ZEPHYRUM
        && numeri.soli_pendentes     == ZEPHYRUM
        && numeri.graminis_pendentes == ZEPHYRUM
        && numeri.relicta            == ZEPHYRUM)
    {
        ambulator_oppidum_purgare(&cursus->oppidi_onus);
        statua_pictrix_praesumptas_dimittere(cursus->pro.sp);
        imprimere("ambulator: oppidum: partes redditae\n");
    }
}

b32
ambulator_nexus_oppidum_vicani_vigent (
    constans Cursus* cursus)
{
    redde ambulator_in_terra(cursus) && (!cursus->oppidi_onus.locus
        || ambulator_oppidum_adest(&cursus->oppidi_onus));
}

b32
ambulator_nexus_oppidum_vicanos_curare (
    Cursus* cursus,
       s64  ms)
{
    constans MundusCorpus* c = &cursus->ambulator.latus.lusor.corpus;
                      b32  prope;

    si (!ambulator_nexus_oppidum_vicani_vigent(cursus))
    {
        redde FALSUM;
    }
    prope = ambulator_vicanos_gradui(&cursus->vicani, c->x, c->y, c->z,
        (f32)ms / 1000.0f);
    ambulator_puteum_gradui(ambulator_oppidum_puteus(
        &cursus->oppidi_onus), cursus->vicani.vita,
        (f32)ms / 1000.0f);
    si (!prope)
    {
        redde FALSUM;
    }
    ambulator_pingendum_ponere(&cursus->ambulator);
    redde VERUM;
}

b32
ambulator_nexus_oppidum_campanam_curare (
    Cursus* cursus,
       s64  ms)
{
    constans MundusLatusMontatio* m      = &cursus->ambulator.latus;
                             f32  gyrus  = MUNDUS_GYRUS;
         AmbulatorCampanaAuditor  auditor;
           AmbulatorCampanaMores  mores = cursus->constitutio.campana;

    si (!ambulator_in_terra(cursus) || !cursus->campana.valet)
    {
        redde FALSUM;
    }
    si (mundus_latus_visus_liber(m))
    {
        gyrus = m->lusor.oculi_gyrus;
    }
    gyrus           *= STEREOMETRIA_PI / 180.0f;
    auditor.x       = m->lusor.corpus.x;
    auditor.z       = m->lusor.corpus.z;
    auditor.ante_x  = (f32)sin((f64)gyrus);
    auditor.ante_z  = -(f32)cos((f64)gyrus);
    si (cursus->in_conclavi)
    {
        /* per parietes: languet, et acuta fere pereunt */
        mores.vox *= 0.45f;
        mores.aer *= 4.0f;
    }
    si (ambulator_campanam_gradui(&cursus->campana,
        &mores, &auditor, cursus->hora,
        cursus->horologium ? cursus->dies_secundae : 0.0f,
        (f32)ms / 1000.0f) > ZEPHYRUM)
    {
        imprimere("ambulator: campana: hora %.2f, ictus %u, auditi "
            "%u\n", (duplex)cursus->hora,
            (insignatus integer)cursus->campana.ictus,
            (insignatus integer)cursus->campana.auditi);
    }
    ambulator_pingendum_ponere(&cursus->ambulator);
    redde VERUM;
}

vacuum
ambulator_nexus_oppidum_fumaria_addere (
              Cursus* cursus,
    StatuaPictrixLux* lux)
{
    si (   cursus->fumaria.numerus == ZEPHYRUM
        || !ambulator_in_terra(cursus))
    {
        redde;
    }
    lux->vapores = cursus->vapores;
    lux->vaporum += fumarium_vapores(&cursus->fumaria.fumarium,
        cursus->vapores + lux->vaporum, ASPERGO_MAXIMA - lux->vaporum);
}

b32
ambulator_nexus_oppidum_in_vico (
    constans Cursus* cursus)
{
    constans MundusCorpus* c = &cursus->ambulator.latus.lusor.corpus;
       StereometriaVector  p;

    si (!cursus->oppidum_valet || cursus->oculus_vetus)
    {
        redde FALSUM;
    }
    p = oppidum_loci_in_oppidum(&cursus->oppidum, stereometria_vector(
        c->x, c->y, c->z));
    redde p.x > -VICI_SEMI && p.x < VICI_SEMI && p.z > VICI_SUPRA
        && p.z < VICI_INFRA;
}

/* foculus paulo ante personam primum positam, ubi solum liberum est */
interior vacuum
_foculum_ponere (
    Cursus* cursus)
{
    constans MundusLusor* l = &cursus->ambulator.latus.lusor;
      StereometriaVector  ante;
                     f32  y;
                     i32  k;

    cursus->foculus_ponendus = FALSUM;
    per (k = ZEPHYRUM; k < XVI; k++)
    {
        f32 x;
        f32 z;

        /* ad latus, ne persona ignem tegat; si truncus obstat, paulum
         * ultra quaeritur */
        ante = statua_oculi_axis(l->oculi_gyrus + 30.0f + (f32)((k + I)
            / II)
            * (k & I ? 14.0f : -14.0f), 0.0f);
        x = l->corpus.x + ante.x * 5.0f;
        z = l->corpus.z + ante.z * 5.0f;
        si (terrenum_tesserae_descensus(cursus->terra.tesserae, x, z,
            &y))
        {
            ambulator_lumina_foculum_ponere(&cursus->lumina, x, y, z);
            imprimere("ambulator: foculus: %.2f %.2f %.2f\n", (duplex)x,
                (duplex)y, (duplex)z);
            redde;
        }
    }
}

/* OPPIDUM NOCTU ET FOCULUS (-lumina-foris) */
interior vacuum
_lumina_parare (
    Cursus* cursus,
       i32  gradus)
{
    i32 k;

    si (!ambulator_lumina_parare(&cursus->lumina, cursus->piscina,
        cursus->pro.pictrix, cursus->terra.opifices,
        gradus))
    {
        fprintf(stderr, "ambulator: lumina foris parari non possunt\n");
        redde;
    }
    si (gradus > AMBULATOR_LUMINA_RES)
    {
        (vacuum)statua_pictrix_focos_praeparare(cursus->pro.sp);
    }
    si (cursus->oppidum_valet)
    {
        (vacuum)ambulator_lumina_oppidum_ponere(&cursus->lumina,
            cursus->piscina, &cursus->oppidum, cursus->oppidi_munia);
    }
    per (k = ZEPHYRUM; k < cursus->lumina.lucernarum; k++)
    {
        constans AmbulatorLucerna* l = &cursus->lumina.lucernae[k];

        imprimere("ambulator: lucerna %u: genus %d, %.2f %.2f %.2f\n",
            (insignatus integer)k, (integer)l->genus,
            (duplex)l->locus[ZEPHYRUM], (duplex)l->locus[I],
            (duplex)l->locus[II]);
    }
}

vacuum
ambulator_nexus_oppidum_lumina_eligere (
    Cursus* cursus)
{
    s32 gradus = cursus->luminum_datum >= ZEPHYRUM
        ? cursus->luminum_datum : pictura_noctis_gradus(
            &cursus->constitutio.pictura, cursus->tuber);

    si (   gradus > ZEPHYRUM && !cursus->luminum_tentatum
        && cursus->terra.tesserae && cursus->pro.sp)
    {
        cursus->luminum_tentatum = VERUM;
        _lumina_parare(cursus, (i32)gradus);
    }
    si (cursus->lumina.gradus != (i32)gradus)
    {
        ambulator_lumina_gradum_ponere(&cursus->lumina, (i32)gradus);
    }
}

vacuum
ambulator_nexus_oppidum_lumina_locare (
    Cursus* cursus)
{
    f32 foculi[AMBULATOR_FOCULI][III];
    i32 foculorum;

    ambulator_nexus_oppidum_lumina_eligere(cursus);
    si (cursus->lumina.gradus == AMBULATOR_LUMINA_NULLA)
    {
        redde;
    }
    si (cursus->foculus_ponendus)
    {
        _foculum_ponere(cursus);
    }
    foculorum = ambulator_castra_foci(&cursus->castra, foculi,
        AMBULATOR_FOCULI - I);
    /* castra lusoris ipsius */
    si (ambulator_pernox_sedet(&cursus->pernox))
    {
        foculi[foculorum][ZEPHYRUM]  = cursus->pernox.foci_locus.x;
        foculi[foculorum][I]         = cursus->pernox.foci_locus.y;
        foculi[foculorum][II]        = cursus->pernox.foci_locus.z;
        foculorum++;
    }
    ambulator_lumina_foculos_ponere(&cursus->lumina,
        (constans f32 (*)[III])foculi, foculorum);
    ambulator_lumina_locare(&cursus->lumina, cursus->horologium
        ? diurnum_status(cursus->hora).elevatio : 1.0f,
        (s32)(cursus->hora * 60.0f), ambulator_secundae_ludi(cursus),
        cursus->pro.index);
}

vacuum
ambulator_nexus_oppidum_lumina_accendere (
              Cursus* cursus,
    StatuaPictrixLux* lux)
{
    constans MundusLusor* l      = &cursus->ambulator.latus.lusor;
   constans StatuaLocata* omnes;
             LumenSeries  series[III];
                     f32  caput[III];

    si (   cursus->lumina.gradus == AMBULATOR_LUMINA_NULLA
        || !ambulator_in_terra(cursus))
    {
        redde;
    }
    omnes = statua_locatae_omnes(cursus->pro.index, NIHIL);
    series[ZEPHYRUM].locatae = omnes;
    series[ZEPHYRUM].numerus = cursus->partium_fines[PARS_RUPES];
    series[I].locatae         = omnes
        + cursus->partium_fines[PARS_GRAMEN];
    series[I].numerus         = cursus->partium_fines[PARS_ARBORES]
        - cursus->partium_fines[PARS_GRAMEN];
    series[II].locatae  = omnes + cursus->operum_primum;
    series[II].numerus  = cursus->operum_fixorum;
    caput[ZEPHYRUM]     = l->corpus.x;
    caput[I]            = l->corpus.y + l->forma.altitudo * 0.8f;
    caput[II]           = l->corpus.z;
    ambulator_lumina_accendere(&cursus->lumina, series, III, caput,
        lux);
    (vacuum)lucernam_lusoris_accendere(&cursus->lucerna,
        cursus->lumina.nox, ambulator_secundae_ludi(cursus), lux);
    cursus->lumina_scintillarum = ambulator_lumina_scintillas(
        &cursus->lumina, caput, cursus->lumina_scintillae, ZEPHYRUM,
        AMBULATOR_LUCERNAE_MAXIMAE + AMBULATOR_FOCULI);
    si (cursus->lumina_scintillarum > ZEPHYRUM)
    {
        lux->scintillae    = cursus->lumina_scintillae;
        lux->scintillarum  = cursus->lumina_scintillarum;
    }
    si (cursus->tempus.passus.activus)
    {
        /* pictura a celeritate filorum non pendet */
        lumen_campi_exspectare(cursus->lumina.campi);
    }
}
