# GPGPU-Sim + DRAMsim3
This repository is an attempt to integrate [GPGPU-Sim](https://github.com/gpgpu-sim/gpgpu-sim_distribution) with [DRAMsim3](https://github.com/umd-memsys/DRAMsim3).

GPGPU-Sim is a cycle-level GPU simulator that can run CUDA/OpenCL workloads. DRAMsim3 is a cycle-accurate, thermal-capable DRAM simulator that can be configured to simulate a variety of DRAM standards (DDRx, GDDRx etc.).

Instructions to build and run are the same as for GPGPU-sim, which can be found in the repository's README.md

To tell the engine to use DRAMsim3, add to your gpgpusim.config the line `-gpgpu_use_dramsim3 1` (0 if you want to use GPGPU-sim's own model). Further, add the DRAMsim3 config file as `-gpgpu_dramsim3_config_file <config_file>.ini` and the set the dramsim3 output directory as `-gpgpu_dramsim3_output_dir <directory_name>`

## Accel-Sim Integration
[Accel-Sim](https://github.com/accel-sim/accel-sim-framework) is a cycle-accurate simulator for GPUs that uses GPGPU-Sim as its base GPU simulator. To use our modified version, in `./gpu-simulator`, clone this repo instead of allowing the make to fetch the original.
```bash
pip3 install -r requirements.txt
cd gpu-simulator
git clone https://github.com/gumnaam2/gpgpu-sim_dramsim3
cd ..
source ./gpu-simulator/setup_environment.sh
make -C ./gpu-simulator
```
Get and build apps to run and simulate (below: example of rodinia 2.0)
```bash
git clone https://github.com/accel-sim/gpu-app-collection
source ./gpu-app-collection/src/setup_environment
make -j -C ./gpu-app-collection/src rodinia_2.0-ft
make -C ./gpu-app-collection/src data
```
To run PTX-based simulations, with this DRAMsim3 extension:
```bash
export CUDA_INSTALL_PATH=<your_cuda>
export PATH=$CUDA_INSTALL_PATH/bin:$PATH
./util/job_launching/run_simulations.py -B rodinia_2.0-ft -C RTX3070-DRAMSIM3 -N myTest-DRAMSIM3
```
To monitor and collect statistics of the above:
```bash
./util/job_launching/monitor_func_test.py -v -N myTest-DRAMSIM3
./util/job_launching/get_stats.py -N myTest-DRAMSIM3 | tee stats.csv
```
