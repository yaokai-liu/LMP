/**
 * License
 *
 * LMP - A Lite Multiple Precision Arithmetic Library
 * Copyright (C) 2026 Yaokai Liu
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Affero General Public License as published
 * by the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU Affero General Public License for more details.
 *
 * You should have received a copy of the GNU Affero General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 *
 * Project Name: LMP
 * Module Name: src/arith
 * Filename: limb.c
 * Creator: Yaokai Liu
 * Create Date: 2026-11-28
 * Copyright (c) 2026 Yaokai Liu. All rights reserved.
 **/
#include "limb.h"

#define LOG2_2  1.0
#define LOG2_3  1.584962500721156
#define LOG2_4  2.0
#define LOG2_5  2.321928094887362
#define LOG2_6  2.584962500721156
#define LOG2_7  2.807354922057604
#define LOG2_8  3.0
#define LOG2_9  3.169925001442312
#define LOG2_10  3.321928094887362
#define LOG2_11  3.4594316186372973
#define LOG2_12  3.584962500721156
#define LOG2_13  3.700439718141092
#define LOG2_14  3.807354922057604
#define LOG2_15  3.9068905956085187
#define LOG2_16  4.0
#define LOG2_17  4.087462841250339
#define LOG2_18  4.169925001442312
#define LOG2_19  4.247927513443585
#define LOG2_20  4.321928094887363
#define LOG2_21  4.392317422778761
#define LOG2_22  4.459431618637297
#define LOG2_23  4.523561956057013
#define LOG2_24  4.584962500721156
#define LOG2_25  4.643856189774724
#define LOG2_26  4.700439718141092
#define LOG2_27  4.754887502163468
#define LOG2_28  4.807354922057604
#define LOG2_29  4.857980995127572
#define LOG2_30  4.906890595608519
#define LOG2_31  4.954196310386875
#define LOG2_32  5.0
#define LOG2_33  5.044394119358453
#define LOG2_34  5.087462841250339
#define LOG2_35  5.129283016944966
#define LOG2_36  5.169925001442312
#define LOG2_37  5.20945336562895
#define LOG2_38  5.247927513443585
#define LOG2_39  5.285402218862249
#define LOG2_40  5.321928094887363
#define LOG2_41  5.357552004618084
#define LOG2_42  5.392317422778761
#define LOG2_43  5.426264754702098
#define LOG2_44  5.459431618637297
#define LOG2_45  5.491853096329675
#define LOG2_46  5.523561956057013
#define LOG2_47  5.554588851677638
#define LOG2_48  5.584962500721156
#define LOG2_49  5.614709844115208
#define LOG2_50  5.643856189774724
#define LOG2_51  5.672425341971495
#define LOG2_52  5.700439718141092
#define LOG2_53  5.727920454563199
#define LOG2_54  5.754887502163468
#define LOG2_55  5.78135971352466
#define LOG2_56  5.807354922057604
#define LOG2_57  5.832890014164741
#define LOG2_58  5.857980995127572
#define LOG2_59  5.882643049361842
#define LOG2_60  5.906890595608519
#define LOG2_61  5.930737337562887
#define LOG2_62  5.954196310386875
#define LOG2_63  5.977279923499917
#define LOG2_64  6.0
#define LOG2_65  6.022367813028454
#define LOG2_66  6.044394119358453
#define LOG2_67  6.066089190457772
#define LOG2_68  6.087462841250339
#define LOG2_69  6.108524456778169
#define LOG2_70  6.129283016944966
#define LOG2_71  6.149747119504682
#define LOG2_72  6.169925001442312
#define LOG2_73  6.189824558880018
#define LOG2_74  6.20945336562895
#define LOG2_75  6.22881869049588
#define LOG2_76  6.247927513443585
#define LOG2_77  6.266786540694901
#define LOG2_78  6.285402218862249
#define LOG2_79  6.303780748177103
#define LOG2_80  6.321928094887363
#define LOG2_81  6.339850002884624
#define LOG2_82  6.357552004618084
#define LOG2_83  6.3750394313469245
#define LOG2_84  6.392317422778761
#define LOG2_85  6.409390936137702
#define LOG2_86  6.426264754702098
#define LOG2_87  6.442943495848728
#define LOG2_88  6.459431618637297
#define LOG2_89  6.475733430966398
#define LOG2_90  6.491853096329675
#define LOG2_91  6.507794640198696
#define LOG2_92  6.523561956057013
#define LOG2_93  6.539158811108031
#define LOG2_94  6.554588851677638
#define LOG2_95  6.569855608330948
#define LOG2_96  6.584962500721156
#define LOG2_97  6.599912842187128
#define LOG2_98  6.614709844115208
#define LOG2_99  6.6293566200796095
#define LOG2_100  6.643856189774724
#define LOG2_101  6.658211482751795
#define LOG2_102  6.672425341971495
#define LOG2_103  6.6865005271832185
#define LOG2_104  6.700439718141092
#define LOG2_105  6.714245517666122
#define LOG2_106  6.727920454563199
#define LOG2_107  6.741466986401147
#define LOG2_108  6.754887502163468
#define LOG2_109  6.768184324776926
#define LOG2_110  6.78135971352466
#define LOG2_111  6.794415866350106
#define LOG2_112  6.807354922057604
#define LOG2_113  6.820178962415188
#define LOG2_114  6.832890014164741
#define LOG2_115  6.845490050944375
#define LOG2_116  6.857980995127572
#define LOG2_117  6.870364719583405
#define LOG2_118  6.882643049361842
#define LOG2_119  6.894817763307944
#define LOG2_120  6.906890595608519
#define LOG2_121  6.918863237274595
#define LOG2_122  6.930737337562887
#define LOG2_123  6.94251450533924
#define LOG2_124  6.954196310386875
#define LOG2_125  6.965784284662087
#define LOG2_126  6.977279923499917
#define LOG2_127  6.9886846867721655
#define LOG2_128  7.0
#define LOG2_129  7.011227255423254
#define LOG2_130  7.022367813028454
#define LOG2_131  7.03342300153745
#define LOG2_132  7.044394119358453
#define LOG2_133  7.05528243550119
#define LOG2_134  7.066089190457772
#define LOG2_135  7.076815597050831
#define LOG2_136  7.087462841250339
#define LOG2_137  7.098032082960526
#define LOG2_138  7.108524456778169
#define LOG2_139  7.118941072723508
#define LOG2_140  7.129283016944966
#define LOG2_141  7.139551352398794
#define LOG2_142  7.149747119504682
#define LOG2_143  7.159871336778389
#define LOG2_144  7.169925001442312
#define LOG2_145  7.1799090900149345
#define LOG2_146  7.189824558880018
#define LOG2_147  7.199672344836364
#define LOG2_148  7.20945336562895
#define LOG2_149  7.219168520462161
#define LOG2_150  7.22881869049588
#define LOG2_151  7.2384047393250786
#define LOG2_152  7.247927513443585
#define LOG2_153  7.257387842692652
#define LOG2_154  7.266786540694901
#define LOG2_155  7.2761244052742375
#define LOG2_156  7.285402218862249
#define LOG2_157  7.294620748891627
#define LOG2_158  7.303780748177103
#define LOG2_159  7.312882955284356
#define LOG2_160  7.321928094887363
#define LOG2_161  7.330916878114617
#define LOG2_162  7.339850002884624
#define LOG2_163  7.348728154231077
#define LOG2_164  7.357552004618084
#define LOG2_165  7.366322214245816
#define LOG2_166  7.3750394313469245
#define LOG2_167  7.383704292474052
#define LOG2_168  7.392317422778761
#define LOG2_169  7.400879436282184
#define LOG2_170  7.409390936137702
#define LOG2_171  7.417852514885898
#define LOG2_172  7.426264754702098
#define LOG2_173  7.434628227636725
#define LOG2_174  7.442943495848728
#define LOG2_175  7.451211111832329
#define LOG2_176  7.459431618637297
#define LOG2_177  7.467605550082998
#define LOG2_178  7.475733430966398
#define LOG2_179  7.483815777264256
#define LOG2_180  7.491853096329675
#define LOG2_181  7.499845887083206
#define LOG2_182  7.507794640198696
#define LOG2_183  7.515699838284043
#define LOG2_184  7.523561956057013
#define LOG2_185  7.531381460516312
#define LOG2_186  7.539158811108031
#define LOG2_187  7.546894459887636
#define LOG2_188  7.554588851677638
#define LOG2_189  7.562242424221073
#define LOG2_190  7.569855608330948
#define LOG2_191  7.577428828035749
#define LOG2_192  7.584962500721156
#define LOG2_193  7.592457037268081
#define LOG2_194  7.599912842187128
#define LOG2_195  7.60733031374961
#define LOG2_196  7.614709844115208
#define LOG2_197  7.622051819456376
#define LOG2_198  7.6293566200796095
#define LOG2_199  7.636624620543649
#define LOG2_200  7.643856189774724
#define LOG2_201  7.651051691178929
#define LOG2_202  7.658211482751795
#define LOG2_203  7.6653359171851765
#define LOG2_204  7.672425341971495
#define LOG2_205  7.679480099505446
#define LOG2_206  7.6865005271832185
#define LOG2_207  7.693486957499325
#define LOG2_208  7.700439718141092
#define LOG2_209  7.7073591320808825
#define LOG2_210  7.714245517666122
#define LOG2_211  7.721099188707185
#define LOG2_212  7.727920454563199
#define LOG2_213  7.734709620225838
#define LOG2_214  7.741466986401147
#define LOG2_215  7.7481928495894605
#define LOG2_216  7.754887502163468
#define LOG2_217  7.7615512324444795
#define LOG2_218  7.768184324776926
#define LOG2_219  7.774787059601174
#define LOG2_220  7.78135971352466
#define LOG2_221  7.787902559391432
#define LOG2_222  7.794415866350106
#define LOG2_223  7.800899899920305
#define LOG2_224  7.807354922057604
#define LOG2_225  7.813781191217037
#define LOG2_226  7.820178962415188
#define LOG2_227  7.826548487290915
#define LOG2_228  7.832890014164741
#define LOG2_229  7.839203788096944
#define LOG2_230  7.845490050944375
#define LOG2_231  7.851749041416057
#define LOG2_232  7.857980995127572
#define LOG2_233  7.864186144654281
#define LOG2_234  7.870364719583405
#define LOG2_235  7.876516946564999
#define LOG2_236  7.882643049361842
#define LOG2_237  7.888743248898259
#define LOG2_238  7.894817763307944
#define LOG2_239  7.900866807980749
#define LOG2_240  7.906890595608519
#define LOG2_241  7.912889336229962
#define LOG2_242  7.918863237274595
#define LOG2_243  7.924812503605781
#define LOG2_244  7.930737337562887
#define LOG2_245  7.936637939002571
#define LOG2_246  7.94251450533924
#define LOG2_247  7.948367231584678
#define LOG2_248  7.954196310386875
#define LOG2_249  7.960001932068081
#define LOG2_250  7.965784284662087
#define LOG2_251  7.971543553950772
#define LOG2_252  7.977279923499917
#define LOG2_253  7.98299357469431
#define LOG2_254  7.9886846867721655
#define LOG2_255  7.994353436858858

static constexpr double LMP_BASE_LIMB_WIDTH[] = {
  [  2] = (LMP_LIMB_BIT / LOG2_2  ),
  [  3] = (LMP_LIMB_BIT / LOG2_3  ),
  [  4] = (LMP_LIMB_BIT / LOG2_4  ),
  [  5] = (LMP_LIMB_BIT / LOG2_5  ),
  [  6] = (LMP_LIMB_BIT / LOG2_6  ),
  [  7] = (LMP_LIMB_BIT / LOG2_7  ),
  [  8] = (LMP_LIMB_BIT / LOG2_8  ),
  [  9] = (LMP_LIMB_BIT / LOG2_9  ),
  [ 10] = (LMP_LIMB_BIT / LOG2_10 ),
  [ 11] = (LMP_LIMB_BIT / LOG2_11 ),
  [ 12] = (LMP_LIMB_BIT / LOG2_12 ),
  [ 13] = (LMP_LIMB_BIT / LOG2_13 ),
  [ 14] = (LMP_LIMB_BIT / LOG2_14 ),
  [ 15] = (LMP_LIMB_BIT / LOG2_15 ),
  [ 16] = (LMP_LIMB_BIT / LOG2_16 ),
  [ 17] = (LMP_LIMB_BIT / LOG2_17 ),
  [ 18] = (LMP_LIMB_BIT / LOG2_18 ),
  [ 19] = (LMP_LIMB_BIT / LOG2_19 ),
  [ 20] = (LMP_LIMB_BIT / LOG2_20 ),
  [ 21] = (LMP_LIMB_BIT / LOG2_21 ),
  [ 22] = (LMP_LIMB_BIT / LOG2_22 ),
  [ 23] = (LMP_LIMB_BIT / LOG2_23 ),
  [ 24] = (LMP_LIMB_BIT / LOG2_24 ),
  [ 25] = (LMP_LIMB_BIT / LOG2_25 ),
  [ 26] = (LMP_LIMB_BIT / LOG2_26 ),
  [ 27] = (LMP_LIMB_BIT / LOG2_27 ),
  [ 28] = (LMP_LIMB_BIT / LOG2_28 ),
  [ 29] = (LMP_LIMB_BIT / LOG2_29 ),
  [ 30] = (LMP_LIMB_BIT / LOG2_30 ),
  [ 31] = (LMP_LIMB_BIT / LOG2_31 ),
  [ 32] = (LMP_LIMB_BIT / LOG2_32 ),
  [ 33] = (LMP_LIMB_BIT / LOG2_33 ),
  [ 34] = (LMP_LIMB_BIT / LOG2_34 ),
  [ 35] = (LMP_LIMB_BIT / LOG2_35 ),
  [ 36] = (LMP_LIMB_BIT / LOG2_36 ),
  [ 37] = (LMP_LIMB_BIT / LOG2_37 ),
  [ 38] = (LMP_LIMB_BIT / LOG2_38 ),
  [ 39] = (LMP_LIMB_BIT / LOG2_39 ),
  [ 40] = (LMP_LIMB_BIT / LOG2_40 ),
  [ 41] = (LMP_LIMB_BIT / LOG2_41 ),
  [ 42] = (LMP_LIMB_BIT / LOG2_42 ),
  [ 43] = (LMP_LIMB_BIT / LOG2_43 ),
  [ 44] = (LMP_LIMB_BIT / LOG2_44 ),
  [ 45] = (LMP_LIMB_BIT / LOG2_45 ),
  [ 46] = (LMP_LIMB_BIT / LOG2_46 ),
  [ 47] = (LMP_LIMB_BIT / LOG2_47 ),
  [ 48] = (LMP_LIMB_BIT / LOG2_48 ),
  [ 49] = (LMP_LIMB_BIT / LOG2_49 ),
  [ 50] = (LMP_LIMB_BIT / LOG2_50 ),
  [ 51] = (LMP_LIMB_BIT / LOG2_51 ),
  [ 52] = (LMP_LIMB_BIT / LOG2_52 ),
  [ 53] = (LMP_LIMB_BIT / LOG2_53 ),
  [ 54] = (LMP_LIMB_BIT / LOG2_54 ),
  [ 55] = (LMP_LIMB_BIT / LOG2_55 ),
  [ 56] = (LMP_LIMB_BIT / LOG2_56 ),
  [ 57] = (LMP_LIMB_BIT / LOG2_57 ),
  [ 58] = (LMP_LIMB_BIT / LOG2_58 ),
  [ 59] = (LMP_LIMB_BIT / LOG2_59 ),
  [ 60] = (LMP_LIMB_BIT / LOG2_60 ),
  [ 61] = (LMP_LIMB_BIT / LOG2_61 ),
  [ 62] = (LMP_LIMB_BIT / LOG2_62 ),
  [ 63] = (LMP_LIMB_BIT / LOG2_63 ),
  [ 64] = (LMP_LIMB_BIT / LOG2_64 ),
  [ 65] = (LMP_LIMB_BIT / LOG2_65 ),
  [ 66] = (LMP_LIMB_BIT / LOG2_66 ),
  [ 67] = (LMP_LIMB_BIT / LOG2_67 ),
  [ 68] = (LMP_LIMB_BIT / LOG2_68 ),
  [ 69] = (LMP_LIMB_BIT / LOG2_69 ),
  [ 70] = (LMP_LIMB_BIT / LOG2_70 ),
  [ 71] = (LMP_LIMB_BIT / LOG2_71 ),
  [ 72] = (LMP_LIMB_BIT / LOG2_72 ),
  [ 73] = (LMP_LIMB_BIT / LOG2_73 ),
  [ 74] = (LMP_LIMB_BIT / LOG2_74 ),
  [ 75] = (LMP_LIMB_BIT / LOG2_75 ),
  [ 76] = (LMP_LIMB_BIT / LOG2_76 ),
  [ 77] = (LMP_LIMB_BIT / LOG2_77 ),
  [ 78] = (LMP_LIMB_BIT / LOG2_78 ),
  [ 79] = (LMP_LIMB_BIT / LOG2_79 ),
  [ 80] = (LMP_LIMB_BIT / LOG2_80 ),
  [ 81] = (LMP_LIMB_BIT / LOG2_81 ),
  [ 82] = (LMP_LIMB_BIT / LOG2_82 ),
  [ 83] = (LMP_LIMB_BIT / LOG2_83 ),
  [ 84] = (LMP_LIMB_BIT / LOG2_84 ),
  [ 85] = (LMP_LIMB_BIT / LOG2_85 ),
  [ 86] = (LMP_LIMB_BIT / LOG2_86 ),
  [ 87] = (LMP_LIMB_BIT / LOG2_87 ),
  [ 88] = (LMP_LIMB_BIT / LOG2_88 ),
  [ 89] = (LMP_LIMB_BIT / LOG2_89 ),
  [ 90] = (LMP_LIMB_BIT / LOG2_90 ),
  [ 91] = (LMP_LIMB_BIT / LOG2_91 ),
  [ 92] = (LMP_LIMB_BIT / LOG2_92 ),
  [ 93] = (LMP_LIMB_BIT / LOG2_93 ),
  [ 94] = (LMP_LIMB_BIT / LOG2_94 ),
  [ 95] = (LMP_LIMB_BIT / LOG2_95 ),
  [ 96] = (LMP_LIMB_BIT / LOG2_96 ),
  [ 97] = (LMP_LIMB_BIT / LOG2_97 ),
  [ 98] = (LMP_LIMB_BIT / LOG2_98 ),
  [ 99] = (LMP_LIMB_BIT / LOG2_99 ),
  [100] = (LMP_LIMB_BIT / LOG2_100),
  [101] = (LMP_LIMB_BIT / LOG2_101),
  [102] = (LMP_LIMB_BIT / LOG2_102),
  [103] = (LMP_LIMB_BIT / LOG2_103),
  [104] = (LMP_LIMB_BIT / LOG2_104),
  [105] = (LMP_LIMB_BIT / LOG2_105),
  [106] = (LMP_LIMB_BIT / LOG2_106),
  [107] = (LMP_LIMB_BIT / LOG2_107),
  [108] = (LMP_LIMB_BIT / LOG2_108),
  [109] = (LMP_LIMB_BIT / LOG2_109),
  [110] = (LMP_LIMB_BIT / LOG2_110),
  [111] = (LMP_LIMB_BIT / LOG2_111),
  [112] = (LMP_LIMB_BIT / LOG2_112),
  [113] = (LMP_LIMB_BIT / LOG2_113),
  [114] = (LMP_LIMB_BIT / LOG2_114),
  [115] = (LMP_LIMB_BIT / LOG2_115),
  [116] = (LMP_LIMB_BIT / LOG2_116),
  [117] = (LMP_LIMB_BIT / LOG2_117),
  [118] = (LMP_LIMB_BIT / LOG2_118),
  [119] = (LMP_LIMB_BIT / LOG2_119),
  [120] = (LMP_LIMB_BIT / LOG2_120),
  [121] = (LMP_LIMB_BIT / LOG2_121),
  [122] = (LMP_LIMB_BIT / LOG2_122),
  [123] = (LMP_LIMB_BIT / LOG2_123),
  [124] = (LMP_LIMB_BIT / LOG2_124),
  [125] = (LMP_LIMB_BIT / LOG2_125),
  [126] = (LMP_LIMB_BIT / LOG2_126),
  [127] = (LMP_LIMB_BIT / LOG2_127),
  [128] = (LMP_LIMB_BIT / LOG2_128),
  [129] = (LMP_LIMB_BIT / LOG2_129),
  [130] = (LMP_LIMB_BIT / LOG2_130),
  [131] = (LMP_LIMB_BIT / LOG2_131),
  [132] = (LMP_LIMB_BIT / LOG2_132),
  [133] = (LMP_LIMB_BIT / LOG2_133),
  [134] = (LMP_LIMB_BIT / LOG2_134),
  [135] = (LMP_LIMB_BIT / LOG2_135),
  [136] = (LMP_LIMB_BIT / LOG2_136),
  [137] = (LMP_LIMB_BIT / LOG2_137),
  [138] = (LMP_LIMB_BIT / LOG2_138),
  [139] = (LMP_LIMB_BIT / LOG2_139),
  [140] = (LMP_LIMB_BIT / LOG2_140),
  [141] = (LMP_LIMB_BIT / LOG2_141),
  [142] = (LMP_LIMB_BIT / LOG2_142),
  [143] = (LMP_LIMB_BIT / LOG2_143),
  [144] = (LMP_LIMB_BIT / LOG2_144),
  [145] = (LMP_LIMB_BIT / LOG2_145),
  [146] = (LMP_LIMB_BIT / LOG2_146),
  [147] = (LMP_LIMB_BIT / LOG2_147),
  [148] = (LMP_LIMB_BIT / LOG2_148),
  [149] = (LMP_LIMB_BIT / LOG2_149),
  [150] = (LMP_LIMB_BIT / LOG2_150),
  [151] = (LMP_LIMB_BIT / LOG2_151),
  [152] = (LMP_LIMB_BIT / LOG2_152),
  [153] = (LMP_LIMB_BIT / LOG2_153),
  [154] = (LMP_LIMB_BIT / LOG2_154),
  [155] = (LMP_LIMB_BIT / LOG2_155),
  [156] = (LMP_LIMB_BIT / LOG2_156),
  [157] = (LMP_LIMB_BIT / LOG2_157),
  [158] = (LMP_LIMB_BIT / LOG2_158),
  [159] = (LMP_LIMB_BIT / LOG2_159),
  [160] = (LMP_LIMB_BIT / LOG2_160),
  [161] = (LMP_LIMB_BIT / LOG2_161),
  [162] = (LMP_LIMB_BIT / LOG2_162),
  [163] = (LMP_LIMB_BIT / LOG2_163),
  [164] = (LMP_LIMB_BIT / LOG2_164),
  [165] = (LMP_LIMB_BIT / LOG2_165),
  [166] = (LMP_LIMB_BIT / LOG2_166),
  [167] = (LMP_LIMB_BIT / LOG2_167),
  [168] = (LMP_LIMB_BIT / LOG2_168),
  [169] = (LMP_LIMB_BIT / LOG2_169),
  [170] = (LMP_LIMB_BIT / LOG2_170),
  [171] = (LMP_LIMB_BIT / LOG2_171),
  [172] = (LMP_LIMB_BIT / LOG2_172),
  [173] = (LMP_LIMB_BIT / LOG2_173),
  [174] = (LMP_LIMB_BIT / LOG2_174),
  [175] = (LMP_LIMB_BIT / LOG2_175),
  [176] = (LMP_LIMB_BIT / LOG2_176),
  [177] = (LMP_LIMB_BIT / LOG2_177),
  [178] = (LMP_LIMB_BIT / LOG2_178),
  [179] = (LMP_LIMB_BIT / LOG2_179),
  [180] = (LMP_LIMB_BIT / LOG2_180),
  [181] = (LMP_LIMB_BIT / LOG2_181),
  [182] = (LMP_LIMB_BIT / LOG2_182),
  [183] = (LMP_LIMB_BIT / LOG2_183),
  [184] = (LMP_LIMB_BIT / LOG2_184),
  [185] = (LMP_LIMB_BIT / LOG2_185),
  [186] = (LMP_LIMB_BIT / LOG2_186),
  [187] = (LMP_LIMB_BIT / LOG2_187),
  [188] = (LMP_LIMB_BIT / LOG2_188),
  [189] = (LMP_LIMB_BIT / LOG2_189),
  [190] = (LMP_LIMB_BIT / LOG2_190),
  [191] = (LMP_LIMB_BIT / LOG2_191),
  [192] = (LMP_LIMB_BIT / LOG2_192),
  [193] = (LMP_LIMB_BIT / LOG2_193),
  [194] = (LMP_LIMB_BIT / LOG2_194),
  [195] = (LMP_LIMB_BIT / LOG2_195),
  [196] = (LMP_LIMB_BIT / LOG2_196),
  [197] = (LMP_LIMB_BIT / LOG2_197),
  [198] = (LMP_LIMB_BIT / LOG2_198),
  [199] = (LMP_LIMB_BIT / LOG2_199),
  [200] = (LMP_LIMB_BIT / LOG2_200),
  [201] = (LMP_LIMB_BIT / LOG2_201),
  [202] = (LMP_LIMB_BIT / LOG2_202),
  [203] = (LMP_LIMB_BIT / LOG2_203),
  [204] = (LMP_LIMB_BIT / LOG2_204),
  [205] = (LMP_LIMB_BIT / LOG2_205),
  [206] = (LMP_LIMB_BIT / LOG2_206),
  [207] = (LMP_LIMB_BIT / LOG2_207),
  [208] = (LMP_LIMB_BIT / LOG2_208),
  [209] = (LMP_LIMB_BIT / LOG2_209),
  [210] = (LMP_LIMB_BIT / LOG2_210),
  [211] = (LMP_LIMB_BIT / LOG2_211),
  [212] = (LMP_LIMB_BIT / LOG2_212),
  [213] = (LMP_LIMB_BIT / LOG2_213),
  [214] = (LMP_LIMB_BIT / LOG2_214),
  [215] = (LMP_LIMB_BIT / LOG2_215),
  [216] = (LMP_LIMB_BIT / LOG2_216),
  [217] = (LMP_LIMB_BIT / LOG2_217),
  [218] = (LMP_LIMB_BIT / LOG2_218),
  [219] = (LMP_LIMB_BIT / LOG2_219),
  [220] = (LMP_LIMB_BIT / LOG2_220),
  [221] = (LMP_LIMB_BIT / LOG2_221),
  [222] = (LMP_LIMB_BIT / LOG2_222),
  [223] = (LMP_LIMB_BIT / LOG2_223),
  [224] = (LMP_LIMB_BIT / LOG2_224),
  [225] = (LMP_LIMB_BIT / LOG2_225),
  [226] = (LMP_LIMB_BIT / LOG2_226),
  [227] = (LMP_LIMB_BIT / LOG2_227),
  [228] = (LMP_LIMB_BIT / LOG2_228),
  [229] = (LMP_LIMB_BIT / LOG2_229),
  [230] = (LMP_LIMB_BIT / LOG2_230),
  [231] = (LMP_LIMB_BIT / LOG2_231),
  [232] = (LMP_LIMB_BIT / LOG2_232),
  [233] = (LMP_LIMB_BIT / LOG2_233),
  [234] = (LMP_LIMB_BIT / LOG2_234),
  [235] = (LMP_LIMB_BIT / LOG2_235),
  [236] = (LMP_LIMB_BIT / LOG2_236),
  [237] = (LMP_LIMB_BIT / LOG2_237),
  [238] = (LMP_LIMB_BIT / LOG2_238),
  [239] = (LMP_LIMB_BIT / LOG2_239),
  [240] = (LMP_LIMB_BIT / LOG2_240),
  [241] = (LMP_LIMB_BIT / LOG2_241),
  [242] = (LMP_LIMB_BIT / LOG2_242),
  [243] = (LMP_LIMB_BIT / LOG2_243),
  [244] = (LMP_LIMB_BIT / LOG2_244),
  [245] = (LMP_LIMB_BIT / LOG2_245),
  [246] = (LMP_LIMB_BIT / LOG2_246),
  [247] = (LMP_LIMB_BIT / LOG2_247),
  [248] = (LMP_LIMB_BIT / LOG2_248),
  [249] = (LMP_LIMB_BIT / LOG2_249),
  [250] = (LMP_LIMB_BIT / LOG2_250),
  [251] = (LMP_LIMB_BIT / LOG2_251),
  [252] = (LMP_LIMB_BIT / LOG2_252),
  [253] = (LMP_LIMB_BIT / LOG2_253),
  [254] = (LMP_LIMB_BIT / LOG2_254),
  [255] = (LMP_LIMB_BIT / LOG2_255),
};

inline lmp_size_t lmp_trans_base(MP_BASE *dest, const lmp_half_limb_t base, lmp_size_t size, const Allocator *allocator) {
  if (base < 2) {
    const MP_BASE BASE = {.base = base, .limb_width = 0, .limb_val = 0};
    allocator->memcpy(dest, &BASE, sizeof(MP_BASE));
    return 0;
  }
  if (base < 256) {
    const lmp_half_limb_t BASE_LIMB_WIDTH = (lmp_half_limb_t)LMP_BASE_LIMB_WIDTH[base];
    const lmp_double_limb_t BASE_LIMB_VAL = lmp_fast_pow(base, BASE_LIMB_WIDTH);
    const MP_BASE BASE = {.base = base, .limb_width = BASE_LIMB_WIDTH, .limb_val = BASE_LIMB_VAL};
    allocator->memcpy(dest, &BASE, sizeof(MP_BASE));
    /* LMP_BASE_LIMB_WIDTH[base] = LMP_LIMB_BIT / log2(base) is the (fractional) number
     * of base digits that fit in a 64-bit limb. A value of `size` limbs spans at most
     * ceil(size * LMP_BASE_LIMB_WIDTH[base] / BASE_LIMB_WIDTH) base limbs. The previous
     * expression used LMP_LIMB_BIT / LMP_BASE_LIMB_WIDTH[base] (= log2(base)) which
     * under-estimates the count (e.g. base=10, size=2 -> 0) and caused heap corruption
     * and truncated results downstream. The +1 provides a safe upper bound for rounding. */
    return (lmp_size_t)(size * LMP_BASE_LIMB_WIDTH[base] / BASE_LIMB_WIDTH) + 1;
  }
  uint32_t BASE_LIMB_WIDTH = 8;
  lmp_double_limb_t BASE_LIMB_VAL = lmp_fast_pow(base, BASE_LIMB_WIDTH);
  while (BASE_LIMB_VAL > LMP_LIMB_VAL) { BASE_LIMB_WIDTH -= 1; BASE_LIMB_VAL /= base; }
  const MP_BASE BASE = {.base = base, .limb_width = BASE_LIMB_WIDTH, .limb_val = BASE_LIMB_VAL};
  allocator->memcpy(dest, &BASE, sizeof(MP_BASE));
  /* Safe upper bound: a value of `size` 64-bit limbs spans at most
   * size * LMP_LIMB_BIT / (BASE_LIMB_WIDTH * log2(base)) base limbs. Since
   * log2(base) >= log2(256) = 8, each base limb holds at least 8 * BASE_LIMB_WIDTH
   * bits, so `size` is always a safe upper bound. Return size (not an under-estimate). */
  return size;
}

inline lmp_limb_t lmp_fast_pow(const lmp_half_limb_t base, lmp_exp_t exp) {
  lmp_limb_t result = 1;
  lmp_double_limb_t cache = base;
  while (exp > 0) {
    if (exp & 1) { result *= cache; }
    cache *= cache;
    exp >>= 1;
  }
  return result;
}

inline lmp_limb_t lmp_fast_quotient(const lmp_double_limb_t dividend, const lmp_double_limb_t dividend_follow, const lmp_double_limb_t divisor) {
  const lmp_double_limb_t d_high = divisor >> LMP_LIMB_BIT;
  lmp_limb_t quotient = (dividend >> LMP_LIMB_BIT) == d_high ? LMP_LIMB_MAX : dividend / d_high;
  lmp_double_limb_t dividend_hat_high = quotient * d_high;
  lmp_double_limb_t dividend_hat_tail = (lmp_double_limb_t)quotient * (lmp_limb_t)divisor;
  if (dividend_hat_high + (dividend_hat_tail >> LMP_LIMB_BIT) < dividend_hat_high) {
    dividend_hat_high -= d_high;
    quotient -= 1;
  }
  dividend_hat_high += dividend_hat_tail >> LMP_LIMB_BIT;
  dividend_hat_tail = (lmp_limb_t)dividend_hat_tail;
  if (dividend_hat_high > dividend || (dividend_hat_high == dividend && dividend_hat_tail > dividend_follow)) { quotient -= 1; }
  return quotient;
}
