#include <cstdint>
#include "PipeRegArray.h"
#include "Stage.h"

#ifndef DECODESTAGE_H
#define DECODESTAGE_H
class DecodeStage : public Stage {
   private:
   // New E_bubble data member
      bool E_bubble;
      
    // TODO: provide declarations for new methods
      uint64_t d_srcA(uint64_t D_icode, uint64_t D_rA);
      uint64_t d_srcB(uint64_t D_icode, uint64_t D_rB);
      uint64_t d_dstE(uint64_t D_icode, uint64_t D_rB);
      uint64_t d_dstM(uint64_t D_icode, uint64_t D_rA);
      uint64_t d_valA (uint64_t rvalA, uint64_t srcA, uint64_t D_icode, 
                        uint64_t D_valP, PipeReg* mreg, PipeReg* wreg);
      uint64_t d_valB (uint64_t rvalB, uint64_t srcB, PipeReg* mreg, PipeReg* wreg);
      bool calculateControlSignals (PipeReg * ereg);

   public:
    // These are the only methods called outside of the class
    bool doClockLow(PipeRegArray* pipeRegs);
    void doClockHigh(PipeRegArray* pipeRegs);
    void setEInput(PipeReg* ereg, uint64_t stat, uint64_t icode,
                            uint64_t ifun, uint64_t valC, uint64_t valA,
                            uint64_t valB, uint64_t dstE, uint64_t dstM,
                            uint64_t srcA, uint64_t srcB);
   
};
#endif
