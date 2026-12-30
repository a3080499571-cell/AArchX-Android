/* x86_64 guest: 300 small functions (noinline) called once each from main:
   one block per function, so a cold run translates ~300 blocks and a warm
   run should load them all from the disk cache.  Exit code 0. */
__attribute__((noinline)) int f0(int x) { return (x + 1) ^ (x >> 3); }
__attribute__((noinline)) int f1(int x) { return (x + 2) ^ (x >> 3); }
__attribute__((noinline)) int f2(int x) { return (x + 3) ^ (x >> 3); }
__attribute__((noinline)) int f3(int x) { return (x + 4) ^ (x >> 3); }
__attribute__((noinline)) int f4(int x) { return (x + 5) ^ (x >> 3); }
__attribute__((noinline)) int f5(int x) { return (x + 6) ^ (x >> 3); }
__attribute__((noinline)) int f6(int x) { return (x + 7) ^ (x >> 3); }
__attribute__((noinline)) int f7(int x) { return (x + 8) ^ (x >> 3); }
__attribute__((noinline)) int f8(int x) { return (x + 9) ^ (x >> 3); }
__attribute__((noinline)) int f9(int x) { return (x + 10) ^ (x >> 3); }
__attribute__((noinline)) int f10(int x) { return (x + 11) ^ (x >> 3); }
__attribute__((noinline)) int f11(int x) { return (x + 12) ^ (x >> 3); }
__attribute__((noinline)) int f12(int x) { return (x + 13) ^ (x >> 3); }
__attribute__((noinline)) int f13(int x) { return (x + 14) ^ (x >> 3); }
__attribute__((noinline)) int f14(int x) { return (x + 15) ^ (x >> 3); }
__attribute__((noinline)) int f15(int x) { return (x + 16) ^ (x >> 3); }
__attribute__((noinline)) int f16(int x) { return (x + 17) ^ (x >> 3); }
__attribute__((noinline)) int f17(int x) { return (x + 18) ^ (x >> 3); }
__attribute__((noinline)) int f18(int x) { return (x + 19) ^ (x >> 3); }
__attribute__((noinline)) int f19(int x) { return (x + 20) ^ (x >> 3); }
__attribute__((noinline)) int f20(int x) { return (x + 21) ^ (x >> 3); }
__attribute__((noinline)) int f21(int x) { return (x + 22) ^ (x >> 3); }
__attribute__((noinline)) int f22(int x) { return (x + 23) ^ (x >> 3); }
__attribute__((noinline)) int f23(int x) { return (x + 24) ^ (x >> 3); }
__attribute__((noinline)) int f24(int x) { return (x + 25) ^ (x >> 3); }
__attribute__((noinline)) int f25(int x) { return (x + 26) ^ (x >> 3); }
__attribute__((noinline)) int f26(int x) { return (x + 27) ^ (x >> 3); }
__attribute__((noinline)) int f27(int x) { return (x + 28) ^ (x >> 3); }
__attribute__((noinline)) int f28(int x) { return (x + 29) ^ (x >> 3); }
__attribute__((noinline)) int f29(int x) { return (x + 30) ^ (x >> 3); }
__attribute__((noinline)) int f30(int x) { return (x + 31) ^ (x >> 3); }
__attribute__((noinline)) int f31(int x) { return (x + 32) ^ (x >> 3); }
__attribute__((noinline)) int f32(int x) { return (x + 33) ^ (x >> 3); }
__attribute__((noinline)) int f33(int x) { return (x + 34) ^ (x >> 3); }
__attribute__((noinline)) int f34(int x) { return (x + 35) ^ (x >> 3); }
__attribute__((noinline)) int f35(int x) { return (x + 36) ^ (x >> 3); }
__attribute__((noinline)) int f36(int x) { return (x + 37) ^ (x >> 3); }
__attribute__((noinline)) int f37(int x) { return (x + 38) ^ (x >> 3); }
__attribute__((noinline)) int f38(int x) { return (x + 39) ^ (x >> 3); }
__attribute__((noinline)) int f39(int x) { return (x + 40) ^ (x >> 3); }
__attribute__((noinline)) int f40(int x) { return (x + 41) ^ (x >> 3); }
__attribute__((noinline)) int f41(int x) { return (x + 42) ^ (x >> 3); }
__attribute__((noinline)) int f42(int x) { return (x + 43) ^ (x >> 3); }
__attribute__((noinline)) int f43(int x) { return (x + 44) ^ (x >> 3); }
__attribute__((noinline)) int f44(int x) { return (x + 45) ^ (x >> 3); }
__attribute__((noinline)) int f45(int x) { return (x + 46) ^ (x >> 3); }
__attribute__((noinline)) int f46(int x) { return (x + 47) ^ (x >> 3); }
__attribute__((noinline)) int f47(int x) { return (x + 48) ^ (x >> 3); }
__attribute__((noinline)) int f48(int x) { return (x + 49) ^ (x >> 3); }
__attribute__((noinline)) int f49(int x) { return (x + 50) ^ (x >> 3); }
__attribute__((noinline)) int f50(int x) { return (x + 51) ^ (x >> 3); }
__attribute__((noinline)) int f51(int x) { return (x + 52) ^ (x >> 3); }
__attribute__((noinline)) int f52(int x) { return (x + 53) ^ (x >> 3); }
__attribute__((noinline)) int f53(int x) { return (x + 54) ^ (x >> 3); }
__attribute__((noinline)) int f54(int x) { return (x + 55) ^ (x >> 3); }
__attribute__((noinline)) int f55(int x) { return (x + 56) ^ (x >> 3); }
__attribute__((noinline)) int f56(int x) { return (x + 57) ^ (x >> 3); }
__attribute__((noinline)) int f57(int x) { return (x + 58) ^ (x >> 3); }
__attribute__((noinline)) int f58(int x) { return (x + 59) ^ (x >> 3); }
__attribute__((noinline)) int f59(int x) { return (x + 60) ^ (x >> 3); }
__attribute__((noinline)) int f60(int x) { return (x + 61) ^ (x >> 3); }
__attribute__((noinline)) int f61(int x) { return (x + 62) ^ (x >> 3); }
__attribute__((noinline)) int f62(int x) { return (x + 63) ^ (x >> 3); }
__attribute__((noinline)) int f63(int x) { return (x + 64) ^ (x >> 3); }
__attribute__((noinline)) int f64(int x) { return (x + 65) ^ (x >> 3); }
__attribute__((noinline)) int f65(int x) { return (x + 66) ^ (x >> 3); }
__attribute__((noinline)) int f66(int x) { return (x + 67) ^ (x >> 3); }
__attribute__((noinline)) int f67(int x) { return (x + 68) ^ (x >> 3); }
__attribute__((noinline)) int f68(int x) { return (x + 69) ^ (x >> 3); }
__attribute__((noinline)) int f69(int x) { return (x + 70) ^ (x >> 3); }
__attribute__((noinline)) int f70(int x) { return (x + 71) ^ (x >> 3); }
__attribute__((noinline)) int f71(int x) { return (x + 72) ^ (x >> 3); }
__attribute__((noinline)) int f72(int x) { return (x + 73) ^ (x >> 3); }
__attribute__((noinline)) int f73(int x) { return (x + 74) ^ (x >> 3); }
__attribute__((noinline)) int f74(int x) { return (x + 75) ^ (x >> 3); }
__attribute__((noinline)) int f75(int x) { return (x + 76) ^ (x >> 3); }
__attribute__((noinline)) int f76(int x) { return (x + 77) ^ (x >> 3); }
__attribute__((noinline)) int f77(int x) { return (x + 78) ^ (x >> 3); }
__attribute__((noinline)) int f78(int x) { return (x + 79) ^ (x >> 3); }
__attribute__((noinline)) int f79(int x) { return (x + 80) ^ (x >> 3); }
__attribute__((noinline)) int f80(int x) { return (x + 81) ^ (x >> 3); }
__attribute__((noinline)) int f81(int x) { return (x + 82) ^ (x >> 3); }
__attribute__((noinline)) int f82(int x) { return (x + 83) ^ (x >> 3); }
__attribute__((noinline)) int f83(int x) { return (x + 84) ^ (x >> 3); }
__attribute__((noinline)) int f84(int x) { return (x + 85) ^ (x >> 3); }
__attribute__((noinline)) int f85(int x) { return (x + 86) ^ (x >> 3); }
__attribute__((noinline)) int f86(int x) { return (x + 87) ^ (x >> 3); }
__attribute__((noinline)) int f87(int x) { return (x + 88) ^ (x >> 3); }
__attribute__((noinline)) int f88(int x) { return (x + 89) ^ (x >> 3); }
__attribute__((noinline)) int f89(int x) { return (x + 90) ^ (x >> 3); }
__attribute__((noinline)) int f90(int x) { return (x + 91) ^ (x >> 3); }
__attribute__((noinline)) int f91(int x) { return (x + 92) ^ (x >> 3); }
__attribute__((noinline)) int f92(int x) { return (x + 93) ^ (x >> 3); }
__attribute__((noinline)) int f93(int x) { return (x + 94) ^ (x >> 3); }
__attribute__((noinline)) int f94(int x) { return (x + 95) ^ (x >> 3); }
__attribute__((noinline)) int f95(int x) { return (x + 96) ^ (x >> 3); }
__attribute__((noinline)) int f96(int x) { return (x + 97) ^ (x >> 3); }
__attribute__((noinline)) int f97(int x) { return (x + 98) ^ (x >> 3); }
__attribute__((noinline)) int f98(int x) { return (x + 99) ^ (x >> 3); }
__attribute__((noinline)) int f99(int x) { return (x + 100) ^ (x >> 3); }
__attribute__((noinline)) int f100(int x) { return (x + 101) ^ (x >> 3); }
__attribute__((noinline)) int f101(int x) { return (x + 102) ^ (x >> 3); }
__attribute__((noinline)) int f102(int x) { return (x + 103) ^ (x >> 3); }
__attribute__((noinline)) int f103(int x) { return (x + 104) ^ (x >> 3); }
__attribute__((noinline)) int f104(int x) { return (x + 105) ^ (x >> 3); }
__attribute__((noinline)) int f105(int x) { return (x + 106) ^ (x >> 3); }
__attribute__((noinline)) int f106(int x) { return (x + 107) ^ (x >> 3); }
__attribute__((noinline)) int f107(int x) { return (x + 108) ^ (x >> 3); }
__attribute__((noinline)) int f108(int x) { return (x + 109) ^ (x >> 3); }
__attribute__((noinline)) int f109(int x) { return (x + 110) ^ (x >> 3); }
__attribute__((noinline)) int f110(int x) { return (x + 111) ^ (x >> 3); }
__attribute__((noinline)) int f111(int x) { return (x + 112) ^ (x >> 3); }
__attribute__((noinline)) int f112(int x) { return (x + 113) ^ (x >> 3); }
__attribute__((noinline)) int f113(int x) { return (x + 114) ^ (x >> 3); }
__attribute__((noinline)) int f114(int x) { return (x + 115) ^ (x >> 3); }
__attribute__((noinline)) int f115(int x) { return (x + 116) ^ (x >> 3); }
__attribute__((noinline)) int f116(int x) { return (x + 117) ^ (x >> 3); }
__attribute__((noinline)) int f117(int x) { return (x + 118) ^ (x >> 3); }
__attribute__((noinline)) int f118(int x) { return (x + 119) ^ (x >> 3); }
__attribute__((noinline)) int f119(int x) { return (x + 120) ^ (x >> 3); }
__attribute__((noinline)) int f120(int x) { return (x + 121) ^ (x >> 3); }
__attribute__((noinline)) int f121(int x) { return (x + 122) ^ (x >> 3); }
__attribute__((noinline)) int f122(int x) { return (x + 123) ^ (x >> 3); }
__attribute__((noinline)) int f123(int x) { return (x + 124) ^ (x >> 3); }
__attribute__((noinline)) int f124(int x) { return (x + 125) ^ (x >> 3); }
__attribute__((noinline)) int f125(int x) { return (x + 126) ^ (x >> 3); }
__attribute__((noinline)) int f126(int x) { return (x + 127) ^ (x >> 3); }
__attribute__((noinline)) int f127(int x) { return (x + 128) ^ (x >> 3); }
__attribute__((noinline)) int f128(int x) { return (x + 129) ^ (x >> 3); }
__attribute__((noinline)) int f129(int x) { return (x + 130) ^ (x >> 3); }
__attribute__((noinline)) int f130(int x) { return (x + 131) ^ (x >> 3); }
__attribute__((noinline)) int f131(int x) { return (x + 132) ^ (x >> 3); }
__attribute__((noinline)) int f132(int x) { return (x + 133) ^ (x >> 3); }
__attribute__((noinline)) int f133(int x) { return (x + 134) ^ (x >> 3); }
__attribute__((noinline)) int f134(int x) { return (x + 135) ^ (x >> 3); }
__attribute__((noinline)) int f135(int x) { return (x + 136) ^ (x >> 3); }
__attribute__((noinline)) int f136(int x) { return (x + 137) ^ (x >> 3); }
__attribute__((noinline)) int f137(int x) { return (x + 138) ^ (x >> 3); }
__attribute__((noinline)) int f138(int x) { return (x + 139) ^ (x >> 3); }
__attribute__((noinline)) int f139(int x) { return (x + 140) ^ (x >> 3); }
__attribute__((noinline)) int f140(int x) { return (x + 141) ^ (x >> 3); }
__attribute__((noinline)) int f141(int x) { return (x + 142) ^ (x >> 3); }
__attribute__((noinline)) int f142(int x) { return (x + 143) ^ (x >> 3); }
__attribute__((noinline)) int f143(int x) { return (x + 144) ^ (x >> 3); }
__attribute__((noinline)) int f144(int x) { return (x + 145) ^ (x >> 3); }
__attribute__((noinline)) int f145(int x) { return (x + 146) ^ (x >> 3); }
__attribute__((noinline)) int f146(int x) { return (x + 147) ^ (x >> 3); }
__attribute__((noinline)) int f147(int x) { return (x + 148) ^ (x >> 3); }
__attribute__((noinline)) int f148(int x) { return (x + 149) ^ (x >> 3); }
__attribute__((noinline)) int f149(int x) { return (x + 150) ^ (x >> 3); }
__attribute__((noinline)) int f150(int x) { return (x + 151) ^ (x >> 3); }
__attribute__((noinline)) int f151(int x) { return (x + 152) ^ (x >> 3); }
__attribute__((noinline)) int f152(int x) { return (x + 153) ^ (x >> 3); }
__attribute__((noinline)) int f153(int x) { return (x + 154) ^ (x >> 3); }
__attribute__((noinline)) int f154(int x) { return (x + 155) ^ (x >> 3); }
__attribute__((noinline)) int f155(int x) { return (x + 156) ^ (x >> 3); }
__attribute__((noinline)) int f156(int x) { return (x + 157) ^ (x >> 3); }
__attribute__((noinline)) int f157(int x) { return (x + 158) ^ (x >> 3); }
__attribute__((noinline)) int f158(int x) { return (x + 159) ^ (x >> 3); }
__attribute__((noinline)) int f159(int x) { return (x + 160) ^ (x >> 3); }
__attribute__((noinline)) int f160(int x) { return (x + 161) ^ (x >> 3); }
__attribute__((noinline)) int f161(int x) { return (x + 162) ^ (x >> 3); }
__attribute__((noinline)) int f162(int x) { return (x + 163) ^ (x >> 3); }
__attribute__((noinline)) int f163(int x) { return (x + 164) ^ (x >> 3); }
__attribute__((noinline)) int f164(int x) { return (x + 165) ^ (x >> 3); }
__attribute__((noinline)) int f165(int x) { return (x + 166) ^ (x >> 3); }
__attribute__((noinline)) int f166(int x) { return (x + 167) ^ (x >> 3); }
__attribute__((noinline)) int f167(int x) { return (x + 168) ^ (x >> 3); }
__attribute__((noinline)) int f168(int x) { return (x + 169) ^ (x >> 3); }
__attribute__((noinline)) int f169(int x) { return (x + 170) ^ (x >> 3); }
__attribute__((noinline)) int f170(int x) { return (x + 171) ^ (x >> 3); }
__attribute__((noinline)) int f171(int x) { return (x + 172) ^ (x >> 3); }
__attribute__((noinline)) int f172(int x) { return (x + 173) ^ (x >> 3); }
__attribute__((noinline)) int f173(int x) { return (x + 174) ^ (x >> 3); }
__attribute__((noinline)) int f174(int x) { return (x + 175) ^ (x >> 3); }
__attribute__((noinline)) int f175(int x) { return (x + 176) ^ (x >> 3); }
__attribute__((noinline)) int f176(int x) { return (x + 177) ^ (x >> 3); }
__attribute__((noinline)) int f177(int x) { return (x + 178) ^ (x >> 3); }
__attribute__((noinline)) int f178(int x) { return (x + 179) ^ (x >> 3); }
__attribute__((noinline)) int f179(int x) { return (x + 180) ^ (x >> 3); }
__attribute__((noinline)) int f180(int x) { return (x + 181) ^ (x >> 3); }
__attribute__((noinline)) int f181(int x) { return (x + 182) ^ (x >> 3); }
__attribute__((noinline)) int f182(int x) { return (x + 183) ^ (x >> 3); }
__attribute__((noinline)) int f183(int x) { return (x + 184) ^ (x >> 3); }
__attribute__((noinline)) int f184(int x) { return (x + 185) ^ (x >> 3); }
__attribute__((noinline)) int f185(int x) { return (x + 186) ^ (x >> 3); }
__attribute__((noinline)) int f186(int x) { return (x + 187) ^ (x >> 3); }
__attribute__((noinline)) int f187(int x) { return (x + 188) ^ (x >> 3); }
__attribute__((noinline)) int f188(int x) { return (x + 189) ^ (x >> 3); }
__attribute__((noinline)) int f189(int x) { return (x + 190) ^ (x >> 3); }
__attribute__((noinline)) int f190(int x) { return (x + 191) ^ (x >> 3); }
__attribute__((noinline)) int f191(int x) { return (x + 192) ^ (x >> 3); }
__attribute__((noinline)) int f192(int x) { return (x + 193) ^ (x >> 3); }
__attribute__((noinline)) int f193(int x) { return (x + 194) ^ (x >> 3); }
__attribute__((noinline)) int f194(int x) { return (x + 195) ^ (x >> 3); }
__attribute__((noinline)) int f195(int x) { return (x + 196) ^ (x >> 3); }
__attribute__((noinline)) int f196(int x) { return (x + 197) ^ (x >> 3); }
__attribute__((noinline)) int f197(int x) { return (x + 198) ^ (x >> 3); }
__attribute__((noinline)) int f198(int x) { return (x + 199) ^ (x >> 3); }
__attribute__((noinline)) int f199(int x) { return (x + 200) ^ (x >> 3); }
__attribute__((noinline)) int f200(int x) { return (x + 201) ^ (x >> 3); }
__attribute__((noinline)) int f201(int x) { return (x + 202) ^ (x >> 3); }
__attribute__((noinline)) int f202(int x) { return (x + 203) ^ (x >> 3); }
__attribute__((noinline)) int f203(int x) { return (x + 204) ^ (x >> 3); }
__attribute__((noinline)) int f204(int x) { return (x + 205) ^ (x >> 3); }
__attribute__((noinline)) int f205(int x) { return (x + 206) ^ (x >> 3); }
__attribute__((noinline)) int f206(int x) { return (x + 207) ^ (x >> 3); }
__attribute__((noinline)) int f207(int x) { return (x + 208) ^ (x >> 3); }
__attribute__((noinline)) int f208(int x) { return (x + 209) ^ (x >> 3); }
__attribute__((noinline)) int f209(int x) { return (x + 210) ^ (x >> 3); }
__attribute__((noinline)) int f210(int x) { return (x + 211) ^ (x >> 3); }
__attribute__((noinline)) int f211(int x) { return (x + 212) ^ (x >> 3); }
__attribute__((noinline)) int f212(int x) { return (x + 213) ^ (x >> 3); }
__attribute__((noinline)) int f213(int x) { return (x + 214) ^ (x >> 3); }
__attribute__((noinline)) int f214(int x) { return (x + 215) ^ (x >> 3); }
__attribute__((noinline)) int f215(int x) { return (x + 216) ^ (x >> 3); }
__attribute__((noinline)) int f216(int x) { return (x + 217) ^ (x >> 3); }
__attribute__((noinline)) int f217(int x) { return (x + 218) ^ (x >> 3); }
__attribute__((noinline)) int f218(int x) { return (x + 219) ^ (x >> 3); }
__attribute__((noinline)) int f219(int x) { return (x + 220) ^ (x >> 3); }
__attribute__((noinline)) int f220(int x) { return (x + 221) ^ (x >> 3); }
__attribute__((noinline)) int f221(int x) { return (x + 222) ^ (x >> 3); }
__attribute__((noinline)) int f222(int x) { return (x + 223) ^ (x >> 3); }
__attribute__((noinline)) int f223(int x) { return (x + 224) ^ (x >> 3); }
__attribute__((noinline)) int f224(int x) { return (x + 225) ^ (x >> 3); }
__attribute__((noinline)) int f225(int x) { return (x + 226) ^ (x >> 3); }
__attribute__((noinline)) int f226(int x) { return (x + 227) ^ (x >> 3); }
__attribute__((noinline)) int f227(int x) { return (x + 228) ^ (x >> 3); }
__attribute__((noinline)) int f228(int x) { return (x + 229) ^ (x >> 3); }
__attribute__((noinline)) int f229(int x) { return (x + 230) ^ (x >> 3); }
__attribute__((noinline)) int f230(int x) { return (x + 231) ^ (x >> 3); }
__attribute__((noinline)) int f231(int x) { return (x + 232) ^ (x >> 3); }
__attribute__((noinline)) int f232(int x) { return (x + 233) ^ (x >> 3); }
__attribute__((noinline)) int f233(int x) { return (x + 234) ^ (x >> 3); }
__attribute__((noinline)) int f234(int x) { return (x + 235) ^ (x >> 3); }
__attribute__((noinline)) int f235(int x) { return (x + 236) ^ (x >> 3); }
__attribute__((noinline)) int f236(int x) { return (x + 237) ^ (x >> 3); }
__attribute__((noinline)) int f237(int x) { return (x + 238) ^ (x >> 3); }
__attribute__((noinline)) int f238(int x) { return (x + 239) ^ (x >> 3); }
__attribute__((noinline)) int f239(int x) { return (x + 240) ^ (x >> 3); }
__attribute__((noinline)) int f240(int x) { return (x + 241) ^ (x >> 3); }
__attribute__((noinline)) int f241(int x) { return (x + 242) ^ (x >> 3); }
__attribute__((noinline)) int f242(int x) { return (x + 243) ^ (x >> 3); }
__attribute__((noinline)) int f243(int x) { return (x + 244) ^ (x >> 3); }
__attribute__((noinline)) int f244(int x) { return (x + 245) ^ (x >> 3); }
__attribute__((noinline)) int f245(int x) { return (x + 246) ^ (x >> 3); }
__attribute__((noinline)) int f246(int x) { return (x + 247) ^ (x >> 3); }
__attribute__((noinline)) int f247(int x) { return (x + 248) ^ (x >> 3); }
__attribute__((noinline)) int f248(int x) { return (x + 249) ^ (x >> 3); }
__attribute__((noinline)) int f249(int x) { return (x + 250) ^ (x >> 3); }
__attribute__((noinline)) int f250(int x) { return (x + 251) ^ (x >> 3); }
__attribute__((noinline)) int f251(int x) { return (x + 252) ^ (x >> 3); }
__attribute__((noinline)) int f252(int x) { return (x + 253) ^ (x >> 3); }
__attribute__((noinline)) int f253(int x) { return (x + 254) ^ (x >> 3); }
__attribute__((noinline)) int f254(int x) { return (x + 255) ^ (x >> 3); }
__attribute__((noinline)) int f255(int x) { return (x + 256) ^ (x >> 3); }
__attribute__((noinline)) int f256(int x) { return (x + 257) ^ (x >> 3); }
__attribute__((noinline)) int f257(int x) { return (x + 258) ^ (x >> 3); }
__attribute__((noinline)) int f258(int x) { return (x + 259) ^ (x >> 3); }
__attribute__((noinline)) int f259(int x) { return (x + 260) ^ (x >> 3); }
__attribute__((noinline)) int f260(int x) { return (x + 261) ^ (x >> 3); }
__attribute__((noinline)) int f261(int x) { return (x + 262) ^ (x >> 3); }
__attribute__((noinline)) int f262(int x) { return (x + 263) ^ (x >> 3); }
__attribute__((noinline)) int f263(int x) { return (x + 264) ^ (x >> 3); }
__attribute__((noinline)) int f264(int x) { return (x + 265) ^ (x >> 3); }
__attribute__((noinline)) int f265(int x) { return (x + 266) ^ (x >> 3); }
__attribute__((noinline)) int f266(int x) { return (x + 267) ^ (x >> 3); }
__attribute__((noinline)) int f267(int x) { return (x + 268) ^ (x >> 3); }
__attribute__((noinline)) int f268(int x) { return (x + 269) ^ (x >> 3); }
__attribute__((noinline)) int f269(int x) { return (x + 270) ^ (x >> 3); }
__attribute__((noinline)) int f270(int x) { return (x + 271) ^ (x >> 3); }
__attribute__((noinline)) int f271(int x) { return (x + 272) ^ (x >> 3); }
__attribute__((noinline)) int f272(int x) { return (x + 273) ^ (x >> 3); }
__attribute__((noinline)) int f273(int x) { return (x + 274) ^ (x >> 3); }
__attribute__((noinline)) int f274(int x) { return (x + 275) ^ (x >> 3); }
__attribute__((noinline)) int f275(int x) { return (x + 276) ^ (x >> 3); }
__attribute__((noinline)) int f276(int x) { return (x + 277) ^ (x >> 3); }
__attribute__((noinline)) int f277(int x) { return (x + 278) ^ (x >> 3); }
__attribute__((noinline)) int f278(int x) { return (x + 279) ^ (x >> 3); }
__attribute__((noinline)) int f279(int x) { return (x + 280) ^ (x >> 3); }
__attribute__((noinline)) int f280(int x) { return (x + 281) ^ (x >> 3); }
__attribute__((noinline)) int f281(int x) { return (x + 282) ^ (x >> 3); }
__attribute__((noinline)) int f282(int x) { return (x + 283) ^ (x >> 3); }
__attribute__((noinline)) int f283(int x) { return (x + 284) ^ (x >> 3); }
__attribute__((noinline)) int f284(int x) { return (x + 285) ^ (x >> 3); }
__attribute__((noinline)) int f285(int x) { return (x + 286) ^ (x >> 3); }
__attribute__((noinline)) int f286(int x) { return (x + 287) ^ (x >> 3); }
__attribute__((noinline)) int f287(int x) { return (x + 288) ^ (x >> 3); }
__attribute__((noinline)) int f288(int x) { return (x + 289) ^ (x >> 3); }
__attribute__((noinline)) int f289(int x) { return (x + 290) ^ (x >> 3); }
__attribute__((noinline)) int f290(int x) { return (x + 291) ^ (x >> 3); }
__attribute__((noinline)) int f291(int x) { return (x + 292) ^ (x >> 3); }
__attribute__((noinline)) int f292(int x) { return (x + 293) ^ (x >> 3); }
__attribute__((noinline)) int f293(int x) { return (x + 294) ^ (x >> 3); }
__attribute__((noinline)) int f294(int x) { return (x + 295) ^ (x >> 3); }
__attribute__((noinline)) int f295(int x) { return (x + 296) ^ (x >> 3); }
__attribute__((noinline)) int f296(int x) { return (x + 297) ^ (x >> 3); }
__attribute__((noinline)) int f297(int x) { return (x + 298) ^ (x >> 3); }
__attribute__((noinline)) int f298(int x) { return (x + 299) ^ (x >> 3); }
__attribute__((noinline)) int f299(int x) { return (x + 300) ^ (x >> 3); }
int main(void) {
    int s = 0;
    s += f0(s);
    s += f1(s);
    s += f2(s);
    s += f3(s);
    s += f4(s);
    s += f5(s);
    s += f6(s);
    s += f7(s);
    s += f8(s);
    s += f9(s);
    s += f10(s);
    s += f11(s);
    s += f12(s);
    s += f13(s);
    s += f14(s);
    s += f15(s);
    s += f16(s);
    s += f17(s);
    s += f18(s);
    s += f19(s);
    s += f20(s);
    s += f21(s);
    s += f22(s);
    s += f23(s);
    s += f24(s);
    s += f25(s);
    s += f26(s);
    s += f27(s);
    s += f28(s);
    s += f29(s);
    s += f30(s);
    s += f31(s);
    s += f32(s);
    s += f33(s);
    s += f34(s);
    s += f35(s);
    s += f36(s);
    s += f37(s);
    s += f38(s);
    s += f39(s);
    s += f40(s);
    s += f41(s);
    s += f42(s);
    s += f43(s);
    s += f44(s);
    s += f45(s);
    s += f46(s);
    s += f47(s);
    s += f48(s);
    s += f49(s);
    s += f50(s);
    s += f51(s);
    s += f52(s);
    s += f53(s);
    s += f54(s);
    s += f55(s);
    s += f56(s);
    s += f57(s);
    s += f58(s);
    s += f59(s);
    s += f60(s);
    s += f61(s);
    s += f62(s);
    s += f63(s);
    s += f64(s);
    s += f65(s);
    s += f66(s);
    s += f67(s);
    s += f68(s);
    s += f69(s);
    s += f70(s);
    s += f71(s);
    s += f72(s);
    s += f73(s);
    s += f74(s);
    s += f75(s);
    s += f76(s);
    s += f77(s);
    s += f78(s);
    s += f79(s);
    s += f80(s);
    s += f81(s);
    s += f82(s);
    s += f83(s);
    s += f84(s);
    s += f85(s);
    s += f86(s);
    s += f87(s);
    s += f88(s);
    s += f89(s);
    s += f90(s);
    s += f91(s);
    s += f92(s);
    s += f93(s);
    s += f94(s);
    s += f95(s);
    s += f96(s);
    s += f97(s);
    s += f98(s);
    s += f99(s);
    s += f100(s);
    s += f101(s);
    s += f102(s);
    s += f103(s);
    s += f104(s);
    s += f105(s);
    s += f106(s);
    s += f107(s);
    s += f108(s);
    s += f109(s);
    s += f110(s);
    s += f111(s);
    s += f112(s);
    s += f113(s);
    s += f114(s);
    s += f115(s);
    s += f116(s);
    s += f117(s);
    s += f118(s);
    s += f119(s);
    s += f120(s);
    s += f121(s);
    s += f122(s);
    s += f123(s);
    s += f124(s);
    s += f125(s);
    s += f126(s);
    s += f127(s);
    s += f128(s);
    s += f129(s);
    s += f130(s);
    s += f131(s);
    s += f132(s);
    s += f133(s);
    s += f134(s);
    s += f135(s);
    s += f136(s);
    s += f137(s);
    s += f138(s);
    s += f139(s);
    s += f140(s);
    s += f141(s);
    s += f142(s);
    s += f143(s);
    s += f144(s);
    s += f145(s);
    s += f146(s);
    s += f147(s);
    s += f148(s);
    s += f149(s);
    s += f150(s);
    s += f151(s);
    s += f152(s);
    s += f153(s);
    s += f154(s);
    s += f155(s);
    s += f156(s);
    s += f157(s);
    s += f158(s);
    s += f159(s);
    s += f160(s);
    s += f161(s);
    s += f162(s);
    s += f163(s);
    s += f164(s);
    s += f165(s);
    s += f166(s);
    s += f167(s);
    s += f168(s);
    s += f169(s);
    s += f170(s);
    s += f171(s);
    s += f172(s);
    s += f173(s);
    s += f174(s);
    s += f175(s);
    s += f176(s);
    s += f177(s);
    s += f178(s);
    s += f179(s);
    s += f180(s);
    s += f181(s);
    s += f182(s);
    s += f183(s);
    s += f184(s);
    s += f185(s);
    s += f186(s);
    s += f187(s);
    s += f188(s);
    s += f189(s);
    s += f190(s);
    s += f191(s);
    s += f192(s);
    s += f193(s);
    s += f194(s);
    s += f195(s);
    s += f196(s);
    s += f197(s);
    s += f198(s);
    s += f199(s);
    s += f200(s);
    s += f201(s);
    s += f202(s);
    s += f203(s);
    s += f204(s);
    s += f205(s);
    s += f206(s);
    s += f207(s);
    s += f208(s);
    s += f209(s);
    s += f210(s);
    s += f211(s);
    s += f212(s);
    s += f213(s);
    s += f214(s);
    s += f215(s);
    s += f216(s);
    s += f217(s);
    s += f218(s);
    s += f219(s);
    s += f220(s);
    s += f221(s);
    s += f222(s);
    s += f223(s);
    s += f224(s);
    s += f225(s);
    s += f226(s);
    s += f227(s);
    s += f228(s);
    s += f229(s);
    s += f230(s);
    s += f231(s);
    s += f232(s);
    s += f233(s);
    s += f234(s);
    s += f235(s);
    s += f236(s);
    s += f237(s);
    s += f238(s);
    s += f239(s);
    s += f240(s);
    s += f241(s);
    s += f242(s);
    s += f243(s);
    s += f244(s);
    s += f245(s);
    s += f246(s);
    s += f247(s);
    s += f248(s);
    s += f249(s);
    s += f250(s);
    s += f251(s);
    s += f252(s);
    s += f253(s);
    s += f254(s);
    s += f255(s);
    s += f256(s);
    s += f257(s);
    s += f258(s);
    s += f259(s);
    s += f260(s);
    s += f261(s);
    s += f262(s);
    s += f263(s);
    s += f264(s);
    s += f265(s);
    s += f266(s);
    s += f267(s);
    s += f268(s);
    s += f269(s);
    s += f270(s);
    s += f271(s);
    s += f272(s);
    s += f273(s);
    s += f274(s);
    s += f275(s);
    s += f276(s);
    s += f277(s);
    s += f278(s);
    s += f279(s);
    s += f280(s);
    s += f281(s);
    s += f282(s);
    s += f283(s);
    s += f284(s);
    s += f285(s);
    s += f286(s);
    s += f287(s);
    s += f288(s);
    s += f289(s);
    s += f290(s);
    s += f291(s);
    s += f292(s);
    s += f293(s);
    s += f294(s);
    s += f295(s);
    s += f296(s);
    s += f297(s);
    s += f298(s);
    s += f299(s);
    return s == 0x7fffffff ? 1 : 0;
}
