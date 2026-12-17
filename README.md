# `polypp` — Official Binary Releases (C11 SDK & Python Wheels)

This repository hosts the official prebuilt binary distributions for **`polypp`**, a high-performance polynomial root-finding engine featuring:

- **All degrees ($D \ge 1$):** Closed-form $D=1\dots3$, peer-reviewed ACM TOMS Algorithm 1010 (OQS + 2022 Remark) for $D=4$, stack-allocated SoA SIMD Ehrlich–Aberth for $D \le 64$, and intra-polynomial SIMD Ehrlich–Aberth for $D > 64$.
- **Runtime CPUID / HWCAP Multi-ISA Dispatch (Single Fat Binary):** Automatically selects the optimal compiled SIMD backend at runtime (`avx2_fma` → `avx2` → `scalar` on x86\_64; `neon` → `scalar` on ARM64) with zero `SIGILL` crashes on older CPUs.
- **Bini–Fiorentino Certified Adaptive Precision:** Selective per-lane escalation from FP64 to zero-dependency 106-bit Double-Double (`DD-106`) with Gershgorin/Carstensen inclusion radii, cluster IDs, and per-root certification status.
- **Caller-Owned Vectorized Warm-Start Continuation:** Stateless, thread-safe continuation for time-stepping, robotics IK, SLAM tracking, and MPC workloads.

> **Binary-Only Distribution:** This repository contains only prebuilt SDK archives, Python wheels, SHA-256 checksums, and the public C11 header ([`include/polypp/polypp_capi.h`](include/polypp/polypp_capi.h)).

> **Licensing:** polypp is proprietary software, and this repository grants no licence. See [NOTICE.md](NOTICE.md).

---

## Quick Install

### Python / NumPy (Prebuilt Binary Wheels)

```bash
pip install polypp
```

Supports 64-bit **CPython 3.9–3.13+** with NumPy ≥ 1.21 on Linux x86\_64, Linux ARM64, macOS Apple Silicon (12+), and Windows x64 — zero C++ compiler required.

```python
import numpy as np
import polypp

# Solve (x - 1)(x - 2)(x - 3)(x - 4) = 0 (ascending coefficients c0..cD)
coeffs = np.array([[24.0, -50.0, 35.0, -10.0, 1.0]])
roots = polypp.solve_batch(coeffs)
print(polypp.get_isa(), roots)
```

### C / C++ Binary SDK (`find_package(polypp CONFIG REQUIRED)`)

Download the archive for your platform and OpenMP variant from [**Releases**](https://github.com/cristianburrini/polypp-releases/releases), verify its checksum against `SHA256SUMS.txt`, and unpack:

| Platform | OpenMP Multi-Core (`-omp`) | Zero-OpenMP (`-noomp`) | Compiled ISA Tiers |
| :--- | :--- | :--- | :--- |
| **Linux x86\_64** (glibc ≥ 2.28) | `polypp-sdk-<ver>-linux-x86_64-omp.tar.gz` | `polypp-sdk-<ver>-linux-x86_64-noomp.tar.gz` | `scalar`, `avx2`, `avx2_fma` |
| **Linux ARM64** (glibc ≥ 2.28) | `polypp-sdk-<ver>-linux-arm64-omp.tar.gz` | `polypp-sdk-<ver>-linux-arm64-noomp.tar.gz` | `scalar`, `neon` |
| **macOS Apple Silicon** (12.0+) | `polypp-sdk-<ver>-macos-arm64-omp.tar.gz` | `polypp-sdk-<ver>-macos-arm64-noomp.tar.gz` | `scalar`, `neon` |
| **Windows x64** (MSVC 2019/2022+) | `polypp-sdk-<ver>-windows-x64-msvc-omp.zip` | `polypp-sdk-<ver>-windows-x64-msvc-noomp.zip` | `scalar`, `avx2_fma` |

See [`docs/SDK_README.md`](docs/SDK_README.md) and [`include/polypp/polypp_capi.h`](include/polypp/polypp_capi.h) for full CMake integration, C11 API usage, and `POLYPP_ISA` runtime override documentation.

## Checksum Verification

```bash
# Linux / macOS
sha256sum -c SHA256SUMS.txt --ignore-missing

# Windows PowerShell
Get-FileHash polypp-sdk-*.zip -Algorithm SHA256
```

## Supported Platforms

- **Linux x86\_64 / ARM64:** glibc ≥ 2.28 (Ubuntu 20.04+, Debian 11+, RHEL/Alma/Rocky 8+, Amazon Linux 2023, AWS Graviton 2–4, NVIDIA Jetson Orin/Xavier, ROS 2 Humble/Jazzy). Alpine/`musl` and 32-bit architectures are not supported.
- **macOS:** macOS 12 (Monterey)+ on Apple Silicon (`arm64`, M1–M4). Intel macOS is not supported.
- **Windows:** Windows 10 (1809+) / Windows 11 / Server 2019–2022 on `x64` (`AMD64`) with VC++ Redistributable (`v14x`).
