// forward_call for thunks whose callee reads no argument and whose symbols are
// declared void() elsewhere in the same unit. Assigned by hand in twins.txt.
extern "C" void ${s1}();
extern "C" void ${name}() {
    ${s1}();
}
