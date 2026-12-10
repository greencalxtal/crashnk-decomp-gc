//@ pool: $s4 16
// float_sinit_pad16 where other functions of the TU read the pool
extern "C" int __float_min[];
extern "C" int __float_max[];
extern "C" int __float_epsilon[];
unsigned long ${pad}[4];
float ${epsilon} = *(float*)__float_epsilon;
float ${max} = *(float*)__float_max;
float ${min} = *(float*)__float_min;
