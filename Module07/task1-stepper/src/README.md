# Source selection

`main.cpp` preserves the known-working TinyStepper Example1. Build it only with environment `esp32dev_compile_only`.

`full_step/main.cpp` and `half_step/main.cpp` are separate one-shot AccelStepper tests, selected by `full_step_360` and `half_step_360`. Each has its own experiment README. Shared code is in `shared/`; the geometry there remains explicitly nominal/unverified. See the project README and EXCITATION_AUDIT.md. No variant has been uploaded in this preparation.
