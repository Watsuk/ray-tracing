# 7. JPEG Image Output Library

## Context

The screening room preview tool only opens JPEG files, so the ray tracer must save rendered images in JPEG format alongside its existing PNG output. As with our PNG library decision (ADR 0006), the library must build cleanly across Windows, macOS, Linux Dev Containers, and GitHub Actions CI without manual system dependencies, and it must allow unit tests to verify the written JPEG file by reading it back.

We compared three options:

1. **libjpeg / libjpeg-turbo**: The standard high-speed JPEG codec in C. It offers fast SIMD compression and full standard coverage, but requires system packages (`libjpeg-dev`) or native assembly toolchains (`nasm`/`yasm`), adding friction to cross-platform CMake builds.
2. **TooJpeg**: A compact single-header C++ JPEG encoder with zero external dependencies. However, it is write-only and provides no decoding capability for self-contained round-trip tests.
3. **stb (`stb_image_write.h` and `stb_image.h` from `nothings/stb`)**: Single-header, public-domain libraries already evaluated during our PNG library comparison (ADR 0006). They have zero external dependencies, integrate cleanly via CMake `FetchContent`, and supply both `stbi_write_jpg` for encoding and `stbi_load` in the same repository for reading JPEG files back in tests.

## Decision

We use **`stb_image_write.h`** (and **`stb_image.h`** for test decoding) from `nothings/stb` integrated via CMake `FetchContent` pinned to commit `6b5799bae8a1fe3792691ef4b72ae26434c3e799`:

- The `stb` headers are exposed through a CMake interface target (`stb`) with `SYSTEM` include directories to keep third-party warnings isolated from project targets.
- JPEG output implements the existing `ImageSaver` interface in a new `JpegSaver` class, leaving `ImageSaver` and `PngSaver` unchanged.
- `JpegSaver` converts the `[0.0, 1.0]` `Colour` buffer into 8-bit RGB bytes and writes them with `stbi_write_jpg` (default quality 90).
- Unit tests use `stbi_load` from `stb_image.h` to read the generated JPEG back from disk and verify its dimensions and pixel colours.

## Status

Proposed

## Consequences

### Positive
- **Zero external dependencies**: Header-only integration via pinned `FetchContent` builds identically locally and in the Dev Container CI.
- **Reuses earlier evaluation**: Directly builds on the `stb_image_write` analysis from ADR 0006.
- **Self-contained round-trip testing**: `stb_image.h` comes from the exact same dependency and lets Catch2 tests decode and check written JPEG files.
- **Design preservation**: Implementing `ImageSaver` means adding JPEG support requires zero changes to `Image`, `Camera`, `ImageSaver`, or `PngSaver`.

### Negative
- JPEG is a lossy compression format, so decoded pixel values in tests must allow compression tolerance rather than exact equality (unlike PNG).
- Encoding speed is slower than SIMD-optimized `libjpeg-turbo`, which is acceptable for our image sizes.
