//
// NOTE(michiel): References:
// A PAINLESS GUIDE TO CRC ERROR DETECTION ALGORITHMS - Ross N. Williams
//     http://www.ross.net/crc/download/crc_v3.txt (http://www.ross.net/crc/crcpaper.html)
// Understanding and implementing CRC (Cyclic Redundancy Check) calculation
//     http://www.sunshine2k.de/articles/coding/crc/understanding_crc.html
// CRC32 Demystified - Michaelangel007
//     https://github.com/Michaelangel007/crc32?tab=readme-ov-file#table-lookup-crc
//
// Different CRC specifications:
//     https://reveng.sourceforge.io/crc-catalogue/
//

//
// NOTE(michiel): CRC Table generators based on supplied spec
//

func void crc8_table_generator(Crc8Spec *spec)
{
    b32 reflData = spec->flags & CrcSpecFlag_ReflectData;
    u8 polynomial = spec->polynomial;
    for (u32 index = 0; index < 256; ++index)
    {
        u8 crc = (u8)index;
        crc = reflData ? reverse_bits8(crc) : crc;
        for (u32 bit = 0; bit < 8; ++bit) {
            if ((s8)crc < 0) {
                crc = (u8)(crc << 1) ^ polynomial;
            } else {
                crc = (u8)(crc << 1);
            }
        }
        spec->table[index] = reflData ? reverse_bits8(crc) : crc;
    }
}

func void crc16_table_generator(Crc16Spec *spec)
{
    b32 reflData = spec->flags & CrcSpecFlag_ReflectData;
    u16 polynomial = spec->polynomial;
    for (u32 index = 0; index < 256; ++index)
    {
        u16 crc = (u16)index;
        crc = reflData ? reverse_bits16(crc) : (u16)(crc << 8);
        for (u32 bit = 0; bit < 8; ++bit) {
            if ((s16)crc < 0) {
                crc = (u16)(crc << 1) ^ polynomial;
            } else {
                crc = (u16)(crc << 1);
            }
        }
        spec->table[index] = reflData ? reverse_bits16(crc) : crc;
    }
}

func void crc32_table_generator(Crc32Spec *spec)
{
    b32 reflData = spec->flags & CrcSpecFlag_ReflectData;
    u32 polynomial = spec->polynomial;
    for (u32 index = 0; index < 256; ++index)
    {
        u32 crc = index;
        crc = reflData ? reverse_bits32(crc) : (crc << 24);
        for (u32 bit = 0; bit < 8; ++bit) {
            if ((s32)crc < 0) {
                crc = (crc << 1) ^ polynomial;
            } else {
                crc = (crc << 1);
            }
        }
        spec->table[index] = reflData ? reverse_bits32(crc) : crc;
    }
}

func void crc64_table_generator(Crc64Spec *spec)
{
    b32 reflData = spec->flags & CrcSpecFlag_ReflectData;
    u64 polynomial = spec->polynomial;
    for (u32 index = 0; index < 256; ++index)
    {
        u64 crc = index;
        crc = reflData ? reverse_bits64(crc) : (crc << 56);
        for (u32 bit = 0; bit < 8; ++bit) {
            if ((s64)crc < 0) {
                crc = (crc << 1) ^ polynomial;
            } else {
                crc = (crc << 1);
            }
        }
        spec->table[index] = reflData ? reverse_bits64(crc) : crc;
    }
}

//
// NOTE(michiel): CRC calculators for internal use, they are split out so they can be used as optimized loop
//

func u8   crc8_(umm count, u8 *data, u8 initial, u8 *table)
{
    u8 result = initial;
    while (count--) {
        u8 byte = *data++;
        result = table[result ^ byte];
    }
    return result;
}

func u16  crc16_lsb_(umm count, u8 *data, u16 initial, u16 *table)
{
    u16 result = initial;
    while (count--) {
        u16 byte = *data++;
        result = (result >> 8) ^ table[(result ^ byte) & 0xFF];
    }
    return result;
}

func u16  crc16_msb_(umm count, u8 *data, u16 initial, u16 *table)
{
    u16 result = initial;
    while (count--) {
        u16 byte = *data++;
        result = (u16)(result << 8) ^ table[((result >> 8) ^ byte) & 0xFF];
    }
    return result;
}

func u32  crc32_lsb_(umm count, u8 *data, u32 initial, u32 *table)
{
    u32 result = initial;
    while (count--) {
        u32 byte = *data++;
        result = (result >> 8) ^ table[(result ^ byte) & 0xFF];
    }
    return result;
}

func u32  crc32_msb_(umm count, u8 *data, u32 initial, u32 *table)
{
    u32 result = initial;
    while (count--) {
        u32 byte = *data++;
        result = (result << 8) ^ table[((result >> 24) ^ byte) & 0xFF];
    }
    return result;
}

func u64  crc64_lsb_(umm count, u8 *data, u64 initial, u64 *table)
{
    u64 result = initial;
    while (count--) {
        u64 byte = *data++;
        result = (result >> 8) ^ table[(result ^ byte) & 0xFF];
    }
    return result;
}

func u64  crc64_msb_(umm count, u8 *data, u64 initial, u64 *table)
{
    u64 result = initial;
    while (count--) {
        u64 byte = *data++;
        result = (result << 8) ^ table[((result >> 56) ^ byte) & 0xFF];
    }
    return result;
}

//
// NOTE(michiel): CRC Calculations with lazy table generation
//

func u8   crc8(umm count, void *data, Crc8Spec *spec)
{
    if (spec->table[0] == spec->table[1]) {
        crc8_table_generator(spec);
    }
    b32 reflectData = (spec->flags & CrcSpecFlag_ReflectData);
    b32 reflectOut  = (spec->flags & CrcSpecFlag_ReflectOut);
    reflectOut      = reflectData  ? !reflectOut : reflectOut;

    u8 initial = reflectData ? reverse_bits8(spec->initialValue) : spec->initialValue;
    u8 result  = crc8_(count, (u8 *)data, initial, spec->table);
    result     = reflectOut  ? reverse_bits8(result) : result;
    result    ^= spec->xorOut;
    return result;
}

func u16  crc16(umm count, void *data, Crc16Spec *spec)
{
    if (spec->table[0] == spec->table[1]) {
        crc16_table_generator(spec);
    }
    b32 reflectData = (spec->flags & CrcSpecFlag_ReflectData);
    b32 reflectOut  = (spec->flags & CrcSpecFlag_ReflectOut);
    reflectOut      = reflectData  ? !reflectOut : reflectOut;

    u16 initial = reflectData  ? reverse_bits16(spec->initialValue) : spec->initialValue;
    u16 result  = (reflectData ? crc16_lsb_ : crc16_msb_)(count, (u8 *)data, initial, spec->table);
    result      = reflectOut   ? reverse_bits16(result) : result;
    result     ^= spec->xorOut;
    return result;
}

func u32  crc32(umm count, void *data, Crc32Spec *spec)
{
    if (spec->table[0] == spec->table[1]) {
        crc32_table_generator(spec);
    }
    b32 reflectData = (spec->flags & CrcSpecFlag_ReflectData);
    b32 reflectOut  = (spec->flags & CrcSpecFlag_ReflectOut);
    reflectOut      = reflectData  ? !reflectOut : reflectOut;

    u32 initial = reflectData  ? reverse_bits32(spec->initialValue) : spec->initialValue;
    u32 result  = (reflectData ? crc32_lsb_ : crc32_msb_)(count, (u8 *)data, initial, spec->table);
    result      = reflectOut   ? reverse_bits32(result) : result;
    result     ^= spec->xorOut;
    return result;
}

func u64  crc64(umm count, void *data, Crc64Spec *spec)
{
    if (spec->table[0] == spec->table[1]) {
        crc64_table_generator(spec);
    }
    b32 reflectData = (spec->flags & CrcSpecFlag_ReflectData);
    b32 reflectOut  = (spec->flags & CrcSpecFlag_ReflectOut);
    reflectOut      = reflectData  ? !reflectOut : reflectOut;

    u64 initial = reflectData  ? reverse_bits64(spec->initialValue) : spec->initialValue;
    u64 result  = (reflectData ? crc64_lsb_ : crc64_msb_)(count, (u8 *)data, initial, spec->table);
    result      = reflectOut   ? reverse_bits64(result) : result;
    result     ^= spec->xorOut;
    return result;
}

//
// NOTE(michiel): Step-wise CRC calculation
// For a cleaner picture look at the crc8/crc16/crc32/crc64 functions above
//

func u8   crc8_begin(Crc8Spec *spec)
{
    if (spec->table[0] == spec->table[1]) {
        crc8_table_generator(spec);
    }
    u8 result = (spec->flags & CrcSpecFlag_ReflectData) ? reverse_bits8(spec->initialValue) : spec->initialValue;
    return result;
}

func u8   crc8_add(umm count, void *data, Crc8Spec *spec, u8 crcValue)
{
    crc_assert_msg(spec->table[0] != spec->table[1], "CRC table was not initialized");
    u8 result  = crc8_(count, (u8 *)data, crcValue, spec->table);
    return result;
}

func u8   crc8_end(Crc8Spec *spec, u8 crcValue)
{
    crc_assert_msg(spec->table[0] != spec->table[1], "CRC table was not initialized");
    b32 reflectOut  = (spec->flags & CrcSpecFlag_ReflectOut);
    reflectOut      = (spec->flags & CrcSpecFlag_ReflectData) ? !reflectOut : reflectOut;
    u8 result       = reflectOut ? reverse_bits8(crcValue) : crcValue;
    result         ^= spec->xorOut;
    return result;
}

func u16  crc16_begin(Crc16Spec *spec)
{
    if (spec->table[0] == spec->table[1]) {
        crc16_table_generator(spec);
    }
    u16 result = (spec->flags & CrcSpecFlag_ReflectData) ? reverse_bits16(spec->initialValue) : spec->initialValue;
    return result;
}

func u16  crc16_add(umm count, void *data, Crc16Spec *spec, u16 crcValue)
{
    crc_assert_msg(spec->table[0] != spec->table[1], "CRC table was not initialized");
    u16 result  = ((spec->flags & CrcSpecFlag_ReflectData) ? crc16_lsb_ : crc16_msb_)(count, (u8 *)data, crcValue, spec->table);
    return result;
}

func u16  crc16_end(Crc16Spec *spec, u16 crcValue)
{
    crc_assert_msg(spec->table[0] != spec->table[1], "CRC table was not initialized");
    b32 reflectOut  = (spec->flags & CrcSpecFlag_ReflectOut);
    reflectOut      = (spec->flags & CrcSpecFlag_ReflectData) ? !reflectOut : reflectOut;
    u16 result      = reflectOut ? reverse_bits16(crcValue) : crcValue;
    result         ^= spec->xorOut;
    return result;
}

func u32  crc32_begin(Crc32Spec *spec)
{
    if (spec->table[0] == spec->table[1]) {
        crc32_table_generator(spec);
    }
    u32 result = (spec->flags & CrcSpecFlag_ReflectData) ? reverse_bits32(spec->initialValue) : spec->initialValue;
    return result;
}

func u32  crc32_add(umm count, void *data, Crc32Spec *spec, u32 crcValue)
{
    crc_assert_msg(spec->table[0] != spec->table[1], "CRC table was not initialized");
    u32 result  = ((spec->flags & CrcSpecFlag_ReflectData) ? crc32_lsb_ : crc32_msb_)(count, (u8 *)data, crcValue, spec->table);
    return result;
}

func u32  crc32_end(Crc32Spec *spec, u32 crcValue)
{
    crc_assert_msg(spec->table[0] != spec->table[1], "CRC table was not initialized");
    b32 reflectOut  = (spec->flags & CrcSpecFlag_ReflectOut);
    reflectOut      = (spec->flags & CrcSpecFlag_ReflectData) ? !reflectOut : reflectOut;
    u32 result      = reflectOut   ? reverse_bits32(crcValue) : crcValue;
    result         ^= spec->xorOut;
    return result;
}

func u64  crc64_begin(Crc64Spec *spec)
{
    if (spec->table[0] == spec->table[1]) {
        crc64_table_generator(spec);
    }
    u64 result = (spec->flags & CrcSpecFlag_ReflectData) ? reverse_bits64(spec->initialValue) : spec->initialValue;
    return result;
}

func u64  crc64_add(umm count, void *data, Crc64Spec *spec, u64 crcValue)
{
    crc_assert_msg(spec->table[0] != spec->table[1], "CRC table was not initialized");
    u64 result  = ((spec->flags & CrcSpecFlag_ReflectData) ? crc64_lsb_ : crc64_msb_)(count, (u8 *)data, crcValue, spec->table);
    return result;
}

func u64  crc64_end(Crc64Spec *spec, u64 crcValue)
{
    crc_assert_msg(spec->table[0] != spec->table[1], "CRC table was not initialized");
    b32 reflectOut  = (spec->flags & CrcSpecFlag_ReflectOut);
    reflectOut      = (spec->flags & CrcSpecFlag_ReflectData) ? !reflectOut : reflectOut;
    u64 result      = reflectOut   ? reverse_bits64(crcValue) : crcValue;
    result         ^= spec->xorOut;
    return result;
}
