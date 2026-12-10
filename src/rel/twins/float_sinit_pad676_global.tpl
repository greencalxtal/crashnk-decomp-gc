//@ pool: $s4 676
// float_sinit_pad676 where other functions of the TU read the pool
extern "C" int __float_min[];
extern "C" int __float_max[];
extern "C" int __float_epsilon[];
unsigned long ${pad}[169];
float ${epsilon} = *(float*)__float_epsilon;
float ${max} = *(float*)__float_max;
float ${min} = *(float*)__float_min;
