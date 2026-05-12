// vector add machine program
VLD V0, R0, 0   // load data from memory to vector reg
VLD V1, R0, 16
VLD V2, R0, 32
VLD V3, R0, 48
VADD V4, V0, V1 // vector add
VADD V3, V2, V3 // in-place vector add
VST V3, R0, 64 // store vadd results
VST V4, R0, 80
HALT
