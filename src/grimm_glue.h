#define func       static
#define global     static

typedef uint8_t    u8;
typedef uint16_t   u16;
typedef uint32_t   u32;
typedef uint64_t   u64;

typedef int8_t     s8;
typedef int16_t    s16;
typedef int32_t    s32;
typedef int64_t    s64;

typedef int32_t    b32;

typedef size_t     umm;

#define flag8(x)   u8
#define flag16(x)  u16
#define flag32(x)  u32
#define flag64(x)  u64

#define crc_assert(x)           do { if (!(x)) { (void)(*(volatile int *)0 = 0); } } while (0)
#define crc_assert_msg(x, m)    crc_assert(x)

func u16
byte_swap16(u16 be)
{
    u16 result = ((u16)((be & 0x00FF) << 8) | ((be & 0xFF00) >> 8));
    return result;
}

func u32
byte_swap32(u32 be)
{
    u32 result = (((be & 0x000000FF) << 24) | ((be & 0x0000FF00) <<  8) |
                  ((be & 0x00FF0000) >>  8) | ((be & 0xFF000000) >> 24));
    return result;
}

func u64
byte_swap64(u64 be)
{
    u64 result = (((be & 0x00000000000000FF) << 56) | ((be & 0x000000000000FF00) << 40) |
                  ((be & 0x0000000000FF0000) << 24) | ((be & 0x00000000FF000000) <<  8) |
                  ((be & 0x000000FF00000000) >>  8) | ((be & 0x0000FF0000000000) >> 24) |
                  ((be & 0x00FF000000000000) >> 40) | ((be & 0xFF00000000000000) >> 56));
    return result;
}

func u8
reverse_bits8(u8 b)
{
    u8 result = b;
    result = ((result >> 1) & 0x55) | (u8)((result & 0x55) << 1);
    result = ((result >> 2) & 0x33) | (u8)((result & 0x33) << 2);
    return (result >> 4) | (u8)(result << 4);
}

func u16
reverse_bits16(u16 b)
{
    // NOTE(michiel): Use byte_swap function so the compiler hopefully generates a bswap instruction
    u16 result = byte_swap16(b);
    result = ((result >> 1) & 0x5555) | (u16)((result & 0x5555) << 1);
    result = ((result >> 2) & 0x3333) | (u16)((result & 0x3333) << 2);
    result = ((result >> 4) & 0x0F0F) | (u16)((result & 0x0F0F) << 4);
    return result;
}

func u32
reverse_bits32(u32 b)
{
    // NOTE(michiel): Use byte_swap function so the compiler hopefully generates a bswap instruction
    u32 result = byte_swap32(b);
    result = ((result >> 1) & 0x55555555) | ((result & 0x55555555) << 1);
    result = ((result >> 2) & 0x33333333) | ((result & 0x33333333) << 2);
    result = ((result >> 4) & 0x0F0F0F0F) | ((result & 0x0F0F0F0F) << 4);
    return result;
}

func u64
reverse_bits64(u64 b)
{
    // NOTE(michiel): Use byte_swap function so the compiler hopefully generates a bswap instruction
    u64 result = byte_swap64(b);
    result = ((result >>  1) & 0x5555555555555555) | ((result & 0x5555555555555555) <<  1);
    result = ((result >>  2) & 0x3333333333333333) | ((result & 0x3333333333333333) <<  2);
    result = ((result >>  4) & 0x0F0F0F0F0F0F0F0F) | ((result & 0x0F0F0F0F0F0F0F0F) <<  4);
    return result;
}
