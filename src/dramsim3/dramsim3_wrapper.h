#ifndef DRAMSIM3_WRAPPER_H_
#define DRAMSIM3_WRAPPER_H_

#include <stdio.h>
#include <assert.h>
#include <vector>
#include <list>
#include <map>
#include <queue>
#include <set>
#include <functional>
#include <stdlib.h>
// #include "Config.h"
#include <iostream>
#include "../gpgpu-sim/mem_fetch.h"
// #include "StatType.h"
#include "dramsim3.h"
#include "../gpgpu-sim/delayqueue.h"
#include <zlib.h>

class memory_partition_unit;

extern unsigned long long  gpu_sim_cycle;
extern unsigned long long  gpu_tot_sim_cycle;

namespace dramsim3{
class MemorySystem;
}

// interface between dramsim3 and gpgpusim. 
class DRAMsim3_wrapper {
	public:
		DRAMsim3_wrapper( const std::string& config_file, const std::string& output_dir,
							unsigned int partition_id, memory_partition_unit *mp);
		~DRAMsim3_wrapper();
		dramsim3::MemorySystem* memory_system; //dramsim3 interface class

		bool full(uint64_t addr, bool is_write) const;
		class mem_fetch* return_queue_top() const;
		class mem_fetch* return_queue_pop();
		void cycle();
		void dram_log(int task);
		void visualizer_print(gzFile visualizer_file) const;

		void push(class mem_fetch *data);

		void set_dram_power_stats(unsigned &cmd, unsigned &activity,
                                  unsigned &nop, unsigned &act, unsigned &pre,
                                  unsigned &rd, unsigned &wr, unsigned &wr_WB,
                                  unsigned &req);
		void print(FILE *simFile);
		void finalize();
		unsigned id;
		class memory_partition_unit* m_memory_partition_unit;

	private:
		void ReadCallBack(uint64_t addr);
		void WriteCallBack(uint64_t addr);

		std::queue<mem_fetch*> return_queue;
		std::map<uint64_t, std::list<mem_fetch*>> pending_reads;
		std::map<uint64_t, std::list<mem_fetch*>> pending_writes;
		bool m_finalized = false;
};

#endif