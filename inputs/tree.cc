#include <cassert>
#include <cstdint>
#include <cstdlib>
#include <cstdio>
#define MIN(a,b) ((a)<(b)?(a):(b))
#define MAX(a,b) ((a)>(b)?(a):(b))
#define panic(...) abort()
template<class T> T* gm_calloc(unsigned n) {return static_cast<T*>(calloc(n,sizeof(T)));}
void gm_free(void* p){free(p);}
struct GlobAlloc {};
struct MemReq {};
struct AggregateStat {};
struct CC {
    unsigned numSharers(unsigned) {return 0;}
    bool isValid(unsigned) {return true;}
};
struct Iter {
    unsigned n;
    bool operator!=(Iter x) const {return n!=x.n;}
    void inc(){++n;}
    unsigned operator*() const {return n;}
};
struct SetAssocCands {
    Iter begin(){return {0};}
    Iter end(){return {4};}
};
struct ZCands : SetAssocCands {};
// @src/repl_policies.h|^class ReplPolicy :|(?=^//2-bit NRU)
int main(){
    CC cc;
    TreeLRUReplPolicy tree(4,4);
    ReplPolicy *policy=&tree;
    policy->setCC(&cc);
    unsigned accesses[]={0,2,3,1};
    for(auto id:accesses) policy->update(id,nullptr);
    auto actual=policy->rankCands(nullptr,SetAssocCands{});
    for(unsigned id=0;id<4;++id) tree.recordCandidate(id);
    printf("set-associative choice %u, tree traversal %u\n",actual,tree.getBestCandidate());
}
