# MTBStudioX Graphics and Rendering Workstream

Repository: `newuser52999/MTBStudioX-Pro-2-`  
Master integration target: [MTBStudioX-Pro](https://github.com/newuser52999/MTBStudioX-Pro)  
Assigned branch: `main`

This repository is an isolated graphics engineering workspace. Do not modify the master repository from this workstream.

## Goals

Develop and validate graphics/rendering components for MTBStudioX Pro:

- DirectX 12 renderer and resource lifecycle.
- Vulkan renderer and capability discovery.
- AMD-friendly paths and GPU capability reporting.
- Shader compilation, reflection and validation.
- MTB LSR rendering features, progressive rendering and optional path tracing.
- Upscaling integration, including CPU fallback.
- Ray-tracing capability detection and optional diagnostics.
- Platform-neutral tests wherever possible.

## Existing master-project integration points

The following files were inspected on the master `windows-build-fix` branch. They are references for compatibility; do not copy over or edit them directly from this repository.

| Master file | Existing responsibility |
|---|---|
| `WindowsNext/Source/Core/dx12_device.hpp` | DX12 device, adapter enumeration, queue, memory query and WARP fallback |
| `WindowsNext/Source/Core/dx12_runtime.hpp` | DX12 runtime lifecycle and graphics backend registration |
| `WindowsNext/Source/Core/dx12_upscale_provider.hpp` | DX12 upscaling provider and explicit CPU fallback |
| `WindowsNext/Source/Core/lsr_render_features.hpp` | Vendor-neutral MTB LSR render feature contract |
| `WindowsNext/Source/Core/lsr_graphics_diagnostics.hpp` | Optional Radeon Raytracing Analyzer readiness policy |
| `WindowsNext/Source/Core/engine_services.hpp` | Shared graphics backend selection boundary (master integration reference) |

## Architecture rules

1. Keep graphics API/provider selection separate from compute backend selection.
2. Preserve CPU/reference fallback so the application can run without a supported GPU.
3. Prefer AMD-compatible and vendor-neutral interfaces; do not make CUDA or NVIDIA-only components mandatory.
4. Keep DirectX 12 and Vulkan optional, independently discoverable backends.
5. Do not claim a capability until it has been queried or tested at runtime.
6. Never silently change the user's selected renderer or quality settings.
7. Keep optional diagnostics opt-in and avoid launching external tools automatically.
8. Avoid copying third-party SDK code, binaries, keys or proprietary assets into this repository.
9. New modules must have isolated tests and documented integration steps.
10. Only the master-project integration stream changes `MTBStudioX-Pro`.

## Priority task sequence

### G1 — Capability model
- Define a vendor-neutral adapter/capability record.
- Record vendor/device identity, API support, feature levels, memory budget and optional ray-tracing support.
- Represent unknown, unsupported and supported distinctly.
- Unit-test capability decisions without requiring a GPU.

### G2 — Backend policy
- Define explicit DirectX 12, Vulkan and CPU/reference choices.
- Add deterministic user-selection and fallback rules.
- Do not conflate rendering API selection with compute scheduling.

### G3 — AMD validation
- Validate adapter discovery on AMD hardware.
- Record supported API and feature levels from runtime queries.
- Keep vendor-specific optimizations optional and capability-gated.

### G4 — Shader pipeline
- Add shader manifest, compile diagnostics and reflection metadata.
- Keep shader compilation optional in developer builds and validate packaged shader availability.

### G5 — Rendering tests
- Add CPU-only contract tests.
- Add hardware tests that skip cleanly when the required API/device is unavailable.
- Record test environment and device/API details.

### G6 — Master integration handoff
Each completed task must include:
- commit SHA;
- files changed;
- test commands and actual results;
- master integration points;
- known limitations.

## Current baseline

The repository initially contained only a short README. The master project already has a substantial DX12 and MTB LSR surface, so this stream should extend and validate existing architecture rather than create a competing renderer or duplicate master files.


## Progress

### G1 — Capability model (initial contract complete)
- Added `include/mtb/graphics/adapter_capabilities.hpp`.
- Added `tests/adapter_capabilities_test.cpp`.
- The model distinguishes Unknown, Unsupported and Supported states.
- Includes vendor/device identity, dedicated video memory, API feature level, software-adapter status, shader and ray-tracing capability.
- DirectX 12, Vulkan and CPU-reference APIs are represented independently.
- No GPU is required for the contract test.

Validation performed locally:
```sh
g++ -std=c++14 -Wall -Wextra -Werror -pedantic -Iinclude tests/adapter_capabilities_test.cpp -o adapter_capabilities_test
./adapter_capabilities_test
```
Result: PASS.

This is a platform-neutral contract test only; it does not claim that a physical AMD GPU, DirectX 12, Vulkan or ray tracing has been detected. Runtime adapter discovery and hardware validation remain open tasks.
