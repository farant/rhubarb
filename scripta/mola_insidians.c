/* mola_insidians.c - MOLA INSIDIATUR: trabs pontis lente vertitur;
 * cum lusor prope venit, sistit (signum!), deinde contra eum celeriter
 * vertitur; post ictum quiescit et iterum lente it.
 *
 * Ludus hanc functionem quoque gradu (LX per secundam) semel pro mola
 * quaque vocat. Numeros infra muta et serva: ludus currens intra
 * semisecundam novos sumit.
 *
 * Ludus praebet:
 *   lusor.distantia   metra a stipite ad lusorem proximum
 *   lusor.latus       1 aut -1: quo trabs verti debeat ut lusorem
 *                     via brevissima feriat
 *   mola.signum       1 aut -1: quo mola haec sponte vertatur
 *   mola.vertere      radiantes per secundam, quos mola petat
 */

#include "porta_ludi.h"

#define LENTE      0.9     /* radiantes per secundam */
#define CELERITER  3.0
#define PROPE      2.6     /* metra; trabs ipsa 1.75 */
#define SIGNUM     30.0    /* gradus quibus ante ictum stat */
#define ICTUS      40.0    /* gradus quibus celeriter vertitur */
#define QUIES      75.0

#define VAGATUR    0.0
#define MINATUR    1.0
#define FERIT      2.0
#define QUIESCIT   3.0

static void
transire (
    double status,
    double mora)
{
    memoriam_scribere("status", status);
    memoriam_scribere("mora", mora);
}

void
gradus (void)
{
    double status  = memoriam_legere("status");
    double mora    = memoriam_legere("mora");

    if (status == VAGATUR)
    {
        dare("mola.vertere", LENTE * petere("mola.signum"));
        if (petere("lusor.distantia") < PROPE)
        {
            transire(MINATUR, SIGNUM);
        }
        return;
    }
    if (mora > 0.0)
    {
        memoriam_scribere("mora", mora - 1.0);
    }
    else if (status == MINATUR)
    {
        memoriam_scribere("latus", petere("lusor.latus"));
        transire(FERIT, ICTUS);
        status = FERIT;
    }
    else if (status == FERIT)
    {
        transire(QUIESCIT, QUIES);
        status = QUIESCIT;
    }
    else
    {
        transire(VAGATUR, 0.0);
    }
    dare("mola.vertere", status == FERIT
        ? CELERITER * memoriam_legere("latus") : 0.0);
}
