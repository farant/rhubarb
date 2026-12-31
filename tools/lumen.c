/* lumen - pictura, pellicula et tempora lucis in conclavi
 *
 * Usus: bin/lumen [optiones]; vide _usus.
 */

/* <aedilis obiectum="build/fabrica/provenientia/lumen.c"/> */

#include "latina.h"
#include "captura.h"
#include "conclave.h"
#include "conclave_lumen.h"
#include "conclave_statua.h"
#include "conclave_visus.h"
#include "delineare_mandata.h"
#include "fenestra.h"
#include "focus_electio.h"
#include "opifices.h"
#include "oppidum_materia.h"
#include "piscina.h"
#include "proscaenium.h"
#include "provenientia.h"
#include "statua_locatae.h"
#include "statua_pictrix.h"
#include "statua_structor.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

externus constans ProvenientiaRelatio provenientia_lumen;

#define RES_MAXIMAE  XVI

nomen structura {
    constans character* exitus;
               integer  latitudo;
               integer  altitudo;
               integer  semen;
               integer  mensurae[III];
                   s32  hora;      /* 0 dies, I vesper, II nox */
                   b32  frigidus;
                   b32  speculum;
                   b32  persona;
              fluitans  locus[II];
                   b32  umbrae;    /* foci umbras iaciunt */
                   b32  taeda;     /* fax quae movetur */
              fluitans  tempus;
               integer  quadra;    /* pelliculae; I: imago */
                   b32  mensura;   /* tempora sola */
                   s32  resultus;  /* CONCLAVE_LUMEN_* */
                   f32  claritas;  /* 0 obscurum .. I clarum */
                   b32  clausa;    /* ianua clausa */
               integer  domus;     /* -I pistrinum, aut habitator */
               integer  ianua;     /* quadrum quo ianua clauditur */
} Optiones;

interior integer
_usus (vacuum)
{
    fprintf(stderr, "usage: lumen [-exitus FILE.png] [-magnitudo WxH]"
        " [-semen N]\n             [-hora dies|vesper|nox]"
        " [-frigidus] [-speculum]\n             [-mensurae W,D,DOOR]"
        " [-persona X,Z]\n             [-umbrae] [-taeda]"
        " [-tempus SECONDS]\n             [-quadra N]  frames at 30 per"
        " second, FILE_0000.png on\n             [-mensura]   GPU times"
        " only, no file\n             [-resultus nullus|memoria|cascadae]"
        " [-claritas 0..1] [-clausa]\n             [-domus 0..7]"
        "  0-5 homes, 6 smithy, 7 tavern\n             [-ianua N]"
        "  a door shuts at frame N: the longest frame\n");
    redde II;
}

interior b32
_optiones_legere (
       Optiones*  o,
        integer   argc,
      character** argv)
{
    integer k;

    memset(o, ZEPHYRUM, magnitudo(*o));
    o->exitus    = "build/conclave.png";
    o->latitudo  = 1600;
    o->altitudo  = 900;
    o->semen     = I;
    o->quadra    = I;
    o->claritas  = CONCLAVE_LUMINIS_CLARITAS;
    o->domus     = -I;
    o->tempus    = 1.0f;
    per (k = I; k < argc; k++)
    {
        constans character* t     = argv[k];
        constans character* v     = k + I < argc ? argv[k + I] : NIHIL;
                       b32  sola  = VERUM;

        si (strcmp(t, "-frigidus") == ZEPHYRUM)
        {
            o->frigidus = VERUM;
        }
        alioquin si (strcmp(t, "-speculum") == ZEPHYRUM)
        {
            o->speculum = VERUM;
        }
        alioquin si (strcmp(t, "-umbrae") == ZEPHYRUM)
        {
            o->umbrae = VERUM;
        }
        alioquin si (strcmp(t, "-taeda") == ZEPHYRUM)
        {
            o->taeda = VERUM;
        }
        alioquin si (strcmp(t, "-clausa") == ZEPHYRUM)
        {
            o->clausa = VERUM;
        }
        alioquin si (strcmp(t, "-mensura") == ZEPHYRUM)
        {
            o->mensura = VERUM;
        }
        alioquin
        {
            sola = FALSUM;
        }
        si (sola)
        {
            perge;
        }
        si (!v)
        {
            redde FALSUM;
        }
        k++;
        si (strcmp(t, "-exitus") == ZEPHYRUM)
        {
            o->exitus = v;
        }
        alioquin si (strcmp(t, "-quadra") == ZEPHYRUM && atoi(v) > 0)
        {
            o->quadra = atoi(v);
        }
        alioquin si (strcmp(t, "-claritas") == ZEPHYRUM)
        {
            o->claritas = (f32)atof(v);
        }
        alioquin si (strcmp(t, "-domus") == ZEPHYRUM)
        {
            o->domus = atoi(v);
        }
        alioquin si (strcmp(t, "-ianua") == ZEPHYRUM)
        {
            o->ianua = atoi(v);
        }
        alioquin si (strcmp(t, "-resultus") == ZEPHYRUM)
        {
            o->resultus = strcmp(v, "memoria") == ZEPHYRUM
                ? CONCLAVE_LUMEN_MEMORIA : strcmp(v, "cascadae")
                    == ZEPHYRUM
                ? CONCLAVE_LUMEN_CASCADAE : CONCLAVE_LUMEN_NULLUM;
        }
        alioquin si (strcmp(t, "-tempus") == ZEPHYRUM)
        {
            o->tempus = (fluitans)atof(v);
        }
        alioquin si (strcmp(t, "-semen") == ZEPHYRUM)
        {
            o->semen = atoi(v);
        }
        alioquin si (strcmp(t, "-hora") == ZEPHYRUM)
        {
            o->hora = strcmp(v, "nox") == ZEPHYRUM ? II : strcmp(v,
                "vesper") == ZEPHYRUM ? I : ZEPHYRUM;
        }
        alioquin si (   strcmp(t, "-magnitudo") == ZEPHYRUM
                     && sscanf(v, "%dx%d", &o->latitudo, &o->altitudo)
                         == II
                     && o->latitudo >= 160 && o->latitudo <= 7680
                     && o->altitudo >= 90 && o->altitudo <= 4320)
        {
            perge;
        }
        alioquin si (   strcmp(t, "-mensurae") == ZEPHYRUM
                     && sscanf(v, "%d,%d,%d", &o->mensurae[ZEPHYRUM],
                            &o->mensurae[I], &o->mensurae[II]) == III)
        {
            perge;
        }
        alioquin si (   strcmp(t, "-persona") == ZEPHYRUM
                     && sscanf(v, "%f,%f", &o->locus[ZEPHYRUM],
                            &o->locus[I]) == II)
        {
            o->persona = VERUM;
        }
        alioquin
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

interior vacuum
_locare (
             Piscina* piscina,
       StatuaLocatae* index,
     constans Statua* statua,
                 f32  x,
                 f32  y,
                 f32  z)
{
    StereometriaMatrix* matrices;
          StatuaLocata  l;

    si (!statua)
    {
        redde;
    }
    memset(&l, ZEPHYRUM, magnitudo(l));
    l.statua    = statua;
    matrices    = (StereometriaMatrix*)piscina_allocare(piscina,
        statua->nodorum * magnitudo(StereometriaMatrix));
    si (!matrices)
    {
        redde;
    }
    statua_positura(statua, -I, 0.0f, matrices);
    l.matrices  = matrices;
    l.locatio   = stereometria_translatio(stereometria_vector(x, y, z));
    (vacuum)statua_locatae_addere(index, &l);
}

interior StatuaLocata
_locare_iterum (
             Piscina* piscina,
     constans Statua* statua)
{
    StereometriaMatrix* matrices;
          StatuaLocata  l;

    memset(&l, ZEPHYRUM, magnitudo(l));
    l.statua  = statua;
    matrices  = (StereometriaMatrix*)piscina_allocare_ordinatum(piscina,
        statua->nodorum * magnitudo(StereometriaMatrix), VIII);
    si (matrices)
    {
        statua_positura(statua, -I, 0.0f, matrices);
    }
    l.matrices  = matrices;
    l.locatio   = stereometria_identitas();
    redde l;
}

/* mensura humana, dum persona vera deest */
interior Statua*
_homunculus (
    Piscina* piscina)
{
    StatuaStructor* s      = statua_structor_creare(piscina);
               s32  vestis = statua_structor_materia(s, 56.0f, 104.0f,
                   176.0f, FALSUM);
               s32 cutis = statua_structor_materia(s, 232.0f, 196.0f,
                   150.0f, FALSUM);

    statua_structor_tubus(s, vestis, stereometria_vector(0.0f, 0.0f,
        0.0f), 0.32f, stereometria_vector(0.0f, 1.45f, 0.0f), 0.2f, X,
        0.0f, 1.0f, VERUM);
    statua_structor_gleba(s, cutis, stereometria_vector(0.0f, 1.72f,
        0.0f), stereometria_vector(0.24f, 0.28f, 0.24f), 0.0f, I);
    redde statua_structor_finire(s);
}

interior ConclaveStatus
_status (
    constans Optiones* o,
         StatuaOculus* oculus)
{
    hic_manens constans f32 SOLES[III][III] = {
        { 2.6f, 2.35f, 1.9f }, { 2.0f, 1.05f, 0.45f },
        { 0.05f, 0.07f, 0.12f }
    };
    hic_manens constans f32 CAELA[III][III] = {
        { 0.3f, 0.4f, 0.6f }, { 0.16f, 0.16f, 0.24f },
        { 0.015f, 0.025f, 0.05f }
    };
    ConclaveStatus s;

    memset(&s, ZEPHYRUM, magnitudo(s));
    s.foris = statua_pictrix_lux_ordinaria();
    memcpy(s.foris.sol, SOLES[o->hora], magnitudo(s.foris.sol));
    memcpy(s.foris.caelum, CAELA[o->hora], magnitudo(s.foris.caelum));
    memcpy(s.foris.humus, CAELA[o->hora], magnitudo(s.foris.humus));
    s.obscuritas         = (f32)o->hora * 0.5f;
    s.viget              = !o->frigidus;
    oculus->illuminatum  = VERUM;
    oculus->lux          = o->hora == I ? stereometria_vector(-0.7f,
        0.42f, 1.0f) : stereometria_vector(-0.45f, 0.95f, 0.8f);
    redde s;
}

/* pes eius qui taedam fert */
interior vacuum
_gressus (
    constans Conclave* c,
                  f64  tempus,
                  f32* pes)
{
    f32 lata   = (f32)c->petitio.latitudo / (f32)CONCLAVE_UNITAS;
    f32 longa  = (f32)c->petitio.profunditas / (f32)CONCLAVE_UNITAS;

    pes[ZEPHYRUM]  = lata * (0.5f + 0.3f * (f32)cos(tempus * 0.8));
    pes[II]        = -longa * (0.42f + 0.25f * (f32)sin(tempus * 0.8));
    pes[I]         = (f32)conclave_pavimentum(c, (s32)(pes[ZEPHYRUM]
        * (f32)CONCLAVE_UNITAS), (s32)(pes[II] * (f32)CONCLAVE_UNITAS))
        / (f32)CONCLAVE_UNITAS;
}

/* fax quae per conclave fertur: orbis tardus supra mensam */
interior vacuum
_taedam_addere (
     constans Conclave* c,
     constans Optiones* o,
                   f64  tempus,
      StatuaPictrixLux* lux)
{
    StatuaPictrixFocus* f = &lux->foci[ZEPHYRUM];

    lux->foci_numerus = lux->foci_numerus < STATUA_PICTRIX_FOCI
        ? lux->foci_numerus + I : STATUA_PICTRIX_FOCI;
    memmove(f + I, f, (lux->foci_numerus - I) * magnitudo(*f));
    memset(f, ZEPHYRUM, magnitudo(*f));
    _gressus(c, tempus, f->locus);
    f->locus[ZEPHYRUM]  += 0.42f;
    f->locus[I]         += 1.95f;
    f->radius           = 8.0f;
    f->lux[ZEPHYRUM]    = 2.4f;
    f->lux[I]           = 1.3f;
    f->lux[II]          = 0.5f;
    f->semidiametrum    = o->umbrae ? 0.08f : 0.0f;
    focus_micare(f, FOCUS_TAEDA, 31u, tempus);
}

/* taeda ipsa: flamma super hastile, origo in flamma */
interior Statua*
_taeda (
    Piscina* piscina)
{
    StatuaStructor* s = statua_structor_creare(piscina);
               s32  m = statua_structor_materia(s, 74.0f, 48.0f, 28.0f,
                   FALSUM);
               s32 flamma = statua_structor_materia(s, 255.0f, 190.0f,
                   92.0f, VERUM);
            Statua* statua;

    statua_structor_tubus(s, m, stereometria_vector(-0.12f, -0.95f,
        0.0f), 0.035f, stereometria_vector(-0.01f, -0.12f, 0.0f),
        0.05f, VI, 0.0f, 1.0f, VERUM);
    statua_structor_gleba(s, flamma, stereometria_vector(0.0f, 0.02f,
        0.0f), stereometria_vector(0.075f, 0.16f, 0.075f), 0.1f, II);
    statua  = statua_structor_finire(s);
    si (statua && flamma >= ZEPHYRUM)
    {
        statua->materiae[flamma].emissiva    = VERUM;
        statua->materiae[flamma].sine_umbra  = VERUM;
    }
    redde statua;
}

/* valva ianuae clausae */
interior Statua*
_valva (
              Piscina* piscina,
    constans Conclave* c)
{
    StatuaStructor* s = statua_structor_creare(piscina);
               s32  m = statua_structor_materia(s, 92.0f, 58.0f, 34.0f,
                   FALSUM);
               f32 u = (f32)CONCLAVE_UNITAS;

    statua_structor_capsa(s, m, stereometria_vector(
        (f32)c->petitio.ianua.x / u, 0.0f, 0.2f),
        stereometria_vector((f32)c->petitio.ianua.semi * 2.0f / u,
            (f32)c->petitio.ianua.summum / u, 0.3f));
    redde statua_structor_finire(s);
}

interior b32
_pingere (
             Piscina* piscina,
         Proscaenium* pro,
   constans Optiones* o)
{
       ConclavePetitio  p;
              Conclave  c;
       ConclaveStatuae  statuae;
      ConclaveTexturae  texturae;
         TexturaGenita  tectorium;
        OppidumMateria* materia;
          StatuaOculus  oculus;
        ConclaveStatus  status;
      StatuaPictrixLux  lux;
   StatuaPictrixNumeri  numeri;
               Captura  captura;
                   s64  tempora[III];
                   i32  k;
                   i32  j;
    /* cascadae repercussiones per quadra accumulant */
                   i32 primum = o->resultus
                       == CONCLAVE_LUMEN_CASCADAE ? XII
                       : II;
                   f64 resultus_ms = 0.0;
                   i32 quadra = o->mensura ? 240u
                       : (i32)o->quadra + primum;
                   f64  summae[PICTRIX_HOROLOGIA];
                   i32  lecta = ZEPHYRUM;
                   f64  tempus;
             character  via[512];
         ConclaveLumen* lumen;
              Opifices* opifices;
                Statua* valva;
                   b32  valva_adest  = o->clausa;
                   f64  computandi   = 0.0;
                   f64  longissimum  = 0.0;
                   i32  mutata       = ZEPHYRUM;
                   i32  parata       = ZEPHYRUM;
               clock_t  t;
          StatuaLocata  fixae[III];
          StatuaLocata  locatae[RES_MAXIMAE];
                   i32  locatarum = ZEPHYRUM;
           PictrixOrdo* ordo;

    conclave_petitio_ordinaria(&p);
    p.semen = (i32)o->semen;
    si (o->mensurae[ZEPHYRUM])
    {
        p.latitudo     = (s32)o->mensurae[ZEPHYRUM];
        p.profunditas  = (s32)o->mensurae[I];
        p.ianua.x      = (s32)o->mensurae[II];
    }
    si (o->domus >= ZEPHYRUM)
    {
        p.furnus_x   = -I;
        memset(&p.taberna, ZEPHYRUM, magnitudo(p.taberna));
        p.munus      = o->domus == VI ? CONCLAVE_FERRARIA
            : o->domus == VII ? CONCLAVE_CAUPONA : CONCLAVE_DOMUS;
        p.habitator  = (s32)(o->domus % VI);
        p.focus      = o->semen & I;
    }
    si (o->speculum)
    {
        p.ianua.x    = p.latitudo - p.ianua.x;
        p.furnus_x   = p.latitudo - p.furnus_x;
        p.taberna.x  = p.latitudo - p.taberna.x;
        p.fenestrae[ZEPHYRUM].x  = p.latitudo
            - p.fenestrae[ZEPHYRUM].x;
    }
    materia = (OppidumMateria*)piscina_allocare(piscina,
        magnitudo(*materia));
    si (   !conclave_disponere(&p, &c)
        || !oppidum_materiam_generare(piscina, NIHIL, I, materia))
    {
        redde FALSUM;
    }
    tectorium.color     = materia->tectorium[ZEPHYRUM];
    tectorium.normales  = materia->tectorium_normales;
    tectorium.physica   = materia->tectorium_physica;
    texturae.lapis      = &materia->opus;
    texturae.lignum     = &materia->lignum;
    texturae.tectorium  = &tectorium;
    tempora[ZEPHYRUM]   = fenestra_tempus_ms();
    si (!conclave_statuas_struere(piscina, &c, &texturae, &statuae))
    {
        redde FALSUM;
    }
    tempora[I]  = fenestra_tempus_ms();
    memset(&oculus, ZEPHYRUM, magnitudo(oculus));
    status  = _status(o, &oculus);
    lux     = conclave_lux(&c, &status);
    statua_locatae_vacare(pro->index);
    _locare(piscina, pro->index, statuae.fixa, 0.0f, 0.0f, 0.0f);
    _locare(piscina, pro->index, statuae.perpetua, 0.0f, 0.0f, 0.0f);
    fixae[ZEPHYRUM]  = _locare_iterum(piscina, statuae.fixa);
    fixae[I]         = _locare_iterum(piscina, statuae.perpetua);
    valva            = _valva(piscina, &c);
    fixae[II]        = _locare_iterum(piscina, valva);
    si (o->clausa)
    {
        _locare(piscina, pro->index, valva, 0.0f, 0.0f, 0.0f);
    }
    opifices  = opifices_creare(I, piscina);
    lumen     = conclave_lumen_creare(piscina, pro->pictrix, opifices);
    si (!lumen)
    {
        redde FALSUM;
    }
    si (status.viget)
    {
        _locare(piscina, pro->index, statuae.ignis, 0.0f, 0.0f, 0.0f);
    }
    si (conclave_lucernae_ardent(&status))
    {
        _locare(piscina, pro->index, statuae.lucernae, 0.0f, 0.0f,
            0.0f);
    }
    si (o->persona)
    {
        _locare(piscina, pro->index, _homunculus(piscina),
            (f32)o->locus[ZEPHYRUM], 0.0f, (f32)o->locus[I]);
    }
    conclave_oculum_ponere(&c, o->persona ? (f32)o->locus[ZEPHYRUM]
        : (f32)c.petitio.latitudo * 0.5f / (f32)CONCLAVE_UNITAS, 0.0f,
        o->persona ? (f32)o->locus[I] : -(f32)c.petitio.profunditas
        * 0.5f / (f32)CONCLAVE_UNITAS, (f32)o->latitudo
        / (f32)o->altitudo, &oculus);
    si (o->taeda)
    {
        _locare(piscina, pro->index, _homunculus(piscina), 0.0f, 0.0f,
            0.0f);
        _locare(piscina, pro->index, _taeda(piscina), 0.0f, 0.0f, 0.0f);
    }
    si (statua_locatae_parare(pro->index, pro->sp) != ZEPHYRUM)
    {
        redde FALSUM;
    }
    {
        constans StatuaLocata* omnes = statua_locatae_omnes(pro->index,
            &locatarum);

        locatarum = locatarum < RES_MAXIMAE ? locatarum : RES_MAXIMAE;
        memcpy(locatae, omnes, locatarum * magnitudo(StatuaLocata));
    }
    tempora[II] = fenestra_tempus_ms();
    memset(&captura, ZEPHYRUM, magnitudo(captura));
    memset(summae, ZEPHYRUM, magnitudo(summae));
    ordo = statua_pictrix_ordo(pro->sp);
    /* quadra duo prima: umbratores parantur */
    per (k = ZEPHYRUM; k < quadra; k++)
    {
        tempus  = (f64)o->tempus + (f64)(k > primum ? k - primum
            : ZEPHYRUM)
            / 30.0;
        lux     = conclave_lux(&c, &status);
        si (o->taeda)
        {
            f32 pes[III];

            _gressus(&c, tempus, pes);
            _taedam_addere(&c, o, tempus, &lux);
            locatae[locatarum - II].locatio = stereometria_translatio(
                stereometria_vector(pes[ZEPHYRUM], pes[I], pes[II]));
            locatae[locatarum - I].locatio = stereometria_translatio(
                stereometria_vector(lux.foci[ZEPHYRUM].locus[ZEPHYRUM],
                    lux.foci[ZEPHYRUM].locus[I],
                    lux.foci[ZEPHYRUM].locus[II]));
            statua_locatae_vacare(pro->index);
            (vacuum)statua_locatae_seriem_addere(pro->index, locatae,
                locatarum);
        }
        si (   o->ianua > ZEPHYRUM && !valva_adest
            && k == primum + (i32)o->ianua)
        {
            valva_adest  = VERUM;
            mutata       = k;
            (vacuum)statua_pictrix_parare(pro->sp, valva);
            (vacuum)statua_locatae_addere(pro->index, &fixae[II]);
        }
        t = clock();
        si (   o->resultus != CONCLAVE_LUMEN_NULLUM
            && (k == ZEPHYRUM || (k == mutata && mutata))
            && !conclave_lumen_petere(lumen, &c, fixae, II
                + (valva_adest ? I : ZEPHYRUM), oculus.lux,
                o->resultus))
        {
            redde FALSUM;
        }
        si (k == ZEPHYRUM)
        {
            dum (!conclave_lumen_curare(lumen))
            {
                /* initium: lux tota ante imaginem primam */
            }
            imprimere("  lux prima parata post %ld ms\n",
                (longus)((clock() - t) * M / CLOCKS_PER_SEC));
            t = clock();
        }
        alioquin si (conclave_lumen_curare(lumen) && mutata && !parata)
        {
            parata = k;
        }
        status.tempus = (f32)tempus;
        si (!pictrix_quadrum_incipere(pro->pictrix, RGB(ZEPHYRUM,
            ZEPHYRUM, ZEPHYRUM)))
        {
            redde FALSUM;
        }
        pictrix_horologium_incipere(pro->pictrix, ZEPHYRUM);
        (vacuum)conclave_lumen_accendere(lumen, &c, &status, oculus.lux,
            o->claritas, &lux);
        pictrix_horologium_finire(pro->pictrix, ZEPHYRUM);
        si (k > primum)
        {
            f64 ms = (f64)(clock() - t) * 1000.0 / (f64)CLOCKS_PER_SEC;

            computandi   += ms;
            longissimum  = ms > longissimum ? ms : longissimum;
        }
        per (j = ZEPHYRUM; j < lux.foci_numerus && !o->umbrae; j++)
        {
            lux.foci[j].semidiametrum = 0.0f;
        }
        si (!statua_locatae_scaenam_pingere(pro->index, pro->sp,
                   &oculus, ZEPHYRUM, ZEPHYRUM, (i32)o->latitudo,
                   (i32)o->altitudo, &lux, &numeri))
        {
            redde FALSUM;
        }
        si (k >= primum && !o->mensura)
        {
            si (o->quadra > I)
            {
                sprintf(via, "%.480s_%04d.png", o->exitus,
                    (integer)(k - primum));
            }
            alioquin
            {
                sprintf(via, "%.500s", o->exitus);
            }
            si (!captura_quadrum_scribere(&captura, pro->pictrix,
                piscina, via))
            {
                redde FALSUM;
            }
        }
        (vacuum)pictrix_praesentare(pro->pictrix);
        si (o->mensura)
        {
            /* ut in ludo: quadra LX per secundam. Sine mora horologia
             * machinae numquam leguntur */
            fenestra_dormire(XV * M);
        }
        si (o->mensura && k >= 40u)
        {
            per (j = ZEPHYRUM; j < pictrix_ordo_transitus(ordo); j++)
            {
                f64 ms = pictrix_ordo_transitus_ms(ordo, j);

                summae[j] += ms > 0.0 ? ms : 0.0;
            }
            lecta++;
            resultus_ms += pictrix_horologium_ms(pro->pictrix,
                ZEPHYRUM);
        }
    }
    si (lecta > ZEPHYRUM)
    {
        f64 summa = 0.0;

        per (j = ZEPHYRUM; j < pictrix_ordo_transitus(ordo); j++)
        {
            imprimere("  %-16s %7.3f ms\n",
                pictrix_ordo_transitus_titulus(ordo, j),
                summae[j] / (f64)lecta);
            summa += summae[j] / (f64)lecta;
        }
        si (o->resultus != CONCLAVE_LUMEN_NULLUM)
        {
            f64 ms = resultus_ms / (f64)lecta;

            imprimere("  %-16s %7.3f ms, in filo ludi %7.3f ms\n",
                "resultus", ms, computandi / (f64)(quadra
                    - primum - I));
            summa += ms;
        }
        imprimere("  %-16s %7.3f ms, focorum %u, trianguli %u\n",
            "summa", summa, (insignatus integer)numeri.focorum,
            (insignatus integer)numeri.trianguli_focorum);
    }
    si (o->mensura || mutata)
    {
        imprimere("  lux in filo ludi: quadrum longissimum %.2f ms",
            longissimum);
        si (mutata)
        {
            imprimere("; ianua clausa: lux nova post %u quadra",
                (insignatus integer)(parata - mutata));
        }
        imprimere("\n");
    }
    conclave_lumen_destruere(lumen);
    opifices_destruere(opifices);
    imprimere("lumen: res %d, vitia %d, triangula %u, structum %ld ms,"
        " in machinam %ld ms, partes %u, foci %u\n", (integer)c.rerum,
        (integer)conclave_iudicare(&c),
        (insignatus integer)statuae.triangula,
        (longus)(tempora[I] - tempora[ZEPHYRUM]),
        (longus)(tempora[II] - tempora[I]),
        (insignatus integer)numeri.trianguli,
        (insignatus integer)lux.foci_numerus);
    redde VERUM;
}

s32
principale (
      integer   argc,
    character** argv)
{
                Optiones  o;
                 Piscina* piscina;
             Proscaenium  pro;
    FenestraConfiguratio  configuratio;
     ProscaeniumOptiones  optiones;
                     b32  bene;

    si (provenientia_respondere((s32)argc, argv, &provenientia_lumen))
    {
        redde ZEPHYRUM;
    }
    si (!_optiones_legere(&o, argc, argv))
    {
        redde _usus();
    }
    piscina = piscina_generare_dynamicum("conclave", M * M);
    memset(&pro, ZEPHYRUM, magnitudo(pro));
    memset(&configuratio, ZEPHYRUM, magnitudo(configuratio));
    memset(&optiones, ZEPHYRUM, magnitudo(optiones));
    configuratio.titulus               = "Conclave";
    configuratio.latitudo              = (i32)o.latitudo;
    configuratio.altitudo              = (i32)o.altitudo;
    configuratio.vexilla               = FENESTRA_OCCULTA;
    optiones.pictrix.umbratorum_sedes  = PROSCAENII_UMBRATORES;
    optiones.pictrix.latitudo          = (i32)o.latitudo;
    optiones.pictrix.altitudo          = (i32)o.altitudo;
    optiones.pictiones                 = 1024u;
    optiones.locatae                   = XVI;
    bene = proscaenium_fenestram_aperire(&pro, piscina, &configuratio)
        && proscaenium_pictricem_aperire(&pro, piscina, &optiones)
        && _pingere(piscina, &pro, &o);
    si (!bene)
    {
        fprintf(stderr, "lumen: the picture could not be made\n");
    }
    (vacuum)proscaenium_claudere(&pro);
    piscina_destruere(piscina);
    redde bene ? ZEPHYRUM : I;
}
