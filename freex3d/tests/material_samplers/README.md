# Material sampler map unit tests

Run without an OpenGL context:

```sh
make test
```

The test compiles the same `MaterialSamplers.h` helper that `OpenGL_Utils.c`
uses. It covers compact-index allocation, reuse, independent 2D/cube maps,
per-Shape reset, invalid indices, and both map capacities.

These tests intentionally do not claim to exercise OpenGL binding, shader
uniform upload, or texture-coordinate selection. Those require renderer-level
integration tests.
