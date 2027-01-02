/* pictrix_macos.m - pictrix super Metal (vide include/pictrix.h;
 * sorores: pictrix_windows.c, pictrix_posix.c; consilium:
 * project-specs/pictura-gpu-spec.md, gradus VII)
 *
 * IDEM CORPUS iOS servit (varians ios): ibi tabula II dimensionum formam
 * suam servat, in macOS fenestram implet.
 *
 * META FENESTRAE textura NOSTRA est (BGRA8), non quadrum strati:
 * quadrum pingitur et relegitur sine schirmo; praesentare eam in
 * quadrum strati (CAMetalLayer) copiat. Sic probationes sub ssh
 * currunt etiam si schirmus quadrum non dat.
 *
 * MANDATA: Direct3D statim pingit, Metal in tabulam mandatorum
 * scribit quae postea currit. Ergo:
 *   - scriptor (transitus picturae) aperitur cum meta ponitur aut
 *     prima pictio venit, clauditur cum meta mutatur; purgatio est
 *     actio aperiendi;
 *   - copia mutabilis renovata copiam NOVAM accipit (vetus pictiones
 *     priores quadri adhuc servit);
 *   - relegere tabulam mandatorum mittit et novam incipit.
 *
 * SEDES: trunci parametrorum buffer 0..III utriusque gradus, data
 * verticum buffer IV, data instantiarum buffer V
 * (umbrator/fontes/umbrator_metal.h).
 *
 * APPARATUS: status Metal formam metae in se tenet; ergo quisque
 * apparatus statum per formam metae habet, primo usu creatum.
 *
 * TABULA totam metam implet (ut fenestra_praesentare_pixela in Mac,
 * quae imaginem in visum extendit), captor punctualis.
 *
 * VIGIL: Metal stratum vigilis legibile non habet: pictrix_vigilat
 * FALSUM, monita nulla. 'mollis' nihil facit (machina vera).
 *
 * Sine ARC (ut fenestra): quod 'new', 'alloc' aut 'retain' dedit
 * hic dimittitur.
 */

/* capita systematis ANTE latina.h: macra eius ('character', numeri
 * Romani) capita Apple alioquin corrumpunt */
#include "postulata_macos.h"   /* PRIMUM: ante capita Apple */
#include <TargetConditionals.h>
#if TARGET_OS_IPHONE
#import <UIKit/UIKit.h>
#else
#import <Cocoa/Cocoa.h>
#endif
#import <Metal/Metal.h>
#import <QuartzCore/CAMetalLayer.h>
#include <string.h>

#include "pictrix.h"
#include "pictrix_notae.h"
#include "fenestra_tempus.h"
#include "ansae.h"
#if TARGET_OS_IPHONE
#include "fenestra_ios.h"
#endif

#define COPIAE_MAXIMAE    16384
#define TEXTURAE_MAXIMAE  8192
#define APPARATUS_MAXIMI  CXXVIII
#define ERROR_MAXIMUS     DXII
#define SOLVENDAE_MAXIMAE 32768   /* res quae praesentationem
                                   * expectant */
#define EXEMPLARIA        VIII    /* copiae exemplorum temporis: una
                                   * per quadrum nondum perfectum */
#define EXEMPLA_MAXIMA    CCLVI   /* exempla quadri: duo per
                                   * scriptorem */
#define NULLA_MENSURA     65536   /* copia zephyrorum pro trunco non
                                   * dato */
#define SEDES_VERTICUM    IV
#define SEDES_INSTANTIAE  V

/* formae coloris metae: index status apparatus */
#define COLOR_NULLUS      ZEPHYRUM
#define COLOR_FENESTRAE   I       /* BGRA8 */
#define COLOR_RGBA8       II
#define COLOR_RGBA16F     III
#define COLORES           IV

nomen structura {
    id<MTLBuffer> res;
             i32  genus;
             i32  mensura;
             b32  mutabilis;
} Copia;

nomen structura {
    id<MTLTexture> res;
              i32  latitudo;   /* metae tantum */
              i32  altitudo;
              i32  color;      /* COLOR_*; metae coloris tantum */
              b32  profundum;  /* meta profunditatis */
              i32  octeti;     /* pictrix_memoria */
} Textura;

nomen structura {
               id<MTLFunction>  vertices;
               id<MTLFunction>  pixela;
           MTLVertexDescriptor* forma;      /* nil: sine verticibus */
    id<MTLRenderPipelineState>  status[COLORES][II];
                           i32  gressus;
                           i32  gressus_instantiae;
                           i32  mixtio;
                           i32  profunditas;
                           i32  facies;
                           b32  sine_colore;
                           b32  sola_profunditas;
} Apparatus;

/* exempla temporis unius quadri (vide Horologia machinae) */
nomen structura {
    id<MTLCounterSampleBuffer> res;
          id<MTLCommandBuffer> mandata;    /* ultima quadri; nil:
                                            * liberum */
                           s32 prima[PICTRIX_HOROLOGIA];  /* -1:
                                            * locus non mensus */
                           s32 ultima[PICTRIX_HOROLOGIA];
                           i64 submissiones[PICTRIX_HOROLOGIA];
                           i32 notatum;     /* quadrum commentarii */
} Exemplar;

structura Pictrix {
                        Piscina* piscina;
#if TARGET_OS_IPHONE
                         UIView* visus;      /* stratum eius CAMetalLayer */
                            i32  quadra_liminis;  /* data, ad II */
#else
                       NSWindow* fenestra;
                         NSView* visus;
#endif
                   CAMetalLayer* stratum;
                  id<MTLDevice>  machina;
            id<MTLCommandQueue>  agmen;
           id<MTLCommandBuffer>  mandata;    /* quadri currentis */
    id<MTLRenderCommandEncoder>  scriptor;   /* apertus aut nil */
                 id<MTLTexture>  meta;       /* meta fenestrae */
                 id<MTLTexture>  profundum;
            id<MTLSamplerState>  captores[PICTRIX_CAPTORES];
       id<MTLDepthStencilState>  profunditates[PICTRIX_PROFUNDITATES];
     id<MTLRenderPipelineState>  status_tabulae[II];
                 id<MTLTexture>  alba;       /* pro loco vacuo */
                  id<MTLBuffer>  nulla;      /* pro trunco non dato */
                 id<MTLTexture>  textura;    /* tabula */
                            i32  textura_latitudo;
                            i32  textura_altitudo;
                            b32  textura_usa;   /* hoc quadro picta */
                          Ansae  ansae_copiarum;
                          Ansae  ansae_texturarum;
                          Ansae  ansae_apparatuum;
                          Copia* copiae;
                        Textura* texturae;
                      Apparatus* apparatus;
                       Exemplar  exemplaria[EXEMPLARIA];
                            s32  exemplar;     /* huius quadri; -1 */
                            i32  exempla;      /* hoc quadro sumpta */
                            s32  horologii_prima;
                            b32  scriptor_usus; /* pinxit iam */
               MTLTimestamp  tempus_processoris;  /* initio notata */
               MTLTimestamp  tempus_machinae;
                            f64  horologii_ms[PICTRIX_HOROLOGIA];
                            b32  horologium_clausum[PICTRIX_HOROLOGIA];
                            s32  horologium_apertum;   /* -1 nullum */
                            i64  horologii_submissio;  /* pulsus */
                   PictrixNotae  notae;
                            b32  in_quadro;
                            i32  visus_x;      /* pictrix_visum_ponere */
                            i32  visus_y;
                            i32  visus_latitudo;   /* 0: meta tota */
                            i32  visus_altitudo;
                            i32  errores;
                            i32  umbratores_versi;
                      character  error[ERROR_MAXIMUS];
                            i32  latitudo;     /* metae, pixela vera */
                            i32  altitudo;
                            b32  sine_mora;
      /* META FIXA (PictrixOptiones): supra 0 meta hanc magnitudinem
       * tenet, stratum non creatur et nihil praesentatur */
                            i32  fixa_latitudo;
                            i32  fixa_altitudo;
      /* meta CURRENS (pictrix_metam_ponere); fenestra post
       * quadrum_incipere */
                 id<MTLTexture>  color_currens;      /* aut nil */
                 id<MTLTexture>  profundum_currens;  /* aut nil */
                            i32  currens_forma;      /* COLOR_* */
                            i32  currens_latitudo;
                            i32  currens_altitudo;
                            i32  currens_color;       /* ansa aut 0 */
                            i32  currens_profunditas; /* ansa aut 0 */
                            b32  meta_valet;
      /* purgatio quam scriptor proximus apertus faciet */
                            b32  purgare_colorem;
                            f32  purgatio[IV];
                            b32  purgare_profundum;
                             id* solvendae;
                            i32  solvendarum;
                            i32  amissio;          /* PictrixAmissio;
                                                    * hic ficta sola */
                            i32  amissio_ficta;    /* restant tot
                                                    * praesentationes */
                            i32  amissio_post;
                            i32  amissiones_fictae;    /* restant */
                         b32  refecta;     /* semel saltem restituta */
};

hic_manens constans character UMBRATORES[] =
    "#include <metal_stdlib>\n"
    "using namespace metal;\n"
    "struct Exitus {\n"
    "    float4 locus [[position]];\n"
    "    float2 uv;\n"
    "};\n"
    "vertex Exitus vertices(uint k [[vertex_id]]) {\n"
    "    Exitus e;\n"
    "    float2 p = float2(float((k << 1) & 2), float(k & 2));\n"
    "    e.uv    = p;\n"
    "    e.locus = float4(p.x * 2.0 - 1.0, 1.0 - p.y * 2.0,\n"
    "        0.0, 1.0);\n"
    "    return e;\n"
    "}\n"
    "fragment float4 pixela(Exitus e [[stage_in]],\n"
    "    texture2d<float> tabula [[texture(0)]],\n"
    "    sampler captor [[sampler(0)]]) {\n"
    "    return tabula.sample(captor, e.uv);\n"
    "}\n";


/* ==================================================
 * Adiutoria
 * ================================================== */

/* rem machinae dimittere: intra quadrum dilata (regula II) */
interior vacuum
_dimittere (
    Pictrix* p,
         id  res)
{
    si (!res)
    {
        redde;
    }
    si (p->in_quadro && p->solvendae
        && p->solvendarum < SOLVENDAE_MAXIMAE)
    {
        p->solvendae[p->solvendarum++] = res;
        redde;
    }
    [res release];
}

interior vacuum
_solvendas_solvere (
    Pictrix* p)
{
    i32 k;

    per (k = ZEPHYRUM; p->solvendae && k < p->solvendarum; k++)
    {
        [p->solvendae[k] release];
    }
    p->solvendarum = ZEPHYRUM;
}

interior vacuum
_errorem (
               Pictrix* p,
    constans character* nuntius,
    constans character* additum)
{
    i32 longitudo = (i32)strlen(nuntius);
    i32 reliquum;

    p->errores++;
    si (longitudo > ERROR_MAXIMUS - I)
    {
        longitudo = ERROR_MAXIMUS - I;
    }
    memcpy(p->error, nuntius, longitudo);
    p->error[longitudo] = '\0';
    si (!additum || longitudo + III >= ERROR_MAXIMUS)
    {
        redde;
    }
    memcpy(p->error + longitudo, ": ", II);
    longitudo += II;
    reliquum   = (i32)strlen(additum);
    si (reliquum > ERROR_MAXIMUS - I - longitudo)
    {
        reliquum = ERROR_MAXIMUS - I - longitudo;
    }
    memcpy(p->error + longitudo, additum, reliquum);
    p->error[longitudo + reliquum] = '\0';
}

/* ansa soluta quae nulla est. Post machinam refectam priores irritae
 * sunt: qui eam serius solvit non errat */
interior vacuum
_falsam_solutam (
               Pictrix* p,
    constans character* nuntius)
{
    si (!p->refecta)
    {
        _errorem(p, nuntius, NIHIL);
    }
}

/* res nova creari licet? Machina amissa: negatur, error numeratur */
interior b32
_adest (
               Pictrix* p,
    constans character* titulus)
{
    si (p->amissio == PICTRIX_AMISSIO_NULLA)
    {
        redde VERUM;
    }
    _errorem(p, "machina amissa, res non creatur", titulus);
    redde FALSUM;
}

/* error cum titulo rei et textu machinae: "nuntius: titulus: textus" */
interior vacuum
_errorem_machinae (
               Pictrix* p,
    constans character* nuntius,
    constans character* titulus,
               NSError* error)
{
               character  textus[ERROR_MAXIMUS];
      constans character* causa = error
          ? [[error localizedDescription] UTF8String] : NIHIL;
                  size_t  n;

    textus[0] = '\0';
    strncpy(textus, titulus ? titulus : "", ERROR_MAXIMUS - I);
    textus[ERROR_MAXIMUS - I] = '\0';
    n = strlen(textus);
    si (causa && n + III < ERROR_MAXIMUS)
    {
        memcpy(textus + n, ": ", II);
        strncpy(textus + n + II, causa, ERROR_MAXIMUS - I - n - II);
        textus[ERROR_MAXIMUS - I] = '\0';
    }
    _errorem(p, nuntius, textus);
}

interior NSString*
_titulus (
    constans character* titulus)
{
    redde titulus ? [NSString stringWithUTF8String:titulus] : nil;
}

interior vacuum
_scriptorem_claudere (
    Pictrix* p)
{
    si (p->scriptor)
    {
        [p->scriptor endEncoding];
        [p->scriptor release];
        p->scriptor = nil;
    }
}

interior vacuum
_mandata_incipere (
    Pictrix* p)
{
    si (!p->mandata)
    {
        p->mandata = [[p->agmen commandBuffer] retain];
    }
}

/* tabulam mandatorum currentem mittere; expectare: donec perfecta */
interior vacuum
_mandata_mittere (
    Pictrix* p,
        b32  expectare)
{
    _scriptorem_claudere(p);
    si (!p->mandata)
    {
        redde;
    }
    [p->mandata commit];
    si (expectare)
    {
        [p->mandata waitUntilCompleted];
    }
    [p->mandata release];
    p->mandata = nil;
}

/* scriptorem in metam currentem aperire, si nondum apertus; purgatio
 * pendens hic fit (actio aperiendi) */
interior b32
_scriptorem_aperire (
    Pictrix* p)
{
    MTLRenderPassDescriptor* d;

    si (p->scriptor)
    {
        redde VERUM;
    }
    si (!p->meta_valet || (!p->color_currens && !p->profundum_currens))
    {
        redde FALSUM;
    }
    _mandata_incipere(p);
    d = [MTLRenderPassDescriptor renderPassDescriptor];
    si (p->color_currens)
    {
        MTLRenderPassColorAttachmentDescriptor* c =
            [[d colorAttachments] objectAtIndexedSubscript:ZEPHYRUM];

        [c setTexture:p->color_currens];
        [c setLoadAction:p->purgare_colorem ? MTLLoadActionClear
            : MTLLoadActionLoad];
        [c setStoreAction:MTLStoreActionStore];
        [c setClearColor:MTLClearColorMake(p->purgatio[0],
            p->purgatio[1], p->purgatio[2], p->purgatio[3])];
    }
    si (p->profundum_currens)
    {
        MTLRenderPassDepthAttachmentDescriptor* z =
            [d depthAttachment];

        [z setTexture:p->profundum_currens];
        [z setLoadAction:p->purgare_profundum ? MTLLoadActionClear
            : MTLLoadActionLoad];
        [z setStoreAction:MTLStoreActionStore];
        /* profunditas inversa: procul = ZEPHYRUM */
        [z setClearDepth:0.0];
    }
    si (p->exemplar >= ZEPHYRUM && p->exempla < EXEMPLA_MAXIMA)
    {
        MTLRenderPassSampleBufferAttachmentDescriptor* e =
            [[d sampleBufferAttachments]
                objectAtIndexedSubscript:ZEPHYRUM];

        [e setSampleBuffer:p->exemplaria[p->exemplar].res];
        [e setStartOfVertexSampleIndex:(NSUInteger)p->exempla];
        [e setEndOfVertexSampleIndex:MTLCounterDontSample];
        [e setStartOfFragmentSampleIndex:MTLCounterDontSample];
        [e setEndOfFragmentSampleIndex:(NSUInteger)p->exempla + I];
        p->exempla += II;
    }
    p->purgare_colorem    = FALSUM;
    p->purgare_profundum  = FALSUM;
    p->scriptor_usus      = FALSUM;
    p->scriptor = [[p->mandata renderCommandEncoderWithDescriptor:d]
        retain];
    redde p->scriptor != nil;
}

/* meta currens = fenestra cum profunditate sua; scriptor clauditur */
interior vacuum
_metam_fenestrae (
    Pictrix* p)
{
    _scriptorem_claudere(p);
    p->color_currens        = p->meta;
    p->profundum_currens    = p->profundum;
    p->currens_forma        = COLOR_FENESTRAE;
    p->currens_latitudo     = p->latitudo;
    p->currens_altitudo     = p->altitudo;
    p->currens_color        = ZEPHYRUM;
    p->currens_profunditas  = ZEPHYRUM;
    p->meta_valet           = p->meta != nil;
    p->visus_latitudo       = ZEPHYRUM;
    p->visus_altitudo       = ZEPHYRUM;
}

interior vacuum
_aream_legere (
    constans Pictrix* p,
                 i32* latitudo,
                 i32* altitudo)
{
     CGRect area  = [p->visus bounds];
#if TARGET_OS_IPHONE
    CGFloat scala = [p->visus contentScaleFactor];
#else
    CGFloat scala = [p->fenestra backingScaleFactor];
#endif

    si (scala <= 0.0)
    {
        scala = 1.0;
    }
    si (p->fixa_latitudo > ZEPHYRUM)
    {
        /* meta fixa: area fenestrae non legitur */
        *latitudo = p->fixa_latitudo;
        *altitudo = p->fixa_altitudo;
        redde;
    }
    *latitudo = (i32)(area.size.width * scala + 0.5);
    *altitudo = (i32)(area.size.height * scala + 0.5);
}

interior vacuum
_metam_solvere (
    Pictrix* p)
{
    _scriptorem_claudere(p);
    [p->profundum release];
    p->profundum = nil;
    [p->meta release];
    p->meta = nil;
}

interior id<MTLTexture>
_texturam_metae (
               Pictrix* p,
        MTLPixelFormat  forma,
                   i32  latitudo,
                   i32  altitudo,
                   b32  legibilis,
    constans character* titulus)
{
    MTLTextureDescriptor* d = [MTLTextureDescriptor
        texture2DDescriptorWithPixelFormat:forma
        width:(NSUInteger)latitudo height:(NSUInteger)altitudo
        mipmapped:NO];
          id<MTLTexture>  t;

    [d setUsage:MTLTextureUsageRenderTarget
        | MTLTextureUsageShaderRead];
    /* communis, non 'Managed': in Apple Silicon idem est, et macOS
     * XXVII 'Managed' vetat; meta communis sine synchronizatione
     * legitur postquam mandata perfecta sunt */
    [d setStorageMode:legibilis ? MTLStorageModeShared
        : MTLStorageModePrivate];
    t = [p->machina newTextureWithDescriptor:d];
    [t setLabel:_titulus(titulus)];
    redde t;
}

/* metam ad aream fenestrae aptare; FALSUM si area vacua aut fractum */
interior b32
_metam_aptare (
    Pictrix* p)
{
    i32 latitudo;
    i32 altitudo;

    _aream_legere(p, &latitudo, &altitudo);
    si (latitudo == ZEPHYRUM || altitudo == ZEPHYRUM)
    {
        redde FALSUM;
    }
    si (p->meta && latitudo == p->latitudo && altitudo == p->altitudo)
    {
        redde VERUM;
    }
    _metam_solvere(p);
    p->latitudo  = latitudo;
    p->altitudo  = altitudo;
    [p->stratum setDrawableSize:CGSizeMake((CGFloat)latitudo,
        (CGFloat)altitudo)];
    p->meta = _texturam_metae(p, MTLPixelFormatBGRA8Unorm, latitudo,
        altitudo, VERUM, "pictrix: meta fenestrae");
    p->profundum = _texturam_metae(p, MTLPixelFormatDepth32Float,
        latitudo, altitudo, FALSUM, "pictrix: profundum fenestrae");
    redde p->meta && p->profundum ? VERUM : FALSUM;
}

interior id<MTLLibrary>
_umbratorem_vertere (
               Pictrix* p,
    constans character* fons,
    constans character* titulus)
{
           NSString* textus   = [NSString stringWithUTF8String:fons];
    MTLCompileOptions* optiones;
       id<MTLLibrary>  bibliotheca;
              NSError* error    = nil;

    si (!textus)
    {
        _errorem(p, "umbrator non vertitur", titulus);
        redde nil;
    }
    optiones     = [[MTLCompileOptions alloc] init];
    commentarius_incipere(p->notae.linea, "umbratorem vertere");
    bibliotheca  = [p->machina newLibraryWithSource:textus
        options:optiones error:&error];
    commentarius_finire(p->notae.linea);
    [optiones release];
    p->umbratores_versi++;
    /* error cum bibliotheca: monita, hic ut errores */
    si (!bibliotheca || error)
    {
        _errorem_machinae(p, "umbrator non vertitur", titulus, error);
        [bibliotheca release];
        redde nil;
    }
    redde bibliotheca;
}

interior MTLPixelFormat
_forma_coloris (
    i32 color)
{
    redde color == COLOR_FENESTRAE ? MTLPixelFormatBGRA8Unorm
        : color == COLOR_RGBA8 ? MTLPixelFormatRGBA8Unorm
        : color == COLOR_RGBA16F ? MTLPixelFormatRGBA16Float
        : MTLPixelFormatInvalid;
}

/* mixtio in descriptionem coloris status */
interior vacuum
_mixtionem_ponere (
    MTLRenderPipelineColorAttachmentDescriptor* c,
                                           i32  mixtio)
{
    [c setBlendingEnabled:mixtio != PICTRIX_MIXTIO_NULLA];
    /* ALPHA rectum: fons * a + subiectum * (1 - a) */
    [c setSourceRGBBlendFactor:mixtio == PICTRIX_MIXTIO_ALPHA
        ? MTLBlendFactorSourceAlpha : MTLBlendFactorOne];
    [c setDestinationRGBBlendFactor:mixtio == PICTRIX_MIXTIO_ALPHA
        ? MTLBlendFactorOneMinusSourceAlpha
        : mixtio == PICTRIX_MIXTIO_ADDITA ? MTLBlendFactorOne
        : MTLBlendFactorZero];
    [c setRgbBlendOperation:MTLBlendOperationAdd];
    [c setSourceAlphaBlendFactor:MTLBlendFactorOne];
    [c setDestinationAlphaBlendFactor:mixtio == PICTRIX_MIXTIO_ALPHA
        ? MTLBlendFactorOneMinusSourceAlpha
        : mixtio == PICTRIX_MIXTIO_ADDITA ? MTLBlendFactorOne
        : MTLBlendFactorZero];
    [c setAlphaBlendOperation:MTLBlendOperationAdd];
}

/* status picturae: umbratores + forma verticum + forma metae.
 * pixela nil: profunditas sola sine umbratore pixelorum */
interior id<MTLRenderPipelineState>
_statum_creare (
                Pictrix* p,
     constans character* titulus,
        id<MTLFunction>  vertices,
        id<MTLFunction>  pixela,
    MTLVertexDescriptor* forma,
                    i32  color,
                    b32  profundum,
                    i32  mixtio,
                    b32  sine_colore)
{
    MTLRenderPipelineDescriptor* d =
        [[MTLRenderPipelineDescriptor alloc] init];
     id<MTLRenderPipelineState>  status;
                        NSError* error = nil;

    [d setLabel:_titulus(titulus)];
    [d setVertexFunction:vertices];
    [d setFragmentFunction:pixela];
    si (forma)
    {
        [d setVertexDescriptor:forma];
    }
    si (color != COLOR_NULLUS)
    {
        MTLRenderPipelineColorAttachmentDescriptor* c =
            [[d colorAttachments] objectAtIndexedSubscript:ZEPHYRUM];

        [c setPixelFormat:_forma_coloris(color)];
        _mixtionem_ponere(c, mixtio);
        si (sine_colore)
        {
            [c setWriteMask:MTLColorWriteMaskNone];
        }
    }
    si (profundum)
    {
        [d setDepthAttachmentPixelFormat:MTLPixelFormatDepth32Float];
    }
    status = [p->machina newRenderPipelineStateWithDescriptor:d
        error:&error];
    [d release];
    si (!status)
    {
        _errorem_machinae(p, "apparatus ligari non potest", titulus,
            error);
    }
    redde status;
}

interior b32
_captorem_creare (
    Pictrix* p,
        i32  locus,
        b32  linearis,
        b32  repetens)
{
    MTLSamplerDescriptor* d = [[MTLSamplerDescriptor alloc] init];
    MTLSamplerAddressMode  modus = repetens
        ? MTLSamplerAddressModeRepeat
        : MTLSamplerAddressModeClampToEdge;

    [d setMinFilter:linearis ? MTLSamplerMinMagFilterLinear
        : MTLSamplerMinMagFilterNearest];
    [d setMagFilter:linearis ? MTLSamplerMinMagFilterLinear
        : MTLSamplerMinMagFilterNearest];
    [d setMipFilter:linearis ? MTLSamplerMipFilterLinear
        : MTLSamplerMipFilterNearest];
    [d setSAddressMode:modus];
    [d setTAddressMode:modus];
    [d setRAddressMode:modus];
    p->captores[locus] = [p->machina newSamplerStateWithDescriptor:d];
    [d release];
    redde p->captores[locus] != nil;
}

/* profunditas inversa: propius = maius, ergo MAIUS; aequa non
 * vincit (prior manet, ut in pictore programmato) */
interior b32
_profunditatem_creare (
    Pictrix* p,
        i32  locus)
{
    MTLDepthStencilDescriptor* d =
        [[MTLDepthStencilDescriptor alloc] init];

    [d setDepthCompareFunction:locus == PICTRIX_PROFUNDITAS_NULLA
        || locus == PICTRIX_PROFUNDITAS_SCRIBIT
        ? MTLCompareFunctionAlways
        : locus == PICTRIX_PROFUNDITAS_PROBAT_AEQUAM
        ? MTLCompareFunctionGreaterEqual : MTLCompareFunctionGreater];
    [d setDepthWriteEnabled:
        locus == PICTRIX_PROFUNDITAS_PROBAT_SCRIBIT
        || locus == PICTRIX_PROFUNDITAS_SCRIBIT];
    p->profunditates[locus] =
        [p->machina newDepthStencilStateWithDescriptor:d];
    [d release];
    redde p->profunditates[locus] != nil;
}

/* copias exemplorum temporis creare. Machina quae tempus in finibus
 * transituum notare nescit horologia non habet (ms negativa) */
interior vacuum
_exemplaria_creare (
    Pictrix* p)
{
    id<MTLCounterSet> tempora = nil;
           MTLTimestamp processoris;
           MTLTimestamp machinae;
                   i32 k;

    p->exemplar = -1;
    si (![p->machina supportsCounterSampling:
        MTLCounterSamplingPointAtStageBoundary])
    {
        redde;
    }
    per (k = ZEPHYRUM; k < (i32)[[p->machina counterSets] count]; k++)
    {
        id<MTLCounterSet> s = [[p->machina counterSets]
            objectAtIndex:(NSUInteger)k];

        si ([[s name] isEqualToString:MTLCommonCounterSetTimestamp])
        {
            tempora = s;
        }
    }
    si (!tempora)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < EXEMPLARIA; k++)
    {
        MTLCounterSampleBufferDescriptor* d =
            [[MTLCounterSampleBufferDescriptor alloc] init];

        [d setCounterSet:tempora];
        [d setStorageMode:MTLStorageModeShared];
        [d setSampleCount:EXEMPLA_MAXIMA];
        [d setLabel:@"pictrix: horologia"];
        p->exemplaria[k].res =
            [p->machina newCounterSampleBufferWithDescriptor:d
                error:nil];
        [d release];
    }
    /* gradus temporis machinae in Apple silicio nanosecunda est;
     * alibi ratio ex horologio processoris discitur */
    [p->machina sampleTimestamps:&processoris gpuTimestamp:&machinae];
    p->tempus_processoris  = processoris;
    p->tempus_machinae     = machinae;
}

interior b32
_res_creare (
    Pictrix* p)
{
          id<MTLLibrary>  bibliotheca;
         id<MTLFunction>  vertices;
         id<MTLFunction>  pixela;
    MTLTextureDescriptor* alba;
                     i32  pixelum_album = 0xFFFFFFFFu;
                     i32  k;

    bibliotheca = _umbratorem_vertere(p, UMBRATORES, "pictrix");
    si (!bibliotheca)
    {
        redde FALSUM;
    }
    vertices  = [bibliotheca newFunctionWithName:@"vertices"];
    pixela    = [bibliotheca newFunctionWithName:@"pixela"];
    [bibliotheca release];
    si (vertices && pixela)
    {
        p->status_tabulae[ZEPHYRUM] = _statum_creare(p,
            "pictrix: tabula", vertices, pixela, nil, COLOR_FENESTRAE,
            FALSUM, PICTRIX_MIXTIO_NULLA, FALSUM);
        p->status_tabulae[I] = _statum_creare(p,
            "pictrix: tabula mixta", vertices, pixela, nil,
            COLOR_FENESTRAE, FALSUM, PICTRIX_MIXTIO_ALPHA, FALSUM);
    }
    [vertices release];
    [pixela release];
    si (!p->status_tabulae[ZEPHYRUM] || !p->status_tabulae[I])
    {
        redde FALSUM;
    }

    per (k = ZEPHYRUM; k < PICTRIX_CAPTORES; k++)
    {
        si (!_captorem_creare(p, k,
            k == PICTRIX_CAPTOR_LINEARIS
                || k == PICTRIX_CAPTOR_LINEARIS_REPETENS,
            k == PICTRIX_CAPTOR_PUNCTUM_REPETENS
                || k == PICTRIX_CAPTOR_LINEARIS_REPETENS))
        {
            redde FALSUM;
        }
    }
    per (k = ZEPHYRUM; k < PICTRIX_PROFUNDITATES; k++)
    {
        si (!_profunditatem_creare(p, k))
        {
            redde FALSUM;
        }
    }

    /* truncus quem umbrator legit et pictio non dat: zephyri, numquam
     * truncus pictionis prioris nec memoria aliena */
    p->nulla = [p->machina newBufferWithLength:NULLA_MENSURA
        options:MTLResourceStorageModeShared];
    si (!p->nulla)
    {
        redde FALSUM;
    }
    memset([p->nulla contents], ZEPHYRUM, NULLA_MENSURA);
    [p->nulla setLabel:@"pictrix: truncus nullus"];

    /* locus texturae vacuus ALBUS legitur (ut materia Statuae sine
     * textura), numquam textura pictionis prioris */
    alba = [MTLTextureDescriptor
        texture2DDescriptorWithPixelFormat:MTLPixelFormatRGBA8Unorm
        width:I height:I mipmapped:NO];
    p->alba = [p->machina newTextureWithDescriptor:alba];
    si (!p->alba)
    {
        redde FALSUM;
    }
    [p->alba replaceRegion:MTLRegionMake2D(ZEPHYRUM, ZEPHYRUM, I, I)
        mipmapLevel:ZEPHYRUM withBytes:&pixelum_album
        bytesPerRow:magnitudo(i32)];
    [p->alba setLabel:@"pictrix: alba"];

    p->copiae = (Copia*)piscina_allocare_ordinatum(p->piscina,
        (memoriae_index)COPIAE_MAXIMAE * magnitudo(Copia), VIII);
    p->texturae = (Textura*)piscina_allocare_ordinatum(p->piscina,
        (memoriae_index)TEXTURAE_MAXIMAE * magnitudo(Textura), VIII);
    p->apparatus = (Apparatus*)piscina_allocare_ordinatum(p->piscina,
        (memoriae_index)APPARATUS_MAXIMI * magnitudo(Apparatus), VIII);
    si (!p->copiae || !p->texturae || !p->apparatus)
    {
        redde FALSUM;
    }
    memset(p->copiae, ZEPHYRUM,
        (memoriae_index)COPIAE_MAXIMAE * magnitudo(Copia));
    memset(p->texturae, ZEPHYRUM,
        (memoriae_index)TEXTURAE_MAXIMAE * magnitudo(Textura));
    memset(p->apparatus, ZEPHYRUM,
        (memoriae_index)APPARATUS_MAXIMI * magnitudo(Apparatus));
    per (k = ZEPHYRUM; k < PICTRIX_HOROLOGIA; k++)
    {
        p->horologii_ms[k] = -1.0;
    }
    p->horologium_apertum = -1;
    _exemplaria_creare(p);
    redde ansae_initiare(&p->ansae_copiarum, p->piscina,
            COPIAE_MAXIMAE)
        && ansae_initiare(&p->ansae_texturarum, p->piscina,
            TEXTURAE_MAXIMAE)
        && ansae_initiare(&p->ansae_apparatuum, p->piscina,
            APPARATUS_MAXIMI);
}

/* exempla quadrorum perfectorum in millisecundas vertere */
interior vacuum
_horologia_legere (
    Pictrix* p)
{
    MTLTimestamp processoris;
    MTLTimestamp machinae;
             f64 scala = 1.0;
             i32 k;
             i32 j;

    si (!p->exemplaria[ZEPHYRUM].res)
    {
        redde;
    }
    [p->machina sampleTimestamps:&processoris gpuTimestamp:&machinae];
    si (machinae > p->tempus_machinae)
    {
        scala = (f64)(processoris - p->tempus_processoris)
            / (f64)(machinae - p->tempus_machinae);
    }
    per (k = ZEPHYRUM; k < EXEMPLARIA; k++)
    {
                      Exemplar* e       = &p->exemplaria[k];
        MTLCommandBufferStatus  status  = [e->mandata status];
                        NSData* data;

        si (   !e->mandata
            || (   status != MTLCommandBufferStatusCompleted
                && status != MTLCommandBufferStatusError))
        {
            perge;
        }
        data = status == MTLCommandBufferStatusCompleted
            ? [e->res resolveCounterRange:
                  NSMakeRange(ZEPHYRUM, EXEMPLA_MAXIMA)] : nil;
        per (j = ZEPHYRUM; data && j < PICTRIX_HOROLOGIA; j++)
        {
            constans MTLCounterResultTimestamp* t =
                (constans MTLCounterResultTimestamp*)[data bytes];
            MTLTimestamp a;
            MTLTimestamp b;

            si (e->prima[j] < ZEPHYRUM)
            {
                perge;
            }
            a = t[e->prima[j]].timestamp;
            b = t[e->ultima[j]].timestamp;
            /* transitus qui nihil pinxit (purgatio sola) initium
             * gradus verticis non notat: tempus nullum */
            p->horologii_ms[j] = a == MTLCounterErrorValue
                || b == MTLCounterErrorValue || a == ZEPHYRUM
                || b < a ? 0.0 : (f64)(b - a) * scala / 1000000.0;
            si (p->horologii_ms[j] > 0.0)
            {
                /* ab exemplo RECENTI retro: error scalae parvus */
                pictrix_notae_transitum_addere(&p->notae, j,
                    e->submissiones[j],
                    (i64)((f64)processoris
                        - ((f64)machinae - (f64)a) * scala),
                    (i64)((f64)processoris
                        - ((f64)machinae - (f64)b) * scala));
            }
        }
        pictrix_notae_transitus_claudere(&p->notae, e->notatum);
        [e->mandata release];
        e->mandata = nil;
    }
}

/* finis quadri: exempla eius legentur cum mandata currentia perfecta
 * erunt */
interior vacuum
_horologia_claudere (
    Pictrix* p)
{
    si (p->exemplar >= ZEPHYRUM)
    {
        _mandata_incipere(p);
        p->exemplaria[p->exemplar].mandata = [p->mandata retain];
        p->exemplar = -1;
    }
}

/* exemplar liberum quadro novo; nullum liberum: quadrum non metitur */
interior vacuum
_horologia_aperire (
    Pictrix* p)
{
    i32 k;
    i32 j;

    p->exemplar  = -1;
    p->exempla   = ZEPHYRUM;
    per (k = ZEPHYRUM; k < EXEMPLARIA; k++)
    {
        si (p->exemplaria[k].res && !p->exemplaria[k].mandata)
        {
            per (j = ZEPHYRUM; j < PICTRIX_HOROLOGIA; j++)
            {
                p->exemplaria[k].prima[j] = -1;
            }
            p->exemplar = (s32)k;
            redde;
        }
    }
}

interior vacuum
_copiam_tollere (
    Pictrix* p,
        s32  index)
{
    _dimittere(p, p->copiae[index].res);
    memset(&p->copiae[index], ZEPHYRUM, magnitudo(Copia));
}

interior vacuum
_texturam_tollere (
    Pictrix* p,
        s32  index)
{
    _dimittere(p, p->texturae[index].res);
    memset(&p->texturae[index], ZEPHYRUM, magnitudo(Textura));
}

interior vacuum
_apparatum_tollere (
    Pictrix* p,
        s32  index)
{
    Apparatus* a = &p->apparatus[index];
          i32  c;
          i32  z;

    per (c = ZEPHYRUM; c < COLORES; c++)
    {
        per (z = ZEPHYRUM; z < II; z++)
        {
            _dimittere(p, a->status[c][z]);
        }
    }
    _dimittere(p, a->forma);
    _dimittere(p, a->pixela);
    _dimittere(p, a->vertices);
    memset(a, ZEPHYRUM, magnitudo(Apparatus));
}

/* res a vocante relictas solvere; reddit quot fuerint */
interior i32
_relictas_tollere (
    Pictrix* p)
{
    i32 relictae = pictrix_res_vivae(p);
    i32 ansa;

    dum ((ansa = ansae_viva(&p->ansae_copiarum, ZEPHYRUM)) != ZEPHYRUM)
    {
        _copiam_tollere(p, ansae_index(&p->ansae_copiarum, ansa));
        (vacuum)ansae_solvere(&p->ansae_copiarum, ansa);
    }
    dum ((ansa = ansae_viva(&p->ansae_texturarum, ZEPHYRUM))
        != ZEPHYRUM)
    {
        _texturam_tollere(p, ansae_index(&p->ansae_texturarum, ansa));
        (vacuum)ansae_solvere(&p->ansae_texturarum, ansa);
    }
    dum ((ansa = ansae_viva(&p->ansae_apparatuum, ZEPHYRUM))
        != ZEPHYRUM)
    {
        _apparatum_tollere(p,
            ansae_index(&p->ansae_apparatuum, ansa));
        (vacuum)ansae_solvere(&p->ansae_apparatuum, ansa);
    }
    redde relictae;
}


/* ==================================================
 * Creatio / Destructio
 * ================================================== */

Pictrix*
pictrix_creare (
                     Piscina* piscina,
                    Fenestra* fenestra,
    constans PictrixOptiones* optiones)
{
    PictrixOptiones  nullae;
            Pictrix* p;
                b32  bene = FALSUM;

    si (!piscina || !fenestra)
    {
        redde NIHIL;
    }
    memset(&nullae, ZEPHYRUM, magnitudo(nullae));
    si (!optiones)
    {
        optiones = &nullae;
    }
    si (   (   optiones->latitudo != ZEPHYRUM
            || optiones->altitudo != ZEPHYRUM)
        && (   optiones->latitudo == ZEPHYRUM
            || optiones->altitudo == ZEPHYRUM
            || optiones->latitudo > PICTRIX_META_FIXA_MAXIMA
            || optiones->altitudo > PICTRIX_META_FIXA_MAXIMA))
    {
        redde NIHIL;        /* meta fixa: magnitudo non valet */
    }
    p = (Pictrix*)piscina_allocare_ordinatum(piscina,
        magnitudo(Pictrix), VIII);
    si (!p)
    {
        redde NIHIL;
    }
    memset(p, ZEPHYRUM, magnitudo(Pictrix));
    p->piscina    = piscina;
    p->sine_mora  = optiones->sine_mora;
    p->amissio_ficta      = optiones->amissio_ficta;
    p->amissio_post       = optiones->amissio_ficta;
    p->amissiones_fictae  = optiones->amissiones_fictae;
    p->fixa_latitudo  = optiones->latitudo;
    p->fixa_altitudo  = optiones->altitudo;
    p->solvendae  = (id*)piscina_allocare_ordinatum(piscina,
        (memoriae_index)SOLVENDAE_MAXIMAE * magnitudo(id), VIII);
    @autoreleasepool {
#if TARGET_OS_IPHONE
        p->visus    = (UIView*)
            fenestra_obtinere_tractationem_nativam(fenestra);
#else
        p->fenestra = (NSWindow*)
            fenestra_obtinere_tractationem_nativam(fenestra);
        p->visus    = p->fenestra ? [p->fenestra contentView] : nil;
#endif
        p->machina  = MTLCreateSystemDefaultDevice();
        si (p->visus && p->machina && p->solvendae)
        {
            p->agmen    = [p->machina newCommandQueue];
          /* meta fixa: stratum (via ad schirmum) non creatur; meta
           * propria pingitur et relegitur */
          si (p->fixa_latitudo == ZEPHYRUM)
          {
#if TARGET_OS_IPHONE
            p->stratum  = [(CAMetalLayer*)[p->visus layer] retain];
#else
            p->stratum  = [[CAMetalLayer alloc] init];
#endif
            [p->stratum setDevice:p->machina];
            [p->stratum setPixelFormat:MTLPixelFormatBGRA8Unorm];
            /* quadrum strati meta copiae est, non picturae */
            [p->stratum setFramebufferOnly:NO];
#if !TARGET_OS_IPHONE       /* iOS: schirmus semper expectatur */
            [p->stratum setDisplaySyncEnabled:!p->sine_mora];
            [p->stratum setContentsScale:
                [p->fenestra backingScaleFactor]];
            [p->visus setLayer:p->stratum];
            [p->visus setWantsLayer:YES];
#endif
          }
            bene = p->agmen
                && (p->stratum || p->fixa_latitudo > ZEPHYRUM)
                && _res_creare(p) && _metam_aptare(p);
        }
    }
    si (!bene)
    {
        (vacuum)pictrix_destruere(p);
        redde NIHIL;
    }
    redde p;
}

/* Metal machinam veram non amittit: amissio ficta sola reficitur,
 * rebus vocantis solutis ut in Windows, ne superiora differant */
b32
pictrix_restituere (
    Pictrix* p)
{
    si (!p || !p->machina || !p->copiae)
    {
        redde FALSUM;
    }
    si (p->amissio == PICTRIX_AMISSIO_NULLA)
    {
        redde VERUM;
    }
    @autoreleasepool {
        _mandata_mittere(p, VERUM);
        p->in_quadro          = FALSUM;
        p->color_currens      = nil;
        p->profundum_currens  = nil;
        p->meta_valet         = FALSUM;
        (vacuum)_relictas_tollere(p);
        _solvendas_solvere(p);
    }
    p->refecta = VERUM;
    p->amissio = PICTRIX_AMISSIO_NULLA;
    si (p->amissiones_fictae > I)
    {
        p->amissiones_fictae--;
        p->amissio_ficta = p->amissio_post;
    }
    redde VERUM;
}

i32
pictrix_destruere (
    Pictrix* p)
{
    i32 relictae = ZEPHYRUM;
    i32 k;

    si (!p)
    {
        redde ZEPHYRUM;
    }
    @autoreleasepool {
        /* omnia mandata missa perficiantur antequam res solvuntur */
        _mandata_mittere(p, VERUM);
        si (p->agmen)
        {
            id<MTLCommandBuffer> ultima = [p->agmen commandBuffer];

            [ultima commit];
            [ultima waitUntilCompleted];
        }
        p->in_quadro = FALSUM;
        si (p->copiae && p->texturae && p->apparatus)
        {
            relictae = _relictas_tollere(p);
        }
        _solvendas_solvere(p);
        per (k = ZEPHYRUM; k < EXEMPLARIA; k++)
        {
            [p->exemplaria[k].mandata release];
            [p->exemplaria[k].res release];
            p->exemplaria[k].mandata  = nil;
            p->exemplaria[k].res      = nil;
        }
        p->exemplar = -1;
        per (k = ZEPHYRUM; k < PICTRIX_CAPTORES; k++)
        {
            [p->captores[k] release];
            p->captores[k] = nil;
        }
        per (k = ZEPHYRUM; k < PICTRIX_PROFUNDITATES; k++)
        {
            [p->profunditates[k] release];
            p->profunditates[k] = nil;
        }
        [p->status_tabulae[ZEPHYRUM] release];
        [p->status_tabulae[I] release];
        p->status_tabulae[ZEPHYRUM]  = nil;
        p->status_tabulae[I]         = nil;
        [p->textura release];
        p->textura = nil;
        [p->alba release];
        p->alba = nil;
        [p->nulla release];
        p->nulla = nil;
        _metam_solvere(p);
        si (p->stratum)
        {
#if !TARGET_OS_IPHONE
            /* visus ad picturam fenestrae propriam redit */
            [p->visus setLayer:nil];
            [p->visus setWantsLayer:NO];
#endif
            [p->stratum release];
            p->stratum = nil;
        }
        [p->agmen release];
        p->agmen = nil;
        [p->machina release];
        p->machina = nil;
    }
    redde relictae;
}

b32
pictrix_vigilat (
    constans Pictrix* p)
{
    (vacuum)p;
    redde FALSUM;
}

i32
pictrix_monita (
    Pictrix* p)
{
    (vacuum)p;
    redde ZEPHYRUM;
}

i32
pictrix_monitum_legere (
      Pictrix* p,
          i32  index,
    character* meta,
          i32  capacitas)
{
    (vacuum)p;
    (vacuum)index;
    si (meta && capacitas > ZEPHYRUM)
    {
        meta[0] = '\0';
    }
    redde ZEPHYRUM;
}


/* ==================================================
 * Quadrum
 * ================================================== */

b32
pictrix_quadrum_incipere (
    Pictrix* p,
        i32  color)
{
    i32 k;

    si (!p || !p->machina || p->amissio != PICTRIX_AMISSIO_NULLA)
    {
        redde FALSUM;
    }
    @autoreleasepool {
        /* quadrum prius non praesentatum: mandata eius mittuntur */
        _scriptorem_claudere(p);
        _horologia_claudere(p);
        _mandata_mittere(p, FALSUM);
        si (!_metam_aptare(p))
        {
            redde FALSUM;
        }
        _horologia_legere(p);
        _horologia_aperire(p);
        per (k = ZEPHYRUM; k < PICTRIX_HOROLOGIA; k++)
        {
            p->horologium_clausum[k] = FALSUM;
        }
        p->horologium_apertum  = -1;
        p->in_quadro           = VERUM;
        p->textura_usa         = FALSUM;
        _metam_fenestrae(p);
        p->purgatio[0]  = (f32)(color & 0xFFu) / 255.0f;
        p->purgatio[1]  = (f32)((color >> VIII) & 0xFFu) / 255.0f;
        p->purgatio[2]  = (f32)((color >> XVI) & 0xFFu) / 255.0f;
        p->purgatio[3]  = (f32)((color >> XXIV) & 0xFFu) / 255.0f;
        p->purgare_colorem    = VERUM;
        p->purgare_profundum  = VERUM;
        si (!_scriptorem_aperire(p))
        {
            p->in_quadro = FALSUM;
            redde FALSUM;
        }
    }
    redde VERUM;
}

/* Ubi tabula in meta cadat. macOS: metam totam implet. iOS: schirmus
 * forma alia est (XIX.V : IX) et incisuram in margine habet; tabula
 * formam suam servat, altitudinem aut latitudinem implet, media est. */
interior vacuum
_tabulae_aream (
             constans Pictrix* p,
    constans TabulaPixelorum* tabula,
                         i32* x,
                         i32* y,
                         i32* latitudo,
                         i32* altitudo)
{
    *x         = ZEPHYRUM;
    *y         = ZEPHYRUM;
    *latitudo  = (i32)p->latitudo;
    *altitudo  = (i32)p->altitudo;
#if TARGET_OS_IPHONE
    {
        i32 l = (i32)tabula->latitudo;
        i32 a = (i32)tabula->altitudo;

        si (*latitudo * a > *altitudo * l)
        {
            *latitudo  = *altitudo * l / a;
            *x         = ((i32)p->latitudo - *latitudo) / II;
        }
        alioquin
        {
            *altitudo  = *latitudo * a / l;
            *y         = ((i32)p->altitudo - *altitudo) / II;
        }
    }
#else
    (vacuum)tabula;
#endif
}

b32
pictrix_tabulam_pingere (
                     Pictrix* p,
    constans TabulaPixelorum* tabula,
                         b32  miscere)
{
    MTLViewport visus;
            i32 area_x;
            i32 area_y;
            i32 area_latitudo;
            i32 area_altitudo;

    si (!p || !p->meta || !p->in_quadro || !tabula || !tabula->pixela
        || tabula->latitudo == ZEPHYRUM || tabula->altitudo == ZEPHYRUM)
    {
        redde FALSUM;
    }
    @autoreleasepool {
        /* textura iam hoc quadro picta mandata priora adhuc servit:
         * nova fit */
        si (!p->textura || p->textura_usa
            || p->textura_latitudo != (i32)tabula->latitudo
            || p->textura_altitudo != (i32)tabula->altitudo)
        {
            MTLTextureDescriptor* d = [MTLTextureDescriptor
                texture2DDescriptorWithPixelFormat:
                    MTLPixelFormatRGBA8Unorm
                width:(NSUInteger)tabula->latitudo
                height:(NSUInteger)tabula->altitudo mipmapped:NO];

            _dimittere(p, p->textura);
            p->textura = [p->machina newTextureWithDescriptor:d];
            si (!p->textura)
            {
                redde FALSUM;
            }
            [p->textura setLabel:@"pictrix: tabula"];
            p->textura_latitudo  = (i32)tabula->latitudo;
            p->textura_altitudo  = (i32)tabula->altitudo;
        }
        pictrix_notae_mittere(&p->notae, "mittere: tabula",
            (i32)(tabula->latitudo * tabula->altitudo * IV));
        [p->textura replaceRegion:MTLRegionMake2D(ZEPHYRUM, ZEPHYRUM,
                (NSUInteger)tabula->latitudo,
                (NSUInteger)tabula->altitudo)
            mipmapLevel:ZEPHYRUM withBytes:tabula->pixela
            bytesPerRow:(NSUInteger)tabula->latitudo * magnitudo(i32)];
        pictrix_notae_missum(&p->notae,
            (i32)(tabula->latitudo * tabula->altitudo * IV));
        p->textura_usa = VERUM;

        /* meta fenestrae SINE profunditate: status tabulae eam non
         * habet */
        _metam_fenestrae(p);
        p->profundum_currens = nil;
        si (!_scriptorem_aperire(p))
        {
            _metam_fenestrae(p);
            redde FALSUM;
        }
        p->scriptor_usus  = VERUM;
        _tabulae_aream(p, tabula, &area_x, &area_y, &area_latitudo,
            &area_altitudo);
        visus.originX  = (double)area_x;
        visus.originY  = (double)area_y;
        visus.width    = (double)area_latitudo;
        visus.height   = (double)area_altitudo;
        visus.znear    = 0.0;
        visus.zfar     = 1.0;
        [p->scriptor setViewport:visus];
        [p->scriptor setRenderPipelineState:
            p->status_tabulae[miscere ? I : ZEPHYRUM]];
        [p->scriptor setCullMode:MTLCullModeNone];
        [p->scriptor setFragmentTexture:p->textura atIndex:ZEPHYRUM];
        [p->scriptor setFragmentSamplerState:
            p->captores[PICTRIX_CAPTOR_PUNCTUM] atIndex:ZEPHYRUM];
        [p->scriptor drawPrimitives:MTLPrimitiveTypeTriangle
            vertexStart:ZEPHYRUM vertexCount:III];
        _metam_fenestrae(p);
    }
    redde VERUM;
}

b32
pictrix_praesentare (
    Pictrix* p)
{
    si (!p || !p->machina)
    {
        redde FALSUM;
    }
    @autoreleasepool {
        id<CAMetalDrawable> quadrum;

        /* horologium apertum relictum hic clauditur */
        si (p->horologium_apertum >= 0)
        {
            pictrix_horologium_finire(p, (i32)p->horologium_apertum);
        }
        _scriptorem_claudere(p);
        p->in_quadro   = FALSUM;
        p->meta_valet  = FALSUM;
        _mandata_incipere(p);
        pictrix_notae_quadrum_finire(&p->notae);
        commentarius_exspectare(p->notae.linea, "schirmum exspectat");
        quadrum = p->meta ? [p->stratum nextDrawable] : nil;
        commentarius_finire(p->notae.linea);
        si (quadrum
            && [[quadrum texture] width] == (NSUInteger)p->latitudo
            && [[quadrum texture] height] == (NSUInteger)p->altitudo)
        {
            id<MTLBlitCommandEncoder> copia =
                [p->mandata blitCommandEncoder];

            [copia copyFromTexture:p->meta sourceSlice:ZEPHYRUM
                sourceLevel:ZEPHYRUM
                sourceOrigin:MTLOriginMake(ZEPHYRUM, ZEPHYRUM, ZEPHYRUM)
                sourceSize:MTLSizeMake((NSUInteger)p->latitudo,
                    (NSUInteger)p->altitudo, I)
                toTexture:[quadrum texture] destinationSlice:ZEPHYRUM
                destinationLevel:ZEPHYRUM
                destinationOrigin:MTLOriginMake(ZEPHYRUM, ZEPHYRUM,
                    ZEPHYRUM)];
            [copia endEncoding];
#if TARGET_OS_IPHONE
            /* limen tollitur cum quadrum SECUNDUM perfectum est: tunc
             * primum certe in vitro stat */
            si (p->quadra_liminis < II && ++p->quadra_liminis == II)
            {
                [p->mandata addCompletedHandler:
                    ^(id<MTLCommandBuffer> perfecta) {
                    (vacuum)perfecta;
                    dispatch_async(dispatch_get_main_queue(), ^{
                        fenestra_ios_limen_tollere();
                    });
                }];
            }
#endif
            [p->mandata presentDrawable:quadrum];
        }
        _horologia_claudere(p);
        _mandata_mittere(p, FALSUM);
        /* quadrum datum est: res intra id solutae nunc dimittuntur
         * (mandata missa eas ipsa tenent donec perfecta) */
        _solvendas_solvere(p);
    }
    si (p->amissio_ficta > ZEPHYRUM && --p->amissio_ficta == ZEPHYRUM)
    {
        p->amissio = PICTRIX_AMISSIO_FICTA;
    }
    redde p->amissio == PICTRIX_AMISSIO_NULLA;
}

i32
pictrix_amissa (
    constans Pictrix* p)
{
    redde p ? p->amissio : PICTRIX_AMISSIO_NULLA;
}

vacuum
pictrix_magnitudo (
    constans Pictrix* p,
                 i32* latitudo,
                 i32* altitudo)
{
    si (latitudo)
    {
        *latitudo = p ? p->latitudo : ZEPHYRUM;
    }
    si (altitudo)
    {
        *altitudo = p ? p->altitudo : ZEPHYRUM;
    }
}

b32
pictrix_quadrum_legere (
    Pictrix* p,
        i32* pixela,
        i32  capacitas,
        i32* latitudo,
        i32* altitudo)
{
    i8* octeti;
    i32 numerus;
    i32 k;

    si (!p || !p->meta || p->amissio != PICTRIX_AMISSIO_NULLA
        || !pixela || !latitudo || !altitudo
        || p->latitudo * p->altitudo > capacitas)
    {
        redde FALSUM;
    }
    @autoreleasepool {
        /* mandata hactenus data perficiuntur, deinde meta legitur;
         * quadrum in tabula mandatorum nova pergit. Meta communis
         * est (MTLStorageModeShared): synchronizatio non requiritur */
        _scriptorem_claudere(p);
        _mandata_incipere(p);
        _mandata_mittere(p, VERUM);
        [p->meta getBytes:pixela
            bytesPerRow:(NSUInteger)p->latitudo * magnitudo(i32)
            fromRegion:MTLRegionMake2D(ZEPHYRUM, ZEPHYRUM,
                (NSUInteger)p->latitudo, (NSUInteger)p->altitudo)
            mipmapLevel:ZEPHYRUM];
    }
    /* BGRA -> RGBA */
    octeti   = (i8*)pixela;
    numerus  = p->latitudo * p->altitudo;
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        i8 b = octeti[k * IV];

        octeti[k * IV]       = octeti[k * IV + II];
        octeti[k * IV + II]  = b;
    }
    *latitudo  = p->latitudo;
    *altitudo  = p->altitudo;
    redde VERUM;
}


/* ==================================================
 * Res vocantis
 * ================================================== */

PictrixCopia
pictrix_copiam_creare (
               Pictrix* p,
    constans character* titulus,
                   i32  genus,
       constans vacuum* octeti,
                   i32  mensura,
                   b32  mutabilis)
{
    PictrixCopia  copia;
           Copia* c;
             s32  index;

    copia.ansa = ZEPHYRUM;
    si (!p || !p->copiae || !_adest(p, titulus))
    {
        redde copia;
    }
    si (genus < PICTRIX_COPIA_VERTICUM
        || genus > PICTRIX_COPIA_PARAMETRORUM
        || mensura == ZEPHYRUM || (!octeti && !mutabilis))
    {
        _errorem(p, "copia prava", titulus);
        redde copia;
    }
    si (genus == PICTRIX_COPIA_PARAMETRORUM && (mensura & 0xFu))
    {
        _errorem(p, "mensura trunci multiplum XVI esse debet",
            titulus);
        redde copia;
    }
    copia.ansa = ansae_capere(&p->ansae_copiarum, titulus);
    index      = ansae_index(&p->ansae_copiarum, copia.ansa);
    si (index < 0)
    {
        _errorem(p, "tabula copiarum plena", titulus);
        copia.ansa = ZEPHYRUM;
        redde copia;
    }
    c = &p->copiae[index];
    pictrix_notae_mittere(&p->notae, "mittere: copia nova", mensura);
    @autoreleasepool {
        c->res = [p->machina newBufferWithLength:(NSUInteger)mensura
            options:MTLResourceStorageModeShared];
        si (c->res)
        {
            si (octeti)
            {
                memcpy([c->res contents], octeti, mensura);
            }
            alioquin
            {
                memset([c->res contents], ZEPHYRUM, mensura);
            }
            [c->res setLabel:_titulus(titulus)];
        }
    }
    pictrix_notae_missum(&p->notae, mensura);
    si (!c->res)
    {
        (vacuum)ansae_solvere(&p->ansae_copiarum, copia.ansa);
        _errorem(p, "copia creari non potest", titulus);
        copia.ansa = ZEPHYRUM;
        redde copia;
    }
    c->genus      = genus;
    c->mensura    = mensura;
    c->mutabilis  = mutabilis;
    redde copia;
}

b32
pictrix_copiam_renovare (
            Pictrix* p,
       PictrixCopia  copia,
    constans vacuum* octeti,
                i32  mensura)
{
    id<MTLBuffer>  nova;
            Copia* c;
              s32  index;

    si (!p || !p->copiae || p->amissio != PICTRIX_AMISSIO_NULLA)
    {
        redde FALSUM;
    }
    index = ansae_index(&p->ansae_copiarum, copia.ansa);
    si (index < 0)
    {
        _errorem(p, "copia renovanda non vivit", NIHIL);
        redde FALSUM;
    }
    c = &p->copiae[index];
    si (!c->mutabilis || !octeti || mensura == ZEPHYRUM
        || mensura > c->mensura)
    {
        _errorem(p, "copia renovari non potest",
            ansae_titulus(&p->ansae_copiarum, copia.ansa));
        redde FALSUM;
    }
    /* copia NOVA: vetus pictiones priores quadri adhuc servit
     * (Direct3D idem per MAP_WRITE_DISCARD facit) */
    pictrix_notae_mittere(&p->notae, "mittere: copia renovata",
        mensura);
    @autoreleasepool {
        nova = [p->machina newBufferWithLength:(NSUInteger)c->mensura
            options:MTLResourceStorageModeShared];
        si (nova)
        {
            memcpy([nova contents], octeti, mensura);
            [nova setLabel:[c->res label]];
        }
    }
    pictrix_notae_missum(&p->notae, mensura);
    si (!nova)
    {
        redde FALSUM;
    }
    _dimittere(p, c->res);
    c->res = nova;
    redde VERUM;
}

vacuum
pictrix_copiam_solvere (
         Pictrix* p,
    PictrixCopia  copia)
{
    s32 index;

    si (!p || !p->copiae || copia.ansa == ZEPHYRUM)
    {
        redde;
    }
    index = ansae_index(&p->ansae_copiarum, copia.ansa);
    si (index < 0)
    {
        _falsam_solutam(p, "copia bis soluta aut falsa");
        redde;
    }
    _copiam_tollere(p, index);
    (vacuum)ansae_solvere(&p->ansae_copiarum, copia.ansa);
}

/* octeti texturae RGBA8, cum gradibus minoribus si petuntur */
interior i32
_octeti_texturae (
    i32 latitudo,
    i32 altitudo,
    b32 gradus)
{
    i32 summa = latitudo * altitudo * IV;

    dum (gradus && (latitudo > I || altitudo > I))
    {
        latitudo  = latitudo > I ? latitudo / II : I;
        altitudo  = altitudo > I ? altitudo / II : I;
        summa     += latitudo * altitudo * IV;
    }
    redde summa;
}

vacuum
pictrix_memoria (
    constans Pictrix* p,
      PictrixMemoria* m)
{
    i32 k;

    si (!m)
    {
        redde;
    }
    memset(m, ZEPHYRUM, magnitudo(*m));
    si (!p || !p->copiae || !p->texturae)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < COPIAE_MAXIMAE; k++)
    {
        constans Copia* c = &p->copiae[k];

        si (!c->res)
        {
            perge;
        }
        si (c->mutabilis || c->genus == PICTRIX_COPIA_PARAMETRORUM)
        {
            m->mutabiles += c->mensura;
        }
        alioquin si (c->genus == PICTRIX_COPIA_INDICUM)
        {
            m->indices += c->mensura;
        }
        alioquin
        {
            m->vertices += c->mensura;
        }
    }
    per (k = ZEPHYRUM; k < TEXTURAE_MAXIMAE; k++)
    {
        constans Textura* t = &p->texturae[k];

        si (t->latitudo > ZEPHYRUM)
        {
            m->metae += t->octeti;
        }
        alioquin
        {
            m->texturae += t->octeti;
        }
    }
    m->fenestrae = p->latitudo * p->altitudo * XII;
}

PictrixTextura
pictrix_texturam_creare (
               Pictrix* p,
    constans character* titulus,
                   i32  latitudo,
                   i32  altitudo,
                   i32  forma,
                   b32  gradus,
          constans i32* pixela)
{
    PictrixTextura  textura;
           Textura* t;
               s32  index;
               i32  octeti;

    textura.ansa = ZEPHYRUM;
    si (!p || !p->texturae || !_adest(p, titulus))
    {
        redde textura;
    }
    si (!pixela || latitudo == ZEPHYRUM || altitudo == ZEPHYRUM
        || latitudo > 16384 || altitudo > 16384
        || (forma != PICTRIX_TEXTURA_RGBA8
            && forma != PICTRIX_TEXTURA_RGBA8_SRGB))
    {
        _errorem(p, "textura prava", titulus);
        redde textura;
    }
    textura.ansa = ansae_capere(&p->ansae_texturarum, titulus);
    index        = ansae_index(&p->ansae_texturarum, textura.ansa);
    si (index < 0)
    {
        _errorem(p, "tabula texturarum plena", titulus);
        textura.ansa = ZEPHYRUM;
        redde textura;
    }
    t = &p->texturae[index];
    memset(t, ZEPHYRUM, magnitudo(Textura));
    octeti = _octeti_texturae(latitudo, altitudo, gradus);
    pictrix_notae_mittere(&p->notae, "mittere: textura", octeti);
    @autoreleasepool {
        MTLTextureDescriptor* d = [MTLTextureDescriptor
            texture2DDescriptorWithPixelFormat:
                forma == PICTRIX_TEXTURA_RGBA8_SRGB
                    ? MTLPixelFormatRGBA8Unorm_sRGB
                    : MTLPixelFormatRGBA8Unorm
            width:(NSUInteger)latitudo height:(NSUInteger)altitudo
            mipmapped:gradus ? YES : NO];

        t->res = [p->machina newTextureWithDescriptor:d];
        si (t->res)
        {
            [t->res replaceRegion:MTLRegionMake2D(ZEPHYRUM, ZEPHYRUM,
                    (NSUInteger)latitudo, (NSUInteger)altitudo)
                mipmapLevel:ZEPHYRUM withBytes:pixela
                bytesPerRow:(NSUInteger)latitudo * magnitudo(i32)];
            [t->res setLabel:_titulus(titulus)];
            si (gradus && [t->res mipmapLevelCount] > I)
            {
                /* gradus minores machina facit, in tabula mandatorum
                 * propria ante quadrum currens missa */
                id<MTLCommandBuffer>  m = [p->agmen commandBuffer];
                id<MTLBlitCommandEncoder> copia =
                    [m blitCommandEncoder];

                [copia generateMipmapsForTexture:t->res];
                [copia endEncoding];
                [m commit];
            }
        }
    }
    pictrix_notae_missum(&p->notae, octeti);
    si (!t->res)
    {
        (vacuum)ansae_solvere(&p->ansae_texturarum, textura.ansa);
        _errorem(p, "textura creari non potest", titulus);
        textura.ansa = ZEPHYRUM;
        redde textura;
    }
    t->octeti = octeti;
    redde textura;
}

vacuum
pictrix_texturam_solvere (
           Pictrix* p,
    PictrixTextura  textura)
{
    s32 index;

    si (!p || !p->texturae || textura.ansa == ZEPHYRUM)
    {
        redde;
    }
    index = ansae_index(&p->ansae_texturarum, textura.ansa);
    si (index < 0)
    {
        _falsam_solutam(p, "textura bis soluta aut falsa");
        redde;
    }
    /* meta currens soluta: scriptor eius clauditur */
    si (   textura.ansa == p->currens_color
        || textura.ansa == p->currens_profunditas)
    {
        _scriptorem_claudere(p);
        p->color_currens        = nil;
        p->profundum_currens    = nil;
        p->currens_color        = ZEPHYRUM;
        p->currens_profunditas  = ZEPHYRUM;
        p->meta_valet           = FALSUM;
    }
    _texturam_tollere(p, index);
    (vacuum)ansae_solvere(&p->ansae_texturarum, textura.ansa);
}

interior MTLVertexFormat
_forma_attributi (
    i32 forma)
{
    commutatio (forma)
    {
        casus PICTRIX_FORMA_F32_II:
            redde MTLVertexFormatFloat2;
        casus PICTRIX_FORMA_F32_III:
            redde MTLVertexFormatFloat3;
        casus PICTRIX_FORMA_F32_IV:
            redde MTLVertexFormatFloat4;
        casus PICTRIX_FORMA_I8_IV_NORMA:
            redde MTLVertexFormatUChar4Normalized;
        ordinarius:
            redde MTLVertexFormatInvalid;
    }
}

interior b32
_descriptio_valet (
    constans PictrixApparatusDescriptio* d)
{
    i32 k;

    si (!d || !d->fons_metal
        || d->attributorum > PICTRIX_ATTRIBUTA_MAXIMA
        || (d->attributorum > ZEPHYRUM && d->gressus == ZEPHYRUM)
        || d->mixtio >= PICTRIX_MIXTIONES
        || d->profunditas >= PICTRIX_PROFUNDITATES
        || d->facies >= PICTRIX_FACIERUM)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < d->attributorum; k++)
    {
        si (_forma_attributi(d->attributa[k].forma)
                == MTLVertexFormatInvalid
            || d->attributa[k].offset >= (d->attributa[k].instantiae
                ? d->gressus_instantiae : d->gressus))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

/* forma verticum: attributum n-tum [[attribute(n)]], data verticum in
 * sede IV, data instantiarum in sede V */
interior MTLVertexDescriptor*
_formam_creare (
    constans PictrixApparatusDescriptio* d)
{
    MTLVertexDescriptor* forma;
                    b32  instantiae = FALSUM;
                    i32  k;

    si (d->attributorum == ZEPHYRUM)
    {
        redde nil;
    }
    forma = [[MTLVertexDescriptor alloc] init];
    per (k = ZEPHYRUM; k < d->attributorum; k++)
    {
        MTLVertexAttributeDescriptor* a =
            [[forma attributes] objectAtIndexedSubscript:k];

        [a setFormat:_forma_attributi(d->attributa[k].forma)];
        [a setOffset:(NSUInteger)d->attributa[k].offset];
        [a setBufferIndex:d->attributa[k].instantiae
            ? SEDES_INSTANTIAE : SEDES_VERTICUM];
        instantiae = instantiae || d->attributa[k].instantiae;
    }
    [[[forma layouts] objectAtIndexedSubscript:SEDES_VERTICUM]
        setStride:(NSUInteger)d->gressus];
    [[[forma layouts] objectAtIndexedSubscript:SEDES_VERTICUM]
        setStepFunction:MTLVertexStepFunctionPerVertex];
    si (instantiae)
    {
        [[[forma layouts] objectAtIndexedSubscript:SEDES_INSTANTIAE]
            setStride:(NSUInteger)d->gressus_instantiae];
        [[[forma layouts] objectAtIndexedSubscript:SEDES_INSTANTIAE]
            setStepFunction:MTLVertexStepFunctionPerInstance];
        [[[forma layouts] objectAtIndexedSubscript:SEDES_INSTANTIAE]
            setStepRate:I];
    }
    redde forma;
}

/* status apparatus pro forma metae data; primo usu creatur */
interior id<MTLRenderPipelineState>
_statum_apparatus (
               Pictrix* p,
             Apparatus* a,
    constans character* titulus,
                   i32  color,
                   b32  profundum)
{
    i32 z = profundum ? I : ZEPHYRUM;

    si (!a->status[color][z])
    {
        /* profunditas sola: umbrator pixelorum non currit - nisi
         * apparatus sine colore est (umbrator eius nihil reddit et
         * tantum excidit) */
        commentarius_incipere(p->notae.linea, "apparatum parare");
        a->status[color][z] = _statum_creare(p, titulus, a->vertices,
            !a->sola_profunditas
                && (color != COLOR_NULLUS || a->sine_colore)
                ? a->pixela : nil,
            a->forma, color, profundum, a->mixtio,
            a->sine_colore || a->sola_profunditas);
        commentarius_finire(p->notae.linea);
    }
    redde a->status[color][z];
}

PictrixApparatus
pictrix_apparatum_creare (
                                Pictrix* p,
    constans PictrixApparatusDescriptio* d)
{
    PictrixApparatus  apparatus;
           Apparatus* a;
                 s32  index;
                 b32  bene = FALSUM;

    apparatus.ansa = ZEPHYRUM;
    si (!p || !p->apparatus || !_adest(p, d ? d->titulus : NIHIL))
    {
        redde apparatus;
    }
    si (!_descriptio_valet(d))
    {
        _errorem(p, "descriptio apparatus prava",
            d ? d->titulus : NIHIL);
        redde apparatus;
    }
    apparatus.ansa = ansae_capere(&p->ansae_apparatuum, d->titulus);
    index          = ansae_index(&p->ansae_apparatuum, apparatus.ansa);
    si (index < 0)
    {
        _errorem(p, "tabula apparatuum plena", d->titulus);
        apparatus.ansa = ZEPHYRUM;
        redde apparatus;
    }
    a = &p->apparatus[index];
    memset(a, ZEPHYRUM, magnitudo(Apparatus));
    @autoreleasepool {
        id<MTLLibrary> bibliotheca = _umbratorem_vertere(p,
            d->fons_metal, d->titulus);

        si (bibliotheca)
        {
            a->vertices  =
                [bibliotheca newFunctionWithName:@"vertices"];
            a->pixela    = [bibliotheca newFunctionWithName:@"pixela"];
            [bibliotheca release];
            si (!a->vertices || !a->pixela
                || [a->vertices functionType] != MTLFunctionTypeVertex
                || [a->pixela functionType] != MTLFunctionTypeFragment)
            {
                _errorem(p, "umbrator introitum 'vertices' aut"
                    " 'pixela' non habet", d->titulus);
            }
            alioquin
            {
                a->forma               = _formam_creare(d);
                a->gressus             = d->gressus;
                a->gressus_instantiae  = d->gressus_instantiae;
                a->mixtio              = d->mixtio;
                a->profunditas         = d->profunditas;
                a->facies              = d->facies;
                a->sine_colore         = d->sine_colore;
                a->sola_profunditas    = d->sola_profunditas;
                /* status unus STATIM creatur, ut forma verticum
                 * prava hic negetur, non in pictione prima */
                bene = _statum_apparatus(p, a, d->titulus,
                    a->sine_colore ? COLOR_NULLUS : COLOR_RGBA16F,
                    VERUM) != nil;
            }
        }
    }
    si (!bene)
    {
        b32 in_quadro = p->in_quadro;

        /* nihil huius apparatus in mandatis est: statim solvitur */
        p->in_quadro = FALSUM;
        _apparatum_tollere(p, index);
        p->in_quadro = in_quadro;
        (vacuum)ansae_solvere(&p->ansae_apparatuum, apparatus.ansa);
        apparatus.ansa = ZEPHYRUM;
    }
    redde apparatus;
}

vacuum
pictrix_apparatum_solvere (
             Pictrix* p,
    PictrixApparatus  apparatus)
{
    s32 index;

    si (!p || !p->apparatus || apparatus.ansa == ZEPHYRUM)
    {
        redde;
    }
    index = ansae_index(&p->ansae_apparatuum, apparatus.ansa);
    si (index < 0)
    {
        _falsam_solutam(p, "apparatus bis solutus aut falsus");
        redde;
    }
    _apparatum_tollere(p, index);
    (vacuum)ansae_solvere(&p->ansae_apparatuum, apparatus.ansa);
}


/* ==================================================
 * Pictiones
 * ================================================== */

/* copia generis dati, aut nil cum errore; ansa ZEPHYRA: nil sine
 * errore si licet */
interior b32
_copiam_quaerere (
           Pictrix* p,
      PictrixCopia  copia,
               i32  genus,
               b32  necessaria,
     id<MTLBuffer>* res)
{
    s32 index;

    *res = nil;
    si (copia.ansa == ZEPHYRUM && !necessaria)
    {
        redde VERUM;
    }
    index = ansae_index(&p->ansae_copiarum, copia.ansa);
    si (index < 0)
    {
        _errorem(p, "pictio: copia non vivit", NIHIL);
        redde FALSUM;
    }
    si (p->copiae[index].genus != genus)
    {
        _errorem(p, "pictio: copia generis alieni",
            ansae_titulus(&p->ansae_copiarum, copia.ansa));
        redde FALSUM;
    }
    *res = p->copiae[index].res;
    redde VERUM;
}

/* quid pictio PRIOR EIUSDEM pictrix_pingere ligaverit: idem iterum non
 * ligatur (ut pictrix_windows.c). Quaeque vocatio a vacuo incipit:
 * scriptor inter vocationes novus esse potest */
nomen structura {
      constans Apparatus* apparatus;   /* NIHIL: nihil ligatum */
           id<MTLBuffer>  vertices;
           id<MTLBuffer>  instantiae;
           id<MTLBuffer>  trunci[PICTRIX_TRUNCI];
          id<MTLTexture>  texturae[PICTRIX_TEXTURAE_MAXIMAE];
                     i32  captores[PICTRIX_TEXTURAE_MAXIMAE];
         constans vacuum* propria;     /* pictionis: dum vocatio currit
                                        * vivunt */
                     i32  propria_mensura;
} Ligatura;

interior b32
_pictionem_pingere (
                   Pictrix* p,
    constans PictrixPictio* pictio,
                  Ligatura* prior)
{
                id<MTLTexture>  texturae[PICTRIX_TEXTURAE_MAXIMAE];
                 id<MTLBuffer>  trunci[PICTRIX_TRUNCI];
                 id<MTLBuffer>  vertices;
                 id<MTLBuffer>  instantiae;
                 id<MTLBuffer>  indices;
    id<MTLRenderPipelineState>  status;
                     Apparatus* a;
           constans character* titulus;
                           i32  instantiarum;
                           b32  nova;
                           s32  index;
                           i32  k;

    index = ansae_index(&p->ansae_apparatuum, pictio->apparatus.ansa);
    si (index < 0)
    {
        _errorem(p, "pictio: apparatus non vivit", NIHIL);
        redde FALSUM;
    }
    a        = &p->apparatus[index];
    titulus  = ansae_titulus(&p->ansae_apparatuum,
        pictio->apparatus.ansa);
    si (pictio->numerus == ZEPHYRUM
        || pictio->propria_mensura > PICTRIX_PROPRIA_MAXIMA
        || (pictio->propria_mensura > ZEPHYRUM && !pictio->propria))
    {
        _errorem(p, "pictio prava", titulus);
        redde FALSUM;
    }
    si (!_copiam_quaerere(p, pictio->vertices, PICTRIX_COPIA_VERTICUM,
            a->forma != nil, &vertices)
        || !_copiam_quaerere(p, pictio->indices,
            PICTRIX_COPIA_INDICUM, FALSUM, &indices)
        || !_copiam_quaerere(p, pictio->instantiae,
            PICTRIX_COPIA_VERTICUM, a->gressus_instantiae > ZEPHYRUM,
            &instantiae))
    {
        redde FALSUM;
    }
    instantiarum = pictio->instantiarum > ZEPHYRUM
        ? pictio->instantiarum : I;
    per (k = ZEPHYRUM; k < PICTRIX_TRUNCI; k++)
    {
        si (!_copiam_quaerere(p, pictio->trunci[k],
            PICTRIX_COPIA_PARAMETRORUM, FALSUM, &trunci[k]))
        {
            redde FALSUM;
        }
    }
    per (k = ZEPHYRUM; k < PICTRIX_TEXTURAE_MAXIMAE; k++)
    {
        texturae[k] = p->alba;
        si (pictio->captores[k] >= PICTRIX_CAPTORES)
        {
            _errorem(p, "pictio: captor ignotus", NIHIL);
            redde FALSUM;
        }
        si (pictio->texturae[k].ansa == ZEPHYRUM)
        {
            perge;
        }
        index = ansae_index(&p->ansae_texturarum,
            pictio->texturae[k].ansa);
        si (index < 0)
        {
            _errorem(p, "pictio: textura non vivit", NIHIL);
            redde FALSUM;
        }
        si (   pictio->texturae[k].ansa == p->currens_color
            || pictio->texturae[k].ansa == p->currens_profunditas)
        {
            _errorem(p, "pictio: metam currentem legit",
                ansae_titulus(&p->ansae_texturarum,
                    pictio->texturae[k].ansa));
            redde FALSUM;
        }
        texturae[k] = p->texturae[index].res;
    }
    /* status TOTUS valet, loci vacui quoque (regula III): quod prior
     * idem ligavit manet */
    nova = prior->apparatus != a;
    si (nova)
    {
        status = _statum_apparatus(p, a, titulus,
            p->color_currens ? p->currens_forma : COLOR_NULLUS,
            p->profundum_currens != nil);
        si (!status)
        {
            redde FALSUM;
        }
        [p->scriptor setRenderPipelineState:status];
        [p->scriptor setDepthStencilState:p->profunditates[
            p->profundum_currens ? a->profunditas
                : PICTRIX_PROFUNDITAS_NULLA]];
        /* facies anterior: ordo contra horas (ut glTF et
         * stereometria) */
        [p->scriptor setFrontFacingWinding:
            MTLWindingCounterClockwise];
        [p->scriptor setCullMode:a->facies == PICTRIX_FACIES_AMBAE
            ? MTLCullModeNone
            : a->facies == PICTRIX_FACIES_POSTERIOR ? MTLCullModeFront
            : MTLCullModeBack];
    }
    si (vertices && (nova || vertices != prior->vertices))
    {
        [p->scriptor setVertexBuffer:vertices offset:ZEPHYRUM
            atIndex:SEDES_VERTICUM];
        prior->vertices = vertices;
    }
    si (instantiae && (nova || instantiae != prior->instantiae))
    {
        [p->scriptor setVertexBuffer:instantiae offset:ZEPHYRUM
            atIndex:SEDES_INSTANTIAE];
        prior->instantiae = instantiae;
    }
    per (k = ZEPHYRUM; k < PICTRIX_TRUNCI; k++)
    {
        id<MTLBuffer> truncus = trunci[k] ? trunci[k] : p->nulla;

        si (nova || truncus != prior->trunci[k])
        {
            [p->scriptor setVertexBuffer:truncus offset:ZEPHYRUM
                atIndex:k];
            [p->scriptor setFragmentBuffer:truncus offset:ZEPHYRUM
                atIndex:k];
            prior->trunci[k] = truncus;
        }
    }
    si (   nova || pictio->propria_mensura != prior->propria_mensura
        || (pictio->propria != prior->propria
            && memcmp(pictio->propria, prior->propria,
                pictio->propria_mensura) != ZEPHYRUM))
    {
        si (pictio->propria_mensura > ZEPHYRUM)
        {
            [p->scriptor setVertexBytes:pictio->propria
                length:(NSUInteger)pictio->propria_mensura
                atIndex:PICTRIX_TRUNCI];
            [p->scriptor setFragmentBytes:pictio->propria
                length:(NSUInteger)pictio->propria_mensura
                atIndex:PICTRIX_TRUNCI];
        }
        alioquin
        {
            [p->scriptor setVertexBuffer:p->nulla offset:ZEPHYRUM
                atIndex:PICTRIX_TRUNCI];
            [p->scriptor setFragmentBuffer:p->nulla offset:ZEPHYRUM
                atIndex:PICTRIX_TRUNCI];
        }
        prior->propria          = pictio->propria;
        prior->propria_mensura  = pictio->propria_mensura;
    }
    per (k = ZEPHYRUM; k < PICTRIX_TEXTURAE_MAXIMAE; k++)
    {
        si (nova || texturae[k] != prior->texturae[k])
        {
            [p->scriptor setFragmentTexture:texturae[k] atIndex:k];
            prior->texturae[k] = texturae[k];
        }
        si (nova || pictio->captores[k] != prior->captores[k])
        {
            [p->scriptor setFragmentSamplerState:
                p->captores[pictio->captores[k]] atIndex:k];
            prior->captores[k] = pictio->captores[k];
        }
    }
    prior->apparatus = a;
    si (indices)
    {
        [p->scriptor drawIndexedPrimitives:MTLPrimitiveTypeTriangle
            indexCount:(NSUInteger)pictio->numerus
            indexType:MTLIndexTypeUInt32 indexBuffer:indices
            indexBufferOffset:(NSUInteger)pictio->primus
                * magnitudo(i32)
            instanceCount:(NSUInteger)instantiarum
            baseVertex:(NSInteger)pictio->basis
            baseInstance:(NSUInteger)pictio->instantia_prima];
    }
    alioquin
    {
        [p->scriptor drawPrimitives:MTLPrimitiveTypeTriangle
            vertexStart:(NSUInteger)pictio->primus
            vertexCount:(NSUInteger)pictio->numerus
            instanceCount:(NSUInteger)instantiarum
            baseInstance:(NSUInteger)pictio->instantia_prima];
    }
    redde VERUM;
}

i32
pictrix_pingere (
                   Pictrix* p,
    constans PictrixPictio* pictiones,
                       i32  numerus)
{
        MTLViewport visus;
    MTLScissorRect sectio;
               Ligatura prior;
               i32 pictae = ZEPHYRUM;
               i32 k;

    si (   !p || !p->meta || !pictiones || numerus == ZEPHYRUM
        || p->amissio != PICTRIX_AMISSIO_NULLA)
    {
        redde ZEPHYRUM;
    }
    si (!p->in_quadro)
    {
        _errorem(p, "pingere extra quadrum", NIHIL);
        redde ZEPHYRUM;
    }
    si (!p->meta_valet)
    {
        _errorem(p, "pingere sine meta valida", NIHIL);
        redde ZEPHYRUM;
    }
    @autoreleasepool {
        si (!_scriptorem_aperire(p))
        {
            _errorem(p, "scriptor aperiri non potest", NIHIL);
            redde ZEPHYRUM;
        }
        p->scriptor_usus = VERUM;
        sectio.x       = ZEPHYRUM;
        sectio.y       = ZEPHYRUM;
        sectio.width   = (NSUInteger)p->currens_latitudo;
        sectio.height  = (NSUInteger)p->currens_altitudo;
        si (p->visus_latitudo > ZEPHYRUM
            && p->visus_altitudo > ZEPHYRUM)
        {
            sectio.x       = (NSUInteger)p->visus_x;
            sectio.y       = (NSUInteger)p->visus_y;
            sectio.width   = (NSUInteger)p->visus_latitudo;
            sectio.height  = (NSUInteger)p->visus_altitudo;
        }
        visus.originX  = (double)sectio.x;
        visus.originY  = (double)sectio.y;
        visus.width    = (double)sectio.width;
        visus.height   = (double)sectio.height;
        visus.znear    = 0.0;
        visus.zfar     = 1.0;
        [p->scriptor setViewport:visus];
        [p->scriptor setScissorRect:sectio];
        memset(&prior, ZEPHYRUM, magnitudo(prior));
        per (k = ZEPHYRUM; k < numerus; k++)
        {
            si (_pictionem_pingere(p, &pictiones[k], &prior))
            {
                pictae++;
            }
        }
    }
    redde pictae;
}

vacuum
pictrix_visum_ponere (
    Pictrix* p,
        i32  x,
        i32  y,
        i32  latitudo,
        i32  altitudo)
{
    si (!p)
    {
        redde;
    }
    p->visus_latitudo  = ZEPHYRUM;
    p->visus_altitudo  = ZEPHYRUM;
    si (   latitudo == ZEPHYRUM || altitudo == ZEPHYRUM
        || x >= p->currens_latitudo || y >= p->currens_altitudo)
    {
        redde;
    }
    p->visus_x         = x;
    p->visus_y         = y;
    p->visus_latitudo  = latitudo > p->currens_latitudo - x
        ? p->currens_latitudo - x : latitudo;
    p->visus_altitudo  = altitudo > p->currens_altitudo - y
        ? p->currens_altitudo - y : altitudo;
}


/* ==================================================
 * Metae
 * ================================================== */

PictrixTextura
pictrix_metam_creare (
               Pictrix* p,
    constans character* titulus,
                   i32  latitudo,
                   i32  altitudo,
                   i32  forma)
{
    PictrixTextura  textura;
           Textura* t;
               s32  index;

    textura.ansa = ZEPHYRUM;
    si (!p || !p->texturae || !_adest(p, titulus))
    {
        redde textura;
    }
    si (   latitudo == ZEPHYRUM || altitudo == ZEPHYRUM
        || latitudo > 16384 || altitudo > 16384
        || (   forma != PICTRIX_META_RGBA8
            && forma != PICTRIX_META_RGBA16F
            && forma != PICTRIX_META_PROFUNDITAS))
    {
        _errorem(p, "meta prava", titulus);
        redde textura;
    }
    textura.ansa = ansae_capere(&p->ansae_texturarum, titulus);
    index        = ansae_index(&p->ansae_texturarum, textura.ansa);
    si (index < 0)
    {
        _errorem(p, "tabula texturarum plena", titulus);
        textura.ansa = ZEPHYRUM;
        redde textura;
    }
    t = &p->texturae[index];
    memset(t, ZEPHYRUM, magnitudo(Textura));
    @autoreleasepool {
        t->res = _texturam_metae(p,
            forma == PICTRIX_META_PROFUNDITAS
                ? MTLPixelFormatDepth32Float
                : forma == PICTRIX_META_RGBA16F
                    ? MTLPixelFormatRGBA16Float
                    : MTLPixelFormatRGBA8Unorm,
            latitudo, altitudo, FALSUM, titulus);
    }
    si (!t->res)
    {
        (vacuum)ansae_solvere(&p->ansae_texturarum, textura.ansa);
        _errorem(p, "meta creari non potest", titulus);
        textura.ansa = ZEPHYRUM;
        redde textura;
    }
    t->latitudo   = latitudo;
    t->altitudo   = altitudo;
    t->octeti     = latitudo * altitudo
        * (forma == PICTRIX_META_RGBA16F ? VIII : IV);
    t->profundum  = forma == PICTRIX_META_PROFUNDITAS;
    t->color      = forma == PICTRIX_META_PROFUNDITAS ? COLOR_NULLUS
        : forma == PICTRIX_META_RGBA16F ? COLOR_RGBA16F : COLOR_RGBA8;
    redde textura;
}

b32
pictrix_metam_ponere (
           Pictrix* p,
    PictrixTextura  color,
    PictrixTextura  profunditas,
      constans f32* purgatio,
               b32  profunditatem_purgare)
{
    Textura* tc = NIHIL;
    Textura* tp = NIHIL;
        s32  index;

    si (!p || !p->texturae)
    {
        redde FALSUM;
    }
    p->meta_valet = FALSUM;
    si (!p->in_quadro)
    {
        _errorem(p, "meta extra quadrum ponitur", NIHIL);
        redde FALSUM;
    }
    si (color.ansa != ZEPHYRUM)
    {
        index = ansae_index(&p->ansae_texturarum, color.ansa);
        si (index < 0 || p->texturae[index].color == COLOR_NULLUS)
        {
            _errorem(p, "meta coloris non vivit aut meta non est",
                NIHIL);
            redde FALSUM;
        }
        tc = &p->texturae[index];
    }
    si (profunditas.ansa != ZEPHYRUM)
    {
        index = ansae_index(&p->ansae_texturarum, profunditas.ansa);
        si (index < 0 || !p->texturae[index].profundum)
        {
            _errorem(p, "meta profunditatis non vivit aut"
                " profunditas non est", NIHIL);
            redde FALSUM;
        }
        tp = &p->texturae[index];
    }
    si (tc && tp && (   tc->latitudo != tp->latitudo
                     || tc->altitudo != tp->altitudo))
    {
        _errorem(p, "metae magnitudine differunt", NIHIL);
        redde FALSUM;
    }
    @autoreleasepool {
        si (!tc && !tp)
        {
            _metam_fenestrae(p);
        }
        alioquin
        {
            _scriptorem_claudere(p);
            p->color_currens        = tc ? tc->res : nil;
            p->profundum_currens    = tp ? tp->res : nil;
            p->currens_forma        = tc ? tc->color : COLOR_NULLUS;
            p->currens_latitudo     = tc ? tc->latitudo : tp->latitudo;
            p->currens_altitudo     = tc ? tc->altitudo : tp->altitudo;
            p->currens_color        = color.ansa;
            p->currens_profunditas  = profunditas.ansa;
            p->meta_valet           = VERUM;
            p->visus_latitudo       = ZEPHYRUM;
            p->visus_altitudo       = ZEPHYRUM;
        }
        si (!p->meta_valet)
        {
            redde FALSUM;
        }
        p->purgare_colorem = purgatio && p->color_currens;
        si (p->purgare_colorem)
        {
            p->purgatio[0] = purgatio[0];
            p->purgatio[1] = purgatio[1];
            p->purgatio[2] = purgatio[2];
            p->purgatio[3] = purgatio[3];
        }
        p->purgare_profundum = profunditatem_purgare
            && p->profundum_currens;
        /* scriptor STATIM aperitur: purgatio fit etiam si nulla
         * pictio sequitur */
        si (!_scriptorem_aperire(p))
        {
            p->meta_valet = FALSUM;
            redde FALSUM;
        }
    }
    redde VERUM;
}

i32
pictrix_solvendae (
    constans Pictrix* p)
{
    redde p ? p->solvendarum : ZEPHYRUM;
}

b32
pictrix_tabulae_locus (
            constans Pictrix* p,
    constans TabulaPixelorum* tabula,
                         i32  x,
                         i32  y,
                         i32  latitudo,
                         i32  altitudo,
                         i32* metae_x,
                         i32* metae_y,
                         i32* metae_latitudo,
                         i32* metae_altitudo)
{
    i32 dexter;
    i32 imus_margo;
    i32 area_x;
    i32 area_y;
    i32 area_latitudo;
    i32 area_altitudo;

    si (   !p || !tabula || !metae_x || !metae_y || !metae_latitudo
        || !metae_altitudo || p->latitudo == ZEPHYRUM
        || p->altitudo == ZEPHYRUM || tabula->latitudo == ZEPHYRUM
        || tabula->altitudo == ZEPHYRUM)
    {
        redde FALSUM;
    }
    _tabulae_aream(p, tabula, &area_x, &area_y, &area_latitudo,
        &area_altitudo);
    /* margines singuli feruntur, ne rectangula vicina hient */
    dexter      = area_x
        + (x + latitudo) * area_latitudo / (i32)tabula->latitudo;
    imus_margo  = area_y
        + (y + altitudo) * area_altitudo / (i32)tabula->altitudo;
    *metae_x         = area_x
        + x * area_latitudo / (i32)tabula->latitudo;
    *metae_y         = area_y
        + y * area_altitudo / (i32)tabula->altitudo;
    *metae_latitudo  = dexter - *metae_x;
    *metae_altitudo  = imus_margo - *metae_y;
    redde VERUM;
}

i32
pictrix_umbratores_versi (
    constans Pictrix* p)
{
    redde p ? p->umbratores_versi : ZEPHYRUM;
}

i32
pictrix_errores (
    constans Pictrix* p)
{
    redde p ? p->errores : ZEPHYRUM;
}

constans character*
pictrix_error_ultimus (
    constans Pictrix* p)
{
    redde p ? p->error : "";
}

i32
pictrix_res_vivae (
    constans Pictrix* p)
{
    si (!p || !p->copiae)
    {
        redde ZEPHYRUM;
    }
    redde ansae_vivae(&p->ansae_copiarum)
        + ansae_vivae(&p->ansae_texturarum)
        + ansae_vivae(&p->ansae_apparatuum);
}

i32
pictrix_rem_vivam_legere (
    constans Pictrix* p,
                 i32  numerus,
           character* meta,
                 i32  capacitas)
{
    constans character* genus    = "copia: ";
    constans character* titulus;
        constans Ansae* ansae;
                   i32  longitudo;
                   i32  reliquum;

    si (!p || !p->copiae || !meta || capacitas == ZEPHYRUM)
    {
        redde ZEPHYRUM;
    }
    meta[0] = '\0';
    ansae = &p->ansae_copiarum;
    si (numerus >= ansae_vivae(ansae))
    {
        numerus -= ansae_vivae(ansae);
        ansae    = &p->ansae_texturarum;
        genus    = "textura: ";
        si (numerus >= ansae_vivae(ansae))
        {
            numerus -= ansae_vivae(ansae);
            ansae    = &p->ansae_apparatuum;
            genus    = "apparatus: ";
        }
    }
    si (numerus >= ansae_vivae(ansae))
    {
        redde ZEPHYRUM;
    }
    titulus    = ansae_titulus(ansae, ansae_viva(ansae, numerus));
    longitudo  = (i32)strlen(genus);
    si (longitudo > capacitas - I)
    {
        longitudo = capacitas - I;
    }
    memcpy(meta, genus, longitudo);
    reliquum = (i32)strlen(titulus);
    si (reliquum > capacitas - I - longitudo)
    {
        reliquum = capacitas - I - longitudo;
    }
    memcpy(meta + longitudo, titulus, reliquum);
    meta[longitudo + reliquum] = '\0';
    redde longitudo + reliquum;
}


/* ==================================================
 * Horologia machinae
 * ==================================================
 *
 * Quisque scriptor (transitus Metal) initium graduum verticis et
 * finem graduum pixelorum in exemplari quadri notat; horologium
 * scriptores inter incipere et finire apertos complectitur. Exempla
 * leguntur cum mandata quadri perfecta sunt (initio quadri alicuius
 * sequentis). Tempora transituum se TEGERE possunt: machina vertices
 * transitus proximi iam vertit dum pixela prioris pingit.
 *
 * Olim horologium quodque tabulam mandatorum suam habuit
 * (GPUStartTime, GPUEndTime): mandata scissa quadrum ambulatoris
 * quarta parte tardius fecerunt, et raro metiri peius erat (quadrum
 * mensum CXXX ms haesit). */

vacuum
pictrix_horologium_incipere (
    Pictrix* p,
        i32  locus)
{
    si (!p || !p->in_quadro || locus >= PICTRIX_HOROLOGIA
        || p->horologium_apertum >= 0 || p->horologium_clausum[locus])
    {
        redde;      /* locus semel per quadrum */
    }
    /* scriptor qui nihil adhuc pinxit (meta modo posita) huius loci
     * est; qui pinxit clauditur, et proximus hic numeratur */
    si (p->scriptor && p->scriptor_usus)
    {
        _scriptorem_claudere(p);
    }
    p->horologii_prima = (s32)p->exempla
        - (p->scriptor && p->exempla >= II ? 2 : 0);
    p->horologii_submissio  = fenestra_tempus_obtinere_pulsus();
    p->horologium_apertum   = (s32)locus;
    commentarius_incipere(p->notae.linea,
        pictrix_notae_titulus(&p->notae, locus));
}

vacuum
pictrix_horologium_finire (
    Pictrix* p,
        i32  locus)
{
    si (!p || !p->in_quadro || p->horologium_apertum != (s32)locus)
    {
        redde;
    }
    _scriptorem_claudere(p);
    si (p->exemplar >= ZEPHYRUM && p->exempla < EXEMPLA_MAXIMA)
    {
        si ((s32)p->exempla > p->horologii_prima)
        {
            Exemplar* e = &p->exemplaria[p->exemplar];

            e->prima[locus]   = p->horologii_prima;
            e->ultima[locus]  = (s32)p->exempla - I;
            e->submissiones[locus]  = p->horologii_submissio;
            e->notatum              = commentarius_quadri_numerus(
                p->notae.commentarius);
        }
        alioquin
        {
            p->horologii_ms[locus] = 0.0;   /* nihil pictum */
        }
    }
    p->horologium_clausum[locus]  = VERUM;
    commentarius_finire(p->notae.linea);
    p->horologium_apertum         = -1;
}

vacuum
pictrix_horologium_nominare (
               Pictrix* p,
                   i32  locus,
    constans character* titulus)
{
    si (p)
    {
        pictrix_notae_nominare(&p->notae, locus, titulus);
    }
}

vacuum
pictrix_commentarium_ponere (
         Pictrix* p,
    Commentarius* commentarius)
{
    si (p)
    {
        pictrix_notae_ponere(&p->notae, commentarius);
    }
}

CommentariiLinea*
pictrix_commentarii_linea (
    constans Pictrix* p)
{
    redde p ? commentarius_linea_domini(p->notae.commentarius) : NIHIL;
}

f64
pictrix_horologium_ms (
    constans Pictrix* p,
                 i32  locus)
{
    redde p && locus < PICTRIX_HOROLOGIA ? p->horologii_ms[locus]
                                        : -1.0;
}
