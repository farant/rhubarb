/* porta_ludi.h - quae scriptum ludi videt
 *
 * Scriptum C89 purum est et hoc caput solum includit. Ludum per
 * functionem UNAM attingit (porta); functiones infra eam vestiunt.
 * Quae nomina ludus praebeat, in capite scripti cuiusque dicitur.
 *
 * STATUS in memoria ludi habitat (memoriam_legere / _scribere), non in
 * variabilibus staticis: scriptum mutatum dum luditur iterum legitur,
 * et memoria manet. Clavis ignota zephyrum est. Memoria cuiusque rei
 * (molae cuiusque) sua est.
 */

#ifndef PORTA_LUDI_H
#define PORTA_LUDI_H

#define PORTA_NIHIL     0
#define PORTA_NUMERUS   1
#define PORTA_LITTERAE  2

typedef struct {
           int  genus;
        double  numerus;
    const char* litterae;
} Valor;

/* ludus eam praebet; functio ignota scriptum sistit */
extern int
porta (
     const char* functio,
    const Valor* argumenta,
            int  numerus,
          Valor* exitus);

/* numerum a ludo petere */
static double
petere (
    const char* functio)
{
    Valor exitus;

    exitus.numerus = 0.0;
    porta(functio, 0, 0, &exitus);
    return exitus.numerus;
}

/* numerum ludo dare */
static void
dare (
    const char* functio,
        double  numerus)
{
    Valor argumentum;
    Valor exitus;

    argumentum.genus     = PORTA_NUMERUS;
    argumentum.numerus   = numerus;
    argumentum.litterae  = 0;
    porta(functio, &argumentum, 1, &exitus);
}

static double
memoriam_legere (
    const char* clavis)
{
    Valor argumentum;
    Valor exitus;

    argumentum.genus     = PORTA_LITTERAE;
    argumentum.numerus   = 0.0;
    argumentum.litterae  = clavis;
    exitus.numerus       = 0.0;
    porta("memoria.legere", &argumentum, 1, &exitus);
    return exitus.numerus;
}

static void
memoriam_scribere (
    const char* clavis,
        double  numerus)
{
    Valor argumenta[2];
    Valor exitus;

    argumenta[0].genus     = PORTA_LITTERAE;
    argumenta[0].numerus   = 0.0;
    argumenta[0].litterae  = clavis;
    argumenta[1].genus     = PORTA_NUMERUS;
    argumenta[1].numerus   = numerus;
    argumenta[1].litterae  = 0;
    porta("memoria.scribere", argumenta, 2, &exitus);
}

#endif /* PORTA_LUDI_H */
