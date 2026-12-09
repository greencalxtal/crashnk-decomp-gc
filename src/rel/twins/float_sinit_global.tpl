//@ pool: $s4 0
// float_sinit where other functions of the TU read the floats: globals pool
// like the statics of rel/float_statics.h, and give those readers a symbol
extern "C" int __float_min[];
extern "C" int __float_max[];
extern "C" int __float_epsilon[];
float ${epsilon} = *(float*)__float_epsilon;
float ${max} = *(float*)__float_max;
float ${min} = *(float*)__float_min;
