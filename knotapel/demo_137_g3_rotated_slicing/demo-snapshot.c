/* demo-snapshot.c - GENERATUM (knotapel/archive.sh) - DO NOT EDIT
 *
 * knotapel/demo_137_g3_rotated_slicing/main.c frozen with its house-library closure as ONE file:
 * headers in dependency order, library sources with file-local
 * names renamed per file (#define/#undef), main.c last; '#line'
 * names each original file. Compile and run:
 *
 *   clang -std=c89 -pedantic -Wall -Wextra -Werror -Wconversion -Wsign-conversion -Wcast-qual -Wstrict-prototypes -Wmissing-prototypes -Wwrite-strings -Wno-long-long -Wno-overlength-strings -fbracket-depth=512 -O2 -g demo-snapshot.c -o demo-snapshot
 *
 * Commit (library closure clean): c2afc816244e149155b0fcb15a8baaa05aa375a5
 * Regenerate: ./knotapel/archive.sh knotapel/demo_137_g3_rotated_slicing/main.c
 * Verified: live build and snapshot gave byte-identical output.
 * Sources (git blob hashes):
 *   64068da453692e55d89f3395ecd9a0e9350cfa29  include/anulus.h
 *   6f9b7a043cebe2912c612139453b66fcb04770cb  include/chorda_aedificator.h
 *   7db315706b013efbb850928c78e1c13b0fb72362  include/chorda.h
 *   37b6fb1c16e76827120976705e418e11c89406a6  include/congruentia.h
 *   6923751114ce0d740717934d4f44e21567091453  include/contractio.h
 *   53645f652dd16a7a8c8ad79df9e2e70289ee5e52  include/fractio.h
 *   f45b10ad9c303c02d43655b950600fcdab8997bb  include/latina.h
 *   2c9cfe149f573c84785aeac9ff6114376960c870  include/magnus.h
 *   7e572ff53871833293550d16eee4eeeb43730a3e  include/piscina.h
 *   95f5c575951519ca8cee6170ec3a4519b284d0c4  include/polynomium.h
 *   a34b9f2536efa81a09cea36f9a9acba28fb4b2fc  include/postulata_posix.h
 *   91e1de36acad556015e29cef636227ac270a6d56  include/sors.h
 *   14c612270e785565b2aeb7b53850a9b905462060  include/xar.h
 *   9f20940b276fc89410cce3ddffdd62a77ac12a29  lib/anulus.c
 *   1f8798967dceee79dd3312824b401958eee0614c  lib/chorda_aedificator.c
 *   b8dc8a15959d126c48fe779c18a601669aa2966d  lib/chorda.c
 *   c446f3092b17cdca38b584886d86a5ca80856eac  lib/congruentia.c
 *   e33a407417b4ea0ee76b41a21ccd7e3dc128fa38  lib/contractio.c
 *   61ec3b3106345cce9ea64477aafe7d1072030be7  lib/fractio.c
 *   2e3114623de499eaa5c2164565b49c77b343a1e5  lib/magnus.c
 *   cc20bc97bf093c0f032a8aebd3f6231e9e160073  lib/piscina.c
 *   47516aa9c65133d8d802d03592c7ae03ce41dfb7  lib/polynomium.c
 *   a1a3bbc96bc609e89e4098ef95f770c5e10a3ea5  lib/sors.c
 *   6d5b9cc80ff8ae053cad83bc764a0c768e1ff523  lib/xar.c
 *   834151345ed82036ac15cd7303c0d6edbe66264c  knotapel/demo_137_g3_rotated_slicing/main.c (committed)
 */

#line 1 "include/postulata_posix.h"
/* postulata_posix.h - postulata platformae pro superficie POSIX
 *
 * SUTURA praeprocessoris pura: interfacies portabilis, mores
 * per-platformam. glibc sub -std=c89 declarationes POSIX CELAT nisi
 * macro probationis proprietatum ante caput systematis primum
 * definitur; Darwin et musl ordinarie permissivi sunt. Sine hoc
 * capite plagula quaeque POSIX-utens in Linux glibc cadit
 * (tcp_posix.c: XX errores ex radicibus IV celatis - mensuratum).
 *
 * CUR _DEFAULT_SOURCE: sonda Docker 2026-08-03 (glibc 2.35 gcc 11.4;
 * musl 1.2.5 gcc 13.2; VI plagulae x V variantes - acta in actis
 * tabularii 01KYTGNA36) mensuravit: _DEFAULT_SOURCE omnia
 * macro-sanabilia in AMBABUS libc sanat et in Darwin nihil agit.
 * Variantes strictae PEIORES sunt, non aequales: _XOPEN_SOURCE 700
 * et _POSIX_C_SOURCE usleep RE-CELANT (XPG7 sustulit). Decretum
 * 01KZ3RYZWK: caput unum, non definitiones per plagulam.
 *
 * LEX (codex examinis 85 custodit): hoc caput inclusio PRIMA
 * plagulae POSIX-utentis sit - ante caput proprium, ante latina.h.
 * features.h glibc copiam SEMEL figit, primo tactu capitis systematis
 * cuiuslibet; latina.h stddef.h trahit, ergo "prima" ad litteram.
 *
 * Nomen _DEFAULT_SOURCE classis reservatae est (C89 7.1.3) -
 * REFERIMUS interruptorem glibc documentatum, non coinamus (eadem
 * licentia qua externa systematis referuntur).
 */

#ifndef POSTULATA_POSIX_H
#define POSTULATA_POSIX_H

#define _DEFAULT_SOURCE 1

#endif /* POSTULATA_POSIX_H */
#line 1 "include/latina.h"
/* latina.h - Verba clavis C89 Latine reddita (lexicon domus) */
#ifndef LATINA_H
#define LATINA_H

#include <stddef.h>

#define character     char
#define brevis             short
#define integer         int
#define longus            long
#define fluitans        float
#define duplex            double

#define vacuum            void
#define signatus         signed
#define insignatus  unsigned
#define constans        const
#define volatilis        volatile
#define sponte            auto
#define registrum     register
#define staticus         static
#define    externus         extern

#define si                    if
#define alioquin        else
#define commutatio    switch
#define casus                case
#define ordinarius    default
#define per                    for
#define dum                 while
#define fac                 do
#define frange             break
#define perge             continue
#define salta                goto
#define redde                return

#define structura        struct
#define unio                 union
#define enumeratio     enum
#define nomen             typedef

#define magnitudo     sizeof

#define principale     main

#define NIHIL                NULL
#define VERUM             1
#define FALSUM             0

/* NUMERI ROMANI - GENERATUM ex numerus_romanus_scribere
 * (tools/latina_numeri.sh -scribere) - NE MANU MUTES; porta
 * 'generata' iudicat. Omnes ZEPHYRUM-MMMCMXCIX ordine: numerus
 * Romanus classicus ad MMMCMXCIX finit - maiores ut expressio
 * (vinculum ut '* M'): IV * M (4000), IV * MXXIV (4096); vide
 * numerus_romanus_exprimere. Omne numerale identificator
 * reservatus est: capita systematis ANTE latina.h includenda
 * (dns_util.h membra 'MD' et 'MX' habet). */
#define ZEPHYRUM         0
#define I                1
#define II               2
#define III              3
#define IV               4
#define V                5
#define VI               6
#define VII              7
#define VIII             8
#define IX               9
#define X                10
#define XI               11
#define XII              12
#define XIII             13
#define XIV              14
#define XV               15
#define XVI              16
#define XVII             17
#define XVIII            18
#define XIX              19
#define XX               20
#define XXI              21
#define XXII             22
#define XXIII            23
#define XXIV             24
#define XXV              25
#define XXVI             26
#define XXVII            27
#define XXVIII           28
#define XXIX             29
#define XXX              30
#define XXXI             31
#define XXXII            32
#define XXXIII           33
#define XXXIV            34
#define XXXV             35
#define XXXVI            36
#define XXXVII           37
#define XXXVIII          38
#define XXXIX            39
#define XL               40
#define XLI              41
#define XLII             42
#define XLIII            43
#define XLIV             44
#define XLV              45
#define XLVI             46
#define XLVII            47
#define XLVIII           48
#define XLIX             49
#define L                50
#define LI               51
#define LII              52
#define LIII             53
#define LIV              54
#define LV               55
#define LVI              56
#define LVII             57
#define LVIII            58
#define LIX              59
#define LX               60
#define LXI              61
#define LXII             62
#define LXIII            63
#define LXIV             64
#define LXV              65
#define LXVI             66
#define LXVII            67
#define LXVIII           68
#define LXIX             69
#define LXX              70
#define LXXI             71
#define LXXII            72
#define LXXIII           73
#define LXXIV            74
#define LXXV             75
#define LXXVI            76
#define LXXVII           77
#define LXXVIII          78
#define LXXIX            79
#define LXXX             80
#define LXXXI            81
#define LXXXII           82
#define LXXXIII          83
#define LXXXIV           84
#define LXXXV            85
#define LXXXVI           86
#define LXXXVII          87
#define LXXXVIII         88
#define LXXXIX           89
#define XC               90
#define XCI              91
#define XCII             92
#define XCIII            93
#define XCIV             94
#define XCV              95
#define XCVI             96
#define XCVII            97
#define XCVIII           98
#define XCIX             99
#define C                100
#define CI               101
#define CII              102
#define CIII             103
#define CIV              104
#define CV               105
#define CVI              106
#define CVII             107
#define CVIII            108
#define CIX              109
#define CX               110
#define CXI              111
#define CXII             112
#define CXIII            113
#define CXIV             114
#define CXV              115
#define CXVI             116
#define CXVII            117
#define CXVIII           118
#define CXIX             119
#define CXX              120
#define CXXI             121
#define CXXII            122
#define CXXIII           123
#define CXXIV            124
#define CXXV             125
#define CXXVI            126
#define CXXVII           127
#define CXXVIII          128
#define CXXIX            129
#define CXXX             130
#define CXXXI            131
#define CXXXII           132
#define CXXXIII          133
#define CXXXIV           134
#define CXXXV            135
#define CXXXVI           136
#define CXXXVII          137
#define CXXXVIII         138
#define CXXXIX           139
#define CXL              140
#define CXLI             141
#define CXLII            142
#define CXLIII           143
#define CXLIV            144
#define CXLV             145
#define CXLVI            146
#define CXLVII           147
#define CXLVIII          148
#define CXLIX            149
#define CL               150
#define CLI              151
#define CLII             152
#define CLIII            153
#define CLIV             154
#define CLV              155
#define CLVI             156
#define CLVII            157
#define CLVIII           158
#define CLIX             159
#define CLX              160
#define CLXI             161
#define CLXII            162
#define CLXIII           163
#define CLXIV            164
#define CLXV             165
#define CLXVI            166
#define CLXVII           167
#define CLXVIII          168
#define CLXIX            169
#define CLXX             170
#define CLXXI            171
#define CLXXII           172
#define CLXXIII          173
#define CLXXIV           174
#define CLXXV            175
#define CLXXVI           176
#define CLXXVII          177
#define CLXXVIII         178
#define CLXXIX           179
#define CLXXX            180
#define CLXXXI           181
#define CLXXXII          182
#define CLXXXIII         183
#define CLXXXIV          184
#define CLXXXV           185
#define CLXXXVI          186
#define CLXXXVII         187
#define CLXXXVIII        188
#define CLXXXIX          189
#define CXC              190
#define CXCI             191
#define CXCII            192
#define CXCIII           193
#define CXCIV            194
#define CXCV             195
#define CXCVI            196
#define CXCVII           197
#define CXCVIII          198
#define CXCIX            199
#define CC               200
#define CCI              201
#define CCII             202
#define CCIII            203
#define CCIV             204
#define CCV              205
#define CCVI             206
#define CCVII            207
#define CCVIII           208
#define CCIX             209
#define CCX              210
#define CCXI             211
#define CCXII            212
#define CCXIII           213
#define CCXIV            214
#define CCXV             215
#define CCXVI            216
#define CCXVII           217
#define CCXVIII          218
#define CCXIX            219
#define CCXX             220
#define CCXXI            221
#define CCXXII           222
#define CCXXIII          223
#define CCXXIV           224
#define CCXXV            225
#define CCXXVI           226
#define CCXXVII          227
#define CCXXVIII         228
#define CCXXIX           229
#define CCXXX            230
#define CCXXXI           231
#define CCXXXII          232
#define CCXXXIII         233
#define CCXXXIV          234
#define CCXXXV           235
#define CCXXXVI          236
#define CCXXXVII         237
#define CCXXXVIII        238
#define CCXXXIX          239
#define CCXL             240
#define CCXLI            241
#define CCXLII           242
#define CCXLIII          243
#define CCXLIV           244
#define CCXLV            245
#define CCXLVI           246
#define CCXLVII          247
#define CCXLVIII         248
#define CCXLIX           249
#define CCL              250
#define CCLI             251
#define CCLII            252
#define CCLIII           253
#define CCLIV            254
#define CCLV             255
#define CCLVI            256
#define CCLVII           257
#define CCLVIII          258
#define CCLIX            259
#define CCLX             260
#define CCLXI            261
#define CCLXII           262
#define CCLXIII          263
#define CCLXIV           264
#define CCLXV            265
#define CCLXVI           266
#define CCLXVII          267
#define CCLXVIII         268
#define CCLXIX           269
#define CCLXX            270
#define CCLXXI           271
#define CCLXXII          272
#define CCLXXIII         273
#define CCLXXIV          274
#define CCLXXV           275
#define CCLXXVI          276
#define CCLXXVII         277
#define CCLXXVIII        278
#define CCLXXIX          279
#define CCLXXX           280
#define CCLXXXI          281
#define CCLXXXII         282
#define CCLXXXIII        283
#define CCLXXXIV         284
#define CCLXXXV          285
#define CCLXXXVI         286
#define CCLXXXVII        287
#define CCLXXXVIII       288
#define CCLXXXIX         289
#define CCXC             290
#define CCXCI            291
#define CCXCII           292
#define CCXCIII          293
#define CCXCIV           294
#define CCXCV            295
#define CCXCVI           296
#define CCXCVII          297
#define CCXCVIII         298
#define CCXCIX           299
#define CCC              300
#define CCCI             301
#define CCCII            302
#define CCCIII           303
#define CCCIV            304
#define CCCV             305
#define CCCVI            306
#define CCCVII           307
#define CCCVIII          308
#define CCCIX            309
#define CCCX             310
#define CCCXI            311
#define CCCXII           312
#define CCCXIII          313
#define CCCXIV           314
#define CCCXV            315
#define CCCXVI           316
#define CCCXVII          317
#define CCCXVIII         318
#define CCCXIX           319
#define CCCXX            320
#define CCCXXI           321
#define CCCXXII          322
#define CCCXXIII         323
#define CCCXXIV          324
#define CCCXXV           325
#define CCCXXVI          326
#define CCCXXVII         327
#define CCCXXVIII        328
#define CCCXXIX          329
#define CCCXXX           330
#define CCCXXXI          331
#define CCCXXXII         332
#define CCCXXXIII        333
#define CCCXXXIV         334
#define CCCXXXV          335
#define CCCXXXVI         336
#define CCCXXXVII        337
#define CCCXXXVIII       338
#define CCCXXXIX         339
#define CCCXL            340
#define CCCXLI           341
#define CCCXLII          342
#define CCCXLIII         343
#define CCCXLIV          344
#define CCCXLV           345
#define CCCXLVI          346
#define CCCXLVII         347
#define CCCXLVIII        348
#define CCCXLIX          349
#define CCCL             350
#define CCCLI            351
#define CCCLII           352
#define CCCLIII          353
#define CCCLIV           354
#define CCCLV            355
#define CCCLVI           356
#define CCCLVII          357
#define CCCLVIII         358
#define CCCLIX           359
#define CCCLX            360
#define CCCLXI           361
#define CCCLXII          362
#define CCCLXIII         363
#define CCCLXIV          364
#define CCCLXV           365
#define CCCLXVI          366
#define CCCLXVII         367
#define CCCLXVIII        368
#define CCCLXIX          369
#define CCCLXX           370
#define CCCLXXI          371
#define CCCLXXII         372
#define CCCLXXIII        373
#define CCCLXXIV         374
#define CCCLXXV          375
#define CCCLXXVI         376
#define CCCLXXVII        377
#define CCCLXXVIII       378
#define CCCLXXIX         379
#define CCCLXXX          380
#define CCCLXXXI         381
#define CCCLXXXII        382
#define CCCLXXXIII       383
#define CCCLXXXIV        384
#define CCCLXXXV         385
#define CCCLXXXVI        386
#define CCCLXXXVII       387
#define CCCLXXXVIII      388
#define CCCLXXXIX        389
#define CCCXC            390
#define CCCXCI           391
#define CCCXCII          392
#define CCCXCIII         393
#define CCCXCIV          394
#define CCCXCV           395
#define CCCXCVI          396
#define CCCXCVII         397
#define CCCXCVIII        398
#define CCCXCIX          399
#define CD               400
#define CDI              401
#define CDII             402
#define CDIII            403
#define CDIV             404
#define CDV              405
#define CDVI             406
#define CDVII            407
#define CDVIII           408
#define CDIX             409
#define CDX              410
#define CDXI             411
#define CDXII            412
#define CDXIII           413
#define CDXIV            414
#define CDXV             415
#define CDXVI            416
#define CDXVII           417
#define CDXVIII          418
#define CDXIX            419
#define CDXX             420
#define CDXXI            421
#define CDXXII           422
#define CDXXIII          423
#define CDXXIV           424
#define CDXXV            425
#define CDXXVI           426
#define CDXXVII          427
#define CDXXVIII         428
#define CDXXIX           429
#define CDXXX            430
#define CDXXXI           431
#define CDXXXII          432
#define CDXXXIII         433
#define CDXXXIV          434
#define CDXXXV           435
#define CDXXXVI          436
#define CDXXXVII         437
#define CDXXXVIII        438
#define CDXXXIX          439
#define CDXL             440
#define CDXLI            441
#define CDXLII           442
#define CDXLIII          443
#define CDXLIV           444
#define CDXLV            445
#define CDXLVI           446
#define CDXLVII          447
#define CDXLVIII         448
#define CDXLIX           449
#define CDL              450
#define CDLI             451
#define CDLII            452
#define CDLIII           453
#define CDLIV            454
#define CDLV             455
#define CDLVI            456
#define CDLVII           457
#define CDLVIII          458
#define CDLIX            459
#define CDLX             460
#define CDLXI            461
#define CDLXII           462
#define CDLXIII          463
#define CDLXIV           464
#define CDLXV            465
#define CDLXVI           466
#define CDLXVII          467
#define CDLXVIII         468
#define CDLXIX           469
#define CDLXX            470
#define CDLXXI           471
#define CDLXXII          472
#define CDLXXIII         473
#define CDLXXIV          474
#define CDLXXV           475
#define CDLXXVI          476
#define CDLXXVII         477
#define CDLXXVIII        478
#define CDLXXIX          479
#define CDLXXX           480
#define CDLXXXI          481
#define CDLXXXII         482
#define CDLXXXIII        483
#define CDLXXXIV         484
#define CDLXXXV          485
#define CDLXXXVI         486
#define CDLXXXVII        487
#define CDLXXXVIII       488
#define CDLXXXIX         489
#define CDXC             490
#define CDXCI            491
#define CDXCII           492
#define CDXCIII          493
#define CDXCIV           494
#define CDXCV            495
#define CDXCVI           496
#define CDXCVII          497
#define CDXCVIII         498
#define CDXCIX           499
#define D                500
#define DI               501
#define DII              502
#define DIII             503
#define DIV              504
#define DV               505
#define DVI              506
#define DVII             507
#define DVIII            508
#define DIX              509
#define DX               510
#define DXI              511
#define DXII             512
#define DXIII            513
#define DXIV             514
#define DXV              515
#define DXVI             516
#define DXVII            517
#define DXVIII           518
#define DXIX             519
#define DXX              520
#define DXXI             521
#define DXXII            522
#define DXXIII           523
#define DXXIV            524
#define DXXV             525
#define DXXVI            526
#define DXXVII           527
#define DXXVIII          528
#define DXXIX            529
#define DXXX             530
#define DXXXI            531
#define DXXXII           532
#define DXXXIII          533
#define DXXXIV           534
#define DXXXV            535
#define DXXXVI           536
#define DXXXVII          537
#define DXXXVIII         538
#define DXXXIX           539
#define DXL              540
#define DXLI             541
#define DXLII            542
#define DXLIII           543
#define DXLIV            544
#define DXLV             545
#define DXLVI            546
#define DXLVII           547
#define DXLVIII          548
#define DXLIX            549
#define DL               550
#define DLI              551
#define DLII             552
#define DLIII            553
#define DLIV             554
#define DLV              555
#define DLVI             556
#define DLVII            557
#define DLVIII           558
#define DLIX             559
#define DLX              560
#define DLXI             561
#define DLXII            562
#define DLXIII           563
#define DLXIV            564
#define DLXV             565
#define DLXVI            566
#define DLXVII           567
#define DLXVIII          568
#define DLXIX            569
#define DLXX             570
#define DLXXI            571
#define DLXXII           572
#define DLXXIII          573
#define DLXXIV           574
#define DLXXV            575
#define DLXXVI           576
#define DLXXVII          577
#define DLXXVIII         578
#define DLXXIX           579
#define DLXXX            580
#define DLXXXI           581
#define DLXXXII          582
#define DLXXXIII         583
#define DLXXXIV          584
#define DLXXXV           585
#define DLXXXVI          586
#define DLXXXVII         587
#define DLXXXVIII        588
#define DLXXXIX          589
#define DXC              590
#define DXCI             591
#define DXCII            592
#define DXCIII           593
#define DXCIV            594
#define DXCV             595
#define DXCVI            596
#define DXCVII           597
#define DXCVIII          598
#define DXCIX            599
#define DC               600
#define DCI              601
#define DCII             602
#define DCIII            603
#define DCIV             604
#define DCV              605
#define DCVI             606
#define DCVII            607
#define DCVIII           608
#define DCIX             609
#define DCX              610
#define DCXI             611
#define DCXII            612
#define DCXIII           613
#define DCXIV            614
#define DCXV             615
#define DCXVI            616
#define DCXVII           617
#define DCXVIII          618
#define DCXIX            619
#define DCXX             620
#define DCXXI            621
#define DCXXII           622
#define DCXXIII          623
#define DCXXIV           624
#define DCXXV            625
#define DCXXVI           626
#define DCXXVII          627
#define DCXXVIII         628
#define DCXXIX           629
#define DCXXX            630
#define DCXXXI           631
#define DCXXXII          632
#define DCXXXIII         633
#define DCXXXIV          634
#define DCXXXV           635
#define DCXXXVI          636
#define DCXXXVII         637
#define DCXXXVIII        638
#define DCXXXIX          639
#define DCXL             640
#define DCXLI            641
#define DCXLII           642
#define DCXLIII          643
#define DCXLIV           644
#define DCXLV            645
#define DCXLVI           646
#define DCXLVII          647
#define DCXLVIII         648
#define DCXLIX           649
#define DCL              650
#define DCLI             651
#define DCLII            652
#define DCLIII           653
#define DCLIV            654
#define DCLV             655
#define DCLVI            656
#define DCLVII           657
#define DCLVIII          658
#define DCLIX            659
#define DCLX             660
#define DCLXI            661
#define DCLXII           662
#define DCLXIII          663
#define DCLXIV           664
#define DCLXV            665
#define DCLXVI           666
#define DCLXVII          667
#define DCLXVIII         668
#define DCLXIX           669
#define DCLXX            670
#define DCLXXI           671
#define DCLXXII          672
#define DCLXXIII         673
#define DCLXXIV          674
#define DCLXXV           675
#define DCLXXVI          676
#define DCLXXVII         677
#define DCLXXVIII        678
#define DCLXXIX          679
#define DCLXXX           680
#define DCLXXXI          681
#define DCLXXXII         682
#define DCLXXXIII        683
#define DCLXXXIV         684
#define DCLXXXV          685
#define DCLXXXVI         686
#define DCLXXXVII        687
#define DCLXXXVIII       688
#define DCLXXXIX         689
#define DCXC             690
#define DCXCI            691
#define DCXCII           692
#define DCXCIII          693
#define DCXCIV           694
#define DCXCV            695
#define DCXCVI           696
#define DCXCVII          697
#define DCXCVIII         698
#define DCXCIX           699
#define DCC              700
#define DCCI             701
#define DCCII            702
#define DCCIII           703
#define DCCIV            704
#define DCCV             705
#define DCCVI            706
#define DCCVII           707
#define DCCVIII          708
#define DCCIX            709
#define DCCX             710
#define DCCXI            711
#define DCCXII           712
#define DCCXIII          713
#define DCCXIV           714
#define DCCXV            715
#define DCCXVI           716
#define DCCXVII          717
#define DCCXVIII         718
#define DCCXIX           719
#define DCCXX            720
#define DCCXXI           721
#define DCCXXII          722
#define DCCXXIII         723
#define DCCXXIV          724
#define DCCXXV           725
#define DCCXXVI          726
#define DCCXXVII         727
#define DCCXXVIII        728
#define DCCXXIX          729
#define DCCXXX           730
#define DCCXXXI          731
#define DCCXXXII         732
#define DCCXXXIII        733
#define DCCXXXIV         734
#define DCCXXXV          735
#define DCCXXXVI         736
#define DCCXXXVII        737
#define DCCXXXVIII       738
#define DCCXXXIX         739
#define DCCXL            740
#define DCCXLI           741
#define DCCXLII          742
#define DCCXLIII         743
#define DCCXLIV          744
#define DCCXLV           745
#define DCCXLVI          746
#define DCCXLVII         747
#define DCCXLVIII        748
#define DCCXLIX          749
#define DCCL             750
#define DCCLI            751
#define DCCLII           752
#define DCCLIII          753
#define DCCLIV           754
#define DCCLV            755
#define DCCLVI           756
#define DCCLVII          757
#define DCCLVIII         758
#define DCCLIX           759
#define DCCLX            760
#define DCCLXI           761
#define DCCLXII          762
#define DCCLXIII         763
#define DCCLXIV          764
#define DCCLXV           765
#define DCCLXVI          766
#define DCCLXVII         767
#define DCCLXVIII        768
#define DCCLXIX          769
#define DCCLXX           770
#define DCCLXXI          771
#define DCCLXXII         772
#define DCCLXXIII        773
#define DCCLXXIV         774
#define DCCLXXV          775
#define DCCLXXVI         776
#define DCCLXXVII        777
#define DCCLXXVIII       778
#define DCCLXXIX         779
#define DCCLXXX          780
#define DCCLXXXI         781
#define DCCLXXXII        782
#define DCCLXXXIII       783
#define DCCLXXXIV        784
#define DCCLXXXV         785
#define DCCLXXXVI        786
#define DCCLXXXVII       787
#define DCCLXXXVIII      788
#define DCCLXXXIX        789
#define DCCXC            790
#define DCCXCI           791
#define DCCXCII          792
#define DCCXCIII         793
#define DCCXCIV          794
#define DCCXCV           795
#define DCCXCVI          796
#define DCCXCVII         797
#define DCCXCVIII        798
#define DCCXCIX          799
#define DCCC             800
#define DCCCI            801
#define DCCCII           802
#define DCCCIII          803
#define DCCCIV           804
#define DCCCV            805
#define DCCCVI           806
#define DCCCVII          807
#define DCCCVIII         808
#define DCCCIX           809
#define DCCCX            810
#define DCCCXI           811
#define DCCCXII          812
#define DCCCXIII         813
#define DCCCXIV          814
#define DCCCXV           815
#define DCCCXVI          816
#define DCCCXVII         817
#define DCCCXVIII        818
#define DCCCXIX          819
#define DCCCXX           820
#define DCCCXXI          821
#define DCCCXXII         822
#define DCCCXXIII        823
#define DCCCXXIV         824
#define DCCCXXV          825
#define DCCCXXVI         826
#define DCCCXXVII        827
#define DCCCXXVIII       828
#define DCCCXXIX         829
#define DCCCXXX          830
#define DCCCXXXI         831
#define DCCCXXXII        832
#define DCCCXXXIII       833
#define DCCCXXXIV        834
#define DCCCXXXV         835
#define DCCCXXXVI        836
#define DCCCXXXVII       837
#define DCCCXXXVIII      838
#define DCCCXXXIX        839
#define DCCCXL           840
#define DCCCXLI          841
#define DCCCXLII         842
#define DCCCXLIII        843
#define DCCCXLIV         844
#define DCCCXLV          845
#define DCCCXLVI         846
#define DCCCXLVII        847
#define DCCCXLVIII       848
#define DCCCXLIX         849
#define DCCCL            850
#define DCCCLI           851
#define DCCCLII          852
#define DCCCLIII         853
#define DCCCLIV          854
#define DCCCLV           855
#define DCCCLVI          856
#define DCCCLVII         857
#define DCCCLVIII        858
#define DCCCLIX          859
#define DCCCLX           860
#define DCCCLXI          861
#define DCCCLXII         862
#define DCCCLXIII        863
#define DCCCLXIV         864
#define DCCCLXV          865
#define DCCCLXVI         866
#define DCCCLXVII        867
#define DCCCLXVIII       868
#define DCCCLXIX         869
#define DCCCLXX          870
#define DCCCLXXI         871
#define DCCCLXXII        872
#define DCCCLXXIII       873
#define DCCCLXXIV        874
#define DCCCLXXV         875
#define DCCCLXXVI        876
#define DCCCLXXVII       877
#define DCCCLXXVIII      878
#define DCCCLXXIX        879
#define DCCCLXXX         880
#define DCCCLXXXI        881
#define DCCCLXXXII       882
#define DCCCLXXXIII      883
#define DCCCLXXXIV       884
#define DCCCLXXXV        885
#define DCCCLXXXVI       886
#define DCCCLXXXVII      887
#define DCCCLXXXVIII     888
#define DCCCLXXXIX       889
#define DCCCXC           890
#define DCCCXCI          891
#define DCCCXCII         892
#define DCCCXCIII        893
#define DCCCXCIV         894
#define DCCCXCV          895
#define DCCCXCVI         896
#define DCCCXCVII        897
#define DCCCXCVIII       898
#define DCCCXCIX         899
#define CM               900
#define CMI              901
#define CMII             902
#define CMIII            903
#define CMIV             904
#define CMV              905
#define CMVI             906
#define CMVII            907
#define CMVIII           908
#define CMIX             909
#define CMX              910
#define CMXI             911
#define CMXII            912
#define CMXIII           913
#define CMXIV            914
#define CMXV             915
#define CMXVI            916
#define CMXVII           917
#define CMXVIII          918
#define CMXIX            919
#define CMXX             920
#define CMXXI            921
#define CMXXII           922
#define CMXXIII          923
#define CMXXIV           924
#define CMXXV            925
#define CMXXVI           926
#define CMXXVII          927
#define CMXXVIII         928
#define CMXXIX           929
#define CMXXX            930
#define CMXXXI           931
#define CMXXXII          932
#define CMXXXIII         933
#define CMXXXIV          934
#define CMXXXV           935
#define CMXXXVI          936
#define CMXXXVII         937
#define CMXXXVIII        938
#define CMXXXIX          939
#define CMXL             940
#define CMXLI            941
#define CMXLII           942
#define CMXLIII          943
#define CMXLIV           944
#define CMXLV            945
#define CMXLVI           946
#define CMXLVII          947
#define CMXLVIII         948
#define CMXLIX           949
#define CML              950
#define CMLI             951
#define CMLII            952
#define CMLIII           953
#define CMLIV            954
#define CMLV             955
#define CMLVI            956
#define CMLVII           957
#define CMLVIII          958
#define CMLIX            959
#define CMLX             960
#define CMLXI            961
#define CMLXII           962
#define CMLXIII          963
#define CMLXIV           964
#define CMLXV            965
#define CMLXVI           966
#define CMLXVII          967
#define CMLXVIII         968
#define CMLXIX           969
#define CMLXX            970
#define CMLXXI           971
#define CMLXXII          972
#define CMLXXIII         973
#define CMLXXIV          974
#define CMLXXV           975
#define CMLXXVI          976
#define CMLXXVII         977
#define CMLXXVIII        978
#define CMLXXIX          979
#define CMLXXX           980
#define CMLXXXI          981
#define CMLXXXII         982
#define CMLXXXIII        983
#define CMLXXXIV         984
#define CMLXXXV          985
#define CMLXXXVI         986
#define CMLXXXVII        987
#define CMLXXXVIII       988
#define CMLXXXIX         989
#define CMXC             990
#define CMXCI            991
#define CMXCII           992
#define CMXCIII          993
#define CMXCIV           994
#define CMXCV            995
#define CMXCVI           996
#define CMXCVII          997
#define CMXCVIII         998
#define CMXCIX           999
#define M                1000
#define MI               1001
#define MII              1002
#define MIII             1003
#define MIV              1004
#define MV               1005
#define MVI              1006
#define MVII             1007
#define MVIII            1008
#define MIX              1009
#define MX               1010
#define MXI              1011
#define MXII             1012
#define MXIII            1013
#define MXIV             1014
#define MXV              1015
#define MXVI             1016
#define MXVII            1017
#define MXVIII           1018
#define MXIX             1019
#define MXX              1020
#define MXXI             1021
#define MXXII            1022
#define MXXIII           1023
#define MXXIV            1024
#define MXXV             1025
#define MXXVI            1026
#define MXXVII           1027
#define MXXVIII          1028
#define MXXIX            1029
#define MXXX             1030
#define MXXXI            1031
#define MXXXII           1032
#define MXXXIII          1033
#define MXXXIV           1034
#define MXXXV            1035
#define MXXXVI           1036
#define MXXXVII          1037
#define MXXXVIII         1038
#define MXXXIX           1039
#define MXL              1040
#define MXLI             1041
#define MXLII            1042
#define MXLIII           1043
#define MXLIV            1044
#define MXLV             1045
#define MXLVI            1046
#define MXLVII           1047
#define MXLVIII          1048
#define MXLIX            1049
#define ML               1050
#define MLI              1051
#define MLII             1052
#define MLIII            1053
#define MLIV             1054
#define MLV              1055
#define MLVI             1056
#define MLVII            1057
#define MLVIII           1058
#define MLIX             1059
#define MLX              1060
#define MLXI             1061
#define MLXII            1062
#define MLXIII           1063
#define MLXIV            1064
#define MLXV             1065
#define MLXVI            1066
#define MLXVII           1067
#define MLXVIII          1068
#define MLXIX            1069
#define MLXX             1070
#define MLXXI            1071
#define MLXXII           1072
#define MLXXIII          1073
#define MLXXIV           1074
#define MLXXV            1075
#define MLXXVI           1076
#define MLXXVII          1077
#define MLXXVIII         1078
#define MLXXIX           1079
#define MLXXX            1080
#define MLXXXI           1081
#define MLXXXII          1082
#define MLXXXIII         1083
#define MLXXXIV          1084
#define MLXXXV           1085
#define MLXXXVI          1086
#define MLXXXVII         1087
#define MLXXXVIII        1088
#define MLXXXIX          1089
#define MXC              1090
#define MXCI             1091
#define MXCII            1092
#define MXCIII           1093
#define MXCIV            1094
#define MXCV             1095
#define MXCVI            1096
#define MXCVII           1097
#define MXCVIII          1098
#define MXCIX            1099
#define MC               1100
#define MCI              1101
#define MCII             1102
#define MCIII            1103
#define MCIV             1104
#define MCV              1105
#define MCVI             1106
#define MCVII            1107
#define MCVIII           1108
#define MCIX             1109
#define MCX              1110
#define MCXI             1111
#define MCXII            1112
#define MCXIII           1113
#define MCXIV            1114
#define MCXV             1115
#define MCXVI            1116
#define MCXVII           1117
#define MCXVIII          1118
#define MCXIX            1119
#define MCXX             1120
#define MCXXI            1121
#define MCXXII           1122
#define MCXXIII          1123
#define MCXXIV           1124
#define MCXXV            1125
#define MCXXVI           1126
#define MCXXVII          1127
#define MCXXVIII         1128
#define MCXXIX           1129
#define MCXXX            1130
#define MCXXXI           1131
#define MCXXXII          1132
#define MCXXXIII         1133
#define MCXXXIV          1134
#define MCXXXV           1135
#define MCXXXVI          1136
#define MCXXXVII         1137
#define MCXXXVIII        1138
#define MCXXXIX          1139
#define MCXL             1140
#define MCXLI            1141
#define MCXLII           1142
#define MCXLIII          1143
#define MCXLIV           1144
#define MCXLV            1145
#define MCXLVI           1146
#define MCXLVII          1147
#define MCXLVIII         1148
#define MCXLIX           1149
#define MCL              1150
#define MCLI             1151
#define MCLII            1152
#define MCLIII           1153
#define MCLIV            1154
#define MCLV             1155
#define MCLVI            1156
#define MCLVII           1157
#define MCLVIII          1158
#define MCLIX            1159
#define MCLX             1160
#define MCLXI            1161
#define MCLXII           1162
#define MCLXIII          1163
#define MCLXIV           1164
#define MCLXV            1165
#define MCLXVI           1166
#define MCLXVII          1167
#define MCLXVIII         1168
#define MCLXIX           1169
#define MCLXX            1170
#define MCLXXI           1171
#define MCLXXII          1172
#define MCLXXIII         1173
#define MCLXXIV          1174
#define MCLXXV           1175
#define MCLXXVI          1176
#define MCLXXVII         1177
#define MCLXXVIII        1178
#define MCLXXIX          1179
#define MCLXXX           1180
#define MCLXXXI          1181
#define MCLXXXII         1182
#define MCLXXXIII        1183
#define MCLXXXIV         1184
#define MCLXXXV          1185
#define MCLXXXVI         1186
#define MCLXXXVII        1187
#define MCLXXXVIII       1188
#define MCLXXXIX         1189
#define MCXC             1190
#define MCXCI            1191
#define MCXCII           1192
#define MCXCIII          1193
#define MCXCIV           1194
#define MCXCV            1195
#define MCXCVI           1196
#define MCXCVII          1197
#define MCXCVIII         1198
#define MCXCIX           1199
#define MCC              1200
#define MCCI             1201
#define MCCII            1202
#define MCCIII           1203
#define MCCIV            1204
#define MCCV             1205
#define MCCVI            1206
#define MCCVII           1207
#define MCCVIII          1208
#define MCCIX            1209
#define MCCX             1210
#define MCCXI            1211
#define MCCXII           1212
#define MCCXIII          1213
#define MCCXIV           1214
#define MCCXV            1215
#define MCCXVI           1216
#define MCCXVII          1217
#define MCCXVIII         1218
#define MCCXIX           1219
#define MCCXX            1220
#define MCCXXI           1221
#define MCCXXII          1222
#define MCCXXIII         1223
#define MCCXXIV          1224
#define MCCXXV           1225
#define MCCXXVI          1226
#define MCCXXVII         1227
#define MCCXXVIII        1228
#define MCCXXIX          1229
#define MCCXXX           1230
#define MCCXXXI          1231
#define MCCXXXII         1232
#define MCCXXXIII        1233
#define MCCXXXIV         1234
#define MCCXXXV          1235
#define MCCXXXVI         1236
#define MCCXXXVII        1237
#define MCCXXXVIII       1238
#define MCCXXXIX         1239
#define MCCXL            1240
#define MCCXLI           1241
#define MCCXLII          1242
#define MCCXLIII         1243
#define MCCXLIV          1244
#define MCCXLV           1245
#define MCCXLVI          1246
#define MCCXLVII         1247
#define MCCXLVIII        1248
#define MCCXLIX          1249
#define MCCL             1250
#define MCCLI            1251
#define MCCLII           1252
#define MCCLIII          1253
#define MCCLIV           1254
#define MCCLV            1255
#define MCCLVI           1256
#define MCCLVII          1257
#define MCCLVIII         1258
#define MCCLIX           1259
#define MCCLX            1260
#define MCCLXI           1261
#define MCCLXII          1262
#define MCCLXIII         1263
#define MCCLXIV          1264
#define MCCLXV           1265
#define MCCLXVI          1266
#define MCCLXVII         1267
#define MCCLXVIII        1268
#define MCCLXIX          1269
#define MCCLXX           1270
#define MCCLXXI          1271
#define MCCLXXII         1272
#define MCCLXXIII        1273
#define MCCLXXIV         1274
#define MCCLXXV          1275
#define MCCLXXVI         1276
#define MCCLXXVII        1277
#define MCCLXXVIII       1278
#define MCCLXXIX         1279
#define MCCLXXX          1280
#define MCCLXXXI         1281
#define MCCLXXXII        1282
#define MCCLXXXIII       1283
#define MCCLXXXIV        1284
#define MCCLXXXV         1285
#define MCCLXXXVI        1286
#define MCCLXXXVII       1287
#define MCCLXXXVIII      1288
#define MCCLXXXIX        1289
#define MCCXC            1290
#define MCCXCI           1291
#define MCCXCII          1292
#define MCCXCIII         1293
#define MCCXCIV          1294
#define MCCXCV           1295
#define MCCXCVI          1296
#define MCCXCVII         1297
#define MCCXCVIII        1298
#define MCCXCIX          1299
#define MCCC             1300
#define MCCCI            1301
#define MCCCII           1302
#define MCCCIII          1303
#define MCCCIV           1304
#define MCCCV            1305
#define MCCCVI           1306
#define MCCCVII          1307
#define MCCCVIII         1308
#define MCCCIX           1309
#define MCCCX            1310
#define MCCCXI           1311
#define MCCCXII          1312
#define MCCCXIII         1313
#define MCCCXIV          1314
#define MCCCXV           1315
#define MCCCXVI          1316
#define MCCCXVII         1317
#define MCCCXVIII        1318
#define MCCCXIX          1319
#define MCCCXX           1320
#define MCCCXXI          1321
#define MCCCXXII         1322
#define MCCCXXIII        1323
#define MCCCXXIV         1324
#define MCCCXXV          1325
#define MCCCXXVI         1326
#define MCCCXXVII        1327
#define MCCCXXVIII       1328
#define MCCCXXIX         1329
#define MCCCXXX          1330
#define MCCCXXXI         1331
#define MCCCXXXII        1332
#define MCCCXXXIII       1333
#define MCCCXXXIV        1334
#define MCCCXXXV         1335
#define MCCCXXXVI        1336
#define MCCCXXXVII       1337
#define MCCCXXXVIII      1338
#define MCCCXXXIX        1339
#define MCCCXL           1340
#define MCCCXLI          1341
#define MCCCXLII         1342
#define MCCCXLIII        1343
#define MCCCXLIV         1344
#define MCCCXLV          1345
#define MCCCXLVI         1346
#define MCCCXLVII        1347
#define MCCCXLVIII       1348
#define MCCCXLIX         1349
#define MCCCL            1350
#define MCCCLI           1351
#define MCCCLII          1352
#define MCCCLIII         1353
#define MCCCLIV          1354
#define MCCCLV           1355
#define MCCCLVI          1356
#define MCCCLVII         1357
#define MCCCLVIII        1358
#define MCCCLIX          1359
#define MCCCLX           1360
#define MCCCLXI          1361
#define MCCCLXII         1362
#define MCCCLXIII        1363
#define MCCCLXIV         1364
#define MCCCLXV          1365
#define MCCCLXVI         1366
#define MCCCLXVII        1367
#define MCCCLXVIII       1368
#define MCCCLXIX         1369
#define MCCCLXX          1370
#define MCCCLXXI         1371
#define MCCCLXXII        1372
#define MCCCLXXIII       1373
#define MCCCLXXIV        1374
#define MCCCLXXV         1375
#define MCCCLXXVI        1376
#define MCCCLXXVII       1377
#define MCCCLXXVIII      1378
#define MCCCLXXIX        1379
#define MCCCLXXX         1380
#define MCCCLXXXI        1381
#define MCCCLXXXII       1382
#define MCCCLXXXIII      1383
#define MCCCLXXXIV       1384
#define MCCCLXXXV        1385
#define MCCCLXXXVI       1386
#define MCCCLXXXVII      1387
#define MCCCLXXXVIII     1388
#define MCCCLXXXIX       1389
#define MCCCXC           1390
#define MCCCXCI          1391
#define MCCCXCII         1392
#define MCCCXCIII        1393
#define MCCCXCIV         1394
#define MCCCXCV          1395
#define MCCCXCVI         1396
#define MCCCXCVII        1397
#define MCCCXCVIII       1398
#define MCCCXCIX         1399
#define MCD              1400
#define MCDI             1401
#define MCDII            1402
#define MCDIII           1403
#define MCDIV            1404
#define MCDV             1405
#define MCDVI            1406
#define MCDVII           1407
#define MCDVIII          1408
#define MCDIX            1409
#define MCDX             1410
#define MCDXI            1411
#define MCDXII           1412
#define MCDXIII          1413
#define MCDXIV           1414
#define MCDXV            1415
#define MCDXVI           1416
#define MCDXVII          1417
#define MCDXVIII         1418
#define MCDXIX           1419
#define MCDXX            1420
#define MCDXXI           1421
#define MCDXXII          1422
#define MCDXXIII         1423
#define MCDXXIV          1424
#define MCDXXV           1425
#define MCDXXVI          1426
#define MCDXXVII         1427
#define MCDXXVIII        1428
#define MCDXXIX          1429
#define MCDXXX           1430
#define MCDXXXI          1431
#define MCDXXXII         1432
#define MCDXXXIII        1433
#define MCDXXXIV         1434
#define MCDXXXV          1435
#define MCDXXXVI         1436
#define MCDXXXVII        1437
#define MCDXXXVIII       1438
#define MCDXXXIX         1439
#define MCDXL            1440
#define MCDXLI           1441
#define MCDXLII          1442
#define MCDXLIII         1443
#define MCDXLIV          1444
#define MCDXLV           1445
#define MCDXLVI          1446
#define MCDXLVII         1447
#define MCDXLVIII        1448
#define MCDXLIX          1449
#define MCDL             1450
#define MCDLI            1451
#define MCDLII           1452
#define MCDLIII          1453
#define MCDLIV           1454
#define MCDLV            1455
#define MCDLVI           1456
#define MCDLVII          1457
#define MCDLVIII         1458
#define MCDLIX           1459
#define MCDLX            1460
#define MCDLXI           1461
#define MCDLXII          1462
#define MCDLXIII         1463
#define MCDLXIV          1464
#define MCDLXV           1465
#define MCDLXVI          1466
#define MCDLXVII         1467
#define MCDLXVIII        1468
#define MCDLXIX          1469
#define MCDLXX           1470
#define MCDLXXI          1471
#define MCDLXXII         1472
#define MCDLXXIII        1473
#define MCDLXXIV         1474
#define MCDLXXV          1475
#define MCDLXXVI         1476
#define MCDLXXVII        1477
#define MCDLXXVIII       1478
#define MCDLXXIX         1479
#define MCDLXXX          1480
#define MCDLXXXI         1481
#define MCDLXXXII        1482
#define MCDLXXXIII       1483
#define MCDLXXXIV        1484
#define MCDLXXXV         1485
#define MCDLXXXVI        1486
#define MCDLXXXVII       1487
#define MCDLXXXVIII      1488
#define MCDLXXXIX        1489
#define MCDXC            1490
#define MCDXCI           1491
#define MCDXCII          1492
#define MCDXCIII         1493
#define MCDXCIV          1494
#define MCDXCV           1495
#define MCDXCVI          1496
#define MCDXCVII         1497
#define MCDXCVIII        1498
#define MCDXCIX          1499
#define MD               1500
#define MDI              1501
#define MDII             1502
#define MDIII            1503
#define MDIV             1504
#define MDV              1505
#define MDVI             1506
#define MDVII            1507
#define MDVIII           1508
#define MDIX             1509
#define MDX              1510
#define MDXI             1511
#define MDXII            1512
#define MDXIII           1513
#define MDXIV            1514
#define MDXV             1515
#define MDXVI            1516
#define MDXVII           1517
#define MDXVIII          1518
#define MDXIX            1519
#define MDXX             1520
#define MDXXI            1521
#define MDXXII           1522
#define MDXXIII          1523
#define MDXXIV           1524
#define MDXXV            1525
#define MDXXVI           1526
#define MDXXVII          1527
#define MDXXVIII         1528
#define MDXXIX           1529
#define MDXXX            1530
#define MDXXXI           1531
#define MDXXXII          1532
#define MDXXXIII         1533
#define MDXXXIV          1534
#define MDXXXV           1535
#define MDXXXVI          1536
#define MDXXXVII         1537
#define MDXXXVIII        1538
#define MDXXXIX          1539
#define MDXL             1540
#define MDXLI            1541
#define MDXLII           1542
#define MDXLIII          1543
#define MDXLIV           1544
#define MDXLV            1545
#define MDXLVI           1546
#define MDXLVII          1547
#define MDXLVIII         1548
#define MDXLIX           1549
#define MDL              1550
#define MDLI             1551
#define MDLII            1552
#define MDLIII           1553
#define MDLIV            1554
#define MDLV             1555
#define MDLVI            1556
#define MDLVII           1557
#define MDLVIII          1558
#define MDLIX            1559
#define MDLX             1560
#define MDLXI            1561
#define MDLXII           1562
#define MDLXIII          1563
#define MDLXIV           1564
#define MDLXV            1565
#define MDLXVI           1566
#define MDLXVII          1567
#define MDLXVIII         1568
#define MDLXIX           1569
#define MDLXX            1570
#define MDLXXI           1571
#define MDLXXII          1572
#define MDLXXIII         1573
#define MDLXXIV          1574
#define MDLXXV           1575
#define MDLXXVI          1576
#define MDLXXVII         1577
#define MDLXXVIII        1578
#define MDLXXIX          1579
#define MDLXXX           1580
#define MDLXXXI          1581
#define MDLXXXII         1582
#define MDLXXXIII        1583
#define MDLXXXIV         1584
#define MDLXXXV          1585
#define MDLXXXVI         1586
#define MDLXXXVII        1587
#define MDLXXXVIII       1588
#define MDLXXXIX         1589
#define MDXC             1590
#define MDXCI            1591
#define MDXCII           1592
#define MDXCIII          1593
#define MDXCIV           1594
#define MDXCV            1595
#define MDXCVI           1596
#define MDXCVII          1597
#define MDXCVIII         1598
#define MDXCIX           1599
#define MDC              1600
#define MDCI             1601
#define MDCII            1602
#define MDCIII           1603
#define MDCIV            1604
#define MDCV             1605
#define MDCVI            1606
#define MDCVII           1607
#define MDCVIII          1608
#define MDCIX            1609
#define MDCX             1610
#define MDCXI            1611
#define MDCXII           1612
#define MDCXIII          1613
#define MDCXIV           1614
#define MDCXV            1615
#define MDCXVI           1616
#define MDCXVII          1617
#define MDCXVIII         1618
#define MDCXIX           1619
#define MDCXX            1620
#define MDCXXI           1621
#define MDCXXII          1622
#define MDCXXIII         1623
#define MDCXXIV          1624
#define MDCXXV           1625
#define MDCXXVI          1626
#define MDCXXVII         1627
#define MDCXXVIII        1628
#define MDCXXIX          1629
#define MDCXXX           1630
#define MDCXXXI          1631
#define MDCXXXII         1632
#define MDCXXXIII        1633
#define MDCXXXIV         1634
#define MDCXXXV          1635
#define MDCXXXVI         1636
#define MDCXXXVII        1637
#define MDCXXXVIII       1638
#define MDCXXXIX         1639
#define MDCXL            1640
#define MDCXLI           1641
#define MDCXLII          1642
#define MDCXLIII         1643
#define MDCXLIV          1644
#define MDCXLV           1645
#define MDCXLVI          1646
#define MDCXLVII         1647
#define MDCXLVIII        1648
#define MDCXLIX          1649
#define MDCL             1650
#define MDCLI            1651
#define MDCLII           1652
#define MDCLIII          1653
#define MDCLIV           1654
#define MDCLV            1655
#define MDCLVI           1656
#define MDCLVII          1657
#define MDCLVIII         1658
#define MDCLIX           1659
#define MDCLX            1660
#define MDCLXI           1661
#define MDCLXII          1662
#define MDCLXIII         1663
#define MDCLXIV          1664
#define MDCLXV           1665
#define MDCLXVI          1666
#define MDCLXVII         1667
#define MDCLXVIII        1668
#define MDCLXIX          1669
#define MDCLXX           1670
#define MDCLXXI          1671
#define MDCLXXII         1672
#define MDCLXXIII        1673
#define MDCLXXIV         1674
#define MDCLXXV          1675
#define MDCLXXVI         1676
#define MDCLXXVII        1677
#define MDCLXXVIII       1678
#define MDCLXXIX         1679
#define MDCLXXX          1680
#define MDCLXXXI         1681
#define MDCLXXXII        1682
#define MDCLXXXIII       1683
#define MDCLXXXIV        1684
#define MDCLXXXV         1685
#define MDCLXXXVI        1686
#define MDCLXXXVII       1687
#define MDCLXXXVIII      1688
#define MDCLXXXIX        1689
#define MDCXC            1690
#define MDCXCI           1691
#define MDCXCII          1692
#define MDCXCIII         1693
#define MDCXCIV          1694
#define MDCXCV           1695
#define MDCXCVI          1696
#define MDCXCVII         1697
#define MDCXCVIII        1698
#define MDCXCIX          1699
#define MDCC             1700
#define MDCCI            1701
#define MDCCII           1702
#define MDCCIII          1703
#define MDCCIV           1704
#define MDCCV            1705
#define MDCCVI           1706
#define MDCCVII          1707
#define MDCCVIII         1708
#define MDCCIX           1709
#define MDCCX            1710
#define MDCCXI           1711
#define MDCCXII          1712
#define MDCCXIII         1713
#define MDCCXIV          1714
#define MDCCXV           1715
#define MDCCXVI          1716
#define MDCCXVII         1717
#define MDCCXVIII        1718
#define MDCCXIX          1719
#define MDCCXX           1720
#define MDCCXXI          1721
#define MDCCXXII         1722
#define MDCCXXIII        1723
#define MDCCXXIV         1724
#define MDCCXXV          1725
#define MDCCXXVI         1726
#define MDCCXXVII        1727
#define MDCCXXVIII       1728
#define MDCCXXIX         1729
#define MDCCXXX          1730
#define MDCCXXXI         1731
#define MDCCXXXII        1732
#define MDCCXXXIII       1733
#define MDCCXXXIV        1734
#define MDCCXXXV         1735
#define MDCCXXXVI        1736
#define MDCCXXXVII       1737
#define MDCCXXXVIII      1738
#define MDCCXXXIX        1739
#define MDCCXL           1740
#define MDCCXLI          1741
#define MDCCXLII         1742
#define MDCCXLIII        1743
#define MDCCXLIV         1744
#define MDCCXLV          1745
#define MDCCXLVI         1746
#define MDCCXLVII        1747
#define MDCCXLVIII       1748
#define MDCCXLIX         1749
#define MDCCL            1750
#define MDCCLI           1751
#define MDCCLII          1752
#define MDCCLIII         1753
#define MDCCLIV          1754
#define MDCCLV           1755
#define MDCCLVI          1756
#define MDCCLVII         1757
#define MDCCLVIII        1758
#define MDCCLIX          1759
#define MDCCLX           1760
#define MDCCLXI          1761
#define MDCCLXII         1762
#define MDCCLXIII        1763
#define MDCCLXIV         1764
#define MDCCLXV          1765
#define MDCCLXVI         1766
#define MDCCLXVII        1767
#define MDCCLXVIII       1768
#define MDCCLXIX         1769
#define MDCCLXX          1770
#define MDCCLXXI         1771
#define MDCCLXXII        1772
#define MDCCLXXIII       1773
#define MDCCLXXIV        1774
#define MDCCLXXV         1775
#define MDCCLXXVI        1776
#define MDCCLXXVII       1777
#define MDCCLXXVIII      1778
#define MDCCLXXIX        1779
#define MDCCLXXX         1780
#define MDCCLXXXI        1781
#define MDCCLXXXII       1782
#define MDCCLXXXIII      1783
#define MDCCLXXXIV       1784
#define MDCCLXXXV        1785
#define MDCCLXXXVI       1786
#define MDCCLXXXVII      1787
#define MDCCLXXXVIII     1788
#define MDCCLXXXIX       1789
#define MDCCXC           1790
#define MDCCXCI          1791
#define MDCCXCII         1792
#define MDCCXCIII        1793
#define MDCCXCIV         1794
#define MDCCXCV          1795
#define MDCCXCVI         1796
#define MDCCXCVII        1797
#define MDCCXCVIII       1798
#define MDCCXCIX         1799
#define MDCCC            1800
#define MDCCCI           1801
#define MDCCCII          1802
#define MDCCCIII         1803
#define MDCCCIV          1804
#define MDCCCV           1805
#define MDCCCVI          1806
#define MDCCCVII         1807
#define MDCCCVIII        1808
#define MDCCCIX          1809
#define MDCCCX           1810
#define MDCCCXI          1811
#define MDCCCXII         1812
#define MDCCCXIII        1813
#define MDCCCXIV         1814
#define MDCCCXV          1815
#define MDCCCXVI         1816
#define MDCCCXVII        1817
#define MDCCCXVIII       1818
#define MDCCCXIX         1819
#define MDCCCXX          1820
#define MDCCCXXI         1821
#define MDCCCXXII        1822
#define MDCCCXXIII       1823
#define MDCCCXXIV        1824
#define MDCCCXXV         1825
#define MDCCCXXVI        1826
#define MDCCCXXVII       1827
#define MDCCCXXVIII      1828
#define MDCCCXXIX        1829
#define MDCCCXXX         1830
#define MDCCCXXXI        1831
#define MDCCCXXXII       1832
#define MDCCCXXXIII      1833
#define MDCCCXXXIV       1834
#define MDCCCXXXV        1835
#define MDCCCXXXVI       1836
#define MDCCCXXXVII      1837
#define MDCCCXXXVIII     1838
#define MDCCCXXXIX       1839
#define MDCCCXL          1840
#define MDCCCXLI         1841
#define MDCCCXLII        1842
#define MDCCCXLIII       1843
#define MDCCCXLIV        1844
#define MDCCCXLV         1845
#define MDCCCXLVI        1846
#define MDCCCXLVII       1847
#define MDCCCXLVIII      1848
#define MDCCCXLIX        1849
#define MDCCCL           1850
#define MDCCCLI          1851
#define MDCCCLII         1852
#define MDCCCLIII        1853
#define MDCCCLIV         1854
#define MDCCCLV          1855
#define MDCCCLVI         1856
#define MDCCCLVII        1857
#define MDCCCLVIII       1858
#define MDCCCLIX         1859
#define MDCCCLX          1860
#define MDCCCLXI         1861
#define MDCCCLXII        1862
#define MDCCCLXIII       1863
#define MDCCCLXIV        1864
#define MDCCCLXV         1865
#define MDCCCLXVI        1866
#define MDCCCLXVII       1867
#define MDCCCLXVIII      1868
#define MDCCCLXIX        1869
#define MDCCCLXX         1870
#define MDCCCLXXI        1871
#define MDCCCLXXII       1872
#define MDCCCLXXIII      1873
#define MDCCCLXXIV       1874
#define MDCCCLXXV        1875
#define MDCCCLXXVI       1876
#define MDCCCLXXVII      1877
#define MDCCCLXXVIII     1878
#define MDCCCLXXIX       1879
#define MDCCCLXXX        1880
#define MDCCCLXXXI       1881
#define MDCCCLXXXII      1882
#define MDCCCLXXXIII     1883
#define MDCCCLXXXIV      1884
#define MDCCCLXXXV       1885
#define MDCCCLXXXVI      1886
#define MDCCCLXXXVII     1887
#define MDCCCLXXXVIII    1888
#define MDCCCLXXXIX      1889
#define MDCCCXC          1890
#define MDCCCXCI         1891
#define MDCCCXCII        1892
#define MDCCCXCIII       1893
#define MDCCCXCIV        1894
#define MDCCCXCV         1895
#define MDCCCXCVI        1896
#define MDCCCXCVII       1897
#define MDCCCXCVIII      1898
#define MDCCCXCIX        1899
#define MCM              1900
#define MCMI             1901
#define MCMII            1902
#define MCMIII           1903
#define MCMIV            1904
#define MCMV             1905
#define MCMVI            1906
#define MCMVII           1907
#define MCMVIII          1908
#define MCMIX            1909
#define MCMX             1910
#define MCMXI            1911
#define MCMXII           1912
#define MCMXIII          1913
#define MCMXIV           1914
#define MCMXV            1915
#define MCMXVI           1916
#define MCMXVII          1917
#define MCMXVIII         1918
#define MCMXIX           1919
#define MCMXX            1920
#define MCMXXI           1921
#define MCMXXII          1922
#define MCMXXIII         1923
#define MCMXXIV          1924
#define MCMXXV           1925
#define MCMXXVI          1926
#define MCMXXVII         1927
#define MCMXXVIII        1928
#define MCMXXIX          1929
#define MCMXXX           1930
#define MCMXXXI          1931
#define MCMXXXII         1932
#define MCMXXXIII        1933
#define MCMXXXIV         1934
#define MCMXXXV          1935
#define MCMXXXVI         1936
#define MCMXXXVII        1937
#define MCMXXXVIII       1938
#define MCMXXXIX         1939
#define MCMXL            1940
#define MCMXLI           1941
#define MCMXLII          1942
#define MCMXLIII         1943
#define MCMXLIV          1944
#define MCMXLV           1945
#define MCMXLVI          1946
#define MCMXLVII         1947
#define MCMXLVIII        1948
#define MCMXLIX          1949
#define MCML             1950
#define MCMLI            1951
#define MCMLII           1952
#define MCMLIII          1953
#define MCMLIV           1954
#define MCMLV            1955
#define MCMLVI           1956
#define MCMLVII          1957
#define MCMLVIII         1958
#define MCMLIX           1959
#define MCMLX            1960
#define MCMLXI           1961
#define MCMLXII          1962
#define MCMLXIII         1963
#define MCMLXIV          1964
#define MCMLXV           1965
#define MCMLXVI          1966
#define MCMLXVII         1967
#define MCMLXVIII        1968
#define MCMLXIX          1969
#define MCMLXX           1970
#define MCMLXXI          1971
#define MCMLXXII         1972
#define MCMLXXIII        1973
#define MCMLXXIV         1974
#define MCMLXXV          1975
#define MCMLXXVI         1976
#define MCMLXXVII        1977
#define MCMLXXVIII       1978
#define MCMLXXIX         1979
#define MCMLXXX          1980
#define MCMLXXXI         1981
#define MCMLXXXII        1982
#define MCMLXXXIII       1983
#define MCMLXXXIV        1984
#define MCMLXXXV         1985
#define MCMLXXXVI        1986
#define MCMLXXXVII       1987
#define MCMLXXXVIII      1988
#define MCMLXXXIX        1989
#define MCMXC            1990
#define MCMXCI           1991
#define MCMXCII          1992
#define MCMXCIII         1993
#define MCMXCIV          1994
#define MCMXCV           1995
#define MCMXCVI          1996
#define MCMXCVII         1997
#define MCMXCVIII        1998
#define MCMXCIX          1999
#define MM               2000
#define MMI              2001
#define MMII             2002
#define MMIII            2003
#define MMIV             2004
#define MMV              2005
#define MMVI             2006
#define MMVII            2007
#define MMVIII           2008
#define MMIX             2009
#define MMX              2010
#define MMXI             2011
#define MMXII            2012
#define MMXIII           2013
#define MMXIV            2014
#define MMXV             2015
#define MMXVI            2016
#define MMXVII           2017
#define MMXVIII          2018
#define MMXIX            2019
#define MMXX             2020
#define MMXXI            2021
#define MMXXII           2022
#define MMXXIII          2023
#define MMXXIV           2024
#define MMXXV            2025
#define MMXXVI           2026
#define MMXXVII          2027
#define MMXXVIII         2028
#define MMXXIX           2029
#define MMXXX            2030
#define MMXXXI           2031
#define MMXXXII          2032
#define MMXXXIII         2033
#define MMXXXIV          2034
#define MMXXXV           2035
#define MMXXXVI          2036
#define MMXXXVII         2037
#define MMXXXVIII        2038
#define MMXXXIX          2039
#define MMXL             2040
#define MMXLI            2041
#define MMXLII           2042
#define MMXLIII          2043
#define MMXLIV           2044
#define MMXLV            2045
#define MMXLVI           2046
#define MMXLVII          2047
#define MMXLVIII         2048
#define MMXLIX           2049
#define MML              2050
#define MMLI             2051
#define MMLII            2052
#define MMLIII           2053
#define MMLIV            2054
#define MMLV             2055
#define MMLVI            2056
#define MMLVII           2057
#define MMLVIII          2058
#define MMLIX            2059
#define MMLX             2060
#define MMLXI            2061
#define MMLXII           2062
#define MMLXIII          2063
#define MMLXIV           2064
#define MMLXV            2065
#define MMLXVI           2066
#define MMLXVII          2067
#define MMLXVIII         2068
#define MMLXIX           2069
#define MMLXX            2070
#define MMLXXI           2071
#define MMLXXII          2072
#define MMLXXIII         2073
#define MMLXXIV          2074
#define MMLXXV           2075
#define MMLXXVI          2076
#define MMLXXVII         2077
#define MMLXXVIII        2078
#define MMLXXIX          2079
#define MMLXXX           2080
#define MMLXXXI          2081
#define MMLXXXII         2082
#define MMLXXXIII        2083
#define MMLXXXIV         2084
#define MMLXXXV          2085
#define MMLXXXVI         2086
#define MMLXXXVII        2087
#define MMLXXXVIII       2088
#define MMLXXXIX         2089
#define MMXC             2090
#define MMXCI            2091
#define MMXCII           2092
#define MMXCIII          2093
#define MMXCIV           2094
#define MMXCV            2095
#define MMXCVI           2096
#define MMXCVII          2097
#define MMXCVIII         2098
#define MMXCIX           2099
#define MMC              2100
#define MMCI             2101
#define MMCII            2102
#define MMCIII           2103
#define MMCIV            2104
#define MMCV             2105
#define MMCVI            2106
#define MMCVII           2107
#define MMCVIII          2108
#define MMCIX            2109
#define MMCX             2110
#define MMCXI            2111
#define MMCXII           2112
#define MMCXIII          2113
#define MMCXIV           2114
#define MMCXV            2115
#define MMCXVI           2116
#define MMCXVII          2117
#define MMCXVIII         2118
#define MMCXIX           2119
#define MMCXX            2120
#define MMCXXI           2121
#define MMCXXII          2122
#define MMCXXIII         2123
#define MMCXXIV          2124
#define MMCXXV           2125
#define MMCXXVI          2126
#define MMCXXVII         2127
#define MMCXXVIII        2128
#define MMCXXIX          2129
#define MMCXXX           2130
#define MMCXXXI          2131
#define MMCXXXII         2132
#define MMCXXXIII        2133
#define MMCXXXIV         2134
#define MMCXXXV          2135
#define MMCXXXVI         2136
#define MMCXXXVII        2137
#define MMCXXXVIII       2138
#define MMCXXXIX         2139
#define MMCXL            2140
#define MMCXLI           2141
#define MMCXLII          2142
#define MMCXLIII         2143
#define MMCXLIV          2144
#define MMCXLV           2145
#define MMCXLVI          2146
#define MMCXLVII         2147
#define MMCXLVIII        2148
#define MMCXLIX          2149
#define MMCL             2150
#define MMCLI            2151
#define MMCLII           2152
#define MMCLIII          2153
#define MMCLIV           2154
#define MMCLV            2155
#define MMCLVI           2156
#define MMCLVII          2157
#define MMCLVIII         2158
#define MMCLIX           2159
#define MMCLX            2160
#define MMCLXI           2161
#define MMCLXII          2162
#define MMCLXIII         2163
#define MMCLXIV          2164
#define MMCLXV           2165
#define MMCLXVI          2166
#define MMCLXVII         2167
#define MMCLXVIII        2168
#define MMCLXIX          2169
#define MMCLXX           2170
#define MMCLXXI          2171
#define MMCLXXII         2172
#define MMCLXXIII        2173
#define MMCLXXIV         2174
#define MMCLXXV          2175
#define MMCLXXVI         2176
#define MMCLXXVII        2177
#define MMCLXXVIII       2178
#define MMCLXXIX         2179
#define MMCLXXX          2180
#define MMCLXXXI         2181
#define MMCLXXXII        2182
#define MMCLXXXIII       2183
#define MMCLXXXIV        2184
#define MMCLXXXV         2185
#define MMCLXXXVI        2186
#define MMCLXXXVII       2187
#define MMCLXXXVIII      2188
#define MMCLXXXIX        2189
#define MMCXC            2190
#define MMCXCI           2191
#define MMCXCII          2192
#define MMCXCIII         2193
#define MMCXCIV          2194
#define MMCXCV           2195
#define MMCXCVI          2196
#define MMCXCVII         2197
#define MMCXCVIII        2198
#define MMCXCIX          2199
#define MMCC             2200
#define MMCCI            2201
#define MMCCII           2202
#define MMCCIII          2203
#define MMCCIV           2204
#define MMCCV            2205
#define MMCCVI           2206
#define MMCCVII          2207
#define MMCCVIII         2208
#define MMCCIX           2209
#define MMCCX            2210
#define MMCCXI           2211
#define MMCCXII          2212
#define MMCCXIII         2213
#define MMCCXIV          2214
#define MMCCXV           2215
#define MMCCXVI          2216
#define MMCCXVII         2217
#define MMCCXVIII        2218
#define MMCCXIX          2219
#define MMCCXX           2220
#define MMCCXXI          2221
#define MMCCXXII         2222
#define MMCCXXIII        2223
#define MMCCXXIV         2224
#define MMCCXXV          2225
#define MMCCXXVI         2226
#define MMCCXXVII        2227
#define MMCCXXVIII       2228
#define MMCCXXIX         2229
#define MMCCXXX          2230
#define MMCCXXXI         2231
#define MMCCXXXII        2232
#define MMCCXXXIII       2233
#define MMCCXXXIV        2234
#define MMCCXXXV         2235
#define MMCCXXXVI        2236
#define MMCCXXXVII       2237
#define MMCCXXXVIII      2238
#define MMCCXXXIX        2239
#define MMCCXL           2240
#define MMCCXLI          2241
#define MMCCXLII         2242
#define MMCCXLIII        2243
#define MMCCXLIV         2244
#define MMCCXLV          2245
#define MMCCXLVI         2246
#define MMCCXLVII        2247
#define MMCCXLVIII       2248
#define MMCCXLIX         2249
#define MMCCL            2250
#define MMCCLI           2251
#define MMCCLII          2252
#define MMCCLIII         2253
#define MMCCLIV          2254
#define MMCCLV           2255
#define MMCCLVI          2256
#define MMCCLVII         2257
#define MMCCLVIII        2258
#define MMCCLIX          2259
#define MMCCLX           2260
#define MMCCLXI          2261
#define MMCCLXII         2262
#define MMCCLXIII        2263
#define MMCCLXIV         2264
#define MMCCLXV          2265
#define MMCCLXVI         2266
#define MMCCLXVII        2267
#define MMCCLXVIII       2268
#define MMCCLXIX         2269
#define MMCCLXX          2270
#define MMCCLXXI         2271
#define MMCCLXXII        2272
#define MMCCLXXIII       2273
#define MMCCLXXIV        2274
#define MMCCLXXV         2275
#define MMCCLXXVI        2276
#define MMCCLXXVII       2277
#define MMCCLXXVIII      2278
#define MMCCLXXIX        2279
#define MMCCLXXX         2280
#define MMCCLXXXI        2281
#define MMCCLXXXII       2282
#define MMCCLXXXIII      2283
#define MMCCLXXXIV       2284
#define MMCCLXXXV        2285
#define MMCCLXXXVI       2286
#define MMCCLXXXVII      2287
#define MMCCLXXXVIII     2288
#define MMCCLXXXIX       2289
#define MMCCXC           2290
#define MMCCXCI          2291
#define MMCCXCII         2292
#define MMCCXCIII        2293
#define MMCCXCIV         2294
#define MMCCXCV          2295
#define MMCCXCVI         2296
#define MMCCXCVII        2297
#define MMCCXCVIII       2298
#define MMCCXCIX         2299
#define MMCCC            2300
#define MMCCCI           2301
#define MMCCCII          2302
#define MMCCCIII         2303
#define MMCCCIV          2304
#define MMCCCV           2305
#define MMCCCVI          2306
#define MMCCCVII         2307
#define MMCCCVIII        2308
#define MMCCCIX          2309
#define MMCCCX           2310
#define MMCCCXI          2311
#define MMCCCXII         2312
#define MMCCCXIII        2313
#define MMCCCXIV         2314
#define MMCCCXV          2315
#define MMCCCXVI         2316
#define MMCCCXVII        2317
#define MMCCCXVIII       2318
#define MMCCCXIX         2319
#define MMCCCXX          2320
#define MMCCCXXI         2321
#define MMCCCXXII        2322
#define MMCCCXXIII       2323
#define MMCCCXXIV        2324
#define MMCCCXXV         2325
#define MMCCCXXVI        2326
#define MMCCCXXVII       2327
#define MMCCCXXVIII      2328
#define MMCCCXXIX        2329
#define MMCCCXXX         2330
#define MMCCCXXXI        2331
#define MMCCCXXXII       2332
#define MMCCCXXXIII      2333
#define MMCCCXXXIV       2334
#define MMCCCXXXV        2335
#define MMCCCXXXVI       2336
#define MMCCCXXXVII      2337
#define MMCCCXXXVIII     2338
#define MMCCCXXXIX       2339
#define MMCCCXL          2340
#define MMCCCXLI         2341
#define MMCCCXLII        2342
#define MMCCCXLIII       2343
#define MMCCCXLIV        2344
#define MMCCCXLV         2345
#define MMCCCXLVI        2346
#define MMCCCXLVII       2347
#define MMCCCXLVIII      2348
#define MMCCCXLIX        2349
#define MMCCCL           2350
#define MMCCCLI          2351
#define MMCCCLII         2352
#define MMCCCLIII        2353
#define MMCCCLIV         2354
#define MMCCCLV          2355
#define MMCCCLVI         2356
#define MMCCCLVII        2357
#define MMCCCLVIII       2358
#define MMCCCLIX         2359
#define MMCCCLX          2360
#define MMCCCLXI         2361
#define MMCCCLXII        2362
#define MMCCCLXIII       2363
#define MMCCCLXIV        2364
#define MMCCCLXV         2365
#define MMCCCLXVI        2366
#define MMCCCLXVII       2367
#define MMCCCLXVIII      2368
#define MMCCCLXIX        2369
#define MMCCCLXX         2370
#define MMCCCLXXI        2371
#define MMCCCLXXII       2372
#define MMCCCLXXIII      2373
#define MMCCCLXXIV       2374
#define MMCCCLXXV        2375
#define MMCCCLXXVI       2376
#define MMCCCLXXVII      2377
#define MMCCCLXXVIII     2378
#define MMCCCLXXIX       2379
#define MMCCCLXXX        2380
#define MMCCCLXXXI       2381
#define MMCCCLXXXII      2382
#define MMCCCLXXXIII     2383
#define MMCCCLXXXIV      2384
#define MMCCCLXXXV       2385
#define MMCCCLXXXVI      2386
#define MMCCCLXXXVII     2387
#define MMCCCLXXXVIII    2388
#define MMCCCLXXXIX      2389
#define MMCCCXC          2390
#define MMCCCXCI         2391
#define MMCCCXCII        2392
#define MMCCCXCIII       2393
#define MMCCCXCIV        2394
#define MMCCCXCV         2395
#define MMCCCXCVI        2396
#define MMCCCXCVII       2397
#define MMCCCXCVIII      2398
#define MMCCCXCIX        2399
#define MMCD             2400
#define MMCDI            2401
#define MMCDII           2402
#define MMCDIII          2403
#define MMCDIV           2404
#define MMCDV            2405
#define MMCDVI           2406
#define MMCDVII          2407
#define MMCDVIII         2408
#define MMCDIX           2409
#define MMCDX            2410
#define MMCDXI           2411
#define MMCDXII          2412
#define MMCDXIII         2413
#define MMCDXIV          2414
#define MMCDXV           2415
#define MMCDXVI          2416
#define MMCDXVII         2417
#define MMCDXVIII        2418
#define MMCDXIX          2419
#define MMCDXX           2420
#define MMCDXXI          2421
#define MMCDXXII         2422
#define MMCDXXIII        2423
#define MMCDXXIV         2424
#define MMCDXXV          2425
#define MMCDXXVI         2426
#define MMCDXXVII        2427
#define MMCDXXVIII       2428
#define MMCDXXIX         2429
#define MMCDXXX          2430
#define MMCDXXXI         2431
#define MMCDXXXII        2432
#define MMCDXXXIII       2433
#define MMCDXXXIV        2434
#define MMCDXXXV         2435
#define MMCDXXXVI        2436
#define MMCDXXXVII       2437
#define MMCDXXXVIII      2438
#define MMCDXXXIX        2439
#define MMCDXL           2440
#define MMCDXLI          2441
#define MMCDXLII         2442
#define MMCDXLIII        2443
#define MMCDXLIV         2444
#define MMCDXLV          2445
#define MMCDXLVI         2446
#define MMCDXLVII        2447
#define MMCDXLVIII       2448
#define MMCDXLIX         2449
#define MMCDL            2450
#define MMCDLI           2451
#define MMCDLII          2452
#define MMCDLIII         2453
#define MMCDLIV          2454
#define MMCDLV           2455
#define MMCDLVI          2456
#define MMCDLVII         2457
#define MMCDLVIII        2458
#define MMCDLIX          2459
#define MMCDLX           2460
#define MMCDLXI          2461
#define MMCDLXII         2462
#define MMCDLXIII        2463
#define MMCDLXIV         2464
#define MMCDLXV          2465
#define MMCDLXVI         2466
#define MMCDLXVII        2467
#define MMCDLXVIII       2468
#define MMCDLXIX         2469
#define MMCDLXX          2470
#define MMCDLXXI         2471
#define MMCDLXXII        2472
#define MMCDLXXIII       2473
#define MMCDLXXIV        2474
#define MMCDLXXV         2475
#define MMCDLXXVI        2476
#define MMCDLXXVII       2477
#define MMCDLXXVIII      2478
#define MMCDLXXIX        2479
#define MMCDLXXX         2480
#define MMCDLXXXI        2481
#define MMCDLXXXII       2482
#define MMCDLXXXIII      2483
#define MMCDLXXXIV       2484
#define MMCDLXXXV        2485
#define MMCDLXXXVI       2486
#define MMCDLXXXVII      2487
#define MMCDLXXXVIII     2488
#define MMCDLXXXIX       2489
#define MMCDXC           2490
#define MMCDXCI          2491
#define MMCDXCII         2492
#define MMCDXCIII        2493
#define MMCDXCIV         2494
#define MMCDXCV          2495
#define MMCDXCVI         2496
#define MMCDXCVII        2497
#define MMCDXCVIII       2498
#define MMCDXCIX         2499
#define MMD              2500
#define MMDI             2501
#define MMDII            2502
#define MMDIII           2503
#define MMDIV            2504
#define MMDV             2505
#define MMDVI            2506
#define MMDVII           2507
#define MMDVIII          2508
#define MMDIX            2509
#define MMDX             2510
#define MMDXI            2511
#define MMDXII           2512
#define MMDXIII          2513
#define MMDXIV           2514
#define MMDXV            2515
#define MMDXVI           2516
#define MMDXVII          2517
#define MMDXVIII         2518
#define MMDXIX           2519
#define MMDXX            2520
#define MMDXXI           2521
#define MMDXXII          2522
#define MMDXXIII         2523
#define MMDXXIV          2524
#define MMDXXV           2525
#define MMDXXVI          2526
#define MMDXXVII         2527
#define MMDXXVIII        2528
#define MMDXXIX          2529
#define MMDXXX           2530
#define MMDXXXI          2531
#define MMDXXXII         2532
#define MMDXXXIII        2533
#define MMDXXXIV         2534
#define MMDXXXV          2535
#define MMDXXXVI         2536
#define MMDXXXVII        2537
#define MMDXXXVIII       2538
#define MMDXXXIX         2539
#define MMDXL            2540
#define MMDXLI           2541
#define MMDXLII          2542
#define MMDXLIII         2543
#define MMDXLIV          2544
#define MMDXLV           2545
#define MMDXLVI          2546
#define MMDXLVII         2547
#define MMDXLVIII        2548
#define MMDXLIX          2549
#define MMDL             2550
#define MMDLI            2551
#define MMDLII           2552
#define MMDLIII          2553
#define MMDLIV           2554
#define MMDLV            2555
#define MMDLVI           2556
#define MMDLVII          2557
#define MMDLVIII         2558
#define MMDLIX           2559
#define MMDLX            2560
#define MMDLXI           2561
#define MMDLXII          2562
#define MMDLXIII         2563
#define MMDLXIV          2564
#define MMDLXV           2565
#define MMDLXVI          2566
#define MMDLXVII         2567
#define MMDLXVIII        2568
#define MMDLXIX          2569
#define MMDLXX           2570
#define MMDLXXI          2571
#define MMDLXXII         2572
#define MMDLXXIII        2573
#define MMDLXXIV         2574
#define MMDLXXV          2575
#define MMDLXXVI         2576
#define MMDLXXVII        2577
#define MMDLXXVIII       2578
#define MMDLXXIX         2579
#define MMDLXXX          2580
#define MMDLXXXI         2581
#define MMDLXXXII        2582
#define MMDLXXXIII       2583
#define MMDLXXXIV        2584
#define MMDLXXXV         2585
#define MMDLXXXVI        2586
#define MMDLXXXVII       2587
#define MMDLXXXVIII      2588
#define MMDLXXXIX        2589
#define MMDXC            2590
#define MMDXCI           2591
#define MMDXCII          2592
#define MMDXCIII         2593
#define MMDXCIV          2594
#define MMDXCV           2595
#define MMDXCVI          2596
#define MMDXCVII         2597
#define MMDXCVIII        2598
#define MMDXCIX          2599
#define MMDC             2600
#define MMDCI            2601
#define MMDCII           2602
#define MMDCIII          2603
#define MMDCIV           2604
#define MMDCV            2605
#define MMDCVI           2606
#define MMDCVII          2607
#define MMDCVIII         2608
#define MMDCIX           2609
#define MMDCX            2610
#define MMDCXI           2611
#define MMDCXII          2612
#define MMDCXIII         2613
#define MMDCXIV          2614
#define MMDCXV           2615
#define MMDCXVI          2616
#define MMDCXVII         2617
#define MMDCXVIII        2618
#define MMDCXIX          2619
#define MMDCXX           2620
#define MMDCXXI          2621
#define MMDCXXII         2622
#define MMDCXXIII        2623
#define MMDCXXIV         2624
#define MMDCXXV          2625
#define MMDCXXVI         2626
#define MMDCXXVII        2627
#define MMDCXXVIII       2628
#define MMDCXXIX         2629
#define MMDCXXX          2630
#define MMDCXXXI         2631
#define MMDCXXXII        2632
#define MMDCXXXIII       2633
#define MMDCXXXIV        2634
#define MMDCXXXV         2635
#define MMDCXXXVI        2636
#define MMDCXXXVII       2637
#define MMDCXXXVIII      2638
#define MMDCXXXIX        2639
#define MMDCXL           2640
#define MMDCXLI          2641
#define MMDCXLII         2642
#define MMDCXLIII        2643
#define MMDCXLIV         2644
#define MMDCXLV          2645
#define MMDCXLVI         2646
#define MMDCXLVII        2647
#define MMDCXLVIII       2648
#define MMDCXLIX         2649
#define MMDCL            2650
#define MMDCLI           2651
#define MMDCLII          2652
#define MMDCLIII         2653
#define MMDCLIV          2654
#define MMDCLV           2655
#define MMDCLVI          2656
#define MMDCLVII         2657
#define MMDCLVIII        2658
#define MMDCLIX          2659
#define MMDCLX           2660
#define MMDCLXI          2661
#define MMDCLXII         2662
#define MMDCLXIII        2663
#define MMDCLXIV         2664
#define MMDCLXV          2665
#define MMDCLXVI         2666
#define MMDCLXVII        2667
#define MMDCLXVIII       2668
#define MMDCLXIX         2669
#define MMDCLXX          2670
#define MMDCLXXI         2671
#define MMDCLXXII        2672
#define MMDCLXXIII       2673
#define MMDCLXXIV        2674
#define MMDCLXXV         2675
#define MMDCLXXVI        2676
#define MMDCLXXVII       2677
#define MMDCLXXVIII      2678
#define MMDCLXXIX        2679
#define MMDCLXXX         2680
#define MMDCLXXXI        2681
#define MMDCLXXXII       2682
#define MMDCLXXXIII      2683
#define MMDCLXXXIV       2684
#define MMDCLXXXV        2685
#define MMDCLXXXVI       2686
#define MMDCLXXXVII      2687
#define MMDCLXXXVIII     2688
#define MMDCLXXXIX       2689
#define MMDCXC           2690
#define MMDCXCI          2691
#define MMDCXCII         2692
#define MMDCXCIII        2693
#define MMDCXCIV         2694
#define MMDCXCV          2695
#define MMDCXCVI         2696
#define MMDCXCVII        2697
#define MMDCXCVIII       2698
#define MMDCXCIX         2699
#define MMDCC            2700
#define MMDCCI           2701
#define MMDCCII          2702
#define MMDCCIII         2703
#define MMDCCIV          2704
#define MMDCCV           2705
#define MMDCCVI          2706
#define MMDCCVII         2707
#define MMDCCVIII        2708
#define MMDCCIX          2709
#define MMDCCX           2710
#define MMDCCXI          2711
#define MMDCCXII         2712
#define MMDCCXIII        2713
#define MMDCCXIV         2714
#define MMDCCXV          2715
#define MMDCCXVI         2716
#define MMDCCXVII        2717
#define MMDCCXVIII       2718
#define MMDCCXIX         2719
#define MMDCCXX          2720
#define MMDCCXXI         2721
#define MMDCCXXII        2722
#define MMDCCXXIII       2723
#define MMDCCXXIV        2724
#define MMDCCXXV         2725
#define MMDCCXXVI        2726
#define MMDCCXXVII       2727
#define MMDCCXXVIII      2728
#define MMDCCXXIX        2729
#define MMDCCXXX         2730
#define MMDCCXXXI        2731
#define MMDCCXXXII       2732
#define MMDCCXXXIII      2733
#define MMDCCXXXIV       2734
#define MMDCCXXXV        2735
#define MMDCCXXXVI       2736
#define MMDCCXXXVII      2737
#define MMDCCXXXVIII     2738
#define MMDCCXXXIX       2739
#define MMDCCXL          2740
#define MMDCCXLI         2741
#define MMDCCXLII        2742
#define MMDCCXLIII       2743
#define MMDCCXLIV        2744
#define MMDCCXLV         2745
#define MMDCCXLVI        2746
#define MMDCCXLVII       2747
#define MMDCCXLVIII      2748
#define MMDCCXLIX        2749
#define MMDCCL           2750
#define MMDCCLI          2751
#define MMDCCLII         2752
#define MMDCCLIII        2753
#define MMDCCLIV         2754
#define MMDCCLV          2755
#define MMDCCLVI         2756
#define MMDCCLVII        2757
#define MMDCCLVIII       2758
#define MMDCCLIX         2759
#define MMDCCLX          2760
#define MMDCCLXI         2761
#define MMDCCLXII        2762
#define MMDCCLXIII       2763
#define MMDCCLXIV        2764
#define MMDCCLXV         2765
#define MMDCCLXVI        2766
#define MMDCCLXVII       2767
#define MMDCCLXVIII      2768
#define MMDCCLXIX        2769
#define MMDCCLXX         2770
#define MMDCCLXXI        2771
#define MMDCCLXXII       2772
#define MMDCCLXXIII      2773
#define MMDCCLXXIV       2774
#define MMDCCLXXV        2775
#define MMDCCLXXVI       2776
#define MMDCCLXXVII      2777
#define MMDCCLXXVIII     2778
#define MMDCCLXXIX       2779
#define MMDCCLXXX        2780
#define MMDCCLXXXI       2781
#define MMDCCLXXXII      2782
#define MMDCCLXXXIII     2783
#define MMDCCLXXXIV      2784
#define MMDCCLXXXV       2785
#define MMDCCLXXXVI      2786
#define MMDCCLXXXVII     2787
#define MMDCCLXXXVIII    2788
#define MMDCCLXXXIX      2789
#define MMDCCXC          2790
#define MMDCCXCI         2791
#define MMDCCXCII        2792
#define MMDCCXCIII       2793
#define MMDCCXCIV        2794
#define MMDCCXCV         2795
#define MMDCCXCVI        2796
#define MMDCCXCVII       2797
#define MMDCCXCVIII      2798
#define MMDCCXCIX        2799
#define MMDCCC           2800
#define MMDCCCI          2801
#define MMDCCCII         2802
#define MMDCCCIII        2803
#define MMDCCCIV         2804
#define MMDCCCV          2805
#define MMDCCCVI         2806
#define MMDCCCVII        2807
#define MMDCCCVIII       2808
#define MMDCCCIX         2809
#define MMDCCCX          2810
#define MMDCCCXI         2811
#define MMDCCCXII        2812
#define MMDCCCXIII       2813
#define MMDCCCXIV        2814
#define MMDCCCXV         2815
#define MMDCCCXVI        2816
#define MMDCCCXVII       2817
#define MMDCCCXVIII      2818
#define MMDCCCXIX        2819
#define MMDCCCXX         2820
#define MMDCCCXXI        2821
#define MMDCCCXXII       2822
#define MMDCCCXXIII      2823
#define MMDCCCXXIV       2824
#define MMDCCCXXV        2825
#define MMDCCCXXVI       2826
#define MMDCCCXXVII      2827
#define MMDCCCXXVIII     2828
#define MMDCCCXXIX       2829
#define MMDCCCXXX        2830
#define MMDCCCXXXI       2831
#define MMDCCCXXXII      2832
#define MMDCCCXXXIII     2833
#define MMDCCCXXXIV      2834
#define MMDCCCXXXV       2835
#define MMDCCCXXXVI      2836
#define MMDCCCXXXVII     2837
#define MMDCCCXXXVIII    2838
#define MMDCCCXXXIX      2839
#define MMDCCCXL         2840
#define MMDCCCXLI        2841
#define MMDCCCXLII       2842
#define MMDCCCXLIII      2843
#define MMDCCCXLIV       2844
#define MMDCCCXLV        2845
#define MMDCCCXLVI       2846
#define MMDCCCXLVII      2847
#define MMDCCCXLVIII     2848
#define MMDCCCXLIX       2849
#define MMDCCCL          2850
#define MMDCCCLI         2851
#define MMDCCCLII        2852
#define MMDCCCLIII       2853
#define MMDCCCLIV        2854
#define MMDCCCLV         2855
#define MMDCCCLVI        2856
#define MMDCCCLVII       2857
#define MMDCCCLVIII      2858
#define MMDCCCLIX        2859
#define MMDCCCLX         2860
#define MMDCCCLXI        2861
#define MMDCCCLXII       2862
#define MMDCCCLXIII      2863
#define MMDCCCLXIV       2864
#define MMDCCCLXV        2865
#define MMDCCCLXVI       2866
#define MMDCCCLXVII      2867
#define MMDCCCLXVIII     2868
#define MMDCCCLXIX       2869
#define MMDCCCLXX        2870
#define MMDCCCLXXI       2871
#define MMDCCCLXXII      2872
#define MMDCCCLXXIII     2873
#define MMDCCCLXXIV      2874
#define MMDCCCLXXV       2875
#define MMDCCCLXXVI      2876
#define MMDCCCLXXVII     2877
#define MMDCCCLXXVIII    2878
#define MMDCCCLXXIX      2879
#define MMDCCCLXXX       2880
#define MMDCCCLXXXI      2881
#define MMDCCCLXXXII     2882
#define MMDCCCLXXXIII    2883
#define MMDCCCLXXXIV     2884
#define MMDCCCLXXXV      2885
#define MMDCCCLXXXVI     2886
#define MMDCCCLXXXVII    2887
#define MMDCCCLXXXVIII   2888
#define MMDCCCLXXXIX     2889
#define MMDCCCXC         2890
#define MMDCCCXCI        2891
#define MMDCCCXCII       2892
#define MMDCCCXCIII      2893
#define MMDCCCXCIV       2894
#define MMDCCCXCV        2895
#define MMDCCCXCVI       2896
#define MMDCCCXCVII      2897
#define MMDCCCXCVIII     2898
#define MMDCCCXCIX       2899
#define MMCM             2900
#define MMCMI            2901
#define MMCMII           2902
#define MMCMIII          2903
#define MMCMIV           2904
#define MMCMV            2905
#define MMCMVI           2906
#define MMCMVII          2907
#define MMCMVIII         2908
#define MMCMIX           2909
#define MMCMX            2910
#define MMCMXI           2911
#define MMCMXII          2912
#define MMCMXIII         2913
#define MMCMXIV          2914
#define MMCMXV           2915
#define MMCMXVI          2916
#define MMCMXVII         2917
#define MMCMXVIII        2918
#define MMCMXIX          2919
#define MMCMXX           2920
#define MMCMXXI          2921
#define MMCMXXII         2922
#define MMCMXXIII        2923
#define MMCMXXIV         2924
#define MMCMXXV          2925
#define MMCMXXVI         2926
#define MMCMXXVII        2927
#define MMCMXXVIII       2928
#define MMCMXXIX         2929
#define MMCMXXX          2930
#define MMCMXXXI         2931
#define MMCMXXXII        2932
#define MMCMXXXIII       2933
#define MMCMXXXIV        2934
#define MMCMXXXV         2935
#define MMCMXXXVI        2936
#define MMCMXXXVII       2937
#define MMCMXXXVIII      2938
#define MMCMXXXIX        2939
#define MMCMXL           2940
#define MMCMXLI          2941
#define MMCMXLII         2942
#define MMCMXLIII        2943
#define MMCMXLIV         2944
#define MMCMXLV          2945
#define MMCMXLVI         2946
#define MMCMXLVII        2947
#define MMCMXLVIII       2948
#define MMCMXLIX         2949
#define MMCML            2950
#define MMCMLI           2951
#define MMCMLII          2952
#define MMCMLIII         2953
#define MMCMLIV          2954
#define MMCMLV           2955
#define MMCMLVI          2956
#define MMCMLVII         2957
#define MMCMLVIII        2958
#define MMCMLIX          2959
#define MMCMLX           2960
#define MMCMLXI          2961
#define MMCMLXII         2962
#define MMCMLXIII        2963
#define MMCMLXIV         2964
#define MMCMLXV          2965
#define MMCMLXVI         2966
#define MMCMLXVII        2967
#define MMCMLXVIII       2968
#define MMCMLXIX         2969
#define MMCMLXX          2970
#define MMCMLXXI         2971
#define MMCMLXXII        2972
#define MMCMLXXIII       2973
#define MMCMLXXIV        2974
#define MMCMLXXV         2975
#define MMCMLXXVI        2976
#define MMCMLXXVII       2977
#define MMCMLXXVIII      2978
#define MMCMLXXIX        2979
#define MMCMLXXX         2980
#define MMCMLXXXI        2981
#define MMCMLXXXII       2982
#define MMCMLXXXIII      2983
#define MMCMLXXXIV       2984
#define MMCMLXXXV        2985
#define MMCMLXXXVI       2986
#define MMCMLXXXVII      2987
#define MMCMLXXXVIII     2988
#define MMCMLXXXIX       2989
#define MMCMXC           2990
#define MMCMXCI          2991
#define MMCMXCII         2992
#define MMCMXCIII        2993
#define MMCMXCIV         2994
#define MMCMXCV          2995
#define MMCMXCVI         2996
#define MMCMXCVII        2997
#define MMCMXCVIII       2998
#define MMCMXCIX         2999
#define MMM              3000
#define MMMI             3001
#define MMMII            3002
#define MMMIII           3003
#define MMMIV            3004
#define MMMV             3005
#define MMMVI            3006
#define MMMVII           3007
#define MMMVIII          3008
#define MMMIX            3009
#define MMMX             3010
#define MMMXI            3011
#define MMMXII           3012
#define MMMXIII          3013
#define MMMXIV           3014
#define MMMXV            3015
#define MMMXVI           3016
#define MMMXVII          3017
#define MMMXVIII         3018
#define MMMXIX           3019
#define MMMXX            3020
#define MMMXXI           3021
#define MMMXXII          3022
#define MMMXXIII         3023
#define MMMXXIV          3024
#define MMMXXV           3025
#define MMMXXVI          3026
#define MMMXXVII         3027
#define MMMXXVIII        3028
#define MMMXXIX          3029
#define MMMXXX           3030
#define MMMXXXI          3031
#define MMMXXXII         3032
#define MMMXXXIII        3033
#define MMMXXXIV         3034
#define MMMXXXV          3035
#define MMMXXXVI         3036
#define MMMXXXVII        3037
#define MMMXXXVIII       3038
#define MMMXXXIX         3039
#define MMMXL            3040
#define MMMXLI           3041
#define MMMXLII          3042
#define MMMXLIII         3043
#define MMMXLIV          3044
#define MMMXLV           3045
#define MMMXLVI          3046
#define MMMXLVII         3047
#define MMMXLVIII        3048
#define MMMXLIX          3049
#define MMML             3050
#define MMMLI            3051
#define MMMLII           3052
#define MMMLIII          3053
#define MMMLIV           3054
#define MMMLV            3055
#define MMMLVI           3056
#define MMMLVII          3057
#define MMMLVIII         3058
#define MMMLIX           3059
#define MMMLX            3060
#define MMMLXI           3061
#define MMMLXII          3062
#define MMMLXIII         3063
#define MMMLXIV          3064
#define MMMLXV           3065
#define MMMLXVI          3066
#define MMMLXVII         3067
#define MMMLXVIII        3068
#define MMMLXIX          3069
#define MMMLXX           3070
#define MMMLXXI          3071
#define MMMLXXII         3072
#define MMMLXXIII        3073
#define MMMLXXIV         3074
#define MMMLXXV          3075
#define MMMLXXVI         3076
#define MMMLXXVII        3077
#define MMMLXXVIII       3078
#define MMMLXXIX         3079
#define MMMLXXX          3080
#define MMMLXXXI         3081
#define MMMLXXXII        3082
#define MMMLXXXIII       3083
#define MMMLXXXIV        3084
#define MMMLXXXV         3085
#define MMMLXXXVI        3086
#define MMMLXXXVII       3087
#define MMMLXXXVIII      3088
#define MMMLXXXIX        3089
#define MMMXC            3090
#define MMMXCI           3091
#define MMMXCII          3092
#define MMMXCIII         3093
#define MMMXCIV          3094
#define MMMXCV           3095
#define MMMXCVI          3096
#define MMMXCVII         3097
#define MMMXCVIII        3098
#define MMMXCIX          3099
#define MMMC             3100
#define MMMCI            3101
#define MMMCII           3102
#define MMMCIII          3103
#define MMMCIV           3104
#define MMMCV            3105
#define MMMCVI           3106
#define MMMCVII          3107
#define MMMCVIII         3108
#define MMMCIX           3109
#define MMMCX            3110
#define MMMCXI           3111
#define MMMCXII          3112
#define MMMCXIII         3113
#define MMMCXIV          3114
#define MMMCXV           3115
#define MMMCXVI          3116
#define MMMCXVII         3117
#define MMMCXVIII        3118
#define MMMCXIX          3119
#define MMMCXX           3120
#define MMMCXXI          3121
#define MMMCXXII         3122
#define MMMCXXIII        3123
#define MMMCXXIV         3124
#define MMMCXXV          3125
#define MMMCXXVI         3126
#define MMMCXXVII        3127
#define MMMCXXVIII       3128
#define MMMCXXIX         3129
#define MMMCXXX          3130
#define MMMCXXXI         3131
#define MMMCXXXII        3132
#define MMMCXXXIII       3133
#define MMMCXXXIV        3134
#define MMMCXXXV         3135
#define MMMCXXXVI        3136
#define MMMCXXXVII       3137
#define MMMCXXXVIII      3138
#define MMMCXXXIX        3139
#define MMMCXL           3140
#define MMMCXLI          3141
#define MMMCXLII         3142
#define MMMCXLIII        3143
#define MMMCXLIV         3144
#define MMMCXLV          3145
#define MMMCXLVI         3146
#define MMMCXLVII        3147
#define MMMCXLVIII       3148
#define MMMCXLIX         3149
#define MMMCL            3150
#define MMMCLI           3151
#define MMMCLII          3152
#define MMMCLIII         3153
#define MMMCLIV          3154
#define MMMCLV           3155
#define MMMCLVI          3156
#define MMMCLVII         3157
#define MMMCLVIII        3158
#define MMMCLIX          3159
#define MMMCLX           3160
#define MMMCLXI          3161
#define MMMCLXII         3162
#define MMMCLXIII        3163
#define MMMCLXIV         3164
#define MMMCLXV          3165
#define MMMCLXVI         3166
#define MMMCLXVII        3167
#define MMMCLXVIII       3168
#define MMMCLXIX         3169
#define MMMCLXX          3170
#define MMMCLXXI         3171
#define MMMCLXXII        3172
#define MMMCLXXIII       3173
#define MMMCLXXIV        3174
#define MMMCLXXV         3175
#define MMMCLXXVI        3176
#define MMMCLXXVII       3177
#define MMMCLXXVIII      3178
#define MMMCLXXIX        3179
#define MMMCLXXX         3180
#define MMMCLXXXI        3181
#define MMMCLXXXII       3182
#define MMMCLXXXIII      3183
#define MMMCLXXXIV       3184
#define MMMCLXXXV        3185
#define MMMCLXXXVI       3186
#define MMMCLXXXVII      3187
#define MMMCLXXXVIII     3188
#define MMMCLXXXIX       3189
#define MMMCXC           3190
#define MMMCXCI          3191
#define MMMCXCII         3192
#define MMMCXCIII        3193
#define MMMCXCIV         3194
#define MMMCXCV          3195
#define MMMCXCVI         3196
#define MMMCXCVII        3197
#define MMMCXCVIII       3198
#define MMMCXCIX         3199
#define MMMCC            3200
#define MMMCCI           3201
#define MMMCCII          3202
#define MMMCCIII         3203
#define MMMCCIV          3204
#define MMMCCV           3205
#define MMMCCVI          3206
#define MMMCCVII         3207
#define MMMCCVIII        3208
#define MMMCCIX          3209
#define MMMCCX           3210
#define MMMCCXI          3211
#define MMMCCXII         3212
#define MMMCCXIII        3213
#define MMMCCXIV         3214
#define MMMCCXV          3215
#define MMMCCXVI         3216
#define MMMCCXVII        3217
#define MMMCCXVIII       3218
#define MMMCCXIX         3219
#define MMMCCXX          3220
#define MMMCCXXI         3221
#define MMMCCXXII        3222
#define MMMCCXXIII       3223
#define MMMCCXXIV        3224
#define MMMCCXXV         3225
#define MMMCCXXVI        3226
#define MMMCCXXVII       3227
#define MMMCCXXVIII      3228
#define MMMCCXXIX        3229
#define MMMCCXXX         3230
#define MMMCCXXXI        3231
#define MMMCCXXXII       3232
#define MMMCCXXXIII      3233
#define MMMCCXXXIV       3234
#define MMMCCXXXV        3235
#define MMMCCXXXVI       3236
#define MMMCCXXXVII      3237
#define MMMCCXXXVIII     3238
#define MMMCCXXXIX       3239
#define MMMCCXL          3240
#define MMMCCXLI         3241
#define MMMCCXLII        3242
#define MMMCCXLIII       3243
#define MMMCCXLIV        3244
#define MMMCCXLV         3245
#define MMMCCXLVI        3246
#define MMMCCXLVII       3247
#define MMMCCXLVIII      3248
#define MMMCCXLIX        3249
#define MMMCCL           3250
#define MMMCCLI          3251
#define MMMCCLII         3252
#define MMMCCLIII        3253
#define MMMCCLIV         3254
#define MMMCCLV          3255
#define MMMCCLVI         3256
#define MMMCCLVII        3257
#define MMMCCLVIII       3258
#define MMMCCLIX         3259
#define MMMCCLX          3260
#define MMMCCLXI         3261
#define MMMCCLXII        3262
#define MMMCCLXIII       3263
#define MMMCCLXIV        3264
#define MMMCCLXV         3265
#define MMMCCLXVI        3266
#define MMMCCLXVII       3267
#define MMMCCLXVIII      3268
#define MMMCCLXIX        3269
#define MMMCCLXX         3270
#define MMMCCLXXI        3271
#define MMMCCLXXII       3272
#define MMMCCLXXIII      3273
#define MMMCCLXXIV       3274
#define MMMCCLXXV        3275
#define MMMCCLXXVI       3276
#define MMMCCLXXVII      3277
#define MMMCCLXXVIII     3278
#define MMMCCLXXIX       3279
#define MMMCCLXXX        3280
#define MMMCCLXXXI       3281
#define MMMCCLXXXII      3282
#define MMMCCLXXXIII     3283
#define MMMCCLXXXIV      3284
#define MMMCCLXXXV       3285
#define MMMCCLXXXVI      3286
#define MMMCCLXXXVII     3287
#define MMMCCLXXXVIII    3288
#define MMMCCLXXXIX      3289
#define MMMCCXC          3290
#define MMMCCXCI         3291
#define MMMCCXCII        3292
#define MMMCCXCIII       3293
#define MMMCCXCIV        3294
#define MMMCCXCV         3295
#define MMMCCXCVI        3296
#define MMMCCXCVII       3297
#define MMMCCXCVIII      3298
#define MMMCCXCIX        3299
#define MMMCCC           3300
#define MMMCCCI          3301
#define MMMCCCII         3302
#define MMMCCCIII        3303
#define MMMCCCIV         3304
#define MMMCCCV          3305
#define MMMCCCVI         3306
#define MMMCCCVII        3307
#define MMMCCCVIII       3308
#define MMMCCCIX         3309
#define MMMCCCX          3310
#define MMMCCCXI         3311
#define MMMCCCXII        3312
#define MMMCCCXIII       3313
#define MMMCCCXIV        3314
#define MMMCCCXV         3315
#define MMMCCCXVI        3316
#define MMMCCCXVII       3317
#define MMMCCCXVIII      3318
#define MMMCCCXIX        3319
#define MMMCCCXX         3320
#define MMMCCCXXI        3321
#define MMMCCCXXII       3322
#define MMMCCCXXIII      3323
#define MMMCCCXXIV       3324
#define MMMCCCXXV        3325
#define MMMCCCXXVI       3326
#define MMMCCCXXVII      3327
#define MMMCCCXXVIII     3328
#define MMMCCCXXIX       3329
#define MMMCCCXXX        3330
#define MMMCCCXXXI       3331
#define MMMCCCXXXII      3332
#define MMMCCCXXXIII     3333
#define MMMCCCXXXIV      3334
#define MMMCCCXXXV       3335
#define MMMCCCXXXVI      3336
#define MMMCCCXXXVII     3337
#define MMMCCCXXXVIII    3338
#define MMMCCCXXXIX      3339
#define MMMCCCXL         3340
#define MMMCCCXLI        3341
#define MMMCCCXLII       3342
#define MMMCCCXLIII      3343
#define MMMCCCXLIV       3344
#define MMMCCCXLV        3345
#define MMMCCCXLVI       3346
#define MMMCCCXLVII      3347
#define MMMCCCXLVIII     3348
#define MMMCCCXLIX       3349
#define MMMCCCL          3350
#define MMMCCCLI         3351
#define MMMCCCLII        3352
#define MMMCCCLIII       3353
#define MMMCCCLIV        3354
#define MMMCCCLV         3355
#define MMMCCCLVI        3356
#define MMMCCCLVII       3357
#define MMMCCCLVIII      3358
#define MMMCCCLIX        3359
#define MMMCCCLX         3360
#define MMMCCCLXI        3361
#define MMMCCCLXII       3362
#define MMMCCCLXIII      3363
#define MMMCCCLXIV       3364
#define MMMCCCLXV        3365
#define MMMCCCLXVI       3366
#define MMMCCCLXVII      3367
#define MMMCCCLXVIII     3368
#define MMMCCCLXIX       3369
#define MMMCCCLXX        3370
#define MMMCCCLXXI       3371
#define MMMCCCLXXII      3372
#define MMMCCCLXXIII     3373
#define MMMCCCLXXIV      3374
#define MMMCCCLXXV       3375
#define MMMCCCLXXVI      3376
#define MMMCCCLXXVII     3377
#define MMMCCCLXXVIII    3378
#define MMMCCCLXXIX      3379
#define MMMCCCLXXX       3380
#define MMMCCCLXXXI      3381
#define MMMCCCLXXXII     3382
#define MMMCCCLXXXIII    3383
#define MMMCCCLXXXIV     3384
#define MMMCCCLXXXV      3385
#define MMMCCCLXXXVI     3386
#define MMMCCCLXXXVII    3387
#define MMMCCCLXXXVIII   3388
#define MMMCCCLXXXIX     3389
#define MMMCCCXC         3390
#define MMMCCCXCI        3391
#define MMMCCCXCII       3392
#define MMMCCCXCIII      3393
#define MMMCCCXCIV       3394
#define MMMCCCXCV        3395
#define MMMCCCXCVI       3396
#define MMMCCCXCVII      3397
#define MMMCCCXCVIII     3398
#define MMMCCCXCIX       3399
#define MMMCD            3400
#define MMMCDI           3401
#define MMMCDII          3402
#define MMMCDIII         3403
#define MMMCDIV          3404
#define MMMCDV           3405
#define MMMCDVI          3406
#define MMMCDVII         3407
#define MMMCDVIII        3408
#define MMMCDIX          3409
#define MMMCDX           3410
#define MMMCDXI          3411
#define MMMCDXII         3412
#define MMMCDXIII        3413
#define MMMCDXIV         3414
#define MMMCDXV          3415
#define MMMCDXVI         3416
#define MMMCDXVII        3417
#define MMMCDXVIII       3418
#define MMMCDXIX         3419
#define MMMCDXX          3420
#define MMMCDXXI         3421
#define MMMCDXXII        3422
#define MMMCDXXIII       3423
#define MMMCDXXIV        3424
#define MMMCDXXV         3425
#define MMMCDXXVI        3426
#define MMMCDXXVII       3427
#define MMMCDXXVIII      3428
#define MMMCDXXIX        3429
#define MMMCDXXX         3430
#define MMMCDXXXI        3431
#define MMMCDXXXII       3432
#define MMMCDXXXIII      3433
#define MMMCDXXXIV       3434
#define MMMCDXXXV        3435
#define MMMCDXXXVI       3436
#define MMMCDXXXVII      3437
#define MMMCDXXXVIII     3438
#define MMMCDXXXIX       3439
#define MMMCDXL          3440
#define MMMCDXLI         3441
#define MMMCDXLII        3442
#define MMMCDXLIII       3443
#define MMMCDXLIV        3444
#define MMMCDXLV         3445
#define MMMCDXLVI        3446
#define MMMCDXLVII       3447
#define MMMCDXLVIII      3448
#define MMMCDXLIX        3449
#define MMMCDL           3450
#define MMMCDLI          3451
#define MMMCDLII         3452
#define MMMCDLIII        3453
#define MMMCDLIV         3454
#define MMMCDLV          3455
#define MMMCDLVI         3456
#define MMMCDLVII        3457
#define MMMCDLVIII       3458
#define MMMCDLIX         3459
#define MMMCDLX          3460
#define MMMCDLXI         3461
#define MMMCDLXII        3462
#define MMMCDLXIII       3463
#define MMMCDLXIV        3464
#define MMMCDLXV         3465
#define MMMCDLXVI        3466
#define MMMCDLXVII       3467
#define MMMCDLXVIII      3468
#define MMMCDLXIX        3469
#define MMMCDLXX         3470
#define MMMCDLXXI        3471
#define MMMCDLXXII       3472
#define MMMCDLXXIII      3473
#define MMMCDLXXIV       3474
#define MMMCDLXXV        3475
#define MMMCDLXXVI       3476
#define MMMCDLXXVII      3477
#define MMMCDLXXVIII     3478
#define MMMCDLXXIX       3479
#define MMMCDLXXX        3480
#define MMMCDLXXXI       3481
#define MMMCDLXXXII      3482
#define MMMCDLXXXIII     3483
#define MMMCDLXXXIV      3484
#define MMMCDLXXXV       3485
#define MMMCDLXXXVI      3486
#define MMMCDLXXXVII     3487
#define MMMCDLXXXVIII    3488
#define MMMCDLXXXIX      3489
#define MMMCDXC          3490
#define MMMCDXCI         3491
#define MMMCDXCII        3492
#define MMMCDXCIII       3493
#define MMMCDXCIV        3494
#define MMMCDXCV         3495
#define MMMCDXCVI        3496
#define MMMCDXCVII       3497
#define MMMCDXCVIII      3498
#define MMMCDXCIX        3499
#define MMMD             3500
#define MMMDI            3501
#define MMMDII           3502
#define MMMDIII          3503
#define MMMDIV           3504
#define MMMDV            3505
#define MMMDVI           3506
#define MMMDVII          3507
#define MMMDVIII         3508
#define MMMDIX           3509
#define MMMDX            3510
#define MMMDXI           3511
#define MMMDXII          3512
#define MMMDXIII         3513
#define MMMDXIV          3514
#define MMMDXV           3515
#define MMMDXVI          3516
#define MMMDXVII         3517
#define MMMDXVIII        3518
#define MMMDXIX          3519
#define MMMDXX           3520
#define MMMDXXI          3521
#define MMMDXXII         3522
#define MMMDXXIII        3523
#define MMMDXXIV         3524
#define MMMDXXV          3525
#define MMMDXXVI         3526
#define MMMDXXVII        3527
#define MMMDXXVIII       3528
#define MMMDXXIX         3529
#define MMMDXXX          3530
#define MMMDXXXI         3531
#define MMMDXXXII        3532
#define MMMDXXXIII       3533
#define MMMDXXXIV        3534
#define MMMDXXXV         3535
#define MMMDXXXVI        3536
#define MMMDXXXVII       3537
#define MMMDXXXVIII      3538
#define MMMDXXXIX        3539
#define MMMDXL           3540
#define MMMDXLI          3541
#define MMMDXLII         3542
#define MMMDXLIII        3543
#define MMMDXLIV         3544
#define MMMDXLV          3545
#define MMMDXLVI         3546
#define MMMDXLVII        3547
#define MMMDXLVIII       3548
#define MMMDXLIX         3549
#define MMMDL            3550
#define MMMDLI           3551
#define MMMDLII          3552
#define MMMDLIII         3553
#define MMMDLIV          3554
#define MMMDLV           3555
#define MMMDLVI          3556
#define MMMDLVII         3557
#define MMMDLVIII        3558
#define MMMDLIX          3559
#define MMMDLX           3560
#define MMMDLXI          3561
#define MMMDLXII         3562
#define MMMDLXIII        3563
#define MMMDLXIV         3564
#define MMMDLXV          3565
#define MMMDLXVI         3566
#define MMMDLXVII        3567
#define MMMDLXVIII       3568
#define MMMDLXIX         3569
#define MMMDLXX          3570
#define MMMDLXXI         3571
#define MMMDLXXII        3572
#define MMMDLXXIII       3573
#define MMMDLXXIV        3574
#define MMMDLXXV         3575
#define MMMDLXXVI        3576
#define MMMDLXXVII       3577
#define MMMDLXXVIII      3578
#define MMMDLXXIX        3579
#define MMMDLXXX         3580
#define MMMDLXXXI        3581
#define MMMDLXXXII       3582
#define MMMDLXXXIII      3583
#define MMMDLXXXIV       3584
#define MMMDLXXXV        3585
#define MMMDLXXXVI       3586
#define MMMDLXXXVII      3587
#define MMMDLXXXVIII     3588
#define MMMDLXXXIX       3589
#define MMMDXC           3590
#define MMMDXCI          3591
#define MMMDXCII         3592
#define MMMDXCIII        3593
#define MMMDXCIV         3594
#define MMMDXCV          3595
#define MMMDXCVI         3596
#define MMMDXCVII        3597
#define MMMDXCVIII       3598
#define MMMDXCIX         3599
#define MMMDC            3600
#define MMMDCI           3601
#define MMMDCII          3602
#define MMMDCIII         3603
#define MMMDCIV          3604
#define MMMDCV           3605
#define MMMDCVI          3606
#define MMMDCVII         3607
#define MMMDCVIII        3608
#define MMMDCIX          3609
#define MMMDCX           3610
#define MMMDCXI          3611
#define MMMDCXII         3612
#define MMMDCXIII        3613
#define MMMDCXIV         3614
#define MMMDCXV          3615
#define MMMDCXVI         3616
#define MMMDCXVII        3617
#define MMMDCXVIII       3618
#define MMMDCXIX         3619
#define MMMDCXX          3620
#define MMMDCXXI         3621
#define MMMDCXXII        3622
#define MMMDCXXIII       3623
#define MMMDCXXIV        3624
#define MMMDCXXV         3625
#define MMMDCXXVI        3626
#define MMMDCXXVII       3627
#define MMMDCXXVIII      3628
#define MMMDCXXIX        3629
#define MMMDCXXX         3630
#define MMMDCXXXI        3631
#define MMMDCXXXII       3632
#define MMMDCXXXIII      3633
#define MMMDCXXXIV       3634
#define MMMDCXXXV        3635
#define MMMDCXXXVI       3636
#define MMMDCXXXVII      3637
#define MMMDCXXXVIII     3638
#define MMMDCXXXIX       3639
#define MMMDCXL          3640
#define MMMDCXLI         3641
#define MMMDCXLII        3642
#define MMMDCXLIII       3643
#define MMMDCXLIV        3644
#define MMMDCXLV         3645
#define MMMDCXLVI        3646
#define MMMDCXLVII       3647
#define MMMDCXLVIII      3648
#define MMMDCXLIX        3649
#define MMMDCL           3650
#define MMMDCLI          3651
#define MMMDCLII         3652
#define MMMDCLIII        3653
#define MMMDCLIV         3654
#define MMMDCLV          3655
#define MMMDCLVI         3656
#define MMMDCLVII        3657
#define MMMDCLVIII       3658
#define MMMDCLIX         3659
#define MMMDCLX          3660
#define MMMDCLXI         3661
#define MMMDCLXII        3662
#define MMMDCLXIII       3663
#define MMMDCLXIV        3664
#define MMMDCLXV         3665
#define MMMDCLXVI        3666
#define MMMDCLXVII       3667
#define MMMDCLXVIII      3668
#define MMMDCLXIX        3669
#define MMMDCLXX         3670
#define MMMDCLXXI        3671
#define MMMDCLXXII       3672
#define MMMDCLXXIII      3673
#define MMMDCLXXIV       3674
#define MMMDCLXXV        3675
#define MMMDCLXXVI       3676
#define MMMDCLXXVII      3677
#define MMMDCLXXVIII     3678
#define MMMDCLXXIX       3679
#define MMMDCLXXX        3680
#define MMMDCLXXXI       3681
#define MMMDCLXXXII      3682
#define MMMDCLXXXIII     3683
#define MMMDCLXXXIV      3684
#define MMMDCLXXXV       3685
#define MMMDCLXXXVI      3686
#define MMMDCLXXXVII     3687
#define MMMDCLXXXVIII    3688
#define MMMDCLXXXIX      3689
#define MMMDCXC          3690
#define MMMDCXCI         3691
#define MMMDCXCII        3692
#define MMMDCXCIII       3693
#define MMMDCXCIV        3694
#define MMMDCXCV         3695
#define MMMDCXCVI        3696
#define MMMDCXCVII       3697
#define MMMDCXCVIII      3698
#define MMMDCXCIX        3699
#define MMMDCC           3700
#define MMMDCCI          3701
#define MMMDCCII         3702
#define MMMDCCIII        3703
#define MMMDCCIV         3704
#define MMMDCCV          3705
#define MMMDCCVI         3706
#define MMMDCCVII        3707
#define MMMDCCVIII       3708
#define MMMDCCIX         3709
#define MMMDCCX          3710
#define MMMDCCXI         3711
#define MMMDCCXII        3712
#define MMMDCCXIII       3713
#define MMMDCCXIV        3714
#define MMMDCCXV         3715
#define MMMDCCXVI        3716
#define MMMDCCXVII       3717
#define MMMDCCXVIII      3718
#define MMMDCCXIX        3719
#define MMMDCCXX         3720
#define MMMDCCXXI        3721
#define MMMDCCXXII       3722
#define MMMDCCXXIII      3723
#define MMMDCCXXIV       3724
#define MMMDCCXXV        3725
#define MMMDCCXXVI       3726
#define MMMDCCXXVII      3727
#define MMMDCCXXVIII     3728
#define MMMDCCXXIX       3729
#define MMMDCCXXX        3730
#define MMMDCCXXXI       3731
#define MMMDCCXXXII      3732
#define MMMDCCXXXIII     3733
#define MMMDCCXXXIV      3734
#define MMMDCCXXXV       3735
#define MMMDCCXXXVI      3736
#define MMMDCCXXXVII     3737
#define MMMDCCXXXVIII    3738
#define MMMDCCXXXIX      3739
#define MMMDCCXL         3740
#define MMMDCCXLI        3741
#define MMMDCCXLII       3742
#define MMMDCCXLIII      3743
#define MMMDCCXLIV       3744
#define MMMDCCXLV        3745
#define MMMDCCXLVI       3746
#define MMMDCCXLVII      3747
#define MMMDCCXLVIII     3748
#define MMMDCCXLIX       3749
#define MMMDCCL          3750
#define MMMDCCLI         3751
#define MMMDCCLII        3752
#define MMMDCCLIII       3753
#define MMMDCCLIV        3754
#define MMMDCCLV         3755
#define MMMDCCLVI        3756
#define MMMDCCLVII       3757
#define MMMDCCLVIII      3758
#define MMMDCCLIX        3759
#define MMMDCCLX         3760
#define MMMDCCLXI        3761
#define MMMDCCLXII       3762
#define MMMDCCLXIII      3763
#define MMMDCCLXIV       3764
#define MMMDCCLXV        3765
#define MMMDCCLXVI       3766
#define MMMDCCLXVII      3767
#define MMMDCCLXVIII     3768
#define MMMDCCLXIX       3769
#define MMMDCCLXX        3770
#define MMMDCCLXXI       3771
#define MMMDCCLXXII      3772
#define MMMDCCLXXIII     3773
#define MMMDCCLXXIV      3774
#define MMMDCCLXXV       3775
#define MMMDCCLXXVI      3776
#define MMMDCCLXXVII     3777
#define MMMDCCLXXVIII    3778
#define MMMDCCLXXIX      3779
#define MMMDCCLXXX       3780
#define MMMDCCLXXXI      3781
#define MMMDCCLXXXII     3782
#define MMMDCCLXXXIII    3783
#define MMMDCCLXXXIV     3784
#define MMMDCCLXXXV      3785
#define MMMDCCLXXXVI     3786
#define MMMDCCLXXXVII    3787
#define MMMDCCLXXXVIII   3788
#define MMMDCCLXXXIX     3789
#define MMMDCCXC         3790
#define MMMDCCXCI        3791
#define MMMDCCXCII       3792
#define MMMDCCXCIII      3793
#define MMMDCCXCIV       3794
#define MMMDCCXCV        3795
#define MMMDCCXCVI       3796
#define MMMDCCXCVII      3797
#define MMMDCCXCVIII     3798
#define MMMDCCXCIX       3799
#define MMMDCCC          3800
#define MMMDCCCI         3801
#define MMMDCCCII        3802
#define MMMDCCCIII       3803
#define MMMDCCCIV        3804
#define MMMDCCCV         3805
#define MMMDCCCVI        3806
#define MMMDCCCVII       3807
#define MMMDCCCVIII      3808
#define MMMDCCCIX        3809
#define MMMDCCCX         3810
#define MMMDCCCXI        3811
#define MMMDCCCXII       3812
#define MMMDCCCXIII      3813
#define MMMDCCCXIV       3814
#define MMMDCCCXV        3815
#define MMMDCCCXVI       3816
#define MMMDCCCXVII      3817
#define MMMDCCCXVIII     3818
#define MMMDCCCXIX       3819
#define MMMDCCCXX        3820
#define MMMDCCCXXI       3821
#define MMMDCCCXXII      3822
#define MMMDCCCXXIII     3823
#define MMMDCCCXXIV      3824
#define MMMDCCCXXV       3825
#define MMMDCCCXXVI      3826
#define MMMDCCCXXVII     3827
#define MMMDCCCXXVIII    3828
#define MMMDCCCXXIX      3829
#define MMMDCCCXXX       3830
#define MMMDCCCXXXI      3831
#define MMMDCCCXXXII     3832
#define MMMDCCCXXXIII    3833
#define MMMDCCCXXXIV     3834
#define MMMDCCCXXXV      3835
#define MMMDCCCXXXVI     3836
#define MMMDCCCXXXVII    3837
#define MMMDCCCXXXVIII   3838
#define MMMDCCCXXXIX     3839
#define MMMDCCCXL        3840
#define MMMDCCCXLI       3841
#define MMMDCCCXLII      3842
#define MMMDCCCXLIII     3843
#define MMMDCCCXLIV      3844
#define MMMDCCCXLV       3845
#define MMMDCCCXLVI      3846
#define MMMDCCCXLVII     3847
#define MMMDCCCXLVIII    3848
#define MMMDCCCXLIX      3849
#define MMMDCCCL         3850
#define MMMDCCCLI        3851
#define MMMDCCCLII       3852
#define MMMDCCCLIII      3853
#define MMMDCCCLIV       3854
#define MMMDCCCLV        3855
#define MMMDCCCLVI       3856
#define MMMDCCCLVII      3857
#define MMMDCCCLVIII     3858
#define MMMDCCCLIX       3859
#define MMMDCCCLX        3860
#define MMMDCCCLXI       3861
#define MMMDCCCLXII      3862
#define MMMDCCCLXIII     3863
#define MMMDCCCLXIV      3864
#define MMMDCCCLXV       3865
#define MMMDCCCLXVI      3866
#define MMMDCCCLXVII     3867
#define MMMDCCCLXVIII    3868
#define MMMDCCCLXIX      3869
#define MMMDCCCLXX       3870
#define MMMDCCCLXXI      3871
#define MMMDCCCLXXII     3872
#define MMMDCCCLXXIII    3873
#define MMMDCCCLXXIV     3874
#define MMMDCCCLXXV      3875
#define MMMDCCCLXXVI     3876
#define MMMDCCCLXXVII    3877
#define MMMDCCCLXXVIII   3878
#define MMMDCCCLXXIX     3879
#define MMMDCCCLXXX      3880
#define MMMDCCCLXXXI     3881
#define MMMDCCCLXXXII    3882
#define MMMDCCCLXXXIII   3883
#define MMMDCCCLXXXIV    3884
#define MMMDCCCLXXXV     3885
#define MMMDCCCLXXXVI    3886
#define MMMDCCCLXXXVII   3887
#define MMMDCCCLXXXVIII  3888
#define MMMDCCCLXXXIX    3889
#define MMMDCCCXC        3890
#define MMMDCCCXCI       3891
#define MMMDCCCXCII      3892
#define MMMDCCCXCIII     3893
#define MMMDCCCXCIV      3894
#define MMMDCCCXCV       3895
#define MMMDCCCXCVI      3896
#define MMMDCCCXCVII     3897
#define MMMDCCCXCVIII    3898
#define MMMDCCCXCIX      3899
#define MMMCM            3900
#define MMMCMI           3901
#define MMMCMII          3902
#define MMMCMIII         3903
#define MMMCMIV          3904
#define MMMCMV           3905
#define MMMCMVI          3906
#define MMMCMVII         3907
#define MMMCMVIII        3908
#define MMMCMIX          3909
#define MMMCMX           3910
#define MMMCMXI          3911
#define MMMCMXII         3912
#define MMMCMXIII        3913
#define MMMCMXIV         3914
#define MMMCMXV          3915
#define MMMCMXVI         3916
#define MMMCMXVII        3917
#define MMMCMXVIII       3918
#define MMMCMXIX         3919
#define MMMCMXX          3920
#define MMMCMXXI         3921
#define MMMCMXXII        3922
#define MMMCMXXIII       3923
#define MMMCMXXIV        3924
#define MMMCMXXV         3925
#define MMMCMXXVI        3926
#define MMMCMXXVII       3927
#define MMMCMXXVIII      3928
#define MMMCMXXIX        3929
#define MMMCMXXX         3930
#define MMMCMXXXI        3931
#define MMMCMXXXII       3932
#define MMMCMXXXIII      3933
#define MMMCMXXXIV       3934
#define MMMCMXXXV        3935
#define MMMCMXXXVI       3936
#define MMMCMXXXVII      3937
#define MMMCMXXXVIII     3938
#define MMMCMXXXIX       3939
#define MMMCMXL          3940
#define MMMCMXLI         3941
#define MMMCMXLII        3942
#define MMMCMXLIII       3943
#define MMMCMXLIV        3944
#define MMMCMXLV         3945
#define MMMCMXLVI        3946
#define MMMCMXLVII       3947
#define MMMCMXLVIII      3948
#define MMMCMXLIX        3949
#define MMMCML           3950
#define MMMCMLI          3951
#define MMMCMLII         3952
#define MMMCMLIII        3953
#define MMMCMLIV         3954
#define MMMCMLV          3955
#define MMMCMLVI         3956
#define MMMCMLVII        3957
#define MMMCMLVIII       3958
#define MMMCMLIX         3959
#define MMMCMLX          3960
#define MMMCMLXI         3961
#define MMMCMLXII        3962
#define MMMCMLXIII       3963
#define MMMCMLXIV        3964
#define MMMCMLXV         3965
#define MMMCMLXVI        3966
#define MMMCMLXVII       3967
#define MMMCMLXVIII      3968
#define MMMCMLXIX        3969
#define MMMCMLXX         3970
#define MMMCMLXXI        3971
#define MMMCMLXXII       3972
#define MMMCMLXXIII      3973
#define MMMCMLXXIV       3974
#define MMMCMLXXV        3975
#define MMMCMLXXVI       3976
#define MMMCMLXXVII      3977
#define MMMCMLXXVIII     3978
#define MMMCMLXXIX       3979
#define MMMCMLXXX        3980
#define MMMCMLXXXI       3981
#define MMMCMLXXXII      3982
#define MMMCMLXXXIII     3983
#define MMMCMLXXXIV      3984
#define MMMCMLXXXV       3985
#define MMMCMLXXXVI      3986
#define MMMCMLXXXVII     3987
#define MMMCMLXXXVIII    3988
#define MMMCMLXXXIX      3989
#define MMMCMXC          3990
#define MMMCMXCI         3991
#define MMMCMXCII        3992
#define MMMCMXCIII       3993
#define MMMCMXCIV        3994
#define MMMCMXCV         3995
#define MMMCMXCVI        3996
#define MMMCMXCVII       3997
#define MMMCMXCVIII      3998
#define MMMCMXCIX        3999
/* finis numerorum generatorum */

#define imprimere     printf
#define liberare         free
#define memoriae_allocare    malloc
#define exire                exit

#define interior         static
#define hic_manens     static
#define universalis static

#define FILUM FILE

nomen insignatus character    i8;
nomen insignatus brevis         i16;
nomen insignatus integer       i32;
nomen insignatus longus longus    i64;

nomen signatus character    s8;
nomen signatus brevis            s16;
nomen signatus integer         s32;
nomen signatus longus longus    s64;

nomen fluitans                  f32;
nomen duplex                         f64;

nomen integer                    b32;

nomen size_t                                 memoriae_index;

#endif /* LATINA_H */
#line 1 "include/piscina.h"
/* piscina.h - arena memoriae: liberatio tota semel (arena, pool) */
#ifndef PISCINA_H
#define PISCINA_H




/* ===============================================
 * Creatio
 * =============================================== */

nomen structura Piscina Piscina;

/* PiscinaNotatio - nota pro mark/reset pattern
 * Captat statum piscinam ut postea reficere possit
 */
nomen structura PiscinaNotatio {
            vacuum* alveus_nunc;   /* Index ad alveum currentem */
    memoriae_index  positus;       /* Offset in alveo */
} PiscinaNotatio;

Piscina*
piscina_generare_dynamicum (
          constans character* piscinae_titulum,
              memoriae_index  mensura_alvei_initia);

Piscina*
piscina_generare_certae_magnitudinis (
        constans character* piscinae_titulum,
            memoriae_index  mensura_buffer);


/* ===============================================
 * Destructio
 * =============================================== */

vacuum
piscina_destruere (
        Piscina* piscina);


/* ===============================================
 * Allocatio - fatalis si fallit
 *
 * piscina_allocare ordinat ad PISCINA_ORDINATIO_ORDINARIA (VIII):
 * satis pro omni typo domus (indices, i64/s64, f64), sicut malloc.
 * Octeti soli (textus) arte stipari possunt per
 * piscina_allocare_ordinatum(piscina, mensura, I). Ante 2026-10-05
 * ordinatio ordinaria erat I: membra latiora non ordinata - mores
 * indefiniti in C, quos sanitas 'alignment' capit.
 * =============================================== */

#define PISCINA_ORDINATIO_ORDINARIA VIII

vacuum*
piscina_allocare (
                         Piscina* piscina,
                  memoriae_index  mensura);

vacuum*
piscina_allocare_ordinatum (
                         Piscina* piscina,
                  memoriae_index  mensura,
                  memoriae_index  ordinatio);


/* ===============================================
 * Allocatio - redde NIHIL si defectu
 * =============================================== */

vacuum*
piscina_conari_allocare (
                         Piscina* piscina,
                  memoriae_index  mensura);

vacuum*
piscina_conari_allocare_ordinatum (
                         Piscina* piscina,
                  memoriae_index  mensura,
                  memoriae_index  ordinatio);


/* ===============================================
 * Ampliatio - allocationem augere sine copia (2026-10-21)
 *
 * piscina_conari_ampliare: allocationem 'datum' (mensura_vetus
 * octetorum EXACTE, ut allocata est) ad mensura_nova augere. Viae
 * duae:
 *   I.  allocatio ULTIMA alvei currentis et spatium suppetit: in
 *       loco augetur - redde idem 'datum'.
 *   II. allocatio SOLA alvei currentis (ab initio alvei usque ad
 *       finem usus), piscina dynamica: alveus ipse per realloc
 *       augetur - redde monstratorem fortasse MOTUM, contentis
 *       servatis.
 * Aliter NIHIL, allocatione intacta: vocans novam allocat et copiat,
 * ut antea. Numerus allocationum non crescit (allocatio eadem est).
 *
 * CUR: aedificator chordae duplicando crescit, et arena buffera
 * vetera numquam reddit - scriptura STML magna III.VI x textum
 * consumebat (materia/fontes/materia_arbor.worklog.md 2026-10-21).
 *
 * CAUTIO viae II: monstratores in 'datum' veterem post motum
 * PENDENT - memoria liberata est, non in arena servata. Solus
 * possessor allocationis eos tenere debet (aedificator: spectatio
 * valet solum usque ad mutationem proximam). Sub -DPISCINA_VENENUM=1
 * via II SEMPER movet et buffer vetus veneno implet ante
 * liberationem.
 * =============================================== */

vacuum*
piscina_conari_ampliare (
                         Piscina* piscina,
                          vacuum* datum,
                  memoriae_index  mensura_vetus,
                  memoriae_index  mensura_nova);


/* ===============================================
 * Cyclus Vitae
 * =============================================== */

vacuum
piscina_vacare (
        Piscina* piscina);


/* ===============================================
 * Quaestio
 * =============================================== */

memoriae_index
piscina_summa_usus (
        constans Piscina* piscina);

memoriae_index
piscina_summa_inutilis_allocatus (
        constans Piscina* piscina);

memoriae_index
piscina_reliqua_antequam_cresca_alvei (
        constans Piscina* piscina);

memoriae_index
piscina_summa_apex_usus (
        constans Piscina* piscina);

/* Numerus alveorum (alvei omnes, ab primo). Cum summa_usus +
 * summa_inutilis_allocatus imaginem memoriae dat: quot alvei,
 * quantum commissum (usus + inutilis), quantum otiosum. */
memoriae_index
piscina_numerus_alveorum (
        constans Piscina* piscina);

/* Numerus allocationum successarum ab ortu piscinae (reficere eum
 * non minuit - historia est, non status). Instrumentis: piscina
 * allocationibus, non octetis, ligata est (RP 2.4 - Xar per
 * lexema quattuor), ergo numerus ipse mensura celeritatis est. */
memoriae_index
piscina_numerus_allocationum (
        constans Piscina* piscina);


/* ===============================================
 * Notatio - mark/reset pattern
 * =============================================== */

/* piscina_notare - Captat statum currentem
 * "Notare positionem currentem pro refectione postea"
 *
 * Usus: PiscinaNotatio nota = piscina_notare(piscina);
 *       ... allocare temporaria ...
 *       piscina_reficere(piscina, nota);
 */
PiscinaNotatio
piscina_notare (
        Piscina* piscina);

/* piscina_reficere - Reficit statum ad notationem
 * "Reficere piscinam ad statum notatum"
 *
 * Omnia allocata post notationem erunt invalida! Memoria NON
 * liberatur nec deletur: lectio post refectionem valores veteres
 * saepe adhuc videt, ergo vitium tacitum est. Modus probandi:
 * -DPISCINA_VENENUM=1 octetos liberatos 0xA5 implet (porta
 * tools/venenum_probare.sh).
 */
vacuum
piscina_reficere (
               Piscina* piscina,
        PiscinaNotatio  notatio);

/* piscina_potesne_allocare - Verificat si allocatio possibilis
 * "Potesne allocare hanc mensuram sine crescentia?"
 *
 * Utile pro piscinis certae magnitudinis
 * Redde: VERUM si allocatio in alveo nunc capit
 */
b32
piscina_potesne_allocare (
        constans Piscina* piscina,
          memoriae_index  mensura);

#endif
#line 1 "include/sors.h"
/* sors.h - Numeri pseudo-fortuiti SEMINABILES et deterministici
 *
 * Idem semen = eadem series in omni machina, compilatore et versione:
 * integri soli (PCG32 pro rivo, SplitMix64 pro semine expandendo), ergo
 * replay (ictus aspergilli), artificia proceduralia et probationes
 * fuzzing reproducibiles sunt. Distincta a moneta (/dev/urandom pro
 * identitatibus - tuta sed NON seminabilis).
 *
 * Sors valor purus est (XVI octeti): sine piscina, sine statu globali;
 * copiatur et in ictu servatur libere.
 *
 * USUS:
 *   Sors s;
 *   sors_seminare(&s, semen, ZEPHYRUM);
 *   x = sors_intra(&s, C);            (* [0, C) sine inclinatione *)
 *   Sors ictus = sors_derivare(&s, numerus_ictus);   (* rivus filius *)
 */
/* <aedilis corpus="lib/sors.c"/> */
#ifndef SORS_H
#define SORS_H



nomen structura {
    i64 status;
    i64 incrementum;   /* impar semper - rivum (seriem) eligit */
} Sors;

/* semen: quilibet valor (SplitMix64 eum miscet); series: numerus rivi
 * independentis (0, 1, 2...) - eadem semen, series diversae = rivi
 * disiuncti */
vacuum
sors_seminare (
    Sors* s,
     i64  semen,
     i64  series);

/* rivus filius ex parente et clave - PURUS in parente (parens non
 * mutatur): filius clavis k idem est quotcumque alii ante derivati
 * sunt. Pro seminibus per ictum, per artificium, per casum
 * probationis */
Sors
sors_derivare (
    constans Sors* s,
              i64  clavis);

/* XXXII bits */
i32
sors_proximum (
    Sors* s);

/* [0, limes) sine inclinatione (Lemire); limes 0 -> 0 */
i32
sors_intra (
    Sors* s,
     i32  limes);

/* [imum, summum] inclusive; imum > summum -> imum */
s32
sors_inter (
    Sors* s,
     s32  imum,
     s32  summum);

/* [0, 1) ex LIII bits */
f64
sors_f64 (
    Sors* s);

/* [0, 1) ex XXIV bits */
f32
sors_f32 (
    Sors* s);

/* VERUM cum probabilitate numerator/denominator; denominator 0 ->
 * FALSUM */
b32
sors_casu (
    Sors* s,
     i32  numerator,
     i32  denominator);

/* Fisher-Yates: numerus elementa magnitudinis 'magnitudo_elementi'
 * permutat (octeti permutantur - nulla allocatio) */
vacuum
sors_miscere (
      Sors* s,
    vacuum* elementa,
       i32  numerus,
       i32  magnitudo_elementi);

/* LEGATUM: LCG classicus ANSI (status * 1103515245 + 12345) - statum
 * provehit et reddit. Ut probationes totalitatis bibliotheca utantur
 * sine casibus generatis mutatis */
i32
sors_lcg_classicus (
    i32* status);

#endif /* SORS_H */
#line 1 "include/chorda.h"
/* chorda.h - chorda: mensura + datum, SINE NUL (string slice) */
#ifndef CHORDA_H
#define CHORDA_H





/* ==================================================
 * Creatio
 * ================================================== */

nomen structura chorda {
    i32  mensura;
     i8* datum;
} chorda;


/* ==================================================
 * Constructores
 * ================================================== */

chorda
chorda_ex_literis (
                  constans character* litterae,
                             Piscina* piscina);

chorda
chorda_ex_buffer (
     i8* buffer,
    i32  mensura);

chorda
chorda_sectio (
          chorda s,
             i32 initium,
             i32 finis);

chorda
chorda_transcribere (
         chorda  s,
        Piscina* piscina);

chorda
chorda_concatenare (
         chorda  a,
         chorda  b,
        Piscina* piscina);

chorda
chorda_praecidi_laterale (
         chorda  s,
        Piscina* piscina);


/* ==================================================
 * Divisio
 * ================================================= */

nomen structura {
    chorda* elementa;
       i32  numerus;
} chorda_fissio_fructus;

chorda_fissio_fructus
chorda_fissio (
           chorda  s,
        character  delim,
          Piscina* piscina);

/* chorda_fissio_chorda - Dividere chordam per delimitatorem chorda
 * Similis chorda_fissio sed delimitator est chorda, non character
 */
chorda_fissio_fructus
chorda_fissio_chorda (
         chorda  s,
         chorda  delim,
        Piscina* piscina);

/* chorda_iungere - Iungere array chordarum cum separatore
 * elementa: array chordarum
 * numerus: numerus elementorum in array
 * separator: chorda inter elementa (potest esse vacua)
 * Redde: Nova chorda iuncta (allocata ex piscina)
 */
chorda
chorda_iungere (
         chorda* elementa,
            i32  numerus,
         chorda  separator,
        Piscina* piscina);


/* ==================================================
 * Comparatio
 * ================================================= */

b32
chorda_aequalis (
        chorda a,
        chorda b);

b32
chorda_aequalis_literis (
                    chorda  s,
        constans character* cstr);

b32
chorda_aequalis_case_insensitivus (
        chorda a,
        chorda b);

s32
chorda_comparare (
        chorda a,
        chorda b);


/* ==================================================
 * Quaestio
 * ================================================= */

b32
chorda_continet (
        chorda fenum,
        chorda acus);

b32
chorda_incipit (
        chorda s,
        chorda prefixum);

b32
chorda_terminatur (
        chorda s,
        chorda suffixum);

/* chorda_invenire - Invenire primam occurrentiam acus in fenum
 * Redde: sectionem CONGRUENTEM solam (mensura = acus.mensura, datum
 *        intra fenum), NON reliquum fenum ut strstr; chorda vacua
 *        {0, NIHIL} si non inventus. Acus vacua -> fenum totum.
 *        Pro reliquo: chorda_invenire_index + chorda_sectio; pro
 *        inventum/non: chorda_continet.
 */
chorda
chorda_invenire (
        chorda fenum,
        chorda acus);

/* chorda_invenire_index - Invenire positionem acus in fenum
 * Redde: Index (0-based) primae occurrentiae, vel -1 si non inventus
 */
s32
chorda_invenire_index (
        chorda fenum,
        chorda acus);

/* chorda_invenire_ultimum - Invenire ultimam occurrentiam acus in fenum
 * Redde: sectionem congruentem ultimam (ut chorda_invenire, non
 *        reliquum), vel chorda vacua si non inventus
 */
chorda
chorda_invenire_ultimum (
        chorda fenum,
        chorda acus);

/* chorda_invenire_ultimum_index - Invenire positionem ultimae occurrentiae
 * Redde: Index (0-based) ultimae occurrentiae, vel -1 si non inventus
 */
s32
chorda_invenire_ultimum_index (
        chorda fenum,
        chorda acus);

i32
chorda_numerare_occurrentia (
        chorda fenum,
        chorda acus);


/* ==================================================
 * Manipulatio
 * ================================================= */

chorda
chorda_praecidere (
        chorda s);

chorda
chorda_minuscula (
         chorda  s,
        Piscina* piscina);

chorda
chorda_maiuscula (
         chorda  s,
        Piscina* piscina);

/* chorda_praecidere_sinistram - Praecidere spatium album a sinistra
 * Redde: Vista (non allocatio) ad chordam sine spatio album initiali
 */
chorda
chorda_praecidere_sinistram (
        chorda s);

/* chorda_praecidere_dextram - Praecidere spatium album a dextra
 * Redde: Vista (non allocatio) ad chordam sine spatio album finali
 */
chorda
chorda_praecidere_dextram (
        chorda s);

/* chorda_substituere - Substituere omnes occurrentias antiqui cum novo
 * Redde: Nova chorda cum substitutionibus (allocata ex piscina)
 */
chorda
chorda_substituere (
          chorda  s,
          chorda  antiquum,
          chorda  novum,
         Piscina* piscina);

/* chorda_invertere - Invertere ordinem characterum
 * Redde: Nova chorda inversa (allocata ex piscina)
 */
chorda
chorda_invertere (
         chorda  s,
        Piscina* piscina);

/* chorda_duplicare - Repetere chordam n vicibus
 * Redde: Nova chorda cum repetitionibus (allocata ex piscina)
 */
chorda
chorda_duplicare (
         chorda  s,
            i32  numerus,
        Piscina* piscina);


/* ==================================================
 * Convenientia
 * ================================================= */

character*
chorda_ut_cstr (
         chorda  s,
        Piscina* piscina);

/* chorda_ut_s32 - Convertere chordam ad integrum signatum (basis X)
 *
 * TEXTUS -> NUMERUS pro chorda (atoi/strtol in c.datum ULTRA
 * mensuram legunt: chorda NUL finale non fert). Tota chorda consumi
 * debet: signum optionale, cifrae, nihil post (spatia ducentia
 * tolerantur, ut strtol). RECUSAT: vacuam, NULLUM insertum, sordes
 * post numerum ("12x"), extra fines s32. Pro LXIV bitis:
 * chorda_ut_s64; praefixum numericum ("p003" -> III): chorda_sectio
 * prius.
 *
 * Redde: VERUM si conversa (fructus solum tunc positus)
 */
b32
chorda_ut_s32 (
        chorda  s,
           s32* fructus);

/* chorda_ut_i32 - Ut chorda_ut_s32, sed insignatum: signum '-'
 * recusat, fines 0..4294967295.
 *
 * Redde: VERUM si conversa
 */
b32
chorda_ut_i32 (
          chorda  s,
             i32* fructus);

/* chorda_ut_f64 - Convertere chordam ad numerum fluitantem (strtod
 * super copiam terminatam): tota chorda consumi debet; recusat
 * vacuam, NULLUM insertum, sordes post numerum.
 *
 * Redde: VERUM si conversa
 */
b32
chorda_ut_f64 (
        chorda  s,
           f64* fructus);

/* chorda_ex_s32 - Convertere integrum signatum ad chordam
 * Redde: Nova chorda (allocata ex piscina)
 */
chorda
chorda_ex_s32 (
            s32  numerus,
        Piscina* piscina);

/* chorda_ex_f64 - Convertere numerum puncta fluitantia ad chordam
 * praecisio: numerus locorum decimalium
 * Redde: Nova chorda (allocata ex piscina)
 */
chorda
chorda_ex_f64 (
            f64  numerus,
            i32  praecisio,
        Piscina* piscina);

/* chorda_ut_s64 - Convertere chordam ad integrum LXIV bitorum
 *
 * Omnes cifrae, signum optionale, nihil aliud; zephyra ducentia sine
 * pondere. RECUSAT: NULLUM insertum (chorda terminatorem non fert,
 * ergo cstr eam truncaret), sordes post numerum, superfluitas (limes
 * LEXICE confertur - strtoll sub -std=c89 latet).
 *
 * Redde: VERUM si conversa
 */
b32
chorda_ut_s64 (
         chorda  s,
            s64* fructus);

/* chorda_ex_s64 - Convertere integrum LXIV bitorum ad chordam
 * Redde: Nova chorda (allocata ex piscina)
 */
chorda
chorda_ex_s64 (
            s64  numerus,
        Piscina* piscina);

/* chorda_ex_f64_exacta - Forma quae ITER REDITUS fert ('%.17g')
 *
 * chorda_ex_f64 praecisionem decimalem FIXAM scribit, ergo 1e300 et
 * 1e-20 per eam pereunt. Haec forma legi potest et eundem duplicem
 * reddere.
 *
 * Redde: Nova chorda (allocata ex piscina), vacua si defectu
 */
chorda
chorda_ex_f64_exacta (
            f64  numerus,
        Piscina* piscina);

/* chorda_character_ad - Extrahere singularem characterem ut chordam
 * Redde: Chorda longitudinis 1, vel vacua si index extra limites
 */
chorda
chorda_character_ad (
         chorda  s,
            i32  index,
        Piscina* piscina);

/* chorda_vacua - Verificare si chorda vacua est
 * Redde: VERUM si datum == NIHIL vel mensura == 0
 */
b32
chorda_vacua (
        chorda s);


/* ==================================================
 * Conversio Casus
 * ================================================= */

/* chorda_pascalis - Convertere ad PascalCase
 * "hello world" → "HelloWorld"
 * "getElementById" → "GetElementById"
 */
chorda
chorda_pascalis (
         chorda  s,
        Piscina* piscina);

/* chorda_camelus - Convertere ad camelCase
 * "hello world" → "helloWorld"
 * "getElementById" → "getElementById"
 */
chorda
chorda_camelus (
         chorda  s,
        Piscina* piscina);

/* chorda_serpens - Convertere ad snake_case
 * "HelloWorld" → "hello_world"
 * "getElementById" → "get_element_by_id"
 */
chorda
chorda_serpens (
         chorda  s,
        Piscina* piscina);

/* chorda_kebab - Convertere ad kebab-case
 * "HelloWorld" → "hello-world"
 * "getElementById" → "get-element-by-id"
 */
chorda
chorda_kebab (
         chorda  s,
        Piscina* piscina);

/* chorda_pascalis_serpens - Convertere ad Pascal_Snake_Case
 * "hello world" → "Hello_World"
 * "getElementById" → "Get_Element_By_Id"
 */
chorda
chorda_pascalis_serpens (
         chorda  s,
        Piscina* piscina);


/* ==================================================
 * Formatatio
 * ================================================= */

/* chorda_ex_bytes_legibilis - Convertere bytes ad formam legibilem
 * Exempla:
 *   1024      → "1.0 KB"
 *   1536      → "1.5 KB"
 *   1048576   → "1.0 MB"
 *   1073741824 → "1.0 GB"
 */
chorda
chorda_ex_bytes_legibilis (
            i64  bytes,
        Piscina* piscina);


/* ==================================================
 * Friatio
 * ================================================= */

i32
chorda_friare (
        chorda s);

#endif /* CHORDA_H */
#line 1 "include/anulus.h"
/* anulus.h - Descriptio anuli: operationes elementorum per tabulam
 * functionum
 *
 * Bibliothecae algebraicae (matrix, et futurae) super quemlibet anulum
 * domus operantur per hanc tabulam: elementa opaca magnitudinis datae,
 * operationes per indices functionum. Tres anuli parati: Z (magnus), Q
 * (fractio, corpus), Z[t, t^-1] (polynomium, littera 't').
 *
 * Operationes b32 reddunt: FALSUM si operatio elementi refutat
 * (polynomium: exponens extra fines; divisio exacta non exacta) -
 * exitus tunc non tangitur. Effectus in piscina data vivunt;
 * transcribe copiam PROFUNDAM facit (pro piscinis temporariis
 * reficiendis).
 *
 * USUS:
 *   constans Anulus* z = &ANULUS_INTEGRORUM;
 *   Magnus a = magnus_ex_s64(VI);
 *   Magnus b = magnus_ex_s64(VII);
 *   Magnus c;
 *   (vacuum)z->multiplica(z, &a, &b, piscina, &c);
 *
 * Vide lib/anulus.worklog.md.
 */
/* <aedilis corpus="lib/anulus.c"/> */
#ifndef ANULUS_H
#define ANULUS_H





nomen structura Anulus Anulus;

/* Omnis functio descriptionem ipsam primam accipit (anulus): anuli cum
 * parametris (Z/n: modulus in contextu) eadem tabula utuntur. */
structura Anulus {
    constans character* titulus;      /* "Z", "Q", "Z[t,t^-1]" */
        memoriae_index  mensura;      /* octeti elementi */
                   b32  corpus;       /* non nulli invertibiles */

    vacuum (*nullum) (
        constans Anulus* anulus,
        vacuum* exitus);
    vacuum (*unum) (
        constans Anulus* anulus,
        Piscina* piscina,
         vacuum* exitus);
    b32 (*est_nullum) (
        constans Anulus* anulus,
        constans vacuum* a);
    /* elementum sine memoria externa (totum in structura): Z in s64, Q
     * numerator et denominator in s64, Z[t] nullum solum. Algorithmi
     * hoc ad viam parvam (sine piscinis temporariis) eligendam
     * utuntur. */
    b32 (*parvum) (
        constans Anulus* anulus,
        constans vacuum* a);
    b32 (*aequalis) (
        constans Anulus* anulus,
        constans vacuum* a,
        constans vacuum* b);
    b32 (*adde) (
        constans Anulus* anulus,
        constans vacuum* a,
        constans vacuum* b,
                Piscina* piscina,
                 vacuum* exitus);
    b32 (*subtrahe) (
        constans Anulus* anulus,
        constans vacuum* a,
        constans vacuum* b,
                Piscina* piscina,
                 vacuum* exitus);
    b32 (*multiplica) (
        constans Anulus* anulus,
        constans vacuum* a,
        constans vacuum* b,
                Piscina* piscina,
                 vacuum* exitus);
    /* a / b in anulo: FALSUM si b nullus aut b non dividit a */
    b32 (*divide_exacte) (
        constans Anulus* anulus,
        constans vacuum* a,
        constans vacuum* b,
                Piscina* piscina,
                 vacuum* exitus);
    vacuum (*transcribe) (
        constans Anulus* anulus,
        constans vacuum* a,
                Piscina* piscina,
                 vacuum* exitus);
    chorda (*ad_chordam) (
        constans Anulus* anulus,
        constans vacuum* a,
                Piscina* piscina);
    b32 (*ex_chorda) (
        constans Anulus* anulus,
          chorda  textus,
        Piscina*  piscina,
         vacuum*  exitus);

    /* Anuli Euclidei solum (NIHIL aliter: Q, Z[t, t^-1]) */
    /* g = u a + v b, g normalis (Z: g >= 0; (0, 0) -> 0) */
    b32 (*divisor_communis) (
        constans Anulus* anulus,
        constans vacuum* a,
        constans vacuum* b,
                Piscina* piscina,
                 vacuum* g,
                 vacuum* u,
                 vacuum* v);
    /* a = q b + r, r reductus (Z: 0 <= r < |b|); FALSUM si b nullus */
    b32 (*divide_cum_residuo) (
        constans Anulus* anulus,
        constans vacuum* a,
        constans vacuum* b,
                Piscina* piscina,
                 vacuum* q,
                 vacuum* r);
    /* norma Euclidea: -1, 0, +1 sicut N(a) <, =, > N(b) (Z: |a|
     * ad |b|); residuum divisionis normam stricte minorem habet quam
     * divisor */
    s32 (*compara_normam) (
        constans Anulus* anulus,
        constans vacuum* a,
        constans vacuum* b,
                Piscina* piscina);

    /* parametra anuli (Z/n: modulus); NIHIL pro Z, Q, Z[t] */
    constans vacuum* contextus;
    /* anulus integer (sine divisoribus nullius): Z, Q, Z[t] VERUM; Z/n
     * sse n primus. Eliminatio (Bareiss: determinans, gradus, nucleus)
     * solum super anulum integrum valet - Z/6 [0,3,3; 4,4,5; 5,5,5]
     * cardine 4 (divisore nullius) columnam totam necabat, det 0 pro 3
     * (recensio anulus-I). */
    b32 integrum;

    /* anuli ORDINATI solum (NIHIL aliter: Z[t, t^-1], Z/n,
     * cyclotomia, extensio sine radice electa): signum a, -1 / 0 / +1;
     * FALSUM si refutatum. Geometria exacta (quaternio: angulus,
     * directio proxima) per quadrata et hoc signum comparat. */
    b32 (*signum) (
        constans Anulus* anulus,
        constans vacuum* a,
                Piscina* piscina,
                    s32* exitus);
};

/* Z: elementa Magnus */
extern constans Anulus ANULUS_INTEGRORUM;

/* Q: elementa Fractio (corpus) */
extern constans Anulus ANULUS_RATIONALIUM;

/* Z[t, t^-1]: elementa Polynomium, textus littera 't' */
extern constans Anulus ANULUS_POLYNOMIORUM;

/* Z/n (2 <= n < 2^32): elementa i32 (residua 0 <= x < n, congruentia),
 * corpus et integrum sse n primus; divide_exacte per inversam (FALSUM
 * si divisor non invertibilis). Descriptio in piscina vivit; NIHIL si
 * n < 2. Matrices comparantur per INDICEM descriptionis: una descriptio
 * pro quoque modulo (duae Z/7 anuli diversi sunt). */
constans Anulus*
anulus_residuorum (
         i32  n,
     Piscina* piscina);

#endif /* ANULUS_H */
#line 1 "include/contractio.h"
/* contractio.h - Retia tensorum et contractio eorum EXACTA
 *
 * Rete = indices (dimensio d >= 1) et tensores super indices
 * distinctos; quisque index in duobus tensoribus exacte (rete
 * clausum) summatur. Contractio valorem retis reddit: summa super
 * omnes assignationes indicum producti elementorum.
 *
 * STRUCTURA SEPARATA A VALORIBUS. Rete et ordo eius semel
 * aedificantur; valores per exsecutionem dantur. Unum rete, unus
 * ordo, una officina omnibus punctis et primis serviunt.
 *
 * ORDO. contractio_ordinare ordinem binarium deterministicum eligit
 * (v1: avidus, clavis exacta infra) et omnem tensorem intermedium in
 * una tabula (slab) disponit - offsets fixi per vitam, primum aptum.
 * Magnitudo tabulae in octetis ANTE allocationem nota est (sumptus);
 * officina semel allocatur et supra limitem vocantis refutatur, non
 * abortitur. Exsecutio calida deinde nihil allocat.
 *
 * CLAVIS AVIDA. Inter paria tensorum vivorum quae indicem saltem unum
 * communem habent, minimum (elementa effectus, saturata; deinde id
 * minor; deinde id maior). Effectus id proximum accipit (tensores
 * initiales 0 .. n - 1, intermedii n, n + 1, ...). Si nullum par
 * indicem communem habet (componentes disiunctae, scalares), eadem
 * clavis super OMNIA paria (productum externum). Clavis ab id
 * indicum non pendet: renumeratio indicum ordinem et sumptus non
 * mutat; ordo insertionis tensorum sumptus mutare potest.
 *
 * TENSOR INTERMEDIUS super indices non contractos, ordine id
 * ascendente; index ULTIMUS celerrimus (ut valores initiales).
 *
 * DUO GRADUS, UNUM RESPONSUM. Gradus calidus: residua i32 modulo n
 * (2 <= n < 2^32; accumulator duorum verborum, nulla exundatio).
 * Gradus referentiae: quilibet anulus domus (anulus.h). Probationes
 * gradum calidum accipiunt solum ubi responso referentiae modulo n
 * aequalis est.
 *
 * USUS:
 *   ContractioRete*     r = contractio_rete_creare(piscina);
 *   ContractioOptiones  o = contractio_optiones_ordinariae();
 *   ContractioOrdo*     ordo;
 *   ContractioOfficina* officina;
 *   i32 a, b, t0, t1;
 *   contractio_index_addere(r, II, &a);
 *   ... tensores ...
 *   ordo     = contractio_ordinare(r, &o, piscina);
 *   officina = contractio_officina_creare(ordo, limes, piscina);
 *   si (!contractio_exsequi_modulo(r, ordo, officina, valores, p,
 *       &valor)) refutare;
 *
 * Vide lib/contractio.worklog.md et project-specs/contractio-plan.md.
 */
/* <aedilis corpus="lib/contractio.c"/> */
#ifndef CONTRACTIO_H
#define CONTRACTIO_H





nomen structura ContractioRete     ContractioRete;     /* opacum */
nomen structura ContractioOrdo     ContractioOrdo;     /* opacum */
nomen structura ContractioOfficina ContractioOfficina; /* opacum */


/* ==================================================
 * Rete
 * ================================================== */

ContractioRete*
contractio_rete_creare (
    Piscina* piscina);

/* index dimensionis d >= 1; id = 0, 1, 2, ... ordine additionis.
 * FALSUM si d == 0 aut rete iam ordinatum (id non tangitur). */
b32
contractio_index_addere (
    ContractioRete* rete,
               i32  dimensio,
               i32* id);

/* tensor super indices distinctos (ordo valorum: index ULTIMUS
 * celerrimus; numerus 0 = scalaris, indices tunc NIHIL licet).
 * FALSUM si index ignotus, index bis in eodem tensore (v1: vocans
 * vestigium ipse plicat), index iam duobus tensoribus usus, aut rete
 * iam ordinatum - rete tunc non mutatur, id non tangitur. */
b32
contractio_tensor_addere (
        ContractioRete* rete,
          constans i32* indices,
                   i32  numerus,
                   i32* id);

/* VERUM sse quisque index in duobus tensoribus exacte (rete vacuum
 * clausum est) */
b32
contractio_rete_clausum (
    constans ContractioRete* rete);


/* ==================================================
 * Ordo
 * ================================================== */

/* methodi: AVIDUS = clavis T2 (ordinaria; ordo manu probabilis,
 * invarians sub renumeratione indicum). OPTIMUS (contractio-plan T5b) =
 * plures candidati, vilissimus per multiplicationes EXACTAS (deinde
 * octeti tabulae, deinde numerus candidati); EXACTAS etiam ultra 2^64
 * (T5c: summa interna usque ad 2^1024, ultra aequales), quamquam
 * sumptus publici saturantur; effectus contractionis idem, solum
 * tempus et memoria mutantur. OPTIMUS deterministicus pro
 * semine et conatibus datis; sub renumeratione indicum non invarians
 * (min-fill nexus per id indicum frangit). */
#define CONTRACTIO_AVIDUS  I
#define CONTRACTIO_OPTIMUS II

/* candidati OPTIMUS, ordine fixo (numeri 1, 2, 3, 4 .. 3 + conatus) */
#define CONTRACTIO_CANDIDATUS_OMNES     ZEPHYRUM
#define CONTRACTIO_CANDIDATUS_AVIDUS    I    /* clavis T2 */
#define CONTRACTIO_CANDIDATUS_REDUCTIO  II   /* clavis E_r - E_a - E_b */
#define CONTRACTIO_CANDIDATUS_IMPLETIO  III  /* min-fill, nexus (gradus, id) */
#define CONTRACTIO_CANDIDATUS_FORTUITUS IV   /* + k: min-fill, nexus fortuiti */

/* conatus maximi (cursus min-fill fortuiti) et semen ordinarium */
#define CONTRACTIO_CONATUS_MAXIMI    M
#define CONTRACTIO_SEMEN_ORDINARIUM  ((i64)MMXXVI)
/* 2^20 multiplicationes ~ 1 ms per contractionem: infra, candidati
 * ceteri plus constant quam lucrari possunt (nodi tabulae: IV x
 * tempus probationum sine limine) */
#define CONTRACTIO_LIMEN_ORDINARIUM  ((i64)I << XX)

/* sumptus: omnia i64 SATURANTUR ad CONTRACTIO_SATURATUM (2^64 - 1);
 * latitudo ex magnitudinibus EXACTIS, non ex apice saturato */
#define CONTRACTIO_SATURATUM ((i64)~(i64)ZEPHYRUM)

nomen structura {
    i32 methodus;      /* CONTRACTIO_AVIDUS (ordinarius) | _OPTIMUS */
    i32 conatus;       /* OPTIMUS: cursus min-fill fortuiti (XVI) */
    i64 semen;         /* OPTIMUS: semen sortis (SEMEN_ORDINARIUM) */
    i64 octeti_maximi; /* OPTIMUS: candidati cum tabula maiore omittuntur
                        * (ordinarie CONTRACTIO_SATURATUM: nullus limes);
                        * si omnes maiores, tabula minima */
    i32 candidatus;    /* OPTIMUS: CANDIDATUS_OMNES aut unus coactus */
    i64 limen;         /* OPTIMUS (OMNES): si AVIDUS < limen multiplicationes
                        * poscit, ceteri non aestimantur - ordo vilis
                        * iam est (ordinarie CONTRACTIO_LIMEN_ORDINARIUM;
                        * 0 = omnes semper) */
} ContractioOptiones;

/* vocans SEMPER ab hac incipit: membra postea addita valores
 * ordinarios habent */
ContractioOptiones
contractio_optiones_ordinariae (vacuum);

nomen structura {
    i64 apex;                 /* elementa tensoris intermedii maximi
                               * (0 si nullus intermedius) */
    i64 octeti_officinae;     /* tabula residuorum i32, octeti */
    i64 multiplicationes;     /* summa per gradus producti dimensionum
                               * indicum unionis */
    i32 latitudo;             /* max per intermedios log2 elementorum,
                               * sursum (exacte, etiam ultra 2^64) */
} ContractioSumptus;

/* ordo binarius deterministicus (clavis avida supra) et dispositio
 * tabulae: offsets per vitam, primum aptum (effectus gradus non
 * superponitur operandis eius). Rete post hoc immutabile. NIHIL si
 * rete non clausum (v1; rete tunc mutabile manet) aut optiones
 * invalidae (methodus ignota; OPTIMUS: conatus > CONATUS_MAXIMI aut
 * candidatus > 3 + conatus). Rete vacuum aut tensor solus: ordo sine gradibus.
 * Memoria ordinis (magnitudine retis, non tensorum) per
 * piscina_allocare: in piscina certae magnitudinis defectus fatalis
 * est, non NIHIL. */
ContractioOrdo*
contractio_ordinare (
                 ContractioRete* rete,
    constans ContractioOptiones* optiones,
                        Piscina* piscina);

ContractioSumptus
contractio_sumptus (
    constans ContractioOrdo* ordo);


/* ==================================================
 * Inspectio ordinis (probationes, mensura)
 * ================================================== */

/* candidatus victor (1 pro AVIDUS; 0 si ordo NIHIL) */
i32
contractio_ordo_candidatus (
    constans ContractioOrdo* ordo);

/* sumptus SIMULATUS candidati k (1 ..): FALSUM si k ignotus aut non
 * aestimatus (OPTIMUS: candidatus abiectus quia multiplicationes eius
 * victorem iam superabant; aut candidatus alius coactus). */
b32
contractio_ordo_candidati (
    constans ContractioOrdo* ordo,
                        i32  k,
          ContractioSumptus* simulatus);

/* numerus graduum: n - 1 pro n >= 1 tensoribus, 0 pro rete vacuo */
i32
contractio_ordo_gradus_numerus (
    constans ContractioOrdo* ordo);

/* gradus k: tensores sinister < dexter in effectum contrahuntur.
 * FALSUM si k extra fines (exitus non tanguntur). */
b32
contractio_ordo_gradus (
    constans ContractioOrdo* ordo,
                        i32  k,
                        i32* sinister,
                        i32* dexter,
                        i32* effectus);

/* sedes tensoris intermedii in tabula (offset et elementa, in
 * elementis i32). FALSUM pro tensore initiali aut ignoto, et si
 * ELEMENTA tabulae saturantur (intermedius aut finis >= 2^64 - 1;
 * si solum octeti saturantur, sedes tamen redduntur) - exitus tunc
 * non tanguntur. */
b32
contractio_ordo_sedes (
    constans ContractioOrdo* ordo,
                        i32  tensor,
                        i64* offset,
                        i64* elementa);

/* indices tensoris (initialis: ordine vocantis; intermedius: ordine
 * id ascendente), memoria ordinis - non mutanda. Scalaris: numerus
 * 0, indices NIHIL. FALSUM si tensor ignotus (exitus non tanguntur). */
b32
contractio_ordo_indices (
    constans ContractioOrdo*  ordo,
                        i32   tensor,
               constans i32** indices,
                        i32*  numerus);


/* ==================================================
 * Exsecutio
 * ================================================== */

/* officina gradus calidi: tabula UNA allocatione
 * (piscina_conari_allocare) octeti_officinae octetorum, plus
 * structura parva; reutilis per omnia puncta et primos. NIHIL si
 * octeti_officinae > octeti_maximi aut > 2^62, si sumptus saturati
 * (octeti aut multiplicationes: 2^64 operationes numquam finiuntur),
 * aut si allocatio deficit. */
ContractioOfficina*
contractio_officina_creare (
    constans ContractioOrdo* ordo,
                        i64  octeti_maximi,
                    Piscina* piscina);

/* valores[k] = elementa tensoris k (ordine indicum vocantis, index
 * ultimus celerrimus), 0 <= v < modulus (praesumptum, non probatum in
 * ansa calida), 2 <= modulus < 2^32 (primus non necessarius). exitus
 * = tensor densus super indices APERTOS ordine id (v1: unum
 * elementum; rete vacuum: 1; tensor solus: valores[0][0] mod n). Nulla
 * allocatio; accumulator duorum verborum, exactus pro omni
 * longitudine summae. FALSUM si ordo non huius retis, officina non
 * huius ordinis, modulus < 2, aut valores (vel valores[k]) NIHIL. */
b32
contractio_exsequi_modulo (
      constans ContractioRete*  rete,
      constans ContractioOrdo*  ordo,
         ContractioOfficina*    officina,
    constans i32* constans*     valores,
                        i32     modulus,
                        i32*    exitus);

/* gradus referentiae: valores[k] = tabula elementorum anuli
 * (anulus->mensura octeti quisque), eadem dispositio. Intermedii in
 * piscina privata, summae in altera per elementum refecta; effectus
 * per anulus->transcribe in piscinam exitus. Ad retia parva: nullus
 * limes octetorum nisi 2^62 per intermedium. FALSUM (exitus non
 * tactus) si ordo non huius retis, sumptus saturati (multiplicationes
 * aut apex - hic nulla officina custodit), tabula intermedii > 2^62
 * octeti aut eius allocatio (conata) deficit, operatio anuli refutat,
 * aut valores NIHIL. Memoria elementorum (operationes anuli,
 * transcribe) per allocationem FATALEM: defectus ibi processum finit,
 * non FALSUM. */
b32
contractio_exsequi_anulo (
      constans ContractioRete*  rete,
      constans ContractioOrdo*  ordo,
    constans vacuum* constans*  valores,
           constans Anulus*     anulus,
                    Piscina*    piscina,
                     vacuum*    exitus);

#endif /* CONTRACTIO_H */
#line 1 "include/xar.h"
/* xar.h - tabula crescens segmentata (growable array, vector)
 * "Codex Tabulae Exponentialis" - segmenta NON contigua: numquam
 * xar_obtinere(x, 0) ut tabulam planam lege
 *
 * Tabula crescens sine reallocatio
 *
 * PHILOSOPHIA:
 * - Segmenta duplicant magnitudinem: primi, primi, 2×primi, 4×primi, 8×primi...
 * - Duo prima segmenta eiusdem magnitudinis (optimizatio pro parvis tabulis)
 * - Elementa numquam movent (indices stabiles permanent)
 * - Omnia ex piscina allocata (destructio simplex)
 * - Algorithmus O(1) pro locatio indicis
 *
 * USUS:
 *   Xar* xar = xar_creare(piscina, sizeof(MeusTypus));
 *   MeusTypus* elem = xar_addere(xar);
 *   MeusTypus* get = xar_obtinere(xar, index);
 */

#ifndef XAR_H
#define XAR_H




/* Constantae (RP pars II, 2026-09-02: tabula segmentorum per xar
 * ALLOCATA, non in capite inscripta - caput DLXXVI -> XLVIII octeti;
 * primum IV, non XVI: ex XI M Xar triviorum in lib/stml.c X M unum
 * elementum tenebant, CXXVIII octeti pro VIII). Segmentum k primum x
 * 2^(k-1) tenet: tabula ordinaria XXIV segmenta = cum primo IV XXXIII M
 * elementa (primum x 2^XXIII); ultra fines REFUSIO
 * nominata (stderr, xar_addere NIHIL), numquam truncatio tacita -
 * xar_creare_magnum tabulam LXIV dat. */
#define XAR_SEGMENTA_ORDINARIA      XXIV    /* tabula ordinaria */
#define XAR_MAXIMUS_SEGMENTORUM     LXIV    /* tabula magna (xar_creare_magnum) */
#define XAR_PRIMUS_SEGMENTUM        IV      /* elementa in primo segmento */

/* TABULA CRESCENS (2026-10-21): segmenta duo prima in capite INSCRIPTA;
 * tabula plena (segmenta_maxima) ex piscina solum cum segmentum
 * tertium petitur. Proiectio STML plagulae toml LXX K: XCVI M Xar,
 * LIII M vacua, capita (CCXL octeti) LXV% arenae - nunc LXIV octeti. */
#define XAR_SEGMENTA_INLINEA        II

/* Vexilla */
#define XAR_VEXILLUM_ORDINARIUS     ZEPHYRUM    /* Ordinarius: memoria ad zephyrum */
#define XAR_VEXILLUM_SINE_ZEPHYRUM  I           /* Non zephyrum facere memoriam in allocatio */

/* XarIterator - Iterator pro ambulatione omnium elementorum
 */
nomen structura XarIterator {
    constans structura Xar* xar;     /* Tabula iterata */
                              i32  index_currens;         /* Index currens */
                              i32  index_segmenti;        /* Segmentum currens */
                              i32  offset_in_segmento;    /* Offset in segmento */
                           vacuum* basis_segmenti;        /* Basis segmenti currentis */
                              i32  finis_segmenti;        /* Finis segmenti currentis */
} XarIterator;

/* XarComparator - Index functionis pro comparationibus
 * Redde: -1 si a < b, 0 si a == b, +1 si a > b
 */
nomen s32 (*XarComparator)(constans vacuum* a, constans vacuum* b);

/* Xar - Structura principalis
 * "Tabula Exponentialis"
 */
nomen structura Xar {
                   i32 numerus_elementorum; /* Quot elementa? */
                   i32 magnitudo_elementi;  /* Quam magnus elementum? (in bytes) */
                   i32 magnitudo_primi;     /* Magnitudo primi segmenti */
                   i32 numerus_segmentorum; /* Quot segmenta allocata? */
                   i32 capacitas_totalis;   /* Capacitas totalis */
                   i32 vexilla;             /* Signa comportamenti */
                   i32 segmenta_maxima;     /* fines tabulae: ORDINARIA | MAXIMUS */
                   i32 mensura_tabulae;     /* longitudo tabulae currentis:
                                              * INLINEA, deinde segmenta_maxima */
               Piscina* piscina;             /* Piscina memoriae */
               vacuum** segmenta;            /* -> segmenta_inlinea, aut tabula
                                              * plena ex piscina (segmento
                                              * tertio petito) */
                vacuum* segmenta_inlinea[XAR_SEGMENTA_INLINEA];
} Xar;


/* ========================================================================
 * FUNCTIONES PRINCIPALES
 * ======================================================================== */

/* Xar Creare - Creare novum xar
 * "Genesis tabulae exponentialis"
 */
Xar*
xar_creare (
             Piscina* piscina,
                 i32  magnitudo_elementi);

/* Xar Creare Cum Magnitudine
 * "Creare cum magnitudine prima specifica"
 */
Xar*
xar_creare_cum_magnitudine (
        Piscina* piscina,
            i32  magnitudo_elementi,
            i32  magnitudo_primi);

/* Xar Creare Cum Vexillis
 * "Creare cum omnibus optionibus"
 */
Xar*
xar_creare_cum_vexillis (
        Piscina* piscina,
            i32  magnitudo_elementi,
            i32  magnitudo_primi,
            i32  vexilla);

/* Xar Creare Magnum - tabula segmentorum LXIV (XAR_MAXIMUS_SEGMENTORUM)
 * pro tabulis vere ingentibus (> XXXIII M elementa cum primo IV); forma
 * ordinaria XXIV segmenta habet et ultra REFUSAT nominatim. */
Xar*
xar_creare_magnum (
        Piscina* piscina,
            i32  magnitudo_elementi,
            i32  magnitudo_primi);

/* Xar Destruere
 * "Cum piscina, nihil agendum!"
 */
vacuum
xar_destruere (
        Xar* xar);

/* Xar Ponere Vexilla
 * "Ponere vexilla comportamenti"
 */
vacuum
xar_ponere_vexilla (
        Xar* xar,
        i32  vexilla);


/* ========================================================================
 * LOCATIO ET ACCESSUS
 * ======================================================================== */

/* Xar Obtinere - Obtinere elementum ad indicem
 * "Obtinere elementum ad indicem"
 *
 * Redde: Index ad elementum, vel NIHIL si invalidus
 */
vacuum*
xar_obtinere (
        constans Xar* xar,
                 i32  index);

/* Xar Obtinere Signatum - Obtinere cum indice signato
 * "Pro iterationibus cum decrementis"
 *
 * Redde: Index ad elementum, vel NIHIL si invalidus vel negativus
 */
vacuum*
xar_obtinere_s (
        constans Xar* xar,
                 s32  index);

/* Xar Obtinere Vel Creare - Obtinere elementum vel creare si necessarium
 * "Obtinere elementum vel creare si necessarium"
 *
 * Utile pro tabulis dispersis - allocat omnia segmenta usque ad indicem
 */
vacuum*
xar_obtinere_vel_creare (
        Xar* xar,
        i32  index);

/* Xar Ponere - Ponere elementum ad indicem
 * "Ponere elementum ad indicem"
 *
 * Redde: VERUM si successus, FALSUM si error
 */
b32
xar_ponere (
                                Xar* xar,
                                i32  index,
                    constans vacuum* elementum);


/* ========================================================================
 * ADDITIO
 * ======================================================================== */

/* Xar Addere - Addere elementum ad finem
 * "Addere elementum ad finem"
 *
 * Redde: Index ad elementum novum, vel NIHIL si allocatio fracta
 */
vacuum*
xar_addere (
        Xar* xar);

/* Xar Addere Multos - Addere elementa multa
 * "Addere elementa multa - operatio moles"
 *
 * Optimizatum pro insertionibus magnis - usat memcpy per blocos
 * Redde: Numerus elementorum cum successu additorum
 */
i32
xar_addere_multos (
                                Xar* xar,
                    constans vacuum* elementa,
                                i32  numerus);


/* ========================================================================
 * ITERATIO
 * ======================================================================== */

/* Xar Iterator Initium - Initializare iteratorem
 * "Initium iterationis"
 */
XarIterator
xar_iterator_initium (
        constans Xar* xar);

/* Xar Iterator Proximum - Obtinere elementum proximum
 * "Obtinere elementum proximum"
 *
 * Redde: Index ad elementum proximum, vel NIHIL si completus
 */
vacuum*
xar_iterator_proximum (
        XarIterator* iter);

/* Xar Iterator Finis - Verificare si iteratio completa
 * "Verificare si iteratio completa"
 *
 * Redde: VERUM si finis, FALSUM si adhuc elementa
 */
b32
xar_iterator_finis (
        XarIterator* iter);


/* ========================================================================
 * QUAESTIO
 * ======================================================================== */

/* Xar Invenire - Quaerere elementum linearie
 * "Quaerere elementum linearie"
 *
 * Redde: Index ad elementum, vel NIHIL si non inventus
 */
vacuum*
xar_invenire (
           constans         Xar* xar,
           constans      vacuum* clavis,
                  XarComparator  comparator);

/* Xar Invenire Index - Quaerere elementum linearie, reddere indicem
 * "Quaerere elementum linearie, reddere indicem"
 *
 * Redde: Index elementi, vel -1 si non inventus
 */
s32
xar_invenire_index (
           constans         Xar* xar,
           constans      vacuum* clavis,
                  XarComparator  comparator);

/* Xar Quaerere Binarie - Quaerere binarie (assumit ordinatum)
 * "Quaerere binarie - assumit ordinatum"
 *
 * Redde: Index ad elementum, vel NIHIL si non inventus
 */
vacuum*
xar_quaerere_binarie (
           constans         Xar* xar,
           constans      vacuum* clavis,
                  XarComparator  comparator);

/* Xar Quaerere Binarie Index - Quaerere binarie, reddere indicem
 * "Quaerere binarie, reddere indicem"
 *
 * Redde: Index elementi, vel -1 si non inventus
 */
s32
xar_quaerere_binarie_index (
           constans         Xar* xar,
           constans      vacuum* clavis,
                  XarComparator  comparator);


/* ========================================================================
 * UTILITAS
 * ======================================================================== */

/* Xar Numerus - Obtinere numerum elementorum
 * "Obtinere numerum elementorum"
 */
i32
xar_numerus (
        constans Xar* xar);

/* Xar Capacitas - Obtinere capacitatem totalem
 * "Obtinere capacitatem totalem"
 */
i32
xar_capacitas (
        constans Xar* xar);

/* Xar Vacuum Est - Verificare si vacua
 * "Verificare si vacua"
 */
b32
xar_vacuum_est (
        constans Xar* xar);

/* Xar Vacare - Vacuare omnia elementa
 * "Vacuare omnia elementa (segmenta manent allocata)"
 */
vacuum
xar_vacare (
        Xar* xar);

/* Xar Truncare - Truncare ad magnitudinem minorem
 * "Truncare ad magnitudinem minorem"
 */
vacuum
xar_truncare (
        Xar* xar,
        i32  numerus_novus);

/* Xar Copiare Ad Tabulam - Copiare elementa ad tabulam
 * "Copiare elementa ad tabulam"
 *
 * Redde: Numerus elementorum copiatorum
 */
i32
xar_copiare_ad_tabulam (
        constans Xar* xar,
              vacuum* destinatio,
                 i32  initium,
                 i32  numerus);

/* Xar Status Imprimere - Imprimere statisticas pro depuratione
 * "Imprimere statisticas pro depuratione"
 */
vacuum
xar_status_imprimere (
        constans Xar* xar);


/* ========================================================================
 * REMOTIO
 * ======================================================================== */

/* Xar Removere Ultimum - Removere elementum ultimum
 * "Removere ultimum - O(1)"
 *
 * Redde: VERUM si successus, FALSUM si xar vacuum
 */
b32
xar_removere_ultimum (
        Xar* xar);

/* Xar Removere Cum Ultimo - Swap-remove O(1)
 * "Removere elementum ad indicem mutando cum ultimo"
 *
 * Nota: Non servat ordinem! Utile si ordo non refert.
 * Redde: VERUM si successus, FALSUM si index invalidus
 */
b32
xar_removere_cum_ultimo (
        Xar* xar,
        i32  index);

/* Xar Tollere - Pop ultimum elementum (alias removere_ultimum + obtinere)
 * "Tollere ultimum elementum"
 *
 * Copiare ultimum elementum ad destinationem et removere
 * Redde: VERUM si successus, FALSUM si xar vacuum
 */
b32
xar_tollere (
            Xar* xar,
         vacuum* destinatio);


/* ========================================================================
 * ORDINATIO ET MANIPULATIO
 * ======================================================================== */

/* Xar Ordinare - Ordinare in loco
 * "Ordinare tabulam in loco usans comparatorem"
 *
 * Fusio STABILIS (aequalia ordinem insertionis servant), O(n log n).
 * Scriptura temporaria 2n elementorum ex piscina tabulae, post
 * ordinationem reddita (notatio) - ergo comparator ex piscina tabulae
 * NE allocet. Piscina certae magnitudinis sine spatio: insertio
 * stabilis in loco (O(n^2), sine allocatione).
 */
vacuum
xar_ordinare (
                  Xar* xar,
        XarComparator  comparator);

/* Xar Invertere - Invertere ordinem in loco
 * "Invertere ordinem elementorum"
 */
vacuum
xar_invertere (
        Xar* xar);

/* Xar Mutare - Mutare duo elementa
 * "Mutare elementa ad indices"
 *
 * Redde: VERUM si successus, FALSUM si indices invalidi
 */
b32
xar_mutare (
        Xar* xar,
        i32  index_a,
        i32  index_b);

/* Xar Continet - Verificare si elementum exsistit
 * "Verificare si elementum exsistit"
 *
 * Redde: VERUM si inventus, FALSUM si non
 */
b32
xar_continet (
           constans         Xar* xar,
           constans      vacuum* clavis,
                  XarComparator  comparator);

#endif /* XAR_H */
#line 1 "include/magnus.h"
/* magnus.h - Integri magni EXACTI (sine limite)
 *
 * Numerus integer quilibet, exacte: nulla exundatio tacita. Valor
 * immutabilis (sicut chorda): omnis operatio novum valorem reddit;
 * memoria ex piscina. Valores qui in s64 capiunt INTRA structuram
 * manent (via celeris, sine allocatione); maiores in membris
 * XXXII bitorum in piscina. Nulli fluitantes: idem effectus in omni
 * machina et omni gradu optimizationis.
 *
 * Divisio EUCLIDEA: 0 <= residuum < |divisor|, semper (C89 signum
 * residui negativi non definit; nos definimus).
 *
 * VITA: membra immutabilia sunt, ergo effectus membra argumentorum
 * PARTIRI potest (e.g. magnus_nega signum tantum vertit). Effectus
 * valet dum piscinae argumentorum et effectus vivunt.
 *
 * USUS:
 *   Magnus a = magnus_ex_s64(XII);
 *   Magnus b = magnus_potentia(a, C, piscina);      (* 12^100 *)
 *   chorda t = magnus_ad_chordam(b, piscina);
 *
 * Vide lib/magnus.worklog.md.
 */
/* <aedilis corpus="lib/magnus.c"/> */
#ifndef MAGNUS_H
#define MAGNUS_H





/* Membra PRIVATA - per functiones tantum legenda.
 * Invarians: si valor in s64 capit, membra == NIHIL et valor in
 * 'parvus'; aliter parvus = signum (+1/-1) x longitudo membrorum
 * (>= II, membrum summum non nullum). Ergo forma canonica et unica.
 * XVI octeti (budget B1 D1, 2026-10-28): in arm64 per registra
 * transit - structura maior per memoriam (memcpy, sub ASan vocatio). */
nomen structura {
     s64  parvus;      /* membra != NIHIL: signum * longitudo */
     i32* membra;      /* ordine parvo primum, basis 2^32 */
} Magnus;


/* ==================================================
 * Creatio et conversio
 * ================================================== */

Magnus
magnus_ex_s64 (
    s64 valor);

/* VERUM et *exitus si valor in s64 capit; aliter FALSUM */
b32
magnus_ad_s64 (
    Magnus  a,
       s64* exitus);

/* decimalis, signum '-' optionale, nulla spatia; FALSUM si textus
 * malformatus (exitus non tangitur) */
b32
magnus_ex_chorda (
      chorda  textus,
     Piscina* piscina,
      Magnus* exitus);

/* decimalis */
chorda
magnus_ad_chordam (
      Magnus  a,
     Piscina* piscina);

/* copia in piscinam datam: membra NOVA (valores in s64 sine
 * allocatione). Ad effectum ex piscina temporaria servandum, cum
 * piscina illa reficienda aut destruenda est. */
Magnus
magnus_transcribe (
      Magnus  a,
     Piscina* piscina);


/* ==================================================
 * Inspectio
 * ================================================== */

/* -1, 0, +1 */
s32
magnus_signum (
    Magnus a);

/* -1, 0, +1 sicut a <, =, > b */
s32
magnus_compara (
    Magnus a,
    Magnus b);

b32
magnus_aequalis (
    Magnus a,
    Magnus b);


/* ==================================================
 * Arithmetica - piscina tantum si via celeris non sufficit
 * ================================================== */

Magnus
magnus_nega (
      Magnus  a,
     Piscina* piscina);

Magnus
magnus_absolutum (
      Magnus  a,
     Piscina* piscina);

Magnus
magnus_adde (
      Magnus  a,
      Magnus  b,
     Piscina* piscina);

Magnus
magnus_subtrahe (
      Magnus  a,
      Magnus  b,
     Piscina* piscina);

Magnus
magnus_multiplica (
      Magnus  a,
      Magnus  b,
     Piscina* piscina);

/* a = quotiens * divisor + residuum, 0 <= residuum < |divisor|.
 * FALSUM si divisor nullus (exitus non tanguntur). Uterque exitus
 * NIHIL esse potest. */
b32
magnus_divide (
      Magnus  a,
      Magnus  divisor,
     Piscina* piscina,
      Magnus* quotiens,
      Magnus* residuum);

/* basis^exponens; 0^0 = 1 */
Magnus
magnus_potentia (
      Magnus  basis,
         i32  exponens,
     Piscina* piscina);

/* numerus bitorum |a|: 0 pro 0, 1 pro +-1, k + 1 pro 2^k <= |a| <
 * 2^(k+1). Pro limitibus (log2) sine allocatione. */
i32
magnus_bitorum (
    Magnus a);

/* a mod n (Euclideum: 0 <= r < n) pro moduli verbi (1 <= n < 2^32):
 * per membra, sine piscina; n == 0 -> 0 */
i32
magnus_residuum_parvum (
    Magnus a,
       i32 n);

/* maximus divisor communis, semper >= 0; (0, 0) -> 0 */
Magnus
magnus_divisor_communis (
      Magnus  a,
      Magnus  b,
     Piscina* piscina);

/* idem cum TESTIBUS (Bezout): g = u*a + v*b - certificatum quod
 * quisque sine hac bibliotheca verificare potest */
Magnus
magnus_divisor_communis_testatus (
      Magnus  a,
      Magnus  b,
     Piscina* piscina,
      Magnus* u,
      Magnus* v);


/* ==================================================
 * Diagnosis
 * ================================================== */

/* maximus usus (octeti) piscinae internae alternae in ultimo divisore
 * communi magnorum operandorum (Euclides in piscinis alternis); 0 si
 * via vocantis electa est (sine testibus: operandus aliquis pauci
 * membrorum; cum testibus: ambo). Computator sumptus
 * deterministicus: idem in omni machina, ergo probationibus
 * asseribilis. */
memoriae_index
magnus_apex_alternarum (
    vacuum);

#endif /* MAGNUS_H */
#line 1 "include/fractio.h"
/* fractio.h - Numeri rationales EXACTI
 *
 * Fractio = numerator / denominator, ambo Magnus, in forma canonica:
 * denominator > 0, divisor communis 1, nihil = 0/1. Valor immutabilis
 * in piscina, sicut magnus (membra partiri potest; effectus valet dum
 * piscinae argumentorum et effectus vivunt). Via celeris magni
 * hereditate: fractiones parvae sine allocatione manent ubi possibile.
 * Nulli fluitantes.
 *
 * Reductio Henrici (Knuth II, 4.5.1): divisores communes ANTE
 * multiplicationem tolluntur, ergo intermedia parva manent et effectus
 * iam reductus est.
 *
 * USUS:
 *   Fractio a = fractio_ex_s64(III);
 *   Fractio b;
 *   (vacuum)fractio_ex_s64_s64(I, IV, piscina, &b);     (* 1/4 *)
 *   Fractio c = fractio_adde(a, b, piscina);
 *   chorda t = fractio_ad_chordam(c, piscina);           (* "13/4" *)
 *
 * Vide lib/fractio.worklog.md.
 */
/* <aedilis corpus="lib/fractio.c"/> */
#ifndef FRACTIO_H
#define FRACTIO_H






/* Membra PRIVATA - per functiones legenda.
 * Invarians: denominator > 0; divisor communis numeratoris et
 * denominatoris 1; nihil = 0/1. Forma canonica et unica.
 *
 * SEMPER per fractio_ex_* (aut operationem) creanda. Fractio octetis
 * nullis impleta (memset, calloc, structura statica) NON est nihil sed
 * 0/0, quod tacite propagatur (0/0 + 1/2 = 0/0) - dissimile Magno,
 * cuius octeti nulli nihil validum sunt. Nihil: fractio_ex_s64(0). */
nomen structura {
    Magnus numerator;
    Magnus denominator;
} Fractio;


/* ==================================================
 * Creatio et conversio
 * ================================================== */

Fractio
fractio_ex_s64 (
    s64 valor);

Fractio
fractio_ex_magno (
    Magnus valor);

/* numerator/denominator reducta; FALSUM si denominator nullus
 * (exitus non tangitur) */
b32
fractio_ex_s64_s64 (
         s64  numerator,
         s64  denominator,
     Piscina* piscina,
     Fractio* exitus);

b32
fractio_ex_magnis (
      Magnus  numerator,
      Magnus  denominator,
     Piscina* piscina,
     Fractio* exitus);

/* "a" aut "a/b" decimalis, signum '-' tantum ante numeratorem, b > 0,
 * nulla spatia; non canonica accipitur ("6/4" -> 3/2). FALSUM si
 * malformata aut b nullus (exitus non tangitur). */
b32
fractio_ex_chorda (
      chorda  textus,
     Piscina* piscina,
     Fractio* exitus);

/* copia in piscinam datam: membra NOVA numeratoris et denominatoris
 * (vide magnus_transcribe) */
Fractio
fractio_transcribe (
     Fractio  a,
     Piscina* piscina);

/* forma canonica: "a" si integra, aliter "a/b" */
chorda
fractio_ad_chordam (
     Fractio  a,
     Piscina* piscina);

Magnus
fractio_numerator (
    Fractio a);

/* semper > 0 */
Magnus
fractio_denominator (
    Fractio a);


/* ==================================================
 * Inspectio
 * ================================================== */

/* -1, 0, +1 */
s32
fractio_signum (
    Fractio a);

/* -1, 0, +1 sicut a <, =, > b; per a*d contra c*b (denominatores
 * positivi), sine divisione */
s32
fractio_compara (
     Fractio  a,
     Fractio  b,
     Piscina* piscina);

b32
fractio_aequalis (
    Fractio a,
    Fractio b);

/* denominator == 1 */
b32
fractio_est_integra (
    Fractio a);


/* ==================================================
 * Arithmetica
 * ================================================== */

Fractio
fractio_nega (
     Fractio  a,
     Piscina* piscina);

Fractio
fractio_absolutum (
     Fractio  a,
     Piscina* piscina);

Fractio
fractio_adde (
     Fractio  a,
     Fractio  b,
     Piscina* piscina);

Fractio
fractio_subtrahe (
     Fractio  a,
     Fractio  b,
     Piscina* piscina);

Fractio
fractio_multiplica (
     Fractio  a,
     Fractio  b,
     Piscina* piscina);

/* FALSUM si divisor nullus (exitus non tangitur) */
b32
fractio_divide (
     Fractio  a,
     Fractio  divisor,
     Piscina* piscina,
     Fractio* exitus);

/* 1/a; FALSUM si a nullus */
b32
fractio_inversa (
     Fractio  a,
     Piscina* piscina,
     Fractio* exitus);

/* basis^exponens, exponens signatus (corpus est: a^-n = 1/a^n);
 * FALSUM si basis nulla et exponens < 0; 0^0 = 1 */
b32
fractio_potentia (
     Fractio  basis,
         s32  exponens,
     Piscina* piscina,
     Fractio* exitus);


/* ==================================================
 * Ad integros
 * ================================================== */

/* maximus integer <= a */
Magnus
fractio_pavimentum (
     Fractio  a,
     Piscina* piscina);

/* minimus integer >= a */
Magnus
fractio_tectum (
     Fractio  a,
     Piscina* piscina);

/* integer proximus; dimidia AD PAREM (1/2 -> 0, 3/2 -> 2, 5/2 -> 2,
 * -1/2 -> 0): sine inclinatione cum multa dimidia rotundantur (regula
 * IEEE). Regula vulgaris ("a nihilo recedens") ex pavimento et tecto
 * facile componitur. */
Magnus
fractio_rotunda (
     Fractio  a,
     Piscina* piscina);

#endif /* FRACTIO_H */
#line 1 "include/polynomium.h"
/* polynomium.h - Polynomia Laurentiana EXACTA super magnum
 *
 * Z[t, t^-1]: polynomia unius variabilis, coefficientibus integris
 * magnis, exponentibus signatis (polynomia ordinaria = casus imus >=
 * 0). Valores immutabiles in piscina, sicut magnus: omnis operatio
 * novum valorem reddit; effectus coefficientes argumentorum PARTIRI
 * potest.
 *
 * Forma canonica: nullum = nulla membra (imus 0); aliter
 * coefficientes imus et summus non nulli. Ergo aequalitas =
 * aequalitas partium.
 *
 * EXPONENTES: |e| <= POLYNOMIUM_EXPONENS_MAXIMUS (2^30 - 1), ita ut
 * amplitudo omnis summae in i32 capiat et omne productum exponentis in
 * s64. Operationes quae exponentem accipiunt aut movent b32 reddunt:
 * FALSUM si exponens aliquis extra fines caderet (exitus non tangitur)
 * - numquam exundatio tacita. nega, adde, subtrahe, multiplica_scalari
 * exponentes non movent et valorem reddunt.
 *
 * MEMORIA densa: summus - imus + 1 coefficientes. t^1000000 unum
 * coefficientem habet, sed t^1000000 + 1 decies centena milia.
 * Amplitudo est sumptus: lectio ideo amplitudinem maiorem quam
 * POLYNOMIUM_AMPLITUDO_LECTIONIS refutat (textus XXX octetorum aliter
 * gigaoctetos posceret). Operationes ipsae nullum talem finem habent.
 *
 * USUS:
 *   Polynomium p;
 *   Polynomium q;
 *   (vacuum)polynomium_ex_chorda(chorda_ex_literis("t^2 - 1", piscina),
 *       't', piscina, &p);
 *   si (!polynomium_multiplica(p, p, piscina, &q)) refutare;
 *
 * Vide lib/polynomium.worklog.md.
 */
/* <aedilis corpus="lib/polynomium.c"/> */
#ifndef POLYNOMIUM_H
#define POLYNOMIUM_H







#define POLYNOMIUM_EXPONENS_MAXIMUS    ((s32)0x3FFFFFFFL)
#define POLYNOMIUM_AMPLITUDO_LECTIONIS  ((i32)0x100000L)   /* 2^20 */

/* Membra PRIVATA - per functiones legenda. coefficientes[i] pertinet
 * ad t^(imus + i). */
nomen structura {
     constans Magnus* coefficientes;
                 i32  numerus;
                 s32  imus;
} Polynomium;


/* ==================================================
 * Constructio et textus
 * ================================================== */

Polynomium
polynomium_nullum (
    vacuum);

Polynomium
polynomium_constans (
      Magnus  c,
     Piscina* piscina);

/* c t^exponens; FALSUM si exponens extra fines */
b32
polynomium_monomium (
        Magnus  c,
           s32  exponens,
       Piscina* piscina,
    Polynomium* exitus);

/* c[i] pro t^(imus + i), copiati; zephyra extrema absciduntur.
 * FALSUM si exponens coefficientis non nulli extra fines. */
b32
polynomium_ex_coefficientibus (
     constans Magnus* c,
                 i32  numerus,
                 s32  imus,
             Piscina* piscina,
          Polynomium* exitus);

/* "3t^2 - t + 1 - 2t^-1": termini ordine quolibet, exponentes iterati
 * coniuncti, spatia et tabulae liberae; "0" = nullum. Littera
 * variabilis ASCII (a-z, A-Z). FALSUM si littera alia, textus
 * malformatus, exponens extra fines, aut summus - imus + 1 >
 * POLYNOMIUM_AMPLITUDO_LECTIONIS (exitus non tangitur). */
b32
polynomium_ex_chorda (
        chorda  textus,
     character  littera,
       Piscina* piscina,
    Polynomium* exitus);

/* copia profunda in piscinam datam: alveus et coefficientes novi (vide
 * magnus_transcribe) */
Polynomium
polynomium_transcribe (
    Polynomium  p,
       Piscina* piscina);

/* forma canonica: gradu summo primo, " + " / " - " inter terminos,
 * nec "1t" nec "t^1"; nullum = "0". Littera ASCII ut supra (aliter
 * textus non relegibilis). */
chorda
polynomium_ad_chordam (
    Polynomium  p,
     character  littera,
       Piscina* piscina);


/* ==================================================
 * Lectio
 * ================================================== */

b32
polynomium_est_nullum (
    Polynomium p);

/* 0 si nullum (vide polynomium_est_nullum) */
s32
polynomium_gradus_imus (
    Polynomium p);

/* 0 si nullum */
s32
polynomium_gradus_summus (
    Polynomium p);

/* coefficiens t^exponens; 0 extra */
Magnus
polynomium_coefficiens (
    Polynomium p,
           s32 exponens);

b32
polynomium_aequalis (
    Polynomium a,
    Polynomium b);

/* maximus divisor communis coefficientium, >= 0; nullum -> 0 */
Magnus
polynomium_contentum (
    Polynomium  p,
       Piscina* piscina);


/* ==================================================
 * Arithmetica
 * ================================================== */

Polynomium
polynomium_nega (
    Polynomium  a,
       Piscina* piscina);

Polynomium
polynomium_adde (
    Polynomium  a,
    Polynomium  b,
       Piscina* piscina);

Polynomium
polynomium_subtrahe (
    Polynomium  a,
    Polynomium  b,
       Piscina* piscina);

Polynomium
polynomium_multiplica_scalari (
    Polynomium  p,
        Magnus  c,
       Piscina* piscina);

/* FALSUM si exponens extra fines */
b32
polynomium_multiplica (
    Polynomium  a,
    Polynomium  b,
       Piscina* piscina,
    Polynomium* exitus);

/* p^n; p^0 = 1 (etiam 0^0). FALSUM si exponens extra fines */
b32
polynomium_potentia (
    Polynomium  p,
           i32  n,
       Piscina* piscina,
    Polynomium* exitus);

/* q = a / b in Z[t, t^-1] (t unitas est). FALSUM si b nullum, si b
 * non dividit a, aut si exponens quotientis extra fines. */
b32
polynomium_divide_exacte (
    Polynomium  a,
    Polynomium  b,
       Piscina* piscina,
    Polynomium* quotiens);


/* ==================================================
 * Substitutiones
 * ================================================== */

/* p t^k (coefficientes partiti, nulla allocatio); FALSUM si extra
 * fines */
b32
polynomium_translata (
    Polynomium  p,
           s32  k,
       Piscina* piscina,
    Polynomium* exitus);

/* t -> t^k, k != 0 (k = 0 FALSUM); k = -1 speculum (chiralitas) */
b32
polynomium_dilata (
    Polynomium  p,
           s32  k,
       Piscina* piscina,
    Polynomium* exitus);

/* inversa dilatationis: t^k -> t. FALSUM si k = 0 aut exponens
 * aliquis non divisibilis per k (uncinus Kauffman in A -> Jones in
 * t: A = t^(-1/4), ergo contrahe per -4 ubi exponentes A per 4
 * divisibiles sunt) */
b32
polynomium_contrahe (
    Polynomium  p,
           s32  k,
       Piscina* piscina,
    Polynomium* exitus);

/* forma normalis ad unitatem +-t^k: imus = 0, coefficiens imus > 0
 * (Alexander definitum est ad +-t^k); nullum -> nullum. FALSUM si
 * summus - imus extra fines. */
b32
polynomium_normale (
    Polynomium  p,
       Piscina* piscina,
    Polynomium* exitus);

/* p(1/t): exponentes negati (fines symmetrici: semper intra) */
Polynomium
polynomium_inversum (
    Polynomium  p,
       Piscina* piscina);

/* coefficientes ordine inverso idem (p = t^k p(1/t), signo eodem):
 * symmetria omnis polynomii Alexander et Jones nodorum amphichiralium;
 * nullum symmetricum est */
b32
polynomium_est_symmetricum (
    Polynomium p);


/* ==================================================
 * Derivata, divisor communis, pars libera, translatio Taylor
 * (radices.h his innititur)
 * ================================================== */

/* p' : t^e -> e t^(e-1) (Laurent licet); FALSUM si exponens extra
 * fines */
b32
polynomium_derivata (
    Polynomium  p,
       Piscina* piscina,
    Polynomium* exitus);

/* maximus divisor communis in Q[t], forma primitiva, coefficiente
 * summo > 0 (unicus); gcd(0, 0) = 0, gcd(a, 0) = forma primitiva a.
 * Polynomia ORDINARIA solum (exponentes >= 0): in Z[t, t^-1] divisor
 * usque ad unitatem t^k ambiguus - FALSUM si exponens negativus adest. */
b32
polynomium_divisor_communis (
    Polynomium  a,
    Polynomium  b,
       Piscina* piscina,
    Polynomium* exitus);

/* pars libera quadratis: p / gcd(p, p'), primitiva, coefficiente summo
 * > 0 - easdem radices DISTINCTAS habet, simplices. nullum -> nullum,
 * constans -> 1. FALSUM sicut polynomium_divisor_communis. */
b32
polynomium_pars_libera (
    Polynomium  p,
       Piscina* piscina,
    Polynomium* exitus);

/* p(t + c), translatio Taylor; FALSUM si exponens negativus adest */
b32
polynomium_translatum (
    Polynomium  p,
        Magnus  c,
       Piscina* piscina,
    Polynomium* exitus);


/* ==================================================
 * Valor
 * ================================================== */

/* p(x) per Hornerum super fractionem; FALSUM si x = 0 et exponens
 * negativus adest */
b32
polynomium_valor (
    Polynomium  p,
       Fractio  x,
       Piscina* piscina,
       Fractio* exitus);


/* ==================================================
 * Diagnosis
 * ================================================== */

/* maximus usus (octeti) officinae internae in ultima multiplicatione
 * aut divisione exacta per officinas computata; 0 si operatio parva in
 * piscina vocantis facta est. Computator sumptus deterministicus,
 * probationibus asseribilis (sicut magnus_apex_alternarum). */
memoriae_index
polynomium_apex_officinarum (
    vacuum);

#endif /* POLYNOMIUM_H */
#line 1 "include/congruentia.h"
/* congruentia.h - Arithmetica modularis EXACTA (Z/n, n < 2^32)
 *
 * "Si numerus a numerorum b, c differentiam metitur, b et c secundum a
 * congrui dicuntur" (Gauss, Disquisitiones Arithmeticae, art. 1).
 * Residua 0 <= x < n in i32 (insignatus), modulus explicitus: nulla
 * structura, ergo ansae calidae (gradus et determinantes modulo p,
 * restitutio Sinica) sine sumptu. Producta in i64: n^2 < 2^64, C89
 * sine 128 bitis.
 *
 * Modulus n quilibet 2 <= n < 2^32 (non solum primi): inversa FALSUM
 * reddit si mdc(a, n) != 1. Argumenta arithmeticae iam reducta esse
 * debent (0 <= a < n) - ex_s64 / ex_magno reducunt. Contractus non
 * custoditur (ansa calida): n == 0 in arithmetica divisio per nullum
 * est (indefinitum); argumenta non reducta effectum falsum dant.
 * ex_s64, ex_magno n == 0 -> 0 definiunt.
 *
 * USUS:
 *   i32 p = congruentia_primus_infra(0xFFFFFFFFU);
 *   i32 x = congruentia_ex_s64(-17, p);
 *   i32 inversa;
 *   si (congruentia_inversa(x, p, &inversa)) ...
 *
 * Vide lib/congruentia.worklog.md.
 */
/* <aedilis corpus="lib/congruentia.c"/> */
#ifndef CONGRUENTIA_H
#define CONGRUENTIA_H






/* ==================================================
 * Reductio
 * ================================================== */

/* x mod n, 0 <= r < n, etiam x negativus (S64 imus incluso) */
i32
congruentia_ex_s64 (
    s64 x,
    i32 n);

/* x mod n per membra magni (magnus_residuum_parvum), sine piscina */
i32
congruentia_ex_magno (
    Magnus x,
       i32 n);


/* ==================================================
 * Arithmetica (argumenta reducta: 0 <= a, b < n)
 * ================================================== */

i32
congruentia_adde (
    i32 a,
    i32 b,
    i32 n);

i32
congruentia_subtrahe (
    i32 a,
    i32 b,
    i32 n);

i32
congruentia_multiplica (
    i32 a,
    i32 b,
    i32 n);

/* a^e mod n; 0^0 = 1 */
i32
congruentia_potentia (
    i32 a,
    i64 e,
    i32 n);

/* a^-1 mod n; FALSUM si mdc(a, n) != 1 aut n < 2 (exitus non
 * tangitur) */
b32
congruentia_inversa (
     i32  a,
     i32  n,
     i32* exitus);

/* representans symmetricus: -n/2 < x <= n/2 */
s64
congruentia_symmetrica (
    i32 a,
    i32 n);


/* ==================================================
 * Primi
 * ================================================== */

/* Miller-Rabin deterministicus (bases 2, 7, 61: exactus pro n <
 * 4759123141 > 2^32) */
b32
congruentia_est_primus (
    i32 n);

/* primus maximus < limes; 0 si nullus (limes <= 2). Series pro
 * reconstructione: p0 = primus_infra(0xFFFFFFFF), p1 =
 * primus_infra(p0), ... */
i32
congruentia_primus_infra (
    i32 limes);


/* ==================================================
 * Reconstructio Sinica (CRT)
 * ================================================== */

/* x mod M = prod(moduli) ex residuis per Garner: 0 <= x < M, aut si
 * symmetricus (verum) representans symmetricus -M/2 < x <= M/2.
 * FALSUM si moduli
 * non bini coprimi, modulus < 2, aut residuum >= modulus suus (exitus
 * non tangitur). numerus 0 -> 0. */
b32
congruentia_restitue (
    constans i32* residua,
    constans i32* moduli,
             i32  numerus,
             b32  symmetricus,
         Piscina* piscina,
          Magnus* exitus);

#endif /* CONGRUENTIA_H */
#line 1 "include/chorda_aedificator.h"
/* chorda_aedificator.h - chordas accumulare (string builder) */
#ifndef CHORDA_AEDIFICATOR_H
#define CHORDA_AEDIFICATOR_H






/* ==================================================
 * ChordaAedificator - Accumulatio efficax chordarum
 *
 * Ad chordas aedificandas quando magnitudo finalis ignota.
 * Destinatus ad generationem texti structurati:
 * - INI/JSON/XML aedificatores (casus primarii)
 * - Formatatio diariorum
 * - Generatio texti ex structuris datorum
 *
 * EXEMPLUM:
 *   				   Piscina* p = piscina_generare_dynamicum("probatio", 4096);
 *   ChordaAedificator* a = chorda_aedificator_creare(p, 256);
 *
 *   chorda_aedificator_appendere_literis(a, "nomen");
 *   chorda_aedificator_appendere_character(a, ':');
 *   chorda_aedificator_appendere_integer(a, 42);
 *   chorda_aedificator_appendere_lineam_novam(a);
 *
 *   chorda fructus = chorda_aedificator_finire(a);
 *   piscina_destruere(p);
 *
 * PROPRIETATES:
 * - Crescentia automatica capacitatis (duplicatur quando plenus)
 * - Indentationis observatio (pro impressione pulchra)
 * - Effugium specificum formati (JSON effugium inclusum)
 * - Reutilizabilis per reset()
 * - Omnes allocationes ex Piscina data
 *
 * ================================================== */

nomen structura ChordaAedificator ChordaAedificator;


/* ==================================================
 * Creatio / Destructio
 * ================================================== */

ChordaAedificator*
chorda_aedificator_creare (
           Piscina* piscina,
    memoriae_index  capacitas_initialis);

vacuum
chorda_aedificator_destruere (
    ChordaAedificator* aedificator);


/* ==================================================
 * Appendere - Singularis Character
 * ================================================== */

b32
chorda_aedificator_appendere_character (
    ChordaAedificator* aedificator,
            character  c);


/* ==================================================
 * Appendere - Chordae (Chordae et C-chordae)
 * ================================================== */

b32
chorda_aedificator_appendere_literis (
     ChordaAedificator* aedificator,
    constans character* cstr);

b32
chorda_aedificator_appendere_chorda (
    ChordaAedificator* aedificator,
               chorda  s);


/* ==================================================
 * Appendere - Numeri (Integri)
 * ================================================== */

b32
chorda_aedificator_appendere_s32 (
    ChordaAedificator* aedificator,
                  s32  n);

b32
chorda_aedificator_appendere_i32 (
    ChordaAedificator* aedificator,
                  i32  n);


/* ==================================================
 * Appendere - Numeri (Puncta Fluitantia)
 *
 * decimales: numerus locorum decimalium ostendorum
 * ================================================== */

b32
chorda_aedificator_appendere_f64 (
    ChordaAedificator* aedificator,
                  f64  n,
                  i32  decimales);

/* appendere_repetita: appende characterem n vicibus
 * Utile ad padding vel indentationem */
b32
chorda_aedificator_appendere_repetita (
    ChordaAedificator* aedificator,
            character  c,
                  i32  numerus);

/* appendere_hex_i32: appende integrum ut hexadecimale (minusculae, sine 0x)
 * Utile ad debugging vel IDs */
b32
chorda_aedificator_appendere_hex_i32 (
    ChordaAedificator* aedificator,
                  i32  n);


/* ==================================================
 * Appendere - Evasus (Specificus Formati)
 *
 * appendere_evasus_json: Effugium chordae JSON
 *   - Tractat: citationem, virgulam inversam, characteres imperantes
 *   - Proprie effugit ad usum in chordis JSON
 * ================================================== */

b32
chorda_aedificator_appendere_evasus_json (
    ChordaAedificator* aedificator,
               chorda  s);

b32
chorda_aedificator_appendere_literis_evasus_json (
     ChordaAedificator* aedificator,
    constans character* cstr);


/* ==================================================
 * Appendere - Spatium Album et Structura
 * ================================================== */

b32
chorda_aedificator_appendere_lineam_novam (
    ChordaAedificator* aedificator);

/* appendere_indentationem: appende N spatia (pro gradu currenti)
 * ubi N = gradus * spatia_per_gradum (typice 2 vel 4)
 *
 * Trade indentatio_gradus ab aedificatore, vel specifica manualiter */
b32
chorda_aedificator_appendere_indentationem (
    ChordaAedificator* aedificator,
                  i32  gradus);


/* ==================================================
 * Indentationis Observatio (pro impressione pulchra)
 *
 * Aedificatores observant internum gradum indentationis.
 * push_indentationem(): incrementa gradum
 * pop_indentationem(): decrementa gradum
 * indentatio_gradus(): interroga gradum currentem
 *
 * Modus communis:
 *   chorda_aedificator_appendere_literis(a, "{");
 *   chorda_aedificator_appendere_lineam_novam(a);
 *   chorda_aedificator_push_indentationem(a);
 *   chorda_aedificator_appendere_indentationem(a,
 *       chorda_aedificator_indentatio_gradus(a));
 *   ... contenta appendere ...
 *   chorda_aedificator_pop_indentationem(a);
 * ================================================== */

vacuum
chorda_aedificator_push_indentationem (
    ChordaAedificator* aedificator);

vacuum
chorda_aedificator_pop_indentationem (
    ChordaAedificator* aedificator);

i32
chorda_aedificator_indentatio_gradus (
    ChordaAedificator* aedificator);


/* ==================================================
 * Quaestio - Interrogatio Status
 * ================================================== */

/* longitudo: longitudo currens chordae accumulatae */
memoriae_index
chorda_aedificator_longitudo (
    ChordaAedificator* aedificator);

/* spectare: vide contentum currentem sine finiendo
 * Reddit chordam spectationem buffer currenti.
 * Validus solum usque ad proximam mutationem. */
chorda
chorda_aedificator_spectare (
    ChordaAedificator* aedificator);

/* truncare: longitudinem ad valorem minorem reducere (numquam
 * auget; capacitas servatur). Pro redditione optimistica cum
 * reversione: signum = longitudo(), scribe, si displicet
 * truncare(signum). */
vacuum
chorda_aedificator_truncare (
    ChordaAedificator* aedificator,
       memoriae_index  longitudo_nova);


/* ==================================================
 * Cyclus Vitae
 * ================================================== */

/* reset: purga contentum, serva capacitatem allocatam
 * Utile ad reutilizandum aedificatorem pro chordis multiplicibus */
vacuum
chorda_aedificator_reset (
    ChordaAedificator* aedificator);

/* finire: converte aedificatorem ad chordam
 * Transfert dominium chordae accumulatae ad vocantem.
 * Aedificator destruitur post finire.
 * Vocans debet finaliter deallocare per piscinam. */
chorda
chorda_aedificator_finire (
    ChordaAedificator* aedificator);


/* ==================================================
 * Constantae Configurationis
 * ================================================== */

/* CHORDA_AEDIFICATOR_INDENTATIO_SPATIA
 * Numerus spatiorum per gradum indentationis (typice 2 vel 4) */
#define CHORDA_AEDIFICATOR_INDENTATIO_SPATIA II


#endif /* CHORDA_AEDIFICATOR_H */
/* lib/piscina.c: statica per plagulam renominata */
#define _allocare_interna _allocare_interna_piscina
#define _allocare_tarde _allocare_tarde_piscina
#define _alveus_destruere _alveus_destruere_piscina
#define _alveus_nova _alveus_nova_piscina
#define _catena_alveus_destruere _catena_alveus_destruere_piscina
#define _catena_alveus_vacare _catena_alveus_vacare_piscina
#define _debug_imprimere _debug_imprimere_piscina
#define _exundatio _exundatio_piscina
#define _sedem_computare _sedem_computare_piscina
#define _usum_augere _usum_augere_piscina
#define Alveus Alveus_piscina
#line 1 "lib/piscina.c"
/* <portabile/> probationibus sub glibc probata 2026-08-03 */

#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#ifndef PISCINA_DEBUG
#define PISCINA_DEBUG FALSUM /* Muta ad VERUM pro imprimere debugging,
                              * vel -DPISCINA_DEBUG=1 in linea compilandi */
#endif

/* VENENUM (modus probandi, -DPISCINA_VENENUM=1): piscina_reficere
 * octetos liberatos PISCINA_OCTETUS_VENENI implet. Sine eo memoria
 * post refectionem valores veteres servat, et valor qui refectionem
 * superstat (vitium vitae) recte legi videtur - recensio polynomium-II
 * duo talia vitia plantata invenit quae suita ordinaria non videbat.
 * Porta: tools/venenum_probare.sh. */
#ifndef PISCINA_VENENUM
#define PISCINA_VENENUM FALSUM
#endif
#define PISCINA_OCTETUS_VENENI 0xA5


/* ===========================================================
 * Structura Alvei - allocatio singularis
 * =========================================================== */

nomen structura Alveus {
              vacuum* buffer;
      memoriae_index  capacitas;
      memoriae_index  offset;
    structura Alveus* sequens;
} Alveus;


/* ===========================================================
 * Structura Piscinae - regit alveos multiples
 * =========================================================== */

structura Piscina {
            Alveus* primus;
            Alveus* nunc;
    memoriae_index  mensura_alvei_initia;
         character* titulus;
               b32  est_dynamicum;
        memoriae_index  maximus_usus;
    memoriae_index  usus_currens;           /* summa offsetuum, incrementalis */
    memoriae_index  numerus_allocationum;   /* historia, numquam minuitur */
};


/* ===========================================================
 * ADIUTORES INTERNI
 * =========================================================== */

#define MEMORIAE_INDEX_MAXIMUS \
    ((memoriae_index)~(memoriae_index)ZEPHYRUM)

/* Sedes allocationis in alveo: offset ad ordinationem promotus
 * (*ordinatus) et finis allocationis (*necessaria). FALSUM si
 * ordinatio nulla aut summa circumiret (parcum …1Q6158) - vocans ut
 * defectum tractat, nihil mutatum. Probatio per spatium RELIQUUM
 * (a > MAXIMUS - b), numquam per summam: summa insignata tacite
 * circumit et 'capit' falso dicit (offset retro, allocatio proxima
 * vivam superponebat). */
interior b32
_sedem_computare (
    memoriae_index  offset,
    memoriae_index  ordinatio,
    memoriae_index  mensura,
    memoriae_index* ordinatus,
    memoriae_index* necessaria)
{
    memoriae_index promotus;

    si (   ordinatio == ZEPHYRUM
        || ordinatio - I > MEMORIAE_INDEX_MAXIMUS - offset)
    {
        redde FALSUM;
    }
    promotus = offset + (ordinatio - I);
    promotus -= promotus % ordinatio;
    si (mensura > MEMORIAE_INDEX_MAXIMUS - promotus)
    {
        redde FALSUM;
    }
    *ordinatus   = promotus;
    *necessaria  = promotus + mensura;
    redde VERUM;
}

interior vacuum
_debug_imprimere (
    constans character* piscinae_titulum,
    constans character* operatio,
        memoriae_index  mensura)
{
    si (PISCINA_DEBUG)
    {
        imprimere("[PISCINA %s] %s: %lu bytes\n", piscinae_titulum,
                  operatio, (insignatus longus)mensura);
    }
}


/* ===========================================================
 * REGIO ALVEI
 * =========================================================== */

interior Alveus*
_alveus_nova (
    memoriae_index capacitas)
{
    Alveus* alveus = (Alveus*)memoriae_allocare(magnitudo(Alveus));
    si (!alveus) redde NIHIL;

    alveus->buffer = memoriae_allocare(capacitas);
    si (!alveus->buffer)
    {
        liberare(alveus);
        redde NIHIL;
    }

    alveus->capacitas  = capacitas;
    alveus->offset     = ZEPHYRUM;
    alveus->sequens    = NIHIL;

    redde alveus;
}

interior vacuum
_alveus_destruere (
        Alveus* alveus)
{
    si (!alveus) redde;

    si (alveus->buffer) liberare(alveus->buffer);
    liberare(alveus);
}

interior vacuum
_catena_alveus_destruere (
        Alveus* alveus)
{
    dum (alveus)
    {
        Alveus* sequens_temporalis = alveus->sequens;
        _alveus_destruere(alveus);
        alveus = sequens_temporalis;
    }
}

interior vacuum
_catena_alveus_vacare (
        Alveus* alveus)
{
    dum (alveus)
    {
        memset(alveus->buffer, ZEPHYRUM, alveus->capacitas);
        alveus->offset  = ZEPHYRUM;
        alveus          = alveus->sequens;
    }
}


/* ===========================================================
 * ALLOCATIO FUNDAMENTALIS LOGICA
 * =========================================================== */

/* petitio quae circumiret (aut ordinatio nulla): ut defectus -
 * fatalis exit, conari NIHIL; piscina intacta */
interior vacuum*
_exundatio (
    constans Piscina* piscina,
      memoriae_index  mensura,
                 b32  fatalis)
{
    si (fatalis)
    {
        imprimere("ALLOCATIO PISCINAE FRACTA: %s (exundatio: mensura"
                  " %lu aut ordinatio nulla)\n",
                  piscina->titulus ? piscina->titulus : "nemo",
                  (insignatus longus)mensura);
        exire(I);
    }
    redde NIHIL;
}

/* VIA TARDA: semantica tota (alvei sequentes, alveus novus, exundatio,
 * refutatio). Extra lineam (noinline) ut via rapida infra parva maneat
 * et in vocatores inseratur. */
#if defined(__clang__) || defined(__GNUC__)
/* <tolera codex="EXTENSIO_COMPILATORIS" (>noinline, custodia GNU */
#define PISCINA_TARDA_GENUS __attribute__((noinline)) vacuum*
#else
#define PISCINA_TARDA_GENUS vacuum*
#endif
/* Macro genus reditus portat, numquam VACUA (probatio_silva_canon_
 * corpus asserit corpus nullam invocationem ZERO lexematum ferre -
 * silva ramum non-GNU legit); 'interior' visibile manet (amalgamator
 * 'static' addit functionibus sine eo). */
interior PISCINA_TARDA_GENUS
_allocare_tarde (
               Piscina* piscina,
        memoriae_index  mensura,
        memoriae_index  ordinatio,
                   b32  fatalis)
{
        memoriae_index  ordinatus_offset;
        memoriae_index  necessaria;
                vacuum* ptr;

    si (!piscina || mensura == ZEPHYRUM) redde NIHIL;

    si (!_sedem_computare(piscina->nunc->offset, ordinatio, mensura,
        &ordinatus_offset, &necessaria))
    {
        redde _exundatio(piscina, mensura, fatalis);
    }

    /* Si allocatio in alveum nunc non capit, invenire vel generare alveum novum */
    dum (necessaria > piscina->nunc->capacitas)
    {
        si (piscina->nunc->sequens)
        {
            /* Transire ad alveum sequentem */
            piscina->nunc = piscina->nunc->sequens;
            si (!_sedem_computare(piscina->nunc->offset, ordinatio,
                mensura, &ordinatus_offset, &necessaria))
            {
                redde _exundatio(piscina, mensura, fatalis);
            }
        }
        alioquin si (piscina->est_dynamicum)
        {
            Alveus* alveus_novum;

            /* Generare alveum novum */
            memoriae_index capacitas_nova =
                piscina->mensura_alvei_initia
                    > MEMORIAE_INDEX_MAXIMUS / II
                ? piscina->mensura_alvei_initia
                : piscina->mensura_alvei_initia * II;

            /* Petitio maior quam duplum: alveus ad mensuram petitionis
             * (+ basis), BASIS INTACTA. Olim basis ad hanc mensuram
             * ratchetabatur et numquam decrescebat: lib/stml.c alvei
             * 1, 2, 3, 6, 9, 18, 27, 54 MB, ultimo 54 MB VII tenente -
             * XXXIX% otiosum (RP §6, 2026-09-02). */
            si (necessaria > capacitas_nova)
            {
                /* necessaria + basis circumiret: petitio numquam
                 * satisfieri potest - refutatur ANTE malloc (olim
                 * alveus minimus et gyrus sine fine; sub ASan malloc
                 * immanis abortat) */
                si (   necessaria > MEMORIAE_INDEX_MAXIMUS
                                    - piscina->mensura_alvei_initia)
                {
                    redde _exundatio(piscina, mensura, fatalis);
                }
                capacitas_nova = necessaria
                    + piscina->mensura_alvei_initia;
            }

            alveus_novum = _alveus_nova(capacitas_nova);
            si (!alveus_novum)
            {
                si (fatalis)
                {
                    imprimere("CREATIO ALVEI FRACTA: %s\n",
                              piscina->titulus ? piscina->titulus : "nemo");
                    exire(I);
                }
                redde NIHIL;
            }

            piscina->nunc->sequens  = alveus_novum;
            piscina->nunc           = alveus_novum;

            /* alveus novus vacuus: capacitas >= necessaria prior >=
             * ordinatio - I + mensura, ergo sedes semper computatur */
            (vacuum)_sedem_computare(piscina->nunc->offset, ordinatio,
                mensura, &ordinatus_offset, &necessaria);

            _debug_imprimere(
                    piscina->titulus ? piscina->titulus : "nemo",
                    "alveus_novum",
                    capacitas_nova);
        }
        alioquin
        {
            /* Non dynamicum et nulli alvei reliqui */
            si (fatalis)
            {
                imprimere("ALLOCATIO PISCINAE FRACTA: %s (indigentia %lu)\n",
                          piscina->titulus ? piscina->titulus : "nemo",
                          (insignatus longus)necessaria);
                exire(I);
            }
            redde NIHIL;
        }
    }


        /* Allocare ex alveo nunc. Apex INCREMENTALITER (2026-09-02): olim
     * omnes alvei per allocationem percurrebantur (I.II M allocationes
     * x XVII alvei in lib/stml.c = XIII% foliorum profili); summa
     * offsetuum mutatur solum hic (delta), in vacare (nihil) et in
     * reficere (recomputata semel). */
    ptr = (character*)(piscina->nunc->buffer) + ordinatus_offset;
    piscina->usus_currens += necessaria - piscina->nunc->offset;
    piscina->nunc->offset = necessaria;
    si (piscina->usus_currens > piscina->maximus_usus)
    {
        piscina->maximus_usus = piscina->usus_currens;
    }
    piscina->numerus_allocationum += I;

    _debug_imprimere(piscina->titulus ? piscina->titulus : "nemo",
        "allocare", mensura);

    redde ptr;
}

/* VIA RAPIDA (budget B1 C2, 2026-10-28): alveus nunc capit et
 * ordinatio potentia binaria (omnes vocantes domus) - larva pro
 * divisione (olim udiv per allocationem), prologus parvus (via tarda
 * extra lineam). Eadem semantica: promotus = offset ad ordinationem;
 * probationes circuitus explicitae (promotus >= offset, necessaria >=
 * promotus). Circuitus, alveus plenus aut PISCINA_DEBUG -> via tarda,
 * quae refutat aut alveum novum generat. Rationes (usus_currens,
 * maximus_usus, numerus_allocationum) eaedem: aurum computi
 * immutatum. 10.4 -> 4.0 ns per allocationem. */
interior vacuum*
_allocare_interna (
               Piscina* piscina,
        memoriae_index  mensura,
        memoriae_index  ordinatio,
                   b32  fatalis)
{
            Alveus* alveus;
    memoriae_index  promotus;
    memoriae_index  necessaria;

    si (   !PISCINA_DEBUG && piscina != NIHIL && mensura != ZEPHYRUM
        && ordinatio                     != ZEPHYRUM
        && (ordinatio & (ordinatio - I)) == ZEPHYRUM)
    {
        alveus = piscina->nunc;
        promotus = (alveus->offset + (ordinatio - I)) & ~(ordinatio
            - I);
        necessaria = promotus + mensura;
        si (   promotus   >= alveus->offset
            && necessaria >= promotus
            && necessaria <= alveus->capacitas)
        {
            piscina->usus_currens  += necessaria - alveus->offset;
            alveus->offset         = necessaria;
            si (piscina->usus_currens > piscina->maximus_usus)
            {
                piscina->maximus_usus = piscina->usus_currens;
            }
            piscina->numerus_allocationum += I;
            redde (character*)(alveus->buffer) + promotus;
        }
    }
    redde _allocare_tarde(piscina, mensura, ordinatio, fatalis);
}


/* ===========================================================
 * GENERATIO
 * =========================================================== */

Piscina*
piscina_generare_dynamicum (
    constans character* piscinae_titulum,
        memoriae_index  mensura_alvei_initia)
{
    Alveus* alveus_primus;

    Piscina* piscina = (Piscina*)memoriae_allocare(magnitudo(Piscina));
    si (!piscina) redde NIHIL;

    alveus_primus = _alveus_nova(mensura_alvei_initia);
    si (!alveus_primus)
    {
        liberare(piscina);
        redde NIHIL;
    }

    piscina->primus                = alveus_primus;
    piscina->nunc                  = alveus_primus;
    piscina->mensura_alvei_initia  = mensura_alvei_initia;
        piscina->est_dynamicum     = VERUM;
    piscina->maximus_usus          = ZEPHYRUM;
    piscina->usus_currens          = ZEPHYRUM;
    piscina->numerus_allocationum  = ZEPHYRUM;

    si (piscinae_titulum)
    {
        memoriae_index mensura_tituli = strlen(piscinae_titulum);
        piscina->titulus = (character*)memoriae_allocare(mensura_tituli
            + I);

        si (piscina->titulus)
        {
            strcpy(piscina->titulus, piscinae_titulum);
        }
        alioquin
        {
            piscina->titulus = NIHIL;
        }
    }
    alioquin
    {
        piscina->titulus = NIHIL;
    }

    redde piscina;
}

Piscina*
piscina_generare_certae_magnitudinis (
    constans character* piscinae_titulum,
        memoriae_index  mensura_buffer)
{
    Alveus* alveus_primus;

    Piscina* piscina = (Piscina*)memoriae_allocare(magnitudo(Piscina));
    si (!piscina) redde NIHIL;

    alveus_primus = _alveus_nova(mensura_buffer);
    si (!alveus_primus)
    {
        liberare(piscina);
        redde NIHIL;
    }

    piscina->primus                = alveus_primus;
    piscina->nunc                  = alveus_primus;
    piscina->mensura_alvei_initia  = mensura_buffer;
        piscina->est_dynamicum     = FALSUM;
    piscina->numerus_allocationum  = ZEPHYRUM;
    piscina->maximus_usus          = ZEPHYRUM;
    piscina->usus_currens          = ZEPHYRUM;

    si (piscinae_titulum)
    {
        memoriae_index mensura_tituli = strlen(piscinae_titulum);
        piscina->titulus = (character*)memoriae_allocare(mensura_tituli
            + I);
        si (piscina->titulus)
        {
            strcpy(piscina->titulus, piscinae_titulum);
        }
        alioquin
        {
            piscina->titulus = NIHIL;
        }
    }
    alioquin
    {
        piscina->titulus = NIHIL;
    }

    redde piscina;
}


/* ===========================================================
 * DESTRUCTIO
 * =========================================================== */

vacuum
piscina_destruere (
        Piscina* piscina)
{
    si (!piscina) redde;

    si (piscina->primus) _catena_alveus_destruere(piscina->primus);
    si (piscina->titulus) liberare(piscina->titulus);

    liberare(piscina);
}


/* ===========================================================
 * ALLOCATIO - EXITIUM SI DEFECIT
 * =========================================================== */

vacuum*
piscina_allocare (
           Piscina* piscina,
    memoriae_index  mensura)
{
    redde _allocare_interna(piscina, mensura,
        PISCINA_ORDINATIO_ORDINARIA, VERUM);
}

vacuum*
piscina_allocare_ordinatum (
           Piscina* piscina,
    memoriae_index  mensura,
    memoriae_index  ordinatio)
{
    redde _allocare_interna(piscina, mensura, ordinatio, VERUM);
}


/* ===========================================================
 * ALLOCATIO - REDDE NIHIL SI DEFECIT
 * =========================================================== */

vacuum*
piscina_conari_allocare (
           Piscina* piscina,
    memoriae_index  mensura)
{
    redde _allocare_interna(piscina, mensura,
        PISCINA_ORDINATIO_ORDINARIA, FALSUM);
}

vacuum*
piscina_conari_allocare_ordinatum (
           Piscina* piscina,
    memoriae_index  mensura,
    memoriae_index  ordinatio)
{
    redde _allocare_interna(piscina, mensura, ordinatio, FALSUM);
}


/* ==================================================
 * AMPLIATIO (2026-10-21) - vide caput
 * ================================================== */

interior vacuum
_usum_augere (
           Piscina* piscina,
    memoriae_index  incrementum)
{
    piscina->usus_currens += incrementum;
    si (piscina->usus_currens > piscina->maximus_usus)
    {
        piscina->maximus_usus = piscina->usus_currens;
    }
}

vacuum*
piscina_conari_ampliare (
           Piscina* piscina,
            vacuum* datum,
    memoriae_index  mensura_vetus,
    memoriae_index  mensura_nova)
{
            Alveus* alveus;
    memoriae_index  incrementum;
            vacuum* buffer_novum;

    si (   !piscina || !piscina->nunc || !datum
        || mensura_nova < mensura_vetus)
    {
        redde NIHIL;
    }
    alveus       = piscina->nunc;
    incrementum  = mensura_nova - mensura_vetus;

    /* ULTIMA alvei currentis? (aequalitas monstratorum tantum) */
    si ((i8*)datum + mensura_vetus != (i8*)alveus->buffer
        + alveus->offset)
    {
        redde NIHIL;
    }

    /* I. in loco */
    si (incrementum <= alveus->capacitas - alveus->offset)
    {
        alveus->offset += incrementum;
        _usum_augere(piscina, incrementum);
        redde datum;
    }

    /* II. SOLA alvei: nemo alius in eum monstrat, ergo alveus ipse
     * moveri potest. Piscina certae magnitudinis numquam crescit. */
    si (!piscina->est_dynamicum || datum != alveus->buffer)
    {
        redde NIHIL;
    }
    si (PISCINA_VENENUM)
    {
        /* semper movere, vetus veneno implere: spectatio pendens
         * venenum legit, non contenta vetera quae recte viderentur */
        buffer_novum = memoriae_allocare(mensura_nova);
        si (!buffer_novum)
        {
            redde NIHIL;
        }
        memcpy(buffer_novum, alveus->buffer, mensura_vetus);
        memset(alveus->buffer, PISCINA_OCTETUS_VENENI,
            alveus->capacitas);
        liberare(alveus->buffer);
    }
    alioquin
    {
        buffer_novum = realloc(alveus->buffer, mensura_nova);
        si (!buffer_novum)
        {
            redde NIHIL;
        }
    }
    alveus->buffer     = buffer_novum;
    alveus->capacitas  = mensura_nova;
    alveus->offset     = mensura_nova;
    _usum_augere(piscina, incrementum);
    _debug_imprimere(piscina->titulus ? piscina->titulus : "nemo",
        "ampliare (alveus motus)", mensura_nova);
    redde buffer_novum;
}


/* ===========================================================
 * CYCLUS VITAE
 * =========================================================== */

vacuum
piscina_vacare (
        Piscina* piscina)
{
        si (!piscina) redde;
    _catena_alveus_vacare(piscina->primus);
    piscina->nunc          = piscina->primus;
    piscina->usus_currens  = ZEPHYRUM;
    _debug_imprimere(piscina->titulus ? piscina->titulus : "nemo",
        "vacare", ZEPHYRUM);
}


/* ===========================================================
 * QUAESTIO
 * =========================================================== */

memoriae_index
piscina_summa_usus (
        constans Piscina* piscina)
{
    constans Alveus* b;
     memoriae_index  summa;

    si (!piscina) redde ZEPHYRUM;

    summa = ZEPHYRUM;
    per (b = piscina->primus; b; b = b->sequens)
    {
        summa += b->offset;
    }
    redde summa;
}

memoriae_index
piscina_summa_inutilis_allocatus (
        constans Piscina* piscina)
{
    constans Alveus* b;
     memoriae_index  reliqua;

    si (!piscina) redde ZEPHYRUM;

    reliqua = ZEPHYRUM;
    per (b = piscina->primus; b; b = b->sequens)
    {
        reliqua += (b->capacitas - b->offset);
    }
    redde reliqua;
}

memoriae_index
piscina_reliqua_antequam_cresca_alvei (
        constans Piscina* piscina)
{
    si (!piscina || !piscina->nunc) redde ZEPHYRUM;
    redde piscina->nunc->capacitas - piscina->nunc->offset;
}

memoriae_index
piscina_summa_apex_usus (
        constans Piscina* piscina)
{
    redde piscina ? piscina->maximus_usus : ZEPHYRUM;
}

memoriae_index
piscina_numerus_alveorum (
        constans Piscina* piscina)
{
    constans Alveus* b;
     memoriae_index  numerus;

    si (!piscina) redde ZEPHYRUM;

    numerus = ZEPHYRUM;
    per (b = piscina->primus; b; b = b->sequens)
    {
        numerus += I;
    }
    redde numerus;
}

memoriae_index
piscina_numerus_allocationum (
        constans Piscina* piscina)
{
    redde piscina ? piscina->numerus_allocationum : ZEPHYRUM;
}


/* ===========================================================
 * NOTATIO - MARK/RESET PATTERN
 * =========================================================== */

PiscinaNotatio
piscina_notare (
        Piscina* piscina)
{
    PiscinaNotatio notatio;

    si (!piscina)
    {
        notatio.alveus_nunc  = NIHIL;
        notatio.positus      = ZEPHYRUM;
        redde notatio;
    }

    notatio.alveus_nunc  = piscina->nunc;
    notatio.positus      = piscina->nunc->offset;

    _debug_imprimere(
            piscina->titulus ? piscina->titulus : "nemo",
            "notare",
            notatio.positus);

    redde notatio;
}

vacuum
piscina_reficere (
               Piscina* piscina,
        PiscinaNotatio  notatio)
{
    Alveus* alveus_notatus;
    Alveus* alveus_iter;

    si (!piscina || !notatio.alveus_nunc) redde;

    alveus_notatus = (Alveus*)notatio.alveus_nunc;

    si (PISCINA_VENENUM)
    {
        /* octeti liberati: pars alvei notati post positum, et alvei
         * sequentes toti (usque ad offset suum) */
        si (alveus_notatus->offset > notatio.positus)
        {
            memset((i8*)alveus_notatus->buffer + notatio.positus,
                PISCINA_OCTETUS_VENENI,
                alveus_notatus->offset - notatio.positus);
        }
        per (alveus_iter = alveus_notatus->sequens; alveus_iter;
             alveus_iter = alveus_iter->sequens)
        {
            memset(alveus_iter->buffer, PISCINA_OCTETUS_VENENI,
                alveus_iter->offset);
        }
    }

    /* Reficere alveum notatum ad positionem notatam */
    alveus_notatus->offset = notatio.positus;

    /* Vacare omnes alveos post alveum notatum */
    per (alveus_iter =
        alveus_notatus->sequens; alveus_iter; alveus_iter =
        alveus_iter->sequens)
    {
        alveus_iter->offset = ZEPHYRUM;
    }

        /* Reficere piscina->nunc ad alveum notatum; summa offsetuum
     * recomputata SEMEL (alvei ante notatum offsetus servant) */
    piscina->nunc          = alveus_notatus;
    piscina->usus_currens  = ZEPHYRUM;
    per (alveus_iter = piscina->primus; alveus_iter;
         alveus_iter = alveus_iter->sequens)
    {
        piscina->usus_currens += alveus_iter->offset;
    }

    _debug_imprimere(
            piscina->titulus ? piscina->titulus : "nemo",
            "reficere",
            notatio.positus);
}

b32
piscina_potesne_allocare (
        constans Piscina* piscina,
          memoriae_index  mensura)
{
    memoriae_index reliqua;

    si (!piscina || !piscina->nunc) redde FALSUM;

    reliqua = piscina->nunc->capacitas - piscina->nunc->offset;

    /* Pro piscinis dynamicis, semper possibile (crescet) */
    si (piscina->est_dynamicum) redde VERUM;

    /* Pro piscinis certae magnitudinis, verificare spatium */
    redde mensura <= reliqua ? VERUM : FALSUM;
}
#undef _allocare_interna
#undef _allocare_tarde
#undef _alveus_destruere
#undef _alveus_nova
#undef _catena_alveus_destruere
#undef _catena_alveus_vacare
#undef _debug_imprimere
#undef _exundatio
#undef _sedem_computare
#undef _usum_augere
#undef Alveus
#undef MEMORIAE_INDEX_MAXIMUS
#undef PISCINA_DEBUG
#undef PISCINA_OCTETUS_VENENI
#undef PISCINA_TARDA_GENUS
#undef PISCINA_VENENUM
/* lib/sors.c: statica per plagulam renominata */
#define _pcg_initiare _pcg_initiare_sors
#define _splitmix_proximum _splitmix_proximum_sors
#line 1 "lib/sors.c"
/* sors.c - Numeri pseudo-fortuiti seminabiles (PCG32 + SplitMix64)
 *
 * PCG32 (O'Neill): status LXIV bits, effusio XXXII bits per
 * 'xorshift + rotatio'. SplitMix64 (Vigna) semen usoris in statum
 * initialem bene mixtum vertit. Vide lib/sors.worklog.md.
 */


#define SORS_MULTIPLICATOR  6364136223846793005ULL
#define SPLITMIX_GAMMA      0x9E3779B97F4A7C15ULL
#define SPLITMIX_MISCENS_I   0xBF58476D1CE4E5B9ULL
#define SPLITMIX_MISCENS_II  0x94D049BB133111EBULL

/* SplitMix64: statum provehit, valorem mixtum reddit */
interior i64
_splitmix_proximum (
    i64* x)
{
    i64 z;

    *x  = *x + SPLITMIX_GAMMA;
    z   = *x;
    z   = (z ^ (z >> XXX)) * SPLITMIX_MISCENS_I;
    z   = (z ^ (z >> XXVII)) * SPLITMIX_MISCENS_II;
    redde z ^ (z >> XXXI);
}

/* PCG32 initium canonicum (pcg32_srandom_r): status nullus,
 * incrementum impar ex serie, gradus, status += initium, gradus */
interior vacuum
_pcg_initiare (
    Sors* s,
     i64  initium,
     i64  series)
{
    s->status       = 0ULL;
    s->incrementum  = (series << I) | 1ULL;
    (vacuum)sors_proximum(s);
    s->status = s->status + initium;
    (vacuum)sors_proximum(s);
}

vacuum
sors_seminare (
    Sors* s,
     i64  semen,
     i64  series)
{
    i64 x = semen;

    _pcg_initiare(s, _splitmix_proximum(&x), series);
}

Sors
sors_derivare (
    constans Sors* s,
              i64  clavis)
{
    Sors filius;
     i64 y = s->status + clavis * SPLITMIX_GAMMA;

    sors_seminare(&filius, _splitmix_proximum(&y) ^ s->incrementum,
        clavis);
    redde filius;
}

i32
sors_proximum (
    Sors* s)
{
    i64 vetus = s->status;
    i32 mixtum;
    i32 rotatio;

    s->status  = vetus * SORS_MULTIPLICATOR + s->incrementum;
    mixtum     = (i32)(((vetus >> XVIII) ^ vetus) >> XXVII);
    rotatio    = (i32)(vetus >> LIX);
    redde (mixtum >> rotatio) | (mixtum << ((0U - rotatio) & XXXI));
}

i32
sors_intra (
    Sors* s,
     i32  limes)
{
    i64 productum;
    i32 inferior;

    si (limes == ZEPHYRUM)
    {
        redde ZEPHYRUM;
    }
    productum  = (i64)sors_proximum(s) * (i64)limes;
    inferior   = (i32)productum;
    si (inferior < limes)
    {
        i32 limen = (0U - limes) % limes;

        dum (inferior < limen)
        {
            productum  = (i64)sors_proximum(s) * (i64)limes;
            inferior   = (i32)productum;
        }
    }
    redde (i32)(productum >> XXXII);
}

s32
sors_inter (
    Sors* s,
     s32  imum,
     s32  summum)
{
    i64 spatium;

    si (imum >= summum)
    {
        redde imum;
    }
    spatium = (i64)((s64)summum - (s64)imum) + 1ULL;
    si (spatium > 0xFFFFFFFFULL)
    {
        redde (s32)sors_proximum(s);
    }
    redde (s32)((s64)imum + (s64)sors_intra(s, (i32)spatium));
}

f64
sors_f64 (
    Sors* s)
{
    i32 superior = sors_proximum(s) >> V;
    i32 inferior = sors_proximum(s) >> VI;

    redde ((f64)superior * 67108864.0 + (f64)inferior)
        / 9007199254740992.0;
}

f32
sors_f32 (
    Sors* s)
{
    redde (f32)(sors_proximum(s) >> VIII) * (1.0f / 16777216.0f);
}

b32
sors_casu (
    Sors* s,
     i32  numerator,
     i32  denominator)
{
    si (denominator == ZEPHYRUM)
    {
        redde FALSUM;
    }
    redde sors_intra(s, denominator) < numerator;
}

vacuum
sors_miscere (
      Sors* s,
    vacuum* elementa,
       i32  numerus,
       i32  magnitudo_elementi)
{
     i8* octeti = (i8*)elementa;
    i32  i;

    si (elementa == NIHIL || numerus < II)
    {
        redde;
    }
    per (i = numerus - I; i > ZEPHYRUM; i--)
    {
        i32 j = sors_intra(s, i + I);
        i32 k;

        si (j == i)
        {
            perge;
        }
        per (k = ZEPHYRUM; k < magnitudo_elementi; k++)
        {
            i8 transitus = octeti[i * magnitudo_elementi + k];

            octeti[i * magnitudo_elementi + k]  =
                octeti[j * magnitudo_elementi + k];
            octeti[j * magnitudo_elementi + k]  = transitus;
        }
    }
}

i32
sors_lcg_classicus (
    i32* status)
{
    *status = *status * 1103515245U + 12345U;
    redde *status;
}
#undef _pcg_initiare
#undef _splitmix_proximum
#undef SORS_MULTIPLICATOR
#undef SPLITMIX_GAMMA
#undef SPLITMIX_MISCENS_I
#undef SPLITMIX_MISCENS_II
/* lib/chorda.c: statica per plagulam renominata */
#define _chorda_nullum_habet _chorda_nullum_habet_chorda
#define _extrahere_verba _extrahere_verba_chorda
#line 1 "lib/chorda.c"
/* <portabile/> probationibus sub glibc probata 2026-08-03 */




#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <stdio.h>

#define CHORDA_FRIATUM_OFFSET  2166136261U
#define CHORDA_FRIATUM_PRIMUS    16777619U


/* ==================================================
 * Constructores
 * ================================================== */

chorda
chorda_ex_literis (
    constans character* litterae,
               Piscina* piscina)
{
    chorda  fructus;
       i32  mensura;
        i8* allocatus;

    si (!litterae || !piscina)
    {
        fructus.mensura  = ZEPHYRUM;
        fructus.datum    = NIHIL;
        redde fructus;
    }

      mensura = (i32)strlen(litterae);
    allocatus = (i8*)piscina_allocare(piscina, mensura);

    si (!allocatus)
    {
        fructus.mensura  = ZEPHYRUM;
        fructus.datum    = NIHIL;
        redde fructus;
    }

    memcpy(allocatus, litterae, mensura);
    fructus.mensura  = mensura;
    fructus.datum    = allocatus;
    redde fructus;
}

chorda
chorda_ex_buffer (
     i8* buffer,
    i32  mensura)
{
    chorda fructus;

    si (!buffer)
    {
        fructus.mensura  = ZEPHYRUM;
        fructus.datum    = NIHIL;
        redde fructus;
    }

    fructus.mensura  = mensura;
    fructus.datum    = buffer;

    redde fructus;
}

chorda
chorda_sectio (
    chorda s,
       i32 initium,
       i32 finis)
{
    chorda fructus;

    si (!s.datum || initium > finis || finis > s.mensura)
    {
        fructus.mensura  = ZEPHYRUM;
        fructus.datum    = NIHIL;
        redde fructus;
    }

    fructus.mensura  = finis - initium;
    fructus.datum    = s.datum + initium;

    redde fructus;
}

chorda
chorda_transcribere (
     chorda  s,
    Piscina* piscina)
{
    chorda  fructus;
        i8* allocatus;

    si (!piscina || !s.datum || s.mensura == ZEPHYRUM)
    {
        fructus.mensura  = ZEPHYRUM;
        fructus.datum    = NIHIL;
        redde fructus;
    }

    allocatus = (i8*)piscina_allocare(piscina, s.mensura);
    si (!allocatus)
    {
        fructus.mensura  = ZEPHYRUM;
        fructus.datum    = NIHIL;
        redde fructus;
    }

    memcpy(allocatus, s.datum, s.mensura);

    fructus.mensura  = s.mensura;
    fructus.datum    = allocatus;

    redde fructus;
}

chorda
chorda_concatenare (
     chorda  a,
     chorda  b,
    Piscina* piscina)
{
    chorda  fructus;
        i8* allocatus;
       i32  mensura_totalis;

    si (!piscina)
    {
        fructus.mensura  = ZEPHYRUM;
        fructus.datum    = NIHIL;
        redde fructus;
    }

    /* Si a vacuus est, redde transcriptionem b */
    si (a.mensura == ZEPHYRUM || !a.datum)
    {
        redde chorda_transcribere(b, piscina);
    }

    /* Si b vacuus est, redde transcriptionem a */
    si (b.mensura == ZEPHYRUM || !b.datum)
    {
        redde chorda_transcribere(a, piscina);
    }

    mensura_totalis  = a.mensura + b.mensura;
    allocatus        = (i8*)piscina_allocare(piscina, mensura_totalis);
    si (!allocatus)
    {
        fructus.mensura  = ZEPHYRUM;
        fructus.datum    = NIHIL;
        redde fructus;
    }

    memcpy(allocatus,             a.datum, (memoriae_index)a.mensura);
    memcpy(allocatus + a.mensura, b.datum, (memoriae_index)b.mensura);

    fructus.mensura  = mensura_totalis;
    fructus.datum    = allocatus;

    redde fructus;
}

chorda
chorda_praecidi_laterale (
     chorda  s,
    Piscina* piscina)
{
    chorda fructus;
       i32 initium;
       i32 finis;
       i32 i;

    si (!piscina || !s.datum || s.mensura == ZEPHYRUM)
    {
        fructus.mensura  = ZEPHYRUM;
        fructus.datum    = NIHIL;
        redde fructus;
    }

    /* initium = sententia "non inventum" (s.mensura): chorda tota
	 * spatia -> initium >= finis -> vacua redditur (ante 2026-07-17
	 * initium ZEPHYRUM manebat ET circulus retro insignatus
	 * volvebatur - circulus infinitus cum lectionibus feris) */
    initium  = s.mensura;
    finis    = s.mensura;

    per (i = ZEPHYRUM; i < s.mensura; i++)
    {
        si (!isspace((i8)s.datum[i]))
        {
            initium = i;
            frange;
        }
    }

    /* idioma numerus-deorsum: i insignatus numquam sub zephyrum */
    per (i = s.mensura; i > ZEPHYRUM; i--)
    {
        si (!isspace((i8)s.datum[i - I]))
        {
            finis = i;
            frange;
        }
    }

    si (initium >= finis)
    {
        fructus.mensura  = ZEPHYRUM;
        fructus.datum    = NIHIL;
        redde fructus;
    }

    redde chorda_sectio(s, initium, finis);
}


/* ==================================================
 * Divisio
 * ================================================== */

chorda_fissio_fructus
chorda_fissio (
       chorda  s,
    character  delim,
      Piscina* piscina)
{
    chorda_fissio_fructus  fructus;
                   chorda* elementa;
                      i32  capacitas;
                      i32  numerus;
                      i32  initium;
                      i32  i;

    si (!piscina || !s.datum || s.mensura == ZEPHYRUM)
    {
        fructus.elementa  = NIHIL;
        fructus.numerus   = ZEPHYRUM;
        redde fructus;
    }

    capacitas = XVI;
    elementa = (chorda*)piscina_allocare(piscina,
        capacitas * magnitudo(chorda));
    si (!elementa)
    {
        fructus.elementa  = NIHIL;
        fructus.numerus   = ZEPHYRUM;
        redde fructus;
    }

    numerus = ZEPHYRUM;
    initium = ZEPHYRUM;

    per (i = ZEPHYRUM; i <= s.mensura; i++)
    {
        b32 est_delim = (i < s.mensura && s.datum[i] == delim);
        b32 est_finis = (i == s.mensura);

        si (est_delim || est_finis)
        {
            si (numerus >= capacitas)
            {
                 chorda* elementa_nova;
                    i32  j;

                capacitas *= II;
                elementa_nova = (chorda*)piscina_allocare(piscina,
                    capacitas * magnitudo(chorda));
                si (!elementa_nova)
                {
                    fructus.elementa  = NIHIL;
                    fructus.numerus   = ZEPHYRUM;
                    redde fructus;
                }

                /* Transcribere elementa veteres ad array novum */
                per (j = ZEPHYRUM; j < numerus; j++)
                {
                    elementa_nova[j] = elementa[j];
                }

                elementa = elementa_nova;
            }

            elementa[numerus] = chorda_sectio(s, initium, i);
            numerus++;
            initium = i + I;
        }
    }

    fructus.elementa  = elementa;
    fructus.numerus   = numerus;
    redde fructus;
}


/* ==================================================
 * Comparatio
 * ================================================== */

b32
chorda_aequalis (
    chorda a,
    chorda b)
{
    si (a.mensura != b.mensura)
    {
        redde FALSUM;
    }

    si (a.datum == b.datum)
    {
        redde VERUM;
    }

    redde memcmp(a.datum, b.datum, a.mensura) == ZEPHYRUM;
}

b32
chorda_aequalis_literis (
                chorda  s,
    constans character* cstr)
{
    i32 i;

    si (!cstr || (s.datum == NIHIL && s.mensura > ZEPHYRUM))
    {
        redde FALSUM;
    }

    /* COMPARATIO DUM LEGITUR (budget B1 C3, 2026-10-28): olim strlen
     * literarum totum ANTE comparationem - catenae 'si (... "EXEMPLAR")
     * alioquin si (... "PER") ...' quamque litteram plene metiebantur
     * pro discrimine in octeto primo. Nunc exitus ad discrimen primum
     * aut ad finem literarum; aequalitas = literae ibi finiuntur ubi
     * chorda. NUL intra chordam: literae ibi finiuntur, chorda non ->
     * FALSUM (ut olim). */
    per (i = ZEPHYRUM; i < s.mensura; i++)
    {
        si (cstr[i] == '\0' || (character)s.datum[i] != cstr[i])
        {
            redde FALSUM;
        }
    }

    redde cstr[s.mensura] == '\0';
}

b32
chorda_aequalis_case_insensitivus (
    chorda a,
    chorda b)
{
    memoriae_index i;

    si (a.mensura != b.mensura)
    {
        redde FALSUM;
    }

    per (i = ZEPHYRUM; i < a.mensura; i++)
    {
        si (tolower((character)a.datum[i])
            != tolower((character)b.datum[i]))
        {
            redde FALSUM;
        }
    }

    redde VERUM;
}

s32
chorda_comparare (
    chorda a,
    chorda b)
{
    memoriae_index minima_mensura;
               s32 cmp_result;

    minima_mensura  = a.mensura < b.mensura ? a.mensura : b.mensura;
    cmp_result      = memcmp(a.datum, b.datum, minima_mensura);

    si (cmp_result != ZEPHYRUM)
    {
        redde cmp_result;
    }

    si (a.mensura < b.mensura) redde -I;
    si (a.mensura > b.mensura) redde I;

    redde ZEPHYRUM;
}


/* ==================================================
 * Quaestio
 * ================================================== */

b32
chorda_continet (
    chorda fenum,
    chorda acus)
{
    memoriae_index i;

    si (!fenum.datum || !acus.datum || acus.mensura > fenum.mensura)
    {
        redde FALSUM;
    }

    si (acus.mensura == ZEPHYRUM)
    {
        redde VERUM;
    }

    per (i = ZEPHYRUM; i <= fenum.mensura - acus.mensura; i++)
    {
        si (memcmp(fenum.datum + i, acus.datum, acus.mensura)
            == ZEPHYRUM)
        {
            redde VERUM;
        }
    }

    redde FALSUM;
}

b32
chorda_incipit (
    chorda s,
    chorda prefixum)
{
    si (!s.datum || !prefixum.datum || prefixum.mensura > s.mensura)
    {
        redde FALSUM;
    }

    si (prefixum.mensura == ZEPHYRUM)
    {
        redde VERUM;
    }

    redde memcmp(s.datum, prefixum.datum, prefixum.mensura) == ZEPHYRUM;
}

b32
chorda_terminatur (
    chorda s,
    chorda suffixum)
{
    memoriae_index offset;

    si (!s.datum || !suffixum.datum || suffixum.mensura > s.mensura)
    {
        redde FALSUM;
    }

    si (suffixum.mensura == ZEPHYRUM)
    {
        redde VERUM;
    }

    offset = s.mensura - suffixum.mensura;
    redde memcmp(s.datum + offset, suffixum.datum, suffixum.mensura)
        == ZEPHYRUM;
}

chorda
chorda_invenire (
    chorda fenum,
    chorda acus)
{
    memoriae_index i;
            chorda fructus;

    si (!fenum.datum || !acus.datum || acus.mensura > fenum.mensura)
    {
        fructus.mensura  = ZEPHYRUM;
        fructus.datum    = NIHIL;

        redde fructus;
    }

    si (acus.mensura == ZEPHYRUM)
    {
        redde fenum;
    }

    per (i = ZEPHYRUM; i <= fenum.mensura - acus.mensura; i++)
    {
        si (memcmp(fenum.datum + i, acus.datum, acus.mensura)
            == ZEPHYRUM)
        {
            fructus.mensura  = acus.mensura;
            fructus.datum    = fenum.datum + i;
            redde fructus;
        }
    }

    fructus.mensura  = ZEPHYRUM;
    fructus.datum    = NIHIL;

    redde fructus;
}

s32
chorda_invenire_index (
    chorda fenum,
    chorda acus)
{
    i32 i;

    si (!fenum.datum || !acus.datum || acus.mensura > fenum.mensura)
    {
        redde -I;
    }

    si (acus.mensura == ZEPHYRUM)
    {
        redde ZEPHYRUM;
    }

    per (i = ZEPHYRUM; i <= fenum.mensura - acus.mensura; i++)
    {
        si (memcmp(fenum.datum + i, acus.datum,
            (memoriae_index)acus.mensura) == ZEPHYRUM)
        {
            redde (s32)i;
        }
    }

    redde -I;
}

chorda
chorda_invenire_ultimum (
    chorda fenum,
    chorda acus)
{
    chorda fructus;
       s32 i;
       s32 max_i;
       s32 ultima_positio;

    si (!fenum.datum || !acus.datum || acus.mensura > fenum.mensura)
    {
        fructus.mensura  = ZEPHYRUM;
        fructus.datum    = NIHIL;
        redde fructus;
    }

    si (acus.mensura == ZEPHYRUM)
    {
        redde fenum;
    }

    ultima_positio  = -I;
    max_i           = (s32)(fenum.mensura - acus.mensura);

    per (i = max_i; i >= ZEPHYRUM; i--)
    {
        si (memcmp(fenum.datum + i, acus.datum,
            (memoriae_index)acus.mensura) == ZEPHYRUM)
        {
            ultima_positio = i;
            frange;
        }
    }

    si (ultima_positio < ZEPHYRUM)
    {
        fructus.mensura  = ZEPHYRUM;
        fructus.datum    = NIHIL;
        redde fructus;
    }

    fructus.mensura  = acus.mensura;
    fructus.datum    = fenum.datum + ultima_positio;
    redde fructus;
}

s32
chorda_invenire_ultimum_index (
    chorda fenum,
    chorda acus)
{
    s32 i;
    s32 max_i;

    si (!fenum.datum || !acus.datum || acus.mensura > fenum.mensura)
    {
        redde -I;
    }

    si (acus.mensura == ZEPHYRUM)
    {
        redde (s32)fenum.mensura;
    }

    max_i = (s32)(fenum.mensura - acus.mensura);

    per (i = max_i; i >= ZEPHYRUM; i--)
    {
        si (memcmp(fenum.datum + i, acus.datum,
            (memoriae_index)acus.mensura) == ZEPHYRUM)
        {
            redde i;
        }
    }

    redde -I;
}

i32
chorda_numerare_occurrentia (
    chorda fenum,
    chorda acus)
{
    i32 count;
    i32 positus;

    si (   !fenum.datum || !acus.datum || acus.mensura > fenum.mensura
        || acus.mensura == ZEPHYRUM)
    {
        redde ZEPHYRUM;
    }

    count    = ZEPHYRUM;
    positus  = ZEPHYRUM;

    dum (positus <= fenum.mensura - acus.mensura)
    {
        si (memcmp(fenum.datum + positus, acus.datum,
            (memoriae_index)acus.mensura) == ZEPHYRUM)
        {
            count++;
            positus += acus.mensura;
        }
        alioquin
        {
            positus++;
        }
    }

    redde count;
}


/* ==================================================
 * Manipulatio
 * ================================================== */

chorda
chorda_praecidere (
    chorda s)
{
    i32 initium;
    i32 finis;
    si (!s.datum || s.mensura == ZEPHYRUM)
    {
        redde s;
    }

    initium  = ZEPHYRUM;
    finis    = s.mensura;

    /* Praecidere initium */
    dum (initium < s.mensura && isspace((character)s.datum[initium]))
    {
        initium++;
    }

    /* Praecidere finis */
    dum (finis > initium && isspace((character)s.datum[finis - I]))
    {
        finis--;
    }

    redde chorda_sectio(s, initium, finis);
}

chorda
chorda_minuscula (
     chorda  s,
    Piscina* piscina)
{
            chorda  fructus;
         character* allocatus;
    memoriae_index  i;

    si (!piscina || !s.datum || s.mensura == ZEPHYRUM)
    {
        fructus.mensura  = ZEPHYRUM;
        fructus.datum    = NIHIL;

        redde fructus;
    }

    allocatus = (character*)piscina_allocare(piscina, s.mensura);
    si (!allocatus)
    {
        fructus.mensura  = ZEPHYRUM;
        fructus.datum    = NIHIL;

        redde fructus;
    }

    per (i = ZEPHYRUM; i < s.mensura; i++)
    {
        allocatus[i] = (character)tolower((character)s.datum[i]);
    }

    fructus.mensura  = s.mensura;
    fructus.datum    = (i8*)(void*)allocatus;

    redde fructus;
}

chorda
chorda_maiuscula (
     chorda  s,
    Piscina* piscina)
{
            chorda  fructus;
         character* allocatus;
    memoriae_index  i;

    si (!piscina || !s.datum || s.mensura == ZEPHYRUM)
    {
        fructus.mensura  = ZEPHYRUM;
        fructus.datum    = NIHIL;

        redde fructus;
    }

    allocatus = (character*)piscina_allocare(piscina,
        (memoriae_index)s.mensura);
    si (!allocatus)
    {
        fructus.mensura  = ZEPHYRUM;
        fructus.datum    = NIHIL;

        redde fructus;
    }

    per (i = ZEPHYRUM; i < (memoriae_index)s.mensura; i++)
    {
        allocatus[i] = (character)toupper((character)s.datum[i]);
    }

    fructus.mensura  = s.mensura;
    fructus.datum    = (i8*)(void*)allocatus;

    redde fructus;
}

chorda
chorda_praecidere_sinistram (
    chorda s)
{
    i32 initium;

    si (!s.datum || s.mensura == ZEPHYRUM)
    {
        redde s;
    }

    initium = ZEPHYRUM;

    dum (initium < s.mensura && isspace((character)s.datum[initium]))
    {
        initium++;
    }

    redde chorda_sectio(s, initium, s.mensura);
}

chorda
chorda_praecidere_dextram (
    chorda s)
{
    i32 finis;

    si (!s.datum || s.mensura == ZEPHYRUM)
    {
        redde s;
    }

    finis = s.mensura;

    dum (finis > ZEPHYRUM && isspace((character)s.datum[finis - I]))
    {
        finis--;
    }

    redde chorda_sectio(s, ZEPHYRUM, finis);
}

chorda
chorda_substituere (
      chorda  s,
      chorda  antiquum,
      chorda  novum,
     Piscina* piscina)
{
    chorda  fructus;
       i32  numerus_occurrentia;
       i32  mensura_nova;
        i8* allocatus;
       i32  positus_lecti;
       i32  positus_scripti;
       i32  i;

    si (!piscina)
    {
        fructus.mensura  = ZEPHYRUM;
        fructus.datum    = NIHIL;
        redde fructus;
    }

    /* Si antiquum vacuus, redde copiam originalem */
    si (!antiquum.datum || antiquum.mensura == ZEPHYRUM)
    {
        redde chorda_transcribere(s, piscina);
    }

    /* Si s vacuus, redde vacuus */
    si (!s.datum || s.mensura == ZEPHYRUM)
    {
        fructus.mensura  = ZEPHYRUM;
        fructus.datum    = NIHIL;
        redde fructus;
    }

    /* Numerare occurrentias */
    numerus_occurrentia = chorda_numerare_occurrentia(s, antiquum);

    si (numerus_occurrentia == ZEPHYRUM)
    {
        redde chorda_transcribere(s, piscina);
    }

    /* Calculare mensuram novam */
    mensura_nova = s.mensura + (numerus_occurrentia * (novum.mensura
        - antiquum.mensura));

    si (mensura_nova <= ZEPHYRUM)
    {
        fructus.mensura  = ZEPHYRUM;
        fructus.datum    = NIHIL;
        redde fructus;
    }

    allocatus = (i8*)piscina_allocare(piscina,
        (memoriae_index)mensura_nova);
    si (!allocatus)
    {
        fructus.mensura  = ZEPHYRUM;
        fructus.datum    = NIHIL;
        redde fructus;
    }

    positus_lecti    = ZEPHYRUM;
    positus_scripti  = ZEPHYRUM;

    dum (positus_lecti < s.mensura)
    {
        /* Verificare si hic est antiquum */
        si (   positus_lecti <= s.mensura - antiquum.mensura
            && memcmp(s.datum + positus_lecti, antiquum.datum,
            (memoriae_index)antiquum.mensura) == ZEPHYRUM)
        {
            /* Scribere novum */
            per (i = ZEPHYRUM; i < novum.mensura; i++)
            {
                allocatus[positus_scripti++] = novum.datum[i];
            }
            positus_lecti += antiquum.mensura;
        }
        alioquin
        {
            allocatus[positus_scripti++] = s.datum[positus_lecti++];
        }
    }

    fructus.mensura  = mensura_nova;
    fructus.datum    = allocatus;
    redde fructus;
}

chorda
chorda_invertere (
     chorda  s,
    Piscina* piscina)
{
    chorda  fructus;
        i8* allocatus;
       i32  i;

    si (!piscina || !s.datum || s.mensura == ZEPHYRUM)
    {
        fructus.mensura  = ZEPHYRUM;
        fructus.datum    = NIHIL;
        redde fructus;
    }

    allocatus = (i8*)piscina_allocare(piscina,
        (memoriae_index)s.mensura);
    si (!allocatus)
    {
        fructus.mensura  = ZEPHYRUM;
        fructus.datum    = NIHIL;
        redde fructus;
    }

    per (i = ZEPHYRUM; i < s.mensura; i++)
    {
        allocatus[i] = s.datum[s.mensura - I - i];
    }

    fructus.mensura  = s.mensura;
    fructus.datum    = allocatus;
    redde fructus;
}

chorda
chorda_duplicare (
     chorda  s,
        i32  numerus,
    Piscina* piscina)
{
    chorda  fructus;
        i8* allocatus;
       i32  mensura_nova;
       i32  i;

    si (!piscina || numerus <= ZEPHYRUM)
    {
        fructus.mensura  = ZEPHYRUM;
        fructus.datum    = NIHIL;
        redde fructus;
    }

    si (!s.datum || s.mensura == ZEPHYRUM)
    {
        fructus.mensura  = ZEPHYRUM;
        fructus.datum    = NIHIL;
        redde fructus;
    }

    mensura_nova = s.mensura * numerus;

    allocatus = (i8*)piscina_allocare(piscina,
        (memoriae_index)mensura_nova);
    si (!allocatus)
    {
        fructus.mensura  = ZEPHYRUM;
        fructus.datum    = NIHIL;
        redde fructus;
    }

    per (i = ZEPHYRUM; i < numerus; i++)
    {
        memcpy(allocatus + (i * s.mensura), s.datum,
            (memoriae_index)s.mensura);
    }

    fructus.mensura  = mensura_nova;
    fructus.datum    = allocatus;
    redde fructus;
}


/* ==================================================
 * Convenientia
 * ================================================== */

character*
chorda_ut_cstr (
     chorda  s,
    Piscina* piscina)
{
    character* allocatus;

    si (!s.datum)
    {
        redde NIHIL;
    }

    allocatus = (character*)piscina_allocare(piscina, s.mensura + I);
    si (!allocatus)
    {
        redde NIHIL;
    }

    memcpy(allocatus, s.datum, s.mensura);
    allocatus[s.mensura] = '\0';

    redde allocatus;
}

/* NULLUM insertum? Conversiones numericae per cstr transeunt, ubi
 * NULLUM tacite truncaret ('1\0garbage' -> 1, quia *terminus == '\0'
 * VERUM est AD nullum insertum). Custodia UNA in limine. */
interior b32
_chorda_nullum_habet (
    chorda s)
{
    i32 i;

    per (i = ZEPHYRUM; i < s.mensura; i++)
    {
        si (s.datum[i] == ZEPHYRUM)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

b32
chorda_ut_s32 (
    chorda  s,
       s32* fructus)
{
          character* cstr_temporalis;
          character* terminus;
    signatus longus  longus_valor;

    si (   !s.datum || !fructus || s.mensura == ZEPHYRUM
        || _chorda_nullum_habet(s))
    {
        redde FALSUM;
    }

    cstr_temporalis = (character*)memoriae_allocare(s.mensura + I);
    si (!cstr_temporalis)
    {
        redde FALSUM;
    }

    memcpy(cstr_temporalis, s.datum, s.mensura);
    cstr_temporalis[s.mensura] = '\0';

    longus_valor = strtol(cstr_temporalis, &terminus, X);

    si (   terminus     != cstr_temporalis && *terminus == '\0'
        && longus_valor <= 2147483647L
        && longus_valor >= -2147483647L - 1L)
    {
        *fructus = (s32)longus_valor;
        liberare(cstr_temporalis);
        redde VERUM;
    }

    liberare(cstr_temporalis);
    redde FALSUM;
}

b32
chorda_ut_i32 (
    chorda  s,
       i32* fructus)
{
            character* cstr_temporalis;
            character* terminus;
    insignatus longus  valor;

    si (   !s.datum || !fructus || s.mensura == ZEPHYRUM
        || _chorda_nullum_habet(s) || s.datum[ZEPHYRUM] == '-')
    {
        redde FALSUM;
    }

    cstr_temporalis = (character*)memoriae_allocare(s.mensura + I);
    si (!cstr_temporalis)
    {
        redde FALSUM;
    }

    memcpy(cstr_temporalis, s.datum, s.mensura);
    cstr_temporalis[s.mensura] = '\0';

    valor = strtoul(cstr_temporalis, &terminus, X);


    /* Confer si tota chorda parata est */
    si (   terminus != cstr_temporalis && *terminus == '\0'
        && valor    <= 4294967295UL)
    {
        *fructus = (i32)valor;
        liberare(cstr_temporalis);
        redde VERUM;
    }

    liberare(cstr_temporalis);
    redde FALSUM;
}


/* ==================================================
 * FRIATIO
 * ================================================== */

i32
chorda_friare (
    chorda s)
{
    /* Algoritmus FNV-1a friationis */
    i32 friatum;
    i32 i;

    friatum = CHORDA_FRIATUM_OFFSET;

    per (i = ZEPHYRUM; i < s.mensura; i++)
    {
        friatum ^= (i8)s.datum[i];
        friatum *= CHORDA_FRIATUM_PRIMUS;
    }

    redde friatum;
}


/* ==================================================
 * Conversio Casus
 * ================================================== */

/* Interior: Extrahere verba ex chorda
 * Regulae:
 * - Characteres non-alphanumerici sunt delimitatores (omittuntur)
 * - Transitio minuscula→maiuscula incipit verbum novum
 * - Littera post digitum incipit verbum novum
 * - Maiusculae consecutivae ante minusculam: scinde ante ultimam maiusculam
 */
interior chorda_fissio_fructus
_extrahere_verba (
       chorda  s,
      Piscina* piscina)
{
    chorda_fissio_fructus  fructus;
                   chorda* verba;
                      i32  capacitas;
                      i32  numerus;
                      i32  i;
                      s32  initium_verbi;
                      b32  in_verbo;
                character  c_currens;
                character  c_praecedans;

    fructus.elementa  = NIHIL;
    fructus.numerus   = ZEPHYRUM;

    si (!s.datum || s.mensura == ZEPHYRUM || !piscina)
    {
        redde fructus;
    }

    capacitas = XVI;
    verba = (chorda*)piscina_allocare(piscina,
        (memoriae_index)capacitas * magnitudo(chorda));
    si (!verba)
    {
        redde fructus;
    }

    numerus        = ZEPHYRUM;
    initium_verbi  = -I;
    in_verbo       = FALSUM;
    c_praecedans   = '\0';

    per (i = ZEPHYRUM; i <= s.mensura; i++)
    {
        b32 est_finis        = (i == s.mensura);
        b32 est_alpha        = FALSUM;
        b32 est_digitus      = FALSUM;
        b32 est_maiuscula    = FALSUM;
        b32 praec_minuscula  = FALSUM;
        b32 praec_digitus    = FALSUM;
        b32 praec_maiuscula  = FALSUM;
        b32 debet_scindere   = FALSUM;

        si (!est_finis)
        {
            c_currens      = (character)s.datum[i];
            est_alpha      = isalpha((integer)c_currens) != ZEPHYRUM;
            est_digitus    = isdigit((integer)c_currens) != ZEPHYRUM;
            est_maiuscula  = isupper((integer)c_currens) != ZEPHYRUM;
        }

        si (c_praecedans != '\0')
        {
            praec_minuscula = islower((integer)c_praecedans)
                != ZEPHYRUM;
            praec_digitus = isdigit((integer)c_praecedans) != ZEPHYRUM;
            praec_maiuscula = isupper((integer)c_praecedans)
                != ZEPHYRUM;
        }

        /* Determinare si debemus scindere */
        si (in_verbo && !est_finis && (est_alpha || est_digitus))
        {
            /* Minuscula ad maiusculam: scinde */
            si (praec_minuscula && est_maiuscula)
            {
                debet_scindere = VERUM;
            }
            /* Digitus ad litteram: scinde */
            alioquin si (praec_digitus && est_alpha)
            {
                debet_scindere = VERUM;
            }
            /* Maiuscula ante maiusculam, sed proximus est minuscula: scinde ante currens */
            /* Exemplum: "XMLParser" - quando ad 'P' venimus post 'L', scinde */
            alioquin si (   praec_maiuscula && est_maiuscula
                         && i + I < s.mensura)
            {
                character c_proximus = (character)s.datum[i + I];
                si (islower((integer)c_proximus))
                {
                    debet_scindere = VERUM;
                }
            }
        }

        /* Finis verbi */
        si (   in_verbo
            && (est_finis || (!est_alpha && !est_digitus)
            || debet_scindere))
        {
            /* Verificare capacitatem */
            si (numerus >= capacitas)
            {
                 chorda* verba_nova;
                    i32  j;

                capacitas *= II;
                verba_nova = (chorda*)piscina_allocare(piscina,
                    (memoriae_index)capacitas * magnitudo(chorda));
                si (!verba_nova)
                {
                    fructus.elementa  = NIHIL;
                    fructus.numerus   = ZEPHYRUM;
                    redde fructus;
                }

                per (j = ZEPHYRUM; j < numerus; j++)
                {
                    verba_nova[j] = verba[j];
                }
                verba = verba_nova;
            }

            verba[numerus] = chorda_sectio(s, (i32)initium_verbi, i);
            numerus++;

            si (debet_scindere)
            {
                /* Initium novi verbi est currens character */
                initium_verbi  = (s32)i;
                in_verbo       = VERUM;
            }
            alioquin
            {
                in_verbo       = FALSUM;
                initium_verbi  = -I;
            }
        }

        /* Initium verbi novi */
        si (!in_verbo && !est_finis && (est_alpha || est_digitus))
        {
            initium_verbi  = (s32)i;
            in_verbo       = VERUM;
        }

        si (!est_finis)
        {
            c_praecedans = c_currens;
        }
    }

    fructus.elementa  = verba;
    fructus.numerus   = numerus;
    redde fructus;
}

chorda
chorda_pascalis (
     chorda  s,
    Piscina* piscina)
{
    chorda_fissio_fructus  verba;
                   chorda  fructus;
                       i8* allocatus;
                      i32  positus;
                      i32  i;
                      i32  j;

    si (!piscina || !s.datum || s.mensura == ZEPHYRUM)
    {
        fructus.mensura  = ZEPHYRUM;
        fructus.datum    = NIHIL;
        redde fructus;
    }

    verba = _extrahere_verba(s, piscina);

    si (verba.numerus == ZEPHYRUM)
    {
        fructus.mensura  = ZEPHYRUM;
        fructus.datum    = NIHIL;
        redde fructus;
    }

    /* Allocare maximum possibile (originalis mensura) */
    allocatus = (i8*)piscina_allocare(piscina,
        (memoriae_index)s.mensura);
    si (!allocatus)
    {
        fructus.mensura  = ZEPHYRUM;
        fructus.datum    = NIHIL;
        redde fructus;
    }

    positus = ZEPHYRUM;

    per (i = ZEPHYRUM; i < verba.numerus; i++)
    {
        chorda verbum = verba.elementa[i];

        per (j = ZEPHYRUM; j < verbum.mensura; j++)
        {
            character c = (character)verbum.datum[j];

            si (j == ZEPHYRUM)
            {
                /* Prima littera maiuscula */
                allocatus[positus++] = (i8)toupper((integer)c);
            }
            alioquin
            {
                /* Reliquae minusculae */
                allocatus[positus++] = (i8)tolower((integer)c);
            }
        }
    }

    fructus.mensura  = positus;
    fructus.datum    = allocatus;
    redde fructus;
}

chorda
chorda_camelus (
     chorda  s,
    Piscina* piscina)
{
    chorda_fissio_fructus  verba;
                   chorda  fructus;
                       i8* allocatus;
                      i32  positus;
                      i32  i;
                      i32  j;

    si (!piscina || !s.datum || s.mensura == ZEPHYRUM)
    {
        fructus.mensura  = ZEPHYRUM;
        fructus.datum    = NIHIL;
        redde fructus;
    }

    verba = _extrahere_verba(s, piscina);

    si (verba.numerus == ZEPHYRUM)
    {
        fructus.mensura  = ZEPHYRUM;
        fructus.datum    = NIHIL;
        redde fructus;
    }

    allocatus = (i8*)piscina_allocare(piscina,
        (memoriae_index)s.mensura);
    si (!allocatus)
    {
        fructus.mensura  = ZEPHYRUM;
        fructus.datum    = NIHIL;
        redde fructus;
    }

    positus = ZEPHYRUM;

    per (i = ZEPHYRUM; i < verba.numerus; i++)
    {
        chorda verbum = verba.elementa[i];

        per (j = ZEPHYRUM; j < verbum.mensura; j++)
        {
            character c = (character)verbum.datum[j];

            si (i == ZEPHYRUM)
            {
                /* Primum verbum totum minusculum */
                allocatus[positus++] = (i8)tolower((integer)c);
            }
            alioquin si (j == ZEPHYRUM)
            {
                /* Prima littera verborum subsequentium maiuscula */
                allocatus[positus++] = (i8)toupper((integer)c);
            }
            alioquin
            {
                /* Reliquae minusculae */
                allocatus[positus++] = (i8)tolower((integer)c);
            }
        }
    }

    fructus.mensura  = positus;
    fructus.datum    = allocatus;
    redde fructus;
}

chorda
chorda_serpens (
     chorda  s,
    Piscina* piscina)
{
    chorda_fissio_fructus  verba;
                   chorda  fructus;
                       i8* allocatus;
                      i32  mensura_nova;
                      i32  positus;
                      i32  i;
                      i32  j;

    si (!piscina || !s.datum || s.mensura == ZEPHYRUM)
    {
        fructus.mensura  = ZEPHYRUM;
        fructus.datum    = NIHIL;
        redde fructus;
    }

    verba = _extrahere_verba(s, piscina);

    si (verba.numerus == ZEPHYRUM)
    {
        fructus.mensura  = ZEPHYRUM;
        fructus.datum    = NIHIL;
        redde fructus;
    }

    /* Calculare mensuram: verba + separatores */
    mensura_nova = ZEPHYRUM;
    per (i = ZEPHYRUM; i < verba.numerus; i++)
    {
        mensura_nova += verba.elementa[i].mensura;
        si (i > ZEPHYRUM)
        {
            mensura_nova += I; /* Pro '_' */
        }
    }

    allocatus = (i8*)piscina_allocare(piscina,
        (memoriae_index)mensura_nova);
    si (!allocatus)
    {
        fructus.mensura  = ZEPHYRUM;
        fructus.datum    = NIHIL;
        redde fructus;
    }

    positus = ZEPHYRUM;

    per (i = ZEPHYRUM; i < verba.numerus; i++)
    {
        chorda verbum = verba.elementa[i];

        si (i > ZEPHYRUM)
        {
            allocatus[positus++] = '_';
        }

        per (j = ZEPHYRUM; j < verbum.mensura; j++)
        {
            allocatus[positus++] =
                (i8)tolower((integer)(character)verbum.datum[j]);
        }
    }

    fructus.mensura  = positus;
    fructus.datum    = allocatus;
    redde fructus;
}

chorda
chorda_kebab (
     chorda  s,
    Piscina* piscina)
{
    chorda_fissio_fructus  verba;
                   chorda  fructus;
                       i8* allocatus;
                      i32  mensura_nova;
                      i32  positus;
                      i32  i;
                      i32  j;

    si (!piscina || !s.datum || s.mensura == ZEPHYRUM)
    {
        fructus.mensura  = ZEPHYRUM;
        fructus.datum    = NIHIL;
        redde fructus;
    }

    verba = _extrahere_verba(s, piscina);

    si (verba.numerus == ZEPHYRUM)
    {
        fructus.mensura  = ZEPHYRUM;
        fructus.datum    = NIHIL;
        redde fructus;
    }

    /* Calculare mensuram: verba + separatores */
    mensura_nova = ZEPHYRUM;
    per (i = ZEPHYRUM; i < verba.numerus; i++)
    {
        mensura_nova += verba.elementa[i].mensura;
        si (i > ZEPHYRUM)
        {
            mensura_nova += I; /* Pro '-' */
        }
    }

    allocatus = (i8*)piscina_allocare(piscina,
        (memoriae_index)mensura_nova);
    si (!allocatus)
    {
        fructus.mensura  = ZEPHYRUM;
        fructus.datum    = NIHIL;
        redde fructus;
    }

    positus = ZEPHYRUM;

    per (i = ZEPHYRUM; i < verba.numerus; i++)
    {
        chorda verbum = verba.elementa[i];

        si (i > ZEPHYRUM)
        {
            allocatus[positus++] = '-';
        }

        per (j = ZEPHYRUM; j < verbum.mensura; j++)
        {
            allocatus[positus++] =
                (i8)tolower((integer)(character)verbum.datum[j]);
        }
    }

    fructus.mensura  = positus;
    fructus.datum    = allocatus;
    redde fructus;
}

chorda
chorda_pascalis_serpens (
     chorda  s,
    Piscina* piscina)
{
    chorda_fissio_fructus  verba;
                   chorda  fructus;
                       i8* allocatus;
                      i32  mensura_nova;
                      i32  positus;
                      i32  i;
                      i32  j;

    si (!piscina || !s.datum || s.mensura == ZEPHYRUM)
    {
        fructus.mensura  = ZEPHYRUM;
        fructus.datum    = NIHIL;
        redde fructus;
    }

    verba = _extrahere_verba(s, piscina);

    si (verba.numerus == ZEPHYRUM)
    {
        fructus.mensura  = ZEPHYRUM;
        fructus.datum    = NIHIL;
        redde fructus;
    }

    /* Calculare mensuram: verba + separatores */
    mensura_nova = ZEPHYRUM;
    per (i = ZEPHYRUM; i < verba.numerus; i++)
    {
        mensura_nova += verba.elementa[i].mensura;
        si (i > ZEPHYRUM)
        {
            mensura_nova += I; /* Pro '_' */
        }
    }

    allocatus = (i8*)piscina_allocare(piscina,
        (memoriae_index)mensura_nova);
    si (!allocatus)
    {
        fructus.mensura  = ZEPHYRUM;
        fructus.datum    = NIHIL;
        redde fructus;
    }

    positus = ZEPHYRUM;

    per (i = ZEPHYRUM; i < verba.numerus; i++)
    {
        chorda verbum = verba.elementa[i];

        si (i > ZEPHYRUM)
        {
            allocatus[positus++] = '_';
        }

        per (j = ZEPHYRUM; j < verbum.mensura; j++)
        {
            character c = (character)verbum.datum[j];

            si (j == ZEPHYRUM)
            {
                /* Prima littera maiuscula */
                allocatus[positus++] = (i8)toupper((integer)c);
            }
            alioquin
            {
                /* Reliquae minusculae */
                allocatus[positus++] = (i8)tolower((integer)c);
            }
        }
    }

    fructus.mensura  = positus;
    fructus.datum    = allocatus;
    redde fructus;
}


/* ==================================================
 * Novae Functiones Utilitatis
 * ================================================== */

b32
chorda_ut_f64 (
    chorda  s,
       f64* fructus)
{
    character* cstr_temporalis;
    character* terminus;
          f64  valor;

    si (   !s.datum || !fructus || s.mensura == ZEPHYRUM
        || _chorda_nullum_habet(s))
    {
        redde FALSUM;
    }

    cstr_temporalis =
        (character*)memoriae_allocare((memoriae_index)s.mensura + I);
    si (!cstr_temporalis)
    {
        redde FALSUM;
    }

    memcpy(cstr_temporalis, s.datum, (memoriae_index)s.mensura);
    cstr_temporalis[s.mensura] = '\0';

    valor = strtod(cstr_temporalis, &terminus);

    si (terminus != cstr_temporalis && *terminus == '\0')
    {
        *fructus = valor;
        liberare(cstr_temporalis);
        redde VERUM;
    }

    liberare(cstr_temporalis);
    redde FALSUM;
}

chorda
chorda_ex_s32 (
        s32  numerus,
    Piscina* piscina)
{
         chorda  fructus;
      character  buffer[CXXXII];
            s32  mensura_signed;
            i32  mensura;
             i8* allocatus;

    fructus.mensura  = ZEPHYRUM;
    fructus.datum    = NIHIL;

    si (!piscina)
    {
        redde fructus;
    }

    mensura_signed = snprintf(buffer, magnitudo(buffer), "%d", numerus);
    si (mensura_signed < ZEPHYRUM)
    {
        redde fructus;
    }

    mensura = (i32)mensura_signed;
    allocatus = (i8*)piscina_allocare(piscina, (memoriae_index)mensura);
    si (!allocatus)
    {
        redde fructus;
    }

    memcpy(allocatus, buffer, (memoriae_index)mensura);
    fructus.mensura  = mensura;
    fructus.datum    = allocatus;

    redde fructus;
}

b32
chorda_ut_s64 (
     chorda  s,
        s64* fructus)
{
    constans character* limes;
                   s64  valor    = ZEPHYRUM;
                   i32  initium  = ZEPHYRUM;
                   i32  cifrae;
                   i32  k;
                   b32  negans  = FALSUM;

    si (   !s.datum || !fructus || s.mensura == ZEPHYRUM
        || _chorda_nullum_habet(s))
    {
        redde FALSUM;
    }
    si (s.datum[ZEPHYRUM] == '+' || s.datum[ZEPHYRUM] == '-')
    {
        negans   = (s.datum[ZEPHYRUM] == '-') ? VERUM : FALSUM;
        initium  = I;
    }
    si (initium >= s.mensura)
    {
        redde FALSUM;
    }
    per (k = initium; k < s.mensura; k++)
    {
        si (s.datum[k] < '0' || s.datum[k] > '9')
        {
            redde FALSUM;
        }
    }
    /* zephyra ducentia sine pondere (unum servatur) */
    dum (initium < s.mensura - I && s.datum[initium] == '0')
    {
        initium++;
    }
    cifrae = s.mensura - initium;
    si (cifrae > XIX)
    {
        redde FALSUM;
    }
    /* limes LEXICE confertur: arithmetica ipsa circumvolveret */
    limes = negans ? "9223372036854775808" : "9223372036854775807";
    si (cifrae == XIX)
    {
        per (k = ZEPHYRUM; k < XIX; k++)
        {
            si (s.datum[initium + k] > (i8)limes[k])
            {
                redde FALSUM;
            }
            si (s.datum[initium + k] < (i8)limes[k])
            {
                frange;
            }
        }
    }
    /* negativa NEGATIVE accumulantur: -9223372036854775808 positivum
     * esse non potest */
    per (k = initium; k < s.mensura; k++)
    {
        s64 cifra = (s64)(s.datum[k] - '0');

        valor = negans ? valor * X - cifra : valor * X + cifra;
    }
    *fructus = valor;
    redde VERUM;
}

chorda
chorda_ex_s64 (
            s64  numerus,
        Piscina* piscina)
{
       chorda  fructus;
    character  buffer[XXIV];
    character  inversa[XXIV];
          i32  mensura = ZEPHYRUM;
          i32  k;
          i64  magnitudo_numeri;
          b32  negans;
           i8* allocatus;

    fructus.datum    = NIHIL;
    fructus.mensura  = ZEPHYRUM;

    si (!piscina)
    {
        redde fructus;
    }
    si (numerus < ZEPHYRUM)
    {
        negans            = VERUM;
        /* -(numerus + I) + I: extremum negativum negari non potest */
        magnitudo_numeri  = (i64)(-(numerus + I)) + I;
    }
    alioquin
    {
        negans            = FALSUM;
        magnitudo_numeri  = (i64)numerus;
    }
    fac
    {
        buffer[mensura] = (character)('0'
            + (integer)(magnitudo_numeri % X));
        mensura++;
        magnitudo_numeri = magnitudo_numeri / X;
    }
    dum (magnitudo_numeri != ZEPHYRUM);
    si (negans)
    {
        buffer[mensura] = '-';
        mensura++;
    }
    per (k = ZEPHYRUM; k < mensura; k++)
    {
        inversa[k] = buffer[mensura - I - k];
    }
    allocatus = (i8*)piscina_allocare(piscina, (memoriae_index)mensura);
    si (!allocatus)
    {
        redde fructus;
    }
    memcpy(allocatus, inversa, (memoriae_index)mensura);
    fructus.datum    = allocatus;
    fructus.mensura  = mensura;
    redde fructus;
}

chorda
chorda_ex_f64_exacta (
            f64  numerus,
        Piscina* piscina)
{
       chorda  fructus;
    character  buffer[XLVIII];
          s32  mensura_signed;
          i32  mensura;
           i8* allocatus;

    fructus.datum    = NIHIL;
    fructus.mensura  = ZEPHYRUM;

    si (!piscina)
    {
        redde fructus;
    }
    mensura_signed = snprintf(buffer, magnitudo(buffer), "%.17g",
                              numerus);
    si (   mensura_signed < ZEPHYRUM
        || mensura_signed >= (s32)magnitudo(buffer))
    {
        redde fructus;
    }
    mensura = (i32)mensura_signed;
    allocatus = (i8*)piscina_allocare(piscina, (memoriae_index)mensura);
    si (!allocatus)
    {
        redde fructus;
    }
    memcpy(allocatus, buffer, (memoriae_index)mensura);
    fructus.datum    = allocatus;
    fructus.mensura  = mensura;
    redde fructus;
}

chorda
chorda_ex_f64 (
        f64  numerus,
        i32  praecisio,
    Piscina* piscina)
{
         chorda  fructus;
      character  buffer[CXXXII];
      character  formatalis[XVI];
            s32  mensura_signed;
            i32  mensura;
             i8* allocatus;

    fructus.mensura  = ZEPHYRUM;
    fructus.datum    = NIHIL;

    si (!piscina || praecisio < ZEPHYRUM || praecisio > L)
    {
        redde fructus;
    }

    snprintf(formatalis, magnitudo(formatalis), "%%.%df", praecisio);
    mensura_signed = snprintf(buffer, magnitudo(buffer), formatalis,
        numerus);
    /* snprintf longitudinem VERAM reddit, non scriptam: sine hac
     * custodia memcpy infra trans buffer legebat (1e300 sub '%.6f'
     * CCCVII octetos poscit, buffer CXXXII fert) */
    si (   mensura_signed < ZEPHYRUM
        || mensura_signed >= (s32)magnitudo(buffer))
    {
        redde fructus;
    }

    mensura = (i32)mensura_signed;
    allocatus = (i8*)piscina_allocare(piscina, (memoriae_index)mensura);
    si (!allocatus)
    {
        redde fructus;
    }

    memcpy(allocatus, buffer, (memoriae_index)mensura);
    fructus.mensura  = mensura;
    fructus.datum    = allocatus;

    redde fructus;
}

chorda
chorda_character_ad (
     chorda  s,
        i32  index,
    Piscina* piscina)
{
    chorda  fructus;
        i8* allocatus;

    fructus.mensura  = ZEPHYRUM;
    fructus.datum    = NIHIL;

    si (!piscina || !s.datum || index < ZEPHYRUM || index >= s.mensura)
    {
        redde fructus;
    }

    allocatus = (i8*)piscina_allocare(piscina, I);
    si (!allocatus)
    {
        redde fructus;
    }

    allocatus[ZEPHYRUM]  = s.datum[index];
    fructus.mensura      = I;
    fructus.datum        = allocatus;

    redde fructus;
}

b32
chorda_vacua (
    chorda s)
{
    redde s.datum == NIHIL || s.mensura == ZEPHYRUM;
}

chorda_fissio_fructus
chorda_fissio_chorda (
     chorda  s,
     chorda  delim,
    Piscina* piscina)
{
    chorda_fissio_fructus  fructus;
                   chorda* elementa;
                      i32  capacitas;
                      i32  numerus;
                      i32  initium;
                      i32  i;

    fructus.elementa  = NIHIL;
    fructus.numerus   = ZEPHYRUM;

    si (!piscina || !s.datum || s.mensura == ZEPHYRUM)
    {
        redde fructus;
    }

    /* Si delimitator vacuus, redde totam chordam ut unum elementum */
    si (!delim.datum || delim.mensura == ZEPHYRUM)
    {
        elementa = (chorda*)piscina_allocare(piscina,
            magnitudo(chorda));
        si (!elementa)
        {
            redde fructus;
        }
        elementa[ZEPHYRUM]  = s;
        fructus.elementa    = elementa;
        fructus.numerus     = I;
        redde fructus;
    }

    capacitas = XVI;
    elementa = (chorda*)piscina_allocare(piscina,
        (memoriae_index)capacitas * magnitudo(chorda));
    si (!elementa)
    {
        redde fructus;
    }

    numerus  = ZEPHYRUM;
    initium  = ZEPHYRUM;
    i        = ZEPHYRUM;

    dum (i <= s.mensura - delim.mensura)
    {
        /* Verificare si hic est delimitator */
        si (memcmp(s.datum + i, delim.datum,
            (memoriae_index)delim.mensura) == ZEPHYRUM)
        {
            /* Verificare capacitatem */
            si (numerus >= capacitas)
            {
                 chorda* elementa_nova;
                    i32  j;

                capacitas *= II;
                elementa_nova = (chorda*)piscina_allocare(piscina,
                    (memoriae_index)capacitas * magnitudo(chorda));
                si (!elementa_nova)
                {
                    fructus.elementa  = NIHIL;
                    fructus.numerus   = ZEPHYRUM;
                    redde fructus;
                }

                per (j = ZEPHYRUM; j < numerus; j++)
                {
                    elementa_nova[j] = elementa[j];
                }
                elementa = elementa_nova;
            }

            elementa[numerus] = chorda_sectio(s, initium, i);
            numerus++;
            initium  = i + delim.mensura;
            i        = initium;
        }
        alioquin
        {
            i++;
        }
    }

    /* Addere ultimum segmentum */
    si (numerus >= capacitas)
    {
         chorda* elementa_nova;
            i32  j;

        capacitas *= II;
        elementa_nova = (chorda*)piscina_allocare(piscina,
            (memoriae_index)capacitas * magnitudo(chorda));
        si (!elementa_nova)
        {
            fructus.elementa  = NIHIL;
            fructus.numerus   = ZEPHYRUM;
            redde fructus;
        }

        per (j = ZEPHYRUM; j < numerus; j++)
        {
            elementa_nova[j] = elementa[j];
        }
        elementa = elementa_nova;
    }

    elementa[numerus] = chorda_sectio(s, initium, s.mensura);
    numerus++;

    fructus.elementa  = elementa;
    fructus.numerus   = numerus;
    redde fructus;
}

chorda
chorda_iungere (
     chorda* elementa,
        i32  numerus,
     chorda  separator,
    Piscina* piscina)
{
     ChordaAedificator* aed;
                   i32  i;
                chorda  fructus;

    fructus.datum    = NIHIL;
    fructus.mensura  = ZEPHYRUM;

    si (!piscina)
    {
        redde fructus;
    }

    si (numerus == ZEPHYRUM || elementa == NIHIL)
    {
        redde fructus;
    }

    aed = chorda_aedificator_creare(piscina, CXXVIII);
    si (aed == NIHIL)
    {
        redde fructus;
    }

    per (i = ZEPHYRUM; i < numerus; i++)
    {
        si (   i > ZEPHYRUM && separator.datum != NIHIL
            && separator.mensura > ZEPHYRUM)
        {
            chorda_aedificator_appendere_chorda(aed, separator);
        }
        si (elementa[i].datum != NIHIL)
        {
            chorda_aedificator_appendere_chorda(aed, elementa[i]);
        }
    }

    redde chorda_aedificator_finire(aed);
}


/* ==================================================
 * Formatatio
 * ================================================== */

chorda
chorda_ex_bytes_legibilis (
            i64  bytes,
        Piscina* piscina)
{
                chorda  fructus;
             character  buffer[XXXII];
    constans character* suffixum;
                   f64  valor;
               integer  longitudo;

    fructus.datum    = NIHIL;
    fructus.mensura  = 0;

    si (piscina == NIHIL)
    {
        redde fructus;
    }

    /* Determinare suffixum et valorem (bytes i64 insignatus -
     * cohibitio negativi mortua erat, remota 2026-07-17) */
    si (bytes < M * M)  /* < 1 MB */
    {
        si (bytes < M)  /* < 1 KB */
        {
            valor     = (f64)bytes;
            suffixum  = " B";
        }
        alioquin
        {
            valor     = (f64)bytes / (f64)M;
            suffixum  = " KB";
        }
    }
    alioquin si (bytes < (i64)M * (i64)M * (i64)M)  /* < 1 GB */
    {
        valor     = (f64)bytes / (f64)(M * M);
        suffixum  = " MB";
    }
    alioquin
    {
        valor     = (f64)bytes / (f64)((i64)M * (i64)M * (i64)M);
        suffixum  = " GB";
    }

    /* Formatare */
    si (valor < 10.0)
    {
        longitudo = snprintf(buffer, XXXII, "%.1f%s", valor, suffixum);
    }
    alioquin si (valor < 100.0)
    {
        longitudo = snprintf(buffer, XXXII, "%.1f%s", valor, suffixum);
    }
    alioquin
    {
        longitudo = snprintf(buffer, XXXII, "%.0f%s", valor, suffixum);
    }

    si (longitudo <= 0 || longitudo >= (integer)XXXII)
    {
        redde fructus;
    }

    fructus = chorda_ex_literis(buffer, piscina);

    redde fructus;
}
#undef _chorda_nullum_habet
#undef _extrahere_verba
#undef CHORDA_FRIATUM_OFFSET
#undef CHORDA_FRIATUM_PRIMUS
/* lib/anulus.c: statica per plagulam renominata */
#define _modulus _modulus_anulus
#define _p_ad_chordam _p_ad_chordam_anulus
#define _p_adde _p_adde_anulus
#define _p_aequalis _p_aequalis_anulus
#define _p_divide_exacte _p_divide_exacte_anulus
#define _p_est_nullum _p_est_nullum_anulus
#define _p_ex_chorda _p_ex_chorda_anulus
#define _p_multiplica _p_multiplica_anulus
#define _p_nullum _p_nullum_anulus
#define _p_parvum _p_parvum_anulus
#define _p_subtrahe _p_subtrahe_anulus
#define _p_transcribe _p_transcribe_anulus
#define _p_unum _p_unum_anulus
#define _q_ad_chordam _q_ad_chordam_anulus
#define _q_adde _q_adde_anulus
#define _q_aequalis _q_aequalis_anulus
#define _q_divide_exacte _q_divide_exacte_anulus
#define _q_est_nullum _q_est_nullum_anulus
#define _q_ex_chorda _q_ex_chorda_anulus
#define _q_multiplica _q_multiplica_anulus
#define _q_nullum _q_nullum_anulus
#define _q_parvum _q_parvum_anulus
#define _q_signum _q_signum_anulus
#define _q_subtrahe _q_subtrahe_anulus
#define _q_transcribe _q_transcribe_anulus
#define _q_unum _q_unum_anulus
#define _r_ad_chordam _r_ad_chordam_anulus
#define _r_adde _r_adde_anulus
#define _r_aequalis _r_aequalis_anulus
#define _r_divide_exacte _r_divide_exacte_anulus
#define _r_est_nullum _r_est_nullum_anulus
#define _r_ex_chorda _r_ex_chorda_anulus
#define _r_multiplica _r_multiplica_anulus
#define _r_nullum _r_nullum_anulus
#define _r_parvum _r_parvum_anulus
#define _r_subtrahe _r_subtrahe_anulus
#define _r_transcribe _r_transcribe_anulus
#define _r_unum _r_unum_anulus
#define _z_ad_chordam _z_ad_chordam_anulus
#define _z_adde _z_adde_anulus
#define _z_aequalis _z_aequalis_anulus
#define _z_compara_normam _z_compara_normam_anulus
#define _z_divide_cum_residuo _z_divide_cum_residuo_anulus
#define _z_divide_exacte _z_divide_exacte_anulus
#define _z_divisor_communis _z_divisor_communis_anulus
#define _z_est_nullum _z_est_nullum_anulus
#define _z_ex_chorda _z_ex_chorda_anulus
#define _z_multiplica _z_multiplica_anulus
#define _z_nullum _z_nullum_anulus
#define _z_parvum _z_parvum_anulus
#define _z_signum _z_signum_anulus
#define _z_subtrahe _z_subtrahe_anulus
#define _z_transcribe _z_transcribe_anulus
#define _z_unum _z_unum_anulus
#define FORMA_RESIDUORUM FORMA_RESIDUORUM_anulus
#line 1 "lib/anulus.c"
/* anulus.c - Anuli domus per tabulas functionum: Z (magnus), Q
 * (fractio), Z[t, t^-1] (polynomium), Z/n (congruentia, modulus in
 * contextu). Involucra tenuia: elementa opaca
 * ad typum suum convertuntur et functio bibliothecae vocatur. Vide
 * lib/anulus.worklog.md.
 */







/* ==================================================
 * Z: magnus
 * ================================================== */

#define VALOR_Z(x) (*(constans Magnus*)(x))

interior vacuum
_z_nullum (
    constans Anulus* anulus,
             vacuum* exitus)
{
    (vacuum)anulus;
    *(Magnus*)exitus = magnus_ex_s64(ZEPHYRUM);
}

interior vacuum
_z_unum (
    constans Anulus* anulus,
            Piscina* piscina,
             vacuum* exitus)
{
    (vacuum)anulus;
    (vacuum)piscina;
    *(Magnus*)exitus = magnus_ex_s64(I);
}

interior b32
_z_est_nullum (
    constans Anulus* anulus,
    constans vacuum* a)
{
    (vacuum)anulus;
    redde magnus_signum(VALOR_Z(a)) == ZEPHYRUM;
}

interior b32
_z_parvum (
    constans Anulus* anulus,
    constans vacuum* a)
{
    s64 valor;

    (vacuum)anulus;
    redde magnus_ad_s64(VALOR_Z(a), &valor);
}

interior b32
_z_aequalis (
    constans Anulus* anulus,
    constans vacuum* a,
    constans vacuum* b)
{
    (vacuum)anulus;
    redde magnus_aequalis(VALOR_Z(a), VALOR_Z(b));
}

interior b32
_z_adde (
    constans Anulus* anulus,
    constans vacuum* a,
    constans vacuum* b,
            Piscina* piscina,
             vacuum* exitus)
{
    (vacuum)anulus;
    *(Magnus*)exitus = magnus_adde(VALOR_Z(a), VALOR_Z(b), piscina);
    redde VERUM;
}

interior b32
_z_subtrahe (
    constans Anulus* anulus,
    constans vacuum* a,
    constans vacuum* b,
            Piscina* piscina,
             vacuum* exitus)
{
    (vacuum)anulus;
    *(Magnus*)exitus = magnus_subtrahe(VALOR_Z(a), VALOR_Z(b), piscina);
    redde VERUM;
}

interior b32
_z_multiplica (
    constans Anulus* anulus,
    constans vacuum* a,
    constans vacuum* b,
            Piscina* piscina,
             vacuum* exitus)
{
    (vacuum)anulus;
    *(Magnus*)exitus = magnus_multiplica(VALOR_Z(a), VALOR_Z(b),
        piscina);
    redde VERUM;
}

interior b32
_z_divide_exacte (
    constans Anulus* anulus,
    constans vacuum* a,
    constans vacuum* b,
            Piscina* piscina,
             vacuum* exitus)
{
    Magnus quotiens;
    Magnus residuum;

    (vacuum)anulus;
    si (   !magnus_divide(VALOR_Z(a), VALOR_Z(b), piscina, &quotiens,
        &residuum)
        || magnus_signum(residuum) != ZEPHYRUM)
    {
        redde FALSUM;
    }
    *(Magnus*)exitus = quotiens;
    redde VERUM;
}

interior vacuum
_z_transcribe (
    constans Anulus* anulus,
    constans vacuum* a,
            Piscina* piscina,
             vacuum* exitus)
{
    (vacuum)anulus;
    *(Magnus*)exitus = magnus_transcribe(VALOR_Z(a), piscina);
}

interior chorda
_z_ad_chordam (
    constans Anulus* anulus,
    constans vacuum* a,
            Piscina* piscina)
{
    (vacuum)anulus;
    redde magnus_ad_chordam(VALOR_Z(a), piscina);
}

interior b32
_z_ex_chorda (
    constans Anulus* anulus,
             chorda  textus,
            Piscina* piscina,
             vacuum* exitus)
{
    (vacuum)anulus;
    redde magnus_ex_chorda(textus, piscina, (Magnus*)exitus);
}

interior b32
_z_divisor_communis (
    constans Anulus* anulus,
    constans vacuum* a,
    constans vacuum* b,
            Piscina* piscina,
             vacuum* g,
             vacuum* u,
             vacuum* v)
{
    (vacuum)anulus;
    *(Magnus*)g = magnus_divisor_communis_testatus(VALOR_Z(a),
        VALOR_Z(b),
        piscina, (Magnus*)u, (Magnus*)v);
    redde VERUM;
}

interior b32
_z_divide_cum_residuo (
    constans Anulus* anulus,
    constans vacuum* a,
    constans vacuum* b,
            Piscina* piscina,
             vacuum* q,
             vacuum* r)
{
    (vacuum)anulus;
    redde magnus_divide(VALOR_Z(a), VALOR_Z(b), piscina, (Magnus*)q,
        (Magnus*)r);
}

interior s32
_z_compara_normam (
    constans Anulus* anulus,
    constans vacuum* a,
    constans vacuum* b,
            Piscina* piscina)
{
    (vacuum)anulus;
    redde magnus_compara(magnus_absolutum(VALOR_Z(a), piscina),
        magnus_absolutum(VALOR_Z(b), piscina));
}

interior b32
_z_signum (
    constans Anulus* anulus,
    constans vacuum* a,
            Piscina* piscina,
                s32* exitus)
{
    (vacuum)anulus;
    (vacuum)piscina;
    *exitus = magnus_signum(VALOR_Z(a));
    redde VERUM;
}

constans Anulus ANULUS_INTEGRORUM = {
    "Z", (memoriae_index)magnitudo(Magnus), FALSUM,
    _z_nullum, _z_unum, _z_est_nullum, _z_parvum, _z_aequalis, _z_adde,
        _z_subtrahe,
    _z_multiplica, _z_divide_exacte, _z_transcribe, _z_ad_chordam,
    _z_ex_chorda, _z_divisor_communis, _z_divide_cum_residuo,
    _z_compara_normam, NIHIL, VERUM, _z_signum
};


/* ==================================================
 * Q: fractio
 * ================================================== */

#define VALOR_Q(x) (*(constans Fractio*)(x))

interior vacuum
_q_nullum (
    constans Anulus* anulus,
             vacuum* exitus)
{
    (vacuum)anulus;
    *(Fractio*)exitus = fractio_ex_s64(ZEPHYRUM);
}

interior vacuum
_q_unum (
    constans Anulus* anulus,
            Piscina* piscina,
             vacuum* exitus)
{
    (vacuum)anulus;
    (vacuum)piscina;
    *(Fractio*)exitus = fractio_ex_s64(I);
}

interior b32
_q_est_nullum (
    constans Anulus* anulus,
    constans vacuum* a)
{
    (vacuum)anulus;
    redde fractio_signum(VALOR_Q(a)) == ZEPHYRUM;
}

interior b32
_q_parvum (
    constans Anulus* anulus,
    constans vacuum* a)
{
    s64 valor;

    (vacuum)anulus;
    redde magnus_ad_s64(fractio_numerator(VALOR_Q(a)), &valor)
        && magnus_ad_s64(fractio_denominator(VALOR_Q(a)), &valor);
}

interior b32
_q_aequalis (
    constans Anulus* anulus,
    constans vacuum* a,
    constans vacuum* b)
{
    (vacuum)anulus;
    redde fractio_aequalis(VALOR_Q(a), VALOR_Q(b));
}

interior b32
_q_adde (
    constans Anulus* anulus,
    constans vacuum* a,
    constans vacuum* b,
            Piscina* piscina,
             vacuum* exitus)
{
    (vacuum)anulus;
    *(Fractio*)exitus = fractio_adde(VALOR_Q(a), VALOR_Q(b), piscina);
    redde VERUM;
}

interior b32
_q_subtrahe (
    constans Anulus* anulus,
    constans vacuum* a,
    constans vacuum* b,
            Piscina* piscina,
             vacuum* exitus)
{
    (vacuum)anulus;
    *(Fractio*)exitus = fractio_subtrahe(VALOR_Q(a), VALOR_Q(b),
        piscina);
    redde VERUM;
}

interior b32
_q_multiplica (
    constans Anulus* anulus,
    constans vacuum* a,
    constans vacuum* b,
            Piscina* piscina,
             vacuum* exitus)
{
    (vacuum)anulus;
    *(Fractio*)exitus = fractio_multiplica(VALOR_Q(a), VALOR_Q(b),
        piscina);
    redde VERUM;
}

interior b32
_q_divide_exacte (
    constans Anulus* anulus,
    constans vacuum* a,
    constans vacuum* b,
            Piscina* piscina,
             vacuum* exitus)
{
    (vacuum)anulus;
    redde fractio_divide(VALOR_Q(a), VALOR_Q(b), piscina,
        (Fractio*)exitus);
}

interior vacuum
_q_transcribe (
    constans Anulus* anulus,
    constans vacuum* a,
            Piscina* piscina,
             vacuum* exitus)
{
    (vacuum)anulus;
    *(Fractio*)exitus = fractio_transcribe(VALOR_Q(a), piscina);
}

interior chorda
_q_ad_chordam (
    constans Anulus* anulus,
    constans vacuum* a,
            Piscina* piscina)
{
    (vacuum)anulus;
    redde fractio_ad_chordam(VALOR_Q(a), piscina);
}

interior b32
_q_ex_chorda (
    constans Anulus* anulus,
             chorda  textus,
            Piscina* piscina,
             vacuum* exitus)
{
    (vacuum)anulus;
    redde fractio_ex_chorda(textus, piscina, (Fractio*)exitus);
}

interior b32
_q_signum (
    constans Anulus* anulus,
    constans vacuum* a,
            Piscina* piscina,
                s32* exitus)
{
    (vacuum)anulus;
    (vacuum)piscina;
    *exitus = fractio_signum(VALOR_Q(a));
    redde VERUM;
}

constans Anulus ANULUS_RATIONALIUM = {
    "Q", (memoriae_index)magnitudo(Fractio), VERUM,
    _q_nullum, _q_unum, _q_est_nullum, _q_parvum, _q_aequalis, _q_adde,
        _q_subtrahe,
    _q_multiplica, _q_divide_exacte, _q_transcribe, _q_ad_chordam,
    _q_ex_chorda, NIHIL, NIHIL, NIHIL, NIHIL, VERUM, _q_signum
};


/* ==================================================
 * Z[t, t^-1]: polynomium
 * ================================================== */

#define VALOR_P(x) (*(constans Polynomium*)(x))

interior vacuum
_p_nullum (
    constans Anulus* anulus,
             vacuum* exitus)
{
    (vacuum)anulus;
    *(Polynomium*)exitus = polynomium_nullum();
}

interior vacuum
_p_unum (
    constans Anulus* anulus,
            Piscina* piscina,
             vacuum* exitus)
{
    (vacuum)anulus;
    *(Polynomium*)exitus = polynomium_constans(magnus_ex_s64(I),
        piscina);
}

interior b32
_p_est_nullum (
    constans Anulus* anulus,
    constans vacuum* a)
{
    (vacuum)anulus;
    redde polynomium_est_nullum(VALOR_P(a));
}

interior b32
_p_parvum (
    constans Anulus* anulus,
    constans vacuum* a)
{
    (vacuum)anulus;
    redde polynomium_est_nullum(VALOR_P(a));
}

interior b32
_p_aequalis (
    constans Anulus* anulus,
    constans vacuum* a,
    constans vacuum* b)
{
    (vacuum)anulus;
    redde polynomium_aequalis(VALOR_P(a), VALOR_P(b));
}

interior b32
_p_adde (
    constans Anulus* anulus,
    constans vacuum* a,
    constans vacuum* b,
            Piscina* piscina,
             vacuum* exitus)
{
    (vacuum)anulus;
    *(Polynomium*)exitus = polynomium_adde(VALOR_P(a), VALOR_P(b),
        piscina);
    redde VERUM;
}

interior b32
_p_subtrahe (
    constans Anulus* anulus,
    constans vacuum* a,
    constans vacuum* b,
            Piscina* piscina,
             vacuum* exitus)
{
    (vacuum)anulus;
    *(Polynomium*)exitus = polynomium_subtrahe(VALOR_P(a), VALOR_P(b),
        piscina);
    redde VERUM;
}

interior b32
_p_multiplica (
    constans Anulus* anulus,
    constans vacuum* a,
    constans vacuum* b,
            Piscina* piscina,
             vacuum* exitus)
{
    (vacuum)anulus;
    redde polynomium_multiplica(VALOR_P(a), VALOR_P(b), piscina,
        (Polynomium*)exitus);
}

interior b32
_p_divide_exacte (
    constans Anulus* anulus,
    constans vacuum* a,
    constans vacuum* b,
            Piscina* piscina,
             vacuum* exitus)
{
    (vacuum)anulus;
    redde polynomium_divide_exacte(VALOR_P(a), VALOR_P(b), piscina,
        (Polynomium*)exitus);
}

interior vacuum
_p_transcribe (
    constans Anulus* anulus,
    constans vacuum* a,
            Piscina* piscina,
             vacuum* exitus)
{
    (vacuum)anulus;
    *(Polynomium*)exitus = polynomium_transcribe(VALOR_P(a), piscina);
}

interior chorda
_p_ad_chordam (
    constans Anulus* anulus,
    constans vacuum* a,
            Piscina* piscina)
{
    (vacuum)anulus;
    redde polynomium_ad_chordam(VALOR_P(a), 't', piscina);
}

interior b32
_p_ex_chorda (
    constans Anulus* anulus,
             chorda  textus,
            Piscina* piscina,
             vacuum* exitus)
{
    (vacuum)anulus;
    redde polynomium_ex_chorda(textus, 't', piscina,
        (Polynomium*)exitus);
}

constans Anulus ANULUS_POLYNOMIORUM = {
    "Z[t,t^-1]", (memoriae_index)magnitudo(Polynomium), FALSUM,
    _p_nullum, _p_unum, _p_est_nullum, _p_parvum, _p_aequalis, _p_adde,
        _p_subtrahe,
    _p_multiplica, _p_divide_exacte, _p_transcribe, _p_ad_chordam,
    _p_ex_chorda, NIHIL, NIHIL, NIHIL, NIHIL, VERUM, NIHIL
};


/* ==================================================
 * Z/n: congruentia (modulus in anulus->contextus)
 * ================================================== */

#define VALOR_R(x) (*(constans i32*)(x))

interior i32
_modulus (
    constans Anulus* anulus)
{
    redde *(constans i32*)anulus->contextus;
}

interior vacuum
_r_nullum (
    constans Anulus* anulus,
             vacuum* exitus)
{
    (vacuum)anulus;
    *(i32*)exitus = ZEPHYRUM;
}

interior vacuum
_r_unum (
    constans Anulus* anulus,
            Piscina* piscina,
             vacuum* exitus)
{
    (vacuum)piscina;
    *(i32*)exitus = I % _modulus(anulus);
}

interior b32
_r_est_nullum (
    constans Anulus* anulus,
    constans vacuum* a)
{
    i32 valor = VALOR_R(a);

    (vacuum)anulus;
    redde valor == ZEPHYRUM;
}

interior b32
_r_parvum (
    constans Anulus* anulus,
    constans vacuum* a)
{
    (vacuum)anulus;
    (vacuum)a;
    redde VERUM;
}

interior b32
_r_aequalis (
    constans Anulus* anulus,
    constans vacuum* a,
    constans vacuum* b)
{
    i32 x = VALOR_R(a);
    i32 y = VALOR_R(b);

    (vacuum)anulus;
    redde x == y;
}

interior b32
_r_adde (
    constans Anulus* anulus,
    constans vacuum* a,
    constans vacuum* b,
            Piscina* piscina,
             vacuum* exitus)
{
    (vacuum)piscina;
    *(i32*)exitus = congruentia_adde(VALOR_R(a), VALOR_R(b),
        _modulus(anulus));
    redde VERUM;
}

interior b32
_r_subtrahe (
    constans Anulus* anulus,
    constans vacuum* a,
    constans vacuum* b,
            Piscina* piscina,
             vacuum* exitus)
{
    (vacuum)piscina;
    *(i32*)exitus = congruentia_subtrahe(VALOR_R(a), VALOR_R(b),
        _modulus(anulus));
    redde VERUM;
}

interior b32
_r_multiplica (
    constans Anulus* anulus,
    constans vacuum* a,
    constans vacuum* b,
            Piscina* piscina,
             vacuum* exitus)
{
    (vacuum)piscina;
    *(i32*)exitus = congruentia_multiplica(VALOR_R(a), VALOR_R(b),
        _modulus(anulus));
    redde VERUM;
}

/* a b^-1; FALSUM si b non invertibilis (etiam si a forte divisibilis:
 * Z/n compositus solum per unitates dividit) */
interior b32
_r_divide_exacte (
    constans Anulus* anulus,
    constans vacuum* a,
    constans vacuum* b,
            Piscina* piscina,
             vacuum* exitus)
{
    i32 inversa;

    (vacuum)piscina;
    si (!congruentia_inversa(VALOR_R(b), _modulus(anulus), &inversa))
    {
        redde FALSUM;
    }
    *(i32*)exitus = congruentia_multiplica(VALOR_R(a), inversa,
        _modulus(anulus));
    redde VERUM;
}

interior vacuum
_r_transcribe (
    constans Anulus* anulus,
    constans vacuum* a,
            Piscina* piscina,
             vacuum* exitus)
{
    (vacuum)anulus;
    (vacuum)piscina;
    *(i32*)exitus = VALOR_R(a);
}

interior chorda
_r_ad_chordam (
    constans Anulus* anulus,
    constans vacuum* a,
            Piscina* piscina)
{
    (vacuum)anulus;
    redde magnus_ad_chordam(magnus_ex_s64((s64)VALOR_R(a)), piscina);
}

/* integer decimalis quilibet (etiam negativus), modulo n reductus */
interior b32
_r_ex_chorda (
     constans Anulus* anulus,
              chorda  textus,
             Piscina* piscina,
              vacuum* exitus)
{
    Magnus valor;

    si (!magnus_ex_chorda(textus, piscina, &valor))
    {
        redde FALSUM;
    }
    *(i32*)exitus = congruentia_ex_magno(valor, _modulus(anulus));
    redde VERUM;
}

interior constans Anulus FORMA_RESIDUORUM = {
    "Z/n", (memoriae_index)magnitudo(i32), FALSUM,
    _r_nullum, _r_unum, _r_est_nullum, _r_parvum, _r_aequalis, _r_adde,
    _r_subtrahe, _r_multiplica, _r_divide_exacte, _r_transcribe,
    _r_ad_chordam, _r_ex_chorda, NIHIL, NIHIL, NIHIL, NIHIL, FALSUM,
    NIHIL
};

constans Anulus*
anulus_residuorum (
         i32  n,
     Piscina* piscina)
{
       Anulus* anulus;
          i32* modulus;
    character* titulus;
    character  digiti[XII];
          i32  numerus = ZEPHYRUM;
          i32  k;
          i32  x = n;

    si (n < II)
    {
        redde NIHIL;
    }
    anulus    = (Anulus*)piscina_allocare(piscina, magnitudo(Anulus));
    modulus   = (i32*)piscina_allocare(piscina, magnitudo(i32));
    *anulus   = FORMA_RESIDUORUM;
    *modulus  = n;
    /* titulus "Z/n" */
    dum (x > ZEPHYRUM)
    {
        digiti[numerus++]  = (character)('0' + (s32)(x % X));
        x                  /= X;
    }
    titulus = (character*)piscina_allocare(piscina, (memoriae_index)(
        numerus + IV));
    titulus[ZEPHYRUM]  = 'Z';
    titulus[I]         = '/';
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        titulus[II + k] = digiti[numerus - I - k];
    }
    titulus[II + numerus]  = '\0';
    anulus->titulus        = titulus;
    anulus->corpus         = congruentia_est_primus(n);
    anulus->integrum       = anulus->corpus;
    anulus->contextus      = modulus;
    redde anulus;
}
#undef _modulus
#undef _p_ad_chordam
#undef _p_adde
#undef _p_aequalis
#undef _p_divide_exacte
#undef _p_est_nullum
#undef _p_ex_chorda
#undef _p_multiplica
#undef _p_nullum
#undef _p_parvum
#undef _p_subtrahe
#undef _p_transcribe
#undef _p_unum
#undef _q_ad_chordam
#undef _q_adde
#undef _q_aequalis
#undef _q_divide_exacte
#undef _q_est_nullum
#undef _q_ex_chorda
#undef _q_multiplica
#undef _q_nullum
#undef _q_parvum
#undef _q_signum
#undef _q_subtrahe
#undef _q_transcribe
#undef _q_unum
#undef _r_ad_chordam
#undef _r_adde
#undef _r_aequalis
#undef _r_divide_exacte
#undef _r_est_nullum
#undef _r_ex_chorda
#undef _r_multiplica
#undef _r_nullum
#undef _r_parvum
#undef _r_subtrahe
#undef _r_transcribe
#undef _r_unum
#undef _z_ad_chordam
#undef _z_adde
#undef _z_aequalis
#undef _z_compara_normam
#undef _z_divide_cum_residuo
#undef _z_divide_exacte
#undef _z_divisor_communis
#undef _z_est_nullum
#undef _z_ex_chorda
#undef _z_multiplica
#undef _z_nullum
#undef _z_parvum
#undef _z_signum
#undef _z_subtrahe
#undef _z_transcribe
#undef _z_unum
#undef FORMA_RESIDUORUM
#undef VALOR_P
#undef VALOR_Q
#undef VALOR_R
#undef VALOR_Z
/* lib/contractio.c: statica per plagulam renominata */
#define _addere_saturate _addere_saturate_contractio
#define _alter _alter_contractio
#define _avide_producere _avide_producere_contractio
#define _bita _bita_contractio
#define _candidatum_currere _candidatum_currere_contractio
#define _clavis_minor _clavis_minor_contractio
#define _clavis_paris _clavis_paris_contractio
#define _contrahere _contrahere_contractio
#define _elementa_effectus _elementa_effectus_contractio
#define _elementum _elementum_contractio
#define _exsequi_anulo_intra _exsequi_anulo_intra_contractio
#define _gradum_anulo _gradum_anulo_contractio
#define _gradum_facere _gradum_facere_contractio
#define _gradum_modulo _gradum_modulo_contractio
#define _gradum_parare _gradum_parare_contractio
#define _implendo_producere _implendo_producere_contractio
#define _impletio _impletio_contractio
#define _latas_addere _latas_addere_contractio
#define _latas_comparare _latas_comparare_contractio
#define _latas_multiplicare _latas_multiplicare_contractio
#define _latas_ponere _latas_ponere_contractio
#define _latitudo _latitudo_contractio
#define _melior _melior_contractio
#define _movet _movet_contractio
#define _multiplicare_saturate _multiplicare_saturate_contractio
#define _numeratores_promovere _numeratores_promovere_contractio
#define _operandum_modulo _operandum_modulo_contractio
#define _par_eligere _par_eligere_contractio
#define _passus_ponere _passus_ponere_contractio
#define _productum_latum _productum_latum_contractio
#define _signa_delere _signa_delere_contractio
#define _statum_finire _statum_finire_contractio
#define _statum_incipere _statum_incipere_contractio
#define _tabulam_disponere _tabulam_disponere_contractio
#define _verticem_tollere _verticem_tollere_contractio
#define _vicinum_addere _vicinum_addere_contractio
#define _vicinum_tollere _vicinum_tollere_contractio
#define GradusOrdinis GradusOrdinis_contractio
#define IndexRetis IndexRetis_contractio
#define IntervallumTabulae IntervallumTabulae_contractio
#define MultiplicationesLatae MultiplicationesLatae_contractio
#define StatusOrdinis StatusOrdinis_contractio
#define TensorOrdinis TensorOrdinis_contractio
#define TensorRetis TensorRetis_contractio
#define VicinitasIndicis VicinitasIndicis_contractio
#line 1 "lib/contractio.c"
/* contractio.c - Retia tensorum: structura, ordo avidus, tabula
 *
 * T2 (project-specs/contractio-plan.md): rete, ordo avidus cum clave
 * exacta, dispositio tabulae per vitam (primum aptum), sumptus
 * saturati, officina. Exsecutio (gradus calidus et referentiae) in
 * T3. Vide include/contractio.h et lib/contractio.worklog.md.
 */





/* id tensoris nullus (possessor absens) */
#define CONTRACTIO_NULLUS      ((i32)0xFFFFFFFFUL)

/* signum temporarium in IndexRetis.usus: index iam in hoc tensore */
#define CONTRACTIO_USUS_SIGNUM ((i32)0x80000000UL)


/* ==================================================
 * Structurae privatae
 * ================================================== */

nomen structura {
    i32 dimensio;
    i32 usus;            /* tensores qui indicem tenent: 0, I, II */
} IndexRetis;

/* indices tensoris in rete->membra [initium, initium + numerus) */
nomen structura {
    i32 initium;
    i32 numerus;
} TensorRetis;

structura ContractioRete {
    Piscina* piscina;
        Xar* indices;    /* IndexRetis */
        Xar* tensores;   /* TensorRetis */
        Xar* membra;     /* i32: indices omnium tensorum, continui */
        b32  ordinatum;
};

/* tensor in ordine: initiales indices ordine vocantis, intermedii
 * ordine id ascendente */
nomen structura {
    i32* indices;
    i32  numerus;
    i64  elementa;       /* saturata */
    i64  offset;         /* in tabula (elementa i32); solum intermedii */
} TensorOrdinis;

/* gradus cum consilio ansae: solum indices dimensionis >= 2 (indices
 * dimensionis 1 offset numquam movent et numero non finiuntur) */
nomen structura {
    i32  sinister;
    i32  dexter;
    i32  effectus;
    i32  externi;            /* indices effectus, ordine effectus */
    i32  interni;            /* indices communes, ordine sinistri */
    i32* dimensiones;        /* externi + interni */
    i64* passus_sinistri;    /* passus in sinistro; 0 si ibi absens */
    i64* passus_dextri;      /* passus in dextro; 0 si ibi absens */
} GradusOrdinis;

structura ContractioOrdo {
    constans ContractioRete* rete;
                        i32  initiales;          /* n */
                        i32  numerus_graduum;
              GradusOrdinis* gradus;
              TensorOrdinis* tensores;           /* n + gradus */
                        b32  tabula_saturata;
          ContractioSumptus  sumptus;
                        i32  candidatus;           /* victor (T5b) */
                        i32  numerus_candidatorum;
          ContractioSumptus* candidati;            /* simulati, 1.. */
                        b32* candidati_aestimati;
};

structura ContractioOfficina {
    constans ContractioOrdo* ordo;
                        i32* tabula;             /* NIHIL si vacua */
};

/* intervallum tabulae occupatum [offset, finis) */
nomen structura {
    i64 offset;
    i64 finis;
    i32 tensor;
} IntervallumTabulae;

/* multiplicationes EXACTAE candidati (contractio-plan T5c): XXXII
 * cifrae basis 2^32 (cifra 0 minima), usque ad 2^1024; ultra
 * saturata (cifrae tunc sine sensu). Cifra 32 bitorum: cifra *
 * dimensio + portatio < 2^64 in i64. */
#define CONTRACTIO_CIFRAE_LATAE XXXII

nomen structura {
    i32 cifrae[CONTRACTIO_CIFRAE_LATAE];
    b32 saturata;
} MultiplicationesLatae;


/* ==================================================
 * Arithmetica saturata
 * ================================================== */

interior i64
_multiplicare_saturate (
    i64 a,
    i64 b)
{
    si (a == ZEPHYRUM || b == ZEPHYRUM)
    {
        redde ZEPHYRUM;
    }
    si (a > CONTRACTIO_SATURATUM / b)
    {
        redde CONTRACTIO_SATURATUM;
    }
    redde a * b;
}

interior i64
_addere_saturate (
    i64 a,
    i64 b)
{
    si (a > CONTRACTIO_SATURATUM - b)
    {
        redde CONTRACTIO_SATURATUM;
    }
    redde a + b;
}

interior vacuum
_latas_ponere (
    MultiplicationesLatae* x,
                      i64  valor)
{
    i32 u;

    x->cifrae[0] = (i32)(valor & (i64)0xFFFFFFFFUL);
    x->cifrae[I] = (i32)(valor >> XXXII);
    per (u = II; u < CONTRACTIO_CIFRAE_LATAE; u++)
    {
        x->cifrae[u] = ZEPHYRUM;
    }
    x->saturata = FALSUM;
}

/* x += y; portatio ultra cifram summam -> saturata */
interior vacuum
_latas_addere (
                 MultiplicationesLatae* x,
        constans MultiplicationesLatae* y)
{
    i64 portatio = ZEPHYRUM;
    i32 u;

    si (x->saturata || y->saturata)
    {
        x->saturata = VERUM;
        redde;
    }
    per (u = ZEPHYRUM; u < CONTRACTIO_CIFRAE_LATAE; u++)
    {
        i64 summa = (i64)x->cifrae[u] + (i64)y->cifrae[u] + portatio;

        x->cifrae[u]  = (i32)(summa & (i64)0xFFFFFFFFUL);
        portatio      = summa >> XXXII;
    }
    si (portatio != ZEPHYRUM)
    {
        x->saturata = VERUM;
    }
}

/* x *= d (d < 2^32) */
interior vacuum
_latas_multiplicare (
    MultiplicationesLatae* x,
                      i32  d)
{
    i64 portatio = ZEPHYRUM;
    i32 u;

    si (x->saturata)
    {
        redde;
    }
    per (u = ZEPHYRUM; u < CONTRACTIO_CIFRAE_LATAE; u++)
    {
        i64 productum = (i64)x->cifrae[u] * (i64)d + portatio;

        x->cifrae[u]  = (i32)(productum & (i64)0xFFFFFFFFUL);
        portatio      = productum >> XXXII;
    }
    si (portatio != ZEPHYRUM)
    {
        x->saturata = VERUM;
    }
}

/* -1, 0, 1 ut x <, =, > y; saturata maior non saturata, saturatae
 * aequales */
interior s32
_latas_comparare (
    constans MultiplicationesLatae* x,
    constans MultiplicationesLatae* y)
{
    i32 u;

    si (x->saturata || y->saturata)
    {
        si (x->saturata == y->saturata)
        {
            redde ZEPHYRUM;
        }
        redde x->saturata ? I : -I;
    }
    per (u = CONTRACTIO_CIFRAE_LATAE; u > ZEPHYRUM; u--)
    {
        si (x->cifrae[u - I] != y->cifrae[u - I])
        {
            redde x->cifrae[u - I] < y->cifrae[u - I] ? -I : I;
        }
    }
    redde ZEPHYRUM;
}

/* numerus bitorum x: 0 pro 0, k + 1 pro 2^k <= x < 2^(k+1) */
interior i32
_bita (
    i64 x)
{
    i32 n = ZEPHYRUM;

    dum (x != ZEPHYRUM)
    {
        n++;
        x >>= I;
    }
    redde n;
}


/* ==================================================
 * Rete
 * ================================================== */

ContractioRete*
contractio_rete_creare (
    Piscina* piscina)
{
    ContractioRete* rete;

    si (piscina == NIHIL)
    {
        redde NIHIL;
    }
    rete = (ContractioRete*)piscina_allocare(piscina,
        magnitudo(ContractioRete));
    rete->piscina    = piscina;
    rete->indices    = xar_creare(piscina, (i32)magnitudo(IndexRetis));
    rete->tensores   = xar_creare(piscina, (i32)magnitudo(TensorRetis));
    rete->membra     = xar_creare(piscina, (i32)magnitudo(i32));
    rete->ordinatum  = FALSUM;
    redde rete;
}

b32
contractio_index_addere (
    ContractioRete* rete,
               i32  dimensio,
               i32* id)
{
    IndexRetis* index;

    si (   rete     == NIHIL || id == NIHIL || rete->ordinatum
        || dimensio == ZEPHYRUM)
    {
        redde FALSUM;
    }
    index = (IndexRetis*)xar_addere(rete->indices);
    si (index == NIHIL)
    {
        redde FALSUM;
    }
    index->dimensio  = dimensio;
    index->usus      = ZEPHYRUM;
    *id              = xar_numerus(rete->indices) - I;
    redde VERUM;
}

/* signa temporaria indicum [0, numerus) delere */
interior vacuum
_signa_delere (
    ContractioRete* rete,
     constans i32*  indices,
              i32   numerus)
{
    i32 j;

    per (j = ZEPHYRUM; j < numerus; j++)
    {
        IndexRetis* index = (IndexRetis*)xar_obtinere(rete->indices,
            indices[j]);

        index->usus &= ~CONTRACTIO_USUS_SIGNUM;
    }
}

b32
contractio_tensor_addere (
        ContractioRete* rete,
         constans i32*  indices,
                  i32   numerus,
                  i32*  id)
{
     TensorRetis* tensor;
             i32  numerus_indicum;
             i32  initium;
             i32  j;

    si (   rete == NIHIL || id == NIHIL || rete->ordinatum
        || (numerus > ZEPHYRUM && indices == NIHIL))
    {
        redde FALSUM;
    }
    numerus_indicum = xar_numerus(rete->indices);

    /* validatio in O(numerus): signum in usus pro indice iam viso */
    per (j = ZEPHYRUM; j < numerus; j++)
    {
        IndexRetis* index;

        si (indices[j] >= numerus_indicum)
        {
            _signa_delere(rete, indices, j);
            redde FALSUM;
        }
        index = (IndexRetis*)xar_obtinere(rete->indices, indices[j]);
        si (   (index->usus & CONTRACTIO_USUS_SIGNUM) != ZEPHYRUM
            || index->usus                            >= II)
        {
            _signa_delere(rete, indices, j);
            redde FALSUM;
        }
        index->usus |= CONTRACTIO_USUS_SIGNUM;
    }
    _signa_delere(rete, indices, numerus);

    initium = xar_numerus(rete->membra);
    si (   numerus > ZEPHYRUM
        && xar_addere_multos(rete->membra, indices, numerus) != numerus)
    {
        xar_truncare(rete->membra, initium);
        redde FALSUM;
    }
    tensor = (TensorRetis*)xar_addere(rete->tensores);
    si (tensor == NIHIL)
    {
        xar_truncare(rete->membra, initium);
        redde FALSUM;
    }
    tensor->initium = initium;
    tensor->numerus = numerus;
    per (j = ZEPHYRUM; j < numerus; j++)
    {
        IndexRetis* index = (IndexRetis*)xar_obtinere(rete->indices,
            indices[j]);

        index->usus++;
    }
    *id = xar_numerus(rete->tensores) - I;
    redde VERUM;
}

b32
contractio_rete_clausum (
    constans ContractioRete* rete)
{
    i32 numerus;
    i32 j;

    si (rete == NIHIL)
    {
        redde FALSUM;
    }
    numerus = xar_numerus(rete->indices);
    per (j = ZEPHYRUM; j < numerus; j++)
    {
        constans IndexRetis* index = (constans IndexRetis*)xar_obtinere(
            rete->indices, j);

        si (index->usus != II)
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}


/* ==================================================
 * Ordo avidus
 * ================================================== */

ContractioOptiones
contractio_optiones_ordinariae (vacuum)
{
    ContractioOptiones o;

    o.methodus       = CONTRACTIO_AVIDUS;
    o.conatus        = XVI;
    o.semen          = CONTRACTIO_SEMEN_ORDINARIUM;
    o.octeti_maximi  = CONTRACTIO_SATURATUM;
    o.candidatus     = CONTRACTIO_CANDIDATUS_OMNES;
    o.limen          = CONTRACTIO_LIMEN_ORDINARIUM;
    redde o;
}

/* possessor alter indicis respectu tensoris */
interior i32
_alter (
    constans i32* possessores,
             i32  index,
             i32  tensor)
{
    si (possessores[II * index] == tensor)
    {
        redde possessores[II * index + I];
    }
    redde possessores[II * index];
}

/* elementa effectus si a et b contrahuntur: productum dimensionum
 * indicum non communium (saturatum) */
interior i64
_elementa_effectus (
    constans TensorOrdinis* tensores,
              constans i32* possessores,
              constans i32* dimensiones,
                       i32  a,
                       i32  b)
{
    i64 elementa = I;
    i32 j;

    per (j = ZEPHYRUM; j < tensores[a].numerus; j++)
    {
        i32 index = tensores[a].indices[j];

        si (_alter(possessores, index, a) != b)
        {
            elementa = _multiplicare_saturate(elementa,
                dimensiones[index]);
        }
    }
    per (j = ZEPHYRUM; j < tensores[b].numerus; j++)
    {
        i32 index = tensores[b].indices[j];

        si (_alter(possessores, index, b) != a)
        {
            elementa = _multiplicare_saturate(elementa,
                dimensiones[index]);
        }
    }
    redde elementa;
}

/* clavis (elementa, a, b) lexicographice minor quam optima? */
interior b32
_clavis_minor (
    i64 elementa,
    i32 a,
    i32 b,
    i64 optima_elementa,
    i32 optimus_a,
    i32 optimus_b)
{
    si (elementa != optima_elementa)
    {
        redde elementa < optima_elementa;
    }
    si (a != optimus_a)
    {
        redde a < optimus_a;
    }
    redde b < optimus_b;
}

/* clavis paris: AVIDUS (T2) = elementa effectus (i64 saturata);
 * REDUCTIO = E_r - E_a - E_b (quisque E ad 2^62 limitatus, s64),
 * translata (+ 2^63) ut ordo i64 sine signo ordinem s64 servet */
interior i64
_clavis_paris (
    constans TensorOrdinis* tensores,
              constans i32* possessores,
              constans i32* dimensiones,
                       i32  genus,
                       i32  a,
                       i32  b)
{
    i64 effectus = _elementa_effectus(tensores, possessores,
        dimensiones,
        a, b);
    i64 limes = (i64)I << LXII;
    s64 clavis;

    si (genus != CONTRACTIO_CANDIDATUS_REDUCTIO)
    {
        redde effectus;
    }
    clavis = (s64)(effectus < limes ? effectus : limes)
        - (s64)(tensores[a].elementa
        < limes ? tensores[a].elementa : limes)
        - (s64)(tensores[b].elementa
        < limes ? tensores[b].elementa : limes);
    redde (i64)clavis ^ ((i64)I << LXIII);
}

/* par eligere: primum inter paria indicem communem habentia; si
 * nullum, inter omnia paria (vivi ascendentes, ergo a < b) */
interior vacuum
_par_eligere (
    constans TensorOrdinis* tensores,
              constans i32* possessores,
              constans i32* dimensiones,
              constans i32* vivi,
                       i32  numerus_vivorum,
                       i32  genus,
                       i32* sinister,
                       i32* dexter)
{
    b32 inventum  = FALSUM;
    i64 optima    = ZEPHYRUM;
    i32 oa        = ZEPHYRUM;
    i32 ob        = ZEPHYRUM;
    i32 x;
    i32 y;
    i32 j;

    per (x = ZEPHYRUM; x < numerus_vivorum; x++)
    {
        i32 a = vivi[x];

        per (j = ZEPHYRUM; j < tensores[a].numerus; j++)
        {
            i32 b = _alter(possessores, tensores[a].indices[j], a);
            i64 elementa;

            si (b == CONTRACTIO_NULLUS || b <= a)
            {
                perge;
            }
            elementa = _clavis_paris(tensores, possessores, dimensiones,
                genus, a, b);
            si (   !inventum
                || _clavis_minor(elementa, a, b, optima, oa, ob))
            {
                inventum  = VERUM;
                optima    = elementa;
                oa        = a;
                ob        = b;
            }
        }
    }
    si (!inventum)
    {
        /* componentes disiunctae: productum externum. Si omnes vivi
         * scalares sunt (in rete clauso semper), omnis clavis 1 est:
         * par = duo id minimi, sine scansione O(L^2) per gradum. */
        b32 sine_indicibus = VERUM;

        per (x = ZEPHYRUM; x < numerus_vivorum; x++)
        {
            si (tensores[vivi[x]].numerus != ZEPHYRUM)
            {
                sine_indicibus = FALSUM;
                frange;
            }
        }
        si (sine_indicibus)
        {
            *sinister  = vivi[ZEPHYRUM];
            *dexter    = vivi[I];
            redde;
        }
        per (x = ZEPHYRUM; x < numerus_vivorum; x++)
        {
            per (y = x + I; y < numerus_vivorum; y++)
            {
                i64 elementa = _clavis_paris(tensores, possessores,
                    dimensiones, genus, vivi[x], vivi[y]);

                si (   !inventum
                    || _clavis_minor(elementa, vivi[x], vivi[y],
                    optima, oa, ob))
                {
                    inventum  = VERUM;
                    optima    = elementa;
                    oa        = vivi[x];
                    ob        = vivi[y];
                }
            }
        }
    }
    *sinister  = oa;
    *dexter    = ob;
}

/* a et b in c contrahere: indices c (ordine id), possessores
 * renovati, elementa; redde multiplicationes gradus (productum
 * dimensionum unionis, saturatum) */
interior i64
_contrahere (
    TensorOrdinis* tensores,
              i32* possessores,
     constans i32* dimensiones,
              i32  a,
              i32  b,
              i32  c,
          Piscina* piscina)
{
     TensorOrdinis* t        = &tensores[c];
               i32  numerus  = ZEPHYRUM;
               i64  multiplicationes;
               i32  j;
               i32  k;

    per (j = ZEPHYRUM; j < tensores[a].numerus; j++)
    {
        si (_alter(possessores, tensores[a].indices[j], a) != b)
        {
            numerus++;
        }
    }
    per (j = ZEPHYRUM; j < tensores[b].numerus; j++)
    {
        si (_alter(possessores, tensores[b].indices[j], b) != a)
        {
            numerus++;
        }
    }
    t->numerus   = numerus;
    t->indices   = NIHIL;
    t->elementa  = I;
    t->offset    = CONTRACTIO_SATURATUM;
    si (numerus > ZEPHYRUM)
    {
        t->indices = (i32*)piscina_allocare(piscina,
            (memoriae_index)numerus * magnitudo(i32));
    }

    /* indices servati; communes semel in multiplicationes */
    numerus           = ZEPHYRUM;
    multiplicationes  = I;
    per (j = ZEPHYRUM; j < tensores[a].numerus; j++)
    {
        i32 index = tensores[a].indices[j];

        si (_alter(possessores, index, a) != b)
        {
            t->indices[numerus++] = index;
        }
        alioquin
        {
            multiplicationes = _multiplicare_saturate(multiplicationes,
                dimensiones[index]);
        }
    }
    per (j = ZEPHYRUM; j < tensores[b].numerus; j++)
    {
        i32 index = tensores[b].indices[j];

        si (_alter(possessores, index, b) != a)
        {
            t->indices[numerus++] = index;
        }
    }

    /* ordo id ascendens (insertio: tensores parvi) */
    per (j = I; j < numerus; j++)
    {
        i32 index = t->indices[j];

        k = j;
        dum (k > ZEPHYRUM && t->indices[k - I] > index)
        {
            t->indices[k] = t->indices[k - I];
            k--;
        }
        t->indices[k] = index;
    }

    /* possessores: a aut b -> c */
    per (j = ZEPHYRUM; j < numerus; j++)
    {
        i32 index = t->indices[j];

        si (   possessores[II * index] == a
            || possessores[II * index] == b)
        {
            possessores[II * index] = c;
        }
        alioquin
        {
            possessores[II * index + I] = c;
        }
        t->elementa = _multiplicare_saturate(t->elementa,
            dimensiones[index]);
    }
    redde _multiplicare_saturate(multiplicationes, t->elementa);
}

/* index dimensionis 1 offset numquam movet: e consilio ansae omittitur */
interior b32
_movet (
    i32 dimensio)
{
    redde dimensio > I;
}

/* passus indicum tensoris (index ultimus celerrimus) in tabulam per
 * indicem scribere (valor > 0), aut delere (ZEPHYRUM) */
interior vacuum
_passus_ponere (
    constans TensorOrdinis* t,
              constans i32* dimensiones,
                       i64* passus,
                       b32  ponere)
{
    i64 p = I;
    i32 j = t->numerus;

    dum (j > ZEPHYRUM)
    {
        j--;
        passus[t->indices[j]] = ponere ? p : ZEPHYRUM;
        p = _multiplicare_saturate(p, dimensiones[t->indices[j]]);
    }
}

/* consilium ansae gradus: externi = indices effectus dimensionis >= 2
 * (ordine effectus: offset effectus tunc simpliciter crescit),
 * interni = indices communes dimensionis >= 2 (ordine sinistri),
 * passus in utroque operando. Tabulae passus_a/passus_b nullae ante
 * et post. */
interior vacuum
_gradum_parare (
     constans TensorOrdinis* tensores,
               constans i32* dimensiones,
                        i64* passus_a,
                        i64* passus_b,
              GradusOrdinis* g,
                    Piscina* piscina)
{
    constans TensorOrdinis* a = &tensores[g->sinister];
    constans TensorOrdinis* b = &tensores[g->dexter];
    constans TensorOrdinis* c = &tensores[g->effectus];
                       i32  numerus;
                       i32  j;
                       i32  k = ZEPHYRUM;

    _passus_ponere(a, dimensiones, passus_a, VERUM);
    _passus_ponere(b, dimensiones, passus_b, VERUM);
    g->externi = ZEPHYRUM;
    g->interni = ZEPHYRUM;
    per (j = ZEPHYRUM; j < c->numerus; j++)
    {
        si (_movet(dimensiones[c->indices[j]]))
        {
            g->externi++;
        }
    }
    per (j = ZEPHYRUM; j < a->numerus; j++)
    {
        i32 index = a->indices[j];

        si (passus_b[index] != ZEPHYRUM && _movet(dimensiones[index]))
        {
            g->interni++;
        }
    }
    numerus             = g->externi + g->interni;
    g->dimensiones      = NIHIL;
    g->passus_sinistri  = NIHIL;
    g->passus_dextri    = NIHIL;
    si (numerus > ZEPHYRUM)
    {
        g->dimensiones = (i32*)piscina_allocare(piscina,
            (memoriae_index)numerus * magnitudo(i32));
        g->passus_sinistri = (i64*)piscina_allocare(piscina,
            (memoriae_index)numerus * magnitudo(i64));
        g->passus_dextri = (i64*)piscina_allocare(piscina,
            (memoriae_index)numerus * magnitudo(i64));
    }
    per (j = ZEPHYRUM; j < c->numerus; j++)
    {
        i32 index = c->indices[j];

        si (_movet(dimensiones[index]))
        {
            g->dimensiones[k]      = dimensiones[index];
            g->passus_sinistri[k]  = passus_a[index];
            g->passus_dextri[k]    = passus_b[index];
            k++;
        }
    }
    per (j = ZEPHYRUM; j < a->numerus; j++)
    {
        i32 index = a->indices[j];

        si (passus_b[index] != ZEPHYRUM && _movet(dimensiones[index]))
        {
            g->dimensiones[k]      = dimensiones[index];
            g->passus_sinistri[k]  = passus_a[index];
            g->passus_dextri[k]    = passus_b[index];
            k++;
        }
    }
    _passus_ponere(a, dimensiones, passus_a, FALSUM);
    _passus_ponere(b, dimensiones, passus_b, FALSUM);
}

/* tabula: intermedii ordine graduum; effectus gradus primo apto
 * ponitur dum operandi eius adhuc vivunt, deinde operandi liberantur */
interior vacuum
_tabulam_disponere (
    ContractioOrdo* ordo,
          Piscina* piscina)
{
    IntervallumTabulae* occupata;
                   i32  numerus  = ZEPHYRUM;
                   i64  summum   = ZEPHYRUM;
                   i32  s;
                   i32  j;

    ordo->tabula_saturata = FALSUM;
    si (ordo->numerus_graduum == ZEPHYRUM)
    {
        ordo->sumptus.octeti_officinae = ZEPHYRUM;
        redde;
    }
    occupata = (IntervallumTabulae*)piscina_allocare(piscina,
        (memoriae_index)ordo->numerus_graduum * magnitudo(IntervallumTabulae));

    per (s = ZEPHYRUM; s < ordo->numerus_graduum; s++)
    {
         constans GradusOrdinis* g = &ordo->gradus[s];
                  TensorOrdinis* t = &ordo->tensores[g->effectus];
                            i64  candidatum = ZEPHYRUM;
                            i64  finis;
                            i32  locus = numerus;

        si (t->elementa == CONTRACTIO_SATURATUM)
        {
            ordo->tabula_saturata = VERUM;
            frange;
        }
        per (j = ZEPHYRUM; j < numerus; j++)
        {
            si (   occupata[j].offset              >= candidatum
                && occupata[j].offset - candidatum >= t->elementa)
            {
                locus = j;
                frange;
            }
            candidatum = occupata[j].finis;
        }
        /* finis tabulae <= summa intermediorum <= multiplicationes:
         * hic saturatio solum si multiplicationes iam saturatae
         * (officina tunc refutatur) - ramus custos, non probatus */
        finis = _addere_saturate(candidatum, t->elementa);
        si (finis == CONTRACTIO_SATURATUM)
        {
            ordo->tabula_saturata = VERUM;
            frange;
        }
        per (j = numerus; j > locus; j--)
        {
            occupata[j] = occupata[j - I];
        }
        occupata[locus].offset  = candidatum;
        occupata[locus].finis   = finis;
        occupata[locus].tensor  = g->effectus;
        numerus++;
        t->offset = candidatum;
        si (finis > summum)
        {
            summum = finis;
        }

        /* operandi liberantur (initiales numquam in tabula) */
        j = ZEPHYRUM;
        dum (j < numerus)
        {
            si (   occupata[j].tensor == g->sinister
                || occupata[j].tensor == g->dexter)
            {
                i32 k;

                per (k = j; k + I < numerus; k++)
                {
                    occupata[k] = occupata[k + I];
                }
                numerus--;
            }
            alioquin
            {
                j++;
            }
        }
    }
    si (ordo->tabula_saturata)
    {
        per (s = ZEPHYRUM; s < ordo->numerus_graduum; s++)
        {
            ordo->tensores[ordo->gradus[s].effectus].offset =
                CONTRACTIO_SATURATUM;
        }
        ordo->sumptus.octeti_officinae = CONTRACTIO_SATURATUM;
        redde;
    }
    ordo->sumptus.octeti_officinae = _multiplicare_saturate(summum,
        (i64)magnitudo(i32));
}

/* latitudo = max ceil(log2 elementa) super intermedios, EXACTE:
 * elementa saturata per magnum recomputantur */
interior i32
_latitudo (
    constans ContractioOrdo* ordo,
              constans i32* dimensiones,
                   Piscina* piscina)
{
    PiscinaNotatio nota      = piscina_notare(piscina);
               i32 latitudo  = ZEPHYRUM;
               i32 s;
               i32 j;

    per (s = ZEPHYRUM; s < ordo->numerus_graduum; s++)
    {
        constans TensorOrdinis* t =
            &ordo->tensores[ordo->gradus[s].effectus];
        i32 bita;

        si (t->elementa != CONTRACTIO_SATURATUM)
        {
            bita = _bita(t->elementa - I);
        }
        alioquin
        {
            Magnus productum = magnus_ex_s64((s64)I);

            per (j = ZEPHYRUM; j < t->numerus; j++)
            {
                productum = magnus_multiplica(productum,
                    magnus_ex_s64((s64)dimensiones[t->indices[j]]),
                    piscina);
            }
            bita = magnus_bitorum(magnus_subtrahe(productum,
                magnus_ex_s64((s64)I), piscina));
        }
        si (bita > latitudo)
        {
            latitudo = bita;
        }
    }
    piscina_reficere(piscina, nota);
    redde latitudo;
}


/* ==================================================
 * Constructio ordinis (communis omnibus methodis)
 * ================================================== */

/* status constructionis: ordo crescens, possessores indicum, vivi */
nomen structura {
    ContractioOrdo* ordo;
              i32* possessores;
              i32* dimensiones;
              i32* vivi;
              i32  numerus_vivorum;
              i32  gradus_facti;
              i64* passus_a;            /* NIHIL: sine consiliis ansae */
              i64* passus_b;
              i64  limes;               /* abicere si multiplicationes > */
    /* T5c: summa exacta candidati; limes_latae = incumbentis exacta
     * (NIHIL: nullus). Adhibetur solum ubi summa et limes saturantur
     * (limes == SATURATUM): infra, i64 exacta est et sufficit. */
             MultiplicationesLatae  latae;
    constans MultiplicationesLatae* limes_latae;
} StatusOrdinis;

/* ordo novus cum tensoribus initialibus; consilia: passus pro consiliis
 * ansae (materializatio), aliter simulatio sola */
interior vacuum
_statum_incipere (
           constans ContractioRete* rete,
                               b32  consilia,
                               i64  limes,
    constans MultiplicationesLatae* limes_latae,
                          Piscina* piscina,
                    StatusOrdinis* st)
{
    ContractioOrdo* ordo;
               i32  n = xar_numerus(rete->tensores);
               i32  m = xar_numerus(rete->indices);
               i32  j;
               i32  k;

    ordo = (ContractioOrdo*)piscina_allocare(piscina,
        magnitudo(ContractioOrdo));
    ordo->rete                      = rete;
    ordo->initiales                 = n;
    ordo->numerus_graduum           = n > ZEPHYRUM ? n - I : ZEPHYRUM;
    ordo->gradus                    = NIHIL;
    ordo->tensores                  = NIHIL;
    ordo->tabula_saturata           = FALSUM;
    ordo->sumptus.apex              = ZEPHYRUM;
    ordo->sumptus.octeti_officinae  = ZEPHYRUM;
    ordo->sumptus.multiplicationes  = ZEPHYRUM;
    ordo->sumptus.latitudo          = ZEPHYRUM;
    ordo->candidatus                = CONTRACTIO_CANDIDATUS_AVIDUS;
    ordo->numerus_candidatorum      = ZEPHYRUM;
    ordo->candidati                 = NIHIL;
    ordo->candidati_aestimati       = NIHIL;
    st->ordo                        = ordo;
    st->possessores                 = NIHIL;
    st->dimensiones                 = NIHIL;
    st->vivi                        = NIHIL;
    st->numerus_vivorum             = n;
    st->gradus_facti                = ZEPHYRUM;
    st->passus_a                    = NIHIL;
    st->passus_b                    = NIHIL;
    st->limes                       = limes;
    st->limes_latae                 = limes_latae;
    _latas_ponere(&st->latae, ZEPHYRUM);
    si (n == ZEPHYRUM)
    {
        redde;
    }
    ordo->tensores = (TensorOrdinis*)piscina_allocare(piscina,
        (memoriae_index)(n + ordo->numerus_graduum)
        * magnitudo(TensorOrdinis));
    si (ordo->numerus_graduum > ZEPHYRUM)
    {
        ordo->gradus = (GradusOrdinis*)piscina_allocare(piscina,
            (memoriae_index)ordo->numerus_graduum
            * magnitudo(GradusOrdinis));
    }
    si (m > ZEPHYRUM)
    {
        st->dimensiones = (i32*)piscina_allocare(piscina,
            (memoriae_index)m * magnitudo(i32));
        st->possessores = (i32*)piscina_allocare(piscina,
            (memoriae_index)m * II * magnitudo(i32));
    }
    per (j = ZEPHYRUM; j < m; j++)
    {
        constans IndexRetis* index = (constans IndexRetis*)xar_obtinere(
            rete->indices, j);

        st->dimensiones[j]           = index->dimensio;
        st->possessores[II * j]      = CONTRACTIO_NULLUS;
        st->possessores[II * j + I]  = CONTRACTIO_NULLUS;
    }
    per (k = ZEPHYRUM; k < n; k++)
    {
        constans TensorRetis* tr = (constans TensorRetis*)xar_obtinere(
            rete->tensores, k);
        TensorOrdinis* t = &ordo->tensores[k];

        t->numerus   = tr->numerus;
        t->indices   = NIHIL;
        t->elementa  = I;
        t->offset    = CONTRACTIO_SATURATUM;
        si (tr->numerus > ZEPHYRUM)
        {
            t->indices = (i32*)piscina_allocare(piscina,
                (memoriae_index)tr->numerus * magnitudo(i32));
            (vacuum)xar_copiare_ad_tabulam(rete->membra, t->indices,
                tr->initium, tr->numerus);
        }
        per (j = ZEPHYRUM; j < t->numerus; j++)
        {
            i32 index = t->indices[j];

            si (st->possessores[II * index] == CONTRACTIO_NULLUS)
            {
                st->possessores[II * index] = k;
            }
            alioquin
            {
                st->possessores[II * index + I] = k;
            }
            t->elementa = _multiplicare_saturate(t->elementa,
                st->dimensiones[index]);
        }
    }
    si (consilia && m > ZEPHYRUM)
    {
        st->passus_a = (i64*)piscina_allocare(piscina,
            (memoriae_index)m * magnitudo(i64));
        st->passus_b = (i64*)piscina_allocare(piscina,
            (memoriae_index)m * magnitudo(i64));
        per (j = ZEPHYRUM; j < m; j++)
        {
            st->passus_a[j] = ZEPHYRUM;
            st->passus_b[j] = ZEPHYRUM;
        }
    }
    st->vivi = (i32*)piscina_allocare(piscina,
        (memoriae_index)n * magnitudo(i32));
    per (k = ZEPHYRUM; k < n; k++)
    {
        st->vivi[k] = k;
    }
}

/* multiplicationes gradus EXACTAE (via tarda, solum si i64
 * saturatur): productum dimensionum unionis = indices effectus c et
 * indices a communes (in a, non in c) */
interior vacuum
_productum_latum (
    constans TensorOrdinis* tensores,
              constans i32* dimensiones,
                       i32  a,
                       i32  c,
     MultiplicationesLatae* productum)
{
    i32 j;
    i32 q;

    _latas_ponere(productum, (i64)I);
    per (j = ZEPHYRUM; j < tensores[a].numerus; j++)
    {
        i32 index     = tensores[a].indices[j];
        b32 servatus  = FALSUM;

        per (q = ZEPHYRUM; q < tensores[c].numerus; q++)
        {
            si (tensores[c].indices[q] == index)
            {
                servatus = VERUM;
                frange;
            }
        }
        si (!servatus)
        {
            _latas_multiplicare(productum, dimensiones[index]);
        }
    }
    per (q = ZEPHYRUM; q < tensores[c].numerus; q++)
    {
        _latas_multiplicare(productum,
            dimensiones[tensores[c].indices[q]]);
    }
}

/* gradus unus: a < b vivi in c = n + s contrahuntur. FALSUM si
 * multiplicationes summae limitem superant (candidatus abicitur):
 * infra 2^64 per i64 (exactam); summa et limite saturatis per summas
 * exactas (T5c). */
interior b32
_gradum_facere (
    StatusOrdinis* st,
              i32  a,
              i32  b,
          Piscina* piscina)
{
    ContractioOrdo* ordo  = st->ordo;
               i32  s     = st->gradus_facti;
               i32  c     = ordo->initiales + s;
               i64  multiplicationes;
               i32  j;
               i32  k;

    multiplicationes = _contrahere(ordo->tensores, st->possessores,
        st->dimensiones, a, b, c, piscina);
    ordo->gradus[s].sinister  = a;
    ordo->gradus[s].dexter    = b;
    ordo->gradus[s].effectus  = c;
    si (st->passus_a != NIHIL)
    {
        _gradum_parare(ordo->tensores, st->dimensiones, st->passus_a,
            st->passus_b, &ordo->gradus[s], piscina);
    }
    alioquin
    {
        ordo->gradus[s].externi          = ZEPHYRUM;
        ordo->gradus[s].interni          = ZEPHYRUM;
        ordo->gradus[s].dimensiones      = NIHIL;
        ordo->gradus[s].passus_sinistri  = NIHIL;
        ordo->gradus[s].passus_dextri    = NIHIL;
    }
    ordo->sumptus.multiplicationes = _addere_saturate(
        ordo->sumptus.multiplicationes, multiplicationes);
    {
        MultiplicationesLatae gradus_latus;

        si (multiplicationes != CONTRACTIO_SATURATUM)
        {
            _latas_ponere(&gradus_latus, multiplicationes);
        }
        alioquin
        {
            _productum_latum(ordo->tensores, st->dimensiones, a, c,
                &gradus_latus);
        }
        _latas_addere(&st->latae, &gradus_latus);
    }
    si (ordo->tensores[c].elementa > ordo->sumptus.apex)
    {
        ordo->sumptus.apex = ordo->tensores[c].elementa;
    }
    k = ZEPHYRUM;
    per (j = ZEPHYRUM; j < st->numerus_vivorum; j++)
    {
        si (st->vivi[j] != a && st->vivi[j] != b)
        {
            st->vivi[k++] = st->vivi[j];
        }
    }
    st->vivi[k++]        = c;
    st->numerus_vivorum  = k;
    st->gradus_facti++;
    si (   ordo->sumptus.multiplicationes != CONTRACTIO_SATURATUM
        || st->limes                      != CONTRACTIO_SATURATUM)
    {
        redde ordo->sumptus.multiplicationes <= st->limes;
    }
    redde st->limes_latae == NIHIL
        || _latas_comparare(&st->latae, st->limes_latae) <= ZEPHYRUM;
}

interior vacuum
_statum_finire (
    StatusOrdinis* st,
          Piscina* piscina)
{
    _tabulam_disponere(st->ordo, piscina);
    st->ordo->sumptus.latitudo = _latitudo(st->ordo, st->dimensiones,
        piscina);
}

/* producens avidus: clavis genere (AVIDUS: T2; REDUCTIO) */
interior b32
_avide_producere (
    StatusOrdinis* st,
              i32  genus,
          Piscina* piscina)
{
    dum (st->numerus_vivorum > I)
    {
        i32 a;
        i32 b;

        _par_eligere(st->ordo->tensores, st->possessores,
            st->dimensiones,
            st->vivi, st->numerus_vivorum, genus, &a, &b);
        si (!_gradum_facere(st, a, b, piscina))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}


/* ==================================================
 * Min-fill in graphe linearum (indices vicini si tensorem communem
 * habent); eliminatio indicis = contractio duorum tensorum eius
 * (online), indices communes clausi e graphe statim tolluntur (vicini
 * eorum iam clique sunt: nulla impletio). Candidati per gradum: LXIV
 * vertices (gradus, id) minimi; electio (impletio, gradus, id) aut,
 * cum sorte, fortuita inter aequales (impletio, gradus).
 * ================================================== */

#define IMPLETIO_CANDIDATI LXIV

nomen structura {
    i32* vicini;
    i32  numerus;
    i32  capacitas;
} VicinitasIndicis;

interior vacuum
_vicinum_addere (
    VicinitasIndicis* v,
                 i32  index,
             Piscina* piscina)
{
    si (v->numerus == v->capacitas)
    {
        i32 capacitas = v->capacitas
            == ZEPHYRUM ? VIII : II * v->capacitas;
        i32* nova      = (i32*)piscina_allocare(piscina,
            (memoriae_index)capacitas * magnitudo(i32));
        i32 j;

        per (j = ZEPHYRUM; j < v->numerus; j++)
        {
            nova[j] = v->vicini[j];
        }
        v->vicini     = nova;
        v->capacitas  = capacitas;
    }
    v->vicini[v->numerus++] = index;
}

interior vacuum
_vicinum_tollere (
    VicinitasIndicis* v,
                 i32  index)
{
    i32 j;

    per (j = ZEPHYRUM; j < v->numerus; j++)
    {
        si (v->vicini[j] == index)
        {
            v->vicini[j] = v->vicini[--v->numerus];
            redde;
        }
    }
}

/* clique super vicinos ipsius v (praeter v): margines absentes
 * adduntur; si numerare, solum numerantur (nihil additur) */
interior i32
_impletio (
    VicinitasIndicis* vicinitates,
                 i32* signa,
                 i32* signum,
                 i32  v,
                 b32  addere,
             Piscina* piscina)
{
    VicinitasIndicis* nv        = &vicinitates[v];
                 i32  impletio  = ZEPHYRUM;
                 i32  p;
                 i32  q;

    per (p = ZEPHYRUM; p < nv->numerus; p++)
    {
        i32 x = nv->vicini[p];
        i32 j;

        (*signum)++;
        per (j = ZEPHYRUM; j < vicinitates[x].numerus; j++)
        {
            signa[vicinitates[x].vicini[j]] = *signum;
        }
        per (q = addere ? ZEPHYRUM : p + I; q < nv->numerus; q++)
        {
            i32 y = nv->vicini[q];

            si (y != x && signa[y] != *signum)
            {
                si (addere)
                {
                    _vicinum_addere(&vicinitates[x], y, piscina);
                }
                alioquin
                {
                    impletio++;
                }
            }
        }
    }
    redde impletio;
}

interior vacuum
_verticem_tollere (
    VicinitasIndicis* vicinitates,
                 b32* vivus,
                 i32  v)
{
    i32 j;

    per (j = ZEPHYRUM; j < vicinitates[v].numerus; j++)
    {
        _vicinum_tollere(&vicinitates[vicinitates[v].vicini[j]], v);
    }
    vicinitates[v].numerus  = ZEPHYRUM;
    vivus[v]                = FALSUM;
}

interior b32
_implendo_producere (
    StatusOrdinis* st,
             Sors* sors,
          Piscina* piscina)
{
    constans ContractioRete* rete         = st->ordo->rete;
                        i32  m            = xar_numerus(rete->indices);
                        i32  n            = st->ordo->initiales;
           VicinitasIndicis* vicinitates  = NIHIL;
                        b32* vivus        = NIHIL;
                        i32* signa        = NIHIL;
                        i32  signum       = ZEPHYRUM;
                        i32  reliqui      = m;
                        i32  k;
                        i32  j;

    si (m > ZEPHYRUM)
    {
        vicinitates = (VicinitasIndicis*)piscina_allocare(piscina,
            (memoriae_index)m * magnitudo(VicinitasIndicis));
        vivus   = (b32*)piscina_allocare(piscina, (memoriae_index)m
            * magnitudo(b32));
        signa   = (i32*)piscina_allocare(piscina, (memoriae_index)m
            * magnitudo(i32));
        per (j = ZEPHYRUM; j < m; j++)
        {
            vicinitates[j].vicini     = NIHIL;
            vicinitates[j].numerus    = ZEPHYRUM;
            vicinitates[j].capacitas  = ZEPHYRUM;
            vivus[j]                  = VERUM;
            signa[j]                  = ZEPHYRUM;
        }
        /* margines: paria indicum cuiusque tensoris initialis */
        per (k = ZEPHYRUM; k < n; k++)
        {
            constans TensorOrdinis* t = &st->ordo->tensores[k];
                               i32  p;
                               i32  q;

            per (p = ZEPHYRUM; p < t->numerus; p++)
            {
                i32 x = t->indices[p];

                signum++;
                per (j = ZEPHYRUM; j < vicinitates[x].numerus; j++)
                {
                    signa[vicinitates[x].vicini[j]] = signum;
                }
                per (q = ZEPHYRUM; q < t->numerus; q++)
                {
                    i32 y = t->indices[q];

                    si (y != x && signa[y] != signum)
                    {
                        _vicinum_addere(&vicinitates[x], y, piscina);
                        signa[y] = signum;
                    }
                }
            }
        }
    }

    dum (reliqui > ZEPHYRUM)
    {
        i32 candidati[IMPLETIO_CANDIDATI];
        i32 numerus_candidatorum = ZEPHYRUM;
        i32 v;
        i32 optima_impletio  = ZEPHYRUM;
        i32 optimus_gradus   = ZEPHYRUM;
        i32 aequales         = ZEPHYRUM;
        i32 electio;
        i32 a;
        i32 b;

        /* LXIV vertices vivi (gradus, id) minimi, ordine ascendente */
        per (v = ZEPHYRUM; v < m; v++)
        {
            i32 p;

            si (!vivus[v])
            {
                perge;
            }
            si (   numerus_candidatorum == IMPLETIO_CANDIDATI
                && vicinitates[candidati[numerus_candidatorum
                    - I]].numerus
                   <= vicinitates[v].numerus)
            {
                perge;
            }
            p = numerus_candidatorum < IMPLETIO_CANDIDATI
                ? numerus_candidatorum++ : IMPLETIO_CANDIDATI - I;
            dum (   p > ZEPHYRUM
                 && vicinitates[candidati[p - I]].numerus
                    > vicinitates[v].numerus)
            {
                candidati[p] = candidati[p - I];
                p--;
            }
            candidati[p] = v;
        }

        /* (impletio, gradus) minimi; aequales ordine candidatorum */
        per (j = ZEPHYRUM; j < numerus_candidatorum; j++)
        {
            i32 w = candidati[j];
            i32 f = _impletio(vicinitates, signa, &signum, w, FALSUM,
                piscina);
            i32 g = vicinitates[w].numerus;

            si (   j == ZEPHYRUM || f < optima_impletio
                || (f == optima_impletio && g < optimus_gradus))
            {
                optima_impletio  = f;
                optimus_gradus   = g;
                aequales         = ZEPHYRUM;
            }
            si (f == optima_impletio && g == optimus_gradus)
            {
                candidati[aequales++] = w;
            }
        }
        electio = sors != NIHIL && aequales > I
            ? sors_intra(sors, aequales) : ZEPHYRUM;
        v = candidati[electio];

        /* eliminatio: tensores duo indicis v contrahuntur */
        a = st->possessores[II * v];
        b = st->possessores[II * v + I];
        (vacuum)_impletio(vicinitates, signa, &signum, v, VERUM,
            piscina);
        _verticem_tollere(vicinitates, vivus, v);
        reliqui--;
        si (!_gradum_facere(st, a < b ? a : b, a < b ? b : a, piscina))
        {
            redde FALSUM;
        }
        /* indices communes, nunc clausi: e graphe sine impletione */
        per (j = ZEPHYRUM; j < st->ordo->tensores[a].numerus; j++)
        {
            i32 u   = st->ordo->tensores[a].indices[j];
            i32 o0  = st->possessores[II * u];
            i32 o1  = st->possessores[II * u + I];

            si (   vivus[u] && (o0 == a || o0 == b)
                && (o1 == a || o1 == b))
            {
                _verticem_tollere(vicinitates, vivus, u);
                reliqui--;
            }
        }
    }

    /* reliqui tensores (partes disiunctae, scalares): clavis T2 */
    redde _avide_producere(st, CONTRACTIO_CANDIDATUS_AVIDUS, piscina);
}

/* candidatus k: producere et finire in statu novo */
interior b32
_candidatum_currere (
         constans ContractioRete* rete,
                             i32  k,
     constans ContractioOptiones* optiones,
                             b32  consilia,
                             i64  limes,
  constans MultiplicationesLatae* limes_latae,
                         Piscina* piscina,
                   StatusOrdinis* st)
{
     b32 bene;
    Sors sors;

    _statum_incipere(rete, consilia, limes, limes_latae, piscina, st);
    si (   k == CONTRACTIO_CANDIDATUS_AVIDUS
        || k == CONTRACTIO_CANDIDATUS_REDUCTIO)
    {
        bene = _avide_producere(st, k, piscina);
    }
    alioquin si (k == CONTRACTIO_CANDIDATUS_IMPLETIO)
    {
        bene = _implendo_producere(st, NIHIL, piscina);
    }
    alioquin
    {
        sors_seminare(&sors, optiones->semen,
            (i64)(k - CONTRACTIO_CANDIDATUS_FORTUITUS));
        bene = _implendo_producere(st, &sors, piscina);
    }
    si (bene)
    {
        _statum_finire(st, piscina);
    }
    redde bene;
}

/* clavis electionis: aptus (octeti <= limes) ante non aptum; inter
 * aptos (multiplicationes EXACTAE, octeti, k); inter non aptos
 * (octeti, k). Multiplicationes ambae saturatae: summae latae (T5c;
 * ultra 2^1024 aequales) */
interior b32
_melior (
       constans ContractioSumptus* s,
    constans MultiplicationesLatae* s_latae,
                              i32  k,
       constans ContractioSumptus* optimus,
    constans MultiplicationesLatae* optimi_latae,
                              i32  optimus_k,
                              i64  octeti_maximi)
{
    b32 aptus          = s->octeti_officinae <= octeti_maximi;
    b32 optimus_aptus  = optimus->octeti_officinae <= octeti_maximi;

    si (aptus != optimus_aptus)
    {
        redde aptus;
    }
    si (aptus && s->multiplicationes != optimus->multiplicationes)
    {
        redde s->multiplicationes < optimus->multiplicationes;
    }
    si (aptus && s->multiplicationes == CONTRACTIO_SATURATUM)
    {
        s32 r = _latas_comparare(s_latae, optimi_latae);

        si (r != ZEPHYRUM)
        {
            redde r < ZEPHYRUM;
        }
    }
    si (s->octeti_officinae != optimus->octeti_officinae)
    {
        redde s->octeti_officinae < optimus->octeti_officinae;
    }
    redde k < optimus_k;
}

ContractioOrdo*
contractio_ordinare (
                ContractioRete* rete,
    constans ContractioOptiones* optiones,
                       Piscina* piscina)
{
            StatusOrdinis  st;
        ContractioSumptus* candidati;
                      b32* aestimati;
                      i32* optimi_gradus;
                      i32  numerus;
                      i32  optimus_k = ZEPHYRUM;
                      i32  k;
                      i32  s;
    MultiplicationesLatae  optimi_latae;

    si (   rete == NIHIL || optiones == NIHIL || piscina == NIHIL
        || (   optiones->methodus != CONTRACTIO_AVIDUS
            && optiones->methodus != CONTRACTIO_OPTIMUS)
        || (   optiones->methodus == CONTRACTIO_OPTIMUS
            && (   optiones->conatus > CONTRACTIO_CONATUS_MAXIMI
                || optiones->candidatus > CONTRACTIO_CANDIDATUS_IMPLETIO
                   + optiones->conatus))
        || !contractio_rete_clausum(rete))
    {
        redde NIHIL;
    }
    rete->ordinatum = VERUM;

    si (optiones->methodus == CONTRACTIO_AVIDUS)
    {
        (vacuum)_candidatum_currere(rete, CONTRACTIO_CANDIDATUS_AVIDUS,
            optiones, VERUM, CONTRACTIO_SATURATUM, NIHIL, piscina, &st);
        st.ordo->numerus_candidatorum  = I;
        st.ordo->candidati             = (ContractioSumptus*)
            piscina_allocare(piscina, magnitudo(ContractioSumptus));
        st.ordo->candidati_aestimati   = (b32*)piscina_allocare(piscina,
            magnitudo(b32));
        st.ordo->candidati[ZEPHYRUM]            = st.ordo->sumptus;
        st.ordo->candidati_aestimati[ZEPHYRUM]  = VERUM;
        redde st.ordo;
    }

    /* OPTIMUS: candidati in regione refecta, gradus victoris servati */
    _latas_ponere(&optimi_latae, ZEPHYRUM);
    numerus        = CONTRACTIO_CANDIDATUS_IMPLETIO + optiones->conatus;
    candidati      = (ContractioSumptus*)piscina_allocare(piscina,
        (memoriae_index)numerus * magnitudo(ContractioSumptus));
    aestimati      = (b32*)piscina_allocare(piscina,
        (memoriae_index)numerus * magnitudo(b32));
    optimi_gradus  = (i32*)piscina_allocare(piscina,
        (memoriae_index)(II * xar_numerus(rete->tensores) + I)
        * magnitudo(i32));
    per (k = I; k <= numerus; k++)
    {
                        PiscinaNotatio  nota;
                                   i64  limes = CONTRACTIO_SATURATUM;
        constans MultiplicationesLatae* limes_latae = NIHIL;

        aestimati[k - I] = FALSUM;
        si (   optiones->candidatus != CONTRACTIO_CANDIDATUS_OMNES
            && optiones->candidatus != k)
        {
            perge;
        }
        si (   optimus_k != ZEPHYRUM
            && candidati[optimus_k - I].octeti_officinae
               <= optiones->octeti_maximi)
        {
            /* incumbens aptus: multiplicationes eius limes; summa
             * exacta solum si saturatae (T5c; olim limes 2^64 - 2,
             * candidatus saturans abiciebatur) */
            limes        = candidati[optimus_k - I].multiplicationes;
            limes_latae  = &optimi_latae;
        }
        nota = piscina_notare(piscina);
        si (_candidatum_currere(rete, k, optiones, FALSUM, limes,
            limes_latae, piscina, &st))
        {
            candidati[k - I] = st.ordo->sumptus;
            aestimati[k - I] = VERUM;
            si (   optimus_k == ZEPHYRUM
                || _melior(&candidati[k - I], &st.latae, k,
                       &candidati[optimus_k - I], &optimi_latae,
                       optimus_k, optiones->octeti_maximi))
            {
                optimus_k     = k;
                optimi_latae  = st.latae;
                per (s = ZEPHYRUM; s < st.ordo->numerus_graduum; s++)
                {
                    optimi_gradus[II * s] =
                        st.ordo->gradus[s].sinister;
                    optimi_gradus[II * s + I] =
                        st.ordo->gradus[s].dexter;
                }
            }
        }
        piscina_reficere(piscina, nota);
        si (   k == CONTRACTIO_CANDIDATUS_AVIDUS && aestimati[ZEPHYRUM]
            && optiones->candidatus == CONTRACTIO_CANDIDATUS_OMNES
            && candidati[ZEPHYRUM].multiplicationes < optiones->limen
            && candidati[ZEPHYRUM].octeti_officinae
               <= optiones->octeti_maximi)
        {
            /* ordo avidus iam vilis: ceteri non aestimantur */
            per (k = k + I; k <= numerus; k++)
            {
                aestimati[k - I] = FALSUM;
            }
            frange;
        }
    }

    /* victor materializatur: gradus iterantur cum consiliis ansae */
    _statum_incipere(rete, VERUM, CONTRACTIO_SATURATUM, NIHIL, piscina,
        &st);
    per (s = ZEPHYRUM; s < st.ordo->numerus_graduum; s++)
    {
        (vacuum)_gradum_facere(&st, optimi_gradus[II * s],
            optimi_gradus[II * s + I], piscina);
    }
    _statum_finire(&st, piscina);
    st.ordo->candidatus            = optimus_k;
    st.ordo->numerus_candidatorum  = numerus;
    st.ordo->candidati             = candidati;
    st.ordo->candidati_aestimati   = aestimati;
    redde st.ordo;
}

ContractioSumptus
contractio_sumptus (
    constans ContractioOrdo* ordo)
{
    ContractioSumptus nullus;

    si (ordo == NIHIL)
    {
        nullus.apex              = ZEPHYRUM;
        nullus.octeti_officinae  = ZEPHYRUM;
        nullus.multiplicationes  = ZEPHYRUM;
        nullus.latitudo          = ZEPHYRUM;
        redde nullus;
    }
    redde ordo->sumptus;
}


/* ==================================================
 * Inspectio ordinis
 * ================================================== */

i32
contractio_ordo_gradus_numerus (
    constans ContractioOrdo* ordo)
{
    redde ordo == NIHIL ? ZEPHYRUM : ordo->numerus_graduum;
}

b32
contractio_ordo_gradus (
    constans ContractioOrdo* ordo,
                        i32  k,
                        i32* sinister,
                        i32* dexter,
                        i32* effectus)
{
    si (ordo == NIHIL || k >= ordo->numerus_graduum || sinister == NIHIL
        || dexter == NIHIL || effectus == NIHIL)
    {
        redde FALSUM;
    }
    *sinister  = ordo->gradus[k].sinister;
    *dexter    = ordo->gradus[k].dexter;
    *effectus  = ordo->gradus[k].effectus;
    redde VERUM;
}

b32
contractio_ordo_sedes (
    constans ContractioOrdo* ordo,
                        i32  tensor,
                        i64* offset,
                        i64* elementa)
{
    si (   ordo == NIHIL || offset == NIHIL || elementa == NIHIL
        || ordo->tabula_saturata || tensor < ordo->initiales
        || tensor - ordo->initiales >= ordo->numerus_graduum)
    {
        redde FALSUM;
    }
    *offset    = ordo->tensores[tensor].offset;
    *elementa  = ordo->tensores[tensor].elementa;
    redde VERUM;
}

b32
contractio_ordo_indices (
    constans ContractioOrdo*  ordo,
                        i32   tensor,
               constans i32** indices,
                        i32*  numerus)
{
    si (   ordo   == NIHIL || indices == NIHIL || numerus == NIHIL
        || tensor >= ordo->initiales + ordo->numerus_graduum)
    {
        redde FALSUM;
    }
    *indices = ordo->tensores[tensor].indices;
    *numerus = ordo->tensores[tensor].numerus;
    redde VERUM;
}

i32
contractio_ordo_candidatus (
    constans ContractioOrdo* ordo)
{
    redde ordo == NIHIL ? ZEPHYRUM : ordo->candidatus;
}

b32
contractio_ordo_candidati (
    constans ContractioOrdo* ordo,
                        i32  k,
          ContractioSumptus* simulatus)
{
    si (   ordo == NIHIL || simulatus == NIHIL || k == ZEPHYRUM
        || k > ordo->numerus_candidatorum
        || !ordo->candidati_aestimati[k - I])
    {
        redde FALSUM;
    }
    *simulatus = ordo->candidati[k - I];
    redde VERUM;
}


/* ==================================================
 * Exsecutio
 * ================================================== */

/* Multiplicationes non saturatae (< 2^64) implicant quemque gradum
 * habere < 64 indices dimensionis >= 2 in unione: numeratores
 * exsecutionis (T3) in acervo fixo capiunt - SI indices dimensionis
 * 1 omittuntur (eorum numerus non finitur: 100 indices dimensionis 1
 * communes dant multiplicationem unam). */
ContractioOfficina*
contractio_officina_creare (
    constans ContractioOrdo* ordo,
                       i64  octeti_maximi,
                   Piscina* piscina)
{
     ContractioOfficina* officina;
                    i64  octeti;

    si (ordo == NIHIL || piscina == NIHIL)
    {
        redde NIHIL;
    }
    /* limes 2^62: piscina mensuram prope 2^64 non tuto tractat
     * (offset + mensura exundat); nullum rete notum huc pervenit */
    octeti = ordo->sumptus.octeti_officinae;
    si (   octeti                         == CONTRACTIO_SATURATUM
        || ordo->sumptus.multiplicationes == CONTRACTIO_SATURATUM
        || octeti > ((i64)I << LXII)
        || octeti > octeti_maximi)
    {
        redde NIHIL;
    }
    officina = (ContractioOfficina*)piscina_conari_allocare(piscina,
        magnitudo(ContractioOfficina));
    si (officina == NIHIL)
    {
        redde NIHIL;
    }
    officina->ordo    = ordo;
    officina->tabula  = NIHIL;
    si (octeti > ZEPHYRUM)
    {
        officina->tabula = (i32*)piscina_conari_allocare(piscina,
            (memoriae_index)octeti);
        si (officina->tabula == NIHIL)
        {
            redde NIHIL;
        }
    }
    redde officina;
}

/* numeratores odometri: < 64 indices dimensionis >= 2 per gradum
 * (multiplicationes non saturatae, vide supra) */
#define CONTRACTIO_NUMERATORES LXIV

/* odometrum super indices consilii [primus, finis): assignatio
 * proxima, offsets in operandis renovati. FALSUM si exhaustum -
 * numeratores tunc nulli et offsets ad initium redierunt. */
interior b32
_numeratores_promovere (
    constans GradusOrdinis* g,
                       i32* numeratores,
                       i32  primus,
                       i32  finis,
                       i64* offset_a,
                       i64* offset_b)
{
    i32 k = finis;

    dum (k > primus)
    {
        k--;
        numeratores[k]++;
        *offset_a += g->passus_sinistri[k];
        *offset_b += g->passus_dextri[k];
        si (numeratores[k] < g->dimensiones[k])
        {
            redde VERUM;
        }
        *offset_a       -= g->passus_sinistri[k] * g->dimensiones[k];
        *offset_b       -= g->passus_dextri[k] * g->dimensiones[k];
        numeratores[k]  = ZEPHYRUM;
    }
    redde FALSUM;
}

/* gradus calidus: pro quoque elemento effectus summa productorum in
 * accumulatore duorum verborum (humile + numerus portationum: exacta
 * pro omni longitudine), reductio semel: (portatio * 2^64 + humile)
 * mod n, residuum_verbi = 2^64 mod n */
interior vacuum
_gradum_modulo (
    constans GradusOrdinis* g,
              constans i32* sinister,
              constans i32* dexter,
                       i32* effectus,
                       i64  elementa,
                       i64  modulus,
                       i64  residuum_verbi)
{
    i32 numeratores[CONTRACTIO_NUMERATORES];
    i32 summus  = g->externi + g->interni;
    i64 oa      = ZEPHYRUM;
    i64 ob      = ZEPHYRUM;
    i64 o;
    i32 k;

    per (k = ZEPHYRUM; k < summus; k++)
    {
        numeratores[k] = ZEPHYRUM;
    }
    per (o = ZEPHYRUM; o < elementa; o++)
    {
        i64 humile    = ZEPHYRUM;
        i64 portatio  = ZEPHYRUM;

        si (g->interni == ZEPHYRUM)
        {
            humile = (i64)sinister[oa] * (i64)dexter[ob];
        }
        alioquin
        {
            /* index communis ultimus in ansa stricta, ceteri per
             * odometrum */
            i32 ultimus  = summus - I;
            i32 d        = g->dimensiones[ultimus];
            i64 pa       = g->passus_sinistri[ultimus];
            i64 pb       = g->passus_dextri[ultimus];
            i64 ia       = oa;
            i64 ib       = ob;

            fac
            {
                i64 xa = ia;
                i64 xb = ib;
                i32 j;

                per (j = ZEPHYRUM; j < d; j++)
                {
                    i64 productum = (i64)sinister[xa] * (i64)dexter[xb];

                    humile += productum;
                    si (humile < productum)
                    {
                        portatio++;
                    }
                    xa += pa;
                    xb += pb;
                }
            }
            dum (_numeratores_promovere(g, numeratores, g->externi,
                ultimus, &ia, &ib));
        }
        effectus[o] = (i32)(((portatio % modulus) * residuum_verbi
            % modulus
            + humile % modulus) % modulus);
        (vacuum)_numeratores_promovere(g, numeratores, ZEPHYRUM,
            g->externi, &oa, &ob);
    }
}

/* operandum calidum: initialis ex valoribus, intermedius ex tabula */
interior constans i32*
_operandum_modulo (
       constans ContractioOrdo* ordo,
    constans ContractioOfficina* officina,
         constans i32* constans* valores,
                            i32  tensor)
{
    si (tensor < ordo->initiales)
    {
        redde valores[tensor];
    }
    redde officina->tabula + ordo->tensores[tensor].offset;
}

b32
contractio_exsequi_modulo (
      constans ContractioRete*  rete,
      constans ContractioOrdo*  ordo,
         ContractioOfficina*    officina,
    constans i32* constans*     valores,
                        i32     modulus,
                        i32*    exitus)
{
    i64 residuum_verbi;
    i32 n;
    i32 s;
    i32 k;

    si (   rete           == NIHIL || ordo == NIHIL || officina == NIHIL
        || exitus         == NIHIL || ordo->rete != rete
        || officina->ordo != ordo || modulus < II)
    {
        redde FALSUM;
    }
    n = ordo->initiales;
    si (n == ZEPHYRUM)
    {
        *exitus = I;
        redde VERUM;
    }
    si (valores == NIHIL)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < n; k++)
    {
        si (valores[k] == NIHIL)
        {
            redde FALSUM;
        }
    }
    si (ordo->numerus_graduum == ZEPHYRUM)
    {
        *exitus = valores[ZEPHYRUM][ZEPHYRUM] % modulus;
        redde VERUM;
    }
    residuum_verbi = (CONTRACTIO_SATURATUM % (i64)modulus + I)
        % (i64)modulus;
    per (s = ZEPHYRUM; s < ordo->numerus_graduum; s++)
    {
        constans GradusOrdinis* g = &ordo->gradus[s];
        constans TensorOrdinis* c = &ordo->tensores[g->effectus];

        _gradum_modulo(g,
            _operandum_modulo(ordo, officina, valores, g->sinister),
            _operandum_modulo(ordo, officina, valores, g->dexter),
            officina->tabula + c->offset, c->elementa, (i64)modulus,
            residuum_verbi);
    }
    *exitus = officina->tabula[ordo->tensores[ordo->gradus[
        ordo->numerus_graduum - I].effectus].offset];
    redde VERUM;
}

/* elementum anuli ad indicem in tabula elementorum */
interior constans vacuum*
_elementum (
    constans vacuum* tabula,
                i64  index,
     memoriae_index  mensura)
{
    redde (constans character*)tabula + (memoriae_index)index * mensura;
}

/* gradus referentiae: eadem ansa, operationes anuli; summa cuiusque
 * elementi in scrinio, transcripta in servatam, scrinium refectum */
interior b32
_gradum_anulo (
    constans GradusOrdinis* g,
           constans vacuum* sinister,
           constans vacuum* dexter,
                 character* effectus,
                       i64  elementa,
           constans Anulus* anulus,
                   Piscina* servata,
                   Piscina* scrinium,
                 character* officium)
{
    memoriae_index mensura = anulus->mensura;
               i32 numeratores[CONTRACTIO_NUMERATORES];
               i32 summus  = g->externi + g->interni;
               i64 oa      = ZEPHYRUM;
               i64 ob      = ZEPHYRUM;
               i64 o;
               i32 k;

    per (k = ZEPHYRUM; k < summus; k++)
    {
        numeratores[k] = ZEPHYRUM;
    }
    per (o = ZEPHYRUM; o < elementa; o++)
    {
         PiscinaNotatio  nota       = piscina_notare(scrinium);
              character* summa      = officium;
              character* altera     = officium + mensura;
              character* productum  = officium + II * mensura;
                    i64  ia         = oa;
                    i64  ib         = ob;

        anulus->nullum(anulus, summa);
        fac
        {
            character* t;

            si (   !anulus->multiplica(anulus,
                       _elementum(sinister, ia, mensura),
                       _elementum(dexter, ib, mensura), scrinium,
                       productum)
                || !anulus->adde(anulus, summa, productum, scrinium,
                       altera))
            {
                piscina_reficere(scrinium, nota);
                redde FALSUM;
            }
            t       = summa;
            summa   = altera;
            altera  = t;
        }
        dum (_numeratores_promovere(g, numeratores, g->externi, summus,
            &ia, &ib));
        anulus->transcribe(anulus, summa, servata,
            effectus + (memoriae_index)o * mensura);
        piscina_reficere(scrinium, nota);
        (vacuum)_numeratores_promovere(g, numeratores, ZEPHYRUM,
            g->externi, &oa, &ob);
    }
    redde VERUM;
}

/* intermedii in 'servata', operationes in 'scrinio'; FALSUM si
 * allocatio aut operatio anuli deficit */
interior b32
_exsequi_anulo_intra (
           constans ContractioOrdo* ordo,
         constans vacuum* constans* valores,
                   constans Anulus* anulus,
                           Piscina* servata,
                           Piscina* scrinium,
                           Piscina* piscina,
                            vacuum* exitus)
{
     memoriae_index   mensura = anulus->mensura;
    constans vacuum** data;
          character*  officium;
                i32   totales = ordo->initiales + ordo->numerus_graduum;
                i32   s;
                i32   k;

    data = (constans vacuum**)piscina_conari_allocare(servata,
        (memoriae_index)totales * magnitudo(constans vacuum*));
    officium = (character*)piscina_conari_allocare(servata,
        III * mensura);
    si (data == NIHIL || officium == NIHIL)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < ordo->initiales; k++)
    {
        data[k] = valores[k];
    }
    per (s = ZEPHYRUM; s < ordo->numerus_graduum; s++)
    {
        constans GradusOrdinis* g = &ordo->gradus[s];
                           i64  elementa =
                               ordo->tensores[g->effectus].elementa;
                     character* effectus;

        /* limes 2^62 octetorum, ut officina: piscina prope 2^64
         * exundat (tabularium 01M5YW4S...) */
        si (elementa > ((i64)I << LXII) / (i64)mensura)
        {
            redde FALSUM;
        }
        effectus = (character*)piscina_conari_allocare(servata,
            (memoriae_index)elementa * mensura);
        si (   effectus == NIHIL
            || !_gradum_anulo(g, data[g->sinister], data[g->dexter],
                   effectus, elementa, anulus, servata, scrinium,
                   officium))
        {
            redde FALSUM;
        }
        data[g->effectus] = effectus;
    }
    anulus->transcribe(anulus,
        data[ordo->gradus[ordo->numerus_graduum - I].effectus], piscina,
        exitus);
    redde VERUM;
}

b32
contractio_exsequi_anulo (
      constans ContractioRete*  rete,
      constans ContractioOrdo*  ordo,
    constans vacuum* constans*  valores,
           constans Anulus*     anulus,
                    Piscina*    piscina,
                     vacuum*    exitus)
{
     Piscina* servata;
     Piscina* scrinium;
         b32  bene;
         i32  k;

    si (   rete == NIHIL || ordo == NIHIL || anulus == NIHIL
        || piscina == NIHIL || exitus == NIHIL || ordo->rete != rete
        || ordo->sumptus.multiplicationes == CONTRACTIO_SATURATUM
        || ordo->sumptus.apex == CONTRACTIO_SATURATUM)
    {
        redde FALSUM;
    }
    si (ordo->initiales == ZEPHYRUM)
    {
        anulus->unum(anulus, piscina, exitus);
        redde VERUM;
    }
    si (valores == NIHIL)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < ordo->initiales; k++)
    {
        si (valores[k] == NIHIL)
        {
            redde FALSUM;
        }
    }
    si (ordo->numerus_graduum == ZEPHYRUM)
    {
        anulus->transcribe(anulus, valores[ZEPHYRUM], piscina, exitus);
        redde VERUM;
    }
    servata   = piscina_generare_dynamicum("contractio_servata", 4096);
    scrinium  = piscina_generare_dynamicum("contractio_scrinium", 4096);
    bene     = servata != NIHIL && scrinium != NIHIL
        && _exsequi_anulo_intra(ordo, valores, anulus, servata,
        scrinium,
               piscina, exitus);
    si (servata != NIHIL)
    {
        piscina_destruere(servata);
    }
    si (scrinium != NIHIL)
    {
        piscina_destruere(scrinium);
    }
    redde bene;
}
#undef _addere_saturate
#undef _alter
#undef _avide_producere
#undef _bita
#undef _candidatum_currere
#undef _clavis_minor
#undef _clavis_paris
#undef _contrahere
#undef _elementa_effectus
#undef _elementum
#undef _exsequi_anulo_intra
#undef _gradum_anulo
#undef _gradum_facere
#undef _gradum_modulo
#undef _gradum_parare
#undef _implendo_producere
#undef _impletio
#undef _latas_addere
#undef _latas_comparare
#undef _latas_multiplicare
#undef _latas_ponere
#undef _latitudo
#undef _melior
#undef _movet
#undef _multiplicare_saturate
#undef _numeratores_promovere
#undef _operandum_modulo
#undef _par_eligere
#undef _passus_ponere
#undef _productum_latum
#undef _signa_delere
#undef _statum_finire
#undef _statum_incipere
#undef _tabulam_disponere
#undef _verticem_tollere
#undef _vicinum_addere
#undef _vicinum_tollere
#undef CONTRACTIO_CIFRAE_LATAE
#undef CONTRACTIO_NULLUS
#undef CONTRACTIO_NUMERATORES
#undef CONTRACTIO_USUS_SIGNUM
#undef GradusOrdinis
#undef IMPLETIO_CANDIDATI
#undef IndexRetis
#undef IntervallumTabulae
#undef MultiplicationesLatae
#undef StatusOrdinis
#undef TensorOrdinis
#undef TensorRetis
#undef VicinitasIndicis
/* lib/xar.c: statica per plagulam renominata */
#define _bitum_summum _bitum_summum_xar
#define _creare _creare_xar
#define _cursus_fundere _cursus_fundere_xar
#define _elementa_permutare _elementa_permutare_xar
#define _ordinare_inserendo _ordinare_inserendo_xar
#define _refusio_segmentorum _refusio_segmentorum_xar
#define _segmentum _segmentum_xar
#define _tabulam_crescere _tabulam_crescere_xar
#define allocare_segmentum allocare_segmentum_xar
#define computare_magnitudinem_segmenti computare_magnitudinem_segmenti_xar
#define xar_locare xar_locare_xar
#define XarLocatio XarLocatio_xar
#line 1 "lib/xar.c"
/* <portabile/> probationibus sub glibc probata 2026-08-03 */
/* xar.c - "Codex Tabulae Exponentialis" - Implementatio
 *
 * Tabula crescens sine reallocatio
 */


#include <stdio.h>
#include <string.h>
#include <stdlib.h>


/* ========================================================================
 * STRUCTURAE INTERNAE
 * ======================================================================== */

/* XarLocatio - Locatio elementi in structura segmentata (interior)
 */
nomen structura XarLocatio {
       i32  index_segmenti;         /* Quis segmentum? */
       i32  offset_in_segmento;     /* Ubi in segmento? */
       i32  magnitudo_segmenti;     /* Quam magnus? */
    vacuum* basis_segmenti;         /* Initium segmenti */
} XarLocatio;


/* ========================================================================
 * CONSTANTAE INTERNAE
 * ======================================================================== */

/* Factor duplicandi pro crescentia segmentorum */
#define XAR_FACTOR_DUPLICANDI  II


/* ========================================================================
 * FUNCTIONES AUXILIARES
 * ======================================================================== */

/* Computare Magnitudinem Segmenti
 * "Computare magnitudinem segmenti usans formam conservatam"
 *
 * Notitia clavis: duo prima segmenta eadem magnitudo, deinde duplicatio
 * "Regula duplicandi"
 */
interior i32
computare_magnitudinem_segmenti (
    constans Xar* xar,
             i32  index_segmenti)
{
    i32 shift_amount;

    si (index_segmenti <= I)
    {
        /* Duo prima segmenta: eadem magnitudo */
        redde xar->magnitudo_primi;
    }

    shift_amount = index_segmenti - I;

    /* Impossibilis cum indices i32 validi
	 * Cum magnitudo_primi = XVI et indices i32 (max ~2^31),
	 * numquam opus est plus quam ~27-30 segmenta.
	 * Si hic pervenis, corruptio structurae vel error gravis.
	 */
    si (shift_amount >= XXX)
    {
        imprimere("FRACTA: xar segmentum nimis altum: %d\n",
            index_segmenti);
        imprimere("        (impossibilis cum indices i32 - corruptio?)\n");
        exire(I);
    }

    /* Segmenta sequentia: duplicant */
    redde xar->magnitudo_primi << shift_amount;
}

/* Refusio nominata: tabula segmentorum exhausta (RP 7.obj.1 - finis
 * nominatus, non truncatio tacita). xar_addere NIHIL reddit. */
interior vacuum
_refusio_segmentorum (
    constans Xar* xar)
{
    fprintf(stderr, "xar: tabula segmentorum exhausta (%u segmenta,"
        " %u elementa) - xar_creare_magnum pro tabula LXIV\n",
        xar->segmenta_maxima, xar->numerus_elementorum);
}

/* Segmentum k legere: NIHIL ultra tabulam currentem (segmenta duo
 * prima inscripta; tabula plena pigre - TABULA CRESCENS, xar.h) */
interior vacuum*
_segmentum (
    constans Xar* xar,
             i32  k)
{
    redde k < xar->mensura_tabulae ? xar->segmenta[k] : NIHIL;
}

/* Tabulam plenam (segmenta_maxima) ex piscina facere, segmentis
 * inscriptis translatis - semel, cum segmentum ultra INLINEA petitur.
 * FALSUM = allocatio fracta (fines ipsos vocans iam probavit). */
interior b32
_tabulam_crescere (
    Xar* xar)
{
      vacuum** tabula;
         i32   i;

    tabula = (vacuum**)piscina_allocare_ordinatum(xar->piscina,
        (memoriae_index)xar->segmenta_maxima * magnitudo(vacuum*),
        VIII);
    si (!tabula)
    {
        redde FALSUM;
    }
    per (i = ZEPHYRUM; i < xar->segmenta_maxima; i++)
    {
        tabula[i] = i < xar->mensura_tabulae ? xar->segmenta[i] : NIHIL;
    }
    xar->segmenta         = tabula;
    xar->mensura_tabulae  = xar->segmenta_maxima;
    redde VERUM;
}

/* Allocare Segmentum
 * "Partem allocare"
 *
 * Redde: VERUM si successus, FALSUM si error
 */
interior b32
allocare_segmentum (
    Xar* xar,
    i32  index_segmenti)
{
               i32  magnitudo_segmenti;
    memoriae_index  magnitudo_memoriae;
            vacuum* memoria;

    si (index_segmenti >= xar->segmenta_maxima)
    {
        _refusio_segmentorum(xar);
        redde FALSUM;  /* Nimis multa segmenta! */
    }

    si (   index_segmenti >= xar->mensura_tabulae
        && !_tabulam_crescere(xar))
    {
        redde FALSUM;  /* Allocatio tabulae fracta */
    }

    si (xar->segmenta[index_segmenti])
    {
        redde VERUM;  /* Iam allocatus */
    }

    /* Computare magnitudinem segmenti */
    magnitudo_segmenti = computare_magnitudinem_segmenti(xar,
        index_segmenti);
    magnitudo_memoriae =
        (memoriae_index)magnitudo_segmenti * xar->magnitudo_elementi;

    /* Allocare ex piscina */
    memoria = piscina_allocare(xar->piscina, magnitudo_memoriae);
    si (!memoria)
    {
        redde FALSUM;  /* Allocatio fracta */
    }

    /* Zephyrum memoriam si vexillum non ponit */
    si (!(xar->vexilla & XAR_VEXILLUM_SINE_ZEPHYRUM))
    {
        memset(memoria, ZEPHYRUM, magnitudo_memoriae);
    }

    /* Renovare statum xar */
    xar->segmenta[index_segmenti] = memoria;
    si (index_segmenti >= xar->numerus_segmentorum)
    {
        xar->numerus_segmentorum = index_segmenti + I;
    }
    /* Incrementaliter renovare capacitatem - O(1) non O(n) */
    xar->capacitas_totalis += magnitudo_segmenti;

    redde VERUM;
}

/* Genesis: caput solum, segmenta duo prima in eo inscripta; tabula
 * plena (segmenta_maxima, fines) pigre ex piscina - TABULA CRESCENS. */
interior Xar*
_creare (
    Piscina* piscina,
        i32  magnitudo_elementi,
        i32  magnitudo_primi,
        i32  vexilla,
        i32  segmenta_maxima)
{
               Xar* xar;
    memoriae_index  mensura;
               i32  i;

    si (!piscina || magnitudo_elementi == ZEPHYRUM)
    {
        redde NIHIL;
    }
    mensura  = magnitudo(Xar);
    xar      = (Xar*)piscina_allocare_ordinatum(piscina, mensura, VIII);
    si (!xar)
    {
        redde NIHIL;
    }
    xar->numerus_elementorum  = ZEPHYRUM;
    xar->magnitudo_elementi   = magnitudo_elementi;
    xar->magnitudo_primi     = magnitudo_primi ? magnitudo_primi
                                               : XAR_PRIMUS_SEGMENTUM;
    xar->numerus_segmentorum  = ZEPHYRUM;
    xar->capacitas_totalis    = ZEPHYRUM;
    xar->vexilla              = vexilla;
    xar->segmenta_maxima      = segmenta_maxima;
    xar->mensura_tabulae      = XAR_SEGMENTA_INLINEA;
    xar->piscina              = piscina;
    xar->segmenta             = xar->segmenta_inlinea;
    per (i = ZEPHYRUM; i < XAR_SEGMENTA_INLINEA; i++)
    {
        xar->segmenta_inlinea[i] = NIHIL;
    }
    redde xar;
}


/* ========================================================================
 * FUNCTIONES CREATIONIS
 * ======================================================================== */

/* Xar Creare */
Xar*
xar_creare (
    Piscina* piscina,
        i32  magnitudo_elementi)
{
    redde xar_creare_cum_vexillis(piscina,
                                   magnitudo_elementi,
                                   XAR_PRIMUS_SEGMENTUM,
                                   XAR_VEXILLUM_ORDINARIUS);
}

/* Xar Creare Cum Magnitudine */
Xar*
xar_creare_cum_magnitudine (
    Piscina* piscina,
        i32  magnitudo_elementi,
        i32  magnitudo_primi)
{
    redde xar_creare_cum_vexillis(piscina,
                                   magnitudo_elementi,
                                   magnitudo_primi,
                                   XAR_VEXILLUM_ORDINARIUS);
}

/* Xar Creare Cum Vexillis
 * "Genesis tabulae exponentialis - cum omnibus optionibus"
 */
Xar*
xar_creare_cum_vexillis (
    Piscina* piscina,
        i32  magnitudo_elementi,
        i32  magnitudo_primi,
        i32  vexilla)
{
    redde _creare(piscina, magnitudo_elementi, magnitudo_primi, vexilla,
                  XAR_SEGMENTA_ORDINARIA);
}

/* Xar Creare Magnum - tabula LXIV */
Xar*
xar_creare_magnum (
    Piscina* piscina,
        i32  magnitudo_elementi,
        i32  magnitudo_primi)
{
    redde _creare(piscina, magnitudo_elementi, magnitudo_primi,
                  XAR_VEXILLUM_ORDINARIUS, XAR_MAXIMUS_SEGMENTORUM);
}

/* Xar Destruere */
vacuum
xar_destruere (
    Xar* xar)
{
    /* Cum piscina, nihil agendum!
	 */
    (vacuum)xar;
}

/* Xar Ponere Vexilla */
vacuum
xar_ponere_vexilla (
    Xar* xar,
    i32  vexilla)
{
    si (xar)
    {
        xar->vexilla = vexilla;
    }
}

/* Bitum summum per instructionem UNAM (clz) ubi compilator eam praebet,
 * aliter scansio C89 infra (eadem responsa; q > 0 semper). xar_mensura
 * 2026-10-15: scansio ~XV instructiones in omni xar_obtinere, catena
 * dependens - clz seriatim 3.0 -> 2.2 ns, temere 2.6 -> 1.5 ns.
 * -DXAR_SINE_INTRINSECIS viam C89 cogit (probatio eius in clang). */
#if (defined(__clang__) || defined(__GNUC__)) \
    && !defined(XAR_SINE_INTRINSECIS)
#define XAR_BITUM_SUMMUM(q) \
    ((i32)(XXXI - (i32)__builtin_clz((insignatus integer)(q))))
#else
/* Bitum summum positum (0-basatum) numeri positivi: scansio binaria
 * quinque graduum (C89 sine intrinsecis). Pro xar_locare: segmentum k
 * >= II indices [primum x 2^(k-1), primum x 2^k) tenet, ergo cum
 * q = index / primum, k = bitum_summum(q) + I - tempore constanti,
 * non gyro duplicandi (XVI% foliorum profili in lib/stml.c, 2026-09-02). */
interior i32
_bitum_summum (
    i32 q)
{
    i32 k = ZEPHYRUM;

    si (q >> XVI)
    { k += XVI; q >>= XVI;
    }
    si (q >> VIII)
    { k += VIII; q >>= VIII;
    }
    si (q >> IV)
    { k += IV;   q >>= IV;
    }
    si (q >> II)
    { k += II;   q >>= II;
    }
    si (q >> I)
    { k += I;
    }
    redde k;
}

#define XAR_BITUM_SUMMUM(q) _bitum_summum(q)
#endif


/* ========================================================================
 * LOCATIO ET ACCESSUS
 * ======================================================================== */

/* Xar Locare - Algorithmus O(1)! (interior)
 * "Invenire locum indicis"
 *
 * ALGORITHMUS:
 * 1. Via rapida pro primis duobus segmentis (computatio directa)
 * 2. Quaestio exponentia pro ceteris (sine circulatio per omnia segmenta)
 */
interior b32
xar_locare (
    constans     Xar* xar,
                 i32  index,
          XarLocatio* locatio)
{
    i32 index_segmenti;
    i32 magnitudo_segmenti;
    i32 index_adiustus;

    si (!xar || !locatio)
    {
        redde FALSUM;
    }

    /* Segmentum primum: via rapida */
    si (index < xar->magnitudo_primi)
    {
        locatio->index_segmenti      = ZEPHYRUM;
        locatio->offset_in_segmento  = index;
        locatio->magnitudo_segmenti  = xar->magnitudo_primi;
        locatio->basis_segmenti      = xar->segmenta[ZEPHYRUM];
        redde VERUM;
    }

    /* PRIMUM POTENTIA BINARIA (ordinarium: IV, et omnes vocantes domus
     * I/IV/VIII/XVI): primum = 2^p, h = bitum_summum(index) ->
     * segmentum h - p + I, magnitudo 2^h, offset index - 2^h - sine
     * divisione (segmentum I quoque: h = p). Primum aliud (probatio
     * finium III, VII) per formam divisionis infra - mores exacti. */
    si ((xar->magnitudo_primi & (xar->magnitudo_primi - I)) == ZEPHYRUM)
    {
        i32 h = XAR_BITUM_SUMMUM(index);

        index_segmenti      = h - XAR_BITUM_SUMMUM(xar->magnitudo_primi)
                            + I;
        magnitudo_segmenti  = (i32)I << h;
        index_adiustus      = index - magnitudo_segmenti;
        si (index_segmenti >= xar->segmenta_maxima)
        {
            redde FALSUM;
        }
        locatio->index_segmenti      = index_segmenti;
        locatio->offset_in_segmento  = index_adiustus;
        locatio->magnitudo_segmenti  = magnitudo_segmenti;
        locatio->basis_segmenti      = _segmentum(xar, index_segmenti);
        redde VERUM;
    }

    /* Computatio directa pro segmentis exponentialibus
	 *
	 * Usans manipulationem bitorum pro quaestio exponentia
	 */
    /* Forma clausa (2026-09-02, olim gyrus duplicandi): q = index /
     * primum; segmentum = bitum_summum(q) + I; magnitudo = primum <<
     * bitum; offset = index - magnitudo. Eaedem fines ac gyrus (probatio
     * xar: numerus segmentorum et capacitas per fines contra
     * referentiam). */
    {
        i32 q = index / xar->magnitudo_primi;
        i32 b = XAR_BITUM_SUMMUM(q);

        index_segmenti      = b + I;
        magnitudo_segmenti  = xar->magnitudo_primi << b;
        index_adiustus      = index - magnitudo_segmenti;
    }

    si (index_segmenti >= xar->segmenta_maxima)
    {
        redde FALSUM;  /* Index nimis magnus (vocator additionis clamat) */
    }

    locatio->index_segmenti      = index_segmenti;
    locatio->offset_in_segmento  = index_adiustus;
    locatio->magnitudo_segmenti  = magnitudo_segmenti;
    locatio->basis_segmenti      = _segmentum(xar, index_segmenti);

    redde VERUM;
}

/* Xar Obtinere
 * "Obtinere elementum"
 */
vacuum*
xar_obtinere (
    constans Xar* xar,
             i32  index)
{
    XarLocatio  locatio;
            i8* basis;

    si (!xar || index >= xar->numerus_elementorum)
    {
        redde NIHIL;
    }

    si (!xar_locare(xar, index, &locatio))
    {
        redde NIHIL;
    }

    si (!locatio.basis_segmenti)
    {
        redde NIHIL;  /* Segmentum non allocatus */
    }

    /* Computare locum elementi
	 */
    basis = (i8*)locatio.basis_segmenti;
    redde basis
        + (locatio.offset_in_segmento * xar->magnitudo_elementi);
}

/* Xar Obtinere Signatum
 * "Pro iterationibus cum decrementis"
 */
vacuum*
xar_obtinere_s (
    constans Xar* xar,
             s32  index)
{
    si (index < ZEPHYRUM)
    {
        redde NIHIL;
    }
    redde xar_obtinere(xar, (i32)index);
}

/* Xar Obtinere Vel Creare
 * "Utile pro tabulis dispersis"
 */
vacuum*
xar_obtinere_vel_creare (
    Xar* xar,
    i32  index)
{
    XarLocatio  locatio;
            i8* basis;
           i32  i;

    si (!xar)
    {
        redde NIHIL;
    }

    /* Invenire locatio */
    si (!xar_locare(xar, index, &locatio))
    {
        redde NIHIL;
    }

    /* Assecurare omnia segmenta usque ad hoc existunt
	 */
    per (i = ZEPHYRUM; i <= locatio.index_segmenti; i++)
    {
        si (!_segmentum(xar, i))
        {
            si (!allocare_segmentum(xar, i))
            {
                redde NIHIL;
            }
        }
    }

    /* Renovare numerum si necessarium */
    si (index >= xar->numerus_elementorum)
    {
        xar->numerus_elementorum = index + I;
    }

    /* Reddere indicem elementi */
    basis = (i8*)xar->segmenta[locatio.index_segmenti];
    redde basis
        + (locatio.offset_in_segmento * xar->magnitudo_elementi);
}

/* Xar Ponere */
b32
xar_ponere (
                Xar* xar,
                i32  index,
    constans vacuum* elementum)
{
    vacuum* destinatio;

    destinatio = xar_obtinere_vel_creare(xar, index);
    si (!destinatio)
    {
        redde FALSUM;
    }

    memcpy(destinatio, elementum, xar->magnitudo_elementi);
    redde VERUM;
}


/* ========================================================================
 * ADDITIO
 * ======================================================================== */

/* Xar Addere
 * "Addere ad finem"
 */
vacuum*
xar_addere (
    Xar* xar)
{
    XarLocatio  locatio;
           i32  index_novus;
            i8* basis;

    si (!xar)
    {
        redde NIHIL;
    }

    index_novus = xar->numerus_elementorum;

    /* Invenire ubi elementum novum ibit */
    si (!xar_locare(xar, index_novus, &locatio))
    {
        _refusio_segmentorum(xar);
        redde NIHIL;
    }

    /* Assecurare segmentum existit */
    si (!_segmentum(xar, locatio.index_segmenti))
    {
        si (!allocare_segmentum(xar, locatio.index_segmenti))
        {
            redde NIHIL;  /* Allocatio fracta */
        }
        /* Renovare locationem cum segmento novo */
        locatio.basis_segmenti = xar->segmenta[locatio.index_segmenti];
    }

    /* Incrementare numerum */
    xar->numerus_elementorum++;

    /* Reddere indicem ad elementum novum */
    basis = (i8*)locatio.basis_segmenti;
    redde basis
        + (locatio.offset_in_segmento * xar->magnitudo_elementi);
}

/* Xar Addere Multos
 * "Addere elementa multa - optimizatum pro operationibus magnis"
 */
i32
xar_addere_multos (
                Xar* xar,
    constans vacuum* elementa,
                i32  numerus)
{
    constans i8* src;
            i32  index_initialis;
            i32  index_finalis;
     XarLocatio  locatio;
            i32  i, j;
            i32  elementa_copiata;
            i32  residuum_segmenti;
             i8* destinatio_ptr;
            i32  ad_copiam;

    si (!xar || !elementa || numerus == ZEPHYRUM)
    {
        redde ZEPHYRUM;
    }

    src              = (constans i8*)elementa;
    index_initialis  = xar->numerus_elementorum;
    index_finalis    = index_initialis + numerus - I;

    /* Praeallocare omnia segmenta necessaria
	 */
    si (!xar_locare(xar, index_finalis, &locatio))
    {
        _refusio_segmentorum(xar);
        redde ZEPHYRUM;  /* Index nimis magnus */
    }

    /* Assecurare omnia segmenta ab initio usque ad finem allocata sunt */
    per (i = ZEPHYRUM; i <= locatio.index_segmenti; i++)
    {
        si (!_segmentum(xar, i))
        {
            si (!allocare_segmentum(xar, i))
            {
                i32 index_ultimus;

                /* Allocatio partialis - renovare numerum et reddere quantum habuimus */
                si (i == ZEPHYRUM) redde ZEPHYRUM;

                /* Computare quot elementa re vera addere possumus */
                index_ultimus = ZEPHYRUM;
                per (j = ZEPHYRUM; j < i; j++)
                {
                    index_ultimus += computare_magnitudinem_segmenti(xar,
                        j);
                }
                si (index_ultimus > index_initialis)
                {
                    numerus = index_ultimus - index_initialis;
                }
                alioquin
                {
                    redde ZEPHYRUM;
                }
                frange;
            }
        }
    }

    /* Renovare numerum primum */
    xar->numerus_elementorum = index_initialis + numerus;

    /* Nunc facere copias efficientes per segmentum
	 */
    xar_locare(xar, index_initialis, &locatio);
    i                 = ZEPHYRUM;
    elementa_copiata  = ZEPHYRUM;

    dum (i < numerus)
    {
        /* Computare quot elementa in segmento currenti cabent */
        residuum_segmenti = locatio.magnitudo_segmenti
            - locatio.offset_in_segmento;
        ad_copiam = (numerus - i < residuum_segmenti) ? (numerus
            - i) : residuum_segmenti;

        /* Obtinere indicem destinationis */
        destinatio_ptr = (i8*)xar->segmenta[locatio.index_segmenti];
        destinatio_ptr += locatio.offset_in_segmento * xar->magnitudo_elementi;

        /* Copiare blocum elementorum */
        memcpy(destinatio_ptr, src + (i * xar->magnitudo_elementi),
               ad_copiam * xar->magnitudo_elementi);

        i                 += ad_copiam;
        elementa_copiata  += ad_copiam;

        /* Movere ad segmentum proximum si necessarium */
        si (i < numerus)
        {
            locatio.index_segmenti++;
            locatio.offset_in_segmento = ZEPHYRUM;
            locatio.magnitudo_segmenti =
                computare_magnitudinem_segmenti(
                                            xar,
                                            locatio.index_segmenti);
        }
    }

    redde elementa_copiata;
}


/* ========================================================================
 * ITERATIO
 * ======================================================================== */

/* Xar Iterator Initium
 * "Implementatio iteratoris"
 */
XarIterator
xar_iterator_initium (
    constans Xar* xar)
{
    XarIterator iter = {ZEPHYRUM};

    iter.xar                 = xar;
    iter.index_currens       = ZEPHYRUM;
    iter.index_segmenti      = ZEPHYRUM;
    iter.offset_in_segmento  = ZEPHYRUM;

    si (xar && xar->numerus_segmentorum > ZEPHYRUM)
    {
        iter.basis_segmenti = xar->segmenta[ZEPHYRUM];
        iter.finis_segmenti = computare_magnitudinem_segmenti(xar,
            ZEPHYRUM);
    }

    redde iter;
}

/* Xar Iterator Proximum
 * "Obtinere elementum proximum"
 */
vacuum*
xar_iterator_proximum (
    XarIterator* iter)
{
    vacuum* elementum;
        i8* basis;

    si (   !iter || !iter->xar
        || iter->index_currens >= iter->xar->numerus_elementorum)
    {
        redde NIHIL;
    }

    /* Verificare si oportet movere ad segmentum proximum */
    si (iter->offset_in_segmento >= iter->finis_segmenti)
    {
        iter->index_segmenti++;
        iter->offset_in_segmento = ZEPHYRUM;

        si (iter->index_segmenti < iter->xar->numerus_segmentorum)
        {
            iter->basis_segmenti =
                iter->xar->segmenta[iter->index_segmenti];
            iter->finis_segmenti = computare_magnitudinem_segmenti(
                                        iter->xar,
                                        iter->index_segmenti);
        }
    }

    /* Obtinere elementum currens */
    basis = (i8*)iter->basis_segmenti;
    elementum = basis
        + (iter->offset_in_segmento * iter->xar->magnitudo_elementi);

    /* Promovere iteratorem */
    iter->index_currens++;
    iter->offset_in_segmento++;

    redde elementum;
}

/* Xar Iterator Finis */
b32
xar_iterator_finis (
    XarIterator* iter)
{
    redde !iter || !iter->xar
        || iter->index_currens >= iter->xar->numerus_elementorum;
}


/* ========================================================================
 * QUAESTIO
 * ======================================================================== */

/* Xar Invenire Index
 * "Quaestio linearis - reddere indicem"
 */
s32
xar_invenire_index (
       constans         Xar* xar,
       constans      vacuum* clavis,
              XarComparator  comparator)
{
       i32  i;
    vacuum* elementum;

    per (i = ZEPHYRUM; i < xar->numerus_elementorum; i++)
    {
        elementum = xar_obtinere(xar, i);
        si (elementum && comparator(clavis, elementum) == ZEPHYRUM)
        {
            redde (s32)i;
        }
    }

    redde -I;  /* Non inventus */
}

/* Xar Invenire
 * "Quaestio linearis - reddere indicem ad elementum"
 */
vacuum*
xar_invenire (
       constans         Xar* xar,
       constans      vacuum* clavis,
              XarComparator  comparator)
{
    s32 index;

    index = xar_invenire_index(xar, clavis, comparator);
    si (index < ZEPHYRUM)
    {
        redde NIHIL;
    }

    redde xar_obtinere(xar, (i32)index);
}

/* Xar Quaerere Binarie
 * "Quaestio binaria - assumit tabulam ordinatam"
 */
vacuum*
xar_quaerere_binarie (
       constans         Xar* xar,
       constans      vacuum* clavis,
              XarComparator  comparator)
{
        i32  sinister;
        i32  dexter;
        i32  medius;
     vacuum* elementum;
        s32  cmp;

    sinister  = ZEPHYRUM;
    dexter    = xar->numerus_elementorum - I;

    dum (sinister <= dexter)
    {
        medius = sinister + (dexter - sinister) / II;

        elementum = xar_obtinere(xar, medius);
        si (!elementum)
        {
            redde NIHIL;
        }

        cmp = comparator(clavis, elementum);

        si (cmp == ZEPHYRUM)
        {
            redde elementum;  /* Inventus! */
        }
        alioquin si (cmp < ZEPHYRUM)
        {
            si (medius == ZEPHYRUM) frange;
            dexter = medius - I;
        }
        alioquin
        {
            sinister = medius + I;
        }
    }

    redde NIHIL;  /* Non inventus */
}

/* Xar Quaerere Binarie Index
 * "Quaestio binaria - reddere indicem"
 */
s32
xar_quaerere_binarie_index (
       constans         Xar* xar,
       constans      vacuum* clavis,
              XarComparator  comparator)
{
        i32  sinister;
        i32  dexter;
        i32  medius;
     vacuum* elementum;
        s32  cmp;

    sinister  = ZEPHYRUM;
    dexter    = xar->numerus_elementorum - I;

    dum (sinister <= dexter)
    {
        medius = sinister + (dexter - sinister) / II;

        elementum = xar_obtinere(xar, medius);
        si (!elementum)
        {
            redde -I;
        }

        cmp = comparator(clavis, elementum);

        si (cmp == ZEPHYRUM)
        {
            redde (s32)medius;  /* Inventus! */
        }
        alioquin si (cmp < ZEPHYRUM)
        {
            si (medius == ZEPHYRUM) frange;
            dexter = medius - I;
        }
        alioquin
        {
            sinister = medius + I;
        }
    }

    redde -I;  /* Non inventus */
}


/* ========================================================================
 * UTILITAS
 * ======================================================================== */

/* Xar Numerus */
i32
xar_numerus (
    constans Xar* xar)
{
    redde xar ? xar->numerus_elementorum : ZEPHYRUM;
}

/* Xar Capacitas */
i32
xar_capacitas (
    constans Xar* xar)
{
    redde xar ? xar->capacitas_totalis : ZEPHYRUM;
}

/* Xar Vacuum Est */
b32
xar_vacuum_est (
    constans Xar* xar)
{
    redde !xar || xar->numerus_elementorum == ZEPHYRUM;
}

/* Xar Vacare */
vacuum
xar_vacare (
    Xar* xar)
{
    si (xar)
    {
        xar->numerus_elementorum = ZEPHYRUM;
        /* Nota: segmenta manent allocata cum piscina */
    }
}

/* Xar Truncare */
vacuum
xar_truncare (
    Xar* xar,
    i32  numerus_novus)
{
    si (xar && numerus_novus < xar->numerus_elementorum)
    {
        xar->numerus_elementorum = numerus_novus;
    }
}

/* Xar Copiare Ad Tabulam */
i32
xar_copiare_ad_tabulam (
    constans Xar* xar,
          vacuum* destinatio,
             i32  initium,
             i32  numerus)
{
        i8* destinatio_bytes;
       i32  i;
    vacuum* src;

    destinatio_bytes = (i8*)destinatio;

    per (i = ZEPHYRUM; i < numerus; i++)
    {
        src = xar_obtinere(xar, initium + i);
        si (!src)
        {
            redde i;  /* Reddere numerum copiatum cum successu */
        }
        memcpy(
            destinatio_bytes + (i * xar->magnitudo_elementi),
            src,
            xar->magnitudo_elementi);
    }

    redde numerus;
}

/* Xar Status Imprimere
 * "Imprimere statisticas pro depuratione"
 */
vacuum
xar_status_imprimere (
    constans Xar* xar)
{
    i32 i;
    i32 mensura;
    i32 usus;
    i32 allocatus;

    si (!xar)
    {
        imprimere("Xar: NIHIL\n");
        redde;
    }

    imprimere("Xar Status (tabula %u segmentorum):\n",
        xar->segmenta_maxima);
    imprimere("  Numerus elementorum: %u\n", xar->numerus_elementorum);
    imprimere("  Magnitudo elementi: %u bytes\n",
        xar->magnitudo_elementi);
    imprimere("  Capacitas totalis: %u\n", xar->capacitas_totalis);
    imprimere("  Numerus segmentorum: %u\n", xar->numerus_segmentorum);

    imprimere("\n  Segmenta:\n");
    allocatus = ZEPHYRUM;
    per (i = ZEPHYRUM; i < xar->numerus_segmentorum; i++)
    {
        mensura = computare_magnitudinem_segmenti(xar, i);
        imprimere("    [%u]: %u elementa (%u bytes) - %s\n",
                  i, mensura, mensura * xar->magnitudo_elementi,
                  xar->segmenta[i] ? "ALLOCATUS" : "NULLUS");

        si (xar->segmenta[i])
        {
            allocatus += mensura;
        }
    }

    /* Computare usum */
    usus = ZEPHYRUM;
    per (i = ZEPHYRUM; i < xar->numerus_segmentorum
        && usus < xar->numerus_elementorum; i++)
    {
        mensura = computare_magnitudinem_segmenti(xar, i);
        usus += (xar->numerus_elementorum - usus > mensura) ?
                mensura : (xar->numerus_elementorum - usus);
    }

    imprimere("\n  Usus memoriae:\n");
    imprimere("    Allocatus: %u elementa (%u bytes)\n",
              allocatus,
              allocatus * xar->magnitudo_elementi);
    imprimere("    Usus: %u elementa (%u bytes)\n",
              usus,
              usus * xar->magnitudo_elementi);
    imprimere("    Utilitas: %.1f%%\n",
              allocatus > ZEPHYRUM ? (100.0 * usus / allocatus) : 0.0);
}


/* ========================================================================
 * REMOTIO
 * ======================================================================== */

/* Xar Removere Ultimum
 * "Removere ultimum - O(1)"
 */
b32
xar_removere_ultimum (
    Xar* xar)
{
    si (!xar || xar->numerus_elementorum == ZEPHYRUM)
    {
        redde FALSUM;
    }

    xar->numerus_elementorum--;
    redde VERUM;
}

/* Xar Removere Cum Ultimo
 * "Swap-remove - O(1)"
 */
b32
xar_removere_cum_ultimo (
    Xar* xar,
    i32  index)
{
    vacuum* elementum_ad_remotionem;
    vacuum* elementum_ultimum;
       i32  index_ultimus;

    si (!xar || xar->numerus_elementorum == ZEPHYRUM)
    {
        redde FALSUM;
    }

    si (index >= xar->numerus_elementorum)
    {
        redde FALSUM;
    }

    index_ultimus = xar->numerus_elementorum - I;

    /* Si index est ultimus, simpliciter removere */
    si (index == index_ultimus)
    {
        xar->numerus_elementorum--;
        redde VERUM;
    }

    /* Mutare cum ultimo et removere ultimum */
    elementum_ad_remotionem  = xar_obtinere(xar, index);
    elementum_ultimum        = xar_obtinere(xar, index_ultimus);

    si (!elementum_ad_remotionem || !elementum_ultimum)
    {
        redde FALSUM;
    }

    /* Copiare ultimum ad positionem remotionis */
    memcpy(elementum_ad_remotionem, elementum_ultimum,
        xar->magnitudo_elementi);

    /* Decrementare numerum */
    xar->numerus_elementorum--;

    redde VERUM;
}

/* Xar Tollere
 * "Pop ultimum elementum"
 */
b32
xar_tollere (
        Xar* xar,
     vacuum* destinatio)
{
    vacuum* ultimum;
       i32  index_ultimus;

    si (!xar || !destinatio || xar->numerus_elementorum == ZEPHYRUM)
    {
        redde FALSUM;
    }

    index_ultimus  = xar->numerus_elementorum - I;
    ultimum        = xar_obtinere(xar, index_ultimus);

    si (!ultimum)
    {
        redde FALSUM;
    }

    /* Copiare ad destinationem */
    memcpy(destinatio, ultimum, xar->magnitudo_elementi);

    /* Removere ultimum */
    xar->numerus_elementorum--;

    redde VERUM;
}


/* ========================================================================
 * ORDINATIO ET MANIPULATIO
 * ======================================================================== */

/* Xar Mutare
 * "Mutare duo elementa"
 */
b32
xar_mutare (
    Xar* xar,
    i32  index_a,
    i32  index_b)
{
    vacuum* elem_a;
    vacuum* elem_b;
        i8  temporalis[CCLVI];  /* Buffer temporalis pro swap */
        i8* temp_heap;

    si (!xar)
    {
        redde FALSUM;
    }

    si (   index_a >= xar->numerus_elementorum

        || index_b >= xar->numerus_elementorum)
    {
        redde FALSUM;
    }

    /* Si idem index, nihil agendum */
    si (index_a == index_b)
    {
        redde VERUM;
    }

    elem_a = xar_obtinere(xar, index_a);
    elem_b = xar_obtinere(xar, index_b);

    si (!elem_a || !elem_b)
    {
        redde FALSUM;
    }

    /* Mutare usans buffer temporalem */
    si (xar->magnitudo_elementi <= CCLVI)
    {
        /* Usare buffer in stack */
        memcpy(temporalis, elem_a, xar->magnitudo_elementi);
        memcpy(elem_a, elem_b, xar->magnitudo_elementi);
        memcpy(elem_b, temporalis, xar->magnitudo_elementi);
    }
    alioquin
    {
        /* Allocare in heap pro elementis magnis */
        temp_heap = (i8*)piscina_allocare(xar->piscina,
            xar->magnitudo_elementi);
        si (!temp_heap)
        {
            redde FALSUM;
        }
        memcpy(temp_heap, elem_a, xar->magnitudo_elementi);
        memcpy(elem_a, elem_b, xar->magnitudo_elementi);
        memcpy(elem_b, temp_heap, xar->magnitudo_elementi);
        /* Nota: temp_heap liberabitur cum piscina */
    }

    redde VERUM;
}

/* Xar Invertere
 * "Invertere ordinem in loco"
 */
vacuum
xar_invertere (
    Xar* xar)
{
    i32 sinister;
    i32 dexter;

    si (!xar || xar->numerus_elementorum <= I)
    {
        redde;
    }

    sinister  = ZEPHYRUM;
    dexter    = xar->numerus_elementorum - I;

    dum (sinister < dexter)
    {
        xar_mutare(xar, sinister, dexter);
        sinister++;
        dexter--;
    }
}

/* Elementa duo permutare per buffer acervi, frustis CCLVI
 * octetorum: nulla allocatio, quaevis magnitudo elementi */
interior vacuum
_elementa_permutare (
                i8* a,
                i8* b,
    memoriae_index  mensura)
{
                i8 temporalis[CCLVI];
    memoriae_index frustum;

    dum (mensura > ZEPHYRUM)
    {
        frustum = (mensura < CCLVI) ? mensura : CCLVI;
        memcpy(temporalis, a, frustum);
        memcpy(a, b, frustum);
        memcpy(b, temporalis, frustum);
        a        += frustum;
        b        += frustum;
        mensura  -= frustum;
    }
}

/* Fusio cursuum [initium, medium) et [medium, finis) fontis in
 * destinationem. STABILIS: dexter praecedit solum si STRICTE minor */
interior vacuum
_cursus_fundere (
     constans i8* fons,
              i8* destinatio,
             i32  initium,
             i32  medium,
             i32  finis,
  memoriae_index  mensura,
   XarComparator  comparator)
{
    i32 sinister;
    i32 dexter;
    i32 k;

    sinister  = initium;
    dexter    = medium;
    per (k = initium; k < finis; k++)
    {
        si (   dexter < finis
            && (   sinister >= medium
                || comparator(fons + (memoriae_index)dexter * mensura,
                       fons + (memoriae_index)sinister * mensura)
                   < ZEPHYRUM))
        {
            memcpy(destinatio + (memoriae_index)k * mensura,
                fons + (memoriae_index)dexter * mensura, mensura);
            dexter++;
        }
        alioquin
        {
            memcpy(destinatio + (memoriae_index)k * mensura,
                fons + (memoriae_index)sinister * mensura, mensura);
            sinister++;
        }
    }
}

/* Insertio stabilis in loco - via sine scriptura (piscina certae
 * magnitudinis plena): O(n^2), nulla allocatio */
interior vacuum
_ordinare_inserendo (
              Xar* xar,
    XarComparator  comparator)
{
    i32 i;
    i32 j;

    per (i = I; i < xar->numerus_elementorum; i++)
    {
        per (j = i;
             j > ZEPHYRUM
                 && comparator(xar_obtinere(xar, j),
                        xar_obtinere(xar, j - I)) < ZEPHYRUM;
             j--)
        {
            _elementa_permutare((i8*)xar_obtinere(xar, j),
                (i8*)xar_obtinere(xar, j - I),
                (memoriae_index)xar->magnitudo_elementi);
        }
    }
}

/* Xar Ordinare
 * "Ordinare in loco: fusio stabilis, O(n log n)"
 *
 * Olim selectio O(n^2) (et NON stabilis, quamvis ita dicta): fabrica
 * (parcum …AR15) photographiam arboris (~XX M elementa) ~VIII s per
 * ordinationem ordinabat. Elementa in scripturam contiguam exscribuntur
 * (2n elementa ex piscina tabulae, notatione reddita), cursibus I, II,
 * IV... fusa, deinde in segmenta reddita.
 */
vacuum
xar_ordinare (
              Xar* xar,
    XarComparator  comparator)
{
    PiscinaNotatio  notatio;
    memoriae_index  mensura;
    memoriae_index  totum;
                i8* fons;
                i8* destinatio;
                i8* commutandum;
               i32  numerus;
               i32  latitudo;
               i32  initium;
               i32  medium;
               i32  finis;
               i32  i;

    si (!xar || !comparator || xar->numerus_elementorum <= I)
    {
        redde;
    }
    numerus  = xar->numerus_elementorum;
    mensura  = (memoriae_index)xar->magnitudo_elementi;
    totum    = (memoriae_index)numerus * mensura;
    notatio  = piscina_notare(xar->piscina);
    fons     = (i8*)piscina_conari_allocare_ordinatum(xar->piscina,
        totum, XVI);
    destinatio = (fons != NIHIL)
        ? (i8*)piscina_conari_allocare_ordinatum(xar->piscina, totum,
              XVI)
        : NIHIL;
    si (destinatio == NIHIL)
    {
        piscina_reficere(xar->piscina, notatio);
        _ordinare_inserendo(xar, comparator);
        redde;
    }

    per (i = ZEPHYRUM; i < numerus; i++)
    {
        memcpy(fons + (memoriae_index)i * mensura, xar_obtinere(xar, i),
            mensura);
    }
    per (latitudo = I; latitudo < numerus; latitudo *= II)
    {
        per (initium = ZEPHYRUM; initium < numerus;
             initium += II * latitudo)
        {
            medium = (latitudo < numerus - initium)
                ? initium + latitudo : numerus;
            finis  = (II * latitudo < numerus - initium)
                ? initium + II * latitudo : numerus;
            _cursus_fundere(fons, destinatio, initium, medium, finis,
                mensura, comparator);
        }
        commutandum  = fons;
        fons         = destinatio;
        destinatio   = commutandum;
    }
    per (i = ZEPHYRUM; i < numerus; i++)
    {
        memcpy(xar_obtinere(xar, i), fons + (memoriae_index)i * mensura,
            mensura);
    }
    piscina_reficere(xar->piscina, notatio);
}

/* Xar Continet
 * "Verificare si elementum exsistit"
 */
b32
xar_continet (
       constans         Xar* xar,
       constans      vacuum* clavis,
              XarComparator  comparator)
{
    redde xar_invenire_index(xar, clavis, comparator) >= ZEPHYRUM;
}
#undef _bitum_summum
#undef _creare
#undef _cursus_fundere
#undef _elementa_permutare
#undef _ordinare_inserendo
#undef _refusio_segmentorum
#undef _segmentum
#undef _tabulam_crescere
#undef allocare_segmentum
#undef computare_magnitudinem_segmenti
#undef XAR_BITUM_SUMMUM
#undef XAR_FACTOR_DUPLICANDI
#undef xar_locare
#undef XarLocatio
/* lib/magnus.c: statica per plagulam renominata */
#define _absolutum_s64 _absolutum_s64_magnus
#define _alternae_aperire _alternae_aperire_magnus
#define _alternae_claudere _alternae_claudere_magnus
#define _alternae_illic _alternae_illic_magnus
#define _alternae_vertere _alternae_vertere_magnus
#define _apex_alternarum _apex_alternarum_magnus
#define _apex_notare _apex_notare_magnus
#define _aspectus _aspectus_magnus
#define _ex_moduli_propriis _ex_moduli_propriis_magnus
#define _ex_signo_et_modulo _ex_signo_et_modulo_magnus
#define _longitudo_membrorum _longitudo_membrorum_magnus
#define _longitudo_vera _longitudo_vera_magnus
#define _membra_nova _membra_nova_magnus
#define _moduli_adde _moduli_adde_magnus
#define _moduli_compara _moduli_compara_magnus
#define _moduli_divide _moduli_divide_magnus
#define _moduli_divide_parvo _moduli_divide_parvo_magnus
#define _moduli_multiplica _moduli_multiplica_magnus
#define _moduli_subtrahe _moduli_subtrahe_magnus
#define _parvus _parvus_magnus
#define _per_alternas _per_alternas_magnus
#define _signum_membrorum _signum_membrorum_magnus
#define _summa_signata _summa_signata_magnus
#define _transcribere _transcribere_magnus
#define MagnusAlternae MagnusAlternae_magnus
#line 1 "lib/magnus.c"
/* magnus.c - Integri magni exacti
 *
 * Moduli (valores absoluti) in membris XXXII bitorum insignatis,
 * ordine parvo primum; producta et portationes in i64 insignato, ubi
 * omnis gradus exactus est: (2^32 - 1)^2 + 2(2^32 - 1) = 2^64 - 1.
 * Arithmetica insignata in membris ubique (C definit circumvolutionem
 * insignatam; exundatio signata indefinita est). Via celeris in s64
 * limites ANTE operationem probat, numquam post. Divisio: Knuth,
 * algorithmus D (TAOCP II, 4.3.1). Nulli fluitantes.
 * Vide lib/magnus.worklog.md.
 */


#define MAGNUS_S64_SUMMUS       ((s64)0x7FFFFFFFFFFFFFFFLL)
#define MAGNUS_S64_IMUS         (-MAGNUS_S64_SUMMUS - I)
#define MAGNUS_LIMES_NEGATIVUS  0x8000000000000000ULL   /* |S64_IMUS| */
#define MAGNUS_BASIS            0x100000000ULL           /* 2^32 */
#define MAGNUS_FRUSTUM          1000000000U              /* 10^9 */
#define MAGNUS_FACTOR_PARVUS    0x7FFFFFFFLL             /* 2^31 - 1 */


/* ==================================================
 * Auxilia: creatio canonica
 * ================================================== */

/* FORMA XVI OCTETORUM (budget B1 D1, 2026-10-28): membra != NIHIL ->
 * parvus = signum x longitudo (ut _mp_size GMP). Magnus olim XXIV
 * octeti: in arm64 structura > XVI octetis per memoriam transit et
 * redditur, ergo omnis copia valoris = memcpy, quod ASan in vocationem
 * __asan_memcpy vertit (~35% probationis cellae sub venenum). XVI
 * octeti per registra x0/x1 transeunt - nulla copia. */
interior s32
_signum_membrorum (
    Magnus a)
{
    redde (a.parvus < ZEPHYRUM) ? -I : I;
}

interior i32
_longitudo_membrorum (
    Magnus a)
{
    redde (i32)((a.parvus < ZEPHYRUM) ? -a.parvus : a.parvus);
}

interior Magnus
_parvus (
    s64 valor)
{
    Magnus a;

    a.parvus = valor;
    a.membra = NIHIL;
    redde a;
}

/* |valor| sine exundatione: -(valor + 1) semper capit */
interior i64
_absolutum_s64 (
    s64 valor)
{
    si (valor < ZEPHYRUM)
    {
        redde (i64)(-(valor + I)) + 1ULL;
    }
    redde (i64)valor;
}

interior i32*
_membra_nova (
    Piscina* piscina,
        i32  numerus)
{
    i32* membra;
    i32  k;

    membra = (i32*)piscina_allocare_ordinatum(piscina,
        (memoriae_index)numerus * magnitudo(i32), magnitudo(i32));
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        membra[k] = ZEPHYRUM;
    }
    redde membra;
}

/* longitudo sine membris summis nullis */
interior i32
_longitudo_vera (
    constans i32* moduli,
             i32  longitudo)
{
    dum (longitudo > ZEPHYRUM && moduli[longitudo - I] == ZEPHYRUM)
    {
        longitudo--;
    }
    redde longitudo;
}

/* valor ex signo et modulo i64; piscina tantum si non capit */
interior Magnus
_ex_signo_et_modulo (
         s32  signum,
         i64  modulus,
    Piscina*  piscina)
{
    Magnus a;

    si (modulus == ZEPHYRUM)
    {
        redde _parvus(ZEPHYRUM);
    }
    si (signum > ZEPHYRUM && modulus <= (i64)MAGNUS_S64_SUMMUS)
    {
        redde _parvus((s64)modulus);
    }
    si (signum < ZEPHYRUM && modulus <= MAGNUS_LIMES_NEGATIVUS)
    {
        redde _parvus(-(s64)(modulus - 1ULL) - I);
    }
    a.parvus            = (s64)signum * (s64)II;
    a.membra            = _membra_nova(piscina, II);
    a.membra[ZEPHYRUM]  = (i32)modulus;
    a.membra[I]         = (i32)(modulus >> XXXII);
    redde a;
}

/* forma canonica ex membris PROPRIIS (ex piscina aut membris
 * immutabilibus alius valoris): numquam alveum temporarium recipit,
 * nisi valor certe in s64 capit */
interior Magnus
_ex_moduli_propriis (
    s32  signum,
    i32* moduli,
    i32  longitudo)
{
    Magnus a;

    longitudo = _longitudo_vera(moduli, longitudo);
    si (longitudo == ZEPHYRUM)
    {
        redde _parvus(ZEPHYRUM);
    }
    si (longitudo <= II)
    {
        i64 modulus = (i64)moduli[ZEPHYRUM];

        si (longitudo == II)
        {
            modulus |= (i64)moduli[I] << XXXII;
        }
        si (signum > ZEPHYRUM && modulus <= (i64)MAGNUS_S64_SUMMUS)
        {
            redde _parvus((s64)modulus);
        }
        si (signum < ZEPHYRUM && modulus <= MAGNUS_LIMES_NEGATIVUS)
        {
            redde _parvus(-(s64)(modulus - 1ULL) - I);
        }
    }
    a.parvus = (s64)signum * (s64)longitudo;
    a.membra = moduli;
    redde a;
}

/* aspectus moduli: parvi in alveum II membrorum explicantur */
interior vacuum
_aspectus (
             Magnus   a,
                i32*  alveus,
    constans    i32** moduli,
                i32*  longitudo,
                s32*  signum)
{
    si (a.membra == NIHIL)
    {
        i64 modulus = _absolutum_s64(a.parvus);

        alveus[ZEPHYRUM] = (i32)modulus;
        alveus[I] = (i32)(modulus >> XXXII);
        *moduli = alveus;
        *longitudo = _longitudo_vera(alveus, II);
        *signum = (a.parvus > ZEPHYRUM) - (a.parvus < ZEPHYRUM);
    }
    alioquin
    {
        *moduli     = a.membra;
        *longitudo  = _longitudo_membrorum(a);
        *signum     = _signum_membrorum(a);
    }
}


/* ==================================================
 * Auxilia: arithmetica modulorum
 * ================================================== */

/* -1, 0, +1 */
interior s32
_moduli_compara (
    constans i32* a,
             i32  la,
    constans i32* b,
             i32  lb)
{
    s32 k;

    si (la != lb)
    {
        redde (la < lb) ? -I : I;
    }
    per (k = (s32)la - I; k >= ZEPHYRUM; k--)
    {
        si (a[k] != b[k])
        {
            redde (a[k] < b[k]) ? -I : I;
        }
    }
    redde ZEPHYRUM;
}

/* exitus longitudinis max(la, lb) + 1 */
interior vacuum
_moduli_adde (
    constans i32* a,
             i32  la,
    constans i32* b,
             i32  lb,
             i32* exitus)
{
    i64 portans          = ZEPHYRUM;
    i32 summa_longitudo  = (la > lb) ? la : lb;
    i32 k;

    per (k = ZEPHYRUM; k < summa_longitudo; k++)
    {
        i64 t = portans;

        si (k < la) t += a[k];
        si (k < lb) t += b[k];
        exitus[k]  = (i32)t;
        portans    = t >> XXXII;
    }
    exitus[summa_longitudo] = (i32)portans;
}

/* a >= b; exitus longitudinis la */
interior vacuum
_moduli_subtrahe (
    constans i32* a,
             i32  la,
    constans i32* b,
             i32  lb,
             i32* exitus)
{
    i64 mutuum = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < la; k++)
    {
        i64 d = (i64)a[k] - mutuum;

        si (k < lb) d -= b[k];
        exitus[k]  = (i32)d;
        mutuum     = d >> LXIII;   /* circumvolutio: bit summum */
    }
}

/* exitus nullus, longitudinis la + lb */
interior vacuum
_moduli_multiplica (
    constans i32* a,
             i32  la,
    constans i32* b,
             i32  lb,
             i32* exitus)
{
    i32 k;
    i32 j;

    per (k = ZEPHYRUM; k < la; k++)
    {
        i64 portans = ZEPHYRUM;

        per (j = ZEPHYRUM; j < lb; j++)
        {
            i64 t = (i64)a[k] * b[j] + exitus[k + j] + portans;

            exitus[k + j]  = (i32)t;
            portans        = t >> XXXII;
        }
        exitus[k + lb] = (i32)portans;
    }
}

/* quotiens in exitum (idem ac a licet); residuum redditur */
interior i32
_moduli_divide_parvo (
    constans i32* a,
             i32  la,
             i32  divisor,
             i32* exitus)
{
    i64 residuum = ZEPHYRUM;
    s32 k;

    per (k = (s32)la - I; k >= ZEPHYRUM; k--)
    {
        i64 numerus = (residuum << XXXII) | a[k];

        exitus[k]  = (i32)(numerus / divisor);
        residuum   = numerus % divisor;
    }
    redde (i32)residuum;
}

/* Knuth D: u (lu membra) / v (lv >= 2 membra), lu >= lv, v summum
 * non nullum. quotiens: lu - lv + 1 membra; residuum: lv membra. */
interior vacuum
_moduli_divide (
    constans i32* u,
             i32  lu,
    constans i32* v,
             i32  lv,
             i32* quotiens,
             i32* residuum,
         Piscina* piscina)
{
    i32* un  = _membra_nova(piscina, lu + I);
    i32* vn  = _membra_nova(piscina, lv);
    i32  s   = ZEPHYRUM;
    i32  summum;
    s32  j;
    i32  k;

    /* D1: normalizatio - divisor summum bit habeat */
    summum = v[lv - I];
    dum (!(summum & 0x80000000U))
    {
        summum <<= I;
        s++;
    }
    per (k = lv - I; k > ZEPHYRUM; k--)
    {
        vn[k] = (i32)((((i64)v[k] << XXXII) | v[k - I]) >> (XXXII - s));
    }
    vn[ZEPHYRUM]  = v[ZEPHYRUM] << s;
    un[lu]        = (i32)((i64)u[lu - I] >> (XXXII - s));
    per (k = lu - I; k > ZEPHYRUM; k--)
    {
        un[k] = (i32)((((i64)u[k] << XXXII) | u[k - I]) >> (XXXII - s));
    }
    un[ZEPHYRUM] = u[ZEPHYRUM] << s;

    per (j = (s32)(lu - lv); j >= ZEPHYRUM; j--)
    {
        i64 numerus;
        i64 aestimatio;
        i64 reliquum;
        i64 portans  = ZEPHYRUM;
        i64 mutuum   = ZEPHYRUM;
        i64 d;
        i32 jj = (i32)j;

        /* D3: aestimatio quotientis ex duobus membris summis */
        numerus     = ((i64)un[jj + lv] << XXXII) | un[jj + lv - I];
        aestimatio  = numerus / vn[lv - I];
        reliquum    = numerus - aestimatio * vn[lv - I];
        dum (   aestimatio >= MAGNUS_BASIS
             || aestimatio * vn[lv - II]
            > ((reliquum << XXXII) | un[jj + lv - II]))
        {
            aestimatio--;
            reliquum += vn[lv - I];
            si (reliquum >= MAGNUS_BASIS)
            {
                frange;
            }
        }

        /* D4: multiplica et subtrahe */
        per (k = ZEPHYRUM; k < lv; k++)
        {
            i64 p = aestimatio * vn[k] + portans;

            portans     = p >> XXXII;
            d           = (i64)un[k + jj] - (i32)p - mutuum;
            un[k + jj]  = (i32)d;
            mutuum      = d >> LXIII;
        }
        d            = (i64)un[jj + lv] - portans - mutuum;
        un[jj + lv]  = (i32)d;

        /* D6: aestimatio uno nimia (rarissime) - adde retro */
        si (d >> LXIII)
        {
            aestimatio--;
            portans = ZEPHYRUM;
            per (k = ZEPHYRUM; k < lv; k++)
            {
                i64 t = (i64)un[k + jj] + vn[k] + portans;

                un[k + jj]  = (i32)t;
                portans     = t >> XXXII;
            }
            /* portatio ultima neglegitur (Knuth D6): un[jj + lv]
             * post hunc gradum non legitur */
        }
        quotiens[jj] = (i32)aestimatio;
    }

    /* D8: denormalizatio residui */
    per (k = ZEPHYRUM; k + I < lv; k++)
    {
        residuum[k] = (i32)((((i64)un[k + I] << XXXII) | un[k]) >> s);
    }
    residuum[lv - I] = un[lv - I] >> s;
}


/* ==================================================
 * Creatio et conversio
 * ================================================== */

Magnus
magnus_ex_s64 (
    s64 valor)
{
    redde _parvus(valor);
}

b32
magnus_ad_s64 (
    Magnus  a,
       s64* exitus)
{
    si (a.membra != NIHIL)
    {
        redde FALSUM;
    }
    si (exitus)
    {
        *exitus = a.parvus;
    }
    redde VERUM;
}

b32
magnus_ex_chorda (
      chorda  textus,
     Piscina* piscina,
      Magnus* exitus)
{
    i32  positus  = ZEPHYRUM;
    s32  signum   = I;
    i32  numerus_digitorum;
    i32  frustum;
    i32  longitudo = ZEPHYRUM;
    i32* moduli;
    i32  k;

    si (textus.mensura == ZEPHYRUM || textus.datum == NIHIL)
    {
        redde FALSUM;
    }
    si (textus.datum[ZEPHYRUM] == '-')
    {
        signum   = -I;
        positus  = I;
    }
    si (positus == textus.mensura)
    {
        redde FALSUM;
    }
    per (k = positus; k < textus.mensura; k++)
    {
        si (textus.datum[k] < '0' || textus.datum[k] > '9')
        {
            redde FALSUM;
        }
    }

    numerus_digitorum = textus.mensura - positus;
    moduli = _membra_nova(piscina, numerus_digitorum / IX + II);

    /* frusta IX digitorum a sinistra; primum frustum residuum */
    frustum = numerus_digitorum % IX;
    si (frustum == ZEPHYRUM)
    {
        frustum = IX;
    }
    dum (positus < textus.mensura)
    {
        i32 valor          = ZEPHYRUM;
        i32 multiplicator  = I;
        i64 portans;
        i32 m;

        per (m = ZEPHYRUM; m < frustum; m++)
        {
            valor = valor * X + (i32)(textus.datum[positus + m]
                - '0');
            multiplicator *= X;
        }
        positus += frustum;
        frustum = IX;

        /* moduli = moduli * multiplicator + valor */
        portans = valor;
        per (m = ZEPHYRUM; m < longitudo; m++)
        {
            i64 t = (i64)moduli[m] * multiplicator + portans;

            moduli[m]  = (i32)t;
            portans    = t >> XXXII;
        }
        si (portans)
        {
            moduli[longitudo++] = (i32)portans;
        }
    }

    *exitus = _ex_moduli_propriis(signum, moduli, longitudo);
    redde VERUM;
}

chorda
magnus_ad_chordam (
      Magnus  a,
     Piscina* piscina)
{
               i32  alveus[II];
    constans   i32* moduli;
               i32  longitudo;
               s32  signum;
               i32* opus;
               i32* frusta;
               i32  numerus_frustorum = ZEPHYRUM;
                i8* litterae;
               i32  positus = ZEPHYRUM;
               i32  k;

    _aspectus(a, alveus, &moduli, &longitudo, &signum);
    si (longitudo == ZEPHYRUM)
    {
        litterae            = (i8*)piscina_allocare(piscina, I);
        litterae[ZEPHYRUM]  = '0';
        redde chorda_ex_buffer(litterae, I);
    }

    /* frusta 10^9 a dextra, divisione parva repetita */
    opus    = _membra_nova(piscina, longitudo);
    frusta  = _membra_nova(piscina, longitudo * II + II);
    per (k = ZEPHYRUM; k < longitudo; k++)
    {
        opus[k] = moduli[k];
    }
    dum (longitudo > ZEPHYRUM)
    {
        frusta[numerus_frustorum++] =
            _moduli_divide_parvo(opus, longitudo, MAGNUS_FRUSTUM, opus);
        longitudo = _longitudo_vera(opus, longitudo);
    }

    /* IX digiti per frustum 10^9; signum unum */
    litterae = (i8*)piscina_allocare(piscina,
        (memoriae_index)numerus_frustorum * IX + II);
    si (signum < ZEPHYRUM)
    {
        litterae[positus++] = '-';
    }
    {
         i8 digiti[X];
        i32 numerus  = ZEPHYRUM;
        i32 summum   = frusta[numerus_frustorum - I];

        dum (summum > ZEPHYRUM)
        {
            digiti[numerus++]  = (i8)('0' + summum % X);
            summum             /= X;
        }
        dum (numerus > ZEPHYRUM)
        {
            litterae[positus++] = digiti[--numerus];
        }
    }
    per (k = numerus_frustorum - I; k > ZEPHYRUM; k--)
    {
        i32 frustum = frusta[k - I];
        s32 m;

        per (m = VIII; m >= ZEPHYRUM; m--)
        {
            litterae[positus + (i32)m]  = (i8)('0' + frustum % X);
            frustum                     /= X;
        }
        positus += IX;
    }
    redde chorda_ex_buffer(litterae, positus);
}


/* ==================================================
 * Inspectio
 * ================================================== */

s32
magnus_signum (
    Magnus a)
{
    si (a.membra != NIHIL)
    {
        redde _signum_membrorum(a);
    }
    redde (a.parvus > ZEPHYRUM) - (a.parvus < ZEPHYRUM);
}

s32
magnus_compara (
    Magnus a,
    Magnus b)
{
               i32  alveus_a[II];
               i32  alveus_b[II];
    constans   i32* ma;
    constans   i32* mb;
               i32  la;
               i32  lb;
               s32  sa;
               s32  sb;
               s32  ordo;

    si (a.membra == NIHIL && b.membra == NIHIL)
    {
        redde (a.parvus > b.parvus) - (a.parvus < b.parvus);
    }
    _aspectus(a, alveus_a, &ma, &la, &sa);
    _aspectus(b, alveus_b, &mb, &lb, &sb);
    si (sa != sb)
    {
        redde (sa < sb) ? -I : I;
    }
    ordo = _moduli_compara(ma, la, mb, lb);
    redde (sa >= ZEPHYRUM) ? ordo : -ordo;
}

b32
magnus_aequalis (
    Magnus a,
    Magnus b)
{
    redde magnus_compara(a, b) == ZEPHYRUM;
}


/* ==================================================
 * Arithmetica
 * ================================================== */

Magnus
magnus_nega (
      Magnus  a,
    Piscina*  piscina)
{
    si (a.membra == NIHIL)
    {
        si (a.parvus != MAGNUS_S64_IMUS)
        {
            redde _parvus(-a.parvus);
        }
        redde _ex_signo_et_modulo(I, MAGNUS_LIMES_NEGATIVUS, piscina);
    }
    /* membra partita: +2^63 negatum in s64 capit */
    redde _ex_moduli_propriis(-_signum_membrorum(a), a.membra,
        _longitudo_membrorum(a));
}

Magnus
magnus_absolutum (
      Magnus  a,
     Piscina* piscina)
{
    si (magnus_signum(a) >= ZEPHYRUM)
    {
        redde a;
    }
    redde magnus_nega(a, piscina);
}

/* summa signata modulorum; semper in membra nova */
interior Magnus
_summa_signata (
             Magnus  a,
             Magnus  b,
                s32  flexio_b,
            Piscina* piscina)
{
               i32  alveus_a[II];
               i32  alveus_b[II];
    constans   i32* ma;
    constans   i32* mb;
               i32  la;
               i32  lb;
               s32  sa;
               s32  sb;
               i32* exitus;

    _aspectus(a, alveus_a, &ma, &la, &sa);
    _aspectus(b, alveus_b, &mb, &lb, &sb);
    sb *= flexio_b;

    si (sa == ZEPHYRUM || sb == ZEPHYRUM || sa == sb)
    {
        i32 longitudo = ((la > lb) ? la : lb) + I;

        exitus = _membra_nova(piscina, longitudo);
        _moduli_adde(ma, la, mb, lb, exitus);
        redde _ex_moduli_propriis((sa != ZEPHYRUM) ? sa : sb,
            exitus, longitudo);
    }
    si (_moduli_compara(ma, la, mb, lb) >= ZEPHYRUM)
    {
        exitus = _membra_nova(piscina, la);
        _moduli_subtrahe(ma, la, mb, lb, exitus);
        redde _ex_moduli_propriis(sa, exitus, la);
    }
    exitus = _membra_nova(piscina, lb);
    _moduli_subtrahe(mb, lb, ma, la, exitus);
    redde _ex_moduli_propriis(sb, exitus, lb);
}

Magnus
magnus_adde (
      Magnus  a,
      Magnus  b,
    Piscina*  piscina)
{
    si (a.membra == NIHIL && b.membra == NIHIL)
    {
        s64 x = a.parvus;
        s64 y = b.parvus;

        si (!((y > ZEPHYRUM && x > MAGNUS_S64_SUMMUS - y)
            || (y < ZEPHYRUM && x < MAGNUS_S64_IMUS - y)))
        {
            redde _parvus(x + y);
        }
    }
    redde _summa_signata(a, b, I, piscina);
}

Magnus
magnus_subtrahe (
      Magnus  a,
      Magnus  b,
    Piscina*  piscina)
{
    si (a.membra == NIHIL && b.membra == NIHIL)
    {
        s64 x = a.parvus;
        s64 y = b.parvus;

        si (!((y < ZEPHYRUM && x > MAGNUS_S64_SUMMUS + y)
            || (y > ZEPHYRUM && x < MAGNUS_S64_IMUS + y)))
        {
            redde _parvus(x - y);
        }
    }
    redde _summa_signata(a, b, -I, piscina);
}

Magnus
magnus_multiplica (
      Magnus  a,
      Magnus  b,
     Piscina* piscina)
{
               i32  alveus_a[II];
               i32  alveus_b[II];
    constans   i32* ma;
    constans   i32* mb;
               i32  la;
               i32  lb;
               s32  sa;
               s32  sb;
               i32* exitus;

    si (a.membra == NIHIL && b.membra == NIHIL)
    {
        s64 x = a.parvus;
        s64 y = b.parvus;

        /* |x|, |y| < 2^31 => |x*y| < 2^62 */
        si (   x >= -MAGNUS_FACTOR_PARVUS && x <= MAGNUS_FACTOR_PARVUS
            && y >= -MAGNUS_FACTOR_PARVUS && y <= MAGNUS_FACTOR_PARVUS)
        {
            redde _parvus(x * y);
        }
    }
    _aspectus(a, alveus_a, &ma, &la, &sa);
    _aspectus(b, alveus_b, &mb, &lb, &sb);
    si (la == ZEPHYRUM || lb == ZEPHYRUM)
    {
        redde _parvus(ZEPHYRUM);
    }
    exitus = _membra_nova(piscina, la + lb);
    _moduli_multiplica(ma, la, mb, lb, exitus);
    redde _ex_moduli_propriis(sa * sb, exitus, la + lb);
}

b32
magnus_divide (
      Magnus  a,
      Magnus  divisor,
     Piscina* piscina,
      Magnus* quotiens,
      Magnus* residuum)
{
               i32  alveus_a[II];
               i32  alveus_b[II];
    constans   i32* ma;
    constans   i32* mb;
               i32  la;
               i32  lb;
               s32  sa;
               s32  sb;
               i32* q;
               i32* r;
               i32  lq;
               i32  k;

    si (magnus_signum(divisor) == ZEPHYRUM)
    {
        redde FALSUM;
    }

    /* via celeris: moduli in i64, divisio insignata (definita) */
    si (a.membra == NIHIL && divisor.membra == NIHIL)
    {
        i64 modulus_a  = _absolutum_s64(a.parvus);
        i64 modulus_b  = _absolutum_s64(divisor.parvus);
        i64 q0         = modulus_a / modulus_b;
        i64 r0         = modulus_a % modulus_b;
        s32 signum_b   = (divisor.parvus > ZEPHYRUM) ? I : -I;

        si (a.parvus < ZEPHYRUM && r0 != ZEPHYRUM)
        {
            q0 += 1ULL;
            r0 = modulus_b - r0;
        }
        si (quotiens)
        {
            *quotiens = _ex_signo_et_modulo(
                (a.parvus < ZEPHYRUM) ? -signum_b : signum_b, q0,
                piscina);
        }
        si (residuum)
        {
            *residuum = _parvus((s64)r0);
        }
        redde VERUM;
    }

    _aspectus(a, alveus_a, &ma, &la, &sa);
    _aspectus(divisor, alveus_b, &mb, &lb, &sb);

    lq  = (la >= lb) ? la - lb + I : I;
    q   = _membra_nova(piscina, lq + I);
    r   = _membra_nova(piscina, lb + I);
    si (_moduli_compara(ma, la, mb, lb) < ZEPHYRUM)
    {
        per (k = ZEPHYRUM; k < la; k++)
        {
            r[k] = ma[k];
        }
    }
    alioquin si (lb == I)
    {
        r[ZEPHYRUM] = _moduli_divide_parvo(ma, la, mb[ZEPHYRUM], q);
    }
    alioquin
    {
        _moduli_divide(ma, la, mb, lb, q, r, piscina);
    }

    /* Euclidea: a < 0 et residuum non nullum => q + 1, |b| - r */
    si (sa < ZEPHYRUM && _longitudo_vera(r, lb) > ZEPHYRUM)
    {
        i32  unum[I];
        i32* q2 = _membra_nova(piscina, lq + I);
        i32* r2 = _membra_nova(piscina, lb + I);

        unum[ZEPHYRUM] = I;
        _moduli_adde(q, lq, unum, I, q2);
        _moduli_subtrahe(mb, lb, r, _longitudo_vera(r, lb), r2);
        q = q2;
        r = r2;
    }
    si (quotiens)
    {
        *quotiens = _ex_moduli_propriis((sa < ZEPHYRUM) ? -sb : sb, q,
            lq + I);
    }
    si (residuum)
    {
        *residuum = _ex_moduli_propriis(I, r, lb);
    }
    redde VERUM;
}

Magnus
magnus_potentia (
      Magnus  basis,
         i32  exponens,
     Piscina* piscina)
{
    Magnus fructus = _parvus(I);

    dum (exponens > ZEPHYRUM)
    {
        si (exponens & I)
        {
            fructus = magnus_multiplica(fructus, basis, piscina);
        }
        exponens >>= I;
        si (exponens > ZEPHYRUM)
        {
            basis = magnus_multiplica(basis, basis, piscina);
        }
    }
    redde fructus;
}

/* Euclides in piscinis ALTERNIS. Gradus quisque in piscinam
 * alteram computat, valores qui supersunt eo transcribit, priorem ad
 * notam initialem reficit: memoria ergo proportionalis magnitudini
 * operandorum, non gradibus (recensio I, 2026-10-05: olim CXX MB pro
 * mdc X milium digitorum, omnia in piscina vocantis). Effectus solus
 * in piscinam vocantis transcribitur. */
nomen structura {
           Piscina* piscinae[II];
    PiscinaNotatio  notae[II];
               i32  hic;
} MagnusAlternae;

/* Operandi usque ad IV membra (~XXXVIII digiti): Euclides in piscina
 * vocantis, ut olim - piscinae alternae pro numeris parvis plus
 * constant quam servant (recensio II: mdc XX digitorum 0.46 -> 2.35
 * us); iactura vocantis paucis milibus octetorum finitur. */
#define MAGNUS_LIMES_ALTERNARUM IV

/* DIAGNOSIS (agenda A3): maximus usus piscinae alternae in ultimo
 * divisore communi per alternas computato */
interior memoriae_index _apex_alternarum = ZEPHYRUM;

/* Divisor communis SINE testibus: AMBO magni requiruntur - si unus
 * parvus est, gradus primus omnia parva facit, ergo Euclides in
 * piscina vocantis finitus manet (recensio III: mdc(magnus, 1) in
 * fractione piscinas alternas sine causa aperiebat - saltus temporis
 * ad XL digitos). CUM testibus: UNUS magnus sufficit - post gradum
 * primum testis operandi parvi ~ |a|/g magnus est et in omni gradu
 * sequente novus fit (recensio IV: K F184 + F183 et F184, X M
 * digitorum: MB 1.5 in piscina vocantis pro KB IV effectus). */
interior b32
_per_alternas (
    Magnus a,
    Magnus b,
       b32 ambo)
{
    b32 a_magnus = a.membra != NIHIL
        && _longitudo_membrorum(a) > MAGNUS_LIMES_ALTERNARUM;
    b32 b_magnus = b.membra != NIHIL
        && _longitudo_membrorum(b) > MAGNUS_LIMES_ALTERNARUM;

    redde ambo ? (a_magnus && b_magnus) : (a_magnus || b_magnus);
}

interior vacuum
_apex_notare (
    Piscina* piscina)
{
    memoriae_index usus = piscina_summa_usus(piscina);

    si (usus > _apex_alternarum)
    {
        _apex_alternarum = usus;
    }
}

interior b32
_alternae_aperire (
    MagnusAlternae* al)
{
    al->piscinae[ZEPHYRUM]  =
        piscina_generare_dynamicum("magnus_alterna",
        (memoriae_index)4096);
    al->piscinae[I]         =
        piscina_generare_dynamicum("magnus_alterna",
        (memoriae_index)4096);
    al->hic           = ZEPHYRUM;
    _apex_alternarum  = ZEPHYRUM;
    si (al->piscinae[ZEPHYRUM] == NIHIL || al->piscinae[I] == NIHIL)
    {
        si (al->piscinae[ZEPHYRUM])
        {
            piscina_destruere(al->piscinae[ZEPHYRUM]);
        }
        si (al->piscinae[I])
        {
            piscina_destruere(al->piscinae[I]);
        }
        redde FALSUM;
    }
    al->notae[ZEPHYRUM]  = piscina_notare(al->piscinae[ZEPHYRUM]);
    al->notae[I]         = piscina_notare(al->piscinae[I]);
    redde VERUM;
}

interior Piscina*
_alternae_illic (
    constans MagnusAlternae* al)
{
    redde al->piscinae[I - al->hic];
}

/* Piscina currens ad notam initialem reficitur, NON vacatur:
 * piscina_vacare totam capacitatem memset implet, et id gradu quoque
 * erat sumptus a recensione II inventus (membra nova a _membra_nova
 * iam nullantur). Altera fit currens. */
interior vacuum
_alternae_vertere (
    MagnusAlternae* al)
{
    _apex_notare(al->piscinae[al->hic]);
    piscina_reficere(al->piscinae[al->hic], al->notae[al->hic]);
    al->hic = I - al->hic;
}

interior vacuum
_alternae_claudere (
    MagnusAlternae* al)
{
    _apex_notare(al->piscinae[ZEPHYRUM]);
    _apex_notare(al->piscinae[I]);
    piscina_destruere(al->piscinae[ZEPHYRUM]);
    piscina_destruere(al->piscinae[I]);
}

/* copia valoris in piscinam datam (parvi sine allocatione) */
interior Magnus
_transcribere (
      Magnus  a,
     Piscina* piscina)
{
    Magnus copia = a;
       i32 k;

    si (a.membra == NIHIL)
    {
        redde a;
    }
    copia.membra = _membra_nova(piscina, _longitudo_membrorum(a));
    per (k = ZEPHYRUM; k < _longitudo_membrorum(a); k++)
    {
        copia.membra[k] = a.membra[k];
    }
    redde copia;
}

i32
magnus_bitorum (
    Magnus a)
{
               i32  alveus[II];
    constans   i32* moduli;
               i32  longitudo;
               s32  signum;
               i32  summum;
               i32  bita;

    si (magnus_signum(a) == ZEPHYRUM)
    {
        redde ZEPHYRUM;
    }
    _aspectus(a, alveus, &moduli, &longitudo, &signum);
    summum  = moduli[longitudo - I];
    bita    = (longitudo - I) * XXXII;
    dum (summum != ZEPHYRUM)
    {
        bita++;
        summum = summum >> I;
    }
    redde bita;
}

i32
magnus_residuum_parvum (
    Magnus a,
       i32 n)
{
    i64 residuum = ZEPHYRUM;
    i32 k;

    si (n == ZEPHYRUM)
    {
        redde ZEPHYRUM;
    }
    si (a.membra == NIHIL)
    {
        /* |parvus| sine exundatione etiam pro S64 imo */
        i64 modulus = a.parvus < ZEPHYRUM
            ? (i64)(-(a.parvus + I)) + (i64)I : (i64)a.parvus;

        residuum = modulus % (i64)n;
        si (a.parvus < ZEPHYRUM && residuum != ZEPHYRUM)
        {
            residuum = (i64)n - residuum;
        }
        redde (i32)residuum;
    }
    /* Horner super membra ab summo: residuum < n < 2^32, ergo
     * (residuum << 32) | membrum < 2^64 */
    per (k = _longitudo_membrorum(a); k-- > ZEPHYRUM;)
    {
        residuum = ((residuum << XXXII) | (i64)a.membra[k]) % (i64)n;
    }
    si (_signum_membrorum(a) < ZEPHYRUM && residuum != ZEPHYRUM)
    {
        residuum = (i64)n - residuum;
    }
    redde (i32)residuum;
}

Magnus
magnus_transcribe (
      Magnus  a,
     Piscina* piscina)
{
    redde _transcribere(a, piscina);
}

Magnus
magnus_divisor_communis (
      Magnus  a,
      Magnus  b,
     Piscina* piscina)
{
    MagnusAlternae al;
            Magnus x = magnus_absolutum(a, piscina);
            Magnus y = magnus_absolutum(b, piscina);

    _apex_alternarum = ZEPHYRUM;
    /* AMBO PARVI (budget B1 D2): Euclides in i64 - olim per
     * magnus_divide et copias valoris (59% huius functionis sub ASan
     * memcpy erat); gcd unicum, >= 0, ergo idem fructus.
     * _ex_signo_et_modulo casum unum extra s64 tractat (gcd(S64_MIN,
     * 0) = 2^63). */
    si (a.membra == NIHIL && b.membra == NIHIL)
    {
        i64 m = _absolutum_s64(a.parvus);
        i64 n = _absolutum_s64(b.parvus);

        dum (n != ZEPHYRUM)
        {
            i64 r = m % n;

            m = n;
            n = r;
        }
        redde _ex_signo_et_modulo(I, m, piscina);
    }
    /* operandus pauci membrorum: in piscina vocantis (vide
     * _per_alternas) */
    si (!_per_alternas(a, b, VERUM) || !_alternae_aperire(&al))
    {
        dum (magnus_signum(y) != ZEPHYRUM)
        {
            Magnus r;

            (vacuum)magnus_divide(x, y, piscina, NIHIL, &r);
            x = y;
            y = r;
        }
        redde x;
    }
    dum (magnus_signum(y) != ZEPHYRUM)
    {
        Piscina* illic = _alternae_illic(&al);
         Magnus  r;

        (vacuum)magnus_divide(x, y, illic, NIHIL, &r);
        x = _transcribere(y, illic);
        y = r;
        _alternae_vertere(&al);
    }
    x = _transcribere(x, piscina);
    _alternae_claudere(&al);
    redde x;
}

Magnus
magnus_divisor_communis_testatus (
      Magnus  a,
      Magnus  b,
     Piscina* piscina,
      Magnus* u,
      Magnus* v)
{
    MagnusAlternae al;
               b32 alternae;
            Magnus r0 = magnus_absolutum(a, piscina);
            Magnus r1 = magnus_absolutum(b, piscina);
            Magnus s0 = _parvus(I);
            Magnus s1 = _parvus(ZEPHYRUM);
            Magnus t0 = _parvus(ZEPHYRUM);
            Magnus t1 = _parvus(I);

    /* ambo operandi pauci membrorum: testes |s| <= |b|, |t| <= |a|
     * parvi manent, ergo in piscina vocantis (vide _per_alternas) */
    _apex_alternarum  = ZEPHYRUM;
    alternae          = _per_alternas(a, b, FALSUM)
        && _alternae_aperire(&al);

    dum (magnus_signum(r1) != ZEPHYRUM)
    {
        Piscina* illic = alternae ? _alternae_illic(&al) : piscina;
         Magnus  q;
         Magnus  r2;
         Magnus  s2;
         Magnus  t2;

        (vacuum)magnus_divide(r0, r1, illic, &q, &r2);
        s2 = magnus_subtrahe(s0, magnus_multiplica(q, s1, illic),
            illic);
        t2 = magnus_subtrahe(t0, magnus_multiplica(q, t1, illic),
            illic);
        si (alternae)
        {
            r0 = _transcribere(r1, illic);
            s0 = _transcribere(s1, illic);
            t0 = _transcribere(t1, illic);
        }
        alioquin
        {
            r0 = r1;
            s0 = s1;
            t0 = t1;
        }
        r1 = r2;
        s1 = s2;
        t1 = t2;
        si (alternae)
        {
            _alternae_vertere(&al);
        }
    }
    si (alternae)
    {
        r0 = _transcribere(r0, piscina);
        s0 = _transcribere(s0, piscina);
        t0 = _transcribere(t0, piscina);
        _alternae_claudere(&al);
    }
    /* g = s0|a| + t0|b|: signa argumentorum in testes transfer */
    si (u)
    {
        *u = (magnus_signum(a) < ZEPHYRUM) ? magnus_nega(s0,
            piscina) : s0;
    }
    si (v)
    {
        *v = (magnus_signum(b) < ZEPHYRUM) ? magnus_nega(t0,
            piscina) : t0;
    }
    redde r0;
}

memoriae_index
magnus_apex_alternarum (
    vacuum)
{
    redde _apex_alternarum;
}
#undef _absolutum_s64
#undef _alternae_aperire
#undef _alternae_claudere
#undef _alternae_illic
#undef _alternae_vertere
#undef _apex_alternarum
#undef _apex_notare
#undef _aspectus
#undef _ex_moduli_propriis
#undef _ex_signo_et_modulo
#undef _longitudo_membrorum
#undef _longitudo_vera
#undef _membra_nova
#undef _moduli_adde
#undef _moduli_compara
#undef _moduli_divide
#undef _moduli_divide_parvo
#undef _moduli_multiplica
#undef _moduli_subtrahe
#undef _parvus
#undef _per_alternas
#undef _signum_membrorum
#undef _summa_signata
#undef _transcribere
#undef MAGNUS_BASIS
#undef MAGNUS_FACTOR_PARVUS
#undef MAGNUS_FRUSTUM
#undef MAGNUS_LIMES_ALTERNARUM
#undef MAGNUS_LIMES_NEGATIVUS
#undef MAGNUS_S64_IMUS
#undef MAGNUS_S64_SUMMUS
#undef MagnusAlternae
/* lib/fractio.c: statica per plagulam renominata */
#define _est_unum _est_unum_fractio
#define _ex_partibus _ex_partibus_fractio
#define _quotiens _quotiens_fractio
#line 1 "lib/fractio.c"
/* fractio.c - Numeri rationales exacti super magnum
 *
 * Omnis operatio formam canonicam reddit (denominator > 0, divisor
 * communis 1). Summa et productum per reductionem Henrici (Knuth II,
 * 4.5.1): divisores communes ante multiplicationem tolluntur, et
 * effectus sine reductione finali iam canonicus est. Divisio exacta
 * per divisionem Euclideam magni (residuum nullum). Nulli fluitantes.
 * Vide lib/fractio.worklog.md.
 */



/* ==================================================
 * Auxilia
 * ================================================== */

/* fractio ex partibus IAM canonicis */
interior Fractio
_ex_partibus (
    Magnus numerator,
    Magnus denominator)
{
    Fractio a;

    a.numerator    = numerator;
    a.denominator  = denominator;
    redde a;
}

/* quotiens Euclideus a / b (exactus ubi b a dividit) */
interior Magnus
_quotiens (
      Magnus  a,
      Magnus  b,
     Piscina* piscina)
{
    Magnus quotiens = magnus_ex_s64(ZEPHYRUM);

    (vacuum)magnus_divide(a, b, piscina, &quotiens, NIHIL);
    redde quotiens;
}

interior b32
_est_unum (
    Magnus a)
{
    redde magnus_aequalis(a, magnus_ex_s64(I));
}


/* ==================================================
 * Creatio et conversio
 * ================================================== */

Fractio
fractio_ex_s64 (
    s64 valor)
{
    redde _ex_partibus(magnus_ex_s64(valor), magnus_ex_s64(I));
}

Fractio
fractio_ex_magno (
    Magnus valor)
{
    redde _ex_partibus(valor, magnus_ex_s64(I));
}

b32
fractio_ex_magnis (
      Magnus  numerator,
      Magnus  denominator,
     Piscina* piscina,
     Fractio* exitus)
{
    Magnus divisor;

    si (magnus_signum(denominator) == ZEPHYRUM)
    {
        redde FALSUM;
    }
    /* divisor communis(0, d) = |d|: nihil fit 0/1 */
    divisor      = magnus_divisor_communis(numerator, denominator,
        piscina);
    numerator    = _quotiens(numerator, divisor, piscina);
    denominator  = _quotiens(denominator, divisor, piscina);
    si (magnus_signum(denominator) < ZEPHYRUM)
    {
        numerator    = magnus_nega(numerator, piscina);
        denominator  = magnus_nega(denominator, piscina);
    }
    *exitus = _ex_partibus(numerator, denominator);
    redde VERUM;
}

b32
fractio_ex_s64_s64 (
         s64  numerator,
         s64  denominator,
     Piscina* piscina,
     Fractio* exitus)
{
    redde fractio_ex_magnis(magnus_ex_s64(numerator),
        magnus_ex_s64(denominator), piscina, exitus);
}

b32
fractio_ex_chorda (
      chorda  textus,
     Piscina* piscina,
     Fractio* exitus)
{
       i32 k;
       i32 vinculum = textus.mensura;
    Magnus numerator;
    Magnus denominator;

    si (textus.datum == NIHIL)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < textus.mensura; k++)
    {
        si (textus.datum[k] == '/')
        {
            vinculum = k;
            frange;
        }
    }

    si (vinculum == textus.mensura)
    {
        si (!magnus_ex_chorda(textus, piscina, &numerator))
        {
            redde FALSUM;
        }
        *exitus = fractio_ex_magno(numerator);
        redde VERUM;
    }

    /* denominator: digiti soli (signum in numeratore tantum) */
    si (   vinculum + I >= textus.mensura
        || textus.datum[vinculum + I] < '0'
        || textus.datum[vinculum + I] > '9')
    {
        redde FALSUM;
    }
    si (   !magnus_ex_chorda(chorda_sectio(textus, ZEPHYRUM, vinculum),
            piscina, &numerator)
        || !magnus_ex_chorda(chorda_sectio(textus, vinculum + I,
            textus.mensura), piscina, &denominator))
    {
        redde FALSUM;
    }
    redde fractio_ex_magnis(numerator, denominator, piscina, exitus);
}

Fractio
fractio_transcribe (
     Fractio  a,
     Piscina* piscina)
{
    Fractio copia;

    copia.numerator    = magnus_transcribe(a.numerator, piscina);
    copia.denominator  = magnus_transcribe(a.denominator, piscina);
    redde copia;
}

chorda
fractio_ad_chordam (
     Fractio  a,
     Piscina* piscina)
{
    chorda textus = magnus_ad_chordam(a.numerator, piscina);

    si (_est_unum(a.denominator))
    {
        redde textus;
    }
    textus = chorda_concatenare(textus, chorda_ex_literis("/", piscina),
        piscina);
    redde chorda_concatenare(textus,
        magnus_ad_chordam(a.denominator, piscina), piscina);
}

Magnus
fractio_numerator (
    Fractio a)
{
    redde a.numerator;
}

Magnus
fractio_denominator (
    Fractio a)
{
    redde a.denominator;
}


/* ==================================================
 * Inspectio
 * ================================================== */

s32
fractio_signum (
    Fractio a)
{
    redde magnus_signum(a.numerator);
}

s32
fractio_compara (
     Fractio  a,
     Fractio  b,
     Piscina* piscina)
{
    si (_est_unum(a.denominator) && _est_unum(b.denominator))
    {
        redde magnus_compara(a.numerator, b.numerator);
    }
    redde magnus_compara(
        magnus_multiplica(a.numerator, b.denominator, piscina),
        magnus_multiplica(b.numerator, a.denominator, piscina));
}

/* forma canonica unica: aequalitas partium */
b32
fractio_aequalis (
    Fractio a,
    Fractio b)
{
    redde magnus_aequalis(a.numerator, b.numerator)
        && magnus_aequalis(a.denominator, b.denominator);
}

b32
fractio_est_integra (
    Fractio a)
{
    redde _est_unum(a.denominator);
}


/* ==================================================
 * Arithmetica
 * ================================================== */

Fractio
fractio_nega (
     Fractio  a,
     Piscina* piscina)
{
    redde _ex_partibus(magnus_nega(a.numerator, piscina),
        a.denominator);
}

Fractio
fractio_absolutum (
     Fractio  a,
     Piscina* piscina)
{
    redde _ex_partibus(magnus_absolutum(a.numerator, piscina),
        a.denominator);
}

/* u/u' + v/v' (Knuth II, 4.5.1): d1 = mdc(u', v'); si d1 = 1, summa
 * (u v' + u' v) / (u' v') iam reducta. Aliter
 * t = u (v'/d1) + v (u'/d1), d2 = mdc(t, d1), et summa
 * (t/d2) / ((u'/d1)(v'/d2)) reducta. */
Fractio
fractio_adde (
     Fractio  a,
     Fractio  b,
     Piscina* piscina)
{
    Magnus d1;
    Magnus d2;
    Magnus t;
    Magnus ua;
    Magnus vb;

    d1 = magnus_divisor_communis(a.denominator, b.denominator, piscina);
    si (_est_unum(d1))
    {
        t = magnus_adde(
            magnus_multiplica(a.numerator, b.denominator, piscina),
            magnus_multiplica(b.numerator, a.denominator, piscina),
            piscina);
        redde _ex_partibus(t,
            magnus_multiplica(a.denominator, b.denominator, piscina));
    }
    ua = _quotiens(a.denominator, d1, piscina);
    vb = _quotiens(b.denominator, d1, piscina);
    t   = magnus_adde(magnus_multiplica(a.numerator, vb, piscina),
        magnus_multiplica(b.numerator, ua, piscina), piscina);
    d2  = magnus_divisor_communis(t, d1, piscina);
    redde _ex_partibus(_quotiens(t, d2, piscina),
        magnus_multiplica(ua,
            _quotiens(b.denominator, d2, piscina), piscina));
}

Fractio
fractio_subtrahe (
     Fractio  a,
     Fractio  b,
     Piscina* piscina)
{
    redde fractio_adde(a, fractio_nega(b, piscina), piscina);
}

/* (u/u')(v/v'): d1 = mdc(u, v'), d2 = mdc(u', v); productum
 * ((u/d1)(v/d2)) / ((u'/d2)(v'/d1)) reductum. mdc(x, 0) = |x| facit
 * ut nihil 0/1 fiat. */
Fractio
fractio_multiplica (
     Fractio  a,
     Fractio  b,
     Piscina* piscina)
{
    Magnus d1 = magnus_divisor_communis(a.numerator, b.denominator,
        piscina);
    Magnus d2 = magnus_divisor_communis(a.denominator, b.numerator,
        piscina);

    redde _ex_partibus(
        magnus_multiplica(_quotiens(a.numerator, d1, piscina),
            _quotiens(b.numerator, d2, piscina), piscina),
        magnus_multiplica(_quotiens(a.denominator, d2, piscina),
            _quotiens(b.denominator, d1, piscina), piscina));
}

b32
fractio_inversa (
     Fractio  a,
     Piscina* piscina,
     Fractio* exitus)
{
    s32 signum = magnus_signum(a.numerator);

    si (signum == ZEPHYRUM)
    {
        redde FALSUM;
    }
    si (signum > ZEPHYRUM)
    {
        *exitus = _ex_partibus(a.denominator, a.numerator);
    }
    alioquin
    {
        *exitus = _ex_partibus(magnus_nega(a.denominator, piscina),
            magnus_nega(a.numerator, piscina));
    }
    redde VERUM;
}

b32
fractio_divide (
     Fractio  a,
     Fractio  divisor,
     Piscina* piscina,
     Fractio* exitus)
{
    Fractio inversa;

    si (!fractio_inversa(divisor, piscina, &inversa))
    {
        redde FALSUM;
    }
    *exitus = fractio_multiplica(a, inversa, piscina);
    redde VERUM;
}

b32
fractio_potentia (
     Fractio  basis,
         s32  exponens,
     Piscina* piscina,
     Fractio* exitus)
{
    i32 modulus;

    si (exponens < ZEPHYRUM)
    {
        si (!fractio_inversa(basis, piscina, &basis))
        {
            redde FALSUM;
        }
        /* -(exponens + 1) + 1: sine exundatione etiam pro S32 imo */
        modulus = (i32)(-(exponens + I)) + I;
    }
    alioquin
    {
        modulus = (i32)exponens;
    }
    /* mdc(n, d) = 1 => mdc(n^k, d^k) = 1: nulla reductio */
    *exitus = _ex_partibus(magnus_potentia(basis.numerator, modulus,
        piscina), magnus_potentia(basis.denominator, modulus, piscina));
    redde VERUM;
}


/* ==================================================
 * Ad integros
 * ================================================== */

/* divisio Euclidea per denominatorem positivum: quotiens est
 * pavimentum */
Magnus
fractio_pavimentum (
     Fractio  a,
     Piscina* piscina)
{
    redde _quotiens(a.numerator, a.denominator, piscina);
}

Magnus
fractio_tectum (
     Fractio  a,
     Piscina* piscina)
{
    Magnus quotiens = magnus_ex_s64(ZEPHYRUM);
    Magnus residuum = magnus_ex_s64(ZEPHYRUM);

    (vacuum)magnus_divide(a.numerator, a.denominator, piscina,
        &quotiens, &residuum);
    si (magnus_signum(residuum) == ZEPHYRUM)
    {
        redde quotiens;
    }
    redde magnus_adde(quotiens, magnus_ex_s64(I), piscina);
}

/* q = pavimentum, r = residuum (0 <= r < d): 2r < d -> q; 2r > d ->
 * q + 1; 2r = d (dimidium) -> par ex q et q + 1 */
Magnus
fractio_rotunda (
     Fractio  a,
     Piscina* piscina)
{
    Magnus quotiens  = magnus_ex_s64(ZEPHYRUM);
    Magnus residuum  = magnus_ex_s64(ZEPHYRUM);
    Magnus paritas   = magnus_ex_s64(ZEPHYRUM);
       s32 ordo;

    (vacuum)magnus_divide(a.numerator, a.denominator, piscina,
        &quotiens, &residuum);
    ordo = magnus_compara(magnus_adde(residuum, residuum, piscina),
        a.denominator);
    si (ordo < ZEPHYRUM)
    {
        redde quotiens;
    }
    si (ordo == ZEPHYRUM)
    {
        (vacuum)magnus_divide(quotiens, magnus_ex_s64(II), piscina,
            NIHIL, &paritas);
        si (magnus_signum(paritas) == ZEPHYRUM)
        {
            redde quotiens;
        }
    }
    redde magnus_adde(quotiens, magnus_ex_s64(I), piscina);
}
#undef _est_unum
#undef _ex_partibus
#undef _quotiens
/* lib/polynomium.c: statica per plagulam renominata */
#define _alveus _alveus_polynomium
#define _apex_notare _apex_notare_polynomium
#define _apex_officinarum _apex_officinarum_polynomium
#define _est_digitus _est_digitus_polynomium
#define _ex_alveo _ex_alveo_polynomium
#define _intra _intra_polynomium
#define _modulus_maximus _modulus_maximus_polynomium
#define _officina_reficere _officina_reficere_polynomium
#define _officinae_aperire _officinae_aperire_polynomium
#define _officinae_claudere _officinae_claudere_polynomium
#define _officinis_utendum _officinis_utendum_polynomium
#define _primitiva_positiva _primitiva_positiva_polynomium
#define _pseudo_residuum _pseudo_residuum_polynomium
#define _servare _servare_polynomium
#define _summa _summa_polynomium
#define _summus _summus_polynomium
#define _transili _transili_polynomium
#define Officinae Officinae_polynomium
#line 1 "lib/polynomium.c"
/* polynomium.c - Polynomia Laurentiana exacta super magnum
 *
 * Densa: coefficientes[i] pro t^(imus + i). Fines exponentium
 * (|e| <= 2^30 - 1) efficiunt ut omnis amplitudo (summus - imus + 1)
 * in i32 capiat et omne productum exponentis in s64 - ergo probationes
 * finium ipsae sine exundatione computantur. Divisio exacta: longa ex
 * summo, quotiens partialis per coefficientem ducem divisibilis esse
 * debet, residuum nullum. Vide lib/polynomium.worklog.md.
 */



/* Officinae: piscinae temporariae pro summis partialibus (recensio
 * polynomium-I, A3: multiplicatio CC x CC terminorum C digitorum VI.VI
 * MB in piscina vocantis relinquebat pro XLII KB effectus). Solum si
 * na * nb >= LXIV ET summa partialis s64 relinquere potest (vide
 * _officinis_utendum): aliter via celeris magni nihil allocat et
 * officinae tempus solum constant (recensio polynomium-II: 8 x 8
 * coefficientium parvorum 0.42 -> 0.80 us - regimen ipsum polynomiorum
 * nodorum). Divisio: residua per quotientem crescere possunt; criterium
 * idem in dividendo et divisore, casus rarus residuorum magnorum ex
 * operandis parvis in piscina vocantis manet (ut olim). */
#define POLYNOMIUM_LIMES_OFFICINARUM LXIV
#define POLYNOMIUM_S64_SUMMUS ((s64)0x7FFFFFFFFFFFFFFFLL)


/* ==================================================
 * Auxilia
 * ================================================== */

interior b32
_intra (
    s64 exponens)
{
    redde exponens >= -(s64)POLYNOMIUM_EXPONENS_MAXIMUS
        && exponens <= (s64)POLYNOMIUM_EXPONENS_MAXIMUS;
}

interior s64
_summus (
    Polynomium p)
{
    redde (s64)p.imus + (s64)p.numerus - I;
}

/* numerus coefficientium nullorum */
interior Magnus*
_alveus (
    Piscina* piscina,
        i32  numerus)
{
    Magnus* c = (Magnus*)piscina_allocare(piscina,
        (memoriae_index)numerus * magnitudo(Magnus));
       i32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        c[k] = magnus_ex_s64(ZEPHYRUM);
    }
    redde c;
}

/* forma canonica: zephyra extrema absciduntur (imus crescit) */
interior Polynomium
_ex_alveo (
     constans Magnus* c,
                 i32  numerus,
                 s32  imus)
{
    Polynomium p;
           i32 primus = ZEPHYRUM;

    dum (primus < numerus && magnus_signum(c[primus]) == ZEPHYRUM)
    {
        primus++;
    }
    si (primus == numerus)
    {
        redde polynomium_nullum();
    }
    dum (magnus_signum(c[numerus - I]) == ZEPHYRUM)
    {
        numerus--;
    }
    p.coefficientes  = c + primus;
    p.numerus        = numerus - primus;
    p.imus           = (s32)((s64)imus + (s64)primus);
    redde p;
}

interior b32
_est_digitus (
    i8 c)
{
    redde c >= '0' && c <= '9';
}

interior i32
_transili (
    chorda textus,
       i32 k)
{
    dum (   k < textus.mensura && (textus.datum[k] == ' '
        || textus.datum[k] == '\t'))
    {
        k++;
    }
    redde k;
}


/* Duae piscinae temporariae cum notis initialibus. Si creari non
 * possunt (aut operatio parva est), ambae = piscina vocantis et
 * refectio nihil agit: effectus idem, memoria ut olim. */
nomen structura {
           Piscina* piscinae[II];
    PiscinaNotatio  notae[II];
               b32  propriae;
} Officinae;

/* DIAGNOSIS: maximus usus officinae in operatione ultima */
interior memoriae_index _apex_officinarum = ZEPHYRUM;

interior vacuum
_apex_notare (
    Piscina* officina)
{
    memoriae_index usus = piscina_summa_usus(officina);

    si (usus > _apex_officinarum)
    {
        _apex_officinarum = usus;
    }
}

interior vacuum
_officinae_aperire (
     Officinae* o,
       Piscina* vocantis,
           b32  utendae)
{
    o->piscinae[ZEPHYRUM]  = vocantis;
    o->piscinae[I]         = vocantis;
    o->propriae            = FALSUM;
    _apex_officinarum      = ZEPHYRUM;
    si (!utendae)
    {
        redde;
    }
    o->piscinae[ZEPHYRUM] =
        piscina_generare_dynamicum("polynomium_officina",
        (memoriae_index)4096);
    o->piscinae[I] = piscina_generare_dynamicum("polynomium_officina",
        (memoriae_index)4096);
    si (o->piscinae[ZEPHYRUM] == NIHIL || o->piscinae[I] == NIHIL)
    {
        si (o->piscinae[ZEPHYRUM])
        {
            piscina_destruere(o->piscinae[ZEPHYRUM]);
        }
        si (o->piscinae[I])
        {
            piscina_destruere(o->piscinae[I]);
        }
        o->piscinae[ZEPHYRUM]  = vocantis;
        o->piscinae[I]         = vocantis;
        redde;
    }
    o->notae[ZEPHYRUM]  = piscina_notare(o->piscinae[ZEPHYRUM]);
    o->notae[I]         = piscina_notare(o->piscinae[I]);
    o->propriae         = VERUM;
}

interior vacuum
_officina_reficere (
     Officinae* o,
           i32  index)
{
    si (o->propriae)
    {
        _apex_notare(o->piscinae[index]);
        piscina_reficere(o->piscinae[index], o->notae[index]);
    }
}

interior vacuum
_officinae_claudere (
    Officinae* o)
{
    si (o->propriae)
    {
        _apex_notare(o->piscinae[ZEPHYRUM]);
        _apex_notare(o->piscinae[I]);
        piscina_destruere(o->piscinae[ZEPHYRUM]);
        piscina_destruere(o->piscinae[I]);
    }
}

/* maximus |c| si omnes |c| < 2^31 (producta in via celeri magni);
 * -1 si coefficiens aliquis maior */
interior s64
_modulus_maximus (
    Polynomium p)
{
    s64 maximus = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < p.numerus; k++)
    {
        s64 valor;

        si (!magnus_ad_s64(p.coefficientes[k], &valor))
        {
            redde -I;
        }
        si (valor < ZEPHYRUM)
        {
            valor = -valor;
        }
        si (valor > (s64)0x7FFFFFFFL)
        {
            redde -I;
        }
        si (valor > maximus)
        {
            maximus = valor;
        }
    }
    redde maximus;
}

/* officinae nisi nulla summa partialis s64 relinquere potest:
 * max|a| max|b| min(na, nb) < 2^63 (producta < 2^62, summae minus quam
 * min(na, nb) productorum). Coefficientes < 2^31 soli non sufficiunt:
 * summa duorum productorum ~2^62 iam exundat et allocat (recensio
 * polynomium-II, planta "scrutatio omissa"). */
interior b32
_officinis_utendum (
    Polynomium a,
    Polynomium b,
           s64 opera)
{
    s64 maximus_a;
    s64 maximus_b;
    s64 minimus_terminorum;

    si (opera < (s64)POLYNOMIUM_LIMES_OFFICINARUM)
    {
        redde FALSUM;
    }
    maximus_a = _modulus_maximus(a);
    maximus_b = _modulus_maximus(b);
    si (maximus_a < ZEPHYRUM || maximus_b < ZEPHYRUM)
    {
        redde VERUM;
    }
    minimus_terminorum = a.numerus < b.numerus ? (s64)a.numerus
        : (s64)b.numerus;
    redde maximus_a * maximus_b > POLYNOMIUM_S64_SUMMUS
        / minimus_terminorum;
}

/* valor ex officina in piscinam vocantis servandus */
interior Magnus
_servare (
    constans Officinae* o,
                Magnus  valor,
               Piscina* piscina)
{
    redde o->propriae ? magnus_transcribe(valor, piscina) : valor;
}


/* ==================================================
 * Constructio et textus
 * ================================================== */

Polynomium
polynomium_nullum (
    vacuum)
{
    Polynomium p;

    p.coefficientes  = NIHIL;
    p.numerus        = ZEPHYRUM;
    p.imus           = ZEPHYRUM;
    redde p;
}

Polynomium
polynomium_constans (
      Magnus  c,
     Piscina* piscina)
{
    Polynomium p = polynomium_nullum();

    (vacuum)polynomium_monomium(c, ZEPHYRUM, piscina, &p);
    redde p;
}

b32
polynomium_monomium (
        Magnus  c,
           s32  exponens,
       Piscina* piscina,
    Polynomium* exitus)
{
    Magnus* alveus;

    si (!_intra((s64)exponens))
    {
        redde FALSUM;
    }
    si (magnus_signum(c) == ZEPHYRUM)
    {
        *exitus = polynomium_nullum();
        redde VERUM;
    }
    alveus                 = _alveus(piscina, I);
    alveus[ZEPHYRUM]       = c;
    exitus->coefficientes  = alveus;
    exitus->numerus        = I;
    exitus->imus           = exponens;
    redde VERUM;
}

b32
polynomium_ex_coefficientibus (
     constans Magnus* c,
                 i32  numerus,
                 s32  imus,
             Piscina* piscina,
          Polynomium* exitus)
{
       i32  primus = ZEPHYRUM;
       i32  ultimus;
       i32  k;
    Magnus* alveus;

    dum (primus < numerus && magnus_signum(c[primus]) == ZEPHYRUM)
    {
        primus++;
    }
    si (primus == numerus)
    {
        *exitus = polynomium_nullum();
        redde VERUM;
    }
    ultimus = numerus - I;
    dum (magnus_signum(c[ultimus]) == ZEPHYRUM)
    {
        ultimus--;
    }
    si (   !_intra((s64)imus + (s64)primus)
        || !_intra((s64)imus + (s64)ultimus))
    {
        redde FALSUM;
    }
    alveus = _alveus(piscina, ultimus - primus + I);
    per (k = primus; k <= ultimus; k++)
    {
        alveus[k - primus] = c[k];
    }
    exitus->coefficientes  = alveus;
    exitus->numerus        = ultimus - primus + I;
    exitus->imus           = (s32)((s64)imus + (s64)primus);
    redde VERUM;
}

b32
polynomium_ex_chorda (
        chorda  textus,
     character  littera,
       Piscina* piscina,
    Polynomium* exitus)
{
    Magnus* valores;
       s64* exponentes;
       i32  numerus_terminorum = ZEPHYRUM;
       i32  k;
       s64  imus;
       s64  summus;
    Magnus* alveus;

    si (textus.datum == NIHIL || textus.mensura == ZEPHYRUM)
    {
        redde FALSUM;
    }
    /* littera ASCII tantum: byte >= 0x80 solus UTF-8 non est, et
     * character signatus cum i8 non congruit (recensio polynomium-I,
     * A1) */
    si (!(   (littera >= 'a' && littera <= 'z')
          || (littera >= 'A' && littera <= 'Z')))
    {
        redde FALSUM;
    }
    /* quisque terminus saltem characterem unum consumit */
    valores     = _alveus(piscina, textus.mensura);
    exponentes  = (s64*)piscina_allocare(piscina,
        (memoriae_index)textus.mensura * magnitudo(s64));

    k = _transili(textus, ZEPHYRUM);
    dum (VERUM)
    {
           s32 signum               = I;
           b32 habet_coefficientem  = FALSUM;
           b32 habet_litteram       = FALSUM;
        Magnus valor                = magnus_ex_s64(I);
           s64 exponens             = ZEPHYRUM;
           i32 initium;

        si (numerus_terminorum > ZEPHYRUM)
        {
            si (k == textus.mensura)
            {
                frange;
            }
            si (textus.datum[k] == '-')
            {
                signum = -I;
            }
            alioquin si (textus.datum[k] != '+')
            {
                redde FALSUM;
            }
            k = _transili(textus, k + I);
        }
        alioquin si (k < textus.mensura && textus.datum[k] == '-')
        {
            signum  = -I;
            k       = _transili(textus, k + I);
        }

        initium = k;
        dum (k < textus.mensura && _est_digitus(textus.datum[k]))
        {
            k++;
        }
        si (k > initium)
        {
            si (!magnus_ex_chorda(chorda_sectio(textus, initium, k),
                piscina, &valor))
            {
                redde FALSUM;
            }
            habet_coefficientem  = VERUM;
            k                    = _transili(textus, k);
        }

        si (k < textus.mensura && textus.datum[k] == (i8)littera)
        {
            habet_litteram  = VERUM;
            exponens        = I;
            k++;
            si (k < textus.mensura && textus.datum[k] == '^')
            {
                b32 negativus = FALSUM;

                k++;
                si (k < textus.mensura && textus.datum[k] == '-')
                {
                    negativus = VERUM;
                    k++;
                }
                initium   = k;
                exponens  = ZEPHYRUM;
                dum (   k < textus.mensura
                     && _est_digitus(textus.datum[k]))
                {
                    exponens = exponens * X
                        + (s64)(textus.datum[k] - '0');
                    si (exponens > (s64)POLYNOMIUM_EXPONENS_MAXIMUS)
                    {
                        redde FALSUM;
                    }
                    k++;
                }
                si (k == initium)
                {
                    redde FALSUM;
                }
                si (negativus)
                {
                    exponens = -exponens;
                }
            }
            k = _transili(textus, k);
        }

        si (!habet_coefficientem && !habet_litteram)
        {
            redde FALSUM;
        }
        si (signum < ZEPHYRUM)
        {
            valor = magnus_nega(valor, piscina);
        }
        valores[numerus_terminorum]     = valor;
        exponentes[numerus_terminorum]  = exponens;
        numerus_terminorum++;
    }

    /* termini in alveum densum; exponentes iterati coniunguntur */
    imus    = exponentes[ZEPHYRUM];
    summus  = exponentes[ZEPHYRUM];
    per (k = I; k < numerus_terminorum; k++)
    {
        si (exponentes[k] < imus)
        {
            imus = exponentes[k];
        }
        si (exponentes[k] > summus)
        {
            summus = exponentes[k];
        }
    }
    si (summus - imus + I > (s64)POLYNOMIUM_AMPLITUDO_LECTIONIS)
    {
        redde FALSUM;
    }
    alveus = _alveus(piscina, (i32)(summus - imus + I));
    per (k = ZEPHYRUM; k < numerus_terminorum; k++)
    {
        i32 locus = (i32)(exponentes[k] - imus);

        alveus[locus] = magnus_adde(alveus[locus], valores[k], piscina);
    }
    *exitus = _ex_alveo(alveus, (i32)(summus - imus + I), (s32)imus);
    redde VERUM;
}

Polynomium
polynomium_transcribe (
    Polynomium  p,
       Piscina* piscina)
{
     Magnus* alveus;
        i32  k;

    si (p.numerus == ZEPHYRUM)
    {
        redde p;
    }
    alveus = _alveus(piscina, p.numerus);
    per (k = ZEPHYRUM; k < p.numerus; k++)
    {
        alveus[k] = magnus_transcribe(p.coefficientes[k], piscina);
    }
    p.coefficientes = alveus;
    redde p;
}

chorda
polynomium_ad_chordam (
    Polynomium  p,
     character  littera,
       Piscina* piscina)
{
     ChordaAedificator* scriba;
                   i32  k;
                   b32  primus  = VERUM;
                Magnus  unum    = magnus_ex_s64(I);

    si (p.numerus == ZEPHYRUM)
    {
        redde chorda_ex_literis("0", piscina);
    }
    scriba = chorda_aedificator_creare(piscina,
        (memoriae_index)LXIV);
    per (k = p.numerus; k-- > ZEPHYRUM;)
    {
        Magnus c         = p.coefficientes[k];
           s32 exponens  = (s32)((s64)p.imus + (s64)k);
        Magnus modulus;

        si (magnus_signum(c) == ZEPHYRUM)
        {
            perge;
        }
        si (primus)
        {
            si (magnus_signum(c) < ZEPHYRUM)
            {
                (vacuum)chorda_aedificator_appendere_character(scriba,
                    '-');
            }
            primus = FALSUM;
        }
        alioquin
        {
            (vacuum)chorda_aedificator_appendere_literis(scriba,
                magnus_signum(c) < ZEPHYRUM ? " - " : " + ");
        }
        modulus = magnus_absolutum(c, piscina);
        si (exponens == ZEPHYRUM || !magnus_aequalis(modulus, unum))
        {
            (vacuum)chorda_aedificator_appendere_chorda(scriba,
                magnus_ad_chordam(modulus, piscina));
        }
        si (exponens != ZEPHYRUM)
        {
            (vacuum)chorda_aedificator_appendere_character(scriba,
                littera);
            si (exponens != I)
            {
                (vacuum)chorda_aedificator_appendere_character(scriba,
                    '^');
                (vacuum)chorda_aedificator_appendere_s32(scriba,
                    exponens);
            }
        }
    }
    redde chorda_aedificator_finire(scriba);
}


/* ==================================================
 * Lectio
 * ================================================== */

b32
polynomium_est_nullum (
    Polynomium p)
{
    redde p.numerus == ZEPHYRUM;
}

s32
polynomium_gradus_imus (
    Polynomium p)
{
    redde p.imus;
}

s32
polynomium_gradus_summus (
    Polynomium p)
{
    si (p.numerus == ZEPHYRUM)
    {
        redde ZEPHYRUM;
    }
    redde (s32)_summus(p);
}

Magnus
polynomium_coefficiens (
    Polynomium p,
           s32 exponens)
{
    s64 locus = (s64)exponens - (s64)p.imus;

    si (locus < ZEPHYRUM || locus >= (s64)p.numerus)
    {
        redde magnus_ex_s64(ZEPHYRUM);
    }
    redde p.coefficientes[(i32)locus];
}

b32
polynomium_aequalis (
    Polynomium a,
    Polynomium b)
{
    i32 k;

    si (a.numerus != b.numerus || a.imus != b.imus)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < a.numerus; k++)
    {
        si (!magnus_aequalis(a.coefficientes[k], b.coefficientes[k]))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

Magnus
polynomium_contentum (
    Polynomium  p,
       Piscina* piscina)
{
    Magnus g = magnus_ex_s64(ZEPHYRUM);
       i32 k;

    per (k = ZEPHYRUM; k < p.numerus; k++)
    {
        g = magnus_divisor_communis(g, p.coefficientes[k], piscina);
        /* gcd(I, x) = I: reliqui nihil mutant (budget B1 D3) */
        si (g.membra == NIHIL && g.parvus == I)
        {
            frange;
        }
    }
    redde g;
}


/* ==================================================
 * Arithmetica
 * ================================================== */

Polynomium
polynomium_nega (
    Polynomium  a,
       Piscina* piscina)
{
     Magnus* alveus;
        i32  k;

    si (a.numerus == ZEPHYRUM)
    {
        redde a;
    }
    alveus = _alveus(piscina, a.numerus);
    per (k = ZEPHYRUM; k < a.numerus; k++)
    {
        alveus[k] = magnus_nega(a.coefficientes[k], piscina);
    }
    redde _ex_alveo(alveus, a.numerus, a.imus);
}

/* a + signum * b */
interior Polynomium
_summa (
    Polynomium  a,
    Polynomium  b,
           s32  signum,
       Piscina* piscina)
{
     Magnus* alveus;
        s64  imus;
        s64  summus;
        i32  numerus;
        i32  k;

    si (b.numerus == ZEPHYRUM)
    {
        redde a;
    }
    si (a.numerus == ZEPHYRUM)
    {
        redde signum > ZEPHYRUM ? b : polynomium_nega(b, piscina);
    }
    imus     = a.imus < b.imus ? (s64)a.imus : (s64)b.imus;
    summus   = _summus(a) > _summus(b) ? _summus(a) : _summus(b);
    numerus  = (i32)(summus - imus + I);
    alveus   = _alveus(piscina, numerus);
    per (k = ZEPHYRUM; k < a.numerus; k++)
    {
        alveus[(i32)((s64)a.imus - imus) + k] = a.coefficientes[k];
    }
    per (k = ZEPHYRUM; k < b.numerus; k++)
    {
        i32 locus = (i32)((s64)b.imus - imus) + k;

        alveus[locus] = signum > ZEPHYRUM
            ? magnus_adde(alveus[locus], b.coefficientes[k], piscina)
            : magnus_subtrahe(alveus[locus], b.coefficientes[k],
            piscina);
    }
    redde _ex_alveo(alveus, numerus, (s32)imus);
}

Polynomium
polynomium_adde (
    Polynomium  a,
    Polynomium  b,
       Piscina* piscina)
{
    redde _summa(a, b, I, piscina);
}

Polynomium
polynomium_subtrahe (
    Polynomium  a,
    Polynomium  b,
       Piscina* piscina)
{
    redde _summa(a, b, -I, piscina);
}

Polynomium
polynomium_multiplica_scalari (
    Polynomium  p,
        Magnus  c,
       Piscina* piscina)
{
     Magnus* alveus;
        i32  k;

    si (p.numerus == ZEPHYRUM || magnus_signum(c) == ZEPHYRUM)
    {
        redde polynomium_nullum();
    }
    alveus = _alveus(piscina, p.numerus);
    per (k = ZEPHYRUM; k < p.numerus; k++)
    {
        alveus[k] = magnus_multiplica(p.coefficientes[k], c, piscina);
    }
    redde _ex_alveo(alveus, p.numerus, p.imus);
}

b32
polynomium_multiplica (
    Polynomium  a,
    Polynomium  b,
       Piscina* piscina,
    Polynomium* exitus)
{
      Magnus* alveus;
   Officinae  officinae;
         s64  imus;
         i32  numerus;
         i32  m;

    si (a.numerus == ZEPHYRUM || b.numerus == ZEPHYRUM)
    {
        *exitus = polynomium_nullum();
        redde VERUM;
    }
    imus = (s64)a.imus + (s64)b.imus;
    si (!_intra(imus) || !_intra(_summus(a) + _summus(b)))
    {
        redde FALSUM;
    }
    numerus  = a.numerus + b.numerus - I;
    alveus   = _alveus(piscina, numerus);

    _officinae_aperire(&officinae, piscina, _officinis_utendum(a, b,
        (s64)a.numerus * (s64)b.numerus));
    si (!officinae.propriae)
    {
        /* via vocantis: ansa ordinaria (i, j) sine sumptu officinarum -
         * regimen polynomiorum nodorum */
        i32 i;
        i32 j;

        per (i = ZEPHYRUM; i < a.numerus; i++)
        {
            per (j = ZEPHYRUM; j < b.numerus; j++)
            {
                alveus[i + j] = magnus_adde(alveus[i + j],
                    magnus_multiplica(a.coefficientes[i],
                        b.coefficientes[j], piscina), piscina);
            }
        }
    }
    alioquin
    {
        /* coefficiens quisque totus in officina computatur, solus valor
         * finalis in piscinam vocantis transcribitur */
        per (m = ZEPHYRUM; m < numerus; m++)
        {
             Piscina* officina  = officinae.piscinae[ZEPHYRUM];
              Magnus  summa     = magnus_ex_s64(ZEPHYRUM);
                 i32  i         = m + I > b.numerus ? m + I - b.numerus
                     : ZEPHYRUM;

            per (; i < a.numerus && i <= m; i++)
            {
                summa = magnus_adde(summa, magnus_multiplica(
                    a.coefficientes[i], b.coefficientes[m - i],
                    officina),
                    officina);
            }
            alveus[m] = magnus_transcribe(summa, piscina);
            _officina_reficere(&officinae, ZEPHYRUM);
        }
    }
    _officinae_claudere(&officinae);
    *exitus = _ex_alveo(alveus, numerus, (s32)imus);
    redde VERUM;
}

b32
polynomium_potentia (
    Polynomium  p,
           i32  n,
       Piscina* piscina,
    Polynomium* exitus)
{
    Polynomium effectus;
    Polynomium basis     = p;
           i32 reliquum  = n;

    si (n == ZEPHYRUM)
    {
        *exitus = polynomium_constans(magnus_ex_s64(I), piscina);
        redde VERUM;
    }
    si (p.numerus == ZEPHYRUM)
    {
        *exitus = p;
        redde VERUM;
    }
    /* |exponens| <= 2^30, n < 2^32: productum in s64 capit */
    si (   !_intra((s64)p.imus * (s64)n)
        || !_intra(_summus(p) * (s64)n))
    {
        redde FALSUM;
    }
    /* quadrata intermedia p^(2^k), 2^k <= n: intra fines */
    effectus = polynomium_constans(magnus_ex_s64(I), piscina);
    dum (VERUM)
    {
        si (reliquum & I)
        {
            si (!polynomium_multiplica(effectus, basis, piscina,
                &effectus))
            {
                redde FALSUM;
            }
        }
        reliquum >>= I;
        si (reliquum == ZEPHYRUM)
        {
            frange;
        }
        si (!polynomium_multiplica(basis, basis, piscina, &basis))
        {
            redde FALSUM;
        }
    }
    *exitus = effectus;
    redde VERUM;
}

b32
polynomium_divide_exacte (
    Polynomium  a,
    Polynomium  b,
       Piscina* piscina,
    Polynomium* quotiens)
{
      Magnus* residua;
      Magnus* partes;
      Magnus  dux;
   Officinae  officinae;
         i32  hic = ZEPHYRUM;
         s64  imus;
         i32  numerus;
         i32  k;
         i32  j;
         b32  exacta = VERUM;

    si (b.numerus == ZEPHYRUM)
    {
        redde FALSUM;
    }
    si (a.numerus == ZEPHYRUM)
    {
        *quotiens = a;
        redde VERUM;
    }
    si (a.numerus < b.numerus)
    {
        redde FALSUM;
    }
    imus = (s64)a.imus - (s64)b.imus;
    si (!_intra(imus) || !_intra(_summus(a) - _summus(b)))
    {
        redde FALSUM;
    }

    /* A = a t^-imus(a), B = b t^-imus(b): termini constantes non
     * nulli (t unitas est); divisio longa in Z[t] ex summo.
     * Fenestra residuorum mutatorum [k, k + nb - 1] gradu quoque tota
     * rescribitur, ergo in officinis ALTERNIS vivit (sicut Euclides
     * magni): gradus in officinam alteram computat, priorem reficit.
     * Partes quotientis in piscinam vocantis transcribuntur. */
    numerus  = a.numerus - b.numerus + I;
    residua  = _alveus(piscina, a.numerus);
    partes   = _alveus(piscina, numerus);
    dux      = b.coefficientes[b.numerus - I];
    per (k = ZEPHYRUM; k < a.numerus; k++)
    {
        residua[k] = a.coefficientes[k];
    }
    _officinae_aperire(&officinae, piscina, _officinis_utendum(a, b,
        (s64)numerus * (s64)b.numerus));
    per (k = numerus; k-- > ZEPHYRUM;)
    {
         Piscina* illic = officinae.piscinae[I - hic];
          Magnus  pars;
          Magnus  residuum;

        (vacuum)magnus_divide(residua[k + b.numerus - I], dux, illic,
            &pars, &residuum);
        si (magnus_signum(residuum) != ZEPHYRUM)
        {
            exacta = FALSUM;
            frange;
        }
        partes[k] = _servare(&officinae, pars, piscina);
        si (magnus_signum(pars) == ZEPHYRUM)
        {
            _officina_reficere(&officinae, I - hic);
            perge;
        }
        per (j = ZEPHYRUM; j < b.numerus; j++)
        {
            /* coefficiens B internus nullus: x - 0 = x ipse, fortasse
             * in officina reficienda - transcribe in illic */
            si (   officinae.propriae
                && magnus_signum(b.coefficientes[j]) == ZEPHYRUM)
            {
                residua[k + j] = _servare(&officinae, residua[k + j],
                    illic);
                perge;
            }
            residua[k + j] = magnus_subtrahe(residua[k + j],
                magnus_multiplica(pars, b.coefficientes[j], illic),
                illic);
        }
        _officina_reficere(&officinae, hic);
        hic = I - hic;
    }
    /* residuum infra gradum B nullum esse debet (lectum ANTE
     * officinas clausas) */
    per (k = ZEPHYRUM; exacta && k + I < b.numerus; k++)
    {
        si (magnus_signum(residua[k]) != ZEPHYRUM)
        {
            exacta = FALSUM;
        }
    }
    _officinae_claudere(&officinae);
    si (!exacta)
    {
        redde FALSUM;
    }
    *quotiens = _ex_alveo(partes, numerus, (s32)imus);
    redde VERUM;
}


/* ==================================================
 * Substitutiones
 * ================================================== */

b32
polynomium_translata (
    Polynomium  p,
           s32  k,
       Piscina* piscina,
    Polynomium* exitus)
{
    (vacuum)piscina;
    si (p.numerus == ZEPHYRUM)
    {
        *exitus = p;
        redde VERUM;
    }
    si (   !_intra((s64)p.imus + (s64)k)
        || !_intra(_summus(p) + (s64)k))
    {
        redde FALSUM;
    }
    *exitus       = p;
    exitus->imus  = (s32)((s64)p.imus + (s64)k);
    redde VERUM;
}

b32
polynomium_dilata (
    Polynomium  p,
           s32  k,
       Piscina* piscina,
    Polynomium* exitus)
{
     Magnus* alveus;
        s64  imus;
        s64  summus;
        i32  i;

    si (k == ZEPHYRUM)
    {
        redde FALSUM;
    }
    si (p.numerus == ZEPHYRUM)
    {
        *exitus = p;
        redde VERUM;
    }
    /* |exponens| < 2^30, |k| <= 2^31: productum in s64 capit */
    imus    = (s64)p.imus * (s64)k;
    summus  = _summus(p) * (s64)k;
    si (k < ZEPHYRUM)
    {
        s64 t = imus;

        imus    = summus;
        summus  = t;
    }
    si (!_intra(imus) || !_intra(summus))
    {
        redde FALSUM;
    }
    alveus = _alveus(piscina, (i32)(summus - imus + I));
    per (i = ZEPHYRUM; i < p.numerus; i++)
    {
        s64 exponens = ((s64)p.imus + (s64)i) * (s64)k;

        alveus[(i32)(exponens - imus)] = p.coefficientes[i];
    }
    *exitus = _ex_alveo(alveus, (i32)(summus - imus + I), (s32)imus);
    redde VERUM;
}

b32
polynomium_contrahe (
    Polynomium  p,
           s32  k,
       Piscina* piscina,
    Polynomium* exitus)
{
     Magnus* alveus;
        s64  modulus_k;
        s64  imus;
        s64  summus;
        i32  i;

    si (k == ZEPHYRUM)
    {
        redde FALSUM;
    }
    si (p.numerus == ZEPHYRUM)
    {
        *exitus = p;
        redde VERUM;
    }
    /* divisibilitas per modulos non negativos (C89 '%' cum negativis
     * definitionem non habet) */
    modulus_k = k < ZEPHYRUM ? -(s64)k : (s64)k;
    per (i = ZEPHYRUM; i < p.numerus; i++)
    {
        s64 exponens  = (s64)p.imus + (s64)i;
        s64 modulus   = exponens < ZEPHYRUM ? -exponens : exponens;

        si (   magnus_signum(p.coefficientes[i]) != ZEPHYRUM
            && modulus % modulus_k               != ZEPHYRUM)
        {
            redde FALSUM;
        }
    }
    /* quotientes exacti: e / k = signum * (|e| / |k|); |e/k| <= |e|,
     * ergo intra fines */
    imus    = (s64)p.imus;
    summus  = _summus(p);
    imus    = (imus < ZEPHYRUM ? -((-imus) / modulus_k) : imus
        / modulus_k);
    summus  = (summus < ZEPHYRUM ? -((-summus) / modulus_k) : summus
        / modulus_k);
    si (k < ZEPHYRUM)
    {
        s64 t = -imus;

        imus    = -summus;
        summus  = t;
    }
    alveus = _alveus(piscina, (i32)(summus - imus + I));
    per (i = ZEPHYRUM; i < p.numerus; i++)
    {
        s64 exponens  = (s64)p.imus + (s64)i;
        s64 modulus   = exponens < ZEPHYRUM ? -exponens : exponens;
        s64 novus;

        si (magnus_signum(p.coefficientes[i]) == ZEPHYRUM)
        {
            perge;
        }
        novus = modulus / modulus_k;
        si ((exponens < ZEPHYRUM) != (k < ZEPHYRUM))
        {
            novus = -novus;
        }
        alveus[(i32)(novus - imus)] = p.coefficientes[i];
    }
    *exitus = _ex_alveo(alveus, (i32)(summus - imus + I), (s32)imus);
    redde VERUM;
}

b32
polynomium_normale (
    Polynomium  p,
       Piscina* piscina,
    Polynomium* exitus)
{
    Polynomium q;

    si (p.numerus == ZEPHYRUM)
    {
        *exitus = p;
        redde VERUM;
    }
    si (!polynomium_translata(p, -p.imus, piscina, &q))
    {
        redde FALSUM;
    }
    si (magnus_signum(q.coefficientes[ZEPHYRUM]) < ZEPHYRUM)
    {
        q = polynomium_nega(q, piscina);
    }
    *exitus = q;
    redde VERUM;
}

Polynomium
polynomium_inversum (
    Polynomium  p,
       Piscina* piscina)
{
     Magnus* alveus;
        i32  k;

    si (p.numerus == ZEPHYRUM)
    {
        redde p;
    }
    alveus = _alveus(piscina, p.numerus);
    per (k = ZEPHYRUM; k < p.numerus; k++)
    {
        alveus[k] = p.coefficientes[p.numerus - I - k];
    }
    /* t^e -> t^-e: summus fit -imus; |e| <= MAXIMUS utrimque */
    redde _ex_alveo(alveus, p.numerus, (s32)(-_summus(p)));
}

b32
polynomium_est_symmetricum (
    Polynomium p)
{
    i32 k;

    per (k = ZEPHYRUM; k < p.numerus / II; k++)
    {
        si (!magnus_aequalis(p.coefficientes[k],
            p.coefficientes[p.numerus - I - k]))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}


/* ==================================================
 * Valor
 * ================================================== */

b32
polynomium_valor (
    Polynomium  p,
       Fractio  x,
       Piscina* piscina,
       Fractio* exitus)
{
    Fractio valor = fractio_ex_s64(ZEPHYRUM);
    Fractio factor_imus;
        i32 k;

    si (p.numerus == ZEPHYRUM)
    {
        *exitus = valor;
        redde VERUM;
    }
    si (!fractio_potentia(x, p.imus, piscina, &factor_imus))
    {
        redde FALSUM;   /* x = 0, exponens negativus */
    }
    per (k = p.numerus; k-- > ZEPHYRUM;)
    {
        valor = fractio_adde(fractio_multiplica(valor, x, piscina),
            fractio_ex_magno(p.coefficientes[k]), piscina);
    }
    *exitus = fractio_multiplica(valor, factor_imus, piscina);
    redde VERUM;
}


/* ==================================================
 * Diagnosis
 * ================================================== */

memoriae_index
polynomium_apex_officinarum (
    vacuum)
{
    redde _apex_officinarum;
}


/* ==================================================
 * Derivata, divisor communis, pars libera, translatio Taylor
 * ================================================== */

b32
polynomium_derivata (
    Polynomium  p,
       Piscina* piscina,
    Polynomium* exitus)
{
    Magnus* c;
       s32  imus;
       s32  summus;
       s32  e;

    si (polynomium_est_nullum(p))
    {
        *exitus = p;
        redde VERUM;
    }
    imus    = polynomium_gradus_imus(p);
    summus  = polynomium_gradus_summus(p);
    si (imus - I < -POLYNOMIUM_EXPONENS_MAXIMUS)
    {
        redde FALSUM;
    }
    c = (Magnus*)piscina_allocare(piscina, (memoriae_index)(summus
        - imus
        + I) * magnitudo(Magnus));
    per (e = imus; e <= summus; e++)
    {
        c[e - imus] = magnus_multiplica(polynomium_coefficiens(p, e),
            magnus_ex_s64((s64)e), piscina);
    }
    redde polynomium_ex_coefficientibus(c, (i32)(summus - imus + I),
        imus - I, piscina, exitus);
}

/* p / contentum, coefficiens summus > 0 */
interior Polynomium
_primitiva_positiva (
    Polynomium  p,
       Piscina* piscina)
{
    Magnus g;

    si (polynomium_est_nullum(p))
    {
        redde p;
    }
    g = polynomium_contentum(p, piscina);
    si (magnus_signum(polynomium_coefficiens(p,
            polynomium_gradus_summus(p))) < ZEPHYRUM)
    {
        g = magnus_nega(g, piscina);
    }
    si (magnus_compara(g, magnus_ex_s64(I)) != ZEPHYRUM)
    {
        (vacuum)polynomium_divide_exacte(p, polynomium_constans(g,
            piscina), piscina, &p);
    }
    redde p;
}

/* pseudo-residuum scala POSITIVA |lc(b)|^k a mod b (extensio.c _residuum;
 * limes structuralis passuum) */
interior Polynomium
_pseudo_residuum (
    Polynomium  a,
    Polynomium  b,
       Piscina* piscina)
{
       s32 gradus_b   = polynomium_gradus_summus(b);
    Magnus lc_b       = polynomium_coefficiens(b, gradus_b);
    Magnus absolutum  = magnus_absolutum(lc_b, piscina);
       s32 signum_b   = magnus_signum(lc_b);
       s32 gradus_initium;
       s32 iteratio;

    si (polynomium_est_nullum(a))
    {
        redde a;
    }
    gradus_initium = polynomium_gradus_summus(a);
    per (iteratio = ZEPHYRUM; iteratio <= gradus_initium - gradus_b
        && !polynomium_est_nullum(a)
        && polynomium_gradus_summus(a) >= gradus_b; iteratio++)
    {
               s32 gradus_a   = polynomium_gradus_summus(a);
            Magnus lc_a       = polynomium_coefficiens(a, gradus_a);
        Polynomium translata  = polynomium_nullum();

        (vacuum)polynomium_translata(b, gradus_a - gradus_b, piscina,
            &translata);
        si (signum_b < ZEPHYRUM)
        {
            lc_a = magnus_nega(lc_a, piscina);
        }
        a = polynomium_subtrahe(polynomium_multiplica_scalari(a,
            absolutum, piscina),
            polynomium_multiplica_scalari(translata,
            lc_a, piscina), piscina);
    }
    redde a;
}

b32
polynomium_divisor_communis (
    Polynomium  a,
    Polynomium  b,
       Piscina* piscina,
    Polynomium* exitus)
{
    s32 iteratio;
    s32 limes;

    si (   (!polynomium_est_nullum(a)
        && polynomium_gradus_imus(a) < ZEPHYRUM)
        || (!polynomium_est_nullum(b)
        && polynomium_gradus_imus(b) < ZEPHYRUM))
    {
        redde FALSUM;
    }
    a = _primitiva_positiva(a, piscina);
    b = _primitiva_positiva(b, piscina);
    si (   !polynomium_est_nullum(a) && !polynomium_est_nullum(b)
        && polynomium_gradus_summus(a) < polynomium_gradus_summus(b))
    {
        Polynomium t = a;

        a = b;
        b = t;
    }
    /* gradus b strictim decrescit: limes structuralis */
    limes = polynomium_est_nullum(b) ? ZEPHYRUM
        : polynomium_gradus_summus(b) + II;
    per (iteratio = ZEPHYRUM; iteratio < limes
        && !polynomium_est_nullum(b); iteratio++)
    {
        Polynomium r = _primitiva_positiva(_pseudo_residuum(a, b,
            piscina),
            piscina);

        a = b;
        b = r;
    }
    si (!polynomium_est_nullum(b))
    {
        redde FALSUM;               /* non accidit: limes structuralis */
    }
    *exitus = _primitiva_positiva(a, piscina);
    redde VERUM;
}

b32
polynomium_pars_libera (
    Polynomium  p,
       Piscina* piscina,
    Polynomium* exitus)
{
    Polynomium derivata  = polynomium_nullum();
    Polynomium g         = polynomium_nullum();
    Polynomium q         = polynomium_nullum();

    si (polynomium_est_nullum(p))
    {
        *exitus = p;
        redde VERUM;
    }
    si (polynomium_gradus_imus(p) < ZEPHYRUM)
    {
        redde FALSUM;
    }
    si (polynomium_gradus_summus(p) == ZEPHYRUM)
    {
        *exitus = polynomium_constans(magnus_ex_s64(I), piscina);
        redde VERUM;
    }
    si (   !polynomium_derivata(p, piscina, &derivata)
        || !polynomium_divisor_communis(p, derivata, piscina, &g)
        || !polynomium_divide_exacte(_primitiva_positiva(p, piscina), g,
        piscina, &q))
    {
        redde FALSUM;
    }
    *exitus = _primitiva_positiva(q, piscina);
    redde VERUM;
}

b32
polynomium_translatum (
    Polynomium  p,
        Magnus  c,
       Piscina* piscina,
    Polynomium* exitus)
{
       s32  n;
       s32  i;
       s32  j;
       b32  unus;
    Magnus* a;

    si (polynomium_est_nullum(p))
    {
        *exitus = p;
        redde VERUM;
    }
    si (polynomium_gradus_imus(p) < ZEPHYRUM)
    {
        redde FALSUM;
    }
    /* translatio Taylor in loco (Horner iteratus): pro i = 0..n-1, pro j
     * = n-1 .. i: a_j += c a_(j+1). Additiones solae si c = 1 (VCA);
     * olim Horner per polynomium_multiplica, polynomium novum in omni
     * gradu (worklog 2026-10-10) */
    n = polynomium_gradus_summus(p);
    a = (Magnus*)piscina_allocare(piscina, (memoriae_index)(n + I)
        * magnitudo(Magnus));
    per (i = ZEPHYRUM; i <= n; i++)
    {
        a[i] = polynomium_coefficiens(p, i);
    }
    unus = magnus_compara(c, magnus_ex_s64(I)) == ZEPHYRUM;
    per (i = ZEPHYRUM; i < n; i++)
    {
        per (j = n - I; j >= i; j--)
        {
            a[j] = magnus_adde(a[j], unus ? a[j + I]
                : magnus_multiplica(c, a[j + I], piscina), piscina);
        }
    }
    redde polynomium_ex_coefficientibus(a, (i32)(n + I), ZEPHYRUM,
        piscina,
        exitus);
}
#undef _alveus
#undef _apex_notare
#undef _apex_officinarum
#undef _est_digitus
#undef _ex_alveo
#undef _intra
#undef _modulus_maximus
#undef _officina_reficere
#undef _officinae_aperire
#undef _officinae_claudere
#undef _officinis_utendum
#undef _primitiva_positiva
#undef _pseudo_residuum
#undef _servare
#undef _summa
#undef _summus
#undef _transili
#undef Officinae
#undef POLYNOMIUM_LIMES_OFFICINARUM
#undef POLYNOMIUM_S64_SUMMUS
/* lib/congruentia.c: statica per plagulam renominata */
#define _testis _testis_congruentia
#line 1 "lib/congruentia.c"
/* congruentia.c - Arithmetica modularis exacta, moduli verbi (n < 2^32)
 *
 * Producta in i64 insignato: (n - 1)^2 < 2^64. Inversa per Euclidem
 * extensum in s64 (|coefficientes| <= n < 2^32). Primalitas per
 * Miller-Rabin cum basibus 2, 7, 61 - exacta pro omni n < 4759123141
 * (Jaeschke 1993), ergo pro omni i32. Reconstructio Sinica per Garner
 * super magnum. Vide lib/congruentia.worklog.md.
 */



/* ==================================================
 * Reductio
 * ================================================== */

i32
congruentia_ex_s64 (
    s64 x,
    i32 n)
{
    i64 modulus;
    i64 residuum;

    si (n == ZEPHYRUM)
    {
        redde ZEPHYRUM;
    }
    si (x >= ZEPHYRUM)
    {
        redde (i32)((i64)x % (i64)n);
    }
    /* |x| sine exundatione etiam pro S64 imo */
    modulus   = (i64)(-(x + I)) + (i64)I;
    residuum  = modulus % (i64)n;
    redde residuum == ZEPHYRUM ? ZEPHYRUM : (i32)((i64)n - residuum);
}

i32
congruentia_ex_magno (
    Magnus x,
       i32 n)
{
    redde magnus_residuum_parvum(x, n);
}


/* ==================================================
 * Arithmetica
 * ================================================== */

i32
congruentia_adde (
    i32 a,
    i32 b,
    i32 n)
{
    i64 summa = (i64)a + (i64)b;

    si (summa >= (i64)n)
    {
        summa -= (i64)n;
    }
    redde (i32)summa;
}

i32
congruentia_subtrahe (
    i32 a,
    i32 b,
    i32 n)
{
    redde a >= b ? a - b : (i32)((i64)a + (i64)n - (i64)b);
}

i32
congruentia_multiplica (
    i32 a,
    i32 b,
    i32 n)
{
    redde (i32)(((i64)a * (i64)b) % (i64)n);
}

i32
congruentia_potentia (
    i32 a,
    i64 e,
    i32 n)
{
    i32 effectus  = (n == I) ? ZEPHYRUM : I;
    i32 basis     = a;

    dum (e > ZEPHYRUM)
    {
        si (e & (i64)I)
        {
            effectus = congruentia_multiplica(effectus, basis, n);
        }
        e >>= I;
        si (e > ZEPHYRUM)
        {
            basis = congruentia_multiplica(basis, basis, n);
        }
    }
    redde effectus;
}

b32
congruentia_inversa (
     i32  a,
     i32  n,
     i32* exitus)
{
    s64 r0 = (s64)n;
    s64 r1 = (s64)a;
    s64 t0 = ZEPHYRUM;
    s64 t1 = I;

    si (n < II)
    {
        redde FALSUM;
    }
    /* invarians: r_k = t_k a (mod n); |t_k| <= n */
    dum (r1 != ZEPHYRUM)
    {
        s64 quotiens  = r0 / r1;   /* r0, r1 >= 0: C89 definitum */
        s64 r2        = r0 - quotiens * r1;
        s64 t2        = t0 - quotiens * t1;

        r0 = r1;
        r1 = r2;
        t0 = t1;
        t1 = t2;
    }
    si (r0 != I)
    {
        redde FALSUM;
    }
    *exitus = congruentia_ex_s64(t0, n);
    redde VERUM;
}

s64
congruentia_symmetrica (
    i32 a,
    i32 n)
{
    redde a > n / II ? (s64)a - (s64)n : (s64)a;
}


/* ==================================================
 * Primi
 * ================================================== */

/* testis Miller-Rabin: n - 1 = d 2^s, d impar; VERUM si n probabiliter
 * primus ad basim b */
interior b32
_testis (
    i32 n,
    i32 basis,
    i32 d,
    i32 s)
{
    i32 x = congruentia_potentia(basis % n, (i64)d, n);
    i32 k;

    si (x == I || x == n - I || basis % n == ZEPHYRUM)
    {
        redde VERUM;
    }
    per (k = I; k < s; k++)
    {
        x = congruentia_multiplica(x, x, n);
        si (x == n - I)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

b32
congruentia_est_primus (
    i32 n)
{
    i32 d;
    i32 s = ZEPHYRUM;

    si (n < II)
    {
        redde FALSUM;
    }
    si (n < IV)
    {
        redde VERUM;
    }
    si (n % II == ZEPHYRUM)
    {
        redde FALSUM;
    }
    d = n - I;
    dum (d % II == ZEPHYRUM)
    {
        d /= II;
        s++;
    }
    redde _testis(n, II, d, s) && _testis(n, VII, d, s)
        && _testis(n, LXI, d, s);
}

i32
congruentia_primus_infra (
    i32 limes)
{
    i32 n;

    si (limes <= II)
    {
        redde ZEPHYRUM;
    }
    si (limes == III)
    {
        redde II;
    }
    /* impar maximus < limes */
    n = (limes - I) % II == ZEPHYRUM ? limes - II : limes - I;
    dum (n >= III)
    {
        si (congruentia_est_primus(n))
        {
            redde n;
        }
        n -= II;
    }
    redde II;
}


/* ==================================================
 * Reconstructio Sinica
 * ================================================== */

b32
congruentia_restitue (
    constans i32* residua,
    constans i32* moduli,
             i32  numerus,
             b32  symmetricus,
         Piscina* piscina,
          Magnus* exitus)
{
    Magnus x;
    Magnus productum;
       i32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        si (moduli[k] < II || residua[k] >= moduli[k])
        {
            redde FALSUM;
        }
    }
    si (numerus == ZEPHYRUM)
    {
        *exitus = magnus_ex_s64(ZEPHYRUM);
        redde VERUM;
    }
    /* Garner: x_k = x_(k-1) + M_(k-1) t, t = (r_k - x_(k-1)) M^-1 mod
     * m_k; M^-1 existit sse moduli coprimi */
    x          = magnus_ex_s64((s64)residua[ZEPHYRUM]);
    productum  = magnus_ex_s64((s64)moduli[ZEPHYRUM]);
    per (k = I; k < numerus; k++)
    {
        i32 m = moduli[k];
        i32 inversa;
        i32 t;

        si (!congruentia_inversa(magnus_residuum_parvum(productum, m),
            m,
            &inversa))
        {
            redde FALSUM;
        }
        t = congruentia_multiplica(congruentia_subtrahe(residua[k],
            magnus_residuum_parvum(x, m), m), inversa, m);
        x = magnus_adde(x, magnus_multiplica(productum, magnus_ex_s64(
            (s64)t), piscina), piscina);
        productum = magnus_multiplica(productum, magnus_ex_s64((s64)m),
            piscina);
    }
    /* symmetricus: x > M/2 sse 2x > M */
    si (   symmetricus
        && magnus_compara(magnus_multiplica(x, magnus_ex_s64(II),
        piscina),
            productum) > ZEPHYRUM)
    {
        x = magnus_subtrahe(x, productum, piscina);
    }
    *exitus = x;
    redde VERUM;
}
#undef _testis
/* lib/chorda_aedificator.c: statica per plagulam renominata */
#define _appendere_interna _appendere_interna_chorda_aedificator
#define _crescere _crescere_chorda_aedificator
#define _evadere_json _evadere_json_chorda_aedificator
#define _format_duplex _format_duplex_chorda_aedificator
#define _format_integer_i32 _format_integer_i32_chorda_aedificator
#define _format_integer_s32 _format_integer_s32_chorda_aedificator
#define _proxima_capacitas _proxima_capacitas_chorda_aedificator
#line 1 "lib/chorda_aedificator.c"


#include <stdio.h>
#include <string.h>


/* ==================================================
 * Structura ChordaAedificator - Interna
 * ================================================== */

structura ChordaAedificator {
                i8* buffer;
    memoriae_index  capacitas;
    memoriae_index  offset;
           Piscina* piscina;
               i32  indentatio_gradus;
};


/* ==================================================
 * ADIUTORES INTERNI
 * ================================================== */

interior memoriae_index
_proxima_capacitas (
    memoriae_index nunc)
{
    /* Duplica capacitatem donec satis habeamus */
    redde nunc > ZEPHYRUM ? nunc * II : XVI;
}

interior b32
_crescere (
    ChordaAedificator* aedificator,
       memoriae_index  necessaria)
{
    memoriae_index  capacitas_nova;
                i8* buffer_novum;

    capacitas_nova = aedificator->capacitas;
    dum (capacitas_nova < necessaria)
    {
        capacitas_nova = _proxima_capacitas(capacitas_nova);
    }

    /* AMPLIATIO primum (2026-10-21): buffer allocatio ultima aut sola
     * alvei est - augetur sine copia, buffer vetus non relinquitur
     * (duplicatio in arena olim ~II x finalem otiosum relinquebat).
     * NIHIL = non potest: allocare et copiare ut antea. */
    buffer_novum = (i8*)piscina_conari_ampliare(aedificator->piscina,
        aedificator->buffer, aedificator->capacitas, capacitas_nova);
    si (buffer_novum != NIHIL)
    {
        aedificator->buffer     = buffer_novum;
        aedificator->capacitas  = capacitas_nova;
        redde VERUM;
    }

    buffer_novum = (i8*)piscina_allocare(aedificator->piscina,
        capacitas_nova);
    si (!buffer_novum) redde FALSUM;

    si (aedificator->buffer && aedificator->offset > ZEPHYRUM)
    {
        memcpy(buffer_novum, aedificator->buffer, aedificator->offset);
    }

    aedificator->buffer     = buffer_novum;
    aedificator->capacitas  = capacitas_nova;

    redde VERUM;
}

interior b32
_appendere_interna (
    ChordaAedificator* aedificator,
          constans i8* datum,
       memoriae_index  mensura)
{
    memoriae_index necessaria;
    memoriae_index locus;
               b32 intra;

    /* Appendix vacua bona est */
    si (!aedificator || !datum || mensura == ZEPHYRUM)
    {
        redde mensura == ZEPHYRUM;
    }

    necessaria = aedificator->offset + mensura;

    si (necessaria > aedificator->capacitas)
    {
        /* APPENDIX SUI (spectatio aedificatoris ipsius): crescentia
         * buffer movere potest (piscina_conari_ampliare via II
         * liberat vetus), ergo fons ut offset servatur et post
         * crescentiam re-derivatur */
        intra = (   aedificator->buffer != NIHIL
                 && datum >= aedificator->buffer
                 && datum < aedificator->buffer
                     + aedificator->capacitas);
        locus = intra ? (memoriae_index)(datum - aedificator->buffer)
                      : ZEPHYRUM;
        si (!_crescere(aedificator, necessaria)) redde FALSUM;
        si (intra)
        {
            datum = aedificator->buffer + locus;
        }
    }

    memcpy(aedificator->buffer + aedificator->offset, datum, mensura);
    aedificator->offset += mensura;

    redde VERUM;
}

/* Formata integrum signatum ad buffer
 * Vocans praebet buffer, debet esse >= 32 bytes (tutus pro s32) */
interior memoriae_index
_format_integer_s32 (
               s32  n,
                i8* buffer,
    memoriae_index  capacitas)
{
            character cstr[CXXXII];
                  s32 mensura_signed;
       memoriae_index mensura;

    mensura_signed = snprintf(cstr, (memoriae_index)magnitudo(cstr),
        "%d", n);
    si (mensura_signed < ZEPHYRUM) redde ZEPHYRUM;

    mensura = (memoriae_index)mensura_signed;
    si (mensura >= capacitas) redde ZEPHYRUM;

    memcpy(buffer, cstr, mensura);
    redde mensura;
}

interior memoriae_index
_format_integer_i32 (
               i32  n,
                i8* buffer,
    memoriae_index  capacitas)
{
         character cstr[CXXXII];
               s32 mensura_signed;
    memoriae_index mensura;

    mensura_signed = snprintf(cstr, (memoriae_index)magnitudo(cstr),
        "%u", n);
    si (mensura_signed < ZEPHYRUM) redde ZEPHYRUM;

    mensura = (memoriae_index)mensura_signed;
    si (mensura >= capacitas) redde ZEPHYRUM;

    memcpy(buffer, cstr, mensura);
    redde mensura;
}

interior memoriae_index
_format_duplex (
               f64  n,
               i32  decimales,
                i8* buffer,
    memoriae_index  capacitas)
{
         character cstr[CXXXII];
         character formatalis[XVI];
               s32 mensura_signed;
    memoriae_index mensura;

    snprintf(formatalis, (memoriae_index)magnitudo(formatalis),
        "%%.%df", decimales);
    mensura_signed = snprintf(cstr, (memoriae_index)magnitudo(cstr),
        formatalis, n);

    si (mensura_signed < ZEPHYRUM) redde ZEPHYRUM;

    mensura = (memoriae_index)mensura_signed;
    si (mensura >= capacitas) redde ZEPHYRUM;

    memcpy(buffer, cstr, mensura);
    redde mensura;
}

/* Effugium chordae JSON
 * Tractat: citationem, virgulam inversam, characteres imperantes
 * Vocans praebet buffer */
interior memoriae_index
_evadere_json (
       constans i8* input,
    memoriae_index  mensura,
                i8* output,
    memoriae_index  capacitas_output)
{
          memoriae_index  index_input;
          memoriae_index  index_output;
               character  c;
    insignatus character  u;
      constans character* hex = "0123456789abcdef";

    index_input   = ZEPHYRUM;
    index_output  = ZEPHYRUM;

    dum (index_input < mensura && index_output < capacitas_output - I)
    {
        c = (character)input[index_input];

        si (c == '"')
        {
            si (index_output + II > capacitas_output) redde ZEPHYRUM;
            output[index_output++] = '\\';
            output[index_output++] = '"';
        }
        alioquin si (c == '\\')
        {
            si (index_output + II > capacitas_output) redde ZEPHYRUM;
            output[index_output++] = '\\';
            output[index_output++] = '\\';
        }
        alioquin si (c == '\n')
        {
            si (index_output + II > capacitas_output) redde ZEPHYRUM;
            output[index_output++] = '\\';
            output[index_output++] = 'n';
        }
        alioquin si (c == '\r')
        {
            si (index_output + II > capacitas_output) redde ZEPHYRUM;
            output[index_output++] = '\\';
            output[index_output++] = 'r';
        }
        alioquin si (c == '\t')
        {
            si (index_output + II > capacitas_output) redde ZEPHYRUM;
            output[index_output++] = '\\';
            output[index_output++] = 't';
        }
        alioquin si (   (insignatus character)c < 0x20
                     || (insignatus character)c == 0x7F)
        {
            /* Alii characteres imperantes ut \u00xx. REGULA JSON per
             * se, non ctype (2026-09-22): iscntrl((signed char)c)
             * erat UB pro octetis >= 0x80 (valor negativus non EOF)
             * et a locale pendebat. DEL (0x7F) effugitur ut olim -
             * scriptura immutata. */
            u = (insignatus character)c;
            si (index_output + VI > capacitas_output)
            {
                redde ZEPHYRUM;
            }
            output[index_output++] = '\\';
            output[index_output++] = 'u';
            output[index_output++] = '0';
            output[index_output++] = '0';
            output[index_output++] = (i8)hex[(u >> IV) & 0xF];
            output[index_output++] = (i8)hex[u & 0xF];
        }
        alioquin
        {
            output[index_output++] = (i8)c;
        }

        index_input++;
    }

    redde index_output;
}


/* ==================================================
 * Creatio
 * ================================================== */

ChordaAedificator*
chorda_aedificator_creare (
           Piscina* piscina,
    memoriae_index  capacitas_initialis)
{
    ChordaAedificator* aedificator;
                   i8* buffer;

    si (!piscina || capacitas_initialis == ZEPHYRUM) redde NIHIL;

    aedificator = (ChordaAedificator*)piscina_allocare(
                                        piscina,
                                        magnitudo(ChordaAedificator));
    si (!aedificator) redde NIHIL;

    buffer = (i8*)piscina_allocare(piscina, capacitas_initialis);
    si (!buffer) redde NIHIL;

    aedificator->buffer             = buffer;
    aedificator->capacitas          = capacitas_initialis;
    aedificator->offset             = ZEPHYRUM;
    aedificator->piscina            = piscina;
    aedificator->indentatio_gradus  = ZEPHYRUM;

    redde aedificator;
}


/* ==================================================
 * Destructio
 * ================================================== */

vacuum
chorda_aedificator_destruere (
    ChordaAedificator* aedificator)
{
    /* Piscina possidet memoriam; solum liberamus structuram */
    si (aedificator)
    {
        /* Nota: buffer etiam allocatus ex piscina,
		 * ergo liberabitur quando piscina destruitur */
    }
}


/* ==================================================
 * Appendere - Character
 * ================================================== */

b32
chorda_aedificator_appendere_character (
    ChordaAedificator* aedificator,
            character  c)
{
    i8 ch = (i8)c;

    /* VIA RAPIDA (budget B1 C5, 2026-10-28): octetus unus cum spatium
     * adest - scriptio directa, non memcpy unius octeti per stubum
     * (444 ex 1940 exemplis _appendere_interna in arbor_plagula).
     * Spatium deest aut aedificator vacuus -> via communis (crescentia,
     * appendix sui). */
    si (   aedificator != NIHIL && aedificator->buffer != NIHIL
        && aedificator->offset < aedificator->capacitas)
    {
        aedificator->buffer[aedificator->offset]  = ch;
        aedificator->offset                       += I;
        redde VERUM;
    }
    redde _appendere_interna(aedificator, &ch, I);
}


/* ==================================================
 * Appendere - Chordae
 * ================================================== */

b32
chorda_aedificator_appendere_literis (
     ChordaAedificator* aedificator,
    constans character* cstr)
{
    memoriae_index mensura;

    si (!aedificator || !cstr) redde FALSUM;

    mensura = strlen(cstr);
    redde _appendere_interna(aedificator, (constans i8*)cstr, mensura);
}

b32
chorda_aedificator_appendere_chorda (
    ChordaAedificator* aedificator,
               chorda  s)
{
    si (!aedificator || !s.datum) redde FALSUM;

    redde _appendere_interna(aedificator, s.datum, s.mensura);
}


/* ==================================================
 * Appendere - Numeri
 * ================================================== */

b32
chorda_aedificator_appendere_s32 (
    ChordaAedificator* aedificator,
                  s32  n)
{
                i8 buffer[CXXXII];
    memoriae_index mensura;

    si (!aedificator) redde FALSUM;

    mensura = _format_integer_s32(n, buffer, magnitudo(buffer));
    si (mensura == ZEPHYRUM) redde FALSUM;

    redde _appendere_interna(aedificator, buffer, mensura);
}

b32
chorda_aedificator_appendere_i32 (
    ChordaAedificator* aedificator,
                  i32  n)
{
                i8 buffer[CXXXII];
    memoriae_index mensura;

    si (!aedificator) redde FALSUM;

    mensura = _format_integer_i32(n, buffer, magnitudo(buffer));
    si (mensura == ZEPHYRUM) redde FALSUM;

    redde _appendere_interna(aedificator, buffer, mensura);
}

b32
chorda_aedificator_appendere_f64 (
    ChordaAedificator* aedificator,
                  f64  n,
                  i32  decimales)
{
                i8 buffer[CXXXII];
    memoriae_index mensura;

    si (!aedificator || decimales < ZEPHYRUM || decimales > XXX)
    {
        redde FALSUM;
    }

    mensura = _format_duplex(n, decimales, buffer, magnitudo(buffer));
    si (mensura == ZEPHYRUM) redde FALSUM;

    redde _appendere_interna(aedificator, buffer, mensura);
}

b32
chorda_aedificator_appendere_repetita (
     ChordaAedificator* aedificator,
             character  c,
                   i32  numerus)
{
    i32 i;

    /* numerus i32 insignatus - custodia negativi mortua remota
	 * (2026-07-17); familia indentationis non-negativa per push/pop */
    si (!aedificator) redde FALSUM;

    si (numerus == ZEPHYRUM) redde VERUM;

    per (i = ZEPHYRUM; i < numerus; i++)
    {
        si (!chorda_aedificator_appendere_character(aedificator, c))
        {
            redde FALSUM;
        }
    }

    redde VERUM;
}

b32
chorda_aedificator_appendere_hex_i32 (
    ChordaAedificator* aedificator,
                  i32  n)
{
             character buffer[XVI];
                   s32 mensura_signed;
        memoriae_index mensura;

    si (!aedificator) redde FALSUM;

    mensura_signed = snprintf(buffer, magnitudo(buffer), "%x", n);
    si (mensura_signed < ZEPHYRUM) redde FALSUM;

    mensura = (memoriae_index)mensura_signed;

    redde _appendere_interna(aedificator, (i8*)buffer, mensura);
}


/* ==================================================
 * Appendere - Evasus
 * ================================================== */

b32
chorda_aedificator_appendere_evasus_json (
    ChordaAedificator* aedificator,
               chorda  s)
{
                i8  buffer[D];  /* Buffer in acervo pro effugiis parvis */
                i8* output_buffer;
    memoriae_index  mensura_evasus;
    memoriae_index  necessaria;

    si (!aedificator)
    {
        redde FALSUM;
    }
    /* chorda vacua (datum quodvis, etiam NIHIL - forma domus): nihil
     * addendum, SUCCESSUS. Olim FALSUM: _evadere_json nullos octetos
     * scriptos ut defectum reddebat (2026-09-22). */
    si (s.mensura == ZEPHYRUM)
    {
        redde VERUM;
    }
    si (!s.datum)
    {
        redde FALSUM;
    }

    /* Pessimus casus: omnis character fit \uXXXX (6 bytes) */
    necessaria = s.mensura * VI;

    si (necessaria <= magnitudo(buffer))
    {
        output_buffer = buffer;
    }
    alioquin
    {
        output_buffer = (i8*)piscina_allocare(aedificator->piscina,
            necessaria);
        si (!output_buffer) redde FALSUM;
    }

    mensura_evasus = _evadere_json(s.datum, s.mensura, output_buffer,
        necessaria);
    si (mensura_evasus == ZEPHYRUM)
    {
        redde FALSUM;
    }

    redde _appendere_interna(aedificator, output_buffer,
        mensura_evasus);
}

b32
chorda_aedificator_appendere_literis_evasus_json (
     ChordaAedificator* aedificator,
    constans character* cstr)
{
    memoriae_index  mensura;
                i8* buffer_temporalis;
            chorda  s;
               b32  result;

    si (!cstr || !aedificator) redde FALSUM;

    mensura = strlen(cstr);
    /* "" = successus, nihil additum (piscina_allocare(0) NIHIL
     * reddit - olim FALSUM, 2026-09-22) */
    si (mensura == ZEPHYRUM)
    {
        redde VERUM;
    }
    buffer_temporalis = (i8*)piscina_allocare(aedificator->piscina,
        mensura);
    si (!buffer_temporalis) redde FALSUM;

    memcpy(buffer_temporalis, cstr, mensura);
    s.datum    = buffer_temporalis;
    s.mensura  = (i32)mensura;

    result = chorda_aedificator_appendere_evasus_json(aedificator, s);
    redde result;
}


/* ==================================================
 * Appendere - Spatium Album/Structura
 * ================================================== */

b32
chorda_aedificator_appendere_lineam_novam (
    ChordaAedificator* aedificator)
{
    si (!aedificator) redde FALSUM;

    redde chorda_aedificator_appendere_character(aedificator, '\n');
}

b32
chorda_aedificator_appendere_indentationem (
    ChordaAedificator* aedificator,
                  i32  gradus)
{
    i32 i;
    i32 spatia;

    /* gradus i32 insignatus - custodia negativi mortua remota
	 * (2026-07-17); gradus tractatus <= M per push, pop ad zephyrum
	 * sistit */
    si (!aedificator) redde FALSUM;

    spatia = gradus * CHORDA_AEDIFICATOR_INDENTATIO_SPATIA;

    per (i = ZEPHYRUM; i < spatia; i++)
    {
        si (!chorda_aedificator_appendere_character(aedificator, ' '))
        {
            redde FALSUM;
        }
    }

    redde VERUM;
}


/* ==================================================
 * Indentationis Observatio
 * ================================================== */

vacuum
chorda_aedificator_push_indentationem (
    ChordaAedificator* aedificator)
{
    si (aedificator && aedificator->indentatio_gradus < M)
    {
        aedificator->indentatio_gradus++;
    }
}

vacuum
chorda_aedificator_pop_indentationem (
    ChordaAedificator* aedificator)
{
    si (aedificator && aedificator->indentatio_gradus > ZEPHYRUM)
    {
        aedificator->indentatio_gradus--;
    }
}

i32
chorda_aedificator_indentatio_gradus (
    ChordaAedificator* aedificator)
{
    redde aedificator ? aedificator->indentatio_gradus : ZEPHYRUM;
}


/* ==================================================
 * Quaestio
 * ================================================== */

memoriae_index
chorda_aedificator_longitudo (
    ChordaAedificator* aedificator)
{
    redde aedificator ? aedificator->offset : ZEPHYRUM;
}

vacuum
chorda_aedificator_truncare (
    ChordaAedificator* aedificator,
       memoriae_index  longitudo_nova)
{
    si (aedificator == NIHIL)
    {
        redde;
    }
    si (longitudo_nova < aedificator->offset)
    {
        aedificator->offset = longitudo_nova;
    }
}

chorda
chorda_aedificator_spectare (
    ChordaAedificator* aedificator)
{
    chorda result;

    si (!aedificator || !aedificator->buffer)
    {
        result.mensura  = ZEPHYRUM;
        result.datum    = NIHIL;
    }
    alioquin
    {
        result.mensura  = (i32)aedificator->offset;
        result.datum    = aedificator->buffer;
    }

    redde result;
}


/* ==================================================
 * Cyclus Vitae
 * ================================================== */

vacuum
chorda_aedificator_reset (
    ChordaAedificator* aedificator)
{
    si (!aedificator) redde;

    aedificator->offset             = ZEPHYRUM;
    aedificator->indentatio_gradus  = ZEPHYRUM;
}

chorda
chorda_aedificator_finire (
    ChordaAedificator* aedificator)
{
    chorda result;

    si (!aedificator)
    {
        result.mensura  = ZEPHYRUM;
        result.datum    = NIHIL;
        redde result;
    }

    result.mensura  = (i32)aedificator->offset;
    result.datum    = aedificator->buffer;

    redde result;
}
#undef _appendere_interna
#undef _crescere
#undef _evadere_json
#undef _format_duplex
#undef _format_integer_i32
#undef _format_integer_s32
#undef _proxima_capacitas
#line 1 "knotapel/demo_137_g3_rotated_slicing/main.c"
/*
 * KNOTAPEL DEMO 137: the mechanism of the G3 answer
 * =================================================
 *
 * Plan: plan.md (v3, after two design reviews before any data). This
 * file is T0: the generators of the four families (A, B, C, R3) and of
 * the positive-control search grid, and the costs that decide nothing
 * alone: M0 (OPTIMUS, conatus 16, limen 0, default semen), M0* (best of
 * OPTIMUS at conatus 1000 over 4 semen values and the partition trees)
 * and the spread of M0 over 8 semen values, which fixes tau per family.
 * No M1, M1w, M2 or M2w is computed here.
 *
 * Costs are log2 of exact multiplications. Every cost is recomputed by
 * the demo's own order evaluator (eval_order): it takes a sequence of
 * pairwise steps and adds 2^|open(a) u open(b)| per step into an exact
 * binary integer (Cost, 768 bits), so no sum saturates. Where
 * contractio's own sumptus is not saturated, the two must agree
 * exactly (checked on every order).
 *
 * Exact choice above 2^64 (found at T0): contractio's OPTIMUS compares
 * saturated sums, so when every candidate costs >= 2^64 - 1 it keeps
 * the first one, not the cheapest. optimus_steps keeps the library's
 * winner when it is below 2^64 - 1 (then it is the exact optimum) and
 * otherwise builds each candidate alone and picks by exact cost - the
 * plan's definition ("cheapest by exact multiplications"), implemented
 * past the library's saturation. The forced path is cross-checked
 * against the library on every unsaturated conatus-16 family call.
 *
 * Partition tree (review II M3): for the rows cut ({TL, TR} | {BL, BR})
 * and the columns cut ({TL, BL} | {TR, BR}), each half is ordered by
 * OPTIMUS (M0's options) as a closed network of its internal edges only
 * (cut legs fixed = removed), the order is re-costed by eval_order with
 * the cut legs open, and the two half results are joined in one last
 * step. M0* takes the cheaper cut. (Reading of "the tree induced by the
 * quadrant partition": both cuts, cheaper one.)
 *
 * Registered here (T0 amendments to plan.md):
 *   streams   sors_seminare(semen 137, series = FNV-1a 64 of the int
 *             tuple (family, parameters..., seed index)); structure
 *             draws from sors_derivare(base, 1); values (T1) will use
 *             sors_derivare(base, 2), so values never move structure.
 *   M0        semen 2026 (CONTRACTIO_SEMEN_ORDINARIUM), conatus 16.
 *   spread    conatus 16, semen 2026 .. 2033 (M0 is the first).
 *   M0*       conatus 1000, semen 2026 .. 2029; plus both partition
 *             trees.
 *   tau       per (family, size): max(1 bit, 2 x the largest spread
 *             over that size's 3 seeds) (Fran 2026-11-06, option 1;
 *             was per family).
 *   B, C      diagonal edges created all TL-BR first (k ascending),
 *             then all TR-BL; tensors TL_1..TL_m, TR_.., BL_.., BR_...
 *   search    c = 1: side edge j uses pair (j mod lambda); the leg cap
 *             of 16 cannot bind (max legs = lambda + s_tb + s_lr +
 *             2 intra <= 6 + 4 + 4 + 2), resamples are counted anyway.
 *   R3        top half = the first-level part holding vertex 0; TL = the
 *             top part holding the lowest top vertex; orientation O1 =
 *             BL holds the lowest bottom vertex, O2 the other; choose
 *             max lambda, then smaller columns cut, then O1.
 *
 * House libraries: piscina, sors, contractio, hence latina.h: Roman
 * numerals and Latin keywords are macros (never name a variable I, V,
 * X, L, C, D, M, or per, si, dum, ...). i32/i64 are UNSIGNED.
 * Build and run from the repo root:
 *   ./bin/aedilis knotapel/demo_137_g3_rotated_slicing/main.c &&
 *   bash build/aedilis/main/struere.sh && ./build/aedilis/main/main
 * D137_TEMPORA=1 prints times; D137_LINEAE=1 prints every search
 * network; D137_PARS=families|search runs one part of T0.
 *
 * T1 (D137_PARS=t1; plan.md "T1 conventions" C1-C6): the machinery and
 * its checks - state tables and eigenvalues, survivors and shape counts
 * (A2), the network of a slice, cost tables by OPTIMUS or by the subset
 * DP, join slicing, the sums of C3, an executor that builds every slice
 * from its own basis tuple and runs it on a counting ring (P1, P2), DP
 * checks, the oracle dump (D137_ORACULUM=path) and grid timing on shadow
 * networks. D137_T1=a2|dp|gadgets|fixtures|timing runs one section. Without
 * D137_PARS the output is T0's, unchanged. No M1, M1w, M2 or M2w of a
 * registered family instance or search network is computed.
 *
 * T2 (D137_PARS=t2; plan.md "T2 conventions" C7-C11): the registered
 * search grid, every contraction by the subset DP; P3, P6, P7.
 * D137_T2_PARS="w W" with D137_T2_ACTA=path computes the networks with
 * idx mod W = w and writes their records; D137_T2_ACTA alone prints the
 * report from the records; neither computes and reports in one process
 * (about an hour). D137_ORACULUM=path adds the oracle dump (C11).
 *
 * T3 (D137_PARS=t3; plan.md "T3 conventions" C12-C21): the families -
 * M1, M1w, the floor, join prices, all-join bounds, exact M2 and greedy
 * M2w where the plan asks, apex and slab, and P1 / P2 on the executed
 * instances. D137_T3_FAM=A|B|C|R3 runs one family;
 * D137_T3_SINE_EXSECUTIONE=1 skips the executions.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>






#define MAXT 200            /* tensors */
#define MAXE 512            /* edges (indices) */
#define BW 8                /* bitset words: MAXE / 64 */
#define CW 12               /* cost words: exponents < 768 */
#define MAXP 32             /* crossing pairs */

#define Q_TL 0
#define Q_TR 1
#define Q_BL 2
#define Q_BR 3

#define SEMEN_D137 137
#define CONATUS_M0 16
#define CONATUS_STAR 1000
#define SEMEN_BASE 2026
#define NUM_SPREAD 8
#define NUM_STAR 4
#define LEG_CAP 16

#define FAM_A 1
#define FAM_B 2
#define FAM_C 3
#define FAM_R3 4
#define FAM_SEARCH 5

static int show_times = 0;
static int show_lines = 0;

static void
fatal (
    const char *msg)
{
    printf("  FATAL: %s\n", msg);
    exit(1);
}

static double
seconds_since (
    clock_t start)
{
    return (double)(clock() - start) / (double)CLOCKS_PER_SEC;
}

/* ---------- networks ---------- */

typedef struct {
    int nt;                     /* tensors */
    int ne;                     /* edges = binary indices */
    int quad[MAXT];
    int ea[MAXE];
    int eb[MAXE];
    int npair;                  /* lambda */
    int pair_d1[MAXP];          /* TL-BR edge of pair k */
    int pair_d2[MAXP];          /* TR-BL edge of pair k */
    int n_d1;                   /* all TL-BR edges */
    int n_d2;                   /* all TR-BL edges */
} Net;

static void
net_clear (
    Net *n)
{
    memset(n, 0, sizeof(*n));
}

static int
add_tensor (
    Net *n,
    int  quad)
{
    if (n->nt >= MAXT) fatal("too many tensors");
    n->quad[n->nt] = quad;
    return n->nt++;
}

static int
add_edge (
    Net *n,
    int  a,
    int  b)
{
    if (a == b) fatal("self-loop");
    if (n->ne >= MAXE) fatal("too many edges");
    n->ea[n->ne] = a;
    n->eb[n->ne] = b;
    return n->ne++;
}

static int
quad_top (int q) { return q == Q_TL || q == Q_TR; }

static int
quad_left (int q) { return q == Q_TL || q == Q_BL; }

static int
is_d1 (const Net *n, int e)
{
    int qa = n->quad[n->ea[e]], qb = n->quad[n->eb[e]];
    return (qa == Q_TL && qb == Q_BR) || (qa == Q_BR && qb == Q_TL);
}

static int
is_d2 (const Net *n, int e)
{
    int qa = n->quad[n->ea[e]], qb = n->quad[n->eb[e]];
    return (qa == Q_TR && qb == Q_BL) || (qa == Q_BL && qb == Q_TR);
}

static int
cut_rows (
    const Net *n)
{
    int e, c = 0;

    for (e = 0; e < n->ne; e++)
        if (quad_top(n->quad[n->ea[e]]) != quad_top(n->quad[n->eb[e]])) c++;
    return c;
}

static int
cut_cols (
    const Net *n)
{
    int e, c = 0;

    for (e = 0; e < n->ne; e++)
        if (quad_left(n->quad[n->ea[e]]) != quad_left(n->quad[n->eb[e]])) c++;
    return c;
}

static void
count_diagonals (
    Net *n)
{
    int e;

    n->n_d1 = n->n_d2 = 0;
    for (e = 0; e < n->ne; e++) {
        if (is_d1(n, e)) n->n_d1++;
        if (is_d2(n, e)) n->n_d2++;
    }
}

static int
max_legs (
    const Net *n)
{
    int deg[MAXT];
    int e, t, mx = 0;

    memset(deg, 0, sizeof(deg));
    for (e = 0; e < n->ne; e++) {
        deg[n->ea[e]]++;
        deg[n->eb[e]]++;
    }
    for (t = 0; t < n->nt; t++) if (deg[t] > mx) mx = deg[t];
    return mx;
}

/* every pair really is (TL-BR, TR-BL), no edge used twice */
static void
check_pairs (
    const Net *n)
{
    int used[MAXE];
    int k;

    memset(used, 0, sizeof(used));
    for (k = 0; k < n->npair; k++) {
        if (!is_d1(n, n->pair_d1[k])) fatal("pair: first edge not TL-BR");
        if (!is_d2(n, n->pair_d2[k])) fatal("pair: second edge not TR-BL");
        if (used[n->pair_d1[k]]++ || used[n->pair_d2[k]]++)
            fatal("pair: edge used twice");
    }
}

/* ---------- exact costs ---------- */

typedef struct {
    unsigned long w[CW];
} Cost;

typedef struct {
    unsigned long w[BW];
} Bits;

static void
cost_zero (Cost *c) { memset(c, 0, sizeof(*c)); }

static void
cost_add_pow2 (
    Cost *c,
    int   k)
{
    int i = k / 64;
    unsigned long add = 1UL << (k % 64);

    if (k < 0 || i >= CW) fatal("cost exponent out of range");
    while (i < CW) {
        unsigned long old = c->w[i];
        c->w[i] = old + add;
        if (c->w[i] >= old) return;
        add = 1UL;
        i++;
    }
    fatal("cost overflow");
}

static int
cost_cmp (
    const Cost *a,
    const Cost *b)
{
    int i;

    for (i = CW - 1; i >= 0; i--) {
        if (a->w[i] < b->w[i]) return -1;
        if (a->w[i] > b->w[i]) return 1;
    }
    return 0;
}

static double
cost_log2 (
    const Cost *c)
{
    int i;
    double v;

    for (i = CW - 1; i >= 0 && c->w[i] == 0; i--) {}
    if (i < 0) return -1.0;     /* zero cost (no steps) */
    v = (double)c->w[i];
    if (i > 0) v += (double)c->w[i - 1] / 18446744073709551616.0;
    return log2(v) + 64.0 * (double)i;
}

/* the cost fits one word: return it in *out */
static int
cost_word (
    const Cost    *c,
    unsigned long *out)
{
    int i;

    for (i = 1; i < CW; i++) if (c->w[i] != 0) return 0;
    *out = c->w[0];
    return 1;
}

static int
bits_count (
    const Bits *b)
{
    int i, n = 0;

    for (i = 0; i < BW; i++) {
        unsigned long w = b->w[i];
        while (w != 0) {
            w &= w - 1;
            n++;
        }
    }
    return n;
}

/*
 * The order evaluator. Steps j = 0 .. nsteps-1 join nodes sa[j], sb[j];
 * node t < nt is tensor t (open legs = its incident edges), node nt + j
 * is the result of step j (open = symmetric difference). Cost adds
 * 2^|open(a) u open(b)| per step. Every node may be consumed once.
 * sel != NIHIL: only edges with both endpoints selected are legs (the
 * closed subnetwork of a half, cut legs fixed); NIHIL = every edge.
 */
static void
eval_order_sel (
    const Net *n,
    const int *sel,
    int        nsteps,
    const int *sa,
    const int *sb,
    Cost      *out)
{
    static Bits open[2 * MAXT];
    static char used[2 * MAXT];
    int e, j, i;

    if (n->nt + nsteps > 2 * MAXT) fatal("eval_order: too many nodes");
    memset(open, 0, sizeof(Bits) * (size_t)(n->nt + nsteps));
    memset(used, 0, (size_t)(n->nt + nsteps));
    for (e = 0; e < n->ne; e++) {
        if (sel != NIHIL && !(sel[n->ea[e]] && sel[n->eb[e]])) continue;
        open[n->ea[e]].w[e / 64] |= 1UL << (e % 64);
        open[n->eb[e]].w[e / 64] |= 1UL << (e % 64);
    }
    cost_zero(out);
    for (j = 0; j < nsteps; j++) {
        Bits u;
        int a = sa[j], b = sb[j];

        if (a < 0 || b < 0 || a >= n->nt + j || b >= n->nt + j || a == b)
            fatal("eval_order: bad step");
        if (used[a] || used[b]) fatal("eval_order: node used twice");
        used[a] = used[b] = 1;
        for (i = 0; i < BW; i++) {
            u.w[i] = open[a].w[i] | open[b].w[i];
            open[n->nt + j].w[i] = open[a].w[i] ^ open[b].w[i];
        }
        cost_add_pow2(out, bits_count(&u));
    }
}

static void
eval_order (
    const Net *n,
    int        nsteps,
    const int *sa,
    const int *sb,
    Cost      *out)
{
    eval_order_sel(n, NIHIL, nsteps, sa, sb, out);
}

/* ---------- contractio orders ---------- */

static int sat_calls = 0;       /* OPTIMUS winners saturated (>= 2^64 - 1) */
static double sat_gain_max = 0; /* bits the exact choice saved there */
static int verify_calls = 0;    /* unsaturated calls checked by forced candidates */
static ContractioSumptus last_sum;  /* sumptus of the last winner (T3: apex, slab) */

/* steps of an ordo in global tensor numbering; results n->nt + j */
static int
ordo_steps (
    const Net            *n,
    const ContractioOrdo *ordo,
    const int            *tens_map,
    int                   nl,
    int                  *sa,
    int                  *sb)
{
    int g = (int)contractio_ordo_gradus_numerus(ordo), k, j;

    if (g != nl - 1) fatal("step count");
    for (k = 0; k < g; k++) {
        i32 l, rr, ef;
        int x[2];
        if (!contractio_ordo_gradus(ordo, (i32)k, &l, &rr, &ef))
            fatal("ordo_gradus");
        if ((int)ef != nl + k) fatal("intermediate numbering");
        x[0] = (int)l;
        x[1] = (int)rr;
        for (j = 0; j < 2; j++)
            x[j] = x[j] < nl ? tens_map[x[j]] : n->nt + (x[j] - nl);
        sa[k] = x[0];
        sb[k] = x[1];
    }
    return g;
}

static ContractioOrdo *
order_once (
    ContractioRete *r,
    int             conatus,
    unsigned long   semen,
    int             candidatus,
    Piscina        *pool)
{
    ContractioOptiones o = contractio_optiones_ordinariae();
    ContractioOrdo *ordo;

    o.methodus = CONTRACTIO_OPTIMUS;
    o.conatus = (i32)conatus;
    o.semen = (i64)semen;
    o.limen = 0;
    o.candidatus = (i32)candidatus;
    ordo = contractio_ordinare(r, &o, pool);
    if (ordo == NIHIL) fatal("contractio_ordinare refused");
    return ordo;
}

/*
 * OPTIMUS's cheapest candidate by EXACT multiplications, on the tensors
 * with sel[t] != 0 and the edges with both endpoints selected (index per
 * edge in edge order, tensors in global order). Appends the steps to
 * sa/sb in global numbering (first new node = n->nt + *nsteps) and
 * returns the root node (a tensor if only one is selected).
 *
 * contractio compares saturated i64 sums: at or above 2^64 - 1 its
 * winner is a tie-break (the first saturating candidate). If the
 * library winner is below that, it is already the exact optimum (every
 * saturated candidate costs more) and is kept. Otherwise each candidate
 * k = 1 .. 3 + conatus is built alone (candidatus = k gives the same
 * order as inside the full run: candidate k depends only on semen and
 * k), costed by eval_order_sel, and the least by (exact multiplications,
 * octeti, k) wins - _melior's key with the first term exact. verify:
 * run the forced loop on unsaturated calls too and require the same
 * exact cost (checks the forced path itself).
 */
static int
optimus_steps (
    const Net          *n,
    const int          *sel,
    int                 conatus,
    unsigned long       semen,
    int                 verify,
    Piscina            *pool,
    int                *sa,
    int                *sb,
    int                *nsteps,
    ContractioSumptus  *sum_out)
{
    static int la[2 * MAXT], lb[2 * MAXT], ta[2 * MAXT], tb[2 * MAXT];
    static int fa[2 * MAXT], fb[2 * MAXT];
    ContractioRete *r = contractio_rete_creare(pool);
    ContractioOrdo *ordo;
    ContractioSumptus s;
    Cost lib_cost;
    int edge_index[MAXE];
    int tens_map[MAXT];
    int nl = 0, e, t, k, g, base, saturated;
    unsigned long w;
    i32 idx[MAXE];

    for (e = 0; e < n->ne; e++) {
        edge_index[e] = -1;
        if (sel[n->ea[e]] && sel[n->eb[e]]) {
            i32 id;
            if (!contractio_index_addere(r, 2, &id)) fatal("index_addere");
            edge_index[e] = (int)id;
        }
    }
    for (t = 0; t < n->nt; t++) {
        i32 id;
        int cnt = 0;
        if (!sel[t]) continue;
        for (e = 0; e < n->ne; e++)
            if (edge_index[e] >= 0 && (n->ea[e] == t || n->eb[e] == t))
                idx[cnt++] = (i32)edge_index[e];
        if (!contractio_tensor_addere(r, cnt ? idx : NIHIL, (i32)cnt, &id))
            fatal("tensor_addere");
        if ((int)id != nl) fatal("tensor id order");
        tens_map[nl++] = t;
    }
    if (nl == 0) fatal("optimus_steps: empty selection");
    if (!contractio_rete_clausum(r)) fatal("network not closed");

    ordo = order_once(r, conatus, semen, CONTRACTIO_CANDIDATUS_OMNES, pool);
    s = contractio_sumptus(ordo);
    if (sum_out != NIHIL) *sum_out = s;
    g = ordo_steps(n, ordo, tens_map, nl, la, lb);
    eval_order_sel(n, sel, g, la, lb, &lib_cost);
    saturated = s.multiplicationes == CONTRACTIO_SATURATUM;
    if (!saturated) {
        if (!cost_word(&lib_cost, &w) || w != (unsigned long)s.multiplicationes)
            fatal("eval_order disagrees with contractio_sumptus");
    } else if (cost_word(&lib_cost, &w) && w != (unsigned long)CONTRACTIO_SATURATUM) {
        fatal("sumptus saturated but evaluator below 2^64 - 1");
    }
    if (saturated || verify) {
        Cost best, ck;
        ContractioSumptus bs, sk;
        int have = 0;

        cost_zero(&best);
        memset(&bs, 0, sizeof(bs));
        for (k = 1; k <= 3 + conatus; k++) {
            PiscinaNotatio nota = piscina_notare(pool);
            int cmp;
            ContractioOrdo *ok = order_once(r, conatus, semen, k, pool);
            sk = contractio_sumptus(ok);
            ordo_steps(n, ok, tens_map, nl, ta, tb);
            eval_order_sel(n, sel, g, ta, tb, &ck);
            cmp = have ? cost_cmp(&ck, &best) : -1;
            if (cmp < 0 || (cmp == 0 && sk.octeti_officinae < bs.octeti_officinae)) {
                best = ck;
                bs = sk;
                memcpy(fa, ta, sizeof(int) * (size_t)g);
                memcpy(fb, tb, sizeof(int) * (size_t)g);
                have = 1;
            }
            piscina_reficere(pool, nota);
        }
        if (!saturated) {
            if (cost_cmp(&best, &lib_cost) != 0)
                fatal("forced candidates disagree with OPTIMUS");
            verify_calls++;
        } else {
            double gain = cost_log2(&lib_cost) - cost_log2(&best);
            sat_calls++;
            if (gain > sat_gain_max) sat_gain_max = gain;
            memcpy(la, fa, sizeof(int) * (size_t)g);
            memcpy(lb, fb, sizeof(int) * (size_t)g);
            s = bs;
        }
    }
    last_sum = s;
    base = *nsteps;
    for (k = 0; k < g; k++) {
        sa[base + k] = la[k] < n->nt ? la[k] : la[k] + base;
        sb[base + k] = lb[k] < n->nt ? lb[k] : lb[k] + base;
    }
    *nsteps = base + g;
    return g == 0 ? tens_map[0] : n->nt + *nsteps - 1;
}

/* whole network: exact OPTIMUS choice, exact cost */
static void
whole_cost (
    const Net     *n,
    int            conatus,
    unsigned long  semen,
    int            verify,
    Piscina       *pool,
    Cost          *out)
{
    static int sa[2 * MAXT], sb[2 * MAXT];
    int sel[MAXT];
    int ns = 0, t;

    for (t = 0; t < n->nt; t++) sel[t] = 1;
    optimus_steps(n, sel, conatus, semen, verify, pool, sa, sb, &ns, NIHIL);
    eval_order(n, ns, sa, sb, out);
}

/* partition tree for one cut: rows (cols == 0) or columns */
static void
partition_cost (
    const Net *n,
    int        cols,
    Piscina   *pool,
    Cost      *out)
{
    static int sa[2 * MAXT], sb[2 * MAXT];
    int sel[MAXT];
    int ns = 0, t, h, root[2];

    for (h = 0; h < 2; h++) {
        for (t = 0; t < n->nt; t++) {
            int side = cols ? quad_left(n->quad[t]) : quad_top(n->quad[t]);
            sel[t] = (side == (h == 0));
        }
        root[h] = optimus_steps(n, sel, CONATUS_M0,
                                (unsigned long)CONTRACTIO_SEMEN_ORDINARIUM, 0,
                                pool, sa, sb, &ns, NIHIL);
    }
    sa[ns] = root[0];
    sb[ns] = root[1];
    ns++;
    if (ns != n->nt - 1) fatal("partition tree step count");
    eval_order(n, ns, sa, sb, out);
}

/* ---------- streams ---------- */

static unsigned long
fnv_tuple (
    const int *v,
    int        k)
{
    unsigned long h = 1469598103934665603UL;
    int i, b;

    for (i = 0; i < k; i++) {
        unsigned long x = (unsigned long)(unsigned int)v[i];
        for (b = 0; b < 4; b++) {
            h ^= (x >> (8 * b)) & 0xffUL;
            h *= 1099511628211UL;
        }
    }
    return h;
}

/* structure stream of a tuple */
static Sors
structure_stream (
    const int *v,
    int        k)
{
    Sors base;

    sors_seminare(&base, (i64)SEMEN_D137, (i64)fnv_tuple(v, k));
    return sors_derivare(&base, (i64)1);
}

static int
draw (
    Sors *s,
    int   limit)
{
    return (int)sors_intra(s, (i32)limit);
}

static void
shuffle (
    Sors *s,
    int  *a,
    int   m)
{
    int i;

    for (i = 0; i < m; i++) a[i] = i;
    sors_miscere(s, a, (i32)m, (i32)sizeof(int));
}

/* ---------- family A ---------- */

static void
gen_A (
    Net *n,
    int  m)
{
    int k, d1 = 0, d2 = 0;

    net_clear(n);
    add_tensor(n, Q_TL);
    add_tensor(n, Q_TR);
    add_tensor(n, Q_BL);
    add_tensor(n, Q_BR);
    for (k = 0; k < m; k++) add_edge(n, 0, 1);    /* top */
    for (k = 0; k < m; k++) add_edge(n, 2, 3);    /* bottom */
    for (k = 0; k < m; k++) add_edge(n, 0, 2);    /* left */
    for (k = 0; k < m; k++) add_edge(n, 1, 3);    /* right */
    for (k = 0; k < m; k++) {
        int e = add_edge(n, 0, 3);
        if (k == 0) d1 = e;
    }
    for (k = 0; k < m; k++) {
        int e = add_edge(n, 1, 2);
        if (k == 0) d2 = e;
    }
    n->npair = m;
    for (k = 0; k < m; k++) {
        n->pair_d1[k] = d1 + k;
        n->pair_d2[k] = d2 + k;
    }
}

/* ---------- families B and C ---------- */

static void
gen_BC (
    Net  *n,
    int   m,
    int   random_sides,
    Sors *s)
{
    int perm[6][MAXP];
    int qd, k, j, d1 = 0, d2 = 0;

    if (m > MAXP) fatal("B/C: m too large");
    net_clear(n);
    for (qd = 0; qd < 4; qd++)
        for (k = 0; k < m; k++) add_tensor(n, qd);
    for (j = 0; j < 4; j++) {
        if (random_sides) shuffle(s, perm[j], m);
        else for (k = 0; k < m; k++) perm[j][k] = k;
    }
    shuffle(s, perm[4], m);     /* pi: TL_k - BR_pi(k) */
    shuffle(s, perm[5], m);     /* sigma: TR_k - BL_sigma(k) */
    for (qd = 0; qd < 4; qd++)
        for (k = 0; k + 1 < m; k++) add_edge(n, qd * m + k, qd * m + k + 1);
    for (k = 0; k < m; k++) add_edge(n, Q_TL * m + k, Q_TR * m + perm[0][k]);
    for (k = 0; k < m; k++) add_edge(n, Q_BL * m + k, Q_BR * m + perm[1][k]);
    for (k = 0; k < m; k++) add_edge(n, Q_TL * m + k, Q_BL * m + perm[2][k]);
    for (k = 0; k < m; k++) add_edge(n, Q_TR * m + k, Q_BR * m + perm[3][k]);
    for (k = 0; k < m; k++) {
        int e = add_edge(n, Q_TL * m + k, Q_BR * m + perm[4][k]);
        if (k == 0) d1 = e;
    }
    for (k = 0; k < m; k++) {
        int e = add_edge(n, Q_TR * m + k, Q_BL * m + perm[5][k]);
        if (k == 0) d2 = e;
    }
    n->npair = m;
    for (k = 0; k < m; k++) {
        n->pair_d1[k] = d1 + k;
        n->pair_d2[k] = d2 + k;
    }
}

/* ---------- family R3 ---------- */

typedef struct {
    int tries;                  /* pairing-model draws until simple+connected */
    int kl_passes[3];           /* first level, top, bottom */
    int orient;                 /* 1 = O1, 2 = O2 (chosen) */
    int lam_other;              /* lambda of the other orientation */
    int cols_other;             /* columns cut of the other orientation */
    int match_cost;             /* minimum matching cost */
} R3Info;

static int adj3[MAXT][3];

static int
nb_count (
    int a,
    int b)
{
    int i, c = 0;

    for (i = 0; i < 3; i++) if (adj3[a][i] == b) c++;
    return c;
}

static int
cmp_edge (
    const void *p,
    const void *q)
{
    const int *a = (const int *)p, *b = (const int *)q;

    if (a[0] != b[0]) return a[0] < b[0] ? -1 : 1;
    if (a[1] != b[1]) return a[1] < b[1] ? -1 : 1;
    return 0;
}

/*
 * Kernighan-Lin bisection of the vertex set S (ascending ids) on the
 * induced subgraph: seeded balanced start (first floor(ns/2) of a
 * shuffle -> part 0), passes until the best prefix gains nothing; best
 * swap ties to the lower a, then the lower b; best prefix ties to the
 * shortest. part[v] in {0, 1} for v in S. Returns the number of passes.
 */
static int
kl_bisect (
    const int *S,
    int        ns,
    Sors      *s,
    int       *part)
{
    int perm[MAXT], inS[MAXT], dval[MAXT], locked[MAXT];
    int swa[MAXT], swb[MAXT], gain[MAXT];
    int i, j, step, na, passes = 0;

    memset(inS, 0, sizeof(inS));
    for (i = 0; i < ns; i++) inS[S[i]] = 1;
    shuffle(s, perm, ns);
    na = ns / 2;
    for (i = 0; i < ns; i++) part[S[perm[i]]] = i < na ? 0 : 1;
    for (;;) {
        int best_k = 0, cum = 0, best_cum = 0;

        if (++passes > 1000) fatal("KL: no convergence");
        for (i = 0; i < ns; i++) {
            int v = S[i], ext = 0, in = 0, a;
            for (a = 0; a < 3; a++) {
                int w = adj3[v][a];
                if (!inS[w]) continue;
                if (part[w] == part[v]) in++;
                else ext++;
            }
            dval[v] = ext - in;
            locked[v] = 0;
        }
        for (step = 0; step < na; step++) {
            int ba = -1, bb = -1, bg = 0;
            for (i = 0; i < ns; i++) {
                int a = S[i];
                if (locked[a] || part[a] != 0) continue;
                for (j = 0; j < ns; j++) {
                    int b = S[j], g;
                    if (locked[b] || part[b] != 1) continue;
                    g = dval[a] + dval[b] - 2 * nb_count(a, b);
                    if (ba < 0 || g > bg) {
                        ba = a;
                        bb = b;
                        bg = g;
                    }
                }
            }
            if (ba < 0) fatal("KL: no swap");
            swa[step] = ba;
            swb[step] = bb;
            gain[step] = bg;
            locked[ba] = locked[bb] = 1;
            for (i = 0; i < ns; i++) {
                int x = S[i];
                if (locked[x]) continue;
                if (part[x] == 0)
                    dval[x] += 2 * nb_count(x, ba) - 2 * nb_count(x, bb);
                else
                    dval[x] += 2 * nb_count(x, bb) - 2 * nb_count(x, ba);
            }
        }
        for (step = 0; step < na; step++) {
            cum += gain[step];
            if (cum > best_cum) {
                best_cum = cum;
                best_k = step + 1;
            }
        }
        if (best_cum <= 0) break;
        for (step = 0; step < best_k; step++) {
            part[swa[step]] = 1;
            part[swb[step]] = 0;
        }
    }
    return passes;
}

static void
bfs_within (
    int        nv,
    const int *member,          /* member[v] != 0: inside the half */
    int        src,
    int       *dist)
{
    int queue[MAXT];
    int head = 0, tail = 0, v, a;

    for (v = 0; v < nv; v++) dist[v] = -1;
    dist[src] = 0;
    queue[tail++] = src;
    while (head < tail) {
        v = queue[head++];
        for (a = 0; a < 3; a++) {
            int w = adj3[v][a];
            if (!member[w] || dist[w] >= 0) continue;
            dist[w] = dist[v] + 1;
            queue[tail++] = w;
        }
    }
}

static void
gen_R3 (
    Net    *n,
    int     nv,
    Sors   *s,
    R3Info *info)
{
    static int dist[MAXT][MAXT];
    int edges[3 * MAXT / 2][2];
    int pts[3 * MAXT];
    int part0[MAXT], part1[MAXT], quadv[2][MAXT];
    int S[MAXT], top[MAXT], bot[MAXT];
    int ne = 3 * nv / 2, i, j, v, ntop = 0, nbot = 0, o;
    int lam_o[2], cols_o[2], chosen;
    int tl_low, bl_low;

    if (nv > MAXT || nv % 2) fatal("R3: bad n");
    memset(info, 0, sizeof(*info));
    /* pairing model, rejection until simple and connected */
    for (;;) {
        int ok = 1, deg[MAXT], seen[MAXT], queue[MAXT], head = 0, tail = 0;

        info->tries++;
        if (info->tries > 100000) fatal("R3: no simple connected graph");
        for (i = 0; i < 3 * nv; i++) pts[i] = i;
        sors_miscere(s, pts, (i32)(3 * nv), (i32)sizeof(int));
        memset(deg, 0, sizeof(deg));
        for (i = 0; i < ne && ok; i++) {
            int a = pts[2 * i] / 3, b = pts[2 * i + 1] / 3;
            if (a == b) ok = 0;
            for (j = 0; j < deg[a] && ok; j++) if (adj3[a][j] == b) ok = 0;
            if (!ok) break;
            adj3[a][deg[a]++] = b;
            adj3[b][deg[b]++] = a;
            edges[i][0] = a < b ? a : b;
            edges[i][1] = a < b ? b : a;
        }
        if (!ok) continue;
        memset(seen, 0, sizeof(seen));
        seen[0] = 1;
        queue[tail++] = 0;
        while (head < tail) {
            int x = queue[head++], a;
            for (a = 0; a < 3; a++)
                if (!seen[adj3[x][a]]) {
                    seen[adj3[x][a]] = 1;
                    queue[tail++] = adj3[x][a];
                }
        }
        if (tail == nv) break;
    }
    qsort(edges, (size_t)ne, sizeof(edges[0]), cmp_edge);

    /* first level */
    for (v = 0; v < nv; v++) S[v] = v;
    info->kl_passes[0] = kl_bisect(S, nv, s, part0);
    for (v = 0; v < nv; v++) {
        if (part0[v] == part0[0]) top[ntop++] = v;
        else bot[nbot++] = v;
    }
    info->kl_passes[1] = kl_bisect(top, ntop, s, part1);
    info->kl_passes[2] = kl_bisect(bot, nbot, s, part1);
    tl_low = part1[top[0]];
    bl_low = part1[bot[0]];

    /* both orientations: quadv[o][v] */
    for (o = 0; o < 2; o++) {
        int nd1 = 0, nd2 = 0, cc = 0, e;
        for (i = 0; i < ntop; i++)
            quadv[o][top[i]] = part1[top[i]] == tl_low ? Q_TL : Q_TR;
        for (i = 0; i < nbot; i++) {
            int low = part1[bot[i]] == bl_low;
            quadv[o][bot[i]] = (low == (o == 0)) ? Q_BL : Q_BR;
        }
        for (e = 0; e < ne; e++) {
            int qa = quadv[o][edges[e][0]], qb = quadv[o][edges[e][1]];
            if ((qa == Q_TL && qb == Q_BR) || (qa == Q_BR && qb == Q_TL)) nd1++;
            if ((qa == Q_TR && qb == Q_BL) || (qa == Q_BL && qb == Q_TR)) nd2++;
            if (quad_left(qa) != quad_left(qb)) cc++;
        }
        lam_o[o] = nd1 < nd2 ? nd1 : nd2;
        cols_o[o] = cc;
    }
    if (lam_o[0] != lam_o[1]) chosen = lam_o[0] > lam_o[1] ? 0 : 1;
    else if (cols_o[0] != cols_o[1]) chosen = cols_o[0] < cols_o[1] ? 0 : 1;
    else chosen = 0;
    info->orient = chosen + 1;
    info->lam_other = lam_o[1 - chosen];
    info->cols_other = cols_o[1 - chosen];

    net_clear(n);
    for (v = 0; v < nv; v++) add_tensor(n, quadv[chosen][v]);
    for (i = 0; i < ne; i++) add_edge(n, edges[i][0], edges[i][1]);

    /* BFS distances inside each half */
    {
        int member_top[MAXT], member_bot[MAXT];
        memset(member_top, 0, sizeof(member_top));
        memset(member_bot, 0, sizeof(member_bot));
        for (i = 0; i < ntop; i++) member_top[top[i]] = 1;
        for (i = 0; i < nbot; i++) member_bot[bot[i]] = 1;
        for (v = 0; v < nv; v++)
            bfs_within(nv, member_top[v] ? member_top : member_bot, v, dist[v]);
    }

    /* minimum-cost matching of TL-BR (x, v) with TR-BL (u, y) edges */
    {
        int d1[MAXE], d2[MAXE], n1 = 0, n2 = 0, e;
        int big_is_1, nb, nsm, full, mask, b, k;
        int *dp, *choice;
        int inf = 4 * nv;

        for (e = 0; e < n->ne; e++) {
            if (is_d1(n, e)) d1[n1++] = e;
            if (is_d2(n, e)) d2[n2++] = e;
        }
        big_is_1 = n1 > n2;
        nb = big_is_1 ? n1 : n2;
        nsm = big_is_1 ? n2 : n1;
        if (nsm > 14 || nsm > MAXP) fatal("R3: lambda too large for exact matching");
        full = (1 << nsm) - 1;
        dp = (int *)malloc(sizeof(int) * (size_t)(nb + 1) * (size_t)(full + 1));
        choice = (int *)malloc(sizeof(int) * (size_t)(nb + 1) * (size_t)(full + 1));
        if (dp == NIHIL || choice == NIHIL) fatal("R3: matching memory");
        for (mask = 0; mask <= full; mask++) dp[mask] = mask == 0 ? 0 : -1;
        for (b = 0; b < nb; b++) {
            int *cur = dp + (size_t)b * (size_t)(full + 1);
            int *nxt = cur + (full + 1);
            int *ch = choice + (size_t)(b + 1) * (size_t)(full + 1);
            for (mask = 0; mask <= full; mask++) nxt[mask] = -1;
            for (mask = 0; mask <= full; mask++) {
                if (cur[mask] < 0) continue;
                if (nxt[mask] < 0 || cur[mask] < nxt[mask]) {
                    nxt[mask] = cur[mask];
                    ch[mask] = -1;
                }
                for (k = 0; k < nsm; k++) {
                    int e1, e2, x, vv, u, y, c, dx, dy, nm;
                    if (mask & (1 << k)) continue;
                    e1 = big_is_1 ? d1[b] : d1[k];
                    e2 = big_is_1 ? d2[k] : d2[b];
                    x = n->quad[n->ea[e1]] == Q_TL ? n->ea[e1] : n->eb[e1];
                    vv = n->quad[n->ea[e1]] == Q_TL ? n->eb[e1] : n->ea[e1];
                    u = n->quad[n->ea[e2]] == Q_TR ? n->ea[e2] : n->eb[e2];
                    y = n->quad[n->ea[e2]] == Q_TR ? n->eb[e2] : n->ea[e2];
                    dx = dist[x][u] < 0 ? inf : dist[x][u];
                    dy = dist[y][vv] < 0 ? inf : dist[y][vv];
                    c = cur[mask] + dx + dy;
                    nm = mask | (1 << k);
                    if (nxt[nm] < 0 || c < nxt[nm]) {
                        nxt[nm] = c;
                        ch[nm] = k;
                    }
                }
            }
        }
        info->match_cost = dp[(size_t)nb * (size_t)(full + 1) + (size_t)full];
        if (info->match_cost < 0) fatal("R3: matching infeasible");
        /* reconstruct, then order pairs by TL-BR edge id */
        {
            int pb[MAXP], ps[MAXP], np = 0;
            mask = full;
            for (b = nb; b > 0; b--) {
                int c = choice[(size_t)b * (size_t)(full + 1) + (size_t)mask];
                if (c < 0) continue;
                pb[np] = b - 1;
                ps[np] = c;
                np++;
                mask &= ~(1 << c);
            }
            if (mask != 0 || np != nsm) fatal("R3: matching reconstruction");
            n->npair = np;
            for (k = 0; k < np; k++) {
                n->pair_d1[k] = big_is_1 ? d1[pb[k]] : d1[ps[k]];
                n->pair_d2[k] = big_is_1 ? d2[ps[k]] : d2[pb[k]];
            }
            for (k = 1; k < np; k++)    /* insertion sort by d1 */
                for (j = k; j > 0 && n->pair_d1[j - 1] > n->pair_d1[j]; j--) {
                    int t1 = n->pair_d1[j], t2 = n->pair_d2[j];
                    n->pair_d1[j] = n->pair_d1[j - 1];
                    n->pair_d2[j] = n->pair_d2[j - 1];
                    n->pair_d1[j - 1] = t1;
                    n->pair_d2[j - 1] = t2;
                }
        }
        free(dp);
        free(choice);
    }
}

/* ---------- search grid ---------- */

typedef struct {
    int q, lam, stb, slr, p_half, c, rep;
} Cell;

static int resamples = 0;

static void
gen_search (
    Net        *n,
    const Cell *cl,
    Sors       *s)
{
    for (;;) {
        int x[MAXP], u[MAXP], y[MAXP], v[MAXP];
        int ia[64], ib[64], ni = 0;
        int qd, k, j, d1 = 0, d2 = 0, q = cl->q;

        net_clear(n);
        for (qd = 0; qd < 4; qd++)
            for (k = 0; k < q; k++) add_tensor(n, qd);
        for (qd = 0; qd < 4; qd++) {
            int b = qd * q;
            if (q == 2) {
                ia[ni] = b;
                ib[ni++] = b + 1;
            } else if (q == 3) {
                int r = draw(s, 3);
                int l1 = (r + 1) % 3, l2 = (r + 2) % 3;
                int lo = l1 < l2 ? l1 : l2, hi = l1 < l2 ? l2 : l1;
                ia[ni] = b + (r < lo ? r : lo);
                ib[ni++] = b + (r < lo ? lo : r);
                ia[ni] = b + (r < hi ? r : hi);
                ib[ni++] = b + (r < hi ? hi : r);
                if (cl->p_half && sors_casu(s, 1, 2)) {
                    ia[ni] = b + lo;
                    ib[ni++] = b + hi;
                }
            }
        }
        for (k = 0; k < cl->lam; k++) {
            x[k] = Q_TL * q + draw(s, q);
            v[k] = Q_BR * q + draw(s, q);
            u[k] = Q_TR * q + draw(s, q);
            y[k] = Q_BL * q + draw(s, q);
        }
        for (j = 0; j < ni; j++) add_edge(n, ia[j], ib[j]);
        for (j = 0; j < cl->stb; j++)       /* top */
            if (cl->c) add_edge(n, x[j % cl->lam], u[j % cl->lam]);
            else add_edge(n, Q_TL * q + draw(s, q), Q_TR * q + draw(s, q));
        for (j = 0; j < cl->stb; j++)       /* bottom */
            if (cl->c) add_edge(n, y[j % cl->lam], v[j % cl->lam]);
            else add_edge(n, Q_BL * q + draw(s, q), Q_BR * q + draw(s, q));
        for (j = 0; j < cl->slr; j++)       /* left */
            if (cl->c) add_edge(n, x[j % cl->lam], y[j % cl->lam]);
            else add_edge(n, Q_TL * q + draw(s, q), Q_BL * q + draw(s, q));
        for (j = 0; j < cl->slr; j++)       /* right */
            if (cl->c) add_edge(n, u[j % cl->lam], v[j % cl->lam]);
            else add_edge(n, Q_TR * q + draw(s, q), Q_BR * q + draw(s, q));
        for (k = 0; k < cl->lam; k++) {
            int e = add_edge(n, x[k], v[k]);
            if (k == 0) d1 = e;
        }
        for (k = 0; k < cl->lam; k++) {
            int e = add_edge(n, u[k], y[k]);
            if (k == 0) d2 = e;
        }
        n->npair = cl->lam;
        for (k = 0; k < cl->lam; k++) {
            n->pair_d1[k] = d1 + k;
            n->pair_d2[k] = d2 + k;
        }
        if (max_legs(n) <= LEG_CAP) return;
        resamples++;
    }
}

/* ---------- per-instance costs ---------- */

typedef struct {
    double m0;
    double spread;              /* families only */
    double star;
    double part_r, part_c;
    double best_c1000;
    int star_src;               /* 0 = conatus 1000, 1 = rows partition, 2 = columns */
} Costs;

static void
instance_costs (
    const Net *n,
    int        do_spread,
    Piscina   *pool,
    Costs     *out)
{
    Cost c, best, pr, pc;
    double lo = 0.0, hi = 0.0;
    int k;

    cost_zero(&best);
    whole_cost(n, CONATUS_M0, (unsigned long)SEMEN_BASE, do_spread, pool, &c);
    out->m0 = cost_log2(&c);
    out->spread = 0.0;
    if (do_spread) {
        lo = hi = out->m0;
        for (k = 1; k < NUM_SPREAD; k++) {
            double l;
            whole_cost(n, CONATUS_M0, (unsigned long)(SEMEN_BASE + k), do_spread, pool, &c);
            l = cost_log2(&c);
            if (l < lo) lo = l;
            if (l > hi) hi = l;
        }
        out->spread = hi - lo;
    }
    for (k = 0; k < NUM_STAR; k++) {
        whole_cost(n, CONATUS_STAR, (unsigned long)(SEMEN_BASE + k), 0, pool, &c);
        if (k == 0 || cost_cmp(&c, &best) < 0) best = c;
    }
    out->best_c1000 = cost_log2(&best);
    partition_cost(n, 0, pool, &pr);
    partition_cost(n, 1, pool, &pc);
    out->part_r = cost_log2(&pr);
    out->part_c = cost_log2(&pc);
    out->star_src = 0;
    if (cost_cmp(&pr, &best) < 0) {
        best = pr;
        out->star_src = 1;
    }
    if (cost_cmp(&pc, &best) < 0) {
        best = pc;
        out->star_src = 2;
    }
    out->star = cost_log2(&best);
}

static const char *star_src_name[3] = { "c1000", "part-rows", "part-cols" };

static void
check_net (
    const Net *n)
{
    int e;

    for (e = 0; e < n->ne; e++)
        if (n->ea[e] < 0 || n->eb[e] < 0 || n->ea[e] >= n->nt || n->eb[e] >= n->nt)
            fatal("edge endpoint out of range");
    check_pairs(n);
}

/* ---------- families ---------- */

static void
family_line (
    const char *fam,
    int         size,
    int         seed,
    const Net  *n,
    const Costs *cs)
{
    printf("%-3s %4d s%d  T %3d  E %3d  legs %2d  lam %2d (d1 %2d d2 %2d)  "
           "rows %3d  cols %3d | M0 %7.2f  spread %5.2f | M0* %7.2f %-9s "
           "(c1000 %7.2f  part r %7.2f c %7.2f)\n",
           fam, size, seed, n->nt, n->ne, max_legs(n), n->npair, n->n_d1,
           n->n_d2, cut_rows(n), cut_cols(n), cs->m0, cs->spread, cs->star,
           star_src_name[cs->star_src], cs->best_c1000, cs->part_r, cs->part_c);
}

static void
run_families (
    Piscina *pool)
{
    static const int sizes_A[] = { 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
    static const int sizes_BC[] = { 2, 3, 8, 12, 16, 24, 32 };
    static const int sizes_R3[] = { 16, 20, 24, 30, 40, 60, 100, 160 };
    static Net net;
    int fam;

    printf("\n=== Families (T0: sizes, lambda, cuts, M0, M0*; spread over 8 semen values) ===\n");
    printf("legs = max legs per tensor; d1/d2 = all TL-BR / TR-BL edges; costs log2 multiplications\n\n");
    for (fam = FAM_A; fam <= FAM_R3; fam++) {
        const int *sizes;
        int nsizes, ix, seed;
        double fam_spread = 0.0;
        const char *fname = fam == FAM_A ? "A" : fam == FAM_B ? "B" : fam == FAM_C ? "C" : "R3";
        clock_t t0 = clock();

        sat_calls = 0;
        sat_gain_max = 0.0;
        verify_calls = 0;
        if (fam == FAM_A) { sizes = sizes_A; nsizes = 11; }
        else if (fam == FAM_R3) { sizes = sizes_R3; nsizes = 8; }
        else { sizes = sizes_BC; nsizes = 7; }
        for (ix = 0; ix < nsizes; ix++) {
            double size_spread = 0.0;
            for (seed = 0; seed < 3; seed++) {
                int tup[3];
                Sors s;
                Costs cs;
                R3Info info;

                tup[0] = fam;
                tup[1] = sizes[ix];
                tup[2] = seed;
                s = structure_stream(tup, 3);
                if (fam == FAM_A) gen_A(&net, sizes[ix]);
                else if (fam == FAM_B) gen_BC(&net, sizes[ix], 0, &s);
                else if (fam == FAM_C) gen_BC(&net, sizes[ix], 1, &s);
                else gen_R3(&net, sizes[ix], &s, &info);
                count_diagonals(&net);
                check_net(&net);
                instance_costs(&net, 1, pool, &cs);
                family_line(fname, sizes[ix], seed, &net, &cs);
                if (fam == FAM_R3)
                    printf("        R3: tries %d  KL passes %d/%d/%d  orientation O%d "
                           "(other: lam %d cols %d)  matching cost %d  unpaired %d\n",
                           info.tries, info.kl_passes[0], info.kl_passes[1],
                           info.kl_passes[2], info.orient, info.lam_other,
                           info.cols_other, info.match_cost,
                           net.n_d1 + net.n_d2 - 2 * net.npair);
                if (cs.spread > size_spread) size_spread = cs.spread;
                piscina_vacare(pool);
            }
            printf("  tau %s %d = max(1, 2 x %.2f) = %.2f bits (largest M0 spread "
                   "of the size's 3 seeds)\n", fname, sizes[ix], size_spread,
                   2.0 * size_spread > 1.0 ? 2.0 * size_spread : 1.0);
            if (size_spread > fam_spread) fam_spread = size_spread;
        }
        printf("  family %s: largest M0 spread over 8 semen values %.2f bits "
               "(descriptive; tau is per size, plan T0)\n", fname, fam_spread);
        printf("  family %s: OPTIMUS winners saturated at 2^64 - 1: %d calls, re-chosen "
               "exactly (largest saving %.2f bits); unsaturated calls cross-checked by "
               "forced candidates: %d, all equal\n",
               fname, sat_calls, sat_gain_max, verify_calls);
        if (show_times) printf("  [time %s: %.1f s]\n", fname, seconds_since(t0));
        printf("\n");
    }
}

/* ---------- search ---------- */

#define NUM_Q 3
#define NUM_LAM 5

typedef struct {
    int count;
    long sum_rows, sum_cols, sum_edges;
    double m0_min, m0_max, m0_sum;
    int star_better;            /* M0* below M0 by >= 0.005 bit */
    double star_gain_max;
} Summary;

static void
run_search (
    Piscina *pool)
{
    static const int bundle[4] = { 0, 1, 2, 4 };
    static Summary sum[NUM_Q][NUM_LAM];
    static Net net;
    int q, lam, a, b, pi, c, rep, total = 0;
    clock_t t0 = clock();

    memset(sum, 0, sizeof(sum));
    sat_calls = 0;
    printf("\n=== Search grid (T0: structure, M0, M0*) ===\n");
    for (q = 1; q <= 3; q++)
        for (lam = 2; lam <= 6; lam++)
            for (a = 0; a < 4; a++)
                for (b = 0; b < 4; b++) {
                    if (a == 0 && b == 0) continue;
                    for (pi = 0; pi < (q == 3 ? 2 : 1); pi++)
                        for (c = 0; c < 2; c++)
                            for (rep = 0; rep < 6; rep++) {
                                Cell cl;
                                int tup[8];
                                Sors s;
                                Costs cs;
                                Summary *sm = &sum[q - 1][lam - 2];

                                cl.q = q;
                                cl.lam = lam;
                                cl.stb = bundle[a];
                                cl.slr = bundle[b];
                                cl.p_half = pi;
                                cl.c = c;
                                cl.rep = rep;
                                tup[0] = FAM_SEARCH;
                                tup[1] = q;
                                tup[2] = lam;
                                tup[3] = cl.stb;
                                tup[4] = cl.slr;
                                tup[5] = pi;
                                tup[6] = c;
                                tup[7] = rep;
                                s = structure_stream(tup, 8);
                                gen_search(&net, &cl, &s);
                                count_diagonals(&net);
                                check_net(&net);
                                instance_costs(&net, 0, pool, &cs);
                                if (show_lines)
                                    printf("q%d lam%d tb%d lr%d p%s c%d r%d  T %2d E %2d "
                                           "legs %2d rows %2d cols %2d | M0 %6.2f | M0* %6.2f %s\n",
                                           q, lam, cl.stb, cl.slr, pi ? ".5" : "0", c, rep,
                                           net.nt, net.ne, max_legs(&net), cut_rows(&net),
                                           cut_cols(&net), cs.m0, cs.star,
                                           star_src_name[cs.star_src]);
                                if (sm->count == 0 || cs.m0 < sm->m0_min) sm->m0_min = cs.m0;
                                if (sm->count == 0 || cs.m0 > sm->m0_max) sm->m0_max = cs.m0;
                                sm->m0_sum += cs.m0;
                                sm->sum_rows += cut_rows(&net);
                                sm->sum_cols += cut_cols(&net);
                                sm->sum_edges += net.ne;
                                if (cs.m0 - cs.star >= 0.005) {
                                    sm->star_better++;
                                    if (cs.m0 - cs.star > sm->star_gain_max)
                                        sm->star_gain_max = cs.m0 - cs.star;
                                }
                                sm->count++;
                                total++;
                                piscina_vacare(pool);
                            }
                }
    printf("q lam  nets  mean E  mean rows  mean cols |  M0 min   mean    max | M0*<M0  max gain\n");
    for (q = 0; q < NUM_Q; q++)
        for (lam = 0; lam < NUM_LAM; lam++) {
            Summary *sm = &sum[q][lam];
            printf("%d  %d  %5d  %6.2f  %9.2f  %9.2f | %6.2f %6.2f %6.2f | %6d  %8.2f\n",
                   q + 1, lam + 2, sm->count, (double)sm->sum_edges / sm->count,
                   (double)sm->sum_rows / sm->count, (double)sm->sum_cols / sm->count,
                   sm->m0_min, sm->m0_sum / sm->count, sm->m0_max, sm->star_better,
                   sm->star_gain_max);
        }
    printf("search networks: %d (registered 3,600); leg-cap resamples: %d; "
           "saturated OPTIMUS winners: %d\n", total, resamples, sat_calls);
    if (total != 3600) fatal("search grid size is not 3,600");
    if (show_times) printf("  [time search: %.1f s]\n", seconds_since(t0));
}

/* ====================================================================
 * T1: machinery (plan.md "T1 conventions", C1-C6)
 * ==================================================================== */

#define FAM_GADGET 6
#define FAM_DPCHECK 7
#define LS 6                    /* largest lambda with full tables */
#define NSUB 64                 /* 2^LS */
#define NTER 729                /* 3^LS */
#define PRIME_A 4294967291UL    /* 2^32 - 5 */
#define PRIME_B 2147483647UL    /* 2^31 - 1 */

#define TYPE_ROWS 0
#define TYPE_COLS 1

/* state of a pair: also the ternary digit of an assignment */
#define PS_REMOVED 0            /* plain (sliced) or a fixing: edges deleted */
#define PS_KEPT 1
#define PS_JOIN 2               /* in an assignment: rotated */

static const int pow3[LS + 1] = { 1, 3, 9, 27, 81, 243, 729 };

static int
popcount_int (
    int v)
{
    int c = 0;

    while (v != 0) {
        v &= v - 1;
        c++;
    }
    return c;
}

/* ---------- more exact arithmetic ---------- */

static void
cost_from_ul (
    Cost          *c,
    unsigned long  v)
{
    cost_zero(c);
    c->w[0] = v;
}

static void
cost_add (
    Cost       *a,
    const Cost *b)
{
    unsigned long carry = 0;
    int i;

    for (i = 0; i < CW; i++) {
        unsigned long s = a->w[i] + b->w[i];
        unsigned long c1 = s < a->w[i] ? 1UL : 0UL;
        unsigned long s2 = s + carry;
        unsigned long c2 = s2 < s ? 1UL : 0UL;
        a->w[i] = s2;
        carry = c1 | c2;
    }
    if (carry != 0) fatal("cost overflow (add)");
}

/* a *= 2^k */
static void
cost_shl (
    Cost *a,
    int   k)
{
    Cost r;
    int ws = k / 64, bs = k % 64, i;

    if (k < 0) fatal("cost shift negative");
    cost_zero(&r);
    for (i = 0; i < CW; i++) {
        if (a->w[i] == 0) continue;
        if (i + ws >= CW) fatal("cost overflow (shift)");
        r.w[i + ws] |= a->w[i] << bs;
        if (bs != 0 && (a->w[i] >> (64 - bs)) != 0) {
            if (i + ws + 1 >= CW) fatal("cost overflow (shift)");
            r.w[i + ws + 1] |= a->w[i] >> (64 - bs);
        }
    }
    *a = r;
}

/* a *= m, by 32-bit digits */
static void
cost_mul_ul (
    Cost          *a,
    unsigned long  m)
{
    unsigned long lo = m & 0xffffffffUL, hi = m >> 32;
    unsigned long digit[2 * CW + 2], acc[2 * CW + 2];
    unsigned long carry = 0;
    int i;

    for (i = 0; i < 2 * CW; i++)
        digit[i] = (a->w[i / 2] >> (32 * (i % 2))) & 0xffffffffUL;
    digit[2 * CW] = digit[2 * CW + 1] = 0;
    for (i = 0; i < 2 * CW + 2; i++) {
        unsigned long p1 = digit[i] * lo;
        unsigned long p2 = i >= 1 ? digit[i - 1] * hi : 0UL;
        unsigned long s_lo = (carry & 0xffffffffUL) + (p1 & 0xffffffffUL) + (p2 & 0xffffffffUL);
        unsigned long s_hi = (carry >> 32) + (p1 >> 32) + (p2 >> 32) + (s_lo >> 32);
        acc[i] = s_lo & 0xffffffffUL;
        carry = s_hi;
    }
    if (carry != 0 || acc[2 * CW] != 0 || acc[2 * CW + 1] != 0)
        fatal("cost overflow (multiply)");
    for (i = 0; i < CW; i++) a->w[i] = acc[2 * i] | (acc[2 * i + 1] << 32);
}

/* ---------- state tables, eigenvalues, counts ---------- */

/*
 * Per-bit states (plan "Definitions"), vectors indexed 2 * first +
 * second. Rows: bottom state on (y, v), top state = (s x s) of it on
 * (x, u). Columns: the same state on (x, y) and on (u, v). Index 0 is
 * the special direction (a, sigma); d counts the other positions.
 */
static const int rows_basis[4][4] = {
    { 1, 0, 0, 1 },             /* a = |00> + |11>: join */
    { 1, 0, 0, -1 },            /* Z = |00> - |11>: join */
    { 0, 1, 0, 0 },             /* |01>: fixing */
    { 0, 0, 1, 0 }              /* |10>: fixing */
};

static const int cols_basis[4][4] = {
    { 0, 1, -1, 0 },            /* sigma = |01> - |10>: join, y = not x */
    { 1, 0, 0, 0 },             /* |00>: fixing */
    { 0, 0, 0, 1 },             /* |11>: fixing */
    { 0, 1, 1, 0 }              /* X = |01> + |10>: join, y = not x */
};

/* (s x s) v with s = [0 1; -1 0] */
static void
apply_ss (
    const int *in,
    int       *out)
{
    out[0] = in[3];
    out[3] = in[0];
    out[1] = -in[2];
    out[2] = -in[1];
}

static int
is_fixing (
    int type,
    int b)
{
    return type == TYPE_ROWS ? b >= 2 : (b == 1 || b == 2);
}

static unsigned long binom[MAXP + 1][MAXP + 1];
static unsigned long shape_cnt[2][LS + 1][LS + 2][LS + 1];  /* [type][r][h + 1][f] */

/* mu_h(d) = sum_{i = d..h} (-1)^i C(lam - d, i - d) 2^(lam - i) */
static long
mu_rows (
    int lam,
    int h,
    int d)
{
    long s = 0;
    int i;

    for (i = d; i <= h; i++) {
        long term = (long)(binom[lam - d][i - d] << (lam - i));
        s += (i % 2) ? -term : term;
    }
    return s;
}

/* mu'_h(d) = sum_{i = h+1..lam, d <= lam - i} (-1)^i C(lam - d, i) 2^i */
static long
mu_cols (
    int lam,
    int h,
    int d)
{
    long s = 0;
    int i;

    for (i = h + 1; i <= lam; i++) {
        long term;
        if (d > lam - i) continue;
        term = (long)(binom[lam - d][i] << i);
        s += (i % 2) ? -term : term;
    }
    return s;
}

static long
mu_of (
    int type,
    int lam,
    int h,
    int d)
{
    return type == TYPE_ROWS ? mu_rows(lam, h, d) : mu_cols(lam, h, d);
}

/* slices of ONE shape with f fixings among r rotated pairs (C3) */
static unsigned long
shape_count (
    int type,
    int r,
    int h,
    int f)
{
    unsigned long s = 0;
    int d;

    if (r > 30) fatal("shape_count: r too large for one word");
    for (d = f; d <= r; d++)
        if (mu_of(type, r, h, d) != 0) s += binom[r - f][d - f];
    return s << f;
}

/* all surviving slices of one type: sum_d [mu != 0] C(lam, d) 3^d */
static double
surv_total (
    int type,
    int lam,
    int h)
{
    double s = 0.0, p3 = 1.0;
    int d;

    for (d = 0; d <= lam; d++) {
        if (mu_of(type, lam, h, d) != 0) s += (double)binom[lam][d] * p3;
        p3 *= 3.0;
    }
    return s;
}

/* min over h of N_rows(h) + N_cols(h) */
static double
surv_min (
    int  lam,
    int *best_h)
{
    double best = 0.0;
    int h;

    for (h = -1; h <= lam; h++) {
        double v = surv_total(TYPE_ROWS, lam, h) + surv_total(TYPE_COLS, lam, h);
        if (h == -1 || v < best) {
            best = v;
            if (best_h != NIHIL) *best_h = h;
        }
    }
    return best;
}

static double
delta_s (
    int lam)
{
    return 2.0 * (double)lam - log2(surv_min(lam, NIHIL));
}

static void
init_counts (void)
{
    int a, b, type, r, h, f;

    for (a = 0; a <= MAXP; a++) {
        binom[a][0] = 1;
        for (b = 1; b <= a; b++)
            binom[a][b] = binom[a - 1][b - 1] + (b <= a - 1 ? binom[a - 1][b] : 0UL);
    }
    for (type = 0; type < 2; type++)
        for (r = 0; r <= LS; r++)
            for (h = -1; h <= r; h++)
                for (f = 0; f <= r; f++)
                    shape_cnt[type][r][h + 1][f] = shape_count(type, r, h, f);
}

/* ---------- the network of a slice (C1) ---------- */

static void
pair_ends (
    const Net *n,
    int        k,
    int       *x,
    int       *v,
    int       *u,
    int       *y)
{
    int e1 = n->pair_d1[k], e2 = n->pair_d2[k];
    int a_tl = n->quad[n->ea[e1]] == Q_TL, a_tr = n->quad[n->ea[e2]] == Q_TR;

    *x = a_tl ? n->ea[e1] : n->eb[e1];
    *v = a_tl ? n->eb[e1] : n->ea[e1];
    *u = a_tr ? n->ea[e2] : n->eb[e2];
    *y = a_tr ? n->eb[e2] : n->ea[e2];
}

/*
 * ps[k]: PS_REMOVED (both edges deleted), PS_KEPT, PS_JOIN (edges
 * reconnected: rows x-u and y-v, columns x-y and u-v). drop: 0 keeps
 * every non-pair edge (whole form), 1 deletes the non-pair edges that
 * cross the rows cut, 2 those that cross the columns cut (halves).
 */
static void
slice_net (
    const Net  *b,
    int         type,
    const char *ps,
    int         drop,
    Net        *out)
{
    static int pair_of[MAXE];
    int e, k;

    for (e = 0; e < b->ne; e++) pair_of[e] = -1;
    for (k = 0; k < b->npair; k++)
        pair_of[b->pair_d1[k]] = pair_of[b->pair_d2[k]] = k;
    net_clear(out);
    out->nt = b->nt;
    memcpy(out->quad, b->quad, sizeof(int) * (size_t)b->nt);
    for (e = 0; e < b->ne; e++) {
        int qa = b->quad[b->ea[e]], qb = b->quad[b->eb[e]];
        if (pair_of[e] >= 0) {
            if (ps[pair_of[e]] != PS_KEPT) continue;
        } else if (drop == 1 && quad_top(qa) != quad_top(qb)) {
            continue;
        } else if (drop == 2 && quad_left(qa) != quad_left(qb)) {
            continue;
        }
        add_edge(out, b->ea[e], b->eb[e]);
    }
    for (k = 0; k < b->npair; k++) {
        int x, v, u, y;
        if (ps[k] != PS_JOIN) continue;
        pair_ends(b, k, &x, &v, &u, &y);
        if (type == TYPE_ROWS) {
            add_edge(out, x, u);
            add_edge(out, y, v);
        } else {
            add_edge(out, x, y);
            add_edge(out, u, v);
        }
    }
}

/* ---------- costs of a network: OPTIMUS or the subset DP ---------- */

typedef void (*NetCostFn) (const Net *n, const int *sel, Piscina *pool, Cost *out);

static void
cost_optimus (
    const Net *n,
    const int *sel,
    Piscina   *pool,
    Cost      *out)
{
    static int sa[2 * MAXT], sb[2 * MAXT], every[MAXT];
    PiscinaNotatio nota = piscina_notare(pool);
    int ns = 0, t;

    if (sel == NIHIL) {
        for (t = 0; t < n->nt; t++) every[t] = 1;
        sel = every;
    }
    optimus_steps(n, sel, CONATUS_M0, (unsigned long)SEMEN_BASE, 0, pool, sa, sb, &ns, NIHIL);
    eval_order_sel(n, sel, ns, sa, sb, out);
    piscina_reficere(pool, nota);
}

#define DP_MAXT 12

/*
 * The optimal pairwise tree (M0opt's definition): best[S] = min over
 * splits S = A + B of best[A] + best[B] + 2^|open(A) u open(B)|, outer
 * products allowed. open(S) = XOR of the leg masks; the union's size is
 * (|open(A)| + |open(B)| + |open(S)|) / 2 (an edge between A and B is in
 * both, an edge leaving S in exactly one). Guard: every best < 2^62.
 */
static unsigned long
dp_cost (
    const Net *n,
    const int *sel)
{
    static unsigned long best[1 << DP_MAXT], open[1 << DP_MAXT];
    static unsigned char pc[1 << DP_MAXT];
    unsigned long leg[DP_MAXT];
    int pos[MAXT];
    int m = 0, t, e, nbit = 0;
    unsigned long s, full;

    for (t = 0; t < n->nt; t++) {
        pos[t] = -1;
        if (sel != NIHIL && !sel[t]) continue;
        if (m >= DP_MAXT) fatal("dp_cost: too many tensors");
        leg[m] = 0;
        pos[t] = m++;
    }
    if (m == 0) fatal("dp_cost: empty selection");
    for (e = 0; e < n->ne; e++) {
        int a = pos[n->ea[e]], b = pos[n->eb[e]];
        if (a < 0 || b < 0) continue;
        if (nbit >= 64) fatal("dp_cost: more than 64 edges");
        leg[a] |= 1UL << nbit;
        leg[b] |= 1UL << nbit;
        nbit++;
    }
    full = (1UL << m) - 1;
    open[0] = 0;
    pc[0] = 0;
    for (s = 1; s <= full; s++) {
        unsigned long low = s & (~s + 1), rest = s ^ low, w, sub, bst;
        int i = 0, c = 0;

        while (((low >> i) & 1UL) == 0) i++;
        open[s] = open[rest] ^ leg[i];
        for (w = open[s]; w != 0; w &= w - 1) c++;
        pc[s] = (unsigned char)c;
        if (rest == 0) {
            best[s] = 0;
            continue;
        }
        bst = ~0UL;
        for (sub = rest; sub != 0; sub = (sub - 1) & rest) {
            unsigned long other = s ^ sub, v;
            int ex = ((int)pc[sub] + (int)pc[other] + c) / 2;
            if (ex > 61) continue;
            v = best[sub] + best[other] + (1UL << ex);
            if (v < bst) bst = v;
        }
        if (bst >= (1UL << 62)) fatal("dp_cost: cost at or above 2^62");
        best[s] = bst;
    }
    return best[full];
}

static void
cost_dp (
    const Net *n,
    const int *sel,
    Piscina   *pool,
    Cost      *out)
{
    (void)pool;
    cost_from_ul(out, dp_cost(n, sel));
}

/* ---------- cost tables of one network and one pairing ---------- */

typedef struct {
    int lam;
    int o_rows;                 /* non-pair edges crossing the rows cut */
    int o_cols;
    Cost half[4][NSUB];         /* top, bottom, left, right by joined set */
    Cost whole[2][NTER];        /* rows, columns by ternary code (K = 1, J = 2) */
} Tables;

/*
 * No cache across pairings: which edges a kept pair keeps depends on
 * the pairing (a first version cached the join-free networks by kept
 * set and was wrong for every pairing but the first; the "joins never
 * sliced" check of floor_checks caught it).
 */
static void
build_tables (
    const Net *n,
    NetCostFn  fn,
    Piscina   *pool,
    Tables    *t)
{
    static Net tmp;
    static int sel[4][MAXT];
    char ps[LS];
    int lam = n->npair, e, k, i, code, jm;

    if (lam > LS) fatal("build_tables: lambda above LS");
    t->lam = lam;
    t->o_rows = t->o_cols = 0;
    {
        static int pair_of[MAXE];
        for (e = 0; e < n->ne; e++) pair_of[e] = -1;
        for (k = 0; k < lam; k++)
            pair_of[n->pair_d1[k]] = pair_of[n->pair_d2[k]] = k;
        for (e = 0; e < n->ne; e++) {
            int qa = n->quad[n->ea[e]], qb = n->quad[n->eb[e]];
            if (pair_of[e] >= 0) continue;
            if (quad_top(qa) != quad_top(qb)) t->o_rows++;
            if (quad_left(qa) != quad_left(qb)) t->o_cols++;
        }
    }
    for (i = 0; i < n->nt; i++) {
        sel[0][i] = quad_top(n->quad[i]);
        sel[1][i] = !sel[0][i];
        sel[2][i] = quad_left(n->quad[i]);
        sel[3][i] = !sel[2][i];
    }
    for (jm = 0; jm < (1 << lam); jm++) {
        for (k = 0; k < lam; k++) ps[k] = (char)(((jm >> k) & 1) ? PS_JOIN : PS_REMOVED);
        slice_net(n, TYPE_ROWS, ps, 1, &tmp);
        fn(&tmp, sel[0], pool, &t->half[0][jm]);
        fn(&tmp, sel[1], pool, &t->half[1][jm]);
        slice_net(n, TYPE_COLS, ps, 2, &tmp);
        fn(&tmp, sel[2], pool, &t->half[2][jm]);
        fn(&tmp, sel[3], pool, &t->half[3][jm]);
    }
    for (code = 0; code < pow3[lam]; code++) {
        int has_join = 0, c = code;
        for (k = 0; k < lam; k++) {
            ps[k] = (char)(c % 3);
            if (ps[k] == PS_JOIN) has_join = 1;
            c /= 3;
        }
        if (!has_join) {
            slice_net(n, TYPE_ROWS, ps, 0, &tmp);
            fn(&tmp, NIHIL, pool, &t->whole[0][code]);
            t->whole[1][code] = t->whole[0][code];
        } else {
            slice_net(n, TYPE_ROWS, ps, 0, &tmp);
            fn(&tmp, NIHIL, pool, &t->whole[0][code]);
            slice_net(n, TYPE_COLS, ps, 0, &tmp);
            fn(&tmp, NIHIL, pool, &t->whole[1][code]);
        }
    }
}

/* ---------- join slicing and the sums of C3 ---------- */

#define MODE_BEST 0
#define MODE_KEEP 1             /* every join kept (G = F) */
#define MODE_SLICE 2            /* every join sliced (G = R) */

/*
 * c[J] for J in R (indexed by the mask). For every shape F in R:
 * val[F] = min over F in G in R of 2^(lg |G - F|) c[R - G], arg[F] = G.
 * Ties: fewest sliced joins, then the smallest G.
 */
static void
join_choice (
    const Cost *c,
    int         rm,
    int         lg,
    int         mode,
    Cost       *val,
    int        *arg)
{
    int fm = rm;

    for (;;) {
        int rest = rm ^ fm, sub = rest, have = 0, best_n = 0;

        for (;;) {
            int gm = fm | sub, ns = popcount_int(sub);
            if (mode == MODE_BEST || (mode == MODE_KEEP && sub == 0)
                || (mode == MODE_SLICE && sub == rest)) {
                Cost v = c[rm ^ gm];
                int cmp;
                cost_shl(&v, lg * ns);
                cmp = have ? cost_cmp(&v, &val[fm]) : -1;
                if (cmp < 0 || (cmp == 0 && (ns < best_n || (ns == best_n && gm < arg[fm])))) {
                    val[fm] = v;
                    arg[fm] = gm;
                    best_n = ns;
                    have = 1;
                }
            }
            if (sub == 0) break;
            sub = (sub - 1) & rest;
        }
        if (fm == 0) break;
        fm = (fm - 1) & rm;
    }
}

/* halves: val[side][F], arg[side][F] for the four sides */
static void
m2_prepare (
    const Tables *t,
    int           rm,
    int           mode,
    Cost          val[][NSUB],
    int           arg[][NSUB])
{
    int side;

    for (side = 0; side < 4; side++)
        join_choice(t->half[side], rm, 1, mode, val[side], arg[side]);
}

/* M2(R, h) of C3 */
static void
m2_sum (
    const Tables *t,
    int           rm,
    int           h,
    Cost          val[][NSUB],
    Cost         *out)
{
    int r = popcount_int(rm), type;

    cost_zero(out);
    for (type = 0; type < 2; type++) {
        Cost s;
        int fm = rm;

        cost_zero(&s);
        for (;;) {
            unsigned long cnt = shape_cnt[type][r][h + 1][popcount_int(fm)];
            if (cnt != 0) {
                Cost v = val[2 * type][fm];
                cost_add(&v, &val[2 * type + 1][fm]);
                cost_add_pow2(&v, 0);
                cost_mul_ul(&v, cnt);
                cost_add(&s, &v);
            }
            if (fm == 0) break;
            fm = (fm - 1) & rm;
        }
        cost_shl(&s, (type == TYPE_ROWS ? t->o_rows : t->o_cols) + 2 * (t->lam - r));
        cost_add(out, &s);
    }
}

/* whole form, kept set km, rotated set rm: val[type][F], arg[type][F] */
static void
m2w_prepare (
    const Tables *t,
    int           km,
    int           rm,
    int           mode,
    Cost          val[][NSUB],
    int           arg[][NSUB])
{
    static Cost c[NSUB];
    int type, jm, k;

    for (type = 0; type < 2; type++) {
        jm = rm;
        for (;;) {
            int code = 0;
            for (k = 0; k < t->lam; k++) {
                if ((km >> k) & 1) code += PS_KEPT * pow3[k];
                else if ((jm >> k) & 1) code += PS_JOIN * pow3[k];
            }
            c[jm] = t->whole[type][code];
            if (jm == 0) break;
            jm = (jm - 1) & rm;
        }
        join_choice(c, rm, 2, mode, val[type], arg[type]);
    }
}

/* M2w(K, P, R, h) of C3; np = |P| */
static void
m2w_sum (
    int   np,
    int   rm,
    int   h,
    Cost  val[][NSUB],
    Cost *out)
{
    int r = popcount_int(rm), type;

    cost_zero(out);
    for (type = 0; type < 2; type++) {
        int fm = rm;

        for (;;) {
            unsigned long cnt = shape_cnt[type][r][h + 1][popcount_int(fm)];
            if (cnt != 0) {
                Cost v = val[type][fm];
                cost_mul_ul(&v, cnt);
                cost_add(out, &v);
            }
            if (fm == 0) break;
            fm = (fm - 1) & rm;
        }
    }
    cost_shl(out, 2 * np);
}

/* ---------- every method of one network and one pairing ---------- */

typedef struct {
    Cost m0opt, m1, m1w, m2, m2w, m2w_nokept;
    int join_sliced;            /* shapes whose best choice slices a join */
    /* where the minima sit (first found): pairing, rotated set or
     * assignment code (base 3, digit k = pair k's PS_ state), h */
    int a2_pair, a2_rm, a2_h;
    int aw_pair, aw_code, aw_h;
} Eval;

/* shapes F in rm whose chosen G is not F itself */
static int
count_sliced (
    int        rm,
    const int *arg)
{
    int fm = rm, c = 0;

    for (;;) {
        if (arg[fm] != fm) c++;
        if (fm == 0) break;
        fm = (fm - 1) & rm;
    }
    return c;
}

static void
eval_tables (
    const Tables *t,
    Eval         *ev)
{
    static Cost val[4][NSUB];
    static int arg[4][NSUB];
    int lam = t->lam, full = (1 << lam) - 1, rm, h, code, k;
    int have_m1 = 0, have_m2 = 0, have_w = 0, have_nk = 0;
    Cost c;

    ev->m0opt = t->whole[0][(pow3[lam] - 1) / 2];
    ev->m1w = t->whole[0][0];
    cost_shl(&ev->m1w, 2 * lam);
    ev->join_sliced = 0;
    ev->a2_pair = ev->a2_rm = ev->a2_h = 0;
    ev->aw_pair = ev->aw_code = ev->aw_h = 0;
    for (rm = 0; rm <= full; rm++) {
        m2_prepare(t, rm, MODE_BEST, val, arg);
        for (k = 0; k < 4; k++) ev->join_sliced += count_sliced(rm, arg[k]);
        for (h = -1; h <= popcount_int(rm); h++) {
            m2_sum(t, rm, h, val, &c);
            if (rm == 0 && (!have_m1 || cost_cmp(&c, &ev->m1) < 0)) {
                ev->m1 = c;
                have_m1 = 1;
            }
            if (!have_m2 || cost_cmp(&c, &ev->m2) < 0) {
                ev->m2 = c;
                ev->a2_rm = rm;
                ev->a2_h = h;
                have_m2 = 1;
            }
        }
    }
    for (code = 0; code < pow3[lam]; code++) {
        int km = 0, np = 0, cc = code;

        rm = 0;
        for (k = 0; k < lam; k++) {
            int dg = cc % 3;
            if (dg == PS_KEPT) km |= 1 << k;
            else if (dg == PS_JOIN) rm |= 1 << k;
            else np++;
            cc /= 3;
        }
        m2w_prepare(t, km, rm, MODE_BEST, val, arg);
        ev->join_sliced += count_sliced(rm, arg[0]) + count_sliced(rm, arg[1]);
        for (h = -1; h <= popcount_int(rm); h++) {
            m2w_sum(np, rm, h, val, &c);
            if (!have_w || cost_cmp(&c, &ev->m2w) < 0) {
                ev->m2w = c;
                ev->aw_code = code;
                ev->aw_h = h;
                have_w = 1;
            }
            if (km == 0 && (!have_nk || cost_cmp(&c, &ev->m2w_nokept) < 0)) {
                ev->m2w_nokept = c;
                have_nk = 1;
            }
        }
    }
}

/* exact N_min(lam) = min_h (N_rows + N_cols), lam <= LS */
static unsigned long
surv_min_exact (
    int lam)
{
    unsigned long best = 0;
    int h, f;

    for (h = -1; h <= lam; h++) {
        unsigned long v = 0;
        for (f = 0; f <= lam; f++)
            v += binom[lam][f] * (shape_cnt[0][lam][h + 1][f] + shape_cnt[1][lam][h + 1][f]);
        if (h == -1 || v < best) best = v;
    }
    return best;
}

/*
 * The implementation checks of P3 (A3, A3b) and the containments: 0 if
 * all hold. With DP trees these are theorems; a failure is a bug.
 *   A3   M2 4^lam >= M1 Nmin; M2w(no kept) 4^lam >= M1w Nmin;
 *        M2w 4^lam >= M0opt Nmin
 *   A3b  M0opt <= M1, M0opt <= M1w
 *   containment  M2 <= M1; M2w <= M0opt; M2w <= M1w
 *   joins  with optimal trees slicing a join never strictly wins (a
 *        join index at most doubles every step of a side's tree, and
 *        ties keep the join), so the best choice never slices one
 */
static int
floor_checks (
    const Eval *ev,
    int         lam,
    int         with_a3b)
{
    unsigned long nmin = surv_min_exact(lam);
    Cost l, r;
    int bad = 0;

    l = ev->m2; cost_shl(&l, 2 * lam);
    r = ev->m1; cost_mul_ul(&r, nmin);
    if (cost_cmp(&l, &r) < 0) bad |= 1;
    l = ev->m2w_nokept; cost_shl(&l, 2 * lam);
    r = ev->m1w; cost_mul_ul(&r, nmin);
    if (cost_cmp(&l, &r) < 0) bad |= 2;
    l = ev->m2w; cost_shl(&l, 2 * lam);
    r = ev->m0opt; cost_mul_ul(&r, nmin);
    if (cost_cmp(&l, &r) < 0) bad |= 4;
    if (with_a3b) {
        if (cost_cmp(&ev->m0opt, &ev->m1) > 0) bad |= 8;
        if (cost_cmp(&ev->m0opt, &ev->m1w) > 0) bad |= 16;
        if (ev->join_sliced != 0) bad |= 256;
    }
    if (cost_cmp(&ev->m2, &ev->m1) > 0) bad |= 32;
    if (cost_cmp(&ev->m2w, &ev->m0opt) > 0) bad |= 64;
    if (cost_cmp(&ev->m2w, &ev->m1w) > 0) bad |= 128;
    return bad;
}

/* ---------- pairings ---------- */

static Sors
tuple_stream (
    const int *v,
    int        k,
    int        which)
{
    Sors base;

    sors_seminare(&base, (i64)SEMEN_D137, (i64)fnv_tuple(v, k));
    return sors_derivare(&base, (i64)which);
}

static int
next_perm (
    int *a,
    int  m)
{
    int i = m - 2, j, t;

    while (i >= 0 && a[i] > a[i + 1]) i--;
    if (i < 0) return 0;
    j = m - 1;
    while (a[j] < a[i]) j--;
    t = a[i]; a[i] = a[j]; a[j] = t;
    for (i = i + 1, j = m - 1; i < j; i++, j--) {
        t = a[i]; a[i] = a[j]; a[j] = t;
    }
    return 1;
}

/*
 * The registered pairings (C4): every permutation at lambda <= 4; the
 * index order plus 7 seeded shuffles at lambda = 5, 6, each redrawn
 * while it equals the index order or an earlier one. Returns the count.
 */
static int
registered_pairings (
    int   lam,
    Sors *ps,
    int   perms[][LS])
{
    int np = 0, k, i;

    for (k = 0; k < lam; k++) perms[0][k] = k;
    np = 1;
    if (lam <= 4) {
        int cur[LS];
        for (k = 0; k < lam; k++) cur[k] = k;
        while (next_perm(cur, lam)) {
            for (k = 0; k < lam; k++) perms[np][k] = cur[k];
            np++;
        }
        return np;
    }
    while (np < 8) {
        int cand[LS], dup = 0, tries = 0;
        do {
            if (++tries > 10000) fatal("pairings: no new shuffle");
            shuffle(ps, cand, lam);
            dup = 0;
            for (i = 0; i < np && !dup; i++) {
                int same = 1;
                for (k = 0; k < lam; k++) if (perms[i][k] != cand[k]) same = 0;
                if (same) dup = 1;
            }
        } while (dup);
        for (k = 0; k < lam; k++) perms[np][k] = cand[k];
        np++;
    }
    return np;
}

/*
 * The search evaluation of one network (T2 runs this on the registered
 * grid): DP trees, min over the registered pairings. The base network's
 * pairs must be in index order (pair k = d1 + k, d2 + k).
 */
static void dump_block (FILE *dump, const char *stem, int a, int b, int c,
                        const Net *net, int with_values, const unsigned long *brute,
                        const Tables *tab, const Eval *ev);

static int
search_eval (
    const Net *base,
    Sors      *ps,
    Piscina   *pool,
    Eval      *out,
    int       *bad,
    FILE      *dump,
    int        dump_id)
{
    static Net net;
    static Tables tab;
    static int perms[24][LS];
    int lam = base->npair, np, i, k, d2 = base->pair_d2[0];

    np = registered_pairings(lam, ps, perms);
    *bad = 0;
    for (i = 0; i < np; i++) {
        Eval ev;

        net = *base;
        for (k = 0; k < lam; k++) net.pair_d2[k] = d2 + perms[i][k];
        check_pairs(&net);
        build_tables(&net, cost_dp, pool, &tab);
        eval_tables(&tab, &ev);
        *bad |= floor_checks(&ev, lam, 1);
        if (dump != NIHIL) dump_block(dump, "f", dump_id, lam, i, &net, 0, NIHIL, &tab, &ev);
        if (i == 0) {
            *out = ev;
        } else {
            if (cost_cmp(&ev.m0opt, &out->m0opt) != 0 || cost_cmp(&ev.m1, &out->m1) != 0
                || cost_cmp(&ev.m1w, &out->m1w) != 0)
                fatal("search_eval: M0opt, M1 or M1w depends on the pairing");
            if (cost_cmp(&ev.m2, &out->m2) < 0) {
                out->m2 = ev.m2;
                out->a2_pair = i;
                out->a2_rm = ev.a2_rm;
                out->a2_h = ev.a2_h;
            }
            if (cost_cmp(&ev.m2w, &out->m2w) < 0) {
                out->m2w = ev.m2w;
                out->aw_pair = i;
                out->aw_code = ev.aw_code;
                out->aw_h = ev.aw_h;
            }
            if (cost_cmp(&ev.m2w_nokept, &out->m2w_nokept) < 0) out->m2w_nokept = ev.m2w_nokept;
        }
    }
    return np;
}

/* ---------- values, brute force, the counting ring ---------- */

#define LEGMAX 24
#define AT_FREE 0
#define AT_FIX 1
#define AT_JOIN 2

typedef struct {
    int kind;
    int val;                    /* AT_FIX: the leg's value */
    int join;                   /* AT_JOIN: join number 2 k + side */
    int neg;                    /* AT_JOIN: leg value = not the join index */
    long coef[2];               /* AT_JOIN: factor by LEG value (prepared entry) */
} Attach;

static Attach att[MAXE][2];     /* [edge][0 = ea end, 1 = eb end] */
static i32 *gvals[MAXT];        /* entries of the current instance */
static int gdeg[MAXT];
static int gleg_e[MAXT][LEGMAX];    /* legs = incident edges ascending */
static int gleg_end[MAXT][LEGMAX];
static unsigned long mult_count;    /* ring multiplications (P2) */
static unsigned long prepared_count;    /* entries prepared: not multiplications */
static unsigned long runs_count;
static const Anulus *ring_base = NIHIL;
static Anulus ring_count;

static b32
mul_counting (
    const Anulus *anulus,
    const void   *a,
    const void   *b,
    Piscina      *piscina,
    void         *exitus)
{
    (void)anulus;
    mult_count++;
    return ring_base->multiplica(ring_base, a, b, piscina, exitus);
}

static void
ring_set (
    unsigned long  p,
    Piscina       *ring_pool)
{
    static const Anulus *cache[2] = { NIHIL, NIHIL };
    int slot = p == PRIME_A ? 0 : 1;

    if (p != PRIME_A && p != PRIME_B) fatal("ring_set: unregistered prime");
    if (cache[slot] == NIHIL) cache[slot] = anulus_residuorum((i32)p, ring_pool);
    ring_base = cache[slot];
    if (ring_base == NIHIL) fatal("anulus_residuorum");
    ring_count = *ring_base;
    ring_count.multiplica = mul_counting;
}

/* entries in [0, 2^16), tensors in order, entries in order (C4) */
static void
instance_values (
    const Net *n,
    Sors      *vs)
{
    int t, e;
    unsigned long a;

    for (t = 0; t < n->nt; t++) gdeg[t] = 0;
    for (e = 0; e < n->ne; e++) {
        int end;
        for (end = 0; end < 2; end++) {
            t = end == 0 ? n->ea[e] : n->eb[e];
            if (gdeg[t] >= LEGMAX) fatal("instance: too many legs to execute");
            gleg_e[t][gdeg[t]] = e;
            gleg_end[t][gdeg[t]] = end;
            gdeg[t]++;
        }
    }
    for (t = 0; t < n->nt; t++) {
        unsigned long size = 1UL << gdeg[t];
        gvals[t] = (i32 *)malloc(sizeof(i32) * (size_t)size);
        if (gvals[t] == NIHIL) fatal("instance: memory");
        for (a = 0; a < size; a++) gvals[t][a] = sors_intra(vs, (i32)65536);
    }
}

static void
instance_free (
    const Net *n)
{
    int t;

    for (t = 0; t < n->nt; t++) {
        free(gvals[t]);
        gvals[t] = NIHIL;
    }
}

/* sum over all edge assignments of the product of entries, mod p */
static unsigned long
brute_value (
    const Net     *n,
    unsigned long  p)
{
    unsigned long total = 0, a, lim;
    int t, q;

    if (n->ne > 26) fatal("brute force: more than 26 edges");
    lim = 1UL << n->ne;
    for (a = 0; a < lim; a++) {
        unsigned long prod = 1;
        for (t = 0; t < n->nt; t++) {
            unsigned long idx = 0;
            for (q = 0; q < gdeg[t]; q++)
                idx = (idx << 1) | ((a >> gleg_e[t][q]) & 1UL);
            prod = prod * ((unsigned long)gvals[t][idx] % p) % p;
        }
        total += prod;
        if (total >= p) total -= p;
    }
    return total;
}

/* ---------- executing one fixed network of a slice ---------- */

/*
 * The network described by att[][] on the tensors of sel (NIHIL: all):
 * built here from the attachments, never from a shape network (P2).
 * Indices: free edges in edge order, then joins by number; tensor legs
 * in that order; entries prepared from the instance (sub-table at the
 * fixed values, join relabel and factor). Ordered with M0's options,
 * executed through contractio_exsequi_anulo on the counting ring.
 */
static unsigned long
run_slice (
    const Net     *n,
    const int     *sel,
    unsigned long  p,
    Piscina       *pool)
{
    static int eidx[MAXE];
    static int jidx[2 * MAXP], jseen[2 * MAXP];
    PiscinaNotatio nota = piscina_notare(pool);
    ContractioRete *r = contractio_rete_creare(pool);
    ContractioOrdo *ordo;
    const void **vp;
    i32 out = 0, id;
    int e, t, q, j, nsel = 0, k = 0;

    for (e = 0; e < n->ne; e++) {
        int in_a = sel == NIHIL || sel[n->ea[e]], in_b = sel == NIHIL || sel[n->eb[e]];
        eidx[e] = -1;
        if (att[e][0].kind != AT_FREE && att[e][1].kind != AT_FREE) continue;
        if (att[e][0].kind != att[e][1].kind) fatal("run_slice: edge free at one end");
        if (in_a != in_b) fatal("run_slice: free edge leaves the selection");
        if (!in_a) continue;
        if (!contractio_index_addere(r, 2, &id)) fatal("index_addere");
        eidx[e] = (int)id;
    }
    memset(jseen, 0, sizeof(jseen));
    for (e = 0; e < n->ne; e++)
        for (q = 0; q < 2; q++) {
            t = q == 0 ? n->ea[e] : n->eb[e];
            if (att[e][q].kind != AT_JOIN) continue;
            if (sel != NIHIL && !sel[t]) continue;
            jseen[att[e][q].join]++;
        }
    for (j = 0; j < 2 * MAXP; j++) {
        jidx[j] = -1;
        if (jseen[j] == 0) continue;
        if (jseen[j] != 2) fatal("run_slice: join without two ends");
        if (!contractio_index_addere(r, 2, &id)) fatal("index_addere");
        jidx[j] = (int)id;
    }
    for (t = 0; t < n->nt; t++) if (sel == NIHIL || sel[t]) nsel++;
    vp = (const void **)piscina_allocare(pool, (memoriae_index)nsel * sizeof(void *));
    for (t = 0; t < n->nt; t++) {
        i32 legs[LEGMAX];
        int src[LEGMAX], val[LEGMAX];
        int nl = 0, i;
        unsigned long a, size;
        i32 *tab;

        if (sel != NIHIL && !sel[t]) continue;
        for (q = 0; q < gdeg[t]; q++) {
            const Attach *at = &att[gleg_e[t][q]][gleg_end[t][q]];
            if (at->kind == AT_FREE) {
                legs[nl] = (i32)eidx[gleg_e[t][q]];
                src[nl++] = q;
            } else if (at->kind == AT_FIX) {
                val[q] = at->val;
            }
        }
        for (j = 0; j < 2 * MAXP; j++) {
            if (jidx[j] < 0) continue;
            for (q = 0; q < gdeg[t]; q++) {
                const Attach *at = &att[gleg_e[t][q]][gleg_end[t][q]];
                if (at->kind == AT_JOIN && at->join == j) {
                    legs[nl] = (i32)jidx[j];
                    src[nl++] = q;
                }
            }
        }
        size = 1UL << nl;
        tab = (i32 *)piscina_allocare(pool, (memoriae_index)size * sizeof(i32));
        for (a = 0; a < size; a++) {
            unsigned long idx = 0, entry;
            long cf = 1;

            for (i = 0; i < nl; i++) {
                const Attach *at = &att[gleg_e[t][src[i]]][gleg_end[t][src[i]]];
                int bit = (int)((a >> (nl - 1 - i)) & 1UL);
                if (at->kind == AT_JOIN) {
                    bit ^= at->neg;
                    cf *= at->coef[bit];
                }
                val[src[i]] = bit;
            }
            for (q = 0; q < gdeg[t]; q++) idx = (idx << 1) | (unsigned long)val[q];
            entry = (unsigned long)gvals[t][idx] % p;
            if (cf != 1) {
                unsigned long cm = (unsigned long)(((cf % (long)p) + (long)p) % (long)p);
                entry = entry * cm % p;
            }
            tab[a] = (i32)entry;
        }
        prepared_count += size;
        if (!contractio_tensor_addere(r, nl ? legs : NIHIL, (i32)nl, &id))
            fatal("tensor_addere");
        vp[k++] = tab;
    }
    if (!contractio_rete_clausum(r)) fatal("run_slice: network not closed");
    ordo = order_once(r, CONATUS_M0, (unsigned long)SEMEN_BASE,
                      CONTRACTIO_CANDIDATUS_OMNES, pool);
    if (!contractio_exsequi_anulo(r, ordo, (const void *const *)vp, &ring_count, pool, &out))
        fatal("contractio_exsequi_anulo refused");
    runs_count++;
    piscina_reficere(pool, nota);
    return (unsigned long)out;
}

/*
 * One side of one rotated pair. vec: the state on (first, second),
 * indexed 2 first + second. A fixing (one entry) fixes both legs. A
 * join (two entries, first = 0 and first = 1) either stays - one index,
 * the second leg equal or opposite to it, the entries' values folded
 * into the first tensor - or is sliced (keep == 0): entry `pick`, both
 * legs fixed. Returns the scalar left over (1 for a kept join).
 */
static long
attach_side (
    int        fe,
    int        fend,
    int        se,
    int        send,
    const int *vec,
    int        keep,
    int        joinno,
    int        pick)
{
    int nz[2], cnt = 0, i;

    for (i = 0; i < 4; i++)
        if (vec[i] != 0) {
            if (cnt == 2) fatal("state with more than two entries");
            nz[cnt++] = i;
        }
    if (cnt == 0) fatal("zero state");
    if (cnt == 1 || !keep) {
        int i0 = nz[cnt == 1 ? 0 : pick];
        att[fe][fend].kind = AT_FIX;
        att[fe][fend].val = i0 >> 1;
        att[se][send].kind = AT_FIX;
        att[se][send].val = i0 & 1;
        return (long)vec[i0];
    }
    if ((nz[0] >> 1) != 0 || (nz[1] >> 1) != 1 || ((nz[0] ^ nz[1]) & 1) != 1)
        fatal("join state is not a matching of the two legs");
    att[fe][fend].kind = AT_JOIN;
    att[fe][fend].join = joinno;
    att[fe][fend].neg = 0;
    att[fe][fend].coef[0] = (long)vec[nz[0]];
    att[fe][fend].coef[1] = (long)vec[nz[1]];
    att[se][send].kind = AT_JOIN;
    att[se][send].join = joinno;
    att[se][send].neg = nz[0] & 1;
    att[se][send].coef[0] = 1;
    att[se][send].coef[1] = 1;
    return 1;
}

/* pair k in basis state b: side 0 = top / left, side 1 = bottom / right */
static long
attach_pair_side (
    const Net *n,
    int        k,
    int        type,
    int        side,
    int        b,
    int        keep,
    int        pick)
{
    int e1 = n->pair_d1[k], e2 = n->pair_d2[k];
    int x_end = n->quad[n->ea[e1]] == Q_TL ? 0 : 1, v_end = 1 - x_end;
    int u_end = n->quad[n->ea[e2]] == Q_TR ? 0 : 1, y_end = 1 - u_end;
    int vec[4];

    if (type == TYPE_ROWS) {
        if (side == 0) {
            apply_ss(rows_basis[b], vec);
            return attach_side(e1, x_end, e2, u_end, vec, keep, 2 * k, pick);
        }
        return attach_side(e2, y_end, e1, v_end, rows_basis[b], keep, 2 * k + 1, pick);
    }
    if (side == 0)
        return attach_side(e1, x_end, e2, y_end, cols_basis[b], keep, 2 * k, pick);
    return attach_side(e2, u_end, e1, v_end, cols_basis[b], keep, 2 * k + 1, pick);
}

static unsigned long
signed_mod (
    unsigned long v,
    long          scal,
    unsigned long p)
{
    if (scal != 1 && scal != -1) fatal("slice scalar is not a sign");
    return scal == 1 ? v : (p - v) % p;
}

/*
 * One configuration, every slice from its own basis tuple. state[k] =
 * PS_REMOVED (plain), PS_KEPT (whole form only) or PS_JOIN (rotated).
 * garg: the G of every shape (halves: rows top, rows bottom, columns
 * left, columns right; whole: rows, columns), from the cost side.
 * Returns the value mod p; multiplications are in mult_count.
 */
static unsigned long
exec_config (
    const Net     *n,
    int            halves,
    const char    *state,
    int            h,
    int            garg[][NSUB],
    unsigned long  p,
    Piscina       *pool)
{
    static int sel[2][MAXT];
    static int pair_of[MAXE], plain_e[MAXE];
    int rpos[LS];
    unsigned long total = 0, inv2 = (p + 1) / 2;
    int r = 0, k, e, t, type;

    for (k = 0; k < n->npair; k++)
        if (state[k] == PS_JOIN) {
            if (r >= LS) fatal("exec_config: too many rotated pairs");
            rpos[r++] = k;
        }
    for (e = 0; e < n->ne; e++) pair_of[e] = -1;
    for (k = 0; k < n->npair; k++)
        pair_of[n->pair_d1[k]] = pair_of[n->pair_d2[k]] = k;
    for (type = 0; type < 2; type++) {
        unsigned long ntup = 1UL << (2 * r), code;
        int npe = 0;

        for (t = 0; t < n->nt; t++) {
            sel[0][t] = type == TYPE_ROWS ? quad_top(n->quad[t]) : quad_left(n->quad[t]);
            sel[1][t] = !sel[0][t];
        }
        for (e = 0; e < n->ne; e++) {
            int qa = n->quad[n->ea[e]], qb = n->quad[n->eb[e]];
            int crosses = type == TYPE_ROWS ? quad_top(qa) != quad_top(qb)
                                            : quad_left(qa) != quad_left(qb);
            att[e][0].kind = att[e][1].kind = AT_FREE;
            if (pair_of[e] >= 0) {
                if (state[pair_of[e]] == PS_REMOVED) plain_e[npe++] = e;
                else if (state[pair_of[e]] == PS_KEPT && halves)
                    fatal("exec_config: kept pair in the halves form");
            } else if (halves && crosses) {
                plain_e[npe++] = e;
            }
        }
        if (npe > 24) fatal("exec_config: too many plain edges");
        for (code = 0; code < ntup; code++) {
            int b[LS], slpos[LS];
            int d = 0, fm = 0, njoin, i;
            long w;
            unsigned long wmod, slice_sum = 0, pa;

            for (i = 0; i < r; i++) {
                b[i] = (int)((code >> (2 * i)) & 3UL);
                if (b[i] != 0) d++;
                if (is_fixing(type, b[i])) fm |= 1 << rpos[i];
            }
            w = mu_of(type, r, h, d);
            if (w == 0) continue;
            /* rotated pair ends are never free; each side sets its own two */
            for (i = 0; i < r; i++) {
                int e1 = n->pair_d1[rpos[i]], e2 = n->pair_d2[rpos[i]];
                att[e1][0].kind = att[e1][1].kind = AT_FIX;
                att[e2][0].kind = att[e2][1].kind = AT_FIX;
                att[e1][0].val = att[e1][1].val = 0;
                att[e2][0].val = att[e2][1].val = 0;
            }
            njoin = r - popcount_int(fm);
            wmod = (unsigned long)(((w % (long)p) + (long)p) % (long)p);
            for (i = 0; i < njoin; i++) wmod = wmod * inv2 % p;
            for (pa = 0; pa < (1UL << npe); pa++) {
                for (i = 0; i < npe; i++) {
                    int bit = (int)((pa >> i) & 1UL);
                    att[plain_e[i]][0].kind = att[plain_e[i]][1].kind = AT_FIX;
                    att[plain_e[i]][0].val = att[plain_e[i]][1].val = bit;
                }
                if (halves) {
                    i32 sv[2], prod = 0;
                    int side;

                    for (side = 0; side < 2; side++) {
                        int gm = garg[2 * type + side][fm], ns = 0;
                        unsigned long pk, acc = 0;

                        for (i = 0; i < r; i++) {
                            slpos[i] = -1;
                            if (!((fm >> rpos[i]) & 1) && ((gm >> rpos[i]) & 1)) slpos[i] = ns++;
                        }
                        for (pk = 0; pk < (1UL << ns); pk++) {
                            long scal = 1;
                            for (i = 0; i < r; i++)
                                scal *= attach_pair_side(n, rpos[i], type, side, b[i],
                                    !((gm >> rpos[i]) & 1),
                                    slpos[i] >= 0 ? (int)((pk >> slpos[i]) & 1UL) : 0);
                            acc = (acc + signed_mod(run_slice(n, sel[side], p, pool), scal, p)) % p;
                        }
                        sv[side] = (i32)acc;
                    }
                    if (!ring_count.multiplica(&ring_count, &sv[0], &sv[1], pool, &prod))
                        fatal("ring multiply");
                    slice_sum = (slice_sum + (unsigned long)prod) % p;
                } else {
                    int gm = garg[type][fm], ns = 0;
                    unsigned long pk;

                    for (i = 0; i < r; i++) {
                        slpos[i] = -1;
                        if (!((fm >> rpos[i]) & 1) && ((gm >> rpos[i]) & 1)) slpos[i] = ns++;
                    }
                    for (pk = 0; pk < (1UL << (2 * ns)); pk++) {
                        long scal = 1;
                        int side;
                        for (side = 0; side < 2; side++)
                            for (i = 0; i < r; i++)
                                scal *= attach_pair_side(n, rpos[i], type, side, b[i],
                                    !((gm >> rpos[i]) & 1),
                                    slpos[i] >= 0
                                        ? (int)((pk >> (2 * slpos[i] + side)) & 1UL) : 0);
                        slice_sum = (slice_sum
                            + signed_mod(run_slice(n, NIHIL, p, pool), scal, p)) % p;
                    }
                }
            }
            total = (total + wmod * slice_sum % p) % p;
        }
    }
    return total;
}

/* the aggregated cost of the same configuration (C3), and its G's */
static void
cost_config (
    const Tables *t,
    int           halves,
    const char   *state,
    int           h,
    int           mode,
    int           garg[][NSUB],
    Cost         *out)
{
    static Cost val[4][NSUB];
    int km = 0, rm = 0, np = 0, k;

    for (k = 0; k < t->lam; k++) {
        if (state[k] == PS_KEPT) km |= 1 << k;
        else if (state[k] == PS_JOIN) rm |= 1 << k;
        else np++;
    }
    if (halves) {
        if (km != 0) fatal("cost_config: kept pair in the halves form");
        m2_prepare(t, rm, mode, val, garg);
        m2_sum(t, rm, h, val, out);
    } else {
        m2w_prepare(t, km, rm, mode, val, garg);
        m2w_sum(np, rm, h, val, out);
    }
}

/* ---------- T1 checks ---------- */

static int t1_fail = 0;

static void
t1_check (
    int         ok,
    const char *what)
{
    if (!ok) {
        t1_fail++;
        printf("  RED: %s\n", what);
    }
}

/*
 * A2: the closed-form counts against direct enumeration of all 4^lam
 * basis tuples, lam <= 12: per shape and h, and the totals. Then the
 * Delta_s table.
 */
static void
t1_survivors (
    FILE *dump)
{
    static unsigned long tally[2][1 << 12][13];
    static const double plan_delta[5][2] = {
        { 2, 1.19 }, { 4, 1.68 }, { 6, 2.27 }, { 10, 3.35 }, { 32, 8.59 }
    };
    int lam, h, type, fm, d, j, i;
    long shapes = 0, totals = 0, bad_shape = 0, bad_total = 0;

    printf("\n=== A2: survivors and shape counts, lambda 1..12 (4^lambda tuples enumerated) ===\n");
    for (lam = 1; lam <= 12; lam++) {
        unsigned long code, ntup = 1UL << (2 * lam);

        memset(tally, 0, sizeof(tally));
        for (code = 0; code < ntup; code++) {
            int fr = 0, fc = 0;
            d = 0;
            for (j = 0; j < lam; j++) {
                int b = (int)((code >> (2 * j)) & 3UL);
                if (b != 0) d++;
                if (is_fixing(TYPE_ROWS, b)) fr |= 1 << j;
                if (is_fixing(TYPE_COLS, b)) fc |= 1 << j;
            }
            tally[0][fr][d]++;
            tally[1][fc][d]++;
        }
        for (h = -1; h <= lam; h++)
            for (type = 0; type < 2; type++) {
                unsigned long total = 0;
                double closed = surv_total(type, lam, h);
                for (fm = 0; fm < (1 << lam); fm++) {
                    unsigned long cnt = 0;
                    for (d = 0; d <= lam; d++)
                        if (mu_of(type, lam, h, d) != 0) cnt += tally[type][fm][d];
                    shapes++;
                    if (cnt != shape_count(type, lam, h, popcount_int(fm))) bad_shape++;
                    total += cnt;
                }
                totals++;
                if ((double)total != closed) bad_total++;
                if (dump != NIHIL && lam <= 6 && type == 1)
                    fprintf(dump, "SURV %d %d %.0f %lu\n", lam, h,
                            surv_total(TYPE_ROWS, lam, h), total);
            }
    }
    printf("shape counts compared: %ld, mismatches %ld; totals compared: %ld, mismatches %ld\n",
           shapes, bad_shape, totals, bad_total);
    t1_check(bad_shape == 0, "A2 per-shape counts differ from enumeration");
    t1_check(bad_total == 0, "A2 survivor totals differ from enumeration");
    printf("lambda  best h  N_min = min_h(N_rows + N_cols)   4^lambda        Delta_s (bits)\n");
    for (lam = 1; lam <= MAXP; lam++) {
        int bh = 0;
        double nmin;
        if (lam > 12 && lam != 14 && lam != 16 && lam != 24 && lam != 32) continue;
        nmin = surv_min(lam, &bh);
        printf("%4d    %4d    %24.0f   %-14.6g  %6.2f\n", lam, bh, nmin,
               pow(4.0, (double)lam), delta_s(lam));
    }
    for (i = 0; i < 5; i++) {
        double got = delta_s((int)plan_delta[i][0]);
        t1_check(fabs(got - plan_delta[i][1]) < 0.006, "Delta_s differs from the plan's table");
    }
    for (lam = 1; lam <= LS; lam++)
        t1_check((double)surv_min_exact(lam) == surv_min(lam, NIHIL),
                 "N_min: per-shape sum differs from the total formula");
}

/* ---------- DP checks ---------- */

static unsigned long seq_best;
static unsigned long seq_keys[4096];
static int seq_nkeys;

/* every merge sequence; records the cheapest and the tree (its clusters) */
static void
seq_rec (
    const unsigned long *open,
    const int           *leaves,
    int                  cnt,
    unsigned long        acc,
    const int           *clusters,
    int                  ncl)
{
    int i, j, k;

    if (cnt == 1) {
        int sorted[8];
        unsigned long key = 0;
        if (acc < seq_best) seq_best = acc;
        for (i = 0; i < ncl - 1; i++) sorted[i] = clusters[i];
        for (i = 1; i < ncl - 1; i++)
            for (j = i; j > 0 && sorted[j - 1] > sorted[j]; j--) {
                k = sorted[j]; sorted[j] = sorted[j - 1]; sorted[j - 1] = k;
            }
        for (i = 0; i < ncl - 1; i++) key = (key << 6) | (unsigned long)sorted[i];
        if (seq_nkeys >= 4096) fatal("seq_rec: too many sequences");
        seq_keys[seq_nkeys++] = key;
        return;
    }
    for (i = 0; i < cnt; i++)
        for (j = i + 1; j < cnt; j++) {
            unsigned long no[8], w;
            int nl[8], ncs[8];
            int c = 0, m = 0;

            for (w = open[i] | open[j]; w != 0; w &= w - 1) c++;
            for (k = 0; k < cnt; k++)
                if (k != i && k != j) {
                    no[m] = open[k];
                    nl[m++] = leaves[k];
                }
            no[m] = open[i] ^ open[j];
            nl[m++] = leaves[i] | leaves[j];
            for (k = 0; k < ncl; k++) ncs[k] = clusters[k];
            ncs[ncl] = leaves[i] | leaves[j];
            seq_rec(no, nl, m, acc + (1UL << c), ncs, ncl + 1);
        }
}

static int
cmp_ul (
    const void *a,
    const void *b)
{
    unsigned long x = *(const unsigned long *)a, y = *(const unsigned long *)b;

    return x < y ? -1 : x > y;
}

/* cell number idx of the registered grid, in run_search's order */
static int
cell_at (
    int   idx,
    Cell *cl)
{
    static const int bundle[4] = { 0, 1, 2, 4 };
    int q, lam, a, b, pi, c, rep, at = 0;

    for (q = 1; q <= 3; q++)
        for (lam = 2; lam <= 6; lam++)
            for (a = 0; a < 4; a++)
                for (b = 0; b < 4; b++) {
                    if (a == 0 && b == 0) continue;
                    for (pi = 0; pi < (q == 3 ? 2 : 1); pi++)
                        for (c = 0; c < 2; c++)
                            for (rep = 0; rep < 6; rep++) {
                                if (at++ != idx) continue;
                                cl->q = q;
                                cl->lam = lam;
                                cl->stb = bundle[a];
                                cl->slr = bundle[b];
                                cl->p_half = pi;
                                cl->c = c;
                                cl->rep = rep;
                                return 1;
                            }
                }
    return 0;
}

static void
cell_tuple (
    const Cell *cl,
    int        *tup)
{
    tup[0] = FAM_SEARCH;
    tup[1] = cl->q;
    tup[2] = cl->lam;
    tup[3] = cl->stb;
    tup[4] = cl->slr;
    tup[5] = cl->p_half;
    tup[6] = cl->c;
    tup[7] = cl->rep;
}

static void
t1_dp (
    Piscina *pool)
{
    static Net net;
    static const int trees[7] = { 0, 0, 1, 3, 15, 105, 945 };
    int nt, rep, i, compared = 0, bad = 0, bad_trees = 0;
    int idx, below = 0, above = 0;
    double gain_max = 0.0;
    Cell cl;

    printf("\n=== DP checks (Method 3) ===\n");
    for (nt = 3; nt <= 6; nt++)
        for (rep = 0; rep < 100; rep++) {
            unsigned long open[8], dpv;
            int leaves[8], clusters[8], tup[3], ne, e, uniq = 0;
            Sors s;

            memset(clusters, 0, sizeof(clusters));

            tup[0] = FAM_DPCHECK;
            tup[1] = nt;
            tup[2] = rep;
            s = tuple_stream(tup, 3, 1);
            net_clear(&net);
            for (i = 0; i < nt; i++) add_tensor(&net, Q_TL);
            ne = nt - 1 + draw(&s, 2 * nt + 1);
            for (e = 0; e < ne; e++) {
                int a = draw(&s, nt), b = draw(&s, nt - 1);
                if (b >= a) b++;
                add_edge(&net, a, b);
            }
            for (i = 0; i < nt; i++) {
                open[i] = 0;
                leaves[i] = 1 << i;
            }
            for (e = 0; e < net.ne; e++) {
                open[net.ea[e]] |= 1UL << e;
                open[net.eb[e]] |= 1UL << e;
            }
            seq_best = ~0UL;
            seq_nkeys = 0;
            seq_rec(open, leaves, nt, 0UL, clusters, 0);
            qsort(seq_keys, (size_t)seq_nkeys, sizeof(seq_keys[0]), cmp_ul);
            for (i = 0; i < seq_nkeys; i++)
                if (i == 0 || seq_keys[i] != seq_keys[i - 1]) uniq++;
            if (uniq != trees[nt]) bad_trees++;
            dpv = dp_cost(&net, NIHIL);
            compared++;
            if (dpv != seq_best) bad++;
        }
    printf("DP against every pairwise tree, 3..6 tensors (3, 15, 105, 945 trees): "
           "%d networks, mismatches %d, wrong tree counts %d\n", compared, bad, bad_trees);
    t1_check(bad == 0, "DP differs from brute force over all trees");
    t1_check(bad_trees == 0, "tree enumeration did not visit (2n - 3)!! trees");

    for (idx = 0; cell_at(idx, &cl); idx++) {
        int tup[8];
        Sors s;
        Cost m0, opt;

        cell_tuple(&cl, tup);
        s = structure_stream(tup, 8);
        gen_search(&net, &cl, &s);
        whole_cost(&net, CONATUS_M0, (unsigned long)SEMEN_BASE, 0, pool, &m0);
        cost_from_ul(&opt, dp_cost(&net, NIHIL));
        i = cost_cmp(&opt, &m0);
        if (i > 0) above++;
        if (i < 0) {
            double g = cost_log2(&m0) - cost_log2(&opt);
            below++;
            if (g > gain_max) gain_max = g;
        }
        piscina_vacare(pool);
    }
    printf("DP <= OPTIMUS (M0, conatus %d) on the %d search networks: DP above on %d, "
           "equal on %d, below on %d (largest gap %.2f bits)\n",
           CONATUS_M0, idx, above, idx - above - below, below, gain_max);
    t1_check(idx == 3600, "search grid is not 3,600 networks");
    t1_check(above == 0, "DP above OPTIMUS on a search network");
}

/* ---------- gadgets: A1, P1, P2 and the oracle dump ---------- */

/*
 * kind 1: 2x2, only the lambda pairs. kind 2: 2x2 with one side edge of
 * each kind. kind 3: two tensors per quadrant, one side edge of each
 * kind, one unpaired TL-BR diagonal. kind 4: three tensors per
 * quadrant (12 tensors). The pairing is a seeded shuffle.
 */
static void
gen_gadget (
    Net  *n,
    int   kind,
    int   lam,
    Sors *s)
{
    Cell cl;
    int perm[MAXP];
    int k, d2;

    cl.q = kind == 3 ? 2 : kind == 4 ? 3 : 1;
    cl.lam = lam;
    cl.stb = kind == 1 ? 0 : 1;
    cl.slr = kind == 1 ? 0 : 1;
    cl.p_half = kind == 4;
    cl.c = 0;
    cl.rep = 0;
    gen_search(n, &cl, s);
    if (kind == 3) add_edge(n, Q_TL * cl.q + draw(s, cl.q), Q_BR * cl.q + draw(s, cl.q));
    shuffle(s, perm, lam);
    d2 = n->pair_d2[0];
    for (k = 0; k < lam; k++) n->pair_d2[k] = d2 + perm[k];
}

static void
dump_cost (
    FILE       *dump,
    const char *key,
    int         h,
    int         with_h,
    const Cost *c)
{
    unsigned long w;

    if (dump == NIHIL) return;
    if (!cost_word(c, &w)) fatal("oracle dump: cost above one word");
    if (with_h) fprintf(dump, "EXPECT %s %d %lu\n", key, h, w);
    else fprintf(dump, "EXPECT %s %lu\n", key, w);
}

/* one oracle block (C6): the network, its pairing, the DP costs */
static void
dump_block (
    FILE                *dump,
    const char          *stem,
    int                  a,
    int                  b,
    int                  c,
    const Net           *net,
    int                  with_values,
    const unsigned long *brute,
    const Tables        *tab,
    const Eval          *ev)
{
    static Cost val[4][NSUB];
    static int garg[4][NSUB];
    int lam = net->npair, e, t, k, h;
    unsigned long i;
    Cost cst;

    if (dump == NIHIL) return;
    fprintf(dump, "NET %s%d_l%d_s%d\nT %d\nQ", stem, a, b, c, net->nt);
    for (t = 0; t < net->nt; t++) fprintf(dump, " %d", net->quad[t]);
    fprintf(dump, "\nE %d\n", net->ne);
    for (e = 0; e < net->ne; e++) fprintf(dump, "%d %d\n", net->ea[e], net->eb[e]);
    fprintf(dump, "PAIRS %d\n", lam);
    for (k = 0; k < lam; k++) fprintf(dump, "%d %d\n", net->pair_d1[k], net->pair_d2[k]);
    if (with_values) {
        for (t = 0; t < net->nt; t++) {
            fprintf(dump, "V %d %lu", t, 1UL << gdeg[t]);
            for (i = 0; i < (1UL << gdeg[t]); i++) fprintf(dump, " %u", gvals[t][i]);
            fprintf(dump, "\n");
        }
        fprintf(dump, "EXPECT BRUTE %lu %lu\n", PRIME_A, brute[0]);
        fprintf(dump, "EXPECT BRUTE %lu %lu\n", PRIME_B, brute[1]);
    }
    dump_cost(dump, "M0OPT", 0, 0, &ev->m0opt);
    dump_cost(dump, "M1", 0, 0, &ev->m1);
    dump_cost(dump, "M1W", 0, 0, &ev->m1w);
    dump_cost(dump, "M2", 0, 0, &ev->m2);
    dump_cost(dump, "M2W", 0, 0, &ev->m2w);
    m2_prepare(tab, (1 << lam) - 1, MODE_BEST, val, garg);
    for (h = -1; h <= lam; h++) {
        m2_sum(tab, (1 << lam) - 1, h, val, &cst);
        dump_cost(dump, "M2ALL", h, 1, &cst);
    }
    m2w_prepare(tab, 0, (1 << lam) - 1, MODE_BEST, val, garg);
    for (h = -1; h <= lam; h++) {
        m2w_sum(0, (1 << lam) - 1, h, val, &cst);
        dump_cost(dump, "M2WALL", h, 1, &cst);
    }
    fprintf(dump, "END\n");
}

/*
 * The search path itself (every registered pairing of a network, the
 * minimum over them) on fixtures: search-style networks from the gadget
 * stream. Each pairing's costs go to the oracle as its own block; here
 * the minimum search_eval returns must equal the minimum over
 * single-pairing evaluations done one at a time.
 */
static void
t1_search_fixtures (
    Piscina *pool,
    FILE    *dump)
{
    static const int spec[6][5] = {     /* q, lambda, stb, slr, c */
        { 2, 3, 1, 1, 0 }, { 2, 2, 2, 1, 1 }, { 1, 4, 1, 1, 0 },
        { 1, 5, 1, 0, 0 }, { 3, 2, 1, 1, 0 }, { 2, 3, 2, 2, 1 }
    };
    static Net net, one;
    static Tables tab;
    static int perms[24][LS];
    int fi, bad_min = 0, bad_floor = 0, total_pairings = 0;

    printf("\n=== Search path on fixtures (every registered pairing; per-pairing blocks to the oracle) ===\n");
    for (fi = 0; fi < 6; fi++) {
        Cell cl;
        int tup[4], bad = 0, np, i, k, d2;
        Sors s, ps, ps2;
        Eval ev, ref, cur;

        cl.q = spec[fi][0];
        cl.lam = spec[fi][1];
        cl.stb = spec[fi][2];
        cl.slr = spec[fi][3];
        cl.p_half = cl.q == 3;
        cl.c = spec[fi][4];
        cl.rep = 0;
        tup[0] = FAM_GADGET;
        tup[1] = 5;
        tup[2] = fi;
        tup[3] = 0;
        s = tuple_stream(tup, 4, 1);
        ps = tuple_stream(tup, 4, 3);
        ps2 = ps;
        gen_search(&net, &cl, &s);
        check_net(&net);
        np = search_eval(&net, &ps, pool, &ev, &bad, dump, fi);
        if (bad) bad_floor++;
        /* the same pairings one at a time */
        if (registered_pairings(cl.lam, &ps2, perms) != np) fatal("fixtures: pairing count");
        d2 = net.pair_d2[0];
        for (i = 0; i < np; i++) {
            one = net;
            for (k = 0; k < cl.lam; k++) one.pair_d2[k] = d2 + perms[i][k];
            build_tables(&one, cost_dp, pool, &tab);
            eval_tables(&tab, &cur);
            if (i == 0) {
                ref = cur;
            } else {
                if (cost_cmp(&cur.m2, &ref.m2) < 0) ref.m2 = cur.m2;
                if (cost_cmp(&cur.m2w, &ref.m2w) < 0) ref.m2w = cur.m2w;
            }
        }
        if (cost_cmp(&ref.m2, &ev.m2) != 0 || cost_cmp(&ref.m2w, &ev.m2w) != 0) bad_min++;
        total_pairings += np;
        printf("f%d  q%d lam%d tb%d lr%d c%d  T %2d E %2d  pairings %2d | M0opt %6.2f M1 %6.2f "
               "M1w %6.2f  min M2 %6.2f  min M2w %6.2f | checks %s\n",
               fi, cl.q, cl.lam, cl.stb, cl.slr, cl.c, net.nt, net.ne, np,
               cost_log2(&ev.m0opt), cost_log2(&ev.m1), cost_log2(&ev.m1w),
               cost_log2(&ev.m2), cost_log2(&ev.m2w), bad ? "RED" : "ok");
        piscina_vacare(pool);
    }
    printf("fixtures 6, pairings %d; minimum over pairings wrong on %d; floor / join checks red on %d\n",
           total_pairings, bad_min, bad_floor);
    t1_check(bad_min == 0, "search_eval's minimum over pairings differs from single-pairing runs");
    t1_check(bad_floor == 0, "A3 / A3b / containment / joins fail on a search fixture");
}

static long g_p1 = 0, g_p2 = 0, g_p1_bad = 0, g_p2_bad = 0;

/* one configuration at every h and the given join mode: P1 and P2 */
static void
gadget_config (
    const Net           *n,
    const Tables        *tab,
    int                  halves,
    const char          *state,
    int                  mode,
    const unsigned long *brute,
    Piscina             *pool,
    Piscina             *ring_pool)
{
    static int garg[4][NSUB];
    int r = 0, k, h, ip;

    for (k = 0; k < n->npair; k++) if (state[k] == PS_JOIN) r++;
    for (h = -1; h <= r; h++) {
        Cost c;
        unsigned long w;

        cost_config(tab, halves, state, h, mode, garg, &c);
        for (ip = 0; ip < (mode == MODE_BEST ? 2 : 1); ip++) {
            unsigned long p = ip == 0 ? PRIME_A : PRIME_B, v;

            ring_set(p, ring_pool);
            mult_count = 0;
            v = exec_config(n, halves, state, h, garg, p, pool);
            g_p1++;
            if (v != brute[ip]) g_p1_bad++;
            g_p2++;
            if (!cost_word(&c, &w) || w != mult_count) g_p2_bad++;
        }
    }
}

static void
t1_gadgets (
    Piscina *pool,
    Piscina *ring_pool,
    FILE    *dump)
{
    static const int kinds[10][2] = {
        { 1, 1 }, { 1, 2 }, { 1, 3 }, { 1, 4 }, { 2, 1 }, { 2, 2 }, { 2, 3 },
        { 3, 2 }, { 3, 3 }, { 4, 2 }
    };
    static Net net;
    static Tables tab_o, tab_d;
    int gi, seed;

    printf("\n=== Gadgets: A1 / P1 (values), P2 (counted multiplications), DP costs ===\n");
    printf("P1: sliced value == brute force mod %lu and mod %lu, every h; "
           "P2: counting ring == aggregated cost (OPTIMUS orders)\n", PRIME_A, PRIME_B);
    for (gi = 0; gi < 10; gi++)
        for (seed = 0; seed < 2; seed++) {
            int kind = kinds[gi][0], lam = kinds[gi][1];
            int tup[4], k, mode, bad;
            unsigned long brute[2];
            long p1_before = g_p1, p2_before = g_p2, b1 = g_p1_bad, b2 = g_p2_bad;
            unsigned long runs_before = runs_count;
            char state[LS];
            Sors s, vs;
            Eval ev;
            clock_t t0 = clock();

            tup[0] = FAM_GADGET;
            tup[1] = kind;
            tup[2] = lam;
            tup[3] = seed;
            s = tuple_stream(tup, 4, 1);
            vs = tuple_stream(tup, 4, 2);
            gen_gadget(&net, kind, lam, &s);
            count_diagonals(&net);
            check_net(&net);
            instance_values(&net, &vs);
            brute[0] = brute_value(&net, PRIME_A);
            brute[1] = brute_value(&net, PRIME_B);
            build_tables(&net, cost_optimus, pool, &tab_o);
            build_tables(&net, cost_dp, pool, &tab_d);
            for (mode = MODE_BEST; mode <= MODE_SLICE; mode++) {
                if (mode == MODE_SLICE && lam > 3) continue;
                /* halves: every pair rotated; then pair 0 plain */
                for (k = 0; k < lam; k++) state[k] = PS_JOIN;
                gadget_config(&net, &tab_o, 1, state, mode, brute, pool, ring_pool);
                gadget_config(&net, &tab_o, 0, state, mode, brute, pool, ring_pool);
                if (lam >= 2) {
                    state[0] = PS_REMOVED;
                    gadget_config(&net, &tab_o, 1, state, mode, brute, pool, ring_pool);
                    gadget_config(&net, &tab_o, 0, state, mode, brute, pool, ring_pool);
                    state[0] = PS_KEPT;
                    gadget_config(&net, &tab_o, 0, state, mode, brute, pool, ring_pool);
                }
            }
            /* plain slicing and the unsliced tree as configurations */
            for (k = 0; k < lam; k++) state[k] = PS_REMOVED;
            gadget_config(&net, &tab_o, 1, state, MODE_BEST, brute, pool, ring_pool);
            gadget_config(&net, &tab_o, 0, state, MODE_BEST, brute, pool, ring_pool);
            for (k = 0; k < lam; k++) state[k] = PS_KEPT;
            gadget_config(&net, &tab_o, 0, state, MODE_BEST, brute, pool, ring_pool);

            eval_tables(&tab_d, &ev);
            bad = floor_checks(&ev, lam, 1);
            printf("g%d_l%d_s%d   T %2d E %2d lam %d unpaired %d | brute %10lu %10lu | "
                   "P1 %4ld (red %ld)  P2 %4ld (red %ld)  runs %7lu | DP: M0opt %6.2f "
                   "M1 %6.2f M1w %6.2f M2 %6.2f M2w %6.2f | floor checks %s",
                   kind, lam, seed, net.nt, net.ne, lam, net.n_d1 + net.n_d2 - 2 * lam,
                   brute[0], brute[1], g_p1 - p1_before, g_p1_bad - b1,
                   g_p2 - p2_before, g_p2_bad - b2, runs_count - runs_before,
                   cost_log2(&ev.m0opt), cost_log2(&ev.m1), cost_log2(&ev.m1w),
                   cost_log2(&ev.m2), cost_log2(&ev.m2w), bad ? "RED" : "ok");
            if (show_times) printf("  [%.1f s]", seconds_since(t0));
            printf("\n");
            t1_check(bad == 0, "A3 / A3b / containment / joins fail on a gadget");
            dump_block(dump, "g", kind, lam, seed, &net, 1, brute, &tab_d, &ev);
            instance_free(&net);
            piscina_vacare(pool);
        }
    printf("P1 checks %ld, red %ld; P2 checks %ld, red %ld; slice networks executed %lu; "
           "entries prepared %lu (not multiplications)\n",
           g_p1, g_p1_bad, g_p2, g_p2_bad, runs_count, prepared_count);
    t1_check(g_p1_bad == 0, "P1 / A1: a sliced value differs from brute force");
    t1_check(g_p2_bad == 0, "P2: counted multiplications differ from the aggregated cost");
}

/* ---------- grid timing on shadow networks (C5) ---------- */

static void
t1_timing (
    Piscina *pool)
{
    static Net net;
    static const int bund[2][2] = { { 4, 4 }, { 0, 1 } };
    double total = 0.0;
    int q, lam, v, bad_any = 0;

    printf("\n=== Grid timing on shadow networks (rep = 6; seconds and checks only) ===\n");
    printf("q lam  pairings  seconds per network (2 shadow cells)  grid networks  estimate (s)\n");
    for (q = 1; q <= 3; q++)
        for (lam = 2; lam <= 6; lam++) {
            double sec[2];
            int np = 0, count = 15 * (q == 3 ? 2 : 1) * 2 * 6;

            for (v = 0; v < 2; v++) {
                Cell cl;
                int tup[8], bad = 0;
                Sors s, ps;
                Eval ev;
                clock_t t0 = clock();

                cl.q = q;
                cl.lam = lam;
                cl.stb = bund[v][0];
                cl.slr = bund[v][1];
                cl.p_half = q == 3 ? 1 - v : 0;
                cl.c = v;
                cl.rep = 6;
                cell_tuple(&cl, tup);
                s = tuple_stream(tup, 8, 1);
                ps = tuple_stream(tup, 8, 3);
                gen_search(&net, &cl, &s);
                check_net(&net);
                np = search_eval(&net, &ps, pool, &ev, &bad, NIHIL, 0);
                sec[v] = seconds_since(t0);
                if (bad) {
                    bad_any = 1;
                    printf("  RED: shadow q%d lam%d tb%d lr%d p%d c%d: check mask %d\n",
                           q, lam, cl.stb, cl.slr, cl.p_half, cl.c, bad);
                }
                piscina_vacare(pool);
            }
            total += 0.5 * (sec[0] + sec[1]) * (double)count;
            printf("%d  %d   %6d    %8.3f %8.3f                      %6d      %10.1f\n",
                   q, lam, np, sec[0], sec[1], count,
                   0.5 * (sec[0] + sec[1]) * (double)count);
        }
    printf("estimated registered grid (3,600 networks): %.0f s = %.2f h (budget 4 h); "
           "A3 / A3b / containment / joins on the 30 shadow networks: %s\n",
           total, total / 3600.0, bad_any ? "RED" : "ok");
    t1_check(!bad_any, "A3 / A3b / containment / joins fail on a shadow network");
}

static void
run_t1 (
    Piscina *pool)
{
    Piscina *ring_pool = piscina_generare_dynamicum("d137-anuli", (memoriae_index)1 << 16);
    const char *path = getenv("D137_ORACULUM");
    const char *sub = getenv("D137_T1");
    FILE *dump = NIHIL;

    if (path != NIHIL) {
        dump = fopen(path, "w");
        if (dump == NIHIL) fatal("cannot open the oracle dump");
    }
    init_counts();
    if (sub == NIHIL || strcmp(sub, "a2") == 0) t1_survivors(dump);
    if (sub == NIHIL || strcmp(sub, "dp") == 0) t1_dp(pool);
    if (sub == NIHIL || strcmp(sub, "gadgets") == 0) t1_gadgets(pool, ring_pool, dump);
    if (sub == NIHIL || strcmp(sub, "fixtures") == 0) t1_search_fixtures(pool, dump);
    if (sub == NIHIL || strcmp(sub, "timing") == 0) t1_timing(pool);
    if (dump != NIHIL) fclose(dump);
    printf("\nT1: %s (%d red)\n", t1_fail == 0 ? "ALL GREEN" : "RED", t1_fail);
    piscina_destruere(ring_pool);
    if (t1_fail != 0) exit(1);
}

/* ====================================================================
 * T2: the positive-control search (plan.md "T2 conventions", C7-C11)
 * ==================================================================== */

#define GRID 3600
#define NBIN 6

typedef struct {
    int have, np, bad;
    unsigned long m0opt, m1, m1w, m2, m2w, m2wnk;
    int p2, rm2, h2;            /* where min M2 sits */
    int pw, codew, hw;          /* where min M2w sits */
} Rec;

typedef struct {
    int nets, wins, wins_halves, p6, bad, lit, litw;
    long pairings;
    double max_margin, sum_margin, max_lit, max_litw, sum_m1, sum_m1w;
    int hist[NBIN];
} Tally;

static Rec t2_rec[GRID];

static unsigned long
t2_word (
    const Cost *c)
{
    unsigned long w;

    if (!cost_word(c, &w)) fatal("T2: a cost above one word");
    return w;
}

static double
lg (
    unsigned long v)
{
    return log2((double)v);
}

/* the registered network idx and its pairing stream */
static void
t2_network (
    int   idx,
    Cell *cl,
    Net  *net,
    Sors *ps)
{
    int tup[8];
    Sors s;

    if (!cell_at(idx, cl)) fatal("T2: no such network");
    cell_tuple(cl, tup);
    s = structure_stream(tup, 8);
    *ps = tuple_stream(tup, 8, 3);
    gen_search(net, cl, &s);
    count_diagonals(net);
    check_net(net);
}

static void
t2_compute (
    int      idx,
    Piscina *pool,
    Rec     *r)
{
    static Net net;
    Cell cl;
    Sors ps;
    Eval ev;
    int bad = 0;

    t2_network(idx, &cl, &net, &ps);
    r->np = search_eval(&net, &ps, pool, &ev, &bad, NIHIL, 0);
    r->bad = bad;
    r->m0opt = t2_word(&ev.m0opt);
    r->m1 = t2_word(&ev.m1);
    r->m1w = t2_word(&ev.m1w);
    r->m2 = t2_word(&ev.m2);
    r->m2w = t2_word(&ev.m2w);
    r->m2wnk = t2_word(&ev.m2w_nokept);
    r->p2 = ev.a2_pair;
    r->rm2 = ev.a2_rm;
    r->h2 = ev.a2_h;
    r->pw = ev.aw_pair;
    r->codew = ev.aw_code;
    r->hw = ev.aw_h;
    r->have = 1;
    piscina_vacare(pool);
}

static void
t2_write (
    FILE      *f,
    int        idx,
    const Rec *r)
{
    fprintf(f, "R %d %d %d %lu %lu %lu %lu %lu %lu %d %d %d %d %d %d\n",
            idx, r->np, r->bad, r->m0opt, r->m1, r->m1w, r->m2, r->m2w, r->m2wnk,
            r->p2, r->rm2, r->h2, r->pw, r->codew, r->hw);
    fflush(f);
}

static void
t2_read (
    const char *path)
{
    FILE *f = fopen(path, "r");
    Rec r;
    int idx, got;

    if (f == NIHIL) fatal("T2: cannot open the records");
    for (;;) {
        got = fscanf(f, " R %d %d %d %lu %lu %lu %lu %lu %lu %d %d %d %d %d %d",
                     &idx, &r.np, &r.bad, &r.m0opt, &r.m1, &r.m1w, &r.m2, &r.m2w, &r.m2wnk,
                     &r.p2, &r.rm2, &r.h2, &r.pw, &r.codew, &r.hw);
        if (got == EOF) break;
        if (got != 15) fatal("T2: malformed record");
        if (idx < 0 || idx >= GRID) fatal("T2: record index out of the grid");
        if (t2_rec[idx].have) fatal("T2: a network has two records");
        r.have = 1;
        t2_rec[idx] = r;
    }
    fclose(f);
}

static unsigned long
t2_min (
    const Rec *r)
{
    return r->m2 < r->m2w ? r->m2 : r->m2w;
}

static double
t2_margin (
    const Rec *r)
{
    unsigned long mn = t2_min(r);

    return mn == r->m0opt ? 0.0 : lg(r->m0opt) - lg(mn);
}

static int
t2_bin (
    const Rec *r)
{
    double m = t2_margin(r);

    if (t2_min(r) >= r->m0opt) return 0;
    if (m <= 0.1) return 1;
    if (m <= 0.25) return 2;
    if (m <= 0.5) return 3;
    if (m < 1.0) return 4;
    return 5;
}

/* P6 / POSITIVE on the exact integers */
static int
t2_positive (
    const Rec *r)
{
    unsigned long base = r->m0opt;

    if (r->m1 < base) base = r->m1;
    if (r->m1w < base) base = r->m1w;
    return 2UL * t2_min(r) <= base;
}

static void
tally_add (
    Tally     *t,
    const Rec *r)
{
    double m = t2_margin(r);

    t->nets++;
    t->pairings += r->np;
    if (r->bad) t->bad++;
    if (t2_min(r) < r->m0opt) t->wins++;
    if (r->m2 < r->m0opt) t->wins_halves++;
    if (t2_positive(r)) t->p6++;
    t->hist[t2_bin(r)]++;
    t->sum_margin += m;
    if (m > t->max_margin) t->max_margin = m;
    if (r->m2 < r->m1) {
        double g = lg(r->m1) - lg(r->m2);
        t->lit++;
        if (g > t->max_lit) t->max_lit = g;
    }
    if (r->m2wnk < r->m1w) {
        double g = lg(r->m1w) - lg(r->m2wnk);
        t->litw++;
        if (g > t->max_litw) t->max_litw = g;
    }
    t->sum_m1 += lg(r->m1) - lg(r->m0opt);
    t->sum_m1w += lg(r->m1w) - lg(r->m0opt);
}

static void
tally_head (
    const char *label)
{
    printf("%-12s  nets  wins  M2<M0opt | margin: =0  <=.1 <=.25  <=.5   <1  >=1 |   max   mean "
           "| P6 hits | checks red\n", label);
}

static void
tally_line (
    const Tally *t)
{
    printf(" %5d %5d  %8d |         %4d %5d %5d %5d %4d %4d | %5.3f %6.4f | %7d | %10d\n",
           t->nets, t->wins, t->wins_halves, t->hist[0], t->hist[1], t->hist[2],
           t->hist[3], t->hist[4], t->hist[5], t->max_margin,
           t->nets ? t->sum_margin / t->nets : 0.0, t->p6, t->bad);
}

/* assignment code -> K / P / R per pair */
static void
t2_assign (
    int   code,
    int   lam,
    char *out)
{
    int k;

    for (k = 0; k < lam; k++) {
        int dg = code % 3;
        out[k] = dg == PS_KEPT ? 'K' : dg == PS_JOIN ? 'R' : 'P';
        code /= 3;
    }
    out[lam] = '\0';
}

/*
 * One oracle block: network idx at registered pairing pi, costs
 * recomputed here. When pi is where a record's minimum sits, the
 * recomputed value must be the recorded one.
 */
static void
t2_dump (
    FILE       *dump,
    const char *stem,
    int         idx,
    int         pi,
    Piscina    *pool)
{
    static Net net;
    static Tables tab;
    static int perms[24][LS];
    const Rec *r = &t2_rec[idx];
    Cell cl;
    Sors ps;
    Eval ev;
    int np, k, d2;

    t2_network(idx, &cl, &net, &ps);
    np = registered_pairings(cl.lam, &ps, perms);
    if (pi < 0 || pi >= np || np != r->np) fatal("T2 dump: pairing");
    d2 = net.pair_d2[0];
    for (k = 0; k < cl.lam; k++) net.pair_d2[k] = d2 + perms[pi][k];
    check_pairs(&net);
    build_tables(&net, cost_dp, pool, &tab);
    eval_tables(&tab, &ev);
    if (t2_word(&ev.m0opt) != r->m0opt || t2_word(&ev.m1) != r->m1
        || t2_word(&ev.m1w) != r->m1w)
        fatal("T2 dump: M0opt, M1 or M1w differs from the record");
    if (pi == r->pw && t2_word(&ev.m2w) != r->m2w) fatal("T2 dump: M2w differs from the record");
    if (pi == r->p2 && t2_word(&ev.m2) != r->m2) fatal("T2 dump: M2 differs from the record");
    if (t2_word(&ev.m2w) < r->m2w || t2_word(&ev.m2) < r->m2)
        fatal("T2 dump: a pairing below the recorded minimum");
    dump_block(dump, stem, idx, cl.lam, pi, &net, 0, NIHIL, &tab, &ev);
    piscina_vacare(pool);
}

static void
t2_report (
    Piscina *pool,
    FILE    *dump)
{
    static const int bundle[4] = { 0, 1, 2, 4 };
    static Tally by_ql[NUM_Q][NUM_LAM], by_b[5][5], by_c[2], by_p[2], by_qc[NUM_Q][2], all;
    static int by_rp[LS + 1][LS + 1];   /* M2w winners: rotated, plain */
    static int by_h[LS + 2];
    static Net net;
    static int perms[24][LS];
    char as[LS + 1];
    int idx, q, lam, a, b, i, k, wins = 0, positives = 0, red = 0, dumped_w = 0, dumped_s = 0;
    int via_w = 0, via_h = 0, both = 0;
    Cell cl;
    Sors ps;

    memset(by_ql, 0, sizeof(by_ql));
    memset(by_b, 0, sizeof(by_b));
    memset(by_c, 0, sizeof(by_c));
    memset(by_p, 0, sizeof(by_p));
    memset(by_qc, 0, sizeof(by_qc));
    memset(&all, 0, sizeof(all));
    memset(by_rp, 0, sizeof(by_rp));
    memset(by_h, 0, sizeof(by_h));
    for (idx = 0; idx < GRID; idx++) {
        const Rec *r = &t2_rec[idx];

        if (!r->have) fatal("T2: a network has no record");
        if (!cell_at(idx, &cl)) fatal("T2: grid");
        tally_add(&all, r);
        tally_add(&by_ql[cl.q - 1][cl.lam - 2], r);
        tally_add(&by_b[cl.stb][cl.slr], r);
        tally_add(&by_c[cl.c], r);
        tally_add(&by_qc[cl.q - 1][cl.c], r);
        if (cl.q == 3) tally_add(&by_p[cl.p_half], r);
    }

    printf("\n=== P3: A3, A3b, containment, joins on every network (DP trees) ===\n");
    for (idx = 0; idx < GRID; idx++)
        if (t2_rec[idx].bad) {
            red++;
            printf("  RED: network %d check mask %d\n", idx, t2_rec[idx].bad);
        }
    printf("networks %d, pairings evaluated %ld, check failures %d: P3 %s\n",
           all.nets, all.pairings, red, red == 0 ? "holds" : "FAILS");

    printf("\n=== P7: margin = log2 M0opt - log2 min(M2, M2w), by q and lambda ===\n");
    printf("(wins = min(M2, M2w) < M0opt exactly; M2<M0opt = the halves form alone wins; "
           "cap = Delta_s(lambda))\n");
    tally_head("q lam   cap");
    for (q = 0; q < NUM_Q; q++)
        for (lam = 0; lam < NUM_LAM; lam++) {
            printf("%d  %d  %5.2f ", q + 1, lam + 2, delta_s(lam + 2));
            tally_line(&by_ql[q][lam]);
        }
    printf("%-12s", "all");
    tally_line(&all);

    printf("\n=== by side bundle (s_tb, s_lr) ===\n");
    tally_head("tb lr");
    for (a = 0; a < 4; a++)
        for (b = 0; b < 4; b++) {
            if (a == 0 && b == 0) continue;
            printf("%d  %d        ", bundle[a], bundle[b]);
            tally_line(&by_b[bundle[a]][bundle[b]]);
        }
    printf("\n=== by endpoints (c = 0 uniform, 1 correlated), per q ===\n");
    tally_head("q c");
    for (q = 0; q < NUM_Q; q++)
        for (k = 0; k < 2; k++) {
            printf("%d %d         ", q + 1, k);
            tally_line(&by_qc[q][k]);
        }
    for (k = 0; k < 2; k++) {
        printf("all c%d      ", k);
        tally_line(&by_c[k]);
    }
    printf("\n=== by third intra-quadrant edge (q = 3; p = 0 or 0.5) ===\n");
    tally_head("p");
    for (k = 0; k < 2; k++) {
        printf("p %s        ", k ? ".5" : "0 ");
        tally_line(&by_p[k]);
    }

    printf("\n=== Literal clause (against plain slicing of the same cut) and plain slicing "
           "against the tree ===\n");
    printf("q lam  nets | M2 < M1  max gap | M2w(no kept) < M1w  max gap | mean M1 - M0opt  "
           "mean M1w - M0opt\n");
    for (q = 0; q < NUM_Q; q++)
        for (lam = 0; lam < NUM_LAM; lam++) {
            const Tally *t = &by_ql[q][lam];
            printf("%d  %d  %5d | %7d  %7.3f | %18d  %7.3f | %15.2f  %16.2f\n",
                   q + 1, lam + 2, t->nets, t->lit, t->max_lit, t->litw, t->max_litw,
                   t->sum_m1 / t->nets, t->sum_m1w / t->nets);
        }
    printf("all    %5d | %7d  %7.3f | %18d  %7.3f | %15.2f  %16.2f\n",
           all.nets, all.lit, all.max_lit, all.litw, all.max_litw,
           all.sum_m1 / all.nets, all.sum_m1w / all.nets);

    printf("\n=== The six margins of every cell (bits) ===\n");
    for (idx = 0; idx < GRID; idx += 6) {
        if (!cell_at(idx, &cl)) fatal("T2: grid");
        printf("q%d lam%d tb%d lr%d p%s c%d |", cl.q, cl.lam, cl.stb, cl.slr,
               cl.p_half ? ".5" : "0", cl.c);
        for (i = 0; i < 6; i++) printf(" %5.3f", t2_margin(&t2_rec[idx + i]));
        printf("\n");
    }

    printf("\n=== Rotation strictly wins: every network with min(M2, M2w) < M0opt ===\n");
    printf("(assignment: K kept, P plain, R rotated, per pair of the listed pairing; "
           "the first minimiser found, C9)\n");
    for (idx = 0; idx < GRID; idx++) {
        const Rec *r = &t2_rec[idx];
        int np, nr = 0, npl = 0, w_wins, h_wins;

        if (t2_positive(r)) positives++;
        if (t2_min(r) >= r->m0opt) continue;
        wins++;
        w_wins = r->m2w < r->m0opt;
        h_wins = r->m2 < r->m0opt;
        if (w_wins && h_wins) both++;
        else if (w_wins) via_w++;
        else via_h++;
        t2_network(idx, &cl, &net, &ps);
        np = registered_pairings(cl.lam, &ps, perms);
        if (np != r->np) fatal("T2: pairing count differs from the record");
        printf("WIN %4d q%d lam%d tb%d lr%d p%s c%d r%d | T %2d E %2d rows %2d cols %2d | "
               "M0opt %lu (%.3f) M1 %.3f M1w %.3f M2 %.3f M2w %.3f | margin %.4f%s |",
               idx, cl.q, cl.lam, cl.stb, cl.slr, cl.p_half ? ".5" : "0", cl.c, cl.rep,
               net.nt, net.ne, cut_rows(&net), cut_cols(&net), r->m0opt, lg(r->m0opt),
               lg(r->m1), lg(r->m1w), lg(r->m2), lg(r->m2w), t2_margin(r),
               t2_positive(r) ? " POSITIVE" : "");
        if (r->m2w <= r->m2) {
            t2_assign(r->codew, cl.lam, as);
            for (k = 0; k < cl.lam; k++) {
                if (as[k] == 'R') nr++;
                if (as[k] == 'P') npl++;
            }
            by_rp[nr][npl]++;
            by_h[r->hw + 1]++;
            printf(" M2w %lu pairing %d [", r->m2w, r->pw);
            for (k = 0; k < cl.lam; k++) printf("%d", perms[r->pw][k]);
            printf("] %s h %d", as, r->hw);
            if (h_wins) printf("; M2 wins too");
        } else {
            printf(" M2 %lu pairing %d [", r->m2, r->p2);
            for (k = 0; k < cl.lam; k++) printf("%d", perms[r->p2][k]);
            printf("] rotated mask %d h %d", r->rm2, r->h2);
            if (w_wins) printf("; M2w wins too");
        }
        printf("\n");
        if (dump != NIHIL) {
            t2_dump(dump, "w", idx, r->m2w <= r->m2 ? r->pw : r->p2, pool);
            dumped_w++;
        }
    }
    printf("strict wins: %d of %d (whole form only %d, halves form only %d, both %d)\n",
           wins, GRID, via_w, via_h, both);
    printf("winners in the whole form, by rotated pairs (rows) and plain pairs (columns 0..%d):\n",
           LS);
    for (a = 0; a <= LS; a++) {
        printf("  rotated %d |", a);
        for (b = 0; b <= LS; b++) printf(" %5d", by_rp[a][b]);
        printf("\n");
    }
    printf("winners in the whole form, by h = -1..%d:", LS);
    for (a = 0; a <= LS + 1; a++) printf(" %d", by_h[a]);
    printf("\n");

    if (dump != NIHIL) {
        for (idx = 7; idx < GRID; idx += 60) {
            t2_dump(dump, "s", idx, 0, pool);
            dumped_s++;
        }
        printf("oracle dump: %d win blocks, %d sample blocks\n", dumped_w, dumped_s);
    }

    printf("\n=== T2 summary ===\n");
    printf("P3 (floor, implementation check): %s (%d red of %d)\n",
           red == 0 ? "holds" : "FAILS", red, GRID);
    printf("P6 (no network with min(M2, M2w) <= M0opt - 1 bit): %s (%d networks meet the "
           "POSITIVE test)\n", positives == 0 ? "holds" : "FAILS", positives);
    printf("P7 (reported): rotation strictly wins on %d of %d networks; largest margin %.4f "
           "bits\n", wins, GRID, all.max_margin);
    printf("literal clause: M2 < M1 on %d networks (largest gap %.3f bits); M2w (no pair "
           "kept) < M1w on %d (largest gap %.3f bits)\n",
           all.lit, all.max_lit, all.litw, all.max_litw);
}

static void
run_t2 (
    Piscina *pool)
{
    const char *acta = getenv("D137_T2_ACTA");
    const char *part = getenv("D137_T2_PARS");
    const char *path = getenv("D137_ORACULUM");
    FILE *dump = NIHIL;
    int idx;

    init_counts();
    memset(t2_rec, 0, sizeof(t2_rec));
    if (part != NIHIL) {
        FILE *f;
        int w = 0, nw = 0, done = 0;
        clock_t t0 = clock();

        if (sscanf(part, "%d %d", &w, &nw) != 2 || nw < 1 || w < 0 || w >= nw)
            fatal("D137_T2_PARS: expected \"w W\"");
        if (acta == NIHIL) fatal("D137_T2_PARS needs D137_T2_ACTA");
        f = fopen(acta, "w");
        if (f == NIHIL) fatal("T2: cannot open the records for writing");
        for (idx = w; idx < GRID; idx += nw) {
            t2_compute(idx, pool, &t2_rec[idx]);
            t2_write(f, idx, &t2_rec[idx]);
            if (++done % 50 == 0) {
                printf("worker %d of %d: %d networks, %.0f s\n", w, nw, done, seconds_since(t0));
                fflush(stdout);
            }
        }
        fclose(f);
        printf("worker %d of %d: done, %d networks, %.0f s\n", w, nw, done, seconds_since(t0));
        return;
    }
    if (acta != NIHIL) {
        t2_read(acta);
    } else {
        for (idx = 0; idx < GRID; idx++) t2_compute(idx, pool, &t2_rec[idx]);
    }
    if (path != NIHIL) {
        dump = fopen(path, "w");
        if (dump == NIHIL) fatal("cannot open the oracle dump");
    }
    t2_report(pool, dump);
    if (dump != NIHIL) fclose(dump);
}

/* ====================================================================
 * T3: family measurements (plan.md "T3 conventions", C12-C21)
 * ==================================================================== */

#define FL 14                   /* largest lambda with exact M2 / greedy M2w */
#define FSUB (1 << FL)
#define WCAP (1L << 18)         /* whole-network memo entries */
#define EXEC_CAP_LOG 34.0       /* configurations above 2^34 are not executed */

typedef struct {
    int lat;                    /* log2 elements of the largest intermediate */
    double oct;                 /* log2 bytes of the work table */
} Mem;

static Mem
mem_last (void)
{
    Mem m;

    m.lat = (int)last_sum.latitudo;
    if (last_sum.octeti_officinae == CONTRACTIO_SATURATUM) m.oct = 64.0;
    else if (last_sum.octeti_officinae == 0) m.oct = 0.0;
    else m.oct = log2((double)last_sum.octeti_officinae);
    return m;
}

static void
mem_up (
    Mem *a,
    Mem  b)
{
    if (b.lat > a->lat) a->lat = b.lat;
    if (b.oct > a->oct) a->oct = b.oct;
}

static Mem
mem_none (void)
{
    Mem m;

    m.lat = -1;
    m.oct = -1.0;
    return m;
}

static int fsel[4][MAXT];       /* top, bottom, left, right */
static unsigned long shape_big[2][FL + 1][FL + 2][FL + 1];
static Cost fam_half[4][FSUB], fam_val[4][FSUB];
static Mem fam_half_mem[4][FSUB];
static int fam_arg[4][FSUB];
static Cost wc[2][FSUB], wval[2][FSUB];
static Mem wm[2][FSUB];
static int warg[2][FSUB];

typedef struct {
    long key;
    Cost c;
    Mem m;
} WEnt;

static WEnt *wtab = NIHIL;
static long wcount = 0;

static void
wtab_clear (void)
{
    long i;

    if (wtab == NIHIL) {
        wtab = (WEnt *)malloc(sizeof(WEnt) * (size_t)WCAP);
        if (wtab == NIHIL) fatal("T3: memo memory");
    }
    for (i = 0; i < WCAP; i++) wtab[i].key = -1;
    wcount = 0;
}

static void
fam_sel (
    const Net *n)
{
    int i;

    for (i = 0; i < n->nt; i++) {
        fsel[0][i] = quad_top(n->quad[i]);
        fsel[1][i] = !fsel[0][i];
        fsel[2][i] = quad_left(n->quad[i]);
        fsel[3][i] = !fsel[2][i];
    }
}

static void
fam_cuts (
    const Net *n,
    int       *o_rows,
    int       *o_cols)
{
    static int pair_of[MAXE];
    int e, k;

    *o_rows = *o_cols = 0;
    for (e = 0; e < n->ne; e++) pair_of[e] = -1;
    for (k = 0; k < n->npair; k++)
        pair_of[n->pair_d1[k]] = pair_of[n->pair_d2[k]] = k;
    for (e = 0; e < n->ne; e++) {
        int qa = n->quad[n->ea[e]], qb = n->quad[n->eb[e]];
        if (pair_of[e] >= 0) continue;
        if (quad_top(qa) != quad_top(qb)) (*o_rows)++;
        if (quad_left(qa) != quad_left(qb)) (*o_cols)++;
    }
}

/* one half (side 0..3) of the slice network with pair states ps */
static void
fam_side (
    const Net  *n,
    int         side,
    const char *ps,
    Piscina    *pool,
    Cost       *out,
    Mem        *mem)
{
    static Net tmp;

    slice_net(n, side < 2 ? TYPE_ROWS : TYPE_COLS, ps, side < 2 ? 1 : 2, &tmp);
    cost_optimus(&tmp, fsel[side], pool, out);
    *mem = mem_last();
}

static void
fam_whole (
    const Net  *n,
    int         type,
    const char *ps,
    Piscina    *pool,
    Cost       *out,
    Mem        *mem)
{
    static Net tmp;

    slice_net(n, type, ps, 0, &tmp);
    cost_optimus(&tmp, NIHIL, pool, out);
    *mem = mem_last();
}

/* fam_whole through the memo (lambda <= FL) */
static void
whole_get (
    const Net  *n,
    int         type,
    const char *ps,
    Piscina    *pool,
    Cost       *out,
    Mem        *mem)
{
    long key = 0, i;
    int k, has_join = 0;

    for (k = n->npair - 1; k >= 0; k--) {
        key = key * 3 + (long)ps[k];
        if (ps[k] == PS_JOIN) has_join = 1;
    }
    if (!has_join) type = 0;
    key = key * 2 + (long)type;
    if (wcount > 3 * WCAP / 4) wtab_clear();
    i = (long)(((unsigned long)key * 11400714819323198485UL) >> 46);
    while (wtab[i].key != -1) {
        if (wtab[i].key == key) {
            *out = wtab[i].c;
            *mem = wtab[i].m;
            return;
        }
        i = (i + 1) & (WCAP - 1);
    }
    fam_whole(n, type, ps, pool, out, mem);
    wtab[i].key = key;
    wtab[i].c = *out;
    wtab[i].m = *mem;
    wcount++;
}

/* sum over d with mu != 0 of C(lam, d) 3^d x: N_type(h) times x */
static void
surv_times (
    int         type,
    int         lam,
    int         h,
    const Cost *x,
    Cost       *out)
{
    unsigned long p3 = 1;
    int d;

    cost_zero(out);
    for (d = 0; d <= lam; d++) {
        if (mu_of(type, lam, h, d) != 0) {
            Cost v = *x;
            cost_mul_ul(&v, binom[lam][d]);
            cost_mul_ul(&v, p3);
            cost_add(out, &v);
        }
        p3 *= 3UL;
    }
}

/* alpha*(lambda): the largest join price at which rotation still beats 4^lambda */
static double
alpha_star (
    int lam)
{
    double lo = 1.0, hi = 2.0, full = pow(4.0, (double)lam);
    int it, h, d, type;

    for (it = 0; it < 40; it++) {
        double mid = 0.5 * (lo + hi), best = 0.0;
        for (h = -1; h <= lam; h++) {
            double v = 0.0;
            for (type = 0; type < 2; type++)
                for (d = 0; d <= lam; d++)
                    if (mu_of(type, lam, h, d) != 0)
                        v += (double)binom[lam][d] * pow(mid, (double)(lam - d))
                             * pow(mid + 2.0, (double)d);
            if (h == -1 || v < best) best = v;
        }
        if (best < full) lo = mid;
        else hi = mid;
    }
    return lo;
}

/* ---------- M2 (halves), exact over every subset (C14) ---------- */

static void
fam_halves (
    const Net *n,
    Piscina   *pool)
{
    char ps[MAXP];
    int lam = n->npair, jm, k, side;

    for (jm = 0; jm < (1 << lam); jm++) {
        for (k = 0; k < lam; k++) ps[k] = (char)(((jm >> k) & 1) ? PS_JOIN : PS_REMOVED);
        for (side = 0; side < 4; side++)
            fam_side(n, side, ps, pool, &fam_half[side][jm], &fam_half_mem[side][jm]);
    }
}

static void
fam_m2_prepare (
    int rm)
{
    int side;

    for (side = 0; side < 4; side++)
        join_choice(fam_half[side], rm, 1, MODE_BEST, fam_val[side], fam_arg[side]);
}

static void
fam_m2_sum (
    int   lam,
    int   o_rows,
    int   o_cols,
    int   rm,
    int   h,
    Cost *out)
{
    int r = popcount_int(rm), type;

    cost_zero(out);
    for (type = 0; type < 2; type++) {
        Cost s;
        int fm = rm;

        cost_zero(&s);
        for (;;) {
            unsigned long cnt = shape_big[type][r][h + 1][popcount_int(fm)];
            if (cnt != 0) {
                Cost v = fam_val[2 * type][fm];
                cost_add(&v, &fam_val[2 * type + 1][fm]);
                cost_add_pow2(&v, 0);
                cost_mul_ul(&v, cnt);
                cost_add(&s, &v);
            }
            if (fm == 0) break;
            fm = (fm - 1) & rm;
        }
        cost_shl(&s, (type == TYPE_ROWS ? o_rows : o_cols) + 2 * (lam - r));
        cost_add(out, &s);
    }
}

typedef struct {
    Cost m1, m2, m2all;
    int rm, h, hall, sliced;
    Mem mem;
} HalvesRes;

static void
fam_m2_search (
    int        lam,
    int        o_rows,
    int        o_cols,
    HalvesRes *res)
{
    int full = (1 << lam) - 1, rm, h, type, side, have = 0, have1 = 0, havea = 0;
    Cost c;

    for (rm = 0; rm <= full; rm++) {
        fam_m2_prepare(rm);
        for (h = -1; h <= popcount_int(rm); h++) {
            fam_m2_sum(lam, o_rows, o_cols, rm, h, &c);
            if (rm == 0 && (!have1 || cost_cmp(&c, &res->m1) < 0)) {
                res->m1 = c;
                have1 = 1;
            }
            if (rm == full && (!havea || cost_cmp(&c, &res->m2all) < 0)) {
                res->m2all = c;
                res->hall = h;
                havea = 1;
            }
            if (!have || cost_cmp(&c, &res->m2) < 0) {
                res->m2 = c;
                res->rm = rm;
                res->h = h;
                have = 1;
            }
        }
    }
    /* memory and sliced joins at the minimiser */
    fam_m2_prepare(res->rm);
    res->mem.lat = 0;
    res->mem.oct = 0.0;
    res->sliced = 0;
    for (type = 0; type < 2; type++) {
        int fm = res->rm, r = popcount_int(res->rm);
        for (;;) {
            if (shape_big[type][r][res->h + 1][popcount_int(fm)] != 0)
                for (side = 2 * type; side < 2 * type + 2; side++) {
                    mem_up(&res->mem, fam_half_mem[side][res->rm ^ fam_arg[side][fm]]);
                    if (fam_arg[side][fm] != fm) res->sliced++;
                }
            if (fm == 0) break;
            fm = (fm - 1) & res->rm;
        }
    }
}

/* ---------- M2w: one assignment, and the greedy rule (C15) ---------- */

static void
fam_m2w_eval (
    const Net  *n,
    const char *st,
    Piscina    *pool,
    Cost       *out,
    int        *best_h,
    Mem        *mem,
    int        *sliced)
{
    char ps[MAXP];
    int lam = n->npair, rm = 0, np = 0, r, k, type, h, have = 0;

    for (k = 0; k < lam; k++) {
        if (st[k] == PS_JOIN) rm |= 1 << k;
        else if (st[k] == PS_REMOVED) np++;
    }
    r = popcount_int(rm);
    for (type = 0; type < 2; type++) {
        int jm = rm;
        for (;;) {
            for (k = 0; k < lam; k++)
                ps[k] = (char)(st[k] == PS_KEPT ? PS_KEPT
                               : ((jm >> k) & 1) ? PS_JOIN : PS_REMOVED);
            whole_get(n, type, ps, pool, &wc[type][jm], &wm[type][jm]);
            if (jm == 0) break;
            jm = (jm - 1) & rm;
        }
        join_choice(wc[type], rm, 2, MODE_BEST, wval[type], warg[type]);
    }
    for (h = -1; h <= r; h++) {
        Cost s;

        cost_zero(&s);
        for (type = 0; type < 2; type++) {
            int fm = rm;
            for (;;) {
                unsigned long cnt = shape_big[type][r][h + 1][popcount_int(fm)];
                if (cnt != 0) {
                    Cost v = wval[type][fm];
                    cost_mul_ul(&v, cnt);
                    cost_add(&s, &v);
                }
                if (fm == 0) break;
                fm = (fm - 1) & rm;
            }
        }
        cost_shl(&s, 2 * np);
        if (!have || cost_cmp(&s, out) < 0) {
            *out = s;
            *best_h = h;
            have = 1;
        }
    }
    if (mem != NIHIL) {
        mem->lat = 0;
        mem->oct = 0.0;
        *sliced = 0;
        for (type = 0; type < 2; type++) {
            int fm = rm;
            for (;;) {
                if (shape_big[type][r][*best_h + 1][popcount_int(fm)] != 0) {
                    mem_up(mem, wm[type][rm ^ warg[type][fm]]);
                    if (warg[type][fm] != fm) (*sliced)++;
                }
                if (fm == 0) break;
                fm = (fm - 1) & rm;
            }
        }
    }
}

typedef struct {
    Cost cost;
    char st[MAXP];
    int h, steps, sliced;
    Mem mem;
} WholeRes;

static void
fam_greedy (
    const Net *n,
    Piscina   *pool,
    WholeRes  *res)
{
    int lam = n->npair, k, mv, h;
    Cost cur;

    for (k = 0; k < lam; k++) res->st[k] = PS_KEPT;
    fam_m2w_eval(n, res->st, pool, &cur, &h, NIHIL, NIHIL);
    res->steps = 0;
    for (;;) {
        Cost best = cur, c;
        int bk = -1, bmv = 0;

        for (mv = 0; mv < 2; mv++)
            for (k = 0; k < lam; k++) {
                if (res->st[k] != PS_KEPT) continue;
                res->st[k] = (char)(mv == 0 ? PS_JOIN : PS_REMOVED);
                fam_m2w_eval(n, res->st, pool, &c, &h, NIHIL, NIHIL);
                res->st[k] = PS_KEPT;
                if (cost_cmp(&c, &best) < 0) {
                    best = c;
                    bk = k;
                    bmv = mv;
                }
            }
        if (bk < 0) break;
        res->st[bk] = (char)(bmv == 0 ? PS_JOIN : PS_REMOVED);
        cur = best;
        res->steps++;
    }
    fam_m2w_eval(n, res->st, pool, &res->cost, &res->h, &res->mem, &res->sliced);
    if (cost_cmp(&res->cost, &cur) != 0) fatal("greedy: final cost differs");
}

static void
state_string (
    const char *st,
    int         lam,
    char       *out)
{
    int k;

    for (k = 0; k < lam; k++)
        out[k] = st[k] == PS_KEPT ? 'K' : st[k] == PS_JOIN ? 'R' : 'P';
    out[lam] = '\0';
}

/* ---------- reference values (C21) ---------- */

/* enumeration of all edge assignments, up to 30 edges */
static unsigned long
brute_fast (
    const Net     *n,
    unsigned long  p)
{
    static unsigned int *lo[MAXT], *hi[MAXT], *vm[MAXT];
    int nlo = n->ne < 15 ? n->ne : 15, nhi = n->ne - nlo, t, q;
    unsigned long a, b, total = 0;

    if (n->ne > 30) fatal("brute_fast: more than 30 edges");
    for (t = 0; t < n->nt; t++) {
        unsigned long size = 1UL << gdeg[t];
        lo[t] = (unsigned int *)calloc((size_t)1 << nlo, sizeof(unsigned int));
        hi[t] = (unsigned int *)calloc((size_t)1 << nhi, sizeof(unsigned int));
        vm[t] = (unsigned int *)malloc(sizeof(unsigned int) * (size_t)size);
        if (lo[t] == NIHIL || hi[t] == NIHIL || vm[t] == NIHIL) fatal("brute_fast: memory");
        for (a = 0; a < size; a++) vm[t][a] = (unsigned int)((unsigned long)gvals[t][a] % p);
        for (q = 0; q < gdeg[t]; q++) {
            int e = gleg_e[t][q];
            unsigned int bit = 1U << (gdeg[t] - 1 - q);
            if (e < nlo) {
                for (a = 0; a < (1UL << nlo); a++) if ((a >> e) & 1UL) lo[t][a] |= bit;
            } else {
                for (a = 0; a < (1UL << nhi); a++) if ((a >> (e - nlo)) & 1UL) hi[t][a] |= bit;
            }
        }
    }
    for (b = 0; b < (1UL << nhi); b++)
        for (a = 0; a < (1UL << nlo); a++) {
            unsigned long prod = 1;
            for (t = 0; t < n->nt; t++) prod = prod * vm[t][lo[t][a] | hi[t][b]] % p;
            total += prod;
            if (total >= p) total -= p;
        }
    for (t = 0; t < n->nt; t++) {
        free(lo[t]);
        free(hi[t]);
        free(vm[t]);
    }
    return total;
}

/*
 * The demo's own sweep: tensors absorbed one at a time into one table
 * over the open edges (next tensor: the one leaving the fewest open
 * edges, ties to the lowest index), plain modular arithmetic, no
 * contractio. *ok = 0 if a step would span more than 26 edges.
 */
static unsigned long
sweep_value (
    const Net     *n,
    unsigned long  p,
    int           *ok)
{
    static char done[MAXT], is_open[MAXE];
    int open_e[MAXE];
    int no = 0, step, t, q, j;
    unsigned long *cur, *nxt, a, result;

    memset(done, 0, sizeof(done));
    memset(is_open, 0, sizeof(is_open));
    cur = (unsigned long *)malloc(sizeof(unsigned long));
    if (cur == NIHIL) fatal("sweep: memory");
    cur[0] = 1 % p;
    *ok = 1;
    for (step = 0; step < n->nt; step++) {
        int ue[64], pos_old[64], pos_t[64], pos_new[64], keep[64];
        int nu = 0, nn = 0, best_t = -1, best_open = 0, idx;

        for (t = 0; t < n->nt; t++) {
            int after = no;
            if (done[t]) continue;
            for (q = 0; q < gdeg[t]; q++) after += is_open[gleg_e[t][q]] ? -1 : 1;
            if (best_t < 0 || after < best_open) {
                best_t = t;
                best_open = after;
            }
        }
        t = best_t;
        for (j = 0; j < no; j++) {
            ue[nu] = open_e[j];
            pos_old[nu] = no - 1 - j;
            pos_t[nu] = -1;
            keep[nu] = 1;
            nu++;
        }
        for (q = 0; q < gdeg[t]; q++) {
            int e = gleg_e[t][q];
            for (j = 0; j < no; j++) if (ue[j] == e) break;
            if (j < no) {
                pos_t[j] = gdeg[t] - 1 - q;
                keep[j] = 0;
            } else {
                if (nu >= 64) fatal("sweep: union above 64");
                ue[nu] = e;
                pos_old[nu] = -1;
                pos_t[nu] = gdeg[t] - 1 - q;
                keep[nu] = 1;
                nu++;
            }
        }
        if (nu > 26) {
            *ok = 0;
            free(cur);
            return 0;
        }
        for (j = 0; j < nu; j++) if (keep[j]) nn++;
        idx = 0;
        for (j = 0; j < nu; j++) pos_new[j] = keep[j] ? nn - 1 - idx++ : -1;
        nxt = (unsigned long *)calloc((size_t)1 << nn, sizeof(unsigned long));
        if (nxt == NIHIL) fatal("sweep: memory");
        for (a = 0; a < (1UL << nu); a++) {
            unsigned long io = 0, it = 0, in = 0;
            for (j = 0; j < nu; j++) {
                if (!((a >> j) & 1UL)) continue;
                if (pos_old[j] >= 0) io |= 1UL << pos_old[j];
                if (pos_t[j] >= 0) it |= 1UL << pos_t[j];
                if (pos_new[j] >= 0) in |= 1UL << pos_new[j];
            }
            nxt[in] = (nxt[in] + cur[io] * ((unsigned long)gvals[t][it] % p)) % p;
        }
        free(cur);
        cur = nxt;
        for (j = 0; j < no; j++) is_open[open_e[j]] = 0;
        no = 0;
        for (j = 0; j < nu; j++)
            if (keep[j]) {
                open_e[no++] = ue[j];
                is_open[ue[j]] = 1;
            }
        done[t] = 1;
    }
    if (no != 0) fatal("sweep: edges left open");
    result = cur[0];
    free(cur);
    return result;
}

/* ---------- one instance ---------- */

typedef struct {
    Cost m0, star;
    double spread;
    Mem m0_mem, star_mem;
    int star_src;
} Base;

static void
t3_base (
    const Net *n,
    Piscina   *pool,
    Base      *b)
{
    Cost c, pr, pc;
    double lo, hi, l;
    int k;

    whole_cost(n, CONATUS_M0, (unsigned long)SEMEN_BASE, 1, pool, &b->m0);
    b->m0_mem = mem_last();
    lo = hi = cost_log2(&b->m0);
    for (k = 1; k < NUM_SPREAD; k++) {
        whole_cost(n, CONATUS_M0, (unsigned long)(SEMEN_BASE + k), 1, pool, &c);
        l = cost_log2(&c);
        if (l < lo) lo = l;
        if (l > hi) hi = l;
    }
    b->spread = hi - lo;
    for (k = 0; k < NUM_STAR; k++) {
        whole_cost(n, CONATUS_STAR, (unsigned long)(SEMEN_BASE + k), 0, pool, &c);
        if (k == 0 || cost_cmp(&c, &b->star) < 0) {
            b->star = c;
            b->star_mem = mem_last();
        }
    }
    b->star_src = 0;
    partition_cost(n, 0, pool, &pr);
    partition_cost(n, 1, pool, &pc);
    if (cost_cmp(&pr, &b->star) < 0) {
        b->star = pr;
        b->star_src = 1;
        b->star_mem = mem_none();
    }
    if (cost_cmp(&pc, &b->star) < 0) {
        b->star = pc;
        b->star_src = 2;
        b->star_mem = mem_none();
    }
}

typedef struct {
    Net net;
    R3Info info;
    Base base;
    int o_rows, o_cols;
    Cost side0[4], sideJ[4], whole0, wholeJ[2];
    Mem side0_mem[4], sideJ_mem[4], whole0_mem, wholeJ_mem[2];
    Cost m1, m1w, u2, uw;
    int m1_type, u2_h, uw_h;
    double alpha[6];
} Inst;

static Inst inst[3];

/* everything that needs no tau: base costs, M1, M1w, the all-join networks */
static void
t3_first (
    Inst    *in,
    Piscina *pool)
{
    const Net *n = &in->net;
    char ps[MAXP];
    int lam = n->npair, k, side, type, h;
    Cost a, b, c;

    fam_sel(n);
    fam_cuts(n, &in->o_rows, &in->o_cols);
    t3_base(n, pool, &in->base);
    for (k = 0; k < lam; k++) ps[k] = PS_REMOVED;
    for (side = 0; side < 4; side++)
        fam_side(n, side, ps, pool, &in->side0[side], &in->side0_mem[side]);
    fam_whole(n, TYPE_ROWS, ps, pool, &in->whole0, &in->whole0_mem);
    for (k = 0; k < lam; k++) ps[k] = PS_JOIN;
    for (side = 0; side < 4; side++)
        fam_side(n, side, ps, pool, &in->sideJ[side], &in->sideJ_mem[side]);
    for (type = 0; type < 2; type++)
        fam_whole(n, type, ps, pool, &in->wholeJ[type], &in->wholeJ_mem[type]);

    /* M1 (C3): the cheaper cut */
    a = in->side0[0];
    cost_add(&a, &in->side0[1]);
    cost_add_pow2(&a, 0);
    cost_shl(&a, in->o_rows + 2 * lam);
    b = in->side0[2];
    cost_add(&b, &in->side0[3]);
    cost_add_pow2(&b, 0);
    cost_shl(&b, in->o_cols + 2 * lam);
    in->m1_type = cost_cmp(&b, &a) < 0 ? TYPE_COLS : TYPE_ROWS;
    in->m1 = in->m1_type == TYPE_COLS ? b : a;
    in->m1w = in->whole0;
    cost_shl(&in->m1w, 2 * lam);

    /* all-join bounds (C16) */
    for (h = -1; h <= lam; h++) {
        Cost x, y;

        x = in->sideJ[0];
        cost_add(&x, &in->sideJ[1]);
        cost_add_pow2(&x, 0);
        surv_times(TYPE_ROWS, lam, h, &x, &a);
        cost_shl(&a, in->o_rows);
        y = in->sideJ[2];
        cost_add(&y, &in->sideJ[3]);
        cost_add_pow2(&y, 0);
        surv_times(TYPE_COLS, lam, h, &y, &b);
        cost_shl(&b, in->o_cols);
        cost_add(&a, &b);
        if (h == -1 || cost_cmp(&a, &in->u2) < 0) {
            in->u2 = a;
            in->u2_h = h;
        }
        surv_times(TYPE_ROWS, lam, h, &in->wholeJ[0], &a);
        surv_times(TYPE_COLS, lam, h, &in->wholeJ[1], &c);
        cost_add(&a, &c);
        if (h == -1 || cost_cmp(&a, &in->uw) < 0) {
            in->uw = a;
            in->uw_h = h;
        }
    }
    for (side = 0; side < 4; side++)
        in->alpha[side] = pow(2.0, (cost_log2(&in->sideJ[side]) - cost_log2(&in->side0[side]))
                                   / (double)lam);
    for (type = 0; type < 2; type++)
        in->alpha[4 + type] = pow(2.0, (cost_log2(&in->wholeJ[type]) - cost_log2(&in->whole0))
                                       / (double)lam);
}

static long t3_p1 = 0, t3_p2 = 0, t3_p1_bad = 0, t3_p2_bad = 0, t3_skipped = 0, t3_ref_bad = 0;

/* one executed configuration at h (C21): P1 and P2 mod both primes */
static void
t3_exec (
    const Net           *n,
    const Tables        *tab,
    int                  halves,
    const char          *state,
    int                  h,
    const Cost          *expect,
    const char          *what,
    const unsigned long *ref,
    Piscina             *pool,
    Piscina             *ring_pool)
{
    static int garg[4][NSUB];
    Cost c;
    unsigned long w = 0;
    int ip;

    cost_config(tab, halves, state, h, MODE_BEST, garg, &c);
    if (expect != NIHIL && cost_cmp(&c, expect) != 0) fatal("T3: executed configuration's cost differs");
    if (cost_log2(&c) > EXEC_CAP_LOG) {
        t3_skipped++;
        printf("      not executed (%s, 2^%.2f multiplications)\n", what, cost_log2(&c));
        return;
    }
    for (ip = 0; ip < 2; ip++) {
        unsigned long p = ip == 0 ? PRIME_A : PRIME_B, v;

        ring_set(p, ring_pool);
        mult_count = 0;
        v = exec_config(n, halves, state, h, garg, p, pool);
        t3_p1++;
        t3_p2++;
        if (v != ref[ip]) {
            t3_p1_bad++;
            printf("      RED P1: %s mod %lu: %lu, reference %lu\n", what, p, v, ref[ip]);
        }
        if (!cost_word(&c, &w) || w != mult_count) {
            t3_p2_bad++;
            printf("      RED P2: %s mod %lu: counted %lu, cost 2^%.4f\n",
                   what, p, mult_count, cost_log2(&c));
        }
    }
}

/* the best h of a configuration by aggregated cost */
static int
t3_best_h (
    const Tables *tab,
    int           halves,
    const char   *state,
    Cost         *out)
{
    static int garg[4][NSUB];
    int r = 0, k, h, bh = -1;
    Cost c;

    for (k = 0; k < tab->lam; k++) if (state[k] == PS_JOIN) r++;
    for (h = -1; h <= r; h++) {
        cost_config(tab, halves, state, h, MODE_BEST, garg, &c);
        if (h == -1 || cost_cmp(&c, out) < 0) {
            *out = c;
            bh = h;
        }
    }
    return bh;
}

typedef struct {
    int n, floor_dec, exact, positive, bound_pos, unresolved, a3_findings, join_dec;
    int p4_bad, greedy_above;
} FamTally;

static void
mem_print (
    const char *label,
    Mem         m)
{
    if (m.lat < 0) printf(" %s -/-", label);
    else printf(" %s %d/%.0f", label, m.lat, m.oct);
}

/* the second pass: tau known */
static void
t3_second (
    int         fam,
    const char *fname,
    int         size,
    int         seed,
    Inst       *in,
    double      tau,
    int         executed,
    FamTally   *ft,
    Piscina    *pool,
    Piscina    *ring_pool)
{
    static Tables tab;
    const Net *n = &in->net;
    int lam = n->npair, k, do_exact, floor_dec, have_ex = 0, positive = 0;
    double l0 = cost_log2(&in->base.m0), ls = cost_log2(&in->base.star);
    double l1 = cost_log2(&in->m1), l1w = cost_log2(&in->m1w), ds = delta_s(lam);
    double thr = ls + tau + 3.0, base_min, rot = 0.0, amin, astar = alpha_star(lam);
    double lu2 = cost_log2(&in->u2), luw = cost_log2(&in->uw);
    HalvesRes hr;
    WholeRes wr;
    Eval ev;
    Mem m1_mem;
    char as[MAXP + 1];
    clock_t t0 = clock();

    fam_sel(n);
    floor_dec = (l1w - ds > thr) && (l1 - ds > thr);
    do_exact = lam <= LS || (lam <= FL && (fam == FAM_A || !floor_dec));
    base_min = ls < l1 ? ls : l1;
    if (l1w < base_min) base_min = l1w;
    amin = in->alpha[0];
    for (k = 1; k < 6; k++) if (in->alpha[k] < amin) amin = in->alpha[k];
    m1_mem = in->side0_mem[2 * in->m1_type];
    mem_up(&m1_mem, in->side0_mem[2 * in->m1_type + 1]);

    printf("%-3s %4d s%d  T %3d E %3d lam %2d rows %3d cols %3d | M0 %7.2f M0* %7.2f tau %5.2f "
           "| M1 %7.2f (%s) M1w %7.2f | Delta_s %5.2f | floor: M1-Ds %7.2f M1w-Ds %7.2f against "
           "M0*+tau+3 %7.2f: %s\n",
           fname, size, seed, n->nt, n->ne, lam, cut_rows(n), cut_cols(n), l0, ls, tau,
           l1, in->m1_type == TYPE_ROWS ? "rows" : "cols", l1w, ds, l1 - ds, l1w - ds, thr,
           floor_dec ? "FLOOR-DECIDED" : "not decided");
    printf("      join price alpha: top %.3f bottom %.3f left %.3f right %.3f whole-rows %.3f "
           "whole-cols %.3f | alpha* %.3f: %s | all-join bounds U2 %7.2f (h %d) Uw %7.2f (h %d)\n",
           in->alpha[0], in->alpha[1], in->alpha[2], in->alpha[3], in->alpha[4], in->alpha[5],
           astar, amin >= astar ? "join-decided" : "not join-decided", lu2, in->u2_h, luw,
           in->uw_h);
    if (amin >= astar) ft->join_dec++;

    if (do_exact) {
        Cost mw;
        int a3 = 0;
        double lm2, lmw;

        fam_halves(n, pool);
        fam_m2_search(lam, in->o_rows, in->o_cols, &hr);
        if (cost_cmp(&hr.m1, &in->m1) != 0) fatal("T3: M1 from the tables differs");
        wtab_clear();
        fam_greedy(n, pool, &wr);
        mw = wr.cost;
        if (lam <= LS) {
            build_tables(n, cost_optimus, pool, &tab);
            eval_tables(&tab, &ev);
            have_ex = 1;
            if (cost_cmp(&ev.m2, &hr.m2) != 0 || cost_cmp(&ev.m1, &in->m1) != 0
                || cost_cmp(&ev.m1w, &in->m1w) != 0 || cost_cmp(&ev.m0opt, &in->base.m0) != 0)
                fatal("T3: the two cost paths disagree at lambda <= 6");
            if (cost_cmp(&wr.cost, &ev.m2w) < 0) fatal("T3: greedy below the exhaustive minimum");
            if (cost_cmp(&ev.m2w, &wr.cost) < 0) {
                mw = ev.m2w;
                ft->greedy_above++;
            }
            a3 = floor_checks(&ev, lam, 0);
        } else {
            /* A3 under OPTIMUS from what exists: M2 against M1, greedy M2w against M0 */
            if (cost_log2(&hr.m2) < l1 - ds - 1e-9) a3 |= 1;
            if (cost_log2(&wr.cost) < l0 - ds - 1e-9) a3 |= 4;
        }
        if (a3 & 7) ft->a3_findings++;
        lm2 = cost_log2(&hr.m2);
        lmw = cost_log2(&mw);
        rot = lm2 < lmw ? lm2 : lmw;
        positive = rot <= base_min - tau;
        state_string(wr.st, lam, as);
        printf("      M2 %7.2f (rotated %d of %d, mask %d, h %d, joins sliced in %d shapes; "
               "M1 - M2 %.3f) | every pair rotated: M2 %7.2f (h %d) | M2w greedy %7.2f (%s, "
               "h %d, %d steps, joins sliced in %d shapes)",
               lm2, popcount_int(hr.rm), lam, hr.rm, hr.h, hr.sliced, l1 - lm2,
               cost_log2(&hr.m2all), hr.hall, cost_log2(&wr.cost), as, wr.h, wr.steps,
               wr.sliced);
        if (have_ex) {
            char es[LS + 1];
            int cc = ev.aw_code;
            for (k = 0; k < lam; k++) {
                es[k] = (cc % 3) == PS_KEPT ? 'K' : (cc % 3) == PS_JOIN ? 'R' : 'P';
                cc /= 3;
            }
            es[lam] = '\0';
            printf(" | M2w exhaustive %7.2f (%s, h %d)", cost_log2(&ev.m2w), es, ev.aw_h);
        }
        printf(" | A3 under OPTIMUS: %s\n", (a3 & 7) ? "violated (heuristic-order finding)" : "ok");
        if (fam == FAM_A) {
            int ok = cost_cmp(&hr.m2all, &in->m1) > 0 && fabs(l1 - l0) < 0.1;
            printf("      P4: M2 (every pair rotated) - M1 = %.3f bits, |M1 - M0| = %.3f: %s\n",
                   cost_log2(&hr.m2all) - l1, fabs(l1 - l0), ok ? "holds" : "FAILS");
            if (!ok) ft->p4_bad++;
        }
        ft->exact++;
    }
    printf("      memory apex/slab (log2 elements / log2 bytes, per slice):");
    mem_print("M0", in->base.m0_mem);
    mem_print("M0*", in->base.star_mem);
    mem_print("M1", m1_mem);
    mem_print("M1w", in->whole0_mem);
    if (do_exact) {
        mem_print("M2", hr.mem);
        mem_print("M2w", wr.mem);
    }
    {
        Mem hj = in->sideJ_mem[0], wj = in->wholeJ_mem[0];
        mem_up(&hj, in->sideJ_mem[1]);
        mem_up(&hj, in->sideJ_mem[2]);
        mem_up(&hj, in->sideJ_mem[3]);
        mem_up(&wj, in->wholeJ_mem[1]);
        mem_print("all-join halves", hj);
        mem_print("all-join whole", wj);
    }
    printf("\n");

    ft->n++;
    if (floor_dec) ft->floor_dec++;
    if (do_exact) {
        printf("      class: %s; min(M0*, M1, M1w) - min(M2, M2w) = %.3f bits (tau %.2f)%s\n",
               positive ? "POSITIVE test met (instance)"
               : floor_dec ? "NEGATIVE (floor-decided; exact M2 / M2w agree)"
               : "NEGATIVE (exact M2 / M2w)",
               base_min - rot, tau, floor_dec && positive ? " - floor-decided yet positive" : "");
        if (positive) ft->positive++;
    } else {
        double bnd = lu2 < luw ? lu2 : luw;
        int bpos = bnd <= base_min - tau;
        printf("      class: %s; min(M0*, M1, M1w) - min(U2, Uw) = %.3f bits (tau %.2f)\n",
               floor_dec ? "NEGATIVE (floor-decided)"
               : bpos ? "POSITIVE by the all-join bound" : "UNRESOLVED",
               base_min - bnd, tau);
        if (!floor_dec && bpos) ft->bound_pos++;
        if (!floor_dec && !bpos) ft->unresolved++;
    }

    if (executed) {
        int tup[3], how = 0, ok = 0, r;
        unsigned long ref[2], sw[2];
        long p1b = t3_p1, p2b = t3_p2, b1 = t3_p1_bad, b2 = t3_p2_bad, skb = t3_skipped;
        char st[LS];
        Sors vs;
        Cost c;
        int h;

        if (!have_ex) fatal("T3: executed instance without tables");
        tup[0] = fam;
        tup[1] = size;
        tup[2] = seed;
        vs = tuple_stream(tup, 3, 2);
        instance_values(n, &vs);
        if (n->ne <= 30) {
            ref[0] = brute_fast(n, PRIME_A);
            ref[1] = brute_fast(n, PRIME_B);
            how = 1;
            if (n->ne <= 22 && (brute_value(n, PRIME_A) != ref[0] || brute_value(n, PRIME_B) != ref[1]))
                t3_ref_bad++;
            sw[0] = sweep_value(n, PRIME_A, &ok);
            if (ok) {
                sw[1] = sweep_value(n, PRIME_B, &ok);
                how = 3;
                if (sw[0] != ref[0] || sw[1] != ref[1]) t3_ref_bad++;
            }
        } else {
            ref[0] = sweep_value(n, PRIME_A, &ok);
            if (!ok) fatal("T3: no reference value (sweep too wide)");
            ref[1] = sweep_value(n, PRIME_B, &ok);
            how = 2;
        }
        /* 1: the unsliced tree */
        for (k = 0; k < lam; k++) st[k] = PS_KEPT;
        h = t3_best_h(&tab, 0, st, &c);
        t3_exec(n, &tab, 0, st, h, &in->base.m0, "M0 tree", ref, pool, ring_pool);
        /* 2, 3: M1 and M1w */
        for (k = 0; k < lam; k++) st[k] = PS_REMOVED;
        h = t3_best_h(&tab, 1, st, &c);
        t3_exec(n, &tab, 1, st, h, &in->m1, "M1", ref, pool, ring_pool);
        h = t3_best_h(&tab, 0, st, &c);
        t3_exec(n, &tab, 0, st, h, &in->m1w, "M1w", ref, pool, ring_pool);
        /* 4: M2 at its minimiser */
        for (k = 0; k < lam; k++) st[k] = (char)(((hr.rm >> k) & 1) ? PS_JOIN : PS_REMOVED);
        t3_exec(n, &tab, 1, st, hr.h, &hr.m2, "M2 minimiser", ref, pool, ring_pool);
        /* 5: M2w greedy, and exhaustive if different */
        for (k = 0; k < lam; k++) st[k] = wr.st[k];
        t3_exec(n, &tab, 0, st, wr.h, &wr.cost, "M2w greedy", ref, pool, ring_pool);
        if (cost_cmp(&ev.m2w, &wr.cost) != 0) {
            int cc = ev.aw_code;
            for (k = 0; k < lam; k++) {
                st[k] = (char)(cc % 3);
                cc /= 3;
            }
            t3_exec(n, &tab, 0, st, ev.aw_h, &ev.m2w, "M2w exhaustive", ref, pool, ring_pool);
        }
        /* 6: every pair rotated, halves and whole */
        for (k = 0; k < lam; k++) st[k] = PS_JOIN;
        h = t3_best_h(&tab, 1, st, &c);
        t3_exec(n, &tab, 1, st, h, &hr.m2all, "M2 every pair rotated", ref, pool, ring_pool);
        h = t3_best_h(&tab, 0, st, &c);
        t3_exec(n, &tab, 0, st, h, NIHIL, "M2w every pair rotated", ref, pool, ring_pool);
        r = (int)(t3_skipped - skb);
        printf("      executed: reference %lu %lu (%s); P1 %ld (red %ld) P2 %ld (red %ld); "
               "configurations not executed %d\n",
               ref[0], ref[1],
               how == 1 ? "enumeration" : how == 2 ? "sweep" : "enumeration = sweep",
               t3_p1 - p1b, t3_p1_bad - b1, t3_p2 - p2b, t3_p2_bad - b2, r);
        instance_free(n);
    }
    if (show_times) printf("      [%.1f s]\n", seconds_since(t0));
    fflush(stdout);
}

static void
run_t3 (
    Piscina *pool)
{
    static const int sizes_A[] = { 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
    static const int sizes_BC[] = { 2, 3, 8, 12, 16, 24, 32 };
    static const int sizes_R3[] = { 16, 20, 24, 30, 40, 60, 100, 160 };
    Piscina *ring_pool = piscina_generare_dynamicum("d137-anuli", (memoriae_index)1 << 16);
    const char *only = getenv("D137_T3_FAM");
    int no_exec = getenv("D137_T3_SINE_EXSECUTIONE") != NIHIL;
    int fam, type, r, h, f, red = 0;

    init_counts();
    for (type = 0; type < 2; type++)
        for (r = 0; r <= FL; r++)
            for (h = -1; h <= r; h++)
                for (f = 0; f <= r; f++)
                    shape_big[type][r][h + 1][f] = shape_count(type, r, h, f);
    /* A2 again, for the bounds: N_type(h) = sum over shapes, lambda <= FL */
    for (type = 0; type < 2; type++)
        for (r = 1; r <= FL; r++)
            for (h = -1; h <= r; h++) {
                Cost one, tot, sum;
                cost_from_ul(&one, 1UL);
                surv_times(type, r, h, &one, &tot);
                cost_zero(&sum);
                for (f = 0; f <= r; f++) {
                    Cost v;
                    cost_from_ul(&v, binom[r][f]);
                    cost_mul_ul(&v, shape_big[type][r][h + 1][f]);
                    cost_add(&sum, &v);
                }
                if (cost_cmp(&tot, &sum) != 0) fatal("T3: survivor total differs from the shape counts");
            }
    wtab_clear();
    printf("costs log2 multiplications; OPTIMUS conatus %d semen %d limen 0 for every slice "
           "network; M0* conatus %d semen %d..%d\n\n",
           CONATUS_M0, SEMEN_BASE, CONATUS_STAR, SEMEN_BASE, SEMEN_BASE + NUM_STAR - 1);
    for (fam = FAM_A; fam <= FAM_R3; fam++) {
        const int *sizes;
        int nsizes, ix, seed;
        const char *fname = fam == FAM_A ? "A" : fam == FAM_B ? "B" : fam == FAM_C ? "C" : "R3";
        FamTally ft;
        long p1b = t3_p1, p2b = t3_p2, b1 = t3_p1_bad, b2 = t3_p2_bad, skb = t3_skipped;
        long rb = t3_ref_bad;
        clock_t t0 = clock();

        if (only != NIHIL && strcmp(only, fname) != 0) continue;
        memset(&ft, 0, sizeof(ft));
        if (fam == FAM_A) { sizes = sizes_A; nsizes = 11; }
        else if (fam == FAM_R3) { sizes = sizes_R3; nsizes = 8; }
        else { sizes = sizes_BC; nsizes = 7; }
        printf("=== family %s ===\n", fname);
        for (ix = 0; ix < nsizes; ix++) {
            double size_spread = 0.0, tau;
            int executed;

            for (seed = 0; seed < 3; seed++) {
                Inst *in = &inst[seed];
                int tup[3];
                Sors s;

                tup[0] = fam;
                tup[1] = sizes[ix];
                tup[2] = seed;
                s = structure_stream(tup, 3);
                if (fam == FAM_A) gen_A(&in->net, sizes[ix]);
                else if (fam == FAM_B) gen_BC(&in->net, sizes[ix], 0, &s);
                else if (fam == FAM_C) gen_BC(&in->net, sizes[ix], 1, &s);
                else gen_R3(&in->net, sizes[ix], &s, &in->info);
                count_diagonals(&in->net);
                check_net(&in->net);
                if (in->net.npair < 1) fatal("T3: an instance without a crossing pair");
                t3_first(in, pool);
                if (in->base.spread > size_spread) size_spread = in->base.spread;
                piscina_vacare(pool);
            }
            tau = 2.0 * size_spread > 1.0 ? 2.0 * size_spread : 1.0;
            executed = !no_exec && (fam == FAM_A ? sizes[ix] <= 5
                                    : fam == FAM_R3 ? sizes[ix] <= 30 : sizes[ix] <= 3);
            for (seed = 0; seed < 3; seed++) {
                t3_second(fam, fname, sizes[ix], seed, &inst[seed], tau, executed, &ft,
                          pool, ring_pool);
                piscina_vacare(pool);
            }
        }
        printf("  family %s: instances %d; floor-decided %d; exact M2 / M2w on %d; POSITIVE "
               "test met on %d; positive by bound %d; UNRESOLVED %d; join-decided %d; A3 "
               "violations under OPTIMUS %d; exhaustive M2w below greedy on %d\n",
               fname, ft.n, ft.floor_dec, ft.exact, ft.positive, ft.bound_pos, ft.unresolved,
               ft.join_dec, ft.a3_findings, ft.greedy_above);
        if (fam == FAM_A)
            printf("  P4 (family A): %s (%d of %d instances fail)\n",
                   ft.p4_bad == 0 ? "holds" : "FAILS", ft.p4_bad, ft.n);
        else
            printf("  P5 (family %s, every instance floor-decided): %s (%d of %d floor-decided)\n",
                   fname, ft.floor_dec == ft.n ? "holds" : "FAILS", ft.floor_dec, ft.n);
        printf("  P1 %ld (red %ld); P2 %ld (red %ld); configurations not executed %ld; "
               "reference disagreements %ld\n",
               t3_p1 - p1b, t3_p1_bad - b1, t3_p2 - p2b, t3_p2_bad - b2, t3_skipped - skb,
               t3_ref_bad - rb);
        if (show_times) printf("  [time %s: %.1f s]\n", fname, seconds_since(t0));
        printf("\n");
        fflush(stdout);
    }
    red = (t3_p1_bad != 0) + (t3_p2_bad != 0) + (t3_ref_bad != 0);
    printf("T3 execution checks: P1 %ld (red %ld), P2 %ld (red %ld), reference disagreements "
           "%ld: %s\n", t3_p1, t3_p1_bad, t3_p2, t3_p2_bad, t3_ref_bad,
           red == 0 ? "ALL GREEN" : "RED");
    piscina_destruere(ring_pool);
    if (red != 0) exit(1);
}

int
main (void)
{
    Piscina *pool = piscina_generare_dynamicum("d137", (memoriae_index)1 << 24);
    const char *pars = getenv("D137_PARS");

    show_times = getenv("D137_TEMPORA") != NIHIL;
    show_lines = getenv("D137_LINEAE") != NIHIL;
    if (pars != NIHIL && strcmp(pars, "t2") == 0) {
        printf("KNOTAPEL DEMO 137 - T2: positive-control search on the registered grid\n");
        run_t2(pool);
        piscina_destruere(pool);
        return 0;
    }
    if (pars != NIHIL && strcmp(pars, "t3") == 0) {
        printf("KNOTAPEL DEMO 137 - T3: family measurements\n");
        run_t3(pool);
        piscina_destruere(pool);
        return 0;
    }
    if (pars != NIHIL && strcmp(pars, "t1") == 0) {
        printf("KNOTAPEL DEMO 137 - T1: machinery, oracles, DP checks, grid timing\n");
        run_t1(pool);
        piscina_destruere(pool);
        return 0;
    }
    printf("KNOTAPEL DEMO 137 - T0: generators, sizes, M0, M0*, tau\n");
    printf("M0: OPTIMUS conatus %d semen %d limen 0; spread: semen %d..%d; "
           "M0*: conatus %d semen %d..%d + partition trees\n",
           CONATUS_M0, SEMEN_BASE, SEMEN_BASE, SEMEN_BASE + NUM_SPREAD - 1,
           CONATUS_STAR, SEMEN_BASE, SEMEN_BASE + NUM_STAR - 1);
    if (pars == NIHIL || strcmp(pars, "families") == 0) run_families(pool);
    if (pars == NIHIL || strcmp(pars, "search") == 0) run_search(pool);
    piscina_destruere(pool);
    return 0;
}
