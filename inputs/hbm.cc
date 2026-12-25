// Compile from DRAMPower, with the two dependency include directories on the path.
#include <fstream>
#include <cstdio>
#include <nlohmann/json.hpp>
#include <DRAMPower/memspec/MemSpecHBM2.cpp>
#include <DRAMPower/standards/hbm2/HBM2Command.cpp>
#include <DRAMPower/dram/Rank.cpp>
#include <DRAMPower/dram/PseudoChannel.cpp>
#include <DRAMPower/standards/hbm2/HBM2Core.cpp>
#include <DRAMPower/data/energy.cpp>
#include <DRAMPower/standards/hbm2/core_calculation_HBM2.cpp>

int main() {
    using namespace DRAMPower;
    std::ifstream input("tests/tests_drampower/resources/hbm2.json");
    nlohmann::json j;
    input >> j;
    auto spec = j.get<DRAMUtils::MemSpec::MemSpecHBM2>();
    MemSpecHBM2 mem(spec);
    for (size_t stack=0; stack<mem.numberOfStacks; ++stack) {
        HBM2Core core(mem);
        HBM2TargetCoordinate loc(0,0,0,stack,0);
        core.doCommand({0,CmdType::ACT,loc});
        core.doCommand({15,CmdType::PRE,loc});
        SimulationStats stats;
        core.getWindowStats(16,stats);
        size_t slot=stack*mem.numberOfBanks;
        auto result=Calculation_HBM2(mem).calcEnergy(stats);
        printf("stack %zu slot %zu ACT %llu E_act %.6f pJ\n",stack,slot,
               (unsigned long long)stats.bank.at(slot).counter.act,
               1e12*result.bank_energy.at(slot).E_act);
    }
    auto& p = spec.mempowerspec;
    p.idd5b=0.180; p.idd5bpb=0.070; p.ipp5b=0.012; p.ipp5bpb=0.004;
    MemSpecHBM2 custom(spec);
    for (auto domain : {MemSpecHBM2::VDD, MemSpecHBM2::VPP}) {
        auto& out=custom.memPowerSpec.at(domain);
        printf("domain %d refresh mA %.3f %.3f\n",int(domain),
               1000*out.iXX5X,1000*out.iXX5PB);
    }
}
