# `polypp` Binary C11 SDK Quickstart

This archive contains the prebuilt, binary-only **`polypp` C11 ABI SDK** (`polypp::polypp`) with runtime CPUID / HWCAP multi-ISA dispatch.

## Archive Contents

```text
├── bin/                         # Windows only: polypp.dll
├── lib/
│   ├── libpolypp.so.*           # Linux shared library (+ SONAME symlinks)
│   ├── libpolypp.*.dylib        # macOS shared library (+ @loader_path/libomp.dylib in -omp)
│   ├── polypp.lib               # Windows MSVC import library
│   └── cmake/polypp/            # CMake find_package(polypp CONFIG REQUIRED) files
├── include/
│   └── polypp/
│       └── polypp_capi.h        # Sole public C11 ABI header (29 exported polypp_* symbols)
├── MANIFEST.json                # Build metadata, compiled ISA tiers, and file SHA-256 digests
└── README-SDK.md                # This quickstart guide
```

## Choosing `-omp` vs `-noomp`

- **`-omp` (OpenMP multi-core):** Best for throughput-critical batch workloads (`polypp_solve_batch_*_omp`).
  - Linux links dynamically against system `libgomp.so.1` so it shares host OpenMP thread pools cleanly.
  - macOS bundles a relocatable `@loader_path/libomp.dylib` inside `lib/`.
  - Windows MSVC links against `VCOMP140.DLL` (standard VC++ Redistributable).
- **`-noomp` (Zero OpenMP):** Zero OpenMP runtime dependencies — ideal for game engines (Unreal/Unity), CAD plugins, ROS 2 nodes, or minimal containers where OpenMP runtime conflicts must be avoided.

## CMake Integration

Point `CMAKE_PREFIX_PATH` at the unpacked SDK directory:

```cmake
cmake_minimum_required(VERSION 3.16)
project(my_app LANGUAGES C CXX)

find_package(polypp CONFIG REQUIRED)

add_executable(my_app main.c)
target_link_libraries(my_app PRIVATE polypp::polypp)
```

```bash
cmake -S . -B build -DCMAKE_PREFIX_PATH=/path/to/polypp-sdk-<ver>-<platform>-<variant>
cmake --build build
```

## Minimal C11 Example

```c
#include <polypp/polypp_capi.h>
#include <stdio.h>

int main(void) {
    int maj = 0, min = 0, pat = 0;
    polypp_get_version(&maj, &min, &pat);
    printf("polypp v%d.%d.%d (active ISA: %s)\n",
           maj, min, pat, polypp_isa_name(polypp_get_active_isa()));

    /* Solve (x - 1)(x - 2)(x - 3)(x - 4) = 24 - 50x + 35x^2 - 10x^3 + x^4 */
    const double coeffs[5] = {24.0, -50.0, 35.0, -10.0, 1.0};
    double re[4] = {0}, im[4] = {0};
    polypp_solve_batch_double(4, 1, coeffs, re, im);

    for (int k = 0; k < 4; ++k) {
        printf("  root[%d] = %.15g + %.15gi\n", k, re[k], im[k]);
    }
    return 0;
}
```

## Runtime ISA Dispatch & Overrides

`libpolypp` probes host CPU + OS capabilities once on first use and automatically selects the highest compiled and supported ISA backend (`avx2_fma` → `avx2` → `scalar` on x86\_64; `neon` → `scalar` on ARM64).

- **Startup environment variable:** Set `POLYPP_ISA=scalar` (or `avx2`, `avx2_fma`, `neon`, `auto`) before launching the process.
- **Runtime API:** Query `polypp_get_active_isa()`, `polypp_get_compiled_isas()`, `polypp_get_detected_isas()`, and override via `polypp_set_active_isa(POLYPP_ISA_SCALAR)` / `polypp_set_active_isa(POLYPP_ISA_AUTO)`.
