/* SPDX-License-Identifier: LicenseRef-polypp-Proprietary
 * Copyright (c) 2026 Cristiano De Michele and Cristian Burrini.
 * All rights reserved.
 *
 * Proprietary software.  This repository grants no licence to use, copy,
 * modify or distribute polypp in source or binary form.  See NOTICE.md.
 */

#ifndef POLYPP_CAPI_H
#define POLYPP_CAPI_H

#include <stddef.h>
#include <stdint.h>

#if defined(_WIN32) || defined(__CYGWIN__)
#  if defined(POLYPP_BUILDING_DLL)
#    define POLYPP_API __declspec(dllexport)
#  else
#    define POLYPP_API __declspec(dllimport)
#  endif
#elif defined(__GNUC__) || defined(__clang__)
#  define POLYPP_API __attribute__((visibility("default")))
#else
#  define POLYPP_API
#endif

#ifdef __cplusplus
extern "C" {
#endif

/* Query library semantic version (major.minor.patch). */
POLYPP_API void polypp_get_version(int* major, int* minor, int* patch);

/* Query runtime-active SIMD / OpenMP capabilities and stack fast-path degree limit. */
POLYPP_API void polypp_get_capabilities(int* has_avx2,
                                        int* has_fma,
                                        int* has_openmp,
                                        int* max_threads,
                                        int* max_batch_degree);

/* ============================================================================
 * Runtime CPUID / Multi-ISA Dispatch Query & Override API
 * ============================================================================ */

typedef enum polypp_isa_t {
    POLYPP_ISA_AUTO     = 0,
    POLYPP_ISA_SCALAR   = 1,
    POLYPP_ISA_AVX2     = 2,
    POLYPP_ISA_AVX2_FMA = 3,
    POLYPP_ISA_AVX512   = 4,
    POLYPP_ISA_NEON     = 10,
    POLYPP_ISA_SVE      = 11
} polypp_isa_t;

#define POLYPP_ISA_BIT_SCALAR   (1u << 0)
#define POLYPP_ISA_BIT_AVX2     (1u << 1)
#define POLYPP_ISA_BIT_AVX2_FMA (1u << 2)
#define POLYPP_ISA_BIT_AVX512   (1u << 3)
#define POLYPP_ISA_BIT_NEON     (1u << 8)
#define POLYPP_ISA_BIT_SVE      (1u << 9)

/* Query the currently active runtime ISA (one of POLYPP_ISA_*, never AUTO). */
POLYPP_API int polypp_get_active_isa(void);

/* Human-readable lowercase name for an ISA id ("scalar", "avx2", "avx2_fma", ...). */
POLYPP_API const char* polypp_isa_name(int isa);

/* Bitmask of ISA backends compiled into this binary (POLYPP_ISA_BIT_*). */
POLYPP_API uint32_t polypp_get_compiled_isas(void);

/* Bitmask of ISA backends supported by the current host CPU + OS (POLYPP_ISA_BIT_*). */
POLYPP_API uint32_t polypp_get_detected_isas(void);

/* Override the active runtime ISA (or POLYPP_ISA_AUTO to restore auto-selection).
 * Returns 0 on success; non-zero if invalid (-1), not compiled (-2), or
 * unsupported by host CPU (-3), leaving the active ISA unchanged. */
POLYPP_API int polypp_set_active_isa(int isa);

/* ============================================================================
 * Real-coefficient batch solvers (contiguous SoA flat buffers, ascending order)
 *
 * coeffs_soa: (degree + 1) * n contiguous elements, row k is c_k[0..n-1]
 * re_soa:     degree * n contiguous elements, row k is Re(r_k)[0..n-1]
 * im_soa:     degree * n contiguous elements, row k is Im(r_k)[0..n-1]
 * ============================================================================ */

POLYPP_API void polypp_solve_batch_double(int degree,
                                          size_t n,
                                          const double* coeffs_soa,
                                          double* re_soa,
                                          double* im_soa);

POLYPP_API void polypp_solve_batch_double_omp(int degree,
                                              size_t n,
                                              const double* coeffs_soa,
                                              double* re_soa,
                                              double* im_soa,
                                              size_t min_chunk);

POLYPP_API void polypp_solve_batch_float(int degree,
                                         size_t n,
                                         const float* coeffs_soa,
                                         float* re_soa,
                                         float* im_soa);

POLYPP_API void polypp_solve_batch_float_omp(int degree,
                                             size_t n,
                                             const float* coeffs_soa,
                                             float* re_soa,
                                             float* im_soa,
                                             size_t min_chunk);

/* Real-roots-only FP64 batch solver.
 * real_roots_soa: degree * n contiguous elements; for lane i, entries
 *                 [0..nreal[i]-1] contain real roots, remainder zeroed.
 * nreal:          n int32 elements.
 */
POLYPP_API void polypp_solve_batch_real_double(int degree,
                                               size_t n,
                                               const double* coeffs_soa,
                                               double* real_roots_soa,
                                               int* nreal);

POLYPP_API void polypp_solve_batch_real_double_omp(int degree,
                                                   size_t n,
                                                   const double* coeffs_soa,
                                                   double* real_roots_soa,
                                                   int* nreal,
                                                   size_t min_chunk);

/* ============================================================================
 * Complex-coefficient batch solvers (split SoA flat buffers, ascending order)
 * ============================================================================ */

POLYPP_API void polypp_solve_batch_cmplx_double(int degree,
                                                size_t n,
                                                const double* cr_soa,
                                                const double* ci_soa,
                                                double* re_soa,
                                                double* im_soa);

POLYPP_API void polypp_solve_batch_cmplx_double_omp(int degree,
                                                    size_t n,
                                                    const double* cr_soa,
                                                    const double* ci_soa,
                                                    double* re_soa,
                                                    double* im_soa,
                                                    size_t min_chunk);

POLYPP_API void polypp_solve_batch_cmplx_float(int degree,
                                               size_t n,
                                               const float* cr_soa,
                                               const float* ci_soa,
                                               float* re_soa,
                                               float* im_soa);

POLYPP_API void polypp_solve_batch_cmplx_float_omp(int degree,
                                                   size_t n,
                                                   const float* cr_soa,
                                                   const float* ci_soa,
                                                   float* re_soa,
                                                   float* im_soa,
                                                   size_t min_chunk);

/* ============================================================================
 * Warm-start FP64 batch solvers (contiguous SoA flat buffers, ascending order)
 *
 * hints_re_soa / hints_im_soa: degree * n contiguous doubles (updated on hits,
 *                              and also on misses in solve_batch_warm_*).
 * hints_valid:                 n uint8_t flags (0 = cold, non-zero = valid).
 * hit_mask:                    optional n uint8_t output (1 = warm hit, 0 = miss).
 * Returns total number of warm-start hits.
 * ============================================================================ */

POLYPP_API size_t polypp_try_solve_batch_warm_double(int degree,
                                                     size_t n,
                                                     const double* coeffs_soa,
                                                     double* re_soa,
                                                     double* im_soa,
                                                     double* hints_re_soa,
                                                     double* hints_im_soa,
                                                     uint8_t* hints_valid,
                                                     uint8_t* hit_mask,
                                                     int max_iters,
                                                     double tol);

POLYPP_API size_t polypp_try_solve_batch_warm_double_omp(int degree,
                                                         size_t n,
                                                         const double* coeffs_soa,
                                                         double* re_soa,
                                                         double* im_soa,
                                                         double* hints_re_soa,
                                                         double* hints_im_soa,
                                                         uint8_t* hints_valid,
                                                         uint8_t* hit_mask,
                                                         int max_iters,
                                                         double tol,
                                                         size_t min_chunk);

POLYPP_API size_t polypp_solve_batch_warm_double(int degree,
                                                 size_t n,
                                                 const double* coeffs_soa,
                                                 double* re_soa,
                                                 double* im_soa,
                                                 double* hints_re_soa,
                                                 double* hints_im_soa,
                                                 uint8_t* hints_valid,
                                                 int max_iters,
                                                 double tol);

POLYPP_API size_t polypp_solve_batch_warm_double_omp(int degree,
                                                     size_t n,
                                                     const double* coeffs_soa,
                                                     double* re_soa,
                                                     double* im_soa,
                                                     double* hints_re_soa,
                                                     double* hints_im_soa,
                                                     uint8_t* hints_valid,
                                                     int max_iters,
                                                     double tol,
                                                     size_t min_chunk);

POLYPP_API size_t polypp_try_solve_batch_warm_cmplx_double(int degree,
                                                           size_t n,
                                                           const double* cr_soa,
                                                           const double* ci_soa,
                                                           double* re_soa,
                                                           double* im_soa,
                                                           double* hints_re_soa,
                                                           double* hints_im_soa,
                                                           uint8_t* hints_valid,
                                                           uint8_t* hit_mask,
                                                           int max_iters,
                                                           double tol);

POLYPP_API size_t polypp_try_solve_batch_warm_cmplx_double_omp(int degree,
                                                               size_t n,
                                                               const double* cr_soa,
                                                               const double* ci_soa,
                                                               double* re_soa,
                                                               double* im_soa,
                                                               double* hints_re_soa,
                                                               double* hints_im_soa,
                                                               uint8_t* hints_valid,
                                                               uint8_t* hit_mask,
                                                               int max_iters,
                                                               double tol,
                                                               size_t min_chunk);

POLYPP_API size_t polypp_solve_batch_warm_cmplx_double(int degree,
                                                       size_t n,
                                                       const double* cr_soa,
                                                       const double* ci_soa,
                                                       double* re_soa,
                                                       double* im_soa,
                                                       double* hints_re_soa,
                                                       double* hints_im_soa,
                                                       uint8_t* hints_valid,
                                                       int max_iters,
                                                       double tol);

POLYPP_API size_t polypp_solve_batch_warm_cmplx_double_omp(int degree,
                                                           size_t n,
                                                           const double* cr_soa,
                                                           const double* ci_soa,
                                                           double* re_soa,
                                                           double* im_soa,
                                                           double* hints_re_soa,
                                                           double* hints_im_soa,
                                                           uint8_t* hints_valid,
                                                           int max_iters,
                                                           double tol,
                                                           size_t min_chunk);

/* ============================================================================
 * Certified adaptive FP64 -> DD-106 batch solvers (Bini-Fiorentino 2000)
 *
 * Runs the SIMD FP64 batch solver across all n polynomials, certifies each
 * lane with Gershgorin/Carstensen inclusion disks & cluster analysis, and
 * selectively escalates ONLY uncertified lanes to 106-bit Double-Double
 * (with local Taylor-shift cluster zooming) when allow_dd106 != 0.
 *
 * out_radii_soa       : optional (nullable) degree * n double inclusion radii
 * out_cluster_ids_soa : optional (nullable) degree * n int cluster IDs
 * out_status_soa      : optional (nullable) degree * n uint8_t status codes
 * rel_tol             : target relative radius (<= 0.0 uses default 1e-12)
 * abs_tol             : target absolute radius (< 0.0 clamped to 0.0)
 * allow_dd106         : non-zero to escalate uncertified lanes to DD-106
 * Returns total number of lanes escalated to DD-106.
 * ============================================================================ */

#define POLYPP_ROOT_CERTIFIED  0
#define POLYPP_ROOT_ISOLATED   1
#define POLYPP_ROOT_CLUSTERED  2
#define POLYPP_ROOT_UNRESOLVED 3

POLYPP_API size_t polypp_solve_batch_certified_double(int degree,
                                                      size_t n,
                                                      const double* coeffs_soa,
                                                      double* re_soa,
                                                      double* im_soa,
                                                      double* out_radii_soa,
                                                      int* out_cluster_ids_soa,
                                                      uint8_t* out_status_soa,
                                                      double rel_tol,
                                                      double abs_tol,
                                                      int allow_dd106);

POLYPP_API size_t polypp_solve_batch_certified_double_omp(int degree,
                                                          size_t n,
                                                          const double* coeffs_soa,
                                                          double* re_soa,
                                                          double* im_soa,
                                                          double* out_radii_soa,
                                                          int* out_cluster_ids_soa,
                                                          uint8_t* out_status_soa,
                                                          double rel_tol,
                                                          double abs_tol,
                                                          int allow_dd106,
                                                          size_t min_chunk);

POLYPP_API size_t polypp_solve_batch_certified_cmplx_double(int degree,
                                                            size_t n,
                                                            const double* cr_soa,
                                                            const double* ci_soa,
                                                            double* re_soa,
                                                            double* im_soa,
                                                            double* out_radii_soa,
                                                            int* out_cluster_ids_soa,
                                                            uint8_t* out_status_soa,
                                                            double rel_tol,
                                                            double abs_tol,
                                                            int allow_dd106);

POLYPP_API size_t polypp_solve_batch_certified_cmplx_double_omp(int degree,
                                                                size_t n,
                                                                const double* cr_soa,
                                                                const double* ci_soa,
                                                                double* re_soa,
                                                                double* im_soa,
                                                                double* out_radii_soa,
                                                                int* out_cluster_ids_soa,
                                                                uint8_t* out_status_soa,
                                                                double rel_tol,
                                                                double abs_tol,
                                                                int allow_dd106,
                                                                size_t min_chunk);

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif /* POLYPP_CAPI_H */
