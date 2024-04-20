#!/bin/bash

# Remove trailing whitespace
find . -name "*.h" -type f -print0 | xargs -0 sed -i 's/[[:space:]]*$//'
find . -name "*.cpp" -type f -print0 | xargs -0 sed -i 's/[[:space:]]*$//'
rm -f crc-generator

