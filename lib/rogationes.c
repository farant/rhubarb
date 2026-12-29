/* rogationes.c - portus verborum ludi; caput include/rogationes.h */
#include "rogationes.h"
#include "constitutio_rogatio.h"
#include <string.h>

s32
rogationes_aperire (
                  Rogationes* r,
    constans RogationesForma* forma,
          constans character* via)
{
    s32 tenens;

    r->forma        = *forma;
    r->auscultator  = NIHIL;
    tenens          = auscultator_tenens(via);
    si (tenens == ZEPHYRUM)
    {
        r->auscultator = auscultator_creare(via);
    }
    redde tenens;
}

vacuum
rogationes_curare (
    Rogationes* r)
{
    character linea[AUSCULTATOR_LINEA_MAXIMA];
    character responsum[ROGATIONES_RESPONSUM];

    si (   !r->auscultator
        || !auscultator_rogatum(r->auscultator, linea,
               AUSCULTATOR_LINEA_MAXIMA))
    {
        redde;
    }
    rogationes_respondere(&r->forma, linea, responsum,
        ROGATIONES_RESPONSUM);
    auscultator_respondere(r->auscultator, responsum);
}

vacuum
rogationes_claudere (
    Rogationes* r)
{
    auscultator_destruere(r->auscultator);
    r->auscultator = NIHIL;
}

/* textum addere si totus capit; aliter omittitur */
interior vacuum
_addere (
             character* responsum,
                   i32  capacitas,
    constans character* textus)
{
    si (strlen(responsum) + strlen(textus) < (size_t)capacitas)
    {
        strcat(responsum, textus);
    }
}

interior vacuum
_auxilium_scribere (
    constans RogationesForma* forma,
                   character* responsum,
                         i32  capacitas)
{
    i32 k;

    _addere(responsum, capacitas, "error: verbum ignotum\nverba: ");
    per (k = ZEPHYRUM; k < forma->verborum; k++)
    {
        si (k > ZEPHYRUM)
        {
            _addere(responsum, capacitas, ", ");
        }
        _addere(responsum, capacitas, forma->verba[k].forma);
    }
    si (forma->tabula)
    {
        si (forma->verborum > ZEPHYRUM)
        {
            _addere(responsum, capacitas, ", ");
        }
        _addere(responsum, capacitas, CONSTITUTIO_ROGATIO_FORMAE);
    }
    _addere(responsum, capacitas, "\n");
    si (forma->iussa)
    {
        _addere(responsum, capacitas, forma->iussa);
        _addere(responsum, capacitas, "\n");
    }
}

vacuum
rogationes_respondere (
    constans RogationesForma* forma,
          constans character* linea,
                   character* responsum,
                         i32  capacitas)
{
    i32 k;

    responsum[ZEPHYRUM] = '\0';
    si (forma->iussum && forma->iussum(forma->datum, linea, responsum,
            capacitas))
    {
        redde;
    }
    per (k = ZEPHYRUM; k < forma->verborum; k++)
    {
        constans RogatioVerbum* v = &forma->verba[k];
                        size_t  n = strlen(v->verbum);

        si (   strncmp(linea, v->verbum, n) == ZEPHYRUM
            && linea[n] == (v->argumentum ? ' ' : '\0'))
        {
            v->responsor(forma->datum,
                v->argumentum ? linea + n + I : "", responsum,
                capacitas);
            redde;
        }
    }
    si (!constitutio_rogationi_respondere(forma->tabula, linea,
            responsum, capacitas))
    {
        _auxilium_scribere(forma, responsum, capacitas);
    }
}
