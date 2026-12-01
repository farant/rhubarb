/* probatio_moderamen.c - lectio et anulus moderaminum (moderamen.h)
 *
 * Numeris solis, sine platforma. lectio: bullae per bit. ordo:
 * notitiae ordine hauriuntur. status: sedes notitias sequitur, etiam
 * haustas. recusat. circuitus: caput anulum circumit. plenus: nova
 * axium sola novissimam sedis suae substituit; aliter vetustissima
 * axium sola cedit; bulla et conexio numquam cedunt. sedes: confusio
 * intra sedem suam solam. bullae: anulus bullis plenus. mixta: M
 * notitiae sine haustu, nulla bulla perit.
 */
#include "latina.h"
#include "piscina.h"
#include "moderamen.h"
#include "credo.h"
#include <string.h>

#define BIT(b) ((i32)I << (b))

nomen structura {
    ModeramenAnulus anulus;
                i32 custos[LXIV];
} AnulusCumCustode;

interior ModeramenNotitia
_notitia (
                      i32 sedes,
    ModeramenNotitiaGenus genus,
                      i32 bullae,
                      s32 axis,
                      s64 tempus)
{
    ModeramenNotitia n;

    memset(&n, ZEPHYRUM, magnitudo(n));
    n.tempus_ms          = tempus;
    n.sedes              = sedes;
    n.genus              = genus;
    n.lectio.bullae      = bullae;
    n.lectio.sinister_x  = (s16)axis;
    redde n;
}

interior b32
_addere (
          ModeramenAnulus* a,
                      i32  sedes,
    ModeramenNotitiaGenus  genus,
                      i32  bullae,
                      s32  axis,
                      s64  tempus)
{
    ModeramenNotitia n = _notitia(sedes, genus, bullae, axis, tempus);

    redde moderamen_anulus_addere(a, &n);
}

interior vacuum
_sectio_lectio (
    CredoContextus* c)
{
    ModeramenLectio l;

    (vacuum)c;
    memset(&l, ZEPHYRUM, magnitudo(l));
    CREDO_AEQUALIS_I32 ((i32)MODERAMEN_BULLAE_NOTAE, XVII);
    CREDO_AEQUALIS_I32 ((i32)MODERAMEN_BULLA_EXTRA, XVII);
    CREDO_AEQUALIS_I32 ((i32)MODERAMEN_BULLA_DOMUS, XVI);
    CREDO_AEQUALIS_I32 ((i32)MODERAMEN_BULLA_INFERA, ZEPHYRUM);
    CREDO_AEQUALIS_I32 ((i32)MODERAMEN_BULLA_CRUX_SURSUM, XII);
    CREDO_FALSUM (moderamen_lectio_bulla(&l, MODERAMEN_BULLA_INFERA));
    l.bullae = BIT(MODERAMEN_BULLA_INFERA);
    l.bullae |= BIT(XXXI);
    CREDO_VERUM (moderamen_lectio_bulla(&l, MODERAMEN_BULLA_INFERA));
    CREDO_FALSUM (moderamen_lectio_bulla(&l, MODERAMEN_BULLA_DEXTRA));
    CREDO_VERUM (moderamen_lectio_bulla(&l, XXXI));
    CREDO_FALSUM (moderamen_lectio_bulla(&l, XXXII));
    CREDO_FALSUM (moderamen_lectio_bulla(NIHIL, ZEPHYRUM));
}

interior vacuum
_sectio_ordo (
    CredoContextus* c)
{
    ModeramenAnulus* a = (ModeramenAnulus*)piscina_allocare(c->piscina,
        magnitudo(ModeramenAnulus));
    ModeramenNotitia n;

    memset(a, 0x5A, magnitudo(*a));
    moderamen_anulus_initiare(a);
    CREDO_AEQUALIS_I32 (moderamen_anulus_numerus(a), ZEPHYRUM);
    CREDO_FALSUM (moderamen_anulus_haurire(a, &n));
    CREDO_VERUM (_addere(a, ZEPHYRUM, MODERAMEN_NOTITIA_CONEXA,
        ZEPHYRUM, ZEPHYRUM, C));
    CREDO_VERUM (_addere(a, ZEPHYRUM, MODERAMEN_NOTITIA_MUTATA, I,
        ZEPHYRUM, CI));
    /* ictus brevis: pressio et liberatio ambae manent */
    CREDO_VERUM (_addere(a, ZEPHYRUM, MODERAMEN_NOTITIA_MUTATA,
        ZEPHYRUM, ZEPHYRUM, CII));
    CREDO_AEQUALIS_I32 (moderamen_anulus_numerus(a), III);
    CREDO_VERUM (moderamen_anulus_haurire(a, &n));
    CREDO_AEQUALIS_I32 ((i32)n.genus, (i32)MODERAMEN_NOTITIA_CONEXA);
    CREDO_VERUM (n.tempus_ms == C);
    CREDO_VERUM (moderamen_anulus_haurire(a, &n));
    CREDO_AEQUALIS_I32 (n.lectio.bullae, I);
    CREDO_VERUM (n.tempus_ms == CI);
    CREDO_VERUM (moderamen_anulus_haurire(a, &n));
    CREDO_AEQUALIS_I32 (n.lectio.bullae, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (n.sedes, ZEPHYRUM);
    CREDO_FALSUM (moderamen_anulus_haurire(a, &n));
    CREDO_AEQUALIS_I32 (moderamen_anulus_numerus(a), ZEPHYRUM);
    CREDO_AEQUALIS_I32 (a->confusae + a->remotae + a->amissae,
        ZEPHYRUM);
}

interior vacuum
_sectio_status (
    CredoContextus* c)
{
    /* custos post anulum: lectio sedis extra fines eum legeret */
    AnulusCumCustode* totus =
        (AnulusCumCustode*)piscina_allocare(c->piscina,
        magnitudo(AnulusCumCustode));
             ModeramenAnulus* a = &totus->anulus;
            ModeramenNotitia  n;
    constans ModeramenLectio* l;

    memset(totus, 0x5A, magnitudo(*totus));
    moderamen_anulus_initiare(a);
    {
        /* initiare etiam impletionem caudae structurae purgat:
         * omnia post sedem ultimam iterum signantur */
        character* post  =
            (character*)(a->status + MODERAMEN_SEDES_MAXIMAE);
        character* finis = (character*)totus + magnitudo(*totus);

        memset(post, 0x5A, (size_t)(finis - post));
    }
    CREDO_VERUM (moderamen_anulus_lectio(a, ZEPHYRUM) == NIHIL);
    CREDO_VERUM (moderamen_anulus_lectio(a, III) == NIHIL);
    CREDO_VERUM (_addere(a, II, MODERAMEN_NOTITIA_CONEXA, ZEPHYRUM,
        ZEPHYRUM, I));
    l = moderamen_anulus_lectio(a, II);
    CREDO_VERUM (l != NIHIL);
    CREDO_VERUM (moderamen_anulus_lectio(a, I) == NIHIL);
    CREDO_VERUM (_addere(a, II, MODERAMEN_NOTITIA_MUTATA, V, -1234,
        II));
    l = moderamen_anulus_lectio(a, II);
    CREDO_VERUM (l != NIHIL);
    si (l != NIHIL)
    {
        CREDO_AEQUALIS_I32 (l->bullae, V);
        CREDO_AEQUALIS_S32 ((s32)l->sinister_x, -1234);
    }
    /* haustus statum non mutat */
    dum (moderamen_anulus_haurire(a, &n))
    {
    }
    l = moderamen_anulus_lectio(a, II);
    CREDO_VERUM (l != NIHIL && l->bullae == V);
    CREDO_VERUM (_addere(a, II, MODERAMEN_NOTITIA_SEIUNCTA, V, 77,
        III));
    CREDO_VERUM (moderamen_anulus_lectio(a, II) == NIHIL);
    /* notitia seiunctionis lectionem nullam fert; conexio nova a
     * lectione sua incipit */
    CREDO_VERUM (moderamen_anulus_haurire(a, &n));
    CREDO_AEQUALIS_I32 (n.lectio.bullae, ZEPHYRUM);
    CREDO_AEQUALIS_S32 ((s32)n.lectio.sinister_x, ZEPHYRUM);
    CREDO_VERUM (_addere(a, II, MODERAMEN_NOTITIA_CONEXA, ZEPHYRUM,
        ZEPHYRUM, IV));
    l = moderamen_anulus_lectio(a, II);
    CREDO_VERUM (l != NIHIL && l->bullae == ZEPHYRUM);
    CREDO_VERUM (moderamen_anulus_lectio(a, MODERAMEN_SEDES_MAXIMAE)
        == NIHIL);
    CREDO_VERUM (moderamen_anulus_lectio(NIHIL, ZEPHYRUM) == NIHIL);
}

interior vacuum
_sectio_recusat (
    CredoContextus* c)
{
    ModeramenAnulus* a = (ModeramenAnulus*)piscina_allocare(c->piscina,
        magnitudo(ModeramenAnulus));
    ModeramenNotitia n = _notitia(ZEPHYRUM, MODERAMEN_NOTITIA_CONEXA,
        ZEPHYRUM, ZEPHYRUM, I);

    moderamen_anulus_initiare(a);
    CREDO_FALSUM (moderamen_anulus_addere(NIHIL, &n));
    CREDO_FALSUM (moderamen_anulus_addere(a, NIHIL));
    CREDO_FALSUM (_addere(a, MODERAMEN_SEDES_MAXIMAE,
        MODERAMEN_NOTITIA_CONEXA, ZEPHYRUM, ZEPHYRUM, I));
    CREDO_FALSUM (_addere(a, ZEPHYRUM, (ModeramenNotitiaGenus)ZEPHYRUM,
        ZEPHYRUM, ZEPHYRUM, I));
    CREDO_FALSUM (_addere(a, ZEPHYRUM, (ModeramenNotitiaGenus)IV,
        ZEPHYRUM, ZEPHYRUM, I));
    CREDO_AEQUALIS_I32 (moderamen_anulus_numerus(a), ZEPHYRUM);
    CREDO_VERUM (moderamen_anulus_lectio(a, ZEPHYRUM) == NIHIL);
    CREDO_AEQUALIS_I32 (a->confusae + a->remotae + a->amissae,
        ZEPHYRUM);
    CREDO_FALSUM (moderamen_anulus_haurire(NIHIL, &n));
    CREDO_FALSUM (moderamen_anulus_haurire(a, NIHIL));
    CREDO_AEQUALIS_I32 (moderamen_anulus_numerus(NIHIL), ZEPHYRUM);
    moderamen_anulus_initiare(NIHIL);
}

/* caput anulum pluries circumit; ordo manet */
interior vacuum
_sectio_circuitus (
    CredoContextus* c)
{
    ModeramenAnulus* a = (ModeramenAnulus*)piscina_allocare(c->piscina,
        magnitudo(ModeramenAnulus));
    ModeramenNotitia n;
                 s32 proxima  = ZEPHYRUM;
                 s32 addita   = ZEPHYRUM;
                 i32 k;
                 i32 j;

    moderamen_anulus_initiare(a);
    per (k = ZEPHYRUM; k < XL; k++)
    {
        per (j = ZEPHYRUM; j < XXIX; j++)
        {
            CREDO_VERUM (_addere(a, I, MODERAMEN_NOTITIA_MUTATA,
                ZEPHYRUM, addita, (s64)addita));
            addita++;
        }
        per (j = ZEPHYRUM; j < XXVIII; j++)
        {
            CREDO_VERUM (moderamen_anulus_haurire(a, &n));
            CREDO_AEQUALIS_S32 ((s32)n.lectio.sinister_x, proxima);
            proxima++;
        }
    }
    CREDO_AEQUALIS_I32 (moderamen_anulus_numerus(a), XL);
    dum (moderamen_anulus_haurire(a, &n))
    {
        CREDO_AEQUALIS_S32 ((s32)n.lectio.sinister_x, proxima);
        proxima++;
    }
    CREDO_AEQUALIS_S32 (proxima, addita);
    CREDO_AEQUALIS_I32 (a->confusae + a->remotae + a->amissae,
        ZEPHYRUM);
}

/* anulus: conexa, pressio, CCLIV axium solae (valores I .. CCLIV) */
interior ModeramenAnulus*
_anulus_plenus (
    CredoContextus* c)
{
    ModeramenAnulus* a = (ModeramenAnulus*)piscina_allocare(c->piscina,
        magnitudo(ModeramenAnulus));
    s32 k;

    moderamen_anulus_initiare(a);
    /* caput non in initio: additio et haustus primum */
    per (k = ZEPHYRUM; k < C; k++)
    {
        ModeramenNotitia n;

        CREDO_VERUM (_addere(a, III, MODERAMEN_NOTITIA_MUTATA,
            ZEPHYRUM, ZEPHYRUM, ZEPHYRUM));
        CREDO_VERUM (moderamen_anulus_haurire(a, &n));
    }
    CREDO_VERUM (_addere(a, ZEPHYRUM, MODERAMEN_NOTITIA_CONEXA,
        ZEPHYRUM, ZEPHYRUM, ZEPHYRUM));
    CREDO_VERUM (_addere(a, ZEPHYRUM, MODERAMEN_NOTITIA_MUTATA, I,
        ZEPHYRUM, ZEPHYRUM));
    per (k = I; k <= CCLIV; k++)
    {
        CREDO_VERUM (_addere(a, ZEPHYRUM, MODERAMEN_NOTITIA_MUTATA, I,
            k, (s64)k));
    }
    CREDO_AEQUALIS_I32 (moderamen_anulus_numerus(a),
        MODERAMEN_ANULI_CAPACITAS);
    CREDO_AEQUALIS_I32 (a->confusae + a->remotae + a->amissae,
        ZEPHYRUM);
    redde a;
}

interior vacuum
_sectio_plenus (
    CredoContextus* c)
{
     ModeramenAnulus* a = _anulus_plenus(c);
    ModeramenNotitia  n;
                 s32  k;

    /* axium sola nova novissimam substituit: numerus manet */
    CREDO_VERUM (_addere(a, ZEPHYRUM, MODERAMEN_NOTITIA_MUTATA, I, M,
        M));
    CREDO_AEQUALIS_I32 (moderamen_anulus_numerus(a), CCLVI);
    CREDO_AEQUALIS_I32 (a->confusae, I);
    CREDO_AEQUALIS_I32 (a->remotae, ZEPHYRUM);
    /* bulla nova: vetustissima axium sola (valor I) cedit */
    CREDO_VERUM (_addere(a, ZEPHYRUM, MODERAMEN_NOTITIA_MUTATA, III,
        M, MI));
    CREDO_AEQUALIS_I32 (moderamen_anulus_numerus(a), CCLVI);
    CREDO_AEQUALIS_I32 (a->confusae, I);
    CREDO_AEQUALIS_I32 (a->remotae, I);
    /* axium sola post bullam: novissima sedis NON axium sola est,
     * ergo non substituit - vetustissima (valor II) cedit */
    CREDO_VERUM (_addere(a, ZEPHYRUM, MODERAMEN_NOTITIA_MUTATA, III,
        MM, MII));
    CREDO_AEQUALIS_I32 (a->confusae, I);
    CREDO_AEQUALIS_I32 (a->remotae, II);
    /* seiunctio quoque locum invenit (valor III cedit) */
    CREDO_VERUM (_addere(a, ZEPHYRUM, MODERAMEN_NOTITIA_SEIUNCTA,
        ZEPHYRUM, ZEPHYRUM, MIII));
    CREDO_AEQUALIS_I32 (a->remotae, III);
    CREDO_AEQUALIS_I32 (a->amissae, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (moderamen_anulus_numerus(a), CCLVI);

    CREDO_VERUM (moderamen_anulus_haurire(a, &n));
    CREDO_AEQUALIS_I32 ((i32)n.genus, (i32)MODERAMEN_NOTITIA_CONEXA);
    CREDO_VERUM (moderamen_anulus_haurire(a, &n));
    CREDO_AEQUALIS_I32 (n.lectio.bullae, I);
    CREDO_AEQUALIS_S32 ((s32)n.lectio.sinister_x, ZEPHYRUM);
    per (k = IV; k <= CCLIII; k++)
    {
        CREDO_VERUM (moderamen_anulus_haurire(a, &n));
        CREDO_AEQUALIS_S32 ((s32)n.lectio.sinister_x, k);
        CREDO_VERUM (n.tempus_ms == (s64)k);
    }
    /* substituta: valor et tempus novae, loco veteris */
    CREDO_VERUM (moderamen_anulus_haurire(a, &n));
    CREDO_AEQUALIS_S32 ((s32)n.lectio.sinister_x, M);
    CREDO_VERUM (n.tempus_ms == M);
    CREDO_AEQUALIS_I32 (n.lectio.bullae, I);
    CREDO_VERUM (moderamen_anulus_haurire(a, &n));
    CREDO_AEQUALIS_I32 (n.lectio.bullae, III);
    CREDO_VERUM (n.tempus_ms == MI);
    CREDO_VERUM (moderamen_anulus_haurire(a, &n));
    CREDO_AEQUALIS_S32 ((s32)n.lectio.sinister_x, MM);
    CREDO_VERUM (moderamen_anulus_haurire(a, &n));
    CREDO_AEQUALIS_I32 ((i32)n.genus, (i32)MODERAMEN_NOTITIA_SEIUNCTA);
    CREDO_FALSUM (moderamen_anulus_haurire(a, &n));
}

/* confusio sedem suam solam tangit */
interior vacuum
_sectio_sedes (
    CredoContextus* c)
{
    ModeramenAnulus* a = (ModeramenAnulus*)piscina_allocare(c->piscina,
        magnitudo(ModeramenAnulus));
    ModeramenNotitia n;
                 s32 k;

    moderamen_anulus_initiare(a);
    CREDO_VERUM (_addere(a, ZEPHYRUM, MODERAMEN_NOTITIA_CONEXA,
        ZEPHYRUM, ZEPHYRUM, ZEPHYRUM));
    CREDO_VERUM (_addere(a, I, MODERAMEN_NOTITIA_CONEXA, ZEPHYRUM,
        ZEPHYRUM, ZEPHYRUM));
    /* sedes 0: axium sola (valor X) in medio; deinde sedes I solae */
    CREDO_VERUM (_addere(a, ZEPHYRUM, MODERAMEN_NOTITIA_MUTATA,
        ZEPHYRUM, X, X));
    per (k = I; k <= CCLIII; k++)
    {
        CREDO_VERUM (_addere(a, I, MODERAMEN_NOTITIA_MUTATA, ZEPHYRUM,
            k, (s64)k));
    }
    CREDO_AEQUALIS_I32 (moderamen_anulus_numerus(a), CCLVI);
    /* nova sedis 0 notitiam sedis 0 substituit, non novissimam anuli */
    CREDO_VERUM (_addere(a, ZEPHYRUM, MODERAMEN_NOTITIA_MUTATA,
        ZEPHYRUM, XX, MM));
    CREDO_AEQUALIS_I32 (a->confusae, I);
    CREDO_AEQUALIS_I32 (a->remotae, ZEPHYRUM);
    CREDO_VERUM (moderamen_anulus_haurire(a, &n));
    CREDO_VERUM (moderamen_anulus_haurire(a, &n));
    CREDO_VERUM (moderamen_anulus_haurire(a, &n));
    CREDO_AEQUALIS_I32 (n.sedes, ZEPHYRUM);
    CREDO_AEQUALIS_S32 ((s32)n.lectio.sinister_x, XX);
    CREDO_VERUM (n.tempus_ms == MM);
    per (k = I; k <= CCLIII; k++)
    {
        CREDO_VERUM (moderamen_anulus_haurire(a, &n));
        CREDO_AEQUALIS_I32 (n.sedes, I);
        CREDO_AEQUALIS_S32 ((s32)n.lectio.sinister_x, k);
    }
    CREDO_FALSUM (moderamen_anulus_haurire(a, &n));
}

/* anulus bullis plenus: nihil cedere potest */
interior vacuum
_sectio_bullae (
    CredoContextus* c)
{
    ModeramenAnulus* a = (ModeramenAnulus*)piscina_allocare(c->piscina,
        magnitudo(ModeramenAnulus));
            ModeramenNotitia  n;
    constans ModeramenLectio* l;
                         s32  k;

    moderamen_anulus_initiare(a);
    CREDO_VERUM (_addere(a, ZEPHYRUM, MODERAMEN_NOTITIA_CONEXA,
        ZEPHYRUM, ZEPHYRUM, ZEPHYRUM));
    per (k = I; k <= CCLV; k++)
    {
        CREDO_VERUM (_addere(a, ZEPHYRUM, MODERAMEN_NOTITIA_MUTATA,
            (i32)(k & I), ZEPHYRUM, (s64)k));
    }
    CREDO_AEQUALIS_I32 (moderamen_anulus_numerus(a), CCLVI);
    /* axium sola nova omittitur; status tamen sequitur */
    CREDO_FALSUM (_addere(a, ZEPHYRUM, MODERAMEN_NOTITIA_MUTATA, I,
        DCC, M));
    CREDO_AEQUALIS_I32 (a->remotae, I);
    CREDO_AEQUALIS_I32 (a->amissae, ZEPHYRUM);
    l = moderamen_anulus_lectio(a, ZEPHYRUM);
    CREDO_VERUM (l != NIHIL && l->sinister_x == DCC);
    /* bulla nova perit, numerata; status sequitur */
    CREDO_FALSUM (_addere(a, ZEPHYRUM, MODERAMEN_NOTITIA_MUTATA,
        ZEPHYRUM, DCC, MI));
    CREDO_AEQUALIS_I32 (a->amissae, I);
    CREDO_AEQUALIS_I32 (a->remotae, I);
    CREDO_AEQUALIS_I32 (a->confusae, ZEPHYRUM);
    l = moderamen_anulus_lectio(a, ZEPHYRUM);
    CREDO_VERUM (l != NIHIL && l->bullae == ZEPHYRUM);
    CREDO_AEQUALIS_I32 (moderamen_anulus_numerus(a), CCLVI);
    CREDO_VERUM (moderamen_anulus_haurire(a, &n));
    per (k = I; k <= CCLV; k++)
    {
        CREDO_VERUM (moderamen_anulus_haurire(a, &n));
        CREDO_VERUM (n.tempus_ms == (s64)k);
    }
    CREDO_FALSUM (moderamen_anulus_haurire(a, &n));
}

/* M notitiae mixtae in duabus sedibus sine haustu: omnis bulla,
 * conexio et seiunctio ordine suo manet */
interior vacuum
_sectio_mixta (
    CredoContextus* c)
{
    ModeramenAnulus* a = (ModeramenAnulus*)piscina_allocare(c->piscina,
        magnitudo(ModeramenAnulus));
    ModeramenNotitia n;
                 i32 bullae[II];
                 i32 semen   = 12345;
                 s32 graves  = ZEPHYRUM;  /* additae graves */
                 s32 visae   = ZEPHYRUM;
                 s32 k;

    moderamen_anulus_initiare(a);
    bullae[ZEPHYRUM]  = ZEPHYRUM;
    bullae[I]         = ZEPHYRUM;
    CREDO_VERUM (_addere(a, ZEPHYRUM, MODERAMEN_NOTITIA_CONEXA,
        ZEPHYRUM, ZEPHYRUM, ZEPHYRUM));
    CREDO_VERUM (_addere(a, I, MODERAMEN_NOTITIA_CONEXA, ZEPHYRUM,
        ZEPHYRUM, ZEPHYRUM));
    per (k = I; k <= M; k++)
    {
        i32 sedes;

        semen = semen * 1103515245u + 12345u;
        sedes = (semen >> XVI) & I;
        si (((semen >> XX) % X) == ZEPHYRUM && graves < C)
        {
            /* mutatio bullae: tempus = M + numerus ordinis */
            bullae[sedes] ^= BIT((semen >> XXIV) & VII);
            CREDO_VERUM (_addere(a, sedes, MODERAMEN_NOTITIA_MUTATA,
                bullae[sedes], k, (s64)(M + graves)));
            graves++;
        } alioquin
        {
            (vacuum)_addere(a, sedes, MODERAMEN_NOTITIA_MUTATA,
                bullae[sedes], k, (s64)ZEPHYRUM);
        }
    }
    CREDO_MAIOR_S32 (graves, L);
    CREDO_AEQUALIS_I32 (moderamen_anulus_numerus(a), CCLVI);
    CREDO_AEQUALIS_I32 (a->amissae, ZEPHYRUM);
    CREDO_MAIOR_I32 (a->confusae, ZEPHYRUM);
    CREDO_MAIOR_I32 (a->remotae, ZEPHYRUM);
    CREDO_VERUM (moderamen_anulus_haurire(a, &n));
    CREDO_AEQUALIS_I32 ((i32)n.genus, (i32)MODERAMEN_NOTITIA_CONEXA);
    CREDO_VERUM (moderamen_anulus_haurire(a, &n));
    CREDO_AEQUALIS_I32 ((i32)n.genus, (i32)MODERAMEN_NOTITIA_CONEXA);
    dum (moderamen_anulus_haurire(a, &n))
    {
        si (n.tempus_ms >= M)
        {
            CREDO_VERUM (n.tempus_ms == (s64)(M + visae));
            visae++;
        }
    }
    CREDO_AEQUALIS_S32 (visae, graves);
    CREDO_VERUM (moderamen_anulus_lectio(a, ZEPHYRUM)->bullae
        == bullae[ZEPHYRUM]);
    CREDO_VERUM (moderamen_anulus_lectio(a, I)->bullae == bullae[I]);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "lectio", _sectio_lectio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "ordo", _sectio_ordo, NIHIL, NIHIL, NIHIL, NIHIL },
    { "status", _sectio_status, NIHIL, NIHIL, NIHIL, NIHIL },
    { "recusat", _sectio_recusat, NIHIL, NIHIL, NIHIL, NIHIL },
    { "circuitus", _sectio_circuitus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "plenus", _sectio_plenus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "sedes", _sectio_sedes, NIHIL, NIHIL, NIHIL, NIHIL },
    { "bullae", _sectio_bullae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "mixta", _sectio_mixta, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("moderamen", SECTIONES);
}
