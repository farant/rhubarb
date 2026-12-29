/* probatio_hypogeum.c - solum subterraneum (hypogeum.h)
 *
 * Leges per codicem PROPRIUM iudicantur: ambulatio simplex super ostia
 * et craticula locorum, nulla functio bibliothecae praeter actiones
 * ipsas. Mille sola; summa una omnium fixa probat Windows, Linux, macOS
 * eadem dare. */

#include "latina.h"
#include "chorda.h"
#include "credo.h"
#include "hypogeum.h"
#include "hypogeum_partes.h"
#include "piscina.h"

#include <stdio.h>
#include <string.h>

#define SOLA            1000
#define LONGE           99
/* summa omnium solorum cum incolis: mutata sola iam visa mutantur */
#define SUMMA_FIXA      0xBB2D65D7029E6291ULL

/* casus k: semina, castella (negativa quoque), profunditates varia */
interior vacuum
_casus_ponere (
     s32  k,
     s64* semen,
     s32* x,
     s32* z,
     s32* profunditas)
{
    *semen        = (s64)k * 1000003 - 400000000;
    *x            = (k * 37) % 41 - XX;
    *z            = (k * 53) % 61 - XXX;
    *profunditas  = k % V == ZEPHYRUM ? I + k % VII : I;
}

interior b32
_solum_facere (
           s32  k,
      Hypogeum* solum)
{
               s64 semen;
               s32 x;
               s32 z;
               s32 profunditas;
    HypogeumVitium vitium;

    _casus_ponere(k, &semen, &x, &z, &profunditas);
    redde hypogeum_struere(semen, x, z, profunditas, solum, &vitium)
        && vitium == HYPOGEUM_BENE;
}


/* ==================================================
 * Iudex proprius
 * ================================================== */

/* passus a cubiculo ad cetera; LONGE: non attingitur. Porta clausa aut
 * aperta. Relaxatio simplex donec nihil mutetur */
interior vacuum
_ambulare (
    constans Hypogeum* s,
                  s32  ab,
                  b32  porta_aperta,
                  s32* passus)
{
    b32 mutatum = VERUM;
    s32 k;

    per (k = ZEPHYRUM; k < s->cubiculorum; k++)
    {
        passus[k] = k == ab ? ZEPHYRUM : LONGE;
    }
    dum (mutatum)
    {
        mutatum = FALSUM;
        per (k = ZEPHYRUM; k < s->ostiorum; k++)
        {
            s32 a = s->ostia[k].a;
            s32 b = s->ostia[k].b;

            si (k == s->porta && !porta_aperta)
            {
                perge;
            }
            si (passus[a] + I < passus[b])
            {
                passus[b]  = passus[a] + I;
                mutatum    = VERUM;
            }
            si (passus[b] + I < passus[a])
            {
                passus[a]  = passus[b] + I;
                mutatum    = VERUM;
            }
        }
    }
}

/* prima lex violata, aut NIHIL */
interior constans character*
_ostia_iudicare (
    constans Hypogeum* s)
{
    s32 loca[III][IV];
    s32 k;
    s32 n;

    n = ZEPHYRUM;
    per (k = ZEPHYRUM; k < s->cubiculorum; k++)
    {
        n += s->cubicula[k].munus > HYPOGEUM_TROCHLEA ? I : ZEPHYRUM;
    }
    si (s->cubiculorum - n < VII || s->cubiculorum - n > IX)
    {
        redde "numerus cubiculorum";
    }
    memset(loca, ZEPHYRUM, magnitudo(loca));
    per (k = ZEPHYRUM; k < s->cubiculorum; k++)
    {
        s32 x = s->cubicula[k].quadrum_x;
        s32 z = s->cubicula[k].quadrum_z;

        si (x < ZEPHYRUM || x > III || z < ZEPHYRUM || z > II)
        {
            redde "cubiculum extra craticulam";
        }
        si (loca[z][x]++)
        {
            redde "duo cubicula in quadro uno";
        }
    }
    si (s->porta < ZEPHYRUM || s->porta >= s->ostiorum)
    {
        redde "porta deest";
    }
    /* ansae: ostia ultra arborem */
    n = s->ostiorum - (s->cubiculorum - I);
    si (   s->profunditas >= HYPOGEUM_ARENAE_MAGNAE
        && s->profunditas % HYPOGEUM_ARENAE_PERIODUS == ZEPHYRUM)
    {
        n--;                          /* arena magna in orbem iungitur */
    }
    si (n < I || n > II)
    {
        redde "numerus ansarum";
    }
    per (k = ZEPHYRUM; k < s->ostiorum; k++)
    {
        constans HypogeumOstium* o = &s->ostia[k];
                            s32  d_x;
                            s32  d_z;

        si (o->a < ZEPHYRUM || o->a >= o->b || o->b >= s->cubiculorum)
        {
            redde "ostium pravum";
        }
        d_x = s->cubicula[o->b].quadrum_x - s->cubicula[o->a].quadrum_x;
        d_z = s->cubicula[o->b].quadrum_z - s->cubicula[o->a].quadrum_z;
        si (d_x * d_x + d_z * d_z != I)
        {
            redde "ostium inter non vicina";
        }
        /* medium lateris: medium inter media cubiculorum */
        si (   II * o->x != XII * (s->cubicula[o->a].quadrum_x
                + s->cubicula[o->b].quadrum_x + I)
            || II * o->z != XII * (s->cubicula[o->a].quadrum_z
                + s->cubicula[o->b].quadrum_z + I))
        {
            redde "locus ostii";
        }
        per (n = ZEPHYRUM; n < k; n++)
        {
            si (s->ostia[n].a == o->a && s->ostia[n].b == o->b)
            {
                redde "ostium bis";
            }
        }
    }
    redde NIHIL;
}

interior constans character*
_munera_iudicare (
    constans Hypogeum* s)
{
    s32 clausa[XII];
    s32 aperta[XII];
    s32 a_vestibulo[XII];
    s32 a_demerso[XII];
    s32 munera[HYPOGEUM_ALA + I];
    s32 a      = s->ostia[s->porta].a;
    s32 b      = s->ostia[s->porta].b;
    s32 ultra  = ZEPHYRUM;
    s32 k;

    si (   !(a == s->vestibulum && b == s->demersum)
        && !(b == s->vestibulum && a == s->demersum))
    {
        redde "porta non inter vestibulum et demersum";
    }
    memset(munera, ZEPHYRUM, magnitudo(munera));
    per (k = ZEPHYRUM; k < s->cubiculorum; k++)
    {
        munera[s->cubicula[k].munus]++;
    }
    per (k = HYPOGEUM_SCALA; k <= HYPOGEUM_TROCHLEA; k++)
    {
        si (munera[k] != I)
        {
            redde "munus non semel";
        }
    }
    si (   s->cubicula[s->scala].munus      != HYPOGEUM_SCALA
        || s->cubicula[s->vestibulum].munus != HYPOGEUM_VESTIBULUM
        || s->cubicula[s->clavis].munus     != HYPOGEUM_CLAVIS
        || s->cubicula[s->demersum].munus   != HYPOGEUM_DEMERSUM
        || s->cubicula[s->trochlea].munus   != HYPOGEUM_TROCHLEA)
    {
        redde "munus et index dissentiunt";
    }
    _ambulare(s, s->scala, FALSUM, clausa);
    _ambulare(s, s->scala, VERUM, aperta);
    _ambulare(s, s->vestibulum, FALSUM, a_vestibulo);
    _ambulare(s, s->demersum, FALSUM, a_demerso);
    per (k = ZEPHYRUM; k < s->cubiculorum; k++)
    {
        ultra += clausa[k] == LONGE
            && s->cubicula[k].munus <= HYPOGEUM_TROCHLEA ? I : ZEPHYRUM;
        si (aperta[k] == LONGE)
        {
            redde "porta aperta non omnia attinguntur";
        }
    }
    si (ultra < II || ultra > III)
    {
        redde "numerus ultra portam (aut ansa portam circumit)";
    }
    si (clausa[s->clavis] == LONGE)
    {
        redde "clavis porta clausa non attingitur";
    }
    si (clausa[s->trochlea] != LONGE || clausa[s->demersum] != LONGE)
    {
        redde "trochlea porta clausa attingitur";
    }
    si (   clausa[s->clavis] + a_vestibulo[s->clavis]
        <= clausa[s->vestibulum])
    {
        redde "clavis in via brevissima";
    }
    per (k = ZEPHYRUM; k < s->cubiculorum; k++)
    {
        si (   clausa[k] != LONGE
            || s->cubicula[k].munus > HYPOGEUM_TROCHLEA)
        {
            perge;
        }
        si (   a_demerso[k] > a_demerso[s->trochlea]
            || (   a_demerso[k] == a_demerso[s->trochlea]
                && k < s->trochlea))
        {
            redde "trochlea non remotissima";
        }
    }
    redde NIHIL;
}

/* aula quattuor quadrorum in quadrato? */
interior b32
_quadratum (
    constans Hypogeum* s,
         constans s32* quadra,
                  s32  numerus)
{
    s32 minimum_x = IV;
    s32 minimum_z = IV;
    s32 maximum_x = ZEPHYRUM;
    s32 maximum_z = ZEPHYRUM;
    s32 ostia     = ZEPHYRUM;
    s32 j;
    s32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        s32 x = s->cubicula[quadra[k]].quadrum_x;
        s32 z = s->cubicula[quadra[k]].quadrum_z;

        minimum_x  = x < minimum_x ? x : minimum_x;
        maximum_x  = x > maximum_x ? x : maximum_x;
        minimum_z  = z < minimum_z ? z : minimum_z;
        maximum_z  = z > maximum_z ? z : maximum_z;
        per (j = ZEPHYRUM; j < numerus; j++)
        {
            s32 n;

            per (n = ZEPHYRUM; n < s->ostiorum; n++)
            {
                ostia += s->ostia[n].a == quadra[j]
                    && s->ostia[n].b == quadra[k]
                    && s->ostia[n].amplum ? I : ZEPHYRUM;
            }
        }
    }
    redde numerus == IV && maximum_x - minimum_x == I
        && maximum_z - minimum_z == I && ostia == IV;
}

/* aulae quando et ubi debentur, et ibi solum */
interior constans character*
_aulas_iudicare (
    constans Hypogeum* s)
{
    s32 clausa[XII];
    s32 magna[XII];
    s32 arenae[XII];
    s32 magnorum  = ZEPHYRUM;
    s32 arenarum  = ZEPHYRUM;
    b32 arena     = s->profunditas % HYPOGEUM_ARENAE_PERIODUS
        == ZEPHYRUM;
    s32 k;

    _ambulare(s, s->scala, FALSUM, clausa);
    per (k = ZEPHYRUM; k < s->cubiculorum; k++)
    {
        si (s->cubicula[k].magnum)
        {
            magna[magnorum++] = k;
            si (   clausa[k] == LONGE || k == s->scala
                || s->cubicula[k].forma  > HYPOGEUM_COLUMNATA
                || s->cubicula[k].forma != s->cubicula[magna[
                    ZEPHYRUM]].forma)
            {
                redde "aula magna loco aut forma prava";
            }
        }
        si (hypogeum_in_arena(s, k))
        {
            arenae[arenarum++] = k;
        }
    }
    si (!arena && s->profunditas >= HYPOGEUM_AULAE_PRIMA
        ? !_quadratum(s, magna, magnorum) : magnorum != ZEPHYRUM)
    {
        redde "aula magna";
    }
    si (arena && s->profunditas >= HYPOGEUM_ARENAE_MAGNAE
        ? !_quadratum(s, arenae, arenarum)
        : arenarum != (arena ? II : ZEPHYRUM))
    {
        redde "arenae magnitudo";
    }
    redde NIHIL;
}

/* cubicula addita: quid ubi, et quotiens iuncta */
interior constans character*
_addita_iudicare (
    constans Hypogeum* s)
{
    s32 clausa[XII];
    s32 ostia;
    s32 hospes;
    s32 k;
    s32 n;

    _ambulare(s, s->scala, FALSUM, clausa);
    si ((s->arena != HYPOGEUM_ABEST)
        != (s->profunditas % HYPOGEUM_ARENAE_PERIODUS == ZEPHYRUM))
    {
        redde "arena non suo solo";
    }
    per (k = ZEPHYRUM; k < s->cubiculorum; k++)
    {
        HypogeumMunus m = s->cubicula[k].munus;

        si (   m <= HYPOGEUM_TROCHLEA || m == HYPOGEUM_ALA
            || (m == HYPOGEUM_ARENA
                && s->profunditas >= HYPOGEUM_ARENAE_MAGNAE))
        {
            perge;
        }
        ostia   = ZEPHYRUM;
        hospes  = HYPOGEUM_ABEST;
        per (n = ZEPHYRUM; n < s->ostiorum; n++)
        {
            si (s->ostia[n].a == k || s->ostia[n].b == k)
            {
                ostia++;
                hospes = s->ostia[n].a == k ? s->ostia[n].b
                    : s->ostia[n].a;
                si (s->ostia[n].amplum != (m == HYPOGEUM_ARENA))
                {
                    redde "murus additi";
                }
            }
        }
        si (ostia != I)
        {
            redde "additum non ostio uno";
        }
        si (m == HYPOGEUM_ARENA ? hospes != s->trochlea
            : (clausa[k] == LONGE
                || s->cubicula[hospes].munus > HYPOGEUM_TROCHLEA))
        {
            redde "additum loco alieno";
        }
    }
    redde NIHIL;
}

#define LATUS_Q   48                  /* cubiculum in quartis */
#define CORPUS_Q  II                  /* dimidium corporis, largius */

/* corpus ambulans in puncto (x, z) stare potest? */
interior b32
_stat (
    constans HypogeumPars* partes,
                      s32  numerus,
                      s32  x,
                      s32  z)
{
    s32 x1;
    s32 z1;
    s32 k;

    per (x1 = x - CORPUS_Q; x1 <= x + CORPUS_Q; x1 += CORPUS_Q)
    {
        per (z1 = z - CORPUS_Q; z1 <= z + CORPUS_Q; z1 += CORPUS_Q)
        {
            b32 solidum = FALSUM;

            per (k = ZEPHYRUM; k < numerus; k++)
            {
                constans HypogeumPars* p    = &partes[k];
                                  s32  d_x  = II * (x1 - p->x);
                                  s32  d_z  = II * (z1 - p->z);

                si (   d_x < -p->latitudo || d_x > p->latitudo
                    || d_z < -p->profunditas || d_z > p->profunditas)
                {
                    perge;
                }
                si (p->summum > ZEPHYRUM)
                {
                    redde FALSUM;
                }
                solidum = VERUM;
            }
            si (!solidum)
            {
                redde FALSUM;
            }
        }
    }
    redde VERUM;
}

/* in cubiculo quoque (praeter SALTUM) ab ostio uno ad cetera et ad rem
 * mediam SINE SALTU itur: ergo solum quodque ab omni persona finiri
 * potest. In SALTU spatia inter pulpita intra fines sunt */
interior constans character*
_vias_iudicare (
    constans Hypogeum* s,
                  s32  cubiculum)
{
    hic_manens constans s32 AD[IV][II] = {
        { 0, 1 }, { 1, 0 }, { 0, -1 }, { -1, 0 }
    };
    HypogeumPars partes[HYPOGEUM_PARTES_MAXIMAE];
             b32 visa[LATUS_Q + I][LATUS_Q + I];
             s32 agmen[(LATUS_Q + I) * (LATUS_Q + I)];
             b32 latera[IV];
             b32 medium   = FALSUM;
             s32 caput    = ZEPHYRUM;
             s32 cauda    = ZEPHYRUM;
             s32 numerus  = hypogeum_partes(s, cubiculum, partes);
             s32 k;

    si (numerus > HYPOGEUM_PARTES_MAXIMAE)
    {
        redde "partes nimis multae";
    }
    si (s->cubicula[cubiculum].munus == HYPOGEUM_SALTUS)
    {
        per (k = I; k < numerus - I; k++)
        {
            s32 d_x = II * (partes[k].x - partes[k - I].x);
            s32 d_z = II * (partes[k].z - partes[k - I].z);

            d_x = (d_x < ZEPHYRUM ? -d_x : d_x) - partes[k].latitudo
                - partes[k - I].latitudo;
            d_z = (d_z < ZEPHYRUM ? -d_z : d_z) - partes[k].profunditas
                - partes[k - I].profunditas;
            d_x = d_x > ZEPHYRUM ? d_x : ZEPHYRUM;
            d_z = d_z > ZEPHYRUM ? d_z : ZEPHYRUM;
            si (   d_x * d_x + d_z * d_z > IV * HYPOGEUM_SALTUS_LATUS
                    * HYPOGEUM_SALTUS_LATUS
                || partes[k].summum - partes[k - I].summum
                    > HYPOGEUM_SALTUS_ALTUS)
            {
                redde "saltus nimius";
            }
        }
        redde NIHIL;
    }
    (vacuum)hypogeum_ostia_cubiculi(s, cubiculum, latera);
    memset(visa, ZEPHYRUM, magnitudo(visa));
    per (k = ZEPHYRUM; k < IV && !cauda; k++)
    {
        si (latera[k])
        {
            s32 x = XXIV + XXII * AD[k][ZEPHYRUM];
            s32 z = XXIV + XXII * AD[k][I];

            visa[z][x]      = VERUM;
            agmen[cauda++]  = z * (LATUS_Q + I) + x;
        }
    }
    dum (caput < cauda)
    {
        s32 x = agmen[caput] % (LATUS_Q + I);
        s32 z = agmen[caput] / (LATUS_Q + I);

        caput++;
        medium = medium || ((x - XXIV) * (x - XXIV)
            + (z - XXIV) * (z - XXIV) <= XLIX);
        per (k = ZEPHYRUM; k < IV; k++)
        {
            s32 n_x = x + AD[k][ZEPHYRUM];
            s32 n_z = z + AD[k][I];

            si (   n_x < II || n_x > LATUS_Q - II || n_z < II
                || n_z > LATUS_Q - II || visa[n_z][n_x]
                || !_stat(partes, numerus, n_x - XXIV, n_z - XXIV))
            {
                perge;
            }
            visa[n_z][n_x] = VERUM;
            agmen[cauda++] = n_z * (LATUS_Q + I) + n_x;
        }
    }
    per (k = ZEPHYRUM; k < IV; k++)
    {
        si (   latera[k]
            && !visa[XXIV + XXII * AD[k][I]][XXIV
                + XXII * AD[k][ZEPHYRUM]])
        {
            redde "ostium sine saltu non attingitur";
        }
    }
    redde medium ? NIHIL : "res media sine saltu non attingitur";
}

/* quot fungi et limi in quoque cubiculo; loca */
interior constans character*
_incolas_iudicare (
           constans Hypogeum* s,
      constans HypogeumMores* m,
    constans HypogeumIncolae* incolae)
{
    b32 visa[IV];
    s32 fungi[XII];
    s32 limi[XII];
    s32 soli[XII];
    s32 k;
    s32 n;

    memset(fungi, ZEPHYRUM, magnitudo(fungi));
    memset(limi, ZEPHYRUM, magnitudo(limi));
    memset(soli, ZEPHYRUM, magnitudo(soli));
    per (k = ZEPHYRUM; k < incolae->numerus; k++)
    {
        constans HypogeumIncola* i = &incolae->incolae[k];
                            s32  c = i->cubiculum;
                            s32  x;
                            s32  z;

        si (c < ZEPHYRUM || c >= s->cubiculorum || c == s->scala)
        {
            redde "incola in cubiculo vetito";
        }
        si (i->genus == HYPOGEUM_LIMUS)
        {
            limi[c]++;
        }
        alioquin
        {
            fungi[c]++;
            soli[c] += i->duorum ? ZEPHYRUM : I;
        }
        si (i->genus == HYPOGEUM_LIMUS && i->duorum)
        {
            redde "limus duorum";
        }
        x = i->x - XII * s->cubicula[c].quadrum_x;
        z = i->z - XII * s->cubicula[c].quadrum_z;
        si (   x < m->margo || x > XII - m->margo
            || z < m->margo || z > XII - m->margo)
        {
            redde "incola in pariete";
        }
        si (   s->cubicula[c].munus != HYPOGEUM_COMMUNE
            && s->cubicula[c].munus != HYPOGEUM_VESTIBULUM
            && (x - VI) * (x - VI) + (z - VI) * (z - VI)
                < m->spatium * m->spatium)
        {
            redde "incola in re media";
        }
        per (n = ZEPHYRUM; n < k; n++)
        {
            s32 d_x = incolae->incolae[n].x - i->x;
            s32 d_z = incolae->incolae[n].z - i->z;

            si (   d_x * d_x + d_z * d_z < m->spatium * m->spatium
                && incolae->incolae[n].cubiculum == c)
            {
                redde "incola in incola";
            }
        }
        per (n = ZEPHYRUM; n < s->ostiorum; n++)
        {
            s32 d_x = s->ostia[n].x - i->x;
            s32 d_z = s->ostia[n].z - i->z;

            si (   (s->ostia[n].a == c || s->ostia[n].b == c)
                && d_x * d_x + d_z * d_z
                    < m->spatium_ostii * m->spatium_ostii)
            {
                redde "incola in ostio";
            }
        }
    }
    /* portiones: munera suas habent, communia primas miscuerunt */
    memset(visa, ZEPHYRUM, magnitudo(visa));
    per (k = ZEPHYRUM; k < s->cubiculorum; k++)
    {
        constans HypogeumPortio* p = NIHIL;

        si (k == s->vestibulum)  p = &m->vestibulum;
        si (k == s->clavis)      p = &m->clavis;
        si (k == s->demersum)    p = &m->demersum;
        si (k == s->trochlea)    p = &m->trochlea;
        si (k == s->thesaurus)   p = &m->thesaurus;

        si (hypogeum_in_arena(s, k) && k != s->trochlea)
        {
            p = &m->arena;
        }
        si (s->cubicula[k].forma == HYPOGEUM_PONTES)  p = &m->pontes;
        si (s->cubicula[k].magnum)                    p = &m->aula;
        si (k == s->sacellum || k == s->saltus)
        {
            si (fungi[k] + limi[k] > ZEPHYRUM)
            {
                redde "incola in sacello aut saltu";
            }
            perge;
        }
        per (n = ZEPHYRUM; !p && k != s->scala
            && n < IV; n++)
        {
            si (   !visa[n]
                && m->communia[n].fungi == fungi[k]
                && m->communia[n].limi  == limi[k])
            {
                visa[n]  = VERUM;
                p        = &m->communia[n];
            }
        }
        si (k == s->scala)
        {
            perge;
        }
        si (!p || p->fungi != fungi[k] || p->limi != limi[k])
        {
            redde "portio cubiculi";
        }
        si (soli[k] != (fungi[k] < m->fungi_soli ? fungi[k]
                : m->fungi_soli))
        {
            redde "fungi uni lusori";
        }
    }
    redde NIHIL;
}


/* ==================================================
 * Summa: campi ordine certo, numquam octeti structurarum
 * ================================================== */

interior i64
_addere (
    i64 summa,
    s32 valor)
{
    redde (summa ^ (i64)(i32)valor) * 0x9E3779B97F4A7C15ULL
        + (summa >> XXIX);
}

interior i64
_structuram_addere (
                  i64  summa,
    constans Hypogeum* s)
{
    s32 k;

    summa = _addere(summa, (s32)((i64)s->semen & 0x7FFFFFFFULL));
    summa = _addere(summa, s->castellum_x);
    summa = _addere(summa, s->castellum_z);
    summa = _addere(summa, s->profunditas);
    summa = _addere(summa, s->cubiculorum);
    per (k = ZEPHYRUM; k < s->cubiculorum; k++)
    {
        summa = _addere(summa, s->cubicula[k].quadrum_x);
        summa = _addere(summa, s->cubicula[k].quadrum_z);
        summa = _addere(summa, (s32)s->cubicula[k].munus);
        summa = _addere(summa, (s32)s->cubicula[k].forma);
        summa = _addere(summa, s->cubicula[k].varietas);
        summa = _addere(summa, s->cubicula[k].dolia);
        summa = _addere(summa, s->cubicula[k].dolii_locus);
    }
    summa = _addere(summa, s->ostiorum);
    per (k = ZEPHYRUM; k < s->ostiorum; k++)
    {
        summa = _addere(summa, s->ostia[k].a);
        summa = _addere(summa, s->ostia[k].b);
        summa = _addere(summa, s->ostia[k].x);
        summa = _addere(summa, s->ostia[k].z);
        summa = _addere(summa, s->ostia[k].amplum ? I : ZEPHYRUM);
    }
    summa = _addere(summa, s->porta);
    summa = _addere(summa, s->scala);
    summa = _addere(summa, s->vestibulum);
    summa = _addere(summa, s->clavis);
    summa = _addere(summa, s->demersum);
    summa = _addere(summa, s->trochlea);
    redde _addere(summa, s->conatus);
}

interior i64
_incolas_addere (
                         i64  summa,
    constans HypogeumIncolae* incolae)
{
    s32 k;

    summa = _addere(summa, incolae->descensus);
    summa = _addere(summa, incolae->numerus);
    per (k = ZEPHYRUM; k < incolae->numerus; k++)
    {
        constans HypogeumIncola* i = &incolae->incolae[k];

        summa = _addere(summa, (s32)i->genus);
        summa = _addere(summa, i->cubiculum);
        summa = _addere(summa, i->x);
        summa = _addere(summa, i->z);
        summa = _addere(summa, i->duorum ? I : ZEPHYRUM);
        summa = _addere(summa, i->remedia[ZEPHYRUM] ? I : ZEPHYRUM);
        summa = _addere(summa, i->remedia[I] ? I : ZEPHYRUM);
    }
    redde _addere(summa, incolae->conatus);
}


/* ==================================================
 * Sectiones
 * ================================================== */

interior vacuum
_sectio_mille (
    CredoContextus* c)
{
         HypogeumMores  mores = hypogeum_mores_ordinarii();
       HypogeumIncolae  incolae;
              Hypogeum  solum;
    constans character* causa;
             character  textus[CCLVI];
                   s32  cubicula[XIII];
                   s32  formae[V];
                   s32  munera[HYPOGEUM_ALA + I];
                   s32  conatus_soli       = ZEPHYRUM;
                   s32  conatus_incolarum  = ZEPHYRUM;
                   s32  pravi              = ZEPHYRUM;
                   s32  victi              = ZEPHYRUM;
                   s32  remedia            = ZEPHYRUM;
                   i64  summa              = I;
                   s32  k;
                   s32  n;

    (vacuum)c;
    CREDO_GRADUS("mille sola leges omnes servant");
    memset(cubicula, ZEPHYRUM, magnitudo(cubicula));
    memset(formae, ZEPHYRUM, magnitudo(formae));
    memset(munera, ZEPHYRUM, magnitudo(munera));
    per (k = ZEPHYRUM; k < SOLA; k++)
    {
        causa = NIHIL;
        si (   !_solum_facere(k, &solum)
            || !hypogeum_incolas_distribuere(&solum, &mores, k % IV,
                &incolae, NIHIL))
        {
            causa = "non structum";
        }
        si (!causa)  causa = _ostia_iudicare(&solum);
        si (!causa)  causa = _munera_iudicare(&solum);
        si (!causa)  causa = _addita_iudicare(&solum);
        si (!causa)  causa = _aulas_iudicare(&solum);
        per (n = ZEPHYRUM; !causa && n < solum.cubiculorum; n++)
        {
            causa = _vias_iudicare(&solum, n);
            formae[solum.cubicula[n].forma]++;
            munera[solum.cubicula[n].munus]++;
        }
        si (!causa)  causa = _incolas_iudicare(&solum, &mores,
                         &incolae);
        si (causa)
        {
            si (pravi < V)
            {
                sprintf(textus, "solum %d: %s", k, causa);
                CREDO_CULPA(textus);
            }
            pravi++;
            perge;
        }
        cubicula[solum.cubiculorum]++;
        conatus_soli = solum.conatus > conatus_soli
            ? solum.conatus : conatus_soli;
        conatus_incolarum = incolae.conatus > conatus_incolarum
            ? incolae.conatus : conatus_incolarum;
        per (n = ZEPHYRUM; n < incolae.numerus; n++)
        {
            constans HypogeumIncola* i = &incolae.incolae[n];

            victi    += i->genus == HYPOGEUM_LIMUS ? II : I;
            remedia  += i->remedia[ZEPHYRUM] ? I : ZEPHYRUM;
            remedia  += i->remedia[I] ? I : ZEPHYRUM;
        }
        summa = _structuram_addere(summa, &solum);
        summa = _incolas_addere(summa, &incolae);
    }
    CREDO_AEQUALIS_S32(pravi, ZEPHYRUM);
    imprimere("formae: %d %d %d %d %d; sacella %d thesauri %d saltus "
        "%d arenae %d\n", formae[ZEPHYRUM], formae[I], formae[II],
        formae[III], formae[IV], munera[HYPOGEUM_SACELLUM],
        munera[HYPOGEUM_THESAURUS], munera[HYPOGEUM_SALTUS],
        munera[HYPOGEUM_ARENA]);
    imprimere("cubicula VIII %d, X %d, XII %d; conatus maximi: solum "
        "%d, incolae %d; remedia %d ex %d; summa %08x%08x\n",
        cubicula[VIII], cubicula[X], cubicula[XII], conatus_soli,
        conatus_incolarum, remedia, victi, (i32)(summa >> XXXII),
        (i32)(summa & 0xFFFFFFFFULL));

    CREDO_GRADUS("numerus quisque cubiculorum saepe fit");
    per (k = VIII; k <= XII; k++)
    {
        CREDO_MAIOR_S32(cubicula[k], L);
    }

    CREDO_GRADUS("forma quaeque et cubiculum additum saepe fit");
    per (k = ZEPHYRUM; k < V; k++)
    {
        CREDO_MAIOR_S32(formae[k], C);
    }
    per (k = HYPOGEUM_SACELLUM; k <= HYPOGEUM_SALTUS; k++)
    {
        CREDO_MAIOR_S32(munera[k], CCC);
    }

    CREDO_GRADUS("conatus longe infra terminum");
    CREDO_MINOR_S32(conatus_soli, HYPOGEUM_CONATUS_MAXIMI / IV);

    CREDO_GRADUS("remedium circa quartam partem");
    CREDO_MAIOR_S32(remedia * C, victi * XXIII);
    CREDO_MINOR_S32(remedia * C, victi * XXVII);

    CREDO_GRADUS("summa in omni machina eadem");
    CREDO_AEQUALIS_I64(summa, SUMMA_FIXA);
}

/* aulae magnae et arenae magnae: sola alta multa */
interior vacuum
_sectio_aulae (
    CredoContextus* c)
{
         HypogeumMores  mores = hypogeum_mores_ordinarii();
       HypogeumIncolae  incolae;
              Hypogeum  solum;
    constans character* causa;
             character  textus[CCLVI];
                   s32  conatus   = ZEPHYRUM;
                   s32  additae   = ZEPHYRUM;
                   s32  pravi     = ZEPHYRUM;
                   s32  k;
                   s32  n;

    (vacuum)c;
    CREDO_GRADUS("sola alta aulas suas habent");
    per (k = ZEPHYRUM; k < MCC; k++)
    {
        causa = NIHIL;
        si (   !hypogeum_struere((s64)k * 7919, k % XI, -(k % VII),
                IV + k % XII, &solum, NIHIL)
            || !hypogeum_incolas_distribuere(&solum, &mores, k % IV,
                &incolae, NIHIL))
        {
            causa = "non structum";
        }
        si (!causa)  causa = _ostia_iudicare(&solum);
        si (!causa)  causa = _munera_iudicare(&solum);
        si (!causa)  causa = _addita_iudicare(&solum);
        si (!causa)  causa = _aulas_iudicare(&solum);
        si (!causa)  causa = _incolas_iudicare(&solum, &mores,
                         &incolae);
        per (n = ZEPHYRUM; !causa && n < solum.cubiculorum; n++)
        {
            causa     = _vias_iudicare(&solum, n);
            additae  += solum.cubicula[n].munus == HYPOGEUM_SACELLUM
                || solum.cubicula[n].munus == HYPOGEUM_THESAURUS
                || solum.cubicula[n].munus == HYPOGEUM_SALTUS
                ? I : ZEPHYRUM;
        }
        si (causa)
        {
            si (pravi < V)
            {
                sprintf(textus, "solum altum %d: %s", k, causa);
                CREDO_CULPA(textus);
            }
            pravi++;
            perge;
        }
        conatus = solum.conatus > conatus ? solum.conatus : conatus;
    }
    CREDO_AEQUALIS_S32(pravi, ZEPHYRUM);
    CREDO_MINOR_S32(conatus, HYPOGEUM_CONATUS_MAXIMI);
    CREDO_MAIOR_S32(additae, MCC);
    imprimere("sola alta: conatus maximi %d, addita %d\n", conatus,
        additae);
}

interior vacuum
_sectio_iterum (
    CredoContextus* c)
{
      HypogeumMores mores = hypogeum_mores_ordinarii();
    HypogeumIncolae primi;
    HypogeumIncolae pares;
    HypogeumIncolae alteri;
           Hypogeum solum;
           Hypogeum idem;
           Hypogeum ante;
                s32 dissimilia  = ZEPHYRUM;
                s32 mutati      = ZEPHYRUM;
                s32 vicina      = ZEPHYRUM;
                s32 k;

    (vacuum)c;
    CREDO_GRADUS("eadem data idem dant; descensus solos incolas mutat");
    per (k = ZEPHYRUM; k < SOLA; k++)
    {
        /* memoria prior diversa: nullus campus non scriptus */
        memset(&solum, ZEPHYRUM, magnitudo(solum));
        memset(&idem, 0x5A, magnitudo(idem));
        memset(&pares, 0x5A, magnitudo(pares));
        (vacuum)_solum_facere(k, &solum);
        (vacuum)_solum_facere(k, &idem);
        ante = solum;
        (vacuum)hypogeum_incolas_distribuere(&solum, &mores, I, &primi,
            NIHIL);
        (vacuum)hypogeum_incolas_distribuere(&idem, &mores, I, &pares,
            NIHIL);
        (vacuum)hypogeum_incolas_distribuere(&solum, &mores, II,
            &alteri, NIHIL);
        si (   _structuram_addere(I, &solum)
                != _structuram_addere(I, &idem)
            || _structuram_addere(I, &solum)
                != _structuram_addere(I, &ante)
            || memcmp(&solum, &ante, magnitudo(solum)) != ZEPHYRUM
            || _incolas_addere(I, &primi) != _incolas_addere(I, &pares))
        {
            dissimilia++;
        }
        alteri.descensus = primi.descensus;
        si (_incolas_addere(I, &primi) != _incolas_addere(I, &alteri))
        {
            mutati++;
        }
    }
    CREDO_AEQUALIS_S32(dissimilia, ZEPHYRUM);
    CREDO_MAIOR_S32(mutati, 990);

    CREDO_GRADUS("castellum vicinum, axes inversi, profunditas: aliud");
    per (k = ZEPHYRUM; k < C; k++)
    {
        i64 a;

        (vacuum)hypogeum_struere(k, V, -II, I, &solum, NIHIL);
        (vacuum)hypogeum_struere(k, -II, V, I, &idem, NIHIL);
        idem.castellum_x = solum.castellum_x;
        idem.castellum_z = solum.castellum_z;
        a = _structuram_addere(I, &solum);
        vicina += a != _structuram_addere(I, &idem) ? I : ZEPHYRUM;
        (vacuum)hypogeum_struere(k, V, -II, II, &idem, NIHIL);
        idem.profunditas = I;
        vicina += a != _structuram_addere(I, &idem) ? I : ZEPHYRUM;
    }
    CREDO_MAIOR_S32(vicina, 195);
}

interior vacuum
_sectio_mores (
    CredoContextus* c)
{
      HypogeumMores mores = hypogeum_mores_ordinarii();
    HypogeumIncolae priores;
    HypogeumIncolae incolae;
           Hypogeum solum;
                s32 pravi       = ZEPHYRUM;
                s32 eadem_loca  = ZEPHYRUM;
                s32 omnia       = ZEPHYRUM;
                s32 k;
                s32 n;

    (vacuum)c;
    CREDO_GRADUS("mores mutati distributionem mutant");
    mores.vestibulum.fungi         = VIII;
    mores.clavis.limi              = II;
    mores.trochlea.fungi           = I;
    mores.communia[ZEPHYRUM].limi  = I;
    mores.fungi_soli               = V;
    mores.margo                    = I;
    mores.spatium_ostii            = II;
    per (k = ZEPHYRUM; k < CC; k++)
    {
        si (   !_solum_facere(k, &solum)
            || !hypogeum_incolas_distribuere(&solum, &mores, I,
                &incolae, NIHIL)
            || _incolas_iudicare(&solum, &mores, &incolae))
        {
            pravi++;
        }
    }
    CREDO_AEQUALIS_S32(pravi, ZEPHYRUM);

    CREDO_GRADUS("sors remedii certa aut nulla; loca eadem manent");
    mores = hypogeum_mores_ordinarii();
    (vacuum)_solum_facere(III, &solum);
    (vacuum)hypogeum_incolas_distribuere(&solum, &mores, I, &priores,
        NIHIL);
    mores.remedii_numerator    = I;
    mores.remedii_denominator  = I;
    (vacuum)hypogeum_incolas_distribuere(&solum, &mores, I, &incolae,
        NIHIL);
    CREDO_AEQUALIS_S32(incolae.numerus, priores.numerus);
    per (n = ZEPHYRUM; n < incolae.numerus; n++)
    {
        constans HypogeumIncola* i = &incolae.incolae[n];

        omnia += i->remedia[ZEPHYRUM]
            && i->remedia[I] == (i->genus == HYPOGEUM_LIMUS)
            ? I : ZEPHYRUM;
        eadem_loca += i->x == priores.incolae[n].x
            && i->z == priores.incolae[n].z ? I : ZEPHYRUM;
    }
    CREDO_AEQUALIS_S32(omnia, incolae.numerus);
    CREDO_AEQUALIS_S32(eadem_loca, incolae.numerus);
    mores.remedii_numerator = ZEPHYRUM;
    (vacuum)hypogeum_incolas_distribuere(&solum, &mores, I, &incolae,
        NIHIL);
    omnia = ZEPHYRUM;
    per (n = ZEPHYRUM; n < incolae.numerus; n++)
    {
        omnia += incolae.incolae[n].remedia[ZEPHYRUM]
            || incolae.incolae[n].remedia[I] ? I : ZEPHYRUM;
    }
    CREDO_AEQUALIS_S32(omnia, ZEPHYRUM);

    CREDO_GRADUS("maximi mores capiuntur");
    mores                   = hypogeum_mores_ordinarii();
    mores.vestibulum.fungi  = HYPOGEUM_FUNGI_MAXIMI;
    mores.vestibulum.limi   = HYPOGEUM_LIMI_MAXIMI;
    mores.clavis            = mores.vestibulum;
    mores.demersum          = mores.vestibulum;
    mores.trochlea          = mores.vestibulum;
    per (n = ZEPHYRUM; n < HYPOGEUM_COMMUNIA_MAXIMA; n++)
    {
        mores.communia[n] = mores.vestibulum;
    }
    mores.spatium        = I;
    mores.spatium_ostii  = I;
    pravi                = ZEPHYRUM;
    per (k = ZEPHYRUM; k < CC; k++)
    {
        si (   !_solum_facere(k, &solum)
            || !hypogeum_incolas_distribuere(&solum, &mores, I,
                &incolae, NIHIL)
            || _incolas_iudicare(&solum, &mores, &incolae))
        {
            pravi++;
        }
    }
    CREDO_AEQUALIS_S32(pravi, ZEPHYRUM);
}

interior vacuum
_sectio_vitia (
    CredoContextus* c)
{
      HypogeumMores mores = hypogeum_mores_ordinarii();
    HypogeumIncolae incolae;
           Hypogeum solum;
     HypogeumVitium vitium = HYPOGEUM_BENE;

    (vacuum)c;
    CREDO_GRADUS("profunditas infra I");
    solum.cubiculorum = IX;
    CREDO_FALSUM(hypogeum_struere(I, I, I, ZEPHYRUM, &solum, &vitium));
    CREDO_AEQUALIS_S32((s32)vitium, HYPOGEUM_VITIUM_PROFUNDITAS);
    CREDO_AEQUALIS_S32(solum.cubiculorum, ZEPHYRUM);
    CREDO_FALSUM(hypogeum_struere(I, I, I, -IV, &solum, NIHIL));
    CREDO_LITERAE_AEQUALES(hypogeum_vitium_textus(vitium),
        "profunditas infra I");

    CREDO_GRADUS("solum vacuum incolas non accipit");
    CREDO_FALSUM(hypogeum_incolas_distribuere(&solum, &mores, I,
        &incolae, &vitium));
    CREDO_AEQUALIS_S32((s32)vitium, HYPOGEUM_VITIUM_SOLUM);

    CREDO_GRADUS("argumenta NIHIL");
    CREDO_FALSUM(hypogeum_struere(I, I, I, I, NIHIL, &vitium));
    CREDO_AEQUALIS_S32((s32)vitium, HYPOGEUM_VITIUM_ARGUMENTUM);
    CREDO_FALSUM(hypogeum_incolas_distribuere(NIHIL, &mores, I,
        &incolae, &vitium));
    CREDO_AEQUALIS_S32((s32)vitium, HYPOGEUM_VITIUM_ARGUMENTUM);

    CREDO_GRADUS("numeri extremi valent");
    CREDO_VERUM(hypogeum_struere((s64)0x7FFFFFFFFFFFFFFFLL,
        0x7FFFFFFF, -0x7FFFFFFF - I, 0x7FFFFFFF, &solum, &vitium));
    CREDO_NIHIL(_munera_iudicare(&solum));
    CREDO_VERUM(hypogeum_struere(-(s64)0x7FFFFFFFFFFFFFFFLL - I,
        ZEPHYRUM, ZEPHYRUM, I, &solum, &vitium));
    CREDO_NIHIL(_munera_iudicare(&solum));

    CREDO_GRADUS("descensus negativus, mores extra fines");
    CREDO_FALSUM(hypogeum_incolas_distribuere(&solum, &mores, -I,
        &incolae, &vitium));
    CREDO_AEQUALIS_S32((s32)vitium, HYPOGEUM_VITIUM_DESCENSUS);
    mores.clavis.limi = HYPOGEUM_LIMI_MAXIMI + I;
    CREDO_FALSUM(hypogeum_incolas_distribuere(&solum, &mores, I,
        &incolae, &vitium));
    CREDO_AEQUALIS_S32((s32)vitium, HYPOGEUM_VITIUM_MORES);
    mores                      = hypogeum_mores_ordinarii();
    mores.remedii_denominator  = ZEPHYRUM;
    CREDO_FALSUM(hypogeum_incolas_distribuere(&solum, &mores, I,
        &incolae, &vitium));
    CREDO_AEQUALIS_S32((s32)vitium, HYPOGEUM_VITIUM_MORES);

    CREDO_GRADUS("incolae qui non capiuntur: vitium, nihil dimidium");
    mores          = hypogeum_mores_ordinarii();
    mores.spatium  = VIII;
    CREDO_FALSUM(hypogeum_incolas_distribuere(&solum, &mores, I,
        &incolae, &vitium));
    CREDO_AEQUALIS_S32((s32)vitium, HYPOGEUM_VITIUM_LOCUS);
    CREDO_AEQUALIS_S32(incolae.numerus, ZEPHYRUM);
}

interior vacuum
_sectio_mappa (
    CredoContextus* c)
{
      HypogeumMores mores = hypogeum_mores_ordinarii();
    HypogeumIncolae incolae;
           Hypogeum solum;
             chorda nuda;
             chorda plena;

    CREDO_GRADUS("munera, porta, incolae in mappa sunt");
    CREDO_NECESSE(_solum_facere(III, &solum));
    CREDO_NECESSE(hypogeum_incolas_distribuere(&solum, &mores, I,
        &incolae, NIHIL));
    nuda   = hypogeum_mappam_scribere(&solum, NIHIL, c->piscina);
    plena  = hypogeum_mappam_scribere(&solum, &incolae, c->piscina);
    CREDO_CHORDA_CONTINET(nuda, chorda_ex_literis("SCALA", c->piscina));
    CREDO_CHORDA_CONTINET(nuda, chorda_ex_literis("TROCHLEA",
        c->piscina));
    CREDO_CHORDA_CONTINET(nuda, chorda_ex_literis("#", c->piscina));
    CREDO_CHORDA_CONTINET(plena, chorda_ex_literis("6f(-2) 1l",
        c->piscina));
    CREDO_CHORDA_CONTINET(plena, chorda_ex_literis("descensus 1",
        c->piscina));
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "mille", _sectio_mille, NIHIL, NIHIL, NIHIL, NIHIL },
    { "aulae", _sectio_aulae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "iterum", _sectio_iterum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "mores", _sectio_mores, NIHIL, NIHIL, NIHIL, NIHIL },
    { "vitia", _sectio_vitia, NIHIL, NIHIL, NIHIL, NIHIL },
    { "mappa", _sectio_mappa, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("hypogeum", SECTIONES);
}
