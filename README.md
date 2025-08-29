
# SMW Middleware Application

This project demonstrates how to use the Security Middleware (SMW) Library to perform secure operations such as cryptographic functions, key management, and device management using SMW or PSA APIs.

## Features
- Key Management opeartions: Key generation, import, export, and deletion
- Cryptographic operations: hashing, signing, encryption
- Device attestation and lifecycle management

## Requirements
- Yocto build environment
- NXP SMW Library (Release 5.0 or later)
- C compiler (e.g., GCC)
- Linux-based development environment

## Build Instructions
```bash
mkdir build
cd build
cmake .. -DCMAKE_TOOLCHAIN_FILE=../aarch64_toolchain.cmake -DCROSS_COMPILE=<aarch64 cross-compiler> -DNXP_SMW_DIR=/path/to/yocto/sysroot/usr/lib/cmake/ && make
```

## Run the Application
```bash
./imx-smw-apps
```

## API References
- SMW API: Initialization, configuration, cryptography, key management, device management
- PSA API: Cryptography, attestation, storage

