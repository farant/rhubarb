/* probatio_hortus.c - hortus lapidum: loci, ambulatio, petitio,
 * exercitium quod in eruditione manet */
#include "latina.h"
#include "credo.h"
#include "ductus.h"
#include "eruditio.h"
#include "hortus.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define PASSUS  (1.0f / 60.0f)

hic_manens Eruditio e;
hic_manens   Hortus h;

/* index lapidis runae */
interior i32
_index (
    i32 runa)
{
    i32 k;

    per (k = ZEPHYRUM; k < HORTUS_LAPIDUM && h.lapides[k].runa != runa;
        k++)
    {
    }
    redde k;
}

interior vacuum
_sectio_loci (
    CredoContextus* ctx)
{
    i32 k;
    i32 j;
    i32 mala = ZEPHYRUM;

    (vacuum)ctx;
    CREDO_GRADUS("lapis quisque ductus habet et locum suum");
    eruditio_incipere(&e);
    hortus_incipere(&h, &e);
    per (k = ZEPHYRUM; k < HORTUS_LAPIDUM; k++)
    {
        mala += ductus_invenire(h.lapides[k].runa) ? ZEPHYRUM : I;
        per (j = ZEPHYRUM; j < k; j++)
        {
            f32 dx = h.lapides[k].x - h.lapides[j].x;
            f32 dz = h.lapides[k].z - h.lapides[j].z;

            mala += dx * dx + dz * dz < 4.0f
                || h.lapides[k].signum == h.lapides[j].signum
                ? I : ZEPHYRUM;
        }
    }
    CREDO_AEQUALIS_I32(mala, ZEPHYRUM);
    CREDO_AEQUALIS_I32(h.notorum, ZEPHYRUM);
    CREDO_AEQUALIS_I32(h.proximus, HORTUS_NULLUS);
    CREDO_FALSUM(hortus_exercere(&h));

    CREDO_GRADUS("ka et KA in ordine secundo, utrimque semitae");
    (vacuum)eruditio_signum_discere(&e, LINGUA_IAPONICA,
        hortus_signum_runae(0x304Bu));
    (vacuum)eruditio_signum_discere(&e, LINGUA_IAPONICA,
        hortus_signum_runae(0x30ABu));
    hortus_incipere(&h, &e);
    CREDO_AEQUALIS_I32(h.notorum, II);
    CREDO_VERUM(h.lapides[_index(0x304Bu)].notus);
    CREDO_VERUM(h.lapides[_index(0x30ABu)].notus);
    CREDO_VERUM(h.lapides[_index(0x304Bu)].x < -2.0f);
    CREDO_VERUM(h.lapides[_index(0x30ABu)].x > 2.0f);
    CREDO_VERUM(h.lapides[_index(0x304Bu)].z
        < h.lapides[_index(0x3042u)].z);
}

/* tabula tota plena: ab initio ad lapidem quemque itur */
interior vacuum
_sectio_petitio (
    CredoContextus* ctx)
{
    i32 k;
    i32 non_perventi = ZEPHYRUM;

    (vacuum)ctx;
    CREDO_GRADUS("ictu muris ad lapidem quemque pervenitur");
    eruditio_incipere(&e);
    hortus_incipere(&h, &e);
    per (k = ZEPHYRUM; k < HORTUS_LAPIDUM; k++)
    {
        (vacuum)eruditio_signum_discere(&e, LINGUA_IAPONICA,
            h.lapides[k].signum);
    }
    hortus_incipere(&h, &e);
    CREDO_AEQUALIS_I32(h.notorum, HORTUS_LAPIDUM);
    /* alternis longe et prope, ne via semper brevis sit */
    per (k = ZEPHYRUM; k < HORTUS_LAPIDUM; k++)
    {
        i32 meta = k * 37u % HORTUS_LAPIDUM;
        i32 j;
        b32 pervenit = FALSUM;

        hortus_petere(&h, meta, 0.0f, 0.0f);
        per (j = ZEPHYRUM; j < 60u * 20u && !pervenit; j++)
        {
            pervenit = hortus_gradi(&h, 0.0f, 0.0f, PASSUS);
        }
        si (!pervenit || h.proximus != meta)
        {
            imprimere("  non pervenit: %u ad %.1f %.1f, stat %.1f"
                " %.1f\n", meta, (f64)h.lapides[meta].x,
                (f64)h.lapides[meta].z, (f64)h.x, (f64)h.z);
            non_perventi++;
        }
    }
    CREDO_AEQUALIS_I32(non_perventi, ZEPHYRUM);

    CREDO_GRADUS("baculus petitionem rumpit, lapides solidi sunt");
    hortus_incipere(&h, &e);
    hortus_petere(&h, ZEPHYRUM, 0.0f, 0.0f);
    (vacuum)hortus_gradi(&h, 1.0f, 0.0f, PASSUS);
    CREDO_FALSUM(h.petit);
    h.x = h.lapides[ZEPHYRUM].x;
    h.z = 3.0f;
    per (k = ZEPHYRUM; k < 240u; k++)
    {
        (vacuum)hortus_gradi(&h, 0.0f, -1.0f, PASSUS);
    }
    CREDO_VERUM(h.z > h.lapides[ZEPHYRUM].z + 0.5f);
    CREDO_AEQUALIS_I32(h.proximus, ZEPHYRUM);
}

interior vacuum
_sectio_exercitium (
    CredoContextus* ctx)
{
    i32 ka;
    i32 k;

    (vacuum)ctx;
    CREDO_GRADUS("iterum ductus: numerus manet, flos crescit");
    eruditio_incipere(&e);
    (vacuum)eruditio_signum_discere(&e, LINGUA_IAPONICA,
        hortus_signum_runae(0x304Bu));
    hortus_incipere(&h, &e);
    ka = _index(0x304Bu);
    CREDO_AEQUALIS_I32(h.lapides[ka].exercitia, ZEPHYRUM);
    h.x = h.lapides[ka].x;
    h.z = h.lapides[ka].z + 1.6f;
    (vacuum)hortus_gradi(&h, 0.0f, 0.0f, PASSUS);
    CREDO_VERUM(hortus_exercere(&h));
    CREDO_AEQUALIS_I32(h.exercitus, ka);
    (vacuum)hortus_gradi(&h, 1.0f, 0.0f, 0.5f);
    CREDO_VERUM(fabs((f64)(h.x - h.lapides[ka].x)) < 0.01);
    CREDO_VERUM(hortus_perficere(&h, &e));
    CREDO_AEQUALIS_I32(h.lapides[ka].exercitia, I);
    CREDO_AEQUALIS_I32(eruditio_signi_exercitia(&e, LINGUA_IAPONICA,
        hortus_signum_runae(0x304Bu)), I);
    hortus_desinere(&h);
    CREDO_FALSUM(hortus_perficere(&h, &e));
    hortus_incipere(&h, &e);
    CREDO_AEQUALIS_I32(h.lapides[ka].exercitia, I);

    CREDO_GRADUS("flores extra faciem et saxum");
    per (k = ZEPHYRUM; k < HORTUS_FLORUM; k++)
    {
        f32 x;
        f32 z;
        f32 s;
        i32 color;

        hortus_florem(&h.lapides[ka], k, &x, &z, &color, &s);
        CREDO_VERUM(color < V && s > 0.4f && s < 1.6f);
        CREDO_VERUM(x < -0.85f || x > 0.85f || z > 0.3f);
        CREDO_VERUM(x > -1.3f && x < 1.3f && z < 0.8f);
    }
}

interior vacuum
_sectio_radius (
    CredoContextus* ctx)
{
    (vacuum)ctx;
    CREDO_GRADUS("mus lapidem tangit, inter eos nihil");
    eruditio_incipere(&e);
    (vacuum)eruditio_signum_discere(&e, LINGUA_IAPONICA,
        hortus_signum_runae(0x3042u));
    hortus_incipere(&h, &e);
    CREDO_AEQUALIS_I32(hortus_lapidem_tangere(&h, h.lapides[0].x, 1.0f,
        10.0f, 0.0f, 0.0f, -1.0f), ZEPHYRUM);
    CREDO_AEQUALIS_I32(hortus_lapidem_tangere(&h, h.lapides[0].x + 1.4f,
        1.0f, 10.0f, 0.0f, 0.0f, -1.0f), HORTUS_NULLUS);
    CREDO_AEQUALIS_I32(hortus_lapidem_tangere(&h, h.lapides[1].x, 1.0f,
        10.0f, 0.0f, 0.0f, -1.0f), HORTUS_NULLUS);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "loci", _sectio_loci, NIHIL, NIHIL, NIHIL, NIHIL },
    { "petitio", _sectio_petitio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "exercitium", _sectio_exercitium, NIHIL, NIHIL, NIHIL, NIHIL },
    { "radius", _sectio_radius, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("hortus", SECTIONES);
}
