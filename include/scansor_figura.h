/* scansor_figura.h - figura quaevis domus scandit
 *
 * Mensurae corporis (ossa, pugnus, planta, pectus a muro) ex ossibus et
 * retibus figurae ipsius leguntur: nihil manu notatur. Figura ossa
 * domus habet: tituli corpus, caput, bracchium_sin, antebracchium_sin,
 * manus_sin, crus_sin, tibia_sin, pes_sin et dextri; os quodque a
 * cardine suo secundum -y iacet, +z frons, quies recta. Partes ceterae
 * (aures, cauda, sarcina) parentem sequuntur.
 *
 * USUS:
 *   scansor_figuram_legere(&f, statua, tituli, piscina);
 *   scansor_initiare(&s, facies);  s.corpus = f.corpus;
 *   quoque quadro: scansor_positura(&s, &p);
 *                  scansor_figuram_ponere(&f, &p, matrices);
 */
#ifndef SCANSOR_FIGURA_H
#define SCANSOR_FIGURA_H

/* <aedilis corpus="lib/scansor_figura.c"/> */

#include "latina.h"
#include "chorda.h"
#include "piscina.h"
#include "scansio.h"
#include "statua.h"
#include "stereometria.h"

nomen structura {
      constans Statua* statua;
        ScansorCorpus  corpus;
   StereometriaMatrix* quies;      /* nodorum */
                  i32* dux;        /* nodi: os quod sequitur */
   StereometriaVector  cardines[XVI];
} ScansorFigura;

/* @tituli: statua->nodorum (StatuaFructus). FALSUM: os deest (genua
 * quoque necessaria sunt) aut memoria */
b32
scansor_figuram_legere (
      ScansorFigura* f,
    constans Statua* statua,
    constans chorda* tituli,
            Piscina* piscina);

/* @matrices: statua->nodorum, nodum in MUNDUM ferunt (locatio
 * statuae identitas est) */
vacuum
scansor_figuram_ponere (
      constans ScansorFigura* f,
    constans ScansorPositura* p,
          StereometriaMatrix* matrices);

#endif /* SCANSOR_FIGURA_H */
