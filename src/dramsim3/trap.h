#ifndef __TRAP__
#define __TRAP__

#include <cstdint>
#include <random>
#include <vector>
#include <algorithm>
#include <cmath>

#include "common.h"
#include "configuration.h"

namespace dramsim3 {

class TRAP {
private:
    struct Bank {
        int CAN = 0;
        int SAR = -1;
    };

    const Config& config_;
    int window_;

    // [rank][bankgroup][bank]
    std::vector<std::vector<std::vector<Bank>>> banks_;

    std::vector<int> prob_table;

    int Flush(int rank, int bankgroup, int bank) {
        Bank &flushbank = banks_[rank][bankgroup][bank];
        int n = (flushbank.SAR >= 0) ? 1 : 0;
        flushbank.SAR = -1;
        flushbank.CAN = 0;
        return n;
    }

    int rng() {
        return rand() % 10000;
    }

    void BuildTable() {
        const double alpha = 1.0 / window_;
        double survive = 1.0;
        for (int t = window_; t >= 1; t--) {
            double p = std::min(1.0, alpha / survive);
            // Fixed point: percentage * 10000
            prob_table[t] = std::min(
                9999,
                static_cast<int>(std::lround(p * 10000.0))
            );
            survive *= (1.0 - p);
        }
    }

public:
    TRAP(const Config &config, int channel, int window)
        : config_(config),
          window_(window),
          banks_(config.ranks,
                 std::vector<std::vector<Bank>>(
                     config.bankgroups,
                     std::vector<Bank>(config.banks_per_group))),
          prob_table(window + 1, 0)
    {
        BuildTable();
    }

    void onACT(const Command &cmd) {
        Bank &b = banks_[cmd.Rank()][cmd.Bankgroup()][cmd.Bank()];
        b.CAN++;
        int slot = std::min(b.CAN, window_);
        if (rng() < prob_table[slot]) {
            b.SAR = cmd.Row();
        }
    }

    // Returns the number of aggressor rows mitigated by this REF.
    int onREF(const Command &cmd) {
        if (cmd.cmd_type == CommandType::REFRESH_BANK) { //particular bank
            return Flush(cmd.Rank(), cmd.Bankgroup(), cmd.Bank());
        }

        //All-bank REF
        int n = 0;
        for (int grp = 0; grp < config_.bankgroups; grp++) {
            for (int bank = 0; bank < config_.banks_per_group; bank++) {
                n += Flush(cmd.Rank(), grp, bank);
            }
        }
        return n;
    }
        
    int onRFM(const Command &cmd) {
        return Flush(cmd.Rank(), cmd.Bankgroup(), cmd.Bank());
    }
};

} // namespace dramsim3

#endif