# Encoder lesson archive

Snapshot of the uncommitted encoder lesson before the HAL button exercise.
The files retain their original repository paths. This archive is not part of the active build.

TIM3 uses PA6/PA7 in encoder mode; the system clock uses HSI at 16 MHz.
`Core/Inc/encoder.h` and `Core/Src/encoder.c` contain the lesson logic.

`working-tree.patch` records all tracked changes relative to the parent of the
archive commit, including removal of unused ADC HAL driver files. The new encoder
module is stored separately in this directory. To restore the exercise, use a
separate branch at that parent, apply the patch, and copy the two encoder files
to their original paths. Then configure and build with the Debug preset.
