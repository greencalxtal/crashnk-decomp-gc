//@ reference: fn_8001F09C
// lazy singleton: create the object through its meta slot on first call,
// register it in the class table, set its class index and finish building
// (the IG_SINGLETON shape of include/ig/ig_twins.h)
#include "ig/ig_twins.h"
IG_SINGLETON(${name}, ${s1}, ${s3})
