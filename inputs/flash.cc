// Compile with MQSim's src directory on the include path.
#include <cstdio>
#include <fstream>
#include <iostream>
#include "ssd/Data_Cache_Manager_Base.h"
#include "nvm_chip/flash_memory/Physical_Page_Address.cpp"
#include "nvm_chip/flash_memory/Block.cpp"
#include "nvm_chip/flash_memory/Plane.cpp"
#include "nvm_chip/flash_memory/Die.cpp"
#include "nvm_chip/flash_memory/Flash_Chip.cpp"
#include "sim/EventTree.cpp"
#include "sim/Engine.cpp"
#include "utils/XMLWriter.cpp"
#include "utils/Logical_Address_Partitioning_Unit.cpp"
using namespace NVM::FlashMemory;

struct Work : MQSimEngine::Sim_Object {
    Flash_Chip& chip;
    Flash_Command page{};
    explicit Work(Flash_Chip& target) : Sim_Object("one-program"), chip(target) {
        page.CommandCode=CMD_PROGRAM_PAGE;
        page.Address.emplace_back(0,0,0,0,0,0);
        page.Meta_data.resize(1);
    }
    void Validate_simulation_config() override {}
    void Start_simulation() override {
        chip.StartCMDDataInXfer();
        Simulator->Register_sim_event(25000,this,nullptr,0);
    }
    void Execute_simulator_event(MQSimEngine::Sim_Event*) override {
        chip.EndCMDDataInXfer(&page);
    }
};

int main(){
    for(unsigned n:{8192,9216,16384}) {
        auto latency=SSD_Components::estimate_dram_access_time(n,8192,1,10.,13,13,13);
        std::cout << n << " bytes " << latency << " ns\n";
    }
    sim_time_type read[]={75000}, program[]={750000};
    Flash_Chip chip("flash",0,0,Flash_Technology_Type::SLC,1,1,64,256,
                    read,program,3800000,0,0);
    Work work(chip);
    Simulator->AddObject(&chip);
    Simulator->AddObject(&work);
    Simulator->Start_simulation();
    std::cout << "End time " << Simulator->Time() << " ns\n";
    Utils::XmlWriter xml;
    xml.Open("chip.xml");
    xml.Write_open_tag("test");
    chip.Report_results_in_XML("example",xml);
    xml.Write_close_tag();
    xml.Close();
    std::cout << std::ifstream("chip.xml").rdbuf() << '\n';
}
