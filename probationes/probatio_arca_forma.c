/* probatio_arca_forma.c - obiectum sigillatum arcae (arca-plan-1 T3)
 *
 * Forma PINNATUR tribus modis: (1) obiectum aureum parvum in
 * probationes/fixa/arca/obiectum_aureum.bin; (2) idem obiectum hic
 * MANU ex aead_sigillare et tabula spec II.3 constructum, sine
 * arca_forma; (3) sigillum SHA-256 obiecti trium frustorum.
 * Claves et fortuita hic octeti numerantes sunt, numquam veri.
 *
 * ARCA_AUREUM_SCRIBERE=1 obiectum aureum denuo scribit (solum cum
 * forma CONSULTO mutatur - tunc numerus formae quoque mutandus). */
#include "latina.h"
#include "piscina.h"
#include "chorda.h"
#include "filum.h"
#include "sigillum.h"
#include "credo.h"
#include "aead.h"
#include "arca_anulus.h"
#include "arca_forma.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define VIA_AUREI   "probationes/fixa/arca/obiectum_aureum.bin"
#define ARCA_FIXA   "01M7K0QRG4AW6EX0XFECK5RV6M"
#define TITULUS     "a/massae/x"
#define AUREUM_PLANUM  C

/* sigillum SHA-256 obiecti trium frustorum (II * ARCA_FRUSTUM +
 * ARCA_FRUSTUM / II octeti exempli, ARCA_MASSA, TITULUS, anulus et
 * fortuita fixa) - pinna regressionis, post constructionem manu
 * frustorum primi et ultimi (sectio aureum) capta */
#define SIGILLUM_TRIUM \
    "8d34db1a39583dd59f94c05dfea0c88c213871240d099b143b772dcef28c14ff"

interior vacuum
_anulus_fixus (
    ArcaAnulus* a,
           i32  numerus)
{
    i32 m;
    i32 k;

    memset(a, ZEPHYRUM, magnitudo(*a));
    memcpy(a->arca, ARCA_FIXA, XXVI);
    per (k = ZEPHYRUM; k < ARCA_CLAVIS; k++)
    {
        a->nomina[k] = (i8)(0xA0 + k);
    }
    a->numerus = numerus;
    per (m = ZEPHYRUM; m < numerus; m++)
    {
        per (k = ZEPHYRUM; k < ARCA_CLAVIS; k++)
        {
            a->magistrae[m][k] = (i8)(((m + I) * XVI + k) & 0xff);
        }
    }
}

interior vacuum
_fortuita_fixa (
     i8* f,
    i32  semen)
{
    i32 k;

    per (k = ZEPHYRUM; k < ARCA_FORTUITA_MENSURA; k++)
    {
        f[k] = (i8)((0xC0 + semen + k) & 0xff);
    }
}

/* exemplum planum n octetorum */
interior chorda
_exemplum (
    Piscina* p,
        i32  n)
{
    chorda e;
       i32 k;

    e.datum    = (i8*)piscina_allocare(p, (memoriae_index)(n + I));
    e.mensura  = n;
    per (k = ZEPHYRUM; k < n; k++)
    {
        e.datum[k] = (i8)((k * XXXI + (k >> VIII)) & 0xff);
    }
    redde e;
}

interior i32
_frusta (
    i32 n)
{
    redde n == ZEPHYRUM ? I
        : (n + ARCA_FRUSTUM - I) / ARCA_FRUSTUM;
}

interior i32
_mensura_sigillata (
    i32 n)
{
    redde ARCA_CAPUT_MENSURA + n + ARCA_SIGNUM * _frusta(n);
}

interior chorda
_titulus (
    Piscina* p)
{
    redde chorda_ex_literis(TITULUS, p);
}

interior chorda
_copia (
     chorda  o,
    Piscina* p)
{
    chorda c;

    c.datum = (i8*)piscina_allocare(p, (memoriae_index)(o.mensura
        + I));
    c.mensura = o.mensura;
    memcpy(c.datum, o.datum, (size_t)o.mensura);
    redde c;
}

interior vacuum
_ordo_magnus (
     i8* exitus,
    i32  valor)
{
    exitus[0] = (i8)((valor >> XXIV) & 0xff);
    exitus[1] = (i8)((valor >> XVI) & 0xff);
    exitus[2] = (i8)((valor >> VIII) & 0xff);
    exitus[3] = (i8)(valor & 0xff);
}

/* mensurae probandae */
#define MENSURAE_NUMERUS VI

interior i32
_mensura_probanda (
    i32 k)
{
    commutatio (k)
    {
        casus 0:  redde ZEPHYRUM;
        casus 1:  redde I;
        casus 2:  redde ARCA_FRUSTUM - I;
        casus 3:  redde ARCA_FRUSTUM;
        casus 4:  redde ARCA_FRUSTUM + I;
        ordinarius: redde III * ARCA_FRUSTUM + V;
    }
}


/* ==================================================
 * iter
 * ================================================== */

interior vacuum
_sectio_iter (
    CredoContextus* c)
{
    ArcaAnulus a;
           i32 k;

    (vacuum)c;
    _anulus_fixus(&a, I);
    per (k = ZEPHYRUM; k < MENSURAE_NUMERUS; k++)
    {
           Piscina* p = piscina_generare_dynamicum("arca_iter",
                         IV * ARCA_FRUSTUM);
               i32 n       = _mensura_probanda(k);
            chorda planum  = _exemplum(p, n);
            chorda obiectum;
            chorda apertum;
         ArcaGenus genus = ARCA_ANULUS;
         character gradus[LXIV];

        sprintf(gradus, "mensura %u", (insignatus integer)n);
        CREDO_GRADUS(gradus);
        obiectum = arca_sigillare_totum(&a, ARCA_SEGMENTUM, _titulus(p),
            planum, p);
        CREDO_AEQUALIS_I32((i32)obiectum.mensura,
            _mensura_sigillata(n));
        si (obiectum.mensura > ZEPHYRUM)
        {
            CREDO_VERUM(arca_aperire_totum(&a, _titulus(p), obiectum, p,
                &apertum, &genus));
            CREDO_AEQUALIS_I32((i32)genus, (i32)ARCA_SEGMENTUM);
            CREDO_AEQUALIS_I32((i32)apertum.mensura, n);
            CREDO_VERUM(n == ZEPHYRUM || memcmp(apertum.datum,
                planum.datum, (size_t)n) == ZEPHYRUM);
            /* planum in obiecto non apparet */
            si (n >= LXIV)
            {
                CREDO_VERUM(memcmp(obiectum.datum + ARCA_CAPUT_MENSURA,
                    planum.datum, LXIV) != ZEPHYRUM);
            }
        }
        piscina_destruere(p);
    }
}


/* ==================================================
 * rivus = totum
 * ================================================== */

interior vacuum
_sectio_rivus (
    CredoContextus* c)
{
    ArcaAnulus a;
            i8 fortuita[ARCA_FORTUITA_MENSURA];
           i32 k;

    (vacuum)c;
    _anulus_fixus(&a, I);
    _fortuita_fixa(fortuita, ZEPHYRUM);
    per (k = ZEPHYRUM; k < MENSURAE_NUMERUS; k++)
    {
          Piscina* p = piscina_generare_dynamicum("arca_rivus",
                        IV * ARCA_FRUSTUM);
              i32  n       = _mensura_probanda(k);
           chorda  planum  = _exemplum(p, n);
           chorda  totum;
               i8* capsa  = (i8*)piscina_allocare(p,
                        (memoriae_index)(ARCA_FRUSTUM + ARCA_SIGNUM));
               i8 caput[ARCA_CAPUT_MENSURA];
        ArcaRivus r;
        ArcaGenus genus = ARCA_ANULUS;
              i32 locus = ZEPHYRUM;   /* in plano */
              i32 sedes = ARCA_CAPUT_MENSURA;   /* in toto */
              b32 ultimum;
        character gradus[LXIV];

        sprintf(gradus, "mensura %u", (insignatus integer)n);
        CREDO_GRADUS(gradus);
        totum = arca_sigillare_totum_cum(&a, ARCA_IMAGO, _titulus(p),
            planum, fortuita, p);
        CREDO_NECESSE((i32)totum.mensura == _mensura_sigillata(n));

        /* sigillare per rivum: octeti idem */
        arca_rivum_delere(&r);
        CREDO_NECESSE(arca_sigillare_incipere(&r, &a, ARCA_IMAGO,
            _titulus(p), fortuita, caput));
        CREDO_OCTETI_AEQUALES(caput, totum.datum, ARCA_CAPUT_MENSURA);
        fac
        {
            i32 pars = n - locus > ARCA_FRUSTUM ? ARCA_FRUSTUM
                                                : n - locus;
            i32 scripta;

            ultimum = locus + pars == n;
            si (pars > ZEPHYRUM)
            {
                memcpy(capsa, planum.datum + locus, (size_t)pars);
            }
            scripta = arca_sigillare_frustum(&r, capsa, pars, ultimum);
            CREDO_NECESSE(scripta == pars + ARCA_SIGNUM);
            CREDO_VERUM(memcmp(capsa, totum.datum + sedes,
                (size_t)scripta) == ZEPHYRUM);
            locus += pars;
            sedes += scripta;
        }
        dum (!ultimum);
        CREDO_AEQUALIS_I32(sedes, (i32)totum.mensura);

        /* aperire per rivum */
        arca_rivum_delere(&r);
        CREDO_NECESSE(arca_aperire_incipere(&r, &a, _titulus(p),
            totum.datum, &genus));
        CREDO_AEQUALIS_I32((i32)genus, (i32)ARCA_IMAGO);
        locus = ZEPHYRUM;
        sedes = ARCA_CAPUT_MENSURA;
        fac
        {
            i32 restat = (i32)totum.mensura - sedes;
            i32 pars   = restat > ARCA_FRUSTUM + ARCA_SIGNUM
                       ? ARCA_FRUSTUM + ARCA_SIGNUM : restat;
            s32 plana;

            ultimum = sedes + pars == (i32)totum.mensura;
            memcpy(capsa, totum.datum + sedes, (size_t)pars);
            plana = arca_aperire_frustum(&r, capsa, pars, ultimum);
            CREDO_NECESSE(plana == (s32)(pars - ARCA_SIGNUM));
            CREDO_VERUM(plana == ZEPHYRUM || memcmp(capsa,
                planum.datum + locus, (size_t)plana) == ZEPHYRUM);
            locus += (i32)plana;
            sedes += pars;
        }
        dum (!ultimum);
        CREDO_AEQUALIS_I32(locus, n);
        piscina_destruere(p);
    }
}


/* ==================================================
 * aureum: forma manu constructa
 * ================================================== */

/* caput generis 1-3 MANU ex tabula spec II.3; clavis obiecti =
 * fortuita[0..31], vector involucri = fortuita[32..43] */
interior vacuum
_caput_manu (
    constans ArcaAnulus* a,
                    i32  genus,
                    i32  magistra,
     constans character* titulus,
            constans i8* fortuita,
                     i8* caput)
{
     i8 clavis_involucri[ARCA_CLAVIS];
     i8 aad[XVI + CXXVIII];
    i32 tn = (i32)strlen(titulus);

    memset(caput, ZEPHYRUM, ARCA_CAPUT_MENSURA);
    caput[0] = 'A';
    caput[1] = 'R';
    caput[2] = 'C';
    caput[3] = 'A';
    caput[4] = I;
    caput[5] = (i8)genus;
    _ordo_magnus(caput + VIII, magistra);
    _ordo_magnus(caput + XII, (i32)1048576);
    memcpy(caput + XVI, fortuita + XXXII, XII);
    memcpy(caput + XXVIII, fortuita, XXXII);
    (vacuum)arca_anulum_clavem_involucri(a, magistra, clavis_involucri);
    memcpy(aad, caput, XVI);
    memcpy(aad + XVI, titulus, (size_t)tn);
    aead_sigillare(clavis_involucri, caput + XVI, aad, XVI + tn,
        caput + XXVIII, XXXII, caput + LX);
}

/* frustum MANU: planum (n) in capsam, sigillatum sub clave obiecti */
interior vacuum
_frustum_manu (
    constans i8* clavis,
    constans i8* caput,
            i32  index,
            b32  ultimum,
    constans i8* planum,
            i32  n,
             i8* capsa)
{
    i8 vector[XII];

    memset(vector, ZEPHYRUM, magnitudo(vector));
    _ordo_magnus(vector + VII, index);
    vector[XI] = (i8)(ultimum ? I : ZEPHYRUM);
    si (n > ZEPHYRUM)
    {
        memcpy(capsa, planum, (size_t)n);
    }
    aead_sigillare(clavis, vector, caput, ARCA_CAPUT_MENSURA, capsa, n,
        capsa + n);
}

interior vacuum
_sectio_aureum (
    CredoContextus* c)
{
     Piscina* p = piscina_generare_dynamicum("arca_aureum",
                   VIII * ARCA_FRUSTUM);
    ArcaAnulus  a;
            i8  fortuita[ARCA_FORTUITA_MENSURA];
            i8  caput[ARCA_CAPUT_MENSURA];
            i8* manu = (i8*)piscina_allocare(p,
                   (memoriae_index)(ARCA_FRUSTUM + ARCA_SIGNUM));
        chorda planum;
        chorda obiectum;
        chorda aureum;
        chorda magnum;
      Sigillum s;
     character hex[SIGILLUM_HEX_MENSURA];
           i32 n;

    (vacuum)c;
    _anulus_fixus(&a, I);
    _fortuita_fixa(fortuita, ZEPHYRUM);

    CREDO_GRADUS("parvum: manu = arca_forma");
    planum   = _exemplum(p, AUREUM_PLANUM);
    obiectum = arca_sigillare_totum_cum(&a, ARCA_MASSA, _titulus(p),
        planum, fortuita, p);
    CREDO_NECESSE((i32)obiectum.mensura
        == ARCA_CAPUT_MENSURA + AUREUM_PLANUM + ARCA_SIGNUM);
    _caput_manu(&a, (i32)ARCA_MASSA, I, TITULUS, fortuita, caput);
    CREDO_OCTETI_AEQUALES(obiectum.datum, caput, ARCA_CAPUT_MENSURA);
    _frustum_manu(fortuita, caput, ZEPHYRUM, VERUM, planum.datum,
        AUREUM_PLANUM, manu);
    CREDO_OCTETI_AEQUALES(obiectum.datum + ARCA_CAPUT_MENSURA, manu,
        AUREUM_PLANUM + ARCA_SIGNUM);

    CREDO_GRADUS("parvum: = plagula aurea");
    si (getenv("ARCA_AUREUM_SCRIBERE"))
    {
        CREDO_NECESSE(filum_scribere(VIA_AUREI, obiectum));
    }
    aureum = filum_legere_totum(VIA_AUREI, p);
    CREDO_NECESSE(aureum.mensura == obiectum.mensura);
    CREDO_OCTETI_AEQUALES(aureum.datum, obiectum.datum,
        obiectum.mensura);

    CREDO_GRADUS("tria frusta: primum et ultimum manu");
    n       = II * ARCA_FRUSTUM + ARCA_FRUSTUM / II;
    planum  = _exemplum(p, n);
    magnum  = arca_sigillare_totum_cum(&a, ARCA_MASSA, _titulus(p),
        planum, fortuita, p);
    CREDO_NECESSE((i32)magnum.mensura == _mensura_sigillata(n));
    CREDO_OCTETI_AEQUALES(magnum.datum, caput, ARCA_CAPUT_MENSURA);
    _frustum_manu(fortuita, caput, ZEPHYRUM, FALSUM, planum.datum,
        ARCA_FRUSTUM, manu);
    CREDO_VERUM(memcmp(magnum.datum + ARCA_CAPUT_MENSURA, manu,
        ARCA_FRUSTUM + ARCA_SIGNUM) == ZEPHYRUM);
    _frustum_manu(fortuita, caput, II, VERUM,
        planum.datum + II * ARCA_FRUSTUM, ARCA_FRUSTUM / II, manu);
    CREDO_VERUM(memcmp(magnum.datum + ARCA_CAPUT_MENSURA
        + II * (ARCA_FRUSTUM + ARCA_SIGNUM), manu,
        ARCA_FRUSTUM / II + ARCA_SIGNUM) == ZEPHYRUM);

    CREDO_GRADUS("tria frusta: sigillum pinnatum");
    s = sigillum_computare(magnum.datum,
        (memoriae_index)magnum.mensura);
    sigillum_hex(&s, hex);
    CREDO_LITERAE_AEQUALES(hex, SIGILLUM_TRIUM);
    piscina_destruere(p);
}


/* ==================================================
 * recusationes
 * ================================================== */

/* obiectum trium frustorum plenorum + V octeti (IV frusta) */
interior chorda
_obiectum_magnum (
    constans ArcaAnulus* a,
                Piscina* p,
                 chorda* planum)
{
    i8 fortuita[ARCA_FORTUITA_MENSURA];

    _fortuita_fixa(fortuita, I);
    *planum = _exemplum(p, II * ARCA_FRUSTUM + V);
    redde arca_sigillare_totum_cum(a, ARCA_SEGMENTUM, _titulus(p),
        *planum, fortuita, p);
}

interior b32
_aperitur (
    constans ArcaAnulus* a,
                 chorda  obiectum,
                Piscina* p)
{
       chorda planum;
    ArcaGenus genus;

    redde arca_aperire_totum(a, _titulus(p), obiectum, p, &planum,
        &genus);
}

#define SEDES_FRUSTI(i) \
    (ARCA_CAPUT_MENSURA + (i) * (ARCA_FRUSTUM + ARCA_SIGNUM))

interior vacuum
_sectio_truncatio (
    CredoContextus* c)
{
      Piscina* p = piscina_generare_dynamicum("arca_truncatio",
                    VIII * ARCA_FRUSTUM);
    ArcaAnulus  a;
     ArcaRivus  r;
     ArcaGenus  genus;
        chorda  planum;
        chorda  obiectum;
        chorda  truncatum;
            i8* capsa = (i8*)piscina_allocare(p,
                    (memoriae_index)(ARCA_FRUSTUM + ARCA_SIGNUM));

    (vacuum)c;
    _anulus_fixus(&a, I);
    obiectum = _obiectum_magnum(&a, p, &planum);
    CREDO_NECESSE((i32)obiectum.mensura
        == _mensura_sigillata(II * ARCA_FRUSTUM + V));
    CREDO_NECESSE(_aperitur(&a, obiectum, p));

    CREDO_GRADUS("rivus: frustum II ut ultimum");
    arca_rivum_delere(&r);
    CREDO_NECESSE(arca_aperire_incipere(&r, &a, _titulus(p),
        obiectum.datum, &genus));
    memcpy(capsa, obiectum.datum + SEDES_FRUSTI(0),
        ARCA_FRUSTUM + ARCA_SIGNUM);
    CREDO_NECESSE(arca_aperire_frustum(&r, capsa,
        ARCA_FRUSTUM + ARCA_SIGNUM, FALSUM) == (s32)ARCA_FRUSTUM);
    memcpy(capsa, obiectum.datum + SEDES_FRUSTI(1),
        ARCA_FRUSTUM + ARCA_SIGNUM);
    CREDO_AEQUALIS_S32(arca_aperire_frustum(&r, capsa,
        ARCA_FRUSTUM + ARCA_SIGNUM, VERUM), -I);
    CREDO_VERUM(capsa[0] == ZEPHYRUM && capsa[ARCA_FRUSTUM / II]
        == ZEPHYRUM && capsa[ARCA_FRUSTUM - I] == ZEPHYRUM);
    /* rivus mortuus */
    memcpy(capsa, obiectum.datum + SEDES_FRUSTI(1),
        ARCA_FRUSTUM + ARCA_SIGNUM);
    CREDO_AEQUALIS_S32(arca_aperire_frustum(&r, capsa,
        ARCA_FRUSTUM + ARCA_SIGNUM, FALSUM), -I);

    CREDO_GRADUS("finire: vocator qui 'ultimum' ex lectione brevi sumit");
    /* recensio I1: obiectum post frustum plenum sectum; vocator
     * frusta plena ut non ultima legit et finem fili invenit - frusta
     * aperiuntur, sed arca_aperire_finire obiectum NON totum dicit */
    arca_rivum_delere(&r);
    CREDO_NECESSE(arca_aperire_incipere(&r, &a, _titulus(p),
        obiectum.datum, &genus));
    memcpy(capsa, obiectum.datum + SEDES_FRUSTI(0),
        ARCA_FRUSTUM + ARCA_SIGNUM);
    CREDO_NECESSE(arca_aperire_frustum(&r, capsa,
        ARCA_FRUSTUM + ARCA_SIGNUM, FALSUM) == (s32)ARCA_FRUSTUM);
    memcpy(capsa, obiectum.datum + SEDES_FRUSTI(1),
        ARCA_FRUSTUM + ARCA_SIGNUM);
    CREDO_NECESSE(arca_aperire_frustum(&r, capsa,
        ARCA_FRUSTUM + ARCA_SIGNUM, FALSUM) == (s32)ARCA_FRUSTUM);
    CREDO_FALSUM(arca_aperire_finire(&r));
    CREDO_FALSUM(r.vivus);
    CREDO_FALSUM(arca_aperire_finire(&r));

    CREDO_GRADUS("finire: obiectum totum");
    arca_rivum_delere(&r);
    CREDO_NECESSE(arca_aperire_incipere(&r, &a, _titulus(p),
        obiectum.datum, &genus));
    memcpy(capsa, obiectum.datum + SEDES_FRUSTI(0),
        ARCA_FRUSTUM + ARCA_SIGNUM);
    (vacuum)arca_aperire_frustum(&r, capsa, ARCA_FRUSTUM + ARCA_SIGNUM,
        FALSUM);
    memcpy(capsa, obiectum.datum + SEDES_FRUSTI(1),
        ARCA_FRUSTUM + ARCA_SIGNUM);
    (vacuum)arca_aperire_frustum(&r, capsa, ARCA_FRUSTUM + ARCA_SIGNUM,
        FALSUM);
    memcpy(capsa, obiectum.datum + SEDES_FRUSTI(2), V + ARCA_SIGNUM);
    CREDO_NECESSE(arca_aperire_frustum(&r, capsa, V + ARCA_SIGNUM,
        VERUM) == (s32)V);
    CREDO_VERUM(arca_aperire_finire(&r));
    /* semel: rivus deletus */
    CREDO_FALSUM(arca_aperire_finire(&r));

    CREDO_GRADUS("finire: post recusationem; rivus nullus; NIHIL");
    arca_rivum_delere(&r);
    CREDO_NECESSE(arca_aperire_incipere(&r, &a, _titulus(p),
        obiectum.datum, &genus));
    memcpy(capsa, obiectum.datum + SEDES_FRUSTI(1),
        ARCA_FRUSTUM + ARCA_SIGNUM);
    CREDO_AEQUALIS_S32(arca_aperire_frustum(&r, capsa,
        ARCA_FRUSTUM + ARCA_SIGNUM, FALSUM), -I);
    CREDO_FALSUM(arca_aperire_finire(&r));
    arca_rivum_delere(&r);
    CREDO_FALSUM(arca_aperire_finire(&r));
    CREDO_FALSUM(arca_aperire_finire(NIHIL));
    /* rivus sigillans finitus non est obiectum apertum totum */
    {
        i8 fortuita[ARCA_FORTUITA_MENSURA];
        i8 caput[ARCA_CAPUT_MENSURA];

        _fortuita_fixa(fortuita, V);
        arca_rivum_delere(&r);
        CREDO_NECESSE(arca_sigillare_incipere(&r, &a, ARCA_MASSA,
            _titulus(p), fortuita, caput));
        CREDO_FALSUM(arca_aperire_finire(&r));
        /* nec rivus sigillans qui frustum ultimum SCRIPSIT */
        arca_rivum_delere(&r);
        CREDO_NECESSE(arca_sigillare_incipere(&r, &a, ARCA_MASSA,
            _titulus(p), fortuita, caput));
        memset(capsa, 0x44, X);
        CREDO_NECESSE(arca_sigillare_frustum(&r, capsa, X, VERUM)
            == X + ARCA_SIGNUM);
        CREDO_VERUM(r.finitus);
        CREDO_FALSUM(arca_aperire_finire(&r));
    }

    CREDO_GRADUS("frustum ultimum vacuum post plenum (recensio M6)");
    /* sigillator rivalis qui finem sero discit: I MiB plenum non
     * ultimum + ultimum vacuum - aperitur, planum I MiB */
    {
        ArcaRivus s;
               i8 fortuita[ARCA_FORTUITA_MENSURA];
               i8 caput[ARCA_CAPUT_MENSURA];
               i8 cauda[ARCA_SIGNUM];
           chorda geminum;
           chorda apertum;

        _fortuita_fixa(fortuita, VI);
        arca_rivum_delere(&s);
        CREDO_NECESSE(arca_sigillare_incipere(&s, &a, ARCA_MASSA,
            _titulus(p), fortuita, caput));
        memcpy(capsa, planum.datum, ARCA_FRUSTUM);
        CREDO_NECESSE(arca_sigillare_frustum(&s, capsa, ARCA_FRUSTUM,
            FALSUM) == ARCA_FRUSTUM + ARCA_SIGNUM);
        CREDO_NECESSE(arca_sigillare_frustum(&s, cauda, ZEPHYRUM, VERUM)
            == ARCA_SIGNUM);
        geminum.mensura  = ARCA_CAPUT_MENSURA + ARCA_FRUSTUM
            + II * ARCA_SIGNUM;
        geminum.datum    = (i8*)piscina_allocare(p,
            (memoriae_index)geminum.mensura);
        memcpy(geminum.datum, caput, ARCA_CAPUT_MENSURA);
        memcpy(geminum.datum + ARCA_CAPUT_MENSURA, capsa,
            ARCA_FRUSTUM + ARCA_SIGNUM);
        memcpy(geminum.datum + ARCA_CAPUT_MENSURA + ARCA_FRUSTUM
            + ARCA_SIGNUM, cauda, ARCA_SIGNUM);
        CREDO_VERUM(arca_aperire_totum(&a, _titulus(p), geminum, p,
            &apertum, &genus));
        CREDO_AEQUALIS_I32((i32)apertum.mensura, ARCA_FRUSTUM);
        CREDO_VERUM(memcmp(apertum.datum, planum.datum, ARCA_FRUSTUM)
            == ZEPHYRUM);
    }

    CREDO_GRADUS("totum: post frustum II sectum");
    truncatum          = obiectum;
    truncatum.mensura  = SEDES_FRUSTI(2);
    CREDO_FALSUM(_aperitur(&a, truncatum, p));
    CREDO_GRADUS("totum: post frustum I sectum");
    truncatum.mensura  = SEDES_FRUSTI(1);
    CREDO_FALSUM(_aperitur(&a, truncatum, p));
    CREDO_GRADUS("totum: octetus ultimus abest");
    truncatum.mensura  = obiectum.mensura - I;
    CREDO_FALSUM(_aperitur(&a, truncatum, p));
    CREDO_GRADUS("totum: caput solum; caput truncatum");
    truncatum.mensura  = ARCA_CAPUT_MENSURA;
    CREDO_FALSUM(_aperitur(&a, truncatum, p));
    truncatum.mensura  = ARCA_CAPUT_MENSURA - I;
    CREDO_FALSUM(_aperitur(&a, truncatum, p));
    truncatum.mensura  = ARCA_CAPUT_MENSURA + ARCA_SIGNUM - I;
    CREDO_FALSUM(_aperitur(&a, truncatum, p));
    piscina_destruere(p);
}

interior vacuum
_sectio_ordo (
    CredoContextus* c)
{
      Piscina* p = piscina_generare_dynamicum("arca_ordo",
                    XVI * ARCA_FRUSTUM);
    ArcaAnulus a;
        chorda planum;
        chorda obiectum;
        chorda mutatum;
           i32 plenum = ARCA_FRUSTUM + ARCA_SIGNUM;
           i32 cauda;

    (vacuum)c;
    _anulus_fixus(&a, I);
    obiectum  = _obiectum_magnum(&a, p, &planum);
    cauda     = (i32)obiectum.mensura - SEDES_FRUSTI(2);

    CREDO_GRADUS("transposita 0 et 1");
    mutatum = _copia(obiectum, p);
    memcpy(mutatum.datum + SEDES_FRUSTI(0),
        obiectum.datum + SEDES_FRUSTI(1), (size_t)plenum);
    memcpy(mutatum.datum + SEDES_FRUSTI(1),
        obiectum.datum + SEDES_FRUSTI(0), (size_t)plenum);
    CREDO_FALSUM(_aperitur(&a, mutatum, p));

    CREDO_GRADUS("iteratum: 0, 0, 2");
    mutatum = _copia(obiectum, p);
    memcpy(mutatum.datum + SEDES_FRUSTI(1),
        obiectum.datum + SEDES_FRUSTI(0), (size_t)plenum);
    CREDO_FALSUM(_aperitur(&a, mutatum, p));

    CREDO_GRADUS("omissum: 0, 2");
    mutatum = _copia(obiectum, p);
    memcpy(mutatum.datum + SEDES_FRUSTI(1),
        obiectum.datum + SEDES_FRUSTI(2), (size_t)cauda);
    mutatum.mensura = SEDES_FRUSTI(1) + cauda;
    CREDO_FALSUM(_aperitur(&a, mutatum, p));

    CREDO_GRADUS("additum: 0, 1, 1, 2");
    mutatum.datum = (i8*)piscina_allocare(p,
        (memoriae_index)(obiectum.mensura + plenum));
    memcpy(mutatum.datum, obiectum.datum, (size_t)SEDES_FRUSTI(2));
    memcpy(mutatum.datum + SEDES_FRUSTI(2),
        obiectum.datum + SEDES_FRUSTI(1), (size_t)plenum);
    memcpy(mutatum.datum + SEDES_FRUSTI(3),
        obiectum.datum + SEDES_FRUSTI(2), (size_t)cauda);
    mutatum.mensura = obiectum.mensura + plenum;
    CREDO_FALSUM(_aperitur(&a, mutatum, p));
    piscina_destruere(p);
}

interior vacuum
_sectio_mutatio (
    CredoContextus* c)
{
    ArcaAnulus a;
            i8 fortuita[ARCA_FORTUITA_MENSURA];
        chorda obiectum;
        chorda mutatum;
           i32 k;
           i32 recusata = ZEPHYRUM;

    _anulus_fixus(&a, I);
    _fortuita_fixa(fortuita, II);
    obiectum = arca_sigillare_totum_cum(&a, ARCA_MASSA,
        _titulus(c->piscina), _exemplum(c->piscina, CC), fortuita,
        c->piscina);
    CREDO_NECESSE(obiectum.mensura > ZEPHYRUM);
    CREDO_NECESSE(_aperitur(&a, obiectum, c->piscina));

    CREDO_GRADUS("omnis octetus obiecti");
    per (k = ZEPHYRUM; k < (i32)obiectum.mensura; k++)
    {
        mutatum           = _copia(obiectum, c->piscina);
        mutatum.datum[k]  = (i8)(mutatum.datum[k] ^ I);
        si (!_aperitur(&a, mutatum, c->piscina))
        {
            recusata++;
        }
    }
    CREDO_AEQUALIS_I32(recusata, (i32)obiectum.mensura);

    CREDO_GRADUS("bit summus cuiusque octeti capitis");
    recusata = ZEPHYRUM;
    per (k = ZEPHYRUM; k < ARCA_CAPUT_MENSURA; k++)
    {
        mutatum           = _copia(obiectum, c->piscina);
        mutatum.datum[k]  = (i8)(mutatum.datum[k] ^ (i8)0x80);
        si (!_aperitur(&a, mutatum, c->piscina))
        {
            recusata++;
        }
    }
    CREDO_AEQUALIS_I32(recusata, ARCA_CAPUT_MENSURA);
}

interior vacuum
_sectio_titulus_alius (
    CredoContextus* c)
{
    ArcaAnulus a;
     ArcaRivus r;
     ArcaGenus genus;
        chorda obiectum;
        chorda planum;

    _anulus_fixus(&a, I);
    obiectum = arca_sigillare_totum(&a, ARCA_MASSA,
        _titulus(c->piscina),
        _exemplum(c->piscina, L), c->piscina);
    CREDO_NECESSE(obiectum.mensura > ZEPHYRUM);
    CREDO_FALSUM(arca_aperire_totum(&a, chorda_ex_literis("a/massae/y",
        c->piscina), obiectum, c->piscina, &planum, &genus));
    CREDO_AEQUALIS_I32((i32)planum.mensura, ZEPHYRUM);
    CREDO_FALSUM(arca_aperire_totum(&a, chorda_ex_literis("a/massae/",
        c->piscina), obiectum, c->piscina, &planum, &genus));
    CREDO_FALSUM(arca_aperire_totum(&a, chorda_ex_literis("a/massae/xx",
        c->piscina), obiectum, c->piscina, &planum, &genus));
    arca_rivum_delere(&r);
    CREDO_FALSUM(arca_aperire_incipere(&r, &a, chorda_ex_literis(
        "b/massae/x", c->piscina), obiectum.datum, &genus));
    CREDO_FALSUM(r.vivus);
    CREDO_VERUM(arca_aperire_incipere(&r, &a, _titulus(c->piscina),
        obiectum.datum, &genus));
}

interior vacuum
_sectio_magistra (
    CredoContextus* c)
{
    ArcaAnulus unus;
    ArcaAnulus duo;
    ArcaAnulus alius;
     ArcaGenus genus     = ARCA_ANULUS;
           i32 magistra  = ZEPHYRUM;
        chorda sub_prima;
        chorda sub_secunda;
        chorda planum;

    _anulus_fixus(&unus, I);
    _anulus_fixus(&duo, II);
    sub_prima   = arca_sigillare_totum(&unus, ARCA_SEGMENTUM,
        _titulus(c->piscina), _exemplum(c->piscina, L), c->piscina);
    sub_secunda = arca_sigillare_totum(&duo, ARCA_SEGMENTUM,
        _titulus(c->piscina), _exemplum(c->piscina, L), c->piscina);
    CREDO_NECESSE(sub_prima.mensura > ZEPHYRUM);
    CREDO_NECESSE(sub_secunda.mensura > ZEPHYRUM);

    CREDO_GRADUS("caput magistram dicit");
    CREDO_VERUM(arca_caput_inspicere(sub_prima.datum, &genus,
        &magistra));
    CREDO_AEQUALIS_I32(magistra, I);
    CREDO_AEQUALIS_I32((i32)genus, (i32)ARCA_SEGMENTUM);
    CREDO_VERUM(arca_caput_inspicere(sub_secunda.datum, &genus,
        &magistra));
    CREDO_AEQUALIS_I32(magistra, II);

    CREDO_GRADUS("anulus cum I et II utrumque aperit");
    CREDO_VERUM(arca_aperire_totum(&duo, _titulus(c->piscina),
        sub_prima, c->piscina, &planum, &genus));
    CREDO_VERUM(arca_aperire_totum(&duo, _titulus(c->piscina),
        sub_secunda, c->piscina, &planum, &genus));

    CREDO_GRADUS("anulus cum I sola II non aperit");
    CREDO_FALSUM(arca_aperire_totum(&unus, _titulus(c->piscina),
        sub_secunda, c->piscina, &planum, &genus));

    CREDO_GRADUS("magistra alia eiusdem numeri");
    _anulus_fixus(&alius, I);
    alius.magistrae[0][0] = (i8)(alius.magistrae[0][0] ^ I);
    CREDO_FALSUM(arca_aperire_totum(&alius, _titulus(c->piscina),
        sub_prima, c->piscina, &planum, &genus));
}

interior vacuum
_sectio_caput_malum (
    CredoContextus* c)
{
    ArcaAnulus a;
     ArcaGenus genus;
           i32 magistra;
        chorda obiectum;
            i8 caput[ARCA_CAPUT_MENSURA];

    _anulus_fixus(&a, I);
    obiectum = arca_sigillare_totum(&a, ARCA_IMAGO,
        _titulus(c->piscina),
        _exemplum(c->piscina, X), c->piscina);
    CREDO_NECESSE(obiectum.mensura > ZEPHYRUM);

#define CAPUT_RESTITUERE() \
    memcpy(caput, obiectum.datum, ARCA_CAPUT_MENSURA)

    CAPUT_RESTITUERE();
    CREDO_VERUM(arca_caput_inspicere(caput, &genus, &magistra));
    CREDO_AEQUALIS_I32((i32)genus, (i32)ARCA_IMAGO);

    CREDO_GRADUS("signum ARCA");
    caput[3] = 'B';
    CREDO_FALSUM(arca_caput_inspicere(caput, &genus, &magistra));
    CREDO_GRADUS("forma 2 et 0");
    CAPUT_RESTITUERE();
    caput[4] = II;
    CREDO_FALSUM(arca_caput_inspicere(caput, &genus, &magistra));
    caput[4] = ZEPHYRUM;
    CREDO_FALSUM(arca_caput_inspicere(caput, &genus, &magistra));
    CREDO_GRADUS("genus 0 et 5");
    CAPUT_RESTITUERE();
    caput[5] = ZEPHYRUM;
    CREDO_FALSUM(arca_caput_inspicere(caput, &genus, &magistra));
    caput[5] = V;
    CREDO_FALSUM(arca_caput_inspicere(caput, &genus, &magistra));
    CREDO_GRADUS("genus 4: magistra 0 poscitur");
    caput[5] = IV;
    CREDO_FALSUM(arca_caput_inspicere(caput, &genus, &magistra));
    _ordo_magnus(caput + VIII, ZEPHYRUM);
    CREDO_VERUM(arca_caput_inspicere(caput, &genus, &magistra));
    CREDO_AEQUALIS_I32((i32)genus, (i32)ARCA_ANULUS);
    CREDO_AEQUALIS_I32(magistra, ZEPHYRUM);
    CREDO_GRADUS("reservati");
    CAPUT_RESTITUERE();
    caput[6] = I;
    CREDO_FALSUM(arca_caput_inspicere(caput, &genus, &magistra));
    CAPUT_RESTITUERE();
    caput[7] = I;
    CREDO_FALSUM(arca_caput_inspicere(caput, &genus, &magistra));
    CREDO_GRADUS("mensura frusti");
    CAPUT_RESTITUERE();
    _ordo_magnus(caput + XII, (i32)1048577);
    CREDO_FALSUM(arca_caput_inspicere(caput, &genus, &magistra));
    _ordo_magnus(caput + XII, (i32)65536);
    CREDO_FALSUM(arca_caput_inspicere(caput, &genus, &magistra));
    _ordo_magnus(caput + XII, ZEPHYRUM);
    CREDO_FALSUM(arca_caput_inspicere(caput, &genus, &magistra));
    CREDO_GRADUS("magistra 0 in genere 1-3");
    CAPUT_RESTITUERE();
    _ordo_magnus(caput + VIII, ZEPHYRUM);
    CREDO_FALSUM(arca_caput_inspicere(caput, &genus, &magistra));
    CREDO_GRADUS("NIHIL");
    CREDO_FALSUM(arca_caput_inspicere(NIHIL, &genus, &magistra));
#undef CAPUT_RESTITUERE
}

interior vacuum
_sectio_claves (
    CredoContextus* c)
{
    ArcaAnulus a;
     ArcaRivus r;
     ArcaRivus alter;
            i8 caput_a[ARCA_CAPUT_MENSURA];
            i8 caput_b[ARCA_CAPUT_MENSURA];
            i8 frustum_a[LXIV + ARCA_SIGNUM];
            i8 frustum_b[LXIV + ARCA_SIGNUM];
        chorda planum = _exemplum(c->piscina, LXIV);
           i32 k;
           i32 pares;

    _anulus_fixus(&a, I);
    CREDO_GRADUS("duae sigillationes: nihil commune");
    arca_rivum_delere(&r);
    arca_rivum_delere(&alter);
    CREDO_NECESSE(arca_sigillare_incipere_fortuito(&r, &a, ARCA_MASSA,
        _titulus(c->piscina), caput_a));
    CREDO_NECESSE(arca_sigillare_incipere_fortuito(&alter, &a,
        ARCA_MASSA, _titulus(c->piscina), caput_b));
    CREDO_OCTETI_AEQUALES(caput_a, caput_b, XVI);
    CREDO_VERUM(memcmp(caput_a + XVI, caput_b + XVI, XII) != ZEPHYRUM);
    CREDO_VERUM(memcmp(caput_a + XXVIII, caput_b + XXVIII, XXXII)
        != ZEPHYRUM);
    CREDO_VERUM(memcmp(caput_a + LX, caput_b + LX, XVI) != ZEPHYRUM);
    CREDO_VERUM(memcmp(r.clavis, alter.clavis, ARCA_CLAVIS)
        != ZEPHYRUM);
    /* clavis obiecti in capite non plana */
    CREDO_VERUM(memcmp(caput_a + XXVIII, r.clavis, ARCA_CLAVIS)
        != ZEPHYRUM);

    CREDO_GRADUS("incipere super rivum vivum");
    CREDO_FALSUM(arca_sigillare_incipere_fortuito(&r, &a, ARCA_MASSA,
        _titulus(c->piscina), caput_a));
    CREDO_FALSUM(arca_aperire_incipere(&r, &a, _titulus(c->piscina),
        caput_b, NIHIL));
    CREDO_FALSUM(arca_rivum_clave_parare(&r, alter.clavis, caput_b));

    CREDO_GRADUS("frusta differunt");
    memcpy(frustum_a, planum.datum, LXIV);
    memcpy(frustum_b, planum.datum, LXIV);
    CREDO_AEQUALIS_I32(arca_sigillare_frustum(&r, frustum_a, LXIV,
        VERUM), LXIV + ARCA_SIGNUM);
    CREDO_AEQUALIS_I32(arca_sigillare_frustum(&alter, frustum_b, LXIV,
        VERUM), LXIV + ARCA_SIGNUM);
    pares = ZEPHYRUM;
    per (k = ZEPHYRUM; k < LXIV + ARCA_SIGNUM; k++)
    {
        si (frustum_a[k] == frustum_b[k])
        {
            pares++;
        }
    }
    CREDO_VERUM(pares < XVI);

    CREDO_GRADUS("post ultimum: mortuus, clavis deleta");
    CREDO_FALSUM(r.vivus);
    per (k = ZEPHYRUM; k < ARCA_CLAVIS; k++)
    {
        CREDO_VERUM(r.clavis[k] == ZEPHYRUM);
    }
    memcpy(frustum_a, planum.datum, LXIV);
    CREDO_AEQUALIS_I32(arca_sigillare_frustum(&r, frustum_a, LXIV,
        VERUM), ZEPHYRUM);
    CREDO_AEQUALIS_S32(arca_aperire_frustum(&r, frustum_b,
        LXIV + ARCA_SIGNUM, VERUM), -I);
}

interior vacuum
_sectio_usus_malus (
    CredoContextus* c)
{
      Piscina* p = piscina_generare_dynamicum("arca_usus",
                    IV * ARCA_FRUSTUM);
    ArcaAnulus  a;
    ArcaAnulus  nullus;
     ArcaRivus  r;
            i8  fortuita[ARCA_FORTUITA_MENSURA];
            i8  caput[ARCA_CAPUT_MENSURA];
            i8  clavis[ARCA_CLAVIS];
            i8* capsa = (i8*)piscina_allocare(p,
                    (memoriae_index)(ARCA_FRUSTUM + C));
           i8* nimius = (i8*)piscina_allocare(p,
                    (memoriae_index)(ARCA_TITULUS_MAXIMUS + II));
        chorda titulus_longus;
           i32 k;

    (vacuum)c;
    _anulus_fixus(&a, I);
    _fortuita_fixa(fortuita, III);
    memset(capsa, 0x41, (size_t)(ARCA_FRUSTUM + C));

    CREDO_GRADUS("frustum non ultimum brevius");
    arca_rivum_delere(&r);
    CREDO_NECESSE(arca_sigillare_incipere(&r, &a, ARCA_MASSA,
        _titulus(p), fortuita, caput));
    CREDO_AEQUALIS_I32(arca_sigillare_frustum(&r, capsa, C, FALSUM),
        ZEPHYRUM);
    CREDO_FALSUM(r.vivus);
    CREDO_AEQUALIS_I32(arca_sigillare_frustum(&r, capsa, C, VERUM),
        ZEPHYRUM);

    CREDO_GRADUS("frustum maius");
    arca_rivum_delere(&r);
    CREDO_NECESSE(arca_sigillare_incipere(&r, &a, ARCA_MASSA,
        _titulus(p), fortuita, caput));
    CREDO_AEQUALIS_I32(arca_sigillare_frustum(&r, capsa,
        ARCA_FRUSTUM + I, VERUM), ZEPHYRUM);

    CREDO_GRADUS("genus malum");
    arca_rivum_delere(&r);
    CREDO_FALSUM(arca_sigillare_incipere(&r, &a, ARCA_ANULUS,
        _titulus(p), fortuita, caput));
    CREDO_FALSUM(arca_sigillare_incipere(&r, &a, (ArcaGenus)ZEPHYRUM,
        _titulus(p), fortuita, caput));
    CREDO_FALSUM(arca_sigillare_incipere(&r, &a, (ArcaGenus)V,
        _titulus(p), fortuita, caput));
    CREDO_FALSUM(r.vivus);

    CREDO_GRADUS("titulus vacuus et nimius");
    CREDO_FALSUM(arca_sigillare_incipere(&r, &a, ARCA_MASSA,
        chorda_ex_literis("", p), fortuita, caput));
    memset(nimius, 'x', ARCA_TITULUS_MAXIMUS + I);
    titulus_longus.datum    = nimius;
    titulus_longus.mensura  = ARCA_TITULUS_MAXIMUS + I;
    CREDO_FALSUM(arca_sigillare_incipere(&r, &a, ARCA_MASSA,
        titulus_longus, fortuita, caput));
    titulus_longus.mensura  = ARCA_TITULUS_MAXIMUS;
    CREDO_VERUM(arca_sigillare_incipere(&r, &a, ARCA_MASSA,
        titulus_longus, fortuita, caput));

    CREDO_GRADUS("anulus malus");
    arca_rivum_delere(&r);
    memset(&nullus, ZEPHYRUM, magnitudo(nullus));
    CREDO_FALSUM(arca_sigillare_incipere(&r, &nullus, ARCA_MASSA,
        _titulus(p), fortuita, caput));
    CREDO_AEQUALIS_I32((i32)arca_sigillare_totum(&nullus, ARCA_MASSA,
        _titulus(p), _exemplum(p, X), p).mensura, ZEPHYRUM);

    CREDO_GRADUS("aperire: frustum brevius signo");
    arca_rivum_delere(&r);
    CREDO_NECESSE(arca_sigillare_incipere(&r, &a, ARCA_MASSA,
        _titulus(p), fortuita, caput));
    arca_rivum_delere(&r);
    CREDO_NECESSE(arca_aperire_incipere(&r, &a, _titulus(p), caput,
        NIHIL));
    CREDO_AEQUALIS_S32(arca_aperire_frustum(&r, capsa,
        ARCA_SIGNUM - I, VERUM), -I);

    CREDO_GRADUS("rivus clave parata (genus 4)");
    memset(caput, ZEPHYRUM, magnitudo(caput));
    memcpy(caput, "ARCA", IV);
    caput[4] = I;
    caput[5] = IV;
    _ordo_magnus(caput + XII, (i32)1048576);
    per (k = ZEPHYRUM; k < ARCA_CLAVIS; k++)
    {
        clavis[k] = (i8)(0x70 + k);
    }
    arca_rivum_delere(&r);
    CREDO_NECESSE(arca_rivum_clave_parare(&r, clavis, caput));
    memset(capsa, 0x42, L);
    CREDO_AEQUALIS_I32(arca_sigillare_frustum(&r, capsa, L, VERUM),
        L + ARCA_SIGNUM);
    CREDO_VERUM(capsa[0] != 0x42 || capsa[1] != 0x42);
    arca_rivum_delere(&r);
    CREDO_NECESSE(arca_rivum_clave_parare(&r, clavis, caput));
    CREDO_AEQUALIS_S32(arca_aperire_frustum(&r, capsa, L + ARCA_SIGNUM,
        VERUM), (s32)L);
    CREDO_VERUM(capsa[0] == 0x42 && capsa[XLIX] == 0x42);
    /* clavis alia non aperit */
    memset(capsa, 0x42, L);
    arca_rivum_delere(&r);
    CREDO_NECESSE(arca_rivum_clave_parare(&r, clavis, caput));
    (vacuum)arca_sigillare_frustum(&r, capsa, L, VERUM);
    clavis[0] = (i8)(clavis[0] ^ I);
    arca_rivum_delere(&r);
    CREDO_NECESSE(arca_rivum_clave_parare(&r, clavis, caput));
    CREDO_AEQUALIS_S32(arca_aperire_frustum(&r, capsa, L + ARCA_SIGNUM,
        VERUM), -I);
    /* frustum breve NON ultimum, signo vero (manu factum): forma id
     * vetat, apertor recusat etsi signum congruit */
    clavis[0] = (i8)(clavis[0] ^ I);
    memset(capsa + CC, 0x43, L);
    _frustum_manu(clavis, caput, ZEPHYRUM, FALSUM, capsa + CC, L,
        capsa);
    arca_rivum_delere(&r);
    CREDO_NECESSE(arca_rivum_clave_parare(&r, clavis, caput));
    CREDO_AEQUALIS_S32(arca_aperire_frustum(&r, capsa, L + ARCA_SIGNUM,
        FALSUM), -I);
    CREDO_FALSUM(r.vivus);
    /* idem frustum sub clave et vectore veris aperitur si rivus id
     * ut frustum manu legit - probat signum verum fuisse */
    {
        i8 vector[XII];

        memset(capsa + CC, 0x43, L);
        _frustum_manu(clavis, caput, ZEPHYRUM, FALSUM, capsa + CC, L,
            capsa);
        memset(vector, ZEPHYRUM, magnitudo(vector));
        CREDO_VERUM(aead_aperire(clavis, vector, caput,
            ARCA_CAPUT_MENSURA, capsa, L, capsa + L));
        CREDO_VERUM(capsa[0] == 0x43);
    }
    /* caput malum */
    caput[4] = II;
    arca_rivum_delere(&r);
    CREDO_FALSUM(arca_rivum_clave_parare(&r, clavis, caput));
    piscina_destruere(p);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "iter", _sectio_iter, NIHIL, NIHIL, NIHIL, NIHIL },
    { "rivus", _sectio_rivus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "aureum", _sectio_aureum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "truncatio in limite", _sectio_truncatio, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "ordo", _sectio_ordo, NIHIL, NIHIL, NIHIL, NIHIL },
    { "mutatio", _sectio_mutatio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "titulus alius", _sectio_titulus_alius, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "magistra", _sectio_magistra, NIHIL, NIHIL, NIHIL, NIHIL },
    { "caput malum", _sectio_caput_malum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "claves numquam iteratae", _sectio_claves, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "usus malus", _sectio_usus_malus, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("arca_forma", SECTIONES);
}
