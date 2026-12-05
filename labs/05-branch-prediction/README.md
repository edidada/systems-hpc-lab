# Lab 05: Branch Prediction

Two assembly kernels count values greater than a threshold:

- `count_above_branch_asm` uses a data-dependent conditional jump.
- `count_above_branchless_asm` uses `SETG` and adds a 0/1 value.

The C reference is only a correctness oracle. Running the two assembly variants
against ordered and pseudo-random data demonstrates the branch-predictor effect.

## Build

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --target branch_prediction_lab
ctest --test-dir build -C Release -R branch_prediction --output-on-failure
```
