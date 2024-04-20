enum CrcSpecFlag
{
    CrcSpecFlag_ReflectData = 1 << 0,
    CrcSpecFlag_ReflectOut  = 1 << 1,
};

struct Crc8Spec
{
    flag8(CrcSpecFlag) flags;
    u8 initialValue;
    u8 polynomial;
    u8 xorOut;
    u8 table[256];
};

struct Crc16Spec
{
    flag16(CrcSpecFlag) flags;
    u16 initialValue;
    u16 polynomial;
    u16 xorOut;
    u16 table[256];
};

struct Crc32Spec
{
    flag32(CrcSpecFlag) flags;
    u32 initialValue;
    u32 polynomial;
    u32 xorOut;
    u32 table[256];
};

struct Crc64Spec
{
    flag64(CrcSpecFlag) flags;
    u64 initialValue;
    u64 polynomial;
    u64 xorOut;
    u64 table[256];
};

global Crc8Spec  gCrc8DvbS2Spec      = { 0, 0, 0xD5, 0 };                                        // Check = 0xBC
global Crc16Spec gCrc16RielloSpec    = { CrcSpecFlag_ReflectData|CrcSpecFlag_ReflectOut, 0xB2AA, 0x1021, 0 }; // Check = 0x63D0
global Crc32Spec gCrc32QSpec         = { 0, 0, 0x814141AB, 0 };                                  // Check = 0x3010BF7F
global Crc64Spec gCrc64Ecma182Spec   = { 0, 0, 0x42F0E1EBA9EA3693ULL, 0 };                       // Check = 0x6C40DF5F0B497347

func void crc8_table_generator(Crc8Spec *spec);
func void crc16_table_generator(Crc16Spec *spec);
func void crc32_table_generator(Crc32Spec *spec);
func void crc64_table_generator(Crc64Spec *spec);

func u8   crc8(umm count, void *data, Crc8Spec *spec);
func u16  crc16(umm count, void *data, Crc16Spec *spec);
func u32  crc32(umm count, void *data, Crc32Spec *spec);
func u64  crc64(umm count, void *data, Crc64Spec *spec);

//
// NOTE(michiel): Step-wise CRC calculation
//
// Use:
//   u16 check = crc16_begin(&gCrc16RielloSpec);
//   for (u32 blockIdx = 0; blockIdx < blockCount; ++blockIdx) {
//     check = crc16_add(byteCount, bytes, &gCrc16RielloSpec, check);
//   }
//   check = crc16_end(&gCrc16RielloSpec, check);
//
func u8   crc8_begin(Crc8Spec *spec);
func u16  crc16_begin(Crc16Spec *spec);
func u32  crc32_begin(Crc32Spec *spec);
func u64  crc64_begin(Crc64Spec *spec);

func u8   crc8_add(umm count, void *data, Crc8Spec *spec, u8 crcValue);
func u16  crc16_add(umm count, void *data, Crc16Spec *spec, u16 crcValue);
func u32  crc32_add(umm count, void *data, Crc32Spec *spec, u32 crcValue);
func u64  crc64_add(umm count, void *data, Crc64Spec *spec, u64 crcValue);

func u8   crc8_end(Crc8Spec *spec, u8 crcValue);
func u16  crc16_end(Crc16Spec *spec, u16 crcValue);
func u32  crc32_end(Crc32Spec *spec, u32 crcValue);
func u64  crc64_end(Crc64Spec *spec, u64 crcValue);
