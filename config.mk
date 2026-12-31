# Super Emerald is close to the 32 MiB ROM limit. GCC 14.2 LTO produces a larger
# release image than the normal linker; use the tested non-LTO path by default.
# Override with USE_LTO_ON_RELEASE=1 when measuring a different toolchain.
USE_LTO_ON_RELEASE ?= 0
