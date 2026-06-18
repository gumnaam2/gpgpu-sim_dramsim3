# GPGPU-Sim + DRAMsim3
This repository is an attempt to integrate [GPGPU-Sim](https://github.com/gpgpu-sim/gpgpu-sim_distribution) with [DRAMsim3](https://github.com/umd-memsys/DRAMsim3).

GPGPU-Sim is a cycle-level GPU simulator that can run CUDA/OpenCL workloads. DRAMsim3 is a cycle-accurate, thermal-capable DRAM simulator that can be configured to simulate a variety of DRAM standards (DDRx, GDDRx etc.).

Instructions to build and run are the same as for GPGPU-sim, which can be found in the repository's README.md

To tell the engine to use DRAMsim3, add to your gpgpusim.config the line `-gpgpu_use_dramsim3 1` (0 if you want to use GPGPU-sim's own model). Further, add the DRAMsim3 config file as `-gpgpu_dramsim3_config_file <config_file>.ini` and the set the dramsim3 output directory as `-gpgpu_dramsim3_output_dir <directory_name>`
