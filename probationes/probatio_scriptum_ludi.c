/* probatio_scriptum_ludi.c - plagula C89 per officinam currens: porta,
 * memoria, plagula mutata, scripta prava; et scriptum verum
 * interpretatum idem agit ac compilatum */

#include "latina.h"
#include "chorda.h"
#include "credo.h"
#include "filum.h"
#include "piscina.h"
#include "scriptum_ludi.h"
#include <stdio.h>
#include <string.h>

/* scriptum verum, hic compilatum; porta eius infra */
void
gradus (void);
#include "../scripta/porta_ludi.h"
#include "../scripta/mola_insidians.c"

#define CAPUT_VERUM   "scripta/porta_ludi.h"
#define SCRIPTUM_MOLA "scripta/mola_insidians.c"

nomen structura {
    f64 distantia;
    f64 latus;
    f64 data;          /* mola.vertere ultima */
    i32 vocationes;
} Mundus;

hic_manens Mundus    _mundus;

interior vacuum
_mundum_vacare (
    CredoContextus* c)
{
    (vacuum)c;
    memset(&_mundus, ZEPHYRUM, magnitudo(_mundus));
}

interior b32
_petitum (
     ScriptumValor* exitus,
               f64  numerus)
{
    exitus->genus    = SCRIPTUM_NUMERUS;
    exitus->numerus  = numerus;
    redde VERUM;
}

interior b32
_distantia (
                    vacuum* contextus,
    constans ScriptumValor* argumenta,
                       i32  numerus,
             ScriptumValor* exitus)
{
    (vacuum)argumenta;
    redde numerus == ZEPHYRUM
        && _petitum(exitus, ((Mundus*)contextus)->distantia);
}

interior b32
_latus (
                    vacuum* contextus,
    constans ScriptumValor* argumenta,
                       i32  numerus,
             ScriptumValor* exitus)
{
    (vacuum)argumenta;
    redde numerus == ZEPHYRUM
        && _petitum(exitus, ((Mundus*)contextus)->latus);
}

interior b32
_signum (
                    vacuum* contextus,
    constans ScriptumValor* argumenta,
                       i32  numerus,
             ScriptumValor* exitus)
{
    (vacuum)contextus;
    (vacuum)argumenta;
    redde numerus == ZEPHYRUM && _petitum(exitus, 1.0);
}

interior b32
_vertere (
                    vacuum* contextus,
    constans ScriptumValor* argumenta,
                       i32  numerus,
             ScriptumValor* exitus)
{
    Mundus* m = (Mundus*)contextus;

    (vacuum)exitus;
    si (numerus != I || argumenta[ZEPHYRUM].genus != SCRIPTUM_NUMERUS)
    {
        redde FALSUM;
    }
    m->data = argumenta[ZEPHYRUM].numerus;
    m->vocationes++;
    redde VERUM;
}

/* porta scripti COMPILATI: memoria parva sua */
integer
porta (
    constans character* functio,
        constans Valor* argumenta,
               integer  numerus,
                 Valor* exitus)
{
    hic_manens character claves[VIII][XVI];
          hic_manens f64 numeri[VIII];
          hic_manens i32 clavium = ZEPHYRUM;
                     i32 k;

    (vacuum)numerus;
    si (strcmp(functio, "lusor.distantia") == ZEPHYRUM)
    {
        exitus->numerus = _mundus.distantia;
    }
    alioquin si (strcmp(functio, "lusor.latus") == ZEPHYRUM)
    {
        exitus->numerus = _mundus.latus;
    }
    alioquin si (strcmp(functio, "mola.signum") == ZEPHYRUM)
    {
        exitus->numerus = 1.0;
    }
    alioquin si (strcmp(functio, "mola.vertere") == ZEPHYRUM)
    {
        _mundus.data = argumenta[ZEPHYRUM].numerus;
    }
    alioquin
    {
        per (k = ZEPHYRUM; k < clavium; k++)
        {
            si (strcmp(claves[k], argumenta[ZEPHYRUM].litterae)
                == ZEPHYRUM)
            {
                frange;
            }
        }
        si (k == clavium)
        {
            strcpy(claves[k], argumenta[ZEPHYRUM].litterae);
            numeri[k] = 0.0;
            clavium++;
        }
        si (strcmp(functio, "memoria.scribere") == ZEPHYRUM)
        {
            numeri[k] = argumenta[I].numerus;
        }
        alioquin
        {
            exitus->numerus = numeri[k];
        }
    }
    redde I;
}

interior Scriptum*
_creare (
    CredoContextus* c)
{
    Scriptum* s = scriptum_creare(c->piscina, "gradus");

    si (   !s
        || !scriptum_functionem_addere(s, "lusor.distantia", _distantia,
               &_mundus)
        || !scriptum_functionem_addere(s, "lusor.latus", _latus,
               &_mundus)
        || !scriptum_functionem_addere(s, "mola.signum", _signum,
               &_mundus)
        || !scriptum_functionem_addere(s, "mola.vertere", _vertere,
               &_mundus))
    {
        redde NIHIL;
    }
    redde s;
}

/* caput verum et corpus datum in aream; redde viam scripti */
interior character*
_scribere (
        CredoContextus* c,
    constans character* corpus)
{
    character* via = (character*)piscina_allocare(c->piscina, DXII);
    character  caput[DXII];

    sprintf(caput, "%.480s/porta_ludi.h", credo_area(c));
    sprintf(via, "%.480s/proba.c", credo_area(c));
    si (   !filum_scribere(caput, filum_legere_totum(CAPUT_VERUM,
               c->piscina))
        || !filum_scribere_literis(via, corpus))
    {
        redde NIHIL;
    }
    redde via;
}

#define INITIUM  "#include \"porta_ludi.h\"\n"
#define NUMERARE(n) INITIUM \
    "void gradus(void)\n" \
    "{\n" \
    "    double k = memoriam_legere(\"k\") + " n ";\n" \
    "    memoriam_scribere(\"k\", k);\n" \
    "    dare(\"mola.vertere\", k);\n" \
    "}\n"

interior vacuum
_sectio_memoria (
    CredoContextus* c)
{
     Scriptum* s    = _creare(c);
    character* via  = _scribere(c, NUMERARE("1.0"));

    CREDO_NECESSE(s != NIHIL && via != NIHIL);
    CREDO_FALSUM(scriptum_vocare(s, ZEPHYRUM));

    CREDO_GRADUS("memoria manet et subiecto cuique sua est");
    CREDO_VERUM(scriptum_onerare(s, via));
    CREDO_VERUM(scriptum_vocare(s, ZEPHYRUM));
    CREDO_VERUM(scriptum_vocare(s, ZEPHYRUM));
    CREDO_VERUM(_mundus.data == 2.0);
    CREDO_VERUM(scriptum_vocare(s, VII));
    CREDO_VERUM(_mundus.data == 1.0);
    CREDO_VERUM(scriptum_instructiones(s) > ZEPHYRUM);

    CREDO_GRADUS("plagula mutata: novum statim, memoria manet");
    CREDO_VERUM(scriptum_renovare(s) == SCRIPTUM_IDEM);
    (vacuum)_scribere(c, NUMERARE("10.0"));
    CREDO_VERUM(scriptum_renovare(s) == SCRIPTUM_NOVUM);
    CREDO_VERUM(scriptum_renovare(s) == SCRIPTUM_IDEM);
    CREDO_VERUM(scriptum_vocare(s, ZEPHYRUM));
    CREDO_VERUM(_mundus.data == 12.0);

    CREDO_GRADUS("syntaxis fracta: scriptum prius pergit");
    (vacuum)_scribere(c, INITIUM "void gradus(void) { double k = ; }");
    CREDO_VERUM(scriptum_renovare(s) == SCRIPTUM_RECUSATUM);
    imprimere("causa: %s\n", scriptum_causa(s));
    CREDO_VERUM(strstr(scriptum_causa(s), "proba.c:2:") != NIHIL);
    CREDO_VERUM(scriptum_renovare(s) == SCRIPTUM_IDEM);
    CREDO_VERUM(scriptum_vocare(s, ZEPHYRUM));
    CREDO_VERUM(_mundus.data == 22.0);
    (vacuum)_scribere(c, INITIUM "void passus(void) { }\n");
    CREDO_VERUM(scriptum_renovare(s) == SCRIPTUM_RECUSATUM);
    CREDO_VERUM(strstr(scriptum_causa(s), "gradus") != NIHIL);
    CREDO_VERUM(scriptum_vocare(s, ZEPHYRUM));

    CREDO_GRADUS("memoria vacata");
    scriptum_memoriam_vacare(s);
    CREDO_VERUM(scriptum_vocare(s, ZEPHYRUM));
    CREDO_VERUM(_mundus.data == 10.0);
    scriptum_destruere(s);
}

interior vacuum
_sectio_pravum (
    CredoContextus* c)
{
     Scriptum* s = _creare(c);
    character* via;

    CREDO_NECESSE_NON_NIHIL(s);
    CREDO_FALSUM(scriptum_onerare(s, "scripta/nusquam.c"));
    CREDO_VERUM(strlen(scriptum_causa(s)) > ZEPHYRUM);

    CREDO_GRADUS("monstrator pravus: scriptum sistitur, linea dicitur");
    via = _scribere(c, INITIUM "void gradus(void)\n{\n"
        "    double* p = (double*)64;\n    *p = 1.0;\n}\n");
    CREDO_NECESSE(via != NIHIL && scriptum_onerare(s, via));
    CREDO_FALSUM(scriptum_vocare(s, ZEPHYRUM));
    imprimere("causa: %s\n", scriptum_causa(s));
    CREDO_VERUM(strstr(scriptum_causa(s), "proba.c:5:") != NIHIL);
    CREDO_FALSUM(scriptum_vocare(s, ZEPHYRUM));

    CREDO_GRADUS("ansa infinita modo sistitur");
    (vacuum)_scribere(c, INITIUM
        "void gradus(void)\n{\n    for (;;) { }\n}\n");
    CREDO_VERUM(scriptum_renovare(s) == SCRIPTUM_NOVUM);
    CREDO_FALSUM(scriptum_vocare(s, ZEPHYRUM));
    CREDO_VERUM(strstr(scriptum_causa(s), "modus") != NIHIL);
    CREDO_VERUM(scriptum_instructiones(s) == (i64)SCRIPTUM_MODUS);

    CREDO_GRADUS("functio ignota: titulus et linea scripti ipsius");
    (vacuum)_scribere(c, INITIUM
        "void gradus(void)\n{\n    dare(\"mola.cantare\", 1.0);\n}\n");
    CREDO_VERUM(scriptum_renovare(s) == SCRIPTUM_NOVUM);
    CREDO_FALSUM(scriptum_vocare(s, ZEPHYRUM));
    imprimere("causa: %s\n", scriptum_causa(s));
    CREDO_VERUM(strstr(scriptum_causa(s), "mola.cantare") != NIHIL);
    CREDO_VERUM(strstr(scriptum_causa(s), "proba.c:4:") != NIHIL);

    CREDO_GRADUS("ludus argumenta recusat");
    (vacuum)_scribere(c, INITIUM
        "void gradus(void)\n{\n    petere(\"mola.vertere\");\n}\n");
    CREDO_VERUM(scriptum_renovare(s) == SCRIPTUM_NOVUM);
    CREDO_FALSUM(scriptum_vocare(s, ZEPHYRUM));

    CREDO_GRADUS("plagulas non tangit");
    (vacuum)_scribere(c, INITIUM
        "extern int remove(const char* via);\n"
        "void gradus(void)\n{\n    remove(\"nusquam\");\n}\n");
    CREDO_VERUM(scriptum_renovare(s) == SCRIPTUM_NOVUM);
    CREDO_FALSUM(scriptum_vocare(s, ZEPHYRUM));

    CREDO_GRADUS("plagula emendata iterum currit");
    (vacuum)_scribere(c, NUMERARE("3.0"));
    CREDO_VERUM(scriptum_renovare(s) == SCRIPTUM_NOVUM);
    CREDO_VERUM(scriptum_vocare(s, ZEPHYRUM));
    CREDO_VERUM(_mundus.data == 3.0);
    CREDO_VERUM(strlen(scriptum_causa(s)) == ZEPHYRUM);
    scriptum_destruere(s);
}

/* lusor accedit, manet, abit: interpretatum et compilatum eadem dant */
interior vacuum
_sectio_mola (
    CredoContextus* c)
{
    Scriptum* s        = _creare(c);
         i32  minatur  = ZEPHYRUM;
         i32  ferit    = ZEPHYRUM;
         i64  summa    = ZEPHYRUM;
         i32  k;

    CREDO_NECESSE_NON_NIHIL(s);
    CREDO_NECESSE(scriptum_onerare(s, SCRIPTUM_MOLA));
    per (k = ZEPHYRUM; k < 600u; k++)
    {
        f64 interpretata;

        _mundus.distantia  = k < C ? 5.0 : (k < CCC ? 1.5 : 6.0);
        _mundus.latus      = k < CC ? -1.0 : 1.0;
        CREDO_NECESSE(scriptum_vocare(s, ZEPHYRUM));
        interpretata  = _mundus.data;
        summa         += scriptum_instructiones(s);
        gradus();
        si (interpretata != _mundus.data)
        {
            imprimere("DISPAR in gradu %u: %f %f\n", k, interpretata,
                _mundus.data);
        }
        CREDO_NECESSE(interpretata == _mundus.data);
        minatur += k > C && interpretata == 0.0 ? I : ZEPHYRUM;
        ferit   += interpretata < -2.0 || interpretata > 2.0 ? I
            : ZEPHYRUM;
    }
    imprimere("instructiones per gradum: %u; stat %u, ferit %u\n",
        (i32)(summa / 600u), minatur, ferit);
    CREDO_VERUM(ferit > XXX && minatur > C);
    scriptum_destruere(s);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "memoria", _sectio_memoria, _mundum_vacare, _mundum_vacare, NIHIL,
        NIHIL },
    { "pravum",  _sectio_pravum,  _mundum_vacare, _mundum_vacare, NIHIL,
        NIHIL },
    { "mola",    _sectio_mola,    _mundum_vacare, _mundum_vacare, NIHIL,
        NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

integer
principale (vacuum)
{
    redde credo_suitam_currere("scriptum_ludi", SECTIONES);
}
