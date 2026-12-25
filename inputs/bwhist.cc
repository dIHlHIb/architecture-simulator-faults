#include <cstdint>
#include <cstdio>
#include <vector>
using Addr=uint64_t;
using ThreadID=unsigned;
struct BranchInfo {
    int predBeforeSC=1,lsum=0;
    int64_t bwHist=0, pHist=0, localHistories[4]{}, imHist=0, imliCount=0;
};
using Counters=std::vector<int8_t>;
using Lengths=std::vector<int>;
struct StatisticalCorrector {
    unsigned instShiftAmt=0,logSizeUps=3,logSizeUp=6;
    unsigned getIndUpd(Addr) const;
    unsigned getIndUpds(Addr) const;
    int scCountersWidth=6,extraWeightsWidth=6;
    virtual int gIndexLogsSubstr(int,int)=0;
    int64_t gIndex(Addr,int64_t,int,int,int);
    int gPredict(Addr,int64_t,Lengths&,Counters*,int,int,Counters&);
    void gUpdate(Addr,bool,int64_t,Lengths&,Counters*,int,int,Counters&,BranchInfo*);
    // All counters start at zero. One training step cannot saturate.
    void ctrUpdate(int8_t& v,bool up,int){v+=up?1:-1;}
};
struct TAGE_SC_L_64KB_StatisticalCorrector : StatisticalCorrector {
    int gIndexLogsSubstr(int,int) override;
    int gPredictions(ThreadID,Addr,BranchInfo*,int&);
    void gUpdates(ThreadID,Addr,bool,BranchInfo*);
    int updateThreshold=0,pUpdateThreshold[64]{};
    Lengths bwm{40,24,10}, pm{25,16,9}, lm{11,6,3}, sm{16,11,6},
            tm{9,4}, imm{10,4}, im{8};
    int bwnb=3,logBwnb=10;
    int pnb=3,lnb=3,snb=3,tnb=2,imnb=2,inb=1;
    int logPnb=9,logLnb=10,logSnb=9,logTnb=10,logImnb=9,logInb=8;
    Counters bwgehl[3]={Counters(1024),Counters(512),Counters(512)};
    Counters pgehl[3],lgehl[3],sgehl[3],tgehl[3],imgehl[3],igehl[3];
    TAGE_SC_L_64KB_StatisticalCorrector(){
        for (Counters* table:{pgehl,lgehl,sgehl,tgehl,imgehl,igehl})
            for (int j=0;j<3;++j) table[j].resize(1024);
    }
    Counters wbw=Counters(8),wb=wbw,wp=wbw,wl=wbw,ws=wbw,wt=wbw,wim=wbw,wi=wbw;
};
// @src/cpu/pred/statistical_corrector.cc|^unsigned\nStatisticalCorrector::getIndUpd\(|^\}
// @src/cpu/pred/statistical_corrector.cc|^unsigned\nStatisticalCorrector::getIndUpds\(|^\}
// @src/cpu/pred/statistical_corrector.cc|^int64_t\nStatisticalCorrector::gIndex\(|^\}
// @src/cpu/pred/statistical_corrector.cc|^int\nStatisticalCorrector::gPredict\(|^\}
// @src/cpu/pred/statistical_corrector.cc|^void\nStatisticalCorrector::gUpdate\(|^\}
// @src/cpu/pred/tage_sc_l_64KB.cc|^int\nTAGE_SC_L_64KB_StatisticalCorrector::gIndexLogsSubstr\(|^\}
// @src/cpu/pred/tage_sc_l_64KB.cc|^int\nTAGE_SC_L_64KB_StatisticalCorrector::gPredictions\(|^\}
// @src/cpu/pred/tage_sc_l_64KB.cc|^void\nTAGE_SC_L_64KB_StatisticalCorrector::gUpdates\(|^\}
int main(){
    for(unsigned shift:{0,2}){
        TAGE_SC_L_64KB_StatisticalCorrector sc;
        sc.instShiftAmt=shift;
        BranchInfo bi;
        auto& first=sc.bwgehl[0];
        auto score=[&](){int sum=0;sc.gPredictions(0,0x104,&bi,sum);return sum;};
        int base=score();
        printf("shift %u read",shift);
        for(unsigned i=0;i<first.size();++i){
            first[i]=1;
            if(score()!=base) printf(" %u",i);
            first[i]=0;
        }
        bi.lsum=base;
        sc.gUpdates(0,0x104,false,&bi);
        printf(" trained");
        for(unsigned i=0;i<first.size();++i) if(first[i]) printf(" %u",i);
        printf("\n");
    }
}
