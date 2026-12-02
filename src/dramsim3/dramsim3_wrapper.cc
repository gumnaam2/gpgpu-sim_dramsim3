//#include "mem_fetch.h"
#include "../option_parser.h"
#include <functional>
using namespace std;
#include "dramsim3.h"
#include "dramsim3_wrapper.h"
#include "../gpgpu-sim/gpu-cache.h"
#include "../gpgpu-sim/l2cache.h"

DRAMsim3_wrapper::DRAMsim3_wrapper(
        const std::string& config_file, const std::string& output_dir, unsigned int partition_id,
        memory_partition_unit *mp
    )
{
    memory_system = dramsim3::GetMemorySystem(config_file, output_dir,
                    std::bind(&DRAMsim3_wrapper::ReadCallBack, this, std::placeholders::_1),
                    std::bind(&DRAMsim3_wrapper::WriteCallBack, this, std::placeholders::_1)
                );
    id = partition_id;
    m_memory_partition_unit = mp;
}

DRAMsim3_wrapper::~DRAMsim3_wrapper(){
    delete memory_system;
}

bool DRAMsim3_wrapper::full(uint64_t addr, bool is_write) const{
    return !(memory_system->WillAcceptTransaction(addr, is_write));
}

void DRAMsim3_wrapper::push(class mem_fetch *data){
    uint64_t raw_address = (uint64_t)(data->get_partition_addr());
    bool req_is_write = data->is_write();

    if (req_is_write){
        pending_writes[raw_address].push_back(data);
    } else {
        pending_reads[raw_address].push_back(data);
    }
    
    memory_system->AddTransaction(raw_address, req_is_write);
    // std::cout << "Transaction added " << raw_address << " " << req_is_write << "\n";
}

mem_fetch* DRAMsim3_wrapper::return_queue_top() const{
    if (return_queue.empty()){
        return NULL;
    }
    return return_queue.front();
}

mem_fetch* DRAMsim3_wrapper::return_queue_pop() {
    if (return_queue.empty()){
        return NULL;
    }
    mem_fetch* out = return_queue.front();
    return_queue.pop();
    return out;
}

void DRAMsim3_wrapper::ReadCallBack(uint64_t addr){
    auto it = pending_reads.find(addr);
    assert (it != pending_reads.end() && !(it->second.empty()));

    mem_fetch* done_req =  it->second.front();
    it->second.pop_front();

    if (it->second.empty()){ //remove empty address
        pending_reads.erase(addr);
    }
    
    if (done_req->get_access_type() != L1_WRBK_ACC && done_req->get_access_type() != L2_WRBK_ACC) {
        return_queue.push(done_req);
    } else {
        m_memory_partition_unit->set_done(done_req);
        delete done_req;
    }
}

void DRAMsim3_wrapper::WriteCallBack(uint64_t addr){
    auto it = pending_writes.find(addr);
    assert (it != pending_writes.end() && !(it->second.empty()));

    mem_fetch* done_req = it->second.front();
    it->second.pop_front();

    if (it->second.empty()){
        pending_writes.erase(addr);
    }
    if (done_req->get_access_type() != L1_WRBK_ACC && done_req->get_access_type() != L2_WRBK_ACC) {
        return_queue.push(done_req);
    } else {
        m_memory_partition_unit->set_done(done_req);
        delete done_req;
    }
}

void DRAMsim3_wrapper::cycle(){
    memory_system->ClockTick();
}

void DRAMsim3_wrapper::set_dram_power_stats(unsigned &cmd, unsigned &activity,
                            unsigned &nop, unsigned &act, unsigned &pre,
                            unsigned &rd, unsigned &wr, unsigned &wr_WB,
                            unsigned &req){}
void DRAMsim3_wrapper::dram_log(int task){}
void DRAMsim3_wrapper::visualizer_print(gzFile visualizer_file) const{}


void DRAMsim3_wrapper::print(FILE *simFile){
    // memory_system->PrintStats();
    // AccelSim calls this at the end of every kernel. We don't want to do that.
}

void DRAMsim3_wrapper::finalize() {
    if (m_finalized) return;
    m_finalized = true;
    memory_system->PrintStats();
}