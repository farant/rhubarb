/* umbrator_metal.h - emissor Metal linguae umbratorum
 *
 * Unitatem IUDICATAM ET SANAM (umbrator_iudicare) in textum linguae
 * umbratorum Metal vertit. Textus ordine: '#include <metal_stdlib>',
 * structurae truncorum, structurae, functiones omnes.
 *
 * FORMA:
 *   truncus T : sedes  ->  struct T { ... };  introitus eum accipit
 *                          'constant T& sedes [[buffer(N)]]', N =
 *                          numerus sedis ('quadrum.lux' ut scriptum
 *                          manet). SUBSTRATUM ergo data verticum in
 *                          sede IV aut supra ligare debet.
 *   textura2 t : N     ->  'texture2d<float> t [[texture(N)]]'
 *   captor c : N       ->  'sampler c [[sampler(N)]]'
 *   RES GLOBALES NON SUNT: introitus eas quas adhibet (per vocationes
 *   clausas) parametra accipit, functio adiutrix item, et omnis
 *   vocatio eas deorsum tradit ordine fixo (trunci, texturae,
 *   captores) nominibus iisdem.
 *   structura          ->  membrum 'positio' [[position]]
 *   vertex             ->  'vertex'; attributa in 'struct
 *                          umbrator_ingressus_F' ([[attribute(n)]]
 *                          ordine, sine indice verticis), parametrum
 *                          'umbrator_in [[stage_in]]'; index_verticis
 *                          'uint umbrator_K [[vertex_id]]'; corpus
 *                          incipit 'T p = umbrator_in.p;' et 'int K =
 *                          (int)umbrator_K;'
 *   pixelum            ->  'fragment'; parametrum [[stage_in]]
 *   functio adiutrix   ->  'static'
 *   m4 * f4            ->  a * b
 *   excide             ->  { discard_fragment(); return T(0); }
 *                          (functio finitur, ut 'discard' HLSL)
 *
 * LINEAE: ut in umbrator_hlsl.h ('#line N "via"').
 *
 * NON PROBATUM IN MACHINA: textus compilatur (compilator systematis
 * in Mac), nihil eo pictum est donec substratum Metal adsit.
 */

#ifndef UMBRATOR_METAL_H
#define UMBRATOR_METAL_H

#include "latina.h"
#include "chorda.h"
#include "piscina.h"
#include "umbrator_iudex.h"

/* mensura 0 = recusatum: iudicium NIHIL aut non sanum, aut memoria
 * deficit. Textus octeto nullo NON terminatur. */
chorda
umbrator_metal_scribere (
                      Piscina* piscina,
    constans UmbratorIudicium* iudicium);

#endif /* UMBRATOR_METAL_H */
