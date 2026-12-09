// REL unit .text 0x40A8..0x432C (memory pool table parser).
//
// Builds the 11-entry pool table lbl_1_data_C40 from the text blob at
// lbl_1_rodata_30: three sizes (KB, stored << 10) and one flag per entry.
// fn_1_4030/44EC then use the table to create the pools.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;
typedef signed long s32;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void* alloc(u32 size);   // vtable +0x1C
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void free(void* ptr);    // vtable +0x2C
};

// Objects built on the allocator: the allocator sits at offset 0 and the
// object frees itself through it.
struct AllocObj {
    Allocator* allocator;           // 0x00
};

struct Parser : AllocObj {
    u8 pad04[0x200];
    u32 field204;                   // 0x204
    u32 field208;                   // 0x208
};

struct Stream : AllocObj {
    u32 field04;                    // 0x04
    u32 field08;                    // 0x08
    u32 field0C;                    // 0x0C
    u32 field10;                    // 0x10
    u32 field14;                    // 0x14
};

struct Reader : AllocObj {
    void* field04;                  // 0x04
};

struct PoolArray {
    u8 pad00[0xC];
    void* items[1];                 // 0x0C
};

struct Manager {
    u8 pad00[0x54];
    PoolArray* field54;             // 0x54
};

struct PoolEntry {
    u8 kind;                        // 0x00
    u8 virt;                        // 0x01
    u16 pad02;                      // 0x02
    u32 size[3];                    // 0x04
};

extern Manager* lbl_1_bss_730;
extern PoolEntry lbl_1_data_C40[11];
extern const char lbl_1_rodata_30[];

extern "C" void* memcpy(void* dest, const void* src, u32 size);
extern "C" {
Allocator* fn_1_136A10(PoolArray* mgr, int index);
Parser* fn_1_178AA4(Parser* self, Allocator* allocator);
void fn_1_178AB8(AllocObj* self, int flags);
u8 fn_1_178AF4(Parser* parser, char* text, int size, Stream* stream);
Stream* fn_1_17927C(Stream* self, Allocator* allocator);
void fn_1_17929C(Stream* self, int flags);
Reader* fn_1_1795A0(Reader* self, Allocator* allocator, Stream* stream);
u8 fn_1_1796B4(Reader* self);
void fn_1_179630(Reader* self, int flags);
s32 fn_1_179780(Reader* self, int line, int column);
u8 fn_1_179CDC(Reader* self, int line, int column, int arg);

void fn_1_40A8(void* unused) {
    char* text;
    Allocator* allocator = fn_1_136A10(lbl_1_bss_730->field54, 2);
    text = (char*)allocator->alloc(294);
    memcpy(text, lbl_1_rodata_30, 294);
    Parser* parser = (Parser*)allocator->alloc(524);
    if (parser != 0) {
        parser = fn_1_178AA4(parser, allocator);
    }
    Stream* stream = (Stream*)allocator->alloc(24);
    if (stream != 0) {
        stream = fn_1_17927C(stream, allocator);
    }
    if (fn_1_178AF4(parser, text, 294, stream) == 0) {
        fn_1_17929C(stream, -1);
        stream->allocator->free(stream);
        fn_1_178AB8(parser, -1);
        parser->allocator->free(parser);
        allocator->free(text);
    } else {
        fn_1_178AB8(parser, -1);
        parser->allocator->free(parser);
        allocator->free(text);
        Reader* reader = (Reader*)allocator->alloc(8);
        if (reader != 0) {
            reader = fn_1_1795A0(reader, allocator, stream);
        }
        if (fn_1_1796B4(reader) == 0) {
            fn_1_179630(reader, -1);
            reader->allocator->free(reader);
        } else {
            for (s32 i = 0; i < 11; i++) {
                PoolEntry* entry = &lbl_1_data_C40[i];
                s32 j;
                for (j = 0; j < 3; j++) {
                    entry->size[j] = fn_1_179780(reader, i + 1, j) << 10;
                }
                entry->virt = fn_1_179CDC(reader, i + 1, j, 0);
            }
            fn_1_179630(reader, -1);
            reader->allocator->free(reader);
        }
    }
}
}
