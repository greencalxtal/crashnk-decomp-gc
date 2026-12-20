// CRI MPS/GC bitstream decoder (.text 0x801C1CBC..0x801C5EEC), the middle
// of the three sibling decoders in the CRI middleware block
// 0x801AF290..0x801E6100 (docs/CENSUS.md; fn_801BD824 precedes it and
// fn_801C5EEC follows it, selected by the same setup code). Flags:
// cflags_engine in configure.py (GC/2.7).
//
// The first argument is the bit-reader state:
//   +0x00  current 32-bit word, bits consumed so far left-shifted out
//   +0x04  next 32-bit word
//   +0x08  bits already consumed from the current word
//   +0x0c  pointer to the following words
//   +0x10  word table for the opcode-32..39 preamble
//   +0x14/+0x18/+0x1c/+0x20/+0x24/+0x28  halfword tables for the
//          opcodes 0..7 preambles
//   +0x2c  byte cursor the tokens read their index bytes from (the
//          advance is local to this call; the pointer is not stored back)
//   +0x30  halfword table for the leading nibble decode
//   +0x34  float table the emitted coefficients scale
//   +0x1e8 if 4, return right after the leading decode
// The second argument is the decode context:
//   +0x00/+0x04/+0x08/+0x0c  preamble results (cursor offset, value,
//          sign flag, bits to consume) for the opcodes with a preamble
//   +0x10  zeroed on entry, compared against +0x14 on exit
//   +0x14  index of the last emitted coefficient; negated on exit when
//          it differs from +0x10, and returned
//   +0x1c  float coefficient output
//   +0x20  byte table indexed by the coefficient index
//   +0x24  scale the emitted values are built from
//   +0x28  accumulator the leading decode adds into (its new value
//          times 0.125f lands in output[0])
//   +0x2c  nibble table for the leading decode
//
// After the leading decode the loop peeks the top byte of the bit buffer
// and dispatches on it (retail jumptable_8022DC98). Most opcodes consume
// a fixed number of bits and emit one or two coefficients: each reads a
// signed byte index from the cursor, computes
//   scaled = (((scale * factor) * table[index]) >> 4 - 1) | 1
// (oddified, then negated for the opcodes whose sign bit is set) and
// stores floatTable[index] * (float)scaled into output[index]. The
// opcodes 128..191 consume 2 bits and finish the block; the other
// finishing opcodes (the ones that jump to the exit in retail) emit
// their coefficients first. Opcodes 0..7 and 32..39 first decode their
// parameters from the peeked bits (see the preamble comments), consume
// a variable number of bits, and emit a single coefficient scaled by
// the decoded value. Fields are reached through char* arithmetic
// because the struct layouts are not recovered.

extern "C" {
extern float lbl_801EBC40;
}

static inline int wordAt(const void* base, int off) {
    return *(const int*)((const char*)base + off);
}
static inline void setWord(void* base, int off, int value) {
    *(int*)((char*)base + off) = value;
}
static inline void* ptrAt(void* base, int off) {
    return *(void**)((char*)base + off);
}
static inline int halfAtByteOff(const void* table, int off) {
    return *(const short*)((const char*)table + off);
}

// Sign-extend the low `bits` of `value` (the PPC extrwi extraction the
// preambles use).
static inline int signExtend(unsigned int value, int bits) {
    unsigned int signBit = 1u << (bits - 1);
    int result = (int)(value & ((1u << bits) - 1u));
    if (value & signBit) {
        result -= 1 << bits;
    }
    return result;
}

struct BitReader {
    unsigned int left;
    unsigned int next;
    int bits;
    unsigned int* ptr;
};

// Consume k bits: shift the remaining bits of `left` out, pulling in
// `next` (and the following word) once a whole word is consumed.
static inline void refillBits(BitReader* reader, int k) {
    reader->bits += k;
    if (reader->bits >= 32) {
        reader->bits -= 32;
        reader->left = reader->next << (reader->bits & 31);
        reader->next = *reader->ptr++;
    } else {
        reader->left <<= (k & 31);
    }
}

// One fixed-parameter coefficient: index stored at ctx+0x14, value
// floatTable[index] * oddified-signed scaled product.
static inline void emitStatic(void* bs, void* ctx, int index, int factor, int negated) {
    int scaled;
    setWord(ctx, 0x14, index);
    scaled = wordAt(ctx, 0x24) * factor;
    scaled *= ((const unsigned char*)ptrAt(ctx, 0x20))[index];
    scaled = (scaled >> 4) - 1;
    scaled |= 1;
    if (negated) {
        scaled = -scaled;
    }
    ((float*)ptrAt(ctx, 0x1C))[index] = ((const float*)ptrAt(bs, 0x34))[index] * (float)scaled;
}

// The single-coefficient form the variable-bit opcodes use: the cursor
// first advances by the decoded offset at ctx+0x00, and the product is
// ((decodedValue << 1) * scale) * table[index], negated when the sign
// flag at ctx+0x08 is set.
static inline void emitDynamic(void* bs, void* ctx, unsigned char** cursor) {
    int index;
    int scaled;
    *cursor += wordAt(ctx, 0);
    index = (signed char)(*cursor)[1];
    *cursor += 1;
    setWord(ctx, 0x14, index);
    scaled = (wordAt(ctx, 4) << 1) * wordAt(ctx, 0x24);
    scaled *= ((const unsigned char*)ptrAt(ctx, 0x20))[index];
    scaled = (scaled >> 4) - 1;
    scaled |= 1;
    if (wordAt(ctx, 8) != 0) {
        scaled = -scaled;
    }
    ((float*)ptrAt(ctx, 0x1C))[index] = ((const float*)ptrAt(bs, 0x34))[index] * (float)scaled;
}

extern "C" int fn_801C1CBC(void* bs, void* ctx) {
    BitReader bits;
    unsigned char* cursor;
    unsigned int peekWord;
    int opcode;

    bits.bits = wordAt(bs, 8);
    bits.left = (unsigned int)wordAt(bs, 0);
    bits.next = (unsigned int)wordAt(bs, 4);
    bits.ptr = (unsigned int*)ptrAt(bs, 0xC);

    {
        // Leading decode: the nibble table byte at the top bits gives a
        // high nibble (extra value bits/count) and a low nibble (halfword
        // table index when the high nibble is set). The decoded delta is
        // added into the accumulator at ctx+0x28 and emitted as output[0].
        unsigned int peek16 = bits.left >> 16;
        unsigned char* nibbleTable;
        int code;
        int hi;
        int lo;
        int delta;
        int* accumulator;
        int total;

        if (bits.bits > 16) {
            peek16 |= bits.next >> ((48 - bits.bits) & 31);
        }
        nibbleTable = (unsigned char*)ptrAt(ctx, 0x2C);
        code = nibbleTable[peek16 >> 9];
        hi = code >> 4;
        lo = code & 15;
        delta = 0;
        if (hi != 0) {
            int half = halfAtByteOff(ptrAt(bs, 0x30), lo * 2);
            int mask = 1 << (hi - 1);
            total = (int)(peek16 & (unsigned int)half);
            total >>= (16 - (lo + hi)) & 31;
            if ((total & mask) == 0) {
                total += (mask << 1) - 1;
            }
            delta = total << 3;
        }
        refillBits(&bits, hi != 0 ? lo + hi : lo);
        accumulator = (int*)ptrAt(ctx, 0x28);
        total = *accumulator + delta;
        *accumulator = total;
        ((float*)ptrAt(ctx, 0x1C))[0] = (float)total * lbl_801EBC40;
        setWord(ctx, 0x10, 0);
        setWord(ctx, 0x14, 0);
        if (wordAt(bs, 0x1E8) == 4) {
            goto done;
        }
    }

    cursor = (unsigned char*)ptrAt(bs, 0x2C);

    for (;;) {
        if (bits.bits == 0) {
            peekWord = bits.left;
        } else {
            peekWord = bits.left | (bits.next >> (32 - bits.bits));
        }
        opcode = (int)(peekWord >> 24);
        if ((unsigned int)opcode > 255) {
            break;
        }
        switch (opcode) {
    case 8:
        emitStatic(bs, ctx, (signed char)*(cursor += 3), 4, 0);
        refillBits(&bits, 8);
        break;
    case 9:
        emitStatic(bs, ctx, (signed char)*(cursor += 3), 4, 1);
        refillBits(&bits, 8);
        break;
    case 10:
        emitStatic(bs, ctx, (signed char)*(cursor += 10), 2, 0);
        refillBits(&bits, 8);
        break;
    case 11:
        emitStatic(bs, ctx, (signed char)*(cursor += 10), 2, 1);
        refillBits(&bits, 8);
        break;
    case 12:
        emitStatic(bs, ctx, (signed char)*(cursor += 1), 8, 0);
        refillBits(&bits, 8);
        break;
    case 13:
        emitStatic(bs, ctx, (signed char)*(cursor += 1), 8, 1);
        refillBits(&bits, 8);
        break;
    case 14:
        emitStatic(bs, ctx, (signed char)*(cursor += 9), 2, 0);
        refillBits(&bits, 8);
        break;
    case 15:
        emitStatic(bs, ctx, (signed char)*(cursor += 9), 2, 1);
        refillBits(&bits, 8);
        break;
    case 16:
    case 17:
        emitStatic(bs, ctx, (signed char)*(cursor += 8), 2, 0);
        refillBits(&bits, 7);
        break;
    case 18:
    case 19:
        emitStatic(bs, ctx, (signed char)*(cursor += 8), 2, 1);
        refillBits(&bits, 7);
        break;
    case 20:
    case 21:
        emitStatic(bs, ctx, (signed char)*(cursor += 7), 2, 0);
        refillBits(&bits, 7);
        break;
    case 22:
    case 23:
        emitStatic(bs, ctx, (signed char)*(cursor += 7), 2, 1);
        refillBits(&bits, 7);
        break;
    case 24:
    case 25:
        emitStatic(bs, ctx, (signed char)*(cursor += 2), 4, 0);
        refillBits(&bits, 7);
        break;
    case 26:
    case 27:
        emitStatic(bs, ctx, (signed char)*(cursor += 2), 4, 1);
        refillBits(&bits, 7);
        break;
    case 28:
    case 29:
        emitStatic(bs, ctx, (signed char)*(cursor += 6), 2, 0);
        refillBits(&bits, 7);
        break;
    case 30:
    case 31:
        emitStatic(bs, ctx, (signed char)*(cursor += 6), 2, 1);
        refillBits(&bits, 7);
        break;
    case 40:
    case 41:
    case 43:
        emitStatic(bs, ctx, (signed char)*(cursor += 1), 6, 0);
        refillBits(&bits, 6);
        break;
    case 42:
        emitStatic(bs, ctx, (signed char)cursor[1], 6, 0);
        refillBits(&bits, 8);
        goto done;
    case 44:
    case 45:
    case 47:
        emitStatic(bs, ctx, (signed char)*(cursor += 1), 6, 1);
        refillBits(&bits, 6);
        break;
    case 46:
        emitStatic(bs, ctx, (signed char)cursor[1], 6, 1);
        refillBits(&bits, 8);
        goto done;
    case 48:
    case 49:
    case 51:
        emitStatic(bs, ctx, (signed char)*(cursor += 5), 2, 0);
        refillBits(&bits, 6);
        break;
    case 50:
        emitStatic(bs, ctx, (signed char)cursor[5], 2, 0);
        refillBits(&bits, 8);
        goto done;
    case 52:
    case 53:
    case 55:
        emitStatic(bs, ctx, (signed char)*(cursor += 5), 2, 1);
        refillBits(&bits, 6);
        break;
    case 54:
        emitStatic(bs, ctx, (signed char)cursor[5], 2, 1);
        refillBits(&bits, 8);
        goto done;
    case 56:
    case 57:
    case 59:
        emitStatic(bs, ctx, (signed char)*(cursor += 4), 2, 0);
        refillBits(&bits, 6);
        break;
    case 58:
        emitStatic(bs, ctx, (signed char)cursor[4], 2, 0);
        refillBits(&bits, 8);
        goto done;
    case 60:
    case 61:
    case 63:
        emitStatic(bs, ctx, (signed char)*(cursor += 4), 2, 1);
        refillBits(&bits, 6);
        break;
    case 62:
        emitStatic(bs, ctx, (signed char)cursor[4], 2, 1);
        refillBits(&bits, 8);
        goto done;
    case 64:
    case 65:
    case 66:
    case 67:
        emitStatic(bs, ctx, (signed char)*(cursor += 1), 4, 0);
        refillBits(&bits, 5);
        break;
    case 68:
    case 69:
        emitStatic(bs, ctx, (signed char)cursor[1], 4, 0);
        refillBits(&bits, 7);
        goto done;
    case 70:
        emitStatic(bs, ctx, (signed char)cursor[1], 4, 0);
        emitStatic(bs, ctx, (signed char)*(cursor += 2), 2, 0);
        refillBits(&bits, 8);
        break;
    case 71:
        emitStatic(bs, ctx, (signed char)cursor[1], 4, 0);
        emitStatic(bs, ctx, (signed char)*(cursor += 2), 2, 1);
        refillBits(&bits, 8);
        break;
    case 72:
    case 73:
    case 74:
    case 75:
        emitStatic(bs, ctx, (signed char)*(cursor += 1), 4, 1);
        refillBits(&bits, 5);
        break;
    case 76:
    case 77:
        emitStatic(bs, ctx, (signed char)cursor[1], 4, 1);
        refillBits(&bits, 7);
        goto done;
    case 78:
        emitStatic(bs, ctx, (signed char)cursor[1], 4, 1);
        emitStatic(bs, ctx, (signed char)*(cursor += 2), 2, 0);
        refillBits(&bits, 8);
        break;
    case 79:
        emitStatic(bs, ctx, (signed char)cursor[1], 4, 1);
        emitStatic(bs, ctx, (signed char)*(cursor += 2), 2, 1);
        refillBits(&bits, 8);
        break;
    case 80:
    case 81:
    case 82:
    case 83:
        emitStatic(bs, ctx, (signed char)*(cursor += 3), 2, 0);
        refillBits(&bits, 5);
        break;
    case 84:
    case 85:
        emitStatic(bs, ctx, (signed char)cursor[3], 2, 0);
        refillBits(&bits, 7);
        goto done;
    case 86:
        emitStatic(bs, ctx, (signed char)cursor[3], 2, 0);
        emitStatic(bs, ctx, (signed char)*(cursor += 4), 2, 0);
        refillBits(&bits, 8);
        break;
    case 87:
        emitStatic(bs, ctx, (signed char)cursor[3], 2, 0);
        emitStatic(bs, ctx, (signed char)*(cursor += 4), 2, 1);
        refillBits(&bits, 8);
        break;
    case 88:
    case 89:
    case 90:
    case 91:
        emitStatic(bs, ctx, (signed char)*(cursor += 3), 2, 1);
        refillBits(&bits, 5);
        break;
    case 92:
    case 93:
        emitStatic(bs, ctx, (signed char)cursor[3], 2, 1);
        refillBits(&bits, 7);
        goto done;
    case 94:
        emitStatic(bs, ctx, (signed char)cursor[3], 2, 1);
        emitStatic(bs, ctx, (signed char)*(cursor += 4), 2, 0);
        refillBits(&bits, 8);
        break;
    case 95:
        emitStatic(bs, ctx, (signed char)cursor[3], 2, 1);
        emitStatic(bs, ctx, (signed char)*(cursor += 4), 2, 1);
        refillBits(&bits, 8);
        break;
    case 96:
    case 97:
    case 98:
    case 99:
    case 100:
    case 101:
        emitStatic(bs, ctx, (signed char)*(cursor += 2), 2, 0);
        refillBits(&bits, 4);
        break;
    case 102:
        emitStatic(bs, ctx, (signed char)cursor[2], 2, 0);
        emitStatic(bs, ctx, (signed char)*(cursor += 4), 2, 0);
        refillBits(&bits, 8);
        break;
    case 103:
        emitStatic(bs, ctx, (signed char)cursor[2], 2, 0);
        emitStatic(bs, ctx, (signed char)*(cursor += 4), 2, 1);
        refillBits(&bits, 8);
        break;
    case 104:
    case 105:
    case 106:
    case 107:
        emitStatic(bs, ctx, (signed char)cursor[2], 2, 0);
        refillBits(&bits, 6);
        goto done;
    case 108:
    case 109:
        emitStatic(bs, ctx, (signed char)cursor[2], 2, 0);
        emitStatic(bs, ctx, (signed char)*(cursor += 3), 2, 0);
        refillBits(&bits, 7);
        break;
    case 110:
    case 111:
        emitStatic(bs, ctx, (signed char)cursor[2], 2, 0);
        emitStatic(bs, ctx, (signed char)*(cursor += 3), 2, 1);
        refillBits(&bits, 7);
        break;
    case 112:
    case 113:
    case 114:
    case 115:
    case 116:
    case 117:
        emitStatic(bs, ctx, (signed char)*(cursor += 2), 2, 1);
        refillBits(&bits, 4);
        break;
    case 118:
        emitStatic(bs, ctx, (signed char)cursor[2], 2, 1);
        emitStatic(bs, ctx, (signed char)*(cursor += 4), 2, 0);
        refillBits(&bits, 8);
        break;
    case 119:
        emitStatic(bs, ctx, (signed char)cursor[2], 2, 1);
        emitStatic(bs, ctx, (signed char)*(cursor += 4), 2, 1);
        refillBits(&bits, 8);
        break;
    case 120:
    case 121:
    case 122:
    case 123:
        emitStatic(bs, ctx, (signed char)cursor[2], 2, 1);
        refillBits(&bits, 6);
        goto done;
    case 124:
    case 125:
        emitStatic(bs, ctx, (signed char)cursor[2], 2, 1);
        emitStatic(bs, ctx, (signed char)*(cursor += 3), 2, 0);
        refillBits(&bits, 7);
        break;
    case 126:
    case 127:
        emitStatic(bs, ctx, (signed char)cursor[2], 2, 1);
        emitStatic(bs, ctx, (signed char)*(cursor += 3), 2, 1);
        refillBits(&bits, 7);
        break;
    case 128:
    case 129:
    case 130:
    case 131:
    case 132:
    case 133:
    case 134:
    case 135:
    case 136:
    case 137:
    case 138:
    case 139:
    case 140:
    case 141:
    case 142:
    case 143:
    case 144:
    case 145:
    case 146:
    case 147:
    case 148:
    case 149:
    case 150:
    case 151:
    case 152:
    case 153:
    case 154:
    case 155:
    case 156:
    case 157:
    case 158:
    case 159:
    case 160:
    case 161:
    case 162:
    case 163:
    case 164:
    case 165:
    case 166:
    case 167:
    case 168:
    case 169:
    case 170:
    case 171:
    case 172:
    case 173:
    case 174:
    case 175:
    case 176:
    case 177:
    case 178:
    case 179:
    case 180:
    case 181:
    case 182:
    case 183:
    case 184:
    case 185:
    case 186:
    case 187:
    case 188:
    case 189:
    case 190:
    case 191:
        refillBits(&bits, 2);
        goto done;
    case 192:
    case 193:
    case 194:
    case 195:
    case 196:
    case 197:
    case 198:
    case 199:
        emitStatic(bs, ctx, (signed char)*(cursor += 1), 2, 0);
        refillBits(&bits, 3);
        break;
    case 200:
        emitStatic(bs, ctx, (signed char)cursor[1], 2, 0);
        emitStatic(bs, ctx, (signed char)*(cursor += 2), 4, 0);
        refillBits(&bits, 8);
        break;
    case 201:
        emitStatic(bs, ctx, (signed char)cursor[1], 2, 0);
        emitStatic(bs, ctx, (signed char)*(cursor += 2), 4, 1);
        refillBits(&bits, 8);
        break;
    case 202:
        emitStatic(bs, ctx, (signed char)cursor[1], 2, 0);
        emitStatic(bs, ctx, (signed char)*(cursor += 4), 2, 0);
        refillBits(&bits, 8);
        break;
    case 203:
        emitStatic(bs, ctx, (signed char)cursor[1], 2, 0);
        emitStatic(bs, ctx, (signed char)*(cursor += 4), 2, 1);
        refillBits(&bits, 8);
        break;
    case 204:
    case 205:
        emitStatic(bs, ctx, (signed char)cursor[1], 2, 0);
        emitStatic(bs, ctx, (signed char)*(cursor += 3), 2, 0);
        refillBits(&bits, 7);
        break;
    case 206:
    case 207:
        emitStatic(bs, ctx, (signed char)cursor[1], 2, 0);
        emitStatic(bs, ctx, (signed char)*(cursor += 3), 2, 1);
        refillBits(&bits, 7);
        break;
    case 208:
    case 209:
    case 210:
    case 211:
    case 212:
    case 213:
    case 214:
    case 215:
        emitStatic(bs, ctx, (signed char)cursor[1], 2, 0);
        refillBits(&bits, 5);
        goto done;
    case 216:
    case 217:
    case 219:
        emitStatic(bs, ctx, (signed char)cursor[1], 2, 0);
        emitStatic(bs, ctx, (signed char)*(cursor += 2), 2, 0);
        refillBits(&bits, 6);
        break;
    case 218:
        emitStatic(bs, ctx, (signed char)cursor[1], 2, 0);
        emitStatic(bs, ctx, (signed char)cursor[2], 2, 0);
        refillBits(&bits, 8);
        goto done;
    case 220:
    case 221:
    case 223:
        emitStatic(bs, ctx, (signed char)cursor[1], 2, 0);
        emitStatic(bs, ctx, (signed char)*(cursor += 2), 2, 1);
        refillBits(&bits, 6);
        break;
    case 222:
        emitStatic(bs, ctx, (signed char)cursor[1], 2, 0);
        emitStatic(bs, ctx, (signed char)cursor[2], 2, 1);
        refillBits(&bits, 8);
        goto done;
    case 224:
    case 225:
    case 226:
    case 227:
    case 228:
    case 229:
    case 230:
    case 231:
        emitStatic(bs, ctx, (signed char)*(cursor += 1), 2, 1);
        refillBits(&bits, 3);
        break;
    case 232:
        emitStatic(bs, ctx, (signed char)cursor[1], 2, 1);
        emitStatic(bs, ctx, (signed char)*(cursor += 2), 4, 0);
        refillBits(&bits, 8);
        break;
    case 233:
        emitStatic(bs, ctx, (signed char)cursor[1], 2, 1);
        emitStatic(bs, ctx, (signed char)*(cursor += 2), 4, 1);
        refillBits(&bits, 8);
        break;
    case 234:
        emitStatic(bs, ctx, (signed char)cursor[1], 2, 1);
        emitStatic(bs, ctx, (signed char)*(cursor += 4), 2, 0);
        refillBits(&bits, 8);
        break;
    case 235:
        emitStatic(bs, ctx, (signed char)cursor[1], 2, 1);
        emitStatic(bs, ctx, (signed char)*(cursor += 4), 2, 1);
        refillBits(&bits, 8);
        break;
    case 236:
    case 237:
        emitStatic(bs, ctx, (signed char)cursor[1], 2, 1);
        emitStatic(bs, ctx, (signed char)*(cursor += 3), 2, 0);
        refillBits(&bits, 7);
        break;
    case 238:
    case 239:
        emitStatic(bs, ctx, (signed char)cursor[1], 2, 1);
        emitStatic(bs, ctx, (signed char)*(cursor += 3), 2, 1);
        refillBits(&bits, 7);
        break;
    case 240:
    case 241:
    case 242:
    case 243:
    case 244:
    case 245:
    case 246:
    case 247:
        emitStatic(bs, ctx, (signed char)cursor[1], 2, 1);
        refillBits(&bits, 5);
        goto done;
    case 248:
    case 249:
    case 251:
        emitStatic(bs, ctx, (signed char)cursor[1], 2, 1);
        emitStatic(bs, ctx, (signed char)*(cursor += 2), 2, 0);
        refillBits(&bits, 6);
        break;
    case 250:
        emitStatic(bs, ctx, (signed char)cursor[1], 2, 1);
        emitStatic(bs, ctx, (signed char)cursor[2], 2, 0);
        refillBits(&bits, 8);
        goto done;
    case 252:
    case 253:
    case 255:
        emitStatic(bs, ctx, (signed char)cursor[1], 2, 1);
        emitStatic(bs, ctx, (signed char)*(cursor += 2), 2, 1);
        refillBits(&bits, 6);
        break;
    case 254:
        emitStatic(bs, ctx, (signed char)cursor[1], 2, 1);
        emitStatic(bs, ctx, (signed char)cursor[2], 2, 1);
        refillBits(&bits, 8);
        goto done;

        case 0: {
            // Variable-length form: the low bits of the doubled peek
            // word select one of four halfword tables (bits consumed
            // 14..17); the chosen entry splits into a cursor offset
            // (low byte) and a value byte, and the field's low bit is
            // the sign flag.
            unsigned int w = peekWord << 1;
            int entry;
            int sign;
            if ((w >> 24) != 0) {
                unsigned int field = w >> 19;
                setWord(ctx, 0xC, 14);
                entry = halfAtByteOff(ptrAt(bs, 0x1C), (int)(field & ~1u));
                sign = (int)(field & 1u);
            } else if ((w & 0x800000u) != 0) {
                int field = signExtend(w >> 18, 5);
                setWord(ctx, 0xC, 15);
                entry = halfAtByteOff(ptrAt(bs, 0x20), field & ~1);
                sign = (int)((unsigned int)field & 1u);
            } else if ((w & 0x400000u) != 0) {
                int field = signExtend(w >> 17, 5);
                setWord(ctx, 0xC, 16);
                entry = halfAtByteOff(ptrAt(bs, 0x24), field & ~1);
                sign = (int)((unsigned int)field & 1u);
            } else {
                int field = signExtend(w >> 16, 5);
                setWord(ctx, 0xC, 17);
                entry = halfAtByteOff(ptrAt(bs, 0x28), field & ~1);
                sign = (int)((unsigned int)field & 1u);
            }
            setWord(ctx, 0, entry & 0xFF);
            setWord(ctx, 4, (signed char)(((unsigned int)entry >> 8) & 0xFF));
            setWord(ctx, 8, sign);
            refillBits(&bits, wordAt(ctx, 0xC));
            emitDynamic(bs, ctx, &cursor);
            break;
        }
        case 1: {
            // 13 bits: 11-bit table index at bits 20..30, sign bit 19.
            int entry;
            setWord(ctx, 0xC, 13);
            entry = halfAtByteOff(ptrAt(bs, 0x18), (int)(((peekWord >> 20) & 0x7FFu) << 1));
            setWord(ctx, 0, entry & 0xFF);
            setWord(ctx, 4, (signed char)(((unsigned int)entry >> 8) & 0xFF));
            setWord(ctx, 8, (peekWord >> 19) & 1u ? -1 : 0);
            refillBits(&bits, 13);
            emitDynamic(bs, ctx, &cursor);
            break;
        }
        case 2:
        case 3: {
            // 11 bits: 9-bit table index at bits 22..30, sign bit 21
            // (stored sign-extended, as retail's 1-bit extract does).
            int entry;
            setWord(ctx, 0xC, 11);
            entry = halfAtByteOff(ptrAt(bs, 0x14), (int)(((peekWord >> 22) & 0x1FFu) << 1));
            setWord(ctx, 0, entry & 0xFF);
            setWord(ctx, 4, (signed char)(((unsigned int)entry >> 8) & 0xFF));
            setWord(ctx, 8, (peekWord >> 21) & 1u ? -1 : 0);
            refillBits(&bits, 11);
            emitDynamic(bs, ctx, &cursor);
            break;
        }
        case 4:
        case 5:
        case 6:
        case 7: {
            // A 16-bit signed field at bits 6..21, shifted right by 2:
            // its high byte is the cursor offset, and when the low 7
            // bits are zero the value is extended by the next 8 stream
            // bits (8 more bits consumed, 0x1C instead of 0x14).
            int value = signExtend(peekWord >> 10, 16);
            int bitsToConsume = 0x14;
            value >>= 2;
            setWord(ctx, 0, (signed char)(((unsigned int)value >> 8) & 0xFF));
            if ((value & 0x7F) == 0) {
                bitsToConsume = 0x1C;
                value = ((signed char)value << 1) | signExtend((peekWord << 1) >> 5, 8);
            }
            setWord(ctx, 0xC, bitsToConsume);
            setWord(ctx, 8, value < 0 ? 1 : 0);
            setWord(ctx, 4, value < 0 ? -value : value);
            refillBits(&bits, bitsToConsume);
            emitDynamic(bs, ctx, &cursor);
            break;
        }
        case 32:
        case 33:
        case 34:
        case 35:
        case 36:
        case 37:
        case 38:
        case 39: {
            // A word-table entry (7-bit index from the doubled peek
            // word) whose low byte is the cursor offset. Offset 0x40
            // switches to the inline 16-bit signed field form of the
            // opcodes 4..7 case; otherwise the entry's top half is the
            // bit count, its middle byte the value, and the sign flag
            // is the stream bit just past the consumed field.
            unsigned int w = peekWord << 1;
            int entry = ((const int*)ptrAt(bs, 0x10))[(w >> 25) & 0x7Fu];
            int offset = entry & 0xFF;
            setWord(ctx, 0, offset);
            if (offset == 0x40) {
                int value = signExtend(w >> 11, 16);
                int bitsToConsume = 0x14;
                value >>= 2;
                setWord(ctx, 0, (signed char)(((unsigned int)value >> 8) & 0xFF));
                if ((value & 0x7F) == 0) {
                    bitsToConsume = 0x1C;
                    value = ((signed char)value << 1) | signExtend(w >> 5, 8);
                }
                setWord(ctx, 0xC, bitsToConsume);
                setWord(ctx, 8, value < 0 ? 1 : 0);
                setWord(ctx, 4, value < 0 ? -value : value);
            } else {
                int bitsToConsume = (int)((unsigned int)entry >> 16);
                setWord(ctx, 0xC, bitsToConsume);
                setWord(ctx, 4, (signed char)(((unsigned int)entry >> 8) & 0xFF));
                setWord(ctx, 8, (int)((w >> ((0x21u - (unsigned int)bitsToConsume) & 31u)) & 1u));
            }
            refillBits(&bits, wordAt(ctx, 0xC));
            emitDynamic(bs, ctx, &cursor);
            break;
        }

        }
    }

done:
    setWord(bs, 0, (int)bits.left);
    setWord(bs, 4, (int)bits.next);
    setWord(bs, 8, bits.bits);
    setWord(bs, 0xC, (int)(unsigned int*)bits.ptr);
    {
        int result = wordAt(ctx, 0x14);
        if (result != wordAt(ctx, 0x10)) {
            result = -result;
        }
        setWord(ctx, 0x14, result);
        return result;
    }
}
