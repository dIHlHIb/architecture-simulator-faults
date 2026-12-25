#include <algorithm>
#include <chrono>
#include <cstdio>
#include <optional>
#include <vector>
namespace champsim::chrono { using clock=std::chrono::steady_clock; }
using Time=champsim::chrono::clock::time_point;
using Ticks=champsim::chrono::clock::duration;
struct Packet {unsigned address=7*128; bool scheduled=false; Time ready_time{};};
struct DRAM_CHANNEL {
    using queue_type=std::vector<std::optional<Packet>>;
    struct Bank {
        bool valid=false,hit=false,refresh=false,under_refresh=false;
        std::optional<unsigned> open_row;
        Time ready_time;
        queue_type::iterator pkt;
    };
    struct {unsigned get_row(unsigned addr){return addr/128;}} address_mapping;
    unsigned bank_request_index(unsigned){return 0;}
    queue_type RQ{64},WQ{64};
    std::vector<Bank> bank_request{1};
    decltype(bank_request)::iterator active_request=bank_request.end();
    Ticks tCAS{24},tRCD{24},tRP{24},DRAM_DBUS_TURN_AROUND_TIME{52};
    Time current_time{},dbus_cycle_available{};
    bool write_mode=false;
    long service_packet(queue_type::iterator);
    void swap_write_mode();
};
// @src/dram_controller.cc|^long DRAM_CHANNEL::service_packet\(|^\}
// @src/dram_controller.cc|^void DRAM_CHANNEL::swap_write_mode\(|^\}
int main(){
    DRAM_CHANNEL ch;
    auto& bank=ch.bank_request[0];
    bank.open_row=7;
    ch.RQ[0]=Packet{};
    for(unsigned j=0;j<55;j++) ch.WQ[j]=Packet{7*128+1+j};
    ch.service_packet(ch.RQ.begin());
    printf("read hit %d\n",bank.hit);
    ch.current_time+=Ticks{1};
    ch.WQ[55]=Packet{7*128+56};
    ch.swap_write_mode();
    printf("write mode %d, open rows %d\n",ch.write_mode,bank.open_row.has_value());
    ch.service_packet(ch.WQ.begin());
    printf("same-row write hit %d, ticks to ready %lld\n",bank.hit,
           (long long)(bank.ready_time-ch.current_time).count());
}
