# CRC Generator

On linux just execute 'bash examples/gen_crc_value.cpp' to build the example file.

To test it:

    $ echo -n "123456789" | ./crc-generator -
    > CRC32: 0x3010BF7F
    $ echo -n "123456789" | ./crc-generator -w 8 -
    > CRC8: 0xBC
    $ echo -n "123456789" | ./crc-generator -w 16 -
    > CRC16: 0x63D0
    $ echo -n "123456789" | ./crc-generator -w 32 -
    > CRC32: 0x3010BF7F
    $ echo -n "123456789" | ./crc-generator -w 64 -
    > CRC64: 0x6C40DF5F0B497347
