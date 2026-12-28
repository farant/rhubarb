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
#include "piscina.h"

#include <stdio.h>
#include <string.h>

#define SOLA            1000
#define LONGE           99
/* summa omnium solorum cum incolis: mutata sola iam visa mutantur */
#define SUMMA_FIXA      0xEAC5B7BC9414345DULL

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

    si (s->cubiculorum < VII || s->cubiculorum > IX)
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
    s32 clausa[IX];
    s32 aperta[IX];
    s32 a_vestibulo[IX];
    s32 a_demerso[IX];
    s32 munera[VI];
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
        ultra += clausa[k] == LONGE ? I : ZEPHYRUM;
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
        si (clausa[k] != LONGE)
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

/* quot funguli et limi in quoque cubiculo; loca */
interior constans character*
_incolas_iudicare (
           constans Hypogeum* s,
      constans HypogeumMores* m,
    constans HypogeumIncolae* incolae)
{
    b32 visa[IV];
    s32 funguli[IX];
    s32 limi[IX];
    s32 soli[IX];
    s32 k;
    s32 n;

    memset(funguli, ZEPHYRUM, magnitudo(funguli));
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
            funguli[c]++;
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

            si (d_x * d_x + d_z * d_z < m->spatium * m->spatium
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
        per (n = ZEPHYRUM; !p && k != s->scala
            && n < s->cubiculorum - V; n++)
        {
            si (   !visa[n]
                && m->communia[n].funguli == funguli[k]
                && m->communia[n].limi    == limi[k])
            {
                visa[n]  = VERUM;
                p        = &m->communia[n];
            }
        }
        si (k == s->scala)
        {
            perge;
        }
        si (!p || p->funguli != funguli[k] || p->limi != limi[k])
        {
            redde "portio cubiculi";
        }
        si (soli[k] != (funguli[k] < m->funguli_soli ? funguli[k]
                : m->funguli_soli))
        {
            redde "funguli uni lusori";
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
    }
    summa = _addere(summa, s->ostiorum);
    per (k = ZEPHYRUM; k < s->ostiorum; k++)
    {
        summa = _addere(summa, s->ostia[k].a);
        summa = _addere(summa, s->ostia[k].b);
        summa = _addere(summa, s->ostia[k].x);
        summa = _addere(summa, s->ostia[k].z);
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
         HypogeumMores mores = hypogeum_mores_ordinarii();
       HypogeumIncolae incolae;
              Hypogeum solum;
    constans character* causa;
             character  textus[CCLVI];
                   s32  cubicula[X];
                   s32  conatus_soli      = ZEPHYRUM;
                   s32  conatus_incolarum = ZEPHYRUM;
                   s32  pravi             = ZEPHYRUM;
                   s32  victi             = ZEPHYRUM;
                   s32  remedia           = ZEPHYRUM;
                   i64  summa             = I;
                   s32  k;
                   s32  n;

    (vacuum)c;
    CREDO_GRADUS("mille sola leges omnes servant");
    memset(cubicula, ZEPHYRUM, magnitudo(cubicula));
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
        summa  = _structuram_addere(summa, &solum);
        summa  = _incolas_addere(summa, &incolae);
    }
    CREDO_AEQUALIS_S32(pravi, ZEPHYRUM);
    imprimere("cubicula VII %d, VIII %d, IX %d; conatus maximi: solum "
        "%d, incolae %d; remedia %d ex %d; summa %08x%08x\n",
        cubicula[VII], cubicula[VIII], cubicula[IX], conatus_soli,
        conatus_incolarum, remedia, victi, (i32)(summa >> XXXII),
        (i32)(summa & 0xFFFFFFFFULL));

    CREDO_GRADUS("numerus quisque cubiculorum saepe fit");
    CREDO_MAIOR_S32(cubicula[VII], CC);
    CREDO_MAIOR_S32(cubicula[VIII], CC);
    CREDO_MAIOR_S32(cubicula[IX], CC);

    CREDO_GRADUS("conatus longe infra terminum");
    CREDO_MINOR_S32(conatus_soli, HYPOGEUM_CONATUS_MAXIMI / IV);

    CREDO_GRADUS("remedium circa quartam partem");
    CREDO_MAIOR_S32(remedia * C, victi * XXIII);
    CREDO_MINOR_S32(remedia * C, victi * XXVII);

    CREDO_GRADUS("summa in omni machina eadem");
    CREDO_AEQUALIS_I64(summa, SUMMA_FIXA);
}

interior vacuum
_sectio_iterum (
    CredoContextus* c)
{
      HypogeumMores mores = hypogeum_mores_ordinarii();
    HypogeumIncolae primi;
    HypogeumIncolae iidem;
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
        memset(&iidem, 0x5A, magnitudo(iidem));
        (vacuum)_solum_facere(k, &solum);
        (vacuum)_solum_facere(k, &idem);
        ante = solum;
        (vacuum)hypogeum_incolas_distribuere(&solum, &mores, I, &primi,
            NIHIL);
        (vacuum)hypogeum_incolas_distribuere(&idem, &mores, I, &iidem,
            NIHIL);
        (vacuum)hypogeum_incolas_distribuere(&solum, &mores, II,
            &alteri, NIHIL);
        si (   _structuram_addere(I, &solum)
                != _structuram_addere(I, &idem)
            || _structuram_addere(I, &solum)
                != _structuram_addere(I, &ante)
            || memcmp(&solum, &ante, magnitudo(solum)) != ZEPHYRUM
            || _incolas_addere(I, &primi) != _incolas_addere(I, &iidem))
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
        idem.castellum_x  = solum.castellum_x;
        idem.castellum_z  = solum.castellum_z;
        a                 = _structuram_addere(I, &solum);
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
                s32 pravi         = ZEPHYRUM;
                s32 eadem_loca    = ZEPHYRUM;
                s32 omnia         = ZEPHYRUM;
                s32 k;
                s32 n;

    (vacuum)c;
    CREDO_GRADUS("mores mutati distributionem mutant");
    mores.vestibulum.funguli      = VIII;
    mores.clavis.limi             = II;
    mores.trochlea.funguli        = I;
    mores.communia[ZEPHYRUM].limi = I;
    mores.funguli_soli            = V;
    mores.margo                   = I;
    mores.spatium_ostii           = II;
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
    mores = hypogeum_mores_ordinarii();
    mores.vestibulum.funguli  = HYPOGEUM_FUNGULI_MAXIMI;
    mores.vestibulum.limi     = HYPOGEUM_LIMI_MAXIMI;
    mores.clavis              = mores.vestibulum;
    mores.demersum            = mores.vestibulum;
    mores.trochlea            = mores.vestibulum;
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
            || incolae.numerus != XII * (solum.cubiculorum - I)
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
