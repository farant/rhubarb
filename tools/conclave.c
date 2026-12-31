/* tools/conclave.c - CONCLAVIUM imagines sine ludo (conclave.h)
 *
 * Usus:
 *   bin/conclave [-exitus VIA.png] [-magnitudo LxA] [-semen N]
 *                [-hora dies|vesper|nox] [-frigidus]
 *                [-mensurae LATA,LONGA,IANUA] [-speculum]
 *                [-persona X,Z]
 *
 * Fenestra occulta: imago una, deinde finis. -frigidus: furnus
 * exstinctus. -speculum: furnus ad alterum parietem.
 * Exitus: 0 | 1 fractum | 2 usus pravus.
 */

/* <aedilis obiectum="build/fabrica/provenientia/conclave.c"/> */

#include "latina.h"
#include "captura.h"
#include "conclave.h"
#include "conclave_statua.h"
#include "conclave_visus.h"
#include "delineare_mandata.h"
#include "fenestra.h"
#include "oppidum_materia.h"
#include "piscina.h"
#include "proscaenium.h"
#include "provenientia.h"
#include "statua_locatae.h"
#include "statua_pictrix.h"
#include "statua_structor.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

externus constans ProvenientiaRelatio provenientia_conclave;

nomen structura {
    constans character* exitus;
               integer  latitudo;
               integer  altitudo;
               integer  semen;
               integer  mensurae[III];
               integer  domus;     /* -I pistrinum, aut habitator */
                   s32  hora;      /* 0 dies, I vesper, II nox */
                   b32  frigidus;
                   b32  speculum;
                   b32  persona;
              fluitans  locus[II];
} Optiones;

interior integer
_usus (vacuum)
{
    fprintf(stderr,
        "usage: conclave [-exitus FILE.png] [-magnitudo WxH]"
        " [-semen N]\n                [-hora dies|vesper|nox]"
        " [-frigidus] [-speculum]\n                [-mensurae W,D,DOOR]"
        " [-persona X,Z] [-domus 0..7]\n");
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
    o->domus     = -I;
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
        alioquin si (strcmp(t, "-semen") == ZEPHYRUM)
        {
            o->semen = atoi(v);
        }
        alioquin si (strcmp(t, "-domus") == ZEPHYRUM)
        {
            o->domus = atoi(v);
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
        p.munus      = o->domus == VI ? CONCLAVE_FERRARIA : o->domus
            == VII
            ? CONCLAVE_CAUPONA : CONCLAVE_DOMUS;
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
    si (statua_locatae_parare(pro->index, pro->sp) != ZEPHYRUM)
    {
        redde FALSUM;
    }
    tempora[II] = fenestra_tempus_ms();
    memset(&captura, ZEPHYRUM, magnitudo(captura));
    /* quadra aliquot: umbratores primo quadro parantur */
    per (k = ZEPHYRUM; k < III; k++)
    {
        si (   !pictrix_quadrum_incipere(pro->pictrix, RGB(ZEPHYRUM,
                   ZEPHYRUM, ZEPHYRUM))
            || !statua_locatae_scaenam_pingere(pro->index, pro->sp,
                   &oculus, ZEPHYRUM, ZEPHYRUM, (i32)o->latitudo,
                   (i32)o->altitudo, &lux, &numeri))
        {
            redde FALSUM;
        }
        si (   k == II
            && !captura_quadrum_scribere(&captura, pro->pictrix,
                   piscina, o->exitus))
        {
            redde FALSUM;
        }
        (vacuum)pictrix_praesentare(pro->pictrix);
    }
    imprimere("conclave: res %d, vitia %d, triangula %u, structum %ld ms,"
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

    si (provenientia_respondere((s32)argc, argv,
        &provenientia_conclave))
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
        fprintf(stderr, "conclave: the picture could not be made\n");
    }
    (vacuum)proscaenium_claudere(&pro);
    piscina_destruere(piscina);
    redde bene ? ZEPHYRUM : I;
}
